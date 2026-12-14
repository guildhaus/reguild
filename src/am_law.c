/* am_law: the functions 0x00490e00..0x00492fd0 of the original, split from am
   unit 0x00490e00..0x00492fd0, named by guess; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>
#include "am.h"
#include "am_law.h"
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

/* 0x490e00, the callback of law 0 (RECHTSPRECHUNG_HAERTE, the severity of jurisprudence): the office holder raises or lowers it from its title group, skill 4, moods 9..11 and its guilt */

int ai_DecideLawSeverity(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n, r;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 4);
  n = ord_GetRatingByte(4);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  r = gv_CulpritGuilt(p->netId);
  if (t == 0xb || t == 0xc)
    x += 6.0f;
  else if (t == 9 || t == 7)
    x += 2.0f;
  else
    x += 4.0f;
  x = r / x;
  gv_GetTableRecord(0, &d);
  if (x > 1.0f) {
    if (w > u && d.cur < 2) {
      *out = util_Random(2) + d.cur + 1;
      return 1;
    }
    if (x > 1.4f) {
      *out = 4;
      return 1;
    }
  } else if (u > v && d.cur > 2) {
    *out = d.cur - util_Random(3) - 1;
    return 1;
  }
  return 0;
}
/* 0x490fc0, the callback of law record 1 (AIDEC.fn, office 0x18 no 2, a boolean law): raises it when the office holder's skill, age and guilt say so, or the office 0x11 holder dislikes the character, and lowers it when that holder likes it */

int ai_DecideLaw1(AICHAR *p, int a, int *out) {
  AIDEC d;
  AICHAR *o;
  float f, x, u, v, w, g;
  int t, n, r;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 4);
  n = ord_GetRatingByte(4);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  r = gv_CulpritGuilt(p->netId);
  if (t == 0xb || t == 0xc)
    x += 7.0f;
  else if (t == 9 || t == 1 || t == 3 || t == 2)
    x += 3.0f;
  else
    x += 5.0f;
  n = 40 - p->age;
  x = r / (n * 0.1f + x);
  gv_GetTableRecord(1, &d);
  if (x > 1.0f && d.cur == 0) {
    if (x > 1.4f || w > u) {
      *out = 1;
      return 1;
    }
  } else if (x < 0.5f && d.cur == 1 && (v > u || p->officeKind == 0x11)) {
    *out = 0;
    return 1;
  } else {
    o = amt_GetOfficeHolder(0x11);
    if (o) {
      g = gm_Liking(o->id, p->id, 1);
      if (d.cur == 1) {
        if (g > 0.75f) {
          *out = 0;
          return 1;
        }
      } else if (d.cur == 0 && g < 0.25f) {
        *out = 1;
        return 1;
      }
    }
  }
  return 0;
}
/* 0x491200, the callback of law record 2 (AIDEC.fn, office 0x1a the bishop no 1, a three-state law: 0 faith 0, 1 faith 1, 2 tolerance): the bishop proposes its own faith when the state religion is the other one and it is loyal (loyalty >= 0.4), tolerance when it is not (below 0.4), and its own faith again from tolerance when it is loyal (above 0.8); otherwise it leaves the law */

int ai_DecideStateReligion(AICHAR *p, int a, int *out) {
  AIDEC d;

  gv_GetTableRecord(2, &d);
  if (p->faith == 0 && d.cur == 1) {
    if (p->loyalty < 0.4f)
      *out = 2;
    else
      *out = 0;
    return 1;
  }
  if (p->faith == 1 && d.cur == 0) {
    if (p->loyalty < 0.4f) {
      *out = 2;
      return 1;
    }
    *out = 1;
    return 1;
  }
  if (d.cur == 2 && p->loyalty > 0.8f) {
    *out = p->faith != 0;
    return 1;
  }
  return 0;
}
/* 0x4912e0, the callback of law record 3 (AIDEC.fn, office 0x12 no 1, a boolean law): the normalized skill 4 against the rating (x, 1.1 for the title group 7, 0.9 for 0xb / 0xc) raises the law (cur 0 -> 1) when it is below ai_FloatOne and mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when it is above and mood 10 outweighs mood 9; the tribute event accuses against it (gv_Accuse(3, 1, ...)) */

