/* he_gypsy: the functions 0x005733c0..0x00575860 of the original, split from he_b
   unit 0x005733c0..0x00575860, named by guess; boundaries in decl/text.dcl */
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
#include "he_gypsy.h"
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
void hmt_Update();           /* 0x4ace40, hmt_Update */
void hmt_Begin();            /* 0x4ad0a0, hmt_Begin */
void hmt_Election();         /* 0x4ad1c0, hmt_Election */
void hmt_ClearOffices(void); /* 0x4ad510 */
void hmt_DecideElection();   /* 0x4ad580 */
void he_AllocGypsyApproach(struct AIJOB *ev); /* 0x5734b0 */
void he_RunGypsyApproach(struct AIJOB *ev);   /* 0x573580 */
void he_AllocGypsyCurse(struct AIJOB *ev);    /* 0x573f20 */
void he_RunGypsyCurse(struct AIJOB *ev);      /* 0x573fb0 */
void he_AllocGypsySlowdown(struct AIJOB *ev); /* 0x574060 */
void he_RunGypsySlowdown(struct AIJOB *ev);   /* 0x5740d0 */
void he_AllocTrialScene(struct AIJOB *ev);    /* 0x574120 */
void he_RunTrialScene(struct AIJOB *ev);      /* 0x5743c0 */
void he_AllocMeeting4(struct AIJOB *ev);      /* 0x574550 */
void he_RunCircusShow(struct AIJOB *ev);      /* 0x5748d0 */
void he_AllocPettyLoss(struct AIJOB *ev);     /* 0x575150 */
void he_RunPettyLoss(struct AIJOB *ev);       /* 0x5751e0 */
void he_AllocEventGood(struct AIJOB *ev);     /* 0x575320 */
void he_RunEventGood(struct AIJOB *ev);       /* 0x5753a0 */

/* dcp unit split: the definitions of he_b the functions of he_gypsy use */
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
void he_AllocCouncil(AIJOB *e);
void he_RunCouncil(AIJOB *e);

/* 0x5733c0, registers the event types 0x9d .. 0xa1, 0xa3 and 0xa4 (called by 0x53d4b0): the pairs
   (he_AllocGypsyApproach, he_RunGypsyApproach), (he_AllocGypsyCurse, he_RunGypsyCurse),
   (he_AllocGypsySlowdown, he_RunGypsySlowdown), (he_AllocTrialScene, he_RunTrialScene),
   (he_AllocMeeting4, he_RunCircusShow), (he_AllocPettyLoss, he_RunPettyLoss) and (he_AllocEventGood, he_RunEventGood),
   then the type text 0x50f of 0xa1 (0x52b350); 0 = ok, 1 = a registration failed */
int he_RegisterEventTypes9d(void) {
  if (he_SetEventHandlers(0x9d, he_AllocGypsyApproach, he_RunGypsyApproach) ==
      0) {
    if (he_SetEventHandlers(0x9e, he_AllocGypsyCurse, he_RunGypsyCurse) == 0) {
      if (he_SetEventHandlers(0x9f, he_AllocGypsySlowdown,
                              he_RunGypsySlowdown) == 0) {
        if (he_SetEventHandlers(0xa0, he_AllocTrialScene, he_RunTrialScene) ==
            0) {
          if (he_SetEventHandlers(0xa1, he_AllocMeeting4, he_RunCircusShow) ==
              0) {
            if (he_SetEventHandlers(0xa3, he_AllocPettyLoss, he_RunPettyLoss) ==
                0) {
              if (he_SetEventHandlers(0xa4, he_AllocEventGood,
                                      he_RunEventGood) == 0) {
                sv_RegisterActivity(0xa1, 0, 0, 0x50f, -1);
                return 0;
              }
            }
          }
        }
      }
    }
  }
  return 1;
}
/* 0x5734b0, the alloc of the gypsy event 0x9d: stage 0; nothing while paused (AIJOB.opts & 4); both clocks AIJOB.start /
   AIJOB.end = now; the gypsy figure AIJOB.gypsyFigure (gm_FindChar): without one the event is scheduled with -1; else gv_Accuse
   (0x1c, 1, the player's netId AIJOB.netId, the figure's netId, the id of the figure's building AIBLD.bld2 ? its id : -1) and
   the handler scheduled with 0 */

