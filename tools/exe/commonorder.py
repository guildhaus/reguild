"""commonorder: the common area's order (tentative definitions `T x;`), predicted from LINK's and cl's rules.

    python tools/exe/commonorder.py              # predict our map's common area from the objects, check every address
    python tools/exe/commonorder.py --cl         # also predict each object's common order and COMM sizes from the
                                                 # names alone (C1's hash) and check them against the objects
    python tools/exe/commonorder.py --orig [-v]  # the original's in-group orders against the rule: renames per group
    python tools/exe/commonorder.py --hash NAME..  # C1 bucket of names (0..1023)

The rule (notes/vc6-data.md "Whole-exe: the common area order"), read from LINK.EXE / C1.DLL and checked with
cl/link tests:
- LINK 6.00.8447: a module's symbol pass (0x461b20) prepends every COMM symbol it is the first to see (the extern
  neither defined nor common yet) to the module's list (pmod+0x54, 0x464030); a later bigger COMM only raises the
  size. Modules are prepended to their library's list at creation (0x40ea45). After pass 1, 0x441f50 walks the
  libraries (the command-line objects first, then the libraries) and in each the modules newest first, and 0x441ee0
  / 0x441dc0 append one .bss contribution per common in list order, aligned to the next power of two of its size,
  at most 32. So: objects in REVERSE load order, inside an object REVERSE of its COFF symbol order; LIBC's members
  after all objects, also in reverse load order. No sort, no qsort: the msvcrt version does not matter here.
- cl 12.00.9044: C1 keeps every global in a 1024-bucket table, bucket = fold16(h) & 0x3ff with
  h = (h >> 4) + h * 4 + c over the name's characters (32-bit; fold16 = (h >> 16) ^ (h & 0xffff)), each bucket's
  chain prepended at the name's first declaration (an `extern` in a header counts). The object's symbol table lists
  the commons in the reverse of that table's walk (buckets 0..1023, chain newest first). The two reversals cancel:
  inside a group the commons lie in ascending bucket order, a bucket's names newest declared first.
- cl's COMM bump: a common of size S >= 0x2000 with S % 0x2000 < 0x40 is emitted as S + (65 - S % 64) // 2 when the
  next common of the same TU in that walk (the next one up in its group, if that TU owns it) is >= 0x1000 bytes.
  Externs, defined data and functions between them do not count, a smaller common between them stops it.
Checked (whole-exe session): all 593 commons of our map at their address, all 57 objects' order and COMM sizes from
the names alone, and every gap between the original's 568 commons. --orig groups the original's commons by the
object that owns ours (a run inside another group's run moves to that group, with a note) and counts the fewest
renames that give strictly ascending buckets with room for the renamed ones between them; renames change no code
(function bytes and order stay), the extents and bumps follow once the order matches. Reads build/link/exe/link.rsp,
exe.map, the objects, LIBC.LIB and the data maps datameasure caches (build/exe/datamap).
"""
import argparse, glob, os, re, struct, subprocess, sys, tempfile

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAP = os.path.join(ROOT, "build", "link", "exe", "exe.map")
RSP = os.path.join(ROOT, "build", "link", "exe", "link.rsp")
CACHE = os.path.join(ROOT, "build", "exe", "datamap")
MSVC = os.environ.get("REGUILD_TOOLCHAIN", r"C:\Tools\MSVC600-SP5PP")
COMMON_START = 0x6f3300
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


# ---- the two compilers' rules ------------------------------------------------------------------------------------

def bucket(name):
    """C1's bucket of a C identifier (without the leading underscore)."""
    h = 0
    for c in name.encode("latin-1"):
        h = ((h >> 4) + h * 4 + c) & 0xffffffff
    return ((h >> 16) ^ (h & 0xffff)) & 0x3ff


def walk(names, first_decl):
    """C1's table walk = the in-group order LINK produces: bucket ascending, a bucket's newest declaration first."""
    return sorted(names, key=lambda n: (bucket(n), -first_decl[n]))


