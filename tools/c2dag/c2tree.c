#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef int (__stdcall *INVOKE)(void *, void *, void *);
typedef int (__stdcall *ABORT)(void *);
static HMODULE real; static INVOKE realInvoke; static ABORT realAbort; static FILE *out;
#define U32(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define PTR(p, o) (*(void **)((char *)(p) + (o)))
static int fnOk(void)
{
    char *cur = *(char **)((char *)real + 0xad730), *nm = 0, *want = getenv("C2TREE_FUNC");
    if (!want) return 1;
    if (IsBadReadPtr(cur, 0x1c)) return 0;
    nm = *(char **)(cur + 0x18);
    if (!nm || IsBadStringPtrA(nm, 128)) return 0;
    if (*nm == '_') nm++;
    return strncmp(nm, want, strlen(want)) == 0 && (nm[strlen(want)] == 0 || nm[strlen(want)] == '@');
}
static void dump(void *n, int d)
{
    unsigned t;
    if (d > 12 || !n || IsBadReadPtr(n, 0x34)) { fprintf(out, "?"); return; }
    t = U8(n, 8);
    if (((1u << (t & 31)) & 0xffe) == 0) {
        void *c; int g = 0;
        fprintf(out, "(%lx:%x r%lx", U32(n, 4), U16(n, 10), U32(n, 0xc));
        for (c = PTR(n, 0x1c); c && g < 20; c = PTR(c, 0), g++) { fprintf(out, " "); dump(c, d + 1); }
        fprintf(out, ")");
    } else if (t == 7) {
        fprintf(out, "#%ld:%lx:%x", (long)U32(n, 0x18), (unsigned long)U32(n, 0x1c), (unsigned)U16(n, 10));
    } else {
        void *s = PTR(n, 0x14); char *nm = 0;
        if (s && !IsBadReadPtr(s, 0x1c)) { nm = PTR(s, 0x18); }
        if (nm && !IsBadStringPtrA(nm, 64) && nm[0] > 32 && nm[0] < 127) fprintf(out, "L%u:%s", t, nm);
        else fprintf(out, "L%u:%p", t, s);
        fprintf(out, "/%x r%lx", U16(n, 10), U32(n, 0xc));
    }
}
static void __cdecl hF283(unsigned long *r) { void *n = (void *)r[7]; if (!out || !fnOk() || IsBadReadPtr(n, 0x20)) return; if (U32(n,4) != 0x26e) return; fprintf(out, "F283 "); dump(n, 0); fprintf(out, "\n"); }
static void __cdecl hCA3(unsigned long *r) { void *n = (void *)r[7]; if (!out || !fnOk()) return; fprintf(out, "CA3 op=%lx ", r[6]); dump(n, 0); fprintf(out, "\n"); }
static void __cdecl hD5CD(unsigned long *r) { void *n = (void *)r[7]; unsigned long *sp = (unsigned long *)r[4]; int k, c = 0; if (!out || !fnOk() || IsBadReadPtr(n,0x20)) return; fprintf(out, "STMT op=%lx line=%d ret:", U32(n,4), (int)*(short *)((char *)n + 0x10)); for (k = 0; k < 200 && c < 8; k++) { unsigned long v = sp[k] - (unsigned long)real; if (v > 0x1000 && v < 0xa0000) { fprintf(out, " %lx", v + 0x10700000); c++; } } fprintf(out, "\n"); }
static void midhook(unsigned long rva, int len, void (__cdecl *h)(unsigned long *), const unsigned char *expect)
{
    unsigned char *fn = (unsigned char *)real + rva, *p, *s; DWORD old;
    if (memcmp(fn, expect, len)) { if (out) fprintf(out, "hook %lx mismatch\n", rva); return; }
    s = p = (unsigned char *)VirtualAlloc(0, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    *p++ = 0x60; *p++ = 0x9c; *p++ = 0x54;
    *p++ = 0xe8; *(long *)p = (long)h - (long)(p + 4); p += 4;
    *p++ = 0x83; *p++ = 0xc4; *p++ = 0x04;
    *p++ = 0x9d; *p++ = 0x61;
    memcpy(p, fn, len); p += len;
    *p++ = 0xe9; *(long *)p = (long)(fn + len) - (long)(p + 4);
    VirtualProtect(fn, len, PAGE_EXECUTE_READWRITE, &old);
    fn[0] = 0xe9; *(long *)(fn + 1) = (long)s - (long)(fn + 5);
    memset(fn + 5, 0x90, len - 5);
    VirtualProtect(fn, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, len);
}
static void install(void)
{
    char path[MAX_PATH], *s; const char *o;
    GetModuleFileNameA(GetModuleHandleA("c2.dll"), path, MAX_PATH);
    s = strrchr(path, 92); strcpy(s ? s + 1 : path, "c2real.dll");
    real = LoadLibraryA(path);
    if (!real) ExitProcess(3);
    realInvoke = (INVOKE)GetProcAddress(real, "_InvokeCompilerPass@12");
    realAbort = (ABORT)GetProcAddress(real, "_AbortCompilerPass@4");
    o = getenv("C2TREE_OUT");
    if (o && *o) out = fopen(o, "a");
    { static const unsigned char a[] = { 0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1 }; midhook(0x1f283, 6, hF283, a); }
    { static const unsigned char b[] = { 0x51, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14 }; midhook(0x24ca3, 8, hCA3, b); }
    { static const unsigned char c[] = { 0x53, 0x8b, 0xd9, 0x0f, 0xb6, 0x43, 0x08 }; midhook(0x1d5cd, 7, hD5CD, c); }
}
__declspec(dllexport) int __stdcall InvokeCompilerPass(void *a, void *b, void *c)
{
    int r;
    if (!real) install();
    r = realInvoke(a, b, c);
    if (out) fflush(out);
    return r;
}
__declspec(dllexport) int __stdcall AbortCompilerPass(void *a) { if (!real) install(); return realAbort(a); }
