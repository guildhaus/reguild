/* ord.c -- original file name unknown (ord is a guess). Order handlers of the characters (the table 0x611768:
   one handler per order, 0x4f4e20 .. 0x4f8140), the dispatcher 0x4f81c0, the privilege dialog 0x4f8200 and the
   grid statistics that follow (0x4f82a0 .. 0x4f8890; from ord_GetKindRecord on the functions are f3gm's). Split from gv.c: the table sits right after gv's strings, and
   0x4f5d50 matches only when 0x4f2870 is not defined above it in the same file.
   Open: no ord.h yet; the unit's declarations and views live in gv.h, shared with gv.c.
   Open: gv.h's AIBLD duplicates ai.h's AIBLD.
   unit of rea 8cef7d5b (src/game/ord.c); boundaries in decl/text.dcl */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "di_input.h"
#include "data_views.h"
#include "d3_types.h"
#include "ahm.h"
#include "f3gm_types.h"
#include "ai.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "he.h"
#include "io_text.h"
#include "txt_views.h"
#include "sv.h"
#include "tr.h"
#include "lc.h"
#include "ch.h"
#include "d2.h"
#include "d3_sm.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

#define ORD_FLAG_BLOCKED                                                       \
  0x400000 /* the privilege flag that blocks the misappropriation order (0x4f6b40) */

/* the clock's hour as am.h / cm.h / amt.h declare it: a view of gv.h's ai_Time (0x770ae0 + 4), so it is not
   an object of its own in the data area */

/* the engine's generic unaligned block copy (D3_COPY in d3.h, which needs the DirectX headers): size and
   destination through temps, the source named directly in the asm (0x4f9190 copies the record 0x91b480) */
#define ORD_CAT(a, b) a##b
#define ORD_LABEL(name, n) ORD_CAT(name, n)
/* clang-format off */
#define ORD_COPY(dst, src, size) {                                  \
    int _cn = (size); void *_cd = (dst);                            \
    __asm mov edi, _cd                                              \
    __asm mov esi, src                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copy_tail, __LINE__)                    \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copy_tail, __LINE__): add ecx, ebx          \
    __asm rep movsb                                                 \
}
/* clang-format on */
/* both operands through temps (0x4f9220 copies the local record into the message out) */
/* clang-format off */
#define ORD_COPY3(dst, src, size) {                                 \
    int _cn = (size); void *_cs = (src); void *_cd = (dst);         \
    __asm mov edi, _cd                                              \
    __asm mov esi, _cs                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copy3_tail, __LINE__)                   \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copy3_tail, __LINE__): add ecx, ebx         \
    __asm rep movsb                                                 \
}
/* clang-format on */
/* both operands named directly in the asm (0x4f9710 copies the message into the record 0x91b480) */
/* clang-format off */
#define ORD_COPY_AT(dvar, svar, size) {                             \
    int _cn = (size);                                               \
    __asm mov edi, dvar                                             \
    __asm mov esi, svar                                             \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copyat_tail, __LINE__)                  \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copyat_tail, __LINE__): add ecx, ebx        \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* the statistics record views of 0x4f9020 (unit-private: gv.h's AICHAR is the shared character view) */
typedef struct ORDSAVE { /* the saved record of 0x4f9020 (15 words) */
  float col[4];          /* 0x00, ORDSTATS */
  int chars;             /* 0x10 */
  float rating;          /* 0x14 */
  float base;            /* 0x18 */
  int sumC, sumA;        /* 0x1c, 0x20 */
  float score;           /* 0x24 */
  float rate;            /* 0x28, ord_RatingRate */
  AITIME clock;          /* 0x2c, the clock stamp (ord_StatisticsClock) */
} ORDSAVE;
typedef struct ORDCHARKIND { /* the character record seen from its kind byte */
  unsigned char kind;        /* 0x00 (AICHAR + 0x02) */
  char pad01[5];
  unsigned char health; /* 0x06 (AICHAR + 0x08) */
  char pad07[4];
  unsigned char level; /* 0x0b (AICHAR + 0x0d) */
  char pad0c[0x72];
  unsigned char stats
      [5]; /* 0x7e (AICHAR + 0x80), the five skill bytes 0x4f9020 averages */
  char pad83[0x21c - 0x83];
} ORDCHARKIND;
#define ORD_CHARKINDS ((ORDCHARKIND *)((char *)ai_Chars + 2))
ORDSTATROUND ord_StatisticsHistory
    [16];                 /* 0x91ab00, the statistics of the last 16 rounds */
ORDMSGREC ord_MessageRecord; /* 0x91b480, the record the messages carry */
ORDSTATS
ord_Statistics; /* 0x91b4c0, the last statistics (ord_UpdateStatistics) */
GMHEAD gm_OwnNameHeads
    [8]; /* 0x91ac40, the ring of the heads of characters with their own name (gm_CharNameRecord) */
AIGRID ai_Grid[8][8]; /* 0x91ae60 */
char ord_RatingBytes[16]; /* 0x91b460, 5 + 1 bytes (f3gm's ord_AdvanceRatingBase writes them) */
AITIME
ord_StatisticsClock; /* 0x91b470, the clock of the last rating step (ord_AdvanceRatingBase) */
GMCHARSTATS
gm_CharacterStatistics; /* 0x91b500, the character statistics (gm_CountCharacters fills them) */

/* 0x4f4e20, the order "apply for office" (table 0x611768 entry 0; c the character, m the message: m[0] the
   kind 1 = do / 3 = ask, the text at m + 5): only when c has no partner (partner = -1) or the partner record
   (0x505df0) is gone / not in use (health 0) or of kind 0xf; the ask runs the office application 0x5c6d00
   (its result | 2), the do of a player (kind 6) looks for the player's first office event (0x53e400 (1, 0,
   0x41)) and writes the text 0x1ce2 with the event's target id, else the text 0x1ce1, into m + 5; returns 1
   (not handled) or 2
   */

unsigned ord_ApplyForOffice(AICHAR *c, ORDMSG *m) {
  AIJOB *ev;
  AICHAR *ch;
  AICHAR *p;
  int r, found, ok;

  ok = 0;
  if (m->kind == 3 || m->kind == 1) {
    if (c->relatives[0] == -1 ||
        ((ch = gm_FindChar(c->relatives[0])) != 0 &&
         (ch->health == 0 || ch->kind == 0x0f)))
      ok = 1;
  }
  if (ok) {
    r = 2;
    if (m->kind == 3) {
      r = ai_CourtshipWindow(c, m);
      r |= 2;
    } else if (m->kind == 1 && c->kind == 6) {
      found = 0;
      ev = he_FindEvent(1, 0, 0x41);
      while (ev != 0) {
        /* @original a null test the loop condition already decides: it leaves no code, but its return
           inside the loop keeps the callee-saved pushes in the prologue (VC6 no longer wraps esi around
           the r = 2 block) and puts m in ebx / c in edi */
        if (ev == 0)
          return 1;
        if (ev->partner1 == ai_Chars[ai_PlayerId].netId) {
          p = gm_FindChar(ev->partner2);
          txt_Format(m->text, TXT_PA_WERBUNG_LISTE + 1, p->id);
          found = 1;
          break;
        }
        ev = he_NextEvent();
      }
      if (!found)
        txt_Format(m->text, (intptr_t)"%s", TXT_PA_WERBUNG_LISTE);
    }
    return r;
  }
  return 1;
}
/* 0x4f4f20, an order handler (c the character, m the message, kind 1 or 3): characters of level 3 or more: 4; a player (+2 = 6) with kind 3 gets the text 0x1d34 (level + 0x114, + 10 with +9) shown through 0x4f8200; kind 1 writes text 0x1d33 into m + 0x14; 1 for other kinds, else 2 */

int ord_LevelOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x100];
  int r, ok;

  if (m->kind != 3 && m->kind != 1)
    return 1;
  ok = 0;
  if (c->level < 3) {
    r = 2;
    if (m->kind == 3 && c->kind == 6) {
      txt_Format(buf, TXT_PP_WOHNSITZ_HAUS_HILFE,
                 (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                     c->level);
      ord_PrivilegeDialog(buf, 0, 0x657c7);
    } else
      ok = 1;
  } else
    r = 4;
  if (ok && m->kind == 1 && c->kind == 6) {
    /* @original an equal-arm compare of m with c: VC6 merges the two calls and drops the cmp / jcc after
       allocation, so it leaves no code, but its references of m in the crowded blocks lift m above r
       (c2trace --prio: m -5 against r 3 without it), so m takes esi and r edi as in the image */
    if ((void *)m != (void *)c)
      txt_Format(m->text, (intptr_t)"%s", TXT_PP_WOHNSITZ_HAUS_LISTE);
    else
      txt_Format(m->text, (intptr_t)"%s", TXT_PP_WOHNSITZ_HAUS_LISTE);
  }
  return r;
}
/* 0x4f4ff0, an order handler for a player (+2 = 6) or a kind 5 character; kind 3 of a player goes to ai_ChangeProfessionWindow (| 2), kind 1 of a player writes text 0x1d35 into m + 0x14; 1 when not handled, else 2 */

