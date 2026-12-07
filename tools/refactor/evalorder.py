#!/usr/bin/env python3
"""evalorder.py - statements whose result depends on the order in which the compiler evaluates their operands.

Python 3.11, standard library only; built on the tokenizer and chunker of tokdiff.py and on the statement
splitter of tools/lint.py.

    evalorder.py [ROOT] [--why FUNCTION ...]
    evalorder.py --selftest

ROOT is a working tree (default: the one this file is in); ROOT/src and the engine headers of ROOT are read.
The last line is "EVALORDER: PASS ..." (exit 0) or "EVALORDER: HITS n ..." (exit 1). Every run starts with the
self-test; --selftest runs only that and prints "evalorder_test: PASS" (the ctest evalorder_test).

WHY. C++ leaves the order of the operands of most operators and of function arguments open. cl decides it
per expression from the shape of the operands. The game's state was 558 global variables until M14; since then
each old name is a reference to a member of gGame (src/game/app/legacy_globals.h), and M44-M48 rewrite each
use to g.sub.member. A global read by name, read through a reference and read as a member are three shapes.
Measured with the game's compiler flags when M14 was planned (34 small expressions; 14 gave another result
through a reference at /O2, 1 at /Od):
    X + bump()         bump() adds 10 to X: 14 with a plain global (the call first), 4 through a reference
    f1(X) + f2(Y)      f2 is called first with plain globals, f1 first through references
The statement need not mention a global itself. Measured after M14 with the same flags, on 240 generated
functions whose probe statement has only locals and calls, with the globals of the statements around it once
plain and once references: 15 made the two calls of the probe in the other order, in all 15 with the locals
computed from globals as here:
    int a = X + 1; int b = Y * Z; int t = e1(a) + e2(b);
                       e2 is called first with plain globals, e1 first through references
So a step that changes the shape of a mention can change what a statement does, the one with the mention or
one near it, where that statement has two operands that are not sequenced and whose effects meet. tokdiff
cannot see that (the tokens of the statement are the same or change as intended), and the replay oracle sees
it only on the paths its scenarios run.

WHAT IT PROVES. In no statement of ROOT/src is there a pair of operands that C++ leaves unsequenced and of
which one writes what the other reads or writes. Whatever order the compiler picks for a statement, before
or after the step, the result is the same. So the script is the preflight of every step that changes the
shape of the mentions of the aliases of legacy_globals.h: the tree before M14 moved the globals had no such
statement, and the script must pass again before each of M44-M48. A hit is not waved through: the statement
is pinned with a temporary, in a commit of its own, before the step (CONVENTIONS 4.4).

WHAT IT LOOKS AT. Every statement, as tools/lint.py splits them, with the three parts of a for head
separately. The statements of a lambda body are statements of their own; against the rest of the statement
that holds the lambda, what stands in its body is judged like any other operand of that statement. The units
of a statement are: every mention of an alias, every field access (->f, .f), every call of a game function
or of an engine function. A unit reads and writes
  globals   the aliases, by name (a write: is_write());
  fields    by name, whatever the object;
  domains   of the engine: rand, input, time, file, log, handles, lists (New, Delete, the list walks), deleted
            (Delete resets the fields of its object: a field access reads it, per Type where the script
            finds the Type of what is deleted) and engine (the rest: entities, images, sound, graphics).
            DOMAIN_OF and WRITERS below say which function is which; a void function writes its domain, a
            pure one (PURE: maths and strings) has none. The clock (time) is read by MilliSecs and written
            only by Flip and Delay, so two MilliSecs() in one statement do not meet.
A game function has the effects of its body and of everything it calls (closure over the call graph by
name; overloads and file-local functions of one name are merged).
The typed engine facade (src/game/eng/api.h, M42) is the engine: each of its wrappers passes its arguments to
the command of its name and does nothing else. So its functions are not game functions, and a call of a
command is a call of that command whether it is written Name(...), which may pick the wrapper, or eng::Name(...).
A mention of an alias is found as mentions() finds it: not a member access (.name, ->name) and not in the
scope of a parameter or local of that name. Recognised as such a declaration: a parameter; a plain
block-scope declaration, as tokdiff._declares knows it; "T *n" and "T &n" at the start of a statement; a
declaration in the head of a for, if, while or switch, and a range-for variable. "::name" always means the
alias.
Two units are sequenced when one stands inside the argument list of the other (arguments come before the
call) or when they stand on different sides of the statement's assignment operator (C++17: the right side
first; the target of the assignment is written last and is not a unit). Nothing else counts as sequenced:
"&&", "||", "?:" and the comma operator are ignored, which errs on the side of a hit.
A HIT is a pair of unsequenced units where one writes what the other reads or writes.
--why FUNCTION prints what that function reads and writes.

WHAT IT DOES NOT COVER.
  - A field access through Null logs (CONVENTIONS 4.8). Two of them in one statement log the same line; a
    log against another effect is not looked at.
  - Function pointers, lambdas stored in variables and member functions are not calls here. When M14 ran,
    src/ had four lambdas. Three are called on the spot (app/app.cpp twice, ui/loading_screen.cpp), so
    their bodies are part of their statement. The fourth, carried in UnwearMissingItems
    (item/item_system.cpp), is stored and called seven times, and those calls are not units: it only
    reads, and each call is the last operand of an "&&" chain. Hooks and registries (M15 on) call through
    std::function: check by hand what such a call can do. Nor are constructors and destructors, such as
    those of eng::ScopedPivot (eng/scoped.h), which create and free a pivot.
  - A lambda body is known by a "{" directly behind the "]" or the ")" of the lambda's head, as in
    tools/lint.py. With "mutable", "noexcept" or a return type in between, the body is cut off from its
    statement. src/ has no such lambda.
  - The table of engine functions is written by hand (PURE, DOMAIN_OF, WRITERS). An engine function that
    changes state, returns a value and has none of the listed names counts as a reader.
  - A mention that a step has already rewritten to g.sub.member is a field access by name from then on, as
    coarse as any field: it meets every field of that name, whatever the object.
  - Declarations that mentions() does not recognise (a lambda parameter, a structured binding, a
    declaration behind a case label) count as mentions of the alias: more units, never fewer.
  - Whether an object is alive. A comparison of a reference with Null or with another reference reads it
    (bbRef compares live()), but a bare mention of a reference counts as a read of the variable alone;
    only a field access reads "deleted". So a call that deletes the object is not seen as meeting a
    comparison of its reference in the same statement: "(R != nullptr) + delR()" is no hit. src/ had no
    such statement when M14 ran (searched with a stricter copy of the check, in which every "==", "!=" and
    nullptr, every field access and every mention of an alias of reference type read whether any object
    is alive and every Delete wrote it).
"""
import argparse
import os
import re
import sys
import tempfile
from collections import Counter, defaultdict

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import lint  # noqa: E402
import tokdiff as td  # noqa: E402

