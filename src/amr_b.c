/* amr_b.c -- The AI action callbacks (decide, execute, evaluate) and their registration. */
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "am.h"
#include "amr.h"
#include "amr_b.h"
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
extern AICHAR ai_DuelOpponent;
extern char ai_aDataPathname[608];
extern char ai_ActionIniPathTbl[260];
extern int ai_EvaluationDepth;
extern AIACT ai_Actions [0x49];
extern int ai_EvalStack [73];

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

extern const AIREC10 ai_TortureInstruments[7];

/* unit split: the declarations of amr before the moved functions */
#undef AM_WRITE
#undef AM_READ

/* unit split: the definitions of amr the functions of amr_b use */
void ai_RollStudyOffers(AICHAR *ch, AISTUDYOFFER *out);
int am_RegisterMethod(AIACT *a, int ini);
int ai_ChooseSubAction(int kind, int id, int c, AIARG *o1, AIARG *o2);
int ai_DummyHealthExec(AICHAR *p, AIARG *s1, AIARG *s2);
int ai_UpgradeResidenceExec(AICHAR *p, AIARG *s1, AIARG *s2);
int ai_UpgradeBusinessExec(AICHAR *p, AIARG *s1, AIARG *s2);
int ai_MayorUpgradeExec(AICHAR *p, AIARG *s1, AIARG *s2);

/* 0x495ce0, executes the current action of character i and applies its need weights */

int ai_ExecuteAction(int i) {
  AICHAR *p = &ai_Chars[i];
  unsigned char msg;
  int k;

  if (p->act != 0 && ai_Actions[p->act].exec != 0 &&
      ai_Actions[p->act].exec(p, &p->arg1, &p->arg2) != 0) {
    ai_BeginNeedBlock(p);
    for (k = 0; k < 4; k++) {
      if (ai_Actions[p->prev].w1[k].k < 14)
        ai_AddNeedDelta(ai_Actions[p->prev].w1[k].k,
                        ai_Actions[p->prev].w1[k].w * -0.5f);
    }
    for (k = 0; k < 4; k++) {
      if (ai_Actions[p->act].w1[k].k < 14)
        ai_AddNeedDelta(ai_Actions[p->act].w3[k].k,
                        ai_Actions[p->act].w3[k].w * -0.5f);
    }
    if (p->prev == p->act) {
      ai_AddNeedDelta(13, 500.0f);
      if (ai_Partner != 0 && ai_Partner->netId == (unsigned int)p->partner) {
        msg = 2;
        cm_BeginFieldBlock(p, p->netId);
        cm_AddFieldValues(1, 1, AI_FIELD(AICHAR, b215), &msg);
        cm_SendFieldDeltas();
      }
    } else {
      ai_AddNeedDelta(13, 250.0f);
      if (ai_Partner != 0 && ai_Partner->netId == (unsigned int)p->partner) {
        msg = 1;
        cm_BeginFieldBlock(p, p->netId);
        cm_AddFieldValues(1, 1, AI_FIELD(AICHAR, b215), &msg);
        cm_SendFieldDeltas();
      }
    }
    ai_SendNeedBlock();
    memmove(ai_Actions[p->act].w3, ai_Actions[p->act].w1, sizeof(ai_Actions[p->act].w3));
    return 1;
  }
  if (ai_Partner != 0 && ai_Partner->netId == (unsigned int)p->partner) {
    msg = 3;
    cm_BeginFieldBlock(p, p->netId);
    cm_AddFieldValues(1, 1, AI_FIELD(AICHAR, b215), &msg);
    cm_SendFieldDeltas();
  }
  return 0;
}

/* ---- 0x495ee0..0x497490 ---- */

/* 0x495ee0, rolls the daily flags of every kind-3 character: bit 1 of flags1e8 (0x1e8) is always set,
   bits 2, 4, 8 and 0x10 are drawn at random, and the word is sent to the players (cm_BeginFieldBlock /
   cm_AddFieldDelta); bits 2, 4 and 8 gate that character's leisure actions (am.c 0x4960b0, 0x4965b0) */
void ai_RollCharFlags(void) {
  AICHAR *c;
  unsigned int f;
  int i;

  f = AI_CHF3_ROLLED;
  for (i = 0; i < 768; i++) {
    c = &ai_Chars[i];
    if (c->kind == AICHAR_CITIZEN) {
      f |= util_Random(2) ? AI_CHF3_MAY_FOUL : 0;
      f |= util_Random(3) ? AI_CHF3_MAY_DEFAME : 0;
      f |= util_Random(3) ? AI_CHF3_MAY_TRAIN3 : 0;
      f |= util_Random(2) ? 0x10 : 0;
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldDelta(4, 1, AI_FIELD(AICHAR, flags1e8), &f);
      cm_SendFieldDeltas();
    }
  }
}
/* 0x495fa0, decide of the dummy action "DummyRechtschaffenheit" (6): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 6, else 0 */

int ai_DecideDummyRighteousness(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b ? 0 : 6;
}
/* 0x495fc0, execute of the dummy action "DummyRechtschaffenheit" (6): returns the action id 6, no other effect */

int ai_ExecuteDummyRighteousness(AICHAR *p, AIARG *s1, AIARG *s2) { return 6; }
/* 0x495fd0, decide of the dummy action "DummySicherheit" (7): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 7, else 0 */

int ai_DecideDummySafety(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b ? 0 : 7;
}
/* 0x495ff0, execute of the dummy action "DummySicherheit" (7): returns the action id 7, no other effect */

int ai_ExecuteDummySafety(AICHAR *p, AIARG *s1, AIARG *s2) { return 7; }
/* 0x496000, decide of the dummy action "DummyFortpflanzung" (8): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 8, else 0 */

int ai_DecideDummyProcreation(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b ? 0 : 8;
}
/* 0x496020, execute of the dummy action "DummyFortpflanzung" (8): returns the action id 8, no other effect */

int ai_ExecuteDummyProcreation(AICHAR *p, AIARG *s1, AIARG *s2) { return 8; }
/* 0x496030, decide of the dummy action "DummyUnversehrtheit" (1): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 1, else 0 */

int ai_DecideDummyHealth(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b == 0;
}
/* 0x496050, decide of the dummy action "DummyBeruf" (2): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 2, else 0 */

int ai_DecideDummyJob(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b ? 0 : 2;
}
/* 0x496070, execute of the dummy action "DummyBeruf" (2): returns the action id 2, no other effect */

int ai_ExecuteDummyJob(AICHAR *p, AIARG *s1, AIARG *s2) { return 2; }
/* 0x496080, decide of the dummy action "DummyVergnuegen" (3): with no sub-action running (a == 0)
   and b == 0 it offers its own action id 3, else 0 */

int ai_DecideDummyPleasure(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  if (a)
    return 0;
  return b ? 0 : 3;
}
/* 0x4960a0, execute of the dummy action "DummyVergnuegen" (3): returns the action id 3, no other effect */

int ai_ExecuteDummyPleasure(AICHAR *p, AIARG *s1, AIARG *s2) { return 3; }
/* 0x4960b0, decide of action 4: a random affordable skill below 252 to train (o1 kind 0xe, ref the skill, arg2 the price), else first the building it needs */

