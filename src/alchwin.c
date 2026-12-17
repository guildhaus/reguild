/* alchwin: the functions 0x0057bf00..0x0057e230 of the original, split from sv_t
   unit 0x0057bf00..0x0057e230, named by guess; boundaries in decl/text.dcl */
struct AHMSTEP;
struct D3SKY;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sv_t.h"
#include "alchwin.h"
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

extern TUTSTATE *const ai_Tutorial;
extern const int ai_TutorialConst5;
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
extern int ai_TutorialChapterOn[5];
extern TUTRUN *(*ai_TutorialChapterInit[5])(void);
extern char *ai_TutorialStateNames[13];
extern char *ai_TutorialBezierNames[5];
extern struct SBBANK *ai_TutorialBanks[6];
extern TUTRUN *ai_TutorialRuns;
extern int ai_TutorialOn;
extern int ai_TutorialRunning;
extern SHOTRESULT ai_ShotTable [3];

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

/* dcp unit split: the declarations of sv_t before the moved functions */
void ai_TutorialStop();
struct AICHAR;
struct G9REC;
struct VFSFILE;

/* 0x57bf00, the alchemist's candidates window of the alchemist object obj ("Locations\Domizil\Alchemistry1"):
   the walk steps in use (ahm_WalkStep 0 .. 2) are the candidates; none: the green message box (title text
   0x4039) with the text 0x404a about the own player. Else per candidate a selectable portrait (a radio group;
   the portrait picture 0x639 + one of the two picture words +0x34 / +0x38 of the name record 0x52, alternating)
   with its name (the first and last name texts 0x417a + x / 0x4193 + y), its four attribute bars (labels 0x4172
   .. 0x4175), the texts 0x403f (attr[4]), 0x4040 (its ahm_StepValue) and 0x4041 (the object name of grid id),
   100 pixels apart; the buttons 0x4042 (hire: enabled while a candidate is selected) and 0x4043 (back). Hire
   hands the selected candidate to ai_AlchemistHire and closes the window when that succeeds; back or the right
   mouse button close it. The camera follows again at the end */
void ai_AlchemistCandidates(AIBLD *obj) {
  int t;
  int i;
  int n;
  GMHEAD *rec;
  AHMSTEP *step;
  AHMSTEP *steps[3];
  int values[3];
  /* the window ids as one record (the original's frame has it in one piece, with three words this function
     never stores to: spare1 .. spare3). @original: valueY, the y of the value text 0x4040, is a field of it too
     in the exe: a field is not copied into its one use, so the original has its own temporary for it, picked
     before the text buffer's address (lea eax,[esi-0xe] / lea ecx,line; a plain `y - 0xe` swaps the two
     registers). The TL never stores to it (its value text's y is plain, below) */
  struct {
    int form;
    int spare1;
    int win2;
    int spare2;
    int win3;
    int valueY;
    int spare3;
    int group;
    int portraits[3];
  } w;
  char line[0x100];
  char msg[0x400];
  int y;
#ifndef REGUILD_TARGET_tl
  int py;
#endif
  int j;
  int hire;
  int back;
  int *pp;
  AHMSTEP **sp;

  n = 0;
  steps[0] = 0;
  steps[1] = 0;
  steps[2] = 0;
  rec = gm_NameRecord(0, 0x52);
  for (i = 0; i < 3; i++) {
    step = ahm_WalkStep(i);
    if (step->on != 0) {
      steps[n] = step;
      values[n] = ahm_StepValue(step);
      n++;
    }
  }
  if (n == 0) {
    txt_Format(msg, TXT_MN_ALCHIMISTENVERTRAG_NOT_POSSIBLE,
               ai_PlayerSlotsArr[ai_OwnPlayer].name);
    sv_MessageBoxGreen(
        (intptr_t)txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT],
        (intptr_t)msg, 0);
    sv_CameraFollow();
    return;
  }
  w.form = d2_OpenForm(0, 0, "Locations\\Domizil\\Alchemistry1");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(w.form);
  d2_SetForm(w.form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(w.form, 1);
  d2_SetForm(w.form, 2);
  w.win2 = d2_LastWindow;
  d2_SetForm(w.form, 3);
  w.win3 = d2_LastWindow;
  d2_SetForm(w.form, 1);
  io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT);
  d2_SetForm(w.form, 2);
  w.group = d2_CreateRadioGroup(0);