int ord_ChangeProfessionOrder(AICHAR *c, ORDMSG *m) {
  int r;

  r = 2;
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->kind != 6 && c->kind != 5)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    r = ai_ChangeProfessionWindow(c, m);
    r |= 2;
  } else if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_BERUF_WECHSELN_LISTE);
  return r;
}
/* 0x4f5070, the medicus order: a sick character (v024 below -20, the int read as a double, or v02c's
   bits above 0xf) that is not already waiting on the flag 0x40 opens the medicus privilege window (kind 3)
   or, for a player's do (kind 1, kind 6), gets the text 0x1d3a into m + 0x14; else 1 (not handled), 2 */

int ord_MedicusOrder(AICHAR *c, ORDMSG *m) {
  int k;

  k = m->kind;
  if ((k == 3 || k == 1) && (c->flags1c8 & 0x40) == 0 &&
      (c->v024 < -20.0 || (c->ailments & 0xfffffff0) != 0)) {
    if (k == 3)
      return ai_MedicusHandler(c, m);
    if (k == 1 && c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_MEDICUS_LISTE);
    return 2;
  }
  return 1;
}
/* 0x4f50f0, an order handler (c, m; kinds 1 / 3): characters with the byte +0x166 = 0xd are not handled; so are those that already own an order 0x2c (0x53e400 (1, 0, 0x2c) .. +0xac = c's id); kind 3 goes to ai_AccusationWindow, kind 1 of a player gets the text 0x1d44; else 2 */

int ord_AccusationOrder(AICHAR *c, ORDMSG *m) {
  AIJOB *o;

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind == 0xd)
    return 1;
  o = he_FindEvent(1, 0, 0x2c);
  if (o != 0) {
    do {
      if (o->offerWho[0] == c->netId)
        return 1;
      o = he_NextEvent();
    } while (o != 0);
  }
  if (m->kind == 3) {
    ai_AccusationWindow(c, m);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_ANKLAGE_ERHEBEN_LISTE);
  return 2;
}
/* 0x4f5190, an order handler (c, m; kinds 1 / 3): not for characters with the flag 0x100 of +0x1c8; kind 3 goes to 0x5c9550, kind 1 of a player writes the text 0x1d54; else 2 */

int ord_BlackmailBuildingOrder(AICHAR *c, ORDMSG *m) {
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1c8 & 0x100) != 0)
    return 1;
  if (m->kind == 3) {
    ai_BlackmailBuildingListener(c, m);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_ERPRESSUNG_LISTE);
  return 2;
}
/* 0x4f5200, an order handler (c the character, m the message, kind 1 or 3) for level 3 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d5f (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d5e into m + 0x14; else 2 */

int ord_Level3Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level > 3)
    return 4;
  if (c->level < 3)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_WOHNSITZ_BUERGERHAUS_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_WOHNSITZ_BUERGERHAUS_LISTE);
  return 2;
}
/* 0x4f52e0, an order handler (c, m; kinds 1 / 3): characters below level 3 (c[0xd]) are not handled; kind 3 goes to 0x5c9ff0, kind 1 of a player writes the text 0x1d60; else 2 */

int ord_IntimidateOrder(AICHAR *c, ORDMSG *m) {
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 3)
    return 1;
  if (m->kind == 3) {
    ai_IntimidateContact(c, m);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_FURCHT_EINFLOESSEN_LISTE);
  return 2;
}
/* 0x4f5350, an order handler (c, m; kinds 1 / 3): not for level below 3 or the flag 0x400 of +0x1c8; kind 3 goes to 0x5c9c50, kind 1 of a player writes the text 0x1d65; else 2 */

int ord_BlackmailContactOrder(AICHAR *c, ORDMSG *m) {
  if ((m->kind == 3 || m->kind == 1) && c->level >= 3 &&
      (c->flags1c8 & 0x400) == 0) {
    if (m->kind == 3) {
      ai_BlackmailContact(c, m);
      return 2;
    }
    if (m->kind == 1 && c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_BELEIDIGUNG_LISTE);
    return 2;
  }
  return 1;
}
/* 0x4f53c0, an order handler (c the character, m the message, kind 1 or 3) for level 4 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d85 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d84 into m + 0x14; else 2 */

int ord_Level4Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level > 4)
    return 4;
  if (c->level < 4)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_WOHNSITZ_VILLA_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_WOHNSITZ_VILLA_LISTE);
  return 2;
}
/* 0x4f54a0, an order handler (c the character, m the message, kind 1 or 3) for level 4 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d87 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d86 into m + 0x14; else 2 */

int ord_Level4Order2(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level > 4)
    return 4;
  if (c->level < 4)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_LEIBWAECHTER_1_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_LEIBWAECHTER_1_LISTE);
  return 2;
}
/* 0x4f5580, an order handler (c the character, m the message, kind 1 or 3) for levels 4 .. 5 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d89 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1d88 into m + 0x14; else 2 */

int ord_Level4To5Order(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level >= 6)
    return 4;
  if (c->level < 4)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_50_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_50_LISTE);
  return 2;
}
/* 0x4f5660, an order handler (c the character, m the message, kind 1 or 3) for level 5 and up (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d8b (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d8a into m + 0x14; else 2 */

int ord_Level5UpOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 5)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_WOHNSITZ_PALAZZO_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_WOHNSITZ_PALAZZO_LISTE);
  return 2;
}
/* 0x4f5730, an order handler (c the character, m the message, kind 1 or 3) for level 5 and up (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d8d (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d8c into m + 0x14; else 2 */

