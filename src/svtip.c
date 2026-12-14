/* svtip -- the right-button tooltips (ai_HandleItemDrag 0x587e00 ..), the character info window, the function-key
   bookmarks, the screenshot and the slot / speed keys (0x587e00 .. 0x589f10), split from svgrave; the name is ours.
   Start: this object's plain .data block ai_DragWindow / ai_DragObj / ai_DragViewWin 0x62a8cc (all -1) follows
   svgrave's last string ("locations\friedhof\gespraeche.esc" 0x62a8a8, ai_GraveyardChatter); its first reader is
   ai_HandleItemDrag. Its .bss ai_DragPicked 0x6f266c .. 0x6f267c, its common group ai_Bookmarks 0x6f5ec0.
   unit 0x00587e00..0x00589f10; boundaries in decl/text.dcl */
struct AHMSTEP;
struct D3SKY;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sv_t.h"
#include "svgrave.h"
#include "svtip.h"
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

extern const float gm_MoodRanges[476];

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
extern TUTSTATE *const ai_Tutorial;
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
extern int ai_ShotDirty;
extern SHOTRESULT ai_ShotTable[3];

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

/* dcp unit split: the declarations of sv_t before the moved functions */
void ai_TutorialStop();
struct AICHAR;
struct G9REC;
struct VFSFILE;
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
struct GVEFFECT *gv_FindEffect(int id);
struct D3OBJECT;
void ai_CannonAxes(CANNONSCENE *sc);
void ai_CannonAim(CANNONSCENE *sc, float dt);
void ai_CannonShotResults(CANNONSCENE *sc);
void ai_CannonSwitchAnim(struct AIBLD *rec, CANNONSCENE *sc, GVEFFECT *run,
                         int sel, int mask);
int ai_CannonFireCheck(CANNONSCENE *sc);
void ai_CannonExplosion(CANNONSCENE *sc, struct AIBLD *rec);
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
float ai_CannonPitchRatio(CANNONSCENE *sc);
void ai_ShotTableReset();
struct SBBANK;
int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out);

/* dcp unit split: the definitions of sv_t the functions of svgrave use */
void ai_AlchemistResearchWindow(struct AIBLD *obj);
void ai_AlchemistWindow(struct AIBLD *obj);
void ai_ShotTableReset(void);
extern const int ai_GravePics[4];
extern const int ai_GravePicsAlt[4];
extern const int ai_GraveGoods[4];

/* dcp unit split: the declarations of svgrave before the moved functions */
typedef struct GVROW {
  int btn;        /* 0x00, its button object, -1: an unused row */
  GVENTRY *entry; /* 0x04, the grave entry, 0: unused */
  int size;       /* 0x08, the entry's size (list), 0xff: unused */
  unsigned char
      index; /* 0x0c, the entry's index in its list (gv_EntryIndex), 0xff: unused */
} GVROW;
typedef struct GVITEM {
  int btn;        /* 0x00, its picture object, -1: none */
  GVGRAVE *grave; /* 0x04, the dead person, 0: an unused item */
  int id;         /* 0x08, the grave's id, -1: unused */
} GVITEM;
typedef struct
    GVWIN { /* 0x1a0 bytes, the graveyard contact window's list (ai_GraveWindow's w[0x68]) */
  int head
      [0xc]; /* 0x00, its windows: 0 the window, 2 the list's window, 3 the detail list's window,
                5 / 6 their fonts, 8 .. 11 the size buttons (ai_GraveSizeButtons) */
  int size;  /* 0x30 (w[0xc]), the selected grave size */
  GVROW rows[0x10]; /* 0x34 (w[0xd]), the grave list's rows (ai_GraveList) */
  int sel;          /* 0x134 (w[0x4d]), the selected row */
  int slider;       /* 0x138 (w[0x4e]), the detail's slider */
  GVITEM items
      [8];  /* 0x13c (w[0x4f]), the detail's dead persons (ai_GraveDetail) */
  int item; /* 0x19c (w[0x67]), the item last clicked */
} GVWIN;
typedef struct GVDETAILWIN {
  int win;             /* 0x00, the form */
  int sections[6];     /* 0x04, the d2_LastWindow of its sections */
  GVENTRY *entry;      /* 0x1c, the grave entry shown */
  int size;            /* 0x20, its size (list) */
  unsigned char index; /* 0x24, its index in that list (gv_EntryIndex) */
  char pad25[3];
  GVITEM items[8]; /* 0x28, the dead persons of the grave */
  int selected;    /* 0x88, the item clicked (ai_SeancePick) */
} GVDETAILWIN;
void ai_GraveDeadName(GVGRAVE *e, char *out);
typedef struct GVPICK {
  GVENTRY *entry;      /* 0x00, the selected grave entry */
  int size;            /* 0x04, its size (list) */
  unsigned char index; /* 0x08, its index in that list (gv_EntryIndex) */
  GVGRAVE *
      grave; /* 0x0c, the dead person picked in it, 0: the grave itself (the slider) */
  int id; /* 0x10, that dead person's id, -1: none */
} GVPICK;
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

int ai_DragWindow =
    -1; /* 0x62a8cc, the tooltip view the right-button tooltip handler 0x587e00 opens (-1 = none; sv.c reads it): the first of the .data block before ai_DragObj */
int ai_DragObj =
    -1; /* 0x62a8d0, the right-held d2 object (d2_RightHeldObjectVal) whose tooltip ai_DragWindow shows, -1 = none */
int ai_DragViewWin =
    -1; /* 0x62a8d4, the first window of the tooltip view ai_DragWindow (d2_Views_jzo5[].wins[0]), -1 = none */
struct D3OBJECT *ai_DragPicked =
    0; /* 0x6f266c, the picked object (ai_PickedObject) the tooltip was last opened for, 0 = none */
int ai_DragCutscene =
    0; /* 0x6f2670, 1 while the tooltip view holds d2_CutsceneActive set */
int ai_ScreenshotCount =
    0; /* 0x6f2674, the number of the next screenshot (gamedata/screenshots/gilde%04i.bmp, ai_SaveScreenshot) */
int svg_UnreadBss =
    0; /* 0x6f2678, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
AIBOOKMARK ai_Bookmarks
    [11]; /* 0x6f5ec0, the function-key building bookmarks (ai_BookmarksInit sets the keys F1 .. F11) */

/* 0x587e00, the right-button tooltip handler: while the right button holds a d2 object (d2_RightHeldObjectVal) it shows
   the tooltip view ai_DragWindow for it. Releasing the button (or a picked object losing the right button) closes
   the view and puts the pointer back in place. A newly picked world object (ai_PickedObject, with the right
   button held) shows the hovered item (sv_HoverItem) or, without one, the object's help tooltip. A new held
   object is classified by its user record (D2OBJ.user): a character (ai_Chars), a building (ai_lpBuildings: its type),
   a building type (ai_BTypesPtr), an object (ai_Objects: its goods item) or a goods item (ai_Goods); without a user
   record the object id itself, 0xdf .. 0x426 a goods item, 0x427 .. 0x47e a building type. The old view is
   closed and the tooltip of the kind opened (items of the types 0x20 / 0x17 / 0x25 / 0x27 the item tooltip,
   others the upgrade tooltip); while a view is up it is raised and d2_CutsceneActive is kept set */
