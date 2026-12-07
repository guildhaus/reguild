"""build_lnkcrt: make a copy of the VC6 toolchain whose LINK.EXE sorts with VC6 LIBC.LIB's qsort (and stamps %LNKCRT_TIME%).

    python tools/toolchain/build_lnkcrt.py [--src C:/Tools/MSVC600-SP5PP] [--dst C:/Tools/MSVC600-SP5PP-qsort]

Why: LINK 6.00.8447 imports qsort from MSVCRT.dll and uses it (unstable) for the /OPT:ICF survivor choice and the
.idata$4/$5 (INT/IAT) order. Windows 11's msvcrt.dll qsort is another algorithm than the 2003-era one the
original exe was linked with; the VC6 CRT's own qsort (LIBC.LIB qsort.obj) fits the original. msvcrt.dll is a
KnownDLL (a copy beside link.exe is ignored), so the import itself is redirected:

  1. copy --src to --dst if --dst does not exist (the source install is never written);
  2. build LNKCRT.dll (same name length as "MSVCRT.dll") with the source install's cl/link: it exports qsort =
     LIBC.LIB's _qsort (linked in, /NOENTRY /NODEFAULTLIB, no CRT start-up) and time = lnkcrt_time, and forwards
     every other name LINK.EXE imports from MSVCRT.dll to msvcrt.<name> (data exports such as _iob, _adjust_fdiv
     included); the export list is generated from LINK.EXE's own import table;
  3. write --dst/VC98/Bin/LINK.EXE = the source LINK.EXE with the import DLL name "MSVCRT.dll" replaced in place
     by "LNKCRT.dll" (10 bytes; LINK.EXE's PE checksum is 0, nothing else changes) and put LNKCRT.dll beside it.

Also builds lnkcrt/LNKCRT-trace.dll (not installed): its qsort appends "qsort cmp=.. num=.. width=.. ret=.." to
the file named by %LNKCRT_TRACE% and then calls the same LIBC qsort; copy it over Bin/LNKCRT.dll to check that
LINK's calls arrive. Time stamps of the DLLs are zeroed, so the build is byte-reproducible.

time: LINK 6 stamps the file header's TimeDateStamp with time(NULL) and has no option for it. lnkcrt_time returns
%LNKCRT_TIME% (0x hex or decimal seconds since 1970) when it is set, else msvcrt's own time(). This is decompanion's
toolchain contract for `[target] link_time` (decompanion README "Link time stamp"): dcp runs LINK with LNKCRT_TIME
set to the declared value and refuses a LNKCRT.dll that forwards time to msvcrt.time. Both DLLs import KERNEL32
(GetEnvironmentVariableA, GetModuleHandleA, LoadLibraryA, GetProcAddress) for it.
"""
import argparse, hashlib, os, shutil, struct, subprocess, sys

OLD_NAME = b"MSVCRT.dll"
NEW_NAME = b"LNKCRT.dll"
LINK_SHA256 = "9672e578fdfaa43bdb8e9c16071682988665cb90bba2904bf02f6a5576d8ffbc"  # LINK.EXE 6.00.8447 (SP5)

