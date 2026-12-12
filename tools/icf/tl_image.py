"""tl_image.py: the /OPT:ICF survivors of the original GildeGold_TL.exe, read from its bytes.

    python tools/icf/tl_link.py                      the TL's link with /VERBOSE into build/link/tl (after dcp build)
    python tools/icf/tl_image.py                     the image's survivors against ours, per fold group
    python tools/icf/tl_image.py --save FILE         also write them as icfsim's reference (tools/icf/tl_survivors.json)

The library code (from mss32lib.c.obj, the first library object, to the end of .text) is linked from the same
members in the same order in both images, so a walk over our link's code contributions in link order (each object's
.text sections in section order, import thunks where our map has them) must meet the original's bytes contribution
after contribution (relocated fields masked). A member of a fold group (names our map puts at one address) is
present when its bytes stand at the cursor and the rest still fits: every member that some consistent layout holds
(states item x cursor, reached from the start and reaching the end) counts as the image's survivor, so neighbours
whose bytes the image cannot tell apart (twins, or interleaved pairs of two groups) all count. The game's groups (where the drafts' sizes keep the bytes from lining up) take
the member addrs/tl.txt places (a folded copy has no address there).
"""
import json, os, re, struct, sys
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import icfsim                                           # noqa: E402
import target                                           # noqa: E402

LD = os.path.join(ROOT, 'build', 'link', 'tl')
OURS = os.path.join(target.build_dir(), 'GildeGold_TL.exe')
MAP = os.path.join(target.build_dir(), 'GildeGold_TL.map')


def pe(path):
    d = open(path, 'rb').read()
    o = struct.unpack_from('<I', d, 0x3c)[0]
    ns, opt = struct.unpack_from('<H', d, o + 6)[0], struct.unpack_from('<H', d, o + 20)[0]
    return d, [struct.unpack_from('<IIII', d, o + 24 + opt + i * 40 + 8) for i in range(ns)]


def rd(img, va, n):
    d, secs = img
    rva = va - 0x400000
    for vs, sva, rs, rp in secs:
        if sva <= rva < sva + max(vs, rs):
            return d[rp + rva - sva:rp + rva - sva + n]
    return b''


def text_sections(d):
    """an object's .text sections in section order: size, align, raw, relocated offsets, name, static, comdat"""
    mach, ns, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    if mach != 0x14c:
        return []
    strtab = symoff + nsym * 18
    names, syms = {}, {}
    i = 0
    while i < nsym:
        raw = d[symoff + i * 18:symoff + i * 18 + 18]
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', raw, 8)
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            nm = d[o:d.index(b'\0', o)].decode('latin1')
        else:
            nm = raw[:8].rstrip(b'\0').decode('latin1')
        if sec > 0 and cls in (2, 3) and typ == 0x20 and sec not in names:
            names[sec] = (nm, cls)
        syms[i] = nm if cls == 2 else (id(d), nm, sec)
        i += 1 + naux
    out = []
    for s in range(ns):
        o = 20 + opt + s * 40
        sn = d[o:o + 8].rstrip(b'\0').decode('latin1')
        _, _, rs, rp, relp, _, nr, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        if sn != '.text' or not (ch & 0x20) or rs == 0:
            continue
        al = (ch >> 20) & 0xf
        nm, cls = names.get(s + 1, ('?', 3))
        out.append(dict(size=rs, align=1 << (al - 1) if al else 16, raw=d[rp:rp + rs], name=nm, static=cls == 3,
                        comdat=bool(ch & 0x1000),
                        relocs=[struct.unpack_from('<I', d, relp + 10 * r)[0] for r in range(nr)],
                        targets=tuple(syms.get(struct.unpack_from('<I', d, relp + 10 * r + 4)[0])
                                      for r in range(nr))))
    return out


def our_map():
    """{name: {addresses}}, {(static name, object)}, {thunk symbol}"""
    addr, stat, thunks = defaultdict(set), set(), set()
    st = False
    for l in open(MAP, errors='replace'):
        if 'Static symbols' in l:
            st = True
        m = re.match(r'\s*0001:([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(\S+)', l)
        if m:
            addr[m.group(2)].add(int(m.group(3), 16))
            ob = m.group(6).split(':')[-1].lower()
            if st:
                stat.add((m.group(2), ob))
            if ob.endswith('.dll'):
                thunks.add(m.group(2))
    return addr, stat, thunks