void ai_HandleItemDrag(void) {
  int bkind;
  int item;
  D3OBJECT *sel;
  AICHAR *ch;
  void *user;
  AIGOOD *g;

  item = 0;
  bkind = 0;
  ch = 0;
  sel = 0;
  if ((d2_RightHeldObjectVal == -1 && ai_DragObj != -1) ||
      (ai_DragPicked != 0 && dm_L.rhold == 0 && ai_DragWindow != -1)) {
    d2_CloseView(ai_DragWindow);
    ai_DragPicked = 0;
    ai_DragWindow = -1;
    ai_DragViewWin = -1;
    ai_DragObj = -1;
    /* clang-format off */
    sel = 0;  /* @original: a dead reset, stored to sel's frame slot (still 0 here) */
    /* clang-format on */
    di_Absolute = 1;
    di_SetMousePos(d2_iMouseX, gfx_MouseY_val);
  }
  if (ai_PickedObject != 0 && ai_DragPicked != ai_PickedObject &&
      dm_L.rhold != 0) {
    item =
        sv_HoverItem != 0
            ? sv_HoverItem->id
            : 0; /* reasoned: the hovered object record, its goods item first */
    if (item == 0)
      sel = ai_PickedObject;
    ai_DragPicked = ai_PickedObject;
    ai_DragObj = -1;
  }
  if (d2_RightHeldObjectVal != -1 && d2_RightHeldObjectVal != ai_DragObj) {
    user = d2_Objs_ptr[d2_PointerObj].user;
    if (user != 0) {
      if ((char *)user >= (char *)&ai_Chars[0] &&
          (char *)user <
              (char *)&ai_Chars[768]) { /* ai_Chars[768]: one past the table */
        ch = user;
        if (ch->id == 0xffff)
          ch = 0;
      } else if ((char *)user >= (char *)ai_lpBuildings &&
                 (char *)user <
                     (char *)&ai_lpBuildings
                         [0x100]) { /* ai_lpBuildings[0x100]: one past the table */
        bkind = ((AIBLD *)user)->type;
        if (bkind >= 0x58)
          bkind = 0;
      } else if ((char *)user >= (char *)ai_BTypesPtr &&
                 (char *)user <
                     (char *)&ai_BTypesPtr
                         [0x58]) { /* ai_BTypesPtr[0x58]: one past the table */
        bkind = (AIBTYPE *)user - ai_BTypesPtr;
      } else if (
          (char *)user >= (char *)ai_Objects &&
          (char *)user <
              (char *)&ai_Objects
                  [0x5008]) { /* ai_Objects[0x5008]: one past the table */
        item = ((AIOBJ *)user)->id;
        if (item >= 0x2dc)
          item = 0;
      } else if ((char *)user >= (char *)ai_Goods &&
                 (char *)user <
                     (char *)&ai_Goods
                         [0x2dc]) { /* ai_Goods[0x2dc]: one past the table */
        item = (AIGOOD *)user - ai_Goods;
      }
    } else {
      if (d2_RightHeldObjectVal >= 0xdf && d2_RightHeldObjectVal < 0x427)
        item = d2_RightHeldObjectVal - 0xdf;
      else if (d2_RightHeldObjectVal >= 0x427 && d2_RightHeldObjectVal < 0x47f)
        bkind = d2_RightHeldObjectVal - 0x427;
    }
    ai_DragPicked = 0;
  }
  if (item != 0 || bkind != 0 || sel != 0 || ch != 0) {
    if (ai_DragWindow != -1) {
      d2_CloseView(ai_DragWindow);
      ai_DragWindow = -1;
      ai_DragViewWin = -1;
    }
    if (item != 0) {
      g = &ai_Goods[item];
      if (g->type == 0x20 || g->type == 0x17 || g->type == 0x25 ||
          g->type == 0x27)
        ai_DragWindow = ai_OpenItemTooltip(item);
      else
        ai_DragWindow = ai_OpenUpgradeTooltip(item);
    } else if (bkind != 0) {
      ai_DragWindow = ai_OpenBuildingTooltip(bkind);
    } else if (sel != 0) {
      ai_DragWindow = ai_OpenHelpTooltip(sel->name);
    } else if (ch != 0) {
      ai_DragWindow = ai_OpenCharTooltip(ch);
    }
    if (ai_DragWindow != -1) {
      ai_DragObj = d2_RightHeldObjectVal;
      ai_DragViewWin = d2_Views_jzo5[ai_DragWindow].wins[0];
      if (dm_L.rhold != 0)
        di_Absolute = 0;
    } else {
      ai_DragObj = -1;
      ai_DragPicked = 0;
      goto tail;
    }
  }
  if (ai_DragWindow != -1) {
    d2_CutsceneActive = 1;
    ai_DragCutscene = 1;
    d2_RaiseViewWindows(ai_DragWindow);
    return;
  }
tail:
  if (ai_DragCutscene != 0) {
    d2_CutsceneActive = 0;
    ai_DragCutscene = 0;
  }
}

char *strupr(char *);

/* 0x588160, opens the tooltip view of the building type idx (ai_BTypesPtr): the form "ToolTip\ToolTip_Gebaeude",
   centred; section 1 the type's name (text idx * 0xe + 0x48e), for a kind other than 0xa through the text 0x27
   with the type's level as a roman numeral; section 2 the type's picture (object id idx + 0x427) and the text
   idx * 0xe + 0x48f; for a kind other than 0xa section 3 the level (text 0x2a), the cost for the player's
   character (gm_BuildingKindCost, text 0x28) and the value +0x243 (text 0x29); returns the view */
