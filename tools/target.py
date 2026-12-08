"""The binaries of decompanion.toml's [[target]] tables, for the tools: which target a run works on, its flags,
the address its functions carry, and where its caches go.

    import target                                   # tools/ on sys.path (the tools insert it)
    target.option(ap)                               # --target NAME, default: the first [[target]] (dcp's default)
    a = ap.parse_args()
    target.dcp(a.target, "try", name, path)         # ["dcp", "--target", NAME, ...] (no --target for the default)
    target.cflags(a.target)                         # the target's cflags and /DDCP_TARGET_<name>, as dcp compiles
    target.addresses("/* 0x4616d0, server:0x10001000, ...")   # {"exe": 0x4616d0, "server": 0x10001000}
    target.cache(os.path.join(ROOT, "build", "climb"), a.target)   # the default target's path, else PATH/NAME
    target.original(a.target), target.linked(a.target)   # the original image, ours (build/link/NAME/..)
    target.linkdir(a.target), target.toolchain_root()     # build/link/NAME; the VC6 install ([paths] expanded)

The defaults keep every tool as it was for the default target: no --target passed to dcp, the caches where they
were. A unit is compiled per target with DCP_TARGET_<name> defined (decompanion README, "Several binaries from
one source tree"), so a tool that compiles a unit for a target passes cflags(name); per-unit overrides
([[toolchain.unit]]) are not read: the project has none.
"""
import os, re, tomllib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# dcp's lead addresses (srcscan.rs LEAD_ADDRS): `0x..` (the default target) or `NAME:0x..`, separated by , or /
ITEM = r"(?:[A-Za-z][A-Za-z0-9_-]*:)?0x[0-9a-fA-F]+"
LEAD = re.compile(r"\s*(%s(?:\s*[,/]\s*%s)*)" % (ITEM, ITEM))
ONE = re.compile(r"(?:([A-Za-z][A-Za-z0-9_-]*):)?(0x[0-9a-fA-F]+)")
_tables = None


def tables():
    """the [[target]] tables of decompanion.toml, in file order"""
    global _tables
    if _tables is None:
        with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
            t = tomllib.load(f).get("target", [])
        _tables = t if isinstance(t, list) else [t]
    return _tables


def names():
    return [t["name"] for t in tables()]


def default():
    """dcp's default target: the first [[target]]"""
    return names()[0]


def table(name=None):
    name = name or default()
    for t in tables():
        if t["name"] == name:
            return t
    raise SystemExit("no target %s in decompanion.toml (targets: %s)" % (name, ", ".join(names())))


def option(ap):
    """--target NAME on an argparse parser (default: the default target)"""
    ap.add_argument("--target", default=default(), choices=names(),
                    help="the binary to work on (decompanion.toml [[target]]; default %s)" % default())


def define(name=None):
    """DCP_TARGET_<name> (dcp's frontend::target_macro: a character outside [A-Za-z0-9_] becomes _)"""
    return "DCP_TARGET_" + re.sub(r"[^A-Za-z0-9_]", "_", name or default())


def cflags(name=None):
    """the flags dcp compiles a unit of the target with: its declared cflags, then /DDCP_TARGET_<name>"""
    return list(table(name).get("cflags", [])) + ["/D" + define(name)]


def dcp(name, *args):
    """a dcp command line for the target: --target only for another target than the default (as before)"""
    return ["dcp"] + (["--target", name] if name and name != default() else []) + list(args)


def pop(argv):
    """the target a positional command line names (`--target NAME` or `--target=NAME` anywhere in it), taken out of
    argv in place; the default target when it names none"""
    for i, x in enumerate(argv):
        if x == "--target" and i + 1 < len(argv):
            name = argv[i + 1]
            del argv[i:i + 2]
            return table(name)["name"]
        if x.startswith("--target="):
            del argv[i]
            return table(x.split("=", 1)[1])["name"]
    return default()


def addresses(comment):
    """{target: address} of a function comment's lead addresses (`/* 0x4616d0, server:0x10001000, text */`); a bare
    address is the default target's; the first address of a target counts"""
    s = re.sub(r"^\s*/\*", "", comment)
    m = LEAD.match(s)
    out = {}
    if m:
        for t, a in ONE.findall(m.group(1)):
            out.setdefault(t or default(), int(a, 16))
    return out


def address(comment, name=None):
    """the comment's address of the target, or None"""
    return addresses(comment).get(name or default())


def cache(path, name=None):
    """a cache directory of the target: PATH for the default target (where it always was), PATH/NAME otherwise"""
    return path if not name or name == default() else os.path.join(path, name)


def tag(name=None):
    """a file name prefix of the target: "" for the default target, NAME_ otherwise"""
    return "" if not name or name == default() else name + "_"


_paths = None


def paths():
    """decompanion.toml's [paths], with decompanion.local.toml's [paths] over them (another machine's directories)"""
    global _paths
    if _paths is None:
        with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
            _paths = dict(tomllib.load(f).get("paths", {}))
        local = os.path.join(ROOT, "decompanion.local.toml")
        if os.path.exists(local):
            with open(local, "rb") as f:
                _paths.update(tomllib.load(f).get("paths", {}))
    return _paths


def expand(s):
    """a decompanion.toml path with its `{name}` placeholders replaced from [paths]"""
    return re.sub(r"\{([A-Za-z0-9_]+)\}", lambda m: paths().get(m.group(1), m.group(0)), s)


def original(name=None):
    """the original image of the target (its [[target]] path)"""
    return expand(table(name)["path"])


def linkdir(name=None):
    """the directory dcp links the target in: build/link/NAME (link.rsp, link.log, NAME.map, the image)"""
    return os.path.join(ROOT, "build", "link", table(name)["name"])


def linked(name=None):
    """our linked image of the target: build/link/NAME/<the original's file name>"""
    return os.path.join(linkdir(name), os.path.basename(original(name)))


def toolchain_root():
    """[toolchain] root (the VC6 install: VC98/Bin/CL.EXE, LINK.EXE; LINK patched to LIBC's qsort)"""
    with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
        return expand(tomllib.load(f)["toolchain"]["root"])