void he_AllocGypsyApproach(AIJOB *e) {
  AIJOB *g = e;
  AICHAR *per;
  AIBLD *b;
  int x;

  e->stage = 0;
  if (e->opts & 4)
    return;
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  per = gm_FindChar(g->gypsyFigure);
  if (per == 0) {
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
  b = per->bld2;
  x = b != 0 ? b->id : -1;
  gv_Accuse(0x1c, 1, e->netId, per->netId, x);
  e->exSlot = cm_SendExSetHE(0, e);
}

void he_GypsyApproach(struct AICHAR *pl, struct AICHAR *per,
                      int a);        /* 0x5736d0 */
void he_GypsyFee(AICHAR *pl, int a); /* 0x573e30 */

/* 0x573580, the run of the event 0x9d: -2 / -1 free; nothing while paused or while the pending handle AIJOB.exSlot is not done
   (0x4c3ae0); then exSlot = -1, the due clock AIJOB.end = now, the figure AIJOB.gypsyFigure (0x505df0) and the player record
   ai_Chars[e->chr] (0x770b80) must exist (else scheduled with -1): stage 0 calls he_GypsyApproach (player, figure, the
   approach) and retries in 24 hours with the hour 6 and the minute 15 * random (4) + 5; stage 1 calls he_GypsyFee (player,
   the approach) and schedules -1 */
void he_RunGypsyApproach(AIJOB *e) {
  AIJOB *g = e;
  AICHAR *per, *pl;

  if (e->stage == -1 || e->stage == -2) {
    he_FreeEvent(e);
    return;
  }
  if (e->opts & 4)
    return;
  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == 0)
    return;
  e->exSlot = -1;
  e->end = ai_Time_rec;
  per = gm_FindChar(g->gypsyFigure);
  if (per == 0 || ai_Chars[e->chr].id == 0xffff) {
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
  pl = &ai_Chars[e->chr];
  switch (e->stage) {
  case 0:
    he_GypsyApproach(pl, per, g->gypsyApproach);
    gm_AddTime(&e->end, 0x18, 0, 0);
    e->end.hour = 6;
    e->end.min = util_Random(4) * 0xf + 5;
    e->exSlot = cm_SendExSetHE(1, e);
    return;
  case 1:
    he_GypsyFee(pl, g->gypsyApproach);
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  }
}

void he_GypsyDisease(AICHAR *pl, AICHAR *per);     /* 0x573760 */
void he_GypsyRumour(AICHAR *pl, AICHAR *per);      /* 0x573820 */
void he_GypsyWorkerQuits(AICHAR *pl, AICHAR *per); /* 0x573970 */
void he_GypsySwapSkills(AICHAR *pl, AICHAR *per);  /* 0x573ae0 */
void he_GypsyCurse(AICHAR *pl, AICHAR *per);       /* 0x573c20 */
void he_GypsySlowdown(AICHAR *pl, AICHAR *per);    /* 0x573d30 */

/* 0x5736d0, dispatches the approach +0xac `a` of the event 0x9d: 0 0x573760, 1 0x573820, 2 0x573970, 3 0x573ae0, 4 0x573c20, else 0x573d30 */
void he_GypsyApproach(AICHAR *pl, AICHAR *per, int a) {
  if (a == 0)
    he_GypsyDisease(pl, per);
  else if (a == 1)
    he_GypsyRumour(pl, per);
  else if (a == 2)
    he_GypsyWorkerQuits(pl, per);
  else if (a == 3)
    he_GypsySwapSkills(pl, per);
  else if (a == 4)
    he_GypsyCurse(pl, per);
  else
    he_GypsySlowdown(pl, per);
}
/* 0x573760, the approach 0 of the event 0x9d (he_GypsyApproach): the character per catches a disease (gm_CatchDisease
   draws its kind and health; none caught: nothing), and per's player is told (the news 0x5fb, the text 0x41dd when
   per is the event's own character pl, else 0x41dc, around 0x41de with the disease's name 0x1632 + kind) with the
   voice "_NACHRICHTEN_ZIGEUNER_02" (pl) or "_NACHRICHTEN_ZIGEUNER_01" (another) */
void he_GypsyDisease(AICHAR *pl, AICHAR *per) {
  int kind;
  float health;
  char voice[100];
  char what[0x400];
  char text[0x400];
  int fmt;

  if (gm_CatchDisease(per, &kind, &health) == 0)
    return;
  if (per == pl) {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_02");
  } else {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_01");
  }
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH,
             kind + TXT_NEV_ARBEITER_KRANK_TOD);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, voice);
}
/* 0x573820, the approach 1 of the event 0x9d (he_GypsyApproach): the standing of the character per changes: when he
   holds an office (amt_GetKind of officeKind, its column col other than 0: the district), its opinion of him falls by
   20 + random(16) (amt_ChangeDistrictOpinion); else, when he is not of the kinds 5 / 6 / 7, the opinion of a random
   district 1 + random(3) rises by 20 + random(16); else every other figure of the kinds 5 .. 7 thinks worse of him
   by 20 + random(16) (cm_SendRelations). Then per's player is told (the news 0x5fb, the text 0x41dd when per is the
   event's own character pl, else 0x41dc, around 0x41df). "Rumour" is a reasoned guess from that effect. */
void he_GypsyRumour(AICHAR *pl, AICHAR *per) {
  AMTKIND kind;
  char what[0x400];
  char text[0x400];
  AICHAR *ch;
  int i, delta, district, fmt;

  if (amt_GetKind(per->officeKind, &kind) != 0 && (district = kind.col) != 0) {
    amt_ChangeDistrictOpinion(per, district, -0x14 - util_Random(0x10));
  } else if (per->kind != 6 && per->kind != 7 && per->kind != 5) {
    amt_ChangeDistrictOpinion(per, 1 + util_Random(3),
                              0x14 + util_Random(0x10));
  } else {
    delta = -0x14 - util_Random(0x10);
    for (i = 0, ch = ai_Chars;
         (intptr_t)&ch->kind < (intptr_t)&ai_Chars[768].kind; ch++, i++) {
      if (i == per->id)
        continue;
      if (ch->kind == 6 || ch->kind == 7 || ch->kind == 5)
        cm_SendRelations(per->netId, ch->netId, delta, 1);
    }
  }
  if (per == pl)
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
  else
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH + 1);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, 0);
}
/* 0x573970, the approach 2 of the event 0x9d (he_GypsyApproach): the first worker (kind 0, a building, no jobId) of a
   building per owns is made to quit: the message 0x33 (the worker who quits, its run handler 0x55e1d0) to per from
   that building, arg[0] the worker's netId. Then per's player is told (the news 0x5fb, the text 0x41dd when per is
   the event's own character pl, else 0x41dc, around 0x41e0 with the worker and the building) with the voice
   "_NACHRICHTEN_ZIGEUNER_02" (pl) or "_NACHRICHTEN_ZIGEUNER_01" (another). No such worker: nothing. */
void he_GypsyWorkerQuits(AICHAR *pl, AICHAR *per) {
  AIMSG msg;
  char voice[100];
  char what[0x400];
  char text[0x400];
  AICHAR *ch;
  int i, fmt;

  ch = 0;
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].kind == 0 && ai_Chars[i].bld != 0 &&
        ai_Chars[i].jobId == 0 && ai_Chars[i].bld->owner == per->id) {
      ch = &ai_Chars[i];
      break;
    }
  }
  if (ch == 0)
    return;
  memset(&msg, 0, sizeof(msg));
  msg.type = 0x33;
  msg.to = per->netId;
  msg.fromId = ch->bld->id;
  msg.time = ai_Time_rec;
  msg.flags = 1;
  msg.arg[0] = ch->netId;
  cm_SendLongMessage(&msg);
  if (per == pl) {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_02");
  } else {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_01");
  }
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH + 2, ch->id, ch->bld);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, voice);
}
/* 0x573ae0, the approach 3 of the event 0x9d (he_GypsyApproach): of per's five skills the highest and the lowest (the
   first of each) trade places: the lowest gains their difference, the highest loses it (cm_SendAddSkill); five
   equal skills: nothing. Then per's player is told (the news 0x5fb, the text 0x41dd when per is the event's own
   character pl, else 0x41dc, around 0x41e1 with both skills' names 0x16b7 + index) with the voice
   "_NACHRICHTEN_ZIGEUNER_02" (pl) or "_NACHRICHTEN_ZIGEUNER_01" (another). */
