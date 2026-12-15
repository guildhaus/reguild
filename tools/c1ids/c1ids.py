"""c1ids: the operand orders of one function that hang on optimizer ids, what each needs, and the source changes
that give it (VC6 C2 13.00.9044; the rule: notes/vc6-matching.md, "The hash in a commutative operand's sort key").

    python tools/c1ids/c1ids.py oracle NAME --target tl            # which ids, moved alone, bring the code nearer
    python tools/c1ids/c1ids.py oracle NAME --target tl --greedy   # ... and their best joint assignment
    python tools/c1ids/c1ids.py vn NAME --target tl [--mark 701,775]   # the value-number walk, annotated
    python tools/c1ids/c1ids.py need NAME --target tl --map 701:702,775:777   # the walk's segments and their shifts
    python tools/c1ids/c1ids.py score NAME --target tl [--text FILE] [--map ..]  # one text (and map) against the image
    python tools/c1ids/c1ids.py solve NAME --target tl --map 701:702,.. [--text FILE]  # source edits that give the map

The model (validated against the compiler, see README.md):
  * C2 sorts the operands of a commutative tuple (and the evaluation order of a sub's) by a key whose low 16 bits
    are a structural hash; an optimizer temporary without a defining tuple hashes as (id << 6) & 0xffff, a load
    `[temp + 0]` as 7 + ((id & 3) << 14), any other symbol as ((id & 0x7ff) << 5) ^ (id >> 11).
  * An optimizer temporary's id = 32 * (the id blocks used before the optimizer: C1 temporaries, locals,
    globals) + its rank in the value-number walk (one entry per distinct expression, in IL order). The base is
    a multiple of 32, so id & 3 (and id & 0x1f) is the RANK's residue: only entries added or removed in the walk
    move it; `if (0)` code moves only the base.
  * So a relation between residues is a relation between ranks: between the first entries of two temporaries
    the count of entries, mod 4, and every entry in front of both moves both.

oracle: C2's hash (FUN_1071f7f0, its only callers are the sort-key computations) is hooked in the c2ids proxy
(C2IDS_IDMAP=ID:NEW,..): the sort sees symbol ID as id NEW, nothing else changes. Each candidate (a symbol without
a defining tuple whose hash enters a commutative or sub tuple's key) is moved by +1..+3 (its residue) alone; the
code is compared with the image (instruction keys, relocation fields masked; `diff` = the instructions of the
non-equal stretches, `bytes` = dcp's positional count). --greedy then joins the improving moves.
need: the walk's entries in order, the mapped temporaries' ranks and the shift (mod 4) each segment between them
needs: an edit that adds or removes k entries inside a segment moves every later temporary by k.
solve: source mutants (climb.py's operators and this tool's walk edits) measured by their walk (one proxy compile
each: the mapped temporaries found again by their expression), the ones whose residues equal the wanted ones
scored against the image; the best are written as a `dcp try` file.
"""
import argparse, concurrent.futures, difflib, hashlib, itertools, os, random, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
for d in (TOOLS, os.path.join(TOOLS, "c2dag"), os.path.join(TOOLS, "search"), os.path.join(TOOLS, "tl")):
    sys.path.insert(0, d)
import target, climb, c2ids, c2trace  # noqa: E402
import capstone  # noqa: E402

ROOT = target.ROOT
WORK = os.path.join(ROOT, "build", "c1ids")
JOBS = max(2, (os.cpu_count() or 4) - 2)
BRANCH = re.compile(r"^(j\w+|call|loop\w*)$")


# --- the function and one compile through the proxy ------------------------------------------------------------

class Func:
    def __init__(self, name, tgt, nth=1):
        climb.TARGET = c2trace.TARGET = tgt
        f = climb.load(name, nth)
        self.name, self.tgt, self.f = name, tgt, f
        t = f.text.replace("\r\n", "\n")
        s, e = climb.definition_span(t, name, nth)
        self.pre, self.body, self.post = t[:s], t[s:e], t[e:]
        self.srcdir = os.path.dirname(os.path.join(ROOT, f.path))
        o = f.orig
        while o and o[-1] in (0xcc, 0x90):
            o = o[:-1]
        self.orig = o                                   # the image's function (its room, padding stripped)
        self.okeys = keys_of(self.orig, None)
        self.addr = f.addr


COUNTER = itertools.count()


def compile_text(fn, body, tag, env=None, keys=False, vn=False, keep=False):
    """(code, relocs, proxy output) of fn with `body` as its definition; keep: the files stay (tag.c for Src),
    else the tag is made unique and the files go"""
    c2ids.setup()
    if not keep:
        tag = "t%d_%d" % (os.getpid(), next(COUNTER))
    os.makedirs(WORK, exist_ok=True)
    c = os.path.join(WORK, tag + ".c")
    obj, out = os.path.join(WORK, tag + ".obj"), os.path.join(WORK, tag + ".ids")
    with open(c, "w", encoding="latin-1", newline="\n") as h:
        h.write(fn.pre + body + fn.post)
    for p in (obj, out):
        if os.path.exists(p):
            os.remove(p)
    e = c2trace.env()
    e.update(C2IDS_OUT=out, C2IDS_FUNC=fn.name, C2IDS_LO="0" if keys else "-1", C2IDS_HI="1000000" if keys else "-1")
    if keys:
        e["C2IDS_KEYS"] = "1"
    if vn:
        e["C2IDS_VN"] = "1"
    e.update(env or {})
    r = subprocess.run([os.path.join(c2ids.BIN, "CL.EXE"), "/nologo", "/c"] + c2trace.cflags() +
                       ["/I" + fn.srcdir, "/I" + os.path.join(ROOT, "include"), "/I" + os.path.join(ROOT, "src"),
                        *c2trace.dx(), "/Fo" + obj, c], env=e, cwd=ROOT, capture_output=True, text=True)
    if r.returncode or not os.path.exists(obj):
        return None, None, "\n".join(l for l in r.stdout.splitlines() if "error" in l)[:600]
    code, rel = climb.obj_function(obj, fn.name)
    text = open(out, encoding="latin-1").read() if os.path.exists(out) else ""
    if not keep:
        for p in (c, obj, out):
            try:
                os.remove(p)
            except OSError:
                pass
    return code, rel, text


