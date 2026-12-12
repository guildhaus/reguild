/* pokerwin -- the gypsy's poker windows (0x5d9de0 .. 0x5dbc10), split from menu; the name is ours.
   Start: this object's plain .data block ai_PokerUi 0x62dda0 follows menu's last string (ai_GypsyProductionContact's
   "contact_ZUTATEN_SUCHEN_ZIGEUNER" 0x62dd7c); its first reader ai_OpenPokerWindow. Its common group is ai_PokerState
   (0x6f3500, between shot's ai_EffectState 0x6f3300 and menu's ai_Options 0x6f35c0: the groups in reverse link order).
   bprobe at 0x5d9c30 / 0x5d9de0 / 0x5d9f50: no change.
   unit 0x005d9de0..0x005dbc10; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>
#include <string.h>
#include "vfs.h"
#include "di_input.h"
#include "f3snd.h"
#include "tb.h"
#include "d3.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "surf.h"
#include "menu.h"
#include "pokerwin.h"
#include "sv_t.h"
#include "lc.h"
#include "data_views.h"
#include "d2_types.h" /* D2OBJ, D2WIN, D2PIC: the records of d2_Objs, d2_LastWindowPtr, d2_Pics */
#include "ls.h" /* ls_SavePath */
#include "ahm.h"
#include "ai.h"
#include "amt.h"
#include "anm.h"
#include "bio.h"
#include "d3_interface.h"
#include "d3s.h"
#include "f3gm.h"
#include "f3init.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "msx.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "poker.h"
#include "mission.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "dd_vesa.h"
#include "ch.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

extern OPTIONBYTES ai_GfxResolution;
/* full rebuild: the symbols whose original addresses the code above spells literally */

extern struct D2OBJ *d2_Objs_ptr; /* 0xf8f080, d2.h: D2OBJ * */
extern struct D2WIN *
    d2_LastWindowPtr; /* 0x6ed980, d2.h: the window a screen works in (created last) */

int sprintf(char *buf, const char *fmt,
            ...); /* 0x5de652, the CRT's sprintf (no CRT symbol available) */

/* dcp unit split: the declarations of menu before the moved functions */
int d2_GetWinObj(int view, int idx, int k);
int d2_GetViewWin(
    int view,
    int i); /* 0x475ff0, d2.h: window i of a view, -1 if out of range */
void cm_SendProofExecuted(
    int record,
    int character); /* 0x4c4ed0, cm.c: message 0x24, the pair (character,
             record) into the executed table 0x91b6e0 */
int d2_GetObjValue(int obj);
#ifdef DCP_TARGET_tl
int d2_CreateWinText(int x, int y, char *text, int win);
#else
int d2_CreateWinText(short x, short y, char *text, int win);
#endif
void d2_SetObjText(int obj, char *text);
char *itoa(int, char *, int); /* 0x5e56c4, the library's integer to text (base 10 here) */
void d2_SetObjFont(int obj, int font); /* 0x4760b0 */
void d2_RadioAdd(int g, int obj);
void d2_RaiseViewWindows(int view);
extern int d2_FontHeight_val;               /* 0xf8f084, d2.h */
extern struct D2INPUT *d2_FocusedInput; /* 0x6ed9dc, d2.h: D2INPUT * */
int d2_WinCreateSlider(int x, int y, int pic, char *caption,
                       int win);       /* 0x46bf10, d2.h: D2OBJ *d2_Objs_ptr */
void d2_SetObjWidth(int obj, short w); /* 0x46c260, d2.h */
int d2_OpenInput(int x, int y, int w, int h,
                 unsigned char flags); /* 0x46a110 */
void d2_RemoveObj(int obj);            /* 0x46e710 */
void d2_SetObjMax(int obj, int v); /* 0x475f40 */
extern D2WIN d2_WinsTbl[];            /* 0xf8f120, d2.h: D2WIN d2_WinsTbl[0x61] */
void d2_PlaceWindowScaled(int win, int flags); /* 0x475730, d2.c */
int d2_RemoveWindow(int win);                  /* 0x472ce0, d2.c */
#ifdef DCP_TARGET_tl /* dwords in the TL (tl:0xfe58f0 / 0xfe58f4, read with mov / fild dword) */
extern int d2_ScreenWidth; /* 0xfb9072, d2.h */
extern int d2_ScreenHVar; /* 0xfb9070, d2.h */
#else
extern short d2_ScreenWidth; /* 0xfb9072, d2.h */
extern short d2_ScreenHVar; /* 0xfb9070, d2.h */
#endif
D2FADE *d2_StartFade(int x, int y, int w, int h, char *name, int dur,
                     unsigned int flags); /* 0x4767d0, d2.h */