void he_GypsySwapSkills(AICHAR *pl, AICHAR *per) {
  char voice[100];
  char what[0x400];
  char text[0x400];
  int hi, lo, hiIdx, loIdx, i, fmt;

  lo = 0xff;
  hi = -1;
  hiIdx = -1;
  loIdx = -1;
  for (i = 0; i < 5; i++) {
    if (per->skills[i] > hi) {
      hi = per->skills[i];
      hiIdx = i;
    }
    if (per->skills[i] < lo) {
      lo = per->skills[i];
      loIdx = i;
    }
  }
  if (loIdx == hiIdx || loIdx <= -1 || hiIdx <= -1)
    return;
  cm_SendAddSkill(per->netId, loIdx, hi - lo);
  cm_SendAddSkill(per->netId, hiIdx, lo - hi);
  if (per == pl) {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_02");
  } else {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_01");
  }
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH + 3,
             loIdx + TXT_TALENTE, hiIdx + 0x16b7);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, voice);
}
/* 0x573c20, the approach 4 of the event 0x9d (he_GypsyApproach): posts the message 0x9e to per (from -1; arg[0] the
   netId of the event's own character pl, -1 when that is per; arg[1] per's netId), whose event (alloc 0x573f20, run
   0x573fb0) charges per once a day for two days. Then per's player is told (the news 0x5fb, the text 0x41dd when per
   is pl, else 0x41dc, around 0x41e2) with the voice "_NACHRICHTEN_ZIGEUNER_02" (pl) or "_NACHRICHTEN_ZIGEUNER_01"
   (another). "Curse" is a reasoned guess from that effect. */
void he_GypsyCurse(AICHAR *pl, AICHAR *per) {
  AIMSG msg;
  char voice[100];
  char what[0x400];
  char text[0x400];
  int fmt;

  memset(&msg, 0, sizeof(msg));
  msg.type = 0x9e;
  msg.to = per->netId;
  msg.fromId = -1;
  msg.time = ai_Time_rec;
  msg.flags = 1;
  msg.arg[0] = pl == per ? -1 : pl->netId;
  msg.arg[1] = per->netId;
  cm_SendLongMessage(&msg);
  if (per == pl) {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_02");
  } else {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_01");
  }
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH + 4);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, voice);
}
/* 0x573d30, the default approach (5 and up) of the event 0x9d (he_GypsyApproach): posts the message 0x9f to per (from
   -1), whose event (alloc 0x574060, run 0x5740d0) lasts 24 hours; while it exists per's workshops work at 0.9 of
   their rate (he_HasEvent9f). Then per's player is told (the news 0x5fb, the text 0x41dd when per is the event's own
   character pl, else 0x41dc, around 0x41e3) with the voice "_NACHRICHTEN_ZIGEUNER_02" (pl) or
   "_NACHRICHTEN_ZIGEUNER_01" (another). "Slowdown" is a reasoned guess from that effect. */
void he_GypsySlowdown(AICHAR *pl, AICHAR *per) {
  AIMSG msg;
  char voice[100];
  char what[0x400];
  char text[0x400];
  int fmt;

  memset(&msg, 0, sizeof(msg));
  msg.type = 0x9f;
  msg.to = per->netId;
  msg.fromId = -1;
  msg.time = ai_Time_rec;
  msg.flags = 1;
  cm_SendLongMessage(&msg);
  if (per == pl) {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER + 1;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_02");
  } else {
    fmt = TXT_MN_FLUCH_WIRKEN_EVENT_OPFER;
    strcpy(voice, "_NACHRICHTEN_ZIGEUNER_01");
  }
  txt_Format(what, TXT_MN_FLUCH_WIRKEN_EVENT_OPFER_FLUCH + 5);
  txt_Format(text, fmt, what);
  he_ShowNews(per->netId, -1, text, 1, 0x5fb, voice);
}

/* 0x573e30, the second step of the event 0x9d (state 1 of he_RunGypsyApproach): the event's own character pl pays the fee n
   for the approach a (a < 2: 2 + random(2); a == 2: 3 + random(2); a == 3: 3 + random(3); a == 4: 3 + random(4); else
   4 + random(4)): with the money he is charged n (gm_SendMoneyDelta) and told (the news 0x5fa, the text 0x41db with n)
   with the voice "_NACHRICHTEN_ZIGEUNER_00"; without it the approach a strikes himself (he_GypsyApproach (pl, pl, a)).
   "Fee" is a reasoned guess from that effect. */
void he_GypsyFee(AICHAR *pl, int a) {
  char text[0x200];
  int n;

  if (a < 2)
    n = util_Random(2) + 2;
  else if (a == 2)
    n = util_Random(2) + 3;
  else if (a == 3)
    n = util_Random(3) + 3;
  else if (a == 4)
    n = util_Random(4) + 3;
  else
    n = util_Random(4) + 4;
  if (pl->money >= n) {
    gm_SendMoneyDelta(pl->netId, -n);
    txt_Format(text, TXT_MN_FLUCH_WIRKEN_EVENT_TRIBUT, n);
    he_ShowNews(pl->netId, -1, text, 1, 0x5fa, "_NACHRICHTEN_ZIGEUNER_00");
  } else {
    he_GypsyApproach(pl, pl, a);
  }
}
/* 0x573f20, the alloc of the gypsy curse event 0x9e: stage 0, the start and the due clock AIJOB.start / AIJOB.end = now, the
   due clock + 24 hours (0x4fe140), the hour 6 and the minute 5 + random (0x10) */

