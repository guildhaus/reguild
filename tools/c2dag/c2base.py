"""The base of a strength-reduced pointer: which address expression VC6 keeps as the induction variable of a loop,
and why (C2 13.00.9044, globlopt.c FUN_107518f3; the rule is in notes/vc6-matching.md "How c2.dll picks the base
of a strength-reduced pointer").

    python tools/c2dag/c2base.py src/d2.c d2_OpenForm                       # the tree
    python tools/c2dag/c2base.py src/d2.c d2_OpenForm --variants FILE --label L
    python tools/c2dag/c2base.py src/d2.c d2_OpenForm --temps               # + every optimizer temporary made
    python tools/c2dag/c2base.py SRC FUNC --target server                   # compiled as for another target

Output, per loop (inner loops first): `PASS start`, then `LEADER tID init=.. n=USES uses[op@line ..]` for the list
head and `  CAND tID .. n=USES (leader count now N)` for each later temporary of the same family. uses(CAND) <
uses(LEADER): the candidate is rewritten onto the leader (which gains uses - 1); otherwise the leader is rewritten
onto the candidate, which comes back as the next LEADER. The last LEADER of a family is the base. Lines are file
lines of the traced text; op 25e = a load through it, 25d = a store / assignment, 26e = its increment; in
`init=&ARR[x,OFF]` the second number is the hex offset of the expression in the array's record.
`    REWRITE KIND tA .. onto tB ..` follows each decision: which temporary the rewriter re-expressed onto which
(LEADER-ONTO-CAND, CAND-ONTO-LEADER, THIRD(a/b) = both onto a new counter); a CAND line ending in
`LEADER-STICKY[a,b]` marks a leader that wins regardless of counts; ` INC-FLAG28` on a LEADER line marks its
increment-operand flag (the second sticky condition, local_28).
Probe: env C2BASE_FORCE=OFF (hex) makes the family member whose init is `x + OFF` win every compare inside the
traced function (the code then shows what that base would give; it is not a source change). The object is the
traced build's (build/c2dag/base/<tag>NAME.obj), so score it like any variant.
Probe: env C2BASE_FORCEID=ID (hex, the t.. of a LEADER / CAND line) does the same for the member with that temporary
id (the induction variable itself, whose init the offset match does not find). Forcing a member that would come last
(round 60, ai_AlchemistCandidates' y) gave other code than the real win (1622 bytes against 1601): the rewrites
already done stay; read it as a hint, not as the code of that base.
The proxy is c2base.c, built on first use into build/c2dag/base.
"""
import os, re, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import c2trace

WORK = os.path.join(ROOT, "build", "c2dag", "base")
BIN = os.path.join(WORK, "bin")
VC, DX = c2trace.VC, c2trace.DX


def setup():
    src = os.path.join(HERE, "c2base.c")
    dll = os.path.join(BIN, "C2.DLL")
    if os.path.exists(dll) and os.path.getmtime(dll) >= os.path.getmtime(src):
        return
    os.makedirs(BIN, exist_ok=True)
    vb = os.path.join(VC, "VC98", "Bin")
    for f in os.listdir(vb):
        if re.match("(?i)(cl[.]exe|c1[.]dll|.*[.]err|cl[.]cfg)$", f):
            shutil.copy2(os.path.join(vb, f), os.path.join(BIN, f))
    shutil.copy2(os.path.join(vb, "C2.DLL"), os.path.join(BIN, "c2real.dll"))
    r = subprocess.run([os.path.join(vb, "cl.exe"), "/nologo", "/LD", "/O1", src, "/Fe" + os.path.join(WORK, "c2.dll"),
                        "/Fo" + os.path.join(WORK, "c2base.obj"), "/link", "/BASE:0x20000000", "user32.lib"],
                       env=c2trace.env(), cwd=WORK, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit("building the proxy failed: " + r.stdout)
    shutil.copy2(os.path.join(WORK, "c2.dll"), dll)


def main():
    a = sys.argv[1:]
    c2trace.TARGET = c2trace.target.pop(a)   # --target NAME: that target's cflags and REGUILD_TARGET_<name>
    temps = "--temps" in a
    vf = a[a.index("--variants") + 1] if "--variants" in a else None
    lb = a[a.index("--label") + 1] if "--label" in a else None
    pos = [x for i, x in enumerate(a) if not x.startswith("--") and (i == 0 or a[i - 1] not in ("--variants", "--label"))]
    if len(pos) != 2:
        raise SystemExit(__doc__)
    src, fn = os.path.abspath(pos[0]), pos[1]
    text = open(src, encoding="latin-1", newline="").read().replace(chr(13) + chr(10), chr(10))
    if vf:
        text, _ = c2trace.variant_text(text, fn, vf, lb, src=src)
    setup()
    c = os.path.join(WORK, c2trace.target.tag(c2trace.TARGET) + os.path.basename(src))
    open(c, "w", encoding="latin-1", newline=chr(10)).write(text)
    out = os.path.splitext(c)[0] + ".base"
    if os.path.exists(out):
        os.remove(out)
    e = c2trace.env()
    e["C2BASE_OUT"] = out
    e["C2BASE_FUNC"] = fn
    if temps:
        e["C2BASE_TEMPS"] = "1"
    r = subprocess.run([os.path.join(BIN, "cl.exe"), "/nologo", "/c"] + c2trace.cflags() + ["/I" + os.path.join(ROOT, "include"),
                        "/I" + os.path.join(ROOT, "src"), *c2trace.dx(), "/Fo" + os.path.splitext(c)[0] + ".obj", c],
                       env=e, cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        raise SystemExit(r.stdout + r.stderr)
    L = text.split(chr(10))
    start = next(i for i, l in enumerate(L) if re.match("[A-Za-z_].*[^A-Za-z0-9_]%s[(]" % re.escape(fn), l)) + 1
    for l in (open(out).read() if os.path.exists(out) else "").split(chr(10)):
        print(re.sub("([0-9a-f]+)@([0-9]+)", lambda m: "%s@%d" % (m.group(1), int(m.group(2)) + start - 1), l))


main()
