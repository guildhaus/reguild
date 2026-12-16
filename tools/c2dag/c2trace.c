#include <stdlib.h>
#include <string.h>
/* c2.dll proxy for VC6 SP5+PP (C2 13.00.9044): loads the real back end (c2real.dll, same directory), hooks its
   scheduling-priority pass (dag.c, RVA 0x14f6a) and writes every basic block's scheduling graph to the file named
   by the environment variable C2DAG_OUT: the instructions in their order before scheduling, each with its
   priority, height, in/out degree, flags and its dependency edges (target/latency:kind).
   Build: cl /nologo /LD /O1 c2proxy.c /Fec2.dll /link /BASE:0x20000000 */
#include <windows.h>
#include <stdio.h>

typedef int (__stdcall *INVOKE)(void *, void *, void *);
typedef int (__stdcall *ABORT)(void *);

static HMODULE real;
static INVOKE realInvoke;
static ABORT realAbort;
static FILE *out;
static int blockNo;
static unsigned char *tramp;
static void *savedP, *savedRet;

#define RVA_PRIORITY 0x14f6a
#define U32(p, o) (*(unsigned long *)((char *)(p) + (o)))
#define U16(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define U8(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define PTR(p, o) (*(void **)((char *)(p) + (o)))

/* one operand list of a tuple (uses at +0x1c, defs at +0x20), as tools c2prio reads them: kind byte at +8
   (1 register / symbol reference via +0x18 -> +8, 2 memory via +0x14 -> +8, 7 immediate, 10 a call's kill set),
   flag bytes at +0x10 / +0x11 (second byte: 10 last use). A symbol inside the back end's register table
   (0xc49e8, 0x58 bytes each) prints as the register, any other as its name (+0x18) or #id (+0x1c). */
