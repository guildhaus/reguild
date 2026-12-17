"""The register probe: compile one function through the hacked c2trace proxy and compare the register skeleton of
the listing (mnemonic + registers, jumps as jmp/jcc) with the original's (C2 13.00.9044).

    python tools/c2dag/hkdiff.py src/sv.c sv_HandleSelectionMouse                     # the source as it is
    python tools/c2dag/hkdiff.py src/sv.c sv_HandleSelectionMouse --variants V --label L
    python tools/c2dag/hkdiff.py src/server_main.c srv_Main --target server   # a function of another target
    C2HACK='k#41a:28,_cell:-38' python tools/c2dag/hkdiff.py src/sv.c FUNC [-q] [--names 'b|t|k#41a']

Prints `LABEL ours N orig M diff D` (D: instructions in the non-equal opcodes of a difflib match), then (without -q)
each differing hunk and, with --names (a regex of the summary's source names: b, t, k#41a; C2HACK uses the proxy's _b, _t), the c2trace summary rows of
those names. The original comes from `dcp asmdiff FUNC --side original` (cached under build/c2dag/trace:
orig_FUNC.txt, orig_TARGET_FUNC.txt for another target than the default); with --target the unit is compiled with
that target's cflags and REGUILD_TARGET_<name> (c2trace.py --target).

The proxy (c2trace.c) reads these environment variables (all inert when unset); names are the proxy's candidate
names as `c2trace.py --raw` prints them in `T QUEUE` lines: a local is `_name`, a temporary `k#ID`, `temp#ID`,
`const#ID`:
  C2HACK=NAME:delta,...   raises the priority of the first queue insert of each candidate named NAME per pass group
                          (#ID:delta instead: the first insert of that candidate id in the function; ids are
                          reused across passes, so prefer names).
  C2HACKQ=N:delta,...     the Nth queue insert of the function (1-based).
  C2AVAIL=#ID:reg,...     removes a register from candidate ID's available set (1 eax, 2 ecx, 3 edx, 4 ebx, 7 esi,
                          8 edi; removing all, or 6 (ebp), crashes C2 with C1001). Only inside the traced
                          function.
  C2AVAILN=N:reg,...      the same at the Nth assignment call of the function.
  C2AVAILQ=N:reg,...      the same at the Nth queue insert of the function (the C2HACKQ count).
  C2SAVQ=N:delta,...      adds delta to the savings of the Nth queue insert (the C2HACKQ count): savings < 1 =
                          no register (the piece is re-split in the next pass), so `N:-2` shows what the code
                          would be if a CSE piece the original reloads were unprofitable.
  C2CUTMOVE=name:op:back  a CUT of `name` after an instruction with opcode op moves back to after the nearest
                          earlier instruction with opcode back (hex).
  C2POP=name:k[:nth], C2POPAT=...  drop k records from the candidate free stack at the nth ASSIGN of name (reload
                          order / record ids).
  C2STK=N:i0.i1.i2..,..   after the Nth record creation of the function relink the top K records of the candidate
                          free stack: the new order from the top is old[i0], old[i1], ..; an index left out
                          drops that record (`149:1.0` swaps the top two): which piece needs which record id.
  C2BLOCKS=N              the block count the bulk split (hBulk) tests: below 100 every set is split one by one
                          instead of by region (shows whether the original's function had regions at all).
                          `N:nth,nth,..` forces the count only in those bulk split calls (counted from 1 in
                          the function, the `T BULK` lines of --raw).
  C2USED=lo-hi:mask[:nth] ORs register bits (0x10 ebx, 0x40 ebp, 0x80 esi, 0x100 edi) into the used set of the
                          basic block whose instructions lie in IL lines lo..hi while the bulk split builds its
                          regions (nth: only in that bulk call): a region boundary on demand.
  C2CNTAT=n,n,..          C2CNTADD / C2CNTSUB act only inside those assignment calls (the `T AF7` lines of
                          --raw, counted from 1): a pressure mark made by one chosen assignment.
  C2CNTSUB=op@line:k      the pressure count (FUN_10708af7: live registers + block temps + max(defs, uses)) of the
                          k-th distinct instruction with opcode op (hex) at source line `line` is one lower
                          while it has two unassigned uses and fewer than two defs: shows what the code would
                          be if one of the two operands were a memory operand (no mark at total 6).
  C2CNTADD=op@line:k[:d]  the opposite: that instruction counts d (default 1) more at every assignment that looks
                          at it (an earlier pressure mark there); `*@lo-hi:0:d` = any op in a line range, every
                          instance; a comma list of specs. The line is the IL line (source line minus the
                          function's first line, as C2TRACE_CNT prints it).
  C2TRACE_CNT=op[@line]   prints that count per assignment: `T   CNT op .. total T of N regs R temps P defs D
                          uses U marked M` and one `T     use kK NAME ..` line per counted operand.
  C2TRACE_IDS / C2TRACE_IDSV / C2TRACE_LOADS / C2TRACE_INS / C2TRACE_SITE ...: extra trace lines, see c2trace.c.
The probe separates "priority / preference" from "the IL uses another value" in one step: find the deltas that
give the original, then map them to source (notes/vc6-matching.md).
"""
import argparse, os, re, subprocess, sys, difflib

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
WORK = os.path.join(ROOT, "build", "c2dag", "trace")
sys.path.insert(0, os.path.dirname(HERE))
import target  # noqa: E402  (tools/target.py)
REG = r"\b(e[abcd]x|e[sd]i|ebp|esp|[abcd]l|[abcd]x|si|di)\b"


