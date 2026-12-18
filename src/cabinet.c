/* cabinet.c -- The cabinet's spy and intrigue windows and the alchemist, cannon and cabinet room contacts. */
struct AHMSTEP;
struct D3SKY;
#include "d2_types.h"
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sv_t.h"
#include "svcannon.h"
#include "cabinet.h"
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
extern const float ai_CannonPitchMax;
extern const float ai_CannonPitchMin;
extern const float ai_CameraPitchMin;
extern const float ai_CameraPitchMax;
extern const float ai_CameraPitchZero;
extern const D3VECTOR4 ai_WimpelPos;
extern const int ai_CannonRecoilMs;
extern const float ai_CannonSwitchMs;
extern const float ai_CannonSwitchDist;
#include "d3_pose.h"
#include "dd_vesa.h"
#include "menu.h"
#include "d2.h"
#include "sv.h"
#include "sv_quickjump.h" /* SVQUICKJUMP: sv_QuickJump.panelFlag */
#include "gfx.h"

/* unit split: the declarations of sv_t before the moved functions */
void ai_TutorialStop();
struct AICHAR;
struct G9REC;
struct VFSFILE;

/* unit split: the definitions of sv_t the functions of svcannon use */
void ai_AlchemistResearchWindow(struct AIBLD *obj);
void ai_AlchemistWindow(struct AIBLD *obj);

/* unit split: the declarations of svcannon before the moved functions */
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
extern char ai_ShotCallbackArg[0x40];
double _CIfmod();
#include <math.h>
struct EFFECTREC *ai_GetDefaultEffect(void);
typedef struct
    CANNONROT { /* ai_CannonCamera's rotation / position vector: three floats and a word cleared as an int */
  union {
    struct {
      float x, y, z;
    };
    D3VECTOR v; /* the vector, for the D3VECTOR parameters */
  };
  int w;
} CANNONROT;
float ai_GetDefaultEffectScale();
int _ftol();
float ai_CannonPitchRatio(CANNONSCENE *sc);
void ai_ShotTableReset();
struct SBBANK;

/* unit split: the definitions of svcannon the functions of cabinet use */
void ai_CannonScene(AIBLD *rec);
void ai_CannonAim(CANNONSCENE *sc, float dt);
void ai_CannonAxes(CANNONSCENE *sc);
int ai_CannonFireCheck(CANNONSCENE *sc);
void ai_CannonShotResults(CANNONSCENE *sc);
float ai_CannonPitchRatio(CANNONSCENE *sc);
void ai_CannonSwitchAnim(AIBLD *rec, CANNONSCENE *sc, GVEFFECT *run, int sel, int mask);
void ai_CannonExplosion(CANNONSCENE *sc, AIBLD *rec);
void ai_ShotTableReset(void);

/* 0x580fe0, whether the building rec may be spied on: 0 when an event already runs on it (he_EventOnBuilding of
   rec->id), the message text 0x3ff7 shown; 1 when it is free */
int ai_CanSpyOn(AIBLD *rec) {
  int r;

  r = he_EventOnBuilding(rec->id);
  if (r)
    sv_MessageBox((intptr_t)txt_Ptrs[TXT_ATTENTAETER_FEEDBACK_NEG], 0);
  return r == 0;
}

int ai_PickActionBuilding(struct AICHAR *p, int a, __int64 mask, float lo,
                          float hi, int *out);

/* 0x581020, the cabinet's spy window for the building rec: the form "Locations\Domizil\kabinett_spy" (centred,
   fitted, the default pointer) with the title txt 0x4020 centred over the window's width in font 0x54, a slider of
   three steps (txt 0x4021 .. 0x4023) choosing the payment: 1%, 1.5% or 2% of the player's worth (gm_GetWorth), and
   the two buttons from the text 0x4024 on (pay / leave). Each frame prints the texts 0x401e / 0x401c and 0x401f
   with the chosen amount; the right mouse button or the second button leaves (sv_PopRequest). Pay: when the player
   has the money (sv_CheckGoodAmount) and the building may be spied on (ai_CanSpyOn), the amount is added to the
   player record's spyPaid and moved away from the player (cm_SendMoveGoodsUnchecked), the message 0x99 goes to the
   building's owner (flags 2, the game time, the building id, the step and ai_PickActionBuilding's pick of the
   player's character), its slot is waited for, the voice "KOMMENTARE" plays and the window leaves. At the end the
   view is closed and the camera follows again */
