/* contacts2: the functions 0x005d8080..0x005d9de0 of the original, split from menu
   unit 0x005d8080..0x005d9de0, named by guess; boundaries in decl/text.dcl */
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
#include "contacts2.h"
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
int util_Random(
    unsigned short
        n); /* 0x42ec00, tr.c (its two calls here store the result into AITIME.hour, a 16-bit field: the 16-bit declaration of the other units compiles the same) */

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
#pragma pack(push, 1)
typedef struct SAVESLOTVIEW { /* 0x220, one slot of the save / load window */
  unsigned char
      kind; /* +0x00, the slot kind (ls_SaveSlot for a registered save) */
  char pad01[3];
  int obj;            /* +0x04, the slot's caption text object, -1 = none */
  int win;            /* +0x08, the slot's child window, -1 = free */
  unsigned char used; /* +0x0c, 1: a filled slot, 0: an empty one */
  char pad0d[3];
  FILEREC
  req; /* +0x10, the request ai_RegisterSaveSlot copied: req.name the caption,
          req.title the save's title (the header's +0x9c) */
} SAVESLOTVIEW; /* 0x220 */
#pragma pack(pop)
extern D2INPUT d2_Inputs_arr[0x80];         /* 0xfa6020, d2.h */
extern int d2_FontHeight_val;               /* 0xf8f084, d2.h */
extern struct D2INPUT *d2_FocusedInput; /* 0x6ed9dc, d2.h: D2INPUT * */
int d2_WinCreateSlider(int x, int y, int pic, char *caption,
                       int win);       /* 0x46bf10, d2.h: D2OBJ *d2_Objs_ptr */
void d2_SetObjWidth(int obj, short w); /* 0x46c260, d2.h */
int d2_OpenInput(int x, int y, int w, int h,
                 unsigned char flags); /* 0x46a110 */
void d2_RemoveObj(int obj);            /* 0x46e710 */
void d2_SetObjMax(int obj, int v); /* 0x475f40 */
extern D2WIN d2_WinsTbl[]; /* 0xf8f120, d2.h: D2WIN d2_WinsTbl[0x61] */
int d2_CreateWindow(); /* 0x472390, d2.c; @original why: d2_CreateWindow is a K&R definition, the original's calls push movsx-promoted ints (byte-matched d2_CreateChildWindow) */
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
int cm_SendExSysMessage(unsigned char id, void *msg); /* 0x4c4db0, as in cm.h */
void ai_LeaveGameScreen(void);                        /* 0x5d6fa0, below */
int ai_HasQuicksavePlayer(void);                       /* 0x5d73e0, below */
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
extern INIT_LOD d3io_Lod; /* 0x5fbf78 */
extern D2SURF *d2_ScreenSurf; /* 0x6ed924, d2.h */
int d2_LockSurface(
    D2SURF *surf); /* 0x479020, d2.h: locks the surface (pixels in bits) */
int d2_UnlockSurface(D2SURF *surf);   /* 0x4790e0, d2.h */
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

/* dcp unit split: the definitions of menu the functions of contacts2 use */
void ai_LeaveGameScreen(void);
int ai_HasQuicksavePlayer(void);

/* 0x5d8080, the tailor chat request window "locations\schneider\plausch" 0x62dbf8 (733 B, a
   Ghidra-missed start; the contact prompt 0x5d8360 opens it through 0x5c1130): the window lists the
   character with the most unclaimed graveyard evidence records (gv_FindAccused, up to the building
   skill 0x5092e0 + 1 record ids) and prints its name (the request id word, the count). A click on
   the list marks those records executed for the player (message 0x24, cm_SendProofExecuted), clears the
   +0x194 value of the player and of the request handle (message 0x5a, cm_SendMoneyDelta) and sends the
   event texts 0x422f / (for the request kinds 6 / 7) 0x4230 + "_NACHRICHTEN_NEU_15"; without a
   found character only the request handle is cleared. The mouse event 0x14673a0 / the answer
   0xf8a668 == 1 sets sv_PopRequest 1, a click on the control (d2_PointerObj == obj) 3. The pump
   0x5309a0 (this function, 0x67fff) ends with 0x4758f0 (wnd). Void. */
void ai_TailorChatWindow(AICHAR *req, int n) {
  AICHAR *rec;
  int count;
  int obj;
  AICHAR *found;
  int ids[4];      /* the record ids the query fills (its max is 4) */
  char buf[0x400]; /* both event texts are built here, one after the other */
  int limit;
  int wnd;
  int pump;
  int i;

  rec = &ai_Chars[ai_PlayerId];
  wnd = d2_OpenForm(0, 0, "locations\\schneider\\plausch");
  found = gv_FindAccused(&ai_Chars[ai_PlayerId], 4, ids, &count);
  if (ai_PlayerBuilding != 0)
    limit = gm_BuildingSkill(ai_PlayerBuilding, 0x24, 1);
  else
    limit = 1;
  if (count >= limit + 1)
    count = limit + 1;
  sv_FitForm(d2_GetViewWin(wnd, 0));
  d2_CentreViewWindows(wnd);
  sv_ReleaseNamePlates();
  d2_SetForm(wnd, 1);
  io_PrintText(TXT_MN_PLAUSCH_HALTEN_UEBERSCHRIFT);
  io_PrintText(TXT_MN_PLAUSCH_HALTEN_ACTION, req->id, count,
               TXT_MN_PLAUSCH_HALTEN_BEWEISE, req->id, 1);
  d2_SetForm(wnd, 2);
  obj = d2_GetWinObj(
      wnd, 2, io_PrintText((intptr_t)"%ia[%s]$N", TXT_MN_PLAUSCH_HALTEN_CMD));
  io_PrintText((intptr_t)"%in[%s]", TXT_MN_PLAUSCH_HALTEN_CMD + 1);
  if (found == 0 || count == 0)
    d2_SetObjEnabled(obj, 0);
  pump = sv_RunFrame(ai_TailorChatWindow, 0x67fff);
  while (pump != 0) {
    if (dm_L.rup != 0 || d2_ClickId == 1)
      sv_PopRequest = 1;
    if (d2_ClickId != -1 && d2_PointerObj == obj) {
      if (found != 0) {
        for (i = 0; i < count; i++)
          cm_SendProofExecuted(ids[i], ai_Chars[ai_PlayerId].netId);
        cm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -1);
        cm_SendMoneyDelta(req->netId, -1);
        cm_SendSetField(rec->netId, 0x1cc, 4, 0x20000, 0);
        txt_Format(buf, TXT_MN_PLAUSCH_HALTEN_EVENT_SPIELER, req->id);
        he_ShowNews(ai_Chars[ai_PlayerId].netId, -1, buf, 0, 0x5ec, 0);
        if (req->kind == 6 || req->kind == 7) {
          txt_Format(buf, TXT_MN_PLAUSCH_HALTEN_EVENT_OPFER, ai_PlayerId, 1);
          he_ShowNews(req->netId, -1, buf, 0, 0x5ec, "_NACHRICHTEN_NEU_15");
        }
        sv_PopRequest = 3;
      } else {
        cm_SendMoneyDelta(req->netId, -1);
        sv_PopRequest = 3;
      }
    }
    pump = sv_RunFrame(ai_TailorChatWindow, 0x67fff);
  }
  d2_CloseView(wnd);
}

