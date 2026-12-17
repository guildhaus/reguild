"""The instruction diff of ONE dcp try variant against the original (dcp try prints only the distance).

    uv run --with capstone python tools/c2dag/vdiff.py src/main.c main_RoundReport VARIANTS.txt LABEL
    uv run --with capstone python tools/c2dag/vdiff.py src/main.c main_RoundReport          # the tree's text
    uv run --with capstone python tools/c2dag/vdiff.py --target server src/server_main.c srv_Main   # another target

Compiles the unit with the variant applied (a scratch copy under build/c2dag/vdiff, nothing in the tree is
written), disassembles the function from the object file and diffs it against `dcp asmdiff --side original`
with addresses and relocated operands normalised, and the two disassemblers' spellings made one (x87 register
forms `fmul st(1)` = `fmul st, st(1)`, `faddp st(1)` = `faddp`, `fcomp st(1)` = `fcomp`; `0xffffffff` = `-1`;
`rep movsd` with or without operands): '-' ours, '+' the original (with its address). Use it to read
what a variant still gets wrong without applying it, building and reverting. VARIANTS is read exactly as dcp try
reads it (c2trace.variant_text: indented or plain <<< === >>> blocks inside the function, or the whole function).
"""
import sys, os, re, struct, subprocess, difflib
HERE0 = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE0))
sys.path.insert(0, HERE0)
import c2trace, capstone
HERE = os.path.join(ROOT, "build", "c2dag", "vdiff")
os.makedirs(HERE, exist_ok=True)
VC = os.environ.get("C2DAG_VC", r"C:\Tools\MSVC600-SP5PP"); DX = os.environ.get("C2DAG_DX", r"C:\Tools\DXSDK61\include")
SRC = FN = None
def build(vfile, label):
    text = open(SRC, encoding="latin-1", newline="").read().replace("\r\n", "\n")
    if vfile:
        text, _ = c2trace.variant_text(text, FN, vfile, label, src=SRC)
    tag = c2trace.target.tag(c2trace.TARGET) + re.sub(r"\W", "_", FN + "_" + (label or "control"))
    c = os.path.join(HERE, "w_" + tag + ".c"); o = c[:-2] + ".obj"
    open(c, "w", encoding="latin-1", newline="\n").write(text)
    e = dict(os.environ); e["INCLUDE"] = VC + r"\VC98\Include"
    e["PATH"] = VC + r"\VC98\Bin;" + VC + r"\Common\MSDev98\Bin;" + e["PATH"]
    r = subprocess.run([VC + r"\VC98\Bin\cl.exe", "/nologo", "/c"] + c2trace.cflags() + ["/I" + os.path.join(ROOT, "include"),
                        "/I" + os.path.join(ROOT, "src"), "/I" + DX, "/Fo" + o, c], env=e, capture_output=True, text=True, cwd=ROOT)
    if r.returncode: raise SystemExit(r.stdout + r.stderr)
    return o