# --- the comparison with the image -----------------------------------------------------------------------------

_md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
_md.detail = True


def keys_of(code, relocs):
    """one key per instruction: its bytes with relocation fields (ours: the relocs; the image's: a 4-byte field that
    holds an address of the image) and branch displacements masked"""
    out = []
    mask = set()
    for r in relocs or ():
        mask.update(range(r, r + 4))
    for ins in _md.disasm(bytes(code), 0):
        b = bytearray(ins.bytes)
        if BRANCH.match(ins.mnemonic) and ins.op_str and not ins.op_str.startswith(("dword", "e")):
            out.append((ins.mnemonic,))
            continue
        if relocs is not None:
            for i in range(len(b)):
                if ins.address + i in mask:
                    b[i] = 0
        else:
            for off in (ins.disp_offset, ins.imm_offset):
                if off and off + 4 <= len(b):
                    v = int.from_bytes(b[off:off + 4], "little")
                    if 0x400000 <= v < 0x2000000:
                        b[off:off + 4] = b"\0\0\0\0"
            if ins.imm_offset and ins.disp_offset and ins.imm_offset != ins.disp_offset:
                pass
        out.append(bytes(b))
    return out


def score(fn, code, rel):
    """(instruction diff, dcp's positional byte count, size) of a compile against the image"""
    if code is None:
        return None
    code = bytes(code)
    while code and code[-1] in (0xcc, 0x90) and len(code) > len(fn.orig):
        code = code[:-1]
    k = keys_of(code, rel)
    sm = difflib.SequenceMatcher(None, k, fn.okeys, autojunk=False)
    d = sum(max(i2 - i1, j2 - j1) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal")
    mask = set()
    for r in rel:
        mask.update(range(r, r + 4))
    n = min(len(code), len(fn.orig))
    b = sum(1 for i in range(n) if i not in mask and code[i] != fn.orig[i]) + abs(len(code) - len(fn.orig))
    return d, b, len(code)


# --- the proxy's dumps -----------------------------------------------------------------------------------------

SYM = re.compile(r"(\S+) id=(\w+) t=(\w+)(\s*def)?")


def names_of(out):
    """{id: name} of the named symbols in a keys dump"""
    m = {}
    for nm, i, t, d in re.findall(r"\[k\w+ (\S+) id=(\w+) t=(\w+)( d)?\]", out):
        if nm != "#":
            m[int(i, 16)] = nm.lstrip("_")
    for nm, i, t, d in SYM.findall(out):
        if nm.startswith("{"):
            continue
        if nm != "#" and nm.lstrip("_"):
            m.setdefault(int(i, 16), nm.lstrip("_"))
    return m


def candidates(out):
    """{id: (type, count)}: the symbols without a defining tuple whose hash enters a sort key (K lines)"""
    c = {}
    for l in out.split("\n"):
        if not l.lstrip().startswith("K key="):
            continue
        for m in re.finditer(r"# id=(\w+) t=(\w+)(?! def)|_\w+ id=(\w+) t=(\w+)(?! def)", l):
            i, t = (m.group(1), m.group(2)) if m.group(1) else (m.group(3), m.group(4))
            i, t = int(i, 16), int(t, 16)
            n = c.get(i, (t, 0))[1]
            c[i] = (t, n + 1)
    return c


def first_lines(out):
    """{temp id: the first C2 line of a tuple that uses it} in the first dumped phase that has it"""
    first = {}
    for part in out.split("== before ")[1:]:
        body = part.partition("\n")[2]
        seen = {}
        for l in body.split("\n"):
            m = re.match(r"\s+op \w+@(-?\d+) ", l)
            if not m:
                continue
            ln = int(m.group(1))
            for i in re.findall(r"id=(\w+) t=3", l):
                i = int(i, 16)
                if i not in first and i not in seen and ln > 0:
                    seen[i] = ln
        for i, ln in seen.items():
            first.setdefault(i, ln)
    return first


class Walk:
    """the value-number walk of one compile: entries in order, each with its expression as text"""
    def __init__(self, out, names):
        self.rows = []
        for l in out.split("\n"):
            m = re.match(r"VN id=(\w+) op=(\w+) :(.*)$", l)
            if m:
                self.rows.append((int(m.group(1), 16), m.group(2), m.group(3).split()))
        self.ids = {r[0]: k for k, r in enumerate(self.rows)}
        self.base = self.rows[0][0] if self.rows else 0
        self.names = names
        self._sig = {}

    def sig(self, i, depth=0):
        """the expression of entry i as text (operands resolved); the same expression in another compile has the
        same text"""
        if i in self._sig:
            return self._sig[i]
        k = self.ids.get(i)
        if k is None or depth > 30:
            return self.names.get(i, "s%x" % i) if k is None else "?"
        _, op, ops = self.rows[k]
        parts = []
        for o in ops:
            if o.startswith("#"):
                parts.append(o)
                continue
            # the proxy prints `kK:HEXID` (c2ids.c hVn); an id from 0xa00 up starts with a letter, so the id is
            # matched whole first (round 89: `ka5c` was read as the name `a` and id 0x5c)
            m = re.match(r"k(\w+):()([0-9a-f]+)$", o) or re.match(r"k(\w+):([A-Za-z_]\w*?)?([0-9a-f]+)$", o)
            if not m:
                parts.append(o)
                continue
            j = int(m.group(3), 16)
            if j in self.ids:
                parts.append(("*" if m.group(1) in ("5", "6") else "") + self.sig(j, depth + 1))
            else:
                parts.append(m.group(2) or self.names.get(j, "s%x" % j))
        s = "%s(%s)" % (OPS.get(op, op), ",".join(parts))
        self._sig[i] = s
        return s


def tuples(out, phase="27dc5"):
    """[(op, C2 line, [operand texts in their order], [{hash-input id: type} per operand])] of the commutative and sub
    tuples of one dumped phase (the last state the phase printed; 27dc5: the order the code has)"""
    body = None
    for part in out.split("== before ")[1:]:
        head, _, b = part.partition("\n")
        if head.strip() == phase:
            body = b
    rows = []
    for l in (body or "").split("\n"):
        m = re.match(r"\s+op (\w+)@(-?\d+) U:(.*) D:", l)
        if m:
            rows.append([m.group(1), int(m.group(2)), re.findall(r"\[k\w+[^\]]*\]", m.group(3)), []])
        elif l.lstrip().startswith("K key=") and rows:
            ids = {}
            for mm in re.finditer(r"id=(\w+) t=(\w+)(?! def)", l):
                ids[int(mm.group(1), 16)] = int(mm.group(2), 16)
            rows[-1][3].append(ids)
    return [r for r in rows if r[0] in SORTED]


SORTED = {"26e", "26f", "270", "273", "274", "275", "27f", "280"}


def groups(out, cands):
    """the sets of candidates that meet in one tuple's operands (each operand's hash inputs)"""
    gs = set()
    for ph in ("3e0ee", "1ce7b", "27dc5"):
        for op, ln, ops, ks in tuples(out, ph):
            per = [frozenset(i for i in k if i in cands) for k in ks]
            allc = frozenset().union(*per) if per else frozenset()
            if len([x for x in per if x]) >= 2 and 2 <= len(allc) <= 3:
                gs.add(allc)
    return sorted(gs, key=lambda g: sorted(g))


def decisions(fn, body, m, walk, src):
    """the tuples whose operand order the map changes, with the residues their operands' hashes take"""
    _, _, o0 = compile_text(fn, body, "d_%s_0" % fn.name, keys=True)
    _, _, o1 = compile_text(fn, body, "d_%s_1" % fn.name, env_map(m), keys=True)
    print("  phases dumped: %s" % " ".join(p.partition("\n")[0] for p in o0.split("== before ")[1:]))
    shown = set()
    for ph in ("3e0ee", "1ce7b", "27dc5"):
        t0, t1 = tuples(o0, ph), tuples(o1, ph)
        for a, b in zip(t0, t1):
            if a[0] != b[0] or a[1] != b[1] or a[2] == b[2]:
                continue
            def name(opnd, ks):
                i = re.search(r"id=(\w+)", opnd)
                ins = ",".join("%s%x r%d->r%d" % ("" if t == 3 else walk.names.get(k, "s") + "#", k, k & 3,
                                                  m.get(k, k) & 3) for k, t in ks.items() if k in m or t == 3)
                nm = re.match(r"\[k\w+ (_\w+) ", opnd)
                return "%s{%s}" % (nm.group(1)[1:] if nm else i.group(1) if i else opnd.split()[0][1:].rstrip("]"), ins)
            ka = dict(zip(a[2], a[3])) if len(a[3]) == len(a[2]) else {}
            kb = dict(zip(b[2], b[3])) if len(b[3]) == len(b[2]) else {}
            row = "%s @%d: ours %s  ->  wanted %s" % (OPS.get(a[0], a[0]), src.ln(a[1]), " , ".join(
                name(x, ka.get(x, {})) for x in a[2]), " , ".join(name(x, kb.get(x, {})) for x in b[2]))
            key = re.sub(r"\d+_\w+", "", row)
            if row not in shown:
                shown.add(row)
                print("  [%s] %s" % (ph, row))

OPS = {"26e": "add", "26f": "sub", "270": "mul", "276": "div", "24e": "adr", "25e": "ld", "260": "cvt", "273": "and",
       "274": "or", "275": "xor", "27f": "ne", "280": "eq", "281": "ge", "282": "le", "283": "gt", "284": "lt"}


def parse_map(s):
    out = {}
    for p in (s or "").split(","):
        if p.strip():
            a, b = p.split(":")
            a = int(a, 16)
            out[a] = a + int(b[1:], 16) if b.startswith("+") else int(b, 16)
    return out


def env_map(m):
    return {"C2IDS_IDMAP": ",".join("%x:%x" % (a, b) for a, b in sorted(m.items()))} if m else {}


def run_many(jobs, fn):
    with concurrent.futures.ThreadPoolExecutor(JOBS) as ex:
        return list(ex.map(fn, jobs))


# --- commands --------------------------------------------------------------------------------------------------

def body_of(fn, a):
    if getattr(a, "text", None):
        t = open(a.text, encoding="latin-1").read().replace("\r\n", "\n")
        s = climb.definition_span(t, fn.name)
        return t[s[0]:s[1]] if s else t.strip("\n")
    return fn.body


def show(fn, code, rel):
    """the differing stretches, ours against the image's"""
    code = bytes(code)
    ours = list(_md.disasm(code, 0))
    theirs = list(_md.disasm(bytes(fn.orig), 0))
    k1, k2 = keys_of(code, rel), fn.okeys
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, k1, k2, autojunk=False).get_opcodes():
        if op == "equal":
            continue
        print("@ ours +0x%x / image tl:0x%x" % (ours[i1].address if i1 < len(ours) else len(code),
                                                fn.addr + (theirs[j1].address if j1 < len(theirs) else len(fn.orig))))
        for i in range(i1, i2):
            print("  - %s %s" % (ours[i].mnemonic, ours[i].op_str))
        for j in range(j1, j2):
            print("  + %s %s" % (theirs[j].mnemonic, theirs[j].op_str))


