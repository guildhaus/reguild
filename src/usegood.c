/* usegood: the functions 0x005cf820..0x005d33b0 of the original, split from lcamt
   unit 0x005cf820..0x005d33b0, named by guess; boundaries in decl/text.dcl */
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
#include "lcamt.h"
#include "usegood.h"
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
#define PF_KIND67                                                              \
  0x100000 /* the partner filter's one-of bits (AMOUNTCFG.mode, ai_PassesPartnerFilter): kind 6 / 7 */
#define PF_KIND5 0x200000 /* kind 5 */
#define PF_SERVANT                                                             \
  0x400000 /* not kind 5, working for a master (ai_WorksForMaster) */
#define PF_KIND0 0x800000  /* kind 0 */
#define PF_ONE_OF 0xf00000 /* one of these must hold */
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
int gm_LevelPayout(int v, int kind);
#pragma pack(push, 1)
#pragma pack(pop)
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
void ai_RightAlignedText(char *text, int x, int y, int w, int font);
typedef struct
    LCTRAINROW { /* 0xc bytes, a row of the training window (ai_TrainingWindow keeps three) */
  int pic;    /* 0x00, the training's picture (0x762 + the row), interactive */
  int frame;  /* 0x04, the row's frame picture 0x74c */
  int window; /* 0x08, the row's child window (font 0x54) */
} LCTRAINROW;

/* dcp unit split: the definitions of lc the functions of lcamt use */
void ai_Top5Window(void);
G8SLOT *ai_FindSettingSlots(int bldId);
void *ai_ProdSetting(AIBLD *bld);
void ai_SetSettingWeight(struct AIBLD *bld, int good, unsigned char weight);
void ai_RefreshProdSetting(AIBLD *b);
void ai_SetSettingFactor(struct AIBLD *bld, float factor);
void ai_ShowTributeClaimNews(struct AICHAR *collectorRec,
                             struct AICHAR *payerRec);
G9DOMIZIL *ai_FindUsableGoodIndex(int id, int *index);

/* dcp unit split: the declarations of lcamt before the moved functions */
int amt_HasColumn7Holder();
typedef struct
    AIAMOUNTTAB { /* 0x14 bytes, one tab of the special-amount list window's tab table:
                     {id, count, control, fill function of the page, row builder} */
  int id;         /* +0x00, 0 .. 7 */
  unsigned int count; /* +0x04, the rows of the page */
  int control; /* +0x08, the tab's button (ai_SpecialAmountWindow), -1: none yet */
  unsigned int (*fill)(AICHAR *me, unsigned int max, LCAMOUNTROW *rows,
                       AMOUNTCFG *filter);
  int (*show)(int view, int page, int scrollPage, unsigned int n,
              LCAMOUNTROW *rows);
} AIAMOUNTTAB;
extern AIAMOUNTTAB ai_AmountTabs[]; /* 0x62d148, the eight tabs */
int gm_IsUnderAge(unsigned short id);
typedef struct
    LCPICKROW { /* 0x20 bytes, one character row of ai_PickBuildingChar */
  int icon;     /* 0x00, the row's picture object 0x5db, the click target */
  int portrait; /* 0x04, the character's portrait (AICHAR.picture) */
  int name;     /* 0x08, the name text */
  int bar;      /* 0x0c, the liking slider (disabled: a bar) */
  int pad10;
  int id; /* 0x14, the character id */
  int pad18[2];
} LCPICKROW;
typedef struct LCFAMILYBOX { /* 0x10 bytes, one box of the family tree window */
  unsigned short id; /* 0x00, the character id, 0xffff: the box is empty */
  short pad02;
  int ctrl; /* 0x04, the box picture object (d2_WinOpenPic), -1: no character in it */
  unsigned short x; /* 0x08, the centre of the box */
  unsigned short y; /* 0x0a, the top of the box */
  int pad0c;
} LCFAMILYBOX;
void ai_ShowMissions(int owner);
struct AICHAR;
struct ORDSTATS;

/* dcp unit split: the definitions of lcamt the functions of usegood use */
struct AICHAR *ai_SpecialAmountList(AICHAR *ch, char *text);
struct AICHAR *ai_AmountMenu(AMOUNTCFG *cfg, char *caption, char *prompt, int (*pick)(AICHAR *, int));
extern AIAMOUNTTAB ai_AmountTabs[8];

/* 0x5cf820, the use-object panel (form "panel\useobj" 0x62d010): opens the form, page 1, prints
   text through the "%s" 0x5f8318, and pumps frames until the right mouse button (dm_L.rup) or a pop request
   closes it. */

void ai_UseObjPanel(char *text) {
  int win;

  win = d2_OpenForm(0, 0, "panel\\useobj");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText((intptr_t)"%s", text);
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_UseObjPanel, 0x677c7) != 0);
  d2_CloseView(win);
}
/* 0x5cf8a0, uses a Domizil good: ch the character, use the request (use->obj the inventory object). Errors: -1 no
   character, -2 no request, -3 no object, -4 the good has no Domizil entry (ai_FindUsableGood), -5 a good of the
   same class (G9DOMIZIL.mask against ch->goodsMask) is in use. use->effect is 1, but for the good 0x175 only when
   util_RandomF() >= 0.66; the entry's use callback runs (0 -> return 0); ai_CampaignStep 0x2d; the class mask
   is set on the character; a good with a duration (G9DOMIZIL.minutes) gets its object's minutesLeft, the
   two flags and the start time ai_Time_rec as field deltas, one without is sold from the character
   (cm_SendExSellObject); a good with a law accuses the character (gv_Accuse, the home building's id). A player
   (kind 6) whose callback did not report the use sees the panel, with the text 0xfe8 (rank + 1) on effect.
   Returns the callback's result (1 without one). */

int ai_UseGood(AICHAR *ch, G8USE *use) {
  char text[0x800];
  int minutes;
  char flag;
  G9DOMIZIL *entry;
  G9DOMIZIL *found;
  int ret;

  if (ch == 0)
    return -1;
  if (use == 0)
    return -2;
  use->handled = 0;
  if (use->obj == 0)
    return -3;
  entry = ai_FindUsableGood(use->obj->id);
  if (entry == 0)
    return -4;
  if ((entry->mask & ch->goodsMask) != 0)
    return -5;
  use->effect = (use->obj->id != 0x175 || util_RandomF() >= 0.66) ? 1 : 0;
  if (entry->use != 0)
    ret = entry->use(ch, use);
  else
    ret = 1;
  if (ret != 0) {
    ai_CampaignStep(0x2d, 0, 0, use->obj->id);
    if (entry->mask != 0)
      cm_SendSetField(ch->netId, 0x1ec, 4, entry->mask, 0);
    if (entry->minutes != 0) {
      int one;

      minutes = entry->minutes;
      one = 1;
      flag = 1;
      cm_BeginFieldBlock(use->obj, use->obj->objId);
      cm_AddFieldDelta(
          4, 1,
          (unsigned short)((char *)&use->obj->minutesLeft - cm_FieldObject),
          &minutes);
      cm_AddFieldDelta(
          4, 1, (unsigned short)((char *)&use->obj->active - cm_FieldObject),
          &one);
      cm_AddFieldDelta(
          1, 1, (unsigned short)((char *)&use->obj->inUse - cm_FieldObject),
          &flag);
      cm_AddFieldDelta(
          4, 1,
          (unsigned short)((char *)&use->obj->since.year - cm_FieldObject),
          &ai_Time_rec.year);
      cm_AddFieldDelta(
          2, 1,
          (unsigned short)((char *)&use->obj->since.hour - cm_FieldObject),
          &ai_Time_rec.hour);
      cm_AddFieldDelta(
          4, 1, (unsigned short)((char *)&use->obj->since.min - cm_FieldObject),
          &ai_Time_rec.min);
      cm_AddFieldDelta(
          4, 1, (unsigned short)((char *)&use->obj->since.sec - cm_FieldObject),
          &ai_Time_rec.sec);
      cm_SendFieldDeltas();
    }
    if (entry->minutes == 0)
      cm_SendExSellObject(-1, ch->netId, use->obj->id, 1, ai_OwnPlayer, 0);
    if (entry->law != -1) {
      if (ch->bld2 != 0)
        gv_Accuse(entry->law, 1, ch->netId, -1, ch->bld2->id);
      else
        gv_Accuse(entry->law, 1, ch->netId, -1, -1);
    }
    if (ch->kind == 6 && use->handled == 0) {
      int index;

      found = ai_FindUsableGoodIndex(use->obj->id, &index);
      if (use->effect == 1)
        txt_Format(text, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1);
      ai_UseObjPanel(text);
    }
  }
  return ret;
}
/* 0x5cfb60, the use callback of the Domizil good 0x173 (the +0x14 pointer of the table entry 0x62c6c0):
   pays the character ch 2 money with gm_SendMoneyDelta (message 0x5a, the netId at +4); returns 1. */

int ai_UseGoodAddMoney(AICHAR *ch, G8USE *use) {
  gm_SendMoneyDelta(ch->netId, 2);
  return 1;
}
/* 0x5cfb80, the use callback of the Domizil good 0x175 (the +0x14 pointer of the table entry 0x62c6dc;
   ai_UseGood gives it the effect 1 only one time in three): effect 1 adds 10% of the character's life
   (AICHAR.f01c) with cm_SendFloatDelta (0x4c4ac0); effect 0 for a player (kind 6) sets use->handled and
   shows the text 0xff0 (ai_UseObjPanel); returns 1. */

