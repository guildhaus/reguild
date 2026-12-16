"""exetldiff: the exe's and the TL's ORIGINAL code of one function, side by side, addresses masked.

    python tools/tl/exetldiff.py [NAME ...] [--all-drafts] [--show N] [--ours]

For each TL draft (`dcp list tl --state draft`, or the names given) that decompanion/addrs/exe.txt names too, disassembles the
function in GildeGold.exe and in GildeGold_TL.exe (from its table address to the next entry, trailing int3 / nop
fill dropped), names every address operand through the target's own table (`name+0xK`; a branch inside the
function becomes `L`), and compares the two instruction lists (difflib). Prints per function: the size in both
originals, ours (dcp's size, its grow), and the class:

    (a) the originals are equal modulo addresses: the TL's source is the exe's, so ours differs by its headers,
        its declaration set or a TL copy that drifted from the exe's source;
    (b) the originals differ in N spots (difflib hunks): each is a TL source change;
    TL-only: no entry in decompanion/addrs/exe.txt.

--show N prints the first N hunks of each (b) function (`-` the exe's, `+` the TL's). --ours compares our TL build's
code (build-cmake/GildeGold_TL.exe at our map's address) with the TL original the same way and tags each hunk:
`drift` (the exe's original agrees with the TL's there), `port` (ours is the exe's code there, the TL's differs: a
TL change not reconstructed), `tl` (otherwise), `/reg` (registers or frame slots only); --noreg hides the /reg
hunks. "alloc masked" counts compare with registers and frame slots masked and the callee-saved pushes / pops
dropped: what allocation cannot explain. --table prints one markdown row per function with all the counts.
Needs capstone (pip) and dcp (the Zig dcp) on PATH.
"""
import bisect, difflib, os, re, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
import capstone

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def game_dir():
    g = None
    for f in ("decompanion.toml", "decompanion.local.toml"):
        p = os.path.join(ROOT, f)
        if os.path.exists(p):
            for l in open(p, encoding="utf-8"):
                m = re.match(r'^\s*game\s*=\s*"([^"]+)"', l)
                if m:
                    g = m.group(1)
    return g


def load_table(path):
    rows = []
    for l in open(path, encoding="utf-8"):
        if l.startswith("#") or not l.strip():
            continue
        a, n = l.split()[:2]
        rows.append((int(a, 16), n))
    rows.sort()
    return rows


class Side:
    def __init__(self, img_path, table):
        self.img = coff.Image(img_path)
        self.rows = table
        self.addrs = [a for a, _ in table]
        self.by_name = {}
        for a, n in table:
            self.by_name.setdefault(n, a)
        self.lo = self.img.base
        self.hi = max(s[1] + max(s[2], s[4]) for s in self.img.sections)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def name(self, va):
        i = bisect.bisect_right(self.addrs, va) - 1
        if i < 0:
            return "0x%x" % va
        a, n = self.rows[i]
        return n if va == a else "%s+0x%x" % (n, va - a)

    def extent(self, name):
        a = self.by_name[name]
        i = bisect.bisect_right(self.addrs, a)
        while i < len(self.addrs) and self.addrs[i] == a:
            i += 1
        end = self.addrs[i] if i < len(self.addrs) else a + 0x1000
        return a, end

    def code(self, start, end):
        b = self.img.read(start, end - start)
        n = len(b)
        while n > 0 and b[n - 1] in (0xcc, 0x90):
            n -= 1
        # keep a final ret / jmp whose last byte might be 0x90 / 0xcc: disassemble and cut at the last full insn
        ins = list(self.md.disasm(b[:end - start], start))
        out = []
        for i in ins:
            if i.address - start >= n:
                break
            out.append(i)
        return out, (out[-1].address + out[-1].size - start) if out else 0

    def literal(self, va):
        """a reference into data no entry starts at (a literal): its bytes, a string up to its NUL"""
        b = self.img.read(va, 64)
        z = b.find(b"\0")
        if z >= 2 and all(32 <= c < 127 or c >= 0xa0 or c in (9, 10, 13) for c in b[:z]):
            return "lit%r" % b[:z].decode("latin1")
        return "lit:" + b[:8].hex()

    def norm(self, ins, start, end):
        mn, op = ins.mnemonic, ins.op_str
        def rep(m):
            v = int(m.group(0), 16)
            if (mn.startswith("j") or mn in ("call", "loop")) and start <= v < end:
                return "L"
            if self.lo <= v < self.hi:
                i = bisect.bisect_right(self.addrs, v) - 1
                if (i >= 0 and self.addrs[i] == v) or mn.startswith("j") or mn == "call":
                    nm = self.name(v)
                    if not re.match(r"^(\?\?_C@|_+real@|__xmm@)", nm):
                        return nm
                return self.literal(v)
            return m.group(0)
        op = re.sub(r"0x[0-9a-f]+", rep, op)
        return (mn + " " + op).strip()


