#!/usr/bin/env python3
"""lint.py - checks of the game sources that the compiler does not make.

Python 3.11, standard library only. It reads C++ with the tokenizer and chunker of refactor/tokdiff.py.

    python tools/lint.py                    run the checks
    python tools/lint.py --selftest         first make sure that the lint catches each kind of violation
    python tools/lint.py --format           run the format check too (it is off until M06)
    python tools/lint.py --globals          list what the globals check counts, as "file:line name", and stop
    python tools/lint.py --write-baseline   write tools/lint_baseline.txt from the sources as they are

The last output line is "lint: PASS" or "lint: FAIL (n problems)"; the exit code is 0 or 1.

CHECKS

globals   The number of mutable namespace-scope variables in src/ must not exceed the "globals" line of the
          baseline. Counted: every name that a variable definition declares outside functions and classes
          unless the object is const or constexpr, with or without inline or extern. A reference does not
          count: it holds no state, and what it names is counted where it is defined or lives in Game. So
          the legacy aliases of M14 ("inline T &OldName = gGame.sub.member;") are not counted. State belongs
          in Game (docs/ARCHITECTURE.md 6), so this number may only fall. Lower the baseline when it does.
          A prototype can count too: "bool endsWith(std::string_view, std::string_view);" reads like a variable
          with an initialiser in parentheses until a parameter has a name. "int f(bbRef<Rooms> r);" is known
          as a prototype only because src/ declares Rooms as a type and as nothing else, and tokdiff knows no
          type of src/ while a file of src/ includes one that is not a C++ source, or includes one inside a
          block. When the count is too high, the lint names the entries that may be prototypes. What stands
          in a file that is not a C++ source (an .inc) is not read and not counted.
rand      No statement in src/ with two or more Rand/Rnd calls, apart from those in the baseline. C++ does not
          fix the order in which the calls of one expression run, and the order of the random stream is part
          of the game (docs/CONVENTIONS.md 4.4 and 4.5). The lint does not try to prove that two calls are
          sequenced: it counts the calls per statement. Put each call into its own statement, in the order
          in which the original ran them.
          A statement here is what stands between ";", "{" and "}". The head of an if, for, while or switch
          is one of its own, and so is everything inside parentheses, a lambda body and a braced initialiser.
          Not seen: calls inside a macro body; a call inside a braced temporary (T{Rand(2)}) next to a call
          outside it or in another one; a call inside a lambda that has "-> T", mutable or noexcept before
          its body next to a call outside it.
          A baseline entry is the hash of the statement's tokens, so a statement can move or be reformatted.
          The baseline has no such entry today: the translator gave every call its own statement.
format    clang-format finds nothing to change in src/ and tests/game/. clang-format is looked for on PATH and
          then in the Visual Studio installation; if there is none, the check is skipped with a notice.
"""
import argparse
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
from collections import Counter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'refactor'))
import tokdiff  # noqa: E402

BASELINE = os.path.join(ROOT, 'tools', 'lint_baseline.txt')
FORMAT_CHECK = False                        # M06 switches it on, once src/game is formatted
RANDOM_CALLS = {'Rand', 'Rnd'}
_HEADS = {'if', 'for', 'while', 'switch'}
_BRACED_INIT = {'=', 'return'}              # a "{" after one of these opens a braced initialiser, not a block
_UNSURE = ' (a prototype?)'                 # behind a counted name: the chunker cannot tell what "T name(args);" is


def statements(tokens):
    """Splits the tokens of a chunk into statements (see the module docstring); yields lists of tokens."""
    out, stack = [], []                     # stack: the open brackets that hold a statement together
    for i, t in enumerate(tokens):
        x = t.text if t.kind == tokdiff.PUNCT else ''
        prev = tokens[i - 1].text if i else ''
        if x in ('(', '['):
            stack.append((x, prev))
        elif x in (')', ']') and stack:
            head = stack.pop()[1]
            if not stack and x == ')' and head in _HEADS:
                yield out + [t]
                out = []
                continue
        elif x == '{' and (stack or prev == ']' or prev in _BRACED_INIT
                           or prev == ')' and _lambda_head(tokens, i - 1)):
            stack.append((x, prev))                 # a lambda body or a braced initialiser, or inside one
        elif x == '}' and stack:
            stack.pop()
        elif x in (';', '{', '}') and not stack:
            yield out
            out = []
            continue
        out.append(t)
    yield out


