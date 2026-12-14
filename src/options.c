/* options: the functions 0x005d5c40..0x005d8080 of the original, split from menu
   unit 0x005d5c40..0x005d8080, named by guess; boundaries in decl/text.dcl */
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
#include "options.h"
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
#ifdef DCP_TARGET_tl
void d3_ApplyGraphicsOptions(unsigned char a, unsigned char b, unsigned char c, unsigned int size,
                             void (*progress)(int, int, int)); /* tl:0x4325a0, src/tl/d3_engine.c */
void d8_SetGamma(float *offset, float *gain, float *gamma);    /* tl:0x4194c0, d8_vesa.c */
#else
void d3_ApplyGraphicsOptions(unsigned char a, unsigned char b, unsigned char c,
                             unsigned char mode,
                             void (*progress)(int, int, int)); /* 0x43c4e0 */
#endif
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

/* dcp unit split: the definitions of menu the functions of options use */
int ai_MessageBox(intptr_t text, int flags);

/* 0x5d5c40, applies the graphics options to the scene: the shadow detail (ai_GfxShadowDetail) picks the
   character shadow flag ch_ShadowEnabled and the shadow texture size (0x20 / 0x40), a changed size resets / frees
   every shadow and updates the scene, the map's detail level is set (init_SetDetailLevel), the LOD handling
   (ai_GfxLodHandling) selects d3io_Lod.mode and reloads the meshes with the scene deselected, d3_ApplyGraphicsOptions gets
   the floor mipmapping (ai_GfxFloor), the texture scale (2 - ai_GfxTextureScale) and the changed flag, the fog scale follows ai_GfxFog
   while no building is shown, the bodies of the town scene's characters get the shadow bit (+0x211 bit 3),
   ch_SetLowPoly gets the character detail (ai_GfxCharDetail), the camera limit pair of the camera_limits byte
   (ai_GfxCameraLimits) is copied to sv_CameraHeightNear .. sv_CameraAngleFar, the game state re-places the
   camera, the mipmaps follow the floor setting and the scene is selected around the build-site check and the
   red lights */
#ifdef DCP_TARGET_tl
/* tl:0x5c3800, the TL's form: the shadow size goes to d3_ApplyGraphicsOptions (changed * size, which rebuilds
   the shadow maps there) instead of the object shadow reset here, and at the end the screen tuning (brightness,
   contrast, gamma: ai_ScreenTuning) is applied through d8_SetGamma. */
void ai_ApplyGfxOptions(void) {
  unsigned char level, changed;
  unsigned size;
  int lod, scene, i;
  CHARACTER *c;
  float offset[3], gain[3], gamma[3];
  float base;

  lod = 0;
  level = ai_GfxShadowDetail;
  changed = 0;
  size = d3s_TextureSizeVar;
  if (level == 0) {
    changed = 0;
    ch_ShadowEnabled = 1;
    size = 0x20;
  } else if (level == 1) {
    ch_ShadowEnabled = 1;
    size = 0x20;
    changed = 1;
  } else if (level == 2) {
    ch_ShadowEnabled = 0;
    size = 0x40;
    changed = 1;
  }
  init_SetDetailLevel(ai_MapRefs, 0);
  if (ai_GfxLodHandling == 0)
    lod = 2;
  else if (ai_GfxLodHandling == 1)
    lod = 4;
  if (lod != (int)d3io_Lod.all) {
    scene = d3_CurrentScene;
    d3io_Lod.all = lod;
    d3if_SelectScene(0, 0);
    d3_ReloadMeshes(0x40, 3, 0);
    d3if_SelectScene(scene, 0);
  }
  d3_ApplyGraphicsOptions(ai_GfxFloor, 0, 2 - ai_GfxTextureScale, changed * size, 0);
  if (ai_PlayerBuilding == 0 && ai_FallbackBuilding == 0)
    d3o_FogScale = 1.0 - ai_GfxFog.byte[0] * 0.01;
  for (i = 0; i < 0x300; i++) {
    c = ch_List[i];
    if (c != 0 && c->scene == d3_Scenes_afa5)
      c->obj->objectFlags =
          ((ch_ShadowEnabled << D3OF_SIMPLESHADOW_SH ^ c->obj->objectFlags) & D3OF_SIMPLESHADOW) ^
          c->obj->objectFlags;
  }
  ch_SetLowPoly(ai_GfxCharDetail);
  sv_CameraHeightNear = sv_CameraLimits[ai_GfxCameraLimits * 2];
  sv_CameraAngleNear = sv_CameraLimits[ai_GfxCameraLimits * 2 + 1];
  sv_CameraHeightFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 6];
  sv_CameraAngleFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 7];
  if (ai_GameState != 0)
    sv_PlaceCamera(sv_CameraAngleFactor);
  if (d3fl_Mips != (char)ai_GfxFloor)
    d3fl_SetMips(ai_GfxFloor);
  scene = d3_CurrentScene;
  d3if_SelectScene(0, 1);
  ai_CheckBuildSites();
  if (ai_GfxDetail == 0)
    d3_SetRLights(0);
  else
    d3_SetRLights(1);
  d3if_SelectScene(scene, 1);
  base = (ai_ScreenTuning[3] + 0.5f) * 0.5f;
  for (i = 0; i < 3; i++) {
    offset[i] = base + ai_ScreenTuning[i] - 0.5f;
    gain[i] = ai_ScreenTuning[7] * ai_ScreenTuning[4 + i];
    gamma[i] = ai_ScreenTuning[11] * ai_ScreenTuning[8 + i];
  }
  d8_SetGamma(offset, gain, gamma);
}
#else
void ai_ApplyGfxOptions(void) {
  unsigned char level, changed;
  unsigned size;
  int lod, scene, i;
  CHARACTER *c;

  lod = 0;
  level = ai_GfxShadowDetail;
  changed = 0;
  size = d3s_TextureSizeVar;
  if (level == 0) {
    changed = 0;
    ch_ShadowEnabled = 1;
    size = 0x20;
  } else if (level == 1) {
    ch_ShadowEnabled = 1;
    size = 0x20;
    changed = 1;
  } else if (level == 2) {
    ch_ShadowEnabled = 0;
    size = 0x40;
    changed = 1;
  }
  if (size != d3s_TextureSizeVar) {
    d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3s_ResetShadows);
    d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3s_FreeShadows);
    d3s_TextureSizeVar = size;
    if (size >= d3s_MaxTextureSz)
      d3s_TextureSizeVar = d3s_MaxTextureSz;
    d3_UpdateAll(0);
  }
  init_SetDetailLevel(ai_MapRefs, 0);
  if (ai_GfxLodHandling == 0)
    lod = 2;
  else if (ai_GfxLodHandling == 1)
    lod = 4;
  if (lod != (int)d3io_Lod.all) {
    scene = d3_CurrentScene;
    d3io_Lod.all = lod;
    d3if_SelectScene(0, 0);
    d3_ReloadMeshes(0x40, 3, 0);
    d3if_SelectScene(scene, 0);
  }
  d3_ApplyGraphicsOptions(ai_GfxFloor, 0, 2 - ai_GfxTextureScale, changed, 0);
  if (ai_PlayerBuilding == 0 && ai_FallbackBuilding == 0)
    d3o_FogScale = 1.0 - ai_GfxFog.byte[0] * 0.01;
  for (i = 0; i < 0x300; i++) {
    c = ch_List[i];
    if (c != 0 && c->scene == d3_Scenes_afa5)
      c->obj->objectFlags =
          ((ch_ShadowEnabled << D3OF_SIMPLESHADOW_SH ^ c->obj->objectFlags) & D3OF_SIMPLESHADOW) ^
          c->obj->objectFlags;
  }
  ch_SetLowPoly(ai_GfxCharDetail);
  sv_CameraHeightNear = sv_CameraLimits[ai_GfxCameraLimits * 2];
  sv_CameraAngleNear = sv_CameraLimits[ai_GfxCameraLimits * 2 + 1];
  sv_CameraHeightFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 6];
  sv_CameraAngleFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 7];
  if (ai_GameState != 0)
    sv_PlaceCamera(sv_CameraAngleFactor);
  if (d3fl_Mips != (char)ai_GfxFloor)
    d3fl_SetMips(ai_GfxFloor);
  scene = d3_CurrentScene;
  d3if_SelectScene(0, 1);
  ai_CheckBuildSites();
  if (ai_GfxDetail == 0)
    d3_SetRLights(0);
  else
    d3_SetRLights(1);
  d3if_SelectScene(scene, 1);
}
#endif
/* 0x5d5e90, applies the option values to the run time (117 B): the game speed factor cm_SpeedFactor
   from the "speed" option (ai_OptionSpeed * 0.00625 + 0.25; in a network game (ai_GameFlags & 4) from
   the shared speed level cm_SpeedLevel: (level * 0.25 + 0.5) * 0.8), the input base kb_SetBase
   (ai_OptionMouseSpeed - 0x40), the camera step ai_CameraStep = 100 - the low byte of the
   "camera_speed" option and di_SwapLR = 0. Called on every option apply, at the game start and by the
   speed keys (0x589cf0). */

