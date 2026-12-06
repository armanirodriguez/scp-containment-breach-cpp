#!/usr/bin/env python3
"""Tests of tokdiff.py: plain asserts, no framework. Prints "tokdiff_test: PASS" as its last line or raises."""
import contextlib
import io
import os
import random
import shutil
import stat
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tokdiff  # noqa: E402
from tokdiff import (CHAR, COMMENT, DIRECTIVE, HEADER, IDENT, NUMBER, OTHER, PUNCT, STRING, chunk, lex)  # noqa: E402

TMP = tempfile.mkdtemp(prefix='tokdiff_test_', dir=HERE)
_count = [0]


def lx(src):
    return lex(src if isinstance(src, bytes) else src.encode('utf-8'), 't.cpp')


def texts(src):
    toks, issues = lx(src)
    assert not issues, issues
    return [t.text for t in toks]


def kinds(src):
    return [t.kind for t in lx(src)[0]]


def issues(src):
    return [msg for _, _, msg in lx(src)[1]]


def chunks(src):
    toks, iss = lx(src)
    assert not iss, iss
    return chunk(toks, 't.cpp')


def shape(src):
    return [(c.kind, c.name) for c in chunks(src)]


def tree(files):
    """A new directory with the given files ({relative path: text or bytes}); returns its path."""
    _count[0] += 1
    root = os.path.join(TMP, 't%03d' % _count[0])
    for rel, text in files.items():
        p = os.path.join(root, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(text if isinstance(text, bytes) else text.encode('utf-8'))
    os.makedirs(root, exist_ok=True)
    return root


def run(*argv):
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
        try:
            code = tokdiff.main(list(argv))
        except SystemExit as e:             # argparse
            code = e.code
    text = out.getvalue()
    last = text.strip().splitlines()[-1] if text.strip() else ''
    if code == 0:
        assert last.startswith('TOKDIFF: IDENTICAL') or last.startswith('TOKDIFF: CHUNKS'), text
    elif code == 1:
        assert last.startswith('TOKDIFF: DIFFERENT') or last.startswith('TOKDIFF: CHUNKS'), text
    return code, text


def nprob(out):
    return sum(1 for line in out.splitlines() if line.startswith('PROBLEM '))


def same(old, new, *opts):
    return run('same', tree({'a.cpp': old}), tree({'a.cpp': new}), *opts)


def moves(old, new, *opts):
    """old and new: {file: text}"""
    return run('moves', tree(old), tree(new), *opts)


# ================================================================================================ tokenizer

def test_token_kinds():
    toks, iss = lx('int x1 = 0x1F + .5e+3f; // note\n"s" \'c\' /* b */ @\n#define A 1\n')
    assert [t.kind for t in toks] == [IDENT, IDENT, PUNCT, NUMBER, PUNCT, NUMBER, PUNCT, COMMENT, STRING, CHAR,
                                      COMMENT, OTHER, DIRECTIVE], toks
    assert [m for _, _, m in iss] == ["stray character '@' (or a literal without end)"]
    assert toks[-1].text == '#define A 1' and [s.kind for s in toks[-1].sub] == [PUNCT, IDENT, IDENT, NUMBER]


def test_identifiers():
    assert texts('_a1 $x a$b x') == ['_a1', '$x', 'a$b', 'x']
    toks, iss = lx('int caf\u00e9 = \u00fcber;'.encode('utf-8'))
    assert not iss and [t.kind for t in toks] == [IDENT, IDENT, PUNCT, IDENT, PUNCT]
    assert toks[1].text.encode('latin-1').decode('utf-8') == 'caf\u00e9'
    assert toks[1].end - toks[1].start == 5                      # bytes, not characters


def test_numbers():
    for n in ['0', '42', '0x1F', '0b1010', '017', "1'000'000", '1.5', '.5', '1.', '1e10', '1e+10', '1E-5f',
              '0x1p-3', '0x1.8P+2', '12_km', '1.0f', '10ULL', '0xE+1', '1..2', "0xFF'FF", '3.14_deg']:
        assert texts(n) == [n] and kinds(n) == [NUMBER], n
    assert texts('1+2') == ['1', '+', '2']
    assert texts('0xA+1') == ['0xA', '+', '1']                   # only e, E, p, P take a sign
    assert texts('1e+x') == ['1e+x']                             # one pp-number, as the standard says
    assert texts('a.b') == ['a', '.', 'b'] and texts('a...') == ['a', '...']
    assert texts("1'a") == ["1'a"] and kinds("x'a'") == [IDENT, CHAR]


def test_strings_and_chars():
    for s in ['"a"', '""', r'"a\"b"', r'"a\\"', 'u8"x"', 'L"x"', 'u"x"', 'U"x"', '"abc"s', '"x"_my_suffix',
              '"// no comment"', '"/* no */"', r'"\n\t\x41"']:
        assert texts(s) == [s] and kinds(s) == [STRING], s
    for s in ["'a'", r"'\''", r"'\\'", "u8'a'", "L'a'", "u'a'", "U'a'", "'ab'", "'\"'", "'a'_x"]:
        assert texts(s) == [s] and kinds(s) == [CHAR], s
    assert texts('"a" "b"') == ['"a"', '"b"']
    assert texts(r'"a\\" x "b"') == [r'"a\\"', 'x', '"b"']
    assert texts("'\"' x '\"'") == ["'\"'", 'x', "'\"'"]
    assert texts('u8 "x"') == ['u8', '"x"'] and kinds('u8 "x"') == [IDENT, STRING]
    assert texts('foo_u"x"') == ['foo_u', '"x"']
    assert texts('L"a"L"b"') == ['L"a"L', '"b"']                  # a suffix, as the standard says


def test_raw_strings():
    for s in ['R"(a)"', 'R"()"', 'R"x(a)x"', 'R"(a"b)"', 'R"(a)b)"', 'R"xy(a)x")xy"', 'u8R"(a)"', 'LR"(a)"',
              'uR"(a)"', 'UR"(a)"', 'R"(// no comment)"', 'R"(/* no)"', r'R"(\)"', 'R"(a\nb)"', 'R"(#define X)"',
              'R"(a)"_suffix', 'R"-(a)-"', 'R"abcdefghijklmnop(a)abcdefghijklmnop"']:
        assert texts(s) == [s] and kinds(s) == [STRING], s
    assert texts('R"(a)" + R"(b)"') == ['R"(a)"', '+', 'R"(b)"']
    assert texts('R "(a)"') == ['R', '"(a)"'] and texts('xR"(a)"') == ['xR', '"(a)"']
    # no line splice inside a raw string, but one right after it
    toks, iss = lx('x = R"(a\\\nb)" y\\\nz;\nint k;')
    assert not iss and [t.text for t in toks] == ['x', '=', 'R"(a\\\nb)"', 'yz', ';', 'int', 'k', ';']
    assert toks[3].line == 2 and toks[5].line == 4 and toks[2].end - toks[2].start == len('R"(a\\\nb)"')
    # CRLF inside a raw string is a line end like any other
    assert texts('R"(a\r\nb)" x') == ['R"(a\nb)"', 'x']
    assert texts('a = R"(\\\r\n)";') == ['a', '=', 'R"(\\\n)"', ';']
    assert texts('#define S R"(x\ny)" z\nw') == ['#define S R"(x\ny)" z', 'w']
    assert issues('R"(abc') and issues('R"a b(x)a b"') and issues('R"12345678901234567(x)12345678901234567"')
    assert [t.text for t in lx('R"(abc')[0]][:1] == ['R']


def test_punctuators():
    assert texts('a+++b') == ['a', '++', '+', 'b']
    assert texts('a---b') == ['a', '--', '-', 'b']
    assert texts('x>>=1') == ['x', '>>=', '1'] and texts('x<<=1') == ['x', '<<=', '1']
    assert texts('a<=>b') == ['a', '<=>', 'b'] and texts('a<=b') == ['a', '<=', 'b']
    assert texts('p->*q') == ['p', '->*', 'q'] and texts('p->q') == ['p', '->', 'q']
    assert texts('p.*q') == ['p', '.*', 'q']
    assert texts('f(...)') == ['f', '(', '...', ')'] and texts('a..b') == ['a', '.', '.', 'b']
    assert texts('A::B') == ['A', '::', 'B'] and texts('a?b:c') == ['a', '?', 'b', ':', 'c']
    assert texts('a&&b||c') == ['a', '&&', 'b', '||', 'c'] and texts('a&b|c^d') == ['a', '&', 'b', '|', 'c', '^', 'd']
    assert texts('a+=b-=c*=d/=e%=f^=g&=h|=i') == 'a += b -= c *= d /= e %= f ^= g &= h |= i'.split()
    assert texts('a==b!=c') == ['a', '==', 'b', '!=', 'c'] and texts('!~a') == ['!', '~', 'a']
    assert texts('v<w<int>>') == ['v', '<', 'w', '<', 'int', '>>']
    assert texts('v<w<int> >') == ['v', '<', 'w', '<', 'int', '>', '>']
    assert texts('a<::b>') == ['a', '<', '::', 'b', '>']                  # the "<::" exception
    assert texts('{[()]};,') == list('{[()]};,')
    assert texts('x # y ## z') == ['x', '#', 'y', '##', 'z'] and kinds('x # y') == [IDENT, PUNCT, IDENT]
    for d in ['<:', ':>', '<%', '%>']:
        toks, iss = lx('a ' + d + ' b')
        assert [t.text for t in toks] == ['a', d, 'b'] and iss and 'digraph' in iss[0][2]
    assert [t.text for t in lx('a<:::b')[0]] == ['a', '<:', '::', 'b']    # "<::" followed by ":" is a digraph
    assert [t.text for t in lx('a<::>b')[0]] == ['a', '<:', ':>', 'b']


def test_comments():
    toks, _ = lx('a // one  \nb /* two */ c /* three\n   four  \n*/ d')
    assert [(t.kind == COMMENT, t.text) for t in toks] == [
        (False, 'a'), (True, '// one'), (False, 'b'), (True, '/* two */'), (False, 'c'),
        (True, '/* three\n   four\n*/'), (False, 'd')]
    assert texts('/* // */ x') == ['/* // */', 'x'] and texts('// /* \nx') == ['// /*', 'x']
    assert texts('a/**/b') == ['a', '/**/', 'b'] and texts('/*/ x */y') == ['/*/ x */', 'y']
    assert texts('// a \\\n b\nc') == ['// a  b', 'c']                    # the splice continues the comment
    assert texts('// a \\\r\n b\r\nc') == ['// a  b', 'c']
    assert texts('/* a\r\n b */') == ['/* a\n b */']
    assert texts('x /* #define Y */ z') == ['x', '/* #define Y */', 'z']
    assert issues('x /* never closed\n y') == ['comment without end']
    assert [t.kind for t in lx('x /* never closed\n y')[0]] == [IDENT, COMMENT]


def test_directives():
    assert texts('#define F(x) x\n') == ['#define F(x) x']
    assert texts('#define F (x) x\n') == ['#define F (x) x']
    assert texts('  #  define   A   1  \nint') == ['#define A 1', 'int']
    assert texts('#define A x+y') == ['#define A x+y'] and texts('#define A x + y') == ['#define A x + y']
    assert texts('#define A\\\n  1\nint') == ['#define A 1', 'int']        # ends at the unspliced newline
    assert texts('#define A \\\r\n 1 \\\r\n 2\r\nint') == ['#define A 1 2', 'int']
    assert texts('#define A /* c */ 1 // d\nx') == ['#define A 1', '/* c */', '// d', 'x']
    assert texts('#define A/**/1') == ['#define A 1', '/**/']             # a comment is whitespace
    assert texts('#define A /* x\n y */ 2\nint z;') == ['#define A 2', '/* x\n y */', 'int', 'z', ';']
    assert texts('/* c */ #define X 1\ny') == ['/* c */', '#define X 1', 'y']
    assert texts('x; #define Y\n') == ['x', ';', '#', 'define', 'Y']      # not at the start of a line
    assert texts('#if A==B\n#endif') == texts('#if  A  ==  B\n# endif // x')[:2] == ['#if A == B', '#endif']
    assert texts('#ifdef  X') == ['#ifdef X'] and texts('#undef  X') == ['#undef X']
    assert texts('#pragma warning(disable: 4100 4101)') == ['#pragma warning ( disable : 4100 4101 )']
    assert texts('#pragma   warning( disable : 4100 4101 )') == ['#pragma warning ( disable : 4100 4101 )']
    assert texts('#pragma warning(disable: 41004101)') != texts('#pragma warning(disable: 4100 4101)')
    assert texts('#error a  b(c)') == ['#error a b(c)'] != texts('#error a b (c)')      # elsewhere blanks count
    assert texts('#pragma once\n') == ['#pragma once'] and texts('#\nx') == ['#', 'x']
    assert [t.text for t in lx("#error don't do this\nx")[0]] == ["#error don't do this", 'x']
    assert texts('# 12 "file.c"\n') == ['# 12 "file.c"']
    (t,) = lx('#include <sys/a-b.h> // c\n')[0][:1]
    assert t.kind == DIRECTIVE and t.text == '#include <sys/a-b.h>'
    assert [(s.kind, s.text) for s in t.sub] == [(PUNCT, '#'), (IDENT, 'include'), (HEADER, '<sys/a-b.h>')]
    assert [(s.kind, s.text) for s in lx('#include"x\\y.h"\n')[0][0].sub][2] == (HEADER, '"x\\y.h"')
    assert texts('#include<a.h>') == texts('#include   <a.h>') == ['#include <a.h>']
    assert [s.kind for s in lx('#include MACRO\n')[0][0].sub] == [PUNCT, IDENT, IDENT]
    sub = lx('#if __has_include(<opt/x.h>) && defined(Y)\n')[0][0].sub
    assert [s.text for s in sub] == ['#', 'if', '__has_include', '(', '<opt/x.h>', ')', '&&', 'defined', '(', 'Y', ')']
    assert sub[4].kind == HEADER
    toks, iss = lx('%:define X 1\n')
    assert toks[0].kind == DIRECTIVE and toks[0].text == '%:define X 1' and 'digraph' in iss[0][2]
    d = lx('#define ADD(a, b) \\\n    ((a) + (b))\n')[0][0]
    assert d.text == '#define ADD(a, b) ((a) + (b))' and d.line == 1 and d.sub[-1].line == 2
    assert issues('#define A 1 \\ \n 2\n') and not issues('#define A 1 \\\n 2\n')


def test_splices():
    assert texts('in\\\nt x;') == ['int', 'x', ';']
    assert texts('"ab\\\ncd"') == ['"abcd"'] and texts('a +\\\n+ b') == ['a', '++', 'b']
    assert texts('/\\\n/ c\nx') == ['// c', 'x'] and texts('/\\\n* c *\\\n/ x') == ['/* c */', 'x']
    toks, _ = lx('a\\\n\\\nb c\n d')
    assert [(t.text, t.line, t.col, t.start, t.end) for t in toks] == [('ab', 1, 1, 0, 6), ('c', 3, 3, 7, 8),
                                                                      ('d', 4, 2, 10, 11)]
    # a // comment that ends in a backslash swallows the next line; with a blank after it, it may or may not
    assert texts('// c \\\nint hidden;\nint y;') == ['// c int hidden;', 'int', 'y', ';']
    toks, iss = lx('// c \\ \nint shown;\n')
    assert [t.text for t in toks] == ['// c \\', 'int', 'shown', ';'] and 'compilers disagree' in iss[0][2]
    assert issues('// path C:\\') and not issues('// path C:\\ x') and not issues('/* a \\ \n b */')
    assert issues('int a = 1; \\ \n')                              # a stray backslash in code


def test_positions():
    data = b'int  x;\r\n\tfoo(1);\r\n// c\r\n#define A 1\r\n'
    toks, iss = lex(data, 'p.cpp')
    assert not iss
    assert [(t.text, t.line, t.col) for t in toks] == [
        ('int', 1, 1), ('x', 1, 6), (';', 1, 7), ('foo', 2, 2), ('(', 2, 5), ('1', 2, 6), (')', 2, 7), (';', 2, 8),
        ('// c', 3, 1), ('#define A 1', 4, 1)]
    assert all(t.file == 'p.cpp' for t in toks)
    assert all(data[t.start:t.end].decode() == t.text for t in toks)
    assert [(s.text, s.line, s.col) for s in toks[-1].sub] == [('#', 4, 1), ('define', 4, 2), ('A', 4, 9), ('1', 4, 11)]
    toks, iss = lex(b'\xef\xbb\xbfint x;', 'b.cpp')              # UTF-8 byte order mark
    assert not iss and [(t.text, t.start, t.col) for t in toks] == [('int', 3, 4), ('x', 7, 8), (';', 8, 9)]
    assert [t.ws for t in lx('a+ b /* c */d\ne')[0] if t.kind != COMMENT] == [True, False, True, True, True]


def test_line_ends_and_odd_bytes():
    src = 'int a; // c  \n/* b\n   c */\n#define X(a) \\\n  a\nR"(x\ny)" "s"\n'
    assert texts(src) == texts(src.replace('\n', '\r\n'))
    assert issues('a\rb') == ['carriage return without line feed'] and not issues('a\r\nb')
    assert 'UTF-16' in lex('int x;'.encode('utf-16'), 'u.cpp')[1][0][2]
    assert issues('"abc\nx') and issues("'a\nx") and issues('a ` b') and issues('a \\ b') and issues(b'a \x00 b')
    rnd = random.Random(1)
    for _ in range(300):                                           # never raises, positions stay in range
        data = bytes(rnd.choice(b'ab1 \n\r\t"\'\\/*#R(){}<>:%.u8L+-=;,\x00\xff\x80') for _ in range(rnd.randrange(60)))
        toks, _ = lex(data, 'r')
        assert all(0 <= t.start <= t.end <= len(data) for t in toks)
    lex(bytes(range(256)) * 3, 'r')


def _covered(data):
    """Every byte outside the tokens is whitespace, a byte order mark or a line splice."""
    toks, _ = lex(data, 'c')
    flat = sorted((s.start, s.end) for t in toks for s in (t.sub or [t]))
    gaps, last = [], 0
    for a, b in flat:
        assert a >= last, (a, last)
        gaps.append(data[last:a])
        last = b
    gaps.append(data[last:])
    rest = b''.join(gaps).replace(b'\\\r\n', b'').replace(b'\\\n', b'').replace(b'\xef\xbb\xbf', b'')
    assert not rest.strip(b' \t\r\n\f\v'), rest[:80]
    return toks


def test_every_byte_is_covered():
    _covered(b'\xef\xbb\xbf#define A(x) \\\n  x /* c */ + 1 // d\r\nint a = R"x(\\\n)x"; // e \\\n f\n'
             b'#include <a.h>\nchar c = \'\\\'\'; /* z */ fo\\\no();\n')
    snap = os.path.join(HERE, 'snap')
    for f in sorted(os.listdir(snap)) if os.path.isdir(snap) else []:
        with open(os.path.join(snap, f), 'rb') as h:
            data = h.read()
        for t in _covered(data):                                   # and plain tokens are their own bytes
            if t.kind not in (COMMENT, DIRECTIVE):
                assert data[t.start:t.end].decode('latin-1') == t.text


# ================================================================================================== chunker

def test_chunk_kinds():
    src = '''#pragma once
#include <vector>
#include "game.h"
#define LIMIT 10
#undef LIMIT
#pragma warning(disable: 4100)
#ifdef _WIN32
int win;
#else
int other;
#endif
struct Fwd;
enum class E : int;
struct S : Base<int> { int a = 0; void f() { a = 1; } };
enum Color { Red, Green = 2, Blue };
typedef unsigned int uint;
typedef void (*Callback)(int, float);
using Vec = std::vector<int>;
using std::swap;
using namespace std;
namespace fs = std::filesystem;
static_assert(sizeof(int) == 4, "int");
;
extern int shared;
extern "C" int cfun(int);
int counter;
float a = 1.0f, b = 2.0f;
int proto(int x, float y = 1.0f);
void noargs();
Thing maybe(a, b);
Thing made(1, "x");
int twice(int x) { return 2 * x; }
'''
    got = shape(src)
    assert got == [
        ('pragma_once', ''), ('include', '<vector>'), ('include', '"game.h"'), ('define', 'LIMIT'),
        ('undef', 'LIMIT'), ('directive', '#pragma warning'), ('conditional', '#ifdef _WIN32'),
        ('type_decl', 'Fwd'), ('type_decl', 'E'), ('type', 'S'), ('type', 'Color'), ('typedef', 'uint'),
        ('typedef', 'Callback'), ('using', 'Vec'), ('using', 'swap'), ('using_directive', 'using namespace std'),
        ('namespace_alias', 'fs'), ('static_assert', ''), ('empty', ''), ('extern_decl', 'shared'),
        ('prototype', 'cfun'), ('variable', 'counter'), ('variable', 'a'), ('prototype', 'proto'),
        ('prototype', 'noargs'), ('declaration', 'maybe'), ('variable', 'made'), ('function', 'twice')], got
    cs = chunks(src)
    by = {c.name: c for c in cs}
    assert [c.index for c in cs] == list(range(len(cs)))
    assert by['a'].names == ['a', 'b'] and by['Color'].names == ['Color', 'Red', 'Green', 'Blue']
    assert [(c.kind, c.name) for c in by['#ifdef _WIN32'].inner] == [('variable', 'win'), ('variable', 'other')]
    assert [c.path for c in by['#ifdef _WIN32'].inner] == [('#ifdef _WIN32',), ('#ifdef _WIN32 / #else',)]
    f = by['twice']
    assert [t.text for t in f.tokens[f.params[0]:f.params[1]]] == ['(', 'int', 'x', ')']
    assert [t.text for t in f.tokens[f.body[0]:f.body[1]]] == ['{', 'return', '2', '*', 'x', ';', '}']
    assert by['twice'].line == 32 and by['LIMIT'].line == 5
    # every token is in exactly one chunk, in order
    assert [t.start for c in cs for t in c.tokens] == [t.start for t in tokdiff.code(lx(src)[0])]


def test_chunk_functions():
    for src, name in [
        ('void f() {}', 'f'),
        ('static inline int f(int a, int b = (1, 2)) { return a; }', 'f'),
        ('std::vector<std::pair<int, int>> f(const std::map<int, int> &m) { return {}; }', 'f'),
        ('bbRef<Rooms> CreateRoom(int zone, std::string name = "") { if (x) { y(); } return r; }', 'CreateRoom'),
        ('auto f(int x) -> std::vector<int> { return {x}; }', 'f'),
        ('template <class T> T *firstLive() { return nullptr; }', 'firstLive'),
        ('template <class T, class U = std::vector<T>> U make(T t) { return U{t}; }', 'make'),
        ('template <> void f<int>(int x) {}', 'f<int>'),
        ('S::S(int x) : a(x), b{x}, c{} { init(); }', 'S::S'),
        ('S::S() : Base<int>{1} {}', 'S::S'),
        ('S::~S() { }', 'S::~S'),
        ('A::B::C::C() = default;', None),
        ('void S::f() const noexcept(noexcept(g())) override { }', 'S::f'),
        ('bool operator==(const S &a, const S &b) { return a.x == b.x; }', 'operator=='),
        ('S &S::operator=(const S &o) { x = o.x; return *this; }', 'S::operator='),
        ('int S::operator()(int a) { return a; }', 'S::operator()'),
        ('int &S::operator[](int i) { return v[i]; }', 'S::operator[]'),
        ('bool operator<(const S &a, const S &b) { return a.x < b.x; }', 'operator<'),
        ('S::operator bool() const { return true; }', 'S::operator bool'),
        ('void *operator new(size_t n) { return malloc(n); }', 'operator new'),
        ('__declspec(dllexport) void f() { }', 'f'),
        ('void f() try { g(); } catch (const E &e) { h(); } catch (...) { }', 'f'),
        ('struct S f() { return {}; }', 'f'),
        ('constexpr int f() { return 1; }', 'f'),
        ('int main(int argc, char **argv) { return bbRun(argc, argv, bbMain); }', 'main'),
        ('void f() { auto l = [](int a) { return a; }; if (a < b) { } }', 'f'),
        ('void f() {\n#ifdef X\n  a();\n#else\n  b();\n#endif\n}', 'f'),
    ]:
        cs = chunks(src + '\nint after;')
        if name is None:
            assert [c.kind for c in cs] == ['prototype', 'variable'], (src, cs)
            continue
        assert [(c.kind, c.name) for c in cs] == [('function', name), ('variable', 'after')], (src, cs)
        f = cs[0]
        assert f.tokens[f.body[0]].text == '{' and f.tokens[f.body[1] - 1].text == '}' and f.tokens[f.params[0]].text == '('
    f = chunks('S::S(int x) : a(x), b{x} { init(); }')[0]
    assert [t.text for t in f.tokens[f.body[0]:f.body[1]]] == ['{', 'init', '(', ')', ';', '}']
    f = chunks('void f() try { g(); } catch (...) { h(); }\nint z;')[0]
    assert f.body[1] < len(f.tokens) and f.tokens[-1].text == '}' and len(f.tokens) == 21
    assert chunks('void S::f() {}')[0].names == ['f'] and chunks('bool operator==(S a, S b) { return 1; }')[0].names == ['operator==']


def test_chunk_variables():
    def one(src):
        cs = chunks(src)
        assert len(cs) == 1, (src, cs)
        return cs[0]
    for src, kind, names, order, internal in [
        ('int x;', 'variable', ['x'], 0, False),
        ('int x = 5;', 'variable', ['x'], 0, False),
        ('int x = 5 * (3 + 1);', 'variable', ['x'], 0, False),
        ('int x = f();', 'variable', ['x'], 1, False),
        ('int x = other;', 'variable', ['x'], 1, False),
        ('int x{5};', 'variable', ['x'], 0, False),
        ('int x{f()};', 'variable', ['x'], 1, False),
        ('int a[] = {1, 2, 3};', 'variable', ['a'], 0, False),
        ('int a[N];', 'variable', ['a'], 0, False),
        ('float a = 1.0f, b = 2.0f, *c;', 'variable', ['a', 'b', 'c'], 0, False),
        ('int Depth, Fullscreen;', 'variable', ['Depth', 'Fullscreen'], 0, False),
        ('unsigned long long big = 1ULL;', 'variable', ['big'], 0, False),
        ('std::string s;', 'variable', ['s'], 2, False),
        ('std::string s = "abc";', 'variable', ['s'], 2, False),
        ('std::string s = make();', 'variable', ['s'], 1, False),
        ('bbVec<bbRef<Rooms>, 11> MTFrooms;', 'variable', ['MTFrooms'], 2, False),
        ('bbArray<int> ArrowIMG;', 'variable', ['ArrowIMG'], 2, False),
        ('Foo *p;', 'variable', ['p'], 0, False),
        ('Foo *p = nullptr, *q = nullptr;', 'variable', ['p', 'q'], 0, False),
        ('Foo *p = find();', 'variable', ['p'], 1, False),
        ('static int n;', 'variable', ['n'], 0, True),
        ('static bbRef<Events> e;', 'variable', ['e'], 2, True),
        ('const int k = 3;', 'variable', ['k'], 0, True),
        ('constexpr int k = N + 1;', 'variable', ['k'], 0, True),
        ('constexpr float INFINITY_ = bbInfinity;', 'variable', ['INFINITY_'], 0, True),
        ('const char *name = "x";', 'variable', ['name'], 0, False),
        ('const char *const name = "x";', 'variable', ['name'], 0, True),
        ('extern const int k = 3;', 'variable', ['k'], 0, False),
        ('inline constexpr int k = 3;', 'variable', ['k'], 0, False),
        ('const int &r = other;', 'variable', ['r'], 1, False),
        ('const bbDataItem bbData[] = {"_back", -1, bbDataItem()};', 'variable', ['bbData'], 1, True),
        ('auto l = [](int a) { return a + 1; };', 'variable', ['l'], 1, False),
        ('void (*hook)(int) = nullptr;', 'variable', ['hook'], 0, False),
        ('struct S { int x; } s;', 'variable', ['S', 's'], 2, False),
        ('struct { int x; } anon;', 'variable', ['anon'], 2, False),
        ('enum { A, B } mode;', 'variable', ['mode', 'A', 'B'], 2, False),
        ('struct S s;', 'variable', ['s'], 2, False),
        ('std::array<int, 3> a = {1, 2, 3};', 'variable', ['a'], 2, False),
        ('std::function<void()> cb;', 'variable', ['cb'], 2, False),
        ('int S::count = 0;', 'variable', ['count'], 0, False),
        ('template <class T> constexpr T pi = T(3.14);', 'variable', ['pi'], 0, True),
        ('extern int x;', 'extern_decl', ['x'], 0, False),
        ('extern bbArray<int> ArrowIMG;', 'extern_decl', ['ArrowIMG'], 0, False),
        ('static void helper(int a);', 'prototype', ['helper'], 0, True),
        ('static int helper(int a) { return a; }', 'function', ['helper'], 0, True),
        ('Foo x(a, b);', 'declaration', ['x'], 1, False),
        ('Foo x(1, 2);', 'variable', ['x'], 2, False),
        ('int f(Foo);', 'declaration', ['f'], 1, False),
        ('void f(Foo);', 'prototype', ['f'], 0, False),
        ('int f(Foo a);', 'prototype', ['f'], 0, False),
        ('int f(std::vector<int> v);', 'prototype', ['f'], 0, False),
        ('int f(...);', 'prototype', ['f'], 0, False),
    ]:
        c = one(src)
        assert (c.kind, c.names, c.order, c.internal) == (kind, names, order, internal), (src, c.kind, c.names, c.order, c.internal)
    assert one('std::string s;').type_name == 'std::string' and one('bbVec<int, 3> v;').type_name == 'bbVec'
    assert one('static bbRef<Events> e;').type_name == 'bbRef' and one('struct S { } s;').type_name == 'S'
    assert shape('int CurTime, PrevTime; float FPSfactor, FPSfactor2;') == [('variable', 'CurTime'), ('variable', 'FPSfactor')]
    assert shape('struct A { int x; };\nclass B final : public A { };\nunion U { int i; float f; };\n'
                 'template <class T> struct V { T t; };\nenum class E : char { X };') == [
        ('type', 'A'), ('type', 'B'), ('type', 'U'), ('type', 'V'), ('type', 'E')]
    assert shape('class __declspec(dllexport) Api { };') == [('type', 'Api')]
    assert shape('typedef struct { int x; } T;') == [('typedef', 'T')]
    assert shape('template class V<int>;') == [('type_decl', 'V')]


def test_chunk_blocks():
    src = '''namespace a { int x; namespace b { void f() {} } }
namespace { static int hidden; int alsoHidden; void g() {} }
namespace c::d { int y; }
inline namespace v1 { int z; }
extern "C" { int cx; void cf(void); }
extern "C" void single(void);
namespace e {}
int top;
'''
    got = [(c.kind, c.name, c.path, c.internal) for c in chunks(src)]
    assert got == [
        ('variable', 'x', ('a',), False), ('function', 'f', ('a', 'b'), False),
        ('variable', 'hidden', ('<anon>',), True), ('variable', 'alsoHidden', ('<anon>',), True),
        ('function', 'g', ('<anon>',), True),
        ('variable', 'y', ('c', 'd'), False), ('variable', 'z', ('inline v1',), False),
        ('variable', 'cx', ('extern "C"',), False), ('prototype', 'cf', ('extern "C"',), False),
        ('prototype', 'single', (), False), ('variable', 'top', (), False)], got


def test_chunk_guard_and_conditional():
    guarded = '#ifndef G_H\n#define G_H\n#include "a.h"\nint x;\n#ifdef A\nint y;\n#endif\n#endif // G_H\n'
    assert shape(guarded) == [('guard', 'G_H'), ('guard', 'G_H'), ('include', '"a.h"'), ('variable', 'x'),
                              ('conditional', '#ifdef A'), ('guard', 'G_H')]
    # not a guard: something after the #endif, an #else, another macro, a second top-level block
    assert shape(guarded + 'int z;\n')[0] == ('conditional', '#ifndef G_H')
    assert shape('#ifndef G_H\n#define G_H\nint x;\n#else\nint y;\n#endif\n') == [('conditional', '#ifndef G_H')]
    assert shape('#ifndef G_H\n#define OTHER\nint x;\n#endif\n') == [('conditional', '#ifndef G_H')]
    assert shape('#ifndef A\n#define A\n#endif\n#ifndef B\n#define B\n#endif\n') == [
        ('conditional', '#ifndef A'), ('conditional', '#ifndef B')]
    nested = chunks('#if A\n#if B\nvoid f() {}\n#endif\n#elif C\nint c;\n#else\nint d;\n#endif\nint e;')
    assert [(c.kind, c.name) for c in nested] == [('conditional', '#if A'), ('variable', 'e')]
    assert len(nested[0].tokens) == 18
    inner = nested[0].inner
    assert [(c.kind, c.name) for c in inner] == [('conditional', '#if B'), ('variable', 'c'), ('variable', 'd')]
    assert [(c.kind, c.name, c.path) for c in inner[0].inner] == [('function', 'f', ('#if A', '#if B'))]
    assert [c.path for c in inner[1:]] == [('#if A / #elif C',), ('#if A / #else',)]
    # a conditional inside a declaration belongs to it
    assert shape('int t[] = {\n#ifdef A\n 1,\n#endif\n 2 };\nint u;') == [('variable', 't'), ('variable', 'u')]


def test_chunk_unclassified():
    def bad(src, n=1):
        cs = chunks(src)
        assert [c.kind for c in cs].count('unclassified') == n and cs[-1].kind == 'unclassified' and cs[-1].note, (src, cs)
        assert [t.start for c in cs for t in c.tokens] == [t.start for t in tokdiff.code(lx(src)[0])]   # nothing dropped
        return cs
    bad('int x;\nvoid f() { if (a) {\n}\nint y;')                       # brace not closed
    bad('int x;\n}\nint y;')                                            # brace that closes nothing
    bad('void f() { g(]; }')                                            # mismatch
    bad('int x')                                                        # no end
    bad('#if A\nint x;\n')                                              # no #endif
    bad('int x;\n#endif\nint y;')                                       # no #if
    bad('#else\n')
    bad('void f() {\n#if A\n if (a) {\n#else\n if (b) {\n#endif\n }\n}\nint z;')      # #else splits a bracket pair
    bad('int x\n#pragma foo\n = 3;')                                    # directive inside a declaration head
    bad('namespace [[deprecated]] old { int x; }')                      # namespace header not understood
    cs = bad('int ok;\nnamespace a { int in; void f() { }\nint lost;')
    assert [(c.kind, c.name) for c in cs[:1]] == [('variable', 'ok')]
    cs = chunks('namespace a { int x; int y\n#pragma foo\n = 3; int w; }\nint z;')     # the damage stays in the namespace
    assert [(c.kind, c.path) for c in cs] == [('variable', ('a',)), ('unclassified', ('a',)), ('variable', ())]
    assert [c.kind for c in chunks('namespace a { int x; ) int y; }\nint z;')] == ['unclassified']   # its brace is lost


def test_chunker_on_game_like_code():
    src = '''// header comment
#include "game.h"

int AATextCam; bbVec<int, 151> AATextSprite;
static int CheckFPS, ElapsedLoops, FPS; static float ElapsedTime;
bbRef<LoadingScreens> SelectedLoadingScreen; int LoadingScreenAmount, LoadingScreenText;

void CreateConsoleMsg(std::string txt, int r, int g, int b, int isCommand) {
	bbRef<ConsoleMsg> c = bbNew<ConsoleMsg>();
	if (c->r < 0) c->r = ConsoleR;
	for (int n = 0; n <= MaxItemAmount - 1; n++) { x = width >> 1; }
}
const bbDataItem bbData[] = {
	// .sky
	"_back",
	-1,
	bbDataItem()
};
namespace {
template <class T>
T *firstLive() {
	return static_cast<T *>(bbStep(&bbHead<T>(), &bbObj::bb_next));
}
} // namespace
'''
    got = [(c.kind, c.names, c.internal) for c in chunks(src)]
    assert got == [
        ('include', ['"game.h"'], False), ('variable', ['AATextCam'], False), ('variable', ['AATextSprite'], False),
        ('variable', ['CheckFPS', 'ElapsedLoops', 'FPS'], True), ('variable', ['ElapsedTime'], True),
        ('variable', ['SelectedLoadingScreen'], False), ('variable', ['LoadingScreenAmount', 'LoadingScreenText'], False),
        ('function', ['CreateConsoleMsg'], False), ('variable', ['bbData'], True),
        ('function', ['firstLive'], True)], got


def test_free_mention():
    def free(src, n):
        (c,) = [c for c in chunks(src) if c.kind in ('function', 'type', 'variable')][:1]
        return tokdiff.free_mention(c, n)
    assert free('void f() { n = 1; }', 'n')
    assert not free('void f() { x.n = 1; p->n = 2; }', 'n')
    assert not free('void f(int n) { n = 1; }', 'n')
    assert not free('void f(bbRef<NPCs> n, float x) { n->a = x; }', 'n')
    assert not free('void f(const std::string &n) { g(n); }', 'n')
    assert not free('void f(int a, int n = 3) { g(n); }', 'n')
    assert free('void f(int a = n) { g(a); }', 'n')
    assert free('void f(int a = x * n, int b = 0) { g(a); }', 'n')          # not a parameter named n
    assert free('void f(int n) { ::n = 1; }', 'n')
    assert free('void f(const Helper) { }', 'Helper') and free('void f(Helper) { }', 'Helper')
    assert free('void f(Helper *h) { }', 'Helper') and not free('void f(Foo Helper) { }', 'Helper')
    assert free('n f() { return 0; }', 'n')
    assert not free('void f() { int n = 0; n++; { n = 2; } }', 'n')
    assert not free('void f() { bbRef<Events> e; for (e = first(); e != nullptr; e = next(e)) { e->x = 1; } }', 'e')
    assert not free('void f() { int i = 0, temp = 0; temp = i; }', 'temp')
    assert not free('void f() { bbRef<Events> e, e2; e2 = e; }', 'e2')
    assert not free('void f() { std::string RN = Name(); if (RN == "x") g(); }', 'RN')
    assert not free('void f() { static float temp = 0.0f; temp += 1; }', 'temp')
    assert not free('void f() { if (a) { int temp = g(); h(temp); } }', 'temp')
    assert free('void f() { if (a) { int temp = g(); h(temp); } temp = 3; }', 'temp')      # after the block
    assert free('void f() { n = 1; int n = 2; }', 'n')                         # used before the declaration
    assert free('void f() { for (int n = 0; n < 3; n++) { } }', 'n')            # not recognised: stays a mention
    assert free('void f() { int i = n, n = 2; }', 'n')
    assert free('void f() { return n; }', 'n') and free('void f() { else n = 1; }', 'n')
    assert free('void f() { Foo *n = g(); }', 'n') and free('void f() { a * n; }', 'n')
    assert free('void f() { int a = g<int, n>(0), b = 1; }', 'n')
    assert free('void f() { int a = x < y, n = 2; }', 'n')                      # "<" before it: not trusted
    assert free('void f() { Helper h; }', 'Helper') and free('void f() { const Helper h; }', 'Helper')
    assert not free('void f() { Foo Helper; Helper.x = 1; }', 'Helper')
    assert free('void f() { auto l = [](int n) { return n; }; }', 'n')           # lambda parameter: not recognised
    assert not free('void f() { int n = 0; auto l = [&]() { return n; }; }', 'n')
    assert free('void f() {\n#ifdef X\n int n = 0;\n#endif\n n = 1; }', 'n')    # a directive: no analysis
    assert not free('struct S { int n; int get() { return n; } };', 'n')
    assert free('struct S { int get() { return n; } int n; };', 'n')            # conservative
    assert free('int v = n + 1;', 'n') and not free('int v = s.n;', 'n')


# ================================================================================================= commands

A = '''// Header.
#include "game.h"
static int counter; // file static
int Total = 0;
/* block */
void Bump(int by) {
	counter += by; // add
	if (counter > 10) { Total = counter >> 1; }
}
int Read() { return counter; }
'''


def test_same():
    reformatted = ('// Header.\r\n#include   "game.h"\r\nstatic   int counter;   // file static\r\nint Total=0;\r\n'
                   '/* block */\r\nvoid Bump( int by )\r\n{\r\n    counter+=by; // add\r\n    if(counter>10){Total=counter>>1;}\r\n}\r\n'
                   'int Read(){return counter;}\r\n')
    code, out = same(A, reformatted)
    assert code == 0 and 'comments compared' in out, out
    code, out = same(A, A.replace('counter > 10', 'counter >= 10'))
    assert code == 1 and 'a.cpp:8' in out and '--> > <--' in out and '--> >= <--' in out and out.count('OLD ') == 1, out
    assert same(A, A.replace('Total = counter', 'Total = +counter'))[0] == 1          # a token added
    assert same(A, A.replace('return counter;', 'return counter;;'))[0] == 1
    assert same(A, A.replace('"game.h"', '"Game.h"'))[0] == 1                          # inside a directive
    assert same(A, A.replace('// add', '// adds'))[0] == 1                             # comments are tokens
    assert same(A, A.replace('// add', '//  add'))[0] == 1
    assert same(A, A.replace('// add', '// add   '))[0] == 0                           # trailing whitespace
    assert same(A, A.replace('/* block */', ''))[0] == 1
    assert same(A, A.replace('counter += by; // add', '// add\n\tcounter += by;'))[0] == 1       # a comment moved
    # --ignore-comments: the verdict ignores them, the output lists them
    code, out = same(A, A.replace('// add', '').replace('/* block */', '// new'), '--ignore-comments')
    assert code == 0 and 'comment removed 1x  OLD a.cpp:7  // add' in out and 'comment removed 1x  OLD a.cpp:5  /* block */' in out, out
    assert 'comment added 1x  NEW a.cpp:5  // new' in out and 'comments not compared' in out
    assert same(A, A.replace('counter > 10', 'counter >= 10'), '--ignore-comments')[0] == 1
    # --removed-comments-match
    gone = A.replace('// add', '').replace('// file static', '')
    assert same(A, gone, '--ignore-comments', '--removed-comments-match', '^// (add|file)')[0] == 0
    assert same(A, gone, '--ignore-comments', '--removed-comments-match', 'add$', '--removed-comments-match', 'static')[0] == 0
    code, out = same(A, gone, '--ignore-comments', '--removed-comments-match', '^// add')
    assert code == 1 and '// file static   <-- not allowed' in out and out.count('not allowed') == 1, out
    code, out = same(A, A.replace('// add', '// other'), '--ignore-comments', '--removed-comments-match', 'add')
    assert code == 1 and 'comment added 1x  NEW a.cpp:7  // other   <-- not allowed' in out, out
    assert same(A, gone, '--removed-comments-match', 'x')[0] == 2                        # needs --ignore-comments
    assert same(A, gone, '--ignore-comments', '--removed-comments-match', '(')[0] == 2   # bad regex
    # ">>" is never "> >"
    code, out = same('v<w<int> > x;', 'v<w<int>> x;')
    assert code == 1 and 'other token boundaries' in out, out
    assert same('a = b >> c;', 'a = b > > c;')[0] == 1 and same('v<w<int>> x;', 'v<w<int>> x;')[0] == 0
    # token boundaries, strings, numbers
    assert same('a = b + +c;', 'a = b ++c;')[0] == 1 and same('x = "a" "b";', 'x = "ab";')[0] == 1
    assert same('x = 1.0f;', 'x = 1.0F;')[0] == 1 and same('x = 0x10;', 'x = 16;')[0] == 1
    assert same('#define F(x) x\n', '#define F (x) x\n')[0] == 1
    assert same('#define A a+b\n', '#define A a + b\n')[0] == 1
    assert same('#if A==1\n#endif\n', '#  if A == 1\n#  endif\n')[0] == 0
    # stripping the blank after a backslash at the end of a // comment swallows the next line
    code, out = same('// see C:\\dir\\ \nint x;\n', '// see C:\\dir\\\nint x;\n')
    assert code == 1 and 'CANNOT JUDGE' in out, out
    assert same('// a \\\nb\nint x;', '// a b\nint x;')[0] == 0                         # the same comment
    assert same('int x; // a \\\nint y;\n', 'int x; // a\nint y;\n')[0] == 1            # y is no longer swallowed
    # trees
    old = tree({'a.cpp': A, 'sub/b.h': 'int b;', 'notes.txt': 'x'})
    code, out = run('same', old, tree({'a.cpp': A, 'sub/b.h': 'int  b ;', 'notes.txt': 'x'}))
    assert code == 0 and 'other files (no C/C++ extension, not lexed): 1 byte-identical' in out, out
    code, out = run('same', old, tree({'a.cpp': A}))
    assert code == 1 and 'ONLY IN OLD: sub/b.h' in out, out
    code, out = run('same', old, tree({'a.cpp': A, 'sub/b.h': 'int b;', 'sub/c.cpp': '', 'notes.txt': 'x'}))
    assert code == 1 and 'ONLY IN NEW: sub/c.cpp' in out, out
    assert run('same', old, tree({'a.cpp': A, 'sub/b.h': 'int c;'}))[0] == 1
    # two single files, whatever their names; a file against a directory is a usage error
    one, two = tree({'x.cpp': 'int a;'}), tree({'y.cpp': 'int  a;'})
    assert run('same', os.path.join(one, 'x.cpp'), os.path.join(two, 'y.cpp'))[0] == 0
    assert run('same', os.path.join(one, 'x.cpp'), two)[0] == 2
    assert run('same', one, os.path.join(two, 'missing'))[0] == 2 and run('same', one)[0] == 2
    # a file that cannot be lexed is never IDENTICAL, not even against itself
    code, out = same('int a = 1 @ 2;', 'int a = 1 @ 2;')
    assert code == 1 and out.count('CANNOT JUDGE') == 2, out


def test_hazards():
    line = 'int where() { return __LINE__; }\n'
    assert same(line, line)[0] == 0                                                  # the same bytes
    code, out = same(line, '\n' + line)
    assert code == 1 and 'CANNOT JUDGE __LINE__' in out and '--allow-hazard __LINE__' in out, out
    assert same(line, '\n' + line, '--allow-hazard', '__LINE__')[0] == 0
    mac = '#define STR(x) #x\nconst char *s = STR(a+b);\n'
    code, out = same(mac, mac.replace('*s', '* s'))
    assert code == 1 and 'CANNOT JUDGE STR' in out, out
    assert same(mac, mac.replace('*s', '* s'), '--allow-hazard', 'STR,other')[0] == 0
    assert same('void f() { assert(a+b); }', 'void f() { assert(a + b); }')[0] == 1
    assert same('#define V 1\nint x = V;', '#define V 1\nint  x = V;')[0] == 0        # object-like macros are fine
    plain = '#define ADD(a, b) ((a) + (b))\nint x = ADD(1,2);\n'                      # and so is one without "#"
    assert same(plain, plain.replace('1,2', '1, 2'))[0] == 0
    via = '#define STR(x) #x\n#define SHOW(v) Print(STR(v))\n#define ALIAS SHOW\nvoid f() { ALIAS(a+b); }\n'
    code, out = same(via, via.replace('a+b', 'a + b'))                                # reached through two macros
    assert code == 1 and 'CANNOT JUDGE ALIAS' in out, out
    app = '#define STR(x) #x\n#define APPLY(m, x) m(x)\nconst char *s = APPLY(STR, a+b);\n'
    code, out = same(app, app.replace('a+b', 'a + b'))                                # handed on without "("
    assert code == 1 and 'CANNOT JUDGE STR' in out, out
    prag = '#define STR(x) #x\n#pragma message(STR(a+b))\nint x;\n'                   # a #pragma has no blanks to compare
    code, out = same(prag, prag.replace('a+b', 'a + b'))
    assert code == 1 and 'CANNOT JUDGE STR' in out and 'in a #pragma' in out, out
    code, out = moves({'a.cpp': 'void f() { log(__FILE__); }\nint x;\n'}, {'a.cpp': 'int x;\n', 'b.cpp': 'void f() { log(__FILE__); }\n'})
    assert code == 1 and 'CANNOT JUDGE __FILE__' in out, out


M = {'main.cpp': '''// Main file.
#include "game.h"
#include <vector>
#define LIMIT 10
static int counter;
int Total = 0;
std::string Name;
int Seed = MakeSeed();
namespace util {
int Clamp(int v) { return v > LIMIT ? LIMIT : v; }
}
void Bump(int by) {
	counter += by; // add
	Total = util::Clamp(counter);
}
int Read() { return counter; }
void Reset() { Total = 0; }
void Greet() { Print(Name); }
'''}


def test_moves_identical():
    split = dict(M)
    split['main.cpp'] = M['main.cpp'].replace('void Reset() { Total = 0; }\nvoid Greet() { Print(Name); }\n', '')
    split['other.cpp'] = '#include "game.h"\n#include <vector>\nvoid Greet() { Print(Name); }\nvoid Reset() {\n\tTotal = 0;\n}\n'
    code, out = moves(M, split)
    assert code == 0, out
    assert 'includes and guards of other.cpp:\n  OLD: no such file\n  NEW: #include "game.h"; #include <vector>' in out, out
    assert 'main.cpp                       -> other.cpp                           2' in out, out
    assert 'moved between files: 2 chunks; in the same file: 8' in out and '  function                    5      5' in out, out
    # the order of chunks that do not depend on each other may change, and namespaces may be reopened
    again = dict(split)
    again['other.cpp'] = ('#pragma once\n#include "game.h"\n#include <vector>\nvoid Reset() { Total = 0; }\n'
                          'namespace util {\nint Clamp(int v) { return v > LIMIT ? LIMIT : v; }\n}\nvoid Greet() { Print(Name); }\n')
    again['main.cpp'] = split['main.cpp'].replace('namespace util {\nint Clamp(int v) { return v > LIMIT ? LIMIT : v; }\n}\n', '')
    code, out = moves(M, again)
    assert code == 1 and 'PROBLEM internal/macro [LIMIT]' in out and nprob(out) == 1, out   # LIMIT is a macro of main.cpp
    assert moves(M, again, '--allow', 'LIMIT')[0] == 0
    # "#pragma once" need not match; an include guard that appears or goes has a macro somebody has to look at
    h = {'g.h': '#ifndef G_H\n#define G_H\nstruct S { int x; };\nint f(int a);\n#endif\n'}
    h2 = {'g.h': '#pragma once\nstruct S { int x; };\n', 'f.h': '#ifndef F_H\n#define F_H\n#include "g.h"\nint f(int a);\n#endif\n'}
    code, out = moves(h, h2)
    assert code == 1 and 'OLD: #ifndef G_H; #define G_H; #endif' in out and nprob(out) == 2, out
    assert 'PROBLEM guard [G_H]: G_H is the include guard of g.h in OLD only' in out and 'PROBLEM guard [F_H]' in out, out
    assert moves(h, h2, '--allow', 'guard:G_H,guard:F_H')[0] == 0
    assert moves(h, {'g.h': h['g.h'].replace('struct S { int x; };\n', '#include "s.h"\n'), 's.h': '#pragma once\nstruct S { int x; };\n'})[0] == 0
    # single files
    one, two = tree({'x.cpp': 'int a;\nvoid f() {}\n'}), tree({'y.cpp': 'void f() {}\nint a;\n'})
    assert run('moves', os.path.join(one, 'x.cpp'), os.path.join(two, 'y.cpp'))[0] == 0


def test_moves_different():
    def changed(old, new, *opts):
        m = dict(M)
        assert old in m['main.cpp']
        m['main.cpp'] = m['main.cpp'].replace(old, new)
        return moves(M, m, *opts)
    code, out = changed('counter += by; // add\n\tTotal = util::Clamp(counter);', 'Total = util::Clamp(counter);\n\tcounter += by; // add')
    assert code == 1 and 'CHANGED function Bump (main.cpp:12) / NEW main.cpp:12' in out and 'OLD main.cpp:13' in out, out
    code, out = changed('int Total = 0;', 'int Total = 1;')
    assert code == 1 and 'CHANGED variable Total' in out and '--> 0 <--' in out and '--> 1 <--' in out, out
    code, out = changed('void Reset() { Total = 0; }\n', '')
    assert code == 1 and 'ONLY IN OLD function Reset (main.cpp:17)' in out, out
    code, out = changed('void Reset()', 'void Extra() {}\nvoid Reset()')
    assert code == 1 and 'ONLY IN NEW function Extra (main.cpp:17)' in out, out
    assert changed('#define LIMIT 10', '#define LIMIT 11')[0] == 1
    assert changed('void Reset() { Total = 0; }', 'void Reset() { Total = 0; }\nvoid Reset() { Total = 0; }')[0] == 1   # multiset
    # comments are a multiset over the tree
    code, out = changed('// add', '// plus')
    assert code == 1 and 'comment removed in the tree 1x  OLD main.cpp:13  // add' in out and 'comment added in the tree' in out, out
    assert changed('// add', '// plus', '--ignore-comments')[0] == 0
    assert changed('// add', '', '--ignore-comments', '--removed-comments-match', 'add')[0] == 0
    assert changed('// add', '', '--ignore-comments', '--removed-comments-match', 'zzz')[0] == 1
    assert changed('counter += by; // add', '// add\n\tcounter += by;')[0] == 0        # a comment may move
    # a chunk that cannot be classified is never IDENTICAL
    code, out = moves({'a.cpp': 'int x;\n}\n'}, {'a.cpp': 'int x;\n}\n'})
    assert code == 1 and out.count('CANNOT CLASSIFY') == 2, out


def test_moves_problem_internal():
    old = {'a.cpp': 'static int hits;\nstatic void note() { hits++; }\nvoid A() { note(); }\nvoid B() { g(); }\nvoid C(int hits) { g(hits); }\n',
           'b.cpp': 'void D() { g(); }\nvoid E() { hits = 0; }\n'}
    def move(*names, to='b.cpp', src=old):
        """Moves the named functions (whole lines) of a.cpp to the end of another file."""
        new = dict(src)
        for n in names:
            (line,) = [x for x in new['a.cpp'].splitlines(True) if x.split('(')[0].split(';')[0].split()[-1] == n]
            new['a.cpp'] = new['a.cpp'].replace(line, '')
            new[to] = new.get(to, '') + line
        return new
    assert moves(old, move('B'))[0] == 0                                          # does not use the static
    assert moves(old, move('C'))[0] == 0                                          # "hits" is its parameter
    code, out = moves(old, move('note'))                                          # a user leaves
    assert code == 1 and 'PROBLEM internal/macro [hits]' in out and 'PROBLEM internal/macro [note]' in out, out
    assert 'function note (a.cpp:2) mentions hits; it was after it (the variable hits (a.cpp:1)), now it is in another file (b.cpp:3)' in out, out
    assert '--allow NAME' in out and nprob(out) == 2
    assert moves(old, move('note'), '--allow', 'hits')[0] == 1 and moves(old, move('note'), '--allow', 'hits,note')[0] == 0
    code, out = moves(old, move('hits'))                                          # the static leaves its users
    assert code == 1 and 'PROBLEM internal/macro [hits] 2 cases' in out, out      # note() lost it, E() in b.cpp gained it
    assert 'function E (b.cpp:2) mentions hits; it was in another file' in out and 'now it is before it' in out, out
    code, out = moves(old, move('A'))                                             # user of a static function
    assert code == 1 and 'PROBLEM internal/macro [note]' in out and nprob(out) == 1, out
    assert moves(old, move('hits', 'note', 'A', to='c.cpp'))[0] == 0              # all together, to a new file
    code, out = moves(old, move('hits', 'note', 'A'))                             # all together, but b.cpp mentions hits
    assert code == 1 and 'PROBLEM internal/macro [hits]' in out and 'function E (b.cpp:2)' in out and nprob(out) == 1, out
    # a user that now stands before the definition
    code, out = moves({'a.cpp': 'static int k;\nint R() { return k; }\n'}, {'a.cpp': 'int R() { return k; }\nstatic int k;\n'})
    assert code == 1 and 'it was after it' in out and 'now it is before it' in out, out
    # anonymous namespace and const are internal too
    old = {'a.cpp': 'namespace { int secret; }\nconst int Size = 4;\nint Get() { return secret; }\nint Area() { return Size * Size; }\nint Other() { return 0; }\n'}
    code, out = moves(old, move('Get', src=old))
    assert code == 1 and 'PROBLEM internal/macro [secret]' in out, out
    code, out = moves(old, move('Area', src=old))
    assert code == 1 and 'PROBLEM internal/macro [Size]' in out, out
    assert moves(old, move('Other', src=old))[0] == 0
    # two files with the same static: whichever way the equal definitions are paired, a merge is reported
    two = {'a.cpp': 'static int n;\nvoid fa() { n = 1; }\n', 'b.cpp': 'static int n;\nvoid fb() { n = 2; }\n'}
    assert moves(two, {'c.cpp': 'static int n;\nvoid fb() { n = 2; }\n', 'd.cpp': 'static int n;\nvoid fa() { n = 1; }\n'})[0] == 0
    code, out = moves(two, {'c.cpp': 'static int n;\nvoid fa() { n = 1; }\nvoid fb() { n = 2; }\n', 'd.cpp': 'static int n;\n'})
    assert code == 1 and 'PROBLEM internal/macro [n]' in out, out


def test_moves_problem_macro():
    old = {'a.cpp': 'int limit() { return MAXV; }\n#define MAXV 5\nint top() { return MAXV; }\nint p() { return s.MAXV; }\nint q() { return 0; }\n',
           'b.cpp': 'int r() { return 0; }\n'}
    def new(a, b=old['b.cpp']):
        return {'a.cpp': a, 'b.cpp': b}
    lines = old['a.cpp'].splitlines(True)
    assert moves(old, new(''.join(lines[:4]), old['b.cpp'] + lines[4]))[0] == 0          # q() does not mention it
    code, out = moves(old, new(''.join(lines[:2] + lines[3:]), old['b.cpp'] + lines[2]))  # top() leaves the macro
    assert code == 1 and 'PROBLEM internal/macro [MAXV]' in out and 'function top' in out, out
    code, out = moves(old, new(''.join(lines[:3] + lines[4:]), old['b.cpp'] + lines[3]))  # even ".MAXV" is a mention
    assert code == 1 and 'function p' in out, out
    code, out = moves(old, new(''.join([lines[1], lines[0]] + lines[2:])))               # limit() now after the #define
    assert code == 1 and 'function limit (a.cpp:1) mentions MAXV; it was before it' in out and 'now it is after it' in out, out
    code, out = moves(old, new(''.join([lines[0]] + lines[2:] + [lines[1]])))            # users now before the #define
    assert code == 1 and 'PROBLEM internal/macro [MAXV] 2 cases' in out, out
    assert moves(old, new(''.join([lines[0]] + lines[2:] + [lines[1]])), '--allow', 'MAXV')[0] == 0
    # #undef, and a macro defined inside a function body
    u = {'a.cpp': '#define T 1\nint a = T;\n#undef T\nint T = 2;\n'}
    code, out = moves(u, {'a.cpp': '#define T 1\n#undef T\nint a = T;\nint T = 2;\n'})
    assert code == 1 and 'PROBLEM internal/macro [T]' in out, out
    d = {'a.cpp': 'void f() {\n#define INNER 1\n}\nint g() { return INNER; }\n'}
    code, out = moves(d, {'a.cpp': 'int g() { return INNER; }\nvoid f() {\n#define INNER 1\n}\n'})
    assert code == 1 and 'PROBLEM internal/macro [INNER]' in out, out


def test_moves_problem_init_order():
    old = {'a.cpp': 'int base = 2;\nint first = Compute();\nstd::string name;\nint second = first + 1;\nfloat plain = 1.5f;\nvoid f() {}\n',
           'b.cpp': 'int other;\n'}
    lines = old['a.cpp'].splitlines(True)
    def new(a, b=old['b.cpp']):
        return {'a.cpp': a, 'b.cpp': b}
    assert moves(old, new(''.join(lines[:4] + [lines[5], lines[4]])))[0] == 0             # literal ones may go anywhere
    assert moves(old, new(''.join(lines[1:4] + lines[5:]), old['b.cpp'] + lines[0] + lines[4]))[0] == 0
    code, out = moves(old, new(''.join(lines[:3] + lines[4:]), old['b.cpp'] + lines[3]))  # "second" moves away
    assert code == 1 and 'PROBLEM init-order [second] 2 cases' in out and 'non-literal initialiser, moved to b.cpp:2' in out, out
    assert 'is now initialised before variable first (a.cpp:2)' in out, out
    assert moves(old, new(''.join(lines[:3] + lines[4:]), old['b.cpp'] + lines[3]), '--allow', 'second')[0] == 0
    code, out = moves(old, new(''.join([lines[0], lines[3], lines[1], lines[2]] + lines[4:])))   # swapped in the file
    assert code == 1 and 'PROBLEM init-order [second]' in out and 'is now initialised before variable first' in out, out
    assert nprob(out) == 1
    code, out = moves(old, new(''.join(lines[:1] + lines[2:]), old['b.cpp'] + lines[1]))  # "first" moves: second loses it
    assert code == 1 and 'PROBLEM init-order [first]' in out and 'PROBLEM init-order [second]' in out, out
    # class type without a non-literal initialiser: reported per type, accepted by type or by name
    code, out = moves(old, new(''.join(lines[:2] + lines[3:]), old['b.cpp'] + lines[2]))
    assert code == 1 and 'PROBLEM init-order [std::string]' in out and 'class type std::string, moved to b.cpp:2' in out, out
    assert 'PROBLEM init-order [second]' in out and nprob(out) == 2             # second followed name
    for allow in ('std::string,second', 'name,second'):
        assert moves(old, new(''.join(lines[:2] + lines[3:]), old['b.cpp'] + lines[2]), '--allow', allow)[0] == 0
    assert moves(old, new(''.join(lines[:2] + lines[3:]), old['b.cpp'] + lines[2]), '--allow', 'std::string')[0] == 1
    two = {'a.cpp': 'std::string a;\nbbArray<int> b;\nint z;\n'}
    code, out = moves(two, {'a.cpp': 'bbArray<int> b;\nint z;\nstd::string a;\n'})
    assert code == 1 and 'PROBLEM init-order [bbArray]' in out and 'is now initialised before variable a' in out, out
    assert moves(two, {'a.cpp': 'bbArray<int> b;\nint z;\nstd::string a;\n'}, '--allow', 'bbArray')[0] == 0
    assert moves(two, {'a.cpp': 'int z;\nstd::string a;\nbbArray<int> b;\n'})[0] == 0
    # a renamed file moves everything in it
    code, out = moves({'a.cpp': 'int v = Make();\n'}, {'z.cpp': 'int v = Make();\n'})
    assert code == 1 and 'moved to z.cpp:1' in out, out


def test_moves_problem_scope():
    old = {'a.cpp': 'int inside(int x) { return x; }\nint y;\n'}
    code, out = moves(old, {'a.cpp': 'namespace ns {\nint inside(int x) { return x; }\n}\nint y;\n'})
    assert code == 1 and 'PROBLEM scope [inside]' in out and 'inside [no block] in OLD and inside [ns] in NEW (a.cpp:2)' in out, out
    assert 'ONLY IN' not in out and nprob(out) == 1
    assert moves(old, {'a.cpp': 'namespace ns {\nint inside(int x) { return x; }\n}\nint y;\n'}, '--allow', 'inside')[0] == 0
    code, out = moves({'a.cpp': 'namespace { int h; }\n'}, {'a.cpp': 'int h;\n'})
    assert code == 1 and 'inside [<anon>] in OLD and inside [no block] in NEW' in out, out
    code, out = moves({'a.cpp': 'extern "C" { void c(void); }\n'}, {'a.cpp': 'void c(void);\n'})
    assert code == 1 and 'PROBLEM scope [c]' in out, out
    assert moves({'a.cpp': 'namespace a { namespace b { int v; } }\n'}, {'a.cpp': 'namespace a::b { int v; }\n'})[0] == 0
    assert moves({'a.cpp': 'namespace a { int v; }\n'}, {'a.cpp': 'inline namespace a { int v; }\n'})[0] == 1
    # inside a conditional block on one side only: never accepted
    cond = {'a.cpp': '#ifdef DEBUG\nint inside(int x) { return x; }\n#endif\nint y;\n'}
    for o, n in ((old, cond), (cond, old)):
        code, out = moves(o, n, '--allow', 'inside')
        assert code == 1 and 'PROBLEM scope' in out and '#ifdef DEBUG' in out and 'ONLY IN' in out, out
    assert moves(cond, cond)[0] == 0
    assert moves(cond, {'a.cpp': cond['a.cpp'].replace('return x', 'return -x')})[0] == 1   # the block is one chunk


def test_moves_problem_context():
    old = {'a.cpp': 'struct A { char c; int i; };\n#pragma pack(push, 1)\nstruct B { char c; int i; };\n#pragma pack(pop)\nstruct C { int i; };\n'}
    lines = old['a.cpp'].splitlines(True)
    assert moves(old, old)[0] == 0
    code, out = moves(old, {'a.cpp': ''.join([lines[0], lines[1], lines[3], lines[2], lines[4]])})   # B leaves the packed region
    assert code == 1 and 'PROBLEM context [#pragma pack]' in out, out
    code, out = moves(old, {'a.cpp': ''.join(lines[:2] + lines[3:]), 'b.cpp': lines[2]})
    assert code == 1 and 'PROBLEM context [#pragma pack]' in out and 'type B' in out, out
    assert moves(old, {'a.cpp': ''.join(lines[:2] + lines[3:]), 'b.cpp': lines[2]}, '--allow', '#pragma pack')[0] == 0
    code, out = moves(old, {'a.cpp': ''.join(lines[1:]), 'b.cpp': lines[0]})                        # A was before both
    assert code == 0, out
    using = {'a.cpp': 'void f() { vector<int> v; }\nusing namespace std;\nvoid g() { vector<int> v; }\n'}
    code, out = moves(using, {'a.cpp': 'using namespace std;\nvoid f() { vector<int> v; }\nvoid g() { vector<int> v; }\n'})
    assert code == 1 and 'PROBLEM context [using namespace std]' in out, out
    cond = {'a.cpp': '#ifdef _MSC_VER\n#pragma warning(disable: 4100)\n#endif\nint a;\nint b;\n'}
    code, out = moves(cond, {'a.cpp': '#ifdef _MSC_VER\n#pragma warning(disable: 4100)\n#endif\nint a;\n', 'b.cpp': 'int b;\n'})
    assert code == 1 and 'PROBLEM context [#ifdef _MSC_VER]' in out, out
    assert moves(cond, {'a.cpp': '#ifdef _MSC_VER\n#pragma warning(disable: 4100)\n#endif\nint a;\n', 'b.cpp': 'int b;\n'},
                 '--allow', '#ifdef _MSC_VER')[0] == 0


def test_moves_problem_ambiguous():
    old = {'a.cpp': 'void Put(float v) { g(v); }\nvoid Use() { Put(1); }\nvoid Put(int v) { h(v); }\nvoid Late() { Put(2); }\nvoid None() { }\n'}
    lines = old['a.cpp'].splitlines(True)
    assert moves(old, {'a.cpp': ''.join([lines[4]] + lines[:4])})[0] == 0
    code, out = moves(old, {'a.cpp': ''.join([lines[0], lines[2], lines[1], lines[3], lines[4]])})   # Use() now sees Put(int)
    assert code == 1 and 'PROBLEM ambiguous [Put]' in out and 'function Use' in out, out
    code, out = moves(old, {'a.cpp': ''.join(lines[:3] + lines[4:]), 'b.cpp': lines[3]})             # Late() sees neither
    assert code == 1 and 'PROBLEM ambiguous [Put]' in out and 'function Late' in out, out
    assert moves(old, {'a.cpp': ''.join(lines[:3] + lines[4:]), 'b.cpp': lines[3]}, '--allow', 'Put')[0] == 0
    # one definition and its prototype are not an overload set
    plain = {'g.h': 'void Put(float v);\n', 'a.cpp': 'void Put(float v) { g(v); }\nvoid Use() { Put(1); }\n'}
    assert moves(plain, {'g.h': 'void Put(float v);\n', 'a.cpp': 'void Put(float v) { g(v); }\n', 'b.cpp': 'void Use() { Put(1); }\n'})[0] == 0
    types = {'a.cpp': 'struct Node { int a; };\nint fa(Node n) { return n.a; }\n', 'b.cpp': 'struct Node { float b; };\nint fb() { return 0; }\n'}
    code, out = moves(types, {'a.cpp': 'struct Node { int a; };\n', 'b.cpp': 'struct Node { float b; };\nint fb() { return 0; }\nint fa(Node n) { return n.a; }\n'})
    assert code == 1 and 'PROBLEM ambiguous [Node]' in out, out


F_OLD = {'a.cpp': '''#include "game.h"
int Total;
static int helper(int a) { return a + 1; }
void First() { Total = helper(1); } // one
void Second(int n, float f = 1.0f) {
	for (int i = 0; i < n; i++) Total += i;
}
namespace ui { void Draw() { First(); } }
void Over(int a) { }
void Over(float a) { }
#ifdef DEBUG
void Dump() { First(); }
#endif
''', 'b.h': 'struct S { int x; int get() { return x; } };\nvoid First();\n'}


def test_functions():
    def edit(old, new, file='a.cpp'):
        m = dict(F_OLD)
        assert old in m[file]
        m[file] = m[file].replace(old, new)
        return m
    code, out = run('functions', tree(F_OLD), tree(F_OLD))
    assert code == 0 and 'functions: 7 identical, 0 changed, 0 only in OLD, 0 only in NEW' in out, out
    # formatting, comments, moving to another file and declarations do not count
    moved = edit('void First() { Total = helper(1); } // one\n', '')
    moved['c.cpp'] = '// new file\nvoid First()\n{\n    Total = helper( 1 );\n}\n'
    moved['b.h'] = 'struct S { int x; int y; };\nvoid First();\nextern int Total;\n'
    code, out = run('functions', tree(F_OLD), tree(moved))
    assert code == 0 and 'other chunks, not part of the verdict: 3 unchanged, 1 only in OLD, 2 only in NEW' in out, out
    assert 'only in OLD: type S (b.h:1)' in out and 'only in NEW: extern_decl Total (b.h:3)' in out, out
    # one body changed
    body = edit('Total += i;', 'Total += 2 * i;')
    code, out = run('functions', tree(F_OLD), tree(body))
    assert code == 1 and 'CHANGED body: function Second (a.cpp:5) / NEW a.cpp:5' in out and out.count('CHANGED') == 1, out
    assert '7 identical' not in out and 'functions: 6 identical, 1 changed' in out and '--> 2 * <--' in out, out
    assert run('functions', tree(F_OLD), tree(body), '--expect-changed', 'Second')[0] == 0
    code, out = run('functions', tree(F_OLD), tree(body), '--expect-changed', 'Second,First')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: First' in out, out
    code, out = run('functions', tree(F_OLD), tree(body), '--expect-changed', 'First')
    assert code == 1 and 'CHANGED BUT NOT EXPECTED: Second' in out and 'EXPECTED TO CHANGE BUT DID NOT: First' in out, out
    code, out = run('functions', tree(F_OLD), tree(F_OLD), '--expect-changed', 'First')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: First' in out, out
    # the head: return type, specifiers
    head = edit('static int helper(int a)', 'static long helper(int a)')
    code, out = run('functions', tree(F_OLD), tree(head))
    assert code == 1 and 'CHANGED head: function helper' in out, out
    both = edit('void First() { Total = helper(1); }', 'int First() { return helper(1); }')
    assert 'CHANGED head and body: function First' in run('functions', tree(F_OLD), tree(both))[1]
    # a changed parameter list is another function; so is another namespace
    code, out = run('functions', tree(F_OLD), tree(edit('float f = 1.0f', 'float f = 2.0f')), '--expect-changed', 'Second')
    assert code == 1 and 'ONLY IN OLD: function Second' in out and 'ONLY IN NEW: function Second' in out, out
    code, out = run('functions', tree(F_OLD), tree(edit('namespace ui {', 'namespace gui {')))
    assert code == 1 and 'ONLY IN OLD: function Draw' in out, out
    # overloads are told apart by their parameters; --expect-changed has to say which one
    over = edit('void Over(float a) { }', 'void Over(float a) { a = 0; }')
    code, out = run('functions', tree(F_OLD), tree(over), '--expect-changed', 'Over(float a)')
    assert code == 0 and out.count('CHANGED') == 1 and 'a.cpp:10' in out, out
    code, out = run('functions', tree(F_OLD), tree(over), '--expect-changed', 'Over')
    assert code == 1 and 'EXPECTED TO CHANGE, BUT WHICH ONE: Over names 2 functions' in out, out
    assert 'a.cpp:Over(int a), a.cpp:Over(float a)' in out, out
    code, out = run('functions', tree(F_OLD), tree(over), '--expect-changed', 'Over(int a)')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: Over(int a)' in out and 'CHANGED BUT NOT EXPECTED: Over' in out, out
    # added, removed, inside a conditional block, qualified names
    code, out = run('functions', tree(F_OLD), tree(edit('void Over(int a) { }\n', '')))
    assert code == 1 and 'ONLY IN OLD: function Over (a.cpp:9) (int a)' in out, out
    assert run('functions', tree(F_OLD), tree(edit('void Over(int a) { }', 'void Over(int a) { }\nvoid New() { }')))[0] == 1
    code, out = run('functions', tree(F_OLD), tree(edit('void Dump() { First(); }', 'void Dump() { }')))
    assert code == 1 and 'CHANGED body: function Dump' in out, out
    code, out = run('functions', tree(F_OLD), tree(edit('void Draw() { First(); }', 'void Draw() { }')), '--expect-changed', 'Draw')
    assert code == 0, out
    # a member function defined in its class is part of the class chunk: listed, not in the verdict
    code, out = run('functions', tree(F_OLD), tree(edit('return x;', 'return -x;', 'b.h')))
    assert code == 0 and 'only in OLD: type S (b.h:1)' in out and 'only in NEW: type S (b.h:1)' in out, out
    assert run('functions', tree({'a.cpp': 'void f() {\n}\n}\n'}), tree({'a.cpp': 'void f() {\n}\n}\n'}))[0] == 1


R_OLD = {'a.cpp': '''#include "Timer.h"
#define TIMER_MAX(Timer) ((Timer) + Limit)
int Timer = 0; // the Timer
struct Obj { int Timer; int size; };
void Tick(Obj *o, Obj &r) {
	Timer++;
	o->Timer = r.Timer + Timer;
	Log("Timer", 'T');
	o -> /* gap */ Timer = TIMER_MAX(Limit);
}
''', 'b.h': 'extern int Timer;\n#define Limit 100\n#ifdef Limit\n#endif\n'}
R_NEW = {'a.cpp': '''#include "Timer.h"
#define TIMER_MAX(GameTimer) ((GameTimer) + MaxValue)
int GameTimer = 0; // the Timer
struct Obj { int ticks; int size; };
void Tick(Obj *o, Obj &r) {
	GameTimer++;
	o->ticks = r.ticks + GameTimer;
	Log("Timer", 'T');
	o -> /* gap */ ticks = TIMER_MAX(MaxValue);
}
''', 'b.h': 'extern int GameTimer;\n#define MaxValue 100\n#ifdef MaxValue\n#endif\n'}
R_MAP = '''# renames of step 12
field Timer ticks       # o->Timer, and its declaration in struct Obj
nonfield Timer GameTimer
Limit MaxValue
'''


def mapfile(text):
    return os.path.join(tree({'map.txt': text}), 'map.txt')


def test_rename_check():
    code, out = run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(R_NEW))
    assert code == 0 and '     4  field Timer ticks' in out and '     6  nonfield Timer GameTimer' in out, out
    assert '     4  Limit MaxValue' in out and '14 renamed tokens' in out
    # a reformat on top is fine, a missed or wrong rename is not
    fmt = dict(R_NEW)
    fmt['a.cpp'] = R_NEW['a.cpp'].replace('GameTimer++;', 'GameTimer ++ ;').replace('\n', '\r\n')
    assert run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(fmt))[0] == 0
    for old, new in [('GameTimer++', 'Timer++'), ('r.ticks', 'r.Timer'), ('r.ticks', 'r.GameTimer'), ('"Timer"', '"GameTimer"'),
                     ('"Timer.h"', '"GameTimer.h"'), ('// the Timer', '// the GameTimer'), ("'T'", "'G'"),
                     ('TIMER_MAX(MaxValue)', 'TIMER_MAX(Limit)'), ('((GameTimer) + MaxValue)', '((GameTimer) + Limit)'),
                     ('int size', 'int Size')]:
        bad = dict(R_NEW)
        assert old in bad['a.cpp']
        bad['a.cpp'] = bad['a.cpp'].replace(old, new)
        code, out = run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(bad))
        assert code == 1 and 'DIFFERENT a.cpp' in out, (old, out)
    assert run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(R_OLD))[0] == 1
    cm = dict(R_NEW)
    cm['a.cpp'] = R_NEW['a.cpp'].replace('// the Timer', '// the timer')
    assert run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(cm))[0] == 1
    assert run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(cm), '--ignore-comments')[0] == 0
    gone = dict(R_NEW)
    del gone['b.h']
    assert run('rename-check', mapfile(R_MAP), tree(R_OLD), tree(gone))[0] == 1
    # an empty map of renames that match nothing proves plain identity
    assert run('rename-check', mapfile('Nothing Else\n'), tree(R_OLD), tree(R_OLD))[0] == 0
    # swaps and chains are applied at once
    assert run('rename-check', mapfile('a b\nb a\n'), tree({'x.cpp': 'int a = b.a;'}), tree({'x.cpp': 'int b = a.b;'}))[0] == 0
    assert run('rename-check', mapfile('a b\nb c\n'), tree({'x.cpp': 'int a = b;'}), tree({'x.cpp': 'int b = c;'}))[0] == 0