int ai_UseGoodHeal(AICHAR *ch, G8USE *use) {
  char text[0x800];

  if (use->effect == 1) {
    cm_SendFloatDelta(ch->netId, 0x1c, ch->f01c * 0.1f);
  } else if (use->effect == 0 && ch->kind == 6) {
    use->handled = 1;
    txt_Format(text, TXT_OBJ_SUB_MB_LEBENSELEXIR_ERFOLGLOS);
    ai_UseObjPanel(text);
  }
  return 1;
}
/* 0x5cfc00, the use callback of the Domizil good 0x177 (reached through its table entry +0x14): picks the target
   building, for a player (kind 6) on the town map (ai_MapPick with the prompt 0x9a, building class 2 only), else
   the building use->target; none, or a building without owner -> 0. Sends the effect message 0x76 (to the user,
   the clock, flags 10, the building's id, the good 0x177), stores the building's id into the used object's bldId
   and infects the building's owner (gm_CatchDisease): always for a player, else unless the owner holds the good
   0x2c4 and util_RandomF() <= 0.75. A player owner (kind 6 / 7) gets the news 0xff1 (key 0x5fb). Returns 1.
   Both paths are written out in full, as the original's code has them. */

int ai_UseGoodInfectOwner(AICHAR *ch, G8USE *use) {
  AIBLD *bld;
  int *id;

  if (ch->kind == 6) {
    AMOUNTCFG cfg;
    char text[0x100];

    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_WOHNSITZ);
    cfg.flags = 1;
    cfg.mode = -1;
    cfg.kind = 6;
    cfg.classMask[0] = 4;
    bld = ai_MapPick(1, &cfg, text, 0, 0);
    if (bld != 0 && bld->owner != 0) {
      AIMSG msg;

      id = &bld->id;
      msg.to = ch->netId;
      msg.type = 0x76;
      msg.fromId = -1;
      msg.time = ai_Time_rec;
      msg.flags = 10;
      msg.effect.target = *id;
      msg.effect.good = 0x177;
      cm_SendLongMessage(&msg);
      cm_BeginFieldBlock(use->obj, use->obj->objId);
      cm_AddFieldDelta(
          4, 1,
          (unsigned short)((char *)&use->obj->placeBldId - cm_FieldObject), id);
      cm_SendFieldDeltas();
      gm_CatchDisease(&ai_Chars[bld->owner], 0, 0);
      if (ai_Chars[bld->owner].kind == 6 || ai_Chars[bld->owner].kind == 7) {
        char news[0x800];

        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_KROETENSCHLEIM);
        he_ShowNews(ai_Chars[bld->owner].netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  } else {
    bld = gm_BuildQuery(1, 1, use->target);
    if (bld != 0 && bld->owner != 0) {
      AIMSG msg;

      id = &bld->id;
      msg.to = ch->netId;
      msg.type = 0x76;
      msg.fromId = -1;
      msg.time = ai_Time_rec;
      msg.flags = 10;
      msg.effect.target = *id;
      msg.effect.good = 0x177;
      cm_SendLongMessage(&msg);
      cm_BeginFieldBlock(use->obj, use->obj->objId);
      cm_AddFieldDelta(
          4, 1,
          (unsigned short)((char *)&use->obj->placeBldId - cm_FieldObject), id);
      cm_SendFieldDeltas();
      if (ai_InventoryHas(&ai_Chars[bld->owner], 0x2c4) == 0 ||
          util_RandomF() > 0.75f)
        gm_CatchDisease(&ai_Chars[bld->owner], 0, 0);
      if (ai_Chars[bld->owner].kind == 6 || ai_Chars[bld->owner].kind == 7) {
        char news[0x800];

        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_KROETENSCHLEIM);
        he_ShowNews(ai_Chars[bld->owner].netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  }
  return 0;
}
/* 0x5cff70, the use callback of the Domizil good 0x178 (reached through its table entry +0x14): picks the target
   building, for a player (kind 6) on the town map (ai_MapPick with the prompt 0x9b, the building class filter
   0x1a0744300), else the building use->target; none -> 0. Sends the effect message 0x76 (to the user, the clock,
   flags 10, the building's id, the good 0x178: the points effect he_CreatePointsEffect), then the send-home
   message 0x77 (flags 1, the building's id; he_StartSendHomeEvent), stores the building's id into the used
   object's bldId and sets the bit 0x20 of the building's word 0x5a (cm_SendSetField). An owner (not 0xffff) of
   kind 6 / 7 gets the news 0xff2 about the building (key 0x5fb). Returns 1. The message is cleared with
   D3_ZERO before and after the 0x76 message in each path, as the original's code has it. Both paths are written
   out in full with the 0x77 message and the rest, as the original has them: VC6 cross-jumps the first copy
   into the second, and the first copy's temporaries set the second path's scratch registers. */

int ai_UseGoodSendHome(AICHAR *ch, G8USE *use) {
  AIBLD *bld;
  int *id;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    AMOUNTCFG cfg;
    char text[0x100];

    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_BETRIEB);
    cfg.flags = 1;
    cfg.mode = -1;
    cfg.kind = 6;
    cfg.classMask[0] = 0xa0744300;
    cfg.classMask[1] = 0x1;
    bld = ai_MapPick(1, &cfg, text, 0, 0);
    if (bld != 0) {
      {
        AIMSG msg;

        D3_ZERO(&msg, sizeof(msg));
        msg.to = ch->netId;
        msg.type = 0x76;
        msg.fromId = -1;
        msg.time = ai_Time_rec;
        msg.flags = 10;
        id = &bld->id;
        msg.effect.target = *id;
        msg.effect.good = 0x178;
        cm_SendLongMessage(&msg);
        D3_ZERO(&msg, sizeof(msg));
      }
      {
        /* @original a message of its own block: VC6 gives it the slot of the 0x76 messages, which the
           D3_ZERO after each send has cleared, so its other fields are 0 */
        AIMSG msg;

        msg.to = ch->netId;
        msg.type = 0x77;
        msg.fromId = -1;
        msg.time = ai_Time_rec;
        msg.flags = 1;
        msg.effect.target = *id;
        cm_SendLongMessage(&msg);
      }
      cm_BeginFieldBlock(use->obj, use->obj->objId);
      cm_AddFieldDelta(
          4, 1,
          (unsigned short)((char *)&use->obj->placeBldId - cm_FieldObject), id);
      cm_SendFieldDeltas();
      cm_SendSetField(*id, 0x5a, 2, 0x20, 0);
      if (bld->owner != 0xffff &&
          (ai_Chars[bld->owner].kind == 6 || ai_Chars[bld->owner].kind == 7)) {
        char news[0x800];

        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_UNKENDUNK, bld);
        he_ShowNews(ai_Chars[bld->owner].netId, -1, news, 0, 0x5fb, 0);
      }
    } else {
      goto done;
    }
  } else {
    bld = gm_BuildQuery(1, 1, use->target);
    if (bld == 0)
      goto done;
    {
      AIMSG msg;

      D3_ZERO(&msg, sizeof(msg));
      msg.to = ch->netId;
      msg.type = 0x76;
      msg.fromId = -1;
      msg.time = ai_Time_rec;
      msg.flags = 10;
      id = &bld->id;
      msg.effect.target = *id;
      msg.effect.good = 0x178;
      cm_SendLongMessage(&msg);
      D3_ZERO(&msg, sizeof(msg));
    }
    {
      /* @original a message of its own block: VC6 gives it the slot of the 0x76 messages, which the
         D3_ZERO after each send has cleared, so its other fields are 0 */
      AIMSG msg;

      msg.to = ch->netId;
      msg.type = 0x77;
      msg.fromId = -1;
      msg.time = ai_Time_rec;
      msg.flags = 1;
      msg.effect.target = *id;
      cm_SendLongMessage(&msg);
    }
    cm_BeginFieldBlock(use->obj, use->obj->objId);
    cm_AddFieldDelta(
        4, 1, (unsigned short)((char *)&use->obj->placeBldId - cm_FieldObject),
        id);
    cm_SendFieldDeltas();
    cm_SendSetField(*id, 0x5a, 2, 0x20, 0);
    if (bld->owner != 0xffff &&
        (ai_Chars[bld->owner].kind == 6 || ai_Chars[bld->owner].kind == 7)) {
      char news[0x800];

      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_UNKENDUNK, bld);
      he_ShowNews(ai_Chars[bld->owner].netId, -1, news, 0, 0x5fb, 0);
    }
  }
  ret = 1;
done:
  return ret;
}
/* 0x5d0320, the use callback of the Domizil good 0x17b (reached through its table entry +0x14): picks the target
   character, for a player (kind 6) with the special-amount menu (ai_AmountMenu, the gypsy filter, mode 0x400, the
   prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. Sends it the skill-bonus message 0x82:
   the skills 3 and 2 lose 1/6 each for 24 hours (flags 2). A player target (kind 6 / 7) gets the news 0xff8 (key
   0x5fb). Returns 1. Both paths are written out in full, as the original's code has them. */

