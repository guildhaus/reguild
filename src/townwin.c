/* townwin: the functions 0x0059f9a0..0x005a3f10 of the original, split from lc
   unit 0x0059f9a0..0x005a3f10, named by guess; boundaries in decl/text.dcl */
#define GAPDATA __declspec(align(1)) unsigned char

/* lc.c --the production / trade windows and the tavern / location / money lender / Rathaus windows
   (0x58bbd0 .. 0x5d33b0): the
   "Handel\Handel_PRODUKTION" screen of a building (0x58bd60) and its helpers (the table init 0x58bbd0, the
   goods columns 0x58c680 ..), then the building purchase / construction screens (0x58f510 .. 0x593960: the
   "contact_EINKAUF" / "BAUEN_GEB_BAUEN" strings), the trade search windows (0x595480 / 0x595a00), the contact
   listeners of the building rooms and locations (0x5950e0 .. 0x599cb0: the long-distance trade, smithy, carpenter,
   mixing, stonecutter and brewery rooms, the residence's social room with its feast / brawl / denounce plates and
   the Stammtisch of the tavern), the
   Wirtshaus / locations module (0x593e80 .. 0x599af0: "locations\diebesgilde", "locations\wohnsitz",
   "locations\Wirtshaus", the dice game and the dark corner), the money lender family
   ("locations\geldleihe\*", 0x59ad60 .. 0x59d5e0) and the Rathaus / guild rooms (0x59df10 ..: the enter check
   0x59e210 and the building driver 0x59e420 with its room dispatch switch).
   Unit start: 0x58bbd0 has no literals and is called from 0x58bd60 (and from the
   "HANDEL\HANDEL_SUCHEN" helper 0x584d70 of the previous unit); it initializes the tables 0x6f4f08 .. 0x6f5a64
   that 0x58bd60 / 0x58c680 use. The first literal of the unit is "Handel\Handel_PRODUKTION" 0x62b038 (0x58bd60),
   a +0x568 jump past the previous unit's last literal 0x62aad0 (data order D8); no literal belongs to 0x58bbd0
   itself, so the boundary rests on the subject and the call coupling.
   The rest of the unit, in address order: the church rooms, the dungeon and the thieves' guild (burglary,
   espionage, pickpocket, kidnapping), the city watch, the town map window and its production settings
   ("hp_" list 0x6f26c0), the plague / gypsy / graveyard / Domizil messages (their sound keys are the unit's
   the news key strings 0x62c2ac .. 0x62c400), the Domizil table 0x62c420 and its
   windows, the personnel / transport / storage windows, the player stats and special-amount panels, the law
   book and master letter, the statistics and privilege panels, the privilege / espionage / interrogation
   handlers and the trial / action callbacks reached only through the 0x62c420 records (+0x14). The literals
   climb in function order from 0x62b038 to 0x62d6bc as one .data block (D8), so no split was found inside;
   the next unit starts at 0x5d33b0.
   @named_by -
   @boundary plausible */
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
#include "townwin.h"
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

extern int ai_SabotageCallback();

extern GAPDATA full_data_602568[];
extern int ai_EspionageAmountCB(struct AICHAR *ch, int unused);

extern int ai_DebugHotkeys; /* 0x6f2450, a debug switch (no writer in the exe): set, the '-' key opens the mistress window in the study (ai_StudyContact) and the enter key posts the tavern message 0x74 (ai_TavernContact) */

extern int ai_PermsDirty;


#include "ai_types.h"

#include "menu_types.h"

extern GAPDATA full_data_627978[];

extern char cm_EventNames[115][0x20];
#include "am_types.h"
#include "lcdom.h"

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
int gm_SumListMoney(
    void *
        list); /* f3gmt.c, folded into gm_SumListAmounts 0x509e30: one push, no player slot */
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

/* dcp unit split: the definitions of lc the functions of townwin use */
void ai_LayoutProdGoodsList(int view, int part, int pointer, AIBLD *bld);
void ai_ShowProdSlot(int view, int part, LCPRODSLOT *slot, int input, unsigned char side, AIBLD *bld);
void lc_PlayerInJail(void);
int ai_SearchResourceWindow(AIBLD *bld);
int ai_ExtractResourceWindow(AIBLD *bld);
int ai_PickNothing(AICHAR *c, int n);

/* 0x59f9a0, the town hall's list of the buildings for sale "locations\Rathaus\Rathaus_Geb_Info": every building of
   the query (1, 6) with the flag 2 of flags5a and a running sale event 0x1b gets a row (text 0x17f5: the
   type's name 0x427 + kind, the owner, the building, the price); the list is rebuilt when a row's flags change.
   A click on another player's building that the player can pay (sv_CheckGoodAmount) selects it on the panel;
   the right button leaves */

void ai_BuyBuildingWindow(void) {
  int rebuild;
  LCSALEROW rows[128];
  int win;
  int scroll;
  int n;
  int i;
  AIBLD *b;
  AIJOB *sale;

  rebuild = 1;
  n = 0;
  win = d2_OpenForm(0, 0, "locations\\Rathaus\\Rathaus_Geb_Info");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 2);
  scroll = d2_LastWindow;
  d2_SetForm(win, 0);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, scroll, 0x767);
  d2_SetPointerSprite(0, 0);
  d2_WinsTbl[scroll].visible = 0x5a;
  do {
    if (rebuild != 0) {
      d2_SetForm(win, 1);
      io_PrintText(TXT_MN_GEBAEUDE_EVENT_ZU_VERKAUFEN + 2);
      d2_SetForm(win, 2);
      io_PrintText((intptr_t)"$C");
      d2_RemoveWindowObjects(d2_LastWindow, 1);
      n = 0;
      for (b = gm_BuildQuery(1, 6); b != 0; b = gm_BuildNext()) {
        if ((b->flags5a & 2) == 0)
          continue;
        for (sale = he_FindEvent(1, 0, 0x1b); sale != 0; sale = he_NextEvent())
          if (sale->bldId == b->id)
            break;
        if (sale == 0)
          continue;
        rows[n].sale = sale;
        rows[n].control = d2_GetWinObj(
            win, 2,
            io_PrintText(TXT_MN_GEBAEUDE_EVENT_ZU_VERKAUFEN + 1,
                         b->type + 0x427, b->owner, b, sale->salePrice));
        rows[n].bld = b;
        rows[n].flags = b->flags5aw;
        n++;
      }
      rebuild = 0;
    }
    for (i = 0; i < n; i++) {
      if (rows[i].flags != rows[i].bld->flags5aw) {
        rebuild = 1;
        break;
      }
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
      sv_CameraFollow();
    }
    if (d2_ClickId != -1) {
      for (i = 0; i < n; i++) {
        if (d2_PointerObj == rows[i].control &&
            rows[i].bld->owner != ai_PlayerId &&
            sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], rows[i].sale->salePrice,
                               ai_OwnPlayer) != 0)
          sv_SelectPanelObject(rows[i].bld, -1, "");
      }
    }
  } while (sv_RunFrame(ai_BuyBuildingWindow, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x59fbf0, the guild cash window "locations\zunfthaus\gildenkasse" (165 B): the room 0x4ffe90 (bld->objList,
   2, 6, 0, 0x115), its money 0x509e30 (room->list, the player byte); the window, the text 0x1a0f (the money);
   the pump 0x5309a0 (0x59fbf0, 0x677c7), 0x52d7a0 and 0x4758f0; a right-button release (dm_L.rup) pops the frame */

void ai_GuildCashWindow(AIBLD *bld) {
  AIOBJ *room;
  int money;
  int win;

  room = gm_Query(bld->objList, 2, 6, 0, 0x115);
  money = gm_SumListAmounts(room->list, ai_OwnPlayer);
  win = d2_OpenForm(0, 0, "locations\\zunfthaus\\gildenkasse");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_RATHAUS_STADTKASSE_MENUE, money);
  while (sv_RunFrame(ai_GuildCashWindow, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  }
  sv_CameraFollow();
  d2_CloseView(win);
}
/* 0x59fca0, the town cash office listener (133 B): with the player's office (the character record's officeKind,
   0x770ce6 of the first record) set, the pump 0x5309a0 (0x59fca0, 0x67fff) looks up "ob_STADTKASSE" (text
   0x1a0e, class 0x16) and opens 0x59fbf0 */

void ai_TownCashContact(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *c;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_TownCashContact, 0x67fff) != 0) {
    if (ai_Chars[ai_PlayerId].officeKind != 0)
      c = sv_RegisterNamePlate(
          "ob_STADTKASSE", txt_Ptrs[TXT_MN_RATHAUS_STADTKASSE_INFOZEILE], 0x16);
    else
      c = 0;
    if (ai_ClickedObject != 0 && ai_ClickedObject == c)
      ai_GuildCashWindow(bld);
  }
}
void ai_OpenAmountKindMenu(void);
void ai_OpenAgendaMenu(void);
/* 0x59fd30, the Rathaus contact listener (264 B): the pump 0x5309a0 (0x59fd30, 0x67fff), the flags
   0x576410 (0x200 / 0x400 / 0x800) gate "contact_GEB_KAUFEN" (text 0x1fcc) / "contact_TAGESORDNUNG"
   (text 0x1fd0) / "contact_AMT_INFO" (text 0x8c); with the gate 0x6f2448 and the key DIK_T (dii_Last),
   0x4f9e30 opens; the clicks open 0x59f9a0 (buy building), 0x5c1df0 (agenda) and 0x5c1b20 (office info) */

void ai_TownHallContact(AIBLD *building, AIOBJ *room) {
  D3OBJECT *kaufen = 0;
  D3OBJECT *agenda = 0;
  D3OBJECT *amt = 0;
  D3OBJECT *clicked;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_TownHallContact, 0x67fff) != 0) {
    if (ai_RunAllowsContact(0x200) == 1)
      kaufen = sv_RegisterNamePlate(
          "contact_GEB_KAUFEN", txt_Ptrs[TXT_HILFE_CONTACT_GEB_KAUFEN], 0x10);
    else
      kaufen = 0;
    if (ai_RunAllowsContact(0x400) == 1)
      agenda =
          sv_RegisterNamePlate("contact_TAGESORDNUNG",
                               txt_Ptrs[TXT_HILFE_CONTACT_TAGESORDNUNG], 0x16);
    else
      agenda = 0;
    if (ai_RunAllowsContact(0x800) == 1)
      amt = sv_RegisterNamePlate("contact_AMT_INFO", txt_Ptrs[TXT_AMTS_CONTACT],
                                 0x16);
    else
      amt = 0;
    if (gm_AllowAll != 0 && dii_Last == DIK_T)
      gm_StatisticsScreen();
    clicked = ai_ClickedObject;
    if (clicked != 0) {
      if (clicked == kaufen)
        ai_BuyBuildingWindow();
      else if (clicked == agenda)
        ai_OpenAgendaMenu();
      else if (clicked == amt)
        ai_OpenAmountKindMenu();
    }
  }
}
/* 0x59fe40, the town hall's citizens' right window "Locations\Rathaus\Buergerrecht" for the building b: a player
   worth less than 16000 (gm_GetGoodsValue) only gets the text 0x1a00; else the offer 0x19fe (the player, 16000,
   the town's name) is shown. On the confirm button, when the player's money covers 16000, the rank message 0x69
   (rank 2, due in 5 minutes, in the tutorial in 1 .. 3 hours) goes to the player and to every other player's
   character (kind 6 / 7, at most ai_NumPlayers of them), the 16000 go to the town hall's cash object (kind
   0x115), the power bit 0x4000 is set and the text 0x19ff shown; the campaign hears 0x2e before and after */

