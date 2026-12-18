/* crimewin.c -- Crime and law enforcement windows: burglary, espionage, attacks, kidnapping, the thieves' guild and
   the city watch. */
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
#include "crimewin.h"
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

/* unit split: the declarations of lc before the moved functions */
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
void ai_OpenAmountKindMenu(void);
void ai_OpenAgendaMenu(void);
int ai_PickNothing(
    AICHAR *c,
    int n); /* the unlinked pick callback below (sv_ReturnZero in the exe) */
int _ftol();
void ai_Top5Window();
void gm_DonationTop5(unsigned *ids, int *sc);
int cm_SendGroupState();
int cm_FlushSendQueue();
int cm_ReceiveMessages();
int cm_ExecCommands();

/* unit split: the definitions of lc the functions of crimewin use */
void ai_LayoutProdGoodsList(int view, int part, int pointer, AIBLD *bld);
void ai_ShowProdSlot(int view, int part, LCPRODSLOT *slot, int input, unsigned char side, AIBLD *bld);
void lc_PlayerInJail(void);
int ai_SearchResourceWindow(AIBLD *bld);
int ai_ExtractResourceWindow(AIBLD *bld);
void ai_Top5Window(void);
int ai_PickNothing(AICHAR *c, int n);

/* 0x5a3f10, the burglary window "locations\diebesgilde\diebesgilde_einbruch" (the map pick's callback: ai_MapPick
   calls it with its context, not read here, and the picked building bld): a protected building
   (he_NoProtectionEvent) gives the text 0x1a92 (the owner, bld), one beyond the rank the player's guild building
   allows (gm_BuildingRankGate) the text 0x19e5. Else the text 0x19e4 (the
   owner, bld) and the buttons: the first sends the burglary message 0x3f (to the player, arg: bld's id, the guild
   building's id; ids: the selected characters, AICHAR.selected) with snd_PlayFavourComment, or shows the text
   0x19e3 when none is selected, and clears the selection. Returns 1 when the first button was clicked */
int ai_BurglaryWindow(AIBLD *place, AIBLD *bld) {
  int done;
  int burgleBtn;
  AIMSG msg;
  char buf[0x400];
  AICHAR *owner;
  int win;
  int textId;
  int cancelBtn;
  int n;
  int i;

  done = 0;
  if (bld == 0)
    return 0;
  owner = &ai_Chars[bld->owner];
  if (he_NoProtectionEvent(bld) == 0) {
    txt_Format(buf, TXT_MN_RAEUBER_SCHUTZGELD_EVENT, bld->owner, bld);
    sv_MessageBox((intptr_t)buf, 0);
    return 0;
  }
  if (gm_BuildingRankGate(ai_PlayerBuilding, bld) == 0) {
    sv_MessageBox(
        (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_NICHT_MOEGLICH], 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_einbruch");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  textId = io_PrintText(TXT_MN_DIEBESGILDE_EINBRUCH_MENUE, owner->id, bld);
  burgleBtn = d2_GetWinObj(win, 1, textId);
  cancelBtn = d2_GetWinObj(win, 1, textId + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == burgleBtn) {
        n = 0;
        msg.type = HE_EINBRUCH;
        msg.flags = 1;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.arg[0] = bld->id;
        msg.arg[1] = ai_PlayerBuilding->id;
        memset(msg.ids, -1, sizeof(msg.ids));
        for (i = 0; i < 768; i++) {
          if (ai_Chars[i].selected != 0)
            msg.ids[n++] = ai_Chars[i].netId;
        }
        if (n != 0) {
          cm_SendLongMessage(&msg);
          snd_PlayFavourComment();
        } else {
          sv_MessageBox(
              (intptr_t)
                  txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_NIEMAND_SELEKTIERT],
              0);
        }
        sv_ClearSelection();
        sv_PopRequest = 1;
        done = 1;
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_BurglaryWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return done;
}
/* 0x5a4130, the burglary start of the thieves' guild hall, the click of its contact_EINBRUCH plate (158 B): a
   building whose character is free (0x520fe0) zeroes the 20-int map pick record, sets {+4 = 0x400, +8 =
   0xa07443b4, +0xc = 1, +0x10 = 7, +0x4c = 0x727}, opens the player bar (0x525220, the building) and the map
   pick 0x5b2180 (1, the record, the text 0x19e2, the burglary window 0x5a3f10, 0), then closes the bar
   (0x525440) and clears the selection (0x52ae40) */

void ai_BurglaryStart(AIBLD *building) {
  AMOUNTCFG req;
  char buf[0x80];
  int i;

  if (sv_CheckCharacterFlag(building) != 0)
    return;
  memset(&req, 0, sizeof(req));
  req.mode = 0x400;
  if (building == 0)
    return;
  sv_OpenPlayerBar(building, 0);
  txt_Format(buf, TXT_MN_DIEBESGILDE_EINBRUCH_STADTUEBERSICHT);
  req.option4c = 0x727;
  req.kind = 7;
  req.classMask[0] = 0xa07443b4;
  req.classMask[1] = 1;
  ai_MapPick(1, &req, buf, ai_BurglaryWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}

/* 0x5a41d0, the thieves' guild spying window "locations\diebesgilde\diebesgilde_spionage" (the map pick's callback:
   ai_MapPick calls it with its context, not read here, and the picked building target; nothing for none or an
   ownerless one). A building without a protection event (he_NoProtectionEvent 0) gives the text 0x1a92. The spy
   reports (objects 0xca) the player's building holds on other buildings and the player's running spy events 0x40
   on buildings no such report covers count against twice the level of the player's building type: at the limit
   the text 0x19fa. Else the text 0x19f7 (the owner, target) and the buttons: the first posts the spy message 0x40
   (the target, the guild building, up to eight selected characters as ids, flags 1; the text 0x1a5e when nobody
   is selected), the second and a right click close it. The selection is cleared after the window; returns 1 once
   the spying was ordered */
int ai_GuildSpyWindow(AIBLD *place, AIBLD *target) {
  int done;
  int uncovered;
  AIMSG msg;
  AIOBJ *reports[0x10];
  char limitText[0x100];
  char text[0x400];
  int win;
  int ok;
  int cancel;
  int base;
  int n;
  int i;
  AIBTYPE *type;
  AIBLD *bld;
  AIOBJ *o;
  AIJOB *ev;
  AICHAR *ch;

  bld = 0;
  uncovered = 0;
  done = 0;
  if (target == 0 || target->owner == 0xffff)
    return 0;
  if (he_NoProtectionEvent(target) == 0) {
    txt_Format(text, TXT_MN_RAEUBER_SCHUTZGELD_EVENT, target->owner, target);
    sv_MessageBox((intptr_t)text, 0);
    return 0;
  }
  n = 0;
  if (ai_PlayerBuilding != 0)
    bld = ai_PlayerBuilding;
  else if (ai_FallbackBuilding != 0)
    bld = ai_FallbackBuilding;
  type = &ai_BTypesPtr[ai_PlayerBuilding->type];
  if (bld != 0)
    for (o = gm_Query(bld->objList, 1, 0, ob_WEIHPLAKETTE_1); o != 0; o = gm_QueryNext())
      if (o->reportBld != target->id)
        reports[n++] = o;
  for (ev = he_FindEvent(2, 2, ai_PlayerId, 0, HE_GEB_SPIONAGE); ev != 0;
       ev = he_NextEvent()) {
    for (i = 0; i < n; i++)
      if (ev->bldId == reports[i]->reportBld)
        break;
    if (i >= n)
      uncovered++;
  }
  n += uncovered;
  if (n >= type->level * 2) {
    txt_Format(limitText, TXT_MN_DIEBESGILDE_SPIONAGE_MB_ZUVIEL, n,
               ai_PlayerBuilding);
    sv_MessageBox((intptr_t)limitText, 0);
    return 0;
  }
  ch = &ai_Chars[target->owner];
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_spionage");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_DIEBESGILDE_SPIONAGE_MENUE, ch->id, target);
  ok = d2_GetWinObj(win, 1, base);
  cancel = d2_GetWinObj(win, 1, base + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      memset(msg.ids, 0xff, sizeof(msg.ids));
      msg.type = HE_GEB_SPIONAGE;
      msg.flags = 1;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.arg[0] = target->id;
      msg.arg[1] = ai_PlayerBuilding->id;
      n = 0;
      for (i = 0; i < 0x300 && n < 8; i++)
        if (ai_Chars[i].selected != 0)
          msg.ids[n++] = ai_Chars[i].netId;
      if (n != 0) {
        cm_SendLongMessage(&msg);
        done = 1;
        snd_PlayFavourComment();
      } else
        sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT],
                      0);
      sv_PopRequest = 1;
    } else if (d2_PointerObj == cancel)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_GuildSpyWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_ClearSelection();
  return done;
}
/* 0x5a44e0, starts the espionage against the building bld (216 B): the character flag check 0x520fe0; the
   player bar (0x525220, bld, 0); the map-pick request {0, 0x400, (building class 0x13 ? 0x90010 : 0xa7fd43b4),
   the flag, 7, ..., 0x727} and 0x5b2180 (1, the request, the text 0x19f6, the callback 0x5a41d0, 0), then the
   bar close 0x525440 and the selection clear 0x52ae40 */

void ai_EspionageStart(AIBLD *bld) {
  AMOUNTCFG req;
  int i;
  char buf[0x400];

  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  memset(&req, 0, sizeof(req));
  req.mode = 0x400;
  if (bld == 0)
    return;
  sv_OpenPlayerBar(bld, 0);
  req.option4c = 0x727;
  req.kind = 7;
  if (ai_BTypesPtr[bld->type].kind == gt_STADTWACHE) {
    req.classMask[0] = 0x90010;
    req.classMask[1] = 0;
  } else {
    req.classMask[0] = 0xa7fd43b4;
    req.classMask[1] = 1;
  }
  txt_Format(buf, TXT_MN_DIEBESGILDE_SPIONAGE_STADTUEBERSICHT);
  ai_MapPick(1, &req, buf, ai_GuildSpyWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}

/* 0x5a45c0, the spy reports window "locations\diebesgilde\diebesgilde_informationen" of the guild building bld: the
   text 0x19fb, the delete button 0x1ba6 and the scrolled list (d2_GetViewWin 0x767). On a rebuild the list shows up
   to eight of bld's spy reports (objects 0xca) whose building still has an owner, each a radio row with the text
   0x19fc (the building type's name 0x427 + kind, the owner, the building, AIOBJ.reportStamp, its two
   gm_BuildingValues, reportKnow, reportGuard) and the building as the row's data; a report whose building is gone is
   deleted (cm_SendDeleteObject). The button moves the selected report out of bld (cm_SendMoveObject to -1),
   waits for its slot (sv_PumpNet) and rebuilds the list. The row counter is not reset by a rebuild */
void ai_SpyReportsWindow(AIBLD *bld) {
  int nRows;
  int j;
  int deleteBtn;
  int values[2];
  AIOBJ *reports[8];
  int rows[16];
  int win;
  int rebuild;
  int radio;
  int n;
  int sel;
  int slot;
  int row;
  AIOBJ *o;
  AIBLD *target;

  rebuild = 1;
  nRows = 0;
  radio = -1;
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_informationen");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_DIEBESGILDE_INFORMATIONEN_UEBERSCHRIFT);
  d2_SetPointerSprite(0, 0);
  d2_ClearInput();
  d2_SetForm(win, 3);
  deleteBtn = d2_GetWinObj(win, 3, io_PrintText(TXT_NEV_LOESCHEN));
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, d2_GetViewWin(win, 2), 0x767);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (rebuild) {
      memset(reports, 0, sizeof(reports));
      if (radio != -1) {
        d2_RadioClear(radio);
        radio = -1;
      }
      d2_SetForm(win, 2);
      io_PrintText((intptr_t)"$C");
      n = 0;
      for (o = gm_Query(bld->objList, 1, 0, ob_WEIHPLAKETTE_1); o != 0 && n < 8;
           o = gm_QueryNext()) {
        target = gm_BuildQuery(1, 1, o->reportBld);
        if (target != 0 && target->owner != 0xffff)
          reports[n++] = o;
      }
      for (j = 0; j < 8; j++) {
        o = reports[j];
        if (o == 0)
          continue;
        target = gm_BuildQuery(1, 1, o->reportBld);
        if (target != 0) {
          if (target->owner != 0xffff) {
            gm_BuildingValues(target, values);
            row = d2_GetWinObj(
                win, 2,
                io_PrintText(TXT_MN_DIEBESGILDE_INFORMATIONEN_MENUE,
                             target->type + 0x427, target->owner, target,
                             &o->reportStamp, values[0], values[1],
                             o->reportKnow, o->reportGuard));
            rows[nRows] = row;
            d2_Objs_ptr[row].user = target;
            if (radio == -1) {
              radio = d2_CreateRadioGroup(1, row);
              d2_Objs_ptr[row].checked = 1;
              d2_Objs_ptr[row].highlighted = 1;
              d2_Objs_ptr[row].user = target;
              d2_arRadios[radio].sel = 0;
            } else {
              d2_RadioAdd(radio, row);
            }
            nRows++;
          }
        } else {
          cm_SendDeleteObject(o->objId);
        }
      }
      rebuild = 0;
    }
    if (d2_ClickId != -1 && d2_PointerObj == deleteBtn && radio != -1 &&
        (sel = d2_RadioGetSel(radio)) >= 0) {
      slot = cm_SendMoveObject(bld->id, -1, reports[sel]->objId);
      while (cm_GetSlotState(slot) == CM_SLOT_PENDING)
        sv_PumpNet();
      rebuild = 1;
    }
  } while (sv_RunFrame(ai_SpyReportsWindow, 0x677c7) != 0);
  if (radio != -1)
    d2_RadioClear(radio);
  sv_CameraFollow();
  d2_CloseView(win);
}

