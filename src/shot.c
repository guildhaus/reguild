/* shot.c -- the wind and the cannon ball (0x5dbc10 .. 0x5dd3e0, the end of the game code): the default
   effect record, the wind state (init / update / save / load), the ball's sphere volume, the shot start, its
   flight steps and ground test, the aim solver. Names are ours; the file name is a guess.
   Start: menu.c's .data strings end with 0x5db110's "Locations\zigeuner\poker2" (0x62de3c), then a new plain
   .data block starts at 0x62de58 (ai_ShotDrag, ai_ShotHitHeight, ai_DefaultEffect); in .rdata the unit's named
   cannon constants 0x5eedf4..0x5eee1c follow menu.c's last literal 0x5eedf0.
   Open: the head region is menu.c's (dcp unit split copied the declarations the functions use).
   unit split from menu (dcp unit split); boundaries in decl/text.dcl */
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
/* the unit's first .rdata constant (before the header's, in address order): the filter of the gypsy windows, the
   flags and kind he and lc pass to ai_PickActionBuilding too */
#include "menu.h"
#include "shot.h"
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
/* the cannon constants, read-only, in the original's order (named .rdata 0x5eedf4..0x5eee1c, the unit's first
   .rdata; read from memory, not folded; 0.0254, 0.1, 4/3 pi and -2.5 are these objects at the sites that read them,
   the same values elsewhere are pooled literals) */
const float ai_InchPerMeter =
    39.37008f; /* 0x5eedf4, world units (inches) per meter */
const float ai_MeterPerInch =
    0.0254f; /* 0x5eedf8, meters per inch (ai_SolveCannonAim) */
const float ai_Gravity = 9.81f; /* 0x5eedfc, m/s^2 */
const float ai_ShotStep =
    0.013513514f; /* 0x5eee00, 1/74, the time (s) of one flight step of ai_StepShot */
const float ai_ShotHalfStep =
    0.0067567569f; /* 0x5eee04, 1/148, the step of ai_StepShotSlow */
const float ai_IronDensity =
    7874.0f; /* 0x5eee08, kg/m^3, the cannon balls' (am.c, sv_t.c) */
const float ai_AirDensity = 1.2f; /* 0x5eee0c, kg/m^3 */
const float ai_ReachScale =
    0.1f; /* 0x5eee10, the factor of a value divided by the ball's reach
             (ai_PositionShare, ai_InitShot's start speed) */
const float ai_WindGain =
    60.0f; /* 0x5eee14, the wind scale (60): the factor of ai_InitWind's
              per-direction random values and the range ai_NormalizeEffectScale
              clamps to */
const float ai_SphereFactor =
    4.1887903f; /* 0x5eee18, 4/3 pi (ai_SphereVolume) */
const float ai_AimErrLow =
    -2.5f; /* 0x5eee1c, the low bound of ai_SolveCannonAim's height error */

/* 0x5dbc10, the default effect record (5 B): returns the address of ai_DefaultEffect (0x62de60: an
   empty name, the scale 1.0, the lifetime 25.0, then the entry's ids / callbacks). The twin
   0x5dbc20 returns its scale from the same record. */

EFFECTREC *ai_GetDefaultEffect(void) { return &ai_DefaultEffect; }
/* 0x5dbc20, the default effect scale (13 B): the scale field of the default effect record
   (ai_DefaultEffect.scale 0x62de6c) through the 0 .. 60 -> 0 .. 1 clamp 0x5dd090
   (ai_NormalizeEffectScale); the result is the entry's scale (passed to the 0 .. 100 slider as
   100 * value, sv_t.c). The callers pass an ignored argument through a K&R declaration.
   @original the original TU called 0x5dd090 through an int K&R declaration: it pushes the float's
   bit pattern as an int (mov eax,ds:0x62de6c; push eax) and does not pop the float result, so the
   function returns the callee's st(0) (float) and the result is used as such by its callers. */

float ai_GetDefaultEffectScale(void) {
  /* clang-format off */
    ((int (__cdecl *)())ai_NormalizeEffectScale)(ai_DefaultEffect.scaleBits); /* @original the float callee was called through an int K&R declaration (push the bits, no fstp) */
  /* clang-format on */
}

#include <math.h>

