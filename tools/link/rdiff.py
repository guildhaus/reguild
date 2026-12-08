"""rdiff.py: a word-level sequence diff of an address range of our image against the original's.

    uv run python tools/link/rdiff.py LO HI [--orig-lo LO2 --orig-hi HI2] [--target server] [--all]

Reads the dwords of [LO, HI) (virtual addresses, hex) in our linked image and of [LO2, HI2) in the original
(default: the same range plus 0x80, room for what ours lacks) and prints difflib's non-equal opcodes, each with
both sides' addresses and up to 12 dwords (--all: every dword). For .rdata / .data: a block the original has and
ours lacks shows as `insert` at the original's address (data or literals of removed code: a double 0.001 as
`d2bc4ae9 3f50624d`), a shifted block as equal runs around it. Dwords are compared at 4-byte steps from LO, so
start LO at an alignment both sides share.
"""
import argparse, difflib, os, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
import target                                           # noqa: E402
from imgcmp import sections                             # noqa: E402


def words(b, lo, hi):
    secs, base = sections(b)

    def off(va):
        r = va - base
        for nm, sva, vs, rp, rs in secs:
            if sva <= r < sva + rs:
                return rp + r - sva
        raise SystemExit('0x%x is in no section' % va)
    return [b[off(a):off(a) + 4].hex() for a in range(lo, hi, 4)]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    target.option(ap)
    ap.add_argument('lo', type=lambda x: int(x, 16))
    ap.add_argument('hi', type=lambda x: int(x, 16))
    ap.add_argument('--orig-lo', type=lambda x: int(x, 16))
    ap.add_argument('--orig-hi', type=lambda x: int(x, 16))
    ap.add_argument('--ours', help="our image (default build/link/<target>/<the original's name>)")
    ap.add_argument('--all', action='store_true', help='print every dword of a hunk')
    a = ap.parse_args()
    lo2 = a.lo if a.orig_lo is None else a.orig_lo
    hi2 = a.hi + 0x80 if a.orig_hi is None else a.orig_hi
    A = words(open(a.ours or target.linked(a.target), 'rb').read(), a.lo, a.hi)
    O = words(open(target.original(a.target), 'rb').read(), lo2, hi2)
    k = None if a.all else 12
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, A, O, autojunk=False).get_opcodes():
        if tag != 'equal':
            print('%-7s ours 0x%08x %s  orig 0x%08x %s' % (tag, a.lo + 4 * i1, ' '.join(A[i1:i2][:k]),
                                                       lo2 + 4 * j1, ' '.join(O[j1:j2][:k])))


if __name__ == '__main__':
    main()
