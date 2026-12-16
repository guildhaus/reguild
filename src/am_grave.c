/* am_grave: the functions 0x0048feb0..0x00490e00 of the original, split from am
   unit 0x0048feb0..0x00490e00, named by guess; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "am.h"
#include "am_grave.h"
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
extern int ai_PlayerCountYear;
extern int ai_NumPlayerChars;
extern char ai_aDataPathname[608];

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
#include "amt_ai.h"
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

/* 0x48feb0, a random character of the building (kind 0x14, not busy with a grave action) */

AICHAR *ai_PickRandomBuildingChar(AIBLD *b) {
  unsigned short list[8];
  int n, i;

  n = 0;
  for (i = 0; i < 768; i++) {
    if (n >= 8)
      break;
    if (ai_Chars[i].id != 0xffff && ai_Chars[i].kind == 0x14 &&
        ai_Chars[i].bld == b && ai_Chars[i].health > 0 &&
        ai_Chars[i].jobKind != HE_SPUK && ai_Chars[i].jobKind != HE_TREFFEN &&
        ai_Chars[i].jobKind != HE_HAUCH_DES_VERFALLS && ai_Chars[i].jobKind != HE_PAKT_MIT_DEM_TOD)
      list[n++] = i;
  }
  if (n < 2)
    return 0;
  return &ai_Chars[list[util_Random(n)]];
}
/* 0x48ff50, way 0 of the "Graveyard Owner" decide (ai_DecideGraveyardOwner): with money and a 0x1fc object in the graveyard, picks one of its characters and a partner chain for message 0x88 and a building of the partner */

int ai_DecideGraveyardOwner0(AICHAR *p, AIBLD *b, AIARG *o1, AIARG *o2) {
  AICHAR *c, *q;
  unsigned short id;
  int flags;

  flags = 0;
  o1->arg2 = 0;
  o1->ref2 = b->id;
  if (p->money < 4)
    return 0;
  if (!gm_Query(b->objList, 2, 0, ob_GARGOYLENKOPF, 6))
    return 0;
  c = ai_PickRandomBuildingChar(b);
  if (!c)
    return 0;
  if (he_FindEvent(2, 0, HE_SPUK, 3, b->id))
    return 0;
  flags = (0xf << 20) |
          (5 << 8); /* the partner flags 0xf00500 (bits 8, 10, 20..23) */
  if (!ai_PickPartnerChain(p, 1, &flags, 0, util_Random(0x20) + 32.0f, &id))
    return 0;
  q = &ai_Chars[id];
  if (q->bld2)
    o2->arg = q->bld2->id;
  else if (q->bld)
    o2->arg = q->bld->id;
  else {
    union {
      struct {
        unsigned int lo, hi;
      } s;
      __int64 q;
    } m;
    int x;

    x = -1;
    m.s.lo = 0x7b4c4a0;
    m.s.hi = 0;
    ai_PickActionBuilding(p, 0, m.q, 0, 100.0f, &x);
    if (x == -1)
      return 0;
    o2->arg = x;
  }
  o2->ref2 = q->netId;
  o2->ref = c->netId;
  o2->arg2 = 4;
  return 1;
}
/* 0x4900c0, way 0 of the "Graveyard Owner" execute: sends message 0x88 (flags 2) from the building to the character with the way's AIARG (ref2, ref, arg2, arg) */

int ai_ExecGraveyardOwner0(AICHAR *p, AIBLD *b, AIARG *unused, AIARG *o) {
  AIMSG msg;

  memset(&msg, 0, sizeof(msg));
  msg.type = HE_SPUK;
  msg.flags = 2;
  msg.to = p->netId;
  msg.fromId = b->id;
  msg.time = ai_Time_rec;
  msg.arg[1] = o->ref2;
  msg.arg[2] = o->ref;
  msg.arg[3] = o->arg2;
  msg.arg[0] = o->arg;
  msg.ids[0] = o->ref;
  cm_SendLongMessage(&msg);
  return 0x3d;
}
/* 0x490170, way 1 of the "Graveyard Owner" decide (ai_DecideGraveyardOwner): two random factors 2..4 whose product the money must cover, a 0x211 object in the graveyard and no event 0x90 of it pending; picks a building (mask 0x1a07c43b4) of the partner, else of its own; o2 = the two factors (arg, ref) and the building (ref2) */

