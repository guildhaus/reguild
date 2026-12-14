/* sv_t.c -- the tutorial module ("FT*" record names, tutorial\* forms, TUTORIAL_* texts), 0x575860..0x589f10:
   the tutorial state machine (state record ai_Tutorial = the pointer 0x5eec60, states 1 .. 0xc, the jump table
   0x575fe8; ai_TutorialStart builds the run chain ai_TutorialRuns and initializes it, the tick 0x575860 runs it),
   the chapter run-record builders (ai_TutorialChapterInit) with their step tables (TUTSTEP) and position-marker
   paths (TUTMARK), the marker update, the chapter chooser, then the location / contact / tooltip windows (the
   alchemist's candidates and hire from 0x57bf00 on), the cannon scene, the cabinet's spy windows (kabinett_spy /
   kabinett, message 0x99), the room contacts (ai_AlchemistLabContact, ai_CannonContact, ai_CabinetContact) and the
   graveyard windows (ai_GraveWindow with its size buttons, list and detail; the rent-a-grave detail; the move /
   rent / free confirmation forms and the GRAEBER_PFLEGEN / GEHILFEN_ERSCHAFFEN callbacks ai_GraveCare /
   ai_GraveRaiseHelper), the helpers window ai_GypsyHelperWindow, the graveyard chatter tick, the right-button
   tooltips (ai_HandleItemDrag and its ai_Open*Tooltip views), the character info window ai_CharInfoWindow, the
   function-key building bookmarks (ai_Bookmarks: the keys, ai_BookmarkWindow, the save game steps), the
   screenshot and the speed keys. Start: he.c's last function 0x575710, its jump table and
   nop fill end at 0x575860; the unit's one .data block starts at 0x62918c (ai_TutorialChapterOn, then the "FT"
   state names) and its literals climb in function order to 0x62aa58; the network lobby (0x589f10) is a unit of
   its own. The original file name is unknown (no leaked tag). Names are ours.
   Open: type debt - TUTSTATE / TUTRUN / TUTSTEP / TUTMARK are typed in sv_t.h and every function reaches
   the state record through ai_Tutorial; the message (AIMSG, ai.h) is typed from
   ai_CabinetSpyWindow on, earlier senders and the contact-list records still use byte offsets; the cannon
   scene struct (CANNONSCENE) is typed from ai_CannonScene to ai_CannonBuildPanel.
   The unit's .rdata: ai_Tutorial 0x5eec60 and ai_TutorialConst5, then its literal 400.0f 0x5eec68; the cannon
   object svcannon (0x57e230) and the graveyard object svgrave (0x582730) follow; the cannon scene, the cabinet and
   the graveyard parts of the description above are theirs.
   Open: GVGRAVE.v2c / v30 / nameId: gv.c stores small numbers there, ai_GraveDeadName reads v2c as the office
   (1 .. 9, gv.c's prevOffice / random) and ai_GraveDeadDescription v30 / nameId as text ids; which texts the
   bases 0x114 / 0x130 / 0x11e / 0x18f (and the office ones 0x253 / 0x27b) name is unknown.
   Open: d3_Time is volatile in the original (ai_TutorialTick reloads it after every read; the step callbacks
   and the marker update load it in the original's order only through the unit's view d3_Time); its
   owner and the other units declare it plain int.
   Open: head: cm.h's declaration set still moves the chapter builders by the declaration set alone (a register
   tie-break, recorded in ledger/tiebreak.tsv: ai_TutorialInitChapter2 / ai_TutorialInitChapter3 shape); cm.h's
   declaration set is not the original's yet.
   The alchemist windows ai_AlchemistWindow / ai_AlchemistResearchWindow keep their window ids in one record (w);
   their buttons call ai_AlchemistFundWindow / ai_AlchemistRescheduleWindow with (obj, record), the record
   parameter unread.
   Open: data: ai_TurnTable (0x6f5f60, 0x4000 bytes) is cleared once at engine open and no other code refers to
   it: what it holds, and so its true name and element type, is unknown (the name is ai_ClearTurnTable's).
   unit of rea 8cef7d5b (src/game/unk_575860.c); boundaries in decl/text.dcl */
struct AHMSTEP;
struct D3SKY;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sv_t.h"
#include "txt.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#include "ai.h"
#define GAPDATA __declspec(align(1)) unsigned char

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern GAPDATA full_data_5f1890[];
extern GAPDATA full_data_624204[];
extern GAPDATA full_data_602568[];

#include "f3init_types.h"
extern GAPDATA full_data_6024f8[];

extern float d3s_QuadUVArr[6];
extern GAPDATA full_data_5fea38[];

extern GAPDATA full_data_5f36e0[];

extern GAPDATA full_data_62a450[];
extern GAPDATA full_data_62a464[];

extern GAPDATA full_data_60c7b8[];
extern GAPDATA full_data_623594[];

extern GAPDATA full_data_62a634[];


void ai_TutorialHideText2();
void ai_TutorialProgressSlider();
int ai_TutorialShowRunText();
int ai_TutorialIntroAnswered();
int ai_TutorialStepForm();
int ai_TutorialStepClicked();
void ai_TutorialShowText2();
void sv_CameraFollow();
void ai_TutorialShowText();
void ai_TutorialHideText();
struct SBSAMPLE;

/* the state record is at 0x6fa060 (the 0x40 byte of main.c's 0x6fa020 block); 0x5eec60 is a const pointer to it
   in the original. A load through that pointer (not the fixed address) is what the unit's functions compile to,
   and the full link relocates the initializer, so the record is ours and no neighbour is touched. */
TUTSTATE *const ai_Tutorial =
    &ai_TutorialStateRec; /* 0x5eec60, the pointer to the tutorial state record */
const int ai_TutorialConst5 =
    5; /* 0x5eec64, the tutorial object's second named constant (after ai_Tutorial, before its literal 400.0f); no reader in the surviving code (name from the value: its meaning is open) */
typedef struct SHOTENTRY { /* 0x10 bytes */
  int obj;                 /* +0x0, -1 when empty */
  float dist;              /* +0x4 */
  int a;                   /* +0x8 */
  union {
    int b;    /* +0xc */
    float bf; /* +0xc, read as a float by ai_CannonShotResults (<= 25.0) */
  };
} SHOTENTRY;

typedef struct
    SHOTRESULT { /* 0x38 bytes, three of them in ai_ShotTable: the cannon scene's shot results */
  int id;         /* +0x0, the record index, -1 when empty */
  int unk4;       /* +0x4 */
  SHOTENTRY e[3]; /* +0x8 */
} SHOTRESULT;
int ai_TutorialChapterOn[5] = {
    1, 1, 1, 1,
    1}; /* 0x62918c, per chapter 1 = played (the start window's check boxes, ai_TutorialWindow) */
TUTRUN *(*ai_TutorialChapterInit[5])(void) = {
    ai_TutorialInitChapter1, ai_TutorialInitChapter2, ai_TutorialInitChapter3,
    ai_TutorialInitChapter4,
    ai_TutorialInitChapter5}; /* 0x6291a0, the chapter chain builders the start appends for every chapter played */
/* clang-format off */
char *ai_TutorialStateNames[13] = {  /* 0x6291b4, the names of the tutorial's 13 states (the FT* strings 0x6291fc.. in reverse order); no reader in the image (its users were removed); the name is ours. Two objects, not one char *[18]: a 72-byte array would be 8-aligned, the original's starts at 4 mod 8 */
    "FTDisabled", "FTStart", "FTViewing", "FTReviewing", "FTIdle", "FTBeginScript", "FTIdleScript", "FTEndScript",
    "FTRemind", "FTPartialSuccsess", "FTBeginSuccsess", "FTSuccsess", "FTEndSuccsess"
};
char *ai_TutorialBezierNames[5] = {  /* 0x6291e8, the names of the tutorial camera's bezier animation states; no reader in the image; the name is ours */
    "FTNoBezierAnim", "FTBezierAnimOff", "FTBezierStartDelay", "FTBezierAnimating", "FTBezierEndDelay"
};
/* clang-format on */
struct SBBANK *ai_TutorialBanks[6] = {
    0}; /* 0x6f2640, the voice banks of the main intro / outro and the chapters 1 .. 5 (snd_LoadVoiceBank), unloaded by the stop */
TUTRUN *ai_TutorialRuns =
    0; /* 0x6f2658, the chain of the tutorial's run records (built by its start 0x578180, freed by its stop 0x578370) */
int ai_TutorialOn =
    0; /* 0x6f265c, the tutorial runs (set by its start 0x578180, cleared by its end) */
int ai_TutorialRunning =
    0; /* 0x6f2660, the tutorial's state machine advances (unk_SetEndGameGate / unk_ClearEndGameGate) */
SHOTRESULT ai_ShotTable
    [3]; /* 0x6f9f60, the cannon scene's shot results (the callback ai_ShotTableStore fills it, ai_ShotTableReset resets it) */

#include "ls.h"
#include "f3init.h"
#include "ahm.h"
#include "ai.h"
#include "am.h"
#include "amt.h"
#include "anm.h"
#include "bmp.h"
#include "f3gm.h"
#include "f3snd.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "tb.h"
#include "tr.h"
#include "mission.h"
#include "lc.h"
#include "vfs.h"
#include "ch.h"
#include "cm.h"
#include "d3_engine.h"
#include "d3_interface.h"
#include "d3_sky.h"
#include "d3_tools.h"
#include "d3_vec.h"
#include "d3s.h"
#include "d3_pose.h"
#include "dd_vesa.h"
#include "menu.h"
#include "d2.h"
#include "sv.h"
#include "sv_quickjump.h" /* SVQUICKJUMP: sv_QuickJump.panelFlag */
#include "gfx.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

/* 0x575860, the tutorial's tick: nothing (-4) without the tutorial, its run record or its event slot; puts the
   tutorial's own event window back to the state 3 (or its state to next when another window is active), then, while
   ai_TutorialRunning and no camera move / panel is busy, runs the state machine on ai_Tutorial->state: 1 starts a run
   record, 2 / 3 wait for the intro window, 4 the timed first text window, 5 / 6 / 7 the chapter's step chain, 9 the
   second text window, 0xa / 0xb the timed tails with their status text and voice, 0xc the next run record */

