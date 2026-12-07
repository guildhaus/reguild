/* aicannon: the functions 0x004a66f0..0x004a7140 of the original, split from amt_ai
   unit 0x004a66f0..0x004a7140, named by guess; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "am.h"
#include "amt_ai.h"
#include "aicannon.h"
#include "data_views.h"

/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "cm_types.h"
/* ai_DecideBuildBusiness (0x498c70, byte) tests flags1c8 & AI_CHF_BUILT: the original's
   `test dword [edi+0x1c8], 0x1000000` at 0x498fc3. 0x1000000 is an absolute constant (as are
   0xffffff / 0xff0000) and must not be written as symbol arithmetic: `&txt_Keys + 0x181c0` spells
   it only while txt_Keys keeps its original address 0xfe7e40; our link puts it at 0x6d0448, so the
   sum was 0x6e8608 and the test read an unrelated bit. */

#define AI_REPAIR_KINDS                                                        \
  0x7c43b4 /* the building kinds ai_DecideRepairBuilding repairs (one bit per AIBTYPE.kind) */

#include "hst.h"
#include "poker.h"
#include "mission.h"
extern G6CURSOR ai_NearRingCursorState;
extern char ai_NoMethodText[];
extern G9SHOT ai_CannonShot;
extern int ai_NearRingCount;
extern char ai_aDataPathname[608];
extern G6RING ai_NearRing[32];
extern char ai_ActionIniPathTbl[260];
extern AIACT ai_Actions[0x49];
extern int ai_EvalStack[73];

#include "ls.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "sv.h"
#include "tr.h"
#include "lc.h"
#include "f3gm.h"
#include "ahm.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "d3_interface.h"
#include "d3_tools.h"
#include "d3_pose.h"
#include "menu.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */
#define AI_CHAIN_BEATUP                                                        \
  0xf00500 /* the partner-chain flags (ai_PickPartnerChain) of action 0x18 "Verpruegeln" (ai_DecideBeatUp); the bits are not named yet */
#define AI_CHAIN_USEREPUTATION                                                 \
  0xf00500 /* the partner-chain flags of action 0x1c "UseObject (Ansehen)" (ai_DecideUseReputationObject), as AI_CHAIN_BEATUP; the bits are not named yet */
#define AI_CHAIN_MEAN                                                          \
  0xf00500 /* the partner-chain flags of action 0x21 "UseObject (Gemeinheit)" (ai_DecideUseMeanObject; | 0x800 for the good 0x29a, | 0x10000 for 0x177), as AI_CHAIN_BEATUP */
#define AI_CHAIN_SPY                                                           \
  0xf00500 /* the partner-chain flags of action 0x25 (spying, 0x49c570), as AI_CHAIN_BEATUP */
#define AI_CHF_BUILT                                                           \
  0x1000000 /* flags1c8 bit an execute callback sets after it built a building (ai_ExecBuildBuilding); ai_DecideBuildBusiness tests it */
#define AI_CHF_STAMMTISCH                                                      \
  0x2000000 /* flags1c8 bit ai_ExecuteStammtisch sets after a regulars' table decision; ai_DecideStammtisch skips a character that has it */

/* dcp unit split: the declarations of am before the moved functions */
#undef AM_WRITE
#undef AM_READ

extern const int ai_CharWalkSteps[16];
extern const int ai_RandomStrides[16];
extern const int ai_RingStrides[11];
extern const int ai_RingStrideCount;
extern G6CURSOR *const ai_NearRingCursor;

/* 0x4a66f0: the positions of two buildings' models (0x61) in scene 0: a (raised by 0.8 of its height), b; -1
   when one is missing or they are the same */

