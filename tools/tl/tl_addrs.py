"""tl_addrs: the address table of GildeGold_TL.exe (decompanion/addrs/tl.txt), by finding our TL link's code in the original.

    python tools/tl/tl_addrs.py [--write | --replace] [--json FILE]

Our TL link (build-cmake: GildeGold_TL.exe, its /MAP, its objects, the archives it loaded members from) holds the
exe's sources compiled for the TL, the library members the TL links and, later, the TL's own sources. For each code
section of an object or loaded member (a function's COMDAT, or a library member's .text), the pattern is its bytes
with every relocated field wildcarded; it is searched in the original's .text:

1. exact: one hit at the section's alignment places every symbol of the section (hit + the symbol's offset);
2. several hits (or a single one out of the link's order): the hit whose call targets agree with the functions
   placed so far, else the one between the placed neighbours of the section in our link's order (the units keep
   their order in the TL, LINK lays out every archive's members in load order);
3. changed: a function of the sources not found, the only unplaced section between two placed neighbours, is placed
   at the start of the gap they enclose when at least half of it is found there (difflib over the bytes, the
   relocated fields zeroed) or the gap is its size within 10%: a draft for dcp;
4. data: every DIR32 field of a placed section that names a symbol (not a literal) votes for that symbol's TL
   address with the original's field (less the field's offset into the symbol); a symbol is placed when 3/4 of
   its votes agree;
5. imports: each import address table entry by its import name, each import thunk by its `jmp [IAT]` in .text.

Names are those of decompanion/addrs/<target>.txt: the map's name without C decoration (`_f`, `_f@8`, `@f@8` -> `f`, a C++
name stays decorated); a static defined in two units is `unit:name`.

--write merges the findings into decompanion/addrs/tl.txt: its entries whose names our link still has stay where they are
(entries added by hand, functions placed by a worker, library labels, ICF survivors), new findings are added, and
findings that disagree with the table (a name at another address, another name at a taken address) are reported,
not applied; entries whose names our link no longer has are dropped (and listed). --replace writes the table from
the findings alone (the old behaviour). --json writes the findings for notes/tl-inventory.md
(tools/tl/tl_inventory.py). The exe's table counts the exe's functions found.
Needs no dcp: tools/tl/coff.py reads the objects, the archives, the images and the map. Build the TL first.
"""
import argparse, bisect, collections, difflib, json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = "C:/Program Files/GOG Galaxy/Games/The Guild Gold"
BUILD = os.path.join(ROOT, "build-cmake")
# the archives of our TL link, by the library name the /MAP gives a member ("LIBCMT:fflush.obj")
ARCHIVES = {
    "LIBCMT": "C:/Tools/VC6SP5CRT/LIBCMT.LIB",
    "d3dx8": "C:/Tools/DXSDK81/lib/d3dx8.lib",
}
# literals: string and float constants (/Gf COMDATs) dcp compares by their bytes, without entries
LITERAL = re.compile(r"^(\?\?_C@|__?real@)")
MSS32LIB = os.path.join(BUILD, "CMakeFiles", "tl_mss32lib.dir", "src", "mss32lib.c.obj")


def load_table(path):
    out = []
    for line in open(path):
        line = line.split("#", 1)[0].strip()
        if line:
            a, n = line.split()
            out.append((int(a, 16), n))
    return out


class Code:
    """a code section of our link: its pattern, its symbols, where it is in our image and in the TL"""
    __slots__ = ("obj", "unit", "lib", "sec", "data", "wild", "relocs", "syms", "ours", "align", "hits", "tl", "how",
                 "index")

    def name(self):
        return self.syms[0][1] if self.syms else "%s:%s" % (self.obj, self.sec.name)


def pattern(sec):
    wild = bytearray(len(sec.data))
    for off, typ, _si in sec.relocs:
        if typ in (coff.REL_DIR32, coff.REL_DIR32NB, coff.REL_REL32):
            wild[off:off + 4] = b"\1\1\1\1"
    return sec.data, bytes(wild[:len(sec.data)])


def anchor(data, wild, minlen=6):
    best, cur = (0, 0), None
    for i, w in enumerate(wild):
        if not w:
            if cur is None:
                cur = i
            if i + 1 - cur > best[1]:
                best = (cur, i + 1 - cur)
        else:
            cur = None
    if best[1] < minlen:
        return None
    o, n = best
    return o, data[o:o + min(n, 48)]


