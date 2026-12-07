"""iatsim.py: LINK 6.00.8447's import address table order, predicted from the link's inputs (run from the project root).

    python tools/iat/iatsim.py                 predict the IAT of build/link/exe and compare with the linked exe
    python tools/iat/iatsim.py --orig          compare the prediction with the original image instead
    python tools/iat/iatsim.py --dump FILE     write the array (one line per .idata$5 contribution, in load order)
    python tools/iat/iatsim.py --dir DIR       another link directory (link.log, GildeGold.exe)

The model (notes/vc6-data.md, "Whole-exe: s28 (IAT order)"): LINK.EXE 0x40f580 collects the contributions of the
group `.idata$5` (and, in a second call, `.idata$4`) in list order = the order the import members were loaded
(/VERBOSE's "Loaded lib(X.dll)" lines; each import member one contribution, each NULL_THUNK_DATA member one),
sorts the array with qsort(array, n, 4, 0x40f630) (strcmp of the archive member names, "KERNEL32.dll") and
relinks the list; 0x40f680 then moves each DLL's null thunk behind the last contribution of its name.
/OPT:REF drops unreferenced contributions afterwards; they are part of the sorted array all the same.
The patched LINK sorts with VC6 LIBC's qsort (tools/toolchain); the order inside one DLL is a function of the
whole key sequence.
"""
import os, re, struct, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'icf'))
from icfsim import lib_members, vc6_qsort_perm          # noqa: E402

LINKDIR = 'build/link/exe'
BS = chr(92)


def member_kind(data):
    """('short', import name or '#ordinal') / ('long', None) / ('null', None) / None for other members."""
    if data[:4] == b'\0\0\xff\xff':
        hint, typ = struct.unpack_from('<HH', data, 16)
        sym = data[20:].split(b'\0')[0].decode('latin-1')
        nt = (typ >> 2) & 7
        if nt == 0:
            return 'short', '#%d' % hint
        n = sym
        if nt >= 2:
            n = n[1:] if n[:1] in '?@_' else n
        if nt == 3:
            n = n.split('@')[0]
        return 'short', n
    mach, ns, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
    names = [data[20 + opt + s * 40:20 + opt + s * 40 + 8].rstrip(b'\0') for s in range(ns)]
    if b'.idata$5' in names:
        return ('null', None) if b'NULL_THUNK_DATA' in data else ('long', None)
    return None


def build_array(linkdir=LINKDIR):
    """[(dll member name, kind, found symbol, import name)] in load order."""
    A = []
    cur = found = None
    for l in open(os.path.join(linkdir, 'link.log'), errors='replace'):
        m = re.match(r'\s*Searching (.+):\s*$', l)
        if m:
            cur = m.group(1).strip()
            continue
        m = re.match(r'\s*Found (\S+)', l)
        if m:
            found = m.group(1)
            continue
        m = re.match(r'\s*Loaded (\S+?)\((.+)\)\s*$', l)
        if m and cur and found:
            mem = m.group(2)
            if not mem.lower().endswith('.dll'):
                found = None
                continue
            cands = [dd for (n, dd) in lib_members(cur) if os.path.basename(n.replace(BS, '/')).lower() == mem.lower()]
            pick = None
            for dd in cands:
                if dd[:4] == b'\0\0\xff\xff':
                    sym = dd[20:].split(b'\0')[0].decode('latin-1')
                    if found in (sym, '__imp_' + sym):
                        pick = dd
                        break
                elif (found.encode() + b'\0') in dd or found.encode() in dd:
                    # an object member defining the symbol: check its symbol table says "defined"
                    if defines(dd, found):
                        pick = dd
                        break
            if pick is not None:
                k = member_kind(pick)
                if k:
                    name = k[1] or long_name(pick)
                    A.append((mem, k[0], found, name))
            found = None
    return A


def long_name(data):
    """The import name of a long-format member: the hint/name entry in its .idata$6 (ordinal: '#n' from .idata$5)."""
    mach, ns, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
    secs = {}
    for s in range(ns):
        o = 20 + opt + s * 40
        secs[data[o:o + 8].rstrip(b'\0')] = struct.unpack_from('<II', data, o + 16)
    if b'.idata$6' in secs:
        rs, rp = secs[b'.idata$6']
        return data[rp + 2:data.index(b'\0', rp + 2)].decode('latin-1')
    rs, rp = secs[b'.idata$5']
    return '#%d' % (struct.unpack_from('<I', data, rp)[0] & 0xffff)


