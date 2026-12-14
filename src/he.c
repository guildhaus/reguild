/* he.c -- the event ("Handlung" / HE) system, tag "he_" (0x626680 ..), panel "Panel\Event_Leiste": the 16 slot
   event bar (0x6faa80), the event records (0x400 of 0x14c bytes at 0x6fab40), the alloc / run handler tables
   (0x74df40 / 0x758600, registered by he_RegisterEventTypes22 / he_RegisterEventTypes02) and the handlers of the
   single event types.
   0x53d430 .. 0x568aa0: starts right after main.c's program entry; its .data block 0x625708 .. 0x626680 (the
   he_Find* filter, he_LastSlot, he_BarShown, ai_AmbushSpots, cm_EventNames) follows main.c's strings, then its
   strings up to 0x627e92 (the last ones he_RegisterEventTypes02's). he_b (0x568aa0 ..) follows; the handlers of
   the running income 3, the production, searches, trade, construction and the 0x88 .. 0xa4 events below are its.
   (no @bytes: the block after he_TransportStadtStadt's ret at 0x556055 is its int 3 error path, reached by the je at 0x555dd7)
   The event record is AIJOB (0x14c bytes, he_Evts over he_Evts), the message record AIMSG (both in ai_types.h,
   readable without ai.h); the buildings and characters are AIBLD / AICHAR (ai_bld.h / ai_char.h, ai_PlayerChar), the
   carts AIOBJ (ai_types.h), the carried-goods records GMCARRYREC (f3gm_carry.h), the goods prototypes AIGOOD
   (f3gm_types.h), the AP events HEAPEVENT (he.h, he_ApEvents). The event bar, the event create / free / search, the
   gfx info, AP event and the event posting functions up to 0x53f370 read them typed.
   The handlers up to 0x547ba0 (the feast 0x37 / feast exam 0x36, tribute 0x35, courtship 0x41, patrol 0x43,
   raid 0x44, fight 0x45, duel challenge 0x46 and insult 0x47 events) read AIJOB typed, their kind words named in
   AIJOB's union (fest*, exam*, tribute*, pair*, patrol*, raid*; partner1 / partner2) and the fight parties they
   post as G28REC (cm_types.h, its raid lists).
   The handlers 0x547f90 .. 0x54a7b0 (events 0x4a, 0x53 .. 0x61) read AIJOB / AICHAR / AIBLD / G28REC typed too,
   and so do the send-home event 0x77 (AIJOB.homeUntil), the reaper event 0x54ff20 .. 0x550e9a (AIJOB's reaper*
   words, the D3OBJECT reaper) and the ranking event 0x550ee0 (its packets HERANKHEAD / HERANKLINE); so do the
   walk event 0x551340 .. 0x552920 (its ten slots HEWALKSLOT; the delay 0x80, skill-bonus 0x82 and applicants 0x86
   handlers in AIJOB.delay* / AIJOB.skillBonus* / AIJOB.applicants*), the six-group event 0x7d (AIJOB.groups / grpMode,
   AMTREC / AMTKIND from amt_types.h), the master exam question / offer 0x7e / 0x7f (AIJOB.examBox*, AIJOB.examOffer*, the
   message AIMSG.exam), the conversion event 0x81 (AIJOB.convert*), the applicants event 0x86 (AIJOB.applicants*),
   the office award 0xa5 (AIJOB.award*), the watch event 0x43 with the attack's question (AIJOB.patrolGuards / patrolWait / HEDETECT), the
   sale 2 (AIJOB.sale*, its sys message 4 HESOLDMSG), the customers / hire events 6 / 7 (AIJOB.customers* / AIJOB.hire*), the
   transport event 15 with its four legs (AIJOB.transport*; the cart's CHARACTER, the ordering event's AIJOB.orderBld / orderStops*),
   the cart repair 16 (AIJOB.cartRepair*), the message box 17 (AIJOB.msgBox*, the party G28REC) and the slot order 18
   (AIJOB.slotOrder*), and the events 19 .. 25 that follow: the store extension (AIJOB.storeExt*), herb gathering (AIJOB.herbs*),
   animal hunt (AIJOB.hunt*), study (AIJOB.study*), the event 0x17 (AIJOB.ev17*), spying (AIJOB.spying*) and sabotage (AIJOB.sabotage*), and the brawl 26
   (AIJOB.brawl*), theft 27 (AIJOB.theft*), repair 28 (AIJOB.repair*) and upgrade 0x1e events, and the events 0x1f .. 0x26 up to
   0x55e730: 0x1f (AIJOB.upgradeGood), the demolition 0x20, the building purchase 0x21 (AIJOB.buy*), the loan 0x23 (AIJOB.loan*), 0x24
   (AIJOB.ev24*), the master exam notice / pass 0x25 / 0x26 (AIJOB.examPass*), the payment 0x27 (AIJOB.ev27*), the harvest 0x28 (AIJOB's
   harvest* words), the dismissal 0x31 (AIJOB.dismiss*), the promotion 0x32, the worker's quitting / theft 0x33 / 0x34 and
   the event 0x38 (AIJOB.ev38*). The protection money
   0x62, its ask 0x63 and the audit 0x64 handlers (0x54ae20 .. 0x54b9b0) read AIJOB and their words typed too
   (AIJOB.protection*, AIJOB.audit*). The head includes
   rt.h and d3_tools.h / d3_snd.h / sblib.h.
   The event and message words are read typed, except the kind-specific words over AIJOB's union the
   local views name: AIJOB.inn* (the meeting event 0x2a at +0xac .. +0xc0), AIJOB.offer* (the offer event 0x2c and the
   master exam 0x2f: offerWho[] at +0xac, offerAt at +0xc4 / +0xc5, offerHandle at +0xd4), AIJOB.duel* (the duel challenge's +0xac and the duel's
   +0xb4 / +0xb6), AIJOB.geselle* / AIJOB.examPay* / AIJOB.payment* / AIJOB.punish* / AIJOB.offspring* / AIJOB.trial* / AIJOB.trialStep* / AIJOB.train* /
   AIJOB.plague* / AIJOB.gang* (the events 0x4a / 0x55 / 0x56 / 0x5b / 0x5c / 0x5d / 0x5e / 0x5f / 0x60 / 0x59 / 0x61; the fine
   0x5b and the pillory 0x5c are the trial's sentences of gv_PassSentence), AIMSG.fee / skillLevel /
   plague (the AI messages 0x56 / 0x6a / 0x78), AIJOB.protection* / AIJOB.audit* / AIJOB.gathering* /
   AIJOB.sim* / AIJOB.auction* / AIJOB.title* (the events 0x62 / 0x64 / 0x65 / 0x66, 0x68, 0x70 / 0x67 / 0x69), AIJOB.skillUp* /
   AIJOB.bard* / AIJOB.population* / AIJOB.lover* / AIJOB.darkCorner* (the events 0x6a / 0x6b / 0x6d / 0x6f / 0x74; the bard's script
   mark EVTSCRIPT.tag[0]; the dark corner's proofs / year are AIOBJ.recs / cornerYear), HEINN (the inn
   simulation's list), the tutorial / tip / routine / storm / new-worker / production / trade words in AIJOB.hint*,
   AIJOB.tip*, AIJOB.routine*, AIJOB.storm*, AIJOB.newWorker*, AIJOB.production*, AIJOB.trade*, the search 8 / 9 and
   new-occurrence 0xa words in AIJOB.search* / AIJOB.search9* / AIJOB.occurrence*, the research /
   building / training / plunder / meeting words in AIJOB.research* (event 0xc), AIJOB.build* (0xd), AIJOB.ahmResearch* (0x96 / 0x97),
   AIJOB.plunder* (0x8a), AIJOB.plunderDeal* (0x8b), AIJOB.masterwork* (0x8c), AIJOB.graveCare* (0x8d), AIJOB.deathDue* (0x8e),
   AIJOB.graveTraining* (0x8f) and AIJOB.meeting* (0x90), AIJOB.meetScene* / EVTSCRIPT.tag (the meeting scene object 0x91), AIJOB.graveLease* (the grave
    lease answer 0x92), AIJOB.gypsy* (the gypsy approach 0x9d), AIJOB.curse* (the curse 0x9e), AIJOB.trialCase* (the trial 0xa0) and AIJOB.circus* (the circus show 0xa1), and over AIOBJ
   the tavern's object 0x1b5 (AIOBJ.sermon: text1 / text2 / priest / enabled hold its hired helper); the hint table he_Hints_arr (0x6fa260, HEHINT), the tip
   order he_TipOrder_gzu2 (0x6fa1e0) and the tip texts TXT_HINTS_D (0x1442430) are typed (the scene, voice and activity
   names are string literals of he / he_b, not objects). AIJOB's fields between
   0x14 and 0xac are named only as the message's words; a member added to AIJOB / AIMSG / G28REC can flip other
   units' matches by declaration set (ai_CalcMeisterFernhaendler, ord_CountGridObjects are debt for it; ai_TutorialInitChapter3
   is a tie-break for it).
   The ransom 0x3d / 0x3e (AIJOB.ransom* / AIJOB.ransomDemand*), burglary 0x3f (AIJOB.burglary*), building spying 0x40 (AIJOB.bldSpy*, its report
   HESPYREPORT), ambush 0x48 (AIJOB.ambush*), attack 0x49 (AIJOB's raid* words) and fire 0x4e (AIJOB.fire*; the burning event's
   AIJOB.burn*) handlers read their records typed, and so do the handlers up to 0x567990: the burning 0x4f (AIJOB.burn*), the
   new worker 0x6e (AIJOB.newWorker*), the kill-player run handler 0x72 (AIJOB.kill*, its funeral party G28REC), the night
   watchman 0x73 (AIJOB.nightWatch*), the robbery 0x75 (AIJOB.robbery*, the burglary's twin), the title period 0x7c (AIMSG)
   and he_OpenHelpEvents (HEHINT); so do the tutorial building tour 0x85, the guard patrol step (AIOBJ's patrol*
   bytes), the running income 3, the production (AIJOB.production*), the searches 8 / 9 (AIJOB.search* / AIJOB.search9*), the trade
   0xb (AIJOB.trade*), the construction event 0xd (AIJOB.construct*, its child list HECHILDLIST, the models
   he_BuildingModels), the mission check 0x4c (AIJOB.missionCheck*) and the alchemist events 0x95 .. 0x98 (AIJOB.recipe*,
   AIJOB.ahmResearch*, AIJOB.ahmDay*; the alchemist records through ahm_types.h), the secret room run 0x99 and its deeds
   (AIJOB.secretRoom*, with AIJOB.spying*), the haunting 0x88 (AIJOB.haunt*) and the breath of decay 0x89 (AIJOB.decay*).
   Open: types: the handlers past 0x570300 other than the plunder / master work / grave care / death due / grave
   training / meeting disease / meeting 0x90 / meeting scene 0x91 / plunder offer lease 0x8b and grave lease 0x92
   alloc / graveyard workers 0x93 alloc ones up to 0x572b90, the grave lease 0x92 run, the graveyard workers 0x93
   run / theft 0x94 (AIJOB.graveTheft*), the gypsy approaches 0x573760 .. 0x573c20 and the curse 0x9e / slowdown 0x9f /
   trial scene 0xa0 / petty loss 0xa3 / event good 0xa4 handlers (0x573f20 .. 0x5755c0) still read the event and
   message records through raw offsets
   Open: head: ai.h is not included (ai_FINVIEW stands in), nor are anm.h f3snd.h hmt.h hst.h menu.h; the @original
   cast macros next to the includes keep the spellings the definitions disagree with: util_RandomInt
   (he_RunInnSim).
   Open: data: 0x6faa80 he_EventSlots_tbl, 0x6faa60 he_BarView_val, 0x6f262c he_ActiveSlot, 0x6f2630 he_SlotConfirmed,
   0x6f2634 he_ReaperMusic, 0x6f2638 he_PatrolBuilding, 0x6f263c he_MessageFilterMask, 0x6f2624 he_FindFirst, 0x6f2628 he_FindUnused, 0x6fa0e0 he_OptsPathArr,
   owner he or main (typed in place in main.c's gap block; he.c and sv.c use them, they lie among main.c's data / bss).
   Open: data: 0x5ebb40 ai_FloatHundred (VC6's pooled 100.0f: lc.c's view, defined in main.c's rdata gap block, owner
   lc or main).
   Open: types: SVFRAME / the frame stack view is declared in sv.c, lc.c and here (it belongs in sv_types.h).
   unit of rea 8cef7d5b (src/game/he.c); boundaries in decl/text.dcl */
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
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
#define util_RandomInt ((int (*)(unsigned short))util_Random)  /* 0x42ec00 as tr.c defines it (the headers declare it unsigned short): @original he_RunInnSim reads the full int result (util_Random(4) + 3, no 16-bit mask); every other caller of this unit reads 16 bits */
/* clang-format on */
int gm_SumListMoney(
    void *
        list); /* f3gmt.c, folded into gm_SumListAmounts 0x509e30: he_AllocTheft pushes only the list */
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
/* 0x53d430, the allocation handler of an event of an unknown type (debug text only) */

void he_AllocNone(AIJOB *e) {
  char buf[256];

  sprintf(buf, "he_AllocNone(): Invalid HE-Type : %i, von Spieler %s", e->kind,
          ai_Chars[e->chr].name);
}
/* 0x53d470, the run handler of an event of an unknown type (debug text only) */