C_SOURCE = r"""/* LNKCRT.dll: qsort from VC6 LIBC.LIB and time() from %LNKCRT_TIME% for LINK.EXE; everything else forwards to
   msvcrt (lnkcrt.def). */
#include <windows.h>
#include <stddef.h>

typedef long (__cdecl *lnkcrt_timefn)(long *);

/* %LNKCRT_TIME% (0x hex or decimal) when set, else msvcrt's time(); no CRT code (the DLL has no CRT start-up) */
long __cdecl lnkcrt_time(long *t)
{
    char buf[32], *p = buf;
    unsigned long v = 0;
    HMODULE crt;
    if (GetEnvironmentVariableA("LNKCRT_TIME", buf, sizeof buf) && buf[0]) {
        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
            for (p += 2; *p; p++)
                v = v * 16 + (*p <= '9' ? *p - '0' : (*p | 0x20) - 'a' + 10);
        } else {
            for (; *p; p++) v = v * 10 + (*p - '0');
        }
    } else {
        crt = GetModuleHandleA("msvcrt.dll");
        if (!crt) crt = LoadLibraryA("msvcrt.dll");
        v = (unsigned long)((lnkcrt_timefn)GetProcAddress(crt, "time"))(NULL);
    }
    if (t) *t = (long)v;
    return (long)v;
}

#ifdef LNKCRT_TRACE

void __cdecl qsort(void *, size_t, size_t, int (__cdecl *)(const void *, const void *));

static HANDLE trace_file = INVALID_HANDLE_VALUE;

static char *put_hex(char *p, unsigned long v)
{
    int i;
    for (i = 7; i >= 0; i--) { p[i] = "0123456789abcdef"[v & 15]; v >>= 4; }
    return p + 8;
}

static char *put_str(char *p, const char *s)
{
    while (*s) *p++ = *s++;
    return p;
}

void __cdecl lnkcrt_qsort(void *base, size_t num, size_t width, int (__cdecl *cmp)(const void *, const void *))
{
    unsigned long retaddr = ((unsigned long *)&base)[-1];  /* cdecl: the return address lies below base */
    char line[80], *p;
    DWORD n;
    if (trace_file != INVALID_HANDLE_VALUE) {
        p = put_str(line, "qsort cmp=");
        p = put_hex(p, (unsigned long)cmp);
        p = put_str(p, " num=");
        p = put_hex(p, (unsigned long)num);
        p = put_str(p, " width=");
        p = put_hex(p, (unsigned long)width);
        p = put_str(p, " ret=");
        p = put_hex(p, retaddr);
        p = put_str(p, "\r\n");
        WriteFile(trace_file, line, (DWORD)(p - line), &n, NULL);
    }
    qsort(base, num, width, cmp);
}

BOOL WINAPI lnkcrt_entry(HINSTANCE inst, DWORD reason, LPVOID reserved)
{
    char path[MAX_PATH];
    if (reason == DLL_PROCESS_ATTACH) {
        if (GetEnvironmentVariableA("LNKCRT_TRACE", path, sizeof path)) {
            trace_file = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_ALWAYS, 0, NULL);
            if (trace_file != INVALID_HANDLE_VALUE) SetFilePointer(trace_file, 0, NULL, FILE_END);
        }
    } else if (reason == DLL_PROCESS_DETACH && trace_file != INVALID_HANDLE_VALUE) {
        CloseHandle(trace_file);
    }
    return TRUE;
}
#endif
"""


def sha256(path):
    return hashlib.sha256(open(path, "rb").read()).hexdigest()


class PE:
    def __init__(self, data):
        self.d = data
        pe = struct.unpack_from("<I", data, 0x3C)[0]
        nsec, optsz = struct.unpack_from("<H", data, pe + 6)[0], struct.unpack_from("<H", data, pe + 20)[0]
        self.pe, self.opt = pe, pe + 24
        self.secs = []
        for i in range(nsec):
            nm, vs, va, rs, ro = struct.unpack_from("<8sIIII", data, self.opt + optsz + 40 * i)
            self.secs.append((va, max(vs, rs), ro))
        self.dirs = [struct.unpack_from("<II", data, self.opt + 96 + 8 * k) for k in range(16)]

    def off(self, rva):
        for va, sz, ro in self.secs:
            if va <= rva < va + sz:
                return rva - va + ro
        raise ValueError(hex(rva))

    def cstr(self, rva):
        o = self.off(rva)
        return self.d[o:self.d.index(b"\0", o)]

    def imports(self):
        """[(dll name, file offset of the name, [import names])]"""
        out, io = [], self.off(self.dirs[1][0])
        while True:
            oft, _, _, name, ft = struct.unpack_from("<IIIII", self.d, io)
            if not name:
                return out
            names, to = [], self.off(oft or ft)
            while True:
                v = struct.unpack_from("<I", self.d, to)[0]
                if not v:
                    break
                names.append("#%d" % (v & 0xFFFF) if v & 0x80000000 else self.cstr(v + 2).decode())
                to += 4
            out.append((self.cstr(name), self.off(name), names))
            io += 20

    def exports(self):
        """{name: rva or forwarder string}"""
        rva, size = self.dirs[0]
        _, _, _, _, _, base, nfun, nnam, af, an, ao = struct.unpack_from("<IIHHIIIIIII", self.d, self.off(rva))
        out = {}
        for i in range(nnam):
            nm = self.cstr(struct.unpack_from("<I", self.d, self.off(an) + 4 * i)[0]).decode()
            ordi = struct.unpack_from("<H", self.d, self.off(ao) + 2 * i)[0]
            f = struct.unpack_from("<I", self.d, self.off(af) + 4 * ordi)[0]
            out[nm] = self.cstr(f).decode() if rva <= f < rva + size else f
        return out


