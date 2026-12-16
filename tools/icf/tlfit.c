/* tlfit.c: the TL's /OPT:ICF fit with minimal removed functions (round 28, notes/tl-layout-deferred.md).
   Searches K inserted COMDATs that /OPT:REF removes (they sort, fold into nothing): positions at the ends of the
   game objects (anywhere inside them with `mid`), keys (16 a, r), a <= AMAX. Objective: the groups whose first
   member in VC6 qsort order is a wanted one (1000 each), minus per wrong group the members sorted before its
   wanted one. FILE is `tlfit.py dump`'s array (size nrel obj group want discarded name object), groups with
   icfsim's transitive folds; the subarrays without a group key are left unsorted (same survivors, faster).
   Build: gcc -O2 -o build/icf/tlfit.exe tools/icf/tlfit.c -lm (any C compiler)

     tlfit FILE base [mid]                          the survivors as they are
     tlfit FILE sa K ITERS SEED T0 T1 RESTARTS [mid]    simulated annealing, prints each better state (pi a r)
     tlfit FILE ils K SEED ROUNDS INNER [init STATE] [mid]   iterated local search from STATE (lines: pi a r)
     tlfit FILE cd K SEED ROUNDS [init STATE]       coordinate descent (each insert over every place and key)
     tlfit FILE add STATE [mid]                     every single extra insert on top of STATE (SHARD / NSHARD)
     tlfit FILE mov STATE MINR [mid]                every single move / other key of one insert of STATE (SHARD /
                                                    NSHARD, J0 / J1 the inserts): prints `j pi a r right mask` when
                                                    right >= MINR (round 91: on an array with only some groups kept,
                                                    the moves that make those right, 30000 sorts a second)
     tlfit FILE nbh STATE MINR [mid]                STATE's whole neighbourhood under the hard groups (round 92): every single
                                                    extra insert (j = -1) and every move / other key of one insert (J0 / J1,
                                                    SHARD / NSHARD) that keeps the HARDG groups right, `j pi a r right mask`
                                                    when right >= MINR; PLO / PHI: only the places pi in [PLO, PHI),
                                                    KEEPKEY=1: only the insert's own key (another place for a function
                                                    whose place costs a neighbour its bytes in the build)
     tlfit FILE csa STATE ITERS SEED T0 T1 [mid]    annealing from STATE under hard groups (round 91): HARDG="lo-hi,.."
                                                    must stay right (checked first on a sort pruned to their keys),
                                                    the rest is scored; moves: key, place, both, two places, add two,
                                                    drop two (KMAX inserts at most); OUT=FILE takes each better state
   FORB="a:b,.." (array elements, 0-based): a and b must not both survive (a's group counts as wrong): two fold
   groups whose members alternate in one object and differ only in a relocation's target, e.g. jmemnobs's
   jpeg_get_small / jpeg_free_small / jpeg_get_large / jpeg_free_large (FORB=6656:6655 on round 91's array).
   BW="g:w,.." a wrong group g costs w (not 1) per member sorted before its wanted one: a slope for a large group.
   FORBID="lo-hi,.." charges 100000 per insert at such a place (pi), e.g. a unit's declaration-set casualties.
   FIT2=FILE2 scores the sum over two arrays (e.g. the drafts at their room, tl_room); LOGW=W the log-rank penalty.
   pi indexes the allowed places (`mid`: every game element; else the object ends). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAXN 8192
#define NG 256
#define MAXK 64
typedef unsigned int u32;
static u32 K0[MAXN], K[MAXN], KA[MAXN], KB2[MAXN]; static int TWO;
static int GRP[MAXN], WANT[MAXN], ID[MAXN], OBJ[MAXN], N0, NGAME, ngrp, surv[NG];
static char NAME[MAXN][96], ONAME[MAXN][64];
static int POS[MAXN], NPOS;      /* allowed insert positions (array index the insert goes before) */

