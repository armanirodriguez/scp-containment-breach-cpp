#!/usr/bin/env python3
"""range_for.py - M41: turns the Blitz list loops of src/ into range-for loops over core::each<T>().

Python 3.11, standard library only. It reads C++ with the tokenizer and chunker of tokdiff.py.

    range_for.py [--root ROOT] [--apply] [PATH ...]
    range_for.py --selftest

PATH (files or directories, default ROOT/src) says whose loops are converted; the whole tree is read in any
case. Without --apply nothing is written. One line per loop, "file:line CONVERT x" or "file:line KEEP x: why",
one line per declaration that is deleted, "file:line DELETE x"; the last line is "RANGE_FOR: n converted, k
kept, d declarations deleted". --selftest runs the checks on small examples and prints "range_for_test: PASS"
(the ctest range_for_test).

WHAT IS CONVERTED. A loop of exactly this form, the same name x in all places,
    for (x = bbFirst<T>(); x != nullptr; x = bbAfter(x)) BODY
becomes "for (core::Ref<T> x : core::each<T>()) BODY", and so does "for (bbRef<T> x = bbFirst<T>(); ...)" with
its variable declared in the head. core::Each (core/blitz.h) starts with bbFirst<T>(), tests "== nullptr" (a
deleted object counts as Null) and steps with bbAfter, holding a Ref, so the order of the calls, deleting
during the loop and the end test stay the same. What differs: BODY sees a copy of the iterator's Ref and not
the variable of the function, and that variable no longer changes. So a loop is converted only if all of this
holds, read from the tokens and erring on the side of KEEP:
  - x is declared exactly once in the function, at block scope, as "bbRef<T> x", "core::Ref<T> x" or "Ref<T> x"
    with the T of bbFirst (not a parameter, a reference, a pointer, static or const), and the loop is in its
    scope; the function has no goto, no label, no case label inside a block of its switch and no
    preprocessor directive; the loop is not inside a lambda;
  - BODY uses x only through "->", "==", "!=", .raw() or .live(), copies it ("y = x;", "return x;" from a
    function that does not return a reference), or passes it to a parameter that is a value or a const
    reference; a non-const reference parameter counts only if the function behind it (every definition of
    that name that can take a Ref<T>) is shown, in the same way, not to assign it or take its address, and a
    hook (a std::function member) only if every function and lambda of the tree that could be its handler is:
    the same number of parameters, a non-const Ref<T> & (or auto &) at that place, and no non-const
    reference parameter of another type than the hook's (an over-approximation of the handlers; the sources
    of the mods in tests/data/mods and the game tests are read for them too). A member call ".f(x)" needs a
    hook f and no "T f(" in a class body or a function body (where the tool reads no functions); it is
    checked as a call of the hook and of every function f the tool reads (a member function defined outside
    its class), and kept if none of them has a Ref<T> or an unknown type at that place. Types are compared
    without "N::"; a word that is not a builtin type, a struct, class, union or enum of the sources (not an
    alias) or a name of std makes the type unknown ("struct Game &" too), and an unknown type (an alias, a
    template parameter) may be any type, a non-const reference too. Never inside a lambda in BODY;
  - no other mention of x in the function could let the body see the outer x through another name: none is
    in a lambda (not even "x = ...", as BODY may call the lambda), and each one outside the loop is an
    assignment "x = ..." or passes the same test as a mention in BODY (so x is not bound to a reference, put
    into a braced initialiser or passed on to be assigned);
  - x is dead after the loop: on every path from the end of the loop (also through break, continue and the
    loops around it) x is assigned ("x = expr;" with no x in expr, another loop's "for (x = ...", or its
    declaration) before anything else mentions it. The head form with a declaration needs no such check.
The declaration of x is deleted when nothing but converted loops mentions x any more (only "x" or
"x = nullptr" declarators; the whole line goes when it held only that declaration).
Loops in the same function are judged together on the original text; that is sound because a converted loop
neither reads nor assigns the outer x, so the assignment that made x dead after one loop is still there or
belongs to another converted loop, after which the same holds again.
"""
import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import tokdiff as td  # noqa: E402

ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
NOT_CALL = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'decltype', 'alignof', 'catch', 'noexcept',
            'static_cast', 'const_cast', 'reinterpret_cast', 'dynamic_cast', 'typeid', 'throw'}
ENGINE_HEADERS = ('engine/lang/bblang.h', 'engine/api/bbapi.h', 'engine/api/userlibs.h')


class Unsupported(Exception):
    pass


def pairs(toks):
    pair, stack = {}, []
    for i, t in enumerate(toks):
        if t.kind == td.PUNCT and t.text in ('(', '[', '{'):
            stack.append(i)
        elif t.kind == td.PUNCT and t.text in (')', ']', '}') and stack:
            j = stack.pop()
            pair[i], pair[j] = j, i
    return pair


def split_top(toks, lo, hi, sep=','):
    """[lo, hi) cut at the separators outside brackets (and, for ",", template brackets) -> list of (a, b)."""
    out, start, depth, angle = [], lo, 0, 0
    for k in range(lo, hi):
        x = toks[k].text
        if toks[k].kind != td.PUNCT:
            continue
        if x in ('(', '[', '{'):
            depth += 1
        elif x in (')', ']', '}'):
            depth -= 1
        elif depth == 0 and sep == ',' and x == '<' and k > lo and toks[k - 1].kind == td.IDENT:
            angle += 1
        elif depth == 0 and angle and x in ('>', '>>'):
            angle -= 1 if x == '>' else 2
        elif depth == 0 and angle <= 0 and x == sep:
            out.append((start, k))
            start = k + 1
    if hi > lo:
        out.append((start, hi))
    return out


def canon(core):
    """core without the qualifiers "N::", and whether the tool knows every name in it: a builtin type, a type
    that the sources define (Param.types), Ref, bbRef or a name of std (so not "struct Game")."""
    out, known = [], True
    for j, x in enumerate(core):
        if x == '::' or core[j + 1:j + 2] == ['::']:
            continue
        if (x[:1].isalpha() or x[:1] == '_') and x not in td._BUILTIN and x not in Param.types and x not in (
                'auto', 'Ref', 'bbRef') and not (j >= 2 and core[j - 2:j] == ['std', '::']):
            known = False
        out.append(x)
    return tuple(out), known


