"""tl_pair: places the callees and data of drafts in addrs/tl.txt by pairing dcp's differing relocated fields.

    python tools/tl/tl_pair.py [--write] [--all | NAME ...] [--max-diff N] [-v]

A draft whose only differences are relocated fields that name the original's side by the nearest item
(`field +0xNN: ours X | the original's Y+0xK`) refers to something addrs/tl.txt has no entry for: our symbol X is
at the original's address Y+0xK (less X's own offset when ours is `X+0xM`). For every draft (`dcp list tl --state
draft`: the library units by default; --all every draft whose `differing` is at most --max-diff; or the names
given), each such field votes for (X, address). X is accepted at an address when

- every vote for X names that address and no other X votes for it,
- neither X nor the address is in the table, and the address is not inside an entry (by our extent of that entry),
- X's bytes (its object's or archive member's section from X to its next symbol, every relocated field a wildcard)
  equal the original's at the address; for data the same over the data's initialised bytes.

Ours as a raw address (a label our map does not name, e.g. an `__ehhandler$` funclet of a library member) is named
by the object symbol at that address (the member's section placed by our map), when that symbol is unique among
the link's objects.

--write merges the accepted ones into addrs/tl.txt (address order). Run dcp afterwards: new entries make more
fields resolvable, so run it again until it finds nothing. Needs dcp (the Zig dcp) on PATH and a built TL.
"""
import argparse, bisect, collections, os, re, struct, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
from tl_addrs import LITERAL, anchor, find_all, ARCHIVES, BUILD, GAME, MSS32LIB, ROOT, load_table, matches_at, pattern, table_names

LIB_UNITS_RE = re.compile(r"^(cd3dx|createmesh|jmemmgr|dxguid|d3dx8core|nlsdata|_file|cpudetect)")
FIELD = re.compile(r"^\s*field \+0x([0-9a-f]+): ours (\S+) \| the original's (\S+)\s*$")
TABLE = os.path.join(ROOT, "addrs", "tl.txt")


def dcp(*args):
    r = subprocess.run(["dcp"] + list(args), cwd=ROOT, capture_output=True, text=True, encoding="latin1")
    return r.stdout


def split_ref(s):
    """`name+0xK` -> (name, K); `0xADDR` -> (None, ADDR); `name` -> (name, 0)"""
    if re.match(r"^0x[0-9a-f]+$", s):
        return None, int(s, 16)
    m = re.match(r"^(.*)\+0x([0-9a-f]+)$", s)
    if m:
        return m.group(1), int(m.group(2), 16)
    return s, 0


