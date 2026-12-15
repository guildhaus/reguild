/* c2.dll proxy for VC6 SP5+PP (C2 13.00.9044): the rover of the read-modify-write split (FUN_1070d607, after the
   scratch picks of FUN_1070a291). Per block (rover reset to the list end at 0x1070d663) the tuples are walked
   backward; every tuple whose op has flag 0x400 in 0x107b5ad0 (push, shl, cmp, the arithmetic ops ..) calls
   FUN_1070fbbb(live set, byte) BEFORE its operands are checked for memory, so the rover moves at a push of a
   register as at a real split. FUN_1070fbbb scans the list eax ecx edx esi edi ebx ebp from rover + 1
   cyclically, never testing the rover's own position (pass 1 only registers the function uses, 0x107b1420; pass
   2: 0 .. rover - 1; last: the whole list), and leaves the rover ON the register taken (0x1070fca1).
   Output (C2SCR_OUT, function C2SCR_FUNC): `B` per block, `S line L op X rover R live{..}` per flagged tuple,
   `  -> REG (rover R)` when a register was taken, `  byte call` for the second (byte) call.
   Build: tools/c2dag/c2rmw.py (as c2scr.c). Round 67 (d3s_MeshFromMap). */
#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef int (__stdcall *INVOKE)(void *, void *, void *);
typedef int (__stdcall *ABORT)(void *);
static HMODULE real;
static INVOKE realInvoke;
static ABORT realAbort;
static FILE *out;

#define U32(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define PTR(p, o) (*(void **)((char *)(p) + (o)))

