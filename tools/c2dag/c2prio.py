"""c2prio.py: register priority, from the probe to the source (C2 13.00.9044, color.c).

A register draft's proof is an internal probe: `C2HACK=#a7:1100` (a candidate's priority raised), `C2SAVQ=297:-1000`
(a piece made unprofitable). This tool turns such a probe into what the SOURCE has to change, and checks it on the
compiler:

    python tools/c2dag/c2prio.py explain NAME [--target tl] CAND [--probe P]
        the priority of the pieces of CAND (a name regex as c2trace's: v10, temp#92b) as the allocator computed
        it: per piece its queue line, then one row per basic block of the pass that made the piece: source
        lines, w (1 << loop depth), P (the candidates referenced in the block, see the model), the piece's
        references with their costs, the term cost * P * w. The savings' remainder against sum(cost * w) is the
        spill stores and reloads the piece holds (each one subtracts its cost * w)
    python tools/c2dag/c2prio.py race NAME [--target tl] --probe 'C2HACK=#a7:1100;C2SAVQ=297:-1000' [--mutate]
                                      [--lines A-B] [--sub 'OLD=>NEW']
        the probe taken apart: each item alone (the hunks of the image it repairs), the piece it moves, the
        WINDOW of the value that gives the same code (measured: the item set to each neighbouring rival's
        priority +-1; a savings item at 1 / 0 / -1) with the rivals at its edges, and the levers of the model:
        what one more reference or one more candidate in each block of the piece adds, and how many of them reach
        the window. --mutate compiles the source edits (climb's operators and c1ids' own, in the source lines
        A-B, default the moved pieces' lines +-3) and ranks them by the probe's hunks they repair. --sub
        rewrites the definition first (a byte function put back to its draft: the tool's validation)
    python tools/c2dag/c2prio.py scan NAME [--target tl] [--deltas=-1500,1500,..] [--from N --to N] [--probe P]
        every queue insert of the function moved alone (C2HACKQ by each delta, C2SAVQ to unprofitable): the
        single decisions that bring the code nearer to the image (frame-masked instruction diff); with --probe P
        every insert is moved on top of P (the queue numbers are those of the probe's compile). hksweep moves
        names and first-pass ids; this moves the pieces of every pass
    python tools/c2dag/c2prio.py try NAME [--target tl] FILE [--watch CAND] [--probe P]
        FILE as dcp try's (sections `//-- label`, each the whole definition): per variant the frame-masked
        diff, the size, the hunks, and the queue lines of the watched pieces (priority, savings, references)
    python tools/c2dag/c2prio.py il NAME [--target tl] FILE --at TEXT [--lines [FROM:]N] [--probe P]
        FILE as try's: per variant the frame-masked diff, the size and the allocator's IL (C2TRACE_IL, its first
        dump) of N source lines (default 3) from the first line of the definition that holds TEXT (FROM: an
        offset to it, `-2:3` the two lines above and the line itself): which
        temporaries the statement's value is built in (a candidate `_v` / `temp#` / `k#` that the allocator
        queues, or a scratch `s3` followed by a store `1 U: s3 D: k2` that it does not). The answer to "does
        this spelling change what the allocator sees at all" before any register is looked at
    python tools/c2dag/c2prio.py why NAME [--target tl] [--probe P] [--mutate] [--lines A-B] [--sub 'OLD=>NEW']
        the probe as a register CHOICE (round 70): the first assignment that the probe turns (X took R, with the
        probe R'), the choice's inputs as the allocator had them (X's available set and preferences, the scores,
        every waiting neighbour with its savings, available set and preferences), and every input that turns it,
        each with the source construct that changes it: a neighbour one register away from "R only" (the holders
        of its other register and where they are defined: IL order inside a block, a loop preheader's init
        order), a neighbour with R only and savings below 1 (its reference and spill terms), a preference (a copy
        or lea base with a holder of the register), the pop order (the priority gap; `race` measures the window).
        --mutate compiles the form edits (below) and climb's / c1ids' edits and ranks them by the image; without
        --probe only that ranking is printed (a draft whose cause is not an allocator decision)

Form edits (`why --mutate`, `race --mutate`; each a decision solved in an earlier round, see the notes):
    ivindex:V    `for (i = 0; ..; i++, V += S)` -> `for (i = 0; ..; i++)` with V read as `V + i * S` (round 70:
                 the induction temporary is made a strength-reduction round later, the preheader's inits swap)
    ivstep:V     the reverse
    ternself:V   `X = V;` -> `X = V ? V : V;` (round 62: a no-code second reference of a memory-homed value)
    tailarms     the statement behind a braced if / else chain copied to the end of every arm (round 64; defarms
                 is the unbraced one)
    namesum:E    a sum `(V + C)` written twice or more -> a local defined once (round 67: an allocated value
                 instead of a scratch pick)

Names: a piece is NAME#N as in c2trace's summary; `#ID` is the allocator's candidate id (C2HACK), `qN` the Nth
queue insert (C2HACKQ / C2SAVQ). Lines are source lines of the unit.

The model is notes/vc6-matching.md, "Register priority: from the probe to the source".
"""
import argparse, concurrent.futures, difflib, itertools, os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
for d in (TOOLS, HERE, os.path.join(TOOLS, "c1ids"), os.path.join(TOOLS, "search")):
    sys.path.insert(0, d)
import target, c2trace, c1ids, mention  # noqa: E402

ROOT = target.ROOT
WORK = os.path.join(ROOT, "build", "c2dag", "prio")
JOBS = max(2, (os.cpu_count() or 4) - 2)
COUNTER = itertools.count()
FRAME = re.compile(r"\[(esp|ebp)( [+-] 0x[0-9a-f]+)?\]")


# --- one compile through the trace proxy -----------------------------------------------------------------------