def bump(size, nxt):
    """cl's extra COMM bytes for a common of `size` whose next common in the walk has `nxt` bytes (None: none)."""
    if nxt is not None and nxt >= 0x1000 and size >= 0x2000 and size % 0x2000 < 0x40:
        return (65 - size % 64) // 2
    return 0


def align(size):
    a = 1
    while a < size and a < 32:
        a *= 2
    return a


# ---- COFF -------------------------------------------------------------------------------------------------------

def symbols(b):
    """[(name, value, section, class)] of a COFF object's symbol table, aux records skipped."""
    mach, nsec, _, psym, nsym, _, _ = struct.unpack_from("<HHIIIHH", b, 0)
    strtab = psym + nsym * 18
    out, i = [], 0
    while i < nsym:
        o = psym + i * 18
        raw = b[o:o + 8]
        if raw[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw, 4)[0]
            nm = b[strtab + off:b.index(b"\0", strtab + off)].decode("latin-1")
        else:
            nm = raw.rstrip(b"\0").decode("latin-1")
        val, sec, _, cls, naux = struct.unpack_from("<IhHBB", b, o + 8)
        if nm == ".file" and naux:
            nm = ".file:" + b[o + 18:o + 18 + 18 * naux].rstrip(b"\0").decode("latin-1")
        out.append((nm, val, sec, cls))
        i += 1 + naux
    return out


def module(b):
    """(COMM symbols [(name, size)] in symbol order, defined externals, source file)."""
    syms = symbols(b)
    comm = [(n, v) for n, v, s, c in syms if s == 0 and c == 2 and v > 0]
    defined = {n for n, v, s, c in syms if s > 0 and c == 2}
    src = next((n[6:] for n, *_ in syms if n.startswith(".file:")), None)
    return comm, defined, src


def lib_members(path):
    import libbss
    out = {}
    for nm, data in libbss.members(path):
        base = nm.replace("\\", "/").split("/")[-1].lower()
        if base.endswith(".obj") and base not in out and data[:2] == b"\x4c\x01":
            out[base] = data
    return out


def verbose_loads():
    """[(library path, member)] in LINK's load order, from a /VERBOSE relink of link.rsp into a scratch directory."""
    tmp = tempfile.mkdtemp(prefix="commonorder_")
    rsp = open(RSP).read()
    rsp = re.sub(r"^/OUT:.*$", "/OUT:" + os.path.join(tmp, "v.exe").replace("\\", "\\\\"), rsp, flags=re.M)
    rsp = re.sub(r"^/MAP:.*$", lambda m: "/MAP:" + os.path.join(tmp, "v.map") + "\n/VERBOSE", rsp, flags=re.M)
    p = os.path.join(tmp, "v.rsp")
    open(p, "w").write(rsp)
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([os.path.join(MSVC, "VC98", "Bin"), os.path.join(MSVC, "Common", "MSDev98", "Bin"),
                                   env.get("PATH", "")])
    env["LIB"] = os.path.join(MSVC, "VC98", "Lib")
    r = subprocess.run([os.path.join(MSVC, "VC98", "Bin", "LINK.EXE"), "@" + p], cwd=ROOT, env=env,
                       capture_output=True, text=True, encoding="latin-1")
    if r.returncode:
        sys.exit("commonorder: the /VERBOSE relink failed:\n" + (r.stdout + r.stderr)[-1500:])
    loads = []
    for line in r.stdout.splitlines():
        m = re.match(r"\s*Loaded (.+?)\((.+)\)\s*$", line)
        if m:
            loads.append((m.group(1), m.group(2).replace("\\", "/").split("/")[-1].lower()))
    return loads


# ---- LINK's layout ----------------------------------------------------------------------------------------------