int ai_DecideTrainSkill(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  ORDMSG q;
  float w[5];
  unsigned int cnt[5], n[5];
  int ids[5], valid[5];
  float f, fb;
  unsigned int i;
  int count, k, v, id, r;

  count = 5;
  ids[0] = 0x3a;
  ids[1] = 0x1a;
  ids[2] = 0x17;
  ids[3] = 0x18;
  ids[4] = 0x19;
  if (b)
    return 0;
  if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
    AIARG s1, s2;

    s1.kind = 0;
    s1.ref = 0;
    s1.arg = 0;
    s1.fvalue = 0.66f;
    s2.kind = 0;
    s2.ref = 0;
    s2.arg = 0;
    r = ai_ChooseSubAction(4, p->id, 1, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  if (he_FindEvent(2, 2, p->id, 0, HE_TALENT_SPIELER))
    return 0;
  if (o1->kind == 0xe) {
    memset(&q, 0, sizeof(q));
    k = o1->ref;
    q.kind = 1;
    f = (ord_DispatchOrder(ids[k], p, &q) & 2) ? -1.0f : 0.0f;
    if (p->skills[k] < 42)
      v = 1;
    else if (p->skills[k] < 84)
      v = 2;
    else if (p->skills[k] < 126)
      v = 4;
    else if (p->skills[k] < 168)
      v = 6;
    else if (p->skills[k] < 210)
      v = 9;
    else
      v = 12;
    v = (int)(v + f);
    if (v < p->money)
      return 0;
    if (p->skills[k] == 252.0f)
      return 0;
    o1->arg2 = v;
    return 4;
  }
  for (i = 0; i < 5; i++) {
    memset(&q, 0, sizeof(q));
    q.kind = 1;
    valid[i] = 1;
    cnt[i] = ord_GetRatingByte(i);
    if (!cnt[i])
      cnt[i] = 252;
    f = (ord_DispatchOrder(ids[i], p, &q) & 2) ? -1.0f : 0.0f;
    if (p->skills[i] < 42)
      n[i] = 1;
    else if (p->skills[i] < 84)
      n[i] = 2;
    else if (p->skills[i] < 126)
      n[i] = 4;
    else if (p->skills[i] < 168)
      n[i] = 6;
    else if (p->skills[i] < 210)
      n[i] = 9;
    else
      n[i] = 12;
    n[i] = (int)(n[i] + f);
    if (n[i] > p->money) {
      valid[i] = 0;
      count--;
    } else {
      fb = p->skills[i];
      if (fb == 252.0f) {
        valid[i] = 0;
        count--;
      } else
        w[i] = fb / cnt[i];
    }
  }
  if (!count)
    return 0;
  k = util_Random(5);
  while (!valid[k])
    k = (k + 1) % 5;
  if (p->kind == AICHAR_CITIZEN) {
    if (k == 4) {
      if (!(p->flags1e8 & AI_CHF3_MAY_DEFAME))
        return 0;
    } else if (k == 3) {
      if (!(p->flags1e8 & AI_CHF3_MAY_TRAIN3))
        return 0;
    } else if (k == 2 && !(p->flags1e8 & AI_CHF3_MAY_FOUL))
      return 0;
  } else if (k > 1) {
    if (k == 4)
      id = 0x15;
    else
      id = k == 3 ? 0x17 : 0x14;
    if (!gm_Query(p->bld2->objList, 1, 0, id)) {
      AIARG s1, s2;

      s1.kind = 2;
      s1.ref = id;
      s1.arg = 1;
      s1.fvalue = 0.44f;
      s2.kind = 4;
      s2.ref = p->bld2->id;
      s2.arg = 1;
      r = ai_ChooseSubAction(4, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
  }
  o1->kind = 0xe;
  o1->ref = k;
  o1->arg2 = n[k];
  return 4;
}
/* 0x4965b0, execute of 0x4960b0 */

int ai_ExecuteTrainSkill(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;

  cm_SendMoneyDelta(p->netId, -s1->arg2);
  m.flags = 1;
  m.type = HE_TALENT_SPIELER;
  m.to = p->netId;
  m.fromId = -1;
  m.training.talent = (unsigned char)s1->ref;
  cm_SendLongMessage(&m);
  return 4;
}
/* 0x496610, decide of action 5: one of the two skills its job rates highest (gm_GetJobTalents), affordable and below 252, to train (o1 kind 0xe, ref the skill, arg2 the price); else the building it needs, or the sub-actions 0xe (no job) / 0xf (none affordable) */

int ai_DecideTrainJobSkill(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  JOBTALENTS jt;
  ORDMSG q;
  float w[5];
  unsigned int cnt[5], n[5];
  int ids[5], valid[5];
  float f, fb;
  unsigned int i;
  int best, second, ka, kb, k, v, id, r, sum;

  best = 0;
  second = 0;
  ids[0] = 0x3a;
  ids[1] = 0x1a;
  ids[2] = 0x17;
  ids[3] = 0x18;
  ids[4] = 0x19;
  if (b)
    return 0;
  if (p->jobId == 0) {
    AIARG s1, s2;

    s2.kind = 0;
    s1.kind = 0xe;
    s1.ref = 0;
    s1.arg = 0;
    s2.ref = 0;
    s2.arg = 0;
    r = ai_ChooseSubAction(5, p->id, 0, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  jt = gm_GetJobTalents(p->jobId);
  if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
    AIARG s1, s2;

    s1.kind = 0;
    s1.ref = 0;
    s1.arg = 0;
    s1.fvalue = 0.66f;
    s2.kind = 0;
    s2.ref = 0;
    s2.arg = 0;
    r = ai_ChooseSubAction(4, p->id, 1, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  if (he_FindEvent(2, 2, p->id, 0, HE_TALENT_SPIELER))
    return 0;
  ka = util_Random(5);
  kb = util_Random(5);
  for (i = 0; i < 5; i++) {
    memset(&q, 0, sizeof(q));
    v = jt.skills[i];
    q.kind = 1;
    if (v > best) {
      if (best > 0) {
        kb = ka;
        second = best;
      }
      ka = i;
      best = v;
    } else if (v > second) {
      kb = i;
      second = v;
    }
    valid[i] = 1;
    cnt[i] = ord_GetRatingByte(i);
    if (!cnt[i])
      cnt[i] = 252;
    f = (ord_DispatchOrder(ids[i], p, &q) & 2) ? -1.0f : 0.0f;
    if (p->skills[i] < 42)
      n[i] = 1;
    else if (p->skills[i] < 84)
      n[i] = 2;
    else if (p->skills[i] < 126)
      n[i] = 4;
    else if (p->skills[i] < 168)
      n[i] = 6;
    else if (p->skills[i] < 210)
      n[i] = 9;
    else
      n[i] = 12;
    n[i] = (int)(n[i] + f);
    if (n[i] > p->money)
      valid[i] = 0;
    else {
      fb = p->skills[i];
      if (fb == 252.0f)
        valid[i] = 0;
      else
        w[i] = fb / cnt[i];
    }
  }
  sum = valid[kb] + valid[ka];
  if (sum == 0) {
    AIARG s1, s2;

    s1.kind = 0xf;
    s1.ref = 0;
    s1.arg = 0;
    s2.kind = 0;
    s2.ref = 0;
    s2.arg = 0;
    r = ai_ChooseSubAction(5, p->id, 0, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  k = ka;
  if (sum == 2) {
    if (!util_Random(2))
      k = kb;
  } else if (!valid[ka])
    k = kb;
  if (p->kind == AICHAR_CITIZEN) {
    if (k == 4) {
      if (!(p->flags1e8 & AI_CHF3_MAY_DEFAME))
        return 0;
    } else if (k == 3) {
      if (!(p->flags1e8 & AI_CHF3_MAY_TRAIN3))
        return 0;
    } else if (k == 2 && !(p->flags1e8 & AI_CHF3_MAY_FOUL))
      return 0;
  } else if (k > 1) {
    if (k == 4)
      id = 0x15;
    else
      id = k == 3 ? 0x17 : 0x14;
    if (!gm_Query(p->bld2->objList, 1, 0, id)) {
      AIARG s1, s2;

      s1.kind = 2;
      s1.ref = id;
      s1.arg = 1;
      s1.fvalue = 0.44f;
      s2.kind = 4;
      s2.ref = p->bld2->id;
      s2.arg = 1;
      r = ai_ChooseSubAction(5, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
  }
  o1->kind = 0xe;
  o1->ref = k;
  o1->arg2 = n[k];
  return 5;
}
/* 0x496ab0, execute of 0x496610 */

int ai_ExecuteTrainJobSkill(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;

  cm_SendMoneyDelta(p->netId, -s1->arg2);
  m.to = p->netId;
  m.fromId = p->netId;
  m.flags = 1;
  m.type = HE_TALENT_SPIELER;
  m.training.talent = (unsigned char)s1->ref;
  cm_SendLongMessage(&m);
  return 5;
}
/* 0x496b10, evaluate: without an office application, the least liked (gm_Liking) of the three characters +0xb4 / +0xb8 / +0xbc of the character's event 0x2c (no judge at +0xb4) becomes the target (o1 kind 7) and the action's weights count against the moods; no such event or office kind 0xd: the guilt or mood weights */

int ai_EvalLeastLikedOfEvent(float *a, float *b, int i, AICHAR *p, int f,
                             AIARG *o1, AIARG *o2) {
  AIDEC d;
  AIACT *act;
  AIJOB *job;
  AICHAR *c[3];
  float dist[3], best;
  int x, y, j, bi;

  if (f) {
    *a = -1.0e30f;
    *b = -1.0e30f;
    return 0;
  }
  act = &ai_Actions[i];
  *a = 0.0f;
  *b = 0.0f;
  /* @original the gotos: as guards with one shared fallback the original places the ai_EvalMoodWeights
     return in front of the epilogue and keeps i in ebx; the nested if / flag forms do not */
  if (p->appliedOffice)
    goto weigh;
  if (p->officeKind == 0xd)
    goto fallback;
  x = ai_JudgeCatholic ? ai_JudgeCatholic->netId : -1;
  y = ai_JudgeProtestant ? ai_JudgeProtestant->netId : -1;
  for (job = he_FindEvent(1, 0, HE_PROZESS); job; job = he_NextEvent())
    if (job->offerWho[1] == p->netId)
      break;
  if (!job || job->offerWho[2] == x || job->offerWho[2] == y)
    goto fallback;
  dist[0] = 100.0f;
  dist[1] = 100.0f;
  dist[2] = 100.0f;
  best = 100.0f;
  bi = -1;
  c[0] = gm_FindChar(job->offerWho[2]);
  c[1] = gm_FindChar(job->offerWho[3]);
  c[2] = gm_FindChar(job->offerWho[4]);
  if (c[0] && c[0] != ai_Partner)
    dist[0] = gm_Liking(p->id, c[0]->id, 1);
  if (c[1] && c[1] != ai_Partner)
    dist[1] = gm_Liking(p->id, c[1]->id, 1);
  if (c[2] && c[2] != ai_Partner)
    dist[2] = gm_Liking(p->id, c[2]->id, 1);
  for (j = 0; j < 3; j++) {
    if (dist[j] < best) {
      bi = j;
      best = dist[j];
    }
  }
  if (bi == -1)
    goto fallback;
  o1->kind = 7;
  o1->ref = c[bi]->netId;
  o1->arg = 1;
weigh:
  for (j = 0; j < 4; j++) {
    if (act->w1[j].w > 0.0f) {
      *a += act->w1[j].k == p->sel
                ? p->mood[act->w1[j].k][2] * act->w1[j].w * 0.02f
                : p->mood[act->w1[j].k][2] * act->w1[j].w * 0.01f;
    }
    if (act->w2[j].w > 0.0f) {
      *b += act->w2[j].k == p->sel
                ? p->mood[act->w2[j].k][2] * act->w2[j].w * 0.02f
                : p->mood[act->w2[j].k][2] * act->w2[j].w * 0.01f;
    }
  }
  return 1;
fallback:
  gv_GetTableRecord(16, &d);
  if (d.cur)
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
}
/* 0x496e40, decide: talk a companion into money (action 9) */

int ai_DecideBribe(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AICHAR *list[6];
  AICHAR *c;
  float g, best, hi;
  int m, lim, n, j, bi, lo, hi2, r;

  if (b)
    return 0;
  if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
    AIARG s1, s2;

    s1.kind = 0;
    s1.ref = 0;
    s1.arg = 0;
    s1.fvalue = 0.66f;
    s2.kind = 0;
    s2.ref = 0;
    s2.arg = 0;
    r = ai_ChooseSubAction(9, p->id, 1, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  if ((p->flags1e8 & AI_CHF3_BRIBED) && util_Random(8))
    return 0;
  if (p->kind == AICHAR_CITIZEN) {
    if (!(p->flags1e8 & AI_CHF3_MAY_FOUL))
      return 0;
  } else if (!gm_Query(p->bld2->objList, 2, 6, 0, ob_HINTERZIMMER)) {
    AIARG s1, s2;

    s1.kind = 2;
    s1.ref = 0x14;
    s1.arg = 1;
    s1.fvalue = 0.22f;
    s2.kind = 4;
    s2.ref = p->bld2->id;
    s2.arg = 1;
    r = ai_ChooseSubAction(9, p->id, 1, &s1, &s2);
    if (r) {
      *o1 = s1;
      *o2 = s2;
    }
    return r;
  }
  m = gm_CharCurrency(p, ai_OwnPlayer);
  lim = (int)(m * 0.33f);
  if (o1->kind == 0) {
    if (p->appliedOffice) {
      bi = -1;
      best = 100.0f;
      n = amt_GetOfficeApplicants(p->appliedOffice, 6, list);
      if (n <= 0)
        return 0;
      for (j = 0; j < n; j++) {
        if (list[j] != ai_Partner) {
          if ((g = gm_Liking(p->id, list[j]->id, 1)) < best) {
            best = g;
            bi = j;
          }
        }
      }
      if (bi < 0)
        return 0;
      c = list[bi];
    } else {
      unsigned short cid;
      int flags;

      if (p->flags1cc & 0x1c000)
        return 0;
      flags = 0x10000500;
      if (!ai_PickPartnerChain(p, 1, &flags, 0, util_Random(25) + 10.0, &cid))
        return 0;
      c = &ai_Chars[cid];
    }
    if (!c)
      return 0;
    o1->kind = 7;
    o1->ref = c->netId;
    o1->arg = 1;
    lo = (int)max(abs(gm_GetWorth(p->id) + gm_GetWorth(c->id)) / 1275.0f,
                  1600.0f);
    if (lo > lim)
      return 0;
    hi2 = min(lim, lo + 320000);
    o2->kind = 0x12;
    o2->ref = 0;
    o2->arg = (int)(util_RandomF() * (hi2 - lo) + lo);
    o2->arg2 =
        (int)(o2->arg * 500.0f / (gm_GetWorth(p->id) + gm_GetWorth(c->id)));
    return 9;
  }
  if (o1->kind == 7) {
    c = gm_FindChar(o1->ref);
    if (!c || c == ai_Partner)
      return 0;
    hi2 = (int)max(lim * 0.01f, 3200.0f);
    hi = min(lim * 0.15f, 160000.0f);
    o2->kind = 0x12;
    o2->ref = 0;
    o2->arg = (int)(util_RandomF() * ((int)hi - hi2) + hi2);
    o2->arg2 =
        (int)(o2->arg * 500.0f / (gm_GetWorth(p->id) + gm_GetWorth(c->id)));
    return 9;
  }
  return 0;
}
/* 0x4972d0, execute of 0x496e40: pays the companion, with a message to the player */

int ai_ExecuteBribe(AICHAR *p, AIARG *s1, AIARG *s2) {
  char buf[0x400];
  AICHAR *c;
  float k;

  if (s1->kind != 7)
    return 0;
  if (s2->kind != 0x12)
    return 0;
  c = gm_FindChar(s1->ref);
  if (!c)
    return 0;
  cm_SendMoveGoods(c->netId, p->netId, ai_OwnPlayer, s2->arg);
  if (p->flags1cc & AI_CHF2_OFFICE25)
    k = 6.0f;
  else
    k = 4.0f;
  cm_SendRelations(p->netId, c->netId, (int)((s2->arg2 + 1) * k), 1);
  cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1e8), 4, AI_CHF3_BRIBED, 0);
  if (AICHAR_IS_HUMAN(c->kind)) {
    txt_Format(buf, TXT_MN_BESTECHEN_MB_OPFER, p->id, s2->arg);
    he_ShowNews(c->netId, -1, buf, 0, 0x5fb, "_NACHRICHTEN_HS_22");
  }
  return 9;
}
/* 0x4973f0, evaluate: the default rating, ten times for a character that held an office
   (prevOffice) and holds none now (officeKind 0) */

int ai_EvalApplyForOffice(float *a, float *b, int i, AICHAR *p, int f,
                          AIARG *o1, AIARG *o2) {
  float k;

  if (f) {
    *a = -1.0e30f;
    *b = -1.0e30f;
    return 0;
  }
  *a = 0.0f;
  *b = 0.0f;
  if (p->prevOffice && !p->officeKind)
    k = 10.0f;
  else
    k = 1.0f;
  ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
  *a *= k;
  *b *= k;
  return 1;
}
/* 0x497490, decide of action 10: below rank 2 first the sub-action 13 (o1 kind 13), else from hour 13, without an application and with 3 years left to live, apply for a random office of amt_GetOfficeCandidates (o1 kind 10, ref the office), or one time in four a leisure action (0x27) */

int ai_DecideApplyForOffice(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AMTCAND list[2];
  int r, k;

  if (f == 0) {
    if (p->level < 2) {
      AIARG s1;
      AIARG s2;

      s1.kind = 13;
      s1.ref = 2;
      s1.arg = 1;
      s1.fvalue = 0.44f;
      AI_ZERO(&s2, sizeof(s2));
      r = ai_ChooseSubAction(10, p->id, 1, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    } else if (ai_Time_rec.hour >= 13 && p->appliedOffice == 0 &&
               gm_ExpectedDeathAge(p) - p->age >= 3) {
      k = amt_GetOfficeCandidates(p, 2, list);
      if (k == 0) {
        if (util_Random(4) == 0) {
          AIARG s1;
          AIARG s2;

          s2.kind = 0x10;
          s2.ref = 0x12;
          s2.arg = 0;
          if (ai_DecideLeisureAction(a, p, 0, &s2, &s1) != 0) {
            *o1 = s2;
            *o2 = s1;
            return 0x27;
          }
        }
      } else {
        r = list[util_Random(k)].kind;
        if (r != 0 && r <= 0x1b) {
          o1->ref = r;
          o1->kind = 10;
          return 10;
        }
      }
    }
  }
  return 0;
}
/* 0x497630, execute callback of 0x497490's kind 10 */

int ai_ExecuteApplyForOffice(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (s1->kind != 10)
    return 0;
  return amt_ApplyForOffice(p, s1->ref) ? 10 : 0;
}
/* 0x497660, decide of action 11: whether the good o1 (kind 2) can be made where o2 points (a store object, a building by its type's recipe list, or a character) and its owner can pay gm_GoodsPrice (11, else 0) */

int ai_DecideProduceGood(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIOBJ *obj;
  AIBLD *bld;
  AICHAR *c, *owner;
  AIBTX *t;
  int i, v;
  unsigned short k;
  AIGOOD *g;

  if (b != 1 || o1->kind != 2 || ai_Goods[o1->ref].noSale ||
      ai_Goods[o1->ref].type == 2)
    return 0;
  obj = 0;
  bld = 0;
  c = 0;
  if (o2->kind == 1) {
    obj = gm_FindObjectInst(o2->ref);
    if (!obj)
      return 0;
    g = &ai_Goods[obj->id];
    if (g->type == 2 || g->type == 6) {
      if (gm_Query(obj->list, 1, 0, o1->ref))
        return 0;
      bld = gm_FindBuildingById(obj->ownerId);
      if (!bld)
        return 0;
      t = &AI_BTX[bld->type];
      for (i = 0; i < t->n; i++)
        if ((t->k[i] & 0x7fff) == obj->id)
          break;
      if (i >= t->n)
        return 0;
      for (i++; i < t->n; i++)
        if ((t->k[i] & 0x7fff) == o1->ref)
          break;
      if (i >= t->n)
        return 0;
      if (t->p[i].a && !gm_Query(obj->list, 1, 0, t->p[i].a))
        return 0;
      k = t->p[i].b;
      if (k && !gm_Query(obj->list, 1, 0, k))
        return 0;
    }
  } else if (o2->kind == 4) {
    bld = gm_FindBuildingById(o2->ref);
    if (!bld)
      return 0;
    if (gm_Query(bld->objList, 1, 0, o1->ref))
      return 0;
    t = &AI_BTX[bld->type];
    for (i = 0; i < t->n; i++)
      if ((t->k[i] & 0x7fff) == o1->ref)
        break;
    if (i >= t->n)
      return 0;
    if (t->p[i].a && !gm_Query(bld->objList, 1, 0, t->p[i].a))
      return 0;
    k = t->p[i].b;
    if (k && !gm_Query(bld->objList, 1, 0, k))
      return 0;
  } else if (o2->kind == 7) {
    c = gm_FindChar(o2->ref);
    if (!c)
      return 0;
  } else
    return 0;
  if (a != 0x39) {
    if (obj)
      owner = gm_ObjectOwnerChar(obj);
    else if (bld) {
      if (bld->owner == 0xffff)
        return 0;
      owner = &ai_Chars[bld->owner];
    } else if (c)
      owner = c;
    else
      return 0;
    if (!owner)
      return 0;
    v = gm_CharCurrency(owner, ai_OwnPlayer);
    o1->arg2 = 0;
  } else {
    v = o2->arg2;
    o1->arg2 = 0x39;
  }
  if (o1->fvalue > 0.0f && o1->fvalue < 1.0f)
    v = (int)(v * o1->fvalue);
  return v < (int)gm_GoodsPrice(o1->ref, ai_OwnPlayer) ? 0 : 11;
}
/* 0x4979d0, execute of action 11 (ai_DecideProduceGood): orders the good from the object / building / character o2 names at its price (action 0x39: pays the object s1->ref2 first) */

int ai_ExecuteProduceGood(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIOBJ *o, *it;
  int id, price;

  if (s2->kind == 1) {
    o = gm_FindObjectInst(s2->ref);
    if (!o)
      return 0;
    id = o->objId;
  } else if (s2->kind == 4) {
    AIBLD *bld = gm_FindBuildingById(s2->ref);
    if (!bld)
      return 0;
    id = bld->id;
  } else if (s2->kind == 7) {
    AICHAR *c = gm_FindChar(s2->ref);
    if (!c)
      return 0;
    id = c->netId;
  } else
    id = -1;
  if (id == -1)
    return 0;
  if (s1->kind != 2)
    return 0;
  if (s1->arg2 == 0x39) {
    price = (int)gm_GoodsPrice(s1->ref, ai_OwnPlayer);
    gm_FindById(0, &it, 0, s1->ref2);
    if (!it)
      return 0;
    cm_SendMoveGoods(-1, it->objId, ai_OwnPlayer, price);
    cm_SendExSellObject(id, -1, s1->ref, s1->arg, ai_OwnPlayer, 0);
    return 0x39;
  }
  cm_SendExSellObject(id, -1, s1->ref, s1->arg, ai_OwnPlayer,
                      (int)gm_GoodsPrice(s1->ref, ai_OwnPlayer));
  return 11;
}
/* 0x497af0, decide: sell a good (o1, kind 2) to a building (o2, kind 4) with room for it (action 14) */

int ai_DecideBuyRoom(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIBLD *bld;
  AIBTX *t;
  AIOBJ *o;
  AIJOB *j;
  AICHAR *c;
  int v, n;

  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (b != 1)
    return 0;
  if (o1->kind != 2)
    return 0;
  if (ai_Goods[o1->ref].type != 2)
    return 0;
  if (o2->kind != 4)
    return 0;
  bld = gm_FindBuildingById(o2->ref);
  if (!bld)
    return 0;
  if (bld->owner == 0xffff)
    return 0;
  c = &ai_Chars[bld->owner];
  v = gm_CharCurrency(c, ai_OwnPlayer);
  if (o1->fvalue > 0.0f && o1->fvalue < 1.0f)
    v = (int)(v * o1->fvalue);
  if (v < (int)gm_GoodsPrice(o1->ref, ai_OwnPlayer))
    return 0;
  t = &AI_BTX[bld->type];
  n = 0;
  for (o = gm_Query(bld->objList, 1, 4, 2); o; o = gm_QueryNext())
    if (o->id != ob_AUSSEN_RAUM)
      n++;
  if (n >= t->maxObjects)
    return 0;
  for (j = he_FindEvent(2, 0, HE_GEB_RAUM_UPGRADEN, 3, bld->id); j; j = he_NextEvent())
    n++;
  return n >= t->maxObjects ? 0 : 14;
}
/* 0x497c80, execute of 0x497af0 */

int ai_ExecuteBuyRoom(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIBLD *bld;

  bld = gm_FindBuildingById(s2->ref);
  if (!bld)
    return 0;
  if (s1->kind != 2)
    return 0;
  cm_SendExSellObject(bld->id, -1, s1->ref, s1->arg, ai_OwnPlayer,
                      (int)gm_GoodsPrice(s1->ref, ai_OwnPlayer));
  return 14;
}
/* 0x497cf0, decide: renovate the character's worst building (action 15) */

int ai_DecideRepairBuilding(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIBLD *bl, *best;
  float lim, f;
  int i, d, v;

  if (o1->kind == 0) {
    d = util_Random(0x24) + 0x23;
    best = 0;
    bl = ai_lpBuildings;
    for (i = 0; i < 0x100; i++, bl++) {
      if (bl->type && bl->masterId == p->id && !(bl->flags5a & 0x45) &&
          ((1 << ai_BTypesPtr[bl->type].kind) & AI_REPAIR_KINDS) &&
          bl->level < d) {
        d = bl->level;
        best = bl;
      }
    }
    if (!best)
      return 0;
    lim = gm_CharCurrency(p, ai_OwnPlayer) * 0.95f;
    v = d < 0x32 ? 50 : 30;
    f = ai_RepairCost(best, v);
    if (f == 0.0f || f > lim)
      return 0;
    o1->kind = 4;
    o1->ref = best->id;
    o1->arg = 1;
    o1->arg2 = v;
    o1->fvalue = f;
    o2->kind = 7;
    o2->ref = p->netId;
    o2->arg = (int)lim;
    o2->arg2 = 1;
    return 15;
  }
  if (o1->kind == 4) {
    bl = ai_lpBuildings;
    for (i = 0; i < 0x100; i++, bl++) {
      if (bl->type && bl->id == o1->ref) {
        if (bl->flags5a & 5)
          return 0;
        f = ai_RepairCost(bl, o1->arg2);
        if (f == 0.0f || f > o2->arg)
          return 0;
        o1->fvalue = f;
        return 15;
      }
    }
  }
  return 0;
}
/* 0x497ee0, execute of 0x497cf0: pays for the renovation */

int ai_ExecuteRepairBuilding(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG msg;
  AIFIN *fin;

  memset(&msg, 0, sizeof(msg));
  msg.type = HE_GEB_RENOVIEREN;
  msg.to = p->netId;
  msg.fromId = -1;
  msg.flags = 1;
  msg.arg[0] = s1->ref;
  msg.arg[1] = s1->arg2;
  cm_BeginGroup("renovieren");
  cm_SendMoveGoods(-1, s2->ref, ai_OwnPlayer, (int)s1->fvalue);
  cm_SendLongMessage(&msg);
  cm_EndGroup("renovieren");
  fin = gm_PlayerRecord(p);
  if (fin)
    fin->renovationSpent = (int)(fin->renovationSpent + s1->fvalue);
  return 15;
}
/* 0x497fa0, decide of action 16: buy an offered building (event 0x1b, kinds 4..7 as its orders allow, o1 kind 0 or kind 5 naming the kind) when two thirds of the money cover the price (o1 kind 4, 16), else a credit for the difference (ai_DecideTakeCredit) when the price is low against the equipment value */

int ai_DecideBuyBuilding(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  ORDMSG buf;
  int ok[4];
  AIBLD *bl;
  AIJOB *j;
  AIBTYPE *bt;
  unsigned int lo, hi;
  int i, n, lim, r;

  if (p->kind == AICHAR_CITIZEN)
    return 0;
  memset(&buf, 0, sizeof(buf));
  buf.kind = 1;
  if (b == 0) {
    if (o1->kind != 0)
      return 0;
  } else if (b == 1) {
    if (o1->kind != 5 && o1->kind != 4)
      return 0;
  }
  if (he_FindEvent(2, 0, HE_GEBAEUDE_BAUEN, 2, p->id))
    return 0;
  bl = ai_lpBuildings;
  for (i = 0; i < 0x100; i++, bl++) {
    if (bl->type) {
      lo = 0;
      bt = &ai_BTypesPtr[bl->type];
      hi = 0;
      if ((unsigned char)bt->kind > 0x1f)
        hi = 1 << ((unsigned char)bt->kind - 0x20);
      else
        lo = 1 << (unsigned char)bt->kind;
      if (bl->owner == p->id &&
          ((lo & ai_BuildingTypeMasks[2]) || (hi & ai_BuildingTypeMasks[3])))
        goto found;
    }
  }
  return 0;
found:
  lim = (int)(gm_CharCurrency(p, ai_OwnPlayer) * 0.66f);
  r = ord_DispatchOrder(1, p, &buf);
  if (r == 2 || r == 4)
    ok[0] = 1;
  else
    ok[0] = 0;
  r = ord_DispatchOrder(5, p, &buf);
  if (r == 2 || r == 4)
    ok[1] = 1;
  else
    ok[1] = 0;
  r = ord_DispatchOrder(9, p, &buf);
  if (r == 2 || r == 4)
    ok[2] = 1;
  else
    ok[2] = 0;
  r = ord_DispatchOrder(0xc, p, &buf);
  if (r == 2 || r == 4)
    ok[3] = 1;
  else
    ok[3] = 0;
  if (p->bld2) {
    n = AI_BTX[p->bld2->type].level;
    for (i = 0; i <= n - 1; i++)
      ok[i] = 0;
  }
  if (o1->kind == 0) {
    for (bl = gm_BuildQuery(1, 6); o1->kind == 0 && bl; bl = gm_BuildNext()) {
      if (ai_BTypesPtr[bl->type].kind == gt_WOHNUNG && (bl->flags5a & 2) &&
          ((bl->type == gb_HAUS && ok[0]) || (bl->type == gb_BUERGERHAUS && ok[1]) ||
           (bl->type == gb_VILLA && ok[2]) || (bl->type == gb_PALAZZO && ok[3]))) {
        for (j = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); j; j = he_NextEvent()) {
          if (j->bldId == bl->id) {
            int price = j->salePrice;
            if (lim < price) {
              int worth = gm_EquipmentValue(bl, bl->level);
              if ((float)(price - lim) / price <
                  (float)((float)(price - worth) / worth * -0.5f) + 0.25f) {
                o1->kind = 0x12;
                o1->arg = price - lim;
                return ai_DecideTakeCredit(0x10, p, b, o1, o2);
              }
              return 0;
            }
            o1->kind = 4;
            o1->ref = bl->id;
            o1->arg = 1;
            break;
          }
        }
      }
    }
    if (o1->kind == 0)
      return 0;
  } else {
    if (o1->kind != 5)
      return 0;
    if (o1->ref == 4 && !ok[0])
      return 0;
    if (o1->ref == 5 && !ok[1])
      return 0;
    if (o1->ref == 6 && !ok[2])
      return 0;
    if (o1->ref == 7 && !ok[3])
      return 0;
    for (bl = gm_BuildQuery(1, 6); o1->kind == 5 && bl; bl = gm_BuildNext()) {
      if ((unsigned char)ai_BTypesPtr[bl->type].kind == o1->ref) {
        for (j = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); j; j = he_NextEvent()) {
          if (j->bldId == bl->id) {
            int price = j->salePrice;
            if (lim < price) {
              int worth = gm_EquipmentValue(bl, bl->level);
              if ((float)(price - lim) / price <
                  (float)((float)(price - worth) / worth * -0.5f) + 0.25f) {
                o1->kind = 0x12;
                o1->arg = price - lim;
                return ai_DecideTakeCredit(0x10, p, b, o1, o2);
              }
              return 0;
            }
            o1->kind = 4;
            o1->ref = bl->id;
            o1->arg = 1;
            break;
          }
        }
      }
    }
    if (o1->kind == 5)
      return 0;
  }
  return 16;
}
/* 0x498470, execute of action 16 (ai_DecideBuyBuilding): buys the building s1->ref at the price of its offer (event 0x1b) through gm_SellBuilding, 16; 0 without an offer */

int ai_ExecuteBuyBuilding(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIJOB *j;

  if (s1->kind != 4)
    return 0;
  for (j = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); j != 0; j = he_NextEvent()) {
    if (j->bldId == s1->ref)
      break;
  }
  if (j == 0)
    return 0;
  gm_SellBuilding(s1->ref, p->netId, j->salePrice, j, 1);
  return 0x10;
}
/* 0x4984d0, decide callback: buy or upgrade the character's house (a building of kind 2) when it owns a building
   of the house-owner kinds (ai_BuildingTypeMasks[2..3]); short of money below a quarter of the price it decides
   to take a credit instead (called directly by 0x498c70) */

int ai_DecideBuildResidence(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int i;
  int levels[4];
  AIARG s1;
  AIARG s2;
  AIBLD *b;
  AIBLD *h;
  AIBTYPE *bt;
  unsigned int lo, hi;
  int money, cost, j;
  unsigned char t;

  levels[0] = gb_PALAZZO;
  levels[1] = gb_VILLA;
  levels[2] = gb_BUERGERHAUS;
  levels[3] = gb_HAUS;
  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (f == 0) {
    if (o1->kind != 0)
      return 0;
  } else if (f == 1 && o1->kind != 5 && o1->kind != 4) {
    return 0;
  }
  if (he_FindEvent(2, 0, HE_GEBAEUDE_BAUEN, 2, p->id) != 0)
    return 0;
  b = ai_lpBuildings;
  for (i = 0; i < 0x100; i++, b++) {
    if (b->type != 0) {
      bt = &ai_BTypesPtr[b->type];
      lo = 0;
      hi = 0;
      if ((unsigned char)bt->kind > 0x1f)
        hi = 1 << ((unsigned char)bt->kind - 0x20);
      else
        lo = 1 << (unsigned char)bt->kind;
      if (b->owner == p->id &&
          ((lo & ai_BuildingTypeMasks[2]) || (hi & ai_BuildingTypeMasks[3])))
        goto found;
    }
  }
  /* @original the not-found return 0 directly behind the loop and the match jumping past it (a break plus a
     test of i, or a found flag, lays out the shared returns differently) */
  return 0;
found:
  money = (int)(gm_CharCurrency(p, ai_OwnPlayer) * 0.66f);
  s2.kind = 0;
  s2.ref = 0;
  s2.arg = 0;
  if (o1->kind == 0) {
    h = p->bld2;
    if (h != 0 && ai_BTypesPtr[h->type].kind == gt_WOHNUNG && (h->flags5a & 0x41) == 0) {
      t = ai_BTypesPtr[h->type].level;
      if (t < 2 || t == gb_ARBEITERUNTERKUNFT_GROSS) {
        int price;

        /* the next level of the house: levels[] runs from the top (7) down, so the type one above
           is the entry before the house's (for type 7 the original reads the slot below the array) */
        s1.kind = 5;
        for (j = 0; levels[j] != h->type; j++)
          ;
        s1.ref = levels[j - 1];
        s1.arg = 1;
        s2.kind = 4;
        s2.ref = h->id;
        s2.arg = 1;
        if (ai_CanBuildType(a, p, f, &s1, &s2, 0) == 0)
          return 0;
        price = gm_BuildingKindCost(p, s1.ref);
        if (money < price) {
          if ((float)(price - money) / price < 0.25f) {
            o1->arg = price - money;
            o1->kind = 0x12;
            return ai_DecideTakeCredit(0x11, p, f, o1, o2);
          }
          return 0;
        }
        *o1 = s1;
        *o2 = s2;
        return 0x11;
      }
      if (t == gb_BUERGERHAUS)
        return 0;
    }
    s1.kind = 5;
    s1.ref = 6;
    s1.arg = 1;
    if (ai_CanBuildType(a, p, f, &s1, &s2, 1) != 0) {
      cost = gm_BuildingKindCost(p, s1.ref);
      if (money < cost) {
        if ((float)(cost - money) / cost < 0.25f) {
          o1->arg = cost - money;
          o1->kind = 0x12;
          return ai_DecideTakeCredit(0x11, p, f, o1, o2);
        }
      } else {
        *o1 = s1;
        *o2 = s2;
        return 0x11;
      }
    }
    /* no house of level 6 within reach: the smallest one (type 4) */
    s1.kind = 5;
    s1.ref = 4;
    s1.arg = 1;
    if (ai_CanBuildType(a, p, f, &s1, &s2, 1) == 0)
      return 0;
    cost = gm_BuildingKindCost(p, s1.ref);
    if (money < cost) {
      if ((float)(cost - money) / cost < 0.25f) {
        o1->arg = cost - money;
        o1->kind = 0x12;
        return ai_DecideTakeCredit(0x11, p, f, o1, o2);
      }
      return 0;
    }
  } else {
    int price;

    if (o1->kind != 5)
      return 0;
    h = p->bld2;
    s1 = *o1;
    if (h != 0) {
      t = h->type;
      if (ai_BTypesPtr[h->type].kind != gt_WOHNUNG)
        return 0;
      if (o1->ref - t != 1)
        return 0;
      if (t == gb_BUERGERHAUS || t == gb_PALAZZO)
        return 0;
      s1.ref = o1->ref;
      s1.arg = 1;
      s2.kind = 4;
      s2.ref = h->id;
      s2.arg = 1;
      price = (int)(gm_BuildingKindValue(s1.ref) * 0.3f);
      if (ai_CanBuildType(a, p, f, &s1, &s2, 0) == 0)
        return 0;
      if (money < price) {
        if ((float)(price - money) / price < 0.25f) {
          o1->kind = 0x12;
          o1->arg = price - money;
          return ai_DecideTakeCredit(0x11, p, f, o1, o2);
        }
        return 0;
      }
      *o1 = s1;
      *o2 = s2;
      return 0x11;
    } else {
      if (ai_BTypesPtr[o1->ref].kind != gt_WOHNUNG)
        return 0;
      if (ai_CanBuildType(a, p, f, &s1, &s2, 1) == 0)
        return 0;
      if (p->kind != AICHAR_COMPUTER)
        return 0;
      price = gm_BuildingKindCost(p, s1.ref);
      if (money < price) {
        if ((float)(price - money) / price < 0.25f) {
          o1->kind = 0x12;
          o1->arg = price - money;
          return ai_DecideTakeCredit(0x11, p, f, o1, o2);
        }
        return 0;
      }
    }
  }
  *o1 = s1;
  *o2 = s2;
  return 0x11;
}
/* 0x498a80, execute callback of "Wohnsitz bauen" (0x11): pays 0.3 of the new type's value and sends the upgrade of the house (message group "building_upgrade"), or builds the new house (ai_ExecBuildBuilding) */

int ai_ExecuteBuildResidence(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;

  if (s2->kind == 4) {
    /* s2 is the house to upgrade (kind 4, its building id), s1 the new type */
    memset(&m, 0, sizeof(m));
    m.type = HE_GEB_UPGRADEN;
    m.to = p->netId;
    m.fromId = s2->ref;
    m.flags = 1;
    m.time = ai_Time_rec;
    m.arg[0] = s2->ref;
    cm_BeginGroup("building_upgrade");
    cm_SendMoveGoods(-1, p->netId, ai_OwnPlayer,
                     (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
    cm_SendLongMessage(&m);
    cm_EndGroup("building_upgrade");
    return 0x11;
  }
  return ai_ExecBuildBuilding(p, s1, s2) ? 0x11 : 0;
}
/* 0x498b80, decide callback of "Wohnsitz upgraden (Credits)" (0x12): when the character's house can make a
   good it does not hold yet (ai_FindGoodToMake), chooses the sub-action 0x15 for it (s1: the good, s2: the cart
   that carries it or the house itself, weight 0.44) */

int ai_DecideUpgradeResidence(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  int item, cart;
  int r;

  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (f == 0 && o1->kind != 0)
    return 0;
  if (p->bld2 == 0 || o1->kind != 0)
    return 0;
  if (ai_FindGoodToMake(&item, &cart, p->bld2, 0) == 0)
    return 0;
  s1.kind = 2;
  s1.ref = item;
  s1.arg = 1;
  if (cart != -1) {
    s2.kind = 1;
    s2.ref = cart;
  } else {
    s2.kind = 4;
    s2.ref = p->bld2->id;
  }
  s2.arg = 1;
  s2.fvalue = 0.44f;
  r = ai_ChooseSubAction(0x15, p->id, 1, &s1, &s2);
  if (r == 0)
    return 0;
  *o1 = s1;
  *o2 = s2;
  return r;
}
/* 0x498c70, decide: build up the character's workshops (action 0x13) */

int ai_DecideBuildBusiness(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIARG t1, t2, s1, s2;
  AIBTX *bt;
  AIBLD *bl;
  AIJOB *j;
  int i, tot, cnt, ones, sel, maxn, lim, k, n, v, r, d, h;

  tot = 0;
  ones = 0;
  cnt = 0;
  maxn = (p->kind == AICHAR_COMPUTER) + 2;
  sel = 0;
  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (a != 0)
    return 0;
  if (b == 0) {
    if (o1->kind != 0)
      return 0;
  } else if (b == 1 && o1->kind != 5)
    return 0;
  lim = (int)(gm_CharCurrency(p, ai_OwnPlayer) * 0.66f);
  s2.kind = 0;
  s2.ref = 0;
  s2.arg = 0;
  for (i = 0; i < 0x100; i++) {
    if (ai_lpBuildings[i].type && ai_lpBuildings[i].owner == p->id) {
      bt = &AI_BTX[ai_lpBuildings[i].type];
      k = gm_BuildingJob(bt->kind);
      if (k > 0 && k < 0x10) {
        tot += bt->level;
        cnt++;
        if (bt->level == 1)
          ones++;
      }
    }
  }
  if (tot &&
      (!p->bld2 ||
       (p->bld2->type != gb_PALAZZO &&
        (float)(AI_BTX[p->bld2->type].level - AI_BTX[4].level + 1) / tot <
            0.33f))) {
    AI_ZERO(&t1, sizeof(t1));
    AI_ZERO(&t1, sizeof(t1));
    r = ai_DecideBuildResidence(0x13, p, 0, &t1, &t2);
    if (r) {
      *o1 = t1;
      *o2 = t2;
      return r;
    }
  }
  if (0 != o1->kind)
    return 0;
  for (i = 0; i < 0x100; i++) {
    bl = &ai_lpBuildings[i];
    if (bl->type && bl->owner == p->id && !(bl->flags5a & 0x41)) {
      bt = &AI_BTX[bl->type];
      if (bt->level < bt->maxLevel) {
        k = gm_BuildingJob(bt->kind);
        r = gm_TitleJob(p->id, k);
        if (r) {
          n = gm_TitlesLeft(r);
          n = n / 2 + n % 2;
          if (n > bt->level && k != gt_KIRCHE) {
            int v1, d1;

            v1 = (int)(gm_BuildingKindValue(bl->type + 1) * 0.3f);
            if (lim < v1) {
              if ((float)(v1 - lim) / v1 < 0.25f) {
                o1->kind = 0x12;
                o1->arg = v1 - lim;
                return ai_DecideTakeCredit(0x13, p, b, o1, o2);
              }
              return 0;
            }
            o1->kind = 5;
            o1->ref = bl->type + 1;
            o1->arg = 1;
            o2->kind = 4;
            o2->ref = bl->id;
            o2->arg = 1;
            return 0x13;
          }
          if (k == gt_KIRCHE && n > bt->level)
            sel = bl->type + 1;
        }
      }
    }
  }
  if (p->flags1c8 & AI_CHF_BUILT)
    return 0;
  if (cnt > 3)
    return 0;
  if (ones > 0 && !sel) {
    if (ones > maxn)
      return 0;
    if (ai_Time_rec.year % 8 != (unsigned int)p->netId % 8)
      return 0;
  }
  if (!sel) {
    sel = gm_FirstTitleNumber(p->jobId);
    if (!sel)
      return 0;
  }
  s1.kind = 5;
  s1.ref = sel;
  s1.arg = 1;
  s2.kind = 0;
  s2.ref = 0;
  s2.arg = 0;
  if (ai_CanBuildType(0, p, b, &s1, &s2, 1)) {
    int v2, d2;

    v2 = gm_BuildingKindCost(p, s1.ref);
    if (lim < v2) {
      if ((float)(v2 - lim) / v2 < 0.25f) {
        o1->kind = 0x12;
        o1->arg = v2 - lim;
        return ai_DecideTakeCredit(0, p, b, o1, o2);
      }
      return 0;
    }
  } else {
    k = gm_JobBuildingType(gm_TitleGroup(p->jobId));
    n = gm_TitlesLeft(p->jobId);
    h = n % 2 + n / 2;
    if (k == gt_RAEUBERLAGER)
      h = 3;
    s1.kind = 0;
    s2.kind = 0;
    for (bl = gm_BuildQuery(1, 5, k); s1.kind == 0 && bl; bl = gm_BuildNext()) {
      if (AI_BTX[bl->type].level <= h && (bl->flags5a & 2)) {
        for (j = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); j; j = he_NextEvent()) {
          if (j->bldId == bl->id) {
            v = j->salePrice;
            if (lim < v) {
              r = gm_EquipmentValue(bl, bl->level);
              lim = v - lim;
              if ((float)lim / v <
                  (float)((float)(v - r) / r * -0.5f) + 0.25f) {
                o1->kind = 0x12;
                o1->arg = lim;
                return ai_DecideTakeCredit(0x13, p, b, o1, o2);
              }
              return 0;
            }
            s1.kind = 4;
            s1.ref = bl->id;
            s1.arg = 1;
            s2.kind = 8;
            s2.ref = j->id;
            break;
          }
        }
      }
    }
    if (s1.kind != 4 || s2.kind != 8)
      return 0;
  }
  *o1 = s1;
  *o2 = s2;
  return 0x13;
}
/* 0x499290, execute of 0x498c70: pays a job, upgrades a building or runs 0x4a5320 */

int ai_ExecuteBuildBusiness(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG msg;
  AIJOB *j;

  if (s1->kind == 4 && s2->kind == 8) {
    j = he_FindEvent(1, 1, s2->ref);
    if (!j)
      return 0;
    gm_SellBuilding(s1->ref, p->netId, j->salePrice, j, 1);
    return 0x13;
  }
  if (s2->kind == 4) {
    memset(&msg, 0, sizeof(msg));
    msg.type = HE_GEB_UPGRADEN;
    msg.to = p->netId;
    msg.fromId = s2->ref;
    msg.flags = 1;
    msg.time = ai_Time_rec;
    msg.arg[0] = s2->ref;
    cm_BeginGroup("building_upgrade");
    cm_SendMoveGoods(-1, p->netId, ai_OwnPlayer,
                     (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
    cm_SendLongMessage(&msg);
    cm_EndGroup("building_upgrade");
    return 0x13;
  }
  if (ai_ExecBuildBuilding(p, s1, s2)) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_BUILT, 0);
    return 0x13;
  }
  return 0;
}
/* 0x499400, decide callback of "Betrieb upgraden (Credits)" (0x15): picks one of the character's businesses
   (ai_PickActionBuilding, building kinds of the 64 bit mask 0x1a07d7bb0) that can make a good it does not hold yet
   (ai_FindGoodToMake) and chooses the sub-action 0x15 for it (s1: the good, s2: its cart or the building) */

int ai_DecideUpgradeBusiness(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  AIARG s1, s2;
  AIBLD *y;
  LARGE_INTEGER m;
  int x, z, w, r;

  if (a != 0)
    return 0;
  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (b == 0) {
    if (o1->kind != 0)
      return 0;
  } else if (o1->kind == 0) {
    /* nothing */
  } else
    return 0;
  m.LowPart = 0xa07d7bb0;
  m.HighPart = 1;
  if (!ai_PickActionBuilding(p, 4, m.QuadPart, 0, 100.0f, &x))
    return 0;
  gm_FindById(&y, 0, 0, x);
  if (!ai_FindGoodToMake(&w, &z, y, 0))
    return 0;
  s1.kind = 2;
  s1.ref = w;
  s1.arg = 1;
  s1.fvalue = 0.44f;
  if (z != -1) {
    s2.kind = 1;
    s2.ref = z;
    s2.fvalue = 0.44f;
    s2.arg = 1;
  } else {
    s2.kind = 4;
    s2.ref = y->id;
    s2.fvalue = 0.44f;
    s2.arg = 1;
  }
  r = ai_ChooseSubAction(0x15, p->id, 1, &s1, &s2);
  if (!r)
    return 0;
  *o1 = s1;
  *o2 = s2;
  return r;
}
/* 0x499520, decide: action 0x16 when 0x4f81c0 rates kind 2 so */

int ai_DecideVisitMedicus(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  ORDMSG buf;

  if (a)
    return 0;
  memset(&buf, 0, sizeof(buf));
  buf.kind = 1;
  return ord_DispatchOrder(2, p, &buf) == 2 ? 0x16 : 0;
}
/* 0x499580, execute of 0x499520 */

int ai_ExecuteVisitMedicus(AICHAR *p, AIARG *s1, AIARG *s2) {
  ORDMSG buf;

  memset(&buf, 0, sizeof(buf));
  buf.kind = 1;
  return ord_DispatchOrder(2, p, &buf) == 2 ? 0x16 : 0;
}
/* 0x4995d0, evaluate: decision record 0x18, the default rating without it */

int ai_EvalSabotage(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                    AIARG *o2) {
  AIDEC d;

  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(0x18, &d);
  if (d.cur && (p->kind != AICHAR_COMPUTER || !(p->flags1c8 & 2)))
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
}
/* 0x499660, decide: sabotage a rival's building (action 0x17) */

int ai_DecideSabotage(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  ORDMSG buf;
  AIDEC d;
  AIARG s1, s2;
  AIBLD *y;
  AICHAR *ch;
  LARGE_INTEGER mask;
  float g;
  int m, x, v, r;

  m = gm_CharCurrency(p, ai_OwnPlayer);
  if (!b) {
    if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
      s1.kind = 0;
      s1.ref = 0;
      s1.arg = 0;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = ai_ChooseSubAction(0x17, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
    if (p->kind == AICHAR_CITIZEN) {
      if (!(p->flags1e8 & AI_CHF3_MAY_FOUL))
        return 0;
    } else if (!gm_Query(p->bld2->objList, 2, 6, 0, ob_HINTERZIMMER)) {
      s1.kind = 2;
      s1.ref = 0x14;
      s1.arg = 1;
      s1.fvalue = 0.22f;
      s2.kind = 4;
      s2.ref = p->bld2->id;
      s2.arg = 1;
      r = ai_ChooseSubAction(0x17, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
    gv_GetTableRecord(0x18, &d);
    if (d.cur && !util_Random(4) && !ai_Partner)
      return 0;
    if (o1->kind == 0) {
      mask.LowPart = 0x344015;
      mask.HighPart = 1;
      x = -1;
      if ((ai_Partner &&
           (ai_PickActionBuilding(ai_Partner, 4, mask.QuadPart, 0, 100.0f, &x),
            x != -1)) ||
          ai_PickActionBuilding(p, 6, mask.QuadPart, 0,
                                util_Random(0x20) + 19.0f, &x)) {
        gm_FindById(&y, 0, 0, x);
        if (y && y->owner != 0xffff &&
            he_NoEvent88Pair(&ai_Chars[y->owner], p)) {
          memset(&buf, 0, sizeof(buf));
          buf.kind = 1;
          v = (int)(gm_EquipmentValue(y, 100) * 0.05f +
                    gm_GetWorth(p->id) * 0.02f);
          ch = &ai_Chars[y->owner];
          if (ord_DispatchOrder(0x1b, p, &buf) & 2)
            v /= 2;
          if (!(m * 0.44f < v)) {
            g = gm_Mix(p, ch, 2);
            if (!(util_RandomF() + g >= 1.0f)) {
              s1.kind = 0xe;
              s1.ref = 2;
              s1.arg = 1;
              s1.fvalue = 0.0f;
              s2.kind = 0;
              s2.ref = 0;
              s2.arg = 0;
              r = ai_ChooseSubAction(0x17, p->id, 0, &s1, &s2);
              if (r) {
                *o1 = s1;
                *o2 = s2;
              }
              return r;
            }
            if (he_NoEvent4bPair(&ai_Chars[y->owner], p) &&
                he_NoEvent2ePair(&ai_Chars[y->owner], p) &&
                he_NoProtectionEvent(y) &&
                he_NoEvent88Pair(&ai_Chars[y->owner], p)) {
              o1->kind = 4;
              o1->ref = y->id;
              o1->arg = 1;
              o1->arg2 = v;
              o1->fvalue = (float)(d.cur * 2 + 1);
              return 0x17;
            }
          }
        }
      }
    }
  }
  return 0;
}
/* 0x499a90, execute of 0x499660 */

int ai_ExecuteSabotage(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG msg;
  AIBLD *bl;

  if (s1->kind != 4)
    return 0;
  bl = gm_FindBuildingById(s1->ref);
  if (!bl)
    return 0;
  memset(&msg, 0, sizeof(msg));
  msg.type = HE_SABOTAGE;
  msg.to = p->netId;
  if (p->bld2)
    msg.fromId = p->bld2->id;
  else
    msg.fromId = -1;
  msg.flags = 1;
  msg.arg[0] = bl->id;
  msg.arg[9] = s1->arg2;
  cm_BeginGroup("sabotage");
  cm_SendLongMessage(&msg);
  cm_EndGroup("sabotage");
  ai_Actions[0x17].w3[0].w = ai_Actions[0x17].w1[0].w * s1->fvalue;
  ai_Actions[0x17].w3[1].w = ai_Actions[0x17].w1[1].w * s1->fvalue;
  ai_Actions[0x17].w3[2].w = ai_Actions[0x17].w1[2].w * s1->fvalue;
  ai_Actions[0x17].w3[3].w = ai_Actions[0x17].w1[3].w * s1->fvalue;
  return 0x17;
}
/* 0x499b80, evaluate: decision record 0x15, the default rating without it */

int ai_EvalBeatUp(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                  AIARG *o2) {
  AIDEC d;

  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(0x15, &d);
  if (d.cur && (p->kind != AICHAR_COMPUTER || !(p->flags1c8 & 2)))
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
}
/* 0x499c10, decide callback of "Verpruegeln" (0x18): when the character can afford it (currency * 0.22 above
   0.0085 of its worth, halved by order 0x1b), first a house (sub-action 0x18 with type 4) or a good 0x14 in it,
   then a partner (ai_PickPartnerChain) with money whom the mix roll lets it beat up (o1 kind 7, its netId) or
   else the sub-action 0x18 with kind 0xe */

int ai_DecideBeatUp(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  ORDMSG buf;
  AIDEC d;
  AIARG s1, s2;
  AICHAR *c;
  float g, t;
  int m, flags, v, r;

  m = gm_CharCurrency(p, ai_OwnPlayer);
  if (!b) {
    memset(&buf, 0, sizeof(buf));
    buf.kind = 1;
    v = (int)(gm_GetWorth(p->id) * 0.0085f);
    if (ord_DispatchOrder(0x1b, p, &buf) & 2)
      v /= 2;
    if (!(m * 0.22f < v)) {
      if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
        s1.kind = 5;
        s1.ref = 4;
        s1.arg = 1;
        s2.kind = 0;
        s2.ref = 0;
        s2.arg = 0;
        r = ai_ChooseSubAction(0x18, p->id, 1, &s1, &s2);
        if (r) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
      if (p->kind == AICHAR_CITIZEN) {
        if (!(p->flags1e8 & AI_CHF3_MAY_FOUL))
          return 0;
      } else if (!gm_Query(p->bld2->objList, 2, 6, 0, ob_HINTERZIMMER)) {
        s1.kind = 2;
        s1.ref = 0x14;
        s1.arg = 1;
        s1.fvalue = 0.22f;
        s2.kind = 4;
        s2.ref = p->bld2->id;
        s2.arg = 1;
        r = ai_ChooseSubAction(0x18, p->id, 1, &s1, &s2);
        if (r) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
      gv_GetTableRecord(0x15, &d);
      if (!d.cur || util_Random(3) || ai_Partner) {
        if (o1->kind == 0) {
          /* @original cid is a local of this block: its slot is shared with g (the frame), so its
             scope ends before the gm_Mix call */
          {
            unsigned short cid;

            flags = AI_CHAIN_BEATUP;
            t = util_Random(0x20) + 32.0f;
            if (!ai_PickPartnerChain(p, 1, &flags, 0, t, &cid))
              return 0;
            c = &ai_Chars[cid];
          }
          if (c->money >= 2) {
            g = gm_Mix(p, c, 3);
            if (!(util_RandomF() + g >= 1.0f)) {
              s1.kind = 0xe;
              s1.ref = 3;
              s1.arg = 1;
              s1.fvalue = 0.0f;
              s2.kind = 0;
              s2.ref = 0;
              s2.arg = 0;
              r = ai_ChooseSubAction(0x18, p->id, 0, &s1, &s2);
              if (r) {
                *o1 = s1;
                *o2 = s2;
              }
              return r;
            }
            if (he_NoEvent4bPair(c, p) && he_NoEvent2ePair(c, p)) {
              o1->kind = 7;
              o1->ref = c->netId;
              o1->arg = 1;
              o1->fvalue = (float)(d.cur * 2 + 1);
              o1->arg2 = v;
              return 0x18;
            }
          }
        }
      }
    }
  }
  return 0;
}
/* 0x499f20, execute of 0x499c10 */

int ai_ExecuteBeatUp(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG msg;
  AICHAR *c;

  if (s1->kind != 7)
    return 0;
  c = gm_FindChar(s1->ref);
  if (!c)
    return 0;
  memset(&msg, 0, sizeof(msg));
  msg.type = HE_PRUEGEL;
  msg.to = p->netId;
  if (p->bld2)
    msg.fromId = p->bld2->id;
  else
    msg.fromId = -1;
  msg.flags = 1;
  msg.beatUp.cost = s1->arg2;
  msg.beatUp.ch = c->netId;
  msg.beatUp.obj = ord_RandomObjectId(c);
  ai_Actions[0x18].w3[0].w = ai_Actions[0x18].w1[0].w * s1->fvalue;
  ai_Actions[0x18].w3[1].w = ai_Actions[0x18].w1[1].w * s1->fvalue;
  ai_Actions[0x18].w3[2].w = ai_Actions[0x18].w1[2].w * s1->fvalue;
  ai_Actions[0x18].w3[3].w = ai_Actions[0x18].w1[3].w * s1->fvalue;
  cm_BeginGroup("pruegel");
  cm_SendLongMessage(&msg);
  cm_EndGroup("pruegel");
  return 0x18;
}
/* 0x49a020, decide: action 0x19 for a character with flag 0x4000 and little money */

int ai_DecideCitizenship(int a, AICHAR *p, int b, AIARG *o1, AIARG *o2) {
  int m;

  if (b != 1) {
    if (b != 0)
      return 0;
  } else if (o1->kind != 0xd || o1->ref != 2)
    return 0;
  {
    if (p->level < 2 && (p->flags1c8 & AI_CHF_CITIZENSHIP_DUE)) {
      m = gm_CharCurrency(p, ai_OwnPlayer);
      if (m >= 0 && !(m * 0.44f < 16000.0f)) {
        o1->kind = 0xd;
        o1->ref = 2;
        o1->arg = 1;
        return 0x19;
      }
    }
  }
  return 0;
}
/* 0x49a0a0, execute callback of "Buergerrecht" (0x19): pays 16000 to the object 0x115 of the building of kind 0xf,
   raises the character to rank 2 (field 0xd) with flag 0x4000, and a character of kind 5 tells every councillor
   (kind 6 / 7) about it with a rank message 0x69 dated 1..4 hours (and 0..49 minutes) ahead */

int ai_ExecuteCitizenship(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIBLD *b;
  AIOBJ *o;
  AITIME t;
  int i, n;
  int rank;

  b = gm_BuildQuery(1, 5, gt_RATHAUS);
  rank = 2;
  if (b == 0)
    return 0;
  o = gm_Query(b->objList, 2, 6, 0, ob_STADTKASSE);
  if (o == 0)
    return 0;
  cm_SendMoveGoodsUnchecked(o->objId, p->netId, 0, 16000);
  cm_BeginFieldBlock(p, p->netId);
  cm_AddFieldDelta(1, 1, AI_FIELD(AICHAR, level), &rank);
  cm_SendFieldDeltas();
  cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, 0, AI_CHF_CITIZENSHIP_DUE);
  t = ai_Time_rec;
  gm_AddTime(&t, util_Random(4) + 1, util_Random(8) * 7, 0);
  if (p->kind == AICHAR_COMPUTER) {
    n = 0;
    for (i = 0; i < 768; i++) {
      if (n >= (int)ai_NumPlayers)
        break;
      if (AICHAR_IS_HUMAN(ai_Chars[i].kind)) {
        AI_ZERO(&m, 0xf8);
        m.to = ai_Chars[i].netId;
        m.type = HE_TITEL_VERGABE;
        m.fromId = -1;
        m.flags = 9;
        m.time = t;
        m.rankUp.rank = 2;
        m.rankUp.ch = p->netId;
        cm_SendLongMessage(&m);
        n++;
      }
    }
  }
  return 0x19;
}
/* 0x49a290, decide callback of "ApsSparen" (0x1a): the sub-action 0x1a choice is taken unless it lowers a need
   (a weight of kind 0 below 0 in its short- or long-term block); without a choice, or when refused, it returns 0x1a
   with o1 / o2 untouched */

int ai_DecideSaveAps(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  AIACT *act;
  int r, k;

  if (f != 0)
    return 0;
  s1.arg = 1;
  s2.arg = 1;
  s1.kind = 0;
  s1.ref = 0;
  s2.kind = 0;
  s2.ref = 0;
  r = ai_ChooseSubAction(0x1a, p->id, 0, &s1, &s2);
  if (r == 0)
    goto refuse;
  act = &ai_Actions[r];
  for (k = 0; k < 4; k++) {
    if (act->w1[k].k == 0 && act->w1[k].w < 0.0f)
      goto refuse;
  }
  for (k = 0; k < 4; k++) {
    if (act->w2[k].k == 0 && act->w2[k].w < 0.0f)
      goto refuse;
  }
  *o1 = s1;
  *o2 = s2;
  return r;
refuse:
  return 0x1a;
}
/* 0x49a380, execute callback 0x1a */

int ai_ExecuteSaveAps(AICHAR *p, AIARG *s1, AIARG *s2) { return 0x1a; }
/* 0x49a390, decide callback of "UseObject (Military)" (0x1b): for one of the character's buildings of the kinds in
   mask 0x90010 (ai_PickActionBuilding) whose workers average at least 6 - a random 0..3 in AICHAR.b1c5, the good
   0x161: with fewer than six goods and none usable, the sub-action 0x1c to get it from the character (weight
   0.05; k is a or 0x1c, and only a = 0 gets this far), else with a usable one the action 0x1b on it (o1 kind 1,
   its inventory entry; o2 the building) */

int ai_DecideUseMilitaryObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k;
  int id;
  int st[3];
  G9REC rec;
  AIARG s1;
  AIARG s2;
  AIBLD *b;
  int i, n, sum, r;
  LARGE_INTEGER mask;

  k = a;
  if (a == 0)
    k = 0x1c;
  if (f != 0 || a != 0)
    return 0;
  mask.LowPart = 0x90010;
  mask.HighPart = 0;
  if (ai_PickActionBuilding(p, 4, mask.QuadPart, 0, 100.0f, &id) == 0)
    return 0;
  gm_FindById(&b, 0, 0, id);
  if (b == 0)
    return 0;
  n = 0;
  sum = 0;
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].bld == b) {
      n++;
      sum += ai_Chars[i].b1c5;
    }
  }
  if (util_Random(4) + (float)sum / n < 6.0f)
    return 0;
  memset(&rec, 0, sizeof(rec));
  rec.item = ob_SCHLEIFSTEIN;
  ai_FindWantedItems(p, 1, &rec, st);
  if (st[0] == 6 && st[2] == 0)
    return 0;
  if (st[1] == 1)
    return 0;
  if (st[0] < 6) {
    if (st[2] == 0) {
      AIARG s1, s2;

      s1.ref = rec.item;
      s2.ref = p->netId;
      s1.kind = 2;
      s1.arg = 1;
      s1.fvalue = 0.05f;
      s2.kind = 7;
      s2.arg = 1;
      r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
  } else if (st[2] == 0) {
    return 0;
  }
  s1.kind = 1;
  s1.ref = rec.entryId;
  s1.arg = 1;
  s2.kind = 4;
  s2.ref = b->id;
  *o1 = s1;
  s2.arg = -1;
  s2.arg2 = 0x1b;
  *o2 = s2;
  return 0x1b;
}
/* 0x49a5b0, execute callback 0x1b: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseMilitaryObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = s2->ref;
    u.arg = -1;
    u.effect = 0;
    u.handled = 0;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x1b].w3[0].w = ai_Actions[0x1b].w1[0].w * g->weight;
        return 0x1b;
      }
      if (u.effect == -1)
        ai_Actions[0x1b].w3[0].w = ai_Actions[0x1b].w1[0].w * g->weight * -0.5f;
      return 0x1b;
    }
  }
  return 0;
}
/* 0x49a690, decide callback of "UseObject (Ansehen)" (0x1c): of twelve reputation goods (0x155..0x2b6), with fewer
   than six goods and none of them usable, the sub-action 2 to get one fitting the office level (weight 0.05; o2
   the character itself); else with a usable one the action 0x1c on a random one (o1 kind 1, its inventory entry):
   goods 9 and 10 with a partner of the other / the same sex (ai_PickPartnerChain, o2 kind 7), good 8 through the
   sub-action 3 */

int ai_DecideUseReputationObject(int a, AICHAR *p, int f, AIARG *o1,
                                 AIARG *o2) {
  int k, i, r;
  AIARG s1;
  AIARG s2;
  int st[3];
  G9REC recs[12];
  AMTKIND kind;

  k = a;
  if (a == 0)
    k = 0x1c;
  if (f != 0 || a != 0)
    return 0;
  memset(recs, 0, sizeof(recs));
  recs[0].item = ob_SILBERRING;
  recs[1].item = ob_KAMM;
  recs[2].item = ob_SILBERKETTE;
  recs[3].item = ob_STAB_DES_EDELMANNS;
  recs[4].item = ob_GOLDKETTE;
  recs[5].item = ob_DIAMANT;
  recs[6].item = ob_GLUECKSSTEIN;
  recs[7].item = ob_LAGERPLAN;
  recs[8].item = ob_MOSCHUSDUFT;
  recs[9].item = ob_GEDICHT;
  recs[10].item = ob_KNOCHENARMREIF;
  recs[11].item = ob_GOLDGEWIRKTE_SCHAERPE;
  ai_FindWantedItems(p, 12, recs, st);
  if (st[0] == 6 && st[2] == 0)
    return 0;
  if (st[1] == 12)
    return 0;
  if (st[0] < 6) {
    if (st[2] == 0) {
      if (amt_GetKind(p->officeKind, &kind) == 0)
        i = 7;
      else if (kind.level < 4)
        i = 0;
      else
        i = kind.level < 7 ? 2 : 4;
      while (recs[i].value != 0)
        i = (i + 1) % 12;
      s1.ref = recs[i].item;
      s2.ref = p->netId;
      s1.kind = 2;
      s1.arg = 1;
      s1.fvalue = 0.05f;
      s2.kind = 7;
      s2.arg = 1;
      r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
  } else if (st[2] == 0) {
    return 0;
  }
  i = util_Random(12);
  while (recs[i].value < 1)
    i = (i + 1) % 12;
  s2.kind = 1;
  s2.ref = recs[i].entryId;
  s2.arg = 1;
  s1.kind = 0;
  s1.ref = -1;
  s1.arg = -1;
  s1.arg2 = 0x1c;
  if (i == 9) {
    int flags;
    unsigned short id;

    flags = (p->sex != 0 ? 1 : 2) | AI_CHAIN_USEREPUTATION;
    if (ai_PickPartnerChain(p, 1, &flags, 10.0f,
                            (float)util_Random(0x20) + 40.0f, &id) == 0)
      return 0;
    s1.kind = 7;
    s1.ref = ai_Chars[id].netId;
    s1.arg = -1;
  } else if (i == 10) {
    int flags;
    unsigned short id;

    flags = (p->sex != 1 ? 1 : 2) | AI_CHAIN_USEREPUTATION;
    if (ai_PickPartnerChain(p, 1, &flags, 10.0f,
                            (float)util_Random(0x20) + 40.0f, &id) == 0)
      return 0;
    s1.kind = 7;
    s1.ref = ai_Chars[id].netId;
    s1.arg = -1;
  } else if (i == 8) {
    r = ai_ChooseSubAction(k, p->id, 3, &s2, &s1);
    if (r != 0) {
      *o1 = s2;
      *o2 = s1;
    }
    return r;
  }
  *o1 = s2;
  *o2 = s1;
  return 0x1c;
}
/* 0x49aa80, execute callback 0x1c: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseReputationObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.effect = 0;
    u.handled = 0;
    u.target = s2->ref;
    u.arg = s2->arg;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x1c].w3[0].w = ai_Actions[0x1c].w1[0].w * g->weight;
        return 0x1c;
      }
      if (u.effect == -1)
        ai_Actions[0x1c].w3[0].w = ai_Actions[0x1c].w1[0].w * g->weight * -0.5f;
      return 0x1c;
    }
  }
  return 0;
}
/* 0x49ab60, decide callback of "UseObject (APS)" (0x1d), as ai_DecideUseReputationObject for the two goods 0x173
   and 0x15b: with fewer than six goods and neither usable, the sub-action 2 to get a random missing one; else the
   action 0x1d on a random usable one (o1 kind 1, its inventory entry), good 0x173 through the sub-action 4 */

int ai_DecideUseApsObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, i, r;
  int st[3];
  AIARG s1;
  AIARG s2;
  G9REC recs[2];

  k = a;
  if (a == 0)
    k = 0x1d;
  if (f == 0) {
    memset(recs, 0, sizeof(recs));
    recs[0].item = ob_AUSDAUERTRANK;
    recs[1].item = ob_GEHSTOCK;
    ai_FindWantedItems(p, 2, recs, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != 2) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          i = util_Random(2);
          while (recs[i].value != 0)
            i = (i + 1) % 2;
          s1.kind = 2;
          s1.ref = recs[i].item;
          s1.arg = 1;
          s2.arg = 1;
          s2.ref = p->netId;
          s1.fvalue = 0.05f;
          s2.kind = 7;
          r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
          if (r != 0) {
            *o1 = s1;
            *o2 = s2;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      i = util_Random(2);
      while (recs[i].value < 1)
        i = (i + 1) % 2;
      s2.kind = 1;
      s2.ref = recs[i].entryId;
      s2.arg = 1;
      s1.kind = 0;
      s1.ref = -1;
      s1.arg = -1;
      s1.arg2 = 0x1d;
      if (i == 0) {
        r = ai_ChooseSubAction(k, p->id, 4, &s2, &s1);
        if (r != 0) {
          *o1 = s2;
          *o2 = s1;
        }
        return r;
      }
      *o1 = s2;
      *o2 = s1;
      return 0x1d;
    }
  }
  return 0;
}
/* 0x49ad80, execute callback 0x1d: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseApsObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = -1;
    u.arg = -1;
    u.effect = 0;
    u.handled = 0;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x1d].w3[0].w = ai_Actions[0x1d].w1[0].w * g->weight;
        return 0x1d;
      }
      if (u.effect == -1)
        ai_Actions[0x1d].w3[0].w =
            -(ai_Actions[0x1d].w1[0].w * g->weight * 0.5f);
      return 0x1d;
    }
  }
  return 0;
}
/* 0x49ae50, decide callback of "UseObject (Bildung)" (0x1e), as ai_DecideUseReputationObject for the four goods
   0x168, 0x16c, 0x297 and 0x2b7: with fewer than six goods and none usable, the sub-action 2 to get a random missing
   one; else the action 0x1e on a random usable one (o1 kind 1, its inventory entry) */

int ai_DecideUseEducationObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, i, r;
  int st[3];
  AIARG s1;
  AIARG s2;
  G9REC recs[4];

  k = a;
  if (a == 0)
    k = 0x1e;
  if (f == 0) {
    memset(recs, 0, sizeof(recs));
    recs[0].item = ob_UEBER_TALENTE_I;
    recs[1].item = ob_UEBER_TALENTE_II;
    recs[2].item = ob_FLOETE;
    recs[3].item = ob_ZAUBERHUT;
    ai_FindWantedItems(p, 4, recs, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != 4) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          i = util_Random(4);
          while (recs[i].value != 0)
            i = (i + 1) % 4;
          s1.kind = 2;
          s1.ref = recs[i].item;
          s1.arg = 1;
          s2.arg = 1;
          s2.ref = p->netId;
          s1.fvalue = 0.05f;
          s2.kind = 7;
          r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
          if (r != 0) {
            *o1 = s1;
            *o2 = s2;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      i = util_Random(4);
      while (recs[i].value < 1)
        i = (i + 1) % 4;
      s1.kind = 1;
      s1.ref = recs[i].entryId;
      s1.arg = 1;
      *o1 = s1;
      s2.kind = 0;
      s2.ref = -1;
      s2.arg = -1;
      s2.arg2 = 0x1e;
      *o2 = s2;
      return 0x1e;
    }
  }
  return 0;
}
/* 0x49b050, execute callback 0x1e: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseEducationObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = -1;
    u.arg = -1;
    u.effect = 0;
    u.handled = 0;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x1e].w3[0].w = ai_Actions[0x1e].w1[0].w * g->weight;
        return 0x1e;
      }
      if (u.effect == -1)
        ai_Actions[0x1e].w3[0].w = -(ai_Actions[0x1e].w1[0].w * g->weight);
      return 0x1e;
    }
  }
  return 0;
}
/* 0x49b120, decide callback of "UseObject (Unversehrtheit)" (0x1f): the good 0x17e while the character has an
   ailment, else (one time in three) the good 0x175; with fewer than six goods and it not usable, the sub-action 2
   to get it (weight 0.05; o2 the character itself), else with it usable the sub-action 4 on it (o1 kind 1, its
   inventory entry) */

int ai_DecideUseHealthObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, r;
  int st[3];
  G9REC rec;
  AIARG s1;
  AIARG s2;

  k = a;
  if (a == 0)
    k = 0x1f;
  if (f == 0) {
    memset(&rec, 0, sizeof(rec));
    if (p->ailments != 0)
      rec.item = ob_KRAEUTERSCHNAPPS;
    else if (util_Random(3) != 0)
      return 0;
    else
      rec.item = ob_LEBENSELEXIR;
    ai_FindWantedItems(p, 1, &rec, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != 1) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          s1.ref = rec.item;
          s2.ref = p->netId;
          s1.kind = 2;
          s1.arg = 1;
          s1.fvalue = 0.05f;
          s2.kind = 7;
          s2.arg = 1;
          r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
          if (r != 0) {
            *o1 = s1;
            *o2 = s2;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      s1.ref = -1;
      s1.arg = -1;
      s2.ref = rec.entryId;
      s2.kind = 1;
      s2.arg = 1;
      s1.kind = 0;
      s1.arg2 = 0x1f;
      r = ai_ChooseSubAction(k, p->id, 4, &s2, &s1);
      if (r != 0) {
        *o1 = s2;
        *o2 = s1;
      }
      return r;
    }
  }
  return 0;
}
/* 0x49b2b0, execute callback 0x1f: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseHealthObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = -1;
    u.arg = -1;
    u.effect = 0;
    u.handled = 0;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x1f].w3[0].w = ai_Actions[0x1f].w1[0].w * g->weight;
        return 0x1f;
      }
      if (u.effect == -1)
        ai_Actions[0x1f].w3[0].w = -(ai_Actions[0x1f].w1[0].w * g->weight);
      return 0x1f;
    }
  }
  return 0;
}
/* 0x49b380, decide callback of "UseObject (Dynastie)" (0x20): the gifts 0x162..0x164 for a relative (3..7) younger
   than 40, else, with no relatives[0], the good 0x167 for the partner of the character's pair event 0x41 or the
   wedding ring 0x170; with fewer than six goods and none usable, the sub-action 2 to get a random missing one
   (weight 0.05; o2 the character itself), else the action 0x20 with a random usable one (o1 kind 1, its inventory
   entry) for the relative / the partner (o2 kind 7), the ring through the sub-action 3 */

int ai_DecideUseDynastyObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, i, n, r;
  AICHAR *w;
  AICHAR *c;
  AIJOB *j;
  int st[3];
  AIARG s1;
  AIARG s2;
  G9REC recs[3];

  k = a;
  if (a == 0)
    k = 0x20;
  if (f == 0 && a == 0) {
    for (i = 3; i < 8; i++) {
      c = gm_FindChar(p->relatives[i]);
      if (c != 0 && c->age < 40)
        break;
    }
    for (i = 3; i < 8; i++) {
      c = gm_FindChar(p->relatives[i]);
      if (c != 0 && c->age < 40)
        break;
    }
    memset(recs, 0, sizeof(recs));
    if (c != 0) {
      recs[0].item = ob_STEINKREISEL;
      recs[1].item = ob_STEINSOLDAT;
      recs[2].item = ob_SCHIEFERTAFEL;
      n = 3;
    } else {
      if (p->relatives[0] != -1)
        return 0;
      for (j = he_FindEvent(1, 0, HE_WERBUNG); j != 0; j = he_NextEvent()) {
        if (j->partner1 == (int)p->netId)
          break;
      }
      if (j != 0) {
        w = gm_FindChar(j->partner2);
        if (w == 0)
          return 0;
        recs[0].item = ob_GEDICHT;
        recs[1].item = 0;
        recs[2].item = 0;
        n = 1;
      } else {
        recs[0].item = ob_MOSCHUSDUFT; /* w stays unset: only the 0x167 case reads it */
        recs[1].item = 0;
        recs[2].item = 0;
        n = 1;
      }
    }
    ai_FindWantedItems(p, n, recs, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != n) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          i = util_Random(n);
          while (recs[i].value != 0)
            i = (i + 1) % n;
          s2.kind = 2;
          s2.ref = recs[i].item;
          s1.ref = p->netId;
          s2.arg = 1;
          s2.fvalue = 0.05f;
          s1.kind = 7;
          s1.arg = 1;
          r = ai_ChooseSubAction(k, p->id, 2, &s2, &s1);
          if (r != 0) {
            *o1 = s2;
            *o2 = s1;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      i = util_Random(n);
      while (recs[i].value < 1)
        i = (i + 1) % n;
      s2.kind = 1;
      s2.arg = 1;
      s2.ref = recs[i].entryId;
      s2.fvalue = 0.05f;
      switch (recs[i].item) {
      case ob_MOSCHUSDUFT:
        s1.kind = 0;
        s1.arg = -1;
        s1.ref = -1;
        break;
      case ob_GEDICHT:
        s1.ref = w->netId;
        s1.kind = 7;
        s1.arg = -1;
        break;
      case ob_STEINKREISEL:
      case ob_STEINSOLDAT:
      case ob_SCHIEFERTAFEL:
        s1.ref = c->netId;
        s1.kind = 7;
        s1.arg = -1;
        break;
      default:
        return 0;
      }
      s1.arg2 = 0x20;
      if (recs[i].item == ob_MOSCHUSDUFT) {
        r = ai_ChooseSubAction(k, p->id, 3, &s2, &s1);
        if (r != 0) {
          *o1 = s2;
          *o2 = s1;
        }
        return r;
      }
      *o1 = s2;
      *o2 = s1;
      return 0x20;
    }
  }
  return 0;
}
/* 0x49b6f0, execute callback of "UseObject (Dynastie)" (0x20): uses the good s1->ref of the character's inventory
   on the target s2->ref (ai_UseGood); when it took effect, the action's short-term weight w3[0] becomes w1[0]
   times the good's effect weight, when it backfired minus half of that; 0x20 when used, else 0 */

int ai_ExecuteUseDynastyObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = s2->ref;
    u.arg = -1;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x20].w3[0].w = ai_Actions[0x20].w1[0].w * g->weight;
        return 0x20;
      }
      if (u.effect == -1)
        ai_Actions[0x20].w3[0].w =
            -(ai_Actions[0x20].w1[0].w * g->weight * 0.5f);
      return 0x20;
    }
  }
  return 0;
}
/* 0x49b7c0, decide callback of "UseObject (Gemeinheit)" (0x21): of twelve mean goods (0x169..0x29c), with fewer than
   six goods and none usable, the sub-action 2 to get a random missing one (weight 0.05; o2 the character itself;
   k is 0x1c, not 0x21, as in the original); else a random usable one (o1 kind 1, its inventory entry) against
   partners (ai_PickPartnerChain): 0x169 / 0x16d two characters (o2 kind 7, both netIds), 0x177 the building of
   one (kind 4), 0x178 a building of the leader or the character (ai_PickActionBuilding, kind 4), the others one
   character (kind 7); all but the first two goods go through the sub-action 4 */

