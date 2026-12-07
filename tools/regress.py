#!/usr/bin/env python3
"""Regression oracle for the game: does build/bin/scpcb.exe still behave exactly like the golden set?

  python tools/regress.py record [scenario ...]   run the scenarios, keep the results as the golden set
  python tools/regress.py check  [scenario ...]   run them again and compare with the golden set
  python tools/regress.py coverage [scenario ...] merges the coverage files of the last check or record
  python tools/regress.py selftest                checks the trace comparison itself, without running the game
  options: --exe <file> (default build/bin/scpcb.exe), -j <n> scenarios at once (default 4)

A scenario is tests/scenarios/<name>.txt (a BB_AUTOMATION script) with <name>.ini (its options.ini). Each runs in
a fresh directory build/regress/<golden|check>/<name>/ (a scenario of SETUP runs its own exe, which lies beside --exe,
with mods copied into the run directory's mods/) with BB_DETERMINISTIC=1, BB_TRACE and BB_TRACE_TEXT=1
(engine/gx/gxtrace.h): one line per presented frame with hashes of its pixels, its sound and its 2D text, followed
by the text itself. BB_DUMPWORLD=1 makes the game append the world it generated or loaded to worlddump.txt
(src/game/world/world_dump.cpp). Compared are the traces, frame by frame, and every file the game wrote (Saves/,
options.ini, worlddump.txt). BB_COVERAGE=coverage.txt makes the game count which keys of its content chains ran
(src/game/core/coverage.h); check does not compare it, and the command coverage merges the files of the newest
run of each scenario and lists per chain the keys that were hit, with counts, and those no scenario hit.

On a difference, check reports per scenario the first divergent frame, which hashes differ, the game time, the
script "log" markers before and after it, the text of that frame from both runs, the first frame whose text differs,
and re-runs the golden's exe (a copy is kept with each golden) and the current one to save that frame from both as
PNG.
Saves are compared byte for byte; a difference is shown as the first differing fields of both decoded saves, and
one in options.ini or worlddump.txt as its first differing lines.

The last line of the output is "REGRESS: PASS n/n" or "REGRESS: FAIL k/n <names>"; the exit code is 0 / 1.
Pixel hashes depend on the GPU and driver, so goldens are recorded on the machine that checks them.
"""
import argparse
import collections
import concurrent.futures
import difflib
import gzip
import itertools
import os
import shutil
import struct
import subprocess
import sys
import time

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCENARIOS = os.path.join(REPO, 'tests', 'scenarios')
OUT = os.path.join(REPO, 'build', 'regress')
GOLDEN = os.path.join(OUT, 'golden')
FPS = 60   # gxRuntime::DET_HZ
# The scenarios that do not run --exe without mods: name -> (their exe, a file beside --exe; the mod folders, relative
# to the repository, that are copied into the mods/ of the run directory, where the game looks for mods).
SETUP = {
    'mods_example': ('scpcb_example.exe', ('tests/data/mods/example',)),   # M40
}


def scenario_names(wanted):
    names = sorted(f[:-4] for f in os.listdir(SCENARIOS) if f.endswith('.txt'))
    for n in wanted:
        if n not in names:
            sys.exit(f'regress: no scenario {n!r} (have: {" ".join(names)})')
    return wanted or names


# ---------------------------------------------------------------- running
def scenario_exe(name, exe):
    """The exe that scenario name runs, given --exe."""
    return os.path.join(os.path.dirname(exe), SETUP[name][0]) if name in SETUP else exe