def type_names(codes):
    """The names that the token lists define as a struct, class, union or enum and never as an alias."""
    names, aliases = set(), set()
    for toks in codes:
        for i in range(len(toks) - 2):
            x = toks[i].text
            if x in td._CLASS_KEYS and toks[i + 1].kind == td.IDENT and toks[i + 2].text in ('{', ':', ';', 'final'):
                names.add(toks[i + 1].text)
            elif x == 'using' and toks[i + 2].text == '=':
                aliases.add(toks[i + 1].text)
            elif x == 'typedef':
                k = i + 1
                while k < len(toks) and toks[k].text != ';':
                    aliases.add(toks[k].text)
                    k += 1
    return names - aliases


class Param:
    """name ('' if none), ref ('' not a reference, 'const', 'mut'), of (T of a Ref<T>, '*' for auto, '').
    A type with a name the tool does not know (an alias, a template parameter) may be any type, also a
    non-const reference: of '*', and ref 'mut' unless it is a pointer or a const reference."""
    types = frozenset()                                 # set by Tree: type_names of everything it reads

    def __init__(self, toks, a, b):
        ts = [t.text for t in toks[a:b]]
        if '=' in ts:
            ts = ts[:ts.index('=')]
        self.variadic = '...' in ts
        self.name = ''
        if len(ts) > 1 and toks[a + len(ts) - 1].kind == td.IDENT and ts[-1] not in td.KEYWORDS and ts[-2] != '::':
            self.name = ts[-1]
            ts = ts[:-1]
        self.ref = ''
        if ts and ts[-1] in ('&', '&&'):
            self.ref = 'const' if 'const' in ts and '*' not in ts or ts[-2:-1] == ['const'] else 'mut'
        core = [x for x in ts if x not in ('const', '&', '&&')]
        self.norm, self.known = canon(core)
        self.of = ''
        if self.norm == ('auto',):
            self.of = '*'
        elif len(self.norm) == 4 and self.norm[0] in ('bbRef', 'Ref') and self.norm[1] == '<' and self.norm[3] == '>':
            self.of = self.norm[2]
            self.norm = ('bbRef', '<', self.of, '>')
        if not self.known:
            self.of = '*'
            if not self.ref and '*' not in core:
                self.ref = 'mut'

    def takes(self, of):
        """False if an argument of type Ref<of> ('*': of any type) cannot be passed to this parameter."""
        return self.of in ('', '*', of) or of == '*'

    def binds(self, hook):
        """False if the hook's argument for this place cannot be passed to this parameter of a handler: a
        non-const reference needs the same type, if the tool knows both (no struct of the game derives from
        another, apart from the Types from bbObj, which no hook passes by reference)."""
        return self.ref != 'mut' or self.of == '*' or not hook.known or self.norm == hook.norm


def params_of(toks, pa, pb):
    """Params of the list whose "(" is at pa and ")" at pb."""
    return [Param(toks, a, b) for a, b in split_top(toks, pa + 1, pb) if b > a and toks[a].text != 'void' or b - a > 1]


class Func:
    """A function or lambda with a body: toks, pa/pb (its parentheses), b0/b1 ("{" and "}"), the params,
    returns_ref, file, name, and (for chunk-level functions) the lambdas inside."""

    def __init__(self, toks, pair, pa, pb, b0, b1, file, name, returns_ref, lam=False):
        self.toks, self.pair, self.pa, self.pb, self.b0, self.b1 = toks, pair, pa, pb, b0, b1
        self.file, self.name, self.returns_ref, self.lam = file, name, returns_ref, lam
        self.params = params_of(toks, pa, pb) if pa is not None else []
        self.lambdas = []


def lambdas_in(toks, pair, lo, hi):
    """(open "[", "(" or None, ")" or None, "{", "}") of every lambda among toks[lo:hi], nested ones too."""
    out = []
    for i in range(lo, hi):
        if toks[i].text != '[' or i not in pair:
            continue
        p = toks[i - 1]
        if p.kind == td.IDENT and p.text != 'return' or p.text in (')', ']', '>', '>>'):
            continue                                    # a subscript, or an attribute
        j = pair[i] + 1
        pa = pb = None
        if j < hi and toks[j].text == '(':
            pa, pb = j, pair[j]
            j = pb + 1
        while j < hi and toks[j].text not in ('{', ';', ')', ','):
            j += 1
        if j < hi and toks[j].text == '{' and (pa is not None or toks[j - 1].text == ']' or toks[j - 1].kind == td.IDENT):
            out.append((i, pa, pb, j, pair[j]))
    return out


def declared(toks, lo):
    """The names that toks[lo:] may declare as functions, "T f(" with T a type word, ">", "*" or "&" (a
    declaration of a variable "T f(x)" or a product "a * f(x)" counts too: more names only keep more loops)."""
    return {toks[i].text for i in range(max(lo, 1), len(toks) - 1)
            if toks[i + 1].text == '(' and toks[i].kind == td.IDENT and toks[i].text not in td.KEYWORDS
            and (toks[i - 1].text in ('>', '>>', '*', '&', '&&') or toks[i - 1].kind == td.IDENT and (
                toks[i - 1].text not in td.KEYWORDS or toks[i - 1].text in td._TYPEWORDS))}