int ai_DecideLaw3(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 4);
  n = ord_GetRatingByte(4);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 7)
    x *= 1.1f;
  else if (t == 0xb || t == 0xc)
    x *= 0.9f;
  gv_GetTableRecord(3, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x491430, the callback of law record 4 (AIDEC.fn, office 0x16 no 1, a boolean law): the normalized skill 3 against the rating, always x 1.1, raises the law (cur 0 -> 1) when it is below ai_FloatOne and mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when it is above and mood 10 outweighs mood 9 */

int ai_DecideLaw4(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int n;

  gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 3);
  n = ord_GetRatingByte(3);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  x *= 1.1f;
  gv_GetTableRecord(4, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x491560, the callback of law record 5 (AIDEC.fn, office 0x0e no 1, a 0..4 law, the upkeep rate gm_CharacterUpkeep reads): the rate is (3 - the growth of need 3) x 5, at most 4, and at most 1 for the title groups 8 / 9 */

int ai_DecideUpkeepRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  int n, t;

  n = min((int)((3.0f - p->mood[3][0]) * 5.0f), 4);
  t = gm_TitleGroup(p->jobId);
  if ((t == 8 || t == 9) && n > 1)
    n = 1;
  gv_GetTableRecord(5, &d);
  if (n != d.cur) {
    *out = n;
    return 1;
  }
  return 0;
}
/* 0x4915f0, the callback of law record 6 (AIDEC.fn, office 0x0a no 1, a 0..4 law, the building cost factor gm_BuildingKindCost reads): (the growth of need 3 - 2) x 5, at most 4; every step below 4 makes a new building 10% more expensive */

int ai_DecideBuildingCost(AICHAR *p, int a, int *out) {
  AIDEC d;
  int n;

  n = min((int)((p->mood[3][0] - 2.0f) * 5.0f), 4);
  gv_GetTableRecord(6, &d);
  if (n != d.cur) {
    *out = n;
    return 1;
  }
  return 0;
}
/* 0x491650, the callback of law record 7 (AIDEC.fn, office 0x0b no 1, a 1..4 law, the ranking event's minimum wealth): (the growth of need 3 - 2) x 5, at most 4, at least 1; he_PostEvent67 scales the event 0x67 threshold by (5 - cur) x 0.1 + 0.7 */

int ai_DecideLaw7(AICHAR *p, int a, int *out) {
  AIDEC d;
  int n;

  gm_TitleGroup(p->jobId);
  n = min((int)((p->mood[3][0] - 2.0f) * 5.0f), 4);
  n = max(1, n);
  gv_GetTableRecord(7, &d);
  if (n != d.cur) {
    *out = n;
    return 1;
  }
  return 0;
}
/* 0x4916d0, the callback of law record 9 (AIDEC.fn, office 0x0f the mayor no 1, a rate 8 .. 0x12, the income tax gm_IncomeKind1 charges): from the 4th year the tax rate is 22 / 44 / 66% of the range above the minimum by the building capacity ratio, one lower unless the title group is 1 / 2 / 3 / 5 and a random 1 .. 3 higher when the seat's goods are below a quarter of the office pay; the rate moves by a random 1 .. 3 when the current value is more than 3 away */

int ai_DecideIncomeTaxRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  AIBLD *b;
  AIOBJ *o;
  float f;
  int t, n, m, k;

  t = gm_TitleGroup(p->jobId);
  if (ai_Time_rec.year >= 4) {
    gv_GetTableRecord(9, &d);
    f = ord_BuildingCapacityRatio();
    k = d.max - d.min;
    if (f < 0.33f)
      n = (int)(k * 0.22f + d.min);
    else if (f < 0.66)
      n = (int)(k * 0.44f + d.min);
    else
      n = (int)(k * 0.66f + d.min);
    if (t != 1 && t != 2 && t != 3 && t != 5)
      n--;
    b = gm_FirstBuilding(1);
    o = gm_Query(b->objList, 2, 6, 0, 0x115);
    m = gm_SumListAmounts(o->list, ai_OwnPlayer);
    if (m < (int)(amt_GetOwnedOfficePay() * 0.25f) * 3)
      n += util_Random(3) + 1;
    if (d.cur - 3 > n) {
      *out = d.cur - util_Random(3) - 1;
      *out = max(d.min, *out);
      return 1;
    }
    if (d.cur + 3 < n) {
      *out = util_Random(3) + d.cur + 1;
      *out = min(d.max, *out);
      return 1;
    }
  }
  return 0;
}
/* 0x491860, the callback of law record 10 (AIDEC.fn, office 0x0f the mayor no 2, a rate 6 .. 0x12, the wage tax of the title groups with a town object: gm_CharacterIncomes picks gm_IncomeKind2, record 10, over record 9 for them): from the 10th year and while a guild building (kind 0x17 .. 0x1a) exists, the rate is 22 / 44 / 66% of the range above the minimum by the building capacity ratio, one lower for the title groups 1 / 2 / 3 / 5 and a random 1 .. 3 higher when the seat's goods are below the office pay x 3; the rate moves by a random 1 .. 2 when the current value is more than 3 away */

