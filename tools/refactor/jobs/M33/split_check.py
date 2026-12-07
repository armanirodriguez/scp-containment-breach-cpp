"""Token check of the M33 save structure: SaveGame split into section functions (save/save_game.cpp), and the
regions that LoadGame and LoadGameQuick share as reader functions (save/load_game.cpp). Python 3.11, standard
library and tokdiff.py only.

    python tools/refactor/jobs/M33/split_check.py OLD_TREE NEW_TREE

OLD_TREE and NEW_TREE hold src/ of the commit before and of the commit after (git archive <rev> src). A helper is a
static function of the NEW file that the OLD file does not have; a call is a statement "helper(args);" at the top
level of a target function (SaveGame; LoadGame and LoadGameQuick). Checks, per target:
1. Tokens, comments included: NEW target with every call replaced by the helper's body equals OLD target. In
   save_game.cpp the declarations of locals with a literal initialiser or none are left out on both sides
   (SaveGame's locals went to the sections); in load_game.cpp the loaders keep theirs and only the declarations
   that a helper puts in front of its region are left out.
2. The declarations a helper adds are copies (type, name, literal initialiser or none) of declarations of the
   OLD target. Every local of the OLD target that the region names is declared by the helper (in front of or
   inside the region) or is a parameter. Parameters and arguments have the same names, in order; a parameter
   has the type of the local; one passed by value is not assigned in the region.
3. Every local a helper declares is private: in the region, and in the rest of the OLD target after it, the first
   access on every path is a write. The rule is textual (ARCHITECTURE.md 7.3): "x = <expression without x>;" as
   a statement or as a for-init writes, and so does a declaration of x; any other mention reads; a write inside
   an if, a loop body or a switch is a maybe-write, which does not cover a later read.
4. No region holds a return or goto: in a helper it would leave only the helper, and the target would go on. No
   local a helper declares is declared again in an inner scope of the OLD target (a for-init included): the
   access rule would take that declaration for a write of the local.
Last line: "SPLIT: PROVEN ..." (exit 0) or "SPLIT: FAILED ..." (exit 1).
"""
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
import tokdiff  # noqa: E402

FILES = [('src/game/save/save_game.cpp', ['SaveGame'], True),
         ('src/game/save/load_game.cpp', ['LoadGame', 'LoadGameQuick'], False)]
OPEN = {'(': ')', '[': ']', '{': '}'}
TYPE_START = {'int', 'float', 'bool', 'std', 'bbRef', 'SaveWriter', 'SaveReader'}
LITERAL = re.compile(r'^(-?[0-9.][0-9A-Za-z.]*|"[^"]*"|nullptr)$')


class Fail(Exception):
    pass


def need(ok, msg):
    if not ok:
        raise Fail(msg)


def toks(tree, rel):
    path = os.path.join(tree, rel)
    with open(path, 'rb') as f:
        t, issues = tokdiff.lex(f.read(), path)
    need(not issues, '%s: %s' % (rel, issues))
    return t


def close(t, i):
    """The index of the bracket that closes t[i] (comments skipped)."""
    depth = 0
    for j in range(i, len(t)):
        if t[j].kind == tokdiff.COMMENT:
            continue
        if t[j].text in OPEN:
            depth += 1
        elif t[j].text in OPEN.values():
            depth -= 1
            if depth == 0:
                return j
    raise Fail('unbalanced brackets at line %d' % t[i].line)


def code(t, a, b):
    """Indices of the non-comment tokens in t[a:b]."""
    return [k for k in range(a, b) if t[k].kind != tokdiff.COMMENT]


def depth_at(t, a, k):
    d = 0
    for j in code(t, a, k):
        d += 1 if t[j].text in OPEN else -1 if t[j].text in OPEN.values() else 0
    return d


def functions(t):
    """{name: (head start, "(", "{", "}")} of the function definitions at file level."""
    out, i = {}, 0
    while i < len(t):
        if t[i].kind == tokdiff.IDENT and i + 1 < len(t) and t[i + 1].text == '(':
            p = close(t, i + 1)
            if p + 1 < len(t) and t[p + 1].text == '{':
                h = i
                while h > 0 and t[h - 1].kind not in (tokdiff.COMMENT, tokdiff.DIRECTIVE) and t[h - 1].text not in (';', '}'):
                    h -= 1
                b = close(t, p + 1)
                need(t[i].text not in out, 'two functions %s' % t[i].text)
                out[t[i].text] = (h, i + 1, p + 1, b)
                i = b + 1
                continue
        i = close(t, i) + 1 if t[i].text == '{' else i + 1
    return out