/* 0x5d8360, the tailor contact prompt (198 B), reached from the production-building contact
   listener 0x5d8420 (its contact_PLAUSCH branch): when the character's flags1cc (+0x1cc of
   ai_Chars[ai_PlayerId]) has bit 0x20000, the message box 0x521150 shows TXT_MN_PLAUSCH_HALTEN_BEREITS_ANGEWENDET
   (flags 4) and the function returns. Otherwise sv_CheckMoney (the character, 1) asks whether its
   money covers the chat; when it does, a D3_ZEROed request record (0x50 bytes: +0 = 1, +4 = 0x400,
   +0x10 = 6) goes through the amount menu ai_AmountMenu (the caption TXT_MN_PLAUSCH_HALTEN_2D_AUSWAHL,
   "" as the second text, the callback ai_TailorChatWindow). Ends with the camera follow
   sv_CameraFollow. Void; the two arguments the contact dispatch passes are not read. */
void ai_TailorContact(AIBLD *building, AIOBJ *arg) {
  AMOUNTCFG req;

  if ((ai_Chars[ai_PlayerId].flags1cc & 0x20000) != 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_PLAUSCH_HALTEN_BEREITS_ANGEWENDET],
                  4);
    return;
  }
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 1) != 0) {
    D3_ZERO(&req, sizeof(req));
    req.flags = 1;
    req.mode = 0x400;
    req.kind = 6;
    /* clang-format off */
    ai_AmountMenu(&req, txt_Ptrs[TXT_MN_PLAUSCH_HALTEN_2D_AUSWAHL], "", (int (*)(AICHAR *, int))ai_TailorChatWindow);  /* @original: a
                                       void window as the int pick callback; the menu tests whatever eax holds */
    /* clang-format on */
  }
  sv_CameraFollow();
}

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_TailorContact and ai_ProductionContact) are ours, the
   minimum that has the fitted key (304, 28): 40 stores through p, 28 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_contacts2_1(int *p, int a) {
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
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  p[37] = a;
  p[38] = a;
  p[39] = a;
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
  gm_GoodBld[13] = a;
  gm_GoodBld[14] = a;
  gm_GoodBld[15] = a;
  gm_GoodBld[16] = a;
  gm_GoodBld[17] = a;
  gm_GoodBld[18] = a;
  gm_GoodBld[19] = a;
  gm_GoodBld[20] = a;
  gm_GoodBld[21] = a;
  gm_GoodBld[22] = a;
  gm_GoodBld[23] = a;
  gm_GoodBld[24] = a;
  gm_GoodBld[25] = a;
  gm_GoodBld[26] = a;
  gm_GoodBld[27] = a;
}
#endif
/* 0x5d8420, the contact listener of the production buildings (429 B): building the building record,
   arg the caller's argument. The contacts 0x52e1c0 are created on the flags 0x6f231c: bit 0x200
   -> contact_PRODUKTION_SCHNEIDER 0x62dc48 (0x144aa84, 0x13), contact_ROHSTOFFE_SUCHEN_SCHNEIDER
   0x62dc24 (0x14401b4, 0x16) and contact_PLAUSCH 0x62dc14 (0x144aa58, 0xc); bit 0x400 ->
   contact_LAGER, contact_TRANSPORT, ob_PERSONALBUCH, ob_MEISTERBRIEF. The click 0x6f22e4 dispatches:
   LAGER -> 0x5b26b0 (param_1, the dword +0x5d), SCHNEIDER -> 0x58bd60 (param_1), TRANSPORT ->
   0x5af1a0 (param_1), PERSONALBUCH -> 0x5aab80 (param_1, "ob_PERSONALBUCH"), MEISTERBRIEF ->
   0x5c3200 (param_1), ROHSTOFFE -> 0x595480 (param_1, param_2), PLAUSCH -> 0x5d8360. Then
   0x58f510 (param_1). The pump 0x5309a0 (0x5d8420, 0x67fff) runs between 0x52e190 calls. */