int ai_OpenBuildingTooltip(int idx) {
  char roman[7][4] = {"", "I", "II", "III", "IV", "V", "VI"};
  AIBTYPE *bt;
  int view;

  bt = ai_BTypesPtr + idx;
  view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Gebaeude");
  d2_CentreViewWindows(view);
  d2_SetForm(0, 1);
  if (bt->kind != 0xa)
    io_PrintText(TXT_TOOLTIP_GEBAEUDE_UEBERSCHRIFT,
                 idx * 0xe + TXT_GEB_KEIN_GEBAEUDE_NAME, roman[bt->cap247]);
  else
    io_PrintText(idx * 0xe + TXT_GEB_KEIN_GEBAEUDE_NAME);
  d2_SetForm(0, 2);
  d2_WinOpenPic(0, 0, idx + 0x427, d2_LastWindow);
  io_PrintText(idx * 0xe + TXT_GEB_KEIN_GEBAEUDE_HILFE);
  if (bt->kind != 0xa) {
    d2_SetForm(0, 3);
    io_PrintText(TXT_TOOLTIP_GEBAEUDE_LEVEL, roman[bt->cap247]);
    io_PrintText(TXT_TOOLTIP_GEBAEUDE_KOSTENUNDBAUZEIT,
                 gm_BuildingKindCost(&ai_Chars[ai_PlayerId], idx));
    io_PrintText(TXT_TOOLTIP_GEBAEUDE_KOSTENUNDBAUZEIT + 1, bt->v243);
  }
  return view;
}

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_OpenBuildingTooltip and ai_OpenItemTooltip) are ours, the
   minimum that has the fitted key (160, 3): 37 stores through p, 3 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_svtip_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
}
#endif
/* 0x588310, opens the item tooltip view of the goods item idx: the form "ToolTip\ToolTip_Objekte_Waffen" when
   the item has a weapon record (ai_FindWeaponRecord) with a nonzero id, else "ToolTip\ToolTip_Objekte_Handelsgut",
   centred and kept left of the screen's right edge; section 2 the item's picture (object id idx + 0xdf) and
   its description (text idx * 2 + 0x9a9), section 1 its name (idx * 2 + 0x9a8), section 3 the byte +0x40
   (text 0x21) or the player's price (text 0x1f); section 4 of the view the base price (text 0x20) or, in a
   building (ai_PlayerBuilding, ai_FallbackBuilding, sv_PickedObject), the price over the building's staff
   factor (gm_StaffFactor of its workers other than the master, plus the master's skill byte / 1008, text 0x22);
   then the list: the goods it is made of with their amounts (section 4, text 0x25), the guild-house buildings
   that make it (gm_BuildingItemGroups, section 3, text 0x26), for the item types 0x17 / 0x25 the buildings that use the
   item idx and the extra slot 0x444 (text 0x624); "$C" when the list stayed empty; returns the view */
int ai_OpenItemTooltip(int idx) {
  int n;
  int slot;
  int view;
  AIGOOD *item;
  float factor;
  AIWEAPON *w;
  AIBLD *bld;
  AICHAR *c;
  AICHAR *master;
  D2WIN *win;
  int i;
  int k;
  int id;
  int amount;
  int list[32];

  w = ai_FindWeaponRecord(idx);
  item = ai_Goods + idx;
  if (w != 0 && w->id != 0)
    view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Objekte_Waffen");
  else
    view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Objekte_Handelsgut");
  d2_CentreViewWindows(view);
  win = &d2_WinsTbl[d2_Views_jzo5[view].wins[0]];
  if (win->x + win->w > d2_ScreenWidth - 0x10)
    d2_MoveObj(d2_ScreenWidth - win->w - 0x10, win->y, win->parent);
  d2_SetForm(0, 2);
  d2_WinOpenPic(0, 0, idx + 0xdf, d2_LastWindow);
  io_PrintText(idx * 2 + TXT_OBJ_KEIN_OBJEKT_HILFE);
  d2_SetForm(0, 1);
  io_PrintText(idx * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
  d2_SetForm(0, 3);
  if (item->noSale != 0)
    io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 2, item->noSale);
  else
    io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT,
                 (int)gm_GoodsPrice(idx, ai_OwnPlayer),
                 (int)gm_ItemPrice(idx, 0x64));
  bld = ai_PlayerBuilding;
  if (bld == 0) {
    bld = ai_FallbackBuilding;
    if (bld == 0)
      bld = sv_PickedObject;
  }
  d2_SetForm(view, 4);
  if (bld == 0) {
    io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 1, item->workTime);
  } else {
    n = 0;
    gm_BuildingSkill(bld, 1, 1);
    master = gm_FindCharacterByMaster(bld);
    for (i = 0; i < 0x300; i++) {
      if (ai_Chars[i].bld == bld && &ai_Chars[i] != master)
        list[n++] = ai_Chars[i].netId;
    }
    factor = gm_StaffFactor(bld, n, list);
    c = gm_FindCharacterByMaster(bld);
    if (c == 0)
      c = &ai_Chars[bld->owner];
    io_PrintText(
        TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 3,
        (int)(item->workTime / ((float)(c->sk81 * (1.0 / 1008)) + factor)),
        item->workTime);
  }
  d2_SetForm(0, 4);
  io_PrintText(TXT_TOOLTIP_OBJEKTE_ROHSTOFFE);
  slot = 0;
  for (k = 0; k < 4; k++) {
    id = item->in[k];
    amount = item->need[k];
    if (id != 0) {
      d2_WinOpenPicStyled(0, slot * 0x16 + 0x28, id + 0xdf, d2_LastWindow, -2);
      io_PrintText((intptr_t)"%i %s$N", amount,
                   id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
      slot++;
    }
  }
  /* @original: the same statements in both arms of a compare on slot; VC6 merges the arms and drops the
     compare after register allocation (no code), but the extra blocks lower idx's priority below the
     in[] loop's pointer, which then gets ebp as in the original (idx esi up to here, ebp from the reload) */
#ifdef DCP_TARGET_tl /* the TL: the plain statements (tl:0x576ae7, no store of slot behind the loop) */
  d2_SetForm(0, 3);
  io_PrintText(TXT_TOOLTIP_OBJEKTE_HERSTELLER);
#else
  if (slot != 1) {
    d2_SetForm(0, 3);
    io_PrintText(TXT_TOOLTIP_OBJEKTE_HERSTELLER);
  } else {
    d2_SetForm(0, 3);
    io_PrintText(TXT_TOOLTIP_OBJEKTE_HERSTELLER);
  }
#endif
  slot = 0;
  for (i = 0; i < 37; i++) {
    for (k = 0; k < 10; k++) {
      if (gm_BuildingItemGroups[i].items[k] == idx && idx != 0x1cd) {
        d2_WinOpenPicStyled(6, slot * 0x16 + 0x28,
                            gm_BuildingItemGroups[i].key + 0x427, d2_LastWindow,
                            -2);
        io_PrintText((intptr_t)"%s$N", gm_BuildingItemGroups[i].key * 0xe +
                                           TXT_GEB_KEIN_GEBAEUDE_NAME);
        slot++;
      }
    }
  }
  n = 0;
  if (item->type == 0x17 || item->type == 0x25) {
    /* @original: the two group tests are flag values ((..) != 0), not plain || tests: only the
       flag form lays their then-blocks inline behind the compare chain as the original does */
    if ((idx == 0x225 || idx == 0x226 || idx == 0x227 || idx == 0x293 ||
         idx == 0x294 || idx == 0x295) != 0) {
      if ((idx == 0x225 || idx == 0x226 || idx == 0x227) != 0) {
        list[0] = 0x48;
        list[1] = 0x49;
        list[2] = 0x4a;
        n = 3;
      } else if (idx == 0x293 || idx == 0x294 || idx == 0x295) {
        list[0] = 0x4e;
        list[1] = 0x4f;
        list[2] = 0x50;
        n = 3;
      }
    } else if ((idx == 0x1c1 || idx == 0x1c2 || idx == 0x1c3) != 0) {
      list[0] = 0x18;
      list[1] = 0x19;
      n = 2;
    } else if (idx != 0x1c7 && (idx == 0x1c4 || idx == 0x1c5 || idx == 0x1c6 ||
                                idx == 0x2af || idx == 0x2b0)) {
      list[0] = 0x1e;
      n = 1;
    } else if ((idx >= 0x1d0 && idx <= 0x1d2) ||
               (idx >= 0x1bd && idx <= 0x1c0)) {
      list[0] = 0x20;
      n = 1;
    } else if ((idx >= 0x1b7 && idx <= 0x1b9) ||
               (idx >= 0x1ca && idx <= 0x1cc)) {
      list[0] = 0x1e;
      n = 1;
    } else if ((idx >= 0x1cd && idx <= 0x1cf) || idx == 0x1ba ||
               (idx >= 0x1bb && idx <= 0x1bc)) {
      list[0] = 0x1f;
      n = 1;
    }
  }
  for (k = 0; k < n; k++) {
    id = list[k];
    d2_WinOpenPicStyled(6, slot * 0x16 + 0x28, id + 0x427, d2_LastWindow, -2);
    io_PrintText((intptr_t)"%s$N", id * 0xe + TXT_GEB_KEIN_GEBAEUDE_NAME);
    slot++;
  }
  if (!(idx == 0x1c1 || idx == 0x1c2 || idx == 0x1c3 ||
        (idx != 0x1c7 && (idx == 0x1c4 || idx == 0x1c5 || idx == 0x1c6 ||
                          idx == 0x2af || idx == 0x2b0))) ||
      idx == 0x1c7) {
    if (item->type == 0x17 || item->type == 0x25) {
      d2_WinOpenPicStyled(6, slot * 0x16 + 0x28, 0x444, d2_LastWindow, -2);
      io_PrintText((intptr_t)"%s$N", TXT_GEB_MARKTPLATZ_NAME);
      slot++;
    }
  }
  if (slot == 0)
    io_PrintText((intptr_t)"$C");
  return view;
}
/* 0x588950, opens the upgrade tooltip view of the goods item idx (-1 for an item of the type 0x1d): the form
   "ToolTip\ToolTip_Objekte_Upgrades", centred and kept left of the screen's right edge; section 2 the item's
   picture (object id idx + 0xdf) and description (text idx * 2 + 0x9a9), section 1 its name (idx * 2 + 0x9a8),
   section 3 the byte +0x40 (text 0x21) or the price scaled by the difficulty (0.5 + ai_Difficulty / 4, text
   0x23) and the work time (text 0x20). In a building (ai_PlayerBuilding, ai_FallbackBuilding, sv_PickedObject)
   and for an item type other than 2 / 6: when the building's type lists the item among its objects, the
   object's effect (text 0x24) by its class: 3 "+%a" (text 0xf9e), 0x24 "+%i" (text 0xfe0), else "%i%%" (text
   class * 2 + 0xf98), with the object's value; returns the view */