def test_map_refused():
    def refused(map_text, files, *opts, expect=None):
        code, out = run('rename-check', mapfile(map_text), tree(files), tree(files), *opts)
        assert code == 1 and 'MAP REFUSED' in out and 'the map is refused' in out, out
        assert expect is None or expect in out, out
        return out
    src = {'x.cpp': 'int a, b, taken;\nstruct S { int field; };\nvoid f(S s) { s.field = a; s.other = b; }\n'}
    out = refused('a taken\n', src, expect='taken is the new name of a but already occurs 1 time (x.cpp:1)')
    assert '--allow-existing taken' in out
    refused('member field other\n', src, expect='x.cpp:3')                          # .other exists
    refused('member field taken\n', src, expect='x.cpp:1')                          # any context counts
    refused('nonmember a other\n', src, expect='x.cpp:3')
    refused('a x\nb x\n', src, expect='lines 1 and 2: a and b would both become x')
    refused('member field x\nnonmember a y\nb x\n', src, expect='field and b would both become x')
    refused('a x\na y\n', src, expect='two rules for a in the same context')
    refused('a x\nmember a y\n', src, expect='two rules for a in the same context')
    refused('a a\n', src, expect='renames a name to itself')
    refused('a int\n', src, expect="'int' is not an identifier that can be renamed")
    refused('for x\n', src)
    refused('a 9x\n', src)
    refused('a b\n', src, expect='b is the new name of a')                          # b is not renamed away
    # accepted: a human has checked it; separate contexts; a target that is renamed away itself
    code, out = run('rename-check', mapfile('a taken\n'), tree(src), tree(src), '--allow-existing', 'taken')
    assert code == 1 and 'MAP REFUSED' not in out, out                              # checked, then compared
    refused('field field x\nnonfield a x\n', src, expect='lines 1 and 2: field and a would both become x')
    assert 'MAP REFUSED' not in run('rename-check', mapfile('a b\nb a\n'), tree(src), tree(src))[1]
    # a directive counts as a place where the target occurs
    refused('a GUARD\n', {'x.cpp': '#ifdef GUARD\n#endif\nint a;\n'}, expect='x.cpp:1')
    # bad map files are usage errors
    for text in ['a\n', 'a b c\n', 'member a\n', 'weird a b\n', '# only a comment\n', '']:
        assert run('rename-check', mapfile(text), tree(src), tree(src))[0] == 2, text
    assert run('rename-check', os.path.join(TMP, 'no-such-map'), tree(src), tree(src))[0] == 2
    # token pasting: a name the map cannot see
    paste = {'x.cpp': '#define GLUE(p) p##_count\nint a;\n'}
    code, out = run('rename-check', mapfile('a z\n'), tree(paste), tree({'x.cpp': '#define GLUE(p) p##_count\nint z;\n'}))
    assert code == 1 and 'CANNOT JUDGE ##' in out, out
    assert run('rename-check', mapfile('a z\n'), tree(paste), tree({'x.cpp': '#define GLUE(p) p##_count\nint z;\n'}),
               '--allow-hazard', '##')[0] == 0