def cmd_score(fn, a):
    body = body_of(fn, a)
    code, rel, out = compile_text(fn, body, "score_" + fn.name, env_map(parse_map(a.map)))
    s = score(fn, code, rel)
    if s and a.show:
        show(fn, code, rel)
    print("%s: diff %d instructions, %d bytes (dcp-like), size %d (image %d)" % ((fn.name,) + s + (len(fn.orig),))
          if s else "%s: compile failed %s" % (fn.name, out))


def oracle(fn, body, a):
    code, rel, out = compile_text(fn, body, "o_%s_base" % fn.name, keys=True, vn=True, keep=True)
    if code is None:
        raise SystemExit("the text does not compile through the proxy: " + out)
    base = score(fn, code, rel)
    names = names_of(out)
    walk = Walk(out, names)
    first = first_lines(out)
    src = c2trace.Src(os.path.join(WORK, "o_%s_base.c" % fn.name), fn.name)
    cands = candidates(out)
    if a.lines:                                     # only the candidates that enter a tuple of these file lines
        lo, hi = (int(x) for x in a.lines.split("-")) if "-" in a.lines else (int(a.lines),) * 2
        keep = set()
        for ph in ("3e0ee", "1ce7b", "27dc5"):
            for op, ln, ops, ks in tuples(out, ph):
                if lo <= src.ln(ln) <= hi:
                    for k in ks:
                        keep.update(k)
        cands = {i: v for i, v in cands.items() if i in keep}
    kinds = {3} | ({4, 5, 7} if a.all else set())
    cands = {i: v for i, v in cands.items() if v[0] in kinds}
    print("%s: base diff %d instructions, %d bytes, size %d (image %d); %d candidates" % (
        fn.name, base[0], base[1], base[2], len(fn.orig), len(cands)))
    deltas = [int(x, 0) for x in a.deltas.split(",")] if a.deltas != "wide" else \
        [d for d in range(-0x3e0, 0x400, 0x20) if d] + [d for d in range(-31, 32) if d]
    jobs = [(i, d) for i in sorted(cands) for d in deltas]

    def one(j):
        i, d = j
        code, rel, _ = compile_text(fn, body, "o_%s_%x_%d" % (fn.name, i, d % 1000), env_map({i: i + d}))
        return j, score(fn, code, rel)
    res = run_many(jobs, one)
    good = sorted([(s[0] - base[0], j, s) for j, s in res if s and s[0] < base[0]])
    for g, (i, d), s in good:
        print("  %-6x %+d  diff %d (%+d)  bytes %d  r %d -> %d  %s  first line %s" % (
            i, d, s[0], g, s[1], i & 3, (i + d) & 3, walk.sig(i)[:70] if i in walk.ids else names.get(i, "sym"),
            src.ln(first[i]) if i in first else "-"))
    if not a.greedy:
        return base, good, walk
    cur, best = {}, base
    gs = groups(out, cands) if a.joint else []
    for rnd in range(a.passes):                     # coordinate descent: single moves, then joint moves of the
        opts = [{**cur, i: i + d} for i in sorted(cands) for d in [0] + deltas if cur.get(i, i) != i + d]
        for g in gs:                                # candidates that meet in one tuple
            g = sorted(g)
            for ds in itertools.product([0] + deltas, repeat=len(g)):
                mm = dict(cur)
                for i, d in zip(g, ds):
                    mm[i] = i + d
                if sum(1 for i in g if mm[i] != cur.get(i, i)) >= 2:
                    opts.append(mm)
        rs = run_many(opts, lambda m: (m, score(fn, *compile_text(
            fn, body, "g_%s_%d" % (fn.name, abs(hash(str(sorted(m.items())))) % 999983), env_map(m))[:2])))
        rs = [(s2, m) for m, s2 in rs if s2 and s2[0] < best[0]]
        if not rs:
            break
        rs.sort(key=lambda t: (t[0][0], t[0][1]))
        best, cur = rs[0]
        cur = {k: v for k, v in cur.items() if k != v}
        print("pass %d (%d tries): %s  diff %d  bytes %d" % (rnd + 1, len(opts), ",".join(
            "%x:%x" % kv for kv in sorted(cur.items())), best[0], best[1]))
        sys.stdout.flush()
    print("greedy: %s  diff %d  bytes %d  size %d" % (",".join("%x:%x" % kv for kv in sorted(cur.items())), *best))
    for i in sorted(cur):
        print("  %x (rank %s) -> %x: r %d -> %d  %s" % (i, walk.ids.get(i), cur[i], i & 3, cur[i] & 3, walk.sig(i)[:80]
                                                       if i in walk.ids else names.get(i, "sym")))
    print("the decisions this map changes (tuple, operands in their order: the temporary or symbol, the hash inputs "
          "with their residues ours -> the map's):")
    decisions(fn, body, cur, walk, src)
    return base, good, walk


