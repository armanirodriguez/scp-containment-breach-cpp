#!/usr/bin/env python3
r"""Tests of extract.py. Python 3.11, standard library only.

    python test_extract.py [SNAPSHOT_ROOT]

Without an argument: every chain shape, every substitution, both scratch modes, a second batch on an
extracted tree, every refusal (each must write nothing), the proof against tampered results, and one case
per finding of the adversarial test rounds (t_round1, t_round2, t_round3, t_hardening1, t_hardening2, t_hardening3, t_hardening4, and t_trials for the trial
extractions: each fails on the tool as it was before its fix), and the analysis of M32 (t_analyse: one member per
case of the rule, --write, the refusals), all on small C++ inputs this file writes into a temporary directory.
With SNAPSHOT_ROOT (a checkout of commit 0f84260, the state the tool was last checked against; any later commit
has other chains): also "survey" on every dispatcher of src/game (must not crash, must account for every
branch, must find the known number of branches), a made-up job that takes every chain as a whole (planned
and proven, not written), and the example jobs of test_extract_jobs/ applied and verified on a copy of src. The snapshot
is only read.
The last output line is "extract_test: PASS", exit code 0; anything else is a failure.
"""
import contextlib
import copy
import io
import json
import os
import re
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import extract as X  # noqa: E402

TMP = None
COUNT = {'checks': 0, 'trees': 0}


