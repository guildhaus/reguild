"""imgcmp.py: our linked image of a target against the original, byte by byte and per section.

    uv run python tools/link/imgcmp.py [--target server] [--runs N] [--ours FILE]

Prints the section tables side by side (virtual address, virtual size, raw pointer, raw size), the differing bytes
per section (the count `cmp -l OURS ORIG | wc -l` gives, split by our section of the file offset, raw extent; `header` = the
bytes before the first section) and, with --runs N, the first N runs of differing bytes per section with their
addresses. The .reloc virtual size is LINK's size estimate: LINK sizes .reloc from the relocations of every
object it loaded, removed code included (/OPT:REF drops the code but not the estimate), so with equal base
relocations a smaller .reloc than the image's measures removed code still missing.
Inputs: build/link/<target>/<image> (or --ours) and the original (decompanion.toml).
"""
import argparse, os, struct, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
import target                                           # noqa: E402


def sections(b):
    """[(name, va, vsize, rawptr, rawsize)] and the image base"""
    pe = struct.unpack_from('<I', b, 0x3c)[0]
    n = struct.unpack_from('<H', b, pe + 6)[0]
    opt = pe + 24
    base = struct.unpack_from('<I', b, opt + 28)[0]
    o = opt + struct.unpack_from('<H', b, pe + 20)[0]
    out = []
    for i in range(n):
        s = o + 40 * i
        vs, va, rs, rp = struct.unpack_from('<IIII', b, s + 8)
        out.append((b[s:s + 8].rstrip(b'\0').decode(), va, vs, rp, rs))
    return out, base


def section_of(secs, off):
    for nm, va, vs, rp, rs in secs:
        if rp <= off < rp + rs:
            return nm, va - rp
    return ('header', 0) if off < min(s[3] for s in secs) else ('tail', 0)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    target.option(ap)
    ap.add_argument('--ours', help='our image (default build/link/<target>/<the original\'s name>)')
    ap.add_argument('--runs', type=int, default=0, help='list the first N runs of differing bytes per section')
    a = ap.parse_args()
    A = open(a.ours or target.linked(a.target), 'rb').read()
    O = open(target.original(a.target), 'rb').read()
    sa, base = sections(A)
    so, _ = sections(O)
    print('%-8s %-24s %-24s' % ('section', 'ours va/vsize/raw/rawsize', "the image's"))
    for i in range(max(len(sa), len(so))):
        x = sa[i] if i < len(sa) else None
        y = so[i] if i < len(so) else None
        f = lambda s: '%x/%x/%x/%x' % s[1:] if s else '-'
        print('%-8s %-24s %-24s%s' % ((x or y)[0], f(x), f(y), '' if x and y and x[1:] == y[1:] else '  *'))
    n = min(len(A), len(O))
    count, runs = {}, {}
    i = 0
    while i < n:
        if A[i] != O[i]:
            nm, d = section_of(sa, i)
            j = i
            while j < n and A[j] != O[j]:
                j += 1
            k = 0
            # a run is cut where the section changes
            for p in range(i, j):
                if section_of(sa, p)[0] == nm:
                    k += 1
                else:
                    break
            count[nm] = count.get(nm, 0) + k
            runs.setdefault(nm, []).append((i, k, d))
            i += k
        else:
            i += 1
    print('differing bytes: %d (%s)%s' % (sum(count.values()), ', '.join('%s %d' % kv for kv in count.items()),
                                          '' if len(A) == len(O) else '; file sizes %d vs %d (cmp stops at the '
                                          'shorter)' % (len(A), len(O))))
    rel = [s for s in sa if s[0] == '.reloc']
    relo = [s for s in so if s[0] == '.reloc']
    if rel and relo:
        print('.reloc vsize: ours 0x%x, the image\'s 0x%x (raw 0x%x / 0x%x)' % (rel[0][2], relo[0][2], rel[0][4], relo[0][4]))
    if a.runs:
        for nm, rr in runs.items():
            print('%s: %d runs' % (nm, len(rr)))
            for off, k, d in rr[:a.runs]:
                print('   0x%08x +0x%x' % (base + off + d if nm not in ('header', 'tail') else off, k))


if __name__ == '__main__':
    main()