/* 0x5a48d0, the thieves' guild hall's attack window (ai_AttackStart's map pick callback: its context, not read
   here, and the picked building target), in the form "locations\diebesgilde\taschendiebstahl" with the text 0x19ee
   (the target's owner); the first button orders the attack, the second and a right click close it. With an
   attack event 0x49 of the player's guild building already running on target, the selected scene characters
   join it (sv_MoveToGroup); else the attack message 0x49 (from the guild, flags 1, arg[0] the target, arg[1] the
   guild, up to eight selected scene characters as ids) is sent, or with nobody selected the text 0x1a49.
   Returns 1 once the attack was ordered */
int ai_AttackWindow(AIBLD *place, AIBLD *target) {
  int done;
  int ok;
  int cancel;
  AIMSG msg;
  int win;
  int base;
  int n;
  AICHAR **pp;
  AICHAR *ch;
  AIJOB *ev;

  done = 0;
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\taschendiebstahl");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_DIEBESGILDE_ANGRIFF_MENUE, target->owner, target);
  ok = d2_GetWinObj(win, 1, base);
  cancel = d2_GetWinObj(win, 1, base + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      for (ev = he_FindEvent(3, 0, HE_ANGRIFF, 2, ai_PlayerBuilding->owner, 3,
                             ai_PlayerBuilding->id);
           ev != 0; ev = he_NextEvent())
        if (ev->bldId == target->id)
          break;
      if (ev == 0) {
        msg.type = HE_ANGRIFF;
        msg.to = ai_Chars[ai_PlayerBuilding->owner].netId;
        msg.fromId = ai_PlayerBuilding->id;
        msg.time = ai_Time_rec;
        msg.flags = 1;
        msg.arg[0] = target->id;
        msg.arg[1] = ai_PlayerBuilding->id;
        memset(msg.ids, 0xff, sizeof(msg.ids));
        n = 0;
        for (pp = ai_SceneCharsEntries;
             (intptr_t)pp < (intptr_t)&ai_SceneCharsEntries[32] && n < 8;
             pp++) { /* signed compares (jl) */
          ch = *pp;
          if (ch != 0 && ch->selected != 0)
            msg.ids[n++] = ch->netId;
        }
        if (n == 0)
          sv_MessageBox(
              (intptr_t)txt_Ptrs[TXT_MN_TRAINIEREN_NIEMAND_SELEKTIERT], 0);
        else {
          done = 1;
          cm_SendLongMessage(&msg);
          snd_PlayFavourComment();
          sv_PopRequest = 2;
        }
      } else {
        done = 1;
        sv_PopRequest = 2;
        for (pp = ai_SceneCharsEntries; (intptr_t)pp < (intptr_t)&ai_SceneCharsEntries[32];
             pp++) {
          ch = *pp;
          if (ch != 0 && ch->selected != 0)
            sv_MoveToGroup(0, 0, ch->id, ev);
        }
      }
    } else if (d2_PointerObj == cancel)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_AttackWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return done;
}
/* 0x5a4b30, the attack start of the thieves' guild hall, the click of its contact_ANGRIFF plate (95 B): the
   20-int map pick record is zeroed, its +4 = 0x400, +8 = 0x90010 and +0x10 = 7; the player bar opens (0x525220,
   the building), the map pick runs (0x5b2180: 1, the record, the prompt text TXT_MN_DIEBESGILDE_ANGRIFF_STADTUEBERSICHT, the attack window
   ai_AttackWindow as callback, 0), then the player bar closes (0x525440) and the selection is cleared (0x52ae40) */