def test_rename():
    files = {'a.cpp': b'\xef\xbb\xbf' + R_OLD['a.cpp'].replace('\n', '\r\n').encode() + b'// caf\xc3\xa9 \xff Timer\r\n',
             'b.h': R_OLD['b.h'].encode(), 'sub/c.cpp': b'int unrelated;   \n\n', 'notes.txt': b'Timer Limit'}
    root = tree(files)
    code, out = run('rename', mapfile(R_MAP), root)
    assert code == 0 and '     4  field Timer ticks' in out and '     6  nonfield Timer GameTimer' in out, out
    assert '14 tokens in 2 files renamed, every other byte kept' in out
    def read(rel):
        with open(os.path.join(root, rel), 'rb') as f:
            return f.read()
    want = b'\xef\xbb\xbf' + R_NEW['a.cpp'].replace('\n', '\r\n').encode() + b'// caf\xc3\xa9 \xff Timer\r\n'
    assert read('a.cpp') == want, read('a.cpp')                                    # BOM, CRLF, odd bytes kept
    assert read('b.h') == R_NEW['b.h'].encode() and read('sub/c.cpp') == files['sub/c.cpp'] and read('notes.txt') == b'Timer Limit'
    assert run('rename-check', mapfile(R_MAP), tree(files), root)[0] == 0
    # applying it again: nothing left to rename... but the targets now exist, so the map is refused
    code, out = run('rename', mapfile(R_MAP), root)
    assert code == 1 and 'MAP REFUSED' in out and read('a.cpp') == want
    # a refused map changes nothing; files and directories can be mixed
    root = tree({'x.cpp': 'int a, taken;\n', 'y.cpp': 'int a;\n'})
    code, out = run('rename', mapfile('a taken\n'), os.path.join(root, 'y.cpp'), os.path.join(root, 'x.cpp'))
    assert code == 1 and 'MAP REFUSED' in out
    with open(os.path.join(root, 'y.cpp')) as f:
        assert f.read() == 'int a;\n'
    assert run('rename', mapfile('a taken\n'), os.path.join(root, 'y.cpp'))[0] == 0   # x.cpp is not looked at
    with open(os.path.join(root, 'y.cpp')) as f:
        assert f.read() == 'int taken;\n'
    # a spliced identifier, an identifier in a spliced directive
    root = tree({'s.cpp': 'int lo\\\nng_name = 1;\n#define M(x) \\\n  long_name + x\n'})
    assert run('rename', mapfile('long_name n\n'), root)[0] == 0
    with open(os.path.join(root, 's.cpp')) as f:
        assert f.read() == 'int n = 1;\n#define M(x) \\\n  n + x\n'
    # a file that cannot be lexed stops everything
    root = tree({'x.cpp': 'int a;\n', 'bad.cpp': 'int q = 1 @ 2;\n'})
    code, out = run('rename', mapfile('a z\n'), root)
    assert code == 1 and 'CANNOT JUDGE' in out
    with open(os.path.join(root, 'x.cpp')) as f:
        assert f.read() == 'int a;\n'