static void opnds(void *o)
{
    static const char *regs[] = { "r0", "r1", "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
    int g = 0;
    for (; o && g < 64; o = PTR(o, 0), g++) {
        unsigned kind = U8(o, 8);
        void *ref = kind == 1 ? PTR(o, 0x18) : kind == 2 ? PTR(o, 0x14) : 0, *sym = 0;
        fprintf(out, " ");
        if (ref && !IsBadReadPtr(ref, 12))
            sym = PTR(ref, 8);
        if (sym && !IsBadReadPtr(sym, 0x20)) {
            unsigned long d = (unsigned long)sym - ((unsigned long)real + 0xc49e8);
            char *nm = PTR(sym, 0x18);
            if (d < 0x58 * 80 && d % 0x58 == 0) {
                if (d / 0x58 < 10)
                    fprintf(out, "%s%s", kind == 2 ? "m:" : "", regs[d / 0x58]);
                else
                    fprintf(out, "%sr%lu", kind == 2 ? "m:" : "", d / 0x58);
            } else if (nm && !IsBadStringPtrA(nm, 96) && nm[0] > 32 && nm[0] < 127)
                fprintf(out, "%s%s", kind == 2 ? "m:" : "", nm);
            else
                fprintf(out, "%s#%lx", kind == 2 ? "m:" : "s", U32(sym, 0x1c));
        } else
            fprintf(out, "k%x", kind);
        fprintf(out, "/%x.%x", U8(o, 0x10), U8(o, 0x11));
    }
}

static void cname(void *c, char *buf)
{
    void *c0 = PTR(c, 0), *s;
    char *nm = 0;
    if (IsBadReadPtr(c0, 0x20)) {
        strcpy(buf, "?");
        return;
    }
    s = PTR(c0, 0);
    if (!IsBadReadPtr(s, 0x1c))
        nm = PTR(s, 0x18);
    if (nm && !IsBadStringPtrA(nm, 96) && (nm[0] == '_' || (nm[0] >= 'A' && nm[0] <= 'z')))
        sprintf(buf, "%.80s@%lx", nm, (unsigned long)c & 0xffff);
    else
        sprintf(buf, "%s#%lx@%lx", U32(c0, 4) == 0x100d ? "const" : U32(c0, 4) == 3 ? "temp" : "k", U32(c0, 0x1c),
                (unsigned long)c & 0xffff);
}

/* mid-function hooks of the allocator's priority pass (sites from rea's c2prio): the handler gets the saved
   registers r[0..8] = eflags, edi, esi, ebp, esp, ebx, edx, ecx, eax */
static int allocFirst, allocBlk;
static int trOn(void);
static long nblocks(void);
static void cname(void *c, char *buf);
static void scanPrio(int blk);
static struct { void *c; long sav; } savTab[4096];
static int savN;
static char savPrev[200] = "start";
static void scanSav(const char *what)
{
    unsigned long a; int i;
    if (!trOn()) return;
    for (a = 0xac5b8; a < 0xad5b8; a += 4) {
        void *c = *(void **)((char *)real + a); int g = 0;
        for (; c && !IsBadReadPtr(c, 0x48) && g < 5000; c = PTR(c, 0x2c), g++) {
            long v = (long)U32(c, 0x40);
            for (i = 0; i < savN; i++) if (savTab[i].c == c) break;
            if (i == savN) { if (savN >= 4096) continue; savTab[savN].c = c; savTab[savN].sav = 0; savN++; }
            if (savTab[i].sav != v) {
                char nb[160]; cname(c, nb);
                fprintf(out, "T SAV %s id %lx %ld -> %ld  after [%s]\n", nb, U32(c, 0x1c), savTab[i].sav, v, savPrev);
                savTab[i].sav = v;
            }
        }
    }
    strncpy(savPrev, what, 199);
}

static void __cdecl hBlock(unsigned long *r)
{
    void *b, *t, *end;
    long lo = 0x7fffffff, hi = -1;
    int g = 0;
    /* C2TRACE_SCOPY=1 (round 94): every copy `1 U: scratch D: candidate` that is still in the block when the
       priority pass walks it, for every function of the unit: a value chain that FUN_1074a332 did not fold into
       its destination (the destination was live into the block, FUN_107321f0). Prints the function, the line
       and the destination; nothing else of the trace is needed for it */
    if (out && getenv("C2TRACE_SCOPY")) {
        char *cur = *(char **)((char *)real + 0xad730), *fnm = 0;
        if (!IsBadReadPtr(cur, 0x1c)) fnm = *(char **)(cur + 0x18);
        b = *(void **)(r[4] + 0x1c);
        if (fnm && !IsBadStringPtrA(fnm, 128) && !IsBadReadPtr(b, 0x24)) {
            end = PTR(b, 0x20);
            for (t = PTR(b, 0x1c); t && t != end && g < 5000 && !IsBadReadPtr(t, 0x24); t = PTR(t, 0), g++) {
                void *u, *d, *su, *sd; char nb[160];
                if (!(U8(t, 9) & 1) || U32(t, 4) != 1) continue;
                u = PTR(t, 0x1c); d = PTR(t, 0x20);
                if (!u || !d || IsBadReadPtr(u, 0x1c) || IsBadReadPtr(d, 0x1c) || PTR(u, 0) || PTR(d, 0)) continue;
                if (U8(u, 8) != 1 || U8(d, 8) != 1) continue;
                su = PTR(u, 0x18); sd = PTR(d, 0x18);
                if (!su || !sd || IsBadReadPtr(su, 0x20) || IsBadReadPtr(sd, 0x48)) continue;
                if (U8(su, 4) != 3 || U8(sd, 4) != 2) continue;
                cname(sd, nb);
                fprintf(out, "T SCOPY %s line %d dest %s\n", fnm, (int)*(short *)((char *)t + 0x10), nb);
            }
        }
        g = 0;
    }
    if (!out || !allocFirst)
        return;
    b = *(void **)(r[4] + 0x1c);
    if (!IsBadReadPtr(b, 0x24)) {
        end = PTR(b, 0x20);
        for (t = PTR(b, 0x1c); t && t != end && g < 5000 && !IsBadReadPtr(t, 0x14); t = PTR(t, 0), g++) {
            long ln = *(short *)((char *)t + 0x10);
            if (ln > 0 && ln < lo) lo = ln;
            if (ln > hi) hi = ln;
        }
    }
    scanPrio(allocBlk - 1);
    fprintf(out, " ablock %d lines %ld-%ld\n", allocBlk++, hi < 0 ? 0 : lo, hi < 0 ? 0 : hi);
}
static void __cdecl hUse(unsigned long *r)
{
    char nm[128];
    if (!out || !allocFirst)
        return;
    cname((void *)r[2], nm);
    fprintf(out, " ref use blk %d line %d %s cost %ld\n", allocBlk, (int)*(short *)(r[5] + 0x10), nm, (long)r[1]);
    { char w[200]; sprintf(w, "use %.100s op %lx line %d blk %d", nm, U32(r[5], 4), (int)*(short *)(r[5] + 0x10), allocBlk); scanSav(w); }
}
static void __cdecl hDef(unsigned long *r)
{
    char nm[128];
    if (!out || !allocFirst)
        return;
    cname((void *)r[2], nm);
    fprintf(out, " ref def blk %d line %d %s cost %ld\n", allocBlk, (int)*(short *)(r[1] + 0x10), nm, (long)r[8]);
    { char w[200]; sprintf(w, "def %.100s op %lx line %d blk %d", nm, U32(r[1], 4), (int)*(short *)(r[1] + 0x10), allocBlk); scanSav(w); }
}
static void __cdecl hP(unsigned long *r)
{
    if (!out || !allocFirst)
        return;
    fprintf(out, " P blk %d = %ld x %ld\n", allocBlk - 1, (long)r[2], *(long *)(r[4] + 0x24));
    { char w[64]; sprintf(w, "endblk %d", allocBlk - 1); scanSav(w); }
}
/* cross-jumping (fg.c, FUN_10712437): called with a `jmp L` tuple; it compares up to 30 instructions before the
   jmp with up to 30 before the label L and merges what can be sunk to the end of both. Print both regions. */
static void xjRegion(void *t, void *other)
{
    int g = 0;
    void *p = t;
    for (; g < 30; g++) {
        unsigned cls;
        p = PTR(p, 0xc);
        if (!p || IsBadReadPtr(p, 0x24))
            break;
        cls = U8(p, 8);
        if ((cls == 0x16 && U32(p, 4) != 0x2bd) || p == other || cls == 0x17 || cls == 0x19)
            break;
        fprintf(out, " %lx@%d", U32(p, 4), (int)*(short *)((char *)p + 0x10));
    }
}
static void __cdecl hXJ(unsigned long *r)
{
    void *j = (void *)r[7], *lab = 0, *o;
    char *cur, *nm = 0;
    if (!out || IsBadReadPtr(j, 0x24))
        return;
    o = PTR(j, 0x1c);
    if (o && !IsBadReadPtr(o, 0x18) && !IsBadReadPtr(PTR(o, 0x14), 0x34))
        lab = PTR(PTR(o, 0x14), 0x30);
    if (!lab || IsBadReadPtr(lab, 0x24))
        return;
    cur = *(char **)((char *)real + 0xad730);
    if (!IsBadReadPtr(cur, 0x1c))
        nm = *(char **)(cur + 0x18);
    fprintf(out, "xjump %s jmp@%d\n  before the jmp (last first):", nm && !IsBadStringPtrA(nm, 128) ? nm : "?",
            (int)*(short *)((char *)j + 0x10));
    xjRegion(j, lab);
    fprintf(out, "\n  before the label (last first):");
    xjRegion(lab, j);
    fprintf(out, "\n");
}

/* ---- allocator trace (scratch) ---- */
static int trOn(void)
{
    char *cur = *(char **)((char *)real + 0xad730), *nm = 0, *want = getenv("C2TRACE_FUNC");
    if (!out || !want) return 0;
    if (!IsBadReadPtr(cur, 0x1c)) nm = *(char **)(cur + 0x18);
    if (!nm || IsBadStringPtrA(nm, 128)) return 0;
    /* the decorated name (_name, _name@N, @name@N) equals the wanted one: d3fl_Draw must not trace d3fl_DrawWater */
    if (*nm == '_' || *nm == '@') nm++;
    {
        size_t n = strlen(want);
        return !strncmp(nm, want, n) && (nm[n] == 0 || nm[n] == '@');
    }
}
static void *candById(unsigned long id)
{
    void *c = *(void **)((char *)real + 0xac5b8 + (id & 0x3ff) * 4);
    int g = 0;
    for (; c && !IsBadReadPtr(c, 0x48) && g < 5000; c = PTR(c, 0x2c), g++)
        if (U32(c, 0x1c) == id) return c;
    return 0;
}
static const char *rn(unsigned long id)
{
    static const char *n[] = { "r0", "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
    static char b[16];
    if (id < 9) return n[id];
    sprintf(b, "r%lu", id); return b;
}
static void pset(const char *label, void *set, int regs)
{
    void *ch; int g = 0, b;
    fprintf(out, " %s{", label);
    if (set && !IsBadReadPtr(set, 4))
        for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
            for (b = 0; b < 32; b++)
                if (U32(ch, 8) & (1ul << b)) {
                    unsigned long id = U32(ch, 0) + b;
                    if (regs) fprintf(out, " %s", rn(id));
                    else { char nb[160]; void *c = candById(id); if (c) cname(c, nb); else sprintf(nb, "id%lx", id); fprintf(out, " %s", nb); }
                }
    fprintf(out, " }");
}
static void pc(void *c)
{
    char nb[160]; void *p; int g = 0;
    if (!c || IsBadReadPtr(c, 0x48)) { fprintf(out, " <bad>"); return; }
    cname(c, nb);
    fprintf(out, " %s id %lx prio %ld sav %ld refs %ld fl %02x.%02x tie %lx", nb, U32(c, 0x1c), (long)U32(c, 0xc), (long)U32(c, 0x40),
            (long)U32(c, 0x24), U8(c, 5), U8(c, 6), U32(c, 0x44));
    if (U32(c, 0x10)) { void *r = PTR(c, 0x10); fprintf(out, " reg %s", IsBadReadPtr(r, 0x20) ? "?" : rn(U32(r, 0x1c))); }
    pset("avail", PTR(c, 0x20), 1);
    fprintf(out, " prefs[");
    for (p = PTR(c, 0x38); p && !IsBadReadPtr(p, 12) && g < 50; p = PTR(p, 0), g++) {
        void *r = PTR(p, 4);
        fprintf(out, " %s:%ld", IsBadReadPtr(r, 0x20) ? "?" : rn(U32(r, 0x1c)), (long)U32(p, 8));
    }
    fprintf(out, " ]");
}

static void dumpops(void *t);
static void scanSite(void *c)
{
    void *b, *p; int g = 0, k; const char *ln = getenv("C2TRACE_SITE");
    long want = ln ? atol(ln) : 43;
    if (!ln || !c || IsBadReadPtr(c, 0x48)) return;
    b = PTR(c, 0x28); if (!b || IsBadReadPtr(b, 0x24)) return;
    p = PTR(b, 0x1c); if (!p || IsBadReadPtr(p, 0x24)) return;
    while (PTR(p, 0xc) && !IsBadReadPtr(PTR(p, 0xc), 0x24) && g < 30000) { p = PTR(p, 0xc); g++; }
    for (g = 0; p && !IsBadReadPtr(p, 0x24) && g < 30000; p = PTR(p, 0), g++)
        if (U32(p, 4) == (getenv("C2TRACE_SITEOP") ? strtoul(getenv("C2TRACE_SITEOP"), 0, 16) : 0xf) && (long)*(short *)((char *)p + 0x10) == want) {
            void *q = PTR(p, 0);
            fprintf(out, "T SITE after f@%ld:", want);
            for (k = 0; k < 14 && q && !IsBadReadPtr(q, 0x24); k++, q = PTR(q, 0)) { fprintf(out, " | "); dumpops(q); }
            fprintf(out, "\n");
        }
    fflush(out);
}

static void scanLoads(void *c)
{
    void *b, *p; int g = 0, run = 0; static int nth = 0;
    if (!getenv("C2TRACE_LOADS") || !c || IsBadReadPtr(c, 0x48)) return;
    b = PTR(c, 0x28); if (!b || IsBadReadPtr(b, 0x24)) return;
    p = PTR(b, 0x1c); if (!p || IsBadReadPtr(p, 0x24)) return;
    while (PTR(p, 0xc) && !IsBadReadPtr(PTR(p, 0xc), 0x24) && g < 30000) { p = PTR(p, 0xc); g++; }
    fprintf(out, "T LOADS %d", nth++);
    for (g = 0; p && !IsBadReadPtr(p, 0x24) && g < 30000; p = PTR(p, 0), g++) {
        if (U32(p, 4) == 0x264 || U32(p, 4) == 0x2b4) {
            void *o = PTR(p, 0x20), *sy;
            if (!run) fprintf(out, " || @%d:", (int)*(short *)((char *)p + 0x10));
            run = 1;
            if (U32(p, 4) == 0x2b4) { fprintf(out, " MARK"); continue; }
            sy = (o && !IsBadReadPtr(o, 0x1c)) ? PTR(o, 0x18) : 0;
            if (sy && !IsBadReadPtr(sy, 0x20) && U8(sy, 4) == 2) { char cb[160], *at; cname(sy, cb); at = strchr(cb, '@'); if (at) *at = 0; fprintf(out, " %s#%lx", cb, U32(sy, 0x1c));
              { void *u = PTR(p, 0x1c); if (u && !IsBadReadPtr(u, 0x24) && U8(u, 8) == 7) fprintf(out, "=(%lx,%lx,%lx,%lx)", U32(u, 0xc), U32(u, 0x14), U32(u, 0x18), U32(u, 0x1c)); } }
            else fprintf(out, " ?");
        } else run = 0;
    }
    fprintf(out, "\n"); fflush(out);
}

static void popHack(void *c)
{
    /* C2POP=name:k[:nth]  at the nth (default 1st) ASSIGN of candidate `name`, drop k records from the candidate free stack */
    const char *h = getenv("C2POP"); char buf[128], nb[160], *a, *b2; int k, nth = 1, i; static int cnt = 0; static void *lf = 0;
    void *cf = *(void **)((char *)real + 0xad730); void **head = (void **)((char *)real + 0xc4658);
    if (!h || !c) return;
    if (cf != lf) { lf = cf; cnt = 0; }
    strncpy(buf, h, 127); buf[127] = 0; a = strchr(buf, ':'); if (!a) return; *a++ = 0; k = atoi(a);
    b2 = strchr(a, ':'); if (b2) nth = atoi(b2 + 1);
    cname(c, nb);
    if (strncmp(nb, buf, strlen(buf)) || (nb[strlen(buf)] != '@' && nb[strlen(buf)] != 0)) return;
    if (++cnt != nth) return;
    fprintf(out, "T POPHACK");
    for (i = 0; i < k && *head && !IsBadReadPtr(*head, 0x48); i++) { fprintf(out, " %lx", U32(*head, 0x1c)); *head = PTR(*head, 0x2c); }
    fprintf(out, "\n"); fflush(out);
}
static void __cdecl hAssign(unsigned long *r)
{
    void *c = (void *)r[7], *nset = *(void **)(r[4] + 4), *ch; int g = 0, b;
    if (!trOn()) return;
    fprintf(out, "T ASSIGN"); pc(c); fprintf(out, "\n");
    popHack(c);
    scanSite(c);
    scanLoads(c);
    if (nset && !IsBadReadPtr(nset, 4))
        for (ch = PTR(nset, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
            for (b = 0; b < 32; b++)
                if (U32(ch, 8) & (1ul << b)) { fprintf(out, "T   neigh"); pc(candById(U32(ch, 0) + b)); fprintf(out, "\n"); }
    fflush(out);
}
static void __cdecl hAfter(unsigned long *r)
{
    void *c = *(void **)(r[4] + 4), *sp = *(void **)(r[4] + 12); int i; long *sc = (long *)((char *)real + 0xac480);
    if (!trOn()) return;
    fprintf(out, "T  -> "); pc(c); fprintf(out, "\nT     scores");
    for (i = 1; i <= 8; i++) fprintf(out, " %s=%ld", rn(i), sc[i]);
    pset("pressure-split", sp, 0); fprintf(out, "\n"); fflush(out);
}
static void __cdecl hNoReg(unsigned long *r) { if (!trOn()) return; fprintf(out, "T NOREG-AT-TURN"); pc((void *)r[7]); fprintf(out, "\n"); fflush(out); }
static void __cdecl hUnprof(unsigned long *r) { if (!trOn()) return; fprintf(out, "T UNPROFITABLE"); pc((void *)r[7]); fprintf(out, "\n"); fflush(out); }
static void __cdecl hSplit(unsigned long *r) { if (!trOn()) return; fprintf(out, "T SPLIT"); pc((void *)r[7]); pset("within", (void *)r[6], 1); fprintf(out, "\n"); fflush(out); }
static void __cdecl hMark(unsigned long *r)
{
    void *t = (void *)r[7];
    if (!trOn()) return;
    fprintf(out, "T   SPLITMARK before instr op %lx line %d", IsBadReadPtr(t, 0x24) ? 0 : U32(t, 4), IsBadReadPtr(t, 0x24) ? 0 : (int)*(short *)((char *)t + 0x10));
    pset("live", (void *)r[6], 0); pset("processed", *(void **)(r[4] + 4), 0); pset("extra", *(void **)(r[4] + 8), 0); fprintf(out, "\n"); fflush(out);
}
/* C2TRACE_CNT=op[@line] (hex op, e.g. c1): the pressure count of FUN_10708af7 at every instruction of that op (0x10709490):
   total = live registers (+1 while the candidate itself is live) + live block temporaries + max(defs, uses) of
   unassigned operands, against the register count; a mark is set when total >= nregs */
static int gAf7N;   /* the ordinal of the AF7 call (assignment attempt) running, 1-based per function */
static int cntAt(void)
{   /* C2CNTAT=n,n,..  C2CNTADD / C2CNTSUB act only inside those AF7 calls (the `T AF7` lines of --raw, counted from 1) */
    const char *h = getenv("C2CNTAT");
    if (!h) return 1;
    for (; h && *h; h = strchr(h, ',') ? strchr(h, ',') + 1 : 0) if (atoi(h) == gAf7N) return 1;
    return 0;
}
static void __cdecl hCnt(unsigned long *r)
{
    void *t = (void *)r[5]; const char *h = getenv("C2TRACE_CNT"); unsigned long *sp = (unsigned long *)r[4];
    {   /* C2CNTSUB=op@line:k  the k-th distinct instruction of that op and line (1-based, in the order the counts
           first reach them) counts one operand fewer while it has two uses (as if one were a memory operand) */
        const char *hs = getenv("C2CNTSUB");
        if (hs && trOn() && !IsBadReadPtr(t, 0x24) && U32(t, 4) == strtoul(hs, 0, 16) && strchr(hs, '@') && strchr(hs, ':')
            && atoi(strchr(hs, '@') + 1) == (int)*(short *)((char *)t + 0x10)) {
            static void *seen[64]; static int ns = 0; static void *lf = 0; void *cf = *(void **)((char *)real + 0xad730);
            int i;
            if (cf != lf) { ns = 0; lf = cf; }
            for (i = 0; i < ns && seen[i] != t; i++) ;
            if (i == ns && ns < 64) seen[ns++] = t;
            if (i + 1 == atoi(strchr(hs, ':') + 1) && (long)sp[0x24 / 4] == 2 && (long)sp[0x14 / 4] < 2) r[8] -= 1;
        }
    }
    {   /* C2CNTADD=op@line:k[:delta]  the k-th distinct instruction of that op and line counts delta (default 1) more:
           what the allocation would be if that instruction had one more unassigned register operand (an earlier
           pressure mark there) */
        const char *ha = getenv("C2CNTADD");
        /* also `*@lo-hi:0:delta` (any op, a line range, every instance) and a comma list of specs; the delta counts at
           every assignment that looks at the instruction, not at one assignment only */
        if (ha && trOn() && cntAt() && !IsBadReadPtr(t, 0x24)) {
            static void *seen2[256]; static int ns2 = 0; static void *lf2 = 0; void *cf2 = *(void **)((char *)real + 0xad730);
            const char *p = ha; int i, ln = (int)*(short *)((char *)t + 0x10);
            if (cf2 != lf2) { ns2 = 0; lf2 = cf2; }
            while (p && *p) {
                const char *at = strchr(p, '@'), *c1 = at ? strchr(at, ':') : 0, *c2 = c1 ? strchr(c1 + 1, ':') : 0;
                const char *nx = strchr(p, ','); int lo, hi, kk, any = (*p == '*');
                if (!at || !c1 || (nx && c1 > nx)) break;
                if (c2 && nx && c2 > nx) c2 = 0;
                lo = hi = atoi(at + 1);
                { const char *d = strchr(at + 1, '-'); if (d && d < c1) hi = atoi(d + 1); }
                kk = atoi(c1 + 1);
                if ((any || U32(t, 4) == strtoul(p, 0, 16)) && ln >= lo && ln <= hi) {
                    if (kk == 0) r[8] += c2 ? atoi(c2 + 1) : 1;
                    else {
                        for (i = 0; i < ns2 && seen2[i] != t; i++) ;
                        if (i == ns2 && ns2 < 256) seen2[ns2++] = t;
                        if (i + 1 == kk) r[8] += c2 ? atoi(c2 + 1) : 1;
                    }
                }
                p = nx ? nx + 1 : 0;
            }
        }
    }
    if (!trOn() || !h || IsBadReadPtr(t, 0x24)) return;
    if (U32(t, 4) != strtoul(h, 0, 16)) return;
    if (strchr(h, '@') && atoi(strchr(h, '@') + 1) != (int)*(short *)((char *)t + 0x10)) return;
    fprintf(out, "T   CNT op %lx line %d total %ld of %ld regs %ld temps %ld defs %ld uses %ld marked %d\n", U32(t, 4),
            (int)*(short *)((char *)t + 0x10), (long)r[8], (long)r[3], (long)sp[0x18 / 4], (long)sp[0x40 / 4],
            (long)sp[0x14 / 4], (long)sp[0x24 / 4], U8(t, 0x12) & 1);
    {   /* the use operands: kind, the symbol's type (+4), register (+0x10), the own symbol's kind (+0x14 -> +4) */
        void *o; int g;
        for (o = PTR(t, 0x1c), g = 0; o && !IsBadReadPtr(o, 0x1c) && g < 12; o = PTR(o, 0), g++) {
            void *sy = PTR(o, 0x18), *ow = PTR(o, 0x14); char cb[160]; cb[0] = 0;
            if (U8(o, 8) == 1 && sy && !IsBadReadPtr(sy, 0x20) && U8(sy, 4) == 2) cname(sy, cb);
            fprintf(out, "T     use k%x %s ty %d reg %lx own %d fl %02x.%02x cls %x\n", U8(o, 8), cb,
                    (sy && !IsBadReadPtr(sy, 0x20)) ? U8(sy, 4) : -1, (sy && !IsBadReadPtr(sy, 0x20)) ? U32(sy, 0x10) : 0,
                    (ow && !IsBadReadPtr(ow, 0x20)) ? U8(ow, 4) : -1, U8(o, 0x10), U8(o, 0x11), (unsigned)(*(unsigned short *)((char *)o + 10) >> 12));
        }
    }
    fflush(out);
}
static void __cdecl hIns(unsigned long *r) {
    if (!trOn()) return;
    {   /* C2HACKQ=N:delta[,N:delta]  the Nth queue insert of the function (1-based) gets delta */
        static int qn = 0; static void *qlf = 0; void *qcf = *(void **)((char *)real + 0xad730);
        const char *hq = getenv("C2HACKQ"); void *qc = (void *)r[7];
        if (qcf != qlf) { qn = 0; qlf = qcf; }
        qn++;
        if (hq && qc && !IsBadReadPtr(qc, 0x48)) {
            char qb[256], *qt; strncpy(qb, hq, 255); qb[255] = 0;
            for (qt = strtok(qb, ","); qt; qt = strtok(0, ",")) { char *cl = strchr(qt, ':'); if (cl && atoi(qt) == qn) *(long *)((char *)qc + 0xc) += atol(cl + 1); }
        }
        {   /* C2SAVQ=N:delta[,N:delta]  the Nth queue insert of the function gets delta on its savings (+0x40):
               savings < 1 = no register (the candidate is unprofitable and re-split) */
            const char *hs = getenv("C2SAVQ");
            if (hs && qc && !IsBadReadPtr(qc, 0x48)) {
                char sb[256], *st; strncpy(sb, hs, 255); sb[255] = 0;
                for (st = strtok(sb, ","); st; st = strtok(0, ",")) { char *cl = strchr(st, ':'); if (cl && atoi(st) == qn) *(long *)((char *)qc + 0x40) += atol(cl + 1); }
            }
        }
        {   const char *ha = getenv("C2AVAILQ");
            if (ha && qc && !IsBadReadPtr(qc, 0x48)) {
                char ab[256], *at; strncpy(ab, ha, 255); ab[255] = 0;
                for (at = strtok(ab, ","); at; at = strtok(0, ",")) { char *cl = strchr(at, ':'); int reg; void *set, *ch; int g = 0;
                    if (!cl || atoi(at) != qn) continue; reg = atoi(cl + 1); set = PTR(qc, 0x20);
                    if (set && !IsBadReadPtr(set, 4))
                        for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
                            if ((unsigned long)reg >= U32(ch, 0) && (unsigned long)reg < U32(ch, 0) + 32)
                                *(unsigned long *)((char *)ch + 8) &= ~(1ul << (reg - U32(ch, 0))); }
            }
        }
    }
    {
        const char *h = getenv("C2HACK"); void *cc = (void *)r[7];
        if (h && cc && !IsBadReadPtr(cc, 0x48)) {
            char nb[160], buf[512], *tok; cname(cc, nb); strncpy(buf, h, 511); buf[511] = 0;
            for (tok = strtok(buf, ","); tok; tok = strtok(0, ",")) {
                char *col = strchr(tok, ':'); size_t n;
                if (!col) continue; *col = 0; n = strlen(tok);
                if (tok[0] == '#') {
                    static unsigned long hid[64]; static int nh = 0; static void *lastf2 = 0; int q, seen2 = 0;
                    void *curf2 = *(void **)((char *)real + 0xad730);
                    unsigned long want = strtoul(tok + 1, 0, 16);
                    if (curf2 != lastf2) { nh = 0; lastf2 = curf2; }
                    if (U32(cc, 0x1c) != want) continue;
                    for (q = 0; q < nh; q++) if (hid[q] == want) seen2 = 1;
                    if (!seen2 && nh < 64) { hid[nh++] = want; *(long *)((char *)cc + 0xc) += atol(col + 1); }
                    continue;
                }
                if (!strncmp(nb, tok, n) && (nb[n] == '@' || nb[n] == 0)) {
                    static char done[64][64]; static unsigned long did[64]; static int nd = 0; static void *lastfn = 0; int q, seen = -1;
                    void *curfn = *(void **)((char *)real + 0xad730);
                    unsigned long myid = U32(cc, 0x1c);
                    if (curfn != lastfn) { nd = 0; lastfn = curfn; }
                    for (q = 0; q < nd; q++) if (!strcmp(done[q], tok)) seen = q;
                    if (seen < 0 && nd < 64) { strncpy(done[nd], tok, 63); done[nd][63] = 0; did[nd] = myid; seen = nd++; }
                    if (did[seen] == myid || getenv("C2HACK_ALL"))
                        *(long *)((char *)cc + 0xc) += atol(col + 1);
                }
            }
        }
    }
    fprintf(out, "T QUEUE"); pc((void *)r[7]); fprintf(out, "\n"); fflush(out); }
static void __cdecl hFwd(unsigned long *r) { if (!trOn()) return; fprintf(out, "T   EMPTIED->TRYFWD"); pc((void *)r[7]); fprintf(out, "\n"); fflush(out); }
static void __cdecl hFe32(unsigned long *r) { if (!trOn()) return; fprintf(out, "T FE32"); pc((void *)r[7]); fprintf(out, "\n"); fflush(out); }
static void __cdecl hAf7(unsigned long *r) {
    const char *h = getenv("C2AVAIL"); void *cc = (void *)r[6];
    {   /* C2AVAILN=n:reg  the nth AF7 call of the function drops reg */
        static int an = 0; static void *alf = 0; void *acf = *(void **)((char *)real + 0xad730);
        const char *hn = getenv("C2AVAILN"); void *ac = (void *)r[6];
        if (acf != alf) { an = 0; alf = acf; }
        if (trOn()) an++;
        gAf7N = an;
        if (hn && trOn() && ac && !IsBadReadPtr(ac, 0x48)) {
            char ab[256], *at; strncpy(ab, hn, 255); ab[255] = 0;
            for (at = strtok(ab, ","); at; at = strtok(0, ",")) { char *cl = strchr(at, ':'); int reg; void *set, *ch; int g = 0;
                if (!cl || atoi(at) != an) continue; reg = atoi(cl + 1); set = PTR(ac, 0x20);
                if (set && !IsBadReadPtr(set, 4))
                    for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
                        if ((unsigned long)reg >= U32(ch, 0) && (unsigned long)reg < U32(ch, 0) + 32)
                            *(unsigned long *)((char *)ch + 8) &= ~(1ul << (reg - U32(ch, 0))); }
        }
    }
    if (h && trOn() && cc && !IsBadReadPtr(cc, 0x48)) {
        char buf[512], *tok; static unsigned long done[64]; static int nd = 0; static void *lf = 0; int q, seen = 0;
        void *cf = *(void **)((char *)real + 0xad730);
        if (cf != lf) { nd = 0; lf = cf; }
        strncpy(buf, h, 511); buf[511] = 0;
        for (tok = strtok(buf, ","); tok; tok = strtok(0, ",")) {
            char *col = strchr(tok, ':'); unsigned long want; int reg;
            if (!col || tok[0] != '#') continue; *col = 0;
            want = strtoul(tok + 1, 0, 16); reg = atoi(col + 1);
            if (U32(cc, 0x1c) != want) continue;
            seen = 0; for (q = 0; q < nd; q++) if (done[q] == want * 16 + reg) seen = 1;
            if (seen) continue;
            if (nd < 64) done[nd++] = want * 16 + reg;
            { void *set = PTR(cc, 0x20), *ch; int g = 0;
              if (set && !IsBadReadPtr(set, 4))
                for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
                    if ((unsigned long)reg >= U32(ch, 0) && (unsigned long)reg < U32(ch, 0) + 32)
                        *(unsigned long *)((char *)ch + 8) &= ~(1ul << (reg - U32(ch, 0))); }
        }
    }
    if (!trOn()) return; fprintf(out, "T AF7 nregs %ld", *(long *)(r[4] + 20)); pc((void *)r[6]); fprintf(out, "\n"); fflush(out); }
/* the source lines of a basic block (instructions +0x1c .. +0x20, line at +0x10) */
static void blines(void *b, long *lo, long *hi)
{
    void *t, *end; int g = 0;
    *lo = 0x7fffffff; *hi = -1;
    if (!b || IsBadReadPtr(b, 0x24)) return;
    end = PTR(b, 0x20);
    for (t = PTR(b, 0x1c); t && t != end && g < 5000 && !IsBadReadPtr(t, 0x14); t = PTR(t, 0), g++) {
        long ln = *(short *)((char *)t + 0x10);
        if (ln > 0 && ln < *lo) *lo = ln;
        if (ln > *hi) *hi = ln;
    }
    if (*hi < 0) *lo = *hi = 0;
}
/* live range splitting (color.c, FUN_107453f8 -> FUN_10745670, Chow-Hennessy style): a piece starts at the first
   block of the range not yet in a piece (seed 1) and grows into successor blocks where the value is live (seed 0)
   while the registers free over the whole piece (avail, the running set) stay non-empty; references of
   registers given to other candidates, a call (callee-saved only), and the definition of an assigned candidate
   take registers out of it. Where it runs empty a split mark is inserted (CUT) and that block starts a piece. */
static void __cdecl hGrow(unsigned long *r)
{
    void *c = (void *)r[7], *b = (void *)r[6], *av = *(void **)(r[4] + 4);
    long lo, hi; char nb[160];
    if (!trOn()) return;
    blines(b, &lo, &hi);
    cname(c, nb);
    fprintf(out, "T GROW %s id %lx piece %ld %s blk@%lx lines %ld-%ld", nb, U32(c, 0x1c), (long)U32(b, 0x38),
            *(long *)(r[4] + 8) ? "seed" : "succ", (unsigned long)b & 0xffff, lo, hi);
    pset("avail-in", av, 1);
    fprintf(out, "\n");
    if (getenv("C2TRACE_IL")) {   /* the block's instructions: op@line, flag bytes +0x11/+0x12, uses (+0x1c) / defs (+0x20) */
        void *t, *end = PTR(b, 0x20), *o; int g = 0, k, h;
        for (t = PTR(b, 0x1c); t && t != end && g < 200 && !IsBadReadPtr(t, 0x24); t = PTR(t, 0), g++) {
            fprintf(out, "T    IL %lx@%d f%02x.%02x", U32(t, 4), (int)*(short *)((char *)t + 0x10), U8(t, 0x11), U8(t, 0x12));
            if (!(U8(t, 9) & 1)) { fprintf(out, " (k%02x)\n", U8(t, 8)); continue; }
            for (k = 0; k < 2; k++) {
                fprintf(out, k ? " D:" : " U:");
                for (h = 0, o = PTR(t, k ? 0x20 : 0x1c); o && !IsBadReadPtr(o, 0x1c) && h < 12; o = PTR(o, 0), h++) {
                    void *sy = PTR(o, 0x18);
                    if (U8(o, 8) != 1 || !sy || IsBadReadPtr(sy, 0x20)) { fprintf(out, " k%x", U8(o, 8)); continue; }
                    if (U8(sy, 4) == 2) { char cb[160]; cname(sy, cb); fprintf(out, " %s", cb); }
                    else if (U8(sy, 4) == 1 && PTR(sy, 8) && !IsBadReadPtr(PTR(sy, 8), 0x20)) fprintf(out, " %%%s", rn(U32(PTR(sy, 8), 0x1c)));
                    else fprintf(out, " s%x", U8(sy, 4));
                    /* C2TRACE_OPV=1: the operand's own symbol (+0x14), its tie index (+0x10 & 0xf) and flag bytes:
                       FUN_107083dc charges a tied def 0 only when def and first use name the SAME symbol */
                    if (getenv("C2TRACE_OPV")) fprintf(out, "[y%lx t%x f%02x.%02x]", U32(o, 0x14) & 0xfffff, U8(o, 0x10) & 0xf, U8(o, 0x10), U8(o, 0x11));
                    /* C2TRACE_OPY=1: the fields of the operand's own symbol that FUN_1074a332 reads before it folds a
                       scratch chain into its destination: kind (+4), flag bytes +5 / +7, +0x24 and the +0x38 link with
                       its +0x24 */
                    if (getenv("C2TRACE_OPY")) {
                        void *y = PTR(o, 0x14);
                        if (y && !IsBadReadPtr(y, 0x3c)) {
                            void *l = PTR(y, 0x38);
                            fprintf(out, "{k%x f%02x.%02x n%lx l%lx", U8(y, 4), U8(y, 5), U8(y, 7), U32(y, 0x24), (unsigned long)l & 0xfffff);
                            if (l && !IsBadReadPtr(l, 0x28)) fprintf(out, ":%lx", U32(l, 0x24));
                            fprintf(out, "}");
                        }
                    }
                }
            }
            fprintf(out, "\n");
        }
    }
    fflush(out);
}
/* every instruction the back end unlinks (FUN_10702ae5(instr = ecx)), with the caller: C2TRACE_DEL=1. Shows which
   instructions exist at allocation and leave no code (self copies, reloads behind a store, dead tests ..) */
/* C2TRACE_KEY=1: FUN_10730625 sets a candidate's tie key (+0x44) at each DEF operand while it walks every
   block from its last tuple back (0x1073066b); prints the candidate, the counter and the defining tuple */
static void __cdecl hKey(unsigned long *r)
{
    void *c = (void *)r[1], *t = (void *)r[5]; char nb[160];
    unsigned long k = IsBadReadPtr((void *)(r[4] + 0x1c), 4) ? 0 : *(unsigned long *)(r[4] + 0x1c);
    if (!trOn() || !c || IsBadReadPtr(c, 0x48) || !t || IsBadReadPtr(t, 0x24)) return;
    cname(c, nb);
    fprintf(out, "T KEY %s key %lx at %lx@%d\n", nb, k, U32(t, 4), (int)*(short *)((char *)t + 0x10));
}
/* C2TRACE_KEY=1 also: every tuple of that walk (0x10730789), its flag +9 (bit 0: counted) and the counter before it */
static void __cdecl hKeyWalk(unsigned long *r)
{
    void *t = (void *)r[5], *o; int g;
    unsigned long k = IsBadReadPtr((void *)(r[4] + 0x1c), 4) ? 0 : *(unsigned long *)(r[4] + 0x1c);
    if (!trOn() || !t || IsBadReadPtr(t, 0x24)) return;
    fprintf(out, "T KWALK %lx@%d flag %x cnt %lx D:", U32(t, 4), (int)*(short *)((char *)t + 0x10),
            (unsigned)U8(t, 9), k);
    /* each def operand: kind, '?' while unresolved (+0x18 the placeholder 0x107c4660), its symbol (+0x14) name */
    for (o = PTR(t, 0x20), g = 0; o && !IsBadReadPtr(o, 0x1c) && g < 16; o = PTR(o, 0), g++) {
        void *s = PTR(o, 0x14); char *nm = 0;
        if (s && !IsBadReadPtr(s, 0x20)) nm = PTR(s, 0x18);
        fprintf(out, " k%x%s:%s", U8(o, 8), U32(o, 0x18) == 0x107c4660 ? "?" : "",
                nm && !IsBadStringPtrA(nm, 96) && nm[0] > 32 && nm[0] < 127 ? nm : "-");
    }
    fprintf(out, "\n");
}

static void __cdecl hDel(unsigned long *r)
{
    void *t = (void *)r[7], *o; int k, h;
    unsigned long ret = IsBadReadPtr((void *)r[4], 4) ? 0 : *(unsigned long *)r[4];
    if (!trOn() || !t || IsBadReadPtr(t, 0x24)) return;
    fprintf(out, "T DEL %lx@%d from %lx", U32(t, 4), (int)*(short *)((char *)t + 0x10), ret - (unsigned long)real);
    if (U8(t, 9) & 1)
        for (k = 0; k < 2; k++) {
            fprintf(out, k ? " D:" : " U:");
            for (h = 0, o = PTR(t, k ? 0x20 : 0x1c); o && !IsBadReadPtr(o, 0x1c) && h < 12; o = PTR(o, 0), h++) {
                void *sy = PTR(o, 0x18);
                if (U8(o, 8) != 1 || !sy || IsBadReadPtr(sy, 0x20)) { void *s2 = PTR(o, 0x14); if (U8(o, 8) == 2 && s2 && !IsBadReadPtr(s2, 0x20)) { fprintf(out, " m:#%lx", U32(s2, 0x1c)); } else fprintf(out, " k%x", U8(o, 8)); continue; }
                if (U8(sy, 4) == 2) { char cb[160]; cname(sy, cb); fprintf(out, " %s", cb); if (PTR(sy, 0x10) && !IsBadReadPtr(PTR(sy, 0x10), 0x20)) fprintf(out, "=%s", rn(U32(PTR(sy, 0x10), 0x1c))); }
                else if (U8(sy, 4) == 1 && PTR(sy, 8) && !IsBadReadPtr(PTR(sy, 8), 0x20)) fprintf(out, " %%%s", rn(U32(PTR(sy, 8), 0x1c)));
                else fprintf(out, " s%x", U8(sy, 4));
            }
        }
    fprintf(out, "\n"); fflush(out);
}
static void __cdecl hCut(unsigned long *r)
{
    void *t = (void *)r[7]; void *c = candById(r[6]); char nb[160];
    if (!trOn()) return;
    if (c) cname(c, nb); else sprintf(nb, "id%lx", r[6]);
    {   /* C2CUTMOVE=name:op:backop  a CUT of `name` after an instr with opcode `op` moves back to after the nearest earlier instr with opcode `backop` */
        const char *h = getenv("C2CUTMOVE");
        if (h && !IsBadReadPtr(t, 0x24)) {
            char buf[128], *a, *b2; unsigned long op, bop; size_t n;
            strncpy(buf, h, 127); buf[127] = 0;
            a = strchr(buf, ':');
            if (a) { *a++ = 0; b2 = strchr(a, ':'); if (b2) { *b2++ = 0; op = strtoul(a, 0, 16); bop = strtoul(b2, 0, 16); n = strlen(buf);
                if (!strncmp(nb, buf, n) && (nb[n] == '@' || nb[n] == 0) && U32(t, 4) == op) {
                    void *q = t; int g = 0;
                    while (q && !IsBadReadPtr(q, 0x24) && U32(q, 4) != bop && g < 100) { q = PTR(q, 0xc); g++; }
                    if (q && !IsBadReadPtr(q, 0x24) && U32(q, 4) == bop) { r[7] = (unsigned long)q; t = q; fprintf(out, "T   CUTMOVE\n"); }
                } } }
        }
    }
    fprintf(out, "T   CUT %s before op %lx line %d\n", nb, IsBadReadPtr(t, 0x24) ? 0 : U32(t, 4),
            IsBadReadPtr(t, 0x24) ? 0 : (int)*(short *)((char *)t + 0x10));
    fflush(out);
}
/* the bulk split (FUN_10743bda, used when 3+ candidates are split at once and the function has 100+ candidates):
   the blocks are walked in layout order; each block where one of them is live gets free = regs - block[0x54]
   (registers of assigned candidates in the block); it joins the region of its FIRST predecessor (then
   successor) whose region still shares a free register with it (the region keeps the intersection), else opens
   a region; region boundaries get split marks for every candidate of the set (SPLITMARK). 0x10743d24: a block
   is considered, 0x10743d0e: its region is decided. */
static void blkdesc(void *b)
{
    long lo, hi;
    blines(b, &lo, &hi);
    fprintf(out, "blk@%lx[%ld-%ld r%ld]", (unsigned long)b & 0xffff, lo, hi, IsBadReadPtr(b, 0x58) ? -1L : (long)U32(b, 0x38));
}
/* the bulk split's entry (FUN_10743bda(fn, set = edx, avail)): the set of candidates an assignment left without a
   register; it splits them in regions only when the set has 3+ members and the function 100+ basic blocks (the
   count at 0x107ad5b8, made by FUN_10731d1d over the block list at the allocator's start), else one by one
   (FUN_107453f8 each, SPLIT / GROW / CUT) */
static long nblocks(void) { return *(long *)((char *)real + 0xad5b8); }
static int setcount(void *set)
{
    void *ch; int g = 0, b, n = 0;
    if (set && !IsBadReadPtr(set, 4))
        for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
            for (b = 0; b < 32; b++)
                if (U32(ch, 8) & (1ul << b)) n++;
    return n;
}
static void __cdecl hBulk(unsigned long *r)
{
    void *set = (void *)r[6];
    int n;
    if (!trOn()) return;
    {   /* C2BLOCKS=N  the block count the bulk split tests (below 100: every set is split one by one) */
        const char *hb = getenv("C2BLOCKS");   /* N or N:nth,nth,.. (only at those bulk split calls of the function, 1-based) */
        static long keep = -1; static int nb = 0; static void *lf = 0; void *cf = *(void **)((char *)real + 0xad730);
        if (cf != lf) { lf = cf; nb = 0; keep = *(long *)((char *)real + 0xad5b8); }
        nb++;
        if (hb) { const char *q = strchr(hb, ':'); int on = !q;
            for (; q && *q; q = strchr(q + 1, ',')) if (atoi(q + 1) == nb) on = 1;
            *(long *)((char *)real + 0xad5b8) = on ? atol(hb) : keep; }
    }
    n = setcount(set);
    fprintf(out, "T BULK n %d blocks %ld -> %s", n, nblocks(), n >= 3 && nblocks() >= 100 ? "regions" : "one-by-one");
    pset("set", set, 0);
    fprintf(out, "\n"); fflush(out);
}
static void __cdecl hRegionAt(unsigned long *r)
{
    void *b = (void *)r[1], *n; int g = 0;
    if (!trOn()) return;
    {   /* C2USED=lo-hi:mask[:nth],..  the block whose IL lines are lo..hi counts the registers of mask (bit = register
           id: 0x10 ebx, 0x40 ebp, 0x80 esi, 0x100 edi, 0xe eax ecx edx) as used in the bulk split (nth: only in the
           nth bulk split in regions of the function, 1-based; default every one): 0x1de makes it a full block (no
           region, each candidate cut alone inside it), one register keeps it out of a region that leaves only
           that one free. Only blocks whose used set already has a register (a chunk to write to). */
        const char *h = getenv("C2USED"); static int nb = 0; static void *lf = 0, *first = 0; void *cf = *(void **)((char *)real + 0xad730);
        long lo, hi;
        if (cf != lf) { lf = cf; nb = 0; first = 0; }
        if (!first || first == b) { first = b; nb++; }
        blines(b, &lo, &hi);
        while (h && *h) { const char *d = strchr(h, '-'), *q = strchr(h, ':'), *e = strchr(h, ','), *q2;
            if (d && q && (!e || q < e) && atol(h) == lo && atol(d + 1) == hi) {
                void *set = PTR(b, 0x54), *ch = set && !IsBadReadPtr(set, 4) ? PTR(set, 0) : 0;
                q2 = strchr(q + 1, ':'); if (q2 && e && q2 > e) q2 = 0;
                if ((!q2 || atoi(q2 + 1) == nb) && ch && !IsBadReadPtr(ch, 12) && U32(ch, 0) == 0)
                    *(unsigned long *)((char *)ch + 8) |= strtoul(q + 1, 0, 16);
            }
            h = e ? e + 1 : 0; } }
    fprintf(out, "T REGION? "); blkdesc(b);
    pset("used", PTR(b, 0x54), 1);
    fprintf(out, " preds");
    for (n = PTR(b, 8); n && !IsBadReadPtr(n, 12) && g < 50; n = PTR(n, 4), g++) { fprintf(out, " "); blkdesc(PTR(n, 8)); }
    fprintf(out, " succs");
    for (g = 0, n = PTR(b, 0xc); n && !IsBadReadPtr(n, 16) && g < 50; n = PTR(n, 0), g++) { fprintf(out, " "); blkdesc(PTR(n, 0xc)); }
    if (getenv("C2TRACE_OPS")) {
        void *t, *end = PTR(b, 0x20);
        fprintf(out, " ops");
        for (g = 0, t = PTR(b, 0x1c); t && t != end && g < 60 && !IsBadReadPtr(t, 0x24); t = PTR(t, 0), g++)
            fprintf(out, " %lx@%d", U32(t, 4), (int)*(short *)((char *)t + 0x10));
    }
    fprintf(out, "\n"); fflush(out);
}
static void __cdecl hRegionSet(unsigned long *r)
{
    void *b = (void *)r[1], *lst = *(void **)(r[4] + 0x18); long cnt = *(long *)(r[4] + 0x1c), reg, i;
    if (!trOn()) return;
    reg = IsBadReadPtr(b, 0x58) ? 0 : (long)U32(b, 0x38);
    fprintf(out, "T REGION= "); blkdesc(b);
    for (i = cnt; lst && i > reg && !IsBadReadPtr(lst, 8); i--) lst = PTR(lst, 0);
    if (lst && reg > 0) pset("region-used", PTR(lst, 4), 1);
    fprintf(out, "\n"); fflush(out);
}
/* AF7 (FUN_10708af7, the interference / pressure walk before the choice) at 0x107097cd: avail &= [0x107c9624]
   at a call the candidate is live across, or where the byte-register pressure leaves one register for a live
   byte value: this is the avail drop between AF7 and ASSIGN */
static void __cdecl hRestrict(unsigned long *r)
{
    void *c = *(void **)(r[4] + 0x28), *t = (void *)r[5];
    if (!trOn()) return;
    fprintf(out, "T   RESTRICT at op %lx line %d %s:", IsBadReadPtr(t, 0x24) ? 0 : U32(t, 4),
            IsBadReadPtr(t, 0x24) ? 0 : (int)*(short *)((char *)t + 0x10),
            !IsBadReadPtr(t, 0x24) && (U8(t, 0x12) & 2) ? "call" : "byte pressure");
    pc(c);
    pset("keep", *(void **)((char *)real + 0xc9624), 1);
    fprintf(out, "\n"); fflush(out);
}
/* the priority pass's per-block change of every candidate's priority (+0xc): +refcost*P*w where it is referenced,
   -P*w where it lives through unreferenced (FUN_10707a0b's block end) */
static struct { void *c; long pr; } prTab[4096];
static int prN;
static void scanPrio(int blk)
{
    unsigned long a; int i;
    if (!trOn() || !getenv("C2TRACE_PRIO")) return;
    if (blk < -1) prN = 0;
    for (a = 0xac5b8; a < 0xad5b8; a += 4) {
        void *c = *(void **)((char *)real + a); int g = 0;
        for (; c && !IsBadReadPtr(c, 0x48) && g < 5000; c = PTR(c, 0x2c), g++) {
            long v = (long)U32(c, 0xc);
            for (i = 0; i < prN; i++) if (prTab[i].c == c) break;
            if (i == prN) { if (prN >= 4096) continue; prTab[prN].c = c; prTab[prN].pr = 0; prN++; }
            if (prTab[i].pr != v) {
                char nb[160]; cname(c, nb);
                fprintf(out, "T PRI %s id %lx blk %d %+ld = %ld\n", nb, U32(c, 0x1c), blk, v - prTab[i].pr, v);
                prTab[i].pr = v;
            }
        }
    }
}
static void cands(void);
static void __cdecl hReg(unsigned long *r)
{
    char *cur, *nm = 0;
    if (!out)
        return;
    cur = *(char **)((char *)real + 0xad730);
    if (!IsBadReadPtr(cur, 0x1c))
        nm = *(char **)(cur + 0x18);
    fprintf(out, "allocreg %s\n", nm && !IsBadStringPtrA(nm, 128) ? nm : "?");
    cands();
}

static void __cdecl hInsA(unsigned long *r)
{
    void *a = (void *)r[7], *t = (void *)r[6], *o; int k, h;
    unsigned long ret = IsBadReadPtr((void *)r[4], 4) ? 0 : *(unsigned long *)r[4];
    unsigned long ret2 = IsBadReadPtr((void *)(r[4] + 4), 4) ? 0 : *(unsigned long *)(r[4] + 4);
    if (!trOn() || !t || IsBadReadPtr(t, 0x24) || !a || IsBadReadPtr(a, 0x24)) return;
    if (!getenv("C2TRACE_INSALL") && U32(t, 4) != 1 && U32(t, 4) != 0x2b4) return;
    fprintf(out, "T INS %lx@%d after %lx@%d from %lx (%lx)", U32(t, 4), (int)*(short *)((char *)t + 0x10), U32(a, 4), (int)*(short *)((char *)a + 0x10), ret - (unsigned long)real, ret2 - (unsigned long)real);
    if (U8(t, 9) & 1)
        for (k = 0; k < 2; k++) {
            fprintf(out, k ? " D:" : " U:");
            for (h = 0, o = PTR(t, k ? 0x20 : 0x1c); o && !IsBadReadPtr(o, 0x1c) && h < 12; o = PTR(o, 0), h++) {
                void *sy = PTR(o, 0x18);
                if (U8(o, 8) != 1 || !sy || IsBadReadPtr(sy, 0x20)) { void *s2 = PTR(o, 0x14); if (U8(o, 8) == 2 && s2 && !IsBadReadPtr(s2, 0x20)) { char cb[160]; cname(s2, cb); fprintf(out, " m:%s#%lx", cb, U32(s2, 0x1c)); } else fprintf(out, " k%x", U8(o, 8)); continue; }
                if (U8(sy, 4) == 2) { char cb[160]; cname(sy, cb); fprintf(out, " %s#%lx", cb, U32(sy, 0x1c)); if (PTR(sy, 0x10) && !IsBadReadPtr(PTR(sy, 0x10), 0x20)) fprintf(out, "=%s", rn(U32(PTR(sy, 0x10), 0x1c))); }
                else if (U8(sy, 4) == 1 && PTR(sy, 8) && !IsBadReadPtr(PTR(sy, 8), 0x20)) fprintf(out, " %%%s", rn(U32(PTR(sy, 8), 0x1c)));
                else fprintf(out, " s%x", U8(sy, 4));
            }
        }
    else if (U32(t, 4) == 0x2b4) {
        void *set = PTR(t, 0x14), *ch; int g = 0;
        fprintf(out, " set{");
        if (set && !IsBadReadPtr(set, 4))
            for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
                fprintf(out, " %lx:%08lx", U32(ch, 0), U32(ch, 8));
        fprintf(out, " }");
    }
    fprintf(out, "\n"); fflush(out);
}

static void dumpops(void *t)
{
    int k, h; void *o;
    fprintf(out, "%lx@%d", U32(t, 4), (int)*(short *)((char *)t + 0x10));
    if (U8(t, 9) & 1)
        for (k = 0; k < 2; k++) {
            fprintf(out, k ? " D:" : " U:");
            for (h = 0, o = PTR(t, k ? 0x20 : 0x1c); o && !IsBadReadPtr(o, 0x1c) && h < 12; o = PTR(o, 0), h++) {
                void *sy = PTR(o, 0x18);
                if (U8(o, 8) != 1 || !sy || IsBadReadPtr(sy, 0x20)) { void *s2 = PTR(o, 0x14); if (U8(o, 8) == 2 && s2 && !IsBadReadPtr(s2, 0x20)) { fprintf(out, " m:#%lx", U32(s2, 0x1c)); } else fprintf(out, " k%x", U8(o, 8)); continue; }
                if (U8(sy, 4) == 2) { char cb[160]; cname(sy, cb); fprintf(out, " %s#%lx", cb, U32(sy, 0x1c)); if (PTR(sy, 0x10) && !IsBadReadPtr(PTR(sy, 0x10), 0x20)) fprintf(out, "=%s", rn(U32(PTR(sy, 0x10), 0x1c))); }
                else if (U8(sy, 4) == 1 && PTR(sy, 8) && !IsBadReadPtr(PTR(sy, 8), 0x20)) fprintf(out, " %%%s", rn(U32(PTR(sy, 8), 0x1c)));
                else fprintf(out, " s%x", U8(sy, 4));
            }
        }
    else if (U32(t, 4) == 0x2b4) {
        void *set = PTR(t, 0x14), *ch; int g = 0;
        fprintf(out, " set{");
        if (set && !IsBadReadPtr(set, 4))
            for (ch = PTR(set, 0); ch && !IsBadReadPtr(ch, 12) && g < 200; ch = PTR(ch, 4), g++)
                fprintf(out, " %lx:%08lx", U32(ch, 0), U32(ch, 8));
        fprintf(out, " }");
    } else fprintf(out, " (k%02x)", U8(t, 8));
}
static void dumpall(void *t, const char *tag)
{
    void *p = t; int g = 0;
    while (PTR(p, 0xc) && !IsBadReadPtr(PTR(p, 0xc), 0x24) && g < 20000) { p = PTR(p, 0xc); g++; }
    fprintf(out, "T DUMP %s\n", tag);
    for (g = 0; p && !IsBadReadPtr(p, 0x24) && g < 20000; p = PTR(p, 0), g++) { fprintf(out, "T  I "); dumpops(p); fprintf(out, "\n"); }
    fflush(out);
}
static void __cdecl hHead(unsigned long *r)
{
    static void *lastf; void *cf = *(void **)((char *)real + 0xad730);
    if (!trOn()) return;
    if (cf != lastf) { lastf = cf; dumpall((void *)r[7], "before-headmerge"); }
    fprintf(out, "T HEADMERGE branch "); dumpops((void *)r[7]); fprintf(out, "\n"); fflush(out);
}

static void __cdecl hMk(unsigned long *r)
{
    unsigned long *sp = (unsigned long *)r[4]; void *o; int i;
    if (!trOn() || IsBadReadPtr(sp, 64)) return;
    o = (void *)sp[1];
    fprintf(out, "T MK op %lx from %lx", r[7], sp[0] - (unsigned long)real);
    if (o && !IsBadReadPtr(o, 0x1c)) {
        void *s2 = PTR(o, 0x14), *sy = PTR(o, 0x18);
        fprintf(out, " k%x", U8(o, 8));
        if (U8(o, 8) == 2 && s2 && !IsBadReadPtr(s2, 0x20)) fprintf(out, " m:#%lx", U32(s2, 0x1c));
        if (U8(o, 8) == 1 && sy && !IsBadReadPtr(sy, 0x20)) fprintf(out, " r:#%lx", U32(sy, 0x1c));
    }
    fprintf(out, " stack");
    for (i = 2; i < 40; i++) { unsigned long v = sp[i] - (unsigned long)real; if (v > 0x1000 && v < 0xab000) fprintf(out, " %lx", v); }
    fprintf(out, "\n"); fflush(out);
}

static void __cdecl hClone(unsigned long *r)
{
    unsigned long *sp = (unsigned long *)r[4]; void *o = (void *)r[7]; int i;
    if (!trOn() || IsBadReadPtr(sp, 200) || !o || IsBadReadPtr(o, 0x24)) return;
    if (U8(o, 8) == 2) {
        void *s2 = PTR(o, 0x14); unsigned long id;
        if (!s2 || IsBadReadPtr(s2, 0x20)) return;
        id = U32(s2, 0x1c);
        if (id != 3 && id != 8) return;
        fprintf(out, "T CLONE opnd m:#%lx from %lx stack", id, sp[0] - (unsigned long)real);
    } else if ((U8(o, 9) & 1) && U32(o, 4) == 1) {
        void *u = PTR(o, 0x1c), *s2; unsigned long id;
        if (!u || IsBadReadPtr(u, 0x1c) || U8(u, 8) != 2) return;
        s2 = PTR(u, 0x14); if (!s2 || IsBadReadPtr(s2, 0x20)) return;
        id = U32(s2, 0x1c);
        if (id != 3 && id != 8) return;
        fprintf(out, "T CLONE instr m:#%lx from %lx stack", id, sp[0] - (unsigned long)real);
    } else return;
    for (i = 1; i < 48; i++) { unsigned long v = sp[i] - (unsigned long)real; if (v > 0x1000 && v < 0xab000) fprintf(out, " %lx", v); }
    fprintf(out, "\n"); fflush(out);
}

static void __cdecl hCFree(unsigned long *r)
{
    if (!trOn() || !getenv("C2TRACE_IDS")) return;
    { void *c = (void *)r[2]; /* esi: the record (already zeroed) */ fprintf(out, "T CFREE %lx" "\n", r[6]); fflush(out); }
}
static void __cdecl hCNew(unsigned long *r)
{
    void *c = (void *)r[2]; char nb[160];
    if (trOn()) { const char *h = getenv("C2POPAT"); static int cnt = 0; static void *lf = 0; void *cf = *(void **)((char *)real + 0xad730);
        if (cf != lf) { lf = cf; cnt = 0; }
        cnt++;
        if (h) { int n = atoi(h), k = 0, i; const char *q = strchr(h, ':'); void **head = (void **)((char *)real + 0xc4658);
            if (q) k = atoi(q + 1);
            if (cnt == n) for (i = 0; i < k && *head && !IsBadReadPtr(*head, 0x48); i++) *head = PTR(*head, 0x2c); } }
    if (trOn()) { /* C2STK=N:i0.i1.i2..,M:..  after the Nth record creation of the function, relink the top K records of the
                     free stack (K = the number of indices): the new order from the top is old[i0], old[i1], ..; an index
                     left out drops that record */
        const char *h = getenv("C2STK"); static int cnt2 = 0; static void *lf2 = 0; void *cf = *(void **)((char *)real + 0xad730);
        if (cf != lf2) { lf2 = cf; cnt2 = 0; }
        cnt2++;
        while (h && *h) { int n = atoi(h); const char *q = strchr(h, ':'), *e = strchr(h, ',');
            if (q && n == cnt2) { void **head = (void **)((char *)real + 0xc4658); void *old[64], *rest; int idx[64], k = 0, i, m = 0;
                for (q++; *q && *q != ',' && k < 64; ) { idx[k++] = atoi(q); if (idx[k - 1] + 1 > m) m = idx[k - 1] + 1; while (*q && *q != '.' && *q != ',') q++; if (*q == '.') q++; }
                rest = *head;
                for (i = 0; i < m && rest && !IsBadReadPtr(rest, 0x48); i++) { old[i] = rest; rest = PTR(rest, 0x2c); }
                if (i == m) { for (i = k - 1; i >= 0; i--) { *(void **)((char *)old[idx[i]] + 0x2c) = rest; rest = old[idx[i]]; } *head = rest; } }
            h = e ? e + 1 : 0; } }
    if (!trOn() || !getenv("C2TRACE_IDS") || !c || IsBadReadPtr(c, 0x48)) return;
    cname(c, nb);
    { void *sy = PTR(c, 0); int j; fprintf(out, "T CNEW %lx %s from %lx", U32(c, 0x1c), nb, IsBadReadPtr((void *)r[4], 12) ? 0 : ((unsigned long *)r[4])[2] - (unsigned long)real);
      if (sy && !IsBadReadPtr(sy, 0x40) && getenv("C2TRACE_IDSV")) { void *v = PTR(sy, 0x28); if (U8(sy, 4) == 0xd && v && !IsBadReadPtr(v, 0x30)) { fprintf(out, " val"); for (j = 0; j < 0x28; j += 4) fprintf(out, " %lx", U32(v, j)); } }
      fprintf(out, "\n"); fflush(out); }
}
static void midhook(unsigned long rva, int len, void (__cdecl *h)(unsigned long *), const unsigned char *expect)
{
    unsigned char *fn = (unsigned char *)real + rva, *p, *s;
    DWORD old;
    if (memcmp(fn, expect, len))
        return;
    s = p = (unsigned char *)VirtualAlloc(0, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    *p++ = 0x60; *p++ = 0x9c; *p++ = 0x54;            /* pushad; pushfd; push esp */
    *p++ = 0xe8; *(long *)p = (long)h - (long)(p + 4); p += 4;
    *p++ = 0x83; *p++ = 0xc4; *p++ = 0x04;            /* add esp,4 */
    *p++ = 0x9d; *p++ = 0x61;                          /* popfd; popad */
    if (fn[0] == 0xe8 && len == 5) {                   /* a call rel32: retarget */
        *p++ = 0xe8; *(long *)p = (long)(fn + 5 + *(long *)(fn + 1)) - (long)(p + 4); p += 4;
    } else {
        memcpy(p, fn, len); p += len;
    }
    *p++ = 0xe9; *(long *)p = (long)(fn + len) - (long)(p + 4);
    VirtualProtect(fn, len, PAGE_EXECUTE_READWRITE, &old);
    fn[0] = 0xe9; *(long *)(fn + 1) = (long)s - (long)(fn + 5);
    memset(fn + 5, 0x90, len - 5);
    VirtualProtect(fn, len, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, len);
}

/* the register allocator's candidates of the current function (layout from rea's c2prio: hash buckets at
   0xac5b8..0xad5b8, next at +0x2c, priority at +0xc, tie at +0x44, register symbol at +0x10) */
static void cands(void)
{
    static const char *regs[] = { "r0", "r1", "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi" };
    unsigned long a;
    for (a = 0xac5b8; a < 0xad5b8; a += 4) {
        void *c = *(void **)((char *)real + a);
        int g = 0;
        for (; c && !IsBadReadPtr(c, 0x48) && g < 5000; c = PTR(c, 0x2c), g++) {
            void *c0 = PTR(c, 0), *s;
            char *nm = 0;
            unsigned long r = U32(c, 0x10), d;
            if (IsBadReadPtr(c0, 0x20))
                continue;
            s = PTR(c0, 0);
            if (!IsBadReadPtr(s, 0x1c))
                nm = PTR(s, 0x18);
            fprintf(out, " cand ");
            if (nm && !IsBadStringPtrA(nm, 96) && (nm[0] == '_' || (nm[0] >= 'A' && nm[0] <= 'z')))
                fprintf(out, "%s", nm);
            else
                fprintf(out, "%s#%lx", U32(c0, 4) == 0x100d ? "const" : U32(c0, 4) == 3 ? "temp" : "k", U32(c0, 0x1c));
            d = r - ((unsigned long)real + 0xc49e8);
            fprintf(out, "@%lx prio %ld tie %lx reg %s", (unsigned long)c & 0xffff, (long)U32(c, 0xc), U32(c, 0x44),
                    r && d % 0x58 == 0 && d / 0x58 < 10 ? regs[d / 0x58] : "-");
            if (getenv("C2DAG_RAW")) {
                int j;
                fprintf(out, "  c0:");
                for (j = 0; j < 0x38; j += 4)
                    fprintf(out, " %lx", U32(c0, j));
                fprintf(out, "  c:");
                for (j = 0; j < 0x48; j += 4)
                    fprintf(out, " %lx", U32(c, j));
            }
            fprintf(out, "\n");
        }
    }
}

static void find(const char *name)
{
    /* discovery aid: which global of the back end leads to the current function's name */
    IMAGE_DOS_HEADER *dos = (IMAGE_DOS_HEADER *)real;
    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)((char *)real + dos->e_lfanew);
    IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    int k, o;
    unsigned long a;
    for (k = 0; k < nt->FileHeader.NumberOfSections; k++, s++) {
        if (!(s->Characteristics & IMAGE_SCN_MEM_WRITE))
            continue;
        for (a = 0; a + 4 <= s->Misc.VirtualSize; a += 4) {
            char *p = *(char **)((char *)real + s->VirtualAddress + a);
            if (IsBadReadPtr(p, 0x44))
                continue;
            if (!IsBadStringPtrA(p, 64) && !strcmp(p, name))
                fprintf(out, "  find %s: [rva %lx] -> string\n", name, s->VirtualAddress + a);
            for (o = 0; o < 0x40; o += 4) {
                char *q = *(char **)(p + o);
                if (!IsBadReadPtr(q, 8) && !IsBadStringPtrA(q, 64) && !strcmp(q, name))
                    fprintf(out, "  find %s: [rva %lx] -> +%x -> string\n", name, s->VirtualAddress + a, o);
            }
        }
    }
}

static void __cdecl dump(void)
{
    void *first, *last, *n, *e, *t;
    void *nodes[4096];
    int cnt = 0, i, j;

    if (!out)
        return;
    first = PTR(savedP, 0);
    last = PTR(savedP, 4);
    for (n = first; n && cnt < 4096; n = PTR(n, 0)) {
        nodes[cnt++] = n;
        if (n == last)
            break;
    }
    {
        /* the function being compiled: [c2 + 0xad730] -> +0x18 -> its decorated name (found with C2DAG_FIND) */
        char *cur = *(char **)((char *)real + 0xad730), *nm = 0;
        if (!IsBadReadPtr(cur, 0x1c))
            nm = *(char **)(cur + 0x18);
        {
            static void *lastfn;
            if (cur != lastfn) {
                lastfn = cur;
                fprintf(out, "func %s\n", nm && !IsBadStringPtrA(nm, 128) ? nm : "?");
            }
        }
        fprintf(out, "block %d func %s nodes %d\n", blockNo++, nm && !IsBadStringPtrA(nm, 128) ? nm : "?", cnt);
    }
    {
        const char *f = getenv("C2DAG_FIND");
        char key[16], *hit;
        if (f) {
            sprintf(key, "%d:", blockNo - 1);
            hit = strstr(f, key);
            if (hit && (hit == f || hit[-1] == ',')) {
                char name[64];
                int m = 0;
                hit += strlen(key);
                while (hit[m] && hit[m] != ',' && m < 63) { name[m] = hit[m]; m++; }
                name[m] = 0;
                find(name);
            }
        }
    }
    for (i = 0; i < cnt; i++) {
        n = nodes[i];
        t = PTR(n, 0x1c);
        fprintf(out, " %3d op=%-4lx cls=%-2x ln=%-3ld prio=%-6lu h=%-3u in=%u out=%u fl=%02x ->", i, t ? U32(t, 4) : 0xffffUL,
                t ? U8(t, 8) : 0xff, t ? (long)U32(t, 0x10) : -1L, U32(n, 0x28), U16(n, 0x34), U16(n, 0x20), U16(n, 0x22), U8(n, 0x3c));
        for (e = PTR(n, 0xc); e; e = PTR(e, 0)) {
            void *tg = PTR(e, 0xc);
            for (j = 0; j < cnt && nodes[j] != tg; j++)
                ;
            fprintf(out, " %d/%u:%lx", j < cnt ? j : -1, U16(e, 0x14), U32(e, 0x10));
        }
        if (t) {
            fprintf(out, "  |");
            opnds(PTR(t, 0x1c));
            fprintf(out, " |");
            opnds(PTR(t, 0x20));
        }
        if (t && getenv("C2DAG_RAW")) {
            fprintf(out, "   raw");
            for (j = 0; j < 0x40; j += 4)
                fprintf(out, " %lx", U32(t, j));
        }
        fprintf(out, "\n");
    }
    fflush(out);
}

/* second hook: the allocator's priority pass (FUN_10707a0b), first return per function */
static unsigned char *tramp2;
static void *savedRet2;
static void __cdecl dump2(void)
{
    static void *lastfn;
    char *cur, *nm = 0;
    if (!out)
        return;
    if (allocFirst) { scanSav("end"); scanPrio(allocBlk - 1); }
    cur = *(char **)((char *)real + 0xad730);
    if (cur == lastfn)
        return;
    lastfn = cur;
    allocFirst = 0;
    if (!IsBadReadPtr(cur, 0x1c))
        nm = *(char **)(cur + 0x18);
    fprintf(out, "alloc %s\n", nm && !IsBadStringPtrA(nm, 128) ? nm : "?");
    cands();
    fflush(out);
}

static void __cdecl enter2(void)
{
    static void *seen;
    void *cur = *(void **)((char *)real + 0xad730);
    allocFirst = cur != seen || (getenv("C2TRACE_ALLPASS") && trOn());
    if (allocFirst && cur == seen && out) fputs("allocpass\n", out);
    if (trOn() && out) fprintf(out, "T BLOCKS %ld\n", nblocks());
    seen = cur;
    allocBlk = 0;
    if (allocFirst) { savN = 0; scanPrio(-2); }
    if (allocFirst && out) {
        char *nm = IsBadReadPtr(cur, 0x1c) ? 0 : *(char **)((char *)cur + 0x18);
        fprintf(out, "allocrefs %s\n", nm && !IsBadStringPtrA(nm, 128) ? nm : "?");
    }
}

static __declspec(naked) void stub2(void)
{
    __asm {
        pushad
        call enter2
        popad
        pop eax
        mov savedRet2, eax
        call dword ptr [tramp2]
        pushad
        call dump2
        popad
        jmp dword ptr [savedRet2]
    }
}

static __declspec(naked) void stub(void)
{
    __asm {
        mov savedP, ecx
        pop eax
        mov savedRet, eax
        call dword ptr [tramp]
        pushad
        call dump
        popad
        jmp dword ptr [savedRet]
    }
}

static void install(void)
{
    char path[MAX_PATH], *s;
    unsigned char *fn;
    DWORD old;
    const char *o;

    GetModuleFileNameA(GetModuleHandleA("c2.dll"), path, MAX_PATH);
    s = strrchr(path, '\\');
    strcpy(s ? s + 1 : path, "c2real.dll");
    real = LoadLibraryA(path);
    if (!real) {
        MessageBoxA(0, path, "c2proxy: cannot load", 0);
        ExitProcess(3);
    }
    realInvoke = (INVOKE)GetProcAddress(real, "_InvokeCompilerPass@12");
    realAbort = (ABORT)GetProcAddress(real, "_AbortCompilerPass@4");
    o = getenv("C2DAG_OUT");
    if (o && *o)
        out = fopen(o, "a");
    fn = (unsigned char *)real + RVA_PRIORITY;
    if (fn[0] != 0x51 || fn[1] != 0x53 || fn[2] != 0x55 || fn[3] != 0x8b || fn[4] != 0x29)
        return; /* not the build this was written for: run unhooked */
    tramp = (unsigned char *)VirtualAlloc(0, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    memcpy(tramp, fn, 5);
    tramp[5] = 0xe9;
    *(long *)(tramp + 6) = (long)(fn + 5) - (long)(tramp + 10);
    VirtualProtect(fn, 5, PAGE_EXECUTE_READWRITE, &old);
    if (!getenv("C2TRACE_NOXJ")) {
    fn[0] = 0xe9;
    *(long *)(fn + 1) = (long)stub - (long)(fn + 5);
    }
    VirtualProtect(fn, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, 5);
    /* FUN_10707a0b: sub esp,28h / push esi / mov esi,ecx (6 bytes) */
    fn = (unsigned char *)real + 0x7a0b;
    if (fn[0] == 0x83 && fn[1] == 0xec && fn[2] == 0x28 && fn[3] == 0x56 && fn[4] == 0x8b && fn[5] == 0xf1) {
        tramp2 = (unsigned char *)VirtualAlloc(0, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
        memcpy(tramp2, fn, 6);
        tramp2[6] = 0xe9;
        *(long *)(tramp2 + 7) = (long)(fn + 6) - (long)(tramp2 + 11);
        VirtualProtect(fn, 6, PAGE_EXECUTE_READWRITE, &old);
        fn[0] = 0xe9;
        *(long *)(fn + 1) = (long)stub2 - (long)(fn + 5);
        fn[5] = 0x90;
        VirtualProtect(fn, 6, old, &old);
        FlushInstructionCache(GetCurrentProcess(), fn, 6);
        {
            static const unsigned char e1[] = { 0xe8, 0xc9, 0x0b, 0x00, 0x00 };
            static const unsigned char e2[] = { 0x8b, 0x4e, 0x24, 0x03, 0xd7 };
            static const unsigned char e3[] = { 0x41, 0x89, 0x4e, 0x24, 0x8b, 0x4e, 0x3c };
            static const unsigned char e4[] = { 0x0f, 0xaf, 0x74, 0x24, 0x24 };
            static const unsigned char e5[] = { 0x81, 0xec, 0x8c, 0x00, 0x00, 0x00 };
            static const unsigned char e6[] = { 0xe8, 0xd8, 0x1b, 0xfd, 0xff };
            midhook(0x7b6e, 5, hP, e4);
            if (!getenv("C2TRACE_NOXJ")) midhook(0x12437, 6, hXJ, e5);
            midhook(0x315c3, 5, hReg, e6);
            midhook(0x7b31, 5, hBlock, e1);
            midhook(0x7c42, 5, hUse, e2);
            midhook(0x7ed2, 7, hDef, e3);
            {
                static const unsigned char t1[] = { 0x51, 0x53, 0x55, 0x8b, 0xe9 };
                static const unsigned char t2[] = { 0x83, 0xec, 0x14, 0x53, 0x56 };
                static const unsigned char t3[] = { 0x53, 0x55, 0x56, 0x8b, 0xf1 };
                static const unsigned char t4[] = { 0x55, 0x56, 0x8b, 0xf1, 0xf6, 0x46, 0x06, 0x01 };
                static const unsigned char t5[] = { 0x83, 0xec, 0x14, 0x53, 0x55 };
                static const unsigned char t6[] = { 0x51, 0x85, 0xd2, 0x56, 0x8b, 0xf1 };
                static const unsigned char t7[] = { 0x53, 0x8a, 0x59, 0x05, 0x8b, 0xc2 };
                static const unsigned char t8[] = { 0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1 };
                static const unsigned char t9[] = { 0x51, 0x53, 0x56, 0x8b, 0xf1 };
                static const unsigned char t10[] = { 0x83, 0xec, 0x6c, 0x53, 0x55 };
                if (getenv("C2TRACE_FUNC")) {
                    midhook(0x9937, 5, hAssign, t1);
                    midhook(0x9bb6, 5, hAfter, t2);
                    if (!getenv("C2TRACE_LITE")) midhook(0x739f7, 5, hNoReg, t3);
                    if (!getenv("C2TRACE_LITE")) midhook(0x43332, 8, hUnprof, t4);
                    midhook(0x453f8, 5, hSplit, t5);
                    if (getenv("C2TRACE_INS")) { static const unsigned char ti[] = { 0x8b, 0x01, 0x89, 0x02, 0x89, 0x11 }; midhook(0x3d9d, 6, hInsA, ti); }
                    if (getenv("C2TRACE_HEAD")) { static const unsigned char th[] = { 0x81, 0xec, 0x94, 0x00, 0x00, 0x00 }; midhook(0x11883, 6, hHead, th); }
                    if (getenv("C2TRACE_MK")) { static const unsigned char tm[] = { 0x83, 0xec, 0x0c, 0x53, 0x55, 0x56 }; midhook(0x24d5, 6, hMk, tm); }
                    if (getenv("C2TRACE_CLONE")) { static const unsigned char tc[] = { 0x83, 0xec, 0x08, 0x8a, 0x51, 0x08 }; midhook(0x282d, 6, hClone, tc); }
                    { static const unsigned char tf[] = { 0x8b, 0x0d, 0x58, 0x46, 0x7c, 0x10 }; midhook(0x693f, 6, hCFree, tf); }
                    { static const unsigned char tn[] = { 0x5f, 0x8b, 0xc6, 0x5e, 0xc3 }; midhook(0x6400, 5, hCNew, tn); }
                    if (getenv("C2TRACE_KEY")) { static const unsigned char tk[] = { 0x8b, 0x4c, 0x24, 0x1c, 0x89, 0x7d, 0x18 }; midhook(0x30664, 7, hKey, tk);
                        { static const unsigned char tw[] = { 0xf6, 0x43, 0x09, 0x01, 0x8b, 0x53, 0x0c }; midhook(0x30789, 7, hKeyWalk, tw); } }
                    if (getenv("C2TRACE_DEL")) { static const unsigned char td[] = { 0x8b, 0x41, 0x0c, 0x8b, 0x11 }; midhook(0x2ae5, 5, hDel, td); }
                    if (!getenv("C2TRACE_LITE")) midhook(0x44000, 6, hMark, t6);
                    if (getenv("C2TRACE_CNT") || getenv("C2CNTSUB") || getenv("C2CNTADD")) { static const unsigned char tq[] = { 0x3b, 0xc5, 0x89, 0x4c, 0x24, 0x58 }; midhook(0x9490, 6, hCnt, tq); }
                    midhook(0x8a6e, 6, hIns, t7);
                    if (!getenv("C2TRACE_LITE")) midhook(0x7496c, 6, hFwd, t8);
                    if (!getenv("C2TRACE_LITE")) midhook(0x6fe32, 5, hFe32, t9);
                    if (!getenv("C2TRACE_LITE")) midhook(0x8af7, 5, hAf7, t10);
                    {
                        static const unsigned char g1[] = { 0x83, 0xec, 0x08, 0x53, 0x55 };
                        static const unsigned char g2[] = { 0x53, 0x56, 0x8b, 0xd9, 0x57 };
                        static const unsigned char g3[] = { 0x8b, 0x15, 0x24, 0x96, 0x7c, 0x10 };
                        if (!getenv("C2TRACE_LITE")) midhook(0x45670, 5, hGrow, g1);
                        if (!getenv("C2TRACE_LITE")) midhook(0x4527d, 5, hCut, g2);
                        if (!getenv("C2TRACE_LITE")) midhook(0x97cd, 6, hRestrict, g3);
                        {
                            static const unsigned char g4[] = { 0x8b, 0x54, 0x24, 0x10, 0x8b, 0x4f, 0x50 };
                            static const unsigned char g5[] = { 0x8b, 0x5c, 0x24, 0x2c, 0x8b, 0x74, 0x24, 0x20 };
                            static const unsigned char g6[] = { 0x83, 0xec, 0x18, 0x55, 0x56 };
                            if (!getenv("C2TRACE_LITE")) midhook(0x43d24, 7, hRegionAt, g4);
                            if (!getenv("C2TRACE_LITE")) midhook(0x43d0e, 8, hRegionSet, g5);
                            midhook(0x43bda, 5, hBulk, g6);
                        }
                    }
                }
            }
        }
    }
}

__declspec(dllexport) int __stdcall InvokeCompilerPass(void *a, void *b, void *c)
{
    if (!real)
        install();
    return realInvoke(a, b, c);
}

__declspec(dllexport) int __stdcall AbortCompilerPass(void *a)
{
    if (!real)
        install();
    return realAbort(a);
}