int ord_Level5UpOrder2(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 5)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_LEIBWAECHTER_2_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_LEIBWAECHTER_2_LISTE);
  return 2;
}
/* 0x4f5800, the divorce order handler (c the character, m the message, kind 1 or 3) for level 5 and up (c[0xd]):
   the character needs a partner (relatives[0], alive by gm_FindChar) and the character table a record in use
   (the scan stops at the first one; the office test in it never holds); kind 3 opens ai_DivorceDialog, kind 1 of a
   player (+2 = 6) writes the text 0x1d8e into m + 0x14; else 2; 1 when not allowed */

int ord_DivorceOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *ch = c;
  AICHAR *partner;
  int i;

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (ch->level < 5)
    return 1;
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].id != 0xffff &&
        (ai_Chars[i].officeKind != 0x12 || ai_Chars[i].officeKind <= 0x15))
      break;
  }
  if (ch->relatives[0] == -1)
    return 1;
  if (i >= 0x300)
    return 1;
  partner = gm_FindChar(ch->relatives[0]);
  if (partner == 0)
    return 1;
  if (partner->health == 0)
    return 1;
  if (m->kind == 3)
    return ai_DivorceDialog(c, m);
  if (m->kind == 1 && ch->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_SCHEIDUNG_LISTE);
  return 2;
}
/* 0x4f58e0, an order handler (c the character, m the message, kind 1 or 3) for level 6 and up (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d93 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1d92 into m + 0x14; else 2 */

int ord_Level6UpOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 6)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_100_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_ERHOEHTE_KREDITWUERDIGKEIT_100_LISTE);
  return 2;
}
/* 0x4f59b0, an order handler (c the character, m the message, kind 1 or 3) for level 6 and up (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1d95 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1d94 into m + 0x14; else 2 */

int ord_Level6UpOrder2(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 6)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_GERINGERE_WERBUNGSDAUER_50_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_GERINGERE_WERBUNGSDAUER_50_LISTE);
  return 2;
}
/* 0x4f5a80, the wage report order (table 0x611768 entry 17; c the character, m the message, kinds 1 / 3) for
   characters with a profession (job / job2, 0x166 / 0x169) or the privilege flags 0xe00 of +0x1cc: a player
   (+2 = 6) with kind 3 gets the title text 0x1d96 through "$Z%s$N", then one 0x1d97 line per profession and per
   wage record of gm_CharacterWages (0x4fa700; the profession text 0x253 + the job, 0x27b with textVariant set,
   the amount at +4 / +8 / +0xc), shown through ord_PrivilegeDialog (mode 1); kind 1 writes the text 0x1d96 into
   m + 5; else 2 */

int ord_WageReportOrder(AICHAR *c, ORDMSG *m) {
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind == 0 && c->secondOffice == 0 && (c->flags1cc & 0xe00) == 0)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    ORDWAGES o;
    char buf[0x400];
    int base;

    gm_CharacterWages(c->id, 0, &o);
    memset(buf, 0, sizeof buf);
    base = (c->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH);
    txt_Format(buf, (intptr_t)"$Z%s$N", TXT_PP_AMTSEINKOMMEN_LISTE);
    if (c->officeKind != 0)
      txt_Format(buf + strlen(buf), TXT_PP_AMTSEINKOMMEN_HILFE,
                 c->officeKind + base, o.amount);
    if (c->secondOffice != 0)
      txt_Format(buf + strlen(buf), TXT_PP_AMTSEINKOMMEN_HILFE,
                 c->secondOffice + base, o.amount2);
    if (o.kind != 0)
      txt_Format(buf + strlen(buf), TXT_PP_AMTSEINKOMMEN_HILFE, o.kind + base,
                 o.amount3);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
  } else if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_AMTSEINKOMMEN_LISTE);
  return 2;
}
/* 0x4f5c30, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4): clears the text at m + 0x14; kinds 3 / 1: only for characters with +0x166 != 0 (text 0x1d98 for a player), 9 when they have the flag 0x200 of +0x1c8, 1 with 0x200000, kind 3 runs 0x5ca560, result | 2; kinds 4 / 2: only when c has the flag 0x100 and the message's character m[0x87] has +0x166 != 0 and not 0x200000; kind 4 runs 0x5ca560, result | 0xa */

int ord_DismissOfficeOrder(AICHAR *c, ORDMSG *m) {
  int r;
  AICHAR *t;

  r = 0;
  m->text[0] = 0;
  if (m->kind == 3 || m->kind == 1) {
    if (c->officeKind == 0)
      return 1;
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_ABSETZUNG_BEANTRAGEN_LISTE);
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1c8 & 0x200000) != 0)
      return 1;
    if (m->kind == 3)
      r = ai_DismissOfficeAsk(c, m);
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if (t->officeKind == 0)
      return 1;
    if ((t->flags1c8 & 0x200000) != 0)
      return 1;
    if (m->kind == 4) {
      r = ai_DismissOfficeAsk(c, m);
    } else if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_ABSETZUNG_BEANTRAGEN_LISTE);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f5d50, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f5d50: the table record 1 of 0x4f2870 (the record's id byte goes to m[1] and, for a player, into the text at m + 0x14 through 0x4f2fe0), the flag 0x80000 of +0x1c8 of the character (and of m[0x87] for 2 / 4) blocks; kind 3 / 4 sets m[0x85] = 1 and runs the law window 0x5ca150; result | 2 (| 0xa for 4 / 2) */

int ord_LawOrder(AICHAR *c, ORDMSG *m) {
  AIDEC rec;
  int r;
  AICHAR *t;

  r = 0;
  if (m->kind == 3 || m->kind == 1) {
    if (c->officeKind == 0)
      return 1;
    if (gv_FindTableRecord(c, 1, &rec) == 0)
      return 1;
    if (c->kind == 6)
      gv_TableRecordText(m->text, rec.id);
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1c8 & 0x80000) != 0)
      return 1;
    m->law = rec.id;
    if (m->kind == 3) {
      m->answerFlag = 1;
      r = ai_LawPrivilegeWindow(c, m);
    }
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if (t->officeKind == 0)
      return 1;
    if ((t->flags1c8 & 0x80000) != 0)
      return 1;
    if (gv_FindTableRecord(t, 1, &rec) == 0)
      return 1;
    m->law = rec.id;
    if (m->kind == 4) {
      m->answerFlag = 1;
      r = ai_LawPrivilegeWindow(c, m);
    } else if (c->kind == 6)
      gv_TableRecordText(m->text, rec.id);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f5f00, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f5d50: the table record 2 of 0x4f2870 (the record's id byte goes to m[1] and, for a player, into the text at m + 0x14 through 0x4f2fe0), the flag 0x100000 of +0x1c8 of the character (and of m[0x87] for 2 / 4) blocks; kind 3 / 4 sets ORD_MSG(m)->answerFlag = 2 and runs 0x5ca150; result | 2 (| 0xa for 4 / 2) */

int ord_LawOrder2(AICHAR *c, ORDMSG *m) {
  AIDEC rec;
  int r;
  AICHAR *t;

  r = 0;
  if (m->kind == 3 || m->kind == 1) {
    if (c->officeKind == 0)
      return 1;
    if (gv_FindTableRecord(c, 2, &rec) == 0)
      return 1;
    if (c->kind == 6)
      gv_TableRecordText(m->text, rec.id);
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1c8 & 0x100000) != 0)
      return 1;
    m->law = rec.id;
    if (m->kind == 3) {
      m->answerFlag = 2;
      r = ai_LawPrivilegeWindow(c, m);
    }
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if (t->officeKind == 0)
      return 1;
    if ((t->flags1c8 & 0x100000) != 0)
      return 1;
    if (gv_FindTableRecord(t, 2, &rec) == 0)
      return 1;
    m->law = rec.id;
    if (m->kind == 4) {
      m->answerFlag = 2;
      r = ai_LawPrivilegeWindow(c, m);
    } else if (c->kind == 6)
      gv_TableRecordText(m->text, rec.id);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f60b0, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1da0 (0x25e, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1d9f into m + 0x14; else 2 */

int ord_Job11Order(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0xb)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(
        buf, TXT_PP_PACHTANTEIL_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 11 : TXT_AEMTER_MAENNLICH + 11));
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_PACHTANTEIL_LISTE);
  return 2;
}
/* 0x4f6180, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1da2 (0x253 + the job, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1da1 into m + 0x14; else 2 */

