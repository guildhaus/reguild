"""The read-modify-write split's register walk of one function (C2 13.00.9044, FUN_1070d607 / FUN_1070fbbb; proxy
c2rmw.c): per block the flagged tuples walked backward, the rover and live set at each, the register taken.

    python tools/c2dag/c2rmw.py src/tl/d3s.c d3s_MeshFromMap --target tl
    python tools/c2dag/c2rmw.py SRC FUNC --variants FILE [--label L]

Lines are the traced text's function lines as c2scr prints them. The split runs after the scratch picks, so a
scratch register one rover step off in a block changes this walk's live sets (vc6-matching.md, "The split's
rover, read from the code").
"""
import argparse, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import c2scr, c2trace  # noqa: E402

c2scr.WORK = os.path.join(c2trace.ROOT, "build", "c2dag", "rmw")
c2scr.BIN = os.path.join(c2scr.WORK, "bin")
_setup = c2scr.setup


def setup():
    """c2scr's build with c2rmw.c as the proxy source"""
    here = c2scr.HERE
    src = os.path.join(HERE, "c2rmw.c")
    dll = os.path.join(c2scr.BIN, "C2.DLL")
    if os.path.exists(dll) and os.path.getmtime(dll) >= os.path.getmtime(src):
        return
    work = os.path.join(c2scr.WORK, "src")
    os.makedirs(work, exist_ok=True)
    with open(src, "rb") as f, open(os.path.join(work, "c2scr.c"), "wb") as g:
        g.write(f.read())
    c2scr.HERE = work
    try:
        if os.path.exists(dll):
            os.remove(dll)
        _setup()
    finally:
        c2scr.HERE = here


c2scr.setup = setup


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--variants")
    ap.add_argument("--label")
    c2trace.target.option(ap)
    a = ap.parse_args()
    c2trace.TARGET = a.target
    lines, c = c2scr.picks(a.src, a.func, a.variants, a.label)
    print("\n".join(lines))
    print("(%d rows; text %s)" % (len(lines), os.path.relpath(c, c2trace.ROOT)))


if __name__ == "__main__":
    main()