int ai_UseGoodWeakenSkills(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x800];
  AICHAR *target;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target != 0) {
      AIMSG msg;
      msg.type = 0x82;
      msg.to = target->netId;
      msg.fromId = -1;
      msg.flags = 2;
      msg.skillBonus.skill1 = 3;
      msg.skillBonus.bonus1 = -1.0f / 6.0f;
      msg.skillBonus.skill2 = 2;
      msg.skillBonus.bonus2 = -1.0f / 6.0f;
      msg.skillBonus.hours = 24;
      cm_SendLongMessage(&msg);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_STARKBIER_ERFOLG);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      AIMSG msg;
      msg.type = 0x82;
      msg.to = target->netId;
      msg.fromId = -1;
      msg.flags = 2;
      msg.skillBonus.skill1 = 3;
      msg.skillBonus.bonus1 = -1.0f / 6.0f;
      msg.skillBonus.skill2 = 2;
      msg.skillBonus.bonus2 = -1.0f / 6.0f;
      msg.skillBonus.hours = 24;
      cm_SendLongMessage(&msg);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_STARKBIER_ERFOLG);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  }
  return 0;
}
#ifdef DCP_TARGET_tl
/* tl:0x5be140, the use callback of the Domizil good 0x17c, which has no effect of its own and returns 1: the TL's
   image holds `mov eax, 1; ret` here between ai_UseGoodWeakenSkills (0x17b) and ai_UseGoodWeakenSkills2 (0x17d), the
   survivor of the `return 1` fold group (/OPT:ICF) that ai_RegisterBaseActions stores and ai_DecideLeisureAction
   calls. The exe folds its copy away (no address); there lcdom.c keeps it at its file's end */
int ai_UseGoodNoEffect(AICHAR *ch, G8USE *use) { return 1; }
#endif
/* 0x5d0530, the use callback of the Domizil good 0x17d (reached through its table entry +0x14), the twin of
   ai_UseGoodWeakenSkills: a player (kind 6) picks the target character with the same special-amount menu (prompt
   0x9c) and sends it the skill-bonus message 0x82: skill 0 loses 1/6 and skill 4 loses 1/3 for 24 hours (flags
   2); for any other user the target is use->target (gm_FindChar) and no message is sent. A player target (kind
   6 / 7) gets the news 0xff6 (key 0x5fb). Returns 1, 0 without a target. */

int ai_UseGoodWeakenSkills2(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x800];
  AICHAR *target;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target != 0) {
      AIMSG msg;
      msg.type = 0x82;
      msg.to = target->netId;
      msg.fromId = -1;
      msg.flags = 2;
      msg.skillBonus.skill1 = 0;
      msg.skillBonus.bonus1 = -1.0f / 6.0f;
      msg.skillBonus.skill2 = 4;
      msg.skillBonus.bonus2 = -1.0f / 3.0f;
      msg.skillBonus.hours = 24;
      cm_SendLongMessage(&msg);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_SCHAEDELBRAND_ERFOLG);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_SCHAEDELBRAND_ERFOLG);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  }
  return 0;
}
/* 0x5d06e0, the use callback of the Domizil good 0x17e (the +0x14 pointer of the table entry 0x62c784;
   the "Unversehrtheit" good ai_DecideUseHealthObject wants while a character has an ailment): clears the
   low bits of the first set ailment field of ch->ailments (the mask of its field: 7, 0x30, 0x300, 0x1000,
   0xc000, 0x20000, 0x100000, 0x800000, 0x6000000) with cm_SendSetField; returns 1. */

int ai_UseGoodCureAilment(AICHAR *ch, G8USE *use) {
  unsigned int f;
  int mask;

  f = ch->ailments;
  if (f != 0) {
    mask = 0;
    if (f & 0xf)
      mask = 7;
    else if (f & 0xf0)
      mask = 0x30;
    else if (f & 0xf00)
      mask = 0x300;
    else if (f & 0x3000)
      mask = 0x1000;
    else if (f & 0x1c000)
      mask = 0xc000;
    else if (f & 0xe0000)
      mask = 0x20000;
    else if (f & (7 << 20))
      mask = 0x100000;
    else if (f & 0x1800000)
      mask = 8 << 20;
    else if (f & 0x1e000000)
      mask = 0x6000000;
    cm_SendSetField(ch->netId, 0x2c, 4, 0, mask);
  }
  return 1;
}
/* 0x5d0780, the use callback of the Domizil good 0x161 (reached through its table entry +0x14): picks the target
   building, for a player (kind 6) on the town map (ai_MapPick with the prompt 0x9b, the class filter 0x90010,
   kind 4), else the building use->target; none -> 0. Every character in that building (AICHAR.bld) has its
   b1c5 halved, rounded up, sent as a field delta. Returns 1. (am.c's AI uses the good where the workers' b1c5
   averages at least 6; what b1c5 means is not known.) */

int ai_UseGoodHalveWorkerValue(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  unsigned char value;
  AIBLD *bld;
  int i;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_BETRIEB);
    cfg.flags = 1;
    cfg.mode = -1;
    cfg.kind = 4;
    cfg.classMask[0] = 0x90010;
    cfg.classMask[1] = 0x0;
    bld = ai_MapPick(1, &cfg, text, 0, 0);
    if (bld == 0)
      goto done;
    ret = 1;
  } else {
    bld = gm_BuildQuery(1, 1, use->target);
    if (bld == 0)
      goto done;
    ret = 1;
  }
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].bld == bld) {
      value = ai_Chars[i].b1c5 % 2 + ai_Chars[i].b1c5 / 2;
      cm_BeginFieldBlock(&ai_Chars[i], ai_Chars[i].netId);
      cm_AddFieldDelta(
          1, 1, (unsigned short)((char *)&ai_Chars[i].b1c5 - cm_FieldObject),
          &value);
      cm_SendFieldDeltas();
    }
  }
done:
  return ret;
}
/* 0x5d08c0, raises a skill of the character ch by a trial step (he.c's trial event calls it for both of its
   skills): skill 0 .. 4 (>= 5 -> 0); a skill value n of 252 or more -> 0. With x = (252 - n) / 252 and
   y = 0.6x + 0.2 the amount is (1 - y + util_RandomF() * y) * 42x + 1, cut so that n + amount stays at 252; a
   nonzero amount goes out with cm_SendAddSkill (the netId, the skill, the amount). Returns 1. */

int ai_ApplyTrialStep(AICHAR *ch, int skill) {
  float x;
  float y;
  unsigned char amount;

  if (skill < 5 && !((float)ch->skills[skill] >= 252.0f)) {
    x = (252.0f - ch->skills[skill]) * (1.0f / 252.0f);
    y = x * 0.6f + 0.2f;
    amount =
        (unsigned char)(int)(x * (((1.0f - y) + util_RandomF() * y) * 42.0f) +
                             1.0f);
    if ((float)(ch->skills[skill] + amount) > 252.0f)
      amount = (unsigned char)(int)(252.0f - ch->skills[skill]);
    if (amount != 0)
      cm_SendAddSkill(ch->netId, skill, amount);
    return 1;
  }
  return 0;
}
/* 0x5d09d0, the use callback of the Domizil record 9 (the good 0x162, 0x62c51c): the character kind 6 picks
   the target in the special-amount list 0x5bea00 (the text 0x5176d0 0x9d), every other kind takes the use's
   target 0x505df0; the target's trial step 1 (0x5d08c0) runs and 1, 0 without a target. */

int ai_TrialStep1(AICHAR *ch, G8USE *use) {
  char text[0x100];
  AICHAR *target;

  if (ch->kind == 6) {
    txt_Format(text, TXT_M_VERSCHIEDENE_KIND);
    target = ai_SpecialAmountList(ch, text);
    if (target != 0) {
      ai_ApplyTrialStep(target, 1);
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      ai_ApplyTrialStep(target, 1);
      return 1;
    }
  }
  return 0;
}
/* 0x5d0a40, the use callback of the Domizil record 10 (the good 0x163, 0x62c538): the character kind 6 picks
   the target in the special-amount list 0x5bea00 (the text 0x5176d0 0x9d), every other kind takes the use's
   target 0x505df0; the target's trial step 3 (0x5d08c0) runs and 1, 0 without a target. */

int ai_TrialStep3(AICHAR *ch, G8USE *use) {
  char text[0x100];
  AICHAR *target;

  if (ch->kind == 6) {
    txt_Format(text, TXT_M_VERSCHIEDENE_KIND);
    target = ai_SpecialAmountList(ch, text);
    if (target != 0) {
      ai_ApplyTrialStep(target, 3);
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      ai_ApplyTrialStep(target, 3);
      return 1;
    }
  }
  return 0;
}
/* 0x5d0ab0, the use callback of the Domizil record 11 (the good 0x164, 0x62c554): the character kind 6 picks
   the target in the special-amount list 0x5bea00 (the text 0x5176d0 0x9d), every other kind takes the use's
   target 0x505df0; the target's trial step 4 (0x5d08c0) runs and 1, 0 without a target. */

int ai_TrialStep4(AICHAR *ch, G8USE *use) {
  char text[0x100];
  AICHAR *target;

  if (ch->kind == 6) {
    txt_Format(text, TXT_M_VERSCHIEDENE_KIND);
    target = ai_SpecialAmountList(ch, text);
    if (target != 0) {
      ai_ApplyTrialStep(target, 4);
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      ai_ApplyTrialStep(target, 4);
      return 1;
    }
  }
  return 0;
}
/* 0x5d0b20, the use callback of the Domizil good 0x167 (reached through its table entry +0x14): picks the target
   character, for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400 with the partner
   bit 1 for a player whose sex byte is set, else 2; the prompt 0x9c), else the character use->target
   (gm_FindChar); none -> 0. The target's relation to the user rises by 25, 50 when the user holds the good 0x2c5
   (cm_SendRelations); a player target (kind 6 / 7) gets the news 0xfe9 naming the user (key 0x5ec). Returns 1. */