void ai_ApplyOptions(void) {
  double speed;

  di_SwapLR = 0;
  if ((ai_GameFlags & 4) != 0)
    speed = ((double)(unsigned int)cm_SpeedLevel * 0.25 + 0.5) * 0.8;
  else
    speed = (float)ai_OptionSpeed * 0.00625f + 0.25;
  cm_SpeedFactor = (float)speed;
  kb_SetBase(ai_OptionMouseSpeed - 0x40);
  ai_CameraStep = 100 - (ai_OptionCameraSpeed);
}
/* 0x5d5f10, applies the sound option volumes to the mixer (192 B): the master volume scales the sound
   driver (sb_SetMasterVolume, sfx * master / 127) and the music volume (msx_SetVolume, msx * master /
   127); the ambient driver gets the sfx volume (msx_SetAmbVolume). snd_VoiceVolume = speech / 127 and
   snd_MusicVolume = the low byte of the msx_freq option * 0.25. Called on every option apply. */

void ai_ApplyVolumes(void) {
  float master;

  master = (float)ai_SoundOptions.masterVolume * (1.0f / 127.0f);
  sb_SetMasterVolume((int)((float)ai_SoundOptions.sfxVolume * master));
  msx_SetVolume((int)((float)ai_SoundOptions.msxVolume * master));
  msx_SetAmbVolume((int)((float)ai_SoundOptions.sfxVolume * master));
  snd_VoiceVolume = (float)ai_SoundOptions.voiceVolume * (1.0f / 127.0f);
  snd_MusicVolume = (float)(ai_SoundOptions.msxFreq & 0xff) * 0.25f;
}
#ifdef DCP_TARGET_tl
/* tl:0x5c3bb0 (TL only), the screen tuning screen "menu\options_advance_gfx", opened from the graphics options
   screen: twelve sliders of the view 1 for ai_ScreenTuning (brightness, contrast and gamma, each r, g, b with
   the labels txt 0x3fe5 .. 0x3fe7 and the overall value; the controls 0 .. 2 / 9, 3 .. 5 / 10, 6 .. 8 / 11).
   While the left button is down the slider values are previewed through d8_SetGamma; the first button of the
   row stores them (* 0.01) and writes the INI. ai_ApplyGfxOptions then applies the stored values (it also
   undoes the preview after a cancel). The heading is txt 0x3fe0 (no name in txt_views.h). */
void ai_OptionsTuningScreen(void) {
  unsigned mask;
  int form, apply, i;
  int ids[4];
  int okId, cancelId;
  int bright[4], contrast[4], gamma[4];
  float offset[3], gain[3], gam[3];

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_advance_gfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetForm(form, 2);
  io_PrintText((intptr_t)"$Z$[");
  io_PrintText(0x3fe0);
  io_PrintText((intptr_t)"$]");
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  bright[0] = d2_GetWinObj(form, 1, 0);
  bright[1] = d2_GetWinObj(form, 1, 1);
  bright[2] = d2_GetWinObj(form, 1, 2);
  bright[3] = d2_GetWinObj(form, 1, 9);
  contrast[0] = d2_GetWinObj(form, 1, 3);
  contrast[1] = d2_GetWinObj(form, 1, 4);
  contrast[2] = d2_GetWinObj(form, 1, 5);
  contrast[3] = d2_GetWinObj(form, 1, 10);
  gamma[0] = d2_GetWinObj(form, 1, 6);
  gamma[1] = d2_GetWinObj(form, 1, 7);
  gamma[2] = d2_GetWinObj(form, 1, 8);
  gamma[3] = d2_GetWinObj(form, 1, 11);
  for (i = 0; i < 3; i++) {
    d2_SetObjValue(bright[i], -50, 50, (int)(ai_ScreenTuning[i] * 100.0f));
    d2_SetSliderFlags(bright[i], 0x82);
    d2_SetLabel(bright[i], txt_Ptrs[0x3fe5 + i]);
    d2_SetObjValue(contrast[i], 0, 200, (int)(ai_ScreenTuning[4 + i] * 100.0f));
    d2_SetSliderFlags(contrast[i], 0x82);
    d2_SetLabel(contrast[i], txt_Ptrs[0x3fe5 + i]);
    d2_SetObjValue(gamma[i], 50, 600, (int)(ai_ScreenTuning[8 + i] * 100.0f));
    d2_SetSliderFlags(gamma[i], 0x82);
    d2_SetLabel(gamma[i], txt_Ptrs[0x3fe5 + i]);
  }
  d2_SetObjValue(bright[3], 0, 100, (int)(ai_ScreenTuning[3] * 100.0f));
  d2_SetObjValue(contrast[3], 0, 150, (int)(ai_ScreenTuning[7] * 100.0f));
  d2_SetObjValue(gamma[3], 0, 150, (int)(ai_ScreenTuning[11] * 100.0f));
  while (sv_RunFrame(ai_OptionsTuningScreen, mask) != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
    if (dm_L.ldown != 0) {
      for (i = 0; i < 3; i++) {
        offset[i] = (float)(d2_GetObjValue(bright[i]) + 50) * ((float)d2_GetObjValue(bright[3]) + 50.0f) *
                        0.0001f -
                    0.5f;
        gain[i] = (float)d2_GetObjValue(contrast[i]) * (float)d2_GetObjValue(contrast[3]) * 0.0001f;
        gam[i] = (float)d2_GetObjValue(gamma[i]) * (float)d2_GetObjValue(gamma[3]) * 0.0001f;
      }
      d8_SetGamma(offset, gain, gam);
    }
  }
  if (apply != 0) {
    for (i = 0; i < 3; i++) {
      ai_ScreenTuning[i] = d2_GetObjValue(bright[i]) * 0.01f;
      ai_ScreenTuning[4 + i] = d2_GetObjValue(contrast[i]) * 0.01f;
      ai_ScreenTuning[8 + i] = d2_GetObjValue(gamma[i]) * 0.01f;
    }
    ai_ScreenTuning[3] = d2_GetObjValue(bright[3]) * 0.01f;
    ai_ScreenTuning[7] = d2_GetObjValue(contrast[3]) * 0.01f;
    ai_ScreenTuning[11] = d2_GetObjValue(gamma[3]) * 0.01f;
    ai_SaveOptions();
  }
  ai_ApplyGfxOptions();
  d2_CloseView(form);
}
#endif
/* 0x5d5fd0, the graphics options screen "menu\options_gfx" 0x62daf8 (1454 B): opens the form, fills its nine controls
   of the view 1 (0 the resolution list, 1 .. 3 the detail / shadow / texture lists, 4 .. 6 the floor options, 7 the fog
   slider (shown as 100 - the stored fog), 8 the last list) from the option bytes (ai_GfxResolution, ai_GfxDetail,
   ai_GfxFloor, ai_GfxFog) with their labels and item lists, disables the resolution control while a game runs, and pumps the
   screen (sv_RunFrame, this function as the callback): a click or the right button pops it, the first button of the row
   (d2_PointerObj == ids[0]) applies. On apply it reads the controls back into the option bytes and writes the INI
   (ai_SaveOptions) and applies the gfx options (ai_ApplyGfxOptions); a changed resolution is stored, saved, flags the
   game for a restart (ai_LeaveGame 0, ai_GameOver 1, main_ScreenRestart 1) and reloads the options (ai_LoadOptions). Void; opened by the
   options menu 0x5d7770 and main.c.
   Text slots (txt_Ptrs 0x1c67 ..): the labels of the nine controls 0x1c67 .. 0x1c6f, the item lists 0x1c70 .. 0x1c75 and
   0x1c7b / 0x1c7c, the two buttons 0x1ca2 / 0x1ca3 (read off the original's loads, not named by the text files).
   @original without the 1024x768 mode the resolution default is dflt, never assigned: the original reads an
   uninitialised stack slot there. */

#ifdef DCP_TARGET_tl
/* tl:0x5c40b0, the TL's form: no check of the display modes (the resolution list always has three entries), the
   floor lod control is disabled, and a third button "Gamma" opens the screen tuning (ai_OptionsTuningScreen). */