int ord_JobMultiOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0x1b && c->officeKind != 0xf && c->officeKind != 0x15 &&
      c->officeKind != 0xd)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_IMMUNITAET_HILFE,
               (c->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                   c->officeKind);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_IMMUNITAET_LISTE);
  return 2;
}
/* 0x4f6270, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1da4 (0x26f, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1da3 into m + 0x14; else 2 */

int ord_Job28Order(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->secondOffice != 0x1c)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(
        buf, TXT_PP_BILLIGES_NACHTNEBELTRAINING_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 28 : TXT_AEMTER_MAENNLICH + 28));
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_BILLIGES_NACHTNEBELTRAINING_LISTE);
  return 2;
}
/* 0x4f6340, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1da6 (0x270, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1da5 into m + 0x14; else 2 */

int ord_Job29Order(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->secondOffice != 0x1d)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(
        buf, TXT_PP_BILLIGES_KAMPFTRAINING_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 29 : TXT_AEMTER_MAENNLICH + 29));
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_BILLIGES_KAMPFTRAINING_LISTE);
  return 2;
}
/* 0x4f6410, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1da8 (0x275, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1da7 into m + 0x14; else 2 */

int ord_Job34Order(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->secondOffice != 0x22)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_BILLIGES_RHETORIKTRAINING_HILFE,
               (c->sex != 0 ? 0x29d : 0x275));
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_BILLIGES_RHETORIKTRAINING_LISTE);
  return 2;
}
/* 0x4f64e0, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1daa (0x253 + the job, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1da9 into m + 0x14; else 2 */

int ord_JobRangeOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x200];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->secondOffice < 0x1e || c->secondOffice > 0x21)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_BILLIGES_HANDWERKSKUNSTTRAINING_HILFE,
               (c->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                   c->secondOffice);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_BILLIGES_HANDWERKSKUNSTTRAINING_LISTE);
  return 2;
}
/* 0x4f65c0, an order handler (c, m; kinds 1 / 3) for the characters of one kind of job (+0x166 / +0x169 tested at the top; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dac (0x253 + the job, + 0x28 with +9) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1dab into m + 0x14; else 2 */

int ord_JobMultiOrder2(AICHAR *c, ORDMSG *m) {
  char buf[0x400];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0x14 && c->officeKind != 0x18 && c->officeKind != 0x19)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_BILLIGE_NIEDERTRACHT_HILFE,
               (c->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                   c->officeKind);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_BILLIGE_NIEDERTRACHT_LISTE);
  return 2;
}
/* 0x4f66b0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) for the jobs 0x16 / 0x19 / 0x12 (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): a player's text 0x1dad (m + 0x14), 9 with the flag 0x200, kind 3 / 4 run 0x5cacd0, 0xa for 4 / 2, else 2 */

int ord_BewitchOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_BECIRCEN_LISTE);
    j = c->officeKind;
    if (j != 0x16 && j != 0x19 && j != 0x12)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_BewitchOrder(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x16 && j != 0x19 && j != 0x12)
      return 1;
    if (m->kind == 4) {
      ai_BewitchOrder(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_BECIRCEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f67c0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the jobs 0x13 / 0x14 / 0x18 / 0x1a, runs 0x5cae00, text 0x1db6 */

int ord_CounterEspionageOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_GEGENSPIONAGE_LISTE);
    j = c->officeKind;
    if (j != 0x13 && j != 0x14 && j != 0x18 && j != 0x1a)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_CounterEspionage(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x13 && j != 0x14 && j != 0x18 && j != 0x1a)
      return 1;
    if (m->kind == 4) {
      ai_CounterEspionage(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_GEGENSPIONAGE_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f68d0, an order handler (c, m; kinds 1 / 3) for one job (+0x166; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dbc ((c[9] != 0 ? 0x28c : 0x264)) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1dbb into m + 0x14; else 2 */

int ord_Job17Order(AICHAR *c, ORDMSG *m) {
  char buf[0x400];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0x11)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(
        buf, TXT_PP_UNIQUE_FOLTER_VORTAEUSCHEN_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 17 : TXT_AEMTER_MAENNLICH + 17));
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_UNIQUE_FOLTER_VORTAEUSCHEN_LISTE);
  return 2;
}
/* 0x4f69a0, an order handler (c, m; kinds 1 / 3) for one job (+0x166; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dbe ((c[9] != 0 ? 0x28c : 0x264)) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1dbd into m + 0x14; else 2 */

int ord_Job17Order2(AICHAR *c, ORDMSG *m) {
  char buf[0x400];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0x11)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(
        buf, TXT_PP_UNIQUE_VORZEITIGE_ENTLASSUNG_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 17 : TXT_AEMTER_MAENNLICH + 17));
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_UNIQUE_VORZEITIGE_ENTLASSUNG_LISTE);
  return 2;
}
/* 0x4f6a70, an order handler (c, m; kinds 1 / 3) for one job (+0x166; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dc0 (c->id) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1dbf into m + 0x14; else 2 */

int ord_JobMultiOrder4(AICHAR *c, ORDMSG *m) {
  char buf[0x400];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0xe && c->officeKind != 0xa)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_UNIQUE_2_BILLIGES_BAUEN_HILFE, c->id);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_UNIQUE_2_BILLIGES_BAUEN_LISTE);
  return 2;
}
/* 0x4f6b40, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) for the job 0xe, text 0x1dc1, blocked by the flag 0x400000 of +0x1c8, runs 0x5ca860, result | 2 (| 0xa) */

int ord_MisappropriationOrder(AICHAR *c, ORDMSG *m) {
  int r;
  AICHAR *t;

  r = 0;
  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_UNTERSCHLAGUNG_LISTE);
    if (c->officeKind != 0xe)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1c8 & ORD_FLAG_BLOCKED) != 0)
      return 1;
    if (m->kind == 3)
      r = ai_MisappropriationWindow(c, m);
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if (t->officeKind != 0xe)
      return 1;
    if ((t->flags1c8 & ORD_FLAG_BLOCKED) != 0)
      return 1;
    if (m->kind == 4) {
      r = ai_MisappropriationWindow(c, m);
    } else if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_UNTERSCHLAGUNG_LISTE);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f6c60, an order handler (c, m; kinds 1 / 3) for one job (+0x166; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dc5 (c->id) shown through 0x4f8200 (mode 2); kind 1 writes text 0x1dc4 into m + 0x14; else 2 */

int ord_Job10Order(AICHAR *c, ORDMSG *m) {
  char buf[0x800];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0xa)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_UNIQUE_STAEDTISCHER_BAU_1_HILFE, c->id);
    ord_PrivilegeDialog(buf, 2, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_UNIQUE_STAEDTISCHER_BAU_1_LISTE);
  return 2;
}
/* 0x4f6d30, an order handler (c, m; kinds 1 / 3) for one job (+0x166; others: 1): a player (+2 = 6) with kind 3 gets the text 0x1dc7 (c->id) shown through 0x4f8200 (mode 2); kind 1 writes text 0x1dc6 into m + 0x14; else 2 */