static int LOGW = 0;
static int NFB, FBLO[32], FBHI[32];      /* FORBID="lo-hi,..": places (pi with `mid`) a fit must not use (a unit's declaration-set casualties) */
static int GW[NG + 1], BW[NG + 1];   /* BW="g:w,.." (round 92): a wrong group g costs w per member sorted before its wanted one (1 otherwise) */
/* POSF=FILE (one image address per array element, the place it would have), COSTW=W: a wrong group costs W per KB
   between its survivor's place and the wanted one's (the bytes the wrong survivor shifts); MINR=N: 50000 per group
   right below N */
static unsigned POSA[MAXN]; static int WE[NG + 1], COSTW, MINR;             /* GW="g:w,..": a bonus w for group g right (e.g. a group whose wrong survivor shifts most bytes) */
static u32 GKF[NG * 4], GKH[NG * 4], *GK = GKF; static int ngk, ngkf, ngkh, HARD[NG + 1], NHARD;      /* the keys of group members, sorted */
static int anykey(u32 a, u32 b) {             /* a group key in [a, b]? */
    int lo = 0, hi = ngk;
    while (lo < hi) { int m = (lo + hi) / 2; if (GK[m] < a) lo = m + 1; else hi = m; }
    return lo < ngk && GK[lo] <= b;
}
/* VC6 qsort, but a subarray whose key range (known from the pivots above it) holds no group key is left unsorted */
static void vc6sort(int n) {
    int lostk[64], histk[64], sp = 0, lo = 0, hi = n - 1; u32 kl[64], kh[64], klo = 0, khi = 0xffffffffu;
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
            {   /* left [lo, higuy-1] keys in [klo, pv]; right [loguy, hi] keys in [pv, khi] */
                int L = lo + 1 < higuy && anykey(klo, pv), R = loguy < hi && anykey(pv, khi);
                if (higuy - 1 - lo >= hi - loguy) {
                    if (L) { lostk[sp] = lo; histk[sp] = higuy - 1; kl[sp] = klo; kh[sp] = pv; sp++; }
                    if (R) { lo = loguy; klo = pv; continue; }
                } else {
                    if (R) { lostk[sp] = loguy; histk[sp] = hi; kl[sp] = pv; kh[sp] = khi; sp++; }
                    if (L) { hi = higuy - 1; khi = pv; continue; }
                }
            }
        }
        if (--sp < 0) break;
        lo = lostk[sp]; hi = histk[sp]; klo = kl[sp]; khi = kh[sp];
    }
}

static int NFP, FPA[16], FPB[16];   /* FORB="a:b,..": array elements that must not both survive (group of a counts wrong) */
static int hardok(const char *mask) { int g; for (g = 1; g <= ngrp; g++) if (HARD[g] && mask[g - 1] != '1') return 0; return 1; }
typedef struct { int pi; int a, r; } Ins;   /* position index into POS, key (16a, r) */
static int nins; static Ins IN[MAXK];
static int cmpins(const void *x, const void *y) { return ((const Ins *)x)->pi - ((const Ins *)y)->pi; }

static int eval1(int *nright, char *mask) {
    static Ins S[MAXK]; int i, j = 0, n = 0, g, sc = 0, nr = 0, before[NG], seen[NG];
    memcpy(S, IN, sizeof(Ins) * nins);
    /* stable order by position (list order within one position: insertion sort keeps it) */
    for (i = 1; i < nins; i++) { Ins t = S[i]; int k = i - 1; while (k >= 0 && S[k].pi > t.pi) { S[k + 1] = S[k]; k--; } S[k + 1] = t; }
    for (i = 0; i <= N0; i++) {
        while (j < nins && POS[S[j].pi] == i) { K[n] = ((u32)(16 * S[j].a) << 16) | S[j].r; ID[n] = -1; n++; j++; }
        if (i < N0) { K[n] = K0[i]; ID[n] = i; n++; }
    }
    vc6sort(n);
    for (g = 0; g <= ngrp; g++) { surv[g] = -1; before[g] = 0; seen[g] = 0; }
    for (i = 0; i < n; i++) {
        int e = ID[i], gg; if (e < 0) continue; gg = GRP[e]; if (!gg) continue;
        if (surv[gg] < 0) surv[gg] = e;
        if (WANT[e]) seen[gg] = 1; else if (!seen[gg]) before[gg]++;
    }
    for (g = 1; g <= ngrp; g++) {
        int ok = surv[g] >= 0 && WANT[surv[g]];
        { int q; for (q = 0; q < NFP; q++) if (GRP[FPA[q]] == g && surv[g] == FPA[q] && surv[GRP[FPB[q]]] == FPB[q]) ok = 0; }
        if (!ok && COSTW && surv[g] >= 0 && WE[g]) { int d = (int)POSA[surv[g]] - (int)POSA[WE[g] - 1]; sc -= (int)((double)COSTW * (d < 0 ? -d : d) / 1024.0); }
        if (ok) { sc += 1000 + GW[g]; nr++; } else sc -= LOGW ? (int)(LOGW * log2(1.0 + before[g])) : before[g] * (BW[g] ? BW[g] : 1);
        if (mask) mask[g - 1] = ok ? '1' : '0';
    }
    if (mask) mask[ngrp] = 0;
    for (i = 0; i < nins; i++) for (j = 0; j < NFB; j++) if (IN[i].pi >= FBLO[j] && IN[i].pi <= FBHI[j]) sc -= 100000;
    if (MINR && nr < MINR) sc -= 50000 * (MINR - nr);
    if (nright) *nright = nr;
    return sc;
}