def link_order(mods):
    """mods: [(library or None, module id, [(sym, size)])] in load order -> [(sym, size, module id)] in LINK's
    allocation order, sizes the largest COMM seen."""
    seen, defined, size = set(), set(), {}
    lists, libs = {}, []
    for lib, mid, comm, defs in mods:
        defined |= defs
        if lib not in lists:
            lists[lib] = []
            libs.append(lib)
        lists[lib].insert(0, (mid, []))            # 0x40ea45: modules prepended to their library
        own = lists[lib][0][1]
        for n, v in comm:
            if n not in seen:
                seen.add(n)
                own.insert(0, n)                    # 0x464030: the first module to see it owns it, prepended
            size[n] = max(size.get(n, 0), v)
    out = []
    for lib in libs:                                # the command-line objects (None) first
        for mid, own in lists[lib]:
            out += [(n, size[n], mid) for n in own if n not in defined]
    return out


def read_map():
    comm = {}
    for line in open(MAP):
        m = re.match(r"\s*0003:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{8})\s+.*<common>", line)
        if m:
            comm[m.group(1)] = int(m.group(2), 16)
    return comm


def our_modules(with_libs=True):
    objs, libs = [], []
    for line in open(RSP):
        s = line.strip()
        if s.lower().endswith(".obj") and not s.startswith("/"):
            objs.append(s)
        elif s.lower().endswith(".lib") and not s.startswith("/"):
            libs.append(s)
    mods = []
    for o in objs:
        comm, defs, src = module(open(os.path.join(ROOT, o), "rb").read())
        mods.append((None, (o, src), comm, defs))
    if with_libs:
        cache = {}
        for lib, mem in verbose_loads():
            path = next((l for l in libs if os.path.basename(l).lower() == os.path.basename(lib).lower()), None)
            if path is None:                        # a default library (OLDNAMES ..): LINK found it on LIB
                path = os.path.join(MSVC, "VC98", "Lib", os.path.basename(lib))
            if path not in cache:
                full = path if os.path.isabs(path) else os.path.join(ROOT, path)
                cache[path] = lib_members(full) if os.path.exists(full) else {}
            data = cache[path].get(mem)
            if data:
                comm, defs, _ = module(data)
                mods.append((os.path.basename(path).upper(), (path, mem), comm, defs))
    return mods


def check_link(mods, mp):
    order = [(n, s, m) for n, s, m in link_order(mods) if n in mp]
    extra = set(mp) - {n for n, _, _ in order}
    at = min(mp.values())
    bad = 0
    for n, s, m in order:
        at = (at + align(s) - 1) // align(s) * align(s)
        if mp[n] != at:
            bad += 1
            if bad <= 20:
                print("  MISMATCH %-34s predicted 0x%08x  map 0x%08x" % (n, at, mp[n]))
            at = mp[n]
        at += s
    dropped = len(link_order(mods)) - len(order)
    print("LINK rule: %d commons in the map, %d predicted at their map address, %d off; %d not in the map "
          "(/OPT:REF drops them), %d in the map the objects do not explain" %
          (len(mp), len(order) - bad, bad, dropped, len(extra)))
    return bad == 0 and not extra


# ---- cl's side: the objects' own order and COMM sizes from the names ---------------------------------------------

def datamap():
    """{name: (original address, declared size, unit, src)} of every common the data maps know."""
    out = {}
    for f in glob.glob(os.path.join(CACHE, "*.txt")):
        unit = os.path.basename(f)[:-4]
        for line in open(f, encoding="utf-8", errors="replace"):
            m = re.search(r"at=0x([0-9a-f]+)\s+name=(\S+).*section=common\s+size=(\d+|0x[0-9a-f]+).*src=(\S+)", line)
            if m:
                out[m.group(2)] = (int(m.group(1), 16), int(m.group(3), 0), unit, m.group(4))
    return out


def first_declarations(src, names):
    """Rank of each name's first appearance in the preprocessed TU (cl /E with the project's include paths)."""
    inc = [os.path.join(ROOT, "include"), r"C:\Tools\DXSDK61\include", os.path.join(MSVC, "VC98", "Include")]
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([os.path.join(MSVC, "VC98", "Bin"), os.path.join(MSVC, "Common", "MSDev98", "Bin"),
                                   env.get("PATH", "")])
    env["INCLUDE"] = ";".join(inc)
    r = subprocess.run([os.path.join(MSVC, "VC98", "Bin", "CL.EXE"), "/nologo", "/E", src], cwd=ROOT, env=env,
                       capture_output=True, text=True, encoding="latin-1")
    rank, want = {}, set(names)
    for i, m in enumerate(re.finditer(r"[A-Za-z_][A-Za-z0-9_]*", r.stdout)):
        t = m.group()
        if t in want and t not in rank:
            rank[t] = i
    return rank


