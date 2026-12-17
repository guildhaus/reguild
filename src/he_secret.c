/* he_secret: the functions 0x0056e400..0x0056f980 of the original, split from he_b
   unit 0x0056e400..0x0056f980, named by guess; boundaries in decl/text.dcl */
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
#include "he_secret.h"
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

/* dcp unit split: the definitions of he_b the functions of he_secret use */
void he_AllocRecipeResearch(AIJOB *e);
void he_RunRecipeResearch(AIJOB *e);
void he_AllocResearchRecipe(AIJOB *e);
void he_RunResearchRecipe(AIJOB *e);
void he_AllocTrainShare(AIJOB *e);
void he_RunTrainShare(AIJOB *e);
void he_AllocAlchemistDay(AIJOB *e);
void he_RunAlchemistDay(AIJOB *e);

/* 0x56e400, registers the event types 0x99 .. 0x9b (called by 0x53d4b0): the pairs (0x56e460, 0x56e5b0), (0x56efc0, 0x56f040) and (0x56f050, 0x56f0b0); 0 = ok, 1 = a registration failed */
int he_RegisterEventTypes99(void) {
  if (he_SetEventHandlers(HE_GEHEIMRAUM, he_AllocSecretRoom, he_RunSecretRoom) == 0) {
    if (he_SetEventHandlers(HE_GEHEIMRAUM_SPERRE, he_AllocEvent9a, he_FreeEventNow) == 0) {
      if (he_SetEventHandlers(HE_DOMIZIL, he_AllocDomizilEvent, he_RunDomizilEvent) ==
          0)
        return 0;
    }
  }
  return 1;
}

/* 0x56e460, the alloc of the event 0x99 (not while paused, flags +0x78 & 4): when another event of the type 0x99 of the same player (+8) already runs, this one only announces the text 0x3ff7 (0x5176d0 / 0x53dda0), schedules with the handle -1 (0x4c4c60 ( -1, ev) into +0x84) and frees; else the start clock +0x44 and the due clock +0x52 = now, due 1, +0xcc = the notification 0x4c59f0 (0xd, ev's +0xb0, -1, 0x2d, 0, 0, the text 0x628dc8) and the handler scheduled (0x4c4c60 (0, ev)) into +0x84 */
void he_AllocSecretRoom(AIJOB *e) {
  char text[0x400];
  AIJOB *r;

  if (e->opts & 4)
    return;
  for (r = he_FindEvent(1, 0, HE_GEHEIMRAUM); r != 0; r = he_NextEvent()) {
    if (r != e && r->chr == e->chr)
      goto taken;
  }
  e->start = ai_Time_rec;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0, 1, 0);
  e->secretRoomWalkSlot =
      cm_SendSpawnCharacter(0xd, e->secretRoomHome, -1, 0x2d, 0, 0, "ASSASSIN");
  e->exSlot = cm_SendExSetHE(0, e);
  return;
taken:
  txt_Format(text, TXT_ATTENTAETER_FEEDBACK_NEG, e->chr);
  he_ShowNews(ai_Chars[e->chr].netId, -1, text, 0, 0x5fa, 0);
  e->exSlot = cm_SendExSetHE(-1, e);
  he_FreeEvent(e);
}

/* 0x56e5b0, the run handler of the secret room event 0x99 (alloc he_AllocSecretRoom): the stages -1 / -2 remove the
   agent (opts & 2) and, at -1, tell the event's character (text 0x3ff9, the news "_NACHRICHTEN_DOMIZIL_08") and free
   the event; a paused event or one whose cm slot is still busy waits. Stage 0 takes the spawned agent from its cm
   slot: the spy hunt (way 3) goes on with stage 6, else the agent walks to the target building (stage 1). Stage 1
   waits 4 minutes while the agent walks, then an hour at the target (stage 3); stage 3 does the deed by the way
   (1 he_SecretRoomAttack, 2 he_SecretRoomAccuse, 3 the spy hunt again, 4 he_SecretRoomDomizil) with its news, and
   stage 4 sends the agent home (stage 5); stage 5 waits until it is there, removes it and ends the event after the
   rest of the way's time (way 2 0x21c minutes, way 4 0xb40, else 0x5a0; at least 5). The spy hunt: stage 6 follows
   the nearest spy (he_FindNearestSpying: stage 7) or walks to a picked building (stage 6 again in 15 minutes),
   stage 7 tries to catch it (he_SecretRoomCatchSpy); after 0x5a0 minutes it goes home (stage 4). A lost agent ends
   the event. */