int ai_TutorialTick(void) {
  if (!ai_TutorialOn)
    return -4;
  if (!ai_Tutorial->run)
    return -4;
  if (!ai_Tutorial->host->slot)
    return -4;
  if (he_ActiveSlot == ai_Tutorial->host->slot && ai_Tutorial->state != 2) {
    if (d3t_CamMoving || sv_QuickJump.panelFlag) {
      he_ActivateSlot(0);
      return 0;
    }
    d2_SetPointerSprite(0, 0);
    ai_Tutorial->state = 3;
  }
  if (he_ActiveSlot != ai_Tutorial->host->slot)
    ai_Tutorial->state = ai_Tutorial->next;
  if (ai_Tutorial->text2Shown == 1 && ai_Tutorial->state != 9) {
    ai_Tutorial->text2Shown = 0;
    ai_TutorialHideText2();
    ai_TutorialMarkerUpdate(2);
  }
  if (!ai_TutorialRunning)
    return 0;
  ai_TutorialProgressSlider();
  if (d3t_CamMoving || sv_QuickJump.panelFlag)
    return 0;
  switch (ai_Tutorial->state) {
  case 1: /* start the run record */
    if (d3t_CamMove)
      return 0;
    if (ai_TutorialShowRunText())
      return -4;
    ai_Tutorial->goalDone = 0;
    ai_Tutorial->phase = 0;
    ai_Tutorial->state = 2;
    if (ai_Tutorial->run->mode != 1 && ai_Tutorial->run->mode != 2) {
      ai_Tutorial->next = 0xb;
      ai_Tutorial->statusShown = 1;
    } else {
      ai_Tutorial->next = 4;
      ai_Tutorial->statusShown = 0;
    }
    if (ai_Tutorial->run->mode == 2)
      ai_Tutorial->phase = 1;
    if (ai_Tutorial->run->stepHook)
      ai_CampaignStep(2, 0, 0, 0);
    ai_Tutorial->stepArg = 0;
    if (!ai_Tutorial->run->marks)
      ai_Tutorial->markerPhase = 0;
    else
      ai_Tutorial->markerPhase = 1;
    ai_Tutorial->markerStep = 0;
    ai_Tutorial->markerAt = 0;
    ai_Tutorial->markerObj = -1;
    if (ai_Tutorial->run->hook)
      ai_Tutorial->run->hook(0);
    he_ActivateSlot(ai_Tutorial->host->slot);
    d2_SetPointerSprite(0, 0);
    return 0;
  case 2: /* the intro window is answered: continue with the clocks reset */
    if (ai_TutorialIntroAnswered() != 1)
      return 0;
    ai_Tutorial->state = ai_Tutorial->next;
    ai_Tutorial->textAt = d3_Time;
    ai_Tutorial->stepAt = d3_Time;
    ai_Tutorial->campaignSteps = 0;
    he_ActivateSlot(0);
    return 0;
  case 3: /* the same without the clocks */
    if (ai_TutorialIntroAnswered() != 1)
      return 0;
    ai_Tutorial->state = ai_Tutorial->next;
    he_ActivateSlot(0);
    return 0;
  case 4: /* the timed first text window */
    if (ai_Tutorial->run->goal == 3) {
      ai_CampaignStep(0, 0, 0, 0);
      return 0;
    }
    if (d3_Time > ai_Tutorial->textAt + ai_Tutorial->run->text1Time) {
      ai_Tutorial->textAt = d3_Time;
      if (ai_Tutorial->text1Shown == 0 && ai_Tutorial->run->text1) {
        ai_Tutorial->text1Shown = 1;
        ai_TutorialShowText();
      }
    } else if (d3_Time > ai_Tutorial->textAt + 0x238) {
      if (ai_Tutorial->text1Shown != 1)
        return 0;
      ai_Tutorial->textAt = d3_Time;
      ai_Tutorial->text1Shown = 0;
      ai_TutorialHideText();
    }
    if (ai_Tutorial->text1Shown != 1)
      return 0;
    d2_RaiseViewWindows(ai_Tutorial->text1Win);
    return 0;
  case 5: /* drop the first text window, open the first step */
    ai_Tutorial->textAt = d3_Time;
    ai_Tutorial->text1Shown = 0;
    ai_TutorialHideText();
    ai_Tutorial->phase = 2;
    if (ai_Tutorial->run->stepCount > 0) {
      ai_Tutorial->step = 0;
      ai_Tutorial->state = 6;
      ai_Tutorial->next = 6;
      ai_TutorialStepForm();
      return 0;
    }
    ai_Tutorial->state = 7;
    ai_Tutorial->next = 7;
    return 0;
  case 6: /* one step of the chain: its control is enabled after the step's delay */
    tb_Paused = d3_Time >= ai_Tutorial->run->steps[ai_Tutorial->step].delay +
                               ai_Tutorial->stepAt;
    d2_SetObjEnabled(ai_Tutorial->stepControl, tb_Paused);
    if (ai_TutorialStepClicked() != 1)
      return 0;
    ai_Tutorial->step++;
    ai_Tutorial->textAt = d3_Time;
    if (ai_Tutorial->step < ai_Tutorial->run->stepCount) {
      ai_Tutorial->stepAt = d3_Time;
      ai_TutorialStepForm();
      return 0;
    }
    ai_Tutorial->state = 7;
    ai_Tutorial->next = 7;
    return 0;
  case 7: /* the chain is done: the second text window or the tail */
    ai_Tutorial->phase = 3;
    ai_Tutorial->stepAt = d3_Time;
    ai_Tutorial->stepArg = 0;
    ai_TutorialStepForm();
    tb_Paused = 0;
    if (ai_Tutorial->run->text2Goal) {
      ai_Tutorial->state = 9;
      ai_Tutorial->next = 9;
      return 0;
    }
    ai_Tutorial->state = 0xa;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->statusShown = ai_Tutorial->run->statusText == 0;
    return 0;
  case 9: /* the second text window and the marker */
    if (ai_Tutorial->text1Shown == 1) {
      ai_Tutorial->textAt = d3_Time;
      ai_Tutorial->text1Shown = 0;
      ai_TutorialHideText();
    }
    if (ai_Tutorial->text2Shown == 0 && ai_Tutorial->run->text2) {
      ai_Tutorial->text2Shown = 1;
      ai_TutorialShowText2();
      ai_TutorialMarkerUpdate(0);
    }
    if (ai_Tutorial->text2Shown == 1)
      d2_RaiseViewWindows(ai_Tutorial->text2Win);
    ai_TutorialMarkerUpdate(1);
    return 0;
  case 0xa: /* the tail: after tailTime the camera returns and the state 0xb follows */
    if (ai_Tutorial->text1Shown == 1) {
      ai_Tutorial->textAt = d3_Time;
      ai_Tutorial->text1Shown = 0;
      ai_TutorialHideText();
    }
    if (d3_Time > ai_Tutorial->run->tailTime + ai_Tutorial->stepAt) {
      sv_CameraFollow();
      sv_PopRequest = sv_FrameDepth - sv_FrameBase;
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
    }
    if (ai_Tutorial->statusShown)
      return 0;
    if (!ai_Tutorial->run->statusText)
      return 0;
    sv_SetStatusText(txt_Ptrs[ai_Tutorial->run->statusText]);
    if (ai_Tutorial->run->voice) {
      if (ai_Tutorial->voice) {
        if (sb_IsPlaying(ai_Tutorial->voice))
          sb_Stop(ai_Tutorial->voice, 0);
        ai_Tutorial->voice = 0;
      }
      ai_Tutorial->voice = snd_PlayVoice(-7, 0, ai_Tutorial->run->voice, -1);
    }
    ai_Tutorial->statusShown = 1;
    ai_TutorialShowRunText();
    return 0;
  case 0xb: /* the second tail: after tail2Time the state 0xc */
    if (ai_Tutorial->text1Shown == 1) {
      ai_Tutorial->textAt = d3_Time;
      ai_Tutorial->text1Shown = 0;
      ai_TutorialHideText();
    }
    if (d3_Time > ai_Tutorial->run->tail2Time + ai_Tutorial->stepAt) {
      sv_CameraFollow();
      sv_PopRequest = sv_FrameDepth - sv_FrameBase;
      ai_Tutorial->state = 0xc;
      ai_Tutorial->next = 0xc;
      ai_Tutorial->stepAt = d3_Time;
    }
    if (ai_Tutorial->statusShown)
      return 0;
    if (!ai_Tutorial->run->statusText)
      return 0;
    sv_SetStatusText(txt_Ptrs[ai_Tutorial->run->statusText]);
    if (ai_Tutorial->run->voice) {
      if (ai_Tutorial->voice) {
        if (sb_IsPlaying(ai_Tutorial->voice))
          sb_Stop(ai_Tutorial->voice, 0);
        ai_Tutorial->voice = 0;
      }
      ai_Tutorial->voice = snd_PlayVoice(-7, 0, ai_Tutorial->run->voice, -1);
    }
    ai_Tutorial->statusShown = 1;
    ai_TutorialShowRunText();
    return 0;
  case 0xc: /* the run is over: the next run record */
    if (ai_Tutorial->text1Shown == 1) {
      ai_Tutorial->textAt = d3_Time;
      ai_Tutorial->text1Shown = 0;
      ai_TutorialHideText();
    }
    if (ai_Tutorial->run->hook)
      ai_Tutorial->run->hook(1);
    ai_Tutorial->run = ai_Tutorial->run->next;
    ai_Tutorial->state = 1;
    ai_Tutorial->next = 1;
    sv_SetStatusText("");
    return 0;
  }
  return 0;
}
/* 0x576020, clears the end-of-game gate 0x6f2660 (checked by the tick 0x575860 at 0x575915) */

void unk_ClearEndGameGate(void) { ai_TutorialRunning = 0; }
/* 0x576030, sets the end-of-game gate 0x6f2660 (the setter counterpart of 0x576020) */

void unk_SetEndGameGate(void) { ai_TutorialRunning = 1; }
/* 0x576040, one event of the tutorial run (a the event index, b / c its kind / result, d only for the hook): the
   run's stepHook gets all four as a TUTEVENT when it has one; else, for a run of mode 2, the event that meets the
   run's goal (or the second text window's text2Goal) moves the states 4 / 9 / 0xa on (phase 1: next 5 or back to 4;
   phase 3: 4 -> 9, 9 -> 0xa or back to 4, 0xa -> 0xb); for the other modes the goal event in the states 4 / 0xa
   switches to goalState (c == 0) or 0xb, and a timed goal (3) to goalState once tailTime has passed. Counts the
   handled events in campaignSteps */