def compile_trace(fn, body, env=None, prio=False, keep=None):
    """(code, relocs, dag path or None) of fn with `body` as its definition, compiled through the c2trace proxy
    (so C2HACK / C2HACKQ / C2SAVQ / C2AVAILQ in env act). keep: a tag, the files stay (dag, c for Src)"""
    c2trace.TARGET = fn.tgt
    c2trace.setup()
    os.makedirs(WORK, exist_ok=True)
    tag = keep or "t%d_%d" % (os.getpid(), next(COUNTER))
    c, obj, dag = (os.path.join(WORK, tag + x) for x in (".c", ".obj", ".dag"))
    with open(c, "w", encoding="latin-1", newline="\n") as h:
        h.write(fn.pre + body + fn.post)
    for p in (obj, dag):
        if os.path.exists(p):
            os.remove(p)
    e = c2trace.env()
    for k in ("C2HACK", "C2HACKQ", "C2SAVQ", "C2AVAILQ", "C2AVAIL", "C2AVAILN"):
        e.pop(k, None)
    e.update(C2DAG_OUT=dag, C2TRACE_FUNC=fn.name, C2TRACE_NOXJ="1")
    if keep:
        e["C2TRACE_ALLPASS"] = "1"
    else:
        e["C2TRACE_LITE"] = "1"
    if prio:
        e["C2TRACE_PRIO"] = "1"
    e.update(env or {})
    r = subprocess.run([os.path.join(c2trace.BIN, "CL.EXE"), "/nologo", "/c"] + c2trace.cflags() +
                       ["/I" + fn.srcdir, "/I" + os.path.join(ROOT, "include"), "/I" + os.path.join(ROOT, "src"),
                        *c2trace.dx(), "/Fo" + obj, c], env=e, cwd=ROOT, capture_output=True, text=True)
    if r.returncode or not os.path.exists(obj):
        return None, None, "\n".join(l for l in r.stdout.splitlines() if "error" in l)[:600]
    import climb
    code, rel = climb.obj_function(obj, fn.name)
    if not keep:
        for p in (c, obj, dag):
            try:
                os.remove(p)
            except OSError:
                pass
        dag = None
    return code, rel, dag


def fkeys(code, rel):
    """instruction keys with every frame operand ([esp + X], [ebp - X]) masked"""
    ks = c1ids.keys_of(code, rel)
    out = []
    for k, i in zip(ks, c1ids._md.disasm(bytes(code), 0)):
        out.append((i.mnemonic, FRAME.sub("[F]", i.op_str)) if ("esp" in i.op_str or "ebp" in i.op_str) else k)
    return out


def fmasked(fn, code, rel):
    """instructions that differ from the image with the frame offsets masked; ((diff, size), opcodes)"""
    code = mention.strip(fn, code)
    k = fkeys(code, rel)
    if not hasattr(fn, "ofkeys"):
        fn.ofkeys = fkeys(fn.orig, None)
    sm = difflib.SequenceMatcher(None, k, fn.ofkeys, autojunk=False)
    def art(o):
        # keys_of masks an image immediate that looks like an image address (and ecx, 0x1000000: the image's key
        # ends in four zero bytes, ours holds the value): the same instruction
        op, i1, i2, j1, j2 = o
        return op == "replace" and i2 - i1 == j2 - j1 and all(
            isinstance(x, bytes) and isinstance(y, bytes) and len(x) == len(y) > 4 and x[:-4] == y[:-4] and
            y[-4:] == b"\0\0\0\0" for x, y in zip(k[i1:i2], fn.ofkeys[j1:j2]))
    ops = [o for o in sm.get_opcodes() if o[0] != "equal" and not art(o)]
    return sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in ops), len(code), ops


def hunks(fn, code, rel):
    """the differing stretches as image addresses"""
    d, n, ops = fmasked(fn, code, rel)
    th = list(c1ids._md.disasm(bytes(fn.orig), 0))
    return ["%x" % (fn.addr + th[min(j1, len(th) - 1)].address) for op, i1, i2, j1, j2 in ops]


def run_many(jobs, f):
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        return list(ex.map(f, jobs))


def parse_probe(s):
    """'C2HACK=#a7:1100;C2SAVQ=297:-1000' -> env dict"""
    env = {}
    for part in re.split(r"[;\s]+", s.strip()):
        if part:
            k, v = part.split("=", 1)
            env[k] = v
    return env


# --- the trace of one compile ----------------------------------------------------------------------------------

QL = re.compile(r"T QUEUE (\S+) id (\w+) prio (-?\d+) sav (-?\d+) refs (\d+) fl (\S+) tie (\w+)")