ALIASES = os.path.join('src', 'game', 'app', 'legacy_globals.h')
FACADE = 'game/eng/api.h'                      # the typed engine facade, as tokdiff names the file below src
ASSIGN = {'=', '+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>='}
HEADS = {'for', 'if', 'while', 'switch'}
PURE = set('''ACos ASin ATan ATan2 Cos Sin Tan Sqr Exp Log Log10 Floor Ceil Asc Chr Left Right Mid Len Lower Upper
Trim Instr Replace LSet RSet Hex Bin String bbStr bbInt bbFloat bbEq bbNe bbAbs bbSgn bbPow bbSar bbShl bbShr'''.split())
DOMAIN_OF = (           # every row that matches counts: (domain, names that write it, names that read it)
    ('rand', r'Rand|Rnd|SeedRnd', r'RndSeed'),
    # The clock is read, not drawn from: two MilliSecs() in one statement see the same frame time under
    # BB_DETERMINISTIC and whatever the real clock gives otherwise, in either order.
    ('time', r'Flip|Delay|VWait|WaitTimer', r'MilliSecs|CurrentDate|CurrentTime'),
    ('input', r'KeyHit|MouseHit|GetKey|GetMouse|WaitKey|WaitMouse|MouseWait|Input|Flush\w+|MoveMouse|Mouse[XYZ]Speed|'
              r'Flip|Delay|VWait|WaitTimer', r'KeyDown|MouseDown|Mouse[XYZ]'),
    ('file', r'OpenFile|ReadFile|WriteFile|CloseFile|Read(Byte|Short|Int|Float|String|Line|Bytes|Avail|Dir)|'
             r'Write(Byte|Short|Int|Float|String|Line|Bytes)|SeekFile|NextFile|CloseDir|CreateDir|DeleteDir|'
             r'DeleteFile|CopyFile|ChangeDir', r'Eof|FilePos|FileType|FileSize|CurrentDir'),
    ('log', r'DebugLog|RuntimeError|bbError\w*|bbLogOnce|bbFatal', r''),
    # The object lists: New appends, Delete unlinks, the walks read.
    ('lists', r'bbNew|bbDelete\w*|bbInsert\w+|bbLink\w+|bbUnlink', r'bbFirst|bbLast|bbAfter|bbBefore'),
    # Delete resets the fields of its object, so a field access reads "deleted:T" for every Type T that has a
    # field of that name, and "deleted:*". Delete writes "deleted:T" where scan() finds the Type, else "deleted:*".
    ('deleted:*', r'bbDelete\w*', r''),
    ('handles', r'bbHandle|bbDelete\w*', r'bbObject'),      # Handle() gives an object its number on first use
    ('engine', r'Flip|Delay|VWait|WaitTimer', r''),
)
# Engine functions that return a value and still change the engine's state; every void one does. The three
# getters of the last line make a new brush or texture handle.
WRITERS = re.compile(r'(Create|Copy|Load|Add|Extract|Play|Emit|Save|Open|Exec|Free|Stop|FSOUND_|BlitzMovie_|api_Set)\w*$'
                     r'|CameraPick$|EntityPick$|LinePick$|GlobalMemoryStatus$|bbRead\w+$|bbRestore$'
                     r'|Get(Surface|Entity)Brush$|GetBrushTexture$')