void he_RunSecretRoom(AIJOB *e) {
  char text[0x100];
  AIJOB *s = e;
  AICHAR *per, *agent, *victim;
  AIBLD *bld;
  AIJOB *spy;
  int minutes, rest, caught;
  union {
    struct {
      unsigned int lo, hi;
    } s;
    __int64 q;
  } kinds;

  if (e->stage == -1 || e->stage == -2) {
    if (e->opts & 2) {
      if (gm_FindChar(s->secretRoomAgent) != 0)
        cm_SendKillCharacter(s->secretRoomAgent, 1);
      if (e->stage == -1)
        he_ShowNews(ai_Chars[e->chr].netId, -1,
                    txt_Ptrs[TXT_ATTENTAETER_FEEDBACK_BACK], 1, 0x5fa,
                    "_NACHRICHTEN_DOMIZIL_08");
    }
    he_FreeEvent(e);
    return;
  }
  if (e->opts & 4)
    return;
  if (e->exSlot != -1 && cm_GetSlotState(e->exSlot) == 0)
    return;
  e->exSlot = -1;
  per = &ai_Chars[e->chr];
  switch (e->stage) {
  case 0:
    if (cm_GetSlotState(s->secretRoomWalkSlot) == 1 &&
        (agent = (AICHAR *)cm_GetSlotValue(s->secretRoomWalkSlot)) != 0) {
      s->secretRoomAgent = agent->netId;
      if (s->secretRoomWay == 3) {
        e->end = ai_Time_rec;
        e->exSlot = cm_SendExSetHE(6, e);
        return;
      }
      if ((bld = gm_BuildQuery(1, 1, s->secretRoomTarget)) == 0) {
        e->end = ai_Time_rec;
        e->exSlot = cm_SendExSetHE(-1, e);
        return;
      }
      s->secretRoomWalkSlot =
          cm_SendChrGotoBuilding(agent->netId, bld->id, -1, 0, 1, "ASSASSIN");
      cm_SendExSetHE(1, e);
      return;
    }
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 1:
    s->secretRoomWalkSlot = -1;
    agent = gm_FindChar(s->secretRoomAgent);
    if (agent == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (agent->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    if (gm_BuildQuery(1, 1, s->secretRoomTarget) == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, 1, 0, 0);
    e->exSlot = cm_SendExSetHE(3, e);
    return;
  case 3:
    agent = gm_FindChar(s->secretRoomAgent);
    if (agent == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    victim = gm_FindChar(s->secretRoomVictim);
    bld = gm_BuildQuery(1, 1, s->secretRoomHome);
    if (per != 0 && victim != 0 && bld != 0) {
      switch (s->secretRoomWay) {
      case 1:
        if (he_SecretRoomAttack(per, victim, s->secretRoomStrength) != 0) {
          txt_Format(text, TXT_MN_VERGIFTEN_EVENT_GELUNGEN, victim->id);
          he_ShowNews(per->netId, -1, text, 1, 0x5fa,
                      "_NACHRICHTEN_DOMIZIL_06");
          txt_Format(text, TXT_MN_VERGIFTEN_EVENT_OPFER_GELUNGEN,
                     s->secretRoomStrength +
                         (TXT_MN_VERGIFTEN_EVENT_OPFER_GELUNGEN + 1));
          he_ShowNews(victim->netId, -1, text, 1, 0x5fb,
                      "_NACHRICHTEN_DOMIZIL_09");
        } else {
          txt_Format(text, TXT_MN_VERGIFTEN_EVENT_MISSLUNGEN, victim->id);
          he_ShowNews(per->netId, -1, text, 1, 0x5fa,
                      "_NACHRICHTEN_DOMIZIL_07");
          txt_Format(text, TXT_MN_VERGIFTEN_EVENT_OPFER_MISSLUNGEN);
          he_ShowNews(victim->netId, -1, text, 1, 0x5fb,
                      "_NACHRICHTEN_DOMIZIL_09");
        }
        break;
      case 2:
        if (he_SecretRoomAccuse(per, victim, s->secretRoomStrength) != 0) {
          txt_Format(text, TXT_MN_BEWEISE_FAELSCHEN_EVENT,
                     TXT_MN_BEWEISE_FAELSCHEN_UEBERSCHRIFT, victim->id,
                     victim->id);
          he_ShowNews(per->netId, -1, text, 1, 0x5fa, 0);
        } else {
          txt_Format(text, TXT_MN_BEWEISE_FAELSCHEN_EVENT_MISSLUNGEN,
                     TXT_MN_BEWEISE_FAELSCHEN_UEBERSCHRIFT, victim->id,
                     victim->id);
          he_ShowNews(per->netId, -1, text, 1, 0x5fa, 0);
        }
        break;
      case 3:
        e->end = ai_Time_rec;
        s->secretRoomSpyEvent = -1;
        s->secretRoomHunting = 0;
        e->exSlot = cm_SendExSetHE(6, e);
        break;
      case 4:
        he_SecretRoomDomizil(bld->id, victim);
        break;
      }
    }
    e->exSlot = cm_SendExSetHE(4, e);
    break;
  case 4:
    agent = gm_FindChar(s->secretRoomAgent);
    e->end = ai_Time_rec;
    if (agent == 0) {
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    s->secretRoomWalkSlot = cm_SendChrGotoBuilding(
        s->secretRoomAgent, s->secretRoomHome, -1, 0, 0, "ASSASSIN");
    e->exSlot = cm_SendExSetHE(5, e);
    return;
  case 5:
    agent = gm_FindChar(s->secretRoomAgent);
    if (agent == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (agent->scene->actions != 0) {
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 4, 0);
      return;
    }
    minutes = gm_MinutesBetween(&e->start, &ai_Time_rec);
    switch (s->secretRoomWay) {
    case 1:
      rest = 0x5a0;
      break;
    case 2:
      rest = 0x21c;
      break;
    case 3:
      rest = 0x5a0;
      break;
    case 4:
      rest = 0xb40;
      break;
    default:
      rest = 0x5a0;
      break;
    }
    rest -= minutes;
    minutes = rest > 5 ? rest : 5;
    e->end = ai_Time_rec;
    gm_AddTime(&e->end, minutes / 60, minutes % 60, 0);
    cm_SendKillCharacter(s->secretRoomAgent, 1);
    e->exSlot = cm_SendExSetHE(-1, e);
    return;
  case 6:
    if (gm_MinutesBetween(&e->start, &ai_Time_rec) > 0x5a0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(4, e);
      return;
    }
    agent = gm_FindChar(s->secretRoomAgent);
    if (agent == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if ((spy = he_FindNearestSpying(per, agent, s->secretRoomSpyEvent)) != 0) {
      s->secretRoomTarget = spy->spyingAt;
      s->secretRoomSpyEvent = spy->id;
      s->secretRoomHunting = 1;
      cm_SendChrStop(agent->netId);
      cm_SendChrGotoBuilding(agent->netId, s->secretRoomTarget, -1, 0, 1,
                             "Spy Killer");
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      e->exSlot = cm_SendExSetHE(7, e);
    } else {
      kinds.s.lo = 0xa7f4c7a0;
      kinds.s.hi = 1;
      ai_PickActionBuilding(per, 0, kinds.q, 0.0f, 100.0f,
                            &s->secretRoomTarget);
      s->secretRoomSpyEvent = -1;
      s->secretRoomHunting = 0;
      cm_SendChrStop(agent->netId);
      cm_SendChrGotoBuilding(agent->netId, s->secretRoomTarget, -1, 0, 1,
                             "Spy Killer");
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 0xf, 0);
      e->exSlot = cm_SendExSetHE(6, e);
    }
    return;
  case 7:
    minutes = gm_MinutesBetween(&e->start, &ai_Time_rec);
    agent = gm_FindChar(s->secretRoomAgent);
    if (agent == 0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(-1, e);
      return;
    }
    if (minutes > 0x5a0) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(4, e);
      return;
    }
    caught = he_SecretRoomCatchSpy(
        agent, e, he_FindEvent(2, 0, HE_SPIONAGE, 1, s->secretRoomSpyEvent));
    if (caught == 0) {
      gm_AddTime(&e->end, 0, 6, 0);
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(7, e);
      return;
    }
    if (caught == 1) {
      e->end = ai_Time_rec;
      e->exSlot = cm_SendExSetHE(6, e);
      return;
    }
    e->end = ai_Time_rec;
    e->exSlot = cm_SendExSetHE(6, e);
    return;
  }
}
/* 0x56efc0, the alloc of the event 0x9a (the run 0x56f040 only frees it): the due clock +0x52 = now; when
   0x56f360 (no event 0x9a holds the building +0xac and the character of +0xb0 yet) answers 1, due in 0x18
   hours and the stage 0 posted; the stage -1 is posted in every case and its send slot kept at +0x84 */

void he_AllocEvent9a(AIJOB *e) {

  e->end = ai_Time_rec;
  if (he_NoEvent9aFor(e->bldId, gm_FindChar(e->id2)) != 0) {
    gm_AddTime(&e->end, 0x18, 0, 0);
    cm_SendExSetHE(0, e);
  }
  e->exSlot = cm_SendExSetHE(-1, e);
}
/* 0x56f040, frees the event record it is handed (he_FreeEvent): the alloc / run handler of the event types the
   game drops at once (5, 0x2d, 0x30, 0x4d, 0x7b) and the run handler of 0x29 / 0x9a */

#ifndef REGUILD_TARGET_tl /* the TL defines it in he_b, before he_RegisterEventTypes03 (tl:0x55b650) */
void he_FreeEventNow(AIJOB *r) { he_FreeEvent(r); }
#endif
/* 0x56f050, the alloc of the event 0x9b (not while paused, flags +0x78 & 4): due = now +0x30 hours (0x4fe140), state 0 scheduled (0x4c4c60) */

void he_AllocDomizilEvent(AIJOB *e) {
  if (e->opts & 4)
    return;
  e->end = ai_Time_rec;
  gm_AddTime(&e->end, 0x30, 0, 0);
  e->exSlot = cm_SendExSetHE(0, e);
}
/* 0x56f0b0, the run of the domicile event 0x9b: any stage but 0 frees; stage 0 sends the text 0x4035 with the news
   0x5fb (its second text "_NACHRICHTEN_DOMIZIL_11") to the character partner1 when it exists, and the text 0x4036 with the
   news 0x5fa to the character partner2 when it exists (the first character's id as its argument), then frees */
void he_RunDomizilEvent(AIJOB *e) {
  char text[0x100];
  AICHAR *c, *c2;

  if (e->stage == 0) {
    c = gm_FindChar(e->partner1);
    c2 = gm_FindChar(e->partner2);
    if (c != 0) {
      txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_ENDE);
      he_ShowNews(e->partner1, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_11");
    }
    if (c2 != 0) {
      txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_TAETER_ENDE, c->id);
      he_ShowNews(e->partner2, -1, text, 1, 0x5fa, 0);
    }
  }
  he_FreeEvent(e);
}
/* 0x56f170, 1 when a running event of the type 0x99 has the owner +0xb0 == `owner` (the search 0x53e400 / 0x53e300) */

int he_EventOnBuilding(int owner) {
  AIJOB *r;

  for (r = he_FindEvent(1, 0, HE_GEHEIMRAUM); r != 0; r = he_NextEvent()) {
    if (r->secretRoomHome == owner)
      return 1;
  }
  return 0;
}
/* 0x56f1b0, a meeting message when the slot he_FindMeetingSlot (c + 3) is free and (0x504ec0 (a, 4) - 0x504ec0 (b, 4) * 0.5f) + 0x42ec20 () >= 1.0: 0x4f2e30 (slot, 1, b + 4, a + 4, the id +1 of the record at b + 0x170 / +0x16c, else -1); 0 when not sent */

int he_SecretRoomAccuse(AICHAR *a, AICHAR *b, int c) {
  float fa, fb;
  int slot = he_FindMeetingSlot(c);
  int id;

  if (slot >= 0) {
    fa = gm_GetSkill(a, 4);
    fb = gm_GetSkill(b, 4);
    if (fa - fb * 0.5f + util_RandomF() >= 1.0f) {
      if (b->bld2 != 0)
        id = b->bld2->id;
      else if (b->bld != 0)
        id = b->bld->id;
      else
        id = -1;
      gv_Accuse(slot, 1, b->netId, a->netId, id);
      return 1;
    }
  }
  return 0;
}
/* 0x56f260, the first free meeting slot of 0x1d (two rounds from a random start): the record 0x4f2720 (slot) has +0x18 == 1, +1 == 2 and +0xc == the wanted id `c` + 3 (one more each round); -1 when none */

int he_FindMeetingSlot(int c) {
  AIDEC dec;
  int want = c + 3;
  int round;
  int i;
  int slot;

  round = 2;
  do {
    round--;
    slot = util_Random(0x1d);
    i = 0x1d;
    do {
      gv_GetTableRecord(slot, &dec);
      if (dec.cur == 1 && dec.valueText == 2 && dec.guilt == want)
        return slot;
      i--;
      slot = (slot + 1) % 0x1d;
    } while (i != 0);
    want++;
  } while (round != 0);
  return -1;
}
/* 0x56f2e0, a message when the person a and the record b (its word at 0 is the target) can meet: b not 0 and (0x504ec0 (a, 2) - 0x504ec0 (b, 2) * 0.5f) + 0x42ec20 () >= 1.0; then 0x4fca40 (*b, (-1 - c) * 5) */

int he_SecretRoomAttack(AICHAR *a, AICHAR *b, int c) {
  float fa, fb;

  if (b != 0) {
    fa = gm_GetSkill(a, 2);
    fb = gm_GetSkill(b, 2);
    if (fa - fb * 0.5f + util_RandomF() >= 1.0f) {
      gm_AddHealth(b->id, (-1 - c) * 5);
      return 1;
    }
  }
  return 0;
}
/* 0x56f360, 1 when no running event of the type 0x9a has both the building bldId and the netId of the character c; 0 when one does */

int he_NoEvent9aFor(int bldId, AICHAR *c) {
  AIJOB *r;

  for (r = he_FindEvent(1, 0, HE_GEHEIMRAUM_SPERRE); r != 0; r = he_NextEvent()) {
    if (r->bldId == bldId && r->id2 == c->netId)
      return 0;
  }
  return 1;
}
/* 0x56f3b0, 1 when no running domicile event 0x9b runs against the character a (its partner1 is a's netId); 0 when
   one does */

int he_NoEvent9bFor(AICHAR *a) {
  AIJOB *r;

  for (r = he_FindEvent(1, 0, HE_DOMIZIL); r != 0; r = he_NextEvent()) {
    if (r->partner1 == (int)a->netId)
      return 0;
  }
  return 1;
}
/* 0x56f3f0, the domicile deed of the secret room event (way 4, he_RunSecretRoom): when no domicile event 0x9b runs
   against the victim yet (he_NoEvent9bFor) and the secret room's building bldId exists, its owner tries against the
   victim: skill 2 (owner - victim * 0.5 + random * 0.5 at least 0.8) and then skill 3 (at least 0.7); success tells
   both (texts 0x4031 / 0x4033) and posts the domicile event 0x9b (from the building, the victim and the owner) and
   returns 1; a failure tells both (texts 0x4032 / 0x4034); 0 when nothing was posted */
int he_SecretRoomDomizil(int bldId, AICHAR *victim) {
  char text[0x400];
  AIMSG msg;
  AIBLD *bld;
  AICHAR *owner;
  float mine, theirs;
  int ok;

  if (he_NoEvent9bFor(victim) != 0) {
    bld = gm_BuildQuery(1, 1, bldId);
    if (bld != 0) {
      owner = &ai_Chars[bld->owner];
      ok = 1;
      mine = gm_GetSkill(owner, 2);
      theirs = gm_GetSkill(victim, 2);
      if (mine - theirs * 0.5f + util_RandomF() * 0.5 < 0.8)
        ok = 0;
      else {
        mine = gm_GetSkill(owner, 3);
        theirs = gm_GetSkill(victim, 3);
        if (mine - theirs * 0.5f + util_RandomF() * 0.5 < 0.7)
          ok = 0;
      }
      if (ok == 0) {
        txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_MISSERFOLG,
                   victim->id, victim->id);
        he_ShowNews(owner->netId, -1, text, 1, 0x5fa,
                    "_NACHRICHTEN_DOMIZIL_07");
        txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_MISSERFOLG);
        he_ShowNews(victim->netId, -1, text, 1, 0x5fb,
                    "_NACHRICHTEN_DOMIZIL_09");
      } else {
        txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_ERFOLG, victim->id);
        he_ShowNews(owner->netId, -1, text, 1, 0x5fa,
                    "_NACHRICHTEN_DOMIZIL_06");
        txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_EVENT_OPFER_ERFOLG);
        he_ShowNews(victim->netId, -1, text, 1, 0x5fb,
                    "_NACHRICHTEN_DOMIZIL_09");
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_DOMIZIL;
        msg.to = owner->netId;
        msg.fromId = bldId;
        msg.arg[0] = victim->netId; /* the event's partner1 */
        msg.arg[1] = owner->netId;  /* its partner2 */
        msg.flags = 2;
        cm_SendLongMessage(&msg);
        return 1;
      }
    }
  }
  return 0;
}
/* 0x56f600, the spy hunt's search (he_RunSecretRoom stage 6): of the running spying events 24 that spy on the
   character per (AIJOB.spyingVictim) and are not the event skip (an event id), the one whose spied building
   (AIJOB.spyingAt, gm_FindById) stands nearest to the agent's body; 0 when none (or the agent has no scene character) */
