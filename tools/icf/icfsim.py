"""icfsim.py: LINK 6.00.8447 /OPT:ICF survivors, predicted from the link's inputs.

    uv run python tools/icf/icfsim.py [--target server]   predict the fold groups of build/link/<target>, compare
                                          the survivors with the wanted ones and the groups with link.log
    ... --dump FILE                       also write the candidate array for icfs.c (the search tool, README.md)
    ... --save FILE                       write the groups and their predicted survivors as a reference (JSON)
    ... --ref FILE                        the wanted survivors from such a reference (default for a target:
                                          tools/icf/<target>_survivors.json if it exists, else the ledger)

The model (notes/vc6-data.md, "Whole-exe: ICF survivors (s18)"): every executable COMDAT with raw data (not `_$E..`)
goes into one array in load order (command-line objects, each in section order, then the library members as
/VERBOSE lists them in LINK's first pass). LINK sorts it with qsort by (raw size, relocation count) and folds every
later identical copy (same bytes, same relocation targets; a static target is its object's own) into the first one
of the sorted run. The patched LINK uses VC6 LIBC's qsort (tools/toolchain), which `vc6_qsort_perm` ports; the order
of equal keys, so the survivor, is a function of the whole key sequence. A COMDAT that /OPT:REF discards (link.log's
`Discarded NAME from OBJ`, logged before the folds) keeps its place in the sorted array but joins no fold group: the
TL's lobby_Nothing sorts before d3t_InflateObjectTree in the empty functions' run, and LINK keeps the latter.

The wanted survivor of a group: for the exe its member with an address in ledger/grades.tsv (a folded copy has
none; LIBC's strncnt: a_map's). For the server the ledger does not tell (its rows carry the names the sources give
the survivors' addresses), so tools/icf/server_survivors.json holds the image's survivors: `--save` at commit
75c84a92 (the 8 groups; there every function and the .text around each survivor are the image's). A reference
group is found again in the current array by its survivor's name, so groups that gain members still compare.
Output per group: its members, the predicted survivor, the wanted one, `same` / `differs` / `new` (no reference).
"""
import csv, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import target                                           # noqa: E402

LINKDIR = os.path.join(ROOT, 'build', 'link', 'exe')
BS = chr(92)


def code_comdats(d, oid=0):
    """The ICF candidates of one COFF object (load index oid), in section order: dict(size, nrel, name, static, sec,
    oid, base, rel). A relocation target is ('X', name) for an external symbol, ('S', oid, section, value) for a local
    one (its object's own: two objects' statics of one name are different targets)."""
    mach, ns, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    if mach != 0x14c:
        return []
    strtab = symoff + nsym * 18
    secs = {}
    for s in range(ns):
        o = 20 + opt + s * 40
        _, _, rs, rp, relp, _, nr, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        secs[s + 1] = (rs, nr, ch, rp, relp)
    syms = []
    i = 0
    while i < nsym:
        raw = d[symoff + i * 18:symoff + i * 18 + 18]
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', raw, 8)
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            nm = d[o:d.index(b'\0', o)].decode('latin1')
        else:
            nm = raw[:8].rstrip(b'\0').decode('latin1')
        syms.append((i, nm, val, sec, typ, cls, naux, d[symoff + (i + 1) * 18:symoff + (i + 2) * 18] if naux else b''))
        i += 1 + naux
    byidx = {s[0]: s for s in syms}
    names = {}
    for (i, nm, val, sec, typ, cls, naux, aux) in syms:
        if sec > 0 and typ == 0x20 and val == 0 and sec not in names:
            names[sec] = (nm, cls)
    out = []
    seen = set()
    for (i, nm, val, sec, typ, cls, naux, aux) in syms:
        if cls == 3 and naux == 1 and sec > 0 and val == 0 and sec not in seen:
            rs, nr, ch, rp, relp = secs[sec]
            if not (ch & 0x1000) or not (ch & 0x20000000):      # COMDAT and executable
                continue
            seen.add(sec)
            if rs == 0:
                continue
            sel = aux[14]
            rel = []
            for r in range(nr):
                va, si, t = struct.unpack_from('<IIH', d, relp + 10 * r)
                ts = byidx.get(si)
                tg = None if ts is None else ('X', ts[1]) if ts[5] == 2 else ('S', oid, ts[3], ts[2])
                rel.append((va, t, tg))
            fn, fcls = names.get(sec, ('?', 0))
            if fn.startswith('_$E'):
                continue
            out.append(dict(size=rs, nrel=nr, name=fn, static=fcls == 3, sec=sec, oid=oid,
                            base=(fcls == 3, rs, nr, sel, ch, d[rp:rp + rs]), rel=rel))
    return out