NOCALL = {'if', 'for', 'while', 'switch', 'return', 'sizeof', 'catch'}
KINDS = ('g', 'f', 'd')                         # globals, fields, domains


def matches(toks):
    """{index of an opening bracket: index of its partner} and the reverse, for ( [ {."""
    pair, stack = {}, []
    for i, t in enumerate(toks):
        if t.kind == td.PUNCT:
            if t.text in '([{' and len(t.text) == 1:
                stack.append(i)
            elif t.text in ')]}' and len(t.text) == 1 and stack:
                j = stack.pop()
                pair[i], pair[j] = j, i
    return pair


def _type_then_ptr(toks, s, i):
    """True if toks[s:i] is a type followed by "*", "&" or "&&": the head of "T *n" at the start of a statement."""
    j = i - 1
    while j >= s and toks[j].text in ('*', '&', '&&', 'const'):
        j -= 1
    if j == i - 1 or j < s:
        return False
    angle = 0
    for t in toks[s:j + 1]:
        x = t.text
        if x in ('<', '>', '>>'):
            angle += (x == '<') - (x == '>') - 2 * (x == '>>')
        elif not (x in ('::', ',') or t.kind == td.NUMBER and angle
                  or t.kind == td.IDENT and (x not in td.KEYWORDS or x in td._DECL_WORDS)):
            return False
    return angle == 0


