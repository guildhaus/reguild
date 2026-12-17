"""Score: rank variants of one function by their register skeleton against the original.

    python tools/search/score.py NAME VARIANTS                    # one row per distinct code, closest first
    python tools/search/score.py NAME VARIANTS --show LABEL       # that variant's body and score
    python tools/search/score.py NAME VARIANTS --role out='mov\\s+(\\w+), DWORD PTR _out\\$'   # name a register role
    python tools/search/score.py NAME VARIANTS -j 16              # parallel compiles (default 10)
    python tools/search/score.py NAME VARIANTS --target server    # a function of another target

Why: `dcp try` counts differing instructions, and on a register-allocation hunk that count misleads: the variant
one step from byte (the right values in the right registers, one init in the wrong place) can stand at 90-100
instructions while a local optimum stands at 54. This tool reduces every instruction to its mnemonic plus the
registers it names (immediates, offsets and frame slots dropped, every conditional jump one `jcc`) and counts the
differing skeleton lines against the original's. It found gm_ListWorkers' byte form (see its journal), where dcp
try's count pointed the wrong way.

VARIANTS is a `dcp try` file: `### label` then either the function's whole new text (starting with its address
comment) or `<<<` / `===` / `>>>` blocks (each old text must occur once in the function). Each variant is compiled
on its own with the project's compiler and the target's cflags from decompanion.toml and /DREGUILD_TARGET_<name> (as dcp
compiles the unit), the function's ENDP-bounded listing is cut out and compared with build/orig-asm/NAME.asm
(build/orig-asm/TARGET/NAME.asm for another target than the default; written by tools/search/grep_orig.py on its
first run). Nothing in the tree changes.

--role NAME=REGEX (repeatable) prints the first capture group of REGEX in each variant's listing, e.g. which
register holds a pointer, so rows can be read by register roles as well as by the score.

The score ranks; it does not grade. A candidate goes through `dcp try` before it is kept.
"""
import argparse, difflib, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.getcwd()
while not os.path.exists(os.path.join(ROOT, "decompanion.toml")) and os.path.dirname(ROOT) != ROOT:
    ROOT = os.path.dirname(ROOT)
VC = r"C:\Tools\MSVC600-SP5PP"; DX = r"C:\Tools\DXSDK61\include"
sys.path.insert(0, os.path.join(ROOT, "tools"))
import target  # noqa: E402  (tools/target.py: --target, the target's cflags)
TARGET = None   # --target (None: the default target)
REG = r"\b(e[abcd]x|e[sd]i|ebp|esp|[abcd]l|[abcd]h|[abcd]x|si|di)\b"


def skeleton(line):
    """mnemonic plus the registers an instruction names, or None for a non-instruction line"""
    l = line.split(";")[0].strip().lower()
    if not l:
        return None
    parts = l.split(None, 1)
    mn, ops = parts[0], parts[1] if len(parts) > 1 else ""
    if mn.startswith("j"):
        mn, ops = ("jmp" if mn == "jmp" else "jcc"), ""
    if mn == "ret":
        ops = ""
    ops = re.sub(r"_\w+\$\[", "SLOT[", ops)
    return mn + " " + " ".join(re.findall(REG, ops))