void ai_ProductionContact(AIBLD *building, AIOBJ *arg) {
  D3OBJECT *lager, *schn, *trans, *personal, *meister, *roh, *plausch;
  int pump;
  D3OBJECT *click;

  lager = 0;
  schn = 0;
  trans = 0;
  personal = 0;
  meister = 0;
  roh = 0;
  plausch = 0;
  sv_ReleaseNamePlates();
  pump = sv_RunFrame(ai_ProductionContact, 0x67fff);
  while (pump != 0) {
    if ((ai_BuildingPerms & 0x200) != 0) {
      schn = sv_RegisterNamePlate(
          "contact_PRODUKTION_SCHNEIDER",
          txt_Ptrs[TXT_HILFE_CONTACT_PRODUKTION_SCHNEIDER], 0x13);
      roh = sv_RegisterNamePlate("contact_ROHSTOFFE_SUCHEN_SCHNEIDER",
                                 txt_Ptrs[TXT_MN_KRAEUTER_INFOZEILE], 0x16);
      plausch = sv_RegisterNamePlate(
          "contact_PLAUSCH", txt_Ptrs[TXT_MN_PLAUSCH_HALTEN_INFOZEILE], 0xc);
    }
    if ((ai_BuildingPerms & 0x400) != 0) {
      lager = sv_RegisterNamePlate("contact_LAGER",
                                   txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      trans = sv_RegisterNamePlate("contact_TRANSPORT",
                                   txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
      personal = sv_RegisterNamePlate("ob_PERSONALBUCH",
                                      txt_Ptrs[TXT_OBJ_PERSONALBUCH_NAME], 0xc);
      meister = sv_RegisterNamePlate("ob_MEISTERBRIEF",
                                     txt_Ptrs[TXT_OBJ_MEISTERBRIEF_NAME], 0x16);
    }
    if ((click = ai_ClickedObject) != 0) {
      if (click == lager) {
        ai_StorageWindow(building, building->objList);
      } else if (click == schn) {
        ai_ProductionWindow(building);
      } else if (click == trans) {
        ai_OpenTransport(building);
      } else if (click == personal) {
        ai_PersonnelBook(building, "ob_PERSONALBUCH");
      } else if (click == meister) {
        ai_MasterLetterWindow(building);
      } else if (click == roh) {
        ai_TradeSearchWindow(building, arg);
      } else if (click == plausch) {
        ai_TailorContact(building, arg);
      }
    }
    ai_MarketContact(building);
    pump = sv_RunFrame(ai_ProductionContact, 0x67fff);
  }
  sv_ReleaseNamePlates();
}

extern struct D2PIC *d2_Pics; /* 0x6ed918, d2.h: D2PIC * */

/* 0x5d85e0, the gypsy blood revenge window "Locations\zigeuner\blutrache" 0x62dc68 (1709 B); the building is the
   gypsy house. When the player's status bit 8 (+0x1cc of its record) is set the green message box 0x41b2 / 0x41b3 is shown
   and the window ends. Otherwise the form is opened and five rows are laid out in a pentagon (the top row at the middle,
   the others at thirds of the width, the rows of the list ai_AmountRow). Row 0 is the avenger (the first record), rows 1 .. 4
   are the chosen targets: each is picked with the special-amount menu ai_AmountMenu (a config of 0x14 dwords: +0 = 1, +4 =
   0x400, +8 / +0xc the 64-bit filter 0x1a7fdfbb6, +0x10 = 6, +0x14 = 2, +0x1c the character ids of the other rows, 0xffff for
   an empty one). The price of the revenge is the sum over the rows of the level of the record's office / 3 + 2 (row 0 and
   empty rows cost nothing), shown through the texts "$C" and 0x41b6. Every 0x8c ms the rows are refreshed: a record that is no
   longer in use or whose net id changed is dropped. The first button of the row (ids[0]) confirms when the player can pay
   (sv_CheckMoney): the avenger's text 0x41bf, the relation of every target to the avenger drops by 50 + 50 * the mix of
   the two (gm_Mix, cm_SendRelations), the price is paid (gm_SendMoneyDelta), the power bit 8 of +0x1cc is set (cm_SendSetField) and the
   delivery text for the chosen targets is made (ai_GypsyDeliveryText) and shown (0x41b9 with 0x41b2); the second button and
   the right mouse button leave. The pump ends with d2_CloseView and the camera follow; a refused window
   returns right after the green box. */
void ai_BloodRevengeWindow(AIBLD *building) {
  char msg[0x800];
  LCAMOUNTROW rows[5];
  AMOUNTCFG cfg;     /* the config of the amount menu */
  int sel[5];        /* the net id of the record in each row (-1 empty) */
  AICHAR *chosen[4]; /* the chosen records */
  int ids[2];        /* the two buttons the row of buttons creates */
  int tick, refresh, form, total;
  unsigned short *idp;
  LCAMOUNTROW *row;
  int n, i, k, r;

  refresh = 1;
  memset(rows, 0, sizeof(rows));
  memset(sel, 0xff, sizeof(sel));
  total = 0;
  tick = 0;
  if (ai_Chars[ai_PlayerId].flags1cc & 8) {
    sv_MessageBoxGreen((intptr_t)txt_Ptrs[TXT_MN_BLUTRACHE_UEBERSCHRIFT],
                       (intptr_t)txt_Ptrs[TXT_MN_BLUTRACHE_BEREITS_ANGEWENDET],
                       0);
    return;
  }
  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\blutrache");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 1);
  rows[0].x = (d2_WinsTbl[d2_LastWindow].w - d2_Pics[0x5da].w) / 2;
  rows[0].y = 0x1e;
  rows[1].x = (d2_WinsTbl[d2_LastWindow].w - d2_Pics[0x5da].w) / 3 - 10;
  rows[1].y = 0x7d;
  rows[2].x = (d2_WinsTbl[d2_LastWindow].w - d2_Pics[0x5da].w) * 2 / 3 + 10;
  rows[2].y = 0x7d;
  rows[3].x = (d2_WinsTbl[d2_LastWindow].w - d2_Pics[0x5da].w) / 3 - 100;
  rows[3].y = 0xdc;
  rows[4].x = (d2_WinsTbl[d2_LastWindow].w - d2_Pics[0x5da].w) * 2 / 3 + 100;
  rows[4].y = 0xdc;
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_MN_BLUTRACHE_CMD],
               txt_Ptrs[TXT_MN_BLUTRACHE_CMD + 1]);
  do {
    if (refresh != 0) {
      n = gm_BathObjectCount(building) + 1;
      tick = d3_Time;
      refresh = 0;
      d2_SetForm(form, 1);
      io_PrintText((intptr_t)"$C");
      io_PrintText(TXT_MN_BLUTRACHE_UEBERSCHRIFT);
      total = 0;
      for (i = 0; i < 5; i++) {
        row = &rows[i];
        if (i >= n) {
          row->rec = 0;
          sel[i] = -1;
        }
        ai_AmountRowStatus(row);
        ai_AmountRow(row->x, row->y, d2_LastWindow, 0x54, row, 1);
        if (i < n) {
          d2_SetObjEnabled(row->ctl[0], 1);
          d2_Objs_ptr[row->ctl[0]].interactive = 1;
          d2_Objs_ptr[row->ctl[0]].style = 3;
          d2_Objs_ptr[row->ctl[0]].user = row->rec;
          d2_Objs_ptr[row->ctl[0]].greyed = 0;
        } else {
          d2_Objs_ptr[row->ctl[0]].greyed = 1;
        }
        if (row->rec == 0 || i == 0) {
          r = 0;
        } else {
          r = amt_GetKindLevel(row->rec->officeKind);
          r = r / 3 + 2;
        }
        total += r;
      }
      d2_SetForm(form, 2);
      io_PrintText((intptr_t)"$C", total);
      io_PrintText(TXT_MN_BLUTRACHE_APCOST, total);
      d2_SetObjEnabled(ids[0], rows[0].rec != 0 && total != 0);
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ids[0]) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], total) == 1) {
          AICHAR *av = rows[0].rec;

          txt_Format(msg, TXT_MN_BLUTRACHE_EVENT_TAETER, av->id);
          k = 0;
          for (i = 1; i < 5; i++) {
            if (rows[i].rec != 0) {
              r = 0x32 - (int)(gm_Mix(&ai_Chars[ai_PlayerId], rows[i].rec, 4) *
                               -50.0f);
              cm_SendRelations(rows[0].rec->id, rows[i].rec->id, -r, 1);
              chosen[k] = rows[i].rec;
              k++;
            }
          }
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -total);
          cm_SendSetField(ai_Chars[ai_PlayerId].netId, 0x1cc, 4, 8, 0);
          ai_GypsyDeliveryText(av, k, chosen);
          txt_Format(msg, TXT_MN_BLUTRACHE_EVENT,
                     TXT_MN_BLUTRACHE_UEBERSCHRIFT);
          sv_MessageBox((intptr_t)msg, 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == ids[1]) {
        sv_PopRequest = 1;
      } else {
        for (i = 0; i < 5; i++) {
          if (d2_PointerObj == rows[i].ctl[0]) {
            memset(&cfg, 0, sizeof(cfg));
            for (k = 0, idp = cfg.ids; k < 5; k++) {
              if (k != i) {
                *idp = rows[k].rec != 0 ? rows[k].rec->id : 0xffff;
                idp++;
              }
            }
            cfg.classMask[0] = (unsigned int)gypsyFilter;
            cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
            cfg.option14 = 2;
            cfg.flags = 1;
            cfg.mode = 0x400;
            cfg.kind = 6;
            rows[i].rec = ai_AmountMenu(
                &cfg, txt_Ptrs[TXT_MN_BLUTRACHE_2D_AUSWAHL_OPFER + (i != 0)], 0,
                0);
            sel[i] = rows[i].rec != 0 ? rows[i].rec->netId : -1;
            refresh = 1;
            break;
          }
        }
      }
    } else if (d3_Time > (unsigned)(tick + 0x8c)) {
      for (i = 0; i < 5; i++) {
        if (rows[i].rec != 0 && (rows[i].rec->id == 0xffff ||
                                 rows[i].rec->netId != (unsigned)sel[i])) {
          rows[i].rec = 0;
          sel[i] = -1;
        }
      }
      refresh = 1;
    }
  } while (sv_RunFrame(ai_BloodRevengeWindow, 0x677c7) != 0);
  d2_CloseView(form);
  sv_CameraFollow();
}
/* batch 3: the gypsy / poker / particle stretch 0x5d8c90 .. 0x5dd3e0 */
struct AITIME;
unsigned short ai_PokerStep();
float ai_NormalizeEffectScale(float x);