int ai_UseGoodRaiseRelation(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x400];
  AICHAR *target;
  int factor;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = 0x400 | (ai_Chars[ai_PlayerId].sex != 0 ? 1 : 2);
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target == 0)
      return 0;
    ret = 1;
  } else {
    target = gm_FindChar(use->target);
    if (target != 0)
      ret = 1;
  }
  if (target != 0) {
    factor = ai_InventoryHas(ch, 0x2c5) != 0 ? 2 : 1;
    cm_SendRelations(ch->netId, target->netId, factor * 25, 1);
    if (target->kind == 6 || target->kind == 7) {
      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_GEDICHT_ERFOLG, ch->id);
      he_ShowNews(target->netId, -1, news, 0, 0x5ec, 0);
    }
  }
  return ret;
}
/* 0x5d0c70, a message callback (484 B): param_1 the message record (+2 the type, +4 the handle), param_2
   the request record (+4 / +8 the two target ids). Type 6: the config cfg (20 dwords, [1] = 0x400, [2] /
   [3] = U_I (0x5eed68) / U_I (0x5eed6c), [4] = 6, [7 .. 14] = -1) with the text 0x5176d0 (0x9c) opens
   the first window 0x5c1130 (cfg, text, 0, 0); then [5] = 3 and the word [9] = the first record's id,
   the text 0x5176d0 (0x9e) opens the second window with the same cfg; other types: the two targets
   0x505df0 (param_2 + 4 / + 8); a missing record -> 0. Then the amount -40 or -80 by 0x5ba6b0 (param_1,
   0x2c5) and two 0x4c4b00 transfers between the two records (the handles +4, the amount, 1). When the
   first record's type is 6 / 7 the text 0x5176d0 (0xfea, the second record's word) goes through
   0x53dda0 (the first + 4, -1, 1, 0x5fb); when the second's is, the text 0x5176d0 (0xfeb, the first
   word twice) goes through 0x53dda0 (the second + 4, -1, 1, 0x5fb). Returns 1 (0 without records). */

int ai_QuarrelCallback(AICHAR *ch, G8USE *req) {
  AMOUNTCFG cfg;
  char text[0x100];
  char text2[0x400];
  AICHAR *a;
  AICHAR *b;
  int amount;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    a = ai_AmountMenu(&cfg, text, 0, 0);
    if (a == 0)
      goto done;
    cfg.option14 = 3;
    cfg.ids[0] = a->id;
    txt_Format(text, TXT_M_VERSCHIEDENE_VERFEINDEN);
    b = ai_AmountMenu(&cfg, text, 0, 0);
    if (b == 0)
      goto done;
  } else {
    /* @original ret set to 0 again in this arm (already 0): its reference in the else block
       ranks req above ch, so ch takes ebx and ret's kind-6 piece esi */
    ret = 0;
    a = gm_FindChar(req->target);
    b = gm_FindChar(req->arg);
    if (a == 0 || b == 0)
      goto done;
  }
  amount = (ai_InventoryHas(ch, 0x2c5) != 0 ? 2 : 1) * -40;
  cm_SendRelations(a->netId, b->netId, amount, 1);
  cm_SendRelations(b->netId, a->netId, amount, 1);
  if (a->kind == 6 || a->kind == 7) {
    txt_Format(text2, TXT_OBJ_SUB_MB_OPFER_1_HASSTIRADE_ERFOLG, b->id);
    he_ShowNews(a->netId, -1, text2, 1, 0x5fb, 0);
  }
  if (b->kind == 6 || b->kind == 7) {
    txt_Format(text2, TXT_OBJ_SUB_MB_OPFER_2_HASSTIRADE_ERFOLG, a->id, a->id);
    he_ShowNews(b->netId, -1, text2, 1, 0x5fb, 0);
  }
  ret = 1;
done:
  return ret;
}
/* 0x5d0e60, the use callback of the Domizil good 0x168 (the +0x14 pointer of the table entry 0x62c5e0):
   marks the use handled, then 0x505ca0 (5, pick) gives a shuffled 0 .. 4 order and the first pick whose
   skill counter ch->skills[pick[i]] is below 0xfc runs the trial step 0x5d08c0 (ch, the pick) and is
   remembered. A kind 6 character: 0x4c5870 (ch->netId) and the text 0x5176d0 (0xfe8, the used object's
   id * 2 + 0xd71, the pick + 0x16b7) through the use-object panel 0x5cf820. Returns 1. */

int ai_UseGoodTrialStep(AICHAR *ch, G8USE *use) {
  int pick[5];
  char text[0x800];
  int i;
  int n;
  int found = 0;

  use->handled = 1;
  gm_Shuffled(5, pick);
  for (i = 0, n = 0; n < 1 && i < 5; i++) {
    if (ch->skills[pick[i]] < 0xfc) {
      ai_ApplyTrialStep(ch, pick[i]);
      found = pick[i];
      n++;
    }
  }
  if (ch->kind == 6) {
    cm_SendSkillsChanged(ch->netId);
    txt_Format(text, TXT_OBJ_SUB_FB_ERFOLG,
               use->obj->id * 2 + TXT_OBJ_TUERRIEGEL_HILFE, found + 0x16b7);
    ai_UseObjPanel(text);
  }
  return 1;
}
/* 0x5d0f20, the use callback of the Domizil good 0x16a (the +0x14 pointer of the table entry 0x62c5fc): marks the
   use handled and picks the target character, for a player (kind 6) with the special-amount menu (the gypsy
   filter, mode 0x400, the prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. Three random
   office holders (ai_Chars from a random start, steps 1 / 7 / 13: a used record of kind below 10 with an office,
   not the target, the user or an earlier pick) each get the target's relation lowered by 20, 40 when the user
   holds the good 0x2c5 (cm_SendRelations). A player target (kind 6 / 7) gets the news 0xfec naming the three,
   each player pick the news 0xfed naming the target (key 0x5fb); a player user sees the text 0xfe8 (the good's
   rank + 1 and the three) in the use-object panel. Returns 1. */

int ai_UseGoodLowerOfficialRelations(AICHAR *ch, G8USE *use) {
  AICHAR *pick[3];
  int index;
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x800];
  AICHAR *target;
  G9DOMIZIL *found;
  int level;
  int amount;
  int ret;
  int id;
  int n;
  int i;

  use->handled = 1;
  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target != 0) {
    level = ai_InventoryHas(ch, 0x2c5) != 0 ? 2 : 1;
    id = util_Random(0x300);
    for (n = 0x300; n != 0; n--, id = (id + 1) % 0x300) {
      if (id != target->id && id != ch->id && ai_Chars[id].id != 0xffff &&
          ai_Chars[id].kind < 10 && ai_Chars[id].officeKind != 0) {
        pick[0] = &ai_Chars[id];
        break;
      }
    }
    id = util_Random(0x300);
    for (n = 0x300; n != 0; n--, id = (id + 7) % 0x300) {
      if (id != target->id && id != ch->id && id != pick[0]->id &&
          ai_Chars[id].id != 0xffff && ai_Chars[id].kind < 10 &&
          ai_Chars[id].officeKind != 0) {
        pick[1] = &ai_Chars[id];
        break;
      }
    }
    id = util_Random(0x300);
    for (n = 0x300; n != 0; n--, id = (id + 13) % 0x300) {
      if (id != target->id && id != ch->id && id != pick[0]->id &&
          id != pick[1]->id && ai_Chars[id].id != 0xffff &&
          ai_Chars[id].kind < 10 && ai_Chars[id].officeKind != 0) {
        pick[2] = &ai_Chars[id];
        break;
      }
    }
    amount = level * -20;
    cm_SendRelations(target->netId, pick[0]->netId, amount, 1);
    cm_SendRelations(target->netId, pick[1]->netId, amount, 1);
    cm_SendRelations(target->netId, pick[2]->netId, amount, 1);
    if (target->kind == 6 || target->kind == 7) {
      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BRIEF_AUS_ROM_ERFOLG, pick[0]->id,
                 pick[1]->id, pick[2]->id);
      he_ShowNews(target->netId, -1, news, 1, 0x5fb, 0);
    }
    txt_Format(news, TXT_OBJ_SUB_MB_AMTSPERSON_BRIEF_AUS_ROM_ERFOLG,
               target->id);
    for (i = 0; i < 3; i++) {
      if (pick[i]->kind == 6 || pick[i]->kind == 7)
        he_ShowNews(pick[i]->netId, -1, news, 0, 0x5fb, 0);
    }
    if (ch->kind == 6) {
      found = ai_FindUsableGoodIndex(use->obj->id, &index);
      txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, pick[0]->id,
                 pick[1]->id, pick[2]->id);
      ai_UseObjPanel(news);
      ret = 1;
    } else {
      /* @original ret = 1 written in both arms: the arms' two return copies keep ebp's push in
         the prologue and ch->kind loaded into cl at the top */
      ret = 1;
    }
  }
  return ret;
}
/* 0x5d1300, the use callback of the Domizil good 0x16c (the +0x14 pointer of the table entry 0x62c634): like
   ai_UseGoodTrialStep with two steps - marks the use handled, gm_Shuffled (5, pick) gives a shuffled 0 .. 4
   order and the first two picks whose skill counter ch->skills[pick[i]] is below 0xfc run the trial step
   ai_ApplyTrialStep (ch, the pick) and are remembered. A kind 6 character: cm_SendSkillsChanged (ch->netId)
   and the text 0xfe8 (the used object's id * 2 + 0xd71, the second and the first pick + 0x16b7) through the
   use-object panel. Returns 1. */

