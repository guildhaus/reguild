"""Look up the VC6 back end (C2.DLL 13.00.9044) in its Ghidra decompile and its machine code.

    python tools/c2dag/ghidra/c2gh.py show FUN_10714f6a [...]   # the decompiled function(s)
    python tools/c2dag/ghidra/c2gh.py callers FUN_10714f6a      # functions that reference it (with counts)
    python tools/c2dag/ghidra/c2gh.py callees FUN_10714f6a      # FUN_ names it references, in order
    python tools/c2dag/ghidra/c2gh.py grep REGEX                # functions whose body matches
    python tools/c2dag/ghidra/c2gh.py d 10714f6a 0x40           # disassemble N bytes at a VA (capstone)
    python tools/c2dag/ghidra/c2gh.py p 107ad730 4              # N dwords at a VA
    python tools/c2dag/ghidra/c2gh.py gen                       # (re)build the decompile with headless Ghidra

The decompile (build/c2dag/ghidra/c2_all.c, ~6.5 MB, not in git: it is Microsoft's code) is written by
DumpAll.java: one `// ==== NAME @ VA size N` header per function, then Ghidra's C. Image base 0x10700000; c2trace.c's
RVAs are VA - 0x10700000.
"""
import os, re, struct, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
OUT = os.path.join(ROOT, "build", "c2dag", "ghidra")
DUMP = os.path.join(OUT, "c2_all.c")
DLL = r"C:\Tools\MSVC600-SP5PP\VC98\Bin\C2.DLL"
GHIDRA = r"C:\Tools\ghidra_12.1.4_PUBLIC"


def index():
    if not os.path.exists(DUMP):
        sys.exit("no %s: run `c2gh.py gen` first" % DUMP)
    idx = {}
    for p in re.split(r"(?m)^// ==== ", open(DUMP, encoding="latin-1").read())[1:]:
        idx.setdefault(p.split(" ", 1)[0], p)
    return idx


def image():
    b = open(DLL, "rb").read()
    pe = struct.unpack_from("<I", b, 0x3c)[0]
    nsec = struct.unpack_from("<H", b, pe + 6)[0]
    opt = struct.unpack_from("<H", b, pe + 20)[0]
    base = struct.unpack_from("<I", b, pe + 24 + 28)[0]
    secs = []
    for i in range(nsec):
        o = pe + 24 + opt + 40 * i
        vsize, va, rsize, raw = struct.unpack_from("<IIII", b, o + 8)
        secs.append((va, max(vsize, rsize), raw, rsize))
    return b, base, secs


def read(va, n):
    b, base, secs = image()
    rva = va - base
    for sva, size, raw, rsize in secs:
        if sva <= rva < sva + size:
            off = rva - sva
            return b[raw + off: raw + min(off + n, rsize)].ljust(n, b"\0")
    sys.exit("VA %x not in an image section" % va)


def gen():
    os.makedirs(OUT, exist_ok=True)
    proj = os.path.join(OUT, "proj")
    os.makedirs(proj, exist_ok=True)
    cmd = [os.path.join(GHIDRA, "support", "analyzeHeadless.bat"), proj, "c2", "-import", DLL, "-overwrite",
           "-scriptPath", HERE, "-postScript", "DumpAll.java", DUMP]
    sys.exit(subprocess.run(cmd).returncode)


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == "gen":
        gen()
    elif cmd in ("d", "p"):
        va, n = int(args[0], 16), int(args[1], 0)
        if cmd == "p":
            print(" ".join("%08x" % x for x in struct.unpack("<%dI" % n, read(va, 4 * n))))
        else:
            import capstone
            md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
            for i in md.disasm(read(va, n), va):
                print("%08x  %-12s %s %s" % (i.address, i.bytes.hex(), i.mnemonic, i.op_str))
    else:
        idx = index()
        if cmd == "show":
            for n in args:
                print("// ==== " + idx[n])
        elif cmd == "callers":
            for n, p in idx.items():
                c = len(re.findall(r"\b%s\b" % re.escape(args[0]), p.split("\n", 1)[1]))
                if n != args[0] and c:
                    print(n, c)
        elif cmd == "callees":
            seen = []
            for m in re.findall(r"\bFUN_[0-9a-f]{8}\b", idx[args[0]]):
                if m not in seen and m != args[0]:
                    seen.append(m)
            print(" ".join(seen))
        elif cmd == "grep":
            for n, p in idx.items():
                if re.search(args[0], p):
                    print(n)
        else:
            sys.exit(__doc__)


if __name__ == "__main__":
    main()