int ord_Job15Order(AICHAR *c, ORDMSG *m) {
  char buf[0x800];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0xf)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_UNIQUE_STAEDTISCHER_BAU_2_HILFE, c->id);
    ord_PrivilegeDialog(buf, 2, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_UNIQUE_STAEDTISCHER_BAU_2_LISTE);
  return 2;
}
/* 0x4f6e00, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0xf, 0x15, 0x1b (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs 0x5cb250, a player's text 0x1dc8 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_SeatSwapOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_LISTE);
    j = c->officeKind;
    if (j != 0xf && j != 0x15 && j != 0x1b)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_SeatSwapWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0xf && j != 0x15 && j != 0x1b)
      return 1;
    if (m->kind == 4) {
      ai_SeatSwapWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_SESSEL_VERTAUSCHEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f6f10, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x18 (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs 0x5cb4f0, a player's text 0x1dce (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_HatredOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_HASS_ERZEUGEN_LISTE);
    j = c->officeKind;
    if (j != 0x18)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_HatredWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x18)
      return 1;
    if (m->kind == 4) {
      ai_HatredWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_HASS_ERZEUGEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f7000, an order handler (c, m; kinds 1 / 3) for the jobs 0x17 / 0x13 (+0x166): a player (+2 = 6) with kind 3 gets the text 0x1dd5 (0x253 + the job, + 0x28 with +9) shown through 0x4f8200 (mode 1); kind 1 writes text 0x1dd4 into m + 0x14; else 2 */

int ord_JobMultiOrder3(AICHAR *c, ORDMSG *m) {
  char buf[0x400];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->officeKind != 0x17 && c->officeKind != 0x13)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    memset(buf, 0, sizeof buf);
    txt_Format(buf, TXT_PP_UNIQUE_SPITZELMEISTER_HILFE,
               (c->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                   c->officeKind);
    ord_PrivilegeDialog(buf, 1, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_UNIQUE_SPITZELMEISTER_LISTE);
  return 2;
}
/* 0x4f70f0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x17, 0x13, 0x14, 0xd (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs 0x5cba90, a player's text 0x1dd6 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_HearingOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_VERHOER_LISTE);
    j = c->officeKind;
    if (j != 0x17 && j != 0x13 && j != 0x14 && j != 0xd)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_HearingWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x17 && j != 0x13 && j != 0x14 && j != 0xd)
      return 1;
    if (m->kind == 4) {
      ai_HearingWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_VERHOER_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f7200, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x16, 0x19 (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs 0x5cbe00, a player's text 0x1ddb (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_ExpelWorkerOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_LISTE);
    j = c->officeKind;
    if (j != 0x16 && j != 0x19)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_ExpelWorkerWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x16 && j != 0x19)
      return 1;
    if (m->kind == 4) {
      ai_ExpelWorkerWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_ARBEITER_AUSWEISEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f7300, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x15, 0x1a (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs ai_ConvertWindow, a player's text 0x1de0 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_ConvertOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_BEKEHREN_LISTE);
    j = c->officeKind;
    if (j != 0x15 && j != 0x1a)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_ConvertWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x15 && j != 0x1a)
      return 1;
    if (m->kind == 4) {
      ai_ConvertWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_BEKEHREN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f7400, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x1b (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs ai_PeaceWindow, a player's text 0x1de3 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_PeaceOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_FRIEDEN_STIFTEN_LISTE);
    j = c->officeKind;
    if (j != 0x1b)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_PeaceWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x1b)
      return 1;
    if (m->kind == 4) {
      ai_PeaceWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_FRIEDEN_STIFTEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f74f0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x18 (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs ai_PenanceWindow, a player's text 0x1de9 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_PenanceOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_ABBITTE_LEISTEN_LISTE);
    j = c->officeKind;
    if (j != 0x18)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_PenanceWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x18)
      return 1;
    if (m->kind == 4) {
      ai_PenanceWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_ABBITTE_LEISTEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f75e0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x12, 0x16 (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs 0x5ce1a0, a player's text 0x1dec (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_SpyTargetFlagOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_INQUISITOR_BESTELLEN_LISTE);
    j = c->officeKind;
    if (j != 0x12 && j != 0x16)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_FaithAccusationWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x12 && j != 0x16)
      return 1;
    if (m->kind == 4) {
      ai_FaithAccusationWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s",
                 TXT_PA_UNIQUE_INQUISITOR_BESTELLEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f76e0, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4) like 0x4f66b0 for the job(s) 0x1a (+0x166 of c; of m[0x87] for 2 / 4, where c needs the flag 0x100 of +0x1c8): runs ai_MiracleWindow, a player's text 0x1df5 (m + 0x14), 9 with the flag 0x200, 0xa for 4 / 2, else 2 */

int ord_MiracleOrder(AICHAR *c, ORDMSG *m) {
  AICHAR *t;
  unsigned char j;

  if (m->kind == 3 || m->kind == 1) {
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_WUNDER_WIRKEN_LISTE);
    j = c->officeKind;
    if (j != 0x1a)
      return 1;
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if (m->kind == 3)
      ai_MiracleWindow(c, m);
    return 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    j = t->officeKind;
    if (j != 0x1a)
      return 1;
    if (m->kind == 4) {
      ai_MiracleWindow(c, m);
      return 0xa;
    }
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_UNIQUE_WUNDER_WIRKEN_LISTE);
    return 0xa;
  }
  return 1;
}
/* 0x4f77d0, an order handler (c, m; kind 1 or 3) for level 7 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1e02 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e01 into m + 0x14; else 2 */

int ord_Level7Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level > 7)
    return 4;
  if (c->level < 7)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_BILLIGE_RESTAURATION_HERZOG_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_BILLIGE_RESTAURATION_HERZOG_LISTE);
  return 2;
}
/* 0x4f78b0, an order handler (c, m; kind 1 or 3) for level 8 (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1e04 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e03 into m + 0x14; else 2 */

int ord_Level8Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level > 8)
    return 4;
  if (c->level < 8)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_BILLIGE_RESTAURATION_FUERST_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_BILLIGE_RESTAURATION_FUERST_LISTE);
  return 2;
}
/* 0x4f7990, an order handler (c, m; kind 1 or 3) for level 9 and up (c[0xd]; above: 4, below: 1); a player (+2 = 6) with kind 3 gets the text 0x1e06 (level + 0x114, + 10 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e05 into m + 0x14; else 2 */

int ord_Level9UpOrder(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if (c->level < 9)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_BILLIGE_RESTAURATION_REICHSFUERST_HILFE,
               (c->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   c->level);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s",
               TXT_PP_BILLIGE_RESTAURATION_REICHSFUERST_LISTE);
  return 2;
}
/* 0x4f7a60, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4): clears the text at m + 0x14; characters need the flag 0x800 of +0x1cc (and m[0x87] for 2 / 4), 0x80000 of +0x1cc blocks; text 0x1e07 for a player, 9 with the flag 0x200 of +0x1c8, kind 3 / 4 run 0x5ce610, result | 2 (| 0xa for 4 / 2) */