void d2_ReleaseFade(D2FADE *f);           /* 0x476860, d2.h */
void d2_ClearScreen(void);                /* 0x46e990, d2.h */
void d2_ShowPicture(int pic);             /* 0x46cfd0, d2.h */
void d2_FocusInput(int obj);  /* 0x478320 */
#ifdef DCP_TARGET_tl
int d2_CreateChildWindow(int x, int y, int w, int h, unsigned int flags,
                         int win); /* 0x472aa0, d2.h */
#else
int d2_CreateChildWindow(short x, short y, short w, short h, unsigned int flags,
                         int win); /* 0x472aa0, d2.h */
#endif
int d2_WinOpenRaw(int x, int y, int w, int h, void *src,
                  int win); /* 0x46c390, d2.h */
#ifdef DCP_TARGET_tl
int d2_WinOpenPic(int x, int y, int pic,
                  int win); /* 0x4731d0, d2.h: creates a picture object */
#else
int d2_WinOpenPic(short x, short y, int pic,
                  int win); /* 0x4731d0, d2.h: creates a picture object */
#endif
void d2_EnableObject(
    int obj,
    int on); /* 0x475aa0, d2.h: enables / disables an object and its items */
extern int ai_Rivals[7];
extern char ai_OptionsFileArray[288];
typedef struct SCREENMODE { /* 8 bytes, a screen mode of the table 0x62d7b8 */
  int w;                    /* +0x0, the width */
  int h;                    /* +0x4, the height */
} SCREENMODE;
extern unsigned int d3s_TextureSizeVar;    /* 0xfb9260, d3s.c */
extern unsigned int d3s_MaxTextureSz; /* 0xfb91dc, d3s.c */
extern D3SCENE d3_Scenes_afa5[];         /* 0xfd7ba0 */
void d3_ReloadMeshes(unsigned int mask, int type,
                     void (*progress)(int a, int i,
                                      int n)); /* 0x43e090, d3_engine.c */
void d3_ApplyGraphicsOptions(unsigned char a, unsigned char b, unsigned char c,
                             unsigned char mode,
                             void (*progress)(int, int, int)); /* 0x43c4e0 */
void d3_SetRLights(unsigned char on);   /* 0x43e180, d3_engine.c */
struct D3FLMAP;
typedef union INIT_LOD {
  unsigned int
      all; /* the whole dword, which is what the original compares and stores */
  struct {
    unsigned int mode : 7;   /* 1: all three LODs, 2: the best one found */
    unsigned int shadow : 1; /* the "_s" shadow variant */
  } bits;
} INIT_LOD;
extern INIT_LOD d3io_Lod;             /* 0x5fbf78 */
int cm_SendExSysMessage(unsigned char id, void *msg); /* 0x4c4db0, as in cm.h */
extern int
    cm_RequestedSaveSlot; /* 0x6f25c8, cm.h: the save slot the request asked for */
extern char cm_RequestedSaveName
    []; /* 0x6f25d0, cm.h: the save name the request carried */
extern int cm_SaveAcks
    []
    [2]; /* 0x76fa20, cm.h: 8 slots; [0] = the player's netId, [1] = the
            save name hash, -1 when empty (message 0x10 fills the first free) */
struct AIBLD;
struct AIOBJ;
void ai_TradeSearchWindow(
    struct AIBLD *bld,
    struct AIOBJ *room); /* 0x595480, lc.c: "HANDEL\HANDEL_SUCHEN" */
int d2_RemoveWindow();
void he_SetMessageKindFiltered(
    int kind, int filtered); /* 0x575710, he.c: sets / clears the kind's bit */
void d2_SetCaption(
    int obj, char *text); /* 0x473540, d2.h: sets the caption and its width */
typedef struct AIREQ {
  unsigned short id;  /* +0x00 */
  unsigned char kind; /* +0x02 */
  char pad03;
  int handle; /* +0x04 */
  char pad08[0x54];
} AIREQ;
typedef struct CONTACTREQ {
  int type; /* +0x00 */
  int a;    /* +0x04 */
  char pad08[8];
  int b; /* +0x10 */
  char pad14[0x3c];
} CONTACTREQ;
extern struct D2PIC *d2_Pics; /* 0x6ed918, d2.h: D2PIC * */
struct AITIME;
unsigned short ai_PokerStep();
float ai_NormalizeEffectScale(float x);

G10GAME
ai_PokerState; /* 0x6f3500 .. 0x6f35c0, the poker game state (poker.c steps it) */
POKERUI ai_PokerUi = {
    -1}; /* 0x62dda0, the poker window state (window -1 when closed, the rest zero) */