void ai_AttackStart(AIBLD *building) {
  AMOUNTCFG req;
  int i;

  memset(&req, 0, sizeof(req));
  req.mode = 0x400;
  req.kind = 7;
  req.classMask[0] = 0x90010;
  sv_OpenPlayerBar(building, 0);
  ai_MapPick(1, &req, txt_Ptrs[TXT_MN_DIEBESGILDE_ANGRIFF_STADTUEBERSICHT],
             ai_AttackWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}

/* 0x5a4b90, the thieves' guild's pickpocket gang window (ai_ThievesGuildListener; nothing when
   sv_CheckCharacterFlag refuses the building): the player bar of bld and the form
   "locations\diebesgilde\taschendiebstahl" with the text 0x19f0; the member list updates every frame. The first
   button sends the selected scene characters (up to six, collected over the clicks) as the gang message 0x61 from
   bld (to and leader the owner's netId, flags 1), clears the selection and closes; with nobody selected the text
   0x19e3. The second button and a right click close it; then the player bar closes and the camera follows again */
void ai_PickpocketGangWindow(AIBLD *bld) {
  AIMSG msg;
  int win;
  int n;
  AICHAR **pp;
  AICHAR *ch;

  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  sv_OpenPlayerBar(bld, 0);
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\taschendiebstahl");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_DIEBESGILDE_TDIEBSTAHL_MENUE);
  d2_ClickId = -1;
  memset(
      msg.ids, 0xff,
      6 * sizeof(
              int)); /* the gang's six members (AIJOB.gang*: AIJOB.ids[0..5]) */
  n = 0;
  do {
    sv_UpdateMemberList(bld);
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_ClickId == D2CLICK_TEXT) {
      for (pp = ai_SceneCharsEntries;
           (intptr_t)pp < (intptr_t)&ai_SceneCharsEntries[32] && n < 6;
           pp++) { /* signed compares (jl) */
        ch = *pp;
        if (ch != 0 && ch->selected != 0)
          msg.ids[n++] = ch->netId;
      }
      if (n != 0) {
        msg.type = HE_TASCHENDIEB;
        msg.to = ai_Chars[bld->owner].netId;
        msg.fromId = bld->id;
        msg.time = ai_Time_rec;
        msg.arg[10] =
            msg.to; /* 0x80: the gang's leader (the event's AIJOB.gangLeader, 0x54 further on) */
        msg.flags = 1;
        cm_SendLongMessage(&msg);
        snd_PlayFavourComment();
        sv_ClearSelection();
        sv_PopRequest = 1;
      } else
        sv_MessageBox(
            (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_NIEMAND_SELEKTIERT],
            0);
    } else if (d2_ClickId == 1)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_PickpocketGangWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_ClosePlayerBar();
  sv_CameraFollow();
}
/* 0x5a4d40, the thieves' guild listener (522 B, room 0x54 of the building driver 0x59e420): 0x52e190, the
   great sword object 0x449690 (0, 0xc0, 0) shown by 0x447300 only from the building type's level byte +0x247
   >= 2, then the pump 0x5309a0 (this, 0x67fff) fetches the contact_EINBRUCH / contact_GEBAEUDE_AUSSPIONIEREN /
   contact_ANGRIFF (only with the level byte >= 2) / contact_TASCHENDIEBSTAHL / ob_INFORMATIONSPERGAMENT plates
   through 0x52e1c0 when the mask 0x200 is set, ob_PERSONALBUCH / ob_MEISTERBRIEF when 0x400 is set, and
   dispatches the pending click 0x6f22e4 to ai_BurglaryStart / ai_EspionageStart / ai_AttackStart,
   ai_PickpocketGangWindow / ai_SpyReportsWindow / ai_PersonnelBook / ai_MasterLetterWindow */

void ai_ThievesGuildListener(AIBLD *building, AIOBJ *room) {
  D3OBJECT *burglary = 0;
  D3OBJECT *espionage = 0;
  D3OBJECT *angriff = 0;
  D3OBJECT *meister = 0;
  D3OBJECT *taschen = 0;
  D3OBJECT *personal = 0;
  D3OBJECT *pergament = 0;
  D3OBJECT *obj;
  D3OBJECT *click;
  AIBLD *bld;
  AIBTYPE *type;

  sv_ReleaseNamePlates();
  bld = building;
  type = ai_BTypesPtr + bld->type;
  if (type->level >= 2) {
    obj = d3_FindObject(0, 0xc0, 0, "ub_GROSSSCHWERT");
    if (obj != 0)
      d3if_ShowTree(obj, 1);
  } else {
    obj = d3_FindObject(0, 0xc0, 0, "ub_GROSSSCHWERT");
    if (obj != 0)
      d3if_ShowTree(obj, 0);
  }
  if (sv_RunFrame(ai_ThievesGuildListener, 0x67fff) == 0)
    return;
  do {
    if (ai_BuildingPerms & 0x200) {
      burglary = sv_RegisterNamePlate(
          "contact_EINBRUCH", txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_INFOZEILE],
          0x17);
      espionage = sv_RegisterNamePlate(
          "contact_GEBAEUDE_AUSSPIONIEREN",
          txt_Ptrs[TXT_MN_DIEBESGILDE_SPIONAGE_INFOZEILE], 0x17);
      if (type->level >= 2)
        angriff = sv_RegisterNamePlate(
            "contact_ANGRIFF", txt_Ptrs[TXT_HILFE_CONTACT_ANGRIFF], 0x17);
      taschen = sv_RegisterNamePlate(
          "contact_TASCHENDIEBSTAHL",
          txt_Ptrs[TXT_HILFE_CONTACT_TASCHENDIEBSTAHL], 0x17);
      pergament = sv_RegisterNamePlate(
          "ob_INFORMATIONSPERGAMENT",
          txt_Ptrs[TXT_OBJ_INFORMATIONSPERGAMENT_NAME], 0x16);
    }
    if (ai_BuildingPerms & 0x400) {
      personal = sv_RegisterNamePlate("ob_PERSONALBUCH",
                                      txt_Ptrs[TXT_OBJ_PERSONALBUCH_NAME], 0xc);
      meister = sv_RegisterNamePlate("ob_MEISTERBRIEF",
                                     txt_Ptrs[TXT_OBJ_MEISTERBRIEF_NAME], 0x16);
    }
    click = ai_ClickedObject;
    if (click != 0) {
      if (click == burglary)
        ai_BurglaryStart(building);
      else if (click == espionage)
        ai_EspionageStart(bld);
      else if (click == angriff)
        ai_AttackStart(building);
      else if (click == taschen)
        ai_PickpocketGangWindow(building);
      else if (click == personal)
        ai_PersonnelBook(building, "ob_PERSONALBUCH");
      else if (click == pergament)
        ai_SpyReportsWindow(building);
      else if (click == meister)
        ai_MasterLetterWindow(building);
    }
  } while (sv_RunFrame(ai_ThievesGuildListener, 0x67fff) != 0);
}
/* 0x5a4f50, an empty listener (28 B, room 0x4d of the building driver 0x59e420): 0x52e190 and the pump
   0x5309a0 (this, 0x67fff) until it returns 0 */

void ai_ThievesGuildEmptyListener(AIBLD *building, AIOBJ *room) {
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_ThievesGuildEmptyListener, 0x67fff) != 0)
    ;
}
/* 0x5a4f70, the storage-room listener (260 B, room 0x5c of the building driver 0x59e420): 0x52e190, the pump
   0x5309a0 (this, 0x67fff); with the mask 0x200 the contact_AUSRUESTEN / contact_REGENERATION plates, with 0x400
   the contact_LAGER / contact_TRANSPORT plates; the pending click 0x6f22e4 opens ai_StorageWindow (the building,
   the shown room's object list) for LAGER, ai_OpenTransport for TRANSPORT, ai_EquipWindow for AUSRUESTEN and
   ai_TrainingWindow for REGENERATION */