class Run:
    """one compile with its trace kept: the queue inserts in order (q numbers from 1), the priority pass"""
    def __init__(self, fn, body, tag, env=None, prio=True):
        self.fn = fn
        self.code, self.rel, self.dag = compile_trace(fn, body, env=env, keep=tag, prio=prio)
        if self.code is None:
            raise SystemExit("compile failed: %s" % self.dag)
        self.diff, self.size, _ = fmasked(fn, self.code, self.rel)
        self.hunks = hunks(fn, self.code, self.rel)
        self.src = c2trace.Src(self.dag[:-4] + ".c", fn.name)
        self.tr = c2trace.Trace(self.dag, fn.name, self.src)
        self.q = []
        for k, p, l in self.tr.events:
            m = QL.match(l) if k == "QUEUE" else None
            if m:
                self.q.append(dict(n=len(self.q) + 1, p=p, raw=m.group(1), id=m.group(2), prio=int(m.group(3)),
                                   sav=int(m.group(4)), refs=int(m.group(5)), tie=int(m.group(7), 16), line=l))

    def span(self, q):
        ls = sorted({self.src.ln(l) for l in q["p"].lines if l >= 0})
        return (ls[0], ls[-1]) if ls else (0, 0)

    def show(self, q):
        p = q["p"]
        return "q%d %s id %s pass %d %s: prio %d sav %d refs %d tie %x -> %s" % (
            q["n"], p.label, q["id"], p.pass_, p.span(self.src), q["prio"], q["sav"], q["refs"], q["tie"],
            p.outcome())

    def passes(self):
        """the priority pass as the proxy prints it (C2TRACE_PRIO): per allocation pass the blocks with their
        references, P, w and the terms of the pass's candidates"""
        L = open(self.dag, encoding="latin-1").read().split("\n")
        end = next(i for i, l in enumerate(L) if l.startswith("allocreg _" + self.fn.name))
        start = max([i for i, l in enumerate(L[:end]) if l.startswith("allocreg ")] + [0])
        out, cur, pend = [], None, []
        for l in L[start + 1:end]:
            if l.startswith("T BLOCKS"):
                cur = {}
                out.append(cur)
                pend = []
                continue
            if cur is None:
                continue
            m = re.match(r" ref (use|def) blk (\d+) line (-?\d+) (\S+) cost (-?\d+)", l)
            if m:
                pend.append((m.group(1), int(m.group(3)), m.group(4), int(m.group(5))))
                continue
            m = re.match(r" ablock (\d+) lines (-?\d+)-(-?\d+)", l)
            if m:
                cur[int(m.group(1))] = dict(lo=int(m.group(2)), hi=int(m.group(3)), refs=pend, P=None, w=None, pri=[])
                pend = []
                continue
            m = re.match(r" P blk (\d+) = (-?\d+) x (\d+)", l)
            if m and int(m.group(1)) in cur:
                cur[int(m.group(1))].update(P=int(m.group(2)), w=int(m.group(3)))
                continue
            m = re.match(r"T PRI (\S+) id (\w+) blk (-?\d+) ([+-]\d+) = (-?\d+)", l)
            if m and int(m.group(3)) in cur:
                cur[int(m.group(3))]["pri"].append((m.group(1), m.group(2), int(m.group(4)), int(m.group(5))))
        return out

    def terms(self, q):
        """the blocks that gave q's piece its priority: (lines, w, P, [(kind, line, cost)], term)"""
        rows = []
        for ps in self.passes():
            for n, b in sorted(ps.items()):
                t = [x for x in b["pri"] if x[0].split("@")[0] == q["p"].raw and x[1] == q["id"]]
                if t:
                    refs = [(k, self.src.ln(ln), c) for k, ln, nm, c in b["refs"] if nm == t[0][0]]
                    rows.append((self.src.ln(b["lo"]), self.src.ln(b["hi"]), b["w"], b["P"], refs, t[0][2],
                                 sorted({nm.split("@")[0] for k, ln, nm, c in b["refs"]})))
            if rows:
                break
        return rows

    def explain(self, q, out=print):
        out(self.show(q))
        rows = self.terms(q)
        if not rows:
            out("    no priority pass of its own in the trace: the priority is the queue's (a split's piece keeps "
                "what its pass gave; a postponed candidate is re-inserted low)")
        cw = 0
        thru = [x for x in rows if not x[4]]
        if thru:
            out("    %d blocks live through, not referenced (each -P * w): %+d in all" % (len(thru), sum(x[5] for x in thru)))
        for lo, hi, w, P, refs, term, names in rows:
            if not refs:
                continue
            c = sum(r[2] for r in refs)
            cw += c * (w or 0)
            out("    lines %d-%d w %s P %s: %s = cost %d -> %+d   (candidates the block references: %s)" % (
                lo, hi, w, P, " ".join("%s@%d:%d" % r for r in refs) or "live through, not referenced", c, term,
                " ".join(names)))
        if rows:
            out("    sum(cost * w) %d, savings %d: %d of spill stores / reloads inside the piece" % (
                cw, q["sav"], cw - q["sav"]))
        return rows


def find(run, rx):
    rx = re.compile(rx)
    return [q for q in run.q if c2trace.matches(rx, q["p"], whole=False)]


def items(probe):
    """the probe's single items: (env var, key, delta)"""
    out = []
    for k, v in parse_probe(probe).items():
        for it in v.split(","):
            key, d = it.rsplit(":", 1)
            out.append((k, key, int(d)))
    return out


def item_q(run, it):
    k, key, d = it
    if k in ("C2HACKQ", "C2SAVQ", "C2AVAILQ"):
        return run.q[int(key) - 1]
    for q in run.q:
        if (key.startswith("#") and q["id"] == key[1:].lower()) or q["p"].raw == key or q["p"].name == key:
            return q
    raise SystemExit("no queue insert for %s" % key)


def result(fn, body, env):
    code, rel, _ = compile_trace(fn, body, env=env)
    if code is None:
        return None
    return fmasked(fn, code, rel)[0], len(mention.strip(fn, code)), tuple(hunks(fn, code, rel))


def lever_mutants(lines, names):
    """the model's own edits for a moved candidate X: a definition `X = E;` behind an unbraced if / else goes into
    both arms (a second definition in another block: + 2 * P * w of that block; the arms' tails cross-jump, the
    code stays; round 46's ai_CreditListWindow)"""
    out = []
    ind = lambda l: len(l) - len(l.lstrip())
    for i, l in enumerate(lines):
        m = re.match(r"(\s*)(\w+) = [^;]*;\s*$", l)
        if not m or m.group(2) not in names:
            continue
        d = ind(l)
        e = next((k for k in range(i - 1, 0, -1) if ind(lines[k]) <= d and lines[k].strip()), None)
        if e is None or lines[e].strip() != "else" or ind(lines[e]) != d:
            continue
        j = next((k for k in range(e - 1, 0, -1) if ind(lines[k]) <= d and lines[k].strip()), None)
        if j is None or not re.match(r"\s*if \(.*\)\s*$", lines[j]) or ind(lines[j]) != d:
            continue
        st = " " * (d + 2) + l.strip()
        out.append(("defarms:%s@%d" % (m.group(2), i), lines[:j] + [lines[j] + " {"] + lines[j + 1:e] + [st] +
                    [" " * d + "} else {"] + lines[e + 1:i] + [st, " " * d + "}"] + lines[i + 1:]))
    return out