void ai_CampaignStep(int a, void *b, int c, int d) {
  TUTEVENT p;
  int (*hook)(TUTEVENT *);

  if (!ai_TutorialOn)
    return;
  if (!ai_Tutorial->run)
    return;
  p.event = a;
  p.obj = b;
  p.stage = c;
  p.arg = d;
  if (ai_Tutorial->run->mode != 2) {
    if (ai_Tutorial->next != 4 && ai_Tutorial->next != 0xa)
      return;
    hook = ai_Tutorial->run->stepHook;
    if (hook) {
      hook(&p);
      ai_Tutorial->campaignSteps++;
      return;
    }
    if (ai_Tutorial->run->goal == 3) {
      if (d3_Time > ai_Tutorial->run->tailTime + ai_Tutorial->stepAt) {
        ai_Tutorial->state = ai_Tutorial->run->goalState;
        ai_Tutorial->next = ai_Tutorial->run->goalState;
        ai_Tutorial->stepAt = d3_Time;
        ai_Tutorial->statusShown = 1;
      }
      return;
    }
    if (ai_Tutorial->run->goal == a) {
      if (c == 0)
        ai_Tutorial->state = ai_Tutorial->run->goalState;
      else
        ai_Tutorial->state = 0xb;
      ai_Tutorial->next = ai_Tutorial->state;
      ai_Tutorial->stepAt = d3_Time;
    }
    ai_Tutorial->campaignSteps++;
    return;
  }
  if (ai_Tutorial->next != 4 && ai_Tutorial->next != 9 &&
      ai_Tutorial->next != 0xa)
    return;
  hook = ai_Tutorial->run->stepHook;
  if (hook) {
    hook(&p);
    return;
  }
  if (ai_Tutorial->phase == 1) {
    if (c == 0) {
      if (ai_Tutorial->run->goal == a) {
        ai_Tutorial->next = 5;
        ai_Tutorial->stepAt = d3_Time;
        if (b)
          ai_Tutorial->stepArg = b;
      }
    } else if (c == 1 && ai_Tutorial->run->goal == a) {
      ai_Tutorial->next = 4;
      ai_Tutorial->stepAt = d3_Time;
      ai_Tutorial->text2Shown = 0;
      ai_TutorialHideText2();
      ai_TutorialMarkerUpdate(2);
    }
    ai_Tutorial->state = ai_Tutorial->next;
    ai_Tutorial->campaignSteps++;
    return;
  }
  if (ai_Tutorial->phase == 3) {
    if (ai_Tutorial->next == 9) {
      if (ai_Tutorial->run->text2Goal && ai_Tutorial->run->text2Goal == a) {
        ai_Tutorial->state = 0xa;
        ai_Tutorial->next = 0xa;
        ai_Tutorial->stepAt = d3_Time;
        ai_Tutorial->campaignSteps++;
        return;
      }
      if (ai_Tutorial->run->goal == a && c == 1) {
        ai_Tutorial->state = 4;
        ai_Tutorial->next = 4;
        ai_Tutorial->stepAt = d3_Time;
        ai_Tutorial->text2Shown = 0;
        ai_TutorialHideText2();
        ai_TutorialMarkerUpdate(2);
        ai_Tutorial->campaignSteps++;
        return;
      }
    } else if (ai_Tutorial->next == 0xa) {
      if (ai_Tutorial->run->goal == a && c == 1) {
        ai_Tutorial->state = 0xb;
        ai_Tutorial->next = 0xb;
        ai_Tutorial->stepAt = d3_Time;
      }
    } else if (ai_Tutorial->next == 4) {
      if (ai_Tutorial->run->goal == a && c == 0) {
        ai_Tutorial->state = 9;
        ai_Tutorial->next = 9;
        ai_Tutorial->stepAt = d3_Time;
      }
    }
  }
  ai_Tutorial->campaignSteps++;
}
/* 0x576340, asks the current run record's query callback: hands it the four arguments as a TUTEVENT and returns
   its answer; 1 (no objection) while the tutorial is off, no run is current or the run has no callback, 0 while
   tb_Paused is set */

int ai_ScriptQuery(int a, void *b, int c, int d) {
  TUTEVENT args;

  if (!ai_TutorialOn)
    return 1;
  if (!ai_Tutorial->run)
    return 1;
  if (tb_Paused)
    return 0;
  if (!ai_Tutorial->run->query)
    return 1;
  args.event = a;
  args.obj = b;
  args.stage = c;
  args.arg = d;
  return ai_Tutorial->run->query(&args);
}
/* 0x5763c0, 1 when the current run record's allow mask (TUTRUN.allowMask) has a bit of `mask`, else 0; 1 while
   the tutorial is off (ai_TutorialOn) and when the state record holds no run, 0 in the phase 2 or the state 5 and
   while the time base is paused (tb_Paused) */

int ai_RunAllows(int mask) {
  if (!ai_TutorialOn)
    return 1;
  if (ai_Tutorial->phase == 2 || ai_Tutorial->state == 5)
    return 0;
  if (!ai_Tutorial->run)
    return 1;
  if (tb_Paused)
    return 0;
  return (ai_Tutorial->run->allowMask & mask) != 0;
}
/* 0x576410, the same predicate as ai_RunAllows on the run record's second allow mask (TUTRUN.allowMask2): the
   contact menu entries the tutorial allows */

int ai_RunAllowsContact(int mask) {
  if (!ai_TutorialOn)
    return 1;
  if (ai_Tutorial->phase == 2 || ai_Tutorial->state == 5)
    return 0;
  if (!ai_Tutorial->run)
    return 1;
  if (tb_Paused)
    return 0;
  return (ai_Tutorial->run->allowMask2 & mask) != 0;
}
/* 0x576460, 1 while the tutorial lets a building window open: 1 while it is off (ai_TutorialOn), else 0 in the
   phase 2 or the state 5, 1 otherwise */

int ai_RunAllowsWindow(void) {
  if (!ai_TutorialOn)
    return 1;
  if (ai_Tutorial->phase == 2 || ai_Tutorial->state == 5)
    return 0;
  return 1;
}
/* 0x576490, a callback predicate on the first of the four step arguments (TUTEVENT.event): 0 for the
   kinds 0x19 / 0x1b / 0x29, else 1 (Ghidra missed this start; it ends the 80 byte record of 0x576460 at 0x5764ae) */

int ai_TutorialQueryDefault(TUTEVENT *p) {
  if (p->event == 0x19 || p->event == 0x1b || p->event == 0x29)
    return 0;
  return 1;
}
/* 0x5764b0, the default query callback of the run records (TUTRUN.query): 0 (refuse) for the event 0x1a on a
   building of the type kind 0x12 while the panel shows the room 0x74, else 1 (allow); the other callbacks fall
   back to it */

int ai_QueryDefault(TUTEVENT *args) {
  AIBLD *bld;

  if (args->event != 0x1a || !args->obj)
    return 1;
  bld = args->obj;
  if (ai_BTypesPtr[bld->type].kind == 0x12 && sv_PanelShown->type == 0x74)
    return 0;
  return 1;
}
/* 0x576500, a run record's query callback for the building type kind 0xf: the event 0x19 on such a building is
   allowed only with the argument 0x10e, the event 0x1a on it is refused while the panel shows the room 0x10e;
   the event 0x1b is refused, everything else allowed */

int ai_QueryBuilding0f(TUTEVENT *args) {
  if (args->event == 0x19 && args->obj) {
    if (ai_BTypesPtr[((AIBLD *)args->obj)->type].kind == 0xf && args->arg == 0x10e)
      return 1;
    return 0;
  }
  if (args->event == 0x1a && args->obj) {
    if (ai_BTypesPtr[((AIBLD *)args->obj)->type].kind == 0xf &&
        sv_PanelShown->type == 0x10e)
      return 0;
    return 1;
  }
  return args->event != 0x1b;
}
/* 0x576590, the query callback of the run record FTInitChapter2Step3: allows only the event 0x19 on a building
   of the type kind 0xf with the argument 0x110, refuses everything else */

int ai_QueryChapter2Step3(TUTEVENT *args) {
  if (args->event == 0x19 && args->obj &&
      ai_BTypesPtr[((AIBLD *)args->obj)->type].kind == 0xf && args->arg == 0x110)
    return 1;
  return 0;
}
/* 0x5765e0, 1 for the kind 0x1a with a record */

int ai_QueryChapter2Step4(TUTEVENT *p) {
  if (p->event == 0x1a && p->obj)
    return 1;
  return 0;
}
/* 0x576600, the query callback of the run record FTInitChapter2Step5: refuses the event 0x19 on a building of
   another type kind than 0xf, allows everything else */

int ai_QueryChapter2Step5(TUTEVENT *args) {
  if (args->event == 0x19 && args->obj &&
      ai_BTypesPtr[((AIBLD *)args->obj)->type].kind != 0xf)
    return 0;
  return 1;
}
/* 0x576640, the query callback of the run record FTInitChapter2Step6: refuses the event 0x19 on a building of
   another type kind than 0xf or 2, allows everything else */

int ai_QueryChapter2Step6(TUTEVENT *args) {
  AIBTYPE *type;

  if (args->event == 0x19 && args->obj) {
    type = &ai_BTypesPtr[((AIBLD *)args->obj)->type];
    if (type->kind != 0xf && type->kind != 2)
      return 0;
  }
  return 1;
}
/* 0x576680, the query callback of the run record FTInitChapter2Step7: refuses the event 0x19 on a building of
   another type kind than 0xf, 2 or 0x12, allows everything else */

int ai_QueryChapter2Step7(TUTEVENT *args) {
  AIBTYPE *type;

  if (args->event == 0x19 && args->obj) {
    type = &ai_BTypesPtr[((AIBLD *)args->obj)->type];
    if (type->kind != 0xf && type->kind != 2 && type->kind != 0x12)
      return 0;
  }
  return 1;
}
/* 0x5766d0, the step callback of the run record FTInitChapter1Step5: the event 0xa with the argument 0 switches
   the state 4 to 9, with 1 the state 9 back to 4 and 0xa to 0xb; the event 7 on a record whose byte +2 is 5
   switches the state 9 to 0xa; each switch restarts the step clock and answers 1, anything else answers 3 */