#ifdef REGUILD_TARGET_tl
  /* The TL's rows: the same positions as the exe's, but every y but the third attribute row's is written from
     the row index (i * 0x64 + k), not from y; y = i * 0x64 + 0x31 is read only by that row's label and bar.
     Evidence (tl:0x56a570): the image's strength-reduced base is y itself (esi = 0x31 at tl:0x56a6b8, every
     coordinate an lea from it). Written from y (the exe's form), each y + c is a member of y's family made AFTER
     y and compared before it, so their uses outnumber y's and another member becomes the base (c2base: ten
     members, y last with 3 uses against the leader's 13); written from i, y is compared second (after i * 0x64 +
     0x30, 2 uses), takes over with its 3 and keeps the lead. The picture ys are not py / py + 2 (the image computes both from esi, lea
     ecx, [esi - 0x19] / lea edx, [esi - 0x17], tl:0x56a6c8 / 0x56a6f2), and the value text's y is no record
     field (the image computes it into ecx after the buffer's address, tl:0x56a9f4, the plain form's order). Which
     of the equivalent spellings the original had is ours: i * 0x64 + k, (i * 0x64 + 0x31) - c and a row-top
     local top + k compile alike; the name row (i * 0x64 + 1) may also be y - 0x30 */
  for (i = 0, pp = w.portraits, sp = steps; i < n; i++, pp++, sp++) {
    y = i * 0x64 + 0x31;
    *pp = d2_WinOpenPic(5, i * 0x64 + 0x18, 0x6c7, w.win2);
    *pp = d2_WinOpenPic(7, i * 0x64 + 0x1a, rec->heads[i % 2] + 0x639, w.win2);
    d2_Objs_ptr[*pp].interactive = 1;
    d2_RadioAdd(w.group, *pp);
    step = *sp;
    txt_Format(line, (intptr_t)"%s %s", txt_Ptrs[TXT_AHM_VN_BEGIN + step->x],
               txt_Ptrs[TXT_AHM_NN_BEGIN + step->y]);
    t = d2_CreateWinText(0, i * 0x64 + 1, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w;
    d2_Objs_ptr[t].centred = 1;
    d2_SetObjFont(t, 0x54);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
    t = d2_CreateWinText(0x50, i * 0x64 + 0x17, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, i * 0x64 + 0x17, step->grid.plr.attr[0], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
    t = d2_CreateWinText(0x50, i * 0x64 + 0x24, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, i * 0x64 + 0x24, step->grid.plr.attr[1], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
    t = d2_CreateWinText(0x50, y, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, y, step->grid.plr.attr[2], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
    t = d2_CreateWinText(0x50, i * 0x64 + 0x3e, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, i * 0x64 + 0x3e, step->grid.plr.attr[3], 0x4df);
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, step->grid.plr.attr[4]);
    t = d2_CreateWinText(0xfa, i * 0x64 + 0x16, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1, ahm_StepValue(step));
    t = d2_CreateWinText(0xfa, i * 0x64 + 0x23, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 2,
               step->grid.plr.id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    t = d2_CreateWinText(0xfa, i * 0x64 + 0x30, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
  }
#else
  for (i = 0, pp = w.portraits, sp = steps; i < n; i++, pp++, sp++) {
    y = i * 0x64 + 0x31;
    py = y - 0x19;
    *pp = d2_WinOpenPic(5, py, 0x6c7, w.win2);
    *pp = d2_WinOpenPic(7, py + 2, rec->heads[i % 2] + 0x639, w.win2);
    d2_Objs_ptr[*pp].interactive = 1;
    d2_RadioAdd(w.group, *pp);
    step = *sp;
    txt_Format(line, (intptr_t)"%s %s", txt_Ptrs[TXT_AHM_VN_BEGIN + step->x],
               txt_Ptrs[TXT_AHM_NN_BEGIN + step->y]);
    t = d2_CreateWinText(0, y - 0x30, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w;
    d2_Objs_ptr[t].centred = 1;
    d2_SetObjFont(t, 0x54);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
    t = d2_CreateWinText(0x50, y - 0x1a, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, y - 0x1a, step->grid.plr.attr[0], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
    t = d2_CreateWinText(0x50, y - 0xd, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, y - 0xd, step->grid.plr.attr[1], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
    t = d2_CreateWinText(0x50, y, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, y, step->grid.plr.attr[2], 0x4df);
    txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
    t = d2_CreateWinText(0x50, y + 0xd, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0x50;
    d2_SetObjFont(t, 0x54);
    sv_ValueBar(0x8c, y + 0xd, step->grid.plr.attr[3], 0x4df);
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, step->grid.plr.attr[4]);
    t = d2_CreateWinText(0xfa, y - 0x1b, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1, ahm_StepValue(step));
    w.valueY = y - 0xe;
    t = d2_CreateWinText(0xfa, w.valueY, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
    txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 2,
               step->grid.plr.id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    t = d2_CreateWinText(0xfa, y - 1, line, w.win2);
    d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w - 0xfa;
  }
#endif
  {
    int buttons[2];
    d2_SetForm(w.form, 3);
    sv_ButtonRow(w.win3, 0, buttons, 2,
                 txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_EMPLOY],
                 txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_EMPLOY + 1]);
    hire = buttons[0];
    back = buttons[1];
  }
  d2_ClickId = -1;
  do {
    d2_SetObjEnabled(hire, d2_arRadios[w.group].sel != -1 && i != 0 ? 1 : 0);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == hire) {
        for (j = 0; j < 3; j++)
          if (d2_arRadios[w.group].sel == j &&
              ai_AlchemistHire(obj, steps[j], values[j]))
            sv_PopRequest = 1;
      } else if (d2_PointerObj == back) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_AlchemistCandidates, 0x677c7));
  d2_RadioClear(w.group);
  d2_CloseView(w.form);
  sv_CameraFollow();
}

/* 0x57c560, hires the alchemist candidate step for the alchemist object obj at the price value: 0 when the
   player cannot pay it (sv_CheckGoodAmount), when the object already has an owner (the message text 0x4048)
   or when the confirmation (text 0x4044 with the candidate's first and last name) is declined. Else the
   creation is posted (ahm_SendCreateAlchemist) and its slot awaited (the frame pump while cm_GetSlotState
   is 0); a slot that did not end in state 1 answers 0. On success the step is cleared, the price moved from
   the player (cm_SendMoveGoods) and 1 answered */
int ai_AlchemistHire(AIBLD *obj, AHMSTEP *step, int value) {
  char text[0x200];
  AICHAR *owner;
  int slot;

  owner = ahm_OwnerChar(obj);
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], value, ai_OwnPlayer)) {
    if (owner) {
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_MISC], 0x100);
    } else {
      txt_Format(text, TXT_MN_ALCHIMISTENVERTRAG_EINSTELLEN,
                 txt_Ptrs[TXT_AHM_VN_BEGIN + step->x],
                 txt_Ptrs[TXT_AHM_NN_BEGIN + step->y]);
      if (sv_MessageBox((intptr_t)text, 1)) {
        slot = ahm_SendCreateAlchemist(obj, step);
        while (slot != -1 && !cm_GetSlotState(slot))
          sv_RunFrame(0, 0x20007);
        if (cm_GetSlotState(slot) == 1) {
          ahm_ClearStep(step);
          cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                           value);
          return 1;
        }
      }
    }
  }
  return 0;
}

/* 0x57c690, the alchemist's research window of the alchemist object obj ("Locations\Domizil\Alchemistry2"):
   without an owning character only the text 0x4051 (0x182); else the places of the record at +0x65 as
   selectable pictures (ai_ResearchSlots; rebuilt, keeping the selection, when the research state changed or
   0x32 ms passed), a progress slider and a text for the running research (ahm_ResearchState 1: text 0x404b,
   2: 0x404c with the recipe's name, 3: 0x404d with the share's name), and two buttons (texts 0x4053, 0x4054).
   The second (0x4054) is enabled while a place is selected and no research runs; it hands the selected place to
   ai_AlchemistSendRecipeResearch when ahm_RandomRecipe gives the owner a recipe, else the message 0x41b0. The first (0x4053) is enabled
   while no research runs and calls ai_AlchemistSendResearchStart. The right mouse button closes the window; the camera follows
   again at the end. x / y are each place loop's own (ours, from the TL's frame): with them at function scope the
   TL's build gives the frame 0x260 against the TL image's 0x25c (the TL's spill of slot->id for &ai_Goods[..] gets a
   slot of its own instead of sharing x + 0x3c's), and the code is otherwise the same; the exe's code is byte
   either way */
