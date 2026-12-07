#!/usr/bin/env python3
"""hunk_check.py - M41: proves that a diff of src/ changes nothing but list-loop heads and loop-variable declarations.

Python 3.11, standard library only.

    python tools/refactor/jobs/M41/hunk_check.py BASE [--root ROOT]

Reads "git diff -U0 BASE -- src" in ROOT (default: the working tree this file is in; the working tree is
compared, so run it before or after committing) and accepts exactly these changes, line by line:
  - "for (x = bbFirst<T>(); x != nullptr; x = bbAfter(x))REST" (also with "bbRef<T> x = bbFirst<T>()" in the
    head) that became "for (core::Ref<T> x : core::each<T>())REST", with the same indentation and REST;
  - a removed line "bbRef<T> a, b;" (or core::Ref<T>; each declarator "name" or "name = nullptr") whose names
    are all variables of converted loops of the same file;
  - such a line that lost some of its declarators, the others kept in order and spelling, the lost ones being
    variables of converted loops of the same file.
Anything else is a problem. The last line is "HUNKS: PASS ..." (exit 0) or "HUNKS: FAIL n problems" (exit 1).
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))
OLD_HEAD = re.compile(r'^(\s*)for \((?:(?:bbRef|core::Ref|Ref)<(\w+)> )?(\w+) = bbFirst<(\w+)>\(\); \3 != nullptr; '
                      r'\3 = bbAfter\(\3\)\)(.*)$')
DECL = re.compile(r'^(\s*)((?:bbRef|core::Ref)<\w+>) (\w+(?: = nullptr)?(?:, \w+(?: = nullptr)?)*);$')


def new_head(m):
    ind, typ0, x, typ, rest = m.groups()
    if typ0 is not None and typ0 != typ:
        return None
    return '%sfor (core::Ref<%s> %s : core::each<%s>())%s' % (ind, typ, x, typ, rest)


def hunks(text):
    """[(file, line in the old file, [removed lines], [added lines])]."""
    out, f = [], None
    for ln in text.split('\n'):
        ln = ln.rstrip('\r')
        if ln.startswith('diff --git'):
            f = None
        elif ln.startswith('+++ '):
            f = ln[6:] if ln.startswith('+++ b/') else ln[4:]
        elif ln.startswith('@@'):
            out.append((f, int(ln.split()[1][1:].split(',')[0]), [], []))
        elif out and ln.startswith('-') and not ln.startswith('---'):
            out[-1][2].append(ln[1:].rstrip('\r'))
        elif out and ln.startswith('+') and not ln.startswith('+++'):
            out[-1][3].append(ln[1:].rstrip('\r'))
    return out


def check(text):
    problems, heads, removed, shortened = [], 0, 0, 0
    converted, gone = {}, []                            # file -> loop variables; (file, line, names) deleted
    for f, line, rem, add in hunks(text):
        j = 0
        for k, r in enumerate(rem):
            where = '%s:%d' % (f, line + k)
            m = OLD_HEAD.match(r)
            if m:
                want = new_head(m)
                if want is None or j >= len(add) or add[j] != want:
                    problems.append('%s: the head is not converted as expected: %r -> %r'
                                    % (where, r, add[j] if j < len(add) else None))
                else:
                    heads += 1
                    converted.setdefault(f, set()).add(m.group(3))
                j += 1
                continue
            d = DECL.match(r)
            if d:
                decls = d.group(3).split(', ')
                a = DECL.match(add[j]) if j < len(add) else None
                kept = a.group(3).split(', ') if a and a.group(1) == d.group(1) and a.group(2) == d.group(2) else None
                it = iter(decls)
                if kept and len(kept) < len(decls) and all(x in it for x in kept):    # a proper subsequence
                    lost = [x for x in decls if x not in kept]
                    shortened += 1
                    j += 1
                else:                                   # gone; an added line meant as its rest is left over
                    lost = decls
                    removed += 1
                gone.append((f, line + k, [x.split(' = ')[0] for x in lost]))
                continue
            problems.append('%s: a removed line that is neither a loop head nor a declaration: %r' % (where, r))
        for extra in add[j:]:
            problems.append('%s:%d: an added line that replaces nothing: %r' % (f, line, extra))
    for f, line, names in gone:
        for x in names:
            if x not in converted.get(f, ()):
                problems.append('%s:%d: the declaration of %s went, but no loop over %s was converted in the file'
                                % (f, line, x, x))
    return problems, heads, removed, shortened, sum(len(n) for _, _, n in gone)


SELFTEST = '''diff --git a/src/a.cpp b/src/a.cpp
+++ b/src/a.cpp
@@ -3,2 +3,1 @@ void f() {
-	bbRef<Npc> n;
-	bbRef<Room> r = nullptr, keep;
+	bbRef<Room> keep;
@@ -5 +4 @@ void f() {
-	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) {
+	for (core::Ref<Npc> n : core::each<Npc>()) {
@@ -9 +8 @@ void f() {
-	for (r = bbFirst<Room>(); r != nullptr; r = bbAfter(r)) keep = r;
+	for (core::Ref<Room> r : core::each<Room>()) keep = r;
@@ -12 +11 @@ void f() {
-	for (bbRef<Room> r2 = bbFirst<Room>(); r2 != nullptr; r2 = bbAfter(r2)) x(r2);
+	for (core::Ref<Room> r2 : core::each<Room>()) x(r2);
'''


def selftest():
    assert check(SELFTEST) == ([], 3, 1, 1, 2), check(SELFTEST)
    for old, bad, why in (
            ('keep = r;\n', 'keep = r;\n@@ -20,0 +19 @@\n+\tkeep = nullptr;\n', 'replaces nothing'),
            ('core::Ref<Npc> n :', 'core::Ref<Item> n :', 'not converted as expected'),
            ('x(r2);\n+', 'x(r2);\n+ ', 'not converted as expected'),
            ('-\tbbRef<Npc> n;', '-\tbbRef<Npc> n;\n-\tint z = 0;', 'neither'),
            ('-\tbbRef<Npc> n;', '-\tbbRef<Npc> n;\n-\tbbRef<Door> d;', 'no loop over d'),
            ('+\tbbRef<Room> keep;', '+\tbbRef<Room> kept;', 'replaces nothing')):
        probs = check(SELFTEST.replace(old, bad))[0]
        assert any(why in x for x in probs), (bad, probs)
    print('hunk_check_test: PASS')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('base', nargs='?')
    ap.add_argument('--root', default=ROOT)
    ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()
    if a.selftest or not a.base:
        selftest()
        return 0
    text = subprocess.run(['git', '-C', a.root, 'diff', '-U0', '--no-color', '--no-ext-diff', a.base, '--', 'src'],
                          check=True, capture_output=True).stdout.decode('utf-8', 'replace')
    problems, heads, removed, shortened, names = check(text)
    for p in problems:
        print(p)
    if problems:
        print('HUNKS: FAIL %d problems' % len(problems))
        return 1
    print('HUNKS: PASS %d loop heads converted, %d declaration lines removed, %d shortened (%d variables)'
          % (heads, removed, shortened, names))
    return 0


if __name__ == '__main__':
    sys.exit(main())