int ai_DecideUseMeanObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, i, n, r;
  unsigned int flags[2];
  unsigned short id[2];
  int v;
  LARGE_INTEGER mask;
  G9REC *rp;
  AIARG s1;
  AIARG s2;
  int st[3];
  G9REC recs[12];

  k = a;
  if (a == 0)
    k = 0x1c;
  if (f == 0 && a == 0) {
    memset(recs, 0, sizeof(recs));
    recs[0].item = ob_HASSTIRADE;
    recs[1].item = ob_BRIEF_AUS_ROM;
    recs[2].item = ob_KROETENSCHLEIM;
    recs[3].item = ob_UNKENDUNK;
    recs[4].item = ob_SCHAEDELBRAND;
    recs[5].item = ob_BLUME_DER_ZWIETRACHT;
    recs[6].item = ob_STARKBIER;
    recs[7].item = ob_DUNKLER_VERFALL;
    recs[8].item = ob_HEXERDOKUMENT_I;
    recs[9].item = ob_HEXERDOKUMENT_II;
    recs[10].item = ob_DORNROESCHENSPINDEL;
    recs[11].item = ob_VOODOOPUPPE;
    ai_FindWantedItems(p, 12, recs, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != 12) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          i = util_Random(12);
          while (recs[i].value != 0)
            i = (i + 1) % 12;
          s1.ref = recs[i].item;
          s1.kind = 2;
          s1.arg = 1;
          s1.fvalue = 0.05f;
          s2.kind = 7;
          s2.ref = p->netId;
          s2.arg = 1;
          r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
          if (r != 0) {
            *o1 = s1;
            *o2 = s2;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      i = util_Random(12);
      while (recs[i].value < 1)
        i = (i + 1) % 12;
      s1.kind = 1;
      s1.arg = 1;
      s1.fvalue = 0.05f;
      s1.ref = recs[i].entryId;
      rp = &recs[i];
      if (rp->item == ob_HASSTIRADE || rp->item == ob_BLUME_DER_ZWIETRACHT) {
        flags[0] = AI_CHAIN_MEAN;
        flags[1] = AI_CHAIN_MEAN;
        n = 2;
      } else if (rp->item == ob_DORNROESCHENSPINDEL) {
        flags[0] = AI_CHAIN_MEAN | 0x800;
        n = 1;
      } else {
        flags[0] = AI_CHAIN_MEAN;
        n = 1;
      }
      if (rp->item == ob_KROETENSCHLEIM)
        flags[0] |= 0x10000;
      if (rp->item == ob_UNKENDUNK) {
        mask.LowPart = 0xa07c4390;
        mask.HighPart = 1;
        v = -1;
        if (!(ai_Partner && (ai_PickActionBuilding(ai_Partner, 4, mask.QuadPart,
                                                   0, 100.0f, &v),
                             v != -1)) &&
            !ai_PickActionBuilding(p, 6, mask.QuadPart, 0,
                                   (float)util_Random(0x40), &v))
          return 0;
      } else if (ai_PickPartnerChain(p, n, (int *)flags, 0.0f,
                                     (float)util_Random(0x40), id) == 0) {
        return 0;
      }
      switch (rp->item) {
      case ob_HASSTIRADE:
      case ob_BLUME_DER_ZWIETRACHT:
        s2.ref = ai_Chars[id[0]].netId;
        s2.arg = ai_Chars[id[1]].netId;
        s2.kind = 7;
        break;
      case ob_BRIEF_AUS_ROM:
        s2.arg = -1;
        s2.ref = ai_Chars[id[0]].netId;
        s2.kind = 7;
        break;
      case ob_KROETENSCHLEIM:
        s2.kind = 4;
        s2.ref = ai_Chars[id[0]].bld2->id;
        s2.arg = -1;
        break;
      case ob_UNKENDUNK:
        s2.kind = 4;
        s2.ref = v;
        s2.arg = -1;
        break;
      case ob_STARKBIER:
      case ob_SCHAEDELBRAND:
      case ob_HEXERDOKUMENT_I:
      case ob_DUNKLER_VERFALL:
      case ob_HEXERDOKUMENT_II:
      case ob_DORNROESCHENSPINDEL:
      case ob_VOODOOPUPPE:
        s2.arg = -1;
        s2.ref = ai_Chars[id[0]].netId;
        s2.kind = 7;
        break;
      default:
        return 0;
      }
      s2.arg2 = 0x21;
      if (i > 1) {
        r = ai_ChooseSubAction(k, p->id, 4, &s1, &s2);
        if (r != 0) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
      *o1 = s1;
      *o2 = s2;
      return 0x21;
    }
  }
  return 0;
}
/* 0x49bc50, execute callback 0x21: uses the object s1->unk04 of the character's list, scales four needs */