void ai_CitizenRightWindow(AIBLD *b) {
  AICHAR *me;
  int worth;
  AIOBJ *cash;
  int win;
  int bought;
  int i;
  int k;
  AICHAR *c;
  AITIME due;

  me = &ai_Chars[ai_PlayerId];
  worth = gm_GetGoodsValue(me);
  cash = gm_Query(b->objList, 2, 6, 0, 0x115);
  bought = 0;
  if (worth < 16000) {
    char text[0x100];

    txt_Format(text, TXT_MN_RATHAUS_BUERGERRECHT_GELD_FEHLT);
    sv_MessageBox((intptr_t)text, 0);
    sv_CameraFollow();
    return;
  }
  win = d2_OpenForm(0, 0, "Locations\\Rathaus\\Buergerrecht");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_RATHAUS_BUERGERRECHT_MENUE, me->id, 16000,
               ai_PlayerSlotsArr[ai_OwnPlayer].townName);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_ClickId == D2CLICK_TEXT &&
          sv_CheckGoodAmount(me, 16000, ai_OwnPlayer) != 0) {
        AIMSG msg;
        char text[0x200];

        i = 0;
        D3_ZERO(&msg, sizeof(msg));
        msg.type = 0x69;
        msg.to = me->netId;
        msg.fromId = -1;
        msg.flags = 9;
        msg.time = ai_Time_rec;
        if (ai_TutorialOff() == 0)
          gm_AddTime(&msg.time, 0, 5, 0);
        else
          gm_AddTime(&msg.time, util_Random(3) + 1, 0, 0);
        due = msg.time;
        msg.rankUp.rank = 2;
        msg.rankUp.ch = me->netId;
        cm_SendLongMessage(&msg);
        for (k = 0; k < 768; k++) {
          if (i >= ai_NumPlayers)
            break;
          c = &ai_Chars[k];
          if ((c->kind == 6 || c->kind == 7) && c != me) {
            D3_ZERO(&msg, sizeof(msg));
            msg.to = c->netId;
            msg.type = 0x69;
            msg.fromId = -1;
            msg.flags = 9;
            msg.time = due;
            msg.rankUp.rank = 2;
            msg.rankUp.ch = me->netId;
            cm_SendLongMessage(&msg);
            i++;
          }
        }
        cm_SendMoveGoodsUnchecked(cash->objId, me->netId, 0, 16000);
        cm_SendSetField(me->netId, 0x1c8, 4, 0, 0x4000);
        txt_Format(text, TXT_MN_RATHAUS_BUERGERRECHT_OK);
        ai_CampaignStep(0x2e, 0, 0, 0);
        bought = 1;
        sv_MessageBox((intptr_t)text, 0);
      }
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_CitizenRightWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
  if (bought != 0)
    ai_CampaignStep(0x2e, 0, 1, 0);
}

int ai_PickNothing(
    AICHAR *c,
    int n); /* the unlinked pick callback below (sv_ReturnZero in the exe) */
/* 0x5a0220, the applicants of the office kind office "locations\rathaus\amtsbewerbung2" for the character me
   (from ai_OfficeApplicationWindow): while the office is open (amt_GetFirstOffice) the up to 4 characters that
   applied for it (AICHAR.appliedOffice) are its amount rows (ai_AmountRowStatus / ai_AmountRow, two to a line);
   the list is rebuilt when their number changes. The apply button (enabled with fewer than 4 applicants and no
   application of me's own) applies (amt_ApplyForOffice, waiting for its slot); the other two open the office's
   column in the special-amount list and the office's info. Returns 1 when the application went through (the
   campaign hears 0x2f) */

int ai_OfficeApplicantsWindow(AICHAR *me, unsigned int office) {
  int shown;
  int win;
  int ok;
  int info;
  int column;
  int apply;
  int colWidth;
  int outs[3];
  AICHAR *chars[4];
  AMTREC rec;
  LCAMOUNTROW rows[4];
  int n;
  int k;
  int i;
  int half;
  int slot;

  ok = 0;
  win = -1;
  apply = -1;
  column = -1;
  info = -1;
  shown = -1;
  d2_ClickId = -1;
  do {
    if (amt_GetFirstOffice(office, &rec) == 0) {
      sv_PopRequest = 1;
    } else {
      n = 0;
      for (k = 0; k < 768; k++) {
        if (n >= 4)
          break;
        if (ai_Chars[k].id != 0xffff && ai_Chars[k].appliedOffice == office)
          chars[n++] = &ai_Chars[k];
      }
      if (shown != n) {
        shown = n;
        if (win == -1) {
          win = d2_OpenForm(0, 0, "locations\\rathaus\\amtsbewerbung2");
          d2_CentreViewWindows(win);
          d2_SetPointerSprite(0, 0);
          d2_SetForm(win, 1);
          io_PrintText(TXT_MN_RATHAUS_BEWERBEN_NEW1,
                       office + TXT_AEMTER_MAENNLICH);
          d2_SetForm(win, 3);
          sv_ButtonRow(d2_LastWindow, 0, outs, 3,
                       txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_CMD0],
                       txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_CMD1],
                       txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_CMD2]);
          apply = outs[0];
          column = outs[1];
          info = outs[2];
        }
        d2_SetForm(win, 2);
        d2_RemoveWindowObjects(d2_LastWindow, 1);
        io_PrintText(TXT_MN_RATHAUS_BEWERBEN_NEW2);
        if (n <= 0) {
          io_PrintText(TXT_MN_RATHAUS_BEWERBEN_NEW3);
        } else {
          colWidth = (d2_LastWindowPtr->w - d2_Pics[0x5da].w * 2) / 3;
          half = (d2_LastWindowPtr->w - d2_Pics[0x5da].w * 2) % 3 / 2;
          for (i = 0; i < n; i++) {
            rows[i].x = (i % 2 + 1) * colWidth + half +
                        (d2_Pics[0x5da].w + 10) * (i % 2) - 10;
            rows[i].pickable = 0;
            rows[i].y = i / 2 * 0x82 + 0x28;
            rows[i].rec = chars[i];
            ai_AmountRowStatus(&rows[i]);
            ai_AmountRow(rows[i].x, rows[i].y, d2_LastWindow, 0x56, &rows[i],
                         1);
          }
        }
        if (n < 4 && me->appliedOffice == 0)
          d2_SetObjEnabled(apply, 1);
        else
          d2_SetObjEnabled(apply, 0);
      }
    }
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == apply) {
        slot = amt_ApplyForOffice(me, office);
        while (slot != -1 && cm_GetSlotState(slot) == 0)
          sv_PumpNet();
        if (cm_GetSlotState(slot) == 1)
          ok = 1;
        ai_CampaignStep(0x2f, 0, 0, office);
      } else if (d2_PointerObj == column) {
        k = amt_KindColumn(office);
        ai_SpecialAmountListWindow(k, 0, 0, 0, ai_PickNothing);
      } else if (d2_PointerObj == info) {
        ai_AmountInfoWindow(office, 0);
      }
    }
  } while (sv_RunFrame(ai_OfficeApplicantsWindow, 0x677c7) != 0);
  if (win != -1)
    d2_CloseView(win);
  if (ok != 0) {
    sv_PopRequest = 1;
    ai_CampaignStep(0x2f, 0, 1, office);
  }
  return ok;
}
/* 0x5a0590, the office application list "locations
athausmtsbewerbung" of the town hall: a player whose
   AICHAR.level is below 2 gets TXT_MN_RATHAUS_BEWERBEN_MENUE + 2; one who has applied already (appliedOffice) goes straight to
   that office's applicants (ai_OfficeApplicantsWindow). Otherwise amt_GetOfficeCandidatesFull lists the offices
   open to the player (TXT_MN_RATHAUS_BEWERBEN_MENUE + 5 when they are all full, TXT_MN_RATHAUS_BEWERBEN_MENUE + 1 when there is none);
   the window shows one button per office (text 0x1a04 with the office's name, 0x253 + kind), rebuilt whenever
   the candidate count changes, and a click on one opens its applicants, TXT_MN_RATHAUS_BEWERBEN_FEEDBACK and the window
   closes once the application went in; a right click closes it */

void ai_OfficeApplicationWindow(void) {
  int changed;
  int full;
  AICHAR *me;
  int shown;
  int ctls[6];
  AMTCAND list[6];
  int count;
  int i;
  int win;

  shown = -1;
  full = 0;
  changed = 1;
  me = &ai_Chars[ai_PlayerId];
  if (me->level < 2) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_MENUE + 2], 0);
    return;
  }
  if (me->appliedOffice != 0) {
    ai_OfficeApplicantsWindow(me, me->appliedOffice);
    sv_CameraFollow();
    return;
  }
  if (amt_GetOfficeCandidatesFull(me, 6, list, &full) == 0) {
    if (full == 0) {
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_MENUE + 1], 0);
      return;
    }
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_MENUE + 5], 0);
    return;
  }
  win = d2_OpenForm(0, 0, "locations\\rathaus\\amtsbewerbung");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  do {
    count = amt_GetOfficeCandidates(me, 6, list);
    if (count != shown)
      changed = 1;
    shown = count;
    if (changed) {
      d2_SetForm(win, 1);
      d2_RemoveWindowObjects(d2_LastWindow, 1);
      io_PrintText(TXT_MN_RATHAUS_BEWERBEN_MENUE);
      for (i = 0; i < count; i++)
        ctls[i] =
            d2_GetWinObj(win, 1,
                         io_PrintText(TXT_MN_RATHAUS_BEWERBEN_MENUE + 3,
                                      list[i].kind + TXT_AEMTER_MAENNLICH));
      for (i = count; i < 6; i++)
        ctls[i] = -1;
      changed = 0;
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      for (i = 0; i < count; i++) {
        if (ctls[i] == d2_PointerObj) {
          if (i > -1 && i < count &&
              ai_OfficeApplicantsWindow(me, list[i].kind) == 1) {
            sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_RATHAUS_BEWERBEN_FEEDBACK],
                          0);
            sv_PopRequest = 1;
          }
          break;
        }
      }
    }
  } while (sv_RunFrame(ai_OfficeApplicationWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x5a07d0, the law book / application listener of the town hall (381 B): the pump 0x5309a0 (0x5a07d0,
   0x67fff); the flags 0x576410 (0x1000: the three "ob_GESETZBUCH_*" texts 0x13f4 / 0x13f5 / 0x13f3,
   0x8000: "contact_BEWERBEN" text 0x1fc8, 0x2000 with the player's flags1c8 0x4000 and the byte b00d == 1:
   "contact_BUERGERRECHT" text 0x1fca); the clicks open the law book (0x112 / 0x111 / 0x113), the citizen
   right 0x59fe40 (bld) or the application 0x5a0590 */

void ai_LawBookContact(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *steuern = 0;
  D3OBJECT *strafrecht = 0;
  D3OBJECT *verfassung = 0;
  D3OBJECT *bewerben = 0;
  D3OBJECT *recht = 0;
  D3OBJECT *c;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_LawBookContact, 0x67fff) != 0) {
    if (ai_RunAllowsContact(0x1000) == 1) {
      steuern =
          sv_RegisterNamePlate("ob_GESETZBUCH_STEUERN",
                               txt_Ptrs[TXT_STADTGESETZE_INFOZEILE + 1], 0xc);
      strafrecht =
          sv_RegisterNamePlate("ob_GESETZBUCH_STRAFRECHT",
                               txt_Ptrs[TXT_STADTGESETZE_INFOZEILE + 2], 0xc);
      verfassung =
          sv_RegisterNamePlate("ob_GESETZBUCH_VERFASSUNG",
                               txt_Ptrs[TXT_STADTGESETZE_INFOZEILE], 0xc);
    } else {
      verfassung = 0;
      strafrecht = 0;
      steuern = 0;
    }
    if (ai_RunAllowsContact(0x8000) == 1)
      bewerben = sv_RegisterNamePlate(
          "contact_BEWERBEN", txt_Ptrs[TXT_HILFE_CONTACT_BEWERBEN], 0x16);
    else
      bewerben = 0;
    if ((ai_Chars[ai_PlayerId].flags1c8 & 0x4000) == 0 ||
        ai_Chars[ai_PlayerId].level != 1 || ai_RunAllowsContact(0x2000) != 1)
      recht = 0;
    else
      recht =
          sv_RegisterNamePlate("contact_BUERGERRECHT",
                               txt_Ptrs[TXT_HILFE_CONTACT_BUERGERRECHT], 0x16);
    c = ai_ClickedObject;
    if (c != 0) {
      if (c == steuern)
        ai_OpenLawBook(0x112);
      else if (c == strafrecht)
        ai_OpenLawBook(0x111);
      else if (c == verfassung)
        ai_OpenLawBook(0x113);
      else if (c == recht)
        ai_CitizenRightWindow(bld);
      else if (c == bewerben)
        ai_OfficeApplicationWindow();
    }
  }
}
/* 0x5a0950, the guild cash box "locations\zunfthaus\gildenkasse" of a guild hall bld: shows the box's money
   (the hall's object 0x142, text 0x1a1a); the guild master (the player's secondOffice 0x1e / 0x1f / 0x20 / 0x21 in a
   hall of the class 0x17 / 0x18 / 0x19 / 0x1a) also gets the city's text (0x1a1b), an amount slider from 0x640 to
   the player's limit (ai_AmountLimit of his goods value) and a pay button: a click moves the slider's amount
   (gm_PlayerFactor) from the player to the box when sv_CheckGoodAmount allows it; the cancel button and a right
   click close the window */