void ai_StorageContact(AIBLD *building, AIOBJ *room) {
  D3OBJECT *lager = 0;
  D3OBJECT *transport = 0;
  D3OBJECT *ausruesten = 0;
  D3OBJECT *regeneration = 0;
  D3OBJECT *click;

  sv_ReleaseNamePlates();
  if (sv_RunFrame(ai_StorageContact, 0x67fff) == 0)
    return;
  do {
    if (ai_BuildingPerms & 0x200) {
      ausruesten = sv_RegisterNamePlate(
          "contact_AUSRUESTEN", txt_Ptrs[TXT_HILFE_CONTACT_AUSRUESTEN], 0xd);
      regeneration =
          sv_RegisterNamePlate("contact_REGENERATION",
                               txt_Ptrs[TXT_HILFE_CONTACT_REGENERATION], 0x17);
    }
    if (ai_BuildingPerms & 0x400) {
      lager = sv_RegisterNamePlate("contact_LAGER",
                                   txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      transport = sv_RegisterNamePlate(
          "contact_TRANSPORT", txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
    }
    click = ai_ClickedObject;
    if (click != 0) {
      if (click == lager)
        ai_StorageWindow(building, sv_PanelShown->list);
      else if (click == transport)
        ai_OpenTransport(building);
      else if (click == ausruesten)
        ai_EquipWindow(building);
      else if (click == regeneration)
        ai_TrainingWindow(building);
    }
  } while (sv_RunFrame(ai_StorageContact, 0x67fff) != 0);
}
/* 0x5a5080, the training-room listener (200 B, room 0x60 of the building driver 0x59e420): 0x52e190, the pump
   0x5309a0 (this, 0x67fff); with the mask 0x200 the ob_ZIELSCHEIBE / contact_NACHT plates, and when the mask is
   still set and the pending click 0x6f22e4 is one of them, ai_TrainingWindow (the building) */

void ai_TrainingContact(AIBLD *building, AIOBJ *room) {
  D3OBJECT *ziel = 0;
  D3OBJECT *nacht = 0;

  sv_ReleaseNamePlates();
  if (sv_RunFrame(ai_TrainingContact, 0x67fff) == 0)
    return;
  do {
    if (ai_BuildingPerms & 0x200) {
      ziel = sv_RegisterNamePlate(
          "ob_ZIELSCHEIBE", txt_Ptrs[TXT_MN_TRAINIEREN_INFOZEILE_KAMPF], 0xc);
      nacht = sv_RegisterNamePlate(
          "contact_NACHT", txt_Ptrs[TXT_MN_TRAINIEREN_INFOZEILE_NACHT], 0xc);
    }
    if ((ai_BuildingPerms & 0x200) && ai_ClickedObject != 0 &&
        (ai_ClickedObject == ziel || ai_ClickedObject == nacht))
      ai_TrainingWindow(building);
  } while (sv_RunFrame(ai_TrainingContact, 0x67fff) != 0);
}

int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out);

/* clang-format off */
#define LC_KIDNAP_PLACES ((1 << 5) | (1 << 7) | (1 << 15) | (1 << 22))  /* 0x4080a0, the building kinds a kidnapping may take the victim to (the ai_PickActionBuilding mask) */
/* clang-format on */
/* 0x5a5120, the thieves' guild kidnapping window "locations\diebesgilde\diebesgilde_entfuehrung" for the character
   victim: nothing for none, when the player cannot pay 3 (sv_CheckMoney), or when the victim is in a building of
   its own; a victim already held gives the text 0x19ba. The place is the victim's own building, else one picked
   by ai_PickActionBuilding (the building kinds 0x4080a0) through gm_BuildQuery. The text 0x19b9 and two buttons:
   the first sends the kidnapping message 0x3c (to the player's netId, flags 1, arg[0] the victim's netId, arg[1]
   the place, arg[2] the player's building, the selected characters as ids), pays 3, accuses the player (gv_Accuse
   0x1a) and closes; with nobody selected the text 0x19e3. The second button and a right click close it. Returns 1
   once the kidnapping was ordered */
int ai_KidnapWindow(AICHAR *victim, int unused) {
  int done;
  int picked;
  AIBLD *bld;
  int ok;
  int cancel;
  AIMSG msg;
  char text[0x800];
  int win;
  int base;
  int n;
  int i;

  done = 0;
  if (victim == 0)
    return 0;
  if (sv_CheckMoney(&ai_Chars[ai_PlayerId], 3) != 0 &&
      (victim->bld == 0 || victim->bld->owner != victim->id)) {
    if (victim->heldRounds != 0) {
      txt_Format(text, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT, victim->id);
      sv_MessageBox((intptr_t)text, 0);
    } else {
      if (victim->bld2 != 0)
        bld = victim->bld2;
      else {
        LARGE_INTEGER mask;

        mask.LowPart = LC_KIDNAP_PLACES;
        mask.HighPart = 0;
        if (ai_PickActionBuilding(victim, 0, mask.QuadPart, 0, 100.0f,
                                  &picked) == 0)
          return 0;
        bld = gm_BuildQuery(1, 1, picked);
      }
      win =
          d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_entfuehrung");
      d2_CentreViewWindows(win);
      d2_SetPointerSprite(0, 0);
      d2_SetForm(win, 1);
      base = io_PrintText(TXT_MN_DIEBESGILDE_ENTFUEHRUNG_MENUE, victim->id, 3,
                          victim->id);
      ok = d2_GetWinObj(win, 1, base);
      cancel = d2_GetWinObj(win, 1, base + 1);
      d2_ClickId = -1;
      do {
        if (dm_L.rup != 0)
          sv_PopRequest = 1;
        if (d2_ClickId == -1)
          continue;
        if (d2_PointerObj == ok) {
          n = 0;
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_ENTFUEHREN;
          msg.flags = 1;
          msg.to = ai_Chars[ai_PlayerId].netId;
          msg.arg[0] = victim->netId;
          msg.arg[1] = bld->id;
          msg.arg[2] = ai_PlayerBuilding->id;
          memset(msg.ids, 0xff, sizeof(msg.ids));
          for (i = 0; i < 0x300; i++)
            if (ai_Chars[i].selected != 0)
              msg.ids[n++] = ai_Chars[i].netId;
          if (n == 0) {
            sv_MessageBox(
                (intptr_t)
                    txt_Ptrs[TXT_MN_DIEBESGILDE_EINBRUCH_NIEMAND_SELEKTIERT],
                0);
            d2_ClickId = -1;
          } else {
            cm_SendLongMessage(&msg);
            cm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -3);
            gv_Accuse(0x1a, 1, ai_Chars[ai_PlayerId].netId, victim->netId, -1);
            snd_PlayFavourComment();
            sv_ClearSelection();
            done = 1;
            sv_PopRequest = 3;
          }
        } else if (d2_PointerObj == cancel)
          sv_PopRequest = 1;
      } while (sv_RunFrame(ai_KidnapWindow, 0x677c7) != 0);
      d2_CloseView(win);
      return done;
    }
  }
  return 0;
}

/* 0x5a53e0, starts the kidnapping by the building bld (0x90 frame): 0x520fe0 (bld); the first kidnap event 0x3c
   (0x53e400 (1, 0, 0x3c) / 0x53e300) of the guild bld->id shows the message TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT + 1 and returns;
   else the ransom events 0x3d: one of bld (its guild) with a live character (0x505df0, its victim) whose
   AICHAR.heldRounds is set shows the message and returns, otherwise the event's cm slot is set (0x4c4c60
   (-1, rec)); with no event the request (0, 0x400, the two words of gypsyFilter, 6, the eight -1 at +0x1c) and
   the text 0x19b8 go to 0x525220 (bld, 0) / 0x5c1130 (the request, the text, 0, the callback 0x5a5120), then
   0x525440 / 0x52d7a0 */

void ai_KidnapStart(AIBLD *bld) {
  AMOUNTCFG cfg;
  char buf[0x40];
  AIJOB *rec;
  AICHAR *ch;

  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  for (rec = he_FindEvent(1, 0, HE_ENTFUEHREN); rec != 0; rec = he_NextEvent()) {
    if (rec->kidnapGuild == bld->id) {
      sv_MessageBox(
          (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT + 1], 0);
      return;
    }
  }
  for (rec = he_FindEvent(1, 0, HE_SPIELER_ENTFUEHRT); rec != 0; rec = he_NextEvent()) {
    if (rec->ransomGuild == bld->id) {
      ch = gm_FindChar(rec->ransomVictim);
      if (ch != 0 && ch->heldRounds > 0) {
        sv_MessageBox(
            (intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_ENTFUEHRUNG_GEHT_NICHT + 1],
            0);
        return;
      }
      rec->exSlot = cm_SendExSetHE(-1, rec);
    }
  }
  memset(&cfg, 0, sizeof(cfg));
  memset(cfg.ids, 0xff, sizeof(cfg.ids));
  cfg.flags = 0;
  cfg.mode = 0x400;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  txt_Format(buf, TXT_MN_DIEBESGILDE_ENTFUEHRUNG_STADTUEBERSICHT);
  sv_OpenPlayerBar(bld, 0);
  ai_AmountMenu(&cfg, buf, 0, ai_KidnapWindow);
  sv_ClosePlayerBar();
  sv_CameraFollow();
}