void ai_CabinetSpyWindow(AIBLD *rec) {
  int v[3];
  int worth;
  int win;
  int slider;
  int i;
  int id;
  int btnPay;
  int btnLeave;

  worth = gm_GetWorth(ai_PlayerId);
  v[0] = (int)(worth * 0.01f);
  v[1] = (int)(worth * 0.015f);
  v[2] = (int)(worth * 0.02f);
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\kabinett_spy");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 2);
  id = d2_CreateWinText(0, 3, txt_Ptrs[TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE],
                        d2_LastWindow);
  d2_Objs_ptr[id].centred = 1;
  d2_Objs_ptr[id].w = d2_WinsTbl[d2_LastWindow].w;
  d2_SetObjFont(id, 0x54);
  slider = d2_WinOpenSlider(0x57, 0x14, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  d2_SetObjValue(slider, 0, 2, 0, 1);
  d2_SetList(slider, 3, txt_Ptrs[TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE + 1],
             txt_Ptrs[TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE + 2],
             txt_Ptrs[TXT_MN_SPIONE_AUSSCHALTEN_ACTION_CHOICE + 3]);
  d2_SetForm(win, 3);
  i = io_PrintText(TXT_MN_SPIONE_AUSSCHALTEN_CMD);
  btnPay = d2_GetWinObj(win, 3, i);
  btnLeave = d2_GetWinObj(win, 3, i + 1);
  d2_ClickId = -1;
  do {
    int amount;

    i = d2_GetObjValue(slider);
    d2_SetForm(win, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_SPIONE_AUSSCHALTEN_ACTION,
                 TXT_MN_SPIONE_AUSSCHALTEN_UEBERSCHRIFT);
    amount = v[i];
    io_PrintText(TXT_MN_SPIONE_AUSSCHALTEN_ACTION + 1, amount);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == btnPay) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], amount, ai_OwnPlayer) !=
                0 &&
            ai_CanSpyOn(rec) != 0) {
          AIMSG msg;
          int pick;
          LARGE_INTEGER mask;
          AIFIN *fin = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);

          if (fin != 0)
            fin->spyPaid += amount;
          cm_SendMoveGoodsUnchecked(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, amount);
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_GEHEIMRAUM;
          msg.flags = 2;
          msg.arg[2] = -1;
          msg.arg[3] = -1;
          msg.arg[4] = 3;
          msg.arg[5] = i;
          pick = -1;
          msg.to = ai_Chars[rec->owner].netId;
          msg.fromId = rec->id;
          msg.time = ai_Time_rec;
          msg.arg[1] = rec->id;
          mask.LowPart = 0x7b4c4a0;
          mask.HighPart = 0;
          ai_PickActionBuilding(&ai_Chars[ai_PlayerId], 0, mask.QuadPart, 0,
                                100.0f, &pick);
          msg.arg[0] = pick;
          id = cm_SendLongMessage(&msg);
          while (id != -1 && cm_GetSlotState(id) == CM_SLOT_PENDING)
            sv_RunFrame(0, 0x20007);
          snd_PlayVoice(-7, 0, "KOMMENTARE", 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnLeave) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CabinetSpyWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x581400, the cabinet's spy window on a character for the building rec: the target is picked in the amount menu
   (AMOUNTCFG flags 1, mode 0x400, kind 6, no ids left out; title txt 0x400d), none -> return. The three steps of
   the slider (txt 0x4011 .. 0x4013) cost 1%, 1.5% or 2% of the worth of the player and the target together
   (gm_GetWorth) and take 1, 1.5 or 2 times the office level of the target (amt_GetKindLevel (officeKind) / 3 + 2)
   in money (sv_CheckMoney); the form "Locations\Domizil\kabinett_spy" with the title txt 0x4010, the two buttons
   from the text 0x4014 on (pay / leave), each frame the texts 0x400e / 0x400c (the target) and 0x400f (the amount
   and the cost). Pay: when the player has both (sv_CheckGoodAmount, sv_CheckMoney) and the building may be spied on
   (ai_CanSpyOn), the cost is added to the player record's spyPaid and moved away (cm_SendMoveGoodsUnchecked), the
   amount taken off (gm_SendMoneyDelta), the message 0x99 goes to the building's owner (flags 2, the game time,
   the target's netId, 2, the step, the target's own building / building, else ai_PickActionBuilding's pick), its
   slot is waited for, the voice "KOMMENTARE" plays and the window leaves; the right button or the second button
   leaves too */