def run(name, exe, rundir, shots=()):
    """Runs a scenario in a fresh rundir; returns a result dict. The trace ends up as trace.txt.gz."""
    if os.path.exists(rundir):
        shutil.rmtree(rundir)
    os.makedirs(os.path.join(rundir, 'Saves'))
    for mod in SETUP[name][1] if name in SETUP else ():
        shutil.copytree(os.path.join(REPO, mod), os.path.join(rundir, 'mods', os.path.basename(mod)))
    shutil.copy(os.path.join(SCENARIOS, name + '.ini'), os.path.join(rundir, 'options.ini'))
    trace = os.path.join(rundir, 'trace.txt')
    env = dict(os.environ, BB_BASEDIR=REPO, BB_AUTOMATION=os.path.join(SCENARIOS, name + '.txt'),
               BB_DETERMINISTIC='1', BB_TRACE=trace, BB_TRACE_TEXT='1', BB_DUMPWORLD='1',
               BB_COVERAGE=os.path.join(rundir, 'coverage.txt'))
    env.pop('BB_AUDIO_CAPTURE', None)
    env.pop('BB_TRACE_SHOTS', None)
    if shots:
        env['BB_TRACE_SHOTS'] = ','.join(str(n) for n in shots)
    start = time.time()
    with open(os.path.join(rundir, 'stdout.txt'), 'wb') as log:
        try:
            code = subprocess.run([exe], cwd=rundir, env=env, stdout=log, stderr=subprocess.STDOUT,
                                  timeout=1800).returncode
        except subprocess.TimeoutExpired:
            code = 'timeout'
    seconds = time.time() - start
    frames = 0
    if os.path.exists(trace):
        with open(trace, 'rb') as f, gzip.open(trace + '.gz', 'wb', compresslevel=1) as g:
            for line in f:
                if line[:1].isdigit():
                    frames += 1
                g.write(line)
        os.remove(trace)
    with open(os.path.join(rundir, 'stdout.txt'), 'rb') as f:
        errors = [l.decode('latin-1').rstrip() for l in f if l.startswith(b'Runtime error')]
    errors += [f for f in os.listdir(rundir) if f.startswith('error_log')]
    return {'name': name, 'exit': code, 'seconds': seconds, 'frames': frames, 'errors': errors}


def golden_seconds(name):
    try:
        with open(os.path.join(GOLDEN, name, 'seconds.txt')) as f:
            return float(f.read())
    except (OSError, ValueError):
        return 0.0   # no golden yet


