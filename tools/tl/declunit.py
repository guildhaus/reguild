"""declunit: declaration-count probes judged per unit, without a link (VC6's symbol-ordinal tie-breaks).

    python tools/tl/declunit.py unit UNIT [UNIT ...]                 # N = 0..63 dummies at the top of each unit
    python tools/tl/declunit.py header HEADER BEFORE [--offset K] [--ns 1,2,62] [--from A --to B]

Both modes compile with the build's own command line (`ninja -t commands`, as climb.py's fallback) into
build/declunit/ (never build-cmake/), and compare every function of the unit (`dcp list tl --unit U`) with the
original at its address, relocation fields masked (the count is differing bytes plus the size difference).

`unit`: puts N = 0..63 `extern int` dummies before the unit's first line and prints, per function whose bytes depend
on N, the N where it is best. Dummies at the top shift the headers' globals too; `climb.py --declset` puts them right
in front of one function instead (only its literals and locals shift): the two give different sets, so a count is
read with its position.

`header`: puts N dummies (`#ifdef REGUILD_TARGET_tl`) into HEADER on the line before the first line containing BEFORE
(plus --offset lines: a struct's `struct\\n    NAME {` split by the formatter needs -1), compiles every TL unit that
includes HEADER (from `ninja -t deps`) and prints per N the functions that fall (equal at N = 0, not at N) and the
ones that become equal. HEADER is restored at the end, also on error; nothing else may build meanwhile. About as
fast as declscan.py's full builds per N for a small header, but it names the effect per function and needs no link.
A unit with no change in a header sweep is not printed. Report only: the probes are never committed.
"""
import argparse, concurrent.futures, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "search"))
sys.path.insert(0, os.path.dirname(HERE))
import coff     # noqa: E402
import target   # noqa: E402
import climb    # noqa: E402

climb.TARGET = "tl"
ROOT = target.ROOT
SCR = os.path.join(ROOT, "build", "declunit")
_img, _items = None, {}


def image():
    global _img
    if _img is None:
        _img = coff.Image(target.original("tl"))
    return _img


def items(unit):
    if unit not in _items:
        out = subprocess.run(["dcp", "list", "tl", "--unit", unit], cwd=ROOT, capture_output=True, text=True).stdout
        _items[unit] = [(p[0], int(p[1], 16), p[2], int(p[3])) for p in (l.split() for l in out.splitlines()) if len(p) >= 5]
    return _items[unit]


def compile_unit(unit, text=None, tag="x"):
    cmd, src = climb.compile_command(unit)
    d = os.path.join(SCR, unit + "_" + tag)
    os.makedirs(d, exist_ok=True)
    path = src
    if text is not None:
        path = os.path.join(d, os.path.basename(src))
        open(path, "w", encoding="latin-1", newline="").write(text)
    obj = os.path.join(d, unit + ".obj")
    if os.path.exists(obj):
        os.unlink(obj)
    new = []
    for x in cmd.split()[:-1]:
        if x.startswith("/Fo"):
            x = "/Fo" + obj
        elif x.startswith("--vc6-depfile="):
            x = "--vc6-depfile=" + obj + ".d"
        new.append(x)
    i = new.index("/c")
    new.insert(i + 1, "/I" + os.path.dirname(os.path.join(ROOT, src)).replace("/", "\\"))
    new.append(path)
    subprocess.run(new, cwd=target.build_dir(), capture_output=True, text=True, errors="replace")
    return obj if os.path.exists(obj) else None


def judge(unit, obj):
    res = {}
    for _st, addr, name, room in items(unit):
        code, rel = climb.obj_function(obj, name.split(":")[-1])
        if code is None:
            continue
        orig = image().read(addr, room)
        raw = orig
        while raw and raw[-1] in (0xcc, 0x90):
            raw = raw[:-1]
        mask = set()
        for q in rel:
            mask.update(range(q, q + 4))
        while code and code[-1] in (0xcc, 0x90) and len(code) > len(raw):
            code = code[:-1]
        n = min(len(code), len(orig))
        res[name] = sum(1 for i in range(n) if i not in mask and code[i] != orig[i]) + abs(len(code) - len(raw))
    return res