void ai_CabinetSpyOnCharacter(AIBLD *rec) {
  AMOUNTCFG q;
  int amt[3];
  int win;
  int slider;
  int btnPay;
  int btnLeave;
  int cost[3];
  float level;
  int worth;
  AICHAR *p;
  int i;
  int k;
  int id;
  LARGE_INTEGER mask;

  worth = gm_GetWorth(ai_PlayerId);
  memset(&q, 0, sizeof(q));
  memset(q.ids, 0xff, sizeof(q.ids));
  q.flags = 1;
  q.mode = 0x400;
  q.kind = 6;
  p = ai_AmountMenu(&q, txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_2D_AUSWAHL], 0, 0);
  if (!p)
    return;
  worth += gm_GetWorth(p->id);
  level = (float)(amt_GetKindLevel(p->officeKind) / 3 + 2);
  amt[0] = (int)level;
  amt[1] = (int)(level * 1.5f);
  amt[2] = (int)(level * 2.0f);
  cost[0] = (int)(worth * 0.01f);
  cost[1] = (int)(worth * 0.015f);
  cost[2] = (int)(worth * 0.02f);
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\kabinett_spy");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 2);
  k = d2_CreateWinText(0, 3, txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE],
                       d2_LastWindow);
  d2_Objs_ptr[k].centred = 1;
  d2_Objs_ptr[k].w = d2_WinsTbl[d2_LastWindow].w;
  d2_SetObjFont(k, 0x54);
  slider = d2_WinOpenSlider(0x57, 0x14, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  d2_SetObjValue(slider, 0, 2, 0, 1);
  d2_SetList(slider, 3, txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE + 1],
             txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE + 2],
             txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_ACTION_CHOICE + 3]);
  d2_SetForm(win, 3);
  k = io_PrintText(TXT_MN_BEWEISE_FAELSCHEN_CMD);
  btnPay = d2_GetWinObj(win, 3, k);
  btnLeave = d2_GetWinObj(win, 3, k + 1);
  d2_ClickId = -1;
  do {
    AIMSG msg;

    i = d2_GetObjValue(slider);
    d2_SetForm(win, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_BEWEISE_FAELSCHEN_ACTION,
                 TXT_MN_BEWEISE_FAELSCHEN_UEBERSCHRIFT, p->id);
    io_PrintText(TXT_MN_BEWEISE_FAELSCHEN_ACTION + 1, amt[i], cost[i]);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == btnPay) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], cost[i], ai_OwnPlayer) !=
                0 &&
            sv_CheckMoney(&ai_Chars[ai_PlayerId], amt[i]) == 1 &&
            ai_CanSpyOn(rec) != 0) {
          AIFIN *fin = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);

          if (fin != 0)
            fin->spyPaid += cost[i];
          cm_SendMoveGoodsUnchecked(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, cost[i]);
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -amt[i]);
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_GEHEIMRAUM;
          msg.flags = 2;
          msg.arg[3] = -1;
          msg.arg[4] = 2;
          msg.arg[5] = i;
          msg.to = ai_Chars[rec->owner].netId;
          msg.fromId = rec->id;
          msg.time = ai_Time_rec;
          msg.arg[2] = p->netId;
          msg.arg[1] = rec->id;
          if (p->bld2 != 0)
            msg.arg[0] = p->bld2->id;
          else if (p->bld != 0)
            msg.arg[0] = p->bld->id;
          else {
            int pick;

            mask.LowPart = 0x7b4c4a0;
            mask.HighPart = 0;
            pick = -1;
            ai_PickActionBuilding(&ai_Chars[ai_PlayerId], 0, mask.QuadPart, 0,
                                  100.0f, &pick);
            msg.arg[0] = pick;
          }
          id = cm_SendLongMessage(&msg);
          while (id != -1 && cm_GetSlotState(id) == CM_SLOT_PENDING)
            sv_RunFrame(0, 0x20007);
          snd_PlayVoice(-7, 0, "KOMMENTARE", 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnLeave) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CabinetSpyOnCharacter, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x581950, the cabinet's spy window paid in money only, on a character for the building rec (the name is a reasoned
   guess: the third of the kabinett_spy windows, message kind 1 where ai_CabinetSpyOnCharacter sends 2 and
   ai_CabinetSpyWindow 3): the target is picked in the amount menu (AMOUNTCFG flags 1, mode 0x400, kind 6, no ids
   left out; title txt 0x3ffc), none -> the camera follows again and return. The level n = the office level of the
   target (amt_GetKindLevel (officeKind) / 3 + 2); the three steps of the slider (txt 0x4000 .. 0x4002) cost
   n + 3, n + 5 or n + 8 in money; the form "Locations\Domizil\kabinett_spy" with the title txt 0x3fff, the two
   buttons from the text 0x4003 on (pay / leave), each frame the texts 0x3ffd / 0x3ffb (the target, n) and 0x3ffe
   (the amount). Pay: when the player has the money (sv_CheckMoney) and the building may be spied on (ai_CanSpyOn),
   the amount is taken off (gm_SendMoneyDelta), the message 0x99 goes to the building's owner (flags 2, the game
   time, the target's netId, 1, the step, the target's own building / building, else ai_PickActionBuilding's pick),
   its slot is waited for, the voice "KOMMENTARE" plays and the window leaves; the right button or the second
   button leaves too */