int ai_DecideGuildTaxRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  AIBLD *b;
  AIOBJ *o;
  float f;
  int t, n, m, k;

  t = gm_TitleGroup(p->jobId);
  k = 0;
  if (ai_Time_rec.year >= 10) {
    if (gm_BuildQuery(1, 5, 0x17))
      k = 1;
    if (gm_BuildQuery(1, 5, 0x18))
      k++;
    if (gm_BuildQuery(1, 5, 0x19))
      k++;
    if (gm_BuildQuery(1, 5, 0x1a))
      k++;
    if (k) {
      gv_GetTableRecord(10, &d);
      f = ord_BuildingCapacityRatio();
      k = d.max - d.min;
      if (f < 0.33f)
        n = (int)(k * 0.22f + d.min);
      else if (f < 0.66)
        n = (int)(k * 0.44f + d.min);
      else
        n = (int)(k * 0.66f + d.min);
      if (t == 1 || t == 2 || t == 3 || t == 5)
        n--;
      b = gm_FirstBuilding(1);
      o = gm_Query(b->objList, 2, 6, 0, 0x115);
      m = gm_SumListAmounts(o->list, ai_OwnPlayer);
      if (m < amt_GetOwnedOfficePay() * 3)
        n += util_Random(3) + 1;
      if (d.cur - 3 > n) {
        *out = d.cur - util_Random(2) - 1;
        *out = max(d.min, *out);
        return 1;
      }
      if (d.cur + 3 < n) {
        *out = util_Random(2) + d.cur + 1;
        *out = min(d.max, *out);
        return 1;
      }
    }
  }
  return 0;
}
/* 0x491a40, the callback of law record 11 (AIDEC.fn, office 0x15, a church office: hst.c's BISCHOF token takes 0x15 / 0x1a, a rate 6 .. 0xa): the record's rate is the percent of a character's wage that gm_IncomeKind5 (f3gm.c 0x4fa3d0) takes and gives to all players; from the worth mood (mood 3, gm_UpdateWorthMood) the rate rises with the mood for the title group 7 and falls with it for the other groups, clamped between the record's min and max; it moves only when it is above (group 7) / below (the others) the current value */