AIJOB *he_FindNearestSpying(AICHAR *per, AICHAR *agent, int skip) {
  float best = 1.0e7f;
  D3VECTOR4 here, diff;
  float d;
  AIJOB *found, *ev;
  AIBLD *bld;
  D3OBJECT *body;

  found = 0;
  if (agent->scene == 0)
    return 0;
  body = agent->scene->obj;
  /* @original: the position copies go through the FPU (fld / fstp), here and into diff before the
     subtracts; VC6 copies a parenthesised float member that way, a plain one through an integer register */
  here.x = (body->pos.x);
  here.y = (body->pos.y);
  here.z = (body->pos.z);
  he_FindEvent(1, 0, HE_SPIONAGE);
  for (ev = he_FindEvent(1, 0, HE_SPIONAGE); ev != 0; ev = he_NextEvent()) {
    if (ev->stage == -1 || ev->stage == -2 || skip == ev->id)
      continue;
    if (ev->spyingVictim != per->netId)
      continue;
    gm_FindById(&bld, 0, 0, ev->spyingAt);
    if (bld == 0)
      continue;
    body = bld->object;
    diff.x = (body->pos.x);
    diff.y = (body->pos.y);
    diff.z = (body->pos.z);
    diff.x -= here.x;
    diff.y -= here.y;
    diff.z -= here.z;
    d = sqrt(diff.z * diff.z + diff.y * diff.y + diff.x * diff.x);
    if (found == 0) {
      best = d;
      found = ev;
    } else if (best > d) {
      best = d;
      found = ev;
    }
  }
  return found;
}
/* 0x56f740, the spy hunt's catch (he_RunSecretRoom stage 7; agent = the secret room's agent, ev = its event, spy =
   the spying event 24 it follows): -1 without a spying event, after 0x14 tries (the event's spyEvent word, counted
   up here) or without the spy's scene character; while the spy is at least 1850 from the agent, the agent walks
   on to the spied building (when it changed, "Spy Killer") and 0; near, the spy is caught when the spy's
   employer's skill 2 + (days + 1) * 0.5 is below the victim's skill 2 + (strength + 1) * 0.5: the spying event
   ends, both are told (texts 0x4028 / 0x4029, the news "_NACHRICHTEN_DOMIZIL_10") and 1; else -1. match-deep 2026-11-10: parenthesized member copies (the FPU-copy lever) ins 16 -> 8. */