/* 0x5d9de0, opens the poker table window "Locations\zigeuner\poker" 0x62de10 (273 B): returns 0 when a window is open
   already (ai_PokerUi.window != -1) or the form cannot be opened, else 1. The pointer sprite is cleared, the view
   centred, and the panels are initialised from the windows the forms 1, 2 and 3 made (each takes d2_LastWindow and clears its
   five slots to -1; the form 3 panel, first in memory, is marked shown); the form 6 row of five buttons (the texts 0x144aae8 ..
   0x144aaf8, ids into ai_PokerUi.buttons) gets its third button disabled. The poker family 0x5d9de0 ..
   0x5db110 (the data block 0x62dda0 .. 0x62de10 is one POKERUI); betSlider (0x62ddb8) starts at -1. */

int ai_OpenPokerWindow(void) {
  if (ai_PokerUi.window != -1)
    return 0;
  ai_PokerUi.window = d2_OpenForm(0, 0, "Locations\\zigeuner\\poker");
  if (ai_PokerUi.window == -1)
    return 0;
  ai_PokerUi.betSlider = -1;
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(ai_PokerUi.window);
  d2_SetForm(ai_PokerUi.window, 1);
  ai_PokerUi.panel[1].win = d2_LastWindow;
  memset(ai_PokerUi.panel[1].slot, 0xff, sizeof(ai_PokerUi.panel[1].slot));
  ai_PokerUi.panel[1].shown = 0;
  d2_SetForm(ai_PokerUi.window, 2);
  ai_PokerUi.panel[2].win = d2_LastWindow;
  memset(ai_PokerUi.panel[2].slot, 0xff, sizeof(ai_PokerUi.panel[2].slot));
  ai_PokerUi.panel[2].shown = 0;
  d2_SetForm(ai_PokerUi.window, 3);
  ai_PokerUi.panel[0].win = d2_LastWindow;
  memset(ai_PokerUi.panel[0].slot, 0xff, sizeof(ai_PokerUi.panel[0].slot));
  ai_PokerUi.panel[0].shown = 1;
  d2_SetForm(ai_PokerUi.window, 6);
  sv_ButtonRow(d2_LastWindow, 0, ai_PokerUi.buttons, 5,
               txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BUTTONS],
               txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BUTTONS + 1],
               txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BUTTONS + 2],
               txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BUTTONS + 3],
               txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BUTTONS + 4]);
  d2_SetObjEnabled(ai_PokerUi.buttons[2], 0);
  return 1;
}
/* 0x5d9f50, shows the poker bet slider (159 B): arg on, nothing happens for 0. The slider is made once, on the first
   call, in the form 5 of the poker window (ai_PokerUi.window): d2_WinOpenSlider, as wide as the window less 0xb4, 0x7b
   picture, flags 2, scale 0 .. 100) and stored in ai_PokerUi.betSlider; its range is the bet limits converted to the
   player's money (gm_ConvertMoney of ai_PokerState.stake, ai_PokerState.money and ai_PokerState.stake again as the start value, step 1).
   Later calls enable / disable the slider (d2_EnableObject). The limits are the poker game's G10GAME.stake / money (0x6f35a4 / 0x6f35a8). */

void ai_PokerBetControl(int on) {
  int slider;

  if (on != 0) {
    if (ai_PokerUi.betSlider == -1) {
      d2_SetForm(ai_PokerUi.window, 5);
      slider = d2_WinOpenSlider(0, 0, d2_WinsTbl[d2_LastWindow].w - 0xb4, 0, 100,
                                0x7b, 2, d2_LastWindow);
      ai_PokerUi.betSlider = slider;
      d2_SetObjValue(ai_PokerUi.betSlider,
                     gm_ConvertMoney(ai_PokerState.stake, ai_OwnPlayer),
                     gm_ConvertMoney(ai_PokerState.money, ai_OwnPlayer),
                     gm_ConvertMoney(ai_PokerState.stake, ai_OwnPlayer), 1);
    } else {
      d2_EnableObject(ai_PokerUi.betSlider, on);
    }
  }
}
/* 0x5da010, closes the poker window (24 B): closes the window's view (ai_PokerUi) and clears
   the handle (-1). */

void ai_ClosePokerWindow(void) {
  d2_CloseView(ai_PokerUi.window);
  ai_PokerUi.window = -1;
}