def test_chunks_command_and_errors():
    code, out = run('chunks', tree({'a.cpp': A, 'g.h': '#ifndef G\n#define G\nint x;\n#endif\n'}), '--list')
    assert code == 0 and 'a.cpp:3 variable counter [internal]' in out and 'function                2' in out, out
    assert out.strip().endswith('TOKDIFF: CHUNKS 9 in 2 files, 0 unclassified or unjudged'), out
    code, out = run('chunks', tree({'a.cpp': 'int x;\n}\n'}))
    assert code == 1 and 'UNCLASSIFIED a.cpp:2' in out, out
    assert run('nonsense')[0] == 2 and run()[0] == 2 and run('same', 'only-one')[0] == 2
    code, out = run('same', os.path.join(TMP, 'nope'), os.path.join(TMP, 'nope2'))
    assert code == 2 and out.strip().splitlines()[-1].startswith('TOKDIFF: ERROR'), out


# ============================================================================== regressions (tester findings)

def test_fix_literal_suffix_chars():
    # "$" and bytes >= 0x80 continue a pp-number and are the suffix of a literal, as they are identifier characters
    assert texts('1_k$ "x"_s$ \'a\'$x 1$') == ['1_k$', '"x"_s$', "'a'$x", '1$']
    assert texts('1_k $ "x"_s $') == ['1_k', '$', '"x"_s', '$']
    for src in (b'1\xc3\xa9', b'"a"\xc3\xa9', b"'a'\xc3\xa9"):
        assert len(lx(src)[0]) == 1 and len(lx(src.replace(b'\xc3', b' \xc3'))[0]) == 2, src
    assert same('int a = 1_k $;', 'int a = 1_k$;')[0] == 1 and same('p = "x"_s $;', 'p = "x"_s$;')[0] == 1


def test_fix_splice_in_number():
    spliced = b'double d = 1e' + bytes([92, 10]) + b'+1;\n'
    assert [t.text for t in lx(spliced)[0]][3] == '1e+1'
    assert any('line splice inside the number 1e+1' in m for m in issues(spliced)), issues(spliced)
    assert not issues(b'int lo' + bytes([92, 10]) + b'ng = 1;') and not issues(b'x = 1 +' + bytes([92, 10]) + b'2;')
    code, out = run('same', tree({'a.cpp': spliced}), tree({'a.cpp': b'double d = 1e+1;\n'}))
    assert code == 1 and 'CANNOT JUDGE OLD a.cpp:1' in out, out


def test_fix_quote_in_directive():
    # MSVC takes the rest of the line after a quote without partner as a literal: "/*" there opens no comment
    src = "#if 0\n#error it's /* not a comment for the compiler\n#endif\nconstexpr int f() { return %d; }\n#if 0\n/* */\n#endif\n"
    toks, iss = lx(src % 1)
    assert [m for _, _, m in iss] == ['quote without partner in a directive: a literal without end, the rest of the line is not lexed']
    assert [t.text for t in toks if t.kind == IDENT] == ['constexpr', 'int', 'f', 'return']
    assert [t.kind for t in toks].count(COMMENT) == 1
    for cmd, opts in (('functions', ()), ('same', ('--ignore-comments',)), ('moves', ('--ignore-comments',))):
        code, out = run(cmd, tree({'a.cpp': src % 1}), tree({'a.cpp': src % 2}), *opts)
        assert code == 1 and 'CANNOT JUDGE' in out and ('CHANGED' in out or 'DIFFERENT a.cpp' in out), out
    # outside a directive the rest of the line is one token as well
    toks, iss = lx("int a = 'x /* y\nint b;")
    assert [t.text for t in toks] == ['int', 'a', '=', "'x /* y", 'int', 'b', ';'] and toks[3].kind == OTHER and len(iss) == 1


def test_fix_raw_string_with_directive_line():
    # in a skipped block MSVC knows no raw strings: a line of the string that starts with "#" is a directive there
    src = 'const char *notes = R"(\n#endif\nconstexpr int f() { return %d; }\n#if 0\n)";\n'
    assert any('raw string with a line that starts with "#"' in m for m in issues(src % 1)), issues(src % 1)
    code, out = run('functions', tree({'a.cpp': '#if 0\n' + src % 1 + '#endif\n'}), tree({'a.cpp': '#if 0\n' + src % 2 + '#endif\n'}))
    assert code == 1 and 'CANNOT JUDGE' in out, out
    assert not issues('auto s = R"(a\n b # c\n)";') and not issues('auto s = R"(#x)";')


def test_fix_pragma_with_header_names():
    assert same('#pragma include_alias(<a.h>, <b.h>)\n', '#pragma include_alias(<a .h>, <b.h>)\n')[0] == 1
    assert same('#pragma include_alias(<a.h>, <b.h>)\n', '#pragma include_alias(<a.h>, <b.h>)\n')[0] == 0
    assert same('#pragma warning(disable: 4100)\n', '#pragma warning(disable : 4100)\n')[0] == 0


def test_fix_other_files_and_empty_trees():
    src = {'a.cpp': '#include "table.inc"\nint a;\n', 'table.inc': '1, 2, 3\n'}
    assert run('same', tree(src), tree(src))[0] == 0
    code, out = run('same', tree(src), tree(dict(src, **{'table.inc': '1, 2, 4\n'})))
    assert code == 1 and 'DIFFERENT table.inc: not a C/C++ file for the tool, compared byte for byte' in out, out
    code, out = run('moves', tree(src), tree(dict(src, **{'extra.tpp': 'int x;\n'})))
    assert code == 1 and 'ONLY IN NEW: extra.tpp (not a C/C++ file)' in out, out
    code, out = run('functions', tree(src), tree(dict(src, **{'.git/x.cpp': 'int hidden;'})))
    assert code == 0 and 'skipped in NEW: .git/' in out, out
    # nothing to compare is no proof
    for cmd in ('same', 'moves', 'functions'):
        code, out = run(cmd, tree({}), tree({'readme.txt': 'x'}))
        assert code == 2 and 'TOKDIFF: ERROR no C/C++ file' in out, out
    assert run('rename', mapfile('a b\n'), tree({'readme.txt': 'a'}))[0] == 2


def test_fix_pragma_once_before_guard():
    guarded = '#ifndef GAME_H\n#define GAME_H\nint a;\nint f();\n#endif\n'
    assert [c.kind for c in chunks('#pragma once\n' + guarded)] == ['pragma_once', 'guard', 'guard', 'variable', 'prototype', 'guard']
    assert moves({'game.h': guarded}, {'game.h': '#pragma once\n' + guarded})[0] == 0
    code, out = moves({'game.h': guarded}, {'game.h': '#pragma once\nint a;\nint f();\n'})
    assert code == 1 and 'PROBLEM guard [GAME_H]' in out and nprob(out) == 1, out   # the macro went: was it only a guard?
    assert moves({'game.h': guarded}, {'game.h': '#pragma once\nint a;\nint f();\n'}, '--allow', 'guard:GAME_H')[0] == 0
    assert [c.kind for c in chunks('int z;\n' + guarded)] == ['variable', 'conditional']      # code before it: no guard


def test_fix_define_parameter_blanks():
    assert same('#define ADD(a,b) ((a)+(b))\n', '#define ADD(a, b) ((a)+(b))\n')[0] == 0
    assert same('#define ADD( a , b ) x\n#define E() 1\n#define V(a,...) a\n', '#define ADD(a, b) x\n#define E( ) 1\n#define V(a, ...) a\n')[0] == 0
    assert same('#define ADD(a,b) ((a)+(b))\n', '#define ADD(a, b) ((a) + (b))\n')[0] == 1     # the body stays strict
    assert same('#define ADD(a,b) x\n', '#define ADD (a,b) x\n')[0] == 1 and same('#define ADD(a,b) x\n', '#define ADD(a,c) x\n')[0] == 1
    assert same('#define F(a)x\n', '#define F(a) x\n')[0] == 0 and same('#define F(a) -x\n', '#define F(a) - x\n')[0] == 1


def test_fix_rename_writes_all_or_nothing():
    root = tree({'a.cpp': 'int foo = 1;\n', 'b.cpp': 'extern int foo;\nint use() { return foo; }\n', 'c.cpp': 'int z = foo;\n'})
    locked = os.path.join(root, 'b.cpp')
    os.chmod(locked, stat.S_IREAD)
    try:
        code, out = run('rename', mapfile('foo bar\n'), root)
    finally:
        os.chmod(locked, stat.S_IREAD | stat.S_IWRITE)
    assert code == 2 and 'TOKDIFF: ERROR cannot write' in out and 'no file was changed' in out and 'Traceback' not in out, out
    assert sorted(os.listdir(root)) == ['a.cpp', 'b.cpp', 'c.cpp']
    with open(os.path.join(root, 'a.cpp')) as f:
        assert f.read() == 'int foo = 1;\n'
    assert run('rename', mapfile('foo bar\n'), root)[0] == 0 and sorted(os.listdir(root)) == ['a.cpp', 'b.cpp', 'c.cpp']
    with open(os.path.join(root, 'c.cpp')) as f:
        assert f.read() == 'int z = bar;\n'
    # a failure in the middle (a file held open by an editor) puts back what was already replaced
    real, calls = os.replace, []

    def flaky(src, dst):
        calls.append(dst)
        if len(calls) == 2:
            raise PermissionError('locked')
        real(src, dst)
    os.replace = flaky
    try:
        code, out = run('rename', mapfile('bar baz\n'), root)
    finally:
        os.replace = real
    assert code == 2 and len(calls) == 2 and 'cannot write (locked); no file was changed' in out, out
    assert sorted(os.listdir(root)) == ['a.cpp', 'b.cpp', 'c.cpp']
    for rel, text in (('a.cpp', 'int bar = 1;\n'), ('b.cpp', 'extern int bar;\nint use() { return bar; }\n'), ('c.cpp', 'int z = bar;\n')):
        with open(os.path.join(root, rel)) as f:
            assert f.read() == text, rel


def test_fix_deep_nesting_and_slow_quotes():
    for src in ('namespace n {\n' * 600 + 'int x;\n' + '}\n' * 600, '#if A\n' * 600 + 'int x;\n' + '#endif\n' * 600):
        (c,) = chunks(src)
        assert c.kind == 'unclassified' and c.note == 'blocks are nested too deeply for the chunker'
        code, out = run('chunks', tree({'a.cpp': src}))
        assert code == 1 and 'UNCLASSIFIED a.cpp:1' in out, out[-300:]
    assert [c.kind for c in chunks('namespace n {\n' * 100 + 'int x;\n' + '}\n' * 100)] == ['variable']
    start = time.time()
    toks, iss = lx((b"'" + bytes([92])) * 30000 + b"'\nint x;\n")   # one line of quotes that never close: linear time
    assert time.time() - start < 20 and len(iss) == 1 and [t.text for t in toks[-3:]] == ['int', 'x', ';'] and len(toks) == 4
    start = time.time()
    assert lx(b'R"x( ' * 20000)[1] and time.time() - start < 20  # raw strings that never close


def test_fix_chunk_declarators():
    def one(src):
        (c,) = chunks(src)
        return c
    # every declarator is a name; "static" covers all of them
    for src, names in [('static V x(1), y(2);', ['x', 'y']), ('static Foo p(1), q{2};', ['p', 'q']),
                       ('static struct Foo arr[] { {1}, {2} };', ['arr']), ('static auto [lo, hi] = range();', ['lo', 'hi']),
                       ('static int (__stdcall *cb)(int);', ['cb']), ('static union { int bits; float value; };', ['bits', 'value'])]:
        c = one(src)
        assert c.names == names and c.internal and c.kind in ('variable', 'type'), (src, c.kind, c.names)
    c = one('static int f1(), g1();')
    assert (c.kind, c.names, c.internal) == ('prototype', ['f1', 'g1'], True)
    c = one('static int (*pick())(int) { return one; }')
    assert (c.kind, c.name, c.internal) == ('function', 'pick', True) and c.tokens[c.body[0]].text == '{'
    assert (one('static int (*pick())(int);').kind, one('static int (*pick())(int);').names) == ('prototype', ['pick'])
    assert one('struct Foo x {1};').kind == 'variable' and one('struct Foo { int v; };').kind == 'type'
    # free operator functions have a name
    c = one('static bool operator<(const P &a, const P &b) { return a.x < b.x; }')
    assert (c.kind, c.names, c.internal) == ('function', ['operator<'], True)
    assert one('bool operator==(const A &a, const A &b);').names == ['operator=='] and one('bool S::operator==(S o) { return 1; }').names == []
    # a const object is internal however it is initialised
    assert one('const int kMax(5);').internal and one('const std::string kName("alpha");').internal
    assert one('const std::string kName("alpha");').type_name == 'std::string' and not one('int plain(5);').internal


def test_fix_paren_initialisers():
    def one(src):
        (c,) = chunks(src)
        return c.kind, c.order
    # a dynamic initialiser in parentheses is no prototype
    for src in ['float scale(static_cast<float>(Width()));', 'float half(scale / 2);', 'Foo *inst(new Foo(seed));',
                'float s((float)Width());', 'Foo x(*ptr);', 'Thing maybe(a, b);', 'int f(Foo);', 'REGISTER_TYPE(int);']:
        assert one(src) == ('declaration', 1), (src, one(src))
    assert one('Thing made(1, "x");') == ('variable', 2) and one('int n(3);') == ('variable', 0)
    for src in ['int f(int a, float b);', 'int f(Foo a);', 'void f(Foo);', 'int f();', 'int f(std::array<int, 3> a);',
                'int proto(int x, float y = 1.0f);', 'extern "C" int cfun(int);', 'int v(const char *fmt, ...);']:
        assert one(src) == ('prototype', 0), (src, one(src))
    # a start-up initialiser inside a conditional block
    assert one('#if 1\nint c = a + 1;\n#endif\n') == ('conditional', 1) and one('#if 1\nint c = 1;\n#endif\n') == ('conditional', 0)
    h = {'h.h': 'extern float base, scale, half;\nfloat Width();\n'}
    old = dict(h, **{'a.cpp': '#include "h.h"\nfloat base = Width();\nfloat scale(static_cast<float>(Width()));\nfloat half(scale / 2);\n'})
    new = dict(h, **{'a.cpp': '#include "h.h"\nfloat base = Width();\nfloat half(scale / 2);\nfloat scale(static_cast<float>(Width()));\n'})
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM init-order [half]' in out and 'is now initialised before' in out, out
    cond = '#if 1\nint c = a + 1;\n#endif\n'
    code, out = moves({'a.cpp': 'int a = g();\n' + cond, 'b.cpp': 'int z;\n'}, {'a.cpp': 'int a = g();\n', 'b.cpp': 'int z;\n' + cond})
    assert code == 1 and 'PROBLEM init-order [#if 1]' in out and 'moved to b.cpp' in out, out
    code, out = moves({'a.cpp': 'const int k(g());\nint f() { return k; }\n', 'b.cpp': 'int z;\n'},
                      {'a.cpp': 'const int k(g());\n', 'b.cpp': 'int z;\nint f() { return k; }\n'})
    assert code == 1 and 'PROBLEM internal/macro [k]' in out, out


