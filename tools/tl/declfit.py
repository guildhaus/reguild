"""declfit: judge a combination of header / source text changes over every TL unit it reaches, without a link.

    python tools/tl/declfit.py base                     # compile every TL unit once, cache each function's score
    python tools/tl/declfit.py eval SPEC [MOVE ...]     # one combination of SPEC's moves (all of them if none named)
    python tools/tl/declfit.py search SPEC [--max K]    # every combination of up to K of SPEC's moves

The tree is never written. Each probe copies include/ and src/ into a probe root under build/declfit/ (P<k>), applies
the moves' edits there and compiles the units they reach (the includers of each edited header from `ninja -t deps`,
plus every edited .c) with the build's own command line, --root and the paths moved to the probe root (so
`__FILE__` and the relative spellings are the build's). Every function of a unit is compared with the original at
its address, relocation fields masked (declunit.py's judge). The result per combination: the functions that fall
(0 in the base, not now), the ones that become 0, and the six-or-so watched drafts' scores.

SPEC is a Python file defining MOVES = {name: [edit, ...]}. An edit is a tuple:
    ("insert", FILE, ANCHOR, TEXT)        TEXT (lines) before the first line containing ANCHOR
    ("after", FILE, ANCHOR, TEXT)         after it
    ("delete", FILE, LINE)                the first line equal to LINE (stripped) is removed
    ("replace", FILE, OLD, NEW)           the first occurrence of OLD (any text) becomes NEW
FILE is relative to the root (include/d3_anim.h, src/tl/d3_engine.c). Moves are applied in SPEC order.
Report only: nothing is committed by the tool.
"""
import argparse, concurrent.futures, hashlib, itertools, json, os, re, shutil, subprocess, sys, threading

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "search"))
sys.path.insert(0, os.path.dirname(HERE))
import target   # noqa: E402
import climb    # noqa: E402
import declunit  # noqa: E402

climb.TARGET = "tl"
ROOT = target.ROOT
SCR = os.path.join(ROOT, "build", "declfit")
BASE = os.path.join(SCR, "base.json")
WATCH = ["ai_CalcMeisterWache", "ai_CalcMeisterDiebe", "ai_CharInfoPanel", "ai_ChangeProfessionWindow",
         "ai_TutorialInitChapter3", "cm_RunCouncilSession"]
_cmds = None
_deps = None
_lock = threading.Lock()


def commands():
    """{unit: (command line, source path relative to ROOT)} of the TL's compiles"""
    global _cmds
    if _cmds is None:
        _cmds = {}
        for line in target.commands("tl"):
            if "CL.EXE " not in line.upper() or " /c " not in line:
                continue
            src = line.split()[-1]
            rel = os.path.relpath(src, ROOT).replace("\\", "/")
            _cmds[os.path.splitext(os.path.basename(src))[0]] = (line, rel)
    return _cmds


def deps():
    """{unit: set of included files relative to ROOT}"""
    global _deps
    if _deps is None:
        with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
            ninja = target.expand(target.tomllib.load(f).get("build", {}).get("ninja", "ninja"))
        out = subprocess.run([ninja, "-C", target.build_dir(), "-t", "deps"], capture_output=True, text=True).stdout
        _deps, cur = {}, None
        root = ROOT.replace("\\", "/").lower()
        for l in out.splitlines():
            if not l.startswith(" "):
                m = re.match(r"CMakeFiles/tl\.dir/(\S+)\.obj:", l)
                cur = os.path.splitext(os.path.basename(m.group(1)))[0] if m else None
                if cur:
                    _deps[cur] = set()
            elif cur:
                p = l.strip().replace("\\", "/")
                if p.lower().startswith(root + "/"):
                    _deps[cur].add(p[len(root) + 1:])
    return _deps


def reached(files):
    """the units whose compile reads one of FILES"""
    out = set()
    for u, d in deps().items():
        if u in commands() and any(f in d or commands()[u][1] == f for f in files):
            out.add(u)
    return sorted(out)


def make_root(k):
    r = os.path.join(SCR, "P%d" % k)
    for d in ("include", "src"):
        if os.path.exists(os.path.join(r, d)):
            shutil.rmtree(os.path.join(r, d))
        shutil.copytree(os.path.join(ROOT, d), os.path.join(r, d))
    return r


def restore(r, files):
    for f in files:
        shutil.copyfile(os.path.join(ROOT, f), os.path.join(r, f))


def apply_edits(r, edits):
    texts = {}
    for e in edits:
        f = e[1]
        if f not in texts:
            texts[f] = open(os.path.join(ROOT, f), encoding="latin-1", newline="").read()
        t = texts[f]
        if e[0] in ("insert", "after"):
            lines = t.split("\n")
            at = next((i for i, l in enumerate(lines) if e[2] in l), None)
            if at is None:
                raise SystemExit("declfit: anchor %r not in %s" % (e[2], f))
            new = e[3].rstrip("\n").split("\n")
            at = at if e[0] == "insert" else at + 1
            t = "\n".join(lines[:at] + new + lines[at:])
        elif e[0] == "delete":
            lines = t.split("\n")
            at = next((i for i, l in enumerate(lines) if l.strip() == e[2].strip()), None)
            if at is None:
                raise SystemExit("declfit: line %r not in %s" % (e[2], f))
            t = "\n".join(lines[:at] + lines[at + 1:])
        elif e[0] == "replace":
            if e[2] not in t:
                raise SystemExit("declfit: %r not in %s" % (e[2][:60], f))
            t = t.replace(e[2], e[3], 1)
        texts[f] = t
    for f, t in texts.items():
        open(os.path.join(r, f), "w", encoding="latin-1", newline="").write(t)
    return sorted(texts)