void he_AllocGypsyCurse(AIJOB *e) {

  e->stage = 0;
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0x18, 0, 0);
  e->end.hour = 6;
  e->end.min = util_Random(0x10) + 5;
}
/* 0x573fb0, the run of the event 0x9e: -2 / -1 free; the stage + 1; the cursed character +0xb0 and the gypsy +0xac
   (gm_FindChar); the cursed one's money +0x194 (n) is taken -n and the gypsy gets n / 2 (at least 2) (gm_SendMoneyDelta);
   while the stage stays below 2 the due clock +0x52 moves 24 hours ahead (gm_AddTime), else the event is freed */

void he_RunGypsyCurse(AIJOB *e) {
  AIJOB *g = e;
  AICHAR *a, *b;
  int n, x;

  if (e->stage == -1 || e->stage == -2) {
    he_FreeEvent(e);
    return;
  }
  e->stage = e->stage + 1;
  a = gm_FindChar(g->curseCursed);
  b = gm_FindChar(g->curseGypsy);
  if (a != 0) {
    n = a->money;
    if (n != 0) {
      gm_SendMoneyDelta(a->netId, -n);
      x = n / 2;
      if (x <= 2)
        x = 2;
      if (b != 0)
        gm_SendMoneyDelta(b->netId, x);
    }
    if (e->stage < 2) {
      gm_AddTime(&e->end, 0x18, 0, 0);
      return;
    }
  }
  he_FreeEvent(e);
}
/* 0x574060, the alloc of the event 0x9f: stage -1, start and end = now, the end clock + 24 hours (gm_AddTime) */

void he_AllocGypsySlowdown(AIJOB *e) {

  e->stage = -1;
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0x18, 0, 0);
}
/* 0x5740d0, the run of the event 0x9f: the stage -2 / -1 (a free record) frees the event */

void he_RunGypsySlowdown(AIJOB *e) {

  if (e->stage == -1 || e->stage == -2)
    he_FreeEvent(e);
}
/* 0x5740f0, 1 when the character `a` has an event of the type 0x9f (he_FindEvent (2, 0, 0x9f, 2, a->id)) */

int he_HasEvent9f(AICHAR *a) { return he_FindEvent(2, 0, 0x9f, 2, a->id) != 0; }
/* 0x574120, the alloc of the event 0xa0: nothing while paused (opts & 4); start and end = now; when gm_AllowAll is set
   the end moves 1 hour ahead, else 24 hours with the hour 0x13 + random (2); the minute 0 and the handler scheduled with 0 */

void he_AllocTrialScene(AIJOB *e) {

  if (e->opts & 4)
    return;
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  if (gm_AllowAll != 0) {
    gm_AddTime(&e->end, 1, 0, 0);
  } else {
    gm_AddTime(&e->end, 0x18, 0, 0);
    e->end.hour = util_Random(2) + 0x13;
  }
  e->end.min = 0;
  e->exSlot = cm_SendExSetHE(0, e);
}

/* 0x5741d0, the curse event 0xa0 the building `a` sent (he_FindEvent (2, 0, 0xa0, 3, a->id): its from id), 0 when none */

AIJOB *ai_FindCurseEvent(AIBLD *a) {
  return he_FindEvent(2, 0, 0xa0, 3, a->id);
}
/* 0x5741f0, the trial payment of the event 0xa0 (state 1 of he_RunTrialScene): the building from (gm_FindById) and the
   character netId (gm_FindChar) must exist. By the building's trial kind (gm_TrialBuildingKind) and the trial's level
   the bar (the liking a figure needs) and a bonus count are: kind 3: 40 + 20 / 10 / 0 and 10 / 20 / 25 for a level
   below 4 / below 7 / else; kind 2: 50 + 10 / 0 and 10 / 15 for a level below 4 / else; else 70 and 10. The fee per
   head is 32 * (15 + random(24)) / 32 * (12 + random(16)) / 32 * (10 + random(8)). Every other figure (kind below
   10) whose liking from the character (gm_Liking) is above the bar adds a head to the bonus; the character is told
   (the news 0x5fa, the text 0x41fa with the building, the heads and the sum) and gets heads * fee from the own player
   (cm_SendMoveGoodsUnchecked). */
void he_TrialPayment(AIJOB *e) {
  AIJOB *t = e;
  char text[0x200];
  AIBLD *bld;
  AICHAR *per, *ch;
  int kind, bonus, cnt, fee, sum, i;
  float bar;

  gm_FindById(&bld, 0, 0, e->from);
  if (bld == 0)
    return;
  per = gm_FindChar(e->netId);
  if (per == 0)
    return;
  kind = gm_TrialBuildingKind(bld);
  if (kind == 3) {
    int add, adj;

    add = 0;
    adj = 0;
    if (t->trialCaseLevel < 4) {
      add = 0x14;
      adj = -0xf;
    } else if (t->trialCaseLevel < 7) {
      add = 0xa;
      adj = -5;
    }
    bar = add + 40.0f;
    bonus = adj + 0x19;
    fee = (util_Random(0x18) + 0xf) * 32;
  } else if (kind == 2) {
    int add, adj;

    add = 0;
    adj = 0;
    if (t->trialCaseLevel < 4) {
      add = 0xa;
      adj = -5;
    }
    bar = add + 50.0f;
    bonus = adj + 0xf;
    fee = (util_Random(0x10) + 0xc) * 32;
  } else {
    bar = 70.0f;
    bonus = 0xa;
    fee = (util_Random(8) + 0xa) * 32;
  }
  cnt = 0;
  for (i = 0; i < 0x300; i++) {
    ch = &ai_Chars[i];
    if (ch->id == 0xffff || ch == per || ch->kind >= 0xa)
      continue;
    if (gm_Liking(per->id, ch->id, 1) > bar)
      cnt++;
  }
  cnt += bonus;
  sum = cnt * fee;
  txt_Format(text, TXT_MN_THEATERSTUECK_ABRECHNUNG, bld, cnt, sum);
  he_ShowNews(per->netId, -1, text, 1, 0x5fa, 0);
  cm_SendMoveGoodsUnchecked(per->netId, -1, ai_OwnPlayer, sum);
}
/* 0x5743c0, the run of the trial event 0xa0: it waits on the pending handle (cm_GetSlotState) and frees on the states
   -1 / -2; state 0 finds the building (gm_FindBuildingById, its from) and its group object (gm_Query, the prototype
   0x27f), puts the due clock 2 hours ahead (gm_AddTime), and with a group shows the text 0x4205 (txt_Format,
   he_MessageBoxQuickjump with the owner's character and the group's id), selects the group's scene
   (init_ObjectSceneUniverse, d3if_SelectScene), loads the theatre script (evt_Load) as the owner's own scene and runs it
   with the trial's level, then restores the scene; it clears the due minute and goes to state 1; state 1 runs the trial
   payment (he_TrialPayment) unless paused (opts 4) and schedules the next run with cm_SendExSetHE */
