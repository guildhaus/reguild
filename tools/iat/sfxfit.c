/* sfxfit.c: the exe's /OPT:ICF survivors under the joint mss32 placements (round 26, notes/tl-layout-deferred.md, IAT).

     sfxfit DUMP IMPORTS PLACEMENTS TRIALS SEED MODE

   DUMP: `icfsim.py --target exe --dir build/link/exe_r26 --dump FILE` with column 5 (wanted) strict: one survivor
   per group, the exe link's (bio_wr_i, gm_SumListMoney); IMPORTS: tools/iat/sfx_imports.txt (sfx's surviving
   functions in source order, each with the number of new mss32 imports it pulls); PLACEMENTS: tools/iat/
   mss32joint.py's gap vectors. sfx's other COMDATs (the removed wrappers) are placed between the surviving ones so
   that each gap holds the placement's count; the array is sorted with VC6's qsort as icfs.c does and the 7 groups
   judged. MODE: 0 / 1 / 2 / 3 / 4 random places (keys kept / permuted / large ones varied / all random / the
   16-byte ones varied); 1D: only the wrappers the placement forces to move (D + 6 = the largest distance in moves),
   D >= 20 the 16-byte movers' keys varied, >= 30 every mover's key +-16 / +-1; 4D: the two wrappers before
   sfx_Startup stay there (without an mss32 call) and two new wrappers take the places. Prints every hit.
   Any C compiler (gcc -O2). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXN 8192
typedef unsigned int u32;
static u32 K0[MAXN], K[MAXN]; static int ID[MAXN], GRP[MAXN], WANT[MAXN], N0, ngrp, surv[256];
static char NAME[MAXN][80], OBJ[MAXN][64];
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
static u32 rs = 12345;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static int sa, sb, nv, nh, vis[64], hid[64], imps[64], cum[65], cur_slot[64];
static u32 hkey[64];
static int sols[4000][32], nsol;
static long gstat[256], hist[16];
static int score(const int *slot_of, const u32 *keys, int *outn) {
    /* slot_of[j]: slot of hidden item j (items placed in order j within a slot) */
    int n = 0, i, s, j, g, ok = 0;
    for (i = 0; i < sa; i++) { K[n] = K0[i]; ID[n] = i; n++; }
    for (s = 0; s <= nv; s++) {
        for (j = 0; j < nh; j++) if (slot_of[j] == s) { K[n] = keys[j]; ID[n] = -1; n++; }
        if (s < nv) { K[n] = K0[vis[s]]; ID[n] = vis[s]; n++; }
    }
    for (i = sb; i < N0; i++) { K[n] = K0[i]; ID[n] = i; n++; }
    vc6sort(n);
    for (g = 0; g <= ngrp; g++) surv[g] = -1;
    for (i = 0; i < n; i++) { int e = ID[i]; if (e >= 0 && GRP[e] && surv[GRP[e]] < 0) surv[GRP[e]] = e; }
    for (g = 1; g <= ngrp; g++) if (surv[g] >= 0 && WANT[surv[g]]) { ok++; gstat[g]++; }
    hist[ok]++;
    *outn = n;
    return ok;
}
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); char line[512]; int i, j;
    long trials = atol(argv[4]); int keymode = argc > 6 ? atoi(argv[6]) : 0;
    rs = atoi(argv[5]);
    while (fgets(line, sizeof line, f)) {
        int s, r, o, g, w; char nm[80], ob[64];
        if (sscanf(line, "%d %d %d %d %d %79s %63s", &s, &r, &o, &g, &w, nm, ob) != 7) continue;
        K0[N0] = ((u32)s << 16) | r; GRP[N0] = g; WANT[N0] = w; strcpy(NAME[N0], nm); strcpy(OBJ[N0], ob);
        if (g > ngrp) ngrp = g; N0++;
    }
    sa = -1; for (i = 0; i < N0; i++) if (!strcmp(OBJ[i], "sfx.c.obj")) { if (sa < 0) sa = i; sb = i + 1; }
    f = fopen(argv[2], "r");
    { char nm[80]; int c; while (fscanf(f, "%79s %d", nm, &c) == 2) {
        for (i = sa; i < sb; i++) if (!strcmp(NAME[i] + 1, nm)) break;
        if (i == sb) { fprintf(stderr, "no %s\n", nm); return 1; }
        vis[nv] = i; imps[nv] = c; nv++; } }
    cum[0] = 0; for (i = 0; i < nv; i++) cum[i + 1] = cum[i] + imps[i];
    { int vi = 0; for (i = sa; i < sb; i++) { if (vi < nv && vis[vi] == i) vi++; else { hid[nh] = i; hkey[nh] = K0[i]; cur_slot[nh] = vi; nh++; } } }
    f = fopen(argv[3], "r");
    while (nsol < 4000) { for (j = 0; j < 32; j++) if (fscanf(f, "%d", &sols[nsol][j]) != 1) goto done; nsol++; }