def cmd_oracle(fn, a):
    if a.map:                                       # only the decisions of a given map
        body = body_of(fn, a)
        _, _, out = compile_text(fn, body, "o_%s_base" % fn.name, keys=True, vn=True, keep=True)
        src = c2trace.Src(os.path.join(WORK, "o_%s_base.c" % fn.name), fn.name)
        decisions(fn, body, parse_map(a.map), Walk(out, names_of(out)), src)
        return
    oracle(fn, body_of(fn, a), a)


def cmd_vn(fn, a):
    code, rel, out = compile_text(fn, body_of(fn, a), "vn_" + fn.name, keys=True, vn=True, keep=True)
    walk = Walk(out, names_of(out))
    first = first_lines(out)
    src = c2trace.Src(os.path.join(WORK, "vn_%s.c" % fn.name), fn.name)
    mark = set(parse_map(",".join("%s:0" % x for x in a.mark.split(","))) if a.mark else ())
    for k, (i, op, ops) in enumerate(walk.rows):
        if a.mark and not any(abs(k - walk.ids.get(m, -99)) <= a.context for m in mark):
            continue
        print("%s %4d id=%x r%d  line %-5s %s" % ("*" if i in mark else " ", k, i, i & 3,
                                                src.ln(first[i]) if i in first else "-", walk.sig(i)[:110]))