int ai_UseGoodTwoTrialSteps(AICHAR *ch, G8USE *use) {
  int first;
  int pick[5];
  char text[0x800];
  int second;
  int i;
  int n;

  second = 0;
  first = 0;
  use->handled = 1;
  gm_Shuffled(5, pick);
  for (i = 0, n = 0; n < 2 && i < 5; i++) {
    if (ch->skills[pick[i]] < 0xfc) {
      ai_ApplyTrialStep(ch, pick[i]);
      n++;
      if (n == 1)
        first = pick[i];
      else if (n == 2)
        second = pick[i];
    }
  }
  if (ch->kind == 6) {
    cm_SendSkillsChanged(ch->netId);
    txt_Format(text, TXT_OBJ_SUB_FB_ERFOLG,
               use->obj->id * 2 + TXT_OBJ_TUERRIEGEL_HILFE, second + 0x16b7,
               first + 0x16b7);
    ai_UseObjPanel(text);
  }
  return 1;
}
/* 0x5d13e0, the use callback of the Domizil good 0x170 (the +0x14 pointer of the table entry 0x62c688): marks the
   use handled; three random characters of the other sex (ai_Chars from a random start, steps 1 / 7 / 13: a
   used record of kind below 10, not the user or an earlier pick; the first one must hold an office) each get
   their relation to the user raised by 20 (cm_SendRelations). Each player pick (kind 6 / 7) gets the news
   0xfef naming the user (key 0x5ec); a player user sees the text 0xfe8 (the good's rank + 1 and the three) in
   the use-object panel. Returns 1. */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_UseGoodTwoTrialSteps and ai_UseGoodCharmOtherSex) are ours, the
   minimum that has the fitted key (224, 4): 47 stores through p, 4 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_usegood_1(int *p, int a) {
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
  p[40] = a;
  p[41] = a;
  p[42] = a;
  p[43] = a;
  p[44] = a;
  p[45] = a;
  p[46] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
}
#endif
int ai_UseGoodCharmOtherSex(AICHAR *ch, G8USE *use) {
  AICHAR *pick[3];
  int index;
  char news[0x800];
  G9DOMIZIL *found;
  int id;
  int n;
  int i;

  use->handled = 1;
  id = util_Random(0x300);
  for (n = 0x300; n != 0; n--, id = (id + 1) % 0x300) {
    if (id != ch->id && ai_Chars[id].id != 0xffff && ai_Chars[id].kind < 10 &&
        ai_Chars[id].sex != ch->sex && ai_Chars[id].officeKind != 0) {
      pick[0] = &ai_Chars[id];
      break;
    }
  }
  id = util_Random(0x300);
  for (n = 0x300; n != 0; n--, id = (id + 7) % 0x300) {
    if (id != ch->id && id != pick[0]->id && ai_Chars[id].id != 0xffff &&
        ai_Chars[id].kind < 10 && ai_Chars[id].sex != ch->sex) {
      pick[1] = &ai_Chars[id];
      break;
    }
  }
  id = util_Random(0x300);
  for (n = 0x300; n != 0; n--, id = (id + 13) % 0x300) {
    if (id != ch->id && id != pick[0]->id && id != pick[1]->id &&
        ai_Chars[id].id != 0xffff && ai_Chars[id].kind < 10 &&
        ai_Chars[id].sex != ch->sex) {
      pick[2] = &ai_Chars[id];
      break;
    }
  }
  cm_SendRelations(ch->netId, pick[0]->netId, 20, 1);
  cm_SendRelations(ch->netId, pick[1]->netId, 20, 1);
  cm_SendRelations(ch->netId, pick[2]->netId, 20, 1);
  txt_Format(news, TXT_OBJ_SUB_MB_OPFER_MOSCHUSDUFT_ERFOLG, ch->id);
  for (i = 0; i < 3; i++) {
    if (pick[i]->kind == 6 || pick[i]->kind == 7)
      he_ShowNews(pick[i]->netId, -1, news, 0, 0x5ec, 0);
  }
  if (ch->kind == 6) {
    found = ai_FindUsableGoodIndex(use->obj->id, &index);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, pick[0]->id,
               pick[1]->id, pick[2]->id);
    ai_UseObjPanel(news);
  }
  return 1;
}
/* 0x5d1680, the use callback of the Domizil good 0x16d (the +0x14 pointer of the table entry 0x62c66c): picks
   two characters, for a player (kind 6) with two special-amount menus (the gypsy filter, mode 0x400, the
   prompts 0x9c and 0x9e; the second leaves out the first pick: option14 3, ids[0]), else the characters
   use->target and use->arg (gm_FindChar); a missing one -> 0. Their relations to each other fall by 25 both
   ways (cm_SendRelations); each player of the two (kind 6 / 7) gets the news 0xfee naming the other (key
   0x5fb). Returns 1. */

int ai_UseGoodSowDiscord(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x400];
  AICHAR *a;
  AICHAR *b;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    a = ai_AmountMenu(&cfg, text, 0, 0);
    if (a == 0)
      goto done;
    cfg.option14 = 3;
    cfg.ids[0] = a->id;
    txt_Format(text, TXT_M_VERSCHIEDENE_VERFEINDEN);
    b = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    a = gm_FindChar(use->target);
    b = gm_FindChar(use->arg);
    if (a == 0)
      goto done;
  }
  if (b != 0) {
    ret = 1;
    cm_SendRelations(a->netId, b->netId, -25, 1);
    cm_SendRelations(b->netId, a->netId, -25, 1);
    if (a->kind == 6 || a->kind == 7) {
      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BLUME_DER_ZWIETRACHT_ERFOLG, b->id);
      he_ShowNews(a->netId, -1, news, 0, 0x5fb, 0);
    }
    if (b->kind == 6 || b->kind == 7) {
      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BLUME_DER_ZWIETRACHT_ERFOLG, a->id);
      he_ShowNews(b->netId, -1, news, 0, 0x5fb, 0);
    }
  }
done:
  return ret;
}
/* 0x5d1830, the use callback of the Domizil good 0x15c (the +0x14 pointer of the table entry 0x62c4ac):
   walks the running tribute events 0x35 (0x53e400 (1, 0, 0x35) / 0x53e300) and, for each whose collector
   ev->idbc is ch->netId, shows the tribute claim news 0x5a8d80 (ch, the payer record ai_Chars[ev->chr]),
   sets the event's end time to ai_Time_rec and gives it its slot (0x4c4c60, -1). Returns 1. */

int ai_UseGoodTributeClaim(AICHAR *ch, G8USE *use) {
  AIJOB *ev;

  ev = he_FindEvent(1, 0, 0x35);
  while (ev != 0) {
    if ((int)ch->netId == ev->idbc) {
      ai_ShowTributeClaimNews(ch, &ai_Chars[ev->chr]);
      ev->end = ai_Time_rec;
      cm_SendExSetHE(-1, ev);
    }
    ev = he_NextEvent();
  }
  return 1;
}
/* 0x5d18c0, the use callback of the Domizil good 0x2b8 (the +0x14 pointer of the table entry 0x62c998): picks the
   target character, for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400, the
   prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. Sets the bit 0x100000 of the
   target's flags1cc (cm_SendSetField): the next round start (main_RundenBeginn) charges it 3 action points
   (the AP event 0xf18) unless it holds the good 0x2c4, and clears the bit. Returns 1. */

int ai_UseGoodDrainActionPoints(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x100];
  AICHAR *target;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  cm_SendSetField(target->netId, 0x1cc, 4, 0x100000, 0);
  return 1;
}
/* 0x5d1990, the use callback of the Domizil good 0x2bb (the +0x14 pointer of the table entry 0x62c9ec): picks the
   target character, for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400, the
   prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. In a shuffled 0 .. 4 order
   (gm_Shuffled) the first skill in which the user is above 21 is lowered by 21 for the target
   (cm_SendAddSkill); a player target (kind 6 / 7) gets the news 0x100a naming the skill (0x16b7 + it, key
   0x5fb), and a player user sees the text 0x1099 (the target, the skill) inside 0xfe8 in the use-object
   panel. Marks the use handled and returns 1. */

int ai_UseGoodDrainSkill(AICHAR *ch, G8USE *use) {
  int pick[5];
  AMOUNTCFG cfg;
  char text[0x200];
  char news[0x800];
  AICHAR *target;
  int i;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  gm_Shuffled(5, pick);
  for (i = 0; i < 5; i++) {
    if (ch->skills[pick[i]] > 0x15) {
      cm_SendAddSkill(target->netId, pick[i], -0x15);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_VERGESSLICHKEIT_ERFOLG,
                   pick[i] + TXT_TALENTE);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      if (ch->kind == 6) {
        txt_Format(text,
                   TXT_OBJ_ANWENDUNG_BRODEM_DER_VERGESSLICHKEIT_SPIELER_ERFOLG,
                   target->id, pick[i] + TXT_TALENTE);
        txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
        ai_UseObjPanel(news);
      }
      break;
    }
  }
  use->handled = 1;
  return 1;
}
/* 0x5d1b30, the use callback of the Domizil good 0x2bc (the +0x14 pointer of the table entry 0x62ca08): picks a
   building and a character, for a player (kind 6) on the town map (ai_MapPick with the prompt txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB],
   the class filter 0x1a0744300, kind 6) and then with the special-amount menu (the gypsy filter, mode 0x400,
   leaving out the building's owner: option14 3, ids[0]; the prompt txt_Ptrs[TXT_M_VERSCHIEDENE_OPFER]), else the character
   use->target (gm_FindChar) and the building use->arg (gm_FindById); a missing one -> 0. The character's
   relation to the building's owner falls by 20 + a random 0 .. 31 (cm_SendRelations, handed the character's
   id), and every kind 0 character in the building loses 10 .. 30% of its life (gm_AddHealth). A player
   character (kind 6 / 7) gets the news 0x100b (the owner, the building; key 0x5fb), a player user sees the
   text 0x109b (the character, the owner, the building) inside 0xfe8 in the use-object panel. Marks the use
   handled and returns 1. */