def cpp(text):
    """A test source: four blanks of indentation are one tab."""
    return re.sub(r'^(?: {4})+', lambda m: '\t' * (len(m.group(0)) // 4), text.lstrip('\n'), flags=re.M)


def tree(files):
    COUNT['trees'] += 1
    root = os.path.join(TMP, 't%03d' % COUNT['trees'])
    for rel, text in files.items():
        path = os.path.join(root, rel)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'wb') as f:
            f.write(text if isinstance(text, bytes) else text.encode('utf-8'))
    return root


def state(root):
    out = {}
    for base, _, names in os.walk(root):
        for n in names:
            if n == 'job.json':
                continue
            with open(os.path.join(base, n), 'rb') as f:
                out[os.path.relpath(os.path.join(base, n), root).replace(os.sep, '/')] = f.read()
    return out


def text(root, rel):
    with open(os.path.join(root, rel), 'rb') as f:
        return f.read().decode('utf-8')


def edit(root, rel, old, new, count=1):
    s = text(root, rel)
    assert s.count(old) == count or (count is None and old in s), '%s: %d x %r' % (rel, s.count(old), old)
    with open(os.path.join(root, rel), 'wb') as f:
        f.write(s.replace(old, new).encode('utf-8'))


def clone(root):
    COUNT['trees'] += 1
    new = os.path.join(TMP, 't%03d' % COUNT['trees'])
    shutil.copytree(root, new)
    return new


def run(*argv):
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
        code = X.main([str(a) for a in argv])
    return code, out.getvalue()


def jobfile(root, job):
    path = os.path.join(root, 'job.json')
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(job, f, indent=1)
    return path


def J(base, **changes):
    """A copy of a job with fields set: handler__file='x' sets job['handler']['file']; None removes."""
    job = copy.deepcopy(base)
    for path, v in changes.items():
        *parts, last = path.split('__')
        d = job
        for k in parts:
            d = d.setdefault(k, {})
        if v is None:
            d.pop(last, None)
        else:
            d[last] = v
    return job


def check(cond, what, out=''):
    COUNT['checks'] += 1
    if not cond:
        print(out)
        raise AssertionError(what)


def last(out):
    return out.rstrip('\n').rsplit('\n', 1)[-1]


def line_of(src, marker):
    return src[:src.index(marker)].count('\n') + 1


def swap(src, old, new):
    """src with its one old replaced by new (both written like the test sources: four blanks are a tab)."""
    old, new = cpp(old), cpp(new)
    assert src.count(old) == 1, '%d x %r' % (src.count(old), old)
    return src.replace(old, new)


def proven(root, job, n, what):
    """apply must prove n branches; then verify from the two trees must agree. Returns (old tree, output)."""
    old = clone(root)
    code, out = run('apply', jobfile(root, job), root)
    check(code == 0 and last(out).startswith('EXTRACT: PROVEN %d branches' % n), '%s: apply is not PROVEN %d' % (what, n), out)
    code, out2 = run('verify', old, root, jobfile(root, job))
    check(code == 0 and last(out2) == last(out), '%s: verify of the two trees does not agree with apply' % what, out2)
    check(not [f for f in state(root) if f.endswith('.extract_tmp')], '%s: a temporary file is left' % what)
    return old, out


def refused(root, job, needle, what):
    """apply must refuse with a message that holds needle (or every part of it, if it is a tuple) and write
    nothing; verify must refuse too."""
    parts = (needle,) if isinstance(needle, str) else needle
    before = state(root)
    code, out = run('apply', jobfile(root, job), root)
    check(code == 1, '%s: exit code %r, 1 expected' % (what, code), out)
    check(last(out).startswith('EXTRACT: FAILED (refused'), '%s: the last line is not a refusal' % what, out)
    check(any(line.startswith('REFUSED: ') and all(x in line for x in parts) for line in out.splitlines()),
          '%s: no refusal with "%s"' % (what, '" ... "'.join(parts)), out)
    check(state(root) == before, '%s: a refused apply wrote something' % what, out)
    code, out = run('verify', root, root, jobfile(root, job))
    check(code == 1 and last(out).startswith('EXTRACT: FAILED (refused'), '%s: verify does not refuse' % what, out)


def failed(old, new, job, needle, what):
    code, out = run('verify', old, new, jobfile(new, job))
    check(code == 1 and last(out).startswith('EXTRACT: FAILED ('), '%s: verify did not fail' % what, out)
    check(needle in out, '%s: no failure with "%s"' % (what, needle), out)


# ------------------------------------------------------------------------------------------ flat chain

FLAT = cpp('''
// test input: a flat chain inside a loop
#include "game.h"

int helper(int a) {
    return a + 1;
}

void UpdateEvents() {
    int i = 0, temp = 0;
    float dist = 0.0f;
    std::string name;
    bbRef<Events> e, e2;
    int quiet = 0, other = 0;
    CatchErrors("Uncaught (UpdateEvents)");

    for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
        do { // flat else-if chain
            // the alpha event
            // (two comment lines)
            if (e->EventName == "alpha") { // trailing comment
                for (i = 0; i < 3; i++) {
                    if (i == temp) {
                        break;
                    }
                }
                dist = dist + 1.0f; // keep this comment
                break;
            }
            if (e->EventName == "beta" || e->EventName == "beta2") {
                if (e->done) {
                    break;
                }
                if (e->stop) {
                    goto bb_exit1;
                }
                if (e->quit) {
                    return;
                }
                name = "x";
                break;
                return; // dead
            }
            if (e->EventName == "gamma") {
                int i = 5;
                e->x = i + helper(quiet);
                e2 = e;
                break;
            }
            if (e->EventName == "173") {
                e->x = 1;
                break;
            }
        } while (0);
        other = other + 1;
    }
bb_exit1:
    CatchErrors("");
}
''')

FLAT_JOB = {
    'source': {'file': 'src/game/ev.cpp', 'function': 'UpdateEvents', 'key': 'e->EventName'},
    'branches': 'all',
    'handler': {'signature': 'static EventFlow NAME(bbRef<Events> &e, Game &g, EventScratch &s)', 'params': ['e'],
                'prefix': 'update', 'names': {'173': 'updateIntro'}, 'file': 'src/content/events/a.cpp',
                'files': {'gamma': 'src/content/events/gamma.cpp'},
                'includes': ['#include "game.h"', '#include "content/events/scratch.h"']},
    'scratch': {'struct': 'EventScratch', 'param': 's', 'mode': 'own', 'file': 'src/content/events/scratch.h',
                'includes': ['#include "game.h"']},
    'subst': {'end': 'return EventFlow::Next;', 'break': 'return EventFlow::Next;',
              'goto': {'bb_exit1': 'return EventFlow::StopAll;'}, 'return': 'return EventFlow::Quit;',
              'drop': [{'line': line_of(FLAT, 'return; // dead'), 'text': 'return;'}]},
    'replacement': 'if (const EventType *t = g.reg.events.find(e->EventName)) {\n\t\t\t\tif (t->update(e, g, s) == EventFlow::StopAll) goto bb_exit1;\n\t\t\t\tbreak;\n\t\t\t}',
    'register': {'file': 'src/content/events/register.cpp', 'function': 'registerEvents',
                 'signature': 'void registerEvents(Registries &reg)', 'includes': ['#include "game.h"'],
                 'line': 'reg.events.add("KEY", {.update = NAME});', 'alias': 'reg.events.alias("ALIAS", "KEY");'},
}

FLAT_A = cpp('''
#include "game.h"
#include "content/events/scratch.h"

// the alpha event
// (two comment lines)
static EventFlow updateAlpha(bbRef<Events> &e, Game &g, EventScratch &s) {
    int &i = s.i;
    int &temp = s.temp;
    float &dist = s.dist;
    // trailing comment
                for (i = 0; i < 3; i++) {
                    if (i == temp) {
                        break;
                    }
                }
                dist = dist + 1.0f; // keep this comment
                return EventFlow::Next;
}

static EventFlow updateBeta(bbRef<Events> &e, Game &g, EventScratch &s) {
    std::string &name = s.name;
                if (e->done) {
                    return EventFlow::Next;
                }
                if (e->stop) {
                    return EventFlow::StopAll;
                }
                if (e->quit) {
                    return EventFlow::Quit;
                }
                name = "x";
                return EventFlow::Next; // dead
}

static EventFlow updateIntro(bbRef<Events> &e, Game &g, EventScratch &s) {
                e->x = 1;
                return EventFlow::Next;
}
''')

FLAT_GAMMA = cpp('''
#include "game.h"
#include "content/events/scratch.h"

static EventFlow updateGamma(bbRef<Events> &e, Game &g, EventScratch &s) {
    bbRef<Events> &e2 = s.e2;
    int &quiet = s.quiet;
                int i = 5;
                e->x = i + helper(quiet);
                e2 = e;
                return EventFlow::Next;
}
''')

FLAT_SCRATCH = cpp('''
#pragma once
#include "game.h"

struct EventScratch {
    int i = 0;
    int temp = 0;
    float dist = 0.0f;
    std::string name;
    bbRef<Events> e2;
    int quiet = 0;
};
''')

FLAT_REGISTER = cpp('''
#include "game.h"

void registerEvents(Registries &reg) {
    reg.events.add("alpha", {.update = updateAlpha});
    reg.events.add("beta", {.update = updateBeta});
    reg.events.alias("beta2", "beta");
    reg.events.add("gamma", {.update = updateGamma});
    reg.events.add("173", {.update = updateIntro});
}
''')

FLAT_AFTER = cpp('''
void UpdateEvents() {
    EventScratch s;
    int &i = s.i;
    int &temp = s.temp;
    float &dist = s.dist;
    std::string &name = s.name;
    bbRef<Events> e;
    bbRef<Events> &e2 = s.e2;
    int &quiet = s.quiet;
    int other = 0;
    CatchErrors("Uncaught (UpdateEvents)");

    for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
        do { // flat else-if chain
            if (const EventType *t = g.reg.events.find(e->EventName)) {
                if (t->update(e, g, s) == EventFlow::StopAll) goto bb_exit1;
                break;
            }
        } while (0);
        other = other + 1;
    }
bb_exit1:
    CatchErrors("");
}
''')


def t_flat():
    root = tree({'src/game/ev.cpp': FLAT})
    old, out = proven(root, FLAT_JOB, 4, 'flat')
    check(text(root, 'src/content/events/a.cpp') == FLAT_A, 'flat: the handler file is not the expected text',
          text(root, 'src/content/events/a.cpp'))
    check(text(root, 'src/content/events/gamma.cpp') == FLAT_GAMMA, 'flat: handler.files', text(root, 'src/content/events/gamma.cpp'))
    check(text(root, 'src/content/events/scratch.h') == FLAT_SCRATCH, 'flat: the scratch struct', text(root, 'src/content/events/scratch.h'))
    check(text(root, 'src/content/events/register.cpp') == FLAT_REGISTER, 'flat: the registration', text(root, 'src/content/events/register.cpp'))
    check(text(root, 'src/game/ev.cpp').endswith(FLAT_AFTER), 'flat: the dispatcher', text(root, 'src/game/ev.cpp'))
    check(text(root, 'src/game/ev.cpp').startswith(FLAT[:FLAT.index('void UpdateEvents')]), 'flat: the rest of the source')
    # the report names every substitution with its place
    for needle in ('branch 2: "beta" "beta2"   old src/game/ev.cpp:%d-' % line_of(FLAT, 'if (e->EventName == "beta"'),
                   '-> updateBeta  src/content/events/a.cpp:',
                   'binds: i, temp, dist',
                   'break  old line %d, new line 23: break; -> "return EventFlow::Next;"' % (line_of(FLAT, 'if (e->done)') + 1),
                   'goto   old line %d, new line 26: goto bb_exit1; -> "return EventFlow::StopAll;"' % (line_of(FLAT, 'goto bb_exit1')),
                   'return old line %d, new line 29: return; -> "return EventFlow::Quit;"' % (line_of(FLAT, 'if (e->quit)') + 1),
                   'final  old line %d, new line 32: the break that ends the branch -> "return EventFlow::Next;"' % (line_of(FLAT, 'return; // dead') - 1),
                   'drop   old line %d, new line 32: return ; -> dropped' % line_of(FLAT, 'return; // dead'),
                   'substitutions: 4 final, 1 break, 1 goto, 1 return, 1 drop',
                   'totals: 4 branches, 5 keys'):
        check(needle in out, 'flat: the report lacks "%s"' % needle, out)
    return old, root


def t_flat_batches():
    """Two batches: the second finds the struct, the bound locals, the target file and the registration."""
    root = tree({'src/game/ev.cpp': FLAT})
    one = J(FLAT_JOB, branches=['beta2', '173'])
    proven(root, one, 2, 'batch 1')
    check('if (e->EventName == "alpha")' in text(root, 'src/game/ev.cpp') and '"beta"' not in text(root, 'src/game/ev.cpp'),
          'batch 1: what stays')
    mid = text(root, 'src/game/ev.cpp')
    check(mid.index('g.reg.events.find') > mid.index('dist = dist + 1.0f'), 'batch 1: the replacement stands where "beta" stood')
    two = J(FLAT_JOB, branches=['alpha', 'gamma'], replacement_placed=True, subst__drop=[])
    # the lookup of batch 1 is a branch without key now: the tool has to be told that it is the lookup
    refused(clone(root), J(two, replacement_placed=None), 'stands between the lookup and an extracted branch', 'batch 2 without replacement_placed')
    refused(clone(root), J(two, replacement='if (other) {\n}'), 'replacement_placed: 0 of the branches that stay are the replacement text',
            'replacement_placed without the branch')
    hazard = clone(root)
    edit(hazard, 'src/game/ev.cpp', '\t\t\tif (e->EventName == "gamma") {', '\t\t\tif (other == 7) {\n\t\t\t\tbreak;\n\t\t\t}\n\t\t\tif (e->EventName == "gamma") {')
    refused(hazard, two, 'stands between the lookup and an extracted branch', 'a test between the lookup and an extracted branch')
    for what, a, b, needle in (('a member changed its type', 'int i = 0;', 'float i = 0;', 'the member i of EventScratch has another type than the variable bound to it'),
                               ('a member is gone', '\tint i = 0;\n', '', 's.i is bound in UpdateEvents but EventScratch has no member i')):
        bad = clone(root)
        edit(bad, 'src/content/events/scratch.h', a, b)
        refused(bad, two, needle, 'batch 2: ' + what)
    old, out = proven(root, two, 2, 'batch 2')
    check('0 new: -' in out, 'batch 2: the struct needs nothing new', out)
    check(text(root, 'src/content/events/scratch.h') == FLAT_SCRATCH, 'batch 2: the scratch struct', text(root, 'src/content/events/scratch.h'))
    check(text(root, 'src/game/ev.cpp').endswith(FLAT_AFTER), 'batch 2: the dispatcher', text(root, 'src/game/ev.cpp'))
    reg = text(root, 'src/content/events/register.cpp')
    check([x.split('"')[1] for x in reg.splitlines() if 'reg.events' in x] == ['beta', 'beta2', '173', 'alpha', 'gamma'],
          'batch 2: the registration lines are appended in chain order', reg)
    a = text(root, 'src/content/events/a.cpp')
    check(a.index('updateBeta') < a.index('updateIntro') < a.index('updateAlpha'), 'batch 2: handlers are appended', a)
    # the first batch is no longer provable against the second state: the proof is of one step
    failed(old, root, one, 'EXTRACT: FAILED', 'batch 1 against the state after batch 2')


def t_flat_refs_and_crlf():
    """Mode refs on the flat chain, CRLF line ends, handlers and registration in one file."""
    job = J(FLAT_JOB, scratch__mode='refs', register__file='src/content/events/a.cpp', handler__files={})
    root = tree({'src/game/ev.cpp': FLAT.replace('\n', '\r\n')})
    proven(root, job, 4, 'flat refs')
    src = text(root, 'src/game/ev.cpp')
    check('\t\tEventScratch s{i, temp, dist, name, e2, quiet};\r\n\t\tdo { // flat else-if chain\r\n' in src, 'refs: the scratch object', src)
    check('int i = 0, temp = 0;' in src and 'int quiet = 0, other = 0;' in src, 'refs: the locals stay', src)
    check('\tint &i;\n\tint &temp;\n\tfloat &dist;\n\tstd::string &name;\n\tbbRef<Events> &e2;\n\tint &quiet;\n' in
          text(root, 'src/content/events/scratch.h').replace('\r\n', '\n'), 'refs: reference members', text(root, 'src/content/events/scratch.h'))
    a = text(root, 'src/content/events/a.cpp')
    check(a.index('updateIntro') < a.index('void registerEvents') and a.rstrip().endswith('}'), 'refs: handlers before the registration', a)
    for rel in ('src/game/ev.cpp', 'src/content/events/a.cpp', 'src/content/events/scratch.h'):
        s = text(root, rel)
        check('\r\n' in s and not re.search(r'(?<!\r)\n', s), 'crlf: %s has the line ends of the source' % rel, repr(s[:300]))


# -------------------------------------------------------------------------- else-if chain with selector

CON = cpp('''
#include "game.h"

void UpdateConsole() {
    std::string StrTemp;
    int n = 0;
    if (ConsoleOpen) {
        int args = Rand(3);
        // which command
        if (std::string sel = Lower(StrTemp); sel == "help" || sel == "?") {
            n = n + 1;
        } else if (sel == "quit") { // leaves
            if (n > args) {
                return;
            }
            StrTemp = "bye";
        } else if (sel == "noop") {
        } else if (sel == "last") {
            n = 0;
            return;
        } else {
            CreateConsoleMsg("Command not found.");
        }
        n = 0;
    }
}
''')

CON_JOB = {
    'source': {'file': 'src/game/con.cpp', 'function': 'UpdateConsole', 'key': 'sel'},
    'branches': 'all',
    'handler': {'signature': 'static bool NAME(Game &g, ConsoleScratch &scratch)', 'params': [], 'prefix': 'cmd',
                'names': {'help': 'cmdHelp'}, 'file': 'src/content/console/commands.cpp', 'includes': ['#include "game.h"']},
    'scratch': {'struct': 'ConsoleScratch', 'param': 'scratch', 'instance': 'cs', 'mode': 'refs',
                'file': 'src/content/console/commands.cpp'},
    'subst': {'end': 'return true;', 'return': 'return false;'},
    'replacement': 'if (std::string sel = Lower(StrTemp); const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}',
    'register': {'file': 'src/content/console/commands.cpp', 'function': 'registerConsole',
                 'signature': 'void registerConsole(Registries &reg)', 'line': 'reg.console.add("KEY", NAME);'},
}

CON_COMMANDS = cpp('''
#include "game.h"

struct ConsoleScratch {
    std::string &StrTemp;
    int &n;
    int &args;
};

// which command
static bool cmdHelp(Game &g, ConsoleScratch &scratch) {
    int &n = scratch.n;
            n = n + 1;
            return true;
}

static bool cmdQuit(Game &g, ConsoleScratch &scratch) {
    std::string &StrTemp = scratch.StrTemp;
    int &n = scratch.n;
    int &args = scratch.args;
    // leaves
            if (n > args) {
                return false;
            }
            StrTemp = "bye";
            return true;
}

static bool cmdNoop(Game &g, ConsoleScratch &scratch) {
    return true;
}

static bool cmdLast(Game &g, ConsoleScratch &scratch) {
    int &n = scratch.n;
            n = 0;
            return false;
}

void registerConsole(Registries &reg) {
    reg.console.add("help", cmdHelp);
    reg.console.add("?", cmdHelp);
    reg.console.add("quit", cmdQuit);
    reg.console.add("noop", cmdNoop);
    reg.console.add("last", cmdLast);
}
''')

CON_AFTER = cpp('''
    if (ConsoleOpen) {
        int args = Rand(3);
        ConsoleScratch cs{StrTemp, n, args};
        if (std::string sel = Lower(StrTemp); const ConsoleCommand *cmd = g.reg.console.find(sel)) {
            if (!cmd->run(g, cs)) return;
        } else {
            CreateConsoleMsg("Command not found.");
        }
        n = 0;
    }
}
''')


def t_elseif():
    root = tree({'src/game/con.cpp': CON})
    old, out = proven(root, CON_JOB, 4, 'elseif')
    check(text(root, 'src/content/console/commands.cpp') == CON_COMMANDS, 'elseif: handlers, struct and registration in one new file',
          text(root, 'src/content/console/commands.cpp'))
    check(text(root, 'src/game/con.cpp').endswith(CON_AFTER), 'elseif: the dispatcher', text(root, 'src/game/con.cpp'))
    for needle in ('end    old line', 'the end of the body -> "return true;"', 'return; -> "return false;"',
                   'substitutions: 3 end, 2 return'):
        check(needle in out, 'elseif: the report lacks "%s"' % needle, out)
    # a batch from the middle: the chain that stays is still a chain
    root = tree({'src/game/con.cpp': CON})
    job = J(CON_JOB, branches=['quit', 'noop'], replacement='if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}')
    proven(root, job, 2, 'elseif middle')
    src = text(root, 'src/game/con.cpp')
    check('\t\t\tn = n + 1;\n\t\t} else if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n'
          '\t\t} else if (sel == "last") {\n' in src, 'elseif middle: the chain that stays', src)
    # the first branch goes, no replacement: the init statement moves to the next test
    root = tree({'src/game/con.cpp': CON})
    proven(root, J(CON_JOB, branches=['help'], replacement=''), 1, 'elseif first')
    src = text(root, 'src/game/con.cpp')
    check('\t\tif (std::string sel = Lower(StrTemp); sel == "quit") { // leaves\n' in src, 'elseif first: the init statement stays', src)
    # the last branches go, no replacement: "else {" follows the one before
    root = tree({'src/game/con.cpp': CON})
    proven(root, J(CON_JOB, branches=['noop', 'last'], replacement=''), 2, 'elseif tail')
    src = text(root, 'src/game/con.cpp')
    check('\t\t\tStrTemp = "bye";\n\t\t} else {\n\t\t\tCreateConsoleMsg' in src, 'elseif tail: the else that stays', src)


# ----------------------------------------------------- else-if chain in a loop, series of ifs, single if

PICK = cpp('''
#include "game.h"

void PickItem(bbRef<Items> item) {
    int n = 0;
    for (n = 0; n < 10; n++) {
        if (item->name == "a") {
            n = 20;
            break;
        } else if (item->name == "b" || item->name == "c") {
            for (int k = 0; k < n; k++) {
                if (k == 3) {
                    break;
                }
                continue;
            }
            return;
        } else if (item->name == "d") {
            item->x = n;
        }
    }
}

void InitNewGame() {
    bbRef<Events> e;
    int zone = 0;
    for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {
        if (e->EventName == "a") {
            e->x = zone;
        }
        if (e->EventName == "b") {
            e->x = 2;
        }
        e->y = 0;
    }
    if (zone == 3) {
        zone = 4;
    }
}
''')

PICK_JOB = {
    'source': {'file': 'src/game/item.cpp', 'function': 'PickItem', 'key': 'item->name'},
    'branches': 'all',
    'handler': {'signature': 'static Flow NAME(bbRef<Items> &item, int &n)', 'params': ['item', 'n'], 'prefix': 'pick',
                'file': 'src/content/items/pick.cpp'},
    'subst': {'end': 'return Flow::Go;', 'break': 'return Flow::Stop;', 'return': 'return Flow::Quit;'},
    'replacement': 'if (const ItemType *t = find(item->name)) {\n\t\t\tFlow f = t->pick(item, n);\n\t\t\tif (f == Flow::Stop) break;\n\t\t\tif (f == Flow::Quit) return;\n\t\t}',
    'register': {'file': 'src/content/items/pick.cpp', 'function': 'registerPicks', 'signature': 'void registerPicks()',
                 'line': 'add("KEY", NAME);', 'alias': 'alias("ALIAS", "KEY");'},
}

PICK_FILE = cpp('''
static Flow pickA(bbRef<Items> &item, int &n) {
            n = 20;
            return Flow::Stop;
}

static Flow pickB(bbRef<Items> &item, int &n) {
            for (int k = 0; k < n; k++) {
                if (k == 3) {
                    break;
                }
                continue;
            }
            return Flow::Quit;
}

static Flow pickD(bbRef<Items> &item, int &n) {
            item->x = n;
            return Flow::Go;
}

void registerPicks() {
    add("a", pickA);
    add("b", pickB);
    alias("c", "b");
    add("d", pickD);
}
''')


def t_elseif_in_loop():
    """No scratch at all: everything the bodies use is a parameter. A break here leaves the dispatcher's loop."""
    root = tree({'src/game/item.cpp': PICK})
    old, out = proven(root, PICK_JOB, 3, 'elseif in a loop')
    check(text(root, 'src/content/items/pick.cpp') == PICK_FILE, 'elseif in a loop: the handlers', text(root, 'src/content/items/pick.cpp'))
    check('\tfor (n = 0; n < 10; n++) {\n\t\tif (const ItemType *t = find(item->name)) {\n\t\t\tFlow f = t->pick(item, n);\n'
          '\t\t\tif (f == Flow::Stop) break;\n\t\t\tif (f == Flow::Quit) return;\n\t\t}\n\t}\n}\n' in text(root, 'src/game/item.cpp'),
          'elseif in a loop: the dispatcher', text(root, 'src/game/item.cpp'))
    check('this break leaves the for at line' in out, 'elseif in a loop: the note about the break', out)
    refused(tree({'src/game/item.cpp': PICK}), J(PICK_JOB, subst__break=None), 'a break that leaves the chain and with it the for',
            'break out of the loop without subst.break')


SERIES_JOB = {
    'source': {'file': 'src/game/item.cpp', 'function': 'InitNewGame', 'key': 'e->EventName'},
    'branches': 'all',
    'handler': {'signature': 'static void NAME(bbRef<Events> &e, InitScratch &s)', 'params': ['e'], 'prefix': 'init',
                'file': 'src/content/events/init.cpp'},
    'scratch': {'struct': 'InitScratch', 'param': 's', 'mode': 'own', 'file': 'src/content/events/init.cpp'},
    'subst': {},
    'replacement': 'if (const EventType *t = find(e->EventName)) {\n\t\t\tt->init(e, s);\n\t\t}',
}


def t_series():
    root = tree({'src/game/item.cpp': PICK})
    old, out = proven(root, SERIES_JOB, 2, 'series')
    check('series of ifs: no body assigns "e -> EventName", a part of it or a name in it' in out, 'series: the note', out)
    check('the job has no "register": no registration line is written or checked' in out, 'series: the note about registration', out)
    src = text(root, 'src/game/item.cpp')
    check('\tbbRef<Events> e;\n\tInitScratch s;\n\tint &zone = s.zone;\n\tfor (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {\n'
          '\t\tif (const EventType *t = find(e->EventName)) {\n\t\t\tt->init(e, s);\n\t\t}\n\t\te->y = 0;\n\t}\n' in src, 'series: the dispatcher', src)
    check(text(root, 'src/content/events/init.cpp') == cpp('''
struct InitScratch {
    int zone = 0;
};

static void initA(bbRef<Events> &e, InitScratch &s) {
    int &zone = s.zone;
            e->x = zone;
}

static void initB(bbRef<Events> &e, InitScratch &s) {
            e->x = 2;
}
'''), 'series: handlers without registration', text(root, 'src/content/events/init.cpp'))
    # one if without else is a chain of one branch
    root = tree({'src/game/item.cpp': PICK})
    job = J(SERIES_JOB, source__key='zone', replacement='', handler__signature='static void NAME(int &zone)', handler__params=['zone'],
            scratch=None, handler__prefix='zone')
    proven(root, job, 1, 'single if')
    check(text(root, 'src/game/item.cpp').endswith('\t\te->y = 0;\n\t}\n}\n'), 'single if: the if is gone', text(root, 'src/game/item.cpp'))
    check('static void zone3(int &zone) {\n\t\tzone = 4;\n}\n' == text(root, 'src/content/events/init.cpp'), 'single if: the handler',
          text(root, 'src/content/events/init.cpp'))
    refused(tree({'src/game/item.cpp': PICK.replace('e->x = zone;', 'e->EventName = "b";')}), SERIES_JOB,
            'assigns "e -> EventName", a part of it or a name in it', 'series: a body assigns the key')


# ---------------------------------------------------------------------------------------------- switch

SWITCH = cpp('''
#include "game.h"

void UpdateNPCs() {
    int i = 0;
    float dist = 0.0f;
    bbRef<NPCs> n;
    for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
        switch (n->NPCtype) {
            case NPCtype173: { // the statue
                dist = 1.0f;
                switch (i) {
                    case 1:
                        i = 2;
                        break;
                    default:
                        break;
                }
                while (i > 0) {
                    i--;
                    if (i == 5) {
                        continue;
                    }
                }
                break;
            }
            case NPCtypeD:
            case NPCtypeClerk: {
                if (i == 0) {
                    break;
                }
                i = i + 1;
                break;
            }
            // the task force
            case NPCtypeMTF:
                UpdateMTFUnit(n);
                break;
            case 7:
                return;
            default: {
                i = 0;
                break;
            }
        }
    }
}
''')

SWITCH_JOB = {
    'source': {'file': 'src/game/npc.cpp', 'function': 'UpdateNPCs', 'key': 'n->NPCtype'},
    'branches': 'all',
    'handler': {'signature': 'static bool NAME(bbRef<NPCs> &n, NpcScratch &s)', 'params': ['n'], 'prefix': 'update',
                'names': {'7': 'updateSeven'}, 'file': 'src/content/npcs/npcs.cpp'},
    'scratch': {'struct': 'NpcScratch', 'param': 's', 'mode': 'own', 'file': 'src/content/npcs/scratch.h'},
    'subst': {'end': 'return true;', 'break': 'return true;', 'return': 'return false;'},
    'replacement': 'case NPCtype173:\n\t\t\tcase NPCtypeD:\n\t\t\tcase NPCtypeClerk:\n\t\t\tcase NPCtypeMTF:\n\t\t\tcase 7:\n\t\t\t\tif (!find(n->NPCtype)->update(n, s)) return;\n\t\t\t\tbreak;',
    'register': {'file': 'src/content/npcs/npcs.cpp', 'function': 'registerNpcs', 'signature': 'void registerNpcs()',
                 'line': 'add(KEY, NAME);', 'alias': 'alias(ALIAS, KEY);'},
}

SWITCH_FILE = cpp('''
static bool updateNPCtype173(bbRef<NPCs> &n, NpcScratch &s) {
    int &i = s.i;
    float &dist = s.dist;
    // the statue
                dist = 1.0f;
                switch (i) {
                    case 1:
                        i = 2;
                        break;
                    default:
                        break;
                }
                while (i > 0) {
                    i--;
                    if (i == 5) {
                        continue;
                    }
                }
                return true;
}

static bool updateNPCtypeD(bbRef<NPCs> &n, NpcScratch &s) {
    int &i = s.i;
                if (i == 0) {
                    return true;
                }
                i = i + 1;
                return true;
}

// the task force
static bool updateNPCtypeMTF(bbRef<NPCs> &n, NpcScratch &s) {
                UpdateMTFUnit(n);
                return true;
}

static bool updateSeven(bbRef<NPCs> &n, NpcScratch &s) {
                return false;
}

void registerNpcs() {
    add(NPCtype173, updateNPCtype173);
    add(NPCtypeD, updateNPCtypeD);
    alias(NPCtypeClerk, NPCtypeD);
    add(NPCtypeMTF, updateNPCtypeMTF);
    add(7, updateSeven);
}
''')


def t_switch():
    root = tree({'src/game/npc.cpp': SWITCH})
    old, out = proven(root, SWITCH_JOB, 4, 'switch')
    check(text(root, 'src/content/npcs/npcs.cpp') == SWITCH_FILE, 'switch: the handlers', text(root, 'src/content/npcs/npcs.cpp'))
    check(text(root, 'src/game/npc.cpp').endswith(cpp('''
    for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {
        switch (n->NPCtype) {
            case NPCtype173:
            case NPCtypeD:
            case NPCtypeClerk:
            case NPCtypeMTF:
            case 7:
                if (!find(n->NPCtype)->update(n, s)) return;
                break;
            default: {
                i = 0;
                break;
            }
        }
    }
}
''')), 'switch: the dispatcher', text(root, 'src/game/npc.cpp'))
    # one case out of the middle, nothing in its place
    root = tree({'src/game/npc.cpp': SWITCH})
    proven(root, J(SWITCH_JOB, branches=['NPCtypeClerk'], replacement=''), 1, 'switch middle')
    src = text(root, 'src/game/npc.cpp')
    check('\t\t\t\tbreak;\n\t\t\t}\n\t\t\t// the task force\n\t\t\tcase NPCtypeMTF:\n' in src and 'NPCtypeD' not in src, 'switch middle: what stays', src)
    # the whole statement replaced
    root = tree({'src/game/npc.cpp': swap(SWITCH, '            default: {\n                i = 0;\n                break;\n            }\n', '')})
    proven(root, J(SWITCH_JOB, replace_chain=True, replacement='if (!find(n->NPCtype)->update(n, s)) return;'), 4, 'switch replaced')
    check(text(root, 'src/game/npc.cpp').endswith('\tfor (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {\n'
                                                   '\t\tif (!find(n->NPCtype)->update(n, s)) return;\n\t}\n}\n'),
          'switch replaced: the dispatcher', text(root, 'src/game/npc.cpp'))
    refused(tree({'src/game/npc.cpp': SWITCH}), J(SWITCH_JOB, replace_chain=True), 'replace_chain: 1 of the 5 branches stay (default)',
            'replace_chain with a default')


# ------------------------------------------------------------------------- which names a body mentions

MENTIONS = cpp('''
void F(int key) {
    int a = 0, b = 0, c = 0, d = 0, k = 0, m = 0, n = 0, u = 0, v = 0, w = 0;
    bbRef<Items> o;
    if (key == 1) {
        a * b;
        for (int c = 0; c < 3; c++) {
            k = c;
        }
        {
            int d = 1;
            d++;
        }
        o->m = Q::m + o.m;
        if (int n = k; n > 0) {
            n--;
        }
        try {
            u++;
        } catch (Err &v) {
            v.show();
        }
        auto f = [=]() { return w; };
    } else if (key == 2) {
        {
            int d = 1;
            d++;
        }
        d = 2;
        switch (c) {
            case 1: {
                int m = 0;
                m++;
                break;
            }
            default:
                n = v;
        }
    }
}
''')

MENTIONS_JOB = {
    'source': {'file': 'src/game/m.cpp', 'function': 'F', 'key': 'key'},
    'branches': 'all',
    'handler': {'signature': 'static void NAME(Scratch &s)', 'params': [], 'prefix': 'on', 'names': {'1': 'onOne', '2': 'onTwo'},
                'file': 'src/content/m.cpp'},
    'scratch': {'struct': 'Scratch', 'param': 's', 'mode': 'own', 'file': 'src/content/m.cpp'},
    'subst': {},
    'replacement': 'lookup(key)(s);',
}


def t_mentions():
    """Shadowing: block scopes, for / if / catch heads; member names; an expression that looks like a declaration."""
    root = tree({'src/game/m.cpp': MENTIONS})
    old, out = proven(root, MENTIONS_JOB, 2, 'mentions')
    for needle in ('binds: a, b, k, u, w, o\n', 'binds: c, d, n, v\n',
                   'new: int a = 0; int b = 0; int c = 0; int d = 0; int k = 0; int n = 0; int u = 0; int v = 0; int w = 0; bbRef<Items> o;\n'):
        check(needle in out, 'mentions: the report lacks "%s"' % needle.strip(), out)
    check('\tScratch s;\n\tint &a = s.a;\n\tint &b = s.b;\n\tint &c = s.c;\n\tint &d = s.d;\n\tint &k = s.k;\n\tint m = 0;\n\tint &n = s.n;\n'
          in text(root, 'src/game/m.cpp'), 'mentions: m stays a plain local between the bound ones', text(root, 'src/game/m.cpp'))


# -------------------------------------------------------------------------------------------- refusals

def flat_refusal(what, needle, old=None, new=None, files=None, also=None, **changes):
    src = FLAT if old is None else swap(FLAT, old, new)
    if also:
        src = swap(src, *also)
    job = J(FLAT_JOB, **changes)
    if old is not None and 'subst__drop' not in changes:
        job['subst']['drop'] = [{'line': line_of(src, 'return; // dead'), 'text': 'return;'}]
    all_files = {'src/game/ev.cpp': src}
    all_files.update(files or {})
    refused(tree(all_files), job, needle, what)


def t_refusals():
    R = flat_refusal
    # keys and conditions
    R('duplicate key', 'the key "alpha" appears in 2 branches', 'e->EventName == "gamma"', 'e->EventName == "alpha"')
    R('duplicate key in a branch that stays', 'the key "alpha" appears in 2 branches', 'e->EventName == "gamma"',
      'e->EventName == "alpha"', branches=['alpha'], subst__drop=[])
    R('impure condition', 'is not extractable by key', 'e->EventName == "gamma"', 'e->EventName == "gamma" && quiet == 0',
      branches=['gamma'], subst__drop=[])
    # (branches "all" leaves such a branch behind; here it stands between extracted ones)
    R('impure condition: another variable', 'stays, its condition is not a pure key comparison', 'e->EventName == "gamma"', 'e2->EventName == "gamma"')
    R('impure condition: !=', 'stays, its condition is not a pure key comparison', 'e->EventName == "gamma"', 'e->EventName != "gamma"')
    R('key that is no constant', 'stays, its condition is not a pure key comparison', 'e->EventName == "gamma"', 'e->EventName == name')
    R('impure branch between extracted ones', 'stays, its condition is not a pure key comparison',
      'e->EventName == "gamma"', 'e->EventName == "gamma" && quiet == 0', branches=['alpha', '173'], subst__drop=[])
    R('unknown key', 'no branch of the chain has the key "nosuch"', branches=['nosuch'], subst__drop=[])
    R('no such chain', 'has 0 chains on the key "e->Other"', source__key='e->Other')
    R('no such function', 'no function Nowhere', source__function='Nowhere')
    R('no such file', 'no file src/game/none.cpp', source__file='src/game/none.cpp')
    # how a branch ends
    R('fallthrough', 'no break, return or goto at its end: it falls through into the next test',
      '                e2 = e;\n                break;\n', '                e2 = e;\n')
    R('label', 'the label "again"', 'name = "x";', 'again:\n                name = "x";')
    R('goto without substitution', '"goto bb_exit1;" (subst.goto has no "bb_exit1")', subst__goto={})
    R('return without substitution', '"return;" that ends UpdateEvents (no subst.return)', subst__return=None)
    R('break without substitution', 'a break that leaves the chain (no subst.break)', subst__break=None)
    R('return with a value', 'a return with a value', 'e->x = 1;', 'if (e->x) {\n                    return 3;\n                }')
    R('continue in a flat chain', '"continue" that leaves the do-while(0) of the flat chain', 'e->x = 1;',
      'if (e->x) {\n                    continue;\n                }')
    R('static local', 'a static local', 'int i = 5;', 'static int i = 5;')
    R('thread_local', 'a thread_local local', 'int i = 5;', 'thread_local int i = 5;')
    R('co_return', 'co_return', 'e->x = 1;', 'co_return;')
    # what could see the function it stands in
    R('__func__', '__func__: its value follows the function or the line', 'name = "x";', 'name = __func__;')
    R('__LINE__', '__LINE__: its value follows the function or the line', 'e->x = 1;', 'e->x = __LINE__;')
    R('__FILE__', '__FILE__', 'name = "x";', 'name = __FILE__;')
    R('macro with __LINE__', 'the macro HERE: its body holds __LINE__', 'e->x = 1;', 'e->x = HERE;',
      files={'src/game/game.h': '#define HERE (__LINE__ + 1)\n'})
    R('macro with a jump', 'the macro LEAVE: its body holds return', 'e->x = 1;', 'LEAVE(e->x);',
      files={'src/game/game.h': '#define LEAVE(x) if (x) return\n'})
    R('macro with a dispatcher variable', 'the macro BUMP: its body holds dist', 'e->x = 1;', 'BUMP();',
      files={'src/game/game.h': '#define BUMP() (dist += 1.0f)\n'})
    R('macro through a macro', 'the macro OUTER: it uses the macro HERE: its body holds __LINE__', 'e->x = 1;', 'e->x = OUTER;',
      files={'src/game/game.h': '#define HERE (__LINE__ + 1)\n#define OUTER (HERE * 2)\n'})
    R('lambda by reference', 'a lambda that captures by reference and mentions dist', 'e->x = 1;',
      'auto f = [&]() { dist = 2.0f; };\n                f();')
    R('preprocessor directive', 'a preprocessor directive inside', 'e->x = 1;', '#ifdef X\n                e->x = 1;\n#endif')
    R('comment inside a substituted statement', 'a comment inside the statement "goto bb_exit1 ;"', 'goto bb_exit1;',
      'goto /* out */ bb_exit1;')
    # dispatcher variables no handler can get
    R('initialiser that is not a literal (own)', 'which no handler can get: its initialiser "helper(2)" is not made of literals',
      'float dist = 0.0f;', 'float dist = helper(2);')
    R('array', 'which no handler can get', 'float dist = 0.0f;', 'float dist[4];',)
    R('auto', 'which no handler can get: declared auto', 'float dist = 0.0f;', 'auto dist = 0.0f;')
    R('static dispatcher local', 'which no handler can get: declared static', 'float dist = 0.0f;', 'static float dist = 0.0f;')
    R('declaration the tool cannot read', 'which no handler can get: declared in a statement the tool cannot read',
      'float dist = 0.0f;', 'float (*dist)(int) = nullptr;')
    R('reference (own)', 'which no handler can get: a reference', 'float dist = 0.0f;', 'float &dist = Global;')
    R('declared in another block (own)', 'which no handler can get: declared in another block than the scratch object',
      '        do { // flat else-if chain', '        int inner = 0;\n        do { // flat else-if chain', also=('e->x = 1;', 'e->x = inner;'))
    R('loop variable of a for head (own)', 'which no handler can get: declared in the head of an enclosing statement',
      'for (e = bbFirst<Events>(); e != nullptr; e = bbAfter(e)) {', 'for (int k = 0; e != nullptr; e = bbAfter(e)) {',
      also=('e->x = 1;', 'e->x = k;'))
    R('parameter of the signature that is not in handler.params', 'mentions g, which is a parameter of the handler but is not in handler.params',
      'e->x = 1;', 'e->x = g;')
    R('handler.params names nothing', 'handler.params names "g", but UpdateEvents has no parameter or local "g"', handler__params=['e', 'g'])
    R('name of a handler', 'mentions updateAlpha, the name of a handler', 'e->x = 1;', 'e->x = updateAlpha;')
    R('top-level declaration of a bound name', 'uses the i of UpdateEvents and also declares a i at its top level',
      'int i = 5;', 'i = 4;\n                int i = 5;')
    R('top-level declaration of a parameter name', 'declares a g at its top level, and the handler has a parameter g',
      'int i = 5;', 'int i = 5;\n                int g = 5;')
    R('substitution mentions a shadowed name', 'the substitution "return i;" mentions i, and the branch "gamma" declares a i of its own',
      subst__end='return i;')
    R('scratch object name is a variable', 'already has a variable s that is not a EventScratch', 'int quiet = 0, other = 0;',
      'int quiet = 0, other = 0, s = 0;')
    R('scratch object name is used elsewhere', 'already uses the name s, which the scratch object would take', 'CatchErrors("");',
      'int s = 3;\n    CatchErrors("");')
    R('bodies need a scratch struct', 'which no handler can get: the job has no scratch struct', scratch=None)
    # names and files
    R('rule cannot name the key', 'the rule cannot name the key "173" (it gives "173")', handler__names={}, handler__prefix='')
    R('two keys, one name', 'both give the handler name updateAlpha', handler__names={'173': 'updateAlpha'})
    R('handler exists in the target file', 'src/content/events/a.cpp already declares updateAlpha',
      files={'src/content/events/a.cpp': 'static int updateAlpha = 0;\n'})
    R('source is a target', 'the source file src/game/ev.cpp is also a target file', handler__file='src/game/ev.cpp')
    R('registration function missing', 'has no function registerEvents, and the job has no register.signature',
      register__signature=None, files={'src/content/events/register.cpp': '#include "game.h"\n'})
    R('two registration functions', 'has 2 functions registerEvents',
      files={'src/content/events/register.cpp': 'void registerEvents(int) {\n}\nvoid registerEvents(Registries &reg) {\n}\n'})
    R('registration function in a namespace', 'stands inside a namespace block',
      files={'src/content/events/register.cpp': 'namespace x {\nvoid registerEvents(Registries &reg) {\n}\n}\n'})
    R('struct that is not plain', 'has something that is not one plain data member',
      files={'src/content/events/scratch.h': 'struct EventScratch {\n\tint i = 0;\n\tvoid f();\n};\n'})
    R('struct member of another type (refs)', 'the member i of EventScratch has another type than the variable', scratch__mode='refs',
      files={'src/content/events/scratch.h': 'struct EventScratch {\n\tfloat &i;\n};\n'})
    R('struct member that is no reference (refs)', 'the member i of EventScratch has another type than the variable', scratch__mode='refs',
      files={'src/content/events/scratch.h': 'struct EventScratch {\n\tint i = 0;\n};\n'})
    R('struct that has the member already (own)', 'it is a plain local, and EventScratch already has a member i',
      files={'src/content/events/scratch.h': 'struct EventScratch {\n\tint i = 0;\n};\n'})
    R('two structs of the name', '2 definitions of EventScratch',
      files={'src/content/events/scratch.h': 'struct EventScratch {\n\tint a = 0;\n};\nstruct EventScratch {\n\tint b = 0;\n};\n'})
    # substitutions the job lists
    R('drop of a reachable statement', 'does not directly follow an unconditional break, return, goto or continue',
      subst__drop=[{'line': line_of(FLAT, 'name = "x";')}])
    R('drop of a line that has no statement', 'subst.drop: no statement "return;" starts at line 3', subst__drop=[{'line': 3, 'text': 'return;'}])
    R('drop with another text', 'subst.drop: no statement "break;" starts at line', subst__drop=[{'line': line_of(FLAT, 'return; // dead'), 'text': 'break;'}])
    R('replace_chain with branches that stay', 'replace_chain: 2 of the 4 branches stay', branches=['alpha', 'gamma'], subst__drop=[], replace_chain=True)

    # else-if chains
    def E(what, needle, old=None, new=None, **changes):
        src = CON if old is None else swap(CON, old, new)
        refused(tree({'src/game/con.cpp': src}), J(CON_JOB, **changes), needle, what)
    E('initialiser that is not a literal: fine in refs, the selector is not', 'which no handler can get: the selector of the chain itself',
      'StrTemp = "bye";', 'StrTemp = sel;')
    E('comment between else and if', 'a comment between "else" and "if"', '} else if (sel == "noop") {', '} else /* x */ if (sel == "noop") {')
    E('the init statement would go', 'the first branch goes and with it the init statement', branches=['help'],
      replacement='if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t}')
    E('impure branch between extracted ones', 'stays, its condition is not a pure key comparison', 'sel == "noop"', 'sel == "noop" && n > 0',
      branches=['help', 'last'])
    E('impure branch extracted', 'is not extractable by key', 'sel == "noop"', 'sel == "noop" && n > 0', branches=['noop'])
    E('own mode cannot carry what refs mode can', 'its initialiser "Rand(3)" is not made of literals (mode "refs" can carry it)', scratch__mode='own')
    E('scratch.instance is a variable of another type', 'already has a variable n that is not a ConsoleScratch', scratch__instance='n')
    E('duplicate key in one else-if chain', 'the key "help" appears in 2 branches', 'sel == "noop"', 'sel == "help"')
    E('two chains on one key', 'has 2 chains on the key "sel"', '    if (ConsoleOpen) {',
      '    if (std::string sel = StrTemp; sel == "x") {\n        n = 1;\n    }\n    if (ConsoleOpen) {')

    # switches
    def S(what, needle, old=None, new=None, **changes):
        src = SWITCH if old is None else swap(SWITCH, old, new)
        refused(tree({'src/game/npc.cpp': src}), J(SWITCH_JOB, **changes), needle, what)
    S('case that falls through', 'no break, return or goto at its end: it falls through into the next case',
      '                UpdateMTFUnit(n);\n                break;\n', '                UpdateMTFUnit(n);\n')
    S('case label in a nested block', 'a case label inside a nested block', '                i = i + 1;\n',
      '                if (i == 1) {\n                    case 9:\n                    i = 3;\n                }\n')
    S('duplicate case', 'the key 7 appears in 2 branches', 'case NPCtypeMTF:', 'case 7:')
    S('case that shares its body with default', 'is not extractable by key', '            case 7:\n                return;\n            default: {',
      '            case 7:\n            default: {', branches=['7'])
    S('case label that is not one constant', 'is not extractable by key', 'case NPCtypeClerk:', 'case 3 + 4:', branches=['NPCtypeD'])
    S('statement before the first case', 'a statement before the first case label', '            case NPCtype173: { // the statue',
      '            i = 1;\n            case NPCtype173: { // the statue')

    # the job file itself: exit code 2, nothing written
    root = tree({'src/game/ev.cpp': FLAT})
    before = state(root)
    for what, job, needle in (
            ('unknown field', J(FLAT_JOB, extra=1), 'unknown field "extra"'),
            ('unknown field in a group', J(FLAT_JOB, subst__continue='x'), 'unknown field "subst.continue"'),
            ('signature without NAME', J(FLAT_JOB, handler__signature='static void f(Game &g)'), 'handler.signature has no NAME'),
            ('handler.params that is no parameter', J(FLAT_JOB, handler__params=['e', 'zz']), 'which is no parameter of handler.signature'),
            ('scratch.param that is no parameter', J(FLAT_JOB, scratch__param='zz'), 'is no parameter of handler.signature'),
            ('scratch.mode', J(FLAT_JOB, scratch__mode='both'), 'scratch.mode must be "own" or "refs"'),
            # paths that would leave the tree (they point into the test's own temporary directory)
            ('absolute path', J(FLAT_JOB, handler__file=os.path.join(TMP, 'outside', 'a.cpp').replace('\\', '/')), 'must be relative to the tree'),
            ('path with ..', J(FLAT_JOB, scratch__file='../outside/scratch.h'), 'must be relative to the tree'),
            ('path with .. inside', J(FLAT_JOB, register__file='src/../../outside/r.cpp'), 'must be relative to the tree'),
            ('path with a backslash', J(FLAT_JOB, handler__files={'gamma': '..\\outside\\g.cpp'}), 'must be relative to the tree'),
            ('path from the root', J(FLAT_JOB, handler__file='/outside/a.cpp'), 'must be relative to the tree'),
            ('missing field', J(FLAT_JOB, source__function=None), '"source.function" is missing')):
        code, out = run('apply', jobfile(root, job), root)
        check(code == 2 and last(out).startswith('EXTRACT: ERROR') and needle in out, 'job file: %s' % what, out)
        check(not os.path.exists(os.path.join(TMP, 'outside')), 'job file: %s: something was written outside the tree' % what)
    code, out = run('apply', os.path.join(root, 'nojob.json'), root)
    check(code == 2 and last(out).startswith('EXTRACT: ERROR'), 'job file that does not exist', out)
    code, out = run('nonsense')
    check(code == 2, 'unknown command', out)
    check(state(root) == before, 'a usage error wrote something')


# ---------------------------------------------------------------------------- the proof and tampering

def t_tamper():
    base = tree({'src/game/ev.cpp': FLAT})
    old, _ = proven(base, FLAT_JOB, 4, 'tamper base')
    A, G, S, R, SRC = ('src/content/events/a.cpp', 'src/content/events/gamma.cpp', 'src/content/events/scratch.h',
                       'src/content/events/register.cpp', 'src/game/ev.cpp')

    def T(what, needle, rel, a, b, count=1):
        new = clone(base)
        edit(new, rel, a, b, count)
        failed(old, new, FLAT_JOB, needle, what)

    def ok(what, rel, a, b, count=1):
        new = clone(base)
        edit(new, rel, a, b, count)
        code, out = run('verify', old, new, jobfile(new, FLAT_JOB))
        check(code == 0 and last(out).startswith('EXTRACT: PROVEN 4 branches'), '%s: must still be proven' % what, out)

    T('a number of a body', 'handler updateAlpha (', A, 'dist + 1.0f', 'dist + 1.5f')
    T('an operator of a body', 'handler updateAlpha (', A, 'i < 3', 'i <= 3')
    T('a comment of a body', 'handler updateAlpha (', A, '// keep this comment', '// keep that comment')
    T('a comment of a body removed', 'handler updateAlpha (', A, ' // keep this comment', '')
    T('the comment above a branch', 'handler updateAlpha (', A, '// (two comment lines)\n', '')
    T('a statement added to a body', 'handler updateIntro (', A, 'e->x = 1;', 'e->x = 1;\n\te->y = 1;')
    T('a statement removed from a body', 'handler updateBeta (', A, '\t\t\t\tname = "x";\n', '')
    T('a substitution with another text', 'handler updateBeta (', A, 'return EventFlow::StopAll;', 'return EventFlow::Next;')
    T('a substitution that was not made', 'handler updateBeta (', A, 'return EventFlow::Quit;', 'return;')
    T('the dropped statement is back', 'handler updateBeta (', A, ' // dead', '\n\t\t\t\treturn; // dead')
    T('a binding removed', 'handler updateAlpha (', A, '\tint &temp = s.temp;\n', '')
    T('a binding added', 'handler updateIntro (', A, 'Game &g, EventScratch &s) {\n\t\t\t\te->x = 1;', 'Game &g, EventScratch &s) {\n\tint &i = s.i;\n\t\t\t\te->x = 1;')
    T('a binding to another member', 'handler updateAlpha (', A, 'int &temp = s.temp;', 'int &temp = s.i;')
    T('a binding by value', 'handler updateAlpha (', A, 'float &dist = s.dist;', 'float dist = s.dist;')
    T('another signature', 'handler updateIntro (', A, 'updateIntro(bbRef<Events> &e, Game &g', 'updateIntro(bbRef<Events> e, Game &g')
    T('two bodies swapped', 'handler updateGamma (', G, 'e2 = e;', 'e2 = e;\n\te->x = 1;')
    T('a handler is missing', 'updateIntro', A, 'static EventFlow updateIntro(bbRef<Events> &e, Game &g, EventScratch &s) {\n'
      '\t\t\t\te->x = 1;\n\t\t\t\treturn EventFlow::Next;\n}\n', '')
    T('a handler renamed', 'updateAlpha', A, 'updateAlpha', 'updateAlfa')
    T('something else in a target file', 'without the handlers', A, '#include "content/events/scratch.h"\n',
      '#include "content/events/scratch.h"\nstatic int extra = 0;\n')
    T('an include line of a new file removed', 'src/content/events/a.cpp', A, '#include "content/events/scratch.h"\n', '')
    T('a target file that cannot be read', 'NEW cannot be read', G, 'static EventFlow updateGamma', 'namespace x {\nstatic EventFlow updateGamma')
    T('a handler inside a namespace', 'the handler updateGamma stands inside a namespace block', G,
      'static EventFlow updateGamma(bbRef<Events> &e, Game &g, EventScratch &s) {\n\tbbRef<Events> &e2 = s.e2;\n\tint &quiet = s.quiet;\n'
      '\t\t\t\tint i = 5;\n\t\t\t\te->x = i + helper(quiet);\n\t\t\t\te2 = e;\n\t\t\t\treturn EventFlow::Next;\n}\n',
      'namespace x {\nstatic EventFlow updateGamma(bbRef<Events> &e, Game &g, EventScratch &s) {\n\tbbRef<Events> &e2 = s.e2;\n\tint &quiet = s.quiet;\n'
      '\t\t\t\tint i = 5;\n\t\t\t\te->x = i + helper(quiet);\n\t\t\t\te2 = e;\n\t\t\t\treturn EventFlow::Next;\n}\n}\n')
    T('a registration line removed', 'registerEvents', R, '\treg.events.alias("beta2", "beta");\n', '')
    T('a registration line with another handler', 'registerEvents', R, '{.update = updateGamma}', '{.update = updateAlpha}')
    T('registration lines in another order', 'registerEvents', R, '\treg.events.add("gamma", {.update = updateGamma});\n\treg.events.add("173", {.update = updateIntro});\n',
      '\treg.events.add("173", {.update = updateIntro});\n\treg.events.add("gamma", {.update = updateGamma});\n')
    T('a registration line added', 'registerEvents', R, '}\n', '\treg.events.add("delta", {.update = updateAlpha});\n}\n')
    T('a member with another initial value', 'EventScratch', S, 'int temp = 0;', 'int temp = 1;')
    T('a member with another type', 'EventScratch', S, 'float dist = 0.0f;', 'double dist = 0.0f;')
    T('a member removed', 'EventScratch', S, '\tint quiet = 0;\n', '')
    T('a member added', 'EventScratch', S, '\tint quiet = 0;\n', '\tint quiet = 0;\n\tint more = 0;\n')
    T('members in another order', 'EventScratch', S, '\tint i = 0;\n\tint temp = 0;\n', '\tint temp = 0;\n\tint i = 0;\n')
    T('another function of the source changed', SRC, SRC, 'return a + 1;', 'return a + 2;')
    T('a comment of the source changed', SRC, SRC, '// test input: a flat chain inside a loop', '// test input')
    T('the replacement changed', SRC, SRC, '== EventFlow::StopAll) goto bb_exit1;', '!= EventFlow::StopAll) goto bb_exit1;')
    T('a statement of the dispatcher changed', SRC, SRC, 'other = other + 1;', 'other = other + 2;')
    T('a dispatcher binding dropped', SRC, SRC, '\tint &quiet = s.quiet;\n', '')
    T('a dispatcher local that is not bound to the struct', SRC, SRC, 'int &temp = s.temp;', 'int temp = 0;')
    T('a branch left in the source', SRC, SRC, '\t\t} while (0);', '\t\t\tif (e->EventName == "173") {\n\t\t\t\te->x = 1;\n\t\t\t\tbreak;\n\t\t\t}\n\t\t} while (0);')
    new = clone(base)
    shutil.copy(os.path.join(old, 'src/game/ev.cpp'), os.path.join(new, 'src/game/ev.cpp'))
    failed(old, new, FLAT_JOB, SRC, 'the source was not changed at all')
    new = clone(base)
    os.remove(os.path.join(new, G))
    failed(old, new, FLAT_JOB, 'gamma.cpp', 'a target file is missing')
    failed(old, old, FLAT_JOB, 'EXTRACT: FAILED', 'NEW is OLD')
    # the job is part of the claim: another job does not verify
    new = clone(base)
    failed(old, new, J(FLAT_JOB, subst__end='return EventFlow::StopAll;'), 'handler updateAlpha (', 'verified with another subst.end')
    failed(old, new, J(FLAT_JOB, handler__prefix='on'), 'onAlpha', 'verified with another name rule')
    failed(old, new, J(FLAT_JOB, register__line='reg.events.add("KEY", NAME);'), 'registerEvents', 'verified with another registration pattern')
    # what does not matter: layout, and files the job does not name
    ok('reformatted handlers', A, '\t\t\t\t', '\t', None)
    ok('one line', G, '\n\t\t\t\te2 = e;\n', ' e2 = e;\n')
    ok('blank lines', SRC, 'EventScratch s;\n', 'EventScratch s;\n\n\n')
    new = clone(base)
    with open(os.path.join(new, 'src/game/unrelated.cpp'), 'w') as f:
        f.write('int unrelated = 0;\n')
    code, out = run('verify', old, new, jobfile(new, FLAT_JOB))
    check(code == 0, 'a file the job does not name is not compared', out)
    # ">>" is not "> >": tokens, not characters
    T('a token split in two', 'handler updateAlpha (', A, 'i++', 'i+ +')

    # else-if: the head of a branch that stays, and the chain itself
    cbase = tree({'src/game/con.cpp': CON})
    job = J(CON_JOB, branches=['quit', 'noop'], replacement='if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}')
    cold, _ = proven(cbase, job, 2, 'tamper elseif base')
    for what, a, b in (('the condition of a branch that stays', 'sel == "last"', 'sel == "least"'),
                       ('an else dropped', '} else if (sel == "last") {', '}\n\t\tif (sel == "last") {'),
                       ('the scratch object lacks a variable', 'ConsoleScratch cs{StrTemp, n, args};', 'ConsoleScratch cs{StrTemp, n};'),
                       ('the scratch object moved', '\t\tConsoleScratch cs{StrTemp, n, args};\n', '')):
        new = clone(cbase)
        edit(new, 'src/game/con.cpp', a, b)
        failed(cold, new, job, 'src/game/con.cpp', what)
    new = clone(cbase)
    edit(new, 'src/content/console/commands.cpp', '\tint &args;\n', '\tint args;\n')
    failed(cold, new, job, 'ConsoleScratch', 'a reference member made a value')


# ------------------------------------------------------------------------------------------- survey

def t_survey():
    root = tree({'ev.cpp': FLAT, 'con.cpp': CON, 'npc.cpp': SWITCH, 'item.cpp': PICK})
    code, out = run('survey', os.path.join(root, 'ev.cpp'), 'UpdateEvents', 'e->EventName')
    check(code == 0 and last(out) == 'SURVEY: 1 chain in UpdateEvents of ev.cpp', 'survey flat', out)
    for needle in ('chain 0: flat on "e -> EventName", lines %d-%d, 4 branches, inside the for at line %d'
                   % (line_of(FLAT, 'do { //'), line_of(FLAT, '} while (0);'), line_of(FLAT, 'for (e = ')),
                   '"beta" "beta2"', 'ends in return, 2 x break out of the chain, 1 x goto bb_exit1 out of the chain, 2 x return out of the chain; uses: name e',
                   'note: line %d: "return ;" follows a break and is never reached (subst.drop can drop it)' % line_of(FLAT, 'return; // dead'),
                   'ends in break; uses: e e2 quiet', 'accounted: 4 branches'):
        check(needle in out, 'survey flat lacks "%s"' % needle, out)
    code, out = run('survey', os.path.join(root, 'con.cpp'), 'UpdateConsole')
    check(code == 0 and 'chain 0: elseif on "sel"' in out and '5 branches' in out and 'init "std :: string sel = Lower ( StrTemp )"' in out
          and 'default' in out, 'survey elseif without a key', out)
    code, out = run('survey', os.path.join(root, 'npc.cpp'), 'UpdateNPCs', 'n->NPCtype')
    check(code == 0 and 'chain 0: switch on "n -> NPCtype"' in out and '5 branches' in out and 'NPCtypeD NPCtypeClerk' in out, 'survey switch', out)
    code, out = run('survey', os.path.join(root, 'item.cpp'), 'InitNewGame', 'e->EventName')
    check(code == 0 and 'chain 0: series on "e -> EventName"' in out and '2 branches' in out, 'survey series', out)
    code, out = run('survey', os.path.join(root, 'item.cpp'), 'PickItem', 'item->name')
    check(code == 0 and 'ends in break, 1 x break out of the chain' in out and 'ends in return, 1 x return out of the chain' in out
          and 'item(param)' in out, 'survey elseif in a loop', out)
    bad = FLAT.replace('e->EventName == "gamma"', 'e->EventName == "alpha" && quiet').replace('e->x = 1;', 'static int k; continue;')
    root = tree({'ev.cpp': bad})
    code, out = run('survey', os.path.join(root, 'ev.cpp'), 'UpdateEvents', 'e->EventName')
    check(code == 0, 'survey of a chain with problems', out)
    for needle in ('PROBLEM not extractable by key', 'PROBLEM the key "alpha" is also in the branch at line', 'a static local',
                   '"continue" that leaves the do-while(0) of the flat chain'):
        check(needle in out, 'survey lacks "%s"' % needle, out)
    code, out = run('survey', os.path.join(root, 'ev.cpp'), 'Nowhere')
    check(code == 1 and 'REFUSED: ev.cpp: no function Nowhere' in out, 'survey of a function that is not there', out)
    code, out = run('survey', os.path.join(root, 'none.cpp'), 'UpdateEvents')
    check(code == 2, 'survey of a file that is not there', out)


# ------------------------------------------- round 1 of the adversarial tests: one function per finding

def made(src, rel, basejob, *swaps, files=None, **changes):
    """(tree, job): the source with the swaps (pairs old, new) made, and the job with the changes."""
    for old, new in swaps:
        src = swap(src, old, new)
    all_files = {rel: src}
    all_files.update(files or {})
    return tree(all_files), J(basejob, **changes)


def flat(*swaps, src=FLAT, **changes):
    root, job = made(src, 'src/game/ev.cpp', FLAT_JOB, *swaps, **changes)
    if 'subst__drop' not in changes:
        job['subst']['drop'] = [{'line': line_of(text(root, 'src/game/ev.cpp'), 'return; // dead'), 'text': 'return;'}]
    return root, job


def con(*swaps, **changes):
    return made(CON, 'src/game/con.cpp', CON_JOB, *swaps, **changes)


def switch(*swaps, **changes):
    return made(SWITCH, 'src/game/npc.cpp', SWITCH_JOB, *swaps, **changes)


def pick(*swaps, **changes):
    return made(PICK, 'src/game/item.cpp', PICK_JOB, *swaps, **changes)


def series(*swaps, **changes):
    return made(PICK, 'src/game/item.cpp', SERIES_JOB, *swaps, **changes)


A_CPP, SCRATCH_H = 'src/content/events/a.cpp', 'src/content/events/scratch.h'
INTRO = 'static EventFlow updateIntro(bbRef<Events> &e, Game &g, EventScratch &s) {\n'


def r1_fall_into():
    """A branch that stays and runs into an extracted one would run into the lookup, or the next branch."""
    needle = 'stays and does not end in break, return or goto: it falls through into'
    refused(*switch(('                UpdateMTFUnit(n);\n                break;\n', '                UpdateMTFUnit(n);\n'),
                    branches=['7'], replacement=''), needle, 'a case that stays falls into an extracted case')
    refused(*switch(('            case 7:\n                return;\n            default: {\n                i = 0;\n                break;\n            }\n',
                     '            default:\n                i = 0;\n            case 7:\n                return;\n'),
                    branches=['7'], replacement=''), needle, 'a default that stays falls into an extracted case')
    refused(*flat(('                e2 = e;\n                break;\n', '                e2 = e;\n'), branches=['173'], subst__drop=[]),
            needle, 'a flat branch that stays falls into an extracted test')


def r1_glued():
    """A block after an attribute or a macro: the statement parser takes it and what follows for one statement."""
    refused(*flat(('e->x = 1;', '[[likely]] {\n                    return;\n                }\n                e->x = 1;')),
            'an attribute before "{": the tool reads an attribute only before a declaration', 'a block after an attribute hides a return')
    refused(*flat(('e->x = 1;', 'TWICE {\n                    if (e->x) break;\n                }\n                e->x = 1;')),
            'which the tool cannot read: it holds', 'a block after a macro hides a break')
    refused(*flat(('int quiet = 0, other = 0;', 'ONCE {\n    }\n    int quiet = 0, other = 0;')),
            ('mentions quiet (declared at line ', 'declared in a statement the tool cannot read'),
            'a declaration after a block macro of the dispatcher')


def r1_unbraced():
    """The chain as the unbraced body of a loop: the scratch line or the cut would change what the loop runs."""
    src = swap(swap(SWITCH, '    for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n)) {\n', '    for (n = bbFirst<NPCs>(); n != nullptr; n = bbAfter(n))\n'),
               '        }\n    }\n}\n', '        }\n}\n')
    for mode in ('own', 'refs'):
        refused(*made(src, 'src/game/npc.cpp', SWITCH_JOB, scratch__mode=mode), 'the chain is the unbraced sub-statement of',
                'the chain is the unbraced body of a for (mode %s)' % mode)
    refused(*made(src, 'src/game/npc.cpp', SWITCH_JOB, branches=['7'], replacement=''), 'the chain is the unbraced sub-statement of',
            'the chain is the unbraced body of a for (one case, nothing in its place)')


def r1_declarations():
    """Declarations of the dispatcher that do not start with a type word: read, or their names cannot be carried."""
    root, job = flat(('float dist = 0.0f;', '[[maybe_unused]] float dist = 0.0f;'), ('std::string name;', 'std::array<int, 2 + 1> name;'))
    old, out = proven(root, job, 4, 'locals declared after an attribute and with an expression in the template arguments')
    check('binds: i, temp, dist\n' in out and 'binds: name\n' in out, 'declarations: both are bound', out)
    check('\tfloat dist = 0.0f;\n\tstd::array<int, 2 + 1> name;\n' in text(root, SCRATCH_H), 'declarations: the members', text(root, SCRATCH_H))
    for decl in ('Callback (*dist)(int) = nullptr;', 'PAIR(int, float) dist;'):
        refused(*flat(('float dist = 0.0f;', decl)), ('mentions dist (declared at line ', 'declared in a statement the tool cannot read'),
                'a declaration the tool cannot read: ' + decl)
    # a statement the tool cannot read declares what stands before its "=", it does not take the names after it
    proven(*flat(('    CatchErrors("Uncaught (UpdateEvents)");', '    float (*fp)(int) = pick(quiet);\n    CatchErrors("Uncaught (UpdateEvents)");')),
           4, 'an unreadable declaration that uses a readable local')


def r1_init():
    """The init statement of an else-if chain when its first branch goes and no branch is left to take it."""
    no_else = ('        } else {\n            CreateConsoleMsg("Command not found.");\n        }\n', '        }\n')
    lookup = 'if (const ConsoleCommand *cmd = g.reg.console.find(Lower(StrTemp))) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}'
    old, out = proven(*con(no_else, replacement=lookup), 4, 'init: the replacement evaluates the selector itself')
    check('note: the init statement "std :: string sel = Lower ( StrTemp )" of the chain goes with its first branch' in out,
          'init: the report says that the init statement is gone', out)
    old, out = proven(*con(no_else), 4, 'init: the replacement starts with it')
    check('note: the init statement' not in out, 'init: nothing to say when the replacement starts with the init statement', out)
    refused(*con(no_else, ('std::string sel = Lower(StrTemp);', 'std::string sel = Lower(StrTemp), was = Bump();'), replacement=lookup),
            'which is more than the declaration of the key "sel"', 'init: more than the selector')
    refused(*con(no_else, replacement=''), 'and nothing takes its place', 'init: nothing in its place')
    refused(*series(('if (e->EventName == "a") {', 'if (int z = Bump(); e->EventName == "a") {'), branches=['a']), 'it has an init statement',
            'init: an if of a series with an init statement')


def r1_keys_by_value():
    refused(*flat(('e->EventName == "gamma"', 'e->EventName == "alph\\x61"')), 'the key "alpha" appears in 2 branches',
            'two spellings of one string')
    refused(*switch(('case NPCtypeMTF:', 'case 0x7:')), 'the key 0x7 appears in 2 branches', 'two spellings of one number')
    refused(*switch(('case NPCtypeMTF:', 'case 07:')), 'the key 7 appears in 2 branches', 'two spellings of one number (octal)')


def r1_series_writes():
    refused(*series(('e->x = zone;', 'e = bbAfter(e);')), 'the branch "a" assigns "e -> EventName", a part of it or a name in it',
            'series: a body assigns a part of the key expression')
    refused(*series(('e->x = 2;', 'e->EventName = "a";'), branches=['a']), 'the branch "b" assigns "e -> EventName", a part of it or a name in it',
            'series: a branch that stays assigns the key')
    refused(*series(('e->x = 2;', '++e;'), branches=['a']), 'the branch "b" assigns "e -> EventName", a part of it or a name in it',
            'series: a branch that stays increments a part of the key expression')


def r1_heads():
    """A head that looks like a declaration ("X & y", "int(f(x)) & y") is an expression; a range-for reads its range first."""
    for head in ('int(Seen(n)) & ConsoleOpen', 'Mask * n', 'Mask & n', 'Mask && n'):
        root, job = con(('    if (ConsoleOpen) {', '    if (%s) {' % head))
        proven(root, job, 4, 'the chain inside "if (%s)"' % head)
        check(text(root, 'src/content/console/commands.cpp') == CON_COMMANDS, 'the chain inside "if (%s)": n is the int of the dispatcher' % head,
              text(root, 'src/content/console/commands.cpp'))
    for stmt in ('if (Mask & quiet)', 'while (Mask && quiet)', 'switch (Mask * quiet)', 'for (int quiet : Range(quiet))'):
        root, job = flat(('e->x = 1;', '%s {\n                    e->x = quiet;\n                }' % stmt))
        proven(root, job, 4, 'a body with "%s"' % stmt)
        check(INTRO + '\tint &quiet = s.quiet;\n' in text(root, A_CPP), 'a body with "%s": quiet is bound' % stmt, text(root, A_CPP))


def r1_layout():
    """Nothing the tool writes may land on the line of a // comment."""
    root, job = con(('        } else if (sel == "quit") { // leaves', '        } // end of help\n        else if (sel == "quit") { // leaves'),
                    branches=['help'], replacement='')
    proven(root, job, 1, 'a // comment before the else of the branch that becomes the first')
    src = text(root, 'src/game/con.cpp')
    check('// end of help\n' in src and re.search(r'^\s*if \(std::string sel = Lower\(StrTemp\); sel == "quit"\) \{ // leaves$', src, re.M),
          'layout: the comment keeps its line', src)
    root, job = flat(('                break;\n            }\n            if (e->EventName == "173") {',
                      '                break;\n            } // end of three\n            if (e->EventName == "173") {'),
                     branches=['alpha', 'beta', 'gamma'], replacement='')
    proven(root, job, 3, 'consecutive pieces removed after a // comment')
    src = text(root, 'src/game/ev.cpp')
    check(re.search(r'^\s*if \(e->EventName == "173"\) \{$', src, re.M), 'layout: the test that stays has its own line', src)
    # a substitution text that ends in a // comment
    root, job = flat(('if (e->done) {\n                    break;\n                }', 'if (e->done) { break; }'),
                     subst__break='return EventFlow::Next; // was break')
    proven(root, job, 4, 'a substitution text that ends in a // comment')
    check('if (e->done) { return EventFlow::Next; // was break\n' in text(root, A_CPP), 'layout: the line ends after the comment', text(root, A_CPP))


def r1_series_batches():
    """A second batch on a series of ifs: the lookup of the first batch stands among the ifs."""
    root, job = series(('        e->y = 0;\n', '        if (e->EventName == "c") {\n            e->x = 3;\n        }\n        e->y = 0;\n'), branches=['b'])
    proven(root, job, 1, 'series: batch 1')
    proven(root, J(job, branches=['a', 'c'], replacement_placed=True), 2, 'series: batch 2')
    src = text(root, 'src/game/item.cpp')
    src = src[src.index('void InitNewGame'):]
    check(src.count('find(e->EventName)') == 1 and 'e->EventName ==' not in src, 'series: one lookup is left', src)


def r1_case_ternary():
    proven(*switch(('case 7:', 'case (Big ? 7 : 8):'), branches=['NPCtype173'], replacement=''), 1, 'a case label with "?:"')


def r1_job_file():
    """Wrong types and bad names in the job are one line "EXTRACT: ERROR job: ...", exit code 2, nothing written."""
    root = tree({'src/game/ev.cpp': FLAT})
    before = state(root)
    for what, job, needle in (
            ('source.index as a text', J(FLAT_JOB, source__index='0'), '"source.index" must be a whole number'),
            ('a number in handler.names', J(FLAT_JOB, handler__names={'173': 5}), '"handler.names" must be an object of texts'),
            ('handler.params as a text', J(FLAT_JOB, handler__params='e'), '"handler.params" must be a list of texts'),
            ('subst.goto as a list', J(FLAT_JOB, subst__goto=['bb_exit1']), '"subst.goto" must be an object of texts'),
            ('subst.end as a number', J(FLAT_JOB, subst__end=0), '"subst.end" must be a text'),
            ('replace_chain as a text', J(FLAT_JOB, replace_chain='yes'), '"replace_chain" must be true or false'),
            ('branches as a text', J(FLAT_JOB, branches='alpha'), '"branches" must be "all" or a list of keys'),
            ('subst.drop without a line', J(FLAT_JOB, subst__drop=[{'text': 'return;'}]), 'an entry of subst.drop is'),
            ('scratch.struct that is no name', J(FLAT_JOB, scratch__struct='int'), 'scratch.struct "int" is not a name'),
            ('scratch.instance that is no name', J(FLAT_JOB, scratch__instance='a.b'), 'scratch.instance "a.b" is not a name'),
            ('the scratch object by value', J(FLAT_JOB, handler__signature='static EventFlow NAME(bbRef<Events> &e, Game &g, EventScratch s)'),
             'handler.signature must take the scratch object as "EventScratch &s"'),
            ('a path with ./', J(FLAT_JOB, register__file='src/content/events/./a.cpp'), 'in its shortest form'),
            ('a path with //', J(FLAT_JOB, handler__file='src/content//events/a.cpp'), 'in its shortest form'),
            ('the source file with ./', J(FLAT_JOB, source__file='src/game/./ev.cpp'), 'in its shortest form'),
            ('one file in two spellings', J(FLAT_JOB, register__file='src/content/events/A.cpp'), 'name one file in two spellings'),
            ('the source file in another spelling', J(FLAT_JOB, handler__file='src/game/EV.cpp'), 'name one file in two spellings'),
            ('a substitution that is no statement', J(FLAT_JOB, subst__end='return EventFlow::Next'), 'is not a sequence of statements')):
        code, out = run('apply', jobfile(root, job), root)
        check(code == 2 and last(out).startswith('EXTRACT: ERROR job: ') and needle in last(out) and 'Traceback' not in out,
              'job file: %s' % what, out)
    check(state(root) == before, 'a job error wrote something')
    # a number is a key; a field that is null is a field that is not there
    root, job = switch(branches=[7], replacement='')
    job['replace_chain'], job['source']['index'] = None, None
    proven(root, job, 1, 'a number in "branches" and fields that are null')


def r1_substitutions():
    bare = ('if (e->done) {\n                    break;\n                }', 'if (e->done) break;')
    refused(*flat(bare, subst__break='e->x = 0; return EventFlow::Next;'), 'without braces under an if or a loop',
            'two statements for a jump that is the unbraced body of an if')
    refused(*flat(bare, subst__break='if (e->x) return EventFlow::Next;'), 'an "else" after it would become its else',
            'an if for a jump that is the unbraced body of an if')
    root, job = flat(bare, subst__break='{ e->x = 0; return EventFlow::Next; }')
    proven(root, job, 4, 'a block for a jump that is the unbraced body of an if')
    check('if (e->done) { e->x = 0; return EventFlow::Next; }\n' in text(root, A_CPP), 'substitutions: the block', text(root, A_CPP))
    refused(*flat(subst__break=''), 'nothing in subst.break', 'an empty subst.break')
    refused(*flat(subst__return='  '), 'nothing in subst.return', 'an empty subst.return')
    refused(*flat(subst__goto={'bb_exit1': '// nothing'}), 'subst.goto.bb_exit1 is empty', 'a subst.goto text without a statement')
    refused(*pick(subst__end=None), 'can run off its end: give subst.end', 'a handler with a result and no subst.end')
    refused(*switch(subst__drop=[{'line': line_of(SWITCH, '\t\t\t\t\tdefault:'), 'text': 'default:'}]),
            'that the job drops as unreachable although it is or holds a label', 'subst.drop of a case label')
    # a branch whose last statement leaves on every path ends like one with a break
    old, out = proven(*flat(('                e2 = e;\n                break;\n',
                             '                if (e2 == e) {\n                    break;\n                } else {\n                    goto bb_exit1;\n                }\n')),
                      4, 'a flat branch that ends in an if / else of jumps')
    check('substitutions: 3 final, 2 break, 2 goto, 1 return, 1 drop' in out, 'substitutions: both jumps of the if / else', out)


def r1_params():
    refused(*pick(handler__signature='static Flow NAME(bbRef<Items> &item, int n)'), 'assigns n, which handler.signature takes by value',
            'a parameter by value that a body assigns')
    refused(*pick(('item->x = n;', 'item.x = n;'), handler__signature='static Flow NAME(bbRef<Items> item, int &n)'),
            'assigns item, which handler.signature takes by value', 'a parameter by value of which a body assigns a member')
    old, out = proven(*pick(handler__signature='static Flow NAME(const bbRef<Items> item, Count &n)'), 3, 'a parameter by value that no body assigns')
    check('note: handler.params: item is taken by value; no extracted body assigns it' in out, 'params: the note about the copy', out)
    check('note: handler.params: n is declared "int" in PickItem and "Count" in handler.signature' in out, 'params: the note about the type', out)
    check('note: handler.params' not in proven(*pick(), 3, 'parameters by reference')[1], 'params: nothing to say about references')


def r1_inner_names():
    """Variables declared inside the chain statement itself: a handler cannot get them."""
    refused(*switch(('            case NPCtypeMTF:\n                UpdateMTFUnit(n);', '            case NPCtypeMTF:\n                int q;\n                UpdateMTFUnit(n);'),
                    ('            case 7:\n                return;', '            case 7:\n                q = 1;\n                return;')),
            ('mentions q (declared at line ', 'declared between the cases of the switch'), 'a variable of another case')
    refused(*con(('} else if (sel == "noop") {', '} else if (int q = Rand(2); sel == "noop") {'),
                 ('            n = 0;\n            return;', '            n = q;\n            return;'), branches=['last'],
                 replacement='if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}'),
            ('mentions q (declared at line ', 'declared in the head of the branch at line'), 'a variable of the head of a branch that stays')


def r1_own_mode():
    """What a member of the scratch struct cannot stand for."""
    refused(*flat(('    float dist = 0.0f;', 'again:\n    float dist = 0.0f;')), 'stands between the scratch object and its declaration',
            'own: a label between the scratch object and a member\'s declaration')
    refused(*flat(('int quiet = 0, other = 0;', 'const int quiet = 0;\n    int other = 0;')), ('mentions quiet (declared at line ', 'declared const'),
            'own: a const local')
    refused(*flat(('int i = 5;', 'decltype(quiet) i = 5;')), 'has decltype', 'decltype in a body')
    refused(*flat(('    CatchErrors("");', '    decltype(dist) z = dist;\n    CatchErrors("");')), 'uses decltype: in mode "own"',
            'own: decltype in the dispatcher')
    proven(*flat(('    CatchErrors("");', '    decltype(dist) z = dist;\n    CatchErrors("");'), scratch__mode='refs'), 4,
           'refs: decltype in the dispatcher')
    refused(*flat(('int i = 5;', 'auto [i, z] = Pair();')), 'which the tool cannot read and which may declare i at the top level of the body',
            'a declaration at the top level of a body that the tool cannot read')


def r1_context():
    """Where the dispatcher stands: a handler at file level sees other names."""
    src = FLAT.replace('void UpdateEvents() {', 'namespace game {\nvoid UpdateEvents() {') + '}\n'
    refused(*flat(src=src), 'UpdateEvents stands inside the namespace or class game', 'a dispatcher in a namespace')
    refused(*flat(src=FLAT.replace('void UpdateEvents() {', 'void Machine::UpdateEvents() {'), source__function='Machine::UpdateEvents'),
            'Machine::UpdateEvents is a member function', 'a dispatcher that is a member function')
    refused(*flat(('e->x = 1;', 'e->x = this->x;')), '"this": a handler is no member function', 'this in a body')
    refused(*flat(('    CatchErrors("Uncaught (UpdateEvents)");', '    using namespace tuning;\n    CatchErrors("Uncaught (UpdateEvents)");')),
            '"using namespace tuning ;" stands before the chain', 'using namespace before the chain')


TWO = cpp('''
void F(int key) {
    int a = 0;
    if (key == 1) {
        a = 1;
    } else if (key == 2) {
        a = 2;
    }
    int c = 0;
    if (key == 3) {
        c = a;
    } else if (key == 4) {
        c = 4;
    }
}
''')


def r1_refs_instance():
    """Mode refs: the scratch object that is already there."""
    job = J(MENTIONS_JOB, scratch__mode='refs', source__index=0, handler__names={'1': 'onOne', '2': 'onTwo', '3': 'onThree', '4': 'onFour'})
    root = tree({'src/game/m.cpp': TWO})
    proven(root, job, 2, 'refs: the first chain of F')
    check('\tint a = 0;\n\tScratch s{a};\n\tlookup(key)(s);\n\tint c = 0;\n' in text(root, 'src/game/m.cpp'), 'refs: the first chain', text(root, 'src/game/m.cpp'))
    refused(root, J(job, source__index=None), ('mentions c (declared at line ', 'it is not visible where the scratch object s is declared'),
            'refs: the second chain uses a variable declared after the scratch object')
    # the list of the scratch object is the tool's: the members in the order of the struct
    root, job = con(branches=['quit', 'noop'], replacement='if (const ConsoleCommand *cmd = g.reg.console.find(sel)) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}')
    proven(root, job, 2, 'refs: batch 1')
    edit(root, 'src/game/con.cpp', 'ConsoleScratch cs{StrTemp, n, args};', 'ConsoleScratch cs{n, StrTemp, args};')
    refused(root, J(job, branches=['last'], replacement_placed=True), 'the scratch object is not "ConsoleScratch cs { StrTemp , n , args };"',
            'refs: a scratch object with another list')


def r1_verify_scratch():
    """verify reads the scratch file of every batch, and new members stand after the old ones."""
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, branches=['beta2', '173']), 2, 'verify: batch 1')
    two = J(FLAT_JOB, branches=['alpha', 'gamma'], replacement_placed=True, subst__drop=[])
    old, out = proven(root, two, 2, 'verify: batch 2')
    check('0 new: -' in out, 'verify: batch 2 adds no member', out)
    for what, a, b in (('an initial value', 'int temp = 0;', 'int temp = 1;'),
                       ('the order', '\tint i = 0;\n\tint temp = 0;\n', '\tint temp = 0;\n\tint i = 0;\n'),
                       ('a member more', '\tint quiet = 0;\n', '\tint quiet = 0;\n\tint more = 0;\n')):
        new = clone(root)
        edit(new, SCRATCH_H, a, b)
        failed(old, new, two, SCRATCH_H, 'verify: the scratch file of a batch that adds no member: ' + what)
    root, job = flat(files={SCRATCH_H: '#pragma once\n#include "game.h"\n\nstruct EventScratch {\n\tint zz = 0;\n};\n'})
    old, out = proven(root, job, 4, 'verify: a struct that has a member')
    check('\tint zz = 0;\n\tint i = 0;\n' in text(root, SCRATCH_H), 'verify: the new members follow', text(root, SCRATCH_H))
    new = clone(root)
    edit(new, SCRATCH_H, '\tint zz = 0;\n\tint i = 0;\n', '\tint i = 0;\n\tint zz = 0;\n')
    failed(old, new, job, 'the members of EventScratch are not those of OLD followed by the new ones', 'verify: a new member before an old one')