def mentions(c, name):
    """(the indexes in c.tokens at which name means the namespace-scope variable, True if a parameter or local
    of that name hides it somewhere in the function). c is a function chunk."""
    toks = c.tokens
    occ = [i for i, t in enumerate(toks) if t.kind == td.IDENT and t.text == name
           and (i == 0 or toks[i - 1].text not in ('.', '->'))]
    if not occ:
        return [], False
    pair = matches(toks)
    hidden = []                                     # (from, to): index ranges in which a local hides the name
    decl = set()
    pa, pb = c.params if c.params else (0, 0)
    body0 = c.body[0] if c.body else pb
    # enclosing brackets of every token: walk once
    stack, enclosing = [], {}
    stmt, starts = body0 + 1, {}
    for i, t in enumerate(toks):
        if i in occ:
            enclosing[i] = list(stack)
            starts[i] = stmt
        if t.kind != td.PUNCT:
            continue
        x = t.text
        if x in ('(', '[', '{'):
            stack.append(i)
            if x == '{':
                stmt = i + 1
        elif x in (')', ']', '}'):
            if stack:
                stack.pop()
            if x == '}':
                stmt = i + 1
        elif x == ';' and (not stack or toks[stack[-1]].text == '{'):
            stmt = i + 1
    for i in occ:
        prev, nxt = toks[i - 1], toks[i + 1].text if i + 1 < len(toks) else ''
        if prev.text == '::':
            continue
        enc = enclosing[i]
        if pa < i < pb:                             # a parameter: directly in the list, not in a default argument
            if enc and enc[-1] == pa and nxt in (',', ')', '=', '[') and (
                    td._typeish(prev) or prev.text in ('*', '&', '&&')):
                eq, depth = False, 0
                for j in range(pa + 1, i):
                    x = toks[j].text
                    if toks[j].kind == td.PUNCT:
                        depth += (x in ('(', '[', '{')) - (x in (')', ']', '}'))
                        if depth == 0 and x in (',', '='):
                            eq = x == '='
                if not eq:
                    decl.add(i)
                    hidden.append((i, len(toks)))
            continue
        if not enc:
            continue
        top = enc[-1]
        if toks[top].text == '{':                   # block scope
            s = starts[i]
            if td._declares(toks, s, i) or (nxt in ('=', ';', ',', '[', '{', '(') and _type_then_ptr(toks, s, i)):
                decl.add(i)
                hidden.append((i, pair.get(top, len(toks))))
        elif toks[top].text == '(' and top and toks[top - 1].text in HEADS:
            s = top + 1                             # the head of for/if/while/switch; its init part only
            if any(toks[j].text == ';' for j in range(s, i)):
                continue
            is_decl = td._declares(toks, s, i) or (
                nxt in ('=', ';', ',', '[', '{', '(', ':') and _type_then_ptr(toks, s, i)) or (
                nxt == ':' and toks[top - 1].text == 'for' and i > s and td._typeish(prev))
            if is_decl:
                close = pair.get(top, len(toks))
                end = close + 1                     # the statement that the head governs
                if end < len(toks) and toks[end].text == '{':
                    end = pair.get(end, len(toks))
                else:
                    while end < len(toks):
                        x = toks[end].text
                        if toks[end].kind == td.PUNCT:
                            if x in ('(', '[', '{'):
                                end = pair.get(end, len(toks))
                            elif x == ';':
                                break
                        end += 1
                decl.add(i)
                hidden.append((i, end))
    free = [i for i in occ if i not in decl and (toks[i - 1].text == '::' or not any(a < i <= b for a, b in hidden))]
    return free, bool(hidden)


def is_write(toks, i):
    """True if the name at i, with any index behind it (name[i], name(i, j)), is followed by an assignment
    operator, "++" or "--", or follows "++" or "--", or is followed by ".dim("."""
    if toks[i - 1].text in ('++', '--'):
        return True
    j, depth = i + 1, 0
    while j < len(toks):                            # skip the indexes: name[i], name(i, j)
        x = toks[j].text
        if toks[j].kind == td.PUNCT and x in ('(', '['):
            depth += 1
        elif toks[j].kind == td.PUNCT and x in (')', ']'):
            depth -= 1
            if depth < 0:
                return False
        elif depth == 0:
            break
        j += 1
    if j >= len(toks):
        return False
    x = toks[j].text
    if x in ASSIGN or x in ('++', '--'):
        return True
    return x == '.' and j + 2 < len(toks) and toks[j + 1].text == 'dim' and toks[j + 2].text == '('