def run_all(names, exe, base, jobs):
    # The slowest first, going by the golden runs: started last, the longest scenario would run on alone.
    order = sorted(names, key=golden_seconds, reverse=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        futures = {pool.submit(run, n, scenario_exe(n, exe), os.path.join(base, n)): n for n in order}
        for f in concurrent.futures.as_completed(futures):
            r = f.result()
            print(f"  {r['name']}: {r['frames']} frames ({r['frames'] / FPS:.0f} s of game time) in "
                  f"{r['seconds']:.0f} s, exit {r['exit']}" + ''.join(f'\n    {e}' for e in r['errors']), flush=True)
            yield r


# ---------------------------------------------------------------- traces
Frame = collections.namedtuple('Frame', 'n hashes text note')   # note: (frame, message) of the last log marker


def frames(path):
    note, cur = (0, ''), None
    with gzip.open(path, 'rt', encoding='latin-1', newline='\n') as f:
        for line in f:
            if line.startswith('  '):
                cur.text.append(line[2:-1])
            elif line.startswith('# '):
                note = (cur.n if cur else 0, line[2:-1])
            elif line[:1].isdigit():
                if cur:
                    yield cur
                p = line.split()
                cur = Frame(int(p[0]), p[1:4], [], note)
    if cur:
        yield cur


def compare_traces(gpath, cpath):
    """None if identical, else a dict: the first divergent frames g and c (None where a trace ended), the last
    identical frame, the first frames whose text differs, the golden's next log marker and the frame counts."""
    first = text = last = None
    gn = cn = 0
    for g, c in itertools.zip_longest(frames(gpath), frames(cpath)):
        gn, cn = g.n if g else gn, c.n if c else cn
        if first and first['g'] and g and 'next' not in first and g.note != first['g'].note:
            first['next'] = g.note
        if text:
            continue   # only counting from here
        if g and c and g.hashes == c.hashes:
            if not first:
                last = g
            continue
        if not first:
            first = {'g': g, 'c': c, 'last': last}
        if g and c and g.hashes[2] != c.hashes[2]:
            text = (g, c)
    if first:
        first.update(text=text, g_frames=gn, c_frames=cn)
    return first


def describe(d, out):
    """Appends the report of a divergence; returns the frame to take screenshots of."""
    g, c, last = d['g'], d['c'], d['last']
    if g is None or c is None:
        n = last.n if last else 0
        out.append(f'  identical for {n} frames, then {"golden" if g is None else "this run"} ends '
                   f'(golden {d["g_frames"]} frames, this run {d["c_frames"]})')
        return n + 1
    what = [k for k, a, b in zip(('pixels', 'audio', 'text'), g.hashes, c.hashes) if a != b]
    note_frame, note = g.note
    out.append(f'  first divergent frame {g.n} ({g.n / FPS:.2f} s of game time), differing: {", ".join(what)}')
    if note:
        out.append(f'  last marker: "{note}" at frame {note_frame}, {(g.n - note_frame) / FPS:.2f} s before')
    if d.get('next'):
        out.append(f'  next marker: "{d["next"][1]}" at frame {d["next"][0]}')
    diff = list(difflib.unified_diff(g.text, c.text, 'golden', 'this run', n=1, lineterm=''))
    if diff:
        out.append(f'  text of frame {g.n}:')
        out += ['    ' + l for l in diff[2:42]]
    else:
        out.append(f'  text of frame {g.n} is the same in both:')
        out += ['    ' + l for l in g.text[:12]]
    if d['text'] and d['text'][0].n != g.n:
        tg, tc = d['text']
        out.append(f'  first frame whose text differs: {tg.n} ({(tg.n - g.n) / FPS:.2f} s later):')
        diff = list(difflib.unified_diff(tg.text, tc.text, 'golden', 'this run', n=1, lineterm=''))
        out += ['    ' + l for l in diff[2:42]]
    elif not d['text'] and 'text' not in what:
        out.append('  the text never differs')
    return g.n


# ---------------------------------------------------------------- saves
def save_fields(data):
    """A save.txt (SaveGame in save/save_game.cpp) as 'name = value' lines; a format it does not know ends in 'raw' bytes."""
    p, out = 0, []

    def take(fmt, n):
        nonlocal p
        v = struct.unpack_from(fmt, data, p)[0]
        p += n
        return v

    def i(): return take('<i', 4)
    def f(): v = take('<f', 4); return repr(v) if v == v else 'nan'
    def y(): return take('<B', 1)
    def s(): n = i(); v = data[p:p + n].decode('latin-1'); skip(n); return v
    def skip(n):
        nonlocal p
        p += n
    def w(name, v): out.append(f'{name} = {v}')
    def many(spec, pre=''):
        for item in spec.split():
            k, t = item.split(':')
            w(pre + k, {'i': i, 'f': f, 'y': y, 's': s}[t]())
    try:
        many('time:s date:s PlayTime:i x:f y:f z:f headx:f heady:f headz:f AccessCode:s pitch:f yaw:f version:s '
             'BlinkTimer:f BlinkEffect:f BlinkEffectTimer:f DeathTimer:i BlurTimer:i HealTimer:f Crouch:y '
             'Stamina:f StaminaEffect:f StaminaEffectTimer:f EyeStuck:f EyeIrritation:f Injuries:f Bloodloss:f '
             'PrevInjuries:f PrevBloodloss:f DeathMSG:s')
        w('SCP1025state', [f() for _ in range(6)])
        many('VomitTimer:f Vomit:y CameraShakeTimer:f Infect:f')
        d = y()
        w('difficulty', d)
        if d == 3:
            w('custom', [y() for _ in range(4)])
        many('MonitorTimer:f Sanity:f GasMask:y Vest:y Hazmat:y NightVision:y W1499:y p1499x:f p1499y:f p1499z:f '
             'n1499x:f n1499y:f n1499z:f r1499x:f r1499z:f SuperMan:y SuperManTimer:f LightsOn:y RandomSeed:s '
             'SecondaryLightOn:f PrevSecondaryLightOn:f RemoteDoorOn:y SoundTransmission:y Contained106:y')
        w('Achievements', [y() for _ in range(37)])
        many('RefinedItems:i')
        mw, mh = i(), i()
        w('MapSize', (mw, mh))
        for x in range(mw + 1):
            w(f'MapTemp/Found[{x}]', ' '.join(f'{i()}/{y()}' for _ in range(mh + 1)))
        assert i() == 113
        for k in range(i()):
            many('type:y x:f y:f z:f pitch:f yaw:f roll:f State:f State2:f State3:f PrevState:i Idle:y LastDist:f '
                 'LastSeen:i CurrSpeed:i Angle:f Reload:f ID:i TargetID:i EnemyX:f EnemyY:f EnemyZ:f texture:s '
                 'AnimTime:f IsDead:i PathX:f PathZ:f HP:i Model:s ScaleX:f ScaleY:f ScaleZ:f TextureID:i',
                 f'npc{k}.')
        many('MTFtimer:f')
        for k in range(7):
            w(f'MTFroom{k}', (s(), i()))
        assert i() == 632
        many('room2gw_brokendoor:i room2gw_x:f room2gw_z:f Transition0:y Transition1:y HasCustomForest:y '
             'HasCustomMT:y')
        for k in range(i()):
            pre = f'room{k}.'
            many('template:i angle:i x:f y:f z:f found:y zone:i player:y', pre)
            w(pre + 'NPC', [i() for _ in range(12)])
            levers = []
            while (b := y()) != 2:
                levers.append(b)
            w(pre + 'levers', levers)
            if y() == 1:
                w(pre + 'grid', data[p:p + 19 * 19 * 2].hex())
                skip(19 * 19 * 2)
            if (fr := y()):
                w(pre + 'forest', (fr, data[p:p + 100].hex()))
                skip(100)
                w(pre + 'forestpos', (f(), f(), f()))
        assert i() == 954
        for k in range(i()):
            w(f'door{k}', ' '.join(str({'f': f, 'y': y}[t]()) for t in 'fffyfyyffffffyy'))
        assert i() == 1845
        for k in range(i()):
            w(f'decal{k}', ' '.join(str({'f': f, 'y': y, 'i': i}[t]()) for t in 'iffffffyifffff'))
        for k in range(i()):
            w(f'event{k}', (s(), f(), f(), f(), f(), f(), s()))
        for k in range(i()):
            name, temp, iname = s(), s(), s()
            v = [name, temp, iname] + [{'f': f, 'y': y}[t]() for t in 'fffyyyffffyyy']
            if temp in ('clipboard', 'wallet'):
                v.append(('anim', f()))
            v += [y(), i(), y()]
            w(f'item{k}', v)
    except (AssertionError, struct.error, UnicodeDecodeError):
        out.append('(format not understood from here on)')
    rest = data[p:]
    for k in range(0, len(rest), 32):
        w(f'raw@{p + k}', rest[k:k + 32].hex())
    return out


def written_files(rundir):
    files = ['options.ini']
    if os.path.exists(os.path.join(rundir, 'worlddump.txt')):   # only a run that starts or loads a game has one
        files.append('worlddump.txt')
    for root, _, names in os.walk(os.path.join(rundir, 'Saves')):
        files += [os.path.relpath(os.path.join(root, n), rundir) for n in names]
    return set(files)


def compare_files(gdir, cdir, out):
    same = True
    for rel in sorted(written_files(gdir) | written_files(cdir)):
        gp, cp = os.path.join(gdir, rel), os.path.join(cdir, rel)
        if not os.path.exists(gp) or not os.path.exists(cp):
            out.append(f'  {rel}: only in {"this run" if os.path.exists(cp) else "golden"}')
            same = False
            continue
        a, b = open(gp, 'rb').read(), open(cp, 'rb').read()
        if a == b:
            continue
        same = False
        if rel.endswith('save.txt'):
            la, lb = save_fields(a), save_fields(b)
        else:
            la, lb = a.decode('latin-1').splitlines(), b.decode('latin-1').splitlines()
        diff = list(difflib.unified_diff(la, lb, 'golden', 'this run', n=0, lineterm=''))[2:]
        out.append(f'  {rel} differs ({len(a)} / {len(b)} bytes):')
        out += ['    ' + l[:200] for l in diff[:24]]
    return same


# ---------------------------------------------------------------- commands
def record(names, exe, jobs):
    results = list(run_all(names, exe, GOLDEN, jobs))
    for n in names:   # the exe that made the golden, for the screenshots of a later divergence
        shutil.copy(scenario_exe(n, exe), os.path.join(GOLDEN, n, 'scpcb.exe'))
    for r in results:   # how long each took: run_all starts the slowest first
        with open(os.path.join(GOLDEN, r['name'], 'seconds.txt'), 'w') as f:
            f.write(f"{r['seconds']:.0f}\n")
    bad = [r['name'] for r in results if r['exit'] != 0 or r['errors'] or not r['frames']]
    print(f'recorded into {GOLDEN}' + (f'; check the runs of {" ".join(bad)}' if bad else ''))
    return bad, len(results)


def check(names, exe, jobs):
    missing = [n for n in names if not os.path.exists(os.path.join(GOLDEN, n, 'trace.txt.gz'))]
    if missing:
        sys.exit(f'regress: no golden for {" ".join(missing)}: run "python tools/regress.py record" first')
    base = os.path.join(OUT, 'check')
    failed, reports, shots = [], {}, {}
    for r in run_all(names, exe, base, jobs):
        name, out = r['name'], []
        gdir, cdir = os.path.join(GOLDEN, name), os.path.join(base, name)
        d = compare_traces(os.path.join(gdir, 'trace.txt.gz'), os.path.join(cdir, 'trace.txt.gz'))
        if d:
            n = describe(d, out)
            if n:
                shots[name] = n
        files_same = compare_files(gdir, cdir, out)
        if r['exit'] != 0:
            out.append(f'  exit code {r["exit"]}')
        if d or not files_same or r['exit'] != 0:
            failed.append(name)
        reports[name] = out
    # the divergent frame from both builds, re-run side by side
    if shots:
        print(f'saving the divergent frames of {" ".join(shots)} from both builds...', flush=True)
        with concurrent.futures.ThreadPoolExecutor(2 * jobs) as pool:
            jobs_ = {}
            for name, n in shots.items():
                for who, e in (('golden', os.path.join(GOLDEN, name, 'scpcb.exe')), ('current', scenario_exe(name, exe))):
                    d = os.path.join(base, name, 'frame_' + who)
                    jobs_[pool.submit(run, name, e, d, (n,))] = (name, who, os.path.join(d, f'trace.txt_{n}.png'))
            for f in concurrent.futures.as_completed(jobs_):
                name, who, png = jobs_[f]
                f.result()
                reports[name].append(f'  frame {shots[name]} from the {who} build: '
                                     + (png if os.path.exists(png) else '(not reached)'))
    for name in names:
        print(f'{name}: ' + ('DIFFERENT' if name in failed else 'identical'))
        for line in reports[name]:
            print(line)
    return failed, len(names)


# ---------------------------------------------------------------- coverage
# The chains that BB_COVERAGE counts (src/game/core/coverage.h): kind -> [(file under src/, function, subject), ...];
# a kind's keys are the union over its sources. In a source chain the keys are the string literals compared with
# "subject ==" in the function, read with the tokenizer of tools/refactor/tokdiff.py. Where extract.py has moved
# branches into src/content, subject is None and the function is a static registration function that holds the
# lines of this one chain: the keys are the first string literal of each line (the key of an add or set, the new
# name of an alias). A chain moved in batches keeps its source entry while branches are left in it and gets one
# (handler file, registration function, None) per batch. For the NPC kinds (NPC_KINDS) the subject is "NPCtype*" and
# the keys are the NPCtype constants of npc/npc.h that the function names: the case labels of the chain, or the
# registration lines of the hooks that extract.py moved out of it.
CHAINS = {
    'event': [('content/events/events_lcz.cpp', 'registerUpdates', None),
              ('content/events/events_hcz.cpp', 'registerUpdates', None),
              ('content/events/events_ez.cpp', 'registerUpdates', None),
              ('content/events/alarm.cpp', 'registerUpdates', None),
              ('content/events/173.cpp', 'registerUpdates', None),
              ('content/events/room2tunnel.cpp', 'registerUpdates', None),
              ('content/events/pocketdimension.cpp', 'registerUpdates', None),
              ('content/events/room2servers.cpp', 'registerUpdates', None),
              ('content/events/room035.cpp', 'registerUpdates', None),
              ('content/events/room2sl.cpp', 'registerUpdates', None)],
    'event_inroom': [('content/events/events_lcz.cpp', 'registerUpdates', None),
                     ('content/events/events_hcz.cpp', 'registerUpdates', None),
                     ('content/events/events_ez.cpp', 'registerUpdates', None),
                     ('content/events/alarm.cpp', 'registerUpdates', None),
                     ('content/events/173.cpp', 'registerUpdates', None),
                     ('content/events/room2tunnel.cpp', 'registerUpdates', None),
                     ('content/events/pocketdimension.cpp', 'registerUpdates', None),
                     ('content/events/room2servers.cpp', 'registerUpdates', None),
                     ('content/events/room035.cpp', 'registerUpdates', None),
                     ('content/events/room2sl.cpp', 'registerUpdates', None)],
    'quickload': [('content/events/quick_load.cpp', 'registerQuickLoads', None)],
    'room': [('content/rooms/rooms_ez.cpp', 'registerFills', None),
             ('content/rooms/rooms_lcz.cpp', 'registerFills', None),
             ('content/rooms/rooms_hcz.cpp', 'registerFills', None),
             ('content/rooms/rooms_special.cpp', 'registerFills', None)],
    'item': [('content/items/use_wearables.cpp', 'registerWearables', None),
             ('content/items/use_medical.cpp', 'registerMedical', None),
             ('content/items/use_documents.cpp', 'registerDocuments', None),
             ('content/items/use_radio.cpp', 'registerRadio', None),
             ('content/items/use_navigator.cpp', 'registerNavigator', None),
             ('content/items/use_scp.cpp', 'registerScp', None)],
    '914': [('content/items/recipes914.cpp', 'registerRefineByName', None)],   # hit key: name|setting
    'console': [('content/console/commands.cpp', 'registerCommands', None)],
}
NPC_KINDS = {   # hit key: the NPCtype number
    'npc': [('content/npcs/update.cpp', 'registerUpdate', 'NPCtype*')],
    'npc_create': [('content/npcs/types.cpp', 'registerCreate', 'NPCtype*')],
}


def _tokens(rel):
    sys.path.insert(0, os.path.join(REPO, 'tools', 'refactor'))
    import tokdiff
    path = os.path.join(REPO, 'src', rel)
    with open(path, 'rb') as f:
        return tokdiff, tokdiff.code(tokdiff.lex(f.read(), path)[0])


def chain_keys(rel, function, subject):
    """The string literals compared with 'subject ==' inside the definition of function in src/rel; with subject
    None the first string literal of each statement of that function (its registration lines); with a subject
    'X*' the names that start with X."""
    tokdiff, toks = _tokens(rel)
    text = [t.text for t in toks]
    subj = subject.split() if subject else []
    for i in range(len(toks) - 1):   # the definition: name ( ... ) {
        if text[i] == function and text[i + 1] == '(':
            depth, j = 0, i + 1
            while True:
                depth += {'(': 1, ')': -1}.get(text[j], 0)
                j += 1
                if depth == 0:
                    break
            if text[j] == '{':
                break
    else:
        sys.exit(f'regress: no definition of {function} in {rel}')
    depth, end = 0, j
    while True:
        depth += {'{': 1, '}': -1}.get(text[end], 0)
        end += 1
        if depth == 0:
            break
    keys = set()
    if subject is not None and subject.endswith('*'):
        return {t for t in text[j + 1:end - 1] if t.startswith(subject[:-1])}
    if subject is None:
        first = True
        for k in range(j + 1, end - 1):
            if text[k] == ';':
                first = True
            elif first and toks[k].kind == tokdiff.STRING:
                keys.add(text[k][1:-1])
                first = False
        return keys
    for k in range(j, end - len(subj) - 1):
        if text[k:k + len(subj)] == subj and text[k + len(subj)] == '==' and toks[k + len(subj) + 1].kind == tokdiff.STRING:
            if k == 0 or text[k - 1] not in ('->', '.'):
                keys.add(text[k + len(subj) + 1][1:-1])
    return keys


def npc_kinds():
    """NPCtype constants of npc/npc.h: number -> name."""
    tokdiff, toks = _tokens('game/npc/npc.h')
    text = [t.text for t in toks]
    return {text[i + 4]: text[i + 2] for i in range(len(text) - 4)
            if text[i:i + 2] == ['constexpr', 'int'] and text[i + 2].startswith('NPCtype') and text[i + 3] == '='}


def coverage(names):
    """Merges the coverage files of the newest run of each scenario (build/regress/check or golden)."""
    hits, used = collections.defaultdict(collections.Counter), []
    for n in names:
        files = [p for p in (os.path.join(OUT, d, n, 'coverage.txt') for d in ('check', 'golden')) if os.path.exists(p)]
        if not files:
            print(f'{n}: no coverage file')
            continue
        path = max(files, key=os.path.getmtime)
        used.append(f'{n} ({os.path.basename(os.path.dirname(os.path.dirname(path)))})')
        with open(path, encoding='latin-1') as f:
            for line in f:
                kind, key, count = line.rstrip('\n').split('\t')
                hits[kind][key] += int(count)
    print('coverage of ' + ', '.join(used))
    npcs = npc_kinds()
    for kind in list(CHAINS) + list(NPC_KINDS):
        got = hits.pop(kind, collections.Counter())
        if kind in NPC_KINDS:
            names = set().union(*(chain_keys(*src) for src in NPC_KINDS[kind]))
            known, label = {k for k, name in npcs.items() if name in names}, lambda k: f'{npcs.get(k, "?")} ({k})'
            branch = dict.fromkeys(got, None)
        else:
            known, label = set().union(*(chain_keys(*src) for src in CHAINS[kind])), lambda k: k
            branch = {k: k.split('|')[0] if kind == '914' else k for k in got}
        reached = {branch[k] if branch[k] is not None else k for k in got}
        missing = sorted(known - reached)
        print(f'{kind}: {len(known & reached)} of {len(known)} keys hit')
        for k in sorted(got):
            extra = '' if (branch[k] if branch[k] is not None else k) in known else '  (no branch of its own)'
            print(f'    {label(k)}: {got[k]}{extra}')
        if missing:
            print(f'  not hit ({len(missing)}): ' + ', '.join(label(k) for k in missing))
    for kind, got in sorted(hits.items()):
        print(f'{kind}: (not a known chain) ' + ', '.join(f'{k}: {c}' for k, c in sorted(got.items())))


def selftest():
    import tempfile
    def trace(path, rows):
        with gzip.open(path, 'wt', encoding='latin-1', newline='\n') as f:
            for n, h, text in rows:
                f.write(f'{n} {h} 0 {hash(text) & 0xffff:x}\n' + ''.join(f'  {t}\n' for t in text))
                f.write(f'# marker {n}\n' if n % 3 == 0 else '')
    with tempfile.TemporaryDirectory() as tmp:
        a, b = os.path.join(tmp, 'a.gz'), os.path.join(tmp, 'b.gz')
        rows = [(n, 'p', ('x',)) for n in range(1, 10)]
        trace(a, rows)
        trace(b, rows)
        assert compare_traces(a, b) is None
        trace(b, rows[:4] + [(5, 'q', ('x',)), (6, 'p', ('y',))] + rows[6:])     # pixels at 5, text at 6
        d = compare_traces(a, b)
        assert (d['g'].n, d['last'].n, d['text'][0].n, d['g'].note, d['next']) == (5, 4, 6, (3, 'marker 3'), (6, 'marker 6')), d
        trace(b, rows[:7])                                                        # this run ended early
        d = compare_traces(a, b)
        assert (d['c'], d['last'].n, d['g_frames'], d['c_frames']) == (None, 7, 9, 7), d
    print('selftest passed')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('command', choices=('record', 'check', 'coverage', 'selftest'))
    ap.add_argument('scenarios', nargs='*')
    ap.add_argument('--exe', default=os.path.join(REPO, 'build', 'bin', 'scpcb.exe'))
    ap.add_argument('-j', type=int, default=4, help='scenarios run at once (default 4)')
    a = ap.parse_args()
    if a.command == 'selftest':
        selftest()
        return 0
    names = scenario_names(a.scenarios)
    if a.command == 'coverage':
        coverage(names)
        return 0
    exe = os.path.abspath(a.exe)
    for e in sorted({scenario_exe(n, exe) for n in names}):
        if not os.path.exists(e):
            sys.exit(f'regress: there is no {e}: build all targets first')
    start = time.time()
    failed, n = (record if a.command == 'record' else check)(names, exe, max(1, a.j))
    print(f'REGRESS: {"FAIL" if failed else "PASS"} {n - len(failed)}/{n} {" ".join(failed)}'.rstrip()
          + f' ({a.command}, {time.time() - start:.0f} s)')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