int ai_OpenUpgradeTooltip(int idx) {
  int view;
  AIGOOD *item;
  D2WIN *win;
  AIBLD *bld;
  AIBTYPE *bt;
  int i;
  int cls;
  int value;
  float f;

  if (ai_Goods[idx].type == 0x1d)
    return -1;
  view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Objekte_Upgrades");
  d2_CentreViewWindows(view);
  win = &d2_WinsTbl[d2_Views_jzo5[view].wins[0]];
  if (win->x + win->w > d2_ScreenWidth - 0x10)
    d2_MoveObj(d2_ScreenWidth - win->w - 0x10, win->y, win->parent);
  d2_SetForm(0, 2);
  d2_WinOpenPic(0, 0, idx + 0xdf, d2_LastWindow);
  io_PrintText(idx * 2 + TXT_OBJ_KEIN_OBJEKT_HILFE);
  d2_SetForm(0, 1);
  io_PrintText(idx * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
  item = ai_Goods + idx;
  d2_SetForm(0, 3);
  if (item->noSale != 0)
    io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 2, item->noSale);
  else {
    f = ai_Difficulty * 0.25 + 0.5;
    io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 4,
                 (int)(gm_ItemPrice(idx, 0x64) * f));
  }
  io_PrintText(TXT_TOOLTIP_OBJEKTE_KOSTENUNDBAUZEIT + 1, item->workTime);
  bld = ai_PlayerBuilding;
  if (bld == 0) {
    bld = ai_FallbackBuilding;
    if (bld == 0)
      bld = sv_PickedObject;
  }
  if (bld != 0) {
    if (item->type != 2 && item->type != 6) {
      bt = ai_BTypesPtr + bld->type;
      for (i = 0; i < 0x40; i++) {
        if ((bt->objs[i] & 0x7fff) == idx) {
          cls = bt->objClass[i];
          value = bt->objValue[i];
          if (cls != 0 && cls != -1 && cls != 0xff) {
            io_PrintText(TXT_TOOLTIP_OBJEKTE_AUSWIRKUNGEN);
            if (cls == 3)
              io_PrintText((intptr_t)"+%a %s$N", value,
                           TXT_OBJ_AUSWIRKUNGEN_AP_PLUS_NAME);
            else if (cls == 0x24)
              io_PrintText((intptr_t)"+%i %s$N", value,
                           TXT_OBJ_AUSWIRKUNGEN_PLAUSCH_EFFEKT_NAME);
            else
              io_PrintText((intptr_t)"%i%% %s$N", value,
                           cls * 2 + TXT_OBJ_AUSWIRKUNGEN_NULL_NAME);
          }
          break;
        }
      }
    }
  }
  return view;
}

/* 0x588bb0, opens the help tooltip of the record named s: the key "_HILFE_<S>+0" (the name upper-cased) is
   looked up in the texts; without it -1 (no window). Else the form "ToolTip\ToolTip_Contact", centred, its
   section 1 the text's title line and section 2 the text after it; returns the window */

int ai_OpenHelpTooltip(char *s) {
  char buf[0x180];
  int v;
  int win;

  strcpy(buf, s);
  strupr(buf);
  sprintf(
      buf + 0x80, "_HILFE_%s+0",
      buf); /* the key from the whole name, built at buf + 0x80 and looked up there (0x588bd8 .. 0x588bf6) */
  v = txt_FindKey(buf + 0x80);
  if (v == -1)
    return v; /* -1: no window (the original returns txt_FindKey's -1, 0x588c06; 0 would be window 0) */
  win = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Contact");
  d2_CentreViewWindows(win);
  d2_SetForm(0, 1);
  io_PrintText((intptr_t)"$Z$[%s$]", v);
  d2_SetForm(0, 2);
  io_PrintText(v + 1);
  return win;
}
/* 0x588c60, opens the tooltip view of the character ch: the form "ToolTip\ToolTip_Personen", centred; section 1
   the name, section 4 the character's amount row (ai_AmountRowStatus, drawn by ai_DrawAmountRow when it
   answers), section 2 the age (not for the kind 0x14), the title (text 0x2c with gm_TitlesLeft) and the rank /
   offices (text 0x2d: the rank of the status bits 0x200 .. 0x2000 of +0x1cc, the offices officeKind /
   secondOffice), the bits 0x3000 clear: the line 0x37 (+0x00d) and the partner (text 0x2f: the spouse
   relatives[0] alive 0x30, a pair event 0x41 for it 0x31, else 0x32); the worth (0x2e), the byte +0x00c
   (text 0x33), the bits 0x3000 clear: the children relatives[3 .. 7] (text 0x34, none 0x35); section 3 the
   five skill bars (sv_DrawBalanceBar, texts 0x16b7 ..); then ai_CampaignStep (7, ch); returns the view */