/* 0x5a5530, the ransom window of the thieves' guild's kidnapping room bld "locations\diebesgilde\diebesgilde_loesegeld"
   (nothing when sv_CheckCharacterFlag refuses the building): the victim bld->victimId (or the text 0x19c8 when it is
   gone); a ransom demand event 0x3e on it already running gives the text 0x19c9, no ransom event 0x3d on it the text
   0x19ca. The ransom is the victim's worth (gm_GetWorth), at most a random 1200000 .. 2000000, times 10 / 6 / 4 / 2 %
   by the rounds the victim was held (4 and more / 3 / 2 / 1). The text 0x19c4 and three buttons: the first sends
   the ransom demand message 0x3e (to and arg[0] the victim, from bld, flags 9, arg[1] the player's netId, arg[2]
   the ransom) and shows the text 0x19c5, the second releases the victim (the field bld->victimId set -1, the
   message 0x5b with the held rounds taken back) with the text 0x19c6, the third shows the text 0x19c7; each and a
   right click close it */
void ai_RansomWindow(AIBLD *bld) {
  float factor;
  int worth;
  double ransomCap;
  int ok;
  int release;
  int keep;
  int none;
  AIMSG msg;
  char demandText[0x200];
  char releaseText[0x200];
  char text[0x400];
  AICHAR *victim;
  AIJOB *ev;
  AIJOB *demand;
  int ransom;
  int win;
  int base;

  factor = 0;
  if (sv_CheckCharacterFlag(bld) != 0)
    return;
  victim = gm_FindChar(bld->victimId);
  if (victim == 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_LOESEGELD_FEEDBACK], 0);
    return;
  }
  for (demand = he_FindEvent(1, 0, HE_LOESEGELD); demand != 0; demand = he_NextEvent())
    if (demand->ransomVictim == victim->netId) {
      txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_FEEDBACK + 1, victim->id);
      sv_MessageBox((intptr_t)text, 0);
      return;
    }
  for (ev = he_FindEvent(1, 0, HE_SPIELER_ENTFUEHRT); ev != 0; ev = he_NextEvent())
    if (ev->ransomVictim == victim->netId)
      break;
  if (ev == 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_DIEBESGILDE_LOESEGELD_FEEDBACK + 2],
                  0);
    return;
  }
  if (victim->heldRounds >= 4)
    factor = 0.1f;
  else if (victim->heldRounds == 3)
    factor = 0.06f;
  else if (victim->heldRounds == 2)
    factor = 0.04f;
  else if (victim->heldRounds == 1)
    factor = 0.02f;
  worth = gm_GetWorth(victim->id);
  worth = (int)(float)worth;
  ransomCap = worth;
  ransom =
      (int)((float)(int)((util_RandomF() * 0.5 + 0.75) * 1600000.0 < ransomCap
                             ? (util_RandomF() * 0.5 + 0.75) * 1600000.0
                             : ransomCap) *
            factor);
  win = d2_OpenForm(0, 0, "locations\\diebesgilde\\diebesgilde_loesegeld");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_DIEBESGILDE_LOESEGELD_MENUE, victim->id,
                      &ev->ransomSince, 2, ransom, victim->id, victim->id);
  ok = d2_GetWinObj(win, 1, base);
  release = d2_GetWinObj(win, 1, base + 1);
  keep = d2_GetWinObj(win, 1, base + 2);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      msg.arg[0] = msg.to = victim->netId;
      msg.fromId = bld->id;
      msg.type = HE_LOESEGELD;
      msg.flags = 9;
      msg.arg[2] = ransom;
      msg.arg[1] = ai_Chars[ai_PlayerId].netId;
      cm_SendLongMessage(&msg);
      txt_Format(demandText,
                 TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_LOESEGELD_GEFORDERT,
                 ransom, victim->id);
      sv_MessageBox((intptr_t)demandText, 0);
      sv_PopRequest = 1;
    } else if (d2_PointerObj == release) {
      none = -1;
      cm_BeginFieldBlock(bld, bld->id);
      cm_AddFieldDelta(
          4, 1, (unsigned short)((char *)&bld->victimId - cm_FieldObject),
          &none);
      cm_SendFieldDeltas();
      cm_SendHeldRounds(victim->netId, -victim->heldRounds, 0);
      txt_Format(releaseText,
                 TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_LAUFEN_LASSEN,
                 victim->id);
      sv_MessageBox((intptr_t)releaseText, 0);
      sv_PopRequest = 1;
    } else if (d2_PointerObj == keep) {
      txt_Format(text, TXT_MN_DIEBESGILDE_LOESEGELD_RUECKMELDUNG_GRINSEN,
                 victim->id);
      sv_MessageBox((intptr_t)text, 0);
      sv_PopRequest = 1;
    }
  } while (sv_RunFrame(ai_RansomWindow, 0x677c7) != 0);
  sv_CameraFollow();
  d2_CloseView(win);
}

/* 0x5a5910, the player's character's attempt to get free from the kidnapping room bld (ai_KidnapContact): asked
   with the text 0x3fea, it costs twice the rounds the character was held (sv_CheckMoney, paid with
   cm_SendMoneyDelta); it succeeds below the chance (the skills 4 + 3 + 2) * 0.2 + 0.15: bld's victim field is
   set -1, the message 0x5b takes the held rounds back, the figure walks out ("Lösegeld", he_FindFigurePlace), the
   ransom event 0x3d of bld on the character ends (cm_SendExSetHE), and the news 0x3feb / 0x3fed go to the
   character and the room's owner; a failure gives the news 0x3fec / 0x3fee. The camera follows again after */
void ai_HostageEscape(AIBLD *bld) {
  float chance;
  int placeBld;
  int placeObj;
  char failText[0x400];
  char text[0x400];
  AICHAR *ch;
  AICHAR *owner;
  AIJOB *ev;

  ch = &ai_Chars[ai_PlayerId];
  owner = &ai_Chars[bld->owner];
  d2_SetPointerSprite(0, 0);
  txt_Format(failText, TXT_NEW_FLUCHT, ch->heldRounds * 2);
  if (sv_MessageBox((intptr_t)failText, 0x11) != 0 &&
      sv_CheckMoney(ch, ch->heldRounds * 2) != 0) {
    chance = gm_GetSkill(ch, 4);
    chance = gm_GetSkill(ch, 3) + chance;
    chance = (gm_GetSkill(ch, 2) + chance) * 0.2f + 0.15f;
    cm_SendMoneyDelta(ch->netId, -ch->heldRounds * 2);
    if (util_RandomF() < chance) {
      int none = -1; /* the field's new value: no victim */

      cm_BeginFieldBlock(bld, bld->id);
      cm_AddFieldDelta(
          4, 1, (unsigned short)((char *)&bld->victimId - cm_FieldObject),
          &none);
      cm_SendFieldDeltas();
      cm_SendHeldRounds(ch->netId, -ch->heldRounds, 0);
      if (ch->scene != 0 &&
          he_FindFigurePlace(ch, &placeBld, &placeObj, 0) != 0)
        cm_SendChrGotoBuilding(ch->netId, placeBld, placeObj, 0, 0,
                               "L\366segeld");
      for (ev = he_FindEvent(1, 0, HE_SPIELER_ENTFUEHRT); ev != 0; ev = he_NextEvent())
        if (ev->ransomGuild == bld->id && ch->netId == ev->ransomVictim) {
          (ev)->exSlot = cm_SendExSetHE(-1, ev);
          break;
        }
      txt_Format(text, TXT_NEW_FLUCHT_EVENT_SPIELER_GELUNGEN);
      he_ShowNews(ch->netId, -1, text, 0, 0x5f3, 0);
      txt_Format(text, TXT_NEW_FLUCHT_EVENT_DIEB_GELUNGEN, ch->id);
      he_ShowNews(owner->netId, -1, text, 0, 0x5f3, 0);
    } else {
      txt_Format(failText, TXT_NEW_FLUCHT_EVENT_SPIELER_MISSLUNGEN);
      he_ShowNews(ch->netId, -1, failText, 0, 0x5f3, 0);
      txt_Format(failText, TXT_NEW_FLUCHT_EVENT_DIEB_MISSLUNGEN, ch->id);
      he_ShowNews(owner->netId, -1, failText, 0, 0x5f3, 0);
    }
  }
  sv_CameraFollow();
}