def function_text(name):
    """(text before the function, the function's text, text after it) of its source file"""
    r = subprocess.run(target.dcp(TARGET, "fn", name), cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    m = re.search(r"\bat=(\S+):(\d+)-(\d+)", r.stdout.split("\n")[0])
    if not m:
        sys.exit("dcp fn %s: no location (%s)" % (name, r.stdout.strip()[:200] or r.stderr.strip()[:200]))
    lines = open(os.path.join(ROOT, m.group(1)), encoding="latin-1", newline="").read().replace("\r\n", "\n").split("\n")
    a, b = int(m.group(2)) - 1, int(m.group(3))
    return "\n".join(lines[:a]) + "\n", "\n".join(lines[a:b]), "\n" + "\n".join(lines[b:])


def variants(path, base):
    out, cur = [], None
    for l in open(path, encoding="latin-1").read().split("\n"):
        if l.startswith("### "):
            cur = [l[4:].strip(), []]
            out.append(cur)
        elif cur is not None:
            cur[1].append(l.rstrip("\r"))
    res = []
    for lab, body in out:
        t = "\n".join(body).strip("\n")
        if t.startswith("<<<"):
            txt = base
            for m in re.finditer(r"<<<\n(.*?)\n?===\n(.*?)\n?>>>", t, re.S):
                old, new = m.group(1), m.group(2)
                if txt.count(old) != 1:
                    sys.exit("%s: old text occurs %d times: %r" % (lab, txt.count(old), old[:80]))
                txt = txt.replace(old, new)
            t = txt
        res.append((lab, t))
    return res


def main():
    ap = argparse.ArgumentParser(description="rank variants by register skeleton against the original")
    ap.add_argument("name"); ap.add_argument("variants")
    ap.add_argument("-j", type=int, default=10)
    ap.add_argument("--show")
    ap.add_argument("--role", action="append", default=[], help="NAME=REGEX, the first group is printed")
    target.option(ap)
    a = ap.parse_args()
    global TARGET
    TARGET = a.target

    orig_path = os.path.join(target.cache(os.path.join(ROOT, "build", "orig-asm"), a.target), a.name + ".asm")
    if not os.path.exists(orig_path):
        sys.exit("%s missing: run `python tools/search/grep_orig.py .%s` once to disassemble the original" % (
            orig_path, "" if a.target == target.default() else " --target " + a.target))
    orig = [s for s in (skeleton(l) for l in open(orig_path, encoding="latin-1")) if s]
    pre, base, post = function_text(a.name)
    roles = [r.split("=", 1) for r in a.role]
    vs = variants(a.variants, base)
    if a.show:
        vs = [v for v in vs if v[0] == a.show]
        if not vs:
            sys.exit("no variant labelled %s" % a.show)
    work = tempfile.mkdtemp(prefix="score-", dir=os.path.join(ROOT, "build"))
    env = dict(os.environ)
    env["INCLUDE"] = VC + r"\VC98\Include"
    env["PATH"] = VC + r"\VC98\Bin;" + VC + r"\Common\MSDev98\Bin;" + env["PATH"]

    def run(job):
        idx, lab, text = job
        c = os.path.join(work, "w%d.c" % idx); asm = c[:-2] + ".asm"; obj = c[:-2] + ".obj"
        open(c, "w", encoding="latin-1", newline="\n").write(pre + text + post)
        r = subprocess.run([VC + r"\VC98\Bin\cl.exe", "/nologo", "/c"] + target.cflags(a.target) + ["/Fa" + asm,
                            "/I" + os.path.join(ROOT, "include"), "/I" + os.path.join(ROOT, "src"), "/I" + DX,
                            "/Fo" + obj, c], env=env, capture_output=True, text=True, cwd=ROOT)
        if r.returncode:
            return lab, 10 ** 6, "ERR " + (r.stdout + r.stderr).strip()[-200:], []
        A = open(asm, encoding="latin-1").read().split("\n")
        i0 = next(i for i, l in enumerate(A) if re.match(r"_%s\s+PROC" % re.escape(a.name), l))
        i1 = next(i for i in range(i0, len(A)) if re.match(r"_%s\s+ENDP" % re.escape(a.name), A[i]))
        body = [l for l in A[i0 + 1:i1] if l.strip() and not l.strip().startswith(";") and not l[:1] in "$_"]
        ours = [s for s in (skeleton(l) for l in body) if s]
        sm = difflib.SequenceMatcher(None, ours, orig, autojunk=False)
        diff = sum(max(i2 - i1_, j2 - j1) for op, i1_, i2, j1, j2 in sm.get_opcodes() if op != "equal")
        txt = "\n".join(body)
        info = []
        for rn, rx in roles:
            m = re.search(rx, txt)
            info.append("%s=%s" % (rn, m.group(1) if m else "?"))
        info.append("n%d/%d" % (len(ours), len(orig)))
        for f in (c, obj, asm):
            try:
                os.remove(f)
            except OSError:
                pass
        return lab, diff, " ".join(info), body

    try:
        with ThreadPoolExecutor(a.j) as ex:
            res = list(ex.map(run, [(i, lab, t) for i, (lab, t) in enumerate(vs)]))
    finally:
        try:
            os.rmdir(work)
        except OSError:
            pass
    if a.show:
        lab, d, info, body = res[0]
        print("\n".join(body)); print("score=%d  %s" % (d, info))
        return
    seen = set()
    for lab, d, info, body in sorted(res, key=lambda r: r[1]):
        key = "\n".join(body)
        if key in seen and body:
            continue
        seen.add(key)
        print("%6d  %-28s %s" % (d, lab, info))


if __name__ == "__main__":
    main()