void he_RunNone(AIJOB *e) {
  char buf[256];

  sprintf(buf, "he_RunNone(): Invalid HE-Type : %i, von Spieler %s", e->kind,
          ai_Chars[e->chr].name);
}
/* 0x53d4b0, the init of the event module: registers the alloc / run handlers of the types 0 and 1, runs the init of the other event modules (0x553060 .. 0x573260; non 0 = failed) and clears the tables */

int he_InitEvents(void) {
  if (he_SetEventHandlers(0, he_AllocNone, he_RunNone) != 0)
    return 1;
  if (he_SetEventHandlers(1, he_NoHandler, he_NoHandler) != 0)
    return 1;
  if (he_RegisterEventTypes22() != 0)
    return 1;
  if (he_RegisterEventTypes02() != 0)
    return 1;
  if (he_RegisterEventTypes03() != 0)
    return 1;
  if (he_RegisterEventTypes88() != 0)
    return 1;
  if (he_RegisterEventTypes95() != 0)
    return 1;
  if (he_RegisterEventTypes99() != 0)
    return 1;
  if (he_RegisterEventTypes9d() != 0)
    return 1;
  if (he_RegisterEventTypeA2() != 0)
    return 1;
  memset(gm_CarryRecords, 0, sizeof(gm_CarryRecords));
  memset(he_ApEvents, 0, sizeof(he_ApEvents));
  memset(he_GraphicsInfos_arr, 0, sizeof(he_GraphicsInfos_arr));
  return 0;
}
/* 0x53d590, frees every used record (0x14c bytes each from 0x6fab40) up to 0x6f261c */

void he_FreeEvents(void) {
  AIJOB *p;
  int i = 0;

  if (he_EventTop >= 0) {
    p = he_Evts;
    do {
      if ((intptr_t)p >= (intptr_t)&he_Evts[0x400])
        return;
      if (p->kind != 0)
        he_FreeEvent(p);
      i++;
      p++;
    } while (i <= he_EventTop);
  }
}
/* 0x53d5d0, frees the records, then asks 0x52a040 three times */

int he_ReleaseEvents(void) {
  he_FreeEvents();
  if (sv_ReturnZero() != 0)
    return 1;
  if (sv_ReturnZero() != 0)
    return 1;
  return sv_ReturnZero() != 0;
}
/* 0x53d600, sets the alloc / run handlers of the event type `type` (0 .. 0xa6; 1 = type out of range) */

int he_SetEventHandlers(int type, HEHANDLER alloc, HEHANDLER run) {
  if (type >= 0 && type < 0xa7) {
    he_AllocHandlersTbl[type] = alloc;
    he_aRunHandlers[type] = run;
    return 0;
  }
  return 1;
}
/* 0x53d630, makes room in the 16 slots: finds the slot whose event started earliest, releases the slot and frees the event (he_ReleaseSlot / he_FreeEvent) and returns 0xf; -1 when no slot holds an event */

int he_FreeOldestSlot(void) {
  AITIME oldest;
  AIJOB *best = 0;
  int bi = -1;
  int i;

  oldest = ai_Time_rec;
  for (i = 0; i < 16; i++) {
    if (he_EventSlots_tbl[i].ev != 0 && he_EventSlots_tbl[i].obj != -1 &&
        gm_CompareTime(&he_EventSlots_tbl[i].ev->start, &oldest) < 0) {
      oldest = he_EventSlots_tbl[i].ev->start;
      best = he_EventSlots_tbl[i].ev;
      bi = i;
    }
  }
  if (best != 0) {
    he_ReleaseSlot(best);
    he_FreeEvent(best);
    return 0xf;
  }
  if (bi != -1) {
    /* clang-format off */
    __asm int 3
    /* clang-format on */
  }
  return bi;
}
/* 0x53d6f0, gives the event `ev` a slot of the event bar (only with its option 8; 1: not shown in the bar, 2: no slot free
   nor freed by he_FreeOldestSlot): the slot's picture object (pic, at 32 * the slot index) and its event window, the view
   form opened at (x, y); the slot is kept in the event's slot field; 0 */

#ifdef DCP_TARGET_tl
int he_OpenEventSlot(AIJOB *job, short x, short y, char *form, int pic) {
#else
int he_OpenEventSlot(AIJOB *job, int x, int y, char *form, int pic) {
#endif
  int i;

  if ((job->opts & 8) == 0) {
    job->slot = 0;
    return 1;
  }
  for (i = 0; i < 16; i++)
    if (he_EventSlots_tbl[i].obj == -1)
      break;
  if (i >= 16)
    i = he_FreeOldestSlot();
  if (i == -1) {
    job->slot = 0;
    return 2;
  }
  if (i > he_LastSlot)
    he_LastSlot = i;
  d2_SetForm(he_BarView_val, 0);
  job->slot = &he_EventSlots_tbl[i];
  job->slot->ev = job;
  job->slot->obj = d2_WinOpenPic(i << 5, 0, pic, d2_LastWindow);
  d2_Objs_ptr[job->slot->obj].checkable = 1;
  job->slot->win = d2_OpenForm(x, y, form);
  d2_PlaceMainWindow(job->slot->win, 3);
  d2_SetViewEnabled(job->slot->win, 0);
  if (job->slot->obj == -1) {
    /* clang-format off */
    __asm int 3
    /* clang-format on */
  }
  if (job->slot->win == -1) {
    /* clang-format off */
    __asm int 3
    /* clang-format on */
  }
  return 0;
}
/* 0x53d800, releases the slot of the event `ev`: removes its picture object and closes its window, moves the events of
   the slots after the first free one down by one (their objects 32 to the left, d2_MoveObj) and sets he_LastSlot to the
   highest slot still used */

void he_ReleaseSlot(AIJOB *job) {
  int i, k;

  if (job->slot == 0)
    return;
  if (job->slot->obj != -1) {
    d2_SetForm(he_BarView_val, 0);
    d2_RemoveObj(job->slot->obj);
    job->slot->obj = -1;
  } else {
    /* clang-format off */
    __asm int 3
    /* clang-format on */
  }
  if (job->slot->win != -1) {
    d2_CloseView(job->slot->win);
    job->slot->win = -1;
  }
  if (he_ActiveSlot == job->slot)
    he_ActiveSlot = 0;
  job->slot = 0;
  for (i = 0; i < 16; i++)
    if (he_EventSlots_tbl[i].obj == -1)
      break;
  if (i < 16) {
    do {
      if (i < 15 && he_EventSlots_tbl[i + 1].obj != -1) {
        he_EventSlots_tbl[i].obj = he_EventSlots_tbl[i + 1].obj;
        he_EventSlots_tbl[i].ev = he_EventSlots_tbl[i + 1].ev;
        he_EventSlots_tbl[i].win = he_EventSlots_tbl[i + 1].win;
        he_EventSlots_tbl[i].ev->slot = &he_EventSlots_tbl[i];
        he_EventSlots_tbl[i + 1].obj = -1;
        he_EventSlots_tbl[i + 1].ev = 0;
        he_EventSlots_tbl[i + 1].win = -1;
        if (he_EventSlots_tbl[i].obj == -1 && he_EventSlots_tbl[i].ev != 0) {
          /* clang-format off */
          __asm int 3
          /* clang-format on */
        }
      }
      k = he_EventSlots_tbl[i].obj;
      if (k != -1)
        d2_MoveObj(d2_Objs_ptr[k].x - 0x20, d2_Objs_ptr[k].y, k);
    } while (++i < 16);
  }
  for (i = 0; i < 16; i++)
    if (he_EventSlots_tbl[i].obj != -1)
      he_LastSlot = i;
}
/* 0x53d930, creates the panel "Panel\Event_Leiste" (bottom right: screen size - 0x7d / - 0x21) and frees all slots */

void he_CreateEventBar(void) {
  int i;

  he_BarView_val = d2_OpenForm(0, 0, "Panel\\Event_Leiste");
  d2_SetForm(he_BarView_val, 0);
  d2_MoveObj(d2_ScreenWidth - 0x7d, d2_ScreenHVar - 0x21,
             d2_WinsTbl[d2_LastWindow].parent);
  for (i = 0; i < 16; i++)
    he_EventSlots_tbl[i].obj = -1;
  d2_SetViewEnabled(he_BarView_val, 0);
}
/* 0x53d9b0, closes every used slot and the event bar panel */

void he_CloseEventSlots(void) {
  HEEVSLOT *s;

  for (s = he_EventSlots_tbl; (int)s < (int)(he_EventSlots_tbl + 16); s++)
    if (s->obj != -1)
      he_ReleaseSlot(s->ev);
  d2_CloseView(he_BarView_val);
}
/* 0x53d9f0, shows / hides the event bar for the player slot `pl` (0xffff = hide): a bar already shown first hides its
   event windows and moves to the bottom right of the screen hidden; shown, he_LastSlot is the first free slot and
   he_BarShown the bar's view, hidden both are -1 */

void he_ShowEventBar(int pl) {
  int i;

  if (he_BarShown != -1) {
    for (i = 0; i < 16; i++)
      if (he_EventSlots_tbl[i].obj != -1 && he_EventSlots_tbl[i].win != -1)
        d2_SetViewEnabled(he_EventSlots_tbl[i].win, 0);
    d2_SetForm(he_BarView_val, 0);
    d2_MoveObj(d2_ScreenWidth - 0x7d, d2_ScreenHVar - 0x21,
               d2_WinsTbl[d2_LastWindow].parent);
    d2_SetViewEnabled(he_BarView_val, 0);
  }
  if (pl != 0xffff) {
    d2_SetViewEnabled(he_BarView_val, 1);
    for (i = 0; i < 16; i++)
      if (he_EventSlots_tbl[i].obj == -1)
        break;
    he_LastSlot = i;
    he_BarShown = he_BarView_val;
    return;
  }
  he_LastSlot = -1;
  he_BarShown = -1;
}
/* 0x53dad0, sets the state of the event bar panel */

void he_SetBarEnabled(int state) {
  if (he_BarShown != -1)
    d2_SetViewEnabled(he_BarView_val, state);
}

/* the quick jump marker (0x6333e0): set when the active event is a type 0x11 record with bit 0x40 at +0xf0 or a type 0x87 record, outside the network games */
#define HE_PAUSES(e)                                                           \
  ((e) != 0 &&                                                                 \
   ((e)->kind == 0x11 && ((e)->modes & 0x40) != 0 || (e)->kind == 0x87) &&     \
   (ai_GameFlags & 4) ==                                                       \
       0) /* the event pauses the game while its window is active (kinds 0x11 with mode 0x40, 0x87; not with game flag 4) */

/* 0x53daf0, picks the active event window (he_ActiveSlot): drops the active slot whose object is no longer checked (hides
   its window, unpauses), then activates each used slot whose object is checked: the previous one's window hidden and
   its object unchecked, the new one's window shown and raised; an event of HE_PAUSES pauses the game (tb_Paused) */
void he_PickActiveEvent(void) {
  int i;

  if (he_BarShown != -1) {
    if (he_ActiveSlot != 0 && he_ActiveSlot->obj != -1 &&
        d2_Objs_ptr[he_ActiveSlot->obj].checked == 0) {
      if (he_ActiveSlot->win != 0)
        d2_SetViewEnabled(he_ActiveSlot->win, 0);
      if (HE_PAUSES(he_ActiveSlot->ev))
        tb_Paused = 0;
      he_ActiveSlot = 0;
    }
    for (i = 0; i < 16; i++) {
      if (he_EventSlots_tbl[i].obj != -1 && he_ActiveSlot != &he_EventSlots_tbl[i] &&
          d2_Objs_ptr[he_EventSlots_tbl[i].obj].checked != 0) {
        if (he_ActiveSlot != 0 && he_ActiveSlot->win != -1) {
          if (he_ActiveSlot->win != 0)
            d2_SetViewEnabled(he_ActiveSlot->win, 0);
          if (he_ActiveSlot->obj != -1) {
            d2_Objs_ptr[he_ActiveSlot->obj].checked = 0;
            d2_Objs_ptr[he_ActiveSlot->obj].highlighted = 0;
          }
          if (HE_PAUSES(he_ActiveSlot->ev))
            tb_Paused = 0;
          he_ActiveSlot = &he_EventSlots_tbl[i];
        } else
          he_ActiveSlot = &he_EventSlots_tbl[i];
        d2_SetViewEnabled(he_ActiveSlot->win, 1);
        d2_RaiseViewWindows(he_ActiveSlot->win);
        if (HE_PAUSES(he_ActiveSlot->ev))
          tb_Paused = 1;
      }
    }
  }
}
/* 0x53dcb0, makes the slot `sl` the active event window (0x6f262c), closing the previous one */

void he_ActivateSlot(HEEVSLOT *sl) {
  HEEVSLOT *s = sl;

  if (he_BarShown != -1) {
    if (he_ActiveSlot != 0) {
      if (he_ActiveSlot->obj != -1)
        d2_SetObjValue(he_ActiveSlot->obj, 0);
      d2_SetViewEnabled(he_ActiveSlot->win, 0);
      if (HE_PAUSES(he_ActiveSlot->ev))
        tb_Paused = 0;
      he_ActiveSlot = 0;
    }
    if (s != 0 && s->win != -1) {
      if (s->obj != -1)
        d2_SetObjValue(s->obj, 1);
      d2_SetViewEnabled(s->win, 1);
      d2_RaiseViewWindows(s->win);
      if (HE_PAUSES(s->ev))
        tb_Paused = 1;
    }
    he_ActiveSlot = s;
  }
}

/* 0x53dda0, sends the news message 0x11 (message flags 9) to the character `pid`, which must be of kind 6 / 7 (else -1):
   from `from`, the news id `news` (arg[0]), the text flags `tflags` (| 0x10 when `text2` follows the text behind its NUL);
   cm_SendLongMessageText's result */
int he_ShowNews(int pid, int from, char *text, int tflags, int news,
                char *text2) {
  AIMSG msg;
  char buf[0x1fa0];
  unsigned char *ch;
  unsigned char fl;
  int n, ret;

  ch = (unsigned char *)gm_FindChar(pid);
  if (ch == 0 || (ch[2] != 6 && ch[2] != 7)) /* AICHAR.kind */
    return -1;
  fl = (unsigned char)tflags;
  memset(&msg, 0, sizeof(msg));
  msg.to = pid;
  msg.fromId = from;
  msg.type = 0x11;
  msg.flags = 9;
  msg.arg[0] = news;
  msg.textFlags = fl;
  strcpy(buf, text);
  n = strlen(text) + 1;
  if (text2 == 0 || *text2 == 0) {
    ret = cm_SendLongMessageText(&msg, n, text);
  } else {
    memcpy(buf + n, text2, strlen(text2) + 1);
    fl |= 0x10;
    msg.textFlags = fl;
    ret = cm_SendLongMessageText(&msg, strlen(text2) + n + 1, buf);
  }
  return ret;
}
/* 0x53dee0, sends the news message 0x11 (message flags 9) with a quick jump to the player `pid`: from `from`, the news
   id `news` (arg[0], as he_ShowNews), the object `obj` and the second id `obj2` (arg[1] / arg[2]; callers pass a
   building id and an item object or -1), the contact name `jump` at +0x68 (at most 0x30 bytes with its NUL, else
   an error), the text flags `tflags` | 2 (| 0x10 when `text2` follows the text behind its NUL) */
void he_MessageBoxQuickjump(int pid, int from, char *text, int tflags, int news,
                            int obj, int obj2, char *jump, char *text2) {
  AIMSG msg;
  char buf[0x1fa0];
  int n;
  unsigned char fl;

  memset(&msg, 0, sizeof(msg));
  msg.type = 0x11;
  msg.to = pid;
  msg.fromId = from;
  msg.flags = 9;
  if (jump != 0) {
    if (strlen(jump) + 1 > 0x30)
      err_Message("he_MessageBoxQuickjump(): contactname is too long!");
    else
      strcpy((char *)&msg.arg[4],
             jump); /* 0x68: the contact name, over arg[4..] (up to 0x98) */
  }
  msg.arg[0] = news;
  fl = (unsigned char)tflags | 2;
  msg.arg[1] = obj;
  msg.textFlags = fl;
  msg.arg[2] = obj2;
  strcpy(buf, text);
  n = strlen(text) + 1;
  if (text2 == 0 || *text2 == 0) {
    cm_SendLongMessageText(&msg, n, text);
    return;
  }
  memcpy(buf + n, text2, strlen(text2) + 1);
  fl |= 0x10;
  msg.textFlags = fl;
  cm_SendLongMessageText(&msg, strlen(text2) + n + 1, buf);
}

#include <stdarg.h>
#include <math.h>
void he_AllocDueIsStart(AIJOB *ev);

struct D3OBJECT;
void sv_PumpNet();
int sprintf(char *buf, const char *fmt, ...);

/* HE_SET_CLOCK: the game clock (0x770ae0 ..) into a message at +0x28 .. +0x34, flag byte 2 at +0x36 */

/* 0x53e040, creates the event record of the message `m`: its type needs both an alloc and a run handler (< 0xa7) and its
   receiver `to` (unless -1) must be a character; takes the first free of the 0x400 records he_Evts (raising
   he_EventTop), copies the message into it (the character's index and netId, the new event id ai_EventId, the
   words, the time, the flags, the ids and the arguments 0x58.. to 0xac..), lists it in he_QuickList when it is
   shown in the event bar (flags 8, he_QuickTop), calls the alloc handler and counts it (he_EventCnt); 0 when it
   cannot */
AIJOB *he_CreateEvent(AIMSG *msg) {
  AICHAR *ch = 0;
  AIJOB *ev;
  int i, j, k;

  if (msg->type >= 0xa7 || he_AllocHandlersTbl[msg->type] == 0 ||
      he_aRunHandlers[msg->type] == 0)
    return 0;
  if (msg->to != -1 && (ch = gm_FindChar(msg->to)) == 0)
    return 0;
  for (i = 0; i < 0x400; i++)
    if (he_Evts[i].kind == 0)
      break;
  if (i == 0x400)
    return 0;
  ev = &he_Evts[i];
  if (i > he_EventTop)
    he_EventTop = i;
  if (msg->to == -1) {
    ev->netId = -1;
    ev->chr = 0xffff;
  } else {
    ev->netId = ch->netId;
    ev->chr = ch->id;
  }
  if (msg->flags & 8) {
    for (j = 0; j < 0x100; j++)
      if (he_QuickList[j] == 0)
        break;
    if (j == 0x100)
      return 0;
    he_QuickList[j] = ev;
    if (j > he_QuickTop)
      he_QuickTop = j;
  }
  ev->kind = msg->type;
  ev->id = ai_EventId;
  ai_EventId++;
  ev->from = msg->fromId;
  for (k = 0; k < 0xc; k++)
    ev->words14[k] = (&msg->nIds)[k]; /* the message words +0x10..+0x3f */
  ev->start = msg->time;
  ev->opts = msg->flags;
  ev->stage = 0;
  ev->slot = 0;
  ev->text = 0;
  ev->exSlot = -1;
  for (k = 0; k < 8; k++)
    ev->ids[k] = msg->ids[k];
  memcpy(ev->tail, msg->arg, 0xa0); /* the arguments 0x58..0xf8 */
  he_AllocHandlersTbl[msg->type](ev);
  he_EventCnt++;
  return ev;
}
/* 0x53e1f0, frees the event record `ev`: its message box text (+0x7c), its entry in he_QuickList when it is shown in the
   event bar (flags 8: releases its slot first, shrinks he_QuickTop), counts it off (he_EventCnt), clears it and,
   when it was the last used record, shrinks he_EventTop */
void he_FreeEvent(AIJOB *ev) {
  AIJOB *q;
  int i, t;

  if (ev == 0)
    return;
  if (ev->text != 0) {
    mem_Free(ev->text);
    ev->text = 0;
  }
  if (ev->opts & 8) {
    for (i = 0; i < 0x100; i++)
      if (he_QuickList[i] == ev)
        break;
    q = he_QuickList[i];
    if (q != ev)
      return;
    if (q->slot != 0 && q->slot->win != -1)
      he_ReleaseSlot(q);
    t = he_QuickTop;
    he_QuickList[i] = 0;
    if (i == t) {
      for (; t >= 0 && he_QuickList[t] == 0; t--)
        ;
      he_QuickTop = t < 0 ? 0 : t;
    }
  }
  he_EventCnt--;
  memset(ev, 0, sizeof(AIJOB));
  if (ev == &he_Evts[he_EventTop]) {
    t = he_EventTop;
    for (; t >= 0 && he_Evts[t].kind == 0; t--)
      ;
    he_EventTop = t < 0 ? 0 : t;
  }
}

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between he_FreeEvent and he_NextEvent) are ours, the
   minimum that has the fitted key (112, 7): 18 stores through p, 7 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_he_1(int *p, int a) {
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
  p[16] = a;
  p[17] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
}
#endif
/* 0x53e300, the next event record after main_CursorPtr that passes he_FindEvent's filter (he_FindKind, he_FindId, he_FindChr,
   he_FindFrom; a record whose first filters matched stays matched through the free records after it), up to the last
   used record he_EventTop (an error when that is out of range); 0 at the end */
