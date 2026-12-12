/* icfs.c: searches over the /OPT:ICF candidate array that `python tools/icf/icfsim.py --dump FILE` writes
   (one line per COMDAT: raw size, relocations, object index, fold group, wanted survivor, name, object).
   Build: uv run python tools/icf/build.py   (VC6 CL of the toolchain into build/icf/icfs.exe; any C compiler works)

     icfs FILE base                       the survivors of the array as it is
     icfs FILE rand K N SEED              N trials of K random COMDATs inserted among the game objects: how often
                                          every wanted survivor comes out (the survivors' information content)
     icfs FILE ins1 MAXSIZE SHARD NSHARDS every single inserted COMDAT (position x key class), the full hits
     icfs FILE ins2 MAXSIZE PLO PHI QLO QHI   every pair of inserted COMDATs, the first before array element
                                          P in PLO..PHI, the second before Q in QLO..QHI (Q >= P), each with every
                                          key class up to MAXSIZE: the full hits (two removed functions at once)
     icfs FILE mod2 DSLO DSHI DRLO DRHI NAME...   every pair of the named functions with other keys
                                          (raw size + 16 * ds, relocations + dr), the full hits
     icfs FILE modk K N SEED MAXHITS DSLO DSHI DRLO DRHI NAME...   N random trials: K of the named functions get
                                          other keys at once (ranges as in mod2); stops after MAXHITS full hits
     icfs FILE scan1 DSLO DSHI DRLO DRHI [NAME=S,R...] NAME...  every single named function with every other key
                                          in the ranges (after the NAME=S,R keys are set): the groups right after
                                          it (mask, one digit per group)
     icfs FILE pads P K N SEED            K new COMDATs inserted before element P (stub functions of a source the
                                          image lacks, e.g. the TL's src/tl/d8_vesa.c), keys (16 a, r <= a), N random
                                          restarts of a hill climb: prints each better set, `hit` when every
                                          survivor is the wanted one
     icfs FILE anneal SPEC N SEED T0 T1 RESTARTS   simulated annealing over the keys and places of the knob functions
                                          SPEC names (format above anneal()): N steps per restart, temperature T0 -> T1;
                                          prints each new best state (`hit` when every survivor is the wanted one)

   The sort is VC6 LIBC's qsort.c (middle pivot, CUTOFF 8, shortsort by maximum selection) on the key
   (raw size, relocation count); the first member of a fold group in sorted order survives. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXN 8192
#define NG 256
typedef unsigned int u32;
static u32 K0[MAXN], KM[MAXN], K[MAXN];
static int GRP[MAXN], WANT[MAXN], ID[MAXN], OBJ[MAXN], N0, NGAME, ngrp, surv[NG];
static char NAME[MAXN][64];

static void vc6sort(int n) {
    int lostk[40], histk[40], sp = 0, lo = 0, hi = n - 1;
    if (n < 2) return;
    for (;;) {
        int size = hi - lo + 1;
        if (size <= 8) {
            int h = hi;
            while (h > lo) {
                int mx = lo, p, u; u32 t;
                for (p = lo + 1; p <= h; p++) if (K[p] > K[mx]) mx = p;
                t = K[mx]; K[mx] = K[h]; K[h] = t; u = ID[mx]; ID[mx] = ID[h]; ID[h] = u;
                h--;
            }
        } else {
            int mid = lo + size / 2, loguy, higuy, u; u32 t, pv;
            t = K[mid]; K[mid] = K[lo]; K[lo] = t; u = ID[mid]; ID[mid] = ID[lo]; ID[lo] = u;
            pv = K[lo]; loguy = lo; higuy = hi + 1;
            for (;;) {
                do loguy++; while (loguy <= hi && K[loguy] <= pv);
                do higuy--; while (higuy > lo && K[higuy] >= pv);
                if (higuy < loguy) break;
                t = K[loguy]; K[loguy] = K[higuy]; K[higuy] = t; u = ID[loguy]; ID[loguy] = ID[higuy]; ID[higuy] = u;
            }
            t = K[lo]; K[lo] = K[higuy]; K[higuy] = t; u = ID[lo]; ID[lo] = ID[higuy]; ID[higuy] = u;
            if (higuy - 1 - lo >= hi - loguy) {
                if (lo + 1 < higuy) { lostk[sp] = lo; histk[sp] = higuy - 1; sp++; }
                if (loguy < hi) { lo = loguy; continue; }
            } else {
                if (loguy < hi) { lostk[sp] = loguy; histk[sp] = hi; sp++; }
                if (lo + 1 < higuy) { hi = higuy - 1; continue; }
            }
        }
        if (--sp < 0) break;
        lo = lostk[sp]; hi = histk[sp];
    }
}

typedef struct { int pos; u32 key; } Ins;

/* the number of groups whose survivor is the wanted one, after the insertions (before element pos) */
static int eval(const Ins *ins, int ni) {
    int i, j, g, n = 0, s = 0;
    for (i = 0; i <= N0; i++) {
        for (j = 0; j < ni; j++) if (ins[j].pos == i) { K[n] = ins[j].key; ID[n] = -1; n++; }
        if (i < N0) { K[n] = KM[i]; ID[n] = i; n++; }
    }
    vc6sort(n);
    for (g = 0; g <= ngrp; g++) surv[g] = -1;
    for (i = 0; i < n; i++) { int e = ID[i]; if (e >= 0 && GRP[e] && surv[GRP[e]] < 0) surv[GRP[e]] = e; }
    for (g = 1; g <= ngrp; g++) if (surv[g] >= 0 && WANT[surv[g]]) s++;
    return s;
}

