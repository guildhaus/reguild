/* rmsg.c -- the AI's message callbacks (G14MSG, m->type 0 .. 0x44): each one writes text 0x12e7 + type for a
   character and sends it (0x53dda0), named ai_Msg<effect> (a TypeNN suffix where siblings differ only by the slot).
   Run through the table ai_MsgCallbacks by ai_RunMessage (from the 8th day on). Its .data (the table) follows
   mission.c's literals; unit start and name are guesses (no module tag; could be the missions' tail). Names are
   ours. Ends before 0x4bb810, anm.c's first user of "anm:animals".
   Open: 0x4bb720 (posts random message types as AIMSG 0x42) / ai_NextRandom (LCG, seed ai_RandomSeed) may be anm.c's.
   unit of rea 8cef7d5b (src/game/unk_4b6480.c); boundaries in decl/text.dcl */
#include <string.h>
#include <windows.h>
#include "rmsg.h"
#include "ahm.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "txt_views.h"
#include "main.h"
#include "sv.h"
#include "tr.h"
#include "lc.h"
#include "amt_ai.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */
#define AI_PARTNER_FILTER_MINOR_SERVANT                                        \
  0x600c00 /* the ai_PassesPartnerFilter bits of the 0x15 / 0x16 messages: underage (0x400), office +0x166/+0x169 (0x800), kind 5 (0x200000) or works for a master (0x400000) */
#define AI_PARTNER_FILTER_MINOR_SERVANT_MALE                                   \
  0x600c01 /* as AI_PARTNER_FILTER_MINOR_SERVANT and a male candidate: bit 0 rejects sex 1 (AICHAR.sex 0 male / 1 female) */
#define GAPDATA __declspec(align(1)) unsigned char

/* 0x4b6480, message 0: c gets a reward of 1..3 % of 0x50a640 */

int ai_MsgRewardPct1to3(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf,
              strlen(buf) > 0x100 ? 0x100 < strlen(buf) : 0, 0x603, 0);
  return 0;
}
/* 0x4b6570, message 1: as 0x4b6480 (2..4 %), not for c->officeKind == 0x0e */

int ai_MsgRewardPct2to4(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->officeKind == 0x0e)
    return 0x400;
  k = util_Random(3) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6660, message 2: c gets 2..5 % of the worth of the first character (kind 3 / 4) that applied for an
   open office (state 3, applicants taken) of c's office column; the text gets the office's 0x253 + kind.
   The goto labels give the original's block layout (the shared 0x400 exit before the found body). */

int ai_MsgOfficeApplicantPayment(G14MSG *m) {
  AICHAR *c, *p;
  int i, j, n, v;
  double k;
  AMTREC r[6];
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->officeKind == 0)
    goto none;
  n = amt_KindColumn(c->officeKind);
  if (n == 0 || n >= 7)
    goto none;
  n = amt_GetColumnOffices(n, 6, r);
  if (n == 0)
    goto none;
  for (i = 0, p = 0; i < n; i++) {
    if (p != 0)
      goto found;
    if (r[i].state == 3 && r[i].cnt != 0) {
      for (j = 0; j < 768; j++) {
        if (ai_Chars[j].appliedOffice == r[i].kind &&
            (ai_Chars[j].kind == 3 || ai_Chars[j].kind == 4)) {
          p = &ai_Chars[j];
          break;
        }
      }
      if (p != 0)
        goto found;
    }
  }
none:
  return 0x400;
