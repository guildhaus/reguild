/* he_c.c -- Event handlers: upgrades, hiring, transports, cart repair, message boxes, slot orders and herb gathering.
   */
struct AHMSLOT;
struct D3SM;
struct SBBANK;
struct SBSAMPLE;
union AHMGRID;
struct D3SM;
#include "d2_types.h"
#include "f3snd_types.h" /* G16TRACKHANDLES (snd_TrackHandles) */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <d3d.h>
#include "he.h"
#include "he_c.h"
void he_NoHandler(
    struct AIJOB *
        ev); /* unlinked, defined at the end of the unit: the empty handler of the event types without one */
#include "hmt_types.h"
#include "d3.h"
#include "d3_quad.h"
#include "d3.h"
#include "d3_light.h"
#include "txt.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#define GAPDATA __declspec(align(1)) unsigned char

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern const unsigned __int64 gypsyFilter; /* 0x5eed68, lcmap.c */
#include "menu_types.h"
extern GAPDATA full_data_602568[];
extern GAPDATA full_data_5ff710[];

extern GAPDATA full_data_5f320c[];
extern GAPDATA full_data_5fe7d0[];
extern GAPDATA full_data_60d0d4[];
extern G16TRACKHANDLES snd_TrackHandles;
extern struct D3TRAIN *d3t_RainCur;
extern GAPDATA full_data_5f1890[];
extern int ai_PermsDirty;

#include "sv_types.h"
extern float gm_DayStartHours[];
extern char main_GamePath[]; /* 0x624690, main.c: the game directory */
extern float gm_DayEndHours[];

#include "cm_types.h"
#include "mission_types.h"
#include "ahm_types.h" /* AHMSLOT */
extern AIJOB he_Evts
    [0x400]; /* 0x6fab40, the 0x400 event records (ls.h cannot see AIJOB) */
extern const float gm_MoodRanges[476];
extern const float gv_SaleShares[];

struct AICHAR;
struct AMTREC;
struct CHARACTER;
struct CHACTION;
struct EVTSCRIPT;
struct G15PLANT;
struct G11REC;
struct AITIME;

/* one of the ten 16-byte slots of the walk event 0x7a at AIJOB +0xac (he_StartWalk clears them) */
typedef struct
    HEDETECT { /* he_DetectAttack's question and answer (he_RunRobbery builds it on its stack) */
  struct AIBLD *bld; /* 0x0, the building attacked */
  float
      range; /* 0x4, how near a watch character has to stand to see it (5000.0f) */
  AIJOB *ev;    /* 0x8, the attack event */
  AIJOB *found; /* 0xc, the watch event that saw it, 0 at the start */
} HEDETECT;
typedef union HESOLDMSG { /* the data of the sys message 4 he_RunObjectUpgrade sends: an hour from now as AITIME, of
                             which the building and the object overwrite the first 8 bytes (the
                             original's order) */
  AITIME due;
  struct {
    int bld;   /* 0x0, the building's id */
    int objId; /* 0x4, the sold object's id (AIOBJ.objId) */
  } sold;
  char data
      [0x7c]; /* the 0x7c bytes cm_SendExSysMessage copies into its message */
} HESOLDMSG;
#define HE_WALK_PARTNERS1                                                      \
  0x20a0 /* the two partner masks of he_FillWalkSlot's ai_FindPartnersRandomWalk (bits not read yet) */
#define HE_WALK_PARTNERS2 0x402c20
#define HE_WALK_BUILDINGS                                                      \
  0x1a7f4c3a0i64 /* the building kinds of a walk (bit k: ai_BTypesPtr kind k; he_StepWalk tests the same mask) */

int he_RegisterEventTypes22(void);
int he_RegisterEventTypes02();
int he_RegisterEventTypes03();
int he_RegisterEventTypes88();
int he_RegisterEventTypes95();
int he_RegisterEventTypes99();
int he_RegisterEventTypes9d();
int he_RegisterEventTypeA2();

#include "ls.h"
#include "f3init.h"
#include "d2.h"
#include "d3_anim.h"
#include "d3_engine.h"
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_io_a.h"
#include "d3_par.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "err.h"
#include "gfx.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "rd.h"
#include "tb.h"
#include "tr.h"
#include "udp.h"
#include "d3_pose.h"
#include "sv_t.h"
#include "lc.h"
#include "ai_bld.h"
#include "f3gm_carry.h"
#include "ai_char.h"
#include "f3gm_types.h" /* AIGOOD / GM_GOOD (the goods prototypes) */
#include "gv_types.h"
#include "ch.h"
#include "am_types.h"
#include "net.h"
#include "amt_types.h"
#include "rt_types.h"
#include "rt.h"
#include "d3_tools.h"
#include "d3_snd.h"
#include "sblib.h"
#include "vfs.h"
#include "sv.h"
#include "f3gm.h"
#include "cm.h"
#include "gv.h"
#include "ahm.h"
#include "am.h"
#include "amt.h"
#include "mission.h"
#include "rmsg.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
#define util_RandomInt ((int (*)(unsigned short))util_Random)  /* 0x42ec00 as tr.c defines it (the headers declare it unsigned short): @original he_RunInnSim reads the full int result (util_Random(4) + 3, no 16-bit mask); every other caller of this unit reads 16 bits */
/* clang-format on */
int gm_SumListMoney(
    void *
        list); /* f3gmt.c, folded into gm_SumListAmounts 0x509e30: he_AllocTheft pushes only the list */
#define HE_BARD_MARK                                                           \
  'hBrD' /* he_RunBard's mark of the bard's script (EVTSCRIPT.tag[0]) */
#define HE_LOVER_FLAG                                                          \
  0x800000 /* AICHAR.flags1c8: has a keeper (he_StartLover sets it, he_RunLover clears it) */
typedef struct
    HECHILDLIST { /* the children of a scene object, collected by he_CollectChild */
  D3OBJECT *root;        /* 0x000, the object walked */
  D3OBJECT *items[0x40]; /* 0x004 */
  int count;             /* 0x104 */
} HECHILDLIST;
#define MEETING_KINDS_LO                                                                      \
  0x807c4116 /* the building kinds 1, 2, 4, 8, 0xa, 0xe, 0x12 .. 0x16 and 0x1f whose people a \
                 meeting's disease reaches (he_Unk572310's 1 << kind mask, kinds below 0x20) */
#define MEETING_KINDS_HI 1 /* the same for the kinds from 0x20 on: 0x20 */
#define PLUNDER_PARTNER_FLAGS                                                  \
  0x700408 /* the partner-chain flags the plunder event's victim search passes \
              ai_PickPartnerRandomWalk (an immediate, no address; the bits are not read) */
#define HE_MEET_MARK                                                           \
  'fgPs' /* the meeting scene's mark (event 0x91: EVTSCRIPT.tag[0], the building id in tag[1]) */

/* unit split: the declarations of he before the moved functions */
#include <stdarg.h>
#include <math.h>
void he_AllocDueIsStart(AIJOB *ev);
struct D3OBJECT;
void sv_PumpNet();
int sprintf(char *buf, const char *fmt, ...);
void ai_ShowTributeDelayedNews(struct AICHAR *param_1);
void ai_ShowTributeCollectNews(struct AICHAR *param_1);
void ai_ShowTributeClaimNews(struct AICHAR *param_1, struct AICHAR *param_2);
void ai_ShowSermonNews(struct AICHAR *param_1, struct AICHAR *param_2,
                             int param_3);
unsigned int ai_MarriageTest(int param_1, int param_2);
void gm_ChangeRelationToJobs(unsigned short a, int b);
void ai_PlagueNews(void);
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, int lo, float hi, int *out);  /* 0x4a63f0, @original: amt_ai.c defines lo as a float; this unit passes it as an int, he_AllocBrawl its (null) home building through a register (push edi) */
void ai_PlagueMessage(struct AICHAR *c, void *bld);
float util_RandomF2();
int ls_GetLanguage(); /* 0x5190a0 */
typedef struct
    HEINN { /* he_RunInnSim's list of the inns (he_FindGuestInn walks it, 12 bytes each) */
  AIBLD
  *inn; /* 0x0, the inn (a building of kind 0x16), 0: the end of the list */
  AIOBJ *drink1; /* 0x4, its bar's good 0x179, 0: none */
  AIOBJ *drink2; /* 0x8, its bar's good 0x17a, 0: none */
} HEINN;
unsigned short hmt_RecordCount(void);
unsigned short hmt_RandomRecord(short k);
unsigned short hmt_RandomTextOffset(unsigned short k);
const struct G11REC *hmt_GetRecord(unsigned short k);
struct ORDSTATS;
void ai_PlagueMessageAll(void);
#pragma pack(push, 1)
typedef struct
    HERANKHEAD { /* 0xcf bytes, the head packet of the ranking he_RunRanking sends (udp_Send) */
  unsigned short one;  /* 0x00, 1 */
  unsigned short kind; /* 0x02, 3: the head */
  unsigned short size; /* 0x04, 0xcf, the bytes sent */
  char titles[5]
             [0x18]; /* 0x06, the five column titles (texts 0x16b7 .. 0x16bb) */
  char player[0x20]; /* 0x7e, the own player's name */
  char worthTitle[0x18];  /* 0x9e, "Vermögen" */
  char pointsTitle[0x18]; /* 0xb6, "Gewinnpunkte" */
  unsigned char count;    /* 0xce, the players that follow */
} HERANKHEAD;
typedef struct
    HERANKLINE { /* 0xb9 bytes, one ranked player's packet (after HERANKHEAD) */
  unsigned short one;  /* 0x00, 1 */
  unsigned short kind; /* 0x02, 2: a line */
  unsigned short size; /* 0x04, 0xb9, the bytes sent */
  unsigned int netId;  /* 0x06, the character's netId */
  int worth; /* 0x0a, GMRANK.worth in the own player's money (gm_ConvertMoney) */
  int points;          /* 0x0e, GMRANK.points */
  unsigned char count; /* 0x12, the players ranked */
  unsigned char
      player; /* 0x13, 1 for a player's character (kind 6 / 7), else 2 */
  unsigned char skills[5]; /* 0x14, AICHAR.skills */
  char name[0x18];         /* 0x19, the name */
  char job
      [0x20]; /* 0x31, the profession (text 0x130, + 0x5f for a woman, + jobId) */
  char rank[0x20]; /* 0x51, the rank (text 0x114, + 0xa for a woman, + b00d) */
  char office
      [0x24]; /* 0x71, the office (text 0x253, + 0x28 for a woman, + officeKind) */
  char office2
      [0x24]; /* 0x95, the second office (the same texts, + secondOffice) */
} HERANKLINE;
#pragma pack(pop)
int he_PickNearBuilding(AICHAR *c, int n, AIBLD **blds, int *bldId, int *objId);
int ai_TutorialOpenIntro();
int ai_TutorialTick();
int ai_TutorialCloseIntro();
void he_FreeEventNow(AIJOB *r); /* 0x56f040 */

/* unit split: the definitions of he the functions of he_c use */
void he_RunDueNow(AIJOB *ev);

/* 0x5538b0, ends every started event (opts & 3) the character p (its AICHAR record, by its netId; nothing for a
   free slot) takes part in: the pair events 0x41, 0x6f and 0x45 (either partner; the other one is looked up with
   gm_FindChar first), the offer events 0x2c (as the suitor or a guest (who[0], who[2], who[5]) the offer's
   crimes are handed over first, cm_SendHandOverCrimes (who[0], who[1], the event's id, 0); as the partner who[1]
   only ended), the events 0x47 (either partner), the trials 0x5e and the trial steps 0x5f (as the teacher) */
void he_EndPersonEvents(AICHAR *p) {
  AICHAR *c = p;
  AIJOB *e;
  int a;

  if (c == 0 || c->id == 0xffff)
    return;
  for (e = he_FindEvent(1, 0, HE_WERBUNG); e != 0; e = he_NextEvent()) {
    if ((e->opts & 1) == 0 && (e->opts & 2) == 0)
      continue;
    if (e->partner1 == c->netId) {
      gm_FindChar(e->partner2);
      he_EndEventNow(e);
    } else if (e->partner2 == c->netId) {
      gm_FindChar(e->partner1);
      he_EndEventNow(e);
    }
  }
  for (e = he_FindEvent(1, 0, HE_GELIEBTE); e != 0; e = he_NextEvent()) {
    if ((e->opts & 1) == 0 && (e->opts & 2) == 0)
      continue;
    if (e->partner1 == c->netId) {
      gm_FindChar(e->partner2);
      he_EndEventNow(e);
    } else if (e->partner2 == c->netId) {
      gm_FindChar(e->partner1);
      he_EndEventNow(e);
    }
  }
  for (e = he_FindEvent(1, 0, HE_ERPRESSUNG); e != 0; e = he_NextEvent()) {
    if ((e->opts & 1) == 0 && (e->opts & 2) == 0)
      continue;
    if (e->partner1 == c->netId) {
      gm_FindChar(e->partner2);
      he_EndEventNow(e);
    } else if (e->partner2 == c->netId) {
      gm_FindChar(e->partner1);
      he_EndEventNow(e);
    }
  }
  for (e = he_FindEvent(1, 0, HE_PROZESS); e != 0; e = he_NextEvent()) {
    if ((e->opts & 1) == 0 && (e->opts & 2) == 0)
      continue;
    a = e->offerWho[0];
    if (a == c->netId || e->offerWho[2] == c->netId ||
        e->offerWho[5] == c->netId) {
      cm_SendHandOverCrimes(a, e->offerWho[1], e->id, 0);
      he_EndEventNow(e);
    } else if (e->offerWho[1] == c->netId) {
      he_EndEventNow(e);
    }
  }
  for (e = he_FindEvent(1, 0, HE_BELEIDIGUNG); e != 0; e = he_NextEvent()) {
    if ((e->opts & 1) == 0 && (e->opts & 2) == 0)
      continue;
    if (e->partner1 == c->netId || e->partner2 == c->netId)
      he_EndEventNow(e);
  }
  for (e = he_FindEvent(1, 0, HE_BERUFSAUSBILDUNG); e != 0; e = he_NextEvent()) {
    if (((e->opts & 1) != 0 || (e->opts & 2) != 0) && e->trialTeacher == c->netId)
      he_EndEventNow(e);
  }
  for (e = he_FindEvent(1, 0, HE_UNI); e != 0; e = he_NextEvent()) {
    if (((e->opts & 1) != 0 || (e->opts & 2) != 0) && e->trialStepTeacher == c->netId)
      he_EndEventNow(e);
  }
}

/* 0x553ae0, the detection check of an attack on a building (he_RunRobbery asks it with the range 2500.0f, he_RunBurglary with 5000.0f): looks
   for a free watch event 0x43 (no attack bound to it yet, of another character than the attacker's event) one of
   whose four characters stands closer to the building than the range (the 3D distance of its body to the
   building's object). Found: the event goes to d->found, its characters are stopped, the one that saw it beckons
   ("gestik/herranwinken"), all are sent to the building ("Detected") with a scornful gesture
   ("gestik/abfaellig" 1 .. 2), the event is bound to the attack (attackId), due 8 minutes from now and posted
   again (cm_SendExSetHE 0x400); 1. Nothing found (or no building object): 0. The question comes as an integer
   (intptr_t): the callers treat their HEDETECT as escaped (he_RunBurglary keeps d.found loaded across gv_Accuse;
   @original: a HEDETECT * parameter frees d for the allocator, he_RunRobbery byte -> draft, he_RunBurglary 10 bytes
   shorter) */
int he_DetectAttack(intptr_t p) {
  HEDETECT *d = (HEDETECT *)p;
  AIJOB *e, *best;
  AIJOB *w;
  AICHAR *seen, *c;
  int i;
  float dx, dy, dz, dist;
  D3OBJECT *a, *b;

  best = 0;
  seen = 0;
  if (d->bld == 0 || d->bld->object == 0)
    return 0;
  for (e = he_FindEvent(1, 0, HE_STREIFE); e != 0; e = he_NextEvent()) {
    if (best != 0)
      break;
    w = e;
    if (w->patrolWait != -1 || e->netId == d->ev->netId)
      continue;
    for (i = 0; i < 4; i++) {
      if (w->patrolGuards[i] == -1)
        continue;
      seen = gm_FindChar(w->patrolGuards[i]);
      if (seen == 0)
        continue;
      a = d->bld->object;
      b = seen->scene->obj;
      dx = a->pos.x - b->pos.x;
      dy = a->pos.y - b->pos.y;
      dz = a->pos.z - b->pos.z;
      dist = (float)sqrt(dz * dz + dy * dy + dx * dx);
      if (dist < d->range) {
        best = e;
        break;
      }
    }
  }
  if (best == 0)
    return 0;
  d->found = best;
  w = best;
  for (i = 0; i < 4; i++) {
    if (w->patrolGuards[i] == -1)
      continue;
    c = gm_FindChar(w->patrolGuards[i]);
    if (c == 0)
      continue;
    cm_SendChrStop(w->patrolGuards[i]);
    if (seen->netId == w->patrolGuards[i])
      cm_SendChrAnim(w->patrolGuards[i], "gestik/herranwinken", 2);
    cm_SendChrGotoBuilding(w->patrolGuards[i], d->bld->id, -1, 0, 1,
                           "Detected");
    cm_SendChrAnim(w->patrolGuards[i], "gestik/abfaellig", util_Random(2) + 1);
  }
  w->patrolWait = d->ev->id;
  best->end = ai_Time_rec;
  gm_AddTime(&best->end, 0, 8, 0);
  cm_SendExSetHE(0x400, best);
  return 1;
}
/* 0x553cc0, 1 unless the building `p` has a protection money event 0x62 that was paid (AIJOB.protectionVictim is its
   id and answer 1): only an unprotected building is attacked or robbed; a null building gives 1 */

int he_NoProtectionEvent(AIBLD *p) {
  AIBLD *b = p;
  AIJOB *e;
  AIJOB *pr;

  if (b == 0)
    return 1;
  for (e = he_FindEvent(1, 0, HE_SCHUTZGELD); e != 0; e = he_NextEvent()) {
    pr = e;
    if (pr->protectionVictim == b->id && pr->protectionAnswer == 1)
      return 0;
  }
  return 1;
}
/* 0x553d10, 1 unless a quarrel event 0x2e is running between the characters a and b (its partner1 / partner2 are
   their netIds), then 0 */

int he_NoEvent2ePair(AICHAR *a, AICHAR *b) {
  AICHAR *ca = a;
  AICHAR *cb = b;
  AIJOB *e;

  for (e = he_FindEvent(1, 0, HE_DROHEN); e != 0; e = he_NextEvent()) {
    if (cb->netId == e->partner1 && e->partner2 == ca->netId)
      return 0;
  }
  return 1;
}
/* 0x553d60, 1 unless an insult news event 0x4b is running from the character a to b (its partner1 / partner2 are
   their netIds), then 0 */

int he_NoEvent4bPair(AICHAR *a, AICHAR *b) {
  AICHAR *ca = a;
  AICHAR *cb = b;
  AIJOB *e;

  for (e = he_FindEvent(1, 0, HE_FURCHT_EINFLOESSEN); e != 0; e = he_NextEvent()) {
    if (cb->netId == e->partner2 && ca->netId == e->partner1)
      return 0;
  }
  return 1;
}
/* 0x553db0, 1 unless a pamphlet event 0x35 of the character *a is running about the character b (AIJOB.idbc is
   that character's netId; ai_PamphletAmountCB), then 0; *count (when given) receives the number of a's pamphlets */

int he_NoEvent35Pair(AICHAR *a, AICHAR *b, int *count) {
  AICHAR *c = b;
  AIJOB *e;
  int n = 0;

  e = he_FindEvent(2, 2, a->id, 0, HE_PAMPHLET);
  while (e != 0) {
    if (c->netId == e->idbc)
      return 0;
    e = he_NextEvent();
    n++;
  }
  if (count != 0)
    *count = n;
  return 1;
}
/* 0x553e10, the alloc handler of the sale event 2: the due clock (AIJOB.end) is now, one second later with
   gm_AllowAll set, else after the production time (AIGOOD.workTime) of the good sold (AIJOB.orderGood) */

void he_AllocObjectUpgrade(AIJOB *e) {
  AIJOB *s = e;
  AIGOOD *good;

  good = (&ai_Goods[s->orderGood]);
  e->end = ai_Time_rec;
  if (gm_AllowAll != 0)
    gm_AddTime(&e->end, 0, 0, 1);
  else
    gm_AddTime(&e->end, 0, good->workTime, 0);
}

/* 0x553e90, the run handler of the sale event 2 (AIJOB.sale*; its init he_AllocObjectUpgrade sets it due after the good's
   production time): stage 0 goes to 1; stage 1, once due, sells the object obj of the building AIJOB.from
   (cm_SendExSellObject: the good, one piece, to the own player) and keeps the send slot (stage 2); a gone
   building frees the event. Stage 2 waits for the slot and its object: a grave (0x1f9 / 0x1fd / 0x201) opens a
   grave order of the size 1 / 2 / 3 for the building's owner (gv_OrderOpenSize), a 0x12d sends the message 0x2a
   to the player character; an owner of the kind 6 (a player character) gets the news 0x606 (0x60b when the
   building's master is a kind 1 character with flags1b4 bit 0 and notify is set): the text 0x1c2b with the
   quick jump to "ob_<NAME>" of the good while the object is still in the building (not a 0xfd), else 0x1c2d;
   the object gets the bits 0xa0. Then the sys message 4 (the building, the object's id) and the event is freed */
void he_RunObjectUpgrade(AIJOB *e) {
  AIJOB *s = e;
  AIOBJ *p, *q;
  AIBLD *b;
  unsigned short ty;
  AIGOOD *g;
  int tid;

  switch (e->stage) {
  case 0:
    e->stage = 1;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0) {
      he_FreeEvent(e);
      return;
    }
    gm_Query(b->objList, 1, 1, s->saleObj);
    s->saleSlot =
        cm_SendExSellObject(s->saleObj, -1, s->orderGood, 1, ai_OwnPlayer, 0);
    e->stage = e->stage + 1;
    return;
  case 2:
    if (cm_GetSlotState(s->saleSlot) == CM_SLOT_PENDING)
      return;
    p = (AIOBJ *)cm_GetSlotValue(s->saleSlot);
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0 || p == 0) {
      he_FreeEvent(e);
      return;
    }
    ty = p->type;
    if (ty == ob_GRAEBER_KLEIN)
      gv_OrderOpenSize(&ai_Chars[b->owner], b, 1);
    else if (ty == ob_GRAEBER_MITTEL)
      gv_OrderOpenSize(&ai_Chars[b->owner], b, 2);
    else if (ty == ob_GRUFT)
      gv_OrderOpenSize(&ai_Chars[b->owner], b, 3);
    else if (ty == ob_STAMMTISCH) {
      AIMSG msg;

      D3_ZERO(&msg, sizeof(msg));
      msg.type = HE_STAMMTISCH;
      msg.to = ai_PlayerChar->netId;
      msg.fromId = b->id;
      msg.arg[0] = b->id;
      msg.flags = 2;
      cm_SendLongMessage(&msg);
    }
    if (ai_Chars[b->owner].kind == AICHAR_PLAYER) {
      char text[0x400];
      char jump[0x80];
      char name[0x80];

      q = gm_Query(b->objList, 1, 1, s->saleObj);
      g = (&ai_Goods[s->orderGood]);
      if (q != 0 && q->type != ob_AUSSEN_RAUM) {
        tid = 0x606;
        if (ai_BTypesPtr[b->type].kind != gt_GEFAENGNIS) {
          AICHAR *m = gm_FindCharacterByMaster(b);

          if (m != 0 && m->kind == 1 && (m->flags1b4 & 1) != 0 &&
              s->saleNotify != 0)
            tid = 0x60b;
        }
        strcpy(name, g->name);
        strupr(name);
        sprintf(jump, "ob_%s", name);
        txt_Format(text, TXT_NEV_SPIELER_UPGRADE_GEBAEUDE_INNENOBJEKT_UPGRADE,
                   b, s->orderGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        he_MessageBoxQuickjump(ai_Chars[b->owner].netId, e->from, text, 0, tid,
                               b->id, s->saleObj, jump, "_NACHRICHTEN_HS_53");
      } else {
        tid = 0x606;
        if (ai_BTypesPtr[b->type].kind != gt_GEFAENGNIS) {
          AICHAR *m = gm_FindCharacterByMaster(b);

          if (m != 0 && m->kind == 1 && (m->flags1b4 & 1) != 0 &&
              s->saleNotify != 0)
            tid = 0x60b;
        }
        txt_Format(text, TXT_NEV_SPIELER_UPGRADE_GEBAEUDE_AUSSENOBJEKT_UPGRADE,
                   b, s->orderGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        he_MessageBoxQuickjump(ai_Chars[b->owner].netId, e->from, text, 0, tid,
                               b->id, -1, 0, "_NACHRICHTEN_HS_54");
      }
      p->flags13 |= 0xa0;
    }
    {
      HESOLDMSG m;

      q = gm_Query(b->objList, 1, 1, s->saleObj);
      m.due = ai_Time_rec;
      gm_AddTime(&m.due, 0, 0, 1);
      m.sold.bld = b->id;
      m.sold.objId = q->objId;
      cm_SendExSysMessage(CMSYS_BUILDING_SCENE, &m);
    }
    he_FreeEvent(e);
  }
}

#ifdef REGUILD_TARGET_tl
/* tl:0x542950, he_AllocHire at this place in the TL */
void he_AllocHire(AIJOB *ev) {
  ev->end = ev->start;
  gm_AddTime(&ev->end, 0, 0xf, 0);
}
#endif
/* 0x554320, the run handler of the customers event 6 (AIJOB.customers*; its alloc handler he_AllocHire): stages -2 / -1
   free it, stage 0 goes to 1. Stage 1, once due: the building AIJOB.from (gone: freed); when the job cost of its
   kind (gm_JobCost for the owner) is above the owner's goods value (gm_GetGoodsValue) the owner gets the news
   0x1a40 and the event is freed; else the first kind with customers left (count[] > 0) has a customer of the kind
   `kind` spawned at the building (cm_SendMessage3d, its slot), none: freed; due an hour later (stage 2). Stage 2
   waits for the spawn: none ("Einwohnerlimit erreicht!", the population limit) frees the event; else the customer
   (person) walks to the target object's entrance ("dummy_EINGANG"; the building's main object when target is -1),
   stage 3 an hour later. Stage 3 serves one: the customer pays the job cost (cm_SendMoveGoodsUnchecked) to the
   event's character, whose player record counts it (AIFIN.customerPaid), a player character (kind 6 / 7)
   gets the news 0x1bab (0x60c when the building's master is a character with flags1b4 bit 0, else 0x5f2); with
   customers left stage 1 again after 30 .. 39 minutes, else the event is freed */
void he_RunHireWorker(AIJOB *e) {
  AIJOB *c = e;
  AIBLD *b;
  AICHAR *p, *m, *owner;
  AIOBJ *o;
  AIFIN *f;
  int i, cost;
  char text[0x400];

  switch (e->stage) {
  case -2:
  case -1:
    break;
  case 0:
    e->stage = e->stage + 1;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    owner = &ai_Chars[b->owner];
    cost = (int)gm_JobCost(owner, b->type, -1, 1);
    if (cost > gm_GetGoodsValue(&ai_Chars[b->owner])) {
      txt_Format(text, TXT_MN_PERSONALBUCH_KEIN_GELD, b);
      he_MessageBoxQuickjump(ai_Chars[b->owner].netId, e->from, text, 0, 0x5f2,
                             b->id, c->customersTarget, 0, 0);
      he_FreeEvent(e);
      return;
    }
    for (i = 0; i < 12; i++) {
      if (c->tourCounters[i] > 0) {
        c->customersSlot = cm_SendMessage3d(b, 0, c->hireTitle, 0);
        break;
      }
    }
    if (i >= 12)
      break;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0, 1);
    e->stage = e->stage + 1;
    return;
  case 2:
    if (c->customersSlot == -1 || cm_GetSlotState(c->customersSlot) == CM_SLOT_PENDING)
      return;
    p = (AICHAR *)cm_GetSlotValue(c->customersSlot);
    if (p == 0) {
      he_ShowNews(ai_Chars[e->chr].netId, -1, "$2AEinwohnerlimit erreicht!", 0,
                  0x5f2, 0);
      he_FreeEvent(e);
      return;
    }
    c->customersPerson = p->netId;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    if (c->customersTarget == -1) {
      o = gm_BuildingMainObject(b);
      if (o != 0)
        c->customersTarget = o->objId;
    }
    cm_RequestChrMoveToUniverse(c->customersPerson, e->from, c->customersTarget,
                                "dummy_EINGANG");
    e->stage = 3;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0, 1);
    return;
  case 3:
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    p = gm_FindChar(c->customersPerson);
    for (i = 0; i < 12; i++) {
      if (p != 0 && c->tourCounters[i] > 0) {
        owner = &ai_Chars[b->owner];
        cost = (int)gm_JobCost(owner, b->type, -1, 1);
        c->tourCounters[i]--;
        if (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) {
          m = gm_FindCharacterByMaster(b);
          txt_Format(text, TXT_NEV_ARBEITER_PLUS, cost, p->id, b);
          if (m != 0 && (m->flags1b4 & 1) != 0)
            he_MessageBoxQuickjump(ai_Chars[e->chr].netId, b->id, text, 0,
                                   0x60c, b->id, c->customersTarget, 0,
                                   "_NACHRICHTEN_HS_00");
          else
            he_MessageBoxQuickjump(ai_Chars[e->chr].netId, b->id, text, 0,
                                   0x5f2, b->id, c->customersTarget, 0,
                                   "_NACHRICHTEN_HS_00");
        }
        cm_SendMoveGoodsUnchecked(p->netId, ai_Chars[e->chr].netId,
                                  ai_OwnPlayer, cost);
        f = gm_PlayerRecord(&ai_Chars[e->chr]);
        if (f != 0)
          f->customerPaid += cost;
        break;
      }
    }
    for (i = 0; i < 12; i++) {
      if (c->tourCounters[i] > 0)
        break;
    }
    if (i < 12) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, util_Random(10) + 0x1e, 0);
      e->stage = 1;
      return;
    }
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x554820, the allocation handler of the customers / hire events (6 / 7): the due clock is the start clock,
   posted 0xf minutes later */

#ifndef REGUILD_TARGET_tl /* the TL defines it before he_RunHireWorker (tl:0x542950) */
void he_AllocHire(AIJOB *ev) {
  ev->end = ev->start;
  gm_AddTime(&ev->end, 0, 0xf, 0);
}
#endif
/* 0x554860, the run handler of the hire event 7 (AIJOB.hire*; its alloc handler he_AllocHire), he_RunHireWorker' frame
   with one count: stages -2 / -1 free it, stage 0 goes to 1. Stage 1, once due: the building AIJOB.from (gone:
   freed); when the job's cost (gm_JobCost for the owner) is above the owner's goods value the owner gets the news
   0x1a41 and the event is freed; else, with hires left, a character with the building type's job jobs[job] is
   spawned at the building (cm_SendMessage3d, its slot; stage 2), none left: freed. Stage 2 waits for the spawn:
   none ("Einwohnerlimit erreicht!", the population limit) frees the event; else the new character (person) gets the
   job, title 0 (ai_PermsDirty), and with hires left one is counted: it pays the cost (cm_SendMoveGoodsUnchecked) to
   the event's character, a player character (kind 6 / 7) gets the news 0x1bb1; it walks to the target object's
   entrance ("dummy_EINGANG"; target 0: the building's main room object, -1: its 0xfd object); with hires left
   stage 1 again 10 .. 19 minutes later, else the event is freed */
void he_RunHireMaster(AIJOB *e) {
  AIJOB *h = e;
  AIBLD *b;
  AIBTYPE *bt;
  AICHAR *p, *n;
  AIOBJ *o;
  int i, cost, tgt;
  AICHAR *owner;
  char text[0x400];

  switch (e->stage) {
  case -2:
  case -1:
    break;
  case 0:
    e->stage = e->stage + 1;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    owner = &ai_Chars[b->owner];
    cost = (int)gm_JobCost(owner, b->type, h->hireJob, -1);
    bt = &ai_BTypesPtr[b->type];
    if (cost > gm_GetGoodsValue(&ai_Chars[b->owner])) {
      txt_Format(text, TXT_MN_PERSONALBUCH_KEIN_GELD + 1, b);
      he_MessageBoxQuickjump(ai_Chars[b->owner].netId, e->from, text, 0, 0x5f2,
                             b->id, h->hireTarget, 0, 0);
      he_FreeEvent(e);
      return;
    }
    for (i = 0; i < 1; i++) {
      if (h->hireCount[i] > 0) {
        h->hireSlot = cm_SendMessage3d(b, 1, 0, bt->jobs[h->hireJob]);
        break;
      }
    }
    if (i >= 1)
      break;
    e->stage = e->stage + 1;
    return;
  case 2:
    if (cm_GetSlotState(h->hireSlot) == CM_SLOT_PENDING)
      return;
    p = (AICHAR *)cm_GetSlotValue(h->hireSlot);
    if (p == 0) {
      he_ShowNews(ai_Chars[e->chr].netId, -1, "Einwohnerlimit erreicht!", 0,
                  0x5f8, 0);
      he_FreeEvent(e);
      return;
    }
    ai_PermsDirty = 1;
    h->hirePerson = p->netId;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    bt = &ai_BTypesPtr[b->type];
    n = (AICHAR *)cm_GetSlotValue(h->hireSlot);
    n->jobId = bt->jobs[h->hireJob];
    n->title = 0;
    for (i = 0; i < 1; i++) {
      if (h->hireCount[i] > 0) {
        owner = &ai_Chars[b->owner];
        cost = (int)gm_JobCost(owner, b->type, h->hireJob, -1);
        h->hireCount[i]--;
        if (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) {
          txt_Format(text, TXT_NEV_MEISTER_PLUS, cost, p->id, b);
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, b->id, text, 0, 0x5f2,
                                 b->id, h->hireTarget, 0, "_NACHRICHTEN_HS_03");
        }
        cm_SendMoveGoodsUnchecked(p->netId, ai_Chars[e->chr].netId,
                                  ai_OwnPlayer, cost);
        break;
      }
    }
    tgt = h->hireTarget;
    if (tgt != 0) {
      if (tgt == -1) {
        o = gm_Query(b->objList, 1, 0, ob_AUSSEN_RAUM);
        tgt = o != 0 ? o->objId : -1;
      }
    } else {
      o = gm_Query(b->objList, 1, 0, b->mainRoom);
      tgt = o != 0 ? o->objId : -1;
    }
    cm_RequestChrMoveToUniverse(h->hirePerson, e->from, tgt, "dummy_EINGANG");
    for (i = 0; i < 1; i++) {
      if (h->hireCount[i] > 0)
        break;
    }
    if (i < 1) {
      gm_AddTime(&e->end, 0, util_Random(10) + 10, 0);
      e->stage = 1;
      return;
    }
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}

int gm_LevelPayout(int v, int kind);

/* 0x554cb0, he_AllocTransport (its error texts), the allocation handler of the transport event 15 (AIJOB.transport*): due
   now (the start clock) with the second clock, the start building, the cart and the goal building looked up (any
   missing: the event is freed). An escorted cart (AIOBJ.flags20 bit 0) bound for a kind 0xa building goes to the
   nearest kind 0xa building instead (d3_PointToWorld of their objects), which replaces the old goal in the ordering
   event's ids too. The mode by gm_IsHomeType of the two (start and goal both homes and the same building: the error
   "Start and goal are the same!" and the event is freed), the travel sum, due an hour later; the cart's walk speed
   from its load (fill * 0.01 * 0.5 + 0.9, -0.4 for the cart 0x136, +0.3 for 0x135) times the driver building's
   skill 0x11 (gm_BuildingSkill, * 0.01 + 1), kept as speed; the cart is marked 0x40 (sent with opts bit 1) and bound
   to the event, the event's AIJOB.from is the cart. An escorted cart gets the escort kind by its goods' value
   (gm_StallGoodsList: value / 16000 + random 0 .. 1, at most 2), and the escort is paid (gm_LevelPayout, sent with
   opts bit 1) */
void he_AllocTransport(AIJOB *e) {
  AIJOB *t = e;
  AIOBJ *o;
  AIBLD *from, *to, *b, *best, *drv;
  AIJOB *r;
  CHARACTER *ch;
  int home1, home2, k, skill, pay;
  float mind, dist, dx, dy, dz;
  D3VECTOR4 p1, p2; /* d3_PointToWorld writes past the vector */
  AIRECIPE goods;
  char text[0x100];

  home1 = 0;
  home2 = 0;
  t->transportSlotE8 = -1;
  t->transportRounds = 0;
  e->end = e->start;
  t->transportStarted = 0;
  e->clock60 = e->start;
  from = gm_BuildQuery(1, 1, t->transportStart);
  if (from == 0)
    goto fail;
  gm_FindById(0, &o, 0, t->transportCart);
  if (o == 0)
    goto fail;
  to = gm_BuildQuery(1, 1, t->transportGoal);
  if (to == 0)
    goto fail;
  if (ai_BTypesPtr[to->type].kind == gt_MARKTPLATZ && o != 0 && (o->flags20 & 1) != 0) {
    best = to;
    mind = 1e8f;
    d3_PointToWorld(from->object, &from->object->pos, &p1.v);
    for (b = gm_BuildQuery(1, 5, gt_MARKTPLATZ); b != 0; b = gm_BuildNext()) {
      d3_PointToWorld(b->object, &b->object->pos, &p2.v);
      dx = p2.x - p1.x;
      dy = p2.y - p1.y;
      dz = p2.z - p1.z;
      dist = (float)sqrt(dz * dz + dy * dy + dx * dx);
      if (dist < mind) {
        mind = dist;
        best = b;
      }
    }
    if (best != to) {
      if (t->transportOrder != 0 && t->transportOrder != -1) {
        r = he_FindEvent(1, 1, t->transportOrder);
        if (r != 0) {
          for (k = 0; k < 3; k++) {
            if (r->orderStopsC4[k] == to->id)
              r->orderStopsC4[k] = best->id;
            if (r->orderStopsB8[k] == to->id)
              r->orderStopsB8[k] = best->id;
          }
          if (r->orderBld == to->id)
            r->orderBld = best->id;
        }
      }
      t->transportGoal = best->id;
      to = best;
    }
  }
  if (gm_IsHomeType(from) != 0)
    home1 = 1;
  if (gm_IsHomeType(to) != 0)
    home2 = 1;
  if (home1 != 0 && home2 == 0)
    t->transportMode = 2;
  else if (home1 == 0 && home2 != 0)
    t->transportMode = 1;
  else if (home1 == 0 && home2 == 0)
    t->transportMode = 3;
  else {
    t->transportMode = 4;
    if (from == to) {
      err_Message("he_AllocTransport(): Start and goal are the same!");
      he_FreeEvent(e);
      return;
    }
  }
  t->transportTravel = to->travel30 + from->travel30;
  t->transportAt = from->id;
  t->transportStarted = 0;
  gm_AddTime(&e->end, 0, 0, 1);
  if (o != 0) {
    drv = gm_FindBuildingById(o->bldId);
    ch = o->sceneObj;
    ch->walkSpeed = o->fill * 0.01f * 0.5 + 0.9;
    if (o->type == ob_KARREN_GROSS)
      ch->walkSpeed = ch->walkSpeed - 0.4;
    else if (o->type == ob_KARREN_MITTEL)
      ch->walkSpeed = ch->walkSpeed + 0.3;
    if (drv != 0) {
      skill = gm_BuildingSkill(drv, 0x11, 1);
      ch->walkSpeed = (skill * 0.01 + 1.0) * ch->walkSpeed;
      t->transportSpeed = ch->walkSpeed;
    }
    o->flags13 |= 0x40;
    if ((e->opts & 2) != 0)
      cm_SendSetField(o->objId, 0x13, 1, 0x40, 0);
    o->job24 = e;
    e->from = o->objId;
    if ((o->flags20 & 1) != 0) {
      gm_StallGoodsList(o, &goods);
      if (goods.value > 0) {
        t->transportEscorts = goods.value / 16000 + util_Random(2);
      } else
        t->transportEscorts = 0;
      t->transportEscorts = t->transportEscorts > 2 ? 2 : t->transportEscorts;
      if (t->transportEscorts != 0) {
        sprintf(text, "he_AllocTransport(): master choose eskorte type %i",
                t->transportEscorts);
        o->escort = (char)t->transportEscorts;
        pay = gm_LevelPayout(goods.value, o->escort);
        if ((e->opts & 2) != 0)
          cm_SendMoveGoodsUnchecked(-1, ai_Chars[e->chr].netId, ai_OwnPlayer,
                                    pay);
      } else
        o->escort = 0;
    }
    e->exSlot = -1;
    t->transportRoute = -1;
    return;
  }
fail:
  he_FreeEvent(e);
}
typedef struct
    HETRANSPORTERS { /* the transporter dummies he_RandomTransporter collects (0x84 bytes) */
  struct D3OBJECT *obj[0x20]; /* 0x00 */
  int n;                      /* 0x80, the count */
} HETRANSPORTERS;

/* 0x5551c0, an object callback of 0x438d40: objects whose name contains "dummy_TRANSPORTER" are collected into the
   context (an HETRANSPORTERS); returns 1 while there is room */

char he_CollectTransporter(D3OBJECT *o, void *ctx) {
  HETRANSPORTERS *l = ctx;

  if (strstr(o->name, "dummy_TRANSPORTER") != 0) {
    l->obj[l->n] = o;
    l->n = l->n + 1;
  }
  return l->n < 0x20;
}
/* 0x555210, collects the transporter dummies of the object obj (d3_ForEachObject (scene 0x5fb5b0, obj, 0x100,
   0x5551c0, list); the object's sibling list is cleared during the walk unless its state bit 1 is set) and
   returns a random one of them, 0 when the list is empty */

struct D3OBJECT *he_RandomTransporter(struct D3OBJECT *obj) {
  HETRANSPORTERS list;
  D3OBJECT *o = obj;
  D3OBJECT *save;

  memset(&list, 0, sizeof(list));
  list.n = 0;
  if (o != 0 && (o->state & 1) == 0) {
    save = o->next;
    o->next = 0;
    d3_ForEachObject(d3_DefaultScene, o, 0x100, he_CollectTransporter, &list);
    o->next = save;
  } else {
    d3_ForEachObject(d3_DefaultScene, o, 0x100, he_CollectTransporter, &list);
  }
  if (list.n == 0)
    return 0;
  return list.obj[util_Random(list.n)];
}
/* 0x5552c0, sets the speed factor (+0x1a0 of the record at +0x3b of `p`) from the event's value +0xc0: * the first constant when 0x76061c points to a value above 100, else * the second when 0x760618 points above 200, else unchanged; a second stage (+0xf1 == 2) multiplies it once more */

void he_SetCartSpeed(AIJOB *ev, AIOBJ *cart) {
  AIJOB *t = ev;
  CHARACTER *ch = cart->sceneObj;

  if (d3t_SnowfallCurrent != 0 && d3t_SnowfallCurrent->count > 0x64)
    ch->walkSpeed = (float)(t->transportSpeed * 0.7);
  else if (d3t_RainCur != 0 && d3t_RainCur->count > 0xc8)
    ch->walkSpeed = (float)(t->transportSpeed * 0.8);
  else
    ch->walkSpeed = t->transportSpeed;
  if (t->transportWeatherStage == 2)
    ch->walkSpeed = (float)(ch->walkSpeed * 0.8);
}

/* 0x555350, the leg of the transport event 15 (AIJOB.transport*) of mode 2 (only the start a home), called by its run
   handler 0x556600 each round: the cart (gm_FindObjectInst; none: nothing) gets its speed (he_SetCartSpeed). The
   first round stops it and sends it to the goal ("Trans") with the route from the 0x44 building to the start
   (cm_SendCartRoute). Later rounds, once the cart's character is idle in the main scene and has not moved since
   the last round (d3_VecEqual within 100.0) or after more than 6 rounds: a goal that is not of the type 10 gets the
   route on to the 0x45 building and the cart's state 0 (cm_SendCartState), the cart's bit 0x40 is cleared
   (cm_SendSetField), the arrival news 0x1c43 (goal of the type 10), 0x1c41 (with 0x1c39, the start, the goal's
   owner and the goal; goals of other kinds than 0x1d / 0x1f) or 0x1c44 goes to a player owner (kind 6 / 7) unless
   the transport window shows the goal (or a market stall 0x92 .. 0x97 / 0x2db of a type 10 goal), the cart is
   escorted (flags20 bit 0) or the transport is quiet, with the quick jump to the goal's main object; the event is
   posted again (cm_SendExSetHE 3). The current scene is selected again at the end */
void he_TransportFromHome(AIJOB *e) {
  AIJOB *t = e;
  AIBLD *guards, *from, *to;
  AIBTYPE *bt;
  AIOBJ *tr, *o;
  CHARACTER *ch;
  int sc;
  char text[0x400];

  guards = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
  gm_BuildQuery(1, 0, gb_TRANSPORT_UMLAND);
  from = gm_BuildQuery(1, 1, t->transportStart);
  bt = &ai_BTypesPtr[from->type];
  to = gm_BuildQuery(1, 1, t->transportGoal);
  sc = d3_CurrentScene;
  tr = gm_FindObjectInst(t->transportCart);
  if (tr == 0)
    return;
  he_SetCartSpeed(e, tr);
  if (t->transportStarted == 0) {
    cm_SendChrStop(tr->objId);
    cm_SendChrGotoBuilding(tr->objId, to->id, -1, 0, 1, "Trans");
    t->transportRoute = cm_SendCartRoute(guards->id, from->id, tr->objId);
    t->transportStarted = 1;
  } else {
    ch = tr->sceneObj;
    if (ch != 0 && ch->actions == 0 &&
        ((ch->scene == &d3_Scenes_afa5[0] &&
          d3_VecEqual(&ch->obj->pos, &t->transportLastPos, 100.0f) != 0) ||
         t->transportRounds > 6)) {
      if (gm_IsType10(to) == 0) {
        t->transportRoute = cm_SendCartRoute(to->id, guards->id, tr->objId);
        cm_SendCartState(tr->objId, 0);
      }
      cm_SendSetField(tr->objId, 0x13, 1, 0, 0x40);
      if (gm_IsType10(to) != 0)
        txt_Format(text, TXT_NEV_TRANSPORT_STADTLOCATION);
      else {
        if (bt->kind != gt_FRIEDHOF && bt->kind != gt_ZIGEUNERLAGER)
          txt_Format(text, TXT_NEV_TRANSPORT_UMLAND_ZU_HAUSE, 1,
                     TXT_NEV_TRANSPORT_ISTSIND, from, to->owner, to);
        else if (gm_IsType10(to) != 0)
          txt_Format(text, TXT_NEV_TRANSPORT_STADTLOCATION);
        else
          txt_Format(text, TXT_NEV_TRANSPORT_ANKUNFT, to);
      }
      if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
          (sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           (ai_PlayerBuilding != to &&
            (gm_IsType10(to) == 0 || sv_PanelShown == 0 ||
             ((sv_PanelShown->type < 0x92 || sv_PanelShown->type > 0x97) &&
              sv_PanelShown->type != ob_MARKTSTAND_OKKULT)))) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0) {
        o = gm_BuildingMainObject(to);
        if (o != 0)
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 0x608, to->id, o->objId, 0, 0);
        else
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 0x608, to->id, -1, 0, 0);
      }
      e->exSlot = cm_SendExSetHE(3, e);
    }
  }
  d3if_SelectScene(sc, 1);
}

/* 0x555690, the leg of the transport event 15 (AIJOB.transport*) of mode 1 (only the goal a home), called by its run
   handler 0x556600 each round: the cart (gm_FindObjectInst; none: nothing) gets its speed (he_SetCartSpeed). The
   first round stops it, puts it on the road (cm_SendCartState 1) unless the start is of the type 10, sends it to the
   goal ("Trans") and, again unless the start is of the type 10, gives it the route from the 0x44 building to the
   start (cm_SendCartRoute). Later rounds, once the cart is at the goal's door (sv_IsCartAtDoor), give it the route
   on from the goal to the 0x44 building and write the arrival news: 0x1c3b (with 0x1c39 and the goal's player slot)
   for a kind 0x47 goal, 0x1c3d (the start's player slot, the goal's owner and the goal) for a kind 0x47 start, else
   0x1c3f (the goal's owner and the goal) or, for goals of the kinds 0x1d / 0x1f, 0x1c43 (type 10) / 0x1c44 with
   the icon 0x608; the goal types 0x1e / 0x1f / 0x20 add the quick jump "_NACHRICHTEN_HS_58" / "_57" / "_56". The
   news goes to the event's character unless the transport window shows the goal, the cart is escorted (flags20
   bit 0) or the transport is quiet; the event is posted again (cm_SendExSetHE 3) and the scene selected again */
void he_TransportToHome(AIJOB *e) {
  AIJOB *t = e;
  AIBLD *guards, *from, *to;
  AIBTYPE *bt;
  AIOBJ *tr;
  int sc, icon;
  char quick[0x104];
  char text[0x400];

  guards = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
  gm_BuildQuery(1, 0, gb_TRANSPORT_UMLAND);
  from = gm_BuildQuery(1, 1, t->transportStart);
  to = gm_BuildQuery(1, 1, t->transportGoal);
  sc = d3_CurrentScene;
  tr = gm_FindObjectInst(t->transportCart);
  if (tr == 0)
    return;
  he_SetCartSpeed(e, tr);
  if (t->transportStarted == 0) {
    cm_SendChrStop(tr->objId);
    if (gm_IsType10(from) == 0)
      cm_SendCartState(tr->objId, 1);
    cm_SendChrGotoBuilding(tr->objId, to->id, -1, 0, 0, "Trans");
    if (gm_IsType10(from) == 0)
      t->transportRoute = cm_SendCartRoute(guards->id, from->id, tr->objId);
    t->transportStarted = 1;
  } else if (sv_IsCartAtDoor(tr, to) != 0) {
    t->transportRoute = cm_SendCartRoute(to->id, guards->id, tr->objId);
    if (to->type == gb_KONTOR) {
      txt_Format(text, TXT_NEV_TRANSPORT_FERNHANDEL_FREMDE_STADT, 1,
                 TXT_NEV_TRANSPORT_ISTSIND,
                 ai_PlayerSlotsArr[to->playerSlot].name);
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                               0x609, to->id, -1, 0, "_NACHRICHTEN_HS_59");
    } else if (from->type == gb_KONTOR) {
      txt_Format(text, TXT_NEV_TRANSPORT_FERNHANDEL_ZU_HAUSE, 1,
                 TXT_NEV_TRANSPORT_ISTSIND,
                 ai_PlayerSlotsArr[from->playerSlot].name, to->owner, to);
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                               0x609, to->id, -1, 0, "_NACHRICHTEN_HS_60");
    } else {
      bt = &ai_BTypesPtr[to->type];
      icon = 0x609;
      if (to->type == gb_WALDSTUECK)
        strcpy(quick, "_NACHRICHTEN_HS_58");
      else if (to->type == gb_STEINBRUCH)
        strcpy(quick, "_NACHRICHTEN_HS_57");
      else if (to->type == gb_MINE)
        strcpy(quick, "_NACHRICHTEN_HS_56");
      else
        quick[0] = 0;
      if (bt->kind != gt_FRIEDHOF && bt->kind != gt_ZIGEUNERLAGER)
        txt_Format(text, TXT_NEV_TRANSPORT_UMLAND_AUSSENLOCATION, 1,
                   TXT_NEV_TRANSPORT_ISTSIND, to->owner, to);
      else {
        icon = 0x608;
        if (gm_IsType10(to) != 0)
          txt_Format(text, TXT_NEV_TRANSPORT_STADTLOCATION);
        else
          txt_Format(text, TXT_NEV_TRANSPORT_ANKUNFT, to);
      }
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0) {
        if (quick[0] != 0)
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 icon, to->id, -1, 0, quick);
        else
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 icon, to->id, -1, 0, 0);
      }
    }
    e->exSlot = cm_SendExSetHE(3, e);
  }
  d3if_SelectScene(sc, 1);
}

/* 0x555b60, "he_TransportStadtStadt" (its debug text), the leg of the transport event 15 (AIJOB.transport*) of mode 3
   (neither building a home), called by its run handler 0x556600 each round. The cart travels in two stages by
   AIJOB.transportAt. At the start (at == the start's id, not started): in scene 0 the goal's transporter dummy
   (he_RandomTransporter, else its object) gives the point the cart walks to, the cart is looked up in the 0x44
   building's objects (a start of the type 10) or the start's (else gm_FindObjectInst), gets its speed, its place on
   the ground cell of that point (lastPos) and, unless the start is of the type 10, its state 1 and the route from
   the 0x44 building to the start; then it walks to the cell, the scene is selected again and `at` becomes the 0x44
   building. At the 0x44 building: the cart (its objects, else gm_Query 2) records the target of its walk action
   while it walks; idle and not moved (d3_VecEqual within 300.0) or after more than 6 rounds, it has arrived: the
   bit 0x40 is cleared, a goal not of the type 10 gets the cart's state 0 and the route on to the 0x44 building,
   the news 0x1c43 (type 10) / 0x1c44 goes to the event's character unless the transport window shows the goal (or
   a market stall 0x92 .. 0x97 / 0x2db of a type 10 goal), the cart is escorted or the transport is quiet, `at`
   becomes the goal and the event is posted again (cm_SendExSetHE 3); arrived after 6 rounds while still far from
   its last place gives the debug text "character-action not attached but target should be reached" */
void he_TransportStadtStadt(AIJOB *ev) {
  /* clang-format off */
    AIJOB *t = ev;
    AIBLD *guards, *from, *to;
    AIOBJ *tr;
    D3OBJECT *o;
    CHARACTER *ch;
    D3SM *hmap;
    D3OBJECT *bo;
    CHACTION *walk;
    int sc;
    char text[0x400];
    char err[0x400];

    guards = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
    gm_BuildQuery(1, 0, gb_TRANSPORT_UMLAND);
    from = gm_BuildQuery(1, 1, t->transportStart);
    to = gm_BuildQuery(1, 1, t->transportGoal);
    if (t->transportAt == from->id && t->transportStarted == 0) {
        D3VECTOR4 back, pos;

        sc = d3_CurrentScene;
        d3if_SelectScene(0, 1);
        o = he_RandomTransporter(to->object);
        if (o != 0)
            d3_PointToWorld(o, &o->pos, &pos.v);
        else
            d3_PointToWorld(to->object, &to->object->pos, &pos.v);
        if (gm_IsType10(from) != 0)
            tr = gm_Query(guards->objList, 1, 1, t->transportCart);
        else
            tr = gm_Query(from->objList, 1, 1, t->transportCart);
        if (tr == 0)
            tr = gm_FindObjectInst(t->transportCart);
        if (tr != 0) {
            int px, pz;
            float py;

            ch = tr->sceneObj;
            he_SetCartSpeed(ev, tr);
            hmap = ch_GetHMap(ch);
            t->transportStarted = 1;
            d3_GetHeightAt(hmap, &pos.v, &px, &pz, &py);
            t->transportLastPos.x = pos.x;
            t->transportLastPos.y = pos.y;
            t->transportLastPos.z = pos.z;
            if (gm_IsType10(from) == 0) {
                if (from->object != 0) {
                    o = he_RandomTransporter(from->object);
                    if (o != 0)
                        d3_PointToWorld(o, &o->pos, &back.v);
                    else {
                        bo = to->object;
                        back.x = bo->pos.x;
                        back.y = bo->pos.y;
                        back.z = bo->pos.z;
                    }
                }
                cm_SendCartState(tr->objId, 1);
            }
            cm_SendChrWalkTo(tr->objId, px, pz, 0);
            if (gm_IsType10(from) == 0)
                t->transportRoute = cm_SendCartRoute(guards->id, t->transportStart, t->transportCart);
        } else
            gm_Query(0, 2, 7, 1, t->transportCart);
        d3if_SelectScene(sc, 1);
        t->transportAt = guards->id;
        return;
    }
    if (t->transportAt != guards->id)
        return;
    tr = gm_Query(guards->objList, 1, 1, t->transportCart);
    if (tr == 0)
        tr = gm_Query(0, 2, 7, 1, t->transportCart);
    if (tr != 0) {
        ch = tr->sceneObj;
        he_SetCartSpeed(ev, tr);
        walk = ch->actions;
        if (walk != 0 && walk->type == 0x2d) {
            t->transportLastPos.x = walk->u.walk.tpos.x;
            t->transportLastPos.y = walk->u.walk.tpos.y;
            t->transportLastPos.z = walk->u.walk.tpos.z;
        }
        if (ch->actions == 0 && (d3_VecEqual(&ch->obj->pos, &t->transportLastPos, 300.0f) != 0 || t->transportRounds > 6)) {
            cm_SendSetField(tr->objId, 0x13, 1, 0, 0x40);
            if (gm_IsType10(to) == 0) {
                cm_SendCartState(tr->objId, 0);
                t->transportRoute = cm_SendCartRoute(to->id, guards->id, t->transportCart);
            }
            if (gm_IsType10(to) != 0)
                txt_Format(text, TXT_NEV_TRANSPORT_STADTLOCATION);
            else
                txt_Format(text, TXT_NEV_TRANSPORT_ANKUNFT, to);
            if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow
                 || (ai_PlayerBuilding != to
                     && (gm_IsType10(to) == 0 || sv_PanelShown == 0
                         || (ai_PlayerBuilding != to
                             && (gm_IsType10(to) == 0
                                 || ((sv_PanelShown->type < 0x92 || sv_PanelShown->type > 0x97) && sv_PanelShown->type != ob_MARKTSTAND_OKKULT))))))
                && (tr->flags20 & 1) == 0 && t->transportQuiet == 0) {
                AIOBJ *mo = gm_BuildingMainObject(to);

                if (mo != 0)
                    he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, tr->objId, text, 0, 0x608, to->id, mo->objId, 0, 0);
                else
                    he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, tr->objId, text, 0, 0x608, to->id, -1, 0, 0);
            }
            t->transportAt = t->transportGoal;
            ev->exSlot = cm_SendExSetHE(3, ev);
            if (ch->actions == 0 && t->transportRounds > 6 && d3_VecEqual(&ch->obj->pos, &t->transportLastPos, 100.0f) == 0)
                sprintf(err, "he_TransportStadtStadt(): character-action not attached but target should be reached : %s",
                        txt_Ptrs[TXT_GEB_KEIN_GEBAEUDE_NAME + to->type * 14]);
        }
    } else {
        __asm int 3                                     /* the original traps here and repeats the query */
        gm_Query(0, 2, 7, 1, t->transportCart);
    }
  /* clang-format on */
}

/* 0x556080, the leg of the transport event 15 (AIJOB.transport*) of mode 4 (both buildings homes), called by its run
   handler 0x556600 each round: the cart (gm_FindObjectInst; none: nothing) gets its speed (he_SetCartSpeed). The
   first round stops it, sends it to the goal ("Trans") and gives it the route from the 0x44 building to the start
   (cm_SendCartRoute). Later rounds, once the cart is at the goal's door (sv_IsCartAtDoor): the route on from the
   goal to the 0x44 building, the cart moves into the goal's scene universe at "dummy_TRANSPORTER_ENTRY", which is
   selected; with a transporter dummy and a height map there it walks to the ground cell of `pos` (the original
   never sets pos: no d3_PointToWorld here, unlike the other legs); its bit 0x40 is cleared and the arrival news
   goes out as in he_TransportToHome (0x1c3b / 0x1c3d / 0x1c3f / 0x1c43 / 0x1c44 with the quick jumps
   "_NACHRICHTEN_HS_56" .. "_60"), the event is posted again (cm_SendExSetHE 3). Not at the door after more than
   16 rounds with the cart's character idle: it is sent to the goal again and the rounds start over. The scene
   selected at the start is selected again at the end */
void he_TransportHomeHome(AIJOB *e) {
  AIJOB *t = e;
  AIBLD *guards, *from, *to;
  AIBTYPE *bt;
  AIOBJ *tr;
  CHARACTER *ch;
  D3VECTOR4 pos;
  int sc, u, px, pz;
  float py;
  char quick[0x104];
  char text[0x400];

  guards = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
  gm_BuildQuery(1, 0, gb_TRANSPORT_UMLAND);
  from = gm_BuildQuery(1, 1, t->transportStart);
  to = gm_BuildQuery(1, 1, t->transportGoal);
  sc = d3_CurrentScene;
  tr = gm_FindObjectInst(t->transportCart);
  if (tr == 0)
    return;
  he_SetCartSpeed(e, tr);
  if (t->transportStarted == 0) {
    cm_SendChrStop(tr->objId);
    cm_SendChrGotoBuilding(tr->objId, to->id, -1, 0, 1, "Trans");
    t->transportRoute = cm_SendCartRoute(guards->id, from->id, tr->objId);
    t->transportStarted = 1;
  } else if (sv_IsCartAtDoor(tr, to) != 0) {
    t->transportRoute = cm_SendCartRoute(to->id, guards->id, tr->objId);
    cm_RequestChrMoveToUniverse(tr->objId, to->id, -1,
                                "dummy_TRANSPORTER_ENTRY");
    u = init_BuildingSceneUniverse(to);
    d3if_SelectScene(u, 1);
    if (he_RandomTransporter(0) != 0 && d3_Scenes_afa5[u].hmap != 0 &&
        d3_GetHeightAt(d3_Scenes_afa5[u].hmap, &pos.v, &px, &pz, &py) != 0)
      cm_SendChrWalkTo(tr->objId, px, pz, u);
    cm_SendSetField(tr->objId, 0x13, 1, 0, 0x40);
    if (to->type == gb_KONTOR) {
      txt_Format(text, TXT_NEV_TRANSPORT_FERNHANDEL_FREMDE_STADT, 1,
                 TXT_NEV_TRANSPORT_ISTSIND,
                 ai_PlayerSlotsArr[to->playerSlot].name);
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                               0x609, to->id, -1, 0, "_NACHRICHTEN_HS_59");
    } else if (from->type == gb_KONTOR) {
      txt_Format(text, TXT_NEV_TRANSPORT_FERNHANDEL_ZU_HAUSE, 1,
                 TXT_NEV_TRANSPORT_ISTSIND,
                 ai_PlayerSlotsArr[from->playerSlot].name, to->owner, to);
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                               0x609, to->id, -1, 0, "_NACHRICHTEN_HS_60");
    } else {
      bt = &ai_BTypesPtr[to->type];
      if (to->type == gb_WALDSTUECK)
        strcpy(quick, "_NACHRICHTEN_HS_58");
      else if (to->type == gb_STEINBRUCH)
        strcpy(quick, "_NACHRICHTEN_HS_57");
      else if (to->type == gb_MINE)
        strcpy(quick, "_NACHRICHTEN_HS_56");
      else
        quick[0] = 0;
      if (bt->kind != gt_FRIEDHOF && bt->kind != gt_ZIGEUNERLAGER)
        txt_Format(text, TXT_NEV_TRANSPORT_UMLAND_AUSSENLOCATION, 1,
                   TXT_NEV_TRANSPORT_ISTSIND, to->owner, to);
      else if (gm_IsType10(to) != 0)
        txt_Format(text, TXT_NEV_TRANSPORT_STADTLOCATION);
      else
        txt_Format(text, TXT_NEV_TRANSPORT_ANKUNFT, to);
      if ((sv_Frames[sv_FrameDepth].cb != ai_TransportWindow ||
           ai_FallbackBuilding != to) &&
          (tr->flags20 & 1) == 0 && t->transportQuiet == 0) {
        if (quick[0] != 0)
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 0x609, to->id, -1, 0, quick);
        else
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, tr->objId, text, 0,
                                 0x609, to->id, -1, 0, 0);
      }
    }
    e->exSlot = cm_SendExSetHE(3, e);
  } else if (t->transportStarted != 0 && t->transportRounds > 0x10) {
    ch = tr->sceneObj;
    if (ch != 0 && ch->actions == 0) {
      cm_SendChrGotoBuilding(tr->objId, to->id, -1, 0, 1, "Trans");
      t->transportRounds = 0;
    }
  }
  d3if_SelectScene(sc, 1);
}
/* 0x556600, "he_RunTransport" (its debug text), the run handler of the transport event 15 (AIJOB.transport*; registered
   with he_AllocTransport). A posted record (opts 2) waits for its cm slot. Without the 0x44 / 0x45 buildings, the
   start or the goal the stage becomes -1; without the cart the event is freed. By AIJOB.stage:
   -2: the event goes to the player's character (he_SetEventChar) and on to the stage 1 (the cart at the 0x44
       building or the start) or -1 (at the goal).
   -1: the end: the cart (gm_Query 2) is damaged (-2, three times in four) and the event's window closed (a posted
       record), its bit 0x40 and its job cleared, the event freed.
    0: due one second later, posted with the next stage.
    1: once due and the cart's route sent (a failed route: stage -1), the leg of the mode (he_TransportFromHome /
       ToHome / StadtStadt / HomeHome) runs, the rounds count up and the next round is due in 5 minutes. In the 5th
       round a random 0 .. 29 above the cart's fill rattles it (news 0x1c46 with the good, cm_SendFreeObject) and ends
       the transport; from then on, once, the weather (snow -15, rain -10) and the skill of the cart's building
       (+100) give the chance that the cart arrives undamaged: else it is damaged (-10, the news 0x1c45 to a player
       owner of an unescorted cart) and slowed (weatherStage 2), else weatherStage 1.
    2: once the route is sent: the sys message 4 for the goal one second later, the cart noise "Karrenrumpeln_r"
       when the player looks at the goal, posted with the stage 3.
    3: a quiet transport goes on to the stage 4, else to -1.
    4: the cart unloads at its point for the player slot of a kind 0x47 goal (else the own player), stage 5.
    5: at the building of the cart's route point that takes the load (ai_IsBuildingOpen) the cart hands it over
       (rt_LoadAtPoint) and the transport ends (-1); no such point: -1; else it waits 15 minutes */
void he_RunTransport(AIJOB *e) {
  AIJOB *t = e;
  AIBLD *guards, *market, *from, *to, *b;
  AIOBJ *tr, *c;
  RTPOINT *p;
  HESOLDMSG m;
  int mode;
  char pl;
  float chance;
  char text[0x400];

  if ((e->opts & 2) != 0 && e->exSlot != -1) {
    if (cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
      return;
    e->exSlot = -1;
  }
  guards = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
  market = gm_BuildQuery(1, 0, gb_TRANSPORT_UMLAND);
  from = gm_BuildQuery(1, 1, t->transportStart);
  to = gm_BuildQuery(1, 1, t->transportGoal);
  if (guards == 0 || from == 0 || to == 0 || market == 0)
    e->stage = -1;
  tr = gm_FindObjectInst(t->transportCart);
  if (tr == 0) {
    he_FreeEvent(e);
    return;
  }
  switch (e->stage) {
  case 0:
    if ((e->opts & 2) == 0)
      return;
    t->transportSlotE8 = -1;
    gm_AddTime(&e->end, 0, 0, 1);
    e->exSlot = cm_SendExSetHE(e->stage + 1, e);
    return;
  case 1: {
    AIOBJ *o;

    if ((e->opts & 2) == 0)
      return;
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    if (t->transportRoute != -1 && cm_GetSlotState(t->transportRoute) == CM_SLOT_PENDING)
      return;
    if (t->transportRoute != -1 && cm_GetSlotState(t->transportRoute) == CM_SLOT_REFUSED) {
      e->exSlot = cm_SendExSetHE(-1, e);
      break;
    }
    t->transportRoute = -1;
    mode = t->transportMode;
    if (mode == 2)
      he_TransportFromHome(e);
    else if (mode == 1)
      he_TransportToHome(e);
    else if (mode == 3)
      he_TransportStadtStadt(e);
    else if (mode == 4)
      he_TransportHomeHome(e);
    else
      err_Message("he_RunTransport: invalid type!");
    t->transportRounds++;
    e->clock60 = ai_Time_rec;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 5, 0);
    if (t->transportRounds == 5) {
      gm_FindById(0, &o, 0, t->transportCart);
      if (util_Random(0x1e) > o->fill) {
        txt_Format(text, TXT_NEV_TRANSPORT_ZERSTOERT, o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec, 0);
        cm_SendFreeObject(o->objId);
        e->exSlot = cm_SendExSetHE(-1, e);
        return;
      }
    }
    if (t->transportWeatherStage != 0 || t->transportRounds < 5)
      return;
    chance = 0;
    gm_FindById(0, &o, 0, t->transportCart);
    b = gm_FindBuildingById(o->bldId);
    if (b != 0)
      chance = gm_BuildingSkill(b, 2, 1) + 100.0f;
    if (d3t_SnowfallCurrent != 0 && d3t_SnowfallCurrent->count > 100)
      chance -= 15.0f;
    else if (d3t_RainCur != 0 && d3t_RainCur->count > 200)
      chance -= 10.0f;
    if (util_Random(0x69) > o->fill * (float)(chance * 0.01)) {
      if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
          (o->flags20 & 1) == 0) {
        txt_Format(text, TXT_NEV_TRANSPORT_PANNE);
        he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x608, 0);
      }
      gm_ChangeObjektZustand(o->objId, -10);
      t->transportWeatherStage = 2;
      return;
    }
    t->transportWeatherStage = 1;
    return;
  }
  case 2:
    if (!e->opts & 2) /* the original's test: `!` before `&`, never true */
      return;
    if (t->transportRoute != -1 && cm_GetSlotState(t->transportRoute) == CM_SLOT_PENDING)
      return;
    t->transportRoute = -1;
    gm_BuildQuery(1, 1, t->transportGoal);
    m.due = ai_Time_rec;
    gm_AddTime(&m.due, 0, 0, 1);
    b = gm_BuildQuery(1, 1, t->transportGoal);
    m.sold.bld = b->id;
    cm_SendExSysMessage(CMSYS_BUILDING_SCENE, &m);
    if (ai_PlayerBuilding == b || ai_FallbackBuilding == b)
      sb_PlaySample(snd_TransportBank, "Karrenrumpeln_r", 1, 0x3f, 0x7f, 0, 0);
    e->exSlot = cm_SendExSetHE(3, e);
    return;
  case 3:
    if ((e->opts & 2) == 0)
      return;
    if (t->transportQuiet != 0)
      e->exSlot = cm_SendExSetHE(4, e);
    else
      e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 4:
    if ((e->opts & 2) == 0)
      return;
    pl = ai_OwnPlayer;
    b = gm_BuildQuery(1, 1, t->transportGoal);
    if (b->type == gb_KONTOR)
      pl = (char)b->playerSlot;
    rt_UnloadAtPoint(tr, pl);
    e->exSlot = cm_SendExSetHE(5, e);
    return;
  case 5:
    if ((e->opts & 2) == 0)
      return;
    p = rt_PointAt(tr->route, tr->routeIdx);
    if (p == 0 || (b = gm_FindBuildingById(p->buildingId)) == 0) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (ai_IsBuildingOpen(b, 0, 0) != 0) {
      pl = ai_OwnPlayer;
      if (b->type == gb_KONTOR)
        pl = (char)b->playerSlot;
      rt_LoadAtPoint(tr, pl);
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0xf, 0);
    return;
  case -2:
    he_SetEventChar(e, ai_PlayerChar->id);
    if (t->transportAt == guards->id)
      e->exSlot = cm_SendExSetHE(1, e);
    else if (t->transportAt == to->id)
      e->exSlot = cm_SendExSetHE(-1, e);
    else if (t->transportAt == from->id)
      e->exSlot = cm_SendExSetHE(1, e);
    return;
  case -1:
    c = gm_Query(0, 2, 7, 1, t->transportCart);
    if ((e->opts & 2) != 0 && c != 0) {
      if (util_Random(100) > 75)
        gm_ChangeObjektZustand(c->objId, -2);
      if (t->transportSlotE8 != -1)
        d2_RemoveWindow(t->transportSlotE8);
    }
    if (c != 0) {
      c->job24 = 0;
      c->flags13 &= ~0x40;
    }
    he_FreeEvent(e);
    return;
  }
}

/* 0x556dc0, the allocation handler of the event 16 (AIJOB.cartRepair*; run by 0x556ed0): the work ends `per` minutes per
   point after the start (done), the event is due one second after the start; a cart already under such work (flags13
   bit 0x20) frees the event, else it gets the bit (cm_SendSetField 0x13); the clock60 starts now and the cart's byte
   +0x12 is to rise by `points`, to 100 at most (target). Reasoned: a repair of the cart (its run handler changes
   the object's state, gm_ChangeObjektZustand, and the transport damages the same byte) */
void he_AllocCartRepair(AIJOB *e) {
  AIJOB *r = e;
  AIOBJ *o = 0;

  r->cartRepairDone = e->start;
  gm_AddTime(&r->cartRepairDone, 0, r->cartRepairPer * r->cartRepairPoints, 0);
  e->end = e->start;
  gm_AddTime(&e->end, 0, 0, 1);
  gm_FindById(0, &o, 0, r->cartRepairCart);
  if (o != 0) {
    if ((o->flags13 & 0x20) != 0) {
      he_FreeEvent(e);
      return;
    }
    cm_SendSetField(o->objId, 0x13, 1, 0x20, 0);
  }
  e->clock60 = ai_Time_rec;
  r->cartRepairTarget = o->fill + r->cartRepairPoints >= 100
                            ? 100
                            : o->fill + r->cartRepairPoints;
}
/* 0x556ed0, the run handler of the event 16 (AIJOB.cartRepair*; allocated by he_AllocCartRepair), by AIJOB.stage:
   0: the cart (gm_Query 2; gone: the event is freed) below its target gets the minutes since the last round /
      `per` points (gm_ChangeObjektZustand) and the next round is due in 2 * per minutes; at the target the next
      stage. The clock60 is set to now.
   1: done: with `notify` the news 0x1c49 (the cart's good) goes to the event's character with the quick jump
      "_NACHRICHTEN_HS_55" to the main object of the building (AIJOB.from); the cart's bit 0x20 is cleared, its byte
      +0x12 set to the target (a field delta) and the event freed.
   -2 / -1: cancelled: the cart's bit 0x20 is cleared and the event freed */
void he_RunCartRepair(AIJOB *e) {
  AIJOB *r = e;
  AIOBJ *o = 0, *q;
  int mins;
  char v;
  char text[0x80];

  switch (e->stage) {
  case 0:
    mins = gm_MinutesBetween(&e->clock60, &ai_Time_rec);
    o = gm_Query(0, 2, 7, 1, r->cartRepairCart);
    if (o == 0) {
      o = gm_Query(0, 2, 7, 1, r->cartRepairCart);
      he_FreeEvent(e);
      return;
    }
    if (o->fill < r->cartRepairTarget) {
      gm_ChangeObjektZustand(r->cartRepairCart, mins / r->cartRepairPer);
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, r->cartRepairPer * 2, 0);
    } else
      e->stage++;
    e->clock60 = ai_Time_rec;
    return;
  case 1:
    gm_FindById(0, &o, 0, r->cartRepairCart);
    if (r->cartRepairNotify != 0) {
      txt_Format(text, TXT_NEV_KARREN_REPARATUR_FERTIG, o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      q = gm_BuildingMainObject(gm_FindBuildingById(e->from));
      if (q != 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                               e->from, q->objId, 0, "_NACHRICHTEN_HS_55");
      else
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                               e->from, -1, 0, "_NACHRICHTEN_HS_55");
    }
    cm_SendSetField(o->objId, 0x13, 1, 0, 0x20);
    v = (char)r->cartRepairTarget;
    cm_BeginFieldBlock(o, o->objId);
    cm_AddFieldDelta(1, 1, 0x12, &v);
    cm_SendFieldDeltas();
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    gm_FindById(0, &o, 0, r->cartRepairCart);
    if (o != 0)
      cm_SendSetField(o->objId, 0x13, 1, 0, 0x20);
    he_FreeEvent(e);
    return;
  }
}
/* 0x557160, the allocation handler of the message box event 17 (AIJOB.msgBox*): state 0 and no voice; a character
   that is not a player character (kind 6) frees the record at once */

void he_AllocMessageBox(AIJOB *ev) {
  AIJOB *m = ev;

  ev->stage = 0;
  m->msgBoxVoice = 0;
  if (ai_Chars[ev->chr].kind != AICHAR_PLAYER)
    he_FreeEvent(ev);
}

/* 0x557190, the run handler of the message box event 17 (AIJOB.msgBox*; allocated by he_AllocMessageBox), only for the player's
   own character while a game runs. Stage 0 opens the event window by the flavour flags: 2 a quick jump
   ("misc\EventMessagebox_QJ", with 1 "_QJ_BIG"; the news 0x1ba2 when the player stands at that building and its
   object, else 0x1ba1), 1 "misc\EventMessagebox_BIG" / 0x20 "misc\EventMsgbox_History" (news 0x1ba3), 4
   "misc\EventMessagebox_Cutscenes", 0x40 "misc\EventMessagebox_Help", else "misc\EventMessagebox" (news 0x7d); no
   window: the event is freed. The text goes into the form 0, the sound "NeueMessage_s_01" plays (game state not 2),
   8 activates the window, 0x10 speaks the text after the text's NUL (snd_QueueVoice); the box stays 24 hours for a
   cutscene, else 8 (16 when that ends before 6 o'clock). Stage 1: a cutscene box follows its party (gone: -1; due
   and running: done, unless a quick jump's party is flagged 0x10; due and not running: the player leaves it, -1);
   other boxes end when due. A click on the window: 0 carries the quick jump out (sv_SelectPanelObject on the
   building and object), 1 (or the slot confirmed) dismisses it and leaves a cutscene's party; both stop the voice,
   unpause a help box and close the window. Stages -2 / -1 stop the voice, unpause and close it */
void he_RunMessageBox(AIJOB *e) {
  AIJOB *m = e;
  AIBLD *bld;
  G28REC *p;
  char speak[0x80];

  if (ai_PlayerId != e->chr || ai_GameState == 0)
    return;
  switch (e->stage) {
  case 0:
    if ((m->msgBoxFlags & 2) != 0) {
      bld = 0;
      if ((m->msgBoxFlags & 1) != 0)
        he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox_QJ_BIG", m->msgBoxPic);
      else
        he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox_QJ", m->msgBoxPic);
      if (e->slot == 0) {
        he_FreeEvent(e);
        return;
      }
      if (ai_PlayerBuilding != 0)
        bld = ai_PlayerBuilding;
      else if (ai_FallbackBuilding != 0)
        bld = ai_FallbackBuilding;
      d2_SetForm(e->slot->win, 1);
      if (bld != 0 && bld->id == m->msgBoxBld && m->msgBoxSel == 0 &&
          ((sv_PanelShown != 0 && sv_PanelShown->objId == m->msgBoxObj) ||
           m->msgBoxObj == -1))
        io_PrintText(TXT_NEV_DANKE);
      else
        io_PrintText(TXT_NEV_DORTHIN);
    } else if ((m->msgBoxFlags & 1) != 0) {
      he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox_BIG", m->msgBoxPic);
      if (e->slot != 0) {
        d2_SetForm(e->slot->win, 1);
        io_PrintText(TXT_NEV_WEITER);
      }
    } else if ((m->msgBoxFlags & 0x20) != 0) {
      he_OpenEventSlot(e, 0, 0, "misc\\EventMsgbox_History", m->msgBoxPic);
      if (e->slot != 0) {
        d2_SetForm(e->slot->win, 1);
        io_PrintText(TXT_NEV_WEITER);
      }
    } else if ((m->msgBoxFlags & 4) != 0) {
      he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox_Cutscenes",
                       m->msgBoxPic);
    } else if ((m->msgBoxFlags & 0x40) != 0) {
      he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox_Help", m->msgBoxPic);
    } else {
      he_OpenEventSlot(e, 0, 0, "misc\\EventMessagebox", m->msgBoxPic);
      if (e->slot != 0) {
        d2_SetForm(e->slot->win, 1);
        io_PrintText(TXT_BUTTON_WEITER);
      }
    }
    if (e->slot == 0) {
      he_FreeEvent(e);
      return;
    }
    d2_CentreViewWindows(e->slot->win);
    d2_SetForm(e->slot->win, 0);
    io_PrintText((intptr_t)"%s", e->text);
    if (ai_GameState != 2)
      sb_PlaySample(snd_SystemBank, "NeueMessage_s_01", 1, 0x3f, 0x7f, 0, 0);
    if ((m->msgBoxFlags & 8) != 0)
      he_ActivateSlot(e->slot);
    if ((m->msgBoxFlags & 0x10) != 0) {
      char *s = e->text + strlen(e->text) + 1;

      memcpy(speak, s, strlen(s) + 1);
      m->msgBoxVoice = snd_QueueVoice(-7, 0, speak, 0, 0x7d0);
    }
    e->start = ai_Time_rec;
    e->end = ai_Time_rec;
    if ((m->msgBoxFlags & 4) != 0)
      gm_AddTime(&e->end, 0x18, 0, 0);
    else {
      gm_AddTime(&e->end, 8, 0, 0);
      if (e->end.hour < 6)
        gm_AddTime(&e->end, 8, 0, 0);
    }
    e->stage++;
    return;
  case 1:
    if ((m->msgBoxFlags & 4) != 0) {
      p = cm_PartyById(m->msgBoxParty);
      if (p == 0)
        e->stage = -1;
      else if (gm_CompareTime(&ai_Time_rec, &p->time) > 0) {
        if ((p->flags & 0x80) != 0) {
          if ((m->msgBoxFlags & 2) == 0 || m->msgBoxBld == -1 ||
              (p->flags & 0x10) == 0)
            p->done = 1;
          he_ReleaseSlot(e);
          he_FreeEvent(e);
          return;
        }
        if ((ai_GameFlags & GAME_SINGLE) != 0)
          cm_RemovePartyMember(m->msgBoxParty, ai_Chars[ai_PlayerId].netId);
        else if ((ai_GameFlags & GAME_NETWORK) != 0)
          cm_SendLeaveParty(m->msgBoxParty, ai_Chars[ai_PlayerId].netId);
        e->stage = -1;
      }
    } else if (gm_CompareTime(&ai_Time_rec, &e->end) > 0) {
      if ((m->msgBoxFlags & 0x40) != 0 && (ai_GameFlags & GAME_NETWORK) == 0)
        tb_Paused = 0;
      he_ReleaseSlot(e);
      he_FreeEvent(e);
      return;
    }
    if (e->slot == 0)
      return;
    if (gfx_ClickedForm != e->slot->win &&
        (he_SlotConfirmed == 0 || he_ActiveSlot != e->slot))
      return;
    if (d2_ClickId != -1 ||
        (he_SlotConfirmed != 0 && he_ActiveSlot == e->slot)) {
      if (d2_ClickId != D2CLICK_TEXT) {
        if (d2_ClickId == 1 || he_SlotConfirmed != 0) {
          if ((m->msgBoxFlags & 4) != 0 &&
              (p = cm_PartyById(m->msgBoxParty)) != 0) {
            if ((p->flags & 0x80) != 0) {
              if ((m->msgBoxFlags & 2) == 0 || m->msgBoxBld == -1 ||
                  (p->flags & 0x10) == 0)
                p->done = 1;
            } else if ((ai_GameFlags & GAME_SINGLE) != 0)
              cm_RemovePartyMember(m->msgBoxParty, ai_Chars[ai_PlayerId].netId);
            else if ((ai_GameFlags & GAME_NETWORK) != 0)
              cm_SendLeaveParty(m->msgBoxParty, ai_Chars[ai_PlayerId].netId);
          }
          if ((m->msgBoxFlags & 0x10) != 0 && m->msgBoxVoice != 0) {
            sb_Stop(m->msgBoxVoice, 0);
            m->msgBoxVoice = 0;
          }
          if ((m->msgBoxFlags & 0x40) != 0 && (ai_GameFlags & GAME_NETWORK) == 0)
            tb_Paused = 0;
          if (dm_L.lclick != 0) {
            di_GuiClick = 1;
            di_ClearButtons();
          }
          he_ReleaseSlot(e);
          he_FreeEvent(e);
        }
        he_SlotConfirmed = 0;
      } else {
        if ((m->msgBoxFlags & 4) != 0) {
          p = cm_PartyById(m->msgBoxParty);
          if ((m->msgBoxFlags & 2) == 0 || m->msgBoxBld == -1 ||
              (p->flags & 0x10) == 0)
            p->done = 1;
        }
        if ((m->msgBoxFlags & 2) != 0) {
          bld = gm_BuildQuery(1, 1, m->msgBoxBld);
          if (bld == 0)
            return;
          sv_SelectPanelObject(bld, m->msgBoxObj, &m->msgBoxSel);
        }
        if ((m->msgBoxFlags & 0x10) != 0 && m->msgBoxVoice != 0) {
          sb_Stop(m->msgBoxVoice, 0);
          m->msgBoxVoice = 0;
        }
        if ((m->msgBoxFlags & 0x40) != 0 && (ai_GameFlags & GAME_NETWORK) == 0)
          tb_Paused = 0;
        if (dm_L.lclick != 0) {
          di_GuiClick = 1;
          di_ClearButtons();
        }
        he_ReleaseSlot(e);
        he_FreeEvent(e);
        return;
      }
    }
    return;
  case -2:
  case -1:
    if ((m->msgBoxFlags & 0x10) != 0 && m->msgBoxVoice != 0) {
      sb_Stop(m->msgBoxVoice, 0);
      m->msgBoxVoice = 0;
    }
    if ((m->msgBoxFlags & 0x40) != 0 && (ai_GameFlags & GAME_NETWORK) == 0)
      tb_Paused = 0;
    he_ReleaseSlot(e);
    he_FreeEvent(e);
    return;
  }
}

/* 0x5578a0, the run handler of the slot order event 18 (AIJOB.slotOrder*, the type 0x12 message ai_BuySlots posts;
   allocated by he_AllocSlotOrderStore). Stage 0 goes on to 1. Stage 1, once due: with the workshop object (gm_FindById) and
   the event's building (AIJOB.from; either gone: the event is freed), one slot a round is added: of the first
   kind (lvl1c) while add1c lasts, then of the second (lvl1d) while add1d lasts, each only below the building
   type's limit (AIBTYPE.min0 / min1; an object of type 0x116 has max116 for both), as a field delta of 1. Both
   counts done: the news 0x1bba (the building) goes to the event's character with the quick jump to the
   building's main object (icon 0x5f6, 0x60b for a master's character with flags1b4 bit 0) and the event is freed;
   else the next round is due in 15 minutes. Stages -2 / -1 free the event */
void he_RunSlotOrder(AIJOB *e) {
  AIJOB *s = e;
  AIOBJ *o, *q;
  AIBLD *b;
  AIBTYPE *bt;
  AICHAR *m;
  int one, lim0, lim1, tid;
  char text[0x400];

  switch (e->stage) {
  case 0:
    e->stage++;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    gm_FindById(0, &o, 0, s->slotOrderObj);
    if (o == 0)
      break;
    one = 1;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0)
      break;
    bt = &ai_BTypesPtr[b->type];
    if (o->type != ob_LAGERFLAECHE_ALLGEMEIN) {
      lim0 = bt->min0;
      lim1 = bt->min1;
    } else {
      lim0 = bt->max116;
      lim1 = lim0;
    }
    if (s->slotOrder1c > 0) {
      s->slotOrder1c--;
      if (o->lvl1c < lim0) {
        cm_BeginFieldBlock(o, o->objId);
        cm_AddFieldValues(1, 1, (char *)&o->lvl1c - cm_FieldObject, &one);
        cm_SendFieldDeltas();
      }
    } else if (s->slotOrder1d > 0) {
      s->slotOrder1d--;
      if (o->lvl1d < lim1) {
        cm_BeginFieldBlock(o, o->objId);
        cm_AddFieldValues(1, 1, (char *)&o->lvl1d - cm_FieldObject, &one);
        cm_SendFieldDeltas();
      }
    }
    if (s->slotOrder1d == 0 && s->slotOrder1c == 0) {
      tid = 0x5f6;
      b = gm_BuildQuery(1, 1, e->from);
      if (b == 0)
        break;
      m = gm_FindCharacterByMaster(b);
      if (m != 0 && (m->flags1b4 & 1) != 0)
        tid = 0x60b;
      q = gm_BuildingMainObject(b);
      txt_Format(text, TXT_NEV_LAGER_SLOT, b);
      if (q != 0)
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, tid, b->id,
                               q->objId, 0, 0);
      else
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, tid, b->id,
                               -1, 0, 0);
      he_FreeEvent(e);
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0xf, 0);
    return;
  case -2:
  case -1:
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x557b30, the allocation handler shared by the slot order event 18 and the store extension event 19: the due
   clock (AIJOB.end) starts as the start clock, two hours later */

void he_AllocSlotOrderStore(AIJOB *e) {

  e->end = e->start;
  gm_AddTime(&e->end, 2, 0, 0);
}
/* 0x557b70, the run handler of the store extension event 19 (AIJOB.storeExt*; allocated by he_AllocSlotOrderStore, its debug
   name "he_RunLagerErweitern"). Stage 0 goes on to 1. Stage 1, once due: the store object (gm_FindById; gone: the
   text "Wrong LagerID" and the event is freed) gets one more unit of capacity (AIOBJ.count + 1, a field delta of
   4 bytes); while rounds are left the next one is due in 15 minutes, after the last the news 0x1bbb (the event's
   building, AIJOB.from) goes to the event's character with the quick jump to the building's main object (icon
   0x606, 0x60b for a master's character with flags1b4 bit 0) and the event is freed. Stages -2 / -1 free the
   event */
void he_RunStoreExtension(AIJOB *e) {
  AIJOB *x = e;
  AIOBJ *o, *q;
  AIBLD *b;
  AICHAR *m;
  int one, tid;
  char text[0x400];

  switch (e->stage) {
  case 0:
    e->stage++;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    one = 1;
    gm_FindById(0, &o, 0, x->storeExtObj);
    if (o != 0) {
      cm_BeginFieldBlock(o, o->objId);
      cm_AddFieldValues(4, 1, (char *)&o->count - cm_FieldObject, &one);
      cm_SendFieldDeltas();
      if (--x->storeExtRounds <= 0) {
        tid = 0x606;
        b = gm_BuildQuery(1, 1, e->from);
        if (b == 0)
          break;
        m = gm_FindCharacterByMaster(b);
        if (m != 0 && (m->flags1b4 & 1) != 0)
          tid = 0x60b;
        q = gm_BuildingMainObject(b);
        txt_Format(text, TXT_NEV_LAGER_KAPAZITAET, b);
        if (q != 0)
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, tid,
                                 b->id, q->objId, 0, 0);
        else
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, tid,
                                 b->id, -1, 0, 0);
        he_FreeEvent(e);
        return;
      } else {
        e->end = ai_Time_rec;
        gm_AddTime(&e->end, 0, 0xf, 0);
      }
    } else {
      err_Message("he_RunLagerErweitern():Wrong LagerID...");
      he_FreeEvent(e);
    }
    return;
  case -2:
  case -1:
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x557d70, the allocation handler of the herb gathering event 20 (AIJOB.herbs*): every gatherer id (AIJOB.ids, AIJOB.herbsN
   of them) that exists is moved to the event's group (sv_MoveToGroup); with none the event is freed, else stage 1
   and due in 5 minutes */

void he_AllocHerbGathering(AIJOB *e) {
  AIJOB *h = e;
  AICHAR *p;
  int i, any = 0;

  for (i = 0; i < h->herbsN; i++) {
    p = gm_FindChar(e->ids[i]);
    if (p != 0) {
      any |= 1;
      sv_MoveToGroup(0, 0, p->id, e);
    }
  }
  if (any == 0) {
    he_FreeEvent(e);
    return;
  }
  e->end = ai_Time_rec;
  e->stage = 1;
  gm_AddTime(&e->end, 0, 5, 0);
}

/* 0x557e20, the run handler of the herb gathering event 20 (AIJOB.herbs*; allocated by he_AllocHerbGathering, which gathers the
   group). Outside the day hours of the season (gm_DayStartHours .. gm_DayEndHours) it waits 5 minutes, except when
   cancelled; without the event's character it is freed. Stage 1: the nearest building of type 0xb to the event's
   building (AIJOB.from, by the 3D distance of their objects; none: cancelled) becomes the field and the gatherers
   are sent there ("Kr\344uter"). Stage 2: once all are at its door, the next stage in 10 minutes. Stage 3: they are
   sent back to the room; none left: freed. Stage 4: once all are home they leave the group and the harvest
   ((9 + random 6) per gatherer, times 1 + the building's skill 0x1e (type kind ' ') or 0xb / 90, halved in season 3
   without the building's flag 0x2000) goes into the building's store object 0x2a (gm_FreeCapacity, sold to the
   own player by cm_SendExSellObject); the news 0x1802 + 0x1803 (or 0x1804 for nothing) goes to the character of
   kind 6 / 7 unless its master has flags1b4 bit 0. Stages -2 / -1 send the gatherers back and free the event */
void he_RunHerbGathering(AIJOB *e) {
  AIJOB *h = e;
  AIBLD *nearest;
  int season;
  char text[0x400], line[0x200];

  season = gm_ClockSeason(&ai_Time_rec);
  nearest = 0;
  if (!(gm_DayEndHours[season] <= (float)ai_Time_rec.hour ||
        (float)ai_Time_rec.hour < gm_DayStartHours[season]) ||
      e->stage == -1 || e->stage == -2) {
    if (e->chr != 0xffff && e->netId != -1) {
      switch (e->stage) {
      case 1: {
        float best, d, dx, dy, dz;
        D3VECTOR4 pos, at;
        D3OBJECT *obj;
        AIBLD *b, *f;
        int i;

        b = gm_BuildQuery(1, 1, e->from);
        if (b != 0) {
          best = 1e8f;
          obj = b->object;
          d3_PointToWorld(obj, &obj->pos, &at.v);
          for (f = gm_BuildQuery(1, 5, gt_WALDSTUECK); f != 0; f = gm_BuildNext()) {
            obj = f->object;
            d3_PointToWorld(obj, &obj->pos, &pos.v);
            dx = pos.x - at.x;
            dy = pos.y - at.y;
            dz = pos.z - at.z;
            d = (float)sqrt(dx * dx + dy * dy + dz * dz);
            if (d < best) {
              best = d;
              nearest = f;
            }
          }
        }
        if (nearest == 0) {
          e->stage = -1;
          return;
        }
        h->herbsField = nearest->id;
        for (i = 0; i < h->herbsN; i++) {
          if (gm_FindChar(e->ids[i]) != 0) {
            cm_SendChrStop(e->ids[i]);
            cm_SendChrGotoBuilding(e->ids[i], nearest->id, -1, 0, 0,
                                   "Kr\344uter");
          }
        }
        e->stage++;
        return;
      }
      case 2: {
        AIBLD *f;
        AICHAR *c;
        int i;

        f = gm_BuildQuery(1, 1, h->herbsField);
        if (f == 0) {
          e->stage = -1;
          return;
        }
        for (i = 0; i < h->herbsN; i++) {
          c = gm_FindChar(e->ids[i]);
          if (c != 0 && sv_IsAtDoor(c, f) == 0) {
            e->stage = 2;
            gm_AddTime(&e->end, 0, 5, 0);
            return;
          }
        }
        e->stage = 3;
        gm_AddTime(&e->end, 0, 10, 0);
        return;
      }
      case 3: {
        AIBLD *b;
        int i, any;

        any = 0;
        b = gm_BuildQuery(1, 1, e->from);
        if (b == 0) {
          e->stage = -1;
          return;
        }
        for (i = 0; i < h->herbsN; i++) {
          if (gm_FindChar(e->ids[i]) != 0) {
            any |= 1;
            cm_SendChrStop(e->ids[i]);
            cm_SendChrGotoBuilding(e->ids[i], b->id, h->herbsRoom, 0, 0,
                                   "Kr\344uter");
          }
        }
        if (any == 0)
          break;
        e->stage = 4;
        gm_AddTime(&e->end, 0, 5, 0);
        return;
      }
      case 4: {
        AIBLD *b;
        AIOBJ *o;
        AICHAR *c, *m;
        int i, amount, got;

        b = gm_BuildQuery(1, 1, e->from);
        if (b == 0)
          break;
        for (i = 0; i < h->herbsN; i++) {
          c = gm_FindChar(e->ids[i]);
          if (c != 0 && sv_IsAtDoor(c, b) == 0) {
            e->stage = 4;
            gm_AddTime(&e->end, 0, 5, 0);
            return;
          }
        }
        for (i = 0; i < h->herbsN; i++) {
          c = gm_FindChar(e->ids[i]);
          if (c != 0)
            sv_MoveToGroup(0, 0, c->id, 0);
        }
        o = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
        if (o == 0)
          break;
        season = gm_ClockSeason(&ai_Time_rec);
        if (ai_BTypesPtr[b->type].kind == gt_SCHNEIDEREI)
          amount = (int)((util_Random(6) + 9) * h->herbsN *
                         (gm_BuildingSkill(b, 0x1e, 1) * (1.0 / 90) + 1.0));
        else
          amount = (int)((util_Random(6) + 9) * h->herbsN *
                         (gm_BuildingSkill(b, 0xb, 1) * (1.0 / 90) + 1.0));
        if (season == 3 && (b->flags5aw & 0x2000) == 0)
          amount = (int)(amount * 0.5);
        got = gm_FreeCapacity(o, h->herbsGood, amount);
        if (h->herbsGood == 0)
          break;
        m = gm_FindCharacterByMaster(b);
        if (got != 0) {
          cm_SendExSellObject(o->objId, -1, h->herbsGood, got, ai_OwnPlayer, 0);
          txt_Format(text, TXT_MN_KRAEUTER_EVENT_GEFUNDEN,
                     TXT_MN_KRAEUTER_INFOZEILE, b);
          txt_Format(line, TXT_MN_KRAEUTER_EVENT_GEFUNDEN + 1, got,
                     h->herbsGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
          strcat(text, line);
          if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
              (m == 0 || (m->flags1b4 & 1) == 0))
            he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                                   b->id, h->herbsRoom, 0, 0);
          break;
        }
        txt_Format(text, TXT_MN_KRAEUTER_EVENT_GEFUNDEN_KEIN_PLATZ,
                   TXT_MN_KRAEUTER_INFOZEILE, b);
        if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
            (m == 0 || (m->flags1b4 & 1) == 0))
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                                 b->id, h->herbsRoom, 0, 0);
        break;
      }
      case -2:
      case -1: {
        AIBLD *b;
        int i;

        b = gm_BuildQuery(1, 1, e->from);
        if (b != 0) {
          for (i = 0; i < h->herbsN; i++) {
            if (gm_FindChar(e->ids[i]) != 0) {
              cm_SendChrStop(e->ids[i]);
              cm_SendChrGotoBuilding(e->ids[i], b->id, h->herbsRoom, 0, 0,
                                     "Kr\344uter");
            }
          }
        }
        break;
      }
      default:
        return;
      }
    }
    he_FreeEvent(e);
    return;
  }
  gm_AddTime(&e->end, 0, 5, 0);
}
/* 0x5584d0, the allocation handler of the animal hunt event 21 (AIJOB.hunt*): every hunter id (AIJOB.ids, AIJOB.huntN of
   them) that exists is moved to the event's group (sv_MoveToGroup); the due clock starts as the start clock, one
   minute later (the stage is kept) */

void he_AllocAnimalHunt(AIJOB *e) {
  AIJOB *h = e;
  AICHAR *p;
  int i;

  for (i = 0; i < h->huntN; i++) {
    p = gm_FindChar(e->ids[i]);
    if (p != 0)
      sv_MoveToGroup(0, 0, p->id, e);
  }
  e->end = e->start;
  gm_AddTime(&e->end, 0, 1, 0);
}
/* 0x558550, the run handler of the animal hunt event 21 (AIJOB.hunt*; allocated by he_AllocAnimalHunt, which gathers the
   group). Stage 0: every hunter with a building (AICHAR.bld) is sent to its room there ("Getier"); the catch is due
   in 2 units + random 30. Stage 1, once due: with the event's building (AIJOB.from; gone: cancelled) its object
   0xdd (else its main object) is the quick jump and its store object 0x2a (none: cancelled) gets the catch,
   (5 + random 5) times 1 + the building's skill 0xb / 100, sold to the own player (cm_SendExSellObject); the news
   0x1809 + 0x180a (0x1805, the building) goes to the event's character of kind 6 / 7 unless its master has flags1b4
   bit 0. The original passes the quick jump backwards: -1 with the object, the object's objId without one (it
   reads address 2). Then the stage is -1. Stages -2 / -1 release the hunters from the group and free the event */
void he_RunAnimalHunt(AIJOB *e) {
  AIJOB *h = e;
  AIBLD *b;
  AIOBJ *q, *o;
  AICHAR *c, *m;
  double rate;
  int i, amount;
  char text[0x100], line[0x100];

  switch (e->stage) {
  case 0:
    for (i = 0; i < h->huntN; i++) {
      c = gm_FindChar(e->ids[i]);
      if (c != 0 && c->bld != 0) {
        cm_SendChrStop(e->ids[i]);
        cm_SendChrGotoBuilding(e->ids[i], c->bld->id, h->huntRoom, 0, 0,
                               "Getier");
      }
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 2, util_Random(0x1e), 0);
    e->stage++;
    return;
  case 1:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0) {
      e->stage = -1;
      return;
    }
    q = gm_Query(b->objList, 1, 0, ob_KRAEUTERLADEN_MODRIGER_KELLER);
    if (q == 0)
      q = gm_BuildingMainObject(b);
    o = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
    if (o != 0) {
      m = gm_FindCharacterByMaster(b);
      rate = gm_BuildingSkill(b, 0xb, 1) * 0.01 + 1.0;
      amount = (int)((util_Random(5) + 5) * rate);
      cm_SendExSellObject(o->objId, -1, h->huntGood, amount, ai_OwnPlayer, 0);
      txt_Format(text, TXT_MN_GETIER_EVENT_GEFUNDEN, TXT_MN_GETIER_INFOZEILE,
                 b);
      txt_Format(line, TXT_MN_GETIER_EVENT_GEFUNDEN + 1, amount,
                 h->huntGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      strcat(text, line);
      if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
          (m == 0 || (m->flags1b4 & 1) == 0)) {
        if (q != 0) {
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                                 b->id, -1, 0, 0);
          e->stage = -1;
          return;
        }
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                               b->id, q->objId, 0, 0);
      }
    }
    e->stage = -1;
    return;
  case -2:
  case -1:
    for (i = 0; i < h->huntN; i++) {
      c = gm_FindChar(e->ids[i]);
      if (c != 0)
        sv_MoveToGroup(c->bld, 0, c->id, 0);
    }
    he_FreeEvent(e);
    return;
  }
}
/* 0x5588c0, the allocation handler of the study event 22 (AIJOB.study*): without the character (or while it is on a job
   of kind 0x16) or the event's building (AIJOB.from) the event is freed; else the start and due clocks are now, the
   character joins the event's group at the building in its room (the object of type 1 with the objId AIJOB.studyRoom,
   if given; sv_MoveToGroup), the clock60 is now, the event is due in 30 minutes and ends at the latest 6 units
   after that; a latest end past midnight (its hour below 6) gets the hour - the due hour + 29 */
void he_AllocStudy(AIJOB *e) {
  AIJOB *s = e;
  AICHAR *c;
  AIBLD *b;
  AIOBJ *room = 0;

  c = gm_FindChar(s->studyChr);
  if (c == 0 || (c->job != 0 && c->job->kind == HE_SPIELER_TRAINIEREN)) {
    he_FreeEvent(e);
    return;
  }
  b = gm_BuildQuery(1, 1, e->from);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  if (s->studyRoom != -1)
    room = gm_Query(b->objList, 2, 6, 1, s->studyRoom);
  e->end = ai_Time_rec;
  e->start = ai_Time_rec;
  if (room != 0)
    sv_MoveToGroup(b, room, c->id, e);
  else
    sv_MoveToGroup(b, 0, c->id, e);
  e->clock60 = ai_Time_rec;
  gm_AddTime(&e->end, 0, 0x1e, 0);
  s->studyUntil = e->end;
  gm_AddTime(&s->studyUntil, 6, 0, 0);
  if (s->studyUntil.hour < 6)
    s->studyUntil.hour = s->studyUntil.hour - e->end.hour + 0x1d;
}
/* 0x558a40, the run handler of the study event 22 (AIJOB.study*; allocated by he_AllocStudy). Stage 0, every 30
   minutes: without the character or once its skill (AICHAR.skills[AIJOB.studySkill]) is 252 the next stage; without
   the event's building (AIJOB.from) the event is freed. Else the working minutes since the clock60
   (gm_WorkMinutesBetween; up to the latest end, which also ends the stage) give the gain
   minutes / 30 * 8 * (1 + the building's skill 0xc / 100), divided by 1 + the skill / 252 and capped at 252, sent as
   a field delta of the skill byte. Stage 1: unless the building's master has flags1b4 bit 0, the news 0x1bc8 (the
   character, the building) goes to the event's character with the quick jump to the building's room (object 0x60
   of a type kind 4, 0x145 of kind 0x13, else gm_GetGebaeudeHauptraum; none: no news) and "_NACHRICHTEN_HS_81";
   the character leaves the group and the event is freed. Stages -2 / -1 free the event */
void he_RunStudy(AIJOB *e) {
  AIJOB *s = e;
  AICHAR *c;
  AIBLD *b;
  AIOBJ *q;
  AICHAR *m;
  AIBTYPE *bt;
  float mins;
  unsigned char gain;
  unsigned char *skill;
  char text[0x200];

  switch (e->stage) {
  case 0:
    c = gm_FindChar(s->studyChr);
    if (c != 0 && c->skills[s->studySkill] < 252.0f) {
      b = gm_BuildQuery(1, 1, e->from);
      if (b == 0)
        break;
      if (gm_CompareTime(&ai_Time_rec, &s->studyUntil) < 0)
        mins = (float)gm_WorkMinutesBetween(&e->clock60, &ai_Time_rec, b);
      else {
        mins = (float)gm_WorkMinutesBetween(&e->clock60, &s->studyUntil, b);
        e->stage = 1;
      }
      gain = (unsigned char)((gm_BuildingSkill(b, 0xc, 1) * 0.01 + 1.0) *
                             ((mins / 30.0) * 8.0));
      skill = &c->skills[s->studySkill];
      gain = (unsigned char)(gain / (*skill / 252.0f + 1.0));
      if (gain + *skill > 252.0f)
        gain = (unsigned char)(252.0f - *skill);
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValues(
          1, 1, (char *)&c->skills[s->studySkill] - cm_FieldObject, &gain);
      cm_SendFieldDeltas();
      e->end = ai_Time_rec;
      e->clock60 = ai_Time_rec;
      gm_AddTime(&e->end, 0, 0x1e, 0);
      return;
    }
    e->stage = 1;
    return;
  case 1:
    c = gm_FindChar(s->studyChr);
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0 || c == 0)
      break;
    m = gm_FindCharacterByMaster(b);
    if (m == 0 || (m->flags1b4 & 1) == 0) {
      q = 0;
      bt = &ai_BTypesPtr[b->type];
      if (bt->kind == gt_DIEBESGILDE)
        q = gm_Query(b->objList, 1, 0, ob_DIEBESGILDE_TRAININGSRAUM);
      else if (bt->kind == gt_STADTWACHE)
        q = gm_Query(b->objList, 1, 0, ob_STADTWACHE_MANNSCHAFTSRAUM);
      if (q == 0)
        q = gm_GetGebaeudeHauptraum(b);
      if (q != 0) {
        txt_Format(text, TXT_NEV_TRAINING_ABGESCHLOSSEN, c->id, b);
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, e->from, text, 0, 0x5f2,
                               b->id, q->objId, "",
                               "_NACHRICHTEN_HS_81");
      }
    }
    sv_MoveToGroup(b, 0, c->id, 0);
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x558de0, the allocation handler of the event type 0x17: its due clock starts as the event's own clock (AIJOB.ev17Due) */

void he_AllocSecretMeeting(AIJOB *e) {
  AIJOB *v = e;

  e->end = v->ev17Due;
}
/* 0x558e10, the run handler of the event type 0x17: state 3 sets its due clock to now + 1 minute, state 9 frees the record */

void he_RunSecretMeeting(AIJOB *e) {

  switch (e->stage) {
  case 3:
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 1, 0);
    break;
  case 9:
    he_FreeEvent(e);
    break;
  }
}
/* 0x558e70, the allocation handler of the sabotage event 25 ("SABOTAGE"): the due clock is now + 1 minute; with no
   building (AIJOB.from -1) the first inn (kind 0x16, else 0xf) is taken; the saboteur is -1 and the spawn request's
   slot goes to AIJOB.sabotageSlot */

void he_AllocSabotage(AIJOB *e) {
  AIJOB *s = e;
  AIBLD *b;

  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  if (e->from == -1) {
    b = gm_BuildQuery(1, 5, gt_WIRTSHAUS);
    if (b == 0)
      b = gm_BuildQuery(1, 5, gt_RATHAUS);
    if (b != 0)
      e->from = b->id;
  }
  s->sabotageSaboteur = -1;
  s->sabotageSlot =
      cm_SendSpawnCharacter(0, e->from, -1, 0, 1, 0x174, "SABOTAGE");
}

/* 0x558f10, the run handler of the sabotage event 25 (AIJOB.sabotage*; allocated by he_AllocSabotage, which asks for the
   saboteur, "SABOTAGE"). Every stage waits while a cm request is pending (AIJOB.sabotageSlot). Stage 0: the spawned
   saboteur (none: cancelled) is paid for by the event's character (its player record's spyPaid, a money move to the
   own player) and joins the event's group. 1: it walks to the target building (gone: cancelled). 2: once arrived
   (its scene character has no actions left; else 4 more minutes) the next stage. 3: a watch event may see it
   (he_DetectAttack, range 4000): then the owner accuses the event's character (gv_Accuse 0x18) and the stage is 7;
   else it picks something up ("spezial/einhaendig_vom_boden_nehmen") and walks back. 4, once due: a random
   1.0 + gm_Mix (attacker, owner, 2) of at least 1 against an owner without the item 0x2c0 succeeds: the news 0x1735
   to the attacker, 0x1736 ("_NACHRICHTEN_HS_18") to an owner of kind 6 / 7 or a relation loss of 25, the accusation,
   the news 0x1737 to the other players, the explosions in 10 minutes; an owner with the item 0x2c0 catches it (the
   attacker loses money: the news 0x1013 / 0x1011 "_NACHRICHTEN_HS_17"), else it fails (the news 0x1738 / 0x1739,
   the accusation) and the event is cancelled. 5: the first blast posts the explosion message 0x4f (strength
   20 + random 16 - 3 * the type's level) and plays "Explosion"; every blast up to the first one (blasts < 1) shows
   smoke, earth and an explosion (3 times bigger for the first in the town scene) at a random dummy object of the
   building ("dummy_TUER" / "dummy_FAHNE" / "dummy_RAUCH_0") and the next follows in random 2 minutes; after it the
   stage is 6. 6: back home (else 4 more minutes) it is cancelled. 7: the accusation answered, the proof goes to the
   watch (cm_SendProofExecuted), the stage is 8 in 10 minutes. 8: while the watch event still holds it 6 more
   minutes, then the saboteur walks home (stage 6). Stages -2 / -1 kill the saboteur and free the event */
void he_RunSabotage(AIJOB *e) {
  AIJOB *x = e;
  AIBLD *b;
  AICHAR *c;
  char text[0x400];

  if (x->sabotageSlot != -1 && cm_GetSlotState(x->sabotageSlot) == CM_SLOT_PENDING)
    return;
  switch (e->stage) {
  case 0: {
    AIFIN *fin;

    if (x->sabotageSlot != -1 && cm_GetSlotState(x->sabotageSlot) == CM_SLOT_PENDING)
      return;
    c = (AICHAR *)cm_GetSlotValue(x->sabotageSlot);
    if (c != 0) {
      fin = gm_PlayerRecord(&ai_Chars[e->chr]);
      if (fin != 0)
        fin->spyPaid += x->sabotageFee;
      x->sabotageSaboteur = c->netId;
      sv_MoveToGroup(0, 0, c->id, e);
      cm_SendMoveGoodsUnchecked(-1, ai_Chars[e->chr].netId, ai_OwnPlayer,
                                x->sabotageFee);
      e->stage++;
      x->sabotageSlot = -1;
      return;
    }
    x->sabotageSaboteur = -1;
    e->stage = -1;
    return;
  }
  case 1:
    b = gm_BuildQuery(1, 1, x->sabotageTarget);
    if (b == 0) {
      e->stage = -1;
      return;
    }
    x->sabotageSlot = cm_SendChrGotoBuilding(x->sabotageSaboteur, b->id, -1, 0,
                                             1, "Sabotage");
    e->stage++;
    break;
  case 2:
    x->sabotageSlot = -1;
    c = gm_FindChar(x->sabotageSaboteur);
    if (c == 0) {
      e->stage = -1;
      return;
    }
    if (c->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      e->stage = 2;
      return;
    }
    e->stage++;
    return;
  case 3: {
    HEDETECT d;

    b = gm_BuildQuery(1, 1, x->sabotageTarget);
    if (b == 0 || b->owner == 0xffff) {
      e->stage = -1;
      return;
    }
    d.bld = b;
    d.range = 4000.0f;
    d.ev = e;
    d.found = 0;
    if (he_DetectAttack((intptr_t)&d) != 0) {
      x->sabotageSlot = gv_Accuse(0x18, 1, ai_Chars[e->chr].netId,
                                  ai_Chars[b->owner].netId, x->sabotageTarget);
      x->sabotageWatch = d.found->id;
      e->stage = 7;
      e->end = ai_Time_rec;
      return;
    }
    cm_SendChrAnim(x->sabotageSaboteur, "spezial/einhaendig_vom_boden_nehmen",
                   1);
    cm_SendChrGotoBuilding(x->sabotageSaboteur, e->from, -1, 0, 1, "Sabotage");
    e->stage++;
    break;
  }
  case 7: {
    AIJOB *w;
    CRIME *cr;

    if (x->sabotageSlot != -1 && cm_GetSlotState(x->sabotageSlot) == CM_SLOT_PENDING)
      return;
    b = gm_BuildQuery(1, 1, x->sabotageTarget);
    w = he_FindEvent(1, 1, x->sabotageWatch);
    if (b == 0 || w == 0 || w->patrolWait != e->id || x->sabotageSlot == -1) {
      e->stage = -1;
      return;
    }
    c = gm_FindChar(x->sabotageWatch);
    cr = (CRIME *)cm_GetSlotValue(x->sabotageSlot);
    if (cr != 0 && c != 0)
      cm_SendProofExecuted(cr->id, c->netId);
    e->stage = 8;
    gm_AddTime(&e->end, 0, 10, 0);
    return;
  }
  case 8: {
    AIJOB *w;

    w = he_FindEvent(1, 1, x->sabotageWatch);
    if (w == 0) {
      e->stage = -1;
      return;
    }
    if (w->patrolWait == e->id) {
      gm_AddTime(&e->end, 0, 6, 0);
      return;
    }
    cm_SendChrGotoBuilding(x->sabotageSaboteur, e->from, -1, 0, 1, "Sabotage");
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 4, 0);
    e->stage = 6;
    break;
  }
  case 4: {
    float chance;
    AICHAR *me, *owner;
    int i;
    int ok;

    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    x->sabotageBlasts = 0;
    b = gm_BuildQuery(1, 1, x->sabotageTarget);
    if (b == 0 || b->owner == 0xffff) {
      e->stage = -1;
      return;
    }
    owner = &ai_Chars[b->owner];
    me = &ai_Chars[e->chr];
    chance = gm_Mix(me, owner, 2);
    ok = 0;
    if (util_RandomF() + chance >= 1.0f && ai_InventoryHas(owner, ob_DUFT_DER_MANIPULATION) == 0) {
      ok = 1;
      txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE, owner->id,
                 b);
      he_MessageBoxQuickjump(me->netId, -1, text, 0, 0x5f0, b->id, -1, 0, 0);
      if (b->owner != 0xffff) {
        if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
          txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE + 1, b);
          he_MessageBoxQuickjump(owner->netId, -1, text, 0, 0x5f0, b->id, -1, 0,
                                 "_NACHRICHTEN_HS_18");
        } else
          cm_SendRelations(me->netId, owner->netId, -0x19, 1);
        gv_Accuse(0x18, 1, ai_Chars[e->chr].netId, ai_Chars[b->owner].netId,
                  b->id);
      }
      for (i = 0; i < 768; i++) {
        if ((ai_Chars[i].kind == AICHAR_PLAYER || ai_Chars[i].kind == AICHAR_NETPLAYER) &&
            ai_Chars[i].netId != owner->netId &&
            ai_Chars[i].netId != me->netId) {
          txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE + 2,
                     owner->id, b);
          he_MessageBoxQuickjump(ai_Chars[i].netId, -1, text, 0, 0x5f0, b->id,
                                 -1, 0, 0);
        }
      }
    }
    if (!ok) {
      owner = &ai_Chars[b->owner];
      me = &ai_Chars[e->chr];
      if (ai_InventoryHas(owner, ob_DUFT_DER_MANIPULATION) != 0) {
        gm_SendMoneyDelta(me->netId, -1);
        if (me->kind == AICHAR_PLAYER || me->kind == AICHAR_NETPLAYER) {
          txt_Format(text, TXT_OBJ_SUB_MB_TAETER_DUFT_DER_MANIPULATION_SABOTAGE,
                     owner->id, b);
          he_ShowNews(me->netId, -1, text, 0, 0x5fa, 0);
        }
        if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
          txt_Format(text, TXT_OBJ_SUB_MB_OPFER_DUFT_DER_MANIPULATION_SABOTAGE,
                     b);
          he_ShowNews(owner->netId, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_17");
        }
        e->stage++;
        return;
      }
      txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE + 3,
                 b->owner, b);
      he_MessageBoxQuickjump(me->netId, -1, text, 0, 0x5f0, b->id, -1, 0, 0);
      if (b->owner != 0xffff) {
        txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SABOTAGE + 4, b);
        he_MessageBoxQuickjump(owner->netId, -1, text, 0, 0x5f0, b->id, -1, 0,
                               0);
        gv_Accuse(0x18, 1, ai_Chars[e->chr].netId, ai_Chars[b->owner].netId,
                  b->id);
        e->stage = -1;
        break;
      }
      e->stage = -1;
      return;
    }
    e->stage++;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 10, 0);
    return;
  }
  case 5:
    if (x->sabotageBlasts < 1) {
      int scene;
      D3COLOR col;
      /* @original the pad word is an int: its 0 stores use the cached zero register */
      struct {
        union {
          struct {
            float x, y, z;
          };
          D3VECTOR v;
        };
        int w;
      } a = {-243.0f, -90.0f, 190.0f, 0};
      struct {
        union {
          struct {
            float x, y, z;
          };
          D3VECTOR v;
        };
        int w;
      } dir = {-50.0f, 0, 38.0f, 0};
      float scale = 1.0f;
      char dummies[3][0x40] = {"dummy_TUER", "dummy_FAHNE", "dummy_RAUCH_0"};

      D3OBJECT *o;
      AIBTYPE *bt;
      struct SBSAMPLE *snd;

      scene = d3_CurrentScene;
      b = gm_BuildQuery(1, 1, x->sabotageTarget);
      if (b == 0) {
        e->stage = -1;
        return;
      }
      if (x->sabotageBlasts == 0 && d3_CurrentScene == 0) {
        snd = sb_GetSample(0, "Explosion");
        if (snd != 0)
          d3snd_PlayAt(snd, b->object, 0x6b, 12200.0f);
        scale = 3.0f;
      }
      d3if_SelectScene(0, 1);
      o = b->object;
      if (o != 0) {
        if (x->sabotageBlasts == 0) {
          AIMSG msg;

          msg.type = HE_EVT_BRAND;
          msg.fromId = -1;
          msg.flags = 2;
          msg.extraFlag = 0;
          bt = &ai_BTypesPtr[b->type];
          msg.to = ai_Chars[e->chr].netId;
          msg.time = ai_Time_rec;
          msg.arg[0] = b->id;
          msg.arg[1] = util_Random(0x10) - bt->cap247 * 3 + 0x14;
          cm_SendLongMessage(&msg);
        } else {
          o = d3_FindObject(b->object, 0x100, 0, dummies[util_Random(3)]);
          if (o != 0)
            d3_PointToWorld(o, &o->pos, &a.v);
          else
            o = d3_FindObject(b->object, 0x100, 0, "dummy_TUER");
        }
        if (o != 0 && scene == 0) {
          d3_PointToWorld(o, &o->pos, &a.v);
          a.x = util_Random(0x40) + a.x - 32.0f;
          a.y = util_Random(0x40) + a.y;
          a.z = util_Random(0x40) + a.z - 32.0f;
          col.a = 0x3f;
          col.r = 0xc0;
          col.g = 0xc0;
          col.b = 0xc0;
          d3t_CreateSmoke((void *)scene, &a.v, 0x1e, 15.0f, 50.0f, 100.0f,
                          150.0f, 140.0f, 35.0f, &dir.v, 0x190, 6, col);
          d3t_CreateEarth((void *)scene, &a.v, 0x1e, 5.0f, 2.5f, 1.0f, 3.0f,
                          -3.0f, 4.0f, 7.0f, 8.0f, col);
          d3t_CreateExplosion((void *)scene, &a.v, (int)(scale * 40.0f),
                              scale * 140.0f, scale * 100.0f, 20.0f, 60.0f,
                              0x50);
        }
      }
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, util_Random(2), 0);
      x->sabotageBlasts++;
      d3if_SelectScene(scene, 1);
      return;
    }
    e->stage = 6;
    return;
  case 6:
    c = gm_FindChar(x->sabotageSaboteur);
    if (c == 0) {
      e->stage = -1;
      return;
    }
    if (c->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      e->stage = 6;
      return;
    }
    e->stage = -1;
    return;
  case -2:
  case -1:
    if (x->sabotageSaboteur != -1)
      cm_SendKillCharacter(x->sabotageSaboteur, 1);
    he_FreeEvent(e);
    return;
  }
}
/* 0x559d20, the allocation handler of the spying event 24 (AIJOB.spying*; run handler 0x55a030). Not yet started (opts
   4): nothing. Without the character spied on, or when another spying event of the same character on it exists,
   the event is ended (cm_SendExSetHE -1). The walk over the buildings starts at random with a random stride, the
   event is due in a minute; the spying events with a spy are counted. Without the target building one of the
   gypsyFilter kinds is picked (ai_PickActionBuilding, up to 100.0; none: ended). The end is 3 days + AIJOB.spyingDays
   from now (4 when order 0x26 of the event's character answers 2). Inside the cm group "Spionage": for a player's
   event, a victim of kind 6 / 7 or fewer than 8 spies a spy is spawned at the target ("SPIONAGE") and the event
   started (cm_SendExSetHE 0), else it is due at the end (cm_SendExSetHE 4) */
void he_AllocSpying(AIJOB *e) {
  AIJOB *s = e;
  AIBLD *tgt;
  int spawn = 0, spies = 0;
  AICHAR *victim, *me;
  AIJOB *o;
  ORDMSG ord;

  if ((e->opts & 4) != 0)
    return;
  s->spyingSpy = -1;
  victim = gm_FindChar(s->spyingVictim);
  if (victim == 0) {
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
  s->spyingCursor = util_Random(0x100);
  s->spyingStep = ai_RandomStrides[util_Random(0x10)];
  s->spyingB8 = 0;
  s->spyingAt = -1;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  for (o = he_FindEvent(1, 0, HE_SPIONAGE); o != 0; o = he_NextEvent()) {
    if (e->chr == o->chr && o->id != e->id &&
        o->spyingVictim == s->spyingVictim) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (o->spyingSpy != -1)
      spies++;
  }
  gm_FindById(&tgt, 0, 0, s->spyingTarget);
  if (tgt == 0) {
    ai_PickActionBuilding(&ai_Chars[e->chr], 6, gypsyFilter, 0, 100.0f,
                          &s->spyingTarget);
    gm_FindById(&tgt, 0, 0, s->spyingTarget);
    if (tgt == 0) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
  }
  memset(&ord, 0, sizeof(ord));
  ord.kind = 1;
  me = &ai_Chars[e->chr];
  e->end = ai_Time_rec;
  s->spyingUntil = ai_Time_rec;
  if (ord_DispatchOrder(0x26, me, &ord) == 2)
    gm_AddTime(&s->spyingUntil, (s->spyingDays + 4) * 24, 0, 0);
  else
    gm_AddTime(&s->spyingUntil, (s->spyingDays + 3) * 24, 0, 0);
  if (me->kind == AICHAR_PLAYER || victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER)
    spawn = 1;
  else if (spies < 8)
    spawn = 1;
  cm_BeginGroup("Spionage");
  if (spawn != 0) {
    s->spyingSpy =
        cm_SendSpawnCharacter(0x11, tgt->id, -1, 0, 0, 0, "SPIONAGE");
    e->exSlot = cm_SendExSetHE(0, e);
  } else {
    e->end = s->spyingUntil;
    e->exSlot = cm_SendExSetHE(4, e);
  }
  cm_EndGroup("Spionage");
}
/* 0x55a030, the run handler of the spying event 24 (AIJOB.spying*; allocated by he_AllocSpying). Not yet started (opts
   4) or while a request is pending: nothing. Stage 0: the spawned spy is paid for by the event's character (its
   player record's spyPaid, a money move to the own player), joins the group and the event starts (stage 1); no spy:
   due at the end (stage 4). 1: the walk over the 0x100 buildings finds the next of the kinds 0x1a7fcc3a6 that is
   not the target ("Spionage: next target = %G"), the spy is sent there (stage 2; none or no spy: ended). 2: once at
   its door, before the end the next round (stage 1), at the end the spy goes to the target (stage 3). 3: there,
   the event's character gets the news 0x1734 (the victim) and the event ends. 4: ended. Stages -2 / -1: a started
   event's spy is stopped and killed, the event freed */
void he_RunSpying(AIJOB *e) {
  char text[0x400];
  AIJOB *s = e;
  AIBLD *bld = 0;
  AICHAR *c;
  AIFIN *fin;
  unsigned lo, hi;
  int n, idx;
  AIBTYPE *bt;

  if (e->stage == -1 || e->stage == -2) {
    if ((e->opts & 2) != 0 && s->spyingSpy != -1) {
      c = gm_FindChar(s->spyingSpy);
      if (c != 0) {
        cm_SendChrStop(c->netId);
        cm_SendKillCharacter(c->netId, 1);
      }
    }
    he_FreeEvent(e);
    return;
  }
  if ((e->opts & 4) != 0)
    return;
  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
    return;
  switch (e->stage) {
  case 0:
    if (s->spyingSpy != -1 && cm_GetSlotState(s->spyingSpy) == CM_SLOT_PENDING)
      return;
    c = (AICHAR *)cm_GetSlotValue(s->spyingSpy);
    if (c != 0) {
      fin = gm_PlayerRecord(&ai_Chars[e->chr]);
      if (fin != 0)
        fin->spyPaid += s->spyingFee;
      s->spyingSpy = c->netId;
      cm_SendMoveGoodsUnchecked(-1, ai_Chars[e->chr].netId, ai_OwnPlayer,
                                s->spyingFee);
      sv_MoveToGroup(0, 0, c->id, e);
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(1, e);
      return;
    }
    s->spyingSpy = -1;
    e->end = s->spyingUntil;
    e->exSlot = cm_SendExSetHE(4, e);
    return;
  case 1:
    idx = s->spyingCursor;
    n = 0x100;
    do {
      bld = &ai_lpBuildings[idx];
      bt = &ai_BTypesPtr[bld->type];
      hi = 0;
      lo = 0;
      if (bt->kind > 0x1f)
        hi = 1 << (bt->kind - 0x20);
      else
        lo = 1 << bt->kind;
      if (((lo & 0xa7fcc3a6) != 0 || (hi & 1) != 0) &&
          bld->id != s->spyingTarget)
        break;
      bld = 0;
      n--;
      idx = (idx + s->spyingStep) % 0x100;
    } while (n != 0);
    s->spyingCursor = (s->spyingStep + idx) % 0x100;
    if (bld == 0) {
      gm_AddTime(&e->end, 0, 1, 0);
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    txt_Format(text, (intptr_t)"Spionage: next target = %G", bld);
    c = gm_FindChar(s->spyingSpy);
    if (c != 0) {
      cm_SendChrStop(c->netId);
      cm_SendChrGotoBuilding(c->netId, bld->id, -1, 0, 1, "Spionage");
      gm_AddTime(&e->end, 0, 5, 0);
      s->spyingAt = bld->id;
      e->exSlot = cm_SendExSetHE(2, e);
      return;
    }
    gm_AddTime(&e->end, 0, 1, 0);
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 2:
    gm_FindById(&bld, 0, 0, s->spyingAt);
    gm_AddTime(&e->end, 0, 5, 0);
    if (bld == 0) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    c = gm_FindChar(s->spyingSpy);
    if (c == 0) {
      gm_AddTime(&e->end, 0, 1, 0);
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (sv_IsAtDoor(c, bld) == 0) {
      e->stage = 2;
      gm_AddTime(&e->end, 0, 5, 0);
      e->exSlot = cm_SendExSetHE(2, e);
      return;
    }
    gm_FindById(&bld, 0, 0, s->spyingTarget);
    if (bld == 0 || bld->owner == 0xffff) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (gm_CompareTime(&s->spyingUntil, &ai_Time_rec) == -1) {
      cm_SendChrStop(c->netId);
      cm_SendChrGotoBuilding(c->netId, bld->id, -1, 0, 1, "Spionage");
      e->exSlot = cm_SendExSetHE(3, e);
      return;
    }
    e->exSlot = cm_SendExSetHE(1, e);
    return;
  case 3:
    gm_AddTime(&e->end, 0, 5, 0);
    gm_FindById(&bld, 0, 0, s->spyingTarget);
    if (bld == 0 || bld->owner == 0xffff) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    c = gm_FindChar(s->spyingSpy);
    if (c != 0 && sv_IsAtDoor(c, bld) == 0) {
      e->stage = 3;
      gm_AddTime(&e->end, 0, 5, 0);
      e->exSlot = cm_SendExSetHE(3, e);
      return;
    }
    c = gm_FindChar(s->spyingVictim);
    if (c != 0) {
      txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_SPIONAGE + 1, c->id);
      he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5fa, 0);
    }
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 4:
    gm_AddTime(&e->end, 0, 1, 0);
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
}

/* 0x55a5f0, the allocation handler of the brawl event 26 (AIJOB.brawl*, "PRUEGEL"; run handler he_RunBrawl): due now;
   without a hiring building (AIJOB.from -1) the first building of the kind 0x16, else 0xf, is taken; the thug is
   spawned there (cm_SendSpawnCharacter, "PRUEGEL"; its slot kept, no thug yet), and the building it goes to is
   the victim's home, else the victim's first building, else one of the gypsyFilter kinds the event's character
   picks (ai_PickActionBuilding, up to 100.0); none at all: the original reads the id through a null building */
void he_AllocBrawl(AIJOB *e) {
  AIJOB *br = e;
  AICHAR *victim;
  AIBLD *b, *home;
  int at;

  gm_FindChar(br->brawlVictim);
  e->end = ai_Time_rec;
  if (e->from == -1) {
    b = gm_BuildQuery(1, 5, gt_WIRTSHAUS);
    if (b == 0)
      b = gm_BuildQuery(1, 5, gt_RATHAUS);
    if (b != 0)
      e->from = b->id;
  }
  br->brawlThug = -1;
  br->brawlSlot =
      cm_SendSpawnCharacter(0x11, e->from, -1, 0, 2, 0x154, "PRUEGEL");
  victim = gm_FindChar(br->brawlVictim);
  if (victim->bld2 != 0)
    home = victim->bld2;
  else
    home = gm_BuildQuery(1, 4, victim->id);
  if (home == 0) {
    if (ai_PickActionBuilding(&ai_Chars[e->chr], 6, gypsyFilter, (int)home,
                              100.0f, &at) != 0)
      home = gm_BuildQuery(1, 1, at);
  }
  br->brawlMeet = home->id;
}

/* 0x55a730, the run handler of the brawl event 26 (AIJOB.brawl*, "Pr\xfcgel"; allocated by he_AllocBrawl). Once
   started, an event without its thug is cancelled. Stage 0: the spawn answered (none: cancelled), the thug is paid
   for by the event's character (its player record's spyPaid, a money move to the own player) and joins the event's
   group. 1: it walks to the meeting building (gone: stage 4). 2: once arrived (no actions left; else 4 more
   minutes) stage 7. 7: a watch event may see it (he_DetectAttack, range 4000): the victim accuses the event's
   character (gv_Accuse 0x15) and the stage is 8; else stage 4. 8: the accusation answered, the proof goes to the
   watch (cm_SendProofExecuted), stage 9 in 10 minutes. 9: while the watch event still holds it 6 more minutes,
   then the thug walks home (stage 5). 3: the thug walks home. 4, once due: the brawl. A victim with the item 0x2c0
   costs the attacker (the news 0x1012 / 0x1010 "_NACHRICHTEN_HS_17"), one with 0x17c only tells the attacker
   (0xff3); else ai_BrawlWin decides: a win tells both (0x173b / 0x173a) and the victim pays (2 with the item
   0x2b4, else 1 less), a loss tells both (0x173d / 0x173c); then the accusation (gv_Accuse 0x15) and, for a
   victim not a player, a relation loss of 25. 5: back home (else 4 more minutes) it is cancelled. Stages -2 / -1
   kill the thug and free the event */
void he_RunBrawl(AIJOB *e) {
  AIJOB *br = e;
  AIBLD *b;
  AICHAR *c, *me, *victim;
  int won, out;
  char text[0x400];

  if (e->stage > 0 && (br->brawlThug == 0 || br->brawlThug == -1))
    e->stage = -2;
  switch (e->stage) {
  case 0: {
    AIFIN *fin;

    if (br->brawlSlot != -1 && cm_GetSlotState(br->brawlSlot) == CM_SLOT_PENDING)
      return;
    c = (AICHAR *)cm_GetSlotValue(br->brawlSlot);
    if (c != 0) {
      fin = gm_PlayerRecord(&ai_Chars[e->chr]);
      if (fin != 0)
        fin->spyPaid += br->brawlFee;
      br->brawlThug = c->netId;
      cm_SendMoveGoodsUnchecked(-1, ai_Chars[e->chr].netId, ai_OwnPlayer,
                                br->brawlFee);
      sv_MoveToGroup(0, 0, c->id, e);
      e->stage++;
      br->brawlSlot = -1;
      return;
    }
    e->stage = -1;
    br->brawlSlot = -1;
    return;
  }
  case 1:
    b = gm_BuildQuery(1, 1, br->brawlMeet);
    if (b != 0) {
      br->brawlSlot =
          cm_SendChrGotoBuilding(br->brawlThug, b->id, -1, 0, 1, "Pr\xfcgel");
      e->stage++;
      break;
    }
    e->stage = 4;
    break;
  case 2:
    br->brawlSlot = -1;
    c = gm_FindChar(br->brawlThug);
    if (c == 0) {
      e->stage = -1;
      return;
    }
    if (c->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      e->stage = 2;
      return;
    }
    e->stage = 7;
    return;
  case 7: {
    HEDETECT d;

    b = gm_BuildQuery(1, 1, br->brawlMeet);
    victim = gm_FindChar(br->brawlVictim);
    if (b != 0 && victim != 0) {
      d.bld = b;
      d.range = 4000.0f;
      d.ev = e;
      d.found = 0;
      if (he_DetectAttack((intptr_t)&d) != 0) {
        br->brawlSlot =
            gv_Accuse(0x15, 1, ai_Chars[e->chr].netId, victim->netId, b->id);
        br->brawlWatch = d.found->id;
        e->stage = 8;
        e->end = ai_Time_rec;
        return;
      }
    }
    e->stage = 4;
    return;
  }
  case 8: {
    AIJOB *w;
    CRIME *cr;

    if (br->brawlSlot != -1 && cm_GetSlotState(br->brawlSlot) == CM_SLOT_PENDING)
      return;
    b = gm_BuildQuery(1, 1, br->brawlPlace);
    w = he_FindEvent(1, 1, br->brawlWatch);
    if (b == 0 || w == 0 || w->patrolWait != e->id || br->brawlSlot == -1) {
      e->stage = -1;
      return;
    }
    c = gm_FindChar(br->brawlWatch);
    cr = (CRIME *)cm_GetSlotValue(br->brawlSlot);
    if (cr != 0 && c != 0)
      cm_SendProofExecuted(cr->id, c->netId);
    e->stage = 9;
    gm_AddTime(&e->end, 0, 10, 0);
    return;
  }
  case 9: {
    AIJOB *w;

    w = he_FindEvent(1, 1, br->brawlWatch);
    if (w == 0) {
      e->stage = -1;
      return;
    }
    if (w->patrolWait == e->id) {
      gm_AddTime(&e->end, 0, 6, 0);
      return;
    }
    cm_SendChrGotoBuilding(br->brawlThug, e->from, -1, 0, 1, "Pr\xfcgel");
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 4, 0);
    e->stage = 5;
    return;
  }
  case 3:
    cm_SendChrGotoBuilding(br->brawlThug, e->from, -1, 0, 1, "Pr\xfcgel");
    e->stage++;
    break;
  case 4:
    if (gm_CompareTime(&e->end, &ai_Time_rec) >= 0)
      return;
    me = &ai_Chars[e->chr];
    victim = gm_FindChar(br->brawlVictim);
    if (victim == 0) {
      e->stage = -1;
      return;
    }
    won = ai_BrawlWin(me, victim, &out);
    if (ai_InventoryHas(victim, ob_DUFT_DER_MANIPULATION) != 0) {
      gm_SendMoneyDelta(me->netId, -1);
      if (me->kind == AICHAR_PLAYER || me->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_OBJ_SUB_MB_TAETER_DUFT_DER_MANIPULATION_VERPRUEGELN,
                   victim->id, 2);
        he_ShowNews(me->netId, -1, text, 0, 0x5fa, 0);
      }
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_OBJ_SUB_MB_OPFER_DUFT_DER_MANIPULATION_VERPRUEGELN);
        he_ShowNews(victim->netId, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_17");
      }
      e->stage++;
      return;
    }
    if (ai_InventoryHas(victim, ob_FAHNENBRAEU_PILSENER) != 0) {
      if (me->kind == AICHAR_PLAYER || me->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_OBJ_SUB_MB_TAETER_VERPRUEGELN);
        he_ShowNews(me->netId, -1, text, 0, 0x5fa, 0);
      }
      e->stage++;
      return;
    }
    if (won != 0) {
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_VERPRUEGELN + 1, 2);
        he_ShowNews(victim->netId, -1, text, 0, 0x5fb, "_NACHRICHTEN_HS_17");
      }
      if (me->kind == AICHAR_PLAYER || me->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_VERPRUEGELN,
                   victim->id);
        he_ShowNews(me->netId, -1, text, 0, 0x5fa, 0);
      }
      if (ai_InventoryHas(victim, ob_LEDERWAMS) != 0)
        gm_SendMoneyDelta(br->brawlVictim, -1);
      else
        gm_SendMoneyDelta(br->brawlVictim, -2);
    } else {
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_VERPRUEGELN + 3);
        he_ShowNews(victim->netId, -1, text, 0, 0x5fb, 0);
      }
      if (me->kind == AICHAR_PLAYER || me->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_FINSTERE_EVENT_AUSWIRKUNGEN_VERPRUEGELN + 2,
                   victim->id);
        he_ShowNews(me->netId, -1, text, 0, 0x5fa, 0);
      }
    }
    gv_Accuse(0x15, 1, ai_Chars[e->chr].netId, br->brawlVictim, br->brawlPlace);
    if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
      e->stage++;
      return;
    }
    cm_SendRelations(me->netId, victim->netId, -0x19, 1);
    e->stage++;
    return;
  case 5:
    c = gm_FindChar(br->brawlThug);
    if (c == 0) {
      e->stage = -1;
      return;
    }
    if (c->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    e->stage = -1;
    return;
  case -2:
  case -1:
    if (br->brawlThug != -1)
      cm_SendKillCharacter(br->brawlThug, 1);
    he_FreeEvent(e);
    return;
  }
}
/* 0x55af70, the allocation handler of the theft event 27 (AIJOB.theft*; run handler he_RunTheft): due in 4 + random 3
   hours; without the building robbed, or one of the kinds 0xb / 0xc / 0xd, the event is freed. Else the building's
   field 0x5a is set to 2 (cm_SendSetField) and the round counter cleared; for an event shown when due (opts 2) at
   a building with a master, not of the type 0x27, every other player gets the news 0x17f4 ("_NACHRICHTEN_HS_43",
   the master, the building and the loot); a building of the kind 5 whose master is no player hands its object
   list's money to the master (cm_SendMoveGoods). No cm request is pending (exSlot -1) */
void he_AllocTheft(AIJOB *e) {
  AIJOB *t = e;
  AICHAR *master = 0;
  AIBLD *b;
  AIBTYPE *bt;
  int i, n;
  char text[0x800];

  e->end = ai_Time_rec;
  gm_AddTime(&e->end, util_Random(3) + 4, 0, 0);
  b = gm_BuildQuery(1, 1, t->theftBld);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  bt = &ai_BTypesPtr[b->type];
  if (bt->kind == gt_MINE || bt->kind == gt_STEINBRUCH || bt->kind == gt_WALDSTUECK) {
    he_FreeEvent(e);
    return;
  }
  cm_SendSetField(b->id, 0x5a, 2, 2, 0);
  t->theftRounds = 0;
  if (b->masterId != 0xffff) {
    master = &ai_Chars[b->masterId];
    if (master != 0 && (e->opts & 2) != 0 && b->type != gb_RAUBRITTERFESTE) {
      for (i = 0; i < 768; i++) {
        if ((ai_Chars[i].kind == AICHAR_PLAYER || ai_Chars[i].kind == AICHAR_NETPLAYER) &&
            ai_Chars[i].netId != master->netId) {
          txt_Format(text, TXT_MN_GEBAEUDE_EVENT_ZU_VERKAUFEN, master->id, b,
                     t->theftLoot);
          he_MessageBoxQuickjump(ai_Chars[i].netId, -1, text, 0, 0x5ec, b->id,
                                 -1, "", "_NACHRICHTEN_HS_43");
        }
      }
    }
  }
  if (bt->kind == gt_GELDLEIHE && master != 0 && master->kind != AICHAR_PLAYER && master->kind != AICHAR_NETPLAYER &&
      (n = gm_SumListMoney(b->objList)) != 0)
    cm_SendMoveGoods(master->netId, b->id, ai_OwnPlayer, n);
  e->exSlot = -1;
}
/* 0x55b140, the run handler of the theft event 27 (AIJOB.theft*; allocated by he_AllocTheft). A shown event (opts 2)
   waits while its cm request is pending. Stage 0, from the third round on: without the building, or one of the
   kinds 0xb / 0xc / 0xd, the event is freed; a shown event at a building not of the type 0x27 (or of it with a
   player for owner) rolls random 100 against 50 * loot / (the building's equipment value + 256): above it the
   theft message 0x6e (the building, the loot) goes to the event's character, the event is posted
   (cm_SendExSetHE -1) and the building's field 0x5a mark taken back; every round counts up and is due again in 4 +
   random 3 hours. Stages -2 / -1 take the mark back (when the building still exists) and free the event */
void he_RunTheft(AIJOB *e) {
  AIJOB *t = e;
  AIBLD *b;
  AIBTYPE *bt;
  float value, chance;
  int r;
  AIMSG msg;

  if ((e->opts & 2) != 0 && e->exSlot != -1) {
    if (cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
      return;
    e->exSlot = -1;
  }
  switch (e->stage) {
  case 0:
    if (t->theftRounds >= 2) {
      b = gm_BuildQuery(1, 1, t->theftBld);
      if (b == 0) {
        he_FreeEvent(e);
        return;
      }
      bt = &ai_BTypesPtr[b->type];
      if (bt->kind == gt_MINE || bt->kind == gt_STEINBRUCH || bt->kind == gt_WALDSTUECK) {
        he_FreeEvent(e);
        return;
      }
      if ((e->opts & 2) != 0 &&
          (b->type != gb_RAUBRITTERFESTE ||
           (b->owner != 0xffff &&
            (ai_Chars[b->owner].kind == AICHAR_PLAYER || ai_Chars[b->owner].kind == AICHAR_NETPLAYER)))) {
        value = (float)gm_EquipmentValue(b, b->level) + 256.0f;
        chance = (float)t->theftLoot / value;
        r = util_Random(100);
        if ((float)r > chance * 50.0f) {
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_INIT_BETRIEB;
          msg.fromId = -1;
          msg.flags = 1;
          msg.to = ai_Chars[e->chr].netId;
          msg.time = ai_Time_rec;
          msg.arg[2] = t->theftBld;
          msg.arg[4] = t->theftLoot;
          cm_SendLongMessage(&msg);
          e->exSlot = cm_SendExSetHE(-1, e);
          cm_SendSetField(b->id, 0x5a, 2, 0, 2);
        }
      }
    }
    t->theftRounds++;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, util_Random(3) + 4, 0, 0);
    return;
  case -2:
  case -1:
    b = gm_BuildQuery(1, 1, t->theftBld);
    if (b == 0) {
      he_FreeEvent(e);
      return;
    }
    cm_SendSetField(b->id, 0x5a, 2, 0, 2);
    he_FreeEvent(e);
    return;
  }
}

/* 0x55b3e0, the allocation handler of the repair event 28 (AIJOB.repair*; run handler he_RunRepair): without the
   building the event is freed; else it is the event's place, the building's field 0x5a gets the mark 4
   (cm_SendSetField), the clocks start now, the event is due in 10 minutes, and the planned end is 10 minutes per
   point from then, times 0.4 / 0.6 / 0.8 for an event character of the rank 9 and up / 8 / 7 */
void he_AllocRepair(AIJOB *e) {
  AIJOB *r = e;
  AIBLD *b;
  AICHAR *c;
  float f;

  b = gm_BuildQuery(1, 1, r->repairBld);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  e->from = b->id;
  cm_SendSetField(b->id, 0x5a, 2, 4, 0);
  e->clock60 = ai_Time_rec;
  e->end = ai_Time_rec;
  e->start = ai_Time_rec;
  gm_AddTime(&e->end, 0, 10, 0);
  r->repairUntil = e->end;
  c = &ai_Chars[e->chr];
  if (c->level >= 9)
    f = 0.4f;
  else if (c->level == 8)
    f = 0.6f;
  else if (c->level == 7)
    f = 0.8f;
  else
    f = 1.0f;
  f = f * r->repairPoints * 10.0;
  gm_AddTime(&r->repairUntil, 0, (int)f, 0);
}
/* 0x55b530, the run handler of the repair event 28 (AIJOB.repair*; allocated by he_AllocRepair). Stage 0: without the
   building the event is freed; else the minutes since AIJOB.clock60, one point per 10 (rounded), are taken off the
   points left and added to the building's state (gm_ChangeBuildingState). Points left: the clocks restart and it is
   due in 10 minutes. Done: the event's character (a player) gets the news 0x17cb with the building type's name
   (the text 0x48e + 14 * type; "_NACHRICHTEN_HS_68"; the news 0x60b when the building's master is a kind 1
   character with flags1b4 bit 0, else 0x5f6) and the stage is -1. Stages -2 / -1 clear the building's 0x5a mark
   4 and free the event */
void he_RunRepair(AIJOB *e) {
  AIJOB *r = e;
  AIBLD *b;
  AICHAR *m;
  int n, news;
  char text[0x100];

  switch (e->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, r->repairBld);
    if (b == 0)
      break;
    n = (int)(gm_MinutesBetween(&e->clock60, &ai_Time_rec) * 0.1 + 0.5);
    r->repairPoints -= n;
    gm_ChangeBuildingState(b, n);
    if (r->repairPoints > 0) {
      e->clock60 = ai_Time_rec;
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 10, 0);
      return;
    }
    news = 0x5f6;
    m = gm_FindCharacterByMaster(b);
    if (m != 0 && m->kind == 1 && (m->flags1b4 & 1) != 0)
      news = 0x60b;
    txt_Format(text, TXT_MN_GEBAEUDE_RENOVIEREN_FB_FERTIG,
               TXT_GEB_KEIN_GEBAEUDE_NAME + b->type * 14);
    if (e->chr != 0xffff &&
        (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER))
      he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, news, b->id,
                             -1, 0, "_NACHRICHTEN_HS_68");
    e->stage = -1;
    return;
  case -2:
  case -1:
    b = gm_BuildQuery(1, 1, r->repairBld);
    if (b != 0)
      cm_SendSetField(b->id, 0x5a, 2, 0, 4);
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x55b720, the allocation handler of the building event 0x1e (run handler he_RunUpgrade, which clears the mark
   and tells the master; reasoned: the upgrade to the next building type): started and due now; without the
   building (AIJOB.bldId) the event is freed; it lasts 30 minutes with gm_AllowAll, else a day per v243 the next
   type has more than this one (at least a day); the building is the event's place; a building already marked
   0x40 in its field 0x5a frees the event, else the mark is set (cm_SendSetField) */
void he_AllocUpgrade(AIJOB *e) {
  AIBLD *b;
  AIBTYPE *bt;
  int hours;

  e->end = ai_Time_rec;
  e->start = ai_Time_rec;
  b = gm_BuildQuery(1, 1, e->bldId);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  if (gm_AllowAll == 0) {
    bt = &ai_BTypesPtr[b->type];
    hours = (bt[1].v243 - bt->v243) * 24;
    if (hours <= 0)
      hours = 24;
    gm_AddTime(&e->end, hours, 0, 0);
  } else
    gm_AddTime(&e->end, 0, 30, 0);
  e->from = b->id;
  if ((b->flags5aw & 0x40) != 0) {
    he_FreeEvent(e);
    return;
  }
  b->flags5aw |= 0x40;
  cm_SendSetField(b->id, 0x5a, 2, 0x40, 0);
}
/* 0x55b830, the run handler of the building event 0x1e (allocated by he_AllocUpgrade). Stage 0: without the
   building (AIJOB.bldId) the event is freed; a player's event character (kind 6) gets the news 0x17e7 about the
   building ("_NACHRICHTEN_HS_51"; the news 0x60b when the building's master has flags1b4 bit 0, else 0x5f6); for
   an event character of the kind 5 / 6 every other player gets the news 0x1c32 with the type's text 0x49c + 14 *
   type ("_NACHRICHTEN_HS_52"); the message 0x3a (cm_SendUpgradeDone) goes out for the building, its 0x5a mark 0x40 is
   cleared and the event freed. Stages -2 / -1 clear the mark and free the event */
void he_RunUpgrade(AIJOB *e) {
  AIBLD *b, *at;
  AICHAR *m, *me;
  int i, news;
  char text[0x400];

  news = 0x5f6;
  switch (e->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0) {
      m = gm_FindCharacterByMaster(b);
      if (m != 0 && (m->flags1b4 & 1) != 0)
        news = 0x60b;
      me = &ai_Chars[e->chr];
      if (me->kind == AICHAR_PLAYER) {
        txt_Format(text, TXT_MN_GEBAEUDE_EVENT_UPGRADE, b);
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, ai_Chars[e->chr].netId,
                               text, 0, news, b->id, -1, 0,
                               "_NACHRICHTEN_HS_51");
      }
      if (me->kind == AICHAR_COMPUTER || me->kind == AICHAR_PLAYER) {
        for (i = 0; i < 768; i++) {
          if ((ai_Chars[i].kind == AICHAR_PLAYER || ai_Chars[i].kind == AICHAR_NETPLAYER) && i != me->id) {
            txt_Format(text, TXT_NEV_GEGNER_UPGRADE_GEBAEUDE_AUFSTUFEN, e->chr,
                       e->chr, (TXT_GEB_KEIN_GEBAEUDE_NAME + 14) + b->type * 14);
            he_MessageBoxQuickjump(ai_Chars[i].netId, -1, text, 0, 0x607, b->id,
                                   -1, 0, "_NACHRICHTEN_HS_52");
          }
        }
      }
      cm_SendUpgradeDone(b->id);
      cm_SendSetField(b->id, 0x5a, 2, 0, 0x40);
    }
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    at = gm_BuildQuery(1, 1, e->bldId);
    if (at != 0)
      cm_SendSetField(at->id, 0x5a, 2, 0, 0x40);
    he_FreeEvent(e);
    return;
  }
}
/* 0x55ba00, the allocation handler of the event type 0x1f: both clocks now, then the due clock 1 second later (5 hours with
   gm_AllowAll); the building +0xac (none: the record is freed) is copied to +0x10 and gets the field 0x5a / 2 / 0x80
   while the 0x80 bit of its byte +0x5a is clear */

void he_AllocRoomUpgrade(AIJOB *e) {
  AIBLD *b;

  e->end = ai_Time_rec;
  e->start = ai_Time_rec;
  if (gm_AllowAll != 0)
    gm_AddTime(&e->end, 0, 0, 1);
  else
    gm_AddTime(&e->end, 5, 0, 0);
  b = gm_BuildQuery(1, 1, e->bldId);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  e->from = b->id;
  if ((b->flags5a & 0x80) == 0)
    cm_SendSetField(b->id, 0x5a, 2, 0x80, 0);
}
/* 0x55bad0, the run handler of the building event 0x1f (AIJOB.upgradeGood; its init he_AllocRoomUpgrade sets the building's 0x5a
   mark 0x80). Stage 0: the building (when found) makes one piece of the good for the own player
   (cm_SendExSellObject) and its mark 0x80 is cleared; stage 1: the event character gets the news 0x1c2b about the
   good's object in the building ("_NACHRICHTEN_HS_53"; 0x60b when the building is no kind 6 and its master is a
   kind 1 character with flags1b4 bit 0, else 0x606), a home type sends the sys message 4 (HESOLDMSG: the building,
   its object of key 4 = 2), and the event is freed. Stages -2 / -1 clear the mark and free the event */

void he_RunRoomUpgrade(AIJOB *e) {
  AIJOB *g = e;
  AIBLD *b;
  AIOBJ *o, *q;
  AICHAR *m;
  AIBTYPE *bt;
  int news;
  char text[0x400];
  HESOLDMSG msg;

  news = 0x606;
  switch (e->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0) {
      cm_SendExSellObject(b->id, -1, g->upgradeGood, 1, ai_OwnPlayer, 0);
      cm_SendSetField(b->id, 0x5a, 2, 0, 0x80);
    }
    e->stage++;
    return;
  case 1:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0) {
      o = gm_Query(b->objList, 1, 0, g->upgradeGood);
      if (o != 0) {
        bt = &ai_BTypesPtr[b->type];
        txt_Format(text, TXT_NEV_SPIELER_UPGRADE_GEBAEUDE_INNENOBJEKT_UPGRADE,
                   b, g->upgradeGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        if (bt->kind != gt_GEFAENGNIS) {
          m = gm_FindCharacterByMaster(b);
          if (m != 0 && m->kind == 1 && (m->flags1b4 & 1) != 0)
            news = 0x60b;
        }
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, ai_Chars[e->chr].netId,
                               text, 0, news, b->id, o->objId, 0,
                               "_NACHRICHTEN_HS_53");
      }
      if (gm_IsHomeType(b)) {
        q = gm_Query(b->objList, 1, 4, 2);
        msg.due = ai_Time_rec;
        gm_AddTime(&msg.due, 0, 0, 1);
        msg.sold.bld = b->id;
        msg.sold.objId = q->objId;
        cm_SendExSysMessage(CMSYS_BUILDING_SCENE, &msg);
      }
    }
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0)
      cm_SendSetField(b->id, 0x5a, 2, 0, 0x80);
    he_FreeEvent(e);
    return;
  }
}
/* 0x55bd20, the allocation handler of the demolition event 0x20 (he_RunDemolish): the building (AIJOB.bldId, when
   found) gets the message 0x5a / 2 / 0x400, the due clock is now */

void he_AllocDemolish(AIJOB *e) {
  AIBLD *b;

  b = gm_BuildQuery(1, 1, e->bldId);
  if (b != 0)
    cm_SendSetField(b->id, 0x5a, 2, 0x400, 0);
  e->end = ai_Time_rec;
}
/* 0x55bd80, the run handler of the demolition event 0x20 ("GebAbreissen"; its init he_AllocDemolish sets the building's
   0x5a mark 0x400). Stage 0 (the building found): every character working in the building (AICHAR.bld) is halted
   when it has a model and sent home (gm_CharacterHome: to its home object, else into the building), the due
   clock is set 5 minutes from now. Stage 1: unless the building is of the kind 0xf, every other player (kind 6 / 7,
   not the owner) gets the news 0x1c52 (0x5ed, "_NACHRICHTEN_HS_67") and the building is destroyed
   (cm_SendBuildingDestroyed); the event is freed. Stages -2 / -1 free the event */

void he_RunDemolish(AIJOB *e) {
  AIBLD *b;
  AICHAR *c;
  int i, homeBld, homeObj;
  char text[0x400];

  switch (e->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b == 0)
      return;
    for (i = 0; i < 768; i++) {
      c = &ai_Chars[i];
      if (c->bld == b) {
        if (c->scene != 0)
          cm_SendCharHalt(c->netId);
        if (gm_CharacterHome(c, &homeBld, &homeObj) != 0) {
          if (homeObj != -1)
            cm_SendChrGotoBuilding(c->netId, homeBld, homeObj, 0, 0,
                                   "GebAbreissen");
          else
            cm_SendChrGotoBuilding(c->netId, homeBld, -1, 0, 1, "GebAbreissen");
        }
      }
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 5, 0);
    e->stage++;
    return;
  case 1:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0 && ai_BTypesPtr[b->type].kind != gt_RATHAUS) {
      for (i = 0; i < 768; i++) {
        c = &ai_Chars[i];
        if ((c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER) && c->id != b->owner) {
          txt_Format(text, TXT_NEV_GEBAEUDE_ZERSTOERT, b->owner, b);
          he_ShowNews(c->netId, -1, text, 0, 0x5ed, "_NACHRICHTEN_HS_67");
        }
      }
      cm_SendBuildingDestroyed(b->id);
    }
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    he_FreeEvent(e);
    return;
  }
}

/* 0x55bf50, the allocation handler of the building purchase event 0x21: the building (AIJOB.bldId) gets the message
   0x5a / 2 / 0x200, the due clock is now + 10 .. 19 minutes */

void he_AllocBuyBuilding(AIJOB *e) {
  AIBLD *b;

  b = gm_FindBuildingById(e->bldId);
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, util_Random(10) + 10, 0);
  cm_SendSetField(b->id, 0x5a, 2, 0x200, 0);
}
/* 0x55bfd0, the run handler of the building purchase event 0x21 (AIJOB.buy*: the buyer offers price for the building).
   Stage 0: a building whose master is a player (kind 6 / 7) opens the event box "misc\EventMessagebox_NULL" with
   the text 0x17e8 and waits for the answer (stage 1); a computer master decides once the event is due: the
   building's equipment value (gm_EquipmentValue) times (1.5 - liking * 0.01) times a factor (15; 5 for the
   master's own home, 1.2 when it is of a lower type than the home; else 8 for a master of the kind 5 / 6 / 7 with at
   most one building of the type, 1.6 otherwise) must stay below the price. Yes (stage 1: d2_ClickId 0): the
   buyer gets the news 0x17e9, the master the price (cm_SendMoveGoodsUnchecked) and the buyer the building
   (cm_SendOwnership; also as the owner when the master owned it); no (1): the news 0x17ea; both clear the
   building's 0x5a mark 0x200 and free the event (the computer's no frees it twice, the original's). Stages -2 /
   -1 clear the mark and free the event */

void he_RunBuyBuilding(AIJOB *ev) {
  AIJOB *p = ev;
  AICHAR *buyer;
  AIBLD *b, *home;
  AIBTYPE *bt;
  int n, value;
  float factor;
  float liking;
  char text[0x400];

  switch (ev->stage) {
  case 0:
    buyer = gm_FindChar(p->buyBuyer);
    b = gm_FindBuildingById(ev->bldId);
    if (buyer == 0 || b == 0) {
      he_FreeEvent(ev);
      return;
    }
    if (ai_Chars[b->masterId].kind == AICHAR_PLAYER || ai_Chars[b->masterId].kind == AICHAR_NETPLAYER) {
      he_OpenEventSlot(ev, 0, 0, "misc\\EventMessagebox_NULL", 0x5ec);
      d2_SetForm(ev->slot->win, 0);
      io_PrintText(TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT, buyer->id, b,
                   p->buyPrice);
      ev->stage++;
      return;
    }
    if (gm_CompareTime(&ev->end, &ai_Time_rec) >= 0)
      return;
    factor = 15.0f;
    buyer = gm_FindChar(p->buyBuyer);
    b = gm_FindBuildingById(ev->bldId);
    bt = &ai_BTypesPtr[b->type];
    value = gm_EquipmentValue(b, b->level);
    if (bt->kind == gt_WOHNUNG) {
      home = ai_Chars[b->masterId].bld2;
      if (home != 0) {
        if (home == b)
          factor = 5.0f;
        else if (ai_Chars[b->masterId].bld2 != 0 &&
                 ai_Chars[b->masterId].bld2->type < b->type)
          factor = 1.2f;
      }
    } else {
      n = 0;
      /* @original bt is taken again here (the original's dead lea of the type record after the kind read) */
      bt = &ai_BTypesPtr[b->type];
      if (gm_BuildQuery(2, 4, ai_Chars[b->masterId].id, 5,
                        (unsigned char)bt->kind) != 0) {
        do
          n++;
        while (gm_BuildNext() != 0);
      }
      if (n <= 1 &&
          (ai_Chars[b->masterId].kind == AICHAR_PLAYER || ai_Chars[b->masterId].kind == AICHAR_NETPLAYER ||
           ai_Chars[b->masterId].kind == AICHAR_COMPUTER))
        factor = 8.0f;
      else
        factor = 1.6f;
    }
    liking = gm_Liking(buyer->id, b->masterId, 1) * 0.01f;
    if (p->buyPrice > (float)((1.5 - liking) * factor) * value) {
      txt_Format(text, TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ANGENOMMEN, b->owner,
                 b);
      he_MessageBoxQuickjump(buyer->netId, -1, text, 0, 0x5ec, b->id, -1, 0, 0);
      cm_SendSetField(b->id, 0x5a, 2, 2, 0x200);
      cm_SendMoveGoodsUnchecked(ai_Chars[b->masterId].netId, buyer->netId,
                                ai_OwnPlayer, p->buyPrice);
      if (b->owner == b->masterId)
        cm_SendOwnership(b->id, buyer->netId, buyer->netId);
      else
        cm_SendOwnership(b->id, buyer->netId, -1);
      cm_SendSetField(b->id, 0x5a, 2, 0, 2);
    } else {
      txt_Format(text, TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ABGELEHNT, b->owner,
                 b);
      he_MessageBoxQuickjump(buyer->netId, -1, text, 0, 0x5ec, b->id, -1, 0, 0);
      cm_SendSetField(b->id, 0x5a, 2, 0, 0x200);
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
    }
    he_FreeEvent(
        ev); /* the original's: the decline above frees the record once more */
    return;
  case 1:
    if (gfx_ClickedForm != ev->slot->win || d2_ClickId == -1)
      return;
    buyer = gm_FindChar(p->buyBuyer);
    b = gm_FindBuildingById(ev->bldId);
    if (d2_ClickId == D2CLICK_TEXT) {
      txt_Format(text, TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ANGENOMMEN, b->owner,
                 b);
      he_MessageBoxQuickjump(buyer->netId, -1, text, 0, 0x5ec, b->id, -1, 0, 0);
      cm_SendSetField(b->id, 0x5a, 2, 2, 0x200);
      cm_SendMoveGoodsUnchecked(ai_Chars[b->masterId].netId, buyer->netId,
                                ai_OwnPlayer, p->buyPrice);
      if (b->owner == b->masterId)
        cm_SendOwnership(b->id, buyer->netId, buyer->netId);
      else
        cm_SendOwnership(b->id, buyer->netId, -1);
      cm_SendSetField(b->id, 0x5a, 2, 0, 2);
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
      return;
    }
    if (d2_ClickId != 1)
      return;
    txt_Format(text, TXT_MN_GEBAEUDE_EVENT_KAUFANGEBOT_ABGELEHNT, b->owner, b);
    he_MessageBoxQuickjump(buyer->netId, -1, text, 0, 0x5ec, b->id, -1, 0, 0);
    cm_SendSetField(b->id, 0x5a, 2, 0, 0x200);
    he_ReleaseSlot(ev);
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0)
      cm_SendSetField(b->id, 0x5a, 2, 0, 0x200);
    he_ReleaseSlot(ev);
    he_FreeEvent(ev);
    return;
  }
}
/* 0x55c540, the allocation handler of the loan event 0x23 (AIJOB.loan*; run handler he_RunKredit): the
   due clock is now, the payback date is days days from now at 8:00, daysLeft = days. A posted event (opts 2) whose
   building has a player owner (kind 6 / 7) gives the owner the news 0x18d7 (the partner, the building, amount,
   interest, days, the building's money: its object of the player's moneyGood) and reports the owner for the law
   0xe with the interest (gv_Accuse) */

void he_AllocKredit(AIJOB *e) {
  AIJOB *l = e;
  AIBLD *b;
  AICHAR *owner, *partner;
  AIOBJ *o;
  int cash;
  char text[0x200];

  e->end = ai_Time_rec;
  l->loanDue = ai_Time_rec;
  gm_AddTime(&l->loanDue, l->loanDays * 24, 0, 0);
  l->loanDue.hour = 8;
  l->loanDue.min = 0;
  l->loanDue.sec = 0;
  l->loanDaysLeft = l->loanDays;
  b = gm_BuildQuery(1, 1, e->bldId);
  if (b == 0 || (e->opts & 2) == 0)
    return;
  owner = &ai_Chars[b->owner];
  partner = gm_FindChar(l->loanPartner);
  if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
    cash = 0;
    o = gm_Query(b->objList, 1, 0, ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood);
    if (o != 0)
      cash = o->count;
    txt_Format(text, TXT_MN_KREDITE_NEHMER_EVENTS_GENOMMEN, partner->id, b,
               l->loanAmount, l->loanInterest, l->loanDays, TXT_QUARTAL, cash);
    he_MessageBoxQuickjump(owner->netId, -1, text, 0, 0x5ec, b->id, -1, 0, 0);
    gv_Accuse(0xe, l->loanInterest, owner->netId, l->loanPartner, b->id);
  }
}
/* 0x55c700, the run handler of the loan event 0x23 (AIJOB.loan*), daily while the send slot exSlot is free. Stage 0: a
   posted event (opts 2) charges the interest (interest % of amount): without the partner the building's owner gets
   the news 0x18e7 and the event goes to the cm (cm_SendExSetHE); a partner short of goods value pays by
   ai_LiquidateAssets (the news 0x18e8, shown to the partner when the owner is a player), else by
   cm_SendMoveGoodsUnchecked; either way the building's roundSums[2] grows by it. A missing building prints the
   debug text "he_RunKredit(): Could not find GebaeudeId '%i'" and frees the event. Once daysLeft runs out the
   partner pays the amount back (ai_LiquidateAssets; the news 0x18e9, or 0x18ea with "_NACHRICHTEN_HS_69" when
   short), a player owner gets the news 0x18d8, and the event is freed. Stages -2 / -1 tell the owner 0x18e7 when
   the partner is gone and free the event */

void he_RunKredit(AIJOB *e) {
  AIJOB *l = e;
  AIBLD *b;
  AICHAR *owner, *partner;
  float due;
  int value, n, paid;
  char dbg[0x80];
  char text[0x400];
  char text2
      [0x800]; /* reasoned: the original's frame 0xc8c holds 0x400 more than the three buffers use */

  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
    return;
  e->exSlot = -1;
  switch (e->stage) {
  case 0:
    if (e->opts & 2) {
      b = gm_BuildQuery(1, 1, e->bldId);
      if (b != 0) {
        partner = gm_FindChar(l->loanPartner);
        owner = &ai_Chars[b->owner];
        if (partner == 0) {
          txt_Format(text, TXT_MN_KREDITE_EVENTS_NEHMER_TOT, l->loanAmount);
          he_ShowNews(owner->netId, -1, text, 0, 0x5ff, 0);
          e->exSlot = cm_SendExSetHE(-1, e);
          return;
        }
        due = l->loanAmount * (l->loanInterest * 0.01);
        value = gm_GetGoodsValue(partner);
        if (value < due) {
          n = (int)due;
          txt_Format(text2, TXT_MN_KREDITE_EVENTS_ZINS_PFAENDUNG, n);
          paid = ai_LiquidateAssets(b->id, partner, n, text2);
          b->roundSums[2] += paid;
          if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER)
            he_ShowNews(l->loanPartner, -1, text2, 0, 0x5ff, 0);
        } else {
          cm_SendMoveGoodsUnchecked(b->id, l->loanPartner, ai_OwnPlayer,
                                    (int)due);
          b->roundSums[2] += due;
        }
      } else {
        sprintf(dbg, "he_RunKredit(): Could not find GebaeudeId '%i'",
                e->bldId);
        he_FreeEvent(e);
        return;
      }
    }
    if (--l->loanDaysLeft >= 0)
      return;
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b == 0)
      break;
    owner = &ai_Chars[b->owner];
    partner = gm_FindChar(l->loanPartner);
    if ((e->opts & 2) == 0)
      break;
    value = gm_GetGoodsValue(partner);
    if (value < l->loanAmount)
      txt_Format(text, TXT_MN_KREDITE_EVENTS_KREDIT_PFAENDUNG, l->loanAmount);
    else
      txt_Format(text, TXT_MN_KREDITE_EVENTS_KREDIT_FAELLIG, l->loanAmount);
    ai_LiquidateAssets(b->id, partner, l->loanAmount, text);
    if (value < l->loanAmount)
      he_ShowNews(l->loanPartner, -1, text, 0, 0x5ff, "_NACHRICHTEN_HS_69");
    else
      he_ShowNews(l->loanPartner, -1, text, 0, 0x5ff, "");
    if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
      txt_Format(text2, TXT_MN_KREDITE_NEHMER_EVENTS_GETILGT, partner->id, b,
                 l->loanAmount);
      he_ShowNews(owner->netId, -1, text2, 0, 0x5ff, 0);
    }
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0) {
      partner = gm_FindChar(l->loanPartner);
      owner = &ai_Chars[b->owner];
      if (partner == 0) {
        txt_Format(text2, TXT_MN_KREDITE_EVENTS_NEHMER_TOT, l->loanAmount);
        he_ShowNews(owner->netId, -1, text2, 0, 0x5ff, 0);
      }
    }
    break;
  default:
    return;
  }
  he_FreeEvent(e);
}
/* 0x55cb00, the run handler of the event 0x24 (AIJOB.ev24*): stage 0 counts daysLeft down; once it is below 0 and the
   character AIJOB.ownerCh is found, a player character (kind 6 / 7) gets the long message 0x26 (to and arg[0] the
   character, from -1, now, flags 9), the character's job becomes jobId - 1 (cm_SendSetJob) and the event is freed.
   Stages -2 / -1 free the event */

void he_RunMasterExam(AIJOB *e) {
  AIJOB *w = e;
  AICHAR *c;
  AIMSG msg;

  switch (e->stage) {
  case 0:
    w->ev24DaysLeft--;
    c = gm_FindChar(e->ownerCh);
    if (w->ev24DaysLeft < 0 && c != 0) {
      if (c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER) {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_MEISTER_BESTANDEN;
        msg.to = e->ownerCh;
        msg.fromId = -1;
        msg.flags = 9;
        msg.time = ai_Time_rec;
        msg.arg[0] = e->ownerCh;
        cm_SendLongMessage(&msg);
      }
      cm_SendSetJob(c->netId, c->jobId - 1);
      he_FreeEvent(e);
    }
    return;
  case -2:
  case -1:
    he_FreeEvent(e);
    return;
  }
}

/* 0x55cc10, the run handler of the master exam announcement, event 0x25 (its init he_RunDueNow), once due. Stage 0
   opens the event box "Berufe\Messagebox_Meisterpruefung" (picture 0x5fd; none: the event is freed); for the
   character AIJOB.ownerCh it speaks the training voice of its title group (gm_TitleGroup of its jobId: the
   "BERUF_TRAINING_SPIELER_MAENNLICH" / "_WEIBLICH" variant group - 1, from the ADDON_ bank for the groups above
   12) and prints the text 0x159a (the character, the text 0x1556 + titles left + 1, the group's text from 0x159b,
   0x15ab for a woman); stage 1. Stage 1 waits for the answer: yes (d2_ClickId 0) selects the object of the
   kind 0x13 of the character's home bld2 in the panel (sv_SelectPanelObject), yes and no (1) close the box and
   free the event. Stages -2 / -1 close and free */
void he_RunMasterExamNotice(AIJOB *ev) {
  AICHAR *c;
  AIOBJ *o;
  struct SBBANK *bank;
  int left, group, text;

  if (gm_CompareTime(&ai_Time_rec, &ev->end) < 0)
    return;
  switch (ev->stage) {
  case 0:
    he_OpenEventSlot(ev, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5fd);
    if (ev->slot == 0) {
      he_FreeEvent(ev);
      return;
    }
    c = gm_FindChar(ev->ownerCh);
    if (c != 0) {
      left = gm_TitlesLeft(c->jobId) + 1;
      text = (c->sex != 0 ? 0x10 : 0) + 0x159b;
      group = gm_TitleGroup(c->jobId);
      if (c->sex == 0) {
        if (group <= 12) {
          bank = sb_FindBank("BERUF_TRAINING_SPIELER_MAENNLICH");
          snd_QueueVoice(-8, bank, "BERUF_TRAINING_SPIELER_MAENNLICH",
                         group - 1, 0);
        } else {
          bank = sb_FindBank("ADDON_BERUF_TRAINING_SPIELER_MAENNLICH");
          snd_QueueVoice(-8, bank, "BERUF_TRAINING_SPIELER_MAENNLICH",
                         group - 13, 0);
        }
      } else {
        if (group <= 12) {
          bank = sb_FindBank("BERUF_TRAINING_SPIELER_WEIBLICH");
          snd_QueueVoice(-8, bank, "BERUF_TRAINING_SPIELER_WEIBLICH", group - 1,
                         0);
        } else {
          bank = sb_FindBank("ADDON_BERUF_TRAINING_SPIELER_WEIBLICH");
          snd_QueueVoice(-8, bank, "BERUF_TRAINING_SPIELER_WEIBLICH",
                         group - 13, 0);
        }
      }
      io_PrintText(TXT_BERUF_ANNOUNCE, c->id,
                   left + (TXT_PROZESS_7_STRAFEN_HINRICHTUNGSART + 4),
                   group + text, 4);
    }
    ev->stage++;
    return;
  case 1:
    if (gfx_ClickedForm != ev->slot->win || d2_ClickId == -1)
      return;
    if (d2_ClickId == D2CLICK_TEXT) {
      c = gm_FindChar(ev->ownerCh);
      if (c->bld2 != 0) {
        o = gm_Query((void *)c->bld2->objList, 2, 0, ob_ARBEITSZIMMER, 6);
        sv_SelectPanelObject(c->bld2, o->objId, "");
      }
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
      return;
    }
    if (d2_ClickId == 1) {
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
    }
    return;
  case -2:
  case -1:
    he_ReleaseSlot(ev);
    he_FreeEvent(ev);
    return;
  }
}
/* 0x55ce00, the allocation handler of the passed master exam event 0x26: the event 0x25 record of the same character
   is ended (stage -1), the due clock is now */

void he_AllocMasterExamPass(AIJOB *e) {
  AIJOB *exam;

  gm_FindChar(e->ownerCh);
  exam = he_FindEvent(2, 2, e->chr, 0, HE_MEISTER_PRUEFUNG_MSG);
  if (exam != 0)
    exam->stage = -1;
  e->end = ai_Time_rec;
}
/* 0x55ce60, the run handler of the passed master exam, event 0x26 (AIJOB.examPass*), on the player's own machine
   (ai_PlayerId is AIJOB.chr) while a game runs and once started; the first run notes the character's job and
   newJob = job - 1. Stage 0 opens the event box "Berufe\Meisterpruefung_BESTANDEN" (none: the event is freed),
   prints the text 0x15c3 (the player's name, now, the new job's title text 0x130 + newJob (0x18f for a woman), the
   group's text, the text 0x158a + group), gives the character newJob (cm_SendSetJob) and, for a kind 5 / 6 / 7
   character, tells every other player the news 0x1c1f and clears its flags1c8 bit 31. Stage 1 queues the
   ceremony voices: a fanfare by the titles left, "SELBST", the job list "brk_<group>" (the BERUF_LISTE bank of
   the sex, ADDON_ for the groups above 12), the building list, "GEZEICHNET", the signature
   "_BERUFE_VEREINIGUNG_UNTERSCHRIFT" and the click. Stage 2 waits for the box's answer (or a confirmed slot)
   and closes and frees it. Stages -2 / -1 close and free */

void he_RunMasterExamPassed(AIJOB *e) {
  AIJOB *x = e;
  AICHAR *c, *o;
  struct SBBANK *list, *sign, *bld, *self;
  int i, group, left, sexText;
  char bank[0x40];
  char text[0x400];

  if (ai_PlayerId != e->chr || ai_GameState == 0)
    return;
  if (gm_CompareTime(&e->start, &ai_Time_rec) > 0)
    return;
  if (x->examPassNewJob == 0) {
    c = gm_FindChar(e->ownerCh);
    if (c != 0) {
      x->examPassJob = c->jobId;
      x->examPassNewJob = c->jobId - 1;
    }
  }
  switch (e->stage) {
  case 0:
    he_OpenEventSlot(e, 0, 0, "Berufe\\Meisterpruefung_BESTANDEN", 0x5ec);
    if (e->slot == 0) {
      he_FreeEvent(e);
      return;
    }
    d2_SetForm(e->slot->win, 0);
    d2_CentreViewWindows(e->slot->win);
    c = gm_FindChar(e->ownerCh);
    sexText = (c->sex != 0 ? 0x5f : 0) + TXT_BERUFE_MAENNLICH;
    group = gm_TitleGroup(x->examPassJob);
    left = gm_TitlesLeft(x->examPassJob) + 1;
    d2_SetForm(e->slot->win, 1);
    io_PrintText(TXT_BERUF_URKUNDE, ai_PlayerSlotsArr[ai_OwnPlayer].townName,
                 &ai_Time_rec, x->examPassNewJob + sexText,
                 (int)((float)((left - 1) * 0.5) + (group * 3 + (TXT_BERUF_STUFE + 2))),
                 group + TXT_BERUF_BERUFSKLASSEN);
    cm_SendSetJob(c->netId, x->examPassNewJob);
    if (c->kind == AICHAR_PLAYER || c->kind == AICHAR_NETPLAYER || c->kind == AICHAR_COMPUTER) {
      txt_Format(text, TXT_NEV_BEFOERDERUNG_BERUF, c->id,
                 x->examPassJob + sexText, x->examPassNewJob + sexText);
      for (i = 0; i < 768; i++) {
        o = &ai_Chars[i];
        if ((o->kind == AICHAR_PLAYER || o->kind == AICHAR_NETPLAYER) && o->netId != c->netId)
          he_ShowNews(o->netId, -1, text, 0, 0x5fe, 0);
      }
      c->flags1c8 &= 0x7fffffff;
    }
    e->stage++;
    return;
  case 1:
    c = gm_FindChar(e->ownerCh);
    group = gm_TitleGroup(x->examPassJob);
    left = gm_TitlesLeft(x->examPassJob) + 1;
    sprintf(bank, "brk_%02i", group);
    self = sb_FindBank("BERUF_BESTANDEN");
    if (group > 12) {
      if (c->sex == 0)
        list = sb_FindBank("ADDON_BERUF_LISTE_MAENNLICH");
      else
        list = sb_FindBank("ADDON_BERUF_LISTE_WEIBLICH");
      bld = sb_FindBank("ADDON_GEBAEUDE_LISTE");
      sign = sb_FindBank("ADDON_BERUFE_VEREINIGUNG_UNTERSCHRIFT");
    } else {
      if (c->sex == 0)
        list = sb_FindBank("BERUF_LISTE_MAENNLICH");
      else
        list = sb_FindBank("BERUF_LISTE_WEIBLICH");
      bld = sb_FindBank("GEBAEUDE_LISTE");
      sign = sb_FindBank("BERUFE_VEREINIGUNG_UNTERSCHRIFT");
    }
    if (left < 3)
      snd_QueueVoice(-7, 0, "FanfarePositivKurz", -1, 0);
    else if (left < 5)
      snd_QueueVoice(-7, 0, "FanfarePositivMittel", -1, 0);
    else
      snd_QueueVoice(-7, 0, "FanfarePositivLang", -1, 0);
    snd_QueueVoice(-6, self, "SELBST", 1, 0);
    snd_QueueVoice(-8, list, bank, left - 2, 0);
    snd_QueueVoice(-6, self, "SELBST", 0, 0);
    left--;
    snd_QueueVoice(-8, bld, bank, (int)(3.0 - (left + 1.0) * 0.5), 0);
    snd_QueueVoice(-6, self, "GEZEICHNET", -1, 0);
    snd_QueueVoice(-8, sign, "_BERUFE_VEREINIGUNG_UNTERSCHRIFT",
                   group > 12 ? group - 13 : group - 1, 0);
    snd_QueueVoice(-7, 0, "MausclickLinks_s_01", -1, 0);
    e->stage++;
    return;
  case 2:
    if (e->slot == 0) {
      e->stage = 0;
      return;
    }
    if (gfx_ClickedForm != e->slot->win &&
        (he_SlotConfirmed == 0 || he_ActiveSlot != e->slot))
      return;
    if (d2_ClickId != -1 ||
        (he_SlotConfirmed != 0 && he_ActiveSlot == e->slot)) {
      if (d2_ClickId != D2CLICK_TEXT) {
        if (d2_ClickId == 1 || he_SlotConfirmed != 0) {
          he_ReleaseSlot(e);
          he_FreeEvent(e);
          he_SlotConfirmed = 0;
        }
      } else {
        he_ReleaseSlot(e);
        he_FreeEvent(e);
      }
    }
    return;
  case -2:
  case -1:
    he_ReleaseSlot(e);
    he_FreeEvent(e);
    return;
  }
}

/* 0x55d310, the allocation handler of the event type 0x27: the building +0xac (none: the record is freed) is asked for its
   skill 0x10 / 1, the due clock is now + 0x18 hours with its minute field cleared */
void he_AllocMoneyMessenger(AIJOB *e) {
  AIBLD *b;

  b = gm_BuildQuery(1, 1, e->bldId);
  if (b != 0) {
    gm_BuildingSkill(b, 0x10, 1);
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0x18, 0, 0);
    e->end.min = 0;
  } else {
    he_FreeEvent(e);
  }
}
/* 0x55d390, the run handler of the event type 0x27 (a payment from a player into a building): stages -2 / -1 free the
   record, a later stage leaves it; at stage 0 the building AIJOB.bldId (none: freed) gets the amount in the paying
   player's money good (cm_SendExSellObject, the good GMPLAYERSLOT.moneyGood of the player slot AIJOB.payer), the
   event character the news 0x190b (the player's name, the amount); then the record is freed */
void he_RunMoneyMessenger(AIJOB *e) {
  AIJOB *p = e;
  AIBLD *b;
  char text[0x400];

  switch (e->stage) {
  case -2:
  case -1:
    he_FreeEvent(e);
    break;
  case 0:
    b = gm_BuildQuery(1, 1, e->bldId);
    if (b != 0) {
      txt_Format(text, TXT_MN_GELDWECHSEL_GEBER_EVENTS,
                 ai_PlayerSlotsArr[p->payer].name, p->ev27Amount);
      he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5ff, (char *)0);
      cm_SendExSellObject(b->id, -1, ai_PlayerSlotsArr[p->payer].moneyGood,
                          p->ev27Amount, ai_OwnPlayer, 0);
    }
    he_FreeEvent(e);
    break;
  }
}
/* 0x55d490, the allocation handler of the harvest event: due in a second, stage 0; the building harvestBld, its plant
   harvestPlant and the worker harvestWorker. A plant missing or held by another event (fallId) lets the worker leave
   the building's group and frees the record, as does a missing worker or one already harvesting (job kind 0x28).
   Else the worker joins the group at the building's object 0xfd, the plant is taken under the event's id
   (cm_SetPlant, fall 1; its send slot to harvestSlot), no script runs yet and the plant's type is noted */
void he_AllocHarvest(AIJOB *e) {
  AIBLD *b;
  AICHAR *c;
  G15PLANT *pl, *plants;
  AIOBJ *o;

  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 0, 1);
  e->stage = 0;
  b = gm_BuildQuery(1, 1, e->harvestBld);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  plants = b->plants;
  pl = veg_FindPlantId(plants, e->harvestPlant);
  c = gm_FindChar(e->harvestWorker);
  if (pl == 0 || pl->fallId != -1) {
    if (c != 0)
      sv_MoveToGroup(b, 0, c->id, 0);
    he_FreeEvent(e);
    return;
  }
  if (c == 0 || c->jobKind == HE_ERNTEN) {
    he_FreeEvent(e);
    return;
  }
  o = gm_Query(b->objList, 1, 0, ob_AUSSEN_RAUM);
  sv_MoveToGroup(b, o, c->id, e);
  e->harvestSlot = cm_SetPlant(e->harvestBld, pl->x, pl->z, pl->type, 1, e->id);
  e->harvestType = pl->type;
  e->harvestScript = -1;
}
/* 0x55d5c0, the run handler of the harvest event, by its stage (the jump table 0x55dbc0 after the code): the building
   harvestBld, its plant harvestPlant and the worker harvestWorker; a missing plant or one another event holds (fallId)
   lets the worker leave the building's group (0x524260) and frees the record. Stage 0 waits for the plant message slot,
   then in the building's scene plays the cutscene "Ernten_start_<tree>" ("%slocations/<type>/<script>_<type>.esc" at
   the spot "sp_<worker>", the worker's scene character runs it), else drops the slot; due in a second. Stage 1: due in
   the plant's state x the goods' work time / 4 minutes. Stage 2 stops the script and plays "Ernten_end_<tree>"; due in
   ten minutes. Stage 3 clears the plant (cm_SetPlant), sells the yield 1 << (state - 1) of the goods into the store
   object 0x2a (0x4c4880), posts the next harvest order (message 0x28, ai_SendJobOrders' kind) for the first plant of
   the same tree at the same or a later state within the tree's reach, lets the worker go and frees the record.
   Stages -2 / -1 put the plant back under the event's id and free the record. The case -2 / -1 body and the shared
   tails lie after the last case (0x55db60 ..), the jump table after them: one function, 0x55d5c0 .. 0x55dbd8. */

void he_RunHarvest(AIJOB *e) {
  AIBLD *b;
  AICHAR *c;
  G15PLANT *pl, *plants, *ripe;
  G15TREE *t;
  AIBTYPE *bt;
  EVTSCRIPT *sc;
  AIOBJ *store;
  AIGOOD *g;
  struct CHARACTER *ch;

  int i, size;
  char spot[0x40];
  char path[0x80];
  char name[0x80];

  b = gm_BuildQuery(1, 1, e->harvestBld);
  if (b == 0) {
    he_FreeEvent(e);
    return;
  }
  plants = b->plants;
  pl = veg_FindPlantId(plants, e->harvestPlant);
  c = gm_FindChar(e->harvestWorker);
  if (pl == 0 || c == 0 || (pl->fallId != -1 && pl->fallId != e->id)) {
    if (c != 0)
      sv_MoveToGroup(b, 0, c->id, 0);
    he_FreeEvent(e);
    return;
  }
  ch = c->scene;
  t = veg_FindType(pl->type);
  switch (e->stage) {
    AIMSG m;

  case 0:
    if (cm_GetSlotState(e->harvestSlot) == CM_SLOT_PENDING)
      return;
    if (d3_CurrentScene == init_BuildingSceneUniverse(b)) {
      struct VFSDIR *dir;
      bt = &ai_BTypesPtr[b->type];
      sprintf(name, "Ernten_start_%s", t->name);
      sprintf(path, "%slocations/%s/%s_%s.esc", evt_Path, bt->name, name,
              bt->name);
      if (vfs_FindFile(path, vfs_Root, &dir) != 0 &&
          (sc = evt_LoadScript(path)) != 0) {
        sprintf(spot, "sp_%i", e->harvestWorker);
        evt_RunScriptArgs(sc, 3, spot, pl->obj, pl->state / t->states);
        sc->character = ch;
        ch->scriptId = sc->id;
        e->harvestScript = sc->id;
      }
    } else
      e->harvestSlot = -1;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0, 1);
    e->stage++;
    break;
  case 1:
    e->harvestSlot = -1;
    g = (&ai_Goods[pl->type]);
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, (int)(pl->state * g->workTime * 0.25), 0);
    e->stage++;
    return;
  case 2:
    if (e->harvestScript != -1)
      evt_Stop(evt_FindById(e->harvestScript));
    if (d3_CurrentScene == init_BuildingSceneUniverse(b)) {
      struct VFSDIR *dir;
      bt = &ai_BTypesPtr[b->type];
      sprintf(name, "Ernten_end_%s", t->name);
      sprintf(path, "%slocations/%s/%s_%s.esc", evt_Path, bt->name, name,
              bt->name);
      if (vfs_FindFile(path, vfs_Root, &dir) != 0 &&
          (sc = evt_LoadScript(path)) != 0) {
        sprintf(spot, "sp_%i", e->harvestWorker);
        evt_RunScriptArgs(sc, 3, spot, pl->obj, pl->state / t->states);
        sc->character = ch;
        ch->scriptId = sc->id;
        e->harvestScript = sc->id;
      }
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 10, 0);
    e->stage++;
    return;
  case 3:
    cm_SetPlant(e->harvestBld, pl->x, pl->z, 0, 0, -1);
    store = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE, 6);
    if (store != 0)
      cm_SendExSellObject(store->objId, -1, pl->type, 1 << (pl->state - 1),
                          ai_OwnPlayer, 0);
    ripe = 0;
    for (i = 0; i < 0x40; i++) {
      if (plants[i].state != -1 && plants[i].id != e->harvestPlant &&
          plants[i].state >= pl->state && pl->type == plants[i].type &&
          pl->x < t->size + plants[i].x + 2 &&
          pl->x > plants[i].x - (size = t->size) - 2 &&
          pl->z < size + plants[i].z + 2 && pl->z > plants[i].z - size - 2) {
        ripe = &plants[i];
        break;
      }
    }
    if (ripe != 0) {
      i = ripe->id;
      memset(&m, 0, sizeof(m));
      m.type = HE_ERNTEN;
      m.to = ai_Chars[e->chr].netId;
      m.nIds = 1;
      m.fromId = b->id;
      m.time = ai_Time_rec;
      m.arg[0] = b->id;
      m.reserved14 = 0;
      m.arg[3] = i;
      m.arg[1] = e->harvestWorker;
      m.flags = 1;
      cm_SendLongMessage(&m);
    }
    sv_MoveToGroup(b, 0, c->id, 0);
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    cm_SetPlant(e->harvestBld, pl->x, pl->z, pl->type, 0, e->id);
    he_FreeEvent(e);
    return;
  }
}
/* 0x55dbe0, the run handler of the dismissal event 0x31 ("Entlassen"): stages -2 / -1 free the record, a later stage
   leaves it. At stage 0 the worker AIJOB.dismissWorker (missing or dead: stage -1) loses its building (AICHAR.bld is sent
   as 0); the building's owner's liking of it drops to -30 at most (cm_SendRelations by -30 - the liking when that is
   above -30, else by 0). The worker is cleared and halted and sent home (gm_CharacterHome: to its home object, else
   into the building); the record is freed */
void he_RunDismissal(AIJOB *ev) {
  AIJOB *d = ev;
  AICHAR *c;
  int drop = 0;
  int homeBld, homeObj;

  switch (ev->stage) {
  case -2:
  case -1:
    he_FreeEvent(ev);
    break;
  case 0:
    c = gm_FindChar(d->dismissWorker);
    if (c == 0 || c->health == 0) {
      ev->stage = -1;
      return;
    }
    drop = 0;
    if (c->bld != 0) {
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValue(4, 1, (char *)&c->bld - cm_FieldObject, &drop);
      cm_SendFieldValues();
      if (gm_Opinion(c->bld->owner, c->id) > -30)
        drop = -30 - gm_Opinion(c->bld->owner, c->id);
      cm_SendRelations(ai_Chars[c->bld->owner].netId, c->netId, drop, 1);
    }
    cm_SendCharClear(c->netId, 0, 0);
    cm_SendCharHalt(c->netId);
    if (gm_CharacterHome(c, &homeBld, &homeObj) != 0) {
      if (homeObj != -1)
        cm_SendChrGotoBuilding(c->netId, homeBld, homeObj, 0, 0, "Entlassen");
      else
        cm_SendChrGotoBuilding(c->netId, homeBld, -1, 0, 1, "Entlassen");
    }
    he_FreeEvent(ev);
    break;
  }
}
#define HE_PROMOTION_BIT                                                       \
  0x1000000 /* bit 24 of AICHAR.flags1cc: the promotion alloc handler 0x55dd70 sets it, the run handler 0x55de30 clears it (cm_SendSetField(id, 0x1cc, 4, bit, 0)); the meaning is a reasoned guess */

/* 0x55dd70, the allocation handler of the event type 0x32 (the promotion, its run handler 0x55de30): when another record of
   the type 0x32 is already running for the same figure (+0xac) this one is freed; else +0xb0 = -1, the due clock is now + 1
   second and a figure that does not exist frees the record; a record with the option bit 2 sends the field 0x1cc / 4 /
   HE_PROMOTION_BIT to the figure */

void he_AllocPromotion(AIJOB *j) {
  AIJOB *e;
  AICHAR *p;

  for (e = he_FindEvent(1, 0, HE_BEFOERDERN); e != 0; e = he_NextEvent()) {
    if (e != j && j->ownerCh == e->ownerCh) {
      he_FreeEvent(j);
      return;
    }
  }
  j->dropSlot = -1;
  j->end = ai_Time_rec;
  gm_AddTime(&j->end, 0, 0, 1);
  p = gm_FindChar(j->ownerCh);
  if (p == 0) {
    he_FreeEvent(j);
    return;
  }
  if ((j->opts & 2) != 0)
    cm_SendSetField(p->netId, 0x1cc, 4, HE_PROMOTION_BIT, 0);
}
/* 0x55de30, the run handler of the promotion event 0x32 (its alloc handler he_AllocPromotion), by its stage (the jump
   table 0x55e168 after the code); it waits for the event's send slot, needs the character AIJOB.ownerCh (missing: freed)
   and, while the character's model stands in a building, that it is the event's building AIJOB.from. Stage 0: with the
   option 2 the old rank is dropped (gm_DropRank, its slot to dropSlot). Stage 1 (not with the option 4): once the drop
   is sent the event is posted (cm_SendExSetHE 2). Stage 2 stops the script the scene character runs. Stage 3, once it
   runs none: the scene character is made anew in its scene at its place and angles (gm_CreateCharModel, keeping its
   groups and the object in its right hand) and plays "Effekte/befoerdern.esc" there. Stages 2 / 3 without a scene
   character and 3 / -2 / -1 end the event: with the option 2 HE_PROMOTION_BIT is cleared again, the record is freed */
void he_RunPromotion(AIJOB *e) {
  AICHAR *c;
  AIBLD *b;
  struct CHARACTER *ch;
  EVTSCRIPT *sc;
  char *s, *d;
  int group, scriptGroup;
  D3VECTOR4 pos;
  D3VECTOR4 rot;

  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
    return;
  c = gm_FindChar(e->ownerCh);
  if (c == 0) {
    he_FreeEvent(e);
    return;
  }
  if (c->scene != 0 && (b = gm_FindBuildingById(e->from)) != 0 &&
      c->scene->group != b->id)
    return;
  switch (e->stage) {
  case 0:
    if ((e->opts & 2) != 0)
      e->dropSlot = gm_DropRank(c);
    e->stage++;
    return;
  case 1:
    if ((e->opts & 4) != 0)
      return;
    if (e->dropSlot != -1 && cm_GetSlotState(e->dropSlot) == CM_SLOT_PENDING)
      return;
    e->dropSlot = -1;
    e->exSlot = cm_SendExSetHE(2, e);
    return;
  case 2:
    if (c->scene == 0) {
      if ((e->opts & 2) != 0)
        cm_SendSetField(c->netId, 0x1cc, 4, 0, HE_PROMOTION_BIT);
      he_FreeEvent(e);
      return;
    }
    if (c->scene->scriptId != -1)
      evt_Stop(evt_FindById(c->scene->scriptId));
    e->stage++;
    return;
  case 3:
    if (c->scene->scriptId != -1)
      return;
    if (c->scene != 0) {
      int saved = d3_CurrentScene;
      int scene = d3t_SceneIndex(c->scene->scene);
      char hand[0x80] = "";

      d3if_SelectScene(scene, 1);
      ch = c->scene;
      pos.x = ch->obj->pos.x;
      pos.y = ch->obj->pos.y;
      pos.z = ch->obj->pos.z;
      rot.x = ch->obj->rotation.x;
      rot.y = ch->obj->rotation.y;
      rot.z = ch->obj->rotation.z;
      group = ch->group;
      scriptGroup = ch->scriptGroup;
      s = ch->handObject;
      d = hand;
      while ((*d++ = *s++) != 0)
        ;
      ch_Delete(ch);
      c->scene = 0;
      c->ownName[0] = 0;
      c->scene = gm_CreateCharModel(c, scene, &pos.v, &rot.v, 0, 0);
      if (c->scene != 0) {
        c->scene->group = group;
        c->scene->scriptGroup = scriptGroup;
        if (hand[0] != 0)
          ch_SetHandObject(c->scene, 2, hand);
        sc = evt_Load("Effekte/befoerdern.esc");
        if (sc != 0) {
          evt_RunScriptArgs(sc, 5, (int)pos.x, (int)pos.y, (int)pos.z, 0x28,
                            0xb4);
          if (scriptGroup != -1)
            sc->group = scriptGroup;
          else
            sc->group = group;
          sc->ownScene = 1;
        }
      }
      d3if_SelectScene(saved, 1);
    }
    if ((e->opts & 2) != 0)
      cm_SendSetField(c->netId, 0x1cc, 4, 0, HE_PROMOTION_BIT);
    he_FreeEvent(e);
    return;
  case -2:
  case -1:
    if ((e->opts & 2) != 0)
      cm_SendSetField(c->netId, 0x1cc, 4, 0, HE_PROMOTION_BIT);
    he_FreeEvent(e);
    return;
  }
}
/* 0x55e180, the allocation handler of the event 0x33 (a worker quits, he_RunWorkerQuits): the character AIJOB.ownerCh
   must exist and not be kind 0x14, else the record is freed; the due clock is the start clock */

void he_AllocWorkerQuits(AIJOB *ev) {
  AICHAR *c;

  c = gm_FindChar(ev->ownerCh);
  if (c != 0 && c->kind != 0x14) {
    ev->end = ev->start;
    return;
  }
  he_FreeEvent(ev);
}
/* 0x55e1d0, the run handler of the event 0x33 (its alloc handler he_AllocWorkerQuits), a worker who quits: stages -2 / -1 free
   the record, a later stage leaves it. At stage 0 the character AIJOB.ownerCh must still work in a building (AICHAR.bld)
   whose owner it likes -26 or less (gm_Opinion), else the record is freed. It is cleared and halted, loses its building
   (AICHAR.bld sent as 0) and is sent home (gm_CharacterHome: to its home object, else into the building; the walk tag
   "Entlassen"); the owner's liking of it drops by 5 and the owner gets the message box 0x1bac (the character, the
   building; 0x5f2, quick jump to the building's main object, "_NACHRICHTEN_HS_01"); the record is freed */
void he_RunWorkerQuits(AIJOB *ev) {
  AICHAR *c;
  AIBLD *b;
  AIOBJ *o;
  int v = 0;
  int homeBld, homeObj;
  char text[0x400];

  switch (ev->stage) {
  case -2:
  case -1:
    he_FreeEvent(ev);
    break;
  case 0:
    c = gm_FindChar(ev->ownerCh);
    if (c == 0 || c->bld == 0 || gm_Opinion(c->bld->owner, c->id) > -26) {
      he_FreeEvent(ev);
      return;
    }
    cm_SendCharClear(c->netId, 0, 0);
    cm_SendCharHalt(c->netId);
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldValue(4, 1, (char *)&c->bld - cm_FieldObject, &v);
    cm_SendFieldValues();
    if (gm_CharacterHome(c, &homeBld, &homeObj) != 0) {
      if (homeObj != -1)
        cm_SendChrGotoBuilding(c->netId, homeBld, homeObj, 0, 0, "Entlassen");
      else
        cm_SendChrGotoBuilding(c->netId, homeBld, -1, 0, 1, "Entlassen");
    }
    v = -5;
    cm_SendRelations(ai_Chars[c->bld->owner].netId, c->netId, v, 1);
    o = gm_BuildingMainObject(c->bld);
    txt_Format(text, TXT_NEV_ARBEITER_MINUS, c->id, c->bld);
    b = c->bld;
    he_MessageBoxQuickjump(ai_Chars[b->owner].netId, -1, text, 0, 0x5f2, b->id,
                           o->objId, 0, "_NACHRICHTEN_HS_01");
    he_FreeEvent(ev);
    break;
  }
}
/* 0x55e3a0, the allocation handler of the events 0x24, 0x34, 0x54 and 0x94: the due clock is the start clock */

#ifndef REGUILD_TARGET_tl /* the TL defines it in he_grave, before he_RunGraveyardTheft (tl:0x5615d0) */
void he_AllocDueIsStart(AIJOB *ev) { ev->end = ev->start; }
#endif
/* 0x55e3d0, the run handler of the event 0x34 (its alloc handler he_AllocDueIsStart), a worker who steals: stages -2 / -1 free
   the record, a later stage leaves it. At stage 0 the character AIJOB.ownerCh must work in a building (AICHAR.bld)
   whose owner it likes -26 or less (gm_Opinion), else the record is freed. One good of the building's store (the
   object 0x2a, else 0x116; up to 0x20 goods of its list) is picked at random and taken out of the store
   (cm_SendExSellObject to nobody, one piece); the event character gets the message box 0x1bb9 (the building, the
   good's name 0x9a8 + 2 * good, its price; 0x5f2, quick jump to the building's main object, "_NACHRICHTEN_HS_09");
   the record is freed (reasoned: a theft, from the dislike and the good leaving the store unpaid) */
void he_RunWorkerTheft(AIJOB *e) {
  AICHAR *c;
  AIBLD *b;
  AIOBJ *store, *o, *g;
  AIOBJ *goods[0x20];
  int n, price;
  char text[0x400];

  switch (e->stage) {
  case -2:
  case -1:
    he_FreeEvent(e);
    break;
  case 0:
    c = gm_FindChar(e->ownerCh);
    if (c == 0 || (b = c->bld) == 0 || gm_Opinion(b->owner, c->id) > -26) {
      he_FreeEvent(e);
      return;
    }
    store = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
    if (store == 0)
      store = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE_ALLGEMEIN);
    o = gm_BuildingMainObject(b);
    if (store != 0) {
      n = 0;
      memset(goods, 0, sizeof(goods));
      for (g = gm_Query(store->list, 1, 5); g != 0; g = gm_QueryNext())
        goods[n++] = g;
      if (n != 0 && (g = goods[util_Random(n)]) != 0) {
        price = (int)gm_GoodsPrice(g->id, ai_OwnPlayer);
        cm_SendExSellObject(-1, store->objId, g->id, 1, ai_OwnPlayer, 0);
        txt_Format(text, TXT_NEV_ARBEITER_DIEBSTAHL, c->bld, TXT_OBJ_KEIN_OBJEKT_NAME + 2 * g->id,
                   price);
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5f2,
                               b->id, o->objId, 0, "_NACHRICHTEN_HS_09");
      }
    }
    he_FreeEvent(e);
    break;
  }
}
/* 0x55e5c0, the allocation handler of the event 0x38 (he_RunCarousal): the due clock is the game clock plus 4 hours */

void he_AllocCarousal(AIJOB *ev) {
  ev->end = ai_Time_rec;
  gm_AddTime(&ev->end, 4, 0, 0);
}
/* 0x55e600, the run handler of the event 0x38 (its alloc handler he_AllocCarousal makes it due in 4 hours): stages -2 / -1
   free the record, a later stage leaves it. At stage 0 the building AIJOB.from (none: freed) is looked up and the
   event character's relation to every character working there (AICHAR.bld) changes by 20 times AIJOB.ev38Amount /
   gm_PlayerFactor (1000, the own player); an event character of the kind 6 / 7 (a player) gets the message box
   0x19ab (the building; 0x5ec, quick jump to it); the record is freed */
void he_RunCarousal(AIJOB *e) {
  AIJOB *x = e;
  AIBLD *b;
  int i, d;
  char text[0x100];

  switch (e->stage) {
  case -2:
  case -1:
    he_FreeEvent(e);
    break;
  case 0:
    b = gm_BuildQuery(1, 1, e->from);
    if (b == 0) {
      he_FreeEvent(e);
      return;
    }
    d = x->ev38Amount / gm_PlayerFactor(1000, ai_OwnPlayer) * 20;
    for (i = 0; i < 768; i++) {
      if (ai_Chars[i].id != 0xffff && ai_Chars[i].bld == b)
        cm_SendRelations(ai_Chars[e->chr].netId, ai_Chars[i].netId, d, 0);
    }
    if (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) {
      txt_Format(text, TXT_MN_GELAGE_EVENT, b);
      he_MessageBoxQuickjump(ai_Chars[e->chr].netId, ai_Chars[e->chr].netId,
                             text, 0, 0x5ec, b->id, -1, 0, (char *)0);
    }
    he_FreeEvent(e);
    break;
  }
}
/* 0x55e730, the run handler of the event 0x39 (AIJOB.bail*, its alloc handler he_AllocBribeOrRansom): the held character
   and the payer (gm_FindChar; either gone: the record is freed). A payer that is no player (kind 6 / 7) waits for
   the due time and then decides (stage 2); stages -2 / -1 close the slot and free the record. Stage 0 opens
   "Berufe\Messagebox_Meisterpruefung" (0x5ec) and prints the request 0x19b2 (the held character, the amount);
   stage 1 reads the answer: yes tells the held character 0x19b3 (the payer) and frees it (message 0x5b takes its
   held rounds back), no tells it 0x19b4 (the payer, the amount). Stage 2 pays by gm_LikingChance (the amount
   against 16000 per held round): paid as yes, refused as no and the held character's relation to the payer
   changes (cm_SendRelations 10, 1) */
void he_RunBribeJailer(AIJOB *e) {
  AIJOB *x = e;
  AICHAR *held, *payer;
  char text[0x100];

  held = gm_FindChar(x->bailHeld);
  payer = gm_FindChar(x->bailPayer);
  if (held == 0 || payer == 0) {
    he_FreeEvent(e);
    return;
  }
  if (payer->kind != AICHAR_PLAYER && payer->kind != AICHAR_NETPLAYER) {
    if (gm_CompareTime(&e->end, &ai_Time_rec) > 0)
      return;
    e->stage = 2;
  }
  switch (e->stage) {
  case 0:
    he_OpenEventSlot(e, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
    d2_SetForm(e->slot->win, 0);
    io_PrintText(TXT_MN_KERKER_BESTECHEN_EVENT_MEISTER, held->id, x->bailAmount,
                 held->id, held->id);
    e->stage++;
    return;
  case 1:
    if (gfx_ClickedForm != e->slot->win || d2_ClickId == -1)
      return;
    if (d2_ClickId == D2CLICK_TEXT) {
      txt_Format(text, TXT_MN_KERKER_BESTECHEN_EVENT_ANTWORT, payer->id);
      he_ShowNews(held->netId, held->netId, text, 0, 0x5fa, 0);
      cm_SendMessage5b(held->netId, -held->heldRounds, 0);
    } else if (d2_ClickId == 1) {
      txt_Format(text, TXT_MN_KERKER_BESTECHEN_EVENT_ANTWORT + 1, payer->id,
                 x->bailAmount);
      he_ShowNews(held->netId, held->netId, text, 0, 0x5fa, 0);
    }
    /* fall through: the answer closes the slot */
  case -2:
  case -1:
    he_ReleaseSlot(e);
    he_FreeEvent(e);
    break;
  case 2:
    if (gm_LikingChance(held->id, payer->id, x->bailAmount,
                        held->heldRounds * 16000) != 0) {
      txt_Format(text, TXT_MN_KERKER_BESTECHEN_EVENT_ANTWORT, payer->id);
      he_ShowNews(held->netId, held->netId, text, 0, 0x5fa, 0);
      cm_SendMessage5b(held->netId, -held->heldRounds, 0);
    } else {
      txt_Format(text, TXT_MN_KERKER_BESTECHEN_EVENT_ANTWORT + 1, payer->id,
                 x->bailAmount);
      he_ShowNews(held->netId, held->netId, text, 0, 0x5fa, 0);
      cm_SendRelations(held->netId, payer->netId, 10, 1);
    }
    he_FreeEvent(e);
    break;
  }
}

/* 0x55e9d0, the allocation handler of the daily routine event 0x3a (he_PostEvent3a posts it at the start of the day): its words +0xb0 = 3 and +0xac = 0, the start and end clocks are now, the end clock set to 6:15 (gm_SetTime) */
void he_AllocRoutine(AIJOB *ev) {
  AIJOB *r = ev;

  r->routineStep = 3;
  r->routineChrIdx = 0;
  gm_ClockSeason(&ai_Time_rec);
  ev->end = ai_Time_rec;
  ev->start = ai_Time_rec;
  gm_SetTime(&ev->end, 6, 0xf, 0);
}
/* 0x55ea60, where the character `p` works: 1 with *bldId its current building's id and *contact the object to go
   to there (-1: none), 0 when it is not at work now: no character, the kinds 0xd / 0xe, no building or model, a busy
   job kind (0x3f, 0x40, 0x48, 0x3c, 0x49, 0x44, 0x62, 0x61, 0x65, 0x64, 0x14, 0x75, 0x1a, 0x18, 0xa1) or held
   (AICHAR.heldRounds). In a home (gm_IsHomeType) the contact is the object 0x37 (the job kinds 3 / 8 / 9) or 0xfd of
   the building's objects, none when it is of the type 0xfd; 0 when the model's script group is that object.
   Elsewhere 0 when the model was sent to this building already, else the contact is the building's main object */
int he_FigureContact(AICHAR *p, int *bldId, int *contact) {
  int id = -1;
  AIOBJ *o;
  unsigned char kind;

  if (p == 0 || p->kind == 0xd || p->kind == 0xe || p->bld == 0 ||
      p->scene == 0)
    return 0;
  kind = p->jobKind;
  if (kind == HE_EINBRUCH || kind == HE_GEB_SPIONAGE || kind == HE_UEBERFALL || kind == HE_ENTFUEHREN ||
      kind == HE_ANGRIFF || kind == HE_RAZZIA || kind == HE_SCHUTZGELD || kind == HE_TASCHENDIEB ||
      kind == HE_UMLAND_PATROL || kind == HE_BETRIEBS_PRUEFUNG || kind == HE_KRAEUTER_SAMMELN || kind == HE_RAUBZUG ||
      kind == HE_PRUEGEL || kind == HE_SPIONAGE || kind == HE_GAUKLER_VORSTELLUNG)
    return 0;
  if (p->heldRounds != 0)
    return 0;
  if (gm_IsHomeType(p->bld) == 0) {
    if (p->scene->group == p->bld->id)
      return 0;
    o = gm_BuildingMainObject(p->bld);
    if (o == 0)
      return 0;
  } else {
    if (p->jobKind == HE_ABBAU || p->jobKind == HE_VORKOMMEN_SUCHEN || p->jobKind == HE_NEUE_VORKOMMEN_SUCHEN)
      o = gm_Query((void *)p->bld->objList, 1, 0, ob_MINENSTOLLEN);
    else
      o = gm_Query((void *)p->bld->objList, 1, 0, ob_AUSSEN_RAUM);
    if (o == 0)
      goto done;
    if (o->objId == p->scene->scriptGroup)
      return 0;
    if (o->type == ob_AUSSEN_RAUM)
      goto done;
  }
  id = o->objId;
done: /* no contact object: -1 */
  *bldId = p->bld->id;
  *contact = id;
  return 1;
}
/* 0x55eba0, where the character `p` is to be found: 1 with *bldId the building, *objId the object there (-1: none)
   and, for a `scene` pointer, the scene to show (init_BuildingSceneUniverse for a home, init_ObjectSceneUniverse for
   the object, else -1); 0 for the kinds 0xd / 0xe and, in a building, for the building kinds 4, 0x10, 0x13, 0x1d,
   0x1e, the busy job kinds (as he_FigureContact) or held (AICHAR.heldRounds). Without an own building (bld2) the
   place is its home (gm_CharacterHome; the scene 0 when neither applies). In a home building the object is 0x2c (else
   0x109; none: 0); otherwise its own building bld2 and its home object (gm_HomeObject), unless it is in a home */
int he_FindFigurePlace(AICHAR *p, int *bldId, int *objId, int *scene) {
  AIOBJ *o = 0;
  AIBLD *b = 0;
  int id = -1;
  unsigned char k;
  AIBLD *home;
  AIBTYPE *bt;

  if (p->kind == 0xd || p->kind == 0xe)
    return 0;
  if (p->bld != 0) {
    bt = &ai_BTypesPtr[p->bld->type];
    if (bt->kind == gt_DIEBESGILDE || bt->kind == gt_RAEUBERLAGER || bt->kind == gt_STADTWACHE ||
        bt->kind == gt_FRIEDHOF || bt->kind == gt_DOMIZIL)
      return 0;
    k = p->jobKind;
    if (k == HE_EINBRUCH || k == HE_GEB_SPIONAGE || k == HE_UEBERFALL || k == HE_ENTFUEHREN || k == HE_ANGRIFF ||
        k == HE_RAZZIA || k == HE_SCHUTZGELD || k == HE_TASCHENDIEB || k == HE_UMLAND_PATROL || k == HE_BETRIEBS_PRUEFUNG ||
        k == HE_KRAEUTER_SAMMELN || k == HE_RAUBZUG || k == HE_PRUEGEL || k == HE_SPIONAGE || k == HE_GAUKLER_VORSTELLUNG)
      return 0;
    if (p->heldRounds != 0)
      return 0;
  }
  if (p->bld2 == 0) {
    home = gm_CharacterHome(p, bldId, objId);
    if (home == 0)
      return 0;
    if (scene != 0) {
      o = gm_FindObjectInst(*objId);
      if (gm_IsHomeType(home) != 0) {
        *scene = init_BuildingSceneUniverse(home);
        return 1;
      }
      if (o != 0) {
        *scene = init_ObjectSceneUniverse(o);
        return 1;
      }
      *scene = 0;
      return 1;
    }
  } else {
    if (p->bld != 0 && gm_IsHomeType(p->bld) != 0) {
      o = gm_Query((void *)p->bld->objList, 1, 0, ob_ARBEITERHUETTE);
      if (o == 0) {
        o = gm_Query((void *)p->bld->objList, 1, 0, ob_RAEUBERZELT);
        if (o == 0)
          return 0;
      }
      b = p->bld;
    }
    if (o == 0 && p->bld2 != 0 && (p->bld == 0 || gm_IsHomeType(p->bld) == 0)) {
      o = gm_HomeObject(p->bld2);
      b = p->bld2;
    }
    if (b == 0)
      return 0;
    if (o != 0)
      id = o->objId;
    if (scene != 0) {
      if (gm_IsHomeType(b) != 0)
        *scene = init_BuildingSceneUniverse(b);
      else if (o != 0)
        *scene = init_ObjectSceneUniverse(o);
      else
        *scene = -1;
    }
    *bldId = b->id;
    *objId = id;
  }
  return 1;
}

/* 0x55ee40, picks one of the `n` buildings `blds` for the character `c` (the inns of he_StepWalk's walk):
   each one without the flag 1 of flags5a, with a 3D object and the character's own building (bld2) placed, scores
   1 - its distance to that building / the largest such distance (at least 0.01) plus 0.0125 times its skill 9
   (gm_BuildingSkill); the best one (the first when none beats -1) gives *bldId its id and *objId its object 0x120's
   id; 1 when that building has a 3D object */
int he_PickNearBuilding(AICHAR *c, int n, AIBLD **blds, int *bldId,
                        int *objId) {
  float maxDist = 0.01f;
  float best = -1.0f;
  float score[0x20];
  float dx, dy, dz, d;
  D3OBJECT *a, *h;
  AIOBJ *o;
  int i, pick = 0;

  for (i = 0; i < n; i++) {
    if ((blds[i]->flags5a & 1) == 0 && blds[i]->object != 0 && c->bld2 != 0 &&
        c->bld2->object != 0) {
      a = blds[i]->object;
      h = c->bld2->object;
      dx = a->pos.x - h->pos.x;
      dy = a->pos.y - h->pos.y;
      dz = a->pos.z - h->pos.z;
      d = (float)sqrt(dx * dx + dy * dy + dz * dz);
      score[i] = d;
      if (d > maxDist)
        maxDist = d;
    }
  }
  for (i = 0; i < n; i++) {
    score[i] = (float)(gm_BuildingSkill(blds[i], 9, 1) * 0.0125 +
                       (1.0f - score[i] / maxDist));
    if (best < score[i]) {
      best = score[i];
      pick = i;
    }
  }
  o = gm_Query(blds[pick]->objList, 1, 0, ob_WIRTSHAUS_ARBEITSRAUM);
  *bldId = blds[pick]->id;
  *objId = o->objId;
  return blds[pick]->object != 0;
}
/* 0x55efc0, the run handler of the daily routine event 0x3a (AIJOB.routine*, its alloc handler he_AllocRoutine): stages
   -2 / -1 free the record. Every character with a job or a title, a building and a model counts.
   Stage 0, the morning: the first character not yet sent (flags1c8 bit 0x1000) whose workplace (he_FigureContact)
   is not where it was sent last is sent to work: into a home or a building without a 3D object it moves at once
   ("dummy_EINGANG"), else, unless its building's owner is a player (kind 6 / 7) or 0x20 characters are in the scene,
   it walks there ("Go to work") once the hour is one before the day start (gm_DayStartHours) or it is 7000 or less
   away; a sent one makes the event due in 5 minutes. From the day start every remaining one moves at once; then the
   event is due at the day end (gm_DayEndHours) in stage 1.
   Stage 1, the evening (the day it started only, not with the game flag 0x80): of up to 0x20 inns with an owner and
   a 3D object, the characters not at their place (he_FindFigurePlace; buildings of the kinds 4, 0x10, 0x13 do not
   count) and not yet sent home (bit 0x800) leave: those of the players' buildings all, then the first other one;
   a rich one (goods worth over 3200) goes to an inn half the time (he_PickNearBuilding, "Go to wirtshaus"), else
   home ("Go home"; up to 0x40 of the players'); with any sent, the event is due in 5 minutes. Two hours past the day
   end every remaining one with an own building moves at once (to the inn, its place or the door "dummy_TUER") and
   the record is freed */
void he_RunRoutine(AIJOB *ev) {
  AIJOB *r = ev;
  AICHAR *c;
  AIBLD *b;
  AIBLD *inns[0x20];
  AIBTYPE *bt;
  D3VECTOR4 from, to;
  float dx, dy, dz, dist;
  int count = 0;
  int season, i, n;

  season = gm_ClockSeason(&ai_Time_rec);
  switch (ev->stage) {
  case -2:
    he_FreeEvent(ev);
    return;
  case -1:
    he_FreeEvent(ev);
    return;
  case 0:
    for (i = 0; i < 768 && count < 1; i++) {
      int bld, contact;

      c = &ai_Chars[i];
      if ((c->title != 0 || c->jobId != 0) && c->bld != 0 && c->scene != 0 &&
          (c->flags1c8 & 0x1000) == 0 &&
          he_FigureContact(c, &bld, &contact) != 0 && bld != c->scene->group) {
        if (gm_IsHomeType(c->bld) == 0 && c->bld->object != 0) {
          if (ai_Chars[c->bld->owner].kind != AICHAR_PLAYER &&
              ai_Chars[c->bld->owner].kind != AICHAR_NETPLAYER && ch_Count(0, 0) < 0x20) {
            b = gm_FindBuildingById(c->scene->group);
            dist = 0.0f;
            if (b != 0 && b->object != 0) {
              d3_PointToWorld(c->bld->object, &c->bld->object->pos, &from.v);
              d3_PointToWorld(b->object, &b->object->pos, &to.v);
              dx = from.x - to.x;
              dy = from.y - to.y;
              dz = from.z - to.z;
              dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
            }
            if (dist < 7000.0f &&
                (float)ai_Time_rec.hour < gm_DayStartHours[season] - 1.0f) {
              cm_SendCharHalt(c->netId);
              cm_SendChrGotoBuilding(c->netId, bld, contact, 0, 0,
                                     "Go to work");
              c->flags1c8 |= 0x1000;
              count++;
            }
          }
        } else {
          cm_SendCharHalt(c->netId);
          cm_RequestChrMoveToUniverse(c->netId, bld, contact, "dummy_EINGANG");
          cm_RequestChrMove(c->netId, bld, contact, "");
          c->flags1c8 |= 0x1000;
        }
        r->routineChrIdx = i;
      }
    }
    if (count != 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 5, 0);
    }
    if ((float)ai_Time_rec.hour >= gm_DayStartHours[season]) {
      for (i = 0; i < 768; i++) {
        int bld, contact;

        if ((ai_Chars[i].title != 0 || ai_Chars[i].jobId != 0) &&
            ai_Chars[i].bld != 0 && ai_Chars[i].scene != 0 &&
            (ai_Chars[i].flags1c8 & 0x1000) == 0 &&
            he_FigureContact(&ai_Chars[i], &contact, &bld) != 0 &&
            contact != ai_Chars[i].scene->group) {
          cm_SendCharHalt(ai_Chars[i].netId);
          cm_RequestChrMoveToUniverse(ai_Chars[i].netId, contact, bld,
                                      "dummy_EINGANG");
          cm_RequestChrMove(ai_Chars[i].netId, contact, bld, "");
          ai_Chars[i].flags1c8 |= 0x1000;
        }
      }
      ev->end = ai_Time_rec;
      gm_SetTime(&ev->end, (unsigned char)gm_DayEndHours[season], 0, 0);
      ev->stage = 1;
      r->routineChrIdx = 0;
    }
    return;
  case 1:
    if ((ai_GameFlags & GAME_TUTORIAL) != 0 || ai_Time_rec.year != ev->start.year) {
      he_FreeEvent(ev);
      return;
    }
    b = gm_BuildQuery(1, 5, gt_WIRTSHAUS);
    n = 0;
    for (; b != 0; b = gm_BuildNext()) {
      if (n >= 0x20)
        break;
      if (b->owner != 0xffff && b->object != 0)
        inns[n++] = b;
    }
    for (i = 0; i < 768; i++) {
      int place, obj;

      c = &ai_Chars[i];
      if ((c->title != 0 || c->jobId != 0) && c->bld != 0 && c->scene != 0) {
        bt = &ai_BTypesPtr[c->bld->type];
        if (bt->kind != gt_DIEBESGILDE && bt->kind != gt_RAEUBERLAGER && bt->kind != gt_STADTWACHE &&
            he_FindFigurePlace(c, &place, &obj, 0) != 0 &&
            (place != c->scene->group || obj != c->scene->scriptGroup) &&
            (c->flags1c8 & 0x800) == 0 &&
            (ai_Chars[c->bld->owner].kind == AICHAR_PLAYER ||
             ai_Chars[c->bld->owner].kind == AICHAR_NETPLAYER)) {
          cm_SendCharHalt(c->netId);
          if (n != 0 && gm_GetGoodsValue(c) > 0xc80 &&
              (short)util_Random(2) != 0) {
            if (he_PickNearBuilding(c, n, inns, &place, &obj) != 0)
              cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0,
                                     "Go to wirtshaus");
          } else if (obj == -1) {
            cm_SendChrGotoBuilding(c->netId, place, obj, 0, 1, "Go home");
          } else if (count < 0x40) {
            cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0, "Go home");
          }
          c->flags1c8 |= 0x800;
          cm_SendSetField(c->netId, 0x1c8, 4, 0x800, 0x1000);
          r->routineChrIdx = i;
          count++;
        }
      }
    }
    for (i = 0; i < 768 && count < 1; i++) {
      int place, obj;

      c = &ai_Chars[i];
      if ((c->title != 0 || c->jobId != 0) && c->bld != 0 && c->scene != 0) {
        bt = &ai_BTypesPtr[c->bld->type];
        if (bt->kind != gt_DIEBESGILDE && bt->kind != gt_RAEUBERLAGER && bt->kind != gt_STADTWACHE &&
            he_FindFigurePlace(c, &place, &obj, 0) != 0 &&
            (place != c->scene->group || obj != c->scene->scriptGroup) &&
            (c->flags1c8 & 0x800) == 0) {
          cm_SendCharHalt(c->netId);
          if (n != 0 && gm_GetGoodsValue(c) > 0xc80 &&
              (short)util_Random(2) != 0) {
            if (he_PickNearBuilding(c, n, inns, &place, &obj) != 0)
              cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0,
                                     "Go to wirtshaus");
          } else if (obj == -1) {
            cm_SendChrGotoBuilding(c->netId, place, obj, 0, 1, "Go home");
          } else {
            cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0, "Go home");
          }
          c->flags1c8 |= 0x800;
          cm_SendSetField(c->netId, 0x1c8, 4, 0x800, 0x1000);
          count++;
          r->routineChrIdx = i;
        }
      }
    }
    if (count != 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 5, 0);
    }
    if ((float)ai_Time_rec.hour > gm_DayEndHours[season] + 2.0f) {
      for (i = 0; i < 768; i++) {
        int bld, contact;

        if ((ai_Chars[i].title != 0 || ai_Chars[i].jobId != 0) &&
            ai_Chars[i].bld != 0 && ai_Chars[i].bld2 != 0 &&
            ai_Chars[i].scene != 0) {
          bt = &ai_BTypesPtr[ai_Chars[i].bld->type];
          if (bt->kind != gt_DIEBESGILDE && bt->kind != gt_RAEUBERLAGER && bt->kind != gt_STADTWACHE &&
              he_FindFigurePlace(&ai_Chars[i], &bld, &contact, 0) != 0 &&
              (bld != ai_Chars[i].scene->group ||
               contact != ai_Chars[i].scene->scriptGroup) &&
              (ai_Chars[i].flags1c8 & 0x800) == 0) {
            cm_SendCharHalt(ai_Chars[i].netId);
            if (n != 0 && gm_GetGoodsValue(&ai_Chars[i]) > 0xc80 &&
                (short)util_Random(2) != 0) {
              if (he_PickNearBuilding(&ai_Chars[i], n, inns, &bld, &contact) !=
                  0) {
                cm_RequestChrMoveToUniverse(ai_Chars[i].netId, bld, contact,
                                            "dummy_EINGANG");
                cm_RequestChrMove(ai_Chars[i].netId, bld, contact,
                                  "");
              }
            } else if (contact != -1) {
              cm_RequestChrMoveToUniverse(ai_Chars[i].netId, bld, contact,
                                          "dummy_EINGANG");
              cm_RequestChrMove(ai_Chars[i].netId, bld, contact, "");
            } else {
              cm_RequestChrMoveToUniverse(ai_Chars[i].netId, bld, -1,
                                          "dummy_TUER");
            }
            ai_Chars[i].flags1c8 |= 0x800;
            cm_SendSetField(ai_Chars[i].netId, 0x1c8, 4, 0x800, 0x1000);
          }
        }
      }
      he_FreeEvent(ev);
    }
    return;
  }
}
/* 0x55fa20, the allocation handler of the market event 0x3b: the due clock is now, set to 5:00 (gm_SetTime); its copy at +0x60 is that 5:00 clock and the due clock moves one hour later (gm_AddTime (.., 1, 0, 0)) */

void he_AllocMarket(AIJOB *ev) {
  ev->end = ai_Time_rec;
  gm_SetTime(&ev->end, 5, 0, 0);
  ev->clock60 = ev->end;
  gm_AddTime(&ev->end, 1, 0, 0);
}
#define HE_SUPERVISOR_MONEY                                                    \
  5120000 /* the market supervisor tops the player's money up to it */

/* 0x55fa90, the run handler "he_RunMarktSupervisor" of the market event 0x3b (its alloc handler he_AllocMarket):
   without a market building, or past 20:00, the record is freed; it runs once per new minute count since its last
   run (AIJOB.clock60). Stages below -2 and above 0 do nothing; -2 / -1 give it the player's character
   (he_SetEventChar) and stage 0. Stage 0 tops the player's money up to 5120000 and walks the goods of the stock blocks
   (GMSTOCK, a copy each, sent back as a delta with cm_SendGoodsDelta), scaled by the minutes passed / 60 and 1 / 14:
   the own player's market goods (kinds 0x25 / 0x17) by their market object (gm_FindMarketObject; none: the debug
   text "Could not find markt-lager") buy (below half the stock in store) or sell (above three quarters), the mean
   drifting with the stock; its other goods sell the whole units of the accumulated f2c (a third, at least 1, not
   with the game flag 0x80) or buy 1 .. 3 a quarter of the time; the other players' buildings (1 .. 3, up to the first empty slot) sell from
   their object 0x1db and buy into 0x1dc. Each mean is kept between a quarter (at least 1) and three times the
   demand and reset by a random roll when it strays beyond 1.5 / 2.5 times or below 0.4 / 0.8 times of it; the
   price is refreshed (gm_StockPrice) on most rolls. From 22:00 the record is freed, else it is due in an hour */
void he_RunMarketSupervisor(AIJOB *ev) {
  GMSTOCK *rec;
  GMSTOCK s;
  AIOBJ *o, *q, *st;
  AIBLD *b;
  AIGOOD *good;
  int minutes, i, pl, inStore, amount, k, n;
  float g, f;

  if (ai_MarketBuilding == 0) {
    he_FreeEvent(ev);
    return;
  }
  minutes = gm_MinutesBetween(&ev->clock60, &ai_Time_rec);
  if (ai_Time_rec.hour > 20) {
    he_FreeEvent(ev);
    return;
  }
  if (minutes == 0)
    return;
  ev->clock60 = ai_Time_rec;
  switch (ev->stage) {
  case 0:
    break;
  case -2:
  case -1:
    he_SetEventChar(ev, ai_PlayerChar->id);
    ev->stage = 0;
    return;
  default:
    return;
  }

  if (gm_CharCurrency(ai_PlayerChar, ai_OwnPlayer) < HE_SUPERVISOR_MONEY)
    cm_SendMoveGoods(ai_PlayerChar->netId, -1, ai_OwnPlayer,
                     HE_SUPERVISOR_MONEY);

  for (i = 0; i < 0x55; i++) {

    rec = &gm_StockBlocks_abu7[ai_OwnPlayer].goods[i];
    if (rec->item == 0)
      continue;
    good = ai_Goods + rec->item;
    s = *rec;
    if (rec->amount == 0 || (good->type != 0x25 && good->type != 0x17))
      continue;
    o = gm_FindMarketObject(s.item);
    if (o == 0) {
      char text[0x100];

      sprintf(text, "he_RunMarktSupervisor(): Could not find markt-lager:%s",
              txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * s.item]);
      continue;
    }
    q = gm_Query(o->list, 2, 6, 0, s.item);
    if (q != 0)
      inStore = gm_ListAmount(o, q);
    else
      inStore = 0;
    util_Random(10);
    f = (float)(s.stock * (1.0f / 14) * (minutes * (1.0 / 60)));
    f = (util_Random(100) + 80.0f) * f * 0.01f;
    if (f != 0.0f && 1.0f > f)
      f = 1.0f;
    if (inStore < s.stock * 0.5) {
      s.daily[0] = (int)(s.daily[0] + f);
      if (s.mean > s.demand * 0.5)
        cm_SendExSellObject(o->objId, -1, s.item, (int)f, ai_OwnPlayer, 0);
      s.mean += (float)(s.stock * (1.0f / 14) * (minutes * (1.0 / 60))) * 0.8f;
    } else if (inStore > s.stock * 0.75) {
      f = (float)(s.stock * (1.0f / 14) * (minutes * (1.0 / 60)));
      s.mean = s.mean - f * 0.6f;
      s.mean = (float)(s.mean > s.demand * 0.25 ? s.mean : s.demand * 0.25);
      if (1.0f > s.mean)
        s.mean = 1.0f;
      if (1.0f > f)
        f = 1.0f;
      cm_SendExSellObject(-1, o->objId, s.item, (int)f, ai_OwnPlayer, 0);
      s.daily[1] = (int)(s.daily[1] + f);
    }
    if (s.demand * 1.5f < s.mean) {
      if (util_RandomF() > (s.demand * 1.5f) / s.mean)
        s.mean = s.demand * 0.4f;
    } else if (s.demand * 0.4f > s.mean) {
      if (util_RandomF() > s.mean / (s.demand * 0.4f))
        s.mean = s.demand * 1.5f;
    }
    if (util_Random(100) > 10 || ai_Time_rec.hour == 12)
      s.price = gm_StockPrice(ai_OwnPlayer, i);
    cm_SendGoodsDelta(&s, ai_OwnPlayer);
  }

  for (i = 0; i < 0x55; i++) {
    rec = &gm_StockBlocks_abu7[ai_OwnPlayer].goods[i];
    if (rec->item == 0)
      continue;
    good = ai_Goods + rec->item;
    if (rec->amount == 0 || good->type == 0x25 || good->type == 0x17)
      continue;
    s = *rec;
    o = gm_FindMarketObject(s.item);
    if (o == 0)
      continue;
    q = gm_Query(o->list, 1, 0, s.item);
    if (q != 0)
      amount = gm_ListAmount(o, q);
    else
      amount = 0;
    util_Random(10);
    g = (float)(s.demand * (1.0f / 14) * (minutes * (1.0 / 60)));
    if (g != 0.0f)
      s.f2c += g;
    if (s.f2c >= 1.0f) {
      n = (int)s.f2c;
      s.f2c = s.f2c - n;
    } else {
      n = 0;
    }
    k = (int)(float)amount;
    if (amount != n)
      n = amount;
    amount = min(k, n);
    if (amount != 0) {
      s.mean = s.mean - g * 0.6f;
      s.daily[1] += amount;
      s.mean = (float)(s.mean > 1.0 ? s.mean : 1.0);
      k = (int)(amount * 0.33);
      if (k < 1)
        k = 1;
      if ((ai_GameFlags & GAME_TUTORIAL) == 0)
        cm_SendExSellObject(-1, o->objId, s.item, k, ai_OwnPlayer, 0);
    } else {
      s.mean += g * 0.8f;
      if (util_RandomF() < 0.25) {
        k = util_Random(3) + 1;
        cm_SendExSellObject(o->objId, -1, s.item, k, ai_OwnPlayer, 0);
        s.mean += k * g * 0.6f;
      }
      s.mean = (float)(s.mean < s.demand * 3.0 ? s.mean : s.demand * 3.0);
    }
    if (s.demand * 1.5f < s.mean) {
      if (util_RandomF() > (s.demand * 1.5f) / s.mean)
        s.mean = amount > s.demand * 0.5 ? s.demand * 0.4f : s.demand * 0.8f;
    } else if (s.demand * 0.4f > s.mean) {
      if (util_RandomF() > s.mean / (s.demand * 0.4f))
        s.mean = amount == 0 ? s.demand * 1.5f : s.demand * 1.2f;
    }
    if (util_Random(100) > 10 || ai_Time_rec.hour == 12)
      s.price = gm_StockPrice(ai_OwnPlayer, i);
    cm_SendGoodsDelta(&s, ai_OwnPlayer);
  }

  for (pl = 1; pl < 4; pl++) {
    if (ai_PlayerSlotsArr[pl].name[0] == 0)
      break;
    b = gm_FindPlayerBuilding(pl);
    if (b == 0)
      continue;
    st = gm_Query(b->objList, 2, 0, ob_IMPORTLAGER, 6);
    if (st == 0)
      continue;
    for (i = 0; i < 0x55; i++) {
      int have;

      s = gm_StockBlocks_abu7[pl].goods[i];
      if (s.item == 0)
        continue;
      q = gm_Query(st->list, 1, 0, s.item);
      if (q == 0)
        continue;
      have = gm_ListAmount(st, q);
      g = (float)(s.demand * (1.0f / 14) * (minutes * (1.0 / 60)));
      s.f2c += g;
      if (s.f2c >= 1.0f) {
        n = (int)s.f2c;
        s.f2c = s.f2c - n;
      } else {
        n = 0;
      }
      if (have != 0) {
        if (n < have)
          have = n;
        if (have > 0) {
          if (have < 1)
            have = 1;
          cm_SendExSellObject(-1, st->objId, s.item, have, ai_OwnPlayer, 0);
        }
      }
      if (have < g) {
        s.mean = (float)(s.mean + (g - have) * 0.4);
        s.mean = (float)(s.mean < s.demand * 3.0 ? s.mean : s.demand * 3.0);
      } else {
        s.mean = (float)(s.mean - g * 0.5);
        s.mean = (float)(s.mean > s.demand * 0.25 ? s.mean : s.demand * 0.25);
        if (1.0f > s.mean)
          s.mean = 1.0f;
      }
      if (s.demand * 2.5f < s.mean) {
        if (util_RandomF() > (s.demand * 2.5f) / s.mean)
          s.mean = s.demand * 0.8f;
      } else if (s.demand * 0.8f > s.mean) {
        if (util_RandomF() > s.mean / (s.demand * 0.8f))
          s.mean = s.demand * 2.5f;
      }
      if (util_Random(100) > 75)
        s.price = gm_StockPrice(pl, i);
      cm_SendGoodsDelta(&s, pl);
    }
    st = gm_Query(b->objList, 2, 0, ob_EXPORTLAGER, 6);
    if (st == 0)
      continue;
    for (i = 0; i < 0x55; i++) {
      GMSTOCK s2;
      int have;

      s2 = gm_StockBlocks_abu7[pl].goods[i];
      if (s2.item == 0)
        continue;
      q = gm_Query(st->list, 1, 0, s2.item);
      if (q == 0)
        continue;
      g = (float)(s2.demand * (1.0f / 14) * (minutes * (1.0 / 60)));
      f = util_Random(3) + g;
      f = (float)gm_FreeCapacity(st, s2.item, (int)(1.0f > f ? 1.0f : f));
      have = gm_ListAmount(st, q);
      if (have < s2.demand * 0.5) {
        cm_SendExSellObject(st->objId, -1, s2.item, (int)f, ai_OwnPlayer, 0);
        s2.mean += (g * 0.5);
        s2.mean =
            (float)(s2.mean < s2.demand * 3.0 ? s2.mean : s2.demand * 3.0);
      } else {
        s2.mean = (float)(s2.mean - g * 0.1);
        s2.mean =
            (float)(s2.mean > s2.demand * 0.25 ? s2.mean : s2.demand * 0.25);
        if (1.0f > s2.mean)
          s2.mean = 1.0f;
      }
      if (util_Random(100) > 75)
        s2.price = gm_StockPrice(pl, i);
      cm_SendGoodsDelta(&s2, pl);
    }
  }
  if (ai_Time_rec.hour < 22) {
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 1, 0, 0);
    ev->stage = 0;
  } else
    he_FreeEvent(ev);
}
/* 0x560820, the alloc handler of the kidnap event 0x3c (AIJOB.kidnap*; ai_CalcMeisterDiebe posts it for a thieves' guild,
   its run handler he_RunKidnap): the record is cancelled (stage -1) when another event 0x3c (he_FindEvent / he_NextEvent)
   has the same building or the same character, when the guild (gm_BuildQuery) already holds a hostage (AIBLD.hostage
   not -1), or when the character is held (AICHAR.heldRounds); it is due in a second */
void he_AllocKidnap(AIJOB *ev) {
  AIJOB *x = ev;
  AIJOB *e;
  AIBLD *b;
  AICHAR *c;

  for (e = he_FindEvent(1, 0, HE_ENTFUEHREN); e != 0; e = he_NextEvent()) {
    if (e != x && (e->kidnapGuild == x->kidnapGuild ||
                   e->kidnapVictim == x->kidnapVictim))
      break;
  }
  b = gm_BuildQuery(1, 1, x->kidnapGuild);
  if (e != 0 || (b != 0 && b->hostage != -1))
    ev->stage = -1;
  c = gm_FindChar(x->kidnapVictim);
  if (c != 0 && c->heldRounds != 0)
    ev->stage = -1;
  ev->end = ai_Time_rec;
  gm_AddTime(&ev->end, 0, 0, 1);
}
/* 0x560900, the run handler of the kidnap event 0x3c (AIJOB.kidnap*, its alloc handler he_AllocKidnap; ai_CalcMeisterDiebe
   posts it for a thieves' guild): the gang is the up to 8 characters of AIJOB.ids (-1: none).
   Stage 0 sends the gang (sv_MoveToGroup into the event, stopped) to the main room of the target building
   ("Entführen"; no building or room: cancelled) and waits 30 minutes in stage 1; stage 1 waits (10 minutes more)
   until every gang member with a model stands at the target's door, then stage 2 in a second. Stage 2 (no guild,
   victim or master, or a held victim: cancelled) sends the gang back to the guild and rolls the kidnap: the guild's
   skill 15, the gang's size and mean skill 3 against the victim's skill 3; a victim with the item 0x17c escapes (the
   master is told 0xff4). A kidnap into a guild without a hostage moves the victim into its cell ("dummy_EINGANG_ZELLE",
   object 0x65), tells the master (0x19bc, quick jump to the cell), the victim (0x19be) and, for a victim of the kinds
   6 / 5, every other player (0x19c0), makes it the guild's hostage (field 0x65), holds the victim (message 0x5b, 5)
   and sends the master the ransom message 0x3d; a failed one tells the master 0x19bd and the victim 0x19bf and costs
   each gang member half its life value plus a random share. The gang is released (sv_MoveToGroup) and the record
   freed. Stages -2 / -1 send the gang back to the target building and free the record */
void he_RunKidnap(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b;
  AIOBJ *room = 0;
  AIOBJ *cell;
  AICHAR *c, *victim, *master;
  char text[0x200];
  int ok = 0;
  int n = 0;
  int k;
  int cancel;
  float sum, ratio;

  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, x->kidnapTarget);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    room = gm_GetGebaeudeHauptraum(b);
    if (room == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1) {
        sv_MoveToGroup(0, 0, gm_FindChar(ev->ids[k])->id, ev);
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], b->id, room->objId, 0, 1,
                               "Entf\374hren");
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0x1e, 0);
    ev->stage = 1;
    return;
  case 1:
    b = gm_FindBuildingById(x->kidnapTarget);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1) {
        c = gm_FindChar(ev->ids[k]);
        if (c->scene != 0 && sv_IsAtDoor(c, b) == 0) {
          ev->end = ai_Time_rec;
          gm_AddTime(&ev->end, 0, 10, 0);
          return;
        }
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = 2;
    return;
  case 2:
    victim = gm_FindChar(x->kidnapVictim);
    master = gm_FindChar(ai_Chars[ev->chr].netId);
    b = gm_BuildQuery(1, 1, x->kidnapGuild);
    if (b == 0 || victim == 0 || master == 0 || victim->heldRounds != 0)
      cancel = 1; /* no guild, victim or master, or a held victim */
    else
      cancel = 0;
    if (cancel) {
      ev->stage = -1;
      return;
    }
    room = gm_GetGebaeudeHauptraum(b);
    sum = 0.0f;
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1) {
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], b->id, room->objId, 0, 0,
                               "Entf\374hren");
        n++;
        sum += gm_FindChar(ev->ids[k])->skills[3];
      }
    }
    ratio = (gm_BuildingSkill(b, 0xf, 1) * 0.01f + 1.0) *
            ((n * 0.1f + 1.0f) * (sum / n));
    ratio /= victim->skills[3];
    if (util_RandomF() + 0.5f < ratio)
      ok = 1;
    if (ai_InventoryHas(victim, ob_FAHNENBRAEU_PILSENER) != 0) {
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_OBJ_SUB_MB_TAETER_ENTFUEHRUNG);
        he_ShowNews(master->netId, -1, text, 0, 0x5fa, 0);
      }
      ev->stage = -1;
      return;
    }
    if (ok) {
      if (b->hostage != -1) {
        ev->stage = -1;
        return;
      }
      cell = gm_Query(b->objList, 1, 0, ob_DIEBESGILDE_GEFAENGNIS);
      if (victim->scene != 0) {
        cm_SendChrStop(victim->netId);
        cm_RequestChrMoveToUniverse(victim->netId, b->id, cell->objId,
                                    "dummy_EINGANG_ZELLE");
      }
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_SPIELERVERSUCH_GELUNGEN,
                   TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB, victim->id, victim->id, b);
        he_MessageBoxQuickjump(master->netId, master->netId, text, 0, 0x5fa,
                               b->id, cell->objId, 0, "_NACHRICHTEN_HS_71");
      }
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_NPCVERSUCH_GELUNGEN);
        he_ShowNews(victim->netId, victim->netId, text, 0, 0x5fb,
                    "_NACHRICHTEN_HS_26");
      }
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_COMPUTER) {
        for (k = 0; k < 768; k++) {
          if ((ai_Chars[k].kind == AICHAR_PLAYER || ai_Chars[k].kind == AICHAR_NETPLAYER) &&
              ai_Chars[k].netId != victim->netId &&
              ai_Chars[k].netId != master->netId) {
            txt_Format(text, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_ALLE_GELUNGEN,
                       victim->id);
            he_ShowNews(ai_Chars[k].netId, -1, text, 0, 0x5ec,
                        "_NACHRICHTEN_HS_73");
          }
        }
      }
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldDelta(4, 1, (char *)&b->hostage - cm_FieldObject,
                       &victim->netId);
      cm_SendFieldDeltas();
      cm_SendMessage5b(victim->netId, 5, 0);
      {
        AIMSG m;

        memset(&m, 0, sizeof(m));
        m.type = HE_SPIELER_ENTFUEHRT;
        m.to = master->netId;
        m.fromId = b->id;
        m.time = ai_Time_rec;
        m.flags = 0x12;
        m.arg[0] = victim->netId;
        m.arg[1] = b->id;
        cm_SendLongMessage(&m);
      }
    } else {
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(
            text,
            TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_SPIELERVERSUCH_MISSLUNGEN,
            victim->id, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB);
        he_ShowNews(master->netId, master->netId, text, 1, 0x5f0,
                    "_NACHRICHTEN_HS_72");
      }
      if (victim->kind == AICHAR_PLAYER || victim->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_ENTFUEHRUNG_EVENT_NPCVERSUCH_MISSLUNGEN,
                   master->id);
        he_ShowNews(victim->netId, victim->netId, text, 1, 0x5fa, 0);
      }
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1) {
          c = gm_FindChar(ev->ids[k]);
          gm_AddHealth(c->id,
                       (int)-(util_Random((int)c->f01c) * 0.7 + c->f01c * 0.5));
        }
      }
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0)
        sv_MoveToGroup(b, 0, c->id, 0);
    }
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    b = gm_BuildQuery(1, 1, x->kidnapTarget);
    if (b != 0)
      room = gm_GetGebaeudeHauptraum(b);
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        cm_SendChrStop(ev->ids[k]);
        if (b != 0) {
          if (room != 0)
            cm_SendChrGotoBuilding(ev->ids[k], b->id, room->objId, 0, 0,
                                   "Entf\374hren");
          sv_MoveToGroup(b, 0, c->id, 0);
        }
      }
    }
    he_FreeEvent(ev);
    return;
  }
}
/* 0x561130, the allocation handler of the ransom event 0x3d (he_RunRansom): the due clock and the kidnap time are now */

void he_AllocRansom(AIJOB *ev) {
  AIJOB *x = ev;

  ev->end = ai_Time_rec;
  x->ransomSince = ai_Time_rec;
}

struct AIBLD *gm_NearestBuilding(struct AIBLD *b, unsigned kind);

/* 0x561190, the run handler of the ransom event 0x3d (AIJOB.ransom*, its alloc handler he_AllocRansom): stage 0 (no guild or
   victim: cancelled) makes the victim the guild's hostage when it holds none. A victim no longer held
   (AICHAR.heldRounds 0) is told 0x19da, walks back to where its figure stands ("Lösegeld") and the guild's hostage
   field is sent -1; the record is freed. A victim still held is told 0x19c2 (the kidnap time), the guild owner gets the
   AP event of text 0x3fd8 (-2), and when the guild has a character whose master it is with the flag 1 (+0x1b4), the
   victim gets the ransom message 0x3e: its worth (at most 1604000) times 2 / 4 / 6 / 10 % by its held rounds
   1 / 2 / 3 / 4 or more. The news and the message only for an event with option 2. Stages -2 / -1 release the
   victim (heldRounds 0) and free the record */
void he_RunRansom(AIJOB *ev) {
  AIJOB *x = ev;
  AICHAR *victim, *owner, *payer;
  AIBLD *b;
  char text[0x200];
  int worth;
  float share, ransom;

  switch (ev->stage) {
  case 0:
    victim = gm_FindChar(x->ransomVictim);
    b = gm_BuildQuery(1, 1, x->ransomGuild);
    if (b == 0 || victim == 0) {
      ev->stage = -1;
      return;
    }
    owner = &ai_Chars[b->owner];
    if (b->hostage == -1)
      b->hostage = victim->netId;
    if (victim->heldRounds <= 0) {
      int none = -1;

      if (ev->opts & 2) {
        int bld, obj;

        txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_SPIELER_IST_FREI);
        he_ShowNews(victim->netId, victim->netId, text, 0, 0x5fb, 0);
        if (victim->scene != 0 &&
            he_FindFigurePlace(victim, &bld, &obj, 0) != 0)
          cm_SendChrGotoBuilding(victim->netId, bld, obj, 0, 0, "L\366segeld");
        cm_BeginFieldBlock(b, b->id);
        cm_AddFieldDelta(4, 1, (char *)&b->hostage - cm_FieldObject, &none);
        cm_SendFieldDeltas();
      }
      he_FreeEvent(ev);
      return;
    }
    payer = gm_FindCharacterByMaster(b);
    if (!(ev->opts & 2))
      return;
    he_AddApEvent(owner->id, txt_Ptrs[TXT_ENTFUEHRUNG_AP], -2, 0);
    txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_SPIELER_IST_ENTFUEHRT,
               &x->ransomSince);
    he_ShowNews(victim->netId, victim->netId, text, 0, 0x5f0, 0);
    if (payer == 0 || !(payer->flags1b4 & 1))
      return;
    if (victim->heldRounds >= 4)
      share = 0.1f;
    else if (victim->heldRounds == 3)
      share = 0.06f;
    else if (victim->heldRounds == 2)
      share = 0.04f;
    else if (victim->heldRounds == 1)
      share = 0.02f;
    worth = gm_GetWorth(victim->id);
    ransom = (1604000.0f < (float)worth ? 1604000.0f : (float)worth) * share;
    {
      AIMSG m;

      m.type = HE_LOESEGELD;
      m.to = victim->netId;
      m.fromId = b->id;
      m.flags = 9;
      m.arg[0] = m.to;
      m.arg[2] = (int)ransom;
      m.arg[1] = ai_Chars[ev->chr].netId;
      cm_SendLongMessage(&m);
    }
    return;
  case -2:
  case -1:
    victim = gm_FindChar(x->ransomVictim);
    if (victim != 0)
      victim->heldRounds = 0;
    he_FreeEvent(ev);
    return;
  }
}
/* 0x561470, the allocation handler the events 0x39 and 0x3e share: the due clock is now + 1 hour + a random
   0 .. 0x1d minutes less 0x14 */

void he_AllocBribeOrRansom(AIJOB *e) {

  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 1, util_Random(0x1e) - 0x14, 0);
}
/* 0x5614c0, the run handler of the ransom demand event 0x3e (AIJOB.ransomDemand*; he_RunRansom sends its message, alloc handler
   he_AllocBribeOrRansom): no victim or master: freed. A victim that is no player character (kind 6 / 7) decides when the
   event is due (stage 2). Stage 0 opens the window "locations\diebesgilde\Diebesgilde_Loesegeld_Msg" with the
   demand 0x19cb; stage 1 waits for its click: 0 pays (the master is told 0x19d4, the guild's hostage field is sent -1,
   the victim is released (message 0x5b, minus its held rounds), the ransom moves from the victim to the master, the
   victim's figure walks back ("L\366segeld"), the guild's field 0x69, the master's player record and the guild's
   roundSums[0] count the ransom), 1 refuses (the master gets the message box 0x19d5 with a quick jump to the guild);
   either way the record ends (stage -1). Stage 2, the AI victim: pays as above in 79 of 100 (stage 3), else the
   master is told 0x19d5 and the record freed. Stage 3 hands the victim's ransom event 0x3d (he_FindEvent) to the cm
   (cm_SendExSetHE) and frees the record; stages -2 / -1 free it */
void he_RunRansomDemand(AIJOB *ev) {
  AIJOB *x = ev;
  AIJOB *r;
  AICHAR *victim, *master;
  AIBLD *b;
  AIFIN *fin;
  char text[0x200];

  victim = gm_FindChar(x->ransomDemandVictim);
  master = gm_FindChar(x->ransomDemandMaster);
  if (victim == 0 || master == 0) {
    he_FreeEvent(ev);
    return;
  }
  if (victim->kind != AICHAR_PLAYER && victim->kind != AICHAR_NETPLAYER &&
      (ev->stage == 0 || ev->stage == 2)) {
    if (gm_CompareTime(&ev->end, &ai_Time_rec) > 0)
      return;
    ev->stage = 2;
  }
  switch (ev->stage) {
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  case 0:
    he_OpenEventSlot(
        ev, 0, 0, "locations\\diebesgilde\\Diebesgilde_Loesegeld_Msg", 0x5ec);
    d2_SetForm(ev->slot->win, 0);
    io_PrintText(TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_LOESEGELD_ANFRAGE,
                 x->ransomDemandRansom);
    ev->stage++;
    return;
  case 1:
    if (gfx_ClickedForm != ev->slot->win || d2_ClickId == -1)
      return;
    if (d2_ClickId == D2CLICK_TEXT) {
      int none, bld, obj;

      none = -1;
      b = gm_BuildQuery(1, 1, ev->from);
      txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_POSITIV,
                 victim->id, x->ransomDemandRansom, victim->id);
      he_ShowNews(master->netId, master->netId, text, 0, 0x5fa, 0);
      if (b != 0) {
        cm_BeginFieldBlock(b, b->id);
        cm_AddFieldDelta(4, 1, (char *)&b->hostage - cm_FieldObject, &none);
        cm_SendFieldDeltas();
      }
      cm_SendMessage5b(victim->netId, -victim->heldRounds, 0);
      cm_SendMoveGoodsUnchecked(master->netId, victim->netId, ai_OwnPlayer,
                                x->ransomDemandRansom);
      if (victim->scene != 0 && he_FindFigurePlace(victim, &bld, &obj, 0) != 0)
        cm_SendChrGotoBuilding(victim->netId, bld, obj, 0, 0, "L\366segeld");
      if (b != 0) {
        fin = gm_PlayerRecord(master);
        cm_BeginFieldBlock(b, b->id);
        cm_AddFieldValues(4, 1, 0x69,
                          &x->ransomDemandRansom); /* 0x69: AIBLD.daySum */
        cm_SendFieldDeltas();
        if (fin != 0)
          fin->ransomTakings += x->ransomDemandRansom;
        b->roundSums[0] += x->ransomDemandRansom;
      }
      ev->stage = 3;
    } else if (d2_ClickId == 1) {
      b = gm_BuildQuery(1, 1, ev->from);
      if (b == 0) {
        he_FreeEvent(ev);
        return;
      }
      txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_NEGATIV,
                 victim->id);
      he_MessageBoxQuickjump(master->netId, master->netId, text, 0, 0x5f0,
                             b->id, -1, 0, 0);
    }
    ev->stage = -1;
    return;
  case 2:
    if (util_Random(100) > 0x14) {
      int none, bld, obj;

      none = -1;
      b = gm_BuildQuery(1, 1, ev->from);
      if (b == 0) {
        he_FreeEvent(ev);
        return;
      }
      txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_POSITIV,
                 victim->id, x->ransomDemandRansom, victim->id);
      he_ShowNews(master->netId, ev->from, text, 0, 0x5fa, 0);
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldDelta(4, 1, (char *)&b->hostage - cm_FieldObject, &none);
      cm_SendFieldDeltas();
      cm_SendMessage5b(victim->netId, -victim->heldRounds, 0);
      cm_SendMoveGoodsUnchecked(master->netId, victim->netId, ai_OwnPlayer,
                                x->ransomDemandRansom);
      if (victim->scene != 0 && he_FindFigurePlace(victim, &bld, &obj, 0) != 0)
        cm_SendChrGotoBuilding(victim->netId, bld, obj, 0, 0, "L\366segeld");
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldValues(4, 1, 0x69,
                        &x->ransomDemandRansom); /* 0x69: AIBLD.daySum */
      cm_SendFieldDeltas();
      fin = gm_PlayerRecord(master);
      if (fin != 0)
        fin->ransomTakings += x->ransomDemandRansom;
      b->roundSums[0] += x->ransomDemandRansom;
      ev->stage = 3;
      return;
    }
    txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_EVENT_ANTWORT_NEGATIV,
               victim->id);
    he_ShowNews(master->netId, master->netId, text, 0, 0x5fb, 0);
    he_FreeEvent(ev);
    return;
  case 3:
    for (r = he_FindEvent(1, 0, HE_SPIELER_ENTFUEHRT); r != 0; r = he_NextEvent()) {
      if (r->ransomVictim == x->ransomDemandVictim) {
        ev->exSlot = cm_SendExSetHE(-1, ev);
        break;
      }
    }
    he_FreeEvent(ev);
    return;
  }
}
/* 0x5619a0, the allocation handler of the burglary event 0x3f (he_RunBurglary): an older burglary event against the
   same building makes this one stage -1 (freed on its first run); its due clock is the game clock plus 1 second */

void he_AllocBurglary(AIJOB *ev) {
  AIJOB *x = ev;
  AIJOB *o;

  for (o = he_FindEvent(1, 0, HE_EINBRUCH); o != 0; o = he_NextEvent()) {
    if (o != ev && o->targetBld == x->targetBld) {
      ev->stage = -1;
      break;
    }
  }
  ev->end = ai_Time_rec;
  gm_AddTime(&ev->end, 0, 0, 1);
}
/* 0x561a20, the run handler of the burglary event 0x3f ("Einbruch", AIJOB.burglary*; its alloc handler he_AllocBurglary): the
   gang is the up to 8 characters of AIJOB.ids (-1: none); the function runs to 0x5628dc with its jump table 0x5628bc.
   Stage 0 sends the gang (sv_MoveToGroup into the event) to the target building (none: cancelled) and waits 4 minutes;
   stage 1 waits (4 minutes more) until every member with a model stands at the target's door, then stage 2 in a
   second. Stage 2 asks the watch (he_DetectAttack, range 5000): a patrol that sees it accuses the event's character
   (gv_Accuse 0x17, the cm slot kept) and is bound (stage 3); else the gang breaks in (stage 5 in 15 minutes).
   Stage 3 waits for the accusation, then the patrol's character executes the proof (stage 4, 10 minutes); stage 4
   waits (6 minutes) while the patrol is still bound, then the guild's master pays the patrol's character a reward
   (gm_PlayerFactor of 550 + a random 0 .. 199; the news 0x19ea / 0x19eb), the patrol's start building counts it (field
   0x65), every gang member loses 100 + a random 0 .. 99 health and the gang walks back to the guild ("Entdeckt"); the
   record ends. Stage 5 brings the gang into the guild (gm_SkillPoints 2 each) and rolls the theft: the guild's spy
   report on the target (object 0xca: reportKnow %, at least 0.1 %) less 0.35 * 1 % of the target's skill 7 against a
   random number, and only an unprotected target (he_NoProtectionEvent); the accusation 0x17 is made either way. A
   theft moves the share of the owner's worth (gm_BuildingValues) times 1 .. 1.05 and the guild's skill 1 bonus from
   the owner to the master, and with a guild store (0x116) each goods of the target's stall (0x2a) but 0x1c1 .. 0x1c7
   and 0x2af / 0x2b0, by half a chance, n * 0.1 of its amount (at least 1, n the gang's size) is sold into the store and
   counted at its price; the loot list goes to the master (0x19e6, "_NACHRICHTEN_HS_74") and the owner is told 0x19e8
   ("_NACHRICHTEN_HS_27"); a failed one tells the master 0x19e7 ("_NACHRICHTEN_HS_75") and the owner 0x19e9. The spy
   report moves out of the guild and the record is freed. Stages -2 / -1 send the gang back to the guild and free it */
void he_RunBurglary(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b, *g, *gb;
  AIOBJ *room = 0, *stall, *store = 0, *it;
  AICHAR *c, *owner, *master = 0, *guard;
  AIJOB *w;
  AIJOB *patrol;
  AIFIN *fin;
  CRIME *cr;
  char text[0x200];
  char line[0x100];
  int k, ok, amt, skill;
  int n = 0;
  AIOBJ *report = 0;
  float know, sk;

  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        sv_MoveToGroup(b, 0, c->id, ev);
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], b->id, -1, 0, 1, "Einbruch");
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 4, 0);
    ev->stage = 1;
    return;
  case 1:
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0 &&
          c->scene != 0 && sv_IsAtDoor(c, b) == 0) {
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 4, 0);
        return;
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = 2;
    return;
  case 2:
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b != 0) {
      HEDETECT d;

      owner = &ai_Chars[b->owner];
      d.bld = b;
      d.range = 5000.0f;
      d.ev = ev;
      d.found = 0;
      if (he_DetectAttack((intptr_t)&d) != 0) {
        patrol = d.found;
        x->burglarySlot =
            gv_Accuse(0x17, 1, ai_Chars[ev->chr].netId, owner->netId, b->id);
        x->burglaryWatch = patrol->id;
        x->burglaryGuardBld = patrol->patrolStart;
        ev->stage = 3;
        ev->end = ai_Time_rec;
        return;
      }
    }
    ev->stage = 5;
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0xf, 0);
    return;
  case 3:
    if (x->burglarySlot != -1 && cm_GetSlotState(x->burglarySlot) == CM_SLOT_PENDING)
      return;
    b = gm_BuildQuery(1, 1, x->targetBld);
    w = he_FindEvent(1, 1, x->burglaryWatch);
    if (b == 0 || w == 0 || w->patrolWait != ev->id || x->burglarySlot == -1) {
      ev->stage = -1;
      return;
    }
    guard = &ai_Chars[w->chr];
    cr = (CRIME *)cm_GetSlotValue(x->burglarySlot);
    if (guard != 0 && cr != 0)
      cm_SendProofExecuted(cr->id, guard->netId);
    ev->stage = 4;
    gm_AddTime(&ev->end, 0, 10, 0);
    return;
  case 4:
    w = he_FindEvent(1, 1, x->burglaryWatch);
    if (w == 0)
      ev->stage = -1;
    else if (w->patrolWait == ev->id)
      gm_AddTime(&ev->end, 0, 6, 0);
    else {
      b = gm_BuildQuery(1, 1, x->targetBld);
      if (b != 0) {
        int reward;

        g = gm_BuildQuery(1, 1, x->burglaryGuild);
        if (g != 0)
          master = gm_FindChar(ai_Chars[g->owner].netId);
        guard = &ai_Chars[w->chr];
        if (guard != 0 && master != 0) {
          reward = gm_PlayerFactor(util_Random(200) + 0x226, ai_OwnPlayer);
          txt_Format(text, TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT, b,
                     reward, guard->id);
          he_ShowNews(master->netId, master->netId, text, 1, 0x5f0,
                      "_NACHRICHTEN_HS_76");
          txt_Format(text,
                     TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT_STADTWACHE, b,
                     reward);
          he_ShowNews(guard->netId, guard->netId, text, 1, 0x5f0,
                      "_NACHRICHTEN_HS_77");
          cm_SendMoveGoodsUnchecked(guard->netId, master->netId, ai_OwnPlayer,
                                    reward);
        }
        gb = gm_BuildQuery(1, 1, x->burglaryGuardBld);
        if (gb != 0) {
          cm_BeginFieldBlock(gb, gb->id);
          cm_AddFieldValues(4, 1, 0x65, &reward); /* 0x65: AIBLD.earnings */
          cm_SendFieldDeltas();
        }
      }
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0)
          gm_AddHealth(c->id, -100 - util_Random(100));
      }
      g = gm_BuildQuery(1, 1, x->burglaryGuild);
      if (g != 0) {
        room = gm_GetGebaeudeHauptraum(g);
        for (k = 0; k < 8; k++) {
          if (ev->ids[k] != -1) {
            cm_SendChrStop(ev->ids[k]);
            cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                   "Entdeckt");
          }
        }
      }
      ev->stage = -1;
    }
    return;
  case 5:
    b = gm_BuildQuery(1, 1, x->targetBld);
    g = gm_BuildQuery(1, 1, x->burglaryGuild);
    if (g != 0)
      master = gm_FindChar(ai_Chars[g->owner].netId);
    if (b == 0 || master == 0) {
      ev->stage = -1;
      return;
    }
    owner = &ai_Chars[b->owner];
    if (owner == 0) {
      ev->stage = -1;
      return;
    }
    if (g != 0) {
      room = gm_GetGebaeudeHauptraum(g);
      store = gm_Query(g->objList, 2, 6, 0, ob_LAGERFLAECHE_ALLGEMEIN);
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
          cm_SendChrStop(ev->ids[k]);
          cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                 "Einbruch");
          n++;
          gm_SkillPoints(c, 2);
          sv_MoveToGroup(g, 0, c->id, 0);
        }
      }
      for (report = gm_Query(g->objList, 1, 0, ob_WEIHPLAKETTE_1); report != 0;
           report = gm_QueryNext()) {
        if (report->reportBld == b->id)
          break;
      }
      if (report != 0)
        know = (float)(report->reportKnow * 0.01);
      else
        know = 0.0f;
      if (0.001f > know)
        know = 0.001f;
      owner = &ai_Chars[b->owner];
      skill = gm_BuildingSkill(b, 7, 1);
      sk = skill * 0.01f;
      ok = util_RandomF() < (know = (float)(know - sk * 0.35));
    } else
      ok = 0;
    if (he_NoProtectionEvent(b) == 0)
      ok = 0;
    gv_Accuse(0x17, 1, ai_Chars[g->owner].netId, owner->netId, b->id);
    if (ok) {
      char loot[0x400];
      int vals[2];
      int money;

      strcpy(loot, "");
      memset(loot + 1, 0, sizeof(loot) - 1);
      b = gm_BuildQuery(1, 1, x->targetBld);
      stall = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
      gm_BuildingValues(b, vals);
      money = vals[0];
      money = (int)((util_Random(50) * 0.001f + 1.0) * money);
      money = (int)((gm_BuildingSkill(g, 1, 1) * 0.0025f + 1.0f) * money);
      money = money < 0 ? 0 : money;
      txt_Format(line, (intptr_t)"$Z%T$A", money);
      strcat(loot, line);
      cm_SendMoveGoodsUnchecked(master->netId, owner->netId, ai_OwnPlayer,
                                money);
      cm_BeginFieldBlock(g, g->id);
      cm_AddFieldValues(4, 1, 0x69, &money); /* 0x69: AIBLD.daySum */
      cm_SendFieldDeltas();
      if (stall != 0) {
        if (store != 0) {
          for (it = gm_Query(stall->list, 1, 5); it != 0; it = gm_QueryNext()) {
            if (util_Random(100) > 0x32 && it->id != ob_MOSCHUS && it->id != ob_LAVENDEL &&
                it->id != ob_JASMIN && it->id != ob_ROSE && it->id != ob_FLACHS &&
                it->id != ob_PFLANZENFARBSTOFF && it->id != ob_KROETENAUGE && it->id != ob_FLEDERMAUSBLUT &&
                it->id != ob_SPINNENBEIN) {
              amt = gm_ListAmount(stall, it);
              amt = (int)(amt * (n * 0.1));
              if (amt < 1)
                amt = 1;
              sprintf(line, "%i %s$A", amt,
                      txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * it->id]);
              strcat(loot, line);
              cm_SendExSellObject(store->objId, stall->objId, it->id, amt,
                                  ai_OwnPlayer, 0);
              money = (int)(gm_GoodsPrice(it->id, ai_OwnPlayer) * amt + money);
            }
          }
        } else
          strcpy(loot, txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_NEW1]);
      }
      fin = gm_PlayerRecord(master);
      if (fin != 0)
        fin->burglaryTakings += money;
      g->roundSums[0] += money;
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_SPIELERVERSUCH_GELUNGEN,
                   TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB, owner->id, b);
        strcat(text, loot);
        he_MessageBoxQuickjump(master->netId, master->netId, text, 1, 0x5f0,
                               b->id, -1, 0, "_NACHRICHTEN_HS_74");
      }
      if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_OPFERVERSUCH_GELUNGEN, b,
                   money);
        he_MessageBoxQuickjump(owner->netId, owner->netId, text, 0, 0x5f0,
                               b->id, -1, 0, "_NACHRICHTEN_HS_27");
      }
    } else {
      b = gm_BuildQuery(1, 1, x->targetBld);
      if (b != 0) {
        if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
          txt_Format(
              text, TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_SPIELERVERSUCH_MISSLUNGEN,
              owner->id, b, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB);
          he_MessageBoxQuickjump(master->netId, master->netId, text, 1, 0x5f0,
                                 b->id, -1, 0, "_NACHRICHTEN_HS_75");
        }
        if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
          txt_Format(text,
                     TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_OPFERVERSUCH_MISSLUNGEN,
                     b);
          he_MessageBoxQuickjump(owner->netId, owner->netId, text, 1, 0x5f0,
                                 b->id, -1, 0, 0);
        }
      }
    }
    if (report != 0 && (gb = gm_BuildQuery(1, 1, x->burglaryGuild)) != 0)
      cm_SendMoveObject(gb->id, -1, report->objId);
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    g = gm_BuildQuery(1, 1, x->burglaryGuild);
    if (g != 0)
      room = gm_GetGebaeudeHauptraum(g);
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        cm_SendChrStop(ev->ids[k]);
        if (g != 0 && room != 0)
          cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                 "Einbruch");
        else
          cm_SendChrGotoBuilding(ev->ids[k], -1, -1, 0, 0, "Einbruch");
        sv_MoveToGroup(0, 0, c->id, 0);
      }
    }
    he_FreeEvent(ev);
    return;
  }
}
/* 0x5628e0, the run handler of the building spying event 0x40 ("GebSpionage", AIJOB.bldSpy*; alloc handler
   he_AllocDueInOne): stage 0 sends the spies (sv_MoveToGroup into the event) to the target building (none:
   cancelled), 10 minutes; stage 1 waits (5 minutes more) until every spy with a model stands at the door with its
   actions done, then sets the spying time: the target's rank * 120 * 252 / the spies' mean skill 2 points (at least 1),
   by their number, at most 2880 minutes (no spy: freed). Stage 2 brings them back to their building and writes the
   report (message 0x5e, HESPYREPORT): a tenth of the owner's worth (at most 1.6 million), the price of the target's
   stall goods, its skill 7 and the knowledge: n * the mean skill 2 points (at least 42) / 4 by the target's rank,
   + a random -2 .. 1, within 2 .. 100; a player master (kind 6 / 7) without a character of the building with the
   flag 1 (+0x1b4) gets the message box 0x19f8 ("_NACHRICHTEN_HS_78", a quick jump to the main object). The record is
   freed. Stages -2 / -1 send the spies back and free it */
void he_RunBuildingSpying(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b, *g;
  AIOBJ *room = 0, *stall, *it, *obj;
  AICHAR *c, *owner, *master, *spy = 0, *p;
  char text[0x400];
  int k, n, sum, all, worth, know;
  double mean;
  float t, v, amt;

  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      c = gm_FindChar(ev->ids[k]);
      if (c != 0) {
        cm_SendChrStop(c->netId);
        cm_SendChrGotoBuilding(c->netId, b->id, -1, 0, 1, "GebSpionage");
        sv_MoveToGroup(b, 0, c->id, ev);
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 10, 0);
    ev->stage = 1;
    return;
  case 1:
    all = 1;
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    for (k = 0; k < 8; k++) {
      c = gm_FindChar(ev->ids[k]);
      if (c != 0 && c->scene != 0 && sv_IsAtDoor(c, b) == 0 &&
          c->scene->actions != 0)
        all = 0;
    }
    if (all != 0) {
      sum = 0;
      n = 0;
      for (k = 0; k < 8; k++) {
        c = gm_FindChar(ev->ids[k]);
        if (c != 0) {
          sum += gm_SkillPoints(c, 2);
          n++;
        }
      }
      if (n == 0)
        break;
      sum /= n;
      mean = 1.0 > sum ? 1.0 : sum;
      b = gm_BuildQuery(1, 1, x->targetBld);
      if (b == 0) {
        ev->stage = -1;
        return;
      }
      t = (float)((gm_BuildingRank(b) * 120.0) * (252.0f / (int)mean) / n);
      t = 2880.0f < t ? 2880.0f : t;
      ev->start = ai_Time_rec;
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, (int)t, 0);
      ev->stage = 2;
      return;
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 5, 0);
    return;
  case 2:
    g = gm_BuildQuery(1, 1, x->bldSpyHome);
    if (g == 0) {
      ev->stage = -1;
      return;
    }
    master = gm_FindChar(ai_Chars[g->owner].netId);
    room = gm_GetGebaeudeHauptraum(g);
    sum = 0;
    n = 0;
    for (k = 0; k < 8; k++) {
      c = gm_FindChar(ev->ids[k]);
      if (c != 0) {
        sum += gm_SkillPoints(c, 2);
        spy = c;
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                               "GebSpionage");
        sv_MoveToGroup(g, 0, c->id, 0);
        n++;
      }
    }
    if (n == 0) {
      he_FreeEvent(ev);
      return;
    }
    sum /= n;
    sum = (int)(42.0f > sum ? 42.0f : sum);
    b = gm_BuildQuery(1, 1, x->targetBld);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    {
      HESPYREPORT rec;

      owner = &ai_Chars[b->owner];
      stall = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
      worth = gm_GetWorth(owner->id);
      if (worth >= 1600000)
        worth = 1600000;
      rec.worth = (int)(worth * 0.1);
      worth = 0;
      if (stall != 0) {
        for (it = gm_Query(stall->list, 1, 5); it != 0; it = gm_QueryNext()) {
          amt = (float)gm_ListAmount(stall, it);
          worth += (float)(amt * gm_GoodsPrice(it->id, ai_OwnPlayer));
        }
      }
      v = (float)n * sum * 0.25f;
      know = (int)(v / gm_BuildingRank(b));
      know += util_Random(4) - 2;
      if (know > 100)
        know = 100;
      else if (know < 2)
        know = 2;
      rec.when = ai_Time_rec;
      rec.bld = b->id;
      rec.goods = worth;
      rec.skill = gm_BuildingSkill(b, 7, 1);
      rec.know = know;
      cm_SendSpyReport(g, &rec);
    }
    if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
      p = gm_FindCharacterByMaster(g);
      if (spy != 0 && (p == 0 || (p->flags1b4 & 1) == 0)) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_SPIONAGE_EVENT_SPIELERVERSUCH_GELUNGEN,
                   spy->id, owner->id, b);
        obj = gm_BuildingMainObject(g);
        he_MessageBoxQuickjump(master->netId, master->netId, text, 1, 0x5f0,
                               x->bldSpyHome, obj->objId, 0,
                               "_NACHRICHTEN_HS_78");
      }
    }
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    g = gm_BuildQuery(1, 1, x->bldSpyHome);
    if (g != 0)
      room = gm_GetGebaeudeHauptraum(g);
    for (k = 0; k < 8; k++) {
      c = gm_FindChar(ev->ids[k]);
      if (c != 0) {
        cm_SendChrStop(ev->ids[k]);
        if (g != 0)
          cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                 "GebSpionage");
        sv_MoveToGroup(0, 0, c->id, 0);
      }
    }
    break;
  default:
    return;
  }
  he_FreeEvent(ev);
}
/* 0x563070, the allocation handler of the ambush event 0x48 (he_RunAmbush): the due clock and the give-up time are now,
   the give-up time 48 hours ahead and the due clock 1 second ahead */

void he_AllocAmbush(AIJOB *ev) {
  AIJOB *x = ev;

  ev->end = ai_Time_rec;
  x->ambushUntil = ai_Time_rec;
  gm_AddTime(&x->ambushUntil, 0x30, 0, 0);
  gm_AddTime(&ev->end, 0, 0, 1);
}

/* 0x5630f0, the run handler of the ambush event 0x48 ("\334berfall", AIJOB.ambush*; alloc handler he_AllocAmbush): waits for
   its cm slot (AIJOB.exSlot) first. Stage 0 sends the gang to the place (with option 2: sv_MoveToGroup into the
   event, their mean skills[2]; no member: the event ends) and waits 30 minutes. Stage 1 (option 2) checks that every
   member stands within 25000 of the place (scene object, d3_PointToWorld), lets them idle (he_CharacterBehavior)
   and, when they all do, picks up to three transports (event 15) of other characters (all of one owner) not taken
   yet whose cart stands within 1500 of the place or whose goods' value suits the gang's level (skill / 42: 0 ..
   5 from 100 .. 500 up to above 700); when one was taken, with a chance of 80 of 100 (30 while an event 0x51 runs,
   none with gm_AllowAll) and no fight 3 running (cm_FindPartyOfKind), the gang raids them: a fight party (G28REC kind 3, flags
   0xa2, variant 1 | 8 at a "STADT" place) of the gang's building owner against the transports' owner, the carts'
   objects in fight.carts, the carts' escorts armed (ai_ArmGateGuards; one cart of escort 2: kinds 2 and 1), the gang
   as raiders, in 15 minutes (stage 2). Else it waits 10 .. 14 minutes more until the event's time is up (then the
   cm ends it). Stage 2 waits for the party's slot (no party: cm slot 1), stage 3 waits (5 minutes) while the party
   runs, then ends a second later. Stages -2 / -1 send the gang (option 2) home and free the record */
void he_RunAmbush(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b;
  AICHAR *c;
  AIJOB *t, *busy;
  AIOBJ *cart;
  AIOBJ *cartObj[3];
  AIJOB *carts[3];
  D3OBJECT *o;
  D3VECTOR4 pos;
  int *p;
  int k, n, all, nearby, rich, scene, owner, chance, value, level;

  if (ev->exSlot != -1 && cm_GetSlotState(ev->exSlot) == CM_SLOT_PENDING)
    return;
  ev->exSlot = -1;
  switch (ev->stage) {
  case 0:
    if (ev->opts & 2) {
      n = 0;
      x->ambushSkill = 0;
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
          sv_MoveToGroup(0, 0, c->id, ev);
          cm_SendChrGotoBuilding(ev->ids[k], -1, -1, x->ambushPlace, 1,
                                 "\334berfall");
          x->ambushSkill += c->skills[2];
          n++;
        }
      }
      if (n != 0)
        x->ambushSkill /= n;
      else {
        ev->exSlot = cm_SendExSetHE(-1, ev);
        x->ambushSkill = 0;
        return;
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0x1e, 0);
    ev->stage++;
    return;
  case 1:
    if (ev->opts & 2) {
      all = 1;
      cartObj[0] = 0;
      cartObj[1] = 0;
      cartObj[2] = 0;
      n = 0;
      owner = -1;
      scene = d3_CurrentScene;
      d3if_SelectScene(0, 1);
      o = d3_FindObject(0, 0x100, 0, x->ambushPlace);
      if (o != 0)
        d3_PointToWorld(o, &o->pos, &pos.v);
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0 &&
            d3_VecEqual(&c->scene->obj->pos, &pos.v, 25000.0f) == 0) {
          all = 0;
          break;
        }
      }
      he_CharacterBehavior(ev, &pos.v);
      busy = he_FindEvent(1, 0, HE_EVT_RAUBRITTER);
      t = he_FindEvent(1, 0, HE_TRANSPORT);
      for (; all != 0 && o != 0 && t != 0 && n < 3; t = he_NextEvent()) {
        AIRECIPE goods;
        CHARACTER *task;

        if (t->transportAmbushed != 0 || t->chr == ev->chr ||
            (owner != -1 && owner != ai_Chars[t->chr].netId))
          continue;
        nearby = 0;
        rich = 0;
        cart = gm_FindObjectInst(t->transportCart);
        if (cart == 0)
          continue;
        task = cart->sceneObj;
        if (d3_VecEqual(&task->obj->pos, &pos.v, 1500.0f) != 0)
          nearby = 1;
        gm_StallGoodsList(cart, &goods);
        value = goods.value;
        if (value <= 0)
          continue;
        level = (int)(x->ambushSkill * 0.023809524f);
        if (level == 0 && value > 100 && value < 500)
          rich = 1;
        else if (level == 1) {
          if (value > 200 && value < 750)
            rich = 1;
        } else if (level == 2) {
          if (value > 300 && value < 1000)
            rich = 1;
        } else if (level == 3) {
          if (value > 500 && value < 1500)
            rich = 1;
        } else if (level == 4) {
          if (value > 600 && value < 1750)
            rich = 1;
        } else if (level == 5 && value > 700)
          rich = 1;
        if (rich != 0 || nearby != 0) {
          carts[n] = t;
          owner = ai_Chars[t->chr].netId;
          t->transportAmbushed = 1;
          cartObj[n] = gm_Query(0, 2, 7, 1, t->transportCart);
          n++;
        }
      }
      chance = busy != 0 ? 30 : 80;
      if (gm_AllowAll)
        chance = 0;
      d3if_SelectScene(scene, 1);
      if (n != 0 && cm_FindPartyOfKind(3, -1) == 0 &&
          util_Random(100) > chance) {
        G28REC party;

        b = gm_BuildQuery(1, 1, ev->from);
        if (b == 0)
          break;
        memset(&party, 0, sizeof(party));
        party.kind = 3;
        party.flags = 0xa2;
        party.thing = -1;
        party.used = 2;
        party.host = ai_Chars[ai_PlayerId].netId;
        party.members[0] = ai_Chars[b->owner].netId;
        party.members[1] = owner;
        party.variant = 1;
        if (o != 0 && strstr(o->name, "STADT") != 0)
          party.variant |= 8;
        for (k = 0; k < 16; k++) {
          party.fight.attackers[k] = -1;
          party.fight.defenders[k] = -1;
        }
        for (k = 0; k < 3; k++) {
          if (cartObj[k] != 0)
            party.fight.carts[k] = cartObj[k]->objId;
          else
            party.fight.carts[k] = -1;
        }
        for (k = 0; k < n; k++) {
          if (cartObj[k]->escort == 2 && n == 1) {
            ai_ArmGateGuards(&party, cartObj[k]->escort);
            ai_ArmGateGuards(&party, 1);
          } else
            ai_ArmGateGuards(&party, cartObj[k]->escort);
        }
        party.fight.attackerBld = b->id;
        memcpy(party.fight.attackers, ev->ids, sizeof(ev->ids));
        party.time = ai_Time_rec;
        gm_AddTime(&party.time, 0, 0xf, 0);
        x->ambushPartySlot = cm_SendNewParty(&party);
        ev->end = ai_Time_rec;
        ev->stage = 2;
        return;
      }
    }
    if (gm_CompareTime(&ai_Time_rec, &x->ambushUntil) < 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, util_Random(5) + 10, 0);
      return;
    }
    ev->exSlot = cm_SendExSetHE(-1, ev);
    return;
  case 2:
    if (cm_GetSlotState(x->ambushPartySlot) == CM_SLOT_PENDING)
      return;
    p = (int *)cm_GetSlotValue(x->ambushPartySlot);
    if (p == 0) {
      ev->exSlot = cm_SendExSetHE(1, ev);
      return;
    }
    x->ambushParty = *p;
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 1, 0);
    ev->stage = 3;
    return;
  case 3:
    if (cm_PartyById(x->ambushParty) != 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 5, 0);
      return;
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = -1;
    return;
  case -2:
  case -1:
    if (ev->opts & 2) {
      b = gm_BuildQuery(1, 1, ev->from);
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
          if (b != 0)
            cm_SendChrGotoBuilding(c->netId, b->id, -1, 0, 0, "\334berfall");
          sv_MoveToGroup(0, 0, c->id, 0);
        }
      }
    }
    break;
  default:
    return;
  }
  he_FreeEvent(ev);
}
/* 0x563980, the allocation handler of the events 0x31, 0x40, 0x49 and 0x75: the due clock is the game clock plus 1 second */

void he_AllocDueInOne(AIJOB *ev) {
  ev->end = ai_Time_rec;
  gm_AddTime(&ev->end, 0, 0, 1);
}
/* 0x5639c0, the run handler of the attack event 0x49 ("Angriff"; alloc handler he_AllocDueInOne): a gang (ids[]) from
   the building raidStart attacks the building raidTarget, with the raid event's words (AIJOB.raid*, as he_RunRaid).
   Stage 0 sends the gang to the target (no target or start building: freed), 10 minutes; stage 1 waits (10 minutes)
   while a member's scene character has actions queued, then stage 2 in a second. Stage 2 (no target: ends) rolls
   random(0x4b) + 100 * the start building's spy report on the target (object 0xca: (reportKnow + 100) / 100, else 1;
   10 with gm_AllowAll) against 125 * (1 + 0.01 * the target's skill 5): above it a fight party of kind 3 (variant 2:
   up to six living people of the target against up to six of the gang, in 30 minutes) is posted (stage 3), but with
   no defender or no attacker the target is looted (cm_LootStock, the start building's roundSums[0] counts it, the
   message boxes 0x1c54 to the owner and 0x1c55 to the event's character; stage 5); either way the spy report moves
   out of the start building. Not above it the attack fails (0x114b with the start building's fight role to the
   event's character, 0x1c56 to a player owner; stage 5). Stage 3 waits for the party's slot and keeps its id (stage
   4), stage 4 waits (5 minutes) until the party is over (stage 5 in a second); stages 5 / -2 / -1 send the gang to
   the start building's main room and free the record */
void he_RunAttack(AIJOB *ev) {
  AIBLD *b, *home;
  AICHAR *c, *owner, *me;
  AIOBJ *o, *room = 0;
  G28REC party;
  char text[0x800];
  int i, n, k, loot, role;
  float chance = 1.0f, defence;

  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, ev->raidTarget);
    home = gm_BuildQuery(1, 1, ev->raidStart);
    if (b == 0 || home == 0)
      break;
    for (i = 0; i < 8; i++) {
      if (ev->ids[i] != -1) {
        c = gm_FindChar(ev->ids[i]);
        cm_SendChrStop(ev->ids[i]);
        cm_SendChrGotoBuilding(ev->ids[i], b->id, -1, 0, 0, "Angriff");
        sv_MoveToGroup(b, 0, c->id, ev);
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 10, 0);
    ev->stage = 1;
    return;
  case 1:
    for (i = 0; i < 8; i++) {
      if (ev->ids[i] != -1 && (c = gm_FindChar(ev->ids[i]))->scene != 0 &&
          c->scene->actions != 0) {
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 10, 0);
        return;
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = 2;
    return;
  case 2:
    b = gm_BuildQuery(1, 1, ev->raidTarget);
    if (b == 0) {
      ev->stage = -1;
      return;
    }
    owner = &ai_Chars[b->owner];
    me = &ai_Chars[ev->chr];
    defence = (float)(gm_BuildingSkill(b, 5, 1) * 0.01 + 1.0);
    home = gm_BuildQuery(1, 1, ev->raidStart);
    o = gm_Query(home->objList, 1, 0, ob_WEIHPLAKETTE_1);
    for (; o != 0; o = gm_QueryNext())
      if (o->reportBld == b->id)
        break;
    if (o != 0)
      chance = (float)((o->reportKnow + 100.0) * 0.01);
    if (gm_AllowAll != 0)
      chance = 10.0f;
    if ((float)util_Random(0x4b) + chance * 100.0f > defence * 125.0f) {
      memset(&party, 0, sizeof(party));
      party.kind = 3;
      party.flags = 0xa2;
      party.thing = b->id;
      party.used = 2;
      party.host = ai_Chars[ai_PlayerId].netId;
      party.members[0] = me->netId;
      party.members[1] = owner->netId;
      party.variant = 2;
      for (i = 0; i < 16; i++) {
        party.fight.attackers[i] = -1;
        party.fight.defenders[i] = -1;
      }
      n = 0;
      for (i = 0; i < 768 && n < 6; i++) {
        if (ai_Chars[i].health != 0 && ai_Chars[i].bld == b) {
          party.fight.defenders[n] = ai_Chars[i].netId;
          n++;
        }
      }
      for (i = 0; i < 3; i++)
        party.fight.carts[i] = -1;
      home = gm_BuildQuery(1, 1, ev->raidStart);
      party.fight.attackerBld = home->id;
      k = 0;
      for (i = 0; i < 8 && k < 6; i++) {
        if (ev->ids[i] != -1) {
          party.fight.attackers[k] = ev->ids[i];
          k++;
        }
      }
      if (k != 0 && n != 0) {
        party.time = ai_Time_rec;
        gm_AddTime(&party.time, 0, 0x1e, 0);
        ev->raidSlot = cm_SendNewParty(&party);
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 0, 1);
        ev->stage = 3;
      } else {
        home = gm_BuildQuery(1, 1, ev->raidStart);
        b = gm_BuildQuery(1, 1, ev->raidTarget);
        loot = cm_LootStock(b, home, &ai_Chars[ev->chr], &ai_Chars[b->owner]);
        if (home != 0)
          home->roundSums[0] += loot;
        txt_Format(text, TXT_NEV_KAMPF_UEBERFALL_KEINE_SOELDNER_OPFER, b, loot);
        he_MessageBoxQuickjump(ai_Chars[b->owner].netId, -1, text, 0, 0x5f0,
                               b->id, -1, 0, (char *)0);
        txt_Format(text, TXT_NEV_KAMPF_UEBERFALL_KEINE_SOELDNER_TAETER,
                   b->owner, b, loot);
        he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, -1, text, 0, 0x5f0,
                               b->id, -1, 0, (char *)0);
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 0, 1);
        ev->stage = 5;
      }
      if (o != 0 && (home = gm_BuildQuery(1, 1, ev->raidStart)) != 0)
        cm_SendMoveObject(home->id, -1, o->objId);
      return;
    }
    home = gm_BuildQuery(1, 1, ev->raidStart);
    b = gm_BuildQuery(1, 1, ev->raidTarget);
    role = cm_FightRole(home) + TXT_K_ALLGEMEIN_ORGAS;
    txt_Format(text, TXT_K_B2B_EVENT_ANGREIFER_TARNUNG_NICHT_DURCHSCHAUT, role,
               b->owner, b, role);
    he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, -1, text, 0, 0x5f0, b->id,
                           -1, 0, (char *)0);
    if (ai_Chars[b->owner].kind == AICHAR_PLAYER || ai_Chars[b->owner].kind == AICHAR_NETPLAYER) {
      txt_Format(text, TXT_NEV_KAMPF_TARNUNG, b);
      he_MessageBoxQuickjump(ai_Chars[b->owner].netId, -1, text, 0, 0x5f0,
                             b->id, -1, 0, (char *)0);
    }
    ev->stage = 5;
    return;
  case 3:
    if (cm_GetSlotState(ev->raidSlot) == CM_SLOT_PENDING)
      return;
    ev->raidParty = ((G28REC *)cm_GetSlotValue(ev->raidSlot))->id;
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 1, 0);
    ev->stage = 4;
    return;
  case 4:
    if (cm_PartyById(ev->raidParty) != 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 5, 0);
      return;
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = 5;
    return;
  case 5:
  case -2:
  case -1:
    home = gm_BuildQuery(1, 1, ev->raidStart);
    if (home != 0)
      room = gm_GetGebaeudeHauptraum(home);
    for (i = 0; i < 8; i++) {
      if (ev->ids[i] != -1 && (c = gm_FindChar(ev->ids[i])) != 0) {
        cm_SendChrStop(c->netId);
        if (home != 0)
          cm_SendChrGotoBuilding(c->netId, home->id, room->objId, 0, 0,
                                 "Angriff");
        sv_MoveToGroup(0, 0, c->id, 0);
      }
    }
    break;
  default:
    return;
  }
  he_FreeEvent(ev);
}
/* 0x5642e0, the allocation handler of the fire event 0x4e (AIJOB.fire*), as the storm's he_AllocStorm: the buildings of
   kind 6 (gm_BuildQuery (1, 6) / gm_BuildNext) that are no home / type 10, have a scene object and are not of a
   building type of kind 3 are collected (at most 0x100); blds[1..15] = -1, blds[0] is the target: the event's own
   building, else a random pick of the list; the ones whose scene position (d3_PointToWorld) lies within radius of
   the target's become blds[1..15]; center is the target's id. The due clock is now; after the hour 20 it is moved to
   the next year field at 8 .. 17 o'clock, but the clock is then set to now again and only an hour below 7 is moved
   to 8 .. 17 */
void he_AllocFire(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *list[0x100];
  AIBLD *b, *c;
  AIBTYPE *t;
  D3OBJECT *o;
  D3VECTOR4 p1, p2;
  unsigned short n = 0, k = 1;
  int i;

  for (b = gm_BuildQuery(1, 6); b != 0; b = gm_BuildNext()) {
    t = &ai_BTypesPtr[b->type];
    if (gm_IsHomeType(b) == 0 && gm_IsType10(b) == 0 && b->object != 0 &&
        t->kind != gt_BRUNNEN)
      list[n++] = b;
  }
  for (i = 1; i < 0x10; i++)
    x->fireBlds[i] = -1;
  if (x->fireBlds[0] == -1) {
    c = list[util_Random(n)];
    x->fireBlds[0] = c->id;
  } else {
    c = gm_BuildQuery(1, 1, x->fireBlds[0]);
  }
  for (i = 0; i < n && k < 0x10; i++) {
    b = list[i];
    o = b->object;
    d3_PointToWorld(o, &o->pos, &p1.v);
    o = c->object;
    d3_PointToWorld(o, &o->pos, &p2.v);
    if (b != c && d3_VecEqual(&p1.v, &p2.v, (float)x->fireRadius) != 0)
      x->fireBlds[k++] = b->id;
  }
  x->fireCenter = c->id;
  ev->end = ai_Time_rec;
  if (ev->end.hour > 20) {
    ev->end.hour = util_Random(10) + 8;
    ev->end.year++;
  }
  ev->end = ai_Time_rec;
  if (ev->end.hour < 7)
    ev->end.hour = util_Random(10) + 8;
}
/* 0x5644e0, the run handler of the fire event 0x4e (AIJOB.fire*; alloc handler he_AllocFire): stage 0 plays the voice
   "Brand_Beginn"; stage 1 (when due) picks the nearest of blds[] (not -1, not center) to the center building by the
   scene positions (d3_PointToWorld, at most 1e8 away) as the new center (none: -1); stage 2 (no center: on to 3)
   sets the center's entry in blds[] to -1 and sends the explosion message 0x4f for it (to the event's character,
   the building, 25, the flag 1 and this event's id), back to stage 1 in 10 minutes; stage 3 waits (10 minutes) while
   a burning event 0x4f of this fire runs, then plays "Brand_Ende" and frees the record; stages -2 / -1 free it */
void he_RunFire(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *c, *b;
  AIJOB *e;
  D3VECTOR4 p1, p2;
  AIBLD *nearest = 0;
  float best = 100000000.0f;
  float dx, dy, dz, d;
  int k;

  switch (ev->stage) {
  case 0:
    snd_QueueVoice(-8, 0, "Brand_Beginn", -1, 100);
    ev->stage++;
    return;
  case 1:
    c = gm_BuildQuery(1, 1, x->fireCenter);
    for (k = 0; k < 16; k++) {
      if (c != 0 && x->fireBlds[k] != -1 && x->fireBlds[k] != c->id &&
          (b = gm_BuildQuery(1, 1, x->fireBlds[k])) != 0) {
        d3_PointToWorld(c->object, &c->object->pos, &p1.v);
        d3_PointToWorld(b->object, &b->object->pos, &p2.v);
        dx = p1.x - p2.x;
        dy = p1.y - p2.y;
        dz = p1.z - p2.z;
        d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (d < best) {
          best = d;
          nearest = b;
        }
      }
    }
    if (nearest != 0)
      x->fireCenter = nearest->id;
    else
      x->fireCenter = -1;
    ev->end = ai_Time_rec;
    ev->stage++;
    return;
  case 2:
    if (x->fireCenter != -1) {
      c = gm_BuildQuery(1, 1, x->fireCenter);
      for (k = 0; c != 0 && k < 16; k++) {
        AIMSG m;

        if (x->fireBlds[k] == c->id) {
          x->fireBlds[k] = -1;
          m.type = HE_EVT_BRAND;
          m.to = ai_Chars[ev->chr].netId;
          m.fromId = c->id;
          m.time = ai_Time_rec;
          m.flags = 2;
          m.arg[0] = c->id;
          m.arg[1] = 0x19;
          m.extraFlag = 1;
          m.srcEvent = ev->id;
          cm_SendLongMessage(&m);
        }
      }
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 10, 0);
      ev->stage = 1;
      return;
    }
    ev->stage++;
    return;
  case 3:
    for (e = he_FindEvent(1, 0, HE_EVT_BRAND); e != 0; e = he_NextEvent()) {
      if (e->burnFire == ev->id) {
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 10, 0);
        return;
      }
    }
    snd_QueueVoice(-8, 0, "Brand_Ende", -1, 100);
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  }
}
/* 0x564860, the allocation handler of the burning event 0x4f (AIJOB.burn*): helpers[] = -1, the due clock and the second
   clock are now, state 0; no building bld: the record is freed; else the burning time is scaled by the distance
   (d3_PointToWorld positions) to the nearest building of kind 3 (gm_NearestBuilding) times 0.001, at most 1.5
   (none: 1.0) */
void he_AllocBurn(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b, *n;
  D3VECTOR4 p1, p2;
  float dx, dy, dz;
  float
      scale; /* a float: the original keeps the 1.0f a load (fld dword [1.0f]) joined with the distance */

  memset(x->burnHelpers, -1, sizeof x->burnHelpers);
  ev->end = ai_Time_rec;
  ev->clock60 = ai_Time_rec;
  x->burnState = 0;
  b = gm_BuildQuery(1, 1, x->burnBld);
  if (b == 0) {
    he_FreeEvent(ev);
    return;
  }
  n = gm_NearestBuilding(b, 3);
  if (n != 0) {
    d3_PointToWorld(b->object, &b->object->pos, &p1.v);
    d3_PointToWorld(n->object, &n->object->pos, &p2.v);
    dx = p1.x - p2.x;
    dy = p1.y - p2.y;
    dz = p1.z - p2.z;
    scale = sqrt(dx * dx + dy * dy + dz * dz);
    scale *= 0.001;
  } else {
    scale = 1.0f;
  }
  scale = min(1.5, scale);
  ev->exSlot = -1;
  x->burnDuration = (int)(x->burnDuration * scale);
}
/* 0x5649b0, the run handler of the burning event 0x4f (AIJOB.burn*; alloc handler he_AllocBurn): a posted event (opts 2)
   waits for its cm slot. Stage 0, every 4 minutes while state < 3 (the building gone: on to stage 1; its flag
   0x5a bit 0: stage -1): on the building's scene object the fire grows by one step: state 0 plays "Stichflamme_s"
   at it and, for the player's building, the voice "Brand_Betroffen" and (news) the message box 0x42d6; state 1
   attaches the loop "Brand_l"; the step's dummy ("dummy_FAHNE", "dummy_RAUCH_0", "dummy_BRAND", else the first)
   gives the place (+-32 in x / z, 20 down) where the script "specialEvents\hausbrand.esc" is run as
   "brand_he_<id>_<state>"; at state 1 a posted event sends the healthy characters of job kind 0 / 4 sent to the
   building (at most 16, helpers[]) to the nearest building of kind 3 to scoop water ("arbeit/schoepfen"). Stage 1,
   every 4 minutes: the building loses the worked minutes since the second clock / 3 in state (the burning time
   less that times the rain factor); the player hears "Brand_Zerstoert" (level 25 / 10 / 0 voices, at most every
   0x20d ticks); below state 3 back to stage 0; the helpers at the door ("dummy_TUER", 80 away) go back into the
   building, the others to the water; burnt down or gone: the event ends (cm_SendExSetHE). Stages -2 / -1: the
   helpers are sent back into the building, the three scripts stopped, the building's sound freed, the record freed */
void he_RunBurn(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b, *n;
  AICHAR *c;
  D3OBJECT *o;
  EVTSCRIPT *sc;
  struct SBSAMPLE *smp;
  struct D3SOUND *snd;
  int i, k, dmg, left, scene;
  float f, f6;
  double r;

  if ((ev->opts & 2) != 0 && ev->exSlot != -1) {
    if (cm_GetSlotState(ev->exSlot) == CM_SLOT_PENDING)
      return;
    ev->exSlot = -1;
  }
  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, x->burnBld);
    if (b != 0 && (b->flags5a & 1) != 0) {
      ev->stage = -1;
      return;
    }
    if (b != 0 && x->burnState < 3) {
      D3VECTOR4 p = {-243.0f, -90.0f, 190.0f};
      char names[3][64] = {"dummy_FAHNE", "dummy_RAUCH_0", "dummy_BRAND"};
      char text[0x400];

      scene = d3_CurrentScene;
      if (b->object != 0) {
        d3if_SelectScene(0, 1);
        if (x->burnState == 1) {
          smp = sb_GetSample(0, "Brand_l");
          if (smp != 0) {
            snd = d3snd_Attach(smp, b->object, 0x6b, 2200.0f);
            if (snd != 0)
              d3snd_Play(snd, 0, 0, 0);
          }
        } else if (x->burnState == 0) {
          smp = sb_GetSample(0, "Stichflamme_s");
          if (smp != 0)
            d3snd_PlayAt(smp, b->object, 0x6b, 2200.0f);
          if (b->owner == ai_PlayerId) {
            snd_QueueVoice(-8, 0, "Brand_Betroffen", 0, 100);
            if (x->burnNews != 0) {
              txt_Format(text, TXT_GROSSBRAND, b);
              he_MessageBoxQuickjump(ai_Chars[ai_PlayerId].netId, -1, text, 0,
                                     0x5ed, b->id, -1, 0, "");
            }
          }
        }
        o = d3_FindObject(b->object, 0x100, 0, names[x->burnState]);
        if (o != 0)
          d3_PointToWorld(o, &o->pos, &p.v);
        else
          o = d3_FindObject(b->object, 0x100, 0, "dummy_FAHNE");
        if (o != 0) {
          d3_PointToWorld(o, &o->pos, &p.v);
          p.x = p.x + util_Random(0x40) - 32.0f;
          p.z = p.z + util_Random(0x40) - 32.0f;
          p.y -= 20.0;
          sc = evt_Load("specialEvents\\hausbrand.esc");
          if (sc != 0) {
            sprintf(sc->name, "brand_he_%i_%i", ev->id, x->burnState);
            evt_RunScriptArgs(sc, 3, (int)p.x, (int)p.y, (int)p.z);
            sc->group = 0;
          }
        }
      } else if ((ev->opts & 2) != 0) {
        ev->exSlot = cm_SendExSetHE(-1, ev);
        return;
      }
      ev->end = ai_Time_rec;
      ev->clock60 = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 4, 0);
      d3if_SelectScene(scene, 1);
    } else {
      ev->stage++;
    }
    if (b == 0)
      ev->end = ai_Time_rec;
    if ((ev->opts & 2) != 0 && x->burnState == 1) {
      k = 0;
      n = gm_NearestBuilding(b, 3);
      if (n != 0) {
        for (i = 0; i < 768; i++) {
          if (ai_Chars[i].health != 0 && ai_Chars[i].scene != 0 &&
              ai_Chars[i].scene->group == b->id &&
              (ai_Chars[i].jobKind == 0 || ai_Chars[i].jobKind == HE_PRODUKTION) &&
              k < 16) {
            c = &ai_Chars[i];
            x->burnHelpers[k] = c->netId;
            cm_SendCharClear(x->burnHelpers[k], 0, 0);
            cm_SendChrStop(x->burnHelpers[k]);
            cm_SendChrGotoBuilding(x->burnHelpers[k], n->id, -1, 0, 1, "Brand");
            cm_SendChrAnim(x->burnHelpers[k], "arbeit/schoepfen",
                           util_Random(2) + 1);
            k++;
          }
        }
      }
    }
    if (x->burnState < 3)
      x->burnState++;
    return;
  case 1:
    if ((ev->opts & 2) == 0)
      return;
    b = gm_BuildQuery(1, 1, x->burnBld);
    if (x->burnDuration > 0 && b != 0) {
      D3VECTOR4 p;

      f = 1.0f;
      f6 = gm_FixedWorkMinutesBetween(&ev->clock60, &ai_Time_rec) * 0.16666667f;
      dmg = (int)(f6 + f6);
      if (d3t_RainCur != 0) {
        r = d3t_RainCur->count * 0.002;
        f = (float)(r * 0.7 + 1.0);
      }
      x->burnDuration = (int)(x->burnDuration - dmg * f);
      gm_ChangeBuildingState(b, -dmg);
      if (b->owner == ai_PlayerId && tb_Calls > x->burnVoiceAt + 0x20d) {
        left = b->level - dmg;
        if (left <= 0) {
          snd_QueueVoice(-8, 0, "Brand_Zerstoert", 2, 100);
          x->burnVoiceAt = tb_Calls;
        } else if (left <= 10) {
          snd_QueueVoice(-8, 0, "Brand_Zerstoert", 1, 100);
          x->burnVoiceAt = tb_Calls;
        } else if (left <= 25) {
          snd_QueueVoice(-8, 0, "Brand_Zerstoert", 0, 100);
          x->burnVoiceAt = tb_Calls;
        }
      }
      ev->end = ai_Time_rec;
      ev->clock60 = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 4, 0);
      if (x->burnState < 3)
        ev->stage = 0;
      b = 0;
      n = 0;
      for (k = 0; k < 16; k++) {
        if (x->burnHelpers[k] != -1) {
          if (b == 0) {
            b = gm_BuildQuery(1, 1, x->burnBld);
            n = gm_NearestBuilding(b, 3);
          }
          c = gm_FindChar(x->burnHelpers[k]);
          if (c != 0 && c->scene != 0 && c->scene->group == -1 &&
              CH_ACTIONS(c->scene) == 0) {
            o = d3_FindObject(b->object, 0x100, 0, "dummy_TUER");
            if (o != 0) {
              d3_PointToWorld(o, &o->pos, &p.v);
              if (d3_VecEqual(&c->scene->obj->pos, &p.v, 80.0f) == 0)
                cm_SendChrGotoBuilding(x->burnHelpers[k], b->id, -1, 0, 1,
                                       "Brand");
              else if (n != 0)
                cm_SendChrGotoBuilding(x->burnHelpers[k], n->id, -1, 0, 1,
                                       "Brand");
            }
          }
        }
      }
    }
    if (x->burnDuration <= 0 || b == 0)
      ev->exSlot = cm_SendExSetHE(-1, ev);
    return;
  case -2:
  case -1: {
    char name[0x100];

    b = gm_BuildQuery(1, 1, x->burnBld);
    if ((ev->opts & 2) != 0 && b != 0) {
      for (k = 0; k < 16; k++) {
        if (x->burnHelpers[k] != -1) {
          cm_SendChrStop(x->burnHelpers[k]);
          cm_SendChrGotoBuilding(x->burnHelpers[k], b->id, -1, 0, 0, "Brand");
        }
      }
    }
    for (k = 0; k < 3; k++) {
      sprintf(name, "brand_he_%i_%i", ev->id, k);
      sc = evt_FindByName(name);
      if (sc != 0)
        evt_Stop(sc);
    }
    if (b != 0 && b->object != 0 && b->object->sound != 0)
      d3snd_Free(b->object->sound);
    he_FreeEvent(ev);
    return;
  }
  }
}
/* 0x5652b0, the allocation handler of the storm (WIRBELSTURM) event 0x50: the buildings of kind 6 (gm_BuildQuery (1, 6) / gm_BuildNext) that are no home / type 10 and have a scene object are collected (at most 0x100); stormBlds[1..15] = -1, stormBlds[0] is the target: the event's own building id, else a random pick of the list; the nearby ones within radius +0xf0 (d3_VecEqual on their scene positions) become stormBlds[1..15]; the two words +0x100 / +0x104 = 0; the due clock is now */

void he_AllocStorm(AIJOB *ev) {
  AIBLD *list[0x100];
  AIBLD *b, *c;
  int n, i;
  unsigned short k;

  n = 0;
  k = 1;
  for (b = gm_BuildQuery(1, 6); b != 0; b = gm_BuildNext()) {
    if (gm_IsHomeType(b) == 0 && gm_IsType10(b) == 0 && b->object != 0)
      list[n++ & 0xffff] = b;
  }
  for (i = 1; i < 0x10; i++)
    ev->stormBlds[i] = -1;
  if (ev->stormBlds[0] == -1) {
    c = list[util_Random(n)];
    ev->stormBlds[0] = c->id;
  } else {
    c = gm_BuildQuery(1, 1, ev->stormBlds[0]);
  }
  for (i = 0; i < (n & 0xffff) && k < 0x10; i++) {
    b = list[i];
    if (b != c && d3_VecEqual(&b->object->pos, &c->object->pos,
                              (float)ev->stormRadius) != 0)
      ev->stormBlds[k++] = b->id;
  }
  ev->stormW100 = 0;
  ev->stormW104 = 0;
  ev->end = ai_Time_rec;
}
/* 0x565410, the run handler of the storm event (type 0x50, its alloc handler 0x5652b0): state 0 writes the storm forecast into
   sv_Weather for the three hours after now (clouds 1000, storm 3) and runs again two hours ahead; state 1 damages the stock of
   the 16 buildings the alloc handler collected (gm_ChangeBuildingState, -(random(5) + 5)) once, then frees the record */

void he_RunStormEvent(AIJOB *e) {
  AIBLD *b;
  int i;

  switch (e->stage) {
  case 0:
    for (i = ai_Time_rec.hour + 1; i < ai_Time_rec.hour + 4; i++) {
      sv_Weather.clouds[i] = 1000;
      sv_Weather.storm[i] = 3;
    }
    e->end.hour = ai_Time_rec.hour + 2;
    e->end.min = 0;
    e->stage = e->stage + 1;
    return;
  case 1: {
    int n, dmg;
    AIBLD *b;

    if ((e->opts & 2) != 0 && e->stormDue != 0) {
      for (n = 0; n < 0x10; n++) {
        if (e->stormBlds[n] != -1 &&
            (b = gm_BuildQuery(1, 1, e->stormBlds[n])) != 0) {
          dmg = util_Random(5) + 5;
          gm_ChangeBuildingState(b, -dmg);
        }
      }
      e->stormDue = 0;
    }
    he_FreeEvent(e);
    return;
  }
  case -2:
  case -1:
    he_FreeEvent(e);
    return;
  default:
    return;
  }
}
/* 0x565500, the allocation handler of the healing event 0x6c (he_RunHealing): the character AIJOB.ownerCh is sent into
   its building (the message's from) and that room, the health left is 200, the clocks are now and the next run is
   400 minutes ahead */

void he_AllocHealing(AIJOB *ev) {
  AIJOB *x = ev;
  AICHAR *c;
  AIBLD *b;
  AIOBJ *f;

  f = 0;
  c = gm_FindChar(x->healCharId);
  b = gm_FindBuildingById(ev->from);
  if (x->healRoom != -1)
    f = gm_FindObjectInst(x->healRoom);
  sv_MoveToGroup(b, f, c->id, ev);
  x->healAmount = 200;
  x->healEnd = ai_Time_rec;
  ev->start = ai_Time_rec;
  ev->end = ai_Time_rec;
  ev->clock60 = ai_Time_rec;
  gm_AddTime(&x->healEnd, 0, 400, 0);
}

/* 0x565620, the run handler of the healing event 0x6c (its alloc handler he_AllocHealing): stage 0 heals the character
   AIJOB.ownerCh step by step - the minutes since the last step (AIJOB.clock60) times 0.5 is the step, the health ratio
   times 100.0 plus the step must stay below 100.0 (gm_HealthRatio, gm_AddHealth), else the stage advances; the due clock
   is 10 minutes ahead and the last step time is now. Stage 1 releases the character from the job (sv_MoveToGroup with no
   group) and tells its owner (news 0x1a18, the voice "_NACHRICHTEN_HS_80"), then frees the record; the stages -2 / -1 release
   it and free it too */

void he_RunHealing(AIJOB *ev) {
  AIJOB *x = ev;
  AICHAR *c;
  AIBLD *b;
  int d;
  float step;
  float v;
  char text[0x200];

  switch (ev->stage) {
  case 0:
    c = gm_FindChar(x->healCharId);
    if (c == 0) {
      he_FreeEvent(ev);
      return;
    }
    d = gm_MinutesBetween(&ev->clock60, &ai_Time_rec);
    step = 5.0f * ((float)d * 0.1f);
    v = gm_HealthRatio(c) * 100.0;
    if (x->healAmount > 0 && step + v < 100.0f) {
      gm_AddHealth(c->id, (int)step);
      x->healAmount = (int)((double)x->healAmount - step);
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 10, 0);
    } else {
      ev->stage++;
    }
    ev->clock60 = ai_Time_rec;
    return;
  case 1:
    c = gm_FindChar(x->healCharId);
    b = gm_FindBuildingById(ev->from);
    if (c != 0 && b != 0) {
      sv_MoveToGroup(b, 0, c->id, 0);
      txt_Format(text, TXT_MN_HEILBRUNNEN_EVENT, b, c->id);
      he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, -1, text, 0, 0x5f2,
                             ev->from, -1, 0, "_NACHRICHTEN_HS_80");
    }
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    c = gm_FindChar(x->healCharId);
    if (c != 0)
      sv_MoveToGroup(0, 0, c->id, 0);
    he_FreeEvent(ev);
    return;
  default:
    return;
  }
}
/* 0x565850, the allocation handler of the new-worker event 0x6e (AIJOB.newWorker*): no building bld: the record is freed;
   a building of type kind 2 creates a character (cm_SendCreateCharacter kind 2, 0x16 + random(5), the title of
   group random(12) + 1 rank 1), the others ask for a worker of the type's last job (the last nonzero of jobs[],
   cm_SendMessage3d with the type's rank title2); slot is the message's send slot; the due clock is now */
void he_AllocInitBusiness(AIJOB *ev) {
  AIJOB *w = ev;
  AIBLD *b;
  AIBTYPE *t;
  int i, title;
  int job = 0;

  b = gm_FindBuildingById(w->newWorkerBld);
  if (b == 0) {
    he_FreeEvent(ev);
    return;
  }
  t = &ai_BTypesPtr[b->type];
  if (t->kind != gt_WOHNUNG) {
    for (i = 5; i >= 0; i--) {
      if (t->jobs[i] != 0) {
        job = t->jobs[i];
        break;
      }
    }
    w->newWorkerSlot = cm_SendMessage3d(b, 1, t->title2, job);
  } else {
    title = gm_TitleNumber(util_Random(12) + 1, 1);
    w->newWorkerSlot = cm_SendCreateCharacter(2, -1, -1, util_Random(5) + 0x16,
                                              -1, title, 0, 2);
  }
  ev->end = ai_Time_rec;
}
/* 0x565940, the run handler of the new-worker event 0x6e: when the hire message's slot (0xac) is done, its value (the new worker) and the building (0xb4) are taken; the building's master (0x25, a character index) gets the ownership message 0x38 and the worker the reward (0x4c47e0 with gm_PlayerFactor (0xbb8, ai_OwnPlayer)); with a share (0xbc) the master (kinds 6 / 7 get the news 0x17e6) also gets it and the worker is sent to its place ("InitBetrieb"); the record is always freed, stages -1 / -2 free it */

void he_RunInitBusiness(AIJOB *ev) {
  AIJOB *w = ev;
  AICHAR *r, *own;
  AIBLD *o;
  int st, v[2];
  char text[0x400];

  st = ev->stage;
  if (st < -2)
    return;
  if (st >= 0) {
    if (st != 0)
      return;
    if (cm_GetSlotState(w->newWorkerSlot) == CM_SLOT_PENDING)
      return;
    r = (AICHAR *)cm_GetSlotValue(w->newWorkerSlot);
    o = gm_FindBuildingById(w->newWorkerBld);
    if (r != 0 && o != 0) {
      if (o->masterId != 0xffff)
        cm_SendOwnership(o->id, ai_Chars[o->masterId].netId, r->netId);
      else
        cm_SendOwnership(o->id, r->netId, r->netId);
      cm_SendMoveGoods(r->netId, -1, ai_OwnPlayer,
                       gm_PlayerFactor(0xbb8, ai_OwnPlayer));
      if (w->newWorkerShare != 0) {
        own = &ai_Chars[o->masterId];
        if (own != 0) {
          if (own->kind == AICHAR_PLAYER || own->kind == AICHAR_NETPLAYER) {
            txt_Format(text, TXT_MN_GEBAEUDE_EVENT_VERKAUFT, o, r->id,
                       w->newWorkerShare);
            he_MessageBoxQuickjump(own->netId, -1, text, 0, 0x5ec, o->id, -1, 0,
                                   "_NACHRICHTEN_HS_30");
          }
          cm_SendMoveGoods(own->netId, -1, ai_OwnPlayer, w->newWorkerShare);
        }
        cm_SendOwnership(o->id, r->netId, r->netId);
        if (he_FigureContact(r, &v[0], &v[1]) != 0)
          cm_SendChrGotoBuilding(r->netId, v[0], v[1], 0, 0, "InitBetrieb");
      }
    }
  }
  he_FreeEvent(ev);
}
/* 0x565b00, the allocation handler of the player's death event 0x71 (its run handler he_RunDiePlayer): the player
   (AICHAR, +0xac) must exist (else the error message and free); his health +8 is cleared and the next run is now */

void he_AllocDiePlayer(AIJOB *ev) {
  AICHAR *p;

  p = gm_FindChar(ev->ownerCh);
  if (p == 0) {
    err_Message("he_AllocDiePlayer: player not found!");
    he_FreeEvent(ev);
    return;
  }
  p->health = 0;
  ev->end = ai_Time_rec;
}
/* 0x565b60, the run handler of the player's death event 0x71 (its alloc handler he_AllocDiePlayer): stage 0 stops
   his figure's follow script (0x4284a0 / 0x429e90) and moves him out of his group; stage 1 waits until that script
   is gone; stage 2 clears his health, his building and his scene record, lays the figure down (0x405610, 0x40b2f0
   (obj, 0x36, 1): the animation name "bewegung/zu_boden_sinken" at +0xf0) and runs again an hour later; stage 3
   informs the owner 0x4c4e00 (netId, 1) when the event option 2 is set; then the record is freed */

void he_RunDiePlayer(AIJOB *ev) {
  AICHAR *p, *q;
  CHACTION *a;
  int o;

  switch (ev->stage) {
  case 0:
    p = gm_FindChar(ev->ownerCh);
    if (p != 0) {
      if (p->scene != 0 && (o = p->scene->scriptId) != -1)
        evt_Stop(evt_FindById(o));
      sv_MoveToGroup(0, 0, p->id, 0);
      ev->stage++;
      return;
    }
    break;
  case 1:
    q = gm_FindChar(ev->ownerCh);
    if (q != 0) {
      if (q->scene != 0 && q->scene->scriptId != -1)
        return;
      ev->stage++;
      return;
    }
    break;
  case 2:
    p = gm_FindChar(ev->ownerCh);
    if (p != 0) {
      p->health = 0;
      sv_MoveToGroup(0, 0, p->id, 0);
      p->bld = 0;
      if (p->scene != 0) {
        ch_StopActions(p->scene);
        a = ch_AddAction(p->scene, 0x36, 1);
        strcpy(a->u.name, "bewegung/zu_boden_sinken");
      }
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 1, 0, 0);
      ev->stage++;
      return;
    }
    break;
  case 3:
    q = gm_FindChar(ev->ownerCh);
    if (q != 0 && (ev->opts & 2) != 0)
      cm_SendKillCharacter(q->netId, 1);
    break;
  case -2:
  case -1:
    break;
  default:
    return;
  }
  he_FreeEvent(ev);
}
/* 0x565d10, the allocation handler of the kill-player event 0x72 (AIJOB.kill*, its run handler he_RunKillPlayer): the
   character (+0xac) must exist (else the error message and free); when another event of the type 0x72 already kills
   him this one is freed, else the party +0xb0, its slot +0xb4 and the cm slot +0x84 are -1 and the due clock is the
   start clock */

void he_AllocKillPlayer(AIJOB *ev) {
  AIJOB *x = ev;
  AICHAR *p;
  AIJOB *o;

  p = gm_FindChar(x->killChr);
  if (p == 0) {
    err_Message("he_AllocKillPlayer: player not found!");
    he_FreeEvent(ev);
    return;
  }
  for (o = he_FindEvent(1, 0, HE_KILL_PLAYER); o != 0; o = he_NextEvent()) {
    if (o != ev && o->killChr == x->killChr) {
      he_FreeEvent(ev);
      return;
    }
  }
  x->killSlot = -1;
  ev->end = ev->start;
  x->killParty = -1;
  ev->exSlot = -1;
}
/* 0x565db0, the run handler of the kill-player event 0x72 (AIJOB.kill*; alloc handler he_AllocKillPlayer): stages -1 / -2 and
   a character gone free the record; while the character is in a scene party (partyId, not in stage 6) the next run
   is 5 minutes ahead. Stage 0: no scene character: a posted event (opts 2) goes to stage 3, else freed; its script is
   stopped, the character leaves its group (sv_MoveToGroup), a posted event tells the owner of its building
   (characters of kind 6 / 7) the news 0x42f4, bld = 0. Stage 1 waits for the script to end. Stage 2 lays the scene
   character down (0x36 "bewegung/zu_boden_sinken"), the next run 30 minutes ahead (opts 4: freed at once). Stage 3:
   characters of kind 6 / 7 get a funeral party (G28REC kind 8, flags 0xa0, in 30 minutes, the character its host and
   member: cm_SendNewParty, slot) and stage 6, the others stage 4 in 2 minutes. Stage 4: the successor
   (ai_FindSuccessor; none: stage 5) inherits (gm_InheritEstate) and, for kinds 5 / 6 / 7, a lower b00d is raised
   to the dead one's; the character is killed (cm_SendKillCharacter), the record freed. Stage 5: the player's
   character inherits. Stage 6 polls the party's slot (2: stage 4, else party = its value, stage 7 in two hours).
   Stage 7: a living character frees the record; a party gone: stage 4, else two hours more */
void he_RunKillPlayer(AIJOB *ev) {
  AIJOB *x = ev;
  AICHAR *p, *h;
  AIBLD *q;
  CHACTION *a;
  G28REC m;
  char text[0x400];
  int r;
  int id;

  if (ev->stage == -1) {
    he_FreeEvent(ev);
    return;
  }
  p = gm_FindChar(x->killChr);
  if (p == 0) {
    he_FreeEvent(ev);
    return;
  }
  if (p->partyId != -1 && ev->stage != 6) {
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 5, 0);
    return;
  }
  switch (ev->stage) {
  case 0:
    if (p->scene == 0) {
      if ((ev->opts & 2) == 0) {
        he_FreeEvent(ev);
        return;
      }
      ev->stage = 3;
      return;
    }
    if (p->scene->scriptId != -1)
      evt_Stop(evt_FindById(p->scene->scriptId));
    sv_MoveToGroup(0, 0, p->id, 0);
    if ((ev->opts & 2) != 0 && (q = p->bld) != 0 &&
        (ai_Chars[q->owner].kind == AICHAR_PLAYER || ai_Chars[q->owner].kind == AICHAR_NETPLAYER)) {
      txt_Format(text, TXT_NEV_EMPLOYEE_DIES, p->id, q);
      he_MessageBoxQuickjump(ai_Chars[p->bld->owner].netId, p->bld->id, text, 0,
                             0x60a, p->bld->id, -1, "", "");
    }
    p->bld = 0;
    ev->stage++;
    return;
  case 1:
    if (p->scene != 0 && p->scene->scriptId != -1)
      return;
    ev->stage++;
    return;
  case 2:
    if (p->scene != 0) {
      ch_StopActions(p->scene);
      a = ch_AddAction(p->scene, 0x36, 1);
      if (a != 0)
        strcpy(a->u.name, "bewegung/zu_boden_sinken");
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0x1e, 0);
    ev->stage++;
    if ((ev->opts & 4) != 0)
      he_FreeEvent(ev);
    return;
  case 3:
    if (p->kind != AICHAR_PLAYER && p->kind != AICHAR_NETPLAYER) {
      gm_AddTime(&ev->end, 0, 2, 0);
      ev->stage = 4;
      return;
    }
    memset(&m, 0, sizeof(m));
    m.kind = 8;
    m.flags = 0xa0;
    m.time = ai_Time_rec;
    gm_AddTime(&m.time, 0, 0x1e, 0);
    id = p->netId;
    m.thing = -1;
    m.used = 1;
    m.host = id;
    m.members[0] = id;
    x->killSlot = cm_SendNewParty(&m);
    gm_AddTime(&ev->end, 0, 1, 0);
    ev->stage = 6;
    return;
  case 4:
    h = ai_FindSuccessor(p);
    if (h == 0) {
      ev->stage = 5;
      return;
    }
    gm_InheritEstate(p, h);
    if ((p->kind == AICHAR_PLAYER || p->kind == AICHAR_NETPLAYER || p->kind == AICHAR_COMPUTER) && p->level > h->level) {
      cm_BeginFieldBlock(h, h->netId);
      cm_AddFieldDelta(1, 1, 0xd, &p->level);
      cm_SendFieldDeltas();
    }
    cm_SendKillCharacter(p->netId, gm_MayRemoveChar(p));
    he_FreeEvent(ev);
    return;
  case 5:
    gm_InheritEstate(p, ai_PlayerChar);
    cm_SendKillCharacter(p->netId, gm_MayRemoveChar(p));
    he_FreeEvent(ev);
    return;
  case 6:
    r = cm_GetSlotState(x->killSlot);
    if (r == 0)
      return;
    if (r == 2) {
      ev->end = ai_Time_rec;
      ev->stage = 4;
      return;
    }
    ev->end = ai_Time_rec;
    x->killParty = ((G28REC *)cm_GetSlotValue(x->killSlot))
                       ->id; /* the slot's value: the new party */
    gm_AddTime(&ev->end, 2, 0, 0);
    ev->stage = 7;
    return;
  case 7:
    if (p->health > 0) {
      he_FreeEvent(ev);
      return;
    }
    if (cm_PartyById(x->killParty) == 0) {
      x->killSlot = -1;
      x->killParty = -1;
      ev->end = ai_Time_rec;
      ev->stage = 4;
      return;
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 2, 0, 0);
    return;
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  }
}
/* 0x5662d0, the allocation handler of the night watchman (type 0x73): the start and due clocks are now, the speaker
   +0xac is random(5) - 5 (the voice source of the run's announcements), the first run at the morning hour
   gm_DayStartHours[season] */

void he_AllocNightWatch(AIJOB *ev) {
  AIJOB *x = ev;

  ev->end = ai_Time_rec;
  ev->start = ai_Time_rec;
  x->nightWatchSpeaker = util_Random(5) - 5;
  ev->end.hour = (unsigned short)gm_DayStartHours[gm_ClockSeason(&ai_Time_rec)];
  ev->end.min = 0;
}
/* 0x566370, the run handler of the night watchman event 0x73 (AIJOB.nightWatch*): freed once the year changed since its
   start; the season (gm_ClockSeason) picks the morning hour gm_DayStartHours[] and the evening hour
   gm_DayEndHours[]. Stage 0 waits for the morning hour (hour in [h, h + 1)), then rings the bell
   "_NACHTWAECHTER_GLOCKEN_SFX_SHORT" (ai_GameState) and, with the switch byte 1 and random(10) > 7, the speaker
   announces ("_NACHTWAECHTER_ANKUENDIGUNGEN", the morning time 7 / 8 / autumn 8 / 9, random(10) > 7: a morning
   saying); the next run at the evening hour. Stage 1 the same for the evening hour (19 / 20 / autumn 20 / 21, the
   evening saying); the next run at 22:30. Stage 2 at 22:30 .. 22:49 rings the bell and (switch byte 1, random(10) > 7)
   "_NACHTWAECHTER_NACHTS_ENDE", then frees the record. A stage still waiting sets its due clock to now and adds a
   second to the game clock ai_Time_rec (gm_AddTime on ai_Time_rec, not on the due clock) */
void he_RunNightWatch(AIJOB *ev) {
  AIJOB *x = ev;
  int season;

  if (ai_Time_rec.year != ev->start.year) {
    he_FreeEvent(ev);
    return;
  }
  season = gm_ClockSeason(&ai_Time_rec);
  switch (ev->stage) {
  case 0:
    if (!(ai_Time_rec.hour >= gm_DayStartHours[season] &&
          ai_Time_rec.hour < gm_DayStartHours[season] + 1.0f)) {
      ev->end = ai_Time_rec;
      break;
    }
    if (ai_GameState != 0)
      snd_QueueVoice(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
    if (ai_GameSwitches.byte[1] != 0 && ai_GameState != 0 &&
        util_Random(10) > 7 && ai_GameState != 0) {
      snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_ANKUENDIGUNGEN",
                     -1, 0xfa);
      if (gm_DayStartHours[season] == 7.0f) {
        snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_MORGENS_ZEIT_7",
                       -1, 0xfa);
      } else if (gm_DayStartHours[season] == 8.0f) {
        if (season == 2)
          snd_QueueVoice(x->nightWatchSpeaker, 0,
                         "_NACHTWAECHTER_MORGENS_ZEIT_HERBST", -1, 0xfa);
        else
          snd_QueueVoice(x->nightWatchSpeaker, 0,
                         "_NACHTWAECHTER_MORGENS_ZEIT_8", -1, 0xfa);
      } else if (gm_DayStartHours[season] == 9.0f) {
        snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_MORGENS_ZEIT_9",
                       -1, 0x3e8);
      }
      if (util_Random(10) > 7)
        snd_QueueVoice(x->nightWatchSpeaker, 0,
                       "_NACHTWAECHTER_MORGENS_SPRUECHE", -1, 0x3e8);
    }
    ev->end = ai_Time_rec;
    ev->end.hour = (unsigned short)gm_DayEndHours[season];
    ev->end.min = 0;
    ev->stage++;
    return;
  case 1:
    if (!(ai_Time_rec.hour >= gm_DayEndHours[season] &&
          ai_Time_rec.hour < gm_DayEndHours[season] + 1.0f)) {
      ev->end = ai_Time_rec;
      break;
    }
    if (ai_GameState != 0)
      snd_QueueVoice(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
    if (ai_GameSwitches.byte[1] != 0 && ai_GameState != 0 &&
        util_Random(10) > 7 && ai_GameState != 0) {
      snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_ANKUENDIGUNGEN",
                     -1, 0xfa);
      if (gm_DayEndHours[season] == 19.0f) {
        snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_ABENDS_ZEIT_7",
                       -1, 0xfa);
      } else if (gm_DayEndHours[season] == 20.0f) {
        if (season == 2)
          snd_QueueVoice(x->nightWatchSpeaker, 0,
                         "_NACHTWAECHTER_ABENDS_ZEIT_8_HERBST", -1, 0xfa);
        else
          snd_QueueVoice(x->nightWatchSpeaker, 0,
                         "_NACHTWAECHTER_ABENDS_ZEIT_8", -1, 0xfa);
      } else if (gm_DayEndHours[season] == 21.0f) {
        snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_ABENDS_ZEIT_9",
                       -1, 0xfa);
      }
      if (util_Random(10) > 7)
        snd_QueueVoice(x->nightWatchSpeaker, 0,
                       "_NACHTWAECHTER_ABENDS_SPRUECHE", -1, 0x3e8);
    }
    ev->end = ai_Time_rec;
    ev->end.hour = 0x16;
    ev->end.min = 0x1e;
    ev->stage++;
    return;
  case 2:
    if (ai_Time_rec.hour < 0x16 || ai_Time_rec.min < 0x1e || ai_Time_rec.min >= 0x32) {
      ev->end = ai_Time_rec;
      break;
    }
    if (ai_GameState != 0) {
      snd_QueueVoice(-7, 0, "_NACHTWAECHTER_GLOCKEN_SFX_SHORT", -1, 0xfa);
      if (ai_GameSwitches.byte[1] != 0 && util_Random(10) > 7)
        snd_QueueVoice(x->nightWatchSpeaker, 0, "_NACHTWAECHTER_NACHTS_ENDE",
                       -1, 0xfa);
    }
    he_FreeEvent(ev);
    return;
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  default:
    return;
  }
  gm_AddTime(&ai_Time_rec, 0, 0, 1);
}
/* 0x566830, the run handler of the robbery event 0x75 ("Raubzug", AIJOB.robbery*; alloc handler he_AllocDueInOne), the
   burglary's twin (he_RunBurglary): the gang is AIJOB.ids. Stage 0 sends the gang to the target ("Raubzug"; no
   target: freed), stage 1 waits (4 minutes) until every member with a scene character is at its door; stage 2: a
   patrol that sees it (he_DetectAttack, range 2500) makes the accusation 0x17 (gv_Accuse, the slot kept) and binds
   it (stage 3); else the gang breaks in, each member with a gesture of three (cm_SendChrAnim), stage 5 in 15 minutes.
   Stage 3 waits for the accusation, then the patrol's character executes the proof (stage 4, 10 minutes); stage 4
   waits (6 minutes) while the patrol is still bound, then the gang's player pays the patrol's character a reward
   (gm_PlayerFactor of 550 + a random 0 .. 199; the news 0x19ea / 0x19eb), the patrol's start building counts it
   (field 0x65), every member loses 100 + a random 0 .. 99 health and the gang walks home ("Entdeckt"); freed.
   Stage 5 (no target or player: stage -2) brings the gang home (gm_SkillPoints 2 each) and accuses the owner's
   building; an unprotected target (he_NoProtectionEvent) loses 0.35 of its worth (gm_BuildingValues) to the
   player and, with a home store (0x116), each goods of the target's stall (0x2a), by half a chance, n * 0.1 of its
   amount (at least 1, n the gang's size) sold into the store and counted at its price (no store: the loot is lost);
   the player gets the loot list (0x1a85), the owner 0x1a86; a failed robbery tells the player 0x19e7 and the owner
   0x19e9; freed. Stages -2 / -1 send the gang home ("Raubzug") and free the record */
void he_RunRobbery(AIJOB *ev) {
  AIJOB *x = ev;
  AIBLD *b, *g, *gb;
  AICHAR *c, *owner, *master, *guard;
  AIOBJ *room = 0, *stall, *store = 0, *it;
  int n = 0;
  AIJOB *w;
  AIJOB *patrol;
  AIFIN *fin;
  CRIME *cr;

  char names[3][64] = {"gestik/mit_faust_droh", "gestikg/herranwinken",
                       "spezial/meckern"};
  char text[0x200];
  char line[0x100];
  int k, ok, amt, id;

  switch (ev->stage) {
  case 0:
    b = gm_BuildQuery(1, 1, x->robberyTarget);
    if (b == 0)
      break;
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        sv_MoveToGroup(b, 0, c->id, ev);
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], b->id, -1, 0, 1, "Raubzug");
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 4, 0);
    ev->stage = 1;
    return;
  case 1:
    id = x->robberyTarget;
    b = gm_BuildQuery(1, 1, id);
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0 &&
          c->scene != 0 && sv_IsAtDoor(c, b) == 0) {
        ev->end = ai_Time_rec;
        gm_AddTime(&ev->end, 0, 4, 0);
        return;
      }
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0, 1);
    ev->stage = 2;
    return;
  case 2:
    b = gm_BuildQuery(1, 1, x->robberyTarget);
    if (b != 0) {
      HEDETECT d;

      owner = &ai_Chars[b->owner];
      d.bld = b;
      d.range = 2500.0f;
      d.ev = ev;
      d.found = 0;
      if (he_DetectAttack((intptr_t)&d) != 0) {
        patrol = d.found;
        x->robberySlot =
            gv_Accuse(0x17, 1, ai_Chars[ev->chr].netId, owner->netId, b->id);
        x->robberyWatch = patrol->id;
        x->robberyGuardBld = patrol->patrolStart;
        ev->stage = 3;
        ev->end = ai_Time_rec;
        return;
      }
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        sv_MoveToGroup(b, 0, c->id, ev);
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], b->id, -1, 0, 0, "Raubzug");
        cm_SendChrAnim(ev->ids[k], names[util_Random(3)], 1);
      }
    }
    ev->stage = 5;
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 0, 0xf, 0);
    return;
  case 3:
    if (x->robberySlot != -1 && cm_GetSlotState(x->robberySlot) == CM_SLOT_PENDING)
      return;
    b = gm_BuildQuery(1, 1, x->robberyTarget);
    w = he_FindEvent(1, 1, x->robberyWatch);
    if (b == 0 || w == 0 || w->patrolWait != ev->id || x->robberySlot == -1) {
      ev->stage = -1;
      return;
    }
    guard = gm_FindChar(x->robberyWatch);
    cr = (CRIME *)cm_GetSlotValue(x->robberySlot);
    if (guard != 0 && cr != 0)
      cm_SendProofExecuted(cr->id, guard->netId);
    ev->stage = 4;
    gm_AddTime(&ev->end, 0, 10, 0);
    return;
  case 4:
    w = he_FindEvent(1, 1, x->robberyWatch);
    if (w == 0) {
      ev->stage = -1;
      return;
    }
    if (w->patrolWait == ev->id) {
      gm_AddTime(&ev->end, 0, 6, 0);
      return;
    }
    b = gm_BuildQuery(1, 1, x->robberyTarget);
    if (b != 0) {
      int reward;

      master = gm_FindChar(ai_Chars[ev->chr].netId);
      guard = &ai_Chars[w->chr];
      if (guard != 0 && master != 0) {
        reward = gm_PlayerFactor(util_Random(200) + 0x226, ai_OwnPlayer);
        txt_Format(text, TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT, b, reward,
                   guard->id);
        he_ShowNews(master->netId, master->netId, text, 1, 0x5f0,
                    "_NACHRICHTEN_HS_76");
        txt_Format(text, TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_ENTDECKT_STADTWACHE,
                   b, reward);
        he_ShowNews(guard->netId, guard->netId, text, 1, 0x5f0,
                    "_NACHRICHTEN_HS_77");
        cm_SendMoveGoodsUnchecked(guard->netId, master->netId, ai_OwnPlayer,
                                  reward);
      }
      gb = gm_BuildQuery(1, 1, x->robberyGuardBld);
      if (gb != 0) {
        cm_BeginFieldBlock(gb, gb->id);
        cm_AddFieldValues(4, 1, 0x65, &reward); /* 0x65: AIBLD.earnings */
        cm_SendFieldDeltas();
      }
    }
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0)
        gm_AddHealth(c->id, -100 - util_Random(100));
    }
    g = gm_BuildQuery(1, 1, x->robberyHome);
    if (g == 0)
      break;
    room = gm_GetGebaeudeHauptraum(g);
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1) {
        cm_SendChrStop(ev->ids[k]);
        cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                               "Entdeckt");
      }
    }
    break;
  case 5:
    b = gm_BuildQuery(1, 1, x->robberyTarget);
    master = gm_FindChar(ai_Chars[ev->chr].netId);
    if (b == 0 || master == 0) {
      ev->stage = -2;
      return;
    }
    owner = &ai_Chars[b->owner];
    g = gm_BuildQuery(1, 1, x->robberyHome);
    if (g != 0) {
      room = gm_GetGebaeudeHauptraum(g);
      store = gm_Query(g->objList, 2, 6, 0, ob_LAGERFLAECHE_ALLGEMEIN);
      for (k = 0; k < 8; k++) {
        if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
          cm_SendChrStop(ev->ids[k]);
          cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                 "Raubzug");
          n++;
          gm_SkillPoints(c, 2);
          sv_MoveToGroup(g, 0, c->id, 0);
        }
      }
      ok = 1;
      gv_Accuse(0x17, ok, ai_Chars[ev->chr].netId, owner->netId, b->id);
    } else {
      ok = 0;
    }
    if (he_NoProtectionEvent(b) != 0 && ok) {
      char loot[0x400];
      int vals[2];
      int money;

      strcpy(loot, "");
      memset(loot + 1, 0, sizeof(loot) - 1);
      b = gm_BuildQuery(1, 1, x->robberyTarget);
      stall = gm_Query(b->objList, 2, 6, 0, ob_LAGERFLAECHE);
      gm_BuildingValues(b, vals);
      money = (int)(vals[0] * 0.35);
      txt_Format(line, (intptr_t)"$Z%T$A", money);
      strcat(loot, line);
      cm_SendMoveGoods(master->netId, owner->netId, ai_OwnPlayer, money);
      cm_BeginFieldBlock(g, g->id);
      cm_AddFieldValues(4, 1, 0x69, &money); /* 0x69: AIBLD.daySum */
      cm_SendFieldDeltas();
      if (stall != 0) {
        if (store != 0) {
          for (it = gm_Query(stall->list, 1, 5); it != 0; it = gm_QueryNext()) {
            if (util_Random(100) > 0x32) {
              amt = gm_ListAmount(stall, it);
              amt = (int)(amt * (n * 0.1));
              if (amt < 1)
                amt = 1;
              sprintf(line, "%i %s$A", amt,
                      txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * it->id]);
              strcat(loot, line);
              cm_SendExSellObject(store->objId, stall->objId, it->id, amt,
                                  ai_OwnPlayer, 0);
              money = (int)(gm_GoodsPrice(it->id, ai_OwnPlayer) * amt + money);
            }
          }
        } else {
          strcpy(loot, "Leider besitzt Ihr keinen Lagerraum und m\xfc\xdft "
                       "einiges Diebsgut zur\xfc"
                       "cklassen!");
        }
      }
      fin = gm_PlayerRecord(master);
      if (fin != 0)
        fin->burglaryTakings += money;
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_RAEUBER_RAUBZUG_EVENT_GELUNGEN, owner->id, b);
        strcat(text, loot);
        he_MessageBoxQuickjump(master->netId, master->netId, text, 1, 0x5f0,
                               b->id, -1, 0, "");
      }
      if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
        txt_Format(text, TXT_MN_RAEUBER_RAUBZUG_EVENT_OPFERVERSUCH_GELUNGEN, b,
                   money);
        he_MessageBoxQuickjump(owner->netId, owner->netId, text, 0, 0x5f0,
                               b->id, -1, 0, "");
      }
    } else {
      b = gm_BuildQuery(1, 1, x->robberyTarget);
      if (b == 0)
        break;
      if (master->kind == AICHAR_PLAYER || master->kind == AICHAR_NETPLAYER) {
        txt_Format(text,
                   TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_SPIELERVERSUCH_MISSLUNGEN,
                   owner->id, b, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_DIEB);
        he_MessageBoxQuickjump(master->netId, master->netId, text, 1, 0x5f0,
                               b->id, -1, 0, "");
      }
      if (owner->kind == AICHAR_PLAYER || owner->kind == AICHAR_NETPLAYER) {
        txt_Format(
            text, TXT_MN_DIEBESGILDE_EINBRUCH_EVENT_OPFERVERSUCH_MISSLUNGEN, b);
        he_MessageBoxQuickjump(owner->netId, owner->netId, text, 1, 0x5f0,
                               b->id, -1, 0, 0);
      }
    }
    break;
  case -2:
  case -1:
    g = gm_BuildQuery(1, 1, x->robberyHome);
    if (g != 0)
      room = gm_GetGebaeudeHauptraum(g);
    for (k = 0; k < 8; k++) {
      if (ev->ids[k] != -1 && (c = gm_FindChar(ev->ids[k])) != 0) {
        cm_SendChrStop(ev->ids[k]);
        if (g != 0 && room != 0)
          cm_SendChrGotoBuilding(ev->ids[k], g->id, room->objId, 0, 0,
                                 "Raubzug");
        else
          cm_SendChrGotoBuilding(ev->ids[k], -1, -1, 0, 0, "Raubzug");
        sv_MoveToGroup(0, 0, c->id, 0);
      }
    }
    break;
  default:
    return;
  }
  he_FreeEvent(ev);
}
/* 0x567620, the allocation handler of the title-period event 0x7c (he_RunTitleDue): the due clock is now plus
   20 minutes */

void he_AllocTitleDue(AIJOB *ev) {
  ev->end = ai_Time_rec;
  gm_AddTime(&ev->end, 0, 0x14, 0);
}

float gm_TitlePeriodServed(int n, struct AITIME *out);

/* 0x567660, the run handler of the title-period event 0x7c (alloc handler he_AllocTitleDue): stages -1 / -2 free the record;
   stage 0: a character already told (flags1c8 bit 31) is asked again in 4 hours; one whose title period is not
   served yet (gm_TitlePeriodServed below 1.0) in 20 minutes; else he gets the message 0x25 (flags 9, arg[0] his
   netId, arg[2] 2: cm_SendLongMessage), the bit 31 is set and the next run is 4 hours ahead */
void he_RunTitleDue(AIJOB *ev) {
  AIMSG m;
  AITIME due;

  switch (ev->stage) {
  case 0:
    if ((ai_Chars[ev->chr].flags1c8 & 0x80000000) != 0) {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 4, 0, 0);
      return;
    }
    if (gm_TitlePeriodServed(ev->chr, &due) >= 1.0) {
      memset(&m, 0, sizeof(m));
      m.type = HE_MEISTER_PRUEFUNG_MSG;
      m.fromId = -1;
      m.flags = 9;
      m.arg[2] = 2;
      m.arg[0] = m.to = ai_Chars[ev->chr].netId;
      cm_SendLongMessage(&m);
      ai_Chars[ev->chr].flags1c8 |= 0x80000000;
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 4, 0, 0);
    } else {
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, 0, 0x14, 0);
    }
    return;
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  }
}
/* 0x567810, "he_OpenHelpEvents": reads the tutorial hint script "<game path>\tutorial\<name>.ini" into he_Hints_arr
   (cleared first): per line not containing "//" the ':' separated fields are the text label (txt_FindKey; an unknown
   label: the message "he_OpenHelpEvents(): invalid textlabel:%s", built and not shown), the due day, hour and minute;
   the reading stops at the end of the file or past the table's end; an unopenable file gives the message box
   "he_OpenHelpEvents(): Could not open help-definition!" */
void he_OpenHelpEvents(char *name) {
  char sep[2] = ":";
  char path[260];
  char label[0x100], line[0x100], msg[0x400];
  int n;
  FILE *f;
  char *t;
  int k, i;

  sprintf(path, "%s\\tutorial\\%s.ini", main_GamePath, name);
  for (i = 0; i < 0x200; i++)
    ((int *)he_Hints_arr)[i] = 0;
  f = fopen(path, "rt");
  if (f == 0) {
    MessageBoxA(0, "he_OpenHelpEvents(): Could not open help-definition!",
                "Error", MB_ICONEXCLAMATION);
    return;
  }
  n = 0;
  for (;;) {
    memset(line, 0, sizeof(line));
    fgets(line, 0x100, f);
    if (strstr(line, "//") == 0) {
      k = 0;
      for (t = strtok(line, sep); t != 0; t = strtok(0, sep)) {
        if (k == 0) {
          strcpy(label, t);
          he_Hints_arr[n].text = txt_FindKey(label);
          if (he_Hints_arr[n].text == -1)
            sprintf(msg, "he_OpenHelpEvents(): invalid textlabel:%s", label);
        } else if (k == 1) {
          he_Hints_arr[n].year = atoi(t);
        } else if (k == 2) {
          he_Hints_arr[n].hourW = atoi(t);
        } else if (k == 3) {
          he_Hints_arr[n].min = atoi(t);
        }
        k++;
      }
      n++;
      if (n > 128)
        return;
    }
    if (feof(f)) {
      fclose(f);
      return;
    }
  }
}
/* 0x5679b0, the allocation handler of the tutorial hint event 0x83 (he_RunHint): the hint script is picked by the
   job id (+0x164) of the local player (gm_TitleGroup: 1 / 2 / 3 "help_events_hw", 5 / 6 "help_events_alpa",
   7 "help_events_kirche", 4 "help_events_wirt", 0xb "help_events_dieb") and read by he_OpenHelpEvents; the due
   clock is the first hint entry's */

void he_AllocHint(AIJOB *ev) {
  int k;

  k = gm_TitleGroup(ai_Chars[ai_PlayerId].jobId);
  if (k == 1 || k == 2 || k == 3)
    he_OpenHelpEvents("help_events_hw");
  else if (k == 5 || k == 6)
    he_OpenHelpEvents("help_events_alpa");
  else if (k == 7)
    he_OpenHelpEvents("help_events_kirche");
  else if (k == 4)
    he_OpenHelpEvents("help_events_wirt");
  else if (k == 0xb)
    he_OpenHelpEvents("help_events_dieb");
  ev->end = ai_Time_rec;
  ev->end.year = he_Hints_arr[0].year;
  ev->end.hour = he_Hints_arr[0].hour;
  ev->end.min = he_Hints_arr[0].min;
}
/* 0x567a80, the run handler of the tutorial hint event 0x83: state 0 shows the he_Hints_arr entry of the event's index (its text id through he_ShowNews to the local player, when the hint option ai_GamePanel.byte[1] is on), steps to the next entry and sets the next run to that entry's due clock; an empty entry ends (state 1); stages -1 / -2 free the record */

void he_RunHint(AIJOB *ev) {
  AIJOB *h = ev;
  int st, v;

  st = ev->stage;
  if (st < -2)
    return;
  if (st >= 0) {
    if (st != 0)
      return;
    v = he_Hints_arr[h->hintEntry].text;
    if (v != 0 && v != -1 && ai_GamePanel.byte[1] != 0)
      he_ShowNews(ai_Chars[ai_PlayerId].netId, -1, txt_Ptrs[v], 0x40, 0x5f9, 0);
    h->hintEntry++;
    if (he_Hints_arr[h->hintEntry].text == 0) {
      ev->stage = 1;
      return;
    }
    ev->end = ai_Time_rec;
    ev->end.year = he_Hints_arr[h->hintEntry].year;
    ev->end.hour = he_Hints_arr[h->hintEntry].hour;
    ev->end.min = he_Hints_arr[h->hintEntry].min;
    return;
  }
  he_FreeEvent(ev);
}
/* 0x567b80, the allocation handler of the tips event 0x84 (he_RunTip): the first run is today, 4 days later when a
   tutorial hint event 0x83 exists; at 8:00; gm_Shuffled fills the tip order table he_TipOrder_gzu2 */

void he_AllocTip(AIJOB *ev) {
  ev->end = ai_Time_rec;
  if (he_FindEvent(1, 0, HE_TUTORIAL_HINWEIS) != 0)
    ev->end.year = ai_Time_rec.year + 4;
  else
    ev->end.year = ai_Time_rec.year;
  ev->end.hour = 8;
  ev->end.min = 0;
  gm_Shuffled(0x1a, he_TipOrder_gzu2);
}
/* 0x567c00, the run handler of the tips event 0x84: state 0 shows the next of the 27 tip texts (TXT_HINTS_D[he_TipOrder_gzu2[entry]]) to the local player while the tips option ai_GamePanel.byte[3] is on, steps the entry and sets the next run to random(4) + 8 units; with the tips off it runs again in 1 unit; stages -1 / -2 free the record */

void he_RunTip(AIJOB *ev) {
  AIJOB *t = ev;
  int st;

  st = ev->stage;
  if (st < -2)
    return;
  if (st >= 0) {
    if (st != 0)
      return;
    if (ai_GamePanel.byte[3] != 0) {
      he_ShowNews(ai_Chars[ai_PlayerId].netId, -1,
                  txt_Ptrs[TXT_HINTS_D + he_TipOrder_gzu2[t->tipEntry]], 0, 0x5f9,
                  0);
      t->tipEntry++;
      if (t->tipEntry > 0x1a)
        ev->stage = 1;
      ev->end = ai_Time_rec;
      gm_AddTime(&ev->end, util_Random(4) + 8, 0, 0);
      return;
    }
    ev->end = ai_Time_rec;
    gm_AddTime(&ev->end, 1, 0, 0);
    return;
  }
  he_FreeEvent(ev);
}
/* 0x567d20, the allocation handler of the tutorial building tour event 0x85 (he_RunTutorialBuildingTour): the due
   clock is today at 7:00 */

void he_AllocTutorialBuildingTour(AIJOB *ev) {
  ev->end = ai_Time_rec;
  ev->end.hour = 7;
  ev->end.min = 0;
}
/* 0x567d60, the run handler of the tutorial event 0x85 (only while cm_TutorialActive, else stage -1 frees it):
   stage 0 (in a running game, ai_GameState) sets the character's kind byte to 5; stage 1 before 22:00 collects
   the character's buildings (gm_BuildQuery(1, 4, chr), at most 0x40) plus the market building, picks one at
   random and shows it in the panel (sv_SelectPanelObject; in 3 of 4 cases, unless it is the market, at its main
   object or main room), the next run random(2) hours and random(0x3c) minutes from now; from 22:00 the next
   stage; stage 2 sets the kind byte to 6 and frees the event */
void he_RunTutorialBuildingTour(AIJOB *ev) {
  int n;
  AIBLD *pick;
  AIBLD *b;
  AIOBJ *o;
  AIBLD *list
      [0x40]; /* the market goes in after at most 0x40 buildings: one past the end, as in the original's frame */

  n = 0;
  if (cm_TutorialActive == 0)
    ev->stage = -1;
  switch (ev->stage) {
  case 0:
    if (ai_GameState == 0)
      return;
    ai_Chars[ev->chr].kind = 5;
    ev->stage++;
    return;
  case 1:
    if (ai_Time_rec.hour >= 22) {
      ev->stage++;
      return;
    }
    for (b = gm_BuildQuery(1, 4, ev->chr); b != 0 && n < 0x40;
         b = gm_BuildNext())
      list[n++] = b;
    list[n++] = ai_MarketBuilding;
    if (n != 0) {
      pick = list[util_Random(n)];
      if (util_Random(4) != 0 && pick != ai_MarketBuilding) {
        o = gm_BuildingMainObject(pick);
        if (o == 0)
          o = gm_GetGebaeudeHauptraum(pick);
        if (o != 0)
          sv_SelectPanelObject(pick, o->objId, "");
        else
          sv_SelectPanelObject(pick, -1, "");
      } else {
        sv_SelectPanelObject(pick, -1, "");
      }
    }
    ev->end = ai_Time_rec;
    ev->end.hour += util_Random(2);
    ev->end.min = util_Random(0x3c);
    return;
  case 2:
    ai_Chars[ev->chr].kind = 6;
    /* fall through */
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  default:
    return;
  }
}
/* 0x567f00, the allocation handler of the guard patrol event 0xa6 (he_RunPatrolEvent): its first run is today
   at 6:00 (end = ai_Time_rec, then hour 6 and min 0) and its sound slot exSlot -1 */

void he_AllocPatrolEvent(AIJOB *ev) {
  ev->end = ai_Time_rec;
  ev->exSlot = -1;
  ev->end.hour = 6;
  ev->end.min = 0;
}

/* 0x567f50, one step of a guard cart c on the patrol event 0xa6 ev (he_RunPatrolEvent), unless the cart runs a job:
   below a fill of 40 + random(32) percent the cart is refilled (the message 0x10 to its owner, gm_ObjectBuildingOwner,
   for 100 - fill, due in 10 seconds; the owner pays 100 - fill times 0.008 of the cart's price, cm_SendMoveGoods);
   else at the building of its route's current point: at the route's start it first waits the steps its level allows
   (12, 8, 4, 2, 0); once at that building's door (and the building is no town market, or the cart belongs to the
   patrol building) it moves on to the next point of the route (wrapping to 0; the field send's cm slot goes to
   ev->exSlot), else, in a building, it sends the message 0xf (the cart, the building it is in, the point's building) */
void he_PatrolStep(AIJOB *ev, AIOBJ *c) {
  AICHAR *owner;
  RTPOINT *p;
  AIBLD *at;
  int n; /* the goods to refill, then the next route point */
  int count;
  int waits[5];
  float price;

  if (c->job24 != 0)
    return;
  owner = gm_ObjectBuildingOwner(c);
  if (c->fill < util_Random(0x20) + 0x28) {
    AIMSG m;
    memset(&m, 0, sizeof(m));
    m.fromId = m.to = owner->netId;
    m.type = HE_REPARATUR;
    m.flags = 1;
    m.time = ai_Time_rec;
    gm_AddTime(&m.time, 0, 0, 10);
    m.car = c->objId;
    m.dst[0] = 5;
    m.u.s.cost = 0;
    m.n = 100 - c->fill;
    price = gm_ItemPrice(c->id, 100) * 0.008f;
    n = 100 - c->fill;
    cm_SendMoveGoods(-1, owner->netId, ai_OwnPlayer, (int)(n * price));
    cm_SendLongMessage(&m);
    return;
  }
  p = rt_PointAt(c->route, c->routeIdx);
  if (p == 0 || (at = gm_FindBuildingById(p->buildingId)) == 0)
    return;
  if (c->routeIdx == 0) {
    waits[0] = 12;
    waits[1] = 8;
    waits[2] = 4;
    waits[3] = 2;
    waits[4] = 0;
    if (++c->patrolWait < waits[c->patrolLevel])
      return;
    c->patrolWait = 0;
  }
  if (sv_IsCartAtDoor(c, at) != 0 &&
      (gm_IsType10(at) == 0 || c->ownerId == he_PatrolBuilding->id)) {
    count = rt_PointCount(c->route);
    n = c->routeIdx + 1;
    if (n >= count)
      n = 0;
    cm_BeginFieldBlock(c, c->objId);
    cm_AddFieldValue(4, 1, (char *)&c->routeIdx - cm_FieldObject, &n);
    ev->exSlot = cm_SendFieldValues();
    return;
  }
  {
    /* @original: m's scope opens before bld is fetched: bld (from a call inside the scope) may alias m, at and owner
       (fetched before it) may not, so bld->id follows the fill's stores and at->id is loaded ahead of m.n */
    AIBLD *bld;
    AIMSG m;

    bld = gm_ObjectBuilding(c);
    if (bld == 0)
      return;
    memset(&m, 0, sizeof(m));
    m.type = HE_TRANSPORT;
    m.fromId = -1;
    m.to = owner->netId;
    m.flags = 2;
    m.time = ai_Time_rec;
    m.car = c->objId;
    m.n = bld->id;
    m.ch = at->id;
    m.flag9e = 1;
    cm_SendLongMessage(&m);
  }
}
/* unlinked, removed by /OPT:REF: the first user of 1850.0f (he's last literal, before he_b's data; its first
   surviving user is he_SecretRoomCatchSpy): how far the character a stands beyond 1850 from the object o (< 0:
   near). The body is ours; its size class (raw 32, 2 relocations) belongs to the /OPT:ICF survivor fit (notes/vc6-data.md, s19) */
float he_CharsNear(AICHAR *a, D3OBJECT *o) {
  return cm_CharObjDistXZ(a, o) - 1850.0f;
}
/* 0x568220, the run handler of the guard patrol event 0xa6 (only while the game state byte ai_GameState is set; waits for
   the sound handle exSlot): state 0 looks up the patrol building (kind 0x44) and calls he_PatrolStep for every guard group
   cart (gm_Query (0, 2, 7, 4, 0x1d)) that has a route, is not flagged and has a pause counter; it runs again 15 minutes
   later; the negative states free the record */

void he_RunPatrolEvent(AIJOB *e) {
  AIOBJ *g;
  int st;

  if (ai_GameState == 0)
    return;
  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
    return;
  st = e->stage;
  e->exSlot = -1;
  if (st < -2)
    return;
  if (st >= 0) {
    if (st != 0)
      return;
    he_PatrolBuilding = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
    for (g = gm_Query(0, 2, 7, 4, 0x1d); g != 0; g = gm_QueryNext()) {
      if (g->route != 0 && (g->flags20 & 1) == 0 && (g->flags13 & 0x20) == 0 &&
          g->patrolOn != 0)
        he_PatrolStep(e, g);
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0xf, 0);
    return;
  }
  he_FreeEvent(e);
}
/* 0x568310, registers the event types 0x02 .. 0xa6 (second part, after 0x553060): he_SetEventHandlers (type, alloc, run) for each (a non-zero result = out of table space: return 1), the type texts 0x52b350 (type, name, 0, menu id, icon) for the types with an entry in the event list, and the tip table 0x505ca0 (0x1a, 0x6fa1e0); returns 0 */
int he_RegisterEventTypes02(void) {
  if (he_SetEventHandlers(HE_UPGRADE_DUMMY, he_AllocObjectUpgrade, he_RunObjectUpgrade) != 0)
    return 1;
  if (he_SetEventHandlers(HE_ARBEITER_EINSTELLEN, he_AllocHire, he_RunHireWorker) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MEISTER_EINSTELLEN, he_AllocHire, he_RunHireMaster) != 0)
    return 1;
  if (he_SetEventHandlers(HE_TRANSPORT, he_AllocTransport, he_RunTransport) != 0)
    return 1;
  if (he_SetEventHandlers(HE_REPARATUR, he_AllocCartRepair, he_RunCartRepair) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MESSAGEBOX, he_AllocMessageBox, he_RunMessageBox) != 0)
    return 1;
  if (he_SetEventHandlers(HE_LAGERSLOTS_BAUEN, he_AllocSlotOrderStore, he_RunSlotOrder) != 0)
    return 1;
  if (he_SetEventHandlers(HE_LAGER_ERWEITERN, he_AllocSlotOrderStore, he_RunStoreExtension) !=
      0)
    return 1;
  if (he_SetEventHandlers(HE_KRAEUTER_SAMMELN, he_AllocHerbGathering, he_RunHerbGathering) != 0)
    return 1;
  sv_RegisterActivity(20, 0, 1, 1280, 174);
  if (he_SetEventHandlers(HE_GETIER_FANGEN, he_AllocAnimalHunt, he_RunAnimalHunt) != 0)
    return 1;
  sv_RegisterActivity(21, "Getier", 1, 1280, 174);
  if (he_SetEventHandlers(HE_SPIELER_TRAINIEREN, he_AllocStudy, he_RunStudy) != 0)
    return 1;
  sv_RegisterActivity(22, "Trainieren", 0, 1289, -1);
  if (he_SetEventHandlers(HE_GEHEIM_TREFFEN, he_AllocSecretMeeting, he_RunSecretMeeting) != 0)
    return 1;
  if (he_SetEventHandlers(HE_SABOTAGE, he_AllocSabotage, he_RunSabotage) != 0)
    return 1;
  if (he_SetEventHandlers(HE_SPIONAGE, he_AllocSpying, he_RunSpying) != 0)
    return 1;
  if (he_SetEventHandlers(HE_PRUEGEL, he_AllocBrawl, he_RunBrawl) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_VERKAUFEN, he_AllocTheft, he_RunTheft) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_RENOVIEREN, he_AllocRepair, he_RunRepair) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_UPGRADEN, he_AllocUpgrade, he_RunUpgrade) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_ABREISSEN, he_AllocDemolish, he_RunDemolish) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_KAUFANGEBOT, he_AllocBuyBuilding, he_RunBuyBuilding) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GEB_RAUM_UPGRADEN, he_AllocRoomUpgrade, he_RunRoomUpgrade) != 0)
    return 1;
  if (he_SetEventHandlers(HE_KREDIT, he_AllocKredit, he_RunKredit) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MEISTER_PRUEFUNG, he_AllocDueIsStart, he_RunMasterExam) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MEISTER_PRUEFUNG_MSG, he_RunDueNow, he_RunMasterExamNotice) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MEISTER_BESTANDEN, he_AllocMasterExamPass, he_RunMasterExamPassed) !=
      0)
    return 1;
  if (he_SetEventHandlers(HE_GELDBOTE, he_AllocMoneyMessenger, he_RunMoneyMessenger) != 0)
    return 1;
  if (he_SetEventHandlers(HE_ERNTEN, he_AllocHarvest, he_RunHarvest) != 0)
    return 1;
  sv_RegisterActivity(40, 0, 1, 1279, 188);
  if (he_SetEventHandlers(HE_ENTLASSEN, he_AllocDueInOne, he_RunDismissal) != 0)
    return 1;
  if (he_SetEventHandlers(HE_BEFOERDERN, he_AllocPromotion, he_RunPromotion) != 0)
    return 1;
  if (he_SetEventHandlers(HE_PERSONAL_KUENDIGEN, he_AllocWorkerQuits, he_RunWorkerQuits) != 0)
    return 1;
  if (he_SetEventHandlers(HE_PERSONAL_STEHLEN, he_AllocDueIsStart, he_RunWorkerTheft) != 0)
    return 1;
  if (he_SetEventHandlers(HE_GELAGE, he_AllocCarousal, he_RunCarousal) != 0)
    return 1;
  if (he_SetEventHandlers(HE_KERKER_MEISTER_BESTECHEN, he_AllocBribeOrRansom, he_RunBribeJailer) != 0)
    return 1;
  if (he_SetEventHandlers(HE_SIM_PERSONAL, he_AllocRoutine, he_RunRoutine) != 0)
    return 1;
  if (he_SetEventHandlers(HE_MARKT_SUPERVISOR, he_AllocMarket, he_RunMarketSupervisor) != 0)
    return 1;
  if (he_SetEventHandlers(HE_ENTFUEHREN, he_AllocKidnap, he_RunKidnap) != 0)
    return 1;
  sv_RegisterActivity(60, 0, 0, 1284, -1);
  if (he_SetEventHandlers(HE_SPIELER_ENTFUEHRT, he_AllocRansom, he_RunRansom) != 0)
    return 1;
  if (he_SetEventHandlers(HE_LOESEGELD, he_AllocBribeOrRansom, he_RunRansomDemand) != 0)
    return 1;
  if (he_SetEventHandlers(HE_EINBRUCH, he_AllocBurglary, he_RunBurglary) != 0)
    return 1;
  sv_RegisterActivity(63, 0, 0, 1290, -1);
  if (he_SetEventHandlers(HE_GEB_SPIONAGE, he_AllocDueInOne, he_RunBuildingSpying) != 0)
    return 1;
  sv_RegisterActivity(64, 0, 0, 1283, -1);
  if (he_SetEventHandlers(HE_UEBERFALL, he_AllocAmbush, he_RunAmbush) != 0)
    return 1;
  sv_RegisterActivity(72, 0, 0, 1282, -1);
  if (he_SetEventHandlers(HE_ANGRIFF, he_AllocDueInOne, he_RunAttack) != 0)
    return 1;
  sv_RegisterActivity(73, 0, 0, 1290, -1);
  if (he_SetEventHandlers(HE_EVT_GROSS_BRAND, he_AllocFire, he_RunFire) != 0)
    return 1;
  if (he_SetEventHandlers(HE_EVT_BRAND, he_AllocBurn, he_RunBurn) != 0)
    return 1;
  if (he_SetEventHandlers(HE_EVT_WIRBELSTURM, he_AllocStorm, he_RunStormEvent) != 0)
    return 1;
  if (he_SetEventHandlers(HE_HEILEN, he_AllocHealing, he_RunHealing) != 0)
    return 1;
  sv_RegisterActivity(108, "Heilen", 0, 1285, -1);
  if (he_SetEventHandlers(HE_INIT_BETRIEB, he_AllocInitBusiness, he_RunInitBusiness) != 0)
    return 1;
  if (he_SetEventHandlers(HE_DIE_PLAYER, he_AllocDiePlayer, he_RunDiePlayer) != 0)
    return 1;
  if (he_SetEventHandlers(HE_KILL_PLAYER, he_AllocKillPlayer, he_RunKillPlayer) != 0)
    return 1;
  if (he_SetEventHandlers(HE_NACHTWAECHTER, he_AllocNightWatch, he_RunNightWatch) != 0)
    return 1;
  if (he_SetEventHandlers(HE_RAUBZUG, he_AllocDueInOne, he_RunRobbery) != 0)
    return 1;
  sv_RegisterActivity(117, 0, 0, 1282, -1);
  if (he_SetEventHandlers(HE_TITEL_FRIST, he_AllocTitleDue, he_RunTitleDue) != 0)
    return 1;
  if (he_SetEventHandlers(HE_TUTORIAL_HINWEIS, he_AllocHint, he_RunHint) != 0)
    return 1;
  if (he_SetEventHandlers(HE_TIPP, he_AllocTip, he_RunTip) != 0)
    return 1;
  if (he_SetEventHandlers(HE_TUTORIAL_RUNDGANG, he_AllocTutorialBuildingTour,
                          he_RunTutorialBuildingTour) != 0)
    return 1;
  if (he_SetEventHandlers(HE_STADTWACHE_STREIFE, he_AllocPatrolEvent, he_RunPatrolEvent) != 0)
    return 1;
  gm_Shuffled(0x1a, he_TipOrder_gzu2);
  return 0;
}