class Tree:
    """Everything read: functions with bodies, signatures by name, hooks by name."""

    def __init__(self, root, extra_sources=()):
        self.root = root
        self.funcs = []                                 # Func, chunk-level and lambdas
        self.sigs = {}                                  # name -> [(params, Func or None)]
        self.hooks = {}                                 # member name -> [params]
        self.lambda_names = set()                       # names that a lambda is assigned to ("auto f = [...")
        self.unread = set()                             # names declared as functions where sigs does not look
        self.units = {}                                 # rel path -> (Source, [Func])
        sources = [(s, 'src/' + rel, True) for rel, s in td.load(os.path.join(root, 'src')).items()]
        for d in extra_sources:
            if os.path.isdir(os.path.join(root, d)):
                sources += [(s, d + '/' + rel, False) for rel, s in td.load(os.path.join(root, d)).items()]
        for rel in ENGINE_HEADERS:
            p = os.path.join(root, rel)
            if os.path.isfile(p):
                sources.append((td.load(p)[os.path.basename(p)], rel, False))
        Param.types = type_names(s.code for s, rel, own in sources)
        for s, rel, own in sources:
            self._read(s, rel, own)

    def _read(self, s, rel, own):
        funcs = []
        toks = s.code
        self._hooks(toks)
        self.lambda_names |= {toks[k - 1].text for k in range(1, len(toks) - 1) if toks[k + 1].text == '['
                              and toks[k].text in ('=', '{') and toks[k - 1].kind == td.IDENT}
        for c in flat(s.chunks):
            fn = c.kind in ('function', 'prototype') and c.params is not None
            self.unread |= declared(c.tokens, c.params[1] if fn else 0)     # a class body, a local class
            if not fn:
                continue
            name = c.name.split('::')[-1]
            pa, pb = c.params[0], c.params[1] - 1
            if c.kind == 'prototype':
                self.sigs.setdefault(name, []).append((params_of(c.tokens, pa, pb), None))
                continue
            pair = pairs(c.tokens)
            b0, b1 = c.body[0], c.body[1] - 1
            if c.tokens[b0].text != '{':
                continue
            head = [t.text for t in c.tokens[:pa]]
            f = Func(c.tokens, pair, pa, pb, b0, b1, rel, name, '&' in head or '&&' in head)
            f.chunk = c
            funcs.append(f)
            self.sigs.setdefault(name, []).append((f.params, f))
            for (lo, lpa, lpb, lb0, lb1) in lambdas_in(c.tokens, pair, b0 + 1, b1):
                trail = [t.text for t in c.tokens[(lpb if lpb is not None else pair[lo]) + 1:lb0]]
                lam = Func(c.tokens, pair, lpa, lpb, lb0, lb1, rel, name + '::<lambda>', '&' in trail or '&&' in trail, True)
                lam.lo = lo
                f.lambdas.append(lam)
                funcs.append(lam)
        self.funcs += funcs
        if own:
            self.units[rel] = (s, [f for f in funcs if not f.lam])

    def _hooks(self, toks):
        for i in range(len(toks) - 3):
            if not (toks[i].text == 'std' and toks[i + 1].text == '::' and toks[i + 2].text == 'function'
                    and toks[i + 3].text == '<'):
                continue
            try:
                close = td._angle_close(toks, i + 3, len(toks))
            except td.ChunkError:
                continue
            pa = next((k for k in range(i + 4, close) if toks[k].text == '('), None)
            if pa is None:
                continue
            pair = pairs(toks[pa:close])
            pb = pa + pair.get(0, -pa - 1)
            if pb < pa:
                continue
            ps = params_of(toks, pa, pb)
            k = close + 1
            while k < len(toks) and toks[k].kind == td.IDENT:
                self.hooks.setdefault(toks[k].text, []).append(ps)
                k += 1
                depth = 0
                while k < len(toks) and not (depth == 0 and toks[k].text in (',', ';')):
                    depth += (toks[k].text in ('(', '[', '{')) - (toks[k].text in (')', ']', '}'))
                    k += 1
                if k < len(toks) and toks[k].text == ',':
                    k += 1
                else:
                    break


def flat(chunks):
    for c in chunks:
        yield c
        yield from flat(c.inner)


def free_mentions(toks, lo, hi, x):
    return [i for i in range(lo, hi) if toks[i].kind == td.IDENT and toks[i].text == x
            and toks[i - 1].text not in ('.', '->', '::') and toks[i + 1].text != '::']


class Judge:
    """Whether a use of a Ref variable can change it (use_safe), with the param analysis behind calls."""

    def __init__(self, tree):
        self.tree, self.memo = tree, {}

    def in_lambda(self, f, i):
        return any(lam.lo <= i <= lam.b1 for lam in getattr(f, 'lambdas', ()))

    def use_safe(self, f, i, of):
        """None if the mention at toks[i] of f leaves the variable as it is, else why not."""
        toks, pair = f.toks, f.pair
        p, n = toks[i - 1].text, toks[i + 1].text
        if n in ASSIGN or n in ('++', '--') or p in ('++', '--'):
            return 'assigns it'
        if n == '->' or n in ('==', '!=') or p in ('==', '!='):
            return None
        if p in ('&', '&&'):
            return 'takes its address'
        if n == '.':
            if toks[i + 2].text in ('raw', 'live') and toks[i + 3].text == '(':
                return None
            return 'calls .%s' % toks[i + 2].text
        if p == 'return' and n == ';':
            return 'returns it as a reference' if f.returns_ref else None
        if p == '=' and n == ';':
            k = i - 1
            while toks[k].text not in (';', '{', '}'):
                if toks[k].text in (')', ']') and k in pair:
                    k = pair[k]
                k -= 1
                if toks[k].text in ('&', '&&'):
                    return 'binds a reference to it'
            return None
        if p in ('(', ',') and n in (',', ')'):
            o = i - 1
            while not (toks[o].text in ('(', '[', '{') and pair.get(o, -1) > i):
                if toks[o].text in (')', ']', '}') and o in pair:
                    o = pair[o]
                o -= 1
            if toks[o].text != '(':
                return 'stands in %s%s' % (toks[o].text, pair.get(o) and toks[pair[o]].text)
            k = sum(1 for a, b in split_top(toks, o + 1, pair[o]) if b <= i)
            return self.call_safe(toks, o, k, of)
        return 'is used as "%s %s %s"' % (p, toks[i].text, n)

    def call_safe(self, toks, o, k, of):
        """The argument k, of type Ref<of>, of the call whose "(" is at o."""
        q = o - 1
        if toks[q].text in ('>', '>>'):
            depth = 0
            while q > 0:
                depth += (toks[q].text == '>') + 2 * (toks[q].text == '>>') - (toks[q].text == '<')
                if depth == 0:
                    break
                q -= 1
            q -= 1
        name = toks[q].text
        if toks[q].kind != td.IDENT or name in NOT_CALL:
            return 'stands in parentheses after %s' % name
        member = toks[q - 1].text in ('.', '->')
        if not member and name in self.tree.lambda_names:
            return 'is passed to %s, which may be a lambda' % name
        if member or name in self.tree.hooks:          # a std::function: a member, or a variable called like a function
            sigs = self.tree.hooks.get(name)
            if not sigs:
                return 'is passed to the member function %s' % name
            if member and name in self.tree.unread:
                return 'is passed to %s, and a class or block declares a function %s' % (name, name)
            for ps in sigs:
                if k < len(ps) and ps[k].ref == 'mut' and ps[k].takes(of):
                    for h in self.tree.funcs:
                        if len(h.params) == len(ps) and h.params[k].ref == 'mut' and all(
                                hp.binds(p) for hp, p in zip(h.params, ps)):
                            why = self.may_assign(h, k)
                            if why:
                                return 'is passed to the hook %s, and %s (%s:%d) %s' % (
                                    name, h.name, h.file, h.toks[h.pa].line, why)
            if member and not any(k < len(ps) and (ps[k].of in ('*', of) or of == '*')
                                  for ps in sigs + [pss for pss, fd in self.tree.sigs.get(name, ())]):
                return 'is passed to the member function %s' % name    # neither a hook f nor a known f takes a Ref<T>
            if name not in self.tree.sigs:
                return None
            # a member function f defined outside its class (or a function f) may be the callee: check it below
        sigs = self.tree.sigs.get(name)
        if not sigs:
            return 'is passed to %s, which the tool does not know' % name
        for ps, fdef in sigs:
            if k >= len(ps):
                if any(p.variadic for p in ps):
                    return 'is passed to the variadic %s' % name
                continue
            if ps[k].ref != 'mut' or not ps[k].takes(of):
                continue
            defs = [fd for pss, fd in sigs if fd is not None and len(pss) == len(ps)] if fdef is None else [fdef]
            if not defs:
                return 'is passed to %s, whose definition the tool does not know' % name
            for fd in defs:
                why = self.may_assign(fd, k)
                if why:
                    return 'is passed to %s (%s:%d), which %s' % (name, fd.file, fd.toks[fd.pa].line, why)
        return None

    def may_assign(self, f, k):
        """None if function f never changes what its parameter k refers to, else why it may."""
        key = (id(f), k)
        if key in self.memo:
            return self.memo[key]
        self.memo[key] = None                           # a recursion assumes it does not (greatest fixpoint)
        why = None
        name = f.params[k].name
        if name:
            for i in free_mentions(f.toks, f.b0 + 1, f.b1, name):
                if not f.lam and self.in_lambda(f, i):
                    why = 'mentions %s in a lambda (line %d)' % (name, f.toks[i].line)
                else:
                    w = self.use_safe(f, i, f.params[k].of)
                    if w:
                        why = '%s %s (line %d)' % (name, w, f.toks[i].line)
                if why:
                    break
        self.memo[key] = why
        return why