/* 0x5dbc30, builds the wind state of the weather (649 B; sv_SetupWeather calls it with the day phase, the game clock's first
   word and the two 24 entry wind rose tables sin / cos of the random wind directions): type (0 .. 3, else the default) is
   the day phase, id the clock word, from / to the sin and cos tables. The state record ai_EffectState gets the clock of
   its last update (year id, hour 6, minute 0; ai_UpdateWind advances from it), a copy of both tables, and the caller's two tables are negated in place (every
   entry * -1). Then for each of the 24 directions three random values are drawn by the phase's constants (base = random * 60 * k + 1, gust = random * 60 * k + c,
   phase = (random + n) * pi or 2 pi): type 0 k 0.25 / 0.3 + 0.2 / 5 * 2 pi, 1 k 0.05 / 0.4 + 0.1 / 3 * pi, 2 k 0.5 / 0.2 + 0.3 /
   5 * 2 pi, 3 k 0.25 / 0.5 / 3 * pi, else 0.5 / 0.5 / 2 * 2 pi. At the end a random angle (0 .. 2 pi) is stored and the
   default effect ai_DefaultEffect gets the vector (the sin table entry 6, 0, the cos table entry 6) and the scale
   |sin(angle) * gust[6]| + base[6]. Void. Reasoned: the wind meaning follows from the caller (the wind rose tables
   of sv_SetupWeather) and the sin / cos copies; the arrays base / gust / phase are named from their formulas. */
void ai_InitWind(int type, int id, float *from, float *to) {
  int i;

  ai_EffectState.year = id;
  ai_EffectState.hour = 6;
  ai_EffectState.min = 0;
  memcpy(ai_EffectState.sinTab, from, sizeof(ai_EffectState.sinTab));
  memcpy(ai_EffectState.cosTab, to, sizeof(ai_EffectState.cosTab));
  for (i = 0; i < 24; i++) {
    from[i] = from[i] * -1.0f;
    to[i] = to[i] * -1.0f;
  }
  switch (type) {
  case 0:
    for (i = 0; i < 24; i++) {
      ai_EffectState.base[i] = util_RandomF() * ai_WindGain * 0.25f + 1.0f;
      ai_EffectState.gust[i] = util_RandomF() * ai_WindGain * 0.3f + 0.2f;
      ai_EffectState.phase[i] = (util_RandomF() + 5.0f) * 6.2831855f;
    }
    break;
  case 1:
    for (i = 0; i < 24; i++) {
      ai_EffectState.base[i] = util_RandomF() * ai_WindGain * 0.05f + 1.0f;
      ai_EffectState.gust[i] = util_RandomF() * ai_WindGain * 0.4f + 0.1f;
      ai_EffectState.phase[i] = (util_RandomF() + 3.0f) * 3.1415927f;
    }
    break;
  case 2:
    for (i = 0; i < 24; i++) {
      ai_EffectState.base[i] = util_RandomF() * ai_WindGain * 0.5f + 1.0f;
      ai_EffectState.gust[i] = util_RandomF() * ai_WindGain * 0.2f + 0.3f;
      ai_EffectState.phase[i] = (util_RandomF() + 5.0f) * 6.2831855f;
    }
    break;
  case 3:
    for (i = 0; i < 24; i++) {
      ai_EffectState.base[i] = util_RandomF() * ai_WindGain * 0.25f + 1.0f;
      ai_EffectState.gust[i] = util_RandomF() * ai_WindGain * 0.5f;
      ai_EffectState.phase[i] = (util_RandomF() + 3.0f) * 3.1415927f;
    }
    break;
  default:
    for (i = 0; i < 24; i++) {
      ai_EffectState.base[i] = util_RandomF() * ai_WindGain * 0.5f + 1.0f;
      ai_EffectState.gust[i] = util_RandomF() * ai_WindGain * 0.5f;
      ai_EffectState.phase[i] = (util_RandomF() + 2.0f) * 6.2831855f;
    }
    break;
  }
  ai_EffectState.angle = util_RandomF() * 6.2831855f;
  ai_DefaultEffect.pos.x = ai_EffectState.sinTab[6];
  ai_DefaultEffect.pos.y = 0;
  ai_DefaultEffect.pos.z = ai_EffectState.cosTab[6];
  ai_DefaultEffect.scale =
      (float)(fabs(sin(ai_EffectState.angle) * ai_EffectState.gust[6]) +
              ai_EffectState.base[6]);
}
/* 0x5dbed0, advances the wind (235 B; sv_RunFrame calls it every frame): the hours since the state's last
   update (gm_MinutesBetween of the stored clock and ai_Time_rec, / 60); when not negative, the angle of
   ai_EffectState grows by hours * phase[hour], the default effect ai_DefaultEffect gets the hour's wind
   vector (sin, 0, cos) and the scale (sin(angle) + 1) * gust[hour] / 2 + base[hour], and the clock is
   stored as the last update. */

