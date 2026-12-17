"""comdatkey.py: the /OPT:ICF sort key (raw size, relocation count) of every executable COMDAT of a C file, compiled
as the build compiles a unit of the target (its cflags and /DREGUILD_TARGET_<name>, /c, its /I dirs and src/ on the
path, its toolchain include dirs as INCLUDE: tools/target.py reads them from `ninja -t commands`).

    uv run python tools/icf/comdatkey.py FILE.c [FILE.c ...] [--target server]

Use: size a removed function's body for the ICF fit before it goes into a unit (icfs.c's searches name the keys
that keep the image's survivors; this says which key a candidate body has). A key is LINK's: the COMDAT's raw size
including the trailing int3 fill VC6 writes, and its relocation count. The output per COMDAT: size, relocations,
symbol, file. Objects go to build/icf/comdatkey/.
"""
import argparse, os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import target                                           # noqa: E402
from icfsim import code_comdats                         # noqa: E402
from build import cl, env                               # noqa: E402


def keys(path, name):
    """[(size, relocations, symbol)] of the executable COMDATs of one C file compiled for target NAME"""
    out = os.path.join(ROOT, 'build', 'icf', 'comdatkey')
    os.makedirs(out, exist_ok=True)
    obj = os.path.join(out, os.path.splitext(os.path.basename(path))[0] + '.obj')
    inc = target.include_dirs(name) + [os.path.join(ROOT, 'include'), os.path.join(ROOT, 'src')]
    e = env()
    e['INCLUDE'] = ';'.join(os.path.normpath(d) for d in target.sysinclude(name))   # the build's (DX8 for the TL)
    r = subprocess.run([cl(), '/nologo', '/c'] + target.cflags(name) + ['/I' + d for d in dict.fromkeys(inc)] +
                       ['/Fo' + obj, os.path.abspath(path)], env=e, capture_output=True, text=True, cwd=ROOT)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    return [(c['size'], c['nrel'], c['name']) for c in code_comdats(open(obj, 'rb').read())]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    target.option(ap)
    ap.add_argument('files', nargs='+', metavar='FILE.c')
    a = ap.parse_args()
    for f in a.files:
        for size, nrel, sym in keys(f, a.target):
            print('%5d %3d  %-40s %s' % (size, nrel, sym, f))


if __name__ == '__main__':
    main()