found:
  k = util_Random(4) + 2.0;
  v = (int)(gm_GetWorth(p->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, c->id,
             r[i].kind + 0x253, v);
  cm_SendMoveGoodsUnchecked(m->id, p->netId, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6830, message: c pays 1..3 % of 0x50a640 (not for officeKind 0x0e) */

int ai_MsgPayPct1to3(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->officeKind == 0x0e)
    return 0x400;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6920, message: c pays 1..4 % (not if 0x504ad0 of jobId is 7) */

int ai_MsgPayPct1to4(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (gm_TitleGroup(c->jobId) == 7)
    return 0x400;
  k = util_Random(4) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6a20, message 5: 2..5 %, with a number 3..8 in the text */

int ai_MsgRewardPct2to5(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(4) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, util_Random(6) + 3,
             v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6b10, message 6 and 8: 1..3 %, the same body as message 0 (the two table entries share it) */

int ai_MsgRewardPct1to3Type68(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6bf0, message: one of up to 12 buildings of the 0x501190(1, 5, 0x16) list is chosen (0x501190(1, 1, id)),
   c pays 2..6 % */

int ai_MsgPayForBuilding(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  int n, v;
  double k;
  int ids[12];
  char buf[0x400];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (b = gm_BuildQuery(1, 5, 0x16); b != 0 && n < 12; b = gm_BuildNext())
    ids[n++] = b->id;
  if (n == 0)
    return 0x400;
  gm_BuildQuery(1, 1, ids[util_Random(n)]);
  k = util_Random(5) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6d30, message: c pays 2..4 % */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_MsgPayForBuilding and ai_MsgPayPct2to4) are ours, the
   minimum that has the fitted key (368, 2): 72 stores through p, 2 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_rmsg_1(int *p, int a) {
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
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  p[37] = a;
  p[38] = a;
  p[39] = a;
  p[40] = a;
  p[41] = a;
  p[42] = a;
  p[43] = a;
  p[44] = a;
  p[45] = a;
  p[46] = a;
  p[47] = a;
  p[48] = a;
  p[49] = a;
  p[50] = a;
  p[51] = a;
  p[52] = a;
  p[53] = a;
  p[54] = a;
  p[55] = a;
  p[56] = a;
  p[57] = a;
  p[58] = a;
  p[59] = a;
  p[60] = a;
  p[61] = a;
  p[62] = a;
  p[63] = a;
  p[64] = a;
  p[65] = a;
  p[66] = a;
  p[67] = a;
  p[68] = a;
  p[69] = a;
  p[70] = a;
  p[71] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
}
#endif
int ai_MsgPayPct2to4(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(3) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6e10, message 10: c pays (1..2) * 1.25 % */

int ai_MsgPayPct125(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(2) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.0125);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b6ef0, message 11: c pays (2..4) / 120 */

int ai_MsgPayPctOver120(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  k = util_Random(3) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.008333333333333333);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}

static void ai_MsgNoOp(struct AICHAR *c);

/* 0x4b6fd0, message: c pays 1..3 % (not for officeKind 0x0e; with item 0x290 only 0x4b70f0, which does nothing) */
int ai_MsgPayPct1to3Type0c(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->officeKind == 0x0e)
    return 0x400;
  if (ai_InventoryHas(c, 0x290)) {
    ai_MsgNoOp(c);
    return 0x400;
  }
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b70f0, does nothing. static: the exe keeps this `ret` beside the identical d3io_NoopCallback (0x44ee40); LINK 6
   /OPT:ICF folds static COMDATs only with static ones (zlib's local tr_static_init and f3init's empty calls land here) */

static void ai_MsgNoOp(AICHAR *c) {}
/* 0x4b7100, message 0x0d: c pays 2..4 % of its worth (0x50a640), skipped with item 0x290 */

int ai_MsgPayPct2to4Type0d(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  k = util_Random(3) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7200, message 0x0e: c pays 1..2 % of its worth (0x50a640), skipped with item 0x290 and when the amount is above the worth */

int ai_MsgPayPct1to2Type0e(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  k = util_Random(2) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  if (v > gm_GetWorth(c->id))
    return 0;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7310, message 0x0f: c pays 1..4 % of its worth (0x50a640), skipped with item 0x290 and for title group 7 (gm_TitleGroup of jobId) */

int ai_MsgPayPct1to4Type0f(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  if (gm_TitleGroup(c->jobId) == 7)
    return 0x400;
  k = util_Random(4) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7430, message 0x10: c pays 1..4 % of its worth (0x50a640) when it holds an office (officeKind or secondOffice), skipped with item 0x290 */

int ai_MsgPayPct1to4OfficeType10(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->officeKind == 0 && c->secondOffice == 0)
    return 0x400;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  k = util_Random(4) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7550, message 0x11: c pays 1..3 % of its worth (0x50a640), with the building ai_PickActionBuilding finds (kind
   bit 0x400000) and its gm_FindById result in the text; skipped with item 0x290 and without a building */

int ai_MsgPayPct1to3BuildingType11(G14MSG *m) {
  AICHAR *c;
  double k;
  LARGE_INTEGER mask;
  int v;
  AIBLD *r;
  int o;
  char buf[0x200];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  mask.LowPart = 1 << 22; /* 0x400000: the building kind bit of the filter */
  mask.HighPart = 0;
  if (!ai_PickActionBuilding(c, 6, mask.QuadPart, 0, 100.0f, &o))
    return 0x400;
  if (!gm_FindById(&r, 0, 0, o))
    return 0x400;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, r, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b76b0, message: v = 1..2 % of 0x50a640 (not with item 0x290; types 0x12 and 0x13) */

int ai_MsgPayPct1to2Type1213(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  k = util_Random(2) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b77b0, message 0x14: c pays v = 1..3 % of its worth (0x50a640), a number 2..16 in the text,
   skipped with item 0x290 */

int ai_MsgPayPct1to3Count2to16Type14(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
             util_Random(0xf) + 2, v);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b78c0, message 0x15: c befriends a random character (ai_FindPartnersRandomWalk, filter bits 0x600c00,
   liking 0..100): c's relation to it rises by 4..10 (cm_SendRelations) */

int ai_MsgPartnerRelation4to10Type15(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  fl =
      AI_PARTNER_FILTER_MINOR_SERVANT; /* the partner filter bits of ai_PassesPartnerFilter */
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 0.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  n = util_Random(4) * 2 + 4;
  cm_SendRelations(c->netId, p->netId, n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b79c0, message 0x16: as 0x4b78c0 but only for a partner whose liking of c is 33..100; the relation rises
   by 6..14 */

int ai_MsgPartnerRelation6to14Type16(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  fl = AI_PARTNER_FILTER_MINOR_SERVANT;
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 33.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  n = util_Random(5) * 2 + 6;
  cm_SendRelations(c->netId, p->netId, n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7ac0, message 0x17: as 0x4b79c0 (liking 33..100) but the partner must be male, and the relation rises
   by 6..18 */

int ai_MsgPartnerRelation6to18Type17(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  fl = AI_PARTNER_FILTER_MINOR_SERVANT_MALE;
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 33.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  n = util_Random(7) * 2 + 6;
  cm_SendRelations(c->netId, p->netId, n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b7bc0, message 0x18: the holders of up to 16 buildings of the gm_BuildQuery(1, 5, 7) list (each once) get a
   6..12 relation gift from c (cm_SendRelations); c pays v = 2..5 % of its worth (0x50a640), skipped with item
   0x290 */

int ai_MsgBuildingOwnerRelationsType18(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  int n, i, j, r, v;
  double k;
  unsigned int ids[16];
  char buf[0x400];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 5, 7); b != 0 && n < 16; b = gm_BuildNext()) {
    if (b->owner != 0xffff)
      ids[n++] = ai_Chars[b->owner].netId;
  }
  if (n == 0)
    return 0x400;
  for (i = 0; i < n - 1; i++) {
    for (j = i + 1; j < n; j++) {
      if (ids[i] == ids[j])
        ids[j] = -1;
    }
  }
  for (i = 0; i < n; i++) {
    if (ids[i] != -1) {
      r = util_Random(4) * 2 + 6;
      cm_SendRelations(c->netId, ids[i], r, 1);
    }
  }
  k = util_Random(4) + 2.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  return 0;
}
/* 0x4b7d80, message 0x19, for a character c with secondOffice 0x1e..0x21: every character (not kind 6 / 7) of
   the same gm_TitleGroup gets a 1..8 relation gift from c (cm_SendRelations); c pays v = 1..4 % of its worth
   (0x50a640), the text carries 0x2a3 + secondOffice - 0x1e; skipped with item 0x290 */

int ai_MsgOfficeGroupRelationsType19(G14MSG *m) {
  AICHAR *c;
  int g, i, s, v;
  double k;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->secondOffice >= 0x1e && c->secondOffice <= 0x21 &&
      (g = gm_TitleGroup(c->jobId)) != 0 && !ai_InventoryHas(c, 0x290)) {
    for (i = 0; i < 768; i++) {
      if (ai_Chars[i].kind != 6 && ai_Chars[i].kind != 7 &&
          g == gm_TitleGroup(ai_Chars[i].jobId))
        cm_SendRelations(c->netId, ai_Chars[i].netId, util_Random(8) + 1, 1);
    }
    k = util_Random(4) + 1.0;
    v = (int)(gm_GetWorth(c->id) * k * 0.01);
    cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
    if (c->secondOffice == 0x1e)
      s = 0;
    else if (c->secondOffice == 0x1f)
      s = 1;
    else if (c->secondOffice == 0x20)
      s = 2;
    else if (c->secondOffice == 0x21)
      s = 3;
    else
      return 0x400;
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, s + 0x2a3, v);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    return 0;
  }
  return 0x400;
}
/* 0x4b7f40, message 0x1a: as 0x4b78c0 but c's relation to the random partner (liking 0..100) falls by 6..14;
   skipped with item 0x290 */

int ai_MsgPartnerRelationMinus6to14Type1a(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  fl = AI_PARTNER_FILTER_MINOR_SERVANT;
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 0.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  n = util_Random(5) * 2 + 6;
  cm_SendRelations(c->netId, p->netId, -n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, p->id,
             p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b8060, message 0x1b: as 0x4b78c0 but c's relation to the random partner (liking 0..100) falls by 10..38;
   skipped with item 0x290 */

int ai_MsgPartnerRelationMinus10to38Type1b(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  fl = AI_PARTNER_FILTER_MINOR_SERVANT;
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 0.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  if (p == 0)
    return 0x400;
  n = util_Random(15) * 2 + 10;
  cm_SendRelations(c->netId, p->netId, -n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b81a0, message 0x1c: as 0x4b78c0, negative (0..100, -4..-18; not with item 0x290) */

int ai_MsgPartnerRelationMinus4to18Type1c(G14MSG *m) {
  AICHAR *c, *p;
  unsigned short id;
  int fl, n;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  fl = AI_PARTNER_FILTER_MINOR_SERVANT;
  if (!ai_FindPartnersRandomWalk(c, 1, &fl, 0.0f, 100.0f, &id))
    return 0x400;
  p = &ai_Chars[id];
  n = util_Random(8) * 2 + 4;
  cm_SendRelations(c->netId, p->netId, -n, 1);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, p->id);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b82c0, message 0x1d: one of c's buildings (0x501190(1, 3, id), up to 8 of kind 1 / 2) and one of up to 6 characters
   working there (title set) are chosen; half the time a text and 0x4fca40 of p by -(0.1 .. 0.4 of p's 0x1c float)
   (not with item 0x290) */

int ai_MsgWorkerHealthLossType1d(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, k, i, x, y;
  void *a[8];
  char buf[0x200];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  k = 0;
  b = a[util_Random(n)];
  for (i = 0; i < 768 && k < 6; i++) {
    if (ai_Chars[i].kind != 0xffff && ai_Chars[i].bld == b &&
        ai_Chars[i].title != 0)
      a[k++] = &ai_Chars[i];
  }
  if (k != 0)
    p = a[util_Random(k)];
  if (b == 0 || p == 0)
    return 0x400;
  if (util_Random(2)) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, b,
               (p->sex ? 0x230 : 0x20d) + (unsigned char)p->title, p->id);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    x = (int)(p->f01c * 0.3);
    y = (int)(p->f01c * 0.1);
    gm_AddHealth(p->id, -(util_Random(x) + y));
  }
  return 0;
}
/* 0x4b84b0, message 0x1e: as 0x4b82c0, but only with more than 2 workers there; half the time a text and the worker
   p loses all its life (gm_AddHealth by -(p->f01c + 1)) (not with item 0x290) */

int ai_MsgWorkerKilledType1e(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, k, i, s, t;
  void *a[8];
  char buf[0x200];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  k = 0;
  b = a[util_Random(n)];
  for (i = 0; i < 768 && k < 6; i++) {
    if (ai_Chars[i].kind != 0xffff && ai_Chars[i].bld == b &&
        ai_Chars[i].title != 0)
      a[k++] = &ai_Chars[i];
  }
  if (k > 2) {
    s = util_Random(k);
    p = a[s];
    t = util_Random(k);
    while (t == s)
      t = util_Random(k);
  }
  if (b == 0 || p == 0)
    return 0x400;
  if (util_Random(2)) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, b,
               (p->sex ? 0x230 : 0x20d) + (unsigned char)p->title, p->id,
               p->id);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    gm_AddHealth(p->id, (int)-(p->f01c + 1.0f));
  }
  return 0;
}
/* 0x4b86c0, message 0x1f: as 0x4b82c0, but needs any worker (title set) in the chosen building; 0x4fca40 of c by
   -(0.05 .. 0.30 of c's 0x1c float) (not with item 0x290) */

int ai_MsgWorkerOwnHealthLossType1f(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  int n, i, w, x, y;
  void *a[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  w = -1;
  b = a[util_Random(n)];
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind != 0xffff && ai_Chars[i].bld == b &&
        ai_Chars[i].title != 0)
      w = i;
  }
  if (w == -1 || b == 0)
    return 0x400;
  if (util_Random(2)) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, b);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    x = (int)(c->f01c * 0.25);
    y = (int)(c->f01c * 0.05);
    gm_AddHealth(c->id, -(util_Random(x) + y));
  }
  return 0;
}
/* 0x4b8870, message 0x20: c (money at least 2..4) loses that much money (0x50cc50; not with item 0x290) */

int ai_MsgLoseMoney2to4Type20(G14MSG *m) {
  AICHAR *c;
  int s;
  char buf[0x200];

  s = util_Random(3) + 2;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  if (c->money < s)
    return 0x400;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, s);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  gm_SendMoneyDelta(c->netId, -s);
  return 0;
}
/* 0x4b8950, message 0x21: c gains 3..5 money (0x50cc50; the text gets 0x5085f0(1, ai_OwnPlayer) and the amount) */

int ai_MsgGainMoney3to5Type21(G14MSG *m) {
  AICHAR *c;
  int s;
  char buf[0x200];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  s = util_Random(3) + 3;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
             gm_PlayerFactor(1, ai_OwnPlayer), s);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  gm_SendMoneyDelta(c->netId, s);
  return 0;
}
/* 0x4b8a10, message 0x22: one of up to 8 jobs (0x53e400(1, 0, 0xf)) of c's carts whose ends (0xb0 / 0xb4, via
   0x4fea50) are 0x502520 buildings and one of kind 0x47; the cart's fill (byte 0x12) drops to 60..94 % (0x4c3c00),
   the text names the player of the 0x47 end (not with item 0x290) */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_MsgGainMoney3to5Type21 and ai_MsgCartFillDropType22) are ours, the
   minimum that has the fitted key (272, 14): 46 stores through p, 14 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_rmsg_2(int *p, int a) {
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
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  p[37] = a;
  p[38] = a;
  p[39] = a;
  p[40] = a;
  p[41] = a;
  p[42] = a;
  p[43] = a;
  p[44] = a;
  p[45] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
  gm_GoodBld[12] = a;
  gm_GoodBld[13] = a;
}
#endif
int ai_MsgCartFillDropType22(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n, r;
  unsigned char v;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    o = gm_FindObjectInst(j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if ((w != 0 && u != 0 && w->type == 0x47) || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  r = util_Random(n);
  j = js[r];
  o = os[r];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  v = (unsigned char)(o->fill * ((util_Random(0x23) + 0x3c) * 0.01f));
  cm_BeginFieldBlock(o, o->objId);
  cm_AddFieldDelta(1, 1, 0x12, &v);
  cm_SendFieldDeltas();
  if (w->type == 0x47)
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[w->playerSlot].name, ai_PlayerSlotsArr[0].name);
  else
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[0].name, ai_PlayerSlotsArr[u->playerSlot].name);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4b8c80, message 0x23: as 0x4b8a10, but the chosen job is stamped with the time (0x52), 0x4c5010 / 0x4c4c60 are told,
   and the text gets the value s of the cart and its 0x4ffe90 (2, 5, 6) goods (0x5087f0) */

int ai_MsgJobTime(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIOBJ *e;
  AIBLD *w, *u;
  int n, r, s;
  AIJOB *js[8];
  AIOBJ *os[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    o = gm_FindObjectInst(j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if ((w != 0 && u != 0 && w->type == 0x47) || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  r = util_Random(n);
  j = js[r];
  o = os[r];
  s = (int)gm_ItemPrice(o->id, o->fill);
  for (e = gm_Query(o->list, 2, 5, 6); e != 0; e = gm_QueryNext())
    s = (int)(gm_ItemPrice(e->id, o->fill) * e->count + s);
  j->end = ai_Time_rec;
  cm_SendMoveObject(-1, -1, o->objId);
  cm_SendExSetHE(-1, j);
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w != 0 && u != 0) {
    if (w->type == 0x47)
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[w->playerSlot].name, ai_PlayerSlotsArr[0].name, s);
    else
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[0].name, ai_PlayerSlotsArr[u->playerSlot].name, s);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  }
  return 0;
}
/* 0x4b8f70, message 0x24: one of up to 8 jobs (0x53e400(1, 0, 0xf)) of c's carts (0x4fea50 of 0xac) whose ends are
   0x502520 buildings, one of kind 0x47; the text names the player of that end */

int ai_MsgJobEndPlayerType24(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x800];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if (w->type == 0x47 || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w->type == 0x47)
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[w->playerSlot].name, ai_PlayerSlotsArr[0].name,
               ai_PlayerSlotsArr[0].name);
  else
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[0].name, ai_PlayerSlotsArr[u->playerSlot].name,
               ai_PlayerSlotsArr[u->playerSlot].name);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  return 0;
}
/* 0x4b9180, message 0x25: c pays 1..2 % of its worth (0x50a640); then as 0x24 (0x4b8f70), but the text names the
   player of the second end (skipped with item 0x290) */

int ai_MsgJobEndPayType25(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n, v;
  float k;
  AIJOB *js[8];
  AIOBJ *os[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if ((w != 0 && u != 0 && w->type == 0x47) || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  k = (util_Random(2) + 1.0f) * 0.01f;
  v = (int)(gm_GetWorth(c->id) * k);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w != 0 && u != 0) {
    if (w->type == 0x47)
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[0].name);
    else
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[u->playerSlot].name, v);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  }
  return 0;
}
/* 0x4b9420, message 0x26: as 0x24 (0x4b8f70) for jobs between two buildings without kind 0x47; the text gets both
   ends and 2..4 (skipped with item 0x290) */

int ai_MsgJobBothEndsType26(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n, s;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if ((w != 0 && u != 0 && w->type != 0x47) || u->type != 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  s = util_Random(3) + 2;
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w != 0 && u != 0) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, w, u, s);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  }
  return 0;
}
/* 0x4b9630, message 0x27: as 0x26 (0x4b9420), without any check against item 0x290 */
int ai_MsgJobBothEndsType27(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n, s;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if (w->type != 0x47 || u->type != 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  s = util_Random(3) + 2;
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w != 0 && u != 0) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, w, u, s);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  }
  return 0;
}
/* 0x4b9810, message without effect (the unused table slots) */