def defines(d, sym):
    """Whether the COFF object d defines the external symbol sym (a section number > 0)."""
    if len(d) < 20 or struct.unpack_from('<H', d, 0)[0] != 0x14c:
        return False
    symoff, nsym = struct.unpack_from('<II', d, 8)
    strtab = symoff + nsym * 18
    i = 0
    while i < nsym:
        raw = d[symoff + i * 18:symoff + i * 18 + 18]
        sec, cls, naux = struct.unpack_from('<h', raw, 12)[0], raw[16], raw[17]
        if cls == 2 and sec > 0:
            if raw[:4] == b'\0\0\0\0':
                o = strtab + struct.unpack_from('<I', raw, 4)[0]
                nm = d[o:d.index(b'\0', o)]
            else:
                nm = raw[:8].rstrip(b'\0')
            if nm == sym.encode('latin1'):
                return True
        i += 1 + naux
    return False


def lib_members(path, cache={}):
    if path not in cache:
        b = open(path, 'rb').read()
        off = 8
        longnames = b''
        L = []
        while off < len(b):
            h = b[off:off + 60]
            name = h[:16].decode('latin-1').strip()
            size = int(h[48:58].decode().strip())
            data = b[off + 60:off + 60 + size]
            if name == '//':
                longnames = data
            elif name.startswith('/') and name[1:].strip().isdigit():
                i = int(name[1:])
                L.append((longnames[i:longnames.index(b'\0', i)].decode('latin-1'), data))
            elif name not in ('/', ''):
                L.append((name.rstrip('/'), data))
            off += 60 + size + (size & 1)
        cache[path] = L
    return cache[path]


def build_array(linkdir=LINKDIR):
    """The candidate array of the last link: the objects of dcp's replay (link.cmd), then the members link.log
    loaded."""
    A = []
    oid = 0
    for l in link_objects(linkdir):
        for c in code_comdats(open(l, 'rb').read(), oid):
            c['obj'] = os.path.basename(l)
            c['game'] = True
            A.append(c)
        oid += 1
    cur = found = None
    used = set()
    for l in link_pass(linkdir):
        m = re.match(r'\s*Searching (.+):\s*$', l)
        if m:
            cur = link_lib(linkdir, m.group(1).strip())
            continue
        m = re.match(r'\s*Found (\S+)', l)
        if m:
            found = m.group(1)
            continue
        m = re.match(r'\s*Loaded (\S+?)\((.+)\)\s*$', l)
        if m and cur:
            mem = m.group(2).lower()
            cands = [(i, dd) for i, (n, dd) in enumerate(lib_members(cur))
                     if os.path.basename(n.replace(BS, '/')).lower() == mem]
            if len(cands) > 1:
                # several members of one name (a long-format import library: every member is `x.dll`): the one
                # that defines the symbol LINK found
                cands = [x for x in cands if found and defines(x[1], found)] or                         [x for x in cands if found and found.encode() in x[1]] or cands[:1]
            for i, dd in cands[:1]:
                if (cur, i) in used:
                    continue
                used.add((cur, i))
                for c in code_comdats(dd, oid):
                    c['obj'] = os.path.basename(cur) + '(' + mem + ')'
                    c['game'] = False
                    A.append(c)
                oid += 1
    # LINK keeps the first definition of a COMDAT symbol and discards the later ones before /OPT:ICF (C++ members:
    # the TL's d3dx8.lib defines inline functions in many members; the exe and the server have no duplicates)
    seen = set()
    out = []
    for c in A:
        if not c['static'] and c['name'] != '?':
            if c['name'] in seen:
                continue
            seen.add(c['name'])
        out.append(c)
    return out