void ai_CabinetSpyByMoney(AIBLD *rec) {
  AMOUNTCFG q;
  int amt[3];
  AICHAR *p;
  int n;
  int win;
  int slider;
  int btnPay;
  int btnLeave;
  int i;
  int k;
  int id;
  LARGE_INTEGER mask;

  memset(&q, 0, sizeof(q));
  memset(q.ids, 0xff, sizeof(q.ids));
  q.flags = 1;
  q.mode = 0x400;
  q.kind = 6;
  p = ai_AmountMenu(&q, txt_Ptrs[TXT_MN_VERGIFTEN_2D_AUSWAHL], 0, 0);
  if (!p) {
    sv_CameraFollow();
    return;
  }
  n = amt_GetKindLevel(p->officeKind) / 3 + 2;
  amt[0] = n + 3;
  amt[1] = n + 5;
  amt[2] = n + 8;
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\kabinett_spy");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 2);
  k = d2_CreateWinText(0, 3, txt_Ptrs[TXT_MN_VERGIFTEN_ACTION_CHOICE],
                       d2_LastWindow);
  d2_Objs_ptr[k].centred = 1;
  d2_Objs_ptr[k].w = d2_WinsTbl[d2_LastWindow].w;
  d2_SetObjFont(k, 0x54);
  slider = d2_WinOpenSlider(0x57, 0x14, 200, 0, 100, 0x7b, 2, d2_LastWindow);
  d2_SetObjValue(slider, 0, 2, 0, 1);
  d2_SetList(slider, 3, txt_Ptrs[TXT_MN_VERGIFTEN_ACTION_CHOICE + 1],
             txt_Ptrs[TXT_MN_VERGIFTEN_ACTION_CHOICE + 2],
             txt_Ptrs[TXT_MN_VERGIFTEN_ACTION_CHOICE + 3]);
  d2_SetForm(win, 3);
  k = io_PrintText(TXT_MN_VERGIFTEN_CMD);
  btnPay = d2_GetWinObj(win, 3, k);
  btnLeave = d2_GetWinObj(win, 3, k + 1);
  d2_ClickId = -1;
  do {
    AIMSG msg;

    i = d2_GetObjValue(slider);
    d2_SetForm(win, 1);
    io_PrintText((intptr_t)"$C");
    io_PrintText(TXT_MN_VERGIFTEN_ACTION, TXT_MN_VERGIFTEN_UEBERSCHRIFT, p->id,
                 n);
    io_PrintText(TXT_MN_VERGIFTEN_ACTION + 1, amt[i]);
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == btnPay) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], amt[i]) == 1 &&
            ai_CanSpyOn(rec) != 0) {
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -amt[i]);
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_GEHEIMRAUM;
          msg.flags = 2;
          msg.arg[3] = -1;
          msg.arg[4] = 1;
          msg.to = ai_Chars[rec->owner].netId;
          msg.fromId = rec->id;
          msg.time = ai_Time_rec;
          msg.arg[2] = p->netId;
          msg.arg[1] = rec->id;
          msg.arg[5] = i;
          if (p->bld2 != 0)
            msg.arg[0] = p->bld2->id;
          else if (p->bld != 0)
            msg.arg[0] = p->bld->id;
          else {
            int pick;

            mask.LowPart = 0x7b4c4a0;
            mask.HighPart = 0;
            pick = -1;
            ai_PickActionBuilding(&ai_Chars[ai_PlayerId], 0, mask.QuadPart, 0,
                                  100.0f, &pick);
            msg.arg[0] = pick;
          }
          id = cm_SendLongMessage(&msg);
          while (id != -1 && cm_GetSlotState(id) == CM_SLOT_PENDING)
            sv_RunFrame(0, 0x20007);
          snd_PlayVoice(-7, 0, "KOMMENTARE", 0);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnLeave) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CabinetSpyByMoney, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x581db0, the cabinet's window on a character for the building rec, message kind 4 (the name is a reasoned guess:
   the form "Locations\Domizil\kabinett" without the slider of the kabinett_spy windows): the target is picked in
   the amount menu (AMOUNTCFG flags 1, mode 0x400, kind 6, no ids left out; title txt 0x402c); a target he_NoEvent9bFor
   refuses gets the message box of the text 0x4030 (the target) and return, none -> return. The price is 2% of
   the worth of the player and the target together (gm_GetWorth) plus 0x10 in money; the texts 0x402e / 0x402b
   (the price, the target) and the two buttons from the text 0x402f on (pay / leave). Pay: when the player has both
   (sv_CheckGoodAmount, sv_CheckMoney 0x10) and the building may be spied on (ai_CanSpyOn), the price is added to
   the player record's spyPaid and moved away (cm_SendMoveGoodsUnchecked), 0x10 taken off (gm_SendMoneyDelta), the
   message 0x99 goes to the building's owner (flags 2, the game time, the target's netId, 4, the target's own
   building / building, else ai_PickActionBuilding's pick), its slot is waited for, the voice "KOMMENTARE" plays
   (variation -1) and the window leaves; the right button or the second button leaves too */