def form_mutants(lines, names=None):
    """the form edits of the solved register decisions (the docstring's list); names: restrict ternself to these"""
    out = []
    ind = lambda l: len(l) - len(l.lstrip())

    def block_end(i):
        """the line of the `}` that closes the block opened on line i (same indentation)"""
        d = ind(lines[i])
        return next((k for k in range(i + 1, len(lines)) if lines[k].strip().startswith("}") and ind(lines[k]) == d), None)
    for i, l in enumerate(lines):
        # ivindex / ivstep: a for loop from 0 with a second stepped variable
        m = re.match(r"(\s*)for \((\w+) = 0; ([^;]*); \2\+\+, (\w+) \+= (\w+)\) \{\s*$", l)
        if m:
            e = block_end(i)
            v, st, i_ = m.group(4), m.group(5), m.group(2)
            if e and not any(re.search(r"\b%s\b\s*(=[^=]|\+=|-=|\+\+|--)" % v, x) for x in lines[i + 1:e]) and \
                    any(re.search(r"\b%s\b" % v, x) for x in lines[i + 1:e]):
                body = [re.sub(r"\b%s\b" % v, "%s + %s * %s" % (v, i_, st), x) for x in lines[i + 1:e]]
                out.append(("ivindex:%s@%d" % (v, i), lines[:i] + ["%sfor (%s = 0; %s; %s++) {" % (
                    m.group(1), i_, m.group(3), i_)] + body + lines[e:]))
        m = re.match(r"(\s*)for \((\w+) = 0; ([^;]*); \2\+\+\) \{\s*$", l)
        if m:
            e = block_end(i)
            i_ = m.group(2)
            for v, st in sorted(set(re.findall(r"\b(\w+) \+ %s \* (\w+)\b" % i_, "\n".join(lines[i + 1:e or i + 1])))):
                body = [x.replace("%s + %s * %s" % (v, i_, st), v) for x in lines[i + 1:e]]
                out.append(("ivstep:%s@%d" % (v, i), lines[:i] + ["%sfor (%s = 0; %s; %s++, %s += %s) {" % (
                    m.group(1), i_, m.group(3), i_, v, st)] + body + lines[e:]))
        # ternself: a plain copy of a name into something
        m = re.match(r"(\s*)([^=;]+ = )(\w+);(\s*/\*.*\*/)?\s*$", l)
        if m and not m.group(3)[0].isdigit() and (names is None or m.group(3) in names):
            v = m.group(3)
            out.append(("ternself:%s@%d" % (v, i), lines[:i] + ["%s%s%s ? %s : %s;%s" % (
                m.group(1), m.group(2), v, v, v, m.group(4) or "")] + lines[i + 1:]))
        # tailarms: `} else {` .. `}` S;  ->  S at the end of every arm of the chain
        if re.match(r"\s*[^{};]+;\s*$", l) and i and lines[i - 1].strip() == "}" and ind(lines[i - 1]) == ind(l):
            d, k, heads = ind(l), i - 1, []
            while k > 0:
                k -= 1
                if ind(lines[k]) != d or not lines[k].strip():
                    continue
                if re.match(r"\s*\} else( if \(.*\))? \{\s*$", lines[k]):
                    heads.append(k)
                    continue
                if re.match(r"\s*if \(.*\) \{\s*$", lines[k]) and heads:
                    st = " " * (d + 2) + l.strip()
                    new = list(lines[:i - 1]) + [st, lines[i - 1]] + lines[i + 1:]
                    for h in sorted(heads, reverse=True):
                        new.insert(h, st)
                    out.append(("tailarms@%d" % i, new))
                break
    # namesum: a parenthesised sum written twice or more -> a local, defined behind the operand's own definition
    text = "\n".join(lines)
    for e in sorted(set(re.findall(r"\((\w+ [+-] \d+)\)", text))):
        v = e.split()[0]
        if text.count("(" + e + ")") < 2 or re.search(r"\bm__\b", text):
            continue
        dl = next((k for k, x in enumerate(lines) if re.match(r"\s*%s = [^;]*;\s*$" % v, x) and ind(x) == 2), None)
        dc = next((k for k, x in enumerate(lines) if re.match(r"\s*int [\w, ]+;\s*$", x) and ind(x) == 2), None)
        if dl is None or dc is None or dc > dl:
            continue
        use = next((k for k, x in enumerate(lines) if "(" + e + ")" in x and k > dl), len(lines))
        for at in range(dl + 1, use + 1):   # behind the operand's definition, at every statement up to the first use
            if ind(lines[at - 1]) != 2 or not lines[at - 1].rstrip().endswith(";"):
                continue
            new = [x.replace("(" + e + ")", "m__") for x in lines]
            new[dc] = new[dc].rstrip()[:-1] + ", m__;"
            new.insert(at, "  m__ = %s;" % e)
            out.append(("namesum:%s@%d" % (e.replace(" ", ""), at), new))
    return out