AIJOB *he_NextEvent(void) {
  char ok = 0;
  AIJOB *last = 0;
  char match;

  if (he_EventTop < 0 || he_EventTop >= 0x400)
    err_Message("he_fn_Handlung(): invalid Handlungen_LAST");
  else
    last = &he_Evts[he_EventTop];
  if (main_CursorPtr == 0 || main_CursorPtr == last || main_CursorPtr > last)
    return 0;
  if (he_FindFirst != 0)
    he_FindFirst = 0;
  else
    main_CursorPtr++;
  for (;;) {
    if (main_CursorPtr->kind != 0) {
      match = 1;
      if (he_FindKind != 0xff) {
        if ((unsigned char)main_CursorPtr->kind == he_FindKind)
          ok = 1;
        else {
          ok = 0;
          match = 0;
        }
      }
      if (match && he_FindId != -1) {
        if (main_CursorPtr->id == he_FindId)
          ok = 1;
        else {
          ok = 0;
          match = 0;
        }
      }
      if (match && he_FindChr != 0xffff) {
        if (main_CursorPtr->chr == he_FindChr)
          ok = 1;
        else {
          ok = 0;
          match = 0;
        }
      }
      if (match && he_FindFrom != -1) {
        if (main_CursorPtr->from == he_FindFrom)
          ok = 1;
        else {
          ok = 0;
          match = 0;
        }
      }
    }
    if (ok)
      break;
    if (main_CursorPtr >= last) {
      main_CursorPtr = 0;
      break;
    }
    main_CursorPtr++;
  }
  return main_CursorPtr;
}
/* 0x53e400, starts a search of the event records: n pairs (key, value) set the filter, key 0 the kind (he_FindKind),
   1 the event id (he_FindId), 2 the character index (he_FindChr), 3 the sending building (he_FindFrom), the others
   unset; puts main_CursorPtr on the first used record (0 when there is none) and returns he_NextEvent's first match */
AIJOB *he_FindEvent(int n, ...) {
  va_list ap;
  int i;

  he_FindKind = 0xff;
  he_FindId = -1;
  he_FindChr = 0xffff;
  he_FindFrom = -1;
  he_FindFirst = 1;
  he_FindUnused = 0;
  va_start(ap, n);
  for (i = n; i > 0; i--) {
    switch ((unsigned char)va_arg(ap, int)) {
    case 0:
      he_FindKind = (unsigned char)va_arg(ap, int);
      break;
    case 1:
      he_FindId = va_arg(ap, int);
      break;
    case 2:
      he_FindChr = (unsigned short)va_arg(ap, int);
      break;
    case 3:
      he_FindFrom = va_arg(ap, int);
      break;
    }
  }
  va_end(ap);
  main_CursorPtr = he_Evts;
  for (i = 0; main_CursorPtr->kind == 0; i++) {
    if (i >= 0x400)
      break;
    main_CursorPtr++;
  }
  if (i >= 0x400)
    main_CursorPtr = 0;
  return he_NextEvent();
}

/* 0x53e4e0, spreads the gfx infos over the object `obj` (at most 0x20) on a circle around its position: radius 100 (0 for
   a single one), each at half its own height above obj's top */
void he_SpreadGfxInfos(D3OBJECT *obj) {
  int cnt = 0;
  HEGFXINFO *list[32];
  D3VECTOR4 pos;
  float lo, hi, rad, ang;
  int i;
  D3VECTOR4 at;

  for (i = 0; i < 0x40; i++) {
    if (cnt >= 0x20)
      break;
    if (he_GraphicsInfos_arr[i].parent == obj)
      list[cnt++] = &he_GraphicsInfos_arr[i];
  }
  rad = 0.0f;
  if (cnt != 1)
    rad = 100.0f;
  d3_PointToWorld(obj, &obj->pos, &pos.v);
  d3t_GetHeightRange(obj, &lo, &hi);
  pos.y = hi;
  for (i = 0; i < cnt; i++) {
    d3t_GetHeightRange(list[i]->obj, &lo, &hi);
    ang = i * 6.2831855f / (float)cnt;
    at.x = (float)(sin(ang) * rad + pos.x);
    at.y = (float)((hi - lo) * 0.5 + pos.y);
    at.z = (float)(cos(ang) * rad + pos.z);
    d3_SetObjectPos(list[i]->obj, &at.v);
  }
}
/* 0x53e5f0, creates the model object `name` of the gfx info `e` at the top of `obj` (its world position, at its
   height's top), parent obj: shadow mask bits 0xc on, saved-with-scene and flag 4 off, kind 5, alpha 0x80, vertex
   colour (0xc0, 0xa0, 0x80), and a two-key path that turns it about y by 64 pi in 0x8c0; then re-spreads obj's
   gfx infos (he_SpreadGfxInfos). The object, 0 when it could not be created */