def segments(walk, want):
    """[(id, rank, wanted residue, the shift its segment needs)] in rank order"""
    rows = sorted((walk.ids[i], i, w & 3) for i, w in want.items() if i in walk.ids)
    out, acc = [], 0
    for rank, i, w in rows:
        need = (w - (i & 3)) % 4          # the total shift this temporary needs
        out.append((i, rank, w, (need - acc) % 4))
        acc = need
    return out


def allowed(fn, body, m, cands, walk):
    """{candidate: residues that keep the map's score} (each candidate moved alone on top of the map)"""
    code, rel, _ = compile_text(fn, body, "al", env_map(m))
    best = score(fn, code, rel)
    jobs = [(i, d) for i in sorted(cands) for d in (1, 2, 3)]
    res = run_many(jobs, lambda j: (j, score(fn, *compile_text(fn, body, "al", env_map({**m, j[0]: m.get(j[0], j[0]) + j[1]}))[:2])))
    out = {}
    for i in sorted(cands):
        r0 = m.get(i, i) & 3
        ok = {r0}
        for (j, d), s2 in res:
            if j == i and s2 and s2[0] <= best[0]:
                ok.add((m.get(i, i) + d) & 3)
        out[i] = ok
    return best, out


def cmd_need(fn, a):
    body = body_of(fn, a)
    code, rel, out = compile_text(fn, body, "need_" + fn.name, keys=True, vn=True, keep=True)
    walk = Walk(out, names_of(out))
    first = first_lines(out)
    src = c2trace.Src(os.path.join(WORK, "need_%s.c" % fn.name), fn.name)
    m = parse_map(a.map)
    cands = {i: v for i, v in candidates(out).items() if v[0] == 3 and i in walk.ids}
    best, ok = allowed(fn, body, m, cands, walk)
    print("%s: the map scores diff %d bytes %d; each candidate's residues that keep it (the others as mapped):" % (
        fn.name, best[0], best[1]))
    rows = sorted((walk.ids[i], i) for i in ok if len(ok[i]) < 4)
    prev = None
    for rank, i in rows:
        print("  rank %4d id %x r%d: allowed %s  [line %s] %s" % (rank, i, i & 3, "".join(str(x) for x in sorted(ok[i])),
              src.ln(first[i]) if i in first else "-", walk.sig(i)[:90]))
    free = sorted(i for i in ok if len(ok[i]) == 4)
    print("  free (any residue): %s" % " ".join("%x" % i for i in free))
    if a.pairs:                                     # the relations: every pair of constrained ones, 16 residue pairs
        con = [i for _, i in rows]
        jobs = []
        for x, y in itertools.combinations(con, 2):
            for rx in range(4):
                for ry in range(4):
                    mm = dict(m)
                    mm[x] = (m.get(x, x) & ~3) | rx
                    mm[y] = (m.get(y, y) & ~3) | ry
                    jobs.append((x, y, rx, ry, mm))
        res = run_many(jobs, lambda j: (j, score(fn, *compile_text(fn, body, "pr", env_map(j[4]))[:2])))
        tab = {}
        for (x, y, rx, ry, _), s2 in res:
            tab.setdefault((x, y), set())
            if s2 and s2[0] <= best[0]:
                tab[(x, y)].add((rx, ry))
        print("pairs (the others as mapped): the residue pairs (x, y) that keep the score; a pair is shown when it "
              "constrains more than the two single sets do")
        for (x, y), okp in sorted(tab.items()):
            prod = {(u, v) for u in ok[x] for v in ok[y]}
            full = {(u, v) for u in range(4) for v in range(4)}
            if okp != full:
                rel = [n for n, f in (("x>y", lambda u, v: u > v), ("x>=y", lambda u, v: u >= v), ("x<y", lambda u, v: u < v),
                                      ("x<=y", lambda u, v: u <= v), ("x==y", lambda u, v: u == v))
                       if okp == {(u, v) for u, v in full if f(u, v)}]
                print("  x=%x y=%x: %s%s" % (x, y, rel[0] if rel else " ".join("%d%d" % t for t in sorted(okp)),
                                            "" if okp != prod else "  (the single sets)"))
    print("the shifts (mod 4) the walk's segments need, entries added between the constrained temporaries' first "
          "entries (each segment: from the previous constrained rank to this one; the first from the start):")
    shifts = [set()]
    acc = {0}
    prev = None
    for rank, i in rows:
        need = {(r - (i & 3)) % 4 for r in ok[i]}      # total shift this one may take
        seg = {(n - p) % 4 for n in need for p in acc}
        print("  %s .. rank %d (id %x): total shift in %s, this segment %s" % (
            "start" if prev is None else "rank %d" % prev, rank, i, sorted(need), sorted(seg)))
        acc = need
        prev = rank