int ai_StepChapter1Step5(TUTEVENT *args) {
  if (args->event == 0xa) {
    if (args->stage == 0 && ai_Tutorial->next == 4) {
      ai_Tutorial->state = 9;
      ai_Tutorial->next = 9;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
    if (args->stage == 1) {
      if (ai_Tutorial->next == 9) {
        ai_Tutorial->state = 4;
        ai_Tutorial->next = 4;
        ai_Tutorial->stepAt = d3_Time;
        return 1;
      }
      if (ai_Tutorial->next == 0xa) {
        ai_Tutorial->state = 0xb;
        ai_Tutorial->next = 0xb;
        ai_Tutorial->stepAt = d3_Time;
        return 1;
      }
    }
  } else if (args->event == 7 && args->obj && ai_Tutorial->next == 9 &&
             ((AICHAR *)args->obj)->kind == 5) {
    ai_Tutorial->state = 0xa;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
  return 3;
}
/* 0x5767d0, the kind 0xd with a building whose table byte is 0xa moves the pending state to 0xb (1), else 3 */

int ai_StepChapter1Step10(TUTEVENT *p) {
  AIBTYPE *type;

  if (p->event == 0xd && p->obj) {
    type = &ai_BTypesPtr[((AIBLD *)p->obj)->type];
    if (type->kind == 0xa) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x576830, the kinds 0x17 / 0x18 set the pending state 0xa / 0xb (1), else 3. Ends at 0x57689f; 0x5768a0 is a
   new start without nop padding */

int ai_StepChapter2Step1(TUTEVENT *p) {
  if (p->event == 0x17) {
    ai_Tutorial->state = 0xa;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
  if (p->event == 0x18) {
    ai_Tutorial->state = 0xb;
    ai_Tutorial->next = 0xb;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
  return 3;
}
/* 0x5768a0, the step hook of the run record FTInitChapter2Step2: with `arg` 0 it opens the town hall (the
   building type 0xf, gm_BuildQuery (1, 5, 0xf)) at the room 0x10e; no return value */

void ai_HookChapter2Step2(int arg) {
  AIBLD *b;

  if (arg)
    return;
  b = gm_BuildQuery(1, 5, 0xf);
  if (b)
    b->mainRoom = 0x10e;
}
/* 0x5768d0, the kind 0x19 with a record whose word is 0x10e moves the pending state to 0xb (1), else 3 */

int ai_StepChapter2Step2(TUTEVENT *p) {
  if (p->event == 0x19 && p->obj) {
    unsigned short *room = p->obj;

    if (*room == 0x10e) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x576920, the same as 0x5768d0 for the kind 0x19 and the record word 0x110 */

int ai_StepChapter2Step3(TUTEVENT *p) {
  if (p->event == 0x19 && p->obj) {
    unsigned short *room = p->obj;

    if (*room == 0x110) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x576970, the same for the kind 0x1a and the record word 0x110 */

int ai_StepChapter2Step4(TUTEVENT *p) {
  if (p->event == 0x1a && p->obj) {
    unsigned short *room = p->obj;

    if (*room == 0x110) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x5769c0, the kinds 0x1b / 0x1c with a building whose table byte is 0xd: the kind 0x1b only while the pending
   state is 4 (state 0xa), the kind 0x1c in any state (state 0xb); else 3. Ends 0x576a7f; 0x576a80 is a new start
   without nop padding */

int ai_StepChapter2Step5(TUTEVENT *p) {
  AIBLD *b;

  if (p->event == 0x1b) {
    if (!p->obj)
      goto next;
    if (ai_Tutorial->next != 4)
      goto next;
    b = p->obj;
    if (ai_BTypesPtr[b->type].kind != 0xd)
      goto fail;
    ai_Tutorial->state = 0xa;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
next:
  if (p->event == 0x1c) {
    if (!p->obj)
      goto fail;
    b = p->obj;
    if (ai_BTypesPtr[b->type].kind != 0xd)
      goto fail;
    ai_Tutorial->state = 0xb;
    ai_Tutorial->next = 0xb;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
fail:
  return 3;
}
/* 0x576a80, when `arg` is 1, finds a record (0x501190 (1, 5, 0xa)) and passes it to 0x521960 (r, -1, 0x631090);
   no return value */

void ai_HookChapter2Step5(int arg) {
  AIBLD *r;

  if (arg != 1)
    return;
  r = gm_BuildQuery(1, 5, 0xa);
  if (r)
    sv_SelectPanelObject(r, -1, "");
}
/* 0x576ab0, the kinds 0x19 / 0x1a with a record whose word is 0x13: the kind 0x19 only in the pending state 4
   (state 0xa), the kind 0x1a in any state (state 0xb); else 3 */

int ai_StepChapter2Step6(TUTEVENT *p) {
  if (p->event == 0x19 && p->obj && ai_Tutorial->next == 4) {
    unsigned short *room = p->obj;

    if (*room != 0x13)
      return 3;
    ai_Tutorial->state = 0xa;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->stepAt = d3_Time;
    return 1;
  }
  if (p->event == 0x1a && p->obj) {
    unsigned short *room = p->obj;

    if (*room == 0x13) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x576b50, the kind 0x19 with a record whose word is 0x74 moves the pending state to 0xb (1), else 3 */

int ai_StepChapter2Step7(TUTEVENT *p) {
  if (p->event == 0x19 && p->obj) {
    unsigned short *room = p->obj;

    if (*room == 0x74) {
      ai_Tutorial->state = 0xb;
      ai_Tutorial->next = 0xb;
      ai_Tutorial->stepAt = d3_Time;
      return 1;
    }
  }
  return 3;
}
/* 0x576ba0, a transition callback on the kinds 0x2b / 0x10 for a building (table 0x7e3f30, byte 0x12) whose word
   +0x27 is the player's 0x6f25b8: the kind 0x2b with the step word p->arg 0xc / 0x1df and the flag +0x38 clear sets
   the flag and the state 0xa, and answers 3; the kind 0x10 sets the pending state 9 (p->stage 0), 0xb / 4 (p->stage 1 by
   the flag +0x38), applies it and answers 1 */

int ai_StepChapter4Step2(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind != 0x12)
      return 3;
    if (((AIBLD *)p->obj)->owner != ai_PlayerId)
      return 3;
    if (ai_Tutorial->goalDone)
      return 3;
    if (p->arg != 0xc && p->arg != 0x1df)
      return 3;
    ai_Tutorial->goalDone = 1;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->state = ai_Tutorial->next;
    ai_Tutorial->stepAt = d3_Time;
    return 3;
  }
  if (p->event != 0x10 || !p->obj)
    return 3;
  kind = ((AIBLD *)p->obj)->type;
  if (ai_BTypesPtr[kind].kind != 0x12)
    return 3;
  if (((AIBLD *)p->obj)->owner != ai_PlayerId)
    return 3;
  if (p->stage == 0 && !ai_Tutorial->goalDone)
    ai_Tutorial->next = 9;
  if (p->stage == 1) {
    if (ai_Tutorial->goalDone == 1)
      ai_Tutorial->next = 0xb;
    else
      ai_Tutorial->next = 4;
  }
  ai_Tutorial->state = ai_Tutorial->next;
  ai_Tutorial->stepAt = d3_Time;
  return 1;
}
/* 0x576cd0, a predicate: 1 for the kinds 0x1a / 0x19 / 0x1c, and for the kind 0x2b on the player's building (byte
   0x12, word +0x27 = 0x6f25b8) with the step word 0xc / 0x1df; else 0 */

int ai_QueryChapter4Step2(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind == 0x12 &&
        ((AIBLD *)p->obj)->owner == ai_PlayerId &&
        (p->arg == 0xc || p->arg == 0x1df))
      return 1;
  }
  if (p->event == 0x1a || p->event == 0x19 || p->event == 0x1c)
    return 1;
  return 0;
}
/* 0x576d40, the twin of ai_StepChapter4Step2 (0x576ba0) for the kinds 0x2b / 0x11: on a building of the type kind
   0x12 that the player owns, the kind 0x2b with the step word p->arg 0x78 / 0x79 / 0x7a and the goal not met yet
   meets the goal and switches to the state 0xa (answers 3); the kind 0x11 sets the pending state 9 (p->stage 0, goal
   open), 0xb / 4 (p->stage 1, by the goal), applies it and answers 1 */

int ai_StepChapter4Step4(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind != 0x12)
      return 3;
    if (((AIBLD *)p->obj)->owner != ai_PlayerId)
      return 3;
    if (ai_Tutorial->goalDone)
      return 3;
    if (p->arg != 0x79 && p->arg != 0x7a && p->arg != 0x78)
      return 3;
    ai_Tutorial->goalDone = 1;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->state = ai_Tutorial->next;
    ai_Tutorial->stepAt = d3_Time;
    return 3;
  }
  if (p->event != 0x11 || !p->obj)
    return 3;
  kind = ((AIBLD *)p->obj)->type;
  if (ai_BTypesPtr[kind].kind != 0x12)
    return 3;
  if (((AIBLD *)p->obj)->owner != ai_PlayerId)
    return 3;
  if (p->stage == 0 && !ai_Tutorial->goalDone)
    ai_Tutorial->next = 9;
  if (p->stage == 1) {
    if (ai_Tutorial->goalDone == 1)
      ai_Tutorial->next = 0xb;
    else
      ai_Tutorial->next = 4;
  }
  ai_Tutorial->state = ai_Tutorial->next;
  ai_Tutorial->stepAt = d3_Time;
  return 1;
}
/* 0x576e70, the predicate twin of 0x576cd0: 1 for the player's building (byte 0x12, word +0x27 = 0x6f25b8) with
   the step word 0x78 / 0x79 / 0x7a; else the answer of 0x5764b0 */

int ai_QueryChapter4Step4(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind == 0x12 &&
        ((AIBLD *)p->obj)->owner == ai_PlayerId &&
        (p->arg == 0x79 || p->arg == 0x7a || p->arg == 0x78))
      return 1;
  }
  return ai_QueryDefault(p);
}
/* 0x576ee0, the twin of 0x576ba0 for a building of the table byte 0x2: the kind 0x2b with the step word
   0x5 / 0x2 / 0xd / 0x8 and the flag +0x38 clear sets the flag and the state 0xa (3); the kind 0x10 sets the
   pending state 9 / 0xb / 4, applies it and answers 1 */

int ai_StepChapter4Step5(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind != 2)
      return 3;
    if (((AIBLD *)p->obj)->owner != ai_PlayerId)
      return 3;
    if (ai_Tutorial->goalDone)
      return 3;
    if (p->arg != 5 && p->arg != 2 && p->arg != 0xd && p->arg != 8)
      return 3;
    ai_Tutorial->goalDone = 1;
    ai_Tutorial->next = 0xa;
    ai_Tutorial->state = ai_Tutorial->next;
    ai_Tutorial->stepAt = d3_Time;
    return 3;
  }
  if (p->event != 0x10 || !p->obj)
    return 3;
  kind = ((AIBLD *)p->obj)->type;
  if (ai_BTypesPtr[kind].kind != 2)
    return 3;
  if (((AIBLD *)p->obj)->owner != ai_PlayerId)
    return 3;
  if (p->stage == 0 && !ai_Tutorial->goalDone)
    ai_Tutorial->next = 9;
  if (p->stage == 1) {
    if (ai_Tutorial->goalDone == 1)
      ai_Tutorial->next = 0xb;
    else
      ai_Tutorial->next = 4;
  }
  ai_Tutorial->state = ai_Tutorial->next;
  ai_Tutorial->stepAt = d3_Time;
  return 1;
}
/* 0x577020, the predicate twin of 0x576ee0: 1 for a building of the table byte 0x2 with the step word
   0x5 / 0x2 / 0xd / 0x8 and for the kinds 0x1a / 0x19 / 0x1c; else 0 */

int ai_QueryChapter4Step5(TUTEVENT *p) {
  int kind;

  if (p->event == 0x2b && p->obj) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind == 2 && ((AIBLD *)p->obj)->owner == ai_PlayerId &&
        (p->arg == 5 || p->arg == 2 || p->arg == 0xd || p->arg == 8))
      return 1;
  }
  if (p->event == 0x1a || p->event == 0x19 || p->event == 0x1c)
    return 1;
  return 0;
}
/* 0x5770a0, when `arg` is 0: posts the message 0x2bc0 for the player's character id (0x770b80 + id * 0x21c, +4) */

void ai_HookChapter4Step(int arg) {
  int id;

  if (arg)
    return;
  id = ai_Chars[ai_PlayerId].netId;
  cm_SendMoveGoodsUnchecked(id, -1, 0, 0x2bc0);
}
/* 0x5770e0, a transition callback (0x30 B; a start the ret+nop scan missed: it follows 0x5770a0's nop fill and
   runs to 0x57710f): for the event kind 0x20 with the step p->arg 0x155 it answers 1 while the state record's +0x3c
   is 3, else 0; every other event goes on to 0x5764b0 */

int ai_QueryChapter3Step2(TUTEVENT *p) {
  if (p->event == 0x20) {
    if (p->arg == 0x155 && ai_Tutorial->phase == 3)
      return 1;
    return 0;
  }
  return ai_QueryDefault(p);
}
/* 0x577110, the run hook of the run record FTInitChapter3Step2: at the run's start (end 0) finds the first
   character whose current building belongs to the player and, when 0x55ea60 answers for it, sends it to the
   entrance dummy ("dummy_EINGANG", message 0x30) and posts the message 0x2f with the same values */

void ai_HookChapter3Step2(int end) {
  AICHAR *chr;
  int x, y;
  int i;

  if (end)
    return;
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].bld && ai_Chars[i].bld->owner == ai_PlayerId) {
      chr = &ai_Chars[i];
      if (!chr)
        return;
      if (!he_FigureContact(chr, &x, &y))
        return;
      cm_RequestChrMoveToUniverse(chr->netId, x, y, "dummy_EINGANG");
      cm_RequestChrMove(chr->netId, x, y, "");
      return;
    }
  }
}
/* 0x5771b0, a transition callback on the flag S+0x38: it is raised to 1 by the kind 0x25 with the step word
   0x155, and to 2 by the kind 0x24 on a building with the table byte 0xa (1); else 0, and the answer of 0x5764b0
   when the flag is below the needed value or no record is given */

int ai_QueryChapter3Step6(TUTEVENT *p) {
  int kind;

  if (ai_Tutorial->goalDone >= 0 && p->event == 0x25 && p->arg == 0x155) {
    ai_Tutorial->goalDone = 1;
    return 1;
  }
  if (ai_Tutorial->goalDone >= 1 && p->obj && p->event == 0x24) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind == 0xa) {
      ai_Tutorial->goalDone = 2;
      return 1;
    }
    return 0;
  }
  return ai_QueryDefault(p);
}
/* 0x577230, when `arg` is 0: posts the message 0x2bc0 for the player's character id (0x770b80 + id * 0x21c, +4)
   and a fight message (0x4c4880) on the record of 0x500ec0 (0x155): (id +2, -1, 0x155, 3, 0x6f1bc5, 0) */