void ai_GuildCashPayWindow(AIBLD *bld) {
  int cash;
  int cancelBtn;
  int payBtn;
  AIOBJ *box;
  int master;
  int win;
  int text;
  int worth;
  int sum;
  AIBTYPE *type;

  cancelBtn = -1;
  payBtn = -1;
  text = 0;
  type = &ai_BTypesPtr[bld->type];
  box = gm_Query(bld->objList, 2, 6, 0, 0x142);
  cash = gm_SumListAmounts(box->list, ai_OwnPlayer);
  worth = gm_GetGoodsValue(&ai_Chars[ai_PlayerId]);
  if (type->kind == 0x17 && ai_Chars[ai_PlayerId].secondOffice == 0x1e)
    master = 1;
  else if (type->kind == 0x18 && ai_Chars[ai_PlayerId].secondOffice == 0x1f)
    master = 1;
  else if (type->kind == 0x19 && ai_Chars[ai_PlayerId].secondOffice == 0x20)
    master = 1;
  else if (type->kind == 0x1a && ai_Chars[ai_PlayerId].secondOffice == 0x21)
    master = 1;
  else
    master = 0;
  win = d2_OpenForm(0, 0, "locations\\zunfthaus\\gildenkasse");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_ZUNFTHAUS_GILDENKASSE_MENUE, cash);
  if (master) {
    int limit;

    text = io_PrintText(TXT_MN_ZUNFTHAUS_GILDENKASSE_MENUE + 1,
                        ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood * 2 +
                            TXT_OBJ_KEIN_OBJEKT_NAME);
    ai_AmountLimit(0x640, worth, 0x20, &limit);
    d2_SetObjValue(d2_GetWinObj(win, 1, text),
                   gm_ConvertMoney(0x640, ai_OwnPlayer),
                   gm_ConvertMoney(limit, ai_OwnPlayer),
                   gm_ConvertMoney(0x640, ai_OwnPlayer));
    payBtn = d2_GetWinObj(win, 1, text + 1);
    cancelBtn = d2_GetWinObj(win, 1, text + 2);
  }
  d2_ClickId = -1;
  while (sv_RunFrame(ai_GuildCashPayWindow, 0x677c7) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (master && d2_ClickId != -1) {
      if (d2_PointerObj == payBtn) {
        sum = d2_GetObjValue(d2_GetWinObj(win, 1, text));
        sum = gm_PlayerFactor(sum, ai_OwnPlayer);
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], sum, ai_OwnPlayer) !=
            0) {
          cm_SendMoveGoods(box->objId, ai_Chars[ai_PlayerId].netId,
                           ai_OwnPlayer, sum);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  }
  sv_CameraFollow();
  d2_CloseView(win);
}

/* 0x5a0ca0, the ai_MapPick callback of ai_GuildGiftEntry: the guild master's gift window
   "LOCATIONS\ZUNFTHAUS\LEVEL2" for the picked building bld. The fee is a hundredth of the player's worth, at
   least 160 (the windows.h max macro: gm_GetWorth is called twice); 0 when the player cannot pay it. The texts
   0x165f and 0x1660 (the player's office name by sex: 0x253 / 0x27b + secondOffice; the fee, the building's owner)
   with the give and cancel buttons; give executes the gift message {2, bld->id, the fee} (amt_ExecuteShareMessage)
   when the player can still pay, and closes the window with sv_PopRequest 2 (else the click falls to the cancel
   test). Returns 1 after the window */

int ai_GuildGiftCallback(AIBLD *place, AIBLD *bld) {
  int cancelBtn;
  G8REQ req;
  int fee;
  int win;
  int text;
  int id;
  int giveBtn;

  fee = (int)max(gm_GetWorth(ai_Chars[ai_PlayerId].id) * 0.01f, 160.0f);
  if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], fee, ai_OwnPlayer) == 0)
    return 0;
  win = d2_OpenForm(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL2");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_ZM_AUFWIEGELN_UEBERSCHRIFT);
  d2_SetForm(win, 2);
  if (ai_Chars[ai_PlayerId].sex == 0)
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
  else
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
  text = io_PrintText(TXT_ZM_AUFWIEGELN_MENUE, id, 5, fee, bld->owner, bld);
  giveBtn = d2_GetWinObj(win, 2, text);
  cancelBtn = d2_GetWinObj(win, 2, text + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == giveBtn &&
          sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], fee, ai_OwnPlayer) != 0) {
        req.kind = 2;
        req.a = bld->id;
        req.b = fee;
        amt_ExecuteShareMessage(&ai_Chars[ai_PlayerId], &req);
        sv_PopRequest = 2;
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_GuildGiftCallback, 0x677c7) != 0);
  d2_CloseView(win);
  return 1;
}
/* 0x5a0f10, the guild master's gift power (guild hall level 2): when amt_CanUseMayorPower2 allows the player its second step,
   the map pick (flags 1, mode -1, the building class filter 0x1007d4190, kind 6, option 0x727, the prompt
   TXT_ZM_AUFWIEGELN_UEBERSCHRIFT) with ai_GuildGiftCallback; TXT_ZM_ALREADY_USED when the power is used already, else
   sv_CheckMoney's message for the 5 the player lacks */

void ai_GuildGiftEntry(AIBLD *building) {
  AMOUNTCFG pick;
  int r;

  r = amt_CanUseMayorPower2(&ai_Chars[ai_PlayerId]);
  if (r != 1) {
    if (r == -1)
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_ZM_ALREADY_USED], 0);
    else
      sv_CheckMoney(&ai_Chars[ai_PlayerId], 5);
    return;
  }
  D3_ZERO(&pick, sizeof(pick));
  pick.flags = 1;
  pick.mode = -1;
  pick.kind = 6;
  pick.classMask[0] =
      (unsigned int)0x1007d4190; /* the classes 0x1007d4190 as two words */
  pick.classMask[1] = 0x1;
  pick.option4c = 0x727;
  ai_MapPick(1, &pick, txt_Ptrs[TXT_ZM_AUFWIEGELN_UEBERSCHRIFT],
             ai_GuildGiftCallback, 0);
}

/* 0x5a1000, the guild master's price power (guild hall level 1, "LOCATIONS\ZUNFTHAUS\LEVEL1"): when
   amt_MayorBonusStep allows it (else TXT_ZM_ALREADY_USED, or sv_CheckMoney's message for the 3 the player lacks),
   the window shows the seven job icons (pictures 0x5a2 + i at fixed places, the picked one highlighted), the text
   0x1644 (the player's office name by sex, 3, the job's text 0x1649 + job) and the buttons raise / lower / close:
   raise and lower execute the guild-house price message {3, job + 1, 1 / -1} (amt_ExecutePriceMessage) and close
   the window; a click on another icon picks its job and rewrites the text */