static const char *rn(unsigned long n)
{
    static const char *regs[] = { "r0", "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
    static char b[4][12]; static int k;
    if (n < 9) return regs[n];
    k = (k + 1) & 3; sprintf(b[k], "r%lu", n); return b[k];
}
static int on(void)
{
    char *cur = *(char **)((char *)real + 0xad730), *nm = 0, *want = getenv("C2SCR_FUNC");
    size_t n;
    if (!out) return 0;
    if (!want) return 1;
    if (IsBadReadPtr(cur, 0x1c)) return 0;
    nm = *(char **)(cur + 0x18);
    if (!nm || IsBadStringPtrA(nm, 128)) return 0;
    if (*nm == 0x5f || *nm == 0x40) nm++;
    n = strlen(want);
    return !strncmp(nm, want, n) && (nm[n] == 0 || nm[n] == 0x40);
}
static unsigned long entryReg(void *e) { return ((unsigned long)e - ((unsigned long)real + 0xc4a40)) / 0x58; }
static unsigned long roverReg(void)
{
    unsigned long *p = *(unsigned long **)((char *)real + 0xb1418);
    return IsBadReadPtr(p, 4) ? 99 : *p;
}
static void symname(void *s)
{
    char *nm;
    if (!s || IsBadReadPtr(s, 0x30)) { fprintf(out, "?"); return; }
    if (U8(s, 4) == 1) { fprintf(out, "%s", rn(entryReg(PTR(s, 8)))); return; }
    nm = PTR(s, 0x18);
    if (U8(s, 4) != 3 && nm && !IsBadStringPtrA(nm, 64) && (nm[0] == 0x5f || (nm[0] >= 0x41 && nm[0] <= 0x7a)))
        fprintf(out, "%.40s", nm);
    else
        fprintf(out, "t%lx", U32(s, 0x1c));
}
static void busy(void)
{
    void **tab = (void **)((char *)real + 0xb12e8); int i;
    fprintf(out, " busy{");
    for (i = 1; i <= 8; i++) {
        void *c = tab[i];
        if (!c || i == 5) continue;
        fprintf(out, " %s=", rn(i));
        if ((unsigned long)c - ((unsigned long)real + 0xc4a40) < 0x58 * 80) fprintf(out, "reg");
        else symname(c);
    }
    fprintf(out, " }");
}
static void midhook(unsigned long rva, int len, void (__cdecl *h)(unsigned long *), const unsigned char *expect, int elen)
{
    unsigned char *fn = (unsigned char *)real + rva, *p, *s;
    DWORD old;
    if (memcmp(fn, expect, elen))
        return;
    s = p = (unsigned char *)VirtualAlloc(0, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    *p++ = 0x60; *p++ = 0x9c; *p++ = 0x54;            /* pushad; pushfd; push esp */
    *p++ = 0xe8; *(long *)p = (long)h - (long)(p + 4); p += 4;
    *p++ = 0x83; *p++ = 0xc4; *p++ = 0x04;            /* add esp,4 */
    *p++ = 0x9d; *p++ = 0x61;                          /* popfd; popad */
    memcpy(p, fn, len); p += len;
    *p++ = 0xe9; *(long *)p = (long)(fn + len) - (long)(p + 4);
    VirtualProtect(fn, len, PAGE_EXECUTE_READWRITE, &old);
    fn[0] = 0xe9; *(long *)(fn + 1) = (long)s - (long)(fn + 5);
    memset(fn + 5, 0x90, len - 5);
    VirtualProtect(fn, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, len);
}

typedef int (__fastcall *BITF)(void *, unsigned long);
static void live(void *set)
{
    BITF f = (BITF)((char *)real + 0x3306); static const int lst[] = { 1, 2, 3, 7, 8, 4, 6 }; int i;
    fprintf(out, " live{");
    for (i = 0; i < 7; i++) if (f(set, lst[i])) fprintf(out, " %s", rn(lst[i]));
    fprintf(out, " }");
}
static unsigned long rov(void) { return *(unsigned long *)((char *)real + 0xc97f8); }
static const char *ln[] = { "eax", "ecx", "edx", "esi", "edi", "ebx", "ebp", "end" };
/* d663: block start, rover reset */
static void __cdecl hBlock(unsigned long *r)
{
    if (!on()) return;
    fprintf(out, "B\n");
}
/* d737: eax = op, ebp = tuple, edi = live set */
static void __cdecl hOp(unsigned long *r)
{
    unsigned long op = r[8], t = r[3], set = r[1];
    unsigned long fl = *(unsigned long *)((char *)real + 0xb5ad0 + op * 4);
    if (!on() || !(fl & 0x400) || IsBadReadPtr((void *)t, 0x24)) return;
    fprintf(out, "S line %d op %lx rover %s", (int)*(short *)((char *)t + 0x10), op, ln[rov() > 6 ? 7 : rov()]);
    live((void *)set);
    fputc(10, out);
}
static void __cdecl hByte(unsigned long *r)
{
    if (!on()) return;
    fprintf(out, "  byte call rover %s\n", ln[rov() > 6 ? 7 : rov()]);
}
/* fca1: esi = new rover index, eax = reg */
static void __cdecl hSet(unsigned long *r)
{
    if (!on()) return;
    fprintf(out, "  -> %s (rover %s)\n", rn(r[8]), ln[r[2] > 6 ? 7 : r[2]]);
}
static void install(void)
{
    char path[MAX_PATH], *s; const char *o;
    static const unsigned char e1[] = { 0x8b, 0x0d, 0xfc, 0x97, 0x7c, 0x10 };
    static const unsigned char e2[] = { 0x8b, 0x0c, 0x85, 0xd0, 0x5a, 0x7b, 0x10 };
    static const unsigned char e3[] = { 0x8b, 0x4c, 0x24, 0x10, 0xba, 0x01, 0x00, 0x00, 0x00 };
    static const unsigned char e4[] = { 0x89, 0x35, 0xf8, 0x97, 0x7c, 0x10 };
    GetModuleFileNameA(GetModuleHandleA("c2.dll"), path, MAX_PATH);
    s = strrchr(path, 0x5c);
    strcpy(s ? s + 1 : path, "c2real.dll");
    real = LoadLibraryA(path);
    if (!real) ExitProcess(3);
    realInvoke = (INVOKE)GetProcAddress(real, "_InvokeCompilerPass@12");
    realAbort = (ABORT)GetProcAddress(real, "_AbortCompilerPass@4");
    o = getenv("C2SCR_OUT");
    if (o && *o) out = fopen(o, "a");
    if ((unsigned long)real != 0x10700000) { if (out) fprintf(out, "RELOCATED %p\n", real); }
    midhook(0xd663, 6, hBlock, e1, 6);
    midhook(0xd737, 7, hOp, e2, 7);
    midhook(0xd8f0, 9, hByte, e3, 9);
    midhook(0xfca1, 6, hSet, e4, 6);
}
__declspec(dllexport) int __stdcall InvokeCompilerPass(void *a, void *b, void *c)
{
    if (!real) install();
    return realInvoke(a, b, c);
}
__declspec(dllexport) int __stdcall AbortCompilerPass(void *a)
{
    if (!real) install();
    return realAbort(a);
}