# ------------------------------------------------------------------------------------- statements, liveness

class Node:
    def __init__(self, kind, lo, hi, **kw):
        self.kind, self.lo, self.hi = kind, lo, hi
        self.__dict__.update(kw)


class Parser:
    def __init__(self, toks, pair):
        self.toks, self.pair = toks, pair

    def text(self, i):
        return self.toks[i].text

    def end_simple(self, i, hi):
        while i < hi:
            x = self.text(i)
            if x in ('(', '[', '{') and i in self.pair:
                i = self.pair[i] + 1
            elif x == ';':
                return i
            else:
                i += 1
        raise Unsupported('statement without ";" at line %d' % self.toks[min(i, hi - 1)].line)

    def seq(self, lo, hi):
        out, i = [], lo
        while i < hi:
            node, i = self.stmt(i, hi)
            out.append(node)
        return out

    def paren(self, i):
        if self.text(i) != '(':
            raise Unsupported('"(" expected at line %d' % self.toks[i].line)
        return self.pair[i]

    def stmt(self, i, hi):
        t = self.toks[i]
        x = t.text
        if t.kind == td.DIRECTIVE:
            raise Unsupported('a preprocessor directive at line %d' % t.line)
        if x == '{':
            j = self.pair[i]
            return Node('block', i, j + 1, stmts=self.seq(i + 1, j)), j + 1
        if x == 'if':
            j = i + 1 + (self.text(i + 1) == 'constexpr')
            c = self.paren(j)
            then, k = self.stmt(c + 1, hi)
            els = None
            if k < hi and self.text(k) == 'else':
                els, k = self.stmt(k + 1, hi)
            return Node('if', i, k, cond=(j + 1, c), then=then, els=els), k
        if x in ('while', 'switch'):
            c = self.paren(i + 1)
            body, k = self.stmt(c + 1, hi)
            return Node(x, i, k, cond=(i + 2, c), body=body), k
        if x == 'for':
            c = self.paren(i + 1)
            parts = split_top(self.toks, i + 2, c, ';')
            body, k = self.stmt(c + 1, hi)
            if len(parts) == 3:
                return Node('for', i, k, init=parts[0], cond=parts[1], inc=parts[2], body=body), k
            return Node('rangefor', i, k, head=(i + 2, c), body=body), k
        if x == 'do':
            body, k = self.stmt(i + 1, hi)
            if self.text(k) != 'while':
                raise Unsupported('do without while at line %d' % t.line)
            c = self.paren(k + 1)
            if self.text(c + 1) != ';':
                raise Unsupported('do-while without ";" at line %d' % t.line)
            return Node('do', i, c + 2, cond=(k + 2, c), body=body), c + 2
        if x in ('break', 'continue'):
            if self.text(i + 1) != ';':
                raise Unsupported('%s without ";" at line %d' % (x, t.line))
            return Node(x, i, i + 2), i + 2
        if x == 'return':
            j = self.end_simple(i + 1, hi)
            return Node('return', i, j + 1, span=(i + 1, j)), j + 1
        if x in ('goto', 'try', 'asm', '__asm'):
            raise Unsupported('%s at line %d' % (x, t.line))
        if x in ('case', 'default'):
            j = i + 1
            while j < hi and self.text(j) != ':':
                j += 1
            return Node('label', i, j + 1), j + 1
        if t.kind == td.IDENT and i + 1 < hi and self.text(i + 1) == ':':
            raise Unsupported('the label %s at line %d' % (x, t.line))
        if x == 'else':
            raise Unsupported('else without if at line %d' % t.line)
        j = self.end_simple(i, hi)
        return Node('simple', i, j + 1, span=(i, j)), j + 1