def _lambda_head(tokens, close):
    """True if the ")" at index close ends the parameter list of a lambda: its "(" follows a "]"."""
    depth = 0
    for j in range(close, 0, -1):
        depth += (tokens[j].text == ')') - (tokens[j].text == '(')
        if depth == 0:
            return tokens[j - 1].text == ']'
    return False


def _label_end(stmt):
    """How many leading tokens of a statement are labels and else/do: they are not part of what it does."""
    i = 0
    while i < len(stmt):
        if stmt[i].text in ('else', 'do'):
            i += 1
        elif stmt[i].text in ('case', 'default') and any(t.text == ':' for t in stmt[i:]):
            i = next(j for j in range(i, len(stmt)) if stmt[j].text == ':') + 1
        else:
            break
    return i


def random_statements(tokens):
    """(line, text) of every statement among the tokens that has two or more Rand/Rnd calls."""
    for stmt in statements(tokens):
        stmt = stmt[_label_end(stmt):]
        calls = sum(t.kind == tokdiff.IDENT and t.text in RANDOM_CALLS and n.text == '('
                    for t, n in zip(stmt, stmt[1:]))
        if calls >= 2:
            yield stmt[0].line, ' '.join(t.text for t in stmt)


def _const(c):
    """True if the object that a variable chunk defines is const or constexpr. tokdiff's flag also asks for
    internal linkage, so "inline constexpr int k = 1;" does not have it: ask again without inline and extern."""
    if c.const:
        return True
    bare = [t for t in c.tokens if t.text not in ('inline', 'extern')]
    return len(bare) < len(c.tokens) and tokdiff.chunk(bare, c.file)[0].const


def _reference(c, name):
    """True if a variable chunk declares the name as a reference: the name stands directly behind "&" or "&&",
    before any initialiser. Template arguments are not looked at: the "&g" of "std::function<void(Game &g)> g;"
    is a parameter of the type. In doubt the answer is no, and the name counts."""
    toks, i = c.tokens, 1
    try:
        while i < len(toks) and toks[i].text not in ('=', '{'):
            if toks[i].text == '<':
                i = tokdiff._angle_close(toks, i, len(toks))
            elif toks[i].kind == tokdiff.IDENT and toks[i].text == name:
                return toks[i - 1].text in ('&', '&&')
            i += 1
    except tokdiff.ChunkError:                      # a "<" that is not closed: not a template bracket
        pass
    return False


class Scan:
    """What the checks need to know about the src/ of a repository: globals (the mutable namespace-scope
    variables as "file:line name", with a note behind those that may be prototypes), rand ({hash: [(file,
    line, text), ...]} of the statements with two or more Rand/Rnd calls) and problems (what the tokenizer or
    the chunker could not read)."""

    def __init__(self, root):
        files = tokdiff.load(os.path.join(root, 'src'))
        self.problems = ['src/%s:%d: %s' % issue for src in files.values() for issue in src.issues]
        rep = tokdiff.Report()
        tree = tokdiff.Tree(rep, files, 'src')      # with the types of the whole tree, "T name(args);" is decided
        if rep.diffs:
            self.problems.append('%d chunks that tokdiff cannot classify (listed above)' % rep.diffs)
        self.globals, self.rand = [], {}
        for c, _ in tokdiff._flat(tree.chunks):
            # A "declaration" that is still one may be a variable with an initialiser in parentheses: it counts.
            if c.kind in ('variable', 'declaration') and 'concept' not in c.head and not _const(c):
                self.globals += ['src/%s:%d %s%s' % (c.file, c.line, name, _UNSURE * (c.kind == 'declaration'))
                                 for name in c.names if not _reference(c, name)]
            if c.inner:                             # a conditional block: its branches follow as chunks
                continue
            for line, text in random_statements(c.tokens):
                key = hashlib.sha1(text.encode('latin-1')).hexdigest()[:16]
                self.rand.setdefault(key, []).append(('src/' + c.file, line, text))