D3OBJECT *he_CreateGfxObject(HEGFXINFO *e, char *name, D3OBJECT *obj) {
  D3TEXFLAGS alpha;
  D3ANIMFLAGS f;
  D3VECTOR4 pos; /* the engine's padded vector */
  float lo, hi;
  D3OBJECT *o;
  D3ANIMKEY keys[2];

  d3_PointToWorld(obj, &obj->pos, &pos.v);
  d3t_GetHeightRange(obj, &lo, &hi);
  pos.y = hi;
  o = d3_CreateObject(0, &pos.v, &d3_Origin.v, name);
  e->obj = o;
  e->parent = obj;
  if (o != 0) {
    o->D3OF_SCENESAVED_B &= ~D3OF_SCENESAVED;
    o->stateFlags |= D3OF_TRANSIENT;
    o->flags &= ~D3OF_INQUAD;
    o->kind = 5;
    alpha.all = 0;
    alpha.b[2] = 1;
    alpha.b[0] = 0x80;
    d3_SetObjectAlpha(o, o->info, alpha);
    d3t_SetColor(o, 0xc0, 0xa0, 0x80);
    memset(&f, 0, sizeof(f));
    keys[0].time = 0x8c0;
    keys[1].rot.y = 201.06193f; /* 64 pi */
    f.b[1] &= ~0x14;
    f.b[8] |= 2;
    f.b[1] &= ~8;
    f.b[0] = 0;
    f.b[1] &= ~1;
    keys[0].rot.x = 0.0f;
    keys[0].rot.y = 0.0f;
    keys[0].rot.z = 0.0f;
    keys[0].pos.x = 0.0f;
    keys[0].pos.y = 0.0f;
    keys[0].pos.z = 0.0f;
    keys[1].rot.x = 0.0f;
    keys[1].rot.z = 0.0f;
    keys[1].pos.x = 0.0f;
    keys[1].pos.y = 0.0f;
    keys[1].pos.z = 0.0f;
    d3anim_CreatePath(o, f, 2, keys);
    he_SpreadGfxInfos(obj);
  }
  return o;
}
/* 0x53e780, adds a gfx info for the event `ev`: the model `name` over the object `parent` in the first free of the 0x40
   he_GraphicsInfos_arr (he_CreateGfxObject), with the 3D option (ai_GameSwitches byte 3) only; an unknown parent gives the
   message "he_CreateGfxInfo(): invalid parent :%s" (formatted, never shown; %s prints the parent's name at its
   offset 0). Selects scene 0 meanwhile */
void he_CreateGfxInfo(AIJOB *ev, char *name, D3OBJECT *parent) {
  int scene = d3_CurrentScene;
  int i;
  HEGFXINFO *e;
  char buf[0x200];

  if (ai_GameSwitches.byte[3] != 0) {
    for (i = 0; i < 0x40; i++) {
      if (he_GraphicsInfos_arr[i].ev == 0)
        break;
    }
    if (i != 0x40) {
      e = &he_GraphicsInfos_arr[i];
      d3if_SelectScene(0, 1);
      if (d3_FindObject(0, 0x40, parent, 0) == 0) {
        sprintf(buf, "he_CreateGfxInfo(): invalid parent :%s", parent->name);
        d3if_SelectScene(scene, 1);
      } else {
        e->ev = ev;
        e->eventId = ev->id;
        e->parent = 0;
        ev->gfx = e;
        he_CreateGfxObject(e, name, parent);
        d3if_SelectScene(scene, 1);
      }
    }
  }
}
/* 0x53e840, removes the gfx info `e` (frees its object, re-spreads the others on the same parent) */

void he_FreeGfxInfo(HEGFXINFO *g) {
  int sv;
  D3OBJECT *par = g->parent;

  if (g->obj != 0) {
    sv = d3_CurrentScene;
    g->parent = 0;
    d3if_SelectScene(0, 1);
    if (par != 0) {
      if (d3_FindObject(0, 0x1c0, par, 0) != 0)
        he_SpreadGfxInfos(par);
    }
    d3if_Delete(g->obj);
    g->obj = 0;
    d3if_SelectScene(sv, 1);
  }
  g->ev = 0;
  g->eventId = -1;
}
/* 0x53e8b0, adds the gfx info of the event `ev` by its kind when it has none (3D option only): 0x1b a coin, 0x1c / 0x1e
   a gold (saw) hammer, 0x1f / 2 a plus hammer, 0x40 binoculars (the player's), 0x1a blows over the event's building;
   an exclamation mark over the notice board (0x35, the player's tribute collector, scene 0), the tribune (0x6b at stage
   2, scene 0, unless the player's flags1c8 has 0x20000) or the building of a kind 4 event of the player with argc8 */
void he_AddEventGfxInfo(AIJOB *ev) {
  AIBLD *b;
  unsigned short *ch;
  D3OBJECT *o;

  if (ai_GameSwitches.byte[3] == 0)
    return;
  if (ev->gfx != 0)
    return;
  switch ((unsigned char)ev->kind) {
  case 0x1b:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0)
      he_CreateGfxInfo(ev, "he_muenze", b->object);
    break;
  case 0x1c:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0 && b->object != 0)
      he_CreateGfxInfo(ev, "he_hammer_gold", b->object);
    break;
  case 0x1e:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0 && b->object != 0)
      he_CreateGfxInfo(ev, "he_saege_hammer_gold", b->object);
    break;
  case 0x1f:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0 && b->object != 0)
      he_CreateGfxInfo(ev, "he_plus_hammer", b->object);
    break;
  case 2:
    b = gm_FindBuildingById(ev->from);
    if (b != 0 && b->object != 0)
      he_CreateGfxInfo(ev, "he_plus_hammer", b->object);
    break;
  case 0x40:
    b = gm_FindBuildingById(ev->bldId);
    if (b != 0 && b->object != 0 && ev->chr == ai_PlayerId)
      he_CreateGfxInfo(ev, "he_fernglas", b->object);
    break;
  case 0x35:
    ch = (unsigned short *)gm_FindChar(ev->idbc);
    if (ch != 0 && *ch == ai_PlayerId && d3_CurrentScene == 0) {
      o = d3_FindObject(0, 0x40, 0, "ob_SCHWARZES_BRETT");
      if (o != 0)
        he_CreateGfxInfo(ev, "he_ausrufezeichen", o);
    }
    break;
  case 0x6b:
    if (ev->stage == 2 && d3_CurrentScene == 0 &&
        (ai_Chars[ai_PlayerId].flags1c8 & 0x20000) == 0) {
      o = d3_FindObject(0, 0x40, 0, "ob_TRIBUENE");
      if (o != 0)
        he_CreateGfxInfo(ev, "he_ausrufezeichen", o);
    }
    break;
  case 0x1a:
    b = gm_FindBuildingById(ev->bldd0);
    if (b != 0 && b->object != 0)
      he_CreateGfxInfo(ev, "he_schlaege", b->object);
    break;
  case 4:
    if (ev->chr == ai_PlayerId && ev->argc8 != 0) {
      b = gm_FindBuildingById(ev->idbc);
      if (b != 0 && b->object != 0)
        he_CreateGfxInfo(ev, "he_ausrufezeichen", b->object);
    }
    break;
  }
}
/* 0x53eba0, removes the gfx infos whose parent changed or when the 3D option is off */

void he_RemoveStaleGfxInfos(void) {
  HEGFXINFO *p;

  for (p = he_GraphicsInfos_arr; (int)p < (int)(he_GraphicsInfos_arr + 0x40); p++)
    if (p->ev != 0 && (p->ev->id != p->eventId || ai_GameSwitches.byte[3] == 0))
      he_FreeGfxInfo(p);
}
/* 0x53ebe0, removes the gfx infos of the object `obj` */

void he_RemoveGfxInfos(D3OBJECT *obj) {
  HEGFXINFO *p = he_GraphicsInfos_arr;

  do {
    if (p->parent == obj)
      he_FreeGfxInfo(p);
    p++;
  } while ((intptr_t)p < (intptr_t)&he_GraphicsInfos_arr[0x40]);
}
/* 0x53ec10, calls 0x4471b0 for the gfx infos of the object `obj` */

void he_ShowObjectInfos(D3OBJECT *obj, int a) {
  HEGFXINFO *p = he_GraphicsInfos_arr;

  do {
    if (p->parent == obj)
      d3if_Show(p->obj, a);
    p++;
  } while ((intptr_t)&p->obj < (intptr_t)&he_GraphicsInfos_arr[0x40].obj);
}
/* 0x53ec40, makes the event `r` due now (stage -2, end = the game clock) when its character is gone (another netId
   or kind 0xf) or dead (health 0) for the kinds of the list */

void he_RecheckEventPerson(AIJOB *ev) {
  unsigned short us = ev->chr;

  if (us == 0xffff)
    return;
  if (ai_Chars[us].netId != ev->netId || ai_Chars[us].kind == 0xf)
    goto reset;
  if (ai_Chars[us].health > 0)
    return;
  switch ((unsigned char)ev->kind) {
  case 0x16:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x41:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x4a:
  case 0x4b:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x69:
  case 0x6a:
  case 0x6f:
  case 0x7e:
    break;
  default:
    return;
  }
reset:
  ev->stage = -2;
  ev->end = ai_Time_rec;
}
/* 0x53ed40, runs 0x53ec40 on every record of the player *pl (type 2 filter) */

void he_RecheckPersonEvents(unsigned short *pl) {
  AIJOB *iv = he_FindEvent(1, 2, *pl);

  while (iv != 0) {
    he_RecheckEventPerson(iv);
    iv = he_NextEvent();
  }
}
/* 0x53ed70, the per-frame run of the event records: updates the gfx infos, then calls the run handler (0x758600) of every record (not 0x18 flagged) that is due */

void he_RunEvents(void) {
  int iv, i;
  AIJOB *pb;

  he_RemoveStaleGfxInfos();
  i = 0;
  if (he_EventTop >= 0) {
    pb = he_Evts;
    do {
      if ((int)pb >= (int)(he_Evts + 0x400))
        return;
      if (pb->kind != 0 && (pb->opts & 0x18) == 0) {
        he_AddEventGfxInfo(pb);
        iv = gm_CompareTime(&ai_Time_rec, &pb->end);
        if (iv > 0 && (unsigned char)pb->kind < 0xa7) {
          he_RecheckEventPerson(pb);
          he_aRunHandlers[(unsigned char)pb->kind](pb);
        }
      }
      i++;
      pb++;
    } while (i <= he_EventTop);
  }
}
/* 0x53edf0, runs the run handler of the quick list records (0x74db40) */

void he_RunQuickList(void) {
  AIJOB *pb;
  int i = 0;

  if (he_QuickTop >= 0) {
    do {
      if (i >= 0x100)
        return;
      pb = he_QuickList[i];
      if (pb != 0 && pb->kind < 0xa7) {
        he_RecheckEventPerson(pb);
        he_aRunHandlers[pb->kind](pb);
      }
      i++;
    } while (i <= he_QuickTop);
  }
}
/* 0x53ee40, runs the run handler of the records with the option 0x10 (runs every frame) */

void he_RunEveryFrameEvents(void) {
  AIJOB *pb;
  int i = 0;

  if (he_EventTop >= 0) {
    pb = he_Evts;
    do {
      if ((int)pb >= (int)(he_Evts + 0x400))
        return;
      if (pb->kind != 0 && (pb->opts & 0x10) != 0 &&
          (unsigned char)pb->kind < 0xa7) {
        he_RecheckEventPerson(pb);
        he_aRunHandlers[(unsigned char)pb->kind](pb);
      }
      i++;
      pb++;
    } while (i <= he_EventTop);
  }
}
/* 0x53eea0, counts the time to live of the 0x100 carried-goods records (gm_CarryRecords) down, freeing (ref 0) each one
   that reaches 0 */
void he_AgeCarryRecs(void) {
  int i;

  for (i = 0; i < 0x100; i++) {
    if (--gm_CarryRecords[i].ttl == 0)
      gm_CarryRecords[i].ref = 0;
  }
}
/* 0x53eec0, registers the AP event `name` of the character `key` with `income` and `cost` in the first free (no
   income, cost or name) of the 0x100 he_ApEvents, for 2 rounds; 0 when all are used */
HEAPEVENT *he_AddApEvent(int key, char *name, int income, int cost) {
  int i;
  HEAPEVENT *e;

  for (i = 0; i < 0x100; i++) {
    if (he_ApEvents[i].income == 0 && he_ApEvents[i].cost == 0 &&
        he_ApEvents[i].name[0] == 0)
      break;
  }
  if (i >= 0x100) {
    err_Message("he_RegisterApEvent(): Too many ApEvents...");
    return 0;
  }
  e = &he_ApEvents[i];
  e->key = key;
  e->income = income;
  e->cost = cost;
  e->counter = 2;
  strncpy(e->name, name, 0x3f);
  return e;
}
/* 0x53ef50, counts the rounds of the he_ApEvents down; an expired one loses its income, cost and name (is free) */
void he_CountDownApEvents(void) {
  int i;

  for (i = 0; i < 0x100; i++) {
    if (--he_ApEvents[i].counter <= 0) {
      he_ApEvents[i].income = 0;
      he_ApEvents[i].cost = 0;
      he_ApEvents[i].name[0] = 0;
    }
  }
}
/* 0x53ef80, the sum of the values (+8) of the AP events with key (+4) `key` */

int he_SumApEvents(int key) {
  int sum = 0;
  HEAPEVENT *p = he_ApEvents;

  do {
    if (p->income != 0 && p->key == key)
      sum += p->income;
    p++;
  } while ((intptr_t)&p->income < (intptr_t)&he_ApEvents[0x100].income);
  return sum;
}
/* 0x53efb0, the sum of the values (+0xc) of the AP events with key (+4) `key` */

int he_SumApEventCosts(int key) {
  int sum = 0;
  HEAPEVENT *p = he_ApEvents;

  do {
    if (p->cost != 0 && p->key == key)
      sum += p->cost;
    p++;
  } while ((intptr_t)&p->cost < (intptr_t)&he_ApEvents[0x100].cost);
  return sum;
}

/* the 0x6d / 0x6b / 0x7a events of the current player when none exists yet (one message of 0xf8 bytes) */
#define HE_ONCE(typ)                                                           \
  AIMSG m;                                                                     \
  if (he_FindEvent(1, 0, typ) == 0) {                                          \
    memset(&m, 0, sizeof(m));                                                  \
    m.type = typ;                                                              \
    m.fromId = -1;                                                             \
    m.flags = 2;                                                               \
    m.to = ai_Chars[ai_PlayerId].netId;                                        \
    m.time = ai_Time_rec;                                                          \
    cm_SendLongMessage(&m);                                                    \
  }

