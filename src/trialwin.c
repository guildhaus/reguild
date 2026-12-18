/* trialwin.c -- Trial, accusation, interrogation, dismissal and university windows. */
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
#include "trialwin.h"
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
  int flags; /* 0xc, its flags5a when the row was built (a change rebuilds the list) */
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
      job; /* 0x04, its running transport order (event 0xf, AIJOB.transportCart the cart's objId) */
  int selected; /* 0x08, picked for the buttons (a click on the cart picture toggles it) */
  int pic;       /* 0x0c, the cart picture (0x4ae + the cart's kind) */
  int win;       /* 0x10, the child window its goods sit in */
  int slider;    /* 0x14, the fill bar (AIOBJ.fill) */
  int escortPic; /* 0x18, the escort picture 0x5e8 + AIOBJ.cart.escort, its caption the escort's fee */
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

/* unit split: the definitions of lc the functions of lcamt use */
void ai_Top5Window(void);
G8SLOT *ai_FindSettingSlots(int bldId);
void *ai_ProdSetting(AIBLD *bld);
void ai_SetSettingWeight(struct AIBLD *bld, int good, unsigned char weight);
void ai_RefreshProdSetting(AIBLD *b);
void ai_SetSettingFactor(struct AIBLD *bld, float factor);
void ai_ShowTributeClaimNews(struct AICHAR *collectorRec,
                             struct AICHAR *payerRec);
G9DOMIZIL *ai_FindUsableGoodIndex(int id, int *index);

/* unit split: the declarations of lcamt before the moved functions */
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
#define LC_TRIAL_PICK_FLAGS                                                    \
  0xc00 /* the ai_PickPartnerRandomWalk flags of the trial's assessors (bits not read) */

/* unit split: the definitions of lcamt the functions of trialwin use */
void ai_LeftAlignedText(char *text, int x, int y, int w, int font);
int ai_AmountRowStatus(LCAMOUNTROW *row);
int ai_AmountRow(int x, int y, int win, int font, LCAMOUNTROW *row, int titled);
struct AICHAR *ai_SpecialAmountListWindow(int kind, AMOUNTCFG *filter, char *caption, char *caption2, int (*pick)(AICHAR *, int));
struct AICHAR *ai_AmountMenu(AMOUNTCFG *cfg, char *caption, char *prompt, int (*pick)(AICHAR *, int));
extern AIAMOUNTTAB ai_AmountTabs[8];

/* 0x5cd8c0, opens a trial (the message 0x2c to the player, flags 2): me accuses target of n crimes. Only while a
   building of the class 0xf stands (gm_BuildQuery 1, 6); else nothing is sent. The judge is the holder of the office
   0xd, else one of the two judges at random; with byFaith the judge of me's faith. The holder of the office 0x11 sits
   in when neither side holds it (his seat only from three crimes on), and two assessors come from the random walk
   (ai_PickPartnerRandomWalk, the ids already seated left out): 0x40 when one is missing, else 0x10 */

