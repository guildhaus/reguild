"""tlfit.py: the TL's /OPT:ICF fit with minimal removed functions (round 28, notes/tl-layout-deferred.md).

    python tools/icf/tl_link.py                          the TL's link with /VERBOSE (after dcp build)
    python tools/icf/tlfit.py dump build/icf/tl.txt      the array for tlfit.c, without the round's functions
                                                         (icf_*), groups with icfsim's folds, the wanted survivors
                                                         from tl_survivors.json
    python tools/icf/tlfit.py keys                       the key table of the minimal bodies (build/icf/keytable.json)
    python tools/icf/tlfit.py apply build/icf/tl.txt STATE [mid] [--write]
                                                         a tlfit state (lines: pi a r) as functions in the units

A function of the fit is `void icf_UNIT_N(int *p, int a)`: n stores of a through p (no relocation) and r stores of
a into f3gm's gm_GoodBld (one DIR32 each), the n and r that give the key (16 a, r). `apply` puts the functions of
a unit at its end (after the unit's last COMDAT; a shared unit's in #ifdef DCP_TARGET_tl), in the state's order.
"""
import json, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import icfsim                                           # noqa: E402
import target                                           # noqa: E402

LD = os.path.join(ROOT, 'build', 'link', 'tl')
KEYS = os.path.join(ROOT, 'build', 'icf', 'keytable.json')
COMMENT = ("/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors\n"
           "   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,\n"
           "   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the\n"
           "   image keeps. What this unit lost there is unknown: name, body and place (after %(after)s, the unit's last\n"
           "   function) are ours, the minimum that has the fitted key (%(S)d, %(r)d):\n   %(what)s */\n")


def norm(lab):
    return lab.replace('??_E', '??_G')                  # a deleting destructor's two names share one COMDAT


def dump(out):
    units = icfsim.unit_names(LD, 'tl')
    A = [c for c in icfsim.build_array(LD) if not c['name'].startswith('_icf_')]
    G = icfsim.groups(A, icfsim.discarded(LD))
    want = {norm(r['survivor']) for r in json.load(open(os.path.join(HERE, 'tl_survivors.json')))}
    gid = {}
    for n, g in enumerate(G, 1):
        for c in g:
            gid[id(c)] = n
    disc = icfsim.discarded(LD)
    objs = []
    with open(out, 'w', newline='\n') as f:
        for c in A:
            if c['obj'] not in objs:
                objs.append(c['obj'])
            lab = icfsim.label(c, units)
            d = (c['name'], c['obj'].split('(')[-1].rstrip(')').lower()) in disc
            f.write('%d %d %d %d %d %d %s %s\n' % (c['size'], c['nrel'], objs.index(c['obj']), gid.get(id(c), 0),
                                                   int(gid.get(id(c), 0) > 0 and norm(lab) in want), int(d),
                                                   lab.replace(' ', '_'), c['obj']))
    print('array=%d groups=%d' % (len(A), len(G)))


def body(name, r, n):
    return '\n'.join(['void %s(int *p, int a) {' % name] + ['  p[%d] = a;' % i for i in range(n)] +
                     ['  gm_GoodBld[%d] = a;' % i for i in range(r)] + ['}']) + '\n'


def keys():
    src = os.path.join(ROOT, 'build', 'icf', 'keytable.c')
    os.makedirs(os.path.dirname(src), exist_ok=True)
    open(src, 'w').write('extern int gm_GoodBld[732];\n' + ''.join(
        body('f_%d_%d' % (r, n), r, n) for r in range(41) for n in range(101) if r + n))
    out = subprocess.run([sys.executable, os.path.join(HERE, 'comdatkey.py'), '--target', 'tl', src],
                         cwd=ROOT, capture_output=True, text=True).stdout
    T = {}
    for l in out.splitlines():
        m = re.match(r'\s*(\d+)\s+(\d+)\s+_f_(\d+)_(\d+)', l)
        if m:
            T.setdefault('%s,%s' % m.groups()[:2], [int(m.group(3)), int(m.group(4))])
    json.dump(T, open(KEYS, 'w'))
    print('%d keys' % len(T))


def apply(arr, state, mid, write):
    T = [l.rstrip('\n').split(' ', 7) for l in open(arr)]
    ngame = max(i for i, f in enumerate(T) if f[7].endswith('.c.obj')) + 1
    pos = [i for i in range(1, ngame + 1) if mid or i == ngame or T[i][2] != T[i - 1][2]]
    st = [tuple(map(int, l.split())) for l in open(state) if l.strip()]
    st = [x for _, x in sorted(enumerate(st), key=lambda e: (e[1][0], e[0]))]
    kt = json.load(open(KEYS))
    units = {os.path.splitext(os.path.basename(u))[0] + '.c.obj': u for u in target.units('tl')}
    plan = {}
    for pi, a, r in st:
        p = pos[pi]
        if p < len(T) and T[p][2] == T[p - 1][2]:
            sys.exit('place inside %s (before %s): only unit ends are written' % (T[p][7], T[p][6]))
        plan.setdefault(units[T[p - 1][7]], []).append((16 * a, r, kt['%d,%d' % (16 * a, r)], T[p - 1][6]))
    for unit, xs in plan.items():
        stem = os.path.splitext(os.path.basename(unit))[0]
        print(unit, ' '.join('%d,%d' % x[:2] for x in xs))
        if not write:
            continue
        shared = not unit.startswith('src/tl/')
        out = ['#ifdef DCP_TARGET_tl /* the TL\'s version of this unit */\n'] if shared else []
        if any(x[2][0] for x in xs) and stem != 'f3gm':
            out.append('extern int gm_GoodBld[732]; /* f3gm\'s */\n')
        for k, (S, r, (rr, n), after) in enumerate(xs, 1):
            what = ', '.join(x for x in ['%d stores through p' % n if n else '',
                                         '%d into f3gm\'s gm_GoodBld (a DIR32 each)' % rr if rr else ''] if x)
            out.append(COMMENT % dict(S=S, r=r, after=after.lstrip('_'), what=what))
            out.append(body('icf_%s_%d' % (stem, k), rr, n))
        out += ['#endif\n'] if shared else []
        path = os.path.join(ROOT, unit)
        s = open(path, encoding='utf-8').read()
        open(path, 'w', encoding='utf-8', newline='\n').write(s + ('' if s.endswith('\n') else '\n') + ''.join(out))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['dump']:
        dump(a[1])
    elif a[:1] == ['keys']:
        keys()
    elif a[:1] == ['apply']:
        apply(a[1], a[2], 'mid' in a, '--write' in a)
    else:
        sys.exit(__doc__)