def compile_in(r, unit, tag):
    line, rel = commands()[unit]
    obj = os.path.join(SCR, "obj", tag, unit + ".obj")
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    if os.path.exists(obj):
        os.unlink(obj)
    root_w = ROOT.replace("/", "\\")
    r_w = r.replace("/", "\\")
    new = []
    for x in line.split():
        if x.startswith("/Fo"):
            x = "/Fo" + obj
        elif x.startswith("--vc6-depfile="):
            x = "--vc6-depfile=" + obj + ".d"
        elif x == ROOT or x == root_w or x == ROOT.replace("\\", "/"):
            x = r
        elif x.startswith("/I") and x[2:].replace("/", "\\").lower().startswith(root_w.lower()):
            x = "/I" + r_w + x[2 + len(root_w):]
        elif x.lower().endswith(".c") and x.replace("/", "\\").lower().startswith(root_w.lower() + "\\"):
            x = r_w + x[len(root_w):]
        new.append(x)
    subprocess.run(new, cwd=target.build_dir(), capture_output=True, text=True, errors="replace")
    return obj if os.path.exists(obj) else None


CACHE = os.path.join(SCR, "cache.json")
_cache = None


def cache():
    global _cache
    if _cache is None:
        _cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    return _cache


def save_cache():
    if _cache is not None:
        tmp = CACHE + ".tmp"
        json.dump(_cache, open(tmp, "w"))
        os.replace(tmp, CACHE)


def judge_units(r, units, tag, key=None):
    """{unit: {function: score}}; KEY(unit) names the unit's text state for the cache (None: no cache)"""
    out, todo = {}, []
    for u in units:
        k = key(u) if key else None
        if k is not None and k in cache():
            out[u] = cache()[k]
        else:
            todo.append((u, k))

    def one(uk):
        u, k = uk
        obj = compile_in(r, u, "%s_%s" % (tag, u))
        return u, k, declunit.judge(u, obj) if obj else None
    for u, _k in todo:
        declunit.items(u)
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        for u, k, v in ex.map(one, todo):
            out[u] = v
            if k is not None:
                cache()[k] = v
    if todo and key:
        save_cache()
    return out


def base():
    if os.path.exists(BASE):
        return json.load(open(BASE))
    r = make_root(0)
    res = judge_units(r, sorted(commands()), "base")
    os.makedirs(SCR, exist_ok=True)
    json.dump(res, open(BASE, "w"), indent=0, sort_keys=True)
    return res


def evaluate(edits, k=0, b=None):
    """(falls, gains, {watched: score}, compile failures)"""
    b = b or base()
    r = os.path.join(SCR, "P%d" % k)
    if not os.path.exists(r):
        make_root(k)
    files = apply_edits(r, edits)
    try:
        units = reached(files)
        digest = {}
        for f in files:
            digest[f] = hashlib.sha1(open(os.path.join(r, f), "rb").read()).hexdigest()[:16]

        def key(u):
            d = deps().get(u, set()) | {commands()[u][1]}
            return u + ":" + ",".join("%s=%s" % (f, digest[f]) for f in files if f in d)
        res = judge_units(r, units, "p%d" % k, key)
    finally:
        restore(r, files)
    fall, gain, watch, bad = [], [], {}, []
    for u in units:
        if res[u] is None:
            bad.append(u)
            continue
        for name, v in res[u].items():
            was = (b.get(u) or {}).get(name)
            if was == 0 and v:
                fall.append("%s(%d)" % (name, v))
            elif was and v == 0:
                gain.append(name)
            if name in WATCH:
                watch[name] = v
    return fall, gain, watch, bad, units


def load_spec(path):
    g = {}
    exec(compile(open(path).read(), path, "exec"), g)
    return g["MOVES"]


def show(label, out, b):
    fall, gain, watch, bad, units = out
    ws = " ".join("%s=%s" % (n.replace("ai_", "").replace("cm_", ""), watch[n]) for n in WATCH if n in watch)
    print("%s: units %d fall %d [%s] gain [%s] %s%s" % (label, len(units), len(fall), " ".join(fall),
          " ".join(gain), ws, (" COMPILE " + " ".join(bad)) if bad else ""), flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="mode", required=True)
    sub.add_parser("base")
    e = sub.add_parser("eval")
    e.add_argument("spec")
    e.add_argument("moves", nargs="*")
    e.add_argument("--probe", type=int, default=1)
    s = sub.add_parser("search")
    s.add_argument("spec")
    s.add_argument("--max", type=int, default=2)
    s.add_argument("--only", help="comma-separated move names to combine")
    s.add_argument("--probe", type=int, default=1)
    a = ap.parse_args()
    b = base()
    if a.mode == "base":
        ws = {n: v for u in b.values() if u for n, v in u.items() if n in WATCH}
        print("base: %d units, %d functions, %d at 0; watched %s" % (len(b), sum(len(u or {}) for u in b.values()),
              sum(1 for u in b.values() if u for v in u.values() if v == 0), ws))
        return
    moves = load_spec(a.spec)
    if a.mode == "eval":
        names = a.moves or list(moves)
        edits = [x for n in moves if n in names for x in moves[n]]
        show("+".join(names), evaluate(edits, a.probe, b), b)
        return
    names = a.only.split(",") if a.only else list(moves)
    for k in range(1, a.max + 1):
        for combo in itertools.combinations(names, k):
            edits = [x for n in moves if n in combo for x in moves[n]]
            show("+".join(combo), evaluate(edits, a.probe, b), b)


if __name__ == "__main__":
    main()