int ai_UseGoodHarmBuilding(AICHAR *ch, G8USE *use) {
  AIBLD *bld;
  AMOUNTCFG cfg;
  char text[0x200];
  char news[0x800];
  AICHAR *target;
  int i;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    cfg.flags = 1;
    cfg.mode = -1;
    cfg.kind = 6;
    cfg.classMask[0] = 0xa0744300;
    cfg.classMask[1] = 0x1;
    bld = ai_MapPick(1, &cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB], 0, 0);
    if (bld == 0)
      return 0;
    cfg.option14 = 3;
    cfg.ids[0] = bld->owner;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_OPFER], 0, 0);
    if (target == 0)
      return 0;
  } else {
    target = gm_FindChar(use->target);
    if (target == 0)
      return 0;
    gm_FindById(&bld, 0, 0, use->arg);
    if (bld == 0)
      return 0;
  }
  cm_SendRelations(target->id, ai_Chars[bld->owner].netId,
                   -20 - util_Random(0x20), 1);
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].kind == 0 && ai_Chars[i].bld == bld)
      gm_AddHealth(i, -((util_RandomF() * 0.2f + 0.1f) * ai_Chars[i].f01c));
  }
  if (target->kind == 6 || target->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_BERSERKERWUT_ERFOLG,
               bld->owner, bld->owner, bld);
    he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
  }
  if (ch->kind == 6) {
    txt_Format(text, TXT_OBJ_ANWENDUNG_BRODEM_DER_BERSERKERWUT_SPIELER_ERFOLG,
               target->id, bld->owner, bld);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
    ai_UseObjPanel(news);
  }
  use->handled = 1;
  return 1;
}
/* 0x5d1da0, the use callback of the Domizil good 0x2bd (the +0x14 pointer of the table entry 0x62ca24): picks a
   building, for a player (kind 6) on the town map (ai_MapPick with the prompt txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB], the class filter
   0x1a0744300, kind 6), else the building use->target (gm_FindById); none -> 0. In the building's store (the
   object kind 6 / 0x2a of its objList, gm_Query) every good held more than once loses 10 .. 30% of its
   count, at least 1 (cm_SendExSellObject from the store). A player owner (kind 6 / 7) gets the news 0x100c
   naming the building (key 0x5fb), a player user sees the text 0x109d (the owner, the building) inside 0xfe8
   in the use-object panel. Marks the use handled and returns 1. */

int ai_UseGoodSpoilStock(AICHAR *ch, G8USE *use) {
  AIBLD *bld;
  AMOUNTCFG cfg;
  char text[0x200];
  char news[0x800];
  AICHAR *owner;
  AIOBJ *store;
  AIOBJ *item;
  int n;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    cfg.flags = 1;
    cfg.mode = -1;
    cfg.kind = 6;
    cfg.classMask[0] = 0xa0744300;
    cfg.classMask[1] = 0x1;
    bld = ai_MapPick(1, &cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB], 0, 0);
    if (bld == 0)
      return 0;
  } else {
    gm_FindById(&bld, 0, 0, use->target);
    if (bld == 0)
      return 0;
  }
  owner = &ai_Chars[bld->owner];
  store = gm_Query(bld->objList, 2, 6, 0, 0x2a);
  if (store != 0) {
    gm_Query(store->list, 1, 5);
    for (item = gm_Query(store->list, 1, 5); item != 0; item = gm_QueryNext()) {
      if (item->count > 1) {
        n = (int)((util_RandomF() * 0.2f + 0.1f) * item->count) < 1
                ? 1
                : (int)((util_RandomF() * 0.2f + 0.1f) * item->count);
        cm_SendExSellObject(-1, store->objId, item->id, n, ai_OwnPlayer, 0);
      }
    }
  }
  if (owner->kind == 6 || owner->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_BRODEM_DER_FAEULNIS_ERFOLG, bld);
    he_ShowNews(owner->netId, -1, news, 0, 0x5fb, 0);
  }
  if (ch->kind == 6) {
    txt_Format(text, TXT_OBJ_ANWENDUNG_BRODEM_DER_FAEULNIS_SPIELER_ERFOLG,
               bld->owner, bld);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
    ai_UseObjPanel(news);
  }
  use->handled = 1;
  return 1;
}
/* 0x5d1fb0, the use callback of the Domizil record 57 (0x62ca5c, the text id 0x2bf): picks the target
   character, for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400, option14 3,
   the prompt txt_Ptrs[TXT_M_VERSCHIEDENE_OPFER]), else the character use->target (gm_FindChar); none -> 0. Three office holders
   (ai_Chars from a random start with a random ai_CharWalkSteps step: a used record holding an office, not the
   user nor the target) each get the target's relation to them raised by 20 .. 51 (cm_SendRelations), and the
   target loses 50 .. 113 life (gm_AddHealth). The target, if a player (kind 6 / 7), gets the news 0x100d,
   each player office holder 0x100e / 0x100f (key 0x5fb); marks the use handled, and a player user sees the
   text 0x10a1 (the target, the three) inside 0xfe8 in the use-object panel. Returns 1. */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_UseGoodSpoilStock and ai_UseGoodCharmOfficials) are ours, the
   minimum that has the fitted key (304, 22): 45 stores through p, 22 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_usegood_2(int *p, int a) {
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
  p[40] = a;
  p[41] = a;
  p[42] = a;
  p[43] = a;
  p[44] = a;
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
}
#endif
int ai_UseGoodCharmOfficials(AICHAR *ch, G8USE *use) {
  AICHAR *pick[3];
  AMOUNTCFG cfg;
  char news[0x800];
  char text[0x200];
  AICHAR *target;
  int id;
  int step;
  int n;
  int i;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    cfg.option14 = 3;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_OPFER], 0, 0);
    if (target == 0)
      return 0;
  } else {
    target = gm_FindChar(use->target);
    if (target == 0)
      return 0;
  }
  id = util_Random(0x300);
  step = ai_CharWalkSteps[util_Random(0x10)];
  n = 3;
  do {
    if (ai_Chars[id].id != 0xffff && ai_Chars[id].officeKind != 0 &&
        &ai_Chars[id] != ch && &ai_Chars[id] != target)
      pick[--n] = &ai_Chars[id];
    id = (id + step) % 0x300;
  } while (n != 0);
  for (i = 0; i < 3; i++)
    cm_SendRelations(target->netId, pick[i]->netId, util_Random(0x20) + 20, 1);
  gm_AddHealth(target->id, -50 - util_Random(0x40));
  if (target->kind == 6 || target->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_1_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG,
               pick[0]->id, pick[0]->id, pick[1]->id, pick[2]->id);
    he_ShowNews(target->netId, -1, news, 1, 0x5fb, 0);
  }
  if (pick[0]->kind == 6 || pick[0]->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_2_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG,
               target->id, pick[1]->id, pick[2]->id);
    he_ShowNews(pick[0]->netId, -1, news, 1, 0x5fb, 0);
  }
  if (pick[1]->kind == 6 || pick[1]->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_34_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG,
               target->id, pick[0]->id, pick[2]->id);
    he_ShowNews(pick[1]->netId, -1, news, 1, 0x5fb, 0);
  }
  if (pick[2]->kind == 6 || pick[2]->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_34_DUFT_DER_BLINDEN_EIFERSUCHT_ERFOLG,
               target->id, pick[0]->id, pick[1]->id);
    he_ShowNews(pick[2]->netId, -1, news, 1, 0x5fb, 0);
  }
  use->handled = 1;
  if (ch->kind == 6) {
    txt_Format(text,
               TXT_OBJ_ANWENDUNG_DUFT_DER_BLINDEN_EIFERSUCHT_SPIELER_ERFOLG,
               target->id, pick[0]->id, pick[1]->id, pick[2]->id);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
    ai_UseObjPanel(news);
  }
  return 1;
}
/* 0x5d22e0, the use callback of the Domizil record 59 (0x62ca94, the text id 0x2c1, the mask 0x5a0): a
   character of kind 6 needs sv_CheckMoney (ch, 3) to pass (it shows the text 0x74 "not enough money"), every
   other kind needs 3 money silently; then the money delta -3 (0x50cc50, ch->netId) and 1, 0 otherwise. */

int ai_UsePayGood(AICHAR *ch, G8USE *use) {
  if (ch->kind == 6) {
    if (sv_CheckMoney(ch, 3) == 0)
      return 0;
  } else if (ch->money < 3) {
    return 0;
  }
  gm_SendMoneyDelta(ch->netId, -3);
  return 1;
}
/* 0x5d2320, the use callback of the Domizil record 60 (0x62cab0, the text id 0x2c2): picks the target character,
   for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400, the prompt 0x9c), else the
   character use->target (gm_FindChar); none -> 0. Sets the bit 0x200000 of the target's flags1cc
   (cm_SendSetField): the next round start (main_RundenBeginn) charges it 8 action points (the AP event 0xf2c)
   unless it holds the good 0x2c4, and clears the bit. Marks the use handled; a player user sees the text 0x10a7
   (the target) inside 0xfe8 in the use-object panel. Returns 1. */