def read_baseline(path):
    """(the allowed number of globals, Counter {hash: allowed occurrences}) from a baseline file."""
    count, allowed = 0, Counter()
    with open(path, encoding='latin-1') as f:
        for line in f:
            word = line.split(None, 3)
            if word[:1] == ['globals']:
                count = int(word[1])
            elif word[:1] == ['rand']:
                allowed[word[1]] += int(word[2])
    return count, allowed


def write_baseline(path, scan):
    lines = ['# What tools/lint.py tolerates because it was there before the lint. Entries may only go away.',
             '# Written by "python tools/lint.py --write-baseline": review the diff before committing it.',
             '',
             '# The number of mutable namespace-scope variables in src/.',
             'globals %d' % len(scan.globals),
             '',
             '# Statements with two or more Rand/Rnd calls: hash of the tokens, occurrences, the statement.']
    lines += sorted('rand %s %d %s' % (key, len(hits), hits[0][2]) for key, hits in scan.rand.items())
    with open(path, 'w', encoding='latin-1', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')


def check(scan, count, allowed):
    """The problems of a scan against a baseline, as a list of lines."""
    out = list(scan.problems)
    if len(scan.globals) > count:
        out.append('globals: %d mutable namespace-scope variables in src/, the baseline allows %d. Put new state '
                   'into Game (docs/ARCHITECTURE.md 6), not into a global. "lint.py --globals" lists what is counted.'
                   % (len(scan.globals), count))
        unsure = [g for g in scan.globals if g.endswith(_UNSURE)]
        if unsure:                                  # still one problem, of several lines
            out[-1] += '\n    '.join(['\n  These may be prototypes. The lint knows one when a parameter has a name '
                                      '(its docstring says more):'] + unsure)
    for key, hits in sorted(scan.rand.items(), key=lambda item: item[1][0]):
        if len(hits) > allowed[key]:
            out += ['rand: %s:%d: a statement with two or more Rand/Rnd calls that is not in the baseline%s '
                    '(docs/CONVENTIONS.md 4.4): %s' % (file, line, ' as often' * (allowed[key] > 0), text)
                    for file, line, text in hits]
    return out


def find_clang_format():
    """The path of clang-format: from PATH, else from the Visual Studio installation (as tools/vcenv.cmd finds it)."""
    exe = shutil.which('clang-format')
    vswhere = os.path.join(os.environ.get('ProgramFiles(x86)', ''), 'Microsoft Visual Studio', 'Installer',
                           'vswhere.exe')
    if not exe and os.path.isfile(vswhere):
        found = subprocess.run([vswhere, '-latest', '-products', '*', '-property', 'installationPath'],
                               capture_output=True, text=True).stdout.strip()
        exe = os.path.join(found, 'VC', 'Tools', 'Llvm', 'x64', 'bin', 'clang-format.exe')
    return exe if exe and os.path.isfile(exe) else None


def format_problems(exe, root, dirs):
    """One line per file under root/dirs that clang-format would change. It takes the .clang-format above each file."""
    files = sorted(os.path.relpath(os.path.join(d, name), root).replace(os.sep, '/')
                   for top in dirs for d, _, names in os.walk(os.path.join(root, top))
                   for name in names if os.path.splitext(name)[1].lower() in tokdiff.SOURCE_EXT)
    if not files:
        return []
    run = subprocess.run([exe, '--dry-run', '--Werror'] + files, cwd=root, capture_output=True, text=True)
    first = {}                              # file -> its first complaint, "file:line:col: error: ..."
    for line in run.stderr.splitlines():
        if ': error: ' in line:
            first.setdefault(line.split(':')[0], line)
    if run.returncode and not first:
        return ['format: clang-format failed: ' + run.stderr.strip()]
    return ['format: %s (run clang-format -i on the file)' % line for line in first.values()]


def selftest():
    """Plants one violation of each kind in a temporary copy of src/ and makes sure that exactly those are
    reported. Raises AssertionError otherwise."""
    def write(path, text):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, 'w', newline='\n') as f:
            f.write(text)

    with tempfile.TemporaryDirectory(prefix='lint_selftest_') as tmp:
        shutil.copytree(os.path.join(ROOT, 'src'), os.path.join(tmp, 'src'))
        clean = Scan(tmp)
        count, allowed = len(clean.globals), Counter({key: len(hits) for key, hits in clean.rand.items()})
        assert check(clean, count, allowed) == clean.problems, 'a tree fails against its own baseline'
        write(os.path.join(tmp, 'src', 'lint_selftest.cpp'),        # lines 1 and 4 are fine, 2 and 5 are violations
              'constexpr int lintSelftestConstant = 1;\n'
              'int lintSelftestGlobal = 0;\n'
              'void lintSelftest() {\n'
              '\tif (Rand(2) == 1) lintSelftestGlobal = Rand(3);\n'
              '\tlintSelftestGlobal = Rand(4) + Rand(5);\n'
              '}\n')
        found = check(Scan(tmp), count, allowed)[len(clean.problems):]
        assert len(found) == 2, found
        assert found[0].startswith('globals: %d mutable' % (count + 1)) and '\n' not in found[0], found[0]
        assert found[1].startswith('rand: src/lint_selftest.cpp:5: '), found[1]

        # What counts as a mutable global: (a declaration, the number of names it adds to the count).
        decl = os.path.join(tmp, 'decl')
        cases = (('int a = 0, *b, c[3];', 3),
                 ('inline const char *a = "";', 1),         # the pointer can change
                 ('constexpr int a = 1;', 0),
                 ('static const float a = 1.0f;', 0),
                 ('inline constexpr int a = 1;', 0),
                 ('inline const std::string a = "x";', 0),
                 ('extern const int a = 1;', 0),
                 ('extern int a;', 0),
                 ('inline float &a = gGame.clock.fpsFactor;', 0),
                 ('const Foo &a = b;', 0),
                 ('Foo &&a = make();', 0),
                 ('std::function<void(Game &a)> a;', 1),    # this "&a" is a parameter of the type
                 ('std::map<int, void (*)(Foo &a)> a;', 1),
                 ('std::function<void(Game &a)> &a = b;', 0),
                 ('int a = b & c, c = 0;', 2),              # this "&" is in an initialiser
                 ('template <class T> concept a = requires(T t) { t.key; };', 0),
                 ('bool a(std::string_view text, std::string_view end);', 0),
                 ('bool a(std::string_view, std::string_view);', 1))    # it may be a variable: check() names it
        for text, want in cases:
            write(os.path.join(decl, 'src', 'a.h'), text + '\n')
            assert len(Scan(decl).globals) == want, text
        found = check(Scan(decl), 0, Counter())
        assert len(found) == 1 and found[0].endswith('\n    src/a.h:1 a' + _UNSURE), found

        # What counts as one statement: (code, the number of statements with two or more calls).
        cases = (('x = Rand(1) + Rnd(2.0f);', 1),
                 ('x = c ? Rand(1) : Rand(2);', 1),         # sequenced, but the lint does not try to prove it
                 ('int a[2] = { Rand(1), Rand(2) };', 1),
                 ('x = Rand(2) + [&](int a) { return Rand(3) + a; }(1);', 1),
                 ('for (i = Rand(1); i < Rand(5); i++) {}', 1),
                 ('for (int i = 0; i < Rand(3); i++) y = Rand(2);', 0),
                 ('if (Rand(2) == 1) x = Rand(3); else y = Rand(4);', 0),
                 ('do x = Rand(1); while (Rand(2));', 0),
                 ('switch (Rand(3)) { case 1: x = Rand(2); break; default: y = Rand(1); }', 0),
                 ('struct S { int f() { return Rand(1); } int g() { return Rand(2); } };', 0),
                 ('int tmp = Rand(3); float tmp2 = Rnd(1.0f); f(tmp, tmp2, "Rand(1)"); // Rand(2), Rand(3)', 0))
        for text, want in cases:
            tokens = tokdiff.code(tokdiff.lex(('void f() { %s\n}' % text).encode(), 'case')[0])
            assert len(list(random_statements(tokens))) == want, text

        # A baseline entry is the hash of a statement's tokens: the statement may move to another file and be
        # reformatted, but a second copy of it is new.
        tiny = os.path.join(tmp, 'tiny')
        once = 'void a() {\n\tx = Rand(1) + Rand(2);\n}\n'
        moved = 'void b() {\n\tswitch (y) {\n\t\tcase 1: x = Rand( 1 )\n\t\t\t+ Rand( 2 );\n\t}\n}\n'
        write(os.path.join(tiny, 'src', 'a.cpp'), once)
        allowed = Counter({key: len(hits) for key, hits in Scan(tiny).rand.items()})
        assert sum(allowed.values()) == 1, allowed
        os.remove(os.path.join(tiny, 'src', 'a.cpp'))
        write(os.path.join(tiny, 'src', 'b.cpp'), moved)
        assert check(Scan(tiny), 0, allowed) == []
        write(os.path.join(tiny, 'src', 'a.cpp'), once)
        assert len(check(Scan(tiny), 0, allowed)) == 2

        exe = find_clang_format()
        if not exe:
            print('lint: selftest: clang-format not found, the format check is not tested')
        else:
            shutil.copy(os.path.join(ROOT, '.clang-format'), tmp)
            good = 'int lintSelftest(int a) {\n\tif (a > 0) return 1;\n\treturn 0;\n}\n'
            for text, problems in ((good, 0), (good.replace('\tif (a', '    if( a'), 1)):
                write(os.path.join(tmp, 'formatted', 'a.cpp'), text)
                found = format_problems(exe, tmp, ['formatted'])
                assert len(found) == problems, found
    print('lint: selftest passed')