void ai_OptionsGfxScreen(void) {
  unsigned mask;
  int form, apply;
  int res, obj1, obj2, obj3, obj4, obj5, obj6, obj8, obj7;
  int ids[4];
  int okId, cancelId, gammaId;

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_gfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 3);
  d2_SetForm(form, 1);
  res = d2_GetWinObj(form, 1, 0);
  obj1 = d2_GetWinObj(form, 1, 1);
  obj2 = d2_GetWinObj(form, 1, 2);
  obj3 = d2_GetWinObj(form, 1, 3);
  obj4 = d2_GetWinObj(form, 1, 4);
  obj5 = d2_GetWinObj(form, 1, 5);
  d2_EnableObject(obj3, 0);
  obj6 = d2_GetWinObj(form, 1, 6);
  obj7 = d2_GetWinObj(form, 1, 7);
  obj8 = d2_GetWinObj(form, 1, 8);
  d2_SetObjValue(res, 0, 2, ai_GfxResolution.word & 0xff);
  d2_SetSliderFlags(res, 0x82);
  d2_SetLabel(res, txt_Ptrs[TXT_OPTIONEN_GFX]);
  d2_SetList(res, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN_RES],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 2]);
  d2_SetObjValue(obj1, 0, 2, ai_GfxDetail);
  d2_SetSliderFlags(obj1, 0x82);
  d2_SetLabel(obj1, txt_Ptrs[TXT_OPTIONEN_GFX + 1]);
  d2_SetList(obj1, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj2, 0, 2, ai_GfxTextureScale);
  d2_SetSliderFlags(obj2, 0x82);
  d2_SetLabel(obj2, txt_Ptrs[TXT_OPTIONEN_GFX + 2]);
  d2_SetList(obj2, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj3, 0, 2, ai_GfxFloorLod);
  d2_SetSliderFlags(obj3, 0x82);
  d2_SetLabel(obj3, txt_Ptrs[TXT_OPTIONEN_GFX + 3]);
  d2_SetList(obj3, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj4, 0, 1, ai_GfxFloor);
  d2_SetSliderFlags(obj4, 0x82);
  d2_SetLabel(obj4, txt_Ptrs[TXT_OPTIONEN_GFX + 4]);
  d2_SetList(obj4, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(obj5, 0, 1, ai_GfxLodHandling);
  d2_SetSliderFlags(obj5, 0x82);
  d2_SetLabel(obj5, txt_Ptrs[TXT_OPTIONEN_GFX + 5]);
  d2_SetList(obj5, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj6, 0, 2, ai_GfxShadowDetail);
  d2_SetSliderFlags(obj6, 0x82);
  d2_SetLabel(obj6, txt_Ptrs[TXT_OPTIONEN_GFX + 6]);
  d2_SetList(obj6, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj7, 0x32, 100, 100 - (ai_GfxFog.word & 0xff));
  d2_SetSliderFlags(obj7, 0x882);
  d2_SetLabel(obj7, txt_Ptrs[TXT_OPTIONEN_GFX + 7]);
  d2_SetObjValue(obj8, 0, 2, ai_GfxCameraLimits);
  d2_SetSliderFlags(obj8, 0x82);
  d2_SetLabel(obj8, txt_Ptrs[TXT_OPTIONEN_GFX + 8]);
  d2_SetList(obj8, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  if (ai_GameState != 0)
    d2_EnableObject(res, 0);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 3, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1], "Gamma");
  gammaId = ids[2];
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsGfxScreen, mask) != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
      else if (d2_PointerObj == gammaId) {
        d2_SetViewEnabled(form, 0);
        ai_OptionsTuningScreen();
        d2_SetViewEnabled(form, 1);
        d2_EnableObject(obj3, 0);
        if (ai_GameState != 0)
          d2_EnableObject(res, 0);
      }
    }
  }
  if (apply != 0) {
    ai_GfxDetail = d2_GetObjValue(obj1);
    ai_GfxTextureScale = d2_GetObjValue(obj2);
    ai_GfxLodHandling = d2_GetObjValue(obj5);
    ai_GfxShadowDetail = d2_GetObjValue(obj6);
    ai_GfxFloor = d2_GetObjValue(obj4);
    ai_GfxCameraLimits = d2_GetObjValue(obj8);
    ai_GfxFloorLod = d2_GetObjValue(obj3);
    ai_GfxFog.byte[0] = 100 - d2_GetObjValue(obj7);
    ai_SaveOptions();
    ai_ApplyGfxOptions();
  }
  if (d2_GetObjValue(res) != (ai_GfxResolution.word & 0xff) && apply != 0) {
    ai_GfxResolution.byte[0] = d2_GetObjValue(res);
    ai_SaveOptions();
    ai_LeaveGame = 0;
    ai_GameOver = 1;
    main_ScreenRestart = 1;
    ai_LoadOptions();
  }
  d2_CloseView(form);
}
#else
void ai_OptionsGfxScreen(void) {
  unsigned mask;
  int form, apply, mode;
  int res, obj1, obj2, obj3, obj4, obj5, obj6, obj8, obj7;
  int ids[4];
  int okId, cancelId;
  int dflt;

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_gfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 3);
  d2_SetForm(form, 1);
  res = d2_GetWinObj(form, 1, 0);
  obj1 = d2_GetWinObj(form, 1, 1);
  obj2 = d2_GetWinObj(form, 1, 2);
  obj3 = d2_GetWinObj(form, 1, 3);
  obj4 = d2_GetWinObj(form, 1, 4);
  obj5 = d2_GetWinObj(form, 1, 5);
  obj6 = d2_GetWinObj(form, 1, 6);
  obj7 = d2_GetWinObj(form, 1, 7);
  obj8 = d2_GetWinObj(form, 1, 8);
  if (dd_Has1024x768 != 0)
    mode = 1;
  else
    mode = dflt;
  if (dd_Has1152x864 != 0)
    mode = 2;
  d2_SetObjValue(res, 0, mode, ai_GfxResolution.word & 0xff);
  d2_SetSliderFlags(res, 0x82);
  d2_SetLabel(res, txt_Ptrs[TXT_OPTIONEN_GFX]);
  d2_SetList(res, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN_RES],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 2]);
  d2_SetObjValue(obj1, 0, 2, ai_GfxDetail);
  d2_SetSliderFlags(obj1, 0x82);
  d2_SetLabel(obj1, txt_Ptrs[TXT_OPTIONEN_GFX + 1]);
  d2_SetList(obj1, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj2, 0, 2, ai_GfxTextureScale);
  d2_SetSliderFlags(obj2, 0x82);
  d2_SetLabel(obj2, txt_Ptrs[TXT_OPTIONEN_GFX + 2]);
  d2_SetList(obj2, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj3, 0, 2, ai_GfxFloorLod);
  d2_SetSliderFlags(obj3, 0x82);
  d2_SetLabel(obj3, txt_Ptrs[TXT_OPTIONEN_GFX + 3]);
  d2_SetList(obj3, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj4, 0, 1, ai_GfxFloor);
  d2_SetSliderFlags(obj4, 0x82);
  d2_SetLabel(obj4, txt_Ptrs[TXT_OPTIONEN_GFX + 4]);
  d2_SetList(obj4, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(obj5, 0, 1, ai_GfxLodHandling);
  d2_SetSliderFlags(obj5, 0x82);
  d2_SetLabel(obj5, txt_Ptrs[TXT_OPTIONEN_GFX + 5]);
  d2_SetList(obj5, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj6, 0, 2, ai_GfxShadowDetail);
  d2_SetSliderFlags(obj6, 0x82);
  d2_SetLabel(obj6, txt_Ptrs[TXT_OPTIONEN_GFX + 6]);
  d2_SetList(obj6, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj7, 0x32, 100, 100 - (ai_GfxFog.word & 0xff));
  d2_SetSliderFlags(obj7, 0x882);
  d2_SetLabel(obj7, txt_Ptrs[TXT_OPTIONEN_GFX + 7]);
  d2_SetObjValue(obj8, 0, 2, ai_GfxCameraLimits);
  d2_SetSliderFlags(obj8, 0x82);
  d2_SetLabel(obj8, txt_Ptrs[TXT_OPTIONEN_GFX + 8]);
  d2_SetList(obj8, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  if (ai_GameState != 0)
    d2_EnableObject(res, 0);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsGfxScreen, mask) != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
  }
  if (apply != 0) {
    ai_GfxDetail = d2_GetObjValue(obj1);
    ai_GfxTextureScale = d2_GetObjValue(obj2);
    ai_GfxLodHandling = d2_GetObjValue(obj5);
    ai_GfxShadowDetail = d2_GetObjValue(obj6);
    ai_GfxFloor = d2_GetObjValue(obj4);
    ai_GfxCameraLimits = d2_GetObjValue(obj8);
    ai_GfxFloorLod = d2_GetObjValue(obj3);
    ai_GfxFog.byte[0] = 100 - d2_GetObjValue(obj7);
    ai_SaveOptions();
    ai_ApplyGfxOptions();
  }
  if (d2_GetObjValue(res) != (ai_GfxResolution.word & 0xff) && apply != 0) {
    ai_GfxResolution.byte[0] = d2_GetObjValue(res);
    ai_SaveOptions();
    ai_LeaveGame = 0;
    ai_GameOver = 1;
    main_ScreenRestart = 1;
    ai_LoadOptions();
  }
  d2_CloseView(form);
}
#endif
/* 0x5d6580, the sound options screen "menu\options_sfx" 0x62db1c (974 B): the same window family as
   0x5d5fd0. Fills five controls of the view 1 from ai_SoundOptions: four volume sliders (0 .. 0x7f: master, sfx, msx,
   speech) and the msx_freq list (5 items), then pumps the screen (sv_RunFrame, this function as the callback): a click or the
   right button pops it, the first button of the row applies. While the left button is down on a volume slider the new
   values are previewed live (sb_SetMasterVolume of sfx * master / 100, msx_SetVolume of msx * master / 100; master is the
   slider * 0.01) and the first press on the sfx slider plays the sample "NeuesUpgrade_s" 0x62db0c of the system bank
   (once per visit). On apply the five controls are read back into ai_SoundOptions, the INI is written (ai_SaveOptions)
   and the volumes applied (ai_ApplyVolumes). Void; opened by the options menu 0x5d7770.
   Text slots (txt_Ptrs): the labels 0x1c91 .. 0x1c95, the msx_freq items 0x1c87 .. 0x1c8b, the buttons 0x1ca2 / 0x1ca3. */