class Fx:
    """What a unit reads and writes: r['g'], w['g'] (globals), ['f'] (fields), ['d'] (domains)."""
    __slots__ = ('r', 'w')

    def __init__(self):
        self.r = {k: set() for k in KINDS}
        self.w = {k: set() for k in KINDS}

    def add(self, other):
        n = sum(len(self.r[k]) + len(self.w[k]) for k in KINDS)
        for k in KINDS:
            self.r[k] |= other.r[k]
            self.w[k] |= other.w[k]
        return n != sum(len(self.r[k]) + len(self.w[k]) for k in KINDS)

    def meets(self, other):
        """What one writes and the other reads or writes, as "g:Name" strings."""
        out = set()
        for k in KINDS:
            out |= {'%s:%s' % (k, x) for x in self.w[k] & (other.r[k] | other.w[k]) | other.w[k] & self.r[k]}
        return out


def engine_names(root):
    """{name: Fx} of the functions of the engine's headers that the game sees."""
    out = {}
    for rel in ('engine/api/bbapi.h', 'engine/api/userlibs.h', 'engine/lang/bblang.h'):
        with open(os.path.join(root, rel), 'rb') as f:
            toks = td.code(td.lex(f.read(), rel)[0])
        for i, t in enumerate(toks[:-1]):
            if t.kind != td.IDENT or toks[i + 1].text != '(' or t.text in td.KEYWORDS or i == 0:
                continue
            p = toks[i - 1]
            if not (p.kind == td.IDENT or p.text in ('>', '*', '&')):       # "T name(": a declaration, not a call
                continue
            fx = out.setdefault(t.text, Fx())
            if t.text in PURE:
                continue
            found = False
            for dom, w, r in DOMAIN_OF:
                if re.fullmatch(w, t.text):
                    fx.w['d'].add(dom)
                    found = True
                elif r and re.fullmatch(r, t.text):
                    fx.r['d'].add(dom)
                    found = True
            if not found:
                (fx.w if p.text == 'void' or WRITERS.match(t.text) else fx.r)['d'].add('engine')
    return out


def for_parts(st):
    """A for head as its three parts; any other statement as it is."""
    if len(st) > 2 and st[0].text == 'for' and st[1].text == '(':
        parts, cur, depth = [], [], 0
        for t in st[2:-1]:
            depth += (t.text in ('(', '[', '{')) - (t.text in (')', ']', '}'))
            if t.text == ';' and depth == 0:
                parts.append(cur)
                cur = []
            else:
                cur.append(t)
        return parts + [cur]
    return [st]


def lambda_bodies(st):
    """(index of "{", index of "}") of each lambda body among the tokens st that is not inside another one: a "{"
    directly behind the "]" or the ")" of a lambda's head, as tools/lint.py takes it."""
    pair, out, i = matches(st), [], 1
    while i < len(st):
        if st[i].text == '{' and i in pair and (
                st[i - 1].text == ']' or st[i - 1].text == ')' and lint._lambda_head(st, i - 1)):
            out.append((i, pair[i]))
            i = pair[i]
        i += 1
    return out