void he_RunTrialScene(AIJOB *e) {
  AIJOB *t = e;
  char text[0x400];
  AIBLD *bld;
  AIOBJ *grp;
  AICHAR *ch;
  EVTSCRIPT *o;
  int sc, sc2;

  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == 0)
    return;
  if (e->stage == -1 || e->stage == -2) {
    he_FreeEvent(e);
    return;
  }
  if (e->stage == 0) {
    grp = 0;
    bld = gm_FindBuildingById(e->from);
    if (bld != 0)
      grp = gm_Query(bld->objList, 1, 0, 0x27f);
    gm_AddTime(&e->end, 2, 0, 0);
    if (grp != 0) {
      ch = &ai_Chars[bld->owner];
      txt_Format(text, TXT_MN_THEATERSTUECK_BEGINNT, bld);
      he_MessageBoxQuickjump(ch->netId, ch->netId, text, 0, 0x5fc, bld->id,
                             grp->objId, "", "");
      sc = d3_CurrentScene;
      sc2 = init_ObjectSceneUniverse(grp);
      d3if_SelectScene(sc2, 1);
      o = evt_Load("locations/zirkuszelt/theaterauffuehrung.esc");
      if (o != 0) {
        o->group = grp->objId;
        o->ownScene = 1;
        evt_RunScriptArgs(o, 1, t->trialCaseLevel);
      }
      d3if_SelectScene(sc, 1);
    }
    e->end.min = 0;
    e->stage = 1;
    return;
  }
  if (e->stage == 1 && !(e->opts & 4)) {
    he_TrialPayment(e);
    e->exSlot = cm_SendExSetHE(-1, e);
  }
}
/* 0x574550, the alloc of the event 0xa1 (a meeting of up to four figures +0x8c ..): when one of them is in the building +0x10
   (0x505df0, +0x16c, +1) the start and the due clock +0x44 / +0x52 = now, two indices of the table 7 / 0x16 / 0xf / 0xa
   (0x505ca0 (4, out)) go to +0xc0 / +0xc2 and +0xc4 / +0xc6, the words +0xc8 .. +0xce = 0, +0xac = 0, +0xb0 / +0xb4 = 0xf0,
   +0xbc = 0, +0xd0 = -1 and state 0; else the event is freed */

void he_AllocMeeting4(AIJOB *e) {
  AIJOB *m = e;
  unsigned short w[4];
  int out[4];
  AICHAR *per;
  AIBLD *bld;
  int i;

  w[0] = 7;
  w[1] = 0x16;
  w[2] = 0xf;
  w[3] = 0xa;
  for (i = 0; i < 4; i++) {
    per = gm_FindChar(e->ids[i]);
    if (per == 0)
      continue;
    bld = per->bld;
    if (bld == 0)
      continue;
    if (bld->id == e->from)
      goto done;
  }
  he_FreeEvent(e);
  return;
done: /* no contact object: -1 */
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  gm_Shuffled(4, out);
  m->circusObjs[3] = 0;
  m->circusClasses[0] = w[out[0]];
  m->circusClasses[1] = w[out[1]];
  m->circusObjs[2] = 0;
  m->circusClasses[2] = w[out[2]];
  m->circusClasses[3] = w[out[3]];
  m->circusObjs[1] = 0;
  m->circusObjs[0] = 0;
  m->circusIncome = 0;
  m->circusRoom = 0xf0;
  m->circusStop = 0xf0;
  m->circusStart = 0;
  m->circusBld = -1;
  e->stage = 0;
}
/* 0x5746b0, the payout at the end of the meeting event 0xa1 (its run 0x5748d0): the character netId (gm_FindChar) and
   the building from (gm_FindById) must exist. The meeting's objects objs[] (the non-zero ones) are looked up in his
   inventory (ai_FindWantedItems: per object the entry, st[0] the inventory's entries); an object he already holds 3 of,
   or one he lacks while his inventory has 6 entries, adds its price (gm_GoodsPrice) to the income; any other he gets
   (cm_SendExSellObject, one of it). He is paid the income (cm_SendMoveGoodsUnchecked) and told (the news 0x5ff, the
   text 0x41f0 with the building around 0x41f2 (objects given) or 0x41f1 (none), both with the income). The objects
   are read by the record's index from objs[] again (equal to the found ones while no zero lies between them). */