void ai_HookChapter5Step2(int arg) {
  AIOBJ *r;
  int id;

  if (arg)
    return;
  r = gm_FindMarketObject(0x155);
  id = ai_Chars[ai_PlayerId].netId;
  cm_SendMoveGoodsUnchecked(id, -1, 0, 0x2bc0);
  cm_SendExSellObject(r->objId, -1, 0x155, 3, ai_OwnPlayer, 0);
}
/* 0x577290, the query callback of the run record FTInitChapter5Step2: once its goal is done (goalDone > 0) it
   allows only the event 0x29 on the market object 0x155 (and sets goalDone back to 1), refusing everything else;
   before that it allows everything */

int ai_QueryChapter5Step2(TUTEVENT *args) {
  if (ai_Tutorial->goalDone > 0) {
    if (args->event == 0x29 && args->arg == 0x155) {
      ai_Tutorial->goalDone = 1;
      return 1;
    }
    return 0;
  }
  return 1;
}
/* 0x5772d0, the marker step callback of the run record FTInitChapter5Step2 (ai_TutorialMarkerUpdate): picks the
   marker entry for the shown panel room - 0 for the room 0x92, 1 for 0x93 .. 0x97 and 0x2db - while the goal is
   not done; -1 (no marker) without a shown panel, for other rooms or once goalDone is set */

int ai_MarkerChapter5Step2(int mode) {
  unsigned short room;
  int r;

  if (sv_PanelShown) {
    room = sv_PanelShown->type;
    r = room;
    if (r >= 0x92 && (r <= 0x97 || r == 0x2db) && !ai_Tutorial->goalDone)
      return room != 0x92;
  }
  return -1;
}
/* 0x577320, the chapter 3 step 6 marker: the tutorial's goalDone flag (0 nothing, 1 the event kind 0x25 with the
   step word 0x155, 2 the building of the table byte 0xa visited) */

int ai_MarkerChapter3Step6(int mode) { return ai_Tutorial->goalDone; }
/* 0x577330, a transition callback on the goalDone flag: it is raised to 1 by the kind 0x28 (step word 0x155), to 2
   by the kind 0x27 (0x1d0) and to 3 by the kind 0x24 on the player's building (table byte 0x12, owner =
   ai_PlayerId), each when the flag already reaches the previous level (1) and the step fits; the kinds 0x1a /
   0x1c answer 1, everything else 0 */

int ai_QueryChapter3Step8(TUTEVENT *p) {
  int kind;

  if (ai_Tutorial->goalDone >= 0 && p->event == 0x28 && p->arg == 0x155) {
    ai_Tutorial->goalDone = 1;
    return 1;
  }
  if (ai_Tutorial->goalDone >= 1 && p->event == 0x27 && p->arg == 0x1d0) {
    ai_Tutorial->goalDone = 2;
    return 1;
  }
  if (ai_Tutorial->goalDone >= 2 && p->obj && p->event == 0x24) {
    kind = ((AIBLD *)p->obj)->type;
    if (ai_BTypesPtr[kind].kind == 0x12 &&
        ((AIBLD *)p->obj)->owner == ai_PlayerId) {
      ai_Tutorial->goalDone = 3;
      return 1;
    }
  }
  if (p->event == 0x1a || p->event == 0x1c)
    return 1;
  return 0;
}
/* 0x5773f0, the marker step callback of the run record FTInitChapter3Step8 (ai_TutorialMarkerUpdate): picks one
   of its five marker entries by the shown panel room (0x92 .. 0x97) and the goal progress goalDone - 0: 0 for
   the room 0x92, 3 for the others; 1: 1 for the room 0x95, 4 for the others; 2: 2; -1 (no marker) without a
   shown panel, for other rooms or another goalDone */

int ai_MarkerChapter3Step8(int mode) {
  unsigned short room;
  int r;
  int done;

  if (sv_PanelShown) {
    room = sv_PanelShown->type;
    r = room;
    if (r >= 0x92 && r <= 0x97) {
      done = ai_Tutorial->goalDone;
      if (done == 0)
        return room == 0x92 ? 0 : 3;
      if (done == 1)
        return room == 0x95 ? 1 : 4;
      if (done == 2)
        return done;
    }
  }
  return -1;
}
/* 0x577450, a step predicate: 1 for the kind 0x26 with the step word 0x1d0 while the goalDone flag is not negative
   (which sets the flag to 1), and for the kinds 0x1a / 0x1c; else 0 */

int ai_QueryChapter3Step10(TUTEVENT *p) {
  if (ai_Tutorial->goalDone >= 0 && p->event == 0x26 && p->arg == 0x1d0) {
    ai_Tutorial->goalDone = 1;
    return 1;
  }
  if (p->event == 0x1a || p->event == 0x1c)
    return 1;
  return 0;
}
/* 0x577490, releases the pending step argument (stepArg): with the step 2 through sv_BookForward, with the step 3
   through sv_BookBack; returns 0 */

int ai_StepShownChapter3Step4(void) {
  if (ai_Tutorial->step == 2 && ai_Tutorial->stepArg)
    sv_BookForward(ai_Tutorial->stepArg);
  else if (ai_Tutorial->step == 3 && ai_Tutorial->stepArg)
    sv_BookBack(ai_Tutorial->stepArg);
  return 0;
}
/* 0x5774d0, when `arg` is 0 and the building 0x6f2308 is not already of the table byte 0x12: finds a record
   (0x501190 (1, 5, 0x12)), picks 0x4ffe90 (r+0x5d, 1, 0, 0x74) and passes it (0x521960 (r, q+2, 0x631090)) */

void ai_HookChapter3Intro(int arg) {
  AIBLD *r;
  AIOBJ *q;
  int kind;

  if (arg)
    return;
  if (ai_PlayerBuilding) {
    kind = ai_PlayerBuilding->type;
    if (ai_BTypesPtr[kind].kind == 0x12)
      return;
  }
  r = gm_BuildQuery(1, 5, 0x12);
  if (!r)
    return;
  q = gm_Query(r->objList, 1, 0, 0x74);
  if (!q)
    return;
  sv_SelectPanelObject(r, q->objId, "");
}
/* 0x577540, when `arg` is 0 and the building 0x6f2308 is not already of the table byte 0x2: finds a record
   (0x501190 (2, 5, 2, 4, player) with the player word 0x6f25b8), picks 0x4ffe90 (r+0x5d, 1, 0, 0x13) and passes
   it (0x521960 (r, q+2, 0x631090)) */