int ai_MsgUnusedSlot(G14MSG *m) { return 0x400; }
/* 0x4b9820, message 0x29: as 0x24 (0x4b8f70), the text also gets tomorrow's date (skipped with item 0x290) */

int ai_MsgJobEndDateType29(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n;
  AITIME t;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if ((u != 0 && w != 0 && w->type == 0x47) || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  t = ai_Time_rec;
  t.year++;
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w != 0 && u != 0) {
    if (w->type == 0x47)
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[w->playerSlot].name, ai_PlayerSlotsArr[0].name, &t,
                 ai_PlayerSlotsArr[0].name);
    else
      txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
                 ai_PlayerSlotsArr[0].name, ai_PlayerSlotsArr[u->playerSlot].name, &t,
                 ai_PlayerSlotsArr[u->playerSlot].name);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  }
  return 0;
}
/* 0x4b9ab0, message 0x2a: as 0x24 (0x4b8f70), the text also gets a 2..4 value */

int ai_MsgJobEndValueType2a(G14MSG *m) {
  AICHAR *c;
  AIJOB *j;
  AIOBJ *o;
  AIBLD *w, *u;
  int n, s;
  AIOBJ *os[8];
  AIJOB *js[8];
  char buf[0x200];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (j = he_FindEvent(1, 0, 0xf); j != 0 && n < 8; j = he_NextEvent()) {
    gm_FindById(0, &o, 0, j->u.id);
    if (o != 0 && o->fightSide == c->id) {
      gm_FindById(&u, 0, 0, j->id3);
      gm_FindById(&w, 0, 0, j->id2);
      if ((u != 0 && gm_IsHomeType(u)) || (w != 0 && gm_IsHomeType(w))) {
        if (w->type == 0x47 || u->type == 0x47) {
          js[n] = j;
          os[n] = o;
          n++;
        }
      }
    }
  }
  if (n == 0)
    return 0x400;
  s = util_Random(3) + 2;
  n = util_Random(n);
  j = js[n];
  o = os[n];
  gm_FindById(&w, 0, 0, j->id2);
  gm_FindById(&u, 0, 0, j->id3);
  if (w->type == 0x47)
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[w->playerSlot].name, ai_PlayerSlotsArr[0].name, s,
               ai_PlayerSlotsArr[0].name);
  else
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               ai_PlayerSlotsArr[0].name, ai_PlayerSlotsArr[u->playerSlot].name, s,
               ai_PlayerSlotsArr[u->playerSlot].name);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x5ef, 0);
  return 0;
}
/* 0x4b9cd0, message 0x2b: one worker p (kind 0, title set) of one of c's category-1 buildings b is picked, and
   when a 0..49 roll beats gm_Liking(c, p, 1) (the worker does not like c, and a building's AIMSG type 0x31
   stops whoever it names) c is told (text 0x12e7 + 0x2b) and p is told to stop working: an AIMSG type 0x31
   (fromId b->id, to c, arg[0] p, the receive side cm.c 0x4c9c10 runs ch_StopActions on "sp_<p>", ch.c's stop of
   the action). Skipped when c holds the item 0x290. As 0x4b84b0 (which hurts the worker instead). */