# --- solve: mutants measured by their walk ---------------------------------------------------------------------

def residues(walk, sigs, mod=4):
    """{sig: id mod `mod`} of the wanted expressions in a walk (None: not there)"""
    by = {}
    for i, _, _ in walk.rows:
        by.setdefault(walk.sig(i), i)
    return {s: (by[s] % mod if s in by else None) for s in sigs}


def parse_rels(s):
    """`670=1,67c>6fe,68b>=68f` -> [(id, op, id or None, value)]"""
    out = []
    for p in s.split(","):
        m = re.match(r"\s*(\w+)\s*(>=|<=|>|<|==|=)\s*(\w+)\s*$", p)
        x, op, y = m.groups()
        if re.match(r"^[0-3]$", y):                # a residue: `6cf<3`
            out.append((int(x, 16), "=" if op == "==" else op, None, int(y)))
        else:
            out.append((int(x, 16), op, int(y, 16), None))
    return out


def rel_ids(rels):
    return {r[0] for r in rels} | {r[2] for r in rels if r[2] is not None}


def rels_ok(rels, ids):
    """the residues (id & 3) of the given ids satisfy every relation"""
    for x, op, y, v in rels:
        a, b = ids[x] & 3, (ids[y] & 3 if y is not None else v)
        if not {"=": a == b, ">": a > b, ">=": a >= b, "<": a < b, "<=": a <= b}[op]:
            return False
    return True


class RelScorer:
    """the residue relations of `need --pairs` as a score for climb.py (--c1ids-rel): the relations' temporaries are
    found again in a mutant's walk by their expressions; misses = the relations it breaks (an expression gone
    counts every relation it is in)"""
    def __init__(self, fn, rels):
        _, _, out = compile_text(fn, fn.body, "rs", keys=True, vn=True)
        w = Walk(out, names_of(out))
        self.fn, self.rels, self.names = fn, parse_rels(rels), w.names
        self.sigs = {i: w.sig(i) for i in rel_ids(self.rels)}

    def misses(self, body):
        _, _, o = compile_text(self.fn, body, "rs", vn=True)
        if not o:
            return None
        w = Walk(o, self.names)
        by = {}
        for i, _, _ in w.rows:
            by.setdefault(w.sig(i), i)
        n = 0
        for r in self.rels:
            ids = [x for x in (r[0], r[2]) if x is not None]
            if any(self.sigs[x] not in by for x in ids) or not rels_ok([r], {x: by[self.sigs[x]] for x in ids}):
                n += 1
        return n


def patch_of(base, m):
    """the line edits that turn base into m: [(i1, i2, new lines)]"""
    sm = difflib.SequenceMatcher(None, base, m, autojunk=False)
    return [(i1, i2, m[j1:j2]) for op, i1, i2, j1, j2 in sm.get_opcodes() if op != "equal"]


def apply_patches(base, ps):
    """base with several patches applied, None when two touch the same lines"""
    edits = []
    for e in sorted((e for p in ps for e in p), key=lambda e: (e[0], e[1], e[2])):
        if not edits or e != edits[-1]:             # the same declaration inserted by two edits: once
            edits.append(e)
    for x, y in zip(edits, edits[1:]):
        if y[0] < x[1] or (y[0] == x[1] == y[1] == x[0]):
            return None
    out, at = [], 0
    for i1, i2, new in edits:
        out += base[at:i1] + new
        at = i2
    return out + base[at:]


