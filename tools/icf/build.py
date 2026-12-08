"""build.py: builds tools/icf/icfs.c into build/icf/icfs.exe with the toolchain's VC6 CL (decompanion.toml
[toolchain] root), so the searches link VC6's own C runtime.

    uv run python tools/icf/build.py            build (again) and print the executable's path

icfs.c carries its own port of VC6 LIBC's qsort (the sort LINK's /OPT:ICF uses in the patched toolchain); any C
compiler builds it. Output: build/icf/icfs.exe (the .obj beside it).
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import target                                           # noqa: E402


def env():
    """the environment VC6 CL needs: PATH, INCLUDE, LIB of the toolchain"""
    r = target.toolchain_root()
    e = dict(os.environ)
    e['PATH'] = os.pathsep.join([os.path.join(r, 'VC98', 'Bin'), os.path.join(r, 'Common', 'MSDev98', 'Bin'), e['PATH']])
    e['INCLUDE'] = os.path.join(r, 'VC98', 'Include')
    e['LIB'] = os.path.join(r, 'VC98', 'Lib')
    return e


def cl():
    return os.path.join(target.toolchain_root(), 'VC98', 'Bin', 'CL.EXE')


def main():
    out = os.path.join(ROOT, 'build', 'icf')
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'icfs.exe')
    r = subprocess.run([cl(), '/nologo', '/O2', '/Fe' + exe, '/Fo' + os.path.join(out, 'icfs.obj'),
                        os.path.join(HERE, 'icfs.c')], env=env(), capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    print(exe)


if __name__ == '__main__':
    main()