static int eval(int *nright, char *mask) {
    int a, b, na, nb; char m2[NG + 1];
    if (!TWO) return eval1(nright, mask);
    memcpy(K0, KB2, sizeof(u32) * N0); b = eval1(&nb, m2);
    memcpy(K0, KA, sizeof(u32) * N0); a = eval1(&na, mask);
    if (nright) *nright = na < nb ? na : nb;
    return a + b;
}
/* HARDG="lo-hi,..": the groups a search keeps right; HARDOK() runs the sort pruned to their keys only */
static void hardsetup(void) {
    const char *q = getenv("HARDG"); int nn, a2, b2, g, i;
    while (q && sscanf(q, "%d-%d%n", &a2, &b2, &nn) == 2) { for (g = a2; g <= b2; g++) HARD[g] = 1; q += nn; if (*q == ',') q++; }
    for (i = 0; i < N0; i++) if (GRP[i] && HARD[GRP[i]]) { int j2; for (j2 = 0; j2 < ngkh; j2++) if (GKH[j2] == K0[i]) break; if (j2 == ngkh) GKH[ngkh++] = K0[i]; }
    for (a2 = 0; a2 < ngkh; a2++) for (b2 = a2 + 1; b2 < ngkh; b2++) if (GKH[b2] < GKH[a2]) { u32 t = GKH[a2]; GKH[a2] = GKH[b2]; GKH[b2] = t; }
    for (g = 1; g <= ngrp; g++) NHARD += HARD[g];
    ngkf = ngk;
}
#define HARDOK() (GK = GKH, ngk = ngkh, eval(0, mask), GK = GKF, ngk = ngkf, hardok(mask))
static u32 rs = 1;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int AMAX = 24, RMAXF = 6;
static int rmax(int a) { int m = 16 * a / RMAXF; return m > 40 ? 40 : m; }
static void randkey(Ins *x) { x->a = 1 + rnd() % AMAX; x->r = rnd() % (rmax(x->a) + 1); }

static void show(const char *tag, int sc, int nr) {
    char mask[NG + 1]; int i; static Ins S[MAXK];
    eval(0, mask);
    memcpy(S, IN, sizeof(Ins) * nins); qsort(S, nins, sizeof(Ins), cmpins);
    printf("%s score=%d right=%d/%d mask=%s\n", tag, sc, nr, ngrp, mask);
    for (i = 0; i < nins; i++) {
        int p = POS[S[i].pi];
        printf("   pi=%d key=%d,%d before=%s (%s) after=%s\n", S[i].pi, 16 * S[i].a, S[i].r, p < N0 ? NAME[p] : "END",
               p < N0 ? ONAME[p] : "-", p > 0 ? NAME[p - 1] : "START");
    }
    fflush(stdout);
}

