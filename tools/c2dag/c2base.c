/* c2.dll proxy for VC6 SP5+PP (C2 13.00.9044), used by c2base.py: loads the real back end (c2real.dll, same
   directory) and logs how the strength reducer picks the base of each family of induction temporaries
   (globlopt.c, FUN_107518f3): PASS at its entry (call site RVA 0x5191c), LEADER when a list head is taken
   (0x5199c), CAND with its use count against the leader's (0x51a9f); with C2BASE_TEMPS every new optimizer
   temporary and the call chain that made it (0x22ab1). Environment: C2BASE_OUT file, C2BASE_FUNC name, C2BASE_TEMPS.
   Build: cl /nologo /LD /O1 c2base.c /Fec2.dll /link /BASE:0x20000000 */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (__stdcall *INVOKE)(void *, void *, void *);
typedef int (__stdcall *ABORT)(void *);
static HMODULE real; static INVOKE realInvoke; static ABORT realAbort; static FILE *out;
#define U32(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define PTR(p, o) (*(void **)((char *)(p) + (o)))
static int on(void)
{
    char *c = *(char **)((char *)real + 0xad730), *nm = 0, *want = getenv("C2BASE_FUNC");
    size_t n;
    if (!out || IsBadReadPtr(c, 0x1c)) return 0;
    if (!want) return 1;
    nm = *(char **)(c + 0x18);
    if (!nm || IsBadStringPtrA(nm, 128)) return 0;
    if (*nm == '_' || *nm == '@') nm++;
    n = strlen(want);
    return !strncmp(nm, want, n) && (nm[n] == 0 || nm[n] == '@');
}
static int isname(const char *nm)
{
    int i;
    if (!nm || IsBadStringPtrA(nm, 64) || !(nm[0] == '_' || (nm[0] >= 'A' && nm[0] <= 'z'))) return 0;
    for (i = 1; nm[i]; i++) if (nm[i] < '$' || nm[i] > 'z') return 0;
    return 1;
}
static void sym(void *sy, int depth);
static void opnd(void *o, int depth)
{
    int k;
    if (!o || IsBadReadPtr(o, 0x34)) { fprintf(out, "?"); return; }
    k = U8(o, 8);
    if (k == 7) { fprintf(out, "#%lx", U32(o, 0x18)); return; }
    if (k == 1 || k == 2) { sym(PTR(o, 0x14), depth); return; }
    if (k == 3 || k == 4) { void *sy = PTR(o, 0x14), *p0; const char *nm = 0;
        if (sy && !IsBadReadPtr(sy, 0x30)) { p0 = PTR(sy, 0); nm = PTR(sy, 0x18); if (!isname(nm) && p0 && !IsBadReadPtr(p0, 0x20)) nm = PTR(p0, 0x18);
          fprintf(out, "&%s[%lx,%lx]", isname(nm) ? nm : "?", U32(sy, 0x20), U32(sy, 0x24)); } else fprintf(out, "&?");
        return; }
    fprintf(out, "k%x", k);
}
static void expr(void *t, int depth)
{
    void *o; int n = 0;
    if (!t || IsBadReadPtr(t, 0x24)) { fprintf(out, "?"); return; }
    fprintf(out, "(%lx", U32(t, 4));
    for (o = PTR(t, 0x1c); o && !IsBadReadPtr(o, 0x34) && n < 4; o = PTR(o, 0), n++) { fprintf(out, " "); opnd(o, depth); }
    fprintf(out, ")");
}
static void sym(void *sy, int depth)
{
    const char *nm; void *dl, *dt, *pt;
    if (!sy || IsBadReadPtr(sy, 0x54)) { fprintf(out, "?"); return; }
    nm = PTR(sy, 0x18);
    if (isname(nm)) { fprintf(out, "%s", nm); return; }
    fprintf(out, "t%lx", U32(sy, 0x1c));
    if (depth <= 0) return;
    dl = PTR(sy, 0x4c);
    if (dl && !IsBadReadPtr(dl, 8) && PTR(dl, 0) == 0) {
        dt = PTR(dl, 4);
        if (dt && !IsBadReadPtr(dt, 0x24) && U32(dt, 4) == 0x25d) {
            void *src = PTR(dt, 0x1c);
            fprintf(out, "=");
            pt = PTR(dt, 0xc);
            if (pt && !IsBadReadPtr(pt, 0x24) && PTR(pt, 0x20) && src && !IsBadReadPtr(src, 0x34) && (U8(src, 8) == 1 || U8(src, 8) == 2)
                && !IsBadReadPtr(PTR(pt, 0x20), 0x34) && PTR(PTR(pt, 0x20), 0x14) == PTR(src, 0x14))
                expr(pt, depth - 1);
            else opnd(src, depth - 1);
        }
    }
}
static int cnt(void *l) { int n = 0; for (; l && !IsBadReadPtr(l, 8) && n < 1000; l = PTR(l, 0)) n++; return n; }
static void uses(void *sy)
{
    void *l; int n = 0;
    fprintf(out, " uses[");
    for (l = PTR(sy, 0x50); l && !IsBadReadPtr(l, 8) && n < 40; l = PTR(l, 0), n++) {
        void *t = PTR(l, 4);
        if (t && !IsBadReadPtr(t, 0x24)) fprintf(out, "%s%lx@%u", n ? " " : "", U32(t, 4), U16(t, 0x10));
    }
    fprintf(out, "]");
}
static void desc(void *tuple)
{
    void *d = PTR(tuple, 0x20), *sy;
    if (!d || IsBadReadPtr(d, 0x34)) { fprintf(out, "?"); return; }
    sy = PTR(d, 0x14);
    sym(sy, 0);
    { void *src = PTR(tuple, 0x1c), *pt = PTR(tuple, 0xc); fprintf(out, " init=");
      if (pt && !IsBadReadPtr(pt, 0x24) && PTR(pt, 0x20) && src && !IsBadReadPtr(src, 0x34) && (U8(src, 8) == 1 || U8(src, 8) == 2)
          && !IsBadReadPtr(PTR(pt, 0x20), 0x34) && PTR(PTR(pt, 0x20), 0x14) == PTR(src, 0x14)) expr(pt, 2);
      else opnd(src, 2); }
    fprintf(out, " n=%d", cnt(PTR(sy, 0x50)));
    uses(sy);
}
static long initoff(void *tuple)
{
    void *pt, *o; int n = 0;
    if (!tuple || IsBadReadPtr(tuple, 0x24)) return -1;
    pt = PTR(tuple, 0xc);
    if (!pt || IsBadReadPtr(pt, 0x24)) return -1;
    for (o = PTR(pt, 0x1c); o && !IsBadReadPtr(o, 0x34) && n < 4; o = PTR(o, 0), n++)
        if (U8(o, 8) == 7) return (long)U32(o, 0x18);
    return -1;
}
static long forced = -2;
/* C2BASE_FORCE=OFF (hex): the family member whose init is `x + OFF` wins every compare (a probe: what the code
   would be with that base) */