class Live:
    """Whether variable x can be read before it is assigned, backwards over a statement tree. outs[id(node)]:
    whether x is live right after the node (the loops being judged), OR-ed over the fixpoint rounds."""

    def __init__(self, toks, x, kills=()):
        self.toks, self.x, self.kills, self.outs = toks, x, set(kills), {}

    def ment(self, span):
        a, b = span
        return bool(free_mentions(self.toks, a, b, self.x))

    def kill(self, span):
        a, b = span
        if span in self.kills:
            return True
        return (b - a >= 3 and self.toks[a].text == self.x and self.toks[a + 1].text == '='
                and self.toks[a - 1].text not in ('.', '->', '::') and not free_mentions(self.toks, a + 1, b, self.x))

    def simple(self, span, out):
        if self.kill(span):
            return False
        return True if self.ment(span) else out

    def live(self, n, out, brk, cont):
        if id(n) in self.outs:
            self.outs[id(n)] |= out
        k = n.kind
        if k == 'simple':
            return self.simple(n.span, out)
        if k == 'block':
            for s in reversed(n.stmts):
                out = self.live(s, out, brk, cont)
            return out
        if k == 'if':
            a = self.live(n.then, out, brk, cont)
            b = self.live(n.els, out, brk, cont) if n.els is not None else out
            return self.ment(n.cond) or a or b
        if k == 'while':
            h = False
            while True:
                b = self.live(n.body, h, out, h)          # always walked: it records the outs
                nh = self.ment(n.cond) or out or b
                if nh == h:
                    return h
                h = nh
        if k == 'do':
            c = False
            while True:
                b = self.live(n.body, c, out, c)
                nc = self.ment(n.cond) or out or b
                if nc == c:
                    return b
                c = nc
        if k == 'for':
            h = False
            while True:
                i = self.simple(n.inc, h)
                b = self.live(n.body, i, out, i)
                nh = self.ment(n.cond) or out or b
                if nh == h:
                    return self.simple(n.init, h)
                h = nh
        if k == 'rangefor':
            h = False
            while True:
                b = self.live(n.body, h, out, h)
                nh = out or b
                if nh == h:
                    return self.ment(n.head) or h
                h = nh
        if k == 'switch':
            if n.body.kind != 'block':
                raise Unsupported('switch without a block at line %d' % self.toks[n.lo].line)
            o, at = out, False
            for s in reversed(n.body.stmts):
                if s.kind == 'label':
                    at |= o
                else:
                    o = self.live(s, o, out, cont)
            return self.ment(n.cond) or out or at or o
        if k == 'break':
            if brk is None:
                raise Unsupported('break outside a loop at line %d' % self.toks[n.lo].line)
            return brk
        if k == 'continue':
            if cont is None:
                raise Unsupported('continue outside a loop at line %d' % self.toks[n.lo].line)
            return cont
        if k == 'return':
            return self.ment(n.span)
        if k == 'label':                                # the switch takes its own labels; a jump to this one is not followed
            raise Unsupported('a case label inside a block of its switch at line %d' % self.toks[n.lo].line)
        raise Unsupported('statement kind ' + k)


def walk(n):
    yield n
    for attr in ('stmts',):
        for s in getattr(n, attr, ()):
            yield from walk(s)
    for attr in ('then', 'els', 'body'):
        s = getattr(n, attr, None)
        if s is not None:
            yield from walk(s)


# ------------------------------------------------------------------------------------------------ the loops

class Loop:
    def __init__(self, f, i, x, typ, h, declared):
        self.f, self.i, self.x, self.typ, self.h, self.declared = f, i, x, typ, h, declared
        self.why, self.decl = None, None
        self.line = f.toks[i].line


def find_loops(f):
    """The loops of the exact form in function f: Loop(f, index of "for", x, T, index of the head's ")")."""
    toks, out = f.toks, []
    for i in range(f.b0 + 1, f.b1):
        if toks[i].text != 'for' or toks[i + 1].text != '(':
            continue
        tx = [t.text for t in toks[i + 2:i + 40]]
        declared = None
        for pre in (['bbRef', '<'], ['core', '::', 'Ref', '<'], ['Ref', '<']):
            if tx[:len(pre)] == pre and tx[len(pre) + 1:len(pre) + 2] == ['>']:
                declared = len(pre) + 2
        rest = tx[declared:] if declared else tx
        if len(rest) < 20:
            continue
        x = rest[0]
        if rest[1:4] != ['=', 'bbFirst', '<'] or toks[i + 2 + (declared or 0)].kind != td.IDENT:
            continue
        typ = rest[4]
        if rest[5:19] != ['>', '(', ')', ';', x, '!=', 'nullptr', ';', x, '=', 'bbAfter', '(', x, ')'] or rest[19] != ')':
            continue
        if declared and tx[declared - 2] != typ:
            continue
        h = i + 2 + (declared or 0) + 19
        assert toks[h].text == ')' and f.pair.get(i + 1) == h
        out.append(Loop(f, i, x, typ, h, bool(declared)))
    return out


def body_range(f, h):
    """[lo, hi) of the statement after the ")" at h."""
    return h + 1, Parser(f.toks, f.pair).stmt(h + 1, f.b1)[1]


def declarations(f, x):
    """Indexes in f.toks of the tokens that declare a variable or parameter x, and whether any is a parameter."""
    toks, pair = f.toks, f.pair
    out, param = [], any(p.name == x for p in f.params)
    for lam in f.lambdas:
        if lam.pa is not None and any(p.name == x for p in lam.params):
            out.append(lam.pa)
    stack, stmt = [], f.b0 + 1
    for i in range(f.b0, f.b1):
        t = toks[i]
        if t.kind == td.IDENT and t.text == x and toks[i - 1].text not in ('.', '->', '::'):
            top = stack[-1] if stack else None
            nxt = toks[i + 1].text
            if top is not None and toks[top].text == '{':
                if td._declares(toks, stmt, i) or (nxt in ('=', ';', ',', '[', '{', '(') and type_then_ref(toks, stmt, i)):
                    out.append(i)
            elif top is not None and toks[top].text == '(' and toks[top - 1].text in ('for', 'if', 'while', 'switch'):
                s = top + 1
                if not any(toks[j].text == ';' for j in range(s, i)) and (
                        td._declares(toks, s, i) or nxt in ('=', ';', ',', '[', '{', '(', ':') and type_then_ref(toks, s, i)
                        or nxt == ':' and toks[top - 1].text == 'for' and i > s and td._typeish(toks[i - 1])):
                    out.append(i)
            elif top is not None and toks[top].text == '[' and toks[top - 1].text in ('auto', '&', '&&'):
                out.append(i)
        if t.kind != td.PUNCT:
            continue
        if t.text in ('(', '[', '{'):
            stack.append(i)
            if t.text == '{':
                stmt = i + 1
        elif t.text in (')', ']', '}'):
            if stack:
                stack.pop()
            if t.text == '}':
                stmt = i + 1
        elif t.text == ';' and (not stack or toks[stack[-1]].text == '{'):
            stmt = i + 1
        elif t.text == ':' and stmt < i and toks[stmt].text in ('case', 'default', 'public', 'private'):
            stmt = i + 1
    return out, param