def scan(root, names, src=None):
    files = td.load(src or os.path.join(root, 'src'))
    tree = td.Tree(td.Report(), files, 'src')
    funcs = defaultdict(list)
    for c, _ in td._flat(tree.chunks):
        if c.kind == 'function' and c.file != FACADE:
            funcs[c.name.split('::')[-1]].append(c)
    engine = engine_names(root)
    has_field = defaultdict(set)                    # field name -> the Types that have a member of that name
    for c, _ in td._flat(tree.chunks):
        if c.kind == 'type' and any(t.text == '{' for t in c.tokens):
            toks, depth, angle = c.tokens, 0, 0
            for i in range(next(k for k, t in enumerate(toks) if t.text == '{'), len(toks) - 1):
                x = toks[i].text
                depth += (x in ('(', '[', '{')) - (x in (')', ']', '}'))
                angle = 0 if x == ';' else angle + (x == '<') - (x == '>') - 2 * (x == '>>')
                if toks[i].kind == td.IDENT and depth == 1 and angle == 0 and toks[i + 1].text in (';', ',', '=', '['):
                    has_field[x].add(c.name)

    def reads_deleted(field):
        return {'deleted:*'} | {'deleted:' + n for n in has_field[field]}

    def delete_fx(toks, i):
        """The effects of the bbDelete / bbDeleteEach call at token i, with the Type of what it deletes."""
        fx = Fx()
        fx.add(engine[toks[i].text])
        typ = None
        if toks[i + 1].text == '<':                                     # bbDeleteEach<T>()
            typ = toks[i + 2].text
        elif toks[i + 3].text == ')' and toks[i + 2].kind == td.IDENT:   # bbDelete(v): look for "bbRef<T> v"
            found = {toks[k - 2].text for k in range(3, len(toks)) if toks[k].text == toks[i + 2].text
                     and toks[k - 1].text == '>' and toks[k - 3].text == '<' and toks[k - 4].text == 'bbRef'}
            typ = found.pop() if len(found) == 1 else None
        if typ:
            fx.w['d'] = fx.w['d'] - {'deleted:*'} | {'deleted:' + typ}
        return fx

    for n in set(engine) & set(funcs):              # a game function of that name wins
        del engine[n]
    # per function: its own effects, its callees, and what each token is
    own, calls, what = defaultdict(Fx), defaultdict(set), {}
    for name, cs in funcs.items():
        for c in cs:
            toks = c.tokens
            for n in c.ids()[1] & names:
                for i in mentions(c, n)[0]:
                    wr = is_write(toks, i)
                    what[id(toks[i])] = ('g', n, wr)
                    (own[name].w if wr else own[name].r)['g'].add(n)
            for i in range(c.body[0], len(toks) - 1):
                t, p, nx = toks[i], toks[i - 1].text, toks[i + 1].text
                if t.kind != td.IDENT or id(t) in what:
                    continue
                if p in ('.', '->'):
                    if nx == '(':
                        continue                    # a member function of the runtime: dim(), size(), live()
                    wr = is_write(toks, i)
                    what[id(t)] = ('f', t.text, wr)
                    (own[name].w if wr else own[name].r)['f'].add(t.text)
                    own[name].r['d'] |= reads_deleted(t.text)
                elif t.text.startswith('bbDelete') and nx in ('(', '<'):
                    what[id(t)] = ('e', t.text, False)
                    own[name].add(delete_fx(toks, i))
                elif nx == '<' and t.text in engine:            # bbNew<T>(), bbFirst<T>()
                    what[id(t)] = ('e', t.text, False)
                    own[name].add(engine[t.text])
                elif nx == '(' and p == '::' and toks[i - 2].text == 'eng' and t.text in engine:
                    what[id(t)] = ('e', t.text, False)          # eng::CreatePivot(): the command
                    own[name].add(engine[t.text])
                elif nx == '(' and p != '::' and t.text not in NOCALL:
                    if t.text in funcs:
                        what[id(t)] = ('c', t.text, False)
                        calls[name].add(t.text)
                    elif t.text in engine:
                        what[id(t)] = ('e', t.text, False)
                        own[name].add(engine[t.text])
    total = {n: Fx() for n in funcs}
    for n in funcs:
        total[n].add(own[n])
    changed = True
    while changed:
        changed = False
        for n in funcs:
            for callee in calls[n]:
                changed |= total[n].add(total[callee])

    hits, pairs = [], Counter()

    def judge_all(toks, c, name):
        for whole in lint.statements(toks):
            for st in for_parts(whole):
                bodies = lambda_bodies(st)
                judge(st, bodies, what, total, engine, reads_deleted, hits, pairs, c, name)
                for a, b in bodies:                 # the statements of a lambda body are statements of their own
                    judge_all(st[a + 1:b], c, name)

    for name, cs in funcs.items():
        for c in cs:
            judge_all(c.tokens[c.body[0] + 1:c.body[1] - 1] if c.tokens[c.body[0]].text == '{'
                      else c.tokens[c.body[0]:c.body[1]], c, name)
    return hits, pairs, total, funcs


