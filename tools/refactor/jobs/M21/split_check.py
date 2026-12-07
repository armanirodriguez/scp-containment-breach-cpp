"""Token check of the hand-made M21 split of UpdateEvents (event/update_events.cpp) into the dispatcher and
legacy_update_event. Python 3.11, standard library and tokdiff.py only.

    python tools/refactor/jobs/M21/split_check.py OLD_TREE NEW_TREE

OLD_TREE and NEW_TREE hold src/ of the commit before the split and of the split (git archive <rev> src).
It checks, and stops with an AssertionError where a check fails:
1. The chain statement (do { ... } while (0);) of UpdateEvents in OLD and of legacy_update_event in NEW have the
   same tokens, comments included, apart from the three "return ;" that NEW dropped, each of which directly
   follows "break ;" in OLD.
2. EventScratch (content/events/events.h) in NEW has one member per local of OLD's UpdateEvents with the
   local's type and initialiser, in declaration order; legacy_update_event binds exactly these ("T &x = s.x;"),
   in that order, before its chain, and the chain names no other local of OLD's UpdateEvents than these and e.
3. It prints the rest of update_events.cpp (OLD without the chain, NEW without legacy_update_event) as a diff
   of token lines, for review.
"""
import difflib
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
import tokdiff  # noqa: E402


def toks(tree, rel):
    path = os.path.join(tree, rel)
    with open(path, 'rb') as f:
        t, issues = tokdiff.lex(f.read(), path)
    assert not issues, issues
    return t


def close(t, i):
    """The index after the bracket that closes t[i]."""
    pairs = {'(': ')', '{': '}', '[': ']'}
    depth = 0
    for j in range(i, len(t)):
        if t[j].text in pairs:
            depth += 1
        elif t[j].text in pairs.values():
            depth -= 1
            if depth == 0:
                return j + 1
    raise SystemExit('unbalanced brackets')


def fn_body(t, name):
    """(index of "{", index after "}") of the definition of the function name."""
    for i in range(len(t) - 1):
        if t[i].text == name and t[i + 1].text == '(':
            j = close(t, i + 1)
            if t[j].text == '{':
                return j, close(t, j)
    raise SystemExit('no definition of ' + name)


def chain(t, a, b):
    """(start, end) of the first do-statement in t[a:b]."""
    i = next(k for k in range(a, b) if t[k].text == 'do')
    j = close(t, i + 1)
    assert [x.text for x in t[j:j + 5]] == ['while', '(', '0', ')', ';']
    return i, j + 5


def statements(t, a, b):
    """The code token texts of each ";"-ended statement in t[a:b]."""
    out, k = [], a
    while k < b:
        s = k
        while t[k].text != ';':
            k += 1
        out.append([x.text for x in t[s:k] if x.kind != tokdiff.COMMENT])
        k += 1
    return out


def lines_of(t):
    out, cur, line = [], [], None
    for x in t:
        if x.line != line and cur:
            out.append(' '.join(cur))
            cur = []
        line = x.line
        cur.append(x.text)
    if cur:
        out.append(' '.join(cur))
    return out


def main(old_tree, new_tree):
    rel = 'src/game/event/update_events.cpp'
    O, N = toks(old_tree, rel), toks(new_tree, rel)
    oa, ob = fn_body(O, 'UpdateEvents')
    na, nb = fn_body(N, 'legacy_update_event')
    oc, od = chain(O, oa, ob)
    nc, nd = chain(N, na, nb)

    # 1. the chain
    ot = [tokdiff.key(x) for x in O[oc:od]]
    nt = [tokdiff.key(x) for x in N[nc:nd]]
    drops, keep, k = [], [], 0
    while k < len(ot):
        if [x[1] for x in ot[k:k + 2]] == ['return', ';'] and [x[1] for x in ot[k - 2:k]] == ['break', ';']:
            drops.append(O[oc + k].line)
            k += 2
            continue
        keep.append(ot[k])
        k += 1
    assert keep == nt, 'the chains differ'
    assert len(drops) == 3, drops
    print('1. chain: %d tokens in OLD UpdateEvents (lines %d-%d), %d in NEW legacy_update_event (lines %d-%d); identical '
          'apart from the dropped "return ;" at OLD lines %s, each right after "break ;"'
          % (len(ot), O[oc].line, O[od - 1].line, len(nt), N[nc].line, N[nd - 1].line, ', '.join(map(str, drops))))

    # 2. the locals of OLD UpdateEvents (type, name, initialiser), the members and the bindings
    decl = []
    for st in statements(O, oa + 1, oc):
        if not st or st[0] not in ('int', 'float', 'bbRef', 'bbVec', 'std'):
            continue                                    # (Game &g, CatchErrors, CurrStepSFX = 0, UpdateRooms, for head)
        e = 1 if st[0] in ('int', 'float') else 3 if st[0] == 'std' else st.index('>') + 1
        parts, cur = [], []
        for x in st[e:] + [',']:
            if x == ',':
                parts.append(cur)
                cur = []
            else:
                cur.append(x)
        decl += [(tuple(st[:e]), p[0], tuple(p[2:]) if len(p) > 1 else None) for p in parts]
    byname = {d[1]: d for d in decl}
    H = toks(new_tree, 'src/content/events/events.h')
    ha = next(i for i in range(1, len(H)) if H[i - 1].text == 'struct' and H[i].text == 'EventScratch') + 1
    mem = []
    for st in statements(H, ha + 1, close(H, ha) - 1):
        e = st.index('=') if '=' in st else len(st)
        mem.append((tuple(st[:e - 1]), st[e - 1], tuple(st[e + 1:]) if e < len(st) else None))
    for m in mem:
        assert byname.get(m[1]) == m, (m, byname.get(m[1]))
    order = [d[1] for d in decl]
    assert [m[1] for m in mem] == sorted((m[1] for m in mem), key=order.index), 'members out of declaration order'
    binds = []
    for st in statements(N, na + 1, nc):
        e = st.index('&')
        assert st[e + 2:] == ['=', 's', '.', st[e + 1]], st
        binds.append((tuple(st[:e]), st[e + 1]))
    assert binds == [(m[0], m[1]) for m in mem], 'the bindings differ from the members'
    named = {x.text for x in O[oc:od] if x.kind == tokdiff.IDENT and x.text in byname}
    assert named - {m[1] for m in mem} == {'e'}, named - {m[1] for m in mem}
    print('2. EventScratch: %d members, each with the type and initialiser of its local in OLD UpdateEvents, in '
          'declaration order; legacy_update_event binds exactly these, in that order, before the chain; the chain names '
          'no other local but e; locals it does not name: %s'
          % (len(mem), ', '.join(d[1] for d in decl if d[1] not in named)))

    # 3. the rest, for review
    la = next(i for i in range(na, -1, -1) if N[i].text == 'static' and N[i + 2].text == 'legacy_update_event')
    while la > 0 and N[la - 1].kind == tokdiff.COMMENT:
        la -= 1
    d = difflib.unified_diff(lines_of(O[:oc] + O[od:]), lines_of(N[:la] + N[nb:]), 'OLD without the chain',
                             'NEW without legacy_update_event', lineterm='', n=1)
    print('3. the rest of update_events.cpp, as token lines:')
    print('\n'.join(d))


if __name__ == '__main__':
    main(*sys.argv[1:3])
