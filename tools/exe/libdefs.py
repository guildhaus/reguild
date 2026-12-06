"""libdefs: the members of a static library that define or reference a symbol.

    uv run python tools/exe/libdefs.py SYMBOL [LIB ...]      (default LIB: the toolchain's LIBC.LIB)
    uv run python tools/exe/libdefs.py =MEMBER.obj [LIB ...]  (that member's undefined and defined externals)

Prints `lib member def|und` for every member whose COFF symbol table defines (or leaves undefined) SYMBOL, or with
=MEMBER.obj the member's externals in symbol-table order. Why (s16): which member a game call pulls and what that
member pulls in turn (perror.obj -> syserr.obj, unlink.obj -> dosmap.obj), which members share a COMDAT name
with the game (`??_C@_03NAME@?4?4?4?$AA@`, "...", in assert.obj, crt0msg.obj and undname.obj), and that every
strmiids.lib GUID is a member of its own (so its place follows LINK's pull order, not the object's).
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from libbss import LIB, members  # noqa: E402


def externals(data):
    """(undefined, defined) external names of one COFF object, in symbol-table order."""
    mach, nsec, _, symoff, nsym, _, _ = struct.unpack_from("<HHIIIHH", data, 0)
    if mach != 0x14c:
        return [], []
    strtab = symoff + nsym * 18
    und, dfn = [], []
    i = 0
    while i < nsym:
        o = symoff + i * 18
        if data[o:o + 4] == b"\0\0\0\0":
            so = struct.unpack_from("<I", data, o + 4)[0]
            name = data[strtab + so:data.index(b"\0", strtab + so)].decode("latin-1")
        else:
            name = data[o:o + 8].rstrip(b"\0").decode("latin-1")
        val, sec, _, cls, naux = struct.unpack_from("<IhHBB", data, o + 8)
        if cls == 2:
            (und if sec == 0 and val == 0 else dfn).append(name)
        i += 1 + naux
    return und, dfn


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    want = sys.argv[1]
    libs = sys.argv[2:] or [LIB]
    for lib in libs:
        for name, data in members(lib):
            base = name.replace("\\", "/").split("/")[-1]
            und, dfn = externals(data)
            if want.startswith("="):
                if want[1:].lower() == base.lower():
                    print(os.path.basename(lib), base, "UNDEF:", " ".join(und))
                    print(os.path.basename(lib), base, "DEF:", " ".join(dfn))
            elif want in dfn or want in und:
                print(os.path.basename(lib), base, "def" if want in dfn else "und")


if __name__ == "__main__":
    main()