static u32 rs = 1;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int cmpu(const void *a, const void *b) { u32 x = *(const u32 *)a, y = *(const u32 *)b; return x < y ? -1 : x > y; }
static u32 CK[70000]; static int nck;

/* the keys a game function can have (raw size a multiple of 16), one per comparison class against the array's keys */
static void candkeys(int maxsize) {
    static u32 D[MAXN], cl[70000]; int nd = 0, i, j, s, r;
    memcpy(D, K0, N0 * sizeof(u32)); qsort(D, N0, sizeof(u32), cmpu);
    for (i = 0; i < N0; i++) if (!nd || D[nd - 1] != D[i]) D[nd++] = D[i];
    for (s = 16; s <= maxsize; s += 16) for (r = 0; r * 4 <= s && r <= 400; r++) {
        u32 k = ((u32)s << 16) | r, c; int lo = 0, hi = nd;
        while (lo < hi) { int m = (lo + hi) / 2; if (D[m] < k) lo = m + 1; else hi = m; }
        c = (lo < nd && D[lo] == k) ? 2 * lo + 1 : 2 * lo;
        for (j = 0; j < nck; j++) if (cl[j] == c) break;
        if (j == nck) { cl[nck] = c; CK[nck++] = k; }
    }
}

static int find(const char *name) {
    int i;
    for (i = 0; i < N0; i++) if (!strcmp(NAME[i], name) || (NAME[i][0] == '_' && !strcmp(NAME[i] + 1, name))) return i;
    fprintf(stderr, "no COMDAT %s\n", name); exit(1);
}


/* anneal: simulated annealing over the keys and places of named knob functions (removed code whose body is ours).
   SPEC lines:  NAME pool [move]   a DIR32 pool member: its key is (16 * ceil((8 d + 6 c) / 16) + 16 p, d + c) with
                                   d reads of a data array (one DIR32 each, ~8 bytes each), c REL32 calls (~6 bytes
                                   each) and p extra 16-byte units of non-relocating code; the pool's sum of d is
                                   kept (LINK's .reloc estimate counts every DIR32 of every loaded COMDAT)
                NAME fix [move]    a function with its DIR32 relocations fixed: key (size + 16 p, relocs + c)
                move: the function may take any place in its object (another place in its source file)
   The objective: 1000 per group with the wanted survivor, minus, per other group, the number of its members that
   sort before the wanted one; with `cost W` in SPEC, minus W per unit of distance from the start (a read moved,
   4 per call, a pad unit, 8 per new place). Moves: a few reads from one pool member to another, c +-1, p +-1, a new place. */
