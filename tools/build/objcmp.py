"""objcmp: compare VC6 COFF objects without the two fields that depend on the time and place of the compile.

    python -I tools/build/objcmp.py A.obj B.obj            # one pair
    python -I tools/build/objcmp.py --rsp RSP --tu DB --root ROOT --objdir DIR
        # every object of a dcp link.rsp against this build's: DB = dcp's <target>.sqlite (tu: unit -> obj_hash),
        # DIR = CMakeFiles/<target>.dir of this build

CL writes the file header's TimeDateStamp (the clock) and the object's own path (/Fo) as S_OBJNAME in .debug$S. LINK
copies neither into an image without /DEBUG. Everything else is compared: the header without the stamp, each
section's name, characteristics, data and relocations (.debug$S without S_OBJNAME), the symbol table (the .debug$S section
symbol's aux record, its length and checksum, aside) and the string table.
"""
import os, sqlite3, struct, sys


def norm(d):
    nsec, _stamp, symptr, nsym = struct.unpack_from("<HIII", d, 2)
    opt = struct.unpack_from("<H", d, 16)[0]
    out = [d[0:2], d[16:20]]
    strtab = d[symptr + 18 * nsym:]
    for i in range(nsec):
        h = d[20 + opt + 40 * i: 20 + opt + 40 * i + 40]
        name = h[:8]
        size, raw, rel, _ln, nrel, _nln, ch = struct.unpack_from("<IIIIHHI", h, 16)
        data = d[raw: raw + size] if raw else b""
        if name.rstrip(b"\0") == b".debug$S":
            data = strip_objname(data)
        out += [name, struct.pack("<I", ch), data, d[rel: rel + 10 * nrel]]
    syms = bytearray(d[symptr: symptr + 18 * nsym])
    k = 0
    while k < nsym:  # the .debug$S section symbol's aux record holds its length and checksum
        naux = syms[18 * k + 17]
        if syms[18 * k: 18 * k + 8] == b".debug$S" and naux:
            syms[18 * (k + 1): 18 * (k + 1) + 18 * naux] = bytes(18 * naux)
        k += 1 + naux
    out += [bytes(syms), strtab]
    return out


def strip_objname(data):
    """.debug$S: signature, then records (len, type, ...); S_OBJNAME (0x0009) dropped."""
    out = bytearray(data[:4])
    o = 4
    while o + 4 <= len(data):
        ln, ty = struct.unpack_from("<HH", data, o)
        if ty != 0x0009:
            out += data[o: o + 2 + ln]
        o += 2 + ln
    return bytes(out)


def same(a, b):
    return norm(open(a, "rb").read()) == norm(open(b, "rb").read())


def main():
    a = sys.argv[1:]
    if a and a[0] == "--rsp":
        kw = dict(zip(a[0::2], a[1::2]))
        c = sqlite3.connect("file:%s?mode=ro" % kw["--tu"], uri=True)
        by_hash = {h: f for f, h in c.execute("select amalg, obj_hash from tu")}
        bad = n = 0
        for line in open(kw["--rsp"]):
            line = line.strip()
            if not line.startswith("build/obj/"):
                continue
            h = os.path.basename(line)[:-4]
            src = by_hash[h]
            mine = os.path.join(kw["--objdir"], src.replace("/", os.sep) + ".obj")
            n += 1
            if not same(os.path.join(kw["--root"], line), mine):
                bad += 1
                print("differs:", src)
        print(f"{n} objects, {bad} differ")
        sys.exit(1 if bad else 0)
    print("same" if same(a[0], a[1]) else "differ")


if __name__ == "__main__":
    main()