int ai_ExecuteUseMeanObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = s2->ref;
    u.arg = s2->arg;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x21].w3[0].w = ai_Actions[0x21].w1[0].w * g->weight;
        ai_Actions[0x21].w3[1].w = ai_Actions[0x21].w1[1].w * g->weight;
        ai_Actions[0x21].w3[2].w = ai_Actions[0x21].w1[2].w * g->weight;
        ai_Actions[0x21].w3[3].w = ai_Actions[0x21].w1[3].w * g->weight;
        return 0x21;
      }
      if (u.effect == -1) {
        ai_Actions[0x21].w3[0].w =
            -(ai_Actions[0x21].w1[0].w * g->weight * 0.5f);
        ai_Actions[0x21].w3[1].w =
            -(ai_Actions[0x21].w1[1].w * g->weight * 0.5f);
        ai_Actions[0x21].w3[2].w =
            -(ai_Actions[0x21].w1[2].w * g->weight * 0.5f);
        ai_Actions[0x21].w3[3].w =
            -(ai_Actions[0x21].w1[3].w * g->weight * 0.5f);
      }
      return 0x21;
    }
  }
  return 0;
}
/* 0x49bd90, decide callback of "UseObject (Sicherheit)" (0x22), as ai_DecideUseReputationObject for ten goods
   (0x17c..0x2b3): with fewer than six goods and none usable, the sub-action 2 to get a random missing one (weight
   0.05; o2 the character itself); else the action 0x22 on a random usable one (o1 kind 1, its inventory entry),
   good 0x17c through the sub-action 4, 0x171 / 0x16f / 0x15c through the sub-action 3 */

int ai_DecideUseSafetyObject(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int k, i, r;
  int st[3];
  G9REC recs[10];

  k = a;
  if (a == 0)
    k = 0x22;
  if (f == 0 && a == 0) {
    memset(recs, 0, sizeof(recs));
    recs[0].item = ob_FAHNENBRAEU_PILSENER;
    recs[1].item = ob_HEILGENDUFT;
    recs[2].item = ob_DARTAGNANS_DUFT;
    recs[3].item = ob_SCHUTZKREUZ;
    recs[4].item = ob_GUERTEL_DER_METAPHYSIK;
    recs[5].item = ob_NEKROMANTENROBE;
    recs[6].item = ob_SCHAEDELKERZE;
    recs[7].item = ob_LEDERWAMS;
    recs[8].item = ob_WAFFENROCK;
    recs[9].item = ob_WOLLUMHANG;
    ai_FindWantedItems(p, 10, recs, st);
    if ((st[0] != 6 || st[2] != 0) && st[1] != 10) {
      if (st[0] < 6) {
        if (st[2] == 0) {
          AIARG s1;
          AIARG s2;

          i = util_Random(10);
          while (recs[i].value != 0)
            i = (i + 1) % 10;
          s1.ref = recs[i].item;
          s1.kind = 2;
          s1.arg = 1;
          s1.fvalue = 0.05f;
          s2.kind = 7;
          s2.ref = p->netId;
          s2.arg = 1;
          r = ai_ChooseSubAction(k, p->id, 2, &s1, &s2);
          if (r != 0) {
            *o1 = s1;
            *o2 = s2;
          }
          return r;
        }
      } else if (st[2] == 0) {
        return 0;
      }
      {
        AIARG s1;
        AIARG s2;

        i = util_Random(10);
        while (recs[i].value < 1)
          i = (i + 1) % 10;
        s1.ref = recs[i].entryId;
        s1.kind = 1;
        s1.arg = 1;
        s2.kind = 0;
        s2.ref = -1;
        s2.arg = -1;
        s2.arg2 = 0x22;
        if (i == 0) {
          r = ai_ChooseSubAction(k, p->id, 4, &s1, &s2);
        } else if (i < 4) {
          r = ai_ChooseSubAction(k, p->id, 3, &s1, &s2);
        } else {
          *o1 = s1;
          *o2 = s2;
          return 0x22;
        }
        if (r != 0) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
    }
  }
  return 0;
}
/* 0x49c000, execute callback 0x22: uses the object s1->unk04 of the character's list */

int ai_ExecuteUseSafetyObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = -1;
    u.arg = -1;
    u.effect = 0;
    u.handled = 0;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x22].w3[0].w = ai_Actions[0x22].w1[0].w * g->weight;
        return 0x22;
      }
      if (u.effect == -1)
        ai_Actions[0x22].w3[0].w = ai_Actions[0x22].w1[0].w * g->weight * -0.5f;
      return 0x22;
    }
  }
  return 0;
}
/* 0x49c0d0, eval callback for the goods actions 0x1c..0x22: decision 0x11 decides the rating */

int ai_EvalUsePerfume(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                      AIARG *o2) {
  AIDEC d;

  *a = 0.0f;
  *b = 0.0f;
  if (o2->arg2 >= 0x1c && o2->arg2 <= 0x22) {
    gv_GetTableRecord(0x11, &d);
    if (d.cur != 0)
      return ai_EvalGuiltWeights(a, b, i, p, &d);
    return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
  }
  return 0;
}
/* 0x49c170, decide callback 0x23 */