int ai_MsgWorkerStop(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, k, i;
  float f;
  void *a[8];
  char buf[0x200];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    if (gm_BuildingClass(b->type) == 1)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  k = 0;
  b = a[util_Random(n)];
  for (i = 0; i < 768 && k < 6; i++) {
    if (ai_Chars[i].kind == 0 && ai_Chars[i].bld == b && ai_Chars[i].title != 0)
      a[k++] = &ai_Chars[i];
  }
  if (k > 2)
    p = a[util_Random(k)];
  if (b == 0 || p == 0)
    return 0x400;
  f = gm_Liking(c->id, p->id, 1);
  if (util_Random(0x32) > f) {
    AIMSG msg;

    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               (p->sex ? 0x230 : 0x20d) + (unsigned char)p->title, p->id, b);
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    memset(&msg, 0, sizeof(msg));
    msg.type = 0x31;
    msg.flags = 1;
    msg.to = c->netId;
    msg.fromId = b->id;
    msg.time = ai_Time_rec;
    msg.arg[0] = p->netId;
    cm_SendLongMessage(&msg);
    return 0;
  }
  return 0x400;
}
/* 0x4b9f30, message 0x2c: a worker (kind 0) of one of c's buildings of kind 1 / 2 is named in the text */

int ai_MsgWorkerTitleType2c(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, k, i, t;
  void *a[8];
  char buf[0x200];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  k = 0;
  b = a[util_Random(n)];
  for (i = 0; i < 768 && k < 6; i++) {
    if (ai_Chars[i].kind == 0 && ai_Chars[i].bld == b && ai_Chars[i].title != 0)
      a[k++] = &ai_Chars[i];
  }
  if (k > 1)
    p = a[util_Random(k)];
  if (b == 0 || p == 0)
    return 0x400;
  t = (p->sex ? 0x230 : 0x20d) + (unsigned char)p->title;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, t, p->id, p->id,
             t);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4ba0c0, message 0x2e: frees the main object of one of c's class-1 / 2 buildings. One of those buildings is
   picked, and when at least 2 of its kind-0 workers (fewer than k231 + k232 of the building type) all have a
   gm_Liking (c, worker, 1) of at least a 0x19..0x2c roll, an AIMSG type 0x4a (free object) names the building
   (id, fromId, n), c, the object gm_BuildingMainObject (0x501b50) gives and the news text 0x12e7 + 0x2e, to the
   local player ai_PlayerId; the receive side (cm.c 0x4cbb90) finds that object and frees it (f3gm.c 0x5034b0).
   The three 0x400 guards share one exit: the goto none keeps that block last, as in the original. */