/* 0x5d8c90, the "Fluch wirken" (curse) window "Locations\zigeuner\blutrache" 0x62dc68 (905 B): the building is the
   gypsy house. When the player's status bit 0x10 (+0x1cc of its record) is set the voice "RAUSWURF" is played and the green
   message box 0x41c1 / 0x41c2 refuses. Otherwise the target is chosen with the special-amount menu ai_AmountMenu (the same
   config as the blood revenge window: +0 = 1, +4 = 0x400, +8 / +0xc the filter 0x1a7fdfbb6, +0x10 = 6, the id list from +0x1c all
   0xffff); no target ends the window. The form shows a slider (0 .. 5 at first, then 0 .. the limit gm_CurseObjectCount - 1) with
   the six strength names 0x41ca .. 0x41cf and the two buttons 0x41d8 / 0x41d9. Each pass the strength v is clamped to the limit,
   the texts 0x41d0 + v (with the target's id), 0x41d6 / 0x41c1 / 0x41c4 + v and, for a building of another owner, the price
   max (v, 1) * 32000 (0x41d7) are shown. The right mouse button and the second button leave; the first button curses when the
   player has the goods (sv_CheckGoodAmount): the status bit 0x10 is set (cm_SendSetField), another owner is paid the price
   (cm_SendMoveGoodsUnchecked), the message 0x9d (arg 0 = the strength, arg 2 = the target's net id, the game time, flags 2) is sent
   (cm_SendLongMessage), the voice "_WAHRSAGERIN_FLUCH_0<v>" is played and the text 0x41da is shown. The pump ends with
   d2_CloseView and the camera follow. */