int ai_DecideUsePerfume(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  if (o1->kind == 1 && f == 3)
    return 0x23;
  return 0;
}
/* 0x49c190, execute callback 0x23: uses the object, the needs of action s2->unk10 scale those of 0x23 */

int ai_ExecuteUsePerfume(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = s2->ref;
    u.arg = s2->arg;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x23].w3[0].w = ai_Actions[s2->arg2].w1[0].w * g->weight;
        ai_Actions[0x23].w3[1].w = ai_Actions[s2->arg2].w1[1].w * g->weight;
        ai_Actions[0x23].w3[2].w = ai_Actions[s2->arg2].w1[2].w * g->weight;
        ai_Actions[0x23].w3[3].w = ai_Actions[s2->arg2].w1[3].w * g->weight;
        return 0x23;
      }
      if (u.effect == -1) {
        ai_Actions[0x23].w3[0].w =
            -(ai_Actions[s2->arg2].w1[0].w * g->weight * 0.5f);
        ai_Actions[0x23].w3[1].w =
            -(ai_Actions[s2->arg2].w1[1].w * g->weight * 0.5f);
        ai_Actions[0x23].w3[2].w =
            -(ai_Actions[s2->arg2].w1[2].w * g->weight * 0.5f);
        ai_Actions[0x23].w3[3].w =
            -(ai_Actions[s2->arg2].w1[3].w * g->weight * 0.5f);
      }
      return 0x23;
    }
  }
  return 0;
}
/* 0x49c320, eval callback for the goods actions 0x1c..0x22: decision 0x12 decides the rating */

int ai_EvalUseTrank(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                    AIARG *o2) {
  AIDEC d;

  *a = 0.0f;
  *b = 0.0f;
  if (o2->arg2 >= 0x1c && o2->arg2 <= 0x22) {
    gv_GetTableRecord(0x12, &d);
    if (d.cur != 0)
      return ai_EvalGuiltWeights(a, b, i, p, &d);
    return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
  }
  return 0;
}
/* 0x49c3c0, decide callback 0x24 */

int ai_DecideUseTrank(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  if (o1->kind == 1 && f == 4)
    return 0x24;
  return 0;
}
/* 0x49c3e0, execute callback 0x24: uses the object, the needs of action s2->unk10 scale those of 0x24 */

int ai_ExecuteUseTrank(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8USE u;
  AIOBJ *o;
  G9DOMIZIL *g;

  o = gm_Query(p->inventory, 1, 1, s1->ref);
  if (o == 0)
    return 0;
  g = ai_FindUsableGood(o->id);
  if (g != 0) {
    u.obj = o;
    u.target = s2->ref;
    u.arg = s2->arg;
    if (ai_UseGood(p, &u) == 1) {
      if (u.effect == 1) {
        ai_Actions[0x24].w3[0].w = ai_Actions[s2->arg2].w1[0].w * g->weight;
        ai_Actions[0x24].w3[1].w = ai_Actions[s2->arg2].w1[1].w * g->weight;
        ai_Actions[0x24].w3[2].w = ai_Actions[s2->arg2].w1[2].w * g->weight;
        ai_Actions[0x24].w3[3].w = ai_Actions[s2->arg2].w1[3].w * g->weight;
        return 0x24;
      }
      if (u.effect == -1) {
        ai_Actions[0x24].w3[0].w =
            -(ai_Actions[s2->arg2].w1[0].w * g->weight * 0.5f);
        ai_Actions[0x24].w3[1].w =
            -(ai_Actions[s2->arg2].w1[1].w * g->weight * 0.5f);
        ai_Actions[0x24].w3[2].w =
            -(ai_Actions[s2->arg2].w1[2].w * g->weight * 0.5f);
        ai_Actions[0x24].w3[3].w =
            -(ai_Actions[s2->arg2].w1[3].w * g->weight * 0.5f);
      }
      return 0x24;
    }
  }
  return 0;
}
/* 0x49c570, decide callback 0x25: spying on a character (0x49c700 sends "spionage"), if the character can pay for it */

int ai_DecideSpy(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  unsigned int flags;
  unsigned short id;
  int r, money, v, x;
  float w;
  AICHAR *c;

  flags = AI_CHAIN_SPY;
  r = util_Random(3);
  money = gm_CharCurrency(p, ai_OwnPlayer);
  if (f != 0)
    return 0;
  if (ai_PickPartnerChain(p, 1, (int *)&flags, 0,
                          (float)util_Random(0x19) + 10.0, &id) == 0)
    return 0;
  c = &ai_Chars[id];
  w = gm_GetWorth(p->id) * 0.005f;
  x = (int)(gm_GetWorth(c->id) * 0.005f + w);
  v = (int)(x * ((float)r * 0.33f + 1.0f));
  if (money * 0.22f < v)
    return 0;
  if (he_FindEvent(2, 0, HE_SPIONAGE, 2, (int)p->id) != 0)
    return 0;
  o1->kind = 7;
  o1->ref = c->netId;
  o1->arg = 1;
  o1->arg2 = v;
  o2->kind = 0;
  o2->ref = 0;
  o2->arg = 0;
  o2->arg2 = 0;
  return 0x25;
}
/* 0x49c700, execute callback 0x25: sends the "spionage" message */

int ai_ExecuteSpy(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;

  if (s1->kind != 7)
    return 0;
  m.type = HE_SPIONAGE;
  m.flags = 2;
  m.to = p->netId;
  m.fromId = -1;
  if (p->bld2)
    m.arg[0] = p->bld2->id;
  else
    m.arg[0] = -1;
  m.arg[6] = s1->ref;
  m.amount[2] = s1->arg2;
  cm_BeginGroup("spionage");
  cm_SendLongMessage(&m);
  cm_EndGroup("spionage");
  return 0x25;
}
/* 0x49c790, callback 0x0c: buy the good s1->unk04 at the place that sells it, if the character can pay
   (s1->fvalue in (0, 1) is the share of the money to use) */

int ai_DecideBuyMarketObject(int a, AICHAR *p, int f, AIARG *s1, AIARG *o) {
  AIOBJ *bld;
  AIOBJ *obj;
  int money;

  if (f == 2 && s1->kind == 2) {
    bld = gm_FindMarketObject(s1->ref);
    if (bld != 0) {
      obj = gm_Query(bld->list, 1, 0, s1->ref);
      if (obj != 0 && gm_ListAmount(bld, obj) >= 1) {
        money = gm_CharCurrency(p, ai_OwnPlayer);
        if (s1->fvalue > 0.0f && s1->fvalue < 1.0f)
          money = (int)(money * s1->fvalue);
        if (money >= (int)gm_GoodsPrice(s1->ref, ai_OwnPlayer)) {
          o->kind = 1;
          o->ref = bld->objId;
          o->arg = 1;
          return 0xc;
        }
      }
    }
  }
  return 0;
}
/* 0x49c880, execute callback 0x0c: the character buys the good s1->unk04 from s2->unk04 at its price */

int ai_ExecuteBuyMarketObject(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (s1->kind != 2)
    return 0;
  cm_SendExSellObject(p->netId, s2->ref, s1->ref, s1->arg, ai_OwnPlayer,
                      (int)gm_GoodsPrice(s1->ref, ai_OwnPlayer));
  return 0xc;
}
/* 0x49c8e0, decide callback 0x26 "Ablass Kaufen": on its year / hour slot, a character guilty enough buys an
   indulgence in a building (1, 5, 7) of another owner; the price depends on its worth, guilt and the owner's
   liking (half with the good 0x2c6), or it pays with its money field when that is 4 or more */

int ai_DecideBuyIndulgence(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int guilt, graves, i, money, w, c;
  float worth;
  AIBLD *b;
  AIBLD *list[8];

  if (f == 0 && (p->netId & 3) == ai_Time_rec.year % 4 &&
      (p->netId & 7) == (int)ai_Time_rec.hour % 8) {
    guilt = gv_CulpritGuilt(p->netId);
    graves = gv_CountOwnedGraves(p->netId);
    if (util_Random(8) + 8 <= guilt) {
      i = 0;
      b = gm_BuildQuery(1, 5, gt_KIRCHE);
      if (b != 0) {
        do {
          if (b->owner != 0xffff && b->owner != p->id && !(b->flags5a & 1))
            list[i++] = b;
        } while ((b = gm_BuildNext()) != 0);
        if (i != 0) {
          b = list[util_Random(i)];
          if (p->money < 4) {
            /* the price: the character's worth, its guilt and the owner's liking, clamped */
            money = gm_CharCurrency(p, ai_OwnPlayer);
            worth = gm_GetWorth(p->id) * 0.005f;
            w = (int)((float)((200.0f - gm_Liking(p->id, b->owner, 1)) *
                              0.01f) *
                      guilt * worth);
            w = (int)min(max(w * 0.01, 3200.0), 320000.0);
            if (ai_InventoryHas(p, ob_TRUNK_DES_7_SINNS))
              w /= 2;
            if (!(w > money * 0.44f)) {
              if (graves <= 1)
                graves = 1;
              o1->kind = 4;
              o1->ref = b->id;
              o1->arg2 = w;
              o1->fvalue = (float)graves;
              o2->kind = 0x12;
              return 0x26;
            }
          } else {
            c = p->money / 2;
            c += c & 1;
            w = c / 2;
            if (w > graves) {
              w = graves;
              c = graves * 2;
            }
            o1->kind = 4;
            o1->ref = b->id;
            o1->arg2 = c;
            o1->fvalue = (float)w;
            o2->kind = 0xf;
            return 0x26;
          }
        }
      }
    }
  }
  return 0;
}
/* 0x49cb60, execute callback 0x26: pays the rent (s2->kind 0x12, with a message) or takes over the rooms
   (s2->kind 0xf) of the building s1->unk04 */

int ai_ExecuteBuyIndulgence(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIBLD *b;
  AIOBJ *o;
  int n, d;

  if (s1->kind != 4)
    return 0;
  b = gm_BuildQuery(1, 1, s1->ref);
  if (b == 0 || b->owner == 0xffff)
    return 0;
  o = gm_Query(b->objList, 2, 6, 0, ob_KIRCHE_BEICHTSTUHLRAUM);
  if (s2->kind == 0x12) {
    n = s1->arg2;
    d = (int)((float)n / log10(n));
    cm_BeginFieldBlock(p, p->netId);
    cm_AddFieldValues(4, 1, 0x1ac, &s1->arg2);
    cm_SendFieldDeltas();
    cm_SendMoveGoodsUnchecked(-1, p->netId, ai_OwnPlayer, s1->arg2);
    cm_SendMoveGoodsUnchecked(ai_Chars[b->owner].netId, -1, ai_OwnPlayer, d);
    gv_RetireCrimesOf(p->netId, (int)s1->fvalue);
    ai_ShowIndulgenceNews(p, &ai_Chars[b->owner], b, d, s1->arg2);
    ai_Actions[0x26].w3[0].w = ai_Actions[0x26].w1[0].w * s1->fvalue;
    ai_Actions[0x26].w3[1].w = ai_Actions[0x26].w1[1].w * s1->fvalue;
    ai_Actions[0x26].w3[2].w = ai_Actions[0x26].w1[2].w * s1->fvalue;
    return 0x26;
  }
  if (s2->kind == 0xf && o != 0) {
    gv_RetireCrimesOf(p->netId, (int)s1->fvalue);
    gm_SendMoneyDelta(p->netId, -s1->arg2);
    gm_SendMoneyDelta(ai_Chars[b->owner].netId, 1);
    ai_ShowPaymentNews(p, &ai_Chars[b->owner], b);
    return 0x26;
  }
  return 0;
}
/* 0x49cd30, decide callback 0x27: what 0x4a9a00 decides */

int ai_DecideUseOffice(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;

  if (a != 0)
    return 0;
  if (f != 0)
    return 0;
  s1.kind = 0;
  s1.ref = 0;
  s1.arg = 0;
  if (ai_DecideLeisureAction(0, p, 0, &s1, &s2) == 0)
    return 0;
  *o1 = s1;
  *o2 = s2;
  return 0x27;
}
/* 0x49cdb0, execute callback 0x27 */

int ai_ExecuteUseOffice(AICHAR *p, AIARG *s1, AIARG *s2) {
  return ai_CheckLeisureAction(p, s1, s2) ? 0x27 : 0;
}
/* 0x49cdd0, eval callback 0x27: decision 0x13 decides the rating */

int ai_EvalThreaten(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                    AIARG *o2) {
  AIDEC d;

  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(0x13, &d);
  if (d.cur != 0)
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
}
/* 0x49ce50, decide callback 0x28 "Drohen": first a house (sub-action kind 5) or the good 0x15 for it,
   else threaten a little-known character (ai_DecideLittleKnownChar): directly when random + gm_Mix >= 1,
   else through the sub-action (kind 4, ref 3) first */

int ai_DecideThreaten(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  float g;
  AICHAR *c;
  int r;

  if (f == 0) {
    if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
      s1.arg = 1;
      s1.kind = 5;
      s1.ref = 4;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = ai_ChooseSubAction(0x28, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
    if (p->kind == AICHAR_CITIZEN) {
      if (!(p->flags1e8 & AI_CHF3_MAY_DEFAME))
        return 0;
    } else if (!gm_Query(p->bld2->objList, 2, 6, 0, ob_BIBLIOTHEK)) {
      s1.kind = 2;
      s1.ref = 0x15;
      s1.arg = 1;
      s1.fvalue = 0.44f;
      s2.kind = 4;
      s2.ref = p->bld2->id;
      s2.arg = 1;
      r = ai_ChooseSubAction(0x28, p->id, 1, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
    memset(&s1, 0, sizeof(s1));
    memset(&s2, 0, sizeof(s2));
    if (ai_DecideLittleKnownChar(p, &s1, &s2) == 0)
      return 0;
    c = &ai_Chars[s2.arg2];
    g = gm_Mix(p, c, 4);
    if (!(util_RandomF() + g >= 1.0f)) {
      s1.kind = 4;
      s1.ref = 3;
      s1.arg = 1;
      s1.fvalue = 0.0f;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = ai_ChooseSubAction(0x28, p->id, 0, &s1, &s2);
      if (r) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    }
    *o1 = s1;
    *o2 = s2;
    return 0x28;
  }
  return 0;
}
/* 0x49d030, execute callback 0x28 */

int ai_ExecuteThreaten(AICHAR *p, AIARG *s1, AIARG *s2) {
  return aip_ExecDrohen(p, s1, s2) ? 0x28 : 0;
}
/* 0x49d050, eval callback 0x28: decision 3 decides the rating; none while f is set */

int ai_EvalPamphlets(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                     AIARG *o2) {
  AIDEC d;

  if (f != 0) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(3, &d);
  if (d.cur != 0)
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
}
/* 0x49d0f0, decide callback 0x29 "Pamphlete": as 0x28 (house first), then the character
   ai_PickPamphletTarget finds; flag 0x100 of flags1e8 makes it rare (1 in 4) */

int ai_DecidePamphlets(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  AIARG t1;
  AIARG t2;
  int r;

  if (f == 0 && (!(p->flags1e8 & AI_CHF3_PAMPHLETS) || util_Random(4) == 0)) {
    if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
      /* no house: get one first */
      s1.arg = 1;
      s1.kind = 5;
      s1.ref = 4;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = ai_ChooseSubAction(0x28, p->id, 1, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    } else {
      if (p->kind == AICHAR_CITIZEN) {
        /* kind 3 only with flag 4 */
        if (!(p->flags1e8 & AI_CHF3_MAY_DEFAME))
          return 0;
      } else if (gm_Query(p->bld2->objList, 2, 6, 0, ob_BIBLIOTHEK) == 0) {
        /* a house without the good 0x15: buy it for the house */
        s1.kind = 2;
        s1.ref = 0x15;
        s1.arg = 1;
        s1.fvalue = 0.44f;
        s2.kind = 4;
        s2.ref = p->bld2->id;
        s2.arg = 1;
        r = ai_ChooseSubAction(0x29, p->id, 1, &s1, &s2);
        if (r != 0) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
      memset(&t1, 0, sizeof(t1));
      memset(&t2, 0, sizeof(t2));
      if (ai_PickPamphletTarget(p, &t1, &t2) == 0)
        return 0;
      *o1 = t1;
      *o2 = t2;
      return 0x29;
    }
  }
  return 0;
}
/* 0x49d280, execute callback 0x29: sets flag 0x100 of +0x1e8 */

int ai_ExecutePamphlets(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (aip_ExecPamphlet(p, s1, s2) != 0) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1e8), 4, AI_CHF3_PAMPHLETS, 0);
    return 0x29;
  }
  return 0;
}
/* 0x49d2d0, decide callback 0x2a "Anschwaerzen": as 0x28 (house first), then the pair of characters
   ai_DecideCharPair finds; flag 0x200 of flags1e8 makes it rare (1 in 8) */

int ai_DecideDenounce(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  int r;

  if (f == 0 && (!(p->flags1e8 & AI_CHF3_DENOUNCED) || util_Random(8) == 0)) {
    if (p->bld2 == 0 && p->kind != AICHAR_CITIZEN) {
      /* no house: get one first */
      s1.arg = 1;
      s1.kind = 5;
      s1.ref = 4;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = ai_ChooseSubAction(0x28, p->id, 1, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
      }
      return r;
    } else {
      if (p->kind == AICHAR_CITIZEN) {
        /* kind 3 only with flag 4 */
        if (!(p->flags1e8 & AI_CHF3_MAY_DEFAME))
          return 0;
      } else if (gm_Query(p->bld2->objList, 2, 6, 0, ob_BIBLIOTHEK) == 0) {
        /* a house without the good 0x15: buy it for the house */
        s1.kind = 2;
        s1.ref = 0x15;
        s1.arg = 1;
        s1.fvalue = 0.44f;
        s2.kind = 4;
        s2.ref = p->bld2->id;
        s2.arg = 1;
        r = ai_ChooseSubAction(0x28, p->id, 1, &s1, &s2);
        if (r != 0) {
          *o1 = s1;
          *o2 = s2;
        }
        return r;
      }
      memset(&s1, 0, sizeof(s1));
      memset(&s2, 0, sizeof(s2));
      if (ai_DecideCharPair(p, &s1, &s2) == 0)
        return 0;
      *o1 = s1;
      *o2 = s2;
      return 0x2a;
    }
  }
  return 0;
}
/* 0x49d460, execute callback 0x2a: sets flag 0x200 of +0x1e8 */

int ai_ExecuteDenounce(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (aip_ExecAnschwaerzen(p, s1, s2) != 0) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1e8), 4, AI_CHF3_DENOUNCED, 0);
    return 0x2a;
  }
  return 0;
}
/* 0x49d4b0, eval callback 0x2a: decision 4 decides the rating; none while f is set */

int ai_EvalInsult(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                  AIARG *o2) {
  AIDEC d;

  if (f != 0) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(4, &d);
  if (d.cur != 0)
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
}
/* 0x49d550, decide callback 0x2b: what 0x4aa120 finds for the kind 0x10 / 8 */

int ai_DecideInsult(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;

  if (f == 0) {
    memset(&s1, 0, sizeof(s1));
    memset(&s2, 0, sizeof(s2));
    s1.arg = 0;
    s1.kind = 0x10;
    s1.ref = 8;
    if (ai_DecideVisitAction(a, p, 0, &s1, &s2) != 0) {
      *o1 = s1;
      *o2 = s2;
      return 0x2b;
    }
  }
  return 0;
}
/* 0x49d5e0, execute callback 0x2b */

int ai_ExecuteInsult(AICHAR *p, AIARG *s1, AIARG *s2) {
  return ai_CheckVisitAction(p, s1, s2) ? 0x2b : 0;
}
/* 0x49d600, eval callback 0x2b: decision 0x16 decides the rating; none while f is set */

int ai_EvalBlackmail(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                     AIARG *o2) {
  AIDEC d;

  if (f != 0) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  *a = 0.0f;
  *b = 0.0f;
  gv_GetTableRecord(0x16, &d);
  if (d.cur != 0)
    return ai_EvalGuiltWeights(a, b, i, p, &d);
  return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
}
/* 0x49d6a0, decide callback 0x2c: what 0x4aa120 finds for the kind 0x10 / 4 */

int ai_DecideBlackmail(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;

  if (f == 0) {
    memset(&s1, 0, sizeof(s1));
    memset(&s2, 0, sizeof(s2));
    s1.arg = 0;
    s1.kind = 0x10;
    s1.ref = 4;
    if (ai_DecideVisitAction(a, p, 0, &s1, &s2) != 0) {
      *o1 = s1;
      *o2 = s2;
      return 0x2c;
    }
  }
  return 0;
}
/* 0x49d730, execute callback 0x2c */

int ai_ExecuteBlackmail(AICHAR *p, AIARG *s1, AIARG *s2) {
  return ai_CheckVisitAction(p, s1, s2) ? 0x2c : 0;
}
/* 0x49d750, decide callback 0x2d: what 0x4aa120 finds */

int ai_DecideUsePrivileges(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;

  if (a != 0)
    return 0;
  if (f != 0)
    return 0;
  s1.kind = 0;
  s1.ref = 0;
  s1.arg = 0;
  if (ai_DecideVisitAction(0, p, 0, &s1, &s2) == 0)
    return 0;
  *o1 = s1;
  *o2 = s2;
  return 0x2d;
}
/* 0x49d7d0, execute callback 0x2d */

int ai_ExecuteUsePrivileges(AICHAR *p, AIARG *s1, AIARG *s2) {
  return ai_CheckVisitAction(p, s1, s2) ? 0x2d : 0;
}
/* 0x49d7f0, eval callback 0x2e "Buergermeister" (only for the holder of office 0xf): rated on the current need
   and three times higher when statistic 3 of ord_GetStatistics is above (mood[10][0] - 2) * 0.4 */

int ai_EvalMayor(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                 AIARG *o2) {
  ORDSTATS d;

  if (p->officeKind != 0xf) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  *a = 0.0f;
  *b = 0.0f;
  ord_GetStatistics(&d);
  if (d.col[3] > (float)((p->mood[10][0] - 2.0) * 0.4f)) {
    ai_EvalCurrentNeed(a, b, i, p, f, o1, o2);
    *a *= 3.0f;
    *b *= 3.0f;
    return 1;
  }
  return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
}
/* 0x49d8d0, decide callback 0x2e "Buergermeister" (only for the holder of office 0xf), with the money of the
   list in object 0x115 of the first building of kind 1: when statistic 3 of ord_GetStatistics is above
   (mood[10][0] - 2) * 0.4, upgrade a free building of type 1 to type 2 or of type 2 to type 3 (o1 kind 4,
   ref 2 / 3, o2 the building),
   else build type 1 (ai_CanBuildType); otherwise renovate the lowest-level building of kind 1 (level < 0x50,
   sub-action 0xf) */

int ai_DecideMayor(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIBLD *best, *rec, *b;
  AIBLD *spare
      [3]; /* per building type 1..3 (index type - 1): the last one not flagged 0x45 */
  AIOBJ *o;
  unsigned char k;
  unsigned short fl;
  signed char lvl;
  int count[3]; /* per building type 1..3: how many */
  int n, money, v;
  ORDSTATS d;

  best = 0;
  spare[0] = 0;
  spare[1] = 0;
  count[0] = 0;
  count[1] = 0;
  if (a != 0 || f != 0 || p->officeKind != 0xf)
    return 0;
  b = gm_FirstBuilding(1);
  if (b == 0)
    return 0;
  o = gm_Query(b->objList, 2, 6, 0, ob_STADTKASSE);
  money = gm_SumListAmounts(o->list, ai_OwnPlayer);
  ord_GetStatistics(&d);
  rec = ai_lpBuildings;
  for (n = 0x100; n != 0; n--, rec++) {
    k = rec->type;
    if (k == 0 || ai_BTypesPtr[rec->type].kind != gt_PERSONALWOHNUNG)
      continue;
    fl =
        rec->flags5a; /* the original tests fl again below (no threading of the first test) */
    if (rec->flags5a & 0x45)
      continue;
    lvl = rec->level;
    if (lvl < 0x50 && (best == 0 || best->level > lvl))
      best = rec;
    if (k == gb_ARBEITERUNTERKUNFT_GROSS)
      continue;
    if (k == gb_ARBEITERUNTERKUNFT_MITTEL) {
      count[1]++;
      if (!(fl & 0x45))
        spare[1] = rec;
    } else {
      count[0]++;
      if (!(fl & 0x45))
        spare[0] = rec;
    }
  }
  if (d.col[3] > (float)((p->mood[10][0] - 2.0) * 0.4f)) {
    if (count[0] != 0 && spare[0] != 0) {
      o1->kind = 4;
      o1->ref = 2;
      if (gm_BuildingKindValue(2) * 0.4f > money)
        return 0;
      o1->arg = 1;
      o2->kind = 4;
      o2->ref = spare[0]->id;
      o2->arg = 1;
      return 0x2e;
    }
    if (count[1] != 0 && spare[1] != 0) {
      o1->kind = 4;
      o1->ref = 3;
      if (gm_BuildingKindValue(3) * 0.4f > money)
        return 0;
      o1->arg = 1;
      o2->kind = 4;
      o2->ref = spare[1]->id;
      o2->arg = 1;
      return 0x2e;
    }
    {
      AIARG s1;
      AIARG s2;

      s1.kind = 5;
      s1.ref = 1;
      if (gm_BuildingKindValue(1) * 1.2f > money)
        return 0;
      s1.arg = 1;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      if (ai_CanBuildType(0, p, 1, &s1, &s2, 1) == 0)
        return 0;
      *o1 = s1;
      *o2 = s2;
      return 0x2e;
    }
  }
  if (best == 0)
    return 0;
  {
    AIARG s1;
    AIARG s2;

    lvl = best->level;
    if (lvl - util_Random(0x20) >= 0x42)
      return 0;
    s1.ref = best->id;
    s1.kind = 4;
    s1.arg = 1;
    if (lvl < 0x21)
      s1.arg2 = 0x32;
    else
      s1.arg2 = lvl < 0x42 ? 30 : 10;
    s2.ref = o->objId;
    s2.arg = money;
    s2.arg2 = 1;
    s2.kind = 1;
    v = ai_ChooseSubAction(0xf, p->id, 0, &s1, &s2);
    if (v == 0)
      return 0;
    *o1 = s1;
    *o2 = s2;
    return v;
  }
}
/* 0x49dc10, execute callback 0x2e: upgrades ("upgr_arbeiter_unterk", s2->kind 4) or builds
   ("bau_arbeiter_unterk") the workers' lodging, paid to 0x504a80(1) */