void ai_AlchemistResearchWindow(AIBLD *obj) {
  char msg[0x100];
  char line[0x100];
  struct
  { /* the window's ids, one record in the original's frame (as ai_AlchemistWindow's w) */
    int form;
    int win2;    /* section 2's window */
    int other;   /* the button with the text 0x4053 (row[0]) */
    int start;   /* the button with the text 0x4054 (row[1]) */
    int group;   /* the radio group of the place pictures */
    int pics[6]; /* the place pictures */
  } w;
  AHMREC *rec;
  AICHAR *owner;
  int *pic;
  AHMSLOT *slot;
  int n;
  int k;
  int pid;
  int t;
  int u; /* the first place loop's texts (the rebuild loop uses t) */

  int state;
  int lastState;
  unsigned lastClock;
  int sel;
  int a;
  float f;
  int slider;
  int j;

  owner = ahm_OwnerChar(obj);
  rec = obj->ahm;
  lastState = ahm_ResearchState(obj, &a, &f, 0);
  lastClock = d3_Time;
  d2_ClickId = -1;
  w.form = d2_OpenForm(0, 0, "Locations\\Domizil\\Alchemistry2");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(w.form);
  d2_SetForm(w.form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(w.form, 2);
  w.win2 = d2_LastWindow;
  d2_SetForm(w.form, 1);
  io_PrintText(TXT_MN_REZEPTBUCH_UEBERSCHRIFT);
  if (owner == 0) {
    d2_SetForm(w.form, 2);
    io_PrintText(TXT_MN_REZEPTBUCH_KEINE_REZEPTE + 1, TXT_BERUFE_MAENNLICH + 82);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_AlchemistResearchWindow, 0x677c7));
    d2_CloseView(w.form);
    return;
  }
  {
    int row[2];
    d2_SetForm(w.form, 3);
    sv_ButtonRow(d2_LastWindow, 0, row, 2, txt_Ptrs[TXT_MN_REZEPTBUCH_CMD],
                 txt_Ptrs[TXT_MN_REZEPTBUCH_CMD + 1]);
    w.other = row[0];
    w.start = row[1];
    d2_SetForm(w.form, 2);
    io_PrintText((intptr_t)"$C");
  }
  w.group = d2_CreateRadioGroup(0);
  n = 0;
  slot = rec->slots;
  pic = w.pics;
  for (k = 0; k < 6; k++, slot++) {
    int x;
    int y;
    if (slot->id == 0)
      continue;
    x = (n & 1) * 240 + 10;
    y = n / 2 * 80 + 10;
    pid = d2_WinOpenPic(x, y, slot->id + 0xdf, w.win2);
    *pic = pid;
    d2_Objs_ptr[pid].interactive = 1;
    d2_Objs_ptr[pid].user = &ai_Goods[slot->id];
    d2_RadioAdd(w.group, pid);
    txt_Format(msg, (intptr_t)"%s", slot->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    u = d2_CreateWinText(x + 0x3c, y + 5, msg, w.win2);
    d2_Objs_ptr[u].w = d2_WinsTbl[w.win2].w / 2 - 10;
    d2_SetObjFont(u, 0x54);
    sv_ValueBar(x + 0x3c, y + 0x19, (int)(slot->v * 252.0f), 0x4df);
    n++;
    pic++;
  }
  do {
    state = ahm_ResearchState(obj, &a, &f, 0);
    d2_SetForm(w.form, 4);
    io_PrintText((intptr_t)"$C");
    if (state != 0) {
      slider = d2_WinOpenSlider((d2_LastWindowPtr->w - 300) / 2, 0x12, 300, 0,
                                100, 0x75, 0x42, d2_LastWindow);
      if (state == 1)
        txt_Format(msg, TXT_AHM_STATUS);
      else if (state == 2)
        txt_Format(msg, TXT_AHM_STATUS + 1, a * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      else if (state == 3)
        txt_Format(msg, TXT_AHM_STATUS + 2, a + TXT_AHM_ATTRIBNAME);
      t = d2_CreateWinText(0, 0, msg, d2_LastWindow);
      d2_Objs_ptr[t].w = d2_LastWindowPtr->w;
      d2_Objs_ptr[t].centred = 1;
      d2_SetObjFont(t, 0x54);
      d2_SetObjValue(slider, 0, 100, (int)(f * 100.0f));
    }
    d2_SetObjEnabled(
        w.start, d2_arRadios[w.group].sel != -1 && n != 0 && state == 0 ? 1 : 0);
    d2_SetObjEnabled(w.other, state == 0);
    if (state != lastState || d3_Time > lastClock + 0x32) {
      sel = d2_arRadios[w.group].sel;
      lastClock = d3_Time;
      lastState = state;
      d2_RadioClear(w.group);
      d2_SetForm(w.form, 2);
      io_PrintText((intptr_t)"$C");
      w.group = d2_CreateRadioGroup(0);
      n = 0;
      slot = rec->slots;
      pic = w.pics;
      for (k = 0; k < 6; k++, slot++) {
        int x;
        int y;
        if (slot->id == 0)
          continue;
        x = (n & 1) * 240 + 10;
        y = n / 2 * 80 + 10;
        pid = d2_WinOpenPic(x, y, slot->id + 0xdf, w.win2);
        *pic = pid;
        d2_Objs_ptr[pid].interactive = 1;
        d2_Objs_ptr[pid].user = &ai_Goods[slot->id];
        d2_RadioAdd(w.group, pid);
        txt_Format(line, (intptr_t)"%s",
                   slot->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
        t = d2_CreateWinText(x + 0x3c, y + 5, line, w.win2);
        d2_Objs_ptr[t].w = d2_WinsTbl[w.win2].w / 2 - 10;
        d2_SetObjFont(t, 0x54);
        sv_ValueBar(x + 0x3c, y + 0x19, (int)(slot->v * 252.0f), 0x4df);
        n++;
        pic++;
      }
      d2_arRadios[w.group].sel = sel;
      d2_MenuNavigate(w.group);
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == w.start) {
        for (j = 0; j < 6; j++) {
          if (d2_arRadios[w.group].sel == j) {
            if (ahm_RandomRecipe(owner))
              ai_AlchemistSendRecipeResearch(obj, rec, j);
            else
              sv_MessageBox((intptr_t)txt_Ptrs[TXT_AHM_REZEPTE_VOLL], 0);
          }
        }
      } else if (d2_PointerObj == w.other) {
        ai_AlchemistSendResearchStart(obj, rec);
      }
    }
  } while (sv_RunFrame(ai_AlchemistResearchWindow, 0x677c7));
  d2_RadioClear(w.group);
  d2_CloseView(w.form);
  sv_CameraFollow();
}
/* 0x57cde0, starts the research of the place slot of the alchemist object obj (record rec) with the message 0x96
   (cm_SendLongMessage; from the building, to the owner character's netId, the game clock, flags 1, arg[0] the
   record's id, arg[1] the place's id, arg[4] a random duration 1000 .. 66535); 0 when a research already runs
   (ahm_ResearchState), else 1 */
int ai_AlchemistSendRecipeResearch(AIBLD *obj, AHMREC *rec, int slot) {
  AIMSG msg;
  int a;
  float f;

  if (ahm_ResearchState(obj, &a, &f, 0) != 0)
    return 0;
  memset(&msg, 0, sizeof(msg));
  msg.type = HE_ALCHIMIST_REZEPT_VERBESSERN;
  msg.flags = 1;
  msg.to = ai_Chars[obj->owner].netId;
  msg.fromId = obj->id;
  msg.time = ai_Time_rec;
  msg.arg[1] = rec->slots[slot].id;
  msg.arg[0] = rec->id;
  msg.arg[4] = util_Random(0x5a0) + 1000;
  cm_SendLongMessage(&msg);
  return 1;
}
/* 0x57ced0, starts the alchemist object obj's own research (record rec) with the message 0x95 (cm_SendLongMessage;
   the 0x57cde0 shape without a place: arg[0] and arg[3] the record's id, no random duration); 0 when a research
   already runs (ahm_ResearchState), else 1 */
int ai_AlchemistSendResearchStart(AIBLD *obj, AHMREC *rec) {
  AIMSG msg;
  int a;
  float f;

  if (ahm_ResearchState(obj, &a, &f, 0) != 0)
    return 0;
  memset(&msg, 0, sizeof(msg));
  msg.type = HE_ALCHIMIST_NEUES_REZEPT;
  msg.flags = 1;
  msg.to = ai_Chars[obj->owner].netId;
  msg.fromId = obj->id;
  msg.time = ai_Time_rec;
  msg.arg[0] = rec->id;
  msg.arg[3] = rec->id;
  cm_SendLongMessage(&msg);
  return 1;
}

/* 0x57cf90, the alchemist's window of the alchemist object obj ("Locations\Domizil\Alchemistry3"): without an
   owning character only the text 0x4051 (0x182); else the character panel (ai_AlchemistPanel; rebuilt when the
   research state changed or 0x32 ms passed, the character still existing: gone, the window closes), the
   research slider and text as in ai_AlchemistResearchWindow, and the buttons: a click on one of the four share
   bars opens the skill window ai_AlchemistTrainShareWindow (obj, record, the bar), the extra button ai_AlchemistFundWindow and the button
   with the text 0x4049 ai_AlchemistRescheduleWindow (whose answer closes the window); the form is disabled meanwhile. The right
   mouse button closes the window; the camera follows again at the end */
/* Byte (tl) since round 20 with the TL form below (idwalk locals + OURS-IDSHIFT tail). Before: 2 bytes, the base / index order of the research text's two d2_Objs_ptr[t] stores (tl:0x56bc69,
   [ecx + eax] / [edx + eax] where ours has [eax + ecx] / [eax + edx]): its loop temp (c2ids: temp#3c2, key 1f080)
   sorts after d2_Objs_ptr. Longer disabled traces (1..39 lines) move it only together with the rebuilt panel's and
   the first panel's stores (from 22 lines the rebuilt panel's flips, from 33 the first panel's); t block-scoped
   changes nothing. Round 12 (c2ids --vn): the three index products are VN 0x39a (u), 0x3c2 (t), 0x3ce (r) against
   d2_Objs_ptr's symbol id G (0x38 here): the image needs (t & 0x3ff) < G / 2 <= (u & 0x3ff), (r & 0x3ff), i.e. t in
   [0x400 + G/2 - 12, 0x400 + G/2) with G <= 0x3f. C1 blocks move all three by 32 (t = 0x402 or 0x422 only) and the
   trace's literals move G (a 17 x 4 grid of literal and operator lines: no hit; past 0x3f G jumps to 0xc1..0x101,
   which puts u on the wrong side), so a code-neutral VN shift of +0x11..0x1c before t (with +2 blocks) or
   -4..-0xf (with +3 blocks) is needed; 15 spellings of the panel and state code left the VN count unchanged
   (a switch for the state chain changes it, and the code). */
#ifdef REGUILD_TARGET_tl /* the TL's original differs from the exe's here (exetldiff: b 143, the frame 4 bytes larger,
   tl:0x56b5ec); the TL form below is byte, the exe's copy goes to 3 with it */