void ai_CurseWindow(AIBLD *building) {
  AMOUNTCFG cfg; /* the config of the amount menu */
  int ids[2];    /* the two buttons */
  int slider, form;
  AICHAR *target;
  int limit, v;

  if (ai_Chars[ai_PlayerId].flags1cc & 0x10) {
    snd_PlayVoice(-7, 0, "RAUSWURF", -1);
    sv_MessageBoxGreen(
        (intptr_t)txt_Ptrs[TXT_MN_FLUCH_WIRKEN_UEBERSCHRIFT],
        (intptr_t)txt_Ptrs[TXT_MN_FLUCH_WIRKEN_BEREITS_ANGEWENDET], 0);
    return;
  }
  memset(&cfg, 0, sizeof(cfg));
  memset(cfg.ids, 0xff, sizeof(cfg.ids));
  cfg.flags = 1;
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  target = ai_AmountMenu(&cfg, txt_Ptrs[TXT_MN_FLUCH_WIRKEN_2D_AUSWAHL], 0, 0);
  if (target == 0) {
    sv_CameraFollow();
    return;
  }
  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\blutrache");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 2);
  slider = d2_WinOpenSlider(0x57, 7, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  d2_SetObjValue(slider, 0, 5, 0, 1);
  d2_SetList(slider, 6, txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER],
             txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER + 1],
             txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER + 2],
             txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER + 3],
             txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER + 4],
             txt_Ptrs[TXT_MN_FLUCH_WIRKEN_FLUECHE_SLIDER + 5]);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2,
               txt_Ptrs[TXT_MN_FLUCH_WIRKEN_CMD_FLUCH],
               txt_Ptrs[TXT_MN_FLUCH_WIRKEN_CMD_FLUCH + 1]);
  do {
    char text[0x200];

    limit = gm_CurseObjectCount(building) - 1;
    v = d2_GetObjValue(slider);
    if (v >= limit)
      v = limit;
    d2_SetObjValue(slider, 0, limit, v, 1);
    txt_Format(text, v + TXT_MN_FLUCH_WIRKEN_FLUECHE_TEXT, target->id);
    d2_SetForm(form, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_FLUCH_WIRKEN_FLUCH_MENUE,
                 TXT_MN_FLUCH_WIRKEN_UEBERSCHRIFT,
                 v + TXT_MN_FLUCH_WIRKEN_FLUECHE_HEAD, text);
    if (ai_PlayerId != building->owner)
      io_PrintText(TXT_MN_FLUCH_WIRKEN_FLUCH_MENUE + 1,
                   (v > 1 ? v : 1) * 32000);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ids[0]) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], v, ai_OwnPlayer) != 0) {
          char name[100];
          AIMSG msg;

          cm_SendSetField(ai_Chars[ai_PlayerId].netId, 0x1cc, 4, 0x10, 0);
          if (ai_PlayerId != building->owner)
            cm_SendMoveGoodsUnchecked(-1, ai_Chars[ai_PlayerId].netId,
                                      ai_OwnPlayer, (v > 1 ? v : 1) * 32000);
          memset(&msg, 0, sizeof(msg));
          msg.type = 0x9d;
          msg.fromId = -1;
          msg.flags = 2;
          msg.arg[0] = v;
          msg.to = ai_Chars[ai_PlayerId].netId;
          memcpy(&msg.time, &ai_Time_rec, sizeof(AITIME));
          msg.arg[1] = target->netId;
          cm_SendLongMessage(&msg);
          txt_Format(text, TXT_MN_FLUCH_WIRKEN_EVENT, 0x41c1);
          sprintf(name, "_WAHRSAGERIN_FLUCH_0%d", v);
          snd_PlayVoice(-7, 0, name, -1);
          sv_MessageBox((intptr_t)text, 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == ids[1]) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CurseWindow, 0x677c7) != 0);
  d2_CloseView(form);
  sv_CameraFollow();
}
/* 0x5d90e0, the curse target picker "Locations\zigeuner\blutrache" (1216 B): the building is the gypsy house. A clock is
   made for the next day (the game time + 24 hours, the hour 21 + a random 0 / 1, the minute 0). The form has two sliders: the
   share (progress of a running curse, 0 .. 100, drawn as a wide bar at the top) and the victim (0 .. gm_CurseTargetCount - 1,
   the strength of the new curse) and two buttons 0x41f6 / 0x41f7. Every 0x8c ms or when the victim value changes the state is
   rebuilt: with no running curse (ai_FindCurseEvent of the building is 0) the clock is made again, the share bar goes back to 0
   and the text 0x41f5 shows the strength class (2 for a value below 4, 3 for 4 .. 6, 4 above) with the victim name 0x41fb + the
   value and the due clock; with a running curse the clock is its due time (two hours later while it is not yet done), the share
   is the minutes from its start to now over those to the due time (at most 1, times 100) and the text 0x41f8 (the victim
   0x41fb + its id) or 0x41f9 (done) is shown. The buttons are enabled and the victim slider is used only without a running
   curse, the share bar only with one. The right mouse button and the second button leave; the first button pays the class
   (sv_CheckMoney, gm_SendMoneyDelta) and sends the message 0xa0 (the building id, the game time, arg 0 = the strength,
   flags 2) with cm_SendLongMessage. The pump ends with d2_CloseView and the camera follow. */