int ai_ExecuteMayor(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIOBJ *c;

  c = gm_PlayerSeat(1);
  if (c == 0 || p->officeKind != 0xf)
    return 0;
  if (s2->kind == 4) {
    memset(&m, 0, sizeof(m));
    m.type = HE_GEB_UPGRADEN;
    m.to = p->netId;
    m.fromId = s2->ref;
    m.flags = 1;
    m.time = ai_Time_rec;
    m.arg[0] = s2->ref;
    cm_BeginGroup("upgr_arbeiter_unterk");
    cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer,
                     (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
    cm_SendLongMessage(&m);
    cm_EndGroup("upgr_arbeiter_unterk");
    return 0x2e;
  }
  cm_BeginGroup("bau_arbeiter_unterk");
  if (ai_ExecBuildBuilding(ai_PlayerChar, s1, s2) != 0) {
    cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer, gm_BuildingKindValue(s1->ref));
    cm_EndGroup("bau_arbeiter_unterk");
    return 0x2e;
  }
  cm_EndGroup("bau_arbeiter_unterk");
  return 0;
}
/* 0x49dd90, decide callback 0x15 (characters with +0x166 == 0xf): up to four tries to find a good to sell
   (as 0x499400 in am.c) */

int ai_DecideMayorUpgrade(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  AIBLD *y;
  LARGE_INTEGER m;
  int n, x, w, z, r;

  if (f != 0 || p->officeKind != 0xf || o1->kind != 0)
    return 0;
  if (a != 0 && p->sel != 6 && p->sel != 9)
    return 0;
  for (n = 4; n != 0; n--) {
    m.LowPart = 2;
    m.HighPart = 0;
    if (!ai_PickActionBuilding(p, 2, m.QuadPart, 0, 100.0f, &x))
      continue;
    gm_FindById(&y, 0, 0, x);
    if (y == 0)
      continue;
    if (!ai_FindGoodToMake(&w, &z, y, 0))
      continue;
    s1.kind = 2;
    s1.ref = w;
    s1.arg = 1;
    if (z != -1) {
      s2.kind = 1;
      s2.ref = z;
    } else {
      s2.kind = 4;
      s2.ref = y->id;
    }
    s2.arg = 1;
    s2.fvalue = 0.44f;
    r = ai_ChooseSubAction(0x15, p->id, 1, &s1, &s2);
    if (r != 0) {
      *o1 = s1;
      *o2 = s2;
      return r;
    }
  }
  return 0;
}
/* 0x49def0, decide callback of "Buergermeister Rathaus" (0x31, characters with +0x166 == 0xf): for the town
   hall found by ai_PickActionBuilding (mask 0x8000): raise its level (when low), make and sell a good there,
   or upgrade it (type 0x24 -> 0x25, 0x25 -> 0x26) when the statistic and the money in its object 0x115 allow */

int ai_DecideMayorTownHall(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  AIBLD *y;
  AIOBJ *o;
  LARGE_INTEGER m;
  ORDSTATS d;
  int x, w, z, r, money, act, v;
  signed char lvl;

  m.LowPart = 0x8000;
  m.HighPart = 0;
  if (f != 0 || p->officeKind != 0xf || o1->kind != 0)
    return 0;
  if (a != 0 && p->sel != 7 && p->sel != 6)
    return 0;
  if (!ai_PickActionBuilding(p, 2, m.QuadPart, 0, 100.0f, &x))
    return 0;
  gm_FindById(&y, 0, 0, x);
  if (y == 0)
    return 0;
  o = gm_Query(y->objList, 2, 6, 0, ob_STADTKASSE);
  money = gm_SumListAmounts(o->list, ai_OwnPlayer);
  if (!(y->flags5a & 4) && y->level < util_Random(0x40) + 0x25) {
    s1.kind = 4;
    s1.ref = y->id;
    s1.arg = 1;
    lvl = y->level;
    if (lvl < 0x21)
      s1.arg2 = 0x32;
    else
      s1.arg2 = lvl < 0x42 ? 30 : 10;
    s2.kind = 1;
    s2.ref = o->objId;
    s2.arg = money;
    s2.arg2 = 1;
    r = ai_ChooseSubAction(0xf, p->id, 0, &s1, &s2);
    if (r != 0) {
      *o1 = s1;
      *o2 = s2;
      return r;
    }
  }
  if (ai_FindGoodToMake(&w, &z, y, 0)) {
    s1.kind = 2;
    s1.ref = w;
    s1.arg = 1;
    if (z != -1) {
      s2.kind = 1;
      s2.ref = z;
    } else {
      s2.kind = 4;
      s2.ref = y->id;
    }
    s2.arg = 1;
    s2.fvalue = 0.44f;
    r = ai_ChooseSubAction(0x15, p->id, 1, &s1, &s2);
    if (r != 0) {
      *o1 = s1;
      *o2 = s2;
      return r;
    }
  }
  if (y->flags5a & 0x41)
    return 0;
  ord_GetStatistics(&d);
  if (y->type == gb_VERWALTUNGSHAUS) {
    act = 0x25;
    if (util_Random(0x200) + d.base < 1250.0f)
      return 0;
  } else if (y->type == gb_RATSSITZ) {
    act = 0x26;
    if (util_Random(0x400) + d.base < 5000.0f)
      return 0;
  } else
    return 0;
  if (gm_BuildingKindValue(act) * 0.4f > money)
    return 0;
  o1->kind = 4;
  o1->ref = act;
  o1->arg = 1;
  o1->arg2 = 0;
  o2->kind = 4;
  o2->ref = y->id;
  o2->arg2 = 0;
  o2->arg = 1;
  return 0x31;
}
/* 0x49e230, execute callback 0x31: upgrades the town hall ("upgr_rathaus"), paid to 0x504a80(1) */

int ai_ExecuteMayorTownHall(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIOBJ *c;

  c = gm_PlayerSeat(1);
  if (c == 0)
    return 0;
  if (p->officeKind != 0xf)
    return 0;
  if (s2->kind != 4 && s1->arg2 != 0)
    return 0;
  memset(&m, 0, sizeof(m));
  m.type = HE_GEB_UPGRADEN;
  m.to = p->netId;
  m.fromId = s2->ref;
  m.flags = 1;
  m.time = ai_Time_rec;
  m.arg[0] = s2->ref;
  cm_BeginGroup("upgr_rathaus");
  cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer,
                   (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
  cm_SendLongMessage(&m);
  cm_EndGroup("upgr_rathaus");
  return 0x31;
}
/* 0x49e350, decide callback of "Buergermeister Kerker" (0x3c, characters with +0x166 == 0xf): as
   ai_DecideMayorTownHall for the prison found with mask 0x40, paid from the seat object of player 1
   (gm_PlayerSeat); upgrades type 0x11 -> 0x12, 0x12 -> 0x13 */

int ai_DecideMayorPrison(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  AIBLD *y;
  AIOBJ *o;
  LARGE_INTEGER m;
  ORDSTATS d;
  int x, w, z, r, money, act;
  signed char lvl;

  gm_PlayerSeat(1);
  m.LowPart = 0x40;
  m.HighPart = 0;
  if (f != 0 || p->officeKind != 0xf || o1->kind != 0)
    return 0;
  if (a != 0 && p->sel != 7 && p->sel != 6)
    return 0;
  if (!ai_PickActionBuilding(p, 2, m.QuadPart, 0, 100.0f, &x))
    return 0;
  gm_FindById(&y, 0, 0, x);
  if (y == 0)
    return 0;
  o = gm_PlayerSeat(1);
  if (o == 0)
    return 0;
  money = gm_SumListAmounts(o->list, ai_OwnPlayer);
  if (!(y->flags5a & 4) && y->level < util_Random(0x40) + 0x25) {
    s1.kind = 4;
    s1.ref = y->id;
    s1.arg = 1;
    lvl = y->level;
    if (lvl < 0x21)
      s1.arg2 = 0x32;
    else
      s1.arg2 = lvl < 0x42 ? 30 : 10;
    s2.kind = 1;
    s2.ref = o->objId;
    s2.arg = money;
    s2.arg2 = 1;
    r = ai_ChooseSubAction(0xf, p->id, 0, &s1, &s2);
    if (r != 0) {
      *o1 = s1;
      *o2 = s2;
      return r;
    }
  }
  if (ai_FindGoodToMake(&w, &z, y, 0)) {
    s1.kind = 2;
    s1.ref = w;
    s1.arg = 1;
    if (z != -1) {
      s2.kind = 1;
      s2.ref = z;
    } else {
      s2.kind = 4;
      s2.ref = y->id;
    }
    s2.arg = 1;
    s2.fvalue = 0.44f;
    r = ai_ChooseSubAction(0x15, p->id, 1, &s1, &s2);
    if (r != 0) {
      *o1 = s1;
      *o2 = s2;
      return r;
    }
  }
  if (y->flags5a & 0x41)
    return 0;
  ord_GetStatistics(&d);
  if (y->type == gb_GEFAENGNIS) {
    act = 0x12;
    if (util_Random(0x200) + d.base < 1250.0f)
      return 0;
  } else if (y->type == gb_SCHULDTURM) {
    act = 0x13;
    if (util_Random(0x400) + d.base < 5000.0f)
      return 0;
  } else
    return 0;
  if (gm_BuildingKindValue(act) * 0.4f > money)
    return 0;
  o1->kind = 4;
  o1->ref = act;
  o1->arg = 1;
  o1->arg2 = 0;
  o2->kind = 4;
  o2->ref = y->id;
  o2->arg = 1;
  o2->arg2 = 0;
  return 0x3c;
}
/* 0x49e680, execute callback 0x3c: upgrades ("upgr_kerker"), paid to 0x504a80(1) */

int ai_ExecuteMayorPrison(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIOBJ *c;

  c = gm_PlayerSeat(1);
  if (c == 0)
    return 0;
  if (p->officeKind != 0xf)
    return 0;
  if (s2->kind != 4 && s1->arg2 != 0)
    return 0;
  memset(&m, 0, sizeof(m));
  m.type = HE_GEB_UPGRADEN;
  m.to = p->netId;
  m.fromId = s2->ref;
  m.flags = 1;
  m.time = ai_Time_rec;
  m.arg[0] = s2->ref;
  cm_BeginGroup("upgr_kerker");
  cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer,
                   (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
  cm_SendLongMessage(&m);
  cm_EndGroup("upgr_kerker");
  return 0x3c;
}
/* 0x49e7a0, decide callback of "Baumeister" (0x2f, characters with +0x166 == 0xa, from year 4 on, when the
   object 0x115 of building 1 holds (rand(3000) + 1000) * 32): raise the level of a building of kind 3; else
   (1 in 8) upgrade a free building of kind 3 to type 9, one of type 9 to type 10, or build type 8 */

int ai_DecideMasterBuilder(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIBLD *best[3], *b,
      *rec; /* best / cnt by type - 8: [0] type 8, [1] type 9 ([2], type 10, unused) */
  AIOBJ *o;
  signed char lvl;
  int cnt[3];
  int i, money, r;

  best[0] = 0;
  best[1] = 0;
  cnt[0] = 0;
  cnt[1] = 0;
  if (ai_Time_rec.year < 4 || f != 0 || p->officeKind != 0xa || a != 0)
    return 0;
  b = gm_FirstBuilding(1);
  if (b == 0)
    return 0;
  o = gm_Query(b->objList, 2, 6, 0, ob_STADTKASSE);
  money = gm_SumListAmounts(o->list, ai_OwnPlayer);
  if (money < (util_Random(3000) + 1000) * 32)
    return 0;
  rec = ai_lpBuildings;
  for (i = 0; i < 0x100; i++, rec++) {
    if (rec->type == 0 || ai_BTypesPtr[rec->type].kind != gt_BRUNNEN || (rec->flags5a & 4))
      continue;
    lvl = rec->level;
    if (lvl < util_Random(0x40) + 0x25) {
      AIARG s1;
      AIARG s2;

      s1.kind = 4;
      s1.ref = rec->id;
      s1.arg = 1;
      if (lvl < 0x21)
        s1.arg2 = 0x32;
      else
        s1.arg2 = lvl < 0x42 ? 30 : 10;
      s2.ref = o->objId;
      s2.arg = money;
      s2.kind = 1;
      s2.arg2 = 1;
      r = ai_ChooseSubAction(0xf, p->id, 0, &s1, &s2);
      if (r != 0) {
        *o1 = s1;
        *o2 = s2;
        return r;
      }
    }
    if (rec->type == gb_HEBEBRUNNEN)
      continue;
    if (rec->type == gb_BRUNNEN) {
      cnt[1]++;
      if (!(rec->flags5a & 0x41))
        best[1] = rec;
    } else {
      cnt[0]++;
      if (!(rec->flags5a & 0x41))
        best[0] = rec;
    }
  }
  if (util_Random(8) != 0)
    return 0;
  if (cnt[0] != 0 && best[0] != 0) {
    o1->kind = 4;
    o1->ref = 9;
    o1->arg = 1;
    o2->kind = 4;
    o2->ref = best[0]->id;
    o2->arg = 1;
    return 0x2f;
  }
  if (cnt[1] != 0 && best[1] != 0) {
    o1->kind = 4;
    o1->ref = 0xa;
    o1->arg = 1;
    o2->kind = 4;
    o2->ref = best[1]->id;
    o2->arg = 1;
    return 0x2f;
  }
  {
    AIARG s1;
    AIARG s2;

    s1.ref = 8;
    s1.arg = 1;
    s2.kind = 0;
    s2.ref = 0;
    s2.arg = 0;
    if (ai_CanBuildType(0, p, 1, &s1, &s2, 1) == 0)
      return 0;
    *o1 = s1;
    *o2 = s2;
    return 0x2f;
  }
}
/* 0x49ea90, execute callback of "Baumeister" (0x2f): upgrades the well ("upgr_brunnen", s2->kind 4: pays 0.3
   of the new type's value, sends the upgrade message 0x1e) or builds it ("bau_brunnen"), paid from the seat
   object of player 1; then doubles weight s1->arg2 (1..3) of the action's second weight set */

int ai_ExecuteMasterBuilder(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIOBJ *c;
  int n;

  c = gm_PlayerSeat(1);
  if (c == 0 || p->officeKind != 0xa)
    return 0;
  if (s2->kind == 4) {
    memset(&m, 0, sizeof(m));
    m.type = HE_GEB_UPGRADEN;
    m.to = p->netId;
    m.fromId = s2->ref;
    m.flags = 1;
    m.time = ai_Time_rec;
    m.arg[0] = s2->ref;
    cm_BeginGroup("upgr_brunnen");
    cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer,
                     (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
    cm_SendLongMessage(&m);
    cm_EndGroup("upgr_brunnen");
    n = s1->arg2;
    if (n > 0 && n < 4)
      ai_Actions[0x2f].w3[n].w = ai_Actions[0x2f].w1[0].w * 2.0f;
    return 0x2f;
  } else {
    cm_BeginGroup("bau_brunnen");
    if (ai_ExecBuildBuilding(ai_PlayerChar, s1, s2) != 0) {
      cm_SendMoveGoods(-1, c->objId, ai_OwnPlayer,
                       gm_BuildingKindValue(s1->ref));
      cm_EndGroup("bau_brunnen");
    } else {
      cm_EndGroup("bau_brunnen");
      return 0;
    }
  }
  n = s1->arg2;
  if (n > 0 && n < 4)
    ai_Actions[0x2f].w3[n].w = ai_Actions[0x2f].w1[0].w * 2.0f;
  return 0x2f;
}
/* 0x49ec10, eval callback of "Dunkle Ecke" (0x32): with a title job 4 (gm_TitleJob) that has more than two
   titles left, rated as the current need times 6 / 2 when ai_FindDarkCornerTarget finds a building (its pick
   into o1 / o2), else 0; without one, the mood weights from hour 20 on */

int ai_EvalDarkCorner(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                      AIARG *o2) {
  AIARG s1;
  AIARG s2;
  int q;

  *a = -1e30f;
  *b = -1e30f;
  if (f != 0)
    return 0;
  q = gm_TitleJob(p->id, 4);
  if (q != 0 && gm_TitlesLeft(q) > 2) {
    if (ai_FindDarkCornerTarget(p, &s1, &s2) != 0) {
      ai_EvalCurrentNeed(a, b, i, p, 0, o1, o2);
      *o1 = s1;
      *o2 = s2;
      *a *= 6.0f;
      *b *= 2.0f;
      return 1;
    }
    return 0;
  }
  if (ai_Time_rec.hour < 0x14)
    return 0;
  return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
}
/* 0x49ed10, decide callback 0x32: what 0x4aaef0 finds (when 0x5044b0(p, 4) has more than two entries),
   else what 0x4ab080 finds */

int ai_DecideDarkCorner(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  int q;

  q = gm_TitleJob(p->id, 4);
  if (a != 0x32 && a != 0x25 && a != 0)
    return 0;
  if (f != 0)
    return 0;
  memset(&s1, 0, sizeof(s1));
  memset(&s2, 0, sizeof(s2));
  if (q != 0 && gm_TitlesLeft(q) > 2) {
    if (o1->kind == 4 && o2->kind == 1)
      return 0x32;
    if (ai_FindDarkCornerTarget(p, &s1, &s2) != 0) {
      *o1 = s1;
      *o2 = s2;
      return 0x32;
    }
  }
  if (ai_DecideBuyDunkleEcke(p, &s1, &s2) != 0) {
    *o1 = s1;
    *o2 = s2;
    return 0x32;
  }
  return 0;
}
/* 0x49ee20, execute callback of "Dunkle Ecke" (0x32): s1 kind 4 with s2 kind 1 runs the message 0x74 on that
   building (ai_ExecMessage74); s1 kind 0x13 with s2 kind 4 sets bit 0x2000000 of field 0x1cc and buys the dark
   corner (ai_ExecBuyDunkleEcke); s1 kind 0 only sets that bit */

int ai_ExecuteDarkCorner(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (s1->kind == 4 && s2->kind == 1) {
    if (ai_ExecMessage74(p, s1, s2) != 0)
      return 0x32;
  } else if (s1->kind == 0x13 && s2->kind == 4) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1cc), 4, AI_CHF2_DARK_CORNER, 0);
    if (ai_ExecBuyDunkleEcke(p, s1, s2) != 0)
      return 0x32;
  } else if (s1->kind == 0) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1cc), 4, AI_CHF2_DARK_CORNER, 0);
    return 0x32;
  }
  return 0;
}
#define AI_WORKSHOP_KINDS                                                      \
  0x744180 /* mask of the building kinds (1 << kind) ai_DecidePriceManipulation counts as workshops: 7, 8, 14, 18, 20, 21, 22 */
#define AI_WORKSHOP_KINDS_HI 0 /* the same mask's kinds 32..63: none */
#define AI_CREDIT_KINDS                                                        \
  0x7d4390 /* mask of the building kinds (1 << kind) a credit is taken for: 4, 7, 8, 9, 14, 16, 18..22 */
/* 0x49eec0, decide callback of "Kredit Nehmen" (0x33; also asked by 0x13 / 0x10 / 0x11 with o1 kind 0x12, the sum
   needed): unless the character already runs more credits (events 0x23) than a random 0..9, picks one of its own
   buildings of the kinds AI_CREDIT_KINDS whose budget is below the hour-based limit of its class (for 0x33 only)
   and a kind-5 building of someone else, then the best of that building's three gm_GetCreditOffers */

int ai_DecideTakeCredit(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  int lim[4];
  ORDCREDIT rec[3];
  AIDEC d;
  AIBLD *own, *b;
  int i, n, h, j, best;
  float m;

  lim[0] = ai_RandomStrides[util_Random(0x10)];
  if (p->kind == AICHAR_CITIZEN)
    return 0;
  if (a != 0x33 && a != 0x13 && a != 0x10 && a != 0x11)
    return 0;
  n = 0;
  if (he_FindEvent(2, 0, HE_KREDIT, 2, p->id) != 0) {
    do
      n++;
    while (he_NextEvent() != 0);
  }
  if (util_Random(10) < n + 1)
    return 0;
  if (a == 0x33) {
    h = min(max(ai_Time_rec.hour - 8, 0), 10);
    m = (10 - h) * 0.1f;
    m = m * m;
    lim[1] = (int)(m * 6400.0f);
    lim[2] = (int)(m * 12800.0f);
    lim[3] = (int)(m * 25600.0f);
    i = 0x100;
    j = util_Random(0x100);
    for (;;) {
      own = &ai_lpBuildings[j];
      if (own->type != 0 && own->owner == p->id &&
          ((1 << ai_BTypesPtr[own->type].kind) & AI_CREDIT_KINDS) &&
          own->budget < lim[ai_BTypesPtr[own->type].level])
        break;
      i--;
      j = (j + lim[0]) % 0x100;
      if (i == 0)
        return 0;
    }
    i = 0x100;
    j = util_Random(0x100);
    for (;;) {
      b = &ai_lpBuildings[j];
      if (b->type != 0 && b->owner != p->id && ai_BTypesPtr[b->type].kind == gt_GELDLEIHE)
        break;
      i--;
      j = (j + lim[0]) % 0x100;
      if (i == 0)
        return 0;
    }
    n = gm_GetCreditOffers(b, p, 3, rec);
    if (n <= 0)
      return 0;
    gv_GetTableRecord(0xe, &d);
    for (i = 0; i < n; i++)
      ((float *)lim)[i + 1] = (float)(d.cur - 2) / rec[i].interest *
                              (rec[i].term * 0.14285715f) * rec[i].amount;
    m = 0.0f;
    best = -1;
    for (i = 0; i < n; i++) {
      if (m < ((float *)lim)[i + 1]) {
        m = ((float *)lim)[i + 1];
        best = i;
      }
    }
    if (best < 0 && best > 2)
      return 0;
    o1->kind = 4;
    o1->ref = b->id;
    o1->arg = own->id;
    o2->kind = 0x14;
    o2->ref = rec[best].amount;
    o2->arg = rec[best].term;
    o2->arg2 = rec[best].interest;
    return 0x33;
  }
  if (o1->kind != 0x12)
    return 0;
  i = 0x100;
  j = util_Random(0x100);
  for (;;) {
    b = &ai_lpBuildings[j];
    if (b->type != 0 && b->owner != p->id && ai_BTypesPtr[b->type].kind == gt_GELDLEIHE)
      break;
    i--;
    j = (j + lim[0]) % 0x100;
    if (i == 0)
      return 0;
  }
  n = gm_GetCreditOffers(b, p, 3, rec);
  if (n <= 0)
    return 0;
  gv_GetTableRecord(0xe, &d);
  for (i = 0; i < n; i++)
    ((float *)lim)[i + 1] = (unsigned int)rec[i].amount > o1->arg
                                ? (float)(d.cur - 2) / rec[i].interest *
                                      (rec[i].term * 0.14285715f) *
                                      rec[i].amount
                                : -1.0f;
  m = 0.0f;
  best = -1;
  for (i = 0; i < n; i++) {
    if (m < ((float *)lim)[i + 1]) {
      m = ((float *)lim)[i + 1];
      best = i;
    }
  }
  if (best < 0 || best > 2)
    return 0;
  o1->kind = 4;
  o1->ref = b->id;
  o1->arg = -1;
  o2->kind = 0x14;
  o2->ref = rec[best].amount;
  o2->arg = rec[best].term;
  o2->arg2 = rec[best].interest;
  return 0x33;
}
/* 0x49f370, execute callback 0x33: the AI credit ("AI Kredit"): message 0x23 from the lender's building s1->unk04
   to the owner of s1->unk08, the offer s2 (0x14) attached; the money is paid; always returns 0 */