int ai_OpenCharTooltip(AICHAR *ch) {
  int view;
  LCAMOUNTROW row; /* c's amount row */
  char line[0x100];
  AICHAR *c;
  AICHAR *p;
  AIJOB *ev;
  int rank;
  int any;
  int i;

  c = ch;
  view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Personen");
  d2_CentreViewWindows(view);
  d2_SetForm(0, 1);
  io_PrintText((intptr_t)"$Z$[%1N3$]", c->id);
  d2_SetForm(0, 4);
  row.rec = c;
  if (ai_AmountRowStatus(&row) != 0)
    ai_DrawAmountRow(0xa6, 5, d2_LastWindow, &row);
  d2_SetForm(0, 2);
  if (c->kind != 0x14)
    io_PrintText(TXT_TOOLTIP_PERSONEN_ALTER, (int)gm_CharAge(c->id));
  if (c->officeKind == 0 && c->secondOffice == 0 &&
      (c->flags1cc & 0xe00) == 0) {
    if ((c->flags1cc & 0x3000) != 0) {
      if (c->flags1cc & 0x1000)
        rank = 0x26;
      else if (c->flags1cc & 0x2000)
        rank = 0x27;
      else if (c->flags1cc & 0x800)
        rank = 0x25;
      else if (c->flags1cc & 0x400)
        rank = 0x24;
      else
        rank = (c->flags1cc & 0x200) ? 0x23 : 0;
      io_PrintText(TXT_TOOLTIP_PERSONEN_AMT);
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       rank);
      io_PrintText((intptr_t)"$A");
    } else {
      io_PrintText(TXT_TOOLTIP_PERSONEN_BERUF,
                   (c->sex ? TXT_BERUFE_WEIBLICH : TXT_BERUFE_MAENNLICH) +
                       c->jobId,
                   gm_TitlesLeft(c->jobId));
    }
  } else {
    if (c->flags1cc & 0x1000)
      rank = 0x26;
    else if (c->flags1cc & 0x2000)
      rank = 0x27;
    else if (c->flags1cc & 0x800)
      rank = 0x25;
    else if (c->flags1cc & 0x400)
      rank = 0x24;
    else
      rank = (c->flags1cc & 0x200) ? 0x23 : 0;
    io_PrintText(TXT_TOOLTIP_PERSONEN_BERUF,
                 (c->sex ? TXT_BERUFE_WEIBLICH : TXT_BERUFE_MAENNLICH) +
                     c->jobId,
                 gm_TitlesLeft(c->jobId));
    io_PrintText(TXT_TOOLTIP_PERSONEN_AMT);
    if (c->flags1cc & 0xe00)
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       rank);
    if (c->officeKind != 0)
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       c->officeKind);
    if (c->secondOffice != 0)
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       c->secondOffice);
  }
  if ((c->flags1cc & 0x3000) == 0)
    io_PrintText(TXT_TOOLTIP_PERSONEN_TITEL,
                 (c->sex ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                     c->level);
  io_PrintText(TXT_TOOLTIP_PERSONEN_VERMOEGEN, gm_GetWorth(c->id));
  if ((c->flags1cc & 0x3000) == 0) {
    io_PrintText(TXT_TOOLTIP_PERSONEN_STAND);
    p = gm_FindChar(c->relatives[0]);
    if (p != 0 && p->health > 0) {
      io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 1, p->id);
    } else {
      for (ev = he_FindEvent(1, 0, 0x41); ev != 0; ev = he_NextEvent()) {
        if (ev->partner1 == c->netId)
          break;
      }
      if (ev != 0 && (p = gm_FindChar(ev->partner2)) != 0)
        io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 2, p->id);
      else
        io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 3);
    }
  }
  io_PrintText(TXT_TOOLTIP_PERSONEN_RELIGION, c->faith + TXT_RELIGION);
  if ((c->flags1cc & 0x3000) == 0) {
    any = 0;
    io_PrintText(TXT_TOOLTIP_PERSONEN_KINDER);
    for (i = 0; i < 5; i++) {
      p = gm_FindChar(c->relatives[3 + i]);
      if (p != 0) {
        io_PrintText((intptr_t)"$3>%1N1$A", p->id);
        any = 1;
      }
    }
    if (any == 0)
      io_PrintText((intptr_t)"$3>%s$A", TXT_TOOLTIP_PERSONEN_KINDER + 1);
  }
  d2_SetForm(0, 3);
  for (i = 0; i < 5; i++) {
    txt_Format(line, (intptr_t)"%s:", i + TXT_TALENTE);
    d2_CreateWinText(0, i * 15, line, d2_LastWindow);
    sv_DrawBalanceBar(0x64, i * 15 + 2, ch, i, 0x4df);
  }
  ai_CampaignStep(7, ch, 0, 0);
  return view;
}
/* 0x5890c0, the modal info window of the character ch (kinds below 0xa only): the form
   "ToolTip\ToolTip_Personen" laid out as ai_OpenCharTooltip does without its rank lines - section 1 the name,
   section 4 the amount row, section 2 the age (not for the kind 0x14), the title, the offices (text 0x2d: none
   0x253, else officeKind / secondOffice), the line 0x37, the worth, the partner (0x2f .. 0x32), the byte +0x00c
   (0x33) and the children (0x34, none 0x35); section 3 the five skill bars; then the frame pump (the right
   button closes it) and the view closed */