def mutate_rank(a, fn, body, base, wanted, lines, moved):
    """compile the source edits (the model's, the forms', climb's, c1ids') in the source lines and rank them by
    the probe's hunks they repair, then by the frame-masked diff"""
    import climb, random, hashlib
    off = fn.pre.count("\n") + 1
    bl = body.split("\n")
    if a.lines:
        lo, hi = map(int, a.lines.split("-"))
    elif lines:
        lo, hi = min(lines) - 3, max(lines) + 3
    else:
        lo, hi = off, off + len(bl)
    gen = lever_mutants(bl, moved) + form_mutants(bl) + climb.mutants(bl, list(climb.OPS), random.Random(1), 100000) + \
        c1ids.extra_mutants(bl, None)
    muts, seen = [], set()
    for lab, m in gen:
        df = [i for i in range(min(len(m), len(bl))) if m[i] != bl[i]]
        form = lab.split(":")[0].split("@")[0] in ("ivindex", "ivstep", "ternself", "tailarms", "namesum")
        if df and not (lo <= df[0] + off <= hi) and not (form and not a.lines):
            continue
        t = "\n".join(m)
        h = hashlib.md5(t.encode("latin-1", "replace")).hexdigest()
        if h not in seen:
            seen.add(h)
            muts.append((lab, t, df[0] + off if df else 0))
    print("\n%d source edits in lines %d-%d (form edits anywhere)%s" % (
        len(muts), lo, hi, "; the probe repairs %s" % " ".join(sorted(wanted)) if wanted else ""))
    res = run_many(muts, lambda m: result(fn, m[1], None))
    rank = sorted(((len(wanted - set(r[2])), -r[0], m) for m, r in zip(muts, res) if r),
                  key=lambda x: (x[1] != 0, -x[0], -x[1]))
    for fx, nd, m in rank[:a.top]:
        if fx or -nd < base.diff:
            print("  repairs %d of %d, diff %d: %s (line %d): %s" % (fx, len(wanted), -nd, m[0], m[2],
                  next((y.strip() for x, y in zip(bl, m[1].split("\n")) if x != y), "")[:90]))
    if not rank or (rank[0][0] == 0 and -rank[0][1] >= base.diff):
        print("  none repairs a hunk of the probe or lowers the diff")


# --- a probe as a register choice (round 70) -------------------------------------------------------------------

ORDER = ["eax", "ecx", "edx", "esi", "edi", "ebx", "ebp"]   # the choice's tie order (FUN_10709937's table)
CL = re.compile(r"prio (-?\d+) sav (-?\d+) refs (-?\d+) fl \S+ tie (\w+)(?: reg (\w+))? avail\{([^}]*)\} prefs\[([^\]]*)\]")


def choices(run):
    """the register choices of a run in order: the popped piece, its line (prio, sav, avail, prefs), the waiting
    neighbours FUN_10709937 walked (the same fields) and the scores"""
    def fields(l):
        m = CL.search(l)
        return dict(prio=int(m.group(1)), sav=int(m.group(2)), refs=int(m.group(3)), tie=int(m.group(4), 16),
                    reg=m.group(5), avail=m.group(6).split(), prefs={x.split(":")[0]: int(x.split(":")[1]) for x in m.group(7).split()})
    out, cur = [], None
    for k, p, l in run.tr.events:
        if k == "ASSIGN" and p:
            cur = dict(fields(l), p=p, neigh=[], scores={}, reg=None)
        elif k == "neigh" and cur and p:
            cur["neigh"].append(dict(fields(l), p=p))
        elif k == "->" and cur and p is cur["p"]:
            cur["reg"] = fields(l)["reg"]
        elif k == "scores" and cur:
            cur["scores"] = {x.split("=")[0]: int(x.split("=")[1]) for x in l.split("pressure-split")[0].split()[2:]}
            out.append(cur)
            cur = None
    return out


