"""dwordalign: a dword-level sequence diff of an original data range against ours (strings and floats alike).

    uv run python tools/exe/dwordalign.py ORIG_LO ORIG_HI [OURS_LO OURS_HI]

Reads [ORIG_LO, ORIG_HI) of the original exe and [OURS_LO, OURS_HI) (default: the same range) of
build/link/exe/GildeGold.exe as dwords; code pointers (0x401000..0x5eb000) and data pointers (0x5eb000..
0x1500000) are wildcards, so pointer values that only differ by a shift compare equal. Prints every non-equal run
of difflib's opcodes with both sides' addresses and the bytes as text, and the shift of every equal run with -v.

Why (s14 / s16): a step between two data symbols is usually one datum ours lacks or has elsewhere; the delete /
insert pairs name it (a removed function's literal or string, a readerless datum, a pad). Then `dcp why ADDR
--refs` gives its readers: none left in the original means a removed function's literal moved to its next user,
or an initialised datum (a literal with no reader would be gone with /OPT:REF).
Run `uv run python tools/exe/datameasure.py --refresh` (or `dcp link`) first: `dcp build` does not relink.
"""
import difflib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import exemeasure  # noqa: E402


def reader(path):
    d, secs, _ = exemeasure.sections(path)

    def rd(a, n):
        for va, vs, raw in secs.values():
            lo = va + 0x400000
            if lo <= a and a + n <= lo + len(raw):
                return raw[a - lo:a - lo + n]
        return b"\0" * n  # beyond the raw data (.bss) reads as zero
    return rd


def token(b):
    v = struct.unpack("<I", b)[0]
    if 0x401000 <= v < 0x5eb000:
        return "C"
    if 0x5eb000 <= v < 0x1500000:
        return "D"
    return b


def text(b):
    return b.decode("latin-1").replace("\0", ".")


def main():
    args = [a for a in sys.argv[1:] if a != "-v"]
    verbose = "-v" in sys.argv[1:]
    if len(args) not in (2, 4):
        sys.exit(__doc__)
    olo, ohi = int(args[0], 16), int(args[1], 16)
    ulo, uhi = (int(args[2], 16), int(args[3], 16)) if len(args) == 4 else (olo, ohi)
    o = reader(os.path.join(exemeasure.game_dir(), "GildeGold.exe"))
    u = reader(exemeasure.OURS)
    a = [token(o(x, 4)) for x in range(olo, ohi, 4)]
    b = [token(u(x, 4)) for x in range(ulo, uhi, 4)]
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        oa, ua = olo + 4 * i1, ulo + 4 * j1
        if tag == "equal":
            if verbose:
                print("equal   orig %08x..%08x ours %08x  shift %+d" % (oa, olo + 4 * i2, ua, ua - oa))
            continue
        print("%-7s orig %08x..%08x [%s]  ours %08x..%08x [%s]" % (
            tag, oa, olo + 4 * i2, text(o(oa, 4 * (i2 - i1)))[:90],
            ua, ulo + 4 * j2, text(u(ua, 4 * (j2 - j1)))[:90]))


if __name__ == "__main__":
    main()