def main():
    ap = argparse.ArgumentParser(description='Checks of the game sources that the compiler does not make.')
    ap.add_argument('--selftest', action='store_true', help='first make sure that each kind of violation is caught')
    ap.add_argument('--format', action='store_true', help='run the format check too (off until M06)')
    ap.add_argument('--globals', action='store_true', help='list what the globals check counts, and stop')
    ap.add_argument('--write-baseline', action='store_true', help='write tools/lint_baseline.txt from the sources')
    a = ap.parse_args()
    sys.stdout.reconfigure(errors='backslashreplace')       # a statement may hold bytes the console cannot show
    if a.selftest:
        selftest()
    scan = Scan(ROOT)
    if a.globals:
        print('\n'.join(scan.globals))
        return 0
    if a.write_baseline:
        write_baseline(BASELINE, scan)
        print('lint: wrote %s' % os.path.relpath(BASELINE, ROOT))
    count, allowed = read_baseline(BASELINE)
    problems = check(scan, count, allowed)
    print('lint: globals: %d mutable namespace-scope variables in src/ (baseline %d)%s' % (
        len(scan.globals), count, ': lower the baseline' * (len(scan.globals) < count)))
    print('lint: rand: %d statements with two or more Rand/Rnd calls (baseline %d)' % (
        sum(len(hits) for hits in scan.rand.values()), sum(allowed.values())))
    if not (FORMAT_CHECK or a.format):
        print('lint: format: off until M06')
    else:
        exe = find_clang_format()
        if exe:
            problems += format_problems(exe, ROOT, ['src', 'tests/game'])
        else:
            print('lint: format: clang-format not found, check skipped')
    for line in problems:
        print(line)
    print('lint: FAIL (%d problems)' % len(problems) if problems else 'lint: PASS')
    return 1 if problems else 0


if __name__ == '__main__':
    sys.exit(main())