void ai_CharInfoWindow(AICHAR *ch) {
  int view;
  LCAMOUNTROW row; /* c's amount row */
  char line[0x100];
  AICHAR *c;
  AICHAR *p;
  AIJOB *ev;
  int any;
  int i;

  c = ch;
  if (c->kind >= 0xa)
    return;
  view = d2_OpenForm(0, 0, "ToolTip\\ToolTip_Personen");
  d2_CentreViewWindows(view);
  d2_SetForm(0, 1);
  io_PrintText((intptr_t)"$Z$[%1N3$]", c->id);
  d2_SetForm(0, 4);
  memset(&row, 0, sizeof(row));
  row.rec = c;
  if (ai_AmountRowStatus(&row) != 0)
    ai_DrawAmountRow(0xa6, 5, d2_LastWindow, &row);
  d2_SetForm(0, 2);
  if (c->kind != 0x14)
    io_PrintText(TXT_TOOLTIP_PERSONEN_ALTER, (int)gm_CharAge(c->id));
  io_PrintText(TXT_TOOLTIP_PERSONEN_BERUF,
               (c->sex ? TXT_BERUFE_WEIBLICH : TXT_BERUFE_MAENNLICH) + c->jobId,
               gm_TitlesLeft(c->jobId));
  io_PrintText(TXT_TOOLTIP_PERSONEN_AMT);
  if (c->officeKind == 0 && c->secondOffice == 0) {
    io_PrintText((intptr_t)"$3>%s$A", TXT_AEMTER_MAENNLICH);
  } else {
    if (c->officeKind != 0)
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       c->officeKind);
    if (c->secondOffice != 0)
      io_PrintText((intptr_t)"$3>%s$A",
                   (c->sex ? TXT_AEMTER_WEIBLICH : TXT_AEMTER_MAENNLICH) +
                       c->secondOffice);
  }
  io_PrintText(TXT_TOOLTIP_PERSONEN_TITEL,
               (c->sex ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) + c->level);
  io_PrintText(TXT_TOOLTIP_PERSONEN_VERMOEGEN, gm_GetWorth(c->id));
  io_PrintText(TXT_TOOLTIP_PERSONEN_STAND);
  p = gm_FindChar(c->relatives[0]);
  if (p != 0 && p->health > 0) {
    io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 1, p->id);
  } else {
    for (ev = he_FindEvent(1, 0, 0x41); ev != 0; ev = he_NextEvent()) {
      if (ev->partner1 == c->netId)
        break;
    }
    if (ev != 0 && (p = gm_FindChar(ev->partner2)) != 0)
      io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 2, p->id);
    else
      io_PrintText(TXT_TOOLTIP_PERSONEN_STAND + 3);
  }
  io_PrintText(TXT_TOOLTIP_PERSONEN_RELIGION, c->faith + TXT_RELIGION);
  any = 0;
  io_PrintText(TXT_TOOLTIP_PERSONEN_KINDER);
  for (i = 0; i < 5; i++) {
    p = gm_FindChar(c->relatives[3 + i]);
    if (p != 0) {
      io_PrintText((intptr_t)"$3>%1N1$A", p->id);
      any = 1;
    }
  }
  if (any == 0)
    io_PrintText((intptr_t)"$3>%s$A", TXT_TOOLTIP_PERSONEN_KINDER + 1);
  d2_SetForm(0, 3);
  for (i = 0; i < 5; i++) {
    txt_Format(line, (intptr_t)"%s:", i + TXT_TALENTE);
    d2_CreateWinText(0, i * 15, line, d2_LastWindow);
    sv_DrawBalanceBar(0x64, i * 15 + 2, ch, i, 0x4df);
  }
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(ai_CharInfoWindow, 0x677c7));
  sv_ResetScreenClip();
  d2_CloseView(view);
}
/* 0x589400, clears the bookmark b (14 B): its building and object = -1 */

void ai_ClearBookmark(AIBOOKMARK *b) {
  b->building = -1;
  b->object = -1;
}
/* 0x589410, the init of the bookmark table ai_Bookmarks (0xb slots of 12 bytes, up to 0x6f5f44): cleared, then
   each slot's key = DIK_F1 + i (F1 .. F10) or DIK_F11 and the slot cleared by 0x589400 */

void ai_InitBookmarks(void) {
  int i;

  memset(ai_Bookmarks, 0, sizeof(ai_Bookmarks));
  for (i = 0; i < 0xb; i++) {
    ai_Bookmarks[i].key = (unsigned char)(i + DIK_F1);
    if (i == 0xa)
      ai_Bookmarks[10].key = DIK_F11;
    ai_ClearBookmark(&ai_Bookmarks[i]);
  }
}

unsigned gm_PermissionBits(unsigned p1, struct AIBLD *b, struct AIOBJ *o,
                           struct AICHAR *c);

/* 0x589450, drops the stale bookmarks (113 B): every set one (building not -1) whose building is gone
   (gm_FindBuildingById), whose object is set but gone (gm_FindObjectInst) or whose permission for the own player
   lacks bit 1 (gm_PermissionBits) is cleared (ai_ClearBookmark) */
void ai_ValidateBookmarks(void) {
  AIBLD *b;
  AIOBJ *e;
  int i;

  for (i = 0; i < 11; i++) {
    if (ai_Bookmarks[i].building == -1)
      continue;
    b = gm_FindBuildingById(ai_Bookmarks[i].building);
    if (b == 0) {
      ai_ClearBookmark(&ai_Bookmarks[i]);
    } else {
      e = gm_FindObjectInst(ai_Bookmarks[i].object);
      if (e == 0 && ai_Bookmarks[i].object != -1)
        ai_ClearBookmark(&ai_Bookmarks[i]);
      else if ((gm_PermissionBits(ai_PlayerId, b, e, 0) & 1) == 0)
        ai_ClearBookmark(&ai_Bookmarks[i]);
    }
  }
}

/* 0x5894d0, the bookmark keys (151 B): on a key (dii_Last) without the left shift held (DIK_LSHIFT), the
   first bookmark of that key still set after ai_ValidateBookmarks selects its building and object (or -1) in
   the panel (sv_SelectPanelObject) */
void ai_SelectBookmark(void) {
  AIBLD *b;
  AIOBJ *o;
  int i;

  if (dii_Last == 0 || kb_Down[DIK_LSHIFT] != 0)
    return;
  for (i = 0; i < 11; i++) {
    if (ai_Bookmarks[i].key == dii_Last && kb_Down[DIK_LSHIFT] == 0) {
      ai_ValidateBookmarks();
      if (ai_Bookmarks[i].building != -1) {
        b = gm_FindBuildingById(ai_Bookmarks[i].building);
        o = gm_FindObjectInst(ai_Bookmarks[i].object);
        if (o != 0)
          sv_SelectPanelObject(b, o->objId, "");
        else
          sv_SelectPanelObject(b, -1, "");
        return;
      }
    }
  }
}
/* 0x589570, sets the bookmark idx (256 B): the building the player is in (ai_PlayerBuilding, else
   ai_FallbackBuilding with its shown room or the first room gm_Query finds, else the selected object or the
   market) and the room object shown (sv_PanelShown); the status bar line "%s = %G, %s" (the key's text idx +
   0x205e, the building, the room's text) or, without a room or for the room 0xfd, "%s = %G" */
void ai_SetBookmark(int idx) {
  char buf[0x100];
  AIBLD *a;
  AIOBJ *o;

  a = ai_PlayerBuilding;
  if (a != 0) {
    if (sv_PanelShown != 0)
      o = sv_PanelShown;
    else
      o = 0;
  } else {
    a = ai_FallbackBuilding;
    if (a != 0) {
      if (sv_PanelShown != 0)
        o = sv_PanelShown;
      else
        o = gm_Query(a->objList, 2, 6, 0, 0xfd);
    } else {
      a = sv_PickedObject;
      if (a == 0)
        a = ai_MarketBuilding;
      o = 0;
    }
  }
  if (o != 0) {
    ai_Bookmarks[idx].building = a->id;
    ai_Bookmarks[idx].object = o->objId;
  } else {
    ai_Bookmarks[idx].building = a->id;
    ai_Bookmarks[idx].object = -1;
  }
  if (o != 0 && o->id != 0xfd)
    txt_Format(buf, (intptr_t)"%s = %G, %s", idx + TXT_HTK_TASTEN, a,
               o->id * 2 + 0x9a8);
  else
    txt_Format(buf, (intptr_t)"%s = %G", idx + TXT_HTK_TASTEN, a);
  sv_SetStatusText(buf);
}