void ai_CabinetIntrigueWindow(AIBLD *rec) {
  AMOUNTCFG q;
  char text[0x400];
  AICHAR *p;
  int worth;
  int price;
  int win;
  int btnPay;
  int btnLeave;
  int k;
  int id;
  LARGE_INTEGER mask;

  worth = gm_GetWorth(ai_PlayerId);
  memset(&q, 0, sizeof(q));
  memset(q.ids, 0xff, sizeof(q.ids));
  q.flags = 1;
  q.mode = 0x400;
  q.kind = 6;
  p = ai_AmountMenu(&q, txt_Ptrs[TXT_MN_SCHLEICHENDE_LAEHMUNG_2D_AUSWAHL], 0,
                    0);
  if (!he_NoEvent9bFor(p)) {
    txt_Format(text, TXT_MN_SCHLEICHENDE_LAEHMUNG_BEREITS_GELAEHMT, p->id);
    sv_MessageBox((intptr_t)text, 0);
    return;
  }
  if (!p)
    return;
  price = (int)((worth + gm_GetWorth(p->id)) * 0.02f);
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\kabinett");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_MN_SCHLEICHENDE_LAEHMUNG_ACTION,
               TXT_MN_SCHLEICHENDE_LAEHMUNG_UEBERSCHRIFT, price, p->id);
  d2_SetForm(win, 2);
  k = io_PrintText(TXT_MN_SCHLEICHENDE_LAEHMUNG_CMD);
  btnPay = d2_GetWinObj(win, 2, k);
  btnLeave = d2_GetWinObj(win, 2, k + 1);
  d2_ClickId = -1;
  do {
    AIMSG msg;

    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == btnPay) {
        if (sv_CheckGoodAmount(&ai_Chars[ai_PlayerId], price, ai_OwnPlayer) !=
                0 &&
            sv_CheckMoney(&ai_Chars[ai_PlayerId], 0x10) == 1 &&
            ai_CanSpyOn(rec) != 0) {
          AIFIN *fin = gm_PlayerRecord(&ai_Chars[ai_PlayerId]);

          if (fin != 0)
            fin->spyPaid += price;
          cm_SendMoveGoodsUnchecked(-1, ai_Chars[ai_PlayerId].netId,
                                    ai_OwnPlayer, price);
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -0x10);
          memset(&msg, 0, sizeof(msg));
          msg.type = HE_GEHEIMRAUM;
          msg.flags = 2;
          msg.to = ai_Chars[rec->owner].netId;
          msg.fromId = rec->id;
          msg.time = ai_Time_rec;
          msg.arg[1] = rec->id;
          msg.arg[2] = p->netId;
          msg.arg[3] = -1;
          msg.arg[4] = 4;
          msg.arg[5] = 0;
          if (p->bld2 != 0)
            msg.arg[0] = p->bld2->id;
          else if (p->bld != 0)
            msg.arg[0] = p->bld->id;
          else {
            int pick;

            mask.LowPart = 0x7b4c4a0;
            mask.HighPart = 0;
            pick = -1;
            ai_PickActionBuilding(&ai_Chars[ai_PlayerId], 0, mask.QuadPart, 0,
                                  100.0f, &pick);
            msg.arg[0] = pick;
          }
          id = cm_SendLongMessage(&msg);
          while (id != -1 && cm_GetSlotState(id) == CM_SLOT_PENDING)
            sv_RunFrame(0, 0x20007);
          snd_PlayVoice(-7, 0, "KOMMENTARE", -1);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnLeave) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_CabinetIntrigueWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}