void ai_HookChapter5Intro(int arg) {
  AIBLD *r;
  AIOBJ *q;
  int kind;

  if (arg)
    return;
  if (ai_PlayerBuilding) {
    kind = ai_PlayerBuilding->type;
    if (ai_BTypesPtr[kind].kind == 2)
      return;
  }
  r = gm_BuildQuery(2, 5, 2, 4, ai_PlayerId);
  if (!r)
    return;
  q = gm_Query(r->objList, 1, 0, 0x13);
  if (!q)
    return;
  sv_SelectPanelObject(r, q->objId, "");
}
/* 0x5775c0, the run hook of the run record FTInitChapter5Step4: at the run's start (end 0) sends two messages for
   the player's character - cm_SendSetField (netId, 0x1c8, 4, 0x4000, 0) and cm_SendMoveGoodsUnchecked (netId, -1,
   0, 0x3e80) */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_HookChapter5Intro and ai_HookChapter5Step4) are ours, the
   minimum that has the fitted key (16, 1): 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_sv_t_1(int *p, int a) {
  gm_GoodBld[0] = a;
}
#endif
void ai_HookChapter5Step4(int end) {
  AICHAR *chr;

  chr = &ai_Chars[ai_PlayerId];
  if (end)
    return;
  cm_SendSetField(chr->netId, 0x1c8, 4, 0x4000, 0);
  cm_SendMoveGoodsUnchecked(chr->netId, -1, 0, 0x3e80);
}
/* 0x577610, the run hook of the run record FTInitChapter5Step5: at the run's start (end 0) announces the office of the
   kind 1 as free (amt_AnnounceOfficeFree); at its end (1) finds the first character of the kind 5 and, when amt_GetOfficeCandidates offers it an office,
   lets it apply for the first candidate's office (amt_ApplyForOffice) */

void ai_HookChapter5Step5(int end) {
  AICHAR *chr;
  AMTCAND cand;
  int i;

  if (end == 0) {
    amt_AnnounceOfficeFree(1);
    return;
  }
  if (end != 1)
    return;
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 5) {
      chr = &ai_Chars[i];
      if (amt_GetOfficeCandidates(chr, 1, &cand) > 0)
        amt_ApplyForOffice(chr, cand.kind);
      return;
    }
  }
}
/* 0x577690, the run hook of the run record FTInitChapter5Step6: at the run's start (end 0), when
   amt_CheckOfficeColumns answers, sends a new scene party (cm_SendNewParty, a G28REC: kind 1, thing -1, the flags
   0xa0, now): its members are the characters of the kinds 6 and 7, and the (last) one of the kind 6 is its host */

void ai_HookChapter5Step6(int end) {
  G28REC party;
  int i, n;

  if (end)
    return;
  if (!amt_CheckOfficeColumns())
    return;
  memset(&party, 0, sizeof party);
  n = 0;
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 6) {
      party.host = ai_Chars[i].netId;
      party.members[n++] = ai_Chars[i].netId;
    } else if (ai_Chars[i].kind == 7)
      party.members[n++] = ai_Chars[i].netId;
  }
  party.used = n;
  party.kind = 1;
  party.flags = 0xa0;
  party.thing = -1;
  party.time = ai_Time_rec;
  cm_SendNewParty(&party);
}

/* 0x577740, the start of the tutorial's main event ("tutorial\main"): -4 without a host / with a running run
   record, else the event message 0x5ec (he_OpenEventSlot) with the form and picture 0x5ec, the run window's
   controls (d2_PlaceMainWindow, d2_CentreViewWindows, d2_SetForm (win, 0) / (win, 3)), sv_FitForm (d2_LastWindow),
   the intro text 0x7d (io_PrintText) and its object in continueObj (d2_GetWinObj (win, 3, text)); -1 without the
   run record, else 0. The host -> slot -> window chain is reloaded before every call as in the original */