def why_choice(run, c, want, out=print):
    """every input of the choice c (piece X took c['reg']) that would make it take `want` instead, by the model
    of FUN_10709937: score[r] = sum over the waiting neighbours with savings > 0 of (their preference count for r
    when r is in their available set) + 100 * savings for one whose ONLY register is r, minus X's own preference
    for r; the lowest score wins, ties in ORDER"""
    X, got = c["p"], c["reg"]
    src = run.src
    held = {}   # register -> pieces that hold it when X is popped
    for k, p, l in run.tr.events:
        if p is X and k == "ASSIGN":
            break
        if k == "->" and p:
            held.setdefault(p.reg, []).append(p)

    def holders(r, near):
        ls = sorted({src.ln(x) for x in near.lines if x >= 0}) or [0]
        def dist(h):
            hl = sorted({src.ln(x) for x in h.lines if x >= 0}) or [10 ** 6]
            return min(abs(a - b) for a in hl for b in ls)
        hs = sorted(held.get(r, []), key=dist)[:5]
        return "; ".join("%s (pass %d, %s)" % (h.label, h.pass_, h.span(src)) for h in hs) or "none assigned yet"
    need = 1 if ORDER.index(got) < ORDER.index(want) else 0
    gap = c["scores"].get(want, 0) - c["scores"].get(got, 0) + need
    out("  %s (pass %d, %s; prio %d sav %d) took %s where the probe gives %s: avail {%s}, own prefs %s" % (
        X.label, X.pass_, X.span(src), c["prio"], c["sav"], got, want, " ".join(c["avail"]),
        c["prefs"] or "none"))
    out("    scores: %s; %s is before %s in the tie order: score[%s] must rise by %d against score[%s]" % (
        " ".join("%s=%d" % (r, c["scores"].get(r, 0)) for r in ORDER if r in c["avail"]),
        *((got, want) if need else (want, got)), got, max(gap, 0), want))
    out("    waiting neighbours (FUN_10709937 walks these):")
    for n in c["neigh"]:
        out("      %-12s pass %d prio %d sav %d avail {%s} prefs %s  %s" % (
            n["p"].label, n["p"].pass_, n["prio"], n["sav"], " ".join(n["avail"]), n["prefs"] or "-", n["p"].span(src)))
    out("    inputs that turn it (each alone, by the model):")
    k = 0
    for n in c["neigh"]:
        N = n["p"]
        if got in n["avail"] and len(n["avail"]) == 2 and n["sav"] > 0 and 100 * n["sav"] >= gap:
            other = [r for r in n["avail"] if r != got][0]
            k += 1
            out("    %d. AVAIL: %s loses %s (then %s is its only register: +%d on %s). It loses %s when a holder of "
                "%s is DEFINED while %s is live, in the IL's order (not the listing's: the scheduler reorders "
                "afterwards). Holders of %s nearest to it: %s" % (
                    k, N.label, other, got, 100 * n["sav"], got, other, other, N.label, other, holders(other, N)))
            out("       source: the order of two definitions inside one block. A loop preheader holds the hoisted "
                "invariants and the induction temporaries' inits in CREATION order: an induction expression is made "
                "one strength-reduction round per tuple level, so `V + i * S` (three levels) is made after "
                "`A[i]` (two), and a V stepped in the for header (`V += S`: one level) before it (ivindex / "
                "ivstep). Else: statement order, a for-init against its guard, a named local for the later value")
        if n["avail"] == [got] and n["sav"] < 1:
            k += 1
            q = next((x for x in run.q if x["p"] is N), None)
            out("    %d. SAVINGS: %s has %s alone but savings %d: at 1 or more it puts +100 x savings on %s. One "
                "more reference inside the piece (cost 2 x w), or one reload / spill store less" % (
                    k, N.label, got, n["sav"], got))
            if q:
                run.explain(q, out=lambda s: out("       " + s))
            out("       source: a use that leaves no code (`v ? v : v` of a memory-homed value in a store: "
                "ternself; a statement in both arms: tailarms / defarms; a record stride whose multiply reads the "
                "index once more), or the value's first use moved behind the cut that costs the reload")
        if got in n["avail"] and n["sav"] > 0 and len(n["avail"]) > 1:
            k += 1
            out("    %d. PREFERENCE: %s prefers %s (+1 a copy). It gets one from a copy (mov / movsx / movzx tuple) "
                "or a lea base between it and a candidate that already holds %s, or a hard-register copy. Holders "
                "of %s nearest to it: %s" % (k, N.label, got, got, got, holders(got, N)))
    k += 1
    out("    %d. OWN PREFERENCE: %s prefers %s (a copy or lea base with a holder of %s: %s)" % (
        k, X.label, want, want, holders(want, X)))
    for n in c["neigh"]:
        if got in n["avail"] and n["sav"] > 0 and n["prio"] < c["prio"]:
            first = next((r for r in ORDER if r in n["avail"]), None)
            if first == got:
                k += 1
                out("    %d. ORDER: %s popped before %s takes %s itself: its priority %d must reach %d (%d with "
                    "the larger tie key: %x against %x); `race --probe C2HACKQ=..` measures the window, `explain` "
                    "the terms" % (k, n["p"].label, X.label, got, n["prio"], c["prio"] + 1, c["prio"], n["tie"], c["tie"]))


def cmd_why(a, fn, body):
    base = Run(fn, body, "why_base")
    print("%s: base diff %d size %d" % (fn.name, base.diff, base.size))
    wanted, lines, moved = set(), set(), set()
    if a.probe:
        allr = result(fn, body, parse_probe(a.probe))
        print("whole probe: diff %s size %s" % (allr[0], allr[1]))
        cb = choices(base)
        for n, it in enumerate(items(a.probe)):
            kk, key, d = it
            q = item_q(base, it)
            moved.add(q["p"].name)
            pr = Run(fn, body, "why_p%d" % n, env={kk: "%s:%d" % (key, d)})
            fixed = sorted(set(base.hunks) - set(pr.hunks))
            wanted |= set(fixed)
            print("\n%s=%s:%d alone: diff %d, repairs %s" % (kk, key, d, pr.diff, " ".join(fixed) or "nothing alone"))
            print("  the probe's piece: " + base.show(q))
            lo, hi = base.span(q)
            lines |= {lo, hi}
            cp = choices(pr)
            turn = None
            for x, y in zip(cb, cp):
                if x["p"].label != y["p"].label:
                    print("  the first difference is the pop ORDER: %s where the base pops %s (the probe moved a "
                          "priority or a savings; `race` measures its window)" % (y["p"].label, x["p"].label))
                    turn = (x, y)
                    break
                if x["reg"] != y["reg"]:
                    turn = (x, y)
                    break
            if turn is None:
                print("  no choice differs: the probe acts through a split or the profitability test only")
                continue
            x, y = turn
            if x["p"].label == y["p"].label:
                why_choice(base, x, y["reg"])
                ls = [base.src.ln(l) for l in x["p"].lines if l >= 0]
                lines |= {min(ls), max(ls)} if ls else set()
            else:
                # the choice the reordering is for: the first later choice of the same piece with another register
                reg = {c["p"].label: c["reg"] for c in cp}
                for c in cb:
                    if c["p"].label in reg and reg[c["p"].label] != c["reg"]:
                        why_choice(base, c, reg[c["p"].label])
                        break
                else:
                    print("  every piece keeps its register: the probe acts through the order alone (a split or "
                          "the profitability test); `race` for the window, `explain` for the terms")
    if a.mutate:
        mutate_rank(a, fn, body, base, wanted, lines, moved)


def cmd_explain(a, fn, body):
    run = Run(fn, body, "explain", env=parse_probe(a.probe) if a.probe else None)
    print("%s: frame-masked diff %d, size %d" % (fn.name, run.diff, run.size))
    for q in find(run, a.cand):
        run.explain(q)