void he_CircusShowPayout(AIJOB *e) {
  AIJOB *m = e;
  AIBLD *bld;
  int st[3]; /* ai_FindWantedItems: st[0] the inventory's entries */
  int given[4];
  G9REC want[4]; /* ai_FindWantedItems' records */
  char text[0x100];
  char text2[0x200];
  AICHAR *per;
  AIOBJ *entry;
  unsigned short *obj;
  G9REC *row;
  int n, i, ngiven;

  per = gm_FindChar(e->netId);
  if (per == 0)
    return;
  gm_FindById(&bld, 0, 0, e->from);
  if (bld == 0)
    return;
  memset(want, 0, sizeof(want));
  n = 0;
  for (i = 0; i < 4; i++) {
    if (m->circusObjs[i] != 0)
      want[n++].item = m->circusObjs[i];
  }
  if (n != 0) {
    ai_FindWantedItems(per, n, want, st);
    ngiven = 0;
    obj = m->circusObjs;
    row = want;
    for (i = 0; i < n; i++, obj++, row++) {
      if (*obj == 0)
        continue;
      entry = row->entry;
      if (entry != 0) {
        if (entry->count >= 3) {
          m->circusIncome += (int)gm_GoodsPrice(*obj, ai_OwnPlayer);
        } else {
          given[ngiven++] = *obj;
          cm_SendExSellObject(per->netId, -1, *obj, 1, ai_OwnPlayer, 0);
        }
      } else if (st[0] >= 6) {
        m->circusIncome += (int)gm_GoodsPrice(*obj, ai_OwnPlayer);
      } else {
        st[0]++;
        given[ngiven++] = *obj;
        cm_SendExSellObject(per->netId, -1, *obj, 1, ai_OwnPlayer, 0);
      }
    }
  }
  if (n != 0 && ngiven != 0)
    txt_Format(text, TXT_MN_BETTELN_AUSBEUTE_OBJ + 1, m->circusIncome);
  else
    txt_Format(text, TXT_MN_BETTELN_AUSBEUTE_OBJ, m->circusIncome);
  cm_SendMoveGoodsUnchecked(per->netId, -1, ai_OwnPlayer, m->circusIncome);
  txt_Format(text2, TXT_MN_BETTELN_AUSBEUTE, bld, text);
  he_ShowNews(per->netId, -1, text2, 0, 0x5ff, 0);
}

void he_CircusShowIncome(struct AIJOB *ev, int n); /* 0x575030 */

/* 0x5748d0, the run of the event 0xa1, a circus show of up to four figures (AIJOB.ids, the ones gm_FindChar finds):
   -1 / -2 or no figure: they leave the group (sv_MoveToGroup) and the event is freed. Stage 0 picks the building:
   with time left (room > 0) one of the show's building classes (he_FindMeetingRoom, walked to as a room), else the
   building from, at its main room (gm_GetGebaeudeHauptraum); without a building the event ends (stage -1, due now).
   Else bld keeps the building's id and every figure joins the group, stops and walks there ("Bettler"); stage 1 is
   due in 10 minutes. Stage 1 (the building found again by bld, else the end as above) waits
   5 minutes until every figure is at its door (sv_IsAtDoor); then with time left the show runs for 2 hours (stage 2):
   each figure with a model plays 8 of the ten circus animations at random (cm_SendChrAnim, 1 or 2 times each); with
   none left the figures leave the group, the payout runs (he_CircusShowPayout) and the event ends. Stage 2 stops the
   figures, takes the show's income (he_CircusShowIncome), takes 120 off the time and goes back to stage 0, due now. */
void he_RunCircusShow(AIJOB *e) {
  AIJOB *m = e;
  AIBLD *bld;
  AICHAR *pers[4];
  int viaRoom, place;
  AIOBJ *hall;
  AICHAR *p;
  int n, i, k;

  n = 0;
  memset(pers, 0, sizeof(pers));
  bld = 0;
  for (i = 0; i < 4; i++) {
    if (e->ids[i] != -1 && (p = gm_FindChar(e->ids[i])) != 0)
      pers[n++] = p;
  }
  if (e->stage == -1 || e->stage == -2 || n == 0) {
    for (i = 0; i < n; i++)
      sv_MoveToGroup(0, 0, pers[i]->id, 0);
    he_FreeEvent(e);
    return;
  }
  if (e->stage == 0) {
    place = -1;
    if (m->circusRoom > 0) {
      bld = he_FindMeetingRoom(e);
      viaRoom = 1;
      m->circusStart++;
    } else {
      gm_FindById(&bld, 0, 0, e->from);
      viaRoom = 0;
      if (bld != 0 && (hall = gm_GetGebaeudeHauptraum(bld)) != 0)
        place = hall->objId;
    }
    if (bld == 0) {
      e->stage = -1;
      e->end = ai_Time_rec;
      return;
    }
    m->circusBld = bld->id;
    for (i = 0; i < n; i++) {
      p = pers[i];
      sv_MoveToGroup(0, 0, p->id, e);
      cm_SendChrStop(p->netId);
      cm_SendChrGotoBuilding(p->netId, bld->id, place, 0, viaRoom, "Bettler");
    }
    e->stage = 1;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 0, 0xa, 0);
    return;
  }
  gm_FindById(&bld, 0, 0, m->circusBld);
  if (bld == 0) {
    e->stage = -1;
    e->end = ai_Time_rec;
    return;
  }
  if (e->stage == 1) {
    char anims[10][0x40] = {"zirkus/anfeuern",
                            "zirkus/handstand",
                            "zirkus/handstand2",
                            "zirkus/lachen",
                            "zirkus/lang_winken",
                            "zirkus/posieren",
                            "zirkus/ruecksalto",
                            "zirkus/ruecksalto2",
                            "zirkus/stehend_beschwoeren",
                            "zirkus/tief_verbeugen"};
    for (i = 0; i < n; i++) {
      if (sv_IsAtDoor(pers[i], bld) == 0) {
        e->stage = 1;
        e->end = ai_Time_rec;
        gm_AddTime(&e->end, 0, 5, 0);
        return;
      }
    }
    if (m->circusRoom <= 0) {
      for (i = 0; i < n; i++)
        sv_MoveToGroup(0, 0, pers[i]->id, 0);
      he_CircusShowPayout(e);
      e->stage = -1;
      e->end = ai_Time_rec;
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 2, 0, 0);
    e->stage = 2;
    for (i = 0; i < n; i++) {
      p = pers[i];
      if (p->scene != 0) {
        for (k = 8; k != 0; k--)
          cm_SendChrAnim(p->netId, anims[util_Random(0xa)], util_Random(2) + 1);
      }
    }
    return;
  }
  if (e->stage == 2) {
    for (i = 0; i < n; i++)
      cm_SendChrStop(pers[i]->netId);
    he_CircusShowIncome(e, n);
    m->circusRoom -= 0x78;
    e->end = ai_Time_rec;
    e->stage = 0;
  }
}
/* 0x574fe0, the meeting room of the event 0xa1: up to three of the event's words circusRoomKeys[circusStart],
   [n % 4 + 1], ... are looked up as buildings by their class (0x501190 (1, 5, word)); returns the
   first hit, 0 when none */