def link_objects():
    """the objects in load order: (basename, data, the symbol LINK found for a library member)"""
    objs = [(os.path.basename(p).lower(), open(p, 'rb').read(), None) for p in icfsim.link_objects(LD)]
    lib = found = None
    used = set()
    for l in icfsim.link_pass(LD):
        m = re.match(r'\s*Searching (.+):\s*$', l)
        if m:
            lib = icfsim.link_lib(LD, m.group(1).strip())
            continue
        m = re.match(r'\s*Found (\S+)', l)
        if m:
            found = m.group(1)
            continue
        m = re.match(r'\s*Loaded (\S+?)\((.+)\)\s*$', l)
        if m and lib:
            mem = m.group(2).lower()
            c = [(i, dd) for i, (n, dd) in enumerate(icfsim.lib_members(lib))
                 if os.path.basename(n.replace(icfsim.BS, '/')).lower() == mem]
            if len(c) > 1:
                c = [x for x in c if found and icfsim.defines(x[1], found)] or \
                    [x for x in c if found and found.encode() in x[1]] or c[:1]
            for i, dd in c[:1]:
                if (lib, i) not in used:
                    used.add((lib, i))
                    objs.append((mem, dd, found))
    return objs


def walk(img, start_obj, start):
    """the library contributions from start_obj on, the groups, and which members img holds"""
    addr, stat, thunks = our_map()
    seq, firstdef, on = [], set(), False
    for nm, dd, found in link_objects():
        on = on or nm == start_obj
        if dd[:4] == b'\0\0\xff\xff':
            if on and found in thunks:
                seq.append(dict(thunk=found, obj=nm))
            continue
        for s in text_sections(dd):
            if s['comdat'] and not s['static']:
                if s['name'] in firstdef:                 # LINK keeps a COMDAT symbol's first definition
                    continue
                firstdef.add(s['name'])
            if not on or (s['comdat'] and s['name'] not in addr):
                continue                                 # before the start, or removed by /OPT:REF
            s['obj'] = nm
            s['own'] = not (s['comdat'] and s['static']) or (s['name'], nm) in stat
            seq.append(s)
    # groups: externals by the one address our map gives them; statics by their bytes
    grp = {}
    by = defaultdict(list)
    for k, s in enumerate(seq):
        if 'thunk' in s or not s['comdat']:
            continue
        if not s['static'] and len(addr[s['name']]) == 1:
            by[('a', next(iter(addr[s['name']])))].append(k)
        else:
            by[('s', s['static'], s['size'], s['raw'], tuple(s['relocs']), s['targets'])].append(k)
    for g, ks in by.items():
        if len(ks) > 1:
            for k in ks:
                grp[k] = g
    # a static our map lists only under another object is in the link only as a folded copy
    seq_ok = [k for k, s in enumerate(seq) if 'thunk' in s or s['own'] or k in grp]
    keep = set(seq_ok)

    def at(s, va):
        b = rd(img, va, s['size'])
        if len(b) < s['size']:
            return False
        mask = set(r + j for r in s['relocs'] for j in range(4))
        return all(k in mask or s['raw'][k] == b[k] for k in range(s['size']))

    order = [k for k in range(len(seq)) if k in keep]

    def step(i, c):
        """the states after item i at cursor c: [(cursor, present)]"""
        s = seq[order[i]]
        if 'thunk' in s:                                 # `jmp [__imp_X]`, behind fill bytes (int 3)
            pad = rd(img, c, 0x2000)
            j = 0
            while j < len(pad) - 1 and pad[j] in (0xcc, 0x90, 0) and pad[j:j + 2] != b'\xff\x25':
                j += 1
            return [(c + j + 6, None)] if pad[j:j + 2] == b'\xff\x25' else []
        cc = (c + s['align'] - 1) & ~(s['align'] - 1)
        out = [(cc + s['size'], True)] if at(s, cc) else []
        if order[i] in grp:
            out.append((c, False))
        return out

    # forward: the reachable cursors per item; backward: the states from which the end is reached
    fwd = [set() for _ in range(len(order) + 1)]
    fwd[0].add(start)
    edges = []
    for i in range(len(order)):
        if not fwd[i]:
            s = seq[order[i - 1]]
            raise SystemExit('the walk found no consistent layout: stuck after %s %s' % (
                s['obj'], s.get('name', s.get('thunk'))))
        for c in fwd[i]:
            for c2, pr in step(i, c):
                fwd[i + 1].add(c2)
                edges.append((i, c, c2, pr))
    if not fwd[-1]:
        raise SystemExit('the walk found no consistent layout at the end')
    alive = {(len(order), c) for c in fwd[-1]}
    possible = defaultdict(set)
    for i, c, c2, pr in reversed(edges):
        if (i + 1, c2) in alive:
            alive.add((i, c))
            possible[order[i]].add(pr)
    groups = defaultdict(list)
    for k, g in grp.items():
        groups[g].append(k)
    out = []
    for g, ks in groups.items():
        ks.sort()
        kept = [k for k in ks if True in possible[k]]
        out.append(dict(members=[(seq[k]['name'], seq[k]['obj']) for k in ks],
                        kept=[(seq[k]['name'], seq[k]['obj']) for k in kept]))
    return out, max(fwd[-1])