/* 0x53efe0, posts the event 0x6d (once) */
void he_PostEvent6d(void) { HE_ONCE(0x6d) }
/* 0x53f070, posts the event 0x6b (once) */

void he_PostEvent6b(void) { HE_ONCE(0x6b) }
/* 0x53f100, posts the event 0x7a (once) */

void he_PostEvent7a(void) { HE_ONCE(0x7a) }
/* 0x53f190, posts the tavern event 0x2b for every building of kind 5 / 7 that has none yet (the message's fromId is the
   building); once one building has its event, the rest of the walk posts nothing */
void he_PostEvent2b(void) {
  AIMSG m;
  int found = 0;
  AIJOB *ev;
  AIBLD *b;

  memset(&m, 0, sizeof(m));
  for (b = gm_BuildQuery(1, 5, 7); b != 0; b = gm_BuildNext()) {
    for (ev = he_FindEvent(1, 0, 0x2b); ev != 0; ev = he_NextEvent()) {
      if (ev->from == b->id) {
        found = 1;
        break;
      }
    }
    if (!found) {
      m.type = 0x2b;
      m.time = ai_Time_rec;
      m.flags = 2;
      m.to = ai_PlayerChar->netId;
      m.fromId = b->id;
      m.tavern.mode = 0;
      cm_SendLongMessage(&m);
    }
  }
}
/* 0x53f270, posts the events 0x86 and 0xa2 to the player's character, each when none exists yet */
void he_PostPlayerEvents86a2(void) {
  AIMSG m;

  if (he_FindEvent(1, 0, 0x86) == 0) {
    memset(&m, 0, sizeof(m));
    m.type = 0x86;
    m.to = ai_PlayerChar->netId;
    m.fromId = -1;
    m.flags = 2;
    m.time = ai_Time_rec;
    cm_SendLongMessage(&m);
  }
  if (he_FindEvent(1, 0, 0xa2) == 0) {
    memset(&m, 0, sizeof(m));
    m.type = 0xa2;
    m.to = ai_PlayerChar->netId;
    m.fromId = -1;
    m.flags = 2;
    m.time = ai_Time_rec;
    cm_SendLongMessage(&m);
  }
}
/* 0x53f370, posts the event 0x98 for every building of kind 0x1e (workshop) that has none (he_FindEvent key 3, the
   message's fromId: the building) and an owner (ahm_OwnerChar), to that owner */
void he_PostWorkshopEvents98(void) {
  AIBLD *b;
  AICHAR *o;

  for (b = gm_BuildQuery(1, 5, 0x1e); b != 0; b = gm_BuildNext()) {
    AIMSG m;

    if (he_FindEvent(2, 0, 0x98, 3, b->id) == 0 &&
        (o = ahm_OwnerChar(b)) != 0) {
      memset(&m, 0, sizeof(m));
      m.type = 0x98;
      m.to = o->netId;
      m.fromId = b->id;
      m.flags = 2;
      m.time = ai_Time_rec;
      cm_SendLongMessage(&m);
    }
  }
}
/* 0x53f430, for every inn building (type 0x16) sends the table request "leav" to the four seats of its table (the
   object 0x12d) whose figure is gone, dead (health 0) or a corpse (kind 0xf) ("stammtisch supervisor") */

void he_InnStaffLeave(void) {
  AIBLD *f;
  AIOBJ *r;
  AICHAR *o;
  int k;
  int *p;

  f = gm_BuildQuery(1, 5, 0x16);
  while (f != 0) {
    r = gm_Query(f->objList, 1, 0, 0x120);
    if (r != 0 && (r = gm_Query(r->list, 1, 0, 0x12d)) != 0) {
      p = r->seats;
      for (k = 4; k != 0; k--) {
        if (*p != -1 &&
            ((o = gm_FindChar(*p)) == 0 || o->health == 0 || o->kind == 0xf)) {
          G17TABLEMSG arg;

          arg.op = 0x6c656176;
          arg.bldId = f->id;
          arg.charId = *p;
          cm_BeginGroup("stammtisch supervisor");
          cm_SendTableRequest(&arg);
          cm_EndGroup("stammtisch supervisor");
        }
        p++;
      }
    }
    f = gm_BuildNext();
  }
}
/* 0x53f500, for every inn building (type 0x16) whose job table (object 0x12c) was started more than one year ago sends
   the script message "cler" to clear its dark corner ("clear dunkle ecke") */

void he_ClearInnDarkCorner(void) {
  AIBLD *f;
  AIOBJ *r;

  f = gm_BuildQuery(1, 5, 0x16);
  while (f != 0) {
    r = gm_Query(f->objList, 1, 0, 0x120);
    if (r != 0 && (r = gm_Query(r->list, 1, 0, 300)) != 0 &&
        ai_Time_rec.year - r->cornerYear > 1) {
      int arg
          [5]; /* the 0x14-byte record cm_SendScriptMessage copies; arg[4] left unset */

      arg[0] = 0x636c6572;
      arg[2] = f->id;
      arg[1] = -1;
      arg[3] = -1;
      cm_BeginGroup("clear dunkle ecke");
      cm_SendScriptMessage(arg);
      cm_EndGroup("clear dunkle ecke");
    }
    f = gm_BuildNext();
  }
}
/* 0x53f5b0, tops up the money of the characters of kind 5 and 4 (kind 2 when the year % 4 is its net id & 3) to the
   level 0x640 * (difficulty * 5 + 0x14), from the own player (no source); after 0x20 transfers it waits for the last
   one's send slot */
void he_TopUpCharMoney(void) {
  int i, level, have, n, slot = -1;

  if (ai_Time_rec.year % (ai_Time_rec.year / 10 + 1) == 0) {
    level = (ai_Difficulty * 5 + 0x14) * 0x640;
    n = 0;
    for (i = 0; i < 768; i++) {
      if (ai_Chars[i].kind == 5) {
        have = gm_GetGoodsValue(&ai_Chars[i]);
        if (have < level) {
          slot = cm_SendMoveGoods(ai_Chars[i].netId, -1, ai_OwnPlayer,
                                  level - have);
          n++;
        }
      } else if (ai_Chars[i].kind == 4 ||
                 (ai_Chars[i].kind == 2 &&
                  ai_Time_rec.year % 4 == (int)(ai_Chars[i].netId & 3))) {
        have = gm_GetGoodsValue(&ai_Chars[i]);
        if (have < level) {
          slot = cm_SendMoveGoods(ai_Chars[i].netId, -1, ai_OwnPlayer,
                                  level - have);
          n++;
        }
      }
      if (n >= 0x20 && slot != -1) {
        do {
          if (cm_GetSlotState(slot) != 0)
            break;
          sv_PumpNet();
        } while (1);
        slot = -1;
        n = 0;
      }
    }
  }
}

/* the ai_lpBuildings walk of he_SpawnFounders: i is the first building of the kind k that is the player's or nobody's
   (owner 0xffff), 0x100 when there is none (the original reuses the option loop's i for it) */
#define HE_FIND_OWN(k)                                                         \
  for (i = 0, b = ai_lpBuildings; i < 0x100; i++, b++) {                              \
    if (b->type != 0) {                                                        \
      bt = &ai_BTypesPtr[b->type];                                                \
      if (bt->kind == (k) &&                                                   \
          (b->owner == 0xffff || b->owner == ai_PlayerChar->id))               \
        break;                                                                 \
    }                                                                          \
  }

/* that building b (of the type bt)'s offer: twice its equipment value, the title of the group at its type's level */
#define HE_OFFER_FOUND(group)                                                  \
  do {                                                                         \
    amt = gm_EquipmentValue(b, 100) * 2;                                       \
    title = gm_TitleNumber(group, bt->cap247 * 2 - 1);                         \
  } while (0)

/* the offer without a building: twice the value of the building kind bk, the title (group, rank) */
#define HE_OFFER_KIND(bk, group, rank)                                         \
  do {                                                                         \
    amt = gm_BuildingKindValue(bk) * 2;                                        \
    title = gm_TitleNumber(group, rank);                                       \
  } while (0)

/* creates the founder (a kind 4 character with the title), waits for its send slot and, when it was created, gives it
   amt from the own player and sets its field 0xd to 2 (and what `extra` adds). A plain block (used without a `;`):
   as a do { } while (0) statement its end is one more block in front of the option loops' step, and VC6 splits the
   live ranges there another way */
#define HE_SEND_FOUNDER(rnd, extra)                                            \
  {                                                                            \
    slot = cm_SendCreateCharacter(4, -1, -1, util_Random(4) + 0xf, -1, title,  \
                                  0, rnd);                                     \
    while (slot != -1 && cm_GetSlotState(slot) == 0)                           \
      sv_PumpNet();                                                            \
    if (cm_GetSlotState(slot) == 1) {                                          \
      int two;                                                                 \
      two = 2;                                                                 \
      c = (AICHAR *)cm_GetSlotValue(slot);                                     \
      cm_SendMoveGoods(c->netId, -1, ai_OwnPlayer, amt);                       \
      cm_BeginFieldBlock(c, c->netId);                                         \
      cm_AddFieldDelta(1, 1, 0xd, &two);                                       \
      extra;                                                                   \
      cm_SendFieldDeltas();                                                    \
    }                                                                          \
  }

const float he_FounderOdds[5] = {
    4.0f, 3.0f, 2.5f, 1.5f,
    1.0f}; /* 0x5eebc4, the odds of a founder by the difficulty: x / (x + odds) (he_SpawnFounders, its only reader; first in he.c's .rdata literals) */
const unsigned int he_ReaperKinds[2] = {
    0x807c4110, 1}; /* 0x5eebd8, the 64-bit building kind mask of the reaper's search as {low, high} (4-aligned: an
                       __int64 would 8-align he's .rdata, whose he_FounderOdds starts at 4 mod 8): he_StartReaper /
                       he_RunReaper test its halves as immediates (`lo & 0x807c4110 || hi & 1`), no instruction
                       reads the object (the {low, high} form of lcmap.c's ai_BuildingTypeMasks); a named datum
                       after he_FounderOdds, before he's literals */

/* he's .data block (0x625708..0x626680, then its strings): the event search filter and bar state, the ambush
   spots ai.c reads, the event names cm.c reads (the block's object owns them) */
unsigned char he_FindKind = 0xff;   /* 0x625708, he.h */
int he_FindId = -1;                 /* 0x62570c, he.h */
unsigned short he_FindChr = 0xffff; /* 0x625710, he.h */
int he_FindFrom = -1;               /* 0x625714, he.h */
int he_LastSlot = -1;               /* 0x625718, he.h */
int he_BarShown = -1;               /* 0x62571c, he.h */
char ai_AmbushSpots[8][32] = {
    "sp_AUFLAUERLEGEN_NORDEN",
    "sp_AUFLAUERLEGEN_OSTEN",
    "sp_AUFLAUERLEGEN_SUEDEN",
    "sp_AUFLAUERLEGEN_WESTEN",
    "sp_AUFLAUERLEGEN_STADT_1",
    "sp_AUFLAUERLEGEN_STADT_2",
    "sp_AUFLAUERLEGEN_STADT_3",
    "sp_AUFLAUERLEGEN_STADT_4"}; /* 0x625720, "sp_AUFLAUERLEGEN_NORDEN" ... */
