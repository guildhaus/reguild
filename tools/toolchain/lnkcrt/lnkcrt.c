/* LNKCRT.dll: qsort from VC6 LIBC.LIB and time() from %LNKCRT_TIME% for LINK.EXE; everything else forwards to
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
