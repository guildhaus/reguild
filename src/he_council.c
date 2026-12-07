/* he_council: the functions 0x00573260..0x005733c0 of the original, split from he_b
   unit 0x00573260..0x005733c0, named by guess; boundaries in decl/text.dcl */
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
#include "he_council.h"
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
typedef union HESOLDMSG { /* the data of the sys message 4 he_RunSale sends: an hour from now as AITIME, of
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
  0x68427244 /* 'DrBh': he_RunBard's mark of the bard's script (EVTSCRIPT.tag[0]) */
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
  0x66675073 /* the meeting scene's mark (event 0x91: EVTSCRIPT.tag[0], the building id in tag[1]) */

/* dcp unit split: the declarations of he before the moved functions */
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
void ai_ShowTavernHelperNews(struct AICHAR *param_1, struct AICHAR *param_2,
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

/* dcp unit split: the declarations of he_b before the moved functions */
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
void ai_HauntingText(struct AICHAR *param_1, struct AICHAR *param_2,
                     struct AITIME *param_3); /* 0x5a9910 */
void ai_TellGraveWorkSuccess(struct AICHAR *param_1); /* 0x5a9990 */
void ai_TellGraveWorkFailure(struct AICHAR *param_1); /* 0x5a99e0 */
void ai_GraveyardMessage(struct AICHAR *to, struct AICHAR *worker,
                         struct AICHAR *other, int detail); /* 0x5a9a30 */
void ai_GraveyardMessagePlain(struct AICHAR *param_1, struct AICHAR *param_2,
                              struct AICHAR *param_3); /* 0x5a9af0 */
void he_PlunderTakePrice(int *a, AICHAR *c);      /* 0x570bf0 */
void he_PlunderFailNews(int *a, AICHAR *c);       /* 0x570c70 */
void ai_ShowGraveOrderExtended(struct AICHAR *param_1, struct AICHAR *param_2,
                               int param_3, int param_4, int param_5,
                               int param_6); /* 0x5a97e0 */
void ai_ShowGraveOrderCancelled(struct AICHAR *param_1, struct AICHAR *param_2,
                                int param_3, int param_4); /* 0x5a9880 */
void he_AnswerGraveLease(struct AIJOB *ev); /* 0x5728d0 */
void he_ExamCancelled(struct AIJOB *ev);    /* 0x5729c0 */
void he_AllocCouncil(struct AIJOB *ev); /* 0x573280 */
void he_RunCouncil(struct AIJOB *ev);   /* 0x5732d0 */

/* dcp unit split: the definitions of he_b the functions of he_council use */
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
void he_AllocHaunting(AIJOB *e);
void he_RunHaunting(AIJOB *e);
void he_AllocDecay(AIJOB *e);
void he_RunDecay(AIJOB *e);
void he_AllocPlunder(AIJOB *e);
void he_RunPlunder(AIJOB *e);
void he_PlunderTakePrice(int *a, AICHAR *c);
void he_PlunderFailNews(int *a, AICHAR *c);
void he_RunPlunderOffer(AIJOB *e);
void he_AllocMasterWork(AIJOB *e);
void he_RunMasterWork(AIJOB *e);
void he_AllocGraveCare(AIJOB *e);
void he_RunGraveCare(AIJOB *e);
void he_AllocDeathDue(AIJOB *e);
void he_RunDeathDue(AIJOB *e);
void he_AllocGraveTraining(AIJOB *e);
void he_RunGraveTraining(AIJOB *e);
void he_AllocMeeting(AIJOB *e);
void he_RunMeeting(AIJOB *e);
void he_AllocMeetingScene(AIJOB *e);
void he_RunMeetingScene(AIJOB *e);
void he_AllocPlunderOfferLease(AIJOB *e);
void he_AnswerGraveLease(AIJOB *e);
void he_ExamCancelled(AIJOB *e);
void he_RunGraveLease(AIJOB *ev);
void he_AllocGraveyardWorkers(AIJOB *e);
void he_RunGraveyardWorkers(AIJOB *e);
void he_RunGraveyardTheft(AIJOB *ev);

/* 0x573260, registers the event type 0xa2 (called by 0x53d4b0): the pair (0x573280, 0x5732d0); 0 = ok, 1 = a registration failed */
int he_RegisterEventTypeA2(void) {
  return he_SetEventHandlers(0xa2, he_AllocCouncil, he_RunCouncil) != 0;
}
/* 0x573280, the alloc of the event 0xa2 (the daily Hanseatic League politics): nothing while paused (AIJOB.opts & 4) or
   while the hour (ai_Time_rec.hour) is 0xa or less; else the due clock AIJOB.end = now + 24 hours (0x4fe140), its hour 0xa,
   minute and second 0, stage 0 */

void he_AllocCouncil(AIJOB *e) {

  if (e->opts & 4)
    return;
  if (ai_Time_rec.hour <= 0xa)
    return;
  gm_AddTime(&e->end, 0x18, 0, 0);
  e->end.hour = 0xa;
  e->end.min = 0;
  e->end.sec = 0;
  e->stage = 0;
}

void hmt_Update();           /* 0x4ace40, hmt_Update */
void hmt_Begin();            /* 0x4ad0a0, hmt_Begin */
void hmt_Election();         /* 0x4ad1c0, hmt_Election */
void hmt_ClearOffices(void); /* 0x4ad510 */
void hmt_DecideElection();   /* 0x4ad580 */

/* 0x5732d0, the run of the event 0xa2 (the daily Hanseatic League politics): nothing while paused (AIJOB.opts & 4); the
   stage 0 .. 4 picks the step, each schedules the next state with 0x4c4c60: 0 hmt_Update and +2 hours, 1 hmt_Begin and
   +2 hours, 2 hmt_Election and the time of day 0x16 (0x4fe1e0), 3 hmt_ClearOffices and the time of day 6:05 with the day +1,
   4 hmt_DecideElection and the time of day 0xa */
void he_RunCouncil(AIJOB *e) {

  if (e->opts & 4)
    return;
  switch (e->stage) {
  case 0:
    hmt_Update();
    gm_AddTime(&e->end, 2, 0, 0);
    cm_SendExSetHE(1, e);
    return;
  case 1:
    hmt_Begin();
    gm_AddTime(&e->end, 2, 0, 0);
    cm_SendExSetHE(2, e);
    return;
  case 2:
    hmt_Election();
    gm_SetTime(&e->end, 0x16, 0, 0);
    cm_SendExSetHE(3, e);
    return;
  case 3:
    hmt_ClearOffices();
    gm_SetTime(&e->end, 6, 5, 0);
    e->end.year = e->end.year + 1;
    cm_SendExSetHE(4, e);
    return;
  case 4:
    hmt_DecideElection();
    gm_SetTime(&e->end, 0xa, 0, 0);
    cm_SendExSetHE(0, e);
    return;
  }
}