/* 0x5821d0, the contacts of the alchemist's laboratory (the room kind 0x24b of the enter-building driver
   ai_EnterBuilding): rec = the building, room = the room object. The name plates are released once, then each frame
   (pump 0x67fff, the right button leaves): with the building permission 0x200 the plates "contact_REZEPTBUCH"
   (txt 0x404e, 0x16) and "contact_PRODUKTION_ALCHIMIST" (txt 0x1f76, 0x13), with 0x400 "contact_CONTRACT"
   (txt 0x4038, 0xe), "contact_LAGER" (0xe), "contact_TRANSPORT" (0x15) and "contact_ALCHIMISTENVERTRAG"
   (txt 0x4037, 0x16) are registered; a click on the transport opens ai_OpenTransport, on the store
   ai_StorageWindow (the building's object list); any other click in a locked room opens ai_UnlockRoomWindow, else
   the production (when ahm_ResearchState answers 0, else its message txt 0x41ac + the answer), the recipe book
   (ai_AlchemistResearchWindow), the alchemist contract (ai_AlchemistWindow) or the contract (ai_AlchemistCandidates) */
void ai_AlchemistLabContact(AIBLD *rec, AIOBJ *room) {
  D3OBJECT *contract;
  D3OBJECT *storage;
  D3OBJECT *transport;
  D3OBJECT *alchemistContract;
  D3OBJECT *production;
  D3OBJECT *recipeBook;
  int r;
  int a;
  float b;

  contract = 0;
  storage = 0;
  transport = 0;
  production = 0;
  alchemistContract = 0;
  recipeBook = 0;
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_AlchemistLabContact, 0x67fff) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (ai_BuildingPerms & 0x200) {
      recipeBook = sv_RegisterNamePlate(
          "contact_REZEPTBUCH", txt_Ptrs[TXT_MN_REZEPTBUCH_INFOZEILE], 0x16);
      production =
          sv_RegisterNamePlate("contact_PRODUKTION_ALCHIMIST",
                               txt_Ptrs[TXT_HILFE_CONTACT_PRODUKTION], 0x13);
    }
    if (ai_BuildingPerms & 0x400) {
      contract = sv_RegisterNamePlate(
          "contact_CONTRACT", txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_INFOZEILE + 1],
          0xe);
      storage = sv_RegisterNamePlate("contact_LAGER",
                                     txt_Ptrs[TXT_HILFE_CONTACT_LAGER], 0xe);
      transport = sv_RegisterNamePlate(
          "contact_TRANSPORT", txt_Ptrs[TXT_HILFE_CONTACT_TRANSPORT], 0x15);
      alchemistContract = sv_RegisterNamePlate(
          "contact_ALCHIMISTENVERTRAG",
          txt_Ptrs[TXT_MN_ALCHIMISTENVERTRAG_INFOZEILE], 0x16);
    }
    if (ai_ClickedObject == 0)
      continue;
    if (ai_ClickedObject == transport)
      ai_OpenTransport(rec);
    else if (ai_ClickedObject == storage)
      ai_StorageWindow(rec, rec->objList);
    else if (room->room.locked != 0)
      ai_UnlockRoomWindow(rec, room);
    else if (ai_ClickedObject == production) {
      r = ahm_ResearchState(rec, &a, &b, 0);
      if (r != 0)
        sv_MessageBox((intptr_t)(txt_Ptrs[TXT_AHM_ACTION_NULL + r]), 0x100);
      else
        ai_ProductionWindow(rec);
    } else if (ai_ClickedObject == recipeBook)
      ai_AlchemistResearchWindow(rec);
    else if (ai_ClickedObject == alchemistContract)
      ai_AlchemistWindow(rec);
    else if (ai_ClickedObject == contract)
      ai_AlchemistCandidates(rec);
  }
}