def mentions(t, a, b, name):
    return [k for k in code(t, a, b) if t[k].kind == tokdiff.IDENT and t[k].text == name
            and not (k > 0 and t[k - 1].text in ('.', '->', '::'))]


def declares(t, a, b):
    """The declarators of a declaration "TYPE x [= ...|{...}] [, y ...];" that is t[a:b] -> [(type, name, init)],
    else None. TYPE: int, float, bool, std::string, bbRef<T>, SaveWriter, SaveReader; init: its token texts."""
    c = code(t, a, b)
    w = [t[k].text for k in c]
    if not w or w[-1] != ';':
        return None
    if w[0] in ('int', 'float', 'bool', 'SaveWriter', 'SaveReader'):
        n = 1
    elif w[:3] == ['std', '::', 'string']:
        n = 3
    elif w[:2] == ['bbRef', '<'] and len(w) > 4 and w[3] == '>':
        n = 4
    else:
        return None
    typ, out, k = ' '.join(w[:n]), [], n
    while k < len(w) - 1:
        if t[c[k]].kind != tokdiff.IDENT or w[k] in tokdiff.KEYWORDS:
            return None
        name, k = w[k], k + 1
        s = k
        if w[k] == '{':
            k = c.index(close(t, c[k])) + 1
        elif w[k] == '=':
            while k < len(w) - 1 and not (w[k] == ',' and depth_at(t, c[s], c[k]) == 0):
                k += 1
        out.append((typ, name, tuple(w[s:k])))
        if k < len(w) - 1:
            if w[k] != ',':
                return None
            k += 1
    return out or None


def literal(init):
    return init == () or (len(init) == 2 and init[0] == '=' and LITERAL.match(init[1]) is not None)


def all_decls(t, a, b):
    """[(name, type, init)] of every declaration statement in t[a:b], at any depth."""
    out = []
    for k in range(a, b):
        if t[k].text in TYPE_START and (k == a or t[k - 1].text in (';', '{', '}', '(')
                                        or t[k - 1].kind == tokdiff.COMMENT):
            e = k
            while e < b and t[e].text != ';':
                e = close(t, e) + 1 if t[e].text in OPEN else e + 1
            for typ, name, init in (declares(t, k, e + 1) if e < b else None) or []:
                out.append((name, typ, init))
    return out


# ---------------------------------------------------------------- statements and the access rule
class St:
    """kind: simple, block, if, for, while, do, switch, label; a, b: its tokens t[a:b]."""
    def __init__(self, kind, a, b, **kw):
        self.kind, self.a, self.b = kind, a, b
        self.__dict__.update(kw)


def skip_comments(t, i, b):
    while i < b and t[i].kind == tokdiff.COMMENT:
        i += 1
    return i


def parse_seq(t, a, b):
    out, i = [], skip_comments(t, a, b)
    while i < b:
        s = parse_one(t, i, b)
        out.append(s)
        i = skip_comments(t, s.b, b)
    return out