void ai_GuildLevel1Window(AIBLD *building) {
  int buttons[3];
  POINT pos[7] = {{0x40, 0x50}, {0xc0, 0x50},  {0x140, 0x50}, {0x1c0, 0x50},
                  {0x80, 0xb8}, {0x100, 0xb8}, {0x180, 0xb8}};
  G8REQ lower;
  G8REQ raise;
  int icons[7];
  int r;
  int win;
  int i;
  int job;
  int id;

  r = amt_MayorBonusStep(&ai_Chars[ai_PlayerId]);
  if (r != 1) {
    if (r == -1)
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_ZM_ALREADY_USED], 0);
    else
      sv_CheckMoney(&ai_Chars[ai_PlayerId], 3);
    return;
  }
  win = d2_OpenForm(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL1");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_ZM_PREIS_UEBERSCHRIFT);
  d2_SetForm(win, 2);
  for (i = 0; i < 7; i++) {
    icons[i] = d2_WinOpenPic(pos[i].x - 0x28, pos[i].y - 0x46, i + 0x5a2, d2_LastWindow);
    d2_Objs_ptr[icons[i]].interactive = 1;
  }
  job = 0;
  d2_Objs_ptr[icons[0]].highlighted = 1;
  d2_SetForm(win, 3);
  if (ai_Chars[ai_PlayerId].sex == 0)
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
  else
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
  io_PrintText(TXT_ZM_PREIS_MENUE, id, 3, 0x1649);
  d2_SetForm(win, 4);
  sv_ButtonRow(d2_LastWindow, 0, buttons, 3, txt_Ptrs[TXT_ZM_PREIS_MENUE + 1],
               txt_Ptrs[TXT_ZM_PREIS_MENUE + 2],
               txt_Ptrs[TXT_ZM_PREIS_MENUE + 3]);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == buttons[2]) {
        sv_PopRequest = 1;
      } else if (d2_PointerObj == buttons[0]) {
        raise.kind = 3;
        raise.a = job + 1;
        raise.b = 1;
        amt_ExecutePriceMessage(&ai_Chars[ai_PlayerId], &raise);
        sv_PopRequest = 1;
      } else if (d2_PointerObj == buttons[1]) {
        lower.kind = 3;
        lower.a = job + 1;
        lower.b = -1;
        amt_ExecutePriceMessage(&ai_Chars[ai_PlayerId], &lower);
        sv_PopRequest = 1;
      } else {
        for (i = 0; i < 7; i++) {
          if (d2_PointerObj == icons[i] && job != i) {
            d2_Objs_ptr[icons[job]].highlighted = 0;
            d2_Objs_ptr[icons[i]].highlighted = 1;
            job = i;
            d2_SetForm(win, 3);
            io_PrintText((intptr_t)"$C");
            if (ai_Chars[ai_PlayerId].sex == 0)
              id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
            else
              id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
            io_PrintText(TXT_ZM_PREIS_MENUE, id, 3, i + 0x1649);
            break;
          }
        }
      }
    }
  } while (sv_RunFrame(ai_GuildLevel1Window, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x5a13f0, the callback of the guild level 3 request (313 B, Ghidra-missed start: the callback of 0x5a17b0), the
   amount menu's pick callback (the character the list row shows; n unread) and its own frame key:
   the window "LOCATIONS\ZUNFTHAUS\LEVEL3" 0x4741f0, the text 0x167c, the text 0x167f (the office name from the
   player's second office and sex, 8, the picked character pick->id) and the pump 0x5309a0 (0x5a13f0, 0x677c7); a click
   (0xf8a668 == 0) sends the request 0x4e9ce0 (the player, {1, pick->netId}) and 0x6f22a0 = 3 (returns 1);
   0xf8a668 == 1 only raises 0x6f22a0; 0x4758f0 at the end, returns whether the request went through */
int ai_GuildLevel3RequestCB(AICHAR *pick, int n) {
  G8REQ req; /* amt_ExecuteMayorPowerMessage's request: kind, id */
  int win;
  int id;
  int ok = 0;
  int r;

  win = d2_OpenForm(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL3");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_ZM_POLITIK_PARFUMEUR_INFOZEILE);
  d2_SetForm(win, 2);
  if (ai_Chars[ai_PlayerId].sex == 0)
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
  else
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
  io_PrintText(TXT_ZM_POLITIK_PARFUMEUR_MENUE, id, 8, pick->id);
  for (;;) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      req.kind = 1;
      req.a = pick->netId;
      amt_ExecuteMayorPowerMessage(&ai_Chars[ai_PlayerId], &req);
      sv_PopRequest = 3;
      ok = 1;
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
    if (sv_RunFrame(ai_GuildLevel3RequestCB, 0x677c7) == 0) {
      d2_CloseView(win);
      return ok;
    }
  }
}
/* 0x5a1530, the callback of the guild level 2 request (308 B, Ghidra-missed start: the callback of 0x5a17b0):
   the same window "LOCATIONS\ZUNFTHAUS\LEVEL3", the text 0x166a, the text 0x166d (the office name from the
   player's second office and sex, 8, the column's name 0x1663 + column), the pump 0x5309a0 (0x5a1530, 0x677c7);
   a click (0xf8a668 == 0) sends 0x4e9ce0 (the player, {4, column}) and 0x6f22a0 = 2; 0xf8a668 == 1 raises
   0x6f22a0; 0x4758f0 at the end */

void ai_GuildLevel2RequestCB(int column) {
  G8REQ req; /* amt_ExecuteMayorPowerMessage's request: kind, id */
  int win;
  int id;

  win = d2_OpenForm(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL3");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_INFOZEILE);
  d2_SetForm(win, 2);
  if (ai_Chars[ai_PlayerId].sex == 0)
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
  else
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
  io_PrintText(TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_MENUE, id, 8,
               column + 0x1663);
  for (;;) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      req.kind = 4;
      req.a = column;
      amt_ExecuteMayorPowerMessage(&ai_Chars[ai_PlayerId], &req);
      sv_PopRequest = 2;
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
    if (sv_RunFrame(ai_GuildLevel2RequestCB, 0x677c7) == 0) {
      d2_CloseView(win);
      return;
    }
  }
}
/* 0x5a1670, the callback of the guild level 3 power window, the amount-kind menu the guild level 3 entry
   (0x5a17b0) opens for a mayor whose second office is 0x20 (308 B, Ghidra-missed start: the callback of
   0x5a17b0): the window "LOCATIONS\ZUNFTHAUS\LEVEL3", the text 0x1674, the text 0x1677 (the office id from
   the player's second office and sex, 8, the column name 0x1663 + column), the pump 0x5309a0 (0x5a1670,
   0x677c7); a click (0xf8a668 == 0) sends 0x4e9ce0 (the player, {4, column}) and 0x6f22a0 = 2; 0xf8a668 == 1
   raises 0x6f22a0; 0x4758f0 at the end */

void ai_GuildLevel3PowerCB(int column) {
  G8REQ req; /* amt_ExecuteMayorPowerMessage's request: kind, id */
  int win;
  int id;

  win = d2_OpenForm(0, 0, "LOCATIONS\\ZUNFTHAUS\\LEVEL3");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_ZM_POLITIK_STEINMETZ_INFOZEILE);
  d2_SetForm(win, 2);
  if (ai_Chars[ai_PlayerId].sex == 0)
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_MAENNLICH;
  else
    id = ai_Chars[ai_PlayerId].secondOffice + TXT_AEMTER_WEIBLICH;
  io_PrintText(TXT_ZM_POLITIK_STEINMETZ_MENUE, id, 8, column + 0x1663);
  for (;;) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == D2CLICK_TEXT) {
      req.kind = 4;
      req.a = column;
      amt_ExecuteMayorPowerMessage(&ai_Chars[ai_PlayerId], &req);
      sv_PopRequest = 2;
    } else if (d2_ClickId == 1) {
      sv_PopRequest = 1;
    }
    if (sv_RunFrame(ai_GuildLevel3PowerCB, 0x677c7) == 0) {
      d2_CloseView(win);
      return;
    }
  }
}
/* 0x5a17b0, the guild master's third power (guild hall level 3): when amt_CanUseMayorPower3 allows it (else
   TXT_ZM_ALREADY_USED, or sv_CheckMoney's message for the 8 the player lacks), by the player's second office:
   0x1e picks a character (ai_AmountMenu, mode 0xc00, kind 6, the prompt TXT_ZM_POLITIK_PARFUMEUR_UEBERSCHRIFT) for
   ai_GuildLevel3RequestCB; 0x1f / 0x21 pick a column (ai_AmountKindMenu) for ai_GuildLevel2RequestCB, 0x20 one for
   ai_GuildLevel3PowerCB; the camera follows the player again after the menu */

void ai_GuildLevel3Entry(void) {
  AMOUNTCFG cfg;
  unsigned char office;
  int r;

  r = amt_CanUseMayorPower3(&ai_Chars[ai_PlayerId]);
  if (r != 1) {
    if (r == -1)
      sv_MessageBox((intptr_t)txt_Ptrs[TXT_ZM_ALREADY_USED], 0);
    else
      sv_CheckMoney(&ai_Chars[ai_PlayerId], 8);
    return;
  }
  office = ai_Chars[ai_PlayerId].secondOffice;
  if (office == 0x1e) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.mode = 0xc00;
    cfg.kind = 6;
    cfg.lockSecond = 1;
    ai_AmountMenu(&cfg, txt_Ptrs[TXT_ZM_POLITIK_PARFUMEUR_UEBERSCHRIFT], 0,
                  ai_GuildLevel3RequestCB);
  } else if (office == 0x1f || office == 0x21) {
    ai_AmountKindMenu(
        ai_GuildLevel2RequestCB,
        txt_Ptrs[TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_UEBERSCHRIFT], 0);
  } else if (office == 0x20) {
    ai_AmountKindMenu(ai_GuildLevel3PowerCB,
                      txt_Ptrs[TXT_ZM_POLITIK_STEINMETZ_UEBERSCHRIFT], 0);
  }
  sv_CameraFollow();
}
/* 0x5a18d0, the guild level 2 listener, the room 0x137 handler of the enter-building driver (144 B): with the
   guild office power (0x4e94e0, the player) set, the pump 0x5309a0 (0x5a18d0, 0x67fff) looks up the
   "contact_ZUNFTLEVEL2" plate (txt_Ptrs[TXT_ZM_AUFWIEGELN_INFOZEILE], class 0x16) and a click on it opens the office application
   entry (0x5a0f10) */

void ai_GuildLevel2Listener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *c = 0;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_GuildLevel2Listener, 0x67fff) != 0) {
    if (amt_CanUseMayorPower2(&ai_Chars[ai_PlayerId]) != 0)
      c = sv_RegisterNamePlate("contact_ZUNFTLEVEL2",
                               txt_Ptrs[TXT_ZM_AUFWIEGELN_INFOZEILE], 0x16);
    if (ai_ClickedObject != 0 && ai_ClickedObject == c)
      ai_GuildGiftEntry(building);
  }
}
/* 0x5a1960, the guild level 3 listener, the room 0x139 handler of the enter-building driver (256 B): the text
   id of the level 3 plate by the player's second office (0x1e 0x167c, 0x1f / 0x21 0x166a, 0x20 0x1674); the
   pump 0x5309a0 (0x5a18d0, 0x67fff) looks up the "ob_ZUNFTKASSE" plate (txt_Ptrs[TXT_MN_ZUNFTHAUS_GILDENKASSE_INFOZEILE], class 0x16) and,
   with the guild office power (0x4e95a0, the player) and the id, the "contact_ZUNFTLEVEL3" plate (the text
   txt_Ptrs[id]); a click opens the guild cash payment window (0x5a0950) or the level 3 entry (0x5a17b0) */

void ai_GuildLevel3Listener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *kasse;
  D3OBJECT *level3 = 0;
  int id = 0;
  int r;
  char c;

  c = ai_Chars[ai_PlayerId].secondOffice;
  if (c == 0x1e)
    id = TXT_ZM_POLITIK_PARFUMEUR_INFOZEILE;
  else if (c == 0x1f || c == 0x21)
    id = TXT_ZM_POLITIK_SCHMIED_UND_TISCHLER_INFOZEILE;
  else if (c == 0x20)
    id = TXT_ZM_POLITIK_STEINMETZ_INFOZEILE;
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_GuildLevel2Listener, 0x67fff) != 0) {
    kasse = sv_RegisterNamePlate(
        "ob_ZUNFTKASSE", txt_Ptrs[TXT_MN_ZUNFTHAUS_GILDENKASSE_INFOZEILE],
        0x16);
    r = amt_CanUseMayorPower3(&ai_Chars[ai_PlayerId]);
    if (r != 0 && id != 0)
      level3 = sv_RegisterNamePlate("contact_ZUNFTLEVEL3", txt_Ptrs[id], 0x16);
    if (ai_ClickedObject != 0) {
      if (ai_ClickedObject == kasse)
        ai_GuildCashPayWindow(building);
      else if (ai_ClickedObject == level3)
        ai_GuildLevel3Entry();
    }
  }
}
/* 0x5a1a60, the guild level 1 listener, the room 0x138 handler of the enter-building driver (144 B): with the
   guild office level power (0x4e94a0, the player) set, the pump 0x5309a0 (0x5a1a60, 0x67fff) looks up the
   "contact_ZUNFTLEVEL1" plate (txt_Ptrs[TXT_ZM_PREIS_INFOZEILE], class 0x16) and a click on it opens the guild level 1 window
   (0x5a1000) */

