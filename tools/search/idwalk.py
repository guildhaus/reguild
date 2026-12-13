"""idwalk: a search over CODE-NEUTRAL source mutations for an optimizer id window (the real levers of the id count).

    python tools/search/idwalk.py NAME --target tl --stmt "if (desc.polys[j].mat == n)" --want 0x800-0x80c
    ... [--nth N] [--track REGEX] [--rounds 4] [--width 300] [--ops loops,declorder,..]

For an operand-order hunk that hangs on an optimizer temporary's id (notes/vc6-matching.md, "The hash in a
commutative operand's sort key"): climb.py's operators generate mutants of the function; each is compiled through
the c2ids proxy (tools/c2dag/idmeter.py's measure: the statement's commutative operands with their ids, and whether
the listing equals the tree's up to label names and the order inside `[a+b]`). Only mutants with the tree's code are
kept; the tracked id (the first `temp#ID` of the statement's row, or --track REGEX's group 1) is the score: distance
to the --want window, taken modulo 0x400 (the hash's period). A text whose id lands in the window is printed and
saved (OUT/NAME.idwalk.c): confirm it with `dcp try` (or climb.py --base) and read it as source: it is a real
spelling with the original's code, not a disabled block.
"""
import argparse, hashlib, os, random, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "c2dag"))
import climb    # noqa: E402
import c2ids, c2trace, idmeter  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("name")
    ap.add_argument("--target", default="tl")
    ap.add_argument("--stmt", required=True)
    ap.add_argument("--nth", type=int, default=0)
    ap.add_argument("--want", required=True, help="LO-HI, the tracked id's window (hex)")
    ap.add_argument("--track", default=r"temp#(\w+)")
    ap.add_argument("--rounds", type=int, default=4)
    ap.add_argument("--width", type=int, default=300)
    ap.add_argument("--beam", type=int, default=8)
    ap.add_argument("--ops", default="swap,move,local,inline,inexpr,commute,compound,paren,init,declin,declout,"
                    "declorder,unsigned,loops,ptr,andor,minmax,chain,assoc,readtwice,ifelse,arms,bracearms")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--tail", type=int, default=0, help="N copies of --tail-stmt in an if (0) block before the "
                    "function's closing brace (C1 temporaries behind the statement: the optimizer's ids move by 32 a "
                    "block, the C1 ids in front stay); the last resort OURS-IDSHIFT, combined with the walk")
    ap.add_argument("--tail-stmt", default=None, help="the statement copied (default: the function's first simple one)")
    ap.add_argument("--out", default=os.environ.get("CLIMB_OUT") or os.path.join(climb.ROOT, "build", "climb"))
    a = ap.parse_args()
    climb.TARGET = c2trace.TARGET = a.target
    climb.OUT = os.path.join(a.out, a.target)
    os.makedirs(climb.OUT, exist_ok=True)
    os.makedirs(c2ids.WORK, exist_ok=True)
    f = climb.load(a.name)
    climb.UNIT_TEXT = f.text
    lo, hi = (int(x, 16) for x in a.want.split("-"))
    track = re.compile(a.track)
    rng = random.Random(a.seed)
    tag = c2trace.target.tag(a.target) + "idwalk%d_" % os.getpid() + f.unit   # concurrent walks: their own files
    pre, post = f.text[:f.span[0]].replace("\r\n", "\n"), f.text[f.span[1]:].replace("\r\n", "\n")

    def tailed(lines):
        if not a.tail:
            return lines
        s = a.tail_stmt or next(l.strip() for l in lines[climb.body_start(lines)[1]:] if climb.simple(l) and "return" not in l)
        return lines[:-1] + ["  if (0) {"] + ["    " + s] * a.tail + ["  }"] + lines[-1:]

    def meas(lines, k):
        lines = tailed(lines)
        try:
            row, L = idmeter.measure(pre + "\n".join(lines) + post, a.name, a.stmt, a.nth, tag + "_%d" % k)
        except SystemExit as e:
            return None, None, str(e)[:200]
        m = track.search(row or "")
        g = next((x for x in m.groups() if x), None) if m else None
        return (int(g, 16) if g else None), L, row

    def dist(i):
        if i is None:
            return 1 << 20
        best = 1 << 20
        for k in range(-2, 3):
            l2, h2 = lo + k * 0x400, hi + k * 0x400
            best = min(best, 0 if l2 <= i <= h2 else min(abs(i - l2), abs(i - h2)))
        return best

    i0, base, row0 = meas(f.lines, 0)
    if base is None:
        raise SystemExit("the tree's text does not compile through the proxy: %s" % row0)
    print("%s: tracked id %s (row %s), want 0x%x-0x%x, distance %d" % (a.name, hex(i0) if i0 is not None else None, row0, lo, hi, dist(i0)))
    beam = [dict(lines=f.lines, path=[], id=i0)]
    seen = {hashlib.md5("\n".join(f.lines).encode("latin-1", "replace")).hexdigest()}
    ops = [o for o in a.ops.split(",") if o in climb.OPS]
    ids = {}
    for rnd in range(1, a.rounds + 1):
        neutral = []
        n = 0
        for b in beam:
            for label, lines in climb.mutants(b["lines"], ops, rng, a.width if rnd > 1 else 100000):
                h = hashlib.md5("\n".join(lines).encode("latin-1", "replace")).hexdigest()
                if h in seen:
                    continue
                seen.add(h)
                n += 1
                i, L, row = meas(lines, 1)
                if L is None or L != base or i is None:
                    continue
                neutral.append(dict(lines=lines, path=b["path"] + [label], id=i))
                ids[i] = ids.get(i, 0) + 1
                if dist(i) == 0:
                    out = os.path.join(climb.OUT, a.name + ".idwalk.c")
                    open(out, "w", encoding="latin-1", newline="\n").write("\n".join(tailed(lines)) + "\n")
                    print("HIT id 0x%x via %s\ntext: %s" % (i, " > ".join(b["path"] + [label]), out))
                    return
        pool = beam + neutral
        pool.sort(key=lambda b: (dist(b["id"]), len(b["path"])))
        byid, new = {}, []
        for b in pool:                                    # diverse ids: at most two texts per id
            if byid.get(b["id"], 0) >= 2:
                continue
            byid[b["id"]] = byid.get(b["id"], 0) + 1
            new.append(b)
        keep = new[:max(1, a.beam // 2)]
        rest = new[len(keep):]
        rng.shuffle(rest)
        beam = keep + rest[:a.beam - len(keep)]
        print("round %d: %d mutants, %d code-neutral, ids seen %s; best 0x%x (distance %d) via %s" % (
            rnd, n, len(neutral), " ".join("%x" % i for i in sorted(ids)[:40]), beam[0]["id"], dist(beam[0]["id"]),
            " > ".join(beam[0]["path"][-4:]) or "(tree)"))
        sys.stdout.flush()
    print("no hit")


if __name__ == "__main__":
    main()
