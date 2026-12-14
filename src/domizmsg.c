/* domizmsg: the functions 0x005a9b50..0x005a9e90 of the original, split from lcmap
   unit 0x005a9b50..0x005a9e90, named by guess; boundaries in decl/text.dcl */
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
#include "lcmap.h"
#include "domizmsg.h"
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

/* dcp unit split: the definitions of lc the functions of lcmap use */
void ai_Top5Window(void);

/* dcp unit split: the definitions of lcmap the functions of domizmsg use */
extern char ai_NewsText[1024];

/* 0x5a9b50, the Domizil message of a finished research (108 B): for a kind 6 / 7 character the text 0x4074 with
   the researcher's name and family (+0x30 / +0x40) and the name of its study (0x4172 + kind) into ai_NewsText,
   then the quick-jump message 0x5ec to its netId with its building's id (+0x16c, +1), the object's id (+2) and
   the sound "_NACHRICHTEN_DOMIZIL_03"; he_RunTrainShare sends it when the research event 0x97 hands the result over */

void ai_DomizilMessageResearch(AICHAR *toRec, AICHAR *cRec, AIOBJ *obj,
                               int kind) {
  AICHAR *to;
  AICHAR *c;

  to = toRec;
  if (to->kind != 6 && to->kind != 7)
    return;
  c = cRec;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_ATTR_VERBESSERT, c->name,
             c->family, kind + 0x4172);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 0, 0x5ec, c->bld->id,
                         obj->objId, 0, "_NACHRICHTEN_DOMIZIL_03");
}
/* 0x5a9bc0, the Domizil message of a researched kind (110 B): as ai_DomizilMessageResearch with the text 0x4075
   and the kind text 0x9a8 + 2 * kind in place of the study name; he_LabIncident sends it when the research event
   0x98 sets the kind's place value */

void ai_DomizilMessageResearchKind(AICHAR *toRec, AICHAR *cRec, AIOBJ *obj,
                                   int kind) {
  AICHAR *to;
  AICHAR *c;

  to = toRec;
  if (to->kind != 6 && to->kind != 7)
    return;
  c = cRec;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_REZ_VERBESSERT, c->name,
             c->family, kind * 2 + 0x9a8);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 0, 0x5ec, c->bld->id,
                         obj->objId, 0, "_NACHRICHTEN_DOMIZIL_03");
}

/* 0x5a9c30, the Domizil message of the character c to `to` (108 B): for a kind 6 / 7 character the text 0x4077
   (c's name, its family, 0x9a8 + 2 * level) into ai_NewsText, then the quick-jump message 0x5ec to to->netId with
   the id of c's building, the object's id and the sound "_NACHRICHTEN_DOMIZIL_01" */

void ai_DomizilMessage(AICHAR *to, AICHAR *c, AIOBJ *obj, int level) {
  if (to->kind != 6 && to->kind != 7)
    return;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_ERFUNDEN, c->name,
             c->family, level * 2 + 0x9a8);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 0, 0x5ec, c->bld->id,
                         obj->objId, 0, "_NACHRICHTEN_DOMIZIL_01");
}
/* 0x5a9ca0, the Domizil news _NACHRICHTEN_DOMIZIL_04 of the building bld to the character to (98 B): for a
   kind 6 / 7 character, the text 0x407a with the first and family names of c and bld as its third argument
   (the original pushes the record pointer), then the quick-jump message 0x5ec with the building's id
   (he_LabIncident case 2 sends it after the building's level +0x5c fell) */

void ai_DomizilMessage04(AICHAR *to, AICHAR *c, AIBLD *bld) {
  if (to->kind != 6 && to->kind != 7)
    return;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_WUT_GEB_SCHADEN, c->first,
             c->family, bld);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 1, 0x5ec, bld->id, -1, 0,
                         "_NACHRICHTEN_DOMIZIL_04");
}
/* 0x5a9d00, the Domizil message of the age research (94 B): for a kind 6 / 7 character the text 0x407b with the
   character's name and family (+0x30 / +0x40) into ai_NewsText, then the quick-jump message 0x5ec to its netId
   with its building's id (+1) and the sound "_NACHRICHTEN_DOMIZIL_04"; he_LabIncident sends it for the pick that
   sets the character's life by age (he_SetLifeByAge) */