def judge(st, bodies, what, total, engine, reads_deleted, hits, pairs, c, fname):
    units, split, stack, close = [], None, [], {}
    for i, t in enumerate(st):
        if t.kind == td.PUNCT:
            if t.text in ('(', '[', '{'):
                stack.append(i)
            elif t.text in (')', ']', '}') and stack:
                close[stack.pop()] = i
            elif not stack and split is None and t.text in ASSIGN:
                split = i
    for i, t in enumerate(st):
        w = what.get(id(t))
        if not w:
            continue
        kind, n, wr = w
        fx, span = Fx(), None
        if kind in ('g', 'f'):
            if wr and split is not None and i < split:
                continue                            # the target of the statement's assignment: written last
            (fx.w if wr else fx.r)[kind].add(n)
            if kind == 'f':
                fx.r['d'] |= reads_deleted(n)
        else:
            fx = total[n] if kind == 'c' else engine[n]
            if i + 1 in close:                      # not for a template call: its arguments stay unsequenced
                span = (i + 1, close[i + 1])
        units.append((i, kind, n, fx, span))
    if len(units) < 2:
        return
    for a in range(len(units)):
        for b in range(a + 1, len(units)):
            (i, ki, ni, fi, si), (j, kj, nj, fj, sj) = units[a], units[b]
            if si and si[0] < j < si[1] or sj and sj[0] < i < sj[1]:
                continue                            # one is an argument of the other
            if split is not None and (i < split) != (j < split):
                continue                            # the right side of an assignment comes first
            if any(x < i < y and x < j < y for x, y in bodies):
                continue                            # both in one lambda body: judged with its statements
            if ki in ('c', 'e') and kj in ('c', 'e'):
                pairs['pairs of calls'] += 1
            met = fi.meets(fj)
            if met:
                row = ('src/%s:%d' % (c.file, st[0].line), fname, '%s %s' % (ki, ni), '%s %s' % (kj, nj),
                       ' '.join(sorted(met))[:120], ' '.join(t.text for t in st)[:200])
                hits.append(row)


SELFTEST = '''
struct T : bbObj { int v = 0; };
struct U : bbObj { int w = 0; };
int X, Y;
bbArray<int> A;
bbRef<T> R;
int bump() { X += 10; return 1; }
int deep() { return bump(); }
int pure(int v) { return v + 1; }
int rnd() { return Rand(1, 2); }
int mk() { return CreatePivot(); }
int wf() { R->v = 1; return 0; }
int del(bbRef<U> u) { bbDelete(u); return 0; }
int delT(bbRef<T> t) { bbDelete(t); return 0; }
int abump() { A(1) = 2; return 1; }
void h1() { int a = X + bump(); }
void h2() { int a = 0; a = deep() + X; }
void h3() { int a = pure(X) + bump(); }
void h4() { int a = pure(bump() + X); }
void h5() { int a = X + rnd() + rnd(); }
void h6() { int a = EntityX(X) + mk(); }
void h7() { int a = R->v + wf(); }
void h8() { int a = A(1) + abump(); }
void h9() { for (int k = 0; X < bump(); k++) {} }
void h10(bbRef<T> t) { int a = R->v + delT(t); }
void h11() { int a = rnd() + rnd(); }
void h12() { int a = X + [&] { return bump(); }(); }
void h13() { while ([&] { return X + bump(); }()) {} }
void h14(int s) { int a = GetSurfaceBrush(s) + GetBrushTexture(s); }
void h15() { int a = eng::EntityX(X) + mk(); }
void n1() { int a = bump(); X = bump(); X += bump(); }
void n2() { int a = pure(X) + pure(Y); }
void n3() { int a = pure(bump()) + Y; }
void n4() { int a = A(1) + bump(); }
void n5() { int a = 0; a = X; a = a + bump(); }
void n6(bbRef<U> u) { int a = R->v + del(u); }
void n7() { while ([&] { int k = bump(); return k + X; }()) {} }
void n8() { int a = MilliSecs() + MilliSecs() + X; }
void n9() { A(pure(X)) = bump(); }
'''


