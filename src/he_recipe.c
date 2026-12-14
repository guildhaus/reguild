/* he_recipe: the functions 0x0056d220..0x0056e400 of the original, split from he_b
   unit 0x0056d220..0x0056e400, named by guess; boundaries in decl/text.dcl */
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
#include "he_recipe.h"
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

/* 0x56d220, registers the research event types 0x95 .. 0x98 (called by 0x53d4b0) and the texts of 0x95 / 0x96; 0 = ok, 1 = a registration failed */
int he_RegisterEventTypes95(void) {
  if (he_SetEventHandlers(0x95, he_AllocRecipeResearch, he_RunRecipeResearch) ==
      0) {
    if (he_SetEventHandlers(0x96, he_AllocResearchRecipe,
                            he_RunResearchRecipe) == 0) {
      if (he_SetEventHandlers(0x97, he_AllocTrainShare, he_RunTrainShare) ==
          0) {
        if (he_SetEventHandlers(0x98, he_AllocAlchemistDay,
                                he_RunAlchemistDay) == 0) {
          sv_RegisterActivity(0x95, "erforschen", 1, 0x500, -1);
          sv_RegisterActivity(0x96, "erforschen", 1, 0x500, -1);
          return 0;
        }
      }
    }
  }
  return 1;
}

void snd_PlayFavourComment(void);

/* 0x56d2d0, the allocation handler of the research event 0x95 (he_RunRecipeResearch): the character (alchemist) and
   a random recipe it has no place for yet (ahm_RandomRecipe) set the recipe id and the research minutes (left /
   total), both clocks (worked and end) start at the game clock, the end is 5 minutes later, the stage is 0, and the
   character is registered in its building's group (gm_Query / sv_MoveToGroup); without a character or recipe the
   event frees itself */

void he_AllocRecipeResearch(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;
  AHMGRID *p;
  int v;

  c = gm_FindChar(r->recipeAlchemist);
  if (c != 0) {
    p = ahm_RandomRecipe(c);
    if (p != 0) {
      r->recipeRecipe = p->rcp.id;
      v = ahm_ResearchMinutes(c, p);
      r->recipeLeft = v;
      r->recipeTotal = v;
      r->recipeWorked = ai_Time_rec;
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      e->stage = 0;
      sv_MoveToGroup(c->bld, gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b),
                     c->id, e);
      snd_PlayFavourComment();
      return;
    }
  }
  he_FreeEvent(e);
}

void ai_DomizilMessage(struct AICHAR *to, struct AICHAR *c, struct AIOBJ *obj,
                       int level);

/* 0x56d3d0, the run handler of the research event 0x95 (alloc he_AllocRecipeResearch): without its character or the
   character's alchemist record the event ends (stage -2); stages -2 / -1 free it; outside the day hours of the season
   (gm_DayStartHours .. gm_DayEndHours) it waits an hour, the work clock restarted; stage 1 finishes: the Domizil
   message about the recipe to the event's character, the recipe added (ahm_SendAddPlace), the alchemist out of the
   laboratory group, the event freed; while the laboratory (room 0x24b of the character's building) is busy it waits
   15 minutes; stage 0 takes the minutes worked off the minutes left and goes on in 5 minutes, at none left stage 1 */
void he_RunRecipeResearch(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;
  AICHAR *to;
  AIOBJ *o;
  int season;

  season = gm_ClockSeason(&ai_Time_rec);
  c = gm_FindChar(r->recipeAlchemist);
  if (c == 0 || ahm_HasRecord(c) == 0)
    e->stage = -2;
  if (e->stage == -2 || e->stage == -1) {
    he_FreeEvent(e);
    return;
  }
  if (!((float)ai_Time_rec.hour >= gm_DayEndHours[season] ||
        (float)ai_Time_rec.hour < gm_DayStartHours[season])) {
    if (e->stage == 1) {
      o = gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b);
      to = gm_FindChar(e->netId);
      if (to != 0)
        ai_DomizilMessage(to, c, o, r->recipeRecipe);
      ahm_SendAddPlace(c, r->recipeRecipe);
      sv_MoveToGroup(0, 0, c->id, 0);
      he_FreeEvent(e);
      return;
    }
    if (he_RoomBusy(c->bld, 0x24b) != 0) {
      r->recipeWorked = ai_Time_rec;
      gm_AddTime(&e->end, 0, 0xf, 0);
      return;
    }
    if (e->stage == 0) {
      r->recipeLeft -= gm_MinutesBetween(&r->recipeWorked, &ai_Time_rec);
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      r->recipeWorked = ai_Time_rec;
      if (r->recipeLeft <= 0)
        e->stage = 1;
    }
    return;
  }
  r->recipeWorked = ai_Time_rec;
  gm_AddTime(&e->end, 1, 0, 0);
}