/* 0x5a5bc0, the kidnapping contact listener (694 B, room 0x65 of the building driver 0x59e420): the victim
   (building +0x65, a character): without a model record 0x4fbb80 (the victim, 0x633444, 0, 0, 0,
   "dummy_EINGANG_ZELLE") when +0x184 is clear and the kind is not 6 / 7, or 0x4c51b0 (the victim, the owner,
   room +2, the name) when the model belongs to another room; 0x52e190, the pump 0x5309a0 (this, 0x67fff)
   fetches contact_ENTFUEHREN / contact_LOESEGELD under the mask 0x200 and contact_AUSBRECHEN for an own victim
   with the held-rounds byte +0x1b1 set; the pending click 0x6f22e4 opens ai_KidnapStart / ai_RansomWindow /
   ai_HostageEscape; the model 0x4028a0 (the record) and +0x184 = 0 on the exit */
void ai_KidnapContact(AIBLD *building, AIOBJ *room) {
  AIBLD *bld = building;
  AIOBJ *rm = room;
  D3OBJECT *entfuehren = 0;
  D3OBJECT *loesegeld = 0;
  D3OBJECT *ausbrechen = 0;
  AICHAR *ch = 0;
  CHARACTER *cell = 0;
  int r;

  if (bld->victimId != -1) {
    ch = gm_FindChar(bld->victimId);
    if (ch != 0) {
      if (ch->scene == 0 && ch->kind != AICHAR_PLAYER && ch->kind != AICHAR_NETPLAYER)
        cell = gm_CreateCharModel(ch, d3_CurrentScene, 0, 0, 0,
                                  "dummy_EINGANG_ZELLE");
      if (ch->scene != 0 && ch->scene->scriptGroup != rm->objId)
        cm_RequestChrMoveToUniverse(ch->netId, bld->id, rm->objId,
                                    "dummy_EINGANG_ZELLE");
    }
  }
  sv_ReleaseNamePlates();
  r = sv_RunFrame(ai_KidnapContact, 0x67fff);
  while (r != 0) {
    if (ai_BuildingPerms & 0x200) {
      entfuehren = sv_RegisterNamePlate(
          "contact_ENTFUEHREN",
          txt_Ptrs[TXT_MN_DIEBESGILDE_ENTFUEHRUNG_INFOZEILE], 0x16);
      loesegeld = sv_RegisterNamePlate(
          "contact_LOESEGELD", txt_Ptrs[TXT_MN_DIEBESGILDE_LOESEGELD_INFOZEILE],
          0x16);
    }
    if (ch != 0 && ai_Chars[ai_PlayerId].netId == ch->netId &&
        ch->heldRounds > 0)
      ausbrechen = sv_RegisterNamePlate("contact_AUSBRECHEN",
                                        txt_Ptrs[TXT_NEW_FLUCHT_CONTACT], 0x16);
    if (ai_ClickedObject != 0) {
      if (ai_ClickedObject == entfuehren)
        ai_KidnapStart(building);
      else if (ai_ClickedObject == loesegeld)
        ai_RansomWindow(building);
      else if (ai_ClickedObject == ausbrechen)
        ai_HostageEscape(building);
    }
    r = sv_RunFrame(ai_KidnapContact, 0x67fff);
  }
  if (cell != 0 && ch != 0) {
    ch_Delete(cell);
    ch->scene = 0;
  }
}
/* 0x5a5d70, the city watch window "LOCATIONS\STADTWACHE\STANDARD" (the map pick's callback in 0x5a5f60: its context,
   not read here, and the picked building target; 0 for none): with no character selected the text 0x1a5e and 0.
   The text 0x1a69 and two buttons: the first sends the group job message 0x43 (to the player's netId, flags 2,
   arg[0] the target, arg[1] the player's building, the netIds of up to four selected characters as the group's
   members at 0x70, -1 for the rest; nothing with none), clears the selection and closes; the second and a right
   click close it. The camera follows again after; returns 1 */
int ai_CityWatchWindow(AIBLD *place, AIBLD *target) {
  int ok;
  AIMSG msg;
  int win;
  int cancel;
  int base;
  int n;
  int i;

  if (target == 0)
    return 0;
  for (i = 0; i < 0x300; i++)
    if (ai_Chars[i].selected != 0)
      break;
  if (i >= 0x300) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT], 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_STADTWACHE_STREIFE_MENUE);
  ok = d2_GetWinObj(win, 1, base);
  cancel = d2_GetWinObj(win, 1, base + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      /* arg[6..9], 0x70: the group's members (the group job event's AIJOB.members, 0x54 further on) */
      n = 0;
      for (i = 0; i < 4; i++)
        msg.arg[6 + i] = -1;
      for (i = 0; i < 0x300 && n < 4; i++)
        if (ai_Chars[i].selected != 0)
          msg.arg[6 + n++] = ai_Chars[i].netId;
      if (n != 0) {
        msg.type = HE_STREIFE;
        msg.flags = 2;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.arg[0] = target->id;
        msg.arg[1] = ai_PlayerBuilding->id;
        for (i = n; i < 4; i++)
          msg.arg[6 + i] = -1;
        cm_SendLongMessage(&msg);
        snd_PlayFavourComment();
      }
      sv_ClearSelection();
      sv_PopRequest = 2;
    } else if (d2_PointerObj == cancel)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_CityWatchWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
  return 1;
}
/* 0x5a5f60, the city watch patrol start, the click of the contact_PATROL plate (112 B): 0x520fe0 (the
   building); the 20-int map pick record zeroed with its +4 = 0x400, +8 = 0 (the check's result) and +0x10 = 2;
   the player bar opens (0x525220, the building), the map pick runs (0x5b2180: 1, the record, the prompt text
   TXT_MN_STADTWACHE_STREIFE_STADTUEBERSICHT, the city watch window ai_CityWatchWindow as callback, 0), then the player bar closes
   (0x525440) and the selection is cleared (0x52ae40) */

void ai_PatrolStart(AIBLD *building) {
  AMOUNTCFG req;
  int i;
  int r;

  r = sv_CheckCharacterFlag(building);
  if (r != 0)
    return;
  memset(&req, 0, sizeof(req));
  req.mode = 0x400;
  req.kind = 2;
  req.classMask[0] = r;
  if (building == 0)
    return;
  sv_OpenPlayerBar(building, 0);
  ai_MapPick(1, &req, txt_Ptrs[TXT_MN_STADTWACHE_STREIFE_STADTUEBERSICHT],
             ai_CityWatchWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}
/* 0x5a5fd0, the second city watch window "LOCATIONS\STADTWACHE\STANDARD" (the map pick's callback in 0x5a61f0: its
   context, not read here, and the picked building target; 0 for none): with no character selected the text 0x1a5e
   and 0. The text 0x1a6d (target) and two buttons: the first sends the message 0x44 (to the player's netId, flags
   2, arg[0] the target, arg[1] the player's building, up to six selected characters as ids; nothing with none) and
   with more than six selected tells so (the text 0x19ef, 6), then closes; the second and a right click close it.
   Returns 1 once the message was sent */
int ai_CityWatchCrewWindow(AIBLD *place, AIBLD *target) {
  int done;
  int cancel;
  int ok;
  AIMSG msg;
  char text[0x400];
  int win;
  int base;
  int n;
  int selected;
  int i;

  done = 0;
  if (target == 0)
    return 0;
  for (i = 0; i < 0x300; i++)
    if (ai_Chars[i].selected != 0)
      break;
  if (i >= 0x300) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT], 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_STADTWACHE_RAZZIA_MENUE, target);
  ok = d2_GetWinObj(win, 1, base);
  cancel = d2_GetWinObj(win, 1, base + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      n = 0;
      memset(msg.ids, 0xff, sizeof(msg.ids));
      for (i = 0; i < 0x300 && n < 6; i++)
        if (ai_Chars[i].selected != 0)
          msg.ids[n++] = ai_Chars[i].netId;
      if (n != 0) {
        selected = 0;
        msg.type = HE_RAZZIA;
        msg.flags = 2;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.arg[0] = target->id;
        msg.arg[1] = ai_PlayerBuilding->id;
        cm_SendLongMessage(&msg);
        snd_PlayFavourComment();
        done = 1;
        for (i = 0; i < 0x300; i++)
          if (ai_Chars[i].selected != 0)
            selected++;
        if (selected > 6) {
          txt_Format(text, TXT_MN_DIEBESGILDE_ANGRIFF_ZU_VIELE, 6);
          sv_MessageBox((intptr_t)text, 0);
        }
      }
      sv_PopRequest = 2;
    } else if (d2_PointerObj == cancel)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_CityWatchCrewWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return done;
}
/* 0x5a61f0, the city watch raid start, the click of the contact_RAZZIA plate (124 B): 0x520fe0 (the building);
   the 20-int map pick record zeroed with its +4 = 0x400, +8 = 0x90010, +0x10 = 7 and +0x4c = 0x727; the player
   bar opens (0x525220, the building), the map pick runs (0x5b2180: 1, the record, the prompt text
   TXT_MN_STADTWACHE_RAZZIA_STADTUEBERSICHT, the city watch crew window ai_CityWatchCrewWindow as callback, 0), then the player bar
   closes (0x525440) and the selection is cleared (0x52ae40) */