void ai_GuildLevel1Listener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *c = 0;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_GuildLevel1Listener, 0x67fff) != 0) {
    if (amt_MayorBonusStep(&ai_Chars[ai_PlayerId]) != 0)
      c = sv_RegisterNamePlate("contact_ZUNFTLEVEL1",
                               txt_Ptrs[TXT_ZM_PREIS_INFOZEILE], 0x16);
    if (ai_ClickedObject != 0 && ai_ClickedObject == c)
      ai_GuildLevel1Window(building);
  }
}

int _ftol();

/* 0x5a1af0, the church donation window "Locations\Kirche\Spenden" of the church bld (not for an unowned church or
   the player's own): the donation box is the church's object 0xe8. The least donation is a hundredth of the worth
   of the player and the owner together (each at least 1: the windows.h max macro calls gm_GetWorth twice); a player
   whose goods value is below it gets the text 0x1987, else the text 0x1988 with an amount slider (from the least
   donation up to ai_AmountLimit of the goods value) and the give / cancel buttons (text 0x1989). Give moves the
   amount (gm_PlayerFactor) into the box when sv_CheckGoodAmount allows it, raises the owner's relation to the player
   by amount * 255 / the worth total and every other character of the owner's faith by a fifth of that, and
   shows the texts 0x1986 / 0x198a; the window closes on give, cancel or a right click */

void ai_DonationWindow(AIBLD *bld) {
  int money;
  int cancelBtn;
  int giveBtn;
  AIOBJ *box;
  int slider;
  /* @original win's initializer emits no code; it moves win's first reference, which orders VC6's
     reloads after the gift path's message box: the original reloads win (edi) before bld (ebx) */
  int win = 0;
  int gift;
  float total;
  char text[0x200];
  int least;
  int ok;
  int v;
  int i;
  float rel;

  ok = 0;
  cancelBtn = giveBtn = slider = -1;
  if (bld == 0 || bld->owner == 0xffff || bld->owner == ai_PlayerId)
    return;
  box = gm_Query(bld->objList, 2, 6, 0, 0xe8);
  if (box == 0)
    return;
  total = (float)(max(gm_GetWorth(ai_PlayerId), 1) +
                  max(gm_GetWorth(bld->owner), 1));
  least = (int)(total * 0.01f);
  money = gm_GetGoodsValue(&ai_Chars[ai_PlayerId]);
  if (money >= least)
    ok = 1;
  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Spenden");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_SPENDENKAESTCHEN_MENU);
  if (!ok) {
    io_PrintText(TXT_MN_SPENDENKAESTCHEN_MENU + 1, ai_PlayerId,
                 ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood * 2 +
                     TXT_OBJ_KEIN_OBJEKT_NAME);
  } else {
    int amount;

    v = io_PrintText(TXT_MN_SPENDENKAESTCHEN_MENU + 2, ai_PlayerId, bld->owner,
                     TXT_RELIGION_KATHOLIKEN,
                     ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood * 2 +
                         TXT_OBJ_KEIN_OBJEKT_NAME);
    ai_AmountLimit(least, money, 0x20, &amount);
    slider = d2_GetWinObj(win, 1, v);
    d2_SetObjValue(slider, gm_ConvertMoney(least, ai_OwnPlayer),
                   gm_ConvertMoney(amount, ai_OwnPlayer),
                   gm_ConvertMoney(least, ai_OwnPlayer));
    d2_SetForm(win, 2);
    v = io_PrintText(TXT_MN_SPENDENKAESTCHEN_MENU + 3);
    giveBtn = d2_GetWinObj(win, 2, v);
    cancelBtn = d2_GetWinObj(win, 2, v + 1);
  }
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == giveBtn) {
        gift = d2_GetObjValue(slider);
        gift = gm_PlayerFactor(gift, ai_OwnPlayer);
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], gift, ai_OwnPlayer) !=
            0) {
          cm_SendMoveGoods(box->objId, ai_Chars[ai_PlayerId].netId,
                           ai_OwnPlayer, gift);
          rel = (float)(gift * 0xff) / total;
          cm_SendRelations(ai_Chars[ai_PlayerId].netId,
                           ai_Chars[bld->owner].netId, (int)rel, 1);
          rel = rel * 0.2f;
          for (i = 0; i < 0x300; i++) {
            if (i != ai_PlayerId && ai_Chars[i].netId != -1 &&
                ai_Chars[i].netId != ai_Chars[bld->owner].netId &&
                ai_Chars[bld->owner].faith == ai_Chars[i].faith)
              cm_SendRelations(ai_Chars[ai_PlayerId].netId, ai_Chars[i].netId,
                               (int)rel, 1);
          }
          txt_Format(text, (intptr_t)"%s%s", TXT_MN_SPENDENKAESTCHEN_MENU,
                     TXT_MN_SPENDENKAESTCHEN_MENU + 4);
          sv_MessageBox((intptr_t)text, 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_DonationWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

void ai_Top5Window();

/* 0x5a1f70, the indulgence window "Locations\Kirche\Ablass2" of the church bld: the player's guilt
   (gv_CulpritGuilt) sets the price, guilt * x * the player's worth * 0.005 with x = 1.5 in the player's own church,
   else (200 - the owner's liking of the player) / 100; a tenth of it, kept within 3200 .. 320000 (the windows.h
   min / max macros), halved when the player carries the good 0x2c6. With a price the texts 0x1962 (the graves
   gv_CountOwnedGraves counts, the price) and the buy button 0x1963, else the text 0x1961. Buying (when
   sv_CheckGoodAmount allows it) adds the price to the player's donations (+0x1ac), retires the crimes
   (gv_RetireCrimesOf), pays the price; in another's church the owner gets price / log10(price) and the news
   (ai_ShowIndulgenceNews); waits for the payment's slot, shows the text 0x1964 (the donations, gm_DonationRank)
   and opens the top five list (ai_Top5Window) after the window */

void ai_IndulgenceWindow(AIBLD *bld, AIOBJ *room) {
  int price;
  int guilt;
  int win;
  int buyBtn;
  int graves;
  char buf[0x200];
  int gain;
  int slot;
  int bought;
  float worth;
  float x;
  AICHAR *me;

  buyBtn = -1;
  price = 0;
  graves = gv_CountOwnedGraves(ai_Chars[ai_PlayerId].netId);
  guilt = gv_CulpritGuilt(ai_Chars[ai_PlayerId].netId);
  if (guilt != 0) {
    worth = gm_GetWorth(ai_PlayerId) * 0.005f;
    x = 1.5f;
    if (bld->owner != ai_PlayerId)
      x = (200.0f - gm_Liking(ai_PlayerId, bld->owner, 1)) * 0.01f;
    price = (int)(guilt * x * worth);
    price = (int)min(max(price * 0.1, 3200.0), 320000.0);
    if (ai_InventoryHas(&ai_Chars[ai_PlayerId], 0x2c6))
      price /= 2;
  }
  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Ablass2");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_ABLASSKAUF_MENU);
  if (price > 0) {
    io_PrintText(TXT_MN_ABLASSKAUF_MENU + 2, graves, price);
    d2_SetForm(win, 2);
    buyBtn = d2_GetWinObj(win, 2, io_PrintText(TXT_MN_ABLASSKAUF_MENU + 3));
  } else {
    io_PrintText(TXT_MN_ABLASSKAUF_MENU + 1, ai_PlayerId);
  }
  d2_ClickId = -1;
  bought = 0;
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1 && d2_PointerObj == buyBtn &&
               sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price,
                                  ai_OwnPlayer) != 0) {
      me = &ai_Chars[ai_PlayerId];
      cm_BeginFieldBlock(me, me->netId);
      cm_AddFieldValues(4, 1, 0x1ac, &price);
      cm_SendFieldDeltas();
      gv_RetireCrimesOf(me->netId, graves);
      if (bld->owner != 0xffff && bld->owner != ai_PlayerId) {
        gain = (int)((float)price / log10(price));
        cm_SendMoveGoods(-1, me->netId, ai_OwnPlayer, price);
        slot = cm_SendMoveGoods(ai_Chars[bld->owner].netId, -1, ai_OwnPlayer,
                                gain);
        ai_ShowIndulgenceNews(me, &ai_Chars[bld->owner], bld, gain, price);
      } else {
        slot = cm_SendMoveGoods(-1, me->netId, ai_OwnPlayer, price);
      }
      while (slot != -1 && cm_GetSlotState(slot) == 0)
        sv_PumpNet();
      txt_Format(buf, TXT_MN_ABLASSKAUF_TOP5, me->donated,
                 gm_DonationRank(ai_PlayerId, 0));
      sv_MessageBox((intptr_t)buf, 0x100);
      bought = 1;
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_IndulgenceWindow, 0x677c7) != 0);
  d2_CloseView(win);
  if (bought)
    ai_Top5Window();
  else
    sv_CameraFollow();
}

/* 0x5a23a0, the baptism window "Locations\Kirche\Taufe" of the church bld: the fee is a hundredth of the
   player's worth (gm_GetWorth). In the player's own church the fee is fifteen times that: the text 0x1976 (the
   player, the fee, the other faith's name 0x197a + 1 - faith, + 2 from the year 0x75 on) and the buttons 0x1977;
   converting (when sv_CheckGoodAmount allows it) pays the fee, flips the faith of the player and of the
   relatives [3..7] (gm_FindChar), shows the news 0x1978 (the player, bld, the faith's name) to every other
   character of the kinds 6 / 7 (he_ShowNews 0x5fe) and the text 0x1979. In a church of another faith the text
   0x1971 (the owner's faith) and the buttons 0x1972; converting pays the fee to the owner, takes the owner's
   faith, sends the owner of the kinds 6 / 7 the news 0x1974 (0x5ff) and shows the text 0x1973. In a church of
   the player's faith only the text 0x1970 */