def drafts():
    r = subprocess.run(["dcp", "list", "tl", "--state", "draft"], cwd=ROOT, capture_output=True, text=True)
    out = {}
    for l in r.stdout.splitlines():
        m = re.match(r"^draft 0x([0-9a-f]+) (\S+) (\d+) (\d+) (\S+)(.*)$", l)
        if m:
            g = re.search(r"grow=([+-]\d+)", m.group(6))
            out[m.group(2)] = (int(m.group(3)), int(m.group(4)), m.group(5), int(g.group(1)) if g else 0)
    return out


REG = re.compile(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?[sb]p)\b")


def alloc(x):
    """registers and frame slots masked"""
    x = re.sub(r"\[(esp|ebp) [+-] 0x[0-9a-f]+\]", "[slot]", x)
    x = re.sub(r"\[(esp|ebp)\]", "[slot]", x)
    return REG.sub("R", x)


def layout(x):
    """besides: every displacement and small immediate masked (struct layouts, record sizes)"""
    return re.sub(r"\b0x[0-9a-f]+\b|\b\d+\b", "K", alloc(x))


def hunks(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return [op for op in sm.get_opcodes() if op[0] != "equal"]


def sem(xs):
    """registers, frame slots masked, callee-saved pushes / pops dropped: what allocation cannot explain"""
    return [alloc(x) for x in xs if not re.match(r"^(push|pop) e(bx|si|di|bp)$", x)]


def threeway(n, o, oins, os_, a, b, tins, ts, show, quiet=False):
    """ours against the TL original, each hunk tagged by whether the exe's original agrees with the TL's there:
    `drift` (the exe's code = the TL's: ours should be the exe's source here) or `tl` (a TL change)"""
    agree = set()
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            agree.update(range(j1, j2))
    oe = set()
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, o, a, autojunk=False).get_opcodes():
        if tag == "equal":
            oe.update(range(i1, i2))
    oh = hunks(o, b)
    nd = npt = 0
    out = []
    for tag, i1, i2, j1, j2 in oh:
        rng = range(j1, j2) if j2 > j1 else range(max(j1 - 1, 0), min(j1 + 1, len(b)))
        kind = "drift" if all(j in agree for j in rng) else "tl"
        if kind == "tl" and i2 > i1 and all(i in oe for i in range(i1, i2)):
            kind = "port"   # ours is the exe's code where the TL's differs: a TL change not reconstructed
        if [alloc(x) for x in o[i1:i2]] == [alloc(x) for x in b[j1:j2]]:
            kind += "/reg"  # registers or frame slots only
        nd += kind.startswith("drift")
        npt += kind.startswith("port")
        out.append((kind, tag, i1, i2, j1, j2))
    nreg = sum(k.endswith("/reg") for k, *_ in out)
    so, sb, sa = sem(o), sem(b), sem(a)
    res = dict(hunks=len(oh), drift=nd, port=npt, reg=nreg, sem_ours=len(hunks(so, sb)), sem_exe=len(hunks(sa, sb)))
    if quiet:
        return res
    print("    ours %s vs tl original: %d hunks, %d where the exe's original agrees with the TL's (drift), %d where "
          "ours is the exe's code and the TL's differs (port)" % (n, len(oh), nd, npt))
    print("    (%d of the hunks differ in registers or frame slots only; with registers, slots and callee-saved "
          "pushes masked ours vs tl %d hunks, exe vs tl %d)" % (nreg, len(hunks(so, sb)), len(hunks(sa, sb))))
    for kind, tag, i1, i2, j1, j2 in [x for x in out if "--noreg" not in sys.argv or not x[0].endswith("/reg")][:show]:
        print("    [%s] @ours+0x%x / tl+0x%x %s" % (kind, oins[i1].address - os_ if i1 < len(oins) else 0,
                                                  tins[j1].address - ts if j1 < len(tins) else 0, tag))
        for k in range(i1, i2):
            print("      - %s" % o[k])
        for k in range(j1, j2):
            print("      + %s" % b[k])
    return res