def zero_timestamps(path):
    d = bytearray(open(path, "rb").read())
    pe = PE(bytes(d))
    struct.pack_into("<I", d, pe.pe + 8, 0)  # COFF header TimeDateStamp
    if pe.dirs[0][0]:
        struct.pack_into("<I", d, pe.off(pe.dirs[0][0]) + 4, 0)  # export directory TimeDateStamp
    open(path, "wb").write(bytes(d))


def run(cmd, cwd, env):
    print(">", " ".join(cmd))
    r = subprocess.run(cmd, cwd=cwd, env=env, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip()
    if out:
        print("  " + out.replace("\n", "\n  "))
    if r.returncode:
        sys.exit("failed: rc=%d" % r.returncode)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--src", default="C:/Tools/MSVC600-SP5PP")
    ap.add_argument("--dst", default="C:/Tools/MSVC600-SP5PP-qsort")
    a = ap.parse_args()
    src, dst = os.path.abspath(a.src), os.path.abspath(a.dst)
    src_link = os.path.join(src, "VC98", "Bin", "LINK.EXE")
    if sha256(src_link) != LINK_SHA256:
        sys.exit("unexpected %s (sha256 %s)" % (src_link, sha256(src_link)))
    if not os.path.isdir(dst):
        print("copying", src, "->", dst)
        shutil.copytree(src, dst)

    # the export list: LINK.EXE's own MSVCRT.dll imports
    link = open(src_link, "rb").read()
    imps = [x for x in PE(link).imports() if x[0] == OLD_NAME]
    if len(imps) != 1:
        sys.exit("expected one %s import descriptor" % OLD_NAME)
    _, name_off, names = imps[0]
    if "qsort" not in names or "time" not in names or any(n.startswith("#") for n in names):
        sys.exit("unexpected MSVCRT.dll import list")

    work = os.path.join(dst, "lnkcrt")
    os.makedirs(work, exist_ok=True)
    open(os.path.join(work, "lnkcrt.c"), "w", newline="\r\n").write(C_SOURCE)
    for variant, qsort_line in (("LNKCRT", "    qsort"), ("LNKCRT-trace", "    qsort=lnkcrt_qsort")):
        lines = ["LIBRARY %s" % NEW_NAME.decode()[:-4], "EXPORTS", qsort_line, "    time=lnkcrt_time"]
        lines += ["    %s=msvcrt.%s" % (n, n) for n in sorted(names) if n not in ("qsort", "time")]
        open(os.path.join(work, variant + ".def"), "w", newline="\r\n").write("\n".join(lines) + "\n")

    # build with the SOURCE install's cl and link (stock LINK: the DLL does not depend on the qsort it carries)
    env = dict(os.environ)
    env["PATH"] = os.pathsep.join([os.path.join(src, "VC98", "Bin"), os.path.join(src, "Common", "MSDev98", "Bin"),
                                   env.get("PATH", "")])
    env["INCLUDE"] = os.path.join(src, "VC98", "Include")
    env["LIB"] = os.path.join(src, "VC98", "Lib")
    libc = os.path.join(src, "VC98", "Lib", "LIBC.LIB")
    k32 = os.path.join(src, "VC98", "Lib", "kernel32.lib")
    # LINK 6 looks every forwarder's target name up in the libraries (LNK2001 for the 8 names LIBC lacks, such as
    # _initterm) but pulls nothing for it: MSVCRT.LIB after LIBC.LIB only satisfies that lookup (no import results)
    msvcrt_lib = os.path.join(src, "VC98", "Lib", "MSVCRT.LIB")
    cl, lk = os.path.join(src, "VC98", "Bin", "CL.EXE"), os.path.join(src, "VC98", "Bin", "LINK.EXE")
    run([cl, "/nologo", "/c", "/O2", "/ML", "/W3", "/Folnkcrt.obj", "lnkcrt.c"], work, env)
    run([cl, "/nologo", "/c", "/O2", "/ML", "/W3", "/DLNKCRT_TRACE", "/Folnkcrt-trace.obj", "lnkcrt.c"], work, env)
    # qsort.obj is LIBC.LIB's member build\intel\st_obj\qsort.obj, pulled by the export of _qsort
    run([lk, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/DEF:LNKCRT.def", "/OUT:LNKCRT.dll",
         "/IMPLIB:LNKCRT.lib", "/MAP:LNKCRT.map", "lnkcrt.obj", libc, k32, msvcrt_lib], work, env)
    run([lk, "/nologo", "/DLL", "/ENTRY:lnkcrt_entry", "/NODEFAULTLIB", "/DEF:LNKCRT-trace.def",
         "/OUT:LNKCRT-trace.dll", "/IMPLIB:LNKCRT-trace.lib", "/MAP:LNKCRT-trace.map", "lnkcrt-trace.obj", libc, k32, msvcrt_lib],
        work, env)
    for dll in ("LNKCRT.dll", "LNKCRT-trace.dll"):
        p = os.path.join(work, dll)
        zero_timestamps(p)
        pe = PE(open(p, "rb").read())
        ex = pe.exports()
        dlls = [x[0] for x in pe.imports()] if pe.dirs[1][0] else []
        if dlls != [b"KERNEL32.dll"]:
            sys.exit("%s: unexpected imports %s" % (dll, dlls))
        missing = [n for n in names if n not in ex]
        fwd = sum(1 for n in names if isinstance(ex.get(n), str))
        if missing or isinstance(ex["qsort"], str) or isinstance(ex["time"], str) or fwd != len(names) - 2:
            sys.exit("%s: bad exports (missing %s)" % (dll, missing))
        print("%s: %d exports, qsort at rva 0x%x, time at rva 0x%x, %d forwarders" % (dll, len(ex), ex["qsort"],
                                                                                       ex["time"], fwd))

    # patch LINK.EXE in place: the import DLL name only
    if link[name_off:name_off + len(OLD_NAME) + 1] != OLD_NAME + b"\0" or len(NEW_NAME) != len(OLD_NAME):
        sys.exit("name check failed")
    patched = link[:name_off] + NEW_NAME + link[name_off + len(NEW_NAME):]
    bin_dir = os.path.join(dst, "VC98", "Bin")
    open(os.path.join(bin_dir, "LINK.EXE"), "wb").write(patched)
    shutil.copyfile(os.path.join(work, "LNKCRT.dll"), os.path.join(bin_dir, "LNKCRT.dll"))
    print("patched LINK.EXE file offset 0x%x: %s -> %s" % (name_off, OLD_NAME.decode(), NEW_NAME.decode()))
    for p in (src_link, os.path.join(bin_dir, "LINK.EXE"), os.path.join(bin_dir, "LNKCRT.dll"),
              os.path.join(work, "LNKCRT-trace.dll")):
        print("sha256 %s  %s" % (sha256(p), p))


if __name__ == "__main__":
    main()