void ai_CurseTargetWindow(AIBLD *building) {
  AIMSG msg;
  AITIME when;
  int ids[2]; /* the two buttons */
  int share, victim, form;
  int value, cls;
  unsigned tick;
  AIJOB *ev;
  int elapsed, total;

  tick = 0;
  cls = 2;
  value = 0;
  memcpy(&when, &ai_Time_rec, sizeof(AITIME));
  gm_AddTime(&when, 0x18, 0, 0);
  when.hour = util_Random(cls) + 0x15;
  when.min = 0;
  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\blutrache");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 2);
  share = d2_WinOpenSlider((d2_LastWindowPtr->w - 300) / 2, 10, 300, 0, 100,
                           0x75, 0x42, d2_LastWindow);
  d2_SetObjValue(share, 0, 100, 0);
  d2_SetForm(form, 2);
  victim = d2_WinOpenSlider(0x57, 7, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  gm_CurseTargetCount(building);
  d2_SetObjValue(victim, 0, gm_CurseTargetCount(building) - 1, 0, 1);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_MN_THEATERSTUECK_CMD],
               txt_Ptrs[TXT_MN_THEATERSTUECK_CMD + 1]);
  do {
    if (d3_Time > tick + 0x8c || d2_GetObjValue(victim) != value) {
      tick = d3_Time;
      ev = ai_FindCurseEvent(building);
      if (ev != 0) {
        when = ev->end;
        when.hour += ev->stage ? 0 : 2;
        elapsed = gm_MinutesBetween(&ev->start, &ai_Time_rec);
        total = gm_MinutesBetween(&ev->start, &when);
        d2_SetObjValue(share, 0, 100,
                       (int)(min((float)elapsed / total, 1.0f) * 100.0f));
      } else {
        memcpy(&when, &ai_Time_rec, sizeof(AITIME));
        gm_AddTime(&when, 0x18, 0, 0);
        when.hour = util_Random(2) + 0x15;
        when.min = 0;
        d2_SetObjValue(share, 0, 100, 0);
      }
      d2_SetForm(form, 1);
      io_PrintText((intptr_t)"$C");
      if (ev != 0) {
        if (ev->stage == 0)
          io_PrintText(TXT_MN_THEATERSTUECK_BEREITS_ANGEWENDET,
                       TXT_MN_THEATERSTUECK_UEBERSCHRIFT,
                       ev->trialCaseLevel + TXT_MN_THEATERSTUECK_HEAD, &when);
        else
          io_PrintText(TXT_MN_THEATERSTUECK_BEREITS_ANGEWENDET + 1,
                       TXT_MN_THEATERSTUECK_UEBERSCHRIFT);
      } else {
        value = d2_GetObjValue(victim);
        if (value < 4)
          cls = 2;
        else
          cls = (value >= 7) + 3;
        io_PrintText(TXT_MN_THEATERSTUECK_MENUE,
                     TXT_MN_THEATERSTUECK_UEBERSCHRIFT, cls,
                     value + TXT_MN_THEATERSTUECK_HEAD, &when);
      }
      d2_SetObjEnabled(ids[0], ev == 0);
      d2_SetObjEnabled(ids[1], ev == 0);
      d2_SetForm(form, 2);
      d2_EnableObject(share, ev != 0);
      d2_EnableObject(victim, ev == 0);
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ids[0]) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], cls) == 1) {
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -cls);
          memset(&msg, 0, sizeof(msg));
          msg.type = 0xa0;
          msg.flags = 2;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.fromId = building->id;
          memcpy(&msg.time, &ai_Time_rec, sizeof(AITIME));
          msg.arg[0] = value;
          cm_SendLongMessage(&msg);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == ids[1]) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CurseTargetWindow, 0x677c7) != 0);
  d2_CloseView(form);
  sv_CameraFollow();
}
/* 0x5d95a0, the "Ehrerbietung" (homage) window "Locations\zigeuner\blutrache" (745 B): the building is the gypsy house.
   A building without an owner (owner 0xffff) ends it at once (camera follow). When the player's status bit 0x20 (+0x1cc of
   its record) is set the green message box 0x4207 / 0x4208 refuses. Otherwise the person to honour is chosen with the
   special-amount menu ai_AmountMenu (the config of the other gypsy windows, the text 0x4209; none ends the window) and the form
   shows a slider (the gift, 2 .. 8, starting at 2) and the two buttons 0x420c / 0x420d. Each pass the gift value v is read
   and the text 0x420a (the person's id, v) is shown. The right mouse button and the second button leave; the first button
   pays when the player has the money (sv_CheckMoney of v): the status bit 0x20 is set (cm_SendSetField), v is paid
   (gm_SendMoneyDelta) and the person's relation to the player rises by v * 5 (cm_SendRelations); a player character (kind 6 / 7)
   gets the news 0x420e ("_NACHRICHTEN_ZIGEUNER_04", channel 0x5f0) with the id of the player (he_ShowNews). The pump ends
   with d2_CloseView and the camera follow. */

