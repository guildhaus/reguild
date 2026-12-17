/* lcdom -- the Domizil table and the windows after it (0x5a9e90 .. 0x5bd060), split from lc; the name is ours. The
   Domizil goods lookups (ai_RandomDomizilGoodNotIn, ai_DomizilGoodInRange) over ai_DomizilTable, the bonus amount
   asks, the personnel / mercenary / helper books, the transport, cart, storage and offer windows, the inventory
   child window, the thieves' guild equip and training windows and the player stats panel (0x5bcc70).
   Boundary: lc's .data strings end with 0x5a9e40's "_NACHRICHTEN_DOMIZIL_12" 0x62c400; this object's plain .data
   block starts with ai_ChildWindowId 0x62c418 and ai_DomizilTable 0x62c420 (first users 0x5a9e93 / 0x5a9ecb in
   0x5a9e90), its .bss with ai_InvChar 0x6f2f60 (after lc's ai_NewsSecond), its .rdata with the named
   gm_SpecialItemGroups 0x5eed94 and its count 0x5eedd4 after lc's literals 52.0f / 0.435f / 0.48f (named constants
   come first in an object), then its literal 128.0 (users 0x5aa47d ..).
   Open: the head declarations are lc.c's as the split copied them (types, views, prototypes); trim them to what
   the unit uses once lc.h / lcdom.h carry the shared ones. */
#define GAPDATA __declspec(align(1)) unsigned char

struct SBSAMPLE;
struct D3SM;
#include "txt_views.h"
#include <windows.h>
#include <d3d.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "lc.h"
#include "lcdom.h"
#include "di_input.h"
#include "evt.h"
#include "d3.h"
#include "d3_light.h"
#include "data_views.h"

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern GAPDATA full_data_62b038[];
extern float gm_DayStartHours[];
extern float gm_DayEndHours[];
#include "d2_types.h"

extern D2VIEW d2_Views_jzo5[];
extern D2WIN d2_WinsTbl[];

extern int di_MaxX;
extern int di_MinX;
extern int d3t_BoxCornerIdx;   /* 0x5f3418 (d3_tools.c) */
extern int gm_CntNodeTree;

extern GAPDATA full_data_602568[];
extern int ai_EspionageAmountCB(struct AICHAR *ch, int unused);

extern int ai_DebugHotkeys; /* 0x6f2450, a debug switch (no writer in the exe): set, the '-' key opens the mistress window in the study (ai_StudyContact) and the enter key posts the tavern message 0x74 (ai_TavernContact) */

extern int ai_PermsDirty;


#include "ai_types.h"

#include "menu_types.h"

extern GAPDATA full_data_627978[];

extern char cm_EventNames[115][0x20];
#include "am_types.h"

extern int ai_DomizilCount;

extern GAPDATA full_data_60ea68[];

extern GAPDATA full_data_60d568[];

extern GAPDATA full_data_60c28c[];

extern GAPDATA full_data_60d224[];

extern GAPDATA full_data_625380[];
extern GAPDATA full_data_62bdc8[];
extern GAPDATA full_data_62bde4[];
extern GAPDATA full_data_62be00[];

#include "cm_types.h"
extern G17MSG cm_SendRing[];
#include "gv_types.h"
#include "ai_bld.h" /* AIBLD, AIBTYPE */
extern GAPDATA full_data_5fe7d0[];

extern GAPDATA full_data_624204[];

int sprintf(char *buf, const char *fmt, ...); /* 0x5de652, the CRT's sprintf */

struct AMTREC; /* file-scope tag for the prototypes below */

struct AITIME; /* f3gm.h typedef; file-scope tag for the gm_AddTime prototype */

#include "ls.h"
#include "f3init.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_interface.h"
#include "d3_sky.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "d3s.h"
#include "err.h"
#include "f3gm.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "tb.h"
#include "tr.h"
#include "d3_pose.h"
#include "sv_t.h"
#include "sv_types.h"
#include "amt_types.h"
#include "ch.h"
#include "hmt_types.h"
#include "msx.h"
#include "rd.h"
#include "am.h"
#include "amt.h"
#include "gv.h"
#include "hst.h"
#include "hmt.h"
#include "mission.h"
#include "ai.h"
#include "anm.h"
#include "chc.h"
#include "d3_int_io.h"
#include "d3_tools.h"
#include "f3snd.h"
#include "vfs.h"
#include "d2.h"
#include "rt.h"
#include "gfx.h"
#include "cm.h"
#include "ahm.h"
#include "menu.h"
#include "sv.h"
#include "sv_quickjump.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

/* dcp unit split: the declarations of lc before the moved functions */
struct D3VECTOR;
void gm_FormatAmount(
    int v, unsigned char k,
    char *out); /* 0x508a80, above its first call (line 1119) */
void ai_LayoutProdGoodsList(int param_1, int param_2, int param_3,
                            struct AIBLD *param_4);
char *itoa(int, char *, int);
struct AICHAR;
struct D3VECTOR;
int ls_GetLanguage();
int d2_CountPointerItems();
void ai_ShowProdSlot(int view, int part, LCPRODSLOT *slot, int input,
                     unsigned char side, AIBLD *bld);
struct D3OBJECT;
char *strstr();
struct D3OBJECT;
struct D3VECTOR;
char *strupr(char *);
struct D3OBJECT;
unsigned gm_PermissionBits(unsigned p1, struct AIBLD *b, struct AIOBJ *o,
                           struct AICHAR *c);
void ai_ChooseCoatOfArms(void);
struct AIBLD;
void ai_TechEffectsWindow(AIBLD *bld);
void gm_CloseTechTree(void);
void lc_PlayerInJail(void);
extern RTNODE gm_TreeNodes[64]; /* 0x76fde0, f3gmt.c */
int ai_SearchResourceWindow(AIBLD *bld);
int ai_ExtractResourceWindow(AIBLD *bld);
void ob_HandleBepflanzung(AIBLD *bld);
void ai_HandlePickedPlant(AIBLD *bld, struct G15PLANT *plants);
void ai_TalentWindow(struct AIBLD *bld, struct AIOBJ *room, int talent);
void ai_PamphletWindow(struct AIBLD *bld);
void ai_FeastWindow(AIBLD *bld, AIOBJ *table);
void ai_DenounceWindow(AIBLD *bld);
float gm_TitlePeriodServed(int n, struct AITIME *out);
int ai_TutorialOff();
void ai_EvidenceBookWindow(struct AIBLD *bld);
void d2_CreateScrollButtons();
int d2_RemoveWindowObjects();
typedef struct LCDUELBTN { /* an action button of the dice game window */
  int obj; /* 0x000, its window object, -1 while the action is not allowed (ai_DuelAcceptAction) */
  int kind; /* 0x004, the action: 2 another die, 3 stop, 4 answer (AGDUEL.kind1) */
  int unused; /* 0x008, set to 0, never read */
  char text
      [0x100]; /* 0x00c, its caption (0x1880 / 0x1881 with the raise amount, 0x1882) */
} LCDUELBTN;
void d2_SetBackgroundTexture();
void ai_BardWindow(void);
void ai_NoticeBoardWindow(void);
typedef struct
    CREDITROW { /* a row of the new credit window (ai_NewCreditWindow): an offer and its object */
  ORDCREDIT offer; /* 0x00, the bank's offer (gm_GetCreditOffers) */
  int obj;         /* 0x0c, the row's window object (d2_GetWinObj) */
  int index;       /* 0x10, the offer's slot in the bank's credits[] */
} CREDITROW;
int d2_RemoveWindow();
void gm_SortCharsByName(int n, int *ids, int flag);
void d2_ScrollWindowBy();
typedef struct
    CREDITLISTROW { /* a row of the credit list window (ai_CreditListWindow) */
  int child; /* 0x0, the row's child window (d2_CreateChildWindow), -1: none */
  int pic; /* 0x4, its frame picture 0x75a (d2_WinOpenPic), -1: none; the radio group selects it */
  AIJOB *loan; /* 0x8, the loan it shows (gm_CreditEvents) */
} CREDITLISTROW;
void ai_AlchemistLabContact(struct AIBLD *rec, struct AIOBJ *room);
void ai_CannonContact(struct AIBLD *rec, struct AIOBJ *room);
void ai_CabinetContact(struct AIBLD *rec, struct AIOBJ *room);
void ai_ProductionContact(struct AIBLD *building, struct AIOBJ *arg);
int ai_ShowBuildingRows(AICHAR *ch, int max,
                        int *ctrls); /* 0x5bd470, defined below */
int ai_ShowLoanRows(AICHAR *ch, int max, CREDITLISTROW *rows, int win,
                    int form); /* 0x5bd330, defined below */
typedef struct SVSAVEDVIEW {
  D3VECTOR4 pos;
  D3VECTOR rot;
} SVSAVEDVIEW;
void ai_GypsyProductionContact(struct AIBLD *building);
void ai_GraveyardFogContact(struct AIBLD *rec);
void ai_GraveyardSeanceContact(struct AIBLD *rec);
void ai_GypsyContact(struct AIBLD *building);
void ai_TheatreContact(struct AIBLD *building);
void ai_CurseContact(struct AIBLD *buildingArg);
void ai_GraveyardTradeContact(struct AIBLD *rec);
typedef struct
    LCSALEROW { /* a row of ai_BuyBuildingWindow's list: a building offered for sale */
  int control; /* 0x0, the row's text control (d2_GetWinObj) */
  AIJOB *sale; /* 0x4, the building's sale event (kind 0x1b) */
  AIBLD *bld;  /* 0x8, the building */
  int flags; /* 0xc, its flags5aw when the row was built (a change rebuilds the list) */
} LCSALEROW;
void ai_OpenAmountKindMenu(void);
void ai_OpenAgendaMenu(void);
int _ftol();
void ai_Top5Window();
void gm_DonationTop5(unsigned *ids, int *sc);
int cm_SendGroupState();
int cm_FlushSendQueue();
int cm_ReceiveMessages();
int cm_ExecCommands();
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out);

/* dcp unit split: the definitions of lc the functions of lcdom use */
int ai_UpdateMarketGoodsList(AIOBJ *stall, AIOBJ *market);
void ai_LayoutMarketGoodsList(int view, int part, int pointer,
                              struct AIBLD *bld);
int ai_UpdateStoreGoods(AIBLD *bld, AIOBJ *store);
void ai_LayoutStoreGoods(int view, int part, int pointer, AIBLD *bld,
                         struct AIOBJ *obj);
void ai_TechTreeWindow(struct AIBLD *bld, int room);
int ai_FillExchangeRows(struct AIOBJ *list, LCEXCHROW *rows, int view, int form,
                        char input);
void ai_Top5Window(void);

/* 0x5a9e90, a free entry of the Domizil table (127 B, he_CircusShowIncome): util_Random (ai_DomizilCount,
   0x62cb58) picks an index into the 0x42 entries of 0x1c bytes at 0x62c420; each try returns the entry's id
   when it is not among the nObjs words of objs, else the index advances modulo the count; 0 when every id is
   taken */

unsigned short ai_RandomDomizilGoodNotIn(int nObjs, unsigned short *objs) {
  int n;
  int i;
  int k;
  int found;
  G9DOMIZIL *entry;

  i = util_Random((unsigned short)ai_DomizilCount);
  n = ai_DomizilCount;
  if (ai_DomizilCount == 0)
    return 0;
  while (n != 0) {
    entry = &ai_DomizilTable[i];
    found = 0;
    for (k = 0; k < nObjs; k++) {
      if (objs[k] == entry->id) {
        found = 1;
        break;
      }
    }
    if (!found)
      return entry->id;
    n--;
    i = (i + 1) % ai_DomizilCount;
  }
  return 0;
}
/* 0x5a9f10, a Domizil entry in a range (191 B): util_Random (the count) picks an index into the 0x42 entries of
   the Domizil table 0x62c420; each try returns the entry's +0 id when its +0x18 rank word lies in from .. to, else
   the index advances modulo the count; 0 when no entry does */

unsigned short ai_DomizilGoodInRange(int from, int to) {
  int n;
  int i;
  G9DOMIZIL *entry;

  i = util_Random((unsigned short)ai_DomizilCount);
  n = ai_DomizilCount;
  if (ai_DomizilCount == 0)
    return 0;
  while (n != 0) {
    entry = &ai_DomizilTable[i];
    if ((int)entry->rank >= from && (int)entry->rank <= to)
      return (unsigned short)entry->id;
    n--;
    i = (i + 1) % ai_DomizilCount;
  }
  return 0;
}

/* 0x5a9f80, asks the player for a bonus amount in the "misc\Messagebox" form with a percent slider (287 B):
   sv_CheckGoodAmount gates the box for the player (good 0x140); the window's text 0x1a34, the player's goods
   value (clamped at 0x12c0) / 32 as the slider, then the frame pump sv_RunFrame (sv_FrameMask): a click 0
   confirms (the message box of txt_Ptrs[TXT_MN_PERSONALBUCH_PRAEMIE_FEEDBACK], the slider's value), 1 or a pressed key cancels; a right
   button release (dm_L.rup) pops it; returns the click result */

int ai_AskBonusAmount(void) {
  int mask;
  int ret;
  int win;
  int ctrl;
  int v;

  ret = 0;
  mask = sv_FrameMask;
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], 0x140, ai_OwnPlayer) == 0)
    return 0;
  win = d2_OpenForm(0, 0, "misc\\Messagebox");
  ctrl = d2_GetWinObj(win, 0,
                      io_PrintText(TXT_MN_PERSONALBUCH_PRAEMIE, ai_OwnPlayer));
  v = gm_GetGoodsValue(&ai_Chars[ai_PlayerId]);
  if (v >= 0x12c0)
    v = 0x12c0;
  d2_SetObjValue(ctrl, 10, v / 32, 10);
  d2_CentreViewWindows(win);
  while (sv_RunFrame(ai_AskBonusAmount, mask) != 0) {
    if (d2_ClickId != D2CLICK_TEXT) {
      if (d2_ClickId == 1 || dii_Last == DIK_ESCAPE) {
        sv_PopRequest = 1;
        ret = 0;
      }
    } else {
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_PERSONALBUCH_PRAEMIE_FEEDBACK],
                    4);
      sv_PopRequest = 1;
      ret = d2_GetObjValue(ctrl);
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  d2_CloseView(win);
  return ret;
}
#pragma pack(push, 1)
typedef struct
    G9DOMIZILROW { /* a row of the Domizil personnel book: 0x5aa0d0 creates its controls,
                      0x5aa1f0 / 0x5aa520 fill them, ai_DomizilFreeRow frees them */
  int x;           /* 0x00, the row's position (0x5aa0d0's arguments) */
  int y;           /* 0x04 */
  AICHAR *ch; /* 0x08, the character record it shows */
  int pic;    /* 0x0c, the picture control (d2_WinOpenPic, 0x5aa0d0) */
  int slider; /* 0x10, the value slider (d2_WinOpenSlider, 0x5aa1f0) */
  int text;   /* 0x14, the text control (0x5aa1f0 / 0x5aa520) */
  int name;   /* 0x18, the name control (0x5aa0d0) */
  int icon;   /* 0x1c, the character's icon control (d2_WinOpenPic, 0x5aa1f0) */
  unsigned char
      state; /* 0x20, 0: vacant, 1: a character, 2: a hire running (ai_FillVacantPersonnelRow) */
  char pad21[3]; /* 0x21 .. 0x23 */
  int title; /* 0x24, the title rank of the character the row was filled with (ai_PersonnelBook
                refills a row whose character or title changed); cleared by 0x5aa0d0 */
  int ctrl28
      [6]; /* 0x28 .. 0x3f, the six entries' controls (their roles are not recovered:
              the book window creates them, its body is not written yet) */
  int ctrl40[6]; /* 0x40 .. 0x57, the second control of each entry */
  int view;      /* 0x58, the view (d2_CurrentView, 0x5aa0d0) */
} G9DOMIZILROW;
#pragma pack(pop)

/* 0x5aa0d0, the Domizil personnel book row at x / y (232 B, ai_PersonnelBook): its picture 0x5db, the two texts
   (TXT_MN_PERSONALBUCH_NIEMAND at y - 0x11, "" at y + 0x44) at x - 0x36, and the record: the picture at +0xc, the
   texts at +0x14 / +0x18 (their width 0xa0, centred), the ids -1 at +0x10 / +0x1c and the six pairs at +0x28 /
   +0x40, the title 0, the view d2_CurrentView at +0x58 */

void ai_CreatePersonnelRow(int x, int y, G9DOMIZILROW *row) {
  int id;
  int i;

  id = d2_WinOpenPic(x, y, 0x5db, d2_LastWindow);
  row->pic = id;
  d2_Objs_ptr[id].interactive = 1;
  id = d2_CreateWinText(x - 0x36, y - 0x11,
                        txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND], d2_LastWindow);
  row->text = id;
  d2_Objs_ptr[id].w = 0xa0;
  d2_Objs_ptr[row->text].centred = 1;
  id = d2_CreateWinText(x - 0x36, y + 0x44, "", d2_LastWindow);
  row->name = id;
  d2_Objs_ptr[id].w = 0xa0;
  d2_Objs_ptr[row->name].centred = 1;
  row->icon = -1;
  row->slider = -1;
  row->ch = 0;
  row->title = 0;
  row->view = d2_CurrentView;
  row->x = x;
  row->y = y;
  for (i = 0; i < 6; i++) {
    row->ctrl28[i] = -1;
    row->ctrl40[i] = -1;
  }
}
/* 0x5aa1f0, fills the personnel book row row with the worker ch (700 B): the worker's portrait (+0x18c) as the
   icon, its name in the first text control, the opinion slider; a worker without a job (jobId 0) gets the status
   line by the owner's title against the building type's two job titles (AIBTYPE.title2 / title): with v174 the
   texts 0x1a39 / 0x1a3a after it, else 0x1a3b / 0x1a3c; with bars the skills [3] / [2] as value bars; the slider
   shows the player's opinion of the owner (gm_Opinion, -128 .. 127 as 0 .. 100) */

void ai_FillPersonnelRow(AICHAR *ch, G9DOMIZILROW *row, int bars) {
  char text[128];
  AIBTYPE *bt;
  int v;
  double f;

  bt = &ai_BTypesPtr[ch->bld->type];
  d2_SetForm(row->view, 3);
  row->icon = d2_WinOpenPic(row->x + 2, row->y, ch->picture, d2_LastWindow);
  io_CharacterName(ch->id, 1, 1, text);
  d2_SetObjText(row->text, text);
  d2_Objs_ptr[row->text].centred = 1;
  d2_Objs_ptr[row->text].w = 0xa0;
  row->slider = d2_WinOpenSlider(row->x - 8, row->y + 0x32, 0x40, 0, 100, 0x75,
                                 0x42, d2_LastWindow);
  d2_Objs_ptr[row->slider].clickDisabled = 1;
  row->state = 1;
  d2_Objs_ptr[row->pic].user = ch;
  v = ch->jobDays;
  if (v != 0 && ch->jobId == 0) {
    if (row->ch->title == bt->title2)
      txt_Format(text, (intptr_t)"%i %s", v, TXT_MN_PERSONALBUCH_QUARTALE);
    else if (row->ch->title == bt->title)
      txt_Format(text, (intptr_t)"%i %s", v, TXT_MN_PERSONALBUCH_QUARTALE + 1);
    d2_SetObjText(row->name, text);
    d2_Objs_ptr[row->name].centred = 1;
    d2_Objs_ptr[row->name].w = 0xa0;
  } else if (ch->jobId == 0) {
    if (row->ch->title == bt->title2)
      txt_Format(text, (intptr_t)"%s", TXT_MN_PERSONALBUCH_QUARTALE + 2);
    else if (row->ch->title == bt->title)
      txt_Format(text, (intptr_t)"%s", TXT_MN_PERSONALBUCH_QUARTALE + 3);
    d2_SetObjText(row->name, text);
    d2_Objs_ptr[row->name].centred = 1;
    d2_Objs_ptr[row->name].w = 0xa0;
  }
  if (bars != 0) {
    sv_ValueBar(row->x, row->y + 100, ch->skills[3], 0x4df);
    sv_ValueBar(row->x, row->y + 0x74, ch->skills[2], 0x4df);
  }
  if (row->slider != -1) {
    v = gm_Opinion(ai_PlayerId, row->ch->id);
    f = (v + 128.0) * 100.0;
    d2_SetObjValue(row->slider, 0, 100, (int)(f / 255.0));
  }
}

/* 0x5aa4b0, frees the controls of a Domizil row (106 B): the character's icon (+0x1c) and the slider (+0x10), then
   both six-control entry arrays (+0x28 .. +0x57), each set to -1; the book window's free path calls it */

void ai_DomizilFreeRow(G9DOMIZILROW *row) {
  int i;

  if (row->icon != -1) {
    d2_RemoveObj(row->icon);
    row->icon = -1;
  }
  if (row->slider != -1) {
    d2_RemoveObj(row->slider);
    row->slider = -1;
  }
  for (i = 0; i < 6; i++) {
    if (row->ctrl28[i] != -1) {
      d2_RemoveObj(row->ctrl28[i]);
      row->ctrl28[i] = -1;
    }
    if (row->ctrl40[i] != -1) {
      d2_RemoveObj(row->ctrl40[i]);
      row->ctrl40[i] = -1;
    }
  }
}
/* 0x5aa520, fills the personnel book row row of an empty or touring place (469 B): when bld's sales-tour
   event of kind (6 / 7, he_FindEvent by AIJOB.kind and the building id) counts a ware on the row's counter
   (AIJOB.tourCounters[slot]), the text 0x1a24 and the state 2; else a living character on the row: its name and
   the state 1; else the row's controls are freed (ai_DomizilFreeRow), the text "no character" with the state 0,
   the name control emptied and the picture's user record cleared */

void ai_FillVacantPersonnelRow(AIBLD *bld, G9DOMIZILROW *row, int kind,
                               int slot) {
  char text[256];
  AIJOB *job;
  AICHAR *ch;

  job = he_FindEvent(2, 0, kind, 3, bld->id);
  if (job != 0 && job->tourCounters[slot] != 0) {
    strcpy(text, txt_Ptrs[TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN + 2]);
    row->state = 2;
    d2_SetObjText(row->text, text);
    d2_Objs_ptr[row->text].w = 0xa0;
    d2_Objs_ptr[row->text].h = 0x28;
    row->state = 2;
    return;
  }
  ch = row->ch;
  if (ch != 0 && ch->health != 0) {
    io_CharacterName(ch->id, 1, 1, text);
    d2_SetObjText(row->text, text);
    d2_Objs_ptr[row->text].centred = 1;
    d2_Objs_ptr[row->text].w = 0xa0;
    row->state = 1;
    return;
  }
  ai_DomizilFreeRow(row);
  strcpy(text, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
  row->state = 0;
  d2_SetObjText(row->text, text);
  d2_Objs_ptr[row->text].w = 0xa0;
  d2_Objs_ptr[row->text].h = 0x28;
  d2_SetObjText(row->name, "");
  row->state = 0;
  d2_Objs_ptr[row->pic].user = 0;
}
/* 0x5aa700, the cart list of the personnel book's building bld on its page view 3 (657 B): the heading text
   0x1a1f, then up to three of the building's carts (gm_BuildingCarts into ai_BldCarts): a frame picture 0x5db,
   the carter's head (0x639 + the head icon of the four carter models by the cart's object id & 3), the goods'
   picture (0x4b1 + the goods id) and the text 0x1a3e with the cart's destination: the building of the job it
   runs (AIOBJ.job24's cartBld), or without a job the building it stands at (the market for a 'D' building);
   a destination other than bld gets a button (picture 5, its user record the building) captioned 0x1a3d */

void ai_ShowBldCarts(SVBOOK *book, AIBLD *bld) {
  int heads[4];
  char text[512];
  AIBLD *dest;
  int *p;
  int i;

  ai_BldCartCount = 0;
  for (p = ai_BldCartTexts; (int)p < (int)(ai_BldCartTexts + 3); p++) {
    p[-3] = -1;
    *p = -1;
  }
  d2_SetForm(book->views[3], 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_MN_PERSONALBUCH_UEBERSCHRIFT + 2);
  d2_SetForm(book->views[3], 3);
  ai_BldCartCount = gm_BuildingCarts(bld, ai_BldCarts);
  if (ai_BldCartCount > 3)
    ai_BldCartCount = 3;
  for (i = 0; i < ai_BldCartCount; i++) {
    heads[0] = gm_HeadIconNumber("arbeiter_MANN");
    heads[1] = gm_HeadIconNumber("handwerker_MANN");
    heads[2] = gm_HeadIconNumber("handwerker2_MANN");
    heads[3] = gm_HeadIconNumber("handwerker3_MANN");
    d2_WinOpenPic(0xe, i * 0x6e + 8, 0x5db, d2_LastWindow);
    d2_WinOpenPic(0x10, i * 0x6e + 10, heads[ai_BldCarts[i]->objId & 3] + 0x639,
                  d2_LastWindow);
    d2_WinOpenPic(0x50, i * 0x78, ai_BldCarts[i]->id + 0x4b1, d2_LastWindow);
    if (ai_BldCarts[i]->job24 != 0) {
      dest = gm_BuildQuery(1, 1, ai_BldCarts[i]->job24->cartBld);
      if (dest != 0)
        txt_Format(text, TXT_MN_PERSONALBUCH_TRANSPORTER + 1, dest);
    } else {
      dest = gm_ObjectBuilding(ai_BldCarts[i]);
      if (dest->type == gb_TRANSPORT_STADT)
        dest = ai_MarketBuilding;
      txt_Format(text, TXT_MN_PERSONALBUCH_TRANSPORTER + 1, dest);
    }
    ai_BldCartTexts[i] =
        d2_CreateWinText(0, 0x48 + i * 0x78, text, d2_LastWindow);
    d2_SetObjFont(ai_BldCartTexts[i], 0x56);
    if (bld != dest) {
      ai_BldCartButtons[i] =
          d2_WinOpenPic(0, i * 0x78 + 0x5a, 5, d2_LastWindow);
      d2_Objs_ptr[ai_BldCartButtons[i]].interactive = 1;
      d2_Objs_ptr[ai_BldCartButtons[i]].user = dest;
      d2_SetObjFont(ai_BldCartButtons[i], 0x56);
      d2_SetCaption(ai_BldCartButtons[i],
                    txt_Ptrs[TXT_MN_PERSONALBUCH_TRANSPORTER]);
      d2_Objs_ptr[ai_BldCartButtons[i]].style = 3;
#ifdef REGUILD_TARGET_tl
      /* OURS (round 79): a self store, a fit, not known to be the original's text; it leaves no code (the image
         has none behind the style store, tl:0x598906). What the image proves: the TL's allocation counts one
         more reference of the button slot ai_BldCartButtons[i] in this arm than the six statements above give
         (the first use is forwarded from the store before allocation): with it the text store's index joins
         the carts' i * 4 temporary, i drops 164 -> 122 under the row step (144) and takes ebx with the 0 of
         ai_BldCartCount = 0 (tl:0x5986bc), the step edi, dest esi (c2trace --prio). A real extra use
         (a second d2_SetObjFont) gives the same allocation but code; `i = i;` behind the button store (round
         35) gave the allocation but blocked the forwarding (the store before `mov ecx, eax`, 21 bytes);
         dead loads, `(void)`, `if (0)` uses and this store placed right behind the button store do nothing. */
      ai_BldCartButtons[i] = ai_BldCartButtons[i];
#endif
    }
  }
}
/* 0x5aa9a0, refreshes the cart list ai_ShowBldCarts made for the building bld (476 B): per cart the text of its
   destination (0x1a3e: the building of the job it runs; 0x1a3f: without a job the building it stands at, the
   market for a 'D' building) into its text control; a destination other than bld without a button gets one
   (picture 5, its user record the building), each button its caption 0x1a3d; on the book's page 2 a click on
   a button (d2_ClickId 5 on the pointer's object) selects its building in the panel */

void ai_UpdateBldCarts(SVBOOK *book, AIBLD *bld) {
  char text[512];
  AIBLD *dest;
  int i;

  for (i = 0; i < ai_BldCartCount; i++) {
    if (ai_BldCarts[i]->job24 != 0) {
      dest = gm_BuildQuery(1, 1, ai_BldCarts[i]->job24->cartBld);
      if (dest != 0)
        txt_Format(text, TXT_MN_PERSONALBUCH_TRANSPORTER + 1, dest);
    } else {
      dest = gm_ObjectBuilding(ai_BldCarts[i]);
      if (dest->type == gb_TRANSPORT_STADT)
        dest = ai_MarketBuilding;
      txt_Format(text, TXT_MN_PERSONALBUCH_TRANSPORTER + 2, dest);
    }
    if (ai_BldCartTexts[i] != -1) {
      d2_SetObjText(ai_BldCartTexts[i], text);
      if (bld != dest && ai_BldCartButtons[i] == -1) {
        ai_BldCartButtons[i] =
            d2_WinOpenPic(0, i * 0x78 + 0x5a, 5, d2_LastWindow);
        d2_Objs_ptr[ai_BldCartButtons[i]].interactive = 1;
        d2_Objs_ptr[ai_BldCartButtons[i]].user = dest;
        d2_SetObjFont(ai_BldCartButtons[i], 0x56);
        d2_Objs_ptr[ai_BldCartButtons[i]].style = 3;
      }
      if (ai_BldCartButtons[i] != -1)
        d2_SetCaption(ai_BldCartButtons[i],
                      txt_Ptrs[TXT_MN_PERSONALBUCH_TRANSPORTER]);
    }
  }
  if (book->page == 2 && d2_ClickId == 5) {
    for (i = 0; i < 3; i++) {
      if (ai_BldCartButtons[i] != -1 && d2_PointerObj == ai_BldCartButtons[i])
        sv_SelectPanelObject(d2_Objs_ptr[ai_BldCartButtons[i]].user, -1,
                             "");
    }
  }
}
/* 0x5aab80, the personnel book of the building bld (ob_PERSONALBUCH, the book model model; 5511 B): four pages
   ("Buch\Personalbuch_1" .. _4, the thieves' guild classes 4 / 0x13 / 0x10 their own first page). Page 1 holds
   the wage slider (AIBLD.wageRate 50 .. 150), the working-hours list (AIBLD.workRate, the texts 0x1a2e ..
   0x1a32; not for the guild classes), the bonus button 0x1a20 and, but for the classes 5 / 9, the master's row
   (the text 0x1a2d above it); pages 2 .. 4 hold up to 12 worker rows, two columns and two rows a page, as many as
   the type has places (AIBTYPE.k231 + k232), all of them in one radio group. Then the cart list
   (ai_ShowBldCarts) and the frame pump (sv_RunFrame, this, 0x677c7): every frame the carts, the book and its
   keys (right / left turn the page); on page 1 a changed wage is sent as the field 0x3d, the balance line 0x1a2c
   is printed and the master's row follows the building's master (gm_FindCharacterByMaster). A click on a row
   offers its action under it: an empty row the hire button 0x1a22 (the job's cost, the job or title name), a
   filled one the fire button 0x1a21 and, for a worker of the second title, the promotion 0x1a25. The bonus
   (ai_AskBonusAmount's amount) is split over the workers and the master (the groups "pay_worker" / "pay_meister":
   money and relations); a hire sends the request 6 (a worker for the row, or marks it in the running request)
   or 7 (the master, with the text 0x1939), a fire the message 0x31 after the question 0x1a36, a promotion the
   message 0x32 after the question 0x1a28 / 0x1a29 with the two wages (refused with 0x42c4 for a character
   working elsewhere, 0x1a27 below four years of service). The worker rows are refilled every frame from
   gm_ListWorkers (both title lists; a row whose character or title changed is freed first). At the end the
   work rate (field 0x41) and the wage (0x3d) are sent, the book closed and the camera follows again */

void ai_PersonnelBook(AIBLD *bld, char *model) {
  int i;
  SVBOOK *book;
  int sel;
  int fireButton;
  int promoteButton;
  AIBTYPE *bt;
  int hireButton;
  AICHAR *master;
  int n;
  int fireMasterButton;
  int nWorkers;
  int radio;
  int workList;
  int hireMasterButton;
  int slot;
  int wageSlider;
  int halfW;
  int bonusButton;
  AIMSG msg;
  G9DOMIZILROW masterRow = {0};
  int balance[21];
  char masterText[0x60];
  G9DOMIZILROW rows[12];
  int workers[38];
  char masterName[0x60];
  char ownerName[0x60];
  char text1[0x200];
  char text2[0x400];
  G9DOMIZILROW oldRows[12];
  char text3[0x400];
  char text4[0x400];
  int halfH;
  int pg;
  int j;
  int r;
  int *vp;
  int k;
  int a;
  int b;
  int per;
  int rel;
  int amount;
  int cost;
  int v;
  int id;
  AICHAR *c;
  AICHAR *owner;
  AIJOB *job;

  nWorkers = 0;
  fireMasterButton = -1;
  hireMasterButton = -1;
  hireButton = -1;
  fireButton = -1;
  promoteButton = -1;
  workList = -1;
  sel = -1;
  radio = -1;
  slot = -1;
  bt = &ai_BTypesPtr[bld->type];
  if (bt->kind != gt_DIEBESGILDE && bt->kind != gt_STADTWACHE && bt->kind != gt_RAEUBERLAGER)
    book = sv_OpenBook(model, "Buch", 4, "Buch\\Personalbuch_1",
                       "Buch\\Personalbuch_2", "Buch\\Personalbuch_3",
                       "Buch\\Personalbuch_4");
  else
    book = sv_OpenBook(model, "Buch", 4, "Buch\\Personalbuch_1_Diebesgilde",
                       "Buch\\Personalbuch_2", "Buch\\Personalbuch_3",
                       "Buch\\Personalbuch_4");
  sv_UpdateBook(book);
  ai_CampaignStep(0x21, book, 0, 0);
  io_CharacterName(bld->owner, 1, 2, ownerName);
  io_CharacterName(bld->masterId, 1, 2, masterName);
  master = gm_FindCharacterByMaster(bld);
  if (master == 0)
    strcpy(masterText, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
  else
    io_CharacterName(master->id, 1, 1, masterText);
  d2_SetForm(book->views[0], 3);
  wageSlider = d2_GetWinObj(book->views[0], 3, 2);
  d2_SetObjValue(wageSlider, 0x32, 0x96, bld->wageRate);
  if (bt->kind != gt_DIEBESGILDE && bt->kind != gt_STADTWACHE && bt->kind != gt_RAEUBERLAGER) {
    workList = d2_GetWinObj(book->views[0], 3, 3);
    d2_SetObjValue(workList, 0, 4, bld->workRate);
    d2_SetList(workList, 5, txt_Ptrs[TXT_MN_PERSONALBUCH_BEHANDLUNG],
               txt_Ptrs[TXT_MN_PERSONALBUCH_BEHANDLUNG + 1],
               txt_Ptrs[TXT_MN_PERSONALBUCH_BEHANDLUNG + 2],
               txt_Ptrs[TXT_MN_PERSONALBUCH_BEHANDLUNG + 3],
               txt_Ptrs[TXT_MN_PERSONALBUCH_BEHANDLUNG + 4]);
  }
  d2_SetForm(book->views[0], 3);
  io_PrintText((intptr_t)"$8A");
  io_PrintText((intptr_t)"$8A");
  bonusButton = d2_GetWinObj(
      book->views[0], 3, io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_PRAEMIE));
  if (bt->kind != gt_GELDLEIHE && bt->kind != gt_LAGERHAUS) {
    d2_SetForm(book->views[0], 3);
    ai_CreatePersonnelRow(d2_LastWindowPtr->w / 2 - 0x18, 0x20, &masterRow);
    /* the casts: tl:0x598d92 (x read as a word) / 0x598d9a (the sum sign-extended); no-ops under the exe's short
       parameters */
    i = d2_CreateWinText((short)masterRow.x - 0x38, (short)(masterRow.y - 0x20),
                         txt_Ptrs[TXT_MN_PERSONALBUCH_STATISTIK + 3],
                         d2_LastWindow);
    d2_Objs_ptr[i].centred = 1;
    d2_Objs_ptr[i].w = 0xa0;
  }
  for (i = 0; i < 4; i++) {
    d2_SetForm(book->views[i], 1);
    io_PrintText(TXT_MN_PERSONALBUCH_UEBERSCHRIFT);
    if (i == 0)
      d2_SetForm(book->views[0], 5);
    else
      d2_SetForm(book->views[i], 4);
    io_PrintText((intptr_t)"%s %i", TXT_MN_PERSONALBUCH_SEITE, i + 1);
  }
  if (bt->kind == gt_DIEBESGILDE || bt->kind == gt_STADTWACHE || bt->kind == gt_RAEUBERLAGER) {
    a = d2_GetWinObj(book->views[0], 3, 3);
    b = d2_GetWinObj(book->views[0], 3, 1);
    d2_RemoveObj(a);
    d2_RemoveObj(b);
    workList = -1;
  }
  d2_SetForm(book->views[2], 3);
  {
    D2WIN *w = &d2_WinsTbl[d2_LastWindow];
    halfW = w->w / 2;
    halfH = w->h / 2;
  }
  for (i = 0; i < 12; i++) {
    rows[i].ch = 0;
    rows[i].pic = -1;
  }
  j = 0;
  vp = &book->views[1];
  for (i = 0, pg = 1; i < 12; i++) {
    if (i >= bt->k232 + bt->k231)
      break;
    r = j / 2;
    if (r >= 2) {
      j = 0;
      r = 0;
      pg++;
      vp++;
      if (pg > 3)
        break;
    }
    d2_SetForm(*vp, 3);
    rows[i].view = *vp;
    ai_CreatePersonnelRow(j % 2 * halfW + 0x28, r * halfH + 0x11, &rows[i]);
    if (i == 0 && radio == -1) {
      radio = d2_CreateRadioGroup(0);
      if (masterRow.pic != -1)
        d2_RadioAdd(radio, masterRow.pic);
      d2_RadioAdd(radio, rows[0].pic);
    } else {
      d2_RadioAdd(radio, rows[i].pic);
    }
    j++;
  }
  d2_RadioSelect(radio, -1);
  n = i;
  ai_ShowBldCarts(book, bld);
  d2_SetPointerSprite(0, 0);
  while (sv_RunFrame(ai_PersonnelBook, 0x677c7) != 0) {
    if (dm_L.rup != 0 && ai_RunAllowsWindow() == 1)
      sv_PopRequest = 1;
    ai_UpdateBldCarts(book, bld);
    sv_UpdateBook(book);
    sv_BookKeys(book);
    if (dii_Last == DIK_RIGHT)
      sv_BookForward(book);
    if (dii_Last == DIK_LEFT)
      sv_BookBack(book);
    if (book->page == 0) {
      if (wageSlider != -1 &&
          (v = d2_GetObjValue(wageSlider)) != bld->wageRate &&
          (slot == -1 || cm_GetSlotState(slot) != 0)) {
        cm_BeginFieldBlock(bld, bld->id);
        cm_AddFieldDelta(4, 1, 0x3d, &v);
        slot = cm_SendFieldDeltas();
      }
      d2_SetForm(book->views[0], 4);
      gm_BuildingBalance(bld, ai_PlayerId, balance);
      io_PrintText(TXT_MN_PERSONALBUCH_STATISTIK + 2, balance[3]);
      master = gm_FindCharacterByMaster(bld);
      if (master != 0 && master->id != ai_PlayerId && master->health != 0 &&
          masterRow.icon == -1) {
        masterRow.ch = master;
        ai_FillPersonnelRow(master, &masterRow, 0);
      } else if ((master == 0 || master->health == 0) && masterRow.icon != -1) {
        masterRow.ch = 0;
        ai_DomizilFreeRow(&masterRow);
        fireButton = -1;
      }
      if (d2_ClickId != -1) {
        if (d2_PointerObj == masterRow.pic && masterRow.pic != -1) {
          for (k = 0; k < 3; k++) {
            d2_SetForm(book->views[k], 2);
            io_PrintText((intptr_t)"$C");
          }
          hireButton = -1;
          fireButton = -1;
          promoteButton = -1;
          /* @original the master row selects i, the index the setup loop left (the row count n), not a row of its own:
             the original stores the same register (byte); sel is not read again in this function */
          sel = i;
          if (masterRow.ch == 0 && masterRow.state != 2) {
            owner = &ai_Chars[bld->owner];
            cost = (int)gm_JobCost(owner, bld->type, 0, -1);
            d2_SetForm(masterRow.view, 2);
            hireMasterButton =
                d2_GetWinObj(masterRow.view, 2,
                             io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN,
                                          cost, bt->jobs[0] + TXT_BERUFE_MAENNLICH));
          } else if (masterRow.state == 1) {
            d2_SetForm(masterRow.view, 2);
            io_PrintText((intptr_t)"$C");
            fireMasterButton = d2_GetWinObj(
                masterRow.view, 2,
                io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_ENTLASSEN,
                             masterRow.ch->id));
          }
        }
        if (d2_ClickId != -1) {
          if (d2_PointerObj == bonusButton && nWorkers != 0 &&
              (ai_GameFlags & 0x80) == 0) {
            amount = ai_AskBonusAmount();
            if (amount != 0) {
              per = amount / nWorkers;
              rel = per / 3;
              if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId],
                                     gm_PlayerFactor(amount, ai_OwnPlayer),
                                     ai_OwnPlayer) != 0) {
                for (k = 0; k < n; k++) {
                  if (rows[k].ch != 0) {
                    cm_BeginGroup("pay_worker");
                    cm_SendMoveGoods(rows[k].ch->netId, -1, ai_OwnPlayer,
                                     gm_PlayerFactor(per, ai_OwnPlayer));
                    cm_SendRelations(ai_Chars[ai_PlayerId].netId,
                                     rows[k].ch->netId, rel, 0);
                    cm_EndGroup("pay_worker");
                  }
                }
                if (masterRow.ch != 0) {
                  cm_BeginGroup("pay_meister");
                  cm_SendMoveGoods(masterRow.ch->netId, -1, ai_OwnPlayer,
                                   gm_PlayerFactor(per, ai_OwnPlayer));
                  cm_SendRelations(ai_Chars[ai_PlayerId].netId,
                                   masterRow.ch->netId, rel, 0);
                  cm_EndGroup("pay_meister");
                }
                cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                                 gm_PlayerFactor(amount, ai_OwnPlayer));
              }
            }
          }
          if (d2_ClickId != -1) {
            if (d2_PointerObj == hireMasterButton && hireMasterButton != -1 &&
                (ai_GameFlags & 0x80) == 0) {
              if (master == 0 || master->health == 0) {
                for (job = he_FindEvent(2, 0, HE_MEISTER_EINSTELLEN, 3, bld->id); job != 0;
                     job = he_NextEvent())
                  if (job->hireJob == 0)
                    break;
                if (job == 0) {
                  memset(&msg, 0, sizeof(msg));
                  msg.type = HE_MEISTER_EINSTELLEN;
                  msg.flags = 1;
                  msg.hireMaster = 1;
                  msg.to = ai_Chars[ai_PlayerId].netId;
                  msg.fromId = bld->id;
                  msg.time = ai_Time_rec;
                  if (gm_IsHomeType(bld) != 0)
                    msg.hireMasterRoom = -1;
                  else
                    msg.hireMasterRoom = sv_PanelShown->objId;
                  msg.hireTitle = 0;
                  cm_SendLongMessage(&msg);
                  txt_Format(
                      text1,
                      TXT_MN_MEISTERBRIEF_INFORMATION_INSERAT_RUECKMELDUNG,
                      ai_BTypesPtr[bld->type].jobs[0] + TXT_BERUFE_MAENNLICH);
                  sv_MessageBox((intptr_t)text1, 0);
                }
                for (k = 0; k < 3; k++) {
                  d2_SetForm(book->views[k], 2);
                  io_PrintText((intptr_t)"$C");
                }
                hireButton = -1;
                fireButton = -1;
                promoteButton = -1;
                fireMasterButton = -1;
                masterRow.state = 2;
              }
            } else if (d2_PointerObj == fireMasterButton && masterRow.ch != 0 &&
                       sv_MessageBox(
                           (intptr_t)txt_Ptrs[TXT_MN_PERSONALBUCH_ENTLASSEN],
                           1) != 0) {
              for (k = 0; k < 3; k++) {
                d2_SetForm(book->views[k], 2);
                io_PrintText((intptr_t)"$C");
              }
              memset(&msg, 0, sizeof(msg));
              msg.type = HE_ENTLASSEN;
              msg.flags = 1;
              msg.to = ai_Chars[ai_PlayerId].netId;
              msg.fromId = bld->id;
              msg.time = ai_Time_rec;
              msg.arg[0] = masterRow.ch->netId;
              cm_SendLongMessage(&msg);
              for (k = 0; k < 3; k++) {
                d2_SetForm(book->views[k], 2);
                io_PrintText((intptr_t)"$C");
              }
              sel = -1;
              hireButton = -1;
              fireButton = -1;
              promoteButton = -1;
              fireMasterButton = -1;
            }
          }
        }
      }
    }
    memcpy(oldRows, rows, sizeof(rows));
    for (k = 0; k < n; k++)
      rows[k].ch = 0;
    nWorkers = gm_ListWorkers(bld, workers);
    for (a = 0; a < 2; a++) {
      for (b = 0; b < 12; b++) {
        id = workers[1 + a * 12 + b];
        if (id != 0xffff) {
          for (k = 0; k < n; k++)
            if (rows[k].ch == &ai_Chars[id])
              break;
          if (k >= n) {
            for (k = 0; k < n; k++) {
              if (rows[k].ch == 0) {
                c = &ai_Chars[id];
                rows[k].ch = c;
                rows[k].title = c->title;
                break;
              }
            }
          }
        }
      }
    }
    for (k = 0; k < n; k++)
      if (rows[k].ch != oldRows[k].ch || rows[k].title != oldRows[k].title)
        ai_DomizilFreeRow(&rows[k]);
    he_FindEvent(2, 0, HE_ARBEITER_EINSTELLEN, 3, bld->id);
    for (i = 0; i < n; i++) {
      c = rows[i].ch;
      if (c != 0) {
        if (rows[i].icon == -1)
          ai_FillPersonnelRow(c, &rows[i], 0);
      } else {
        ai_FillVacantPersonnelRow(bld, &rows[i], 6, i);
      }
    }
    ai_FillVacantPersonnelRow(bld, &masterRow, 7, 0);
    if (fireButton != -1 && sel != -1 && rows[sel].ch == 0) {
      sel = -1;
      hireButton = -1;
      fireButton = -1;
      promoteButton = -1;
      fireMasterButton = -1;
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
    }
    if (d2_ClickId == -1)
      continue;
    for (i = 0; i < 12; i++) {
      if (rows[i].pic == d2_PointerObj) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        hireButton = -1;
        fireButton = -1;
        promoteButton = -1;
        fireMasterButton = -1;
        sel = i;
        if (rows[i].ch == 0) {
          owner = &ai_Chars[bld->owner];
          cost = (int)gm_JobCost(owner, bld->type, -1, 1);
          d2_SetForm(rows[i].view, 2);
          hireButton =
              d2_GetWinObj(rows[i].view, 2,
                           io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN,
                                        cost, bt->title2 + TXT_PERSONAL_MAENNLICH));
        } else if (rows[i].state == 1) {
          d2_SetForm(rows[i].view, 2);
          io_PrintText((intptr_t)"$C");
          fireButton =
              d2_GetWinObj(rows[i].view, 2,
                           io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_ENTLASSEN,
                                        rows[i].ch->id));
          if (rows[i].ch->title == bt->title2)
            promoteButton = d2_GetWinObj(
                rows[i].view, 2,
                io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN,
                             rows[i].ch->id));
        }
      }
    }
    if (d2_PointerObj == hireButton && sel != -1) {
      job = he_FindEvent(2, 0, HE_ARBEITER_EINSTELLEN, 3, bld->id);
      if (job != 0) {
        job->tourCounters[sel] = 1;
      } else {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_ARBEITER_EINSTELLEN;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.hireRows[sel] = 1;
        if (gm_IsHomeType(bld) != 0)
          msg.hireRoom = -1;
        else
          msg.hireRoom = sv_PanelShown->objId;
        msg.hireFlag = 1;
        msg.hireTitle = bt->title2;
        cm_SendLongMessage(&msg);
      }
      sel = -1;
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
      ai_CampaignStep(0x22, 0, 0, 0);
    } else if (d2_PointerObj == fireButton && sel != -1 &&
               (ai_GameFlags & 0x80) == 0) {
      if (sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_PERSONALBUCH_ENTLASSEN], 1) !=
          0) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_ENTLASSEN;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.arg[0] = rows[sel].ch->netId;
        cm_SendLongMessage(&msg);
        sel = -1;
      }
    } else if (d2_PointerObj == promoteButton && sel != -1) {
      c = rows[sel].ch;
      if (c->scene != 0 && c->scene->group != bld->id) {
        txt_Format(text3, TXT_BEFOERDERN_NICHT_IM_GEBAEUDE, c->id);
        sv_MessageBox((intptr_t)text3, 4);
      } else if (gm_AllowAll == 0 && c->jobDays < 4) {
        txt_Format(text4, TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN + 2, 4);
        sv_MessageBox((intptr_t)text4, 4);
      } else {
        owner = &ai_Chars[bld->owner];
        a = (int)(gm_JobWage(owner, bld->type, -1, 1) * (bld->wageRate * 0.01));
        b = (int)(gm_JobWage(owner, bld->type, -1, 0) * (bld->wageRate * 0.01));
        if (c->sex == 0)
          txt_Format(text2,
                     TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN_FEEDBACK_MAENNLICH,
                     c->id, bt->title + TXT_PERSONAL_MAENNLICH, a, b);
        else
          txt_Format(text2,
                     TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN_FEEDBACK_WEIBLICH,
                     c->id, bt->title + TXT_PERSONAL_WEIBLICH, a, b);
        if (sv_MessageBox((intptr_t)text2, 0) != 0) {
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_BEFOERDERN;
          msg.flags = 2;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.fromId = bld->id;
          msg.time = ai_Time_rec;
          msg.arg[0] = c->netId;
          cm_SendLongMessage(&msg);
          for (k = 0; k < 3; k++) {
            d2_SetForm(book->views[k], 2);
            io_PrintText((intptr_t)"$C");
          }
          sel = -1;
          promoteButton = -1;
        }
      }
    }
  }
  if (radio != -1)
    d2_RadioClear(radio);
  cm_BeginFieldBlock(bld, bld->id);
  if (workList != -1) {
    v = d2_GetObjValue(workList);
    cm_AddFieldDelta(4, 1, 0x41, &v);
  }
  if (wageSlider != -1) {
    v = d2_GetObjValue(wageSlider);
    cm_AddFieldDelta(4, 1, 0x3d, &v);
  }
  cm_SendFieldDeltas();
  ai_CampaignStep(0x21, 0, 1, 0);
  sv_CloseBook(book);
  sv_CameraFollow();
}
/* 0x5ac110, the mercenary book of the building bld (ob_SOELDNERBUCH, the book model model; 3819 B): the
   personnel book's sibling for the mercenaries (the contact 0x592320): four pages ("Buch\Soeldnerbuch_1",
   "Buch\Personalbuch_2" .. _4), the bonus button 0x1a20 on page 1, up to 12 mercenary rows on pages 2 .. 4 (two
   columns, two rows a page, as many as AIBTYPE.k231 + k232), their pictures in one radio group; the rows'
   controls are made and freed here (only the first six entry controls). Every frame (sv_RunFrame, this,
   0x677c7) the book and its keys, the bonus on page 1 (ai_AskBonusAmount split over the mercenaries, the group
   "pay_worker"), and the rows refilled from gm_ListWorkers' third list (the characters without a job): a new
   mercenary's portrait, name and opinion slider (gm_Opinion), a row with a hire running (the request 6 of the
   title 0x13) the text 0x1a24, an empty row "no character". A click on a row offers the hire button 0x1a22
   (the job's cost, the text 0x220), the fire button 0x1a21 and the promotion 0x1a25; hire sends the request 6,
   fire the message 0x31 after the question 0x1a36, promotion the message 0x32 (refused with 0x1a27 below
   four years of service). At the end the radio group is cleared, the book closed and the camera follows */

void ai_MercenaryBook(AIBLD *bld, char *model) {
  int *vp;
  int pg;
  int j;
  int sel;
  SVBOOK *book;
  int y;
  int fireButton;
  int hireButton;
  int halfW;
  int promoteButton;
  AIBTYPE *bt;
  int radio;
  int nWorkers;
  int halfH;
  int bonusButton;
  AIMSG msg;
  G9DOMIZILROW rows[12];
  char masterText[0x60];
  char hireText[0x80];
  char emptyText[0x80];
  char nameText[0x80];
  int workers[38];
  char masterName[0x60];
  char ownerName[0x60];
  char text[0x400];
  G9DOMIZILROW oldRows[12];
  int n;
  int i;
  int r;
  int k;
  int px;
  int pic;
  int t;
  int per;
  int rel;
  int amount;
  int cost;
  int v;
  double f;
  AICHAR *master;
  AICHAR *c;
  AIJOB *job;
  AICHAR *owner;

  nWorkers = 0;
  hireButton = -1;
  fireButton = -1;
  promoteButton = -1;
  sel = -1;
  radio = -1;
  bt = &ai_BTypesPtr[bld->type];
  book = sv_OpenBook(model, "Buch", 4, "Buch\\Soeldnerbuch_1",
                     "Buch\\Personalbuch_2", "Buch\\Personalbuch_3",
                     "Buch\\Personalbuch_4");
  sv_UpdateBook(book);
  io_CharacterName(bld->owner, 1, 2, ownerName);
  io_CharacterName(bld->masterId, 1, 2, masterName);
  master = gm_FindCharacterByMaster(bld);
  if (master == 0)
    strcpy(masterText, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
  else
    io_CharacterName(master->id, 1, 1, masterText);
  d2_SetForm(book->views[0], 3);
  io_PrintText((intptr_t)"$7A");
  io_PrintText((intptr_t)"$6A");
  bonusButton = d2_GetWinObj(
      book->views[0], 3, io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_PRAEMIE));
  d2_SetForm(book->views[0], 3);
  for (i = 0; i < 4; i++) {
    d2_SetForm(book->views[i], 1);
    io_PrintText(TXT_MN_PERSONALBUCH_UEBERSCHRIFT);
    if (i == 0)
      d2_SetForm(book->views[0], 5);
    else
      d2_SetForm(book->views[i], 4);
    io_PrintText((intptr_t)"%s %i", TXT_MN_PERSONALBUCH_SEITE, i + 1);
  }
  d2_SetForm(book->views[2], 3);
  {
    D2WIN *w = &d2_WinsTbl[d2_LastWindow];
    halfW = w->w / 2;
    halfH = w->h / 2;
  }
  for (i = 0; i < 12; i++) {
    rows[i].ch = 0;
    rows[i].pic = -1;
  }
  j = 0;
  pg = 1;
  vp = &book->views[1];
  for (i = 0; i < 12; i++) {
    if (i >= bt->k232 + bt->k231)
      break;
    r = j / 2;
    if (r >= 2) {
      j = 0;
      r = 0;
      pg++;
      vp++;
      if (pg > 3)
        break;
    }
    d2_SetForm(*vp, 3);
    rows[i].view = *vp;
    rows[i].x = j % 2 * halfW + 0x10;
    rows[i].y = r * halfH + 0x11;
    y = rows[i].y;
    px = rows[i].x + 0x18;
    pic = d2_WinOpenPic(px, y, 0x5db, d2_LastWindow);
    rows[i].pic = pic;
    if (i == 0)
      radio = d2_CreateRadioGroup(1, pic);
    else
      d2_RadioAdd(radio, pic);
    t = d2_CreateWinText(px - 0x36, y - 0x11,
                         txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND], d2_LastWindow);
    rows[i].text = t;
    d2_Objs_ptr[pic].interactive = 1;
    d2_Objs_ptr[t].w = 0xa0;
    d2_Objs_ptr[t].centred = 1;
    t = d2_CreateWinText(px - 0x36, y + 0x44, "", d2_LastWindow);
    rows[i].name = t;
    rows[i].ch = 0;
    d2_Objs_ptr[t].w = 0xa0;
    d2_Objs_ptr[t].centred = 1;
    rows[i].icon = -1;
    rows[i].slider = -1;
    for (k = 0; k < 6; k++)
      rows[i].ctrl28[k] = -1;
    j++;
  }
  n = i;
  d2_SetPointerSprite(0, 0);
  while (sv_RunFrame(ai_MercenaryBook, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    sv_UpdateBook(book);
    sv_BookKeys(book);
    if (dii_Last == DIK_RIGHT)
      sv_BookForward(book);
    if (dii_Last == DIK_LEFT)
      sv_BookBack(book);
    if (book->page == 0 && d2_ClickId != -1 && d2_PointerObj == bonusButton &&
        nWorkers != 0) {
      amount = ai_AskBonusAmount();
      if (amount != 0) {
        per = amount / nWorkers;
        rel = per / 3;
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId],
                               gm_PlayerFactor(amount, ai_OwnPlayer),
                               ai_OwnPlayer) != 0) {
          for (k = 0; k < n; k++) {
            if (rows[k].ch != 0) {
              cm_BeginGroup("pay_worker");
              cm_SendMoveGoods(rows[k].ch->netId, -1, ai_OwnPlayer,
                               gm_PlayerFactor(per, ai_OwnPlayer));
              cm_SendRelations(ai_Chars[ai_PlayerId].netId, rows[k].ch->netId,
                               rel, 0);
              cm_EndGroup("pay_worker");
            }
          }
          cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                           gm_PlayerFactor(amount, ai_OwnPlayer));
        }
      }
    }
    memcpy(oldRows, rows, sizeof(rows));
    for (k = 0; k < n; k++)
      rows[k].ch = 0;
    nWorkers = gm_ListWorkers(bld, workers);
    for (i = 0; i < 12; i++) {
      v = workers[0x19 + i];
      if (v != 0xffff && ai_Chars[v].jobId == 0) {
        for (k = 0; k < n; k++)
          if (rows[k].ch == &ai_Chars[v])
            break;
        if (k >= n) {
          for (k = 0; k < n; k++) {
            if (rows[k].ch == 0) {
              rows[k].ch = &ai_Chars[v];
              break;
            }
          }
        }
      }
    }
    /* @original a disabled trace of the rows the refill below changes. Its text is ours, not recovered: the
       original function holds statements that leave no code. Their IL is counted in C2's symbol ids, and the
       ids of the refill's strcpy temporaries order the base and index of the two inline copies (the rule in
       notes/vc6-matching.md, "Operand order of commutative ops"). Without about this much disabled text
       both copies store through [dst-src + src]; the original has [src + dst-src]. */
    if (0) {
      for (k = 0; k < n; k++) {
        if (rows[k].ch != oldRows[k].ch || rows[k].state != oldRows[k].state ||
            rows[k].title != oldRows[k].title || rows[k].icon != oldRows[k].icon ||
            rows[k].slider != oldRows[k].slider)
          sprintf(text, "row %d: %d -> %d, state %d -> %d, title %d -> %d, icon %d, slider %d", k,
                  oldRows[k].ch != 0 ? oldRows[k].ch->id : -1,
                  rows[k].ch != 0 ? rows[k].ch->id : -1, oldRows[k].state,
                  rows[k].state, oldRows[k].title, rows[k].title, rows[k].icon, rows[k].slider);
#ifdef REGUILD_TARGET_tl /* ours, as the trace above: the TL's refill copy into hireText stores through
                        [src + dst-src] as well (tl:0x59a938) only with more ids in front of it */
        if (rows[k].x != oldRows[k].x || rows[k].y != oldRows[k].y)
          sprintf(text, "row %d moved: %d, %d -> %d, %d", k, oldRows[k].x, oldRows[k].y, rows[k].x, rows[k].y);
        if (rows[k].text != oldRows[k].text || rows[k].name != oldRows[k].name)
          sprintf(text, "row %d: text %d -> %d, name %d -> %d", k, oldRows[k].text, rows[k].text,
                  oldRows[k].name, rows[k].name);
#endif
      }
    }
    for (k = 0; k < n; k++) {
      if (rows[k].ch != oldRows[k].ch) {
        if (rows[k].icon != -1) {
          d2_RemoveObj(rows[k].icon);
          rows[k].icon = -1;
        }
        if (rows[k].slider != -1) {
          d2_RemoveObj(rows[k].slider);
          rows[k].slider = -1;
        }
        for (i = 0; i < 6; i++) {
          if (rows[k].ctrl28[i] != -1) {
            d2_RemoveObj(rows[k].ctrl28[i]);
            rows[k].ctrl28[i] = -1;
          }
        }
      }
    }
    job = he_FindEvent(2, 0, HE_ARBEITER_EINSTELLEN, 3, bld->id);
    for (i = 0; i < n; i++) {
      c = rows[i].ch;
      if (c != 0) {
        if (rows[i].icon == -1) {
          d2_SetForm(rows[i].view, 3);
          rows[i].icon = d2_WinOpenPic(rows[i].x + 0x1a, rows[i].y, c->picture, d2_LastWindow);
          io_CharacterName(c->id, 1, 1, nameText);
          d2_SetObjText(rows[i].text, nameText);
          d2_Objs_ptr[rows[i].text].centred = 1;
          d2_Objs_ptr[rows[i].text].w = 0xa0;
          rows[i].slider =
              d2_WinOpenSlider(rows[i].x + 0xc, rows[i].y + 0x32, 0x40, 0, 100,
                               0x75, 0x42, d2_LastWindow);
          rows[i].state = 1;
          d2_Objs_ptr[rows[i].slider].clickDisabled = 1;
        }
        if (rows[i].slider != -1) {
          v = gm_Opinion(ai_PlayerId, c->id);
          f = (v + 128.0) * 100.0;
          d2_SetObjValue(rows[i].slider, 0, 100, (int)(f / 255.0));
        }
      } else if (job != 0 && job->hireTitle == 0x13 &&
                 job->tourCounters[i] != 0) {
        strcpy(hireText, txt_Ptrs[TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN + 2]);
        rows[i].state = 2;
        d2_SetObjText(rows[i].text, hireText);
        d2_Objs_ptr[rows[i].text].w = 0xa0;
        d2_Objs_ptr[rows[i].text].h = 0x28;
      } else {
        if (rows[i].icon != -1) {
          d2_RemoveObj(rows[i].icon);
          rows[i].icon = -1;
        }
        if (rows[i].slider != -1) {
          d2_RemoveObj(rows[i].slider);
          rows[i].slider = -1;
        }
        for (k = 0; k < 6; k++) {
          if (rows[i].ctrl28[k] != -1) {
            d2_RemoveObj(rows[i].ctrl28[k]);
            rows[i].ctrl28[k] = -1;
          }
        }
        strcpy(emptyText, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
        rows[i].state = 0;
        d2_SetObjText(rows[i].text, emptyText);
        d2_Objs_ptr[rows[i].text].w = 0xa0;
        d2_Objs_ptr[rows[i].text].h = 0x28;
        d2_SetObjText(rows[i].name, "");
      }
    }
    if (fireButton != -1 && sel != -1 && rows[sel].ch == 0) {
      sel = -1;
      hireButton = -1;
      fireButton = -1;
      promoteButton = -1;
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
    }
    if (d2_ClickId == -1)
      continue;
    for (i = 0; i < 12; i++) {
      if (rows[i].pic == d2_PointerObj) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        sel = i;
        hireButton = -1;
        fireButton = -1;
        promoteButton = -1;
        if (rows[i].ch == 0) {
          owner = &ai_Chars[bld->owner];
          cost = (int)gm_JobCost(owner, bld->type, -1, 1);
          d2_SetForm(rows[i].view, 2);
          hireButton = d2_GetWinObj(
              rows[i].view, 2,
              io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN, cost, TXT_PERSONAL_MAENNLICH + 19));
        } else if (rows[i].state == 1) {
          d2_SetForm(rows[i].view, 2);
          io_PrintText((intptr_t)"$C");
          fireButton =
              d2_GetWinObj(rows[i].view, 2,
                           io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_ENTLASSEN,
                                        rows[i].ch->id));
          if (rows[i].ch->title == bt->title2)
            promoteButton = d2_GetWinObj(
                rows[i].view, 2,
                io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN,
                             rows[i].ch->id));
        }
      }
    }
    if (d2_PointerObj == hireButton && sel != -1) {
      job = he_FindEvent(2, 0, HE_ARBEITER_EINSTELLEN, 3, bld->id);
      if (job != 0) {
        job->tourCounters[sel] = 1;
      } else {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_ARBEITER_EINSTELLEN;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.hireRows[sel] = 1;
        if (gm_IsHomeType(bld) != 0)
          msg.hireRoom = -1;
        else
          msg.hireRoom = sv_PanelShown->objId;
        msg.hireFlag = 0;
        msg.hireTitle = 0x13;
        cm_SendLongMessage(&msg);
      }
      sel = -1;
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
    } else if (d2_PointerObj == fireButton && sel != -1) {
      if (sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_PERSONALBUCH_ENTLASSEN], 1) !=
          0) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_ENTLASSEN;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.arg[0] = rows[sel].ch->netId;
        cm_SendLongMessage(&msg);
        sel = -1;
      }
    } else if (d2_PointerObj == promoteButton && sel != -1) {
      c = rows[sel].ch;
      if (c->jobDays < 4) {
        txt_Format(text, TXT_MN_PERSONALBUCH_OPTIONEN_BEFOERDERN + 2, 4);
        sv_MessageBox((intptr_t)text, 0);
      } else {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_BEFOERDERN;
        msg.flags = 2;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.arg[0] = c->netId;
        cm_SendLongMessage(&msg);
        sel = -1;
      }
    }
  }
  if (radio != -1)
    d2_RadioClear(radio);
  sv_CloseBook(book);
  sv_CameraFollow();
}
/* 0x5ad000, asks the player for a helper's bonus amount in the "misc\Messagebox" form with a percent slider
   (336 B, ai_HelperBook): as ai_AskBonusAmount with the text 0x4141 and the message box of txt_Ptrs[TXT_MN_GEHILFENBUCH_PRAEMIE_FEEDBACK];
   sv_CheckGoodAmount gates the box for the player (good 0x140), the window's text 0x4141, the player's goods
   value (clamped at 0x12c0) / 32 as the slider, the frame pump sv_RunFrame (sv_FrameMask): a click 0 confirms
   (the slider's value), 1 or a pressed key cancels; a right button release (dm_L.rup) pops it; returns the click
   result */

int ai_AskHelperBonus(void) {
  int mask;
  int ret;
  int win;
  int ctrl;
  int v;

  ret = 0;
  mask = sv_FrameMask;
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], 0x140, ai_OwnPlayer) == 0)
    return 0;
  win = d2_OpenForm(0, 0, "misc\\Messagebox");
  ctrl = d2_GetWinObj(win, 0,
                      io_PrintText(TXT_MN_GEHILFENBUCH_PRAEMIE, ai_OwnPlayer));
  v = gm_GetGoodsValue(&ai_Chars[ai_PlayerId]);
  if (v >= 0x12c0)
    v = 0x12c0;
  d2_SetObjValue(ctrl, 10, v / 32, 10);
  d2_CentreViewWindows(win);
  while (sv_RunFrame(ai_AskHelperBonus, mask) != 0) {
    if (d2_ClickId != D2CLICK_TEXT) {
      if (d2_ClickId == 1 || dii_Last == DIK_ESCAPE) {
        sv_PopRequest = 1;
        ret = 0;
      }
    } else {
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEHILFENBUCH_PRAEMIE_FEEDBACK],
                    4);
      sv_PopRequest = 1;
      ret = d2_GetObjValue(ctrl);
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  d2_CloseView(win);
  return ret;
}
/* 0x5ad150, the helpers' book of the building bld (ob_GEHILFENBUCH, the book model model; 4322 B; the
   graveyard's trade contact opens it): the mercenary book's layout ("Buch\Soeldnerbuch_1", "Buch\Personalbuch_2"
   .. _4, the page texts 0x413d / 0x4143, the bonus button 0x413e) with the personnel book's master row (the text
   0x1a2d above it) and cart list. Every frame (sv_RunFrame, this, 0x677c7) the book, its keys and the carts; on
   page 1 the bonus (ai_AskHelperBonus split over the helpers, the group "pay_worker"), the master row following
   the building's master and a click on it (the hire button 0x1a22 sends the master request 7 with the text
   0x1939, the fire button 0x1a21 the message 0x31 after the question 0x1a36). The helper rows are refilled from
   gm_ListWorkers' second list (the workers of the type's second title, those without a job; the mercenary book
   reads the third list); a click on a helper offers
   the dismissal 0x413f, which after the question 0x4140 takes 1000 of its health (gm_AddHealth). At the end the
   radio group is cleared, the book closed and the camera follows */

void ai_HelperBook(AIBLD *bld, char *model) {
  int i;
  int pg;
  int *vp;
  SVBOOK *book;
  int dismissButton;
  int sel;
  int n;
  int halfW;
  int radio;
  int fireMasterButton;
  AIBTYPE *bt;
  int nWorkers;
  int hireMasterButton;
  int bonusButton;
  G9DOMIZILROW masterRow;
  AIMSG msg;
  G9DOMIZILROW rows[12];
  char masterText[0x60];
  char nameText[0x80];
  char hireText[0x80];
  char emptyText[0x80];
  int workers[38];
  char masterName[0x60];
  char ownerName[0x60];
  char text1[0x200];
  char text2[0x400];
  G9DOMIZILROW oldRows[12];
  int halfH;
  int j;
  int r;
  int k;
  int y;
  int px;
  int pic;
  int t;
  int per;
  int rel;
  int amount;
  int cost;
  int v;
  double f;
  AICHAR *master;
  AICHAR *c;
  AIJOB *job;
  AICHAR *owner;

  nWorkers = 0;
  dismissButton = -1;
  sel = -1;
  radio = -1;
  fireMasterButton = -1;
  hireMasterButton = -1;
  bt = &ai_BTypesPtr[bld->type];
  book = sv_OpenBook(model, "Buch", 4, "Buch\\Soeldnerbuch_1",
                     "Buch\\Personalbuch_2", "Buch\\Personalbuch_3",
                     "Buch\\Personalbuch_4");
  sv_UpdateBook(book);
  io_CharacterName(bld->owner, 1, 2, ownerName);
  io_CharacterName(bld->masterId, 1, 2, masterName);
  master = gm_FindCharacterByMaster(bld);
  if (master == 0)
    strcpy(masterText, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
  else
    io_CharacterName(master->id, 1, 1, masterText);
  d2_SetForm(book->views[0], 3);
  io_PrintText((intptr_t)"$7A");
  io_PrintText((intptr_t)"$6A");
  bonusButton = d2_GetWinObj(
      book->views[0], 3, io_PrintText(TXT_MN_GEHILFENBUCH_OPTIONEN_PRAEMIE));
  d2_SetForm(book->views[0], 3);
  for (i = 0; i < 4; i++) {
    d2_SetForm(book->views[i], 1);
    io_PrintText(TXT_MN_GEHILFENBUCH_UEBERSCHRIFT);
    if (i == 0)
      d2_SetForm(book->views[0], 5);
    else
      d2_SetForm(book->views[i], 4);
    io_PrintText((intptr_t)"%s %i", TXT_MN_GEHILFENBUCH_SEITE, i + 1);
  }
  d2_SetForm(book->views[2], 3);
  {
    D2WIN *w = &d2_WinsTbl[d2_LastWindow];
    halfW = w->w / 2;
    halfH = w->h / 2;
  }
  for (i = 0; i < 12; i++) {
    rows[i].ch = 0;
    rows[i].pic = -1;
  }
  j = 0;
  pg = 1;
  vp = &book->views[1];
  for (i = 0; i < 12; i++) {
    if (i >= bt->k232 + bt->k231)
      break;
    r = j / 2;
    if (r >= 2) {
      j = 0;
      r = 0;
      pg++;
      vp++;
      if (pg > 3)
        break;
    }
    d2_SetForm(*vp, 3);
    rows[i].view = *vp;
    rows[i].x = j % 2 * halfW + 0x10;
    rows[i].y = r * halfH + 0x11;
    y = rows[i].y;
    px = rows[i].x + 0x18;
    pic = d2_WinOpenPic(px, y, 0x5db, d2_LastWindow);
    rows[i].pic = pic;
    if (i == 0)
      radio = d2_CreateRadioGroup(1, pic);
    else
      d2_RadioAdd(radio, pic);
    t = d2_CreateWinText(px - 0x36, y - 0x11,
                         txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND], d2_LastWindow);
    rows[i].text = t;
    d2_Objs_ptr[pic].interactive = 1;
    d2_Objs_ptr[t].w = 0xa0;
    d2_Objs_ptr[t].centred = 1;
    t = d2_CreateWinText(px - 0x36, y + 0x44, "", d2_LastWindow);
    rows[i].name = t;
    rows[i].ch = 0;
    d2_Objs_ptr[t].w = 0xa0;
    d2_Objs_ptr[t].centred = 1;
    rows[i].icon = -1;
    rows[i].slider = -1;
    for (k = 0; k < 6; k++)
      rows[i].ctrl28[k] = -1;
    j++;
  }
  n = i;
  d2_SetForm(book->views[0], 3);
  ai_CreatePersonnelRow(d2_LastWindowPtr->w / 2 - 0x18, 0x20, &masterRow);
  i = d2_CreateWinText(masterRow.x, masterRow.y - 0x20,
                       txt_Ptrs[TXT_MN_PERSONALBUCH_STATISTIK + 3],
                       d2_LastWindow);
  d2_Objs_ptr[i].centred = 1;
  d2_Objs_ptr[i].w = 0x64;
  ai_ShowBldCarts(book, bld);
  d2_SetPointerSprite(0, 0);
  while (sv_RunFrame(ai_HelperBook, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    sv_UpdateBook(book);
    sv_BookKeys(book);
    ai_UpdateBldCarts(book, bld);
    if (dii_Last == DIK_RIGHT)
      sv_BookForward(book);
    if (dii_Last == DIK_LEFT)
      sv_BookBack(book);
    if (book->page == 0) {
      if (d2_ClickId != -1 && d2_PointerObj == bonusButton && nWorkers != 0) {
        amount = ai_AskHelperBonus();
        if (amount != 0) {
          per = amount / nWorkers;
          rel = per / 3;
          if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId],
                                 gm_PlayerFactor(amount, ai_OwnPlayer),
                                 ai_OwnPlayer) != 0) {
            for (i = 0; i < n; i++) {
              if (rows[i].ch != 0) {
                cm_BeginGroup("pay_worker");
                cm_SendMoveGoods(rows[i].ch->netId, -1, ai_OwnPlayer,
                                 gm_PlayerFactor(per, ai_OwnPlayer));
                cm_SendRelations(ai_Chars[ai_PlayerId].netId, rows[i].ch->netId,
                                 rel, 0);
                cm_EndGroup("pay_worker");
              }
            }
            cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                             gm_PlayerFactor(amount, ai_OwnPlayer));
          }
        }
      }
      master = gm_FindCharacterByMaster(bld);
      if (master != 0 && master->id != ai_PlayerId && master->health != 0 &&
          masterRow.icon == -1) {
        masterRow.ch = master;
        ai_FillPersonnelRow(master, &masterRow, 0);
      } else if ((master == 0 || master->health == 0) && masterRow.icon != -1) {
        masterRow.ch = 0;
        ai_DomizilFreeRow(&masterRow);
        dismissButton = -1;
      }
      if (d2_ClickId != -1) {
        if (d2_PointerObj == masterRow.pic && masterRow.pic != -1) {
          for (k = 0; k < 3; k++) {
            d2_SetForm(book->views[k], 2);
            io_PrintText((intptr_t)"$C");
          }
          dismissButton = -1;
          /* @original the master row selects i, the index an earlier loop left (the row count n or the bonus loop's
             end), not a row of its own: the original stores the same register (byte) */
          sel = i;
          if (masterRow.ch == 0 && masterRow.state != 2) {
            owner = &ai_Chars[bld->owner];
            cost = (int)gm_JobCost(owner, bld->type, 0, -1);
            d2_SetForm(masterRow.view, 2);
            hireMasterButton =
                d2_GetWinObj(masterRow.view, 2,
                             io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN,
                                          cost, bt->jobs[0] + TXT_BERUFE_MAENNLICH));
          } else if (masterRow.state == 1) {
            d2_SetForm(masterRow.view, 2);
            io_PrintText((intptr_t)"$C");
            fireMasterButton = d2_GetWinObj(
                masterRow.view, 2,
                io_PrintText(TXT_MN_PERSONALBUCH_OPTIONEN_ENTLASSEN,
                             masterRow.ch->id));
          }
        }
        if (d2_ClickId != -1 && d2_PointerObj == hireMasterButton &&
            master == 0) {
          for (job = he_FindEvent(2, 0, HE_MEISTER_EINSTELLEN, 3, bld->id); job != 0;
               job = he_NextEvent())
            if (job->hireJob == 0)
              break;
          if (job == 0) {
            memset(&msg, 0, sizeof(msg));
            msg.type = HE_MEISTER_EINSTELLEN;
            msg.flags = 1;
            msg.to = ai_Chars[ai_PlayerId].netId;
            msg.fromId = bld->id;
            msg.time = ai_Time_rec;
            msg.hireMaster = 1;
            if (gm_IsHomeType(bld) != 0)
              msg.hireMasterRoom = -1;
            else
              msg.hireMasterRoom = sv_PanelShown->objId;
            msg.hireTitle = 0;
            cm_SendLongMessage(&msg);
            txt_Format(text1,
                       TXT_MN_MEISTERBRIEF_INFORMATION_INSERAT_RUECKMELDUNG,
                       ai_BTypesPtr[bld->type].jobs[0] + TXT_BERUFE_MAENNLICH);
            sv_MessageBox((intptr_t)text1, 0);
          }
        }
      }
    }
    if (d2_ClickId != -1 && d2_PointerObj == fireMasterButton &&
        masterRow.ch != 0 &&
        sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_PERSONALBUCH_ENTLASSEN], 1) !=
            0) {
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
      memset(&msg, 0, sizeof(msg));
      msg.type = HE_ENTLASSEN;
      msg.flags = 1;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.fromId = bld->id;
      msg.time = ai_Time_rec;
      msg.arg[0] = masterRow.ch->netId;
      cm_SendLongMessage(&msg);
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
      dismissButton = -1;
      fireMasterButton = -1;
      sel = -1;
    }
    memcpy(oldRows, rows, sizeof(rows));
    for (k = 0; k < n; k++)
      rows[k].ch = 0;
    nWorkers = gm_ListWorkers(bld, workers);
    for (i = 0; i < 12; i++) {
      v = workers[0xd + i];
      if (v != 0xffff && ai_Chars[v].jobId == 0) {
        for (k = 0; k < n; k++)
          if (rows[k].ch == &ai_Chars[v])
            break;
        if (k >= n) {
          for (k = 0; k < n; k++) {
            if (rows[k].ch == 0) {
              rows[k].ch = &ai_Chars[v];
              break;
            }
          }
        }
      }
    }
    for (k = 0; k < n; k++) {
      if (rows[k].ch != oldRows[k].ch) {
        if (rows[k].icon != -1) {
          d2_RemoveObj(rows[k].icon);
          rows[k].icon = -1;
        }
        if (rows[k].slider != -1) {
          d2_RemoveObj(rows[k].slider);
          rows[k].slider = -1;
        }
        for (i = 0; i < 6; i++) {
          if (rows[k].ctrl28[i] != -1) {
            d2_RemoveObj(rows[k].ctrl28[i]);
            rows[k].ctrl28[i] = -1;
          }
        }
      }
    }
    job = he_FindEvent(2, 0, HE_ARBEITER_EINSTELLEN, 3, bld->id);
    for (i = 0; i < n; i++) {
      c = rows[i].ch;
      if (c != 0) {
        if (rows[i].icon == -1) {
          d2_SetForm(rows[i].view, 3);
          rows[i].icon = d2_WinOpenPic(rows[i].x + 0x1a, rows[i].y, c->picture, d2_LastWindow);
          io_CharacterName(c->id, 1, 1, nameText);
          d2_SetObjText(rows[i].text, nameText);
          d2_Objs_ptr[rows[i].text].centred = 1;
          d2_Objs_ptr[rows[i].text].w = 0xa0;
          rows[i].slider =
              d2_WinOpenSlider(rows[i].x + 0xc, rows[i].y + 0x32, 0x40, 0, 100,
                               0x75, 0x42, d2_LastWindow);
          rows[i].state = 1;
          d2_Objs_ptr[rows[i].slider].clickDisabled = 1;
        }
        if (rows[i].slider != -1) {
          v = gm_Opinion(ai_PlayerId, c->id);
          f = (v + 128.0) * 100.0;
          d2_SetObjValue(rows[i].slider, 0, 100, (int)(f / 255.0));
        }
      } else if (job != 0 && job->hireTitle == 0x13 &&
                 job->tourCounters[i] != 0) {
        strcpy(hireText, txt_Ptrs[TXT_MN_PERSONALBUCH_OPTIONEN_SUCHEN + 2]);
        rows[i].state = 2;
        d2_SetObjText(rows[i].text, hireText);
        d2_Objs_ptr[rows[i].text].w = 0xa0;
        d2_Objs_ptr[rows[i].text].h = 0x28;
      } else {
        if (rows[i].icon != -1) {
          d2_RemoveObj(rows[i].icon);
          rows[i].icon = -1;
        }
        if (rows[i].slider != -1) {
          d2_RemoveObj(rows[i].slider);
          rows[i].slider = -1;
        }
        for (k = 0; k < 6; k++) {
          if (rows[i].ctrl28[k] != -1) {
            d2_RemoveObj(rows[i].ctrl28[k]);
            rows[i].ctrl28[k] = -1;
          }
        }
        strcpy(emptyText, txt_Ptrs[TXT_MN_PERSONALBUCH_NIEMAND]);
        rows[i].state = 0;
        d2_SetObjText(rows[i].text, emptyText);
        d2_Objs_ptr[rows[i].text].w = 0xa0;
        d2_Objs_ptr[rows[i].text].h = 0x28;
        d2_SetObjText(rows[i].name, "");
      }
    }
    if (dismissButton != -1 && sel != -1 && rows[sel].ch == 0) {
      sel = -1;
      dismissButton = -1;
      for (k = 0; k < 3; k++) {
        d2_SetForm(book->views[k], 2);
        io_PrintText((intptr_t)"$C");
      }
    }
    if (d2_ClickId == -1)
      continue;
    for (i = 0; i < 12; i++) {
      if (rows[i].pic == d2_PointerObj) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        sel = i;
        dismissButton = -1;
        if (rows[i].ch != 0 && rows[i].state == 1) {
          d2_SetForm(rows[i].view, 2);
          io_PrintText((intptr_t)"$C");
          dismissButton = d2_GetWinObj(
              rows[i].view, 2,
              io_PrintText(TXT_MN_GEHILFENBUCH_OPTIONEN_EINSCHLAEFERN,
                           rows[i].ch->id));
        }
      }
    }
    if (d2_PointerObj == dismissButton && sel != -1) {
      c = rows[sel].ch;
      txt_Format(text2, TXT_MN_GEHILFENBUCH_OPTIONEN_EINSCHLAEFERN_FEEDBACK,
                 c->id);
      if (sv_MessageBox((intptr_t)text2, 1) != 0) {
        for (k = 0; k < 3; k++) {
          d2_SetForm(book->views[k], 2);
          io_PrintText((intptr_t)"$C");
        }
        gm_AddHealth(c->id, -1000);
        sel = -1;
      }
    }
  }
  if (radio != -1)
    d2_RadioClear(radio);
  sv_CloseBook(book);
  sv_CameraFollow();
}

int gm_LevelPayout(int v, int kind);

/* 0x5ae240, the new cart purchase window "Handel\Handel_Transport_neuer_Karren" of the building bld (808 B;
   ai_TransportWindow opens it): with three carts already (gm_BuildingCarts) only the text 0xf1 (3); else the three
   cart kinds as a radio group (the texts 0xd8, the frame 0x70b / 0x741) and the buy button 0xdb, captioned 0xda
   with the chosen kind's name (0xc10 + 2 * kind) and price (gm_ItemPrice of the item 0x134 + kind). Buying asks
   0xd9 (the price and the name in the order of the language), pays the price (cm_SendMoveGoodsUnchecked), counts
   it in the player's record (AIFIN.cartSpent) and moves the item to the building (cm_SendExSellObject), then
   closes; the frame pump is sv_RunFrame (this, 0x677c7) */

void ai_BuyCartWindow(AIBLD *bld) {
  int buyButton;
  int list;
  int ids[3];
  char text[0x200];
  char text2[0x400];
  int win;
  int price;
  int item;
  int kind;
  int k;
  AIFIN *fin;

  kind = 0;
  if (gm_BuildingCarts(bld, 0) >= 3) {
    txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_ZUVIELE_KARREN, 3);
    sv_MessageBox((intptr_t)text, 0);
    return;
  }
  win = d2_OpenForm(0, 0, "Handel\\Handel_Transport_neuer_Karren");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  io_PrintText(TXT_M_HANDEL_TRANSPORT_MB_KARREN_BESTELLEN);
  ids[0] = d2_GetWinObj(win, 1, 0);
  ids[1] = d2_GetWinObj(win, 1, 1);
  ids[2] = d2_GetWinObj(win, 1, 2);
  d2_SetForm(win, 0);
  sv_OpenWindowFrame(d2_LastWindow, 0x70b, 0x741);
  d2_SetForm(win, 3);
  buyButton = d2_GetWinObj(
      win, 3, io_PrintText(TXT_M_HANDEL_TRANSPORT_CMD_BUY_TRANSPORT));
  list = d2_CreateRadioGroup(3, ids[0], ids[1], ids[2]);
  d2_RadioSelect(list, 0);
  do {
    if (d2_ClickId >= 0x5e2 && d2_ClickId <= 0x5e4) {
      for (k = 0; k < 3; k++)
        if (d2_PointerObj == ids[k])
          kind = k;
    } else if (d2_ClickId == D2CLICK_TEXT && d2_PointerObj == buyButton) {
      item = kind + 0x134;
      price = (int)gm_ItemPrice(item, 100);
      if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) !=
          0) {
        switch (ls_GetLanguage()) {
        case 0:
          txt_Format(text2, TXT_M_HANDEL_TRANSPORT_MB_KARREN_BESTELLEN + 1,
                     price, kind * 2 + TXT_OBJ_KARREN_NAME);
          break;
        case 1:
          txt_Format(text2, TXT_M_HANDEL_TRANSPORT_MB_KARREN_BESTELLEN + 1,
                     kind * 2 + TXT_OBJ_KARREN_NAME, price);
          break;
        }
        if (sv_MessageBox((intptr_t)text2, 0x101) != 0) {
          cm_SendMoveGoodsUnchecked(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, price);
          fin = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
          if (fin != 0)
            fin->cartSpent += price;
          cm_SendExSellObject(bld->id, -1, item, 1, ai_OwnPlayer, 0);
          sv_PopRequest = 1;
        }
      }
    }
    if (d2_arRadios[list].sel != -1) {
      price = (int)gm_ItemPrice(kind + 0x134, 100);
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_KARREN_BESTELLEN + 2,
                 kind * 2 + TXT_OBJ_KARREN_NAME, price);
      d2_SetCaption(buyButton, text);
      d2_CenterObj(buyButton);
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_BuyCartWindow, 0x677c7) != 0);
  d2_CloseView(win);
  d2_RadioClear(list);
}
/* 0x5ae570, sells the n carts carts selected in the transport window (317 B): none or more than 0x20: nothing;
   the price is 40 % of the sum of their item prices (gm_ItemPrice by the goods id and the fill); the question
   0xdc names the count and, for one cart, its goods (0x9a8 + 2 * id), for more the text 0xc10, with the price
   in the order of the language (ls_GetLanguage); confirmed (0x101), the carts are freed (gm_FreeObject) and the
   price is paid to the player (cm_SendMoveGoods from the bank) */

void ai_SellCarts(int n, AIOBJ **carts) {
  char text[0x400];
  int sum;
  int price;
  int i;

  if (n > 0x20 || n == 0)
    return;
  sum = 0;
  for (i = 0; i < n; i++)
    sum += gm_ItemPrice(carts[i]->id, carts[i]->fill);
  price = (int)(sum * 0.4);
  switch (ls_GetLanguage()) {
  case 0:
    if (n > 1)
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_KARREN_VERKAUFEN, price, n,
                 TXT_OBJ_KARREN_NAME);
    else
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_KARREN_VERKAUFEN, price, n,
                 carts[0]->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    break;
  case 1:
    if (n > 1)
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_KARREN_VERKAUFEN, n, TXT_OBJ_KARREN_NAME,
                 price);
    else
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_KARREN_VERKAUFEN, n,
                 carts[0]->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME, price);
    break;
  }
  if (sv_MessageBox((intptr_t)text, 0x101) != 0) {
    for (i = 0; i < n; i++)
      gm_FreeObject(carts[i]);
    cm_SendMoveGoods(ai_Chars[ai_PlayerId].netId, -1, ai_OwnPlayer, price);
  }
}
/* 0x5ae6b0, sends the transport order of a cart from one building to another (440 B, ai_TransportWindow per
   picked cart): the cart's carrier events (kind 0x11, key 3 = the cart's objId) end now (the game clock, stage
   -1); the script must confirm the order (ai_ScriptQuery 0x24 on the destination); the message 0xf to the
   character who (its netId; flags 2, the clock + 1 s) names the cart, the source and the destination building ids
   and the escort; an escort is paid for (gm_LevelPayout of the goods' value, cm_SendMoveGoodsUnchecked) and the
   fee returned; the player's own order steps the campaign (event 0x24); 0 when the script refuses */

int ai_SendTransportOrder(unsigned int who, AIOBJ *cart, AIBLD *from,
                          AIBLD *to) {
  int fee = 0;
  AIMSG msg;
  AIRECIPE goods;
  AIJOB *ev;

  ev = he_FindEvent(2, 3, cart->objId, 0, HE_MESSAGEBOX);
  while (ev != 0) {
    ev->end = ai_Time_rec;
    ev->stage = -1;
    ev = he_NextEvent();
  }
  if (ai_ScriptQuery(0x24, to, 0, 0) == 1) {
    memset(&msg, 0, sizeof(msg));
    msg.type = HE_TRANSPORT;
    msg.to = ai_Chars[who].netId;
    msg.fromId = -1;
    msg.flags = 2;
    msg.time = ai_Time_rec;
    gm_AddTime(&msg.time, 0, 0, 1);
    msg.car = cart->objId;
    msg.n = from->id;
    msg.ch = to->id;
    msg.dst[5] = cart->escort;
    lc_Settings.escort = (char)msg.dst[5];
    cm_SendLongMessage(&msg);
    if (cart->escort != 0) {
      gm_StallGoodsList(cart, &goods);
      fee = gm_LevelPayout(goods.value, cart->escort);
      cm_SendMoveGoodsUnchecked(-1, ai_Chars[who].netId, ai_OwnPlayer, fee);
    }
    if (who == ai_PlayerId)
      ai_CampaignStep(0x24, to, 0, 0);
  }
  return fee;
}
/* 0x5ae870, makes the transport order of a cart due now (100 B): walks the events of the kind 0xf (he_FindEvent
   (1, 0, 0xf)); the one whose +0xac is the cart's object id (+2) gets the game clock as its end time (+0x52 ..
   0x5e) and is posted (cm_SendExSetHE (-1, it)); the transport window calls it for each cart of the picked
   building before it sends the new order (ai_SendTransportOrder) */

void ai_TransportOrderDue(AIOBJ *cart) {
  AIJOB *ev;

  ev = he_FindEvent(1, 0, HE_TRANSPORT);
  while (ev != 0) {
    if (ev->u.id == cart->objId) {
      ev->end = ai_Time_rec;
      cm_SendExSetHE(-1, ev);
      return;
    }
    ev = he_NextEvent();
  }
}
#pragma pack(push, 1)
#pragma pack(pop)

/* 0x5ae8e0, whether a transport cart is at its building (192 B, he_RunTrade / ai_TransportWindow): the cart's
   scene character (AIOBJ.sceneObj) whose body stands within 1350.0 of the building's scene object (AIBLD.object)
   and which runs no action (CHARACTER.actions 0) is there; else the cart's ownerId chain is resolved with
   gm_FindById: a building answers whether it is bld, an object follows its ownerId, a character ends it */

int ai_CartAtBuilding(AIBLD *bld, AIOBJ *cart) {
  CHARACTER *rec;
  D3OBJECT *obj;
  D3VECTOR4 v;
  AIBLD *hitBld;
  AIOBJ *hitObj;
  AICHAR *out;
  int id;

  rec = cart->sceneObj;
  if (rec == 0)
    return 0;
  obj = bld->object;
  if (obj != 0) {
    d3_PointToWorld(obj, &obj->pos, &v.v);
    if (d3_VecEqual(&rec->obj->pos, &v.v, 1350.0f) != 0) {
      if (rec->actions == 0)
        return 1;
    }
  }
  id = cart->ownerId;
  while (id != -1) {
    if (gm_FindById(&hitBld, &hitObj, &out, id) == 0)
      return 0;
    if (hitBld != 0)
      return hitBld == bld;
    if (hitObj != 0)
      id = hitObj->ownerId;
    if (out != 0)
      return 0;
  }
  return 0;
}
/* 0x5ae9a0, the transport of the picked goods between a warehouse and the building bld ("ob_TransportFromLager",
   1643 B, ai_TransportWindow): without a source object the warehouse lagerId (gm_Query kind 7 by id) takes
   the goods (gm_FreeStallCapacity: what fits), else the source gives them (gm_TakeableCount); the goods grids
   ai_ProdGoods2 then ai_ProdGoods are walked, each slot with a picked amount (its check control) is priced
   when priced is set (the goods price at the market class 0xa * 1.1, else * bld->priceFactor; the modes 2 / 4
   at the building's player slot), checked against the player's money (sv_CheckGoodAmount of the total over
   factor), and a factor whose change to the total is below gm_PlayerFactor (1, player) becomes 1.0; the mode
   bits 8 / 1 need the script's consent (ai_ScriptQuery 0x29 / 0x27, 0x2a / 0x25 for a source or the warehouse,
   then ai_CampaignStep); the move goes out as cm_SendExSellObject (lagerId, the cart, the goods, n, player,
   the price over factor), a changed price shows the text 0xec with the difference and plays
   "RollenKurz_s_01", and the slot's control drops by n. The moves are one send group, waited for; 1 */

int ai_TransportFromLager(int lagerId, AIOBJ *cart, AIBLD *bld, int priced,
                          AICHAR *source, float factor, unsigned char player,
                          unsigned int mode) {
  float total;
  float price;
  AIOBJ *lager;
  AIBTYPE *bt;
  char text[256];
  LCPRODSLOT *slot;
  int n;
  int limit;
  int i;

  lager = 0;
  bt = 0;
  if (bld != 0)
    bt = &ai_BTypesPtr[bld->type];
  if (source == 0) {
    lager = gm_Query(0, 2, 7, 1, lagerId);
    if (lager == 0) {
      err_Message("ob_TransportFromLager(): Could not find lager by id...");
      return 0;
    }
  }
  cm_BeginSendGroup();
  for (i = 0; i < 8; i++) {
    slot = &ai_ProdGoods2[i];
    if (slot->check == -1 || d2_GetObjValue(slot->check) == 0)
      continue;
    n = d2_GetObjValue(slot->check);
    if (source == 0) {
      if (lager != 0)
        n = gm_FreeStallCapacity(lager, slot->good, n);
    } else {
      n = gm_TakeableCount(source, slot->good, n);
    }
    if (n <= 0)
      continue;
    if (priced != 0) {
      if (bt->kind == gt_MARKTPLATZ)
        price = gm_GoodsPrice(slot->good, player) * 1.1;
      else
        price = gm_GoodsPrice(slot->good, player) * bld->priceFactor;
      if (mode == 2 || mode == 4)
        price = gm_GoodsPrice(slot->good, (unsigned char)bld->playerSlot);
    } else {
      price = 0.0f;
    }
    total = n * price;
    if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], (int)(1.0f / factor * total),
                           player) == 0)
      continue;
    if (slot->amount < 0)
      continue;
    limit = gm_PlayerFactor(1, player);
    if (abs((int)(1.0f / factor * n * price - total)) < limit)
      factor = 1.0f;
    if (mode & 8) {
      if (source != 0) {
        if (ai_ScriptQuery(0x29, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x29, bld, 0, slot->good);
      } else {
        if (ai_ScriptQuery(0x27, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x27, bld, 0, slot->good);
      }
    } else if (mode & 1) {
      if (source != 0) {
        if (ai_ScriptQuery(0x2a, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x2a, bld, 0, slot->good);
      } else {
        if (ai_ScriptQuery(0x25, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x25, bld, 0, slot->good);
      }
    }
    cm_SendExSellObject(lagerId, cart->objId, slot->good, n, player,
                        (int)(price / factor));
    if (price != 0.0f && factor != 1.0) {
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_BONUS,
                 (int)(total * factor - total));
      sv_SetStatusText(text);
      sb_PlaySample(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
    }
    d2_SetObjValue(slot->check, 0, slot->amount,
                   d2_GetObjValue(slot->check) - n, 0);
  }
  for (i = 0; i < 16; i++) {
    slot = &ai_ProdGoods[i];
    if (slot->check == -1 || d2_GetObjValue(slot->check) == 0)
      continue;
    n = d2_GetObjValue(slot->check);
    if (source == 0)
      n = gm_FreeStallCapacity(lager, slot->good, n);
    else
      n = gm_TakeableCount(source, slot->good, n);
    if (n <= 0)
      continue;
    if (priced != 0)
      price = gm_GoodsPrice(slot->good, player) * bld->priceFactor;
    else
      price = 0.0f;
    total = n * price;
    if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], (int)(1.0f / factor * total),
                           player) == 0)
      continue;
    if (slot->amount < 0)
      continue;
    limit = gm_PlayerFactor(1, player);
    if (abs((int)(1.0f / factor * n * price - total)) < limit)
      factor = 1.0f;
    if (mode & 8) {
      if (source != 0) {
        if (ai_ScriptQuery(0x29, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x29, bld, 0, slot->good);
      } else {
        if (ai_ScriptQuery(0x27, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x27, bld, 0, slot->good);
      }
    } else if (mode & 1) {
      if (source != 0) {
        if (ai_ScriptQuery(0x2a, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x2a, bld, 0, slot->good);
      } else {
        if (ai_ScriptQuery(0x25, bld, 0, slot->good) == 0)
          continue;
        ai_CampaignStep(0x25, bld, 0, slot->good);
      }
    }
    cm_SendExSellObject(lagerId, cart->objId, slot->good, n, player,
                        (int)(price / factor));
    if (price != 0.0f && factor != 1.0) {
      txt_Format(text, TXT_M_HANDEL_TRANSPORT_MB_BONUS,
                 (int)(total * factor - total));
      sv_SetStatusText(text);
      sb_PlaySample(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
    }
    d2_SetObjValue(slot->check, 0, slot->amount,
                   d2_GetObjValue(slot->check) - n, 0);
  }
  cm_EndSendGroup();
  while (cm_SendGroupState() == 0)
    sv_PumpNet();
  return 1;
}
/* 0x5af010, the transport window's goods total (388 B): every picked slot of the goods grids ai_ProdGoods2 and
   ai_ProdGoods adds its amount (its check control) times the goods price at the owner (the building's player
   slot for the kind 0x47, else ai_OwnPlayer), times 1.1 at the market class 0xa, else times bld->priceFactor;
   the modes 2 / 4 take the plain price at the building's player slot instead. sv_PendingMoney becomes the
   negated total. The second argument is not read */

void ai_TransportGoodsTotal(AIBLD *bld, float factor, int mode) {
  int n;
  LCPRODSLOT *slot;
  int i;
  float price;
  int owner;
  AIBTYPE *bt;
  float sum;

  sum = 0.0f;
  bt = &ai_BTypesPtr[bld->type];
  if (bld->type == gb_KONTOR)
    owner = bld->playerSlot;
  else
    owner = ai_OwnPlayer;
  for (i = 0; i < 8; i++) {
    slot = &ai_ProdGoods2[i];
    if (slot->check == -1 || d2_GetObjValue(slot->check) == 0)
      continue;
    n = d2_GetObjValue(slot->check);
    if (n == 0)
      continue;
    if (bt->kind == gt_MARKTPLATZ)
      price = gm_GoodsPrice(slot->good, owner) * 1.1;
    else
      price = gm_GoodsPrice(slot->good, owner) * bld->priceFactor;
    if (mode == 2 || mode == 4)
      price = gm_GoodsPrice(slot->good, (unsigned char)bld->playerSlot);
    sum += n * price;
  }
  for (i = 0; i < 16; i++) {
    slot = &ai_ProdGoods[i];
    if (slot->check == -1 || d2_GetObjValue(slot->check) == 0)
      continue;
    n = d2_GetObjValue(slot->check);
    if (n == 0)
      continue;
    if (bt->kind == gt_MARKTPLATZ)
      price = gm_GoodsPrice(slot->good, owner) * 1.1;
    else
      price = gm_GoodsPrice(slot->good, owner) * bld->priceFactor;
    if (mode == 2 || mode == 4)
      price = gm_GoodsPrice(slot->good, (unsigned char)bld->playerSlot);
    sum += n * price;
  }
  sv_PendingMoney = -sum;
}
/* 0x5af1a0, a forwarder of 0x5af1d0 with the mode 1 (16 B) */

int ai_OpenTransport(AIBLD *building) {
  return ai_TransportWindow(building, 1);
}
/* 0x5af1b0, a forwarder of 0x5af1d0 with the mode 2 (16 B) */

int ai_OpenTransportSell(AIBLD *building) {
  return ai_TransportWindow(building, 2);
}
/* 0x5af1c0, a forwarder of 0x5af1d0 with the mode 4 (16 B) */

int ai_OpenTransportBuy(AIBLD *building) {
  return ai_TransportWindow(building, 4);
}
typedef struct
    LCCARTROW { /* 0xf0 bytes, a cart row of the transport window (ai_TransportWindow's 16) */
  AIOBJ *cart; /* 0x00, the cart, 0: a free row */
  AIJOB *
      job; /* 0x04, its running transport order (event 0xf, AIJOB.u.id the cart's objId) */
  int selected; /* 0x08, picked for the buttons (a click on the cart picture toggles it) */
  int pic;       /* 0x0c, the cart picture (0x4ae + the cart's kind) */
  int win;       /* 0x10, the child window its goods sit in */
  int slider;    /* 0x14, the fill bar (AIOBJ.fill) */
  int escortPic; /* 0x18, the escort picture 0x5e8 + AIOBJ.escort, its caption the escort's fee */
  int label; /* 0x1c, the route label (patrol on / off text); a click edits the route */
  AIRECIPE goods; /* 0x20, not read by the window */
  int goodsCtl
      [3]; /* 0xd8, per goods slot its input icon (the goods' icon + 0xdf), -1: none */
  int goodsPic[3]; /* 0xe4, per goods slot its stock slider, -1: none */
} LCCARTROW;

/* 0x5af1d0, the transport window "Handel\Handel_Transport" of the building bld (11961 B; ai_OpenTransport /
   ai_OpenTransportSell / ai_OpenTransportBuy pass the modes 1 / 2 / 4, sv_UpdatePanel 1, the market stand 8 |
   1). Mode 8 first opens the market stand's info panel with its seven panel buttons (a click on one picks that
   building and closes the window) and works on ai_MarketBuilding. The goods store the window trades with is
   found in the shown panel object's list or the building's (gm_Query kinds 0xff / 5 / 0x11 / 0x2a / 0x116, the
   modes 2 / 4: 0x1db / 0x1dc); mode 1 has the four buttons send / repair / buy carts / sell carts, the others
   one. Each frame the player's carts at the building (gm_Query kind 0x1d of the cart building src, the market
   class: the building of kind 0x44) fill the 16 rows (LCCARTROW: the cart picture, its fill slider, the escort
   picture whose click cycles AIOBJ.escort 0 .. 2 and the route label that opens rt_EditCartRoute), a row per
   cart with its goods (gm_StallGoodsList) as input icons and sliders; the running transport events 0xf mark
   their carts. A click on a cart picture selects it (or, with the goods list shown, moves the picked goods
   into it, ai_TransportFromLager); dropping goods on the window or the inventory child window moves them
   between the cart, the store and the player's inventory (cm_SendExSellObject, the price at the market class
   0.9, else the building's priceFactor, a random 1 in 4 times the health factor). The send button picks the
   destination on the map (ai_MapPick 0x11) and orders every selected cart there (ai_TransportOrderDue,
   ai_SendTransportOrder; their escort fees summed in the text 0xe3), the repair button refills the selected
   carts (gm_ItemPrice of the cart * 0.008 per missing percent, the message 0x10), the others buy or sell
   carts; 0x527 empties the goods back. sv_PendingMoney follows the goods total (ai_TransportGoodsTotal). */

/* Open (tl): stack slots and registers through the function (a local at esp+0x18 in the TL, 0x1c ours, tl:0x59d150;
   one more stored local at +0xbba); no structural difference found. */
int ai_TransportWindow(AIBLD *bld, unsigned int mode) {
  AIOBJ *stall = 0;
  AIOBJ *marketObj = 0;
  char *goodsRec = 0;
  AIBLD *src = bld;
  AIOBJ *picked = 0;
  int slotX[3][3] = {{0x51, 0, 0}, {0x30, 0x71, 0}, {0x11, 0x52, 0x93}};
  AIRECIPE goods = {0};
  int listShown = 0;
  int market = 0;
  int priced = 0;
  int canTrade = 0;
  int own = 0;
  int dropActive = 0;
  float factor = 1.0f;
  int boxValue = -1;
  int panelBtns[7] = {-1, -1, -1, -1, -1, -1, -1};
  int panelIds[7] = {0x95, 0x92, 0x93, 0x94, 0x97, 0x96, 0x2db};
  int panelForm = -1;
  AIBLD *b = bld;
  unsigned int mode8 = mode & 8;
  unsigned int mode1;
  AIBTYPE *bt, *ht;
  AIBLD *home;
  AIBLD *dest;
  AIOBJ *cart;
  AIOBJ *c;
  AIOBJ *sobj;
  AIJOB *ev;
  LCINVSLOT *s;
  LCCARTROW rows[16];
  AIOBJ *pickCarts[32];
  AIOBJ *sellCarts[32];
  AMOUNTCFG cfg;
  AIMSG msg;
  AITIME due;
  GMDATE date;
  int btns[8];
  int btn0, btn1, btn2, btn3;
  int scrollUp, scrollDown, scrollBar;
  int routeBox, clearBtn;
  int win;
  int owner;
  int pic;
  int i, j, k, n, v, ok;
  int changed;
  int x, y, stock, rowH;
  int match, notFull, item, ctl, max, price, fee, empty,
      maxEmpty, limit;
  float applied, total, sellPrice, loadPrice, unit;
  char esc;
  char text1[0x100];
  char text2[0x100];
  char text3[0x100];
  char text4[0x100];
  char text5[0x100];

  if (mode8) {
    panelForm =
        d2_OpenForm(d2_ScreenWidth - 0x68, 0x106, "panel\\infopanel_marktstand");
    for (i = 0; i < 7; i++) {
      panelBtns[i] = sv_AddPanelButton(
          0, i * 0x18 + 0xc, txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MARKTSTAND + i]);
      if (sv_PanelShown->type == panelIds[i]) {
        d2_Objs_ptr[panelBtns[i]].checked = 1;
        d2_Objs_ptr[panelBtns[i]].highlighted = 1;
      }
    }
    b = ai_MarketBuilding;
  }
  lc_Settings.escort = 0;
  bt = &ai_BTypesPtr[b->type];
  if (sv_PanelShown != 0) {
    mode1 = mode & 1;
    if (mode1) {
      marketObj = gm_Query(sv_PanelShown->list, 2, 0, ob_POTENTIAL, 6);
      if ((stall = gm_Query(sv_PanelShown->list, 2, 4, 5, 6)) == 0 &&
          (stall = gm_Query(sv_PanelShown->list, 1, 4, 0x11)) == 0 &&
          (stall = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE, 6)) == 0)
        stall = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6);
    } else if (mode == 2) {
      stall = gm_Query(sv_PanelShown->list, 2, 0, ob_IMPORTLAGER, 6);
    } else if (mode == 4) {
      stall = gm_Query(sv_PanelShown->list, 2, 0, ob_EXPORTLAGER, 6);
    }
  } else {
    mode1 = mode & 1;
    if (mode1) {
      if ((stall = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE, 6)) == 0)
        stall = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6);
    } else if (mode == 2) {
      stall = gm_Query(b->objList, 2, 0, ob_IMPORTLAGER, 6);
    } else if (mode == 4) {
      stall = gm_Query(b->objList, 2, 0, ob_EXPORTLAGER, 6);
    }
  }
  if (stall != 0)
    goodsRec = (char *)ai_Goods + stall->id * 0x41;
  for (i = 0; i < 16; i++) {
    rows[i].pic = -1;
    rows[i].win = -1;
    rows[i].slider = -1;
    rows[i].escortPic = -1;
    rows[i].cart = 0;
    rows[i].job = 0;
    rows[i].selected = 0;
    for (j = 0; j < 3; j++) {
      rows[i].goodsCtl[j] = -1;
      rows[i].goodsPic[j] = -1;
    }
  }
  ai_CampaignStep(0x23, bld, 0, 0);
  win = d2_OpenForm(0, 0, "Handel\\Handel_Transport");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 4);
  if (mode1) {
    sv_ButtonRow(d2_LastWindow, 0, btns, 4,
                 txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 2],
                 txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 1],
                 txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN],
                 txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 3]);
    btn2 = btns[2];
    btn3 = btns[3];
    owner = ai_OwnPlayer;
    btn1 = btns[1];
    btn0 = btns[0];
  } else {
    sv_ButtonRow(d2_LastWindow, 0, btns, 1,
                 txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 2]);
    btn0 = btns[0];
    btn1 = -1;
    btn2 = -1;
    btn3 = -1;
    owner = b->playerSlot;
  }
  d2_SetForm(win, 0);
  if (mode == 2) {
    priced = 1;
    factor = gm_HealthFactor(ai_PlayerId);
  } else if (mode == 4) {
    canTrade = 1;
    factor = gm_HealthFactor(ai_PlayerId);
  } else if (b->owner != ai_PlayerId) {
    if (bt->kind == gt_MARKTPLATZ) {
      market = 1;
      src = gm_BuildQuery(1, 0, gb_TRANSPORT_STADT);
      priced = 1;
      factor = gm_HealthFactor(ai_PlayerId);
    }
    canTrade = 1;
    if (btn1 != -1)
      d2_EnableObject(btn1, 0);
    if (btn2 != -1)
      d2_EnableObject(btn2, 0);
    if (btn3 != -1)
      d2_EnableObject(btn3, 0);
  } else {
    own = 1;
  }
  d2_SetForm(win, 0);
  if (ai_PlayerBuilding == 0 && ai_FallbackBuilding == 0) {
    sv_OpenWindowFrame(d2_LastWindow, 0x70b, 0x73f);
  } else {
    pic = 0x70b;
    if (bt->kind == gt_STADTWACHE || bt->kind == gt_DIEBESGILDE || bt->kind == gt_RAEUBERLAGER)
      pic = 0x72f;
    else if (bt->kind == gt_KRAEUTERLADEN || bt->kind == gt_PARFUMERIE)
      pic = 0x70f;
    else if (bt->kind == gt_GEFAENGNIS)
      pic = 0x713;
    else if (bt->kind == gt_WIRTSHAUS)
      pic = 0x717;
    else if (bt->kind == gt_MINE || bt->kind == gt_STEINBRUCH || bt->kind == gt_WALDSTUECK)
      pic = 0x71b;
    else if (bt->kind == gt_WOHNUNG || bt->kind == gt_KIRCHE)
      pic = 0x737;
    if (canTrade == 0)
      sv_OpenWindowFrame(d2_LastWindow, pic, 0x741);
    else
      sv_OpenWindowFrame(d2_LastWindow, pic, 0x73f);
  }
  sv_CreateScrollButtons(0x270, 0x15c, d2_LastWindow, d2_GetViewWin(win, 2),
                         0x5e2, &scrollUp, &scrollDown, &scrollBar);
  d2_Objs_ptr[scrollBar].font = 0x54;
  d2_SetForm(win, 3);
  if (mode == 2)
    io_PrintText(TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT + 4,
                 ai_PlayerSlotsArr[b->playerSlot].name);
  else if (mode == 4)
    io_PrintText(TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT + 3,
                 ai_PlayerSlotsArr[b->playerSlot].name);
  else if (sv_PanelShown != 0 && ai_PlayerBuilding == 0 &&
           ai_FallbackBuilding == 0)
    io_PrintText(sv_PanelShown->type * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
  else if (canTrade == 0)
    io_PrintText(TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT);
  else
    io_PrintText(TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT + 1);
  d2_SetForm(win, 2);
  ai_InitProductionTables();
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  ai_OpenInventoryWindow(d2_LastWindow, 0x172, 0x64, ai_PlayerId,
                         TXT_GELDSACK_INVENTAR + 1);
  d2_SetForm(win, 0);
  routeBox = d2_WinOpenPic(0x261, 0xd2, 0x528, d2_LastWindow);
  d2_Objs_ptr[routeBox].style = 3;
  d2_Objs_ptr[routeBox].checkable = 1;
  clearBtn = d2_WinOpenPic(0x261, 0x104, 0x527, d2_LastWindow);
  d2_Objs_ptr[clearBtn].style = 3;
  sv_ResetScreenClip();
  do {
    if ((ai_BuildingPerms & 0x200) == 0 && ai_IsBuildingOpen(b, 0, 0) == 0 &&
        ai_PlayerId != b->owner) {
      priced = 0;
      canTrade = 0;
      own = 0;
    } else if (b->owner != ai_PlayerId) {
      if (bt->kind == gt_MARKTPLATZ) {
        market = 1;
        priced = 1;
      }
      canTrade = 1;
    } else {
      own = 1;
    }
    if (ai_InventoryHas(&ai_Chars[ai_PlayerId], ob_HYPNOSEPENDEL) != 0)
      canTrade = 1;
    if (mode8 && d2_ClickId != -1) {
      for (i = 0; i < 7; i++) {
        if (d2_PointerObj == panelBtns[i]) {
          picked = gm_Query(0, 2, 7, 0, panelIds[i]);
          sv_PopRequest = 1;
        }
      }
    }
    if (bt->kind == gt_MARKTPLATZ) {
      if (stall != 0) {
        listShown = ai_UpdateMarketGoodsList(stall, marketObj);
        ai_LayoutMarketGoodsList(win, 1, 1, b);
      }
    } else if (stall != 0) {
      if (*goodsRec == 5) {
        listShown = ai_UpdateProdGoodsList(b, stall);
        ai_LayoutProdGoodsList(win, 1, 1, b);
      } else if (*goodsRec == 0x11) {
        listShown = ai_UpdateStoreGoods(b, stall);
        ai_LayoutStoreGoods(win, 1, 1, b, stall);
      }
    }

    /* the rows whose cart left (or runs an order, or stands elsewhere) are cleared */
    for (i = 0; i < 16; i++) {
      if (rows[i].cart == 0)
        continue;
      if (gm_Query(src->objList, 2, 1, rows[i].cart->objId, 3,
                   ai_PlayerId) != 0 &&
          rows[i].job == 0 &&
          (gm_IsType10(bld) == 0 ||
           ai_CartAtBuilding(bld, rows[i].cart) != 0))
        continue;
      if (rows[i].pic != -1) {
        rows[i].cart = 0;
        d2_RemoveObj(rows[i].pic);
        rows[i].pic = -1;
        rows[i].job = 0;
      }
      for (j = 0; j < 3; j++) {
        if (rows[i].goodsCtl[j] != -1) {
          d2_RemoveObj(rows[i].goodsCtl[j]);
          d2_DeleteObject(rows[i].goodsPic[j]);
          rows[i].goodsCtl[j] = -1;
          rows[i].goodsPic[j] = -1;
        }
      }
      d2_DeleteObject(rows[i].slider);
      rows[i].slider = -1;
      d2_RemoveObj(rows[i].escortPic);
      rows[i].escortPic = -1;
      d2_RemoveObj(rows[i].label);
      rows[i].label = -1;
      if (rows[i].win != -1) {
        d2_RemoveWindow(rows[i].win);
        rows[i].win = -1;
      }
    }

    /* the player's carts at the building get a row each */
    cart = gm_Query(src->objList, 2, 4, 0x1d, 3, ai_PlayerId);
    for (i = 0; i < 16; i++) {
      if (cart == 0)
        break;
      d2_SetForm(win, 2);
      if (gm_IsType10(bld) == 0 || ai_CartAtBuilding(bld, cart) != 0) {
        for (j = 0; j < 16; j++)
          if (rows[j].cart != 0 && rows[j].cart->objId == cart->objId)
            break;
        if (j >= 16) {
          for (k = 0; k < 16; k++)
            if (rows[k].cart == 0)
              break;
          ev = he_FindEvent(3, 0, HE_TRANSPORT, 2, ai_PlayerId, 3, cart->objId);
          if (k < 16 && ev == 0) {
            rows[k].cart = cart;
            y = (d2_Pics[0x5e2].h + 0x16) * k;
#ifndef REGUILD_TARGET_tl /* the TL places the slider from y (tl:0x59de40 lea ecx,[edi+0x59]) */
            rowH = d2_Pics[0x5e2].h + 0x16;
#endif
            rows[k].pic =
                d2_WinOpenPic(0x10, y + 0x16, cart->id + 0x4ae, d2_LastWindow);
            rows[k].escortPic =
                d2_WinOpenPic(0x18, y + 0x54, 0x5e8, d2_LastWindow);
            rows[k].label =
                d2_WinOpenPic(0xac, y + 0x54, 0x5eb, d2_LastWindow);
            d2_Objs_ptr[rows[k].escortPic].interactive = 1;
            d2_Objs_ptr[rows[k].escortPic].style = 0x43;
            strcpy(d2_Objs_ptr[rows[k].escortPic].caption, "");
            d2_Objs_ptr[rows[k].label].interactive = 1;
            d2_Objs_ptr[rows[k].label].style = 0x43;
            strcpy(d2_Objs_ptr[rows[k].label].caption,
                   txt_Ptrs[TXT_ROUTING_TITLE]);
            d2_SetObjFont(rows[k].label, 0x54);
            rows[k].slider =
#ifdef REGUILD_TARGET_tl
                d2_WinOpenSlider(0x4b, y + 0x59, 0x50, 0, 0x64,
                                 0x65, 0x2a, d2_LastWindow);
#else
                d2_WinOpenSlider(0x4b, rowH * k + 0x59, 0x50, 0, 0x64,
                                 0x65, 0x2a, d2_LastWindow);
#endif
            rows[k].win = d2_CreateChildWindow(0x10, y + 0x26, 0xc8, 0x40,
                                                     0x10, d2_LastWindow);
            d2_SetObjFont(d2_WinsTbl[rows[k].win].parent, 0x53);
            d2_Objs_ptr[rows[k].pic].interactive = 1;
            for (ev = he_FindEvent(2, 3, cart->objId, 0, HE_MESSAGEBOX); ev != 0;
                 ev = he_NextEvent()) {
              ev->end = ai_Time_rec;
              ev->stage = -1;
            }
          }
        }
      }
      cart = gm_QueryNext();
    }

    /* the running transport orders 0xf of the player mark their carts */
    for (i = 0; i < 16; i++)
      rows[i].job = 0;
    for (ev = he_FindEvent(2, 0, HE_TRANSPORT, 2, ai_PlayerId); ev != 0;
         ev = he_NextEvent())
      for (i = 0; i < 16; i++)
        if (rows[i].cart != 0 && ev->u.id == rows[i].cart->objId)
          rows[i].job = ev;

    /* each row: its window, the goods controls, the escort and route controls */
    changed = 0;
    for (i = 0; i < 16; i++) {
      if (rows[i].win != -1) {
        d2_LastWindow = rows[i].win;
        io_PrintText((intptr_t)"$C");
      }
      c = rows[i].cart;
      if (c == 0)
        continue;
      gm_StallGoodsList(c, &goods);
      for (j = 0; j < goods.n; j++) {
        if (rows[i].goodsCtl[j] != -1) {
          if (listShown)
            d2_Objs_ptr[rows[i].goodsCtl[j]].clickDisabled = 1;
          else
            d2_Objs_ptr[rows[i].goodsCtl[j]].clickDisabled = 0;
        }
      }
      if (c->flags13 & 0x20)
        io_PrintText((intptr_t)"$Z%s",
                     TXT_M_HANDEL_TRANSPORT_MB_KARREN_REPARIEREN + 1);
      if (rows[i].slider != -1)
        d2_SetObjValue(rows[i].slider, 0, 100, c->fill);
      if (rows[i].escortPic != -1) {
        v = c->escort + 0x5e8;
        if (d2_Objs_ptr[rows[i].escortPic].pic != v)
          d2_SetObjPic(rows[i].escortPic, v);
        txt_Format(d2_Objs_ptr[rows[i].escortPic].caption,
                   c->escort + (TXT_M_HANDEL_TRANSPORT_ESKORTE + 5),
                   gm_LevelPayout(goods.value, c->escort));
        if (d2_ClickId != -1 && d2_PointerObj == rows[i].escortPic) {
          if ((c->flags20 & 1) == 0) {
            esc = c->escort = (c->escort + 1) % 3;
            cm_BeginFieldBlock(c, c->objId);
            cm_AddFieldValue(1, 1, 0x28, &esc);
            cm_SendFieldValues();
          } else {
            sv_SetStatusText(txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN]);
          }
        }
      }
      if (rows[i].label != -1) {
        if (c->patrolOn)
          d2_SetCaption(rows[i].label,
                        txt_Ptrs[TXT_ROUTING_SETTINGS_ACTIVE + 1]);
        else
          d2_SetCaption(rows[i].label, txt_Ptrs[TXT_ROUTING_SETTINGS_ACTIVE]);
      }
      if (d2_ClickId != -1 && d2_PointerObj == rows[i].label &&
          (c->flags20 & 1) == 0) {
        d2_SetViewEnabled(win, 0);
        rt_EditCartRoute(c);
        d2_SetViewEnabled(win, 1);
      }
      if ((c->flags13 & 0x20) == 0 && (c->flags20 & 1) == 0) {
        d2_Objs_ptr[rows[i].pic].greyed = 0;
      } else {
        rows[i].selected = 0;
        d2_Objs_ptr[rows[i].pic].greyed = 1;
      }
      if (rows[i].selected)
        d2_Objs_ptr[rows[i].pic].highlighted = 1;
      else
        d2_Objs_ptr[rows[i].pic].highlighted = 0;
      gm_StallGoodsList(c, &goods);
      d2_SetForm(win, 2);
      for (j = 0; j < goods.n; j++) {
        match = -1;
        for (k = 0; k < goods.count; k++) {
          if (rows[i].goodsCtl[j] != -1 && goods.item[k] != 0 &&
              goods.item[k] + 0xdf == d2_Objs_ptr[rows[i].goodsCtl[j]].pic) {
            match = k;
            break;
          }
        }
        if (match == -1 && rows[i].goodsCtl[j] != -1) {
          d2_RemoveObj(rows[i].goodsCtl[j]);
          if (rows[i].goodsPic[j] != -1)
            d2_DeleteObject(rows[i].goodsPic[j]);
          rows[i].goodsCtl[j] = -1;
          rows[i].goodsPic[j] = -1;
        }
      }
      for (k = 0; k < goods.count; k++) {
        if (goods.item[k] == 0)
          continue;
        for (j = 0; j < goods.n; j++) {
          if (rows[i].goodsCtl[j] != -1 &&
              d2_Objs_ptr[rows[i].goodsCtl[j]].pic == goods.item[k] + 0xdf) {
            ctl = rows[i].goodsCtl[j];
            v = d2_GetObjValue(ctl);
            if (v > 0)
              changed = 1;
            max = goods.max[k];
            d2_SetObjValue(ctl, 0, goods.amount[k], v);
            n = goods.amount[k];
            d2_SetObjValue(rows[i].goodsPic[j], 0, max, n - v);
            d2_Objs_ptr[ctl].style = 0x22;
            d2_Objs_ptr[ctl].captionX = -1;
            d2_Objs_ptr[ctl].captionY = 0;
            d2_Objs_ptr[ctl].centred = 1;
            sprintf(d2_Objs_ptr[ctl].caption, "%s~ %li %s",
                    txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * goods.item[k]],
                    n - v, txt_Ptrs[TXT_MISC_STUFF_PIECES]);
            break;
          }
        }
        if (j < goods.n)
          continue;
        for (j = 0; j < goods.n; j++) {
          if (rows[i].goodsCtl[j] == -1) {
            stock = gm_ListStock(goods.stall, goods.item[k]);
            x = slotX[rows[i].cart->id - 0x134][j] - d2_WinsTbl[d2_LastWindow].x +
                d2_Objs_ptr[rows[i].pic].x;
            y = (d2_Pics[0x5e2].h + 0x16) * i + 0x1e;
            rows[i].goodsPic[j] = d2_WinOpenSlider(x - 8, y - 5, 0x2f, 0, stock,
                                                   0x6a, 0x2d, d2_LastWindow);
            rows[i].goodsCtl[j] = d2_WinOpenInputIcon(
                x, y, goods.item[k] + 0xdf, 0x8a, d2_LastWindow);
            d2_SetObjFont(rows[i].goodsCtl[j], 0x54);
            break;
          }
        }
      }
    }

    /* the inventory child window follows the route box */
    if (ai_ChildWindowId != -1) {
      if (listShown == 0) {
        dropActive = ai_UpdateInventoryWindow();
        v = d2_GetObjValue(routeBox);
        if (boxValue != v) {
          if (v != 0) {
            d2_EnableObject(d2_WinsTbl[ai_ChildWindowId].parent, 1);
            d2_SetForm(win, 2);
            d2_EnableObject(d2_WinsTbl[d2_LastWindow].parent, 0);
          } else {
            d2_EnableObject(d2_WinsTbl[ai_ChildWindowId].parent, 0);
            d2_SetForm(win, 2);
            d2_EnableObject(d2_WinsTbl[d2_LastWindow].parent, 1);
          }
        }
        boxValue = v;
      } else {
        ai_UpdateInventoryWindow();
      }
    }

    /* the buttons need a selected cart; send needs one that is not full */
    notFull = 0;
    n = 0;
    for (i = 0; i < 16; i++) {
      if (rows[i].cart != 0 && rows[i].selected != 0) {
        if (rows[i].cart->fill < 100)
          notFull = 1;
        n++;
      }
    }
    if (n != 0) {
      d2_Objs_ptr[btn0].clickDisabled = 0;
      d2_Objs_ptr[btn0].greyed = 0;
      if (btn3 != -1) {
        d2_Objs_ptr[btn3].clickDisabled = 0;
        d2_Objs_ptr[btn3].greyed = 0;
      }
      if (mode1) {
        if (notFull && btn1 != -1) {
          d2_Objs_ptr[btn1].clickDisabled = 0;
          d2_Objs_ptr[btn1].greyed = 0;
        } else {
          d2_Objs_ptr[btn1].clickDisabled = 1;
          d2_Objs_ptr[btn1].greyed = 1;
        }
      }
    } else {
      d2_Objs_ptr[btn0].clickDisabled = 1;
      d2_Objs_ptr[btn0].greyed = 1;
      if (mode1) {
        if (btn3 != -1) {
          d2_Objs_ptr[btn3].clickDisabled = 1;
          d2_Objs_ptr[btn3].greyed = 1;
        }
        if (btn1 != -1) {
          d2_Objs_ptr[btn1].clickDisabled = 1;
          d2_Objs_ptr[btn1].greyed = 1;
        }
      }
    }
    if (listShown == 0 && dropActive == 0)
      d2_ClearPointerItems();
    if (changed) {
      for (i = 0; i < 16; i++)
        if (rows[i].cart != 0)
          for (j = 0; j < 3; j++)
            if (rows[i].goodsPic[j] != -1)
              d2_AddPointerItem(d2_Objs_ptr[rows[i].goodsCtl[j]].pic,
                                d2_GetObjValue(rows[i].goodsCtl[j]));
    }

    /* the right button drops the picked goods, closes the route box or the window */
    if (dm_L.rup != 0) {
      if (d2_CountPointerItems() != 0) {
        d2_EndInputEdit();
        for (i = 0; i < 16; i++)
          if (rows[i].cart != 0)
            for (j = 0; j < 3; j++)
              if (rows[i].goodsCtl[j] != -1)
                d2_SetObjValue(rows[i].goodsCtl[j], 0, 0, 0);
        for (k = 0; k < 8; k++)
          if (ai_ProdGoods2[k].check != -1)
            d2_SetObjValue(ai_ProdGoods2[k].check, 0, 0, 0);
        for (k = 0; k < 16; k++)
          if (ai_ProdGoods[k].check != -1)
            d2_SetObjValue(ai_ProdGoods[k].check, 0, 0, 0);
        for (k = 0; k < 6; k++)
          if (ai_InvSlots_tbl[k].obj != 0)
            d2_SetObjValue(ai_InvSlots_tbl[k].ctl, 0, 0, 0);
        changed = 0;
        listShown = 0;
        dropActive = 0;
        d2_ClearPointerItems();
      } else if (d2_GetObjValue(routeBox) != 0) {
        d2_SetObjValue(routeBox, 0);
        boxValue = 0;
      } else if (ai_RunAllowsWindow() == 1) {
        sv_PopRequest = 1;
        if (picked == 0 && sv_PickedObject == 0)
          sv_CameraFollow();
      }
    }

    if (d2_ClickId == -1 || changed != 0 || listShown == 0) {
      if (d2_ClickId != -1 && changed == 0 && dropActive == 0) {
        /* a click on a cart selects it */
        for (i = 0; i <= 15; i++) {
          if (rows[i].cart != 0 && d2_PointerObj == rows[i].pic) {
            if (rows[i].cart->flags20 & 1)
              sv_SetStatusText(txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN]);
            else
              rows[i].selected = !rows[i].selected;
          }
        }
      } else if (d2_HitWindow == d2_Views_jzo5[win].wins[1] && dropActive != 0 &&
                 dm_L.lup != 0) {
        /* inventory goods dropped on the window go into the store */
        if (own != 0) {
          for (k = 0; k < 6; k++) {
            s = &ai_InvSlots_tbl[k];
            if (s->obj == 0)
              continue;
            item = s->obj->id;
            ok = 1;
            v = d2_GetObjValue(s->ctl);
            if (v == 0)
              continue;
            if (priced) {
              if (market)
                sellPrice = gm_GoodsPrice(item, owner) * 0.9;
              else
                sellPrice = gm_GoodsPrice(item, owner) * b->priceFactor;
            } else {
              sellPrice = 0.0f;
            }
            if (marketObj != 0 && gm_Query(marketObj->list, 1, 0, item) == 0)
              ok = 0;
            n = gm_FreeCapacity(stall, item, v);
            if (ok && n) {
              cm_SendExSellObject(stall->objId, ai_InvChar->netId, item, n,
                                  owner, (int)sellPrice);
              d2_SetObjValue(s->ctl, 0, 100, 0);
            }
          }
        } else {
          txt_Format(text3, TXT_M_HANDEL_TRANSPORT_MB_NICHT_AUS_INVENTORY);
          sv_MessageBox((intptr_t)text3, 0x100);
        }
      } else if (d2_HitWindow == ai_ChildWindowId && dm_L.lup != 0 &&
                 dropActive == 0 && listShown != 0) {
        /* goods of the list dropped on the inventory window go to the player */
        if (canTrade == 0 && own == 0) {
          txt_Format(text5, TXT_M_HANDEL_TRANSPORT_MB_GESCHLOSSEN, b);
          sv_SetStatusText(text5);
        } else {
          d2_EndInputEdit();
          if (util_RandomF() < 0.25f)
            ai_TransportFromLager(ai_InvChar->netId, stall, b, canTrade,
                                  &ai_Chars[ai_PlayerId], factor, owner, mode);
          else
            ai_TransportFromLager(ai_InvChar->netId, stall, b, canTrade,
                                  &ai_Chars[ai_PlayerId], 1.0f, owner, mode);
          for (k = 0; k < 6; k++)
            if (ai_InvSlots_tbl[k].obj != 0)
              d2_SetObjValue(ai_InvSlots_tbl[k].ctl, 0, 0, 0);
          di_ClearButtons();
        }
      } else if (d2_ClickId != -1 && dropActive != 0 && dm_L.lclick != 0) {
        /* inventory goods dropped on a cart go into it */
        cart = 0;
        for (i = 0; i < 16; i++)
          if (rows[i].cart != 0 && rows[i].pic == d2_PointerObj) {
            c = rows[i].cart;
            if (c->flags20 & 1) {
              sv_SetStatusText(txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN]);
            } else {
              cart = c;
              rows[i].selected = 1;
            }
            break;
          }
        for (k = 0; cart != 0 && k < 6; k++) {
          s = &ai_InvSlots_tbl[k];
          sobj = gm_Query(cart->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
          if (s->obj == 0)
            continue;
          item = s->obj->id;
          v = d2_GetObjValue(s->ctl);
          if (v == 0)
            continue;
          if (priced) {
            if (market)
              loadPrice = gm_GoodsPrice(item, owner) * 0.9;
            else
              loadPrice = gm_GoodsPrice(item, owner) * b->priceFactor;
          } else {
            loadPrice = 0.0f;
          }
          n = gm_FreeCapacity(sobj, item, v);
          if (n == 0)
            continue;
          cm_SendExSellObject(sobj->objId, ai_InvChar->netId, item, n, owner,
                              (int)loadPrice);
          d2_SetObjValue(s->ctl, 0, 100, 0);
        }
      }
    } else {
      /* a click on a cart moves the goods picked in the list into it */
      for (i = 0; i < 16; i++) {
        if (rows[i].cart != 0 && rows[i].pic == d2_PointerObj) {
          c = rows[i].cart;
          if (c->flags20 & 1) {
            sv_SetStatusText(txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MEISTER_KARREN]);
          } else {
            rows[i].selected = 1;
            /* @original the cart was tested and dereferenced (c->flags20) above; the original tests
               rows[i].cart again here (test ecx,ecx in the bytes), always true */
            if (rows[i].cart != 0) {
              if (canTrade == 0 && own == 0) {
                txt_Format(text4, TXT_M_HANDEL_TRANSPORT_MB_GESCHLOSSEN, b);
                sv_SetStatusText(text4);
              } else {
                sobj = gm_Query(c->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
                d2_EndInputEdit();
                if (util_RandomF() < 0.25f)
                  ai_TransportFromLager(sobj->objId, stall, b, canTrade, 0,
                                        factor, owner, mode);
                else
                  ai_TransportFromLager(sobj->objId, stall, b, canTrade, 0,
                                        1.0f, owner, mode);
              }
            }
          }
          break;
        }
      }
    }

    if (d2_HitWindow == d2_Views_jzo5[win].wins[1] && changed != 0 &&
        dm_L.lclick != 0) {
      /* the goods picked from the carts dropped on the window go into the store */
      if (priced != 0 || own != 0) {
        applied = 1.0f;
        if (util_RandomF() < 0.25f)
          applied = factor;
        for (i = 0; i <= 15; i++) {
          if (rows[i].cart == 0 || (rows[i].cart->flags20 & 1))
            continue;
          sobj = gm_Query(rows[i].cart->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
          for (j = 0; j < 3; j++) {
            ctl = rows[i].goodsCtl[j];
            if (ctl != -1) {
              item = d2_Objs_ptr[ctl].pic - 0xdf;
              ok = 1;
              if (priced) {
                if (market)
                  price = (int)(gm_GoodsPrice(item, owner) * 0.9);
                else
                  price = (int)(gm_GoodsPrice(item, owner) * b->priceFactor);
                if (mode == 2 || mode == 4)
                  price = (int)gm_GoodsPrice(item, (unsigned char)b->playerSlot);
              } else {
                price = 0;
              }
              if (marketObj != 0 && gm_Query(marketObj->list, 1, 0, item) == 0)
                ok = 0;
              v = d2_GetObjValue(ctl);
              if (ok != 0) {
                if (v > 0) {
                  empty = gm_FreeCapacity(stall, item, v);
                  total = empty * price;
                  limit = gm_PlayerFactor(1, ai_OwnPlayer);
                  if ((int)(total * applied - total) < limit)
                    applied = 1.0f;
                  if (mode8) {
                    if (ai_ScriptQuery(0x28, b, 0, item) == 0)
                      continue;
                    ai_CampaignStep(0x28, b, 0, item);
                  } else if (mode1) {
                    if (ai_ScriptQuery(0x26, b, 0, item) == 0)
                      continue;
                    ai_CampaignStep(0x26, b, 0, item);
                  }
                  if (empty > 0)
                    cm_SendExSellObject(stall->objId, sobj->objId, item, empty, owner,
                                        (int)(price * applied));
                  if (applied != 1.0 && empty > 0) {
                    txt_Format(text2, TXT_M_HANDEL_TRANSPORT_MB_BONUS + 1,
                               (int)(total * applied - total));
                    sv_SetStatusText(text2);
                    sb_PlaySample(0, "RollenKurz_s_01", 1, 0x3f, 0x7f, 0, 0);
                  }
                  if (empty > 0)
                    d2_SetObjValue(ctl, 0, 100, 0);
                }
              } else if (v > 0) {
                txt_Format(text2, TXT_M_HANDEL_TRANSPORT_MB_FALSCHER_STAND,
                           item * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
                sv_MessageBox((intptr_t)text2, 0x100);
              }
            }
          }
        }
      }
      d2_ClearPointerItems();
      for (k = 0; k < 8; k++)
        if (ai_ProdGoods2[k].check != -1)
          d2_SetObjValue(ai_ProdGoods2[k].check, 0, 0, 0);
      for (k = 0; k < 16; k++)
        if (ai_ProdGoods[k].check != -1)
          d2_SetObjValue(ai_ProdGoods[k].check, 0, 0, 0);
      di_ClearButtons();
    } else if (d2_HitWindow == ai_ChildWindowId && dm_L.lclick != 0 &&
               dropActive == 0 && changed != 0 && (priced != 0 || own != 0)) {
      /* the goods picked from the carts dropped on the inventory window go to the player */
      for (i = 0; i <= 15; i++) {
        if (rows[i].cart == 0 || (rows[i].cart->flags20 & 1))
          continue;
        sobj = gm_Query(rows[i].cart->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
        for (j = 0; j < 3; j++) {
          ctl = rows[i].goodsCtl[j];
          if (ctl == -1)
            continue;
          item = d2_Objs_ptr[ctl].pic - 0xdf;
          ok = 1;
          if (marketObj != 0 && gm_Query(marketObj->list, 1, 0, item) == 0)
            ok = 0;
          v = d2_GetObjValue(ctl);
          if (ok && v > 0) {
            n = gm_TakeableCount(&ai_Chars[ai_PlayerId], item, v);
            if (n > 0) {
              cm_SendExSellObject(ai_Chars[ai_PlayerId].netId, sobj->objId,
                                  item, n, owner, 0);
              d2_SetObjValue(ctl, 0, 100, 0);
            }
          }
        }
      }
      d2_ClearPointerItems();
      for (k = 0; k < 8; k++)
        if (ai_ProdGoods2[k].check != -1)
          d2_SetObjValue(ai_ProdGoods2[k].check, 0, 0, 0);
      for (k = 0; k < 16; k++)
        if (ai_ProdGoods[k].check != -1)
          d2_SetObjValue(ai_ProdGoods[k].check, 0, 0, 0);
      di_ClearButtons();
    }

    if (clearBtn != -1) {
      ok = 0;
      if (changed == 0 && listShown != 0 && market == 0 && b->owner == ai_PlayerId)
        ok = 1;
      if (changed != 0 && listShown == 0)
        ok = 1;
      if (ok) {
        d2_Objs_ptr[clearBtn].interactive = 1;
        d2_Objs_ptr[clearBtn].greyed = 0;
        d2_Objs_ptr[clearBtn].style = 3;
      } else {
        d2_Objs_ptr[clearBtn].interactive = 0;
        d2_Objs_ptr[clearBtn].greyed = 1;
      }
    }

#ifdef REGUILD_TARGET_tl /* the TL switches on the click id (tl:0x59f59f sub eax,2; sub eax,0x525) */
    switch (d2_ClickId) {
    case 0x527:
      /* 0x527 empties the picked goods back */
      if (sv_MessageBox((intptr_t)txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MB_WEGWERFEN],
                        0x101) != 0) {
#else
    if (d2_ClickId != D2CLICK_TEXT) {
      /* 0x527 empties the picked goods back */
      if (d2_ClickId == 0x527 &&
          sv_MessageBox((intptr_t)txt_Ptrs[TXT_M_HANDEL_TRANSPORT_MB_WEGWERFEN],
                        0x101) != 0) {
#endif
        if (listShown != 0) {
          if (priced == 0) {
            for (k = 0; k < 8; k++) {
              if (ai_ProdGoods2[k].check == -1)
                continue;
              v = d2_GetObjValue(ai_ProdGoods2[k].check);
              if (v > 0) {
                cm_SendExSellObject(-1, stall->objId, ai_ProdGoods2[k].good, v,
                                    ai_OwnPlayer, 0);
                d2_SetObjValue(ai_ProdGoods2[k].check, 0,
                               ai_ProdGoods2[k].amount, 0);
              } else if (v < 0) {
                cm_SendRemoveGoods(stall->objId, ai_ProdGoods2[k].good);
              }
            }
            for (k = 0; k < 16; k++) {
              if (ai_ProdGoods[k].check == -1)
                continue;
              v = d2_GetObjValue(ai_ProdGoods[k].check);
              if (v > 0) {
                cm_SendExSellObject(-1, stall->objId, ai_ProdGoods[k].good, v,
                                    ai_OwnPlayer, 0);
                d2_SetObjValue(ai_ProdGoods[k].check, 0, ai_ProdGoods[k].amount,
                               0);
              } else if (v < 0) {
                cm_SendRemoveGoods(stall->objId, ai_ProdGoods[k].good);
              }
            }
          }
        } else if (changed != 0) {
          for (k = 0; k < 16; k++) {
            if (rows[k].cart == 0)
              continue;
            sobj = gm_Query(rows[k].cart->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
            for (j = 0; j < 3; j++) {
              ctl = rows[k].goodsCtl[j];
              if (ctl == -1)
                continue;
              item = d2_Objs_ptr[ctl].pic - 0xdf;
              v = d2_GetObjValue(ctl);
              if (v > 0) {
                cm_SendExSellObject(-1, sobj->objId, item, v, ai_OwnPlayer, 0);
                d2_SetObjValue(ctl, 0, goods.amount[k], 0);
              }
            }
          }
        }
      }
#ifdef REGUILD_TARGET_tl
      break;
    case D2CLICK_TEXT:
      if (d2_PointerObj == btn0) {
#else
    } else if (d2_PointerObj == btn0) {
#endif
      /* send: pick the destination on the map and order the selected carts there */
      memset(&cfg, 0, sizeof(cfg));
      cfg.mode = 0x400;
      cfg.kind = 0;
      cfg.classMask[1] = 0x40000001;
      cfg.classMask[0] = 0xf07d7fb0;
      d2_SetViewEnabled(win, 0);
      n = 0;
      for (i = 0; i < 16; i++)
        if (rows[i].cart != 0 && rows[i].selected != 0)
          pickCarts[n++] = rows[i].cart;
      txt_Format(text1, TXT_M_HANDEL_TRANSPORT_UEBERSCHRIFT + 2, n, TXT_OBJ_KARREN_NAME);
      dest = ai_MapPick(0x11, &cfg, text1, 0, 0);
      if (dest != 0 && dest != bld) {
        fee = 0;
        if (gm_IsHomeType(dest) == 0 && gm_IsHomeType(bld) == 0) {
          for (i = 0; i <= 15; i++) {
            if (rows[i].cart == 0 || rows[i].selected == 0)
              continue;
            c = rows[i].cart;
            if (dest->type == gb_KONTOR && c->id != ob_KARREN_GROSS) {
              txt_Format(text1, TXT_M_HANDEL_TRANSPORT_MB_KEIN_FERNHANDEL);
              sv_MessageBox((intptr_t)text1, 0x100);
              continue;
            }
            home = 0;
            if (ai_PlayerBuilding != 0)
              home = ai_PlayerBuilding;
            else if (ai_FallbackBuilding != 0)
              home = ai_FallbackBuilding;
            if (home == 0)
              snd_PlayFavourComment();
            else {
              ht = &ai_BTypesPtr[home->type];
              if (ht->kind != gt_DOMIZIL && ht->kind != gt_FRIEDHOF)
                snd_PlayFavourComment();
            }
            ai_TransportOrderDue(c);
            fee += ai_SendTransportOrder(ai_PlayerId, c, bld, dest);
          }
        } else {
          for (i = 0; i <= 15; i++) {
            if (rows[i].cart == 0 || rows[i].selected == 0)
              continue;
            c = rows[i].cart;
            if (dest->type == gb_KONTOR && c->id != ob_KARREN_GROSS) {
              txt_Format(text1, TXT_M_HANDEL_TRANSPORT_MB_KEIN_FERNHANDEL);
              sv_MessageBox((intptr_t)text1, 0x100);
              continue;
            }
            home = 0;
            if (ai_PlayerBuilding != 0)
              home = ai_PlayerBuilding;
            else if (ai_FallbackBuilding != 0)
              home = ai_FallbackBuilding;
            if (home == 0)
              snd_PlayFavourComment();
            else {
              ht = &ai_BTypesPtr[home->type];
              if (ht->kind != gt_DOMIZIL && ht->kind != gt_FRIEDHOF)
                snd_PlayFavourComment();
            }
            ai_TransportOrderDue(c);
            fee += ai_SendTransportOrder(ai_PlayerId, c, bld, dest);
          }
        }
        if (fee > 0) {
          txt_Format(text1, TXT_M_HANDEL_TRANSPORT_ESKORTE + 4, fee);
          sv_SetStatusText(text1);
        }
      }
      d2_SetViewEnabled(win, 1);
    } else if (d2_PointerObj == btn1 && (ai_GameFlags & 0x80) == 0) {
      /* repair: refill the selected carts, 0.008 of the cart's price per missing percent, 4 minutes each */
      k = 0;
      maxEmpty = 0;
      j = 0; /* the cost; the original sums it in the counter j (its frame slot is j's) */
      for (i = 0; i <= 15; i++) {
        if (rows[i].cart == 0 || rows[i].selected == 0)
          continue;
        c = rows[i].cart;
        unit = gm_ItemPrice(c->id, 100) * 0.008f;
        empty = 100 - c->fill;
        if (empty > maxEmpty)
          maxEmpty = empty;
        j += empty * unit;
        k++;
      }
      if (k != 0) {
        due = ai_Time_rec;
        gm_AddTime(&due, 0, maxEmpty * 4, 0);
        gm_ClockToDate(&due, &date);
        txt_Format(text3, TXT_M_HANDEL_TRANSPORT_MB_KARREN_REPARIEREN, j, k,
                   date.day, date.month, date.year);
        if (sv_MessageBox((intptr_t)text3, 0x101) != 0 &&
            sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], j, ai_OwnPlayer) !=
                0) {
          cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, owner, j);
          for (i = 0; i <= 15; i++) {
            if (rows[i].cart == 0 || rows[i].selected == 0)
              continue;
            c = rows[i].cart;
            memset(&msg, 0, sizeof(msg));
            msg.type = HE_REPARATUR;
            msg.flags = 1;
            msg.to = ai_Chars[ai_PlayerId].netId;
            msg.fromId = bld->id;
            msg.time = ai_Time_rec;
            gm_AddTime(&msg.time, 0, 0, 10);
            msg.car = c->objId;
            msg.dst[0] = 4;
            msg.u.s.cost = 1;
            msg.n = 100 - c->fill;
            cm_SendLongMessage(&msg);
          }
        }
      }
    } else if (d2_PointerObj == btn2 && (ai_GameFlags & 0x80) == 0) {
      /* buy a cart */
      d2_SetViewEnabled(win, 0);
      ai_BuyCartWindow(b);
      d2_SetViewEnabled(win, 1);
      if (goodsRec != 0) {
        if (*goodsRec == 5) {
          listShown = ai_UpdateProdGoodsList(b, stall);
          ai_LayoutProdGoodsList(win, 1, 1, b);
        } else if (*goodsRec == 0x11) {
          listShown = ai_UpdateStoreGoods(b, stall);
          ai_LayoutStoreGoods(win, 1, 1, b, stall);
        }
      }
    } else if (d2_PointerObj == btn3 && (ai_GameFlags & 0x80) == 0) {
      /* sell the selected carts */
      n = 0;
      for (i = 0; i < 16; i++) {
        if (n >= 0x20)
          break;
        if (rows[i].cart != 0 && rows[i].selected != 0)
          sellCarts[n++] = rows[i].cart;
      }
      ai_SellCarts(n, sellCarts);
#ifdef REGUILD_TARGET_tl
      }
      break;
#endif
    }

    if (b->owner != ai_PlayerId) {
      if (btn1 != -1)
        d2_EnableObject(btn1, 0);
      if (btn2 != -1)
        d2_EnableObject(btn2, 0);
      if (btn3 != -1)
        d2_EnableObject(btn3, 0);
    }
    if (d2_GetObjValue(routeBox) != 0) {
      d2_EnableObject(d2_WinsTbl[ai_ChildWindowId].parent, 1);
      d2_SetForm(win, 2);
      d2_EnableObject(d2_WinsTbl[d2_LastWindow].parent, 0);
    } else {
      d2_EnableObject(d2_WinsTbl[ai_ChildWindowId].parent, 0);
      d2_SetForm(win, 2);
      d2_EnableObject(d2_WinsTbl[d2_LastWindow].parent, 1);
    }
    if (canTrade != 0 && listShown != 0)
      ai_TransportGoodsTotal(b, factor, mode);
    else
      sv_PendingMoney = 0;
  } while (sv_RunFrame(ai_TransportWindow, 0x657c7) != 0);
  ai_CloseChildWindow();
  d2_ClearPointerItems();
  d2_CloseView(win);
  sv_PendingMoney = 0;
  if (mode8) {
    d2_CloseView(panelForm);
    sv_PanelShown = picked;
  }
  ai_CampaignStep(0x23, 0, 1, 0);
  return 0;
}
/* 0x5b2090, loads the town map picture "<gfx>bmp\maps\<player slot name>.bmp" of the own player (235 B,
   main_GameLoop): its pixels are converted into a new surface rt_MapSurface of the bitmap's size (d2_MakeSurface
   flags 0xb, d2_ConvertRgbTo16), ai_MapSz / ai_HMap take the size and ai_MapCellScale the pixels per
   map cell: 7.5, 5.33 for a map narrower than 0x780; the bitmap is freed */

#ifdef REGUILD_TARGET_tl
/* shp's (src/tl/shp.c) */
struct D2SHP *d2_GrabShape(int, int, int, int, D2SURF *, int);
void d2_FreeShape(struct D2SHP *, void *);

/* tl:0x59ffc0: the map picture is a shape of the whole bitmap (tiles of 0x100), the old one freed first */
void ai_LoadTownMap(void) {
  char path[0x104];
  D2SURF *bmp;

  if (rt_MapSurface != 0) {
    d2_FreeShape((struct D2SHP *)rt_MapSurface, 0);
    rt_MapSurface = 0;
  }
  sprintf(path, "%sbmp\\maps\\%s.bmp", d2_szGfxDir, ai_PlayerSlotsArr[ai_OwnPlayer].name);
  bmp = d2_LoadBmpSurface(path);
  if (bmp != 0) {
    rt_MapSurface = (D2SURF *)d2_GrabShape(0, 0, bmp->w, bmp->h, bmp, 0x100);
    ai_MapSz = bmp->w;
    ai_HMap = bmp->h;
    if (ai_MapSz >= 0x780)
      ai_MapCellScale = 7.5f;
    else
      ai_MapCellScale = 5.33f;
    d2_FreeSurface(bmp);
  }
}
#else
void ai_LoadTownMap(void) {
  char path[0x104];
  D2SURF *bmp;

  sprintf(path, "%sbmp\\maps\\%s.bmp", d2_szGfxDir,
          ai_PlayerSlotsArr[ai_OwnPlayer].name);
  bmp = d2_LoadBmpSurface(path);
  if (bmp != 0) {
    D2SURF desc;

    memset(&desc, 0, sizeof(desc));
    desc.w = bmp->w;
    desc.h = bmp->h;
    rt_MapSurface = d2_MakeSurface(&desc, 0xb);
    d2_LockSurface(rt_MapSurface);
    d2_ConvertRgbTo16(0, 0, bmp->w, bmp->h, bmp->bytes, 0, 0, rt_MapSurface);
    ai_MapSz = bmp->w;
    ai_HMap = bmp->h;
    if (ai_MapSz >= 0x780)
      ai_MapCellScale = 7.5f;
    else
      ai_MapCellScale = 5.33f;
    d2_UnlockSurface(rt_MapSurface);
    d2_FreeSurface(bmp);
  }
}
#endif
/* 0x5b2180, the town map pick (936 B): opens the map window "Misc\Landkarte2" over its record (the request req
   copied in as its filter, flags, the title name or "") and runs it until the pick: flags 4 offers the
   ambush spots (a click on a spot control hands its object to cb, or ends the window without one), flags 8 the
   building placement sites (a click picks the ai_PlacementSites entry and ends the window), and a click on a
   building mark picks the building (flags 1) or runs ai_LawSelectionEntry on it (flags 2, which calls cb
   itself); with flags 1 the picked building goes to cb (with the window disabled meanwhile), without a cb the
   pick ends the window. The right button closes it. Returns the pick (0: none) after the campaign step 0xd
   and ai_CloseMapWindow. The record is 0x27ac bytes in the original's 0x27b0-byte frame (ai_OpenTownMap stores
   the background tile at +0x27a8). The fifth argument is not read. cb is old-style: its callbacks take (the picked
   building, the building) for flags 1 (lc.c's windows: AIBLD *place, AIBLD *target) and (the spot, the spot) for
   flags 4 (char *); both calls push two dwords and read no result (0x5b22f6 / 0x5b248f) */

void *ai_MapPick(unsigned int flags, AMOUNTCFG *req, char *name, void (*cb)(),
                 int unused) {
  LCMAPWIN map;
  void *picked;
  int i;

  picked = 0;
  memset(&map.req, 0, sizeof(map.req));
  if (req != 0)
    memcpy(&map.req, req, sizeof(map.req));
  map.flags = flags;
  if (name != 0)
    strcpy(map.name, name);
  else
    strcpy(map.name, "");
  ai_OpenTownMap(&map);
  ai_BuildTownMap(&map);
  while (sv_RunFrame((void (*)())ai_MapPick, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    ai_MapScrollEnabled = d2_FocusedInput == 0;
    ai_UpdateTownMap(&map);
    if (flags & 4) {
      if (dm_L.lclick != 0 && d2_PointerObj != -1) {
        for (i = 0; i < 0x10; i++) {
          if (map.spotCtrls[i] != -1 && d2_PointerObj == map.spotCtrls[i]) {
            picked = d2_Objs_ptr[map.spotCtrls[i]].user;
            if (picked != 0 && cb != 0) {
              d2_SetViewEnabled(map.view, 0);
              d2_EnableObject(d2_WinsTbl[map.screen].parent, 0);
              cb(picked, picked);
              d2_SetViewEnabled(map.view, 1);
              d2_EnableObject(d2_WinsTbl[map.screen].parent, 1);
            } else {
              sv_PopRequest = 1;
            }
            break;
          }
        }
      }
    } else if ((flags & 8) && dm_L.lclick != 0 && d2_PointerObj != -1) {
      for (i = 0; i < 0x100; i++) {
        if (map.siteCtrls[i] != -1 && map.siteCtrls[i] == d2_PointerObj) {
          picked = ai_PlacementSites[i];
          sv_PopRequest = 1;
          break;
        }
      }
    }
    for (i = 0; i < map.nMarks; i++) {
      if (d2_PointerObj == -1 || d2_PointerObj != map.marks[i].ctrl ||
          dm_L.lclick == 0)
        continue;
      picked = 0;
      if (flags & 1) {
        picked = map.marks[i].bld;
      } else if (flags & 2) {
        d2_SetViewEnabled(map.view, 0);
        d2_EnableObject(d2_WinsTbl[map.screen].parent, 0);
        /* clang-format off */
        picked = ai_LawSelectionEntry(map.marks[i].bld, req, name, (void (*)(AICHAR *, AIBLD *))cb);  /* @original: flags 2 (no caller in this build) hands the old-style callback to the law selection, which calls it with the character and the building */
        /* clang-format on */
        d2_EnableObject(d2_WinsTbl[map.screen].parent, 1);
        d2_SetViewEnabled(map.view, 1);
      } else {
        continue;
      }
      if (picked == 0)
        continue;
      if (cb == 0) {
        sv_PopRequest = 1;
        break;
      }
      if (flags & 2)
        continue;
      d2_SetViewEnabled(map.view, 0);
      d2_EnableObject(d2_WinsTbl[map.screen].parent, 0);
      cb(picked, map.marks[i].bld);
      d2_SetViewEnabled(map.view, 1);
      d2_EnableObject(d2_WinsTbl[map.screen].parent, 1);
      break;
    }
  }
  ai_CampaignStep(0xd, picked, 1, 0);
  ai_CloseMapWindow(&map);
  return picked;
}
/* 0x5b2530, the new storage slot window "Handel\Handel_Lager_Neuer_Slot" of the store obj in the building bld
   (384 B, ai_StorageWindow): the caption 0x10b; a store of type 0x116 offers one upgrade (0x10e) while level is
   below the type's max116, else the text 0x111; the others offer the first slot (0x10c) while level is below
   min0 (else 0x110) and the second (0x10d) while level2 is below min1 (else 0x111); the closing text 0x10f.
   Returns 1 for the first offer, 2 for the second, 0 when closed (the button 1 or the right button) */

int ai_NewStorageSlotWindow(AIOBJ *obj, AIBLD *bld, int level, int level2) {
  int r;
  int first;
  int second;
  int win;
  int pop;
  int txt;
  AIBTYPE *bt;

  r = 0;
  second = -1;
  first = -1;
  bt = &ai_BTypesPtr[bld->type];
  win = d2_OpenForm(0, 0, "Handel\\Handel_Lager_Neuer_Slot");
  d2_CentreViewWindows(win);
  io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN);
  if (obj->id != ob_LAGERFLAECHE_ALLGEMEIN) {
    if (level >= bt->min0)
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 5);
    else
      first = d2_GetWinObj(
          win, 0,
          io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 1,
                       0x1f40));
    if (level2 >= bt->min1)
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 6);
    else
      second = d2_GetWinObj(
          win, 0,
          io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 2,
                       0x1f40));
  } else if (level >= bt->max116) {
    io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 6);
  } else {
    txt = io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 3,
                       0x1f40);
    first = d2_GetWinObj(win, 0, txt);
  }
  io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 4, 1);
  do {
    pop = 0;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == first) {
        r = 1;
        pop = 1;
      } else if (d2_PointerObj == second) {
        r = 2;
        pop = 1;
      } else if (d2_ClickId == 1)
        pop = 1;
      if (pop)
        sv_PopRequest = 1;
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_NewStorageSlotWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return r;
}
/* 0x5b26b0, the store options window "Handel\Handel_Lageroptionen" of the building bld (2685 B; the contact
   listeners of the production buildings, kontors and stores): the store is the list's object of type 0x2a or
   0x116 (the list: the given one, else the list of the room object 2 of the building, else its objList), else
   the building's own 0x2a. Each frame it shows the store's two slot levels (lvl1c / lvl1d) against the type's
   limits (min0 / min1, max116 for a 0x116 store) with the slot orders running (event 0x12: slotOrder1c /
   slotOrder1d), the price 0x1f40 and the store's capacity level (count, text 0x107 + it, the price 0x3200).
   The first button opens ai_NewStorageSlotWindow: a bought slot (0x1f40, cm_SendMoveGoods with the slot wait)
   counts into the player record (+0x50) and the running order, or posts the order message 0x12 (n = 1: the
   first slot, ch = 1: the second); the second button buys the capacity upgrade (0x3200, message 0x13) after
   the confirmation 0x113. The buttons grey out at the limits; at capacity 3 with both slots full the text
   0x112 replaces them. The tutorial steps 0x1d frame the window */

void ai_StorageWindow(AIBLD *bld, AIOBJ *list) {
  AIBTYPE *bt;
  AIOBJ *store;
  AIOBJ *room;
  AIJOB *slots1;
  AIJOB *slots2;
  AIJOB *upgrade;
  AIJOB *ev;
  AIFIN *prec;
  int btns[8];
  int btn0, btn1;
  int win;
  int choice;
  int slot;
  int lim1, lim2;
  int level, level2;

  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  bt = &ai_BTypesPtr[bld->type];
  if (list == 0) {
    room = gm_Query(bld->objList, 1, 4, 2);
    if (room != 0)
      list = room->list;
    else
      list = bld->objList;
  }
  if ((store = gm_Query(list, 2, 0, ob_LAGERFLAECHE, 6)) == 0 &&
      (store = gm_Query(list, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6)) == 0 &&
      (store = gm_Query(bld->objList, 2, 0, ob_LAGERFLAECHE, 6)) == 0)
    return;
  ai_CampaignStep(0x1d, bld, 0, 0);
  win = d2_OpenForm(0, 0, "Handel\\Handel_Lageroptionen");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 3);
  io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_UEBERSCHRIFT);
  d2_SetForm(win, 0);
  sv_OpenWindowFrame(d2_LastWindow, 0x70b, 0x740);
  d2_SetForm(win, 4);
  sv_ButtonRow(d2_LastWindow, 0, btns, 2,
               txt_Ptrs[TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN],
               txt_Ptrs[TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN + 1]);
  btn0 = btns[0];
  btn1 = btns[1];
  if (ai_GameFlags & 0x80)
    d2_SetObjEnabled(btn1, 0);
  ai_InitProductionTables();
  d2_SetPointerSprite(0, 0);
  do {
    AIMSG msg1;

    for (ev = he_FindEvent(2, 0, HE_LAGERSLOTS_BAUEN, 3, bld->id);
         ev != 0 && ev->slotOrder1c == 0; ev = he_NextEvent())
      ;
    slots1 = ev;
    for (ev = he_FindEvent(2, 0, HE_LAGERSLOTS_BAUEN, 3, bld->id);
         ev != 0 && ev->slotOrder1d == 0; ev = he_NextEvent())
      ;
    slots2 = ev;
    upgrade = he_FindEvent(2, 0, HE_LAGER_ERWEITERN, 3, bld->id);
    d2_SetForm(win, 2);
    if (store->id != ob_LAGERFLAECHE_ALLGEMEIN) {
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH, store->lvl1c,
                   bt->min0);
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 1, 0x1f40);
      if (slots1 != 0)
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 2,
                     slots1->slotOrder1c);
      else
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 3);
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 4, store->lvl1d,
                   bt->min1);
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 1, 0x1f40);
      if (slots2 != 0)
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 2,
                     slots2->slotOrder1d);
      else
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 3);
    } else {
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN,
                   store->lvl1c, bt->max116);
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN + 1,
                   0x1f40);
      if (slots1 != 0)
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN + 2,
                     slots1->slotOrder1c);
      else
        io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN + 3);
    }
    io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH + 5,
                 store->count +
                     (TXT_M_HANDEL_LAGEROPTIONEN_RECHTER_BEREICH_ALLGEMEIN + 3),
                 0x3200);
    if (d2_ClickId != -1) {
      if (d2_PointerObj == btn0) {
        level = store->lvl1c;
        if (slots1 != 0)
          level += slots1->slotOrder1c;
        level2 = store->lvl1d;
        if (slots2 != 0)
          level2 += slots2->slotOrder1d;
        choice = ai_NewStorageSlotWindow(store, bld, level, level2);
        gm_SumListAmounts(ai_Chars[ai_PlayerId].inventory, ai_OwnPlayer);
        if (choice == 1) {
          if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], 0x1f40,
                                 ai_OwnPlayer) != 0) {
            slot = cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, 0x1f40);
            while (cm_GetSlotState(slot) == 0)
              sv_PumpNet();
            if (cm_GetSlotState(slot) == 1) {
              prec = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
              if (prec != 0)
                prec->cartSpent += 0x1f40;
              if (slots1 != 0) {
                slots1->slotOrder1c++;
              } else {
                memset(&msg1, 0, sizeof(msg1));
                msg1.type = HE_LAGERSLOTS_BAUEN;
                msg1.to = ai_Chars[bld->owner].netId;
                msg1.fromId = bld->id;
                msg1.flags = 1;
                msg1.n = 1;
                msg1.ch = 0;
                msg1.time = ai_Time_rec;
                msg1.car = store->objId;
                cm_SendLongMessage(&msg1);
              }
            }
          }
        } else if (choice == 2) {
          if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], 0x1f40,
                                 ai_OwnPlayer) != 0) {
            slot = cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, 0x1f40);
            while (cm_GetSlotState(slot) == 0)
              sv_PumpNet();
            if (cm_GetSlotState(slot) == 1) {
              prec = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
              if (prec != 0)
                prec->cartSpent += 0x1f40;
              if (slots2 != 0) {
                slots2->slotOrder1d++;
              } else {
                AIMSG msg2;

                memset(&msg2, 0, sizeof(msg2));
                msg2.type = HE_LAGERSLOTS_BAUEN;
                msg2.to = ai_Chars[bld->owner].netId;
                msg2.fromId = bld->id;
                msg2.flags = 1;
                msg2.n = 0;
                msg2.ch = 1;
                msg2.time = ai_Time_rec;
                msg2.car = store->objId;
                cm_SendLongMessage(&msg2);
              }
            }
          }
        }
      } else if (d2_PointerObj == btn1 && (ai_GameFlags & 0x80) == 0) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], 0x3200, ai_OwnPlayer) !=
            0) {
          char text[0x400];

          txt_Format(text, TXT_M_HANDEL_LAGEROPTIONEN_MB_KAPAZITAET_ERHOEHEN,
                     0x3200);
          if (sv_MessageBox((intptr_t)text, 0x101) != 0) {
            slot = cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, 0x3200);
            while (cm_GetSlotState(slot) == 0)
              sv_PumpNet();
            if (cm_GetSlotState(slot) == 1) {
              prec = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
              if (prec != 0)
                prec->cartSpent += 0x3200;
              if (upgrade != 0) {
                upgrade->capacityOrder++;
              } else {
                AIMSG msg3;

                memset(&msg3, 0, sizeof(msg3));
                msg3.type = HE_LAGER_ERWEITERN;
                msg3.to = ai_Chars[bld->owner].netId;
                msg3.fromId = bld->id;
                msg3.flags = 1;
                msg3.n = 1;
                msg3.time = ai_Time_rec;
                msg3.car = store->objId;
                cm_SendLongMessage(&msg3);
              }
            }
          }
        }
      }
    }
    if (store->id != ob_LAGERFLAECHE_ALLGEMEIN) {
      lim1 = bt->min0;
      if (slots1 != 0)
        lim1 -= slots1->slotOrder1c;
      lim2 = bt->min1;
      if (slots2 != 0)
        lim2 -= slots2->slotOrder1d;
      if (store->lvl1c >= lim1 && store->lvl1d >= lim2 && btn0 != -1) {
        d2_Objs_ptr[btn0].greyed = 1;
        d2_Objs_ptr[btn0].clickDisabled = 1;
      }
    } else {
      lim2 = 0;
      lim1 = bt->max116;
      if (slots1 != 0)
        lim1 -= slots1->slotOrder1c;
      if (store->lvl1c >= lim1 && btn0 != -1) {
        d2_Objs_ptr[btn0].greyed = 1;
        d2_Objs_ptr[btn0].clickDisabled = 1;
      }
    }
    if (store->count >= 3 || upgrade != 0) {
      if (btn1 != -1) {
        d2_Objs_ptr[btn1].greyed = 1;
        d2_Objs_ptr[btn1].clickDisabled = 1;
      }
    } else if (btn1 != -1) {
      d2_Objs_ptr[btn1].greyed = 0;
      d2_Objs_ptr[btn1].clickDisabled = 0;
    }
    if (btn1 != -1) {
      if (upgrade != 0)
        d2_SetCaption(btn1, txt_Ptrs[TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN + 2]);
      else
        d2_SetCaption(btn1, txt_Ptrs[TXT_M_HANDEL_LAGEROPTIONEN_OPTIONEN + 1]);
    }
    if (store->count >= 3 && store->lvl1c >= lim1 && store->lvl1d >= lim2) {
      if (btn1 != -1)
        d2_EnableObject(btn1, 0);
      d2_SetForm(win, 4);
      io_PrintText(TXT_M_HANDEL_LAGEROPTIONEN_MB_LAGERPLATZ_BAUEN + 7);
      btn1 = -1;
      btn0 = -1;
    }
    if (store->id == ob_LAGERFLAECHE_ALLGEMEIN) {
      ai_UpdateStoreGoods(bld, store);
      ai_LayoutStoreGoods(win, 1, 1, bld, store);
    } else {
      ai_UpdateProdGoodsList(bld, store);
      ai_LayoutProdGoodsList(win, 1, 0, bld);
    }
    if (dm_L.rup != 0 && ai_RunAllowsWindow() == 1)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_StorageWindow, 0x657c7) != 0);
  sv_CameraFollow();
  d2_CloseView(win);
  ai_CampaignStep(0x1d, bld, 1, 0);
}
/* 0x5b3130, the talent window "Special\Talente" (the robber / rhetoric / tavern contact listeners): the player's
   talent `talent` (0 .. 4, AICHAR.skills) with its picture (pics + level / 42, at most 5) and value bar, and the
   offer to train it for a price by its level (1 / 2 / 4 / 6 / 9 / 12, one less when the order 0x3a / 0x1a / 0x17 /
   0x18 / 0x19 of the talent reports the flag 2); a running training event 0x60 of the player shows its progress
   instead, a talent of 252 or more cannot be trained. OK pays the price (cm_SendMoneyDelta) and sends the
   training message 0x60 (AIMSG.training, as am.c's ai_ExecuteTrainSkill) */

void ai_TalentWindow(struct AIBLD *bld, AIOBJ *room, int talent) {
  AIMSG msg;
  int pics[5];
  int orders[5];
  int discount;
  int canTrain;
  int form;
  int bar;
  int w;
  int text;
  unsigned char price;
  float level;
  float total;
  AIJOB *ev;
  ORDMSG arg;

  pics[0] = 0x25e;
  pics[1] = 0x264;
  pics[2] = 0x26a;
  pics[3] = 0x270;
  pics[4] = 0x276;
  ev = he_FindEvent(2, 2, ai_PlayerId, 0, HE_TALENT_SPIELER);
  canTrain = 0;
  memset(&arg, 0, sizeof(arg));
  orders[0] = 0x3a;
  orders[1] = 0x1a;
  orders[2] = 0x17;
  orders[3] = 0x18;
  orders[4] = 0x19;
  arg.kind = 1;
  if (talent >= 5)
    return;
  discount =
      (ord_DispatchOrder(orders[talent], &ai_Chars[ai_PlayerId], &arg) & 2) ? -1
                                                                            : 0;
  if (ai_Chars[ai_PlayerId].skills[talent] < 0x2a)
    price = 1;
  else if (ai_Chars[ai_PlayerId].skills[talent] < 0x54)
    price = 2;
  else if (ai_Chars[ai_PlayerId].skills[talent] < 0x7e)
    price = 4;
  else if (ai_Chars[ai_PlayerId].skills[talent] < 0xa8)
    price = 6;
  else
    price = ai_Chars[ai_PlayerId].skills[talent] < 0xd2 ? 9 : 12;
  price += discount;
  form = d2_OpenForm(0, 0, "Special\\Talente");
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_CentreViewWindows(form);
  d2_SetForm(form, 1);
  d2_SetPointerSprite(0, 0);
  text = talent + TXT_TALENTE;
  io_PrintText(TXT_MN_TALENT_UEBERSCHRIFT, text);
  io_PrintText(talent + TXT_TALENTE_HILFT_BEI);
  d2_SetForm(form, 2);
  w = d2_WinsTbl[d2_LastWindow].w;
  level = ai_Chars[ai_PlayerId].skills[talent] * 0.023809524f;
  if (!(level < 5.0f))
    level = 5.0f;
  bar = d2_WinOpenPic(w / 2 - 0x18, 4, (int)(pics[talent] + level),
                      d2_LastWindow);
  sv_ValueBar(w / 2 - 0x23, 0x3c, ai_Chars[ai_PlayerId].skills[talent], 0x4df);
  d2_SetForm(form, 3);
  if (ev != 0) {
    io_PrintText(TXT_MN_TALENT_VERBESSERN + 2, ev->trainSkill + TXT_TALENTE,
                 text);
  } else if (ai_Chars[ai_PlayerId].skills[talent] >= 0xfc) {
    io_PrintText(TXT_MN_TALENT_VERBESSERN + 1);
  } else {
    if (ai_Chars[ai_PlayerId].money >= price) {
      if (discount == 0) {
        switch (ls_GetLanguage()) {
        case 0:
          io_PrintText(TXT_MN_TALENT_VERBESSERN, price, text);
          break;
        case 1:
          io_PrintText(TXT_MN_TALENT_VERBESSERN, price, text);
          break;
        }
      } else {
        switch (ls_GetLanguage()) {
        case 0:
          io_PrintText(TXT_MN_TALENT_VERBESSERNBILLIG,
                       (ai_Chars[ai_PlayerId].sex ? TXT_AEMTER_WEIBLICH
                                                  : TXT_AEMTER_MAENNLICH) +
                           ai_Chars[ai_PlayerId].secondOffice,
                       price, text);
          break;
        case 1:
          io_PrintText(TXT_MN_TALENT_VERBESSERNBILLIG,
                       (ai_Chars[ai_PlayerId].sex ? TXT_AEMTER_WEIBLICH
                                                  : TXT_AEMTER_MAENNLICH) +
                           ai_Chars[ai_PlayerId].secondOffice,
                       text, price);
          break;
        }
      }
      canTrain = 1;
    } else {
      io_PrintText(TXT_MN_TALENT_VERBESSERN + 3, price, text);
    }
  }
  do {
    if (ev != 0 && bar != -1) {
      AITIME due;

      due = ev->start;
      gm_AddTime(&due, 5, 0, 0);
      total = (float)gm_MinutesBetween(&ev->start, &ev->end);
      d2_Objs_ptr[bar].fillFraction =
          (float)gm_MinutesBetween(&ev->start, &ai_Time_rec) / total;
    }
    if (dm_L.rup != 0 && d2_FocusedInput == 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      if (canTrain) {
        cm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -(int)price);
        msg.flags = 1;
        msg.type = HE_TALENT_SPIELER;
        msg.training.talent = (unsigned char)talent;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = ai_Chars[ai_PlayerId].netId;
        cm_SendLongMessage(&msg);
        ai_CampaignStep(0x2c, 0, 0, talent);
        sv_PopRequest = 1;
      }
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_TalentWindow, 0x677c7) != 0);
  sv_CameraFollow();
  d2_CloseView(form);
}
#pragma pack(push, 1)
typedef struct
    AIWINDOWROW { /* the row record the window page functions take (ai_BlackmailContactWindow builds it) */
  int win;        /* 0x00, the window, -1 none */
  int pageA;      /* 0x04, the page of the pictures */
  int pageB;      /* 0x08, the page of the text */
  int pageC;      /* 0x0c, the page of the balance bar */
  int entry;      /* 0x10, the page entry index */
  int record;     /* 0x14, the gv table record id */
} AIWINDOWROW;

#pragma pack(pop)

void ai_ShowWindowRow(AIWINDOWROW *row);

/* 0x5b3630, the sabotage window "misc\perga_rolle" (ai_RobberContact's map pick callback, with the picked
   building target; nothing for none or an ownerless one). @original: the body reads its first parameter as a
   character (he_NoEvent4bPair / 2ePair / 88Pair with it, its id word at +0 for the texts 0x1704 / 0x409f), the
   (character, building) call of ai_MapPick's flags 2 (ai_LawSelectionEntry), but ai_RobberContact registers it
   with flags 1 (push 1 at 0x596510), whose call passes the picked building as both arguments (0x5b23b5,
   0x5b248f): the game's own mismatch, kept (byte). The price is 2 % of the player's worth
   plus 5 % of the building's equipment value (gm_EquipmentValue 100), halved when the order 0x1b reports the flag
   2; the player must have it (sv_CheckGoodAmount). A running sabotage event 0x19 of the player on the building
   gives the text 0x1702, an insult running from ch to the player (he_NoEvent4bPair) 0x1703, a quarrel between
   them (he_NoEvent2ePair) 0x1704, a building under protection (he_NoProtectionEvent) 0x1705 and a haunting of the
   player by ch (he_NoEvent88Pair) 0x409f. Else the window (texts 0x1700 / 0x1711: the price, the owner, the
   building kind's name; the row of the player's talent 2) asks: its button sends the sabotage message 0x19 (the
   building, the price; in the cm group "sabotage") and tells it with the text 0x1701, a right click or the
   button 1 close it. Returns 1 once the sabotage was ordered, else 0 */

int ai_SabotageCallback(AICHAR *ch, AIBLD *target) {
  int ordered;
  int price;
  int win;
  int ok;
  AIJOB *ev;
  AIWINDOWROW row;
  union {
    AIMSG msg;
    char text[0x100]; /* a short note reuses the message's buffer */
  } buf;
  char note[0x80];
  char text[0x400];
  ORDMSG arg;

  ordered = 0;
  if (target == 0 || target->owner == 0xffff)
    return 0;
  memset(&arg, 0, sizeof(arg));
  arg.kind = 1;
  price = (int)(gm_GetWorth(ai_Chars[ai_PlayerId].id) * 0.02f +
                gm_EquipmentValue(target, 100) * 0.05f);
  if (ord_DispatchOrder(0x1b, &ai_Chars[ai_PlayerId], &arg) & 2)
    price /= 2;
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) == 0)
    return 0;
  for (ev = he_FindEvent(2, 2, ai_PlayerId, 0, HE_SABOTAGE); ev != 0;
       ev = he_NextEvent()) {
    if (ev->bldId == target->id) {
      txt_Format(text, TXT_MN_SABOTAGE_FEEDBACK + 1, target->owner, target);
      sv_MessageBox((intptr_t)text, 0);
      return 0;
    }
  }
  if (he_NoEvent4bPair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(text, TXT_MN_SABOTAGE_FEEDBACK + 2, target->owner, target);
    sv_MessageBox((intptr_t)text, 0);
    return 0;
  }
  if (he_NoEvent2ePair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(text, TXT_MN_SABOTAGE_FEEDBACK + 3, ch->id);
    sv_MessageBox((intptr_t)text, 0);
    return 0;
  }
  if (he_NoProtectionEvent(target) == 0) {
    txt_Format(buf.text, TXT_MN_SABOTAGE_FEEDBACK + 4, target);
    sv_MessageBox((intptr_t)buf.text, 0);
    return 0;
  }
  if (he_NoEvent88Pair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(text, TXT_MN_HEIMSUCHUNG_FEEDBACK_OPFER, ch->id);
    sv_MessageBox((intptr_t)text, 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  ok = d2_GetWinObj(
      win, 1,
      io_PrintText(TXT_MN_SABOTAGE_MENUE, TXT_MN_FINSTERE_PREISE + 1, price,
                   target->owner,
                   target->type * 14 + TXT_GEB_KEIN_GEBAEUDE_NAME));
  memset(&row, 0xff, sizeof(row));
  row.win = win;
  row.pageA = 2;
  row.pageB = 3;
  row.pageC = 4;
  row.entry = 2;
  row.record = 0x18;
  ai_ShowWindowRow(&row);
  while (sv_RunFrame(ai_SabotageCallback, 0x677c7) != 0) {
    if (dm_L.rup != 0 || d2_ClickId == 1)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT && ok != -1 && d2_PointerObj == ok) {
      buf.msg.type = HE_SABOTAGE;
      buf.msg.to = ai_Chars[ai_PlayerId].netId;
      buf.msg.fromId = ai_PlayerBuilding->id;
      buf.msg.flags = 1;
      buf.msg.sabotage.price = price;
      buf.msg.sabotage.bld = target->id;
      cm_BeginGroup("sabotage");
      cm_SendLongMessage(&buf.msg);
      cm_EndGroup("sabotage");
      txt_Format(note, TXT_MN_SABOTAGE_FEEDBACK, target->masterId,
                 target->type * 14 + TXT_GEB_KEIN_GEBAEUDE_NAME);
      sv_MessageBox((intptr_t)note, 0);
      sv_PopRequest = 1;
      ordered = 1;
    }
  }
  d2_CloseView(win);
  return ordered;
}
/* 0x5b3ad0, the espionage window "locations\\wohnsitz\\spy" (ai_EspionageAmountMenu's amount menu callback, with the
   picked character ch). An espionage event 0x18 of the player already on ch asks (text 0x42c1) to end it: yes
   sets its end time to now and sends it (cm_SendExSetHE). Five running ones give the text 0x42c0. Else the window:
   the caption 0x42be, a slider of three lengths (texts 0x42bb .. 0x42bd), and every frame the price 0x42b8 for ch:
   0.5 % of the player's worth plus 0.5 % of ch's, times 1 + 0.33 * the length. Its first button (0x42b9) sends
   the espionage message 0x18 (the player's building, ch, the price, the length; in the cm group "spionage") when
   the player has the price, tells it with the text 0x42bf and closes; the second button (0x42ba), a right click or
   an empty pick close it. Returns 1 once the espionage was ordered, else 0 */

/* The click id goes through a local (click) and the close button's test repeats it (`click != -1 &&`, threaded
   away: no code): the image loads d2_ClickId into eax for its one compare (tl:0x5a1caf mov eax, [d2_ClickId]) and
   its extra reference raises price above win, so the TL keeps the view in ebp (saved at the window's start,
   tl:0x5a1ac7) and the price in edi. Spelled on the global (`d2_ClickId != -1 &&` in both tests) the registers
   come out right but the retest after sv_CheckGoodAmount stays (91 bytes); without the repeated test (or with
   price block-scoped, other declaration orders, the loop's continue as if / else, base folded into price, the
   event loop's init outside the for, 0..63 externs) the TL keeps the view in edi. The exe is byte either way
   (round 17). */
int ai_EspionageAmountCB(AICHAR *ch, int unused) {
  int ordered;
  int running;
  int win;
  int caption;
  int slider;
  int base;
  int price;
  int click;
  int buttons[2];
  float factor;
  float own;
  AIJOB *ev;
  AIMSG msg;
  char text[0x400];

  ordered = 0;
  running = 0;
  for (ev = he_FindEvent(2, 2, ai_PlayerId, 0, HE_SPIONAGE); ev != 0;
       ev = he_NextEvent()) {
    if (ev->id4 == ch->netId) {
      txt_Format(text, TXT_MN_NEU_SPIONAGE_FEEDBACK + 2, ch->id);
      if (sv_MessageBox((intptr_t)text, 0x101) != 0) {
        ev->end = ai_Time_rec;
        ev->exSlot = cm_SendExSetHE(-1, ev);
      }
      return 0;
    }
    running++;
  }
  if (running >= 5) {
    txt_Format(text, TXT_MN_NEU_SPIONAGE_FEEDBACK + 1, 5);
    sv_MessageBox((intptr_t)text, 0x104);
    return 0;
  }
  win = d2_OpenForm(0, 0, "locations\\wohnsitz\\spy");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 2);
  caption = d2_CreateWinText(0, 3, txt_Ptrs[TXT_MN_NEU_SPIONAGE_QUALITY + 3],
                             d2_LastWindow);
  d2_Objs_ptr[caption].centred = 1;
  d2_Objs_ptr[caption].w = d2_WinsTbl[d2_LastWindow].w;
  d2_SetObjFont(caption, 0x54);
  slider =
      d2_WinOpenSlider(0x57, 0x14, 0xc8, 0, 100, 0x7b, 0x82, d2_LastWindow);
  d2_SetObjValue(slider, 0, 2, 0, 1);
  d2_SetList(slider, 3, txt_Ptrs[TXT_MN_NEU_SPIONAGE_QUALITY],
             txt_Ptrs[TXT_MN_NEU_SPIONAGE_QUALITY + 1],
             txt_Ptrs[TXT_MN_NEU_SPIONAGE_QUALITY + 2]);
  d2_SetForm(win, 3);
  sv_ButtonRow(d2_LastWindow, 0, buttons, 2, txt_Ptrs[TXT_MN_NEU_SPIONAGE_CMD],
               txt_Ptrs[TXT_MN_NEU_SPIONAGE_CMD + 1]);
  while (sv_RunFrame(ai_EspionageAmountCB, 0x677c7) != 0) {
    if (dm_L.rup != 0 || ch->id == 0xffff) {
      sv_PopRequest = 1;
      continue;
    }
    factor = d2_GetObjValue(slider) * 0.33f + 1.0f;
    own = gm_GetWorth(ai_Chars[ai_PlayerId].id) * 0.005f;
    base = (int)(own + gm_GetWorth(ch->id) * 0.005f);
    price = (int)(base * factor);
    d2_SetForm(win, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_NEU_SPIONAGE_MENUE, price, ch->id);
    click = d2_ClickId;
    if (click == -1)
      continue;
    if (d2_PointerObj == buttons[0] &&
        sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) != 0) {
      msg.type = HE_SPIONAGE;
      msg.flags = 2;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.fromId = -1;
      msg.espionage.target = ch->netId;
      msg.espionage.bld =
          ai_Chars[ai_PlayerId].bld2 != 0 ? ai_Chars[ai_PlayerId].bld2->id : -1;
      msg.espionage.price = price;
      cm_BeginGroup("spionage");
      msg.espionage.length = d2_GetObjValue(slider);
      cm_SendLongMessage(&msg);
      cm_EndGroup("spionage");
      txt_Format(text, TXT_MN_NEU_SPIONAGE_FEEDBACK, ch->id);
      sv_MessageBox((intptr_t)text, 0x100);
      sv_PopRequest = 1;
      ordered = 1;
    } else if (click != -1 && d2_PointerObj == buttons[1]) {
      sv_PopRequest = 1;
    }
  }
  d2_CloseView(win);
  sv_CameraFollow();
  return ordered;
}
/* 0x5b3f30, the beating window "misc\perga_rolle" (ai_RobberContact's amount menu callback, with the picked
   character ch). The price is 0.85 % of the player's worth, halved when the order 0x1b reports the flag 2. A
   running beating event 0x1a of the player on ch gives the text 0x170a; the player must have the price
   (sv_CheckGoodAmount); an insult running from ch to the player (he_NoEvent4bPair) gives 0x170b, a quarrel between
   them (he_NoEvent2ePair) 0x170c, a haunting of the player by ch (he_NoEvent88Pair) 0x409f. Else the window
   (texts 0x1708 / 0x1711: the price, ch; the row of the player's talent 3) asks: its button sends the beat-up
   message 0x1a (ch, a random object of ch's, the price; in the cm group "beatup", as am.c's ai_ExecuteBeatUp) and
   tells it with the text 0x1709, a right click or the button 1 close it. Returns 1 once the beating was ordered,
   else 0 */

int ai_BeatingCallback(AICHAR *ch, int n) {
  int ordered;
  int ok;
  int price;
  int win;
  AIJOB *ev;
  AIWINDOWROW row;
  union {
    AIMSG msg;
    char text[0x100]; /* the short notes reuse the message's buffer */
  } buf;
  char text[0x400];
  ORDMSG arg;

  ok = -1;
  ordered = 0;
  memset(&arg, 0, sizeof(arg));
  arg.kind = 1;
  price = (int)(gm_GetWorth(ai_Chars[ai_PlayerId].id) * 0.0085f);
  if (ord_DispatchOrder(0x1b, &ai_Chars[ai_PlayerId], &arg) & 2)
    price /= 2;
  for (ev = he_FindEvent(2, 2, ai_PlayerId, 0, HE_PRUEGEL); ev != 0;
       ev = he_NextEvent()) {
    if (ev->id3 == ch->netId) {
      txt_Format(text, TXT_MN_VERPRUEGELN_FEEDBACK + 1, ch->id);
      sv_MessageBox((intptr_t)text, 4);
      return 0;
    }
  }
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) == 0)
    return 0;
  if (he_NoEvent4bPair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(buf.text, TXT_MN_VERPRUEGELN_FEEDBACK + 2, ch->id);
    sv_MessageBox((intptr_t)buf.text, 0);
    return 0;
  }
  if (he_NoEvent2ePair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(buf.text, TXT_MN_VERPRUEGELN_FEEDBACK + 3, ch->id);
    sv_MessageBox((intptr_t)buf.text, 0);
    return 0;
  }
  if (he_NoEvent88Pair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(buf.text, TXT_MN_HEIMSUCHUNG_FEEDBACK_OPFER);
    sv_MessageBox((intptr_t)buf.text, 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  d2_SetPointerSprite(0, 0);
  if (ch != 0) {
    d2_SetForm(win, 1);
    ok = d2_GetWinObj(win, 1,
                      io_PrintText(TXT_MN_VERPRUEGELN_MENUE,
                                   TXT_MN_FINSTERE_PREISE + 1, price, ch->id));
  }
  memset(&row, 0xff, sizeof(row));
  row.win = win;
  row.pageA = 2;
  row.pageB = 3;
  row.pageC = 4;
  row.entry = 3;
  row.record = 0x15;
  ai_ShowWindowRow(&row);
  while (sv_RunFrame(ai_BeatingCallback, 0x677c7) != 0) {
    if (dm_L.rup != 0 || d2_ClickId == 1)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT && ok != -1 && d2_PointerObj == ok) {
      buf.msg.type = HE_PRUEGEL;
      buf.msg.to = ai_Chars[ai_PlayerId].netId;
      buf.msg.fromId = ai_PlayerBuilding->id;
      buf.msg.flags = 1;
      buf.msg.u.s.cost = price;
      buf.msg.ch = ch->netId;
      buf.msg.arg[0] = ord_RandomObjectId(ch);
      cm_BeginGroup("beatup");
      cm_SendLongMessage(&buf.msg);
      cm_EndGroup("beatup");
      txt_Format(text, TXT_MN_VERPRUEGELN_FEEDBACK, ch->id);
      sv_MessageBox((intptr_t)text, 0);
      sv_PopRequest = 1;
      ordered = 1;
    }
  }
  d2_CloseView(win);
  return ordered;
}

/* 0x5b4340, the evidence details window "privillegien\Beweise_Details" (ai_EvidenceBookWindow, for the player's
   character me and a character of the book): the crimes of culprit that me holds (gv_HeldCrimesOf, up to 32),
   copied from ai_Crimes and sorted by law (gv_SortCrimesByLaw), each a row of its law's name (txt_Ptrs[law * 5 +
   0x13fd]) and the law's pictures (gv_GetTableRecord); the caption 0x1742 names the culprit, the text 0x174a
   follows when the order 0x16 reports the flag 2 for the culprit. A right click closes it. Nothing for an empty
   culprit or none held */

void ai_EvidenceDetailsWindow(AICHAR *me, AICHAR *culprit) {
  int n;
  int i;
  int k;
  int win;
  int list;
  AIDEC pos;
  int ids[0x20];
  ORDMSG arg;
  CRIME crimes[0x20];

  if (culprit->id == 0xffff)
    return;
  n = gv_HeldCrimesOf(culprit->netId, ids, me->id);
  if (n < 1)
    return;
  for (i = 0; i < n; i++)
    crimes[i] = ai_Crimes[ids[i]];
  gv_SortCrimesByLaw(n, crimes);
  win = d2_OpenForm(0, 0, "privillegien\\Beweise_Details");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  list = d2_LastWindow;
  d2_SetForm(win, 4);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, list, 0x767);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_BEWEISE_SICHTEN_DETAILS_TITEL, culprit->id);
  d2_SetForm(win, 2);
  for (i = 0; i < n; i++) {
    ai_LeftAlignedText(txt_Ptrs[crimes[i].law * 5 +
                                TXT_STADTGESETZE_RECHTSPRECHUNG_HAERTE_NAME],
                       10, i * 0x28 + 10, 0x13b, 0x55);
    if (gv_GetTableRecord(crimes[i].law, &pos) != 0 && pos.guilt != 0)
      for (k = 0; k < pos.guilt; k++)
        d2_WinOpenPic(k * 0x10 + 0x154, i * 0x28 + 10, 0x526, d2_LastWindow);
  }
  memset(&arg, 0, sizeof(arg));
  arg.kind = 1;
  d2_SetForm(win, 3);
  if (ord_DispatchOrder(0x16, culprit, &arg) & 2)
    io_PrintText(TXT_MN_BEWEISE_SICHTEN_IMMUN);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_EvidenceDetailsWindow, 0x657c7) != 0);
  d2_CloseView(win);
}
void ai_RightAlignedText(char *text, int x, int y, int w, int font);

/* 0x5b4590, the evidence book "privillegien\Beweise_Sichten" (the study's plate, ai_StudyContact): the caption 0x173f,
   then one amount row per culprit the player holds evidence of (gv_RankCulpritsAll, up to 32; gm_FindChar), with
   "%i (%i) %s": the evidence count, the open ones and the word 0x1748 / 0x1749 (one / more); none gives the text
   0x1741. A clicked row opens its culprit's details (ai_EvidenceDetailsWindow); a right click closes the book and
   the camera follows. bld (the study) is not read */

void ai_EvidenceBookWindow(AIBLD *bld) {
  int n;
  int count;
  int i;
  int win;
  int list;
  int sel;
  AICHAR *me;
  AICHAR *ch;
  char text[0x40];
  int ids[0x20];
  int open[0x20];
  int total[0x20];
  LCAMOUNTROW rows[0x20];

  me = &ai_Chars[ai_PlayerId];
  win = d2_OpenForm(0, 0, "privillegien\\Beweise_Sichten");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_BEWEISE_SICHTEN_TITEL);
  d2_SetForm(win, 2);
  list = d2_LastWindow;
  d2_SetForm(win, 3);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, list, 0x767);
  count = gv_RankCulpritsAll(ids, open, total, me->id);
  n = 0;
  for (i = 0; i < count; i++) {
    ch = gm_FindChar(ids[i]);
    if (ch != 0) {
      rows[n].rec = ch;
      rows[n].x2c = total[i];
      rows[n].x34 = open[i];
      ai_AmountRowStatus(&rows[n]);
      rows[n].pickable = 1;
      n++;
    }
  }
  d2_SetForm(win, 2);
  if (n != 0) {
    for (i = 0; i < n; i++) {
      txt_Format(text, (intptr_t)"%i (%i) %s", rows[i].x2c, rows[i].x34,
                 (rows[i].x2c != 1) + TXT_MN_BEWEISE_SICHTEN_BEWEIS);
      rows[i].x = 0x32;
      rows[i].y = i * 0x69 + 10;
      ai_AmountRow(0x32, i * 0x69 + 10, d2_LastWindow, 0x56, &rows[i], 1);
      ai_RightAlignedText(text, d2_WinsTbl[d2_LastWindow].w - 0xf,
                          i * 0x69 + 10 + 0x2d, 200, 0x55);
    }
  } else {
    io_PrintText(TXT_MN_BEWEISE_SICHTEN_NICHT_VORHANDEN, ai_PlayerId);
  }
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      sel = -1;
      for (i = 0; i < n; i++) {
        if (d2_PointerObj == rows[i].ctl[0]) {
          sel = i;
          break;
        }
      }
      if (sel > -1)
        ai_EvidenceDetailsWindow(&ai_Chars[ai_PlayerId], rows[sel].rec);
    }
  } while (sv_RunFrame(ai_EvidenceBookWindow, 0x657c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
int ai_BribeAmountCB(AICHAR *ch, int n, int a, int b);

/* 0x5b4820, the bribe window "misc\perga_rolle" (ai_OpenRobberBribe's amount menu callback, with the picked
   character ch): the text 0x174d (ch, the player's currency) with a money slider (up to 0.078 % of the two
   characters' worth together, ai_AmountLimit against the player's goods value, in the player's currency) and the
   give button, the text 0x174e with the cancel button, the row of the player's talent 2. Give, when the player
   has the amount: it goes on the player's record (AIFIN.spyPaid) and to ch (cm_SendMoveGoods), the relation of ch
   to the player rises by amount * (6 with the flag 0x800 of the player's flags1cc, else 4) * 500 / the two worths
   (cm_SendRelations, the slot waited for), a player character ch (kind 6 / 7) gets the news 0x1751, and the
   bribe is a crime (gv_Accuse law 0x10). Returns 1 once the bribe was given, else 0.
   @original: a and b are never passed (the menu calls pick(ch, 0)); the original declares them: parameters get
   their symbol ids in reverse order, so ch is id 4, and the hash of ch->id then sorts each
   gm_GetWorth(ai_PlayerId) + gm_GetWorth(ch->id) with the player's call first */

int ai_BribeAmountCB(AICHAR *ch, int n, int a, int b) {
  int given;
  int win;
  int text;
  int slider;
  int ok;
  int cancel;
  int max;
  int limit;
  int goods;
  int value;
  int amount;
  int slot;
  int relation;
  AIFIN *rec;
  AIWINDOWROW row;
  char news[0x400];

  given = 0;
  if (ch == 0)
    return 0;
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  text = io_PrintText(TXT_MN_BESTECHEN_AUSWAHL, ch->id, ai_OwnPlayer);
  slider = d2_GetWinObj(win, 1, text);
  ok = d2_GetWinObj(win, 1, text + 1);
  max = (int)(abs(gm_GetWorth(ai_PlayerId) + gm_GetWorth(ch->id)) * 0.00078431371f);
  goods = gm_GetGoodsValue(&ai_Chars[ai_PlayerId]);
  ai_AmountLimit(max, goods, 0x20, &limit);
  d2_SetObjValue(slider, gm_ConvertMoney(max, ai_OwnPlayer),
                 gm_ConvertMoney(limit, ai_OwnPlayer),
                 gm_ConvertMoney(max, ai_OwnPlayer));
  cancel = d2_GetWinObj(win, 1, io_PrintText(TXT_MN_BESTECHEN_AUSWAHL + 1));
  memset(&row, 0xff, sizeof(row));
  row.win = win;
  row.pageA = 2;
  row.entry = 2;
  row.pageB = 3;
  row.pageC = 4;
  row.record = 0x10;
  ai_ShowWindowRow(&row);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      value = d2_GetObjValue(slider);
      amount = gm_PlayerFactor(value, ai_OwnPlayer);
      if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], amount, ai_OwnPlayer) == 0)
        continue;
      rec = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
      if (rec != 0)
        rec->spyPaid += amount;
      cm_SendMoveGoods(ch->netId, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                       amount);
      relation =
          (int)(amount *
                ((ai_Chars[ai_PlayerId].flags1cc & 0x800) ? 6.0f : 4.0f) *
                500.0f / (gm_GetWorth(ai_PlayerId) + gm_GetWorth(ch->id)));
      slot =
          cm_SendRelations(ai_Chars[ai_PlayerId].netId, ch->netId, relation, 1);
      while (cm_GetSlotState(slot) == 0)
        sv_PumpNet();
      if (ch->kind == 6 || ch->kind == 7) {
        txt_Format(news, TXT_MN_BESTECHEN_MB_OPFER, ai_PlayerId, amount);
        he_ShowNews(ch->netId, -1, news, 0, 0x5fb, "_NACHRICHTEN_HS_22");
      }
      gv_Accuse(0x10, 1, ai_Chars[ai_PlayerId].netId, ch->netId, -1);
      sv_PopRequest = 1;
      given = 1;
    } else if (d2_PointerObj == cancel) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_BribeAmountCB, 0x677c7) != 0);
  d2_CloseView(win);
  return given;
}

/* 0x5b4bf0, the bribe amount menu of the robbers' room (105 B, ai_RobberContact): the AMOUNTCFG with mode
   0x40400, the filter's high word from gypsyFilter (its low word stored 0) and kind 6, the prompt 0x174f, the menu with the callback ai_BribeAmountCB; the
   camera follows again */

void ai_OpenRobberBribe(AIBLD *bld) {
  AMOUNTCFG cfg;
  char text[0x100];

  memset(&cfg, 0, sizeof(cfg));
  cfg.mode = 0x40400;
  cfg.kind = 6;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  cfg.classMask[0] = 0;
  txt_Format(text, TXT_MN_BESTECHEN_2D_AUSWAHL);
  ai_AmountMenu(&cfg, text, 0, (int (*)(AICHAR *, int))ai_BribeAmountCB);
  sv_CameraFollow();
}
/* 0x5b4c60, the threatening letter window "misc\perga_rolle" (ai_DrohbriefWindow's amount menu callback, with the
   picked character ch; nothing for none, an empty pick, the player, or a player without 2 money). A haunting of
   the player by ch (he_NoEvent88Pair) gives the text 0x409f, no evidence of ch's crimes (gv_HeldCrimeCount) the
   text 0x1756. Else the window (text 0x1759: the evidence count with the word 0x1752 / 0x1753, ch; the row of
   the player's talent 4) asks: its button takes the 2 (cm_SendMoneyDelta) and, when a random number plus the
   mix of the two characters (gm_Mix 4) reaches 1, sends the quarrel message 0x2e from ch to the player (text
   0x175b), else tells the letter failed (0x175c); the second button or a right click close it. Returns 1 once
   the letter went out, else 0 */

int ai_DrohbriefAmountCB(AICHAR *ch, int unused) {
  int sent;
  int n;
  int win;
  int text;
  int ok;
  int cancel;
  float chance;
  AICHAR *me;
  AIWINDOWROW row;
  AIMSG msg;

  sent = 0;
  if (ch == 0)
    return 0;
  if (ch->id == 0xffff)
    return 0;
  if (ch->id == ai_PlayerId)
    return 0;
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 2) == 0)
    return 0;
  if (he_NoEvent88Pair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    /* @original each message has its own block-local text buffer, packed into one frame slot; the 0x1756
       one is smaller: two buffers of one size compare equal and VC6 cross-jumps the two message exits into
       one, of different sizes it keeps both with their own epilogue as the original */
    char haunt[0x400];
    txt_Format(haunt, TXT_MN_HEIMSUCHUNG_FEEDBACK_OPFER, ch->id);
    sv_MessageBox((intptr_t)haunt, 0);
    return 0;
  }
  me = &ai_Chars[ai_PlayerId];
  n = gv_HeldCrimeCount(ch->netId, ai_PlayerId);
  if (n <= 0) {
    char none[0x200];
    txt_Format(none, TXT_M2_BEWEISE_FEHLEN, ch->id);
    sv_MessageBox((intptr_t)none, 0);
    return 0;
  }
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 2) == 0)
    return 0;
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  text = io_PrintText(TXT_MN_DROHBRIEF_INTRO, n,
                      (n != 1) + TXT_M2_REPLACE_FALL_1, ch->id, ch->id);
  ok = d2_GetWinObj(win, 1, text);
  cancel = d2_GetWinObj(win, 1, text + 1);
  memset(&row, 0xff, sizeof(row));
  row.win = win;
  row.pageA = 2;
  row.pageB = 3;
  row.pageC = 4;
  row.entry = 4;
  row.record = 0x13;
  ai_ShowWindowRow(&row);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == ok) {
        char note[0x400];
        cm_SendMoneyDelta(me->netId, -2);
        chance = gm_Mix(me, ch, 4);
        if (util_RandomF() + chance >= 1.0f) {
          msg.type = HE_DROHEN;
          msg.to = ch->netId;
          msg.fromId = -1;
          msg.flags = 2;
          msg.arg[1] = me->netId;
          msg.arg[0] = ch->netId;
          cm_SendLongMessage(&msg);
          txt_Format(note, TXT_MN_DROHBRIEF_EVENT_TAETER, ch->id);
        } else {
          txt_Format(note, TXT_MN_DROHBRIEF_EVENT_TAETER + 1, ch->id, ch->id);
        }
        sv_MessageBox((intptr_t)note, 0);
        sv_PopRequest = 1;
        sent = 1;
      } else if (d2_PointerObj == cancel) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_DrohbriefAmountCB, 0x677c7) != 0);
  d2_CloseView(win);
  return sent;
}
/* 0x5b4fb0, the threatening-letter ("Drohbrief") window of the rhetoric contact 0x5965f0 (83 B): the amount
   menu 0x5c1130 with the config (mode 0x400, kind 6, the filter gypsyFilter, the rest cleared), the contact's
   text 0x1758 and the callback 0x5b4c60, whose result it returns; bld is not read */

int ai_DrohbriefWindow(AIBLD *bld) {
  AMOUNTCFG cfg;

  memset(&cfg, 0, sizeof(cfg));
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  return (int)ai_AmountMenu(&cfg, txt_Ptrs[TXT_MN_DROHBRIEF_2D_AUSWAHL], 0,
                            ai_DrohbriefAmountCB);
}
/* 0x5b5010, the denounce window "misc\perga_rolle" (the ANSCHWAERZEN plate of ai_FeastContact; nothing for no
   building or a player without 2 money): the amount menu (mode 0x400, kind 6, the gypsy filter) picks the
   culprit (text 0x175f), a second one with the same config the character to denounce him to (0x1760). No
   evidence of the culprit's crimes held by the player (gv_HeldCrimeCount) gives the text 0x1756, a player
   without 3 money nothing; else the window (text 0x1761: the evidence count with the word 0x1752 / 0x1753, the
   two characters) asks: its button sends the denunciation message 0x2f to the second character (flags 9,
   arg[0] the culprit, arg[1] the player, arg[2] the receiver), takes the 3 (cm_SendMoneyDelta) and tells it
   (0x1762); the second button or a right click close it. The camera follows after the menus */

void ai_DenounceWindow(AIBLD *bld) {
  int n;
  int win;
  int text;
  int ok;
  int cancel;
  AICHAR *culprit;
  AICHAR *judge;
  AMOUNTCFG cfg;
  char title[0x40];
  char note[0x200];

  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 2) == 0 || bld == 0)
    return;
  memset(&cfg, 0, sizeof(cfg));
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  txt_Format(title, TXT_MN_ANSCHWAERZEN_2D_AUSWAHL);
  culprit = ai_AmountMenu(&cfg, title, 0, 0);
  if (culprit == 0)
    return;
  txt_Format(title, TXT_MN_ANSCHWAERZEN_2D_AUSWAHL + 1, culprit->id);
  judge = ai_AmountMenu(&cfg, title, 0, 0);
  if (judge == 0)
    return;
  n = gv_HeldCrimeCount(culprit->netId, ai_PlayerId);
  if (n <= 0) {
    txt_Format(note, TXT_M2_BEWEISE_FEHLEN, culprit->id);
    sv_MessageBox((intptr_t)note, 0);
    sv_CameraFollow();
    return;
  }
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 3) == 0) {
    sv_CameraFollow();
    return;
  }
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  text = io_PrintText(TXT_MN_ANSCHWAERZEN_INTRO, n,
                      (n != 1) + TXT_M2_REPLACE_FALL_1, judge->id, culprit->id);
  ok = d2_GetWinObj(win, 1, text);
  cancel = d2_GetWinObj(win, 1, text + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == ok) {
        AIMSG msg;

        msg.to = judge->netId;
        msg.fromId = judge->netId;
        msg.type = HE_ANSCHWAERZEN_MSG;
        msg.flags = 9;
        msg.arg[1] = ai_Chars[ai_PlayerId].netId;
        msg.arg[2] = judge->netId;
        msg.arg[0] = culprit->netId;
        cm_SendLongMessage(&msg);
        cm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -3);
        txt_Format(note, TXT_MN_ANSCHWAERZEN_INTRO + 1, judge->id);
        sv_MessageBox((intptr_t)note, 0);
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancel) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_DenounceWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x5b5310, the pamphlet window "misc\perga_rolle" (ai_PamphletWindow's amount menu callback, with the picked
   character ch; nothing for none, an empty pick or the player). A running pamphlet of the player about ch
   (he_NoEvent35Pair) gives the text 0x190f, a haunting of the player by ch (he_NoEvent88Pair) 0x409f, more
   than 3 pamphlets of the player running 0x190e, a player without 1 money nothing. Else the window (text
   0x1910 about ch; the row of the player's talent 4) asks: its first button sends the pamphlet message 0x35
   (from and to the player, flags 2, the game time, ch's netId and a random text variant 0..0x1c), the second
   button or a right click close it. Returns 1 once the pamphlet went out, else 0 */

int ai_PamphletAmountCB(AICHAR *ch, int unused) {
  int sent;
  int count;
  int win;
  AIWINDOWROW row;
  AIMSG msg;
  char note[0x400];

  sent = 0;
  if (ch == 0)
    return 0;
  if (ch->id == 0xffff)
    return 0;
  if (ch->id == ai_PlayerId)
    return 0;
  if (he_NoEvent35Pair(&ai_Chars[ai_PlayerId], ch, &count) == 0) {
    txt_Format(note, TXT_MN_PAMPHLET_ERROR2, ch->id);
    sv_MessageBox((intptr_t)note, 0);
    return 0;
  }
  if (he_NoEvent88Pair(ch, &ai_Chars[ai_PlayerId]) == 0) {
    txt_Format(note, TXT_MN_HEIMSUCHUNG_FEEDBACK_OPFER, ch->id);
    sv_MessageBox((intptr_t)note, 0);
    return 0;
  }
  if (count > 3) {
    txt_Format(note, TXT_MN_PAMPHLET_ERROR1);
    sv_MessageBox((intptr_t)note, 0);
    return 0;
  }
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 1) == 0)
    return 0;
  win = d2_OpenForm(0, 0, "misc\\perga_rolle");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_PAMPHLET_MENU, ch->id, ch->id, 1, ch->id);
  memset(&row, 0xff, sizeof(row));
  row.win = win;
  row.pageA = 2;
  row.pageB = 3;
  row.pageC = 4;
  row.entry = 4;
  row.record = 3;
  ai_ShowWindowRow(&row);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_ClickId == D2CLICK_TEXT) {
        gm_BuildQuery(1, 5, gt_MARKTPLATZ);
        msg.type = HE_PAMPHLET;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = ai_Chars[ai_PlayerId].netId;
        msg.flags = 2;
        msg.pamphlet.when = ai_Time_rec;
        msg.pamphlet.variant = (unsigned char)util_Random(0x1d);
        msg.pamphlet.about = ch->netId;
        cm_SendLongMessage(&msg);
        sent = 1;
        sv_PopRequest = 1;
      } else if (d2_ClickId == 1) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_PamphletAmountCB, 0x677c7) != 0);
  d2_CloseView(win);
  return sent;
}
/* 0x5b5610, the pamphlet window of the rhetoric contact 0x5965f0: the pamphlet text 0x190d (the plate text
   0x190c) formatted into a buffer, then the amount menu 0x5c1130 with the config (mode 0x400, kind 6, the
   filter gypsyFilter, the rest cleared) and the callback 0x5b5310; the camera follows. bld == 0 returns */

void ai_PamphletWindow(AIBLD *bld) {
  AMOUNTCFG cfg;
  char text[0x40];

  if (bld == 0)
    return;
  memset(&cfg, 0, sizeof(cfg));
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  txt_Format(text, TXT_MN_PAMPHLET_INFOZEILE + 1);
  ai_AmountMenu(&cfg, text, 0, ai_PamphletAmountCB);
  sv_CameraFollow();
}
/* 0x5b5690, the notice board window "misc\pamphlet_brett" (the SCHWARZES_BRETT plate of the market,
   ai_MarketStandListener; text 0x1912): every half second (d3_Time + 500) it lists up to four running pamphlet
   events 0x35 whose stage is set and whose character exists, two forms each (text 0x1913 with the variant's word
   0x1916 + AIJOB.pamphletVariant and the character, and the tear-down button 0x1914), and hides the forms of the
   empty rows. A clicked button tears that pamphlet down for 2 money: the event's end is set to now
   (cm_SendExSetHE, waiting for its slot) and on success the 2 go off (gm_SendMoneyDelta); a right click closes
   the window. The camera follows */

void ai_NoticeBoardWindow(void) {
  int win;
  int n;
  int i;
  int slot;
  unsigned long refresh;
  AIJOB *ev;
  AICHAR *ch;
  int ctl[4] = {-1, -1, -1, -1};   /* the rows' tear-down buttons */
  int evIds[4] = {-1, -1, -1, -1}; /* the rows' pamphlet events */

  refresh = d3_Time;
  win = d2_OpenForm(0, 0, "misc\\pamphlet_brett");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  io_PrintText(TXT_MN_PAMPHLET_SCHWARZES_BRETT);
  d2_ClickId = -1;
  do {
    if (refresh <= d3_Time) {
      refresh = d3_Time + 500;
      for (i = 0; i < 4; i++) {
        ctl[i] = -1;
        evIds[i] = -1;
      }
      n = 1;
      i = 0;
      for (ev = he_FindEvent(1, 0, HE_PAMPHLET); ev != 0 && n < 5;
           ev = he_NextEvent()) {
        if (ev->stage > -1) {
          ch = gm_FindChar(ev->idbc);
          if (ch != 0) {
            d2_SetForm(win, n * 2 - 1);
            io_PrintText((intptr_t)"$C");
            io_PrintText(TXT_MN_PAMPHLET_SCHWARZES_BRETT_WINDOWINHALT,
                         TXT_MN_PAMPHLET_SCHWARZES_BRETT_VERUNGLIMPFUNG +
                             ev->pamphletVariant,
                         ch->id);
            d2_SetForm(win, n * 2);
            io_PrintText((intptr_t)"$C");
            ctl[i] = d2_GetWinObj(
                win, n * 2,
                io_PrintText(TXT_MN_PAMPHLET_SCHWARZES_BRETT_WINDOWINHALT + 1,
                             2));
            evIds[i] = ev->id;
            d2_EnableObject(d2_WinsTbl[d2_Views_jzo5[win].wins[n * 2 - 1]].parent, 1);
            n++;
            i++;
          }
        }
      }
      for (; n < 5; n++) {
        d2_SetForm(win, n * 2 - 1);
        io_PrintText((intptr_t)"$C");
        d2_EnableObject(d2_WinsTbl[d2_Views_jzo5[win].wins[n * 2 - 1]].parent, 0);
      }
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1 && d2_PointerObj != -1) {
      for (i = 0; i < 4; i++)
        if (ctl[i] == d2_PointerObj)
          break;
      if (i < 4) {
        ev = he_FindEvent(1, 1, evIds[i]);
        if (ev != 0 && sv_CheckMoney(&ai_Chars[ai_PlayerId], 2) != 0) {
          ev->end = ai_Time_rec;
          slot = cm_SendExSetHE(-1, ev);
          while (slot != -1 && cm_GetSlotState(slot) == 0)
            sv_RunFrame(0, 0x677c7);
          if (cm_GetSlotState(slot) == 1)
            gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -2);
          refresh = d3_Time;
        }
      }
    }
  } while (sv_RunFrame(ai_NoticeBoardWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x5b5a20, the bard's window "special\barde" (the TRIBUENE plate of the market, ai_MarketStandListener): without
   a bard event 0x6b at its stage 2 the text 0x1e26; else the song's hmt record (AIJOB.bardRec), the player's
   waiting event 0x11 for it is dropped (stage -1), a player who already bought a song (flags1c8 0x20000) gets
   the text 0x1e27, one too poor for it (hmt_GetPrice 0) 0x1e28. Else the offer 0x1e2a (the record's text + 1,
   the price) asks: the first button buys the song (hmt_ApplyRecord), then the window "special\barde2" shows the
   record's title and its poem (text + 2) with scroll buttons, and after a right click its effect (0x1e5c, then
   by the record's kind 0x1e5e with the skill, 0x1e5d with the profession or 0x1e5f). The two mp3 paths of the
   announcement and the poem are formatted but not played. The camera follows */

void ai_BardWindow(void) {
  int win;
  int win2;
  int text;
  int price;
  int bought;
  AIJOB *ev;
  AIJOB *wait;
  const G11REC *rec;
  char path[0x100];

  ev = he_FindEvent(1, 0, HE_BARDE);
  win = d2_OpenForm(0, 0, "special\\barde");
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  d2_SetForm(win, 1);
  if (ev == 0 || ev->stage != 2) {
    io_PrintText(TXT_GEDICHT_EVENT_UNMOEGLICH_KEIN_BARDE);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
    d2_CloseView(win);
    sv_CameraFollow();
    return;
  }
  rec = hmt_GetRecord(ev->bardRec);
  hmt_RecordTextId(ev->bardRec, ev->bardTextOff);
  wait = he_FindEvent(3, 0, HE_MESSAGEBOX, 3, ev->id, 2, ai_PlayerId);
  if (wait != 0)
    wait->stage = -1;
  if ((ai_Chars[ai_PlayerId].flags1c8 & 0x20000) != 0) {
    io_PrintText(TXT_GEDICHT_EVENT_UNMOEGLICH_SCHON_GEHOERT);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
    d2_CloseView(win);
    sv_CameraFollow();
    return;
  }
  price = hmt_GetPrice(&ai_Chars[ai_PlayerId]);
  if (price == 0) {
    io_PrintText(TXT_GEDICHT_EVENT_UNMOEGLICH_KEIN_GELD);
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
    } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
    d2_CloseView(win);
    sv_CameraFollow();
    return;
  }
  msx_SetFadeTime(1000);
  io_PrintText(TXT_GEDICHT_EVENT, rec->textId + 1, price);
  sprintf(path, "Gedichte_Announcement\\%s.mp3", rec->name);
  bought = 0;
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_ClickId == D2CLICK_TEXT) {
        hmt_ApplyRecord(&ai_Chars[ai_PlayerId], price, ev->bardRec);
        bought = 1;
        sv_PopRequest = 1;
      } else if (d2_ClickId == 1) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
  if (bought == 0) {
    d2_CloseView(win);
    sv_CameraFollow();
    return;
  }
  d2_CloseView(win);
  win2 = d2_OpenForm(0, 0, "special\\barde2");
  d2_SetForm(win2, 0);
  sv_FitForm(d2_LastWindow);
  d2_CentreViewWindows(win2);
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  d2_SetForm(win2, 1);
  io_PrintText(rec->textId);
  d2_SetForm(win2, 2);
  text = d2_LastWindow;
  d2_SetForm(win2, 3);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, text, 0x767);
  d2_WinsTbl[text].visible = 0x30;
  d2_SetForm(win2, 2);
  io_PrintText(rec->textId + 2);
  d2_ClickId = -1;
  sprintf(path, "gedichte\\%s.mp3", rec->name);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
  d2_SetForm(win2, 3);
  io_PrintText((intptr_t)"$C");
  d2_SetForm(win2, 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_GEDICHT_ENDE_HEAD);
  d2_SetForm(win2, 2);
  io_PrintText((intptr_t)"$C");
  d2_WinsTbl[d2_LastWindow].scrollY = 0;
  if (rec->kind == 0)
    io_PrintText(TXT_GEDICHT_ENDE_TALENTPLUS, rec->id + TXT_TALENTE);
  else if (rec->kind == 1)
    io_PrintText(TXT_GEDICHT_ENDE_GUNSTPLUS, rec->id + TXT_BERUFE_KLASSENNAME);
  else
    io_PrintText(TXT_GEDICHT_ENDE_FASELGEDICHT);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_BardWindow, 0x677c7) != 0);
  d2_CloseView(win2);
  sv_CameraFollow();
}

/* 0x5b5e80, the feast window of the residence's social room (the FESTGEBEN plate of ai_FeastContact, with the
   building and its feast table object). With no feast event 0x37 of the building running, the player plans one
   for tomorrow at 20 o'clock: the window "locations\wohnsitz\fest2" picks the menu (text 0x1772, the six rows
   0x1773 + i, sent as the table's field 0x2c), then, when the building has a stage (gm_Query kind 0x18), the
   musicians (0x1779, the rows 0x177a + i, the field 0x2d; else the field gets 5, none). The window
   "locations\wohnsitz\fest" then lists the guests (0x1769 with the time, 0x176a per guest: a click drops him)
   and the cost (ai_EvalFest, 0x176b: the button invites one more through the amount menu); its first button
   sends the feast message 0x37 and to every guest the invitation 0x36 (flags 9 for the kinds 6 / 7, else 1) and
   writes the guests' netIds into the table (-1 for the empty seats), the second or a right click cancel. A
   running feast (or a planned one) shows its summary in "fest2": the time (0x1780), the guests (0x1781), the
   menu (0x1782), the musicians (0x1783, with a stage) and the cost (0x1784). The camera follows */

void ai_FeastWindow(AIBLD *bld, AIOBJ *table) {
  int k;
  int n;
  int win;
  int done = 0;
  int essen;
  int musik;
  int hasStage;
  int invite;
  int ok;
  int cancel;
  AIJOB *ev;
  AICHAR *ch;
  AICHAR *pick;
  unsigned short *id;
  AITIME when;
  AICHAR *guests[4] = {0, 0, 0, 0};
  AIGRP g;
  int ctl[6]; /* the pick rows, then the guests' rows */
  int btns[2];
  AMOUNTCFG cfg;
  AIMSG msg;
  char okText[0x100];
  char cancelText[0x100];

  when = ai_Time_rec;
  essen = 6;
  memset(&cfg, 0, sizeof(cfg));
  cfg.kind = 6;
  musik = 5;
  cfg.mode = 0x400;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  gm_AddTime(&when, 0x18, 0, 0);
  when.hour = 0x14;
  when.min = 0;
  for (ev = he_FindEvent(1, 0, HE_FEST); ev != 0; ev = he_NextEvent())
    if (ev->from == bld->id)
      break;
  hasStage = gm_Query(bld->objList, 1, 0, ob_MUSIKZIMMER) != 0;
  if (ev == 0) {
    int refresh;

    {
      unsigned char i;
      unsigned char noMusik;

      win = d2_OpenForm(0, 0, "locations\\wohnsitz\\fest2");
      d2_SetForm(win, 0);
      sv_FitForm(d2_LastWindow);
      d2_CentreViewWindows(win);
      d2_SetPointerSprite(0, 0);
      d2_ClickId = -1;
      d2_SetForm(win, 1);
      io_PrintText((intptr_t)"$C");
      io_PrintText(TXT_MN_FEST_TITEL_ESSEN);
      for (i = 0; i < 5; i++)
        ctl[i] = d2_GetWinObj(
            win, 1,
            io_PrintText((intptr_t)"$L%ia[%s]$A", TXT_MN_FEST_ESSEN + i));
      ctl[i] = d2_GetWinObj(
          win, 1, io_PrintText((intptr_t)"$L%in[%s]", TXT_MN_FEST_ESSEN + i));
      d2_ClickId = -1;
      do {
        if (dm_L.rup != 0) {
          done = 0;
          sv_PopRequest = 1;
        }
        if (d2_ClickId != -1) {
          for (i = 0; i < 6; i++) {
            if (d2_PointerObj == ctl[i]) {
              cm_BeginFieldBlock(table, table->objId);
              cm_AddFieldDelta(1, 1, 0x2c, &i);
              cm_SendFieldDeltas();
              sv_PopRequest = 1;
              done = 1;
              essen = i;
              break;
            }
          }
        }
      } while (sv_RunFrame(ai_FeastWindow, 0x677c7) != 0);
      if (done == 0)
        goto close;
      if (hasStage != 0) {
        d2_SetForm(win, 1);
        io_PrintText((intptr_t)"$C");
        io_PrintText(TXT_MN_FEST_TITEL_MUSIK);
        for (i = 0; i < 5; i++)
          ctl[i] = d2_GetWinObj(
              win, 1,
              io_PrintText((intptr_t)"$L%ia[%s]$A", TXT_MN_FEST_MUSIKER + i));
        ctl[i] = d2_GetWinObj(
            win, 1,
            io_PrintText((intptr_t)"$L%in[%s]", TXT_MN_FEST_MUSIKER + i));
        d2_ClickId = -1;
        do {
          if (dm_L.rup != 0) {
            done = 0;
            sv_PopRequest = 1;
          }
          if (d2_ClickId != -1) {
            for (i = 0; i < 6; i++) {
              if (d2_PointerObj == ctl[i]) {
                cm_BeginFieldBlock(table, table->objId);
                cm_AddFieldDelta(1, 1, 0x2d, &i);
                cm_SendFieldDeltas();
                sv_PopRequest = 1;
                done = 1;
                musik = i;
                break;
              }
            }
          }
        } while (sv_RunFrame(ai_FeastWindow, 0x677c7) != 0);
      } else {
        noMusik = (unsigned char)musik;
        cm_BeginFieldBlock(table, table->objId);
        cm_AddFieldDelta(1, 1, 0x2d, &noMusik);
        cm_SendFieldDeltas();
      }
    }
    if (done == 0)
      goto close;
    d2_CloseView(win);
    invite = -1;
    refresh = 1;
    ok = -1;
    cancel = -1;
    win = d2_OpenForm(0, 0, "locations\\wohnsitz\\fest");
    d2_SetForm(win, 0);
    sv_FitForm(d2_LastWindow);
    d2_CentreViewWindows(win);
    d2_SetPointerSprite(0, 0);
    d2_ClickId = -1;
    do {
      if (refresh != 0) {
        refresh = 0;
        d2_SetForm(win, 1);
        io_PrintText((intptr_t)"$C");
        io_PrintText(TXT_MN_FEST_INTRO, &when);
        g.cost = 0;
        g.leader = &ai_Chars[ai_PlayerId];
        n = 0;
        g.n = 0;
        g.musik = musik;
        g.essen = essen;
        for (k = 0; k < 4; k++) {
          ch = guests[k];
          if (ch != 0) {
            ctl[k] = d2_GetWinObj(win, 1,
                                  io_PrintText(TXT_MN_FEST_INTRO + 1, ch->id));
            g.mem[g.n].ch = ch;
            g.n++;
            n++;
          } else {
            ctl[k] = -1;
          }
        }
        ai_EvalFest(&g, 0);
        d2_SetForm(win, 2);
        io_PrintText((intptr_t)"$C");
        invite =
            d2_GetWinObj(win, 2, io_PrintText(TXT_MN_FEST_INTRO + 2, g.cost));
        if (n == 4)
          d2_SetObjEnabled(invite, 0);
        d2_SetForm(win, 3);
        io_PrintText((intptr_t)"$C");
        txt_Format(okText, TXT_MN_FEST_INTRO + 3);
        txt_Format(cancelText, TXT_MN_FEST_INTRO + 4);
        sv_ButtonRow(d2_LastWindow, 0, btns, 2, okText, cancelText);
        ok = btns[0];
        cancel = btns[1];
        if (n == 0)
          d2_SetObjEnabled(ok, 0);
      }
      if (d2_ClickId != -1) {
        if (dm_L.rup != 0) {
          done = 0;
          sv_PopRequest = 1;
        }
        if (d2_PointerObj == invite) {
          memset(cfg.ids, 0xff, sizeof(cfg.ids));
          cfg.option14 |= 2;
          id = cfg.ids;
          for (k = 0; k < 4; k++)
            if (guests[k] != 0)
              *id++ = guests[k]->id;
          pick = ai_AmountMenu(&cfg, "$ZZum Fest einladen", 0, 0);
          if (pick != 0) {
            for (k = 0; k < 4; k++) {
              if (guests[k] == 0) {
                guests[k] = pick;
                refresh = 1;
                break;
              }
            }
          }
        } else if (d2_PointerObj == ok) {
          int none;

          none = -1;
          msg.type = HE_FEST;
          msg.arg[5] = 0;
          msg.flags = 2;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.fromId = bld->id;
          cm_SendLongMessage(&msg);
          n = 0;
          for (k = 0; k < 4; k++) {
            ch = guests[k];
            if (ch != 0) {
              cm_BeginFieldBlock(table, table->objId);
              cm_AddFieldDelta(4, 1, 0x1c + n * 4, &ch->netId);
              cm_SendFieldDeltas();
              msg.type = HE_FEST_MSG;
              msg.to = ch->netId;
              msg.arg[4] = 0;
              msg.fromId = bld->id;
              msg.inviteWhen = when;
              if (ch->kind == 6 || ch->kind == 7)
                msg.flags = 9;
              else
                msg.flags = 1;
              cm_SendLongMessage(&msg);
              n++;
            }
          }
          for (k = n; k < 4; k++) {
            cm_BeginFieldBlock(table, table->objId);
            cm_AddFieldDelta(4, 1, 0x1c + k * 4, &none);
            cm_SendFieldDeltas();
          }
          done = 1;
          sv_PopRequest = 1;
        } else if (d2_PointerObj == cancel) {
          done = 0;
          sv_PopRequest = 1;
        } else {
          for (k = 0; k < 4; k++) {
            if (d2_PointerObj == ctl[k]) {
              guests[k] = 0;
              refresh = 1;
            }
          }
        }
      }
    } while (sv_RunFrame(ai_FeastWindow, 0x677c7) != 0);
    if (done == 0)
      goto close;
    d2_CloseView(win);
  } else {
    when = ev->end;
    for (k = 0; k < 4; k++)
      guests[k] = gm_FindChar(table->festGuests[k]);
    essen = table->festEssen;
    musik = table->festMusik;
  }
  g.musik = musik;
  g.essen = essen;
  g.cost = 0;
  g.leader = &ai_Chars[ai_PlayerId];
  win = d2_OpenForm(0, 0, "locations\\wohnsitz\\fest2");
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_MN_FEST_FEEDBACK, &when);
  g.n = 0;
  for (k = 0; k < 4; k++) {
    if (guests[k] != 0) {
      g.mem[g.n].ch = guests[k];
      g.n++;
      io_PrintText(TXT_MN_FEST_FEEDBACK + 1, guests[k]->id);
    }
  }
  io_PrintText(TXT_MN_FEST_FEEDBACK + 2, essen + TXT_MN_FEST_ESSEN);
  if (hasStage != 0)
    io_PrintText(TXT_MN_FEST_FEEDBACK + 3, musik + TXT_MN_FEST_MUSIKER);
  ai_EvalFest(&g, 0);
  io_PrintText(TXT_MN_FEST_FEEDBACK + 4, g.cost);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_FeastWindow, 0x677c7) != 0);
close:
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x5b6950, the building sale window "Panel\Gebaeude_Verkaufen_pergament" (ai_BuildingWindow, with the player's
   building): the text 0x17c5 (the building, the currency name 0x9a8 + 2 * the city's money good) and a price
   slider from half to one and a half of the building's equipment value (gm_EquipmentValue at its level, in the
   player's currency). The first button puts the building up for sale: the message 0x1b (from -1, flags 2,
   arg[0] the building, arg[1] the price in the base currency, gm_PlayerFactor) and the note txt_Ptrs[TXT_MN_GEBAEUDE_VERKAUFEN + 1];
   the second button, a right click, the building gone or no longer enterable (flags5aw 0x400) close it */

void ai_SellBuildingWindow(AIBLD *bld) {
  int bldId;
  int win;
  int value;
  int slider;
  AIBLD *found;
  AIMSG msg;

  bldId = bld->id;
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
  d2_CentreViewWindows(win);
  value = gm_EquipmentValue(bld, bld->level);
  value = gm_ConvertMoney(value, ai_OwnPlayer);
  d2_SetForm(win, 2);
  slider = d2_GetWinObj(
      win, 2,
      io_PrintText(TXT_MN_GEBAEUDE_VERKAUFEN, bld,
                   ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood * 2 + TXT_OBJ_KEIN_OBJEKT_NAME));
  d2_SetObjValue(slider, (int)(value * 0.5), (int)(value * 1.5), value);
  d2_SetPointerSprite(0, 0);
  sv_RunFrame(0, 0x677c7);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      memset(&msg, 0, sizeof(msg));
      msg.type = HE_GEB_VERKAUFEN;
      msg.fromId = -1;
      msg.flags = 2;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.arg[0] = bld->id;
      msg.arg[1] = gm_PlayerFactor(d2_GetObjValue(slider), ai_OwnPlayer);
      cm_SendLongMessage(&msg);
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_VERKAUFEN + 1], 0);
      sv_PopRequest = 1;
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_SellBuildingWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b6b20, the renovation window "Panel\Gebaeude_Renovieren" (ai_BuildingWindow, ai_ManagedBuildingWindow): a
   building at its full level 100 gets the note txt_Ptrs[TXT_MN_GEBAEUDE_RENOVIEREN_NICHT_MOEGLICH]. Else a level point costs 0.5 % of the
   building's equipment value, at least 128; the text 0x17c8 offers a quarter, half or all of the missing points
   (the three buttons, their costs) and a fourth button closes. A pick sends the renovation message 0x1c (from
   -1, flags 1, arg[0] the building, arg[1] the points) in the group "renovieren" with the payment: from the
   building's class treasury when it is the player character's (sv_CheckStock), else from the player's own
   money (sv_CheckGoodAmount, counted in the player record's renovationSpent). A right click, the building gone
   or no longer enterable (flags5aw 0x400) close it */

void ai_RenovationWindow(AIBLD *bld) {
  int bldId;
  int missing;
  float perPoint;
  float total;
  int win;
  int text;
  int costAll;
  int costHalf;
  int costQuarter;
  int btnQuarter;
  int btnHalf;
  int btnAll;
  int btnClose;
  int cost;
  int points;
  AIBLD *found;
  AIOBJ *treasury;
  AIFIN *fin;
  AIMSG msg;

  bldId = bld->id;
  perPoint = (float)gm_EquipmentValue(bld, 100);
  missing = 100 - bld->level;
  if (missing <= 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_RENOVIEREN_NICHT_MOEGLICH],
                  4);
    return;
  }
  perPoint *= 0.005f;
  if (128.0f > perPoint)
    perPoint = 128.0f;
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Renovieren");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  total = missing * perPoint;
  costAll = (int)total;
  costHalf = (int)(total * 0.5);
  costQuarter = (int)(total * 0.25);
  text = io_PrintText(TXT_MN_GEBAEUDE_RENOVIEREN, bld, costQuarter, costHalf,
                      costAll);
  btnQuarter = d2_GetWinObj(win, 2, text);
  btnHalf = d2_GetWinObj(win, 2, text + 1);
  btnAll = d2_GetWinObj(win, 2, text + 2);
  btnClose = d2_GetWinObj(win, 2, text + 3);
  d2_SetPointerSprite(0, 0);
  sv_RunFrame(0, 0x677c7);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == btnQuarter || d2_PointerObj == btnHalf ||
          d2_PointerObj == btnAll) {
        cost = 0;
        points = 0;
        msg.type = HE_GEB_RENOVIEREN;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.arg[0] = bld->id;
        msg.fromId = -1;
        msg.flags = 1;
        if (d2_PointerObj == btnQuarter) {
          points = (int)(missing * 0.25);
          cost = costQuarter;
        } else if (d2_PointerObj == btnHalf) {
          points = (int)(missing * 0.5);
          cost = costHalf;
        } else if (d2_PointerObj == btnAll) {
          points = missing;
          cost = costAll;
        }
        if (bld->owner == ai_PlayerChar->id) {
          treasury = gm_ClassTreasury(bld);
          if (treasury == 0 || sv_CheckStock((short *)treasury, treasury->list,
                                             cost, ai_OwnPlayer) == 0)
            continue;
          msg.arg[1] = points;
          cm_BeginGroup("renovieren");
          cm_SendMoveGoods(-1, treasury->objId, ai_OwnPlayer, cost);
          cm_SendLongMessage(&msg);
          cm_EndGroup("renovieren");
          sv_PopRequest = 1;
        } else {
          if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], cost, ai_OwnPlayer) ==
              0)
            continue;
          fin = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);
          if (fin != 0)
            fin->renovationSpent += cost;
          msg.arg[1] = points;
          cm_BeginGroup("renovieren");
          cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer, cost);
          cm_SendLongMessage(&msg);
          cm_EndGroup("renovieren");
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnClose) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_RenovationWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b6eb0, the window of a building that is up for sale (ai_BuildingWindow): the sale window
   "Panel\Gebaeude_Verkaufen_pergament" shows the text 0x17cc (the building, the asking price of its sale event
   0x1b, AIJOB.salePrice); its first button withdraws the sale (the building's field 0x5a loses the flag 2,
   cm_SendSetField, and the event is freed), the second button, a right click, the building gone or no longer
   enterable (flags5aw 0x400) close it */

void ai_WithdrawSaleWindow(AIBLD *bld) {
  int bldId;
  int win;
  int withdraw;
  AIBLD *found;
  AIJOB *ev;

  bldId = bld->id;
  for (ev = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); ev != 0; ev = he_NextEvent())
    if (ev->bldId == bld->id)
      break;
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  withdraw = d2_GetWinObj(win, 2,
                          io_PrintText(TXT_MN_GEBAEUDE_VERKAUFEN_ZURUECKZIEHEN,
                                       bld, ev->salePrice));
  d2_SetPointerSprite(0, 0);
  sv_RunFrame(0, 0x677c7);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      if (d2_PointerObj == withdraw) {
        cm_SendSetField(bld->id, 0x5a, 2, 0, 2);
        he_FreeEvent(ev);
        sv_PopRequest = 1;
      }
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_WithdrawSaleWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b6fe0, the room upgrade window of a building (ai_BuildingWindow, ai_ManagedBuildingWindow):
   "Panel\Gebaeude_Raum_Erweitern" lists the upgrade goods its type can hold (AIBTYPE.objs of ai_Goods type 2 or 6,
   not 0xfd) with their price (text 0x17d3: the goods price times 0.5 + difficulty / 4); a click on one buys it
   (message 0x1f "room_upgrade", the price moved from the player) while the built and running upgrades stay below
   AIBTYPE.extensions (else the message box 0x17d0); a running upgrade event 0x1f fills its picture by its progress
   (text 0x17d1), a built one is marked (text 0x17d2); text 0x17cf shows the upgrades left */

void ai_RoomUpgradeWindow(AIBLD *bld) {
  struct {
    int good; /* the upgrade good */
    int pic;  /* its picture (the button) */
    int text; /* its price / state text */
  } rows[32];
  int nRows;
  int built;
  int running;
  int bldId;
  AIBTYPE *type;
  int win;
  int i;
  int k;
  int good;
  AIGOOD *g;
  int price;
  int down;
  int up;
  int bar;
  AIOBJ *obj;
  AIJOB *ev;
  float total;
  AIBLD *found;

  nRows = 0;
  built = 0;
  running = 0;
  bldId = bld->id;
  for (i = 0; i < 32; i++) {
    rows[i].pic = -1;
    rows[i].text = -1;
    rows[i].good = 0;
  }
  for (ev = he_FindEvent(2, 0, HE_GEB_RAUM_UPGRADEN, 3, bldId); ev != 0; ev = he_NextEvent())
    running++;
  type = &ai_BTypesPtr[bld->type];
  for (i = 0; i < 0x40; i++) {
    if (nRows >= 32)
      break;
    if (type->objs[i] != 0xffff) {
      good = type->objs[i] & 0x7fff;
      g = &ai_Goods[good];
      if ((g->type == 2 || g->type == 6) && good != 0xfd) {
        rows[nRows].good = good;
        nRows++;
      }
    }
  }
  for (obj = gm_Query(bld->objList, 1, 5); obj != 0; obj = gm_QueryNext()) {
    g = &ai_Goods[obj->type];
    if ((g->type == 2 || g->type == 6) && obj->type != ob_AUSSEN_RAUM)
      built++;
  }
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Raum_Erweitern");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_GEBAEUDE_RAEUME_ERWEITERN);
  d2_SetForm(win, 0);
  if (nRows > 4) {
    sv_CreateScrollButtons(d2_LastWindowPtr->w - 0x20,
                           d2_LastWindowPtr->h - 0x4c, d2_LastWindow,
                           d2_GetViewWin(win, 2), 0x3c, &down, &up, &bar);
    d2_Objs_ptr[bar].font = 0x56;
  }
  d2_SetForm(win, 2);
  for (i = 0; i < nRows; i++) {
    char text[0x100];
    float factor;

    factor = ai_Difficulty * 0.25 + 0.5;
    price = (int)(gm_ItemPrice(rows[i].good, 100) * factor);
    rows[i].pic =
        d2_WinOpenPic(0x10, i * 0x3c, rows[i].good + 0xdf, d2_LastWindow);
    d2_Objs_ptr[rows[i].pic].interactive = 1;
    d2_Objs_ptr[rows[i].pic].style = 3;
    d2_Objs_ptr[rows[i].pic].icon = 0x520;
    d2_Objs_ptr[rows[i].pic].iconx = -2;
    d2_Objs_ptr[rows[i].pic].icony = -2;
    txt_Format(text, TXT_MN_GEBAEUDE_RAEUME_ERWEITERN + 5,
               txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * rows[i].good], price);
    rows[i].text = d2_CreateWinText(0x60, i * 0x3c + 10, text, d2_LastWindow);
  }
  d2_SetPointerSprite(0, 0);
  d2_ClearInput();
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0 || d2_ClickId == 1)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      for (i = 0; i < nRows; i++) {
        if (d2_PointerObj == rows[i].pic) {
          AIMSG msg;
          float factor;

          factor = ai_Difficulty * 0.25 + 0.5;
          price = (int)(gm_ItemPrice(rows[i].good, 100) * factor);
          if (running + built >= type->extensions) {
            sv_MessageBox(
                (intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_RAEUME_ERWEITERN + 2], 0);
          } else if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price,
                                        ai_OwnPlayer) != 0) {
            memset(&msg, 0, sizeof(msg));
            msg.type = HE_GEB_RAUM_UPGRADEN;
            msg.flags = 1;
            msg.to = ai_Chars[ai_PlayerId].netId;
            msg.fromId = bld->id;
            msg.time = ai_Time_rec;
            msg.roomUpgrade.bld = bld->id;
            msg.roomUpgrade.good = (unsigned short)rows[i].good;
            cm_BeginGroup("room_upgrade");
            cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                             price);
            cm_SendLongMessage(&msg);
            cm_EndGroup("room_upgrade");
          }
          break;
        }
      }
    }
    running = 0;
    for (ev = he_FindEvent(2, 0, HE_GEB_RAUM_UPGRADEN, 3, bld->id); ev != 0;
         ev = he_NextEvent()) {
      for (k = 0; k < nRows; k++) {
        d2_Objs_ptr[rows[k].pic].fillFraction = 0;
        if (ev->upgradeGood == rows[k].good) {
          d2_Objs_ptr[rows[k].pic].interactive = 0;
          d2_SetObjText(rows[k].text,
                        txt_Ptrs[TXT_MN_GEBAEUDE_RAEUME_ERWEITERN + 3]);
          total = (float)gm_MinutesBetween(&ev->start, &ev->end);
          d2_Objs_ptr[rows[k].pic].fillFraction =
              (float)gm_MinutesBetween(&ev->start, &ai_Time_rec) / total;
          break;
        }
      }
      running++;
    }
    built = 0;
    for (k = 0; k < nRows; k++) {
      if (gm_Query(bld->objList, 1, 0, rows[k].good) != 0) {
        d2_Objs_ptr[rows[k].pic].interactive = 0;
        d2_SetObjText(rows[k].text,
                      txt_Ptrs[TXT_MN_GEBAEUDE_RAEUME_ERWEITERN + 4]);
        built++;
      }
    }
    d2_SetForm(win, 3);
    io_PrintText(TXT_MN_GEBAEUDE_RAEUME_ERWEITERN + 1, bld,
                 type->extensions - running - built, TXT_MN_GEBAEUDE_RAEUME_ERWEITERN_RAUM);
  } while (sv_RunFrame(ai_RoomUpgradeWindow, 0x657c7) != 0);
  d2_CloseView(win);
}
/* 0x5b7690, the upgrade of a building to the next type of its line (ai_BuildingWindow, ai_ManagedBuildingWindow):
   refused at the line's highest level (text 0x17d7), without the right to the next type (gm_MayTakeJob: text 0x17d6
   for the classes 1 / 4 / 8, else 0x17d9; gm_AllowAll skips the check) or when the building site does not fit the
   next type's name (text 0x17d8); else asks (text 0x17d5) for the price, 0.3 of the next type's value, and sends the
   message 0x1e "building_upgrade": paid by the player (then text 0x17da), of the classes 3 / 5 from the treasury */

void ai_UpgradeBuilding(AIBLD *bld) {
  char text[0x200];
  AIBUILDSITE site;
  AIBTYPE *type;
  AIOBJ *treasury;
  AIBLD *found;
  AIBLD *first;
  int bldId;
  int cls;
  int price;

  type = &ai_BTypesPtr[bld->type];
  bldId = bld->id;
  if (type->level >= type->maxLevel) {
    txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 2);
    sv_MessageBox((intptr_t)text, 0);
    return;
  }
  cls = gm_BuildingClass(bld->type);
  if (gm_AllowAll == 0) {
    if (cls != 1 && cls != 4 && cls != 8) {
      if (gm_MayTakeJob(bld->type + 1, ai_PlayerId) != 1) {
        txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 4);
        sv_MessageBox((intptr_t)text, 0);
        return;
      }
    } else if (gm_MayTakeJob(bld->type + 1, ai_PlayerId) != 1) {
      txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 1);
      sv_MessageBox((intptr_t)text, 0);
      return;
    }
  }
  {
    char name[0xf8];

    lc_GetGebaeudeBauplatz(&site, bld);
    if (site.object != 0) {
      ai_BuildingName(bld->type + 1, name);
      if (strstr(name, site.object->name) == 0) {
        txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 3,
                   bld->type * 0xe + (TXT_GEB_KEIN_GEBAEUDE_NAME + 14));
        sv_MessageBox((intptr_t)text, 0);
        return;
      }
    } else {
      ai_BuildingName(bld->type + 1, name);
      if (strcmpi(name, site.name) != 0) {
        txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 3,
                   bld->type * 0xe + (TXT_GEB_KEIN_GEBAEUDE_NAME + 14));
        sv_MessageBox((intptr_t)text, 0);
        return;
      }
    }
  }
  price = (int)(gm_BuildingKindValue(bld->type + 1) * 0.3);
  txt_Format(text, TXT_MN_GEBAEUDE_GEB_UPGRADEN, price, bld,
             bld->type * 0xe + (TXT_GEB_KEIN_GEBAEUDE_NAME + 14));
  if (cls != 3 && cls != 5) {
    AIMSG msg;
    char done[0x400];

    if (sv_MessageBox((intptr_t)text, 0x11) == 0)
      return;
    if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) == 0)
      return;
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      return;
    memset(&msg, 0, sizeof(msg));
    msg.type = HE_GEB_UPGRADEN;
    msg.flags = 1;
    msg.to = ai_Chars[ai_PlayerId].netId;
    msg.fromId = bld->id;
    msg.time = ai_Time_rec;
    msg.arg[0] = bld->id;
    cm_BeginGroup("building_upgrade");
    cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer, price);
    cm_SendLongMessage(&msg);
    cm_EndGroup("building_upgrade");
    txt_Format(done, TXT_MN_GEBAEUDE_GEB_UPGRADEN + 5, bld->type * 0xe + (TXT_GEB_KEIN_GEBAEUDE_NAME + 14));
    sv_MessageBox((intptr_t)done, 4);
    return;
  }
  /* @original the stock check and the message stand in both treasury arms: VC6 cross-jumps the first copy
     into the second (the class-3 arm's test eax,eax / jmp into the other arm's je), and the first copy's
     temporaries are what turns the scratch registers on to eax for the second arm's lea (one copy behind
     the if / else: lea ecx, 49 ins) */
  if (cls == 3) {
    first = gm_FirstBuilding(1);
    treasury = gm_Query(first->objList, 2, 6, 0, ob_STADTKASSE);
    if (sv_MessageBox((intptr_t)text, 0x11) == 0)
      return;
    if (sv_CheckStock((short *)treasury, treasury->list, price, ai_OwnPlayer) !=
        0) {
      AIMSG msg;

      memset(&msg, 0, sizeof(msg));
      msg.type = HE_GEB_UPGRADEN;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.fromId = bld->id;
      msg.flags = 1;
      msg.time = ai_Time_rec;
      msg.arg[0] = bld->id;
      cm_BeginGroup("building_upgrade");
      cm_SendMoveGoods(-1, treasury->objId, ai_OwnPlayer, price);
      cm_SendLongMessage(&msg);
      cm_EndGroup("building_upgrade");
    }
  } else {
    treasury = gm_ClassTreasury(bld);
    if (sv_MessageBox((intptr_t)text, 0x11) == 0 || treasury == 0)
      return;
    if (sv_CheckStock((short *)treasury, treasury->list, price, ai_OwnPlayer) !=
        0) {
      AIMSG msg;

      memset(&msg, 0, sizeof(msg));
      msg.type = HE_GEB_UPGRADEN;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.fromId = bld->id;
      msg.flags = 1;
      msg.time = ai_Time_rec;
      msg.arg[0] = bld->id;
      cm_BeginGroup("building_upgrade");
      cm_SendMoveGoods(-1, treasury->objId, ai_OwnPlayer, price);
      cm_SendLongMessage(&msg);
      cm_EndGroup("building_upgrade");
    }
  }
}
/* 0x5b7b80, the offer to buy a building from its master (ai_BuildingWindow, another's building): refused with the
   note txt_Ptrs[TXT_MN_GEBAEUDE_KAUFANGEBOT + 1] when the player may not hold the kind (gm_MayTakeJob); else "Panel\Gebaeude_Verkaufen_pergament"
   shows the text 0x17de (the master, the building, the player's currency) and a price slider from half to ten
   times the building's equipment value. The first button, when the player's money covers the price, sends the
   offer message 0x21 to the master's player (from -1, flags 9, arg[0] the building, arg[1] the price in the base
   currency, arg[2] the buyer) and marks the building (field 0x5a, flag 0x200); it, the second button, a right
   click, the building gone or no longer enterable (flags5aw 0x400) close it */

void ai_BuyBuildingOfferWindow(AIBLD *bld) {
  int bldId;
  int value;
  AIMSG msg;
  int win;
  int slider;
  AIBLD *found;
  int text;

  bldId = bld->id;
  if (gm_MayTakeJob(bld->type, ai_PlayerId) != 1) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_KAUFANGEBOT + 1], 0);
    return;
  }
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Verkaufen_pergament");
  d2_CentreViewWindows(win);
  value = gm_EquipmentValue(bld, bld->level);
  value = gm_ConvertMoney(value, ai_OwnPlayer);
  d2_SetForm(win, 2);
  text = io_PrintText(TXT_MN_GEBAEUDE_KAUFANGEBOT, bld->masterId, bld,
                      ai_OwnPlayer);
  slider = d2_GetWinObj(win, 2, text);
  d2_SetObjValue(slider, (int)(value * 0.5), (int)(value * 10.0), value);
  d2_SetPointerSprite(0, 0);
  sv_RunFrame(0, 0x677c7);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      if (sv_CheckGoodAmount(
              &ai_Chars[ai_PlayerId],
              gm_PlayerFactor(d2_GetObjValue(slider), ai_OwnPlayer),
              ai_OwnPlayer) != 0) {
        msg.type = HE_GEB_KAUFANGEBOT;
        msg.fromId = -1;
        msg.flags = 9;
        msg.to = ai_Chars[bld->masterId].netId;
        msg.arg[0] = bld->id;
        msg.arg[1] = gm_PlayerFactor(d2_GetObjValue(slider), ai_OwnPlayer);
        msg.arg[2] = ai_Chars[ai_PlayerId].netId;
        cm_SendLongMessage(&msg);
        cm_SendSetField(bld->id, 0x5a, 2, 0x200, 0);
      }
      sv_PopRequest = 1;
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_BuyBuildingOfferWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b7dd0, the effects window of a building's techniques "techtree\auswirkungen" (ai_TechTreeWindow,
   ai_BuildingWindow): the text 0x17e0 (the building), a close button (text 0x17e1) and per skill 1 .. 36 the
   building kind can reach (gm_BuildingKindSkill) a caption (txt_Ptrs[TXT_OBJ_AUSWIRKUNGEN_NULL_NAME + 2 * skill]) and a slider up to that
   level (6 for skill 3, 4 for skill 0x24) showing the building's levels (gm_BuildingSkill 1 / 0); the rows share the
   window's height. A click on a caption shows the skill's text pair 0xf98 / 0xf99 + 2 * skill in a message box */

void ai_TechEffectsWindow(AIBLD *bld) {
  int n;
  int step;
  int win;
  int bldId;
  int top;
  int close;
  int order[37] = {1,   2,   0xb, 0xc, 9,    5,    6, 3, 4,
                   0xa, 0xd, 0xe, 0xf, 0x10, 0x11, 7, 8, 0};
  int sliders[37];
  int pics[37];
  char text[0x400];
  int i;
  int skill;
  int max;
  int pic;
  int lo;
  int hi;
  AIBLD *found;

  bldId = bld->id;
  for (i = 0; i < 0x24; i++)
    order[i] = i + 1;
  memset(sliders, 0xff, sizeof(sliders));
  order[0x24] = 0;
  win = d2_OpenForm(0, 0, "techtree\\auswirkungen");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_GEBAEUDE_AUSWIRKUNGEN, bld);
  d2_SetForm(win, 3);
  close = d2_GetWinObj(win, 3, io_PrintText(TXT_MN_GEBAEUDE_AUSWIRKUNGEN + 1));
  d2_SetForm(win, 2);
  n = 0;
  for (i = 0; order[i] != 0; i++)
    if (gm_BuildingKindSkill(bld->type, order[i]) != 0)
      n++;
  step = (int)(10.0f / n * 24.0f);
  top = (d2_LastWindowPtr->h - step * n) / 2 + 0xe;
  n = 0;

  for (i = 0; order[i] != 0; i++) {
    skill = order[i];
    if (gm_BuildingKindSkill(bld->type, skill) != 0) {
      pic = d2_WinOpenPic(0, n * step + top, D2PIC_BLANK, d2_LastWindow);
      pics[i] = pic;
      d2_Objs_ptr[pic].style = 3;
      d2_Objs_ptr[pic].font = 0x55;
      txt_Format(text, (intptr_t)"%s:",
                 txt_Ptrs[TXT_OBJ_AUSWIRKUNGEN_NULL_NAME + skill * 2]);
      d2_SetCaption(pic, text);
      d2_Objs_ptr[pic].interactive = 1;
      if (skill == 3)
        max = 6;
      else if (skill == 0x24)
        max = 4;
      else
        max = gm_BuildingKindSkill(bld->type, skill);
      sliders[i] = d2_WinOpenSlider(0x140, n * step + top, 0x82, 0, max, 0x6f,
                                    0x56, d2_LastWindow);
      d2_SetObjValue(sliders[i], 0, max, 0, 0);
      n++;

    } else {
      pics[i] = -1;
    }
  }
  d2_ClickId = -1;
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0 || (d2_ClickId != -1 && d2_PointerObj == close))
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      for (i = 0; order[i] != 0; i++) {
        skill = order[i];
        if (pics[i] != -1 && d2_PointerObj == pics[i]) {
          txt_Format(text, (intptr_t)"$Z$[%s$]$N%s",
                     skill * 2 + TXT_OBJ_AUSWIRKUNGEN_NULL_NAME,
                     skill * 2 + TXT_OBJ_AUSWIRKUNGEN_NULL_HILFE);
          d2_EnableViewObjects(win, 0);
          sv_MessageBox((intptr_t)text, 0x10);
          d2_EnableViewObjects(win, 1);
        }
      }
    }
    for (i = 0; order[i] != 0; i++) {
      skill = order[i];
      if (gm_BuildingKindSkill(bld->type, skill) != 0 && sliders[i] != -1) {
        if (skill == 3)
          max = 6;
        else if (skill == 0x24)
          max = 4;
        else
          max = gm_BuildingKindSkill(bld->type, skill);
        gm_BuildingSkill(bld, skill,
                         0); /* its value unused (the original calls it too) */
        lo = gm_BuildingSkill(bld, skill, 0);
        hi = gm_BuildingSkill(bld, skill, 1);
        d2_SetObjValue(sliders[i], 0, max, hi, lo);
      }
    }
  } while (sv_RunFrame(ai_TechEffectsWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b82a0, the fire fighting window of a burning building "Panel\Gebaeude_Brand_loeschen" (ai_BuildingWindow):
   the text 0x17e4 (the building) and three offers (text 0x17e5: 1, 2 or 4 money for a chance of 0.2, 0.5 or 0.8).
   A pick the player's money covers is paid (gm_SendMoneyDelta); on success the building's burning event 0x4f is
   handed to cm_SendExSetHE (its exSlot) with the note txt_Ptrs[TXT_MN_GEBAEUDE_EVENT_BRAND] and the window closes, else the note
   txt_Ptrs[TXT_MN_GEBAEUDE_EVENT_BRAND + 1]. The second button, a right click, the building gone or no longer enterable close it */

void ai_FireFightingWindow(AIBLD *bld) {
  int bldId;
  int win;
  int text;
  int low;
  int mid;
  int high;
  int cost;
  float chance;
  AIBLD *found;
  AIJOB *ev;

  bldId = bld->id;
  win = d2_OpenForm(0, 0, "Panel\\Gebaeude_Brand_loeschen");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_GEBAEUDE_BRAND_LOESCHEN, bld);
  d2_SetForm(win, 2);
  text = io_PrintText(TXT_MN_GEBAEUDE_BRAND_LOESCHEN + 1, 1, 2, 4);
  low = d2_GetWinObj(win, 2, text);
  mid = d2_GetWinObj(win, 2, text + 1);
  high = d2_GetWinObj(win, 2, text + 2);
  d2_SetPointerSprite(0, 0);
  sv_RunFrame(0, 0x677c7);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      cost = 1;
      if (d2_PointerObj == low) {
        chance = 0.2f;
      } else if (d2_PointerObj == mid) {
        chance = 0.5f;
        cost = 2;
      } else if (d2_PointerObj == high) {
        chance = 0.8f;
        cost = 4;
      } else {
        continue;
      }
      if (sv_CheckMoney(&ai_Chars[ai_PlayerId], cost) == 0)
        continue;
      gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -cost);
      d2_SetViewEnabled(win, 0);
      if (util_RandomF() < chance) {
        for (ev = he_FindEvent(1, 0, HE_EVT_BRAND); ev != 0; ev = he_NextEvent())
          if (ev->bldId == bld->id)
            break;
        if (ev != 0) {
          ev->exSlot = cm_SendExSetHE(-1, ev);
          sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_EVENT_BRAND], 4);
        }
        sv_PopRequest = 1;
      } else
        sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_EVENT_BRAND + 1], 4);
      d2_SetViewEnabled(win, 1);
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_FireFightingWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5b84f0, the options window of a building "Panel\gebaeude_optionen_pergament" (sv_UpdatePanel: the panel's
   building when no room of it is shown). Run by ai_RunAllows (0x100 for the player's own building, 0x4000 else);
   rebuilt whenever the building's flags 0x5a or its burning event change. Another's building shows its state
   (text 0x17a0 / 0x17fb: the master, the condition texts 0x17b1 / 0x17bb by the level, the equipment value), a
   home its residents (0x17a2) and, but for the classes 3 / 5 and homes, the buy button of a running sale (0x17aa:
   gm_SellBuilding) or the buy offer (0x17ad: ai_BuyBuildingOfferWindow, off while an offer runs, flag 0x200).
   The player's own building (master or owner) shows its state (0x179e / 0x17f9), the master's name input (0x17a1 /
   0x17fc, sent as the field 5 at the end), the sale (0x17a4: ai_SellBuildingWindow) or its withdrawal (0x17a7)
   or of the class 2 the buy-out (0x17af: half of buyOutBase + buyOutExtra to the owner, then the ownership), the renovation
   (0x17a5), the message 0x20 (0x17a6, confirmed by 0x17c7; a reasoned guess: the demolition), the technique tree
   (0x17ac), the room upgrades (0x17a8, when the type takes more than one), the upgrade (0x17ab, off with flag
   0x40), the fire fighting of a burning building (0x17b0) and for its owner the boss of a workshop (0x17a9:
   cm_SendBoss); gm_AllowAll adds the take-over (0x1ba7). Flag 4 disables the technique, renovation, 0x20 and sale
   buttons; ai_GameFlags 0x80 blocks the sub windows */

void ai_BuildingWindow(AIBLD *bld) {
  int level;
  AIJOB *saleEv;
  int upgradeBtn;
  int sellBtn;
  int offerBtn;
  int cls;
  int roomBtn;
  AIBTYPE *type;
  int demolishBtn;
  int techBtn;
  int nameInput;
  int renovateBtn;
  int value;
  int withdrawBtn;
  int buyOutBtn;
  int bossBtn;
  AIJOB *fireEv;
  int buyBtn;
  int fireBtn;
  int takeOverBtn;
  int lastFlags;
  int bldId;
  int effectsBtn;
  AIMSG msg;
  char name[0x80];
  char text[0x200];
  char buyText[0x200];
  char buyOutText[0x400];
  int win;
  int redraw;
  int cond;
  int price;
  AIBLD *found;
  AIJOB *ev;

  lastFlags = -1;
  techBtn = -1;
  renovateBtn = -1;
  sellBtn = -1;
  demolishBtn = -1;
  buyBtn = -1;
  withdrawBtn = -1;
  offerBtn = -1;
  bossBtn = -1;
  roomBtn = -1;
  upgradeBtn = -1;
  nameInput = -1;
  takeOverBtn = -1;
  buyOutBtn = -1;
  fireBtn = -1;
  effectsBtn = -1;
  redraw = 1;
  type = &ai_BTypesPtr[bld->type];
  saleEv = 0;
  fireEv = 0;
  bldId = bld->id;
  if ((bld->flags5aw & 0x400) != 0)
    return;
  if (bld->masterId == ai_PlayerId) {
    if (ai_RunAllows(0x100) == 0)
      return;
    /* @original the master is tested again inside the arm (0x5b85a2), so the two ai_RunAllows calls stay apart */
    if (bld->masterId == ai_PlayerId)
      ai_CampaignStep(0x10, bld, 0, 0);
  } else if (ai_RunAllows(0x4000) == 0) {
    return;
  }
  cls = gm_BuildingClass(bld->type);
  win = d2_OpenForm(0, 0, "Panel\\gebaeude_optionen_pergament");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  value = gm_EquipmentValue(bld, bld->level);
  gm_MayTakeJob(bld->type, ai_PlayerId);
  if ((bld->flags5a & 2) != 0 && bld->masterId != ai_PlayerId) {
    for (saleEv = he_FindEvent(1, 0, HE_GEB_VERKAUFEN); saleEv != 0;
         saleEv = he_NextEvent())
      if (saleEv->bldId == bld->id)
        break;
  }
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (bld->flags5aw != lastFlags)
      redraw = 1;
    if (bld->owner == ai_PlayerId) {
      for (ev = he_FindEvent(1, 0, HE_EVT_BRAND); ev != 0; ev = he_NextEvent())
        if (ev->bldId == bld->id)
          break;
      if (ev != fireEv) {
        redraw = 1;
        fireEv = ev;
      }
    }
    lastFlags = bld->flags5aw;
    if (redraw != 0) {
      techBtn = -1;
      renovateBtn = -1;
      sellBtn = -1;
      demolishBtn = -1;
      buyBtn = -1;
      withdrawBtn = -1;
      offerBtn = -1;
      bossBtn = -1;
      roomBtn = -1;
      upgradeBtn = -1;
      nameInput = -1;
      buyOutBtn = -1;
      fireBtn = -1;
      d2_SetForm(win, 1);
      level = gm_BuildingLevel(bld);
      if (bld->owner != ai_PlayerId && bld->masterId != ai_PlayerId) {
        cond = (int)(9.0f - level * 0.1f + 0.5);
        if (type->kind == gt_STATUE)
          io_PrintText(TXT_MN_STATUEN_MENUE + 2, bld->masterId, bld,
                       cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT, value);
        else
          io_PrintText(TXT_MN_GEBAEUDE_MENUE + 2, bld->masterId, bld,
                       cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT, value);
        if (type->kind == gt_PERSONALWOHNUNG)
          io_PrintText(TXT_MN_GEBAEUDE_MENUE_ARBEITERUNTERKUNFT,
                       bld->residents);
        if (cls != 3 && cls != 5 && type->kind != gt_PERSONALWOHNUNG) {
          if (saleEv != 0)
            buyBtn = d2_GetWinObj(win, 1,
                                  io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_KAUFEN));
          else if (cls != 2 || type->kind == gt_RAEUBERLAGER)
            offerBtn = d2_GetWinObj(
                win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_KAUFANGEBOT));
          if ((bld->flags5aw & 0x200) != 0)
            d2_SetObjEnabled(offerBtn, 0);
        }
      }
      if (bld->masterId == ai_PlayerId || bld->owner == ai_PlayerId) {
        cond = (int)(9.0f - level * 0.1f + 0.5);
        if (type->kind == gt_STATUE)
          io_PrintText(TXT_MN_STATUEN_MENUE, bld, cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT,
                       value);
        else
          io_PrintText(TXT_MN_GEBAEUDE_MENUE, bld, cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT,
                       value);
        if (bld->masterId == ai_PlayerId) {
          if (type->kind == gt_STATUE)
            nameInput = d2_GetWinObj(
                win, 1, io_PrintText(TXT_MN_STATUEN_MENUE + 3, bld->name));
          else
            nameInput = d2_GetWinObj(
                win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE + 3, bld->name));
          d2_SetObjMax(nameInput, 0x10);
        }
        if (type->kind == gt_PERSONALWOHNUNG)
          io_PrintText(TXT_MN_GEBAEUDE_MENUE_ARBEITERUNTERKUNFT,
                       bld->residents);
        if (cls != 2) {
          if ((bld->flags5a & 2) == 0)
            sellBtn = d2_GetWinObj(
                win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_VERKAUFEN));
          else
            withdrawBtn = d2_GetWinObj(
                win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_VERKAUFEN_CANCEL));
        } else {
          buyOutBtn = d2_GetWinObj(
              win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_ZUR_PACHT));
        }
        renovateBtn = d2_GetWinObj(
            win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_RENOVIEREN));
        if ((bld->flags5a & 0x18) == 0 && cls != 2 && type->kind != gt_RAEUBERLAGER)
          demolishBtn = d2_GetWinObj(
              win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_ABREISSEN));
        if (type->kind != gt_BRUNNEN && type->kind != gt_STATUE)
          techBtn = d2_GetWinObj(
              win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_ERWEITERN));
        if (type->extensions > 1)
          roomBtn = d2_GetWinObj(win, 1,
                                 io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_RAEUME));
        else
          roomBtn = -1;
        if (cls != 2)
          upgradeBtn = d2_GetWinObj(
              win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_UPGRADEN));
        if (fireEv != 0)
          fireBtn = d2_GetWinObj(
              win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_BRAND_LOESCHEN));
        if (bld->owner == ai_PlayerId) {
          d2_SetForm(win, 1);
          if (type->kind == gt_WOHNUNG && ai_Chars[ai_PlayerId].bld2 != bld)
            bossBtn = d2_GetWinObj(
                win, 1,
                io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_WOHNSITZ_FESTLEGEN));
        }
      }
      if (gm_AllowAll != 0)
        takeOverBtn = d2_GetWinObj(win, 1, io_PrintText(TXT_NEV_GOD_MODE));
      redraw = 0;
    }
    if ((bld->flags5a & 4) != 0) {
      d2_SetObjEnabled(techBtn, 0);
      d2_SetObjEnabled(renovateBtn, 0);
      d2_SetObjEnabled(demolishBtn, 0);
      d2_SetObjEnabled(sellBtn, 0);
    }
    if (upgradeBtn != -1) {
      if ((bld->flags5a & 0x40) != 0)
        d2_SetObjEnabled(upgradeBtn, 0);
      else
        d2_SetObjEnabled(upgradeBtn, 1);
    }
    if (dm_L.rup != 0 && d2_FocusedInput == 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == techBtn) {
      d2_SetViewEnabled(win, 0);
      ai_TechTreeWindow(bld, ob_AUSSEN_RAUM);
      d2_SetViewEnabled(win, 1);
      continue;
    }
    if (d2_PointerObj == sellBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_SellBuildingWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == renovateBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_RenovationWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == offerBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_BuyBuildingOfferWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == withdrawBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_WithdrawSaleWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == roomBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_RoomUpgradeWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == bossBtn) {
      d2_SetViewEnabled(win, 0);
      cm_SendBoss(ai_Chars[ai_PlayerId].netId, bld->id);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
      continue;
    } else if (d2_PointerObj == upgradeBtn && (ai_GameFlags & 0x80) == 0) {
      d2_SetViewEnabled(win, 0);
      ai_UpgradeBuilding(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == demolishBtn && (ai_GameFlags & 0x80) == 0) {
      txt_Format(text, TXT_MN_GEBAEUDE_ABREISSEN, bld);
      d2_SetViewEnabled(win, 0);
      if (sv_MessageBox((intptr_t)text, 1) != 0) {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_GEB_ABREISSEN;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.arg[0] = bld->id;
        cm_SendLongMessage(&msg);
        sv_PopRequest = 1;
      }
      d2_SetViewEnabled(win, 1);
      redraw = 1;
      continue;
    } else if (d2_PointerObj == buyBtn && (ai_GameFlags & 0x80) == 0) {
      if (gm_MayTakeJob(bld->type, ai_PlayerId) != 1) {
        sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_GEBAEUDE_KAUFEN + 2], 0);
        continue;
      }
      d2_SetViewEnabled(win, 0);
      price = saleEv->salePrice;
      if (gm_GetGoodsValue(&ai_Chars[ai_PlayerId]) > price) {
        txt_Format(buyText, TXT_MN_GEBAEUDE_KAUFEN, bld->masterId, bld, price);
        if (sv_MessageBox((intptr_t)buyText, 1) != 0)
          gm_SellBuilding(bld->id, ai_Chars[ai_PlayerId].netId,
                          saleEv->salePrice, saleEv, 0);
      }
      d2_SetViewEnabled(win, 1);
      redraw = 1;
      continue;
    } else if (d2_PointerObj == effectsBtn) {
      d2_SetViewEnabled(win, 0);
      ai_TechEffectsWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == takeOverBtn) {
      cm_SendOwnership(bld->id, ai_Chars[ai_PlayerId].netId,
                       ai_Chars[ai_PlayerId].netId);
      redraw = 1;
      continue;
    } else if (d2_PointerObj == buyOutBtn) {
      int amount;

      amount = bld->buyOutBase + bld->buyOutExtra;
      amount = (int)(amount * 0.5);
      d2_SetViewEnabled(win, 0);
      txt_Format(buyOutText, TXT_MN_GEBAEUDE_ZUR_PACHT, bld, bld, amount);
      if (sv_MessageBox((intptr_t)buyOutText, 1) != 0) {
        cm_SendMoveGoods(ai_Chars[bld->owner].netId, -1, ai_OwnPlayer, amount);
        cm_SendOwnership(bld->id, ai_PlayerChar->netId, ai_PlayerChar->netId);
        cm_BeginFieldBlock(bld, bld->id);
        cm_AddFieldValue(
            4, 1, (unsigned short)((char *)&bld->buyOutBase - cm_FieldObject),
            &amount);
        cm_SendFieldDeltas();
        sv_PopRequest = 1;
      }
      d2_SetViewEnabled(win, 1);
      redraw = 1;
      continue;
    } else if (d2_PointerObj == fireBtn) {
      d2_SetViewEnabled(win, 0);
      ai_FireFightingWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    }
  } while (sv_RunFrame(ai_BuildingWindow, 0x657c7) != 0);
  if (nameInput != -1) {
    strcpy(name, (char *)d2_GetObjValue(nameInput));
    cm_BeginFieldBlock(bld, bld->id);
    cm_AddFieldValue(1, 0x20, 5, name);
    cm_SendFieldValues();
  }
  d2_CloseView(win);
  if (bld->masterId == ai_PlayerId)
    ai_CampaignStep(0x10, bld, 1, 0);
}
/* 0x5b8fc0, the options window of a managed building (sv_UpdatePanel: a building of the classes 3 / 5 with the
   permission 0x10) "Panel\gebaeude_optionen_pergament": sets the research class (sv_SetResearchClass, cleared on
   close) and, rebuilt whenever the building's flags 0x5a change, shows its state (text 0x179e, for another's
   building first 0x17a0: the condition texts 0x17b1 / 0x17bb by the level, the equipment value; a home's residents
   0x17a2) with the renovation (0x17a5), technique tree (0x17ac, not for the type class 3), room upgrade (0x17a8,
   when the type takes more than one) and upgrade (0x17ab, off with flag 0x40) buttons; flag 4 disables the first
   two */

void ai_ManagedBuildingWindow(AIBLD *bld) {
  int techBtn;
  int renovateBtn;
  int lastFlags;
  int value;
  int roomBtn;
  int bldId;
  AIBTYPE *type;
  int upgradeBtn;
  int redraw;
  int win;
  int cond;
  AIBLD *found;

  upgradeBtn = -1;
  lastFlags = -1;
  redraw = 1;
  techBtn = -1;
  renovateBtn = -1;
  roomBtn = -1;
  type = &ai_BTypesPtr[bld->type];
  bldId = bld->id;
  win = d2_OpenForm(0, 0, "Panel\\gebaeude_optionen_pergament");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  value = gm_EquipmentValue(bld, bld->level);
  sv_SetResearchClass(bld);
  do {
    found = gm_FindBuildingById(bldId);
    if ((bld->flags5aw & 0x400) != 0 || found == 0)
      sv_PopRequest = 1;
    if (bld->flags5aw != lastFlags)
      redraw = 1;
    lastFlags = bld->flags5aw;
    if (redraw != 0) {
      d2_SetForm(win, 1);
      cond = (int)(9 - gm_BuildingLevel(bld) / 10 + 0.5);
      if (bld->owner != ai_PlayerId && bld->masterId != ai_PlayerId) {
        io_PrintText(TXT_MN_GEBAEUDE_MENUE + 2, bld->masterId, bld,
                     cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT, value);
        if (type->kind == gt_PERSONALWOHNUNG)
          io_PrintText(TXT_MN_GEBAEUDE_MENUE_ARBEITERUNTERKUNFT,
                       bld->residents);
      }
      io_PrintText(TXT_MN_GEBAEUDE_MENUE, bld, cond + TXT_MN_GEBAEUDE_ZUSTAND, cond + TXT_MN_GEBAEUDE_WERT,
                   value);
      if (type->kind == gt_PERSONALWOHNUNG)
        io_PrintText(TXT_MN_GEBAEUDE_MENUE_ARBEITERUNTERKUNFT, bld->residents);
      renovateBtn = d2_GetWinObj(
          win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_RENOVIEREN));
      if (type->kind != gt_BRUNNEN)
        techBtn = d2_GetWinObj(win, 1,
                               io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_ERWEITERN));
      if (type->extensions > 1)
        roomBtn =
            d2_GetWinObj(win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_RAEUME));
      upgradeBtn =
          d2_GetWinObj(win, 1, io_PrintText(TXT_MN_GEBAEUDE_MENUE_C_UPGRADEN));
      redraw = 0;
    }
    if ((bld->flags5a & 4) != 0) {
      if (techBtn != -1)
        d2_SetObjEnabled(techBtn, 0);
      if (renovateBtn != -1)
        d2_SetObjEnabled(renovateBtn, 0);
    }
    if (upgradeBtn != -1) {
      if ((bld->flags5a & 0x40) != 0)
        d2_SetObjEnabled(upgradeBtn, 0);
      else
        d2_SetObjEnabled(upgradeBtn, 1);
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == techBtn) {
      d2_SetViewEnabled(win, 0);
      ai_TechTreeWindow(bld, ob_AUSSEN_RAUM);
      d2_SetViewEnabled(win, 1);
    } else if (d2_PointerObj == renovateBtn) {
      d2_SetViewEnabled(win, 0);
      ai_RenovationWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == roomBtn) {
      d2_SetViewEnabled(win, 0);
      ai_RoomUpgradeWindow(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    } else if (d2_PointerObj == upgradeBtn) {
      d2_SetViewEnabled(win, 0);
      ai_UpgradeBuilding(bld);
      d2_SetViewEnabled(win, 1);
      redraw = 1;
    }
  } while (sv_RunFrame(ai_ManagedBuildingWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_ResearchClass = 0;
}
/* 0x5b92e0, collects a debt of `amount` from the character ch for the netId `to` (f3gm.c gm_IsBankrupt, he.c's
   partnership events): first the character's money as far as it reaches (cm_SendMoveGoods), then sells goods from
   the stores (0x2a, else 0x116) of its buildings of the classes 1 / 2 / 8 at half their price (cm_SendExSellObject),
   all goods but the types 0x17 / 0x25 first and then, from the 0x2a stores only, those two, round after round
   while something sells. The sale proceeds go to `to`, noted in `note` (text 0x18eb appended); without any sale
   the rest is moved unchecked. Returns what was paid */

int ai_LiquidateAssets(int to, AICHAR *ch, int amount, char *note) {
  int remaining;
  int paid;
  int stop;
  int sold;
  char text[0x100];
  int value;
  int take;
  int n;
  int price;
  AIGOOD *g;
  int cls;
  AIBLD *bld;
  AIOBJ *store;
  AIOBJ *item;

  stop = 0;
  paid = 0;
  sold = 0;
  value = gm_GetGoodsValue(ch);
  remaining = amount;
  take = value < amount ? value : amount;
  if (take > 0) {
    cm_SendMoveGoods(to, ch->netId, ai_OwnPlayer, take);
    remaining = amount - take;
    paid = take;
  }
  while (remaining > 0 && stop == 0) {
    bld = gm_BuildQuery(1, 4, ch->id);
    stop = 1;
    for (; bld != 0; bld = gm_BuildNext()) {
      if (remaining <= 0)
        break;
      cls = gm_BuildingClass(bld->type);
      if (cls != 1 && cls != 2 && cls != 8)
        continue;
      store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE);
      if (store == 0) {
        store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE_ALLGEMEIN);
        if (store == 0)
          continue;
      }
      for (item = gm_Query(store->list, 1, 5); item != 0;
           item = gm_QueryNext()) {
        if (remaining <= 0)
          break;
        g = ai_Goods + item->id;
        if (g->type == 0x17 || g->type == 0x25)
          continue;
        price = (int)(gm_GoodsPrice(item->id, ai_OwnPlayer) * 0.5);
        if (price == 0)
          continue;
        n = remaining / price;
        if (n <= 1)
          n = 1;
        if (n >= gm_ListAmount(store, item))
          n = gm_ListAmount(store, item);
        cm_SendExSellObject(-1, store->objId, item->id, n, ai_OwnPlayer, 0);
        remaining -= n * price;
        sold += n * price;
        paid += n * price;
        if (n * price != 0)
          stop = 0;
      }
    }
  }
  stop = 0;
  while (remaining > 0 && stop == 0) {
    bld = gm_BuildQuery(1, 4, ch->id);
    stop = 1;
    for (; bld != 0; bld = gm_BuildNext()) {
      if (remaining <= 0)
        break;
      cls = gm_BuildingClass(bld->type);
      if (cls != 1 && cls != 2 && cls != 8)
        continue;
      store = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE);
      if (store == 0)
        continue;
      for (item = gm_Query(store->list, 1, 5); item != 0;
           item = gm_QueryNext()) {
        if (remaining <= 0)
          break;
        g = ai_Goods + item->id;
        if (g->type != 0x17 && g->type != 0x25)
          continue;
        price = (int)(gm_GoodsPrice(item->id, ai_OwnPlayer) * 0.5);
        if (price == 0)
          continue;
        n = remaining / price;
        if (n <= 1)
          n = 1;
        if (n >= gm_ListAmount(store, item))
          n = gm_ListAmount(store, item);
        cm_SendExSellObject(-1, store->objId, item->id, n, ai_OwnPlayer, 0);
        remaining -= n * price;
        paid += n * price;
        sold += n * price;
        if (n * price != 0)
          stop = 0;
      }
    }
  }
  if (sold != 0) {
    cm_SendMoveGoods(to, -1, ai_OwnPlayer, sold);
    txt_Format(text, TXT_MN_KREDITE_EVENTS_NICHT_GENUG_GELD, sold);
    strcat(note, text);
    return paid;
  }
  if (remaining > 0)
    cm_SendMoveGoodsUnchecked(to, ch->netId, ai_OwnPlayer, remaining);
  return paid;
}
/* 0x5b9730, the plant bar of a building with a vegetation map (ai_WoodKontorContact's panel button): the ground
   type named "PFLANZBAR" of the terrain map and the plant goods (type 0x17) of the building's main room give the
   bar "Misc\PlantBar" one picture per plant (a radio group, keys 'N' / 'J' step it); the chosen plant's model
   "<data>vegetation/*pfl_<NAME>_04.ogr", half transparent, follows the mouse over the terrain (map_PickScreen),
   uncoloured where it fits on that ground (veg_Fits), red where not; a left release there plants it (cm_SetPlant,
   waiting for the answer), pays half its price for 100 (at least 0x400) and drops the new plant's model onto the
   ground; a right release closes the bar */

void ob_HandleBepflanzung(AIBLD *bld) {
  char path[0x100];
  char msg[0x100];
  int types[8]; /* the plant goods of the main room */
  int pics[8];  /* their pictures on the bar */
  D3MATRIX m;
  D3VECTOR4 above; /* the engine's padded vectors */
  D3VECTOR4 pos;
  /* clang-format off */
  struct { union { struct { float x, y, z; }; D3VECTOR v; }; int w; } pick;  /* the picked point (map_PickScreen fills x / y / z); @original the
                                             fourth word is cleared with the integer zero (esi), the three
                                             floats with the float zero (ebp): not a float as D3VECTOR4's w */
  /* clang-format on */
  D3TEXFLAGS tf;
  G15PLANT *plants;
  G15PLANT *plant;
  G15TREE *type;
  D3OBJECT *model;
  D3OBJECT *obj;
  AIOBJ *item;
  AIOBJ *room;
  int ground; /* the PFLANZBAR ground type */
  int view;
  int radio;
  int count;
  int sel;
  int last;
  int hit;
  int ok;
  int slot;
  int price;
  int cost;
  int x;
  int z;
  int i;

  model = 0;
  pick.x = 0.0f;
  pick.y = 0.0f;
  pick.z = 0.0f;
  pick.w = 0;
  x = 0;
  z = 0;
  ok = 1;
  ground = 0;
  plants = bld->plants;
  sel = 0;
  type = 0;
  count = 0;
  last = -1;
  radio = -1;
  if (d3_Terrain == 0)
    return;
  for (i = 0; i < 8; i++) {
    if (strstr(d3_Terrain->typenames[i], "PFLANZBAR"))
      ground = i;
  }
  room = gm_Query(bld->objList, 1, 0, ob_POTENTIAL);
  if (room == 0)
    return;
  for (item = gm_Query(room->list, 1, 4, 0x17); item != 0;
       item = gm_QueryNext())
    types[count++] = item->type;
  view = d2_OpenForm(d2_ScreenWidth - 0x5f, 0x10a, "Misc\\PlantBar");
  if (view == -1)
    return;
  if (sv_PanelForm != -1)
    d2_SetViewEnabled(sv_PanelForm, 0);
  d2_SetForm(view, 1);
  for (i = 0; i < count; i++) {
    int pic;

    pic = d2_WinOpenPic(0x1a, i * 0x32, types[i] + 0xdf, d2_LastWindow);
    pics[i] = pic;
    if (radio == -1) {
      radio = d2_CreateRadioGroup(1, pic);
      d2_Objs_ptr[pic].checked = 1;
      d2_Objs_ptr[pic].highlighted = 1;
    } else {
      d2_RadioAdd(radio, pic);
    }
  }
  do {
    hit = map_PickScreen(d3_Terrain, dm_L.x, dm_L.y, 30.0f, &pick.v);
    if (hit != -1 && model != 0) {
      /* the picked point from the camera's space into the world */
      x = hit & 0xffff;
      z = hit >> 16;
      d3_MatTranspose(&d3_pCamera->matrix, &m);
      pos.x = m._11 * pick.x + m._21 * pick.y + m._31 * pick.z;
      pos.y = m._12 * pick.x + m._22 * pick.y + m._32 * pick.z;
      pos.z = m._13 * pick.x + m._23 * pick.y + m._33 * pick.z;
      pos.x += d3_pCamera->pos.x;
      pos.y += d3_pCamera->pos.y;
      pos.z += d3_pCamera->pos.z;
      d3_SetObjectPos(model, &pos.v);
      if (d3_Terrain->types[d3_Terrain->size * z + x] == ground &&
          veg_Fits(plants, x, z, type->size))
        ok = 1;
      else
        ok = 0;
      d3_RelightObject(model);
    }
    if (ok)
      d3t_SetTreeColor(model, 0, 0, 0);
    else
      d3t_SetTreeColor(model, 0xc0, 0x40, 0x40);
    if (dm_L.lup != 0 && hit != -1 && ok) {
      slot = cm_SetPlant(bld->id, x, z, type->id, 0, -1);
      while (cm_GetSlotState(slot) == 0)
        sv_RunFrame(0, 0x677c7);
      plant = (G15PLANT *)cm_GetSlotValue(slot);
      if (plant != 0) {
        price = (int)gm_ItemPrice(type->id, 100);
        cost = (int)(price * 0.5);
        if (cost <= 0x400)
          cost = 0x400;
        cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer, cost);
        veg_LoadModel(plant, 0);
        obj = plant->obj;
        if (obj != 0) {
          above.x = pos.x;
          above.y = pos.y - 60.0;
          above.z = pos.z;
          d3_SetObjectPos(obj, &above.v);
          d3t_PlaceObjectV(obj, &pos.v, &obj->rotation, 0x32, 0x20);
          d3_RelightObject(obj);
        }
      }
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lup != 0) {
      for (i = 0; i < count; i++) {
        if (d2_PointerObj == pics[i]) {
          sel = d2_arRadios[radio].sel;
          break;
        }
      }
    }
    if (dii_Last == DIK_ADD) {
      if (++sel > count - 1)
        sel = 0;
      d2_RadioSelect(radio, sel);
    } else if (dii_Last == DIK_SUBTRACT) {
      if (--sel < 0)
        sel = count - 1;
      d2_RadioSelect(radio, sel);
    }
    sel = d2_arRadios[radio].sel;
    if (sel != last) {
      /* the model of the newly chosen plant */
      type = veg_FindType(types[sel]);
      if (model != 0)
        d3if_Delete(model);
      sprintf(path, "%svegetation/*pfl_%s_04.ogr", ai_aDataPathname, type->name);
      model = d3_LoadGroup(path, 0, 0);
      if (model == 0) {
        sprintf(msg,
                "ob_HandleBepflanzung(): Could not load 3D-Objekt-roup '%s'...",
                path);
        err_Message(msg);
        sv_PopRequest = 1;
      } else {
        tf.all = 0;
        tf.b[2] = 1;
        tf.b[0] = 0xdc;
        model->D3OF_VERTEXCOLORS_B &= ~D3OF_VERTEXCOLORS;
        d3_SetAlpha(model, &tf);
        model->D3OF_VERTEXCOLORS_B |= D3OF_VERTEXCOLORS;
      }
      last = sel;
    }
  } while (sv_RunFrame(ob_HandleBepflanzung, 0x677cf) != 0);
  if (model != 0)
    d3if_Delete(model);
  d2_RadioClear(radio);
  if (sv_PanelForm != -1)
    d2_SetViewEnabled(sv_PanelForm, 1);
  d2_CloseView(view);
}
/* 0x5b9db0, the plant under the pointer (ai_PickedObject) of the building's vegetation map plants, every frame of
   the wood-kontor listener: with characters selected, a left release on a ripe plant (growth state above 1, or
   gm_AllowAll) sends each selected character the harvest event 0x28 (HE_ERNTEN of cm_EventNames: the building,
   the character's netId, the plant's id); else the caption names the plant (text 0x8f with its object name) or
   says it is not ripe yet (text 0x8e) */

void ai_HandlePickedPlant(AIBLD *bld, struct G15PLANT *plants) {
  G15PLANT *plant;
  int i;

  if (ai_PickedObject == 0)
    return;
  plant = veg_FindPlantObject(plants, ai_PickedObject);
  if (ai_SelectedCount != 0) {
    if (plant == 0)
      return;
    if ((plant->state > 1 || gm_AllowAll != 0) && dm_L.lup != 0) {
      for (i = 0; i < 768; i++) {
        if (ai_Chars[i].selected != 0) {
          AIMSG msg;

          memset(&msg, 0, sizeof(msg));
          msg.type = HE_ERNTEN;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.fromId = bld->id;
          msg.nIds = 1;
          msg.reserved14 = 0;
          msg.time = ai_Time_rec;
          msg.flags = 1;
          msg.arg[3] = plant->id;
          msg.arg[0] = bld->id;
          msg.arg[1] = ai_Chars[i].netId;
          cm_SendLongMessage(&msg);
          snd_PlayFavourComment();
        }
      }
      return;
    }
  }
  if (plant == 0)
    return;
  if (plant->state > 1) {
    char text[0xf8];

    sprintf(text, txt_Ptrs[TXT_BAUM_FAELLEN],
            txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * plant->type]);
    d2_CopyCaption(text);
  } else {
    d2_CopyCaption(txt_Ptrs[TXT_BAUM_ZU_JUNG]);
  }
}
/* 0x5b9f30, the feast window of a kontor (contact GELAGE): the form "special\gelage", centred and framed, prints
   the title (text 0x19a9) and the amount (text 0x19aa); its slider runs from 100 to the player's money, at most
   1000; the OK object pays the chosen amount (gm_PlayerFactor of the slider) and sends the feast event 0x38
   (HE_GELAGE of cm_EventNames: the building, the amount) in the message group "party", then closes; the second
   click id or a right release closes it too */

void ai_GelageWindow(AIBLD *bld) {
  AIMSG msg;
  int win;
  int text;
  int slider;
  int ok;
  int cost;

  win = d2_OpenForm(0, 0, "special\\gelage");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  d2_WinsTbl[d2_LastWindow].padl = 0xe;
  d2_WinsTbl[d2_LastWindow].padt = 0xe;
  d2_WinsTbl[d2_LastWindow].padr = 0xe;
  d2_WinsTbl[d2_LastWindow].padb = 0xe;
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_GELAGE_UEBERSCHRIFT);
  d2_SetForm(win, 2);
  text = io_PrintText(TXT_MN_GELAGE_MENUE, ai_OwnPlayer);
  slider = d2_GetWinObj(win, 2, text);
  ok = d2_GetWinObj(win, 2, text + 1);
  d2_SetObjValue(
      slider, 100,
      min(1000, gm_ConvertMoney(gm_GetGoodsValue(&ai_Chars[ai_PlayerId]),
                                ai_OwnPlayer)),
      100);
  while (sv_RunFrame(ai_GelageWindow, 0x677c7) != 0) {
    if (d2_ClickId == D2CLICK_TEXT) {
      if (ok != -1 && d2_PointerObj == ok) {
        cost = gm_PlayerFactor(d2_GetObjValue(slider), ai_OwnPlayer);
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_GELAGE;
        msg.flags = 1;
        msg.arg[0] = cost;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        cm_BeginGroup("party");
        cm_SendMoveGoods(-1, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer, cost);
        cm_SendLongMessage(&msg);
        cm_EndGroup("party");
        sv_PopRequest = 1;
      }
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  sv_CameraFollow();
  d2_CloseView(win);
}
/* 0x5ba1c0, opens the inventory child window of the character charId: only while ai_ChildWindowId is -1; clears
   the six ai_InvSlots_tbl rows (-1, 0), points ai_InvChar at ai_Chars[charId], creates the child window (x, y, 0xcd,
   0xc4, 0x10, win) as ai_ChildWindowId with the picture 0x587, an inner child window (0, 0x2c, its width, 0x1e,
   0x110) with the font 0x54, and prints the text there */

void ai_OpenInventoryWindow(int win, int x, int y, unsigned short charId,
                            int text) {
  int i;

  if (ai_ChildWindowId != -1)
    return;
  for (i = 0; i < 6; i++) {
    ai_InvSlots_tbl[i].ctl = -1;
    ai_InvSlots_tbl[i].obj = 0;
  }
  ai_InvChar = &ai_Chars[charId];
  ai_ChildWindowId = d2_CreateChildWindow(x, y, 0xcd, 0xc4, 0x10, win);
  d2_WinOpenPic(0, 0, 0x587, ai_ChildWindowId);
  d2_CreateChildWindow(0, 0x2c, d2_LastWindowPtr->w, 0x1e, 0x110,
                       d2_LastWindow);
  d2_WinsTbl[d2_LastWindow].font = 0x54;
  io_PrintText(text);
}
/* 0x5ba290, the inventory child window's frame: for ai_InvChar, each of the six ai_InvSlots_tbl rows whose object
   left the inventory loses its control; the others get their amount (the control's range 0 .. count) and caption
   ("<name>~ <count> <text 0x3fe9>"), a Domizil good in use (active) its control disabled and filled by the part
   of its effect used up (1 - minutesLeft / G9DOMIZIL.minutes), else enabled and empty; an amount picked in a control goes to the pointer (good + 0xdf).
   Every inventory good not of type 9 and not shown yet gets the first free row: an input icon of the child window
   at column k % 3, row k / 3, styled 0x23, with the caption "<name>~ <count> Stück", and the same Domizil state.
   Returns 1 when some amount was picked */

int ai_UpdateInventoryWindow(void) {
  AICHAR *ch;
  AIOBJ *o;
  G9DOMIZIL *use;
  int picked;
  int value;
  int i;
  int k;

  ch = ai_InvChar;
  picked = 0;
  if (ch == 0)
    return 0;
  for (i = 0; i < 6; i++) {
    if (ai_InvSlots_tbl[i].obj == 0)
      continue;
    if (gm_Query(ch->inventory, 1, 0, ai_InvSlots_tbl[i].obj->id) == 0) {
      /* the object left the inventory */
      ai_InvSlots_tbl[i].obj = 0;
      d2_RemoveObj(ai_InvSlots_tbl[i].ctl);
      ai_InvSlots_tbl[i].ctl = -1;
      continue;
    }
    value = d2_GetObjValue(ai_InvSlots_tbl[i].ctl);
    d2_SetObjValue(ai_InvSlots_tbl[i].ctl, 0, ai_InvSlots_tbl[i].obj->count, value);
    sprintf(d2_Objs_ptr[ai_InvSlots_tbl[i].ctl].caption, "%s~ %li %s",
            txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * ai_InvSlots_tbl[i].obj->id],
            ai_InvSlots_tbl[i].obj->count, txt_Ptrs[TXT_MISC_STUFF_PIECES + 1]);
    use = ai_FindUsableGood(ai_InvSlots_tbl[i].obj->id);
    if (use != 0) {
      if (ai_InvSlots_tbl[i].obj->active != 0) {
        d2_SetObjEnabled(ai_InvSlots_tbl[i].ctl, 0);
        d2_Objs_ptr[ai_InvSlots_tbl[i].ctl].fillFraction =
            1.0 - (double)ai_InvSlots_tbl[i].obj->minutesLeft / use->minutes;
      } else {
        d2_SetObjEnabled(ai_InvSlots_tbl[i].ctl, 1);
        d2_Objs_ptr[ai_InvSlots_tbl[i].ctl].greyed = 0;
        d2_Objs_ptr[ai_InvSlots_tbl[i].ctl].fillFraction = 0;
      }
    }
    if (value != 0) {
      d2_SetPointerItem(ai_InvSlots_tbl[i].obj->id + 0xdf, value);
      picked = 1;
    }
  }
  for (o = gm_Query(ch->inventory, 1, 5); o != 0; o = gm_QueryNext()) {
    if (ai_Goods[o->id].type == 9)
      continue;
    for (k = 0; k < 6; k++)
      if (ai_InvSlots_tbl[k].obj == o)
        break;
    if (k < 6)
      continue;
    for (k = 0; k < 6; k++) {
      if (ai_InvSlots_tbl[k].obj == 0) {
        /* the first free row takes the good */
        ai_InvSlots_tbl[k].obj = o;
        ai_InvSlots_tbl[k].ctl =
            d2_WinOpenInputIcon(k % 3 * 0x38 + 0x15, k / 3 * 0x36 + 0x4a,
                                o->id + 0xdf, 10, ai_ChildWindowId);
        d2_Objs_ptr[ai_InvSlots_tbl[k].ctl].style = 0x23;
        d2_Objs_ptr[ai_InvSlots_tbl[k].ctl].captionX = -1;
        d2_Objs_ptr[ai_InvSlots_tbl[k].ctl].captionY = 0;
        sprintf(d2_Objs_ptr[ai_InvSlots_tbl[k].ctl].caption,
                "%s~ %li St\xfc"
                "ck",
                txt_Ptrs[TXT_OBJ_KEIN_OBJEKT_NAME + 2 * ai_InvSlots_tbl[k].obj->id],
                ai_InvSlots_tbl[k].obj->count);
        use = ai_FindUsableGood(ai_InvSlots_tbl[k].obj->id);
        if (use != 0) {
          if (ai_InvSlots_tbl[k].obj->active != 0) {
            d2_SetObjEnabled(ai_InvSlots_tbl[k].ctl, 0);
            d2_Objs_ptr[ai_InvSlots_tbl[k].ctl].fillFraction =
                1.0 - (double)ai_InvSlots_tbl[k].obj->minutesLeft / use->minutes;
          } else {
            d2_SetObjEnabled(ai_InvSlots_tbl[k].ctl, 1);
          }
        }
        break;
      }
    }
  }
  return picked;
}
/* 0x5ba600, closes the panel's child window (32 B): clears the pointer items (d2_ClearPointerItems), removes the
   window ai_ChildWindowId and sets it to -1; the transport window and ai_InventoryPanel call it at their exit */

void ai_CloseChildWindow(void) {
  d2_ClearPointerItems();
  d2_RemoveWindow(ai_ChildWindowId);
  ai_ChildWindowId = -1;
}
/* 0x5ba620, the Domizil table lookup (64 B): walks the 0x1c-byte entries of 0x62c420 while the id at +0 is not
   0; returns the entry of the id, 0 when absent */

G9DOMIZIL *ai_FindUsableGood(int id) {
  int i;

  for (i = 0; ai_DomizilTable[i].id != 0; i++)
    if (ai_DomizilTable[i].id == id)
      return &ai_DomizilTable[i];
  return 0;
}
/* 0x5ba660, the Domizil table lookup with the index out (80 B): like 0x5ba620, and the index of the entry is
   stored at *index when that is not 0 */

G9DOMIZIL *ai_FindUsableGoodIndex(int id, int *index) {
  int i;

  for (i = 0; ai_DomizilTable[i].id != 0; i++)
    if (ai_DomizilTable[i].id == id) {
      if (index != 0)
        *index = i;
      return &ai_DomizilTable[i];
    }
  return 0;
}
/* 0x5ba6b0, whether the character's ch inventory holds an object of the type id: 0x4ffe90 (the inventory
   +0x178, 1, 0, id) must find one, its type must have a table record (0x5ba620, the 0x62c420 table) and the
   object's +0x21 must be set. The callers read it as "the character has the skill" (cm.c: "the skill 0x16f" /
   0x2b5) or "has the good" (the item 0x290 gate of the ai message callbacks, the office bonus of f3gm.c) */

int ai_InventoryHas(AICHAR *ch, int id) {
  AIOBJ *o;

  o = gm_Query(ch->inventory, 1, 0, id);
  if (o != 0 && ai_FindUsableGood(o->id) != 0 && o->active != 0)
    return 1;
  return 0;
}
/* 0x5ba700, whether the building bld holds an item of the type id: 0x4ffe90 (the whole instance table, scan
   all, the prototype id) must find one, its type must have a Domizil record (0x5ba620, the 0x62c420 table), the
   object's +0x21 must be set and its +0x25 must be the building's id. he_RunProduktion halves the production
   factor with the item 0x178 */

int ai_BuildingHasItem(AIBLD *bld, int id) {
  AIOBJ *o;

  o = gm_Query(0, 2, 7, 0, id);
  if (o != 0 && ai_FindUsableGood(o->id) != 0 && o->active != 0 &&
      o->placeBldId == bld->id)
    return 1;
  return 0;
}
/* 0x5ba750, the clock of the Domizil goods in use (cm's frame, while the player is a character): 32 characters
   per call from lc_Settings.reserveCursor on; each Domizil good with a duration (G9DOMIZIL.minutes) that is active loses
   the minutes since its own stamp; when its time runs out it turns inactive, the character of kind 6 gets the
   news 0x1bc9 (_NACHRICHTEN_HS_37, the good's name text), the good 0x178 clears the flag 0x20 of its building's
   word 0x5a, and a character that can act (ai_CanAct) and is not of kind 7 sells it (one, cm_SendExSellObject);
   a good without a duration is set inactive. Stamps lc_Settings.reserveTime and moves the cursor on */

void lc_UpdateGoodsReserves(void) {
  char text[0x400];
  AIOBJ *o;
  G9DOMIZIL *use;
  AIBLD *bld;
  int i;
  int cursor;

  if (ai_PlayerId >= 0x300)
    return;
  gm_MinutesBetween(&lc_Settings.reserveTime, &ai_Time_rec);
  cursor = lc_Settings.reserveCursor;
  for (i = cursor; i < cursor + 0x20 && i < 0x300; i++) {
    if (ai_Chars[i].id == 0xffff)
      continue;
    o = gm_Query(ai_Chars[i].inventory, 1, 5);
    if (o != 0) {
      do {
        use = ai_FindUsableGood(o->id);
        if (use == 0)
          continue;
        if (use->minutes > 0) {
          if (o->active == 0)
            continue;
          o->minutesLeft -= gm_MinutesBetween(&o->since, &ai_Time_rec);
          o->since = ai_Time_rec;
          if (o->minutesLeft >= 0)
            continue;
          /* the effect ran out */
          o->active = 0;
          if (ai_Chars[i].kind == 6) {
            txt_Format(text, TXT_NEW_WIRKUNG_VERLOREN,
                       o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
            he_ShowNews(ai_Chars[i].netId, -1, text, 0, 0x5ec,
                        "_NACHRICHTEN_HS_37");
          }
          if (o->id == ob_UNKENDUNK) {
            bld = gm_BuildQuery(1, 1, o->placeBldId);
            if (bld != 0)
              cm_SendSetField(bld->id, 0x5a, 2, 0, 0x20);
          }
          if (ai_CanAct(&ai_Chars[i]) && ai_Chars[i].kind != 7)
            cm_SendExSellObject(-1, o->ownerId, o->id, 1, ai_OwnPlayer, 0);
        } else if (o->active != 0) {
          o->active = 0;
        }
      } while ((o = gm_QueryNext()) != 0);
    }
    cursor = lc_Settings.reserveCursor;
  }
  lc_Settings.reserveTime = ai_Time_rec;
  lc_Settings.reserveCursor = (i + 1) % 0x300;
}
/* 0x5ba980, asks whether the player uses the inventory good o (the inventory panel's click on a Domizil good):
   the form "panel\useobj" prints text 0xfe3 (its name and rank) when the good's mask leaves the player's
   goodsMask free, else 0xfe4 (it is in use); the first click id uses it: ai_UseGood for the player with the
   request {o, -1, -1}, returning its effect; the second asks text 0xfe6 and sells every amount picked in the
   inventory rows (cm_SendExSellObject) unless ai_GameFlags has 0x80; a right release closes it. Returns 0 when
   nothing was used */

int ai_UseGoodWindow(AIOBJ *o) {
  char text[0x400];
  G8USE use = {0};
  int index;
  G9DOMIZIL *rec;
  int win;
  int used;
  int n;
  int i;

  used = 0;
  rec = ai_FindUsableGoodIndex(o->id, &index);
  if (rec != 0) {
    win = d2_OpenForm(0, 0, "panel\\useobj");
    d2_CentreViewWindows(win);
    d2_SetForm(win, 1);
    if ((rec->mask & ai_Chars[ai_PlayerId].goodsMask) == 0 &&
        ai_FindUsableGood(o->id) != 0)
      io_PrintText(TXT_OBJ_SUB_BENUTZEN, o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME,
                   rec->rank, o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    else
      io_PrintText(TXT_OBJ_SUB_BENUTZEN_NEIN,
                   o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
    d2_SetPointerSprite(0, 0);
    sv_ResetScreenClip();
    d2_ClickId = -1;
    do {
      if (dm_L.rup != 0) {
        sv_PopRequest = 1;
        used = 0;
      }
      if (d2_ClickId != -1) {
        if (d2_ClickId == D2CLICK_TEXT) {
          used = 1;
          sv_PopRequest = 1;
        } else if (d2_ClickId == 1 && !(ai_GameFlags & 0x80)) {
          /* sell the amounts picked in the inventory rows */
          txt_Format(text, TXT_OBJ_SUB_WIRKLICH_WEGWERFEN,
                     o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME, o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
          d2_SetViewEnabled(win, 0);
          if (sv_MessageBox((intptr_t)text, 1) != 0) {
            for (i = 0; i < 6; i++) {
              if (ai_InvSlots_tbl[i].obj != 0 &&
                  (n = d2_GetObjValue(ai_InvSlots_tbl[i].ctl)) != 0) {
                cm_SendExSellObject(-1, ai_InvChar->netId,
                                    ai_InvSlots_tbl[i].obj->id, n, ai_OwnPlayer, 0);
                d2_SetObjValue(ai_InvSlots_tbl[i].ctl, 0, 999, 0);
              }
            }
            d2_ClearPointerItems();
          }
          d2_SetViewEnabled(win, 1);
          used = 0;
          sv_PopRequest = 1;
        }
      }
    } while (sv_RunFrame(ai_UseGoodWindow, 0x677c7) != 0);
    d2_CloseView(win);
    if (!used)
      return 0;
    use.obj = o;
    use.target = -1;
    use.arg = -1;
    use.effect = 0;
    use.handled = 0;
    ai_UseGood(&ai_Chars[ai_PlayerId], &use);
  }
  return use.effect;
}
/* 0x5bac10, the player's inventory panel (sv's panel button; only while no child window is open and the run
   allows 0x1000): campaign step 0x14 in and out; the form "panel\inventory_2" at the lower right corner, framed,
   holds the inventory child window of the player (ai_OpenInventoryWindow, text 0x1f3b) and runs it every frame;
   a click on a row's control (or a drop of picked goods on it) opens ai_UseGoodWindow for a Domizil good, else
   says text 0xfe7 that it cannot be used; a right release puts the picked amounts back, or closes the panel */

void ai_InventoryPanel(void) {
  int win;
  int i;

  if (ai_ChildWindowId != -1)
    return;
  if (ai_RunAllows(0x1000) == 0)
    return;
  ai_CampaignStep(0x14, 0, 0, 0);
  win =
      d2_OpenForm(d2_ScreenWidth - 0x158, d2_ScreenHVar - 0x108, "panel\\inventory_2");
  d2_SetForm(win, 0);
  d2_WinsTbl[d2_LastWindow].padl = 0x18;
  d2_WinsTbl[d2_LastWindow].padt = 0x18;
  d2_WinsTbl[d2_LastWindow].padr = 0x18;
  d2_WinsTbl[d2_LastWindow].padb = 0x18;
  d2_SetForm(win, 0);
  d2_SetPointerSprite(0, 0);
  ai_OpenInventoryWindow(d2_LastWindow, 0, 0, ai_PlayerId,
                         TXT_GELDSACK_INVENTAR);
  while (sv_RunFrame(ai_InventoryPanel, 0x657c7) != 0) {
    ai_UpdateInventoryWindow();
    if (d2_ClickId != -1 || d2_CountPointerItems() != 0) {
      for (i = 0; i < 6; i++) {
        if (ai_InvSlots_tbl[i].obj == 0 || d2_PointerObj != ai_InvSlots_tbl[i].ctl)
          continue;
        if (ai_FindUsableGood(ai_InvSlots_tbl[i].obj->id) != 0) {
          d2_SetViewEnabled(win, 0);
          ai_UseGoodWindow(ai_InvSlots_tbl[i].obj);
          d2_SetObjValue(ai_InvSlots_tbl[i].ctl, 0, 999, 0);
          d2_ClearPointerItems();
          d2_SetViewEnabled(win, 1);
        } else {
          sv_MessageBox(
              (intptr_t)txt_Ptrs[TXT_OBJ_SUB_KANN_NICHT_BENUTZT_WERDEN], 0);
        }
      }
    }
    if (dm_L.rup != 0) {
      if (d2_CountPointerItems() != 0) {
        /* put the picked amounts back */
        for (i = 0; i < 6; i++) {
          if (ai_InvSlots_tbl[i].obj != 0 &&
              d2_GetObjValue(ai_InvSlots_tbl[i].ctl) != 0)
            d2_SetObjValue(ai_InvSlots_tbl[i].ctl, 0, 999, 0);
        }
        d2_ClearPointerItems();
      } else {
        sv_PopRequest = 1;
      }
    }
  }
  ai_CloseChildWindow();
  d2_CloseView(win);
  ai_CampaignStep(0x14, 0, 1, 0);
}

/* 0x5bae10, the init of the equip window's row table (64 B): every row of ai_EquipLines is freed (the character 0,
   the objects -1, the six slots -1 / 0), so that ai_UpdateEquipRows finds no row in use */

void ai_EquipRowsInit(
    AIBLD *
        bld) /* bld: the equip window passes its building; the table is the same for all */
{
  int i, k;
  AIEQUIPROW *row;

  for (i = 0; i < 0x20; i++) {
    row = &ai_EquipLines[i];
    row->ch = 0;
    row->portrait = -1;
    row->frame = -1;
    row->window = -1;
    for (k = 0; k < 6; k++) {
      row->slot[k].pic = -1;
      row->slot[k].obj = 0;
    }
  }
}
#define ai_EquipRowTab                                                         \
  ((AIEQUIPROW *)ai_EquipLines) /* the row table as its rows */
/* 0x5bae50, the per-frame update of the equip window's rows (ai_EquipWindow): a row whose character left the
   scene (ai_SceneCharsEntries) is freed with its objects; a shown row drops the slots of goods the character no longer
   holds, prints the name and health ("$C%1N2 %i%%") and the two skill bars (texts 0x16ac / 0x16ad, skills[3] /
   [2]) into its window, and shows each good of the inventory (but those of type 9) in a slot as an input icon with
   the held count; a scene character of the job groups 10 .. 12 without a row gets the first free one (frame,
   portrait, window, text 0x16ab). Returns 1 when a slot holds a picked amount (it goes to the pointer) */

int ai_UpdateEquipRows(int view, int form) {
  AICHAR **sc;
  AIEQUIPROW *row;
  AIOBJ *item;
  AICHAR *ch;
  int r;
  int i;
  int group;
  int picked;
  int found;

  picked = 0;
  d2_SetForm(view, form);
  lc_Settings.equipRowCount = 0;
  for (r = 0; r < 0x20; r++) {
    if (ai_EquipRowTab[r].ch == 0)
      continue;
    lc_Settings.equipRowCount++;
    found = 0;
    for (sc = ai_SceneCharsEntries; (intptr_t)sc < (intptr_t)&ai_SceneCharsEntries[0x20];
         sc++)
      if ((int)ai_EquipRowTab[r].ch == (int)*sc) {
        found = 1;
        break;
      }
    if (!found) {
      /* the character left the scene: free the row */
      ai_EquipRowTab[r].ch = 0;
      if (ai_EquipRowTab[r].portrait != -1) {
        d2_RemoveObj(ai_EquipRowTab[r].portrait);
        ai_EquipRowTab[r].portrait = -1;
      }
      if (ai_EquipRowTab[r].frame != -1) {
        d2_RemoveObj(ai_EquipRowTab[r].frame);
        ai_EquipRowTab[r].frame = -1;
      }
      if (ai_EquipRowTab[r].window != -1) {
        d2_RemoveObj(ai_EquipRowTab[r].window);
        ai_EquipRowTab[r].window = -1;
      }
      continue;
    }
    d2_LastWindow = ai_EquipRowTab[r].window;
    for (i = 0; i < 6; i++) {
      if (ai_EquipRowTab[r].slot[i].obj != 0 &&
          gm_Query((void *)ai_EquipRowTab[r].ch->inventory, 1, 0,
                   ai_EquipRowTab[r].slot[i].obj) == 0) {
        d2_RemoveObj(ai_EquipRowTab[r].slot[i].pic);
        ai_EquipRowTab[r].slot[i].pic = -1;
        ai_EquipRowTab[r].slot[i].obj = 0;
      }
    }
    d2_LastWindow = ai_EquipRowTab[r].window;
    io_PrintText((intptr_t)"$C%1N2 %i%%", ai_EquipRowTab[r].ch->id,
                 (int)(gm_HealthRatio(ai_EquipRowTab[r].ch) * 100.0));
    io_PrintText(TXT_SKILL_LABELS_KAMPF);
    sv_ValueBar(0x50, 0x16, ai_EquipRowTab[r].ch->skills[3], 0x4f1);
    io_PrintText(TXT_SKILL_LABELS_NUN);
    sv_ValueBar(0x50, 0x25, ai_EquipRowTab[r].ch->skills[2], 0x4f1);
    for (item = gm_Query((void *)ai_EquipRowTab[r].ch->inventory, 1, 5);
         item != 0; item = gm_QueryNext()) {
      if (ai_Goods[item->id].type == 9)
        continue;
      found = 0;
      for (i = 0; i < 6; i++)
        if (ai_EquipRowTab[r].slot[i].obj == item->id) {
          found = 1;
          break;
        }
      if (!found) {
        /* a new good: the first free slot shows it */
        d2_SetForm(view, form);
        for (i = 0; i < 6; i++) {
          if (ai_EquipRowTab[r].slot[i].obj == 0) {
            ai_EquipRowTab[r].slot[i].pic =
                d2_WinOpenInputIcon(i * 0x36 + 0x50, r * 0x78 + 0x28,
                                    item->id + 0xdf, 10, d2_LastWindow);
            ai_EquipRowTab[r].slot[i].obj = item->id;
            break;
          }
        }
      }
      d2_SetObjValue(ai_EquipRowTab[r].slot[i].pic, 0, item->count,
                     d2_GetObjValue(ai_EquipRowTab[r].slot[i].pic));
    }
  }
  /* a scene character of the job groups 10 .. 12 without a row gets the first free one */
  for (sc = ai_SceneCharsEntries; (intptr_t)sc < (intptr_t)&ai_SceneCharsEntries[0x20];
       sc++) {
    if (*sc == 0)
      continue;
    group = gm_TitleJobGroup(((AICHAR *)*sc)->title);
    if (group < 10 || group > 12)
      continue;
    found = 0;
    for (row = ai_EquipRowTab; (int)row < (int)(ai_EquipRowTab + 0x20); row++)
      if ((int)row->ch == (int)*sc) {
        found = 1;
        break;
      }
    if (found)
      continue;
    for (r = 0, row = ai_EquipRowTab; (int)row < (int)(ai_EquipRowTab + 0x20);
         row++, r++) {
      if (row->ch == 0) {
        d2_SetForm(view, form);
        ai_EquipRowTab[r].ch = (AICHAR *)*sc;
        ai_EquipRowTab[r].frame =
            d2_WinOpenPic(0, r * 0x78, 0x74c, d2_LastWindow);
        d2_Objs_ptr[ai_EquipRowTab[r].frame].interactive = 1;
        ai_EquipRowTab[r].portrait = d2_WinOpenPic(
            0x10, r * 0x78 + 5, ai_EquipRowTab[r].ch->picture, d2_LastWindow);
        ai_EquipRowTab[r].window = d2_CreateChildWindow(
            0x40, r * 0x78, 0xb4, 0x50, 0x10, d2_LastWindow);
        d2_SetObjFont(d2_WinsTbl[ai_EquipRowTab[r].window].parent, 0x54);
        io_PrintText(TXT_SKILL_LABELS_MISC, ai_EquipRowTab[r].ch->id,
                     ai_EquipRowTab[r].ch->skills[3]);
        break;
      }
    }
  }
  /* the picked amounts go to the pointer */
  for (r = 0; r < 0x20; r++) {
    if (ai_EquipRowTab[r].ch == 0)
      continue;
    for (i = 0; i < 6; i++) {
      if (ai_EquipRowTab[r].slot[i].pic != -1 &&
          d2_GetObjValue(ai_EquipRowTab[r].slot[i].pic) != 0) {
        d2_AddPointerItem(ai_EquipRowTab[r].slot[i].obj + 0xdf,
                          d2_GetObjValue(ai_EquipRowTab[r].slot[i].pic));
        picked = 1;
      }
    }
  }
  return picked;
}
/* 0x5bb2d0, whether a good fits the building class of a character (112 B): the character's building (+0x16c,
   0 when absent) gives its kind byte into the building-type records 0x7e3f30; their class byte must be 4 for the
   goods 0x172 / 0x174, 0x13 for 0x158 / 0x160 and 0x10 for 0x16e / 0x176; 1 otherwise */

int ai_GoodFitsBuilding(void *ch, int good) {
  AICHAR *chrec;
  AIBTYPE *type;
  AIBLD *bld;

  if (ch != 0 && (bld = (chrec = ch)->bld) != 0) {
    type = &ai_BTypesPtr[bld->type];
    if (((good == ob_SCHATTENDOLCH || good == ob_BOMBE) && type->kind != gt_DIEBESGILDE) ||
        ((good == ob_GROSSSCHWERT || good == ob_ARMBRUST) && type->kind != gt_STADTWACHE) ||
        ((good == ob_GIFTDOLCH || good == ob_TOPFGRANATE) && type->kind != gt_RAEUBERLAGER))
      return 0;
    return 1;
  }
  return 0;
}
/* unlinked, removed by /OPT:REF: the first user of "special\training" (lcdom's string after the equip rows'
   "$C%1N2 %i%%", before ai_EquipWindow's form; its first surviving user is ai_TrainingWindow): opens the
   training form centred */

int ai_OpenTrainingForm(void) {
  int win;

  win = d2_OpenForm(0, 0, "special\\training");
  d2_CentreViewWindows(win);
  return win;
}
/* 0x5bb350, the equip window "locations\diebesgilde\diebesgilde_equipment" of the building bld (the AUSRUESTEN /
   ub_STAENDER_WAFFEN plates of the thieves' guild and mercenary contacts): nothing when sv_CheckCharacterFlag
   refuses; the building's store (gm_Query kind 0x2a, else 0x116; none: text 0x19de) shows its goods list (a store
   0x116 or goods of type 0x11: ai_UpdateStoreGoods, type 5: ai_UpdateProdGoodsList) and ai_UpdateEquipRows the
   rows of the scene's fighters. A click on a row's frame hands the first goods picked in the first grid to its
   character (only a weapon, ai_FindWeaponRecord, else text 0x19dd; not when the character holds one, 0x19df;
   not when it does not fit the building, ai_GoodFitsBuilding, 0x19e0), then the first one of the second grid;
   goods picked from the rows and dropped on the list go back to the store. A right click puts the picked
   amounts back or closes the window; the row count shows on the scroll bar */

void ai_EquipWindow(AIBLD *bld) {
  int listShown;
  int bar;
  int win;
  int mask;
  int down;
  int up;
  int picked;
  int i;
  int k;
  AIOBJ *store;
  AIGOOD *g;
  AICHAR *ch;
  char count[0x100];

  listShown = 0;
  bar = -1;
  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  mask = (sv_FrameMask & 0x10000) ? 0x7d6c6 : 0x677c7;
  store = gm_Query(bld->objList, 2, 0, ob_LAGERFLAECHE, 6);
  if (store == 0) {
    store = gm_Query(bld->objList, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6);
    if (store == 0) {
      sv_MessageBox(
          (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_AUSRUESTUNG_KEIN_LAGER], 0);
      return;
    }
  }
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_equipment");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 3);
  io_PrintText(TXT_MN_DIEBESGILDE_AUSRUESTUNG_UEBERSCHRIFT);
  ai_EquipRowsInit(bld);
  d2_SetPointerSprite(0, 0);
  ai_InitProductionTables();
  d2_SetForm(win, 0);
  sv_OpenWindowFrame(d2_LastWindow, 0x72f, 0);
  sv_CreateScrollButtons(0x270, 0x15c, d2_LastWindow, d2_GetViewWin(win, 2),
                         0x78, &down, &up, &bar);
  d2_Objs_ptr[bar].font = 0x54;
  g = &ai_Goods[store->id];
  do {
    if (store->id == ob_LAGERFLAECHE_ALLGEMEIN || g->type == 0x11) {
      listShown = ai_UpdateStoreGoods(bld, store);
      ai_LayoutStoreGoods(win, 1, 1, bld, store);
    } else if (g->type == 5) {
      listShown = ai_UpdateProdGoodsList(bld, store);
      ai_LayoutProdGoodsList(win, 1, 1, bld);
    }
    if (d2_ClickId != -1 && listShown != 0) {
      /* a click on a row's frame: the picked goods go to its character */
      for (i = 0; i < 0x20; i++)
        if (ai_EquipRowTab[i].ch != 0 &&
            ai_EquipRowTab[i].frame == d2_PointerObj)
          goto clicked;
      goto rows;
    clicked:
      ch = ai_EquipRowTab[i].ch;
      if (ch != 0) {
        cm_BeginSendGroup();
        d2_EndInputEdit();
        for (k = 0; k < 16; k++) {
          if (ai_ProdGoods[k].check == -1 ||
              d2_GetObjValue(ai_ProdGoods[k].check) == 0)
            continue;
          if (ai_FindWeaponRecord(ai_ProdGoods[k].good) != 0) {
            if (cm_CharWeapon(ch)->id != 0) {
              /* the character holds a weapon already */
              sv_MessageBox(
                  (intptr_t)txt_Ptrs
                      [TXT_MN_DIEBESGILDE_AUSRUESTUNG_BEREITS_VORHANDEN],
                  4);
              continue;
            }
            if (ai_GoodFitsBuilding(ch, ai_ProdGoods[k].good) != 0) {
              cm_SendExSellObject(ch->netId, store->objId, ai_ProdGoods[k].good,
                                  1, ai_OwnPlayer, 0);
              d2_SetObjValue(ai_ProdGoods[k].check, 0, ai_ProdGoods[k].amount,
                             d2_GetObjValue(ai_ProdGoods[k].check) - 1, 0);
            } else {
              sv_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_MN_DIEBESGILDE_AUSRUESTUNG_FALSCHE_WAFFE],
                  4);
            }
          } else {
            sv_MessageBox(
                (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_AUSRUESTUNG_KEINE_WAFFE],
                0);
          }
          break;
        }
        for (k = 0; k < 8; k++) {
          if (ai_ProdGoods2[k].check == -1 ||
              d2_GetObjValue(ai_ProdGoods2[k].check) == 0)
            continue;
          if (ai_FindWeaponRecord(ai_ProdGoods2[k].good) != 0) {
            if (ai_GoodFitsBuilding(ch, ai_ProdGoods2[k].good) != 0) {
              cm_SendExSellObject(ch->netId, store->objId,
                                  ai_ProdGoods2[k].good, 1, ai_OwnPlayer, 0);
              d2_SetObjValue(ai_ProdGoods2[k].check, 0, ai_ProdGoods2[k].amount,
                             d2_GetObjValue(ai_ProdGoods2[k].check) - 1, 0);
            } else {
              sv_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_MN_DIEBESGILDE_AUSRUESTUNG_FALSCHE_WAFFE],
                  0);
            }
          } else {
            sv_MessageBox(
                (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_AUSRUESTUNG_KEINE_WAFFE],
                0);
          }
          break;
        }
        cm_EndSendGroup();
        while (cm_SendGroupState() == 0)
          sv_PumpNet();
        cm_UpdateHandObject(ch);
      }
    }
  rows:
    picked = ai_UpdateEquipRows(win, 2);
    if (d2_HitWindow == d2_Views_jzo5[win].wins[1] && picked != 0 && dm_L.lup != 0) {
      /* goods picked from the rows and dropped on the list go back to the store */
      cm_BeginSendGroup();
      for (i = 0; i < 0x20; i++) {
        if (ai_EquipRowTab[i].ch == 0)
          continue;
        for (k = 0; k < 6; k++)
          if (ai_EquipRowTab[i].slot[k].pic != -1 &&
              d2_GetObjValue(ai_EquipRowTab[i].slot[k].pic) != 0)
            cm_SendExSellObject(store->objId, ai_EquipRowTab[i].ch->netId,
                                ai_EquipRowTab[i].slot[k].obj, 1, ai_OwnPlayer,
                                0);
      }
      cm_EndSendGroup();
      while (cm_SendGroupState() == 0)
        sv_PumpNet();
      for (i = 0; i < 0x20; i++)
        if (ai_EquipRowTab[i].ch != 0)
          cm_UpdateHandObject(ai_EquipRowTab[i].ch);
    }
    itoa(lc_Settings.equipRowCount, count, 10);
    d2_SetObjText(bar, count);
    if (dm_L.rup != 0) {
      if (d2_CountPointerItems() == 0) {
        sv_PopRequest = 1;
      } else {
        /* put the picked amounts back */
        d2_ClearPointerItems();
        for (k = 0; k < 16; k++)
          if (ai_ProdGoods[k].check != -1 &&
              d2_GetObjValue(ai_ProdGoods[k].check) != 0)
            d2_SetObjValue(ai_ProdGoods[k].check, 0, ai_ProdGoods[k].amount, 0,
                           0);
        for (k = 0; k < 8; k++)
          if (ai_ProdGoods2[k].check != -1 &&
              d2_GetObjValue(ai_ProdGoods2[k].check) != 0)
            d2_SetObjValue(ai_ProdGoods2[k].check, 0, ai_ProdGoods2[k].amount,
                           0, 0);
        for (i = 0; i < 0x20; i++) {
          if (ai_EquipRowTab[i].ch == 0)
            continue;
          for (k = 0; k < 6; k++)
            if (ai_EquipRowTab[i].slot[k].pic != -1)
              d2_SetObjValue(ai_EquipRowTab[i].slot[k].pic, 0, 0, 0);
        }
      }
    }
  } while (sv_RunFrame(ai_EquipWindow, mask) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

typedef struct
    LCTRAINROW { /* 0xc bytes, a row of the training window (ai_TrainingWindow keeps three) */
  int pic;    /* 0x00, the training's picture (0x762 + the row), interactive */
  int frame;  /* 0x04, the row's frame picture 0x74c */
  int window; /* 0x08, the row's child window (font 0x54) */
} LCTRAINROW;

/* 0x5bb950, opens a row of the training window in win (ai_TrainingWindow, the rows 0 .. 2 with the pictures 0x762 ..
   0x764): the frame 0x74c at the row's height (0x78 per row), the picture beside it (interactive, style 3) and a
   child window right of it; returns the frame */

int ai_OpenTrainingRow(int n, int pic, LCTRAINROW *row, int win) {
  int y;

  y = n * 0x78;
  row->frame = d2_WinOpenPic(0, y, 0x74c, win);
  row->pic = d2_WinOpenPic(0xd, y + 5, pic, win);
  d2_Objs_ptr[row->pic].interactive = 1;
  d2_Objs_ptr[row->pic].style = 3;
  row->window = d2_CreateChildWindow(0x40, y, 0xcd, 0x57, 0x10, win);
  d2_WinsTbl[row->window].font = 0x54;
  return row->frame;
}
/* 0x5bba00, the training window "special\training" of the building bld (2368 B; the TRAINING plate, panel text
   0x1a46): three rows (ai_OpenTrainingRow, the pictures 0x762 .. 0x764) on the background "Training_DIEB" (the
   building classes 4 / 0x10) or "Training_SOLDAT", fading in over the first frames. The rows 0 / 1 train thieves of
   the classes 2 / 3 (the thief message 0x16, enabled by the rooms 0x35 / 0x34), the row 2 the characters of the
   event 0x6c (the class 4 needs the room 0x5d, the class 0x10 the room 0x5e); each row shows its count. A row
   clicked with characters selected sends them (sv_MoveToGroup, cm_SendLongMessage) up to three thieves in all
   (text 0x1a4a past it, 0x1a49 when none went); clicked without, it selects the row's characters */

void ai_TrainingWindow(AIBLD *bld) {
  int row; /* first the row 0's enable flag, then the row clicked */
  int n2;  /* first the row 1's enable flag, then the thieves of the class 2 */
  int win;
  int n3;
  int start;
  LCTRAINROW rows[3];
  __int64 elapsed;
  AIMSG msg;
  char text[0x800];
  AIBTYPE *type;
  int parent;
  int en2;
  int n6c;
  int i;
  int count;
  int cls;
  double alpha;
  AICHAR *ch;
  AIJOB *ev;

  type = &ai_BTypesPtr[bld->type];
  en2 = 0;
  n2 = 0;
  row = 0;
  win = d2_OpenForm(0, 0, "special\\training");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_OpenWindowFrame(d2_LastWindow, 0x72f, 0);
  d2_SetForm(win, 3);
  io_PrintText(TXT_MN_TRAINIEREN_UEBERSCHRIFT);
  sv_OpenPlayerBar(bld, 1);
  d2_SetForm(win, 2);
  parent = d2_LastWindow;
  ai_OpenTrainingRow(0, 0x762, &rows[0], parent);
  ai_OpenTrainingRow(1, 0x763, &rows[1], parent);
  ai_OpenTrainingRow(2, 0x764, &rows[2], parent);
  d2_SetForm(win, 1);
  if (type->kind == gt_DIEBESGILDE || type->kind == gt_RAEUBERLAGER)
    d2_SetBackgroundTexture("Training_DIEB", d2_LastWindowPtr->id);
  else
    d2_SetBackgroundTexture("Training_SOLDAT", d2_LastWindowPtr->id);
  d2_LastWindowPtr->alpha = 0;
  start = d3_Time;
  if (gm_Query(bld->objList, 2, 6, 0, ob_STROHPUPPE) != 0)
    row = 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_ZIELSCHEIBE) != 0)
    n2 = 1;
  if (type->kind == gt_DIEBESGILDE) {
    if (gm_Query(bld->objList, 2, 6, 0, ob_INNENRAUM_BRUNNEN) != 0)
      en2 = 1;
  } else if (type->kind == gt_RAEUBERLAGER) {
    if (gm_Query(bld->objList, 2, 6, 0, ob_HEILBRUNNEN) != 0)
      en2 = 1;
  } else {
    en2 = 1;
  }
  if (row != 0)
    d2_SetObjEnabled(rows[0].pic, 1);
  else
    d2_SetObjEnabled(rows[0].pic, 0);
  if (n2 != 0)
    d2_SetObjEnabled(rows[1].pic, 1);
  else
    d2_SetObjEnabled(rows[1].pic, 0);
  if (en2 != 0)
    d2_SetObjEnabled(rows[2].pic, 1);
  else
    d2_SetObjEnabled(rows[2].pic, 0);
  do {
    d2_SetForm(win, 1);
    elapsed = (unsigned)(d3_Time - start);
    alpha = elapsed * 0.0013333333333333333;
    d2_LastWindowPtr->alpha = (float)(alpha < 0.4 ? alpha : 0.4);
    if (dm_L.rup != 0) {
      if (d2_CountPointerItems() == 0)
        sv_PopRequest = 1;
      else
        sv_ClearSelection();
    }
    /* the thieves of the classes 2 / 3 and the characters of the event 0x6c on their way */
    n2 = 0;
    n3 = 0;
    for (ev = he_FindEvent(2, 0, HE_SPIELER_TRAINIEREN, 3, bld->id); ev != 0;
         ev = he_NextEvent()) {
      if (ev->thiefClass == 2)
        n2++;
      else if (ev->thiefClass == 3)
        n3++;
    }
    n6c = 0;
    for (ev = he_FindEvent(2, 0, HE_HEILEN, 3, bld->id); ev != 0;
         ev = he_NextEvent())
      n6c++;
    d2_LastWindow = rows[0].window;
    io_PrintText((intptr_t)"$C %i %ii %1s$A %1S", n2, 0x51e,
                 TXT_MN_TRAINIEREN_TRAINIEREN, TXT_TALENTE + 2);
    d2_LastWindow = rows[1].window;
    io_PrintText((intptr_t)"$C %i %ii %1s$A %1S", n3, 0x51e,
                 TXT_MN_TRAINIEREN_TRAINIEREN, TXT_TALENTE + 3);
    d2_LastWindow = rows[2].window;
    io_PrintText((intptr_t)"$C %i %ii %1s", n6c, 0x51e,
                 TXT_MN_TRAINIEREN_HEILEN);
    if (d2_ClickId != -1 && d2_CountPointerItems() != 0) {
      /* a row clicked with characters selected: send them */
      for (row = 0; row < 3; row++) {
        if (rows[row].pic == -1 || d2_PointerObj != rows[row].pic)
          continue;
        count = n3 + n2;
        if (row != 0 && row != 1) {
          for (i = 0; i < 0x300; i++) {
            if (count >= 3)
              break;
            if (ai_Chars[i].selected == 0)
              continue;
            msg.type = HE_HEILEN;
            msg.to = ai_Chars[bld->owner].netId;
            msg.fromId = bld->id;
            msg.time = ai_Time_rec;
            msg.flags = 1;
            msg.arg[0] = ai_Chars[i].netId;
            if (sv_PanelShown != 0 && sv_PanelShown->type != ob_AUSSEN_RAUM)
              msg.arg[6] = sv_PanelShown->objId;
            else
              msg.arg[6] = -1;
            sv_MoveToGroup(bld, 0, ai_Chars[i].id, 0);
            cm_SendLongMessage(&msg);
            count++;
          }
        } else {
          for (i = 0; i < 0x300; i++) {
            if (ai_Chars[i].selected == 0)
              continue;
            memset(&msg, 0, sizeof(msg));
            if (ai_Chars[i].job != 0 && ai_Chars[i].job->kind == HE_SPIELER_TRAINIEREN)
              count--;
            if (count >= 3) {
              count = 4;
              break;
            }
            msg.type = HE_SPIELER_TRAINIEREN;
            msg.flags = 1;
            msg.to = ai_Chars[ai_PlayerId].netId;
            msg.fromId = bld->id;
            msg.time = ai_Time_rec;
            if (sv_PanelShown != 0)
              msg.arg[2] = sv_PanelShown->objId;
            else
              msg.arg[2] = -1;
            msg.arg[1] = ai_Chars[i].netId;
            if (row != 0)
              msg.thiefClass = 3;
            else
              msg.thiefClass = 2;
            sv_MoveToGroup(bld, 0, ai_Chars[i].id, 0);
            cm_SendLongMessage(&msg);
            count++;
          }
        }
        if (count != 0) {
          snd_PlayFavourComment();
          sv_ClearSelection();
          if (count > 3) {
            txt_Format(text, TXT_MN_TRAINIEREN_ZUVIELE, 3);
            sv_MessageBox((intptr_t)text, 0);
          }
          break;
        }
        sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_TRAINIEREN_NIEMAND_SELEKTIERT],
                      0);
      }
    } else if (d2_ClickId != -1 && d2_CountPointerItems() == 0) {
      /* a row clicked without a selection: select its characters */
      for (row = 0; row < 3; row++) {
        if (rows[row].pic != -1 && d2_PointerObj == rows[row].pic) {
          if (row != 2) {
            cls = (row != 0) + 2;
            for (ev = he_FindEvent(2, 0, HE_SPIELER_TRAINIEREN, 3, bld->id); ev != 0;
                 ev = he_NextEvent()) {
              if (ev->thiefClass == cls && (ch = gm_FindChar(ev->thief)) != 0)
                ch->selected = 1;
            }
          } else {
            for (ev = he_FindEvent(2, 0, HE_HEILEN, 3, bld->id); ev != 0;
                 ev = he_NextEvent()) {
              if ((ch = gm_FindChar(ev->ownerCh)) != 0)
                ch->selected = 1;
            }
          }
          break;
        }
      }
    }
  } while (sv_RunFrame(ai_TrainingWindow, 0x677c7) != 0);
  sv_ClosePlayerBar();
  d2_CloseView(win);
  sv_CameraFollow();
  sv_ClearSelection();
}
/* 0x5bc0f0, the release of the picture 0x6f26ac (32 B): 0x478fc0 frees it, the id is reset */

void ai_FreePicture(void) {
#ifdef REGUILD_TARGET_tl /* tl:0x5a9f30: the map picture is a shape (ai_LoadTownMap) */
  if (rt_MapSurface != 0) {
    d2_FreeShape((struct D2SHP *)rt_MapSurface, 0);
    rt_MapSurface = 0;
  }
#else
  if (rt_MapSurface != 0)
    d2_FreeSurface(rt_MapSurface);
  rt_MapSurface = 0;
#endif
}
/* 0x5bc110, the coat of arms choice "misc\choosewappen" (ai_GameFrame, when a relative of the player took the
   player's crest): the eight crests 0x59a .. 0x5a1 as a radio group, each disabled while another player character
   (kind 5 .. 7) bears it (AICHAR.ref54); the OK button (text 0x7f) is enabled with a crest picked. OK sets the
   player's crest (cm field block on ref54) and, when no other player character bears it, closes the window and
   sends the system message 0xd with the player's id */

void ai_ChooseCoatOfArms(void) {
  int ok;
  int group;
  int value;
  int win;
  int arms[8];
  int msg[0x1f];
  int i;
  int k;
  int taken;
  int slot;
  int c;
  AICHAR *ch;

  win = d2_OpenForm(0, 0, "misc\\choosewappen");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_NET_WAPPEN);
  d2_SetForm(win, 2);
  group = d2_CreateRadioGroup(0);
  for (i = 0; i < 8; i++) {
    arms[i] = d2_WinOpenPic(i * 0x30 + 0xa, 0x78, i + 0x59a, d2_LastWindow);
    d2_RadioAdd(group, arms[i]);
  }
  /* the crests other player characters bear (the original counts the crest down against the button up) */
  for (i = 0; i < 8; i++) {
    for (c = 0; c < 0x300; c++) {
      if (ai_Chars[c].id != 0xffff && ai_Chars[c].ref54 == 0x59a - i &&
          ai_Chars[c].id != ai_PlayerId &&
          (ai_Chars[c].kind == 6 || ai_Chars[c].kind == 7 ||
           ai_Chars[c].kind == 5))
        d2_SetObjEnabled(arms[i], 0);
    }
  }
  d2_SetForm(win, 3);
  ok = d2_GetWinObj(win, 3, io_PrintText(TXT_BUTTON_UEBERNEHMEN));
  d2_arRadios[group].sel = -1;
  sv_ResetScreenClip();
  do {
    for (i = 0; i < 8; i++) {
      d2_SetObjEnabled(arms[i], 1);
      for (c = 0; c < 0x300; c++) {
        if (ai_Chars[c].id != 0xffff && ai_Chars[c].ref54 == i + 0x59a &&
            ai_Chars[c].id != ai_PlayerId &&
            (ai_Chars[c].kind == 6 || ai_Chars[c].kind == 7 ||
             ai_Chars[c].kind == 5))
          d2_SetObjEnabled(arms[i], 0);
      }
    }
    if (d2_arRadios[group].sel != -1)
      d2_SetObjEnabled(ok, 1);
    else
      d2_SetObjEnabled(ok, 0);
    if (d2_ClickId == D2CLICK_TEXT && d2_arRadios[group].sel != -1) {
      ch = &ai_Chars[ai_PlayerId];
      value = d2_arRadios[group].sel + 0x59a;
      taken = 0;
      cm_BeginFieldBlock(ch, ch->netId);
      cm_AddFieldValue(
          4, 1, (unsigned short)((char *)&ch->ref54 - cm_FieldObject), &value);
      slot = cm_SendFieldValues();
      while (cm_GetSlotState(slot) == 0)
        sv_PumpNet();
      for (k = 0; k < 8; k++) {
        for (c = 0; c < 0x300; c++) {
          if (ai_Chars[c].id != 0xffff &&
              ai_Chars[c].ref54 == d2_arRadios[group].sel + 0x59a &&
              ai_Chars[c].id != ai_PlayerId &&
              (ai_Chars[c].kind == 6 || ai_Chars[c].kind == 7 ||
               ai_Chars[c].kind == 5))
            taken = 1;
        }
      }
      if (taken == 0) {
        sv_PopRequest = 1;
        memset(msg, 0, sizeof(msg));
        msg[0] = ai_PlayerId;
        cm_SendExSysMessage(0xd, msg);
      }
    }
  } while (sv_RunFrame(ai_ChooseCoatOfArms, 0x677c7) != 0);
  d2_RadioClear(group);
  d2_CloseView(win);
}

/* 0x5bc420, opens the money page "Panel\geld_info_2" of the player stats panel (ai_PlayerStatsPanel's first
   entry): the captions 0x1f3e / 0x1f3f / 0x1f40, the player's currencies (ai_FillExchangeRows of the inventory
   into ai_StatsMoneyRows_arr) and the player's loans (gm_CreditEvents, the text 0x18cb at nine) as rows of a frame
   0x75a and a child window with the text 0x1f41 (the bank, the amount, the interest, the due date) under scroll
   buttons; returns the form */

int ai_OpenMoneyInfoPage(void) {
  int rowW;
  int down;
  int n;
  int up;
  int bar;
  AIJOB *loans[9];
  CREDITLISTROW rows[9];
  int win;
  int i;
  char *bank;

  up = -1;
  down = -1;
  bar = -1;
  for (i = 0; i < 16; i++) {
    ai_StatsMoneyRows_arr[i].icon = -1;
    ai_StatsMoneyRows_arr[i].good = 0;
  }
  for (i = 0; i < 9; i++) {
    rows[i].child = -1;
    rows[i].pic = -1;
    rows[i].loan = 0;
  }
  win = d2_OpenForm(0, 0, "Panel\\geld_info_2");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 2);
  io_PrintText(TXT_GELDINFO_UEBERSCHRIFT);
  d2_SetForm(win, 4);
  io_PrintText(TXT_GELDINFO_UEBERSCHRIFT + 1);
  d2_SetForm(win, 5);
  io_PrintText(TXT_GELDINFO_UEBERSCHRIFT + 2);
  d2_SetForm(win, 1);
  ai_FillExchangeRows(ai_Chars[ai_PlayerId].inventory, ai_StatsMoneyRows_arr, win,
                      1, 0);
  for (i = 0; i < 9; i++) {
    if (rows[i].child != -1) {
      d2_RemoveWindow(rows[i].child);
      d2_RemoveObj(rows[i].pic);
      rows[i].child = -1;
      rows[i].pic = -1;
      rows[i].loan = 0;
    }
  }
  gm_CreditEvents(ai_PlayerId, 0, loans);
  n = gm_CreditEvents(ai_PlayerId, 0, loans);
  d2_SetForm(win, 3);
  io_PrintText((intptr_t)"$C");
  if (n >= 9)
    io_PrintText(TXT_MN_KREDITE_NEHMER_EINLEITUNG + 1);
  rowW = d2_Pics[0x75a].w;
  d2_SetForm(win, 0);
  sv_CreateScrollButtons(0x215, 0x16b, d2_LastWindow, d2_GetViewWin(win, 3),
                         0x6a, &down, &up, &bar);
  for (i = 0; i < n; i++) {
    d2_SetForm(win, 3);
    rows[i].pic = d2_WinOpenPic((d2_LastWindowPtr->w - rowW) >> 1, i * 0x6a,
                                0x75a, d2_LastWindow);
    rows[i].child =
        d2_CreateChildWindow((d2_LastWindowPtr->w - rowW) >> 1, i * 0x6a + 4,
                             rowW, 0x62, 0x10, d2_LastWindow);
    rows[i].loan = loans[i];
    d2_WinsTbl[rows[i].child].font = 0x56;
    d2_WinsTbl[rows[i].child].ml = 0x10;
    bank = (char *)gm_FindBuildingById(rows[i].loan->bldId);
    if (bank != 0)
      io_PrintText(TXT_GELDINFO_KREDITE, bank, rows[i].loan->loanAmount,
                   rows[i].loan->loanInterest, &rows[i].loan->loanDue);
  }
  return win;
}

/* 0x5bc6d0, opens the building list page "panel\geb_liste_2" of the player stats panel (its second entry): the
   caption 0xb2, the player's rows (ai_ShowBuildingRows into ai_StatsBldgRows, their count in ai_StatsBldCount) under
   scroll buttons; returns the form */

int ai_OpenBuildingListPage(void) {
  int bar;
  int up;
  int down;
  int win;
  AICHAR *ch;

  ch = &ai_Chars[ai_PlayerId];
  win = d2_OpenForm(0, 0, "panel\\geb_liste_2");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 15);
  d2_SetForm(win, 2);
  ai_StatsBldCount = ai_ShowBuildingRows(ch, 0x80, ai_StatsBldgRows);
  d2_SetForm(win, 0);
  sv_CreateScrollButtons(0x206, 0x167, d2_LastWindow, d2_GetViewWin(win, 2),
                         0x40, &down, &up, &bar);
  return win;
}
/* 0x5bc790, the building detail window "panel\player_stats_geb_detail" (a row of the stats panel's building page
   clicked): the building's name, its level (text 0xa3) and the lines of its balance (gm_BuildingBalance) that are
   not zero: 0xa4, 0xa5, the master's wage 0xa6 (with the first job's name), the title wages 0xa7, then
   0xa8 .. 0xad, the round sum 0xae (0xb3 for the building classes 4 / 0x10 / 0x13), 0xaf, and the result as a
   profit 0xb0 or a loss 0xb1; it stays until a right click */

void ai_BuildingDetailWindow(AIBLD *bld) {
  int balance[0x15];
  AIBTYPE *type;
  int win;

  type = &ai_BTypesPtr[bld->type];
  win = d2_OpenForm(0x3c, 0, "panel\\player_stats_geb_detail");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  io_PrintText((intptr_t)"$[%1G$]", bld);
  d2_SetForm(win, 1);
  gm_BuildingClass(bld->type);
  gm_BuildingBalance(bld, ai_PlayerId, balance);
  io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG, gm_BuildingLevel(bld));
  if (balance[0] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 1, balance[0]);
  if (balance[2] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 2, balance[2]);
  if (balance[6] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 3,
                 type->jobs[0] + TXT_BERUFE_MAENNLICH, balance[6]);
  if (balance[4] + balance[5] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 4, balance[4] + balance[5]);
  if (balance[8] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 5, balance[8]);
  if (balance[0xc] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 6, balance[0xc]);
  if (balance[0xf] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 7, balance[0xf]);
  if (balance[0xd] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 8, balance[0xd]);
  if (balance[0xe] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 9, balance[0xe]);
  if (balance[0x13] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 10, balance[0x13]);
  if (balance[0x12] != 0) {
    if (type->kind == gt_DIEBESGILDE || type->kind == gt_RAEUBERLAGER || type->kind == gt_STADTWACHE)
      io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 16, balance[0x12]);
    else
      io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 11, balance[0x12]);
  }
  if (balance[1] != 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 12, balance[1]);
  if (balance[0x14] > 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 13, balance[0x14]);
  else if (balance[0x14] < 0)
    io_PrintText(TXT_M_VERSCHIEDENE_ABRECHNUNG + 14,
                 balance[0x14] + balance[0x12]);
  while (sv_RunFrame(ai_BuildingDetailWindow, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  d2_CloseView(win);
}

/* 0x5bc9c0, opens the master list page "panel\meister_liste_2" of the player stats panel (its third entry): the
   captions 0x1934 / 0x1935 / 0x1936 and per building of the player (gm_BuildQuery(1, 4, id)) whose master is not
   the player a row of ai_MasterRows: the type's picture, the type and name ("%s~ %s"), the master's budget ("%T")
   and an input box 1000 .. 9000 on the building's budget; returns the form, or -1 (closed) without rows */

int ai_OpenMasterListPage(void) {
  int count;
  AICHAR *master;
  char text[0x100];
  int i;
  AIBLD *bld;
  int win;

  count = 0;
  win = d2_OpenForm(0, 0, "panel\\meister_liste_2");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_MEISTERBRIEF_NEW0);
  for (i = 0; i < 0x80; i++) {
    ai_MasterRows[i].pic = -1;
    ai_MasterRows[i].input = -1;
    ai_MasterRows[i].budgetText = -1;
    ai_MasterRows[i].nameText = -1;
    ai_MasterRows[i].budget = 0;
  }
  d2_SetForm(win, 0);
  sv_CreateScrollButtons(0x206, 0x167, d2_LastWindow, d2_GetViewWin(win, 2),
                         0x3e, &ai_MasterDown, &ai_MasterUp, &ai_MasterBar);
  d2_WinsTbl[d2_LastWindow].btnup = -1;
  d2_WinsTbl[d2_LastWindow].btndown = -1;
  d2_SetForm(win, 3);
  io_PrintText(TXT_MN_MEISTERBRIEF_NEW1);
  d2_SetForm(win, 4);
  io_PrintText(TXT_MN_MEISTERBRIEF_NEW2);
  d2_SetForm(win, 2);
  bld = gm_BuildQuery(1, 4, ai_PlayerId);
  if (bld != 0) {
    do {
      master = gm_FindCharacterByMaster(bld);
      if (master != 0 && master->id != ai_PlayerId) {
        d2_SetForm(win, 2);
        ai_MasterRows[count].pic =
            d2_WinOpenPic(0, count * 0x3e, bld->type + 0x427, d2_LastWindow);
        txt_Format(text, (intptr_t)"%s~ %s",
                   bld->type * 14 + TXT_GEB_KEIN_GEBAEUDE_NAME, bld->name);
        ai_MasterRows[count].nameText =
            d2_CreateWinText(0x40, count * 0x3e + 8, text, d2_LastWindow);
        d2_Objs_ptr[ai_MasterRows[count].nameText].w = 0xa0;
        d2_SetObjFont(ai_MasterRows[count].nameText, 0x54);
        txt_Format(text, (intptr_t)"%T", master->budget);
        ai_MasterRows[count].budgetText =
            d2_CreateWinText(0x180, count * 0x3e + 0x14, text, d2_LastWindow);
        ai_MasterRows[count].input = d2_WinOpenInput(
            0xea, count * 0x3e + 0x14, 0x40, 0x40, 0x82, d2_LastWindow);
        d2_SetObjValue(ai_MasterRows[count].input, 1000, 9000,
                       gm_ConvertMoney(bld->budget, ai_OwnPlayer));
        ai_MasterRows[count].budget =
            d2_GetObjValue(ai_MasterRows[count].input);
        ai_MasterRows[count].bld = bld;
        count++;
      }
    } while ((bld = gm_BuildNext()) != 0);
  }
  if (count == 0) {
    d2_CloseView(win);
    return -1;
  }
  return win;
}

/* 0x5bcc70, the player stats panel "Panel\player_stats" (1000 B, run by ai_RunAllows(0x800), campaign step 0x13):
   the button row of the texts 0x3fdd .. 0x3fdf over its three pages, the money page (ai_OpenMoneyInfoPage), the
   building list page (ai_OpenBuildingListPage) and the master list page (ai_OpenMasterListPage, its button off
   without masters) in a radio group that starts on the page picked last (ai_StatsPage). Per frame: shows the
   picked page, refills the money rows, opens the building detail window for a clicked building row, scrolls the
   master list by its buttons and sends a changed master budget input to the building (AIBLD.budget, in the
   player's money: gm_PlayerFactor) and the change to its master (AICHAR.budget) */
void ai_PlayerStatsPanel(void) {
  int out[3];
  int value;
  int win;
  int moneyPage;
  /* @original: the dead -1 defaults of bldPage and radio emit no code; they move VC6's first-reference
     keys so that win's split piece is reloaded (and packed) before the d2_arRadios offset after the master
     loop, as in the original */
  int bldPage = -1;
  int masterPage;
  int radio = -1;
  int i;
  int down;
  int list;
  AICHAR *master;

  if (ai_RunAllows(0x800) == 0)
    return;
  ai_CampaignStep(0x13, 0, 0, 0);
  win = d2_OpenForm(0, 0, "Panel\\player_stats");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 3);
  sv_ButtonRow(d2_LastWindow, 0, out, 3,
               txt_Ptrs[TXT_MEISTER_UEBERSICHT_BUTTONS],
               txt_Ptrs[TXT_MEISTER_UEBERSICHT_BUTTONS + 1],
               txt_Ptrs[TXT_MEISTER_UEBERSICHT_BUTTONS + 2]);
  moneyPage = ai_OpenMoneyInfoPage();
  bldPage = ai_OpenBuildingListPage();
  masterPage = ai_OpenMasterListPage();
  radio = d2_CreateRadioGroup(3, out[0], out[1], out[2]);
  d2_arRadios[radio].flags |= 1;
  d2_RadioSelect(radio, ai_StatsPage);
  if (masterPage == -1)
    d2_SetObjEnabled(out[2], 0);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_arRadios[radio].sel == 0) {
      d2_SetViewEnabled(moneyPage, 1);
      d2_SetViewEnabled(bldPage, 0);
      d2_SetViewEnabled(masterPage, 0);
    } else if (d2_arRadios[radio].sel == 1) {
      d2_SetViewEnabled(bldPage, 1);
      d2_SetViewEnabled(moneyPage, 0);
      d2_SetViewEnabled(masterPage, 0);
    } else if (d2_arRadios[radio].sel == 2) {
      d2_SetViewEnabled(masterPage, 1);
      d2_SetViewEnabled(bldPage, 0);
      d2_SetViewEnabled(moneyPage, 0);
    }
    if (moneyPage != -1) {
      d2_SetForm(moneyPage, 1);
      ai_FillExchangeRows(ai_Chars[ai_PlayerId].inventory, ai_StatsMoneyRows_arr,
                          moneyPage, 1, 0);
    }
    if (bldPage != -1 && d2_ClickId != -1) {
      for (i = 0; i < ai_StatsBldCount; i++) {
        if (d2_PointerObj == ai_StatsBldgRows[i]) {
          d2_EnableViewObjects(win, 0);
          ai_BuildingDetailWindow(d2_Objs_ptr[d2_PointerObj].user);
          d2_EnableViewObjects(win, 1);
          break;
        }
      }
    }
    if (masterPage != -1) {
      d2_SetForm(masterPage, 0);
      if (d2_ClickId != -1) {
        down = d2_GetViewWin(masterPage, 3);
        list = d2_GetViewWin(masterPage, 2);
        if (d2_PointerObj == ai_MasterDown) {
          d2_ScrollWindowBy(0, 0x3e, down);
          d2_ScrollWindowBy(0, 0x3e, list);
        } else if (d2_PointerObj == ai_MasterUp) {
          d2_ScrollWindowBy(0, -0x3e, down);
          d2_ScrollWindowBy(0, -0x3e, list);
        }
      }
      for (i = 0; i < 0x80; i++) {
        if (ai_MasterRows[i].input != -1 &&
            ai_MasterRows[i].budget != d2_GetObjValue(ai_MasterRows[i].input)) {
          value = gm_PlayerFactor(d2_GetObjValue(ai_MasterRows[i].input),
                                  ai_OwnPlayer);
          cm_BeginFieldBlock(ai_MasterRows[i].bld, ai_MasterRows[i].bld->id);
          cm_AddFieldDelta(
              4, 1,
              (unsigned short)((char *)&ai_MasterRows[i].bld->budget -
                               cm_FieldObject),
              &value);
          cm_SendFieldDeltas();
          master = gm_FindCharacterByMaster(ai_MasterRows[i].bld);
          value -= ai_MasterRows[i].bld->budget;
          cm_BeginFieldBlock(master, master->netId);
          cm_AddFieldValues(4, 1, (char *)&master->budget - cm_FieldObject,
                            &value);
          cm_SendFieldDeltas();
          ai_MasterRows[i].budget = d2_GetObjValue(ai_MasterRows[i].input);
        }
      }
    }
  } while (sv_RunFrame(ai_PlayerStatsPanel, 0x657c7) != 0);
  ai_StatsPage = d2_arRadios[radio].sel;
  d2_RadioClear(radio);
  d2_CloseView(win);
  if (moneyPage != -1)
    d2_CloseView(moneyPage);
  if (bldPage != -1)
    d2_CloseView(bldPage);
  if (masterPage != -1)
    d2_CloseView(masterPage);
  ai_CampaignStep(0x13, 0, 1, 0);
}

/* the use callbacks of the Domizil table (lcamt.c defines them; prototypes here until lcamt.h can carry the
   AICHAR / G8USE views) */
int ai_UseGoodAddMoney(AICHAR *ch, G8USE *use);
int ai_UseGoodHeal(AICHAR *ch, G8USE *use);
int ai_UseGoodInfectOwner(AICHAR *ch, G8USE *use);
int ai_UseGoodSendHome(AICHAR *ch, G8USE *use);
int ai_UseGoodWeakenSkills(AICHAR *ch, G8USE *use);
int ai_UseGoodWeakenSkills2(AICHAR *ch, G8USE *use);
int ai_UseGoodCureAilment(AICHAR *ch, G8USE *use);
int ai_UseGoodHalveWorkerValue(AICHAR *ch, G8USE *use);
int ai_TrialStep1(AICHAR *ch, G8USE *use);
int ai_TrialStep3(AICHAR *ch, G8USE *use);
int ai_TrialStep4(AICHAR *ch, G8USE *use);
int ai_UseGoodRaiseRelation(AICHAR *ch, G8USE *use);
int ai_QuarrelCallback(AICHAR *ch, G8USE *req);
int ai_UseGoodTrialStep(AICHAR *ch, G8USE *use);
int ai_UseGoodLowerOfficialRelations(AICHAR *ch, G8USE *use);
int ai_UseGoodTwoTrialSteps(AICHAR *ch, G8USE *use);
int ai_UseGoodCharmOtherSex(AICHAR *ch, G8USE *use);
int ai_UseGoodSowDiscord(AICHAR *ch, G8USE *use);
int ai_UseGoodTributeClaim(AICHAR *ch, G8USE *use);
int ai_UseGoodNoEffect(
    AICHAR *ch,
    G8USE *
        use); /* the unlinked use callback of good 0x17c at the end (ai_AlwaysTrue in the exe) */
int ai_UseGoodDrainActionPoints(AICHAR *ch, G8USE *use);
int ai_UseGoodDrainSkill(AICHAR *ch, G8USE *use);
int ai_UseGoodHarmBuilding(AICHAR *ch, G8USE *use);
int ai_UseGoodSpoilStock(AICHAR *ch, G8USE *use);
int ai_UseGoodCharmOfficials(AICHAR *ch, G8USE *use);
int ai_UsePayGood(AICHAR *ch, G8USE *use);
int ai_UseGoodDrainActionPoints8(AICHAR *ch, G8USE *use);
int ai_UseGoodHoldRound(AICHAR *ch, G8USE *use);
int ai_UseGoodCharmPartner(AICHAR *ch, G8USE *use);
int ai_UseGoodWeakenSkills3(AICHAR *ch, G8USE *use);
int ai_UseGoodFrameChar(AICHAR *ch, G8USE *use);
int ai_UseGoodFrameChar2(AICHAR *ch, G8USE *use);
int ai_UseGoodHeatBuilding(AICHAR *ch, G8USE *use);
int ai_UseEventGood(AICHAR *ch, G8USE *use);
int ai_UseGoodStaffBonus(AICHAR *ch, G8USE *use);
int ai_UseGoodPettyLoss(AICHAR *ch, G8USE *use);
int ai_UseGoodSkillBonus(AICHAR *ch, G8USE *use);
int ai_UseGoodDistrust(AICHAR *ch, G8USE *use);
/* the unit's data in the original's order: .rdata gm_SpecialItemGroups 0x5eed94 and its count (this object's named
   constants, after lc.c's literals 52.0f / 0.435f / 0.48f; its literal 128.0 follows), .data ai_ChildWindowId 0x62c418
   (the first of the block, after lc.c's strings) .. "panel\useobj", .bss 0x6f2f60 .. 0x6f2f84 and the common rows */
/* clang-format off */
const G7GRP gm_SpecialItemGroups[3] = {
    {gb_STEINBRUCH, {ob_ZIEGEL, ob_GRANIT, ob_SCHIEFER, 0, 0, 0, 0, 0, 0, 0}},
    {gb_MINE, {ob_EISEN, ob_SILBER, ob_GOLD, ob_EDELSTEIN, 0, 0, 0, 0, 0, 0}},
    {gb_WALDSTUECK, {ob_KIEFERNBRETT, ob_BUCHENBRETT, ob_EICHENBRETT, 0, 0, 0, 0, 0, 0, 0}}
}; /* 0x5eed94, the item groups of the building kinds gb_STEINBRUCH, gb_MINE and gb_WALDSTUECK (3 x 0x15 bytes; lc.c's ai_FindItemGroup walks them to 0x5eedd3) */
/* clang-format on */
const int gm_SpecialItemGroupCount =
    3; /* 0x5eedd4, the number of gm_SpecialItemGroups; no reader in the surviving code (ai_FindItemGroup compares to the end address). Name a guess from the value and the place */
int ai_ChildWindowId =
    -1; /* 0x62c418, the child window ai_OpenInventoryWindow creates (d2_CreateChildWindow over its character list), -1: none; ai_CloseChildWindow removes it, the transport window and ai_InventoryPanel compare it with the clicked id */
/* clang-format off */
G9DOMIZIL ai_DomizilTable[0x42] = {  /* 0x62c420, the 0x42 entries of 0x1c: id +0, minutes +4, law +8, weight +0xc, mask +0x10, use +0x14, rank +0x18; ai_FindUsableGood / ai_FindUsableGoodIndex walk it to the id 0, lc_UpdateGoodsReserves counts the minutes down and ai_UseGood calls the use callback and prints the rank text */
    { ob_SILBERRING, 4320, -1, 2.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_SILBERRING_ERKLAERUNG, { 1, 0 } },
    { ob_SILBERKETTE, 4320, -1, 3.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_SILBERKETTE_ERKLAERUNG, { 2, 0 } },
    { ob_GOLDKETTE, 4320, -1, 4.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_GOLDKETTE_ERKLAERUNG, { 3, 0 } },
    { ob_GUERTEL_DER_METAPHYSIK, 4320, -1, 4.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_GUERTEL_DER_METAPHYSIK_ERKLAERUNG, { 3, 0 } },
    { ob_GEHSTOCK, 5760, -1, 3.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_GEHSTOCK_ERKLAERUNG, { 1, 0 } },
    { ob_SCHUTZKREUZ, 4320, -1, 2.5f, 0x00000000, ai_UseGoodTributeClaim, TXT_OBJ_ANWENDUNG_SCHUTZKREUZ_ERKLAERUNG, { 1, 0 } },
    { ob_KAMM, 7200, -1, 2.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_KAMM_ERKLAERUNG, { 2, 0 } },
    { ob_STAB_DES_EDELMANNS, 5760, -1, 2.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_STAB_DES_EDELMANNS_ERKLAERUNG, { 3, 0 } },
    { ob_SCHLEIFSTEIN, 0, -1, 2.0f, 0x00000001, ai_UseGoodHalveWorkerValue, TXT_OBJ_ANWENDUNG_SCHLEIFSTEIN_ERKLAERUNG, { 1, 0 } },
    { ob_STEINKREISEL, 0, -1, 1.0f, 0x00000002, ai_TrialStep1, TXT_OBJ_ANWENDUNG_STEINKREISEL_ERKLAERUNG, { 1, 0 } },
    { ob_STEINSOLDAT, 0, -1, 1.0f, 0x00000004, ai_TrialStep3, TXT_OBJ_ANWENDUNG_STEINSOLDAT_ERKLAERUNG, { 2, 0 } },
    { ob_SCHIEFERTAFEL, 0, -1, 1.0f, 0x00000008, ai_TrialStep4, TXT_OBJ_ANWENDUNG_SCHIEFERTAFEL_ERKLAERUNG, { 2, 0 } },
    { ob_DIAMANT, 4320, -1, 5.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_DIAMANT_ERKLAERUNG, { 3, 0 } },
    { ob_GLUECKSSTEIN, 1440, -1, 1.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_GLUECKSSTEIN_ERKLAERUNG, { 3, 0 } },
    { ob_GEDICHT, 0, -1, 2.0f, 0x00000010, ai_UseGoodRaiseRelation, TXT_OBJ_ANWENDUNG_GEDICHT_ERKLAERUNG, { 1, 0 } },
    { ob_HASSTIRADE, 0, 3, 6.0f, 0x00000020, ai_QuarrelCallback, TXT_OBJ_ANWENDUNG_HASSTIRADE_ERKLAERUNG, { 2, 0 } },
    { ob_UEBER_TALENTE_I, 0, -1, 2.5f, 0x00000040, ai_UseGoodTrialStep, TXT_OBJ_ANWENDUNG_UEBER_TALENTE_I_ERKLAERUNG, { 1, 0 } },
    { ob_BRIEF_AUS_ROM, 0, 3, 3.5f, 0x00000080, ai_UseGoodLowerOfficialRelations, TXT_OBJ_ANWENDUNG_BRIEF_AUS_ROM_ERKLAERUNG, { 2, 0 } },
    { ob_LAGERPLAN, 4320, -1, 3.0f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_LAGERPLAN_ERKLAERUNG, { 3, 0 } },
    { ob_UEBER_TALENTE_II, 0, -1, 3.8f, 0x00000100, ai_UseGoodTwoTrialSteps, TXT_OBJ_ANWENDUNG_UEBER_TALENTE_II_ERKLAERUNG, { 3, 0 } },
    { ob_DARTAGNANS_DUFT, 1440, 17, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_DARTAGNANS_DUFT_ERKLAERUNG, { 2, 0 } },
    { ob_BLUME_DER_ZWIETRACHT, 0, 17, 2.0f, 0x00040000, ai_UseGoodSowDiscord, TXT_OBJ_ANWENDUNG_BLUME_DER_ZWIETRACHT_ERKLAERUNG, { 1, 0 } },
    { ob_MOSCHUSDUFT, 0, 17, 1.5f, 0x00000200, ai_UseGoodCharmOtherSex, TXT_OBJ_ANWENDUNG_MOSCHUSDUFT_ERKLAERUNG, { 2, 0 } },
    { ob_HEILGENDUFT, 1440, 17, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_HEILIGENDUFT_ERKLAERUNG, { 3, 0 } },
    { ob_AUSDAUERTRANK, 0, 18, 1.0f, 0x00000400, ai_UseGoodAddMoney, TXT_OBJ_ANWENDUNG_AUSDAUERTRANK_ERKLAERUNG, { 1, 0 } },
    { ob_LEBENSELEXIR, 0, 18, 4.0f, 0x00000800, ai_UseGoodHeal, TXT_OBJ_ANWENDUNG_LEBENSELEXIR_ERKLAERUNG, { 2, 0 } },
    { ob_KROETENSCHLEIM, 180, 24, 1.2f, 0x00001000, ai_UseGoodInfectOwner, TXT_OBJ_ANWENDUNG_KROETENSCHLEIM_ERKLAERUNG, { 3, 0 } },
    { ob_UNKENDUNK, 180, 24, 1.9f, 0x00002000, ai_UseGoodSendHome, TXT_OBJ_ANWENDUNG_UNKENDUNK_ERKLAERUNG, { 3, 0 } },
    { ob_STARKBIER, 1440, 18, 1.5f, 0x00004000, ai_UseGoodWeakenSkills, TXT_OBJ_ANWENDUNG_STARKBIER_ERKLAERUNG, { 2, 0 } },
    { ob_FAHNENBRAEU_PILSENER, 1400, 18, 1.5f, 0x00000000, ai_UseGoodNoEffect, TXT_OBJ_ANWENDUNG_FAHNENBRAEU_PILSENER_ERKLAERUNG, { 2, 0 } },
    { ob_SCHAEDELBRAND, 1440, 18, 1.5f, 0x00010000, ai_UseGoodWeakenSkills2, TXT_OBJ_ANWENDUNG_SCHAEDELBRAND_ERKLAERUNG, { 3, 0 } },
    { ob_KRAEUTERSCHNAPPS, 0, 18, 1.5f, 0x00020000, ai_UseGoodCureAilment, TXT_OBJ_ANWENDUNG_KRAEUTERSCHNAPS_ERKLAERUNG, { 3, 0 } },
    { ob_KNOCHENARMREIF, 0, -1, 1.5f, 0x00080000, ai_UseGoodCharmPartner, TXT_OBJ_ANWENDUNG_KNOCHENARMREIF_ERKLAERUNG, { 1, 0 } },
    { ob_SCHAEDELKERZE, 2880, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_SCHAEDELKERZE_ERKLAERUNG, { 1, 0 } },
    { ob_DUNKLER_VERFALL, 2880, -1, 1.5f, 0x00000000, ai_UseGoodWeakenSkills3, TXT_OBJ_ANWENDUNG_DUNKLER_VERFALL_ERKLAERUNG, { 2, 0 } },
    { ob_NEKROMANTENROBE, 1440, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_NEKROMANTENROBE_ERKLAERUNG, { 3, 0 } },
    { ob_HEXERDOKUMENT_I, 0, -1, 1.5f, 0x00100000, ai_UseGoodFrameChar, TXT_OBJ_ANWENDUNG_HEXERDOKUMENT_I_ERKLAERUNG, { 2, 0 } },
    { ob_HEXERDOKUMENT_II, 0, -1, 1.5f, 0x00200000, ai_UseGoodFrameChar2, TXT_OBJ_ANWENDUNG_HEXERDOKUMENT_II_ERKLAERUNG, { 3, 0 } },
    { ob_FLOETE, 1440, -1, 1.5f, 0x00000000, ai_UseGoodSkillBonus, TXT_OBJ_ANWENDUNG_FLOETE_ERKLAERUNG, { 1, 0 } },
    { ob_WEIDENRUTE, 0, -1, 1.5f, 0x00400000, ai_UseGoodStaffBonus, TXT_OBJ_ANWENDUNG_WEIDENRUTE, { 1, 0 } },
    { ob_HYPNOSEPENDEL, 90, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_HYPNOSEPENDEL, { 2, 0 } },
    { ob_DORNROESCHENSPINDEL, 1440, -1, 1.5f, 0x00000000, ai_UseGoodDistrust, TXT_OBJ_ANWENDUNG_DORNROESCHENSPINDEL, { 2, 0 } },
    { ob_KRISTALLKUGEL_OBJEKT, 4320, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_KRISTALLKUGEL_OBJEKT, { 3, 0 } },
    { ob_VOODOOPUPPE, 1440, 28, 1.5f, 0x00000000, ai_UseGoodPettyLoss, TXT_OBJ_ANWENDUNG_VOODOOPUPPE, { 3, 0 } },
    { ob_WARME_SOCKEN, 0, -1, 1.5f, 0x01000000, ai_UseGoodHeatBuilding, TXT_OBJ_ANWENDUNG_WARME_SOCKEN, { 1, 0 } },
    { ob_WOLLUMHANG, 2880, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_WOLLUMHANG, { 1, 0 } },
    { ob_LEDERWAMS, 7200, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_LEDERWAMS, { 2, 0 } },
    { ob_WAFFENROCK, 8640, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_WAFFENROCK, { 2, 0 } },
    { ob_GOLDGEWIRKTE_SCHAERPE, 4320, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_GOLDGEWIRKTE_SCHAERPE, { 3, 0 } },
    { ob_ZAUBERHUT, 4320, -1, 1.5f, 0x00000000, ai_UseEventGood, TXT_OBJ_ANWENDUNG_ZAUBERHUT, { 3, 0 } },
    { ob_TRAUMGIFT, 0, -1, 1.5f, 0x00800000, ai_UseGoodDrainActionPoints, TXT_OBJ_ANWENDUNG_TRAUMGIFT, { 4, 0 } },
    { ob_WAFFENGIFT, 1440, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_WAFFENGIFT, { 4, 0 } },
    { ob_TRUNK_DER_ARBEITSFREUDE, 1440, 18, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_TRUNK_DER_ARBEITSFREUDE, { 4, 0 } },
    { ob_BRODEM_DER_VERGESSLICHKEIT, 0, -1, 1.5f, 0x04000000, ai_UseGoodDrainSkill, TXT_OBJ_ANWENDUNG_BRODEM_DER_VERGESSLICHKEIT, { 4, 0 } },
    { ob_BRODEM_DER_BERSERKERWUT, 0, -1, 1.5f, 0x08000000, ai_UseGoodHarmBuilding, TXT_OBJ_ANWENDUNG_BRODEM_DER_BERSERKERWUT, { 4, 0 } },
    { ob_BRODEM_DER_FAEULNIS, 0, -1, 1.5f, 0x10000000, ai_UseGoodSpoilStock, TXT_OBJ_ANWENDUNG_BRODEM_DER_FAEULNIS, { 5, 0 } },
    { ob_DUFT_DER_WILLFAEHRIGKEIT, 1440, 17, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_DUFT_DER_WILLFAEHRIGKEIT, { 5, 0 } },
    { ob_DUFT_DER_BLINDEN_EIFERSUCHT, 0, 17, 1.5f, 0x20000000, ai_UseGoodCharmOfficials, TXT_OBJ_ANWENDUNG_DUFT_DER_BLINDEN_EIFERSUCHT, { 5, 0 } },
    { ob_DUFT_DER_MANIPULATION, 2880, 17, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_DUFT_DER_MANIPULATION, { 5, 0 } },
    { ob_SCHLAFTRUNK, 1440, 18, 1.5f, 0x00000000, ai_UsePayGood, TXT_OBJ_ANWENDUNG_SCHLAFTRUNK, { 5, 0 } },
    { ob_LAEHMUNGSGIFT, 0, -1, 1.5f, 0x40000000, ai_UseGoodDrainActionPoints8, TXT_OBJ_ANWENDUNG_LAEHMUNGSGIFT, { 6, 0 } },
    { ob_ANGSTGIFT, 0, -1, 1.5f, 0x80000000, ai_UseGoodHoldRound, TXT_OBJ_ANWENDUNG_ANGSTGIFT, { 6, 0 } },
    { ob_ANTIDOT, 2880, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_ANTIDOT, { 6, 0 } },
    { ob_MAGISCHE_TINTE, 2880, -1, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_MAGISCHE_TINTE, { 6, 0 } },
    { ob_TRUNK_DES_7_SINNS, 1440, 18, 1.5f, 0x00000000, 0, TXT_OBJ_ANWENDUNG_TRUNK_DES_7_SINNS, { 6, 0 } },
    { 0x0, 0, -1, 0.0f, 0x00000000, 0, 0x0, { 0, 0 } },
};
/* clang-format on */
int ai_DomizilCount =
    0x42; /* 0x62cb58, the number of 0x1c-byte entries of the Domizil table ai_DomizilTable (0x62c420) */
GAPDATA full_data_62cb5c[88] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0x01, 0x01, 0xff, 0x01,
    0xff, 0xff, 0x00, 0x00, 0x01, 0x02, 0x00, 0xff, 0x01, 0xff, 0xff, 0x01,
    0xff, 0x00, 0x03, 0x01, 0x00, 0x00, 0xff, 0xff, 0x01, 0xff, 0x01, 0x04,
    0x00, 0xff, 0x00, 0x00, 0xff, 0x01, 0x00, 0x01, 0x05, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0xff, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0xff, 0x07, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08,
    0x01, 0x00, 0x01, 0xff, 0x00, 0x00, 0x00, 0x00, 0x08, 0x01, 0x01, 0x01,
    0x01, 0x00, 0x00, 0x00}; /* 0x62cb5c, the rest of the 92-byte block at 0x62cb58 (no reader; lcdom's .data after the count) */
struct AICHAR *ai_InvChar =
    0; /* 0x6f2f60, the character whose inventory the inventory child window (ai_OpenInventoryWindow) lists: ai_OpenInventoryWindow points it at ai_Chars[id]; the transport window sends its goods by its netId */
LCSETTINGS lc_Settings = {
    0}; /* 0x6f2f64, the escort kind of the last transport order, the goods-reserve clock and cursor and the equip window's row count (see LCSETTINGS) */
int ai_StatsBldCount =
    0; /* 0x6f2f80, the rows of the stats panel's building page ai_ShowBuildingRows filled (ai_OpenBuildingListPage stores it, ai_PlayerStatsPanel loops over it) */
int ai_StatsPage =
    0; /* 0x6f2f84, the stats panel's page selected last (ai_PlayerStatsPanel selects the radio group with it and stores the radio's sel back) */
LCEXCHROW ai_StatsMoneyRows_arr
    [16]; /* 0x6f3680, the currency rows of the stats panel's money page (ai_FillExchangeRows fills them, ai_OpenMoneyInfoPage) */
LCINVSLOT ai_InvSlots_tbl
    [6]; /* 0x6f3840, the six rows of the inventory child window (ai_OpenInventoryWindow clears them: -1, 0, and fills them from the character's inventory) */
int ai_MasterDown; /* 0x6f3870, the master list page's scroll down button (ai_PlayerStatsPanel passes it to sv_CreateScrollButtons and compares d2_PointerObj with it) */
AIEQUIPROW ai_EquipLines
    [0x20]; /* 0x6f3880, the equip window's rows: ai_EquipRowsInit frees all 32, ai_UpdateEquipRows fills and updates them, ai_EquipWindow lays them out; 32 x 0x40 runs to 0x6f4080 */
int ai_MasterUp; /* 0x6f4080, the master list page's scroll up button (sv_CreateScrollButtons) */
LCBLDCARTS
ai_stBldCartList; /* 0x6f40a0, the building window's cart list: count, carts, buttons, texts (lc.h) */
LCMASTERROW ai_MasterRows
    [0x80]; /* 0x6f40e0, the master list page's rows: ai_PlayerStatsPanel fills one per building of the player whose master is not the player (128 rows of 0x18) */
int ai_StatsBldgRows
    [0x80]; /* 0x6f4ce0, the control of each row of the stats panel's building page (ai_ShowBuildingRows fills it, at most ai_StatsBldCount; ai_PlayerStatsPanel marks the clicked one) */
int ai_MasterBar; /* 0x6f4ee0, the master list page's scroll bar (ai_PlayerStatsPanel passes it to sv_CreateScrollButtons and compares d2_PointerObj with it) */
int ai_HMap; /* 0x6f4ee4, the height of the town map bitmap (ai_MapSz its width), set by the map loader 0x5b2090; owner by place: the commons between lcdom's group and lc's (lcdom or lcmap, both before lc) */
int ai_MapSz;   /* 0x6f4ee8 */

/* unlinked: the use callback of the good 0x17c, which has no effect of its own and returns 1; LINK folds it (/OPT:ICF)
   into ai_AlwaysTrue, 0x4a8c10, where the original's ai_DomizilTable entry points */
#ifndef REGUILD_TARGET_tl /* the TL defines it in usegood.c (tl:0x5be140) */
int ai_UseGoodNoEffect(AICHAR *ch, G8USE *use) { return 1; }
#endif