/* 0x56d610, the alloc of the alchemist research event 0x96: the character (chr), the recipe (id) and the minutes the
   research takes (start) are looked up (gm_FindChar, ahm_FindRecipe, ahm_ResearchProgress into progress); when that
   progress is above ai_FloatZero the amount = the minutes it started with, both clocks (clock / end) = now, due 5,
   stage 0, and the character is registered in its building's group (gm_Query / sv_MoveToGroup); else the event
   frees itself */
void he_AllocResearchRecipe(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;
  AHMGRID *p;

  c = gm_FindChar(r->ahmResearchChr);
  if (c != 0) {
    p = ahm_FindRecipe(r->ahmResearchId);
    if (p != 0) {
      r->ahmResearchProgress = ahm_ResearchProgress(c, p, &r->ahmResearchStart);
      if (!(r->ahmResearchProgress <= 0.0f)) {
        r->ahmResearchAmount = r->ahmResearchStart;
        r->ahmResearchClock = ai_Time_rec;
        e->end = ai_Time_rec;
        gm_AddTime(&e->end, 0, 5, 0);
        e->stage = 0;
        sv_MoveToGroup(c->bld,
                       gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b), c->id,
                       e);
        snd_PlayFavourComment();
        return;
      }
    }
  }
  he_FreeEvent(e);
}

void ai_DomizilMessageResearchKind(struct AICHAR *param_1,
                                   struct AICHAR *param_2,
                                   struct AIOBJ *param_3, int param_4);

/* 0x56d730, the run handler of the alchemist research event 0x96 (alloc he_AllocResearchRecipe): without its character,
   the character's alchemist record or the record's place of the recipe (ahm_SlotOf) the event ends (stage -2, freed);
   outside the day hours of the season it waits an hour, the clock restarted; while the laboratory (room 0x24b of the
   character's building) is busy it waits 15 minutes; stage 1 finishes: the Domizil message about the research to the
   event's character, the place's value raised by the progress (ahm_SendSetPlaceValue), the alchemist out of the
   laboratory group, the event freed; stage 0 takes the minutes worked off the amount and goes on in 5 minutes, at
   none left stage 1 */
void he_RunResearchRecipe(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;
  AICHAR *to;
  AHMSLOT *p;
  struct AIOBJ *o;
  int season;

  season = gm_ClockSeason(&ai_Time_rec);
  p = 0;
  c = gm_FindChar(r->ahmResearchChr);
  if (c == 0 || ahm_HasRecord(c) == 0 ||
      (p = ahm_SlotOf(c, r->ahmResearchId)) == 0)
    e->stage = -2;
  if (e->stage != -2) {
    if (!((float)ai_Time_rec.hour >= gm_DayEndHours[season] ||
          (float)ai_Time_rec.hour < gm_DayStartHours[season])) {
      if (he_RoomBusy(c->bld, 0x24b) != 0) {
        r->ahmResearchClock = ai_Time_rec;
        gm_AddTime(&e->end, 0, 0xf, 0);
        return;
      }
      if (e->stage == 1) {
        o = gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b);
        to = gm_FindChar(e->netId);
        if (to != 0)
          ai_DomizilMessageResearchKind(to, c, o, r->ahmResearchId);
        ahm_SendSetPlaceValue(c, r->ahmResearchId,
                              r->ahmResearchProgress + p->v);
        sv_MoveToGroup(0, 0, c->id, 0);
        he_FreeEvent(e);
        return;
      }
      if (e->stage == 0) {
        r->ahmResearchAmount -=
            gm_MinutesBetween(&r->ahmResearchClock, &ai_Time_rec);
        e->end = ai_Time_rec;
        gm_AddTime(&e->end, 0, 5, 0);
        r->ahmResearchClock = ai_Time_rec;
        if (r->ahmResearchAmount <= 0)
          e->stage = 1;
      }
      return;
    }
    r->ahmResearchClock = ai_Time_rec;
    gm_AddTime(&e->end, 1, 0, 0);
    return;
  }
  he_FreeEvent(e);
}

