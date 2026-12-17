"""The binaries of decompanion.toml's [[target]] tables, for the tools: which target a run works on, its flags,
the address its functions carry, and where its caches go. The build settings are the build's (CMakeLists.txt, built
in decompanion.toml's [build] dir): flags and object order come from `ninja -t commands`, as dcp reads them, and the
VC6 install from the build's CMakeCache.txt.

    import target                                   # tools/ on sys.path (the tools insert it)
    target.option(ap)                               # --target NAME, default: the first [[target]] (dcp's default)
    a = ap.parse_args()
    target.dcp(a.target, "try", name, path)         # ["dcp", "--target", NAME, ...] (no --target for the default)
    target.cflags(a.target)                         # the target's CL flags with /DREGUILD_TARGET_<name>, as the build's
    target.units(a.target)                          # the target's sources in link order ("src/srv/cm.c", ...)
    target.sysinclude(a.target)                     # the toolchain include dirs (INCLUDE) of its compiles
    target.addresses("/* 0x4616d0, server:0x10001000, ...")   # {"exe": 0x4616d0, "server": 0x10001000}
    target.cache(os.path.join(ROOT, "build", "climb"), a.target)   # the default target's path, else PATH/NAME
    target.original(a.target), target.linked(a.target)   # the original image, ours (build/link/NAME/..)
    target.linkdir(a.target), target.toolchain_root()     # build/link/NAME; the VC6 install ([paths] expanded)

The defaults keep every tool as it was for the default target: no --target passed to dcp, the caches where they
were. A unit is compiled per target with REGUILD_TARGET_<name> defined (decompanion README, "Several binaries from
one source tree"), so a tool that compiles a unit for a target passes cflags(name). Every unit of a target has
the same flags in CMakeLists.txt; cflags() reads its first compile command.
"""
import os, re, subprocess, tomllib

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
    """REGUILD_TARGET_<name> (defined by CMakeLists.txt; a character outside [A-Za-z0-9_] becomes _)"""
    return "REGUILD_TARGET_" + re.sub(r"[^A-Za-z0-9_]", "_", name or default())


def build_dir():
    """the build directory (decompanion.toml [build] dir): CMake + Ninja's, configured by
    cmake -G Ninja -B build-cmake --toolchain cmake/vc6.cmake"""
    with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
        return os.path.join(ROOT, tomllib.load(f).get("build", {}).get("dir", "build-cmake"))


_commands = {}


def commands(name=None):
    """the build's command lines of the target's output ([[target]] output), in order: `ninja -t commands`"""
    name = table(name)["name"]
    if name not in _commands:
        with open(os.path.join(ROOT, "decompanion.toml"), "rb") as f:
            ninja = expand(tomllib.load(f).get("build", {}).get("ninja", "ninja"))
        if os.sep in ninja or "/" in ninja:   # a path (relative: to the repository, as dcp reads it)
            ninja = os.path.join(ROOT, ninja)
        r = subprocess.run([ninja, "-C", build_dir(), "-t", "commands", table(name)["output"]],
                           capture_output=True, text=True)
        if r.returncode:
            raise SystemExit("ninja -t commands %s: %s (configure the build: cmake -G Ninja -B build-cmake "
                             "--toolchain cmake/vc6.cmake)" % (table(name)["output"], (r.stderr or r.stdout).strip()))
        _commands[name] = r.stdout.splitlines()
    return _commands[name]


def cflags(name=None):
    """the flags the build compiles a unit of the target with (/DREGUILD_TARGET_<name> among them): the first compile
    command's CL options but /nologo /c, the include dirs, /Fo and the launcher's own (--vc6-*)"""
    for line in commands(name):
        if "CL.EXE " not in line.upper() or " /c " not in line:
            continue
        cl = line.split(" -- ", 1)[-1].split()[1:]
        out = [x for x in cl if x.startswith("/") and x.lower() not in ("/nologo", "/c")
               and not x.startswith(("/I", "/Fo"))]
        if "/D" + define(name) not in out:
            out.append("/D" + define(name))
        return out
    raise SystemExit("no compile command for target %s in the build" % table(name)["name"])


def sysinclude(name=None):
    """the toolchain include dirs the build compiles a unit of the target with (the launcher's --sysinclude, which
    tools/build/vc6cl.py puts into INCLUDE after the command line's /I), in order"""
    for line in commands(name):
        if "CL.EXE " not in line.upper() or " /c " not in line:
            continue
        return re.findall(r"--sysinclude\s+(\S+)", line.split(" -- ", 1)[0])
    raise SystemExit("no compile command for target %s in the build" % table(name)["name"])


def include_env(name=None, fallback=None):
    """INCLUDE for a tool's compile of the target: the build's toolchain include dirs in the build's order (the TL's
    DXSDK81 before DXSDK61 and VC98), so a tool's compile finds the headers the build's does; fallback (a string)
    when the build is not configured"""
    try:
        return ";".join(d.replace("/", "\\") for d in sysinclude(name))
    except SystemExit:
        if fallback is None:
            raise
        return fallback


def include_dirs(name=None):
    """the /I dirs of the target's first compile command (absolute, as CMake gives them)"""
    for line in commands(name):
        if "CL.EXE " not in line.upper() or " /c " not in line:
            continue
        return [x[2:] for x in line.split(" -- ", 1)[-1].split()[1:] if x.startswith("/I")]
    raise SystemExit("no compile command for target %s in the build" % table(name)["name"])


def units(name=None):
    """the target's sources in the link's object order ("src/srv/cm.c"), from the build's LINK command line"""
    for line in reversed(commands(name)):
        if "LINK.EXE" in line.upper():
            objs = re.findall(r"CMakeFiles[\\/][^\\/\s]+\.dir[\\/](\S+?)\.obj(?=\s|$)", line)
            return [o.replace("\\", "/") for o in objs]
    raise SystemExit("no link command for target %s in the build" % table(name)["name"])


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
    """the directory dcp links the target in: build/link/NAME (link.cmd, link.log, the map, the image)"""
    return os.path.join(ROOT, "build", "link", table(name)["name"])


def linked(name=None):
    """our linked image of the target: build/link/NAME/<the original's file name>"""
    return os.path.join(linkdir(name), os.path.basename(original(name)))


def toolchain_root():
    """the build's VC6 install (VC6_ROOT of build-cmake/CMakeCache.txt: VC98/Bin/CL.EXE, LINK.EXE; LINK patched to
    LIBC's qsort)"""
    with open(os.path.join(build_dir(), "CMakeCache.txt"), encoding="utf-8") as f:
        for line in f:
            if line.startswith("VC6_ROOT:"):
                return line.split("=", 1)[1].strip()
    raise SystemExit("no VC6_ROOT in the build's CMakeCache.txt")