int ai_DecideChurchTaxRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  int t, n, k;

  t = gm_TitleGroup(p->jobId);
  gv_GetTableRecord(11, &d);
  k = d.max - d.min;
  if (t == 7) {
    n = (int)((p->mood[3][0] - 2.0) * k + d.min);
    n = min(max(d.min, n), d.max);
    if (n > d.cur) {
      *out = n;
      return 1;
    }
  } else {
    n = (int)((3.0f - p->mood[3][0]) * k + d.min);
    n = min(max(d.min, n), d.max);
    if (n < d.cur) {
      *out = n;
      return 1;
    }
  }
  return 0;
}
/* 0x491b20, the callback of law record 12 (AIDEC.fn, office 0x0c, a rate 5 .. 0xb): the record's rate is the percent of a character's trade sum (v1a0 + v1a4) that gm_IncomeKind4 (f3gm.c 0x4fa2a0) takes; from the 4th year the rate is pushed down to min + 0 .. 2 when it is above a third of the range for the title group 8, and up to max - 0 .. 2 when it is below two thirds of the range for the other groups */

int ai_DecideTradeTaxRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  int t, k;

  t = gm_TitleGroup(p->jobId);
  if (ai_Time_rec.year >= 4) {
    gv_GetTableRecord(12, &d);
    k = d.max - d.min;
    if (t == 8) {
      if (d.cur > (int)(k * 0.33f + d.min)) {
        *out = util_Random(3) + d.min;
        return 1;
      }
    } else if (d.cur < (int)(k * 0.66f + d.min)) {
      *out = d.max - util_Random(3);
      return 1;
    }
  }
  return 0;
}
/* 0x491bf0, the callback of law record 13 (AIDEC.fn, office 0x0e no 2, a rate 0xa .. 0x19): the record's rate is the percent of an inheritance (AICHAR.v1a8, the worth of a taken-over character, gm_TakeOverCharacter) that gm_IncomeKind3 (f3gm.c 0x4fa160) takes; it scales the range above the minimum by the worth mood (3 - mood 3) and the deciding character's life (f01c / 700), clamped 0 .. 1, and moves only when it is more than 3 away from the current value */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_DecideTradeTaxRate and ai_DecideInheritanceTaxRate) are ours, the
   minimum that has the fitted key (48, 1): 7 stores through p, 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_am_law_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  gm_GoodBld[0] = a;
}
#endif
int ai_DecideInheritanceTaxRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  float x;
  int k, n;

  x = max(min((3.0f - p->mood[3][0]) * (p->f01c / 700.0f), 1.0f), 0.0f);
  gv_GetTableRecord(13, &d);
  k = d.max - d.min;
  n = (int)(k * x + d.min);
  if (abs(n - d.cur) > 3) {
    *out = n;
    return 1;
  }
  return 0;
}
/* 0x491cb0, the callback of law record 14 (AIDEC.fn, office 0x10 no 1, a rate 0xa .. 0x19): the record's current value is the bank's rate (ai_CalcMeisterBank, ai.c 0x4836a0, steers a bank's v65 toward the record's +0x18; ai_DecideTakeCredit takes cur - 2 into its offer rating); from the 4th year the rate is pushed up to max - 0 .. 5 when it is below 55% of the range for the title group 9, and down to min + 0 .. 5 when it is above 45% for the other groups */

int ai_DecideBankRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  int t, k;

  t = gm_TitleGroup(p->jobId);
  if (ai_Time_rec.year >= 4) {
    gv_GetTableRecord(14, &d);
    k = d.max - d.min;
    if (t == 9) {
      if (d.cur < (int)(k * 0.55f + d.min)) {
        *out = d.max - util_Random(6);
        return 1;
      }
    } else if (d.cur > (int)(k * 0.45f + d.min)) {
      *out = util_Random(6) + d.min;
      return 1;
    }
  }
  return 0;
}
/* 0x491d80, the callback of law record 15 (AIDEC.fn, office 0x19 no 1, a 0 .. 4 law): the record's cur indexes amt_Pay (1.1, 1.05, 1.0, 0.95, 0.9), the factor of an office's salary that amt_GetOwnedOfficePay (amt.c 0x4ea990) and gm_CharacterWages (f3gm.c) read; from the 4th year the target factor is 4 when the town's stock (the first building's 0x115 object) is below 3 x the office pay, 0 when it is above 12 x, and 3 / 2 / 1 between (3x / 6x / 8x); the factor moves one step towards it, and only when it is at least 2 away */