void ai_AlchemistWindow(AIBLD *obj) {
  int n;
  int k;
  int v;
  char msg[0x100];
  char line[0x100];
  struct
  { /* the window's nine object ids, all -1 at the start (one record in the original's frame) */
    int form;
    int win2;    /* section 2's window */
    int slider;  /* the panel's value slider */
    int back;    /* the button with the text 0x4049 */
    int extra;   /* the fund button */
    int bars[4]; /* the four share bars */
  } w;
  AHMREC *rec;
  AICHAR *owner;
  int state;
  int lastState;
  unsigned lastClock;
  int a;
  float f;
  int t; /* the research text */
  int u; /* the first character panel's texts */
  int j;
  int r; /* the rebuilt panel's texts: its own slot (tl:0x56bdb7 stores it at esp+0x3c, the research text at esp+0x14) */

  int *pb;

  owner = ahm_OwnerChar(obj);
  rec = obj->ahm;
  lastState = ahm_ResearchState(obj, &a, &f, 0);
  lastClock = d3_Time;
  /* @original a disabled trace of the record and the research state. Its text is ours, not recovered: the
     original function holds statements that leave no code. Their IL is counted in C2's symbol ids (C1's
     expression temporaries and one id per string literal or global met before d2_Objs_ptr), and those ids order
     the base and index of the first panel's d2_Objs_ptr[u] stores (the rule in notes/vc6-matching.md, "Operand
     order of commutative ops"). Without about this much disabled text the stores compile to [u*0x5c +
     d2_Objs_ptr]; the original has [d2_Objs_ptr + u*0x5c] there and the loop's panel keeps [t*0x5c + d2_Objs_ptr]. */
  /* OURS-IDSHIFT (round 20): a disabled block, ours, not the original's text; it leaves no code. Together with
     the locals n, k and v above (ours, code-neutral copies of w.win2, found by tools/search/idwalk.py) it moves
     the research text's loop temp (c2ids temp#3c2) below d2_Objs_ptr's symbol id, so the two d2_Objs_ptr[t] stores
     take the image's [ecx + eax] / [edx + eax] (tl:0x56bc69). The tail alone (1..40 lines) gives 6..8, the
     locals alone 2. */
  if (0) {
    io_PrintText((intptr_t)"alchemist %d", rec->id);
    io_PrintText((intptr_t)"owner %d", owner != 0 ? owner->id : -1);
    io_PrintText((intptr_t)"value %d", (int)(rec->value * 100.0f));
    for (j = 0; j < 4; j++)
      io_PrintText((intptr_t)"share %d: %d", j, rec->share[j]);
    io_PrintText((intptr_t)"state %d", lastState);
    io_PrintText((intptr_t)"recipe %d", a);
    io_PrintText((intptr_t)"progress %d", (int)(f * 100.0f));
    io_PrintText((intptr_t)"clock %u", lastClock);
    io_PrintText((intptr_t)"form %d", w.form);
    io_PrintText((intptr_t)"pointer %d", d2_PointerObj);
    io_PrintText((intptr_t)"%s",
                 txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT]);
  }
  d2_ClickId = -1;
  memset(&w, 0xff, sizeof(w));
  w.form = d2_OpenForm(0, 0, "Locations\\Domizil\\Alchemistry3");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(w.form);
  d2_SetForm(w.form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(w.form, 2);
  w.win2 = d2_LastWindow;
  d2_SetForm(w.form, 1);
  io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT);
  if (owner == 0) {
    d2_SetForm(w.form, 2);
    io_PrintText(TXT_MN_REZEPTBUCH_KEINE_REZEPTE + 1, TXT_BERUFE_MAENNLICH + 82);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_AlchemistResearchWindow, 0x677c7));
    d2_CloseView(w.form);
    return;
  }
  d2_SetForm(w.form, 2);
  d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x18, 0x1e, 0x6c7, w.win2);
  d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x16, 0x20, owner->picture, w.win2);
  w.slider = d2_WinOpenSlider((d2_LastWindowPtr->w - 0x32) / 2, 0x55, 0x32, 0,
                              100, 0x75, 0x42, d2_LastWindow);
  d2_SetObjValue(w.slider, 0, 100, (int)(rec->value * 100.0f));
  txt_Format(line, (intptr_t)"%s %s", owner->first, owner->family);
  u = d2_CreateWinText(0, 0, line, w.win2);
  n = w.win2;
  d2_Objs_ptr[u].w = d2_WinsTbl[n].w;
  d2_Objs_ptr[u].centred = 1;
  d2_SetObjFont(u, 0x53);
  txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, owner->age);
  u = d2_CreateWinText(0x12c, 0x64, line, n);
  d2_SetObjFont(u, 0x53);
  d2_Objs_ptr[u].centred = 1;
  d2_Objs_ptr[u].w = 0xc8;
  txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1, ahm_ObjectValue(obj));
  u = d2_CreateWinText(0x12c, 0x82, line, n);
  d2_SetObjFont(u, 0x53);
  d2_Objs_ptr[u].centred = 1;
  d2_Objs_ptr[u].w = 0xc8;
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
  v = w.win2;
  w.extra = d2_WinCreateSlider(0x14a, 0xbe, 0xc5,
                               txt_Ptrs[TXT_DOMIZIL_PRAEMIE_ZAHLEN], v);
  d2_SetObjWidth(w.extra, d2_WinsTbl[v].w / 3 - 0x14);
  d2_SetObjFont(w.extra, 0x54);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
  w.bars[0] = d2_WinCreateSlider(10, 0x64, 0xc5, line, w.win2);
  d2_SetObjWidth(w.bars[0], d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.bars[0], 0x54);
  k = w.win2;
  sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0x68, rec->share[0], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
  w.bars[1] = d2_WinCreateSlider(10, 0x82, 0xc5, line, k);
  d2_SetObjWidth(w.bars[1], d2_WinsTbl[k].w / 3 - 0x14);
  d2_SetObjFont(w.bars[1], 0x54);
  sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0x86, rec->share[1], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
  w.bars[2] = d2_WinCreateSlider(10, 0xa0, 0xc5, line, k);
  d2_SetObjWidth(w.bars[2], d2_WinsTbl[k].w / 3 - 0x14);
  d2_SetObjFont(w.bars[2], 0x54);
  sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0xa4, rec->share[2], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
  w.bars[3] = d2_WinCreateSlider(10, 0xbe, 0xc5, line, k);
  d2_SetObjWidth(w.bars[3], d2_WinsTbl[k].w / 3 - 0x14);
  d2_SetObjFont(w.bars[3], 0x54);
  sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0xc2, rec->share[3], 0x4df);
  d2_SetForm(w.form, 3);
  w.back =
      d2_GetWinObj(w.form, 3, io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_CMD_FIRE));
  do {
    state = ahm_ResearchState(obj, &a, &f, 0);
    d2_SetForm(w.form, 4);
    io_PrintText((intptr_t)"$C");
    if (state != 0) {
      int prog;

      prog = d2_WinOpenSlider((d2_LastWindowPtr->w - 300) / 2, 0x12, 300, 0,
                              100, 0x75, 0x42, d2_LastWindow);
      if (state == 1)
        txt_Format(msg, TXT_AHM_STATUS);
      else if (state == 2)
        txt_Format(msg, TXT_AHM_STATUS + 1, a * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      else if (state == 3)
        txt_Format(msg, TXT_AHM_STATUS + 2, a + TXT_AHM_ATTRIBNAME);
      t = d2_CreateWinText(0, 0, msg, d2_LastWindow);
      d2_Objs_ptr[t].w = d2_LastWindowPtr->w;
      d2_Objs_ptr[t].centred = 1;
      d2_SetObjFont(t, 0x54);
      d2_SetObjValue(prog, 0, 100, (int)(f * 100.0f));
    }
    if (state != lastState || d3_Time > lastClock + 0x32) {
      owner = ahm_OwnerChar(obj);
      if (owner == 0) {
        sv_PopRequest = 1;
        sv_RunFrame(ai_AlchemistWindow, 0x20007);
        d2_CloseView(w.form);
        return;
      }
      d2_SetForm(w.form, 2);
      io_PrintText((intptr_t)"$C");
      d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x18, 0x1e, 0x6c7, k);
      d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x16, 0x20, owner->picture,
                    k);
      w.slider = d2_WinOpenSlider((d2_LastWindowPtr->w - 0x32) / 2, 0x55, 0x32,
                                  0, 100, 0x75, 0x42, d2_LastWindow);
      d2_SetObjValue(w.slider, 0, 100, (int)(rec->value * 100.0f));
      txt_Format(line, (intptr_t)"%s %s", owner->first, owner->family);
      r = d2_CreateWinText(0, 0, line, k);
      d2_Objs_ptr[r].w = d2_WinsTbl[k].w;
      d2_Objs_ptr[r].centred = 1;
      d2_SetObjFont(r, 0x53);
      txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, owner->age);
      r = d2_CreateWinText(0x12c, 0x64, line, k);
      d2_SetObjFont(r, 0x53);
      d2_Objs_ptr[r].centred = 1;
      d2_Objs_ptr[r].w = 0xc8;
      txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1,
                 ahm_ObjectValue(obj));
      r = d2_CreateWinText(0x12c, 0x82, line, k);
      d2_SetObjFont(r, 0x53);
      d2_Objs_ptr[r].centred = 1;
      d2_Objs_ptr[r].w = 0xc8;
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
      w.extra = d2_WinCreateSlider(
          0x14a, 0xbe, 0xc5, txt_Ptrs[TXT_DOMIZIL_PRAEMIE_ZAHLEN], k);
      d2_SetObjWidth(w.extra, d2_WinsTbl[k].w / 3 - 0x14);
      d2_SetObjFont(w.extra, 0x54);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
      w.bars[0] = d2_WinCreateSlider(10, 0x64, 0xc5, line, k);
      d2_SetObjWidth(w.bars[0], d2_WinsTbl[k].w / 3 - 0x14);
      d2_SetObjFont(w.bars[0], 0x54);
      sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0x68, rec->share[0], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
      w.bars[1] = d2_WinCreateSlider(10, 0x82, 0xc5, line, k);
      d2_SetObjWidth(w.bars[1], d2_WinsTbl[k].w / 3 - 0x14);
      d2_SetObjFont(w.bars[1], 0x54);
      sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0x86, rec->share[1], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
      w.bars[2] = d2_WinCreateSlider(10, 0xa0, 0xc5, line, k);
      d2_SetObjWidth(w.bars[2], d2_WinsTbl[k].w / 3 - 0x14);
      d2_SetObjFont(w.bars[2], 0x54);
      sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0xa4, rec->share[2], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
      w.bars[3] = d2_WinCreateSlider(10, 0xbe, 0xc5, line, k);
      d2_SetObjWidth(w.bars[3], d2_WinsTbl[k].w / 3 - 0x14);
      d2_SetObjFont(w.bars[3], 0x54);
      sv_ValueBar(d2_WinsTbl[k].w / 3 + 10, 0xc2, rec->share[3], 0x4df);
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      for (j = 0, pb = w.bars; j < 4; j++, pb++) {
        if (*pb == d2_PointerObj) {
          d2_SetViewEnabled(w.form, 0);
          ai_AlchemistTrainShareWindow(obj, rec, j);
          d2_SetViewEnabled(w.form, 1);
          d2_PointerObj = -1;
        }
      }
      if (d2_PointerObj == w.extra) {
        d2_SetViewEnabled(w.form, 0);
        ai_AlchemistFundWindow(obj, rec);
        d2_SetViewEnabled(w.form, 1);
      } else if (d2_PointerObj == w.back) {
        d2_SetViewEnabled(w.form, 0);
        if (ai_AlchemistRescheduleWindow(obj, rec))
          sv_PopRequest = 1;
        d2_SetViewEnabled(w.form, 1);
      }
    }
  } while (sv_RunFrame(ai_AlchemistWindow, 0x677c7));
  d2_CloseView(w.form);
  sv_CameraFollow();
  /* OURS-IDSHIFT (round 20): a disabled block, ours, not the original's text; it leaves no code. Together with
     the locals n, k and v above (ours, code-neutral copies of w.win2, found by tools/search/idwalk.py) it moves
     the research text's loop temp (c2ids temp#3c2) below d2_Objs_ptr's symbol id, so the two d2_Objs_ptr[t] stores
     take the image's [ecx + eax] / [edx + eax] (tl:0x56bc69). The tail alone (1..40 lines) gives 6..8, the
     locals alone 2. */
  if (0) {
    strcpy(msg, line);
    strcpy(msg, line);
    strcpy(msg, line);
    strcpy(msg, line);
    strcpy(msg, line);
  }
}
#else
void ai_AlchemistWindow(AIBLD *obj) {
  char msg[0x100];
  char line[0x100];
  struct
  { /* the window's nine object ids, all -1 at the start (one record in the original's frame) */
    int form;
    int win2;    /* section 2's window */
    int slider;  /* the panel's value slider */
    int back;    /* the button with the text 0x4049 */
    int extra;   /* the fund button */
    int bars[4]; /* the four share bars */
  } w;
  AHMREC *rec;
  AICHAR *owner;
  int state;
  int lastState;
  unsigned lastClock;
  int a;
  float f;
  int t; /* the research text */
  int u; /* the first character panel's texts */
  int j;
  int r; /* the rebuilt panel's texts: its own slot (tl:0x56bdb7 stores it at esp+0x3c, the research text at esp+0x14) */

  int *pb;

  owner = ahm_OwnerChar(obj);
  rec = obj->ahm;
  lastState = ahm_ResearchState(obj, &a, &f, 0);
  lastClock = d3_Time;
  /* @original a disabled trace of the record and the research state. Its text is ours, not recovered: the
     original function holds statements that leave no code. Their IL is counted in C2's symbol ids (C1's
     expression temporaries and one id per string literal or global met before d2_Objs_ptr), and those ids order
     the base and index of the first panel's d2_Objs_ptr[u] stores (the rule in notes/vc6-matching.md, "Operand
     order of commutative ops"). Without about this much disabled text the stores compile to [u*0x5c +
     d2_Objs_ptr]; the original has [d2_Objs_ptr + u*0x5c] there and the loop's panel keeps [t*0x5c + d2_Objs_ptr]. */
  if (0) {
    io_PrintText((intptr_t)"alchemist %d", rec->id);
    io_PrintText((intptr_t)"owner %d", owner != 0 ? owner->id : -1);
    io_PrintText((intptr_t)"value %d", (int)(rec->value * 100.0f));
    for (j = 0; j < 4; j++)
      io_PrintText((intptr_t)"share %d: %d", j, rec->share[j]);
    io_PrintText((intptr_t)"state %d", lastState);
    io_PrintText((intptr_t)"recipe %d", a);
    io_PrintText((intptr_t)"progress %d", (int)(f * 100.0f));
    io_PrintText((intptr_t)"clock %u", lastClock);
    io_PrintText((intptr_t)"form %d", w.form);
    io_PrintText((intptr_t)"pointer %d", d2_PointerObj);
    io_PrintText((intptr_t)"%s",
                 txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT]);
  }
  d2_ClickId = -1;
  memset(&w, 0xff, sizeof(w));
  w.form = d2_OpenForm(0, 0, "Locations\\Domizil\\Alchemistry3");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(w.form);
  d2_SetForm(w.form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(w.form, 2);
  w.win2 = d2_LastWindow;
  d2_SetForm(w.form, 1);
  io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_UEBERSCHRIFT);
  if (owner == 0) {
    d2_SetForm(w.form, 2);
    io_PrintText(TXT_MN_REZEPTBUCH_KEINE_REZEPTE + 1, TXT_BERUFE_MAENNLICH + 82);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_AlchemistResearchWindow, 0x677c7));
    d2_CloseView(w.form);
    return;
  }
  d2_SetForm(w.form, 2);
  d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x18, 0x1e, 0x6c7, w.win2);
  d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x16, 0x20, owner->picture, w.win2);
  w.slider = d2_WinOpenSlider((d2_LastWindowPtr->w - 0x32) / 2, 0x55, 0x32, 0,
                              100, 0x75, 0x42, d2_LastWindow);
  d2_SetObjValue(w.slider, 0, 100, (int)(rec->value * 100.0f));
  txt_Format(line, (intptr_t)"%s %s", owner->first, owner->family);
  u = d2_CreateWinText(0, 0, line, w.win2);
  d2_Objs_ptr[u].w = d2_WinsTbl[w.win2].w;
  d2_Objs_ptr[u].centred = 1;
  d2_SetObjFont(u, 0x53);
  txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, owner->age);
  u = d2_CreateWinText(0x12c, 0x64, line, w.win2);
  d2_SetObjFont(u, 0x53);
  d2_Objs_ptr[u].centred = 1;
  d2_Objs_ptr[u].w = 0xc8;
  txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1, ahm_ObjectValue(obj));
  u = d2_CreateWinText(0x12c, 0x82, line, w.win2);
  d2_SetObjFont(u, 0x53);
  d2_Objs_ptr[u].centred = 1;
  d2_Objs_ptr[u].w = 0xc8;
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
  w.extra = d2_WinCreateSlider(0x14a, 0xbe, 0xc5,
                               txt_Ptrs[TXT_DOMIZIL_PRAEMIE_ZAHLEN], w.win2);
  d2_SetObjWidth(w.extra, d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.extra, 0x54);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
  w.bars[0] = d2_WinCreateSlider(10, 0x64, 0xc5, line, w.win2);
  d2_SetObjWidth(w.bars[0], d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.bars[0], 0x54);
  sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0x68, rec->share[0], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
  w.bars[1] = d2_WinCreateSlider(10, 0x82, 0xc5, line, w.win2);
  d2_SetObjWidth(w.bars[1], d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.bars[1], 0x54);
  sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0x86, rec->share[1], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
  w.bars[2] = d2_WinCreateSlider(10, 0xa0, 0xc5, line, w.win2);
  d2_SetObjWidth(w.bars[2], d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.bars[2], 0x54);
  sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0xa4, rec->share[2], 0x4df);
  txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
  w.bars[3] = d2_WinCreateSlider(10, 0xbe, 0xc5, line, w.win2);
  d2_SetObjWidth(w.bars[3], d2_WinsTbl[w.win2].w / 3 - 0x14);
  d2_SetObjFont(w.bars[3], 0x54);
  sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0xc2, rec->share[3], 0x4df);
  d2_SetForm(w.form, 3);
  w.back =
      d2_GetWinObj(w.form, 3, io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_CMD_FIRE));
  do {
    state = ahm_ResearchState(obj, &a, &f, 0);
    d2_SetForm(w.form, 4);
    io_PrintText((intptr_t)"$C");
    if (state != 0) {
      int prog;

      prog = d2_WinOpenSlider((d2_LastWindowPtr->w - 300) / 2, 0x12, 300, 0,
                              100, 0x75, 0x42, d2_LastWindow);
      if (state == 1)
        txt_Format(msg, TXT_AHM_STATUS);
      else if (state == 2)
        txt_Format(msg, TXT_AHM_STATUS + 1, a * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      else if (state == 3)
        txt_Format(msg, TXT_AHM_STATUS + 2, a + TXT_AHM_ATTRIBNAME);
      t = d2_CreateWinText(0, 0, msg, d2_LastWindow);
      d2_Objs_ptr[t].w = d2_LastWindowPtr->w;
      d2_Objs_ptr[t].centred = 1;
      d2_SetObjFont(t, 0x54);
      d2_SetObjValue(prog, 0, 100, (int)(f * 100.0f));
    }
    if (state != lastState || d3_Time > lastClock + 0x32) {
      owner = ahm_OwnerChar(obj);
      if (owner == 0) {
        sv_PopRequest = 1;
        sv_RunFrame(ai_AlchemistWindow, 0x20007);
        d2_CloseView(w.form);
        return;
      }
      d2_SetForm(w.form, 2);
      io_PrintText((intptr_t)"$C");
      d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x18, 0x1e, 0x6c7, w.win2);
      d2_WinOpenPic(d2_LastWindowPtr->w / 2 - 0x16, 0x20, owner->picture,
                    w.win2);
      w.slider = d2_WinOpenSlider((d2_LastWindowPtr->w - 0x32) / 2, 0x55, 0x32,
                                  0, 100, 0x75, 0x42, d2_LastWindow);
      d2_SetObjValue(w.slider, 0, 100, (int)(rec->value * 100.0f));
      txt_Format(line, (intptr_t)"%s %s", owner->first, owner->family);
      r = d2_CreateWinText(0, 0, line, w.win2);
      d2_Objs_ptr[r].w = d2_WinsTbl[w.win2].w;
      d2_Objs_ptr[r].centred = 1;
      d2_SetObjFont(r, 0x53);
      txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH, owner->age);
      r = d2_CreateWinText(0x12c, 0x64, line, w.win2);
      d2_SetObjFont(r, 0x53);
      d2_Objs_ptr[r].centred = 1;
      d2_Objs_ptr[r].w = 0xc8;
      txt_Format(line, TXT_MN_ALCHIMISTENVERTRAG_GESUCH + 1,
                 ahm_ObjectValue(obj));
      r = d2_CreateWinText(0x12c, 0x82, line, w.win2);
      d2_SetObjFont(r, 0x53);
      d2_Objs_ptr[r].centred = 1;
      d2_Objs_ptr[r].w = 0xc8;
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
      w.extra = d2_WinCreateSlider(
          0x14a, 0xbe, 0xc5, txt_Ptrs[TXT_DOMIZIL_PRAEMIE_ZAHLEN], w.win2);
      d2_SetObjWidth(w.extra, d2_WinsTbl[w.win2].w / 3 - 0x14);
      d2_SetObjFont(w.extra, 0x54);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME]);
      w.bars[0] = d2_WinCreateSlider(10, 0x64, 0xc5, line, w.win2);
      d2_SetObjWidth(w.bars[0], d2_WinsTbl[w.win2].w / 3 - 0x14);
      d2_SetObjFont(w.bars[0], 0x54);
      sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0x68, rec->share[0], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 1]);
      w.bars[1] = d2_WinCreateSlider(10, 0x82, 0xc5, line, w.win2);
      d2_SetObjWidth(w.bars[1], d2_WinsTbl[w.win2].w / 3 - 0x14);
      d2_SetObjFont(w.bars[1], 0x54);
      sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0x86, rec->share[1], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 2]);
      w.bars[2] = d2_WinCreateSlider(10, 0xa0, 0xc5, line, w.win2);
      d2_SetObjWidth(w.bars[2], d2_WinsTbl[w.win2].w / 3 - 0x14);
      d2_SetObjFont(w.bars[2], 0x54);
      sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0xa4, rec->share[2], 0x4df);
      txt_Format(line, (intptr_t)"%s", txt_Ptrs[TXT_AHM_ATTRIBNAME + 3]);
      w.bars[3] = d2_WinCreateSlider(10, 0xbe, 0xc5, line, w.win2);
      d2_SetObjWidth(w.bars[3], d2_WinsTbl[w.win2].w / 3 - 0x14);
      d2_SetObjFont(w.bars[3], 0x54);
      sv_ValueBar(d2_WinsTbl[w.win2].w / 3 + 10, 0xc2, rec->share[3], 0x4df);
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      for (j = 0, pb = w.bars; j < 4; j++, pb++) {
        if (*pb == d2_PointerObj) {
          d2_SetViewEnabled(w.form, 0);
          ai_AlchemistTrainShareWindow(obj, rec, j);
          d2_SetViewEnabled(w.form, 1);
          d2_PointerObj = -1;
        }
      }
      if (d2_PointerObj == w.extra) {
        d2_SetViewEnabled(w.form, 0);
        ai_AlchemistFundWindow(obj, rec);
        d2_SetViewEnabled(w.form, 1);
      } else if (d2_PointerObj == w.back) {
        d2_SetViewEnabled(w.form, 0);
        if (ai_AlchemistRescheduleWindow(obj, rec))
          sv_PopRequest = 1;
        d2_SetViewEnabled(w.form, 1);
      }
    }
  } while (sv_RunFrame(ai_AlchemistWindow, 0x677c7));
  d2_CloseView(w.form);
  sv_CameraFollow();
}
#endif
/* 0x57dc50, the share research window of the alchemist object obj (record rec) for the share idx ("Locations\Domizil\skill"):
   the share's name (text idx + 0x4172) and description (idx + 0x4176) and, while no research runs (ahm_ResearchState)
   and the share is not the fourth, the question 0x4046; the first answer posts the message 0x97 (cm_SendLongMessage:
   from the building, to the owner character, the game clock, arg[0] the record's id, arg[1] the share, arg[4] a
   random duration 1000 .. 66535) and closes the window; the second answer and the right mouse button close it.
   Answers 1 */