/* 0x5da030, the poker game (the card game against two opponents) of the gypsy poker table (2752 B). The player's record
   (gm_PlayerRecord) decides whether he plays: the record's float at +0x60 must exceed a random number, it must be past
   11 o'clock, and the player's worth (gm_GetWorth, converted to the player's money) at least 10000. Then the float is
   decayed (* 0.66 - 0.1), the key state 0x1e is cleared, the poker window (ai_OpenPokerWindow) opened and the game started
   (ai_PokerStart fills ai_PokerState; 0 closes the window and ends). Otherwise the form "Misc\Messagebox" shows the text
   0x4239 (with 0x4238) until the right button or the key 1 pops it. Returns 1 when a game was played, else 0.
   The pump runs sv_RunFrame (this function, 0x777c7); every frame the buttons follow the mask the game step
   (ai_PokerStep) returns: bit 1 the first button (ai_PokerUi.buttons[0]), bit 8 the second, bit 0x10 the fourth; bits 1 and
   0x20 show the bet slider (ai_PokerBetControl). The second button asks (text 0x4263, message box 0x101) and leaves, the
   fifth opens the rules window ai_PokerWindow2 with the poker view disabled. Then ai_PokerState.phase (1 .. 11) selects the
   step: the seats are redrawn with ai_PokerSeatPanel (mode 0 .. 5) when the phase changes, the pot text 0x4252 and a random
   remark 0x4253 .. 0x4255 (with the hand text 0x4256 / 0x4257 / 0x4258) are printed, the first button takes the bet from the
   slider (gm_PlayerFactor of its value) and steps the game; phase 6 lets the player mark one of the first two cards to
   exchange (the objects' checked flag, ai_Unk4a8630), phase 7 shows the two opponents' texts (0x425c when the seat put a card away in the exchange, else 0x425d: seat dropped),
   phase 10 shows the result (the winner's names and the hand text 0x4266 + the rank), phase 11 waits for the fourth button.
   Reasoned: the button roles and the phase meanings follow from the texts and the mask bits; the text ids are not read
   from the text files. */