#define MAXKN 64
typedef struct { int e, pool, move, d, c, p, s0, r0, pos; } Knob;
static Knob KN[MAXKN], KB[MAXKN], K00[MAXKN]; static int nkn, ORD[MAXN], ORDB[MAXN], CMAX = 2, PMAX = 4, WCOST = 0;
static u32 knkey(const Knob *k) {
    if (k->pool) return ((u32)(((8 * k->d + 6 * k->c + 15) / 16 + k->p) * 16) << 16) | (u32)(k->d + k->c);
    return ((u32)(k->s0 + 16 * k->p) << 16) | (u32)(k->r0 + k->c);
}
static int score(int *nright) {
    int i, g, sc = 0, n = 0, before[NG], seen[NG];
    for (i = 0; i < nkn; i++) KM[KN[i].e] = knkey(&KN[i]);
    for (i = 0; i < N0; i++) { K[i] = KM[ORD[i]]; ID[i] = ORD[i]; }
    vc6sort(N0);
    for (g = 0; g <= ngrp; g++) { surv[g] = -1; before[g] = 0; seen[g] = 0; }
    for (i = 0; i < N0; i++) {
        int e = ID[i], gg = GRP[e];
        if (!gg) continue;
        if (surv[gg] < 0) surv[gg] = e;
        if (WANT[e]) seen[gg] = 1; else if (!seen[gg]) before[gg]++;
    }
    for (g = 1; g <= ngrp; g++) if (WANT[surv[g]]) { sc += 1000; n++; } else sc -= before[g];
    if (nright) *nright = n;
    if (WCOST) for (i = 0; i < nkn; i++)        /* the distance from the start: reads moved, calls, pads, places */
        sc -= WCOST * (abs(KN[i].d - K00[i].d) + 4 * KN[i].c + abs(KN[i].p - K00[i].p) + 8 * (KN[i].pos != KN[i].e));
    return sc;
}
static void place(int k, int to) {    /* move knob k's element to array place `to` (within its object) */
    int from = KN[k].pos, i, e = KN[k].e;
    if (to == from) return;
    if (to > from) for (i = from; i < to; i++) ORD[i] = ORD[i + 1];
    else for (i = from; i > to; i--) ORD[i] = ORD[i - 1];
    ORD[to] = e;
    for (i = 0; i < nkn; i++) { int lo = from < to ? from : to, hi = from < to ? to : from, j;
        for (j = lo; j <= hi; j++) if (ORD[j] == KN[i].e) KN[i].pos = j; }
}
static void showstate(const char *tag, int sc, int nr) {
    int i;
    printf("%s score=%d right=%d mask=", tag, sc, nr);
    for (i = 1; i <= ngrp; i++) putchar(surv[i] >= 0 && WANT[surv[i]] ? '1' : '0');
    for (i = 0; i < nkn; i++) {
        u32 k = knkey(&KN[i]); int nx = KN[i].pos + 1;
        printf(" | %s %u,%u d=%d c=%d p=%d", NAME[KN[i].e], k >> 16, k & 0xffff, KN[i].pool ? KN[i].d : 0, KN[i].c, KN[i].p);
        if (KN[i].move) printf(" before=%s", nx < N0 && OBJ[ORD[nx]] == OBJ[KN[i].e] ? NAME[ORD[nx]] : "END");
    }
    printf("\n"); fflush(stdout);
}
static void anneal(const char *spec, long iters, int seed, double t0, double t1, int restarts) {
    FILE *f = fopen(spec, "r"); char nm[256], kind[32], line[512]; int i, r, best = -1000000;
    if (!f) { fprintf(stderr, "no spec %s\n", spec); exit(1); }
    while (fgets(line, sizeof line, f)) {
        Knob *k = &KN[nkn]; int nf;
        if (line[0] == '#' || sscanf(line, "%255s %31s", nm, kind) < 2) continue;
        if (!strcmp(nm, "cmax")) { CMAX = atoi(kind); continue; }
        if (!strcmp(nm, "pmax")) { PMAX = atoi(kind); continue; }
        if (!strcmp(nm, "cost")) { WCOST = atoi(kind); continue; }
        memset(k, 0, sizeof *k); k->e = find(nm); k->pool = !strcmp(kind, "pool"); k->move = strstr(line, " move") != 0;
        k->s0 = K0[k->e] >> 16; k->r0 = K0[k->e] & 0xffff;
        if (k->pool) { k->d = k->r0; k->p = (k->s0 - ((8 * k->d + 15) / 16) * 16) / 16; if (k->p < 0) k->p = 0; }
        nf = nkn++; (void)nf;
    }
    fclose(f);
    rs = seed * 2654435761u + 1;
    for (r = 0; r < restarts; r++) {
        int cur, nr, it;
        for (i = 0; i < N0; i++) ORD[i] = i;
        for (i = 0; i < nkn; i++) { KN[i].pos = KN[i].e; if (KN[i].pool) KN[i].d = KN[i].r0; KN[i].c = 0;
            KN[i].p = KN[i].pool ? (KN[i].s0 - ((8 * KN[i].d + 15) / 16) * 16) / 16 : 0; if (KN[i].p < 0) KN[i].p = 0; }
        memcpy(K00, KN, sizeof(Knob) * nkn);
        cur = score(&nr);
        for (it = 0; it < iters; it++) {
            double t = t0 * pow(t1 / t0, (double)it / iters);
            int a = rnd() % nkn, m = rnd() % 4, ns, nr2, ok = 1;
            memcpy(KB, KN, sizeof(Knob) * nkn); memcpy(ORDB, ORD, sizeof(int) * N0);
            if (m == 0) {                           /* reads from pool member a to b */
                int b = rnd() % nkn, q = 1 + rnd() % 8;
                if (!KN[a].pool || !KN[b].pool || a == b || KN[a].d - q < 1) ok = 0;
                else { KN[a].d -= q; KN[b].d += q; }
            } else if (m == 1) {
                int c = KN[a].c + (rnd() & 1 ? 1 : -1); if (c < 0 || c > CMAX) ok = 0; else KN[a].c = c;
            } else if (m == 2) {
                int p = KN[a].p + (rnd() & 1 ? 1 : -1); if (p < 0 || p > PMAX) ok = 0; else KN[a].p = p;
            } else {
                int lo = KN[a].pos, hi = KN[a].pos, o = OBJ[KN[a].e];
                if (!KN[a].move) ok = 0;
                else {
                    while (lo > 0 && OBJ[ORD[lo - 1]] == o) lo--;
                    while (hi < N0 - 1 && OBJ[ORD[hi + 1]] == o) hi++;
                    place(a, lo + rnd() % (hi - lo + 1));
                }
            }
            if (!ok) continue;
            ns = score(&nr2);
            if (ns >= cur || exp((ns - cur) / t) * 4294967296.0 > rnd()) {
                cur = ns; nr = nr2;
                if (cur > best) { best = cur; showstate(nr == ngrp ? "hit" : "best", cur, nr); }
            } else { memcpy(KN, KB, sizeof(Knob) * nkn); memcpy(ORD, ORDB, sizeof(int) * N0); }
        }
        score(0);
        printf("restart %d end score=%d right=%d mask=", r, cur, nr);
        for (i = 1; i <= ngrp; i++) putchar(surv[i] >= 0 && WANT[surv[i]] ? '1' : '0');
        printf("\n"); fflush(stdout);
    }
}