def parse_one(t, i, b):
    w = t[i].text
    if w == '{':
        e = close(t, i)
        return St('block', i, e + 1, body=parse_seq(t, i + 1, e))
    if w in ('if', 'while', 'switch', 'for'):
        p = skip_comments(t, i + 1, b)
        need(t[p].text == '(', 'line %d: no "(" after %s' % (t[i].line, w))
        q = close(t, p)
        body = parse_one(t, skip_comments(t, q + 1, b), b)
        if w == 'if':
            e = skip_comments(t, body.b, b)
            other = parse_one(t, skip_comments(t, e + 1, b), b) if e < b and t[e].text == 'else' else None
            return St('if', i, (other or body).b, cond=(p + 1, q), then=body, other=other)
        if w == 'for':
            semis = [k for k in code(t, p + 1, q) if t[k].text == ';' and depth_at(t, p + 1, k) == 0]
            need(len(semis) == 2, 'line %d: not a three-part for' % t[i].line)
            return St('for', i, body.b, init=(p + 1, semis[0] + 1), cond=(semis[0] + 1, semis[1]),
                      inc=(semis[1] + 1, q), body=body)
        return St(w, i, body.b, cond=(p + 1, q), body=body)
    if w == 'do':
        body = parse_one(t, skip_comments(t, i + 1, b), b)
        k = skip_comments(t, body.b, b)
        need(t[k].text == 'while', 'line %d: do without while' % t[i].line)
        p = skip_comments(t, k + 1, b)
        q = close(t, p)
        return St('do', i, skip_comments(t, q + 1, b) + 1, body=body, cond=(p + 1, q))
    if w in ('case', 'default'):
        k = i
        while not (t[k].text == ':' and t[k + 1].text != ':' and t[k - 1].text != ':'):
            k += 1
        return St('label', i, k + 1)
    need(w not in ('goto', 'else'), 'line %d: %s where a statement starts' % (t[i].line, w))
    k = i
    while True:
        need(k < b, 'line %d: a statement without ";"' % t[i].line)
        if t[k].kind != tokdiff.COMMENT:
            if t[k].text in OPEN:
                k = close(t, k)
            elif t[k].text == ';':
                return St('simple', i, k + 1)
        k += 1


def assigns(t, a, b, name):
    """t[a:b], a statement or a for-init with its ";", is "name = <expression without name>;"."""
    c = code(t, a, b)
    return (len(c) > 3 and t[c[-1]].text == ';' and t[c[0]].text == name and t[c[1]].text == '='
            and not mentions(t, c[2], c[-1], name))


def access(t, s, name):
    """First access of name in statement s: 'W' (written first on every path), 'R' (may be read first),
    'C' (maybe written, never read first) or None (not mentioned)."""
    m = lambda r: mentions(t, r[0], r[1], name)  # noqa: E731
    if s.kind == 'label':
        return None
    if s.kind == 'simple':
        if not m((s.a, s.b)):
            return None
        d = declares(t, s.a, s.b)
        if d and any(x[1] == name for x in d):
            return 'W'
        return 'W' if assigns(t, s.a, s.b, name) else 'R'
    if s.kind == 'block':
        return seq(t, s.body, name)
    if s.kind == 'if':
        if m(s.cond):
            return 'R'
        x, y = access(t, s.then, name), access(t, s.other, name) if s.other else None
        if 'R' in (x, y):
            return 'R'
        return 'W' if x == y == 'W' else None if x is None and y is None else 'C'
    if s.kind == 'for':
        d = declares(t, *s.init)
        if d and any(x[1] == name for x in d):
            return None                                  # a variable of the for
        if assigns(t, *s.init, name):
            return 'W'
        if m(s.init) or m(s.cond) or m(s.inc):
            return 'R'
        x = access(t, s.body, name)
        return 'R' if x == 'R' else 'C' if x else None
    if s.kind == 'while':
        if m(s.cond):
            return 'R'
        x = access(t, s.body, name)
        return 'R' if x == 'R' else 'C' if x else None
    if s.kind == 'do':
        x = access(t, s.body, name)
        return x if x in ('W', 'R') else 'R' if m(s.cond) else x
    if s.kind == 'switch':
        if m(s.cond):
            return 'R'
        groups = [[]]
        for x in s.body.body if s.body.kind == 'block' else [s.body]:
            if x.kind == 'label':
                groups.append([])
            else:
                groups[-1].append(x)
        res = [seq(t, g, name) for g in groups]
        return 'R' if 'R' in res else 'C' if any(res) else None
    raise Fail('unknown statement')


def seq(t, stmts, name):
    maybe = False
    for s in stmts:
        x = access(t, s, name)
        if x in ('W', 'R'):
            return x
        maybe |= x == 'C'
    return 'C' if maybe else None


# ---------------------------------------------------------------- the check
def helper_params(t, fn, name):
    h, p, o, _ = fn[name]
    need([t[k].text for k in code(t, h, p)] == ['static', 'void', name], '%s is not "static void %s(...)"'
         % (name, name))
    params, cur = [], []
    for k in code(t, p + 1, o - 1) + [None]:
        if k is None or (t[k].text == ',' and depth_at(t, p + 1, k) == 0):
            if cur:
                need(len(cur) >= 2, '%s: a parameter without a name' % name)
                params.append((' '.join(x for x in cur[:-1] if x not in ('&', 'const')), cur[-1], '&' in cur,
                               'const' in cur))
            cur = []
        else:
            cur.append(t[k].text)
    return params