def vc6_qsort_perm(keys):
    """The order VC6 LIBC's qsort (qsort.c: middle pivot, CUTOFF 8, shortsort) leaves: indices into keys."""
    a = list(range(len(keys)))
    K = keys
    if len(a) < 2:
        return a
    stk = []
    lo, hi = 0, len(a) - 1
    while True:
        size = hi - lo + 1
        if size <= 8:
            h = hi
            while h > lo:
                mx = lo
                for p in range(lo + 1, h + 1):
                    if K[a[p]] > K[a[mx]]:
                        mx = p
                a[mx], a[h] = a[h], a[mx]
                h -= 1
        else:
            mid = lo + size // 2
            a[mid], a[lo] = a[lo], a[mid]
            pv = K[a[lo]]
            loguy, higuy = lo, hi + 1
            while True:
                loguy += 1
                while loguy <= hi and K[a[loguy]] <= pv:
                    loguy += 1
                higuy -= 1
                while higuy > lo and K[a[higuy]] >= pv:
                    higuy -= 1
                if higuy < loguy:
                    break
                a[loguy], a[higuy] = a[higuy], a[loguy]
            a[lo], a[higuy] = a[higuy], a[lo]
            if higuy - 1 - lo >= hi - loguy:
                if lo + 1 < higuy:
                    stk.append((lo, higuy - 1))
                if loguy < hi:
                    lo = loguy
                    continue
            else:
                if loguy < hi:
                    stk.append((loguy, hi))
                if lo + 1 < higuy:
                    hi = higuy - 1
                    continue
        if not stk:
            break
        lo, hi = stk.pop()
    return a


def discarded(linkdir):
    """{(symbol name, object basename)} that /OPT:REF discards (link.log; a static without a name is `".text"`)"""
    out = set()
    for l in open(os.path.join(linkdir, 'link.log'), errors='replace'):
        m = re.match(r'\s*Discarded (.+) from (\S+)\s*$', l)
        if m:
            nm = m.group(1)
            mm = re.search(r' \((\S+)\)$', nm)              # C++: "demangled" (mangled)
            if nm.startswith('"') and mm:
                nm = mm.group(1)
            out.add((nm, os.path.basename(m.group(2).replace(BS, '/')).split('(')[-1].rstrip(')').lower()))
    return out


def groups(A, disc=()):
    """The fold groups in sorted order (the first member survives); discarded COMDATs sort but fold into nothing.
    Two COMDATs fold when their bytes, relocation offsets and types are equal and each relocation reaches the same
    external symbol or the same fold class (LINK's transitive folds: cd3dxcodec's deleting destructors fold once
    the destructors they call have). A COMDAT with a relocation against a local symbol folds with nothing (the TL's
    link.log: d3dxmath's c_D3DXVec4Normalize / c_D3DXQuaternionNormalize, which call the static WithinEpsilon, and
    cd3dxcodec's Encode pair stay apart). Sets c['ident'] to the class (the survivor's index in A)."""
    perm = vc6_qsort_perm([(c['size'], c['nrel']) for c in A])
    ext = {c['name']: i for i, c in enumerate(A) if not c['static']}
    st = {(c['oid'], c['sec']): i for i, c in enumerate(A)}
    sig0, tg = [], []
    for i, c in enumerate(A):
        t = []
        for va, ty, x in c['rel']:
            j = ext.get(x[1]) if x and x[0] == 'X' else st.get((x[1], x[2])) if x and x[3] == 0 else None
            t.append(('E', j) if j is not None else ('O', x))
        tg.append(t)
        local = any(x is None or x[0] == 'S' for _, _, x in c['rel'])
        sig0.append(('unique', i) if local else (c['base'], tuple((va, ty) for va, ty, _ in c['rel'])))
    live = [i for i in perm if (A[i]['name'], A[i]['obj'].split('(')[-1].rstrip(')').lower()) not in disc]
    rep = list(range(len(A)))
    while True:
        G = {}
        for i in live:
            G.setdefault((sig0[i], tuple(('E', rep[x[1]]) if x[0] == 'E' else x for x in tg[i])), []).append(i)
        new = list(range(len(A)))
        for g in G.values():
            for i in g:
                new[i] = g[0]
        if new == rep:
            break
        rep = new
    for i, c in enumerate(A):
        c['ident'] = rep[i]
    out = {}
    for i in live:
        out.setdefault(rep[i], []).append(A[i])
    return [g for g in out.values() if len(g) > 1]


