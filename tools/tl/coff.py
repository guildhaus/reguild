"""coff: just enough of COFF objects, archives, PE images and VC6 /MAP files for the TL tools (tools/tl/).

    obj = Obj(data)                  # sections (name, data, relocs, chars), symbols (name, value, secnum, class)
    for name, body in members(lib)   # an archive's members (long names resolved), linker members skipped
    img = Image(path)                # sections; img.read(va, n); img.text -> (va, bytes)
    syms = read_map(path)            # [(name, va, is_func, objname, static)] of a VC6 LINK /MAP

Python's standard library only.
"""
import re, struct

IMAGE_SCN_CNT_CODE = 0x20
IMAGE_SCN_LNK_COMDAT = 0x1000
REL_DIR32, REL_DIR32NB, REL_REL32 = 0x06, 0x07, 0x14


class Section:
    __slots__ = ("index", "name", "data", "size", "relocs", "chars", "comdat_sym", "selection")

    def __repr__(self):
        return "Section(%d %s size=%d relocs=%d)" % (self.index, self.name, self.size, len(self.relocs))


class Obj:
    def __init__(self, data):
        mach, nsec, _ts, symoff, nsym, optsz, _ch = struct.unpack_from("<HHIIIHH", data, 0)
        if mach != 0x14c:
            raise ValueError("not an x86 COFF object (machine 0x%x)" % mach)
        strtab = symoff + nsym * 18
        def sname(raw):
            if raw[:4] == b"\0\0\0\0":
                o = strtab + struct.unpack_from("<I", raw, 4)[0]
                return data[o:data.index(b"\0", o)].decode("latin1")
            return raw.rstrip(b"\0").decode("latin1")
        self.symbols = []   # (name, value, secnum (1-based), type, storage class), index = symbol index (aux: None)
        aux_of = {}
        j = 0
        while j < nsym:
            e = data[symoff + j * 18:symoff + j * 18 + 18]
            val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", e, 8)
            self.symbols.append((sname(e[:8]), val, sec, typ, cls))
            for k in range(naux):
                self.symbols.append(None)
                aux_of[j] = data[symoff + (j + 1) * 18:symoff + (j + 1) * 18 + 18]
            j += 1 + naux
        self.sections = []
        for i in range(nsec):
            h = data[20 + optsz + i * 40:20 + optsz + i * 40 + 40]
            s = Section()
            s.index = i + 1
            s.name = sname(h[:8]) if not h[:1] == b"/" else h[:8].rstrip(b"\0").decode("latin1")
            if s.name.startswith("/") and s.name[1:].isdigit():
                o = strtab + int(s.name[1:])
                s.name = data[o:data.index(b"\0", o)].decode("latin1")
            vsz, va, size, ptr, rptr, _lptr, nrel, _nln, chars = struct.unpack_from("<IIIIIIHHI", h, 8)
            s.size, s.chars = size, chars
            s.data = data[ptr:ptr + size] if ptr else b"\0" * size
            s.relocs = []
            for r in range(nrel):
                off, si, typ = struct.unpack_from("<IIH", data, rptr + r * 10)
                s.relocs.append((off, typ, si))
            s.comdat_sym, s.selection = None, 0
            self.sections.append(s)
        # COMDAT: the section symbol's aux gives the selection; the next symbol of the section is the COMDAT symbol
        for j, sym in enumerate(self.symbols):
            if sym is None:
                continue
            name, val, sec, typ, cls = sym
            if sec <= 0 or sec > nsec:
                continue
            s = self.sections[sec - 1]
            if not s.chars & IMAGE_SCN_LNK_COMDAT:
                continue
            if cls == 3 and val == 0 and name == s.name and j in aux_of:
                s.selection = aux_of[j][14]
            elif s.comdat_sym is None and cls in (2, 3) and name != s.name:
                s.comdat_sym = name

    def sym_name(self, index):
        s = self.symbols[index]
        return s[0] if s else None


def members(path_or_data):
    """(name, body) of each member of a COFF archive, the linker members and the longnames member skipped"""
    d = path_or_data if isinstance(path_or_data, bytes) else open(path_or_data, "rb").read()
    if d[:8] != b"!<arch>\n":
        raise ValueError("not an archive")
    off, longnames = 8, b""
    while off + 60 <= len(d):
        h = d[off:off + 60]
        name = h[:16].decode("latin1").rstrip()
        size = int(h[48:58])
        body = d[off + 60:off + 60 + size]
        if name == "//":
            longnames = body
        elif name != "/":
            if name.startswith("/") and name[1:].isdigit():
                o = int(name[1:])
                name = longnames[o:longnames.index(b"\0", o)].decode("latin1")
            elif name.endswith("/"):
                name = name[:-1]
            yield name, body
        off += 60 + size
        off += off & 1


def is_short_import(body):
    return body[:4] == b"\0\0\xff\xff"


class Image:
    def __init__(self, path):
        self.data = d = open(path, "rb").read()
        pe = struct.unpack_from("<I", d, 0x3c)[0]
        nsec, optsz = struct.unpack_from("<H", d, pe + 6)[0], struct.unpack_from("<H", d, pe + 20)[0]
        self.base = struct.unpack_from("<I", d, pe + 24 + 28)[0]
        self.sections = []
        for i in range(nsec):
            h = d[pe + 24 + optsz + i * 40:pe + 24 + optsz + i * 40 + 40]
            name = h[:8].rstrip(b"\0").decode("latin1")
            vsz, va, rsz, rptr = struct.unpack_from("<IIII", h, 8)
            self.sections.append((name, self.base + va, vsz, rptr, rsz))

    def section(self, name):
        for s in self.sections:
            if s[0] == name:
                return s
        raise KeyError(name)

    def read(self, va, n):
        for name, sva, vsz, rptr, rsz in self.sections:
            if sva <= va < sva + max(vsz, rsz):
                o = va - sva
                raw = self.data[rptr + o:rptr + min(o + n, rsz)] if o < rsz else b""
                return raw + b"\0" * (n - len(raw))
        raise ValueError("0x%x outside the image" % va)

    def bytes_of(self, name):
        _n, va, vsz, rptr, rsz = self.section(name)
        return va, self.data[rptr:rptr + min(vsz, rsz)]


MAP_LINE = re.compile(r"^\s*([0-9a-f]{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})\s+(f\s+)?(i\s+)?(\S+)?\s*$")


def read_map(path):
    """the publics and statics of a VC6 /MAP: (name, va, is_func, objname, static)"""
    out, static = [], False
    for line in open(path, encoding="latin1"):
        if line.startswith(" Static symbols"):
            static = True
            continue
        m = MAP_LINE.match(line)
        if not m:
            continue
        sec, _off, name, va, f, _i, obj = m.groups()
        if sec == "0000":
            continue
        out.append((name, int(va, 16), bool(f), obj or "", static))
    return out


def undecorate(name):
    """dcp's table name of a map symbol: _f, _f@8, @f@8 -> f; C++ names stay decorated"""
    if name.startswith("?"):
        return name
    if name.startswith("_") or name.startswith("@"):
        name = name[1:]
    m = re.match(r"^(.*)@\d+$", name)
    return m.group(1) if m else name