void ai_HomageWindow(AIBLD *building) {
  char text[0x400];
  AMOUNTCFG cfg; /* the config of the amount menu */
  int ids[2];    /* the two buttons */
  int slider, form;
  AICHAR *target;
  int value;

  if (building->owner == 0xffff) {
    sv_CameraFollow();
    return;
  }
  if (ai_Chars[ai_PlayerId].flags1cc & 0x20) {
    sv_MessageBoxGreen(
        (intptr_t)txt_Ptrs[TXT_MN_EHRERBIETUNG_UEBERSCHRIFT],
        (intptr_t)txt_Ptrs[TXT_MN_EHRERBIETUNG_BEREITS_ANGEWENDET], 0);
    return;
  }
  memset(&cfg, 0, sizeof(cfg));
  memset(cfg.ids, 0xff, sizeof(cfg.ids));
  cfg.flags = 1;
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  target = ai_AmountMenu(&cfg, txt_Ptrs[TXT_MN_EHRERBIETUNG_2D_AUSWAHL], 0, 0);
  if (target == 0) {
    sv_CameraFollow();
    return;
  }
  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\blutrache");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 2);
  slider = d2_WinOpenSlider(0x57, 7, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  d2_SetObjValue(slider, 2, 8, 2, 1);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_MN_EHRERBIETUNG_CMD],
               txt_Ptrs[TXT_MN_EHRERBIETUNG_CMD + 1]);
  do {
    value = d2_GetObjValue(slider);
    d2_SetForm(form, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_EHRERBIETUNG_ACTION, TXT_MN_EHRERBIETUNG_UEBERSCHRIFT,
                 target->id, value);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ids[0]) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], value) == 1) {
          cm_SendSetField(ai_Chars[ai_PlayerId].netId, 0x1cc, 4, 0x20, 0);
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -value);
          cm_SendRelations(ai_Chars[ai_PlayerId].netId, target->netId,
                           value * 5, 1);
          if (target->kind == 6 || target->kind == 7) {
            txt_Format(text, TXT_MN_EHRERBIETUNG_EVENT_OPFER, ai_PlayerId);
            he_ShowNews(target->netId, -1, text, 0, 0x5f0,
                        "_NACHRICHTEN_ZIGEUNER_04");
          }
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == ids[1]) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_HomageWindow, 0x677c7) != 0);
  d2_CloseView(form);
  sv_CameraFollow();
}
/* 0x5d9890, the gypsy group window "Locations\zigeuner\blutrache" form (661 B): the building is the gypsy house.
   Opens the form (the player bar sv_OpenPlayerBar first), shows the texts 0x41e7 / 0x41e6 / 0xed6 and a row of two buttons
   (txt_Ptrs[TXT_MN_BETTELN_CMD] / [0x41e9]). The right mouse button and the second button leave; the first button collects up to four
   characters of the group selection (flag +0x188, ai_Selected): none shows the message box txt_Ptrs[TXT_MN_BETTELN_NIEMAND_SELEKTIERT], otherwise the long message
   0xa1 (flags 1) is sent (cm_SendLongMessage) with the sender (the player's net id), the building id, the game clock and the net
   ids of the collected characters; the window then ends. The pump ends with d2_CloseView, the player bar close and the camera
   follow. Reasoned: the name and the purpose follow from the message contents (the building id, the clock, the chosen players),
   the form is the one the other gypsy windows use; message 0xa1 is not read at its receiver. Body read whole
   against the disassembly. */

void ai_GypsyBeggingWindow(AIBLD *building) {
  AIMSG msg;
  int chosen[4]; /* the indices of the collected characters */
  int ids[2];    /* the two buttons */
  int form, count, i;

  sv_OpenPlayerBar(building, 0);
  form = d2_OpenForm(0, 0, "Locations\\zigeuner\\blutrache");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_MN_BETTELN_MENUE, TXT_MN_BETTELN_UEBERSCHRIFT, 0xed6);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_MN_BETTELN_CMD],
               txt_Ptrs[TXT_MN_BETTELN_CMD + 1]);
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ids[0]) {
        count = 0;
        for (i = 0; i < 768 && count < 4; i++) {
          if (ai_Chars[i].selected != 0) {
            chosen[count] = i;
            count++;
          }
        }
        if (count != 0) {
          memset(&msg, 0, sizeof(msg));
          msg.type = 0xa1;
          msg.flags = 1;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.fromId = building->id;
          memcpy(&msg.time, &ai_Time_rec, sizeof(AITIME));
          for (i = 0; i < count; i++)
            msg.ids[i] = ai_Chars[chosen[i]].netId;
          cm_SendLongMessage(&msg);
          sv_PopRequest = 1;
        } else {
          sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_BETTELN_NIEMAND_SELEKTIERT],
                        0);
        }
      } else if (d2_PointerObj == ids[1]) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_GypsyBeggingWindow, 0x677c7) != 0);
  d2_CloseView(form);
  sv_ClosePlayerBar();
  sv_ClearSelection();
  sv_CameraFollow();
}
/* 0x5d9a80, the gypsy contact listener (97 B): building the gypsy building. contact_BLUTRACHE
   0x62dce0 (TXT_MN_BLUTRACHE_INFOZEILE 0x144a884, 0x16) opens the blood revenge window 0x5d85e0
   (ai_BloodRevengeWindow), contact_EHRERBIETUNG 0x62dcc8 (TXT_MN_EHRERBIETUNG_INFOZEILE 0x144a9d8, 0x16) the
   homage window 0x5d95a0 (ai_HomageWindow), between sv_ReleaseNamePlates calls and the pump 0x5309a0
   (this function, 0x67fff). The clicked object (ai_ClickedObject) selects one of the plates. */
void ai_GypsyContact(AIBLD *building) {
  D3OBJECT *blutrache = 0;
  D3OBJECT *ehrerbietung = 0;
  D3OBJECT *clicked;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_GypsyContact, 0x67fff) != 0) {
    if ((ai_BuildingPerms & 0x200) != 0) {
      blutrache = sv_RegisterNamePlate(
          "contact_BLUTRACHE", txt_Ptrs[TXT_MN_BLUTRACHE_INFOZEILE], 0x16);
      ehrerbietung =
          sv_RegisterNamePlate("contact_EHRERBIETUNG",
                               txt_Ptrs[TXT_MN_EHRERBIETUNG_INFOZEILE], 0x16);
    }
    clicked = ai_ClickedObject;
    if (clicked != 0) {
      if (clicked == blutrache)
        ai_BloodRevengeWindow(building);
      else if (clicked == ehrerbietung)
        ai_HomageWindow(building);
    }
  }
}
/* 0x5d9b20, the "Fluch wirken" (cast curse) contact listener (76 B): buildingArg the building.
   contact_FLUCH_WIRKEN 0x62dcf4 (TXT_MN_FLUCH_WIRKEN_INFOZEILE 0x144a8c0, 0x16) opens the curse window 0x5d8c90
   (ai_CurseWindow) when its plate is the clicked object (ai_ClickedObject), between
   sv_ReleaseNamePlates calls and the pump 0x5309a0 (this function, 0x67fff). */

