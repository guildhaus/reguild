"""mss_lib: make the Miles Sound System import library mss32.lib in the original's format with VC6's own tools.

    python tools/toolchain/mss_lib.py [--dll "<game>/Mss32.dll"] [--msvc6 C:/Tools/MSVC600-SP5PP-qsort]
                                      [--out C:/Tools/MSS61C]

The original's Rich header counts 53 objects of LINK 6.00.8447 (comp id 4.8447): the import members of a
long-format mss32.lib (notes/vc6-data.md, "Whole-exe: s28"). No Miles SDK is installed here, so the library is
made again from the game's own Mss32.dll (6.1c) the way such a library is made:

1. a stub DLL with the DLL's whole export name table (`__declspec(dllexport)` functions: `_AIL_x@N` __stdcall with
   N bytes of arguments, `@x@N` __fastcall, the undecorated names __cdecl), compiled by cl and linked with
   LINK /DLL /IMPLIB: short import members under the DLL's own names (`_AIL_startup@0`, name type NAME), each
   with the DLL's hint (its index in the sorted name table);
2. `LIB /CONVERT mss32.lib`: VC6 LIB rewrites the short members as long-format objects (@comp.id 0x000420ff =
   4.8447; sections .text (the `jmp [__imp__x]` thunk, a COMDAT), .idata$5, .idata$4, .idata$6, .debug$S),
   the member name stays `mss32.dll`.

It writes both: {out}/lib/mss32.lib after step 1 (short members; the one decompanion.toml's lib_dirs names, because
the installed dcp takes only short import members of a DLL's library) and {out}/lib-long/mss32.lib after step 2 (the
original's format). The order of the import address table is the same with either (LINK sorts the .idata$5
contributions by member name, tools/iat/iatsim.py); the long members add their thunk COMDATs to the /OPT:ICF array
and the Rich count 4.8447.

The members carry LIB's clock as time stamp; LINK copies none of it into an image. The code member of the real
library (MSS_auto_cleanup) is the project's unit mss32lib; dcp adds its object.
"""
import argparse, os, shutil, struct, subprocess, sys, tempfile


def exports(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]
    opt = pe + 24
    osz = struct.unpack_from('<H', d, pe + 20)[0]
    secs = [struct.unpack_from('<IIII', d, opt + osz + i * 40 + 8) for i in range(n)]

    def off(rva):
        for vsz, va, rsz, raw in secs:
            if va <= rva < va + max(vsz, rsz):
                return rva - va + raw
        raise ValueError(hex(rva))
    e = off(struct.unpack_from('<I', d, opt + 96)[0])
    _base, _nf, nn, _af, an, _ao = struct.unpack_from('<IIIIII', d, e + 16)
    out = []
    for i in range(nn):
        nm = off(struct.unpack_from('<I', d, off(an) + 4 * i)[0])
        out.append(d[nm:d.index(b'\0', nm)].decode())
    return out


def stub(names):
    """C source whose dllexport functions get exactly these export names."""
    lines = []
    for n in names:
        if n[:1] in '_@' and '@' in n[1:]:
            base, size = n[1:].rsplit('@', 1)
            args = ', '.join('int a%d' % i for i in range(int(size) // 4)) or 'void'
            cc = '__stdcall' if n[0] == '_' else '__fastcall'
            lines.append('__declspec(dllexport) int %s %s(%s) { return 0; }' % (cc, base, args))
        else:
            lines.append('__declspec(dllexport) int __cdecl %s(void) { return 0; }' % n)
    return '\n'.join(lines) + '\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dll', default='C:/Program Files/GOG Galaxy/Games/The Guild Gold/Mss32.dll')
    ap.add_argument('--msvc6', default='C:/Tools/MSVC600-SP5PP-qsort')
    ap.add_argument('--out', default='C:/Tools/MSS61C')
    a = ap.parse_args()
    names = exports(a.dll)
    env = dict(os.environ)
    vc = os.path.join(a.msvc6, 'VC98')
    env['PATH'] = os.pathsep.join([os.path.join(vc, 'Bin'), os.path.join(a.msvc6, 'Common', 'MSDev98', 'Bin'), env['PATH']])
    env['INCLUDE'] = os.path.join(vc, 'Include')
    env['LIB'] = os.path.join(vc, 'Lib')
    with tempfile.TemporaryDirectory() as t:
        open(os.path.join(t, 'stub.c'), 'w').write(stub(names))

        def run(*cmd):
            r = subprocess.run(cmd, cwd=t, env=env, capture_output=True, text=True)
            if r.returncode:
                sys.exit('%s failed:\n%s%s' % (cmd[0], r.stdout, r.stderr))
        run(os.path.join(vc, 'Bin', 'CL.EXE'), '/nologo', '/c', '/O2', 'stub.c')
        run(os.path.join(vc, 'Bin', 'LINK.EXE'), '/NOLOGO', '/DLL', '/NOENTRY', '/MACHINE:IX86', '/OUT:mss32.dll',
            '/IMPLIB:mss32.lib', 'stub.obj')
        got = exports(os.path.join(t, 'mss32.dll'))
        if got != names:
            sys.exit('the stub DLL exports %d names, the DLL %d: not the same table' % (len(got), len(names)))
        for sub in ('lib', 'lib-long'):
            if sub == 'lib-long':
                run(os.path.join(vc, 'Bin', 'LINK.EXE'), '/LIB', '/NOLOGO', '/CONVERT', 'mss32.lib')
            os.makedirs(os.path.join(a.out, sub), exist_ok=True)
            shutil.copyfile(os.path.join(t, 'mss32.lib'), os.path.join(a.out, sub, 'mss32.lib'))
    print('%s: lib/mss32.lib (short import members) and lib-long/mss32.lib (LIB /CONVERT: long-format members), %d imports of mss32.dll'
          % (a.out.replace(os.sep, '/'), len(names)))


if __name__ == '__main__':
    main()