int ai_BuildingAimPoints(AIBLD *x, D3VECTOR *a, AIBLD *y, D3VECTOR *b) {
  int scene = d3_CurrentScene;
  D3VECTOR4 mn;
  D3VECTOR4 mx;

  if (x != 0 && y != 0 && x->object != 0 && y->object != 0 && x != y) {
    d3if_SelectScene(0, 1);
    d3_PointToWorld(x->object, &x->object->pos, a);
    d3t_GetObjectBounds(&mn.v, &mx.v, x->object);
    a->y = (mx.y - mn.y) * 0.8f + a->y;
    d3_PointToWorld(y->object, &y->object->pos, b);
    d3if_SelectScene(scene, 1);
    return 0;
  }
  return -1;
}
/* 0x4a67a0: aims p's cannon in building b at building t: a random cannon type r (gv_BuildingCannon / gv_CannonKind,
   p's money must reach its level), a ballistic solution (ai_SphereVolume of the iron ball, ai_PositionShare,
   ai_SolveCannonAim) within -15..45 degrees, its charge (gv_SalvoCharge) within the cannon's limit and its cost
   (gv_CannonCost) within a quarter of p's goods; the shot goes into ai_CannonShot, 1 when aimed */

int ai_AimCannon(AICHAR *p, AIBLD *b, AIBLD *t) {
  GVEFFECT *cn;
  G9KIND kind;
  D3VECTOR4 pa;
  D3VECTOR4 pb;
  float rng[4];
  float v94[2];
  D3VECTOR4 vb;
  D3VECTOR4 vc;
  D3VECTOR4 vd;
  float x5c, x48;
  SPHEREVOLUME par;
  int r, r2, n, cost, x, k;
  float f, ang;

  ai_CannonShot.who = -1;
  ai_CannonShot.bld = -1;
  cn = gv_FindEffect(b->id);
  if (cn == 0)
    return 0;
  if (ai_BuildingAimPoints(b, &pa.v, t, &pb.v) != 0)
    return 0;
  gv_BuildingCannon(b, &r2, &r);
  r = util_Random(r + 1);
  gv_CannonKind(r, &kind);
  if (p->money < kind.level)
    return 0;
  f = gv_CannonItemFactor(b);
  r2 = util_Random(r2 + 1);
  ai_SphereVolume(ai_IronDensity, ai_CannonBalls[r].c, &par);
  ai_PositionShare(ai_CannonBalls[r].a, f * ai_CannonBalls[r].b, &par, v94);
  rng[0] = v94[0];
  rng[1] = v94[1];
  rng[2] = -0.2617994f;
  rng[3] = 0.7853982f;
  if (ai_SolveCannonAim(&pa.v, &pb.v, rng, &x5c, &x48, &ang, &vb.v, &vc.v,
                        &vd.v) != 0)
    return 0;
  k = (int)((ang - rng[0]) * 100.0f / (rng[1] - rng[0]));
  if (gv_SalvoCharge(r, k, r2 + 1) > cn->charge[r2])
    return 0;
  n = gv_CannonCost(p, r, k, r2 + 1, &x, &cost);
  if (n == 0)
    return 0;
  if ((int)(gm_SumListAmounts(p->inventory, ai_OwnPlayer) * 0.25f) < cost)
    return 0;
  ai_CannonShot.a.x = pa.x;
  ai_CannonShot.a.y = pa.y;
  ai_CannonShot.a.z = pa.z;
  ai_CannonShot.b.x = vb.x;
  ai_CannonShot.b.y = vb.y;
  ai_CannonShot.b.z = vb.z;
  ai_CannonShot.c.x = vc.x;
  ai_CannonShot.c.y = vc.y;
  ai_CannonShot.c.z = vc.z;
  ai_CannonShot.d.x = vd.x;
  ai_CannonShot.d.y = vd.y;
  ai_CannonShot.d.z = vd.z;
  ai_CannonShot.who = p->netId;
  ai_CannonShot.bld = b->id;
  ai_CannonShot.x = x;
  ai_CannonShot.cost = cost;
  ai_CannonShot.k = k;
  ai_CannonShot.ang = ang;
  ai_CannonShot.charge = r2 + 1;
  ai_CannonShot.kind = r;
  memcpy(ai_CannonShot.par, &par, sizeof(par));
  return 1;
}
/* 0x4a6ae0, execute callback of the cannon shot: fires the 1..3 balls ai_AimCannon planned into ai_CannonShot: one
   ball from 50 units along the barrel b; two from 40 units, 5 to either side along d; three from 40 units, one 5
   along c, two 3 back along c and 5 to either side along d. Each ball: ai_InitShot, ai_ScatterShot by the
   cannon's spread (gv_CannonScatter); then gv_FireShots with the charge, 1 when fired */