char cm_EventNames[115][0x20] = {
    "HE_NULL",
    "HE_HISTORIE",
    "HE_UPGRADE_DUMMY",
    "HE_ABBAU",
    "HE_PRODUKTION",
    "HE_PRODUKTION_FERTIG_MSG",
    "HE_ARBEITER_EINSTELLEN",
    "HE_MEISTER_EINSTELLEN",
    "HE_VORKOMMEN_SUCHEN",
    "HE_NEUE_VORKOMMEN_SUCHEN",
    "HE_NEUE_VORKOMMEN_SUCHEN_MSG",
    "HE_AI_WATCH_TRANSPORT",
    "HE_OBJEKT_BAUEN",
    "HE_GEBAEUDE_BAUEN",
    "HE_MAUER_BAUEN",
    "HE_TRANSPORT",
    "HE_REPARATUR",
    "HE_MESSAGEBOX",
    "HE_LAGERSLOTS_BAUEN",
    "HE_LAGER_ERWEITERN",
    "HE_KRAEUTER_SAMMELN",
    "HE_GETIER_FANGEN",
    "HE_SPIELER_TRAINIEREN",
    "HE_GEHEIM_TREFFEN",
    "HE_SPIONAGE",
    "HE_SABOTAGE",
    "HE_PRUEGEL",
    "HE_GEB_VERKAUFEN",
    "HE_GEB_RENOVIEREN",
    "HE_GEB_VERMIETEN_DUMMY",
    "HE_GEB_UPGRADEN",
    "HE_GEB_RAUM_UPGRADEN",
    "HE_GEB_ABREISSEN",
    "HE_GEB_KAUFANGEBOT",
    "HE_SITZUNG",
    "HE_KREDIT",
    "HE_MEISTER_PRUEFUNG",
    "HE_MEISTER_PRUEFUNG_MSG",
    "HE_MEISTER_BESTANDEN",
    "HE_GELDBOTE",
    "HE_ERNTEN",
    "HE_STAMMTISCH_MSG",
    "HE_STAMMTISCH",
    "HE_GOTTESDIENST",
    "HE_PROZESS",
    "HE_DROHEN_MSG",
    "HE_DROHEN",
    "HE_ANSCHWAERZEN_MSG",
    "HE_BUCH_SCHREIBEN",
    "HE_ENTLASSEN",
    "HE_BEFOERDERN",
    "HE_PERSONAL_KUENDIGEN",
    "HE_PERSONAL_STEHLEN",
    "HE_PAMPHLET",
    "HE_FEST_MSG",
    "HE_FEST",
    "HE_GELAGE",
    "HE_KERKER_MEISTER_BESTECHEN",
    "HE_SIM_PERSONAL",
    "HE_MARKT_SUPERVISOR",
    "HE_ENTFUEHREN",
    "HE_SPIELER_ENTFUEHRT",
    "HE_LOESEGELD",
    "HE_EINBRUCH",
    "HE_GEB_SPIONAGE",
    "HE_WERBUNG",
    "HE_RANDOM_EVENT",
    "HE_STREIFE",
    "HE_RAZZIA",
    "HE_ERPRESSUNG",
    "HE_BELEIDIGUNG_MSG",
    "HE_BELEIDIGUNG",
    "HE_UEBERFALL",
    "HE_ANGRIFF",
    "HE_RANDOM_GESELLE",
    "HE_FURCHT_EINFLOESSEN",
    "HE_MISSION_SUPERVISOR",
    "HE_MISSION_DONE_MSG",
    "HE_EVT_GROSS_BRAND",
    "HE_EVT_BRAND",
    "HE_EVT_WIRBELSTURM",
    "HE_EVT_RAUBRITTER",
    "HE_EVT_KOMMENTARE",
    "HE_EVT_STADTFEST",
    "HE_EVT_SPENDE",
    "HE_EVT_BETEILIGUNG_MSG",
    "HE_EVT_BETEILIGUNG",
    "HE_EVT_SOELDNER_PLUENDERN",
    "HE_EVT_SOELDNER_MARODIEREN",
    "HE_EVT_PEST",
    "HE_ESKORTE_VERHINDERN",
    "HE_GELDSTRAFE",
    "HE_PRANGER",
    "HE_NACHWUCHS",
    "HE_BERUFSAUSBILDUNG",
    "HE_UNI",
    "HE_TALENT_SPIELER",
    "HE_TASCHENDIEB",
    "HE_SCHUTZGELD",
    "HE_SCHUTZGELD_MSG",
    "HE_BETRIEBS_PRUEFUNG",
    "HE_UMLAND_PATROL",
    "HE_SIM_UNFALL",
    "HE_PACHT",
    "HE_SIM_WIRTSHAUS",
    "HE_TITEL_VERGABE",
    "HE_AMT_VERGABE",
    "HE_BARDE",
    "HE_HEILEN",
    "HE_SIM_EINWANDERUNG",
    "HE_INIT_BETRIEB",
    "HE_GELIEBTE",
    "HE_SIM_KRANKHEITEN",
    "HE_DIE_PLAYER",
    "HE_KILL_PLAYER"}; /* 0x625820, names ("HE_NULL", ..) */

/* 0x53f6b0, the founders of the round (main_BeginPlayerRound): tops up the money of the characters (he_TopUpCharMoney),
   counts the buildings per kind (all, and the player's or nobody's; of kind 7 the others' by their owner's b00c) and
   by the year % 5 looks at a group of building kinds (1: 4 / 0x13 / 0x10, 2: 0x12 / 0x15 / 0x14 / 0xe, 3: 8 / 0x16,
   0: 9 / 7 / 5, 4: 0x20 / 0x1f / 0x1d); the kinds the town has few of (fewer than 3, or the player's share at least
   a half) are eligible, the missing ones always, else one at random when util_RandomF() <= x / (x + odds[level]),
   x = year / 4 + 1; for each chosen kind it creates a founder character paid twice the value of the player's first
   building of the kind (or of the building kind) (reasoned: the character of kind 4 that he_TopUpCharMoney keeps in
   money, its title from the kind's group) */
void he_SpawnFounders(void) {
  int cnt[0x21]; /* the buildings per kind */
  int own[0x21]; /* the player's or nobody's per kind */
  int lvl, x, i, t;
  int n7a = 0,
      n7b; /* the others' buildings of kind 7: owner's b00c 0 / not 0 */
  float gate;
  int amt, title, slot;
  AIBLD *b;
  AIBTYPE *bt;
  AICHAR *c;

  n7b = 0;
  lvl = max(min(4, ai_Difficulty), 0);
  x = ai_Time_rec.year / 4 + 1;
  gate = (float)x / ((float)x + he_FounderOdds[lvl]);
  he_TopUpCharMoney();
  memset(cnt, 0, sizeof(cnt));
  memset(own, 0, sizeof(own));
  for (i = 0, b = ai_lpBuildings; i < 0x100; i++, b++) {
    if (b->type != 0) {
      bt = &ai_BTypesPtr[b->type];
      if (bt->kind < 0x21) {
        cnt[bt->kind]++;
        if (b->owner == 0xffff || b->owner == ai_PlayerChar->id)
          own[bt->kind]++;
        else if (bt->kind == 7) {
          if (ai_Chars[b->owner].faith == 0)
            n7a++;
          else
            n7b++;
        }
      }
    }
  }
  t = ai_Time_rec.year % 5;
  if (t == 1) {
    int d4, d13, d10, mask, zero, pick;
    int r, n;
    /* the others' buildings of the kinds 4 / 0x13 / 0x10 */
    d4 = cnt[4] - own[4];
    d10 = cnt[0x10] - own[0x10];
    d13 = cnt[0x13] - own[0x13];
    mask = 0;
    pick = 0;
    zero = 0;
    if (d4 < 3)
      mask |= 1;
    if (d4 == 0)
      zero |= 1;
    if (d13 < 3)
      mask |= 2;
    if (d13 == 0)
      zero |= 2;
    if (d10 < 3)
      mask |= 4;
    if (d10 == 0)
      zero |= 4;
    if (zero != 0) {
      r = util_Random(3);
      for (n = 3; n != 0; n--, r = (r + 1) % 3) {
        if (mask & (1 << r)) {
          pick = mask = 1 << r;
          break;
        }
      }
    } else {
      if (util_RandomF() > gate)
        return;
      if (d4 + d10 > d13 * 2 && (mask & 2))
        pick = 2;
      else if (d4 + d10 < d13 * 2) {
        if (d4 < d10) {
          if (mask & 1)
            pick = 1;
        } else if (mask & 4)
          pick = 4;
      } else
        pick = 1 << util_Random(3);
    }
    if (!(mask & pick))
      return;
    if (pick == 1) {
      if (cnt[4] < 3) {
        amt = gm_BuildingKindValue(0xb) * 2;
        title = 6;
      } else {
        HE_FIND_OWN(4);
        if (i >= 0x100)
          return;
        HE_OFFER_FOUND(0xb);
      }
    } else if (pick == 2) {
      if (cnt[0x13] < 3) {
        amt = gm_BuildingKindValue(0x2c) * 2;
        title = 0x39;
      } else {
        HE_FIND_OWN(0x13);
        if (i >= 0x100)
          return;
        HE_OFFER_FOUND(10);
      }
    } else {
      title = 0x2d;
      amt = gm_BuildingKindValue(0x27) * 2;
    }
    HE_SEND_FOUNDER(0, (void)0)
  } else if (t == 2) {
    float r0, r1, r2, r3;
    int elig, zero, bit;
    int r, n;
    /* the kinds 0x12 / 0x15 / 0x14 / 0xe */
    r0 = cnt[0x12] > 0 ? (float)own[0x12] / cnt[0x12] : 0.0f;
    r1 = cnt[0x15] > 0 ? (float)own[0x15] / cnt[0x15] : 0.0f;
    r2 = cnt[0x14] > 0 ? (float)own[0x14] / cnt[0x14] : 0.0f;
    r3 = cnt[0xe] > 0 ? (float)own[0xe] / cnt[0xe] : 0.0f;
    elig = 0;
    zero = 0;
    if (cnt[0x12] < 3 || r0 >= 0.5f) {
      elig |= 1;
      if (cnt[0x12] == 0)
        zero |= 1;
    }
    if (cnt[0x15] < 3 || r1 >= 0.5f) {
      elig |= 2;
      if (cnt[0x15] == 0)
        zero |= 2;
    }
    if (cnt[0x14] < 3 || r2 >= 0.5f) {
      elig |= 4;
      if (cnt[0x14] == 0)
        zero |= 4;
    }
    if (cnt[0xe] < 3 || r3 >= 0.5f) {
      elig |= 8;
      if (cnt[0xe] == 0)
        zero |= 8;
    }
    if (zero != 0)
      elig = zero;
    else {
      if (util_RandomF() > gate)
        return;
      r = util_Random(4);
      for (n = 4; n != 0; n--, r = (r + 1) % 4) {
        if (elig & (1 << r)) {
          elig = 1 << r;
          break;
        }
      }
    }
    for (i = 0; i < 4; i++) {
      if (elig == 0)
        return;
      bit = elig & (1 << i);
      if (bit == 1) {
        if (cnt[0x12] < 3)
          HE_OFFER_KIND(0x29, 1, 1);
        else {
          HE_FIND_OWN(0x12);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(1);
        }
      } else if (bit == 2) {
        if (cnt[0x15] < 3)
          HE_OFFER_KIND(0x32, 3, 1);
        else {
          HE_FIND_OWN(0x15);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(3);
        }
      } else if (bit == 4) {
        if (cnt[0x14] < 3)
          HE_OFFER_KIND(0x2f, 2, 1);
        else {
          HE_FIND_OWN(0x14);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(2);
        }
      } else if (bit == 8) {
        if (cnt[0xe] < 3)
          HE_OFFER_KIND(0x21, 5, 1);
        else {
          HE_FIND_OWN(0xe);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(5);
        }
      } else
        continue;
      HE_SEND_FOUNDER(util_Random(2), (void)0)
    }
  } else if (t == 3) {
    float r0, r1;
    int elig, zero, bit;
    int r, n;
    /* the kinds 8 / 0x16 */
    r0 = cnt[8] > 0 ? (float)own[8] / cnt[8] : 0.0f;
    r1 = cnt[0x16] > 0 ? (float)own[0x16] / cnt[0x16] : 0.0f;
    elig = 0;
    zero = 0;
    if (cnt[8] < 3 || r0 >= 0.5f) {
      elig |= 1;
      if (cnt[8] == 0)
        zero |= 1;
    }
    if (cnt[0x16] < 3 || r1 >= 0.5f) {
      elig |= 2;
      if (cnt[0x16] == 0)
        zero |= 2;
    }
    if (zero != 0)
      elig = zero;
    else {
      if (util_RandomF() > gate)
        return;
      r = util_Random(2);
      for (n = 2; n != 0; n--, r = (r + 1) % 2) {
        if (elig & (1 << r)) {
          elig = 1 << r;
          break;
        }
      }
    }
    for (i = 0; i < 2; i++) {
      if (elig == 0)
        return;
      bit = elig & (1 << i);
      if (bit == 1) {
        if (cnt[8] < 3)
          HE_OFFER_KIND(0x17, 6, 1);
        else {
          HE_FIND_OWN(8);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(6);
        }
      } else if (bit == 2) {
        if (cnt[0x16] < 3)
          HE_OFFER_KIND(0x35, 4, 1);
        else {
          HE_FIND_OWN(0x16);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(4);
        }
      } else
        continue;
      HE_SEND_FOUNDER(util_Random(2), (void)0)
    }
  } else if (t == 0) {
    float r0, r2;
    int elig, zero, bit;
    int r, n;
    int fl;
    /* the kinds 9 / 7 / 5; kind 7 also when the others' kind 7 buildings are all of one b00c class */
    r0 = cnt[9] > 0 ? (float)own[9] / cnt[9] : 0.0f;
    r2 = cnt[5] > 0 ? (float)own[5] / cnt[5] : 0.0f;
    elig = 0;
    zero = 0;
    fl = util_Random(2);
    if (cnt[9] < 2 || r0 >= 0.5f) {
      elig |= 1;
      if (cnt[9] == 0)
        zero |= 1;
    }
    if (cnt[7] < 2 || (cnt[7] < 3 && (n7a == 0 || n7b == 0))) {
      elig |= 2;
      if (cnt[7] == 0)
        zero |= 2;
    }
    if (cnt[5] < 2 || r2 >= 0.5f) {
      elig |= 4;
      if (cnt[5] == 0)
        zero |= 4;
    }
    if (zero != 0)
      elig = zero;
    else {
      if (util_RandomF() > gate)
        return;
      r = util_Random(3);
      for (n = 3; n != 0; n--, r = (r + 1) % 3) {
        if (elig & (1 << r))
          break;
      }
    }
    for (i = 0; i < 3; i++) {
      if (elig == 0)
        return;
      bit = elig & (1 << i);
      if (bit == 1) {
        if (cnt[9] < 2)
          HE_OFFER_KIND(0x1a, 8, 1);
        else {
          HE_FIND_OWN(9);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(8);
        }
      } else if (bit == 2) {
        /* the field 0xc: the b00c class of the fewer others' kind 7 buildings (random when even) */
        if (n7a < n7b)
          fl = 0;
        else if (n7a > n7b)
          fl = 1;
        for (i = 0, b = ai_lpBuildings; i < 0x100; i++, b++) {
          if (b->type != 0) {
            bt = &ai_BTypesPtr[b->type];
            if (bt->kind == 7 &&
                (b->owner == 0xffff || b->owner == ai_PlayerChar->id)) {
              HE_OFFER_FOUND(7);
              break;
            }
          }
        }
        if (i >= 0x100) {
          if (cnt[7] < 2)
            HE_OFFER_KIND(0x14, 7, 1);
          else
            HE_OFFER_KIND(0x15, 7, 3);
        }
      } else if (bit == 4) {
        if (cnt[5] < 1)
          HE_OFFER_KIND(0xe, 9, 1);
        else {
          HE_FIND_OWN(5);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(9);
        }
      } else
        continue;
      HE_SEND_FOUNDER(util_Random(2), cm_AddFieldDelta(1, 1, 0xc, &fl))
    }
  } else if (t == 4) {
    float r0, r1, r2;
    int elig, zero, bit;
    int r, n;
    int rnd;
    /* the kinds 0x20 / 0x1f / 0x1d */
    r0 = cnt[0x20] > 0 ? (float)own[0x20] / cnt[0x20] : 0.0f;
    r1 = cnt[0x1f] > 0 ? (float)own[0x1f] / cnt[0x1f] : 0.0f;
    r2 = cnt[0x1d] > 0 ? (float)own[0x1d] / cnt[0x1d] : 0.0f;
    elig = 0;
    zero = 0;
    if (cnt[0x20] < 3 || r0 >= 0.5f) {
      elig |= 1;
      if (cnt[0x20] == 0)
        zero |= 1;
    }
    if (cnt[0x1f] < 3 || r1 >= 0.5f) {
      elig |= 2;
      if (cnt[0x1f] == 0)
        zero |= 2;
    }
    if (cnt[0x1d] < 3 || r2 >= 0.5f) {
      elig |= 4;
      if (cnt[0x1d] == 0)
        zero |= 4;
    }
    if (zero != 0)
      elig = zero;
    else {
      if (util_RandomF() > gate)
        return;
      r = util_Random(3);
      for (n = 3; n != 0; n--, r = (r + 1) % 3) {
        if (elig & (1 << r)) {
          elig = 1 << r;
          break;
        }
      }
    }
    for (i = 0; i < 3; i++) {
      if (elig == 0)
        return;
      rnd = 0;
      bit = elig & (1 << i);
      if (bit == 1) {
        rnd = util_Random(2);
        if (cnt[0x20] < 3)
          HE_OFFER_KIND(0x51, 0xf, 1);
        else {
          HE_FIND_OWN(0x20);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(0xf);
        }
      } else if (bit == 2) {
        if (cnt[0x1f] < 3)
          HE_OFFER_KIND(0x4e, 0xe, 1);
        else {
          HE_FIND_OWN(0x1f);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(0xe);
        }
      } else if (bit == 4) {
        if (cnt[0x1d] < 3)
          HE_OFFER_KIND(0x48, 0xd, 1);
        else {
          HE_FIND_OWN(0x1d);
          if (i >= 0x100)
            return;
          HE_OFFER_FOUND(0xd);
        }
      } else
        continue;
      HE_SEND_FOUNDER(rnd, (void)0)
    }
  }
}