AIBLD *he_FindMeetingRoom(AIJOB *e) {
  int i, n;
  AIBLD *r;

  n = e->circusStart;
  r = 0;
  i = 3;
  while (1) {
    if (i == 0)
      break;
    r = gm_BuildQuery(1, 5, e->circusRoomKeys[n]);
    i--;
    n = n % 4 + 1;
    if (r != 0)
      break;
  }
  return r;
}

unsigned short
ai_RandomDomizilGoodNotIn(int param_1, unsigned short *param_2); /* 0x5a9e90 */

/* 0x575030, a round's takings of the circus show event 0xa1 (stage 2 of he_RunCircusShow) for its n figures: the
   character netId (gm_FindChar) and the building from (gm_FindById) must exist. The rate is 1 + the building's skill
   0x1d / 60 (gm_BuildingSkill), the character's skill 2 (gm_GetSkill) squared the base; n times the income grows by
   32 * (int)(((random + base) * 75 + 25) * rate). Then, when random + 1 is below the rate, the first free one of the
   show's four objects may (random above 0.4) become a Domizil good not among the ones before it (ai_RandomDomizilGoodNotIn). */
void he_CircusShowIncome(AIJOB *e, int n) {
  AIJOB *m = e;
  AICHAR *per;
  AIBLD *bld;
  float rate, base, skill;
  int i;

  per = gm_FindChar(e->netId);
  if (per == 0)
    return;
  gm_FindById(&bld, 0, 0, e->from);
  if (bld == 0)
    return;
  rate = gm_BuildingSkill(bld, 0x1d, 1) * 0.0166666675f + 1.0f;
  skill = gm_GetSkill(per, 2);
  base = skill * skill;
  for (i = n; i > 0; i--)
    m->circusIncome +=
        (int)(((util_RandomF() + base) * 75.0 + 25.0) * rate) * 0x20;
  if (util_RandomF() + 1.0f < rate) {
    for (i = 0; i < 4; i++) {
      if (m->circusObjs[i] == 0) {
        if (util_RandomF() > 0.4)
          m->circusObjs[i] = ai_RandomDomizilGoodNotIn(i, m->circusObjs);
        return;
      }
    }
  }
}
/* 0x575150, the alloc of the event 0xa3: stage 0, start and end = now, the end plus random (2) hours and random (0x1e)
   minutes (gm_AddTime) */

void he_AllocPettyLoss(AIJOB *e) {

  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  e->stage = 0;
  gm_AddTime(&e->end, util_Random(2), util_Random(0x1e), 0);
}
/* 0x5751e0, the run of the event 0xa3 (alloc he_AllocPettyLoss): -1 / -2, a stage above 3 or no character netId
   (gm_FindChar): freed. Else the stage advances and the next run is due in 3 + random(3) hours; a character with money
   loses 1 + random(2) of it when a first such draw is below his money, else all of it (gm_SendMoneyDelta); one of the
   kinds 6 / 7 is told (the news 0x5fb, the text 0x1008 with the amount); past the stage 3 the event is due now (and freed then).
   "Petty loss" is a reasoned guess from that effect. */
void he_RunPettyLoss(AIJOB *e) {
  char text[0x400];
  AICHAR *per;
  int x;

  per = gm_FindChar(e->netId);
  if (e->stage == -1 || e->stage == -2 || e->stage > 3 || per == 0) {
    he_FreeEvent(e);
    return;
  }
  e->stage++;
  gm_AddTime(&e->end, util_Random(3) + 3, 0, 0);
  if (per->money < 1)
    return;
  if (util_Random(2) + 1 < per->money)
    x = util_Random(2) + 1;
  else
    x = per->money;
  gm_SendMoneyDelta(per->netId, -x);
  if (per->kind == 6 || per->kind == 7) {
    txt_Format(text, TXT_OBJ_SUB_MB_OPFER_VOODOOPUPPE_ERFOLG, x);
    he_ShowNews(per->netId, -1, text, 0, 0x5fb, 0);
  }
  if (e->stage > 3)
    e->end = ai_Time_rec;
}
/* 0x575320, the alloc of the event 0xa4: stage 0, start and end = now, the end plus random (0x20) hours (gm_AddTime) */

void he_AllocEventGood(AIJOB *e) {

  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  e->stage = 0;
  gm_AddTime(&e->end, util_Random(0x20), 0, 0);
}

void he_GiveDomizilGood(AICHAR *per); /* 0x575430 */
void he_EventGoodMoney(AICHAR *per);  /* 0x575540 */
void he_EventGoodRefund(AICHAR *per); /* 0x575570 */

/* 0x5753a0, the run of the event 0xa4: -2 / -1 free, also without the character +0xc (gm_FindChar); a random draw picks
   the good outcome above 0.8 (he_GiveDomizilGood), the money one above 0.4 (he_EventGoodMoney), else the refund
   (he_EventGoodRefund); then free */
void he_RunEventGood(AIJOB *e) {
  AICHAR *per;
  float r;
  int state;

  per = gm_FindChar(e->netId);
  state = e->stage;
  if (state == -1 || state == -2 || per == 0) {
    he_FreeEvent(e);
    return;
  }
  r = util_RandomF();
  if (r > (0.800000012f))
    he_GiveDomizilGood(per);
  else if (r > (0.400000006f))
    he_EventGoodMoney(per);
  else
    he_EventGoodRefund(per);
  he_FreeEvent(e);
}
/* 0x575430, the good outcome of the event 0xa4 (he_RunEventGood): a Domizil good of the ranks 3 .. 6
   (ai_DomizilGoodInRange) is looked up in the character's inventory (ai_FindWantedItems; st[0] its entries); he gets
   one of it (cm_SendExSellObject) unless he already holds 3 of it or lacks it with 6 entries in his inventory: then
   he is paid its price instead (gm_GoodsPrice, cm_SendMoveGoodsUnchecked). */