def sk(mn, ops):
    if mn.startswith("j"):
        return "jmp" if mn == "jmp" else "jcc"
    return mn + " " + " ".join(re.findall(REG, ops))


def original(func, tgt=None):
    os.makedirs(WORK, exist_ok=True)
    cache = os.path.join(WORK, "orig_" + target.tag(tgt) + func + ".txt")   # one original per target
    if not os.path.exists(cache):
        r = subprocess.run(target.dcp(tgt, "asmdiff", func, "--side", "original"), cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            sys.exit("dcp asmdiff failed: " + r.stderr[-1000:])
        open(cache, "w").write(r.stdout)
    out = []
    for l in open(cache):
        m = re.match(r"\s+0x[0-9a-f]+\s+(.*)", l)
        if m:
            mm = m.group(1).split(None, 1)
            out.append(sk(mm[0].lower(), mm[1].lower() if len(mm) > 1 else ""))
    return out


def ours(asm_path, func):
    asm = open(asm_path, encoding="latin-1").read().split("\n")
    s = next(i for i, l in enumerate(asm) if re.match(r"_%s(@\d+)?\s+PROC" % func, l))
    t = next(i for i in range(s, len(asm)) if re.match(r"_%s(@\d+)?\s+ENDP" % func, asm[i]))
    out = []
    for l in asm[s:t + 1]:
        l = l.split(";")[0].strip().lower()
        if not l or l.startswith("$") or l.endswith(":") or "proc" in l or "endp" in l:
            continue
        m = l.split(None, 1)
        if m[0] == "npad":
            continue
        out.append(sk(m[0], m[1] if len(m) > 1 else ""))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--variants")
    ap.add_argument("--label")
    ap.add_argument("--names", help="regex of piece names whose summary rows to print")
    ap.add_argument("-q", action="store_true", help="only the score line")
    target.option(ap)
    a = ap.parse_args()
    cmd = [sys.executable, os.path.join(HERE, "c2trace.py"), a.src, a.func, "--target", a.target]
    tag = target.tag(a.target) + os.path.splitext(os.path.basename(a.src))[0]   # c2trace.py's file names
    if a.variants:
        cmd += ["--variants", os.path.abspath(a.variants)]
        if a.label:
            cmd += ["--label", a.label]
            tag += "_" + re.sub(r"\W", "_", a.label)
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    try:
        mine = ours(os.path.join(WORK, tag + ".asm"), a.func)
    except Exception:
        sys.exit(r.stdout[-2000:] + r.stderr[-2000:])
    orig = original(a.func, a.target)
    sm = difflib.SequenceMatcher(None, mine, orig, autojunk=False)
    ops = [o for o in sm.get_opcodes() if o[0] != "equal"]
    print(a.label or "-", "ours", len(mine), "orig", len(orig), "diff", sum(max(i2 - i1, j2 - j1) for _, i1, i2, j1, j2 in ops))
    if a.q:
        return
    for op, i1, i2, j1, j2 in ops:
        print("  ", i1, op, mine[i1:i2], "|", orig[j1:j2])
    if a.names:
        for l in r.stdout.splitlines():
            if re.match(r"\s*(%s)(#\d+)*\s" % a.names, l):
                print("   ", l.rstrip()[:200])


if __name__ == "__main__":
    main()