def cmd_solve(fn, a):
    """constructive: single mutants measured (their shift of every constrained expression's id, and whether they
    change the code otherwise: compiled again with those ids mapped back), then the combinations of neutral edits
    whose shifts sum to what the constraints need, checked by compiling them against the image"""
    body = body_of(fn, a)
    ranges = {}
    if a.map and "-" in a.map:                      # ID:LO-HI: a window (with --modulus, e.g. 1024)
        for p in a.map.split(","):
            i, r = p.split(":")
            lo, hi = r.split("-")
            ranges[int(i, 16)] = (int(lo, 16), int(hi, 16))
        a.map = ",".join("%x:%x" % (i, lo) for i, (lo, hi) in ranges.items())
    want = parse_map(a.map)
    code, rel, out = compile_text(fn, body, "s_%s_base" % fn.name, keys=True, vn=True)
    base = score(fn, code, rel)
    bcode = bytes(code)
    walk = Walk(out, names_of(out))
    cands = {i: v for i, v in candidates(out).items() if v[0] == 3 and i in walk.ids}
    M = a.modulus
    if M > 4:                                       # a window: the mapped ids mod M (an `if (0)` block sets the rest)
        need = {i: ({x % M for x in range(ranges[i][0], ranges[i][1] + 1)} if i in ranges else {w % M})
                for i, w in want.items()}
        best = score(fn, *compile_text(fn, body, "sm", env_map(want))[:2])
    else:
        best, ok = allowed(fn, body, want, cands, walk)
        need = {i: ok[i] for i in ok if len(ok[i]) < 4}
    if a.rel:                                       # the relations instead of the single sets: their ids constrained
        need = {i: set(range(4)) for i in rel_ids(parse_rels(a.rel))}
    sigs = {i: walk.sig(i) for i in need}
    # the same expression text can head several entries (a pointer reassigned: `p + 4` of two values of p); a
    # constrained temporary is found again as the same occurrence of its text, not the first
    occ = {i: sum(1 for j, _, _ in walk.rows if j < i and walk.sig(j) == sigs[i]) for i in need}
    print("%s: base diff %d bytes %d; the map gives diff %d; constrained (id: allowed mod %d): %s" % (
        fn.name, base[0], base[1], best[0], M, "; ".join("%x %s: %s" % (i, sigs[i][:40], ",".join(map(str, sorted(
            need[i])))) for i in sorted(need, key=lambda i: walk.ids[i]))))
    lines = body.split("\n")
    rng = random.Random(a.seed)
    ops = [o for o in a.ops.split(",") if o in climb.OPS]
    muts, seen = [], {hashlib.md5(body.encode("latin-1", "replace")).hexdigest()}
    gen = climb.mutants(lines, ops, rng, 100000) if not a.edits or a.generated else []
    if a.edits:                                     # hand edits: `label ||| old ||| new` per line (old: once)
        for l in open(a.edits, encoding="latin-1"):
            if "|||" not in l:
                continue
            f = [x.strip() for x in l.rstrip("\n").split("|||")]
            lab, old, new = f[0], f[1].replace("\\n", "\n"), f[2]
            nth = int(f[3]) if len(f) > 3 and f[3] else None
            t = "\n".join(lines)
            if nth is None and t.count(old) != 1 or nth is not None and t.count(old) < nth:
                print("  edit %s: the old text occurs %d times" % (lab, t.count(old)))
                continue
            at = -1
            for _ in range(nth or 1):
                at = t.index(old, at + 1)
            gen.append((lab, (t[:at] + new.replace("\\n", "\n") + t[at + len(old):]).split("\n")))
    for label, m in gen:
        h = hashlib.md5("\n".join(m).encode("latin-1", "replace")).hexdigest()
        if h not in seen:
            seen.add(h)
            muts.append((label, m))
    for label, m in (extra_mutants(lines, a) if not a.edits else []):
        h = hashlib.md5("\n".join(m).encode("latin-1", "replace")).hexdigest()
        if h not in seen:
            seen.add(h)
            muts.append((label, m))

    def meas(x):
        label, m = x
        c1, r1, o = compile_text(fn, "\n".join(m), "s", vn=True)
        if not o or c1 is None:
            return None
        w = Walk(o, walk.names)
        by = {}
        for i, _, _ in w.rows:
            by.setdefault(w.sig(i), []).append(i)
        if any(len(by.get(sigs[i], [])) <= occ[i] for i in need):
            return None
        found = {i: by[sigs[i]][occ[i]] for i in need}
        shift = {i: found[i] - i for i in need}
        back = {found[i]: i for i in need if shift[i]}
        c2 = c1 if not back else compile_text(fn, "\n".join(m), "s", env_map(back))[0]
        return label, m, shift, c2 is not None and bytes(c2) == bcode
    res = [x for x in run_many(muts, meas) if x]
    neutral = [x for x in res if x[3] and any(x[2].values())]
    if a.edits and not a.generated:
        for label, m, shift, neu in res:
            print("  %-20s %s %s" % (label[:20], "neutral" if neu else "CODE   ", " ".join(
                "%+d" % shift[i] for i in sorted(need, key=lambda i: walk.ids[i]))))
        missing = {x[0] for x in muts} - {x[0] for x in res}
        if missing:
            print("  not measured (compile failed or an expression gone): %s" % " ".join(sorted(missing)))
    print("%d mutants: %d measured, %d neutral with a shift (the rest change the code otherwise or shift nothing)" % (
        len(muts), len(res), len(neutral)))
    for label, m, shift, _ in neutral[:a.list]:
        print("  %-28s %s" % (label[:28], " ".join("%+d" % shift[i] for i in sorted(need, key=lambda i: walk.ids[i]))))
    sys.stdout.flush()

    rels = parse_rels(a.rel) if a.rel else None

    def fits(tot):
        if rels is not None:
            return rels_ok(rels, {i: (i + tot.get(i, 0)) for i in need})
        return all(((i + tot[i]) % M) in need[i] for i in need)
    pats = [(x, patch_of(lines, x[1])) for x in neutral]
    combos = []
    zero = {i: 0 for i in need}
    if fits(zero):
        print("the tree already fits")
    for k in range(1, a.depth + 1):
        for cs in itertools.combinations(range(len(pats)), k):
            tot = {i: sum(pats[c][0][2][i] for c in cs) for i in need}
            if fits(tot):
                combos.append(cs)
        if len(combos) >= a.keep:
            break
    print("%d combinations (up to %d edits) whose shifts fit" % (len(combos), a.depth))
    for cs in combos[:20]:
        print("  fits: %s%s" % (" + ".join(pats[c][0][0] for c in cs),
                               "" if apply_patches(lines, [pats[c][1] for c in cs]) is not None else "  (the edits overlap)"))
    texts = []
    for cs in combos:
        t = apply_patches(lines, [pats[c][1] for c in cs])
        if t is not None:
            texts.append((" + ".join(pats[c][0][0] for c in cs), t))
        if len(texts) >= a.keep:
            break
    sc = run_many(texts, lambda x: (x, score(fn, *compile_text(fn, "\n".join(x[1]), "sc")[:2])))
    hits = sorted([(s2, x[0], x[1]) for x, s2 in sc if s2], key=lambda t: t[0])
    for s2, path, _ in hits[:12]:
        print("  diff %d bytes %d size %d  via %s" % (s2 + (path[:300],)))
    if hits:
        p = os.path.join(WORK, fn.name + ".solve.txt")
        with open(p, "w", encoding="latin-1", newline="\n") as h:
            for k, (s2, path, m) in enumerate(hits[:40]):
                h.write("//-- s%d %s\n%s\n" % (k, path[:200].replace("\n", " "), "\n".join(m)))
        print("written: %s (dcp try %s %s %s)" % (p, fn.tgt, fn.name, p))