done:
    { int n, sc = score(cur_slot, hkey, &n); printf("sfx %d..%d visible %d hidden %d groups %d sols %d current %d/%d n=%d\n", sa, sb, nv, nh, ngrp, nsol, sc, ngrp, n); }
    {
        long t; int best = 1 << 30, hits = 0, slot_of[64], gslots[40][50], ngs[40], perm[64]; u32 keys[64];
        for (i = 0; i <= 32; i++) ngs[i] = 0;
        for (i = 0; i <= nv; i++) { int g = cum[i]; gslots[g][ngs[g]++] = i; }


        if (keymode >= 40) {   /* the two slot-0 wrappers stay (as functions without an mss32 call); two new wrappers */
            int Dmax = keymode % 10 + 2, gc[40] = {0}, cand[4000], nc = 0, hits2 = 0, bestm = 1 << 30, NH = nh + 2;
            int fixed0 = 0;
            for (i = 0; i < nh; i++) if (cur_slot[i] == 0) fixed0++; else gc[cum[cur_slot[i]]]++;
            for (i = 0; i < nsol; i++) { int d = 0, g; for (g = 0; g < 32; g++) d += abs(sols[i][g] - gc[g]); d -= 2; if (d / 2 <= Dmax) cand[nc++] = i; }
            printf("fixed at slot 0: %d; candidates %d within %d\n", fixed0, nc, Dmax);
            for (t = 0; t < trials && nc; t++) {
                int *G = sols[cand[rnd() % nc]], g, mv[64], nmv = 0, sur[40], moved[64] = {0}, n, sc, nmoves = 0;
                for (i = 0; i < nh; i++) { slot_of[i] = cur_slot[i]; keys[i] = hkey[i]; }
                for (g = 0; g < 32; g++) sur[g] = gc[g] - G[g];
                for (g = 0; g < 32; g++) while (sur[g] > 0) {
                    int pick[64], np = 0; for (i = 0; i < nh; i++) if (!moved[i] && cur_slot[i] != 0 && cum[cur_slot[i]] == g) pick[np++] = i;
                    i = pick[rnd() % np]; moved[i] = 1; mv[nmv++] = i; sur[g]--; }
                nmoves = nmv;
                mv[nmv++] = nh; mv[nmv++] = nh + 1;
                { static const int sz[] = {48, 64, 64, 64, 80, 96, 112}; for (i = nh; i < NH; i++) keys[i] = ((u32)sz[rnd() % 7] << 16) | (2 + rnd() % 3); }
                if (keymode / 10 >= 5) for (i = nh; i < NH; i++) keys[i] = ((u32)(16 * (1 + rnd() % 8)) << 16) | (1 + rnd() % 5);
                for (i = nmv - 1; i > 0; i--) { int r = rnd() % (i + 1), x = mv[i]; mv[i] = mv[r]; mv[r] = x; }
                { int m = 0; for (g = 0; g < 32; g++) while (sur[g] < 0) { int it2 = mv[m++]; slot_of[it2] = gslots[g][rnd() % ngs[g]]; sur[g]++; } if (m != nmv) continue; }
                { int save = nh; nh = NH; sc = score(slot_of, keys, &n); nh = save; }
                if (sc == ngrp) {
                    hits2++;
                    if (nmoves <= bestm) {
                        bestm = nmoves;
                        printf("hit t=%ld moves=%d G=", t, nmoves); for (g = 0; g < 32; g++) printf("%d", G[g]);
                        printf(" |"); for (i = 0; i < NH; i++) if (i >= nh || slot_of[i] != cur_slot[i]) printf(" %s:%d->%d(%d,%d)", i < nh ? NAME[hid[i]] : "NEW", i < nh ? cur_slot[i] : -1, slot_of[i], keys[i] >> 16, keys[i] & 0xffff);
                        printf("\n"); fflush(stdout);
                    }
                }
            }
            printf("targeted trials %ld hits %d best moves %d\n", trials, hits2, bestm);
            for (i = 1; i <= ngrp; i++) printf("g%d %ld\n", i, gstat[i]); for (i = 0; i <= ngrp; i++) printf("h%d %ld\n", i, hist[i]);
            return 0;
        }
        if (keymode >= 10) {   /* targeted: move only what the gap vector forces */
            int Dmax = keymode % 10 + 6, gc[40] = {0}, cand[4000], nc = 0, hits2 = 0, bestm = 1 << 30;
            for (i = 0; i < nh; i++) gc[cum[cur_slot[i]]]++;
            for (i = 0; i < nsol; i++) { int d = 0, g; for (g = 0; g < 32; g++) d += abs(sols[i][g] - gc[g]); if (d / 2 <= Dmax) cand[nc++] = i; }
            printf("candidates %d within %d\n", nc, Dmax);
            for (t = 0; t < trials && nc; t++) {
                int *G = sols[cand[rnd() % nc]], g, mv[64], nmv = 0, sur[40], moved[64] = {0}, n, sc, nmoves = 0;
                for (i = 0; i < nh; i++) { slot_of[i] = cur_slot[i]; keys[i] = hkey[i]; }
                for (g = 0; g < 32; g++) sur[g] = gc[g] - G[g];
                /* pick movers from surplus gaps */
                for (g = 0; g < 32; g++) while (sur[g] > 0) {
                    int pick[64], np = 0; for (i = 0; i < nh; i++) if (!moved[i] && cum[cur_slot[i]] == g) pick[np++] = i;
                    i = pick[rnd() % np]; moved[i] = 1; mv[nmv++] = i; sur[g]--; }
                /* shuffle movers, place into deficit gaps */
                for (i = nmv - 1; i > 0; i--) { int r = rnd() % (i + 1), x = mv[i]; mv[i] = mv[r]; mv[r] = x; }
                { int m = 0; for (g = 0; g < 32; g++) while (sur[g] < 0) { int it2 = mv[m++]; slot_of[it2] = gslots[g][rnd() % ngs[g]]; sur[g]++; } }
                nmoves = nmv;
                /* optional extra re-slots within the same gap */
                if (rnd() % 2) { int it2 = rnd() % nh, g2 = cum[slot_of[it2]]; int ns2 = gslots[g2][rnd() % ngs[g2]]; if (ns2 != slot_of[it2]) { slot_of[it2] = ns2; if (!moved[it2]) nmoves++; } }
                for (i = 0; i < nmv; i++) if ((keys[mv[i]] >> 16) == 16 && (keymode / 10) >= 2) keys[mv[i]] = ((u32)(16 * (1 + rnd() % 4)) << 16) | (1 + rnd() % 3);
                if (keymode / 10 >= 3) for (i = 0; i < nmv; i++) if (rnd() % 2) { int sz = (keys[mv[i]] >> 16) + 16 * ((int)(rnd() % 3) - 1), rr = (keys[mv[i]] & 0xffff) + (int)(rnd() % 3) - 1; if (sz < 16) sz = 16; if (rr < 1) rr = 1; keys[mv[i]] = ((u32)sz << 16) | rr; }
                sc = score(slot_of, keys, &n);
                if (sc == ngrp) {
                    hits2++;
                    if (nmoves <= 8) {
                        if (nmoves < bestm) bestm = nmoves;
                        printf("hit t=%ld moves=%d G=", t, nmoves); for (g = 0; g < 32; g++) printf("%d", G[g]);
                        printf(" |"); for (i = 0; i < nh; i++) if (slot_of[i] != cur_slot[i] || keys[i] != hkey[i]) printf(" %s:%d->%d(%d,%d)", NAME[hid[i]], cur_slot[i], slot_of[i], keys[i] >> 16, keys[i] & 0xffff);
                        printf("\n"); fflush(stdout);
                    }
                }
            }
            printf("targeted trials %ld hits %d best moves %d\n", trials, hits2, bestm);
            return 0;
        }
        for (t = 0; t < trials; t++) {
            int *G = sols[rnd() % nsol], k = 0, g, n, sc, dist;
            for (g = 0; g < 32; g++) for (j = 0; j < G[g]; j++) { if (!ngs[g]) { k = -1; break; } slot_of[k++] = gslots[g][rnd() % ngs[g]]; }
            if (k < 0) continue;
            /* hidden items keep their keys; which item goes to which place: random permutation (sorted by slot later) */
            for (i = 0; i < nh; i++) perm[i] = i;
            if (keymode >= 1) for (i = nh - 1; i > 0; i--) { int r = rnd() % (i + 1), x = perm[i]; perm[i] = perm[r]; perm[r] = x; }
            /* assign: items in slot order get keys of perm; keep same multiset */
            { int order[64], a, b; for (i = 0; i < nh; i++) order[i] = i;
              for (a = 0; a < nh; a++) for (b = a + 1; b < nh; b++) if (slot_of[order[b]] < slot_of[order[a]]) { int x = order[a]; order[a] = order[b]; order[b] = x; }
              for (i = 0; i < nh; i++) keys[order[i]] = hkey[perm[i]];
              if (keymode == 0) for (i = 0; i < nh; i++) keys[order[i]] = hkey[i]; }
            if (keymode >= 2) for (i = 0; i < nh; i++) if ((keys[i] >> 16) >= 96) keys[i] = ((u32)(64 + 16 * (rnd() % 5)) << 16) | (3 + rnd() % 2);
            if (keymode == 3) for (i = 0; i < nh; i++) keys[i] = ((u32)(16 * (1 + rnd() % 7)) << 16) | (1 + rnd() % 4);
            if (keymode == 4) for (i = 0; i < nh; i++) if ((keys[i] >> 16) == 16) keys[i] = ((u32)(16 * (1 + rnd() % 4)) << 16) | (1 + rnd() % 3);
            sc = score(slot_of, keys, &n);
            if (sc == ngrp) {
                int cc[64] = {0}, nc[64] = {0};
                for (i = 0; i < nh; i++) { cc[cur_slot[i]]++; nc[slot_of[i]]++; }
                dist = 0; for (i = 0; i <= nv; i++) dist += abs(cc[i] - nc[i]);
                hits++;
                if (dist < best) {
                    best = dist;
                    printf("hit t=%ld dist=%d slots:", t, dist / 2);
                    { int o2[64], a, b; for (i = 0; i < nh; i++) o2[i] = i;
                      for (a = 0; a < nh; a++) for (b = a + 1; b < nh; b++) if (slot_of[o2[b]] < slot_of[o2[a]]) { int x = o2[a]; o2[a] = o2[b]; o2[b] = x; }
                      for (i = 0; i < nh; i++) printf(" %d:%d,%d", slot_of[o2[i]], keys[o2[i]] >> 16, keys[o2[i]] & 0xffff); }
                    printf("\n"); fflush(stdout);
                }
            }
        }
        printf("trials %ld hits %d best %d\n", trials, hits, best / 2);
        for (i = 1; i <= ngrp; i++) printf("g%d %ld\n", i, gstat[i]); for (i = 0; i <= ngrp; i++) printf("h%d %ld\n", i, hist[i]);
    }
    return 0;
}