def matches_at(text, pos, data, wild):
    if pos < 0 or pos + len(data) > len(text):
        return False
    seg = text[pos:pos + len(data)]
    if seg == data:
        return True
    for i in range(len(data)):
        if not wild[i] and seg[i] != data[i]:
            return False
    return True


def find_all(text, text_va, data, wild, align, limit=64):
    if not data:
        return []
    a = anchor(data, wild)
    hits = []
    if a is None:
        if len(data) < 6:
            return hits   # too short to place by bytes alone (a `ret`, a `jmp`): by context only
        step = max(align, 1)
        for pos in range(0, len(text) - len(data) + 1, step):
            if matches_at(text, pos, data, wild):
                hits.append(text_va + pos)
                if len(hits) > limit:
                    break
        return hits
    o, needle = a
    start = 0
    while True:
        i = text.find(needle, start)
        if i < 0:
            break
        pos = i - o
        if (text_va + pos) % align == 0 and matches_at(text, pos, data, wild):
            hits.append(text_va + pos)
            if len(hits) > limit:
                break
        start = i + 1
    return hits


def table_names(tl_map):
    """the table name of each map symbol: undecorated, `unit:name` where two units define the static"""
    count = collections.Counter(coff.undecorate(n) for n, va, f, o, s in tl_map)
    out = {}
    for n, va, f, obj, static in tl_map:
        u = coff.undecorate(n)
        if count[u] > 1 and static and obj.endswith(".c.obj"):
            u = obj[:-len(".c.obj")] + ":" + u
        out[(n, obj)] = u
    return out