class Link:
    """our TL link: its map, the objects and members it loaded, every symbol's section bytes"""

    def __init__(self):
        self.map = coff.read_map(os.path.join(BUILD, "GildeGold_TL.map"))
        self.tname = table_names(self.map)
        self.by_table = collections.defaultdict(list)    # table name -> [(va, decorated, obj, is_func)]
        for n, va, f, obj, static in self.map:
            self.by_table[self.tname[(n, obj)]].append((va, n, obj, f))
        self.objs = {}
        self.archives = {}
        self.src = {}
        for root, _d, files in os.walk(os.path.join(BUILD, "CMakeFiles", "tl.dir")):
            for fn in files:
                if fn.endswith(".obj"):
                    self.src[fn.lower()] = os.path.join(root, fn)
        # the sections of our objects placed by the map: (our va of the section start, obj, section)
        self.placed = []
        for obj in sorted({o for _n, _v, _f, o, _s in self.map}):
            o = self.obj(obj)
            if o is None:
                continue
            for sym in o.symbols:
                if not sym or sym[2] <= 0 or sym[4] not in (2, 3, 6):
                    continue
                hit = [va for va, n, ob, f in self.by_table.get(self.tname.get((sym[0], obj), coff.undecorate(sym[0])), [])
                       if ob == obj and n == sym[0]]
                if hit:
                    s = o.sections[sym[2] - 1]
                    self.placed.append((hit[0] - sym[1], obj, s))
        uniq = {}
        for va, obj, s in self.placed:
            uniq.setdefault((va, obj, s.index), (va, obj, s))
        self.placed = sorted(uniq.values(), key=lambda x: x[0])
        self.placed_va = [x[0] for x in self.placed]

    def map_extent(self, tname):
        """a name's extent in our link by the map: to the next symbol"""
        ent = self.by_table.get(tname)
        if not ent:
            return None
        if not hasattr(self, "_vas"):
            self._vas = sorted({va for _n, va, _f, _o, _s in self.map})
        va = ent[0][0]
        i = bisect.bisect_right(self._vas, va)
        return self._vas[i] - va if i < len(self._vas) else None

    def obj(self, obj):
        if obj in self.objs:
            return self.objs[obj]
        o = None
        try:
            if obj.endswith(".c.obj") and ":" not in obj:
                p = self.src.get(obj.lower())
                o = coff.Obj(open(p, "rb").read()) if p else None
            elif obj.startswith("mss32:"):
                o = coff.Obj(open(MSS32LIB, "rb").read())
            elif ":" in obj and obj.split(":", 1)[0] in ARCHIVES:
                lib, base = obj.split(":", 1)
                if lib not in self.archives:
                    self.archives[lib] = {}
                    for mname, body in coff.members(ARCHIVES[lib]):
                        if not coff.is_short_import(body):
                            self.archives[lib].setdefault(mname.replace("/", "\\").split("\\")[-1].lower(), body)
                body = self.archives[lib].get(base.lower())
                o = coff.Obj(body) if body else None
        except (ValueError, OSError):
            o = None
        self.objs[obj] = o
        return o

    def entry(self, tname):
        """the map's entries of a table name; `unit:name` picks the member or object of that stem"""
        ent = self.by_table.get(tname)
        if ent is None and ":" in tname:
            unit, n = tname.split(":", 1)
            ent = [e for e in self.by_table.get(n, [])
                   if e[2].split(":", 1)[-1].rsplit(".", 1)[0].lower() == unit.lower()
                   or e[2].lower() == unit.lower() + ".c.obj"] or None
        return ent

    def symbol(self, tname):
        """(obj, Obj, section, offset, extent, wild-pattern) of a table name, or None"""
        ent = self.entry(tname)
        if not ent or len({(e[1], e[2]) for e in ent}) != 1:
            return None
        va, dec, objname, f = ent[0]
        o = self.obj(objname)
        if o is None:
            return None
        cand = [s for s in o.symbols if s and s[0] == dec and s[2] > 0]
        if len(cand) != 1:
            return None
        _n, off, secnum, _t, _c = cand[0]
        sec = o.sections[secnum - 1]
        nxt = sorted({s[1] for s in o.symbols if s and s[2] == secnum and s[1] > off and s[4] in (2, 3, 6)
                      and s[0] != sec.name})
        end = nxt[0] if nxt else sec.size
        data, wild = pattern(sec)
        return objname, o, sec, off, end, data[off:end], wild[off:end]

    def label_at(self, va):
        """the object symbol at our address VA (a label the map leaves out): its table name, or None"""
        i = bisect.bisect_right(self.placed_va, va) - 1
        names = set()
        for j in range(max(0, i - 64), min(len(self.placed), i + 64)):
            base, obj, s = self.placed[j]
            if not (base <= va < base + s.size):
                continue
            o = self.obj(obj)
            for sym in o.symbols:
                if sym and sym[2] == s.index and base + sym[1] == va and sym[0] != s.name and sym[4] in (2, 3, 6):
                    names.add(sym[0])
        if len(names) != 1:
            return None
        n = names.pop()
        # unique among the link's objects (a static label of one member)
        return coff.undecorate(n) if not n.startswith("?") else n


LIB_START = 0x005ce000   # the original's library code (d3dx8, then LIBCMT) starts after the sources' last function


GUID = re.compile(r"^(IID|GUID|CLSID|LIBID)_")


