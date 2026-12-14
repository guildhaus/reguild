/* tsa BASE TLO THI KEYS MMAX ITERS SEED [T0 T1]: SA over inserts inside node T (gaps 1..len), keys from list.
   score = 1000*right - sum over wrong groups (members before wanted) - PEN*m */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef unsigned u32;
#define MAXN 8000
static u32 K[MAXN], Kf[MAXN]; static int I[MAXN], If[MAXN], G[MAXN], W[MAXN], n, NGR;
static u32 SK[MAXN]; static int SI[MAXN], slen; static int TLO, THI, found;
static u32 WK[MAXN]; static int WI[MAXN];
static void vc6(u32 *K, int *I, int lo0, int hi0, int snap) {
    int lostk[64], histk[64], sp = 0, lo = lo0, hi = hi0;
    if (hi0 - lo0 < 1) return;
    for (;;) {
        int size = hi - lo + 1;
        if (snap && lo == TLO && hi == THI && !found) { found = 1; slen = size; memcpy(SK, K + lo, 4 * size); memcpy(SI, I + lo, 4 * size); }
        if (size <= 8) {
            int h = hi;
            while (h > lo) { int mx = lo, p, u; u32 t; for (p = lo + 1; p <= h; p++) if (K[p] > K[mx]) mx = p;
                t = K[mx]; K[mx] = K[h]; K[h] = t; u = I[mx]; I[mx] = I[h]; I[h] = u; h--; }
        } else {
            int mid = lo + size / 2, lg, hg, u; u32 t, pv;
            t = K[mid]; K[mid] = K[lo]; K[lo] = t; u = I[mid]; I[mid] = I[lo]; I[lo] = u;
            pv = K[lo]; lg = lo; hg = hi + 1;
            for (;;) {
                do lg++; while (lg <= hi && K[lg] <= pv);
                do hg--; while (hg > lo && K[hg] >= pv);
                if (hg < lg) break;
                t = K[lg]; K[lg] = K[hg]; K[hg] = t; u = I[lg]; I[lg] = I[hg]; I[hg] = u;
            }
            t = K[lo]; K[lo] = K[hg]; K[hg] = t; u = I[lo]; I[lo] = I[hg]; I[hg] = u;
            if (hg - 1 - lo >= hi - lg) {
                if (lo + 1 < hg) { lostk[sp] = lo; histk[sp] = hg - 1; sp++; }
                if (lg < hi) { lo = lg; continue; }
            } else {
                if (lg < hi) { lostk[sp] = lg; histk[sp] = hi; sp++; }
                if (lo + 1 < hg) { hi = hg - 1; continue; }
            }
        }
        if (--sp < 0) break;
        lo = lostk[sp]; hi = histk[sp];
    }
}
static unsigned POSA[MAXN]; static int WE[256], PRE_E[256], POST_E[256], COSTW;
static int NMID, MIDV[64], MIDP[64];
static int pre[256], post[256], PEN = 30, GAPLO = 1, GAPHI;
static int nk; static u32 keys[256];
typedef struct { int g, k; } Ins;
static Ins S[256], B[256]; static int m, bm;
static int eval(int *nr, char *mask) {
    int len = 0, p, j = 0, i, g, seen[256] = {0}, bef[256] = {0}, r = 0, sc = 0;
    static Ins s2[256]; memcpy(s2, S, sizeof(Ins) * m);
    for (i = 1; i < m; i++) { Ins t = s2[i]; int k = i - 1; while (k >= 0 && s2[k].g > t.g) { s2[k + 1] = s2[k]; k--; } s2[k + 1] = t; }
    for (p = 0; p <= slen; p++) {
        while (j < m && s2[j].g == p) { WK[len] = keys[s2[j].k]; WI[len] = -1; len++; j++; }
        if (p < slen) { WK[len] = SK[p]; WI[len] = SI[p]; len++; }
    }
    vc6(WK, WI, 0, len - 1, 0);
    int FE[256]; { int gotw[256] = {0};
    for (i = 0; i < len; i++) { int e = WI[i]; if (e < 0) continue; g = G[e]; if (!g) continue; if (!seen[g]) { seen[g] = W[e] ? 1 : 2; FE[g] = e; } if (W[e]) gotw[g] = 1; else if (!gotw[g]) bef[g]++; } }
    for (g = 1; g <= NGR; g++) {
        int ok = pre[g] ? pre[g] == 1 : seen[g] ? seen[g] == 1 : post[g] == 1;
        r += ok; if (mask) mask[g - 1] = '0' + ok;
        if (ok) sc += 1000; else { if (!pre[g] && seen[g]) sc -= bef[g];
            if (COSTW) { int e = pre[g] ? PRE_E[g] : seen[g] ? FE[g] : POST_E[g]; int d = (int)POSA[e] - (int)POSA[WE[g]]; sc -= (int)((double)COSTW * (d < 0 ? -d : d) / 1024.0); } }
    }
    if (mask) mask[NGR] = 0;
    for (i = 0; i < NMID; i++) { int b = 0, a = 0, q2, dd; for (q2 = 0; q2 < m; q2++) if (TLO + S[q2].g <= MIDV[i]) b++; else a++;
        dd = b - a; if (MIDP[i]) { if (dd > 1) sc -= 5000 * (dd - 1); else if (dd < 0) sc -= 5000 * -dd; } else { if (dd > 0) sc -= 5000 * dd; else if (dd < -1) sc -= 5000 * (-1 - dd); } }
    *nr = r; return sc - PEN * m;
}
static u32 rs = 1; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static void show(const char *tag, int sc, int nr) { char mask[300]; int i; eval(&nr, mask);
    printf("%s score=%d right=%d m=%d mask=%s ins:", tag, sc, nr, m, mask);
    for (i = 0; i < m; i++) printf(" %d:%u,%u", S[i].g, keys[S[i].k] >> 16, keys[S[i].k] & 0xffff); printf("\n"); fflush(stdout); }
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); u32 k; int id, g, w, i, MMAX; long it, iters; char *q; double t0 = 300, t1 = 3;
    while (fscanf(f, "%u %d %d %d", &k, &id, &g, &w) == 4) { K[n] = k; I[n] = id; if (id >= 0) { G[id] = g; W[id] = w; if (g > NGR) NGR = g; } n++; }
    TLO = atoi(argv[2]); THI = atoi(argv[3]);
    for (q = argv[4]; *q; ) { keys[nk++] = strtoul(q, &q, 10); if (*q == ',') q++; }
    MMAX = atoi(argv[5]); iters = atol(argv[6]); rs = atoi(argv[7]) * 2654435761u + 1;
    if (argc > 9) { t0 = atof(argv[8]); t1 = atof(argv[9]); }
    if (getenv("PEN")) PEN = atoi(getenv("PEN"));
    if (getenv("MIDS")) { char *q3 = getenv("MIDS"); while (*q3) { MIDV[NMID] = strtol(q3, &q3, 10); if (*q3 == ',') q3++; MIDP[NMID++] = strtol(q3, &q3, 10); if (*q3 == ',') q3++; } }
    memcpy(Kf, K, 4 * n); memcpy(If, I, 4 * n); vc6(Kf, If, 0, n - 1, 1);
    if (!found) { printf("node not found\n"); return 1; }
    GAPHI = slen; if (getenv("GAPLO")) GAPLO = atoi(getenv("GAPLO")); if (getenv("GAPHI")) GAPHI = atoi(getenv("GAPHI"));
    for (i = 0; i < n; i++) { int e = If[i]; if (e < 0 || !G[e]) continue; g = G[e];
        if (i < TLO) { if (!pre[g]) { pre[g] = W[e] ? 1 : 2; PRE_E[g] = e; } } else if (i > THI) { if (!post[g]) { post[g] = W[e] ? 1 : 2; POST_E[g] = e; } } }
    for (i = 0; i < n; i++) if (I[i] >= 0 && W[I[i]] && G[I[i]] && !WE[G[I[i]]]) WE[G[I[i]]] = I[i];
    if (getenv("POSF")) { FILE *f3 = fopen(getenv("POSF"), "r"); int n3 = 0; while (n3 < MAXN && fscanf(f3, "%u", &POSA[n3]) == 1) n3++; fclose(f3); }
    if (getenv("COSTW")) COSTW = atoi(getenv("COSTW"));
    { int nr, cur, best; m = 0; cur = eval(&nr, 0); show("base", cur, nr); best = cur; int bnr = nr;
      if (getenv("INIT")) { FILE *g2 = fopen(getenv("INIT"), "r"); int a, b2; while (fscanf(g2, "%d %d", &a, &b2) == 2) { S[m].g = a; S[m].k = b2; m++; } fclose(g2); cur = eval(&nr, 0); show("init", cur, nr); }
      for (it = 0; it < iters; it++) {
        double t = t0 * pow(t1 / t0, (double)it / iters);
        int mv = rnd() % 6, a, ns, nr2; Ins sv; int om = m;
        static Ins SV[256]; memcpy(SV, S, sizeof(Ins) * m);
        if (mv == 0 && m < MMAX) { S[m].g = GAPLO + rnd() % (GAPHI - GAPLO + 1); S[m].k = rnd() % nk; m++; }
        else if (mv == 1 && m > 0) { a = rnd() % m; S[a] = S[--m]; }
        else if (m > 0) { a = rnd() % m; sv = S[a];
            if (mv == 2) S[a].k = rnd() % nk;
            else if (mv == 3) { S[a].g += (int)(rnd() % 9) - 4; if (S[a].g < GAPLO || S[a].g > GAPHI) S[a] = sv; }
            else if (mv == 4) S[a].g = GAPLO + rnd() % (GAPHI - GAPLO + 1);
            else { S[a].g += (int)(rnd() % 3) - 1; if (S[a].g < GAPLO || S[a].g > GAPHI) S[a] = sv; } }
        else continue;
        ns = eval(&nr2, 0);
        if (ns >= cur || exp((ns - cur) / t) * 4294967296.0 > rnd()) { cur = ns; nr = nr2;
            if (cur > best) { best = cur; bnr = nr; memcpy(B, S, sizeof(Ins) * m); bm = m; show("best", cur, nr); }
        } else { m = om; memcpy(S, SV, sizeof(Ins) * m); }
      }
      printf("end best=%d right=%d cur=%d m=%d\n", best, bnr, cur, m); show("final", cur, nr);
    }
    return 0;
}
