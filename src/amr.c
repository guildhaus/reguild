/* amr.c -- the AI actions (tag "am_RegisterMethod(): Methode '%s' ..." 0x5ffde8), 0x492fd0..0x495ce0: the random
   duel opponent and the dice duel (ag_Pairs / ag_Chance), the torture instruments, the action table loader,
   am_RegisterMethod, the choice of the next action (0x4957d0) and of a sub-action (ai_ChooseSubAction 0x495a50); the
   action callbacks and their registration follow in amr_b.c. A unit of its own by its .rdata: am.c's literals
   0x5ecec0..0x5ecf18 (first users 0x48e231..0x49271d, in am.c's function order) precede this unit's named constants
   ag_Pairs 0x5ecf18, ag_Chance, ai_TortureInstruments (named constants come first in an object), and its literals
   0x5ed048..0x5ed100 are first used from 0x493283 on. It has no plain .data block: its strings follow am.c's (from
   0x5ffdb4, first user 0x494f52) and end before amt_ai's block 0x60034c. The am_ tag is in this unit; the name am
   stays with the first part (it owns am.h). Names are ours.
   unit 0x00492fd0..0x00495ce0, split from am; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "am.h"
#include "amr.h"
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
AICHAR ai_DuelOpponent = {0}; /* 0x6f0478 */
extern char ai_aDataPathname[608];
char ai_ActionIniPathTbl[260]; /* 0xf83da0, the ini file of the actions */
int ai_EvaluationDepth;           /* 0xf83ea4, the depth of the evaluation stack */
AIACT ai_Actions
    [0x49]; /* 0xf83ec0, the registered actions (0x49 of them: the init clears 0x49 * 0x94 bytes) */
int ai_EvalStack
    [73]; /* 0xf86900, the action ids on the evaluation stack (73 deep) */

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

/* ---- 0x492fd0..0x494020 (was unk_490830.c): a random character generator, a dice duel between two
   characters (struct AGDUEL), two helpers that pick a character for a message ---- */
/* 0x5ecf18, the pairs (a, b) the duel accepts for a side (9 records) */
static const int ag_Pairs[9][2] = {{0, 1}, {1, 2}, {1, 3}, {1, 4}, {2, 2},
                                   {2, 3}, {2, 4}, {3, 3}, {3, 4}};

/* 0x5ecf60, five rows of cumulative chances */
static const float ag_Chance[5][6] = {
    {0.2f, 0.3787f, 0.5444f, 0.711f, 0.8999f, 1.0f},
    {0.19f, 0.3565f, 0.5222f, 0.6898f, 0.8666f, 1.0f},
    {0.1678f, 0.3343f, 0.5f, 0.6676f, 0.8444f, 1.0f},
    {0.1456f, 0.311f, 0.4888f, 0.6442f, 0.8222f, 1.0f},
    {0.1234f, 0.2998f, 0.4666f, 0.622f, 0.8111f, 1.0f}};
const AIREC10 ai_TortureInstruments[7] = {
    {0, 10, 20.0f, 40.0f},  {1, 13, 40.0f, 60.0f},   {2, 16, 60.0f, 80.0f},
    {3, 19, 80.0f, 100.0f}, {4, 23, 100.0f, 120.0f}, {5, 27, 120.0f, 140.0f},
    {6, 32, 140.0f, 160.0f}}; /* 0x5ecfd8 */

/* 0x492fd0, makes the random duel opponent ai_DuelOpponent for the duel kind k (1, 2, 4): draws a class 1..5 from the cumulative table row of k and a second class from a row near it, gives the opponent a random sex and first name and five stats in the range of the first class; returns (second class << 8) | first class */
unsigned int ai_MakeDuelOpponent(unsigned int k) {
  float t[15] = {0.2f, 0.55f, 0.85f, 0.95f, 1.0f,  0.1f, 0.4f, 0.7f,
                 0.9f, 1.0f,  0.05f, 0.25f, 0.55f, 0.8f, 1.0f};
  float r;
  int idx, i, base, mul;
  unsigned int v, ret, cls;
  char c;

  r = util_RandomF();
  if (k == 1)
    idx = 0;
  else
    idx = (k != 2) + 1;
  /* @original: cls and ret (and base / mul in the switch) are set only on a hit; every row ends at 1.0f,
     so the draws always hit. VC6 packs them into the dead k slot */
  for (i = 0; i < 5; i++) {
    if (r <= t[idx * 5 + i]) {
      cls = i + 1;
      break;
    }
  }
  if (idx == 1)
    v = util_Random(3);
  else {
    if (idx == 0)
      v = util_Random(2);
    else
      v = idx - util_Random(2);
  }
  r = util_RandomF();
  for (i = 0; i < 5; i++) {
    if (r <= t[v * 5 + i]) {
      ret = (i + 1) * 0x100;
      break;
    }
  }
  memset(&ai_DuelOpponent, 0, sizeof(ai_DuelOpponent));
  ai_DuelOpponent.sex = (unsigned char)util_Random(2);
  if (ai_DuelOpponent.sex == 0)
    strncpy(ai_DuelOpponent.name,
            txt_Ptrs[TXT_MAENNERNAMEN_DEUTSCH + util_Random(0xbf)], 15);
  else
    strncpy(ai_DuelOpponent.name,
            txt_Ptrs[TXT_FRAUENNAMEN_DEUTSCH + util_Random(0x70)], 15);
  switch (cls) {
  case 1:
    base = 0x15;
    mul = 0x2a;
    break;
  case 2:
    base = 0x15;
    mul = 0x3f;
    break;
  case 3:
    base = 0x3f;
    mul = 0x3f;
    break;
  case 4:
    base = 0x69;
    mul = 0x3f;
    break;
  case 5:
    base = 0xa8;
    mul = 0x54;
    break;
  }
  for (i = 0; i < 5; i++) {
    c = (char)util_Random(mul);
    ai_DuelOpponent.skills[i] = c + (char)base + 1;
  }
  ai_DuelOpponent.kind = 10;
  return ret | cls;
}
/* 0x493200, starts a duel between p and a fresh opponent of kind k (1, 2 or 4): the opponent
   (ai_MakeDuelOpponent), the stake and its raise from p's worth (gm_PlayerFactor), the starting side
   from the player record's first bias, phase 1; 0 for another character kind or a bad k */