def test_fix_broken_try_block():
    for src in ('void f() try { } catch\n', 'void f() try { } catch (...)\n', 'void f() try'):
        (c,) = chunks(src)
        assert c.kind == 'unclassified' and 'bracket is missing' in c.note or 'does not end' in c.note, (src, c.note)
        for cmd in ('moves', 'functions'):
            code, out = run(cmd, tree({'a.cpp': src}), tree({'a.cpp': src}))
            assert code == 1 and 'CANNOT CLASSIFY' in out and 'Traceback' not in out, out


def test_fix_moves_guards():
    use = 'constexpr int speed() {\n#ifdef FAST\n\treturn 2;\n#else\n\treturn 1;\n#endif\n}\n'
    # the guard macro is tested by code: dropping the guard changes that code
    code, out = moves({'a.h': '#ifndef FAST\n#define FAST\n' + use + '#endif\n'}, {'a.h': use})
    assert code == 1 and 'PROBLEM guard [FAST]' in out and 'it is more than a guard' in out, out
    code, out = moves({'a.h': '#pragma once\nint a;\n', 'a.cpp': '#include "a.h"\n' + use},
                      {'a.h': '#ifndef FAST\n#define FAST\nint a;\n#endif\n', 'a.cpp': '#include "a.h"\n' + use})
    assert code == 1 and 'PROBLEM guard [FAST]' in out, out
    # one guard macro for two files: the second file is skipped by the compiler
    two = {'game.h': '#ifndef GAME_H\n#define GAME_H\n#include "types.h"\nint g;\n#endif\n', 'types.h': '#ifndef GAME_H\n#define GAME_H\nstruct T { int v; };\n#endif\n'}
    code, out = moves({'game.h': '#ifndef GAME_H\n#define GAME_H\nstruct T { int v; };\nint g;\n#endif\n'}, two)
    assert code == 1 and 'PROBLEM guard [GAME_H]' in out and 'GAME_H is the include guard of game.h and types.h in NEW' in out, out
    assert moves({'game.h': '#ifndef GAME_H\n#define GAME_H\nstruct T { int v; };\nint g;\n#endif\n'},
                 dict(two, **{'types.h': '#pragma once\nstruct T { int v; };\n'}))[0] == 0
    # a guard that appears on a file that is included twice (an X-macro table)
    old = {'t.h': 'ENTRY(a);\nENTRY(b);\n', 'a.cpp': '#define ENTRY(x) int x\n#include "t.h"\n#undef ENTRY\n#define ENTRY(x) extern int x\n#include "t.h"\n'}
    code, out = moves(old, dict(old, **{'t.h': '#pragma once\n' + old['t.h']}))
    assert code == 1 and 'PROBLEM guard [t.h]' in out and 'includes it more than once' in out, out
    assert moves(old, old)[0] == 0
    assert 'PROBLEM guard' not in moves(old, dict(old, **{'t.h': '#pragma once\n' + old['t.h']}), '--allow', 'guard:t.h')[1]


def test_fix_moves_includes():
    rec = {'rec.h': 'struct Rec { char c; int i; };\n'}
    # an #include that leaves a #pragma pack region
    code, out = moves(dict(rec, **{'a.cpp': '#pragma pack(push, 1)\n#include "rec.h"\n#pragma pack(pop)\nint n = sizeof(Rec);\n'}),
                      dict(rec, **{'a.cpp': '#include "rec.h"\n#pragma pack(push, 1)\n#pragma pack(pop)\nint n = sizeof(Rec);\n'}))
    assert code == 1 and 'PROBLEM context [#pragma pack]' in out and 'type Rec (rec.h:1)' in out, out
    # an #include that moves in front of the #define it depends on
    cfg = {'cfg.h': '#ifdef SPEED\n#define LIMIT SPEED\n#else\n#define LIMIT 1\n#endif\n'}
    code, out = moves(dict(cfg, **{'a.cpp': '#define SPEED 3\n#include "cfg.h"\nint f() { return LIMIT; }\n'}),
                      dict(cfg, **{'a.cpp': '#include "cfg.h"\n#define SPEED 3\nint f() { return LIMIT; }\n'}))
    assert code == 1 and 'PROBLEM internal/macro [SPEED]' in out, out
    # a deleted #include of a file of the tree
    fast = {'fast.h': '#define LIMIT 5\n'}
    body = '#ifndef LIMIT\n#define LIMIT 9\n#endif\nint f() { return LIMIT; }\n'
    code, out = moves(dict(fast, **{'a.cpp': '#include "fast.h"\n' + body}), dict(fast, **{'a.cpp': body}))
    assert code == 1 and 'PROBLEM internal/macro [LIMIT]' in out, out
    # a header outside the tree against a #define (NOMINMAX before windows.h), in both directions
    win = ['#define NOMINMAX\n', '#include <windows.h>\n', 'int f(int a, int b) { return (std::min)(a, b); }\n']
    for o, n in (((0, 1, 2), (1, 0, 2)), ((1, 0, 2), (0, 1, 2))):
        code, out = moves({'a.cpp': ''.join(win[i] for i in o)}, {'a.cpp': ''.join(win[i] for i in n)})
        assert code == 1 and 'PROBLEM context [NOMINMAX]' in out, out
    # a chunk that moves to a file which repeats the #include but not the #define in front of it
    code, out = moves({'a.cpp': ''.join(win) + 'int g;\n'}, {'a.cpp': ''.join(win), 'b.cpp': win[1] + 'int g;\n'})
    assert code == 1 and 'PROBLEM context [NOMINMAX]' in out and 'variable g (a.cpp:4)' in out, out
    pch = {'pch.h': win[0] + win[1]}
    assert moves(dict(pch, **{'a.cpp': '#include "pch.h"\n' + win[2] + 'int g;\n'}),
                 dict(pch, **{'a.cpp': '#include "pch.h"\n' + win[2], 'b.cpp': '#include "pch.h"\nint g;\n'}))[0] == 0
    # a new #include of an outside header behind a directive: nothing says where it stood
    code, out = moves({'a.cpp': '#pragma pack(push, 1)\nstruct S { char c; int i; };\n#pragma pack(pop)\n'},
                      {'a.cpp': '#pragma pack(push, 1)\n#include <os.h>\nstruct S { char c; int i; };\n#pragma pack(pop)\n'})
    assert code == 1 and 'PROBLEM include [<os.h>]' in out and 'has no counterpart in OLD' in out, out
    assert moves({'a.cpp': '#pragma pack(push, 1)\nstruct S { char c; int i; };\n#pragma pack(pop)\n'},
                 {'a.cpp': '#include <os.h>\n#pragma pack(push, 1)\nstruct S { char c; int i; };\n#pragma pack(pop)\n'})[0] == 0
    # an #include inside extern "C" or a namespace is no free-floating line
    legacy = {'c_api.h': 'void c_fn(void);\n'}
    code, out = moves(dict(legacy, **{'a.cpp': 'extern "C" {\n#include "c_api.h"\n}\nint z;\n'}), dict(legacy, **{'a.cpp': '#include "c_api.h"\nint z;\n'}))
    assert code == 1 and 'ONLY IN OLD include "c_api.h"' in out, out
    code, out = moves({'a.cpp': 'namespace legacy {\n#include <old.h>\n}\nint z;\n'}, {'a.cpp': '#include <old.h>\nint z;\n'})
    assert code == 1 and 'ONLY IN OLD include <old.h>' in out, out
    assert moves({'a.cpp': 'namespace legacy {\n#include <old.h>\n}\nint z;\n'}, {'a.cpp': 'namespace legacy\n{\n#include <old.h>\n}\n\nint z;\n'})[0] == 0
    code, out = moves({'a.cpp': 'namespace legacy {\n#include <old.h>\n}\nint z;\n'}, {'a.cpp': 'int z;\nnamespace legacy {\n#include <old.h>\n}\n'})
    assert code == 1 and 'PROBLEM context [<old.h>]' in out, out                    # what it declares now comes after z


def test_fix_moves_translation_units():
    # which header a file sees: the macro moved into a header that b.cpp includes
    files = {'h1.h': '#define LIMIT 10\n', 'h2.h': 'int fb();\n',
             'a.cpp': '#include "h1.h"\n#include "h2.h"\nint fa() { return LIMIT; }\n',
             'b.cpp': '#include "h2.h"\n#ifndef LIMIT\n#define LIMIT 20\n#endif\nint fb() { return LIMIT; }\n'}
    code, out = moves(files, dict(files, **{'h1.h': '', 'h2.h': 'int fb();\n#define LIMIT 10\n'}))
    assert code == 1 and 'PROBLEM internal/macro [LIMIT]' in out and 'function fb (b.cpp:5) mentions LIMIT' in out, out
    # splitting a header into two that the old one includes changes nothing, whatever stands before the include
    game = '#ifndef GAME_H\n#define GAME_H\n#include <string>\n#ifdef _MSC_VER\n#pragma warning(disable: 4100)\n#endif\n%sint Update();\n#endif\n'
    consts = 'constexpr int MaxItems = 10;\nstatic const float Scale = 2.0f;\n#define HALF(x) ((x) / 2)\n'
    cpp = {'a.cpp': '#include "game.h"\nint Update() { return HALF(MaxItems) * Scale; }\n', 'b.cpp': '#include "game.h"\nint n = MaxItems;\n'}
    code, out = moves(dict(cpp, **{'game.h': game % consts}), dict(cpp, **{'game.h': game % '#include "constants.h"\n', 'constants.h': '#pragma once\n' + consts}))
    assert code == 0 and nprob(out) == 0, out
    # ... but not when the new header is included in front of the conditional block, or not by every file
    code, out = moves(dict(cpp, **{'game.h': game % consts}),
                      dict(cpp, **{'game.h': (game % '').replace('#include <string>\n', '#include <string>\n#include "constants.h"\n'),
                                   'constants.h': '#pragma once\n' + consts}))
    assert code == 1 and 'PROBLEM context [#ifdef _MSC_VER]' in out, out
    code, out = moves(dict(cpp, **{'game.h': game % consts}),
                      {'game.h': game % '', 'constants.h': '#pragma once\n' + consts, 'a.cpp': '#include "game.h"\n#include "constants.h"\n' + cpp['a.cpp'].split('\n', 1)[1],
                       'b.cpp': cpp['b.cpp']})
    assert code == 1 and 'PROBLEM internal/macro [MaxItems]' in out, out
    # a function moves to a new file that includes the same header
    new = dict(cpp, **{'game.h': game % consts, 'a.cpp': '#include "game.h"\n', 'c.cpp': '#include "game.h"\nint Update() { return HALF(MaxItems) * Scale; }\n'})
    assert moves(dict(cpp, **{'game.h': game % consts}), new)[0] == 0
    code, out = moves(dict(cpp, **{'game.h': game % consts}), dict(new, **{'c.cpp': new['c.cpp'].replace('#include "game.h"\n', '')}))
    assert code == 1 and 'PROBLEM internal/macro [HALF]' in out and 'PROBLEM context [#ifdef _MSC_VER]' in out, out


def test_fix_moves_hidden_linkage():
    one = {'a.cpp': '%sint fa() { return helper(); }\n', 'b.cpp': '%sint fb() { return helper(); }\n'}

    def swap(pre_a, pre_b, extra=None):
        """fa moves from a.cpp to b.cpp; each file has its own helper."""
        old = {'a.cpp': pre_a + 'int fa() { return helper(); }\n', 'b.cpp': pre_b + 'int fb() { return helper(); }\n'}
        new = {'a.cpp': pre_a, 'b.cpp': pre_b + 'int fb() { return helper(); }\nint fa() { return helper(); }\n'}
        return moves(dict(old, **(extra or {})), dict(new, **(extra or {})))
    # static hidden behind a macro of the tree
    h = {'h.h': '#define LOCAL static\n'}
    code, out = swap('#include "h.h"\nLOCAL int helper() { return 1; }\n', '#include "h.h"\nLOCAL int helper() { return 2; }\n', h)
    assert code == 1 and 'PROBLEM internal/macro [helper]' in out, out
    # static given by a prototype in a header
    h = {'h.h': 'static int helper();\n'}
    code, out = swap('#include "h.h"\nint helper() { return 1; }\n', '#include "h.h"\nint helper() { return 2; }\n', h)
    assert code == 1 and 'PROBLEM internal/macro [helper]' in out, out
    # a static name reached through a macro
    code, out = swap('static int impl() { return 1; }\n#define helper() impl()\n', 'static int impl() { return 2; }\n#define helper() impl()\n')
    assert code == 1 and 'PROBLEM internal/macro [impl]' in out, out
    assert one and swap('', '', {'h.cpp': 'int helper() { return 1; }\n'})[0] == 0          # one external helper: fine
    # a file-local operator: a use of "<" is a mention of operator<
    op = 'struct P { int x, y; };\nstatic bool operator<(const P &a, const P &b) { return a.%s < b.%s; }\n'
    old = {'a.cpp': op % ('x', 'x') + 'bool lessA(P a, P b) { return a < b; }\n', 'b.cpp': op % ('y', 'y') + 'bool lessB(P a, P b) { return a < b; }\n'}
    new = {'a.cpp': op % ('x', 'x'), 'b.cpp': op % ('y', 'y') + 'bool lessB(P a, P b) { return a < b; }\nbool lessA(P a, P b) { return a < b; }\n'}
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM internal/macro [operator<]' in out and 'function lessA (a.cpp:3) mentions operator<' in out, out
    # the order of an operator and its user in one file
    one_file = ['struct P { int x; };\n', 'bool eq(P a, P b) { return a != b; }\n', 'bool operator==(P a, P b) { return a.x == b.x; }\n']
    code, out = moves({'a.cpp': ''.join(one_file)}, {'a.cpp': one_file[0] + one_file[2] + one_file[1]})
    assert code == 1 and 'PROBLEM ambiguous [operator==]' in out, out


def test_fix_moves_ambiguous():
    # a prototype of one overload against the definition of another
    code, out = moves({'a.cpp': 'int f(long);\nint g() { return f(1); }\nint f(int a) { return a; }\n'},
                      {'a.cpp': 'int f(long);\nint f(int a) { return a; }\nint g() { return f(1); }\n'})
    assert code == 1 and 'PROBLEM ambiguous [f]' in out and 'was not visible before it, now it is visible' in out, out
    # a prototype and its own definition are one function: default arguments do not make them two
    assert moves({'a.cpp': 'int f(int a = 1);\nint g() { return f(); }\nint f(int a) { return a; }\n'},
                 {'a.cpp': 'int f(int a = 1);\nint f(int a) { return a; }\nint g() { return f(); }\n'})[0] == 0
    # ... but two prototypes with different default arguments are
    code, out = moves({'a.cpp': 'int f(int a = 1);\nint ga() { return f(); }\n', 'b.cpp': 'int f(int a = 2);\nint gb() { return f(); }\n'},
                      {'a.cpp': 'int f(int a = 1);\n', 'b.cpp': 'int f(int a = 2);\nint gb() { return f(); }\nint ga() { return f(); }\n'})
    assert code == 1 and 'PROBLEM ambiguous [f]' in out, out
    # using against typedef
    code, out = moves({'a.cpp': 'using T = int;\nT fa() { return 1.5; }\n', 'b.cpp': 'typedef float T;\nT fb() { return 1.5; }\n'},
                      {'a.cpp': 'using T = int;\n', 'b.cpp': 'typedef float T;\nT fb() { return 1.5; }\nT fa() { return 1.5; }\n'})
    assert code == 1 and 'PROBLEM ambiguous [T]' in out, out
    # the same name in two namespaces: which one a user sees depends on the order
    ns = ['namespace lib { int pick(long) { return 1; } }\n', 'using namespace lib;\n', 'int use() { return pick(1); }\n', 'int pick(int) { return 2; }\n']
    code, out = moves({'a.cpp': ''.join(ns)}, {'a.cpp': ns[0] + ns[1] + ns[3] + ns[2]})
    assert code == 1 and 'PROBLEM ambiguous [pick]' in out, out
    # enumerators of a .cpp file are file-local names
    for e in ('enum { LIMIT = %d };\n', 'enum Kind { LIMIT = %d };\n'):
        code, out = moves({'a.cpp': e % 5 + 'int fa() { return LIMIT; }\n', 'b.cpp': e % 7 + 'int fb() { return LIMIT; }\n'},
                          {'a.cpp': e % 5, 'b.cpp': e % 7 + 'int fb() { return LIMIT; }\nint fa() { return LIMIT; }\n'})
        assert code == 1 and 'PROBLEM ambiguous [LIMIT]' in out, out


def test_fix_position_macro_in_unchanged_header():
    h = {'h.h': '#define HERE __LINE__\n#define WHERE() HERE\n'}
    for cmd in ('same', 'moves'):
        code, out = run(cmd, tree(dict(h, **{'a.cpp': '#include "h.h"\nint a = WHERE();\n'})), tree(dict(h, **{'a.cpp': '#include "h.h"\n\nint a = WHERE();\n'})))
        assert code == 1 and 'CANNOT JUDGE WHERE: a macro whose value follows the position of its use' in out, out
        assert run(cmd, tree(dict(h, **{'a.cpp': '#include "h.h"\nint a = WHERE();\n'})),
                   tree(dict(h, **{'a.cpp': '#include "h.h"\n\nint a = WHERE();\n'})), '--allow-hazard', 'WHERE')[0] == 0
        assert run(cmd, tree(dict(h, **{'a.cpp': 'int a = 1;\n'})), tree(dict(h, **{'a.cpp': '\nint a = 1;\n'})))[0] == 0


def test_fix_allow_by_rule():
    old = {'a.cpp': 'std::string Name;\nstatic int std_count;\nint f() { return std_count; }\n', 'b.cpp': 'int z;\n'}
    new = {'a.cpp': 'static int std_count;\nint f() { return std_count; }\n', 'b.cpp': 'int z;\nstd::string Name;\n'}
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM init-order [std::string]' in out and '--allow init-order:std::string' in out, out
    assert moves(old, new, '--allow', 'init-order:std::string')[0] == 0 and moves(old, new, '--allow', 'std::string')[0] == 0
    assert moves(old, new, '--allow', 'internal/macro:std::string')[0] == 1 and moves(old, new, '--allow', 'init-order:Other')[0] == 1


def test_fix_functions_designation():
    old = {'a.cpp': 'static int helper(int x) { return x + 1; }\nint fa() { return helper(1); }\nnamespace ui { void Draw(int x, int y) { } }\n',
           'sub/b.cpp': 'static int helper(int x) { return x + 2; }\nint fb() { return helper(1); }\nvoid S::Draw(int x, int y) { }\n'}
    # two file-local functions with the same name and parameters are not interchangeable
    swapped = {'a.cpp': old['a.cpp'].replace('x + 1', 'x + 2'), 'sub/b.cpp': old['sub/b.cpp'].replace('x + 2', 'x + 1')}
    code, out = run('functions', tree(old), tree(swapped))
    assert code == 1 and 'functions: 4 identical, 2 changed' in out and 'CHANGED body: function helper (a.cpp:1) / NEW a.cpp:1' in out, out
    # ... and --expect-changed has to say which one
    new = dict(old, **{'sub/b.cpp': old['sub/b.cpp'].replace('x + 2', 'x + 3')})
    code, out = run('functions', tree(old), tree(new), '--expect-changed', 'helper')
    assert code == 1 and 'EXPECTED TO CHANGE, BUT WHICH ONE: helper names 2 functions' in out and 'sub/b.cpp:helper(int x)' in out, out
    assert run('functions', tree(old), tree(new), '--expect-changed', 'sub/b.cpp:helper')[0] == 0
    code, out = run('functions', tree(old), tree(new), '--expect-changed', 'a.cpp:helper')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: a.cpp:helper' in out and 'CHANGED BUT NOT EXPECTED: helper (sub/b.cpp:helper(int x))' in out, out
    # namespaces and classes; a comma inside the parentheses belongs to the entry
    new = dict(old, **{'a.cpp': old['a.cpp'].replace('Draw(int x, int y) { }', 'Draw(int x, int y) { x = y; }')})
    assert run('functions', tree(old), tree(new), '--expect-changed', 'Draw')[0] == 1
    for entry in ('ui::Draw', 'a.cpp:Draw', 'ui::Draw(int x, int y)', 'a.cpp:ui::Draw( int x,int y )'):
        assert run('functions', tree(old), tree(new), '--expect-changed', entry)[0] == 0, entry
    code, out = run('functions', tree(old), tree(new), '--expect-changed', 'S::Draw')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: S::Draw' in out and 'CHANGED BUT NOT EXPECTED: Draw (a.cpp:ui::Draw(int x, int y))' in out, out
    both = dict(new, **{'sub/b.cpp': old['sub/b.cpp'].replace('x + 2', 'x + 3')})
    assert run('functions', tree(old), tree(both), '--expect-changed', 'ui::Draw(int x, int y),sub/b.cpp:helper')[0] == 0
    assert run('functions', tree(old), tree(both), '--expect-changed', 'ui::Draw', '--expect-changed', 'sub/b.cpp:helper')[0] == 0


def test_fix_rename_contexts():
    def occ(src):
        got, unbalanced = tokdiff.occurrences(lx(src)[0])
        return ' '.join('%s:%s' % (t.text, ctx[0]) for t, ctx, _, _ in got if t.text not in tokdiff.KEYWORDS), unbalanced
    assert occ('struct S { int a, *b = z, c[3]; std::map<int, Foo> m; unsigned bits : 3; struct { int x; } inner; };') == (
        'S:o a:d b:d z:o c:d std:o map:o Foo:o m:d bits:d x:d inner:d', False)
    assert occ('struct S : B { int v; int get() const { return v + w.v; } S() : q{2} {} typedef int T; };') == (
        'S:o B:o v:d get:o v:o w:o v:m S:o q:o T:o', False)
    assert occ('enum E { A, B = 1 }; int g; void f(S *s) { int v = s->v; } }') == ('E:o A:o B:o g:o f:o S:o s:o v:o s:o v:m', True)
    # in directives: #define, #undef, #if family, #error and a computed #include; never a #pragma
    assert occ('#define GET(o) ((o)->v + v)\n#pragma pack(push, v)\n#error v\n#if v\n#endif\n#include <v>\n#include v\n') == (
        'GET:o o:o o:o v:m v:o v:o v:o v:o', False)
    # a field and a global of one name, renamed apart
    old = {'a.cpp': 'struct NPC { int Collider = 0, id; };\nint Collider;\nvoid f(NPC *n) { n->Collider = Collider; n->id = 0; }\n'}
    new = {'a.cpp': 'struct NPC { int npcCollider = 0, id; };\nint PlayerCollider;\nvoid f(NPC *n) { n->npcCollider = PlayerCollider; n->id = 0; }\n'}
    code, out = run('rename-check', mapfile('field Collider npcCollider\nnonfield Collider PlayerCollider\n'), tree(old), tree(new))
    assert code == 0 and '     2  field Collider npcCollider' in out and '     2  nonfield Collider PlayerCollider' in out, out
    assert run('rename-check', mapfile('nonfield Collider PlayerCollider\n'), tree(old),
               tree({'a.cpp': new['a.cpp'].replace('npcCollider', 'Collider')}))[0] == 0
    # member / nonmember would rename the declaration of the field away from its uses
    for text in ('nonmember Collider PlayerCollider\n', 'member Collider npcCollider\n', 'member Collider x\nnonmember Collider y\n'):
        code, out = run('rename-check', mapfile(text), tree(old), tree(new))
        assert code == 1 and 'MAP REFUSED: Collider is a field (declared at a.cpp:1)' in out and 'Write "field Collider NEW"' in out, out
    # a plain mention inside the class may be the field: the tool cannot tell
    inclass = {'a.cpp': 'struct NPC { int Collider; int get() { return Collider; } };\nint Collider;\n'}
    code, out = run('rename-check', mapfile('nonfield Collider PlayerCollider\n'), tree(inclass), tree(inclass))
    assert code == 1 and 'CANNOT JUDGE Collider: the map renames it as a field and as another name differently' in out, out
    code, out = run('rename', mapfile('field Collider npcCollider\n'), tree({'a.cpp': 'struct NPC { int Collider; int get(); };\nint NPC::get() { return Collider; }\n'}))
    assert code == 1 and 'CANNOT JUDGE Collider' in out, out
    assert run('rename-check', mapfile('Collider C2\n'), tree(inclass), tree({'a.cpp': inclass['a.cpp'].replace('Collider', 'C2')}))[0] == 0


