"""tlfit.py: the TL's /OPT:ICF fit with minimal removed functions (round 28, notes/tl-layout-deferred.md).

    python tools/icf/tl_link.py                          the TL's link with /VERBOSE (after dcp build)
    python tools/icf/tlfit.py dump build/icf/tl.txt      the array for tlfit.c, without the round's functions
                                                         (icf_*), groups with icfsim's folds, the wanted survivors
                                                         from tl_survivors.json
    python tools/icf/tlfit.py keys                       the key table of the minimal bodies (build/icf/keytable.json)
    python tools/icf/tlfit.py apply build/icf/tl.txt STATE [mid] [--write]
                                                         a tlfit state (lines: pi a r) as functions in the units:
                                                         --write first removes the units' icf_* functions; `mid`
                                                         places go in front of the array element's function
    python tools/icf/tlfit.py pos build/icf/tl.txt OUT   the image address of each array element (its own, or the
                                                         next element's that has one) for tlfit.c's POSF / COSTW

A function of the fit is `void icf_UNIT_N(int *p, int a)`: n stores of a through p (no relocation) and r stores of
a into f3gm's gm_GoodBld (one DIR32 each; into a global of the unit itself where OWNSYM names one), the n and r
that give the key (16 a, r). `apply` puts the functions of
a place at a unit's end (after its last COMDAT) or, for a `mid` place inside a unit, in front of the next
function's definition (and its comment blocks); a shared unit's in #ifdef REGUILD_TARGET_tl, in the state's order.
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
COMMENT = ("/* removed by /OPT:REF, not in the image: one of round 92's minimal functions for the /OPT:ICF survivors\n"
           "   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,\n"
           "   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the\n"
           "   image keeps. What this unit lost there is unknown: name, body and place are ours\n"
           "   (%(where)s), the minimum that has the fitted key (%(S)d, %(r)d):\n"
           "   %(what)s */\n")
MARK = '/* removed by /OPT:REF, not in the image: one of round'
TLBLOCK = '#ifdef REGUILD_TARGET_tl /* the TL\'s version of this unit */'


def norm(lab):
    return lab.replace('??_E', '??_G')                  # a deleting destructor's two names share one COMDAT


def dump(out):
    units = icfsim.unit_names(LD, 'tl')
    A = [c for c in icfsim.build_array(LD) if not c['name'].startswith('_icf_')]
    G = icfsim.groups(A, icfsim.discarded(LD))
    ref = json.load(open(os.path.join(HERE, 'tl_survivors.json')))
    want = {norm(r['survivor']) for r in ref}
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
    # the reference's `not_with` pairs (tl_image.py) as tlfit.c's FORB: array elements that must not both survive
    at = {norm(icfsim.label(c, units)): i for i, c in enumerate(A)}
    forb = sorted({tuple(sorted((at[norm(r['survivor'])], at[norm(o)]), reverse=True))
                   for r in ref for o in r.get('not_with', ()) if norm(r['survivor']) in at and norm(o) in at})
    print('FORB=' + ','.join('%d:%d' % p for p in forb))


# a unit where a declaration of gm_GoodBld costs another function its bytes: the DIR32 stores go into a global the
# unit already has (same code, `mov [SYM + 4 i], eax`). rt: with gm_GoodBld declared (file or block scope)
# rt_EditPointDialog loads ebx and edi the other way round at tl:0x4ad379 (round 92)
OWNSYM = {'rt': 'rt_EditRoute'}


def body(name, r, n, sym=None):
    tgt = '((int *)&%s)' % sym if sym else 'gm_GoodBld'
    return '\n'.join(['void %s(int *p, int a) {' % name] + ['  p[%d] = a;' % i for i in range(n)] +
                     ['  %s[%d] = a;' % (tgt, i) for i in range(r)] + ['}']) + '\n'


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


def remove(units):
    """the units' icf_* functions (and their #ifdef / extern lines) out"""
    for u in sorted(set(units.values())):
        path = os.path.join(ROOT, u)
        L = open(path, encoding='utf-8').read().split('\n')
        if not any(l.startswith('void icf_') for l in L):
            continue
        out, i = [], 0
        while i < len(L):
            if L[i].startswith(TLBLOCK) and any(MARK in x for x in L[i + 1:i + 4]):
                while L[i] != '#endif':
                    i += 1
            elif L[i].startswith("extern int gm_GoodBld[732]; /* f3gm's */") and i + 1 < len(L) and MARK in L[i + 1]:
                pass
            elif L[i].startswith(MARK):
                while L[i] != '}':
                    i += 1
            else:
                out.append(L[i])
            i += 1
        open(path, 'w', encoding='utf-8', newline='\n').write('\n'.join(out))


def find_def(L, name, after=None):
    """the line where function name's definition starts, its comment blocks right above included; of several
    definitions (a function the targets have at different places, each in its #if) the one nearest below a
    definition of `after`, the function the TL's object has in front of it"""
    if after:
        c = find_defs(L, name)
        prev = find_defs(L, after)
        near = [(min(i - j for j in prev if j < i), i) for i in c if any(j < i for j in prev)]
        return min(near)[1] if near else c[0] if c else None
    c = find_defs(L, name)
    return c[0] if c else None