int ai_DecideOfficePayRate(AICHAR *p, int a, int *out) {
  AIDEC d;
  AIBLD *b;
  AIOBJ *o;
  int m, k, n;

  if (ai_Time_rec.year < 4)
    return 0;
  gv_GetTableRecord(15, &d);
  ord_BuildingCapacityRatio();
  b = gm_FirstBuilding(1);
  o = gm_Query(b->objList, 2, 6, 0, 0x115);
  m = gm_SumListAmounts(o->list, ai_OwnPlayer);
  k = amt_GetOwnedOfficePay();
  if (m < k * 3)
    n = 4;
  else if (m > k * 12)
    n = 0;
  else if (m > k * 8)
    n = 1;
  else if (m > k * 6)
    n = 2;
  else
    n = 3;
  if (abs(d.cur - n) < 2)
    return 0;
  if (n > d.cur)
    n = d.cur + 1;
  else if (n < d.cur)
    n = d.cur - 1;
  *out = max(min(n, d.max), d.min);
  return 1;
}
/* 0x491e80, the callback of law record 16 (AIDEC.fn, office 0x0d no 1, a boolean law): the fallback of 0x496b10 takes its cur != 0 to evaluate an action with the character's guilt (ai_EvalGuiltWeights, gv_CulpritGuilt) instead of the mood weights; the growth of needs 6 / 7 (the larger, times 1.2 for the title groups 0xb / 0xc, 0.8 for 7, else 1.1) against 0.5 turns it on when mood 9 outweighs mood 11, and off when mood 11 outweighs mood 9 */