int ord_InterrogationOrder(AICHAR *c, ORDMSG *m) {
  int r;
  AICHAR *t;

  r = 0;
  m->text[0] = 0;
  if (m->kind == 3 || m->kind == 1) {
    if ((c->flags1cc & 0x800) == 0)
      return 1;
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_EINFLUSS_ERZEUGEN_LISTE);
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1cc & 0x80000) != 0)
      return 1;
    if (m->kind == 3)
      r = ai_InterrogationWindow(c, m);
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if ((t->flags1cc & 0x800) == 0)
      return 1;
    if ((t->flags1cc & 0x80000) != 0)
      return 1;
    if (m->kind == 4) {
      r = ai_InterrogationWindow(c, m);
    } else if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_EINFLUSS_ERZEUGEN_LISTE);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f7b80, an order handler (c, m; kinds 1 / 3 and the answers 2 / 4): clears the text at m + 0x14; characters need the flag 0x800 of +0x1cc (and m[0x87] for 2 / 4), 0x40000 of +0x1cc blocks; text 0x1e0d for a player, 9 with the flag 0x200 of +0x1c8, kind 3 / 4 run 0x5ce950, result | 2 (| 0xa for 4 / 2) */

int ord_DismissalOrder(AICHAR *c, ORDMSG *m) {
  int r;
  AICHAR *t;

  r = 0;
  m->text[0] = 0;
  if (m->kind == 3 || m->kind == 1) {
    if ((c->flags1cc & 0x800) == 0)
      return 1;
    if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_AMTSRAUSWURF_LISTE);
    if ((c->flags1c8 & 0x200) != 0)
      return 9;
    if ((c->flags1cc & 0x40000) != 0)
      return 1;
    if (m->kind == 3)
      r = ai_DismissalHandler(c, m);
    return r | 2;
  }
  if (m->kind == 4 || m->kind == 2) {
    if ((c->flags1c8 & 0x100) == 0 || (t = m->partner) == 0)
      return 1;
    if ((t->flags1cc & 0x800) == 0)
      return 1;
    if ((t->flags1cc & 0x40000) != 0)
      return 1;
    if (m->kind == 4) {
      r = ai_DismissalHandler(c, m);
    } else if (c->kind == 6)
      txt_Format(m->text, (intptr_t)"%s", TXT_PA_AMTSRAUSWURF_LISTE);
    return r | 0xa;
  }
  return 1;
}
/* 0x4f7ca0, an order handler (c, m; kinds 1 / 3) for characters with the flag 0x800 of +0x1cc: a player (+2 = 6) with kind 3 gets the text 0x1e12 (0x278, + 0x28 with +9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e11 into m + 0x14; else 2 */

int ord_Flag800Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1cc & 0x800) == 0)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(
        buf, TXT_PP_VERBILLIGTE_BESTECHUNG_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 37 : TXT_AEMTER_MAENNLICH + 37));
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_VERBILLIGTE_BESTECHUNG_LISTE);
  return 2;
}
/* 0x4f7d70, an order handler (c, m; kinds 1 / 3) for characters with the flag 0x800 of +0x1cc: a player (+2 = 6) with kind 3 gets the text 0x1e14 (0x278, + 0x28 with +9, extra argument 0x16b9) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e13 into m + 0x14; else 2 */

int ord_Flag800Order2(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1cc & 0x800) == 0)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(buf, TXT_PP_MEISTERSCHLEICHER_HILFE,
               (c->sex != 0 ? 0x2a0 : 0x278), 0x16b9);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_MEISTERSCHLEICHER_LISTE);
  return 2;
}
/* 0x4f7e40, an order handler (c, m; kinds 1 / 3): clears the text at m + 0x14; not for characters with the flag 0x100 of +0x1c8, they need 0x200 of +0x1cc; text 0x1e15 for a player, 9 with the flag 0x200, 1 with 0x40000 of +0x1c8; kind 3 runs 0x5cede0, result | 2 */

int ord_InterrogationOrder2(AICHAR *c, ORDMSG *m) {
  int r;

  r = 0;
  m->text[0] = 0;
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1c8 & 0x100) != 0)
    return 1;
  if ((c->flags1cc & 0x200) == 0)
    return 1;
  if (c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_STADTRAT_EINFLUSS_LISTE);
  if ((c->flags1c8 & 0x200) != 0)
    return 9;
  if ((c->flags1c8 & 0x40000) != 0)
    return 1;
  if (m->kind == 3)
    r = ai_InterrogationWindow1(c, m);
  return r | 2;
}
/* 0x4f7ef0, an order handler (c, m; kinds 1 / 3) for characters with the flag 0x200 of +0x1cc: a player (+2 = 6) with kind 3 gets the text 0x1e1b (0x276, + 0x28 with +9, extra argument 0x16ba) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e1a into m + 0x14; else 2 */

int ord_Flag200Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1cc & 0x200) == 0)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(
        buf, TXT_PP_HEERFUEHRER_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 35 : TXT_AEMTER_MAENNLICH + 35),
        0x16ba);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_HEERFUEHRER_LISTE);
  return 2;
}
/* 0x4f7fc0, an order handler (c, m; kinds 1 / 3): clears the text at m + 0x14; not for characters with the flag 0x100 of +0x1c8, they need 0x400 of +0x1cc; text 0x1e1c for a player, 9 with the flag 0x200, 1 with 0x40000 of +0x1c8; kind 3 runs 0x5cf020, result | 2 */

int ord_InterrogationOrder3(AICHAR *c, ORDMSG *m) {
  int r;

  r = 0;
  m->text[0] = 0;
  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1c8 & 0x100) != 0)
    return 1;
  if ((c->flags1cc & 0x400) == 0)
    return 1;
  if (c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PA_KIRCHE_EINFLUSS_LISTE);
  if ((c->flags1c8 & 0x200) != 0)
    return 9;
  if ((c->flags1c8 & 0x40000) != 0)
    return 1;
  if (m->kind == 3)
    r = ai_InterrogationWindow2(c, m);
  return r | 2;
}
/* 0x4f8070, an order handler (c, m; kinds 1 / 3) for characters with the flag 0x400 of +0x1cc: a player (+2 = 6) with kind 3 gets the text 0x1e22 (0x277, + 0x28 with +9, extra argument 0x16bb) shown through 0x4f8200 (mode 0); kind 1 writes text 0x1e21 into m + 0x14; else 2 */

int ord_Flag400Order(AICHAR *c, ORDMSG *m) {
  char buf[0x100];

  if (m->kind != 3 && m->kind != 1)
    return 1;
  if ((c->flags1cc & 0x400) == 0)
    return 1;
  if (m->kind == 3 && c->kind == 6) {
    txt_Format(
        buf, TXT_PP_MEISTERREDNER_HILFE,
        (c->sex != 0 ? TXT_AEMTER_WEIBLICH + 36 : TXT_AEMTER_MAENNLICH + 36),
        0x16bb);
    ord_PrivilegeDialog(buf, 0, 0x657c7);
    return 2;
  }
  if (m->kind == 1 && c->kind == 6)
    txt_Format(m->text, (intptr_t)"%s", TXT_PP_MEISTERREDNER_LISTE);
  return 2;
}
/* 0x4f8140, an order handler (c, m; kinds 1 / 3) for the jobs 1 .. 0x1b (+0x166): kind 3 of a player runs 0x5ce7f0, kind 1 writes the text 0x1e23 (m + 0x14); else 2 (1 for other jobs and kinds) */