static long forcedid = -2;
/* C2BASE_FORCEID=ID (hex): the same for the family member whose temporary has that id (the t.. of the CAND /
   LEADER lines; for a member whose init the offset match does not find, e.g. the induction variable itself) */
static long tempid(void *tuple)
{
    void *d = PTR(tuple, 0x20), *sy;
    if (!d || IsBadReadPtr(d, 0x34)) return -1;
    sy = PTR(d, 0x14);
    if (!sy || IsBadReadPtr(sy, 0x54)) return -1;
    return (long)U32(sy, 0x1c);
}
static int forcing(void *tuple)
{
    if (forced == -2) { const char *f = getenv("C2BASE_FORCE"); forced = f && *f ? strtol(f, 0, 16) : -1; }
    if (forcedid == -2) { const char *f = getenv("C2BASE_FORCEID"); forcedid = f && *f ? strtol(f, 0, 16) : -1; }
    if (forcedid >= 0) return tempid(tuple) == forcedid;
    return forced >= 0 && initoff(tuple) == forced;
}
/* sp: [0]=arg, [1]=eflags, [2]=edi, [3]=esi, [4]=ebp, [5]=esp, [6]=ebx, [7]=edx, [8]=ecx, [9]=eax */
static void __cdecl hCmp(int id)
{
    unsigned long *sp = (unsigned long *)&id;
    if (!on()) return;
    if (id == 0) { fprintf(out, "LEADER "); desc((void *)sp[2]); if (U32(sp[5], 0x28)) fprintf(out, " INC-FLAG28"); fprintf(out, "\n"); }
    else if (id == 1) { if (forcing((void *)sp[3])) U32(sp[5], 0x44) = 0; else if (forcing((void *)sp[2])) U32(sp[5], 0x44) = 100000;
        fprintf(out, "  CAND "); desc((void *)sp[3]); fprintf(out, "   (leader count now %lu)", U32(sp[5], 0x44));
        if (U32(sp[5], 0x24) || U32(sp[5], 0x28)) fprintf(out, " LEADER-STICKY[%lu,%lu]", U32(sp[5], 0x24), U32(sp[5], 0x28));
        fprintf(out, "\n"); }
    else if (id == 2) { fprintf(out, "PASS start\n"); }
    else if (id >= 3 && id <= 6) { /* FUN_10755ce6(ecx, edx = the rewritten temp's init, [esp] = the base's) */
        static const char *k[] = { "LEADER-ONTO-CAND", "THIRD(a)", "THIRD(b)", "CAND-ONTO-LEADER" };
        fprintf(out, "    REWRITE %s ", k[id - 3]); desc((void *)sp[7]); fprintf(out, "  onto ");
        if (!IsBadReadPtr((void *)sp[5], 4)) { void *t = *(void **)sp[5]; if (t && !IsBadReadPtr(t, 0x24) && PTR(t, 0x20)) desc(t); else fprintf(out, "?"); }
        fprintf(out, "\n"); }
    fflush(out);
}
static void __cdecl hTemp(int id)
{
    unsigned long *sp = (unsigned long *)&id, *st; void *sy; int i, n = 0;
    if (!on() || !getenv("C2BASE_TEMPS")) return;
    sy = (void *)sp[3]; st = (unsigned long *)sp[5];
    fprintf(out, "TEMP t%lx from", U32(sy, 0x1c));
    for (i = 2; i < 80 && n < 6; i++) { unsigned long v = st[i] - (unsigned long)real; if (v > 0x1000 && v < 0xa0000 && U8(real, v - 5) == 0xe8) { fprintf(out, " %lx", v + 0x10700000); n++; } }
    fprintf(out, "\n");
}
static void stubhook(unsigned char *fn, int len, void *h, int arg, int isCall)
{
    unsigned char *p, *st; DWORD old;
    st = p = (unsigned char *)VirtualAlloc(0, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    *p++ = 0x60; *p++ = 0x9c;
    *p++ = 0x68; *(long *)p = arg; p += 4;
    *p++ = 0xe8; *(long *)p = (long)h - (long)(p + 4); p += 4;
    *p++ = 0x83; *p++ = 0xc4; *p++ = 0x04;
    *p++ = 0x9d; *p++ = 0x61;
    if (isCall) { *p++ = 0xe8; *(long *)p = (long)(fn + 5 + *(long *)(fn + 1)) - (long)(p + 4); p += 4; }
    else { memcpy(p, fn, len); p += len; }
    *p++ = 0xe9; *(long *)p = (long)(fn + len) - (long)(p + 4);
    VirtualProtect(fn, len, PAGE_EXECUTE_READWRITE, &old);
    fn[0] = 0xe9; *(long *)(fn + 1) = (long)st - (long)(fn + 5);
    VirtualProtect(fn, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, len);
}
static void install(void)
{
    char path[MAX_PATH], *s; const char *o; unsigned char *b;
    GetModuleFileNameA(GetModuleHandleA("c2.dll"), path, MAX_PATH);
    s = strrchr(path, '\\'); strcpy(s ? s + 1 : path, "c2real.dll");
    real = LoadLibraryA(path);
    if (!real) ExitProcess(3);
    realInvoke = (INVOKE)GetProcAddress(real, "_InvokeCompilerPass@12");
    realAbort = (ABORT)GetProcAddress(real, "_AbortCompilerPass@4");
    o = getenv("C2BASE_OUT");
    if (o && *o) out = fopen(o, "a");
    b = (unsigned char *)real;
    if (b[0x5199c] != 0xe8 || b[0x51a9f] != 0xe8 || b[0x5191c] != 0xe8) return;
    if (b[0x51b41] == 0xe8 && b[0x51c2d] == 0xe8 && b[0x51c57] == 0xe8 && b[0x51d25] == 0xe8) {
        stubhook(b + 0x51b41, 5, hCmp, 3, 1);
        stubhook(b + 0x51c2d, 5, hCmp, 4, 1);
        stubhook(b + 0x51c57, 5, hCmp, 5, 1);
        stubhook(b + 0x51d25, 5, hCmp, 6, 1);
    }
    stubhook(b + 0x5199c, 5, hCmp, 0, 1);
    stubhook(b + 0x51a9f, 5, hCmp, 1, 1);
    stubhook(b + 0x5191c, 5, hCmp, 2, 1);
    stubhook(b + 0x22ab1, 5, hTemp, 0, 1);
}
__declspec(dllexport) int __stdcall InvokeCompilerPass(void *a, void *b, void *c) { if (!real) install(); return realInvoke(a, b, c); }
__declspec(dllexport) int __stdcall AbortCompilerPass(void *a) { if (!real) install(); return realAbort(a); }