void ai_OptionsSfxScreen(void) {
  unsigned mask;
  int form, apply, sample;
  int master, sfx, msx, speech, freq;
  int ids[2];
  int okId, cancelId;
  float fMaster, fSfx, fMsx;

  apply = 0;
  sample = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_sfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 4);
  d2_SetForm(form, 1);
  master = d2_GetWinObj(form, 1, 0);
  sfx = d2_GetWinObj(form, 1, 1);
  msx = d2_GetWinObj(form, 1, 2);
  speech = d2_GetWinObj(form, 1, 3);
  freq = d2_GetWinObj(form, 1, 4);
  d2_SetObjValue(master, 0, 0x7f, ai_SoundOptions.masterVolume);
  d2_SetSliderFlags(master, 0x882);
  d2_SetLabel(master, txt_Ptrs[TXT_OPTIONEN_SFX]);
  d2_SetObjValue(sfx, 0, 0x7f, ai_SoundOptions.sfxVolume);
  d2_SetSliderFlags(sfx, 0x882);
  d2_SetLabel(sfx, txt_Ptrs[TXT_OPTIONEN_SFX + 1]);
  d2_SetObjValue(msx, 0, 0x7f, ai_SoundOptions.msxVolume);
  d2_SetSliderFlags(msx, 0x882);
  d2_SetLabel(msx, txt_Ptrs[TXT_OPTIONEN_SFX + 2]);
  d2_SetObjValue(speech, 0, 0x7f, ai_SoundOptions.voiceVolume);
  d2_SetSliderFlags(speech, 0x882);
  d2_SetLabel(speech, txt_Ptrs[TXT_OPTIONEN_SFX + 3]);
  d2_SetObjValue(freq, 0, 4, ai_SoundOptions.msxFreq & 0xff);
  d2_SetSliderFlags(freq, 0x82);
  d2_SetLabel(freq, txt_Ptrs[TXT_OPTIONEN_SFX + 4]);
  d2_SetList(freq, 5, txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 2],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 3],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 4]);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsSfxScreen, mask) != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
    if (dm_L.ldown != 0 && (d2_PointerObj == master || d2_PointerObj == sfx ||
                            d2_PointerObj == msx || d2_PointerObj == speech)) {
      fMaster = (float)d2_GetObjValue(master) * 0.01f;
      fSfx = (float)d2_GetObjValue(sfx);
      fMsx = (float)d2_GetObjValue(msx);
      sb_SetMasterVolume((int)(fSfx * fMaster));
      msx_SetVolume((int)(fMsx * fMaster));
      if (d2_PointerObj == sfx && sample == 0)
        sample = (int)sb_PlaySample(snd_SystemBank, "NeuesUpgrade_s", 1, 0x3f,
                                    0x7f, 0, 0);
    }
  }
  if (apply != 0) {
    ai_SoundOptions.masterVolume = d2_GetObjValue(master);
    ai_SoundOptions.sfxVolume = d2_GetObjValue(sfx);
    ai_SoundOptions.msxVolume = d2_GetObjValue(msx);
    ai_SoundOptions.voiceVolume = d2_GetObjValue(speech);
    ai_SoundOptions.msxFreqByte[0] = d2_GetObjValue(freq);
    ai_SaveOptions();
    ai_ApplyVolumes();
  }
  d2_CloseView(form);
}
/* 0x5d6950, the game options screen "menu\options_game" 0x62db30 (1514 B): the same window family as 0x5d5fd0. Fills
   eleven controls of the view 1: four sliders (the game speed ai_OptionSpeed 0 .. 0xa0, the mouse speed 0 .. 0x1f4, the scroll
   speed 0 .. 100, the camera speed byte 0 .. 100) and seven two-state / list options from ai_GameSwitches (bytes 0, 2, 3), ai_GamePanel
   (the panel list 0 .. 4, bytes 1 and 3) and ai_OptionPanelHelp; the switch byte 0 and the panel byte 1 are shown disabled. Pumps
   the screen (sv_RunFrame, this function as the callback): a click or the right button pops it, the first button of the row applies.
   On apply the controls are read back into the option globals (switch byte 0 is cleared, its control is not read) and, when the
   panel list changed, the stored panel is updated, the view is disabled and, while a game runs, the screen is rebuilt
   (sv_DestroyScreen, sv_BuildScreenLayout of sv_PanelImage, the fade ai_LeaveGameScreen, sv_ScreenDirty = 1); then the INI is
   written (ai_SaveOptions) and the speed factor applied (ai_ApplyOptions). Void; opened by the options menu 0x5d7770 and main.c.
   Text slots (txt_Ptrs): the labels 0x1c96 .. 0x1ca1 (0x1c9f unused), the two-state items 0x1c7b / 0x1c7c, the panel items
   0x1c76 .. 0x1c7a, the buttons 0x1ca2 / 0x1ca3. */