def merge(old, found, link_names, extent):
    """decompanion/addrs/tl.txt's entries OLD [(addr, name)] with the findings FOUND [(addr, name, kind)]: every old entry whose
    name our link still has stays where it is (entries added by hand: library labels, ICF survivors, functions a
    worker placed); a finding is added when neither its name nor its address is in the table. A finding that
    disagrees (its name at another address, another name at its address, or an address inside the entry before it,
    by that entry's EXTENT in our link) is reported, not applied."""
    kept, gone = [], []
    for addr, n in old:
        (kept if n in link_names or n.split(":", 1)[-1] in link_names else gone).append((addr, n))
    by_name = {n: addr for addr, n in kept}
    by_addr = collections.defaultdict(list)
    for addr, n in kept:
        by_addr[addr].append(n)
    added, moved, shared = [], [], []
    starts = sorted(by_addr)
    for addr, n, kind in found:
        i = bisect.bisect_right(starts, addr) - 1
        prev = by_addr[starts[i]][0] if i >= 0 else None
        if n in by_name:
            if by_name[n] != addr:
                moved.append((n, by_name[n], addr, kind))
        elif addr in by_addr:
            shared.append((addr, n, by_addr[addr], kind))
        elif prev and addr < starts[i] + (extent(prev) or 0):
            shared.append((addr, n, ["%s (inside it, from 0x%08x)" % (prev, starts[i])], kind))
        else:
            added.append((addr, n))
            by_name[n] = addr
            by_addr[addr].append(n)
    print("merge: kept %d, added %d, dropped %d (names our link no longer has); conflicts not applied: "
          "%d at another address, %d at a taken address (or inside an entry)" % (len(kept), len(added), len(gone), len(moved), len(shared)))
    for addr, n in added:
        print("  added    0x%08x %s" % (addr, n))
    for addr, n in gone:
        print("  dropped  0x%08x %s" % (addr, n))
    for n, have, new, kind in moved:
        print("  moved    %s: table 0x%08x, found 0x%08x (%s)" % (n, have, new, kind))
    for addr, n, have, kind in shared:
        print("  taken    0x%08x %s: the table has %s there (%s)" % (addr, n, ", ".join(have), kind))
    return sorted(kept + added)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--tl", default=os.path.join(GAME, "GildeGold_TL.exe"), help="the original")
    ap.add_argument("--ours", default=os.path.join(BUILD, "GildeGold_TL.exe"), help="our TL link")
    ap.add_argument("--map", default=os.path.join(BUILD, "GildeGold_TL.map"), help="our TL link's /MAP")
    ap.add_argument("--objs", default=os.path.join(BUILD, "CMakeFiles", "tl.dir"), help="our TL objects")
    ap.add_argument("--exe-table", default=os.path.join(ROOT, "decompanion", "addrs", "exe.txt"))
    ap.add_argument("--json", help="write the findings as JSON")
    ap.add_argument("--write", action="store_true",
                    help="merge the findings into decompanion/addrs/tl.txt (keeps its entries, adds new ones, reports conflicts)")
    ap.add_argument("--replace", action="store_true", help="write decompanion/addrs/tl.txt from the findings alone")
    a = ap.parse_args()

    tl = coff.Image(a.tl)
    tva, text = tl.bytes_of(".text")
    ours = coff.Image(a.ours)
    ot_va, ot = ours.bytes_of(".text")
    tl_map = coff.read_map(a.map)
    tname = table_names(tl_map)
    by_sym = collections.defaultdict(list)      # decorated name -> [(va, obj, isf)]
    for n, va, f, obj, static in tl_map:
        by_sym[n].append((va, obj, f))
    map_sorted = sorted((va, n, obj) for n, va, f, obj, static in tl_map)
    map_vas = [x[0] for x in map_sorted]

    # --- the objects and members of our link, in map order
    objs_used = []
    for n, va, f, obj, static in tl_map:
        if obj not in objs_used:
            objs_used.append(obj)
    archives = {}

    def member(lib, base):
        if lib not in archives:
            archives[lib] = {}
            for mname, body in coff.members(ARCHIVES[lib]):
                if not coff.is_short_import(body):
                    archives[lib].setdefault(mname.replace("/", "\\").split("\\")[-1].lower(), body)
        return archives[lib].get(base.lower())
    src_objs = {}
    for root, _d, files in os.walk(a.objs):
        for f in files:
            if f.endswith(".obj"):
                src_objs[f.lower()] = os.path.join(root, f)

    codes = []
    obj_names = set()
    for obj in objs_used:
        lib = None
        if obj.endswith(".c.obj") and ":" not in obj:
            path = src_objs.get(obj.lower())
            if not path:
                continue
            o = coff.Obj(open(path, "rb").read())
        elif obj.startswith("mss32:") and obj.endswith(".c.obj"):
            o, lib = coff.Obj(open(MSS32LIB, "rb").read()), "mss32"
        elif ":" in obj and obj.split(":", 1)[0] in ARCHIVES:
            lib = obj.split(":", 1)[0]
            body = member(lib, obj.split(":", 1)[1])
            if body is None:
                continue
            o = coff.Obj(body)
        else:
            continue
        for sym in o.symbols:   # every name the object defines (statics and labels the map leaves out)
            if sym and sym[2] > 0 and sym[4] in (2, 3, 6) and not sym[0].startswith((".", "$")):
                obj_names.add(coff.undecorate(sym[0]))
        for s in o.sections:
            if not s.chars & coff.IMAGE_SCN_CNT_CODE or not s.size:
                continue
            c = Code()
            c.obj, c.lib, c.sec = obj, lib, s
            c.unit = obj[:-len(".c.obj")] if obj.endswith(".c.obj") else obj
            c.data, c.wild = pattern(s)
            c.relocs = [(off, typ, o.sym_name(si)) for off, typ, si in s.relocs]
            # the section's symbols with our map's VA (the map's entry of this object)
            c.syms = []
            for sym in o.symbols:
                if not sym or sym[2] != s.index or sym[4] not in (2, 3, 6) or sym[0] == s.name:
                    continue
                vs = [va for va, ob, f in by_sym.get(sym[0], []) if ob == obj]
                if vs:
                    c.syms.append((sym[1], sym[0], vs[0]))
            if not c.syms:
                continue   # nothing of it in our link (/OPT:REF removed it)
            c.syms.sort()
            c.ours = c.syms[0][2] - c.syms[0][0]
            if not (ot_va <= c.ours < ot_va + len(ot)):
                continue
            al = (s.chars >> 20) & 0xf
            c.align = 1 << (al - 1) if al else 16
            c.tl, c.how = None, None
            codes.append(c)
    # one section per our address (an /OPT:ICF fold leaves several objects' sections at one address)
    uniq = {}
    for c in codes:
        uniq.setdefault(c.ours, c)
    codes = sorted(uniq.values(), key=lambda c: c.ours)
    for i, c in enumerate(codes):
        c.index = i
        c.hits = find_all(text, tva, c.data, c.wild, min(c.align, 16))

    def call_target(c, off):
        return c.ours + off + 4 + struct.unpack_from("<i", ot, c.ours - ot_va + off)[0]
    sym_tl = {}   # our VA -> TL VA (placed code symbols)

    def place(c, hit, how):
        c.tl, c.how = hit, how
        for off, n, va in c.syms:
            sym_tl[va] = hit + off

    def unplace(c):
        for off, n, va in c.syms:
            sym_tl.pop(va, None)
        c.tl, c.how = None, None

    for c in codes:
        if len(c.hits) == 1:
            place(c, c.hits[0], "exact")

    def keep_in_order():
        """the placed sections not in the longest run increasing in both orders (or sharing a TL address) are
        unplaced again"""
        placed = [c for c in codes if c.tl]
        tails, tails_i, back = [], [], [None] * len(placed)
        for i, c in enumerate(placed):
            k = bisect.bisect_left(tails, c.tl)
            back[i] = tails_i[k - 1] if k else None
            if k == len(tails):
                tails.append(c.tl)
                tails_i.append(i)
            else:
                tails[k], tails_i[k] = c.tl, i
        keep, i = set(), (tails_i[-1] if tails_i else None)
        while i is not None:
            keep.add(i)
            i = back[i]
        for i, c in enumerate(placed):
            if i not in keep:
                unplace(c)
                dropped.add(c.index)

    def named_target(off, n, c):
        """our VA of the symbol a DIR32 field names and the field's offset into it (None for a literal)"""
        if n is None or n.startswith(("$SG", ".", "$")) or LITERAL.match(n):
            return None
        ov = struct.unpack_from("<I", ot, c.ours - ot_va + off)[0]
        named = [x for x in by_sym.get(n, []) if x[0] <= ov]
        if not named:
            return None
        va = max(x[0] for x in named)
        return va, ov - va, next(x[1] for x in named if x[0] == va)

    def vote():
        """the DIR32 fields of placed code that name a datum: its TL address where 3/4 of the votes agree"""
        votes = collections.defaultdict(collections.Counter)
        for c in codes:
            if not c.tl or c.how == "changed":
                continue
            for off, typ, n in c.relocs:
                if typ != coff.REL_DIR32:
                    continue
                t = named_target(off, n, c)
                if t is None:
                    continue
                va, delta, obj = t
                if ot_va <= va < ot_va + len(ot):
                    continue
                tv = struct.unpack_from("<I", text, c.tl - tva + off)[0]
                votes[(va, n, obj)][tv - delta] += 1
        out, bad = {}, []
        for key, cnt in votes.items():
            (v, k), = cnt.most_common(1)
            if k * 4 >= sum(cnt.values()) * 3:
                out[key] = v
            else:
                bad.append(key)
        return out, bad

    def agree(c, h, data_at):
        """(fields that agree, fields that do not) of the section placed at h: its calls and its data fields whose
        targets are placed"""
        ok = bad = 0
        for off, typ, n in c.relocs:
            if typ == coff.REL_REL32:
                t = sym_tl.get(call_target(c, off))
                if t is None:
                    continue
                dest = h + off + 4 + struct.unpack_from("<i", text, h - tva + off)[0]
            elif typ == coff.REL_DIR32:
                tg = named_target(off, n, c)
                if tg is None:
                    continue
                va, delta, _obj = tg
                base = sym_tl.get(va) if va in sym_tl else data_at.get(va)
                if base is None:
                    continue
                t = base + delta
                dest = struct.unpack_from("<I", text, h - tva + off)[0]
            else:
                continue
            ok, bad = (ok + 1, bad) if dest == t else (ok, bad + 1)
        return ok, bad

    dropped = set()
    keep_in_order()
    data_tl, conflicts = vote()
    for _round in range(12):
        data_at = {key[0]: v for key, v in data_tl.items()}
        taken = {c.tl for c in codes if c.tl}
        moved = False
        for i, c in enumerate(codes):
            if c.tl:
                continue
            if len(c.hits) != 1:
                # the DIR32 fields whose data is placed are no longer wildcards: search again with their values
                data2, wild2 = bytearray(c.data), bytearray(c.wild)
                known = 0
                for off, typ, n in c.relocs:
                    tg = named_target(off, n, c) if typ == coff.REL_DIR32 else None
                    if tg is None:
                        continue
                    base = sym_tl.get(tg[0]) if tg[0] in sym_tl else data_at.get(tg[0])
                    if base is not None:
                        data2[off:off + 4] = struct.pack("<I", (base + tg[1]) & 0xffffffff)
                        wild2[off:off + 4] = b"\0\0\0\0"
                        known += 1
                if known:
                    c.hits = find_all(text, tva, bytes(data2), bytes(wild2), min(c.align, 16))
            if not c.hits:
                continue
            good = []
            for h in c.hits:
                if h in taken:
                    continue
                ok, bad = agree(c, h, data_at)
                if not bad:
                    good.append((ok, h))
            best = []
            if good:
                top = max(g[0] for g in good)
                best = [h for ok, h in good if ok == top] if top else []
            if len(best) != 1:
                lo = next((g.tl for g in reversed(codes[:i]) if g.tl), None)
                hi = next((g.tl for g in codes[i + 1:] if g.tl), None)
                pool = best or [h for ok, h in good]
                inside = [h for h in pool if lo is not None and hi is not None and lo < h < hi]
                best = inside if len(inside) == 1 else []
            if len(best) == 1:
                place(c, best[0], "context")
                taken.add(best[0])
                moved = True
        keep_in_order()
        data_tl, conflicts = vote()
        if not moved:
            break

    # --- changed functions of the sources: the only unplaced section between placed neighbours
    changed = []
    for i, c in enumerate(codes):
        if c.tl or c.lib:
            continue
        lo = codes[i - 1] if i else None
        hi = codes[i + 1] if i + 1 < len(codes) else None
        if not (lo and hi and lo.tl and hi.tl and lo.tl < hi.tl):
            continue
        start = (lo.tl + lo.sec.size + 15) & ~15
        end = hi.tl
        while end > start and text[end - 1 - tva] in (0x90, 0xcc):
            end -= 1
        if end - start < 4:
            continue
        ours_z = bytes(x if not w else 0 for x, w in zip(c.data, c.wild))
        theirs = text[start - tva:end - tva]
        ratio = difflib.SequenceMatcher(None, ours_z, theirs, autojunk=False).ratio()
        changed.append((c, start, end - start, ratio))
        if ratio >= 0.5 or abs(end - start - len(c.data)) <= max(16, len(c.data) // 10):
            place(c, start, "changed")
    code_vas = set(sym_tl)
    data_tl = {k: v for k, v in data_tl.items() if k[0] not in code_vas}

    # --- imports: IAT entries and thunks
    d = tl.data
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    imp_rva = struct.unpack_from("<I", d, pe + 24 + 96 + 8)[0]

    def rva_off(rva):
        for _name, sva, vsz, rptr, rsz in tl.sections:
            if sva - tl.base <= rva < sva - tl.base + max(vsz, rsz):
                return rptr + rva - (sva - tl.base)
    pe_imports = {}
    o = rva_off(imp_rva)
    while True:
        ilt, _t, _f, name_rva, iat = struct.unpack_from("<IIIII", d, o)
        if not name_rva:
            break
        p = rva_off(name_rva)
        dll = d[p:d.index(b"\0", p)].decode().lower().split(".")[0]
        k = 0
        while True:
            e = struct.unpack_from("<I", d, rva_off(ilt or iat) + 4 * k)[0]
            if not e:
                break
            if not e & 0x80000000:
                p = rva_off(e) + 2
                nm = d[p:d.index(b"\0", p)].decode()
            else:
                nm = "#%d" % (e & 0xffff)
            pe_imports[(dll, nm)] = tl.base + iat + 4 * k
            k += 1
        o += 20

    def plain(n):
        n = n[1:] if n.startswith(("_", "@")) else n
        return re.sub(r"@\d+$", "", n)
    imports = {}
    for n, va, f, obj, static in tl_map:
        if ":" not in obj or not obj.lower().endswith(".dll"):
            continue
        dll = obj.split(":", 1)[1].lower().split(".")[0]
        is_iat = n.startswith("__imp_")
        want = plain(n[len("__imp_"):] if is_iat else n)
        for (dl, nm), iat in pe_imports.items():
            if dl != dll or plain(nm) != want:
                continue
            if is_iat:
                imports[(n, obj)] = iat
            elif f:
                pat = b"\xff\x25" + struct.pack("<I", iat)
                hits, i = [], text.find(pat)
                while i >= 0:
                    hits.append(tva + i)
                    i = text.find(pat, i + 1)
                if len(hits) == 1:
                    imports[(n, obj)] = hits[0]

    # --- the table
    entries = {}

    def add(n, obj, addr, kind):
        t = tname.get((n, obj))
        if t is None:
            return
        if t in entries and entries[t][0] != addr:
            entries[t] = (None, "conflict")
            return
        entries.setdefault(t, (addr, kind))
    for c in codes:
        if c.tl:
            for off, n, va in c.syms:
                add(n, c.obj, c.tl + off, c.how if not c.lib else "library")
    for (va, n, obj), v in data_tl.items():
        add(n, obj, v, "data" if obj.endswith(".c.obj") and ":" not in obj or obj == "<common>" else "library-data")
    for (n, obj), v in imports.items():
        add(n, obj, v, "import")
    rows = sorted((addr, t, kind) for t, (addr, kind) in entries.items() if addr is not None)
    seen, final = set(), []
    for addr, t, kind in rows:   # two names at one address: the first (aliases are dcp's to report)
        if addr not in seen:
            seen.add(addr)
            final.append((addr, t, kind))

    # --- the counts
    exe_names = {n for _a, n in load_table(a.exe_table)}
    kinds = collections.Counter(k for _a, _t, k in final)
    src_codes = [c for c in codes if not c.lib]

    def in_exe(c):
        for _o, n, _v in c.syms:
            t = tname.get((n, c.obj), "")
            if t in exe_names or t.replace("d8_vesa:", "dd_vesa:") in exe_names:
                return True
        return False
    exe_codes = [c for c in src_codes if in_exe(c)]
    print("our link: %d code sections (%d of the sources, %d of libraries)" % (
        len(codes), len(src_codes), len(codes) - len(src_codes)))
    print("sources: exact %d, context %d, changed (drafts) %d, not found %d; out of order (all) %d" % (
        sum(c.how == "exact" for c in src_codes), sum(c.how == "context" for c in src_codes),
        sum(c.how == "changed" for c in src_codes), sum(not c.tl for c in src_codes), sum(1 for i in dropped if not codes[i].tl)))
    print("exe functions in our link: %d: found unchanged %d, changed %d, not found %d" % (
        len(exe_codes), sum(c.how in ("exact", "context") for c in exe_codes),
        sum(c.how == "changed" for c in exe_codes), sum(not c.tl for c in exe_codes)))
    lib_codes = [c for c in codes if c.lib]
    print("libraries: %d code sections placed of %d" % (sum(bool(c.tl) for c in lib_codes), len(lib_codes)))
    print("table: %d entries %s; data vote conflicts %d" % (len(final), dict(sorted(kinds.items())), len(conflicts)))

    if a.write or a.replace:
        path = os.path.join(ROOT, "decompanion", "addrs", "tl.txt")
        if a.replace or not os.path.exists(path):
            rows = [(addr, t) for addr, t, _kind in final]
        else:
            # a name our link has: the map's (as the table names it), or one an object or member of the link defines
            # (`unit:name` for a name two of them define, as dcp writes it)
            ext = {}   # a name's extent in our link: to the next symbol of our map
            for i, (va, n, obj) in enumerate(map_sorted):
                nxt = next((v for v, _n, _o in map_sorted[i + 1:] if v > va), None)
                if nxt is not None:
                    ext.setdefault(tname.get((n, obj)), nxt - va)
            rows = merge(load_table(path), final, set(tname.values()) | obj_names,
                         lambda n: ext.get(n, ext.get(n.split(":", 1)[-1])))
        with open(path, "w", newline="\n") as f:
            f.write("# tl: the original's address of each function and datum, by our link's name\n")
            f.write("# written by tools/tl/tl_addrs.py: our TL link's code found in the original (see its doc)\n")
            for addr, t in rows:
                f.write("0x%08x %s\n" % (addr, t))
    if a.json:
        json.dump({
            "placed": sorted([c.tl, c.tl + c.sec.size, c.unit, c.name(), c.how, c.ours] for c in codes if c.tl),
            "changed": [{"name": c.name(), "unit": c.unit, "ours": c.ours, "size": c.sec.size, "tl": s,
                         "tl_size": n, "ratio": round(r, 3)} for c, s, n, r in changed],
            "unplaced": [{"name": c.name(), "unit": c.unit, "ours": c.ours, "size": c.sec.size, "hits": len(c.hits),
                          "lib": c.lib} for c in codes if not c.tl],
            "data": sorted([v, tname.get((n, obj)), obj] for (va, n, obj), v in data_tl.items()),
            "table": [[addr, t, kind] for addr, t, kind in final],
        }, open(a.json, "w"), indent=0)


if __name__ == "__main__":
    main()