void ai_UpdateWind(void) {
  AITIME last;
  AITIME *now = &ai_Time_rec;
  float hours;
  int hour;

  last.year = ai_EffectState.year;
  last.hour = (unsigned short)ai_EffectState.hour;
  last.min = ai_EffectState.min;
  last.sec = 0;
  hours = gm_MinutesBetween(&last, &ai_Time_rec) * (1.0f / 60.0f);
  if (!(hours < 0.0f)) {
    hour = now->hour;
    ai_DefaultEffect.pos.y = 0;
    ai_EffectState.angle += hours * ai_EffectState.phase[hour];
    ai_DefaultEffect.pos.x = ai_EffectState.sinTab[hour];
    ai_DefaultEffect.pos.z = ai_EffectState.cosTab[hour];
    ai_DefaultEffect.scale = ((float)sin(ai_EffectState.angle) + 1.0f) *
                                 ai_EffectState.gust[hour] * 0.5f +
                             ai_EffectState.base[hour];
    ai_EffectState.year = now->year;
    ai_EffectState.hour = hour;
    ai_EffectState.min = now->min;
  }
}
/* 0x5dbfc0, writes the wind state to the save game (241 B; the save writer 0x51c870 calls it): the fields of
   ai_EffectState one by one with vfs_fwrite, the clock of the last update, the sin / cos / base / gust /
   phase tables and the angle. 0 as soon as a write fails, else 1. */