def r1_write_fails():
    """A write that fails half way: every file is as it was, no temporary file, exit code 2 and no "PROVEN"."""
    root, job = flat()
    before = state(root)
    real, calls = os.replace, []

    def failing(a, b):
        calls.append(b)
        if len(calls) == 3:
            raise OSError('the disk is full')
        return real(a, b)
    os.replace = failing
    try:
        code, out = run('apply', jobfile(root, job), root)
    finally:
        os.replace = real
    check(code == 2 and last(out).startswith('EXTRACT: ERROR cannot write the result (the disk is full); the tree is as it was'),
          'a failed write: the error', out)
    check('EXTRACT: PROVEN' not in out and 'Traceback' not in out, 'a failed write: no verdict', out)
    check(state(root) == before, 'a failed write: the tree is as it was', '\n'.join(sorted(set(state(root)) ^ set(before))))
    proven(root, job, 4, 'the same job when the write works')


def r1_no_register():
    root, job = series()
    old, out = proven(root, job, 2, 'no register')
    code, out = run('verify', old, root, jobfile(root, job))
    check(code == 0 and 'note: the job has no "register": no registration line is written or checked' in out, 'verify without "register": the note', out)
    check('note: the job has no "register"' not in proven(*pick(), 3, 'with register')[1], 'a job with "register": no such note')