int ai_TutorialOpenIntro(void) {
  AIJOB *host;

  host = ai_Tutorial->host;
  if (!host)
    return -4;
  if (host->slot)
    return -4;
  he_OpenEventSlot(host, 0, 0, "tutorial\\main", 0x5ec);
  if (!ai_Tutorial->host->slot)
    return -1;
  d2_PlaceMainWindow(ai_Tutorial->host->slot->win, 3);
  d2_CentreViewWindows(ai_Tutorial->host->slot->win);
  d2_SetForm(ai_Tutorial->host->slot->win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(ai_Tutorial->host->slot->win, 3);
  ai_Tutorial->continueObj =
      d2_GetWinObj(ai_Tutorial->host->slot->win, 3,
                   io_PrintText((intptr_t)"$Z%s", TXT_BUTTON_WEITER));
  return 0;
}
/* 0x577820, closes the tutorial's main event: -4 without a host / with no open event slot, else releases the slot
   (he_ReleaseSlot) and answers 0 */

int ai_TutorialCloseIntro(void) {
  AIJOB *host;

  host = ai_Tutorial->host;
  if (!host)
    return -4;
  if (!host->slot)
    return -4;
  he_ReleaseSlot(host);
  return 0;
}
/* 0x577850, clears the run window's two text controls: -4 without a host / with no open event slot, else sets the
   slot window's form 1 and 2, each followed by the "$C" text clear (io_PrintText); 0 */

int ai_TutorialClearRunWindow(void) {
  AIJOB *host;

  host = ai_Tutorial->host;
  if (!host)
    return -4;
  if (!host->slot)
    return -4;
  d2_SetForm(host->slot->win, 1);
  io_PrintText((intptr_t)"$C");
  d2_SetForm(ai_Tutorial->host->slot->win, 2);
  io_PrintText((intptr_t)"$C");
  return 0;
}
/* 0x5778b0, shows the current run's texts in the run window (the tutorial host's event slot window): clears it
   (ai_TutorialClearRunWindow), then control 1 / 2 get the run's mainText / mainText + 1 and its mainVoice is played
   (stopping the voice still playing); in the tails (states 0xa / 0xb) of the runs of the modes 1 / 2 the texts
   0x3fd3 / 0x3fd4 instead, without a voice. -4 without a run or a window, else 0 */

int ai_TutorialShowRunText(void) {
  if (!ai_Tutorial->run)
    return -4;
  if (ai_TutorialClearRunWindow() == -4)
    return -4;
  if ((ai_Tutorial->run->mode == 1 || ai_Tutorial->run->mode == 2) &&
      (ai_Tutorial->next == 0xa || ai_Tutorial->next == 0xb)) {
    d2_SetForm(ai_Tutorial->host->slot->win, 1);
    io_PrintText(TXT_TUTORIAL_IDLE);
    d2_SetForm(ai_Tutorial->host->slot->win, 2);
    io_PrintText(TXT_TUTORIAL_IDLE + 1);
    return 0;
  }
  d2_SetForm(ai_Tutorial->host->slot->win, 1);
  io_PrintText(ai_Tutorial->run->mainText);
  d2_SetForm(ai_Tutorial->host->slot->win, 2);
  io_PrintText(ai_Tutorial->run->mainText + 1);
  if (ai_Tutorial->run->mainVoice) {
    if (ai_Tutorial->voice) {
      if (sb_IsPlaying(ai_Tutorial->voice))
        sb_Stop(ai_Tutorial->voice, 0);
      ai_Tutorial->voice = 0;
    }
    ai_Tutorial->voice = snd_PlayVoice(-7, 0, ai_Tutorial->run->mainVoice, -1);
  }
  return 0;
}
/* 0x577a00, asks whether the player answered the tutorial's intro message: -4 without the host's event slot; 0
   while the active event window does not show an event of the kind 0x87 (the intro) or it is not answered yet;
   answered by a click on its continue object (continueObj) or, without a click, by the key DIK_RETURN - then
   the voice still playing is stopped and 1 answers (the answer code is written in each arm, as the
   original: VC6 cross-jumps the two copies) */

int ai_TutorialIntroAnswered(void) {
  if (!ai_Tutorial->host)
    return -4;
  if (!ai_Tutorial->host->slot)
    return -4;
  if (he_ActiveSlot->ev && he_ActiveSlot->ev->kind == 0x87) {
    if (d2_ClickId != -1) {
      if (d2_PointerObj == ai_Tutorial->continueObj) {
        if (ai_Tutorial->voice) {
          if (sb_IsPlaying(ai_Tutorial->voice))
            sb_Stop(ai_Tutorial->voice, 0);
          ai_Tutorial->voice = 0;
        }
        return 1;
      }
    } else if (dii_Last == DIK_RETURN) {
      if (ai_Tutorial->voice) {
        if (sb_IsPlaying(ai_Tutorial->voice))
          sb_Stop(ai_Tutorial->voice, 0);
        ai_Tutorial->voice = 0;
      }
      return 1;
    }
  }
  return 0;
}
/* 0x577a90, shows the run's first text window: nothing without a run record or its text1; else the status text
   is cleared and the window text1Win rewritten with the run's text1 and enabled, and when the run has a
   text1Voice, the playing voice is stopped and text1Voice played in its place */

void ai_TutorialShowText(void) {
  if (!ai_Tutorial->run)
    return;
  if (!ai_Tutorial->run->text1)
    return;
  sv_SetStatusText("");
  d2_SetForm(ai_Tutorial->text1Win, 0);
  io_PrintText((intptr_t)"$C");
  io_PrintText(ai_Tutorial->run->text1);
  d2_SetViewEnabled(ai_Tutorial->text1Win, 1);
  if (!ai_Tutorial->run->text1Voice)
    return;
  if (ai_Tutorial->voice) {
    if (sb_IsPlaying(ai_Tutorial->voice))
      sb_Stop(ai_Tutorial->voice, 0);
    ai_Tutorial->voice = 0;
  }
  ai_Tutorial->voice = snd_PlayVoice(-7, 0, ai_Tutorial->run->text1Voice, -1);
}
/* 0x577b60, clears the first text window text1Win: control 0 turned off (0x475f70), the text cleared to "$C"
   (0x602568, 0x515960) and the window disabled (0x475590); no return value */

void ai_TutorialHideText(void) {
  d2_SetForm(ai_Tutorial->text1Win, 0);
  io_PrintText((intptr_t)"$C");
  d2_SetViewEnabled(ai_Tutorial->text1Win, 0);
}
/* 0x577b90, shows the run's second text window, the sibling of ai_TutorialShowText: nothing without a run record
   or its text2; else the status text is cleared and the window text2Win rewritten with the run's text2 and
   enabled, and when the run has a text2Voice, the playing voice is stopped and text2Voice played in its place */

void ai_TutorialShowText2(void) {
  if (!ai_Tutorial->run)
    return;
  if (!ai_Tutorial->run->text2)
    return;
  sv_SetStatusText("");
  d2_SetForm(ai_Tutorial->text2Win, 0);
  io_PrintText((intptr_t)"$C");
  io_PrintText(ai_Tutorial->run->text2);
  d2_SetViewEnabled(ai_Tutorial->text2Win, 1);
  if (!ai_Tutorial->run->text2Voice)
    return;
  if (ai_Tutorial->voice) {
    if (sb_IsPlaying(ai_Tutorial->voice))
      sb_Stop(ai_Tutorial->voice, 0);
    ai_Tutorial->voice = 0;
  }
  ai_Tutorial->voice = snd_PlayVoice(-7, 0, ai_Tutorial->run->text2Voice, -1);
}
/* 0x577c60, clears the second text window text2Win: control 0 turned off (0x475f70), the text cleared to "$C"
   (0x602568, 0x515960) and the window disabled (0x475590); then the playing voice is stopped (0x426f20 /
   0x427290) and cleared; no return value */

void ai_TutorialHideText2(void) {
  d2_SetForm(ai_Tutorial->text2Win, 0);
  io_PrintText((intptr_t)"$C");
  d2_SetViewEnabled(ai_Tutorial->text2Win, 0);
  if (ai_Tutorial->voice) {
    if (sb_IsPlaying(ai_Tutorial->voice))
      sb_Stop(ai_Tutorial->voice, 0);
    ai_Tutorial->voice = 0;
  }
}
/* 0x577cd0, creates the tutorial progress form ("tutorial\progress"): the form id (0x4741f0) into progressForm,
   3 across (0x475850), its control 0 off (0x475f70), and the slider into progressSlider (0x46a960, x, 5, 400, 0, 400,
   0x75, 0x42, d2_LastWindow) at x = the last window's width / 2 - 200 (centered on the 400 wide slider) */

void ai_TutorialOpenProgress(void) {
  int i;

  ai_Tutorial->progressForm = d2_OpenForm(0, 0, "tutorial\\progress");
  d2_PlaceMainWindow(ai_Tutorial->progressForm, 3);
  d2_SetForm(ai_Tutorial->progressForm, 0);
  i = d2_LastWindow;
  ai_Tutorial->progressSlider = d2_WinOpenSlider(
      d2_WinsTbl[i].w / 2 - 0xc8, 5, 0x190, 0, 0x190, 0x75, 0x42, i);
}
/* 0x577d60, releases the tutorial progress form (36 B, a Ghidra-missed start after 0x577cd0's nop fill): nothing
   while progressForm is -1; else the view is closed (0x4758f0) and progressForm reset to -1 */

void ai_TutorialCloseProgress(void) {
  if (ai_Tutorial->progressForm != -1) {
    d2_CloseView(ai_Tutorial->progressForm);
    ai_Tutorial->progressForm = -1;
  }
}

#define TUT_SINCE(at) (d3_Time - (at) ? d3_Time - (at) : 0)
#define MINU(a, b) ((a) < (b) ? (a) : (b))
/* 0x577d90, updates the tutorial progress slider of the state 0xa: without a run record or in another state the
   progress form is released (ai_TutorialCloseProgress); else the form is opened when it is not, and its slider set to the
   part of the run's tailTime still left since stepAt, scaled to 0 .. 400 */

void ai_TutorialProgressSlider(void) {
  unsigned int t;
  int left;

  if (!ai_Tutorial->run || ai_Tutorial->state != 0xa) {
    ai_TutorialCloseProgress();
    return;
  }
  if (ai_Tutorial->progressForm == -1)
    ai_TutorialOpenProgress();
  t = MINU(TUT_SINCE(ai_Tutorial->stepAt), ai_Tutorial->run->tailTime);
  left = ai_Tutorial->run->tailTime - t;
  d2_SetObjValue(ai_Tutorial->progressSlider, 0, 400,
                 (int)((float)left / ai_Tutorial->run->tailTime * 400.0f), 1);
}
/* 0x577e50, shows the form of the run's current step: -4 without a run record; nothing (0) for a run without
   steps. Past the last step the run's stepShown callback runs and an open step form is closed (stepForm,
   stepControl -1, stepKind 4: none); when none was open, the original goes on to show the step past the end
   (it reads the step record behind the chain). Otherwise the step form of the step's kind (0 left, 1 right, 2 top, 3 bottom; -4 for another
   kind) is opened unless it is already open, when only its controls 1 / 2 are cleared (an open form of another
   kind is closed first, with stepControl -1 and stepKind 4; with no form open those two keep their values);
   control 1 gets the step's text, control 2 the continue text 0x7d whose object becomes stepControl; the
   step's voice replaces the playing one, and the run's stepShown callback runs */

int ai_TutorialStepForm(void) {
  if (!ai_Tutorial->run)
    return -4;
  if (!ai_Tutorial->run->stepCount)
    return 0;
  if (ai_Tutorial->step >= ai_Tutorial->run->stepCount) {
    if (ai_Tutorial->run->stepShown)
      ai_Tutorial->run->stepShown();
    if (ai_Tutorial->stepForm != -1) {
      d2_CloseView(ai_Tutorial->stepForm);
      ai_Tutorial->stepForm = -1;
      ai_Tutorial->stepControl = -1;
      ai_Tutorial->stepKind = 4;
      return 0;
    }
  }
  if (ai_Tutorial->stepKind ==
      ai_Tutorial->run->steps[ai_Tutorial->step].kind) {
    d2_SetForm(ai_Tutorial->stepForm, 1);
    io_PrintText((intptr_t)"$C");
    d2_SetForm(ai_Tutorial->stepForm, 2);
    io_PrintText((intptr_t)"$C");
  } else {
    if (ai_Tutorial->stepForm != -1) {
      d2_CloseView(ai_Tutorial->stepForm);
      ai_Tutorial->stepForm = -1;
      ai_Tutorial->stepControl = -1;
      ai_Tutorial->stepKind = 4;
    }
    if (ai_Tutorial->run->steps[ai_Tutorial->step].kind >= 4)
      return -4;
    switch (ai_Tutorial->run->steps[ai_Tutorial->step].kind) {
    case 0:
      ai_Tutorial->stepForm = d2_OpenForm(0, 0, "tutorial\\left_form");
      break;
    case 1:
      ai_Tutorial->stepForm = d2_OpenForm(0, 0, "tutorial\\right_form");
      break;
    case 2:
      ai_Tutorial->stepForm = d2_OpenForm(0, 0, "tutorial\\top_form");
      break;
    case 3:
      ai_Tutorial->stepForm = d2_OpenForm(0, 0, "tutorial\\bottom_form");
      break;
    }
    d2_PlaceMainWindow(ai_Tutorial->stepForm, 3);
    ai_Tutorial->stepKind = ai_Tutorial->run->steps[ai_Tutorial->step].kind;
  }
  d2_SetForm(ai_Tutorial->stepForm, 1);
  io_PrintText(ai_Tutorial->run->steps[ai_Tutorial->step].text);
  d2_SetForm(ai_Tutorial->stepForm, 2);
  ai_Tutorial->stepControl =
      d2_GetWinObj(ai_Tutorial->stepForm, 2,
                   io_PrintText((intptr_t)"$Z%s", TXT_BUTTON_WEITER));
  if (ai_Tutorial->run->steps[ai_Tutorial->step].voice) {
    if (ai_Tutorial->voice) {
      if (sb_IsPlaying(ai_Tutorial->voice))
        sb_Stop(ai_Tutorial->voice, 0);
      ai_Tutorial->voice = 0;
    }
    ai_Tutorial->voice = snd_PlayVoice(
        -7, 0, ai_Tutorial->run->steps[ai_Tutorial->step].voice, -1);
  }
  if (ai_Tutorial->run->stepShown)
    ai_Tutorial->run->stepShown();
  return 0;
}
/* 0x5780e0, predicate (49 B): -4 without the gate 0x6f265c; 0 while the input is idle (d2_ClickId == -1) or
   the clicked object (d2_PointerObj) is not the open step form's control (stepControl); 1 when it is */

int ai_TutorialStepClicked(void) {
  if (!ai_TutorialOn)
    return -4;
  if (d2_ClickId != -1 && d2_PointerObj == ai_Tutorial->stepControl)
    return 1;
  return 0;
}
/* 0x578120, attaches the tutorial's event record (host, the tutorial intro event 0x87's record) and resets the
   intro window's control object (continueObj) to -1 (43 B): -4 without the gate 0x6f265c, else 0 */

int ai_TutorialSetHost(AIJOB *per) {
  if (!ai_TutorialOn)
    return -4;
  ai_Tutorial->host = per;
  ai_Tutorial->continueObj = -1;
  return 0;
}
/* 0x578150, detaches the tutorial's event record (host) and resets the intro window's control object (continueObj)
   to -1 (26 B, no return value) */

void ai_TutorialClearHost(void) {
  ai_Tutorial->host = 0;
  ai_Tutorial->continueObj = -1;
}
/* 0x578170, the tutorial-off predicate (14 B): 1 while the tutorial does not run (ai_TutorialOn clear), else 0 */

int ai_TutorialOff(void) { return !ai_TutorialOn; }

void ai_TutorialStop();

/* 0x578180, starts the tutorial (called from 0x53bb20): -3 while it runs, -2 when no chapter is played; the run
   chain ai_TutorialRuns is built from the main intro, the chain of every chapter played (ai_TutorialChapterOn /
   ai_TutorialChapterInit, each appended at the tail of the chain) and the main outro; a failed builder stops the
   tutorial again (ai_TutorialStop) and gives -1. Then the state record is reset to the state 1 with the first run,
   both text windows opened hidden ("tutorial\inline_form", "tutorial\aux_form"), the progress form closed, and
   the tutorial set running; 0 */

int ai_TutorialStart(void) {
  TUTRUN *tail;
  TUTRUN *r;
  int cnt;
  int i;

  if (ai_TutorialOn != 0)
    return -3;
  cnt = 0;
  for (i = 0; i < 5; i++) {
    if (ai_TutorialChapterOn[i] == 1)
      cnt++;
  }
  if (!cnt)
    return -2;
  ai_TutorialRuns = ai_TutorialInitMainIntro();
  if (!ai_TutorialRuns)
    goto fail;
  for (tail = ai_TutorialRuns; tail->next; tail = tail->next)
    ;
  for (i = 0; i < 5; i++) {
    if (ai_TutorialChapterOn[i] == 1) {
      r = ai_TutorialChapterInit[i]();
      tail->next = r;
      if (!r)
        goto fail;
      while (tail->next)
        tail = tail->next;
    }
  }
  r = ai_TutorialInitMainOutro();
  tail->next = r;
  if (!r)
    goto fail;
  ai_Tutorial->state = 1;
  ai_Tutorial->next = 1;
  ai_Tutorial->textAt = d3_Time;
  ai_Tutorial->stepAt = d3_Time;
  ai_Tutorial->campaignSteps = 0;
  ai_Tutorial->voice = 0;
  ai_Tutorial->run = ai_TutorialRuns;
  ai_Tutorial->voice = 0;
  ai_Tutorial->host = 0;
  ai_Tutorial->continueObj = -1;
  ai_Tutorial->text1Win = d2_OpenForm(0, 0, "tutorial\\inline_form");
  d2_SetViewEnabled(ai_Tutorial->text1Win, 0);
  d2_PlaceMainWindow(ai_Tutorial->text1Win, 3);
  ai_Tutorial->text1Shown = 0;
  ai_Tutorial->statusShown = 0;
  ai_Tutorial->text2Shown = 0;
  ai_Tutorial->text2Win = d2_OpenForm(0, 0, "tutorial\\aux_form");
  d2_SetViewEnabled(ai_Tutorial->text2Win, 0);
  d2_PlaceMainWindow(ai_Tutorial->text2Win, 3);
  ai_Tutorial->phase = 0;
  ai_Tutorial->step = 0;
  ai_Tutorial->markerPhase = 0;
  ai_Tutorial->markerStep = 0;
  ai_Tutorial->markerAt = 0;
  ai_Tutorial->markerObj = -1;
  ai_Tutorial->progressForm = -1;
  ai_Tutorial->progressSlider = -1;
  ai_TutorialOn = 1;
  ai_TutorialRunning = 1;
  return 0;
fail:
  ai_TutorialStop();
  return -1;
}
/* 0x578370, the tutorial stop (196 B): the six voice banks (0x6f2640) unloaded when set (0x426ba0), the run
   record chain (ai_TutorialRuns, 0x6f2658) freed by 0x578440 and cleared; the state record 0x5eec60 reset (state,
   textAt, stepAt, campaignSteps, voice, run, host = 0, continueObj = -1, the windows text1Win / text2Win released
   (0x4758f0) and set to -1, voice cleared again), the gates ai_TutorialOn / ai_TutorialRunning = 0; no return
   value */

void ai_TutorialStop(void) {
  int i;

  for (i = 0; i < 6; i++) {
    if (ai_TutorialBanks[i])
      sb_UnloadSampleBank(ai_TutorialBanks[i]);
  }
  ai_TutorialFreeRuns(ai_TutorialRuns);
  ai_TutorialRuns = 0;
  ai_Tutorial->state = 0;
  ai_Tutorial->textAt = 0;
  ai_Tutorial->stepAt = 0;
  ai_Tutorial->campaignSteps = 0;
  ai_Tutorial->voice = 0;
  ai_Tutorial->run = 0;
  ai_Tutorial->host = 0;
  ai_Tutorial->continueObj = -1;
  d2_CloseView(ai_Tutorial->text1Win);
  ai_Tutorial->text1Win = -1;
  d2_CloseView(ai_Tutorial->text2Win);
  ai_Tutorial->text2Win = -1;
  ai_Tutorial->voice = 0;
  ai_TutorialOn = 0;
  ai_TutorialRunning = 0;
}

/* dcp unit split: the declarations that moved to tutchap (copies: drop what sv_t does not use) */
struct AICHAR;
struct G9REC;
struct VFSFILE;

/* dcp unit split: the declarations that moved to svcannon (copies: drop what sv_t does not use) */
typedef struct
    CANNONSCENE { /* 0x104 bytes (0xe4 cleared), the scene struct of ai_CannonScene (the other cannon functions still address it by byte offset) */
  D3VECTOR
  pos; /* +0x00, d3_PointToWorld of the cannon object; pos.y gets the height of its bounds * 0.8 */
  float pad0c;
  D3VECTOR
  rot; /* +0x10, rot.x the pitch, rot.y the yaw (the angles are GVCANNON.camTarget at the start) */
  float pad1c;
  float zoom; /* +0x20, cleared here, moved by ai_CannonAim */
  union {
    struct {
      float
          dirX; /* +0x24, the aim direction (ai_CannonCamera): the barrel's z axis in the world (ai_CannonAxes) */
      float dirY; /* +0x28 */
      float dirZ; /* +0x2c */
    };
    D3VECTOR dir; /* +0x24, the three as one vector */
  };
  float pad30;
  D3VECTOR
  side; /* +0x34, the barrel's x axis in the world (ai_CannonAxes): the shots of a salvo are set apart along it */
  float pad40;
  D3VECTOR up; /* +0x44, the barrel's y axis in the world (ai_CannonAxes) */
  float pad50;
  float
      yawSpeed; /* +0x54, the horizontal turn speed ai_CannonAim steers (-1 .. 1) */
  float pitchSpeed; /* +0x58, the vertical one */
  float yawDelta;   /* +0x5c, the yaw step of this frame (speed * dt * 1.5) */
  float pitchDelta; /* +0x60, the pitch step (speed * dt * 0.8) */
  char pad64[4];
  unsigned last; /* +0x68, the clock of the last frame (ai_CannonScene's dt) */
  unsigned
      now; /* +0x6c, the clock of this frame (ai_CannonCamera's recoil timer) */
  unsigned
      resultClock; /* +0x70, the clock of the last shot result update (ai_CannonShotResults, every 0x15e ms) */
  int win74;       /* +0x74, closed at the end */
  int recoilStart; /* +0x78, the clock of the shot (ai_CannonCamera's recoil timer) */
  int fired; /* +0x7c, set while the shot runs: ai_CannonAim then does nothing */
  int dragX;     /* +0x80, the mouse position at the last drag step */
  int dragY;     /* +0x84 */
  int dragState; /* +0x88, 0 = no drag, 1 = dragging */
  D3OBJECT *
      obj8c[3]; /* +0x8c, 0x90, 0x94: the three barrels ai_CannonCamera turns */
  D3OBJECT *obj98; /* +0x98, the cannon object whose matrix holds the aim */
  D3OBJECT *obj9c; /* +0x9c, the wimpel object */
  int selected;    /* +0xa0, the selected object */
  int win_a4;      /* +0xa4, closed at the end */
  int scaleBar; /* +0xa8, the bar of ai_GetDefaultEffectScale (0 .. 100, ai_CannonPanel) */
  int pitchBar; /* +0xac, the bar of the pitch (ai_CannonPitchRatio, 0 .. 100) */
  int kindSlider;  /* +0xb0, the first slider (0 .. kind): GVCANNON.sliderA */
  int speedSlider; /* +0xb4, the slider whose value * 0.01 is the shot speed (ai_CannonBuildPanel) */
  int fireBtn;     /* +0xb8, ai_CannonFireCheck reads it as the fire button */
  int quitBtn;     /* +0xbc, a click on it leaves the scene */
  int win_c0;      /* +0xc0, closed at the end */
  int chargeBar; /* +0xc4, the bar of the run's charge of the selected barrel (0 .. 100) */
  int selBtn
      [3]; /* +0xc8, the controls of the three cannon objects (ai_CannonSwitchAnim 0 .. 2) */
  int picL; /* +0xd4, the two picture objects of ai_CannonBuildPanel (d2_CreatePicObj), removed at the end */
  int picR; /* +0xd8 */
  int maxSel; /* +0xdc, the highest selectable object: gv_BuildingCannon's balls (0 .. 2) */
  int kind; /* +0xe0, the cannon kind (gv_BuildingCannon, 0 .. 4): the top of kindSlider */
  D3VECTOR
  bmax; /* +0xe4, not part of the cleared 0xe4 bytes: the bounds of the cannon object (d3t_GetObjectBounds) */
  float padf0;
  D3VECTOR bmin; /* +0xf4 */
  float
      pad100; /* +0x100, bmin's fourth float: the original's frame keeps 4 bytes behind it */
} CANNONSCENE;
/* dcp unit split: the functions of svcannon the rest of sv_t uses */
void ai_CannonAim(CANNONSCENE *sc, float dt);
void ai_CannonAxes(CANNONSCENE *sc);
int ai_CannonFireCheck(CANNONSCENE *sc);
void ai_CannonShotResults(CANNONSCENE *sc);
float ai_CannonPitchRatio(CANNONSCENE *sc);
void ai_CannonSwitchAnim(struct AIBLD *rec, CANNONSCENE *sc, GVEFFECT *run,
                         int sel, int mask);
void ai_CannonExplosion(CANNONSCENE *sc, struct AIBLD *rec);
void ai_ShotTableReset(void);
struct GVEFFECT *gv_FindEffect(int id);
struct D3OBJECT;
void sv_RedrawScreen();
double _CIfmod();
#include <math.h>
struct EFFECTREC *ai_GetDefaultEffect(void);
typedef struct
    CANNONROT { /* ai_CannonCamera's rotation / position vector: three floats and a word cleared as an int */
  float x, y, z;
  int w;
} CANNONROT;
float ai_GetDefaultEffectScale();
int _ftol();
void ai_ShotTableReset();
struct SBBANK;
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out);
char ai_ShotCallbackArg
    [0x40]; /* 0x6fa020, the argument gv_SetEffectCallback stores with the shot callback ai_ShotTableStore (ai_CannonScene); never read by the code, its type is unknown; it runs to the tutorial state record at 0x6fa060 */