int ai_AlchemistTrainShareWindow(AIBLD *obj, AHMREC *rec, int idx) {

  int win;
  int a;
  float b;
  int t1;
  int t2;
  int ok;

  ok = 1;
  if (ahm_ResearchState(obj, &a, &b, 0) != 0)
    ok = 0;
  if (idx == 3)
    ok = 0;
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\skill");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_STUDY_SKILL, idx + TXT_AHM_ATTRIBNAME);
  io_PrintText(idx + TXT_AHM_ATTRIBTEXT);
  if (ok)
    io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_STUDY_SKILL + 1, TXT_BERUFE_MAENNLICH + 82);
  d2_SetForm(win, 2);
  a = io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_STUDY_SKILL + 2);
  t1 = d2_GetWinObj(win, 2, a);
  t2 = d2_GetWinObj(win, 2, a + 1);
  d2_SetObjEnabled(t1, ok);
  d2_ClickId = -1;
  for (;;) {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == t1) {
        AIMSG msg;

        memset(&msg, 0, sizeof(msg));
        msg.type = HE_ALCHIMIST_TRAINIEREN;
        msg.flags = 1;
        msg.to = ai_Chars[obj->owner].netId;
        msg.fromId = obj->id;
        msg.time = ai_Time_rec;
        msg.arg[0] = rec->id;
        msg.arg[4] = util_Random(0x5a0) + 1000;
        msg.arg[1] = idx;
        cm_SendLongMessage(&msg);
        sv_PopRequest = 1;
      } else if (d2_PointerObj == t2) {
        sv_PopRequest = 1;
      }
    }
    if (sv_RunFrame(ai_AlchemistTrainShareWindow, 0x677c7) == 0) {
      d2_CloseView(win);
      return 1;
    }
  }
}
/* 0x57de60, the money window of the alchemist object obj ("Locations\\Domizil\\skill"; rec is not read): the
   object's value (ahm_ObjectValue) and its tenth, the share 3 of the owning character (ahm_Share; no owner
   answers 0 at once), the text 0x403a with an input field (d2_GetWinObj) set to the range tenth .. value with
   the tenth preset, each converted to the player's money (gm_ConvertMoney), and the answers 0x403b. The first answer takes the field's amount (gm_PlayerFactor) from
   the player's character when sv_CheckGoodAmount agrees: the value is raised by amount / object value * share
   * 0.75 (ahm_SendAddValue, the float passed by value), the amount is moved from the player (cm_SendMoveGoods)
   and the window closes with the answer 1; the second answer and the right mouse button close it. The window
   closes with 0 when the owner is gone */