int ai_DuelStart(AICHAR *p, AGDUEL *d, int k) {
  AIFIN *fin;
  unsigned int stats;
  int m, r;
  double x;
  float old;

  fin = gm_PlayerRecord(p);
  if (p == 0 || p->kind != 6 || d == 0 || (k != 1 && k != 2 && k != 4))
    return 0;
  d->stake = 0;
  stats = ai_MakeDuelOpponent(k);
  d->total = 0;
  m = gm_ConvertMoney(gm_GetWorth(p->id), ai_OwnPlayer);
  x = m;
  if (10000.0 > x)
    x = 10000.0;
  r = gm_PlayerFactor(
      (int)((x / (log10(x) + 1.0) * 0.10000000149011612) * (k * 0.25f)),
      ai_OwnPlayer);
  d->stake = r;
  d->raiseAmount = (int)(r * 0.1f);
  d->kind1 = 0;
  d->reserved2c = 0;
  d->kind2 = 0;
  d->reserved50 = 0;
  if (fin->duelBias < util_RandomF()) {
    d->side1.ch = p;
    d->side1.stats = 0xffff;
    d->side2.ch = &ai_DuelOpponent;
    d->side2.stats = stats;
    fin->duelBias = util_RandomF() * 0.11f + fin->duelBias + 0.2f;
  } else {
    d->side2.ch = p;
    d->side2.stats = 0xffff;
    d->side1.ch = &ai_DuelOpponent;
    d->side1.stats = stats;
    old = fin->duelBias;
    fin->duelBias = (old - 0.2f) - util_RandomF() * 0.11f;
  }
  d->phase = 1;
  return 1;
}
/* 0x493390, 1 when (the kind of side c, k) is a pair the duel accepts */

int ai_DuelAcceptAction(AGDUEL *d, AICHAR *c, int k) {
  int v;
  const int *q;

  if (c == d->side1.ch)
    v = d->kind1;
  else if (c == d->side2.ch)
    v = d->kind2;
  else
    return 0;
  q = &ag_Pairs[0][1];
  while (q[-1] != v || *q != k) {
    q += 2;
    if ((intptr_t)q >= (intptr_t)&ag_Pairs[9][1])
      return 0;
  }
  return 1;
}
/* 0x4933d0, accepts the action k for side c as ai_DuelAcceptAction does and sets it as the side's kind (kind1 / kind2) */

int ai_DuelSetAction(AGDUEL *d, AICHAR *c, int k) {
  int *q;
  int i;

  if (c == d->side1.ch)
    q = &d->kind1;
  else if (c == d->side2.ch)
    q = &d->kind2;
  else
    return 0;
  i = 0;
  while (ag_Pairs[i][0] != *q || ag_Pairs[i][1] != k) {
    i++;
    if (i >= 9)
      return 0;
  }
  *q = ag_Pairs[i][1];
  return 1;
}
/* 0x493420, a throw of the side c in the duel d: k != 0 throws three dice (faces from the ag_Chance row of skill 2, then a skill bonus of 0..3 pips added to one, the lowest or each die by a random way, unless all three are equal); k == 0 adds one die, its face from the row plus -1..1 by skill 0 and the sum so far, kept in 1..6. As in the original, t / n are not set when c is
   neither side, and w when no face row entry is reached (VC6 reads their stack homes there). */

void ai_DuelThrow(AGDUEL *d, AICHAR *c, int k) {
  unsigned char *t, *n, lvl;
  float f, r, roll;
  int i, j, sum, w, m, best, a, b, g, extra, h;
  short sv;

  if (c == d->side1.ch) {
    t = d->side1.t;
    n = &d->side1.n;
  } else if (c == d->side2.ch) {
    t = d->side2.t;
    n = &d->side2.n;
  }
  f = gm_GetSkill(c, 2);
  lvl = (int)(f * 100.0f) / 20;
  if (lvl >= 4)
    lvl = 4;
  if (k != 0) {
    h = util_Random(3);
    *n = 3;
    if (f > 0.8888f) {
      sv = util_Random(0x10);
      extra = sv ? 2 : 3;
    } else if (f > 0.5555f) {
      sv = util_Random(0x10);
      extra = sv ? 1 : 2;
    } else if (f > 0.3333f) {
      sv = util_Random(4);
      extra = sv ? 0 : 1;
    } else {
      sv = util_Random(8);
      extra = sv ? 0 : 1;
    }
    roll = util_RandomF();
    for (i = 0; i < 6; i++) {
      if (roll <= ag_Chance[lvl][i]) {
        a = i + 1;
        break;
      }
    }
    roll = util_RandomF();
    for (i = 0; i < 6; i++) {
      if (roll <= ag_Chance[lvl][i]) {
        b = i + 1;
        break;
      }
    }
    roll = util_RandomF();
    for (i = 0; i < 6; i++) {
      if (roll <= ag_Chance[lvl][i]) {
        g = i + 1;
        break;
      }
    }
    t[1] = (unsigned char)b;
    t[0] = (unsigned char)a;
    t[2] = (unsigned char)g;
    if (a == b && a == g)
      return;
    if (extra == 0)
      return;
    if (h == 0) {
      for (i = 0; i < 3; i++, extra--) {
        if (extra == 0)
          return;
        t[i] = (unsigned char)__min(6, t[i] + 1);
      }
      return;
    }
    if (h == 1) {
      best = -1;
      m = 6;
      for (i = 0; i < 3; i++) {
        if (m > t[i]) {
          best = i;
          m = t[i];
        }
      }
      if (best <= -1)
        return;
      t[best] = (unsigned char)__min(6, t[best] + extra);
      return;
    }
    j = util_Random(3);
    t[j] = (unsigned char)__min(6, t[j] + extra);
    return;
  }
  f = gm_GetSkill(c, 0);
  r = util_RandomF();
  i = 0;
  sum = 0;
  for (; i < *n; i++)
    sum += t[i];
  if (f > 0.66) {
    if (sum > 12)
      best = -1;
    else if (sum < 6)
      best = 1;
    else
      best = util_Random(3) - 1;
  } else if (f > 0.44) {
    if (sum > 13)
      best = -1;
    else if (sum < 5)
      best = 1;
    else
      best = util_Random(3) - 1;
  } else {
    if (sum > 14)
      best = -1;
    else if (sum < 4)
      best = 1;
    else
      best = util_Random(3) - 1;
  }
  for (i = 0; i < 6; i++) {
    if (r <= ag_Chance[lvl][i]) {
      w = __max(__min(best + i + 1, 6), 1);
      break;
    }
  }
  t[*n] = (unsigned char)w;
  (*n)++;
}
/* 0x4937a0, side c acts on the duel with k: 1 pays the stake and throws three dice, 2 pays the raise and adds a die, 3 pays the raise only, 4 only records the kind; 0 when the duel rejects the action */