int ai_DecideGraveyardOwner1(AICHAR *p, AIBLD *b, AIARG *o1, AIARG *o2) {
  unsigned int u1, u2;
  unsigned int n;
  int x;
  LARGE_INTEGER mask;

  u1 = util_Random(3);
  u2 = util_Random(3);
  o1->arg2 = 1;
  o1->ref2 = b->id;
  n = (u2 + 2) * (u1 + 2);
  if (n > (unsigned int)p->money)
    return 0;
  if (!gm_Query(b->objList, 2, 0, ob_NEKROMANTENTURM, 6))
    return 0;
  if (he_FindEvent(2, 0, HE_TREFFEN, 3, b->id))
    return 0;
  x = -1;
  mask.LowPart = 0xa07c43b4;
  mask.HighPart = 1;
  if (ai_Partner) {
    ai_PickActionBuilding(ai_Partner, 4, mask.QuadPart, 0, 100.0f, &x);
    if (x != -1)
      goto done;
  }
  if (!ai_PickActionBuilding(p, 6, mask.QuadPart, 0, util_Random(0x20) + 19.0f,
                             &x))
    return 0;
done:
  o2->arg = u2;
  o2->ref = u1;
  o2->ref2 = x;
  return 1;
}
/* 0x4902b0, way 1 of the "Graveyard Owner" execute: sends message 0x90 (flags 2) from the building to the character with the way's AIARG (ref2, ref, arg) */

int ai_ExecGraveyardOwner1(AICHAR *p, AIBLD *b, AIARG *unused, AIARG *o) {
  AIMSG msg;

  memset(&msg, 0, sizeof(msg));
  msg.type = HE_TREFFEN;
  msg.flags = 2;
  msg.to = p->netId;
  msg.fromId = b->id;
  msg.time = ai_Time_rec;
  msg.arg[1] = o->ref;
  msg.arg[2] = o->arg;
  msg.arg[0] = o->ref2;
  cm_SendLongMessage(&msg);
  return 0x3d;
}
/* 0x490350, way 2 of the "Graveyard Owner" decide (ai_DecideGraveyardOwner): with a 0x204 object in the graveyard and no event 0x89 of it pending, picks one of its characters and a partner chain for message 0x89 and a building of the partner (else one of the player's, mask 0x7b4c4a0) */

int ai_DecideGraveyardOwner2(AICHAR *p, AIBLD *b, AIARG *o1, AIARG *o2) {
  union {
    struct {
      unsigned int lo, hi;
    } s;
    __int64 q;
  } m;
  AICHAR *c, *q;
  int flags;
  unsigned short id;

  flags = 0;
  o1->arg2 = 2;
  o1->ref2 = b->id;
  if (!gm_Query(b->objList, 2, 0, ob_RUINEN, 6))
    return 0;
  c = ai_PickRandomBuildingChar(b);
  if (!c)
    return 0;
  if (he_FindEvent(2, 0, HE_HAUCH_DES_VERFALLS, 3, b->id))
    return 0;
  flags = (0xf << 20) | (5 << 8); /* the partner flags 0xf00500, as in way 0 */
  if (!ai_PickPartnerChain(p, 1, &flags, 0, util_Random(0x20) + 32.0f, &id))
    return 0;
  q = &ai_Chars[id];
  o2->ref2 = q->netId;
  o2->ref = c->netId;
  o2->arg2 = 4;
  if (q->bld2)
    o2->arg = q->bld2->id;
  else if (q->bld)
    o2->arg = q->bld->id;
  else {
    int x;

    x = -1;
    m.s.lo = 0x7b4c4a0;
    m.s.hi = 0;
    ai_PickActionBuilding(&ai_Chars[ai_PlayerId], 0, m.q, 0, 100.0f, &x);
    if (x == -1)
      return 0;
    o2->arg = x;
  }
  return 1;
}
/* 0x4904c0, way 2 of the "Graveyard Owner" execute: sends message 0x89 (flags 1) from the building to the character with the way's AIARG (ref2, ref, arg2, arg) */

