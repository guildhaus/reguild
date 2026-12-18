/* he_grave.c -- Graveyard and meeting events: haunting, decay, plunder, grave care and leases, meetings. */
struct AHMSLOT;
struct D3SM;
struct SBBANK;
struct SBSAMPLE;
union AHMGRID;
struct D3SM;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <d3d.h>
#include "he.h"
void he_NoHandlerB(
    struct AIJOB *
        ev); /* unlinked, defined at the end of the unit: the empty handler of the event types without one */
#include "he_b.h"
#include "he_grave.h"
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
extern struct G16TRACKHANDLES snd_TrackHandles;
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
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */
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
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out); /* 0x4a63f0 (amt_ai.h) */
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
int gm_LevelPayout(int v, int kind);
struct AIBLD *gm_NearestBuilding(struct AIBLD *b, unsigned kind);
float gm_TitlePeriodServed(int n, struct AITIME *out);

/* unit split: the declarations of he_b before the moved functions */
float gm_MeanLiking(int c, int n, int *ids);
int he_HasEvent9f(AICHAR *a);
struct D3OBJECT *
ai_FindNearestObject(float *ref, struct D3OBJECT **list); /* 0x58fe10 (lc.c) */
void he_AllocRecipeResearch(AIJOB *ev);
void he_RunRecipeResearch(AIJOB *ev);
void he_AllocResearchRecipe(AIJOB *ev);
void he_RunResearchRecipe(AIJOB *ev);
void he_AllocTrainShare(AIJOB *ev);
void he_RunTrainShare(AIJOB *ev);
void he_AllocAlchemistDay(AIJOB *ev);
void he_RunAlchemistDay(AIJOB *ev);
void snd_PlayFavourComment(void);
void ai_DomizilMessage(struct AICHAR *to, struct AICHAR *c, struct AIOBJ *obj,
                       int level);
void ai_DomizilMessageResearchKind(struct AICHAR *param_1,
                                   struct AICHAR *param_2,
                                   struct AIOBJ *param_3, int param_4);
void ai_DomizilMessageResearch(struct AICHAR *param_1, struct AICHAR *param_2,
                               struct AIOBJ *param_3, int param_4);
void ai_DomizilMessageTask(struct AICHAR *to, struct AICHAR *c,
                           struct AIBLD *bld, struct AIOBJ *obj);
void ai_DomizilMessage04(struct AICHAR *to, struct AICHAR *c,
                         struct AIBLD *bld);
void ai_DomizilMessageAge(struct AICHAR *param_1, struct AICHAR *param_2,
                          struct AIBLD *param_3);
void ai_DomizilMessagePlace(struct AICHAR *to, struct AICHAR *c,
                            struct AIBLD *bld, int placeId);
void he_AllocSecretRoom(AIJOB *ev);
void he_RunSecretRoom(AIJOB *ev);
void he_AllocEvent9a(AIJOB *ev);
void he_RunDomizilEvent(AIJOB *ev);
void he_AllocDomizilEvent(AIJOB *ev);
void he_AllocHaunting(struct AIJOB *ev);          /* 0x56fc50 */
void he_RunHaunting(struct AIJOB *ev);            /* 0x56fda0 */
void he_AllocDecay(struct AIJOB *ev);             /* 0x570130 */
void he_RunDecay(struct AIJOB *ev);               /* 0x5702e0 */
void he_AllocMasterWork(struct AIJOB *ev);        /* 0x570ef0 */
void he_RunMasterWork(struct AIJOB *ev);          /* 0x571000 */
void he_AllocGraveCare(struct AIJOB *ev);         /* 0x571550 */
void he_RunGraveCare(struct AIJOB *ev);           /* 0x571640 */
void he_AllocPlunder(struct AIJOB *ev);           /* 0x5706e0 */
void he_RunPlunder(struct AIJOB *ev);             /* 0x5707a0 */
void he_AllocPlunderOfferLease(struct AIJOB *ev); /* 0x572860 */
void he_RunPlunderOffer(struct AIJOB *ev);        /* 0x570cc0 */
void he_AllocDeathDue(struct AIJOB *ev);          /* 0x571990 */
void he_RunDeathDue(struct AIJOB *ev);            /* 0x5719e0 */
void he_AllocGraveTraining(struct AIJOB *ev);     /* 0x571ac0 */
void he_RunGraveTraining(struct AIJOB *ev);       /* 0x571c30 */
void he_AllocMeeting(struct AIJOB *ev);           /* 0x571f60 */
void he_RunMeeting(struct AIJOB *ev);             /* 0x5725b0 */
void he_AllocMeetingScene(struct AIJOB *ev);      /* 0x5726a0 */
void he_RunMeetingScene(struct AIJOB *ev);        /* 0x5726b0 */
void he_AllocGraveyardWorkers(struct AIJOB *ev);  /* 0x572b90 */
void he_RunGraveyardWorkers(struct AIJOB *ev);    /* 0x572bf0 */
void he_RunGraveyardTheft(struct AIJOB *ev);      /* 0x572fd0 */
void he_RunGraveLease(struct AIJOB *ev);          /* 0x572a50 */

/* unit split: the definitions of he_b the functions of he_grave use */
void he_AllocRecipeResearch(AIJOB *e);
void he_RunRecipeResearch(AIJOB *e);
void he_AllocResearchRecipe(AIJOB *e);
void he_RunResearchRecipe(AIJOB *e);
void he_AllocTrainShare(AIJOB *e);
void he_RunTrainShare(AIJOB *e);
void he_AllocAlchemistDay(AIJOB *e);
void he_RunAlchemistDay(AIJOB *e);
void he_AllocSecretRoom(AIJOB *e);
void he_RunSecretRoom(AIJOB *e);
void he_AllocEvent9a(AIJOB *e);
void he_AllocDomizilEvent(AIJOB *e);
void he_RunDomizilEvent(AIJOB *e);