int ai_DuelAct(AGDUEL *d, AICHAR *c, int k) {
  if (ai_DuelAcceptAction(d, c, k) == 0)
    return 0;
  switch (k) {
  case 1:
    if (c->kind == 6)
      cm_SendMoveGoodsUnchecked(-1, c->netId, 0, d->stake);
    d->total += d->stake;
    ai_DuelThrow(d, c, 1);
    ai_DuelSetAction(d, c, k);
    return 1;
  case 2:
    if (c->kind == 6)
      cm_SendMoveGoodsUnchecked(-1, c->netId, 0, d->raiseAmount);
    d->total += d->raiseAmount;
    ai_DuelThrow(d, c, 0);
    ai_DuelSetAction(d, c, k);
    return 1;
  case 3:
    if (c->kind == 6)
      cm_SendMoveGoodsUnchecked(-1, c->netId, 0, d->raiseAmount);
    d->total += d->raiseAmount;
    ai_DuelSetAction(d, c, k);
    return 1;
  case 4:
    ai_DuelSetAction(d, c, k);
    return 1;
  default:
    return 0;
  }
}
/* 0x493890, the next action of the AI duel opponent c (kind 10) for ai_DuelAct: state 0 throws (1); states 1 / 2 take one more die (2) while the points short of 17 are 6 or more, else stop (3) or another die by a chance from the shortfall and its class; state 3 answers 3 or 4 by its sum against the other side's dice; 0 for any other side or state */

int ai_DuelOpponentAction(AGDUEL *d, AICHAR *c) {
  unsigned char b1, b2;
  unsigned char *t;
  int u, me, i, sum, s;
  float f;

  if (c->kind == 10) {
    if (c == d->side1.ch) {
      s = d->kind1;
      u = d->side1.stats & 0xff;
      b1 = d->side1.n;
      t = d->side1.t;
      b2 = d->side2.n;
      me = 0;
    } else {
      if (c != d->side2.ch)
        return 0;
      s = d->kind2;
      u = d->side2.stats & 0xff;
      b1 = d->side2.n;
      t = d->side2.t;
      b2 = d->side1.n;
      me = 1;
    }
    for (i = 0, sum = 0; i < b1; i++)
      sum += t[i];
    switch (s) {
    case 0:
      return 1;
    case 1:
    case 2:
      sum = 0x11 - sum;
      if (sum >= 6)
        return 2;
      if (sum == 0)
        return 3;
      f = ((1.0f - u * 0.2f) * 0.25f + 1.0f) * (sum * 0.16666667f);
      if (f > util_RandomF())
        return 2;
      break;
    case 3:
      f = (sum + me) * 0.05882353f;
      if (f >= 1.0f)
        return 3;
      if (6 - u >= f - b2 * 3.5f)
        break;
      return 4;
    default:
      return 0;
    }
    return 3;
  }
  return 0;
}
/* 0x493a40, advances the duel to its next phase: phase 2 compares the sides' triples, phases 3 and 4 the dice sums (over 17 or kind 4 ends the side's turn) */

void ai_DuelNextPhase(AGDUEL *d) {
  int ph;
  int i;
  int s1 = 0;
  int s2 = 0;
  int sum1 = 0;
  int sum2 = 0;

  ph = d->phase;
  if (ph == 1) {
    d->phase = 2;
    return;
  }
  if (ph == 2) {
    if (d->side1.t[0] == d->side1.t[1] && d->side1.t[0] == d->side1.t[2])
      s1 = d->side1.t[2] + d->side1.t[1] + d->side1.t[0];
    if (d->side2.t[0] == d->side2.t[1] && d->side2.t[0] == d->side2.t[2])
      s2 = d->side2.t[2] + d->side2.t[1] + d->side2.t[0];
    if (s1 > s2) {
      d->phase = 5;
      return;
    }
    if (s2 > 0) {
      d->phase = 6;
      return;
    }
    if (d->kind1 == 4) {
      d->phase = 6;
      return;
    }
    d->phase = d->kind2 == 4 ? 5 : 3;
    return;
  } else {
    for (i = 0; i < d->side1.n; i++)
      sum1 += d->side1.t[i];
    for (i = 0; i < d->side2.n; i++)
      sum2 += d->side2.t[i];
    if (ph == 3) {
      if (sum1 > 17 || d->kind1 == 4) {
        d->phase = 6;
        return;
      }
      if (d->kind1 == 3 && d->kind2 == 3) {
        d->phase = (sum1 <= sum2) + 5;
        return;
      }
      d->phase = 4;
      return;
    }
    if (ph == 4) {
      if (sum2 > 17 || d->kind2 == 4) {
        d->phase = 5;
        return;
      }
      if (d->kind1 == 3 && d->kind2 == 3) {
        d->phase = (sum1 <= sum2) + 5;
        return;
      }
      d->phase = 3;
    }
    return;
  }
}
/* 0x493be0, sets object o's target (field 0x1e) for its owner p: an office holder (sel 7) picks a colleague of his office column he dislikes, sel 10 a partner from the random walk; without one the target is cleared to -1 (always for sel 3 / 4, else two times in three) */

int ai_ChooseObjectTarget(AICHAR *p, AIOBJ *o) {
  AMTREC offices[6];
  AMTKIND kind;
  AICHAR *q;
  int r, n, cnt, i;
  signed char v;

  q = 0;
  r = util_Random(3);
  if (p == 0 || o == 0 || p->sel == 0 || p->money < 2)
    return 0;
  if (p->sel == 7) {
    float liking;

    if (p->officeKind == 0)
      goto release;
    if (amt_GetKind(p->officeKind, &kind) == 0)
      return 0;
    cnt = amt_GetColumnOffices(kind.col, 6, offices);
    if (cnt == 0)
      return 0;
    i = util_Random(cnt);
    n = cnt;
    do {
      if (p->netId != offices[i].owner &&
          (q = gm_FindChar(offices[i].owner)) != 0) {
        liking = gm_Liking(p->id, q->id, 1);
        if (liking < util_Random(30) + 40.0f)
          break;
        q = 0;
      }
      n--;
      i = (i + 1) % cnt;
    } while (n != 0);
  } else if (p->sel == 10) {
    int flags;
    unsigned short id;

    flags = 0xc00;
    if (ai_FindPartnersRandomWalk(p, 1, &flags, 0.0f, util_Random(30) + 40.0f,
                                  &id) == 0)
      goto release;
    q = &ai_Chars[id];
  } else
    goto release;
  if (q != 0) {
    v = 1;
    cm_BeginFieldBlock(o, o->objId);
    cm_AddFieldDelta(4, 1, 0x1e, &q->netId);
    cm_AddFieldDelta(1, 1, 0x22, &v);
    v = (signed char)util_Random(8);
    cm_AddFieldDelta(1, 1, 0x1c, &v);
    v = (signed char)util_Random(8);
    cm_AddFieldDelta(1, 1, 0x1d, &v);
    cm_SendFieldDeltas();
    return 1;
  }
release:
  if (p->sel != 3 && p->sel != 4 && r == 0)
    return 0;
  {
    int target;

    v = 1;
    target = -1; /* no target */
    cm_BeginFieldBlock(o, o->objId);
    cm_AddFieldDelta(4, 1, 0x1e, &target);
    cm_AddFieldDelta(1, 1, 0x22, &v);
    v = -1;
    cm_AddFieldDelta(1, 1, 0x1c, &v);
    cm_AddFieldDelta(1, 1, 0x1d, &v);
    cm_SendFieldDeltas();
  }
  return 1;
}
/* 0x493ea0, the successor of p for the kill-player event (he_RunKillPlayer): an alive adult (above 11) child of
   p's children (relatives[3..7]) picked at random, else p's spouse for a kind other than 5 (a living, adult
   kind 1..9 without the flag 0x40000); 0 when none, and for a kind 5 p with children but no candidate the
   spouse's and the children's links to p are cleared in the field messages */