int he_SecretRoomCatchSpy(AICHAR *agent, AIJOB *ev, AIJOB *spy) {
  char text[0x400];
  AIJOB *s = ev;
  AIJOB *sp = spy;
  AICHAR *spyChr, *employer, *victim;
  D3VECTOR4 d, there;
  float dist, spyBonus, guard, skill;

  if (spy == 0 || spy->kind != HE_SPIONAGE)
    return -1;
  if ((unsigned int)s->secretRoomSpyEvent >= 0x14)
    return -1;
  s->secretRoomSpyEvent++;
  spyChr = gm_FindChar(sp->spyingSpy);
  if (spyChr == 0 || spyChr->scene == 0)
    return -1;
  d.x = (agent->scene->obj->pos.x);
  d.y = (agent->scene->obj->pos.y);
  d.z = (agent->scene->obj->pos.z);
  there.x = (spyChr->scene->obj->pos.x);
  there.y = (spyChr->scene->obj->pos.y);
  there.z = (spyChr->scene->obj->pos.z);
  d.x -= there.x;
  d.y -= there.y;
  d.z -= there.z;
  dist = sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
  if (dist < 1850.0f) {
    employer = &ai_Chars[spy->chr];
    victim = gm_FindChar(sp->spyingVictim);
    spyBonus = (sp->spyingDays + 1) * 0.5f;
    guard = (s->secretRoomStrength + 1) * 0.5f;
    skill = gm_GetSkill(employer, 2);
    if (gm_GetSkill(victim, 2) + guard > skill + spyBonus) {
      spy->exSlot = cm_SendExSetHE(-1, spy);
      txt_Format(text, TXT_MN_SPIONE_AUSSCHALTEN_EVENT_PLAYER, victim->id);
      he_ShowNews(employer->netId, -1, text, 1, 0x5fb,
                  "_NACHRICHTEN_DOMIZIL_10");
      txt_Format(text, TXT_MN_SPIONE_AUSSCHALTEN_EVENT_ERFOLG, employer->id);
      he_ShowNews(victim->netId, -1, text, 1, 0x5fb, "_NACHRICHTEN_DOMIZIL_10");
      return 1;
    }
    return -1;
  }
  if (sp->spyingAt != s->secretRoomTarget) {
    s->secretRoomTarget = sp->spyingAt;
    cm_SendChrStop(agent->netId);
    cm_SendChrGotoBuilding(agent->netId, sp->spyingAt, -1, 0, 1, "Spy Killer");
  }
  return 0;
}