int ai_DecideGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float x, u, w;
  int t;

  t = gm_TitleGroup(p->jobId);
  x = max(p->mood[6][0] - 2.0, p->mood[7][0] - 2.0);
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xb || t == 0xc)
    x *= 1.2f;
  else if (t == 7)
    x *= 0.8f;
  else
    x *= 1.1f;
  gv_GetTableRecord(16, &d);
  if (x < 0.5f && d.cur == 0) {
    if (u > w) {
      *out = 1;
      return 1;
    }
  } else if (x > 0.5 && d.cur == 1 && w > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x491fb0, the callback of law record 17 (AIDEC.fn, office 0x19 no 2, a boolean law): ai_EvalUsePerfume (0x49c0d0, the eval callback of the goods actions 0x1c .. 0x22) takes its cur != 0 to evaluate those actions with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the growth of need 10 - 2 (times 1.5 for the title groups 5 / 6, 0.9 for 7) against 0.5 turns it on when mood 9 outweighs mood 11, and off when mood 11 outweighs mood 9 */

int ai_DecideGoodsGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float x, u, w;
  int t;

  t = gm_TitleGroup(p->jobId);
  x = (float)(p->mood[10][0] - 2.0);
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 5 || t == 6)
    x *= 1.5f;
  else if (t == 7)
    x *= 0.9f;
  gv_GetTableRecord(17, &d);
  if (x < 0.5f && d.cur == 0) {
    if (u > w) {
      *out = 1;
      return 1;
    }
  } else if (x > 0.5 && d.cur == 1 && w > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x4920c0, the callback of law record 18 (AIDEC.fn, office 0x12 no 1, a boolean law): ai_EvalUseTrank (0x49c320, the eval callback of the goods actions 0x1c .. 0x22 of the potion action 0x23) takes its cur != 0 to evaluate those actions with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the growth of need 10 - 2 (times 1.5 for the title groups 5 / 6, 0.9 for 7) against 0.5 turns it on when mood 9 outweighs mood 11, and off when mood 11 outweighs mood 9 */

int ai_DecideTrankGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float x, u, w;
  int t;

  t = gm_TitleGroup(p->jobId);
  x = (float)(p->mood[10][0] - 2.0);
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 5 || t == 6)
    x *= 1.5f;
  else if (t == 7)
    x *= 0.9f;
  gv_GetTableRecord(18, &d);
  if (x < 0.5f && d.cur == 0) {
    if (u > w) {
      *out = 1;
      return 1;
    }
  } else if (x > 0.5 && d.cur == 1 && w > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x4921d0, the callback of law record 19 (AIDEC.fn, office 0x13 no 1, a boolean law): ai_EvalThreaten (0x49cdd0, the eval callback of action 0x27 "Drohen") takes its cur != 0 to evaluate that action with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the normalized skill 4 against its rating (always x0.8) against 1 turns it on when mood 9 outweighs mood 11, and off when mood 11 outweighs mood 9 */

int ai_DecideThreatenGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, w;
  int n;

  gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 4);
  n = ord_GetRatingByte(4);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  x *= 0.8f;
  gv_GetTableRecord(19, &d);
  if (x < 1.0f && d.cur == 0) {
    if (u > w) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && w > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x4922e0, the callback of law record 20 (AIDEC.fn, office 0x13 no 2, a boolean law): no reader of its cur is in the exe outside the table; the normalized skill 4 against its rating (always x0.8) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw20(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int n;

  gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 3);
  n = ord_GetRatingByte(3);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  x *= 1.1f;
  gv_GetTableRecord(20, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492410, the callback of law record 21 (AIDEC.fn, office 0x11 no 1, a boolean law): ai_EvalBeatUp (0x499b80, the eval callback of action 0x18 "Verpruegeln"; ai_DecideBeatUp also reads cur as the fight's value cur * 2 + 1) takes its cur != 0 to evaluate that action with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the normalized skill 3 against its rating (always x1.1) against 1 raises the law when mood 11 outweighs mood 9, and lowers it when mood 10 outweighs mood 9 */

int ai_DecideBeatUpGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int n;

  gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 3);
  n = ord_GetRatingByte(3);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  x *= 1.1f;
  gv_GetTableRecord(21, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492540, the callback of law record 22 (AIDEC.fn, office 0x14 no 1, a boolean law): ai_EvalBlackmail (0x49d600, the eval callback of action 0x2c "Erpressen") takes its cur != 0 to evaluate that action with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the normalized skill 4 against its rating (x1.1 for the title groups 0xb / 0xc, else x0.9) against 1 raises the law when mood 11 outweighs mood 9, and lowers it when mood 10 outweighs mood 9 */

int ai_DecideBlackmailGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 4);
  n = ord_GetRatingByte(4);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xb || t == 0xc)
    x *= 1.1f;
  else
    x *= 0.9f;
  gv_GetTableRecord(22, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492680, the callback of law record 23 (AIDEC.fn, office 0x17 no 1, a boolean law): no reader of its cur is in the exe outside the table; the normalized skill 2 against its rating (x1.3 for title group 0xb, else x0.9) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw23(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xb)
    x *= 1.3f;
  else
    x *= 0.9f;
  gv_GetTableRecord(23, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x4927c0, the callback of law record 24 (AIDEC.fn, office 0x16 no 2, a boolean law): ai_EvalSabotage (0x4995d0, the eval callback of action 0x17, sabotage; ai_DecideSabotage also reads cur for its 1-in-4 skip) takes its cur != 0 to evaluate that action with the character's guilt (ai_EvalGuiltWeights) instead of the mood weights; the normalized skill 2 against its rating (x1.1 for the title groups 0xb / 0xc, else x1) against 1 raises the law when mood 11 outweighs mood 9, and lowers it when mood 10 outweighs mood 9 */

int ai_DecideSabotageGuiltWeights(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xb || t == 0xc)
    x *= 1.1f;
  gv_GetTableRecord(24, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492900, the callback of law record 25 (AIDEC.fn, office 0x17 no 2, a boolean law): no reader of its cur is in the exe outside the table; the normalized skill 3 against its rating (x1.3 for title group 0xc, else x0.9) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw25(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 3);
  n = ord_GetRatingByte(3);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xc)
    x *= 1.3f;
  else
    x *= 0.9f;
  gv_GetTableRecord(25, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492a40, the callback of law record 26 (AIDEC.fn, office 0x14 no 2, a boolean law): no reader of its cur is in the exe outside the table; the normalized skill 2 against its rating (x1.3 for title group 0xb, else x0.9) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw26(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xb)
    x *= 1.3f;
  else
    x *= 0.9f;
  gv_GetTableRecord(26, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492b80, the callback of law record 8 (AIDEC.fn, office 0x1b no 1, a boolean law): no reader of its cur is in the exe outside the table; it needs a graveyard (the building types 0x4b..0x4d) and then decides for a player character (kind 5) by whether it owns one (own with cur 1 -> 0, otherwise with cur 0 -> 1), else by the normalized skill 2 against its rating (x1.2 for kind 3, else x0.8) against 1: mood 11 over mood 9 raises the law, mood 10 over mood 9 lowers it */

int ai_DecideLaw8(AICHAR *p, int a, int *out) {
  AIDEC d;
  AIBLD *b;
  float f, x, u, v, w;
  int n, i, found, own;

  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  found = 0;
  own = 0;
  b = ai_lpBuildings;
  for (i = 0; i < 256; i++, b++) {
    if (b->type == 0x4b || b->type == 0x4c || b->type == 0x4d) {
      found++;
      if (p->kind != 5)
        break;
      if (b->owner == p->id) {
        own = 1;
        break;
      }
    }
  }
  if (!found)
    return 0;
  gv_GetTableRecord(8, &d);
  if (p->kind == 5) {
    if (own) {
      if (d.cur == 1) {
        *out = 0;
        return 1;
      }
    } else if (d.cur == 0) {
      *out = 1;
      return 1;
    }
    return 0;
  }
  if (p->kind == 3)
    x *= 1.2f;
  else
    x *= 0.8f;
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492d50, the callback of law record 27 (AIDEC.fn, office 0x1a no 2, a boolean law): the graveyard's work (he_AllocDecay) and raise-dead (gv_OrderRaiseDead) accuse against it (gv_Accuse(0x1b, ...)); the normalized skill 2 against its rating (x1.4 for the title group 0xd, else x0.9) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw27(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xd)
    x *= 1.4f;
  else
    x *= 0.9f;
  gv_GetTableRecord(27, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
/* 0x492e90, the callback of law record 28 (AIDEC.fn, office 0x1b no 2, a boolean law): the event 0x9d, the disease of a figure (he_AllocGypsyApproach), accuses against it (gv_Accuse(0x1c, ...)); the normalized skill 2 against its rating (x1.4 for the title group 0xe, else x0.9) against 1 raises the law (cur 0 -> 1) when mood 11 outweighs mood 9, and lowers it (cur 1 -> 0) when mood 10 outweighs mood 9 */

int ai_DecideLaw28(AICHAR *p, int a, int *out) {
  AIDEC d;
  float f, x, u, v, w;
  int t, n;

  t = gm_TitleGroup(p->jobId);
  f = gm_GetSkill(p, 2);
  n = ord_GetRatingByte(2);
  x = (f - (n + 1.0f) / 252.0f) / 42.0f;
  u = (p->mood[9][0] - 2.0) * p->mood[9][2];
  v = (p->mood[10][0] - 2.0) * p->mood[10][2];
  w = (p->mood[11][0] - 2.0) * p->mood[11][2];
  if (t == 0xe)
    x *= 1.4f;
  else
    x *= 0.9f;
  gv_GetTableRecord(28, &d);
  if (x < 1.0f && d.cur == 0) {
    if (w > u) {
      *out = 1;
      return 1;
    }
  } else if (x > 1.0 && d.cur == 1 && v > u) {
    *out = 0;
    return 1;
  }
  return 0;
}