def defines(data, sym):
    mach, ns, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', data, 0)
    strtab = symoff + nsym * 18
    i = 0
    while i < nsym:
        raw = data[symoff + i * 18:symoff + i * 18 + 18]
        val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', raw, 8)
        if raw[:4] == b'\0\0\0\0':
            o = strtab + struct.unpack_from('<I', raw, 4)[0]
            nm = data[o:data.index(b'\0', o)].decode('latin-1')
        else:
            nm = raw[:8].rstrip(b'\0').decode('latin-1')
        if nm == sym and sec > 0 and cls == 2:
            return True
        i += 1 + naux
    return False


def sort_array(keys, nulls):
    """The contributions' order after LINK's sort: indices into keys. nulls: the indices of the null thunks."""
    order = vc6_qsort_perm([k.encode('latin-1') for k in keys])
    for z in nulls:                                     # 0x40f680: behind the last contribution of its name
        order.remove(z)
        last = max(p for p, i in enumerate(order) if keys[i] == keys[z])
        order.insert(last + 1, z)
    return order


def predict(A):
    """{dll: [import name]} in IAT order (the removed ones included), and the DLL block order."""
    order = sort_array([a[0] for a in A], [i for i, a in enumerate(A) if a[1] == 'null'])
    out = {}
    for i in order:
        if A[i][1] != 'null':
            out.setdefault(A[i][0], []).append(A[i][3])
    return out


def pe_imports(path):
    """[(dll, [name or '#ordinal'])] by IAT address."""
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    opt = pe + 24
    osz = struct.unpack_from('<H', d, pe + 20)[0]
    secs = []
    for i in range(nsec):
        s = opt + osz + i * 40
        vsz, va, rsz, raw = struct.unpack_from('<IIII', d, s + 8)
        secs.append((va, max(vsz, rsz), raw))

    def off(rva):
        for va, sz, raw in secs:
            if va <= rva < va + sz:
                return rva - va + raw
        raise ValueError(hex(rva))
    p = off(struct.unpack_from('<I', d, opt + 104)[0])
    res = []
    while True:
        ilt, _, _, name, iat = struct.unpack_from('<IIIII', d, p)
        if name == 0:
            break
        dll = d[off(name):d.index(b'\0', off(name))].decode()
        ents = []
        q = off(ilt or iat)
        while True:
            v = struct.unpack_from('<I', d, q)[0]
            if v == 0:
                break
            ents.append('#%d' % (v & 0xffff) if v & 0x80000000 else d[off(v) + 2:d.index(b'\0', off(v) + 2)].decode())
            q += 4
        res.append((iat, dll, ents))
        p += 20
    return [(dll, e) for iat, dll, e in sorted(res)]


def main():
    global LINKDIR
    if '--dir' in sys.argv:
        LINKDIR = sys.argv[sys.argv.index('--dir') + 1]
    A = build_array(LINKDIR)
    if '--dump' in sys.argv:
        with open(sys.argv[sys.argv.index('--dump') + 1], 'w') as f:
            for a in A:
                f.write('%s %s %s %s\n' % a)
    P = predict(A)
    if '--orig' in sys.argv:
        import tomllib
        t = tomllib.load(open('decompanion.toml', 'rb'))
        exe = t['target']['path'].replace('{game}', t['paths']['game'])
    else:
        exe = os.path.join(LINKDIR, 'GildeGold.exe')
    act = pe_imports(exe)
    ok = tot = 0
    for dll, ents in act:
        pred = [n for n in P.get(dll, []) if n in set(ents)]
        at = sum(1 for a, b in zip(pred, ents) if a == b)
        ok += at
        tot += len(ents)
        print('%-13s array=%-3d image=%-3d at_index=%d/%d %s' % (dll, len(P.get(dll, [])), len(ents), at, len(ents),
                                                              'exact' if pred == ents else 'DIFFERS'))
    print('array=%d blocks_in_order=%s at_index=%d/%d' % (
        len(A), [d for d, e in act] == sorted([d for d, e in act], key=lambda s: s.encode()), ok, tot))


if __name__ == '__main__':
    main()