void ai_OptionsGameScreen(void) {
  unsigned mask;
  int form, apply;
  int ids[2];
  int okId, cancelId;
  int speed, mouse, scroll, camera, sw0, sw2, sw3, panel, panel1, help, panel3;

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_game");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 2);
  d2_SetForm(form, 1);
  speed = d2_GetWinObj(form, 1, 0);
  mouse = d2_GetWinObj(form, 1, 1);
  scroll = d2_GetWinObj(form, 1, 2);
  camera = d2_GetWinObj(form, 1, 3);
  sw0 = d2_GetWinObj(form, 1, 4);
  sw2 = d2_GetWinObj(form, 1, 5);
  sw3 = d2_GetWinObj(form, 1, 6);
  panel = d2_GetWinObj(form, 1, 9);
  panel1 = d2_GetWinObj(form, 1, 10);
  panel3 = d2_GetWinObj(form, 1, 11);
  help = d2_GetWinObj(form, 1, 12);
  d2_SetObjValue(speed, 0, 0xa0, ai_OptionSpeed);
  d2_SetSliderFlags(speed, 0x882);
  d2_SetLabel(speed, txt_Ptrs[TXT_OPTIONEN_GAME]);
  d2_SetObjValue(mouse, 0, 0x1f4, ai_OptionMouseSpeed);
  d2_SetSliderFlags(mouse, 0x882);
  d2_SetLabel(mouse, txt_Ptrs[TXT_OPTIONEN_GAME + 1]);
  d2_SetObjValue(scroll, 0, 100, ai_OptionScrollSpeed);
  d2_SetSliderFlags(scroll, 0x882);
  d2_SetLabel(scroll, txt_Ptrs[TXT_OPTIONEN_GAME + 2]);
  d2_SetObjValue(camera, 0, 100, ai_OptionCameraSpeed);
  d2_SetSliderFlags(camera, 0x882);
  d2_SetLabel(camera, txt_Ptrs[TXT_OPTIONEN_GAME + 3]);
  d2_SetObjValue(sw0, 0, 1, ai_GameSwitches.word & 0xff);
  d2_SetSliderFlags(sw0, 0x82);
  d2_SetLabel(sw0, txt_Ptrs[TXT_OPTIONEN_GAME + 4]);
  d2_SetList(sw0, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_EnableObject(sw0, 0);
  d2_SetObjValue(sw2, 0, 1, ai_GameSwitches.byte[2]);
  d2_SetSliderFlags(sw2, 0x82);
  d2_SetLabel(sw2, txt_Ptrs[TXT_OPTIONEN_GAME + 5]);
  d2_SetList(sw2, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(sw3, 0, 1, ai_GameSwitches.byte[3]);
  d2_SetSliderFlags(sw3, 0x82);
  d2_SetLabel(sw3, txt_Ptrs[TXT_OPTIONEN_GAME + 6]);
  d2_SetList(sw3, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(panel, 0, 4, ai_GamePanel.word & 0xff);
  d2_SetSliderFlags(panel, 0x82);
  d2_SetLabel(panel, txt_Ptrs[TXT_OPTIONEN_GAME + 7]);
  d2_SetList(panel, 5, txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 2],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 3],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 4]);
  d2_SetObjValue(panel1, 0, 1, ai_GamePanel.byte[1]);
  d2_SetSliderFlags(panel1, 0x82);
  d2_SetLabel(panel1, txt_Ptrs[TXT_OPTIONEN_GAME + 8]);
  d2_SetList(panel1, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_EnableObject(panel1, 0);
  d2_SetObjValue(help, 0, 1, ai_OptionPanelHelp.word & 0xff);
  d2_SetSliderFlags(help, 0x82);
  d2_SetLabel(help, txt_Ptrs[TXT_OPTIONEN_GAME + 11]);
  d2_SetList(help, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(panel3, 0, 1, ai_GamePanel.byte[3]);
  d2_SetSliderFlags(panel3, 0x82);
  d2_SetLabel(panel3, txt_Ptrs[TXT_OPTIONEN_GAME + 10]);
  d2_SetList(panel3, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsGameScreen, mask) != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (d2_ClickId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
  }
  if (apply != 0) {
    ai_OptionSpeed = d2_GetObjValue(speed);
    ai_OptionCameraSpeed = d2_GetObjValue(camera);
    ai_OptionMouseSpeed = d2_GetObjValue(mouse);
    ai_OptionScrollSpeed = d2_GetObjValue(scroll);
    ai_GameSwitches.byte[0] = 0;
    ai_GameSwitches.byte[2] = d2_GetObjValue(sw2);
    ai_GameSwitches.byte[3] = d2_GetObjValue(sw3);
    ai_GamePanel.byte[1] = d2_GetObjValue(panel1);
    ai_GamePanel.byte[3] = d2_GetObjValue(panel3);
    ai_OptionPanelHelp.byte[0] = d2_GetObjValue(help);
    if (d2_GetObjValue(panel) != (ai_GamePanel.word & 0xff)) {
      ai_GamePanel.byte[0] = d2_GetObjValue(panel);
      d2_SetViewEnabled(form, 0);
      if (ai_GameState != 0) {
        sv_DestroyScreen();
        sv_BuildScreenLayout(sv_PanelImage());
        ai_LeaveGameScreen();
        sv_ScreenDirty = 1;
      }
    }
    ai_SaveOptions();
    ai_ApplyOptions();
  }
  d2_CloseView(form);
}

/* d2.h's D2SURF (the 0x40-byte screen surface): the two fields the screen shot reads. Type debt: d2.c
   defines d2_ScreenSurf as void * (D2SURF itself is in d2_types.h). */
extern D2SURF *d2_ScreenSurf; /* 0x6ed924, d2.h */
int d2_LockSurface(
    D2SURF *surf); /* 0x479020, d2.h: locks the surface (pixels in bits) */
int d2_UnlockSurface(D2SURF *surf);   /* 0x4790e0, d2.h */

/* cm.h's save-request state (the 0x0f the network message carries) and the acknowledgement slots. */
extern int
    cm_RequestedSaveSlot; /* 0x6f25c8, cm.h: the save slot the request asked for */
extern char cm_RequestedSaveName
    []; /* 0x6f25d0, cm.h: the save name the request carried */
extern int cm_SaveAcks
    []
    [2]; /* 0x76fa20, cm.h: 8 slots; [0] = the player's netId, [1] = the
            save name hash, -1 when empty (message 0x10 fills the first free) */

/* 0x5d6f40, creates one menu button of an options dialog (84 B): a control of the dialog (picture
   0xbf, the caption texts text1 / text2) at x 0x20 and the row's y, centred (d2_Objs_ptr[id].centred,
   d2_SetObjWidth re-centres it on the 300 width). The twin of main_MenuButton (row stride 0x2b).
   Returns the control id. */
int ai_MenuButton(int row, char *text, int win) {
  int id;

  id = d2_WinCreateSlider(0x20, row * 0x2e + 10, 0xbf, text, win);
  d2_Objs_ptr[id].centred = 1;
  d2_SetObjWidth(id, 300);
  return id;
}
/* 0x5d6fa0, the black fade in of a screen change (259 B): d2_StartFade (0, 0, screen width
   0xfb9072, height 0xfb9070, "BLACK" 0x5fea38, 0x1e, 1) runs until the fade record's flags byte has bit 2,
   pumping sv_RunFrame with the frame flags 0x760638 & ~0x2000 | 0x100000. Then the dirty-guard rectangle
   0xfb9060 .. 0xfb906c takes the current screen size (right = top = 0, so every d2_AddDirty test hits and
   the game screen redraws fully), 0x760638 = 0x24087, and the engine is reset
   (sv_DisableVisibleWidgets (1), d2_ClearScreen, d2_ShowPicture (0x794), d2_ReleaseFade (fade),
   sv_SetPanelEnabled (0)) and a second black fade (0x32, 10) is started as the new screen's black cover. */

void ai_LeaveGameScreen(void) {
  D2FADE *fade;
  int flags;
  int w, h;

  flags = (sv_FrameMask & ~0x2000) | 0x100000;
  fade = d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x1e, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, flags);
  }
  d2_rRectDirty.right = 0;
  w = d2_ScreenWidth;
  d2_rRectDirty.left = w;
  d2_rRectDirty.top = 0;
  h = d2_ScreenHVar;
  d2_rRectDirty.bottom = h;
  sv_FrameMask = 0x24087;
  sv_DisableVisibleWidgets(1);
  d2_ClearScreen();
  d2_ShowPicture(0x794);
  d2_ReleaseFade(fade);
  sv_SetPanelEnabled(0);
  d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x32, 10);
}
/* 0x5d7080, the black fade out back to the game (222 B), the twin of 0x5d6fa0: d2_StartFade
   (0, 0, width, height, "BLACK", 0x1e, 1) runs until bit 2, pumping sv_RunFrame (0, 0x24087). When the
   game is not over (ai_GameOver 0x6f259c == 0) the dirty-guard rectangle 0xfb9060 .. 0xfb906c is restored
   from sv_ViewRectLeft .. sv_ViewRectBottom 0x6248a4 .. 0x6248b0, the engine resumes
   (d2_ClearScreen, sv_SetPanelEnabled (1), sv_RedrawScreen, sv_DisableVisibleWidgets (0),
   d2_ReleaseFade, then the black cover d2_StartFade (.., 0x32, 10)); when the game is over only
   d2_ClearScreen / d2_ReleaseFade run and ai_FrameWait 0x6f22bc = 3 keeps the frame for 3 more rounds. */

void ai_ResumeGameScreen(void) {
  D2FADE *fade;

  fade = d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x1e, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, 0x24087);
  }
  if (ai_GameOver != 0) {
    d2_ClearScreen();
    d2_ReleaseFade(fade);
    ai_FrameWait = 3;
    return;
  }
  d2_rRectDirty.right = sv_ViewRectRight;
  d2_rRectDirty.left = sv_ViewRectLeft;
  d2_rRectDirty.top = sv_ViewRectTop;
  d2_rRectDirty.bottom = sv_ViewRectBottom;
  d2_ClearScreen();
  sv_SetPanelEnabled(1);
  sv_RedrawScreen();
  sv_DisableVisibleWidgets(0);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x32, 10);
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between ai_ResumeGameScreen and ai_Screenshot) are ours, the
   minimum that has the fitted key (384, 18): 62 stores through p, 18 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_options_1(int *p, int a) {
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
  p[54] = a;
  p[55] = a;
  p[56] = a;
  p[57] = a;
  p[58] = a;
  p[59] = a;
  p[60] = a;
  p[61] = a;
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
}
#endif
/* 0x5d7160, the screenshot into the small screen image ai_ScrImage_arr (690 B): locks the screen
   surface (d2_ScreenSurf), samples its pixels (+0x1c, pitch +0x10) into a 0x25800 byte 16-bit buffer
   (mem_Alloc "!f3:ScreenShot") at the scale 0.003125 per source pixel - the original keeps one float
   step, width * 0.003125, and advances it over the 0x140 columns and the 0xf0 rows with an x / y
   accumulator (the row and column are the float -> int converts 0x5de518). Then surf_ScaleBlit
   0x420140 shrinks the buffer into the 0x78 x 0xa0 image ai_ScrImage_arr 0x766320 (pitch 0x140; the
   source desc carries the display masks dd_dwRMask / ddvesa_MaskG / dd_BMaskVar, both descs are 16 bpp) and the
   buffer is freed. Void; when the surface does not lock it returns early. */

#ifdef DCP_TARGET_tl
struct D2SURF *d2_MakeSurface(struct D2SURF *desc, int flags); /* tl:0x468e70, surface.c */
int d2_FreeSurface(struct D2SURF *s);                          /* tl:0x468330, d2.c */
void d2_BlitPart(int sx, int sy, int w, int h, struct D2SURF *src, int x, int y,
                 struct D2SURF *dst); /* tl:0x4689d0 */