# ------------------------------------------- round 2 of the adversarial tests: one function per finding

TINY = cpp('''
#include "game.h"

int Dispatch(const std::string &k) {
    int out = 0;
    if (k == "a") {
        out = 1;
    } else if (k == "b") {
        out = 2;
    } else if (k == "c") {
        out = 3;
    }
    return out;
}
''')

TINY_JOB = {
    'source': {'file': 'src/game/d.cpp', 'function': 'Dispatch', 'key': 'k'},
    'branches': 'all',
    'handler': {'signature': 'static void NAME(int &out)', 'params': ['out'], 'prefix': 'on', 'file': 'src/content/h.cpp'},
    'replacement': 'if (Handler h = find(k)) {\n\t\th(out);\n\t}',
    'register': {'file': 'src/content/h.cpp', 'function': 'registerAll', 'signature': 'void registerAll()',
                 'line': 'registry()["KEY"] = NAME;'},
}
TINY_REFS = {'scratch__struct': 'S', 'scratch__param': 's', 'scratch__mode': 'refs', 'scratch__file': 'src/content/s.h',
             'handler__signature': 'static void NAME(int &out, S &s)'}


def tiny(*swaps, files=None, **changes):
    return made(TINY, 'src/game/d.cpp', TINY_JOB, *swaps, files=files, **changes)


def job_error(root, job, needle, what):
    before = state(root)
    code, out = run('apply', jobfile(root, job), root)
    check(code == 2 and last(out).startswith('EXTRACT: ERROR job: ') and needle in last(out), what, out)
    check(state(root) == before, '%s: a job error wrote something' % what)


def r2_key_values():
    """Keys are told apart the way the comparison of the chain tells them apart, or refused."""
    refused(*tiny(('k == "b"', 'k == "a\\0b"')), 'it holds \\0, where a comparison with a std::string stops', 'a string key with \\0')
    num = J(TINY_JOB, register__line='registry()[KEY] = NAME;', handler__names={'1': 'onOne', '2': 'onTwo', '3': 'onThree'})
    nums = (('k == "a"', 'k == 1'), ('k == "b"', 'k == 2'), ('k == "c"', 'k == 3'))
    proven(*tiny(*nums, **{'register__line': num['register']['line'], 'handler__names': num['handler']['names']}), 3, 'number keys')
    for what, a, b, needle in (('a fraction', 'k == 2', 'k == 1.0', 'a fraction'), ('1e2', 'k == 2', 'k == 1e2', 'a fraction'),
                               ('a value outside int', 'k == 2', 'k == 0xFFFFFFFF', 'beyond 2^24'),
                               ('a suffix', 'k == 2', 'k == 2u', 'a suffix'), ('a signed char', 'k == 2', "k == '\\xff'", 'outside 1-127'),
                               ('a wide character', 'k == 2', "k == L'a'", 'a prefix'),
                               ('two characters', 'k == 2', "k == 'ab'", 'more than one character')):
        refused(*tiny(*nums, (a, b), register__line=num['register']['line'], handler__names=num['handler']['names']),
                needle, 'a number key: ' + what)
    refused(*tiny(*nums, ('k == 1', "k == 'A'"), ('k == 2', 'k == 65'), register__line=num['register']['line']),
            "the key 'A' appears in 2 branches", "'A' and 65 are one key")


def r2_named_keys():
    """A named constant in a string chain, and the quotes of register.line."""
    refused(*tiny(('k == "b"', 'k == KB')), 'compares the key with named constants (KB) and with literals ("a")', 'constant and literal')
    consts = (('k == "a"', 'k == KA'), ('k == "b"', 'k == KB'), ('k == "c"', 'k == KC'))
    refused(*tiny(*consts), 'register.line writes KEY inside a string literal, and the key KA is a constant', 'a constant in quotes')
    proven(*tiny(*consts, register__line='registry()[KEY] = NAME;'), 3, 'constants outside the quotes')
    refused(*tiny(register__line='registry()[KEY] = NAME;'), 'register.line writes KEY outside a string literal, and the key "a"',
            'a string key outside the quotes')
    refused(*tiny(('k == "b"', 'k == "b" || k == "bb"'), register__alias='registry().alias(ALIAS, "KEY");'),
            'register.alias writes ALIAS outside a string literal', 'an alias outside the quotes')


def r2_first_key_twice():
    refused(*tiny(('        out = 1;\n', '        if (k == "a") {\n            out = 10;\n        } else if (k == "x") {\n            out = 20;\n        }\n'),
                  source__first_key='a', branches=['c']),
            ('source.first_key "a" matches 2 chains of Dispatch (lines 5, 6)', 'add source.index'), 'first_key of two chains')


def r2_all_leaves_impure():
    old, out = proven(*tiny(('if (k == "a") {', 'if (out == 9) {')), 2, 'branches "all" with a branch that has no key')
    check('note: branches "all": 1 branch not extractable by key stays: (no key)' in out, 'all: the note', out)


def r2_subst_returns():
    """A text for a jump must return on every path; it must not declare a name at its top level."""
    for what, change in (('an empty block', {'subst__break': '{}'}), ('an empty statement', {'subst__goto': {'bb_exit1': ';'}}),
                         ('a break', {'subst__goto': {'bb_exit1': 'break;'}}),
                         ('a return on one path', {'subst__return': 'if (e->x) return EventFlow::Quit;'})):
        refused(*flat(**change), 'does not end in a return on every path', 'a jump text: ' + what)
    refused(*flat(subst__end='e->x = 1;'), 'subst.end "e->x = 1;" does not end in a return on every path', 'subst.end of a handler with a value')
    refused(*flat(subst__return='EventFlow f = EventFlow::Quit; return f;'), 'declares a name at its top level', 'a jump text declares')
    proven(*flat(subst__return='{ EventFlow f = EventFlow::Quit; return f; }'), 4, 'a jump text that declares in a block')
    proven(*flat(subst__return='if (e->x) return EventFlow::Quit; else return EventFlow::Next;'), 4, 'a jump text that returns on both paths')


def r2_no_member():
    """The handlers take the scratch object: it and the struct exist also when no body needs a member."""
    root, job = tiny(**TINY_REFS)
    proven(root, job, 3, 'refs without members')
    check('\tS s{};\n\tif (Handler h' in text(root, 'src/game/d.cpp'), 'refs without members: the object', text(root, 'src/game/d.cpp'))
    check('struct S {\n};' in text(root, 'src/content/s.h'), 'refs without members: the struct', text(root, 'src/content/s.h'))
    root, job = tiny(**dict(TINY_REFS, scratch__mode='own'))
    proven(root, job, 3, 'own without members')
    check('int Dispatch(const std::string &k) {\n\tS s;\n\tint out = 0;' in text(root, 'src/game/d.cpp'), 'own without members: the object',
          text(root, 'src/game/d.cpp'))


def r2_instance_name():
    """The scratch object the tool declares must not take a name the function uses (all members exist already)."""
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    int n = 0;\n'), ('out = 1;', 'out = n;'), ('return out;', 'return out + sizeof(s);'),
                  files={'src/content/s.h': '#pragma once\nstruct S {\n\tint &n;\n};\n'}, **TINY_REFS),
            'Dispatch already uses the name s', 'refs: the struct has every member, the name s is taken')


def r2_paren_declarator():
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    int (x) = 5;\n'), ('out = 1;', 'out = x;'), **TINY_REFS),
            ('mentions x (declared at line ', 'declared in a statement the tool cannot read'), 'int (x) = 5; before the chain')
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    std::string name;\n'), ('out = 1;', 'std::string(name);\n        out = 1;'),
                  **TINY_REFS),
            'which the tool cannot read and which may declare name at the top level', 'std::string(name); in a body')
    proven(*tiny(('    int out = 0;\n', '    int out = 0;\n    Arr(out) = 5;\n')), 3, 'a Blitz array element: Arr(out) = 5;')


def r2_skipped_labels():
    """A declaration the tool writes must not be skipped by a jump to a label behind it."""
    goto = ('    int out = 0;\n', '    int out = 0;\n    if (out == 9) goto ready;\n    int b;\n    b = 1;\nready:\n')
    refused(*tiny(goto, ('out = 1;', 'out = b;'), **dict(TINY_REFS, scratch__mode='own')),
            ('the declaration of b becomes "S s; int &b = s.b;"', 'a jump to "ready:"'), 'own: a goto over the declaration')
    proven(*tiny(goto, ('out = 1;', 'out = b;'), **TINY_REFS), 3, 'refs: the same declaration stays')
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    if (out == 9) goto done;\n'), ('    return out;\n', 'done:\n    return out;\n'),
                  **TINY_REFS),
            ('the scratch object "S s{};" would stand before the chain', 'a jump to "done:"'), 'refs: a goto over the scratch object')
    sw = ('    if (k == "a") {', '    switch (out) {\n    case 0:\n    if (k == "a") {')
    refused(*tiny(sw, ('    }\n    return out;', '    }\n    case 1:\n        break;\n    }\n    return out;'), **TINY_REFS),
            'a jump to "case 1 :"', 'refs: a case label over the scratch object')


def r2_paths():
    root, job = tiny()
    for what, change in (('a trailing dot', {'handler__file': 'src/game/d.cpp.'}), ('a trailing blank', {'register__file': 'src/content/h.cpp '}),
                         ('a device name', {'handler__file': 'src/nul'}), ('a short name', {'handler__file': 'src/CONTEN~1/h.cpp'})):
        job_error(root, J(job, **change), 'which Windows reads as another name', 'a path alias: ' + what)


def r2_names_in_other_files():
    refused(*tiny(register__file='src/content/reg.cpp',
                  files={'src/content/reg.cpp': '#include "game.h"\n\nstatic void onB(int &out) {\n}\n\nvoid registerAll() {\n}\n'}),
            'src/content/reg.cpp already declares onB, the name of a handler that goes to src/content/h.cpp', 'a handler name in the register file')


def r2_patterns():
    root, job = tiny()
    job_error(root, J(job, register__line='registry()["Key"] = NAME;'), 'register.line has no KEY', 'register.line without KEY')
    job_error(root, J(job, register__line='registry()["KEY"] = 0;'), 'register.line has no NAME', 'register.line without NAME')
    job_error(root, J(job, register__alias='registry().alias("beta", "KEY");'), 'register.alias has no ALIAS', 'register.alias without ALIAS')


def r2_register_return():
    reg = '#include "game.h"\n\nvoid registerAll() {\n%s}\n'
    refused(*tiny(files={'src/content/h.cpp': reg % '\treturn;\n'}), 'the registration function registerAll has "return"', 'a return in it')
    proven(*tiny(files={'src/content/h.cpp': reg % '\tauto f = [] { return 1; };\n\t(void)f;\n'}), 3, 'a return in a lambda of it')


def r2_tables():
    two = ('k == "b"', 'k == "b" || k == "bb"')
    refused(*tiny(two, handler__names={'bb': 'onBee'}), 'handler.names has the key "bb", a further key of the branch "b" "bb"', 'names: an alias key')
    refused(*tiny(two, handler__files={'bb': 'src/content/b.cpp'}), 'handler.files has the key "bb"', 'files: an alias key')
    old, out = proven(*tiny(handler__names={'gama': 'onG'}), 3, 'names: a key of no branch')
    check('note: handler.names has the key "gama", which is no key of the chain: the entry has no effect' in out, 'names: the note', out)


ROUND2 = [r2_key_values, r2_named_keys, r2_first_key_twice, r2_all_leaves_impure, r2_subst_returns, r2_no_member, r2_instance_name,
          r2_paren_declarator, r2_skipped_labels, r2_paths, r2_names_in_other_files, r2_patterns, r2_register_return, r2_tables]


def t_round2():
    for case in ROUND2:
        case()


ROUND1 = [r1_fall_into, r1_glued, r1_unbraced, r1_declarations, r1_init, r1_keys_by_value, r1_series_writes, r1_heads, r1_layout,
          r1_series_batches, r1_case_ternary, r1_job_file, r1_substitutions, r1_params, r1_inner_names, r1_own_mode, r1_context,
          r1_refs_instance, r1_verify_scratch, r1_write_fails, r1_no_register]


def t_round1():
    for case in ROUND1:
        case()


# ------------------------------------------------------------------------- round 3 of the adversarial tests

def r3_precedence():
    """"k & 0xF == 1" is k & (0xF == 1): no comparison of the key "k & 0xF"."""
    loose = [('k == "%s"' % x, 'k & 0xF == %d' % n) for n, x in enumerate('abc', 1)]
    reg = {'register__line': 'registryN()[KEY] = NAME;', 'replacement': 'if (Handler h = findN(k & 0xF)) {\n\t\th(out);\n\t}'}
    refused(*tiny(*loose, source__key='k & 0xF', **reg), 'binds less tightly than ==', 'a key with "&" at its top level')
    root, job = tiny(*loose, source__key='k & 0xF', **reg)
    code, out = run('survey', os.path.join(root, 'src/game/d.cpp'), 'Dispatch', 'k & 0xF')
    check(code == 0 and 'binds less tightly than ==' in out, 'survey: a key with "&" at its top level', out)
    paren = [(a, b.replace('k & 0xF', '(k & 0xF)')) for a, b in loose]
    proven(*tiny(*paren, source__key='(k & 0xF)', **reg), 3, 'a parenthesised key with "&"')
    check(X.loose_op(['&', 'x']) is None and X.loose_op(['a', '?', 'b', ':', 'c']) == '?' and X.loose_op(['(', 'a', '|', 'b', ')']) is None
          and X.loose_op(['a', '-', '>', 'b', '&&', 'c']) == '&&', 'loose_op')


def r3_no_branch_switch():
    """A switch without cases, or without a block, next to the chain: no chain (it crashed the choice of chains)."""
    src = cpp('''
    #include "game.h"

    int Dispatch(int k) {
        int out = 0;
        switch (k) {
        }
        switch (k)
            case 1:
                out = 1;
        switch (k) {
            case 1:
                out = 1;
                break;
            case 2:
                out = 2;
                break;
        }
        return out;
    }
    ''')
    proven(*made(src, 'src/game/d.cpp', TINY_JOB, register__line='registryN()[KEY] = NAME;',
                 replacement='default: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'), 2, 'switches without cases before the chain')


def r3_continue():
    """continue in a flat chain leaves the do-while(0); in an else-if chain in a loop it continues the loop."""
    refused(*flat(('e->x = 1;', 'continue;')), '"continue" that leaves the do-while(0) of the flat chain', 'continue in a flat body')
    refused(*pick(('item->x = n;', 'continue;')), '"continue" that belongs to a loop of the dispatcher', 'continue in an else-if body in a loop')