void ai_BaptismWindow(AIBLD *bld, AIOBJ *room) {
  AICHAR *me = &ai_Chars[ai_PlayerId];
  AICHAR *owner;
  AICHAR *c;
  AICHAR *rel;
  int price;
  int win;
  int textId;
  int convertBtn;
  int cancelBtn;
  int faith;
  int i;
  char buf[0x200];

  price = (int)(gm_GetWorth(ai_PlayerId) * 0.01f);
  if (bld == 0 || bld->owner == 0xffff)
    return;
  if (bld->owner == ai_PlayerId) {
    price *= 15;
    win = d2_OpenForm(0, 0, "Locations\\Kirche\\Taufe");
    d2_SetPointerSprite(0, 0);
    d2_CentreViewWindows(win);
    d2_SetForm(win, 0);
    sv_FitForm(d2_LastWindow);
    d2_SetForm(win, 1);
    io_PrintText(TXT_MN_BESITZERTAUFE_MENU, me->id, price,
                 (ai_Time_rec.year >= 0x75 ? 0x197c : 0x197a) - me->faith + 1);
    d2_SetForm(win, 2);
    textId = io_PrintText(TXT_MN_BESITZERTAUFE_MENU + 1);
    convertBtn = d2_GetWinObj(win, 2, textId);
    cancelBtn = d2_GetWinObj(win, 2, textId + 1);
    d2_ClickId = -1;
    do {
      if (dm_L.rup != 0)
        sv_PopRequest = 1;
      if (d2_ClickId != -1) {
        if (d2_PointerObj == convertBtn) {
          if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) !=
              0) {
            faith = 1 - me->faith;
            cm_SendMoveGoodsUnchecked(-1, me->netId, 0, price);
            cm_BeginFieldBlock(me, me->netId);
            cm_AddFieldDelta(1, 1, 0xc, &faith);
            cm_SendFieldDeltas();
            for (i = 3; i <= 7; i++) {
              if (ai_Chars[ai_PlayerId].relatives[i] != -1 &&
                  (rel = gm_FindChar(ai_Chars[ai_PlayerId].relatives[i])) !=
                      0) {
                cm_BeginFieldBlock(rel, rel->netId);
                cm_AddFieldDelta(1, 1, 0xc, &faith);
                cm_SendFieldDeltas();
              }
            }
            txt_Format(buf, TXT_MN_BESITZERTAUFE_FB_ANDERE, me->id, bld,
                       (ai_Time_rec.year >= 0x75 ? 0x197c : 0x197a) + faith);
            for (i = 0; i < 768; i++) {
              c = &ai_Chars[i];
              if (c->netId != me->netId && (c->kind == 6 || c->kind == 7))
                he_ShowNews(c->netId, -1, buf, 0, 0x5fe, 0);
            }
            txt_Format(buf, TXT_MN_BESITZERTAUFE_FB_ICH,
                       (ai_Time_rec.year >= 0x75 ? TXT_MN23_TAUFE_SUB_1517
                                             : TXT_MN23_TAUFE_SUB) +
                           faith);
            sv_MessageBox((intptr_t)buf, 0);
            sv_PopRequest = 1;
          }
        } else if (d2_PointerObj == cancelBtn) {
          sv_PopRequest = 1;
        }
      }
    } while (sv_RunFrame(ai_BaptismWindow, 0x677c7) != 0);
    d2_CloseView(win);
    sv_CameraFollow();
    return;
  }
  owner = &ai_Chars[bld->owner];
  if (owner == 0)
    return;
  if (owner->faith == me->faith) {
    txt_Format(buf, TXT_MN_TAUFE_NO);
    sv_MessageBox((intptr_t)buf, 0);
    return;
  }
  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Taufe");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText(
      TXT_MN_TAUFE_MENU, me->id, price,
      (ai_Time_rec.year >= 0x75 ? TXT_MN23_TAUFE_SUB_1517 : TXT_MN23_TAUFE_SUB) +
          owner->faith);
  d2_SetForm(win, 2);
  textId = io_PrintText(TXT_MN_TAUFE_MENU + 1);
  convertBtn = d2_GetWinObj(win, 2, textId);
  cancelBtn = d2_GetWinObj(win, 2, textId + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == convertBtn) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) !=
            0) {
          faith = owner->faith;
          cm_SendMoveGoodsUnchecked(owner->netId, me->netId, 0, price);
          cm_BeginFieldBlock(me, me->netId);
          cm_AddFieldDelta(1, 1, 0xc, &faith);
          cm_SendFieldDeltas();
          if (owner->kind == 6 || owner->kind == 7) {
            txt_Format(buf, TXT_MN_TAUFE_EVENT_KIRCHENBESITZER, me->id, price);
            he_ShowNews(owner->netId, -1, buf, 0, 0x5ff, 0);
          }
          txt_Format(buf, TXT_MN_TAUFE_FB,
                     (ai_Time_rec.year >= 0x75 ? TXT_MN23_TAUFE_SUB_1517
                                           : TXT_MN23_TAUFE_SUB) +
                         owner->faith);
          sv_MessageBox((intptr_t)buf, 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_BaptismWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

void gm_DonationTop5(unsigned *ids, int *sc);

/* 0x5a28f0, the church's top five donors window "Locations\Kirche\Top5" (opened by ai_IndulgenceWindow after a
   purchase): each frame the five donors and their donations (gm_DonationTop5) are compared with the drawn ones;
   on a change the frame 1 is redrawn with the header 0x196b and per donor a special-amount row (ai_AmountRowStatus /
   ai_DrawAmountRow, the row picture 0x5da), the text 0x196d (the id; TXT_NIEMAND without a record) and the
   donation 0x196e (ai_LeftAlignedText); a right click leaves */
void ai_Top5Window(void) {
  int i;
  int rowX;
  int win;
  int sum[5];
  unsigned id[5];
  int drawnSum[5];
  unsigned drawnId[5];
  char buf[0x200];
  LCAMOUNTROW rows[5];
  int changed;
  int half;
  int x;

  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Top5");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  changed = 1;
  d2_ClickId = -1;
  do {
    gm_DonationTop5(id, sum);
    for (i = 0; i < 5; i++) {
      if (drawnId[i] != id[i] || drawnSum[i] != sum[i])
        changed = 1;
      drawnId[i] = id[i];
      drawnSum[i] = sum[i];
      rows[i].rec = 0;
      if (id[i] != 0xffff)
        rows[i].rec = &ai_Chars[id[i]];
    }
    if (changed) {
      d2_SetForm(win, 1);
      d2_RemoveWindowObjects(d2_LastWindow, 1);
      io_PrintText(TXT_MN_TOP5_UEBERSICHT);
      half = d2_LastWindowPtr->w / 2;
      rowX = half - d2_Pics[0x5da].w - 0x87;
      x = half - 100;
      for (i = 0; i < 5; i++) {
        rows[i].y = 0x34 + i * 0x4c - 8;
        rows[i].x = rowX;
        rows[i].pickable = rows[i].rec != 0;
        ai_AmountRowStatus(&rows[i]);
        rows[i].pickable = rows[i].rec != 0;
        ai_DrawAmountRow(rows[i].x, rows[i].y, d2_LastWindow, &rows[i]);
        if (rows[i].rec != 0)
          txt_Format(buf, TXT_MN_TOP5_UEBERSICHT + 2, id[i]);
        else
          strcpy(buf, txt_Ptrs[TXT_NIEMAND]);
        ai_LeftAlignedText(buf, x, 0x34 + i * 0x4c,
                           d2_LastWindowPtr->w - x + 0x14, 0x53);
        txt_Format(buf, TXT_MN_TOP5_UEBERSICHT + 3, sum[i]);
        ai_LeftAlignedText(buf, x, 0x34 + i * 0x4c + 0x19,
                           d2_LastWindowPtr->w - x + 0x14, 0x53);
      }
      changed = 0;
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_Top5Window, 0x677c7) != 0);
  sv_CameraFollow();
  d2_CloseView(win);
}

/* 0x5a2b60, the confession window "Locations\Kirche\Beichte" of the church bld (none without an owner): the text
   0x197f; without graves of the player's (gv_CountOwnedGraves) the text 0x1980, else the text 0x1981 (the
   graves) with the amount slider (2 .. 6, step 2) and the buttons 0x1982 (confess) / 0x1983 (cancel). Confessing
   (when sv_CheckMoney allows the amount) pays the amount (gm_SendMoneyDelta); in another's church the owner gets 1
   and the news (ai_ShowPaymentNews); it retires amount / 2 crimes (gv_RetireCrimesOf) and shows the text 0x1984 */
void ai_ConfessionWindow(AIBLD *bld) {
  int active = 0;
  int confessBtn = -1;
  int cancelBtn = -1;
  int slider = -1;
  int graves;
  int win;
  int amount;
  AICHAR *me;

  if (bld->owner == 0xffff)
    return;
  graves = gv_CountOwnedGraves(ai_Chars[ai_PlayerId].netId);
  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Beichte");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_BEICHTE_MENU);
  if (graves != 0) {
    slider =
        d2_GetWinObj(win, 1, io_PrintText(TXT_MN_BEICHTE_MENU + 2, graves));
    d2_SetObjValue(slider, 2, 6, 2);
    confessBtn = d2_GetWinObj(win, 1, io_PrintText(TXT_MN_BEICHTE_MENU + 3));
    cancelBtn = d2_GetWinObj(win, 1, io_PrintText(TXT_MN_BEICHTE_MENU + 4));
    active = 1;
    d2_ClickId = -1;
  } else {
    io_PrintText(TXT_MN_BEICHTE_MENU + 1);
    d2_ClickId = -1;
  }
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1 && active) {
      if (d2_PointerObj == confessBtn) {
        me = &ai_Chars[ai_PlayerId];
        amount = d2_GetObjValue(slider);
        if (sv_CheckMoney(me, amount) != 0) {
          gm_SendMoneyDelta(me->netId, -amount);
          if (bld->owner != 0xffff && bld->owner != ai_PlayerId) {
            gm_SendMoneyDelta(ai_Chars[bld->owner].netId, 1);
            ai_ShowPaymentNews(&ai_Chars[ai_PlayerId], &ai_Chars[bld->owner],
                               bld);
          }
          gv_RetireCrimesOf(me->netId, amount / 2);
          sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_BEICHTE_MENU + 5], 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_ConfessionWindow, 0x677c7) != 0);
  sv_CameraFollow();
  d2_CloseView(win);
}

/* 0x5a2de0, the confession listener, the room 0xf2 handler of the enter-building driver (128 B): the pump
   0x5309a0 (0x5a2de0, 0x67fff) looks up the "contact_BEICHTE" plate (txt_Ptrs[TXT_MN_BEICHTE_INFOZEILE], class 0x16) while the
   building permission 0x200 (0x6f231c) is clear and a click on it opens the confession window (0x5a2b60) */

void ai_ConfessionListener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *c = 0;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_ConfessionListener, 0x67fff) != 0) {
    if ((ai_BuildingPerms & 0x200) == 0)
      c = sv_RegisterNamePlate("contact_BEICHTE",
                               txt_Ptrs[TXT_MN_BEICHTE_INFOZEILE], 0x16);
    if (ai_ClickedObject != 0 && (ai_BuildingPerms & 0x200) == 0 &&
        ai_ClickedObject == c)
      ai_ConfessionWindow(building);
  }
}

int cm_SendGroupState();
int cm_FlushSendQueue();
int cm_ReceiveMessages();
int cm_ExecCommands();

/* 0x5a2e60, the sermon window "Locations\Kirche\Predigt" of the player's own church bld: its sermon object (gm_Query
   kind 0x1b5 of the objList; made by cm_SendObject1b5 with every setting -1 when missing) and its event 0x2b
   (posted when missing, its slot awaited) give the state: 0 (sermons not paid for), 2 (a sermon with a priest,
   gm_FindChar), 1 (none set), 3 (the building or its ownership gone: the window closes); every 100 ticks of d3_Time
   it is read again. State 0: the text 0x19a5 (the event's end) and the buttons 0x19a6: paying 1 (sv_CheckMoney /
   gm_SendMoneyDelta) sets AISERMON.enabled. State 1: the text 0x19a0 and the buttons 0x19a1: the first (enabled
   while the event's stage is below 1) picks a priest (ai_AmountMenu, the gypsy filter, the text 0x19a2) and sets
   the two random texts (util_Random 8). State 2: the text 0x198e (the end, the texts 0x1990 + text1 / 0x1998 +
   text2, the priest) with the priest's amount row and the buttons 0x198f: the first clears the sermon. Each
   change waits for its slot (sv_RunFrame) */
