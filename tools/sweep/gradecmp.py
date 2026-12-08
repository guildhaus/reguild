"""gradecmp.py: every function whose current grade (dcp grade, per unit) differs from ledger/grades.tsv, the committed
baseline. Use after a header or data change: a `dcp try` variant cannot reproduce a tie-break ledger row, so a function
that was already below byte can look like a new regression; this compares against the baseline instead (data s11).
  python tools/sweep/gradecmp.py [--target NAME]    # the grades of one target (default: the default target)"""
import argparse, os, re, subprocess, sys
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import target  # noqa: E402  (tools/target.py)
ap = argparse.ArgumentParser()
target.option(ap)
t = ap.parse_args().target
base = {}
for l in open(os.path.join(ROOT, "ledger", "grades.tsv"), encoding="utf-8"):
    p = l.rstrip("\n").split("\t")
    if len(p) > 4 and p[0] == t:
        base[p[2]] = (p[4], p[5])
out = subprocess.run(target.dcp(t, "grade"), capture_output=True, text=True, cwd=ROOT).stdout
units = re.findall(r"unit=(\S+)\s+range", out)
for u in units:
    o = subprocess.run(target.dcp(t, "grade", u), capture_output=True, text=True, cwd=ROOT).stdout
    for m in re.finditer(r"name=(\S+)\s+unit=\S+\s+experiment=(\S+)\s+readability=(\S+)", o):
        n, e, r = m.groups()
        if n in base and base[n] != (e, r):
            print(u, n, base[n], "->", (e, r))
