#!/usr/bin/env python3
"""handle_fix.py - M42: the mechanical part of giving engine handles their types (docs/ARCHITECTURE.md 8).

Python 3.11, standard library only.

    handle_fix.py [--root ROOT] [--apply] BUILDLOG
    handle_fix.py --selftest

BUILDLOG is the output of a build with cl after a handle field or a function result got a type of eng/handles.h
or audio::SoundId (cmake --build build -- -k 0, so that every translation unit reports). The tool reads its
errors and rewrites the lines they name, without --apply only showing what it would do. One line per error,
"file:line FIX what" or "file:line LEFT code: message"; the last line is "HANDLE_FIX: n fixed, k left". A LEFT
error is handled by hand. Repeat build and tool until the build is clean: a fix can uncover the next error
(an eng:: call with an int argument). --selftest checks the rewrites on examples and prints
"handle_fix_test: PASS" (the ctest handle_fix_test).

THE FIXES. A handle type is constructed from an int only explicitly, so the compiler names every place where an
int is stored into a typed handle. Each fix passes the same int as before:
  C2679/C2440 at "x = 0;"           x = {};          a handle that holds 0, as before
  C2679/C2440 at "x = Cmd(...);"    x = eng::Cmd(...);  where eng/api.h gives Cmd a typed result: the wrapper
                                    calls ::Cmd with the same arguments and wraps its int
  C2440 'return' at "return 0;"     return {};
  C2440 'return' at "return x;"     return K(x);     in a function whose result got the type K: the same int
  C2664 'eng::...': cannot convert argument N from 'int' to 'K', at a line with one call eng::Cmd(...):
                                    argument N becomes eng::K(argument), the int it was (K as eng/handles.h
                                    spells it: eng::Handle<eng::TextureTag> is eng::Texture)
The line must hold exactly one statement with one plain "=" outside brackets (or one return, or one eng::Cmd
call), and the right side must be exactly the 0 or the call; anything else is LEFT. Nothing else is changed.
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FACADE = os.path.join('src', 'game', 'eng', 'api.h')
ERROR = re.compile(r'^(?P<file>[A-Za-z]:[^()]+|[^()\s][^()]*)\((?P<line>\d+)(?:,(?P<col>\d+))?\): error (?P<code>C\d+): (?P<msg>.*)$')
ARG = re.compile(r"^'(?P<sig>[^']*)': cannot convert argument (?P<n>\d+) from 'int' to '(?P<to>[^']+)'")
TO = re.compile(r"cannot convert from '(?:int|T)' to '(?P<to>[^']+)'")    # T: the int element of a bbVec
TAG = re.compile(r'^eng::Handle<(\w+)::(\w+)Tag>$')


def typed_results(root):
    """The commands to which eng/api.h gives a handle result."""
    with open(os.path.join(root, FACADE), encoding='utf-8') as f:
        return set(re.findall(r'^inline (?:Entity|Camera|Light|Texture|Brush|Surface|Image|Font|Sound|Channel|Bank|File) '
                              r'(\w+)\(', f.read(), re.M))


def kind(to):
    """The spelling of a handle type in code, from the compiler's: eng::Handle<eng::TextureTag> is eng::Texture,
    eng::Handle<audio::SoundIdTag> is audio::SoundId."""
    m = TAG.match(to)
    return m.group(1) + '::' + m.group(2) if m else to


def close(s, i):
    """The index of the bracket that closes the one at s[i], or -1; quotes are skipped."""
    depth, q = 0, None
    for k in range(i, len(s)):
        c = s[k]
        if q:
            if c == '\\':
                continue
            if c == q and s[k - 1] != '\\':
                q = None
        elif c in '"\'':
            q = c
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if depth == 0:
                return k
    return -1


def top(s):
    """The positions of characters of s that stand outside brackets and quotes."""
    out, depth, q = [], 0, None
    for k, c in enumerate(s):
        if q:
            if c == q and s[k - 1] != '\\':
                q = None
            continue
        if c in '"\'':
            q = c
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif depth == 0:
            out.append(k)
    return out


def split_statement(line):
    """(head, statement, tail) for a line that holds one statement ending in ";" outside brackets, the head being
    an "if (...) " or the indentation; or None."""
    code = line.split('//')[0] if '"' not in line else line
    start = len(code) - len(code.lstrip())
    m = re.match(r'(?:\}\s*)?(?:else\s+)?(?:(?:if|while)\s*\()?', code[start:])
    start += m.end()
    if code[start - 1:start] == '(':
        k = close(code, start - 1)
        if k < 0:
            return None
        start = k + 1
        while code[start:start + 1] == ' ':
            start += 1
    semis = [start + k for k in top(code[start:]) if code[start + k] == ';']
    if len(semis) != 1:
        return None
    end = semis[0]
    return line[:start], line[start:end], line[end:]


def whole_call(rhs, names):
    """(name, rest) if rhs is exactly one call Name(...) of a name in names."""
    m = re.match(r'(\w+)\(', rhs)
    if not m or m.group(1) not in names or close(rhs, m.end() - 1) != len(rhs) - 1:
        return None
    return m.group(1)


def fix_assign(line, results):
    """The line with "x = 0;" or "x = Cmd(...);" rewritten, or None."""
    parts = split_statement(line)
    if not parts:
        return None
    head, st, tail = parts
    eqs = [k for k in top(st) if st[k] == '=' and st[k - 1] not in '=!<>+-*/%&|^' and st[k + 1:k + 2] != '=']
    if len(eqs) != 1:
        return None
    k = eqs[0]
    lhs, rhs = st[:k + 1], st[k + 1:].strip()
    if rhs == '0':
        return head + lhs + ' {}' + tail
    if whole_call(rhs, results):
        return head + lhs + ' eng::' + rhs + tail
    return None


def fix_return(line, to):
    """The line with "return 0;" or "return x;" rewritten for a function that returns the type to, or None."""
    parts = split_statement(line)
    if not parts:
        return None
    head, st, tail = parts
    m = re.fullmatch(r'return\s+(.+)', st)
    if not m:
        return None
    if m.group(1) == '0':
        return head + 'return {}' + tail
    return head + 'return %s(%s)' % (kind(to), m.group(1)) + tail


def fix_arg(line, n, to):
    """The line with argument n (1-based) of its one eng:: call wrapped in the type to, or None."""
    calls = [m for m in re.finditer(r'\beng::(\w+)\(', line)]
    if len(calls) != 1:
        return None
    o = calls[0].end() - 1
    c = close(line, o)
    if c < 0:
        return None
    inner = line[o + 1:c]
    commas = [k for k in top(inner) if inner[k] == ',']
    bounds = [-1] + commas + [len(inner)]
    if n > len(bounds) - 1:
        return None
    a, b = bounds[n - 1] + 1, bounds[n]
    arg = inner[a:b]
    lead = len(arg) - len(arg.lstrip())
    arg = arg.strip()
    if not arg:
        return None
    inner = inner[:a] + inner[a:a + lead] + '%s(%s)' % (kind(to), arg) + inner[b:]
    return line[:o + 1] + inner + line[c:]


def errors(log):
    out, seen = [], set()
    for raw in log.splitlines():
        m = ERROR.match(raw.strip())
        if not m:
            continue
        key = (os.path.normcase(os.path.normpath(m.group('file'))), int(m.group('line')), m.group('code'), m.group('msg'))
        if key not in seen:                         # a header reports once per translation unit
            seen.add(key)
            out.append(key)
    return out


def plan(root, log):
    """[(path, line number, new text or None, report line)] in log order, one per distinct error."""
    results = typed_results(root)
    lines, out = {}, []
    for path, ln, code, msg in errors(log):
        if not os.path.isabs(path):
            path = os.path.join(root, path)
        if path not in lines:
            with open(path, encoding='utf-8') as f:
                lines[path] = f.read().split('\n')
        text = lines[path][ln - 1]
        new = None
        ma = ARG.match(msg)
        if code == 'C2664' and ma and ma.group('sig').split('(')[0].split()[-1].startswith('eng::'):
            new = fix_arg(text, int(ma.group('n')), ma.group('to'))
        elif code == 'C2440' and msg.startswith("'return'") and TO.search(msg):
            new = fix_return(text, TO.search(msg).group('to'))
        elif code == 'C2679' and "right-hand operand of type 'int'" in msg or (
                code == 'C2440' and msg.startswith("'='") and TO.search(msg)):
            new = fix_assign(text, results)
        rel = os.path.relpath(path, root).replace(os.sep, '/')
        out.append((path, ln, new, '%s:%d %s' % (rel, ln, 'FIX ' + new.strip() if new else 'LEFT %s: %s' % (code, msg))))
    return out


def main():
    ap = argparse.ArgumentParser(description='Fix the int-to-handle errors of a build log.')
    ap.add_argument('log', nargs='?')
    ap.add_argument('--root', default=ROOT)
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()
    if a.selftest:
        selftest()
        print('handle_fix_test: PASS')
        return 0
    if not a.log:
        ap.error('BUILDLOG is required')
    with open(a.log, encoding='utf-8-sig', errors='replace') as f:
        steps = plan(a.root, f.read())
    edits = {}
    fixed = left = 0
    for path, ln, new, report in steps:
        print(report)
        if new is None:
            left += 1
            continue
        if edits.setdefault(path, {}).get(ln, new) != new:
            sys.exit('handle_fix: two different fixes for %s:%d' % (path, ln))
        edits[path][ln] = new
        fixed += 1
    if a.apply:
        for path, rows in edits.items():
            with open(path, encoding='utf-8', newline='') as f:
                text = f.read()
            nl = '\r\n' if '\r\n' in text else '\n'
            ls = text.split(nl)
            for ln, new in rows.items():
                ls[ln - 1] = new
            with open(path, 'w', encoding='utf-8', newline='') as f:
                f.write(nl.join(ls))
    print('HANDLE_FIX: %d fixed, %d left' % (fixed, left))
    return 0


def selftest():
    res = {'CreatePivot', 'CopyEntity', 'LoadTexture'}
    t = fix_assign
    assert t('\tr->Objects[0] = CreatePivot();', res) == '\tr->Objects[0] = eng::CreatePivot();'
    assert t('\tn->Sound = 0;', res) == '\tn->Sound = {};'
    assert t('\tif (x == 0) n->obj = CopyEntity(Monitor, r->obj); // c', res) == \
        '\tif (x == 0) n->obj = eng::CopyEntity(Monitor, r->obj); // c'
    assert t('\t} else n->obj = CopyEntity(Monitor);', res) == '\t} else n->obj = eng::CopyEntity(Monitor);'
    assert t('\tif (f(a)) { n->obj = 0; }', res) is None                 # two statements' worth of brackets
    assert t('\tn->obj = CopyEntity(a) + 1;', res) is None               # not the whole right side
    assert t('\tn->obj = ResizeImage2(a, 1, 2);', res) is None           # not a command with a typed result
    assert t('\ta = b = 0;', res) is None
    assert t('\ta = 0; b = 0;', res) is None
    assert t('\tif (a <= 0) b = 0;', res) == '\tif (a <= 0) b = {};'
    assert t('\tx[i == 1] = 0;', res) == '\tx[i == 1] = {};'
    assert fix_return('\treturn 0;', 'eng::Channel') == '\treturn {};'
    assert fix_return('\treturn snd->channels[i];', 'eng::Channel') == '\treturn eng::Channel(snd->channels[i]);'
    assert fix_return('\tif (a) return tmp;', 'eng::Handle<eng::ImageTag>') == '\tif (a) return eng::Image(tmp);'
    assert fix_return('\treturn;', 'eng::Channel') is None
    assert fix_arg('\tr->Objects[1] = eng::CopyEntity(tmp, r->obj);', 1, 'eng::Entity') == \
        '\tr->Objects[1] = eng::CopyEntity(eng::Entity(tmp), r->obj);'
    assert fix_arg('\tx = eng::CopyEntity(a, f(b, c));', 2, 'eng::Entity') == '\tx = eng::CopyEntity(a, eng::Entity(f(b, c)));'
    assert fix_arg('\tEntityTexture(eng::CreatePivot(p), t);', 1, 'eng::Handle<eng::TextureTag>') == \
        '\tEntityTexture(eng::CreatePivot(eng::Texture(p)), t);'
    assert fix_arg('\tx = eng::CopyEntity(eng::CopyEntity(a));', 1, 'eng::Entity') is None
    assert kind('eng::Camera') == 'eng::Camera'
    assert kind('eng::Handle<audio::SoundIdTag>') == 'audio::SoundId'
    log = ('C:\\w\\src\\a.cpp(3,9): error C2679: binary \'=\': no operator found which takes a right-hand operand of '
           "type 'int' (or there is no acceptable conversion)\n"
           'C:\\w\\src\\a.cpp(3,9): error C2679: binary \'=\': no operator found which takes a right-hand operand of '
           "type 'int' (or there is no acceptable conversion)\n"
           "src\\b.h(4): error C2440: 'return': cannot convert from 'int' to 'eng::Channel'\n"
           "  C:\\w\\src\\a.cpp(5,1): note: see something\n")
    assert [(e[1], e[2]) for e in errors(log)] == [(3, 'C2679'), (4, 'C2440')]


if __name__ == '__main__':
    sys.exit(main())