def actual_groups(linkdir=LINKDIR):
    cur = None
    G = []
    for l in open(os.path.join(linkdir, 'link.log'), errors='replace'):
        s = l.strip()
        if s.startswith('Selected symbol'):
            cur = []
            G.append(cur)
        elif cur is not None and ' from ' in s:
            cur.append(s.split(' from ')[0])
        elif not s:
            cur = None
    return G


def link_pass(linkdir):
    """link.log's lines of LINK's first pass (up to "Start Generating .exp file": a /DLL link runs LIB and passes
    again, loading the same members in another order)"""
    out = []
    for l in open(os.path.join(linkdir, 'link.log'), errors='replace'):
        if l.startswith('Start Generating .exp file'):
            break
        out.append(l)
    return out


def label(c, units):
    """a stable name of a candidate: a game function by its name (a static one with its unit), a library
    member's as MEMBER:name"""
    if not c['game']:
        return c['obj'].split('(')[-1].rstrip(')') + ':' + c['name']
    return c['name'] + ('@' + units.get(c['obj'], c['obj']) if c['static'] else '')


def link_objects(linkdir):
    """the objects of the link in linkdir (dcp's link.cmd: its working directory, then the command line), absolute"""
    cwd, line = open(os.path.join(linkdir, 'link.cmd'), encoding='utf-8').read().splitlines()[:2]
    return [os.path.normpath(os.path.join(cwd, w)) for w in line.split() if w.lower().endswith('.obj')]


def link_lib(linkdir, path):
    """a library path of link.log (`Searching X:`, relative to the link's working directory) made absolute"""
    cwd = open(os.path.join(linkdir, 'link.cmd'), encoding='utf-8').readline().strip()
    return os.path.normpath(os.path.join(cwd, path))


def unit_names(linkdir, name):
    """{object file: unit} from the target's units (the build's link order); {} if they differ"""
    units = target.units(name)
    objs = [os.path.basename(l) for l in link_objects(linkdir)]
    return dict(zip(objs, [os.path.splitext(os.path.basename(u))[0] for u in units])) if len(units) == len(objs) else {}


def wanted(A):
    """Mark the member the original kept: the one the ledger has an address for (a_map's strncnt in LIBC:
    the original's only copy lies behind __crtLCMapStringA, 0x5e63a1)."""
    ledger = os.path.join(ROOT, 'ledger', 'grades.tsv')
    if os.path.exists(ledger):
        addr = {'_' + r['name'] for r in csv.DictReader(open(ledger), delimiter='\t')
                if r.get('address') and r.get('target', 'exe') == 'exe'}
    else:                                               # the ledger is gone: decompanion/addrs/exe.txt lists the survivors only
        addr = {'_' + l.split()[1] for l in open(os.path.join(ROOT, 'decompanion', 'addrs', 'exe.txt'))
                if l.strip() and not l.startswith('#')}
    for c in A:
        c['want'] = (c['game'] and c['name'] in addr) or (c['name'] == '_strncnt' and 'a_map' in c['obj'])


def wanted_ref(A, G, ref, units):
    """Mark the wanted survivors from a reference: per reference group the member named as its survivor"""
    for c in A:
        c['want'] = False
    want = {r['survivor'] for r in ref}
    for g in G:
        for c in g:
            c['want'] = label(c, units) in want