def stripped(t, stmts, strip):
    """Token indices of the top-level declarations with literal initialisers among stmts, if strip, and those
    declarations."""
    out, decls = set(), []
    for s in stmts:
        d = declares(t, s.a, s.b) if strip and s.kind == 'simple' else None
        if d and all(literal(i) for _, _, i in d):
            out.update(range(s.a, s.b))
            decls += d
    return out, decls


def check_target(O, N, fo, fn, helpers, target, strip):
    oh, _, oa, ob = fo[target]
    nh, _, na, nb = fn[target]
    need([O[k].text for k in code(O, oh, oa)] == [N[k].text for k in code(N, nh, na)], '%s: the head changed' % target)
    ostm = parse_seq(O, oa + 1, ob)
    nested = {name for s in ostm if s.kind != 'simple' for name, _, _ in all_decls(O, s.a, s.b)}
    olocals = {}
    for name, typ, init in all_decls(O, oa + 1, ob):
        olocals.setdefault(name, (typ, init))
    oskip, _ = stripped(O, ostm, strip)
    old_seq = [(tokdiff.key(O[k]), k) for k in range(oa + 1, ob) if k not in oskip]

    nstm = parse_seq(N, na + 1, nb)
    nskip, _ = stripped(N, nstm, strip)
    calls = {s.a: s for s in nstm if s.kind == 'simple' and N[s.a].text in helpers and N[s.a + 1].text == '('}
    synth, regions, k = [], [], na + 1
    while k < nb:
        if k in nskip:
            k += 1
            continue
        if k not in calls:
            synth.append(tokdiff.key(N[k]))
            k += 1
            continue
        s, h = calls[k], N[k].text
        params = helper_params(N, fn, h)
        args = [N[j].text for j in code(N, k + 2, s.b - 2) if N[j].text != ',']
        need(args == [p[1] for p in params], '%s line %d: the arguments of %s are not its parameters'
             % (target, N[k].line, h))
        _, _, ho, he = fn[h]
        hstm = parse_seq(N, ho + 1, he)
        if strip:
            hskip, added = stripped(N, hstm, True)
            body = [j for j in range(ho + 1, he) if j not in hskip]
        else:
            lead = []                                # the declarations in front, any of which the helper added
            for st in hstm:
                d = declares(N, st.a, st.b) if st.kind == 'simple' else None
                if not d:
                    break
                lead.append((st, d))
            for n in range(len(lead) + 1):           # the fewest whose removal makes the body the OLD code there
                body = list(range(lead[n - 1][0].b if n else ho + 1, he))
                want = [tokdiff.key(N[j]) for j in body]
                if [x[0] for x in old_seq[len(synth):len(synth) + len(want)]] == want:
                    added = [x for _, d in lead[:n] for x in d]
                    break
            else:
                raise Fail('%s line %d: the body of %s is not the OLD code at that place' % (target, N[k].line, h))
        regions.append((h, len(synth), len(synth) + len(body), params, added))
        synth += [tokdiff.key(N[j]) for j in body]
        k = s.b
    if synth != [x[0] for x in old_seq]:
        i = next((i for i, (a, b) in enumerate(zip(synth, old_seq)) if a != b[0]), min(len(synth), len(old_seq)))
        raise Fail('%s: NEW with the helpers inlined differs from OLD at OLD line %d' % (
            target, O[old_seq[i][1]].line if i < len(old_seq) else O[ob].line))
    if strip:                                        # what the NEW target names outside the calls
        names = {N[j].text for j in code(N, na + 1, nb) if j not in nskip and N[j].kind == tokdiff.IDENT
                 and not any(a <= j < calls[a].b for a in calls) and N[j - 1].text not in ('.', '->', '::')}
        own = {name for name, _, _ in all_decls(N, na + 1, nb)}
        need(not (names & set(olocals)) - own, '%s names locals it does not declare: %s'
             % (target, sorted((names & set(olocals)) - own)))

    lines = ['%s: %d calls; equal to OLD with the helpers inlined, %d tokens%s'
             % (target, len(regions), len(old_seq), ' (declarations of locals left out)' if strip else '')]
    for h, a0, a1, params, added in regions:
        lo, hi = old_seq[a0][1], old_seq[a1 - 1][1] + 1      # the region in OLD
        need(all(not (s.a < lo < s.b or s.a < hi < s.b) for s in ostm),
             '%s: the region is not whole statements of OLD %s' % (h, target))
        need(not any(O[j].text in ('return', 'goto') for j in code(O, lo, hi)),
             '%s: its region holds a return or goto, which would leave the helper, not %s' % (h, target))
        addn = set()
        for typ, name, init in added:
            need(name in olocals, '%s declares %s, which is no local of OLD %s' % (h, name, target))
            need((typ, init) == olocals[name], '%s declares %s %s %s, OLD %s %s %s'
                 % (h, typ, name, ' '.join(init), target, olocals[name][0], ' '.join(olocals[name][1])))
            need(literal(init), '%s: the initialiser of %s is not a literal' % (h, name))
            need(name not in nested, '%s declares %s, which OLD %s declares again in an inner scope (the access rule '
                 'would take that one for the local)' % (h, name, target))
            addn.add(name)
        inner = {name for name, _, _ in all_decls(O, lo, hi)}
        used = {O[j].text for j in code(O, lo, hi) if O[j].kind == tokdiff.IDENT and O[j].text in olocals
                and O[j - 1].text not in ('.', '->', '::')}
        pnames = {p[1] for p in params}
        for name in sorted(used - inner - addn - pnames):
            raise Fail('%s names %s, a local of OLD %s, and does not declare it' % (h, name, target))
        for typ, name, ref, const in params:
            need(name in olocals and typ == olocals[name][0], '%s: parameter %s %s is no local of OLD %s of that type'
                 % (h, typ, name, target))
            if not ref:
                for j in mentions(O, lo, hi, name):
                    need(O[j + 1].text not in ('=', '+=', '-=', '*=', '/=', '++', '--') and O[j - 1].text not in
                         ('++', '--', '&'), '%s may change its value parameter %s' % (h, name))
        region = [s for s in ostm if lo <= s.a and s.b <= hi]
        before = [s for s in ostm if s.b <= lo]
        rest = [s for s in ostm if s.a >= hi]
        fresh = []
        for name in sorted(addn):
            if seq(O, region, name) == 'R':
                # Still private if OLD declares it at its top level and names it nowhere else before the region:
                # the region then starts from the initialiser, as the helper's copy does (ARCHITECTURE.md 7.3).
                decl = [s for s in before if s.kind == 'simple' and any(x[1] == name for x in declares(O, s.a, s.b) or [])]
                need(len(decl) == 1 and not any(mentions(O, s.a, s.b, name) for s in before if s is not decl[0]),
                     '%s may read %s before writing it' % (h, name))
                fresh.append(name)
            need(seq(O, rest, name) != 'R', 'OLD %s may read %s after the region of %s before writing it'
                 % (target, name, h))
        lines.append('  %s: OLD lines %d-%d; private %s%s; parameters %s'
                     % (h, O[lo].line, O[hi - 1].line, ', '.join(sorted(addn)) or '-',
                        ' (%s untouched before it: from the initialiser)' % ', '.join(fresh) if fresh else '',
                        ', '.join(('const ' if c else '') + ty + (' &' if r else ' ') + n for ty, n, r, c in params)))
    return lines, {r[0] for r in regions}


def main(old_tree, new_tree):
    total = 0
    try:
        for rel, targets, strip in FILES:
            O, N = toks(old_tree, rel), toks(new_tree, rel)
            fo, fn = functions(O), functions(N)
            need(set(fo) <= set(fn), '%s: functions went away: %s' % (rel, sorted(set(fo) - set(fn))))
            helpers = [h for h in fn if h not in fo]
            print('%s: %d helpers' % (rel, len(helpers)))
            called = set()
            for target in targets:
                lines, used = check_target(O, N, fo, fn, helpers, target, strip)
                called |= used
                print('\n'.join(lines))
            need(called == set(helpers), '%s: helpers that no target calls: %s' % (rel, sorted(set(helpers) - called)))
            total += len(helpers)
    except Fail as e:
        print('SPLIT: FAILED ' + str(e))
        return 1
    print('SPLIT: PROVEN %d helpers; each target equals OLD with its helpers inlined, the helpers\' locals are '
          'private' % total)
    return 0


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    sys.exit(main(sys.argv[1], sys.argv[2]))