def data_pattern(link, tname, va, ours):
    """(bytes, wildcards) of a library datum: its member's section (relocations wildcarded) from the symbol to the
    next one, or a GUID's 16 bytes from our image (dxguid, uuid, strmiids: archives tl_addrs does not read); None
    for uninitialised data or fewer than 8 fixed nonzero bytes"""
    s = link.symbol(tname)
    if s is not None:
        _objname, _o, sec, off, end, data, wild = s
        if sec.chars & coff.IMAGE_SCN_CNT_CODE or not sec.data.strip(b"\0"):
            return None
    elif GUID.match(tname):
        data, wild = ours.read(va, 16), b"\0" * 16
    else:
        return None
    if sum(1 for b, w in zip(data, wild) if not w and b) < 8:
        return None
    return bytes(data), bytes(wild)


def search(link, table, accepted, text, tva, verbose, tl_img=None):
    """library functions of our link without an entry (and no other name at their address in the table: an /OPT:ICF
    alias stays out) whose bytes, every relocated field a wildcard, are found exactly once in the original's library
    code, in a gap of the table (neither at an entry's address nor inside one, by our extent, nor overlapping the next
    one); at least 12 bytes no relocation covers, and not the only name of several at their address in our link"""
    rows = sorted(table + accepted)
    starts = [r[0] for r in rows]
    names = {n for _a, n in rows}
    va_named = collections.defaultdict(list)
    for tname, ents in link.by_table.items():
        for va, _dec, _obj, _f in ents:
            va_named[va].append(tname)
    out = []
    ours = coff.Image(os.path.join(BUILD, "GildeGold_TL.exe"))
    datasecs = []
    for nm in (".rdata", ".data"):
        datasecs.append((nm, tl_img.bytes_of(nm)))

    def gap_ok(h, size_, tname):
        i = bisect.bisect_right(starts, h) - 1
        if i >= 0:
            prev = rows[i][1]
            ps = link.symbol(prev)
            size = ps[4] - ps[3] if ps else link.map_extent(prev)
            if starts[i] == h or (size and h < starts[i] + size):
                if verbose:
                    print("  search %s: 0x%08x inside %s" % (tname, h, prev))
                return False
        if i + 1 < len(starts) and starts[i + 1] < h + size_:
            if verbose:
                print("  search %s: 0x%08x overlaps %s" % (tname, h, rows[i + 1][1]))
            return False
        return True
    for tname, ents in sorted(link.by_table.items()):
        if tname in names or len(ents) != 1:
            continue
        va, _dec, obj, f = ents[0]
        if ":" not in obj or obj.lower().endswith(".dll"):
            continue
        if not f:
            if any(n in names for n in va_named[va]) or len(set(va_named[va])) > 1:
                continue
            d = data_pattern(link, tname, va, ours)
            if d is None:
                continue
            data, wild = d
            if anchor(data, wild) is None:
                continue
            # in the original's section of the same name as ours (.rdata or .data)
            sname = next((n_ for n_, sva_, vsz, _r, _rs in ours.sections if sva_ <= va < sva_ + vsz), None)
            hits = []
            for nm, (sva, sdata) in datasecs:
                if nm == sname:
                    hits += find_all(sdata, sva, data, wild, 4, limit=4)
            if len(hits) > 1 and tname.startswith("??_C@"):
                # several: the one where a string starts (a 0 before it), not another string's tail
                hits = [h for nm, (sva, sdata) in datasecs if nm == sname for h in hits
                        if sva <= h < sva + len(sdata) and (h == sva or sdata[h - sva - 1] == 0)]
            if len(hits) != 1:
                if verbose:
                    print("  search %s: %d hits (data)" % (tname, len(hits)))
                continue
            h = hits[0]
            if not gap_ok(h, len(data), tname):
                continue
            out.append((h, tname))
            bisect.insort(starts, h)
            rows.insert(bisect.bisect_left([r[0] for r in rows], h), (h, tname))
            names.add(tname)
            continue
        group = sorted(set(va_named[va]))
        if any(n in names for n in group) or tname != group[0]:
            continue   # an /OPT:ICF fold of ours with a name in the table, or handled with the group's first name
        s = next((x for x in (link.symbol(n) for n in group) if x is not None), None)
        if s is None:
            continue
        _objname, _o, sec, off, end, data, wild = s
        fixed = sum(1 for w in wild if not w)
        if not sec.chars & coff.IMAGE_SCN_CNT_CODE or fixed < 2 or len(data) < 3:
            continue
        lo = LIB_START - tva
        hits = [lo + tva + h - tva for h in find_all(text[lo:], tva, data, wild, 1, limit=4096)] if fixed >= 6 \
            else [tva + lo + k for k in range(len(text) - lo - len(data)) if matches_at(text, lo + k, data, wild)]
        by_addr = dict((n, ad) for ad, n in rows)

        def neighbours(h):
            """the entries this hit abuts: the one ending at h, the one starting at its end"""
            out_ = []
            j_ = bisect.bisect_right(starts, h) - 1
            if j_ >= 0 and starts[j_] < h:
                ps = link.symbol(rows[j_][1])
                if ps and starts[j_] + ps[4] - ps[3] == h:
                    out_.append(rows[j_][1])
            if j_ + 1 < len(starts) and starts[j_ + 1] == h + len(data):
                out_.append(rows[j_ + 1][1])
            return out_

        def fields(h):
            ok = bad = 0
            for roff, typ, si in sec.relocs:
                if not off <= roff < end or typ not in (coff.REL_DIR32, coff.REL_REL32):
                    continue
                tn = coff.undecorate(_o.sym_name(si) or "")
                if tn not in by_addr:
                    continue
                add = struct.unpack_from("<i", sec.data, roff)[0]
                f = h + roff - off
                got = struct.unpack_from("<I", text, f - tva)[0]
                want = by_addr[tn] + add if typ == coff.REL_DIR32 else by_addr[tn] + add - (f + 4)
                ok, bad = (ok + 1, bad) if got == want & 0xffffffff else (ok, bad + 1)
            return ok, bad
        cand = []
        for h in hits:
            i_ = bisect.bisect_right(starts, h) - 1
            if i_ >= 0 and starts[i_] == h:
                continue
            ok, bad = fields(h)
            if bad:
                continue
            cand.append((h, ok, neighbours(h)))
        if fixed >= 12 and len(cand) == 1:
            pick = cand
        else:
            # several (or few fixed bytes): the hit that abuts an entry (d3dx8's COMDATs are packed), with the
            # most relocated fields agreeing; under 6 fixed bytes one such field at least
            pick = [c for c in cand if c[2] and (fixed >= 6 or c[1])]
            if len(pick) > 1:
                top = max(c[1] for c in pick)
                pick = [c for c in pick if c[1] == top]
        if len(pick) != 1:
            if verbose:
                print("  search %s: %d hits, %d candidates" % (tname, len(hits), len(pick)))
            continue
        h, _ok, nb = pick[0]
        name = tname
        if len(group) > 1:
            # an /OPT:ICF fold of ours: the name of the member the abutting entries come from
            objs = {e[2] for n in nb for e in link.by_table.get(n, [])}
            sel = [n for n in group if link.by_table[n][0][2] in objs]
            if len(sel) != 1:
                if verbose:
                    print("  search %s: fold of %d names, none (or several) of the neighbours' member" % (tname, len(group)))
                continue
            name = sel[0]
        if not gap_ok(h, len(data), name):
            continue
        out.append((h, name))
        bisect.insort(starts, h)
        rows.insert(bisect.bisect_left([r[0] for r in rows], h), (h, name))
        names.add(name)
    return out