def r3_replacement():
    """The replacement is whole statements, an else after it belongs to its last if, a switch case of it does not fall through."""
    refused(*tiny(branches=['a'], replacement='if (Handler h = find(k))\n\t\tif (h) h(out);'), 'that else would belong elsewhere',
            'an else-if replacement that ends in an inner if without else')
    refused(*tiny(branches=['a'], replacement='if (Handler h = find(k)) {\n\t\th(out);\n\t} else {\n\t}'),
            'that else would belong elsewhere', 'an else-if replacement that ends in an else')
    refused(*tiny(branches=['b'], replacement='int z = 0;\n\tif (Handler h = find(k)) {\n\t\th(out);\n\t}'),
            'stands after "else" and is 2 statements', 'two statements after an else')
    proven(*tiny(branches=['b'], replacement='if (Handler h = find(k))\n\t\th(out);'), 1, 'an unbraced if in the middle of the chain')
    proven(*tiny(branches=['a'], replacement='lookups++;\n\tif (Handler h = find(k)) {\n\t\th(out);\n\t}'), 1, 'two statements at the start')
    refused(*flat(replacement='if (e) break;\n\t\t\twhile (false)'), 'not a sequence of whole statements', 'a flat replacement that ends in a loop head')
    refused(*switch(branches=['7'], replacement='default: {\n\t\t\t\tbreak;\n\t\t\t}\n\t\t}\n\t\tswitch (0) {'),
            'not a sequence of whole statements', 'a replacement that closes the switch')
    refused(*switch(branches=['NPCtypeMTF'], replacement='case NPCtypeMTF: {\n\t\t\t\tfind(n->NPCtype)->update(n, s);\n\t\t\t}'),
            'can run off its end into the case after it', 'a switch replacement that falls into a case that stays')
    refused(*switch(branches=['NPCtypeMTF'], replacement='find(n->NPCtype)->update(n, s);\n\t\t\t\tbreak;'),
            'does not start with a case or default label', 'a switch replacement without a label')
    refused(*tiny(replacement='case 1:\n\t\tbreak;'), 'a case or default label outside a switch', 'a case label in an else-if replacement')


def r3_subst_names():
    """A name of a substitution text that the body declares means another thing at that site."""
    shadow = ('if (e->done) {\n                    break;', 'if (e->done) {\n                    EventFlow gFlow = EventFlow::Stop;\n                    break;')
    refused(*flat(shadow, subst__break='return gFlow;', subst__end='return gFlow;'),
            ('a substitution text mentions gFlow', 'declares a gFlow of its own'), 'a global of a substitution text that a body shadows')
    proven(*flat(subst__break='return gFlow;', subst__end='return gFlow;'), 4, 'a global of a substitution text that no body declares')


def r3_function_declarations():
    """"int helper();" and "int twice(int);" declare functions, not variables; "int z(5);" is a variable."""
    decl = ('    int out = 0;\n', '    int out = 0;\n    int helper();\n    int twice(int);\n    int z(5);\n')
    proven(*tiny(decl, ('out = 2;', 'out = z;'), **TINY_REFS), 3, 'a variable with a direct initialiser beside function declarations')
    for call in ('helper()', 'twice(4)'):
        refused(*tiny(decl, ('out = 1;', 'out = %s;' % call), **TINY_REFS), ('mentions %s' % call.split('(')[0], 'which no handler can get'),
                'a block-scope function declaration: ' + call)


def r3_register_lines():
    """register.line runs to its end, and KEY is the whole of one plain string literal."""
    refused(*tiny(register__line='registry()["KEY"] = NAME; return;'), 'register.line must be expression statements', 'a return in register.line')
    refused(*tiny(register__line='if (on) registry()["KEY"] = NAME;'), 'register.line must be expression statements', 'an if in register.line')
    refused(*tiny(register__line='registry()["KEY"] = NAME; else'), 'register.line is not whole statements', 'an else in register.line')
    for line in ('registry()[R"(KEY)"] = NAME;', 'registry()["KEY" "_v2"] = NAME;', 'registry()[u8"KEY"] = NAME;', 'registry()["KEY-v2"] = NAME;'):
        refused(*tiny(register__line=line), 'inside a string literal that is not exactly "KEY"', 'KEY in the literal of ' + line)


ROUND3 = [r3_precedence, r3_no_branch_switch, r3_continue, r3_replacement, r3_subst_names, r3_function_declarations, r3_register_lines]


def t_round3():
    for case in ROUND3:
        case()


# ----------------------------------------------- hardening round 1: one function per finding (h1_<n>_...)

SW = cpp('''
#include "game.h"

int Dispatch(int k) {
    int out = 0;
    switch (k) {
    case 1:
        out = 1;
        break;
    case 2:
        out += 20;
        break;
    case 3:
        out = 3;
        break;
    }
    return out;
}
''')
SW_JOB = J(TINY_JOB, branches=['2'], register__line='registryN()[KEY] = NAME;',
           replacement='case 2: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}')

KEYED = cpp('''
#include "game.h"

int x = 7;

long run(const std::string &key) {
    long n = 0;
    do {
        if (key == "a") {
            n += x;
            break;
        }
        if (key == "b") {
            n += 1;
            break;
        }
    } while (0);
    return n;
}
''')
KEYED_JOB = {
    'source': {'file': 'src/disp.cpp', 'function': 'run', 'key': 'key'},
    'branches': 'all',
    'handler': {'signature': 'void NAME(const std::string &key, S &s)', 'params': ['key'], 'prefix': 'h', 'file': 'src/handlers.cpp'},
    'scratch': {'struct': 'S', 'param': 's', 'mode': 'refs', 'file': 'src/scratch.h'},
    'subst': {'end': 'return;', 'break': 'return;'},
    'replacement': 'if (Handler h_ = find(key)) {\n\t\th_(key, s);\n\t\tbreak;\n\t}',
}
LOOP = ('    do {\n', '    std::vector<int> v{1, 2};\n    for (HEAD) {\n    do {\n'), ('    } while (0);\n', '    } while (0);\n    }\n')
FALLS = 'stays and does not end in break, return or goto: it falls through into'


def sw(*swaps, **changes):
    return made(SW, 'src/game/d.cpp', SW_JOB, *swaps, **changes)


def keyed(*swaps, files=None, **changes):
    return made(KEYED, 'src/disp.cpp', KEYED_JOB, *swaps, files=files, **changes)


def h1_01_label_statement():
    """A label labels the statement after it: "if (c) L: break;" ends in a break only when c holds."""
    refused(*sw(('        out = 1;\n        break;\n', '        out = 1;\n        if (k > 100) L: break;\n')), FALLS,
            'a case whose last statement is an if with a labeled break')
    refused(*tiny(('    if (k == "a") {', '    if (out == 9) {\n        out = 100;\n    } else L:\n    if (k == "a") {')),
            'the unbraced sub-statement of an if, an else or a loop', 'a chain after "else L:"')


def h1_02_switch_head():
    refused(*sw(('    switch (k) {', '    int v = 5;\n    switch (int v = k * 10; k) {'), ('out += 20;', 'out += v;'), source__key='int v = k * 10; k',
                **TINY_REFS),
            ('mentions v', 'declared in the head of the switch of the chain itself'), 'a variable of the head of the switch')


SER = cpp('''
#include "game.h"

int Dispatch(int k) {
    int out = 0;
    if (k == 1) {
        out += 1;
    }
    if (k == 3) {
        out += 30;
    }
    return out;
}
''')


def h1_03_word_assignments():
    ser = J(TINY_JOB, handler__signature='static void NAME(int &out, int &k)', handler__params=['out', 'k'],
            register__line='registryN()[KEY] = NAME;', replacement='if (HandlerK h = findK(k)) {\n\t\th(out, k);\n\t}')
    for what, write in (('or_eq', 'k or_eq 2;'), ('a parenthesised target', '(k) = 3;')):
        refused(*made(SER, 'src/game/d.cpp', ser, ('out += 1;', 'out += 1;\n        ' + write)), 'assigns "k", a part of it or a name in it',
                'a series body that assigns the key with ' + what)
    refused(*pick(('item->x = n;', 'n xor_eq 1;'), branches=['d'], handler__signature='static Flow NAME(bbRef<Items> &item, int n)'),
            'assigns n, which handler.signature takes by value', 'xor_eq to a parameter taken by value')


def h1_04_hidden_case_labels():
    fall = ('        out = 1;\n        break;\n', '        out = 1;\n')
    refused(*sw(fall, ('    case 1:', '    [[likely]] case 1:')), 'an attribute before "case"', 'a case label after an attribute')
    refused(*sw(fall, ('    case 1:\n', '    case 0:\n        out = 7;\n        break;\n    CASE(1)\n'), files={'src/game/m.h': '#define CASE(x) case x:\n'}),
            FALLS, 'a case label made by a macro')


def h1_05_nested_label():
    refused(*sw(('        out = 1;\n        break;\n', '        out = 1;\n        break;\n        {\n        L:\n            out += 100;\n        }\n'),
                ('        out = 3;\n        break;\n', '        out = 3;\n        goto L;\n')), FALLS, 'a label in a block after a break')


def h1_06_local_case_constant():
    refused(*sw(('    int out = 0;\n', '    constexpr int KA = 2;\n    int out = 0;\n'), ('case 2:', 'case KA:'), branches=['KA'],
                replacement='case KA: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'),
            ('no branch of the chain has the key "KA"', 'it names a variable of Dispatch'), 'a case label that names a local constant')


def h1_07_call_key():
    refused(*tiny(('k == "a"', 'Lower(k) == "a"'), ('k == "b"', 'Lower(k) == "b"'), ('k == "c"', 'Lower(k) == "c"'), source__key='Lower(k)',
                  replacement='if (Handler h = find(Lower(k))) {\n\t\th(out);\n\t}'), ('holds a call', 'give the chain a selector first'),
            'an if chain on a call')


def h1_08_drop_declaration():
    root, job = flat(('                e->x = 1;\n', '                switch (e->x) {\n                case 1:\n                    break;\n'
                      '                    int temp;\n                case 2:\n                    temp = 7;\n                    break;\n                }\n'))
    job['subst']['drop'].append({'line': line_of(text(root, 'src/game/ev.cpp'), 'int temp;'), 'text': 'int temp;'})
    refused(root, job, 'that the job drops as unreachable although it declares a name', 'subst.drop of a declaration a case label reaches')


def h1_09_labeled_if():
    refused(*tiny(('    if (k == "a") {', '    if (out == 9)\n    again:\n    if (k == "a") {')),
            'the unbraced sub-statement of an if, an else or a loop', 'a chain after a label under an if')


def h1_10_replacement_declaration():
    refused(*tiny(branches=['a'], replacement='Handler h = find(k);\n\tif (h) {\n\t\th(out);\n\t}'),
            'the replacement declares a name at its top level', 'a declaration at the top of the replacement')


def h1_11_text_leaves_early():
    refused(*flat(subst__goto={'bb_exit1': '{ break; return EventFlow::StopAll; }'}), '"break ;", which no statement of the text owns',
            'a substitution text that breaks before its return')


def h1_12_label_in_text():
    refused(*switch(subst__return='default: return false;'), '"default :", which no statement of the text owns',
            'a default label in a substitution text')


def h1_13_dangling_label():
    refused(*tiny(branches=['a'], replacement='if (Handler h = find(k)) L:'), 'a statement is missing after if',
            'a replacement that ends in an if over a bare label')


def h1_14_for_heads():
    for head in ('int i = 0; int x : v', 'int i = 0; int x = 3 - i; i++'):
        loop = [(a, b.replace('HEAD', head)) for a, b in LOOP]
        refused(*keyed(*loop, scratch__mode='own'), ('mentions x', 'declared in the head of an enclosing statement'), 'for (%s)' % head)


def h1_15_using_enum():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    using enum Color;\n')), '"using enum Color ;" stands before the chain',
            'using enum before the chain')


def h1_16_subst_unread_declaration():
    refused(*keyed(('            n += x;\n', '            {\n                auto [gFlow, z] = std::pair<long, long>(5, 6);\n'
                    '                if (z > 0) {\n                    break;\n                }\n            }\n'),
                   handler__signature='long NAME(const std::string &key, S &s)', subst__end='return gFlow;', subst__break='return gFlow;'),
            ('a substitution text mentions gFlow', 'declares a gFlow of its own'), 'a substitution name that a structured binding declares')


def h1_17_attribute_label():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    [[likely]] start: int x = 3;\n')), 'an attribute before "start"',
            'a declaration after a label with an attribute')


def h1_18_pragma():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    __pragma(warning(suppress: 4189)) int x = 3;\n')),
            ('mentions x', 'declared __pragma'), 'a declaration after __pragma')


def h1_19_tree_macros():
    defs = {'src/defs.h': '#define UNUSED (void)\n#define TYPE(t) t\n'}
    refused(*keyed(('    long n = 0;\n', '    int x = 3;\n    long n = 0;\n'), ('            n += x;\n', '            UNUSED x;\n            n += x;\n'),
                   files=defs), 'which the tool cannot read and which may declare x', 'a macro statement that looks like a declaration')
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    TYPE(int) *x = nullptr;\n'), files=defs),
            ('mentions x', 'declared in a statement the tool cannot read'), 'a declaration that looks like an expression')


def h1_20_local_alias():
    refused(*keyed(('    long n = 0;\n', '    using T = Derived;\n    T obj;\n    long n = 0;\n'), ('n += x;', 'n += obj.f();')),
            ('mentions obj', 'its type names T, which run declares itself'), 'a local of a type alias of the function')


def h1_21_comments_at_file_start():
    root = tree({'src/game/ev.cpp': FLAT})
    job = J(FLAT_JOB, handler__includes=[])
    old, out = proven(root, job, 4, 'handlers at the start of a new file')
    s = text(root, A_CPP)
    with open(os.path.join(root, A_CPP), 'wb') as f:
        f.write(('#define break return EventFlow::Next;\n' + s[s.index('static EventFlow updateAlpha'):]).encode('utf-8'))
    failed(old, root, job, 'the comments above it are not there', 'a #define in place of the comments of the first handler')


def h1_22_register_try():
    reg = ('#include "game.h"\n\nvoid registerEvents(Registries &reg) try {\n\treg.events.add("old", {.update = nullptr});\n'
           '} catch (...) {\n\treportRegistryError();\n}\n')
    refused(tree({'src/game/ev.cpp': FLAT, 'src/content/events/register.cpp': reg}), FLAT_JOB, 'is a function-try-block',
            'a registration function with a try block')


def h1_23_init_scope():
    refused(*con(branches=['help'], replacement='if (std::string sel = Lower(StrTemp); sel.empty()) {\n\t\t}\n'
                 '\t\tif (const ConsoleCommand *cmd = g.reg.console.find(Lower(StrTemp))) {\n\t\t\tif (!cmd->run(g, cs)) return;\n\t\t}'),
            'where sel is out of scope', 'an else after a replacement that starts with the init statement')


def h1_24_target_layout():
    a = '#include "game.h"\n#include "content/events/scratch.h"\n\nstatic EventFlow legacyStop() {\n\treturn EventFlow::Next;\n}\n'
    root = tree({'src/game/ev.cpp': FLAT, A_CPP: a})
    old, out = proven(root, FLAT_JOB, 4, 'handlers after a function of the target file')
    s = text(root, A_CPP)
    i, j = s.index('// the alpha event'), s.index('static EventFlow updateBeta')
    rest = s[:i] + s[j:]
    k = rest.index('static EventFlow legacyStop')
    with open(os.path.join(root, A_CPP), 'wb') as f:
        f.write((rest[:k] + s[i:j] + rest[k:]).encode('utf-8'))
    failed(old, root, FLAT_JOB, 'as apply writes it', 'a handler moved to another place of the target file')


def h1_25_target_macro():
    a = '#include "game.h"\n#include "content/events/scratch.h"\n\n#define e2 other\n'
    refused(tree({'src/game/ev.cpp': FLAT, 'src/content/events/gamma.cpp': a}), FLAT_JOB,
            'defines or undefines the macro e2, a name of the branch "gamma"', 'a macro of the target file')
    refused(tree({'src/game/ev.cpp': FLAT, 'src/content/events/register.cpp': '#undef add\n'}), J(FLAT_JOB, register__line='add("KEY", NAME);'),
            'defines or undefines the macro add, which a registration line names', 'a macro of the registration file')


def h1_26_include_in_if():
    src = FLAT.replace('#include "game.h"\n', '#include "game.h"\n#ifdef GAME_DEBUG_TOOLS\n#include "debug_tools.h"\n#endif\n')
    root = tree({'src/game/ev.cpp': src})
    proven(root, J(FLAT_JOB, source__includes=['#include "content/events/registry.h"'],
                   subst__drop=[{'line': line_of(src, 'return; // dead'), 'text': 'return;'}]), 4, 'an #include in an #ifdef')
    check('#include "game.h"\n#include "content/events/registry.h"\n#ifdef' in text(root, 'src/game/ev.cpp'),
          'source.includes: the line goes after the last #include outside #if blocks', text(root, 'src/game/ev.cpp'))


def h1_27_register_shadow():
    a = ('#include "game.h"\n#include "content/events/scratch.h"\n\n'
         'static EventFlow legacyIntro(bbRef<Events> &e, Game &g, EventScratch &s) {\n\treturn EventFlow::Next;\n}\n\n'
         'void registerEvents(Registries &reg) {\n\tEventUpdateFn updateIntro = legacyIntro;\n'
         '\treg.events.add("legacy", {.update = updateIntro});\n}\n')
    refused(tree({'src/game/ev.cpp': FLAT, A_CPP: a}), J(FLAT_JOB, handler__files={}, register__file=A_CPP),
            'the registration function registerEvents declares updateIntro', 'a local of the registration function named like a handler')


def h1_28_directories():
    refused(*flat(register__file='src/game/ev.cpp/register.cpp'), 'lies under src/game/ev.cpp, which is a file', 'a target under a file')
    root, job = flat()
    real, calls = os.replace, []

    def failing(a, b):
        calls.append(b)
        if len(calls) == 3:
            raise OSError('the disk is full')
        return real(a, b)
    os.replace = failing
    try:
        code, out = run('apply', jobfile(root, job), root)
    finally:
        os.replace = real
    check(code == 2 and not os.path.exists(os.path.join(root, 'src', 'content')), 'a failed write leaves the directories it made', out)


def h1_29_else_after_label():
    for what, inner in (('a label', 'L: if (h) h(out);'), ('an attribute', '[[likely]] if (h) h(out);')):
        refused(*tiny(branches=['a'], replacement='if (Handler h = find(k))\n\t\t' + inner), ('the label "L"' if what == 'a label' else 'an attribute before "if"'),
                'an inner if after %s at the end of an else-if replacement' % what)


def h1_30_text_continues():
    refused(*flat(subst__break='{ if (e->done) continue; return EventFlow::Next; }'), '"continue ;", which no statement of the text owns',
            'a substitution text with "if (...) continue;"')


def h1_31_switch_labels():
    refused(*switch(branches=['NPCtypeMTF'], replacement='case NPCtypeD2:\n\t\t\t\tif (!find(n->NPCtype)->update(n, s)) return;\n\t\t\t\tbreak;'),
            'its case labels are not exactly the keys', 'a switch replacement with the wrong case label')
    root, job = switch(branches=['NPCtypeMTF'], replacement='case NPCtypeMTF:\n\t\t\t\tif (!find(n->NPCtype)->update(n, s)) return;\n\t\t\t\tbreak;')
    proven(root, job, 1, 'switch batch 1')
    refused(root, J(job, branches=['7'], replacement_placed=True), 'no default label and no case label for 7', 'a placed switch lookup without the key')


def h1_32_first_key_message():
    refused(*tiny(source__first_key='zz'), ('none is the one source.first_key / source.index ask for', '"a" at line'), 'a first_key of no chain')


def h1_33_survey_after_batch():
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, branches=['alpha'], subst__drop=[]), 1, 'batch 1 takes the first branch')
    code, out = run('survey', os.path.join(root, 'src/game/ev.cpp'), 'UpdateEvents')
    check(code == 0 and 'chain 0: flat on "e -> EventName"' in out and 'the lookup an earlier batch placed? It stays' in out
          and 'PROBLEM' not in out, 'survey after a batch', out)


def h1_34_builtin_param_types():
    refused(*pick(handler__signature='static Flow NAME(bbRef<Items> &item, long &n)'), 'two different built-in types',
            'a parameter of another built-in type')


HARDENING1 = [h1_01_label_statement, h1_02_switch_head, h1_03_word_assignments, h1_04_hidden_case_labels, h1_05_nested_label,
              h1_06_local_case_constant, h1_07_call_key, h1_08_drop_declaration, h1_09_labeled_if, h1_10_replacement_declaration,
              h1_11_text_leaves_early, h1_12_label_in_text, h1_13_dangling_label, h1_14_for_heads, h1_15_using_enum,
              h1_16_subst_unread_declaration, h1_17_attribute_label, h1_18_pragma, h1_19_tree_macros, h1_20_local_alias,
              h1_21_comments_at_file_start, h1_22_register_try, h1_23_init_scope, h1_24_target_layout, h1_25_target_macro,
              h1_26_include_in_if, h1_27_register_shadow, h1_28_directories, h1_29_else_after_label, h1_30_text_continues,
              h1_31_switch_labels, h1_32_first_key_message, h1_33_survey_after_batch, h1_34_builtin_param_types]


def t_hardening1():
    for case in HARDENING1:
        case()


# ----------------------------------------------- hardening round 2: one function per finding (h2_<n>_...)

SER_JOB = J(TINY_JOB, handler__signature='static void NAME(int &out, int &k)', handler__params=['out', 'k'],
            register__line='registryN()[KEY] = NAME;', replacement='if (HandlerK h = findK(k)) {\n\t\th(out, k);\n\t}')
REG_H = 'src/content/h.cpp'


def h2_01_local_enum_key():
    """An enumerator of a local enum with a fixed underlying type is a name of the function, no constant key."""
    refused(*sw(('    int out = 0;\n', '    enum : int { KA = 2 };\n    int out = 0;\n'), ('case 2:', 'case KA:'), branches=['KA'],
                replacement='case KA: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'),
            ('no branch of the chain has the key "KA"', 'it names a variable of Dispatch'), 'a case label of a local enum')
    refused(*tiny(('const std::string &k', 'int k'), ('    int out = 0;\n', '    enum E : short { KA = 1, KB, KC };\n    int out = 0;\n'),
                  ('"a"', 'KA'), ('"b"', 'KB'), ('"c"', 'KC'), register__line='registryN()[KEY] = NAME;'),
            'Dispatch has 0 chains on the key "k"', 'an if chain on a local enum (its tests compare no key)')


def h2_02_unread_declarations():
    """Every name of a declaration the tool cannot read is a variable, also after its first ":" or "="."""
    for decl, n in (('int (a) = 1, b = 9;', 'b'), ('struct L : B0 {} *p = nullptr;', 'p')):
        refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    %s\n' % decl), ('out = 1;', 'out = %s ? 1 : 2;' % n), **TINY_REFS),
                ('mentions %s' % n, 'declared in a statement the tool cannot read'), 'a name after ":" or "=" of ' + decl)
    refused(*sw(('        out = 1;\n', '        enum : int { V = 9 };\n        out = 1;\n'), ('out += 20;', 'out += V;'), branches=['1'],
                replacement='case 1: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'),
            'declares V for the branches after it', 'a case that declares an enumerator for a later case')


def h2_03_pragma_label():
    for pragma in ('_Pragma("warning(disable: 4102)")', '__pragma(warning(disable: 4102))'):
        refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    %s start: int x = 3;\n' % pragma)), 'a pragma before "start"',
                'a label after ' + pragma)


def h2_04_macro_key():
    refused(*tiny(('k == "a"', 'KK == "a"'), ('k == "b"', 'KK == "b"'), ('k == "c"', 'KK == "c"'), source__key='KK',
                  files={'src/game/m.h': '#define KK k\n'}), 'source.key "KK" holds KK, a macro of the tree', 'a key that is a macro')


def h2_05_macro_constant():
    refused(*made(SER, 'src/game/d.cpp', SER_JOB, ('k == 1', 'k == ONE'), ('k == 3', 'k == THREE'),
                  files={'src/game/m.h': '#define ONE 1 || 1\n#define THREE 3\n'}),
            ('it compares the key with "ONE"', 'a macro of the tree are none'), 'a constant key that is a macro')


def h2_06_series_paren_prefix():
    refused(*made(SER, 'src/game/d.cpp', SER_JOB, ('int Dispatch(int k)', 'int Dispatch(Ev *e)'), ('k == 1', 'e->n == 1'), ('k == 3', 'e->n == 3'),
                  ('out += 1;', 'out += 1;\n        (e)->n = 3;'), source__key='e->n', handler__signature='static void NAME(int &out, Ev *&e)',
                  handler__params=['out', 'e'], replacement='if (HandlerK h = findK(e->n)) {\n\t\th(out, e);\n\t}'),
            'assigns "e -> n", a part of it or a name in it', 'a series body that assigns a parenthesised part of the key')


def h2_07_conditional_function():
    refused(tree({'src/game/d.cpp': TINY.replace('int Dispatch', '#ifdef GAME_TOOLS\nint Dispatch').replace('return out;\n}\n', 'return out;\n}\n#endif\n')}),
            TINY_JOB, 'stands inside a preprocessor conditional block', 'a dispatcher inside #ifdef')


def h2_08_replacement_head():
    """The else of a branch that stays belongs to the replacement's if: the names of its head are in scope there."""
    found = (('    int out = 0;\n', '    int out = 0;\n    int found = 0;\n'), ('out = 2;', 'found++;\n        out = 2 + found;'))
    refused(*tiny(*found, branches=['a'], replacement='if (int found = (int)registry().count(k)) {\n\t\tregistry()[k](out);\n\t}'),
            'the replacement declares found in the head of its if', 'a replacement head that captures a later branch')
    proven(*tiny(*found, branches=['a'], replacement='if (Handler h = find(k)) {\n\t\th(out);\n\t}'), 1, 'a replacement head with another name')