def type_then_ref(toks, s, i):
    """"T &x" or "T *x" from statement start s."""
    j = i - 1
    while j >= s and toks[j].text in ('*', '&', '&&', 'const'):
        j -= 1
    return j < i - 1 and j >= s and (toks[j].kind == td.IDENT or toks[j].text in ('>', '>>'))


def decl_statement(f, d, x, typ):
    """(start, ";" index, declarators [(a, b) token ranges]) of the plain declaration of x at d, or a reason."""
    toks = f.toks
    s = d
    while toks[s - 1].text not in (';', '{', '}', ':'):
        s -= 1
    e = d
    while toks[e].text != ';':
        e += 1
    head = [t.text for t in toks[s:d]]
    ok = False
    for pre in (['bbRef', '<', typ, '>'], ['core', '::', 'Ref', '<', typ, '>'], ['Ref', '<', typ, '>']):
        if head[:len(pre)] == pre:
            ok = True
            hl = len(pre)
    if not ok:
        return 'the declaration of %s is not "bbRef<%s> %s"' % (x, typ, x)
    decls = split_top(toks, s + hl, e)
    for a, b in decls:
        if toks[a].kind != td.IDENT:
            if toks[a].text in ('&', '&&') and toks[a + 1].text == x:
                return '%s is a reference' % x
            return 'the declaration of %s has a declarator "%s"' % (x, toks[a].text)
    return s, e, decls


def judge_function(f, loops, judge):
    """Sets loop.why (None: convert) for the loops of f; returns the declarations to delete [(x, s, e, decls, a, b)]."""
    toks = f.toks
    try:
        tree = Node('block', f.b0, f.b1 + 1, stmts=Parser(toks, f.pair).seq(f.b0 + 1, f.b1))
    except Unsupported as e:
        for lp in loops:
            lp.why = 'cannot read the function: %s' % e
        return []
    if any(t.kind == td.DIRECTIVE for t in toks[f.b0:f.b1]):
        for lp in loops:
            lp.why = 'the function has a preprocessor directive'
        return []
    nodes = {n.lo: n for n in walk(tree) if n.kind == 'for'}
    for lp in loops:
        if any(lam.lo < lp.i < lam.b1 for lam in f.lambdas):
            lp.why = 'inside a lambda'
            continue
        lo, hi = body_range(f, lp.h)
        lp.body = (lo, hi)
        for i in free_mentions(toks, lo, hi, lp.x):
            if any(lam.lo <= i <= lam.b1 for lam in f.lambdas):
                lp.why = 'the body mentions %s in a lambda (line %d)' % (lp.x, toks[i].line)
                break
            w = judge.use_safe(f, i, lp.typ)
            if w:
                lp.why = 'the body: %s %s (line %d)' % (lp.x, w, toks[i].line)
                break
        if lp.why or lp.declared:
            continue
        decls, param = declarations(f, lp.x)
        if param:
            lp.why = '%s is a parameter' % lp.x
            continue
        if len(decls) != 1:
            lp.why = '%s is declared %d times in the function' % (lp.x, len(decls)) if decls else '%s is not a local' % lp.x
            continue
        d = decls[0]
        open_ = d
        depth = 0
        while open_ > f.b0:                              # the block of the declaration
            open_ -= 1
            x = toks[open_].text
            if x in (')', ']', '}'):
                depth += 1
            elif x in ('(', '[', '{'):
                if depth == 0:
                    break
                depth -= 1
        if toks[open_].text != '{' or not (d < lp.i < f.pair[open_]):
            lp.why = 'the loop is not in the scope of the declaration of %s' % lp.x
            continue
        if any(lam.lo < d < lam.b1 for lam in f.lambdas):
            lp.why = '%s is declared in a lambda' % lp.x
            continue
        st = decl_statement(f, d, lp.x, lp.typ)
        if isinstance(st, str):
            lp.why = st
            continue
        for i in free_mentions(toks, f.b0 + 1, f.b1, lp.x):  # no alias of x that the body could read through
            if i == d or lp.i <= i < lp.body[1]:
                continue
            if any(lam.lo <= i <= lam.b1 for lam in f.lambdas):  # also "x = ...": the body may call the lambda
                lp.why = '%s is mentioned in a lambda (line %d)' % (lp.x, toks[i].line)
                break
            if toks[i + 1].text == '=':
                continue
            w = judge.use_safe(f, i, lp.typ)
            if w:
                lp.why = 'outside the loop %s %s (line %d)' % (lp.x, w, toks[i].line)
                break
        if lp.why:
            continue
        lp.decl = (d, st)
    # liveness after the loops, per variable
    for x in sorted({lp.x for lp in loops if lp.why is None and not lp.declared}):
        mine = [lp for lp in loops if lp.x == x and lp.why is None and not lp.declared]
        s, e, _ = mine[0].decl[1]
        lv = Live(toks, x, kills={(s, e)})
        for lp in mine:
            lv.outs[id(nodes[lp.i])] = False
        try:
            lv.live(tree, False, None, None)
        except Unsupported as err:
            for lp in mine:
                lp.why = 'cannot follow the paths: %s' % err
            continue
        for lp in mine:
            if lv.outs[id(nodes[lp.i])]:
                lp.why = '%s may be read after the loop' % x
    # declarations that nothing mentions any more
    out = []
    conv = [lp for lp in loops if lp.why is None and not lp.declared]
    for x in sorted({lp.x for lp in conv}):
        mine = [lp for lp in conv if lp.x == x]
        d, (s, e, decls) = mine[0].decl
        rest = [i for i in free_mentions(toks, f.b0 + 1, f.b1, x)
                if i != d and not any(lp.i <= i < lp.body[1] for lp in mine)]
        if rest:
            continue
        a, b = next((a, b) for a, b in decls if a == d)
        init = [t.text for t in toks[a + 1:b]]
        if init not in ([], ['=', 'nullptr'], ['{', '}']):
            continue
        out.append((x, s, e, decls, a, b))
    return out