void ai_CurseContact(AIBLD *buildingArg) {
  D3OBJECT *fluch;
  AIBLD *building;
  D3OBJECT *clicked;

  /* the original keeps the building in a callee-saved register across the plate call */
  building = buildingArg;
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_CurseContact, 0x67fff) != 0) {
    fluch = sv_RegisterNamePlate("contact_FLUCH_WIRKEN",
                                 txt_Ptrs[TXT_MN_FLUCH_WIRKEN_INFOZEILE], 0x16);
    clicked = ai_ClickedObject;
    if (clicked != 0 && clicked == fluch)
      ai_CurseWindow(building);
  }
}
/* 0x5d9b90, the theatre / card game contact listener (127 B): building the building.
   contact_THEATERSTUECK 0x62dd20 (TXT_MN_THEATERSTUECK_INFOZEILE 0x144a98c, 0x16) opens the curse target picker
   0x5d90e0 (ai_CurseTargetWindow), contact_KARTENSPIEL 0x62dd0c (TXT_MN_KARTENSPIEL_INFOZEILE 0x144aa9c,
   0x16) the poker game 0x5da030 (ai_PokerGame), between sv_ReleaseNamePlates calls and the pump
   0x5309a0 (this function, 0x67fff). */

void ai_TheatreContact(AIBLD *building) {
  D3OBJECT *theater = 0;
  D3OBJECT *karten;
  D3OBJECT *clicked;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_TheatreContact, 0x67fff) != 0) {
    if ((ai_BuildingPerms & 0x200) != 0)
      theater =
          sv_RegisterNamePlate("contact_THEATERSTUECK",
                               txt_Ptrs[TXT_MN_THEATERSTUECK_INFOZEILE], 0x16);
    karten = sv_RegisterNamePlate("contact_KARTENSPIEL",
                                  txt_Ptrs[TXT_MN_KARTENSPIEL_INFOZEILE], 0x16);
    clicked = ai_ClickedObject;
    if (clicked != 0) {
      if (clicked == theater)
        ai_CurseTargetWindow(building);
      else if (clicked == karten)
        ai_PokerGame();
    }
  }
}
/* 0x5d9c30, the contact listener of the gypsy production building (348 B): building the building record. The contact
   plates (sv_RegisterNamePlate) are created each frame from the permission bits ai_BuildingPerms: bit 0x200 ->
   contact_ZUTATEN_SUCHEN_ZIGEUNER (0x144aa34, 0x16), contact_TRANSPORT (0x15), contact_PRODUKTION_ZIGEUNER (
   0x1441f98, 0x13), contact_LAGER (0xe) and contact_BETTELN (0x144a954, 0x2c); bit 0x400 -> contact_PERSONALBUCH and
   contact_MEISTERBRIEF. The click (ai_ClickedObject) opens the helpers window 0x584d70 for the ingredient search, the
   transport, the production, the store (second argument 0), the master letter or the begging window
   (ai_GypsyBeggingWindow) of the building; the personnel book is checked after the chain from a fresh read of the click.
   Every frame ends with the trade window checks ai_TradeContactChecks. The pump (this function, 0x67fff) runs between the
   sv_ReleaseNamePlates call and the loop; the loop is entered by the pump result. Void. Reasoned: the plate names are
   the literal strings, the callees are read off the calls (the ingredient search window is the "HANDEL_SUCHEN" helper). */

void ai_GypsyProductionContact(AIBLD *building) {
  D3OBJECT *zutaten = 0;
  D3OBJECT *transport = 0;
  D3OBJECT *produktion = 0;
  D3OBJECT *lager = 0;
  D3OBJECT *betteln;
  D3OBJECT *personal;
  D3OBJECT *meister;
  int pump;

  personal = 0;
  meister = 0;
  betteln = 0;
  sv_ReleaseNamePlates();
  pump = sv_RunFrame(ai_GypsyProductionContact, 0x67fff);
  while (pump != 0) {
    if ((ai_BuildingPerms & 0x200) != 0) {
      zutaten = sv_RegisterNamePlate(
          "contact_ZUTATEN_SUCHEN_ZIGEUNER",
          txt_Ptrs[TXT_MN_ZUTATEN_SUCHEN_ZIGEUNER_INFOZEILE], 0x16);
      transport = sv_RegisterNamePlate(
          "contact_TRANSPORT", txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
      produktion =
          sv_RegisterNamePlate("contact_PRODUKTION_ZIGEUNER",
                               txt_Ptrs[TXT_HILFE_CONTACT_PRODUKTION], 0x13);
      lager = sv_RegisterNamePlate("contact_LAGER",
                                   txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      betteln = sv_RegisterNamePlate("contact_BETTELN",
                                     txt_Ptrs[TXT_MN_BETTELN_INFOZEILE], 0x2c);
    }
    if ((ai_BuildingPerms & 0x400) != 0) {
      personal = sv_RegisterNamePlate("contact_PERSONALBUCH",
                                      txt_Ptrs[TXT_OBJ_PERSONALBUCH_NAME], 0xc);
      meister = sv_RegisterNamePlate("contact_MEISTERBRIEF",
                                     txt_Ptrs[TXT_OBJ_MEISTERBRIEF_NAME], 0xc);
    }
    if (ai_ClickedObject != 0) {
      if ((ai_BuildingPerms & 0x200) != 0) {
        if (ai_ClickedObject == zutaten)
          ai_GypsyHelperWindow(building);
        else if (ai_ClickedObject == transport)
          ai_OpenTransport(building);
        else if (ai_ClickedObject == produktion)
          ai_ProductionWindow(building);
        else if (ai_ClickedObject == lager)
          ai_StorageWindow(building, 0);
        else if (ai_ClickedObject == meister)
          ai_MasterLetterWindow(building);
        else if (ai_ClickedObject == betteln)
          ai_GypsyBeggingWindow(building);
      }
      if (ai_ClickedObject == personal)
        ai_PersonnelBook(building, "ob_PERSONALBUCH");
    }
    ai_TradeContactChecks();
    pump = sv_RunFrame(ai_GypsyProductionContact, 0x67fff);
  }
}