def cmd_race(a, fn, body):
    base = Run(fn, body, "race_base")
    its = items(a.probe)
    allr = result(fn, body, parse_probe(a.probe))
    print("%s: base diff %d size %d; whole probe diff %s size %s" % (fn.name, base.diff, base.size, allr[0], allr[1]))
    H0 = set(base.hunks)
    lines = set()
    wanted = set()
    moved = set()
    for it in its:
        k, key, d = it
        q = item_q(base, it)
        moved.add(q["p"].name)
        r = result(fn, body, {k: "%s:%d" % (key, d)})
        fixed = sorted(H0 - set(r[2]))
        wanted |= set(fixed)
        print("\n%s=%s:%d alone: diff %d, repairs %s%s" % (k, key, d, r[0], " ".join(fixed) or "nothing alone",
              "" if set(r[2]) <= H0 else "; new " + " ".join(sorted(set(r[2]) - H0))))
        rows = base.explain(q, out=lambda s: print("  " + s))
        lo, hi = base.span(q)
        lines |= {lo, hi}
        if k == "C2SAVQ":
            tests = [(s, s - q["sav"]) for s in (1, 0, -1)]
            res = run_many(tests, lambda t: result(fn, body, {k: "%s:%d" % (key, t[1])}))
            print("  savings window: " + ", ".join("sav %d %s" % (t[0], "= probe" if x == r else "differs")
                                                   for t, x in zip(tests, res)))
            print("  levers: the savings must fall by %d (to 0; unprofitable when below 1, or 0 with more than one "
                  "block). Each reference weighs cost * w: %s. A use less, or a spill store / reload more inside "
                  "the piece (an earlier cut), takes one such term" % (
                      q["sav"], ", ".join("lines %d-%d: %d" % (x[0], x[1], 2 * (x[2] or 0)) for x in rows if x[4]) or "-"))
            continue
        # rivals: the queue inserts whose lines overlap the piece's
        rlo = min([x[0] for x in rows] + [lo])
        rhi = max([x[1] for x in rows] + [hi])
        riv = [x for x in base.q if x is not q and base.span(x)[1] >= rlo and base.span(x)[0] <= rhi]
        ths = sorted({x["prio"] for x in riv})
        new = q["prio"] + d
        a0, a1 = min(q["prio"], new), max(q["prio"], new)
        near = [x for x in ths if x < a0][-4:] + [x for x in ths if a0 <= x <= a1] + [x for x in ths if x > a1][:24]
        vals = sorted({v for t in near for v in (t - 1, t, t + 1)} | {new})
        res = run_many(vals, lambda v: result(fn, body, {k: "%s:%d" % (key, v - q["prio"])}))
        same = [v for v, x in zip(vals, res) if x == r]
        wlo = whi = new
        for v in sorted(same):
            if v <= new and all(y in same for y in vals if v <= y <= new):
                wlo = min(wlo, v)
        for v in sorted(same, reverse=True):
            if v >= new and all(y in same for y in vals if new <= y <= v):
                whi = max(whi, v)
        def at(v):
            return ", ".join("%s (prio %d tie %x)" % (x["p"].label, x["prio"], x["tie"]) for x in riv
                             if abs(x["prio"] - v) <= 1) or "-"
        below = max([v for v in vals if v < wlo] or [None], key=lambda v: v or 0)
        above = min([v for v in vals if v > whi] or [None], key=lambda v: v or 0)
        print("  priority window (measured on the rivals' values +-1): %d .. %d (probe value %d, tie key %x; of two "
              "equal priorities the larger tie key pops first)" % (wlo, whi, new, q["tie"]))
        print("    lower edge %d: %s; %s" % (wlo, at(wlo), "differs at %d" % below if below is not None else "nothing tested below"))
        print("    upper edge %d: %s; %s" % (whi, at(whi), "differs at %d: %s" % (above, at(above)) if above is not None else "nothing tested above"))
        print("  levers (the piece's own blocks; needed: %+d .. %+d):" % (wlo - q["prio"], whi - q["prio"]))
        ownr = sorted([x for x in rows if x[4]], key=lambda x: -(x[3] or 0) * (x[2] or 0))
        if len(ownr) > 4:
            print("    (%d blocks hold references; the four with the largest P * w)" % len(ownr))
        for blo, bhi, w, P, refs, term, names in ownr[:4]:
            c = sum(x[2] for x in refs)
            for what, inc in (("one more reference (cost 2)", 2 * (P or 0) * (w or 0)),
                              ("one more candidate referenced in the block (P + 1)", c * (w or 0))):
                if inc > 0:
                    ks = [n for n in range(1, 40) if wlo <= q["prio"] + n * inc <= whi]
                    print("    lines %d-%d: %s adds %d: %s" % (blo, bhi, what, inc,
                          "reaches the window with %s" % ", ".join(map(str, ks[:6])) if ks else "no count reaches it"))
        own = [x for x in rows if x[4]]
        if len(own) == 1 and len(rows) == 1 and own[0][3]:
            w = rows[0][2]
            hits = [(c, P) for c in range(2, 41, 2) for P in range(1, 33) if wlo <= c * P * w <= whi and
                    abs(P - rows[0][3]) <= 4]
            print("    one block, w %d: cost x P in the window: %s" % (w, " ".join("%dx%d" % h for h in hits[:24])))
        print("    or the rivals below it lowered, or made LATER than this piece's assignment (a rival that is a "
              "split's piece exists only after the cut that made it)")
    if a.mutate:
        mutate_rank(a, fn, body, base, wanted, lines, moved)