def check_cl(mods, dm):
    objs = bad_order = bad_size = ties = nb = 0
    for lib, (path, src), comm, _ in mods:
        if lib is not None or not comm:
            continue
        objs += 1
        names = [n[1:] for n, _ in comm]
        got = dict((n[1:], v) for n, v in comm)
        keys = [bucket(n) for n in names]
        rank = {n: 0 for n in names}
        if len(set(keys)) < len(keys):              # a shared bucket: the first declaration decides
            ties += len(keys) - len(set(keys))
            rank = first_declarations(src or path, names)
        w = walk(names, rank)
        if list(reversed(w)) != names:
            bad_order += 1
            print("  ORDER %s (%s): objects' %s.. predicted %s.." % (os.path.basename(path), src, names[:4],
                                                                      list(reversed(w))[:4]))
        for i, n in enumerate(w):
            if n not in dm:
                continue
            nxt = w[i + 1] if i + 1 < len(w) else None
            nsz = (dm[nxt][1] if nxt in dm else got[nxt]) if nxt else None
            pred = dm[n][1] + bump(dm[n][1], nsz)
            nb += pred != dm[n][1]
            if pred != got[n]:
                bad_size += 1
                print("  COMM %-30s declared 0x%x predicted 0x%x object 0x%x" % (n, dm[n][1], pred, got[n]))
    print("cl rule: %d objects with commons, %d in the predicted order (%d shared buckets settled by first "
          "declaration); COMM sizes: %d off, %d bumps predicted" % (objs, objs - bad_order, ties, bad_size, nb))


# ---- the original -----------------------------------------------------------------------------------------------

def strict_keep(keys, nb=1024):
    """Longest subsequence of positions whose buckets can stay: strictly increasing and with room for the renamed
    ones between them (bucket[j] - bucket[i] >= j - i, and room before the first and after the last)."""
    n = len(keys)
    best = [None] * n
    for j in range(n):
        if not (keys[j] >= j and keys[j] + (n - 1 - j) <= nb - 1):
            continue
        cand = (1, None)
        for i in range(j):
            if best[i] and keys[j] - keys[i] >= j - i and best[i][0] + 1 > cand[0]:
                cand = (best[i][0] + 1, i)
        best[j] = cand
    if not any(best):
        return []
    j = max((i for i in range(n) if best[i]), key=lambda i: best[i][0])
    keep = []
    while j is not None:
        keep.append(j)
        j = best[j][1]
    return keep[::-1]


def lnds(keys):
    import bisect
    t = []
    for x in keys:
        i = bisect.bisect_right(t, x)
        t[i:i + 1] = [x]
    return len(t)


def owners(mods):
    """{name: unit} of the object LINK gives each game common (the first one in link order with a COMM of it)."""
    out = {}
    for lib, (path, src), comm, _ in mods:
        if lib is None:
            unit = os.path.splitext(os.path.basename(src or path))[0]
            for n, _ in comm:
                out.setdefault(n[1:], unit)
    return out