void ai_SermonWindow(AIBLD *bld) {

  char text1;
  char text2;
  int state;
  AIJOB *ev;
  int cancelBtn;
  AICHAR *priest;


  int payBtn;
  int pickBtn;
  int clearBtn;
  unsigned long lastTime;
  LCAMOUNTROW row;
  AMOUNTCFG cfg;
  char title[0x20];
  AIMSG msg;
  G17B7 settings;
  AIOBJ *sermon;
  int win;
  int changed;
  int i;
  int slot;

  pickBtn = 0;
  clearBtn = 0;
  cancelBtn = 0;
  payBtn = 0;
  if (bld == 0 || bld->owner == 0xffff || bld->owner != ai_PlayerId)
    return;
  sermon = gm_Query(bld->objList, 1, 0, 0x1b5);
  if (sermon == 0) {
    settings.sermon.text1 = -1;
    settings.sermon.text2 = -1;
    settings.sermon.priest = -1;
    sermon = (AIOBJ *)cm_GetSlotValue(cm_SendObject1b5(bld->id, settings));
    while (cm_SendGroupState() == 0) {
      cm_FlushSendQueue();
      cm_ReceiveMessages();
      cm_ExecCommands();
    }
  }
  ev = he_FindEvent(2, 0, 0x2b, 3, bld->id);
  if (ev == 0) {
    msg.type = 0x2b;
    msg.time = ai_Time_rec;
    msg.flags = 2;
    msg.to = ai_PlayerChar->netId;
    msg.fromId = bld->id;
    msg.tavern.mode = 0;
    slot = cm_SendLongMessage(&msg);
    while (slot != -1 && cm_GetSlotState(slot) == 0)
      sv_RunFrame(0, 0x677c7);
    ev = (AIJOB *)cm_GetSlotValue(slot);
  }
  priest = 0;
  if (sermon->sermon.enabled == 0)
    state = 0;
  else if (sermon->sermon.text1 != -1 && sermon->sermon.text2 != -1 &&
           (priest = gm_FindChar(sermon->sermon.priest)) != 0)
    state = 2;
  else
    state = 1;
  win = d2_OpenForm(0, 0, "Locations\\Kirche\\Predigt");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  changed = 1;
  d2_ClickId = -1;
  lastTime = d3_Time;
  do {
    if (d3_Time - lastTime > 100 && state != 3) {
      lastTime = d3_Time;
      changed = 1;
      sermon = gm_Query(bld->objList, 1, 0, 0x1b5);
      if (sermon != 0 && bld->owner == ai_PlayerId) {
        if (sermon->sermon.enabled == 0) {
          state = 0;
        } else if (sermon->sermon.text1 != -1 && sermon->sermon.text2 != -1 &&
                   sermon->sermon.priest != -1) {
          priest = gm_FindChar(sermon->sermon.priest);
          if (priest != 0)
            state = 2;
          else
            state = 1;
        }
      } else {
        state = 3;
        changed = 0;
      }
    }
    if (changed && state != 3) {
      payBtn = -1;
      clearBtn = -1;
      pickBtn = -1;
      cancelBtn = -1;
      if (state == 0) {
        d2_SetForm(win, 1);
        io_PrintText((intptr_t)"$C");
        io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_GOTTESDIENST_START, 1,
                     &ev->end);
        d2_SetForm(win, 2);
        io_PrintText((intptr_t)"$C");
        i = io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_GOTTESDIENST_START +
                         1);
        payBtn = d2_GetWinObj(win, 2, i);
        cancelBtn = d2_GetWinObj(win, 2, i + 1);
      } else if (state == 1) {
        d2_SetForm(win, 1);
        d2_RemoveWindowObjects(d2_LastWindow, 1);
        io_PrintText((intptr_t)"$C");
        io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_KEIN_THEMA, &ev->end);
        d2_SetForm(win, 2);
        d2_RemoveWindowObjects(d2_LastWindow, 1);
        io_PrintText((intptr_t)"$C");
        i = io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_KEIN_THEMA + 1);
        pickBtn = d2_GetWinObj(win, 2, i);
        cancelBtn = d2_GetWinObj(win, 2, i + 1);
        if (ev->stage > 0)
          d2_SetObjEnabled(pickBtn, 0);
        else
          d2_SetObjEnabled(pickBtn, 1);
      } else if (state == 2) {
        d2_SetForm(win, 1);
        d2_RemoveWindowObjects(d2_LastWindow, 1);
        io_PrintText((intptr_t)"$C");
        io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_THEMA_BESTIMMT, &ev->end,
                     sermon->sermon.text1 + TXT_MN_GOTTESDIENST_INIT_A,
                     sermon->sermon.text2 + 0x1998, priest->id);
        row.x = d2_LastWindowPtr->w / 2 - d2_Pics[0x5da].w / 2;
        row.y = 0xc3;
        row.pickable = 1;
        row.rec = priest;
        ai_AmountRowStatus(&row);
        ai_AmountRow(row.x, row.y, d2_LastWindow, 0x54, &row, 1);
        d2_SetForm(win, 2);
        d2_RemoveWindowObjects(d2_LastWindow, 1);
        io_PrintText((intptr_t)"$C");
        i = io_PrintText(TXT_MN_GOTTESDIENST_INIT_KANZEL_THEMA_BESTIMMT + 1);
        clearBtn = d2_GetWinObj(win, 2, i);
        cancelBtn = d2_GetWinObj(win, 2, i + 1);
        if (ev->stage > 0)
          d2_SetObjEnabled(clearBtn, 0);
        else
          d2_SetObjEnabled(clearBtn, 1);
      }
      changed = 0;
    }
    if (dm_L.rup != 0 || state == 3) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == payBtn) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 1) != 0) {
          char enabled;

          enabled = 1;
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -1);
          cm_BeginFieldBlock(sermon, sermon->objId);
          cm_AddFieldDelta(1, 1, 0x22, &enabled);
          slot = cm_SendFieldDeltas();
          changed = 1;
          state = 1;
          while (slot != -1 && cm_GetSlotState(slot) == 0)
            sv_RunFrame(0, 0x677c7);
        }
      } else if (d2_PointerObj == pickBtn) {
        memset(&cfg, 0, sizeof(cfg));
        cfg.mode = 0x400;
        cfg.kind = 6;
        cfg.classMask[0] = (unsigned int)gypsyFilter;
        cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
        txt_Format(title, TXT_MN_GOTTESDIENST_INIT_KANZEL_KEIN_THEMA_JA);
        priest = ai_AmountMenu(&cfg, title, 0, 0);
        sermon = gm_Query(bld->objList, 1, 0, 0x1b5);
        if (priest != 0 && priest->netId != -1 && sermon != 0) {
          text1 = util_Random(8);
          text2 = util_Random(8);
          cm_BeginFieldBlock(sermon, sermon->objId);
          cm_AddFieldDelta(4, 1, 0x1e, &priest->netId);
          cm_SendFieldDeltas();
          cm_BeginFieldBlock(sermon, sermon->objId);
          cm_AddFieldDelta(1, 1, 0x1c, &text1);
          cm_SendFieldDeltas();
          cm_BeginFieldBlock(sermon, sermon->objId);
          cm_AddFieldDelta(1, 1, 0x1d, &text2);
          slot = cm_SendFieldDeltas();
          state = 2;
          changed = 1;
          while (slot != -1 && cm_GetSlotState(slot) == 0)
            sv_RunFrame(0, 0x677c7);
        }
      } else if (d2_PointerObj == clearBtn) {
        signed char noText1;
        signed char noText2;
        int noPriest;

        noText1 = -1;
        noText2 = -1;
        noPriest = -1;
        cm_BeginFieldBlock(sermon, sermon->objId);
        cm_AddFieldDelta(4, 1, 0x1e, &noPriest);
        cm_SendFieldDeltas();
        cm_BeginFieldBlock(sermon, sermon->objId);
        cm_AddFieldDelta(1, 1, 0x1c, &noText1);
        cm_SendFieldDeltas();
        cm_BeginFieldBlock(sermon, sermon->objId);
        cm_AddFieldDelta(1, 1, 0x1d, &noText2);
        slot = cm_SendFieldDeltas();
        changed = 1;
        state = 1;
        while (slot != -1 && cm_GetSlotState(slot) == 0)
          sv_RunFrame(0, 0x677c7);
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_SermonWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x5a36c0, the production contact of the room 0xf7, the writing desk (330 B): the pump 0x5309a0 (0x5a36c0,
   0x67fff) runs the market contact (0x58f510, the building) each frame and, while the building permission 0x200
   (0x6f231c) is set, looks up the plates "contact_PRODUKTION_SCHREIBEN" (txt_Ptrs[TXT_HILFE_CONTACT_PRODUKTION_SCHREIBEN], class 0x13),
   "contact_LAGER" (class 0xe), "contact_TRANSPORT" (class 0x15), "ob_PERSONALBUCH" (class 0xc) and
   "ob_MEISTERBRIEF" (class 0xc); a click opens the personnel book (0x5aab80), the store window (0x5b26b0, the
   building's object list), the production window (0x58bd60), the transport window (0x5af1a0) or the master
   letter (0x5c3200) */

void ai_ProductionWriteContact(AIBLD *building, AIOBJ *room) {
  D3OBJECT *meisterbrief = 0;
  D3OBJECT *lager = 0;
  D3OBJECT *schreiben = 0;
  D3OBJECT *personalbuch = 0;
  D3OBJECT *transport = 0;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_ProductionWriteContact, 0x67fff) != 0) {
    ai_MarketContact(building);
    if ((ai_BuildingPerms & 0x200) != 0) {
      schreiben = sv_RegisterNamePlate(
          "contact_PRODUKTION_SCHREIBEN",
          txt_Ptrs[TXT_HILFE_CONTACT_PRODUKTION_SCHREIBEN], 0x13);
      lager = sv_RegisterNamePlate("contact_LAGER",
                                   txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      transport = sv_RegisterNamePlate(
          "contact_TRANSPORT", txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
      personalbuch = sv_RegisterNamePlate(
          "ob_PERSONALBUCH", txt_Ptrs[TXT_OBJ_PERSONALBUCH_NAME], 0xc);
      meisterbrief = sv_RegisterNamePlate(
          "ob_MEISTERBRIEF", txt_Ptrs[TXT_OBJ_MEISTERBRIEF_NAME], 0xc);
    }
    if (ai_ClickedObject != 0 && (ai_BuildingPerms & 0x200) != 0) {
      if (ai_ClickedObject == personalbuch)
        ai_PersonnelBook(building, "ob_PERSONALBUCH");
      else if (ai_ClickedObject == lager)
        ai_StorageWindow(building, building->objList);
      else if (ai_ClickedObject == schreiben)
        ai_ProductionWindow(building);
      else if (ai_ClickedObject == transport)
        ai_OpenTransport(building);
      else if (ai_ClickedObject == meisterbrief)
        ai_MasterLetterWindow(building);
    }
  }
}
/* 0x5a3810, the church listener, the rooms 0xe5 / 0xe6 handler of the enter-building driver (412 B): the
   pump 0x5309a0 (0x5a3810, 0x67fff); with the building permission 0x200 (0x6f231c) the plates
   "contact_PREDIGT" (txt_Ptrs[TXT_MN_GOTTESDIENST_INIT_INFOZEILE]) and "ob_WEIHWASSERBECKEN" (txt_Ptrs[TXT_MN_BESITZERTAUFE_INFOZEILE], both class 0x16); for a
   building of another owner (the owner slot neither the player nor 0xffff) the confession room (0x4ffe90 on
   the building's object list, 2, 6, 0, 0xf2) and the plates "ob_KIRCHE_BEICHTSTUHLRAUM" (txt_Ptrs[TXT_MN_BEICHTE_INFOZEILE]),
   "ob_SPENDENKAESTCHEN" (txt_Ptrs[TXT_MN_SPENDENKAESTCHEN_INFOZEILE]) and "ob_WEIHWASSERBECKEN"; with no click, the key '0' (0x1468410)
   and gm_AllowAll (0x6f2448) set the confession window opens itself; the clicks open the sermon window
   (0x5a2e60), the baptism window (0x5a23a0, the room) or the confession / donation windows (0x5a2b60 / 0x5a1af0) */

void ai_ChurchListener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *beichtstuhl = 0;
  D3OBJECT *spendenkasten = 0;
  D3OBJECT *predigt = 0;
  D3OBJECT *becken = 0;
  AIOBJ *confessionRoom;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_ChurchListener, 0x67fff) != 0) {
    if ((ai_BuildingPerms & 0x200) != 0) {
      predigt = sv_RegisterNamePlate(
          "contact_PREDIGT", txt_Ptrs[TXT_MN_GOTTESDIENST_INIT_INFOZEILE],
          0x16);
      becken =
          sv_RegisterNamePlate("ob_WEIHWASSERBECKEN",
                               txt_Ptrs[TXT_MN_BESITZERTAUFE_INFOZEILE], 0x16);
    }
    if (building->owner != ai_PlayerId && building->owner != 0xffff) {
      confessionRoom = gm_Query(building->objList, 2, 6, 0, 0xf2);
      if (confessionRoom != 0)
        beichtstuhl =
            sv_RegisterNamePlate("ob_KIRCHE_BEICHTSTUHLRAUM",
                                 txt_Ptrs[TXT_MN_BEICHTE_INFOZEILE], 0x16);
      else
        beichtstuhl = 0;
      spendenkasten = sv_RegisterNamePlate(
          "ob_SPENDENKAESTCHEN", txt_Ptrs[TXT_MN_SPENDENKAESTCHEN_INFOZEILE],
          0x16);
      becken =
          sv_RegisterNamePlate("ob_WEIHWASSERBECKEN",
                               txt_Ptrs[TXT_MN_BESITZERTAUFE_INFOZEILE], 0x16);
    }
    if (ai_ClickedObject != 0) {
      if ((ai_BuildingPerms & 0x200) != 0) {
        if (ai_ClickedObject == predigt)
          ai_SermonWindow(building);
        else if (ai_ClickedObject == becken)
          ai_BaptismWindow(building, room);
      }
      if (building->owner != ai_PlayerId) {
        if (ai_ClickedObject == beichtstuhl)
          ai_ConfessionWindow(building);
        if (ai_ClickedObject == spendenkasten)
          ai_DonationWindow(building);
        if (ai_ClickedObject == becken)
          ai_BaptismWindow(building, room);
      }
    } else {
      if (dii_Last == DIK_B && gm_AllowAll != 0)
        ai_ConfessionWindow(building);
    }
  }
}
/* 0x5a39b0, the church's top-5 / indulgence listener (141 B): the pump 0x5309a0 (this, 0x67fff) looks up
   "contact_TOP5" (0x1440768) and "contact_ABLASS" (0x144073c, both 0x16) and opens 0x5a28f0 / 0x5a1f70 */