void ai_DomizilMessageResearch(struct AICHAR *param_1, struct AICHAR *param_2,
                               struct AIOBJ *param_3, int param_4);

/* 0x56d990, the alloc of the alchemist training event 0x97: the character (chr) and the share (id) are looked up
   (gm_FindChar, ahm_ShareProgress into progress, its minutes into start); when that progress is above ai_FloatZero
   the amount = the minutes it started with, both clocks (clock / end) = now, due 5, stage 0, and the character is
   registered in its building's group (gm_Query / sv_MoveToGroup); else the event frees itself */
void he_AllocTrainShare(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;

  c = gm_FindChar(r->ahmResearchChr);
  if (c != 0) {
    r->ahmResearchProgress =
        ahm_ShareProgress(c, r->ahmResearchId, &r->ahmResearchStart);
    if (!(r->ahmResearchProgress <= 0.0f)) {
      r->ahmResearchAmount = r->ahmResearchStart;
      r->ahmResearchClock = ai_Time_rec;
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      e->stage = 0;
      sv_MoveToGroup(c->bld, gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b),
                     c->id, e);
      snd_PlayFavourComment();
      return;
    }
  }
  he_FreeEvent(e);
}
/* 0x56daa0, the run handler of the alchemist training event 0x97 (alloc he_AllocTrainShare): without its character,
   the character's alchemist record or a share above ai_FloatZero (ahm_Share) the event ends (stage -2); stages -2 /
   -1 free it; outside the day hours of the season it waits an hour, the clock restarted; stage 1 finishes: the Domizil
   message about the training to the event's character, the share raised by the progress (ahm_SendSetShare), the
   alchemist out of the laboratory group, the event freed; while the laboratory (room 0x24b of the character's
   building) is busy it waits 15 minutes; stage 0 takes the minutes worked off the amount and goes on in 5 minutes, at
   none left stage 1 */
void he_RunTrainShare(AIJOB *e) {
  AIJOB *r = e;
  AICHAR *c;
  AICHAR *to;
  struct AIOBJ *o;
  float share;
  int season;

  season = gm_ClockSeason(&ai_Time_rec);
  share = 0;
  c = gm_FindChar(r->ahmResearchChr);
  if (c == 0 || ahm_HasRecord(c) == 0 ||
      (share = ahm_Share(c, r->ahmResearchId)) <= 0.0f)
    e->stage = -2;
  if (e->stage == -2 || e->stage == -1) {
    he_FreeEvent(e);
    return;
  }
  if (!((float)ai_Time_rec.hour >= gm_DayEndHours[season] ||
        (float)ai_Time_rec.hour < gm_DayStartHours[season])) {
    if (e->stage == 1) {
      o = gm_Query((void *)c->bld->objList, 2, 6, 0, 0x24b);
      to = gm_FindChar(e->netId);
      if (to != 0)
        ai_DomizilMessageResearch(to, c, o, r->ahmResearchId);
      ahm_SendSetShare(c, r->ahmResearchId, share + r->ahmResearchProgress);
      sv_MoveToGroup(0, 0, c->id, 0);
      he_FreeEvent(e);
      return;
    }
    if (he_RoomBusy(c->bld, 0x24b) != 0) {
      r->ahmResearchClock = ai_Time_rec;
      gm_AddTime(&e->end, 0, 0xf, 0);
      return;
    }
    if (e->stage == 0) {
      r->ahmResearchAmount -= gm_MinutesBetween(&r->ahmResearchClock, &ai_Time_rec);
      e->end = ai_Time_rec;
      gm_AddTime(&e->end, 0, 5, 0);
      r->ahmResearchClock = ai_Time_rec;
      if (r->ahmResearchAmount <= 0)
        e->stage = 1;
    }
    return;
  }
  r->ahmResearchClock = ai_Time_rec;
  gm_AddTime(&e->end, 1, 0, 0);
}
/* 0x56dd20, the alloc of the research event 0x98 (not while paused, flags +0x78 & 4): the clock +0x52 = now, the hour set to a random 9 .. 16 (or 13 on the next day from 20 on), +0xac = 0, +0xb0 / +0xb4 = -1, and the handler scheduled (0x4c4c60) into +0x84 */