def main():
    import argparse, json
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    target.option(ap)
    ap.add_argument('--dir', help='the link directory (default build/link/<target>)')
    ap.add_argument('--dump', metavar='FILE', help='write the candidate array for icfs.c')
    ap.add_argument('--save', metavar='FILE', help='write the predicted groups and survivors as a reference')
    ap.add_argument('--ref', metavar='FILE', help='the wanted survivors from a reference written by --save')
    a = ap.parse_args()
    linkdir = a.dir or target.linkdir(a.target)
    units = unit_names(linkdir, a.target)
    A = build_array(linkdir)
    G = groups(A, discarded(linkdir))
    ref = a.ref or os.path.join(ROOT, 'tools', 'icf', '%s_survivors.json' % a.target)
    ref = json.load(open(ref)) if os.path.exists(ref) else None
    if ref is not None:
        wanted_ref(A, G, ref, units)
    else:
        wanted(A)
    act = [' '.join(x) for x in actual_groups(linkdir)]
    pos = {id(c): i for i, c in enumerate(A)}

    def twins(g):
        """two copies the image cannot tell apart: one object, neighbours in it (a COMDAT between them moves the
        survivor's address: the exe's bio_wr_i / bio_wr_f are not neighbours, gm_SumListAmounts / Money are)"""
        return len(g) == 2 and len({c['obj'] for c in g}) == 1 and abs(pos[id(g[0])] - pos[id(g[1])]) == 1
    # a reference record's `not_with` (tl_image.py, round 92): the image has this survivor, but never together with
    # those of another group (two groups whose members alternate in one object: jmemnobs's get / free pairs)
    surv = {label(g[0], units) for g in G}
    clash = {r['survivor'] for r in ref or [] if r['survivor'] in surv and surv & set(r.get('not_with', ()))}
    ok = same = 0
    gid = {}
    free = set()
    for n, g in enumerate(G, 1):
        gid[g[0]['ident']] = n
        s = ' '.join('".text"' if c['static'] else c['name'] for c in g)
        ok += s in act
        objs = {c['obj'] for c in g}
        w = [c for c in g if c['want']]
        # two wanted members, or twins that are neighbours in one object, cannot be told apart in the image
        state = 'same' if g[0]['want'] else 'free' if twins(g) and ref is None else \
            'differs' if w or ref is None else 'new'
        if state == 'same' and label(g[0], units) in clash:
            state = 'differs'                           # a wanted member, next to a survivor the image never has it with
        same += state == 'same'
        if twins(g):
            free.add(n)
        print('group=%d members=%d key=%d,%d survivor=%s wanted=%s %s%s' % (
            n, len(g), g[0]['size'], g[0]['nrel'], label(g[0], units), ','.join(label(c, units) for c in w) or '-',
            state, '' if s in act or ref is not None else '  (link.log disagrees with the model)'))
    if ref is not None:
        for r in ref:
            if not any(c['want'] for g in G for c in g if label(c, units) == r['survivor']):
                print('reference group of %s: no longer a fold group' % r['survivor'])
                G and None
    print('array=%d predicted=%d link.log=%d exact=%d survivors_wanted=%d/%d' % (
        len(A), len(G), len(act), ok, same, len(ref) if ref is not None else len(G)))
    if a.save:
        json.dump([{'survivor': label(g[0], units), 'members': sorted(label(c, units) for c in g)} for g in G],
                  open(a.save, 'w'), indent=1)
    if a.dump:
        objs = []
        with open(a.dump, 'w') as f:
            for c in A:
                if c['obj'] not in objs:
                    objs.append(c['obj'])
                g = gid.get(c['ident'], 0)
                f.write('%d %d %d %d %d %s %s\n' % (c['size'], c['nrel'], objs.index(c['obj']), g,
                                                    c['want'] or g in free, c['name'], c['obj']))


if __name__ == '__main__':
    main()