void ai_RaidStart(AIBLD *building) {
  AMOUNTCFG req;
  int i;

  if (sv_CheckCharacterFlag(building) != 0)
    return;
  memset(&req, 0, sizeof(req));
  req.mode = 0x400;
  req.kind = 7;
  req.classMask[0] = 0x90010;
  if (building == 0)
    return;
  req.option4c = 0x727;
  sv_OpenPlayerBar(building, 0);
  ai_MapPick(1, &req, txt_Ptrs[TXT_MN_STADTWACHE_RAZZIA_STADTUEBERSICHT],
             ai_CityWatchCrewWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}
/* 0x5a6270, the city watch plan window "LOCATIONS\STADTWACHE\STANDARD" (ai_WatchPlanStart's map pick callback, mode
   4: its context, not read here, and the picked place's name; 0 for none): with no character selected the text
   0x1a5e. The text 0x1a70 and two buttons: the first sends the watch message 0x65 (to the player's netId, from the
   player's building, now, flags 2, the place's name at arg[0], arg[8] the player's building, arg[9] the object of
   the room the panel shows, up to six selected scene characters as ids; nothing with none), then closes; the
   second and a right click close it. Returns 0 */
int ai_WatchPlanWindow(char *spot, char *place) {
  int cancel;
  int ok;
  AIMSG msg;
  int win;
  int base;
  int n;
  int i;
  AICHAR **pp;
  AICHAR *ch;
  AIBLD *bld;

  if (place == 0)
    return 0;
  for (i = 0; i < 0x300; i++)
    if (ai_Chars[i].selected != 0)
      break;
  if (i >= 0x300) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT], 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  base = io_PrintText(TXT_MN_STADTWACHE_UMLAND_MENUE);
  ok = d2_GetWinObj(win, 1, base);
  cancel = d2_GetWinObj(win, 1, base + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId == -1)
      continue;
    if (d2_PointerObj == ok) {
      bld = ai_PlayerBuilding;
      msg.type = HE_UMLAND_PATROL;
      msg.to = ai_Chars[ai_PlayerId].netId;
      msg.fromId = bld->id;
      msg.time = ai_Time_rec;
      msg.flags = 2;
      strcpy((char *)msg.arg, place);
      memset(msg.ids, 0xff, 6 * sizeof(int));
      n = 0;
      msg.arg[8] = bld->id;
      msg.arg[9] = sv_PanelShown->objId;
      for (pp = ai_SceneCharsEntries;
           (intptr_t)pp < (intptr_t)&ai_SceneCharsEntries[32] && n < 6;
           pp++) { /* signed compares (jl) */
        ch = *pp;
        if (ch != 0 && ch->selected != 0)
          msg.ids[n++] = ch->netId;
      }
      if (n != 0) {
        cm_SendLongMessage(&msg);
        snd_PlayFavourComment();
      }
      sv_PopRequest = 2;
    } else if (d2_PointerObj == cancel)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_WatchPlanWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return 0;
}
/* 0x5a6480, the city watch plan start, the click of the ob_WACHPLAN plate (67 B): 0x520fe0 (the building);
   the player bar opens (0x525220, the building), the map pick runs (0x5b2180: 4, 0, the prompt text
   TXT_MN_STADTWACHE_UMLAND_STADTUEBERSICHT, the city watch search window ai_WatchPlanWindow as callback, 0), then the player bar
   closes (0x525440) and the selection is cleared (0x52ae40) */

void ai_WatchPlanStart(AIBLD *building) {
  if (sv_CheckCharacterFlag(building) != 0 || building == 0)
    return;
  sv_OpenPlayerBar(building, 0);
  ai_MapPick(4, 0, txt_Ptrs[TXT_MN_STADTWACHE_UMLAND_STADTUEBERSICHT],
             ai_WatchPlanWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}
/* 0x5a64d0, the city watch arrest window, the map pick callback of ai_ArrestStart (ai_MapPick): for the picked
   building bld (0: nothing) it needs a selected character (else the text 0x1a5e) and a building without the flag
   0x800 (else the text 0x3fdc); the window "LOCATIONS\STADTWACHE\STANDARD" (text 0x1a73 with the building) has the
   arrest and the cancel control. Arrest sends the message 0x64 (from the player's building, about bld, the player's
   building and the room shown, for the first selected character of the scene) and plays the favour comment,
   says the text 0x1a74 when more than one scene character is selected, and closes; cancel or the right button
   close too. Returns 0. */
int ai_ArrestWindow(AIBLD *place, AIBLD *bld) {
  int win;
  int arrestBtn;
  int cancelBtn;
  int ctl;
  int n;
  int i;
  AICHAR **p;
  AIMSG msg;

  if (bld == 0)
    return 0;
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].selected != 0)
      break;
  }
  if (i >= 0x300) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_NIEMAND_SELEKTIERT], 0);
    return 0;
  }
  if (bld->flags5aw & 0x800) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_BETRIEBS_PRUEFUNG_NICHT_MOEGELICH], 0);
    return 0;
  }
  win = d2_OpenForm(0, 0, "LOCATIONS\\STADTWACHE\\STANDARD");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 1);
  ctl = io_PrintText(TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_MENUE, bld);
  arrestBtn = d2_GetWinObj(win, 1, ctl);
  cancelBtn = d2_GetWinObj(win, 1, ctl + 1);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == arrestBtn) {
        memset(&msg, 0, sizeof(msg));
        msg.type = HE_BETRIEBS_PRUEFUNG;
        msg.to = ai_Chars[ai_PlayerId].netId;
        msg.fromId = ai_PlayerBuilding->id;
        msg.time = ai_Time_rec;
        msg.flags = 1;
        msg.arg[1] = bld->id;
        msg.arg[2] = ai_PlayerBuilding->id;
        msg.arg[3] = sv_PanelShown->objId;
        for (i = 0; i < 0x20; i++) {
          if (ai_SceneCharsEntries[i] != 0 && ai_SceneCharsEntries[i]->selected != 0) {
            msg.arg[0] = ai_SceneCharsEntries[i]->netId;
            cm_SendLongMessage(&msg);
            snd_PlayFavourComment();
            break;
          }
        }
        n = 0;
        for (p = ai_SceneCharsEntries; (intptr_t)p < (intptr_t)&ai_SceneCharsEntries[32];
             p++) { /* a signed compare (jl) */
          if (*p != 0 && (*p)->selected != 0)
            n++;
        }
        if (n > 1)
          sv_MessageBox(
              (intptr_t)txt_Ptrs[TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_NUR_EINER],
              4);
        sv_PopRequest = 2;
      } else if (d2_PointerObj == cancelBtn) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_ArrestWindow, 0x677c7) != 0);
  d2_CloseView(win);
  return 0;
}

/* 0x5a6720, the city watch arrest map pick, the click of the customs box ob_ZOLLKASSE (the zoll branch of
   ai_CityWatchListener's contact dispatch, 127 B): the building's character gate (sv_CheckCharacterFlag, 0 with a free
   character) and the building; the 20-int request 1, -1, 0xa0744300, 1, 6 with 0x727 at +0x4c; the player bar
   opens, ai_MapPick runs (1, the request, the prompt text TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_STADTUEBERSICHT, the city watch arrest window
   ai_ArrestWindow as callback, 0), then the player bar closes and the selection is cleared */