int ai_PokerGame(void) {
  char msg[0x100];
  char text[0x100];
  int lastPhase;
  unsigned short mask;
  AIFIN *rec;
  int worth, form;
  char *s, c;
  int d;

  lastPhase = -1;
  rec = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
  if (rec == 0)
    return 0;
  worth = gm_ConvertMoney(gm_GetWorth(ai_PlayerId), ai_OwnPlayer);
  if (util_RandomF() < rec->pokerChance && ai_Time_rec.hour > 11 &&
      worth >= 10000) {
    rec->pokerChance = rec->pokerChance * 0.66f - 0.1f;
    kb_Down[0x1e] = 0;
    if (ai_OpenPokerWindow() == 0)
      return 0;
    if (ai_PokerStart(&ai_Chars[ai_PlayerId], &ai_PokerState) == 0) {
      ai_ClosePokerWindow();
      return 0;
    }
    mask = ai_PokerStep();
    d2_ClickId = -1;
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
      d2_SetObjEnabled(ai_PokerUi.buttons[0], mask & 1);
      d2_SetObjEnabled(ai_PokerUi.buttons[1], mask & 8);
      d2_SetObjEnabled(ai_PokerUi.buttons[3], mask & 0x10);
      ai_PokerBetControl((mask & 1) != 0 && (mask & 0x20) != 0);
      if (d2_ClickId != -1) {
        if (ai_PokerUi.buttons[1] == d2_PointerObj) {
          txt_Format(msg, TXT_MN_KARTENSPIEL_PARTIE_PASSEN_SPIELER);
          if (sv_MessageBox((intptr_t)msg, 0x101) != 0)
            sv_PopRequest = 1;
        }
        if (ai_PokerUi.buttons[4] == d2_PointerObj) {
          d2_SetViewEnabled(ai_PokerUi.window, 0);
          ai_PokerWindow2();
          d2_SetViewEnabled(ai_PokerUi.window, 1);
        }
      }
      switch (ai_PokerState.phase) {
      case 1:
        if (lastPhase != 1) {
          lastPhase = 1;
          ai_PokerSeatPanel(1, 0, 0);
          ai_PokerSeatPanel(2, 0, 0);
          ai_PokerSeatPanel(0, 0, 0);
        }
        d2_SetForm(ai_PokerUi.window, 4);
        if (ai_PokerState.turn == 0) {
          d = text - (s = txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BEGINN_GEBER + 1]);
          do {
            c = *s;
            s[d] = c;
            s++;
          } while (c != 0);
          io_PrintText((intptr_t)text);
          if (d2_ClickId != -1 && ai_PokerUi.buttons[0] == d2_PointerObj) {
            ai_PokerState.stake2 = gm_PlayerFactor(
                d2_GetObjValue(ai_PokerUi.betSlider), ai_OwnPlayer);
            mask = ai_PokerStep();
          }
        } else {
          sprintf(text, txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_BEGINN_GEBER],
                  ai_PokerState.seat[ai_PokerState.turn].who->first,
                  ai_PokerState.seat[ai_PokerState.turn].who->family);
          io_PrintText((intptr_t)text);
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_BEGINN,
                     ai_PokerState.stake);
          io_PrintText((intptr_t)text);
          if (d2_ClickId != -1 && ai_PokerUi.buttons[3] == d2_PointerObj)
            mask = ai_PokerStep();
        }
        break;
      case 2:
        d2_SetForm(ai_PokerUi.window, 4);
        txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_POT, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        txt_Format(text, util_Random(3) + TXT_MN_KARTENSPIEL_PARTIE_KARTEN,
                   0x4256);
        io_PrintText((intptr_t)text);
        if (ai_PokerState.turn != 0) {
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_EINSATZ,
                     ai_PokerState.stake2);
          io_PrintText((intptr_t)text);
        } else {
          io_PrintText(
              (intptr_t)txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_EINSATZ_GEBER]);
        }
        ai_PokerSeatPanel(1, 3, ai_PokerState.seat[1].card);
        ai_PokerSeatPanel(2, 3, ai_PokerState.seat[2].card);
        ai_PokerSeatPanel(0, 3, ai_PokerState.seat[0].card);
        mask = ai_PokerStep();
        break;
      case 3:
        if (d2_ClickId != -1) {
          if (ai_PokerUi.buttons[0] == d2_PointerObj) {
            if (ai_PokerState.turn == 0)
              ai_PokerState.stake2 = gm_PlayerFactor(
                  d2_GetObjValue(ai_PokerUi.betSlider), ai_OwnPlayer);
            mask = ai_PokerStep();
            ai_PokerSeatPanel(0, 4, ai_PokerState.seat[0].card);
            ai_PokerSeatPanel(1, 4, ai_PokerState.seat[1].card);
            ai_PokerSeatPanel(2, 4, ai_PokerState.seat[2].card);
          } else if (ai_PokerUi.buttons[1] == d2_PointerObj) {
            sv_PopRequest = 1;
          }
        }
        break;
      case 4:
        d2_SetForm(ai_PokerUi.window, 4);
        txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_POT, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        txt_Format(text, util_Random(3) + TXT_MN_KARTENSPIEL_PARTIE_KARTEN,
                   0x4257);
        io_PrintText((intptr_t)text);
        if (ai_PokerState.turn != 0) {
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_EINSATZ,
                     ai_PokerState.stake2);
          io_PrintText((intptr_t)text);
        } else {
          io_PrintText(
              (intptr_t)txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_EINSATZ_GEBER]);
        }
        if (lastPhase != 4) {
          lastPhase = 4;
          ai_PokerSeatPanel(1, 4, ai_PokerState.seat[1].card);
          ai_PokerSeatPanel(2, 4, ai_PokerState.seat[2].card);
          ai_PokerSeatPanel(0, 4, ai_PokerState.seat[0].card);
        }
        mask = ai_PokerStep();
        break;
      case 5:
        if (d2_ClickId != -1) {
          if (ai_PokerUi.buttons[0] == d2_PointerObj) {
            if (ai_PokerState.turn == 0)
              ai_PokerState.stake2 = gm_PlayerFactor(
                  d2_GetObjValue(ai_PokerUi.betSlider), ai_OwnPlayer);
            mask = ai_PokerStep();
            ai_PokerSeatPanel(0, 4, ai_PokerState.seat[0].card);
            ai_PokerSeatPanel(1, 4, ai_PokerState.seat[1].card);
            ai_PokerSeatPanel(2, 4, ai_PokerState.seat[2].card);
          } else if (ai_PokerUi.buttons[1] == d2_PointerObj) {
            sv_PopRequest = 1;
          }
        }
        break;
      case 6:
        d2_SetForm(ai_PokerUi.window, 4);
        txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_POT, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        io_PrintText((intptr_t)txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_TAUSCHEN]);
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].greyed = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].greyed = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[2]].greyed = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[3]].greyed = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].interactive = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].style = 3;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].interactive = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].style = 3;
        if (d2_ClickId != -1) {
          if (ai_PokerUi.panel[0].slot[0] == d2_PointerObj) {
            d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].checked =
                d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].checked == 0;
            d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].checked = 0;
            if (d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].checked != 0)
              d2_SetObjEnabled(ai_PokerUi.buttons[2], 1);
            else
              d2_SetObjEnabled(ai_PokerUi.buttons[2], 0);
          } else if (ai_PokerUi.panel[0].slot[1] == d2_PointerObj) {
            d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].checked =
                d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].checked == 0;
            d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].checked = 0;
            if (d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].checked != 0)
              d2_SetObjEnabled(ai_PokerUi.buttons[2], 1);
            else
              d2_SetObjEnabled(ai_PokerUi.buttons[2], 0);
          } else if (ai_PokerUi.buttons[2] == d2_PointerObj) {
            d2_SetObjEnabled(ai_PokerUi.buttons[2], 0);
            if (d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].checked != 0)
              ai_PokerExchange(0);
            else if (d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].checked != 0)
              ai_PokerExchange(1);
            mask = ai_PokerStep();
            ai_PokerSeatPanel(0, 4, ai_PokerState.seat[0].card);
            ai_PokerSeatPanel(1, 4, ai_PokerState.seat[1].card);
            ai_PokerSeatPanel(2, 4, ai_PokerState.seat[2].card);
          } else if (ai_PokerUi.buttons[3] == d2_PointerObj) {
            d2_SetObjEnabled(ai_PokerUi.buttons[2], 0);
            mask = ai_PokerStep();
            ai_PokerSeatPanel(0, 4, ai_PokerState.seat[0].card);
            ai_PokerSeatPanel(1, 4, ai_PokerState.seat[1].card);
            ai_PokerSeatPanel(2, 4, ai_PokerState.seat[2].card);
          } else if (ai_PokerUi.buttons[1] == d2_PointerObj) {
            sv_PopRequest = 1;
          }
        }
        break;
      case 7:
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].greyed = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].greyed = 1;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[2]].greyed = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[3]].greyed = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].interactive = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[0]].style = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].interactive = 0;
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[1]].style = 0;
        d2_SetForm(ai_PokerUi.window, 4);
        txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_POT, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        if (ai_PokerState.seat[1].swapped != -1) {
          sprintf(text, txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE],
                  ai_PokerState.seat[1].who->first,
                  ai_PokerState.seat[1].who->family);
          io_PrintText((intptr_t)text);
        } else {
          sprintf(text, txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE + 1],
                  ai_PokerState.seat[1].who->first,
                  ai_PokerState.seat[1].who->family);
          io_PrintText((intptr_t)text);
        }
        if (ai_PokerState.seat[2].swapped != -1) {
          sprintf(text, txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE],
                  ai_PokerState.seat[2].who->first,
                  ai_PokerState.seat[2].who->family);
          io_PrintText((intptr_t)text);
        } else {
          sprintf(text, txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_LETZTE_RUNDE + 1],
                  ai_PokerState.seat[2].who->first,
                  ai_PokerState.seat[2].who->family);
          io_PrintText((intptr_t)text);
        }
        if (d2_ClickId != -1 && ai_PokerUi.buttons[3] == d2_PointerObj)
          mask = ai_PokerStep();
        break;
      case 8:
        d2_SetForm(ai_PokerUi.window, 4);
        txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_POT, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        txt_Format(text, util_Random(3) + TXT_MN_KARTENSPIEL_PARTIE_KARTEN,
                   0x4258);
        io_PrintText((intptr_t)text);
        if (ai_PokerState.turn != 0) {
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_EINSATZ,
                     ai_PokerState.stake2);
          io_PrintText((intptr_t)text);
        } else {
          io_PrintText(
              (intptr_t)txt_Ptrs[TXT_MN_KARTENSPIEL_PARTIE_EINSATZ_GEBER]);
        }
        ai_PokerSeatPanel(1, 5, ai_PokerState.seat[1].card);
        ai_PokerSeatPanel(2, 5, ai_PokerState.seat[2].card);
        ai_PokerSeatPanel(0, 5, ai_PokerState.seat[0].card);
        mask = ai_PokerStep();
        break;
      case 9:
        if (d2_ClickId != -1) {
          if (ai_PokerUi.buttons[0] == d2_PointerObj) {
            if (ai_PokerState.turn == 0)
              ai_PokerState.stake2 = gm_PlayerFactor(
                  d2_GetObjValue(ai_PokerUi.betSlider), ai_OwnPlayer);
            mask = ai_PokerStep();
            ai_PokerSeatPanel(0, 5, ai_PokerState.seat[0].card);
            ai_PokerSeatPanel(1, 5, ai_PokerState.seat[1].card);
            ai_PokerSeatPanel(2, 5, ai_PokerState.seat[2].card);
          } else if (ai_PokerUi.buttons[1] == d2_PointerObj) {
            sv_PopRequest = 1;
          }
        }
        break;
      case 10:
        ai_PokerStep();
        ai_PokerSeatPanel(0, 5, ai_PokerState.seat[0].card);
        ai_PokerSeatPanel(1, 5, ai_PokerState.seat[1].card);
        ai_PokerSeatPanel(2, 5, ai_PokerState.seat[2].card);
        d2_SetForm(ai_PokerUi.window, 4);
        if (ai_PokerState.winner == 0)
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_GEWONNEN + 1,
                     ai_PokerState.winHand +
                         TXT_MN_KARTENSPIEL_PARTIE_GEWONNEN_MIT,
                     ai_PokerState.pot);
        else
          txt_Format(text, TXT_MN_KARTENSPIEL_PARTIE_GEWONNEN,
                     ai_PokerState.seat[(unsigned short)ai_PokerState.winner]
                         .who->first,
                     ai_PokerState.seat[(unsigned short)ai_PokerState.winner]
                         .who->family,
                     ai_PokerState.winHand + 0x4266, ai_PokerState.pot);
        io_PrintText((intptr_t)text);
        break;
      case 11:
        if (d2_ClickId != -1) {
          if (ai_PokerUi.buttons[3] == d2_PointerObj)
            sv_PopRequest = 1;
        }
        break;
      }
    } while (sv_RunFrame(ai_PokerGame, 0x777c7) != 0);
    ai_ClosePokerWindow();
    return 1;
  } else {
    form = d2_OpenForm(0, 0, "Misc\\Messagebox");
    if (form == 0)
      return 0;
    d2_CentreViewWindows(ai_PokerUi.window);
    txt_Format(text, TXT_MN_KARTENSPIEL_INTRO_NO_OPPONENT,
               TXT_MN_KARTENSPIEL_INTRO);
    io_PrintText((intptr_t)text);
    while (sv_RunFrame(ai_PokerGame, 0x777c7) != 0) {
      if (dm_L.rup != 0 || kb_Down[1] != 0)
        sv_PopRequest = 1;
    }
    d2_CloseView(form);
    return 0;
  }
}
/* 0x5dadf0, builds the panel of one poker seat (445 B): seat 0 is the player, 1 and 2 the opponents; n the number of
   cards to show, cards the seat's card array (ai_PokerState.seat[seat].card, indices into the deck). The panel's window
   (ai_PokerUi.panel[seat].win) becomes the current one and its text is cleared; the seat's title and names are printed
   with "%s %s %s" (the title text txt_Ptrs[TXT_TITEL_MAENNLICH + 10 * female + title], the first and the family name) into a centred
   label (font 0x54) at the window's top; the character's picture (the player's own, or the seat's model) is placed left
   of the cards. Then each of the n cards becomes a picture object 0x20 apart, stored in the panel's slot i: the card
   back (picture 0x775 + ai_CardBack) when the seat has folded (foldedAt >= 0), or while an opponent's first two
   cards are shown at the end of the game (winner 4); else the card's face (0x775 + the card index), and the player's
   first two cards are greyed (they are chosen for the exchange in phase 6). Void. Reasoned: the picture and text
   roles follow from the offsets (0x775 + index into d2_Pics, the label with the centred flag). */

