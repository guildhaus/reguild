"""declscan: which declaration counts keep a target's byte functions byte (VC6's symbol-ordinal tie-breaks).

    python tools/tl/declscan.py --target tl --header include/d3.h --before "D3SURF {" [--from 0 --to 64] [--out F]

VC6's front end numbers every symbol it enters, and the back end walks some candidates in buckets of (ordinal & 0x3f)
(notes/vc6-matching.md, "Declaration counts: symbol ordinals mod 64"). A header change that adds or removes k
declarations shifts the ordinals of everything behind it by k, so a few functions in other units flip, with period
64. This tool puts N dummy externs (`#ifdef REGUILD_TARGET_<target>`) on the line before the first line of HEADER that
contains BEFORE (a line that starts a declaration at file scope: not the second line of a `struct\n    NAME {`
split by the formatter), for N in [from, to), runs `dcp build` and `dcp check <target>` for each and prints one JSON line per
N: the byte count, the items that fell, the new byte items. HEADER is restored at the end (also on error). Read it
against the change's own count (members + tags + typedef names + prototype parameters ..., see the notes): a
change of net k declarations behaves as N = k here (mod 64). Items that differ only in call targets or data
addresses are link layout (notes/tl-layout-deferred.md), not this effect. A full scan takes ~25 s per N.
"""
import argparse, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--target", default="tl")
    ap.add_argument("--header", required=True, help="the header to put the dummies into (relative to the root)")
    ap.add_argument("--before", required=True, help="text of the line the dummies go before (its first match)")
    ap.add_argument("--from", dest="lo", type=int, default=0)
    ap.add_argument("--to", dest="hi", type=int, default=64)
    ap.add_argument("--out", help="append the JSON lines to this file too")
    a = ap.parse_args()
    path = os.path.join(ROOT, a.header)
    orig = open(path, newline="").read()
    lines = orig.split("\n")
    at = next((i for i, l in enumerate(lines) if a.before in l), None)
    if at is None:
        sys.exit("declscan: %r not in %s" % (a.before, a.header))
    macro = "REGUILD_TARGET_" + re.sub(r"[^A-Za-z0-9_]", "_", a.target)
    out = open(a.out, "a") if a.out else None
    try:
        for n in range(a.lo, a.hi):
            pad = ["#ifdef " + macro] + ["extern int declscan_%d;" % i for i in range(n)] + ["#endif"]
            open(path, "w", newline="").write("\n".join(lines[:at] + pad + lines[at:]))
            subprocess.run(["dcp", "build"], cwd=ROOT, capture_output=True, text=True)
            c = subprocess.run(["dcp", "check", a.target], cwd=ROOT, capture_output=True, text=True).stdout
            m = re.search(r"%s: image=\S+ byte=(\d+)" % re.escape(a.target), c)
            row = {"n": n, "byte": int(m.group(1)) if m else None,
                   "fallen": re.findall(r"fallen 0x[0-9a-f]+ (\S+?):?\s", c),
                   "new": re.findall(r"new byte 0x[0-9a-f]+ (\S+)", c)}
            print(json.dumps(row), flush=True)
            if out:
                print(json.dumps(row), file=out, flush=True)
    finally:
        open(path, "w", newline="").write(orig)


if __name__ == "__main__":
    main()