def selftest(root):
    """The rules of mentions() and is_write(), then planted statements of each kind in a one-file tree:
    exactly h1..h15 must be hits."""
    def run(src, name='G'):
        c = next(c for c in td.chunk(td.code(td.lex(src.encode(), 't')[0]), 't') if c.kind == 'function')
        free, hid = mentions(c, name)
        return len(free), hid, any(is_write(c.tokens, i) for i in free)

    assert run('void f() { G = 1; x = G + a.G + b->G; }') == (2, False, True)
    assert run('void f(int G) { G = 1; }') == (0, True, False)
    assert run('void f(bbRef<Room> &G, int a = 2) { G = 1; }') == (0, True, False)
    assert run('void f(int a = G) { a++; }') == (1, False, False)
    assert run('void f() { int G = 0; G++; }') == (0, True, False)
    assert run('void f() { G++; { float G; G = 1.0f; } G(1, 2) = 3; }') == (2, True, True)
    assert run('void f() { { std::string a, G; } x = G; }') == (1, True, False)
    assert run('void f() { for (int G = 0; G < 3; G++) { x = G; } y = G; }') == (1, True, False)
    assert run('void f() { for (bbRef<T> G : each<T>()) x = G; y = G[2]; }') == (1, True, False)
    assert run('void f() { T *G = p; G->x = 1; }') == (0, True, False)
    assert run('void f() { x = a * G; y = ::G; }') == (2, False, False)
    assert run('void f() { int G = 1; ::G = 2; }') == (1, True, True)
    assert run('void f() { G.dim(3); --G; if (G == 1) return; }') == (3, False, True)
    assert run('void f() { x = G[1]; y = G(1) + 2; z = G->w; G->w = 1; }') == (4, False, False)

    with tempfile.TemporaryDirectory(prefix='evalorder_selftest_') as tmp:
        with open(os.path.join(tmp, 't.cpp'), 'w') as f:
            f.write(SELFTEST)
        hits = scan(root, {'X', 'Y', 'A', 'R'}, tmp)[0]
    assert {h[1] for h in hits} == {'h%d' % k for k in range(1, 16)}, sorted({h[1] for h in hits})


def alias_names(root):
    """The names that src/game/app/legacy_globals.h declares: "inline constinit T &Name = gGame.sub.member;"."""
    with open(os.path.join(root, ALIASES), encoding='latin-1') as f:
        return set(re.findall(r'^inline constinit .*&(\w+) = gGame\.\w+\.\w+;$', f.read(), re.M))


def main():
    ap = argparse.ArgumentParser(description='Statements whose result depends on the order of unsequenced operands.')
    ap.add_argument('root', nargs='?', default=ROOT, help='a working tree (default: the one this file is in)')
    ap.add_argument('--selftest', action='store_true', help='run only the self-test')
    ap.add_argument('--why', action='append', default=[], help='print what this function reads and writes')
    a = ap.parse_args()
    selftest(a.root)
    if a.selftest:
        print('evalorder_test: PASS')
        return 0
    names = alias_names(a.root)
    if not names:
        sys.exit('evalorder: no alias found in %s' % os.path.join(a.root, ALIASES))
    hits, pairs, total, funcs = scan(a.root, names)
    for n in a.why:
        if n not in total:
            sys.exit('evalorder: no function %s' % n)
        for rw, sets in (('reads', total[n].r), ('writes', total[n].w)):
            for k in KINDS:
                print('%s %s %s: %s' % (n, rw, k, ' '.join(sorted(sets[k]))))
    for where, fname, u, v, met, text in hits:
        print('HIT %s in %s: [%s] against [%s] meet in %s\n    %s' % (where, fname, u, v, met, text))
    print('evalorder: %d functions, %d aliases; unsequenced %s' % (
        len(funcs), len(names), ', '.join('%s %d' % kv for kv in sorted(pairs.items())) or 'pairs of calls 0'))
    statements = len({(h[0], h[5]) for h in hits})
    print('EVALORDER: HITS %d pairs in %d statements' % (len(hits), statements) if hits else
          'EVALORDER: PASS (no statement has unsequenced operands whose effects meet)')
    return 1 if hits else 0


if __name__ == '__main__':
    sys.exit(main())