void ai_ArrestStart(AIBLD *building) {
  AMOUNTCFG req;

  if (sv_CheckCharacterFlag(building) != 0 || building == 0)
    return;
  req.flags = 1;
  req.mode = -1;
  req.kind = 6;
  req.classMask[0] = 0xa0744300;
  req.classMask[1] = 1;
  req.option4c = 0x727;
  sv_OpenPlayerBar(building, 0);
  ai_MapPick(1, &req,
             txt_Ptrs[TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_STADTUEBERSICHT],
             ai_ArrestWindow, 0);
  sv_ClosePlayerBar();
  sv_ClearSelection();
}
/* 0x5a67a0, the city watch contact listener, the room 0x146 of the building driver 0x59e420 (376 B): releases
   the name plates, then every frame registers the plates contact_PATROL, ob_WACHPLAN, ob_PERSONALBUCH,
   ob_MEISTERBRIEF and the customs box ob_ZOLLKASSE / ob_ZOLLKASSE_MIT_GEHEIMFACH (sv_RegisterNamePlate, 0x16 /
   0xc); the customs box only with the record 0x147 / 0x148 of the building's objList (gm_Query); a click on a
   plate opens its window: ai_PersonnelBook, ai_PatrolStart, ai_WatchPlanStart, ai_ArrestStart,
   ai_MasterLetterWindow */

void ai_CityWatchListener(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *patrol = 0;
  D3OBJECT *wachplan = 0;
  D3OBJECT *zoll = 0;
  D3OBJECT *personal = 0;
  D3OBJECT *meister = 0;
  int r;

  sv_ReleaseNamePlates();
  r = sv_RunFrame(ai_CityWatchListener, 0x67fff);
  while (r != 0) {
    if (ai_BuildingPerms & 0x200) {
      patrol = sv_RegisterNamePlate(
          "contact_PATROL", txt_Ptrs[TXT_MN_STADTWACHE_STREIFE_INFOZEILE],
          0x16);
      wachplan = sv_RegisterNamePlate(
          "ob_WACHPLAN", txt_Ptrs[TXT_MN_STADTWACHE_UMLAND_INFOZEILE], 0x16);
      personal = sv_RegisterNamePlate("ob_PERSONALBUCH",
                                      txt_Ptrs[TXT_OBJ_PERSONALBUCH_NAME], 0xc);
      meister = sv_RegisterNamePlate("ob_MEISTERBRIEF",
                                     txt_Ptrs[TXT_OBJ_MEISTERBRIEF_NAME], 0x16);
      if (gm_Query(bld->objList, 2, 6, 0, ob_ZOLLKASSE) != 0)
        zoll = sv_RegisterNamePlate(
            "ob_ZOLLKASSE",
            txt_Ptrs[TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_INFOZEILE], 0x16);
      else if (gm_Query(bld->objList, 2, 6, 0, ob_ZOLLKASSE_MIT_GEHEIMFACH) != 0)
        zoll = sv_RegisterNamePlate(
            "ob_ZOLLKASSE_MIT_GEHEIMFACH",
            txt_Ptrs[TXT_MN_STADTWACHE_BETRIEBSPRUEFUNG_INFOZEILE], 0x16);
    }
    if ((ai_BuildingPerms & 0x200) && ai_ClickedObject != 0) {
      if (ai_ClickedObject == personal)
        ai_PersonnelBook(bld, "ob_PERSONALBUCH");
      else if (ai_ClickedObject == patrol)
        ai_PatrolStart(bld);
      else if (ai_ClickedObject == wachplan)
        ai_WatchPlanStart(bld);
      else if (ai_ClickedObject == zoll)
        ai_ArrestStart(bld);
      else if (ai_ClickedObject == meister)
        ai_MasterLetterWindow(bld);
    }
    r = sv_RunFrame(ai_CityWatchListener, 0x67fff);
  }
}
/* 0x5a6920, the guild hall contact listener, the room 0x14c of the building driver 0x59e420 (183 B; the guild
   hall is a reasoned reading of the plates: the watch's raid and the thieves' guild's espionage next to the
   store, equip and transport offers): releases the name plates, then every frame registers contact_LAGER
   (class 0xe), contact_AUSRUESTEN (0xd), contact_RAZZIA (0x16), contact_GEBAEUDE_AUSSPIONIEREN (0x17),
   ub_INFORMATIONSPERGAMENT (0xc) and contact_TRANSPORT (0x15); a click opens ai_StorageWindow (the building, the
   shown room's objList), ai_EquipWindow, ai_RaidStart, ai_EspionageStart, ai_SpyReportsWindow or ai_OpenTransport */

void ai_GuildHallListener(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *lager = 0;
  D3OBJECT *ausruesten = 0;
  D3OBJECT *razzia = 0;
  D3OBJECT *transport = 0;
  D3OBJECT *ausspionieren = 0;
  D3OBJECT *pergament = 0;
  int r;

  sv_ReleaseNamePlates();
  r = sv_RunFrame(ai_GuildHallListener, 0x67fff);
  while (r != 0) {
    if (ai_BuildingPerms & 0x200) {
      lager = sv_RegisterNamePlate("contact_LAGER",
                                   txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      ausruesten = sv_RegisterNamePlate(
          "contact_AUSRUESTEN", txt_Ptrs[TXT_HILFE_CONTACT_AUSRUESTEN], 0xd);
      razzia = sv_RegisterNamePlate("contact_RAZZIA",
                                    txt_Ptrs[TXT_HILFE_CONTACT_RAZZIA], 0x16);
      ausspionieren = sv_RegisterNamePlate(
          "contact_GEBAEUDE_AUSSPIONIEREN",
          txt_Ptrs[TXT_HILFE_CONTACT_GEBAEUDE_AUSSPIONIEREN], 0x17);
      pergament = sv_RegisterNamePlate("ub_INFORMATIONSPERGAMENT",
                                       txt_Ptrs[TXT_GEB_SPIONAGE_CONTACT], 0xc);
      transport = sv_RegisterNamePlate(
          "contact_TRANSPORT", txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
    }
    if (ai_ClickedObject != 0 && (ai_BuildingPerms & 0x200) != 0) {
      if (ai_ClickedObject == lager)
        ai_StorageWindow(bld, sv_PanelShown->list);
      else if (ai_ClickedObject == ausruesten)
        ai_EquipWindow(bld);
      else if (ai_ClickedObject == razzia)
        ai_RaidStart(bld);
      else if (ai_ClickedObject == ausspionieren)
        ai_EspionageStart(bld);
      else if (ai_ClickedObject == pergament)
        ai_SpyReportsWindow(bld);
      else if (ai_ClickedObject == transport)
        ai_OpenTransport(bld);
    }
    r = sv_RunFrame(ai_GuildHallListener, 0x67fff);
  }
}
/* 0x5a6a90, the training room's contact listener (172 B): 0x52e190, the pump 0x5309a0 (this, 0x67fff); with
   the mask 0x200 the plates ob_ZIELSCHEIBE (TXT_MN_TRAINIEREN_INFOZEILE_KAMPF, 0xc), contact_NACHT (TXT_MN_TRAINIEREN_INFOZEILE_NACHT,
   0xc) and contact_REGENERATION (TXT_HILFE_CONTACT_REGENERATION, 0x17), and when the mask is still set and the
   pending click (ai_ClickedObject) is one of them, ai_TrainingWindow (the building) */

void ai_TrainingRoomListener(AIBLD *bld, AIOBJ *room) {
  D3OBJECT *ziel = 0;
  D3OBJECT *nacht = 0;
  D3OBJECT *regeneration = 0;

  sv_ReleaseNamePlates();
  if (sv_RunFrame(ai_TrainingRoomListener, 0x67fff) == 0)
    return;
  do {
    if (ai_BuildingPerms & 0x200) {
      ziel = sv_RegisterNamePlate(
          "ob_ZIELSCHEIBE", txt_Ptrs[TXT_MN_TRAINIEREN_INFOZEILE_KAMPF], 0xc);
      nacht = sv_RegisterNamePlate(
          "contact_NACHT", txt_Ptrs[TXT_MN_TRAINIEREN_INFOZEILE_NACHT], 0xc);
      regeneration =
          sv_RegisterNamePlate("contact_REGENERATION",
                               txt_Ptrs[TXT_HILFE_CONTACT_REGENERATION], 0x17);
    }
    if ((ai_BuildingPerms & 0x200) && ai_ClickedObject != 0 &&
        (ai_ClickedObject == ziel || ai_ClickedObject == nacht ||
         ai_ClickedObject == regeneration))
      ai_TrainingWindow(bld);
  } while (sv_RunFrame(ai_TrainingRoomListener, 0x67fff) != 0);
}