int ai_MsgFreeBuildingObjectType2e(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  AIBTYPE *t;
  AIOBJ *e;
  int n, k, i, r;
  void *a[8];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    goto none;
  k = 0;
  r = util_Random(0x14) + 0x19;
  b = a[util_Random(n)];
  t = &ai_BTypesPtr[b->type];
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 0 && ai_Chars[i].bld == b) {
      if (gm_Liking(c->id, i, 1) < r)
        goto none;
      if (++k >= t->k231 + t->k232)
        goto none;
    }
  }
  if (k >= 2) {
    AIMSG msg;

    e = gm_BuildingMainObject(b);
    memset(&msg, 0, sizeof(msg));
    msg.type = 0x4a;
    msg.fromId = b->id;
    msg.flags = 1;
    msg.n = msg.fromId;
    msg.to = ai_Chars[ai_PlayerId].netId;
    msg.time = ai_Time_rec;
    /* the text id at 0x64 is the message's 16-bit news text field (freeBuilding.textId) */
    msg.freeBuilding.textId = m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS;
    msg.car = c->netId;
    msg.ch = e->objId;
    cm_SendLongMessage(&msg);
    return 0;
  }
none: /* the guards share this one 0x400 exit, as in the original */
  return 0x400;
}
/* 0x4ba2d0, message 0x2f: the first worker of kind 1 in one of c's buildings of kind 1 gains 5..14 of skill 0x81
   (up to 0xfc) through 0x4c6020 */