/* 0x540c90, from the year 8 on, in 1 of 4 calls, when no event 0x67 runs: posts the auction message 0x67 about one of
   the player's buildings of the kinds 0x20 / 0x1e / 0x1f (the first of each kind, gm_BuildQuery; one of them at
   random): arg[0] its id, arg[1] its daySum plus ((5 - the AI decision 7's cur) * 0.1 + 0.7) * 0.5 * (earnings +
   daySum), or, when that is not positive, 1 .. 2 times its equipment value */
void he_PostEvent67(void) {
  AIMSG m;
  AIDEC dec;
  AIBLD *cand[3];
  AIBLD *a, *b, *c, *f;
  int n, amt, pick;

  if (ai_Time_rec.year >= 8 && util_Random(4) == 0 &&
      he_FindEvent(1, 0, 0x67) == 0) {
    a = gm_BuildQuery(1, 0, 0x20);
    b = gm_BuildQuery(1, 0, 0x1e);
    c = gm_BuildQuery(1, 0, 0x1f);
    n = 0;
    if (a != 0 && a->owner == ai_PlayerChar->id)
      cand[n++] = a;
    if (b != 0 && b->owner == ai_PlayerChar->id)
      cand[n++] = b;
    if (c != 0 && c->owner == ai_PlayerChar->id)
      cand[n++] = c;
    if (n != 0) {
      pick = util_Random(n);
      gv_GetTableRecord(7, &dec);
      f = cand[pick];
      amt = (int)((f->earnings + f->daySum) *
                  (((5 - dec.cur) * 0.1f + 0.7f) * 0.5f));
      m.type = 0x67;
      m.time = ai_Time_rec;
      m.to = ai_PlayerChar->netId;
      m.fromId = f->id;
      m.arg[0] = f->id;
      m.arg[1] = f->daySum + amt;
      if (m.arg[1] <= 0) {
        amt = gm_EquipmentValue(f, 100);
        m.arg[1] = (int)((util_RandomF() + 1.0f) * amt);
      }
      m.flags = 2;
      cm_SendLongMessage(&m);
    }
  }
}
/* 0x540e40, the inn report of the round: for every inn (kind 5 / 0x16) with an owner and flag 1 of flags5a clear, when
   the owner is a character of kind 6 / 7 and the inn had guests, sends the owner the report 0x18a1 (fewer than half of
   the guests bought, with the jump "_NACHRICHTEN_HS_82") or 0x18a2 (the guests, the takings); then moves the takings to
   lastTakings and clears the round's counters (field deltas) */
void he_InnReport(void) {
  AIBLD *b;
  unsigned short owner;
  int none, noneW, guests, served;
  char buf1[512], buf2[512];

  for (b = gm_BuildQuery(1, 5, 0x16); b != 0; b = gm_BuildNext()) {
    owner = b->owner;
    if (owner != 0xffff && (b->flags5a & 1) == 0) {
      none = 0;
      noneW = 0;
      if ((ai_Chars[owner].kind == 6 || ai_Chars[owner].kind == 7) &&
          b->inn.guests > 0) {
        served = b->inn.served;
        guests = b->inn.guests;
        if ((double)served / guests < 0.5) {
          txt_Format(buf1, TXT_MN_VERZEHR_EVENT, b, guests, b->inn.takings);
          he_MessageBoxQuickjump(ai_Chars[b->owner].netId, -1, buf1, 0, 0x5fc,
                                 b->id, -1, 0, "_NACHRICHTEN_HS_82");
        } else {
          txt_Format(buf2, TXT_MN_VERZEHR_ERGEBNIS, b, guests, b->inn.takings);
          he_MessageBoxQuickjump(ai_Chars[b->owner].netId, -1, buf2, 0, 0x5fc,
                                 b->id, -1, 0, "");
        }
      }
      cm_BeginFieldBlock(b, b->id);
      cm_AddFieldDelta(4, 1, (char *)&b->inn.lastTakings - cm_FieldObject,
                       &b->inn.takings);
      cm_AddFieldDelta(4, 1, (char *)&b->inn.takings - cm_FieldObject, &none);
      cm_AddFieldDelta(2, 1, (char *)&b->inn.served - cm_FieldObject, &noneW);
      cm_AddFieldDelta(2, 1, (char *)&b->inn.guests - cm_FieldObject, &noneW);
      cm_SendFieldDeltas();
    }
  }
}
/* 0x540fe0, the daily event checks */

void he_DailyEventChecks(void) {
  he_PostEvent2b();
  he_PostPlayerEvents86a2();
  he_PostEvent67();
  he_ClearInnDarkCorner();
  he_InnStaffLeave();
  he_InnReport();
  he_PostWorkshopEvents98();
}
/* 0x541010, posts the message 0x3a (from -1, flag 1) to the player's character */

void he_PostEvent3a(void) {
  AIMSG m;

  m.type = 0x3a;
  m.fromId = -1;
  m.flags = 1;
  m.to = ai_Chars[ai_PlayerId].netId;
  cm_SendLongMessage(&m);
}
/* 0x541060, posts the message 0x3b (now, from -1, flag 1) to the player's character, after freeing a running event 0x3b */

void he_PostEvent3b(void) {
  AIMSG m;
  AIJOB *ev;

  ev = he_FindEvent(1, 0, 0x3b);
  if (ev != 0)
    he_FreeEvent(ev);
  m.type = 0x3b;
  m.fromId = -1;
  m.flags = 1;
  m.to = ai_Chars[ai_PlayerId].netId;
  m.time = ai_Time_rec;
  cm_SendLongMessage(&m);
}
/* 0x5410f0, posts the event 0x73 to the player character (its netId), from -1, flag 1, at the current ai_Time_rec;
   replaces a running event 0x73 first */

void he_PostEvent73(void) {
  AIMSG m;
  AIJOB *r;

  r = he_FindEvent(1, 0, 0x73);
  if (r != 0)
    he_FreeEvent(r);
  m.type = 0x73;
  m.to = ai_PlayerChar->netId;
  m.fromId = -1;
  m.flags = 1;
  m.time = ai_Time_rec;
  cm_SendLongMessage(&m);
}
/* 0x541170, posts the message 0xa6 (now, from -1, flag 1) to the player's character, after freeing a running event 0xa6 */

void he_PostEventA6(void) {
  AIMSG m;
  AIJOB *ev;

  ev = he_FindEvent(1, 0, 0xa6);
  if (ev != 0)
    he_FreeEvent(ev);
  m.type = 0xa6;
  m.fromId = -1;
  m.flags = 1;
  m.to = ai_Chars[ai_PlayerId].netId;
  m.time = ai_Time_rec;
  cm_SendLongMessage(&m);
}
/* 0x541200, sets the end clock (AIJOB.end) of the event record to ai_Time_rec and posts it again when its opts bit 2
   (post when due) is set */

void he_EndEventNow(AIJOB *r) {
  r->end = ai_Time_rec;
  if ((r->opts & 2) != 0)
    cm_SendExSetHE(-1, r);
}
/* 0x541250, sets the character slot (AIJOB.chr, +0x8) of the event record and its netId (+0xc), -1 for 0xffff */

void he_SetEventChar(AIJOB *e, int pl) {

  e->chr = (unsigned short)pl;
  if (pl != 0xffff) {
    e->netId = ai_Chars[pl].netId;
    return;
  }
  e->netId = -1;
}

/* 0x541280, the idle behaviour of the event's characters (ids[], 8 of them) in the default scene: each one whose scene
   character has no queued action either walks to 1 .. 3 points near pos (rd_PointsNear, actions 0x2d tagged
   "he_CharacterBehavior"; 41 of 100) or plays one of three gestures twice, each 1 .. 3 times */
void he_CharacterBehavior(AIJOB *ev, D3VECTOR *pos) {
  int *id;
  int k, n;
  AICHAR *c;
  struct D3SM *h;
  int px, pz;
  float py;
  D3VECTOR4 *p;
  CHACTION *act;

  if (d3_CurrentScene == 0) {
    for (id = ev->ids, k = 8; k != 0; k--, id++) {
      if (*id != -1 && (c = gm_FindChar(*id)) != 0 && c->scene->actions == 0) {
        if (util_Random(100) > 40) {
          char gest[3][0x20] = {"gestik/durch_haar_fahr", "gestik/kopf_kratzen",
                                "gestik/mit_faust_droh"};

          ch_QueueAnim(c->scene, gest[util_Random(3)], util_Random(3) + 1);
          ch_QueueAnim(c->scene, gest[util_Random(3)], util_Random(3) + 1);
        } else {
          D3VECTOR4 pts[8];

          h = d3_DefaultScene->hmap;
          n = util_Random(3) + 1;
          n = rd_PointsNear(pos, n, pts);
          if (n > 0) {
            for (p = pts; n != 0; n--, p++) {
              if (d3_GetHeightAt(h, &p->v, &px, &pz, &py)) {
                act = ch_AddAction(c->scene, 0x2d, px, pz, 0);
                strcpy(act->why, "he_CharacterBehavior");
              }
            }
          }
        }
      }
    }
  }
}
/* 0x5414a0, the accident of the character c at its workplace bld (the accident simulation he_RunAccidentSim rolls it):
   for value <= 0 it dies (its script stopped, the death message 0x71 posted, from the event ev's character or
   else the boss), and a playing boss (kind 6 / 7) gets the news 0x1bb0, or 0x414a for a kind 0x14 character,
   unless quiet; for a value below half its base health with a place to carry it to (he_FindFigurePlace) it is
   carried there ("Unfall") and the boss gets the news 0x1baf; else the boss gets 0x1bae, or 0x4149 for kind 0x14.
   value: the float the simulation rolls (reasoned guess: what is left of the character after the accident) */

