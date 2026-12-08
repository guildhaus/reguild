"""Priority sweeps with the register probe (hkdiff.py): which C2HACK deltas bring the register skeleton closest to
the original.

    python tools/c2dag/hksweep.py src/sv.c FUNC --ids 1-70                       # every #id with each delta
    python tools/c2dag/hksweep.py src/sv.c FUNC --names '_b,_t,k#41a,_cell' --pairs   # every pair of names
    python tools/c2dag/hksweep.py src/sv.c FUNC --names '_b,_t' --climb          # coordinate descent
    ... [--variants V --label L] [--deltas=-100,-40,-15,15,40,100]  (write --deltas= : the value starts with -) [--top 20]
    ... [--target NAME]   (a function of another target: hkdiff.py --target)

Prints the best specs, lowest diff first (the control, no hack, is listed as `-`). Names are the proxy's candidate
names (`T QUEUE` lines of c2trace.py --raw); #ids hit only the first insert of that id per function.
"""
import argparse, os, re, subprocess, sys, itertools

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import target  # noqa: E402  (tools/target.py)


def score(a, spec):
    cmd = [sys.executable, os.path.join(HERE, "hkdiff.py"), a.src, a.func, "-q", "--target", a.target]
    if a.variants:
        cmd += ["--variants", a.variants] + (["--label", a.label] if a.label else [])
    env = dict(os.environ)
    env.pop("C2HACK", None)
    if spec:
        env["C2HACK"] = spec
    r = subprocess.run(cmd, capture_output=True, text=True, env=env)
    m = re.search(r"diff (\d+)", r.stdout)
    return int(m.group(1)) if m else 10 ** 6


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("--variants")
    ap.add_argument("--label")
    ap.add_argument("--ids", help="range of candidate ids (hex values printed as #id), e.g. 1-70")
    ap.add_argument("--names", help="comma list of candidate names")
    ap.add_argument("--pairs", action="store_true", help="every pair of names/ids with every delta pair")
    ap.add_argument("--climb", action="store_true", help="coordinate descent over the names' deltas")
    ap.add_argument("--deltas", default="-100,-40,-15,15,40,100")
    ap.add_argument("--top", type=int, default=20)
    target.option(ap)
    a = ap.parse_args()
    ds = [int(d) for d in a.deltas.split(",")]
    keys = []
    if a.ids:
        lo, hi = (int(x) for x in a.ids.split("-"))
        keys += ["#%x" % i for i in range(lo, hi + 1)]
    if a.names:
        keys += a.names.split(",")
    if not keys:
        sys.exit("give --ids and/or --names")
    res = [("-", score(a, ""))]
    print("control", res[0][1], flush=True)
    if a.climb:
        cur = {k: 0 for k in keys}
        best = res[0][1]
        step = max(abs(d) for d in ds)
        while step >= 1:
            better = False
            for k in keys:
                for d in (step, -step):
                    t = dict(cur)
                    t[k] += d
                    spec = ",".join("%s:%d" % (n, v) for n, v in t.items() if v)
                    s = score(a, spec)
                    if s < best:
                        best, cur, better = s, t, True
                        res.append((spec, s))
                        print(s, spec, flush=True)
            if not better:
                step //= 2
    elif a.pairs:
        for x, y in itertools.combinations(keys, 2):
            for dx in ds:
                for dy in ds:
                    spec = "%s:%d,%s:%d" % (x, dx, y, dy)
                    res.append((spec, score(a, spec)))
    else:
        for k in keys:
            for d in ds:
                spec = "%s:%d" % (k, d)
                res.append((spec, score(a, spec)))
    res.sort(key=lambda r: r[1])
    for spec, s in res[:a.top]:
        print(s, spec)


if __name__ == "__main__":
    main()