void ai_ChurchContact(AIBLD *building, AIOBJ *arg) {
  D3OBJECT *top5;
  D3OBJECT *ablass;
  D3OBJECT *click;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_ChurchContact, 0x67fff) != 0) {
    top5 = sv_RegisterNamePlate("contact_TOP5", txt_Ptrs[TXT_MN_TOP5_INFOZEILE],
                                0x16);
    ablass = sv_RegisterNamePlate("contact_ABLASS",
                                  txt_Ptrs[TXT_MN_ABLASSKAUF_INFOZEILE], 0x16);
    click = ai_ClickedObject;
    if (click != 0) {
      if (click == top5)
        ai_Top5Window();
      else if (click == ablass)
        ai_IndulgenceWindow(building, arg);
    }
  }
}

/* 0x5a3a40, the dungeon plan window "locations\kerker\kerkerplan" (219 B): the room 0x4ffe90 (bld->objList,
   1, 0, 0xba); the window 0x4741f0 / 0x475600 / 0x475f70 (1) with the text 0x19ad, then every character
   record (ai_Chars + i * 0x21c up to gm_PlayerRecsArr) with gm_Homeless set gets the line 0x19ae (the count,
   its id) and, with no line, 0x19af; the pump 0x5309a0 (this, 0x677c7), the exit 0x52d7a0 / 0x4758f0 */
void ai_DungeonPlanWindow(AIBLD *bld) {
  AIOBJ *room;
  int win;
  int n = 0;
  int i;

  room = gm_Query(bld->objList, 1, 0, 0xba);
  if (room == 0)
    return;
  win = d2_OpenForm(0, 0, "locations\\kerker\\kerkerplan");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_KERKERPLAN_UEBERSCHRIFT);
  d2_SetForm(win, 1);
  for (i = 0; i < 0x300; i++) {
    if (gm_Homeless(&ai_Chars[i]) != 0)
      io_PrintText(TXT_MN_KERKERPLAN_MENUE, n++ + 1, ai_Chars[i].id);
  }
  if (n == 0)
    io_PrintText(TXT_MN_KERKERPLAN_MENUE + 1);
  for (;;) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (sv_RunFrame(ai_DungeonPlanWindow, 0x677c7) == 0)
      break;
  }
  sv_CameraFollow();
  d2_CloseView(win);
}
/* 0x5a3b20, the dungeon listener (100 B): the pump 0x5309a0 (this, 0x67fff) looks up "ob_KERKERPLAN" (0x1440870,
   class 0x16) and opens 0x5a3a40 (the dungeon plan window) */

void ai_DungeonContact(AIBLD *building, AIOBJ *room) {
  D3OBJECT *plan;

  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_DungeonContact, 0x67fff) != 0) {
    plan = sv_RegisterNamePlate("ob_KERKERPLAN",
                                txt_Ptrs[TXT_MN_KERKERPLAN_INFOZEILE], 0x16);
    if (ai_ClickedObject != 0 && ai_ClickedObject == plan)
      ai_DungeonPlanWindow(building);
  }
}

/* 0x5a3b90, the dungeon's bribe window "locations\kerker\kerker_bestechen" (from ai_DungeonBribeListener; bld is not
   read): the jailer is the holder of the office 0x11 (amt_GetFirstOffice, gm_FindChar); without one the text
   0x19b5, while the player's bribe event 0x39 runs the text 0x19b6 (the jailer). Else the text 0x19b1 (the city
   twice, the jailer) with the amount slider (0x96 .. the player's money in the city's coin, gm_ConvertMoney, step
   0xfa) and the bribe button: the bribe message 0x39 to the jailer (arg: the player's netId, the jailer's netId,
   the amount back in base money, gm_PlayerFactor) goes in the group "kerkermeister_bestechen" with the payment
   (cm_SendMoveGoods) */
void ai_DungeonBribeWindow(AIBLD *bld) {
  AMTREC office;
  int bribeBtn;
  char buf[0x800];
  AICHAR *jailer;
  int win;
  int textId;
  int slider;
  int money;

  if (amt_GetFirstOffice(0x11, &office) == 0)
    return;
  jailer = gm_FindChar(office.owner);
  if (jailer == 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_KERKER_BESTECHEN_KEIN_MEISTER], 0);
    sv_CameraFollow();
    return;
  }
  if (he_FindEvent(2, 0, 0x39, 2, ai_PlayerId) != 0) {
    txt_Format(buf, TXT_MN_KERKER_BESTECHEN_NOCH_NICHT, jailer->id);
    sv_MessageBox((intptr_t)buf, 0);
    sv_CameraFollow();
    return;
  }
  win = d2_OpenForm(0, 0, "locations\\kerker\\kerker_bestechen");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  textId = io_PrintText(TXT_MN_KERKER_BESTECHEN_MENUE, ai_OwnPlayer,
                        ai_OwnPlayer, jailer->id);
  slider = d2_GetWinObj(win, 1, textId);
  bribeBtn = d2_GetWinObj(win, 1, textId + 1);
  money = gm_CharMoney(ai_PlayerId);
  d2_SetObjValue(slider, 0x96, gm_ConvertMoney(money, ai_OwnPlayer), 0xfa);
  d2_SetPointerSprite(0, 0);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1 && d2_PointerObj == bribeBtn) {
      AIMSG msg;

      msg.type = 0x39;
      msg.to = jailer->netId;
      msg.fromId = -1;
      msg.flags = 9;
      msg.arg[0] = ai_Chars[ai_PlayerId].netId;
      msg.arg[1] = jailer->netId;
      msg.arg[2] = gm_PlayerFactor(d2_GetObjValue(slider), ai_OwnPlayer);
      cm_BeginGroup("kerkermeister_bestechen");
      cm_SendMoveGoods(jailer->netId, ai_Chars[ai_PlayerId].netId, ai_OwnPlayer,
                       msg.arg[2]);
      cm_SendLongMessage(&msg);
      cm_EndGroup("kerkermeister_bestechen");
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_DungeonBribeWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x5a3df0, the dungeon's bribe listener (245 B): the pump 0x5309a0 (this, the mask 0x677ff while the player's
   character is held (AICHAR.heldRounds), else 0x67fff) looks up "contact_BESTECHEN" (TXT_MN_KERKER_BESTECHEN_INFOZEILE, class
   0x10) only while it is held and opens the bribe window 0x5a3b90 for a known owner */

void ai_DungeonBribeListener(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *bribe = 0;
  int mask;

  sv_ReleaseNamePlates();
  mask = ai_Chars[ai_PlayerId].heldRounds > 0 ? 0x677ff : 0x67fff;
  while (sv_RunFrame(ai_DungeonBribeListener, mask) != 0) {
    if (ai_Chars[ai_PlayerId].heldRounds > 0)
      bribe = sv_RegisterNamePlate("contact_BESTECHEN",
                                   txt_Ptrs[TXT_MN_KERKER_BESTECHEN_INFOZEILE],
                                   0x10);
    if (ai_Chars[ai_PlayerId].heldRounds > 0 && ai_ClickedObject != 0 &&
        bld->owner != 0xffff && ai_ClickedObject == bribe)
      ai_DungeonBribeWindow(bld);
    mask = ai_Chars[ai_PlayerId].heldRounds > 0 ? 0x677ff : 0x67fff;
  }
}
/* 0x5a3ef0, an empty listener (28 B): the pump 0x5309a0 (this, 0x67fff) until it returns 0 */

void ai_DungeonEmptyListener(AIBLD *building, AIOBJ *room) {
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_DungeonEmptyListener, 0x67fff) != 0)
    ;
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 28's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after ai_DungeonEmptyListener, the unit's last
   function) are ours, the minimum that has the fitted key (112, 14):
   7 stores through p, 14 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_townwin_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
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
}
#endif