def includers(header):
    """the TL units whose objects depend on HEADER (`ninja -t deps`)"""
    with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
        ninja = target.expand(target.tomllib.load(f).get("build", {}).get("ninja", "ninja"))
    out = subprocess.run([ninja, "-C", target.build_dir(), "-t", "deps"], capture_output=True, text=True).stdout
    cur, s = None, set()
    for l in out.splitlines():
        if not l.startswith(" "):
            m = re.match(r"CMakeFiles/tl\.dir/(\S+)\.obj:", l)
            cur = m.group(1) if m else None
        elif cur and l.strip().replace("\\", "/").lower().endswith(header.replace("\\", "/").lower()):
            s.add(os.path.splitext(os.path.basename(cur))[0])
    return sorted(s)


def ranges(ns):
    ns, out, i = sorted(ns), [], 0
    while i < len(ns):
        j = i
        while j + 1 < len(ns) and ns[j + 1] == ns[j] + 1:
            j += 1
        out.append(str(ns[i]) if i == j else "%d..%d" % (ns[i], ns[j]))
        i = j + 1
    return ", ".join(out) or "none"


def mode_unit(units):
    for unit in units:
        _cmd, src = climb.compile_command(unit)
        text = open(src, encoding="latin-1", newline="").read()
        items(unit)

        def one(n):
            obj = compile_unit(unit, "".join("extern int declunit_%d;\n" % k for k in range(n)) + text, "n%d" % n)
            return n, judge(unit, obj) if obj else {}
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
            res = dict(ex.map(one, range(64)))
        for name in res[0]:
            prof = [res[n].get(name) for n in range(64)]
            if len(set(prof)) > 1:
                m = min(p for p in prof if p is not None)
                print("%s %s: N=0 %d, best %d at %s" % (unit, name, prof[0], m, ranges([n for n in range(64) if prof[n] == m])))


def mode_header(a):
    units = includers(a.header)
    for u in units:
        items(u)

    def judge_all(tag):
        def one(u):
            obj = compile_unit(u, None, tag)
            return u, judge(u, obj) if obj else None
        with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
            return dict(ex.map(one, units))
    path = os.path.join(ROOT, a.header)
    orig = open(path, newline="").read()
    lines = orig.split("\n")
    at = next((i for i, l in enumerate(lines) if a.before in l), None)
    if at is None:
        sys.exit("declunit: %r not in %s" % (a.before, a.header))
    at += a.offset
    base = judge_all("hb")
    print("%s: %d units" % (a.header, len(units)), flush=True)
    try:
        for n in ([int(x) for x in a.ns.split(",")] if a.ns else range(a.lo, a.hi)):
            pad = ["#ifdef REGUILD_TARGET_tl"] + ["extern int declunit_%d;" % i for i in range(n)] + ["#endif"]
            open(path, "w", newline="").write("\n".join(lines[:at] + pad + lines[at:]))
            r = judge_all("h")
            fall, gain = [], []
            for u in units:
                if r[u] is None or base[u] is None:
                    fall.append(u + ":compile")
                    continue
                for k, v in r[u].items():
                    b = base[u].get(k)
                    if b == 0 and v:
                        fall.append(k)
                    elif b and v == 0:
                        gain.append(k)
            print("N=%d: fall %d %s; equal %s" % (n, len(fall), " ".join(fall), " ".join(gain) or "-"), flush=True)
    finally:
        open(path, "w", newline="").write(orig)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="mode", required=True)
    u = sub.add_parser("unit")
    u.add_argument("units", nargs="+")
    h = sub.add_parser("header")
    h.add_argument("header")
    h.add_argument("before")
    h.add_argument("--offset", type=int, default=0)
    h.add_argument("--ns")
    h.add_argument("--from", dest="lo", type=int, default=0)
    h.add_argument("--to", dest="hi", type=int, default=64)
    a = ap.parse_args()
    if a.mode == "unit":
        mode_unit(a.units)
    else:
        mode_header(a)


if __name__ == "__main__":
    main()
