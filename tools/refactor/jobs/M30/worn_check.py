#!/usr/bin/env python3
"""worn_check.py OLD_TREE NEW_TREE - proves the hand move of M30 that made the worn-frame chain of DrawGUI
(src/game/ui/hud.cpp) ItemKind::isWorn (src/content/items/inventory.cpp). extract.py cannot do it: each branch
body "if (COND) Rect(x - 3, y - 3, width + 6, height + 6);" becomes a handler "return COND;" and the Rect stays
in DrawGUI behind the lookup.

Checks, on the tokens (comments included) of trees exported with git archive:
  1. every branch of the chain is 'sel == "KEY"' with the body "if (COND) Rect(...);" and maybe comments;
  2. NEW hud.cpp == OLD hud.cpp with the chain statement replaced by LOOKUP below;
  3. registerWorn of NEW inventory.cpp is one 'content::set(reg, "KEY", &ItemKind::isWorn, NAME);' per branch, in
     chain order, and NAME is 'static bool NAME(const core::Ref<Item> &item, const Game &g) { return COND; }'
     with the COND and the comments of that branch;
  4. NEW inventory.cpp without those handlers and lines == OLD inventory.cpp.
Last line: "WORN: PROVEN n branches ..." (exit 0) or "WORN: FAILED ..." (exit 1). Python 3.11, standard library.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
import tokdiff as T  # noqa: E402

HEAD = 'if ( std :: string sel = Inventory ( n ) -> itemtemplate -> tempname ;'.split()
RECT = ') Rect ( x - 3 , y - 3 , width + 6 , height + 6 ) ;'.split()
LOOKUP = ('if (const ItemKind *kind = g.reg.itemKinds.find(Inventory(n)->itemtemplate->tempname); kind != nullptr && '
          'kind->isWorn && kind->isWorn(Inventory(n), g)) Rect(x - 3, y - 3, width + 6, height + 6);')
SIG = 'static bool NAME ( const core :: Ref < Item > & item , const Game & g ) {'.split()


def toks(tree, rel):
    with open(os.path.join(tree, rel), 'rb') as f:
        return T.lex(f.read(), rel)[0]


def close(ts, i):
    """Index of the bracket that closes the one at i."""
    depth = 0
    for j in range(i, len(ts)):
        depth += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(ts[j].text, 0) if ts[j].kind != T.COMMENT else 0
        if depth == 0:
            return j
    raise ValueError('unbalanced at %d' % i)


def texts(ts):
    return [t.text for t in ts if t.kind != T.COMMENT]


def fail(msg):
    print('WORN: FAILED ' + msg)
    sys.exit(1)


def main(old, new):
    hud = 'src/game/ui/hud.cpp'
    inv = 'src/content/items/inventory.cpp'
    o = toks(old, hud)
    code = [(i, t) for i, t in enumerate(o) if t.kind != T.COMMENT]
    words = [t.text for _, t in code]
    at = [k for k in range(len(words)) if words[k:k + len(HEAD)] == HEAD]
    if len(at) != 1:
        fail('the chain head is in OLD %s %d times' % (hud, len(at)))
    start = code[at[0]][0]
    branches, i = [], start                    # (key, COND tokens, comment texts)
    while True:
        p = close(o, i + 1)                    # the condition of this branch
        cond = texts(o[i + 2:p])
        if cond[:len(HEAD) - 2] == HEAD[2:]:
            cond = cond[len(HEAD) - 2:]
        if len(cond) != 3 or cond[:2] != ['sel', '=='] or o[p - 1].kind != T.STRING:
            fail('line %d: the condition is not sel == "KEY"' % o[i].line)
        b = p + 1
        e = close(o, b)
        body = o[b + 1:e]
        bc = [t for t in body if t.kind != T.COMMENT]
        q = close(bc, 1) if len(bc) > 1 and bc[0].text == 'if' else -1
        if q < 0 or texts(bc[q:]) != RECT:
            fail('line %d: the body is not "if (COND) Rect(...);"' % o[b].line)
        branches.append((cond[2][1:-1], texts(bc[2:q]), [t.text.rstrip() for t in body if t.kind == T.COMMENT]))
        if e + 1 < len(o) and o[e + 1].text == 'else':
            i = e + 2
            if o[i].text != 'if':
                fail('line %d: a final else' % o[i].line)
            continue
        end = e + 1
        break
    # 2. hud.cpp
    expect = texts(o[:start]) + texts(T.lex(LOOKUP.encode('latin-1'), 'lookup')[0]) + texts(o[end:])
    n = toks(new, hud)
    if texts(n) != expect or [t.text.rstrip() for t in n if t.kind == T.COMMENT] != \
            [t.text.rstrip() for t in o[:start] + o[end:] if t.kind == T.COMMENT]:
        fail('NEW %s is not OLD with the chain replaced by the lookup' % hud)
    # 3. inventory.cpp: handlers and registration lines
    v = toks(new, inv)
    handlers, cut = {}, []
    for k in range(len(v)):
        w = [t.text for t in v[k:k + len(SIG)]]
        if len(w) == len(SIG) and w[:2] == SIG[:2] and w[3:] == SIG[3:]:
            e = close(v, k + len(SIG) - 1)
            body = v[k + len(SIG):e]
            bc = [t for t in body if t.kind != T.COMMENT]
            if not bc or bc[0].text != 'return' or bc[-1].text != ';' or ';' in texts(bc[:-1]):
                fail('%s: %s is not "return COND;"' % (inv, w[2]))
            handlers[w[2]] = (texts(bc[1:-1]), [t.text.rstrip() for t in body if t.kind == T.COMMENT])
            cut.append((k, e + 1))
    regs = []
    for k in range(len(v) - 3):
        if [t.text for t in v[k:k + 3]] == ['registerWorn', '(', 'core'] and v[k - 1].text == 'void':
            b = close(v, k + 1) + 1
            e = close(v, b)
            j = b + 1
            while j < e:
                line = [t.text for t in v[j:j + 16]]
                if line[:6] != ['content', '::', 'set', '(', 'reg', ','] or v[j + 6].kind != T.STRING or                         line[7:] != [',', '&', 'ItemKind', '::', 'isWorn', ',', line[13], ')', ';']:
                    fail('%s line %d: not a registration line' % (inv, v[j].line))
                regs.append((line[6][1:-1], line[13]))
                cut.append((j, j + 16))
                j += 16
    if [r[0] for r in regs] != [b[0] for b in branches]:
        fail('the keys of registerWorn are not those of the chain in its order')
    for (key, cond, comments), (_, name) in zip(branches, regs):
        if name not in handlers:
            fail('no handler %s' % name)
        if handlers[name] != (cond, comments):
            fail('%s is not the condition and the comments of the branch "%s"' % (name, key))
    if len(handlers) != len(branches):
        fail('%d handlers for %d branches' % (len(handlers), len(branches)))
    # 4. the rest of inventory.cpp
    keep = [t for k, t in enumerate(v) if not any(a <= k < b for a, b in cut)]
    if [T.key(t) for t in keep] != [T.key(t) for t in toks(old, inv)]:
        fail('NEW %s without the handlers and registration lines differs from OLD' % inv)
    print('WORN: PROVEN %d branches of the worn-frame chain of DrawGUI: each handler returns the condition of its branch'
          ' token for token; hud.cpp and inventory.cpp otherwise unchanged' % len(branches))


if __name__ == '__main__':
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(sys.argv[1], sys.argv[2])
