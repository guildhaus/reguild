"""vc6cl: the compiler launcher of the CMake build (CMakeLists.txt, cmake/vc6.cmake). It runs VC6 CL.EXE as dcp did.

    python -I tools/build/vc6cl.py --root <source dir> --vc6 <toolchain root> [--sysinclude DIR]... -- <CL.EXE> <args...>

CMake's Ninja generator passes absolute paths to the sources and include directories. VC6 CL spells `__FILE__` the
way the command line names the file. `assert`, `err_Log(__FILE__, ...)` and `d3d_Error(__FILE__, ...)` put that
string into .data, and LINK keeps .data even where /OPT:REF drops the code. So the launcher:

  * runs CL in the source dir and rewrites every path under it to the relative Windows spelling: `src\\net.c`,
    `/Iinclude`. These are the paths dcp used (cwd = project root);
  * sets PATH (VC98/Bin and Common/MSDev98/Bin: CL loads MSPDB60.DLL) and INCLUDE (--sysinclude: the toolchain's include
    dirs, which come after the command line's /I as with dcp). The caller's environment adds nothing: LIB and INCLUDE come only
    from here;
  * takes `--vc6-depfile=<path>` (CMAKE_DEPFILE_FLAGS_C) off the command line. VC6 has no /showIncludes. A `CL /E`
    of the same unit runs beside the compile, and its `#line` files become a Makefile depfile for Ninja (deps = gcc);
  * drops CL's echo of the file name and fails on D4002 (an option CL ignores). dcp did the same.

/Fo stays as CMake gives it (absolute, under the build dir). CL writes the object path into the object's .debug$S
(S_OBJNAME). The image does not contain it, because LINK drops .debug$S without /DEBUG.
"""
import os, re, subprocess, sys

def main():
    argv = sys.argv[1:]
    root = vc6 = None
    sysinc = []
    while argv and argv[0] != "--":
        k = argv.pop(0)
        if k == "--root":
            root = os.path.abspath(argv.pop(0))
        elif k == "--vc6":
            vc6 = os.path.abspath(argv.pop(0))
        elif k == "--sysinclude":
            sysinc.append(os.path.normpath(argv.pop(0)))
        else:
            sys.exit(f"vc6cl: unknown option {k}")
    argv = argv[1:]
    if not root or not vc6 or not argv:
        sys.exit("vc6cl: usage: vc6cl.py --root DIR --vc6 DIR -- CL.EXE ARGS...")
    build_cwd = os.getcwd()
    root_l = root.lower().rstrip("\\/") + os.sep

    def rel(p):
        """A path under the source dir as dcp spelt it (relative, backslashes); every other path absolute."""
        a = os.path.normpath(os.path.join(build_cwd, p))
        if a.lower().startswith(root_l):
            return a[len(root_l):]
        return a

    exe, args = argv[0], argv[1:]
    depfile = None
    out_args = []
    obj = None
    for a in args:
        u = a.upper()
        if a.startswith("--vc6-depfile="):
            depfile = os.path.join(build_cwd, a.split("=", 1)[1])
        elif u.startswith(("/I", "-I")) and len(a) > 2:
            out_args.append("/I" + rel(a[2:]))
        elif u.startswith(("/FO", "-FO")):
            obj = os.path.normpath(os.path.join(build_cwd, a[3:]))
            out_args.append("/Fo" + obj)
        elif u.startswith(("/D", "-D")) and len(a) > 2:
            out_args.append("/D" + a[2:])
        elif not a.startswith(("/", "-")) and os.path.exists(os.path.join(build_cwd, a)):
            out_args.append(rel(a))
        else:
            out_args.append(a)
    src = out_args[-1]

    bindir = os.path.join(vc6, "VC98", "Bin")
    env = {k: v for k, v in os.environ.items() if k.upper() not in ("PATH", "INCLUDE", "LIB", "CL", "_CL_", "LNKCRT_TIME")}
    env["PATH"] = os.pathsep.join([bindir, os.path.join(vc6, "Common", "MSDev98", "Bin"), os.environ.get("SystemRoot", r"C:\Windows") + r"\System32"])
    env["INCLUDE"] = ";".join(sysinc)  # the toolchain's include dirs (--sysinclude), searched after the command line's /I
    if obj:
        os.makedirs(os.path.dirname(obj), exist_ok=True)

    pre = None
    if depfile:
        # the include set: CL /E with the same /D /U /I and language options, beside the compile
        pargs = [a for a in out_args[:-1] if a[:2].upper() in ("/D", "/U", "/I") or a.upper() in ("/X", "/J", "/ZA", "/ZE")]
        pre = subprocess.Popen([exe, "/nologo", "/E", *pargs, src], cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    cp = subprocess.run([exe, *out_args], cwd=root, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    text = cp.stdout.decode("cp1252", "replace").replace("\r\n", "\n")
    lines = [l for l in text.split("\n") if l.strip() and l.strip() != os.path.basename(src)]
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    code = cp.returncode
    if code == 0 and re.search(r"\bwarning D4\d\d\d\b|\bCommand line warning D", text):
        sys.stdout.write("vc6cl: CL ignored an option (D4xxx): the object is not the one the command asks for\n")
        code = 1
    if pre is not None:
        out, _ = pre.communicate()
        if code == 0:
            files = []
            seen = set()
            for m in re.finditer(rb'^#line\s+\d+\s+"((?:\\.|[^"\\])*)"', out, re.M):
                f = m.group(1).decode("cp1252").replace("\\\\", "\\")
                a = os.path.normpath(os.path.join(root, f))
                # a `#line N "D:\develop\..."` of the sources names the original's path: not a file of this build
                if a.lower() not in seen and os.path.isfile(a):
                    seen.add(a.lower())
                    files.append(a)
            esc = lambda p: p.replace("\\", "/").replace(" ", "\\ ")
            target = os.path.relpath(obj, build_cwd) if obj else "out"
            with open(depfile, "w", encoding="utf-8") as f:
                f.write(esc(target) + ": \\\n" + "".join(f"  {esc(x)} \\\n" for x in files) + "\n")
    if code != 0 and obj and os.path.exists(obj):
        os.remove(obj)
    sys.exit(code)

if __name__ == "__main__":
    main()