int ai_OpenTrial(AICHAR *me, AICHAR *target, int n, int byFaith) {
  unsigned short seated[4];
  int picked;
  AIMSG msg;
  AIBLD *bld;
  unsigned int i;

  seated[0] = 0xffff;
  seated[1] = 0xffff;
  seated[2] = 0xffff;
  seated[3] = 0xffff;
  for (bld = gm_BuildQuery(1, 6); bld != 0; bld = gm_BuildNext())
    if (ai_BTypesPtr[bld->type].kind == gt_RATHAUS)
      break;
  if (bld == 0)
    return 0x10;
  msg.type = HE_PROZESS;
  msg.flags = 2;
  msg.to = me->netId;
  msg.fromId = ai_Chars[ai_PlayerId].netId;
  msg.arg[0] = me->netId;
  msg.arg[1] = target->netId;
  seated[0] = target->id;
  msg.arg[2] = -1;
  msg.arg[3] = -1;
  msg.arg[4] = -1;
  msg.arg[5] = -1;
  if (byFaith == 0) {
    for (i = 0; i < 768; i++) {
      if (ai_Chars[i].officeKind == 0xd) {
        msg.arg[2] = ai_Chars[i].netId;
        seated[1] = ai_Chars[i].id;
        break;
      }
    }
    if (msg.arg[2] == -1) {
      if (util_Random(2) != 0) {
        msg.arg[2] = ai_JudgeCatholic->netId;
        seated[1] = ai_JudgeCatholic->id;
      } else {
        msg.arg[2] = ai_JudgeProtestant->netId;
        seated[1] = ai_JudgeProtestant->id;
      }
    }
  } else {
    msg.arg[2] =
        me->faith == 0 ? ai_JudgeCatholic->netId : ai_JudgeProtestant->netId;
    seated[1] = me->faith == 0 ? ai_JudgeCatholic->id : ai_JudgeProtestant->id;
  }
  if (target->officeKind != 0x11 && me->officeKind != 0x11) {
    for (i = 0; i < 768; i++) {
      if (ai_Chars[i].officeKind == 0x11) {
        if (n > 2)
          msg.arg[5] = ai_Chars[i].netId;
        seated[2] = ai_Chars[i].id;
        break;
      }
    }
  }
  if (ai_PickPartnerRandomWalk(me, LC_TRIAL_PICK_FLAGS, 4, seated, 0.0f, 100.0f,
                               (unsigned short *)&picked) == 0)
    return 0x40;
  if (seated[2] == 0xffff)
    seated[2] = picked;
  else
    seated[3] = picked;
  msg.arg[3] = ai_Chars[(unsigned short)picked].netId;
  if (ai_PickPartnerRandomWalk(me, LC_TRIAL_PICK_FLAGS, 4, seated, 0.0f, 100.0f,
                               (unsigned short *)&picked) == 0)
    return 0x40;
  msg.arg[4] = ai_Chars[(unsigned short)picked].netId;
  cm_SendLongMessage(&msg);
  return 0x10;
}
/* 0x5cdb90, the accusation window "privillegien\Beweise_Details" (the accusation order's ask, ai_AccusationWindow /
   ai_FaithAccusationWindow, for me and a culprit of its list): as ai_EvidenceDetailsWindow the crimes of culprit
   that me holds (gv_HeldCrimesOf), sorted by law, each a row of its law's name and pictures, the caption 0x1742;
   when the order 0x16 reports the flag 2 for the culprit the text 0x174a, else the accuse button 0x1745, enabled
   only while one of the crimes is open (state 1) and culprit is not me. The button opens the trial (ai_OpenTrial)
   and closes the window; a right click closes it. Returns 0 */

int ai_AccuseWindow(AICHAR *me, AICHAR *culprit) {
  int n;
  int i;
  int k;
  int win;
  int list;
  int accuse;
  int open;
  AIDEC pos;
  int ids[0x20];
  ORDMSG arg;
  CRIME crimes[0x20];

  open = 0;
  accuse = -1;
  if (culprit->id == 0xffff)
    return 0;
  n = gv_HeldCrimesOf(culprit->netId, ids, me->id);
  if (n < 1)
    return 0x60;
  for (i = 0; i < n; i++) {
    crimes[i] = ai_Crimes[ids[i]];
    open |= crimes[i].state == 1;
  }
  if (me == culprit)
    open = 0;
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
  if (ord_DispatchOrder(0x16, culprit, &arg) & 2) {
    io_PrintText(TXT_MN_BEWEISE_SICHTEN_IMMUN);
  } else {
    accuse = d2_GetWinObj(win, 3,
                          io_PrintText(TXT_MN_BEWEISE_SICHTEN_DETAILS_AUSWAHL));
    if (open == 0)
      d2_SetObjEnabled(accuse, 0);
  }
  d2_ClickId = -1;
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1 && d2_PointerObj == accuse) {
      ai_OpenTrial(me, culprit, n, 0);
      sv_PopRequest = 3;
    }
  } while (sv_RunFrame(ai_AccuseWindow, 0x657c7) != 0);
  d2_CloseView(win);
  return 0;
}
/* 0x5cde90, the accusation order's ask (ord_AccusationOrder, kind 3): me accuses a character it holds evidence of.
   The AI (not kind 6 / 7) names him in m->target: the trial opens (ai_OpenTrial) unless me or he holds the office
   0xd, he is unknown or me holds none of his crimes (0x60). A player gets the evidence book "privillegien\
   Beweise_Sichten" (as ai_EvidenceBookWindow: one amount row per culprit, "%i (%i) %s", or the text 0x1741); a
   clicked row opens its accusation window (ai_AccuseWindow), whose result it returns (0x20 when none was opened);
   a right click closes it */