int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); char nm[512], obj[512]; int s, r, o, g, w, dsc, i;
    const char *mode = argv[2]; int mid = 0;
    while (fscanf(f, "%d %d %d %d %d %d %511s %511[^\n]", &s, &r, &o, &g, &w, &dsc, nm, obj) == 8) {
        K0[N0] = ((u32)s << 16) | r; GRP[N0] = g; OBJ[N0] = o; WANT[N0] = w; strncpy(NAME[N0], nm, 95); strncpy(ONAME[N0], obj, 63);
        if (g > ngrp) ngrp = g;
        if (!strchr(obj, '(')) NGAME = N0 + 1;
        N0++;
    }
    for (i = 3; i < argc; i++) if (!strcmp(argv[i], "mid")) mid = 1;
    for (i = 0; i < N0; i++) if (WANT[i] && GRP[i] && !WE[GRP[i]]) WE[GRP[i]] = i + 1;
    if (getenv("POSF")) { FILE *f3 = fopen(getenv("POSF"), "r"); int n3 = 0; while (n3 < N0 && fscanf(f3, "%u", &POSA[n3]) == 1) n3++; fclose(f3); }
    if (getenv("COSTW")) COSTW = atoi(getenv("COSTW"));
    if (getenv("FORBID")) { const char *q = getenv("FORBID"); int a2, b2, nn; while (NFB < 32 && sscanf(q, "%d-%d%n", &a2, &b2, &nn) == 2) { FBLO[NFB] = a2; FBHI[NFB++] = b2; q += nn; if (*q == ',') q++; } }
    if (getenv("MINR")) MINR = atoi(getenv("MINR"));
    if (getenv("FORB")) { const char *q = getenv("FORB"); int a2, b2, nn; while (NFP < 16 && sscanf(q, "%d:%d%n", &a2, &b2, &nn) == 2) { FPA[NFP] = a2; FPB[NFP++] = b2; q += nn; if (*q == ',') q++; } }
    if (getenv("BW")) { const char *q = getenv("BW"); int gg, ww, nn; while (sscanf(q, "%d:%d%n", &gg, &ww, &nn) == 2) { if (gg > 0 && gg <= NG) BW[gg] = ww; q += nn; if (*q == ',') q++; } }
    if (getenv("GW")) { const char *q = getenv("GW"); int gg, ww, nn; while (sscanf(q, "%d:%d%n", &gg, &ww, &nn) == 2) { if (gg > 0 && gg <= NG) GW[gg] = ww; q += nn; if (*q == ',') q++; } }
    memcpy(KA, K0, sizeof(u32) * N0);
    for (i = 0; i < N0; i++) if (GRP[i]) { int j2; for (j2 = 0; j2 < ngk; j2++) if (GK[j2] == K0[i]) break; if (j2 == ngk) GK[ngk++] = K0[i]; }
    { int a2, b2; for (a2 = 0; a2 < ngk; a2++) for (b2 = a2 + 1; b2 < ngk; b2++) if (GK[b2] < GK[a2]) { u32 t = GK[a2]; GK[a2] = GK[b2]; GK[b2] = t; } }
    if (getenv("FIT2")) { FILE *f2 = fopen(getenv("FIT2"), "r"); int n2 = 0;
        while (fscanf(f2, "%d %d %d %d %d %d %511s %511[^\n]", &s, &r, &o, &g, &w, &dsc, nm, obj) == 8) KB2[n2++] = ((u32)s << 16) | r;
        fclose(f2); TWO = 1; }
    for (i = 1; i <= NGAME; i++) if (mid || i == NGAME || OBJ[i] != OBJ[i - 1]) POS[NPOS++] = i;
    if (!strcmp(mode, "base")) {
        int nr, sc = eval(&nr, 0); show("base", sc, nr); return 0;
    }

    if (!strcmp(mode, "cd")) {   /* cd K SEED ROUNDS [init FILE]: coordinate descent, each insert re-placed over all (pos, key) */
        int k = atoi(argv[3]), seed = atoi(argv[4]), rounds = atoi(argv[5]), rd, j, nr, cur, best;
        rs = seed * 2654435761u + 7; nins = k;
        for (i = 0; i < k; i++) { IN[i].pi = rnd() % NPOS; randkey(&IN[i]); }
        for (i = 6; i + 1 < argc; i++) if (!strcmp(argv[i], "init")) {     /* lines: pi a r */
            FILE *g2 = fopen(argv[i + 1], "r"); int n2 = 0;
            while (n2 < k && fscanf(g2, "%d %d %d", &IN[n2].pi, &IN[n2].a, &IN[n2].r) == 3) n2++;
            fclose(g2);
        }
        cur = eval(&nr, 0); best = cur; show("start", cur, nr);
        for (rd = 0; rd < rounds; rd++) {
            int improved = 0;
            for (j = 0; j < k; j++) {
                Ins sv = IN[j], bi = sv; int bs = -1 << 30, nb = 0, p, a, r2;
                for (p = 0; p < NPOS; p++) for (a = 1; a <= AMAX; a++) for (r2 = 0; r2 <= rmax(a); r2++) {
                    int sc;
                    IN[j].pi = p; IN[j].a = a; IN[j].r = r2;
                    sc = eval(0, 0);
                    if (sc > bs) { bs = sc; bi = IN[j]; nb = 1; }
                    else if (sc == bs && rnd() % ++nb == 0) bi = IN[j];
                }
                IN[j] = bs >= cur ? bi : sv;
                if (bs > cur) improved = 1;
                if (bs >= cur) cur = bs;
                eval(&nr, 0);
                if (cur > best) { best = cur; show(nr == ngrp ? "hit" : "best", cur, nr); if (nr == ngrp) return 0; }
            }
            printf("round %d score=%d right=%d\n", rd, cur, nr); fflush(stdout);
            if (!improved) { int q = rnd() % k; IN[q].pi = rnd() % NPOS; randkey(&IN[q]); cur = eval(&nr, 0); printf("kick\n"); }
        }
        return 0;
    }

    if (!strcmp(mode, "add")) {   /* add STATE [mid]: every single extra insert on top of STATE (lines pi a r) */
        FILE *g2 = fopen(argv[3], "r"); int p, a, r2, nr, sc, best = -1 << 30, hist[NG + 1] = {0};
        nins = 0;
        while (fscanf(g2, "%d %d %d", &IN[nins].pi, &IN[nins].a, &IN[nins].r) == 3) nins++;
        fclose(g2);
        sc = eval(&nr, 0); show("state", sc, nr);
        nins++;
        int sh = getenv("SHARD") ? atoi(getenv("SHARD")) : 0, nsh = getenv("NSHARD") ? atoi(getenv("NSHARD")) : 1;
        for (p = 0; p < NPOS; p++) if (p % nsh == sh) for (a = 1; a <= AMAX; a++) for (r2 = 0; r2 <= rmax(a); r2++) {
            IN[nins - 1].pi = p; IN[nins - 1].a = a; IN[nins - 1].r = r2;
            sc = eval(&nr, 0); hist[nr]++;
            if (sc > best || nr == ngrp) { best = sc > best ? sc : best; show(nr == ngrp ? "hit" : "best", sc, nr); }
        }
        for (i = 0; i <= ngrp; i++) if (hist[i]) printf("right=%d n=%d\n", i, hist[i]);
        return 0;
    }


    if (!strcmp(mode, "nbh")) {   /* nbh STATE MINR [mid]: STATE's whole neighbourhood (every single extra insert, j = -1, and every move /
                                     other key of one insert) with the HARDG groups right (pruned sort first); prints `j pi a r right mask`
                                     when right >= MINR */
        FILE *g2 = fopen(argv[3], "r"); int p, a, r2, nr, j, minr = atoi(argv[4]), k0; char mask[NG + 1]; long nh = 0;
        nins = 0;
        while (fscanf(g2, "%d %d %d", &IN[nins].pi, &IN[nins].a, &IN[nins].r) == 3) nins++;
        fclose(g2); hardsetup(); k0 = nins;
        int sh = getenv("SHARD") ? atoi(getenv("SHARD")) : 0, nsh = getenv("NSHARD") ? atoi(getenv("NSHARD")) : 1;
        int j0 = getenv("J0") ? atoi(getenv("J0")) : -1, j1 = getenv("J1") ? atoi(getenv("J1")) : k0;
        int plo = getenv("PLO") ? atoi(getenv("PLO")) : 0, phi = getenv("PHI") ? atoi(getenv("PHI")) : NPOS, keepkey = getenv("KEEPKEY") != 0;
        for (j = j0; j < j1; j++) { int jj = j < 0 ? k0 : j; Ins sv = IN[jj]; nins = j < 0 ? k0 + 1 : k0;
            for (p = plo; p < phi; p++) if (p % nsh == sh) for (a = 1; a <= AMAX; a++) for (r2 = 0; r2 <= rmax(a); r2++) {
                if (keepkey && (a != sv.a || r2 != sv.r)) continue;
                IN[jj].pi = p; IN[jj].a = a; IN[jj].r = r2;
                if (!HARDOK()) continue;
                nh++; eval(&nr, mask);
                if (nr >= minr) printf("%d %d %d %d %d %s\n", j, p, a, r2, nr, mask);
            }
            IN[jj] = sv; nins = k0; printf("# j=%d done, hard ok so far %ld\n", j, nh); fflush(stdout);
        }
        return 0;
    }
    if (!strcmp(mode, "mov")) {   /* mov STATE MINR [mid]: every single move/rekey of one insert of STATE; prints those with right >= MINR */
        FILE *g2 = fopen(argv[3], "r"); int p, a, r2, nr, sc, j, minr = atoi(argv[4]); char mask[NG + 1];
        nins = 0;
        while (fscanf(g2, "%d %d %d", &IN[nins].pi, &IN[nins].a, &IN[nins].r) == 3) nins++;
        fclose(g2);
        int sh = getenv("SHARD") ? atoi(getenv("SHARD")) : 0, nsh = getenv("NSHARD") ? atoi(getenv("NSHARD")) : 1;
        int j0 = getenv("J0") ? atoi(getenv("J0")) : 0, j1 = getenv("J1") ? atoi(getenv("J1")) : nins;
        for (j = j0; j < j1; j++) { Ins sv = IN[j];
            for (p = 0; p < NPOS; p++) if (p % nsh == sh) for (a = 1; a <= AMAX; a++) for (r2 = 0; r2 <= rmax(a); r2++) {
                IN[j].pi = p; IN[j].a = a; IN[j].r = r2;
                sc = eval(&nr, 0);
                if (nr >= minr) { eval(&nr, mask); printf("%d %d %d %d %d %s\n", j, p, a, r2, nr, mask); }
            }
            IN[j] = sv; fflush(stdout);
        }
        return 0;
    }

    if (!strcmp(mode, "csa")) {   /* csa STATE ITERS SEED T0 T1 [mid]: annealing under the hard groups (HARDG="lo-hi,..": must stay right) */
        FILE *g2 = fopen(argv[3], "r"); long iters = atol(argv[4]), it; int seed = atoi(argv[5]); double t0 = atof(argv[6]), t1 = atof(argv[7]);
        int nr, cur, best, g, a2, b2; char mask[NG + 1]; static Ins BEST[MAXK]; int nbest; long nacc = 0, nhard = 0;
        int kmax = getenv("KMAX") ? atoi(getenv("KMAX")) : 40;
        nins = 0;
        while (fscanf(g2, "%d %d %d", &IN[nins].pi, &IN[nins].a, &IN[nins].r) == 3) nins++;
        fclose(g2);
        hardsetup(); (void)a2; (void)b2; (void)g;
        rs = seed * 2654435761u + 7;
        cur = eval(&nr, mask); if (!hardok(mask)) { printf("start state breaks the hard groups: %s\n", mask); return 1; }
        best = cur; memcpy(BEST, IN, sizeof(Ins) * nins); nbest = nins; show("start", cur, nr);
        for (it = 0; it < iters; it++) {
            double t = t0 * pow(t1 / t0, (double)it / iters);
            static Ins SV[MAXK]; int svn = nins, m = rnd() % 10, a = rnd() % nins, b = rnd() % nins, ns, nr2;
            memcpy(SV, IN, sizeof(Ins) * nins);
            if (m == 0) randkey(&IN[a]);
            else if (m == 1) { IN[a].a += rnd() & 1 ? 1 : -1; if (IN[a].a < 1 || IN[a].a > AMAX) { IN[a] = SV[a]; continue; } if (IN[a].r > rmax(IN[a].a)) IN[a].r = rmax(IN[a].a); }
            else if (m == 2) { IN[a].r += rnd() & 1 ? 1 : -1; if (IN[a].r < 0 || IN[a].r > rmax(IN[a].a)) { IN[a] = SV[a]; continue; } }
            else if (m == 3) IN[a].pi = rnd() % NPOS;
            else if (m == 4) { int d = (int)(rnd() % 41) - 20; IN[a].pi += d; if (IN[a].pi < 0 || IN[a].pi >= NPOS) { IN[a] = SV[a]; continue; } }
            else if (m == 5) { IN[a].pi = rnd() % NPOS; randkey(&IN[a]); }
            else if (m == 6) { IN[a].pi = rnd() % NPOS; IN[b].pi = rnd() % NPOS; }
            else if (m == 7) { if (nins + 2 > kmax) continue; IN[nins].pi = rnd() % NPOS; randkey(&IN[nins]); nins++; IN[nins].pi = rnd() % NPOS; randkey(&IN[nins]); nins++; }
            else if (m == 8) { if (nins < 3 || a == b) continue; if (a < b) { int t2 = a; a = b; b = t2; } IN[a] = IN[--nins]; IN[b] = IN[--nins]; }
            else { int d = (int)(rnd() % 7) - 3; IN[a].pi += d; if (IN[a].pi < 0 || IN[a].pi >= NPOS) { IN[a] = SV[a]; continue; } }
            if (!HARDOK()) { nhard++; nins = svn; memcpy(IN, SV, sizeof(Ins) * svn); continue; }
            ns = eval(&nr2, 0);
            if (ns >= cur || exp((ns - cur) / t) * 4294967296.0 > rnd()) {
                cur = ns; nr = nr2; nacc++;
                if (cur > best) { best = cur; memcpy(BEST, IN, sizeof(Ins) * nins); nbest = nins;
                    printf("best score=%d right=%d/%d it=%ld k=%d\n", cur, nr, ngrp, it, nins);
                    { FILE *o = fopen(getenv("OUT") ? getenv("OUT") : "csa_best.txt", "w"); int q; for (q = 0; q < nins; q++) fprintf(o, "%d %d %d\n", IN[q].pi, IN[q].a, IN[q].r); fprintf(o, "# score=%d right=%d\n", cur, nr); fclose(o); }
                    fflush(stdout); if (nr == ngrp) { show("hit", cur, nr); return 0; } }
            } else { nins = svn; memcpy(IN, SV, sizeof(Ins) * svn); }
            if (it % 200000 == 0) { printf("it %ld cur=%d best=%d acc=%ld hardrej=%ld T=%.1f k=%d\n", it, cur, best, nacc, nhard, t, nins); fflush(stdout); }
        }
        return 0;
    }
    if (!strcmp(mode, "ils")) {   /* ils K SEED ROUNDS INNER [init FILE]: iterated local search */
        int k = atoi(argv[3]), seed = atoi(argv[4]), rounds = atoi(argv[5]), inner = atoi(argv[6]), rd, it, nr, cur, best, nb;
        static Ins BEST[MAXK];
        rs = seed * 2654435761u + 7; nins = k;
        if (getenv("LOGW")) LOGW = atoi(getenv("LOGW"));
        for (i = 0; i < k; i++) { IN[i].pi = rnd() % NPOS; randkey(&IN[i]); }
        for (i = 7; i + 1 < argc; i++) if (!strcmp(argv[i], "init")) {
            FILE *g2 = fopen(argv[i + 1], "r"); int n2 = 0;
            while (n2 < k && fscanf(g2, "%d %d %d", &IN[n2].pi, &IN[n2].a, &IN[n2].r) == 3) n2++;
            fclose(g2);
        }
        best = eval(&nb, 0); memcpy(BEST, IN, sizeof(Ins) * k); show("start", best, nb);
        for (rd = 0; rd < rounds; rd++) {
            int np = 1 + rnd() % 3, q;
            memcpy(IN, BEST, sizeof(Ins) * k);
            for (q = 0; q < np; q++) { int a = rnd() % k; if (rnd() & 1) IN[a].pi = rnd() % NPOS; randkey(&IN[a]); }
            cur = eval(&nr, 0);
            for (it = 0; it < inner; it++) {
                int a = rnd() % k, m = rnd() % 6, ns, nr2; Ins sv = IN[a];
                if (m == 0) randkey(&IN[a]);
                else if (m == 1) { IN[a].a += rnd() & 1 ? 1 : -1; if (IN[a].a < 1 || IN[a].a > AMAX) { IN[a] = sv; continue; } if (IN[a].r > rmax(IN[a].a)) IN[a].r = rmax(IN[a].a); }
                else if (m == 2) { IN[a].r += rnd() & 1 ? 1 : -1; if (IN[a].r < 0 || IN[a].r > rmax(IN[a].a)) { IN[a] = sv; continue; } }
                else if (m == 3) IN[a].pi = rnd() % NPOS;
                else if (m == 4) { int d = (int)(rnd() % 7) - 3; IN[a].pi += d; if (IN[a].pi < 0 || IN[a].pi >= NPOS) { IN[a] = sv; continue; } }
                else { IN[a].pi = rnd() % NPOS; randkey(&IN[a]); }
                ns = eval(&nr2, 0);
                if (ns >= cur) { cur = ns; nr = nr2; } else IN[a] = sv;
            }
            if (cur >= best) {
                if (cur > best) { show(nr == ngrp ? "hit" : "best", cur, nr); if (nr == ngrp) return 0; }
                best = cur; nb = nr; memcpy(BEST, IN, sizeof(Ins) * k);
            }
            if (rd % 50 == 0) { printf("round %d best=%d right=%d\n", rd, best, nb); fflush(stdout); }
        }
        return 0;
    }
    if (!strcmp(mode, "sa")) {
        int k = atoi(argv[3]); long iters = atol(argv[4]); int seed = atoi(argv[5]), restarts = atoi(argv[8]), rr;
        double t0 = atof(argv[6]), t1 = atof(argv[7]); int best = -1 << 30;
        rs = seed * 2654435761u + 7;
        nins = k;
        for (rr = 0; rr < restarts; rr++) {
            int cur, nr, it;
            for (i = 0; i < k; i++) { IN[i].pi = rnd() % NPOS; randkey(&IN[i]); }
            cur = eval(&nr, 0);
            for (it = 0; it < iters; it++) {
                double t = t0 * pow(t1 / t0, (double)it / iters);
                int a = rnd() % k, m = rnd() % 6, ns, nr2; Ins sv = IN[a];
                if (m == 0) randkey(&IN[a]);
                else if (m == 1) { IN[a].a += rnd() & 1 ? 1 : -1; if (IN[a].a < 1 || IN[a].a > AMAX) { IN[a] = sv; continue; } if (IN[a].r > rmax(IN[a].a)) IN[a].r = rmax(IN[a].a); }
                else if (m == 2) { IN[a].r += rnd() & 1 ? 1 : -1; if (IN[a].r < 0 || IN[a].r > rmax(IN[a].a)) { IN[a] = sv; continue; } }
                else if (m == 3) IN[a].pi = rnd() % NPOS;
                else if (m == 4) { int d = (int)(rnd() % 7) - 3; IN[a].pi += d; if (IN[a].pi < 0 || IN[a].pi >= NPOS) { IN[a] = sv; continue; } }
                else { IN[a].pi = rnd() % NPOS; randkey(&IN[a]); }
                ns = eval(&nr2, 0);
                if (ns >= cur || exp((ns - cur) / t) * 4294967296.0 > rnd()) {
                    cur = ns; nr = nr2;
                    if (cur > best) { best = cur; show(nr == ngrp ? "hit" : "best", cur, nr); if (nr == ngrp) return 0; }
                } else IN[a] = sv;
            }
            printf("restart %d end score=%d right=%d\n", rr, cur, nr); fflush(stdout);
        }
    }
    return 0;
}