AICHAR *ai_FindSuccessor(AICHAR *p) {
  AICHAR *list[5];
  AICHAR *q, *s, *found;
  int n, m, i, k;
  int *lp;

  found = 0;
  m = 0;
  n = 0;
  lp = &p->relatives[3];
  for (i = 0; i < 5; i++, lp++) {
    q = gm_FindChar(*lp);
    if (q != 0) {
      n++;
      if (q->health > 0 && q->age > 11)
        list[m++] = q;
    }
  }
  if (m != 0)
    found = list[util_Random(m)];
  if (p->kind == 5) {
    if (found != 0)
      return found;
    if (n != 0) {
      int neg;

      q = gm_FindChar(p->relatives[0]);
      neg = -1;
      if (q != 0) {
        cm_BeginFieldBlock(q, q->netId);
        cm_AddFieldDelta(4, 1, 0x5c, &neg);
        cm_SendFieldDeltas();
      }
      for (i = 0; i < 5; i++) {
        s = gm_FindChar(p->relatives[3 + i]);
        if (s != 0) {
          if (s->relatives[1] == p->netId)
            k = 1;
          else if (s->relatives[2] != p->netId)
            continue;
          else
            k = 2;
          cm_BeginFieldBlock(s, s->netId);
          cm_AddFieldDelta(4, 1, k * 4 + 0x5c, &neg);
          cm_SendFieldDeltas();
        }
      }
    }
  } else {
    q = gm_FindChar(p->relatives[0]);
    if (q != 0 && q->health > 0 && q->kind > 1 && q->kind < 10 &&
        (q->flags1c8 & 0x40000) == 0)
      return q;
    if (found != 0 && found->kind > 1 && found->kind < 10)
      return found;
  }
  return 0;
}

/* ---- 0x494020..0x494e70 (was unk_494020.c): decision / rating callbacks that compare two characters
   (closeness, rank, random rolls), a plan's tries, pair and group ratings ---- */

/* 0x494020, decides whether plan q is worth it for the character a (c18): score 3 or below no, 18 or above
   yes, else the character's life + health against a limit of ai_PlanLevel times 190 / 90 / 70 by its
   mood[11][0], then its liking against c1c's and c14's, and a coin toss */
int ai_PlanWorth(AIPLAN *q) {
  AICHAR *a, *b, *c;
  unsigned int n;
  float lim, x, d, sum, rank;

  if (q->score <= 3.0f)
    return 0;
  if (q->score >= 18.0f)
    return 1;
  n = ai_PlanLevel(q);
  a = gm_FindChar(q->c18);
  b = gm_FindChar(q->c1c);
  c = gm_FindChar(q->c14);
  sum = (float)a->v024 + a->f01c;
  rank = a->mood[11][0] - 2.0f;
  if (rank > 0.66f)
    lim = (float)(n * 190);
  else if (rank > 0.33f)
    lim = (float)(n * 90);
  else
    lim = (float)(n * 70);
  if (lim > sum)
    return 1;
  x = gm_Liking(a->id, b->id, 1) * 0.01f;
  d = gm_Liking(c->id, b->id, 1) * 0.01f;
  if (x * 1.1f > d * 0.9f && x < d)
    return 0;
  return util_Random(2);
}
/* 0x4941b0, the AI accuser's answer to the trial's torture question (request kind 1 of the trial's ask-AI callback
   cm_TrialAskAI): a coin toss, 1 to torture the accused */

int ai_DecideTorture(AIPLAN *q) { return util_Random(2) != 0; }
/* 0x4941d0, the AI accuser's pick of the torture instrument (request kind 2 of cm_TrialAskAI): a random 0 .. 6, the
   index of the seven instruments (plan.instrument) */

int ai_DecideTortureInstrument(AIPLAN *q) { return util_Random(7); }
/* 0x4941e0, the torturer's mercy in the trial (request kind 3 of the trial's ask-AI callback cm_TrialAskAI):
   the torturer (c28) gives in (1) when he likes the accused (c18) by more than 20 over the accuser (c14), goes on
   (0) when he likes the accuser by more than 20 more, and tosses a coin between; with no torturer 1 */

int ai_DecideTortureMercy(AIPLAN *q) {
  AICHAR *a, *b, *c;
  float x, y;

  c = gm_FindChar(q->c28);
  if (!c)
    return 1;
  a = gm_FindChar(q->c18);
  b = gm_FindChar(q->c14);
  x = gm_Liking(a->id, c->id, 1);
  y = gm_Liking(b->id, c->id, 1);
  if (x - y > 20.0f)
    return 1;
  if (y - x > 20.0f)
    return 0;
  return util_Random(2);
}
/* 0x4942a0, a level from the score: score / 4, clamped to 2..6 */

int ai_PlanLevel(AIPLAN *q) {
  return (int)min(max(q->score * 0.25f, 2.0f), 6.0f);
}
/* 0x494300, rolls the plan's tries on the record of q->instrument: each try's amount v = base + spread * a random
   (halved when q->answer is set) adds up; a total reaching q->amount (a quarter of the time reduced by 25%) or a try
   above 0.33 of it (shrinking 20% a try) succeeds; q->penalty is the negated total */