int ai_AccusationWindow(AICHAR *me, ORDMSG *m) {
  int n;
  int count;
  int i;
  int win;
  int list;
  int sel;
  int ret;
  AICHAR *ch;
  char text[0x40];
  int open[0x20];
  int ids[0x20];
  int total[0x20];
  LCAMOUNTROW rows[0x20];

  ret = 0x20;
  if (!AICHAR_IS_HUMAN(me->kind)) {
    if (me->officeKind == 0xd)
      return 0x60;
    ch = gm_FindChar(m->target);
    if (ch == 0 || ch->officeKind == 0xd)
      return 0x60;
    open[0] = gv_HeldCrimesOf(
        m->target, ids, me->id); /* the original keeps the count in open[0] */
    if (open[0] == 0)
      return 0x60;
    return ai_OpenTrial(me, ch, open[0], 0);
  }
  win = d2_OpenForm(0, 0, "privillegien\\Beweise_Sichten");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_BEWEISE_SICHTEN_TITEL);
  d2_SetForm(win, 2);
  list = d2_LastWindow;
  d2_SetForm(win, 3);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, list, 0x767);
  count = gv_RankCulpritsAll(ids, open, total, me->id);
  for (i = 0, n = 0; i < count; i++) {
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
        ret = ai_AccuseWindow(me, rows[sel].rec);
    }
  } while (sv_RunFrame(ai_AccusationWindow, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5ce1a0, the accusation by faith (ord_SpyTargetFlagOrder, the jobs 0x12 / 0x16): ai_AccusationWindow's twin
   whose trial is held by the judge of me's faith (ai_OpenTrial byFaith 1). The AI (not kind 6 / 7) names the
   culprit in m->target: the trial opens unless me or he holds the office 0xd, he is unknown or me holds none of
   his crimes (0x60). A player gets the evidence book "privillegien\Beweise_Sichten" (one amount row per culprit,
   "%i (%i) %s", or the text 0x1741); a clicked row opens its accusation window (ai_AccuseWindow), whose result it
   returns (0x20 when none was opened); a right click closes it. The frame pump names ai_AccusationWindow as its
   owner (the original's copy) */

int ai_FaithAccusationWindow(AICHAR *me, ORDMSG *m) {
  int n;
  int count;
  int i;
  int win;
  int list;
  int sel;
  int ret;
  AICHAR *ch;
  char text[0x40];
  int open[0x20];
  int ids[0x20];
  int total[0x20];
  LCAMOUNTROW rows[0x20];

  ret = 0x20;
  if (!AICHAR_IS_HUMAN(me->kind)) {
    if (me->officeKind == 0xd)
      return 0x60;
    ch = gm_FindChar(m->target);
    if (ch == 0 || ch->officeKind == 0xd)
      return 0x60;
    open[0] = gv_HeldCrimesOf(
        m->target, ids, me->id); /* the original keeps the count in open[0] */
    if (open[0] == 0)
      return 0x60;
    return ai_OpenTrial(me, ch, open[0], 1);
  }
  win = d2_OpenForm(0, 0, "privillegien\\Beweise_Sichten");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_MN_BEWEISE_SICHTEN_TITEL);
  d2_SetForm(win, 2);
  list = d2_LastWindow;
  d2_SetForm(win, 3);
  d2_CreateScrollButtons(-1, -1, d2_LastWindow, list, 0x767);
  count = gv_RankCulpritsAll(ids, open, total, me->id);
  for (i = 0, n = 0; i < count; i++) {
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
        ret = ai_AccuseWindow(me, rows[sel].rec);
    }
  } while (sv_RunFrame(ai_AccusationWindow, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5ce4b0, carries out the interrogation (ai_InterrogationWindow): me questions ch, whose office column holds up
   to 6 offices (amt_KindColumn, amt_GetColumnOffices). ch himself gains 100 relation to me and, a player, the news
   0x1e0a (me's id, "_NACHRICHTEN_NEU_05"); every other holder of the column loses 20 and, a player, gets the news
   0x1e0b (me, ch, me; "_NACHRICHTEN_NEU_06"). Then me's flag 0x80000 (AICHAR.flags1cc, interrogated: the window
   refuses a second one) is set */

void ai_Interrogate(AICHAR *me, AICHAR *ch) {
  AMTREC offices[6];
  char text[0x200];
  char news[0x200];
  AICHAR *holder;
  int col;
  int n;
  int i;

  col = amt_KindColumn(ch->officeKind);
  n = amt_GetColumnOffices(col, 6, offices);
  for (i = 0; i < n; i++) {
    if (offices[i].owner == -1)
      continue;
    if (ch->netId == offices[i].owner) {
      cm_SendRelations(me->netId, offices[i].owner, 100, 1);
      if (AICHAR_IS_HUMAN(ch->kind)) {
        txt_Format(text, TXT_PA_EINFLUSS_ERZEUGEN_EVENT_OPFER_1, me->id);
        he_ShowNews(ch->netId, -1, text, 0, 0x5fb, "_NACHRICHTEN_NEU_05");
      }
    } else {
      holder = gm_FindChar(offices[i].owner);
      if (holder == 0)
        continue;
      cm_SendRelations(me->netId, offices[i].owner, -20, 1);
      if (AICHAR_IS_HUMAN(holder->kind)) {
        txt_Format(news, TXT_PA_EINFLUSS_ERZEUGEN_EVENT_OPFER_2, me->id, ch->id,
                   me->id);
        he_ShowNews(holder->netId, -1, news, 0, 0x5fb, "_NACHRICHTEN_NEU_06");
      }
    }
  }
  cm_SendSetField(me->netId, AI_FIELD(AICHAR, flags1cc), 4, AI_CHF2_INTERROGATED, 0);
}

/* 0x5ce610, the interrogation order's ask (ord.c, the callers push (c, m)): the AI (not kind 6) interrogates the
   character m->target unless me already did (AICHAR.flags1cc 0x80000: 0x20), he is unknown or holds no office
   (0x60): ai_Interrogate, 0x10. A player who already did gets the message box txt_Ptrs[TXT_BEREITS_GEBRAUCHT] (0x81); else he picks
   the character from the amount menu (mode 0xc00, the gypsyFilter classes, kind 6, the title txt_Ptrs[TXT_PA_EINFLUSS_ERZEUGEN_INFOZEILE_1]; none:
   2) and confirms in the window "privillegien\verhoer" (the text 0x1e09 with the character's id, its two buttons):
   the first runs ai_Interrogate (0x91), the second or a right click closes it (2) */

int ai_InterrogationWindow(AICHAR *me, ORDMSG *m) {
  AMOUNTCFG cfg;
  AICHAR *ch;
  int win;
  int text;
  int yes;
  int no;
  int ret;

  if (me->kind != AICHAR_PLAYER) {
    if ((me->flags1cc & AI_CHF2_INTERROGATED) != 0)
      return 0x20;
    ch = gm_FindChar(m->target);
    if (ch == 0)
      return 0x60;
    if (ch->officeKind == 0)
      return 0x60;
    ai_Interrogate(me, ch);
    return 0x10;
  }
  ret = 2;
  memset(&cfg, 0, sizeof(cfg));
  if ((me->flags1cc & AI_CHF2_INTERROGATED) != 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_BEREITS_GEBRAUCHT], 0);
    return 0x81;
  }
  cfg.mode = 0xc00;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  cfg.kind = 6;
  ch =
      ai_AmountMenu(&cfg, txt_Ptrs[TXT_PA_EINFLUSS_ERZEUGEN_INFOZEILE_1], 0, 0);
  if (ch == 0)
    return 2;
  win = d2_OpenForm(0, 0, "privillegien\\verhoer");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  text = io_PrintText(TXT_PA_EINFLUSS_ERZEUGEN_MENUE, ch->id);
  yes = d2_GetWinObj(win, 1, text);
  no = d2_GetWinObj(win, 1, text + 1);
  d2_ClickId = -1;
  do {
    if (d2_ClickId != -1) {
      if (d2_PointerObj == yes) {
        ai_Interrogate(me, ch);
        ret = 0x91;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == no) {
        sv_PopRequest = 1;
      }
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_InterrogationWindow, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5ce7f0, the worker dismissal window "privillegien_arbeiter_ausweisen" (352 B): the character ch, kinds
   6 / 7 only; its office (the byte +0x166) through amt_GetFirstOffice (the list out[0]); the window
   "privillegien\arbeiter_ausweisen" with the text 0x1e24 ((ch->sex != 0 ? 0x27b : 0x253) + the office) and the
   button 0x1e25 / d2_GetWinObj; click 0 -> amt_SendOfficeMessage (out[0], 0, 0, the hour > 0xd ? 0xff : 3, 0xff)
   and 0x90; click 1 closes; the pump 0x5309a0 (0x657c7) and the exit 0x4758f0. The return is 0x22 when nothing
   was clicked, 0x20 for another kind, 0x40 when the office has no list. The second argument m is not read */

int ai_WorkerDismissalWindow(void *chp, ORDMSG *m) {
  AICHAR *ch;
  AMTREC out;
  int win;
  int text;
  int click1;
  int click2;
  int i;
  int ret;

  ch = chp;
  ret = 0x22;
  if (!AICHAR_IS_HUMAN(ch->kind))
    return 0x20;
  i = amt_GetFirstOffice(ch->officeKind, &out);
  if (i == 0)
    return 0x40;
  win = d2_OpenForm(0, 0, "privillegien\\arbeiter_ausweisen");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_PA_AMT_NIEDERLEGEN_MENUE,
               (ch->sex != 0 ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                   ch->officeKind);
  text = io_PrintText(TXT_PA_AMT_NIEDERLEGEN_MENUE + 1);
  click1 = d2_GetWinObj(win, 1, text);
  click2 = d2_GetWinObj(win, 1, text + 1);
  d2_ClickId = -1;
  for (;;) {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == click1) {
        amt_SendOfficeMessage(out.idx, 0, 0, (ai_Time_rec.hour > 0xd ? 0xff : 3),
                              0xff);
        ret = 0x90;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == click2) {
        sv_PopRequest = 1;
      }
    }
    if (sv_RunFrame(ai_WorkerDismissalWindow, 0x657c7) == 0) {
      d2_CloseView(win);
      return ret;
    }
  }
}
/* 0x5ce950, the dismissal order's ask (ord.c, the callers push (c, m)): me has an office holder dismissed for 8
   (gm_SendMoneyDelta), once (AICHAR.flags1cc 0x40000, set with cm_SendSetField). The dismissal is the office
   message of the holder's first office (amt_GetFirstOffice, amt_SendOfficeMessage(office, 0, 0, after 13 o'clock
   0xff else 3, 0xff)); a player holder gets the news 0x1e10 (me's id, 0x253 for a man, else 0x27b + the office).
   The AI (not kind 6) dismisses m->target: 0x20 when already done or me has less than 8, 0x60 when he is unknown
   or holds no office, 0x40 when the office has no record, else 0x10 ("_NACHRICHTEN_NEU_07"). A player who already
   did gets the message box txt_Ptrs[TXT_BEREITS_GEBRAUCHT] (0x81); else he picks the holder from the amount menu (mode 0xc00,
   the gypsyFilter classes, kind 6, the title txt_Ptrs[TXT_PA_AMTSRAUSWURF_INFOZEILE]; none: 2, no office record: 0x40) and confirms in
   the window "privillegien\verhoer" (the text 0x1e0f with the holder's id): the first button, when me can pay 8
   (sv_CheckMoney), dismisses him and waits for the flag's slot (0x91); the second or a right click closes it (2) */

int ai_DismissalHandler(AICHAR *me, ORDMSG *m) {
  AICHAR *ch;
  AMOUNTCFG cfg;
  AMTREC office;
  char text[0x200];
  int win;
  int t;
  int yes;
  int no;
  int slot;
  int ret;

  if (me->kind != AICHAR_PLAYER) {
    if ((me->flags1cc & AI_CHF2_DISMISSAL_USED) != 0)
      return 0x20;
    if (me->money < 8)
      return 0x20;
    ch = gm_FindChar(m->target);
    if (ch == 0)
      return 0x60;
    if (ch->officeKind == 0)
      return 0x60;
    if (amt_GetFirstOffice(ch->officeKind, &office) == 0)
      return 0x40;
    amt_SendOfficeMessage(office.idx, 0, 0, (ai_Time_rec.hour > 0xd ? 0xff : 3),
                          0xff);
    gm_SendMoneyDelta(me->netId, -8);
    cm_SendSetField(me->netId, AI_FIELD(AICHAR, flags1cc), 4, AI_CHF2_DISMISSAL_USED, 0);
    if (AICHAR_IS_HUMAN(ch->kind)) {
      txt_Format(text, TXT_PA_AMTSRAUSWURF_EVENT_OPFER, me->id,
                 ch->sex == 0 ? TXT_AEMTER_MAENNLICH
                              : ch->officeKind + TXT_AEMTER_WEIBLICH);
      he_ShowNews(ch->netId, -1, text, 0, 0x5fb, "_NACHRICHTEN_NEU_07");
    }
    return 0x10;
  }
  ret = 2;
  memset(&cfg, 0, sizeof(cfg));
  if ((me->flags1cc & AI_CHF2_DISMISSAL_USED) != 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_BEREITS_GEBRAUCHT], 0);
    return 0x81;
  }
  cfg.mode = 0xc00;
  cfg.kind = 6;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  ch = ai_AmountMenu(&cfg, txt_Ptrs[TXT_PA_AMTSRAUSWURF_INFOZEILE], 0, 0);
  if (ch == 0)
    return 2;
  if (amt_GetFirstOffice(ch->officeKind, &office) == 0)
    return 0x40;
  win = d2_OpenForm(0, 0, "privillegien\\verhoer");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  t = io_PrintText(TXT_PA_AMTSRAUSWURF_MENUE, ch->id);
  yes = d2_GetWinObj(win, 1, t);
  no = d2_GetWinObj(win, 1, t + 1);
  d2_ClickId = -1;
  do {
    if (d2_ClickId != -1) {
      if (d2_PointerObj == yes && sv_CheckMoney(me, 8) != 0) {
        amt_SendOfficeMessage(office.idx, 0, 0, (ai_Time_rec.hour > 0xd ? 0xff : 3),
                              0xff);
        gm_SendMoneyDelta(me->netId, -8);
        slot = cm_SendSetField(me->netId, AI_FIELD(AICHAR, flags1cc), 4, AI_CHF2_DISMISSAL_USED, 0);
        while (slot != -1 && cm_GetSlotState(slot) == CM_SLOT_PENDING)
          sv_PumpNet();
        sv_PopRequest = 1;
        ret = 0x91;
        if (AICHAR_IS_HUMAN(ch->kind)) {
          txt_Format(text, TXT_PA_AMTSRAUSWURF_EVENT_OPFER, me->id,
                     ch->sex == 0 ? TXT_AEMTER_MAENNLICH
                                  : ch->officeKind + TXT_AEMTER_WEIBLICH);
          he_ShowNews(ch->netId, -1, text, 0, 0x5fb, 0);
        }
      } else if (d2_PointerObj == no) {
        sv_PopRequest = 1;
      }
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_DismissalHandler, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5ced50, sends the AIMSG type 0x45 "the interrogation was refused" (144 B): to the interrogator ch
   (its netId at +4, as 'to' and arg[0]), about the interrogated target (its netId as arg[1]) and the
   interrogation window variant 1 / 2 (arg[2]); the clock, flags 2; cm_SendLongMessage (0x4c4b70) returns
   its handle. */

int ai_SendInterrogationRefusal(AICHAR *ch, AICHAR *target, int variant) {
  AIMSG msg;

  memset(&msg, 0, sizeof msg);
  msg.type = HE_ERPRESSUNG;
  msg.to = ch->netId;
  msg.fromId = -1;
  msg.time = ai_Time_rec;
  msg.flags = 2;
  msg.arg[0] = ch->netId;
  msg.arg[1] = target->netId;
  msg.arg[2] = variant;
  return cm_SendLongMessage(&msg);
}
/* 0x5cede0, the interrogation order's ask, variant 1 (ord_InterrogationOrder2, the callers push (c, m)): me has an
   office holder questioned for 4, once (AICHAR.flags1c8 0x100): the message 0x45 of variant 1
   (ai_SendInterrogationRefusal). The AI (not kind 6) questions m->target: 0x20 when already done or me has less
   than 4, 0x60 when he is unknown or holds no office, else 0x10. A player who already did gets the message box
   txt_Ptrs[TXT_BEREITS_GEBRAUCHT] (0x81); else he picks the holder from the office list ai_SpecialAmountListWindow (kind 4, mode
   0xc00, the gypsyFilter classes, kind 6, the caption txt_Ptrs[TXT_PA_STADTRAT_EINFLUSS_INFOZEILE]; none: 2) and confirms in the window
   "privillegien\verhoer" (the text 0x1e17 with the holder's id and the price 4): the first button, when me can
   pay 4 (sv_CheckMoney), sends the message and waits for its slot (0x91); the second or a right click closes it
   (2) */

int ai_InterrogationWindow1(AICHAR *me, ORDMSG *m) {
  AICHAR *ch;
  AMOUNTCFG cfg;
  int win;
  int t;
  int yes;
  int no;
  int slot;
  int ret;

  if (me->kind != AICHAR_PLAYER) {
    if ((me->flags1c8 & AI_CHF_BLACKMAILER) != 0)
      return 0x20;
    if (me->money < 4)
      return 0x20;
    ch = gm_FindChar(m->target);
    if (ch == 0)
      return 0x60;
    if (ch->officeKind == 0)
      return 0x60;
    ai_SendInterrogationRefusal(me, ch, 1);
    return 0x10;
  }
  ret = 2;
  memset(&cfg, 0, sizeof(cfg));
  if ((me->flags1c8 & AI_CHF_BLACKMAILER) != 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_BEREITS_GEBRAUCHT], 0);
    return 0x81;
  }
  cfg.mode = 0xc00;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  cfg.kind = 6;
  ch = ai_SpecialAmountListWindow(
      4, &cfg, txt_Ptrs[TXT_PA_STADTRAT_EINFLUSS_INFOZEILE], "", 0);
  if (ch == 0)
    return 2;
  win = d2_OpenForm(0, 0, "privillegien\\verhoer");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  t = io_PrintText(TXT_PA_STADTRAT_EINFLUSS_MENUE, ch->id, 4);
  yes = d2_GetWinObj(win, 1, t);
  no = d2_GetWinObj(win, 1, t + 1);
  d2_ClickId = -1;
  do {
    if (d2_ClickId != -1) {
      if (d2_PointerObj == yes && sv_CheckMoney(me, 4) != 0) {
        slot = ai_SendInterrogationRefusal(me, ch, 1);
        while (slot != -1 && cm_GetSlotState(slot) == CM_SLOT_PENDING)
          sv_PumpNet();
        sv_PopRequest = 1;
        ret = 0x91;
      } else if (d2_PointerObj == no) {
        sv_PopRequest = 1;
      }
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_InterrogationWindow1, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5cf020, the interrogation order's ask, variant 2 (ord_InterrogationOrder3, the callers push (c, m)): the twin
   of ai_InterrogationWindow1 with the message 0x45 of variant 2, the office list of kind 5, the caption
   txt_Ptrs[TXT_PA_KIRCHE_EINFLUSS_INFOZEILE] and the text 0x1e1e (the holder's id, the price 4) */

int ai_InterrogationWindow2(AICHAR *me, ORDMSG *m) {
  AICHAR *ch;
  AMOUNTCFG cfg;
  int win;
  int t;
  int yes;
  int no;
  int slot;
  int ret;

  if (me->kind != AICHAR_PLAYER) {
    if ((me->flags1c8 & AI_CHF_BLACKMAILER) != 0)
      return 0x20;
    if (me->money < 4)
      return 0x20;
    ch = gm_FindChar(m->target);
    if (ch == 0)
      return 0x60;
    if (ch->officeKind == 0)
      return 0x60;
    ai_SendInterrogationRefusal(me, ch, 2);
    return 0x10;
  }
  ret = 2;
  memset(&cfg, 0, sizeof(cfg));
  if ((me->flags1c8 & AI_CHF_BLACKMAILER) != 0) {
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_BEREITS_GEBRAUCHT], 0);
    return 0x81;
  }
  cfg.mode = 0xc00;
  cfg.classMask[0] = (unsigned int)gypsyFilter;
  cfg.classMask[1] = (unsigned int)(gypsyFilter >> 32);
  cfg.kind = 6;
  ch = ai_SpecialAmountListWindow(
      5, &cfg, txt_Ptrs[TXT_PA_KIRCHE_EINFLUSS_INFOZEILE], "", 0);
  if (ch == 0)
    return 2;
  win = d2_OpenForm(0, 0, "privillegien\\verhoer");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  t = io_PrintText(TXT_PA_KIRCHE_EINFLUSS_MENUE, ch->id, 4);
  yes = d2_GetWinObj(win, 1, t);
  no = d2_GetWinObj(win, 1, t + 1);
  d2_ClickId = -1;
  do {
    if (d2_ClickId != -1) {
      if (d2_PointerObj == yes && sv_CheckMoney(me, 4) != 0) {
        slot = ai_SendInterrogationRefusal(me, ch, 2);
        while (slot != -1 && cm_GetSlotState(slot) == CM_SLOT_PENDING)
          sv_PumpNet();
        sv_PopRequest = 1;
        ret = 0x91;
      } else if (d2_PointerObj == no) {
        sv_PopRequest = 1;
      }
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_InterrogationWindow2, 0x657c7) != 0);
  d2_CloseView(win);
  return ret;
}
/* 0x5cf260, the profession chooser "privillegien\CHOOSEPROFESSION2" (ai_CharInfoPanel): parent apprentices child.
   The fee is 1.5 % of the parent's worth (gm_GetWorth); the caption 0x1a9a names the child (0x1aa0 / 0x1aa1 by
   sex, the id) and the fee. The fifteen profession pictures 0x5a2 .. 0x5b0 stand in a 5 x 3 grid over the form
   (columns of (width - 0x40) / 5, rows of (height - 0x84) / 3, centred by the picture 0x5a2's width), each
   interactive with the style 3 and the caption txt_Ptrs[TXT_BERUFE_KLASSENNAME + 1 + i] in the font 0x56. A left click on a picture
   sends the apprenticeship message 0x5e to the child (flags 0x12; the parent, the building class gm_TitleNumber
   (profession, 1), the fee) and closes the window; a right click closes it. Returns 1 once the left button was
   clicked, else 0 */

int ai_ChooseProfessionWindow(AICHAR *parent, AICHAR *child) {
  AIMSG msg;
  int fee;
  int win;
  int colW;
  int rowH;
  int dx;
  int i;
  int pic;
  int ret;

  fee = (int)((float)gm_GetWorth(parent->id) * 0.015f);
  win = d2_OpenForm(0, 0, "privillegien\\CHOOSEPROFESSION2");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  colW = (d2_WinsTbl[d2_LastWindow].w - 0x40) / 5;
  rowH = (d2_WinsTbl[d2_LastWindow].h - 0x84) / 3;
  dx = (colW - d2_Pics[0x5a2].w) / 2;
  io_PrintText(TXT_CHILDREN_TRAINING_START,
               (child->sex != 0) + TXT_CHILDREN_REPLACE, child->id, fee);
  for (i = 1; i <= 15; i++) {
    pic =
        d2_WinOpenPic((i - 1) % 5 * colW + dx + 0x20,
                      (i - 1) / 5 * rowH + dx + 0x64, i + 0x5a1, d2_LastWindow);
    d2_Objs_ptr[pic].interactive = 1;
    d2_Objs_ptr[pic].style = 3;
    strcpy(d2_Objs_ptr[pic].u.caption, txt_Ptrs[TXT_BERUFE_KLASSENNAME + i]);
    d2_Objs_ptr[pic].u.capfont = 0x56;
  }
  ret = 0;
  while (sv_RunFrame(ai_ChooseProfessionWindow, sv_FrameMask) != 0) {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (dm_L.lclick != 0) {
      ret = 1;
      for (i = 0; i <= 15; i++) {
        if (d2_ClickId == i + 0x5a2) {
          msg.flags = 0x12;
          msg.to = child->netId;
          msg.type = HE_BERUFSAUSBILDUNG;
          msg.fromId = -1;
          msg.apprenticeship.parent = parent->netId;
          msg.apprenticeship.bldClass = gm_TitleNumber(i + 1, 1);
          msg.apprenticeship.price = fee;
          cm_SendLongMessage(&msg);
          sv_PopRequest = 1;
          break;
        }
      }
    }
  }
  d2_CloseView(win);
  return ret;
}
/* 0x5cf4f0, the university window "special\uni" (ai_CharInfoPanel): the player sends child to study. The three
   offers come from ai_RollStudyOffers for the player's character (per offer: the fee, the subject, the level);
   the caption 0x1a9d names the child (0x1aa0 / 0x1aa1 by sex, the id, 5); each offer is a row (y = i * 0x5a + 10)
   of the picture 0x4c6 (interactive, style 3), the town of the player slot i + 1, the texts 0x16b7 + subject and
   0x16b7 + level and the fee ("%T"); the third form holds the close button 0x1ba8. A click on a row sends the
   study message 0x5f to the child (flags 0x12; the player's character, the fee, the subject, the level), sets
   the child's powerFlags 0x10000 and closes the window (1); the close button or a right click closes it (0).
   parent (the caller passes the player's character) is not read */

int ai_UniversityWindow(AICHAR *parent, AICHAR *child) {
  int win;
  int ctrl[4];
  AISTUDYOFFER offers[3];
  AIMSG msg;
  char text[0x100];
  int i;
  int ret;

  ai_RollStudyOffers(&ai_Chars[ai_PlayerId], offers);
  win = d2_OpenForm(0, 0, "special\\uni");
  d2_CentreViewWindows(win);
  d2_SetForm(win, 1);
  io_PrintText(TXT_CHILDREN_STUDY_START,
               (child->sex != 0) + TXT_CHILDREN_REPLACE, child->id, 5);
  d2_SetForm(win, 2);
  for (i = 0; i < 3; i++) {
    ctrl[i] = d2_WinOpenPic(0x14, i * 0x5a + 10, 0x4c6, d2_LastWindow);
    d2_Objs_ptr[ctrl[i]].interactive = 1;
    d2_Objs_ptr[ctrl[i]].style = 3;
    txt_Format(text, (intptr_t)"%s", ai_PlayerSlotsArr[i + 1].name);
    d2_CreateWinText(0xbe, i * 0x5a + 10, text, d2_LastWindow);
    txt_Format(text, (intptr_t)"%s", offers[i].subject + TXT_TALENTE);
    d2_CreateWinText(0xbe, i * 0x5a + 0x1e, text, d2_LastWindow);
    txt_Format(text, (intptr_t)"%s", offers[i].level + TXT_TALENTE);
    d2_CreateWinText(0xbe, i * 0x5a + 0x32, text, d2_LastWindow);
    txt_Format(text, (intptr_t)"%T", offers[i].price);
    d2_CreateWinText(0xbe, i * 0x5a + 0x46, text, d2_LastWindow);
  }
  d2_SetForm(win, 3);
  ctrl[3] = d2_GetWinObj(win, 3, io_PrintText(TXT_NEV_HEXEREI));
  d2_SetPointerSprite(0, 0);
  d2_ClickId = -1;
  ret = 0;
  while (sv_RunFrame(ai_UniversityWindow, sv_FrameMask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == ctrl[3]) {
        sv_PopRequest = 1;
      } else {
        for (i = 0; i < 3; i++) {
          if (d2_PointerObj == ctrl[i]) {
            msg.flags = 0x12;
            msg.type = HE_UNI;
            msg.to = child->netId;
            msg.fromId = -1;
            msg.study.ch = ai_Chars[ai_PlayerId].netId;
            msg.study.subject = offers[i].subject;
            msg.study.level = offers[i].level;
            msg.study.child = offers[i].price;
            cm_SendLongMessage(&msg);
            cm_SendSetField(child->netId, AI_FIELD(AICHAR, flags1c8), 4, AI_CHF_STUDY_OFFERED, 0);
            ret = 1;
            sv_PopRequest = 1;
            break;
          }
        }
      }
    }
  }
  d2_CloseView(win);
  return ret;
}