int ord_DismissWorkerOrder(AICHAR *c, ORDMSG *m) {
  unsigned char j;
  int r = 2;

  if (m->kind == 3 || m->kind == 1) {
    j = c->officeKind;
    if (j != 0 && j <= 0x1b) {
      if (m->kind == 3 && c->kind == 6)
        return ai_WorkerDismissalWindow(c, m);
      if (m->kind == 1 && c->kind == 6) {
        txt_Format(m->text, (intptr_t)"%s", TXT_PA_AMT_NIEDERLEGEN_LISTE);
        return 2;
      }
    } else
      r = 1;
  } else
    r = 1;
  return r;
}
unsigned short
    ord_OrderTexts[0x3a] =
        {
            0x1ce1, 0x1d33, 0x1d3a, 0x1d44, 0x1d50, 0x1d5e, 0x1d35, 0x1d60,
            0x1d65, 0x1d84, 0x1d86, 0x1d88, 0x1d8a, 0x1d8c, 0x1d8e, 0x1d92,
            0x1d94, 0x1d96, 0x1d98, 0x1d9d, 0x1d9e, 0x1d9f, 0x1da1, 0x1da3,
            0x1da5, 0x1da7, 0x1da9, 0x1dab, 0x1dad, 0x1db6, 0x1dbb, 0x1dbd,
            0x1dbf, 0x1dc1, 0x1dc4, 0x1dc6, 0x1dc8, 0x1dce, 0x1dd4, 0x1dd6,
            0x1ddb, 0x1de0, 0x1de3, 0x1de9, 0x1dec, 0x1df5, 0x1e01, 0x1e03,
            0x1e05, 0x1e07, 0x1e0d, 0x1e11, 0x1e13, 0x1e15, 0x1e1a, 0x1e1c,
            0x1e21, 0x1e23}; /* 0x6116f0, the text of each order number, parallel to ord_OrderHandlers (the first handler writes 0x1ce1, the last 0x1e23); no surviving instruction reads it (its reader was removed by /OPT:REF) */
int (*ord_OrderHandlers[0x3a])(AICHAR *c, ORDMSG *m) = {
    ord_ApplyForOffice,
    ord_LevelOrder,
    ord_MedicusOrder,
    ord_AccusationOrder,
    ord_BlackmailBuildingOrder,
    ord_Level3Order,
    ord_ChangeProfessionOrder,
    ord_IntimidateOrder,
    ord_BlackmailContactOrder,
    ord_Level4Order,
    ord_Level4Order2,
    ord_Level4To5Order,
    ord_Level5UpOrder,
    ord_Level5UpOrder2,
    ord_DivorceOrder,
    ord_Level6UpOrder,
    ord_Level6UpOrder2,
    ord_WageReportOrder,
    ord_DismissOfficeOrder,
    ord_LawOrder,
    ord_LawOrder2,
    ord_Job11Order,
    ord_JobMultiOrder,
    ord_Job28Order,
    ord_Job29Order,
    ord_Job34Order,
    ord_JobRangeOrder,
    ord_JobMultiOrder2,
    ord_BewitchOrder,
    ord_CounterEspionageOrder,
    ord_Job17Order,
    ord_Job17Order2,
    ord_JobMultiOrder4,
    ord_MisappropriationOrder,
    ord_Job10Order,
    ord_Job15Order,
    ord_SeatSwapOrder,
    ord_HatredOrder,
    ord_JobMultiOrder3,
    ord_HearingOrder,
    ord_ExpelWorkerOrder,
    ord_ConvertOrder,
    ord_PeaceOrder,
    ord_PenanceOrder,
    ord_SpyTargetFlagOrder,
    ord_MiracleOrder,
    ord_Level7Order,
    ord_Level8Order,
    ord_Level9UpOrder,
    ord_InterrogationOrder,
    ord_DismissalOrder,
    ord_Flag800Order,
    ord_Flag800Order2,
    ord_InterrogationOrder2,
    ord_Flag200Order,
    ord_InterrogationOrder3,
    ord_Flag400Order,
    ord_DismissWorkerOrder}; /* 0x611768, the order handler of each order number (ord.c's .data block: the table, then its strings 0x611850..) */
/* 0x4f81c0, the order dispatcher: the handler number id (below 0x3a, else 0x40) of the table 0x611768 (0x4f4e20 .. 0x4f8140, one per order) runs on the character c (0x40 without one, 1 for a character whose kind +2 is 10 or more) and the message m */

int ord_DispatchOrder(int id, AICHAR *c, ORDMSG *m) {
  if (id >= 0x3a)
    return 0x40;
  if (c == 0)
    return 0x40;
  if (c->kind >= 10)
    return 1;
  return ord_OrderHandlers[id](c, m);
}
/* 0x4f8200, a privilege dialog: loads the form privillegien\\prv_small (mode 0), prv_big (1) or prv_very_big, shows the text, then waits through 0x5309a0 (this function as its callback, arg its argument), setting the flag 0x6f22a0 while the redraw flag 0x14673a0 is set; closes the form */

int ord_PrivilegeDialog(char *text, int mode, int arg) {
  int v;

  if (mode == 0)
    v = d2_OpenForm(0, 0, "privillegien\\prv_small");
  else if (mode == 1)
    v = d2_OpenForm(0, 0, "privillegien\\prv_big");
  else
    v = d2_OpenForm(0, 0, "privillegien\\prv_very_big");
  d2_CentreViewWindows(v);
  d2_SetForm(v, 1);
  io_PrintText((intptr_t)text);
  d2_ClickedId = -1;
  while (sv_RunFrame(ord_PrivilegeDialog, arg) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  d2_CloseView(v);
}
/* 0x4f82a0, resets the statistics at the start of a game (the only caller is main_StartGame, 0x537e3f, after
   the graveyard clear): clears the message record 0x91b480 (0x24 bytes, then its first int = -1 = no event),
   the income history gm_IncomeHistory (0x154), the character statistics 0x91b500 (0x68), the 8 x 8 grid
   ai_Grid (0x600), the statistics history (0x140), the last statistics record (0x28) and the base rating
   ai_RatingBase. No result. */

void ord_ResetStatistics(void) {
  memset(&ord_MessageRecord, 0, 0x24);
  memset(gm_IncomeHistory, 0, sizeof(gm_IncomeHistory));
  memset(&gm_CharacterStatistics, 0, sizeof(gm_CharacterStatistics));
  memset(ai_Grid, 0, 0x600);
  memset(ord_StatisticsHistory, 0, 0x140);
  memset(&ord_Statistics, 0, 0x28);
  ord_MessageRecord.enabled = -1;
  ai_RatingBase = 0;
}
/* 0x4f8300, the 8 x 8 grid cell of a position: d3_GetHeightAt gives the cell on scene 0's height map (d3_Scenes[0].hmap) and x / y are divided by the map's cell count per side (D3SM.size, +0x20) over 8; 0 when the call fails. The height is unread: VC6 keeps h in y's dead parameter slot (the original passes &y as the float out) */

int ord_GetGridCell(struct D3VECTOR *p, int *x, int *y) {
  D3SM *hmap;
  int n;
  float h;

  hmap = d3_Scenes[0].hmap;
  n = hmap->size / 8;
  if (d3_GetHeightAt(hmap, p, x, y, &h) != 0) {
    *x = *x / n;
    *y = *y / n;
    return 1;
  }
  return 0;
}

#define ORD_CELLS                                                              \
  ((AIGRID *)ai_Grid) /* the grid as flat cells (row y, column x = y * 8 + x) */

/* 0x4f8360, fills the 8 x 8 grid ai_Grid (cells of 0x18 bytes: +4 the number of objects, +8 the average):
   counts the objects of kind 6 (0x501190 / 0x501030 iteration; +0x61 a pointer, its +0x4c the position through
   0x4f8300 -> x, y) per cell with the value 0x509b10 (o, o[0x5c]) stored in a local float table (stored, not summed:
   the last object of a cell wins, as the original), then cell +8 = value / count (0 for empty cells). No result.
   */
void ord_CountGridObjects(void) {
  float f[64];
  AIBLD *b;
  int y;
  int x;
  int i;
  int j;
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++) {
      f[i * 8 + j] = 0;
      ai_Grid[i][j].used = 0;
    }
  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (b->object != 0 && ord_GetGridCell(&b->object->pos, &x, &y) != 0) {
      f[y + x * 8] = (float)gm_EquipmentValue(b, b->level);
      ORD_CELLS[y + x * 8].used++;
    }
    b = gm_BuildNext();
  }
  for (i = 0; i < 8; i++) {
    for (j = 0; j < 8; j++) {
      if (ai_Grid[i][j].used != 0)
        ai_Grid[i][j].average = (int)(f[i * 8 + j] / ai_Grid[i][j].used);
      else
        ai_Grid[i][j].average = 0;
    }
  }
}