int ai_PlanRollTries(AIPLAN *q) {
  const AIREC10 *t;
  float f, lim, scale, acc, v, sum;
  int i;

  q->success = 0;
  t = ai_FindInstrumentRecord(q->instrument);
  f = q->amount;
  lim = f * 0.33f;
  i = 0;
  acc = 0.0f;
  for (; i < q->tries; i++) {
    scale = 0.5f;
    if (q->answer == 0)
      scale = 1.0f;
    v = cm_RandomFloat() * t->spread * scale + t->base;
    sum = acc + v;
    if (sum >= f) {
      acc = v + acc;
      if (cm_Random(4))
        acc = acc * 0.75;
      q->success = 1;
      break;
    }
    if (v > lim) {
      acc = acc + lim;
      q->success = 1;
      break;
    }
    lim = lim * 0.8f;
    acc = sum;
  }
  q->penalty = -acc;
  return q->success;
}
/* 0x494410, the vote of a trial judge or assessor (request kind 4 of the trial's ask-AI callback cm_TrialAskAI):
   1 for the accused when his liking of and mix with the voter (c18) outweigh the accuser's (c14) plus the plan's
   score^2 * 0.0025, 0 otherwise; the accused's item 0x22e tips it and a torture raises his side, while a confession
   (success) or a guilty plea gives no vote for him */

int ai_DecideAcquittal(AICHAR *ch, AIPLAN *q) {
  AICHAR *a, *b;
  float x, y, c, d;

  if (q->success != 1 && q->plea != 1) {
    a = gm_FindChar(q->c18);
    b = gm_FindChar(q->c14);
    x = gm_Liking(a->id, ch->id, 1) * 0.01f;
    y = gm_Liking(b->id, ch->id, 1) * 0.01f;
    if (ai_InventoryHas(a, ob_NEKROMANTENROBE)) {
      x = x + 0.1f;
      y = y - 0.1f;
    }
    x = min(max(0.0f, x), 1.0f);
    y = min(max(0.0f, y), 1.0f);
    c = gm_Mix(a, ch, 4);
    d = gm_Mix(b, ch, 4);
    d = d + q->score * q->score * 0.0025f;
    if (q->tortured) {
      x = x * 1.1f;
      y = y * 0.9f;
    }
    if (c + x > d + y)
      return 1;
  }
  return 0;
}
/* 0x4945c0, the rank (0..7) of the plan's score rounded minus one: 4..5 -> 1, 6..7 -> 2 .. 14..16 -> 6, more -> 7; one less
   for a character with flag 0x22e */

int ai_PlanRank(AIPLAN *q) {
  int n, r;
  float fl;
  AICHAR *c;

  n = (int)(q->score - 1.0f);
  fl = q->score - floor(q->score);
  c = gm_FindChar(q->c18);
  if (fl >= 0.5f)
    n++;
  switch (n < 0 ? 0 : n) {
  case 0:
  case 1:
  case 2:
  case 3:
    r = 0;
    break;
  case 4:
  case 5:
    r = 1;
    break;
  case 6:
  case 7:
    r = 2;
    break;
  case 8:
  case 9:
    r = 3;
    break;
  case 10:
  case 11:
    r = 4;
    break;
  case 12:
  case 13:
    r = 5;
    break;
  case 14:
  case 15:
  case 16:
    r = 6;
    break;
  default:
    r = 7;
  }
  if (r > 0 && ai_InventoryHas(c, ob_NEKROMANTENROBE))
    r--;
  return r;
}
/* 0x4946c0, the sentence a trial judge picks (request kind 5 of the trial's ask-AI callback cm_TrialAskAI): the
   plan's rank raised by 0 / 1 / 2 by the judge's liking of the accused against thresholds scaled by record 0's
   current law value (k = 0.7 + (5 - cur) * 0.1), 5 -> 4 for a judge without an office, 7 -> 6 under rank 2,
   clamped to 0 .. 9 */

int ai_DecideSentence(AICHAR *ch, AIPLAN *q) {
  int n;
  float k, d;
  AIDEC dec;
  AICHAR *c;

  n = ai_PlanRank(q);
  gv_GetTableRecord(0, &dec);
  k = (5.0f - (float)dec.cur) * 0.1f + 0.7f;
  c = gm_FindChar(q->c18);
  d = gm_Liking(c->id, ch->id, 1);
  if (!(d > k * 66.666f)) {
    if (d > k * 33.333f)
      n += 1;
    else
      n += 2;
  }
  if (n == 5) {
    if (c->officeKind == 0)
      n = 4;
  } else if (n == 7 && c->level < 2)
    n = 6;
  n = n <= 0 ? 0 : n;
  if (n >= 9)
    n = 9;
  return n;
}
/* 0x4947a0, a rating from the wealth of two characters: x / (log10 x + 1) * 0.1 * 32, x at least 10000 */

int ai_WealthRating(AICHAR *a, AICHAR *b) {
  int x, y;
  double d;

  x = gm_GetWorth(a->id);
  y = gm_GetWorth(b->id);
  d = gm_ConvertMoney(y, ai_OwnPlayer) + gm_ConvertMoney(x, ai_OwnPlayer);
  if (10000.0 > d)
    d = 10000.0;
  return (int)((d / (log10(d) + 1.0) * 0.1f) * 32.0);
}
/* 0x494830, the same with 0.05 */

int ai_WealthRatingHalf(AICHAR *a, AICHAR *b) {
  int x, y;
  double d;

  x = gm_GetWorth(a->id);
  y = gm_GetWorth(b->id);
  d = gm_ConvertMoney(y, ai_OwnPlayer) + gm_ConvertMoney(x, ai_OwnPlayer);
  if (10000.0 > d)
    d = 10000.0;
  return (int)((d / (log10(d) + 1.0) * 0.05f) * 32.0);
}
/* 0x4948c0, the record of the torture-instrument table ai_TortureInstruments with this key */

const AIREC10 *ai_FindInstrumentRecord(int key) {
  int i;

  for (i = 0; i < 7; i++)
    if (ai_TortureInstruments[i].key == key)
      return &ai_TortureInstruments[i];
  return 0;
}
/* 0x4948f0, rolls the three study offers (price, two subject indexes) of a character for the university: the price
   is its worth * 0.025 split by the map distance from player slot 0's place to slots 1 .. 3, whose offer it is;
   the first subject is fixed (4, 3, 2) and the second one of three (0 / 3 / 1, 1 / 2 / 0, 0 / 4 / 1) */