void ai_PokerSeatPanel(int seat, int n, int *cards) {
  char text[0x100];
  AICHAR *who;
  int o, pic, x, w, h, i;

  d2_LastWindow = ai_PokerUi.panel[seat].win;
  io_PrintText((intptr_t)"$C");
  w = d2_WinsTbl[d2_LastWindow].w;
  h = d2_WinsTbl[d2_LastWindow].h;
  x = (w - 0xc4) / 2;
  who = ai_PokerState.seat[seat].who;
  sprintf(text, "%s %s %s",
          txt_Ptrs[(who->sex != 0 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                   who->level],
          who->first, who->family);
  o = d2_CreateWinText(0, 5, text, ai_PokerUi.panel[seat].win);
  d2_Objs_ptr[o].w = w;
  d2_Objs_ptr[o].centred = 1;
  d2_SetObjFont(o, 0x54);
  if (seat != 0) {
    pic = ai_PokerState.seat[seat].model;
    d2_WinOpenPic(x - 0x37, h / 2 - d2_Pics[pic].h / 2, pic,
                  ai_PokerUi.panel[seat].win);
  } else {
    pic = ai_Chars[ai_PlayerId].picture;
    d2_WinOpenPic(x - 0x37, h / 2 - d2_Pics[pic].h / 2, pic,
                  ai_PokerUi.panel[0].win);
  }
  for (i = 0; i < n; i++, x += 0x20) {
    if (ai_PokerState.seat[seat].foldedAt >= 0) {
      ai_PokerUi.panel[seat].slot[i] =
          d2_WinOpenPic(x, h / 2 - d2_Pics[ai_CardBack + 0x775].h / 2,
                        ai_CardBack + 0x775, ai_PokerUi.panel[seat].win);
    } else if (seat != 0 && i < 2 && ai_PokerState.winner == 4) {
      ai_PokerUi.panel[seat].slot[i] =
          d2_WinOpenPic(x, h / 2 - d2_Pics[ai_CardBack + 0x775].h / 2,
                        ai_CardBack + 0x775, ai_PokerUi.panel[seat].win);
    } else {
      ai_PokerUi.panel[seat].slot[i] =
          d2_WinOpenPic(x, h / 2 - d2_Pics[cards[i] + 0x775].h / 2,
                        cards[i] + 0x775, ai_PokerUi.panel[seat].win);
      if (seat == 0 && i < 2)
        d2_Objs_ptr[ai_PokerUi.panel[0].slot[i]].greyed = 1;
    }
  }
}
/* 0x5db110, the second poker window "Locations\\zigeuner\\poker2" (the poker hands table, opened by the fifth button of the poker
   table 0x5da030 with its view disabled; 2806 B of straight-line picture rows). Opens the form (-1: nothing), clears
   the pointer sprite, centres the view and shows the title text 0x423e; the form 3 gets a button row of one (the text
   0x4249) whose id ends the window; the form 4 gets a slider (sv_CreateScrollButtons, 0x35) in the form 2 window. In the form 2 the
   texts 0x4247 / 0x4248 are printed and the table of the eight poker hands (the texts 0x423f .. 0x4246, the hand names
   "Paar" .. "Royal Flush") is built straight-line: row i at y = 0xa0 + 0x6d * i has five card pictures 0x20 apart (x = 5,
   0x25, 0x45, 0x65, 0x85; the pictures 0x775 + n: the ones that make the hand are highlighted, the others greyed) and the
   hand's name as a centred text label at x = 0xcb, 0x29 below the row (font 0x54, as wide as the window less 0xd2). The
   window's content height is raised by 8, then the pump (this function, 0x777c7) waits for the right button or the button
   and closes the view. Void. Reasoned: the rows are read off the pictures and texts (the hand rows follow the text order
   0x423f .. 0x4246); which picture number is which card is not decoded. */

void ai_PokerWindow2(void) {
  int ids[1];
  int a, b, c;
  int form, win, o;
  int w;

  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\poker2");
  if (form == -1)
    return;
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 1);
  io_PrintText(TXT_MN_KARTENSPIEL_GEWINNPLAN_CAPTION);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 1,
               txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_BUTTON]);
  d2_SetForm(form, 2);
