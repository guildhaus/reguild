"""extract_assets: write the opaque resource assets of the user's own copy of the original image into the build dir.

    python -I tools/build/extract_assets.py --image <original.exe> --sha256 <hex> --out <dir> FILE...

It does what `dcp resources extract` did for the CMake build. First it checks the image's sha256 against the declared
one. Nothing is written when the hashes differ. Then it writes each FILE that the resource script names into <dir>,
and rewrites a file only when its content changes, so Ninja's timestamps stay quiet. No byte of an asset is
committed. The resource script (res/<target>.rc) is source and names the files.

Supported names (dcp's draft names them this way): icon_<id>.ico, an RT_GROUP_ICON with its RT_ICON images as an .ico
file. dcp builds .ico files the same way (resources.rs icon_file). It uses the group's language when there is one,
else the first. Other asset kinds (cursors, bitmaps, raw data) are not needed by gildegold and are refused.
"""
import argparse, hashlib, os, re, struct, sys

RT_ICON, RT_GROUP_ICON = 3, 14


def pe_resources(d):
    """{type: {name: {lang: bytes}}} of a PE image's .rsrc (ids only, as gildegold's)."""
    pe = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, pe + 6)[0]
    opt = pe + 24
    magic = struct.unpack_from("<H", d, opt)[0]
    dd = opt + (96 if magic == 0x10B else 112)
    rva, size = struct.unpack_from("<II", d, dd + 2 * 8)
    secs = []
    so = opt + struct.unpack_from("<H", d, pe + 20)[0]
    for i in range(nsec):
        vsize, va, rsize, raw = struct.unpack_from("<IIII", d, so + 40 * i + 8)
        secs.append((va, max(vsize, rsize), raw))

    def off(r):
        for va, sz, raw in secs:
            if va <= r < va + sz:
                return raw + r - va
        raise ValueError(f"rva {r:#x} in no section")

    base = off(rva)

    def directory(o):
        n_named, n_id = struct.unpack_from("<HH", d, o + 12)
        for k in range(n_named + n_id):
            name, target = struct.unpack_from("<II", d, o + 16 + 8 * k)
            if name & 0x80000000:
                ln = struct.unpack_from("<H", d, base + (name & 0x7FFFFFFF))[0]
                name = d[base + (name & 0x7FFFFFFF) + 2: base + (name & 0x7FFFFFFF) + 2 + 2 * ln].decode("utf-16-le")
            yield name, target

    out = {}
    for t, t_off in directory(base):
        for n, n_off in directory(base + (t_off & 0x7FFFFFFF)):
            for lang, e in directory(base + (n_off & 0x7FFFFFFF)):
                drva, dsize = struct.unpack_from("<II", d, base + e)
                out.setdefault(t, {}).setdefault(n, {})[lang] = d[off(drva): off(drva) + dsize]
    return out


def icon_file(group, image):
    """An .ico from a group (GRPICONDIR) and its images: ICONDIR, one 16-byte entry per image, the images."""
    reserved, kind, n = struct.unpack_from("<HHH", group, 0)
    if reserved != 0 or kind != 1:
        raise ValueError("not an icon group")
    head = bytearray(struct.pack("<HHH", 0, 1, n))
    body = bytearray()
    at = 6 + 16 * n
    for i in range(n):
        e = group[6 + 14 * i: 6 + 14 * i + 14]
        iid = struct.unpack_from("<H", e, 12)[0]
        data = image(iid)
        if struct.unpack_from("<I", e, 8)[0] != len(data):
            raise ValueError(f"icon {iid}: the group's size differs from the image's")
        head += e[:12] + struct.pack("<I", at)
        at += len(data)
        body += data
    return bytes(head + body)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--image", required=True)
    ap.add_argument("--sha256", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("files", nargs="+")
    a = ap.parse_args()
    d = open(a.image, "rb").read()
    sha = hashlib.sha256(d).hexdigest()
    if sha.lower() != a.sha256.lower():
        sys.exit(f"extract_assets: {a.image} has sha256 {sha}, the declared one is {a.sha256}: nothing extracted")
    res = pe_resources(d)
    os.makedirs(a.out, exist_ok=True)
    for f in a.files:
        m = re.fullmatch(r"icon_(\d+)\.ico", f)
        if not m:
            sys.exit(f"extract_assets: {f}: only icon groups (icon_<id>.ico) are supported")
        langs = res.get(RT_GROUP_ICON, {}).get(int(m.group(1)))
        if not langs:
            sys.exit(f"extract_assets: the image has no icon group {m.group(1)}")
        lang = next(iter(langs))
        icons = res.get(RT_ICON, {})
        data = icon_file(langs[lang], lambda i: icons[i].get(lang) or next(iter(icons[i].values())))
        path = os.path.join(a.out, f)
        if not os.path.exists(path) or open(path, "rb").read() != data:
            with open(path, "wb") as fh:
                fh.write(data)


if __name__ == "__main__":
    main()