void ai_RollStudyOffers(AICHAR *ch, AISTUDYOFFER *out) {
  int t[3][4] = {{4, 0, 3, 1}, {3, 1, 2, 0}, {2, 0, 4, 1}};
  float f[3];
  float m;
  int i, k, v;

  v = gm_GetWorth(ch->id);
  k = (int)(v * 0.025f);
  m = 0.0f;
  for (i = 0; i < 3; i++) {
    f[i] =
        gm_MapDistance(ai_PlayerSlotsArr[0].mapX, ai_PlayerSlotsArr[0].mapY,
                       ai_PlayerSlotsArr[i + 1].mapX, ai_PlayerSlotsArr[i + 1].mapY);
    if (f[i] > m)
      m = f[i];
    out[i].subject = t[i][0];
    out[i].level = t[i][util_Random(3) + 1];
  }
  for (i = 0; i < 3; i++) {
    f[i] = 1.0f / m * f[i];
    out[i].price = (int)(k * f[i]);
  }
}
/* 0x494a30, whether the examinee b passes the guild master a's master exam (the event he_RunFeastInvitation): no when
   the master's partner is the examinee, else 1 when the examinee's liking plus 2.5 per level he is above the
   master reaches a random * 75 */

int ai_MasterExamPassed(AICHAR *a, AICHAR *b) {
  float t, s;
  int x, y;

  if (a->netId == (unsigned int)b->partner)
    return 0;
  x = gm_CharLevel(a->id, 0);
  y = gm_CharLevel(b->id, 0);
  t = (float)(y - x) * 2.5f;
  s = gm_Liking(a->id, b->id, 1) + t;
  if (s < util_RandomF() * 75.0f)
    return 0;
  return 1;
}
/* 0x494ac0, evaluates a feast: a host and up to four guests. Each guest's relation d (-2 .. 2) to the
   host is the host's level less a third and a quarter plus (5 - the menu pick) + (5 - the musician
   pick), less the guest's level, clamped to -2 .. 2; when send is set the relation change goes out
   (cm_SendRelations, a random strength by d). The feast's cost (menu and musicians 0 .. 5: the texts
   _MN_FEST_ESSEN / _MN_FEST_MUSIKER, the feedback's %T) goes to g->cost. Returns 0, or -1 .. -6 for a
   bad group */

int ai_EvalFest(AIGRP *g, int send) {
  int i, lv, base, d, v, w, menuPenalty, musicPenalty;

  if (!g)
    return -1;
  if (!g->leader)
    return -2;
  if (g->essen > 5)
    return -3;
  if (g->musik > 5)
    return -4;
  if (g->n == 0 || g->n > 4)
    return -5;
  musicPenalty = 5 - g->musik;
  menuPenalty = 5 - g->essen;
  lv = gm_CharLevel(g->leader->id, 0);
  base = lv - lv / 3 - lv / 4 + menuPenalty + musicPenalty;
  for (i = 0; i < g->n; i++) {
    if (!g->mem[i].ch)
      return -6;
    d = gm_CharLevel(g->mem[i].ch->id, 0);
    g->mem[i].d = max(min(base - d, 2), -2);
  }
  for (i = 0; i < g->n; i++) {
    switch (g->mem[i].d) {
    case -2:
      v = -0x10 - util_Random(0x10);
      break;
    case -1:
      v = -8 - util_Random(8);
      break;
    case 0:
      v = util_Random(8) + 8;
      break;
    case 1:
      v = util_Random(0x10) + 0x10;
      break;
    case 2:
      v = util_Random(0x10) + 0x18;
    }
    if (send)
      cm_SendRelations(g->leader->netId, g->mem[i].ch->netId, v, 1);
  }
  w = gm_GetWorth(g->leader->id);
  g->cost = (int)((float)(10 - g->musik - g->essen) * w * g->n * 0.001f);
  if (send)
    cm_SendMoveGoods(-1, g->leader->netId, ai_OwnPlayer, g->cost);
  return 0;
}
/* 0x494d40, the favor (Gunst) a payment of n buys the payer a with the target b: (a's level - b's
   level + 10) * n, the relation change cm_SendRelations carries (the bewitch window's "Gunst",
   ai_BewitchOrder) */

int ai_RelationGain(AICHAR *payer, AICHAR *target, int n) {
  int payerLevel, targetLevel;

  payerLevel = gm_CharLevel(payer->id, 0);
  targetLevel = gm_CharLevel(target->id, 0);
  return (int)((float)((payerLevel - targetLevel + 10) * n * 3) * 0.33333334f);
}
/* 0x494d90, whether the attacker a wins the brawl against b: the mixed skill of the two (gm_Mix 3) plus
   a random roll, less 0.25 while b's order 0xd holds or plus 0.1 for b's order 0xa (the order that
   applied goes to *out, 0x3b for none); 1 when the score passes 1.0 */

int ai_BrawlWin(AICHAR *attacker, AICHAR *defender, int *out) {
  float sum, modifier;
  int appliedOrder;
  ORDMSG msg;

  sum = gm_Mix(attacker, defender, 3) + util_RandomF();
  modifier = 0.0f;
  appliedOrder = 0x3b;
  memset(&msg, 0, sizeof(msg));
  msg.kind = 1;
  if (ord_DispatchOrder(0xd, defender, &msg) & 2) {
    modifier = -0.25f;
    appliedOrder = 0xd;
  } else if (ord_DispatchOrder(10, defender, &msg) & 2) {
    modifier = 0.1f;
    appliedOrder = 10;
  }
  if (out)
    *out = appliedOrder;
  if (sum + modifier > 1.0f)
    return 1;
  return 0;
}
/* the action table file is written and read field by field; a failed transfer closes the file and fails */
#define AM_WRITE(p, size)                                                      \
  if (vfs_fwrite(p, size, 1, f) <= 0) {                                        \
    vfs_fclose(f);                                                             \
    return 0;                                                                  \
  }
#define AM_READ(p, size)                                                       \
  if (vfs_fread(p, size, 1, f) <= 0) {                                         \
    vfs_fclose(f);                                                             \
    return 0;                                                                  \
  }

/* 0x494e70, loads the action table from /gamedata/ai/ai_data_2.dfn (or, with ai_WriteActionTable set, registers
   the actions from ai_method_addon.ini and writes the table) */