def h2_09_macro_in_body():
    refused(*keyed(('            n += x;\n', '            MARK(n += x);\n'), files={'src/defs.h': '#define MARK(v) v\n'}),
            'the macro MARK: a macro of the tree, which the tool cannot read', 'a body with a macro of the tree')


def h2_10_macro_in_subst():
    refused(*flat(subst__goto={'bb_exit1': 'LEAVE;'}, files={'src/game/m.h': '#define LEAVE break\n'}),
            'subst.goto.bb_exit1 holds LEAVE, a macro of the tree', 'a substitution text with a macro')
    refused(*tiny(register__line='REG(KEY, NAME);', files={'src/game/m.h': '#define REG(k, n) return\n'}),
            'register.line holds REG, a macro of the tree', 'a register pattern with a macro')


def h2_11_signature_tail():
    for sig in ('static void NAME(int &out) noexcept', '[[noreturn]] static void NAME(int &out)'):
        refused(*tiny(handler__signature=sig), 'has something after its parameter list, an attribute or a linkage', sig)


def h2_12_instance_name():
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    S m{};\n'), ('out = 1;', 'out = (int)sizeof(m);'),
                  files={'src/content/s.h': '#pragma once\nstruct S {\n};\n'}, scratch__instance='m',
                  replacement='if (Handler h = find(k)) {\n\t\th(out, m);\n\t}', **TINY_REFS),
            'mentions m, the scratch object, which the handler has as s', 'a body that names scratch.instance')


def h2_13_param_array():
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    int counts[4] = {};\n'), ('out = 1;', 'out = (int)sizeof(counts);'),
                  handler__signature='static void NAME(int &out, int counts[4])', handler__params=['out', 'counts'],
                  replacement='if (Handler h = find(k)) {\n\t\th(out, counts);\n\t}'),
            'an array parameter is a pointer', 'an array passed as an array parameter')


def h2_14_enum_fixed_base():
    refused(*tiny(('    int out = 0;\n', '    enum E : int { A = 1, B = 2 };\n    int out = 0;\n'), ('out = 1;', 'out = A;'), **TINY_REFS),
            ('mentions A', 'declared in a statement the tool cannot read'), 'an enumerator of a local enum with a base')
    refused(*keyed(('            n += x;\n', '            enum : long { gFlow = 5 };\n            n += gFlow;\n'),
                   handler__signature='long NAME(const std::string &key, S &s)', subst__end='return gFlow;', subst__break='return gFlow;'),
            ('a substitution text mentions gFlow', 'declares a gFlow of its own'), 'a substitution name a local enum declares')


def h2_15_local_type_scope():
    refused(*tiny(('    int out = 0;\n', '    enum class Kind : int { A = 1 };\n    int out = 0;\n'), ('out = 1;', 'out = (int)Kind::A;'), **TINY_REFS),
            ('mentions Kind', 'declared in a statement the tool cannot read'), 'a local type before "::"')


def h2_16_macro_scratch_name():
    refused(*tiny(('out = 2;', 'out = (int)sizeof(GVAL);'), branches=['a'], files={'src/game/m.h': '#define GVAL s\n'}, **TINY_REFS),
            'Dispatch already uses the name s (in the macro GVAL)', 'a macro that names the scratch object')


def h2_17_template():
    refused(*tiny(('int Dispatch(const std::string &k) {', 'template <typename T>\nint Dispatch(const std::string &k) {')),
            'is a function template', 'a dispatcher that is a function template')


def h2_18_register_qualified():
    for name in ('game', 'Registrar'):
        refused(*tiny(files={REG_H: '#include "game.h"\n\nvoid %s::registerAll() {\n}\n' % name}),
                'the registration function registerAll is a member of a class or namespace', 'a registration function of ' + name)


def h2_19_target_names():
    lvl = (('#include "game.h"\n', '#include "game.h"\n\nstatic int level = 7;\n'), ('out = 1;', 'out = level;'))
    refused(*tiny(*lvl, files={REG_H: '#include "game.h"\n\nstatic int level = -1;\n\nvoid registerAll() {\n}\n'}),
            'src/content/h.cpp declares level at file level, a name the branch "a" uses', 'a name of the target file')
    refused(*switch(branches=['NPCtypeMTF'], replacement='case NPCtypeMTF:\n\t\t\t\tif (!find(n->NPCtype)->update(n, s)) return;\n\t\t\t\tbreak;',
                    register__file='src/content/npcs/reg.cpp', files={'src/content/npcs/reg.cpp': 'static const int NPCtypeMTF = 99;\n\nvoid registerNpcs() {\n}\n'}),
            'declares NPCtypeMTF at file level, a constant key that a registration line names', 'a constant of the registration file')


def h2_20_temp_names():
    """A job path that is another path plus ".extract_tmp" is a file like any other."""
    root, job = tiny(scratch__file='src/content/h.cpp.extract_tmp', **{k: v for k, v in TINY_REFS.items() if k != 'scratch__file'})
    old = clone(root)
    code, out = run('apply', jobfile(root, job), root)
    check(code == 0 and 'struct S' in text(root, 'src/content/h.cpp.extract_tmp') and 'static void onA' in text(root, REG_H),
          'apply writes each file where the job puts it', out)
    code, out = run('verify', old, root, jobfile(root, job))
    check(code == 0 and last(out).startswith('EXTRACT: PROVEN 3 branches'), 'verify of what apply wrote', out)


def h2_21_register_macro():
    refused(*tiny(files={REG_H: '#include "game.h"\n\nvoid registerAll() {\n\tBAIL_IF(ready());\n}\n',
                         'src/content/m.h': '#define BAIL_IF(c) if (c) return\n'}),
            'the registration function registerAll has the macro BAIL_IF of the tree', 'a registration function with a macro')


def h2_22_includes():
    for field in ('handler', 'scratch', 'register'):
        job_error(*tiny(**{field + '__includes': ['#include "game.h"', '#define level 5']}, **TINY_REFS),
                  '%s.includes: "#define level 5" is not one line #include' % field, 'a #define in %s.includes' % field)
    for field, sig in (('handler', '#define level 5\nstatic int NAME(int &out)'), ('register', '#define level 5\nvoid registerAll()')):
        job_error(*tiny(**{field + '__signature': sig}, subst__end='return 0;'), '%s.signature holds a preprocessor directive' % field,
                  'a #define in %s.signature' % field)


def h2_23_words_in_comments():
    job_error(*tiny(register__line='registry()["x"] = NAME; // KEY'), 'register.line has no KEY (outside comments)', 'KEY in a comment')
    job_error(*tiny(register__line='registry()["KEY"] = nullptr; /* NAME */'), 'register.line has no NAME', 'NAME in a comment')
    job_error(*tiny(register__line='registry()["KEY"] = "NAME";'), 'register.line has no NAME', 'NAME in a literal')
    job_error(*tiny(handler__signature='static void onX(int &out) /* NAME */'), 'handler.signature has no NAME', 'NAME of the signature in a comment')


def h2_24_verify_new_scratch_missing():
    root, job = tiny(**TINY_REFS)
    old, out = proven(root, job, 3, 'a new scratch file and no member')
    os.remove(os.path.join(root, 'src', 'content', 's.h'))
    failed(old, root, job, 'src/content/s.h is missing in NEW', 'verify without the new scratch file')


def h2_25_non_ascii_path():
    job_error(*tiny(handler__file='src/content/év.cpp'), 'has a character that is not ASCII', 'a path with a non-ASCII letter')


def h2_26_include_comment():
    refused(tree({'src/game/d.cpp': TINY.replace('#include "game.h"', '#include /* the game */ "game.h"')}),
            J(TINY_JOB, source__includes=['#include "registry.h"']), 'source.includes: the #include after which the lines go has a comment',
            'source.includes after an #include with a comment')


def h2_27_angle_brackets():
    job_error(*tiny(replacement='if (Handler h = find<std::vector<int> >(k)) {\n\t\th(out);\n\t}'), 'replacement has "> >"', '"> >" in a job text')


def h2_28_macros_from():
    job_error(*tiny(macros_from=['../..']), 'the path "../.." must be relative to the tree', 'macros_from outside the tree')
    refused(*tiny(macros_from=['nodir']), 'macros_from: no directory nodir', 'macros_from that does not exist')
    proven(*tiny(macros_from=['.']), 3, 'macros_from "."')


def h2_29_forgot_placed():
    root, job = tiny(branches=['a'])
    proven(root, job, 1, 'batch 1')
    refused(root, J(job, branches=['b']), 'holds the replacement text already', 'batch 2 without replacement_placed')


def h2_30_flat_replacement_runs_on():
    refused(*flat(branches=['alpha'], subst__drop=[], replacement='g.reg.events.run(e, g, s);'),
            'the replacement can run on into the tests after it', 'a flat replacement that runs on')


def h2_31_register_using():
    refused(*tiny(files={REG_H: '#include "game.h"\nusing namespace legacy;\n\nvoid registerAll() {\n}\n'}),
            'the target file has "using namespace legacy ;"', 'a using-directive in the registration file')
    refused(*tiny(files={REG_H: '#include "game.h"\n\nvoid registerAll() {\n\tusing namespace legacy;\n}\n'}),
            'the registration function registerAll has "using namespace"', 'a using-directive in the registration function')


def h2_32_own_class_ctor():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    g_counter = 5;\n    Snap v;\n'), ('n += x;', 'n += x + v.k;'), scratch__mode='own'),
            'its type Snap is a class: its constructor would run where the scratch object is built', 'mode own: a constructor moved')
    proven(*keyed(('    long n = 0;\n', '    long n = 0;\n    int z = 1;\n    Snap v;\n'), ('n += x;', 'n += x + v.k + z;'), scratch__mode='own'),
           2, 'mode own: only a quiet declaration in between')


def h2_33_survey_init_lookup():
    """The placed lookup with an init statement (the shape of test_extract_jobs/*.json) is a note, no PROBLEM."""
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, branches=['alpha'], subst__drop=[], replacement='if (const EventType *t = g.reg.events.find(e->EventName); '
                   't != nullptr && t->update) {\n\t\t\t\tif (t->update(e, g, s) == EventFlow::StopAll) goto bb_exit1;\n\t\t\t\tbreak;\n\t\t\t}'),
           1, 'a flat lookup with an init statement')
    code, out = run('survey', os.path.join(root, 'src/game/ev.cpp'), 'UpdateEvents')
    check(code == 0 and 'the lookup an earlier batch placed? It stays' in out and 'PROBLEM' not in out, 'survey of a flat lookup with an init', out)
    root = tree({'src/game/d.cpp': TINY})
    proven(root, J(TINY_JOB, branches=['a'], replacement='if (Handler h = find(k); h != nullptr) {\n\t\th(out);\n\t}'), 1, 'a lookup with an init statement')
    code, out = run('survey', os.path.join(root, 'src/game/d.cpp'), 'Dispatch', 'k')
    check(code == 0 and 'the lookup an earlier batch placed? It stays' in out and 'PROBLEM' not in out, 'survey of a lookup with an init statement', out)


def h2_34_survey_constants():
    root = tree({'src/game/d.cpp': TINY.replace('"a"', 'RED').replace('"b"', 'GREEN').replace('"c"', 'BLUE')})
    code, out = run('survey', os.path.join(root, 'src/game/d.cpp'), 'Dispatch')
    check(code == 0 and 'SURVEY: 0 chains' in out and 'an if chain on named constants only is found only with KEYEXPR' in ' '.join(X.__doc__.split()),
          'the manual says what the keyless survey finds', out)
    code, out = run('survey', os.path.join(root, 'src/game/d.cpp'), 'Dispatch', 'k')
    check(code == 0 and 'SURVEY: 1 chain' in out, 'with KEYEXPR the chain on constants is found', out)


def h2_35_overloads():
    root, job = tiny(files={REG_H: '#include "game.h"\n\nvoid registerAll(int a) {\n}\n\nvoid registerAll() {\n}\n'})
    refused(root, job, 'has 2 functions registerAll', 'two registration functions')
    code, out = run('apply', jobfile(root, job), root)
    check('has no function registerAll' not in out, 'two registration functions: no "has no function"', out)
    refused(tree({'src/game/d.cpp': TINY + '\nint Dispatch(int k) {\n    return k;\n}\n'}), TINY_JOB,
            'overloads, which the tool cannot tell apart (rename one first)', 'an overloaded dispatcher')


HARDENING2 = [h2_01_local_enum_key, h2_02_unread_declarations, h2_03_pragma_label, h2_04_macro_key, h2_05_macro_constant,
              h2_06_series_paren_prefix, h2_07_conditional_function, h2_08_replacement_head, h2_09_macro_in_body, h2_10_macro_in_subst,
              h2_11_signature_tail, h2_12_instance_name, h2_13_param_array, h2_14_enum_fixed_base, h2_15_local_type_scope,
              h2_16_macro_scratch_name, h2_17_template, h2_18_register_qualified, h2_19_target_names, h2_20_temp_names,
              h2_21_register_macro, h2_22_includes, h2_23_words_in_comments, h2_24_verify_new_scratch_missing, h2_25_non_ascii_path,
              h2_26_include_comment, h2_27_angle_brackets, h2_28_macros_from, h2_29_forgot_placed, h2_30_flat_replacement_runs_on,
              h2_31_register_using, h2_32_own_class_ctor, h2_33_survey_init_lookup, h2_34_survey_constants, h2_35_overloads]


def t_hardening2():
    for case in HARDENING2:
        case()


# ----------------------------------------------- hardening round 3: one function per finding (h3_<n>_...)

KA = {'branches': ['KA'], 'replacement': 'case KA: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'}
NOT_CONST = ('no branch of the chain has the key "KA"', 'it names a variable of Dispatch')
UNREAD = 'declared in a statement the tool cannot read'
SEL = cpp('''
#include "game.h"

int Dispatch(const std::string &k) {
    int out = 0;
    if (std::string sel = k + "!"; sel == "a!") {
        out = 1;
    } else if (sel == "b!") {
        out = 2;
    } else {
        out = (int)sel.size();
    }
    return out;
}
''')
SEL_JOB = J(TINY_JOB, source__key='sel', branches=['a!', 'b!'], handler__names={'a!': 'onA', 'b!': 'onB'})
SER3 = ('        out += 30;\n    }\n', '        out += 30;\n    }\n    if (k == 5) {\n        out += 50;\n    }\n')
EV = ({'source__key': 'e->n', 'handler__signature': 'static void NAME(int &out, Ev *&e)', 'handler__params': ['out', 'e'],
       'replacement': 'if (HandlerK h = findK(e->n)) {\n\t\th(out, e);\n\t}'},
      (('int Dispatch(int k)', 'int Dispatch(Ev *e)'), ('k == 1', 'e->n == 1'), ('k == 3', 'e->n == 3')))


def ser(key, *swaps, **changes):
    """SER on another key (a global, a[i], *p) with a handler that takes only out."""
    job = J(SER_JOB, source__key=key, handler__signature='static void NAME(int &out)', handler__params=['out'],
            replacement='if (HandlerK h = findK(%s)) {\n\t\th(out);\n\t}' % key, **changes)
    return made(SER, 'src/game/d.cpp', job, ('k == 1', key + ' == 1'), ('k == 3', key + ' == 3'), *swaps)


def h3_01_declared_names():
    """Every name scope() takes for a variable is no constant key: a parameter after one the tool cannot read, a local
    read with the types of the function; in the registration function too."""
    for what, decl in (('a parameter the tool cannot read', ('int Dispatch(int k)', 'int Dispatch(int k, int (KA))')),
                       ('a parameter after a function pointer', ('int Dispatch(int k)', 'int Dispatch(void (*cb)(int), int k, int KA)')),
                       ('a local of a type the function declares a variable of', ('    int out = 0;\n', '    I base = 0;\n    I (KA) = 2;\n    int out = 0;\n'))):
        refused(*sw(decl, ('case 2:', 'case KA:'), **KA), NOT_CONST, 'a case label named like ' + what)
    refused(*sw(('case 2:', 'case KA:'), files={REG_H: '#include "game.h"\n\nvoid registerAll(int (KA)) {\n}\n'}, **KA),
            'the registration function registerAll declares KA, which a registration line names', 'a registration parameter named like a key')


def h3_02_paren_declarators():
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    int (bonus)(5);\n'), ('out = 1;', 'out = 10 + bonus;'), **TINY_REFS),
            ('mentions bonus', UNREAD), 'a parenthesised declarator with a direct initialiser')
    refused(*sw(('    int out = 0;\n', '    I base = 0;\n    I const (KA) = 2;\n    int out = 0;\n'), ('case 2:', 'case KA:'), **KA), NOT_CONST,
            'a parenthesised declarator after "I const"')


def h3_03_macro_files():
    for name in ('defs.inc', 'DEFS'):
        refused(*made(SER, 'src/game/d.cpp', SER_JOB, ('k == 1', 'k == ONE'), ('k == 3', 'k == THREE'),
                      files={'src/game/' + name: '#define ONE 1 || 1\n#define THREE 3\n'}),
                ('it compares the key with "ONE"', 'a macro of the tree are none'), 'a constant key that is a macro of ' + name)


def h3_04_macro_else():
    els, what = {'src/game/m.h': '#define ELSE else\n'}, 'the statement after the chain holds a macro of the tree'
    refused(*tiny(('        out = 3;\n    }\n', '        out = 3;\n    }\n    ELSE {\n        out = 9;\n    }\n'), files=els), what,
            'an else made by a macro after an else-if chain')
    refused(*made(SER, 'src/game/d.cpp', SER_JOB, (SER3[0], SER3[0] + '    ELSE {\n        out = 9;\n    }\n'), files=els), what,
            'an else made by a macro after a series')


def h3_05_series_qualified_write():
    refused(*ser('g', ('out += 1;', 'out += 1;\n        ::g = 3;')), 'assigns "g", a part of it or a name in it', 'a series body that assigns "::g"')


def h3_06_series_key_operands():
    for key, shown, write in (('a[i]', 'a [ i ]', 'i++;'), ('*p', '* p', 'p++;')):
        refused(*ser(key, ('out += 1;', 'out += 1;\n        ' + write)), 'assigns "%s", a part of it or a name in it' % shown,
                'a series on %s whose body does %s' % (key, write))


def h3_07_source_constant_key():
    for decl, needle in (('static const int KA = 2;', 'src/game/d.cpp declares KA at file level before Dispatch, a constant key that a '
                          'registration line names'), ('using alt::KA;', '"using alt :: KA ;" stands before Dispatch')):
        refused(*sw(('#include "game.h"\n', '#include "game.h"\n%s\n' % decl), ('case 2:', 'case KA:'), **KA), needle,
                'a constant key after "%s" in the source file' % decl)


def h3_08_include_anchor():
    inc = ['#include "registry.h"']
    root, job = tiny(('#include "game.h"\n', '#include "game.h"\nextern "C" {\n#include "cdefs.h"\n}\n'), source__includes=inc)
    proven(root, job, 3, 'source.includes and an #include in an extern "C" block')
    check(text(root, 'src/game/d.cpp').startswith('#include "game.h"\n#include "registry.h"\nextern "C" {\n'),
          'source.includes: the line goes after the last #include at file level', text(root, 'src/game/d.cpp'))
    refused(*tiny(('#include "game.h"\n', 'static const int table[] = {\n#include "t.inc"\n};\n'), source__includes=inc),
            'the file has no #include before Dispatch at file level', 'source.includes and only an #include in an initialiser')


def h3_09_names_through_macros():
    m = 'src/game/m.h'
    refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    int found = 0;\n'), ('out = 2;', 'out = 2 + FOUND;'), branches=['a'],
                  replacement='if (int found = (int)registry().count(k)) {\n\t\tregistry()[k](out);\n\t}', files={m: '#define FOUND found\n'}),
            'the replacement declares found in the head of its if', 'a replacement head and a macro of a later branch')
    refused(*sw(('        out = 1;\n', '        int q;\n        q = 5;\n        out = q;\n'), ('        out += 20;\n', '        SETQ(7);\n        out += 20;\n'),
                branches=['1'], replacement='case 1: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}', files={m: '#define SETQ(v) q = v\n'}),
            'the branch 1 declares q for the branches after it', 'a case that declares a name for the macro of a later case')
    refused(*made(SEL, 'src/game/d.cpp', SEL_JOB, ('out = (int)sel.size();', 'out = SIZE();'), files={m: '#define SIZE() (int)sel.size()\n'},
                  replacement='if (Handler h = find(k + "!")) {\n\t\th(out);\n\t}'),
            'which the branches that stay use: the replacement must start with', 'an init statement a macro of a staying branch uses')


def h3_10_series_macro_write():
    refused(*made(SER, 'src/game/d.cpp', SER_JOB, ('out += 30;', 'out += 30;\n        RESET;'), branches=['1'], files={'src/game/m.h': '#define RESET k = 0\n'}),
            'the branch 3 has the macro RESET of the tree, whose body holds an assignment', 'a series branch that stays with a macro that assigns')


def h3_11_nested_labels():
    what = 'a case or default label inside a statement of its own that no switch of the replacement owns'
    refused(*sw(replacement='case 2: {\n\t\tif (Handler h = findN(k)) {\n\t\t\th(out);\n\t\t} else {\n\t\tdefault:\n\t\t\tout = -1;\n\t\t}\n\t\tbreak;\n\t}'),
            what, 'a default label nested in the replacement of a case')
    refused(*tiny(branches=['a'], replacement='if (Handler h = find(k)) {\n\t\th(out);\n\tcase 7:\n\t\tout = 7;\n\t}'), what,
            'a case label nested in the replacement of an else-if chain')


def h3_12_signature_linkage():
    for sig in ('extern "C" void NAME(int &out)', 'extern void NAME(int &out)'):
        refused(*tiny(handler__signature=sig), 'has something after its parameter list, an attribute or a linkage', sig)


def h3_13_lookup_order():
    """A branch shaped like a placed lookup finds the new keys too: the order is checked from it, also when the job
    forgot replacement_placed and spells the lookup otherwise."""
    root, job = tiny(('k == "b"', 'k == "b" && out == 0'), branches=['a'])
    proven(root, job, 1, 'batch 1')
    refused(root, J(job, branches=['c'], replacement='if (Handler g = find((k))) {\n\t\tg(out);\n\t}'),
            'which compares no key but uses the key expression', 'batch 2 with another lookup text, without replacement_placed')
    root, job = made(SER, 'src/game/d.cpp', SER_JOB, SER3, branches=['1'])
    proven(root, job, 1, 'series batch 1')
    refused(root, J(job, branches=['5'], replacement='if (HandlerK g = findK((k))) {\n\t\tg(out, k);\n\t}'),
            'compares no key and uses the key expression', 'series batch 2 without replacement_placed')


def h3_14_using_in_body():
    refused(*keyed(('            n += x;\n', '            using enum Color;\n            n += x;\n'), handler__signature='long NAME(const std::string &key, S &s)',
                   subst__end='return Quiet;', subst__break='return Quiet;'),
            'the branch "a" has "using enum", and a substitution text names Quiet', 'a substitution text in a body with "using enum"')


def h3_15_bound_to_another_object():
    refused(*keyed(('    long n = 0;\n', '    int &a = s.a;\n    S s;\n    long n = 0;\n'), ('n += x;', 'n += x + a;'), scratch__mode='own',
                   files={'src/scratch.h': '#pragma once\nstruct S {\n\tint a = 5;\n};\n'}),
            ('mentions a', 'a reference'), 'mode own: "int &a = s.a;" before the scratch object')


def h3_16_macro_in_initialiser():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    int a = START;\n'), ('n += x;', 'n += x + b;'), files={'src/defs.h': '#define START 0; int b = 7\n'}),
            ('mentions b', UNREAD), 'a macro in an initialiser that declares another variable')


def h3_17_function_declarations():
    for decl, n, use in (('Foo *pick(long);', 'pick', 'pick(1)->v'), ('Foo &ref(int);', 'ref', 'ref(1).v')):
        refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    %s\n' % decl), ('n += x;', 'n += x + %s;' % use)), ('mentions ' + n, UNREAD),
                'a block-scope declaration ' + decl)


def h3_18_own_declarators():
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    Foo *p = create(), t = 1;\n'), ('n += x;', 'n += x + t.v;'), scratch__mode='own'),
            ('mentions t', 'its type Foo is a class', 'the declarators before it'), 'mode own: a class object after a declarator that runs code')


def h3_19_qualified_names():
    for use, n, decl in (('::helper(5)', 'helper', 'static int helper(int) { return 2; }'),
                         ('ns::helper2(5)', 'helper2', 'namespace ns {\nstatic int helper2(int) { return 20; }\n}')):
        refused(*tiny(('out = 1;', 'out = %s;' % use), files={REG_H: '#include "game.h"\n\n%s\n\nvoid registerAll() {\n}\n' % decl}),
                'src/content/h.cpp declares %s at file level, a name the branch "a" uses' % n, 'a name of the target file used as ' + use)


def h3_20_operator_functions():
    refused(*tiny(files={REG_H: '#include "game.h"\n\nstatic int operator+(const Num &, const Num &);\n\nvoid registerAll() {\n}\n'}),
            'src/content/h.cpp declares operator+ at file level', 'an operator function of the handler file')


def h3_21_using_between_cases():
    refused(*sw(('        out = 1;\n', '        using namespace foo;\n        out = 1;\n')), '"using namespace foo ;" stands among the cases of the switch',
            'a using-directive in a case before the extracted one')


def h3_22_params_declared_in_chain():
    refused(*sw(('        out += 20;\n', '        int p;\n        p = 20;\n        out += p;\n'), ('        out = 3;\n', '        p = 30;\n        out = p + 1;\n'),
                branches=['3'], handler__signature='static void NAME(int &out, int &p)', handler__params=['out', 'p'],
                replacement='case 3: {\n\t\tif (Handler h = findN(k)) h(out, p);\n\t\tbreak;\n\t}'),
            'handler.params names "p", which Dispatch declares inside the chain', 'handler.params of a variable declared between the cases')


