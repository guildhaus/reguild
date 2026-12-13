"""mss32joint.py: the placements of sfx's hidden mss32 imports that give the exe's and the TL's mss32 order at once.

    python tools/iat/mss32joint.py [--exe DIR] [--tl DIR] [--out FILE]

Both targets link sfx.c alike, so its 20 removed wrappers' imports (notes/vc6-data.md, s28) sit at the same places in
both arrays. Every mss32 contribution has the same sort key ("mss32.dll"), so LINK's qsort permutes the batch's
positions the same way whatever the labels are: per target the batch's sorted rank of each position is fixed, and a
placement (which 31 of the 51 positions the visible imports take, in their pull order) is right when sorting the
visible ones by rank gives the image's order. A backtracking search over the positions (the two imports of one
function adjacent: last_error / startup in sfx_Startup, get_preference / waveOutOpen in sfx_OpenDigOutput) prints
the count and writes every joint placement as its gap vector (hidden imports before visible import k = 0..30, then
after the last), one per line, for tools/iat/sfxfit.c. Inputs: LINK /VERBOSE links of both targets (tools/icf/
tl_link.py for the TL; the exe's the same way into build/link/exe_r26). Round 26: 2700 placements, none with a
hidden import before AIL_startup (the exe's has 2).
"""
import argparse, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools', 'icf'))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import iatsim                                           # noqa: E402
import target                                           # noqa: E402

GLUED = ('AIL_startup', 'AIL_waveOutOpen')            # the second import of a function: no function between


def strip(n):
    return n.lstrip('_').split('@')[0]


def ranks(linkdir):
    """the batch's import names in load order and each position's rank among the batch after LINK's sort"""
    A = iatsim.build_array(linkdir)
    order = iatsim.sort_array([a[0] for a in A], [i for i, a in enumerate(A) if a[1] == 'null'])
    idx = [i for i, a in enumerate(A) if a[0] == 'mss32.dll' and a[1] != 'null']
    s = set(idx)
    rank = {i: r for r, i in enumerate([j for j in order if j in s])}
    return [strip(A[i][3]) for i in idx], [rank[i] for i in idx]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--exe', default='build/link/exe_r26')
    ap.add_argument('--tl', default='build/link/tl')
    ap.add_argument('--out', default='build/iat/mss32joint.txt')
    a = ap.parse_args()
    os.chdir(ROOT)
    names, re_ = ranks(a.exe)
    names_t, rt = ranks(a.tl)
    assert names == names_t, 'the two batches differ'
    oe = {strip(n): i for i, n in enumerate(dict(iatsim.pe_imports(target.original('exe')))['mss32.dll'])}
    ot = {strip(n): i for i, n in enumerate(dict(iatsim.pe_imports(target.original('tl')))['mss32.dll'])}
    vis = [n for n in names if n in oe]
    V, N = len(vis), len(names)
    glued = {vis.index(g) for g in GLUED}

    def ok(k1, p1, k2, p2):
        x, y = vis[k1], vis[k2]
        return (re_[p1] < re_[p2]) == (oe[x] < oe[y]) and (rt[p1] < rt[p2]) == (ot[x] < ot[y])
    sols = []

    def rec(k, pos):
        if k == V:
            sols.append(list(pos))
            return
        lo = pos[-1] + 1 if pos else 0
        for p in ([lo] if k in glued else range(lo, N - (V - k) + 1)):
            if all(ok(j, pos[j], k, p) for j in range(k)):
                pos.append(p)
                rec(k + 1, pos)
                pos.pop()
    rec(0, [])

    def gaps(pos):
        g, prev = [], -1
        for p in pos:
            g.append(p - prev - 1)
            prev = p
        return g + [N - 1 - prev]
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, 'w') as f:
        for s in sols:
            f.write(' '.join(map(str, gaps(s))) + '\n')
    print('joint placements %d -> %s' % (len(sols), a.out))


if __name__ == '__main__':
    main()