int ai_UseGoodDrainActionPoints8(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x200];
  char news[0x400];
  AICHAR *target;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  cm_SendSetField(target->netId, 0x1cc, 4, 0x200000, 0);
  use->handled = 1;
  if (ch->kind == 6) {
    txt_Format(text, TXT_OBJ_ANWENDUNG_LAEHMUNGSGIFT_SPIELER_ERFOLG,
               target->id);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
    ai_UseObjPanel(news);
  }
  return 1;
}
/* 0x5d2440, the use callback of the Domizil record 61 (0x62cacc, the text id 0x2c3): picks the target character,
   for a player (kind 6) with the special-amount menu (the gypsy filter, mode 0x400, the prompt 0x9c), else the
   character use->target (gm_FindChar); none -> 0. Unless the target holds the good 0x2c4 and util_RandomF() <=
   0.75, it is held one round more (cm_SendMessage5b, heldRounds + 1). Marks the use handled; a player user sees
   the text 0x10a9 (the target) inside 0xfe8 in the use-object panel. Returns 1. */

int ai_UseGoodHoldRound(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  char text[0x200];
  char news[0x400];
  AICHAR *target;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  if (ai_InventoryHas(target, 0x2c4) == 0 || util_RandomF() > 0.75f)
    cm_SendMessage5b(target->netId, 1, 0);
  use->handled = 1;
  if (ch->kind == 6) {
    txt_Format(text, TXT_OBJ_ANWENDUNG_ANGSTGIFT_SPIELER_ERFOLG, target->id);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, text);
    ai_UseObjPanel(news);
  }
  return 1;
}
/* 0x5d2580, the use callback of the Domizil record 32 (0x62c7a0, the text id 0x229): picks the target character,
   for a player (kind 6) with the special-amount menu (flags 1, the gypsy filter, the prompt 0x9c, mode 0x400
   with the partner bit 1 or 2 by the player's sex), else the character use->target (gm_FindChar); none -> 0.
   The target's relation to the user rises by 25 (cm_SendRelations); a player target (kind 6 / 7) gets the news
   0xffa naming the user (key 0x5ec). A player user sees the text 0xfe8 (the good's rank + 1, the target) in the
   use-object panel, and the use is marked handled. Returns 1. */

int ai_UseGoodCharmPartner(AICHAR *ch, G8USE *use) {
  int index;
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x400];
  AICHAR *target;
  G9DOMIZIL *found;
  int ret;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = ((ai_Chars[ai_PlayerId].sex != 0) + 1) | 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target != 0)
      ret = 1;
  } else {
    target = gm_FindChar(use->target);
    if (target != 0)
      ret = 1;
  }
  if (target != 0) {
    cm_SendRelations(ch->netId, target->netId, 25, 1);
    if (target->kind == 6 || target->kind == 7) {
      txt_Format(news, TXT_OBJ_SUB_MB_OPFER_KNOCHENARMREIF, ch->id);
      he_ShowNews(target->netId, -1, news, 0, 0x5ec, 0);
    }
    if (ch->kind == 6) {
      found = ai_FindUsableGoodIndex(use->obj->id, &index);
      use->handled = 1;
      txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, target->id);
      ai_UseObjPanel(news);
    }
  }
  return ret;
}
/* 0x5d2720, the use callback of the Domizil record 34 (0x62c7d8, the text id 0x22c), a twin of
   ai_UseGoodWeakenSkills: picks the target character, for a player (kind 6) with the special-amount menu (the
   gypsy filter, mode 0x400, the prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. Sends it
   the skill-bonus message 0x82: skill 3 loses 0.35 for 48 hours (flags 2; skill2 is 5, bonus2 is left unset as
   the original leaves it). A player target (kind 6 / 7) gets the news 0xffb (key 0x5fb); a player user sees the
   text 0xfe8 (the good's rank + 1, the target) in the use-object panel and the use is marked handled. Returns 1.
   Both paths are written out in full, as the original's code has them. */

int ai_UseGoodWeakenSkills3(AICHAR *ch, G8USE *use) {
  int index;
  AMOUNTCFG cfg;
  char text[0x100];
  char news[0x800];
  AICHAR *target;
  G9DOMIZIL *found;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 0;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target != 0) {
      AIMSG msg;
      msg.type = 0x82;
      msg.to = target->netId;
      msg.fromId = -1;
      msg.flags = 2;
      msg.skillBonus.skill1 = 3;
      msg.skillBonus.bonus1 = -0.35f;
      msg.skillBonus.skill2 = 5;
      msg.skillBonus.hours = 48;
      cm_SendLongMessage(&msg);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_DUNKLER_VERFALL);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      found = ai_FindUsableGoodIndex(use->obj->id, &index);
      use->handled = 1;
      txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, target->id);
      ai_UseObjPanel(news);
      return 1;
    }
  } else {
    target = gm_FindChar(use->target);
    if (target != 0) {
      AIMSG msg;
      msg.type = 0x82;
      msg.to = target->netId;
      msg.fromId = -1;
      msg.flags = 2;
      msg.skillBonus.skill1 = 3;
      msg.skillBonus.bonus1 = -0.35f;
      msg.skillBonus.skill2 = 5;
      msg.skillBonus.hours = 48;
      cm_SendLongMessage(&msg);
      if (target->kind == 6 || target->kind == 7) {
        txt_Format(news, TXT_OBJ_SUB_MB_OPFER_DUNKLER_VERFALL);
        he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
      }
      return 1;
    }
  }
  return 0;
}
/* 0x5d2960, the use callback of the Domizil record 36 (0x62c810, the text id 0x22b): picks the target character,
   for a player (kind 6) with the special-amount menu (flags 1, the gypsy filter, mode 0x400, the prompt 0x9c),
   else the character use->target (gm_FindChar); none -> 0. Collects the laws in force (the gv_Decisions records
   shown by name, valueText 2, with a rule and a nonzero value); none: the target gets the news 0xffe (key 0x5fa)
   and the use fails (0). Else the target is accused of one at random (gv_Accuse, the user as accuser, the user's
   home building), a second time when the user holds the good 0x2c5. A player target (kind 6 / 7) gets the news
   0xffe (key 0x5fb); a player user sees the text 0xfe8 (the good's rank + 1, the target) in the use-object panel
   and the use is marked handled. Returns 1. */

int ai_UseGoodFrameChar(AICHAR *ch, G8USE *use) {
  int ret;
  int index;
  AMOUNTCFG cfg;
  int laws[0x1d];
  char text[0x100];
  char news[0x400];
  AICHAR *target;
  int i;
  G9DOMIZIL *found;
  int twice;
  int n;

  ret = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target == 0)
      goto done;
    ret = 1;
  } else {
    target = gm_FindChar(use->target);
    if (target == 0)
      goto done;
    ret = 1;
  }
  twice = ai_InventoryHas(ch, 0x2c5) != 0;
  n = 0;
  for (i = 0; i < 0x1d; i++) {
    if (gv_Decisions[i].valueText == 2 && (char)gv_Decisions[i].rule != 0 &&
        gv_Decisions[i].cur != 0)
      laws[n++] = gv_Decisions[i].id;
  }
  if (n == 0) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_I);
    he_ShowNews(target->netId, -1, news, 0, 0x5fa, 0);
    return 0;
  }
  i = rand() % n;
  gv_Accuse(laws[i], 1, target->netId, ch->netId,
            ch->bld2 != 0 ? ch->bld2->id : -1);
  if (twice) {
    i = rand() % n;
    gv_Accuse(laws[i], 1, target->netId, ch->netId,
              ch->bld2 != 0 ? ch->bld2->id : -1);
  }
  if (target->kind == 6 || target->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_I);
    he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
  }
  if (ch->kind == 6) {
    found = ai_FindUsableGoodIndex(use->obj->id, &index);
    use->handled = 1;
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, target->id);
    ai_UseObjPanel(news);
  }
done:
  return ret;
}
/* 0x5d2bc0, the use callback of the Domizil record 37 (0x62c82c, the text id 0x22d), the twin of
   ai_UseGoodFrameChar: the same target pick (flags 1, the gypsy filter, mode 0x400, the prompt 0x9c) and the
   laws in force (none: the news 0xfff, key 0x5fa, and 0); the target is accused twice of a law at random
   (gv_Accuse, the user as accuser, the user's home building), four times when the user holds the good 0x2c5.
   A player target (kind 6 / 7) gets the news 0xfff (key 0x5fb); a player user sees the text 0xfe8 (the good's
   rank + 1, the target) in the use-object panel and the use is marked handled. Returns 1. */

int ai_UseGoodFrameChar2(AICHAR *ch, G8USE *use) {
  int ret;
  int index;
  AMOUNTCFG cfg;
  int laws[0x1d];
  char text[0x100];
  char news[0x400];
  AICHAR *target;
  int i;
  G9DOMIZIL *found;
  int twice;
  int n;

  ret = 0;
  n = 0;
  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
    if (target == 0)
      goto done;
    ret = 1;
  } else {
    target = gm_FindChar(use->target);
    if (target == 0)
      goto done;
    ret = 1;
  }
  twice = ai_InventoryHas(ch, 0x2c5) != 0;
  for (i = 0; i < 0x1d; i++) {
    if (gv_Decisions[i].valueText == 2 && (char)gv_Decisions[i].rule != 0 &&
        gv_Decisions[i].cur != 0)
      laws[n++] = gv_Decisions[i].id;
  }
  if (n == 0) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_II);
    he_ShowNews(target->netId, -1, news, 0, 0x5fa, 0);
    return 0;
  }
  i = rand() % n;
  gv_Accuse(laws[i], 1, target->netId, ch->netId,
            ch->bld2 != 0 ? ch->bld2->id : -1);
  i = rand() % n;
  gv_Accuse(laws[i], 1, target->netId, ch->netId,
            ch->bld2 != 0 ? ch->bld2->id : -1);
  if (twice) {
    i = rand() % n;
    gv_Accuse(laws[i], 1, target->netId, ch->netId,
              ch->bld2 != 0 ? ch->bld2->id : -1);
    i = rand() % n;
    gv_Accuse(laws[i], 1, target->netId, ch->netId,
              ch->bld2 != 0 ? ch->bld2->id : -1);
  }
  if (target->kind == 6 || target->kind == 7) {
    txt_Format(news, TXT_OBJ_SUB_MB_OPFER_HEXERDOKUMENT_II);
    he_ShowNews(target->netId, -1, news, 0, 0x5fb, 0);
  }
  if (ch->kind == 6) {
    found = ai_FindUsableGoodIndex(use->obj->id, &index);
    use->handled = 1;
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, found->rank + 1, target->id);
    ai_UseObjPanel(news);
  }