def edits_for(src, f, loops, deletions, lines):
    """[(start byte, end byte, new bytes)] of one function; reports the deletions in lines."""
    toks, data = f.toks, src.data
    ed = []
    for lp in loops:
        if lp.why is None:
            ed.append((toks[lp.i].start, toks[lp.h].end,
                       ('for (core::Ref<%s> %s : core::each<%s>())' % (lp.typ, lp.x, lp.typ)).encode()))
    by_stmt = {}
    for (x, s, e, decls, a, b) in deletions:
        by_stmt.setdefault((s, e), (decls, []))[1].append((a, b, x))
    for (s, e), (decls, gone) in by_stmt.items():
        names = ', '.join(x for a, b, x in gone)
        where = '%s:%d' % (f.file, toks[s].line)
        if len(gone) == len(decls):                     # the whole statement, with its line
            a0, b0 = toks[s].start, toks[e].end
            ls = data.rfind(b'\n', 0, a0) + 1
            le = data.find(b'\n', b0)
            le = len(data) if le < 0 else le
            if data[ls:a0].strip() or data[b0:le].strip():
                lines.append('%s KEEPDECL %s: the declaration shares its line with something else' % (where, names))
                continue
            ed.append((ls, le + 1 if le < len(data) else le, b''))
        else:
            gone_at = {a for a, b, x in gone}
            keep = [(a, b) for a, b in decls if a not in gone_at]
            a0 = toks[decls[0][0]].start
            b0 = toks[decls[-1][1] - 1].end
            ed.append((a0, b0, b', '.join(data[toks[a].start:toks[b - 1].end] for a, b in keep)))
        lines.append('%s DELETE %s' % (where, names))
    return ed


def extra_sources(root):
    """The sources besides src/ whose functions may be handlers of the game's hooks: the source mods of
    tests/data/mods (the example mod) and the game tests."""
    out = ['tests/game']
    mods = os.path.join(root, 'tests', 'data', 'mods')
    if os.path.isdir(mods):
        out += ['tests/data/mods/%s/src' % d for d in sorted(os.listdir(mods))]
    return out


def run(root, paths, apply, extra=None):
    tree = Tree(root, extra_sources(root) if extra is None else extra)
    judge = Judge(tree)
    absolute = [os.path.abspath(os.path.join(root, p)) for p in paths or ['src']]

    def allowed(rel):
        p = os.path.abspath(os.path.join(root, rel))
        return any(p == a or p.startswith(a.rstrip(os.sep) + os.sep) for a in absolute)

    lines, total, kept = [], 0, 0
    for rel, (src, funcs) in sorted(tree.units.items()):
        if not allowed(rel):
            continue
        ed = []
        for f in funcs:
            loops = find_loops(f)
            if not loops:
                continue
            dels = judge_function(f, loops, judge)
            for lp in loops:
                if lp.why is None:
                    total += 1
                    lines.append('%s:%d CONVERT %s' % (rel, lp.line, lp.x))
                else:
                    kept += 1
                    lines.append('%s:%d KEEP %s: %s' % (rel, lp.line, lp.x, lp.why))
            ed += edits_for(src, f, loops, dels, lines)
        if ed and apply:
            data = src.data
            for a, b, new in sorted(ed, reverse=True):
                data = data[:a] + new + data[b:]
            with open(src.path, 'wb') as fh:
                fh.write(data)
    deleted = sum(ln.split(' DELETE ')[1].count(',') + 1 for ln in lines if ' DELETE ' in ln)
    lines.append('RANGE_FOR: %d converted, %d kept, %d declarations deleted%s'
                 % (total, kept, deleted, '' if apply else ' (nothing written)'))
    return lines


# ------------------------------------------------------------------------------------------------ self-test

SELFTEST = r'''
struct Npc {};
struct Event {};
struct EventType { std::function<int(bbRef<Event> &e, int g)> update; std::function<void(bbRef<Npc> &n)> poke; };
void byValue(bbRef<Npc> n);
template <class T> bbRef<T> bbAfter(const bbRef<T> &r);
void keeps(bbRef<Npc> &n) { n->x = 1; byValue(n); }
void clears(bbRef<Npc> &n) { n = nullptr; }
void passesOn(bbRef<Npc> &n) { clears(n); }
int handler(bbRef<Event> &e, int g) { return e->x; }
void poker(bbRef<Npc> &n) { n = bbFirst<Npc>(); }
void simple() {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { byValue(n); keeps(n); }
}
void assigned() {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { n = nullptr; }
}
void cleared() {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) passesOn(n);
}
void readAfter() {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { if (n->x) break; }
	if (n != nullptr) byValue(n);
}
void killedAfter() {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { if (n->x) break; }
	n = bbFirst<Npc>();
	byValue(n);
}
void killedOnOnePath(int c) {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) byValue(n);
	if (c) n = bbFirst<Npc>();
	byValue(n);
}
void outerLoop(int c) {
	bbRef<Npc> n;
	while (c) {
		if (n != nullptr) c = 0;
		for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) byValue(n);
	}
}
void breakOut(int c) {
	bbRef<Npc> n;
	while (c) {
		for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) byValue(n);
		if (c > 2) break;
		n = nullptr;
	}
	byValue(n);
}
void twoLoops() {
	bbRef<Npc> n, m;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) byValue(n);
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { m = n; }
	byValue(m);
}
void hooked(EventType *t) {
	bbRef<Event> e;
	for (e = bbFirst<Event>(); e != nullptr; e = bbAfter(e)) t->update(e, 1);
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) t->poke(n);
}
void inHead() {
	for (bbRef<Npc> k = bbFirst<Npc>(); k != nullptr; k = bbAfter(k)) byValue(k);
}
struct Alias { bbRef<Npc> &r; };
void look(const Alias &a);
void aliased() {
	bbRef<Npc> n;
	Alias a{n};
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) look(a);
}
struct NpcType { std::function<void(bbRef<Npc> &n, int g, float &s)> update; std::function<void(bbRef<Npc> &n, int g, int &m)> spawned; };
void spawner(bbRef<Npc> &n, int g, int &m) { n = nullptr; }
void upd(bbRef<Npc> &n, int g, float &s) { n->x = 1; }
void otherHook(NpcType *t, float f) {
	bbRef<Npc> n;
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) t->update(n, 1, f);
}
void lambdaAssigns() {
	bbRef<Npc> n;
	auto stop = [&] { n = nullptr; };
	for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { if (n->x) stop(); }
	n = nullptr;
}
void nestedLabel(int c) {
	bbRef<Npc> n;
	n = bbFirst<Npc>();
	while (c) {
		switch (c) {
		case 1:
			for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) byValue(n);
			break;
		case 3: {
			c = 0;
			break;
		case 2:
			byValue(n);
			break;
		}
		}
		c--;
	}
}
struct Game {};
struct Tag {};
using NpcRef = bbRef<Npc>;
using NpcRefRef = bbRef<Npc> &;
struct Hooks { std::function<void(bbRef<Npc> &n, Game &g)> nudge; std::function<void(bbRef<Npc> &n, Game &g, Tag &t)> shove; std::function<void(NpcRef &n, Tag &t)> tug; };
void nudger(NpcRef &n, Game &g) { n = nullptr; }
void shover(bbRef<Npc> &n, struct Game &g, Tag &t) { n = nullptr; }
void tugger(bbRef<Npc> &n, Tag &t) { n = nullptr; }
void pushes(NpcRefRef n) { n = nullptr; }
template <class T> void zap(bbRef<T> &r) { r = nullptr; }
void clearNpc(bbRef<Npc> &n) { n = nullptr; }
void forwards(auto &n) { clearNpc(n); }
void spelled(Hooks *t, Game &g, Tag &k) {
	bbRef<Npc> a, b, c, d, e, f;
	for (a = bbFirst<Npc>(); a != nullptr; a = bbAfter(a)) t->nudge(a, g);
	for (b = bbFirst<Npc>(); b != nullptr; b = bbAfter(b)) t->shove(b, g, k);
	for (c = bbFirst<Npc>(); c != nullptr; c = bbAfter(c)) pushes(c);
	for (d = bbFirst<Npc>(); d != nullptr; d = bbAfter(d)) zap(d);
	for (e = bbFirst<Npc>(); e != nullptr; e = bbAfter(e)) forwards(e);
	for (f = bbFirst<Npc>(); f != nullptr; f = bbAfter(f)) t->tug(f, k);
}
struct Room {};
struct Kicks { std::function<void(int k)> kick; std::function<void(bbRef<Room> &r)> roll; std::function<void(bbRef<Npc> n)> shake; std::function<void()> hop; };
struct Mover { void kick(bbRef<Npc> &n) { n = nullptr; } void roll(bbRef<Npc> &n) { n = nullptr; } void shake(bbRef<Npc> &n) { n = nullptr; } };
void members(Mover *m) {
	bbRef<Npc> a, b, c, d;
	for (a = bbFirst<Npc>(); a != nullptr; a = bbAfter(a)) m->kick(a);
	for (b = bbFirst<Npc>(); b != nullptr; b = bbAfter(b)) m->roll(b);
	for (c = bbFirst<Npc>(); c != nullptr; c = bbAfter(c)) m->shake(c);
	for (d = bbFirst<Npc>(); d != nullptr; d = bbAfter(d)) m->hop(d);
}
'''