int ai_MsgWorkerAddSkillType2f(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, i, s;
  void *a[8];
  char buf[0x100];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    if (gm_BuildingClass(b->type) == 1)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  b = a[util_Random(n)];
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 1 && ai_Chars[i].bld == b) {
      p = &ai_Chars[i];
      break;
    }
  }
  if (b == 0 || p == 0)
    return 0x400;
  s = 0xfc - p->sk81;
  if (s <= 0)
    return 0x400;
  cm_SendAddSkill(p->netId, 1, (signed char)min(s, util_Random(10) + 5));
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, 0x16b8, p->id, b);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4ba470, message 0x30: as 0x2f (0x4ba2d0), the worker loses 5..14 of skill 0x81 (skipped with item 0x290) */

int ai_MsgWorkerLoseSkillType30(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, i, s;
  void *a[8];
  char buf[0x100];

  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    if (gm_BuildingClass(b->type) == 1)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  b = a[util_Random(n)];
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 1 && ai_Chars[i].bld == b) {
      p = &ai_Chars[i];
      break;
    }
  }
  if (b == 0 || p == 0)
    return 0x400;
  s = p->sk81;
  if (s <= 0)
    return 0x400;
  cm_SendAddSkill(p->netId, 1, -(signed char)min(s, util_Random(10) + 5));
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id, b, p->id,
             0x16b8);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4ba630, message 0x31: one of c's buildings of kind 1 / 2 gets item 0x134 / 0x135 (cm_SendExSellObject); the text
   names one of up to 16 characters (not kind 6 / 7, below 10) of one half of ai_Chars, none found: nothing happens
   (the reverse direction finds nobody); sent with he_MessageBoxQuickjump. @original the reverse-direction test
   stands in each half's arm (both arms start `mov edi,1; push 2`, hoisted before the half test) */

int ai_MsgBuildingGetsItemType31(G14MSG *m) {
  AICHAR *c, *p;
  AIBLD *b;
  int n, k, i, lo, hi, d;
  void *a[16];
  char buf[0x100];

  k = 0;
  n = 0;
  p = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n == 0)
    return 0x400;
  b = a[util_Random(n)];
  if (util_Random(2)) {
    d = 1;
    lo = 0;
    hi = 0x180;
    if (util_Random(2)) {
      hi = 0;
      lo = 0x180;
      d = -1;
    }
  } else {
    d = 1;
    lo = 0x180;
    hi = 0x300;
    if (util_Random(2)) {
      hi = 0;
      lo = 0x180;
      d = -1;
    }
  }
  for (i = lo; i < hi; i += d) {
    if (ai_Chars[i].kind != 6 && ai_Chars[i].kind != 7 &&
        ai_Chars[i].kind < 10 && ai_Chars[i].id != 0xffff) {
      a[k++] = &ai_Chars[i];
      if (k == 16)
        break;
    }
  }
  if (k != 0)
    p = a[util_Random(k)];
  if (b == 0 || p == 0)
    return 0x400;
  cm_SendExSellObject(b->id, -1, util_Random(2) + 0x134, 1, ai_OwnPlayer, 0);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, p->id);
  he_MessageBoxQuickjump(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603,
                         b->id, -1, 0, 0);
  return 0;
}
/* 0x4ba840, takes a share f of the goods (0x4ffe90 (1, 5) list, more than 1 each) of the object (2, 6, 0, 0x2a) of
   one of c's buildings of kind 1 / 2 (0x4c4880 to -1); *id = the building; 0: none */

int ai_SellBuildingGoodsShare(AICHAR *c, int *id, float f) {
  AIBLD *b;
  AIOBJ *o, *e;
  int n, k, i, v;
  void *a[12];

  n = 0;
  for (b = gm_BuildQuery(1, 3, c->id); b != 0 && n < 8; b = gm_BuildNext()) {
    i = gm_BuildingClass(b->type);
    if (i == 1 || i == 2)
      a[n++] = b;
  }
  if (n != 0) {
    k = 0;
    b = a[util_Random(n)];
    *id = b->id;
    o = gm_Query(b->objList, 2, 6, k, 0x2a);
    if (o != 0) {
      for (e = gm_Query(o->list, 1, 5); e != 0 && k < 12; e = gm_QueryNext())
        a[k++] = e;
      if (k != 0) {
        for (i = 0; i < k; i++) {
          e = a[i];
          v = e->count;
          if (v > 1) {
            v = (int)(v * f);
            if (v < 1)
              v = 1;
            cm_SendExSellObject(-1, o->objId, e->id, v, ai_OwnPlayer, 0);
          }
        }
        return 1;
      }
    }
  }
  return 0;
}
/* 0x4ba970, message: 0x4ba840 takes 13..25 % of the goods of one of c's buildings; the text names its 0x501190
   (1, 1, id) entry and the share in % (not with item 0x290) */

int ai_MsgTakeBuildingGoodsPct13to25Type32(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  float f;
  int id;
  char buf[0x200];

  f = (float)((util_Random(0xd) + 13.0) * 0.01);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (!ai_InventoryHas(c, 0x290) && ai_SellBuildingGoodsShare(c, &id, f) &&
      (b = gm_BuildQuery(1, 1, id)) != 0) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, b,
               (int)(f * 100.0f));
    he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
    return 0;
  }
  return 0x400;
}
/* 0x4baa80, message: as 0x4ba970 (5..19 %), sent with 0x53dee0 and the building */

int ai_MsgTakeBuildingGoodsPct5to19Type33(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  float f;
  int id;
  char buf[0x200];

  f = (float)((util_Random(0xf) + 5.0) * 0.01);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (!ai_InventoryHas(c, 0x290) && ai_SellBuildingGoodsShare(c, &id, f) &&
      (b = gm_BuildQuery(1, 1, id)) != 0) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, b,
               (int)(f * 100.0f));
    he_MessageBoxQuickjump(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603,
                           b->id, -1, 0, 0);
    return 0;
  }
  return 0x400;
}
/* 0x4baba0, message: as 0x4baa80 (5..24 %, the share first in the text) */