long __stdcall D3DXLoadSurfaceFromSurface(void *dst, void *dstPal, const RECT *dstRect, void *src, void *srcPal,
                                          const RECT *srcRect, unsigned long filter,
                                          unsigned long colorKey); /* tl:0x5d919c, d3dx8 */
extern struct {
  unsigned int width, height, refresh;
  int format;
} d8_DisplayMode; /* tl:0x1473760, a D3DDISPLAYMODE (d8_vesa.h; this unit is without <d3d8.h>) */
/* tl:0x5c5270, the TL's form: the screen is copied into a surface of the display format, its middle (the
   bands of 0x40 lines at the top and bottom and 0xa0 columns at the right left out) scaled into a 0xa0 x 0x78
   R5G6B5 surface by D3DXLoadSurfaceFromSurface (triangle filter), and that copied into ai_ScrImage_arr. */
void ai_Screenshot(void) {
  D2SURF desc;
  RECT src, dst;
  D2SURF *shot, *screen;
  int i, x, y;

  memset(&desc, 0, sizeof(desc));
  desc.w = 0xa0;
  desc.h = 0x78;
  desc.format = 0x17; /* D3DFMT_R5G6B5 */
  shot = d2_MakeSurface(&desc, 0);
  memset(&desc, 0, sizeof(desc));
  desc.w = d2_ScreenWidth;
  desc.h = d2_ScreenHVar;
  desc.format = d8_DisplayMode.format;
  screen = d2_MakeSurface(&desc, 0);
  src.left = 0;
  src.top = 0x40;
  src.right = d2_ScreenWidth - 0xa0;
  src.bottom = d2_ScreenHVar - 0x40;
  dst.left = 0;
  dst.right = 0xa0;
  dst.top = 0;
  dst.bottom = 0x78;
  d2_BlitPart(0, 0, d2_ScreenWidth, d2_ScreenHVar, d2_ScreenSurf, 0, 0, screen);
  D3DXLoadSurfaceFromSurface(shot->surf, 0, &dst, screen->surf, 0, &src, 4, 0xff000000);
  d2_LockSurface(shot);
  i = 0;
  for (y = 0; y < 0x78; y++)
    for (x = 0; x < 0xa0; x++)
      ai_ScrImage_arr[i++] = shot->bits[y * shot->pitch + x];
  d2_UnlockSurface(shot);
  d2_FreeSurface(shot);
  d2_FreeSurface(screen);
}
#else
void ai_Screenshot(void) {
  DDSURFACEDESC2 src, dst;
  unsigned short *buf;
  float step, xf;
  int i = 0, x, y;
  float yf = 0.0f;

  step = (float)d2_ScreenWidth * 0.003125f;
  if (d2_LockSurface(d2_ScreenSurf) == 0)
    return;
  buf = mem_Alloc(0x25800, "!f3:ScreenShot");
  for (y = 0xf0; y != 0; y--) {
    int row;

    xf = 0.0f;
    row = (int)yf * d2_ScreenSurf->pitch;
    for (x = 0x140; x != 0; x--) {
      int col = (int)xf;
      xf += step;
      buf[i++] = d2_ScreenSurf->bits[col + row];
    }
    yf += step;
  }
  d2_UnlockSurface(d2_ScreenSurf);
  D3_ZERO(&src, sizeof(src));
  src.dwSize = sizeof(src);
  src.dwWidth = 0x140;
  src.dwHeight = 0xf0;
  src.lPitch = 0x280; /* 0x140 pixels of 16 bits */
  src.lpSurface = buf;
  src.ddpfPixelFormat.dwRBitMask = dd_dwRMask;
  src.ddpfPixelFormat.dwGBitMask = ddvesa_MaskG;
  src.ddpfPixelFormat.dwBBitMask = dd_BMaskVar;
  src.ddpfPixelFormat.dwRGBBitCount = 0x10;
  D3_ZERO(&dst, sizeof(dst));
  dst.dwSize = sizeof(dst);
  dst.dwWidth = 0xa0;
  dst.dwHeight = 0x78;
  dst.lPitch = 0x140; /* 0xa0 pixels of 16 bits */
  dst.lpSurface = ai_ScrImage_arr;
  dst.ddpfPixelFormat.dwRGBBitCount = 0x10;
  surf_ScaleBlit(&dst, &src);
  mem_Free(buf);
}
#endif
/* 0x5d7320, loads the loading screen image (275 B): opens path (vfs_Tfopen, "rb", vfs_Root), reads
   0xe100 bytes (ls_Read 0x51c920, 0x78 x 0xa0 RGB triples) and converts them to the 16-bit pixels of
   ai_ScrImage_arr 0x766320 (dd_RGB, the pixel index runs across both loops), then frees the buffer and
   closes. Returns nothing (the original returns no value; the callers ignore it). */

void ai_LoadScreenImage(char *path) {
  unsigned char *buf;
  VFSFILE *h;
  int i = 0, x, y;

  h = vfs_Tfopen(path, "rb", vfs_Root);
  if (h == 0)
    return;
  buf = (unsigned char *)mem_Alloc(0xe100, "ls:tmp");
  ls_Read(buf, 0xe100, 1, h);
  for (y = 0; y < 0x78; y++) {
    for (x = 0; x < 0xa0; x++) {
      ai_ScrImage_arr[i] = dd_RGB(buf[i * 3], buf[i * 3 + 1], buf[i * 3 + 2]);
      i++;
    }
  }
  if (buf != 0)
    mem_Free(buf);
  vfs_fclose(h);
}
/* 0x5d73e0, is there a character that can be quicksaved (78 B): 0 -> no game (ai_GameState 0x6f25ac
   == 0); otherwise walks the character records (ai_Chars + 2, stride 0x21c) for a living player (kind
   6 / 7) that belongs to a scene party (partyId != -1); 0 if found, 1 when the walk passes
   the last record (its kind byte at 0x7d5f82) */

int ai_HasQuicksavePlayer(void) {
  AICHAR *p;
  int r;

  r = 1;
  if (ai_GameState == 0)
    r = 0;
  else {
    p = ai_Chars;
    do {
      if (p->health > 0 && (p->kind == 6 || p->kind == 7) && p->partyId != -1)
        return 0;
      p++;
    } while ((intptr_t)&p->kind < (intptr_t)&ai_Chars[0x300].kind);
  }
  return r;
}
/* 0x5d7430, the quicksave: in a normal game (ai_GameFlags bit 2 clear, bit 7 clear) it shows the
   "Quicksave" status text (sv_SetStatusText 0x52e330), pumps one frame (sv_RunFrame 0x5309a0 (0,
   0x657c7)), takes the screenshot (ai_Screenshot 0x5d7160), sets the save slot (ls_SaveSlot = 1),
   writes the save (ls_SaveGame 0x5190b0: "Gamedata\Saves\Quicksave.SAV" 0x62db54, "Quicksave"
   0x62db74, 1) and clears the status text ("" 0x631090). In a network game (bit 2): without
   bit 4 it shows TXT_OPTIONEN_NETZWERK_STATUS_SERVER_ONLY; when ai_HasQuicksavePlayer finds no saveable player it
   shows TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE; otherwise it sends the 0xf request (CMQUICKSAVE: slot 1, name
   "QUICKSAVE" 0x624528) through cm_SendExSysMessage, then waits for the message slot to change
   (cm_GetSlotState) while pumping the net (sv_PumpNet 0x52fe00). Void; the callers ignore the result. */

void ai_Quicksave(void) {
  CMQUICKSAVE rec;
  char flags;
  int msg;
  int r;

  flags = ai_GameFlags;
  if ((flags & 4) != 0) {
    if ((flags & 0x10) == 0) {
      sv_SetStatusText(txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SERVER_ONLY]);
      return;
    }
    if (ai_HasQuicksavePlayer() == 0) {
      sv_SetStatusText(txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE]);
      return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.slot = 1;
    strcpy(rec.name, "QUICKSAVE");
    msg = cm_SendExSysMessage(0xf, &rec);
    r = cm_GetSlotState(msg);
    if (r == 0) {
      do {
        sv_PumpNet();
        r = cm_GetSlotState(msg);
      } while (r == 0);
    }
    return;
  }
  if ((flags & 0x80) != 0)
    return;
  sv_SetStatusText("Quicksave");
  sv_RunFrame(0, 0x657c7);
  ai_Screenshot();
  ls_SaveSlot = 1;
  ls_SaveGame("Gamedata\\Saves\\Quicksave.SAV", "Quicksave", 1);
  sv_SetStatusText("");
  return;
}
/* 0x5d7530, saves a network game (0x237 B): saveName is the file name under Gamedata/network, name the
   save name recorded in the header. sv_FrameMask gets 0x20000 and the 8 acknowledgement slots cm_SaveAcks
   are cleared; only in a network game (ai_GameFlags bit 2): the other players are told the status text
   TXT_OPTIONEN_NETZWERK_STATUS_SAVE (sv_BroadcastText), the player count (kind 6 / 7 records with an id) goes into
   ai_NumPlayers, name into ls_stPathSave, ls_SaveSlot takes the requested slot cm_RequestedSaveSlot, the
   standard city screen is shown, then a .SAV file is created with the save header (flag 5) and read back
   to hash the header's 0x78 bytes (util_Hash). The hash and the local player's netId (ai_Chars) go into
   the 0x7c-byte system message 0x10, which the peers acknowledge by filling cm_SaveAcks; the function
   pumps the network until as many slots are filled as there are players, then writes the .SRV (flag 6)
   and .SAV (flag 5) saves (ls_SaveGame) and clears the status line. Void; outside a network game it only
   clears the slots. */