def h3_23_user_literals():
    for decl, n in (('int b = 5_tick;', 'b'), ('std::string w = "x"_s;', 'w')):
        refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    %s\n' % decl), ('n += x;', 'n += x + (long)sizeof(%s);' % n), scratch__mode='own'),
                ('mentions ' + n, 'is not made of literals'), 'mode own: ' + decl)


def h3_24_selector_again():
    refused(*made(SEL, 'src/game/d.cpp', SEL_JOB, replacement='if (std::string sel = k + "!"; Handler h = find(sel)) {\n\t\th(out);\n\t} '
                  'else if (std::string sel = "zzz"; sel.empty()) {\n\t}'),
            'the replacement declares sel in the head of its if', 'a later head of the replacement that declares the selector again')
    proven(*made(SEL, 'src/game/d.cpp', SEL_JOB, replacement='if (std::string sel = k + "!"; Handler h = find(sel)) {\n\t\th(out);\n\t}'), 2,
           'a replacement that starts with the selector')


def h3_25_source_overloads():
    fn = ('#include "game.h"\n', '#include "game.h"\n\nstatic int helper(int a) {\n    return 2;\n}\n')
    refused(*tiny(fn, ('out = 1;', 'out = helper(5);')), 'src/game/d.cpp declares helper at file level before Dispatch (static, const',
            'a static function of the source file')
    old, out = proven(*tiny((fn[0], fn[1].replace('static ', '')), ('out = 1;', 'out = helper(5);')), 3, 'a function of the source file')
    check('the branch "a" uses helper, which src/game/d.cpp declares at file level before Dispatch' in out, 'a note names it', out)


def h3_26_pragmas():
    fp, what = '#pragma float_control(precise, off, push)\n', 'could be compiled in another way'
    refused(*tiny(('#include "game.h"\n', '#include "game.h"\n' + fp)), ('#pragma float_control', 'before Dispatch', what),
            'a float_control pragma before the dispatcher')
    refused(*tiny(files={REG_H: '#include "game.h"\n' + fp + '\nvoid registerAll() {\n}\n'}), ('src/content/h.cpp:2', what),
            'a float_control pragma in the handler file')
    proven(*tiny(('#include "game.h"\n', '#include "game.h"\n#pragma warning(disable: 4244)\n')), 3, 'a warning pragma')


def h3_27_pragma_operators():
    job_error(*tiny(handler__signature='__pragma(float_control(precise, off)) static void NAME(int &out)'),
              'handler.signature holds the pragma operator __pragma', '__pragma in handler.signature')
    job_error(*tiny(subst__end='_Pragma("float_control(precise, off)") out += 0;'), 'subst.end holds the pragma operator _Pragma',
              '_Pragma in subst.end')


def h3_28_source_using_declaration():
    refused(*tiny(('#include "game.h"\n', '#include "game.h"\nusing util::scale;\n'), ('out = 1;', 'out = (int)scale(2.5f);')),
            '"using util :: scale ;" stands before Dispatch', 'a using-declaration before the dispatcher')


def h3_29_replace_chain_note():
    old, out = proven(*tiny(replace_chain=True, replacement=None), 3, 'replace_chain without a replacement')
    check('no replacement: replace_chain takes the whole chain away' in out, 'replace_chain without a replacement: the note', out)
    old, out = proven(*tiny(replacement=None), 3, 'no replacement')
    check('no replacement: the tool does not know where the lookup stands' in out, 'no replacement: the note', out)


def h3_30_call_keys():
    for key in ('Next<int>()', 'Gen{}()'):
        refused(*tiny(('k == "a"', key + ' == "a"'), ('k == "b"', key + ' == "b"'), ('k == "c"', key + ' == "c"'), source__key=key),
                ('holds a call', 'give the chain a selector first'), 'an if chain on ' + key)
    check(not X._calls(['static_cast', '<', 'int', '>', '(', 'k', ')']), 'a cast is no call')


def h3_31_source_internal_names():
    for decl, use in (('namespace {\nint quiet(int v) {\n    return v;\n}\n}', 'quiet(1)'), ('const int LIMIT = 4;', 'LIMIT'),
                      ('struct Pt {\n    int x;\n};', '(int)sizeof(Pt)')):
        refused(*tiny(('#include "game.h"\n', '#include "game.h"\n\n%s\n' % decl), ('out = 1;', 'out = %s;' % use)),
                'at file level before Dispatch (static, const, a type, an alias or in an anonymous namespace)', 'a body that uses ' + use)


def h3_32_series_member_spellings():
    for write in ('(*e).n = 3;', 'e[0].n = 3;'):
        refused(*made(SER, 'src/game/d.cpp', SER_JOB, *EV[1], ('out += 30;', 'out += 30;\n        ' + write), branches=['1'], **EV[0]),
                'the branch 3 assigns "e -> n", a part of it or a name in it', 'a series branch that stays and does ' + write)


HARDENING3 = [h3_01_declared_names, h3_02_paren_declarators, h3_03_macro_files, h3_04_macro_else, h3_05_series_qualified_write,
              h3_06_series_key_operands, h3_07_source_constant_key, h3_08_include_anchor, h3_09_names_through_macros, h3_10_series_macro_write,
              h3_11_nested_labels, h3_12_signature_linkage, h3_13_lookup_order, h3_14_using_in_body, h3_15_bound_to_another_object,
              h3_16_macro_in_initialiser, h3_17_function_declarations, h3_18_own_declarators, h3_19_qualified_names, h3_20_operator_functions,
              h3_21_using_between_cases, h3_22_params_declared_in_chain, h3_23_user_literals, h3_24_selector_again, h3_25_source_overloads,
              h3_26_pragmas, h3_27_pragma_operators, h3_28_source_using_declaration, h3_29_replace_chain_note, h3_30_call_keys,
              h3_31_source_internal_names, h3_32_series_member_spellings]


def t_hardening3():
    for case in HARDENING3:
        case()


# ----------------------------------------------- hardening round 4: one function per finding (h4_<n>_...)

LOOKS = 'compares no key and uses the key expression'


def h4_01_series_lookups():
    """Without replacement_placed any statement in the block of a series (or of the one if a series left) may be the
    lookup of an earlier batch: an if (with or without else) whose head uses the key, an expression statement."""
    for what, b1, placed in (('one if left', ['1', '3'], 'if (HandlerK h = findK(k)) {\n\t\th(out, k);\n\t}'),
                             ('a statement', ['1'], 'callK(k, out);'),
                             ('an if with else', ['1'], 'if (HandlerK h = findK(k)) {\n\t\th(out, k);\n\t} else {\n\t}')):
        root, job = made(SER, 'src/game/d.cpp', SER_JOB, SER3, branches=b1, replacement=placed)
        proven(root, job, len(b1), 'series batch 1, lookup: ' + what)
        refused(root, J(job, branches=['5'], replacement='if (HandlerK g = findK((k))) {\n\t\tg(out, k);\n\t}'), LOOKS,
                'series batch 2 without replacement_placed, lookup: ' + what)


def h4_02_final_else_lookup():
    root, job = tiny(('    } else if (k == "c") {\n', '    } else if (out == 0) {\n        out = 9;\n    } else if (k == "c") {\n'),
                     branches=['c'], replacement='callN(k, out);')
    proven(root, job, 1, 'batch 1 puts the lookup in the final else')
    refused(root, J(job, branches=['b'], replacement='if (Handler g = find((k))) {\n\t\tg(out);\n\t}'),
            ('the branch (no key) stays', 'the final else at line'), 'batch 2 in front of a branch that stays before the final else')


def h4_03_pragma_macro():
    refused(*tiny(('#include "game.h"\n', '#include "game.h"\n#include "fp.h"\n\nFP_FAST\n'),
                  files={'src/game/fp.h': '#define FP_FAST __pragma(float_control(precise, off, push))\n'}),
            ('the macro FP_FAST, which expands to a pragma operator', 'before Dispatch'), 'a macro that expands to a pragma')
    refused(*tiny(('int Dispatch(', '__pragma(float_control(precise, off)) int Dispatch(')), ('before Dispatch', 'compiled in another way'),
            'a pragma operator in the head of the dispatcher')


def h4_04_float_keys():
    refused(*tiny(('k == "a"', 'k == 16777216'), ('k == "b"', 'k == 16777217'), ('k == "c"', 'k == 3'), register__line='registry()[KEY] = NAME;'),
            ('the key 16777217', 'beyond 2^24'), 'a number key that a float key would merge with its neighbour')


def h4_05_chain_listing():
    """The refusal lists every chain with the number source.index gives it: a nested chain before the next outer one."""
    refused(*tiny(('        out = 1;\n', '        out = 1;\n        if (k == "n1") {\n            out = 11;\n        } else if (k == "n2") {\n'
                   '            out = 12;\n        }\n'), ('    return out;\n', '    if (k == "x") {\n        out = 7;\n    } else if (k == "y") {\n'
                                                       '        out = 8;\n    }\n    return out;\n')),
            ('0: "a" at line 5, 1: "n1" at line 7 (nested), 2: "x" at line 17', 'by source.index'), 'two outer chains and a nested one')


def h4_06_switch_init():
    head = ('switch (k) {', 'switch (int b = bump(); k) {')
    refused(*sw(head, source__key='int b = bump(); k', branches='all', replace_chain=True, replacement='if (Handler h = findN(k)) h(out);'),
            'replace_chain takes the switch away and with it the init statement "int b = bump ( )"', 'replace_chain of a switch with an init')
    proven(*sw(head, source__key='int b = bump(); k', branches='all', replace_chain=True,
               replacement='if (int b = bump(); Handler h = findN(k)) h(out);'), 3, 'replace_chain that keeps the init statement')


def h4_08_fall_into_lookup():
    """A branch that stays and falls through into the placed lookup reaches the keys the job registers there."""
    lookup = 'default: {\n\t\tif (Handler h = findN(k)) h(out);\n\t\tbreak;\n\t}'
    refused(*sw(('        out += 20;\n        break;\n', '        out += 20;\n    default: {\n        if (Handler h = findN(k)) h(out);\n        break;\n    }\n'),
                branches=['1'], replacement_placed=True, replacement=lookup), ('the branch 2 stays', 'falls through into the branch at line'),
            'a case that falls into the placed default')
    refused(*keyed(('            n += 1;\n            break;\n        }\n', '            n += 1;\n        }\n        if (Handler h_ = find(key)) {\n'
                    '            h_(key, s);\n            break;\n        }\n'), ('    do {\n', '    S s{};\n    do {\n'), branches=['a'], replacement_placed=True),
            ('the branch "b" stays', 'falls through into the branch at line'), 'a flat branch that falls into the placed lookup')


def h4_09_trailing_return():
    lam = 'auto f = [](float v) -> real { return v; };\n'
    refused(*keyed(('    long n = 0;\n', '    long n = 0;\n    using real = float;\n'), ('n += x;', lam + '            n += (long)f(2.7f);')),
            ('mentions real', UNREAD), 'a lambda whose trailing return type names a local alias')
    refused(*tiny(('#include "game.h"\n', '#include "game.h"\n\nusing real = float;\n'), ('out = 1;', lam + '        out = (int)f(2.7f);')),
            'declares real at file level before Dispatch', 'a lambda whose trailing return type names an alias of the source file')


def h4_10_array_bound():
    """In "char y[sizeof(y)]" the bound names the outer y: the declared one is in scope after the whole declarator."""
    root, job = keyed(('    long n = 0;\n', '    long n = 0;\n    double y = 1.0;\n'),
                      ('n += x;', '{\n                char y[sizeof(y)];\n                n += (long)sizeof(y);\n            }'))
    proven(root, job, 2, 'an array bound that names the outer variable')
    check('double &y = s.y;' in text(root, 'src/handlers.cpp'), 'the array bound: y is bound', text(root, 'src/handlers.cpp'))
    refused(*tiny(('    int out = 0;\n', '    const int m = 4;\n    int out = 0;\n'),
                  ('out = 1;', '{\n            int m[m];\n            out = (int)sizeof(m);\n        }'), **TINY_REFS),
            ('mentions m', 'declared const'), 'an array bound that names a const local')


def h4_11_paren_declarators():
    for decl, use, n in (('int ((level)) = 5;', 'level', 'level'), ('Foo local{5};\n    Foo *(cur) = &local;', 'cur->v', 'cur')):
        refused(*tiny(('    int out = 0;\n', '    int out = 0;\n    %s\n' % decl), ('out = 1;', 'out = %s;' % use), **TINY_REFS),
                ('mentions ' + n, UNREAD), 'a declarator in parentheses: ' + decl)
    refused(*sw(('    int out = 0;\n', '    int ((KA)) = 2;\n    int out = 0;\n'), ('case 2:', 'case KA:'), **KA), NOT_CONST,
            'a case label named like a local in double parentheses')
    root, job = tiny(('    int out = 0;\n', '    int out = 0;\n    Foo::template Bar<int> q;\n'), ('out = 1;', 'out = q.v;'), **TINY_REFS)
    proven(root, job, 3, 'a type with "::template"')
    check('Foo::template Bar<int> &q = s.q;' in text(root, REG_H), 'a type with "::template": q is bound', text(root, REG_H))


def h4_12_qualified_internal():
    refused(*tiny(('#include "game.h"\n', '#include "game.h"\n\nstatic int counter = 7;\n'), ('    int out = 0;\n', '    int out = 0;\n    int counter = 5;\n'),
                  ('out = 2;', 'out = 2 + ::counter;')),
            'declares counter at file level before Dispatch (static', '"::counter" with a local counter in the dispatcher')


def h4_13_own_first_statement():
    refused(*keyed(('    long n = 0;\n', '    long n = 0, b = f();\n    Foo g;\n'), ('n += x;', 'n += x + g.v;'), scratch__mode='own'),
            ('mentions g', 'its type Foo is a class'), 'mode own: a class object after a declarator of the first member\'s statement that runs code')


def h4_15_declaration_names():
    for decl, use, n in (('typedef enum { Red = 1, Green = 2 } Col;', 'Red', 'Red'), ('typedef long I1, *PI1;', '(int)sizeof(I1)', 'I1'),
                         ('typedef struct Pt {\n    int x;\n} PT;', '(int)sizeof(Pt)', 'Pt'), ('enum E2 { Red2 = 1 } e1;', 'Red2', 'Red2')):
        refused(*tiny(('#include "game.h"\n', '#include "game.h"\n\n%s\n' % decl), ('out = 1;', 'out = %s;' % use)),
                'declares %s at file level before Dispatch (static' % n, 'a body that uses %s of "%s"' % (n, decl))
    refused(*tiny(('out = 1;', 'out = Red;'), files={REG_H: '#include "game.h"\n\ntypedef enum { Black = 0, Red = 7 } Pal;\n\nvoid registerAll() {\n}\n'}),
            'src/content/h.cpp declares Red at file level, a name the branch "a" uses', 'an enumerator of a typedef in the handler file')
    refused(*sw(('case 2:', 'case KA:'), files={REG_H: '#include "game.h"\n\ntypedef enum { KA = 99 } X;\n\nvoid registerAll() {\n}\n'}, **KA),
            'src/content/h.cpp declares KA at file level, a constant key', 'an enumerator of a typedef in the registration file')


def h4_16_trailing_prototype():
    proto = ('#include "game.h"\n', '#include "game.h"\n\nstatic auto helper(int a) -> int;\n')
    proven(*tiny(proto), 3, 'a static prototype with a trailing return type declares no "int"')
    refused(*tiny(proto, ('out = 1;', 'out = helper(1);')), 'declares helper at file level before Dispatch (static', 'it declares helper')


def h4_17_signature_comment():
    job_error(*tiny(handler__signature='static void NAME(int &out) // the handler'), 'handler.signature ends in a // comment',
              'a // comment at the end of handler.signature')
    job_error(*tiny(register__signature='void registerAll() // all of them'), 'register.signature ends in a // comment',
              'a // comment at the end of register.signature')


def h4_18_named_file_compared():
    other = 'src/content/def.cpp'
    root, job = tiny(handler__file=other, handler__files={'a': REG_H, 'b': REG_H, 'c': REG_H}, files={other: 'int fallback = 1;\n'})
    old, out = proven(root, job, 3, 'a handler.file that gets no handler')
    edit(root, other, 'fallback = 1', 'fallback = 2')
    failed(old, root, job, 'a handler file of the job that gets no handler', 'a change of the handler.file that gets no handler')


def h4_19_postfix_after_head():
    root, job = tiny(('int Dispatch(const std::string &k)', 'int Dispatch(const std::string &k, Ev *n)'), ('out = 1;', 'if (out == 0) n->x++;\n        out = 1;'),
                     handler__signature='static void NAME(int &out, Ev *n)', handler__params=['out', 'n'])
    old, out = proven(root, job, 3, '"if (c) n->x++;" with n by value')
    check('n is taken by value; no extracted body assigns it' in out, '"if (c) n->x++;": the note', out)
    proven(*made(SER, 'src/game/d.cpp', SER_JOB, ('out += 1;', 'if (k > 0) out++;')), 2, '"if (k > 0) out++;" in a series on k')


def h4_20_jump_notes():
    old, out = proven(tree({'src/game/item.cpp': PICK}), PICK_JOB, 3, 'a return with a substitution')
    check('line 16: this return ends PickItem; its substitution "return Flow::Quit;" must mean that' in out, 'the note of a return', out)
    old, out = proven(tree({'src/game/item.cpp': PICK}), J(PICK_JOB, handler__signature='static void NAME(bbRef<Items> &item, int &n)',
                                                          subst__end=None, subst__break='return;', subst__return='return;'), 3, 'a void handler')
    check('its substitution "return;" must mean that (the handler is void' in out, 'the note of a return in a void handler', out)


def h4_22_call_key_advice():
    refused(*ser('Rand(2)'), ('holds a call', 'a series on it is no dispatch'), 'a series on Rand(2)')
    refused(*tiny(('k == "a"', 'f(k) == "a"'), ('k == "b"', 'f(k) == "b"'), ('k == "c"', 'f(k) == "c"'), source__key='f(k)'),
            ('give the chain a selector first', 'not for Rand'), 'an else-if chain on f(k)')


def h4_23_drop_twice():
    root, job = flat()
    d = job['subst']['drop'][0]
    job_error(root, J(job, subst__drop=[d, d]), 'subst.drop lists line %d twice' % d['line'], 'a subst.drop entry twice')


HARDENING4 = [h4_01_series_lookups, h4_02_final_else_lookup, h4_03_pragma_macro, h4_04_float_keys, h4_05_chain_listing, h4_06_switch_init,
              h4_08_fall_into_lookup, h4_09_trailing_return, h4_10_array_bound, h4_11_paren_declarators, h4_12_qualified_internal,
              h4_13_own_first_statement, h4_15_declaration_names, h4_16_trailing_prototype, h4_17_signature_comment, h4_18_named_file_compared,
              h4_19_postfix_after_head, h4_20_jump_notes, h4_22_call_key_advice, h4_23_drop_twice]


def t_hardening4():
    for case in HARDENING4:
        case()


def t_trials():
    """Findings of the trial extractions of the real dispatchers."""
    # source.includes: the dispatcher needs the registry and scratch headers; the lines are proven like the rest
    inc = ['#include "game.h"', '#include "content/events/registry.h"', '#include  <vector>', '#include "content/events/registry.h"']
    for eol in ('\n', '\r\n'):
        root = tree({'src/game/ev.cpp': FLAT.replace('\n', eol)})
        old, out = proven(root, J(FLAT_JOB, source__includes=inc), 4, 'source.includes')
        src = text(root, 'src/game/ev.cpp')
        check(src.startswith(('// test input: a flat chain inside a loop\n#include "game.h"\n#include "content/events/registry.h"\n'
                              '#include  <vector>\n\nint helper(').replace('\n', eol)), 'source.includes: the lines after the last #include', src)
        check(src.count('registry.h') == 1 and src.count('"game.h"') == 1, 'source.includes: each line once', src)
        check('src/game/ev.cpp: after line 2 (#include "game.h") the lines' in out, 'source.includes: the report names them', out)
        # an include line the job does not name is still a change of the source file
        edit(root, 'src/game/ev.cpp', '#include  <vector>', '#include  <vector>' + eol + '#include <map>')
        failed(old, root, J(FLAT_JOB, source__includes=inc), 'without the extracted branches, with the replacement', 'an include not in the job')
    # a second batch: the lines are there, nothing is added
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, branches=['beta2'], source__includes=inc[1:2]), 1, 'source.includes batch 1')
    proven(root, J(FLAT_JOB, branches=['alpha'], replacement_placed=True, subst__drop=[], source__includes=inc[1:2]), 1, 'source.includes batch 2')
    check(text(root, 'src/game/ev.cpp').count('registry.h') == 1, 'source.includes: batch 2 adds nothing', text(root, 'src/game/ev.cpp'))
    root = tree({'src/game/ev.cpp': FLAT.replace('#include "game.h"\n', '')})
    refused(root, J(FLAT_JOB, source__includes=inc[1:2]), 'source.includes: the file has no #include before UpdateEvents', 'no #include')
    code, out = run('apply', jobfile(root, J(FLAT_JOB, source__includes=['#include "a.h" int x;'])), root, '--dry-run')
    check(code == 2 and 'source.includes' in last(out), 'source.includes: a line that is not one #include', out)
    # register.alias with ALIAS and NAME only
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, register__alias='t.emplace("ALIAS", NAME);'), 4, 'alias without KEY')
    check('\tt.emplace("beta2", updateBeta);\n' in text(root, 'src/content/events/register.cpp'), 'alias with NAME',
          text(root, 'src/content/events/register.cpp'))
    code, out = run('apply', jobfile(root, J(FLAT_JOB, register__alias='t.emplace("ALIAS");')), root, '--dry-run')
    check(code == 2 and 'register.alias has neither KEY nor NAME' in last(out), 'alias with neither KEY nor NAME', out)
    # branches "all" in a later batch: the placed lookup is no leftover branch
    root = tree({'src/game/ev.cpp': FLAT})
    proven(root, J(FLAT_JOB, branches=['beta2']), 1, 'all, batch 1')
    old, out = proven(root, J(FLAT_JOB, replacement_placed=True, subst__drop=[]), 3, 'all, batch 2')
    check('not extractable by key' not in out, 'branches "all": the placed lookup is reported as a leftover', out)


# ------------------------------------------------------------------------- the real files (optional)

# (file under src/game, function, key, kind, lines, branches) of the outermost chain at commit 0f84260
DISPATCHERS = [
    ('event/update_events.cpp', 'UpdateEvents', 'e->EventName', 'flat', '43-8976', 73),
    ('world/fill_room.cpp', 'FillRoom', 'r->roomTemplate->Name', 'flat', '25-3760', 75),
    ('ui/console.cpp', 'UpdateConsole', 'sel', 'elseif', '207-995', 57),
    ('ui/console.cpp', 'UpdateConsole', 'sel2', 'elseif', '217-375', 19),
    ('ui/hud.cpp', 'DrawGUI', 'SelectedItem->itemtemplate->tempname', 'elseif', '1099-2518', 38),
    ('ui/hud.cpp', 'DrawGUI', 'sel', 'elseif', '784-821', 15),
    ('item/scp914.cpp', 'Use914', 'item->itemtemplate->name', 'elseif', '13-657', 23),
    ('item/scp914.cpp', 'Use914', 'item->itemtemplate->tempname', 'elseif', '586-656', 3),
    ('event/event_system.cpp', 'QuickLoadEvents', 'e->EventName', 'elseif', '284-547', 8),
    ('save/load_game.cpp', 'LoadGame', 'e->EventName', 'elseif', '617-646', 5),
    ('save/load_game.cpp', 'LoadGameQuick', 'e->EventName', 'elseif', '1395-1406', 2),
    ('app/startup.cpp', 'InitNewGame', 'e->EventName', 'series', '685-696', 3),
    ('item/item_system.cpp', 'PickItem', 'item->itemtemplate->tempname', 'elseif', '293-395', 11),
    ('item/item_system.cpp', 'DropItem', 'item->itemtemplate->tempname', 'elseif', '443-470', 9),
    ('item/item_system.cpp', 'RemoveItem', 'SelectedItem->itemtemplate->tempname', 'elseif', '95-109', 7),
    ('npc/npc_system.cpp', 'UpdateNPCs', 'n->NPCtype', 'switch', '631-4986', 19),
    ('npc/npc_system.cpp', 'CreateNPC', 'NPCtype', 'switch', '18-542', 20),
    ('npc/ai.cpp', 'NPCSpeedChange', 'n->NPCtype', 'switch', '570-589', 1),
    ('npc/mtf.cpp', 'UpdateMTFUnit', 'n->NPCtype', 'switch', '28-101', 18),
    ('npc/ai.cpp', 'Console_SpawnNPC', 'c_input', 'elseif', '356-443', 21),
]

# (job of test_extract_jobs/, branches it extracts), applied one after the other on one copy of the snapshot
JOBS = [('console.json', 56), ('events_batch1.json', 7), ('events_batch2.json', 3), ('fillroom_batch1.json', 6), ('npcs_batch1.json', 5)]