int ai_SaveWind(struct VFSFILE *f) {
  if (vfs_fwrite(&ai_EffectState.year, 4, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&ai_EffectState.hour, 4, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&ai_EffectState.min, 4, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(ai_EffectState.sinTab, sizeof(ai_EffectState.sinTab), 1, f) <=
      0)
    return 0;
  if (vfs_fwrite(ai_EffectState.cosTab, sizeof(ai_EffectState.cosTab), 1, f) <=
      0)
    return 0;
  if (vfs_fwrite(ai_EffectState.base, sizeof(ai_EffectState.base), 1, f) <= 0)
    return 0;
  if (vfs_fwrite(ai_EffectState.gust, sizeof(ai_EffectState.gust), 1, f) <= 0)
    return 0;
  if (vfs_fwrite(ai_EffectState.phase, sizeof(ai_EffectState.phase), 1, f) <= 0)
    return 0;
  return vfs_fwrite(&ai_EffectState.angle, 4, 1, f) > 0;
}
/* 0x5dc0c0, reads the wind state from the save game (223 B; the save reader 0x5205f0 calls it from version
   0x10050): the fields of ai_EffectState in ai_SaveWind's order with ls_Read. 0 as soon as a read fails,
   else 1. */

int ai_LoadWind(VFSFILE *f) {
  if (!ls_Read(&ai_EffectState.year, 4, 1, f))
    return 0;
  if (!ls_Read(&ai_EffectState.hour, 4, 1, f))
    return 0;
  if (!ls_Read(&ai_EffectState.min, 4, 1, f))
    return 0;
  if (!ls_Read(ai_EffectState.sinTab, sizeof(ai_EffectState.sinTab), 1, f))
    return 0;
  if (!ls_Read(ai_EffectState.cosTab, sizeof(ai_EffectState.cosTab), 1, f))
    return 0;
  if (!ls_Read(ai_EffectState.base, sizeof(ai_EffectState.base), 1, f))
    return 0;
  if (!ls_Read(ai_EffectState.gust, sizeof(ai_EffectState.gust), 1, f))
    return 0;
  if (!ls_Read(ai_EffectState.phase, sizeof(ai_EffectState.phase), 1, f))
    return 0;
  return ls_Read(&ai_EffectState.angle, 4, 1, f) != 0;
}
/* 0x5dc1a0, the sphere volume record (89 B): radius and size plus the metrics derived from the size
   into out (+0 = radius, +4 = size, +8 = size^2 * 2 pi, +0xc = size^3 * 4/3 pi, +0x10 = that *
   radius). Returns 0 when a negative value comes in, 1 otherwise. */

int ai_SphereVolume(float radius, float size, SPHEREVOLUME *out) {
  float volume;

  if (radius < 0.0f || size < 0.0f)
    return 0;
  out->radius = radius;
  out->size = size;
  out->surface = size * size * 6.2831855f;
  volume = ai_SphereFactor * (size * size * size);
  out->volume = volume;
  out->reach = volume * radius;
  return 1;
}
/* 0x5dc210, the two-axis position share (35 B): the two values a / b divided by the sphere volume
   record's reach (+0x10, volume * radius - ai_SphereVolume's record, am.c 0x4a67a0 passes it as
   int *in) and scaled by 0.1; the pair goes into out (+0, +4) as the ballistic range rng[0] / rng[1].
   Void: the caller ignores the result (am.h declares it void). The division is written value / field
   (no parentheses): the parenthesised form makes VC6 emit fld divisor; fdivr value instead. */

void ai_PositionShare(float a, float b, SPHEREVOLUME *rec, float *out) {
  out[0] = a / rec->reach * ai_ReachScale;
  out[1] = b / rec->reach * ai_ReachScale;
}

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0x5dc240, builds a cannon ball in flight (341 B; am.c's shot callback 0x4a6ae0 calls it per ball): the
   ball's sphere (ai_SphereVolume of density and size: mass = volume * density, am.c passes 7874, the density
   of iron) gives the speed charge / mass * 0.1; the start velocity is the barrel direction dir times it (also
   the current velocity), the start and the current position are pos, the wind is ai_DefaultEffect with
   its scale clamped to 0 .. 60 (ai_WindGain) and the vector scaled by it; the surface and the mass, state 1
   (in flight), the clock d3_Time (ms) and 0 steps complete the record. Returns 1. */
int ai_InitShot(SHOTREC *shot, D3VECTOR *pos, D3VECTOR *dir, float charge,
                float size, float density) {
  /* @original the call goes through a pointer: the original calls ai_GetDefaultEffect first and keeps the
     record in edx across ai_SphereVolume; a direct call VC6 sinks to the wind copy (it knows the callee) */
  EFFECTREC *(*get)(void) = ai_GetDefaultEffect;
  EFFECTREC *wind = get();
  SPHEREVOLUME ball;

  ai_SphereVolume(density, size, &ball);
  shot->velStart.v = *dir;
  shot->velStart.speed = charge / ball.reach * ai_ReachScale;
  shot->velStart.v.x = shot->velStart.speed * shot->velStart.v.x;
  shot->velStart.v.y = shot->velStart.speed * shot->velStart.v.y;
  shot->velStart.v.z = shot->velStart.speed * shot->velStart.v.z;
  shot->vel = shot->velStart;
  shot->wind = *wind;
  shot->wind.scale = MAX(MIN(shot->wind.scale, ai_WindGain), 0.0f);
  shot->wind.pos.x = shot->wind.scale * shot->wind.pos.x;
  shot->wind.pos.y = shot->wind.scale * shot->wind.pos.y;
  shot->wind.pos.z = shot->wind.scale * shot->wind.pos.z;
  shot->posStart = *pos;
  shot->pos = *pos;
  shot->mass = ball.reach;
  shot->area = ball.surface;
  shot->state = 1;
  shot->time = d3_Time;
  shot->steps = 0;
  return 1;
}
/* 0x5dc3a0, scatters a cannon ball's start velocity (254 B; am.c's shot callback 0x4a6ae0 calls it after
   ai_InitShot for each ball): 0 once the ball made a flight step. The start velocity and speed are scaled by
   (1.5 r - 1) * speedSpread + 1, then two random deviations are added to the velocity: (2 r - 1) * speed *
   sideSpread along side (am.c passes the vector the balls are set apart along) and ((2 r - 1) * speed *
   otherSpread + 1) along other (a second vector of the planned shot); the result is also the current
   velocity. Returns 1. r is util_RandomF each time. Reasoned: the spread names follow the formulas,
   am.c passes the same spread value for both deviations. The 1.0s are the shared ai_FloatOne the original
   loads. */

int ai_ScatterShot(SHOTREC *shot, float sideSpread, D3VECTOR *side,
                   float otherSpread, D3VECTOR *other, float speedSpread) {
  float k, x, y, z;
  D3VECTOR dside, dother;

  if (shot->steps != 0)
    return 0;
  k = (util_RandomF() * 1.5f - 1.0f) * speedSpread + 1.0f;
  shot->velStart.v.x = k * shot->velStart.v.x;
  shot->velStart.v.y = k * shot->velStart.v.y;
  shot->velStart.v.z = k * shot->velStart.v.z;
  shot->velStart.speed = k * shot->velStart.speed;
  k = sideSpread * (shot->velStart.speed * (util_RandomF() * 2.0f - 1.0f));
  dside.x = k * side->x;
  dside.y = k * side->y;
  dside.z = k * side->z;
  k = otherSpread * (shot->velStart.speed * (util_RandomF() * 2.0f - 1.0f)) +
      1.0f;
  dother.x = k * other->x;
  dother.y = k * other->y;
  dother.z = k * other->z;
  x = dother.x + shot->velStart.v.x + dside.x;
  shot->velStart.v.x = x;
  y = dside.y + (dother.y + shot->velStart.v.y);
  shot->velStart.v.y = y;
  z = dside.z + (dother.z + shot->velStart.v.z);
  shot->velStart.v.z = z;
  shot->vel.v.x = x;
  shot->vel.v.y = y;
  shot->vel.v.z = z;
  shot->vel.speed = shot->velStart.speed;
  return 1;
}

/* ai_StepShot and ai_StepShotSlow: the drag 0.5 * density * coefficient * area * v^2 signed with v, written as
   plain products: VC6 orders an unparenthesised float product itself (the two globals by which it met first,
   so the wind's x drag, the function's first product, names the density before the coefficient) and a
   parenthesis costs a node in the scheduler's 81-instruction region (the flight step's last region ends
   exactly behind the fourth argument push of ai_ShotHitsGround).
   @original the wind's y drag keeps its two multiplications by the wind apart (fmul [wind.y] twice; the plain
   product squares a loaded copy: fld st(0) / fmul st,st(1)): the parentheses of WINDDRAGY, 8 ins without */
#define SIGN(v) ((v) > 0.0f ? 1.0f : -1.0f)
#define DRAG(v)                                                                \
  SIGN(v) * shot->area * ai_AirDensity * ai_ShotDrag *(v) * (v) * 0.5f
#define WINDDRAG(v)                                                            \
  shot->area * v * v *SIGN(v) * ai_AirDensity * ai_ShotDrag * 0.5f
#define WINDDRAGY(v)                                                           \
  ((SIGN(v) * shot->area * ai_AirDensity * ai_ShotDrag) * (v)) * (v) * 0.5f

/* 0x5dc4a0, moves a cannon ball (1318 B; gv.c 0x4edf80 calls it every frame): 0 unless the ball is in flight
   (state 1). Off the height map (d3_GetHeightAt fails) the state becomes 3 and the energy 0. Otherwise one
   step of ai_ShotStep (1/74 s) is made per millisecond since the last one: the force on each axis is the
   drag 0.5 * ai_AirDensity * ai_ShotDrag * area * v^2 (signed with v) plus the same drag of the wind, and
   gravity pulls y; the velocity takes Heun's average of the change at the old and the predicted velocity,
   the position moves by velocity * step in inches. When ai_ShotHitsGround finds the move from the old to the
   new position hits the ground and the ball made more than 50 steps, it lands there: state 2, the energy
   0.5 * mass * v^2, returns 0. Returns 1 while it flies. */
int ai_StepShot(SHOTREC *shot) {
  float fall = ai_Gravity * ai_ShotStep;
  float perMass = ai_ShotStep / shot->mass;
  D3SM *map = d3_Scenes_afa5[0].hmap;
  int ticks, i, px, pz, npx, npz;
  float height;
  D3VECTOR4 v, next, wind, d, a, b, m;

  if (shot->state != 1)
    return 0;
  ticks = d3_Time - shot->time;
  if (!d3_GetHeightAt(map, &shot->pos, &px, &pz, &height)) {
    shot->state = 3;
    shot->energy = 0;
    return 0;
  }
  wind.x = WINDDRAG(shot->wind.pos.x);
  wind.y = WINDDRAGY(shot->wind.pos.y);
  wind.z = WINDDRAG(shot->wind.pos.z);
  for (i = 0; i < ticks; i++) {
    v.x = shot->vel.v.x;
    v.y = shot->vel.v.y;
    v.z = shot->vel.v.z;
    d.x = DRAG(v.x);
    d.y = DRAG(v.y);
    d.z = DRAG(v.z);
    a.x = d.x + wind.x;
    a.y = d.y + wind.y;
    a.z = d.z + wind.z;
    a.x *= perMass;
    a.y *= perMass;
    a.z *= perMass;
    a.y -= fall;
    v.x = a.x + v.x;
    v.y = a.y + v.y;
    v.z = a.z + v.z;
    d.x = DRAG(v.x);
    d.y = DRAG(v.y);
    d.z = DRAG(v.z);
    b.x = d.x + wind.x;
    next.x = shot->pos.x;
    next.y = shot->pos.y;
    next.z = shot->pos.z;
    shot->time++;
    shot->steps++;
    b.y = d.y + wind.y;
    b.z = d.z + wind.z;
    b.x *= perMass;
    b.y *= perMass;
    b.z *= perMass;
    b.y -= fall;
    v.x = b.x + a.x;
    v.y = b.y + a.y;
    v.z = b.z + a.z;
    v.x *= 0.5f;
    v.y *= 0.5f;
    v.z *= 0.5f;
    shot->vel.v.x += v.x;
    shot->vel.v.y += v.y;
    shot->vel.v.z += v.z;
    m.x = shot->vel.v.x * ai_InchPerMeter * ai_ShotStep;
    m.y = shot->vel.v.y * ai_InchPerMeter * ai_ShotStep;
    m.z = shot->vel.v.z * ai_InchPerMeter * ai_ShotStep;
    next.x += m.x;
    next.y += m.y;
    next.z += m.z;
    if (ai_ShotHitsGround(map, &shot->pos, &next.v, px, pz, &npx, &npz) &&
        shot->steps > 50) {
      shot->pos.x = next.x;
      shot->state = 2;
      shot->pos.y = next.y;
      shot->pos.z = next.z;
      shot->energy =
          (shot->vel.v.x * shot->vel.v.x + shot->vel.v.y * shot->vel.v.y +
           shot->vel.v.z * shot->vel.v.z) *
          shot->mass * 0.5f;
      return 0;
    }
    shot->pos.x = next.x;
    shot->pos.y = next.y;
    shot->pos.z = next.z;
    px = npx;
    pz = npz;
  }
  return 1;
}

/* 0x5dc9d0, moves a cannon ball in slow motion (1318 B; gv.c 0x4edf80 calls it instead of ai_StepShot when the
   effect's +0x14 flag is set): ai_StepShot instruction for instruction with the step ai_ShotHalfStep (1/148 s)
   for ai_ShotStep, in the gravity, the per-mass factor and the position move. */
int ai_StepShotSlow(SHOTREC *shot) {
  float fall = ai_Gravity * ai_ShotHalfStep;
  float perMass = ai_ShotHalfStep / shot->mass;
  D3SM *map = d3_Scenes_afa5[0].hmap;
  int ticks, i, px, pz, npx, npz;
  float height;
  D3VECTOR4 v, next, wind, d, a, b, m;

  if (shot->state != 1)
    return 0;
  ticks = d3_Time - shot->time;
  if (!d3_GetHeightAt(map, &shot->pos, &px, &pz, &height)) {
    shot->state = 3;
    shot->energy = 0;
    return 0;
  }
  wind.x = WINDDRAG(shot->wind.pos.x);
  wind.y = WINDDRAGY(shot->wind.pos.y);
  wind.z = WINDDRAG(shot->wind.pos.z);
  for (i = 0; i < ticks; i++) {
    v.x = shot->vel.v.x;
    v.y = shot->vel.v.y;
    v.z = shot->vel.v.z;
    d.x = DRAG(v.x);
    d.y = DRAG(v.y);
    d.z = DRAG(v.z);
    a.x = d.x + wind.x;
    a.y = d.y + wind.y;
    a.z = d.z + wind.z;
    a.x *= perMass;
    a.y *= perMass;
    a.z *= perMass;
    a.y -= fall;
    v.x = a.x + v.x;
    v.y = a.y + v.y;
    v.z = a.z + v.z;
    d.x = DRAG(v.x);
    d.y = DRAG(v.y);
    d.z = DRAG(v.z);
    b.x = d.x + wind.x;
    next.x = shot->pos.x;
    next.y = shot->pos.y;
    next.z = shot->pos.z;
    shot->time++;
    shot->steps++;
    b.y = d.y + wind.y;
    b.z = d.z + wind.z;
    b.x *= perMass;
    b.y *= perMass;
    b.z *= perMass;
    b.y -= fall;
    v.x = b.x + a.x;
    v.y = b.y + a.y;
    v.z = b.z + a.z;
    v.x *= 0.5f;
    v.y *= 0.5f;
    v.z *= 0.5f;
    shot->vel.v.x += v.x;
    shot->vel.v.y += v.y;
    shot->vel.v.z += v.z;
    m.x = shot->vel.v.x * ai_InchPerMeter * ai_ShotHalfStep;
    m.y = shot->vel.v.y * ai_InchPerMeter * ai_ShotHalfStep;
    m.z = shot->vel.v.z * ai_InchPerMeter * ai_ShotHalfStep;
    next.x += m.x;
    next.y += m.y;
    next.z += m.z;
    if (ai_ShotHitsGround(map, &shot->pos, &next.v, px, pz, &npx, &npz) &&
        shot->steps > 50) {
      shot->pos.x = next.x;
      shot->state = 2;
      shot->pos.y = next.y;
      shot->pos.z = next.z;
      shot->energy =
          (shot->vel.v.x * shot->vel.v.x + shot->vel.v.y * shot->vel.v.y +
           shot->vel.v.z * shot->vel.v.z) *
          shot->mass * 0.5f;
      return 0;
    }
    shot->pos.x = next.x;
    shot->pos.y = next.y;
    shot->pos.z = next.z;
    px = npx;
    pz = npz;
  }
  return 1;
}
#undef SIGN
#undef DRAG
#undef WINDDRAG
#undef WINDDRAGY
/* 0x5dcf00, the ground test of a cannon ball's flight step (390 B; ai_StepShot / ai_StepShotSlow): the cell
   of to (d3_GetHeightAt into npx / npz). When it is at most one cell from the cell px / pz of from, the
   step hits when to lies less than ai_ShotHitHeight above the ground there. A longer step is walked from
   from to to in steps of 1 / (the cell distance): the first point less than ai_ShotHitHeight above the
   ground is the hit, to is moved there. 1 on a hit, else 0. */

int ai_ShotHitsGround(D3SM *map, D3VECTOR *from, D3VECTOR *to, int px, int pz,
                      int *npx, int *npz) {
  float height, t, step;
  int dx, dz, cx, cz;
  D3VECTOR4 p,
      d; /* the engine's padded vectors (the original's frame holds 16 bytes each) */

  d3_GetHeightAt(map, to, npx, npz, &height);
  dx = abs(*npx - px);
  dz = abs(*npz - pz);
  if (dx <= 1 && dz <= 1) {
    if (ai_ShotHitHeight + height > to->y)
      return 1;
    return 0;
  }
  step = 1.0f / (float)sqrt((float)(dz * dz) + (float)(dx * dx));
  t = 0;
  d.x = to->x - from->x;
  d.y = to->y - from->y;
  d.z = to->z - from->z;
  p.x = from->x;
  p.y = from->y;
  p.z = from->z;
  d.x *= step;
  d.y *= step;
  d.z *= step;
  do {
    p.x += d.x;
    p.y += d.y;
    p.z += d.z;
    d3_GetHeightAt(map, &p.v, &cx, &cz, &height);
    if (ai_ShotHitHeight + height > p.y) {
      to->x = p.x;
      to->y = p.y;
      to->z = p.z;
      return 1;
    }
    t += step;
  } while (t < 1.0f);
  return 0;
}
/* 0x5dd090, the 0 .. ai_WindGain (60) clamp divided by ai_WindGain (69 B): 0 when <= 0, 1 when >= 60,
   else value / 60. The original loads 60 from its .rdata constant (ai_WindGain), so neither the
   division nor 60 / 60 is folded; max(min(..)) expands min twice (the second min is the selected
   value kept on the FPU stack) and VC6 copies the division into each arm. */

float ai_NormalizeEffectScale(float value) {
  return max(min(value, ai_WindGain), 0.0f) / ai_WindGain;
}

#include <math.h>

/* 0x5dd100, solves the cannon aim (727 B; am.c's 0x4a67a0 calls it): the ball flies from `from` to `to`
   (world units, 0.0254 m each) under gravity; bisects the launch speed (range[0] .. range[1]) and the
   elevation angle (range[2] .. range[3], radians) in 16 steps until the landing point is within 2.5 m of the
   target. The error is the flight time (vertical speed / g plus the fall from the height difference) times the
   horizontal speed minus the horizontal distance; too short raises the angle (the speed once the angle is at
   its maximum), too far lowers the speed (the angle once the speed is at its minimum). Returns 0 with the
   speed in *outSpeed, the elevation in *outElev, the heading angle (d3_VecAngle2 against d3_ZAxis) in
   *outYaw and three vectors: outDir the horizontal direction tilted by the elevation, outUp d3_YAxis tilted
   the same way, outSide their cross product; -1 when no setting in the range hits (reasoned: the names follow
   the use in am.c). */
int ai_SolveCannonAim(const D3VECTOR *from, const D3VECTOR *to, float *range,
                      float *outElev, float *outYaw, float *outSpeed,
                      D3VECTOR *outDir, D3VECTOR *outUp, D3VECTOR *outSide) {
  float g = ai_Gravity;
  float speedStep = ((range[1] - range[0]) * 0.5f);
  float angStep = (range[3] - range[2]) * 0.5f;
  D3VECTOR4 dir, hdir;
  float horiz, drop, s, c, h, t, err;
  float speed, ang;
  int sign = 0, i;

  dir.x = to->x - from->x;
  dir.y = to->y - from->y;
  dir.z = to->z - from->z;
  hdir.v.e[0] = dir.x;
  hdir.v.e[1] = 0.0f;
  hdir.v.e[2] = dir.z;
  horiz = (float)sqrt(dir.x * dir.x + dir.z * dir.z);
  d3_Normalize(&dir.v);
  d3_Normalize(&hdir.v);
  *outYaw = d3_VecAngle2(&d3_ZAxis.v, &dir.v);
  drop = (float)fabs(to->y - from->y) * ai_MeterPerInch;
  horiz = ai_MeterPerInch * horiz;
  if (from->y > to->y)
    sign = 1;
  else if (from->y < to->y)
    sign = -1;
  ang = range[3];
  speed = range[0];
  for (i = 0; i < 16; i++) {
    s = (float)sin(ang);
    c = (float)cos(ang);
    h = s * s * speed * speed / (g * 2.0f);
    t = 1.0f / g * s * speed;
    if (sign == 1) {
      h = h + drop;
      t = (float)sqrt((h * (1.0f / g) + h * (1.0f / g))) + t;
    } else if (sign == -1) {
      h = h - drop;
      t = (float)sqrt((h * (1.0f / g) + h * (1.0f / g))) + t;
    }
    err = t * c * speed - horiz;
    if (err > 2.5f) {
      if (speed > range[0]) {
        speed = speed - speedStep;
        speedStep = speedStep * 0.5f;
      } else if (ang > range[2]) {
        ang = ang - angStep;
        angStep = angStep * 0.5f;
      } else
        return -1;
    } else if (err < ai_AimErrLow) {
      if (ang < range[3]) {
        ang = ang + angStep;
        angStep = angStep * 0.5f;
      } else if (speed < range[1]) {
        speed = speed + speedStep;
        speedStep = speedStep * 0.5f;
      } else
        return -1;
    } else {
      *outSpeed = speed;
      *outElev = ang;
      outDir->x = hdir.x;
      outDir->y = c * hdir.y - s * hdir.z;
      outDir->z = s * hdir.y + c * hdir.z;
      outUp->x = d3_YAxis.x;
      outUp->y = d3_YAxis.y * c - d3_YAxis.z * s;
      outUp->z = d3_YAxis.z * c + d3_YAxis.y * s;
      outSide->x = outUp->z * outDir->y - outDir->z * outUp->y;
      outSide->y = outDir->z * outUp->x - outUp->z * outDir->x;
      outSide->z = outDir->x * outUp->y - outDir->y * outUp->x;
      return 0;
    }
  }
  return -1;
}
float ai_ShotDrag =
    1.5f; /* 0x62de58, the drag coefficient of a cannon ball (ai_StepShot) */
float ai_ShotHitHeight =
    98.4252014f; /* 0x62de5c, 2.5 m in inches: a ball within this height above the ground hits it (ai_ShotHitsGround) */
EFFECTREC ai_DefaultEffect = {
    {0.0f, 0.0f, 1.0f},
    {25.0f}}; /* 0x62de60, the default effect: the vector (0, 0, 1) and the scale 25.0 (0x62de6c) */
EFFECTSTATE
ai_EffectState; /* 0x6f3300 .. 0x6f34f0, the wind state ai_InitWind builds */
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 37's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after ai_SolveCannonAim, the unit's last
   function) are ours, the minimum that has the fitted key (96, 8):
   11 stores through p, 8 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_shot_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
}
#endif