int ai_LoadActionTable(void) {
  unsigned int n;
  int hdr[2];
  AIACT r;
  unsigned int i;
  int k;

  n = 0x49;
  memset(ai_Actions, 0, 0x49 * sizeof(AIACT));
  hdr[0] = 'aDFn';
  if (ai_WriteActionTable != 0) {
    void *f;

    hdr[1] = 0x49;
    GetModuleFileNameA(main_pInstance, ai_ActionIniPathTbl, 0x104);
    strrchr(ai_ActionIniPathTbl, 0x5c)[1] = 0;
    strcat(ai_ActionIniPathTbl, "ai_method_addon.ini");
    if (ai_RegisterBaseActions(ai_WriteActionTable) == 0)
      return 0;
    if (ai_RegisterGraveActions(ai_WriteActionTable) == 0)
      return 0;
    if (ai_RegisterBuildingActions(ai_WriteActionTable) == 0)
      return 0;
    if (ai_RegisterSocialActions(ai_WriteActionTable) == 0)
      return 0;
    f = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "wb", vfs_Root);
    if (f == 0)
      return 0;
    AM_WRITE(&hdr[0], 4);
    AM_WRITE(&hdr[1], 4);
    for (k = 0; k < 0x49; k++) {
      AM_WRITE(&ai_Actions[k].id, 1);
      AM_WRITE(ai_Actions[k].name, 0x20);
      AM_WRITE(&ai_Actions[k].w1[0].k, 1);
      AM_WRITE(&ai_Actions[k].w1[0].w, 4);
      AM_WRITE(&ai_Actions[k].w1[1].k, 1);
      AM_WRITE(&ai_Actions[k].w1[1].w, 4);
      AM_WRITE(&ai_Actions[k].w1[2].k, 1);
      AM_WRITE(&ai_Actions[k].w1[2].w, 4);
      AM_WRITE(&ai_Actions[k].w1[3].k, 1);
      AM_WRITE(&ai_Actions[k].w1[3].w, 4);
      AM_WRITE(&ai_Actions[k].w2[0].k, 1);
      AM_WRITE(&ai_Actions[k].w2[0].w, 4);
      AM_WRITE(&ai_Actions[k].w2[1].k, 1);
      AM_WRITE(&ai_Actions[k].w2[1].w, 4);
      AM_WRITE(&ai_Actions[k].w2[2].k, 1);
      AM_WRITE(&ai_Actions[k].w2[2].w, 4);
      AM_WRITE(&ai_Actions[k].w2[3].k, 1);
      AM_WRITE(&ai_Actions[k].w2[3].w, 4);
    }
    vfs_fclose(f);
    return 1;
  } else {
    void *f;

    f = vfs_Tfopen("/gamedata/ai/ai_data_2.dfn", "rb", vfs_Root);
    if (f == 0)
      return 0;
    if (ai_RegisterBaseActions(ai_WriteActionTable) == 0 ||
        ai_RegisterGraveActions(ai_WriteActionTable) == 0 ||
        ai_RegisterBuildingActions(ai_WriteActionTable) == 0 ||
        ai_RegisterSocialActions(ai_WriteActionTable) == 0) {
      vfs_fclose(f);
      return 0;
    }
    AM_READ(hdr, 4);
    if (hdr[0] != 'aDFn')
      return 0;
    AM_READ(&n, 4);
    for (i = 0; i < n; i++) {
      AM_READ(&r.id, 1);
      AM_READ(r.name, 0x20);
      AM_READ(&r.w1[0].k, 1);
      AM_READ(&r.w1[0].w, 4);
      AM_READ(&r.w1[1].k, 1);
      AM_READ(&r.w1[1].w, 4);
      AM_READ(&r.w1[2].k, 1);
      AM_READ(&r.w1[2].w, 4);
      AM_READ(&r.w1[3].k, 1);
      AM_READ(&r.w1[3].w, 4);
      AM_READ(&r.w2[0].k, 1);
      AM_READ(&r.w2[0].w, 4);
      AM_READ(&r.w2[1].k, 1);
      AM_READ(&r.w2[1].w, 4);
      AM_READ(&r.w2[2].k, 1);
      AM_READ(&r.w2[2].w, 4);
      AM_READ(&r.w2[3].k, 1);
      AM_READ(&r.w2[3].w, 4);
      memmove(r.w3, r.w1, sizeof(r.w3));
      if (r.id < 0x49) {
        ai_Actions[r.id].id = r.id;
        strcpy(ai_Actions[r.id].name, r.name);
        memcpy(ai_Actions[r.id].w1, r.w1, sizeof(ai_Actions[r.id].w1));
        memcpy(ai_Actions[r.id].w2, r.w2, sizeof(ai_Actions[r.id].w2));
        memcpy(ai_Actions[r.id].w3, r.w3, sizeof(ai_Actions[r.id].w3));
      }
    }
    vfs_fclose(f);
    return 1;
  }
}
#undef AM_WRITE
#undef AM_READ
/* 0x495520, registers an action into ai_Actions: its short / long desire weights come from ai_method_addon.ini when ini is set, else they are cleared */

int am_RegisterMethod(AIACT *a, int ini) {
  AIACT *act = a;
  char key[64];
  char val[128];
  int i, found;

  if (act->id > 0 && act->id < 0x49) {
    if (ini != 0) {
      for (i = 0; i < 4; i++) {
        sprintf(key, "ShortDesire%li", i + 1);
        if (GetPrivateProfileStringA(act->name, key, "", val, sizeof(val),
                                     ai_ActionIniPathTbl) != 0) {
          act->w1[i].k = (unsigned char)ai_GetDesireByName(val);
          sprintf(key, "ShortChange%li", i + 1);
          GetPrivateProfileStringA(act->name, key, "", val, sizeof(val),
                                   ai_ActionIniPathTbl);
          act->w1[i].w = (float)atof(val);
        } else {
          act->w1[i].k = 0xff;
          act->w1[i].w = 0.0f;
        }
        sprintf(key, "LongDesire%li", i + 1);
        if (GetPrivateProfileStringA(act->name, key, "", val, sizeof(val),
                                     ai_ActionIniPathTbl) != 0) {
          act->w2[i].k = (unsigned char)ai_GetDesireByName(val);
          sprintf(key, "LongChange%li", i + 1);
          GetPrivateProfileStringA(act->name, key, "", val, sizeof(val),
                                   ai_ActionIniPathTbl);
          act->w2[i].w = (float)atof(val);
        } else {
          act->w2[i].k = 0xff;
          act->w2[i].w = 0.0f;
        }
      }
      /* an action without any need it changes is reported (the message is only formatted);
         the compare with -1 of the zero-extended kind is always true, as in the original */
      found = 0;
      for (i = 0; !found && i < 4; i++) {
        if ((act->w1[i].k != -1 && act->w1[i].w != 0.0f) ||
            (act->w2[i].k != -1 && act->w2[i].w != 0.0f))
          found = 1;
      }
      if (!found)
        sprintf(
            val,
            "am_RegisterMethod(): Methode '%s' hat keinerlei Auswirkungen!!!",
            act->name);
      memmove(act->w3, act->w1, sizeof(act->w3));
    } else {
      for (i = 0; i < 4; i++) {
        act->w1[i].k = 0xff;
        act->w1[i].w = 0.0f;
        act->w2[i].k = 0xff;
        act->w2[i].w = 0.0f;
        act->w3[i].k = 0xff;
        act->w3[i].w = 0.0f;
      }
    }
    ai_Actions[act->id] = *act;
  }
  return 1;
}
/* 0x495770, pushes an action onto the evaluation stack */

