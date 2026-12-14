/* gvcannon: the functions 0x004ef000..0x004ef3c0 of the original, split from gv
   unit 0x004ef000..0x004ef3c0, named by guess; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "gvcannon.h"
#include "am.h" /* the decision callbacks ai_Decide* of gv_Decisions (AIDEC.fn) */
#include "d3_types.h" /* D3COLOR, for d3_tools.h */
#include "d3_tools.h"
#include "data_views.h"
#define GAPDATA __declspec(align(1)) unsigned char

/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "amt_types.h"
#include "ls.h"
#include "ahm.h"
#include "ai.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "d3_snd.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "mission.h"
#include "lc.h"
#include "vfs.h"
#include "d3_interface.h"
#include "d3_pose.h"
#include "d3_engine.h"
#include "menu.h"
#include "net.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

extern const float gv_SaleShares[];
extern const float gv_GraveWear[];

/* 0x4ef000, the stats of the cannon kind n (clamped 0 .. 4) into out (am.h G9KIND): the kind, the level the building
   needs (kind + 2, ai_AimCannon), and for the salvos of i = 1 .. 3 balls lo[i - 1] = 500 * 32 * i * t and hi[i - 1] =
   700 * 32 * i * t as ints, t = n * 0.25 + 1 (the products go through v: in one expression VC6 folds 500 * 32) */

void gv_CannonKind(int n, G9KIND *out) {
  float a, v;
  int kind, i;

  kind = max(min(n, 4), 0);
  out->kind = kind;
  out->level = kind + 2;
  for (i = 1; i <= 3; i++) {
    a = (float)i * ((float)kind * 0.25f + 1.0f);
    v = 500.0f * a;
    out->lo[i - 1] = (int)(v * 32.0f);
    v = a * 700.0f;
    out->hi[i - 1] = (int)(v * 32.0f);
  }
}
/* 0x4ef090, prices a cannon salvo for the character o: the cannon kind a (clamped 0 .. 4) gives the level *n = a + 2 it needs,
   the cost *price = (2 * b + 500) * (a * 0.25 + 1) * d * 32 from the strength b (0 .. 100) and the balls d (1 .. 3);
   1 when o's money reaches *n and its inventory's worth (gm_SumListAmounts) covers the cost */

int gv_CannonCost(AICHAR *o, int a, int b, int d, int *n, int *price) {
  AICHAR *ch = o;
  int kind, lvl, balls;
  float fl;

  kind = max(min(a, 4), 0);
  lvl = max(min(b, 100), 0);
  balls = max(min(d, 3), 1);
  *n = kind + 2;
  fl = (float)lvl;
  *price =
      (int)((fl + fl + 500.0f) * ((float)kind * 0.25f + 1.0f) * balls * 32.0f);
  if (ch->money >= *n &&
      gm_SumListAmounts(ch->inventory, ai_OwnPlayer) >= *price)
    return 1;
  return 0;
}
/* 0x4ef170, the cannon the building o has by the items in its object list (gm_Query(objList, 2, 6, 0, id)): *balls = 2 with item
   0x265, else 1 with 0x263, else 0 (the salvo has *balls + 1 balls, am.c 0x4a67a0); *kind = 4 with 0x264, 3 with 0x262, 2 with
   0x25e, 1 with 0x25a, else 0 (the cannon kind of gv_CannonKind / gv_CannonCost) */

void gv_BuildingCannon(AIBLD *o, unsigned *balls, unsigned *kind) {
  AIBLD *bld = o;

  *kind = 0;
  *balls = 0;
  if (gm_Query(bld->objList, 2, 6, 0, 0x265) != 0)
    *balls = 2;
  else
    *balls = (gm_Query(bld->objList, 2, 6, 0, 0x263) != 0);
  if (gm_Query(bld->objList, 2, 6, 0, 0x264) != 0) {
    *kind = 4;
    return;
  }
  if (gm_Query(bld->objList, 2, 6, 0, 0x262) != 0) {
    *kind = 3;
    return;
  }
  if (gm_Query(bld->objList, 2, 6, 0, 0x25e) != 0) {
    *kind = 2;
    return;
  }
  *kind = (gm_Query(bld->objList, 2, 6, 0, 0x25a) != 0);
}
/* 0x4ef260, the scatter of the building o's cannon (am.c 0x4a6ae0 passes them to ai_ScatterShot): *spread = 0.02 and
   *speedSpread = 0.2 (0.017 / 0.17 with item 0x25c in its object list), minus 0.003 / 0.03 with item 0x25f and
   minus 0.004 / 0.04 with item 0x260 */

void gv_CannonScatter(AIBLD *o, float *spread, float *speedSpread) {
  AIBLD *bld = o;
  float x, y;

  x = 0.02f;
  y = 0.2f;
  if (gm_Query(bld->objList, 2, 6, 0, 0x25c) != 0) {
    x = 0.0169999991f; /* the original's constant is 0x3c8b4395, one ulp below 0.017f */
    y = 0.17f;
  }
  if (gm_Query(bld->objList, 2, 6, 0, 0x25f) != 0) {
    x = x - 0.003f;
    y = y - 0.03f;
  }
  if (gm_Query(bld->objList, 2, 6, 0, 0x260) != 0) {
    x = x - 0.004f;
    y = y - 0.04f;
  }
  *spread = x;
  *speedSpread = y;
}
/* 0x4ef330, a factor of the object o: 1.0 (1.05 with item 0x259), plus 0.05 with item 0x25b and plus 0.05 with item 0x261 */

float gv_CannonItemFactor(AIBLD *o) {
  AIBLD *bld;
  float x;

  bld = o;
  x = 1.0f;
  if (gm_Query(bld->objList, 2, 6, 0, 0x259) != 0)
    x = 1.05f;
  if (gm_Query(bld->objList, 2, 6, 0, 0x25b) != 0)
    x = x + 0.05f;
  if (gm_Query(bld->objList, 2, 6, 0, 0x261) != 0)
    return x + 0.05f;
  return x;
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after gv_CannonItemFactor, the unit's last function) are ours, the
   minimum that has the fitted key (128, 5): 27 stores through p, 5 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_gvcannon_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  p[11] = a;
  p[12] = a;
  p[13] = a;
  p[14] = a;
  p[15] = a;
  p[16] = a;
  p[17] = a;
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
}
#endif