void he_GiveDomizilGood(AICHAR *per) {
  int st[3];  /* ai_FindWantedItems: st[0] the inventory's entries */
  G9REC want; /* ai_FindWantedItems' record */
  AIOBJ *entry;

  memset(&want, 0, sizeof(want));
  want.item = ai_DomizilGoodInRange(3, 6) & 0xffff;
  ai_FindWantedItems(per, 1, &want, st);
  entry = want.entry;
  if (entry != 0) {
    if (entry->count >= 3)
      cm_SendMoveGoodsUnchecked(
          per->netId, -1, ai_OwnPlayer,
          (int)gm_GoodsPrice((unsigned short)want.item, ai_OwnPlayer));
    else
      cm_SendExSellObject(per->netId, -1, want.item, 1, ai_OwnPlayer, 0);
  } else if (st[0] >= 6) {
    cm_SendMoveGoodsUnchecked(per->netId, -1, ai_OwnPlayer,
                              (int)gm_GoodsPrice(want.item, ai_OwnPlayer));
  } else {
    cm_SendExSellObject(per->netId, -1, want.item, 1, ai_OwnPlayer, 0);
  }
}
/* 0x575540, the middle outcome of the event 0xa4: the character +4 is credited 3 + random (4) money (gm_SendMoneyDelta) */

void he_EventGoodMoney(AICHAR *per) {
  gm_SendMoneyDelta(per->netId, util_Random(4) + 3);
}
/* 0x575570, the low outcome of the event 0xa4: the character +4 is credited the price of good 0x2b7 (gm_GoodsPrice)
   times (2 * random + 1) (cm_SendMoveGoodsUnchecked) */

void he_EventGoodRefund(AICHAR *per) {
  float f;

  f = gm_GoodsPrice(0x2b7, ai_OwnPlayer);
  cm_SendMoveGoodsUnchecked(per->netId, -1, ai_OwnPlayer,
                            (int)((util_RandomF() * 2.0f + 1.0f) * f));
}
/* 0x5755c0, copies the INI path `s` to 0x6fa0e0 and loads "Game" / "message_filter_mask" from it (GetPrivateProfileIntA) into 0x6f263c */

void he_LoadMessageFilter(char *s) {
  strcpy(he_OptsPathArr, s);
  he_MessageFilterMask =
      GetPrivateProfileIntA("Game", "message_filter_mask", 0, he_OptsPathArr);
}
/* 0x575600, writes 0x6f263c as "Game" / "message_filter_mask" into the INI file 0x6fa0e0 (WritePrivateProfileStringA) */

void he_SaveMessageFilter(void) {
  char buf[0xc];

  sprintf(buf, "%d", he_MessageFilterMask);
  WritePrivateProfileStringA("Game", "message_filter_mask", buf,
                             he_OptsPathArr);
}
/* 0x575640, 1 when the message filter mask 0x6f263c has the bit of the message kind id (0x605 the bit 1, 0x606 2, 0x607 4, 0x608 8,
   0x609 0x10, 0x60a 0x20, 0x60b 0x40, 0x60c 0x80, 0x60d 0x100); else 0 */

int he_IsMessageKindFiltered(int id) {
  switch (id) {
  case 0x605:
    if (he_MessageFilterMask & 1)
      return 1;
    break;
  case 0x606:
    if (he_MessageFilterMask & 2)
      return 1;
    break;
  case 0x607:
    if (he_MessageFilterMask & 4)
      return 1;
    break;
  case 0x608:
    if (he_MessageFilterMask & 8)
      return 1;
    break;
  case 0x609:
    if (he_MessageFilterMask & 0x10)
      return 1;
    break;
  case 0x60a:
    if (he_MessageFilterMask & 0x20)
      return 1;
    break;
  case 0x60b:
    if (he_MessageFilterMask & 0x40)
      return 1;
    return 0;
  case 0x60c:
    if (he_MessageFilterMask & 0x80)
      return 1;
    break;
  case 0x60d:
    if (he_MessageFilterMask & 0x100)
      return 1;
    break;
  }
  return 0;
}
/* 0x575710, sets / clears the bit of the message kind id in the filter mask 0x6f263c (0x605 the bit 1, 0x606 2,
   0x607 4, 0x608 8, 0x609 0x10, 0x60a 0x20, 0x60b 0x40, 0x60c 0x80, 0x60d 0x100): `on` 0 clears it, else sets it.
   The setter side of he_IsMessageKindFiltered; the jump table 0x575830. Ends 0x57582f, the table runs to 0x575854, fill to 0x575860 */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between he_IsMessageKindFiltered and he_SetMessageKindFiltered) are ours, the
   minimum that has the fitted key (96, 5): 16 stores through p, 5 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_he_gypsy_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
}
#endif
void he_SetMessageKindFiltered(int id, int on) {
  switch (id) {
  case 0x605:
    if (on)
      he_MessageFilterMask |= 1;
    else
      he_MessageFilterMask &= ~1;
    break;
  case 0x606:
    if (on)
      he_MessageFilterMask |= 2;
    else
      he_MessageFilterMask &= ~2;
    break;
  case 0x607:
    if (on)
      he_MessageFilterMask |= 4;
    else
      he_MessageFilterMask &= ~4;
    break;
  case 0x608:
    if (on)
      he_MessageFilterMask |= 8;
    else
      he_MessageFilterMask &= ~8;
    break;
  case 0x609:
    if (on)
      he_MessageFilterMask |= 0x10;
    else
      he_MessageFilterMask &= ~0x10;
    break;
  case 0x60a:
    if (on)
      he_MessageFilterMask |= 0x20;
    else
      he_MessageFilterMask &= ~0x20;
    break;
  case 0x60b:
    if (on)
      he_MessageFilterMask |= 0x40;
    else
      he_MessageFilterMask &= ~0x40;
    break;
  case 0x60c:
    if (on)
      he_MessageFilterMask |= 0x80;
    else
      he_MessageFilterMask &= ~0x80;
    break;
  case 0x60d:
    if (on)
      he_MessageFilterMask |= 0x100;
    else
      he_MessageFilterMask &= ~0x100;
    break;
  }
}