int ai_ExecGraveyardOwner2(AICHAR *p, AIBLD *b, AIARG *unused, AIARG *o) {
  AIMSG msg;

  memset(&msg, 0, sizeof(msg));
  msg.type = HE_HAUCH_DES_VERFALLS;
  msg.flags = 1;
  msg.to = p->netId;
  msg.fromId = b->id;
  msg.time = ai_Time_rec;
  msg.arg[1] = o->ref2;
  msg.arg[2] = o->ref;
  msg.arg[3] = o->arg2;
  msg.arg[0] = o->arg;
  msg.ids[0] = o->ref;
  cm_SendLongMessage(&msg);
  return 0x3d;
}
/* 0x490570, decide of method 0x8a */

int ai_DecideGraveyardOwner3(AICHAR *p, AIBLD *b, AIARG *o1, AIARG *o2) {
  AICHAR *c;

  o1->arg2 = 3;
  o1->ref2 = b->id;
  if (!gm_Query(b->objList, 2, 0, ob_ENGELSSTATUE, 6))
    return 0;
  c = ai_PickRandomBuildingChar(b);
  if (!c)
    return 0;
  if (he_FindEvent(2, 0, HE_PAKT_MIT_DEM_TOD, 3, b->id))
    return 0;
  o2->ref = c->netId;
  return util_Random(3) == 0;
}
/* 0x490600, way 3 of the "Graveyard Owner" execute: sends message 0x8a (flag 1) from the building to the character with the way's AIARG (ref) */

int ai_ExecGraveyardOwner3(AICHAR *p, AIBLD *b, AIARG *unused, AIARG *o) {
  AIMSG msg;

  memset(&msg, 0, sizeof(msg));
  msg.type = HE_PAKT_MIT_DEM_TOD;
  msg.flags = 1;
  msg.to = p->netId;
  msg.fromId = b->id;
  msg.time = ai_Time_rec;
  msg.arg[0] = o->ref;
  msg.ids[0] = o->ref;
  cm_SendLongMessage(&msg);
  return 0x3d;
}
/* 0x490690, decide of the AI method "Graveyard Owner" (0x3d): for a character with a job in the title group 0xd and a graveyard (a building of mask 0x20000000), runs its four ways and takes the first that can act from a random start; returns 0x3d with o1 / o2 of that way, else 0 */

int ai_DecideGraveyardOwner(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIARG s1[4], s2[4];
  int r[4] = {0, 0, 0, 0};
  AIBLD *v;
  int x, i, n;
  LARGE_INTEGER mask;

  mask.LowPart = 0x20000000;
  mask.HighPart = 0;
  if (b)
    return 0;
  if (a != 0x3d && a != 0)
    return 0;
  if (p->kind == 3)
    return 0;
  if (!gm_TitleJob(p->id, 0xd))
    return 0;
  if (!ai_PickActionBuilding(p, 4, mask.QuadPart, 0, 100.0f, &x))
    return 0;
  gm_FindById(&v, 0, 0, x);
  if (!v)
    return 0;
  r[0] = ai_DecideGraveyardOwner0(p, v, &s1[0], &s2[0]);
  r[1] = ai_DecideGraveyardOwner1(p, v, &s1[1], &s2[1]);
  r[2] = ai_DecideGraveyardOwner2(p, v, &s1[2], &s2[2]);
  r[3] = ai_DecideGraveyardOwner3(p, v, &s1[3], &s2[3]);
  i = util_Random(4);
  n = 4;
  do {
    if (r[i]) {
      *o1 = s1[i];
      *o2 = s2[i];
      return 0x3d;
    }
    n--;
    i = (i + 1) % 4;
  } while (n != 0);
  return 0;
}
/* 0x490830, the execute callback of "Graveyard Owner" */

int ai_ExecGraveyardOwner(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIARG *a = s1;

  gm_FindById((AIBLD **)&s1, 0, 0, a->ref2);
  if (s1 != 0) {
    switch (a->arg2) {
    case 0:
      return ai_ExecGraveyardOwner0(p, (AIBLD *)s1, a, s2);
    case 1:
      return ai_ExecGraveyardOwner1(p, (AIBLD *)s1, a, s2);
    case 2:
      return ai_ExecGraveyardOwner2(p, (AIBLD *)s1, a, s2);
    case 3:
      return ai_ExecGraveyardOwner3(p, (AIBLD *)s1, a, s2);
    }
  }
  return 0;
}
/* 0x4908d0, the decide callback of "Handle Grave" */