def test_fix_rename_hazards():
    def both(map_text, files, *opts):
        """rename on a copy, then rename-check against the original -> (code, output, files after, code and output of the check)"""
        root = tree(files)
        code, out = run('rename', mapfile(map_text), root, *opts)
        after = {}
        for rel in files:
            with open(os.path.join(root, rel)) as f:
                after[rel] = f.read()
        return (code, out, after) + run('rename-check', mapfile(map_text), tree(files), root, *opts)
    # the renamed name reaches a # operator through a #define; the macro is used in a file without renamed tokens
    files = {'h.h': '#define STR(x) #x\n#define SAVE_KEY STR(a)\nextern int a;\n', 'b.cpp': '#include "h.h"\nconst char *key() { return SAVE_KEY; }\n'}
    code, out, after, code2, out2 = both('a c\n', files)
    assert code == 1 and 'CANNOT JUDGE SAVE_KEY: the body of this macro holds a renamed name' in out and after == files, out
    assert code2 == 1 and 'CANNOT JUDGE SAVE_KEY' in out2, out2
    # a pasting macro in a header that holds no renamed token
    files = {'h.h': '#define VAR(n) g_##n\n', 'a.cpp': '#include "h.h"\nint g_a = 1, g_c = 2;\nint f() { return VAR(a); }\n'}
    code, out, after, code2, out2 = both('a c\n', files)
    assert code == 1 and 'CANNOT JUDGE VAR: a macro that pastes its arguments into a name' in out and after == files, out
    # a stringizing macro defined in a file without renamed tokens: rename and rename-check agree, with and without the option
    files = {'h.h': '#define STR(n) #n\n', 'a.cpp': '#include "h.h"\nint a = 1;\nconst char *name() { return STR(a); }\n'}
    code, out, after, code2, out2 = both('a c\n', files)
    assert code == 1 and code2 == 1 and 'CANNOT JUDGE STR' in out and after == files, out + out2
    code, out = run('rename-check', mapfile('a c\n'), tree(files), tree(dict(files, **{'a.cpp': '#include "h.h"\nint c = 1;\nconst char *name() { return STR(c); }\n'})))
    assert code == 1 and 'CANNOT JUDGE STR' in out and 'DIFFERENT' not in out.replace('TOKDIFF: DIFFERENT', ''), out
    code, out, after, code2, out2 = both('a c\n', files, '--allow-hazard', 'STR')
    assert code == 0 and code2 == 0 and after['a.cpp'] == '#include "h.h"\nint c = 1;\nconst char *name() { return STR(c); }\n', out + out2
    # a renamed stringizing macro: the hazard under its new name is the old hazard
    files = {'a.cpp': '#define STR(x) #x\nconst char *name = STR(room);\n'}
    code, out, after, code2, out2 = both('STR STRINGIFY\n', files, '--allow-hazard', 'STR')
    assert code == 0 and code2 == 0 and 'STRINGIFY(room)' in after['a.cpp'], out + out2
    # a word of a #pragma is not renamed, and reported
    files = {'a.cpp': '#pragma pack(push, 1)\nstruct Wire { char tag; int value; };\n#pragma pack(pop)\nint push = 0;\nint f() { return push; }\n'}
    code, out, after, code2, out2 = both('push pushCount\n', files)
    assert code == 1 and 'CANNOT JUDGE push: the name also stands in a #pragma' in out and after == files, out
    code, out, after, code2, out2 = both('push pushCount\n', files, '--allow-hazard', 'push')
    assert code == 0 and code2 == 0 and after['a.cpp'].startswith('#pragma pack(push, 1)\n') and 'int pushCount = 0;' in after['a.cpp'], out + out2
    assert run('rename-check', mapfile('push pushCount\n'), tree(files), tree({'a.cpp': files['a.cpp'].replace('push', 'pushCount')}),
               '--allow-hazard', 'push')[0] == 1                                    # "#pragma pack(pushCount, 1)" is another pragma
    # __FUNCTION__ and its kin follow the name of the renamed function
    files = {'a.cpp': 'const char *load() { return __FUNCTION__; }\nconst char *b() { return __func__; }\n', 'b.cpp': 'const char *s = __FUNCSIG__;\n'}
    code, out, after, code2, out2 = both('load Load\n', files)
    assert code == 1 and after == files and all('CANNOT JUDGE %s: its value holds the name' % n in out for n in ('__FUNCTION__', '__func__', '__FUNCSIG__')), out
    assert both('load Load\n', files, '--allow-hazard', '__FUNCTION__,__func__,__FUNCSIG__')[3] == 0
    assert both('nothing Else\n', files)[3] == 0                                    # no renamed token: nothing to fear
    # an #ifdef of a name that no compared file defines: a macro from the compiler options keeps its name
    files = {'a.cpp': '#ifdef DEBUG\nint DEBUG_level;\n#endif\nint DEBUG;\n'}
    code, out, after, code2, out2 = both('DEBUG Verbose\n', files)
    assert code == 1 and 'CANNOT JUDGE DEBUG: it stands in a #ifdef, but no compared file defines it' in out and after == files, out
    # an included file that the tool does not rename in
    files = {'a.cpp': 'int limit;\nint t[] = {\n#include "table.inc"\n};\n', 'table.inc': 'limit, 2\n'}
    code, out, after, code2, out2 = both('limit Limit\n', files)
    assert code == 1 and 'CANNOT JUDGE table.inc: a file without a C/C++ extension that is included' in out and after == files, out


def test_fix_rename_literal_prefix_in_define():
    # inside a #define the new name fuses with the literal behind it: PFX"abc" becomes the one token L"abc"
    files = {'a.cpp': '#define PFX L"pre-"\n#define MSG PFX"abc"\nconst wchar_t *msg() { return MSG; }\n'}
    root = tree(files)
    code, out = run('rename', mapfile('PFX L\n'), root)
    assert code == 1 and 'NOT RENAMED a.cpp: the result would not lex as the renamed tokens' in out, out
    with open(os.path.join(root, 'a.cpp')) as f:
        assert f.read() == files['a.cpp']
    code, out = run('rename-check', mapfile('PFX L\n'), tree(files), tree({'a.cpp': files['a.cpp'].replace('PFX', 'L')}))
    assert code == 1 and 'DIFFERENT a.cpp' in out, out
    assert same('#define MSG PFX"abc"\n', '#define MSG PFX "abc"\n')[0] == 1
    assert tokdiff.key(lx('#define MSG L"abc"\n')[0][0]) != ('directive', '#define MSG L"abc"')


# ------------------------------------------------------------------------------- round 2: translation units

def test_fix2_user_defined_literal_is_a_call():
    def one(src):
        (c,) = chunks(src)
        return c.kind, c.order
    for src in ['int first = 0_slot;', 'int h = "x"_hash;', 'std::string s = "abc"s;', 'int c = \'a\'_code;', 'auto d = 12h;',
                'int r = R"(x)"_raw;', 'int n(3_km);']:
        assert one(src)[1] == 1, (src, one(src))
    for src in ['int a = 10ULL;', 'float f = 1.5f;', 'int x = 0x1Fu + 0b101;', "long m = 1'000'000L;", 'double e = 1e-5;',
                '__int64 w = 1i64;', 'float p = 0x1.8p3f;', 'const char *t = "abc" "def";', 'wchar_t q = L\'x\';', 'int n(3);']:
        assert one(src) == ('variable', 0), (src, one(src))
    lines = ['#include <vector>\n', 'int operator""_slot(unsigned long long i);\n', 'std::vector<int> table = makeTable();\n',
             'int first = 0_slot;\n', 'int operator""_slot(unsigned long long i) { return table.at(i); }\n']
    code, out = moves({'a.cpp': ''.join(lines)}, {'a.cpp': ''.join(lines[:2] + [lines[3], lines[2], lines[4]])})
    assert code == 1 and 'PROBLEM init-order [first]' in out and 'is now initialised before variable table' in out, out


def test_fix2_moves_state_per_unit():
    # a file-local variable that ends up in two translation units: its users no longer share one object
    old = {'big.cpp': 'static int counter;\nint next_id() { return ++counter; }\nint last_id() { return counter; }\n'}
    new = {'big_internal.h': '#pragma once\nstatic int counter;\n', 'big.cpp': '#include "big_internal.h"\nint next_id() { return ++counter; }\n',
           'big2.cpp': '#include "big_internal.h"\nint last_id() { return counter; }\n'}
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM units [counter]' in out and 'it was in 1 translation unit, now it is in 2' in out, out
    assert 'PROBLEM internal/macro [counter]: function last_id (big.cpp:3) mentions counter, and every translation unit has its own copy' in out, out
    assert 'it was in the unit of big.cpp, now it is in the unit of big2.cpp (big2.cpp:2)' in out and nprob(out) == 2, out
    assert moves(old, new, '--allow', 'counter')[0] == 0
    # the header was there before; a user goes to a file that now includes it too
    st = {'state.h': '#pragma once\nstatic int counter;\n'}
    old = dict(st, **{'a.cpp': '#include "state.h"\nint next_id() { return ++counter; }\nint last_id() { return counter; }\n', 'b.cpp': 'int other() { return 7; }\n'})
    new = dict(st, **{'a.cpp': '#include "state.h"\nint next_id() { return ++counter; }\n', 'b.cpp': '#include "state.h"\nint other() { return 7; }\nint last_id() { return counter; }\n'})
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM units [counter]' in out and 'PROBLEM internal/macro [counter]' in out, out
    # both files included it all along: the user changes the copy it works on
    both = dict(old, **{'b.cpp': '#include "state.h"\nint other() { return 7; }\n'})
    code, out = moves(both, new)
    assert code == 1 and 'PROBLEM internal/macro [counter]' in out and 'PROBLEM units' not in out and nprob(out) == 1, out
    # only the definition moves into a header that every file includes: more copies, nobody uses the new ones
    hdr = {'g.h': '#pragma once\nint f();\n'}
    old = dict(hdr, **{'a.cpp': '#include "g.h"\nstatic int n;\nint f() { return ++n; }\n', 'b.cpp': '#include "g.h"\nint g() { return f(); }\n'})
    new = dict(old, **{'g.h': '#pragma once\nint f();\nstatic int n;\n', 'a.cpp': '#include "g.h"\nint f() { return ++n; }\n'})
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM units [n]' in out and 'now it is in 2 (g.h:3)' in out and nprob(out) == 1, out
    assert moves(old, new, '--allow', 'units:n')[0] == 0
    # state reached through a static function of the header; a static local is state too
    for state in ('static int V;\nstatic int get() { return ++V; }\n', 'static int get() { static int n; return ++n; }\n',
                  'namespace { int V; }\nstatic int get() { return ++V; }\n', 'static int V;\ninline int get() { return ++V; }\n'):
        h = {'st.h': '#pragma once\n' + state}
        old = dict(h, **{'a.cpp': '#include "st.h"\nint z1() { return get(); }\nint z2() { return get(); }\n', 'b.cpp': '#include "st.h"\nint w() { return 1; }\n'})
        new = dict(h, **{'a.cpp': '#include "st.h"\nint z1() { return get(); }\n', 'b.cpp': '#include "st.h"\nint w() { return 1; }\nint z2() { return get(); }\n'})
        code, out = moves(old, new)
        assert code == 1 and 'PROBLEM internal/macro [get]: function z2 (a.cpp:3) mentions get, and every translation unit has its own copy' in out, out
        assert nprob(out) == 1 and moves(old, new, '--allow', 'get')[0] == 0
    # no state: a constant, a helper without a static local, an inline function; a new file that includes the header
    h = {'st.h': '#pragma once\nconst int K = 3;\nstatic const char *const Name = "k";\nstatic int twice(int a) { return 2 * a; }\n'
                 'inline int next() { static int n; return ++n; }\n'}
    use = 'int z%d() { return twice(K) + next() + Name[0]; }\n'
    old = dict(h, **{'a.cpp': '#include "st.h"\n' + use % 1 + use % 2})
    code, out = moves(old, dict(h, **{'a.cpp': '#include "st.h"\n' + use % 1, 'b.cpp': '#include "st.h"\n' + use % 2}))
    assert code == 0 and nprob(out) == 0, out
    # a static and all its users may go to a new file, or the static into a header that only its file includes
    old = {'a.cpp': 'static int n;\nint inc() { return ++n; }\nint get() { return n; }\nint other() { return 0; }\n'}
    assert moves(old, {'a.cpp': 'int other() { return 0; }\n', 'b.cpp': 'static int n;\nint inc() { return ++n; }\nint get() { return n; }\n'})[0] == 0
    assert moves(old, {'a.cpp': '#include "n.h"\nint inc() { return ++n; }\nint get() { return n; }\nint other() { return 0; }\n', 'n.h': 'static int n;\n'})[0] == 0


def test_fix2_moves_unit_sets_and_start_up():
    res = {'res.h': '#pragma once\nint LoadTexture(const char *name);\nconst int logo = LoadTexture("logo.png");\n'}
    old = dict(res, **{'a.cpp': '#include "res.h"\nint draw() { return logo; }\n', 'b.cpp': 'int other() { return 7; }\n'})
    # only an #include is added: the initialiser now runs in two translation units
    code, out = moves(old, dict(old, **{'b.cpp': '#include "res.h"\nint other() { return 7; }\n'}))
    assert code == 1 and 'PROBLEM init-order [logo]' in out and 'is compiled in other translation units now: in a.cpp in OLD, in a.cpp, b.cpp in NEW' in out, out
    assert moves(old, dict(old, **{'b.cpp': '#include "res.h"\nint other() { return 7; }\n'}), '--allow', 'logo')[0] == 0
    # the only #include is dropped: the registration is compiled nowhere
    reg = {'reg.h': '#pragma once\nint RegisterCommand(const char *name);\nstatic int reg_noclip = RegisterCommand("noclip");\n'}
    code, out = moves(dict(reg, **{'a.cpp': '#include "reg.h"\nint main() { return 0; }\n'}), dict(reg, **{'a.cpp': 'int main() { return 0; }\n'}))
    assert code == 1 and 'PROBLEM units [reg.h]: 2 chunks compiled in OLD are part of no translation unit in NEW, because nobody includes reg.h' in out, out
    assert 'PROBLEM init-order [reg_noclip]' in out and 'in a.cpp in OLD, in none in NEW' in out, out
    code, out = moves(dict(reg, **{'a.cpp': 'int main() { return 0; }\n'}), dict(reg, **{'a.cpp': '#include "reg.h"\nint main() { return 0; }\n'}))
    assert code == 1 and 'PROBLEM units [reg.h]: 2 chunks part of no translation unit in OLD, because nobody included reg.h, are compiled in NEW' in out, out
    assert moves(dict(reg, **{'a.cpp': 'int main() { return 0; }\n'}), dict(reg, **{'a.cpp': 'int main() { return 0; }\n'}))[0] == 0
    # a file of the tree that is not lexed: its #include is a chunk that must match and stay in place
    inc = {'commands.inc': reg['reg.h'].split('\n', 1)[1]}
    a = ['int base() { return 1; }\n', '#include "commands.inc"\n', 'int last() { return 3; }\n']
    code, out = moves(dict(inc, **{'a.cpp': ''.join(a)}), dict(inc, **{'a.cpp': a[0] + a[2]}))
    assert code == 1 and 'ONLY IN OLD directive #include "commands.inc" (a.cpp:2)' in out, out
    code, out = moves(dict(inc, **{'a.cpp': ''.join(a)}), dict(inc, **{'a.cpp': a[0] + a[2] + a[1]}))
    assert code == 1 and 'PROBLEM context [#include "commands.inc"]' in out and 'PROBLEM include ["commands.inc"]' in out, out
    assert moves(dict(inc, **{'a.cpp': ''.join(a)}), dict(inc, **{'a.cpp': a[0] + a[1], 'b.cpp': a[2]}))[0] == 1     # last() lost it
    assert moves(dict(inc, **{'a.cpp': ''.join(a), 'b.cpp': 'int z;\n'}), dict(inc, **{'a.cpp': ''.join(a), 'b.cpp': '\nint z;\n'}))[0] == 0
    # start-up order inside one translation unit goes through the #includes
    hs = {'table.h': '#pragma once\n#include <vector>\nstd::vector<int> makeTable();\nstd::vector<int> table = makeTable();\n',
          'first.h': '#pragma once\n#include <vector>\nextern std::vector<int> table;\nint first = table.at(0);\n'}
    code, out = moves(dict(hs, **{'main.cpp': '#include "table.h"\n#include "first.h"\nint main() { return first; }\n'}),
                      dict(hs, **{'main.cpp': '#include "first.h"\n#include "table.h"\nint main() { return first; }\n'}))
    assert code == 1 and 'PROBLEM init-order [first]: variable first (first.h:4), non-literal initialiser, is now initialised before variable table (table.h:4)' in out, out
    assert nprob(out) == 1
    # a start-up variable may go into a header that its translation unit includes at the same place
    assert moves({'a.cpp': 'int g();\nint first = g();\nint second = first + 1;\n'},
                 {'a.cpp': 'int g();\n#include "v.h"\nint second = first + 1;\n', 'v.h': 'int first = g();\n'})[0] == 0
    code, out = moves({'a.cpp': 'int g();\nint first = g();\nint second = first + 1;\n'},
                      {'a.cpp': 'int g();\nint second = first + 1;\n#include "v.h"\n', 'v.h': 'int first = g();\n'})
    assert code == 1 and 'PROBLEM init-order [second]' in out, out


def test_fix2_moves_relations_per_unit():
    # a #define that changes units changes the header in both; merged over the units nothing differs
    cfg = {'cfg.h': '#pragma once\n#ifdef BIG_WORLD\nstatic const int GridSize = 100;\n#else\nstatic const int GridSize = 10;\n#endif\n'}
    big, use = '#define BIG_WORLD\n', '#include "cfg.h"\nint cells%s() { return GridSize * GridSize; }\n'
    more = 'int more() { return 1; }\n'
    # (a function goes to another unit that sees the same things: fine)
    assert moves(dict(cfg, **{'a.cpp': big + use % 'A' + more, 'b.cpp': big + use % 'B'}),
                 dict(cfg, **{'a.cpp': big + use % 'A', 'b.cpp': big + use % 'B' + more}))[0] == 0
    code, out = moves(dict(cfg, **{'a.cpp': big + use % 'A', 'b.cpp': use % 'B'}), dict(cfg, **{'a.cpp': use % 'A', 'b.cpp': big + use % 'B'}))
    assert code == 1 and 'PROBLEM internal/macro [BIG_WORLD]: conditional #ifdef BIG_WORLD (cfg.h:2) mentions BIG_WORLD; it was after it' in out, out
    assert 'now it is not after it (cfg.h:2), in the translation unit of a.cpp' in out, out
    # ... also when the files are renamed: the code of a.cpp is followed to c.cpp
    code, out = moves(dict(cfg, **{'a.cpp': big + use % 'A', 'b.cpp': use % 'B'}), dict(cfg, **{'c.cpp': use % 'A', 'd.cpp': big + use % 'B'}))
    assert code == 1 and 'PROBLEM internal/macro [BIG_WORLD]' in out and 'in the translation unit of a.cpp (NEW: of c.cpp)' in out, out
    assert moves(dict(cfg, **{'a.cpp': big + use % 'A', 'b.cpp': use % 'B'}), dict(cfg, **{'c.cpp': big + use % 'A', 'd.cpp': use % 'B'}))[0] == 0
    # an overload that is declared above the #include in another unit now
    calc = {'calc.h': '#pragma once\nint scale(int v);\nstatic int twice(float v) { return scale(v) * 2; }\n',
            'scale.cpp': 'int scale(int v) { return v; }\nint scale(float v) { return (int)(v * 10); }\n'}
    proto, use = 'int scale(float v);\n', '#include "calc.h"\nint use%s() { return twice(1.5f); }\n'
    code, out = moves(dict(calc, **{'a.cpp': proto + use % 'A', 'b.cpp': use % 'B'}), dict(calc, **{'a.cpp': use % 'A', 'b.cpp': proto + use % 'B'}))
    assert code == 1 and 'PROBLEM ambiguous [scale]' in out and 'function twice (calc.h:3) mentions scale' in out, out
    assert 'the one like prototype scale (a.cpp:1) was visible before it, now it is not visible (calc.h:3), in the translation unit of a.cpp' in out, out
    # a context chunk: the pragma goes from one unit's top to the other's
    rec = {'rec.h': '#pragma once\nstruct Rec { char c; int i; };\n'}
    pack, use = '#pragma pack(1)\n', '#include "rec.h"\nint size%s() { return sizeof(Rec); }\n'
    code, out = moves(dict(rec, **{'a.cpp': pack + use % 'A', 'b.cpp': use % 'B'}), dict(rec, **{'a.cpp': use % 'A', 'b.cpp': pack + use % 'B'}))
    assert code == 1 and 'PROBLEM context [#pragma pack]' in out, out
    # both units start with the pragma: the header is not blamed when code goes from one to the other
    code, out = moves(dict(rec, **{'a.cpp': pack + use % 'A' + more, 'b.cpp': pack + use % 'B'}), dict(rec, **{'a.cpp': pack + use % 'A', 'b.cpp': pack + use % 'B' + more}))
    assert code == 1 and 'for example function more (a.cpp:4)' in out and 'Rec' not in out.split('chunks per kind')[0], out


def test_fix2_moves_overloads_the_chunker_calls_declaration():
    assert [(c.kind, c.name) for c in chunks('int area(Shape *s);\nint area(Circle *c);\n')] == [('declaration', 'area')] * 2
    a, b = chunks('int area(Shape *s);\nint area(Circle *c) { return 0; }\n')
    assert tokdiff._signatures(a) != tokdiff._signatures(b) and tokdiff._signatures(a)[0][0] == 'function'
    assert tokdiff._signatures(chunks('int area(Circle *c);')[0]) == tokdiff._signatures(b)
    types = 'struct Shape { int id; };\nstruct Circle : Shape { int r; };\n'
    shapes = {'shapes.cpp': types + 'int area(Shape *s) { return 0; }\nint area(Circle *c) { return 3 * c->r * c->r; }\n'}
    use = ['int area(Shape *s);\n', 'int area(Circle *c);\n', 'int total(Circle *c) { return area(c); }\n']
    # the prototype of the better overload moves behind its user
    code, out = moves(dict(shapes, **{'use.cpp': types + ''.join(use)}), dict(shapes, **{'use.cpp': types + use[0] + use[2] + use[1]}))
    assert code == 1 and 'PROBLEM ambiguous [area]: function total (use.cpp:5) mentions area' in out, out
    assert 'the one like prototype area (use.cpp:4) was visible before it, now it is not visible (use.cpp:4)' in out, out
    # ... or into a header that the user does not include ("moves" knows that Shape is a type of the tree, so these
    # are prototypes for it and there is no init-order report; --allow for one would not hide the real problem)
    old = {'shapes.h': '#pragma once\n' + types + use[0] + use[1], 'shapes.cpp': '#include "shapes.h"\n' + shapes['shapes.cpp'][len(types):],
           'use.cpp': '#include "shapes.h"\n' + use[2]}
    new = {'shapes.h': '#pragma once\n' + types + use[0], 'circle.h': '#pragma once\n#include "shapes.h"\n' + use[1],
           'shapes.cpp': '#include "circle.h"\n' + shapes['shapes.cpp'][len(types):], 'use.cpp': '#include "shapes.h"\n' + use[2]}
    code, out = moves(old, new, '--allow', 'init-order:area')
    assert code == 1 and 'PROBLEM ambiguous [area]' in out and 'function total (use.cpp:2)' in out and nprob(out) == 1, out
    assert 'PROBLEM init-order' not in moves(old, new)[1]
    # where the type comes from outside the tree, the declaration may be a variable with a dynamic initialiser
    o, n = 'int g();\nint first = g();\nint area(Shape *s);\n', 'int g();\nint area(Shape *s);\nint first = g();\n'
    code, out = moves({'a.cpp': o}, {'a.cpp': n})
    assert code == 1 and 'PROBLEM init-order [area]' in out and 'a prototype, or a variable with a non-literal initialiser' in out, out
    assert moves({'a.cpp': 'struct Shape;\n' + o}, {'a.cpp': 'struct Shape;\n' + n})[0] == 0
    assert moves({'a.cpp': 'struct Shape;\nint Shape;\n' + o}, {'a.cpp': 'struct Shape;\nint Shape;\n' + n})[0] == 1    # also a variable
    assert moves(dict(shapes, **{'use.cpp': types + ''.join(use) + 'int z;\n'}), dict(shapes, **{'use.cpp': types + 'int z;\n' + ''.join(use)}))[0] == 0