void ai_PushAction(int k) {
  ai_EvalStack[ai_EvaluationDepth] = k;
  ai_EvaluationDepth++;
}
/* 0x495790, pops the evaluation stack */

void ai_PopAction(void) { ai_EvaluationDepth--; }
/* 0x4957a0, whether an action is on the evaluation stack */

int ai_ActionOnStack(int k) {
  int i;

  for (i = 0; i < ai_EvaluationDepth; i++) {
    if (ai_EvalStack[i] == k)
      return 1;
  }
  return 0;
}
/* 0x4957d0, chooses the next action of character i: the best short-term and the best long-term rating */

int ai_ChooseAction(int i) {
  float best1, best2, a, b;
  int k;
  unsigned int id2, id1;
  int r1, r2, r;
  AIARG s2, s1, b2s1, b1s2, b1s1, b2s2;
  AIACT *act;
  AICHAR *p;

  p = &ai_Chars[i];
  best1 = -1e30f;
  best2 = -1e30f;
  id1 = 0;
  id2 = 0;
  r1 = 0;
  r2 = 0;
  b1s1.kind = 0;
  b2s1.kind = 0;
  b1s2.kind = 0;
  b2s2.kind = 0;
  for (k = 0; k < 0x49; k++) {
    act = &ai_Actions[k];
    if (act->id != 0 && act->id != p->act && (p->mask & act->flags) != 0) {
      s1.kind = 0;
      s1.ref = 0;
      s1.arg = 0;
      s2.kind = 0;
      s2.ref = 0;
      s2.arg = 0;
      r = act->eval != 0 ? act->eval(&a, &b, k, p, 0, &s1, &s2) : 0;
      /* @original: decide is tested twice; VC6 drops the repeated test, but the third reference bases
         the action pointer on &act->decide as in the original */
      if (r != 0 && (a >= best1 || b >= best2) && act->decide != 0)
        r = act->decide != 0 ? act->decide(0, p, 0, &s1, &s2) : 0;
      else
        r = 0;
      if (r != 0) {
        if (a >= best1) {
          b1s1 = s1;
          best1 = a;
          id1 = act->id;
          b1s2 = s2;
          r1 = r;
        }
        if (b >= best2) {
          best2 = b;
          id2 = act->id;
          b2s1 = s1;
          b2s2 = s2;
          r2 = r;
        }
      }
    }
  }
  if (best1 != 0.0f && best1 >= best2) {
    p->prev = (unsigned char)id1;
    p->arg1 = b1s1;
    p->act = (unsigned char)r1;
    p->arg2 = b1s2;
  } else {
    p->prev = (unsigned char)id2;
    p->arg1 = b2s1;
    p->act = (unsigned char)r2;
    p->arg2 = b2s2;
  }
  return p->act;
}

/* ---- out of address order: 0x495a50 belongs between 0x4957d0 and 0x495ce0. Defined above its callers, the
   draft's register use changes 0x496e40 / 0x499660 (matched) and 0x496610 / 0x499c10; move it back once it
   matches (layout 2026-10-22). ---- */

/* 0x495a50, rates the actions that lead to action kind for character id (recursion guarded by the stack) */
int ai_ChooseSubAction(int kind, int id, int c, AIARG *o1, AIARG *o2) {
  float best1, best2, a, b;
  int k, r, r1, r2;
  AIARG s1, s2, b1s1, b2s1, b1s2, b2s2;
  AIACT *act;
  AICHAR *p;

  best1 = -1e30f;
  best2 = -1e30f;
  p = &ai_Chars[id];
  r1 = 0;
  r2 = 0;
  b1s1.kind = 0;
  b2s1.kind = 0;
  b1s2.kind = 0;
  b2s2.kind = 0;
  if (ai_ActionOnStack(kind) != 0)
    return 0;
  if (p->mask == 0)
    p->mask = 1;
  for (k = 0; k < 0x49; k++) {
    act = &ai_Actions[k];
    if (act->id != 0 && act->id != p->act && ai_ActionOnStack(act->id) == 0) {
      ai_PushAction(ai_Actions[k].id);
      s1 = *o1;
      s2 = *o2;
      if (act->eval != 0)
        act->eval(&a, &b, k, p, c, &s1, &s2);
      if ((a >= best1 || b >= best2) && act->decide != 0) {
        r = act->decide(kind, p, c, &s1, &s2);
        if (r != 0) {
          if (a >= best1) {
            b1s1 = s1;
            best1 = a;
            r1 = r;
            b1s2 = s2;
          }
          if (b >= best2) {
            best2 = b;
            b2s1 = s1;
            b2s2 = s2;
            r2 = r;
          }
        }
      }
      ai_PopAction();
    }
  }
  if (best1 != 0.0f && best1 >= best2) {
    *o1 = b1s1;
    *o2 = b1s2;
    return r1;
  }
  *o1 = b2s1;
  *o2 = b2s2;
  return r2;
}

/* unlinked: the "DummyUnversehrtheit" execute callback returns 1; LINK folds it (/OPT:ICF) into ai_AlwaysTrue, 0x4a8c10,
   which is where the original's reference in ai_RegisterBaseActions points */
int ai_DummyHealthExec(AICHAR *p, AIARG *s1, AIARG *s2) { return 1; }

/* unlinked: the "Wohnsitz upgraden (Credits)" execute callback returns 0; LINK folds it (/OPT:ICF) into sv_ReturnZero, 0x52a040,
   which is where the original's reference in ai_RegisterBaseActions points */
int ai_UpgradeResidenceExec(AICHAR *p, AIARG *s1, AIARG *s2) { return 0; }

/* unlinked: the "Betrieb upgraden (Credits)" execute callback returns 0; LINK folds it (/OPT:ICF) into sv_ReturnZero, 0x52a040,
   which is where the original's reference in ai_RegisterBaseActions points */
int ai_UpgradeBusinessExec(AICHAR *p, AIARG *s1, AIARG *s2) { return 0; }

/* unlinked: the "Buergermeister upgrade" execute callback returns 0; LINK folds it (/OPT:ICF) into sv_ReturnZero, 0x52a040,
   which is where the original's reference in ai_RegisterBaseActions points */
int ai_MayorUpgradeExec(AICHAR *p, AIARG *s1, AIARG *s2) { return 0; }