void ai_SaveNetworkGame(char *saveName, char *name) {
  char path[MAX_PATH];
  LSHDR hdr;
  int rec[0x1f];
  VFSFILE *h;
  unsigned int hash = 0;
  AICHAR *c;
  int i, n;

  sv_FrameMask |= 0x20000;
  for (i = 0; i < 8; i++)
    cm_SaveAcks[i][0] = -1;
  if ((ai_GameFlags & 4) == 0)
    return;
  sv_BroadcastText(sv_FrameMask, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SAVE]);
  ai_NumPlayers = 0;
  for (i = 0; i < 768; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && (c->kind == 6 || c->kind == 7))
      ai_NumPlayers++;
  }
  strcpy(ls_stPathSave.path, name);
  ls_SaveSlot = cm_RequestedSaveSlot;
  ai_LoadScreenImage("Gamedata/cities/standard.scr");
  sprintf(path, "Gamedata\\network\\%s.SAV", saveName);
  h = vfs_Tfopen(path, "wb", vfs_Root);
  if (h != 0) {
    ls_WriteSaveHeader(h, 5);
    vfs_fclose(h);
  }
  h = vfs_Tfopen(path, "rb", vfs_Root);
  if (h != 0) {
    ls_ReadSaveHeader(h, &hdr);
    hash = util_Hash((unsigned char *)&hdr, 0x78);
    vfs_fclose(h);
  }
  memset(rec, 0, sizeof(rec));
  rec[0] = ai_Chars[ai_PlayerId].netId;
  rec[1] = hash;
  cm_SendExSysMessage(0x10, rec);
  if (ai_NumPlayers > 0) {
    do {
      n = 0;
      for (i = 0; i < 8; i++)
        if (cm_SaveAcks[i][0] != -1)
          n++;
      sv_PumpNet();
    } while (n < ai_NumPlayers);
  }
  sv_BroadcastText(sv_FrameMask, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SAVE]);
  sprintf(path, "Gamedata\\network\\%s.SRV", saveName);
  ls_SaveGame(path, name, 6);
  sprintf(path, "Gamedata\\network\\%s.SAV", saveName);
  ls_SaveGame(path, name, 5);
  sv_SetStatusText("");
}

/* the callees of the front-end stretch (their units' headers are not included here, so their
   prototypes are repeated as the definitions spell them; the building pointers are this TU's ints) */
struct AIBLD;
struct AIOBJ;
void ai_TradeSearchWindow(
    struct AIBLD *bld,
    struct AIOBJ *room); /* 0x595480, lc.c: "HANDEL\HANDEL_SUCHEN" */
int d2_RemoveWindow();

/* 0x5d7770, the options menu screen (1112 B): param none, void. The game screen 0x5d7160 is copied
   into the local 0x2580-dword image, the screen fades black (0x5d6fa0), the window "menu\options"
   0x62dbb8 (0x4741f0 / 0x475870 (1) / 0x475850 (2) / d2_SetForm (0)) with the screen 0x52ea30
   (0x6ed938) and 0x520f20 is shown and the seven buttons are built by 0x5d6f40 (the texts 0x1441330
   .. 0x1441348, the font 0x6ed938): ids 0 / 1 (load / save: 0x475e40 off in a network game), 2 (leave
   the game, confirmed in the 0x200-byte text buffer), 3 (graphics options 0x5d5fd0), 4 (sound options
   0x5d6580), 5 (game options 0x5d6950) and 7 (back), then the radio group 0x46c490 (7, id0, id1, id2,
   id3, id4, id5, id7), 0x423a50 (0) and the frame flags 0x6f0b60 saved / cleared, 0x4c3140. The pump
   0x5309a0 (0x5d7770, 0x24087) loops: d2_MenuNavigate (group); a pending screen 0x6f22a0 = 1 on
   0x14673a0 / 0x1468410; a click 0x5fe710: id0 -> 0x475590 (wnd, 0), 0x5d4080 () -> the game start
   (0x6f25a0 = 0x6f259c = 1, 0x52fb50 (0x53bb20)); id1 -> 0x5d4920 / 0x5d45d0 (the image); id5 ->
   0x5d6950; id2 -> the confirmation text 0x5176d0 (id 0x1ca4) + the box 0x5d3810 -> 0x4c3f90 /
   0x4c3ae0 wait, 0x6f259c = 1, 0x52fb50; id3 -> 0x5d5fd0; id4 -> 0x5d6580; id7 -> 0x6f22a0 = 1.
   The click chain order is id0, id1, id5, id2, id3, id4, id7 (the original's compare order, not the
   creation order). On a zero pump: 0x5d7080 (fade out), 0x6333e0 = 0, 0x6f25ae = 0, d2_RadioClear,
   d2_CloseView, the ambient volume restored from the sfx option byte, 0x6f0b60 restored, 0x4c30e0,
   and with the sign bit of the game flags set and no game end (0x6f259c) 0x576030 (tail call). */
void ai_OptionsMenu(void) {
  int image[0x2580];
  char text[0x200];
  int wnd, group, pump;
  int id0, id1, id2, id3, id4, id5, id7;
  int saved;
  int click;

  ai_Screenshot();
  memcpy(image, ai_ScrImage_arr, sizeof(image));
  ai_LeaveGameScreen();
  wnd = d2_OpenForm(0, 0, "menu\\options");
  sv_SetScreenCenter(0x24087);
  d2_PlaceViewWindows(wnd, 1);
  d2_PlaceMainWindow(wnd, 2);
  d2_SetForm(wnd, 0);
  sv_FitForm(d2_LastWindow);
  sv_ResetScreenClip();
  d2_SetForm(0, 0);
  id0 = ai_MenuButton(0, txt_Ptrs[TXT_OPTIONEN_MENUE_LOAD], d2_LastWindow);
  id1 = ai_MenuButton(1, txt_Ptrs[TXT_OPTIONEN_MENUE_SAVE], d2_LastWindow);
  if ((ai_GameFlags & 4) != 0) {
    d2_SetObjEnabled(id0, 0);
    if ((ai_GameFlags & 0x10) == 0)
      d2_SetObjEnabled(id1, 0);
  }
  if ((ai_GameFlags & 0x80) != 0) {
    unk_ClearEndGameGate();
    d2_SetObjEnabled(id0, 0);
    d2_SetObjEnabled(id1, 0);
  }
  sv_MenuOpen = 1;
  id2 = ai_MenuButton(2, txt_Ptrs[TXT_OPTIONEN_MENUE_GAME], d2_LastWindow);
  id3 = ai_MenuButton(3, txt_Ptrs[TXT_OPTIONEN_MENUE_GFX], d2_LastWindow);
  id4 = ai_MenuButton(4, txt_Ptrs[TXT_OPTIONEN_MENUE_SFX], d2_LastWindow);
  id5 = ai_MenuButton(5, txt_Ptrs[TXT_OPTIONEN_MENUE_EXIT], d2_LastWindow);
  if ((ai_GameFlags & 4) == 0)
    tb_Paused = 1;
  id7 = ai_MenuButton(7, txt_Ptrs[TXT_OPTIONEN_MENUE_ZURUECK], d2_LastWindow);
  group = d2_CreateRadioGroup(7, id0, id1, id2, id3, id4, id5, id7);
  msx_SetAmbVolume(0);
  saved = snd_AmbientOn;
  snd_AmbientOn = 0;
  snd_StopMarketAmbience();
  pump = sv_RunFrame(ai_OptionsMenu, 0x24087);
  while (pump != 0) {
    d2_MenuNavigate(group);
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0 && (click = d2_PointerObj) != -1) {
      if (click == id0) {
        d2_SetViewEnabled(wnd, 0);
        if (ai_LoadGameWindow() != 0) {
          ai_LeaveGame = 1;
          ai_GameOver = 1;
          sv_PopTo(main_GameLoop);
        } else {
          d2_SetViewEnabled(wnd, 1);
        }
      } else if (click == id1) {
        d2_SetViewEnabled(wnd, 0);
        if ((ai_GameFlags & 4) == 0)
          ai_SaveOptionWindow(image);
        else
          ai_SaveNameWindow(image);
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id5) {
        d2_SetViewEnabled(wnd, 0);
        txt_Format(
            text,
            TXT_OPTIONEN_VERLASSEN); /* 0x1ca4: the "leave the game?" text of the text table */
        if (ai_MessageBox((intptr_t)text, 1) != 0) {
          int r = cm_SendPlayerId();
          if (r != -1) {
            do {
              if (cm_GetSlotState(r) != 0)
                break;
              sv_PumpNet();
            } while (1);
          }
          ai_GameOver = 1;
          sv_PopTo(main_GameLoop);
        } else {
          d2_SetViewEnabled(wnd, 1);
        }
      } else if (click == id2) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsGameScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id3) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsGfxScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id4) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsSfxScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id7) {
        sv_PopRequest = 1;
      }
    }
    pump = sv_RunFrame(ai_OptionsMenu, 0x24087);
  }
  ai_ResumeGameScreen();
  if ((ai_GameFlags & 4) == 0)
    tb_Paused = 0;
  sv_MenuOpen = 0;
  d2_RadioClear(group);
  d2_CloseView(wnd);
  msx_SetAmbVolume(ai_SoundOptions.sfxVolume);
  snd_AmbientOn = saved;
  snd_StartMarketAmbience();
  if ((ai_GameFlags & 0x80) != 0 && ai_GameOver == 0)
    unk_SetEndGameGate();
}