def test_fix2_moves_names_made_by_macros():
    # the argument of a macro is the name that the chunk declares
    h = {'counter.h': '#pragma once\n#define COUNTER(name) static int name\n'}
    a, b = '#include "counter.h"\nCOUNTER(hits);\nvoid hitA() { ++hits; }\n', '#include "counter.h"\nCOUNTER(hits);\nvoid hitB() { ++hits; }\n'
    read = 'int readA() { return hits; }\n'
    code, out = moves(dict(h, **{'a.cpp': a + read, 'b.cpp': b}), dict(h, **{'a.cpp': a, 'b.cpp': b + read}))
    assert code == 1 and 'PROBLEM internal/macro [hits]' in out and 'function readA (a.cpp:4) mentions hits; it was after it (the declaration COUNTER (a.cpp:2)), now it is in another file (b.cpp:4)' in out, out
    free = 'int zero() { return 0; }\n'
    assert moves(dict(h, **{'a.cpp': a + read + free, 'b.cpp': b}), dict(h, **{'a.cpp': a + read, 'b.cpp': b + free}))[0] == 0
    # ... or it stands in the body of a macro that is the whole declarator
    h = {'counter.h': '#pragma once\n#define DECLARE_COUNTER static int hits\n'}
    a, b = a.replace('COUNTER(hits)', 'DECLARE_COUNTER'), b.replace('COUNTER(hits)', 'DECLARE_COUNTER')
    code, out = moves(dict(h, **{'a.cpp': a + read, 'b.cpp': b}), dict(h, **{'a.cpp': a, 'b.cpp': b + read}))
    assert code == 1 and 'PROBLEM internal/macro [hits]' in out, out
    # a pasting macro builds a name that is no token: nobody can say what its user reaches
    glue = {'glue.h': '#pragma once\n#define CALL(prefix, name) prefix##name()\n'}
    a, b = '#include "glue.h"\nstatic int load_fast() { return 1; }\n', '#include "glue.h"\nstatic int load_fast() { return 2; }\nint startB() { return load_fast(); }\n'
    start = 'int startA() { return CALL(load_, fast); }\n'
    old, new = dict(glue, **{'a.cpp': a + start, 'b.cpp': b}), dict(glue, **{'a.cpp': a, 'b.cpp': b + start})
    code, out = moves(old, new)
    assert code == 1 and 'CANNOT JUDGE CALL: a macro that pastes its arguments into a name' in out and 'OLD a.cpp:3, NEW b.cpp:4' in out, out
    assert nprob(out) == 0 and moves(old, new, '--allow-hazard', 'CALL')[0] == 0
    assert moves(old, old)[0] == 0                                                  # nothing moved: nothing to fear
    code, out = moves(dict(old, **{'c.cpp': 'int x;\nint y;\n'}), dict(old, **{'c.cpp': 'int y;\nint x;\n'}))
    assert code == 1 and 'CANNOT JUDGE CALL' in out, out                            # the declaration may be what moved
    assert run('same', tree(old), tree(dict(old, **{'a.cpp': a + '\n' + start})))[0] == 0   # "same" compares tokens: fine


def test_fix2_moves_incomplete_type():
    # delete on an incomplete type compiles (warning C4150) and skips the destructor
    node = ['struct Node;\n', 'struct Node { ~Node(); int v; };\n', 'void kill(Node *p) { delete p; }\n']
    code, out = moves({'a.cpp': ''.join(node)}, {'a.cpp': node[0] + node[2] + node[1]})
    assert code == 1 and 'PROBLEM ambiguous [Node]: function kill (a.cpp:3) mentions Node' in out, out
    assert 'the one like type Node (a.cpp:2) was visible before it, now it is not visible (a.cpp:2)' in out, out
    assert moves({'a.cpp': ''.join(node)}, {'a.cpp': node[0] + node[2] + node[1]}, '--allow', 'ambiguous:Node')[0] == 0
    # without a forward declaration too: an elaborated type specifier declares the type
    code, out = moves({'a.cpp': node[1] + 'void kill(struct Node *p) { delete p; }\n'}, {'a.cpp': 'void kill(struct Node *p) { delete p; }\n' + node[1]})
    assert code == 1 and 'PROBLEM ambiguous [Node]' in out, out
    # a C-style cast between incomplete classes is a reinterpret_cast
    cast = ['struct A;\nstruct B;\n', 'struct A { int a; };\nstruct X { int x; };\nstruct B : X, A { int b; };\n', 'A *up(B *p) { return (A *)p; }\n']
    code, out = moves({'a.cpp': ''.join(cast)}, {'a.cpp': cast[0] + cast[2] + cast[1]})
    assert code == 1 and 'PROBLEM ambiguous [A]' in out and 'PROBLEM ambiguous [B]' in out and nprob(out) == 2, out
    # a user in a header, the definition in another one: the order of the #includes
    hs = {'node.h': '#pragma once\n' + node[0] + node[1], 'kill.h': '#pragma once\n' + node[0] + 'inline void kill(Node *p) { delete p; }\n'}
    code, out = moves(dict(hs, **{'a.cpp': '#include "node.h"\n#include "kill.h"\n'}), dict(hs, **{'a.cpp': '#include "kill.h"\n#include "node.h"\n'}))
    assert code == 1 and 'PROBLEM ambiguous [Node]' in out, out
    # pure declarations mean the same with a complete and an incomplete type; one with "=" may not
    decls = 'void use(Node *p);\nextern Node *root;\nNode *find(int v);\n'
    assert moves({'a.h': node[0] + node[1] + decls}, {'a.h': node[0] + decls + node[1]})[0] == 0
    code, out = moves({'a.h': node[0] + node[1] + 'void use(Node *p = (Node *)base());\n'}, {'a.h': node[0] + 'void use(Node *p = (Node *)base());\n' + node[1]})
    assert code == 1 and 'PROBLEM ambiguous [Node]' in out, out
    code, out = moves({'a.h': node[0] + decls + node[1]}, {'a.h': decls + node[0] + node[1]})        # in front of the forward declaration
    assert code == 1 and 'the one like type_decl Node' in out, out
    # the users of a type keep it when they move to a file that includes its header
    h = {'node.h': '#pragma once\n' + node[0] + node[1]}
    assert moves(dict(h, **{'a.cpp': '#include "node.h"\n' + node[2] + 'int z;\n'}), dict(h, **{'a.cpp': '#include "node.h"\nint z;\n', 'b.cpp': '#include "node.h"\n' + node[2]}))[0] == 0


def test_fix2_moves_headers_outside_the_tree():
    a, b = '#include <scale_f.h>\n', '#include <scale_i.h>\nint other() { return Scale(7); }\n'
    half = 'float half(float x) { return Scale(x) / 2; }\n'
    # the chunk moves to a file with other #includes of headers that the tool does not read
    code, out = moves({'a.cpp': a + half, 'b.cpp': b}, {'a.cpp': a, 'b.cpp': b + half})
    assert code == 1 and 'PROBLEM include [<scale_f.h>]: <scale_f.h> is no longer included in front of 1 chunk, for example function half (a.cpp:2), now b.cpp:3' in out, out
    assert 'PROBLEM include [<scale_i.h>]: <scale_i.h> is now included in front of 1 chunk that came to another file' in out and nprob(out) == 2, out
    assert moves({'a.cpp': a + half, 'b.cpp': b}, {'a.cpp': a, 'b.cpp': b + half}, '--allow', '<scale_f.h>,include:<scale_i.h>')[0] == 0
    assert moves({'a.cpp': a + half, 'b.cpp': b}, {'a.cpp': a, 'b.cpp': a + b + half}, '--allow', '<scale_i.h>')[0] == 0
    # a file that repeats the #includes is fine, and so is a new #include for the chunks that stay in their file
    assert moves({'a.cpp': a + half + 'int z;\n'}, {'a.cpp': a + 'int z;\n', 'c.cpp': a + half})[0] == 0
    assert moves({'a.cpp': a + half}, {'a.cpp': a + '#include <more.h>\n' + half})[0] == 0
    # ... but not one that is gone, or that now stands behind the chunk
    code, out = moves({'a.cpp': a + '#include <more.h>\n' + half}, {'a.cpp': a + half})
    assert code == 1 and 'PROBLEM include [<more.h>]' in out and 'is no longer included in front of 1 chunk' in out, out
    assert moves({'a.cpp': a + half + 'int z;\n'}, {'a.cpp': half + a + 'int z;\n'})[0] == 1
    # through a header of the tree: the unit the chunk comes to has the same headers in front of it
    g = {'game.h': '#pragma once\n#include <engine.h>\nint Scale(int v);\n'}
    assert moves(dict(g, **{'a.cpp': '#include "game.h"\n' + half + 'int z;\n'}), dict(g, **{'a.cpp': '#include "game.h"\nint z;\n', 'b.cpp': '#include "game.h"\n' + half}))[0] == 0
    code, out = moves(dict(g, **{'a.cpp': '#include "game.h"\n' + half + 'int z;\n'}),
                      dict(g, **{'a.cpp': '#include "game.h"\nint z;\n', 'b.cpp': '#include <windows.h>\n#include "game.h"\n' + half}))
    assert code == 1 and 'PROBLEM include [<windows.h>]' in out and nprob(out) == 1, out
    assert 'in front of 2 chunks that came to another file or translation unit' in out, out    # half(), and game.h's prototype as b.cpp sees it


def test_fix2_functions_hidden_linkage():
    def swap(a, b):
        """Two files, each with its own helper; NEW swaps the two bodies."""
        old = {'a.cpp': a % 'v + 1', 'b.cpp': b % 'v * 2'}
        return tree(old), tree({'a.cpp': a % 'v * 2', 'b.cpp': b % 'v + 1'})
    forms = ['static int helper(int v);\nint useX(int v) { return helper(v); }\nint helper(int v) { return %s; }\n',     # an earlier prototype
             '#define LOCAL static\nLOCAL int helper(int v) { return %s; }\n',                                          # a macro
             '#ifdef X\nstatic int helper(int v);\n#endif\nint helper(int v) { return %s; }\n',                          # inside a conditional block
             'namespace { int helper(int v); }\nnamespace { int helper(int v) { return %s; } }\n']
    for form in forms:
        old, new = swap(form.replace('useX', 'useA'), form.replace('useX', 'useB'))
        code, out = run('functions', old, new)
        assert code == 1 and '2 changed' in out and 'CHANGED body: function helper (a.cpp:' in out and 'CHANGED body: function helper (b.cpp:' in out, out
        assert run('functions', old, new, '--expect-changed', '')[0] == 1
        assert run('functions', old, new, '--expect-changed', 'a.cpp:helper')[0] == 1
        assert run('functions', old, new, '--expect-changed', 'a.cpp:helper,b.cpp:helper')[0] == 0
        assert run('functions', old, old)[0] == 0
    # external functions are still matched across files
    old, new = swap('int helperA(int v) { return %s; }\nint f(int v) { return v; }\n', 'int helperB(int v) { return %s; }\n')
    assert run('functions', tree({'a.cpp': 'int f(int v) { return v; }\nint g() { return 1; }\n', 'b.cpp': 'int h() { return 2; }\n'}),
               tree({'a.cpp': 'int g() { return 1; }\n', 'b.cpp': 'int h() { return 2; }\nint f(int v) { return v; }\n'}))[0] == 0


def test_fix2_rename_field_reached_without_a_dot():
    def both(map_text, text, *opts):
        root = tree({'a.cpp': text})
        code, out = run('rename', mapfile(map_text), root, *opts)
        with open(os.path.join(root, 'a.cpp')) as f:
            after = f.read()
        code2, out2 = run('rename-check', mapfile(map_text), tree({'a.cpp': text}), root, *opts)
        return code, out, after, code2, out2
    # a plain mention in a macro body is the field where the macro is used in a member function
    text = 'int x = 100;\nstruct P {\n\tint x;\n\tint get();\n};\n#define CUR x\nint P::get() { return CUR; }\nint globalX() { return x; }\n'
    code, out, after, code2, out2 = both('field x fx\n', text)
    assert code == 1 and 'CANNOT JUDGE x: the map renames it as a field and as another name differently, and here it stands in a #define' in out, out
    assert after == text and 'OLD a.cpp:6' in out and code2 == 1 and 'CANNOT JUDGE x' in out2, out + out2
    code, out, after, code2, out2 = both('field x fx\n', text, '--allow-hazard', 'x')
    assert code == 0 and 'int fx;' in after and '#define CUR x\n' in after and code2 == 0, out + out2
    # ... and the initialiser of a static data member is read inside the class
    text = 'int base = 100;\nstruct P {\n\tinline static int base = 5;\n\tstatic int total;\n};\nint P::total = base * 2;\n'
    code, out, after, code2, out2 = both('field base fbase\n', text)
    assert code == 1 and 'CANNOT JUDGE base' in out and 'in the definition of a member function or of a static member' in out and 'OLD a.cpp:6' in out, out
    assert after == text and code2 == 1, out2
    for member in ('P P::origin(base, 2);\n', 'template <class T> int Q<T>::total = base;\n', 'METHOD(P, get) { return base; }\n#define METHOD(c, n) int c::n()\n'):
        code, out, after, code2, out2 = both('field base fbase\n', text.replace('int P::total = base * 2;\n', member))
        assert code == 1 and 'CANNOT JUDGE base' in out and code2 == 1, (member, out)
    # a macro parameter is renamed like any other name; after "." it would wrongly get the name of the field
    text = 'struct P { int x; };\nint x;\n#define AT(x) table[x]\n#define OF(p) (p)->x\nint f(P *p) { return AT(x) + OF(p); }\n'
    code, out, after, code2, out2 = both('field x fx\nnonfield x gx\n', text)
    assert code == 0 and code2 == 0 and '#define AT(gx) table[gx]\n#define OF(p) (p)->fx\n' in after and 'AT(gx) + OF(p)' in after, out + out2
    code, out, after, code2, out2 = both('field x fx\nnonfield x gx\n', text.replace('#define OF(p) (p)->x', '#define OF(p, x) (p).x'))
    assert code == 1 and 'CANNOT JUDGE x' in out and 'a macro parameter after "." or "->" is no field' in out, out
    code, out, after, code2, out2 = both('field x fx\n', 'struct P { int x; };\n#if x\n#endif\n')
    assert code == 1 and 'here it stands in a #if' in out, out
    assert both('x fx\n', 'int x = 100;\nstruct P {\n\tint x;\n\tint get();\n};\n#define CUR x\nint P::get() { return CUR; }\n')[0] == 0    # one name for all


def test_fix2_rename_pragma_words_and_strings():
    def both(map_text, text, *opts):
        root = tree({'a.cpp': text})
        code, out = run('rename', mapfile(map_text), root, *opts)
        with open(os.path.join(root, 'a.cpp')) as f:
            after = f.read()
        return (code, out, after) + run('rename-check', mapfile(map_text), tree({'a.cpp': text}), root, *opts)
    text = ('#define PACKED_BEGIN __pragma(pack(push, 1))\n#define PACKED_END __pragma(pack(pop))\nint push(int v) { return v + 1; }\n'
            'PACKED_BEGIN\nstruct Header { char tag; int size; };\nPACKED_END\n__pragma(warning(push))\nint f() { return push(1); }\n__pragma(warning(pop))\n')
    code, out, after, code2, out2 = both('push push_item\n', text)
    assert code == 1 and after == text and code2 == 1, out + out2
    assert 'CANNOT JUDGE push: the name also stands in __pragma( ) or _Pragma( ) in a #define, where the tool does not rename' in out and 'OLD a.cpp:1' in out, out
    assert 'CANNOT JUDGE push: the name also stands in __pragma( ) or _Pragma( ), where the tool does not rename' in out and 'OLD a.cpp:7' in out, out
    # accepted: the words of the pragmas keep their spelling
    code, out, after, code2, out2 = both('push push_item\n', text, '--allow-hazard', 'push')
    assert code == 0 and code2 == 0 and '     2  push push_item' in out, out + out2
    assert after == text.replace('int push(', 'int push_item(').replace('return push(1)', 'return push_item(1)'), after
    occ = [t.text for t, _, _, _ in tokdiff.occurrences(lx('__pragma(pack(push, n)) int push; _Pragma("pack(push)") int n;\n#define P __pragma(pack(push))\n')[0])[0]]
    assert occ == ['__pragma', 'int', 'push', '_Pragma', 'int', 'n', 'P', '__pragma'], occ
    # the arguments of a macro that leads to __pragma( ) are words of a pragma too
    text = '#define PRAGMA(x) __pragma(x)\nPRAGMA(pack(push, 1))\nstruct W { char c; int i; };\nPRAGMA(pack(pop))\nint push;\n'
    code, out, after, code2, out2 = both('push push_item\n', text)
    assert code == 1 and after == text and 'CANNOT JUDGE push: the name also stands in the arguments of a macro that hands them to __pragma( )' in out, out
    # a string of a pragma that names the renamed macro
    text = ('#define LIMIT 10\nint a[LIMIT];\n#pragma push_macro("LIMIT")\n#undef LIMIT\n#define LIMIT 20\nint b[LIMIT];\n'
            '#pragma pop_macro("LIMIT")\nint c[LIMIT];\n')
    code, out, after, code2, out2 = both('LIMIT MAX_ITEMS\n', text)
    assert code == 1 and after == text and code2 == 1, out + out2
    assert 'CANNOT JUDGE LIMIT: the name also stands in a string of a #pragma, where the tool does not rename' in out and 'OLD a.cpp:3, OLD a.cpp:7' in out, out
    code, out, after, code2, out2 = both('LIMIT MAX_ITEMS\n', '__pragma(push_macro("LIMIT"))\nint LIMIT;\n')
    assert code == 1 and 'CANNOT JUDGE LIMIT' in out, out
    assert both('LIMIT MAX_ITEMS\n', '#pragma message("no limit")\nint LIMIT;\n')[0] == 0        # another word


def kind_of(src):
    (c,) = chunks(src)
    return c.kind


def test_fix3_white_space_is_ascii_only():
    # 0x85 and 0xA0 are bytes of UTF-8 letters, not blanks: a comment that ends in one, a name in a map
    old, new = b'int tempo; // voil\xc3\xa0\n/* prix: 5 \xc3\xa0\n   fin */\n', b'int tempo; // voil\xc3\x85\n/* prix: 5 \xc3\x85\n   fin */\n'
    code, out = same(old, new)
    assert code == 1 and 'DIFFERENT a.cpp' in out, out
    assert same(old, old.replace(b'\xa0\n', b'\xa0 \t\r\n'))[0] == 0                      # ASCII blanks at the end still do not count
    assert [t.text for t in lx(b'// a\xc2\xa0\n/* b\xc2\x85 */')[0]] == ['// a\xc2\xa0', '/* b\xc2\x85 */']
    src = {'a.cpp': b'int prix_\xc3\xa0 = 1;\nint f() { return prix_\xc3\xa0; }\nint prix_\xc3 = 2;\n'}
    root = tree(src)
    code, out = run('rename', mapfile(b'prix_\xc3\xa0 price # the letter ends in 0xA0\n'), root)
    assert code == 0 and '2 tokens in 1 file renamed' in out, out
    with open(os.path.join(root, 'a.cpp'), 'rb') as f:
        assert f.read() == b'int price = 1;\nint f() { return price; }\nint prix_\xc3 = 2;\n'
    assert [(r.old, r.new) for r in tokdiff.parse_map(mapfile(b'\xef\xbb\xbfa\xc3\x85b c\r\nmember\td\x0be\n'))] == [('a\xc3\x85b', 'c'), ('d', 'e')]
    code, out = run('rename', mapfile(b'a\xc2\xa0b c d\n'), tree(src))                   # three words: no rule
    assert code == 2 and 'expected "Old New"' in out, out
    # names are joined by token kind: two identifiers stay two, whatever their last byte is
    assert tokdiff._join(lx(b'A<x\xc2\xa0 y>::f')[0]) != tokdiff._join(lx(b'A<x\xc2\xa0y>::f')[0])
    # Ctrl-Z ends the file for some compilers: a comment with one cannot simply go
    code, out = same('int live() { return 1; }\n// old dump \x1a\nint after() { return 2; }\n',
                     'int live() { return 1; }\nint after() { return 2; }\n', '--ignore-comments')
    assert code == 1 and 'CANNOT JUDGE OLD a.cpp:2: control character 0x1A' in out, out