int main(int argc, char **argv) {
    FILE *f = argc > 2 ? fopen(argv[1], "r") : 0; char obj[512], nm[256]; const char *mode; int s, r, o, g, w, i;
    if (!f) { fprintf(stderr, "usage: icfs FILE base|rand|ins1|mod2 ...\n"); return 1; }
    while (fscanf(f, "%d %d %d %d %d %255s %511[^\n]", &s, &r, &o, &g, &w, nm, obj) == 7) {
        K0[N0] = ((u32)s << 16) | r; GRP[N0] = g; OBJ[N0] = o; WANT[N0] = w; strncpy(NAME[N0], nm, 63);
        if (g > ngrp) ngrp = g;
        if (!strchr(obj, '(')) NGAME = N0 + 1;
        N0++;
    }
    memcpy(KM, K0, sizeof K0);
    mode = argv[2];
    if (!strcmp(mode, "base")) {
        printf("array=%d game=%d right=%d of %d\n", N0, NGAME, eval(0, 0), ngrp);
        for (g = 1; g <= ngrp; g++) printf("  group=%d survivor=%s %s\n", g, NAME[surv[g]], WANT[surv[g]] ? "wanted" : "differs");
    } else if (!strcmp(mode, "rand") && argc > 5) {
        int k = atoi(argv[3]), j; long n = atol(argv[4]), t, hist[NG] = {0}; Ins in[32];
        rs = atoi(argv[5]) * 2654435761u + 1;
        for (t = 0; t < n; t++) {
            for (j = 0; j < k && j < 32; j++) { in[j].pos = rnd() % (NGAME + 1); in[j].key = K0[rnd() % NGAME]; }
            hist[eval(in, k)]++;
        }
        for (i = 0; i <= ngrp; i++) printf("right=%d trials=%ld\n", i, hist[i]);
    } else if (!strcmp(mode, "ins1") && argc > 5) {
        int k = atoi(argv[4]), ns = atoi(argv[5]), p, c; long hist[NG] = {0}; Ins in;
        candkeys(atoi(argv[3]));
        for (p = 0; p <= NGAME; p++) {
            if (p % ns != k) continue;
            for (c = 0; c < nck; c++) {
                int sc; in.pos = p; in.key = CK[c]; sc = eval(&in, 1); hist[sc]++;
                if (sc == ngrp) printf("hit before=%s size=%u relocs=%u\n", p < N0 ? NAME[p] : "END", CK[c] >> 16, CK[c] & 0xffff);
            }
        }
        for (i = 0; i <= ngrp; i++) printf("right=%d trials=%ld\n", i, hist[i]);
    } else if (!strcmp(mode, "ins2") && argc > 7) {
        int plo = atoi(argv[4]), phi = atoi(argv[5]), qlo = atoi(argv[6]), qhi = atoi(argv[7]), p, q, a, b;
        long hist[NG] = {0}; Ins in[2];
        candkeys(atoi(argv[3]));
        if (phi > NGAME) phi = NGAME;
        if (qhi > NGAME) qhi = NGAME;
        printf("key classes=%d\n", nck);
        for (p = plo; p <= phi; p++) for (q = qlo > p ? qlo : p; q <= qhi; q++)
            for (a = 0; a < nck; a++) for (b = 0; b < nck; b++) {
                int sc;
                in[0].pos = p; in[0].key = CK[a]; in[1].pos = q; in[1].key = CK[b];
                sc = eval(in, 2); hist[sc]++;
                if (sc == ngrp) printf("hit before=%s size=%u relocs=%u ; before=%s size=%u relocs=%u\n",
                                       p < N0 ? NAME[p] : "END", CK[a] >> 16, CK[a] & 0xffff,
                                       q < N0 ? NAME[q] : "END", CK[b] >> 16, CK[b] & 0xffff);
            }
        for (i = 0; i <= ngrp; i++) printf("right=%d trials=%ld\n", i, hist[i]);
    } else if (!strcmp(mode, "mod2") && argc > 8) {
        int dsl = atoi(argv[3]), dsh = atoi(argv[4]), drl = atoi(argv[5]), drh = atoi(argv[6]), np = argc - 7, a, b, x, y;
        static u32 C[128][512]; static int nc[128], P[128]; long hist[NG] = {0};
        if (np > 128) np = 128;
        for (a = 0; a < np; a++) {
            int ds, dr, s0, r0; P[a] = find(argv[7 + a]); s0 = K0[P[a]] >> 16; r0 = K0[P[a]] & 0xffff;
            for (ds = dsl; ds <= dsh; ds++) for (dr = drl; dr <= drh; dr++) {
                int s2 = s0 + 16 * ds, r2 = r0 + dr;
                if (s2 < 16 || r2 < 0 || r2 * 5 > s2 || nc[a] >= 512 || (ds == 0 && dr == 0)) continue;
                C[a][nc[a]++] = ((u32)s2 << 16) | r2;
            }
        }
        for (a = 0; a < np; a++) for (b = a + 1; b < np; b++) {
            for (x = 0; x < nc[a]; x++) {
                KM[P[a]] = C[a][x];
                for (y = 0; y < nc[b]; y++) {
                    int sc; KM[P[b]] = C[b][y]; sc = eval(0, 0); hist[sc]++;
                    if (sc == ngrp) printf("hit %s %u,%u -> %u,%u ; %s %u,%u -> %u,%u\n", NAME[P[a]], K0[P[a]] >> 16, K0[P[a]] & 0xffff,
                                           C[a][x] >> 16, C[a][x] & 0xffff, NAME[P[b]], K0[P[b]] >> 16, K0[P[b]] & 0xffff, C[b][y] >> 16, C[b][y] & 0xffff);
                }
            }
            KM[P[a]] = K0[P[a]]; KM[P[b]] = K0[P[b]];
        }
        for (i = 0; i <= ngrp; i++) printf("right=%d trials=%ld\n", i, hist[i]);
    } else if (!strcmp(mode, "modk") && argc > 11) {
        int k = atoi(argv[3]), maxhits = atoi(argv[6]), dsl = atoi(argv[7]), dsh = atoi(argv[8]), drl = atoi(argv[9]), drh = atoi(argv[10]);
        int np = argc - 11, a, j, hits = 0; long n = atol(argv[4]), t, hist[NG] = {0}; static int P[128];
        rs = atoi(argv[5]) * 2654435761u + 1;
        if (np > 128) np = 128;
        if (k > np) k = np;
        if (k > 16) k = 16;
        for (a = 0; a < np; a++) P[a] = find(argv[11 + a]);
        for (t = 0; t < n && hits < maxhits; t++) {
            int ch[16], sc;
            for (j = 0; j < k; j++) {
                int s2, r2, d;
                do { ch[j] = rnd() % np; for (d = 0; d < j; d++) if (ch[d] == ch[j]) break; } while (d < j);
                do {
                    s2 = (int)(K0[P[ch[j]]] >> 16) + 16 * (dsl + (int)(rnd() % (dsh - dsl + 1)));
                    r2 = (int)(K0[P[ch[j]]] & 0xffff) + drl + (int)(rnd() % (drh - drl + 1));
                } while (s2 < 16 || r2 < 0 || r2 * 5 > s2);
                KM[P[ch[j]]] = ((u32)s2 << 16) | r2;
            }
            sc = eval(0, 0); hist[sc]++;
            if (sc == ngrp) {
                hits++; printf("hit");
                for (j = 0; j < k; j++) if (KM[P[ch[j]]] != K0[P[ch[j]]])
                    printf(" %s %u,%u -> %u,%u ;", NAME[P[ch[j]]], K0[P[ch[j]]] >> 16, K0[P[ch[j]]] & 0xffff, KM[P[ch[j]]] >> 16, KM[P[ch[j]]] & 0xffff);
                printf("\n");
            }
            for (j = 0; j < k; j++) KM[P[ch[j]]] = K0[P[ch[j]]];
        }
        for (i = 0; i <= ngrp; i++) printf("right=%d trials=%ld\n", i, hist[i]);
    } else if (!strcmp(mode, "scan1") && argc > 7) {
        int dsl = atoi(argv[3]), dsh = atoi(argv[4]), drl = atoi(argv[5]), drh = atoi(argv[6]), np = argc - 7, a, ds, dr;
        for (a = 0; a < np; a++) {      /* NAME=S,R: a fixed key first (the base of the scan) */
            char *eq = strchr(argv[7 + a], '=');
            if (eq) { int p; *eq = 0; p = find(argv[7 + a]); K0[p] = KM[p] = ((u32)atoi(eq + 1) << 16) | atoi(strchr(eq + 1, ',') + 1); }
        }
        printf("base right=%d\n", eval(0, 0));
        for (a = 0; a < np; a++) {
            int p, s0, r0;
            p = find(argv[7 + a]); s0 = K0[p] >> 16; r0 = K0[p] & 0xffff;
            for (ds = dsl; ds <= dsh; ds++) for (dr = drl; dr <= drh; dr++) {
                int s2 = s0 + 16 * ds, r2 = r0 + dr, sc;
                if (s2 < 16 || r2 < 0 || r2 * 5 > s2 || (!ds && !dr)) continue;
                KM[p] = ((u32)s2 << 16) | r2;
                sc = eval(0, 0);
                printf("%s %d,%d -> %d,%d right=%d mask=", NAME[p], s0, r0, s2, r2, sc);
                for (g = 1; g <= ngrp; g++) putchar(surv[g] >= 0 && WANT[surv[g]] ? '1' : '0');
                putchar('\n');
            }
            KM[p] = K0[p];
        }
    } else if (!strcmp(mode, "pads") && argc > 6) {
        /* K pads inserted before element P (in order), keys (16*a, r): random restarts + hill climb */
        int P = atoi(argv[3]), k = atoi(argv[4]), j, best = -1, sc, it, rr; long n = atol(argv[5]); Ins in[16], bin[16];
        rs = atoi(argv[6]) * 2654435761u + 1;
        if (k > 16) k = 16;
        for (rr = 0; rr < n; rr++) {
            int cur;
            for (j = 0; j < k; j++) { int a = 1 + rnd() % 24; in[j].pos = P; in[j].key = ((u32)(16 * a) << 16) | (rnd() % (a + 1)); }
            cur = eval(in, k);
            for (it = 0; it < 4000; it++) {
                Ins sv = in[j = rnd() % k]; int a = 1 + rnd() % 24;
                in[j].key = ((u32)(16 * a) << 16) | (rnd() % (a + 1));
                sc = eval(in, k);
                if (sc >= cur) cur = sc; else in[j] = sv;
                if (cur == ngrp) break;
            }
            if (cur > best || cur == ngrp) {
                best = cur; memcpy(bin, in, sizeof in);
                printf("%s right=%d of %d:", cur == ngrp ? "hit" : "best", cur, ngrp);
                for (j = 0; j < k; j++) printf(" %u,%u", in[j].key >> 16, in[j].key & 0xffff);
                printf("\n"); fflush(stdout);
                if (cur == ngrp) break;
            }
        }
    } else if (!strcmp(mode, "anneal") && argc > 8) {
        anneal(argv[3], atol(argv[4]), atoi(argv[5]), atof(argv[6]), atof(argv[7]), atoi(argv[8]));
    } else { fprintf(stderr, "bad mode or arguments (see the head of icfs.c)\n"); return 1; }
    return 0;
}