def main():
    args = sys.argv[1:]
    show = int(args[args.index("--show") + 1]) if "--show" in args else 0
    table = "--table" in args
    ours_mode = "--ours" in args or table
    names = [a for i, a in enumerate(args) if not a.startswith("--") and not (i > 0 and args[i - 1] == "--show")]
    game = game_dir()
    exe = Side(os.path.join(game, "GildeGold.exe"), load_table(os.path.join(ROOT, "decompanion", "addrs", "exe.txt")))
    tl = Side(os.path.join(game, "GildeGold_TL.exe"), load_table(os.path.join(ROOT, "decompanion", "addrs", "tl.txt")))
    ours = None
    if ours_mode:
        rows = [(va, coff.undecorate(n)) for n, va, f, _o, _s in coff.read_map(
            os.path.join(ROOT, "build-cmake", "GildeGold_TL.map"))]
        ours = Side(os.path.join(ROOT, "build-cmake", "GildeGold_TL.exe"), sorted(rows))
    d = drafts()
    if not names:
        names = sorted(d, key=lambda n: -d[n][1])
    cls = {"a": [], "a1": [], "a2": [], "b": [], "tl-only": []}
    if table:
        print("| function | unit | exe vs TL original | exe | TL | ours | ours - room | differing | exe vs TL (alloc masked) "
              "| ours vs TL | ours vs TL (alloc masked) | drift / port / reg-only hunks |")
        print("|---|---|---|---|---|---|---|---|---|---|---|---|")
    for n in names:
        if n not in tl.by_name:
            print("%s: not in decompanion/addrs/tl.txt" % n)
            continue
        ts, te = tl.extent(n)
        tins, tsize = tl.code(ts, te)
        dsz, ddiff, unit, grow = d.get(n, (0, 0, "?", 0))
        if n not in exe.by_name:
            cls["tl-only"].append(n)
            if table:
                os_, oe = ours.extent(n)
                oins, _ = ours.code(os_, oe)
                sh = len(hunks(sem([ours.norm(i, os_, oe) for i in oins]), sem([tl.norm(i, ts, te) for i in tins])))
                print("| %s | %s | TL-only | | %d | %d | %+d | %d | | | %d |" % (n, unit, tsize, dsz, dsz - (te - ts), ddiff,
                                                                             sh))
                continue
            print("%-34s %-12s tl-only     tl %5d (room %5d) ours %5d grow %+d differing %d" % (
                n, unit, tsize, te - ts, dsz, grow, ddiff))
            continue
        es, ee = exe.extent(n)
        eins, esize = exe.code(es, ee)
        a = [exe.norm(i, es, ee) for i in eins]
        b = [tl.norm(i, ts, te) for i in tins]
        hs = hunks(a, b)
        if not hs:
            c = "a"
        elif not hunks([alloc(x) for x in a], [alloc(x) for x in b]):
            c = "a1"
        elif len(a) == len(b) and not hunks([layout(x) for x in a], [layout(x) for x in b]):
            c = "a2"
        else:
            c = "b"
        lh = len(hunks([layout(x) for x in a], [layout(x) for x in b])) if c == "b" else 0
        cls[c].append(n)
        if table:
            r = threeway(n, [ours.norm(i, *ours.extent(n)) for i in ours.code(*ours.extent(n))[0]], None, 0, a, b,
                         tins, ts, 0, quiet=True)
            print("| %s | %s | %s | %d | %d | %d | %+d | %d | %d | %d | %d | %d / %d / %d |" % (
                n, unit, c if c == "a" else "%s %d" % (c, len(hs)), esize, tsize, dsz, dsz - (te - ts), ddiff,
                len(hunks(sem(a), sem(b))), r["hunks"], r["sem_ours"], r["drift"], r["port"], r["reg"]))
            continue
        print("%-34s %-12s (%-2s)%-5s exe %5d tl %5d (room %5d) ours %5d grow %+d differing %d%s" % (
            n, unit, c, "" if c == "a" else " %d" % len(hs), esize, tsize, te - ts, dsz, grow, ddiff, " layout-hunks %d" % lh if c == "b" else ""))
        for tag, i1, i2, j1, j2 in (hs[:show] if (c == "b" or "--all-hunks" in args) and (not ours or "--exe" in args) else []):
            print("    @exe+0x%x / tl+0x%x %s" % (eins[i1].address - es if i1 < len(eins) else esize,
                                                  tins[j1].address - ts if j1 < len(tins) else tsize, tag))
            for k in range(i1, i2):
                print("      - %s" % a[k])
            for k in range(j1, j2):
                print("      + %s" % b[k])
        if ours and n in ours.by_name:
            os_, oe = ours.extent(n)
            oins, _osz = ours.code(os_, oe)
            o = [ours.norm(i, os_, oe) for i in oins]
            threeway(n, o, oins, os_, a, b, tins, ts, show)
    print("class (a) equal modulo addresses: %d; (a1) modulo registers / frame slots: %d; (a2) modulo those and "
          "displacements / constants, same length: %d; (b) differ: %d; TL-only: %d" % tuple(
              len(cls[c]) for c in ("a", "a1", "a2", "b", "tl-only")))
    for c in ("a", "a1", "a2", "b", "tl-only"):
        print("%s: %s" % (c, " ".join(cls[c])))


if __name__ == "__main__":
    main()