int ai_AlchemistFundWindow(AIBLD *obj, AHMREC *rec) {
  AICHAR *owner;
  int win;
  int points;
  int tenth;
  float share;
  int field;
  int ok;
  int cancel;
  int v;
  int done;

  done = 0;
  points = ahm_ObjectValue(obj);
  tenth = points / 10;
  owner = ahm_OwnerChar(obj);
  if (!owner)
    return 0;
  share = ahm_Share(owner, 3);
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\skill");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  v = io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_PRAEMIE, TXT_BERUFE_MAENNLICH + 82, ai_OwnPlayer);
  field = d2_GetWinObj(win, 1, v);
  d2_SetObjValue(field, gm_ConvertMoney(tenth, ai_OwnPlayer),
                 gm_ConvertMoney(points, ai_OwnPlayer),
                 gm_ConvertMoney(tenth, ai_OwnPlayer));
  d2_SetForm(win, 2);
  v = io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_PRAEMIE + 1);
  ok = d2_GetWinObj(win, 2, v);
  cancel = d2_GetWinObj(win, 2, v + 1);
  d2_ClickId = -1;
  do {
    owner = ahm_OwnerChar(obj);
    if (!owner) {
      sv_PopRequest = 1;
      sv_RunFrame(ai_AlchemistFundWindow, 0x20007);
      d2_CloseView(win);
      return 0;
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ok) {
        v = gm_PlayerFactor(d2_GetObjValue(field), ai_OwnPlayer);
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], v, ai_OwnPlayer)) {
          ahm_SendAddValue(owner, (float)v / (float)points * share * 0.75f);
          done = 1;
          sv_PopRequest = 1;
          cm_SendMoveGoods(owner->netId, ai_Chars[ai_PlayerId].netId,
                           ai_OwnPlayer, v);
        }
      } else if (d2_PointerObj == cancel) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_AlchemistFundWindow, 0x677c7));
  d2_CloseView(win);
  return done;
}
/* 0x57e0e0, the dismissal window of the alchemist object obj ("Locations\\Domizil\\skill"; rec is not read): no
   owning character answers 0 at once; else the question 0x403d and the answers 0x403e. The first answer reschedules
   the object's research (ahm_RescheduleResearch) and deletes the alchemist (ahm_SendDelete) and closes the window
   with the answer 1; the second answer and the right mouse button close it. The window closes with 0 when the
   owner is gone */
int ai_AlchemistRescheduleWindow(AIBLD *obj, AHMREC *rec) {
  AICHAR *owner;
  int win;
  int ok;
  int cancel;
  int v;
  int done;

  done = 0;
  owner = ahm_OwnerChar(obj);
  if (!owner)
    return 0;
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\skill");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_ENTLASSEN, TXT_BERUFE_MAENNLICH + 82);
  d2_SetForm(win, 2);
  v = io_PrintText(TXT_MN_ALCHIMISTENVERTRAG_ENTLASSEN + 1);
  ok = d2_GetWinObj(win, 2, v);
  cancel = d2_GetWinObj(win, 2, v + 1);
  d2_ClickId = -1;
  do {
    owner = ahm_OwnerChar(obj);
    if (!owner) {
      sv_PopRequest = 1;
      sv_RunFrame(ai_AlchemistRescheduleWindow, 0x20007);
      d2_CloseView(win);
      return 0;
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ok) {
        done = 1;
        ahm_RescheduleResearch(obj);
        ahm_SendDelete(owner);
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancel) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_AlchemistRescheduleWindow, 0x677c7));
  d2_CloseView(win);
  return done;
}