#ifdef DCP_TARGET_tl /* tl:0x5c9159: the width is read before the window is kept */
  w = d2_WinsTbl[d2_LastWindow].w - 0xd2;
  win = d2_LastWindow;
#else
  win = d2_LastWindow;
  w = d2_WinsTbl[d2_LastWindow].w - 0xd2;
#endif
  d2_SetForm(form, 4);
  sv_CreateScrollButtons(0, 0, d2_LastWindow, win, 0x35, &c, &b, &a);
  d2_SetForm(form, 2);
  io_PrintText(TXT_MN_KARTENSPIEL_GEWINNPLAN_GEWICHTUNG);
  io_PrintText(TXT_MN_KARTENSPIEL_GEWINNPLAN_KEIN_ENTRY);
  o = d2_WinOpenPic(0x5, 0xa0, 0x779, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0xa0, 0x77a, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0xa0, 0x77f, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_WinOpenPic(0x65, 0xa0, 0x784, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_WinOpenPic(0x85, 0xa0, 0x78a, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_CreateWinText(0xcb, 0xc9,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x10d, 0x779, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x10d, 0x77a, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x10d, 0x785, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x10d, 0x786, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x10d, 0x78a, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_CreateWinText(0xcb, 0x136,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 1],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x17a, 0x781, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x17a, 0x782, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x17a, 0x783, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x17a, 0x777, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_WinOpenPic(0x85, 0x17a, 0x77b, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_CreateWinText(0xcb, 0x1a3,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 2],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x1e7, 0x775, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x1e7, 0x77a, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x1e7, 0x77f, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x1e7, 0x782, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x1e7, 0x786, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_CreateWinText(0xcb, 0x210,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 3],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x254, 0x781, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x254, 0x782, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x254, 0x783, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x254, 0x789, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x254, 0x78a, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_CreateWinText(0xcb, 0x27d,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 4],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x2c1, 0x777, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x2c1, 0x77b, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x2c1, 0x783, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x2c1, 0x787, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x2c1, 0x78b, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_CreateWinText(0xcb, 0x2ea,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 5],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x32e, 0x789, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x32e, 0x78a, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x32e, 0x78b, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x32e, 0x78c, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x32e, 0x77b, d2_LastWindow);
  d2_Objs_ptr[o].greyed = 1;
  o = d2_CreateWinText(0xcb, 0x357,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 6],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  o = d2_WinOpenPic(0x5, 0x39b, 0x778, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x25, 0x39b, 0x77c, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x45, 0x39b, 0x780, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x65, 0x39b, 0x784, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_WinOpenPic(0x85, 0x39b, 0x788, d2_LastWindow);
  d2_Objs_ptr[o].highlighted = 1;
  o = d2_CreateWinText(0xcb, 0x3c4,
                       txt_Ptrs[TXT_MN_KARTENSPIEL_GEWINNPLAN_ENTRIES + 7],
                       d2_LastWindow);
  d2_Objs_ptr[o].w = w;
  d2_SetObjFont(o, 0x54);
  d2_ClickId = 1;
  d2_WinsTbl[d2_LastWindow].contentHeight += 8;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1 && d2_PointerObj == ids[0])
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_PokerWindow2, 0x777c7) != 0);
  d2_CloseView(form);
}