void ai_DomizilMessageAge(AICHAR *toRec, AICHAR *cRec, AIBLD *bldRec) {
  AICHAR *to;
  AICHAR *c;
  AIBLD *bld;

  to = toRec;
  if (to->kind != 6 && to->kind != 7)
    return;
  c = cRec;
  bld = bldRec;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_WUT_VERLETZUNG, c->name,
             c->family);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 1, 0x5ec, bld->id, -1, 0,
                         "_NACHRICHTEN_DOMIZIL_04");
}
/* 0x5a9d60, the Domizil message of a task (114 B): for a kind 6 / 7 character the text 0x407c with the
   character's name and family (+0x30 / +0x40), the building and the task kind text 0x9a8 + 2 * the object's
   type id into ai_NewsText, then the quick-jump message 0x5ec to its netId with the building's id (+1), the
   object's id (+2) and the sound "_NACHRICHTEN_DOMIZIL_04"; he_Unk56e070's pick 1 sets the task's +0x1c /
   +0x20 fields and sends it */

void ai_DomizilMessageTask(AICHAR *to, AICHAR *c, AIBLD *bld, AIOBJ *obj) {
  if (to->kind != 6 && to->kind != 7)
    return;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE, c->name,
             c->family, bld, obj->id * 2 + 0x9a8);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 1, 0x5ec, bld->id,
                         obj->objId, 0, "_NACHRICHTEN_DOMIZIL_04");
}
/* 0x5a9dd0, the Domizil message of a place's lowered value (98 B): for a kind 6 / 7 character the text 0x407f
   with the character's name and family (+0x30 / +0x40) and the place's goods name text 0x9a8 + 2 * id into
   ai_NewsText, then the quick-jump message 0x5ec to its netId with the building's id (+1) and the sound
   "_NACHRICHTEN_DOMIZIL_04"; he_LabIncident's pick 4 sends it after ahm_SendSetPlaceValue lowered the place's value */

void ai_DomizilMessagePlace(AICHAR *to, AICHAR *c, AIBLD *bld, int placeId) {
  if (to->kind != 6 && to->kind != 7)
    return;
  txt_Format(ai_NewsText, TXT_NEV_DOMIZIL_ALCHIMIST_WUT_REZEPT_VERLUST, c->name,
             c->family, placeId * 2 + 0x9a8);
  he_MessageBoxQuickjump(to->netId, -1, ai_NewsText, 1, 0x5ec, bld->id, -1, 0,
                         "_NACHRICHTEN_DOMIZIL_04");
}
/* 0x5a9e40, the Domizil message 12 (76 B): the text 0x4070 with the building and the text 0x4071 + level into
   ai_NewsText, then the quick-jump message 0x5ec to the character's netId (+4) with the building's id (+1) and
   the sound "_NACHRICHTEN_DOMIZIL_12"; no kind 6 / 7 test like the other Domizil messages (gv_EffectNotifyOwner
   sends it only for a kind 6 character, level 0 / 1 / 2 by the effect's mode and value) */

void ai_DomizilMessage12(AICHAR *chRec, AIBLD *bldRec, int level) {
  AICHAR *ch;
  AIBLD *bld;

  ch = chRec;
  bld = bldRec;
  txt_Format(ai_NewsText, TXT_MN_KANONE_FEEDBACK_OPFER, bld, level + 0x4071);
  he_MessageBoxQuickjump(ch->netId, -1, ai_NewsText, 1, 0x5ec, bld->id, -1, 0,
                         "_NACHRICHTEN_DOMIZIL_12");
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 37's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after ai_DomizilMessage12, the unit's last
   function) are ours, the minimum that has the fitted key (384, 27):
   54 stores through p, 27 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_domizmsg_1(int *p, int a) {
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
  p[47] = a;
  p[48] = a;
  p[49] = a;
  p[50] = a;
  p[51] = a;
  p[52] = a;
  p[53] = a;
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
}
#endif