def find_defs(L, name):
    out = []
    pat = re.compile(r'^[A-Za-z_].*\b' + re.escape(name) + r'\s*\(')
    for i, l in enumerate(L):
        if pat.match(l) and (not l.rstrip().endswith(';') or               # K&R: `f(a, b) int a;` on one line
                             re.search(re.escape(name) + r'\s*\([^)]*\)\s+[A-Za-z_][^;]*;\s*$', l)):
            j = i
            while j < len(L) and '{' not in L[j] and not L[j].rstrip().endswith(');'):
                j += 1                                  # K&R parameter declarations end with ';'
            if j < len(L) and '{' in L[j]:
                while i > 0 and L[i - 1].rstrip().endswith('*/'):
                    while i > 0 and not L[i - 1].lstrip().startswith('/*'):
                        i -= 1
                    i -= 1
                out.append(i)
    return out


def apply(arr, state, mid, write):
    T = [l.rstrip('\n').split(' ', 7) for l in open(arr)]
    ngame = max(i for i, f in enumerate(T) if f[7].endswith('.c.obj')) + 1
    pos = list(range(1, ngame + 1)) if mid else \
        [i for i in range(1, ngame + 1) if i == ngame or T[i][2] != T[i - 1][2]]
    st = [tuple(map(int, l.split())) for l in open(state) if l.strip() and not l.startswith('#')]
    st = [x for _, x in sorted(enumerate(st), key=lambda e: (e[1][0], e[0]))]
    kt = json.load(open(KEYS))
    units = {os.path.splitext(os.path.basename(u))[0] + '.c.obj': u for u in target.units('tl')}
    plan = {}
    for pi, a, r in st:
        p = pos[pi]
        nm = lambda k: (T[k][6][1:] if T[k][6].startswith('_') else T[k][6]).split('@')[0]
        inside = p < ngame and T[p][7] == T[p - 1][7]
        plan.setdefault(units[T[p - 1][7]], {}).setdefault(nm(p) if inside else None, []).append(
            (16 * a, r, kt['%d,%d' % (16 * a, r)], nm(p - 1)))
    if write:
        remove(units)
    for unit, places in plan.items():
        stem = os.path.splitext(os.path.basename(unit))[0]
        shared = not unit.startswith('src/tl/')
        path = os.path.join(ROOT, unit)
        s = open(path, encoding='utf-8').read()
        k = 0
        for before, xs in places.items():
            print(unit, before or 'END', ' '.join('%d,%d' % x[:2] for x in xs))
            out = [TLBLOCK + '\n'] if shared else []
            L0 = s.split('\n')
            at = find_def(L0, before, xs[0][3]) if before else len(L0)
            if at is None:
                sys.exit('%s: no definition of %s' % (unit, before))
            # f3gm defines the array itself: declared here only in front of its first declaration in the file
            if any(x[2][0] for x in xs) and stem not in OWNSYM and (stem != 'f3gm' or not any('gm_GoodBld[732]' in l for l in L0[:at])):
                out.append("extern int gm_GoodBld[732]; /* f3gm's */\n")
            for S, r, (rr, n), after in xs:
                k += 1
                what = ', '.join(x for x in ['%d stores through p' % n if n else '',
                                             ("%d into the unit's %s (a DIR32 each; a declaration of gm_GoodBld costs another\n"
                                              "   function of this unit its bytes)" % (rr, OWNSYM[stem])
                                              if stem in OWNSYM else
                                              "%d into f3gm's gm_GoodBld (a DIR32 each)" % rr) if rr else ''] if x)
                where = 'between %s and %s' % (after, before) if before else "after %s, the unit's last function" % after
                out.append(COMMENT % dict(S=S, r=r, where=where, what=what))
                out.append(body('icf_%s_%d' % (stem, k), rr, n, OWNSYM.get(stem)))
            out += ['#endif\n'] if shared else []
            if before is None:
                s += ('' if s.endswith('\n') else '\n') + ''.join(out)
            else:
                L = s.split('\n')
                i = find_def(L, before, xs[0][3])
                if i is None:
                    sys.exit('%s: no definition of %s' % (unit, before))
                L[i:i] = ''.join(out).rstrip('\n').split('\n')
                s = '\n'.join(L)
        if write:
            open(path, 'w', encoding='utf-8', newline='\n').write(s)


def positions(arr, out):
    """per array element the image address it has, or the next element's that has one (tlfit.c POSF)"""
    addr = {}
    for l in open(os.path.join(ROOT, 'decompanion', 'addrs', 'tl.txt')):
        if l.strip() and not l.startswith('#'):
            a, n = l.split(None, 1)
            addr[n.strip()] = int(a, 16)
    T = [l.rstrip('\n').split(' ', 7) for l in open(arr)]
    P, nxt = [0] * len(T), 0x614000
    for i in range(len(T) - 1, -1, -1):
        n = T[i][6].split('.obj:', 1)[-1]
        n = n if n.startswith('?') else (n[1:] if n.startswith('_') else n).split('@')[0]
        nxt = addr.get(n, nxt)
        P[i] = nxt
    open(out, 'w', newline='\n').write(''.join('%d\n' % p for p in P))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['dump']:
        dump(a[1])
    elif a[:1] == ['keys']:
        keys()
    elif a[:1] == ['apply']:
        apply(a[1], a[2], 'mid' in a, '--write' in a)
    elif a[:1] == ['pos']:
        positions(a[1], a[2])
    else:
        sys.exit(__doc__)