/* 0x589670, the bookmark window (1066 B): the form "special\geb_hotkeys" (ai_ValidateBookmarks first), the title
   text 0x205b, the scroll buttons of section 1 and the button row of section 3 (texts 0x206b / 0x206a: set,
   clear); section 1 is rebuilt whenever a bookmark changed: a radio group of the 11 key pictures (0x769 + i),
   each bookmark's building (its picture 0x427 + type, "%2N8~ %1G" with its owner) or the text 0x205d, and its
   room (picture 0xdf + id, its name) unless none or 0xfd. The right button, F12 or escape close it; the
   set button stores the current building in the selected bookmark (ai_SetBookmark), the clear button clears it;
   the bookmark keys work while it is open (ai_SelectBookmark) */
void ai_BookmarkWindow(void) {
  char line[0x100];
  int buttons[2];
  int down;
  int up;
  int bar;
  int view;
  int group;
  int sel;
  int rebuild;
  int i;
  int t;
  AIBLD *b;
  AIOBJ *o;

  group = -1;
  sel = -1;
  rebuild = 1;
  ai_ValidateBookmarks();
  view = d2_OpenForm(0, 0, "special\\geb_hotkeys");
  d2_CentreViewWindows(view);
  d2_SetForm(view, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(view, 2);
  io_PrintText(TXT_HTK_UEBERSCHRIFT);
  d2_SetForm(view, 0);
  sv_CreateScrollButtons(0x214, 0x168, d2_LastWindow, d2_GetViewWin(view, 1),
                         0x38, &down, &up, &bar);
  d2_SetForm(view, 3);
  sv_ButtonRow(d2_LastWindow, 0, buttons, 2, txt_Ptrs[TXT_HTK_BELEGEN],
               txt_Ptrs[TXT_HTK_LOESCHEN]);
  d2_ClearInput();
  do {
    if (rebuild) {
      d2_SetForm(view, 1);
      if (group != -1) {
        sel = d2_arRadios[group].sel;
        d2_RadioClear(group);
      }
      d2_RemoveWindowObjects(d2_LastWindow, 1);
      group = d2_CreateRadioGroup(0);
      d2_arRadios[group].flags = 1;
      for (i = 0; i < 11; i++) {
        b = 0;
        o = 0;
        t = d2_WinOpenPic(0x10, i * 0x38 + 4, i + 0x769, d2_LastWindow);
        d2_RadioAdd(group, t);
        if (ai_Bookmarks[i].building != -1)
          b = gm_FindBuildingById(ai_Bookmarks[i].building);
        if (ai_Bookmarks[i].object != -1)
          o = gm_FindObjectInst(ai_Bookmarks[i].object);
        if (b != 0) {
          d2_WinOpenPic(0x60, i * 0x38, b->type + 0x427, d2_LastWindow);
          txt_Format(line, (intptr_t)"%2N8~ %1G", b->owner, b);
          t = d2_CreateWinText(0x9c, i * 0x38 + 9, line, d2_LastWindow);
          d2_Objs_ptr[t].w = 0x80;
          d2_Objs_ptr[t].font = 0x54;
        } else {
          t = d2_CreateWinText(0x60, i * 0x38 + 9,
                               txt_Ptrs[TXT_HTK_NICHT_BELEGT], d2_LastWindow);
          d2_Objs_ptr[t].font = 0x53;
        }
        if (o != 0 && o->id != 0xfd) {
          d2_WinOpenPic(0x128, i * 0x38, o->id + 0xdf, d2_LastWindow);
          txt_Format(line, (intptr_t)"%1s",
                     o->id * 2 + TXT_OBJ_KEIN_OBJEKT_NAME);
          t = d2_CreateWinText(0x164, i * 0x38 + 0x12, line, d2_LastWindow);
          d2_Objs_ptr[t].w = 0x80;
          d2_Objs_ptr[t].font = 0x54;
        }
      }
      d2_RadioSelect(group, sel);
      rebuild = 0;
    }
    if (dm_L.rup != 0 || dii_Last == DIK_F12 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == buttons[1] && d2_arRadios[group].sel != -1) {
        ai_ClearBookmark(&ai_Bookmarks[d2_arRadios[group].sel]);
        rebuild = 1;
      }
      if (d2_PointerObj == buttons[0] && d2_arRadios[group].sel != -1) {
        ai_SetBookmark(d2_arRadios[group].sel);
        rebuild = 1;
      }
    }
    d2_MenuNavigate(group);
    if (d2_arRadios[group].sel != -1 &&
        ai_Bookmarks[d2_arRadios[group].sel].building != -1)
      d2_SetObjEnabled(buttons[1], 1);
    else
      d2_SetObjEnabled(buttons[1], 0);
    if (d2_arRadios[group].sel == -1)
      d2_SetObjEnabled(buttons[0], 0);
    else
      d2_SetObjEnabled(buttons[0], 1);
    ai_SelectBookmark();
  } while (sv_RunFrame(ai_BookmarkWindow, 0x657c7));
  d2_RadioClear(group);
  d2_CloseView(view);
}

/* 0x589aa0, the save game's bookmarks step (142 B): writes the count 0xb, then each bookmark's key (1 byte),
   building and object (4 bytes each); 0 on a failed write, 1 */
int ai_SaveBookmarks(VFSFILE *fh) {
  int n;
  int i;

  n = 0xb;
  if (vfs_fwrite(&n, 4, 1, fh) <= 0)
    return 0;
  for (i = 0; i < n; i++) {
    if (vfs_fwrite(&ai_Bookmarks[i].key, 1, 1, fh) <= 0)
      return 0;
    if (vfs_fwrite(&ai_Bookmarks[i].building, 4, 1, fh) <= 0)
      return 0;
    if (vfs_fwrite(&ai_Bookmarks[i].object, 4, 1, fh) <= 0)
      return 0;
  }
  return 1;
}

/* 0x589b30, the save game's bookmarks reader, ai_SaveBookmarks's counterpart (136 B): reads the count, then
   that many bookmarks' key (1 byte), building and object (4 bytes each) through ls_Read; 0 on a failed read, 1 */
int ai_LoadBookmarks(VFSFILE *fh) {
  int n;
  int i;

  n = 0;
  if (ls_Read(&n, 4, 1, fh) == 0)
    return 0;
  for (i = 0; i < n; i++) {
    if (ls_Read(&ai_Bookmarks[i].key, 1, 1, fh) == 0)
      return 0;
    if (ls_Read(&ai_Bookmarks[i].building, 4, 1, fh) == 0)
      return 0;
    if (ls_Read(&ai_Bookmarks[i].object, 4, 1, fh) == 0)
      return 0;
  }
  return 1;
}

void dd_Unlock();

/* 0x589bc0, takes a screenshot (198 B): clears the status line and draws a frame (sv_RunFrame with no handler),
   then copies the screen surface (dd_Lock, d2_Convert16ToRgb) into a 24-bit image and saves it as
   gamedata/screenshots/gilde%04i.bmp with the next number of ai_ScreenshotCount; the status line text 0x42fd */