int ai_ExecuteTakeCredit(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIBLD *a;
  AIBLD *b;
  int v;

  if (s1->kind != 4 || s2->kind != 0x14)
    return 0;
  gm_FindById(&a, 0, 0, s1->ref);
  if (a == 0)
    return 0;
  gm_FindById(&b, 0, 0, s1->arg);
  memset(&m, 0, sizeof(m));
  m.type = HE_KREDIT;
  m.to = ai_Chars[a->owner].netId;
  m.fromId = a->id;
  m.time = ai_Time_rec;
  m.flags = 0x12;
  m.credit.bld = a->id;
  m.credit.from = p->netId;
  m.credit.amount = s2->ref;
  m.credit.term = s2->arg;
  m.credit.interest = s2->arg2;
  v = s2->ref;
  cm_BeginGroup("AI Kredit");
  cm_SendMoveGoods(p->netId, a->id, ai_OwnPlayer, s2->ref);
  cm_SendLongMessage(&m);
  if (b != 0) {
    cm_BeginFieldBlock(b, b->id);
    cm_AddFieldValues(4, 1, (char *)&b->budget - cm_FieldObject, &v);
    cm_SendFieldDeltas();
  }
  cm_EndGroup("AI Kredit");
  return 0;
}
/* 0x49f4f0, eval callback 0x34: only for a kind-5 character without 0x169; with 3..5 entries in its list 0x164
   a random chance of the plain rating, with 6 or more the doubled / tripled rating */

int ai_EvalChangeProfession(float *a, float *b, int i, AICHAR *p, int f,
                            AIARG *o1, AIARG *o2) {
  int n;

  *a = -100.0f;
  *b = -100.0f;
  if (f != 0) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  if (p->kind != AICHAR_COMPUTER || p->secondOffice != 0)
    return 0;
  n = gm_TitlesLeft(p->jobId);
  if (n < 3)
    return 0;
  if (n < 6) {
    if (util_Random(n - 1) == 0)
      return 0;
    return ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
  }
  ai_EvalCurrentNeed(a, b, i, p, 0, o1, o2);
  *a += *a;
  *b *= 3.0f;
  return 1;
}
/* 0x49f5c0, decide callback of "Change Profession" (0x34): a kind-5 character (money field >= 4, currency / 32
   >= 5000, no event 0x24 for it) picks a random title class r (1..15) of which its player record (+0x75) has
   no titles left and fewer than 1..4 buildings run that job, and builds the first building of that class's
   title (gm_TitleNumber / gm_FirstTitleNumber) when it can pay for it; o1->arg2 is the title */

int ai_DecideChangeProfession(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIARG s1;
  AIARG s2;
  int cnt[17];
  int own[17];
  AIFIN *q;
  AIJOB *j;
  AIBTYPE *bt;
  int money, k, n, r, c, x, y;

  q = gm_PlayerRecord(p);
  if (p->kind != AICHAR_COMPUTER || p->money < 4 || q == 0)
    return 0;
  money = gm_CharCurrency(p, ai_OwnPlayer);
  if (money / 32 < 5000)
    return 0;
  for (j = he_FindEvent(1, 0, HE_MEISTER_PRUEFUNG); j != 0; j = he_NextEvent()) {
    if (j->ownerCh == (int)p->netId)
      return 0;
  }
  gm_TitlesLeft(p->jobId);
  for (k = 1; k < 16; k++) {
    cnt[k] = 0;
    own[k] = gm_TitlesLeft(q->jobByGroup[k]);
  }
  for (k = 0; k < 0x100; k++) {
    if (ai_lpBuildings[k].type != 0) {
      bt = &ai_BTypesPtr[ai_lpBuildings[k].type];
      cnt[gm_BuildingJob((unsigned char)bt->kind)]++;
    }
  }
  n = util_Random(4) + 1;
  r = util_Random(0x10);
  for (c = 0x10;;) {
    if (r != 0 && own[r] == 0 && cnt[r] < n)
      break;
    r = (r + 1) % 0x10;
    if (--c == 0)
      return 0;
  }
  if (r == -1)
    return 0;
  x = gm_TitleNumber(r, 1);
  y = gm_FirstTitleNumber(x);
  if (y == 0)
    return 0;
  s1.ref = y;
  s1.kind = 5;
  s1.arg = 1;
  s2.kind = 0;
  s2.ref = 0;
  s2.arg = 0;
  if (ai_CanBuildType(a, p, f, &s1, &s2, 1) == 0)
    return 0;
  if (money < gm_BuildingKindValue(s1.ref))
    return 0;
  *o1 = s1;
  o1->arg2 = x;
  *o2 = s2;
  return 0x34;
}
/* 0x49f7f0, execute callback of "Change Profession" (0x34): builds the building ai_DecideChangeProfession
   chose, marks the character AI_CHF_BUILT, makes the chosen title class (s1->arg2) its job and books the
   money delta 8 */

int ai_ExecuteChangeProfession(AICHAR *p, AIARG *s1, AIARG *s2) {
  if (ai_ExecBuildBuilding(p, s1, s2) != 0) {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_BUILT, 0);
    cm_SendSetJob(p->netId, s1->arg2);
    gm_SendMoneyDelta(p->netId, 8);
    return 0x34;
  }
  return 0;
}
/* 0x49f850, decide callback of "Stammtisch" (0x35), the regulars' table: finds up to four kind-0x37 buildings
   of other owners with a table object 0x12d (AIOBJ.seats). A member of one ('leav' it): alone there 1 in 4, else
   when its mean liking of the others / 100 is above 0.666 and a random + 1/6 stays below it; not a member:
   'join' a table with a free seat 1 in 4 (o2 = its owner); 'noop' (kind 0) otherwise */

int ai_DecideStammtisch(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIBLD *bl[4];
  AIOBJ *ob[4];
  int free[4];
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  int found, step, i, j, n, k, m, v;
  float sum;

  step = ai_RandomStrides[util_Random(0x10)];
  found = -1;
  if (p->flags1c8 & AI_CHF_STAMMTISCH)
    return 0;
  if (a != 0)
    return 0;
  if (f != 0)
    return 0;
  n = 0;
  i = 0x100;
  j = util_Random(i);
  while (n < 4 && i != 0) {
    b = &ai_lpBuildings[j];
    if (b->type == gb_GASTHAUS && b->owner != 0xffff && b->owner != p->id) {
      o = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH);
      if (o != 0) {
        bl[n] = b;
        ob[n] = o;
        n++;
      }
    }
    i--;
    j = (j + step) % 0x100;
  }
  if (n == 0) {
    if (util_RandomF() > 0.33f)
      /* clang-format off */
      goto noop; /* @original one noop tail shared with the join path; written out here it is scheduled apart */
    /* clang-format on */
    return 0;
  }
  for (k = 0; k < n; k++) {
    free[k] = 0;
    for (m = 0; m < 4; m++) {
      v = ob[k]->seats[m];
      free[k] |= v == -1;
      if (found == -1)
        found = v == (int)p->netId ? k : -1;
    }
  }
  if (found != -1) {
    sum = 0.0f;
    k = 0;
    for (m = 0; m < 4; m++) {
      c = gm_FindChar(ob[found]->seats[m]);
      if (c != 0 && c != p) {
        k++;
        sum = gm_Liking(p->id, c->id, 1) + sum;
      }
    }
    if (k == 0 && util_Random(4) == 0) {
      o1->kind = 4;
      o1->ref = bl[found]->id;
      o1->arg = 'leav';
      return 0x35;
    }
    sum = sum / (k * 100);
    if (sum > 0.666f) {
      if (util_RandomF() + 0.166667f < sum) {
        o1->kind = 4;
        o1->ref = bl[found]->id;
        o1->arg = 'leav';
        return 0x35;
      }
      o1->kind = 0;
      o1->ref = -1;
      o1->arg = 'noop';
      return 0x35;
    }
    return 0;
  }
  j = util_Random(n);
  for (i = n; i != 0;) {
    if (free[j] == 1) {
      found = j;
      break;
    }
    i--;
    j = (j + 1) % n;
  }
  if (found == -1)
    return 0;
  if (util_RandomF() > 0.75f) {
    o1->kind = 4;
    o1->ref = bl[found]->id;
    o1->arg = 'join';
    o2->kind = 0x12;
    o2->ref = ai_Chars[bl[found]->owner].netId;
    o2->arg = 0;
    return 0x35;
  }
noop:
  o1->kind = 0;
  o1->ref = -1;
  o1->arg = 'noop';
  return 0x35;
}
/* 0x49fb80, execute callback of "Stammtisch" (0x35): sends the 'join' / 'leav' request ai_DecideStammtisch chose
   (cm_SendTableRequest) and marks the character AI_CHF_STAMMTISCH ('noop' only marks it) */

int ai_ExecuteStammtisch(AICHAR *p, AIARG *s1, AIARG *s2) {
  G17TABLEMSG r;

  if (s1->arg == 'join') {
    r.op = s1->arg;
    r.charId = p->netId;
    r.bldId = s1->ref;
    cm_BeginGroup("stammtisch join AI-Plr");
    cm_SendTableRequest(&r);
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_STAMMTISCH, 0);
    cm_EndGroup("stammtisch join AI-Plr");
    return 0x35;
  }
  if (s1->arg == 'leav') {
    r.op = s1->arg;
    r.charId = p->netId;
    r.bldId = s1->ref;
    cm_BeginGroup("stammtisch leave AI-Plr");
    cm_SendTableRequest(&r);
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_STAMMTISCH, 0);
    cm_EndGroup("stammtisch leave AI-Plr");
    return 0x35;
  }
  if (s1->arg == 'noop') {
    cm_SendSetField(p->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_STAMMTISCH, 0);
    return 0x35;
  }
  return 0;
}
/* 0x49fc90, decide callback of "Zunft Preismanipulation" (0x36): a mayor whose bonus step is 1 counts, per job
   group 1..7, the workshop levels (AI_WORKSHOP_KINDS, AIBTYPE.level) of all owners and its own, and the best type; scores
   each group by its prices (ai_GroupPrices) and its share, then pushes the prices of the lowest-scored group
   (o1->ref = group, o1->arg2 = -1 down / +1 up) */

int ai_DecidePriceManipulation(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  G7MKT m[7];
  float score[7];
  unsigned int best[7];
  int all[7];
  int own[7];
  AIBLD *b;
  AIBTYPE *bt;
  LARGE_INTEGER k;
  unsigned int mlo, mhi;
  unsigned char hit;
  int j, g, i, lo, hi, d;
  float v;

  mlo = AI_WORKSHOP_KINDS;
  mhi = AI_WORKSHOP_KINDS_HI;
  if (a == 0 && f == 0 && amt_MayorBonusStep(p) == 1) {
    AI_ZERO(own, sizeof(own));
    AI_ZERO(all, sizeof(all));
    AI_ZERO(best, sizeof(best));
    for (j = 0; j < 0x100; j++) {
      b = &ai_lpBuildings[j];
      if (b->type != 0 && b->owner != 0xffff) {
        bt = &ai_BTypesPtr[b->type];
        k.LowPart = 0;
        k.HighPart = 0;
        if ((unsigned char)bt->kind > 0x1f)
          k.HighPart = 1 << ((unsigned char)bt->kind - 0x20);
        else
          k.LowPart = 1 << (unsigned char)bt->kind;
        hit = (k.LowPart & mlo) != 0 || (k.HighPart & mhi) != 0;
        if (hit && (g = gm_BuildingJob((unsigned char)bt->kind)) != 0 &&
            g <= 7) {
          g--;
          if (b->owner == p->id)
            own[g] += bt->level;
          all[g] += bt->level;
          if (best[g] == 0)
            best[g] = b->type;
          else if (bt->level > ai_BTypesPtr[best[g]].level)
            best[g] = b->type;
        }
      }
    }
    lo = -1;
    hi = -1;
    for (i = 0; i < 7; i++) {
      score[i] = -1.0f;
      m[i].key = best[i];
      m[i].n = 0;
      all[i] = all[i] < 15 ? all[i] : 15;
      own[i] = own[i] < 15 ? own[i] : 15;
      if (all[i] > 0 && ai_GroupPrices(&m[i]) != 0) {
        v = ((float)all[i] + 1.0f - (float)own[i]) / (float)all[i] *
            ((16.0f - (float)own[i]) * 0.06666667f) * m[i].avg;
        score[i] = v;
        if (lo == -1)
          lo = i;
        else if (v < score[lo])
          lo = 1; /* sic: the original stores 1, not i */
        if (hi == -1)
          hi = i;
        else if (v > score[hi])
          hi = i;
      }
    }
    if (lo != -1 && hi != -1 && lo != hi) {
      d = 0;
      if (m[lo].avg > 1.0f || own[lo] == 0) {
        if (m[hi].avg < 1.0f)
          return 0;
        if (own[hi] * 2 + 1 >= all[hi])
          return 0;
        d = -1;
      }
      if (m[hi].avg < 1.0f || own[hi] * 2 + 1 >= all[hi]) {
        if (m[lo].avg > 1.0f || own[lo] == 0)
          return 0;
        d = 1;
      }
      if (d == 0)
        d = util_Random(4) - 1;
      if (d != -1 && d != 1)
        return 0;
      o1->kind = 0x15;
      o1->ref = lo + 1;
      o1->arg2 = d;
      return 0x36;
    }
  }
  return 0;
}
/* 0x4a0040, execute callback 0x36: hands the request (3, s1->unk04, s1->unk10) of s1 (kind 0x15) to 0x4e9660 */

int ai_ExecutePriceManipulation(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8REQ r;

  if (s1->kind == 0x15) {
    r.kind = 3;
    r.a = s1->ref;
    r.b = s1->arg2;
    amt_ExecutePriceMessage(p, &r);
    return 0x36;
  }
  return 0;
}
/* 0x4a0090, decide callback 0x37: when 0x4e94e0 allows it and the character can pay a price of
   max(0x50a640 * 0.01, 160) (at most 22 % of its money), a building (0x4a63f0 kind 6) whose object list some
   character points to */

int ai_DecideGuildRiot(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  LARGE_INTEGER m;
  int v, n, b;
  AIBLD *y;
  int i;

  if (f != 0)
    return 0;
  if (a != 0)
    return 0;
  if (amt_CanUseMayorPower2(p) != 1)
    return 0;
  v = (int)max(gm_GetWorth(p->id) * 0.01f, 160.0f);
  if (v > (int)(gm_CharCurrency(p, ai_OwnPlayer) * 0.22f))
    return 0;
  m.LowPart = 0x807d4190;
  m.HighPart = 1;
  if (!ai_PickActionBuilding(p, 6, m.QuadPart, 0,
                             (float)(util_Random(0x20) + 0x20), &b))
    return 0;
  gm_FindById(&y, 0, 0, b);
  if (y == 0)
    return 0;
  n = 0;
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].bld == y)
      n++;
  }
  if (n == 0)
    return 0;
  o1->arg2 = v;
  o1->kind = 4;
  o1->ref = b;
  return 0x37;
}
/* 0x4a01f0, execute callback 0x37: hands the request (2, s1->unk04, s1->unk10) of s1 (kind 4) to 0x4e9a00 */

int ai_ExecuteGuildRiot(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8REQ r;

  if (s1->kind == 4) {
    r.kind = 2;
    r.a = s1->ref;
    r.b = s1->arg2;
    amt_ExecuteShareMessage(p, &r);
    return 0x37;
  }
  return 0;
}
/* 0x4a0240, the character p likes least among its rivals: without an office the holders of an office whose
   kind (of p's previous office) has level <= 1; with one the other applicants for its applied office (kept
   only when the liking stays <= 8 * applicants + 52); else a partner-chain pick (0xc00, 25.0) */

AICHAR *ai_PickLeastLikedRival(AICHAR *p) {
  AICHAR *best = 0;
  AICHAR *o;
  float d, bd;
  int n, i;
  AICHAR *list[5];
  AMTKIND kind;
  AMTREC office;

  if (p->officeKind == 0) {
    amt_GetKind(p->prevOffice, &kind);
    for (i = 0; i < 768; i++) {
      o = &ai_Chars[i];
      if (o->officeKind != 0 && amt_FindOffice(o, &kind, &office) != 0 &&
          kind.level <= 1) {
        if (best == 0) {
          best = o;
          bd = gm_Liking(p->id, o->id, 1);
        } else {
          d = gm_Liking(p->id, o->id, 1);
          if (d < bd) {
            bd = d;
            best = o;
          }
        }
      }
    }
    return best;
  }
  if (p->appliedOffice != 0 &&
      (n = amt_GetOfficeApplicants(p->appliedOffice, 5, list)) != 0) {
    for (i = 0; i < n; i++) {
      if (list[i] != p) {
        if (best == 0) {
          best = list[i];
          bd = gm_Liking(p->id, best->id, 1);
        } else {
          d = gm_Liking(p->id, list[i]->id, 1);
          if (d < bd) {
            best = list[i];
            bd = d;
          }
        }
      }
    }
    if (best != 0) {
      if (!((float)n * 8.0f + 52.0f < bd))
        return best;
      best = 0;
    }
  }
  {
    int flags = 0xc00;
    unsigned short id;

    if (ai_PickPartnerChain(p, 1, &flags, 0, 25.0f, &id) != 0)
      return &ai_Chars[id];
  }
  return best;
}
/* 0x4a0410, an office column (1..6) whose three or more holders p likes on average below 66, else 0: the order
   runs up (level 1..3 of p's applied / held / previous office kind), from 5 (4..6) or down (7..9), then each
   half is shuffled six times */

int ai_PickDislikedColumn(AICHAR *p) {
  int order[6];
  unsigned int k;
  AMTKIND kind;
  AMTREC list[6];
  float sum;
  int i, n, t, a, b;

  for (i = 0; i < 6; i++)
    order[i] = i + 1;
  if (p->appliedOffice != 0)
    k = p->appliedOffice;
  else if (p->officeKind != 0)
    k = p->officeKind;
  else if (p->prevOffice != 0)
    k = p->prevOffice;
  if (k != 0) {
    if (amt_GetKind(k, &kind) == 0)
      return 0;
    i = ((int)kind.level - 1) / 3;
    if (i == 1) {
      for (i = 0; i < 6; i++)
        order[i] = (i + 4) % 6 + 1;
    } else if (i == 2) {
      for (i = 0; i < 6; i++)
        order[i] = 6 - i;
    }
  }
  for (i = 6; i != 0; i--) {
    a = util_Random(3);
    b = util_Random(3);
    t = order[a];
    order[a] = order[b];
    order[b] = t;
    a = util_Random(3) + 3;
    b = util_Random(3) + 3;
    t = order[a];
    order[a] = order[b];
    order[b] = t;
  }
  for (i = 0; i < 5; i++) {
    n = amt_GetColumnOfficesOwned(order[i], 6, list);
    if (n >= 3) {
      sum = 0.0f;
      for (t = 0; t < n; t++)
        sum += gm_Liking(p->id, gm_FindChar(list[t].owner)->id, 1);
      if (sum / (float)n < 66.0f)
        return order[i];
    }
  }
  return 0;
}
/* 0x4a05e0: one of the six quarters (1..6) whose residents (0x4e7040) like each other (mean of 0x50c550 both ways
   over 33), tried in an order that depends on the character's home (0x168 / 0x166 / 0x167, 0x4e6f80) and is
   shuffled within 1..3 and 4..6; 0 when none */

int ai_PickLikedColumn(AICHAR *p) {
  int order[6];
  AMTKIND kind;
  AMTREC seat[6];
  AICHAR *c1, *c2;
  unsigned int k;
  int i, j, n, d, cnt, t, x, y;
  float sum;

  for (i = 0; i < 6; i++)
    order[i] = i + 1;
  if (p->appliedOffice != 0)
    k = p->appliedOffice;
  else if (p->officeKind != 0)
    k = p->officeKind;
  else if (p->prevOffice != 0)
    k = p->prevOffice;
  if (k != 0) {
    if (amt_GetKind(k, &kind) == 0)
      return 0;
    t = (kind.level - 1) / 3;
    if (t == 1) {
      for (i = 0; i < 6; i++)
        order[i] = (i + 4) % 6 + 1;
    } else if (t == 2) {
      for (i = 0; i < 6; i++)
        order[i] = 6 - i;
    }
  }
  for (i = 6; i != 0; i--) {
    x = util_Random(3);
    y = util_Random(3);
    t = order[x];
    order[x] = order[y];
    order[y] = t;
    x = util_Random(3) + 3;
    y = util_Random(3) + 3;
    t = order[x];
    order[x] = order[y];
    order[y] = t;
  }
  for (d = 0; d < 5; d++) {
    cnt = 0;
    sum = 0.0f;
    n = amt_GetColumnOfficesOwned(order[d], 6, seat);
    if (n >= 3) {
      for (i = 0; i < n - 1; i++) {
        if (seat[i].owner == (int)p->netId || seat[i].owner == -1)
          continue;
        c1 = gm_FindChar(seat[i].owner);
        for (j = i + 1; j < n && c1 != 0; j++) {
          if (seat[j].owner == (int)p->netId || seat[j].owner == -1)
            continue;
          c2 = gm_FindChar(seat[j].owner);
          if (c2 == 0)
            continue;
          sum = gm_Liking(c2->id, c1->id, 1) +
                (gm_Liking(c1->id, c2->id, 1) + sum);
          cnt += 2;
        }
      }
      if (cnt != 0 && sum / cnt > 33.0f)
        return order[d];
    }
  }
  return 0;
}
/* 0x4a0890, decide callback 0x38 (0x4e95a0 must allow it): by the character's office 0x169: 0x1e someone
   (0x4a0240, kind 7), 0x20 / 0x1f / 0x21 a quarter (0x4a0410 / 0x4a05e0, kind 0x16) */

int ai_DecideGuildLevel3(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AICHAR *c;
  unsigned char k;
  int n;

  if (f != 0)
    return 0;
  if (a != 0)
    return 0;
  if (amt_CanUseMayorPower3(p) != 1)
    return 0;
  k = p->secondOffice;
  if (k == 0x1e) {
    c = ai_PickLeastLikedRival(p);
    if (c == 0)
      return 0;
    o1->kind = 7;
    o1->ref = c->netId;
    o1->arg2 = 1;
    return 0x38;
  }
  if (k == 0x20)
    n = ai_PickDislikedColumn(p);
  else if (k == 0x1f || k == 0x21)
    n = ai_PickLikedColumn(p);
  else
    return 0;
  if (n == 0)
    return 0;
  o1->ref = n;
  o1->kind = 0x16;
  o1->arg2 = 4;
  return 0x38;
}
/* 0x4a0940, execute callback 0x38: hands the request (s1->unk10, s1->unk04, 0) of s1 (kind 7 / 0x16) to
   0x4e9ce0 */

int ai_ExecuteGuildLevel3(AICHAR *p, AIARG *s1, AIARG *s2) {
  G8REQ r;

  if (s1->kind != 7 && s1->kind != 0x16)
    return 0;
  r.kind = s1->arg2;
  r.a = s1->ref;
  r.b = 0;
  amt_ExecuteMayorPowerMessage(p, &r);
  return 0x38;
}
/* 0x4a0990, eval callback 0x38: by the office 0x169 (0x1e..0x21) the office building (kind 0x17..0x1a); rated
   three times higher while its level 0x5c is below 50 + a random 0..15 */

int ai_EvalUpgradeGuild(float *a, float *b, int i, AICHAR *p, int f, AIARG *o1,
                        AIARG *o2) {
  AIBLD *bl;
  unsigned char k;

  *a = -100.0f;
  *b = -100.0f;
  k = p->secondOffice;
  if (k < 0x1e && k > 0x21)
    return 0;
  if (k == 0x1e)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_PARFUMEURE);
  else if (k == 0x1f)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_SCHMIEDE);
  else if (k == 0x20)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_STEINMETZ);
  else
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_TISCHLER);
  if (bl == 0)
    return 0;
  if (bl->level < util_Random(0x10) + 0x32) {
    ai_EvalCurrentNeed(a, b, i, p, f, o1, o2);
    *a *= 3.0f;
    *b *= 3.0f;
    return 1;
  }
  return ai_EvalMoodWeights(a, b, i, p, f, o1, o2);
}
/* 0x4a0a70, decide callback of "Upgrade Zunft" (0x39) for a mayor (second office 0x1e..0x21, the guild hall
   building 0x17..0x1a): repair a run-down hall (sub-action 0xf, 50 / 30 / 10 points), else make a good for it
   (ai_FindGoodToMake, sub-action 0x39), else build the next type of its line; when the treasury (object 0x142)
   cannot pay, a credit to it (o1 kind 1, o2 kind 0x12) from the character's money above 80000 (a quarter, half
   for the new type) */

