"""Expression trees at C2's factor pass (factor.c FUN_1071f283) and the statement optimizer: every tree of one
function with each node's op, type and constants (both dwords), so a merge like `888 - (R*10 + G)*10 - B` can be
traced to the constants' types (dd_SetMode: unsigned trees keep constants zero-extended, so -100 / -10 no longer
divide and the products stay apart). Proxy: c2tree.c (C2TREE_OUT, C2TREE_FUNC).

    python tools/c2dag/c2tree.py FILE.c [FUNC] [--flags "/DX ..."]   # a small test file, or a copied unit
    python tools/c2dag/c2tree.py FILE.c FUNC --target server         # a unit of another target

The file is compiled with the target's cflags and /DREGUILD_TARGET_<name> (decompanion.toml; plus --flags) through the
proxy; prints the tree dump, then FUNC's listing.
"""
import argparse, os, re, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import target  # noqa: E402  (tools/target.py: the target's cflags)
ROOT = os.path.dirname(os.path.dirname(HERE))
WORK = os.path.join(ROOT, "build", "c2dag", "tree")
BIN = os.path.join(WORK, "bin")
VC = r"C:\Tools\MSVC600-SP5PP"


def env():
    e = dict(os.environ)
    e["INCLUDE"] = VC + r"\VC98\Include"
    e["LIB"] = VC + r"\VC98\Lib"
    e["PATH"] = VC + r"\VC98\Bin;" + VC + r"\Common\MSDev98\Bin;" + e["PATH"]
    return e


def setup():
    src = os.path.join(HERE, "c2tree.c")
    dll = os.path.join(BIN, "C2.DLL")
    if os.path.exists(dll) and os.path.getmtime(dll) >= os.path.getmtime(src):
        return
    os.makedirs(BIN, exist_ok=True)
    vb = VC + r"\VC98\Bin"
    for f in os.listdir(vb):
        if re.match(r"(?i)(cl\.exe|c1\.dll|c1xx\.dll|.*\.err|cl\.cfg)$", f):
            shutil.copy2(os.path.join(vb, f), os.path.join(BIN, f))
    shutil.copy2(os.path.join(vb, "C2.DLL"), os.path.join(BIN, "c2real.dll"))
    r = subprocess.run([vb + r"\cl.exe", "/nologo", "/LD", "/O1", src, "/Fe" + os.path.join(WORK, "c2.dll"),
                        "/Fo" + os.path.join(WORK, "c2tree.obj"), "/link", "/BASE:0x20000000", "user32.lib"],
                       env=env(), cwd=WORK, capture_output=True, text=True)
    if r.returncode:
        sys.exit("building the tree proxy failed:\n" + r.stdout)
    shutil.copy2(os.path.join(WORK, "c2.dll"), dll)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("func", nargs="?")
    ap.add_argument("--flags", default="")
    target.option(ap)
    a = ap.parse_args()
    setup()
    c = os.path.join(WORK, "p.c")
    shutil.copy2(a.file, c)
    out = os.path.join(WORK, "out.txt")
    if os.path.exists(out):
        os.remove(out)
    e = env()
    e["C2TREE_OUT"] = out
    if a.func:
        e["C2TREE_FUNC"] = a.func
    cmd = [os.path.join(BIN, "CL.EXE"), "/nologo", "/c"] + target.cflags(a.target) + ["/I" + os.path.join(ROOT, "include"),
           "/I" + os.path.join(ROOT, "src")] + a.flags.split() + ["/Fa" + os.path.join(WORK, "p.asm"),
                                                                  "/Fo" + os.path.join(WORK, "p.obj"), c]
    r = subprocess.run(cmd, env=e, cwd=WORK, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    if os.path.exists(out):
        print(open(out, encoding="latin-1").read())
    if a.func:
        asm = open(os.path.join(WORK, "p.asm"), encoding="latin-1").read()
        m = re.search(r"(?ms)^_%s(@\d+)?\s+PROC.*?ENDP" % re.escape(a.func), asm)
        if m:
            print(m.group(0))


if __name__ == "__main__":
    main()