def test_fix3_prototype_needs_a_proof():
    # nothing here proves a parameter list: each of these is, or can be, a variable with an initialiser
    for src in ['Foo x(int{g()});', 'Foo x(float(a) * float(b));', 'Foo x(not a);', 'Foo x(a and b);', 'Foo x(a or b, c);',
                'Foo x(compl a);', 'Foo x(a > b);', 'Foo x(a < b > c);', 'Foo x(a < b, c > d);', 'Foo x(int(a) < b);',
                'Foo x(int(a * b));', 'Foo x(int(a), g());', 'Foo x(int(a));', 'Foo x(unsigned(a) + 1);', 'Foo x(long long(a));',
                'Foo x(unsigned int(a));', 'Foo x(v...);', 'Foo x(a * (int)b);', 'Foo x(c * (a)(int)b);', 'Foo x(a = b<c, int>());',
                'Foo x(typename T::type(v));', 'Foo x(T::value);', 'Foo x(a<int>::value);', 'Foo x(g<int>(b));', 'Foo x(auto(v));',
                'Foo x(decltype(a)(b));', 'Foo x(sizeof(int) * n);', 'Foo x([](int v) { return v; });', 'Foo x(wrap([](int v) { return v; }));',
                'Foo x(requires(int v) { v; });', 'Foo x(T{});', 'Foo x(T());', 'Foo x(co_await a);', 'Foo x(a * b);', 'Foo x(a && b);',
                'Foo x(A(B(c)));', 'Foo x(offsetof(struct S, m));', 'Foo x(va_arg(ap, int));', 'Foo x(g(a)(int(b)));', 'Foo x(a xor b);',
                'Foo x(int(a)(b));', 'Foo x(int(*a));', 'Foo x(a < int(b) > c);', 'Foo x(a < (int)b > c);', 'Foo x(a < b, int(c) > d);',
                'Foo x(f(int(a)) * b);', 'Foo x(a, int(b), c);', 'Foo x(a < b >> c);', 'Foo x(Shape *s);', 'Foo x(vec<Item> v);']:
        assert kind_of(src) == 'declaration', (src, kind_of(src))
    # one argument that no expression can be
    for src in ['int f(int);', 'int f(void);', 'int f(unsigned long long x);', 'int f(const Foo &a);', 'int f(Foo const &a);',
                'int f(struct S *s);', 'int f(std::vector<int> v);', 'int f(std::map<std::string, int> m);', 'int f(int (*cb)(int));',
                'int f(std::function<void(int)> cb);', 'int f(T... args);', 'Foo f(...);', 'int f(Foo *a, Foo *b, int n);',
                'int f(std::string name, bool flag = true);', 'int f(int a[3]);', 'int f(int &&r);', 'int f(auto x);',
                'int f(typename T::type v);', 'int f(std::vector<int>::iterator it);', 'int f(int a = g<b, c>(1), int d = 2);',
                'int f(Foo a = Foo(1, 2));', 'int f(std::unique_ptr<Foo> p, int n);', 'int f(Bar(int));', 'void f(a * b);']:
        assert kind_of(src) == 'prototype', (src, kind_of(src))
    P = tokdiff._params
    assert P(lx('a < b, int > c')[0]) == (True, False) and P(lx('a < b, c > d')[0]) == (False, False) and P(lx('a + b')[0]) == (False, True)
    assert P(lx('Shape *s')[0]) == (False, False) and P(lx('Shape *s')[0], {'Shape'}) == (True, False)
    assert P(lx('bbRef<Rooms> r')[0], {'Rooms'}) == (True, False) and P(lx('Rooms::count')[0], {'Rooms'}) == (False, False)
    assert P(lx('Rooms(a)')[0], {'Rooms'}) == (False, False) and P(lx('Rooms<int>::n * b')[0], {'Rooms'}) == (False, False)
    # the testers' cases: start-up order of what looked like prototypes
    h = 'struct Foo { Foo(int); };\nint g();\nint h();\n'
    code, out = moves({'a.h': h, 'a.cpp': '#include "a.h"\nFoo x(int{g()});\nFoo y(int{h()});\n'},
                      {'a.h': h, 'a.cpp': '#include "a.h"\nFoo y(int{h()});\nFoo x(int{g()});\n'})
    assert code == 1 and 'PROBLEM init-order [y]' in out and 'is now initialised before declaration x' in out, out
    h = 'struct Foo { Foo(float); };\nextern float a, b;\nfloat ga();\n'
    code, out = moves({'a.h': h, 'a.cpp': '#include "a.h"\nfloat a = ga();\nfloat b = ga();\nFoo x(float(a) * float(b));\n'},
                      {'a.h': h, 'a.cpp': '#include "a.h"\nFoo x(float(a) * float(b));\nfloat a = ga();\nfloat b = ga();\n'})
    assert code == 1 and 'PROBLEM init-order [x]' in out and 'is now initialised before variable a' in out, out
    h = 'struct Foo { Foo(bool); };\nextern bool a;\nbool ga();\n'
    code, out = moves({'a.h': h, 'a.cpp': '#include "a.h"\nbool a = ga();\nFoo x(not a);\n'},
                      {'a.h': h, 'a.cpp': '#include "a.h"\nFoo x(not a);\nbool a = ga();\n'})
    assert code == 1 and 'PROBLEM init-order [x]' in out, out
    # "moves" knows the types of the tree: a prototype with one may change its place among the start-up variables
    h = 'struct Rooms;\ntemplate <class T> struct bbRef { T *p; };\nint g();\n'
    o, n = 'int first = g();\nint Adjacent(bbRef<Rooms> a, bbRef<Rooms> b);\n', 'int Adjacent(bbRef<Rooms> a, bbRef<Rooms> b);\nint first = g();\n'
    assert moves({'a.h': h, 'a.cpp': '#include "a.h"\n' + o}, {'a.h': h, 'a.cpp': '#include "a.h"\n' + n})[0] == 0
    code, out = moves({'a.h': h + 'extern int Rooms;\n', 'a.cpp': '#include "a.h"\n' + o}, {'a.h': h + 'extern int Rooms;\n', 'a.cpp': '#include "a.h"\n' + n})
    assert code == 1 and 'PROBLEM init-order [Adjacent]' in out, out                     # Rooms is a variable too: "a < Rooms > b"
    o, n = (x.replace('bbRef<Rooms> a, bbRef<Rooms> b', 'bbRef<Rooms>::count * a') for x in (o, n))      # a product, as far as one can see
    assert moves({'a.h': h, 'a.cpp': '#include "a.h"\n' + o}, {'a.h': h, 'a.cpp': '#include "a.h"\n' + n})[0] == 1
    # ... and the macros: one among the arguments can be an operator, one in the head a "*"
    for macro, decl in (('#define TIMES *\n', 'Foo x(a TIMES b);\n'), ('#define PTR *\n', 'void PTR p(g());\n')):
        o, n = macro + 'int g();\nint a = g();\n' + decl, macro + 'int g();\n' + decl + 'int a = g();\n'
        code, out = moves({'a.cpp': o}, {'a.cpp': n})
        assert code == 1 and 'PROBLEM init-order' in out and 'is now initialised before variable a' in out, (decl, out)
    o, n = 'int g();\nint a = g();\nFoo x(Bar a, Bar b);\n', 'int g();\nFoo x(Bar a, Bar b);\nint a = g();\n'
    assert moves({'a.cpp': o}, {'a.cpp': n})[0] == 0                                     # two names in a row, no macro: a prototype


def test_fix3_moves_repeat():
    # a header without guard that one unit includes twice: its chunks stand at two places
    a = '#include "level.h"\nint first() { return LEVEL; }\n#include "level.h"\nint second() { return LEVEL; }\n'
    old = {'level.h': '#undef LEVEL\n#define LEVEL 1\n#undef LEVEL\n#define LEVEL 2\n', 'a.cpp': a}
    new = {'level.h': '#undef LEVEL\n#define LEVEL 2\n#undef LEVEL\n#define LEVEL 1\n', 'a.cpp': a}
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM repeat [level.h]: the translation unit a.cpp includes level.h more than once' in out, out
    assert 'chunk 2 is "#define LEVEL 1" (level.h:2) in OLD and "#define LEVEL 2" (level.h:2) in NEW' in out, out
    assert moves(old, old)[0] == 0 and moves(old, new, '--allow', 'level.h')[0] == 0
    assert moves(old, dict(old, **{'a.cpp': a.replace('{ return', '{\n    return')}))[0] == 0     # the same expansion, reformatted
    # with the header included once the order inside it was always seen
    code, out = moves(dict(old, **{'a.cpp': a.replace('#include "level.h"\nint second', 'int second')}),
                      dict(new, **{'a.cpp': a.replace('#include "level.h"\nint second', 'int second')}))
    assert code == 1 and 'PROBLEM internal/macro [LEVEL]' in out and 'repeat' not in out, out
    # a chunk that changes its place between the two expansions; a state that depends on how often the file was read
    step = {'step.h': '#ifdef ONCE\n#define V 2\n#else\n#define ONCE\n#define V 1\n#endif\n'}
    parts = ['#include "step.h"\n', 'int one() { return V; }\n', '#include "step.h"\n', '#include "step.h"\n', 'int two() { return V; }\n']
    code, out = moves(dict(step, **{'a.cpp': ''.join(parts)}), dict(step, **{'a.cpp': ''.join(parts[i] for i in (0, 2, 1, 3, 4))}))
    assert code == 1 and 'PROBLEM repeat [step.h]' in out, out
    # a guard on one side only, a unit that exists on one side only, a file that includes itself
    code, out = moves(old, dict(old, **{'level.h': '#pragma once\n' + old['level.h']}))
    assert code == 1 and 'PROBLEM repeat [level.h]' in out and 'PROBLEM guard [level.h]' in out, out
    code, out = moves(old, {'level.h': old['level.h'], 'b.cpp': a})
    assert code == 1 and 'no translation unit of that name on the other side' in out, out
    loop = {'a.cpp': '#include "loop.h"\nint z;\n', 'loop.h': 'int a;\n#include "back.h"\nint b;\n', 'back.h': '#include "loop.h"\n'}
    code, out = moves(loop, dict(loop, **{'loop.h': 'int b;\n#include "back.h"\nint a;\n'}))
    assert code == 1 and 'PROBLEM repeat [loop.h]' in out, out
    # a header with a guard is read once: nothing to report
    g = {'g.h': '#pragma once\nint f();\nint h();\n', 'a.cpp': '#include "g.h"\nint x;\n#include "g.h"\nint y;\n'}
    assert moves(g, dict(g, **{'g.h': '#pragma once\nint h();\nint f();\n'}))[0] == 0


def test_fix3_moves_include_lines_change_sides():
    # the same #include line on both sides, and a chunk that is now behind it
    o = 'int min(int a, int b);\nint user(int i, int j) { return min(i++, j); }\n#include <windows.h>\nint tail;\n'
    n = 'int min(int a, int b);\n#include <windows.h>\nint user(int i, int j) { return min(i++, j); }\nint tail;\n'
    code, out = moves({'a.cpp': o}, {'a.cpp': n})
    assert code == 1 and 'PROBLEM include [<windows.h>]: the #include of <windows.h> stood behind 1 chunk and now stands in front, for example function user' in out, out
    assert nprob(out) == 1 and moves({'a.cpp': o}, {'a.cpp': n}, '--allow', '<windows.h>')[0] == 0
    code, out = moves({'a.cpp': n}, {'a.cpp': o})                                        # the reverse was reported before
    assert code == 1 and '<windows.h> is no longer included in front of 1 chunk' in out, out
    # through a header: the line stands in w.h, the chunk in the file that includes w.h
    w = {'w.h': '#pragma once\n#include <windows.h>\n'}
    code, out = moves(dict(w, **{'a.cpp': 'int user() { return min(1, 2); }\n#include "w.h"\nint tail;\n'}),
                      dict(w, **{'a.cpp': '#include "w.h"\nint user() { return min(1, 2); }\nint tail;\n'}))
    assert code == 1 and 'PROBLEM include [<windows.h>]' in out and 'now stands in front' in out, out
    # pshpack1.h / poppack.h: the set of header names in front of the struct is the same, the layout is not
    m = {'m.cpp': '#include "a.h"\nint s = sizeof(A);\n'}
    o = '#include <pshpack1.h>\nstruct A { char c; int i; };\n#include <poppack.h>\nstruct B { char c; int i; };\n'
    n = '#include <pshpack1.h>\n#include <poppack.h>\nstruct A { char c; int i; };\nstruct B { char c; int i; };\n'
    code, out = moves(dict(m, **{'a.h': o}), dict(m, **{'a.h': n}))
    assert code == 1 and 'PROBLEM include [<poppack.h>]' in out and 'for example type A (a.h:2), now a.h:3' in out and nprob(out) == 1, out
    # ... nor is it where the header was in front already: how often such a file is included counts
    o = ('#include <pshpack1.h>\nstruct X { char c; int i; };\n#include <poppack.h>\n#include <pshpack1.h>\nstruct A { char c; int i; };\n'
         '#include <poppack.h>\n')
    n = '#include <pshpack1.h>\nstruct X { char c; int i; };\n#include <poppack.h>\n#include <pshpack1.h>\n#include <poppack.h>\n#include "b.h"\n'
    code, out = moves(dict(m, **{'a.h': o}), dict(m, **{'a.h': n, 'b.h': 'struct A { char c; int i; };\n'}))
    assert code == 1 and 'PROBLEM reinclude [<poppack.h>]: <poppack.h> is not included equally often in front of 1 chunk in OLD and NEW' in out, out
    assert 'for example type A (a.h:5), now b.h:1 (1 time in OLD, 2 in NEW)' in out and 'include guard, which the tool cannot see' in out, out
    assert nprob(out) == 1 and moves(dict(m, **{'a.h': o}), dict(m, **{'a.h': n, 'b.h': 'struct A { char c; int i; };\n'}), '--allow', 'reinclude:<poppack.h>')[0] == 0
    # the second pair goes away with the struct: a line on one side only, behind code of its file
    n = '#include <pshpack1.h>\nstruct X { char c; int i; };\n#include <poppack.h>\n#include "b.h"\n'
    code, out = moves(dict(m, **{'a.h': o}), dict(m, **{'a.h': n, 'b.h': 'struct A { char c; int i; };\n'}))
    assert code == 1 and 'include <pshpack1.h> (a.h:4) in OLD stands after type X (a.h:2) and has no counterpart in NEW' in out, out
    assert 'PROBLEM reinclude [<pshpack1.h>]' in out and '(2 times in OLD, 1 in NEW)' in out, out
    # the line moves the other way: it stood in front and now stands behind, another one of its name stays in front
    o = '#include <pshpack1.h>\nstruct X { int i; };\n#include <pshpack1.h>\nstruct A { char c; int i; };\n'
    n = '#include <pshpack1.h>\nstruct X { int i; };\nstruct A { char c; int i; };\n#include <pshpack1.h>\n'
    code, out = moves({'a.h': o}, {'a.h': n})
    assert code == 1 and 'PROBLEM reinclude [<pshpack1.h>]' in out and 'for example type A (a.h:4), now a.h:3 (2 times in OLD, 1 in NEW)' in out, out
    # two headers that include the same file and whose order changed: no change if that file has an include guard.
    # The standard says so for its headers (not for <cassert>); for any other file the tool cannot see it
    for h, want in (('<vector>', 0), ('<cstdio>', 0), ('<cassert>', 1), ('"engine.h"', 1), ('<pshpack1.h>', 1)):
        hs = {'t.h': '#pragma once\n#include %s\nint T();\n' % h, 'f.h': '#pragma once\n#include %s\nint F();\n' % h}
        old, new = (dict(hs, **{'a.cpp': '#include "%s.h"\n#include "%s.h"\nint z;\n' % order}) for order in (('t', 'f'), ('f', 't')))
        code, out = moves(old, new)
        assert code == want and nprob(out) == want and ('PROBLEM reinclude [%s]' % h in out) == bool(want), (h, out)
        assert 'in front of 2 chunks' in out or not want, out
        assert moves(old, new, '--allow', 'reinclude:' + h)[0] == 0
    # a chunk that comes to a file which includes the header once more; one that finds it as often as before
    old = {'e.h': '#pragma once\n#include "engine.h"\n', 'a.cpp': '#include "e.h"\nint f() { return 1; }\nint g() { return 2; }\n'}
    code, out = moves(old, dict(old, **{'a.cpp': '#include "e.h"\nint f() { return 1; }\n', 'b.cpp': '#include "e.h"\n#include "engine.h"\nint g() { return 2; }\n'}))
    assert code == 1 and 'PROBLEM reinclude ["engine.h"]' in out and 'for example function g (a.cpp:3), now b.cpp:3 (1 time in OLD, 2 in NEW)' in out, out
    assert moves(old, dict(old, **{'a.cpp': '#include "e.h"\nint f() { return 1; }\n', 'b.cpp': '#include "e.h"\nint g() { return 2; }\n'}))[0] == 0
    # ... and a new line is free for the chunks of its file
    assert moves({'a.cpp': '#include <a.h>\nint z;\n'}, {'a.cpp': '#include <a.h>\n#include <b.h>\nint z;\n'})[0] == 0


def test_fix3_includes_inside_blocks():
    # a file that is included inside a function body holds statements, whatever its chunks look like
    a = 'extern int ready, total;\nint step() {\n#include "body.h"\n  return total;\n}\n'
    o = 'if (ready) { total = total + 1; }\nif (ready) { total = total * 2; }\n'
    n = 'if (ready) { total = total * 2; }\nif (ready) { total = total + 1; }\n'
    code, out = moves({'a.cpp': a, 'body.h': o}, {'a.cpp': a, 'body.h': n})
    assert code == 1 and 'PROBLEM include [body.h]: body.h is included inside a block (a.cpp:3)' in out, out
    code, out = run('functions', tree({'a.cpp': a, 'body.h': o}), tree({'a.cpp': a, 'body.h': n}))
    assert code == 1 and 'CANNOT JUDGE body.h: it is included inside a block (a.cpp:3)' in out, out
    assert run('functions', tree({'a.cpp': a, 'body.h': o}), tree({'a.cpp': a, 'body.h': n}), '--allow-hazard', 'body.h')[0] == 0
    f = 'void g(int);\nvoid f() {\n#include "%s"\n}\n'
    code, out = run('functions', tree({'a.cpp': f % 'body.h', 'body.h': 'g(1);\n'}), tree({'a.cpp': f % 'body.h', 'body.h': 'g(2);\n'}))
    assert code == 1 and 'CANNOT JUDGE body.h' in out, out
    # ... and one without a C/C++ extension is not read at all
    code, out = run('functions', tree({'a.cpp': f % 'body.inc', 'body.inc': 'g(1);\n'}), tree({'a.cpp': f % 'body.inc', 'body.inc': 'g(2);\n'}))
    assert code == 1 and 'CANNOT JUDGE body.inc: an #include names this file' in out, out
    code, out = run('functions', tree({'a.cpp': f % 'body.inc', 'notes.txt': 'a'}), tree({'a.cpp': f % 'body.inc', 'notes.txt': 'b'}))
    assert code == 0 and 'other file, not part of the verdict: notes.txt' in out, out
    # a file included inside a namespace: its helper() is detail::helper()
    a = 'namespace detail {\n#include "impl.h"\n}\n%sint user() { return detail::helper() * 10 + helper(); }\n'
    old = {'a.cpp': a % 'int helper() { return 2; }\n', 'impl.h': 'int helper() { return 1; }\n'}
    new = {'a.cpp': a % 'int helper() { return 1; }\n', 'impl.h': 'int helper() { return 2; }\n'}
    code, out = moves(old, new)
    assert code == 1 and 'PROBLEM include [impl.h]' in out, out
    code, out = run('functions', tree(old), tree(new))
    assert code == 1 and 'CANNOT JUDGE impl.h' in out and '2 changed' in out, out
    # unchanged, such a file is no problem; and what it includes goes the same way
    assert moves(old, dict(old, **{'a.cpp': old['a.cpp'] + 'int more;\n'}))[0] == 1 and moves(old, old)[0] == 0
    assert moves(dict(old, **{'b.cpp': 'int z;\nint w;\n'}), dict(old, **{'b.cpp': 'int w;\nint z;\n'}))[0] == 0
    deep = {'a.cpp': 'extern "C" {\n#include "api.h"\n}\n', 'api.h': '#include "types.h"\nint api(T t);\n', 'types.h': 'typedef int T;\ntypedef int U;\n'}
    code, out = moves(deep, dict(deep, **{'types.h': 'typedef int U;\ntypedef int T;\n'}))
    assert code == 1 and 'PROBLEM include [types.h]' in out, out
    viainc = {'a.cpp': '#include "all.inc"\nint z;\n', 'all.inc': '#include "vals.h"\n', 'vals.h': 'int a = f();\nint b = g();\n'}
    code, out = moves(viainc, dict(viainc, **{'vals.h': 'int b = g();\nint a = f();\n'}))
    assert code == 1 and 'PROBLEM include [vals.h]' in out, out
    # the #include inside a chunk names another file once the chunk has moved
    old = {'x/a.cpp': 'int step() {\n#include "body.h"\n}\n', 'x/body.h': 'return 1;\n', 'y/body.h': 'return 2;\n', 'y/b.cpp': 'int z;\n'}
    new = {'x/a.cpp': '', 'x/body.h': 'return 1;\n', 'y/body.h': 'return 2;\n', 'y/b.cpp': 'int z;\nint step() {\n#include "body.h"\n}\n'}
    code, out = moves(old, new)
    assert code == 1 and 'holds an #include that named x/body.h in OLD and names y/body.h in NEW' in out, out
    code, out = run('functions', tree(old), tree(new))
    assert code == 1 and 'CHANGED the file that an #include inside it names: function step' in out, out
    # an #include without a header name: which file?
    comp = {'a.cpp': '#define BODY "level.h"\n#include BODY\nint z;\nint w;\n', 'level.h': 'static int n;\n'}
    code, out = moves(comp, dict(comp, **{'a.cpp': '#define BODY "level.h"\n#include BODY\nint w;\nint z;\n'}))
    assert code == 1 and 'CANNOT JUDGE OLD a.cpp:2: #include BODY has no header name' in out, out
    assert moves(comp, comp)[0] == 0
    f = {'a.cpp': '#define BODY "b.h"\nvoid f() {\n#include BODY\n}\nint z;\n', 'b.h': 'g(1);\n'}
    code, out = run('functions', tree(f), tree(dict(f, **{'b.h': 'g(2);\n'})))
    assert code == 1 and 'inside a block has no header name' in out, out


def test_fix3_macros_of_included_files_without_extension():
    inc = '#define STR(x) #x\n'
    code, out = run('same', tree({'m.inc': inc, 'a.cpp': '#include "m.inc"\nconst char *s = STR(a+b);\n'}),
                    tree({'m.inc': inc, 'a.cpp': '#include "m.inc"\nconst char *s = STR(a + b);\n'}))
    assert code == 1 and 'CANNOT JUDGE STR' in out and 'DIFFERENT a.cpp' not in out, out
    # through a second such file, and in a subdirectory
    files = {'defs/m.inc': '#include "deep.inc"\n', 'defs/deep.inc': inc, 'a.cpp': '#include "defs/m.inc"\nconst char *s = STR(a+b);\n'}
    code, out = run('same', tree(files), tree(dict(files, **{'a.cpp': files['a.cpp'].replace('a+b', 'a + b')})))
    assert code == 1 and 'CANNOT JUDGE STR' in out, out
    # a file that no #include names is not code
    files = {'notes.txt': inc, 'a.cpp': 'const char *s = STR(a+b);\n'}
    assert run('same', tree(files), tree(dict(files, **{'a.cpp': 'const char *s = STR(a + b);\n'})))[0] == 0
    # "moves": a macro of such a file can hide "static"
    files = {'m.inc': '#define LOCAL static\n', 'a.cpp': '#include "m.inc"\nLOCAL int n;\nint get() { return n; }\n', 'b.cpp': 'int z;\n'}
    code, out = moves(files, dict(files, **{'a.cpp': '#include "m.inc"\nLOCAL int n;\n', 'b.cpp': 'int z;\nint get() { return n; }\n'}))
    assert code == 1 and 'PROBLEM internal/macro [n]' in out, out


def test_fix3_two_external_definitions():
    # two programs in one tree: each file keeps its own run()
    o = {'win_main.cpp': 'int run(int x) { return x + 1; }\n', 'posix_main.cpp': 'int run(int x) { return x + 2; }\n'}
    n = {'win_main.cpp': 'int run(int x) { return x + 2; }\n', 'posix_main.cpp': 'int run(int x) { return x + 1; }\n'}
    code, out = run('functions', tree(o), tree(n))
    assert code == 1 and 'functions: 0 identical, 2 changed' in out and 'CHANGED body: function run (win_main.cpp:1)' in out, out
    code, out = moves(o, n)
    assert code == 1 and 'PROBLEM units [run]' in out and 'has 2 definitions with external linkage and other tokens' in out, out
    assert moves(o, n, '--allow', 'units:run')[0] == 0
    # a definition that moves to a new file is still found by "functions"; one of two that stays is no problem for "moves"
    moved = {'win_main.cpp': '', 'win2.cpp': o['win_main.cpp'], 'posix_main.cpp': o['posix_main.cpp']}
    code, out = run('functions', tree(o), tree(moved))
    assert code == 0 and 'functions: 2 identical' in out, out
    assert moves(dict(o, **{'c.cpp': 'int a;\nint b;\n'}), dict(o, **{'c.cpp': 'int b;\nint a;\n'}))[0] == 0
    assert moves(o, moved)[0] == 1
    # variables too; equal definitions are one thing
    vo = {'a.cpp': 'int level = 1;\n', 'b.cpp': 'int level = 2;\n'}
    code, out = moves(vo, {'a.cpp': 'int level = 2;\n', 'b.cpp': 'int level = 1;\n'})
    assert code == 1 and 'PROBLEM units [level]' in out, out
    eq = {'a.cpp': 'int twice(int x) { return 2 * x; }\nint a;\n', 'b.cpp': 'int twice(int x) { return 2 * x; }\nint b;\n'}
    assert moves(eq, {'a.cpp': eq['b.cpp'], 'b.cpp': eq['a.cpp']})[0] == 0


def test_fix3_bad_input():
    src = 'int keep(int a) { return a; }\nint tune(int a) { return a + 1; }\n'
    for entry in ('tune(int a', 'tune)', 'keep,tune(int a'):
        code, out = run('functions', tree({'a.cpp': src}), tree({'a.cpp': src}), '--expect-changed', entry)
        assert code == 2 and 'TOKDIFF: ERROR --expect-changed: the parentheses do not match' in out, out
    code, out = run('functions', tree({'a.cpp': src}), tree({'a.cpp': src}), '--expect-changed', 'tune(int a)')
    assert code == 1 and 'EXPECTED TO CHANGE BUT DID NOT: tune(int a)' in out, out
    # the same file named twice (as a.cpp and A.CPP where the file system has no case, or directly and in its tree)
    root = tree({'a.cpp': 'int Foo;\nint g() { return Foo; }\n'})
    other = os.path.join(root, 'A.CPP')
    args = [os.path.join(root, 'a.cpp'), root] + ([other] if os.path.exists(other) else [])
    code, out = run('rename', mapfile('Foo Bar\n'), *args)
    assert code == 0 and '     2  Foo Bar' in out and '2 tokens in 1 file renamed' in out, out
    assert os.listdir(root) == ['a.cpp'], os.listdir(root)
    with open(os.path.join(root, 'a.cpp'), 'rb') as f:
        assert f.read() == b'int Bar;\nint g() { return Bar; }\n'
    if os.path.exists(other):                           # named in another case only: the name on the disk stays
        assert run('rename', mapfile('Bar Baz\n'), other)[0] == 0 and os.listdir(root) == ['a.cpp']


def main():
    tests = [(n, f) for n, f in sorted(globals().items()) if n.startswith('test_') and callable(f)]
    try:
        for name, fn in tests:
            fn()
            print('ok   %s' % name)
    finally:
        shutil.rmtree(TMP, ignore_errors=True)
    print('%d tests' % len(tests))
    print('tokdiff_test: PASS')


if __name__ == '__main__':
    main()