#ifdef DCP_TARGET_tl
HRESULT WINAPI D3DXSaveSurfaceToFileA(LPCSTR file, int format, struct IDirect3DSurface8 *surf, const void *pal,
                                      const RECT *rect); /* <d3dx8tex.h> */

/* tl:0x5780b0, the TL's: the screen surface saved by D3DX as a bmp (D3DXIFF_BMP) under the game's path */
void ai_SaveScreenshot(void) {
  char name[0x80];
  int n;

  sv_SetStatusText("");
  sv_RunFrame(0, sv_FrameMask);
  n = ai_ScreenshotCount++;
  sprintf(name, "%sgamedata/screenshots/gilde%04i.bmp", main_GfxPath, n);
  D3DXSaveSurfaceToFileA(name, 0, d2_ScreenSurf->surf, 0, 0);
  sv_SetStatusText(txt_Ptrs[TXT_SCREENSHOT]);
}
#else
void ai_SaveScreenshot(void) {
  char name[0x80];
  unsigned char *img;
  int n;

  sv_SetStatusText("");
  sv_RunFrame(0, sv_FrameMask);
  n = ai_ScreenshotCount++;
  sprintf(name, "gamedata/screenshots/gilde%04i.bmp", n);
  img = (unsigned char *)mem_Alloc(d2_ScreenWidth * d2_ScreenHVar * 3, "f3_sv_t:d");
  dd_Lock();
  d2_Convert16ToRgb(0, 0, d2_ScreenWidth, d2_ScreenHVar, dd_lpSurface, 0, 0, img);
  dd_Unlock();
  bmp_Save24(name, d2_ScreenWidth, d2_ScreenHVar, img);
  mem_Free(img);
  sv_SetStatusText(txt_Ptrs[TXT_SCREENSHOT]);
}
#endif
/* 0x589c90, the bookmark keys each frame: nothing on no key or while the panel flag is 1; F12 opens the bookmark
   window, a bare function key selects its bookmark (ai_SelectBookmark), shift + a function key stores the current
   view in that bookmark (ai_SetBookmark) */

void ai_SlotKeys(void) {
  int i;

  if (dii_Last == 0)
    return;
  if (sv_QuickJump.panelFlag == 1)
    return;
  if (dii_Last == DIK_F12)
    ai_BookmarkWindow();
  ai_SelectBookmark();
  for (i = 0; i < 11; i++) {
    if (ai_Bookmarks[i].key == dii_Last && kb_Down[DIK_LSHIFT] != 0)
      ai_SetBookmark(i);
  }
}

void ai_Quicksave(void);
void ai_ApplyOptions();

/* 0x589cf0, the speed keys each frame (264 B): the game speed ai_OptionSpeed in steps of 40, v = (int)(speed / 40 +
   0.5f); dii_Last 0 = none and the panel flag sv_QuickJump.panelFlag == 1 return at once; the key DIK_S takes a screenshot
   (0x589bc0), the key DIK_Q runs ai_Quicksave while d2_FocusedInput is 0 and sv_FrameMask has no 0x10000; then the
   ai_GameFlags byte: bit 2 (the network game) - with bit 0x10 (the host) the keys DIK_ADD / DIK_SUBTRACT only raise / lower
   cm_SpeedLevel (cm_RaiseSpeedLevel / cm_LowerSpeedLevel), without it they show the status text TXT_NET_GAME_SPEED;
   without bit 2 they raise / lower and step the speed between 0 and 4 * 40 by 40, then ai_ApplyOptions applies it
   (dii_Last is read once more after each call) */
void ai_SpeedKeys(void) {
  unsigned char key;
  unsigned char fl;
  int v;

  v = (int)((float)(ai_OptionSpeed / 40) + 0.5f);
  key = dii_Last;
  if (key == 0)
    return;
  if (sv_QuickJump.panelFlag == 1)
    return;
  if (key == DIK_S) {
    ai_SaveScreenshot();
    key = dii_Last;
  }
  if (key == DIK_Q && d2_FocusedInput == 0 && (sv_FrameMask & 0x10000) == 0) {
    ai_Quicksave();
    key = dii_Last;
  }
  fl = ai_GameFlags;
  if ((fl & 4) == 0) {
    if (key == DIK_ADD) {
      cm_RaiseSpeedLevel();
      if (v < 4) {
        v++;
        ai_OptionSpeed = v * 40;
        ai_ApplyOptions();
      }
      key = dii_Last;
    }
    if (key == DIK_SUBTRACT) {
      cm_LowerSpeedLevel();
      if (0 < v) {
        ai_OptionSpeed = v * 40 - 40;
        ai_ApplyOptions();
        return;
      }
    }
  } else if ((fl & 0x10) != 0) {
    if (key == DIK_ADD) {
      cm_RaiseSpeedLevel();
      return;
    }
    if (key == DIK_SUBTRACT) {
      cm_LowerSpeedLevel();
      return;
    }
  } else {
    if (key == DIK_ADD || key == DIK_SUBTRACT)
      sv_SetStatusText(txt_Ptrs[TXT_NET_GAME_SPEED]);
  }
}

/* 0x589e00, fills bookmark slot i from the building b (79 B): the slot's building = b->id, and its object = the id
   (AIOBJ.objId) of the building's main object (gm_BuildingMainObject, else gm_GetGebaeudeHauptraum; none for the
   kind 0x1d), -1 without an object */
void ai_BookmarkSetBuilding(int i, AIBLD *b) {
  AIOBJ *o;

  o = 0;
  if (b->type != 0x1d) {
    o = gm_BuildingMainObject(b);
    if (o == 0)
      o = gm_GetGebaeudeHauptraum(b);
  }
  ai_Bookmarks[i].building = b->id;
  if (o != 0)
    ai_Bookmarks[i].object = o->objId;
  else
    ai_Bookmarks[i].object = -1;
}

/* 0x589e50, presets the function-key bookmarks: F1 the market, F2 the town hall (gm_BuildQuery (1, 5, 0xf), the
   building type 0xf) when there is one, the next key the home (AICHAR.bld2) of the first character of the kind 6,
   then from F4 on every building the player's character owns (key 4) whose type's kind is not 2 */
void ai_BookmarksPreset(void) {
  AIBLD *b;
  int i;
  int n;

  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].kind == 6)
      break;
  }
  n = 1;
  ai_BookmarkSetBuilding(0, ai_MarketBuilding);
  b = gm_BuildQuery(1, 5, 0xf);
  if (b != 0)
    ai_BookmarkSetBuilding(n++, b);
  b = ai_Chars[i].bld2;
  if (b != 0)
    ai_BookmarkSetBuilding(n, b);
  n = 3;
  b = gm_BuildQuery(1, 4, i);
  while (b != 0) {
    if (ai_BTypesPtr[b->type].kind != 2)
      ai_BookmarkSetBuilding(n++, b);
    b = gm_BuildNext();
  }
}