int ai_MsgTakeBuildingGoodsPct5to24Type34(G14MSG *m) {
  AICHAR *c;
  AIBLD *b;
  float f;
  int id;
  char buf[0x200];

  f = (float)((util_Random(0x14) + 5.0) * 0.01);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (!ai_InventoryHas(c, 0x290) && ai_SellBuildingGoodsShare(c, &id, f) &&
      (b = gm_BuildQuery(1, 1, id)) != 0) {
    txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
               (int)(f * 100.0f), b);
    he_MessageBoxQuickjump(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603,
                           b->id, -1, 0, 0);
    return 0;
  }
  return 0x400;
}
/* 0x4bacc0, message 0x38: unless a 0..255 roll is below c's luck (skill 0x82) and unless c holds item 0x290, one
   of up to 6 goods of c's inventory (gm_Query (1, 5), not the goods of type 9) is lost: cm_SendExSellObject with
   -1 as the buyer (cm.c 0x4c70b0 moves the item from data[4] = c to data[0] = -1) and the news text 0x9a8 + 2 *
   the good names it */

int ai_MsgLoseGood(G14MSG *m) {
  AICHAR *c;
  AIOBJ *e;
  int n;
  void *a[6];
  char buf[0x100];

  n = 0;
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (util_Random(0x100) < (unsigned short)c->sk82)
    return 0x400;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  for (e = gm_Query(c->inventory, 1, 5); e != 0 && n < 6; e = gm_QueryNext()) {
    if (ai_Goods[e->id].type != 9)
      a[n++] = e;
  }
  if (n == 0)
    return 0x400;
  e = a[util_Random(n)];
  cm_SendExSellObject(-1, c->netId, e->id, 1, ai_OwnPlayer, 0);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, e->id * 2 + 0x9a8);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bae20, message (if 0..255 is not above c's skill 0x82): c gets 1..3 % of 0x50a640 */

int ai_MsgRewardPct1to3Skill82Type39(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x800];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (util_Random(0x100) > (unsigned short)c->sk82)
    return 0x400;
  k = util_Random(3) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  cm_SendMoveGoodsUnchecked(m->id, -1, ai_OwnPlayer, v);
  return 0;
}
/* 0x4baf30, message: c gains 8..24 of one of the skills 0x80..0x84 (up to 0xfc) through 0x4c6020 */

int ai_MsgAddSkill8to24Type3a(G14MSG *m) {
  AICHAR *c;
  int s, d;
  char buf[0x100];

  s = util_Random(5);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  d = 0xfc - c->skills[s];
  if (d <= 0)
    return 0x400;
  cm_SendAddSkill(c->netId, s, (signed char)min(d, util_Random(0x11) + 8));
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, s + 0x16b7);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb030, message: c loses 6..17 of one of the skills 0x80..0x84 (not with item 0x290) */

int ai_MsgLoseSkill6to17Type3b(G14MSG *m) {
  AICHAR *c;
  int s, d;
  char buf[0x100];

  s = util_Random(5);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  d = c->skills[s];
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  if (d <= 0)
    return 0x400;
  cm_SendAddSkill(c->netId, s, -(signed char)min(d, util_Random(0xc) + 6));
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, s + 0x16b7);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb150, message type 0x3c for an ailing character c (its ailment counters v02c not 0): c pays 1..4 % of 0x50a640 */

int ai_MsgPayPct1to4Type3c(G14MSG *m) {
  AICHAR *c;
  double k;
  int v;
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->ailments == 0)
    return 0x400;
  k = util_Random(4) + 1.0;
  v = (int)(gm_GetWorth(c->id) * k * 0.01);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  return 0;
}
/* 0x4bb250, message type 0x3d for an ailing character c (its ailment counters v02c not 0, as type 0x3c): the
   text 0x12e7 + type with 0x4c + the season (gm_Season) of the calendar record gm_ClockToDate makes of the game
   clock; 0x400 when c has no ailment */

int ai_MsgSeasonAilingType3d(G14MSG *m) {
  AICHAR *c;
  AITIME t;
  GMDATE d; /* the calendar record gm_ClockToDate fills */
  char buf[0x100];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (c->ailments == 0)
    return 0x400;
  t = ai_Time_rec;
  gm_ClockToDate(&t, &d);
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS,
             gm_Season(&d) + 0x4c);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb330, message 0x3e: c (not holding item 0x290) catches a minor disease (gm_CatchMinorDisease; nothing caught
   is 0x400) and pays 1..5 times the player factor; the text gets the amount */

int ai_MsgPayMinorDisease(G14MSG *m) {
  AICHAR *c;
  int v;
  char buf[0x400];

  v = gm_PlayerFactor(util_Random(5) + 1, ai_OwnPlayer);
  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  if (!gm_CatchMinorDisease(c))
    return 0x400;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS, v);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  cm_SendMoveGoodsUnchecked(-1, m->id, ai_OwnPlayer, v);
  return 0;
}
/* 0x4bb430, message 0x3f: c (not holding item 0x290) catches one of the upper diseases 5..8; 0x400 when none is
   caught */