/* 0x4f8460, adds the guilt weight (+0x0c, AIDEC.guilt) of the decision record kind (gv_GetTableRecord) to the sums (+2, a short) of the cell of the 8 x 8 grid 0x91ae60 at the position of an object (gm_FindById gives the object of who; ord_GetGridCell the cell x, y of its +0x61 record's +0x4c), and to the +0 sums of its 3 x 3 neighbourhood, clamped to the grid; x, y start as random cells (util_Random(8)) for when ord_GetGridCell fails; the cell x, y go to *px / *py */

void ord_AddGridAmount(int who, unsigned char kind, int *px, int *py) {
  AIDEC rec;
  AIBLD *b;
  int x;
  int y;
  int xhi;
  int yhi;
  int xlo;
  int ylo;
  int i;
  int j;

  gv_GetTableRecord(kind, &rec);
  gm_FindById(&b, 0, 0, who);
  x = util_Random(8);
  y = util_Random(8);
  if (b != 0 && b->object != 0) {
    ord_GetGridCell(&b->object->pos, &x, &y);
    ORD_CELLS[y + x * 8].b += rec.guilt;
    xhi = x + 1 > 8 ? 8 : x + 1;
    yhi = y + 1 > 8 ? 8 : y + 1;
    xlo = x - 1 < 0 ? 0 : x - 1;
    for (i = xlo; i <= xhi; i++) {
      ylo = y - 1 < 0 ? 0 : y - 1;
      for (j = ylo; j <= yhi; j++)
        ORD_CELLS[j + i * 8].a += rec.guilt;
    }
    *px = x;
    *py = y;
  }
}
/* 0x4f8590, the counterpart of ord_AddGridAmount: subtracts the guilt weight (AIDEC.guilt) of the decision record kind from the cell of the object (+2) and its 3 x 3 neighbourhood (+0); no outputs */

void ord_SubGridAmount(int who, unsigned char kind) {
  AIDEC rec;
  AIBLD *b;
  int x;
  int y;
  int xhi;
  int yhi;
  int xlo;
  int ylo;
  int i;
  int j;

  gv_GetTableRecord(kind, &rec);
  gm_FindById(&b, 0, 0, who);
  x = util_Random(8);
  y = util_Random(8);
  if (b != 0 && b->object != 0) {
    ord_GetGridCell(&b->object->pos, &x, &y);
    ORD_CELLS[y + x * 8].b -= rec.guilt;
    xhi = x + 1 > 8 ? 8 : x + 1;
    yhi = y + 1 > 8 ? 8 : y + 1;
    xlo = x - 1 < 0 ? 0 : x - 1;
    for (i = xlo; i <= xhi; i++) {
      ylo = y - 1 < 0 ? 0 : y - 1;
      for (j = ylo; j <= yhi; j++)
        ORD_CELLS[j + i * 8].a -= rec.guilt;
    }
  }
}
/* 0x4f86a0, a random point inside the cell (x, y) of scene 0's height map (d3_Scenes[0].hmap; the map's cell count per side (D3SM.size, +0x20) over 8 is the span of the grid cell): d3sm_GetVertex (0x45f100) into *out; returns its found flag (the one caller, cm.c, ignores it) */

char ord_RandomCellPoint(int x, int y, D3VECTOR *out) {
  D3SM *hmap;
  int n;
  unsigned a;
  unsigned b;

  hmap = d3_Scenes[0].hmap;
  n = hmap->size / 8;
  a = util_Random(n) + n * x;
  b = util_Random(n) + n * y;
  return d3sm_GetVertex(hmap, a, b, out);
}
/* 0x4f8700, picks a random object id for the character c (-1 without one): the ids of its two buildings
   (bld / bld2, when their object is present) and, up to 0x20 times, of up to 3 random buildings (3 of 4
   chances each) of a random one of the 20 kinds of the table (4 x 5), through gm_BuildQuery(1, 5, kind),
until 16 are collected; then one of them at random */

int ord_RandomObjectId(AICHAR *c) {
  int kinds[20];
  int list[16];
  int n;
  int tries;
  int k;
  int idx;
  int kind;
  AIBLD *o;

  kinds[0] = 1;
  kinds[1] = 2;
  kinds[2] = 5;
  kinds[3] = 7;
  kinds[4] = 10;
  kinds[5] = 6;
  kinds[6] = 4;
  kinds[7] = 0x13;
  kinds[8] = 0x16;
  kinds[9] = 9;
  kinds[10] = 0xf;
  kinds[11] = 0x17;
  kinds[12] = 0x19;
  kinds[13] = 0x1a;
  kinds[14] = 0x18;
  kinds[15] = 8;
  kinds[16] = 0xe;
  kinds[17] = 0x12;
  kinds[18] = 0x14;
  kinds[19] = 0x15;
  if (c == 0)
    return -1;
  n = 0;
  tries = 0x20;
  if (c->bld != 0 && c->bld->object != 0) {
    list[0] = c->bld->id;
    n = 1;
  }
  if (c->bld2 != 0 && c->bld2->object != 0) {
    list[n] = c->bld2->id;
    n++;
  }
  while (n < 16 && tries != 0) {
    tries--;
    idx = util_Random(4) * 5 + util_Random(5);
    kind = kinds[idx];
    k = 0;
    o = gm_BuildQuery(1, 5, kind);
    while (o != 0 && k < 3) {
      if (n >= 16)
        break;
      if (util_Random(4) < 3) {
        list[n] = o->id;
        n++;
        k++;
      }
      o = gm_BuildNext();
    }
  }
  return list[util_Random(n)];
}

/* dcp unit split: the declarations that moved to f3gm (copies: drop what ord does not use) */
float gm_IncomeRating();        /* 0x4f9ec0 */
