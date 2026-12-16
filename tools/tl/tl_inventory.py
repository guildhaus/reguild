"""tl_inventory: the TL's game code that decompanion/addrs/tl.txt does not place yet, as functions (notes/tl-inventory.md).

    python tools/tl/tl_addrs.py --json build/tl/addrs.json
    python tools/tl/tl_inventory.py build/tl/addrs.json [--out notes/tl-inventory.md]

The game code is the original's .text from 0x401000 up to mss32.lib's code member (MSS_auto_cleanup, the first
library contribution after the last unit, as in the exe). Every range no placed section covers (tl_addrs.py's
`placed`: exact, context and changed) is split into functions at the 16-byte boundaries where one begins: a call
target (E8 from anywhere in .text), an address some 4 bytes of the image hold (a function pointer in .data /
.rdata, an immediate), or the first boundary after a `ret` / `ret n` / `jmp` and one or more nops of padding.

Per function: its unit guessed from the placed neighbours (one name when both sides agree, `a|b` at a unit
boundary), the exe functions of our link not found in the TL that lie between the same neighbours (the candidates;
`≈` marks the one within 15% of the size), and what the bytes show: the library functions and imports it calls,
the strings it references, its COM calls (`call [reg+n]`, Direct3D 8 / DirectInput 8 / D3DX8 interfaces). The area
is the renderer for the display and 3D units (d8_vesa, d3_*, d2, gfx, surface, shp, ts_texture, ...) or a function
calling Direct3D / D3DX8, input for di_input, else other.
"""
import argparse, bisect, collections, json, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff, tl_addrs

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
GAME = "C:/Program Files/GOG Galaxy/Games/The Guild Gold"
RENDER_UNITS = re.compile(r"^(d8_vesa|dd_vesa|dd_color|surf|d3|d2|gfx|surface|shp|ts_texture|tex_alias|qnt|bmp|agi_geom)")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("findings", help="tools/tl/tl_addrs.py --json output")
    ap.add_argument("--tl", default=os.path.join(GAME, "GildeGold_TL.exe"))
    ap.add_argument("--table", default=os.path.join(ROOT, "decompanion", "addrs", "tl.txt"))
    ap.add_argument("--ours", default=os.path.join(ROOT, "build-cmake", "GildeGold_TL.exe"), help="our TL link")
    ap.add_argument("--map", default=os.path.join(ROOT, "build-cmake", "GildeGold_TL.map"))
    ap.add_argument("--out", default=os.path.join(ROOT, "notes", "tl-inventory.md"))
    a = ap.parse_args()
    f = json.load(open(a.findings))
    tl = coff.Image(a.tl)
    tva, text = tl.bytes_of(".text")
    table = {}
    for line in open(a.table):
        line = line.split("#", 1)[0].split()
        if len(line) == 2:
            table[int(line[0], 16)] = line[1]
    game_end = next(addr for addr, n in table.items() if n == "MSS_auto_cleanup")
    placed = sorted(tuple(p) for p in f["placed"])
    src_placed = [p for p in placed if p[0] < game_end]
    starts = [p[0] for p in src_placed]

    # function starts: call targets and pointers into .text
    targets = set()
    for i in range(len(text) - 5):
        if text[i] == 0xe8:
            t = tva + i + 5 + struct.unpack_from("<i", text, i + 1)[0]
            if 0x401000 <= t < game_end:
                targets.add(t)
    pointers = set()
    for name in (".text", ".rdata", ".data"):
        va, data = tl.bytes_of(name)
        step = 1 if name == ".text" else 4
        for i in range(0, len(data) - 3, step):
            v = struct.unpack_from("<I", data, i)[0]
            if 0x401000 <= v < game_end and not v & 15:
                pointers.add(v)

    def after_return(addr):
        """the boundary follows a return or jump and nop padding"""
        j = addr - tva - 1
        while j >= 0 and text[j] == 0x90 and addr - tva - j <= 16:
            j -= 1
        if j == addr - tva - 1:
            return False   # no padding: a return in the middle of a function is as likely
        return (text[j] == 0xc3 or (j >= 2 and text[j - 2] == 0xc2) or (j >= 4 and text[j - 4] == 0xe9)
                or (j >= 1 and text[j - 1] == 0xeb))

    # gaps between placed sections of the game code
    gaps = []
    cur = 0x401000
    for lo, hi, unit, name, how, _ours in src_placed + [(game_end, game_end, "", "", "", 0)]:
        if lo > cur:
            s = (cur + 15) & ~15 if all(b == 0x90 for b in text[cur - tva:((cur + 15) & ~15) - tva]) else cur
            if lo > s:
                gaps.append((s, lo))
        cur = max(cur, hi)
    funcs = []
    for s, e in gaps:
        cuts = [s]
        for x in range((s + 16) & ~15, e, 16):
            if x in targets or x in pointers or after_return(x):
                cuts.append(x)
        for i, x in enumerate(cuts):
            end = cuts[i + 1] if i + 1 < len(cuts) else e
            j = end
            while j > x and text[j - 1 - tva] == 0x90:
                j -= 1
            funcs.append((x, j - x, x in targets, x in pointers))

    # names of the library code and imports the functions call
    iat = {addr: n for addr, n in table.items() if n.startswith("_imp__")}
    unplaced_src = [u for u in f["unplaced"] if not u["lib"]]
    # our link: the unplaced functions' calls and strings, for their counterparts in the TL
    ours = coff.Image(a.ours)
    ova, otext = ours.bytes_of(".text")
    names = tl_addrs.table_names(coff.read_map(a.map))
    ours_name = {}
    for n, va, isf, obj, static in coff.read_map(a.map):
        ours_name.setdefault(va, names[(n, obj)])
    tl_of = {n: addr for addr, n in table.items()}

    def signature(img_text, img_va, addr, size, reader, resolve):
        """the TL addresses of the code it calls and the strings it pushes"""
        body = img_text[addr - img_va:addr - img_va + size]
        calls, strings = set(), set()
        for i in range(len(body) - 4):
            if body[i] == 0xe8:
                t = resolve(addr + i + 5 + struct.unpack_from("<i", body, i + 1)[0])
                if t:
                    calls.add(t)
            if body[i] in (0x68, 0xb8, 0xb9, 0xba, 0xbb, 0xbe, 0xbf):
                s_ = reader(struct.unpack_from("<I", body, i + 1)[0])
                if s_:
                    strings.add(s_)
        return calls, strings

    def neighbours(addr):
        k = bisect.bisect_right(starts, addr) - 1
        prev = src_placed[k] if k >= 0 else None
        nxt = src_placed[k + 1] if k + 1 < len(src_placed) else None
        return prev, nxt

    def cstring(va, img=None):
        img = img or tl
        if not 0x400000 <= va < 0x2000000:
            return None
        try:
            b = img.read(va, 80)
        except ValueError:
            return None
        z = b.find(b"\0")
        if z < 3:
            return None
        s = b[:z]
        if all(32 <= c < 127 or c in (9, 10, 13) or c >= 0xc0 for c in s):
            return s.decode("latin1")
        return None

    def evidence(addr, size):
        body = text[addr - tva:addr - tva + size]
        calls, strings, com = collections.Counter(), [], 0
        for i in range(len(body) - 4):
            op = body[i]
            if op == 0xe8 and i + 5 <= len(body):
                t = addr + i + 5 + struct.unpack_from("<i", body, i + 1)[0]
                n = table.get(t)
                if n and t >= game_end:
                    calls[n] += 1
            elif op == 0xff and body[i + 1] == 0x15 and i + 6 <= len(body):
                n = iat.get(struct.unpack_from("<I", body, i + 2)[0])
                if n:
                    calls[n[len("_imp__"):]] += 1
            elif op == 0xff and body[i + 1] in (0x50, 0x51, 0x52, 0x53, 0x56, 0x57, 0x90, 0x91, 0x92):
                com += 1
            if op in (0x68, 0xb8, 0xb9, 0xba, 0xbb, 0xbe, 0xbf) and i + 5 <= len(body):
                v = struct.unpack_from("<I", body, i + 1)[0]
                if 0x615000 <= v < 0x1524000:
                    s = cstring(v)
                    if s and s not in strings:
                        strings.append(s)
        return calls, strings, com

    rows, fragments = [], []
    for addr, size, called, pointed in funcs:
        if size <= 0:
            continue
        if size < 8 and not called and not pointed:
            fragments.append((addr, size))   # a placed function's tail longer in the TL, or padding
            continue
        prev, nxt = neighbours(addr)
        pu, nu = (prev[2] if prev else "?"), (nxt[2] if nxt else "?")
        unit = pu if pu == nu else "%s|%s" % (pu, nu)
        # candidates: unplaced source functions of the neighbour units
        lo_ours = prev[5] if prev else 0
        hi_ours = nxt[5] if nxt else 1 << 32
        if lo_ours > hi_ours:
            lo_ours, hi_ours = hi_ours, lo_ours
        cands = [u for u in unplaced_src if lo_ours < u["ours"] < hi_ours or u["unit"] in (pu, nu)]
        sig = signature(text, tva, addr, size, cstring, lambda t: t)
        scored = []
        for u in cands:
            if "sig" not in u:
                u["sig"] = signature(otext, ova, u["ours"], u["size"], lambda v: cstring(v, ours),
                                     lambda t: tl_of.get(ours_name.get(t)))
            score = len(sig[0] & u["sig"][0]) + 2 * len(sig[1] & u["sig"][1])
            if score:
                scored.append((-score, abs(u["size"] - size), u))
        scored.sort(key=lambda x: (x[0], x[1]))
        best = [(u, -sc) for sc, _d, u in scored[:1]]
        if not best:
            best = [(u, 0) for u in cands if abs(u["size"] - size) <= max(16, size * 0.1)][:1]
        calls, strings, com = evidence(addr, size)
        d3 = any(n.startswith(("D3DX", "Direct3D", "?")) for n in calls)
        area = "renderer" if (RENDER_UNITS.match(pu) or RENDER_UNITS.match(nu) or d3) else (
            "input" if "di_input" in (pu, nu) else "other")
        rows.append((area, unit, addr, size, called, pointed, calls, strings, com, best, len(cands)))

    by_area = collections.defaultdict(list)
    for r in rows:
        by_area[r[0]].append(r)
    with open(a.out, "w", newline="\n", encoding="utf-8") as out:
        w = out.write
        w("# GildeGold_TL.exe: the game code not placed yet\n\n")
        w("Written by tools/tl/tl_inventory.py from tools/tl/tl_addrs.py's findings (see both docs). Each row is a "
          "function of the TL's game code (0x401000..0x%x) that no entry of decompanion/addrs/tl.txt covers: its address and "
          "size, its unit guessed from the placed neighbours (`a|b` at a unit boundary), and what its bytes show "
          "(calls to library code and imports, strings it pushes, COM calls `call [reg+n]`). `≈ name` names the "
          "likely counterpart, changed for the TL: the function of our link (the exe's sources) not found in the "
          "TL, between the placed neighbours in our link's order or of their units, that shares the most call targets and strings with it (a string counts "
          "twice), else one within 10%% of its size. No name here is in decompanion/addrs/tl.txt: a function gets its entry when a source defines "
          "it.\n\n" % game_end)
        tot = collections.Counter()
        for r in rows:
            tot[r[0]] += r[3]
        def kind(r):
            return "shared" if r[9] and r[9][0][1] else ("size" if r[9] else "none")
        w("| area | functions | bytes | counterpart by shared calls/strings | by size only | none (TL-only) |\n"
          "|---|---:|---:|---:|---:|---:|\n")
        for area in ("renderer", "input", "other", None):
            rs = [r for r in rows if area is None or r[0] == area]
            k = collections.Counter()
            kb = collections.Counter()
            for r in rs:
                k[kind(r)] += 1
                kb[kind(r)] += r[3]
            w("| %s | %d | %d | %d (%d bytes) | %d (%d bytes) | %d (%d bytes) |\n" % (
                area or "all", len(rs), sum(r[3] for r in rs), k["shared"], kb["shared"], k["size"], kb["size"],
                k["none"], kb["none"]))
        w("\n")
        # the units of our link with no trace in the TL: nothing placed, no counterpart by shared calls / strings
        placed_units = collections.Counter(p[2] for p in placed if p[0] < game_end)
        traced = collections.Counter(r[9][0][0]["unit"] for r in rows if r[9] and r[9][0][1])
        sizes = collections.Counter()
        for u in unplaced_src:
            sizes[u["unit"]] += u["size"]
        gone = [u for u in sizes if not placed_units[u] and not traced[u]]
        w("Units of our link (the exe's) without a trace in the TL, no function placed and none the counterpart of "
          "a row by shared calls or strings: %s. The Rich header counts three game objects fewer than the exe's "
          "(Utc12_C x154 / x157): three of these are the candidates for the units the TL does not link.\n\n" % (
              ", ".join("%s (%d functions, %d bytes in our link)" % (
                  u, sum(1 for x in unplaced_src if x["unit"] == u), sizes[u]) for u in sorted(gone)) or "none"))
        w("Not listed: %d fragments under 8 bytes that nothing calls (%d bytes: the tails of placed functions "
          "longer in the TL, padding).\n\n" % (len(fragments), sum(n for _a, n in fragments)))
        for area in ("renderer", "input", "other"):
            w("## %s\n\n" % area)
            units = collections.OrderedDict()
            for r in sorted(by_area[area], key=lambda r: r[2]):
                units.setdefault(r[1], []).append(r)
            w("| unit | functions | bytes |\n|---|---:|---:|\n")
            for u, rs in units.items():
                w("| %s | %d | %d |\n" % (u, len(rs), sum(r[3] for r in rs)))
            w("\n")
            for u, rs in units.items():
                w("### %s\n\n| address | size | what the bytes show |\n|---|---:|---|\n" % u)
                for area_, unit, addr, size, called, pointed, calls, strings, com, best, ncand in rs:
                    bits = []
                    if best:
                        u, sc = best[0]
                        bits.append("≈ %s (%s, %d bytes in our link)" % (
                            u["name"].lstrip("_"), "%d shared calls/strings" % sc if sc else "size", u["size"]))
                    if calls:
                        bits.append("calls " + ", ".join(
                            "%s%s" % (n, " x%d" % k if k > 1 else "") for n, k in calls.most_common(6)))
                    if com:
                        bits.append("%d COM calls" % com)
                    if strings:
                        bits.append("strings " + "; ".join('"%s"' % s.replace("|", "/")[:48] for s in strings[:3]))
                    if not called and not pointed:
                        bits.append("not called directly")
                    w("| 0x%08x | %d | %s |\n" % (addr, size, "; ".join(bits) or "-"))
                w("\n")
    print("game code not placed: %d functions, %d bytes (%s)" % (
        len(rows), sum(r[3] for r in rows), ", ".join("%s %d/%d" % (k, len(by_area[k]), tot[k]) for k in by_area)))


if __name__ == "__main__":
    main()