def func(o):
    d = open(o, "rb").read()
    mach, nsec, _, symoff, nsym, _, _ = struct.unpack_from("<HHIIIHH", d, 0)
    strtab = symoff + nsym * 18
    i = 0; hit = None
    while i < nsym:
        name8, val, sec, typ, cls, naux = struct.unpack_from("<8sIhHBB", d, symoff + i * 18)
        if name8[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", name8, 4)[0]; nm = d[strtab + off:d.index(b"\0", strtab + off)].decode()
        else: nm = name8.rstrip(b"\0").decode()
        if re.match(r"[_@]%s(@\d+)?$" % re.escape(FN), nm) and sec > 0: hit = (sec, val)
        i += 1 + naux
    sec, val = hit
    so = 20 + (sec - 1) * 40
    _, vs, va, rs, rp, relp, _, nrel, _, ch = struct.unpack_from("<8sIIIIIIHHI", d, so)
    code = bytearray(d[rp:rp + rs])
    rel = set()
    for k in range(nrel):
        ra, si, rt = struct.unpack_from("<IIH", d, relp + k * 10); rel.add(ra)
        if rt == 6: code[ra:ra+4] = struct.pack("<I", 0x12345678)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for ins in md.disasm(bytes(code), 0):
        s = ins.mnemonic + " " + ins.op_str
        hasrel = any(a in rel for a in range(ins.address, ins.address + ins.size))
        if ins.mnemonic in ("call",) or ins.mnemonic.startswith("j"):
            s = ins.mnemonic + " X"
        elif hasrel:
            # the displacement / immediate carrying the reloc (written as 0x12345678 above), not the other number
            # of the instruction (`cmp byte ptr [edx + X], 0xf`)
            s = s.replace("0x12345678", "X")
        s = s.replace("rep stosd dword ptr es:[edi], eax", "rep stosd")
        if s.strip() != "nop": out.append(s.strip())
    return out
X87_ARITH = {"fadd", "fmul", "fsub", "fsubr", "fdiv", "fdivr"}
X87_POP = {"faddp", "fmulp", "fsubp", "fsubrp", "fdivp", "fdivrp"}
X87_ONE = {"fcom", "fcomp", "fucom", "fucomp", "fxch"}
def x87(s):
    """one spelling of an x87 register form for both sides: capstone writes `fmul st(1)`, `faddp st(1)`,
    `fcomp st(1)`, dcp's disassembler `fmul st, st(1)`, `faddp`, `fcomp`: every operand explicit, st as st(0)"""
    m = re.match(r"(f\w+)(?:\s+(.*))?$", s)
    if not m:
        return s
    op, args = m.group(1), (m.group(2) or "").strip()
    a = [x.strip() for x in args.split(",")] if args else []
    a = ["st(0)" if x == "st" else x for x in a]
    if not all(re.fullmatch(r"st\(\d\)", x) for x in a):
        return s
    if op in X87_ARITH and len(a) == 1:
        a = ["st(0)", a[0]]
    elif op in X87_POP and len(a) <= 1:
        a = [a[0] if a else "st(1)", "st(0)"]
    elif op in X87_ONE and not a:
        a = ["st(1)"]
    return op + (" " + ", ".join(a) if a else "")
def orig():
    r = subprocess.run(c2trace.target.dcp(c2trace.TARGET, "asmdiff", FN, "--side", "original"), capture_output=True, text=True, cwd=ROOT)
    out = []
    for l in r.stdout.splitlines():
        m = re.match(r"\s+0x([0-9a-f]{8})  (.*)", l)
        if m:
            s = m.group(2)
            s = re.sub(r"^(call|j\w+) .*", r"\1 X", s)
            out.append((m.group(1), s))
    return out
if __name__ == "__main__":
    c2trace.TARGET = c2trace.target.pop(sys.argv)   # --target NAME: its cflags, REGUILD_TARGET_<name> and original
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    SRC, FN = os.path.abspath(sys.argv[1]), sys.argv[2]
    vfile = sys.argv[3] if len(sys.argv) > 3 and sys.argv[3] != "-" else None
    label = sys.argv[4] if len(sys.argv) > 4 else None
    ours = func(build(vfile, label))
    og = orig()
    def norm(s):
        s = x87(s)
        # capstone: `or eax, 0xffffffff`, `rep movsd dword ptr es:[edi], dword ptr [esi]`; dcp: `-1`, `rep movsd`
        s = re.sub(r"\b0x(f[0-9a-f]{7})\b", lambda m: str(int(m.group(1), 16) - (1 << 32)), s)
        s = re.sub(r"^(rep \w+) .*", r"\1", s)
        s = re.sub(r"0x[0-9a-f]{5,}", "X", s)
        if s.startswith("push X"): s = "push X"
        s = re.sub(r"\[(.*?) [+-] X\]", r"[\1 + X]", s)
        return s
    a = [norm(x) for x in ours]; b = [norm(x) for _, x in og]
    n = 0
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            for k in range(max(i1, i2 - 2), i2): pass
            print("   ... %d equal (orig %s..)" % (i2 - i1, og[j1][0]))
        else:
            for k in range(i1, i2): print("-  " + a[k]); n += 1
            for k in range(j1, j2): print("+  %s %s" % (og[k][0], b[k])); n += 1
    print("lines differing:", n, "ours", len(a), "orig", len(b))