void he_AllocAlchemistDay(AIJOB *e) {
  AIJOB *d = e;
  int h;

  if (e->opts & 4)
    return;
  e->end = ai_Time_rec;
  if (e->end.hour > 0x13) {
    e->end.hour = 0xd;
    e->end.year += 1;
  } else if (e->end.hour < 9) {
    h = util_Random(8);
    e->end.hour = h + 9;
  }
  d->ahmDayBonus = 0;
  d->ahmDayPayloadB0 = -1;
  d->ahmDayPayloadB4 = -1;
  e->exSlot = cm_SendExSetHE(0, e);
}
/* 0x56ddc0, true when the room `kind` of the building b (0x24b the alchemist's laboratory, 0x256 the cannon
   room, 0x266 the cabinet) is locked (a task runs in it): its object (0x4ffe90 (b->objList, 2, 6, 0, kind))
   has a nonzero locked; the calls outside those three kinds answer 0 */

int he_RoomBusy(AIBLD *b, unsigned short kind) {
  AIOBJ *o;

  if (kind == 0x24b || kind == 0x256 || kind == 0x266) {
    o = gm_Query(b->objList, 2, 6, 0, kind);
    if (o != 0 && o->locked > 0)
      return 1;
  }
  return 0;
}

/* 0x56de10, the run handler of the alchemist's daily laboratory event 0x98 (alloc he_AllocAlchemistDay; the character
   AIJOB.netId): stages -1 / -2 free it, a paused event (opts & 4) waits; without the character or its alchemist record
   the event is ended through cm_SendExSetHE (-1); it is due again next year at a random hour of the next season's
   day hours and a random quarter hour; a pending bonus adds 0.25 .. 0.5 to the record's value; else a roll of
   0.25 .. 0.5 above the record's value runs the laboratory scene he_LabIncident with the research state
   (ahm_ResearchState), otherwise the value changes by the state: 1 -0.1 .. -0.2, 2 -0.1 .. -0.25, 3 / 4 -0.1 .. -0.3,
   none +0.05 .. +0.2 (ahm_SendAddValue); then the event goes on (cm_SendExSetHE 0) */
void he_RunAlchemistDay(AIJOB *e) {
  AIJOB *d = e;
  AICHAR *c;
  AHMREC *rec;
  float done;
  int id;
  float delta;
  int season, state;

  season = (gm_ClockSeason(&ai_Time_rec) + 1) % 4;
  c = gm_FindChar(e->netId);
  if (e->stage == -1 || e->stage == -2) {
    he_FreeEvent(e);
    return;
  }
  if (e->opts & 4)
    return;
  if (c == 0 || ahm_HasRecord(c) == 0 || e->stage == -2 || e->stage == -1) {
    cm_SendExSetHE(-1, e);
    return;
  }
  rec = c->bld->ahm;
  e->end = ai_Time_rec;
  e->end.year++;
  e->end.hour =
      util_Random((int)(gm_DayEndHours[season] - gm_DayStartHours[season])) +
      (int)gm_DayStartHours[season];
  e->end.min = util_Random(4) * 15;
  if (d->ahmDayBonus != 0) {
    ahm_SendAddValue(c, (util_RandomF() + 1.0f) * 0.25f);
    d->ahmDayBonus = 0;
    cm_SendExSetHE(0, e);
    return;
  }
  state = ahm_ResearchState(c->bld, &id, &done, 1);
  if ((util_RandomF() + 1.0f) * 0.25f > rec->value) {
    he_LabIncident(c, e, c->bld, state);
    cm_SendExSetHE(0, e);
    return;
  }
  switch (state) {
  case 1:
    delta = -((util_RandomF() + 1.0f) * 0.1f);
    break;
  case 2:
    delta = -(util_RandomF() * 0.15f + 0.1f);
    break;
  case 3:
  case 4:
    delta = -(util_RandomF() * 0.2f + 0.1f);
    break;
  default:
    delta = util_RandomF() * 0.15f + 0.05f;
    break;
  }
  ahm_SendAddValue(c, delta);
  cm_SendExSetHE(0, e);
}

void ai_DomizilMessageTask(struct AICHAR *to, struct AICHAR *c,
                           struct AIBLD *bld, struct AIOBJ *obj);
void ai_DomizilMessage04(struct AICHAR *to, struct AICHAR *c,
                         struct AIBLD *bld);
void ai_DomizilMessageAge(struct AICHAR *param_1, struct AICHAR *param_2,
                          struct AIBLD *param_3);
void ai_DomizilMessagePlace(struct AICHAR *to, struct AICHAR *c,
                            struct AIBLD *bld, int placeId);