void he_CharAccident(AIJOB *ev, AICHAR *c, AICHAR *boss, AIBLD *bld,
                     float value, int quiet) {
  AIMSG m;
  char buf[0x800];
  int place, obj;
  float half;

  if (value <= 0.0f) {
    sv_MoveToGroup(0, 0, c->id, 0);
    if (c->scene != 0 && c->scene->scriptId != -1)
      evt_Stop(evt_FindById(c->scene->scriptId));
    memset(&m, 0, sizeof(m));
    m.type = 0x71;
    if (ev != 0)
      m.to = ai_Chars[ev->chr].netId;
    else
      m.to = boss->netId;
    m.fromId = -1;
    m.time = ai_Time_rec;
    m.flags = 2;
    m.arg[0] = c->netId;
    cm_SendLongMessage(&m);
    if (boss->kind != 6 && boss->kind != 7)
      return;
    if (quiet != 0)
      return;
    if (c->kind == 0x14) {
      txt_Format(buf, TXT_NEV_GEHILFE_TOT, c->id, bld);
      he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x60a, bld->id, -1,
                             0, "_NACHRICHTEN_FRIEDHOF_05");
      return;
    }
    txt_Format(buf, TXT_NEV_ARBEITER_UNFALL_TOD, c->id, bld);
    he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x60a, bld->id, -1, 0,
                           "_NACHRICHTEN_HS_62");
    return;
  }
  half = gm_CharacterBaseHealth(c) * 0.5f;
  if (value < half && he_FindFigurePlace(c, &place, &obj, 0) != 0 &&
      c->scene != 0) {
    sv_MoveToGroup(0, 0, c->id, 0);
    if (c->scene->scriptId != -1)
      evt_Stop(evt_FindById(c->scene->scriptId));
    cm_SendSetField(c->netId, 0x1c8, 4, 0x800, 0);
    if (obj == -1)
      cm_SendChrGotoBuilding(c->netId, place, obj, 0, 1, "Unfall");
    else
      cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0, "Unfall");
    if (boss->kind != 6 && boss->kind != 7)
      return;
    txt_Format(buf, TXT_NEV_ARBEITER_UNFALL_GEHT, c->id, bld);
    he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x60a, bld->id, -1, 0,
                           "_NACHRICHTEN_HS_61");
    return;
  }
  if (boss->kind != 6 && boss->kind != 7)
    return;
  if (c->kind == 0x14) {
    txt_Format(buf, TXT_NEV_GEHILFE_UNFALL, c->id, bld);
    he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x60a, bld->id, -1, 0,
                           "_NACHRICHTEN_FRIEDHOF_04");
    return;
  }
  txt_Format(buf, TXT_NEV_ARBEITER_UNFALL, c->id, bld);
  he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x60a, bld->id, -1, 0,
                         "_NACHRICHTEN_HS_61");
}
/* 0x5417d0, the illness of the character c at the workplace bld (the callers roll it: gm_CatchDisease's disease
   and value, the plague): for value <= 0 a playing boss (kind 6 / 7) gets the news 0x1632 and the death message
   0x71 is posted (to the event ev's character, else the boss); for a value below half its base health with a place
   to carry it to (he_FindFigurePlace) it is carried there ("Unfall") and the boss gets the news 0x1631, else
   0x1630; both name the disease (text 0x1626 + disease) */

void he_CharIllness(AIJOB *ev, AICHAR *c, AICHAR *boss, AIBLD *bld, int disease,
                    float value) {
  AIMSG m;
  char buf[0x800];
  int place, obj;
  float half;

  if (value <= 0.0f) {
    if (boss->kind == 6 || boss->kind == 7) {
      txt_Format(buf, TXT_NEV_ARBEITER_KRANK_TOD, c->id, bld);
      he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x5ed, bld->id, -1,
                             0, 0);
    }
    memset(&m, 0, sizeof(m));
    m.type = 0x71;
    if (ev != 0)
      m.to = ai_Chars[ev->chr].netId;
    else
      m.to = boss->netId;
    m.fromId = -1;
    m.time = ai_Time_rec;
    m.flags = 2;
    m.arg[0] = c->netId;
    cm_SendLongMessage(&m);
    return;
  }
  half = gm_CharacterBaseHealth(c) * 0.5f;
  if (value < half && he_FindFigurePlace(c, &place, &obj, 0) != 0 &&
      c->scene != 0) {
    sv_MoveToGroup(0, 0, c->id, 0);
    if (c->scene->scriptId != -1)
      evt_Stop(evt_FindById(c->scene->scriptId));
    if (obj == -1)
      cm_SendChrGotoBuilding(c->netId, place, obj, 0, 1, "Unfall");
    else
      cm_SendChrGotoBuilding(c->netId, place, obj, 0, 0, "Unfall");
    if (boss->kind != 6 && boss->kind != 7)
      return;
    txt_Format(buf, TXT_NEV_ARBEITER_KRANK_GEHT, c->id, bld, disease + 0x1626);
    he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x5ed, bld->id, -1, 0,
                           0);
    return;
  }
  if (boss->kind != 6 && boss->kind != 7)
    return;
  txt_Format(buf, TXT_NEV_ARBEITER_KRANK, c->id, bld, disease + 0x1626);
  he_MessageBoxQuickjump(boss->netId, bld->id, buf, 0, 0x5ed, bld->id, -1, 0,
                         0);
}
/* 0x541a50, the run handler of the event types 0x29 / 0x2f / 0x25: sets the event's end clock (AIJOB.end) to
   ai_Time_rec, so it is due at once. The TL defines it in he_person (tl:0x5318e0, before he_RunMasterExam; the TL's
   he_CharIllness tl:0x52fdf0 ends at he_AllocStammtisch tl:0x530070) */
#ifndef DCP_TARGET_tl
void he_RunDueNow(AIJOB *ev) { ev->end = ai_Time_rec; }
#endif

/* dcp unit split: the declarations that moved to he_person (copies: drop what he does not use) */
void ai_ShowTributeDelayedNews(struct AICHAR *param_1);
void ai_ShowTributeCollectNews(struct AICHAR *param_1);
void ai_ShowTributeClaimNews(struct AICHAR *param_1, struct AICHAR *param_2);
void ai_ShowTavernHelperNews(struct AICHAR *param_1, struct AICHAR *param_2,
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

/* dcp unit split: the declarations that moved to he_c (copies: drop what he does not use) */
int gm_LevelPayout(int v, int kind);
typedef struct
    HETRANSPORTERS { /* the transporter dummies he_RandomTransporter collects (0x84 bytes) */
  struct D3OBJECT *obj[0x20]; /* 0x00 */
  int n;                      /* 0x80, the count */
} HETRANSPORTERS;
struct AIBLD *gm_NearestBuilding(struct AIBLD *b, unsigned kind);
float gm_TitlePeriodServed(int n, struct AITIME *out);

/* dcp unit split: the functions of he_b the rest of he uses */
void he_AllocRecipeResearch(struct AIJOB *ev);
void he_RunRecipeResearch(struct AIJOB *ev);
void he_AllocResearchRecipe(struct AIJOB *ev);
void he_RunResearchRecipe(struct AIJOB *ev);
void he_AllocTrainShare(struct AIJOB *ev);
void he_RunTrainShare(struct AIJOB *ev);
void he_AllocAlchemistDay(AIJOB *e);
void he_RunAlchemistDay(struct AIJOB *ev);
void he_AllocSecretRoom(AIJOB *e);
void he_RunSecretRoom(struct AIJOB *ev);
void he_AllocEvent9a(struct AIJOB *ev);
void he_AllocDomizilEvent(AIJOB *e);
void he_RunDomizilEvent(struct AIJOB *ev);
void he_AllocHaunting(struct AIJOB *ev); /* 0x56fc50 */
void he_RunHaunting(struct AIJOB *ev); /* 0x56fda0 */
void he_AllocDecay(struct AIJOB *ev); /* 0x570130 */
void he_RunDecay(struct AIJOB *ev); /* 0x5702e0 */
void he_AllocPlunder(struct AIJOB *ev); /* 0x5706e0 */
void he_RunPlunder(struct AIJOB *ev); /* 0x5707a0 */
void he_PlunderTakePrice(int *a, AICHAR *c); /* 0x570bf0 */
void he_PlunderFailNews(int *a, AICHAR *c); /* 0x570c70 */
void he_RunPlunderOffer(struct AIJOB *ev); /* 0x570cc0 */
void he_AllocMasterWork(struct AIJOB *ev); /* 0x570ef0 */
void he_RunMasterWork(struct AIJOB *ev); /* 0x571000 */
void he_AllocGraveCare(struct AIJOB *ev); /* 0x571550 */
void he_RunGraveCare(struct AIJOB *ev); /* 0x571640 */
void he_AllocDeathDue(struct AIJOB *ev); /* 0x571990 */
void he_RunDeathDue(struct AIJOB *ev); /* 0x5719e0 */
void he_AllocGraveTraining(struct AIJOB *ev); /* 0x571ac0 */
void he_RunGraveTraining(struct AIJOB *ev); /* 0x571c30 */
void he_AllocMeeting(struct AIJOB *ev); /* 0x571f60 */
void he_RunMeeting(struct AIJOB *ev); /* 0x5725b0 */
void he_AllocMeetingScene(struct AIJOB *ev); /* 0x5726a0 */
void he_RunMeetingScene(struct AIJOB *ev); /* 0x5726b0 */
void he_AllocPlunderOfferLease(struct AIJOB *ev); /* 0x572860 */
void he_AnswerGraveLease(struct AIJOB *ev); /* 0x5728d0 */
void he_ExamCancelled(struct AIJOB *ev); /* 0x5729c0 */
void he_RunGraveLease(struct AIJOB *ev); /* 0x572a50 */
void he_AllocGraveyardWorkers(struct AIJOB *ev); /* 0x572b90 */
void he_RunGraveyardWorkers(struct AIJOB *ev); /* 0x572bf0 */
void he_RunGraveyardTheft(struct AIJOB *ev); /* 0x572fd0 */
void he_AllocCouncil(struct AIJOB *ev); /* 0x573280 */
void he_RunCouncil(struct AIJOB *ev); /* 0x5732d0 */
void he_AllocGypsyApproach(struct AIJOB *ev); /* 0x5734b0 */
void he_RunGypsyApproach(struct AIJOB *ev); /* 0x573580 */
void he_GypsyApproach(struct AICHAR *pl, struct AICHAR *per, int a); /* 0x5736d0 */
void he_GypsyDisease(AICHAR *pl, AICHAR *per); /* 0x573760 */
void he_GypsyRumour(AICHAR *pl, AICHAR *per); /* 0x573820 */
void he_GypsyWorkerQuits(AICHAR *pl, AICHAR *per); /* 0x573970 */
void he_GypsySwapSkills(AICHAR *pl, AICHAR *per); /* 0x573ae0 */
void he_GypsyCurse(AICHAR *pl, AICHAR *per); /* 0x573c20 */
void he_GypsySlowdown(AICHAR *pl, AICHAR *per); /* 0x573d30 */
void he_GypsyFee(AICHAR *pl, int a); /* 0x573e30 */
void he_AllocGypsyCurse(struct AIJOB *ev); /* 0x573f20 */
void he_RunGypsyCurse(struct AIJOB *ev); /* 0x573fb0 */
void he_AllocGypsySlowdown(struct AIJOB *ev); /* 0x574060 */
void he_RunGypsySlowdown(struct AIJOB *ev); /* 0x5740d0 */
int he_HasEvent9f(AICHAR *a);
void he_AllocTrialScene(struct AIJOB *ev); /* 0x574120 */
void he_RunTrialScene(struct AIJOB *ev); /* 0x5743c0 */
void he_AllocMeeting4(struct AIJOB *ev); /* 0x574550 */
void he_RunCircusShow(struct AIJOB *ev); /* 0x5748d0 */
void he_CircusShowIncome(struct AIJOB *ev, int n); /* 0x575030 */
void he_AllocPettyLoss(struct AIJOB *ev); /* 0x575150 */
void he_RunPettyLoss(struct AIJOB *ev); /* 0x5751e0 */
void he_AllocEventGood(struct AIJOB *ev); /* 0x575320 */
void he_RunEventGood(struct AIJOB *ev); /* 0x5753a0 */
void he_GiveDomizilGood(AICHAR *per); /* 0x575430 */
void he_EventGoodMoney(AICHAR *per); /* 0x575540 */
void he_EventGoodRefund(AICHAR *per); /* 0x575570 */
/* dcp unit split: the declarations that moved to he_b (copies: drop what he does not use) */
float gm_MeanLiking(int c, int n, int *ids);
struct D3OBJECT *
ai_FindNearestObject(float *ref, struct D3OBJECT **list); /* 0x58fe10 (lc.c) */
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
/* clang-format off */
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, int lo, float hi, int *out);   /* 0x4a63f0, @original: lo an int, as this unit declares it above */
/* clang-format on */
void ai_HauntingText(struct AICHAR *param_1, struct AICHAR *param_2,
                     struct AITIME *param_3);         /* 0x5a9910 */
void ai_TellGraveWorkSuccess(struct AICHAR *param_1); /* 0x5a9990 */
void ai_TellGraveWorkFailure(struct AICHAR *param_1); /* 0x5a99e0 */
void ai_GraveyardMessage(struct AICHAR *to, struct AICHAR *worker,
                         struct AICHAR *other, int detail); /* 0x5a9a30 */
void ai_GraveyardMessagePlain(struct AICHAR *param_1, struct AICHAR *param_2,
                              struct AICHAR *param_3); /* 0x5a9af0 */
void ai_ShowGraveOrderExtended(struct AICHAR *param_1, struct AICHAR *param_2,
                               int param_3, int param_4, int param_5,
                               int param_6); /* 0x5a97e0 */
void ai_ShowGraveOrderCancelled(struct AICHAR *param_1, struct AICHAR *param_2,
                                int param_3, int param_4); /* 0x5a9880 */
void hmt_Update();                             /* 0x4ace40, hmt_Update */
void hmt_Begin();                              /* 0x4ad0a0, hmt_Begin */
void hmt_Election();                           /* 0x4ad1c0, hmt_Election */
void hmt_ClearOffices(void);                   /* 0x4ad510 */
void hmt_DecideElection();                     /* 0x4ad580 */
unsigned short
ai_RandomDomizilGoodNotIn(int param_1, unsigned short *param_2); /* 0x5a9e90 */
/* unlinked: the empty alloc / run handler of the event types without one; LINK folds it (/OPT:ICF) into
   d3io_NoopCallback, 0x44ee40, where the original's registrations (he_SetEventHandlers) point */
void he_NoHandler(AIJOB *ev) {}