TUTSTATE
ai_TutorialStateRec; /* 0x6fa060, the tutorial state record ai_Tutorial points to (the tutorial code reads it through ai_Tutorial); its last read field is progressSlider at +0x6c, the 0x10 bytes to he_OptsPathArr at 0x6fa0e0 stay unowned */

/* dcp unit split: the functions of svgrave the rest of sv_t uses */
void ai_GraveDeadName(GVGRAVE *e, char *out);
/* dcp unit split: the declarations that moved to svgrave (copies: drop what sv_t does not use) */
int sprintf(char *buf, const char *fmt, ...);
void ai_LayoutProdGoodsList(int param_1, int param_2, int param_3,
                            struct AIBLD *param_4);
typedef struct GVSEANCE {
  int kind;            /* 0x00, the seance chosen: 1 .. 3, 0 none */
  int cost;            /* 0x04, its price: 4 / 6 / 8 */
  int size;            /* 0x08, the grave's size (list) */
  unsigned char index; /* 0x0c, the grave's index in that list */
  char pad0d[3];
  int graveId;   /* 0x10, the dead person's GVGRAVE.id */
  GVGRAVE grave; /* 0x14, a copy of the dead person */
} GVSEANCE;
int sb_IsInit();
float util_RandomF();
char *strupr(char *);
unsigned gm_PermissionBits(unsigned p1, struct AIBLD *b, struct AIOBJ *o,
                           struct AICHAR *c);
void dd_Unlock();
void ai_Quicksave(void);
void ai_ApplyOptions();