EXPECT = {
    'simple': 'CONVERT', 'assigned': 'KEEP n: the body: n assigns it', 'cleared': 'KEEP n: the body: n is passed to passesOn',
    'readAfter': 'KEEP n: n may be read after', 'killedAfter': 'CONVERT', 'killedOnOnePath': 'KEEP n: n may be read after',
    'outerLoop': 'KEEP n: n may be read after', 'breakOut': 'KEEP n: n may be read after', 'twoLoops': 'CONVERT n|CONVERT n',
    'hooked': 'CONVERT e|KEEP n: the body: n is passed to the hook poke', 'inHead': 'CONVERT k',
    'aliased': 'KEEP n: outside the loop n is used as "{ n }"', 'otherHook': 'CONVERT n',
    'lambdaAssigns': 'KEEP n: n is mentioned in a lambda', 'nestedLabel': 'KEEP n: cannot follow the paths',
    'spelled': 'KEEP a: the body: a is passed to the hook nudge|KEEP b: the body: b is passed to the hook shove'
               '|KEEP c: the body: c is passed to pushes|KEEP d: the body: d is passed to zap'
               '|KEEP e: the body: e is passed to forwards|KEEP f: the body: f is passed to the hook tug',
    'members': 'KEEP a: the body: a is passed to kick, and a class|KEEP b: the body: b is passed to roll, and a class'
               '|KEEP c: the body: c is passed to shake, and a class|KEEP d: the body: d is passed to the member function hop',
}


def selftest():
    import shutil
    import tempfile
    tmp = tempfile.mkdtemp(prefix='range_for_test_')
    try:
        os.makedirs(os.path.join(tmp, 'src'))
        path = os.path.join(tmp, 'src', 't.cpp')
        with open(path, 'w', newline='\n') as fh:
            fh.write(SELFTEST)
        lines = run(tmp, [], True, extra=())
        text = '\n'.join(lines)
        with open(path) as fh:
            new = fh.read()
        funcs = {}
        for ln in lines[:-1]:
            line = int(ln.split(':')[1].split()[0])
            fname = [l for l in SELFTEST.split('\n')[:line] if l.startswith('void ') or l.startswith('int ')][-1]
            funcs.setdefault(fname.split('(')[0].split()[-1], []).append(ln.split(' ', 1)[1])
        for fname, want in EXPECT.items():
            got = [x for x in funcs.get(fname, []) if not x.startswith('DELETE')]
            assert len(got) == len(want.split('|')), (fname, got, text)
            for w, g in zip(want.split('|'), got):
                assert g.startswith(w), (fname, w, g, text)
        assert 'for (core::Ref<Npc> n : core::each<Npc>()) { byValue(n); keeps(n); }' in new, new
        assert 'void simple() {\n\tfor' in new, new                 # its declaration went with its line
        assert '\tbbRef<Npc> m;\n\tfor (core::Ref<Npc> n' in new, new   # n left the list of declarators
        assert 'for (core::Ref<Npc> k : core::each<Npc>()) byValue(k);' in new, new
        assert 'for (n = bbFirst<Npc>(); n != nullptr; n = bbAfter(n)) { n = nullptr; }' in new, new
        assert lines[-1] == 'RANGE_FOR: 7 converted, 20 kept, 4 declarations deleted', lines[-1]
        again = run(tmp, [], False, extra=())
        assert again[-1] == 'RANGE_FOR: 0 converted, 20 kept, 0 declarations deleted (nothing written)', again
    finally:
        shutil.rmtree(tmp)
    print('range_for_test: PASS')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('paths', nargs='*')
    ap.add_argument('--root', default=os.path.dirname(os.path.dirname(HERE)))
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()
    if a.selftest:
        selftest()
        return 0
    for ln in run(a.root, a.paths, a.apply):
        print(ln)
    return 0


if __name__ == '__main__':
    sys.exit(main())