/* 0x5823b0, the window that unlocks a room of the building rec (rec unused): the form "Locations\Domizil\kabinett"
   with the texts 0x407d / 0x4171 (the room's unlockPrice) and the two buttons from the text 0x407e on (pay /
   leave). Pay: when the player has the money (sv_CheckMoney), it is taken off (gm_SendMoneyDelta), the room's
   locked and unlockPrice are set to 0 through a field block (cm_BeginFieldBlock / cm_AddFieldDelta, sent by
   cm_SendFieldDeltas), its slot is waited for and the window leaves; the right button or the second button leaves
   too. At the end the view is closed and the camera follows again */
void ai_UnlockRoomWindow(AIBLD *rec, AIOBJ *room) {
  int win;
  int btnPay;
  int btnLeave;
  int price;
  int k;
  int zero;

  price = room->room.unlockPrice;
  win = d2_OpenForm(0, 0, "Locations\\Domizil\\kabinett");
  d2_SetPointerSprite(0, 0);
  d2_CentreViewWindows(win);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(win, 1);
  io_PrintText((intptr_t)"$C");
  io_PrintText(TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE_ACTION, TXT_AHM,
               price);
  d2_SetForm(win, 2);
  k = io_PrintText(TXT_NEV_DOMIZIL_ALCHIMIST_WUT_RAUM_RANDALE_CMD);
  btnPay = d2_GetWinObj(win, 2, k);
  btnLeave = d2_GetWinObj(win, 2, k + 1);
  do {
    if (dm_L.rup != 0) {
      sv_PopRequest = 1;
    } else if (d2_ClickId != -1) {
      if (d2_PointerObj == btnPay) {
        if (sv_CheckMoney(&ai_Chars[ai_PlayerId], price) == 1) {
          zero = 0;
          gm_SendMoneyDelta(ai_Chars[ai_PlayerId].netId, -price);
          cm_BeginFieldBlock(room, room->objId);
          cm_AddFieldDelta(4, 1, 0x1c, &zero);
          cm_AddFieldDelta(4, 1, 0x20, &zero);
          k = cm_SendFieldDeltas(); /* cm.c defines it void; the original's callers use eax: the slot of the block */
          while (k != -1 && cm_GetSlotState(k) == CM_SLOT_PENDING)
            sv_RunFrame(0, 0x20007);
          sv_PopRequest = 1;
        }
      } else if (d2_PointerObj == btnLeave) {
        sv_PopRequest = 1;
      }
    }
  } while (sv_RunFrame(ai_UnlockRoomWindow, 0x677c7) != 0);
  d2_CloseView(win);
  sv_CameraFollow();
}
/* 0x582560, the contacts of the cannon room (the room kind 0x256 of the enter-building driver ai_EnterBuilding):
   rec = the building, room = the room object. The name plates are released once, then each frame (pump 0x67fff,
   the right button leaves): with the building permission 0x400 the plate "contact_KANONE" (txt 0x405d, 0x16) is
   registered; any click in a locked room opens ai_UnlockRoomWindow, a click on the cannon the cannon scene */