int ai_FireCannon(AICHAR *p, AIBLD *b) {
  float u, v;
  D3VECTOR4 v4;
  D3VECTOR4 v3;
  float f, c, g;
  SHOTREC s1, s2, s3;
  int cost, x;
  const G9BALL *bl;

  if (ai_CannonShot.who == p->netId && ai_CannonShot.bld == b->id) {
    gv_CannonScatter(b, &u, &v);
    g = gv_CannonItemFactor(b);
    x = ai_CannonShot.x;
    cost = ai_CannonShot.cost;
    bl = &ai_CannonBalls[ai_CannonShot.kind];
    c = bl->c;
    f = (g * bl->b - bl->a) * (ai_CannonShot.k * 0.01f) + bl->a;
    if (ai_CannonShot.charge == 1) {
      D3VECTOR4 v1;

      v1.x = ai_CannonShot.b.x * 50.0f;
      v1.y = ai_CannonShot.b.y * 50.0f;
      v1.z = ai_CannonShot.b.z * 50.0f;
      v1.x = ai_CannonShot.a.x + v1.x;
      v1.y = ai_CannonShot.a.y + v1.y;
      v1.z = ai_CannonShot.a.z + v1.z;
      ai_InitShot(&s1, &v1.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_ScatterShot(&s1, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      gv_FireShots(b, p, &s1, 0, 0,
                   gv_SalvoCharge(ai_CannonShot.kind, ai_CannonShot.k, 1), x,
                   cost);
      return 1;
    }
    if (ai_CannonShot.charge == 2) {
      D3VECTOR4 v2;
      D3VECTOR4 b40, d5, dm5; /* the scaled offsets, one vector each */

      /* @original a disabled loop form of the two balls. Its text is ours, not recovered: the original function
         holds statements that leave no code. Their locals are counted in C2's symbol ids, 32 to a block, and the
         id orders the operands of a float sum (the rule in notes/vc6-matching.md, "Operand order of commutative
         ops"). The original loads ai_CannonShot.a.y and adds b40.y, but loads b40.z and adds
         ai_CannonShot.a.z: b40.y is the last local id of the first block and b40.z the first of the next, which
         takes 9 or 10 more local ids in front of them than the live code has (8 or 11: both sums one way). This
         block has 9. */
      if (0) {
        D3VECTOR4 at;
        float side;
        int i;

        for (i = 0; i < 2; i++) {
          side = i ? -5.0f : 5.0f;
          at.x = ai_CannonShot.b.x * 40.0f + ai_CannonShot.d.x * side + ai_CannonShot.a.x;
          at.y = ai_CannonShot.b.y * 40.0f + ai_CannonShot.d.y * side + ai_CannonShot.a.y;
          at.z = ai_CannonShot.b.z * 40.0f + ai_CannonShot.d.z * side + ai_CannonShot.a.z;
          ai_InitShot(i ? &s1 : &s2, &at.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
        }
      }
      b40.x = ai_CannonShot.b.x * 40.0f;
      b40.y = ai_CannonShot.b.y * 40.0f;
      b40.z = ai_CannonShot.b.z * 40.0f;
      v2.x = b40.x + ai_CannonShot.a.x;
      v2.y = b40.y + ai_CannonShot.a.y;
      v2.z = b40.z + ai_CannonShot.a.z;
      v3.x = b40.x + ai_CannonShot.a.x;
      v3.y = b40.y + ai_CannonShot.a.y;
      v3.z = b40.z + ai_CannonShot.a.z;
      d5.x = ai_CannonShot.d.x * 5.0f;
      d5.y = ai_CannonShot.d.y * 5.0f;
      d5.z = ai_CannonShot.d.z * 5.0f;
      v2.x = d5.x + v2.x;
      v2.y = d5.y + v2.y;
      v2.z = d5.z + v2.z;
      dm5.x = ai_CannonShot.d.x * -5.0f;
      dm5.y = ai_CannonShot.d.y * -5.0f;
      dm5.z = ai_CannonShot.d.z * -5.0f;
      v3.x = dm5.x + v3.x;
      v3.y = dm5.y + v3.y;
      v3.z = dm5.z + v3.z;
      ai_InitShot(&s2, &v2.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_InitShot(&s1, &v3.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_ScatterShot(&s2, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      ai_ScatterShot(&s1, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      gv_FireShots(b, p, &s2, &s1, 0,
                   gv_SalvoCharge(ai_CannonShot.kind, ai_CannonShot.k, 2), x,
                   cost);
      return 1;
    }
    if (ai_CannonShot.charge == 3) {
      D3VECTOR4 v1;
      D3VECTOR4 b40, c5, cm3, d5, dm5; /* the scaled offsets, one vector each */

      b40.x = ai_CannonShot.b.x * 40.0f;
      b40.y = ai_CannonShot.b.y * 40.0f;
      b40.z = ai_CannonShot.b.z * 40.0f;
      v4.x = b40.x + ai_CannonShot.a.x;
      v4.y = b40.y + ai_CannonShot.a.y;
      v4.z = b40.z + ai_CannonShot.a.z;
      v3.x = b40.x + ai_CannonShot.a.x;
      v3.y = b40.y + ai_CannonShot.a.y;
      v3.z = b40.z + ai_CannonShot.a.z;
      v1.x = b40.x + ai_CannonShot.a.x;
      v1.y = b40.y + ai_CannonShot.a.y;
      v1.z = b40.z + ai_CannonShot.a.z;
      c5.x = ai_CannonShot.c.x * 5.0f;
      c5.y = ai_CannonShot.c.y * 5.0f;
      c5.z = ai_CannonShot.c.z * 5.0f;
      v1.x = c5.x + v1.x;
      v1.y = c5.y + v1.y;
      v1.z = c5.z + v1.z;
      cm3.x = ai_CannonShot.c.x * -3.0f;
      cm3.y = ai_CannonShot.c.y * -3.0f;
      cm3.z = ai_CannonShot.c.z * -3.0f;
      v4.x = cm3.x + v4.x;
      v4.y = cm3.y + v4.y;
      v4.z = cm3.z + v4.z;
      v3.x = cm3.x + v3.x;
      v3.y = cm3.y + v3.y;
      v3.z = cm3.z + v3.z;
      d5.x = ai_CannonShot.d.x * 5.0f;
      d5.y = ai_CannonShot.d.y * 5.0f;
      d5.z = ai_CannonShot.d.z * 5.0f;
      v4.x = d5.x + v4.x;
      v4.y = d5.y + v4.y;
      v4.z = d5.z + v4.z;
      dm5.x = ai_CannonShot.d.x * -5.0f;
      dm5.y = ai_CannonShot.d.y * -5.0f;
      dm5.z = ai_CannonShot.d.z * -5.0f;
      v3.x = dm5.x + v3.x;
      v3.y = dm5.y + v3.y;
      v3.z = dm5.z + v3.z;
      ai_InitShot(&s3, &v4.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_InitShot(&s1, &v3.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_InitShot(&s2, &v1.v, &ai_CannonShot.b.v, f, c, ai_IronDensity);
      ai_ScatterShot(&s3, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      ai_ScatterShot(&s1, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      ai_ScatterShot(&s2, u, &ai_CannonShot.d.v, u, &ai_CannonShot.c.v, v);
      gv_FireShots(b, p, &s3, &s1, &s2,
                   gv_SalvoCharge(ai_CannonShot.kind, ai_CannonShot.k, 3), x,
                   cost);
      return 1;
    }
  }
  return 0;
}