/* 0x56f980, registers the event types 0x88 .. 0x94 (called by 0x53d4b0): (0x88, 0x56fc50, 0x56fda0), (0x89, 0x570130, 0x5702e0), (0x8c, 0x570ef0, 0x571000), (0x8d, 0x571550, 0x571640), (0x8a, 0x5706e0, 0x5707a0), (0x8b, 0x572860, 0x570cc0), (0x8d again), (0x8e, 0x571990, 0x5719e0), (0x8f, 0x571ac0, 0x571c30), (0x90, 0x571f60, 0x5725b0), (0x91, 0x5726a0, 0x5726b0), (0x93, 0x572b90, 0x572bf0), (0x94, 0x55e3a0, 0x572fd0), (0x92, 0x572860, 0x572a50), then the texts of 0x52b350; 0 = ok, 1 = a registration failed */
int he_RegisterEventTypes88(void) {
  if (he_SetEventHandlers(HE_SPUK, he_AllocHaunting, he_RunHaunting) == 0) {
    if (he_SetEventHandlers(HE_HAUCH_DES_VERFALLS, he_AllocDecay, he_RunDecay) == 0) {
      if (he_SetEventHandlers(HE_MEISTER_PRODUKTION, he_AllocMasterWork, he_RunMasterWork) ==
          0) {
        if (he_SetEventHandlers(HE_GRABPFLEGE, he_AllocGraveCare, he_RunGraveCare) ==
            0) {
          if (he_SetEventHandlers(HE_PAKT_MIT_DEM_TOD, he_AllocPlunder, he_RunPlunder) == 0) {
            if (he_SetEventHandlers(HE_PAKT_ANGEBOT, he_AllocPlunderOfferLease,
                                    he_RunPlunderOffer) == 0) {
              if (he_SetEventHandlers(HE_GRABPFLEGE, he_AllocGraveCare,
                                      he_RunGraveCare) == 0) {
                if (he_SetEventHandlers(HE_PAKT_FRIST, he_AllocDeathDue,
                                        he_RunDeathDue) == 0) {
                  if (he_SetEventHandlers(HE_FRIEDHOF_TRAINIEREN, he_AllocGraveTraining,
                                          he_RunGraveTraining) == 0) {
                    if (he_SetEventHandlers(HE_TREFFEN, he_AllocMeeting,
                                            he_RunMeeting) == 0) {
                      if (he_SetEventHandlers(HE_TREFFEN_SZENE, he_AllocMeetingScene,
                                              he_RunMeetingScene) == 0) {
                        if (he_SetEventHandlers(HE_FRIEDHOF_ARBEITER, he_AllocGraveyardWorkers,
                                                he_RunGraveyardWorkers) == 0) {
                          if (he_SetEventHandlers(HE_FRIEDHOF_DIEBSTAHL, he_AllocDueIsStart,
                                                  he_RunGraveyardTheft) == 0) {
                            if (he_SetEventHandlers(HE_GRABPACHT,
                                                    he_AllocPlunderOfferLease,
                                                    he_RunGraveLease) == 0) {
                              sv_RegisterActivity(0x8d, "grabpflege", 1, 0x513,
                                                  -1);
                              sv_RegisterActivity(0x8c, "Rohstoffsuchen", 1,
                                                  0x500, 0xac);
                              sv_RegisterActivity(0x8f, "Upgraden", 0, 0x512,
                                                  -1);
                              sv_RegisterActivity(0x8a, 0, 0, 0x514, -1);
                              sv_RegisterActivity(0x88, 0, 0, 0x511, -1);
                              return 0;
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return 1;
}
/* 0x56fbc0, ages the character c's life value f01c by num years: fnum not above f020 -> sends the delta
   f018 - f01c; else (int)(fnum - f020) steps of v = v - f014 + f014 / v from v = f018, then the delta
   v - f01c (cm_SendFloatDelta, field 0x1c) */

void he_SetLifeByAge(AICHAR *c, unsigned short num) {
  float f, v, fnum;
  int n;

  if (c == 0)
    return;
  fnum = (float)num;
  if (fnum <= c->f020) {
    cm_SendFloatDelta(c->netId, 0x1c, c->f018 - c->f01c);
    return;
  }
  v = c->f018;
  f = c->f014;
  for (n = (int)(fnum - c->f020); n > 0; n--)
    v = v - f + (f / v);
  cm_SendFloatDelta(c->netId, 0x1c, v - c->f01c);
}
/* 0x56fc50, the alloc of the event 0x88 (a work at the building +0xb0 of the player +8): paused -> nothing; with a running event 0x88 of the same player and building the text 0x4096 and state -1; else the due clock now + 1 hour and state 0 (0x4c4c60), or -1 when +0xb4 is -1, and the message 0x50cc50 (pid, -(+0xb8)) */

void he_AllocHaunting(AIJOB *e) {
  AIJOB *h = e;
  AIJOB *r;
  char text[0x400];

  if (e->opts & 4)
    return;
  for (r = he_FindEvent(1, 0, HE_SPUK); r != 0; r = he_NextEvent()) {
    if (r != e && r->chr == e->chr && r->hauntVictim == h->hauntVictim)
      break;
  }
  if (r != 0) {
    e->exSlot = cm_SendExSetHE(-1, e);
    txt_Format(text, TXT_MN_HEIMSUCHUNG_BEREITS_ERSCHRECKT, h->hauntVictim);
    he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5fa, 0);
    return;
  }
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  if (h->hauntHaunter == -1)
    e->exSlot = cm_SendExSetHE(-1, e);
  else {
    e->exSlot = cm_SendExSetHE(0, e);
    gm_SendMoneyDelta(ai_Chars[e->chr].netId, -h->hauntPaid);
  }
}

void ai_HauntingText(struct AICHAR *param_1, struct AICHAR *param_2,
                     struct AITIME *param_3); /* 0x5a9910 */

/* 0x56fda0, the run handler of the graveyard owner's haunting event 0x88 (alloc he_AllocHaunting; am.c's
   ai_ExecGraveyardOwner0 / sv_t.c post it): without the haunter the event is freed; the stages -1 / -2 take the
   haunter out of the event's group (sv_MoveToGroup) and free it; a paused event or one whose cm slot is still busy
   waits. Stage 0 puts the haunter in the group and sends it to the victim's building ("HEIMSUCHUNG", stage 2), or
   ends the event; stage 2 waits 4 minutes while it walks, then a day at the building, telling the event's
   character and the victim (ai_HauntingText), stage 3; stage 3 sends it back to its own building (stage 4), stage
   4 waits until it is there, takes it out of the group and keeps the event (stage 5) for max (paid / 2, 1) + 1
   more years; stage 5 ends it. A haunter without a building ends the event. */
void he_RunHaunting(AIJOB *e) {
  AIJOB *h = e;
  AICHAR *haunter, *victim;
  AIBLD *bld;
  int years;

  haunter = gm_FindChar(h->hauntHaunter);
  if (haunter == 0) {
    he_FreeEvent(e);
    return;
  }
  if (e->stage == -1 || e->stage == -2) {
    sv_MoveToGroup(0, 0, haunter->id, e);
    he_FreeEvent(e);
    return;
  }
  if (e->opts & 4)
    return;
  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
    return;
  e->exSlot = -1;
  switch (e->stage) {
  case 0:
    if (cm_GetSlotState(e->exSlot) == CM_SLOT_PENDING)
      return;
    sv_MoveToGroup(0, 0, haunter->id, e);
    bld = gm_BuildQuery(1, 1, h->hauntHome);
    if (bld == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    h->hauntWalkSlot = cm_SendChrGotoBuilding(haunter->netId, bld->id, -1, 0, 1,
                                              "HEIMSUCHUNG");
    cm_SendExSetHE(2, e);
    return;
  case 2:
    h->hauntWalkSlot = -1;
    if (haunter->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      e->exSlot = cm_SendExSetHE(2, e);
      return;
    }
    if (gm_BuildQuery(1, 1, h->hauntHome) != 0) {
      e->end = ai_Time_rec;
      victim = gm_FindChar(h->hauntVictim);
      if (victim != 0) {
        gm_AddTime(&e->end, 0x18, 0, 0);
        ai_HauntingText(&ai_Chars[e->chr], victim, &e->end);
      }
      e->exSlot = cm_SendExSetHE(3, e);
      return;
    }
    e->end = ai_Time_rec;
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 3:
    if (haunter->bld == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    h->hauntWalkSlot = cm_SendChrGotoBuilding(haunter->netId, haunter->bld->id,
                                              -1, 0, 0, "HEIMSUCHUNG");
    e->exSlot = cm_SendExSetHE(4, e);
    return;
  case 4:
    if (haunter->bld == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (haunter->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    e->end = ai_Time_rec;
    sv_MoveToGroup(0, 0, haunter->id, 0);
    e->exSlot = cm_SendExSetHE(5, e);
    years = h->hauntPaid >> 1;
    if (years < 1)
      years = 1;
    e->end.year += years + 1;
    return;
  case 5:
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
}
/* 0x570130, the alloc of the event 0x89 (a work at +0xb0 by the character +0xb4): paused -> nothing; with a running event 0x89 of the same player and building the text 0x40a2, state -1 and free; else the character +0xb4 missing -> free; the due clock now + 1 hour, 0x50cc50 (pid, -(+0xb8)), state 0 and 0x4f2e30 (0x1b, 1, pid, +4 of the character, the id +1 of +0x170 or -1) */

void he_AllocDecay(AIJOB *e) {
  AIJOB *d = e;
  AICHAR *per;
  AIJOB *r;
  char text[0x400];
  int id, netId;

  if (e->opts & 4)
    return;
  per = gm_FindChar(d->decayVictim);
  for (r = he_FindEvent(1, 0, HE_HAUCH_DES_VERFALLS); r != 0; r = he_NextEvent()) {
    if (r != e && r->chr == e->chr && r->decayVictim == d->decayVictim)
      break;
  }
  if (r != 0) {
    if (per != 0) {
      txt_Format(text, TXT_MN_ALTERN_LASSEN_BEREITS_ALTERN_LASSEN, per->id);
      he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5fa, 0);
    }
    e->exSlot = cm_SendExSetHE(-1, e);
    he_FreeEvent(e);
    return;
  }
  if (gm_FindChar(d->decayAgent) == 0) {
    he_FreeEvent(e);
    return;
  }
  d->decayAged = 0;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  gm_SendMoneyDelta(ai_Chars[e->chr].netId, -d->decayPaid);
  e->stage = 0;
  if (per != 0 && per->bld2 != 0)
    id = per->bld2->id;
  else
    id = -1;
  if (per != 0)
    netId = (int)per->netId;
  else
    netId = -1;
  gv_Accuse(0x1b, 1, ai_Chars[e->chr].netId, netId, id);
}

void ai_TellGraveWorkSuccess(struct AICHAR *param_1); /* 0x5a9990 */
void ai_TellGraveWorkFailure(struct AICHAR *param_1); /* 0x5a99e0 */
void ai_GraveyardMessage(struct AICHAR *to, struct AICHAR *worker,
                         struct AICHAR *other, int detail); /* 0x5a9a30 */
void ai_GraveyardMessagePlain(struct AICHAR *param_1, struct AICHAR *param_2,
                              struct AICHAR *param_3); /* 0x5a9af0 */

/* 0x5702e0, the run handler of the graveyard owner's "breath of decay" event 0x89 (alloc he_AllocDecay; am.c's
   ai_ExecGraveyardOwner2 / sv_t.c post it): the stages -1 / -2 take the agent out of the event's group and free
   the event, a lost agent frees it too. Stage 0 puts the agent in the group, stage 1 sends it to the victim's
   building ("HAUCH DES VERFALLS"), stage 2 waits 4 minutes while it walks, then (due in an hour) rolls
   gm_Mix (agent, victim, 2) + random above 1: the victim ages by the building's level / 50 + 0 .. 2 + its type's
   level * 2 years (he_SetLifeByAge, ai_TellGraveWorkSuccess; aged = 1), else ai_TellGraveWorkFailure (aged = 0);
   stage 3 sends the agent back to its building, stage 4 waits until it is there and reports to the event's
   character (aged: ai_GraveyardMessage, its last argument 0 when random + 1 - the agent's skill 1 is above 1;
   else ai_GraveyardMessagePlain); then the event ends (stage -1)
   @original case 1 ends with break where the other cases return: VC6 then merges case 1's walk call into case
   3's copy (push text; push 1; jmp), as in he_RunPlunder; the age sum is a named local (one temporary more,
   which puts stage 3's registers on stage 1's) */
void he_RunDecay(AIJOB *e) {
  AIJOB *d = e;
  AICHAR *agent, *victim, *per;
  AIBLD *bld;
  AIBTYPE *bt;
  float chance;
  int told;
  int age;

  agent = gm_FindChar(d->decayAgent);
  if (e->stage == -1 || e->stage == -2) {
    if (agent != 0)
      sv_MoveToGroup(0, 0, agent->id, 0);
    he_FreeEvent(e);
    return;
  }
  if (agent == 0) {
    he_FreeEvent(e);
    return;
  }
  switch (e->stage) {
  case 0:
    sv_MoveToGroup(0, 0, agent->id, e);
    e->exSlot = -1;
    e->stage++;
    return;
  case 1:
    bld = gm_BuildQuery(1, 1, d->decayHome);
    if (bld == 0) {
      e->stage = -1;
      return;
    }
    cm_SendChrGotoBuilding(d->decayAgent, bld->id, -1, 0, 1,
                           "HAUCH DES VERFALLS");
    e->stage++;
    break;
  case 2:
    gm_BuildQuery(1, 1, d->decayHome);
    agent = gm_FindChar(d->decayAgent);
    if (agent == 0) {
      e->stage = -1;
      return;
    }
    if (agent->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 1, 0, 0);
    victim = gm_FindChar(d->decayVictim);
    agent = gm_FindChar(d->decayAgent);
    chance = gm_Mix(agent, victim, 2);
    if (victim != 0) {
      if (util_RandomF() + chance > 1.0) {
        bld = agent->bld;
        bt = &ai_BTypesPtr[bld->type];
        d->decayAged = 1;
        age = util_Random(3) + bt->cap247 * 2 + bld->level / 50;
        he_SetLifeByAge(victim, age);
        ai_TellGraveWorkSuccess(victim);
        e->stage++;
        return;
      }
      ai_TellGraveWorkFailure(victim);
      d->decayAged = 0;
    }
    e->stage++;
    return;
  case 3:
    agent = gm_FindChar(d->decayAgent);
    if (agent == 0 || (bld = agent->bld) == 0) {
      e->stage = -1;
      return;
    }
    cm_SendChrGotoBuilding(d->decayAgent, bld->id, -1, 0, 0,
                           "HAUCH DES VERFALLS");
    e->stage++;
    return;
  case 4:
    agent = gm_FindChar(d->decayAgent);
    if (agent == 0 || agent->bld == 0) {
      e->stage = -1;
      return;
    }
    if (agent->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    gm_BuildQuery(1, 1, d->decayHome);
    victim = gm_FindChar(d->decayVictim);
    per = &ai_Chars[e->chr];
    agent = gm_FindChar(d->decayAgent);
    if (victim != 0 && per != 0 && agent != 0) {
      if (d->decayAged != 0) {
        chance = 1.0f - gm_GetSkill(agent, 1);
        if (!(util_RandomF() + chance > 1.0))
          told = 1;
        else
          told = 0;
        ai_GraveyardMessage(per, agent, victim, told);
      } else
        ai_GraveyardMessagePlain(per, agent, victim);
    }
    e->stage = -1;
    return;
  }
}

/* 0x5706e0, the alloc of the plunder event 0x8a: paused -> nothing; the buildings the character (chr) can plunder are
   picked (ai_PickActionBuildings, mask 4, at most 5, into bld) -> none -> free; the picked slot of the found index
   (when below 5) is cleared, at = 0, the due clock is now + 1 hour and the event is scheduled (cm_SendExSetHE) */
void he_AllocPlunder(AIJOB *e) {
  AIJOB *p = e;
  int r;
  LARGE_INTEGER mask;

  if (e->opts & 4)
    return;
  mask.LowPart = 4;
  mask.HighPart = 0;
  r = ai_PickActionBuildings(&ai_Chars[e->chr], 5, mask.QuadPart, 0, 0, 5,
                             p->plunderBld);
  if (r == 0) {
    he_FreeEvent(e);
    return;
  }
  if (r < 5)
    p->plunderBld[r] = 0;
  p->plunderAt = 0;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  e->exSlot = cm_SendExSetHE(0, e);
}

void he_PlunderTakePrice(int *a, AICHAR *c);      /* 0x570bf0 */
void he_PlunderFailNews(int *a, AICHAR *c);       /* 0x570c70 */

/* 0x5707a0, the run handler of the plunder event 0x8a ("PAKT MIT DEM TOD"; alloc he_AllocPlunder): stage -1 / -2,
   a missing agent (the netId +0xac) or one without health take the agent out of the event's group
   (sv_MoveToGroup) and free the event. Stage 0 puts the agent in the group; stage 1 sends it to the building
   bld[at] (stage 2), none ends the event; stage 2 waits 10 minutes while the agent is busy, else picks a
   victim near the event's character (ai_PickPartnerRandomWalk, liking up to 100, not one of victims[]), notes
   it in victims[at] and, when the victim's worth (gm_GetWorth / gm_ConvertMoney) is above its protection price
   (gv_ProtectionPrice) and its flags1cc bit 0 is clear, asks a player victim (kind 6 / 7) with the message 0x8b,
   else takes the price (he_PlunderTakePrice) or tells of the failure (he_PlunderFailNews) by a coin throw; then the next
   building (stage 1 again) up to 5, else stage 3; stage 3 sends the agent home (stage 4), stage 4 waits 4
   minutes while it is busy there; a missing agent or home ends the event.
   @original case 1 ends with break where the other cases return: VC6 then merges case 2's closing stage++ into
   case 3's copy as the original does (with return it takes case 1's, and case 2's jumps become near jumps) */
void he_RunPlunder(AIJOB *e) {
  unsigned short idx;
  int deal[4];
  AIMSG msg;
  AIJOB *p = e;
  AICHAR *agent;
  AIBLD *bld;
  int price, worth;

  agent = gm_FindChar(p->plunderAgent);
  if (e->stage == -1 || e->stage == -2 || agent == 0 || agent->health == 0) {
    if (agent != 0)
      sv_MoveToGroup(0, 0, agent->id, 0);
    he_FreeEvent(e);
    return;
  }
  switch (e->stage) {
  case 0:
    sv_MoveToGroup(0, 0, agent->id, e);
    e->stage++;
    e->exSlot = -1;
    return;
  case 1:
    bld = gm_BuildQuery(1, 1, p->plunderBld[p->plunderAt]);
    if (bld == 0) {
      e->stage = -1;
      return;
    }
    cm_SendChrGotoBuilding(p->plunderAgent, bld->id, -1, 0, 1,
                           "PAKT MIT DEM TOD");
    e->stage++;
    break;
  case 2:
    agent = gm_FindChar(p->plunderAgent);
    if (agent == 0) {
      e->stage = -1;
      return;
    }
    if (agent->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 10, 0);
      return;
    }
    if (ai_PickPartnerRandomWalk(&ai_Chars[e->chr], PLUNDER_PARTNER_FLAGS, 4,
                                 p->plunderVictims, 0, 100.0f, &idx) != 0) {
      price = gv_ProtectionPrice(&ai_Chars[idx]);
      worth = gm_ConvertMoney(gm_GetWorth(idx), ai_OwnPlayer);
      p->plunderVictims[p->plunderAt] = idx;
      if (worth > price && !(ai_Chars[idx].flags1cc & 1)) {
        if (ai_Chars[idx].kind == AICHAR_PLAYER || ai_Chars[idx].kind == AICHAR_NETPLAYER) {
          msg.type = HE_PAKT_ANGEBOT;
          msg.to = ai_Chars[idx].netId;
          msg.fromId = ai_Chars[idx].netId;
          msg.nIds = 0;
          msg.reserved14 = 0;
          msg.time = ai_Time_rec;
          msg.flags = 9;
          msg.arg[0] = e->netId;
          msg.arg[1] = p->plunderAgent;
          msg.arg[2] = ai_Chars[idx].netId;
          msg.arg[3] = price;
          cm_SendLongMessage(&msg);
        } else {
          deal[0] = e->netId;
          deal[1] = p->plunderAgent;
          deal[2] = ai_Chars[idx].netId;
          deal[3] = price;
          if (util_Random(2) != 0)
            he_PlunderTakePrice(deal, &ai_Chars[idx]);
          else
            he_PlunderFailNews(deal, &ai_Chars[idx]);
        }
      }
      p->plunderAt++;
      if (p->plunderAt < 5 && p->plunderBld[p->plunderAt] != 0) {
        e->stage--;
        return;
      }
      e->stage++;
      return;
    }
    e->stage = -1;
    return;
  case 3:
    agent = gm_FindChar(p->plunderAgent);
    if (agent == 0 || agent->bld == 0) {
      e->stage = -1;
      return;
    }
    cm_SendChrGotoBuilding(p->plunderAgent, agent->bld->id, -1, 0, 0,
                           "PAKT MIT DEM TOD");
    e->stage++;
    return;
  case 4:
    agent = gm_FindChar(p->plunderAgent);
    if (agent == 0 || agent->bld == 0 || agent->scene->actions == 0) {
      e->stage = -1;
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 4, 0);
    return;
  }
}
/* 0x570bf0, a plunder message: 0x4c4830 (a[0], b + 4, the byte 0x6f1bc5, a[3]), 0x4c4a60 (b + 4, 0x1cc, 4, 1, 0), the text 0x40fe to a[0] (flag 1, 0x5f4) */

void he_PlunderTakePrice(int *a, AICHAR *c) {
  char text[0x400];

  cm_SendMoveGoodsUnchecked(a[0], c->netId, ai_OwnPlayer, a[3]);
  cm_SendSetField(c->netId, 0x1cc, 4, 1, 0);
  txt_Format(text, TXT_MN_EVT_VERSICHERUNG, c->id, a[3]);
  he_ShowNews(a[0], -1, text, 1, 0x5f4, 0);
}
/* 0x570c70, the text 0x40ff (the character's id) to a[0] (flag 1, 0x5f4) */

void he_PlunderFailNews(int *a, AICHAR *c) {
  char text[0x400];

  txt_Format(text, TXT_MN_EVT_VERSICHERUNG + 1, c->id);
  he_ShowNews(a[0], -1, text, 1, 0x5f4, 0);
}

/* 0x570cc0, the run handler of the plunder offer 0x8b (he_RunPlunder sends it to a player victim; its words over
   AIJOB's union are the plunder deal AIJOB.plunderDeal*): a missing client (the deal's netId) or a player whose
   flags1cc bit 0 is set (he_RunPlunder skips such a victim) end it (stage -2: the event bar slot is released, the event freed). Stage 0 opens the
   offer window ("Berufe\Messagebox_Meisterpruefung") with the text 0x40fd (the client, the price) and the voice
   "_NACHRICHTEN_FRIEDHOF_09", stage 1; a window that could not be opened frees the event. Stage 1: past the
   due time the offer counts as refused (he_PlunderFailNews); without the window back to stage 0; a click on its
   button 0 pays the price (he_PlunderTakePrice), on button 1 refuses; either ends the event. */
void he_RunPlunderOffer(AIJOB *e) {
  AIJOB *d = e;
  AICHAR *client;
  int id;

  client = gm_FindChar(d->plunderDealDeal[0]);
  if (client == 0 || (ai_Chars[e->chr].flags1cc & 1))
    e->stage = -2;
  if (e->stage == -2) {
    if (e->slot != 0)
      he_ReleaseSlot(e);
    he_FreeEvent(e);
    return;
  }
  switch (e->stage) {
  case 0:
    if (e->slot == 0)
      he_OpenEventSlot(e, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
    if (e->slot == 0) {
      he_FreeEvent(e);
      return;
    }
    d2_CentreViewWindows(e->slot->win);
    d2_SetForm(e->slot->win, 0);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_UI_VERSICHERUNG, client->id, d->plunderDealDeal[3]);
    snd_QueueVoice(-7, 0, "_NACHRICHTEN_FRIEDHOF_09", -1, 0);
    e->stage = 1;
    return;
  case 1:
    if (gm_CompareTime(&ai_Time_rec, &e->end) > 0) {
      he_PlunderFailNews(d->plunderDealDeal, &ai_Chars[ai_PlayerId]);
      he_ReleaseSlot(e);
      he_FreeEvent(e);
      break;
    }
    if (e->slot == 0) {
      e->stage = 0;
      return;
    }
    if (gfx_ClickedForm != e->slot->win)
      return;
    id = d2_ClickId;
    if (id == -1)
      return;
    if (id == D2CLICK_TEXT) {
      he_PlunderTakePrice(d->plunderDealDeal, &ai_Chars[ai_PlayerId]);
      he_ReleaseSlot(e);
      he_FreeEvent(e);
      return;
    }
    if (id == 1) {
      he_PlunderFailNews(d->plunderDealDeal, &ai_Chars[ai_PlayerId]);
      he_ReleaseSlot(e);
      he_FreeEvent(e);
    }
    return;
  }
}

/* 0x570ea0, 1 when no running haunting event 0x88 has b's netId as its character (+8) and a's netId as its victim
   (+0xb0); 0 when one does */
int he_NoEvent88Pair(AICHAR *a, AICHAR *b) {
  AIJOB *r;

  for (r = he_FindEvent(1, 0, HE_SPUK); r != 0; r = he_NextEvent()) {
    if ((unsigned int)b->netId == r->chr && r->hauntVictim == a->netId)
      return 0;
  }
  return 1;
}
/* 0x570ef0, the alloc of the master's production job 0x8c: the building (gm_BuildQuery 0x501190 on AIJOB.from), its
   object list (gm_Query 0x4ffe90, key 0xfd), and each of the four workers (AIJOB.ids[0..3], gm_FindChar) registered
   in the group (sv_MoveToGroup 0x524260); none -> the event is freed. Else the job starts: made 0, the counted-up
   clock since = now, 0x168 working minutes left, the due clock (AIJOB.end) = now + 5 minutes, stage 0 */
void he_AllocMasterWork(AIJOB *e) {
  int i, n = 0;
  AIJOB *p = e;
  AIBLD *bld = gm_BuildQuery(1, 1, e->from);
  struct AIOBJ *grp = gm_Query(bld->objList, 2, 0, ob_AUSSEN_RAUM, 6);
  AICHAR *w;

  for (i = 0; i < 4; i++) {
    w = gm_FindChar(e->ids[i]);
    if (w != 0) {
      n++;
      sv_MoveToGroup(bld, grp, w->id, e);
    }
  }
  if (n == 0) {
    he_FreeEvent(e);
    return;
  }
  p->masterworkMade = 0.0f;
  p->masterworkSince = ai_Time_rec;
  p->masterworkLeft = 0x168;
  e->end = ai_Time_rec;
  e->stage = 0;
  gm_AddTime(&e->end, 0, 5, 0);
}
/* 0x571000, the run handler of a master's production job 0x8c (alloc he_Unk570ef0; ai.c's master step posts it
   for a graveyard 0x1d or a gypsy camp 0x1f): outside the working hours of the season (gm_DayStartHours ..
   gm_DayEndHours) a running job only waits 5 minutes. A job without its character ends at once. The four
   workers (ids[]) are counted, the ones with the worker titles 0x1b / 0x1c at work (flags1b4 bit 0) count as
   idle; none, no building (from) or no store in it (gm_Query kind 0x2a) end the job (stage -1). Stage 0 adds
   per busy worker (skill + 1) * the minutes since `since` / 60 to `made` (the skill: gm_BuildingSkill 0x12 at
   a graveyard, else 0x1e, less 0.5 in winter without the heating bit 0x2000), takes the minutes off `left` (at
   0 the job ends) and waits 5 minutes. An ended job stores the whole units made (at least 1; none when it
   was cancelled with its group empty) in the store (gm_FreeCapacity, cm_SendExSellObject) and tells a player
   master who is not at work of it (he_MessageBoxQuickjump: the texts 0x4222 / 0x4223 / 0x4224 at a gypsy camp,
   0x412c / 0x412d / 0x412e else; a full store 0x4225 / 0x412f; the voices "_NACHRICHTEN_ZIGEUNER_03" /
   "_NACHRICHTEN_FRIEDHOF_01"); then the workers leave the group and the event is freed. The 1.0f is a literal
   (VC6's pooled 1.0f, 0x5eb780): spelled as an object VC6 loads it first and keeps the rate on
   the FPU stack (fld / fadd st, st(1)), which the original's fadd [0x5eb780] does not. */
void he_RunMasterWork(AIJOB *e) {
  AIJOB *p = e;
  char voice[0x98];
  char what[0x200];
  char text[0x400];
  int season, hour, i, n, cnt, busy, minutes;
  float rate, step;
  AICHAR *w, *master;
  AIBTYPE *bt;
  AIBLD *bld;
  AIOBJ *store;

  season = gm_ClockSeason(&ai_Time_rec);
  hour = ai_Time_rec.hour;
  store = 0;
  cnt = 0;
  busy = 0;
  bt = 0;
  if ((float)hour >= gm_DayEndHours[season] ||
      (float)hour < gm_DayStartHours[season]) {
    if (e->stage != -1 && e->stage != -2) {
      gm_AddTime(&e->end, 0, 5, 0);
      return;
    }
  }
  if (e->chr == 0xffff || e->netId == -1) {
    he_FreeEvent(e);
    return;
  }
  for (i = 0; i < 4; i++) {
    w = gm_FindChar(e->ids[i]);
    if (w != 0) {
      cnt++;
      busy++;
      if ((w->title == 0x1b || w->title == 0x1c) && (w->flags1b4 & 1))
        busy--;
    }
  }
  if (cnt == 0)
    e->stage = -1;
  bld = gm_BuildQuery(1, 1, e->from);
  if (bld != 0) {
    bt = &ai_BTypesPtr[bld->type];
    store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE);
    if (store == 0)
      e->stage = -1;
  } else
    e->stage = -1;
  if (e->stage == 0) {
    minutes = gm_MinutesBetween(&p->masterworkSince, &ai_Time_rec);
    if (bt->kind == gt_FRIEDHOF) {
      rate = gm_BuildingSkill(bld, 0x12, 1) * 0.01f;
    } else {
      rate = gm_BuildingSkill(bld, 0x1e, 1) * 0.01f;
      if (season == 3 && !(bld->flags5aw & 0x2000))
        rate -= 0.5f;
    }
    step = (rate + 1.0f) * minutes * 0.01667f;
    for (i = busy; i > 0; i--)
      p->masterworkMade += step;
    p->masterworkLeft -= minutes;
    p->masterworkSince = ai_Time_rec;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 5, 0);
    if (p->masterworkLeft < 0)
      e->stage = -1;
  }
  if (e->stage != -2 && e->stage != -1)
    return;
  if ((int)p->masterworkMade > 1)
    n = (int)p->masterworkMade;
  else
    n = 1;
  if (e->stage == -1 && sv_UsedGroupSlots(e) <= 0)
    n = -1;
  if (bld != 0 && store != 0 && n > 0) {
    master = gm_FindCharacterByMaster(bld);
    n = gm_FreeCapacity(store, p->masterworkGood, n);
    if (n != 0) {
      cm_SendExSellObject(store->objId, -1, p->masterworkGood, n, ai_OwnPlayer,
                          0);
      if (bt->kind == gt_ZIGEUNERLAGER) {
        txt_Format(text, TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN,
                   TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_UEBERSCHRIFT, TXT_PERSONAL_MAENNLICH + 31, bld);
        strcpy(voice, "_NACHRICHTEN_ZIGEUNER_03");
        if (n == 1)
          txt_Format(what, TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN + 1,
                     p->masterworkGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        else
          txt_Format(what, TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN + 2, n,
                     p->masterworkGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      } else {
        txt_Format(text, TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN,
                   TXT_MN_ZUTATEN_SUCHEN_UEBERSCHRIFT, TXT_PERSONAL_MAENNLICH + 27, bld);
        strcpy(voice, "_NACHRICHTEN_FRIEDHOF_01");
        if (n == 1)
          txt_Format(what, TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN + 1,
                     p->masterworkGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        else
          txt_Format(what, TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN + 2, n,
                     p->masterworkGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      }
      strcat(text, what);
      if (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) {
        if (master == 0 || !(master->flags1b4 & 1))
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                                 bld->id, -1, 0, voice);
      }
    } else {
      if (bt->kind == gt_ZIGEUNERLAGER) {
        txt_Format(text,
                   TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_EVENT_GEFUNDEN_KEIN_PLATZ,
                   TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_UEBERSCHRIFT, TXT_PERSONAL_MAENNLICH + 31, bld);
        strcpy(voice, "_NACHRICHTEN_ZIGEUNER_03");
      } else {
        txt_Format(text, TXT_MN_ZUTATEN_SUCHEN_EVENT_GEFUNDEN_KEIN_PLATZ,
                   TXT_MN_ZUTATEN_SUCHEN_UEBERSCHRIFT, TXT_PERSONAL_MAENNLICH + 27, bld);
        strcpy(voice, "_NACHRICHTEN_FRIEDHOF_01");
      }
      if (ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) {
        if (master == 0 || !(master->flags1b4 & 1))
          he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                                 bld->id, -1, 0, voice);
      }
    }
  }
  for (i = 0; i < 4; i++) {
    w = gm_FindChar(e->ids[i]);
    if (w != 0)
      sv_MoveToGroup(0, 0, w->id, 0);
  }
  he_FreeEvent(e);
}
/* 0x571550, the alloc of the grave care job 0x8d: a missing worker (AIJOB.ids[0], gm_FindChar) or building (AIJOB.from,
   gm_FindBuildingById 0x502020) frees the event; else the worker is registered (sv_MoveToGroup 0x524260) in the group
   gm_Query 0x4ffe90 on the building's object list (key 0xfd), the care done is 0, 0x1fe working minutes are left, the
   counted-up clock since and the due clock (AIJOB.end) = now, the due clock + 5 minutes, stage 0 */
void he_AllocGraveCare(AIJOB *e) {
  AIJOB *p = e;
  AICHAR *per = gm_FindChar(e->ids[0]);
  AIBLD *bld;
  AIOBJ *grp;

  if (per != 0) {
    bld = gm_FindBuildingById(e->from);
    if (bld != 0) {
      grp = gm_Query(bld->objList, 1, 0, ob_AUSSEN_RAUM);
      sv_MoveToGroup(bld, grp, per->id, e);
      p->graveCareCare = 0.0f;
      p->graveCareLeft = 0x1fe;
      p->graveCareSince = ai_Time_rec;
      e->end = ai_Time_rec;
      e->stage = 0;
      gm_AddTime(&e->end, 0, 5, 0);
      return;
    }
  }
  he_FreeEvent(e);
}
/* 0x571640, the run handler of the grave care job 0x8d (alloc he_AllocGraveCare; ai.c's ai_GraveCare posts it with the
   grave's list size and entry): outside the working hours of the season (gm_DayStartHours .. gm_DayEndHours) a
   running job only restarts its clock and waits 5 minutes. A job without its character is freed at once. A
   missing worker (ids[0]; else it joins the event's group), building (from) or grave entry (gv_ListEntry of
   the building's graveyard) ends the job (stage -1). Stage 0 adds (4 - the entry's size) * the minutes since
   `since` * 0.1 to `care` (a quarter of it for a worker with the title 0x1b / 0x1c at work), waits 5 minutes,
   takes the minutes off `left` (at 0 the job ends) and ends it too when the entry's b0c + the care reaches
   0xff. An ended job hands the whole care to the grave (gv_OrderAdjustEntry) and tells a player master who is
   not at work of it (the text 0x4126 / 0x411e, the voice "_NACHRICHTEN_FRIEDHOF_02"); the worker leaves the
   group and the event is freed. */
void he_RunGraveCare(AIJOB *e) {
  AIJOB *g = e;
  char text[0x400];
  int season, hour, minutes, n;
  float x;
  AICHAR *w, *master;
  AIBLD *bld;
  GVENTRY *entry;

  season = gm_ClockSeason(&ai_Time_rec);
  hour = ai_Time_rec.hour;
  if ((float)hour >= gm_DayEndHours[season] ||
      (float)hour < gm_DayStartHours[season]) {
    if (e->stage != -1 && e->stage != -2) {
      g->graveCareSince = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      return;
    }
  }
  if (e->chr == 0xffff || e->netId == -1) {
    he_FreeEvent(e);
    return;
  }
  w = gm_FindChar(e->ids[0]);
  if (w != 0)
    sv_MoveToGroup(0, 0, w->id, e);
  else
    e->stage = -1;
  bld = gm_BuildQuery(1, 1, e->from);
  if (bld == 0)
    e->stage = -1;
  entry = gv_ListEntry(bld->yard, g->graveCareSize, g->graveCareEntry);
  if (entry == 0)
    e->stage = -1;
  if (e->stage == 0) {
    minutes = gm_MinutesBetween(&g->graveCareSince, &ai_Time_rec);
    x = (float)(4 - entry->size) * minutes * 0.1f;
    if ((w->title == 0x1b || w->title == 0x1c) && (w->flags1b4 & 1))
      x *= 0.25f;
    g->graveCareCare += x;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 5, 0);
    g->graveCareLeft -= minutes;
    g->graveCareSince = ai_Time_rec;
    if (g->graveCareLeft <= 0)
      e->stage = -1;
    if (entry->b0c + (int)g->graveCareCare >= 0xff)
      e->stage = -1;
  }
  if (e->stage < -2 || e->stage >= 0)
    return;
  n = (int)g->graveCareCare;
  if (entry != 0 && n > 0) {
    gv_OrderAdjustEntry(bld, g->graveCareSize, g->graveCareEntry, n);
    if (w != 0) {
      master = gm_FindCharacterByMaster(bld);
      txt_Format(text, TXT_MN_GRABPFLEGE_EVENT_ENDE,
                 TXT_MN_GRABPFLEGE_UEBERSCHRIFT, w->id, bld);
      if ((ai_Chars[e->chr].kind == AICHAR_PLAYER || ai_Chars[e->chr].kind == AICHAR_NETPLAYER) &&
          (master == 0 || !(master->flags1b4 & 1)))
        he_MessageBoxQuickjump(ai_Chars[e->chr].netId, -1, text, 0, 0x5ec,
                               bld->id, -1, 0, "_NACHRICHTEN_FRIEDHOF_02");
    }
  }
  if (w != 0)
    sv_MoveToGroup(0, 0, w->id, 0);
  he_FreeEvent(e);
}
/* 0x571990, the alloc of the death-due event 0x8e: the due clock (AIJOB.end) = now + 0x48 hours, stage 0 */
void he_AllocDeathDue(AIJOB *e) {

  e->end = ai_Time_rec;
  e->stage = 0;
  gm_AddTime(&e->end, 0x48, 0, 0);
}
/* 0x5719e0, the run handler of the event 0x8e (alloc he_AllocDeathDue: due 72 hours after its start; a reasoned
   guess from what it does: the due day of a pact with death): only at the stages -2 .. 0. The event's character
   (netId) pays the price (`price`, cm_SendMoveGoods to nobody) when its money (gm_CharCurrency) is above it;
   else every living relative of relatives[3..7] (the descendants ai_DecideUseDynastyObject walks) loses 1001
   health (gm_AddHealth), or the character itself when there is none. The event is then freed (twice on the
   unpaid path, as the original does: once in the branch, once at the end). */
void he_RunDeathDue(AIJOB *e) {
  AIJOB *d = e;
  AICHAR *ch, *r;
  int i, found, money;

  if (e->stage < -2 || e->stage > 0)
    return;
  ch = gm_FindChar(e->netId);
  if (ch != 0) {
    money = gm_CharCurrency(ch, ai_OwnPlayer);
    if (money > d->deathDuePrice)
      cm_SendMoveGoods(-1, ch->netId, ai_OwnPlayer, d->deathDuePrice);
    else {
      found = 0;
      for (i = 0; i < 5; i++) {
        if (ch->relatives[3 + i] != -1) {
          r = gm_FindChar(ch->relatives[3 + i]);
          if (r != 0) {
            gm_AddHealth(r->id, -1001);
            found = 1;
          }
        }
      }
      if (!found)
        gm_AddHealth(ch->id, -1001);
      he_FreeEvent(e);
    }
  }
  he_FreeEvent(e);
}
/* 0x571ac0, the alloc of the grave training job 0x8f: a missing trainee (AIJOB.graveTrainingTrainee, gm_FindChar), a
   trainee already on a running job 0x8f (AICHAR.job's kind) or a missing building (AIJOB.from, gm_BuildQuery 0x501190)
   frees the event; with an object id (AIJOB.graveTrainingObjId != -1) the group is gm_Query 0x4ffe90 on the building's
   object list (key 0xfd, the object 6, the id); the due clock (AIJOB.end) and the start clock (AIJOB.start) = now, the
   trainee is registered (sv_MoveToGroup 0x524260) in the group (or alone without one), the second clock (AIJOB.clock60)
   = now, the due clock + 0x1e minutes (gm_AddTime 0x4fe140), and until = the due clock, 3 hours later */
void he_AllocGraveTraining(AIJOB *e) {
  AIJOB *p = e;
  struct AIOBJ *grp = 0;
  AICHAR *per = gm_FindChar(p->graveTrainingTrainee);
  AIBLD *bld;

  if (per != 0 && (per->job == 0 || (unsigned char)per->job->kind != HE_FRIEDHOF_TRAINIEREN) &&
      (bld = gm_BuildQuery(1, 1, e->from)) != 0) {
    if (p->graveTrainingObjId != -1)
      grp = gm_Query(bld->objList, 2, 6, 1, p->graveTrainingObjId);
    e->end = ai_Time_rec;
    e->start = ai_Time_rec;
    if (grp != 0)
      sv_MoveToGroup(bld, grp, per->id, e);
    else
      sv_MoveToGroup(bld, 0, per->id, e);
    e->clock60 = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x1e, 0);
    p->graveTrainingUntil = e->end;
    gm_AddTime(&p->graveTrainingUntil, 3, 0, 0);
  } else
    he_FreeEvent(e);
}
/* 0x571c30, the run handler of the training job 0x8f (ai_SendFreeSpies posts its message for the free characters
   of a graveyard building: the trainee's netId, the skill index 1 / 2 / 4, the object 0x211's id; alloc
   he_AllocGraveTraining): only at the stages -2 .. 0, -1 / -2 free the event. Stage 0, while the trainee's skill is
   below 252 and the end time `until` is not reached: every 30 minutes the skill gains the working minutes
   (gm_WorkMinutesBetween since clock60) / 30 * 8 * (1 + the building's skill 0xc / 100), divided by
   (1 + skill / 252) and capped at 252 (sent as a field value of the character, cm_AddFieldValues); a missing
   building frees the event. At the end (no trainee, the skill full or the time up) a player whose master is not
   at work is told (the text 0x1bc8 at the object, else at the building's main room; the voice
   "_NACHRICHTEN_HS_81"), the trainee leaves the group and the event is freed. The gain's spelling
   S * ((minutes / 30.0) * 8.0) gives the original's fmul order (the parentheses keep 1/30 and 8.0 apart and
   unfolded, the building factor first; he_RunStudy byte with it). */
void he_RunGraveTraining(AIJOB *e) {
  AIJOB *t = e;
  char text[0x200];
  int minutes;
  float bskill;
  unsigned char *skill;
  AICHAR *ch, *master;
  AIBLD *bld;
  AIOBJ *obj;

  if (e->stage < -2)
    return;
  if (e->stage < 0) {
    he_FreeEvent(e);
    return;
  }
  if (e->stage != 0)
    return;
  ch = gm_FindChar(t->graveTrainingTrainee);
  if (ch != 0 && (float)ch->skills[t->graveTrainingSkill] < 252.0f &&
      gm_CompareTime(&ai_Time_rec, &t->graveTrainingUntil) < 0) {
    unsigned char gain;

    bld = gm_BuildQuery(1, 1, e->from);
    if (bld == 0) {
      he_FreeEvent(e);
      return;
    }
    bskill = (float)gm_BuildingSkill(bld, 0xc, 1);
    minutes = gm_WorkMinutesBetween(&e->clock60, &ai_Time_rec, bld);
    gain = (unsigned char)((bskill * 0.01 + 1.0) * ((minutes / 30.0) * 8.0));
    skill = &ch->skills[t->graveTrainingSkill];
    gain = (unsigned char)(gain / (*skill * (1.0f / 252) + 1.0));
    if ((float)(gain + *skill) > 252.0f)
      gain = (unsigned char)(252.0f - *skill);
    cm_BeginFieldBlock(ch, ch->netId);
    cm_AddFieldValues(
        1, 1, (char *)&ch->skills[t->graveTrainingSkill] - cm_FieldObject,
        &gain);
    cm_SendFieldDeltas();
    e->end = ai_Time_rec;
    e->clock60 = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x1e, 0);
    return;
  }
  ch = gm_FindChar(t->graveTrainingTrainee);
  bld = gm_BuildQuery(1, 1, e->from);
  if (bld == 0 || ch == 0) {
    he_FreeEvent(e);
    return;
  }
  master = gm_FindCharacterByMaster(bld);
  if (master == 0 || !(master->flags1b4 & 1)) {
    obj = gm_Query(bld->objList, 1, 1, t->graveTrainingObjId);
    if (obj == 0)
      obj = gm_GetGebaeudeHauptraum(bld);
    if (obj != 0) {
      txt_Format(text, TXT_NEV_TRAINING_ABGESCHLOSSEN, ch->id, bld);
      he_MessageBoxQuickjump(ai_Chars[e->chr].netId, e->from, text, 0, 0x5f2,
                             bld->id, obj->objId, "",
                             "_NACHRICHTEN_HS_81");
    }
  }
  sv_MoveToGroup(bld, 0, ch->id, 0);
  he_FreeEvent(e);
}
/* 0x571f60, the alloc of the meeting event 0x90: stage 0, then paused -> nothing; the due clock = now; another
   running event 0x90 of the building (from) -> exSlot = cm_SendExSetHE(-1, ev) and return; else the message 0x91
   (to the netId, from the building bldId, the clock, flags 0xa, arg 0 = the id, arg 1 = -1, arg 2 = unkb0) is
   sent, unkb4 / unkb0 are capped at 2, unkb8 = 0, the money -((unkb4 + 2) * (unkb0 + 2)) is taken from the
   character, due now + 5 hours, then the event is scheduled (cm_SendExSetHE) */
void he_AllocMeeting(AIJOB *e) {
  AIJOB *m = e;
  AIMSG msg;
  AIJOB *r;

  e->stage = 0;
  if (e->opts & 4)
    return;
  e->end = ai_Time_rec;
  for (r = he_FindEvent(2, 0, HE_TREFFEN, 3, e->from); r != 0; r = he_NextEvent()) {
    if (r != e) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
  }
  memset(&msg, 0, sizeof(msg));
  msg.type = HE_TREFFEN_SZENE;
  msg.to = e->netId;
  msg.fromId = m->meetingBld;
  msg.time = ai_Time_rec;
  msg.flags = 0xa;
  msg.arg[0] = e->id;
  msg.arg[1] = -1;
  msg.arg[2] = m->meetingRadius;
  cm_SendLongMessage(&msg);
  m->meetingRounds = 0;
  if (m->meetingKind > 2)
    m->meetingKind = 2;
  if (m->meetingRadius > 2)
    m->meetingRadius = 2;
  gm_SendMoneyDelta(ai_Chars[e->chr].netId,
                    -((m->meetingKind + 2) * (m->meetingRadius + 2)));
  gm_AddTime(&e->end, 0, 5, 0);
  cm_SendExSetHE(0, e);
}

/* 0x5720f0, the meeting's disease lottery (he_SpreadMeetingDisease calls it per character): with the chance `chance`
   (util_RandomF) the character ch catches one of the diseases of the group `kind` that it does not have yet (its
   word v02c holds the diseases 2 .. 9 as bit fields): kind 2 the diseases 2 / 3, kind 1 the diseases 4 / 5, any
   other 6 and a coin throw of 7 / 8 (one of two free ones by a coin throw). The disease's record (gm_GetDisease)
   gives its severity util_Random(range); a severity above 0 is written into the disease's bit field (a field
   delta of v02c) and costs severity * the record's cost health (gm_AddHealth), the health left stored in *health
   when given. Returns the disease kind, 0 when none was caught. */
int he_CatchMeetingDisease(AICHAR *ch, float chance, int kind, float *health) {
  unsigned int bits, delta;
  GMDISEASE d;
  int a, b, n, sev, cost;
  float res;

  a = 0;
  b = 0;
  if (!(util_RandomF() >= chance)) {
    if (kind == 2) {
      if ((ch->ailments & 0xf0) == 0)
        a = 2;
      if ((ch->ailments & 0xf00) == 0)
        b = 3;
    } else if (kind == 1) {
      if ((ch->ailments & 0x3000) == 0)
        a = 4;
      if ((ch->ailments & 0x1c000) == 0)
        b = 5;
    } else {
      if ((ch->ailments & 0xe0000) == 0)
        a = 6;
      b = util_Random(2) ? 7 : 8;
      if ((ch->ailments & 0x1800000) != 0 && b == 8)
        b = 0;
      if ((ch->ailments & (7 << 0x14)) != 0 && b == 7)
        b = 0;
    }
    n = a;
    if (a != 0) {
      if (b != 0 && util_Random(2) == 0)
        n = b;
    } else {
      if (b == 0)
        return 0;
      n = b;
    }
    bits = ch->ailments;
    if (gm_GetDisease(n, &d) == 0)
      return n;
    sev = util_Random(d.range);
    cost = (int)(sev * d.cost);
    if (sev == 0)
      return n;
    if (n == 2)
      bits ^= ((sev << 4) ^ bits) & 0xf0;
    else if (n == 3)
      bits ^= ((sev << 8) ^ bits) & 0xf00;
    else if (n == 4)
      bits ^= ((sev << 0xc) ^ bits) & 0x3000;
    else if (n == 5)
      bits ^= ((sev << 0xe) ^ bits) & 0x1c000;
    else if (n == 6)
      bits ^= ((sev << 0x11) ^ bits) & 0xe0000;
    else if (n == 7)
      bits ^= ((sev << 0x14) ^ bits) & (7 << 0x14);
    else if (n == 8)
      bits ^= ((sev << 0x17) ^ bits) & 0x1800000;
    else if (n == 9)
      bits ^= ((sev << 0x19) ^ bits) & 0x1e000000;
    delta = bits;
    cm_BeginFieldBlock(ch, ch->netId);
    cm_AddFieldDelta(4, 1, 0x2c, &delta);
    cm_SendFieldDeltas();
    res = gm_AddHealth(ch->id, -cost);
    if (health != 0)
      *health = res;
    return n;
  }
  return 0;
}
/* 0x572310, the disease spread of a meeting (the meeting event 0x90's run handler calls it): around the building
   b (it needs its 3D object) every other building of a kind in the meeting mask (the kinds 1, 2, 4, 8, 0xa, 0xe,
   0x12 .. 0x16, 0x1f and 0x20) with an owner who is not the player and an object within the radius (radius kind 2:
   1500, 1: 800, else 400) is visited; each character of the round's quarter (netId & 3 == group: the meeting
   passes its round AIJOB.meetingRounds) who works there (bld:
   mode 3), lives there (bld2: mode 2) or owns it (mode 1) gets the disease lottery he_CatchMeetingDisease of the
   kind group `kind` with the chance (1 - dist / radius) * 0.5 + 0.25. A disease caught by a worker is reported as
   the owner's character illness (he_CharIllness); one caught by a player owner (kind 6 / 7) is told to it (the
   text 0x163c with the disease's name 0x1632 + kind). The positions are three 16-byte vectors as the original's
   frame shows (0x844: the text, five words, three D3VECTOR4). */
void he_SpreadMeetingDisease(AIBLD *b, int radiusKind, int kind, int group) {
  char text[0x800];
  float lim, dist, f, len;
  D3VECTOR4 pos, at, d;
  unsigned int lo, hi;
  int i, n, v, mode;
  AIBTYPE *bt;
  AIBLD *rec;
  AICHAR *owner, *ch;
  D3OBJECT *o;

  if (b->object == 0)
    return;
  if (radiusKind == 2)
    lim = 1500.0f;
  else if (radiusKind == 1)
    lim = 800.0f;
  else
    lim = 400.0f;
  o = b->object;
  pos.x = (o->pos.x);
  pos.y = (o->pos.y);
  pos.z = (o->pos.z);
  for (n = 0; n < 0x100; n++) {
    rec = &ai_lpBuildings[n];
    lo = 0;
    bt = &ai_BTypesPtr[rec->type];
    hi = 0;
    if ((unsigned char)bt->kind > 0x1f)
      hi = 1 << ((unsigned char)bt->kind - 0x20);
    else
      lo = 1 << (unsigned char)bt->kind;
    if (rec->owner == 0xffff || rec->owner == ai_PlayerChar->id)
      continue;
    if (rec->object == 0)
      continue;
    if ((lo & MEETING_KINDS_LO) == 0 && (hi & MEETING_KINDS_HI) == 0)
      continue;
    o = rec->object;
    at.x = (o->pos.x);
    at.y = (o->pos.y);
    at.z = (o->pos.z);
    d.x = pos.x - at.x;
    d.y = pos.y - at.y;
    d.z = pos.z - at.z;
    owner = &ai_Chars[rec->owner];
    len = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
    if ((dist = len) > lim)
      continue;
    for (i = 0; i < 0x300; i++) {
      ch = &ai_Chars[i];
      if (ch->id == 0xffff || ch->kind >= 0xa || (int)(ch->netId & 3) != group)
        continue;
      if (ch->bld != 0 && ch->bld == rec)
        mode = 3;
      else if (ch->bld2 != 0 && ch->bld2 == rec)
        mode = 2;
      else if (owner == ch)
        mode = 1;
      else
        continue;
      v = he_CatchMeetingDisease(ch, (1.0f - dist / lim) * 0.5f + 0.25f, kind,
                                 &f);
      if (v != 0) {
        if (mode == 3)
          he_CharIllness(0, ch, owner, rec, v, f);
        else if (mode == 1 && (ch->kind == AICHAR_PLAYER || ch->kind == AICHAR_NETPLAYER)) {
          txt_Format(text, TXT_NEV_SPIELER_KRANK,
                     v + TXT_NEV_ARBEITER_KRANK_TOD);
          he_ShowNews(ch->netId, -1, text, 0, 0x5f7, "");
        }
      }
    }
  }
}
/* 0x5725b0, the run handler of the meeting event 0x90: a stage -2 / -1 frees the event (and continues, as in the
   original); paused (AIJOB.opts bit 4) -> nothing; the due clock (AIJOB.end) = now; a missing building (AIJOB.meetingBld,
   gm_BuildQuery 0x501190) tells the client -1 (cm_SendExSetHE 0x4c4c60); a stage other than 0 does nothing; stage 0 with
   fewer than 4 rounds holds one (he_SpreadMeetingDisease 0x572310 on the radius / kind / rounds, the due clock + 0x1e
   minutes, rounds + 1, tells the client 0); else stage -1, the due clock + 0x16 hours and the client -1 */
void he_RunMeeting(AIJOB *e) {
  AIJOB *p = e;
  AIBLD *bld;

  if (e->stage == -2 || e->stage == -1)
    he_FreeEvent(e);
  if (e->opts & 4)
    return;
  e->end = ai_Time_rec;
  bld = gm_BuildQuery(1, 1, p->meetingBld);
  if (bld == 0) {
    cm_SendExSetHE(-1, e);
    return;
  }
  if (e->stage != 0)
    return;
  if (p->meetingRounds < 4) {
    he_SpreadMeetingDisease(bld, p->meetingRadius, p->meetingKind,
                            p->meetingRounds);
    gm_AddTime(&e->end, 0, 0x1e, 0);
    p->meetingRounds = p->meetingRounds + 1;
    cm_SendExSetHE(0, e);
    return;
  }
  e->stage = -1;
  gm_AddTime(&e->end, 0x16, 0, 0);
  cm_SendExSetHE(-1, e);
}
/* 0x5726a0, the alloc of the meeting scene event 0x91: stage 0 */
void he_AllocMeetingScene(AIJOB *e) { e->stage = 0; }
/* 0x5726b0, the run of the event 0x91 (the meeting scene object): while the partner event 0x90 (he_FindEvent) is
   active and the building (gm_BuildQuery, the event's from) has a scene object, it keeps the scene object the event
   holds (evt_FindById, its tag 0x66675073 and the building id) or loads the big / middle / small NEBEL_DES_GRAUENS
   script by the kind (evt_Load), marks it, selects the scene (d3if_SelectScene), raises the building's position 500
   (d3_PointToWorld) and runs the script with it (evt_RunScriptArgs), then keeps the script's id; without them it
   stops the old object (evt_Stop) and frees the event (he_FreeEvent) */
void he_RunMeetingScene(AIJOB *e) {
  AIJOB *m = e;
  AIJOB *other;
  AIBLD *bld;
  D3OBJECT *o;
  EVTSCRIPT *obj;
  D3VECTOR4 p; /* the engine's padded vector (the original's frame is 0x10) */
  int scene;

  other = he_FindEvent(1, 1, m->meetScenePartner);
  bld = gm_BuildQuery(1, 1, e->from);
  if (bld != 0 && bld->object != 0 && other != 0 && other->stage != -2 &&
      other->stage != -1) {
    if (m->meetSceneObj != -1) {
      obj = evt_FindById(m->meetSceneObj);
      if (obj != 0) {
        if (obj->tag[0] == HE_MEET_MARK && obj->tag[1] == e->from)
          return;
        m->meetSceneObj = -1;
      }
    }
    if (m->meetSceneKind == 2)
      obj = evt_Load("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_GROSS.esc");
    else if (m->meetSceneKind == 1)
      obj =
          evt_Load("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_MITTEL.esc");
    else
      obj = evt_Load("LOCATIONS\\NEKROMANTENTURM\\NEBEL_DES_GRAUENS_KLEIN.esc");
    if (obj == 0)
      return;
    obj->tag[0] = HE_MEET_MARK;
    obj->tag[1] = e->from;
    scene = d3_CurrentScene;
    d3if_SelectScene(0, 1);
    o = bld->object;
    d3_PointToWorld(o, &o->pos, &p.v);
    p.y += 500.0f;
    evt_RunScriptArgs(obj, 3, (int)p.x, (int)p.y, (int)p.z);
    obj->group = 0;
    d3if_SelectScene(scene, 1);
    m->meetSceneObj = obj->id;
    return;
  }
  obj = evt_FindById(m->meetSceneObj);
  if (obj != 0 && obj->tag[0] == HE_MEET_MARK && obj->tag[1] == e->from) {
    scene = d3_CurrentScene;
    d3if_SelectScene(0, 1);
    evt_Stop(obj);
    d3if_SelectScene(scene, 1);
  }
  he_FreeEvent(e);
}
/* 0x572860, the alloc of the plunder offer / grave lease events 0x8b and 0x92: the due clock (AIJOB.end) = now; an
   hour (AIJOB.end.hour) at 0x17 (23:00) or later -> the due clock + 0x18 hours with the hour set to 0xc (noon), else
   the due clock + 6 hours; stage 0 */
void he_AllocPlunderOfferLease(AIJOB *e) {

  e->end = ai_Time_rec;
  if (e->end.hour >= 0x17) {
    gm_AddTime(&e->end, 0x18, 0, 0);
    e->end.hour = 0xc;
  } else
    gm_AddTime(&e->end, 6, 0, 0);
  e->stage = 0;
}

void ai_ShowGraveOrderExtended(struct AICHAR *param_1, struct AICHAR *param_2,
                               int param_3, int param_4, int param_5,
                               int param_6); /* 0x5a97e0 */
void ai_ShowGraveOrderCancelled(struct AICHAR *param_1, struct AICHAR *param_2,
                                int param_3, int param_4); /* 0x5a9880 */
void he_AnswerGraveLease(struct AIJOB *ev); /* 0x5728d0 */
void he_ExamCancelled(struct AIJOB *ev);    /* 0x5729c0 */

/* 0x5728d0, the answer of the grave lease offer event 0x92 (the run handler 0x572a50 calls it with the event): when
   the building (+0xac) is a graveyard (ai_BTypesPtr kind 0x1d), it extends the lease of the character (+0xc) on it
   (gv_OrderExtendGrave: size +0xb0, entry +0xb4, years +0xbc, price +0xb8); when that character is not the building's
   owner and its kind is 6 / 7, the owner is told (ai_ShowGraveOrderExtended with the size's sale share of the price) */
void he_AnswerGraveLease(AIJOB *e) {
  AIJOB *l = e;
  AIBLD *bld;
  AICHAR *per;
  int n;

  bld = gm_BuildQuery(1, 1, l->graveLeaseBld);
  if (bld == 0 || ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return;
  per = gm_FindChar(e->netId);
  if (per == 0)
    return;
  gv_OrderExtendGrave(per, bld, l->graveSize, l->graveEntry, l->graveLeaseYears,
                      l->graveLeasePrice);
  if (per == &ai_Chars[bld->owner])
    return;
  if (ai_Chars[bld->owner].kind != AICHAR_PLAYER && ai_Chars[bld->owner].kind != AICHAR_NETPLAYER)
    return;
  n = (int)((float)l->graveLeasePrice * gv_SaleShares[l->graveSize]);
  ai_ShowGraveOrderExtended(&ai_Chars[bld->owner], per, (int)bld, l->graveSize,
                            l->graveLeasePrice, n);
}
/* 0x5729c0, the master exam cancelled (the answer "no" of the exam window, its due time over): when the
   answer's building (0x501190 (1, 1, bldId)) is of the kind 0x1d (a graveyard), the grave order is freed
   (0x4f0900 (0, building, graveSize, graveEntry)) and the owner of the building is told of the character
   (0x5a9880 (the owner record, the character, the building, graveSize)) */

void he_ExamCancelled(AIJOB *e) {
  AIBLD *bld = gm_BuildQuery(1, 1, e->bldId);
  AICHAR *per;

  if (bld == 0 || ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return;
  gv_OrderSetGraveHolder(0, bld, e->graveSize, e->graveEntry);
  per = gm_FindChar(e->netId);
  if (per != 0)
    ai_ShowGraveOrderCancelled(&ai_Chars[bld->owner], per, (int)bld,
                               e->graveSize);
}
/* 0x572a50, the run handler of the grave lease offer 0x92 (gv_GraveyardTurn posts it to the player whose grave lease
   runs out; its words over AIJOB's union are AIJOB.graveLease*): stage -2 releases the event bar slot and frees the
   event. Stage 0 opens the offer window ("Berufe\Messagebox_Meisterpruefung") with the text 0x411c (the price) and
   the voice "_NACHRICHTEN_FRIEDHOF_07", stage 1; a window that could not be opened frees the event. Stage 1: past
   the due time the lease ends (he_ExamCancelled frees the grave); without the window back to stage 0; a click on
   its button 0 extends the lease (he_AnswerGraveLease), on button 1 refuses it; either ends the event. */
void he_RunGraveLease(AIJOB *ev) {
  AIJOB *l = ev;
  int id;

  if (ev->stage == -2) {
    if (ev->slot != 0)
      he_ReleaseSlot(ev);
    he_FreeEvent(ev);
    return;
  }
  switch (ev->stage) {
  case 0:
    if (ev->slot == 0)
      he_OpenEventSlot(ev, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
    if (ev->slot == 0) {
      he_FreeEvent(ev);
      return;
    }
    d2_CentreViewWindows(ev->slot->win);
    d2_SetForm(ev->slot->win, 0);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_RENT_LONGER, l->graveLeasePrice);
    snd_QueueVoice(-7, 0, "_NACHRICHTEN_FRIEDHOF_07", -1, 0);
    ev->stage = 1;
    return;
  case 1:
    if (gm_CompareTime(&ai_Time_rec, &ev->end) > 0) {
      he_ExamCancelled(ev);
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
      break;
    }
    if (ev->slot == 0) {
      ev->stage = 0;
      return;
    }
    if (gfx_ClickedForm != ev->slot->win)
      return;
    id = d2_ClickId;
    if (id == -1)
      return;
    if (id == D2CLICK_TEXT) {
      he_AnswerGraveLease(ev);
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
      return;
    }
    if (id == 1) {
      he_ExamCancelled(ev);
      he_ReleaseSlot(ev);
      he_FreeEvent(ev);
    }
    return;
  }
}

/* 0x572b90, the alloc of the graveyard workers event 0x93: the due clock (AIJOB.end) = now, set to 6:00 (gm_SetTime
   0x4fe1e0); the second clock (AIJOB.clock60) = the due clock */
void he_AllocGraveyardWorkers(AIJOB *e) {

  e->end = ai_Time_rec;
  gm_SetTime(&e->end, 6, 0, 0);
  e->clock60 = e->end;
}

/* 0x572bf0, the run handler of the graveyard workers' event 0x93 (alloc 0x572b90, first due at 6:00), a four-stage
   cycle over every graveyard building (gm_BuildQuery (1, 5, 0x1d)): -2 / -1 free the event. Stage 0, for each owned
   graveyard: its workers (the characters whose bld is it) are tested against 0.75 + 0.0025 * the building's skill
   0x15; one above it whose job is 4 / 0x8c / 0x8d and who is not player-led (flags1b4 bit 0) ends that job
   (ai_EndCharExtra (.., 1)); one below it and above 0.5, without a job, whose owner's opinion of him beats
   -random(0x4a), gets the message 0x94 (to the event's character, from the building, arg[0] his netId). Stage 1,
   for each graveyard: its player-led workers of the job 0 / 4 / 0x8c / 0x8d other than the master (gm_FindCharacterByMaster)
   end their job (ai_EndCharExtra (.., 0)) above 0.75, or below it when the master is player-led and the worker has a
   model. Both stages are due again in 20 + random(20) minutes, the stages 2 and 3 in 30 minutes (3 back to 0).
   While a graveyard has no owner (0xffff) stage 0 never takes the next one: the original's loop is written so. */
void he_RunGraveyardWorkers(AIJOB *e) {
  AICHAR *chars[0x20];
  AIBLD *bld;
  AICHAR *ch, *master;
  float r, chance;
  int i, n, v;

  switch (e->stage) {
  case 0:
    bld = gm_BuildQuery(1, 5, gt_FRIEDHOF);
    while (bld != 0) {
      if (bld->owner != 0xffff) {
        chance = (float)gm_BuildingSkill(bld, 0x15, 1) * 0.0025f;
        n = 0;
        for (ch = ai_Chars; (intptr_t)ch < (intptr_t)&ai_Chars[768]; ch++) {
          if (ch->id != 0xffff && ch->bld == bld)
            chars[n++] = ch;
        }
        i = 0;
        if (n > 0) {
          AIMSG msg;

          chance += 0.75f;
          while (i < n) {
            r = util_RandomF();
            if (r > chance) {
              ch = chars[i];
              if (!(ch->flags1b4 & 1) &&
                  (ch->jobKind == HE_PRODUKTION || ch->jobKind == HE_MEISTER_PRODUKTION ||
                   ch->jobKind == HE_GRABPFLEGE))
                ai_EndCharExtra(ch, 1);
            } else if (r > 0.5) {
              ch = chars[i];
              if (ch->job == 0) {
                v = gm_Opinion(bld->owner, ch->id);
                if (-util_Random(0x4a) < v) {
                  memset(&msg, 0, sizeof(msg));
                  msg.type = HE_FRIEDHOF_DIEBSTAHL;
                  msg.to = e->chr;
                  msg.fromId = bld->id;
                  msg.time = ai_Time_rec;
                  msg.flags = 1;
                  msg.arg[0] = ch->netId;
                  cm_SendLongMessage(&msg);
                }
              }
            }
            i++;
          }
        }
        bld = gm_BuildNext();
      }
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x14 + util_Random(0x14), 0);
    e->stage++;
    break;
  case 1:
    for (bld = gm_BuildQuery(1, 5, gt_FRIEDHOF); bld != 0; bld = gm_BuildNext()) {
      n = 0;
      master = gm_FindCharacterByMaster(bld);
      for (ch = ai_Chars; (intptr_t)ch < (intptr_t)&ai_Chars[768]; ch++) {
        if (ch->id != 0xffff && ch->bld == bld)
          chars[n++] = ch;
      }
      gm_BuildingSkill(bld, 0x15, 1);
      for (i = 0; i < n; i++) {
        ch = chars[i];
        if (!(ch->flags1b4 & 1))
          continue;
        if (ch->jobKind != HE_PRODUKTION && ch->jobKind != HE_MEISTER_PRODUKTION && ch->jobKind != HE_GRABPFLEGE &&
            ch->jobKind != 0)
          continue;
        if (master != 0 && master == ch)
          continue;
        if (util_RandomF() > 0.75f ||
            (master != 0 && (master->flags1b4 & 1) && ch->scene != 0))
          ai_EndCharExtra(ch, 0);
      }
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x14 + util_Random(0x14), 0);
    e->stage++;
    break;
  case 2:
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x1e, 0);
    e->stage++;
    break;
  case 3:
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0x1e, 0);
    e->stage = 0;
    break;
  case -2:
  case -1:
    he_FreeEvent(e);
    break;
  }
}
#ifdef REGUILD_TARGET_tl
/* tl:0x5615d0, he_c.c's he_AllocDueIsStart (exe 0x55e3a0) at this place in the TL: the due clock is the start clock */
void he_AllocDueIsStart(AIJOB *ev) { ev->end = ev->start; }
#endif
/* 0x572fd0, the run handler of the graveyard worker's theft 0x94 (he_RunGraveyardWorkers posts its message for a
   worker without a job whose owner's opinion beat a random draw; arg[0], here AIJOB.graveTheftWorker, is his netId):
   -2 / -1 free the event. Stage 0: a missing worker or one without a building ends it, and so does an owner's
   opinion of him above -26. Else one object of the building's store (the object 0x2a, else 0x116 in its object
   list) is picked at random and sold away (cm_SendExSellObject (-1, the store, its good, 1, ai_OwnPlayer, 0)), the
   player of the event is told (the text 0x414b with 0x229, the building and the good's name 0x9a8 + 2 * good, their
   order by the language; the voice "_NACHRICHTEN_FRIEDHOF_06", the quick jump to the building's main object), and
   the event is freed. "Theft" is a reasoned guess from the sale to nobody and the news. */
void he_RunGraveyardTheft(AIJOB *ev) {
  AIJOB *t = ev;
  AICHAR *per;
  AIBLD *bld;
  AIOBJ *store, *main, *obj;
  int n;
  AIOBJ *objs[0x20];
  char text[0x400];

  switch (ev->stage) {
  case -2:
  case -1:
    he_FreeEvent(ev);
    return;
  case 0:
    break;
  default:
    return;
  }
  per = gm_FindChar(t->graveTheftWorker);
  if (per == 0) {
    he_FreeEvent(ev);
    return;
  }
  bld = per->bld;
  if (bld == 0) {
    he_FreeEvent(ev);
    return;
  }
  if (gm_Opinion(bld->owner, per->id) > -0x1a) {
    he_FreeEvent(ev);
    return;
  }
  store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE);
  if (store == 0)
    store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE_ALLGEMEIN);
  main = gm_BuildingMainObject(bld);
  if (store == 0)
    goto done;
  n = 0;
  memset(objs, 0, sizeof objs);
  obj = gm_Query(store->list, 1, 5);
  while (obj != 0) {
    objs[n++] = obj;
    obj = gm_QueryNext();
  }
  if (n == 0)
    goto done;
  obj = objs[util_Random(n)];
  if (obj == 0)
    goto done;
  gm_GoodsPrice(obj->id, ai_OwnPlayer);
  cm_SendExSellObject(-1, store->objId, obj->id, 1, ai_OwnPlayer, 0);
  switch (ls_GetLanguage()) {
  case 0:
  case 2:
    txt_Format(text, TXT_NEV_GEHILFE_DIEBSTAHL, TXT_PERSONAL_MAENNLICH + 28, per->bld,
               obj->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    break;
  case 1:
    txt_Format(text, TXT_NEV_GEHILFE_DIEBSTAHL, TXT_PERSONAL_MAENNLICH + 28, obj->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME,
               per->bld);
    break;
  }
  he_MessageBoxQuickjump(ai_Chars[ev->chr].netId, -1, text, 0, 0x5f2, bld->id,
                         main->objId, 0, "_NACHRICHTEN_FRIEDHOF_06");
done:
  he_FreeEvent(ev);
}
/* 0x573200, 1 when a graveyard work is pending on a grave: an event of the type 0x8d (the work ai_StartBuildingWork
   posts) of the building bld (its id, the event's search key) whose grave care words (AIJOB.graveCareSize / entry)
   are the grave's size (list) and its index in that list */
int he_HasGraveWork(AIBLD *bld, int size, int index) {
  AIJOB *g;
  AIJOB *ev;

  ev = he_FindEvent(2, 3, bld->id, 0, HE_GRABPFLEGE);
  while (ev != 0) {
    g = ev;
    if (g->graveCareSize == size && g->graveCareEntry == index)
      return 1;
    ev = he_NextEvent();
  }
  return 0;
}