int ai_DecideUpgradeGuild(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AIBLD *bl;
  AIBTYPE *t;
  AIOBJ *o;
  unsigned char k;
  signed char lvl;
  int money, need, amt, n, m, credit;
  AIARG s1, s2, b1, b2;

  if (f != 0 || o1->kind != 0 || a != 0)
    return 0;
  k = p->secondOffice;
  if (k < 0x1e && k > 0x21)
    return 0;
  if (k == 0x1e)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_PARFUMEURE);
  else if (k == 0x1f)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_SCHMIEDE);
  else if (k == 0x20)
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_STEINMETZ);
  else
    bl = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_TISCHLER);
  if (bl == 0)
    return 0;
  o = gm_Query(bl->objList, 2, 6, 0, ob_ZUNFTKASSE);
  money = gm_SumListAmounts(o->list, ai_OwnPlayer);
  lvl = bl->level;
  credit = 0;
  if (lvl < util_Random(0x10) + 0x32 && !(bl->flags5a & 4)) {
    s1.ref = bl->id;
    s1.kind = 4;
    s1.arg = 1;
    if (lvl < 0x21)
      need = 0x32;
    else
      need = lvl < 0x42 ? 30 : 10;
    s2.ref = o->objId;
    s2.arg2 = 1;
    s1.arg2 = need;
    s2.kind = 1;
    s2.arg = money;
    n = ai_ChooseSubAction(0xf, p->id, 0, &s1, &s2);
    if (n != 0) {
      *o1 = s1;
      *o2 = s2;
      return n;
    }
    n = ai_RepairCost(bl, need);
    if (n > money) {
      amt = n;
      credit = 1;
    }
  }
  if (credit == 0 && ai_FindGoodToMake(&f, &a, bl, 0) != 0) {
    b1.kind = 2;
    b1.ref = f;
    b1.arg = 1;
    b1.ref2 = o->objId;
    b1.arg2 = 0x39;
    b2.arg2 = money;
    if (a != -1) {
      b2.kind = 1;
      b2.ref = a;
      b2.arg = 1;
    } else {
      b2.kind = 4;
      b2.ref = bl->id;
      b2.arg = 1;
    }
    b2.fvalue = 0.0f;
    amt = (int)gm_GoodsPrice(f, ai_OwnPlayer);
    if (amt < money)
      credit = 1;
    else {
      n = ai_ChooseSubAction(0x39, p->id, 1, &b1, &b2);
      if (n == 0)
        return 0;
      *o1 = b1;
      *o2 = b2;
      return n;
    }
  }
  if (credit != 0) {
    m = gm_CharCurrency(p, ai_OwnPlayer);
    if (m < 80000)
      return 0;
    if ((int)((m - 80000) * 0.25f) < amt + 0x20)
      return 0;
    o1->kind = 1;
    o1->ref = o->objId;
    o1->arg2 = 1;
    o2->arg = amt + 0x20;
    o2->kind = 0x12;
    return 0x39;
  }
  t = &ai_BTypesPtr[bl->type];
  if (bl->flags5a & 0x45)
    return 0;
  if (t->level >= t->maxLevel)
    return 0;
  n = bl->type + 1;
  amt = (int)(gm_BuildingKindValue(n) * 0.4f);
  if (amt < money) {
    o1->kind = 4;
    o1->ref = n;
    o1->arg = 1;
    o1->ref2 = bl->id;
    o2->kind = 1;
    o2->ref = o->objId;
    o2->arg = 1;
    return 0x39;
  }
  m = gm_CharCurrency(p, ai_OwnPlayer);
  if (m < 80000)
    return 0;
  if ((int)((m - 80000) * 0.5f) < amt + 0x20)
    return 0;
  o1->kind = 1;
  o1->ref = o->objId;
  o1->arg2 = 1;
  o2->arg = amt + 0x20;
  o2->kind = 0x12;
  return 0x39;
}
/* 0x4a0e60, execute callback 0x39: pays the credit (s1 kind 1, s2 kind 0x12) into the treasury s1->unk04, or
   upgrades the guild hall ("upgr_ai_zunfthaus", s1 kind 4, s2 kind 1) for 30 % of the price of type s1->unk04 */

int ai_ExecuteUpgradeGuild(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AIOBJ *o;
  AIBLD *b;

  if (s1->kind == 1 && s2->kind == 0x12 && s2->arg > 0) {
    gm_FindById(0, &o, 0, s1->ref);
    if (o == 0)
      return 0;
    cm_SendMoveGoods(o->objId, p->netId, ai_OwnPlayer, s2->arg);
    return 0x39;
  }
  if (s1->kind != 4 || s2->kind != 1)
    return 0;
  gm_FindById(&b, 0, 0, s1->ref2);
  if (b == 0)
    return 0;
  gm_FindById(0, &o, 0, s2->ref);
  if (o == 0)
    return 0;
  memset(&m, 0, sizeof(m));
  m.type = HE_GEB_UPGRADEN;
  m.fromId = s1->ref2;
  m.to = p->netId;
  m.flags = 1;
  m.time = ai_Time_rec;
  m.arg[0] = s1->ref2;
  cm_BeginGroup("upgr_ai_zunfthaus");
  cm_SendMoveGoods(-1, o->objId, ai_OwnPlayer,
                   (int)(gm_BuildingKindValue(s1->ref) * 0.3f));
  cm_SendLongMessage(&m);
  cm_EndGroup("upgr_ai_zunfthaus");
  return 0x39;
}
/* 0x4a1000, eval callback: not for kind-5 characters' partners of kind 5 (or busy, 0x47dd70); the oldest (0x0a) of
   the five children 0x68.. who is grown up (0x0a + 4 >= f020), has no job (jobId 0x164) and no job event 0x5e; rated
   only when that child is old enough */

int ai_EvalApprenticeship(float *a, float *b, int i, AICHAR *p, int f,
                          AIARG *o1, AIARG *o2) {
  AICHAR *c, *best;
  int m, w;

  if (f != 0) {
    *a = -1e30f;
    *b = -1e30f;
    return 0;
  }
  if (p->kind != AICHAR_COMPUTER) {
    c = gm_FindChar(p->relatives[0]);
    if (c != 0) {
      if (c->kind == AICHAR_COMPUTER)
        return 0;
      if (c->sex == 0 && ai_WorksForMaster(c) != 0)
        return 0;
    }
  }
  best = 0;
  for (m = 0; m < 5; m++) {
    c = gm_FindChar(p->relatives[m + 3]);
    if (c != 0 && c->health > 0 && (float)(c->age + 4) >= c->f020 &&
        c->jobId == 0 && he_FindEvent(2, 2, c->id, 0, HE_BERUFSAUSBILDUNG) == 0 &&
        (best == 0 || c->age > best->age))
      best = c;
  }
  if (best == 0)
    return 0;
  *a = 0.0f;
  *b = 0.0f;
  ai_EvalMoodWeights(a, b, i, p, 0, o1, o2);
  w = (float)(best->age + 4) >= best->f020 ? 1 : 0;
  *a = w * *a;
  *b = w * *b;
  return 1;
}
/* 0x4a1170, decide callback 0x3a: the oldest grown-up child without a job (as in 0x4a1000) gets a building class
   (o2 kind 0x17): a random one the dynasty has none of (0x506430 + 0x74, kind 5), the family's (0x504ad0) or
   a random 1..15; the character pays 1.5 % of 0x50a640 and needs six times that */

int ai_DecideApprenticeship(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  AICHAR *c, *best;
  AIFIN *fin;
  unsigned char k;
  int m, price, q, n; /* m: the relatives' index, then the random title group */

  if (f != 0)
    return 0;
  if (a != 0)
    return 0;
  if (p->kind != AICHAR_COMPUTER) {
    c = gm_FindChar(p->relatives[0]);
    if (c != 0) {
      k = c->kind;
      if (k == 5 || k == 6 || k == 7)
        return 0;
      if (c->sex == 0 && ai_WorksForMaster(c) != 0)
        return 0;
    }
  }
  best = 0;
  for (m = 0; m < 5; m++) {
    c = gm_FindChar(p->relatives[m + 3]);
    if (c != 0 && c->health > 0 && (float)(c->age + 4) >= c->f020 &&
        c->jobId == 0 && he_FindEvent(2, 2, c->id, 0, HE_BERUFSAUSBILDUNG) == 0 &&
        (best == 0 || c->age > best->age))
      best = c;
  }
  if (best == 0)
    return 0;
  price = (int)(gm_GetWorth(p->id) * 0.015f);
  if (gm_CharCurrency(p, ai_OwnPlayer) < price * 6)
    return 0;
  q = util_Random(0xf) + 1;
  if (p->kind == AICHAR_COMPUTER) {
    fin = gm_PlayerRecord(p);
    m = util_Random(0x10);
    for (n = 0x10; n != 0; n--) {
      if (m != 0 && fin->jobByGroup[m] == 0) {
        q = m;
        break;
      }
      m = (m + 1) % 0x10;
    }
  } else if (p->jobId != 0) {
    q = gm_TitleGroup(p->jobId);
  }
  o1->kind = 7;
  o1->ref = best->netId;
  o2->kind = 0x17;
  o2->ref = gm_TitleNumber(q, 1);
  o2->arg2 = price;
  return 0x3a;
}
/* 0x4a1360, execute callback 0x3a: message 0x5e to the child s1->unk04 (kind 7): the building class s2->unk04
   (kind 0x17) and the price s2->unk10 */

int ai_ExecuteApprenticeship(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;

  if (s1->kind == 7 && s2->kind == 0x17) {
    m.to = s1->ref;
    m.flags = 0x12;
    m.apprenticeship.parent = p->netId;
    m.type = HE_BERUFSAUSBILDUNG;
    m.fromId = -1;
    m.apprenticeship.bldClass = (unsigned char)s2->ref;
    m.apprenticeship.price = s2->arg2;
    cm_SendLongMessage(&m);
    return 0x3a;
  }
  return 0;
}
/* 0x4a13e0, decide callback 0x3b: the oldest married child (0x164, not 0x10000 in 0x1c8) gets one of three
   offers of 0x4948f0 (o2 kind 0xe), the best or the worst by the child's ratio 0x80.. to the family's 0x503ee0
   values; the character needs ten times the price */

int ai_DecideStudy(int a, AICHAR *p, int f, AIARG *o1, AIARG *o2) {
  JOBTALENTS x;
  float s[3];
  AISTUDYOFFER rec[3];
  AICHAR *c, *best;
  unsigned char k;
  int m, n;
  float va, vb;
  int sk;

  if (f != 0)
    return 0;
  if (a != 0)
    return 0;
  if (p->kind != AICHAR_COMPUTER) {
    c = gm_FindChar(p->relatives[0]);
    if (c != 0) {
      k = c->kind;
      if (k == 5 || k == 6 || k == 7)
        return 0;
      if (c->sex == 0 && ai_WorksForMaster(c) != 0)
        return 0;
    }
  }
  best = 0;
  for (m = 0; m < 5; m++) {
    c = gm_FindChar(p->relatives[m + 3]);
    if (c != 0 && c->health > 0 && c->jobId != 0 && !(c->flags1c8 & AI_CHF_STUDY_OFFERED) &&
        (best == 0 || c->age > best->age))
      best = c;
  }
  if (best == 0)
    return 0;
  ai_RollStudyOffers(p, rec);
  x = gm_GetJobTalents(best->jobId);
  for (n = 0; n < 3; n++) {
    va = max((float)x.skills[rec[n].subject], 1.0f);
    sk = rec[n].level;
    vb = max((float)x.skills[sk], 1.0f);
    s[n] = (float)(best->skills[rec[n].subject] / va) +
           best->skills[rec[n].level] / vb;
  }
  if (util_Random(2) != 0) {
    m = s[0] > s[1] ? 0 : 1;
    if (!(s[m] > s[2]))
      m = 2;
  } else {
    m = s[0] < s[1] ? 0 : 1;
    if (!(s[m] < s[2]))
      m = 2;
  }
  if (gm_CharCurrency(p, ai_OwnPlayer) < rec[m].price * 10)
    return 0;
  o1->kind = 7;
  o1->ref = best->netId;
  o1->arg2 = rec[m].price;
  o2->kind = 0xe;
  o2->ref = rec[m].subject;
  o2->arg2 = rec[m].level;
  return 0x3b;
}
/* 0x4a1640, execute callback of "Studium" (0x3b): sends the study message 0x5f (AIMSG.study: the offer s2,
   kind 0xe, for the child s1, kind 7, paid by p) to the character gm_FindChar(0) finds and sets flag 0x10000 of
   that character's field 0x1c8 (the decide callback skips a child that has it; the original passes 0, not the
   child) */

int ai_ExecuteStudy(AICHAR *p, AIARG *s1, AIARG *s2) {
  AIMSG m;
  AICHAR *c;

  if (s1->kind != 7 || s2->kind != 0xe)
    return 0;
  c = gm_FindChar(0);
  if (c == 0)
    return 0;
  m.flags = 0x12;
  m.type = HE_UNI;
  m.to = c->netId;
  m.study.ch = p->netId;
  m.study.subject = (unsigned char)s2->ref;
  m.fromId = -1;
  m.study.level = (unsigned char)s2->arg2;
  m.study.child = s1->arg2;
  cm_SendLongMessage(&m);
  cm_SendSetField(c->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_STUDY_OFFERED, 0);
  return 0x3b;
}
/* 0x4a16f0, registers the actions 0x01..0x3b (eval / decide / execute callbacks of this run and of am.c) */

int ai_RegisterBaseActions(int a) {
  AIACT act;

  AI_ZERO(&act, sizeof(act));
  act.id = 0x1;
  strcpy(act.name, "DummyUnversehrtheit");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummyHealth;
  act.exec = ai_DummyHealthExec;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2;
  strcpy(act.name, "DummyBeruf");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummyJob;
  act.exec = ai_ExecuteDummyJob;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3;
  strcpy(act.name, "DummyVergnuegen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummyPleasure;
  act.exec = ai_ExecuteDummyPleasure;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x4;
  strcpy(act.name, "Bildung");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideTrainSkill;
  act.exec = ai_ExecuteTrainSkill;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x5;
  strcpy(act.name, "Bildung (Beruf)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideTrainJobSkill;
  act.exec = ai_ExecuteTrainJobSkill;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x6;
  strcpy(act.name, "DummyRechtschaffenheit");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummyRighteousness;
  act.exec = ai_ExecuteDummyRighteousness;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x7;
  strcpy(act.name, "DummySicherheit");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummySafety;
  act.exec = ai_ExecuteDummySafety;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x8;
  strcpy(act.name, "DummyFortpflanzung");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDummyProcreation;
  act.exec = ai_ExecuteDummyProcreation;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x9;
  strcpy(act.name, "Bestechung");
  act.eval = ai_EvalLeastLikedOfEvent;
  act.decide = ai_DecideBribe;
  act.exec = ai_ExecuteBribe;
  act.flags = 0x19;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xa;
  strcpy(act.name, "Amtsbewerbung");
  act.eval = ai_EvalApplyForOffice;
  act.decide = ai_DecideApplyForOffice;
  act.exec = ai_ExecuteApplyForOffice;
  act.flags = 0x1b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xb;
  strcpy(act.name, "Objekt kaufen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideProduceGood;
  act.exec = ai_ExecuteProduceGood;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xd;
  strcpy(act.name, "Objekt kaufen (AP)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_BuyObjectApDecide;
  act.exec = ai_BuyObjectApExec;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xe;
  strcpy(act.name, "Raum kaufen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuyRoom;
  act.exec = ai_ExecuteBuyRoom;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xf;
  strcpy(act.name, "Repair Building");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideRepairBuilding;
  act.exec = ai_ExecuteRepairBuilding;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x10;
  strcpy(act.name, "Wohnsitz kaufen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuyBuilding;
  act.exec = ai_ExecuteBuyBuilding;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x11;
  strcpy(act.name, "Wohnsitz bauen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuildResidence;
  act.exec = ai_ExecuteBuildResidence;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x12;
  strcpy(act.name, "Wohnsitz upgraden (Credits)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUpgradeResidence;
  act.exec = ai_UpgradeResidenceExec;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x13;
  strcpy(act.name, "Betrieb bauen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuildBusiness;
  act.exec = ai_ExecuteBuildBusiness;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x14;
  strcpy(act.name, "Betrieb upgraden (AP)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_UpgradeBusinessApDecide;
  act.exec = ai_UpgradeBusinessApExec;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x15;
  strcpy(act.name, "Betrieb upgraden (Credits)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUpgradeBusiness;
  act.exec = ai_UpgradeBusinessExec;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x16;
  strcpy(act.name, "Medicus ausfsuchen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideVisitMedicus;
  act.exec = ai_ExecuteVisitMedicus;
  act.flags = 0x3b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x17;
  strcpy(act.name, "Sabotieren");
  act.eval = ai_EvalSabotage;
  act.decide = ai_DecideSabotage;
  act.exec = ai_ExecuteSabotage;
  act.flags = 0x1c3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x18;
  strcpy(act.name, "Verpruegeln");
  act.eval = ai_EvalBeatUp;
  act.decide = ai_DecideBeatUp;
  act.exec = ai_ExecuteBeatUp;
  act.flags = 0x1c9;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x19;
  strcpy(act.name, "Buergerrecht");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideCitizenship;
  act.exec = ai_ExecuteCitizenship;
  act.flags = 0x1b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1a;
  strcpy(act.name, "ApsSparen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideSaveAps;
  act.exec = ai_ExecuteSaveAps;
  act.flags = 0x1;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1b;
  strcpy(act.name, "UseObject (Military)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseMilitaryObject;
  act.exec = ai_ExecuteUseMilitaryObject;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1c;
  strcpy(act.name, "UseObject (Ansehen)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseReputationObject;
  act.exec = ai_ExecuteUseReputationObject;
  act.flags = 0x19;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1d;
  strcpy(act.name, "UseObject (APS)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseApsObject;
  act.exec = ai_ExecuteUseApsObject;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1e;
  strcpy(act.name, "UseObject (Bildung)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseEducationObject;
  act.exec = ai_ExecuteUseEducationObject;
  act.flags = 0x3b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x1f;
  strcpy(act.name, "UseObject (Unversehrtheit)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseHealthObject;
  act.exec = ai_ExecuteUseHealthObject;
  act.flags = 0x3f;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x20;
  strcpy(act.name, "UseObject (Dynastie)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseDynastyObject;
  act.exec = ai_ExecuteUseDynastyObject;
  act.flags = 0x17;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x21;
  strcpy(act.name, "UseObject (Gemeinheit)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseMeanObject;
  act.exec = ai_ExecuteUseMeanObject;
  act.flags = 0xc9;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x22;
  strcpy(act.name, "UseObject (Sicherheit)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseSafetyObject;
  act.exec = ai_ExecuteUseSafetyObject;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x23;
  strcpy(act.name, "Use Parfuem");
  act.eval = ai_EvalUsePerfume;
  act.decide = ai_DecideUsePerfume;
  act.exec = ai_ExecuteUsePerfume;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x24;
  strcpy(act.name, "Use Trank");
  act.eval = ai_EvalUseTrank;
  act.decide = ai_DecideUseTrank;
  act.exec = ai_ExecuteUseTrank;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x25;
  strcpy(act.name, "Spionage");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideSpy;
  act.exec = ai_ExecuteSpy;
  act.flags = 0x69;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0xc;
  strcpy(act.name, "Objekt Kaufen (Markt)");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuyMarketObject;
  act.exec = ai_ExecuteBuyMarketObject;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x26;
  strcpy(act.name, "Ablass Kaufen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideBuyIndulgence;
  act.exec = ai_ExecuteBuyIndulgence;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x27;
  strcpy(act.name, "UseAmt");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUseOffice;
  act.exec = ai_ExecuteUseOffice;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x28;
  strcpy(act.name, "Drohen");
  act.eval = ai_EvalThreaten;
  act.decide = ai_DecideThreaten;
  act.exec = ai_ExecuteThreaten;
  act.flags = 0x5d;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x29;
  strcpy(act.name, "Pamphlete");
  act.eval = ai_EvalPamphlets;
  act.decide = ai_DecidePamphlets;
  act.exec = ai_ExecutePamphlets;
  act.flags = 0x5d;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2a;
  strcpy(act.name, "Anschwaerzen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideDenounce;
  act.exec = ai_ExecuteDenounce;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2b;
  strcpy(act.name, "Beleidigen");
  act.eval = ai_EvalInsult;
  act.decide = ai_DecideInsult;
  act.exec = ai_ExecuteInsult;
  act.flags = 0xc9;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2c;
  strcpy(act.name, "Erpressen");
  act.eval = ai_EvalBlackmail;
  act.decide = ai_DecideBlackmail;
  act.exec = ai_ExecuteBlackmail;
  act.flags = 0xc9;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2d;
  strcpy(act.name, "UsePrivs");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideUsePrivileges;
  act.exec = ai_ExecuteUsePrivileges;
  act.flags = 0xff;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2e;
  strcpy(act.name, "Buergermeister");
  act.eval = ai_EvalMayor;
  act.decide = ai_DecideMayor;
  act.exec = ai_ExecuteMayor;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x2f;
  strcpy(act.name, "Baumeister");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideMasterBuilder;
  act.exec = ai_ExecuteMasterBuilder;
  act.flags = 0x3b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x30;
  strcpy(act.name, "Buergermeister upgrade");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideMayorUpgrade;
  act.exec = ai_MayorUpgradeExec;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x31;
  strcpy(act.name, "Buergermeister Rathaus");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideMayorTownHall;
  act.exec = ai_ExecuteMayorTownHall;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3c;
  strcpy(act.name, "Buergermeister Kerker");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideMayorPrison;
  act.exec = ai_ExecuteMayorPrison;
  act.flags = 0x39;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x32;
  strcpy(act.name, "Dunkle Ecke");
  act.eval = ai_EvalDarkCorner;
  act.decide = ai_DecideDarkCorner;
  act.exec = ai_ExecuteDarkCorner;
  act.flags = 0x69;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x33;
  strcpy(act.name, "Kredit Nehmen");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideTakeCredit;
  act.exec = ai_ExecuteTakeCredit;
  act.flags = 0x7;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x34;
  strcpy(act.name, "Change Profession");
  act.eval = ai_EvalChangeProfession;
  act.decide = ai_DecideChangeProfession;
  act.exec = ai_ExecuteChangeProfession;
  act.flags = 0x7;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x35;
  strcpy(act.name, "Stammtisch");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideStammtisch;
  act.exec = ai_ExecuteStammtisch;
  act.flags = 0x19;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x36;
  strcpy(act.name, "Zunft Preismanipulation");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecidePriceManipulation;
  act.exec = ai_ExecutePriceManipulation;
  act.flags = 0x3;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x37;
  strcpy(act.name, "Zunft Aufruhr");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideGuildRiot;
  act.exec = ai_ExecuteGuildRiot;
  act.flags = 0x43;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x38;
  strcpy(act.name, "Zunft Level 3");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideGuildLevel3;
  act.exec = ai_ExecuteGuildLevel3;
  act.flags = 0x4b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x39;
  strcpy(act.name, "Upgrade Zunft");
  act.eval = ai_EvalUpgradeGuild;
  act.decide = ai_DecideUpgradeGuild;
  act.exec = ai_ExecuteUpgradeGuild;
  act.flags = 0x1b;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3a;
  strcpy(act.name, "Berufsausbildung");
  act.eval = ai_EvalApprenticeship;
  act.decide = ai_DecideApprenticeship;
  act.exec = ai_ExecuteApprenticeship;
  act.flags = 0x1f;
  if (!am_RegisterMethod(&act, a))
    return 0;
  AI_ZERO(&act, sizeof(act));
  act.id = 0x3b;
  strcpy(act.name, "Studium");
  act.eval = ai_EvalMoodWeights;
  act.decide = ai_DecideStudy;
  act.exec = ai_ExecuteStudy;
  act.flags = 0x13;
  return am_RegisterMethod(&act, a) != 0;
}