int ai_MsgCatchUpperDisease(G14MSG *m) {
  AICHAR *c;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (ai_InventoryHas(c, 0x290))
    return 0x400;
  if (!gm_CatchUpperDisease(c))
    return 0x400;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb4f0, message 0x40: c cures one of the minor diseases 2..5; 0x400 when none is cured */

int ai_MsgCureMinorDisease(G14MSG *m) {
  AICHAR *c;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (!gm_CureMinorDisease(c))
    return 0x400;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb590, message 0x41: c cures one of the upper diseases 5..8; 0x400 when none is cured */

int ai_MsgCureUpperDisease(G14MSG *m) {
  AICHAR *c;
  char buf[0x400];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  if (!gm_CureUpperDisease(c))
    return 0x400;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb630, message 0x42 .. 0x44: the text only (the news of c), no effect */

int ai_MsgNewsOnly(G14MSG *m) {
  AICHAR *c;
  char buf[0x200];

  c = gm_FindChar(m->id);
  if (c == 0)
    return 1;
  txt_Format(buf, m->type + TXT_ZF_PERS_GELDPLUS_STEUERPLUS);
  he_ShowNews(c->netId, c->netId, buf, strlen(buf) > 0x100, 0x603, 0);
  return 0;
}
/* 0x4bb6c0, runs the message m through ai_MsgCallbacks (from the 8th day on): -1 without m, 0x400 without its
   character or with heldRounds set, -2 for an unknown type */

int ai_RunMessage(G14MSG *m) {
  AICHAR *c;

  if (ai_Time_rec.year < 8)
    return 0;
  if (m == 0)
    return -1;
  c = gm_FindChar(m->id);
  if (c == 0 || c->heldRounds > 0)
    return 0x400;
  if (m->type < 0x45)
    return ai_MsgCallbacks[m->type](m);
  return -2;
}

int ai_MsgNothingType2d(
    G14MSG *
        m); /* the unlinked callback of message 0x2d at the end (sv_ReturnZero in the exe) */

/* clang-format off */
G14CB ai_MsgCallbacks[0x45] = {                                                     /* 0x602570 */
    ai_MsgRewardPct1to3, ai_MsgRewardPct2to4, ai_MsgOfficeApplicantPayment, ai_MsgPayPct1to3,
    ai_MsgPayPct1to4, ai_MsgRewardPct2to5, ai_MsgRewardPct1to3Type68, ai_MsgPayForBuilding,
    ai_MsgRewardPct1to3Type68, ai_MsgPayPct2to4, ai_MsgPayPct125, ai_MsgPayPctOver120,
    ai_MsgPayPct1to3Type0c, ai_MsgPayPct2to4Type0d, ai_MsgPayPct1to2Type0e, ai_MsgPayPct1to4Type0f,
    ai_MsgPayPct1to4OfficeType10, ai_MsgPayPct1to3BuildingType11, ai_MsgPayPct1to2Type1213, ai_MsgPayPct1to2Type1213,
    ai_MsgPayPct1to3Count2to16Type14, ai_MsgPartnerRelation4to10Type15, ai_MsgPartnerRelation6to14Type16, ai_MsgPartnerRelation6to18Type17,
    ai_MsgBuildingOwnerRelationsType18, ai_MsgOfficeGroupRelationsType19, ai_MsgPartnerRelationMinus6to14Type1a, ai_MsgPartnerRelationMinus10to38Type1b,
    ai_MsgPartnerRelationMinus4to18Type1c, ai_MsgWorkerHealthLossType1d, ai_MsgWorkerKilledType1e, ai_MsgWorkerOwnHealthLossType1f,
    ai_MsgLoseMoney2to4Type20, ai_MsgGainMoney3to5Type21, ai_MsgCartFillDropType22, ai_MsgJobTime,
    ai_MsgJobEndPlayerType24, ai_MsgJobEndPayType25, ai_MsgJobBothEndsType26, ai_MsgJobBothEndsType27,
    ai_MsgUnusedSlot, ai_MsgJobEndDateType29, ai_MsgJobEndValueType2a, ai_MsgWorkerStop,
    ai_MsgWorkerTitleType2c, ai_MsgNothingType2d, ai_MsgFreeBuildingObjectType2e, ai_MsgWorkerAddSkillType2f,
    ai_MsgWorkerLoseSkillType30, ai_MsgBuildingGetsItemType31, ai_MsgTakeBuildingGoodsPct13to25Type32, ai_MsgTakeBuildingGoodsPct5to19Type33,
    ai_MsgTakeBuildingGoodsPct5to24Type34, ai_MsgUnusedSlot, ai_MsgUnusedSlot, ai_MsgUnusedSlot,
    ai_MsgLoseGood, ai_MsgRewardPct1to3Skill82Type39, ai_MsgAddSkill8to24Type3a, ai_MsgLoseSkill6to17Type3b,
    ai_MsgPayPct1to4Type3c, ai_MsgSeasonAilingType3d, ai_MsgPayMinorDisease, ai_MsgCatchUpperDisease,
    ai_MsgCureMinorDisease, ai_MsgCureUpperDisease, ai_MsgNewsOnly, ai_MsgNewsOnly,
    ai_MsgNewsOnly
};
/* clang-format on */
unsigned int ai_RandomSeed = 0; /* 0x6f0730, random seed of the messages */

unsigned int ai_NextRandom(unsigned int n);

/* 0x4bb720, posts 0..n random messages for character id (AIMSG type 0x42, aiMsg.car = id and aiMsg.type = a random
   message type 0 .. 0x44); returns the number; reseeds ai_RandomSeed with timeGetTime() */
int ai_PostRandomMessages(int n, int id) {
  int k, i;
  AIMSG msg;

  k = ai_NextRandom(n + 1);
  ai_RandomSeed = timeGetTime();
  memset(&msg, 0, sizeof(msg));
  msg.type = 0x42;
  msg.to = id;
  msg.fromId = -1;
  msg.time = ai_Time_rec;
  msg.flags = 1;
  for (i = k; i > 0; i--) {
    msg.aiMsg.type = ai_NextRandom(0x45);
    msg.aiMsg.car = id;
    cm_SendLongMessage(&msg);
  }
  return k;
}
/* 0x4bb7d0, a random number below n (LCG ai_RandomSeed; 0 for n 0) */

unsigned int ai_NextRandom(unsigned int n) {
  if (n == 0)
    return 0;
  ai_RandomSeed = ai_RandomSeed * 0x41c64e6d + 0x3039;
  return (*((unsigned short *)&ai_RandomSeed + 1) % 0x7fffu) % n;
}

/* unlinked: the callback of message 0x2d, which does nothing and returns 0; LINK folds it (/OPT:ICF) into sv_ReturnZero,
   0x52a040, where the original's ai_MsgCallbacks[0x2d] points */
int ai_MsgNothingType2d(G14MSG *m) { return 0; }