int ai_DecideHandleGrave(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIBLD *bld;
  AICHAR *q;
  AIBLD *list[8];
  GVENTRY *r, *r2;
  int n, i, k, v, m, t2;

  r = 0;
  if (b != 0 || a != 0 || p->w050 == 0x7fff)
    return 0;
  if (ai_Time_rec.hour % 6 != p->netId % 6)
    return 0;
  if (ai_Time_rec.year % 3 != p->netId % 3)
    return 0;
  if (p->kind != 5) {
    q = gm_FindChar(p->relatives[0]);
    if (q != 0) {
      if (q->kind == 5)
        return 0;
      if (q->sex == 0 && ai_WorksForMaster(q) != 0)
        return 0;
    }
  }
  memset(list, 0, sizeof(list));
  bld = ai_lpBuildings;
  n = 0;
  for (i = 0; i < 256; i++, bld++) {
    if (bld->type != 0 && (bld->flags5a & 1) == 0 &&
        ai_BTypesPtr[bld->type].kind == gt_FRIEDHOF) {
      if (n < 8)
        list[n++] = bld;
      r = gv_FindEntry(p, bld, 0, gv_EntryHeldBy, 0xff);
      if (r != 0)
        break;
    }
  }
  if (r != 0) {
    if (r->size == 3)
      return 0;
    for (k = 3; k > r->size; k--) {
      r2 = gv_FindEntry(0, bld, 0, gv_EntryIsFree, k);
      if (r2 != 0) {
        v = gv_MovePrice(p, r->size, r2->size, &i);
        m = gm_CharCurrency(p, ai_OwnPlayer);
        if ((int)(m * 0.22f) <= v)
          return 0;
        o1->arg2 = 5;
        o1->ref2 = bld->id;
        o1->ref = r2->size;
        o1->arg = v;
        o2->ref = r->size;
        o2->arg2 = gv_EntryIndex(bld->yard, r);
        return 0x3e;
      }
    }
    return 0;
  }
  if (n == 0)
    return 0;
  if (util_Random(8) + p->age < 0x23)
    return 0;
  bld = list[util_Random(n)];
  r2 = gv_FindEntry(0, bld, 0, gv_EntryIsFree, 0xff);
  if (r2 == 0)
    return 0;
  {
    int t3;

    v = gv_LeasePrice(p, 0xff, r2->size, 1, &t3);
    m = gm_CharCurrency(p, ai_OwnPlayer);
  }
  if ((int)(m * 0.22f) < v)
    return 0;
  o1->arg2 = 4;
  o1->ref2 = bld->id;
  o1->ref = r2->size;
  o1->arg = v;
  return 0x3e;
}
/* 0x490b90, the execute callback of "Handle Grave": reserves the grave ai_DecideHandleGrave picked (kind 4), or moves the grave with its second entry (kind 5) */

int ai_ExecHandleGrave(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIARG *a = s1;

  gm_FindById((AIBLD **)&s1, 0, 0, a->ref2);
  if (s1 != 0) {
    if (a->arg2 == 4) {
      gv_OrderReserveGrave(p, (AIBLD *)s1, a->ref, 10, a->arg);
      return 0x3e;
    }
    if (a->arg2 == 5) {
      gv_OrderMoveGrave(p, a->ref, (AIBLD *)s1, s2->ref, s2->arg2, a->arg);
      return 0x3e;
    }
  }
  return 0;
}
/* 0x490c10, registers three actions */

int ai_RegisterGraveActions(int a) {
  AIACT act;

  AI_ZERO(&act, sizeof(act));
  act.id = 0x3d;
  strcpy(act.name, "Graveyard Owner");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideGraveyardOwner;
  act.exec = ai_ExecGraveyardOwner;
  act.flags = 0x1c3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3e;
  strcpy(act.name, "Handle Grave");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideHandleGrave;
  act.exec = ai_ExecHandleGrave;
  act.flags = 1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3f;
  strcpy(act.name, "Use Seance");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_SeanceDecide;
  act.exec = ai_SeanceExec;
  act.flags = 1;
  return am_RegisterMethod(&act, a) != 0;
}