def t_real(snap):
    game = os.path.join(snap, 'src', 'game')
    for rel, fn, key, kind, lines, n in DISPATCHERS:
        code, out = run('survey', os.path.join(game, rel), fn, key)
        check(code == 0 and last(out).startswith('SURVEY: '), 'survey of %s crashed or refused' % fn, out)
        want = '%s on "%s", lines %s, %d branches' % (kind, ' '.join(t.text for t in X.frag(key)), lines, n)
        check(any(line.startswith('chain ') and want in line for line in out.splitlines()), 'survey of %s: no chain "%s"' % (fn, want),
              '\n'.join(x for x in out.splitlines() if x.startswith('chain ')))
        chains = 0
        for line in out.splitlines():
            m = re.match(r'  accounted: (\d+) branches, (\d+) tokens in branches \+ (\d+) of the chain\'s frame = (\d+) tokens', line)
            if m:
                chains += 1
                check(int(m.group(2)) + int(m.group(3)) == int(m.group(4)), 'survey of %s: tokens not accounted for' % fn, line)
        heads = [x for x in out.splitlines() if x.startswith('chain ')]
        check(chains == len(heads) > 0, 'survey of %s: %d chains, %d accounted' % (fn, len(heads), chains))
        for head in heads:                              # every branch of every chain is listed
            num = int(re.search(r', (\d+) branches', head).group(1))
            at = out.index(head)
            block = out[at:out.index('  accounted:', at)]
            check(len(re.findall(r'^  #\d+ ', block, flags=re.M)) == num, 'survey of %s: branches missing in the list' % fn, head)
    COUNT['trees'] += 1
    root = os.path.join(TMP, 'real')
    shutil.copytree(os.path.join(snap, 'src'), os.path.join(root, 'src'))
    before = clone(root)
    # every chain as a whole, with a made-up job (all branches with a pure condition, mode refs): planned and proven, not written
    for rel, fn, key, kind, lines, n in DISPATCHERS:
        rel = 'src/game/' + rel
        f = X.Fn(X.Src(rel, open(os.path.join(root, rel), 'rb').read()), fn)
        ch = [c for c in X.chains(f, [t.text for t in X.frag(key)]) if lines.startswith('%d-' % c.line)][0]
        picks = [b for b in ch.branches if b.keys and not b.why]
        init = ' '.join(X.texts(f.c, *ch.init)) + '; ' if ch.init else ''
        job = {'source': {'file': rel, 'function': fn, 'key': key, 'first_key': ch.branches[0].keys[0][0]},
               'branches': [b.keys[0][0] for b in picks],
               'handler': {'signature': 'static void NAME(Game_ &game_, Scratch_ &scratch_)', 'params': [], 'prefix': 'h',
                           'file': 'src/content/sweep/handlers.cpp'},
               'scratch': {'struct': 'Scratch_', 'param': 'scratch_', 'mode': 'refs', 'file': 'src/content/sweep/scratch.h'},
               'subst': {'end': '', 'break': 'return;', 'return': 'return;', 'goto': {'bb_exit1': 'return;'}},
               'replacement': {'flat': 'if (lookup_()) {\n\tbreak;\n}', 'elseif': 'if (%slookup_()) {\n}' % init, 'series': 'lookup_();',
                               'switch': '' if any(b.default for b in ch.branches) else 'default: {\n\tlookup_();\n\tbreak;\n}'}[ch.kind]}
        if len(picks) == len(ch.branches) and ch.kind in ('switch', 'elseif'):
            job['replace_chain'], job['replacement'] = True, 'lookup_();'
        code, out = run('apply', jobfile(root, job), root, '--dry-run')
        check(code == 0 and last(out).startswith('EXTRACT: PROVEN %d branches' % len(picks)) and len(picks) >= n - 1,
              'the whole chain of %s on %s' % (fn, key), out[-3000:])
    os.remove(os.path.join(root, 'job.json'))
    check(state(root) == state(before), 'apply --dry-run wrote something')
    for name, n in JOBS:
        job = os.path.join(HERE, 'test_extract_jobs', name)
        prev = clone(root)
        code, out = run('apply', job, root)
        check(code == 0 and last(out).startswith('EXTRACT: PROVEN %d branches' % n), 'job %s on the snapshot' % name, out[-3000:])
        code, out = run('verify', prev, root, job)
        check(code == 0 and last(out).startswith('EXTRACT: PROVEN %d branches' % n), 'verify of job %s' % name, out[-3000:])
        shutil.rmtree(prev)
    # every job touched only what it names: the rest of src is byte for byte the snapshot
    a, b = state(before), state(root)
    changed = sorted(f for f in set(a) | set(b) if a.get(f) != b.get(f))
    check(all(f.startswith('src/content/') or f in ('src/game/ui/console.cpp', 'src/game/event/update_events.cpp',
                                                    'src/game/world/fill_room.cpp', 'src/game/npc/npc_system.cpp') for f in changed),
          'the jobs changed other files', '\n'.join(changed))
    check(len([f for f in changed if f.startswith('src/game/')]) == 4, 'the four dispatchers changed', '\n'.join(changed))


# ------------------------------------------------------------------------------------------- analyse

AN_STRUCT = cpp('''
#pragma once
struct Scratch {
    int a = 0;
    int b = 0;
    int c = 0;
    int d = 0;
    int e = 0;
    int f = 0;
    int g = 0;
    int h = 0;
    int k = 0;
    int m = 0;
    int q = 0;
    int u = 0;
    int v = 0;
    int w = 0;
    int blk = 0;
    int pro = 0;
    int tail = 0;
    int cond = 0;
    int mixed = 0;
    int shadow = 0;
    int lam = 0;
    std::string str = "";
    int ifelse = 0;
    int lv = 0;
    int carry = 0;
    int unused = 0;
};
''')

AN_DISPATCH = cpp('''
#include "s.h"

void Dispatch() {
    Scratch s;
    int &pro = s.pro;
    int &a = s.a;
    int &tail = s.tail;
    int &cond = s.cond;
    pro = 1; // prologue
    for (Ev *ev = first(); ev != nullptr && cond < 3; ev = next(ev)) {
        hooks(ev)(*ev, s);
    }
    tail++; // tail
}
''')

AN_HANDLERS = cpp('''
#include "s.h"

static void hOne(Ev &ev, Scratch &s) {
    int &a = s.a;
    int &b = s.b;
    int &c = s.c;
    int &d = s.d;
    int &e = s.e;
    int &f = s.f;
    int &g = s.g;
    int &h = s.h;
    int &k = s.k;
    int &m = s.m;
    int &q = s.q;
    int &u = s.u;
    int &v = s.v;
    int &w = s.w;
    int &blk = s.blk;
    int &cond = s.cond;
    int &mixed = s.mixed;
    int &shadow = s.shadow;
    int &lam = s.lam;
    std::string &str = s.str;
    int &ifelse = s.ifelse;
    int &lv = s.lv;
    int &carry = s.carry;
    a = ev.x;
    for (b = 0; b < 3; b++) use(b);
    if (ev.y) c = 1;
    while (more()) {
        d = 1;
    }
    use(d); // d after the loop
    switch (ev.z) {
        case 1:
            e = 1;
            break;
    }
    ev.y ? (f = 1) : (f = 2);
    ev.y && (g = 1);
    [&] { h = 1; }();
    [&] { use(k); }();
    k = 1;
    fill(m);
    m = 2;
    int *pq = &q;
    q = 1;
    u += 1;
    v++;
    w = w + 1;
    {
        blk = 1;
    }
    cond = 0;
    mixed = 1;
    {
        int shadow = 2;
        use(shadow);
    }
    shadow = 3;
    lam = 4;
    [=] { return lam; }();
    str = "x";
    if (ev.y) {
        ifelse = 1;
    } else {
        ifelse = 2;
    }
    use(ifelse);
    if (ev.y) {
        lv = 1;
    } else {
        return;
    }
    use(lv);
    if (ev.y) carry = 1;
    use(carry); // carry
}

static void hTwo(Ev &ev, Scratch &s) {
    int &a = s.a;
    int &mixed = s.mixed;
    a = 5;
    use(mixed); // mixed
}
''')


def t_analyse():
    """The analysis of M32: one member per case of the rule, the report, --write, a refusal."""
    root = tree({'src/game/s.h': AN_STRUCT, 'src/game/d.cpp': AN_DISPATCH, 'src/content/h.cpp': AN_HANDLERS})
    before = state(root)
    code, out = run('analyse', root, 'src/game/d.cpp', 'Dispatch', 'Scratch')
    check(code == 0 and last(out) == 'ANALYSE: 26 members of Scratch: 6 private, 20 kept (3 used by the dispatcher, 12 maybe read before '
          'a handler writes them); nothing written', 'analyse: the verdict', out)
    check(state(root) == before, 'analyse without --write wrote something', out)
    lines = {x.split(':')[0].split()[1]: x.split()[0] for x in out.splitlines() if x.startswith(('  kept ', '  private '))}
    want = {x: 'private' for x in ('a', 'b', 'shadow', 'lam', 'str', 'unused')}
    check({x for x, v in lines.items() if v == 'private'} == set(want) and len(lines) == 26, 'analyse: private members', out)
    h = 'src/content/h.cpp:%d'
    for needle in ('  private  a: 2 handlers write it first (hOne, hTwo)\n', '  private  unused: no handler binds it\n',
                   '  kept     pro: used by the dispatcher Dispatch (src/game/d.cpp:%d)\n' % line_of(AN_DISPATCH, 'pro = 1;'),
                   '  kept     tail: used by the dispatcher Dispatch (src/game/d.cpp:%d)\n' % line_of(AN_DISPATCH, 'tail++;'),
                   '  kept     cond: used by the dispatcher Dispatch (src/game/d.cpp:%d)\n' % line_of(AN_DISPATCH, 'cond < 3'),
                   '  kept     ifelse: writes it on every path before reading it, but not first at the top level: hOne (%s)\n'
                   % h % line_of(AN_HANDLERS, 'ifelse = 1;'),
                   '  kept     lv: writes it on every path before reading it, but not first at the top level: hOne (%s)\n'
                   % h % line_of(AN_HANDLERS, 'lv = 1;'),
                   '  kept     blk: writes it on every path before reading it, but not first at the top level: hOne',
                   '  kept     carry: may read the value it is given: hOne (%s)\n' % h % line_of(AN_HANDLERS, 'use(carry);'),
                   '  kept     d: may read the value it is given: hOne (%s)\n' % h % line_of(AN_HANDLERS, 'use(d);'),
                   '  kept     c: writes it on every path before reading it, but not first at the top level: hOne (%s)\n'
                   % h % line_of(AN_HANDLERS, 'if (ev.y) c'),
                   '  kept     e: writes it on every path before reading it, but not first at the top level: hOne (%s)\n'
                   % h % line_of(AN_HANDLERS, 'e = 1;'),
                   '  kept     mixed: may read the value it is given: hTwo (%s)\n' % h % line_of(AN_HANDLERS, 'use(mixed)'),
                   '  kept     k: may read the value it is given: hOne (%s)\n' % h % line_of(AN_HANDLERS, 'use(k)'),
                   '  kept     w: may read the value it is given: hOne (%s)\n' % h % line_of(AN_HANDLERS, 'w = w + 1;'),
                   'the dispatcher binds pro a tail cond; passes s at line %d\n' % line_of(AN_DISPATCH, 'hooks(ev)')):
        check(needle in out, 'analyse: the report lacks "%s"' % needle.strip(), out)
    for x in ('f', 'g', 'h', 'm', 'q', 'u', 'v'):                       # ternary, &&, lambda, reference, address, +=, ++
        check('  kept     %s: may read the value it is given: hOne' % x in out, 'analyse: %s is not kept as read' % x, out)
    # --write: the private members become handler locals; the struct and the dispatcher lose them
    code, out = run('analyse', root, 'src/game/d.cpp', 'Dispatch', 'Scratch', '--write')
    check(code == 0 and last(out).endswith('; written: src/content/h.cpp, src/game/d.cpp, src/game/s.h'), 'analyse --write', out)
    H, D, S = text(root, 'src/content/h.cpp'), text(root, 'src/game/d.cpp'), text(root, 'src/game/s.h')
    check(H.count('\tint a = 0;\n') == 2 and '\tint b = 0;\n\tint &c = s.c;\n' in H and '\tint shadow = 0;\n\tint lam = 0;\n\tstd::string str = "";\n'
          in H and 'int &a' not in H, 'analyse --write: the handler locals', H)
    check('int &a' not in D and '\tScratch s;\n\tint &pro = s.pro;\n\tint &tail = s.tail;\n' in D, 'analyse --write: the dispatcher', D)
    check(all(' %s = ' % x not in S for x in want) and '\tint c = 0;\n' in S and S.count(' = ') == 20, 'analyse --write: the struct', S)
    check(not [f for f in state(root) if f.endswith('.extract_tmp')], 'analyse --write left a temporary file')
    code, out = run('analyse', root, 'src/game/d.cpp', 'Dispatch', 'Scratch')
    check(code == 0 and last(out).startswith('ANALYSE: 20 members of Scratch: 0 private, 20 kept'), 'analyse after --write', out)
    # refusals write nothing
    for name, files, needle in (
            ('the scratch parameter used otherwise', {'src/content/h.cpp': AN_HANDLERS.replace('use(mixed); // mixed', 'other(s);')},
             'hTwo mentions its scratch parameter s outside its binding lines'),
            ('a reference member', {'src/game/s.h': AN_STRUCT.replace('int a = 0;', 'int &a;')}, 'one of the modes'),
            ('no scratch object', {'src/game/d.cpp': AN_DISPATCH.replace('Scratch s;', 'Scratch s{};')}, 'declares 0 objects')):
        files = dict({'src/game/s.h': AN_STRUCT, 'src/game/d.cpp': AN_DISPATCH, 'src/content/h.cpp': AN_HANDLERS}, **files)
        root = tree(files)
        before = state(root)
        code, out = run('analyse', root, 'src/game/d.cpp', 'Dispatch', 'Scratch', '--write')
        check(code == 1 and last(out).startswith('EXTRACT: FAILED (refused') and needle in out, 'analyse refuses %s' % name, out)
        check(state(root) == before, 'analyse --write wrote something although it refused %s' % name, out)


RS_STRUCT = cpp('''
#pragma once

struct RS {
    int &a;
    int &b;
    std::string &str;
    bbRef<Item> &r;
    int &used;
    int &call;
    int &par;
    int &unset;
};
''')

RS_DISPATCH = cpp('''
#include "rs.h"

void Run(int par, int key) {
    int a = 0, used = 1, b = 2;
    std::string str;
    bbRef<Item> r;
    int call = compute();
    int unset;
    prologue(used);
    if (key == 1) {
        RS rs{a, b, str, r, used, call, par, unset};
        if (const RDef *d = find(key); d != nullptr) {
            d->run(g(), rs);
        } else if (const RDef *d2 = other(key); d2 != nullptr) {
            d2->run(g(), rs);
        }
    }
    tail(used);
}
''')

RS_HANDLERS = cpp('''
#include "rs.h"

static void runOne(G &g, RS &s) {
    int &a = s.a;
    int &b = s.b;
    std::string &str = s.str;
    int &used = s.used;
    use(a); // the first value: private all the same
    b++;
    str += "x";
    use(used);
}

static void runTwo(G &g, RS &s) {
    bbRef<Item> &r = s.r;
    int &call = s.call;
    int &par = s.par;
    int &unset = s.unset;
    r = make();
    use(call, par, unset);
}
''')

PS_STRUCT = cpp('''
#pragma once

// The locals of Pick
// that the handlers use.
struct PS {
    int &z;
    bbRef<Ev> &e;
};

struct PDef {
    std::function<int(Item &item, G &g, PS &s)> pick;
};
''')

PS_DISPATCH = cpp('''
#include "ps.h"

void Pick(Item &item) {
    bbRef<Ev> e;
    int z = 0;
    int n = 0;
    for (n = 0; n < 10; n++) {
        if (slot(n) == nullptr) {
            PS s{z, e};
            if (const PDef *d = find(item); d != nullptr) {
                if (d->pick(item, g(), s) == 2) return;
            }
            put(n, item);
            break;
        }
    }
}
''')

PS_HANDLERS = cpp('''
#include "ps.h"

static int pickOne(Item &item, G &g, PS &s) {
    int &z = s.z;
    use(z);
    return 0;
}

static int pickTwo(Item &item, G &g, PS &s) {
    bbRef<Ev> &e = s.e;
    int &z = s.z;
    e = first();
    return z;
}
''')

OS_STRUCT = cpp('''
#pragma once

// The locals of Load.
struct OS {
    int i = 0;
    bbRef<Npc> n;
};

struct ODef {
    std::function<void(Ev &e, G &g, OS &s)> load;
};
''')

OS_DISPATCH = cpp('''
#include "os.h"

void Load(Ev &e) {
    int pvt = 0;
    OS s;
    int &i = s.i;
    bbRef<Npc> &n = s.n;
    if (const ODef *d = find(e); d != nullptr) d->load(e, g(), s);
    done(pvt);
}
''')

OS_HANDLERS = cpp('''
#include "os.h"

static void loadOne(Ev &e, G &g, OS &s) {
    int &i = s.i;
    i++;
}

static void loadTwo(Ev &e, G &g, OS &s) {
    bbRef<Npc> &n = s.n;
    use(n);
}
''')


def t_analyse_single():
    """The analysis of M32 for single-branch dispatchers: mode "refs", a call in a loop that leaves, the removal of a
    struct that ends up empty, and what makes a dispatcher a loop dispatcher."""
    files = {'src/game/rs.h': RS_STRUCT, 'src/game/d.cpp': RS_DISPATCH, 'src/content/h.cpp': RS_HANDLERS}
    root = tree(files)
    before = state(root)
    code, out = run('analyse', root, 'src/game/d.cpp', 'Run', 'RS')
    check(code == 0 and last(out) == 'ANALYSE: 8 members of RS: 4 private, 4 kept (1 used by the dispatcher, 3 declared so that '
          'they cannot move, 4 maybe read before a handler writes them); nothing written', 'analyse refs: the verdict', out)
    check(state(root) == before, 'analyse refs without --write wrote something', out)
    for needle in ('mode refs', 'rule: a single-branch dispatcher', '  private  a: the dispatcher does not use it; 1 handler binds it (runOne)\n',
                   '  kept     used: used by the dispatcher Run (src/game/d.cpp:%d)' % line_of(RS_DISPATCH, 'prologue(used)'),
                   '  kept     call: its initialiser "compute()" may have an effect', '  kept     par: a parameter of the dispatcher',
                   '  kept     unset: declared without an initialiser', 'passes rs at line %d, %d' % (
                       line_of(RS_DISPATCH, 'd->run'), line_of(RS_DISPATCH, 'd2->run'))):
        check(needle in out, 'analyse refs: the report lacks "%s"' % needle.strip(), out)
    code, out = run('analyse', root, 'src/game/d.cpp', 'Run', 'RS', '--write')
    check(code == 0 and last(out).endswith('; written: src/content/h.cpp, src/game/d.cpp, src/game/rs.h'), 'analyse refs --write', out)
    H, D, S = text(root, 'src/content/h.cpp'), text(root, 'src/game/d.cpp'), text(root, 'src/game/rs.h')
    check('\tint a = 0;\n\tint b = 2;\n\tstd::string str;\n\tint &used = s.used;\n' in H and '\tbbRef<Item> r;\n\tint &call = s.call;\n' in H,
          'analyse refs --write: the handler locals', H)
    check('\tint used = 1;\n\tint call = compute();\n' in D and '\t\tRS rs{used, call, par, unset};\n' in D and 'str' not in D
          and 'bbRef' not in D, 'analyse refs --write: the dispatcher', D)
    check(S == cpp('#pragma once\n\nstruct RS {\n    int &used;\n    int &call;\n    int &par;\n    int &unset;\n};\n'),
          'analyse refs --write: the struct', S)
    code, out = run('analyse', root, 'src/game/d.cpp', 'Run', 'RS')
    check(code == 0 and last(out).startswith('ANALYSE: 4 members of RS: 0 private, 4 kept'), 'analyse refs after --write', out)
    # a call in a loop that the block around it leaves; the struct ends up empty and goes with its parameter
    files = {'src/game/ps.h': PS_STRUCT, 'src/game/d.cpp': PS_DISPATCH, 'src/content/h.cpp': PS_HANDLERS}
    root = tree(files)
    code, out = run('analyse', root, 'src/game/d.cpp', 'Pick', 'PS', '--write')
    check(code == 0 and 'rule: a single-branch dispatcher' in out and last(out).endswith(
        '2 private, 0 kept (0 used by the dispatcher, 0 declared so that they cannot move, 0 maybe read before a handler writes '
        'them); written: src/content/h.cpp, src/game/d.cpp, src/game/ps.h; PS removed'), 'analyse refs --write: an empty struct', out)
    check(text(root, 'src/game/ps.h') == cpp('#pragma once\n\nstruct PDef {\n    std::function<int(Item &item, G &g)> pick;\n};\n'),
          'analyse: the empty struct and the parameter of the hook type', text(root, 'src/game/ps.h'))
    D = text(root, 'src/game/d.cpp')
    check(D == PS_DISPATCH.replace('\tbbRef<Ev> e;\n\tint z = 0;\n', '').replace('\t\t\tPS s{z, e};\n', '').replace('g(), s)', 'g())'),
          'analyse: the dispatcher without the scratch object', D)
    H = text(root, 'src/content/h.cpp')
    check(H == PS_HANDLERS.replace(', PS &s)', ')').replace('int &z = s.z;', 'int z = 0;').replace('bbRef<Ev> &e = s.e;', 'bbRef<Ev> e;'),
          'analyse: the handlers without the scratch parameter', H)
    # mode own: the struct ends up empty too
    root = tree({'src/game/os.h': OS_STRUCT, 'src/game/d.cpp': OS_DISPATCH, 'src/content/h.cpp': OS_HANDLERS})
    code, out = run('analyse', root, 'src/game/d.cpp', 'Load', 'OS', '--write')
    check(code == 0 and last(out).startswith('ANALYSE: 2 members of OS: 2 private, 0 kept') and last(out).endswith('; OS removed'),
          'analyse own --write: an empty struct', out)
    check(text(root, 'src/game/os.h') == cpp('#pragma once\n\nstruct ODef {\n    std::function<void(Ev &e, G &g)> load;\n};\n'),
          'analyse own: the empty struct and the parameter of the hook type', text(root, 'src/game/os.h'))
    check(text(root, 'src/game/d.cpp') == cpp('#include "os.h"\n\nvoid Load(Ev &e) {\n    int pvt = 0;\n    if (const ODef *d = find(e); '
                                              'd != nullptr) d->load(e, g());\n    done(pvt);\n}\n'), 'analyse own: the dispatcher',
          text(root, 'src/game/d.cpp'))
    check(text(root, 'src/content/h.cpp') == OS_HANDLERS.replace(', OS &s)', ')').replace('int &i = s.i;', 'int i = 0;').replace(
        'bbRef<Npc> &n = s.n;', 'bbRef<Npc> n;'), 'analyse own: the handlers', text(root, 'src/content/h.cpp'))
    # loop dispatchers: the loop rule decides (e: pickTwo writes it first; z: both read it)
    for name, old, new, why in (
            ('no break', '\t\t\tput(n, item);\n\t\t\tbreak;\n', '\t\t\tput(n, item);\n', 'stands in a loop that may run it again'),
            ('a continue', '\t\t\tPS s{z, e};\n', '\t\t\tPS s{z, e};\n\t\t\tif (skip(n)) continue;\n', 'stands in a loop that may run it again'),
            ('two loops', '\tfor (n = 0;', '\twhile (more())\n\tfor (n = 0;', 'stands in a loop that may run it again'),
            ('two calls', '\t\t\tput(n, item);\n', '\t\t\td2->pick(item, g(), s);\n\t\t\tput(n, item);\n', 'may both run'),
            ('a goto', '\t\t\tput(n, item);\n', '\t\t\tgoto out;\n\t\t\tput(n, item);\n\t\tout:\n\t\t\t;\n', 'it has a goto')):
        root = tree({'src/game/ps.h': PS_STRUCT, 'src/game/d.cpp': PS_DISPATCH.replace(old, new), 'src/content/h.cpp': PS_HANDLERS})
        code, out = run('analyse', root, 'src/game/d.cpp', 'Pick', 'PS')
        check(code == 0 and 'rule: a loop dispatcher (' in out and why in out and last(out).startswith(
            'ANALYSE: 2 members of PS: 1 private, 1 kept') and '  private  e: 1 handler writes it first (pickTwo)' in out,
            'analyse: %s makes a loop dispatcher' % name, out)
    # refusals write nothing
    for name, files, needle in (
            ('values and references', {'src/game/ps.h': PS_STRUCT.replace('int &z;', 'int z = 0;')}, 'one of the modes'),
            ('a list in another order', {'src/game/d.cpp': PS_DISPATCH.replace('PS s{z, e};', 'PS s{e, z};')}, 'is not the members of PS'),
            ('the struct used otherwise', {'src/content/h.cpp': 'struct PS;\n' + PS_HANDLERS}, 'stands there otherwise than as a parameter'),
            ('a comment in a declaration', {'src/game/d.cpp': PS_DISPATCH.replace('\tint z = 0;\n\tint n = 0;\n', '\tint n = 0, /* x */ z = 0;\n')},
             'a comment stands in the declaration of z')):
        files = dict({'src/game/ps.h': PS_STRUCT, 'src/game/d.cpp': PS_DISPATCH, 'src/content/h.cpp': PS_HANDLERS}, **files)
        root = tree(files)
        before = state(root)
        code, out = run('analyse', root, 'src/game/d.cpp', 'Pick', 'PS', '--write')
        check(code == 1 and last(out).startswith('EXTRACT: FAILED (refused') and needle in out, 'analyse refuses %s' % name, out)
        check(state(root) == before, 'analyse --write wrote something although it refused %s' % name, out)


def main():
    global TMP
    snap = sys.argv[1] if len(sys.argv) > 1 else None
    if snap and not os.path.isdir(os.path.join(snap, 'src', 'game')):
        print('no src/game in %s' % snap)
        return 2
    TMP = tempfile.mkdtemp(prefix='extract_test_')
    try:
        for t in (t_flat, t_flat_batches, t_flat_refs_and_crlf, t_elseif, t_elseif_in_loop, t_series, t_switch, t_mentions, t_refusals, t_tamper,
                  t_survey, t_round1, t_round2, t_round3, t_hardening1, t_hardening2, t_hardening3, t_hardening4, t_trials, t_analyse,
                  t_analyse_single):
            t()
            print('ok   %s' % t.__name__[2:])
        if snap:
            t_real(snap)
            print('ok   real files of %s' % snap)
        else:
            print('skip real files (no SNAPSHOT_ROOT given)')
    finally:
        shutil.rmtree(TMP, ignore_errors=True)
    print('%d checks' % COUNT['checks'])
    print('extract_test: PASS')
    return 0


if __name__ == '__main__':
    sys.exit(main())