def cmd_scan(a, fn, body):
    penv = parse_probe(a.probe) if a.probe else {}  # a base probe every insert is moved on top of

    def withp(k, v):
        e = dict(penv)
        e[k] = e[k] + "," + v if k in e else v
        return e
    base = Run(fn, body, "scan_base", env=penv or None, prio=False)
    print("%s: base diff %d size %d, %d queue inserts%s" % (fn.name, base.diff, base.size, len(base.q),
                                                          " (on the probe %s)" % a.probe if a.probe else ""))
    deltas = [int(x) for x in a.deltas.split(",")]
    qs = [q for q in base.q if a.from_ <= q["n"] <= (a.to or len(base.q))]
    jobs = [(q, "C2HACKQ", d) for q in qs for d in deltas] + [(q, "C2SAVQ", -q["sav"] - 1000) for q in qs]
    res = run_many(jobs, lambda j: result(fn, body, withp(j[1], "%d:%d" % (j[0]["n"], j[2]))))
    H0 = set(base.hunks)
    good = sorted(((r[0], j) for j, r in zip(jobs, res) if r and (r[0] < base.diff or (H0 - set(r[2]) and r[0] <= base.diff))),
                  key=lambda x: x[0])
    for d, (q, k, dl) in good[:a.top]:
        print("  diff %d: %s=%d:%d   %s" % (d, k, q["n"], dl, base.show(q)))
    if not good:
        print("  no single queue insert brings the code nearer")


def cmd_try(a, fn, body):
    secs = re.split(r"^//-- *(.*)$", open(a.file, encoding="latin-1").read(), flags=re.M)
    vs = [("current", body)] + [(secs[i].strip(), secs[i + 1].strip("\n") + "\n") for i in range(1, len(secs) - 1, 2)]
    env = parse_probe(a.probe) if a.probe else None
    for n, (lab, t) in enumerate(vs):
        try:
            run = Run(fn, t, "try%d" % n, env=env, prio=bool(a.watch))
        except SystemExit as e:
            print("%d %s: %s" % (n, lab, e))
            continue
        print("%d %s: diff %d size %d hunks %s" % (n, lab, run.diff, run.size, " ".join(run.hunks[:12])))
        for q in (find(run, a.watch) if a.watch else []):
            if not a.lines or (run.span(q)[1] >= int(a.lines.split("-")[0]) and run.span(q)[0] <= int(a.lines.split("-")[1])):
                print("    " + run.show(q))


def cmd_il(a, fn, body):
    secs = re.split(r"^//-- *(.*)$", open(a.file, encoding="latin-1").read(), flags=re.M)
    vs = [("current", body)] + [(secs[i].strip(), secs[i + 1].strip("\n") + "\n") for i in range(1, len(secs) - 1, 2)]
    env = dict(parse_probe(a.probe) if a.probe else {})
    env["C2TRACE_IL"] = "1"
    first, count = ([int(v) for v in a.lines.split(":")] if ":" in a.lines else [0, int(a.lines)]) if a.lines else [0, 3]

    def one(x):
        n, (lab, t) = x
        code, rel, dag = compile_trace(fn, t, env=env, keep="il%d" % n)
        if code is None:
            return "%d %s: does not compile" % (n, lab)
        d, size, _ = fmasked(fn, code, rel)
        lines = t.split("\n")
        heads = [i for i, l in enumerate(lines) if re.match(r"\w.*\b%s\s*\(" % re.escape(fn.name), l)]
        at = [i for i, l in enumerate(lines) if a.at in l and (not heads or i > heads[-1])]
        if not heads or not at:
            return "%d %s: diff %d size %d (--at text not in the definition)" % (n, lab, d, size)
        lo = at[0] - heads[-1] + 1 + first
        out, seen = ["%d %s: diff %d size %d" % (n, lab, d, size)], set()
        for l in open(dag, encoding="latin-1"):
            m = re.match(r"T +IL (\w+)@(\d+) \S+ (.*)", l)
            if not m or not lo <= int(m.group(2)) < lo + count:
                continue
            row = re.sub(r"@\w+", "", re.sub(r"\[[^\]]*\]", "", m.group(3))).strip()
            key = (m.group(1), int(m.group(2)), row)
            if key in seen:
                break
            seen.add(key)
            out.append("    %s@%+d %s" % (m.group(1), int(m.group(2)) - lo + first, row))
        return "\n".join(out)

    for r in run_many(list(enumerate(vs)), one):
        print(r, flush=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["explain", "il", "race", "scan", "try", "why"])
    ap.add_argument("name")
    ap.add_argument("arg", nargs="?", help="explain: CAND; try / il: FILE")
    ap.add_argument("--target", default=target.default(), choices=target.names())
    ap.add_argument("--probe")
    ap.add_argument("--mutate", action="store_true")
    ap.add_argument("--lines")
    ap.add_argument("--sub", action="append", default=[], help="OLD=>NEW on the definition before anything else (\\n: a line break)")
    ap.add_argument("--watch")
    ap.add_argument("--at", help="il: text of the first source line whose IL is shown")
    ap.add_argument("--deltas", default="-100000,-1500,-500,500,1500,100000")
    ap.add_argument("--from", dest="from_", type=int, default=1)
    ap.add_argument("--to", type=int)
    ap.add_argument("--top", type=int, default=25)
    a = ap.parse_args()
    fn = c1ids.Func(a.name, a.target)
    body = fn.body
    for s in a.sub:
        old, new = (x.replace("\\n", "\n") for x in s.split("=>", 1))
        if old not in body:
            raise SystemExit("--sub: %r is not in the definition" % old)
        body = body.replace(old, new)
    if a.cmd == "explain":
        a.cand = a.arg
        cmd_explain(a, fn, body)
    elif a.cmd == "race":
        cmd_race(a, fn, body)
    elif a.cmd == "scan":
        cmd_scan(a, fn, body)
    elif a.cmd == "why":
        cmd_why(a, fn, body)
    elif a.cmd == "il":
        if not a.at or not a.arg:
            raise SystemExit("il: FILE and --at TEXT")
        a.file = a.arg
        cmd_il(a, fn, body)
    else:
        a.file = a.arg
        cmd_try(a, fn, body)


if __name__ == "__main__":
    main()