void ai_CannonContact(AIBLD *rec, AIOBJ *room) {
  D3OBJECT *cannon;

  cannon = 0;
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_CannonContact, 0x67fff) != 0) {
    if (ai_BuildingPerms & 0x400)
      cannon = sv_RegisterNamePlate("contact_KANONE",
                                    txt_Ptrs[TXT_MN_KANONE_INFO], 0x16);
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (ai_ClickedObject == 0)
      continue;
    if (room->room.locked != 0)
      ai_UnlockRoomWindow(rec, room);
    else if (ai_ClickedObject == cannon)
      ai_CannonScene(rec);
  }
}
/* 0x582600, the contacts of the cabinet (kabinett, the room kind 0x266 of the enter-building driver ai_EnterBuilding):
   rec = the building, room = the room object. The name plates are released once, then each frame (pump 0x67fff,
   the right button leaves): with the building permission 0x400 the plates "contact_VERGIFTEN" (txt 0x3ffa),
   "contact_SPIONE_AUSSCHALTEN" (txt 0x401b), "contact_SCHLEICHENDE_LAEHMUNG" (txt 0x402a) and
   "contact_BEWEISE_FAELSCHEN" (txt 0x400b, all 0x16) are registered; any click in a locked room opens
   ai_UnlockRoomWindow, else the clicked plate opens ai_CabinetSpyByMoney / ai_CabinetSpyWindow /
   ai_CabinetIntrigueWindow / ai_CabinetSpyOnCharacter */
void ai_CabinetContact(AIBLD *rec, AIOBJ *room) {
  D3OBJECT *poison;
  D3OBJECT *removeSpies;
  D3OBJECT *paralysis;
  D3OBJECT *forgeEvidence;

  poison = 0;
  removeSpies = 0;
  paralysis = 0;
  forgeEvidence = 0;
  sv_ReleaseNamePlates();
  while (sv_RunFrame(ai_CabinetContact, 0x67fff) != 0) {
    if (ai_BuildingPerms & 0x400) {
      poison = sv_RegisterNamePlate("contact_VERGIFTEN",
                                    txt_Ptrs[TXT_MN_VERGIFTEN_INFOZEILE], 0x16);
      removeSpies = sv_RegisterNamePlate(
          "contact_SPIONE_AUSSCHALTEN",
          txt_Ptrs[TXT_MN_SPIONE_AUSSCHALTEN_INFOZEILE], 0x16);
      paralysis = sv_RegisterNamePlate(
          "contact_SCHLEICHENDE_LAEHMUNG",
          txt_Ptrs[TXT_MN_SCHLEICHENDE_LAEHMUNG_INFOZEILE], 0x16);
      forgeEvidence = sv_RegisterNamePlate(
          "contact_BEWEISE_FAELSCHEN",
          txt_Ptrs[TXT_MN_BEWEISE_FAELSCHEN_INFOZEILE], 0x16);
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (ai_ClickedObject == 0)
      continue;
    if (room->room.locked != 0)
      ai_UnlockRoomWindow(rec, room);
    else if (ai_ClickedObject == poison)
      ai_CabinetSpyByMoney(rec);
    else if (ai_ClickedObject == removeSpies)
      ai_CabinetSpyWindow(rec);
    else if (ai_ClickedObject == paralysis)
      ai_CabinetIntrigueWindow(rec);
    else if (ai_ClickedObject == forgeEvidence)
      ai_CabinetSpyOnCharacter(rec);
  }
}