/* 0x56e070, the laboratory incident of the alchemist's daily event 0x98 (he_RunAlchemistDay, only for a building
   type of kind 0x1e): of four mishaps it picks the first possible one from a random start (1 .. 4, in turn):
   1 a running task object of the building (0x24b / 0x256 / 0x266 with its state 0) is advanced (state +1,
   +0x20 by 3 .. 6), 2 the building's level drops by 4 .. 6 / 6 .. 8 / 8 .. 10 by the type's level 3 / 2 / other
   (only above level 10), 3 the alchemist ages by 1 .. 3 years (he_SetLifeByAge; always possible), 4 a place of
   the alchemist record above 0.2 loses 0.05 .. 0.15 (not in research state 2); the owner gets the message of the
   mishap; the mishap (0 none) goes to the event's +0xac (AIJOB.ahmDayBonus) */
void he_LabIncident(AICHAR *c, AIJOB *ev, AIBLD *b, int state) {
  AIJOB *d = ev;
  AIBTYPE *bt;
  AHMREC *rec;
  AIOBJ *task[3];
  int mishap = 0;
  int i, n, k, pick;
  char drop;
  float v;

  bt = &ai_BTypesPtr[b->type];
  if (bt->kind == 0x1e) {
    int possible[5];

    for (i = 0; i < 5; i++)
      possible[i] = 0;
    possible[3] = 1;
    if (b->level > 10)
      possible[2] = 1;
    rec = b->ahm;
    if (state != 2) {
      for (i = 0; i < 6; i++) {
        if (rec->slots[i].id != 0 && rec->slots[i].v > 0.2f) {
          possible[4] = 1;
          break;
        }
      }
    }
    task[0] = gm_Query(b->objList, 2, 6, 0, 0x24b);
    if (task[0] != 0 && task[0]->lab.broken == 0)
      possible[1] = 1;
    task[1] = gm_Query(b->objList, 2, 6, 0, 0x256);
    if (task[1] != 0 && task[1]->lab.broken == 0)
      possible[1] = 1;
    task[2] = gm_Query(b->objList, 2, 6, 0, 0x266);
    if (task[2] != 0 && task[2]->lab.broken == 0)
      possible[1] = 1;
    pick = util_Random(4) + 1;
    for (n = 5; n != 0; n--) {
      if (pick != 0 && possible[pick] != 0) {
        mishap = pick;
        break;
      }
      pick = (pick + 1) % 5;
    }
    switch (mishap) {
    case 1:
      k = util_Random(3);
      for (n = 3; n != 0; n--) {
        if (task[k] != 0 && task[k]->lab.broken == 0) {
          int one = 1;
          int step = util_Random(4) + 3;

          cm_BeginFieldBlock(task[k], task[k]->objId);
          cm_AddFieldDelta(4, 1, 0x1c, &one);
          cm_AddFieldDelta(4, 1, 0x20, &step);
          cm_SendFieldDeltas();
          ai_DomizilMessageTask(&ai_Chars[b->owner], c, b, task[k]);
          break;
        }
        k = (k + 1) % 3;
      }
      break;
    case 2:
      if (bt->level == 3)
        drop = -4 - util_Random(3);
      else if (bt->level == 2)
        drop = -6 - util_Random(3);
      else
        drop = -8 - util_Random(3);
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldValues(1, 1, 0x5c, &drop);
      cm_SendFieldDeltas();
      ai_DomizilMessage04(&ai_Chars[b->owner], c, b);
      break;
    case 3:
      he_SetLifeByAge(c, util_Random(3) + 1);
      ai_DomizilMessageAge(&ai_Chars[b->owner], c, b);
      break;
    case 4:
      k = util_Random(6);
      for (n = 6; n != 0; n--) {
        if (rec->slots[k].id != 0 && rec->slots[k].v > 0.2f) {
          v = rec->slots[k].v - (util_RandomF() * 0.1f + 0.05f);
          ahm_SendSetPlaceValue(c, rec->slots[k].id, v);
          ai_DomizilMessagePlace(&ai_Chars[b->owner], c, b, rec->slots[k].id);
          break;
        }
        k = (k + 1) % 6;
      }
      break;
    default:
      return;
    }
    d->ahmDayBonus = mishap;
  }
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after he_LabIncident, the unit's last
   function) are ours, the minimum that has the fitted key (128, 13):
   14 stores through p, 13 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_he_recipe_1(int *p, int a) {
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
}
#endif