def extra_mutants(lines, a):
    """this tool's own walk edits: a float literal as double, a cast through double"""
    out = []
    for k, l in enumerate(lines):
        for mm in re.finditer(r"(?<![\w.])(\d+\.\d*)f\b", l):
            out.append(("dbl@%d" % k, lines[:k] + [l[:mm.start()] + mm.group(1) + l[mm.end():]] + lines[k + 1:]))
        for mm in re.finditer(r"\(float\)", l):
            out.append(("viad@%d" % k, lines[:k] + [l[:mm.start()] + "(float)(double)" + l[mm.end():]] + lines[k + 1:]))
        # a float quotient or product cast to float again: one conversion entry more, code-neutral when the
        # operands are floats (round 46: d2_DrawSlider byte by two of them); on ints it is a code change
        for mm in re.finditer(r"(?<![\w.>\]])([A-Za-z_][\w]*(?:(?:->|\.)\w+|\[\w+\])*) ([/*]) "
                              r"([A-Za-z_][\w]*(?:(?:->|\.)\w+|\[\w+\])*|\d+\.\d*f?)(?![\w(\[])", l):
            out.append(("fwrap@%d" % k, lines[:k] + [l[:mm.start()] + "(float)(" + mm.group(0) + ")" + l[mm.end():]]
                        + lines[k + 1:]))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["oracle", "vn", "need", "score", "solve"])
    ap.add_argument("name")
    ap.add_argument("--target", default=target.default(), choices=target.names())
    ap.add_argument("--nth", type=int, default=1, help="the name's nth definition in its unit")
    ap.add_argument("--text", help="a file with the function's whole definition instead of the tree's")
    ap.add_argument("--map", help="ID:NEW or ID:+D (hex), the oracle's id moves")
    ap.add_argument("--deltas", default="1,2,3", help="the moves tried (comma list, or `wide`: every multiple of "
                    "32 within +-0x3e0 and every move within +-31: windows against a symbol's hash)")
    ap.add_argument("--lines", help="oracle: only the candidates of the tuples on these file lines (N or A-B)")
    ap.add_argument("--all", action="store_true", help="oracle: locals and globals too, not only optimizer temps")
    ap.add_argument("--greedy", action="store_true")
    ap.add_argument("--passes", type=int, default=12)
    ap.add_argument("--joint", action="store_true", help="greedy: also joint moves of the candidates that meet in "
                    "one tuple (2 or 3 of them)")
    ap.add_argument("--mark", help="vn: only the rows near these ids (hex)")
    ap.add_argument("--context", type=int, default=3)
    ap.add_argument("--ops", default="swap,move,local,inline,inexpr,commute,compound,paren,init,declin,declout,"
                    "declorder,unsigned,loops,ptr,andor,minmax,chain,assoc,readtwice,ifelse,arms,bracearms")
    ap.add_argument("--rounds", type=int, default=2)
    ap.add_argument("--width", type=int, default=200)
    ap.add_argument("--beam", type=int, default=6)
    ap.add_argument("--keep", type=int, default=24)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--oracle-check", action="store_true")
    ap.add_argument("--rel", help="solve: residue relations instead of the single sets, e.g. 670=1,67c>6fe,70f>68b")
    ap.add_argument("--edits", help="solve: hand edits instead of the generated ones (`label ||| old ||| new` lines)")
    ap.add_argument("--generated", action="store_true", help="solve: climb.py's mutants besides --edits")
    ap.add_argument("--depth", type=int, default=3, help="solve: edits per combination")
    ap.add_argument("--list", type=int, default=60, help="solve: neutral edits printed")
    ap.add_argument("--modulus", type=int, default=4, help="solve: compare ids mod this (32: a window the base "
                    "can be moved to by an `if (0)` block)")
    ap.add_argument("--pairs", action="store_true", help="need: the pairwise relations of the constrained ones")
    ap.add_argument("--show", action="store_true", help="score: the differing stretches")
    a = ap.parse_args()
    fn = Func(a.name, a.target, a.nth)
    {"oracle": cmd_oracle, "vn": cmd_vn, "need": cmd_need, "score": cmd_score, "solve": cmd_solve}[a.cmd](fn, a)


if __name__ == "__main__":
    main()