/* 0x5d7ba0, the credits screen (649 B), opened by the credits button of the main menu (main.c
   0x533850, "ZumGutenEnd.mp3"): a black cover fades in (d2_StartFade 0x4767d0 (0, 0, width, height,
   "BLACK", 0x3c, 1), its flags byte bit 2 = done, pumped with sv_RunFrame 0x5309a0 (0, 0x24087)),
   then the screen switches (d2_ReleaseFade 0x476860, d2_ClearScreen 0x46e990, d2_ShowPicture 0x46cfd0
   (0x7ad), a new black cover (.., 0x3c, 10)) and the credits scroll in a 600-wide window at (100, 0)
   (d2_CreateWindow 0x472390, d2_PlaceWindowScaled 0x475730 (bar, 1)): the text (io_PrintText 0x515960
   (0x2004)) starts one screen height above the window (scrollY = -height) and the window is pumped
   (sv_RunFrame (this, 0x24087)) until the pump returns 0, a key / the mouse or the text bottom
   (height * 1.5 + scrollY > contentHeight) sets the screen close request sv_PopRequest; the frame
   skip of the scroll is the frame rate sv_FramesPerTick 0x62378c (>= 80: 4 rows, >= 30: 2, below: 1
   per frame). A second fade loop (the new black cover, .., 0x3c, 1) scrolls on until that cover ends;
   then the window is removed (d2_RemoveWindow 0x472ce0), the picture 0x797 is shown, the cover
   released and the final black cover (.., 0x3c, 10) drawn with d2_CutsceneActive 0x6ed9d4 cleared. */

void ai_CreditsScreen(void) {
  D2FADE *fade;
  int bar, frames, pump, step;

  step = 4;
  fade = d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x3c, 1);
  while ((fade->flags & 4) == 0)
    sv_RunFrame(0, 0x24087);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x3c, 10);
  d2_ClearScreen();
  d2_ShowPicture(0x7ad);
  bar = d2_CreateWindow(100, 0, 600, d2_ScreenHVar, 0x10);
  d2_PlaceWindowScaled(bar, 1);
  io_PrintText(TXT_CREDITS);
  d2_LastWindowPtr->scrollY = -d2_ScreenHVar;
  frames = 0;
  d2_CutsceneActive = 1;
  pump = sv_RunFrame(ai_CreditsScreen, 0x24087);
  while (pump != 0) {
    if (dm_L.rup != 0 || dii_Last != 0)
      sv_PopRequest = 1;
    d2_LastWindowPtr = &d2_WinsTbl[bar];
    if (frames % step == 0)
      d2_LastWindowPtr->scrollY = d2_LastWindowPtr->scrollY + 1;
    frames++;
    if ((double)d2_LastWindowPtr->h * 1.5 + (double)d2_LastWindowPtr->scrollY >
        (double)d2_LastWindowPtr->contentHeight)
      sv_PopRequest = 1;
    if (sv_FramesPerTick >= 80.0f)
      step = 4;
    else if (sv_FramesPerTick >= 30.0f)
      step = 2;
    else if (sv_FramesPerTick < 30.0f)
      step = 1;
    pump = sv_RunFrame(ai_CreditsScreen, 0x24087);
  }
  fade = d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x3c, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, 0x24087);
    d2_LastWindowPtr = &d2_WinsTbl[bar];
    if (frames % step == 0)
      d2_LastWindowPtr->scrollY++;
    if (sv_FramesPerTick >= 80.0f)
      step = 4;
    else if (sv_FramesPerTick >= 30.0f)
      step = 2;
    else if (sv_FramesPerTick < 30.0f)
      step = 1;
    frames++;
  }
  d2_RemoveWindow(bar);
  d2_ShowPicture(0x797);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenWidth, d2_ScreenHVar, "BLACK", 0x3c, 10);
  d2_CutsceneActive = 0;
}
/* 0x5d7e90, the pause loop (120 B): sets tb_Paused, shows the "Pause" text (sv_SetStatusText) and
   clears ai_GameState; the pump sv_RunFrame (frame flags sv_FrameMask & ~0x2000 | 0x100000) runs
   while it returns nonzero and the last key (dii_Last) is not DIK_SPACE. Then the status text is reset
   (""), tb_Paused cleared and ai_GameState set. */

void ai_PauseGame(void) {
  int flags;
  int r;

  flags = sv_FrameMask & ~0x2000 | 0x100000;
  tb_Paused = 1;
  sv_SetStatusText("Pause");
  ai_GameState = 0;
  r = sv_RunFrame(0, flags);
  while (r != 0 && dii_Last != DIK_SPACE)
    r = sv_RunFrame(0, flags);
  sv_SetStatusText("");
  tb_Paused = 0;
  ai_GameState = 1;
}

/* The message filter's row captions (the text system fills the 0x1441500 .. slots at run time) and
   the getter / setter of its mask (he.c: message kind 0x605 .. 0x60d <-> bit 0 .. 0x100 of 0x6f263c). */
void he_SetMessageKindFiltered(
    int kind, int filtered); /* 0x575710, he.c: sets / clears the kind's bit */
void d2_SetCaption(
    int obj, char *text); /* 0x473540, d2.h: sets the caption and its width */

/* 0x5d7f10, the message filter window "menu\messagefilter" 0x62dbc8 (390 B), opened from the message
   box's menu: the nine message kinds 0x605 .. 0x60d become a column of checkbox rows (d2_WinOpenPic
   0x4731d0 at x 8, y i * 0x1c + 10, the picture i + 0x605, on the window 0x6ed938): each row is a
   checkbox (checkable and interactive), gets the font 0x55 and the caption TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG + i,
   a 0x78 x 0x1e text box (picW, captionX 0x1e, captionY 3) and is checked while the kind is not
   filtered (he_IsMessageKindFiltered 0x575640). The screen is pumped (sv_RunFrame 0x5309a0 (this,
   0x677c7)) until the pump returns 0; a mouse event / the key 1 closes it (sv_PopRequest 0x6f22a0)
   after every row's checkbox state has been written back into the filter mask
   (he_SetMessageKindFiltered 0x575710, checked = not filtered), and d2_CloseView 0x4758f0 frees the
   view. Void. */
void ai_MessageFilterScreen(void) {
  int wnd, pump, i, id;
  int rows[16]; /* the nine checkbox rows (the frame holds 16) */

  wnd = d2_OpenForm(0, 0, "menu\\messagefilter");
  d2_CentreViewWindows(wnd);
  d2_SetForm(wnd, 2);
  i = 0;
  do {
    id = d2_WinOpenPic(8, i * 0x1c + 10, i + 0x605, d2_LastWindow);
    rows[i] = id;
    d2_Objs_ptr[id].checkable = 1;
    d2_Objs_ptr[id].interactive = 1;
    d2_SetObjFont(id, 0x55);
    d2_SetCaption(id, txt_Ptrs[TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG + i]);
    d2_Objs_ptr[id].picW = 0x78;
    d2_Objs_ptr[id].captionX = 0x1e;
    d2_Objs_ptr[id].captionY = 3;
    d2_SetObjValue(id, he_IsMessageKindFiltered(i + 0x605) == 0);
    i++;
  } while (i < 9);
  pump = sv_RunFrame(ai_MessageFilterScreen, 0x677c7);
  while (pump != 0) {
    if (dm_L.rup != 0 || dii_Last == DIK_ESCAPE) {
      sv_PopRequest = 1;
      i = 0;
      do {
        he_SetMessageKindFiltered(i + 0x605, d2_GetObjValue(rows[i]) == 0);
        i++;
      } while (i < 9);
    }
    pump = sv_RunFrame(ai_MessageFilterScreen, 0x677c7);
  }
  d2_CloseView(wnd);
}