done:
  return ret;
}
/* 0x5d2e80, the use callback of the Domizil good 0x2b2 (the heating, the +0x14 pointer of the table entry
   0x62c8f0): a kind 6 character picks the building on the map (0x5b2180 (1, cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB], 0, 0),
   cfg = 0x410 flags, the 0xa0400300 filter, mode 1, kind 4), every other kind takes the use's target
   (0x502020). Then the building's flags5aw bit 0x2000 (the heating, cleared at the round settlement) is set
   with 0x4c4a60 (id, 0x5a, 2, 0x2000, 0). Returns 1 (0 without a building). */

int ai_UseGoodHeatBuilding(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  int i;
  AIBLD *bld;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.mode = 0x410;
    cfg.kind = 4;
    cfg.classMask[0] = 0xa0400300;
    cfg.classMask[1] = 1;
    cfg.flags = 0;
    bld = ai_MapPick(1, &cfg, txt_Ptrs[TXT_M_VERSCHIEDENE_BETRIEB], 0, 0);
  } else {
    bld = gm_FindBuildingById(use->target);
  }
  if (bld == 0)
    return 0;
  cm_SendSetField(bld->id, 0x5a, 2, 0x2000, 0);
  return 1;
}
/* 0x5d2f20, the use callback of the Domizil record 49 (0x62c97c, the text id 0x2b7, the value 0x10e0):
   sends the message type 0xa4 (the event 0xa4, he.c 0x5753a0) to the character's netId, fromId -1, the
   current clock ai_Time_rec and the flag 1 (0x4c4b70); returns 1. */

int ai_UseEventGood(AICHAR *ch, G8USE *use) {
  AIMSG msg;

  msg.to = ch->netId;
  msg.type = 0xa4;
  msg.fromId = -1;
  msg.time = ai_Time_rec;
  msg.flags = 1;
  cm_SendLongMessage(&msg);
  return 1;
}
/* 0x5d2f90, the use callback of the Domizil good 0x298 (the twin of the heating good 0x2b2, the +0x14
   pointer of the table entry 0x62c864): a kind 6 character picks the building on the map (0x5b2180 (1,
   cfg, "", 0, 0), cfg = 0x410 flags, the 0xa0747980 filter, mode 1, kind 4), every other kind
   takes the use's target (0x502020). Then the building's flags5aw bit 0x1000 (0.1 more staff factor in
   gm_StaffFactor, cleared at the round settlement) is set with 0x4c4a60 (id, 0x5a, 2, 0x1000, 0). Returns
   1 (0 without a building). */

int ai_UseGoodStaffBonus(AICHAR *ch, G8USE *use) {
  AMOUNTCFG cfg;
  int i;
  AIBLD *bld;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    cfg.mode = 0x410;
    cfg.kind = 4;
    cfg.classMask[0] = 0xa0747980;
    cfg.classMask[1] = 1;
    cfg.flags = 0;
    bld = ai_MapPick(1, &cfg, "", 0, 0);
    if (bld == 0)
      return 0;
  } else {
    bld = gm_FindBuildingById(use->target);
    if (bld == 0)
      return 0;
  }
  cm_SendSetField(bld->id, 0x5a, 2, 0x1000, 0);
  return 1;
}
/* 0x5d3030, the use callback of the Domizil record 43 (0x62c8d4, the text id 0x29c): picks the target character,
   for a player (kind 6) with the special-amount menu (flags 1, the gypsy filter, mode 0x400, the prompt 0x9c),
   else the character use->target (gm_FindChar); none -> 0. Sends it the event message 0xa3 (the petty loss of
   he.c's he_AllocPettyLoss / he_RunPettyLoss: it loses money over the next rounds; now, flags 1). A player user
   sees, inside 0xfe8, the text whose id is the good's rank + 1 (formatted with the target) in the use-object
   panel. Marks the use handled and returns 1. */

int ai_UseGoodPettyLoss(AICHAR *ch, G8USE *use) {
  int index;
  AMOUNTCFG cfg;
  char text[0x100];
  char line[0x200];
  char news[0x400];
  AICHAR *target;
  G9DOMIZIL *found;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  {
    AIMSG msg;

    msg.type = 0xa3;
    msg.to = target->netId;
    msg.fromId = -1;
    msg.time = ai_Time_rec;
    msg.flags = 1;
    cm_SendLongMessage(&msg);
  }
  if (ch->kind == 6) {
    found = ai_FindUsableGoodIndex(use->obj->id, &index);
    txt_Format(line, found->rank + 1, target->id);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, line);
    ai_UseObjPanel(news);
  }
  use->handled = 1;
  return 1;
}
/* 0x5d31c0, the use callback of the Domizil good 0x297 (one of am.c's education goods 0x168 / 0x16c /
   0x297 / 0x2b7, the +0x14 pointer of the table entry 0x62c848): posts two skill-bonus messages 0x82
   (0x4c4b70, an AIMSG) to ch->netId, one raising skills 0 and 4 by 1/6, one lowering skills 3 and 2 by
   1/6, each lasting 24 hours. Returns 1. */

int ai_UseGoodSkillBonus(AICHAR *ch, G8USE *use) {
  union {
    AIMSG msg;
    struct {
      char pad58[0x58];
      unsigned char skill1; /* 0x58, the first skill number 0 .. 4 */
      unsigned char skill2; /* 0x59, the second skill number */
      char pad5a[2];
      float bonus1; /* 0x5c, the bonus added for skill1 */
      float bonus2; /* 0x60, the bonus added for skill2 */
      int hours;    /* 0x64, the hours the bonus lasts */
    } skill;
  } m;

  m.msg.type = 0x82;
  m.msg.to = ch->netId;
  m.msg.fromId = -1;
  m.msg.flags = 2;
  m.skill.skill1 = 0;
  m.skill.bonus1 = 1.0f / 6.0f;
  m.skill.skill2 = 4;
  m.skill.bonus2 = 1.0f / 6.0f;
  m.skill.hours = 0x18;
  cm_SendLongMessage(&m.msg);
  m.msg.type = 0x82;
  m.msg.to = ch->netId;
  m.msg.fromId = -1;
  m.msg.flags = 2;
  m.skill.skill1 = 3;
  m.skill.bonus1 = -1.0f / 6.0f;
  m.skill.skill2 = 2;
  m.skill.bonus2 = -1.0f / 6.0f;
  m.skill.hours = 0x18;
  cm_SendLongMessage(&m.msg);
  return 1;
}
#define LC_F1CC_DISTRUST                                                       \
  0x400000 /* AICHAR flags1cc: the distrust bit (poker.c AIPER_F1CC_DISTRUST: -0.2 trust) */
/* 0x5d3270, the use callback of the Domizil good 0x29a (record 41 at 0x62c89c of the table 0x62c420): picks the
   target character, for a player (kind 6) with the special-amount menu (flags 1, the gypsy filter, mode 0x400,
   the prompt 0x9c), else the character use->target (gm_FindChar); none -> 0. Sets the target's flags1cc bit
   0x400000 (the distrust bit poker.c's AIPER_F1CC_DISTRUST reads: -0.2 trust). A player user sees, inside 0xfe8,
   the text whose id is the good's rank + 1 (formatted with the target) in the use-object panel. Marks the use
   handled and returns 1. */

int ai_UseGoodDistrust(AICHAR *ch, G8USE *use) {
  int index;
  AMOUNTCFG cfg;
  char text[0x100];
  char line[0x200];
  char news[0x400];
  AICHAR *target;
  G9DOMIZIL *found;

  if (ch->kind == 6) {
    memset(&cfg, 0, sizeof(cfg));
    memset(cfg.ids, 0xff, sizeof(cfg.ids));
    txt_Format(text, TXT_M_VERSCHIEDENE_OPFER);
    cfg.flags = 1;
    cfg.mode = 0x400;
    cfg.kind = 6;
    cfg.classMask[0] = (unsigned int)gypsyFilter;
    cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
    target = ai_AmountMenu(&cfg, text, 0, 0);
  } else {
    target = gm_FindChar(use->target);
  }
  if (target == 0)
    return 0;
  cm_SendSetField(target->netId, 0x1cc, 4, LC_F1CC_DISTRUST, 0);
  if (ch->kind == 6) {
    found = ai_FindUsableGoodIndex(use->obj->id, &index);
    txt_Format(line, found->rank + 1, target->id);
    txt_Format(news, TXT_OBJ_SUB_FB_ERFOLG, line);
    ai_UseObjPanel(news);
  }
  use->handled = 1;
  return 1;
}