def siblings(link, table, accepted, tl, verbose):
    """library symbols without an entry that share a member's (non-COMDAT) section with a symbol that has one: the
    section is one contribution, so the symbol is at the placed one's address plus the difference of their offsets.
    Every placed symbol of the section must agree; the bytes (relocations wildcarded) are checked for initialised
    data and code, and the address must fall in a gap of the table."""
    rows = sorted(table + accepted)
    by_name = {n: a_ for a_, n in rows}
    starts = [r[0] for r in rows]
    out = []
    for tname, ents in sorted(link.by_table.items()):
        if tname in by_name or len(ents) != 1:
            continue
        va, dec, obj, f = ents[0]
        if ":" not in obj or obj.lower().endswith(".dll"):
            continue
        s = link.symbol(tname)
        if s is None:
            continue
        objname, o, sec, off, end, data, wild = s
        if sec.chars & coff.IMAGE_SCN_LNK_COMDAT:
            continue
        unit = objname.split(":", 1)[1].rsplit(".", 1)[0]
        guesses = set()
        for sym in o.symbols:
            if not sym or sym[2] != sec.index or sym[0] == sec.name or sym[0] == dec or sym[4] not in (2, 3, 6):
                continue
            n = coff.undecorate(sym[0])
            for cand in (n, unit + ":" + n):
                if cand in by_name and link.entry(cand) and any(e[2] == objname for e in link.entry(cand)):
                    guesses.add(by_name[cand] + off - sym[1])
        if len(guesses) != 1:
            if verbose and guesses:
                print("  siblings %s: %d addresses" % (tname, len(guesses)))
            continue
        h = guesses.pop()
        try:
            theirs = tl.read(h, len(data))
        except ValueError:
            continue
        if sec.data.strip(b"\0") and not all(w or p_ == q for p_, q, w in zip(data, theirs, wild)):
            if verbose:
                print("  siblings %s: bytes differ at 0x%08x" % (tname, h))
            continue
        i = bisect.bisect_right(starts, h) - 1
        if i >= 0 and (starts[i] == h or h < starts[i] + (link.map_extent(rows[i][1]) or 0)
                       and link.entry(rows[i][1]) and link.entry(rows[i][1])[0][2] != objname):
            if verbose:
                print("  siblings %s: 0x%08x taken by %s" % (tname, h, rows[i][1]))
            continue
        out.append((h, tname))
        bisect.insort(starts, h)
        rows.insert(bisect.bisect_left([r[0] for r in rows], h), (h, tname))
        by_name[tname] = h
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("names", nargs="*")
    ap.add_argument("--all", action="store_true", help="every draft with at most --max-diff differing bytes")
    ap.add_argument("--max-diff", type=int, default=64)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--search", action="store_true",
                    help="also place library functions without an entry found once by their bytes (see search)")
    ap.add_argument("--siblings", action="store_true",
                    help="also place library symbols by a placed symbol of the same member section (see siblings)")
    ap.add_argument("--fields", action="store_true",
                    help="also let the DIR32 fields of library code with entries vote for their targets")
    ap.add_argument("-v", action="store_true")
    a = ap.parse_args()

    table = load_table(TABLE)
    by_name = {n: addr for addr, n in table}
    starts = sorted(by_name.values())
    addr_names = {addr: n for addr, n in table}
    link = Link()
    tl = coff.Image(os.path.join(GAME, "GildeGold_TL.exe"))

    drafts = []
    for line in dcp("list", "tl", "--state", "draft").splitlines():
        p = line.split()
        if len(p) < 6 or p[0] != "draft":
            continue
        name, differing, unit = p[2], int(p[4]), p[5]
        if a.names:
            if name in a.names:
                drafts.append(name)
        elif a.all:
            if differing <= a.max_diff or LIB_UNITS_RE.match(unit):
                drafts.append(name)
        elif LIB_UNITS_RE.match(unit):
            drafts.append(name)

    tva, text = tl.bytes_of(".text")

    def original_target(d, off, theirs):
        """the original's target of the draft D's relocated field at +OFF: read from the original (a REL32 by our
        object's relocation type), else dcp's `name+0xK` through the table"""
        s = link.symbol(d)
        if s is not None and d in by_name:
            _objname, _o, sec, soff, _end, _data, _wild = s
            typ = next((t for o_, t, _si in sec.relocs if o_ == soff + off), None)
            if typ in (coff.REL_DIR32, coff.REL_REL32):
                v = struct.unpack("<I", tl.read(by_name[d] + off, 4))[0]
                return (by_name[d] + off + 4 + v) & 0xffffffff if typ == coff.REL_REL32 else v
        yn, yk = split_ref(theirs)
        if yn is None:
            return yk
        return by_name[yn] + yk if yn in by_name else None

    REG = re.compile(r"^(e?[abcd][xlh]|e?[sd]i|e?[sb]p|[cdefgs]s|st\(?\d?\)?|xmm\d|mm\d)$")

    def vote(votes, d, ours, y, shifted=False):
        xn, xk = split_ref(ours)
        if not xn or REG.match(xn) or xn in ("byte", "word", "dword", "qword", "tbyte", "ptr"):
            return
        if xn.startswith('"'):
            return   # a string literal: dcp compares it by its bytes
        if LITERAL.match(xn) and any(e[2].endswith(".c.obj") and ":" not in e[2] for e in link.by_table.get(xn, [])):
            return   # a literal of the sources: dcp compares it by its bytes, it gets no entry
        if xn is None:
            return
        votes[xn][y - xk] += 1
        voters[xn].add(d)
        if shifted:
            weak.add(xn)

    def resolve(theirs):
        yn, yk = split_ref(theirs)
        if yn is None:
            return yk
        if yn == "" or yn not in by_name:
            return None
        return by_name[yn] + yk

    def tokens(t):
        t = re.sub(r'"(?:[^"\\]|\\.)*"', '"STR"', t)
        return re.findall(r"[^\s\[\],]+", t)

    INSN = re.compile(r"^([-+])\s+(?:\+0x([0-9a-f]+)\s+)?(?:\+0x([0-9a-f]+)\s+)?(.*)$")
    votes = collections.defaultdict(collections.Counter)   # our table name -> {original address: n}
    voters = collections.defaultdict(set)
    weak = set()   # voted from shifted code (instructions paired by mnemonic): a function only, by its bytes
    for d in drafts:
        out = dcp("diff", "tl", d).splitlines()
        minus, plus, hunks = {}, {}, []
        cur = None
        for line in out:
            if line.startswith(("- ", "+ ")):
                m = re.match(r"^([-+]) (?:\+0x([0-9a-f]+))?\s+(?:\+0x([0-9a-f]+))?\s+(.*)$", line)
                if not m:
                    continue
                side, o1, o2, ins = m.groups()
                if cur is None:
                    cur = ([], [])
                    hunks.append(cur)
                if side == "-":
                    minus[int(o1, 16)] = ins
                    cur[0].append(ins)
                else:
                    plus[int((o2 or o1), 16)] = ins
                    cur[1].append(ins)
            else:
                cur = None
        aligned = set(minus) == set(plus) and all(minus[k].split()[:1] == plus[k].split()[:1] for k in minus)
        if aligned:
            # the fields are at the same offsets on both sides: read the original's field
            for line in out:
                m = FIELD.match(line)
                if not m:
                    continue
                y = original_target(d, int(m.group(1), 16), m.group(3))
                if y is not None:
                    vote(votes, d, m.group(2), y)
            continue
        # shifted code: pair the hunks' instructions by mnemonic in order, their differing operands
        for mi, pl in hunks:
            bym = collections.defaultdict(lambda: ([], []))
            for ins in mi:
                bym[ins.split()[0] if ins.split() else ""][0].append(ins)
            for ins in pl:
                bym[ins.split()[0] if ins.split() else ""][1].append(ins)
            for mn, (ms, ps) in bym.items():
                if len(ms) != len(ps) or mn.startswith("j") or mn == "nop":
                    continue
                for a_, b_ in zip(ms, ps):
                    ta, tb = tokens(a_), tokens(b_)
                    if len(ta) != len(tb):
                        continue
                    for x, z in zip(ta, tb):
                        if x != z and not re.match(r"^[-+]?0x[0-9a-f]+$|^\d+$", x):
                            y = resolve(z)
                            if y is not None:
                                vote(votes, d, x, y, shifted=True)

    if a.fields:
        # every DIR32 and REL32 field of the placed library code (table entries of archive members) votes for its target's
        # address: the original's field less the field's addend
        for addr, n in table:
            ent = link.by_table.get(n)
            if not ent or ":" not in ent[0][2] or not ent[0][3]:
                continue
            sy = link.symbol(n)
            if sy is None:
                continue
            _objname, o, sec, off, end, _data, _wild = sy
            for roff, typ, si in sec.relocs:
                if typ not in (coff.REL_DIR32, coff.REL_REL32) or not off <= roff < end:
                    continue
                tn = coff.undecorate(o.sym_name(si) or "")
                if tn in link.by_table and len({e[2] for e in link.by_table[tn]}) > 1:
                    # a static two members define: `unit:name` (the unit: the member's stem), when this member does
                    sym = o.symbols[si]
                    if not sym or sym[2] <= 0:
                        continue
                    tn = ent[0][2].split(":", 1)[1].rsplit(".", 1)[0] + ":" + tn
                if tn in by_name or link.entry(tn) is None or tn.startswith(("$", ".")):
                    continue
                if LITERAL.match(tn) and any(":" not in e[2] for e in link.by_table.get(tn, [])):
                    continue   # a literal our link took from a source object: dcp compares it by its bytes
                add = struct.unpack_from("<i", sec.data, roff)[0]
                got = struct.unpack("<I", tl.read(addr + roff - off, 4))[0]
                if typ == coff.REL_REL32:
                    got += addr + roff - off + 4
                votes[tn][(got - add) & 0xffffffff] += 1
                voters[tn].add(n)

    target = collections.defaultdict(set)
    for x, cnt in votes.items():
        for y in cnt:
            target[y].add(x)
    accepted, refused = [], []
    for x, cnt in sorted(votes.items()):
        why = None
        if len(cnt) != 1:
            why = "votes disagree: " + ", ".join("0x%08x" % y for y in cnt)
        y = next(iter(cnt))
        if not why and len(target[y]) != 1:
            why = "0x%08x claimed by %s" % (y, ", ".join(sorted(target[y])))
        if not why and x in by_name:
            why = "in the table at 0x%08x" % by_name[x]
        if not why and y in addr_names:
            why = "0x%08x is %s" % (y, addr_names[y])
        if not why:
            i = bisect.bisect_right(starts, y) - 1
            if i >= 0:
                prev = addr_names[starts[i]]
                ext = link.symbol(prev)
                size = ext[4] - ext[3] if ext else link.map_extent(prev)
                if size and y < starts[i] + size:
                    why = "inside %s (0x%08x)" % (prev, starts[i])
        if not why:
            s = link.symbol(x)
            common = [e for e in link.by_table.get(x, []) if e[2] == "<common>"]
            if s is None and len(common) == 1 and len(link.by_table[x]) == 1:
                s = "common"   # a COMMON (uninitialised) datum: no bytes to compare
            if s is None:
                why = "no unique symbol of our link"
            elif x in weak and (s == "common" or not s[2].chars & coff.IMAGE_SCN_CNT_CODE):
                why = "data voted from shifted code only"
            elif s == "common":
                pass
            else:
                objname, o, sec, off, end, data, wild = s
                if sec.chars & coff.IMAGE_SCN_CNT_CODE:
                    ok = matches_at(text, y - tva, data, wild)
                else:
                    try:
                        theirs = tl.read(y, len(data))
                        ok = all(w or p == q for p, q, w in zip(data, theirs, wild)) if sec.data.strip(b"\0") else True
                    except ValueError:
                        ok = False
                if not ok:
                    why = "bytes differ at 0x%08x (%s)" % (y, objname)
        if why:
            refused.append((x, why))
        else:
            accepted.append((y, x))
    if a.search:
        accepted += search(link, table, accepted, text, tva, a.v, tl)
    if a.siblings:
        accepted += siblings(link, table, accepted, tl, a.v)
    for y, x in sorted(accepted):
        if x in votes:
            print("accept   0x%08x %s  (%d votes: %s)" % (y, x, sum(votes[x].values()), ", ".join(sorted(voters[x]))))
        else:
            print("accept   0x%08x %s  (by its bytes or its section)" % (y, x))
    for x, why in refused:
        print("refuse   %s: %s" % (x, why))
    print("drafts %d, symbols voted %d, accepted %d, refused %d" % (len(drafts), len(votes), len(accepted), len(refused)))
    if a.write and accepted:
        rows = sorted(table + [(y, x) for y, x in accepted])
        head = [l for l in open(TABLE, encoding="utf-8") if l.startswith("#")]
        with open(TABLE, "w", newline="\n", encoding="utf-8") as f:
            f.writelines(head)
            for addr, n in rows:
                f.write("0x%08x %s\n" % (addr, n))


if __name__ == "__main__":
    main()