def orig(dm, verbose, own):
    groups = {}
    for n, (a, s, u, src) in dm.items():
        groups.setdefault(own.get(n, u), []).append((a, n, s))
    # a run of one group's commons between two runs of another group in the original was that group's object's
    # (its TU defined them tentatively; the reader's unit only declared them)
    seq = sorted((x, u) for u, L in groups.items() for x in L)
    runs = []
    for x, u in seq:
        if runs and runs[-1][0] == u:
            runs[-1][1].append(x)
        else:
            runs.append((u, [x]))
    biggest = {}
    for u, xs in runs:
        biggest[u] = max(biggest.get(u, 0), len(xs))
    for i in range(1, len(runs) - 1):
        u, xs = runs[i]
        if runs[i - 1][0] == runs[i + 1][0] != u and len(xs) < biggest[u]:
            v = runs[i - 1][0]
            for x in xs:
                print("note: %s (ours: %s's group) lies inside %s's group in the original: %s's object defined it"
                      % (x[1], u, v, v))
                groups[u].remove(x)
                groups[v].append(x)
    rows, tot, ren_s, ren_t, gaps = [], 0, 0, 0, []
    for u, L in groups.items():
        L.sort()
        names = [n for _, n, _ in L]
        keys = [bucket(n) for n in names]
        keep = strict_keep(keys)
        r_s, r_t = len(L) - len(keep), len(L) - lnds(keys)
        tot += len(L); ren_s += r_s; ren_t += r_t
        # the original's gaps with cl's bump along the original order
        for i in range(len(L) - 1):
            (a, n, s), (a2, n2, s2) = L[i], L[i + 1]
            exp = (a + s + bump(s, s2) + align(s2) - 1) // align(s2) * align(s2)
            if exp != a2:
                gaps.append((u, n, s, n2, s2, exp, a2))
        widths = []
        kp = set(keep)
        for j in range(len(L)):
            if j in kp:
                continue
            lo_i = max([i for i in keep if i < j], default=None)
            hi_i = min([i for i in keep if i > j], default=None)
            lo = keys[lo_i] + (j - lo_i) if lo_i is not None else j
            hi = keys[hi_i] - (hi_i - j) if hi_i is not None else 1023 - (len(L) - 1 - j)
            widths.append((names[j], lo, hi))
        rows.append((L[0][0], u, len(L), r_s, r_t, widths, names, keys, keep))
    rows.sort()
    print("%-10s %-13s %4s %8s %8s %s" % ("start", "group", "n", "renames", ">= (ties)", "bucket room of the renamed"))
    for a, u, n, r_s, r_t, widths, names, keys, keep in rows:
        room = " ".join("%d" % (hi - lo + 1) for _, lo, hi in widths[:12]) + (" .." if len(widths) > 12 else "")
        print("0x%08x %-13s %4d %8d %8d   %s" % (a, u, n, r_s, r_t, room))
        if verbose and r_s:
            for j, nm in enumerate(names):
                if j in set(keep):
                    print("      keep   %-30s bucket %4d" % (nm, keys[j]))
                else:
                    w = next(x for x in widths if x[0] == nm)
                    print("      rename %-30s bucket %4d -> %d..%d" % (nm, keys[j], w[1], w[2]))
    print("total %d commons in %d groups: %d renames (strictly increasing buckets, no shared bucket), at least %d "
          "with shared buckets settled by declaration order; %d groups need none" %
          (tot, len(rows), ren_s, ren_t, sum(1 for r in rows if r[3] == 0)))
    print("original gaps that the alignment + cl's bump along the original order do not explain: %d" % len(gaps))
    for u, n, s, n2, s2, exp, a2 in gaps:
        print("  %-12s %s 0x%x -> %s 0x%x: expected 0x%08x, original 0x%08x" % (u, n, s, n2, s2, exp, a2))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--cl", action="store_true", help="also check each object's order and COMM sizes from the names")
    ap.add_argument("--orig", action="store_true", help="renames per group to reproduce the original's order")
    ap.add_argument("-v", action="store_true", help="with --orig: which names stay and the buckets the others need")
    ap.add_argument("--hash", nargs="+", metavar="NAME")
    ap.add_argument("--no-libs", action="store_true", help="skip the /VERBOSE relink (LIBC's commons unchecked)")
    a = ap.parse_args()
    if a.hash:
        for n in a.hash:
            print("%-32s %4d" % (n, bucket(n)))
        return
    if a.orig:
        orig(datamap(), a.v, owners(our_modules(False)))
        return
    mods = our_modules(not a.no_libs)
    mp = read_map()
    if a.no_libs:
        own = {n for _, _, c, _ in mods for n, _ in c}
        mp = {n: v for n, v in mp.items() if n in own}
    check_link(mods, mp)
    if a.cl:
        check_cl(mods, datamap())


if __name__ == "__main__":
    main()