def label(name, obj):
    return obj + ':' + name


def main():
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--save', metavar='FILE', help="write the image's survivors as icfsim's reference")
    a = ap.parse_args()
    addr, stat, thunks = our_map()
    first = min(next(iter(addr['_MSS_auto_cleanup'])), 0x7fffffff)
    orig_first = None
    tl = {}
    for l in open(os.path.join(ROOT, 'addrs', 'tl.txt')):
        if l.strip() and not l.startswith('#'):
            x, n = l.split()[:2]
            tl[n] = int(x, 16)
    orig_first = tl['MSS_auto_cleanup']
    img, ours = pe(target.original('tl')), pe(OURS)
    G_img, end_img = walk(img, 'mss32lib.c.obj', orig_first)
    G_ours, end_ours = walk(ours, 'mss32lib.c.obj', first)
    ours_kept = {tuple(sorted(g['members'])): g['kept'] for g in G_ours}
    ref = []
    differ = 0
    for g in G_img:
        k = tuple(sorted(g['members']))
        same = bool(set(g['kept']) & set(ours_kept.get(k, [])))
        differ += not same
        print('%-7s n=%-2d image=%s ours=%s' % ('same' if same else 'DIFFERS', len(k), ', '.join(
            label(*x) for x in g['kept']), ', '.join(label(*x) for x in ours_kept.get(k, []))))
        for x in g['kept']:
            ref.append(dict(survivor=label(x[0], x[1]), members=sorted(label(*m) for m in k)))
    # the game's groups: names our map puts at one address; the image's survivor is the member addrs/tl.txt places
    units = icfsim.unit_names(LD, 'tl')
    gg = defaultdict(list)
    for c in icfsim.build_array(LD):
        if c['game'] and len(addr.get(c['name'], ())) == 1:
            gg[next(iter(addr[c['name']]))].append(c)
    for adr, cs in sorted(gg.items()):
        if len(cs) < 2:
            continue
        labs = sorted(icfsim.label(c, units) for c in cs)
        placed = [icfsim.label(c, units) for c in cs if c['name'].lstrip('_') in tl]
        print('%-7s n=%-2d image=%s (game: the member addrs/tl.txt places) ours=0x%08x' % (
            'game', len(cs), ', '.join(placed) or '?', adr))
        for x in placed:
            ref.append(dict(survivor=x, members=labs))
    print('library groups %d, differing %d; walk ends at 0x%08x (image) / 0x%08x (ours)' % (
        len(G_img), differ, end_img, end_ours))
    if a.save:
        json.dump(ref, open(a.save, 'w', newline='\n'), indent=1)


if __name__ == '__main__':
    main()
