/* d2.c (GildeGold_TL.exe) -- the TL's the d2 unit (the 2D GUI layer) on Direct3D 8 textures: src/d2.c's TL form (notes/build-reasons.md, Target tl, units).
   The description below is the exe file's; addresses are the exe's unless marked tl:. */
/* d2.c -- 0x4687a0..0x476b90, probably D:\develop\Units\d2.v1\D2.C (memory tag "d2:d2_LoadObj", messages
   "d2_Show", "d2_OpenInputIcon()", "d2_OpenSlider"; GFX.C of the same directory follows): the 2D GUI layer.
   The picture cache, the object list and the dirty rectangle lists; input fields and sliders; slider and
   button drawing; radio groups, picture objects, drawing of all objects, hit tests, text width and drawing;
   windows (text layout, drawing, creation, scrolling, destruction, draw order) and views / forms.
   End: d2.c's .data runs to "d2:fadeinfo"; 0x4768a0 .. 0x476b40 use d2's globals and lists. Names are ours.
   Open: 0x476b70 (d2_ClearInput) may belong to gfx.c instead; the evidence does not decide, codegen neutral.
   Open: d2.h is not yet the only declaration of d2's functions (K&R copies in menu.c, sv_t.c, cm.h, rt.h and
   others), and it declares vfs_ / err_ functions itself.
   unit of rea 8cef7d5b (src/game/d2.c); boundaries in decl/text.dcl */
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "err.h"
#include "di_input.h"
#include "txt.h"
#include "dd_vesa.h"
#include "d2.h"
extern struct ID3DXRenderToSurface *d2_RenderTarget; /* tl:0x71b90c, surface.c; before shp.h (through shp_bank.h), so
                                                     that d2_FlushQuads' parameter names this file-scope tag */
#include "shp_bank.h"
void d2_DrawNothing(
    int x, int y, D2SURF *surf,
    void *
        data); /* unlinked, defined at the end of the unit (an empty body above its callers would let VC6 drop the calls) */

#include "data_views.h"
#include "ch.h"
#include "d3_interface.h"
#include "d3_io_a.h"
#include "d3s.h"
#include "gfx.h"
#include "io_text.h"
#include "mem.h"
#include "sv.h"
#include "tb.h"
#include "ts_texture.h"
#include "vfs.h"
#include "shp.h"
#include "d8_com.h"
extern int d2_ShapeDXT5;           /* tl:0x62810c, shp.c */
extern int d2_ShapeFormat;         /* tl:0x628108, shp.c */
extern int d2_ShapeMaxTile;        /* tl:0x628110, shp.c */
extern int d2_QuadZ;               /* tl:0x71b928, shp.c */
extern char d2_TexPow2;            /* tl:0x6280d0, surface.c */
extern char d2_TexSquare;          /* tl:0x6280d1, surface.c */
extern int d2_MaxTexSize;          /* tl:0x6280d4, surface.c */
/* d8_vesa.h's D3DCAPS8 d8_D3DCaps (tl:0x1473640), its first 0x60 bytes: d2.c cannot include <d3d8.h> (see
   d8_DisplayMode below) */
extern struct {
  DWORD pad00[15];
  DWORD TextureCaps; /* 0x3c */
  DWORD pad40[6];
  DWORD MaxTextureWidth, MaxTextureHeight; /* 0x58 / 0x5c */
} d8_D3DCaps;
/* D3DSURFACE_DESC, what the TL's d2_GetSurfaceDesc (surface.c) fills */
typedef struct {
  int Format, Type;
  DWORD Usage;
  int Pool;
  UINT Size;
  int MultiSampleType;
  UINT Width, Height;
} D2SURFDESC8;
int d2_InitRenderTarget(void);     /* tl:0x469210, surface.c */
void d2_ReleaseRenderTarget(void); /* tl:0x469240, surface.c */
void d2_HidePicture(void);         /* tl:0x45d790, below */
typedef struct {
  DWORD X, Y, Width, Height;
  float MinZ, MaxZ;
} D2VIEWPORT8; /* <d3d8.h>'s D3DVIEWPORT8 (d2.c is on the exe's <d3d.h>) */
typedef struct {
  LONG x1, y1, x2, y2;
} D2RECT8;                      /* <d3d8.h>'s D3DRECT */
extern D2VIEWPORT8 d3d_Viewport; /* tl:0xff7ae0, src/tl/d3_d3d.c */
/* d8_vesa.h's D3DDISPLAYMODE d8_DisplayMode (tl:0x1473760): d2.c cannot include <d3d8.h> beside the exe's <d3d.h>
   (ts_texture.h) */
extern struct { UINT Width, Height, RefreshRate; int Format; } d8_DisplayMode;

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern struct D3OBJECT *d3s_Lights[4];

char d2_FormsDir[256] =
    "forms\\"; /* 0x5fe608, "forms\\", prefix of a form file name (a 256-byte path buffer: main_OpenScreen sprintfs into it) */
float d2_ScreenScale = 1.0f; /* 0x5fe708, screen width / 800 */
int d2_PicLimit = 10000000; /* tl:0x627b74, signed in the TL (d2_LoadPic tl:0x459634 jle) */
int d2_PointerObj = -1;  /* 0x5fe710, focused object */
int d2_HitObjId = -1;    /* 0x5fe714 */
int d2_CurrentFont = -1; /* 0x5fe718 */
char d2_NoBackgroundRestore =
    1; /* 0x5fe71c, 1: the alternate background path - captions are drawn without saving / restoring the background underneath (d2_DrawWindowBackground, d2_DrawObjects); it is only compared to 1, no writer is drafted */
char d2_Unk5fe71d =
    2; /* 0x5fe71d, a second 1-byte flag in the original's slot next to d2_NoBackgroundRestore: the value 2, never referenced by the code (no absolute address operand; the pad after d2_NoBackgroundRestore in our object would be zero) */
/* the TL's .data has no slot between d2_Unk5fe71d and d2_SpaceWidth (tl:0x627b84 / 0x627b88) */
int d2_SpaceWidth = 8; /* 0x5fe724, width of a space */
int d2_LetterGap = 2;  /* 0x5fe728, gap between letters */
int d2_PointerWin =
    -1; /* 0x5fe72c, window id under the pointer (d2_FindWindowAt scan) */
int d2_PointerWinVisible =
    -1; /* 0x5fe730, visible window under the pointer (d2_HitTest object scan) */
int d2_ScrollMarkerPic = -1;   /* 0x5fe734 */
int d2_FramePic = -1;          /* 0x5fe738 */
int d2_DefaultFont = -1;       /* 0x5fe73c */
int d2_ButtonPulldownPic = -1; /* 0x5fe740, "_BUTTON_PULLDOWN" picture */
int d2_WinBorderPic = -1;      /* 0x5fe744 */
int d2_WinBorderPergaPic = -1; /* 0x5fe748 */
int d2_MiscPic =
    -1; /* 0x5fe74c, _MISC picture, its frames are the 'i' command icons */
int d2_PointerPicIndex = -1; /* 0x5fe750, "_MOUSE_CURSOR" */
int d2_ExtraSymbolsPic = -1; /* 0x5fe754, "_EXTRA_SYMBOLS" */
int d2_TextCursorPic = -1;   /* 0x5fe758, "_TEXT_CURSOR" */
/* tl:0x627bc0, the picture scale factors of the scales -2 .. 2 (the TL's d2_DrawObjects tl:0x45dc13 reads
   [picScale * 4 + tl:0x627bc8] for a scale other than 0 / 1 / -1) */
float d2_ScaleFactors[5] = {0.5f, 1.0f, 1.0f, 1.0f, 1.5f};
int d2_BackgroundPic = -1; /* tl:0x627bd4, the picture d2_ShowPicture tl:0x45d750 shows as the background */
int d2_PointerMoved = 1;     /* 0x5fe75c */

int d2_LastPointerX = 0;     /* 0x633f10, last pointer x */
int d2_LastPointerY = 0;     /* 0x633f14, last pointer y */
D2FORM0 d2_Forms0[96] = {0}; /* 0x633f18 */
D2FORM2 d2_Forms2[96] = {0}; /* 0x68ce98 */
D2PIC *d2_Pics = 0;          /* 0x6ed918 */
int d2_NPics = 0;            /* 0x6ed91c */
int d2_PicBytes = 0;         /* 0x6ed920 */
D2SURF *d2_ScreenSurf = 0;   /* 0x6ed924 */
signed char d2_PicBase = 0;    /* 0x6ed934 */
int d2_LastWindow = 0;         /* 0x6ed938, window created last */
int d2_UnreadBss1 =
    0; /* 0x6ed93c, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d2_FrameCounter = 0; /* 0x6ed940, frame counter */
int d2_UnreadBss2 =
    0; /* 0x6ed944, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
D2BANK *d2_FontPic = 0; /* 0x6ed948 */
int d2_HighestObj = 0;  /* 0x6ed94c, highest object index in use */
int d2_UnreadBss3 =
    0; /* 0x6ed950, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d2_TextSegCount = 0; /* 0x6ed954, number of text pieces */
int d2_CurrentView = 0;  /* 0x6ed958, the view a form was opened in */
int d2_UnreadBss4 =
    0; /* 0x6ed95c, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
TSTEXTURE *d2_CaptionTex = 0; /* 0x6ed960 */
D2OBJ **d2_DrawOrder = 0;     /* 0x6ed964, the objects in drawing order */
int d2_TextDrawnW = 0;        /* 0x6ed968 */
int d2_TextDrawnH = 0;        /* 0x6ed96c */
int d2_TextLeft = 0;          /* 0x6ed970, left edge of the text drawn last */
int d2_TextTop = 0;           /* 0x6ed974, top of the text drawn last */
int d2_LayoutMode = 0;        /* 0x6ed978 */
unsigned char d2_PenSize =
    0; /* 0x6ed97c, the pen size of d2_Plot (0: one pixel, 1: a cross); the statistics window stores it as a byte */
D2WIN *d2_LastWindowPtr = 0; /* 0x6ed980, window created last */
int d2_FullFormPath =
    0; /* 0x6ed984, nonzero: the name given to d2_OpenForm is a full path (no d2_FormsDir prefix, no .form suffix); cleared after each load, nothing in the binary sets it */
FILE *d2_File = 0;               /* 0x6ed988 */
int d2_PicShift = 0;             /* 0x6ed98c */
D2SURF *d2_BackgroundTile = 0; /* tl:0x71b88c */
int d2_PointerOffX = 0; /* tl:0x71b890, the mouse pointer's offset for the panel layout (sv_DrawPanelPointer sets */
int d2_PointerOffY = 0; /* tl:0x71b894, it, the TL's d2_DrawObjects draws the pointer with it, tl:0x45e358) */
struct SBBANK *d2_ClickBank = 0; /* 0x6ed990 */
D2RECT *d2_Dirty[2] = {0};       /* 0x6ed994 */
void *d2_RedrawInfo2 =
    0; /* 0x6ed99c, third redraw info buffer ("d2:d2_RedrawInfo2") */
D2SHAPE *d2_Shapes = 0;     /* 0x6ed9a0 */
int d2_DirtyCount[2] = {0}; /* 0x6ed9a4 */
int d2_UnreadBss5[2] = {
    0}; /* 0x6ed9ac, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d2_WindowsOpen = 0;          /* 0x6ed9b4, windows open */
D2WIN *d2_PendingCaptionWin = 0; /* 0x6ed9b8, window of d2_PendingCaptionObj */
D2OBJ *d2_PendingCaptionObj =
    0;                     /* 0x6ed9bc, the object whose caption is drawn last
                                (under the pointer / hit object): d2_DrawObjCaption, then 0 */
void *d2_BackgroundTex = 0; /* tl:0x71b8c8, its texture (d2_ShowPicture tl:0x45d750, d2_HidePicture tl:0x45d790) */
char (*d2_NoDxtNames)[0x30] = 0; /* tl:0x71b8cc, the banks d2_LoadPic keeps uncompressed (d2_Open reads them) */
int d2_NoDxtCount = 0;           /* tl:0x71b8d0 */
int d2_TextSegFlags = 0;   /* 0x6ed9c0, flags of the next text piece */
int d2_DragStartValue = 0; /* 0x6ed9c4 */
unsigned char d2_HoverBlocked =
    0; /* 0x6ed9c8, nonzero: sv_HoverPick names no object (read by sv.c only; reasoned name) */
void *d2_PointerPic = 0; /* 0x6ed9cc, "_MOUSE_CURSOR" data */
short d2_PointerLook =
    0; /* 0x6ed9d0, the pointer direction / panel layout code (1 .. 8) */
int d2_CutsceneActive = 0; /* 0x6ed9d4 */
int d2_UnreadBss6 =
    0; /* 0x6ed9d8, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
D2INPUT *d2_FocusedInput = 0; /* 0x6ed9dc, the focused input */
int d2_UnreadBss7 =
    0; /* 0x6ed9e0, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d2_RightHolding = 0; /* 0x6ed9e4 */
int d2_DragStartX = 0;   /* 0x6ed9e8 */
int d2_DragStartY = 0;   /* 0x6ed9ec */
int d2_ClickUsed = 0;    /* 0x6ed9f0 */
int d2_DragActive = 0;   /* 0x6ed9f4 */
/* the exe's d2_UnreadBss (0x6ed9f8, 10836 unread bytes up to shp's block) is not in the TL: its d2 block ends with
   d2_DragActive at tl:0x71b908, surface's d2_RenderTarget follows at tl:0x71b90c. The exe's d2_FrontSurf / d2_BackSurf
   (0x6ed928 / 0x6ed92c, after d2_ScreenSurf) are not in it either: d2_PicBase follows d2_ScreenSurf (tl:0x71b82c /
   0x71b830) */
D2FRCT
d2_ItemsPointer[6]; /* 0xf8ab80, the item list drawn next to the pointer */
D2DISSOLVE *d2_CurrentDissolve_idx; /* 0xf8abc8 */
D2SEG d2_TextSegs_tbl[64];          /* 0xf8abe0 */
int d2_MainWindow; /* 0xf8eee0, the main window handle (HWND) given to d2_Open */
char d2_szNamePointerTex[128]; /* 0xf8ef00 */
D2OBJ *d2_Objs_ptr;              /* 0xf8f080 */
int d2_FontHeight_val;           /* 0xf8f084, font height */
int d2_HalfScreenH;          /* 0xf8f088, half the screen height */
int d2_HalfScreenW;          /* 0xf8f08c, half the screen width */
D2FADE *d2_FadingsArray[32];        /* 0xf8f0a0, fades (d2_StartFade) */
D2WIN d2_WinsTbl[0x60];         /* 0xf8f120, 96 windows: 0xfa5aa0 is d2_arRadios */
D2RADIO d2_arRadios[8];        /* 0xfa5aa0 */
int d2_PointerXVal; /* 0xfa5f08, pointer x (own object: d2_HelpY is a 4-byte int) */
int d2_PtrYVal;         /* 0xfa5f0c, pointer y */
char d2_GraphicsPathname[256];    /* 0xfa5f20 */
D2INPUT d2_Inputs_arr[0x80]; /* 0xfa6020 */
D2VIEW d2_Views_jzo5[0x30];   /* 0xfb1020 */
int d2_ScreenHVar;  /* tl:0xfe58f0, a dword in the TL (read with mov / fild dword) */
int d2_ScreenWidth; /* tl:0xfe58f4 */
char d2_szGfxDir[256]; /* 0xf8ef80, the game root path */
int d2_HelpX;    /* 0xfa5f00 */
int d2_HelpY;    /* 0xfa5f04 */
D3RECT
d2_rRectDirty; /* 0xfb9060, the rectangle the exe's d2_AddDirty tests against (one memset clears it) */

/* 0x4687a0, drops the picture that was used longest ago (not locked, not in use); 0 if there is none */

/* tl:0x459480, the TL's: the times compared signed; a bank (type below 0x10) freed through d2_FreeBank */
int d2_FreeOldest(void) {
  int i, best;
  int t;
  D2PIC *p;

  best = -1;
  t = d3_Time;
  for (i = 1; i < d2_NPics; i++) {
    p = &d2_Pics[i];
    if ((int)p->lastuse < t && p->refs <= 0 && !(p->flags & 1) && p->data && p->size) {
      t = p->lastuse;
      best = i;
    }
  }
  if (best == -1)
    return 0;
  if (d2_Pics[best].type < 0x10)
    d2_FreeBank(d2_Pics[best].data);
  else {
    mem_Free(d2_Pics[best].data);
    d2_Pics[best].data = NULL;
  }
  d2_Pics[best].data = NULL;
  d2_PicBytes -= d2_Pics[best].size;
  return 1;
}
/* 0x468860, first free entry of the object list, -1 if it is full */

int d2_FindFreeObj(void) {
  int i;

  for (i = 0; i < 0x2ff; i++)
    if (!d2_Objs_ptr[i].used)
      return i;
  return -1;
}
/* 0x468890, index of the picture with this name, -1 if there is none */

int d2_FindPic(char *name) {
  int i;

  for (i = 0; i < 0x800; i++)
    if (d2_Pics[i].name[0] && !strcmp(name, d2_Pics[i].name))
      return i;
  return -1;
}
/* 0x468900, reads the picture idx from the file path (default: the archive) unless it is in memory */

int d2_LoadPic(int idx, char *path) {
  char buf[128];
  void *data;
  int i, dxt;

  if (!d2_Pics[idx].data) {
    while (d2_Pics[idx].size + d2_PicBytes > d2_PicLimit)
      if (!d2_FreeOldest())
        break;
    d2_Pics[idx].data = mem_Alloc(d2_Pics[idx].size, "d2:d2_LoadObj");
    if (!d2_Pics[idx].data) {
      sprintf(buf, "d2_Show: Memory could not be allocated for objectID(%i):%s",
              idx, d2_Pics[idx].name);
      return 0;
    }
    if (path)
      d2_File = fopen(path, "rb");
    else
      d2_File = fopen(d2_GraphicsPathname, "rb");
    if (!d2_File)
      return 0;
    fseek(d2_File, d2_Pics[idx].offset, 0);
    fread(d2_Pics[idx].data, d2_Pics[idx].size, 1, d2_File);
    if (d2_Pics[idx].type < 0x10) {
/* tl:0x45971a: the file's bank becomes a TL bank of textures, uncompressed for the banks
                        d2_Open listed */
      dxt = d2_ShapeDXT5;
      for (i = 0; i < d2_NoDxtCount; i++)
        if (stricmp(d2_NoDxtNames[i], d2_Pics[idx].name) == 0) {
          d2_ShapeDXT5 = 0;
          break;
        }
      data = d2_Pics[idx].data;
      d2_Pics[idx].data = d2_LoadBank(data);
      mem_Free(data);
      d2_ShapeDXT5 = dxt;
    }
    d2_PicBytes += d2_Pics[idx].size;
  }
  fclose(d2_File);
  return 1;
}
/* tl:0x4597d0, the TL's: reads the picture idx's bytes from the file path (default: the archive) into a new block
   the caller frees, without keeping them in d2_Pics (sv_BuildScreenLayout's panel picture); 0 if the file does
   not open. The name is ours */

void *d2_LoadPicData(int idx, char *path) {
  void *data;

  if (d2_Pics[idx].flags & 2)
    idx += d2_PicBase;
  data = mem_Alloc(d2_Pics[idx].size, "d2:d2_LoadObj");
  if (path)
    d2_File = fopen(path, "rb");
  else
    d2_File = fopen(d2_GraphicsPathname, "rb");
  if (!d2_File)
    return 0;
  fseek(d2_File, d2_Pics[idx].offset, 0);
  fread(data, d2_Pics[idx].size, 1, d2_File);
  fclose(d2_File);
  return data;
}
/* 0x468a90, frees everything of the layer: removes the open windows (d2_WinsTbl, 0x60) and the objects, frees the
   loaded picture data (d2_Pics, 0x800; the base reread after each free, the offset kept as an int as the original
   addresses [offset + base]) and the surfaces, the light table, the caption sprite, the archive file and the tables */

/* tl:0x459890: a picture below type 0x10 is a TL bank (d2_FreeBank); the screen surface wraps the back buffer (its
   surface released first); no back / front surface; the list of banks kept uncompressed (d2_NoDxtNames) */
void d2_Exit(void) {
  int i;
  D2PIC *p;

  d2_FreeFades();
  for (i = 0; i < 0x60; i++)
    if (d2_WinsTbl[i].active == 1)
      d2_RemoveWindow(i);
  for (i = 0; i < 0x2ff; i++)
    d2_RemoveObj(i);
  for (i = 0; i < 0x800; i++) {
    p = &d2_Pics[i];
    if (p->data != 0 && p->size != 0) {
      if (p->type < 0x10) {
        d2_FreeBank(p->data);
      } else {
        mem_Free(p->data);
        p->data = 0;
      }
      d2_PicBytes -= p->size;
      p->data = 0;
    }
  }
  if (d2_ScreenSurf != 0) {
    d8_RefCount = ((D8COM *)d2_ScreenSurf->surf)->lpVtbl->Release((D8COM *)d2_ScreenSurf->surf);
    d2_ScreenSurf->surf = 0;
    d2_FreeSurface(d2_ScreenSurf);
    d2_ScreenSurf = 0;
  }
  if (d2_BackgroundTile != 0) {
    d2_FreeSurface(d2_BackgroundTile);
    d2_BackgroundTile = 0;
  }
  d2_FreeLightTable();
  if (d2_CaptionTex != 0) {
    d3if_FreeSprite(d2_CaptionTex);
    d2_CaptionTex = 0;
  }
  if (d2_File != 0)
    fclose(d2_File);
  d2_FontPic = 0;
  d2_File = 0;
  if (d2_DrawOrder != 0) {
    mem_Free(d2_DrawOrder);
    d2_DrawOrder = 0;
  }
  if (d2_Objs_ptr != 0) {
    mem_Free(d2_Objs_ptr);
    d2_Objs_ptr = 0;
  }
  if (d2_Pics != 0) {
    mem_Free(d2_Pics);
    d2_Pics = 0;
  }
  if (d2_Dirty[0] != 0) {
    mem_Free(d2_Dirty[0]);
    d2_Dirty[0] = 0;
  }
  if (d2_Dirty[1] != 0) {
    mem_Free(d2_Dirty[1]);
    d2_Dirty[1] = 0;
  }
  if (d2_RedrawInfo2 != 0) {
    mem_Free(d2_RedrawInfo2);
    d2_RedrawInfo2 = 0;
  }
  if (d2_Shapes != 0) {
    mem_Free(d2_Shapes);
    d2_Shapes = 0;
  }
  if (d2_NoDxtNames != 0) {
    mem_Free(d2_NoDxtNames);
    d2_NoDxtNames = 0;
  }
  d2_ExitShapes();
  d2_ReleaseRenderTarget();
}
/* 0x468c70, draws the saved background back for the shapes of a buffer and removes them */

void d2_RestoreShapes(D2VIEW *buf) {
  D2SHAPE *s;
  int i;

  if (buf->active && buf->loaded) {
    for (i = 0; i < 0x300; i++) {
      s = &d2_Shapes[i];
      if (s->owner == buf) {
/* tl:0x459a90: the TL only forgets them */
        memset(s, 0, sizeof(D2SHAPE));
      }
    }
  }
}
/* 0x468cf0, puts an object on a window; 0 if it is full or the window does not exist */

int d2_AddToWin(int obj, int win) {
  D2WIN *w;
  int t;

  if (win >= 0 && win <= 0x60) {
    w = &d2_WinsTbl[win];
    if (w->active) {
      if (w->nobjs >= 0x180) {
        err_Message("Too many objects on window!");
        return 0;
      }
      d2_AddToDrawOrder(obj, w);
      d2_Objs_ptr[obj].win = w;
      d2_Objs_ptr[obj].buf = d2_Objs_ptr[w->parent].buf;
      d2_Objs_ptr[obj].clipy0 = w->y;
      d2_Objs_ptr[obj].clipy1 = w->h + w->y;
      d2_Objs_ptr[obj].clipx0 = w->x;
      d2_Objs_ptr[obj].clipx1 = w->w + w->x;
      d2_Objs_ptr[obj].disabled = d2_Objs_ptr[w->parent].disabled;
      t = (d2_Objs_ptr[obj].h + d2_Objs_ptr[obj].y) - w->y;
      if (t > w->contentHeight)
        w->contentHeight = t + 4;
      w->objs[w->nobjs] = obj;
      w->nobjs++;
      return 1;
    }
  }
  return 0;
}
/* 0x468e30, draws the saved background back for all dirty rectangles of the current page */

/* the TL's is empty: sv_RunFrame calls the empty functions' ICF survivor here (tl:0x51efea, the image's
   d3t_InflateObjectTree) */
void d2_FlushDirty(void) {}
/* not in the TL: the exe's d2_AddDirty (0x468eb0) is not in the image, and the TL has no page counter for it to
   index d2_Dirty with (the exe's dd_Page; cm_DrawFightTime marks no rectangle, tl:0x4c6f63). Its data stay:
   the image holds d2_Dirty (tl:0x71b89c, d2_Open allocates and d2_Exit frees it) and d2_rRectDirty (tl:0xfe58e0) */
/* 0x468fb0, adds a rectangle (clipped, x made even) to the shapes of a buffer */

void d2_AddShape(int x, int y, int w, int h, D2VIEW *buf) {
  int i;

/* tl:0x459c16: the test is of viewTex's address (never 0) */
  if (buf->active && &buf->viewTex) {
    if (x > d2_ClipRight)
      x = d2_ClipRight;
    if (x & 1) {
      x--;
      w = (w + 2) & ~1;
    }
    if (h + y > d2_ClipBottom)
      h = d2_ClipBottom - y;
    if (x + w > d2_ClipRight)
      w = d2_ClipRight - x;
    if (y < d2_ClipTop)
      y = d2_ClipTop;
    if (x < d2_ClipLeft)
      x = d2_ClipLeft;
    if (w < 0)
      w = 1;
    if (h < 0)
      h = 1;
    i = 0;
    while (d2_Shapes[i].owner) {
      if (i >= 0x300)
        return;
      i++;
    }
    if (i >= 0x300)
      return;
    d2_Shapes[i].x = x;
    d2_Shapes[i].y = y;
    d2_Shapes[i].w = w;
    d2_Shapes[i].h = h;
    d2_Shapes[i].owner = buf;
  }
}
/* 0x4690b0, data of the picture idx, loading it if needed; a frame (type 5 or 8) of another picture gives
   the data of that picture and sets d2_PicShift to the distance of the two */

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 92's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place are ours
   (between d2_AddShape and d2_GetPic), the minimum that has the fitted key (256, 31):
   26 stores through p, 31 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d2_1(int *p, int a) {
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
  gm_GoodBld[27] = a;
  gm_GoodBld[28] = a;
  gm_GoodBld[29] = a;
  gm_GoodBld[30] = a;
}
void *d2_GetPic(int idx) {
  int base;

  d2_PicShift = 0;
  if (d2_Pics[idx].flags & 2)
    idx += d2_PicBase;
  if ((d2_Pics[idx].type == 5 || d2_Pics[idx].type == 8) &&
      d2_Pics[idx].offset == 0) {
    base = d2_Pics[idx].base;
    if (!d2_Pics[base].data)
      d2_LoadPic(base, 0);
    base = idx;
    idx = d2_Pics[idx].base;
    d2_PicShift = base - idx;
  } else if (!d2_Pics[idx].data)
    d2_LoadPic(idx, 0);
  return d2_Pics[idx].data;
}
/* 0x469180, the same, giving the data and the index of the picture used */

int d2_GetPicEx(int idx, void **pic, int *real) {
/* tl:0x459e19: the picture used is the one after the base shift */
  int j;

  d2_PicShift = 0;
  if (d2_Pics[idx].flags & 2)
    idx += d2_PicBase;
  j = idx;
  if ((d2_Pics[idx].type == 5 || d2_Pics[idx].type == 8) &&
      d2_Pics[idx].offset == 0) {
    if (!d2_Pics[d2_Pics[idx].base].data)
      d2_LoadPic(d2_Pics[idx].base, 0);
    j = d2_Pics[idx].base;
    d2_PicShift = idx - j;
  } else if (!d2_Pics[idx].data)
    d2_LoadPic(idx, 0);
  *pic = d2_Pics[j].data;
  *real = idx;
  return 1;
}
/* 0x469250, gives an object another picture */

void d2_SetObjPic(int obj, int pic) {
  D2OBJ *o = &d2_Objs_ptr[obj];

/* tl:0x459eb0: also when the picture is the same */
  {
    if (o->type < 0x40)
      d2_SubRefcount(o->pic);
    o->data = d2_GetPic(pic);
    o->input = d2_PicShift;
    o->pic = d2_PicShift + pic;
    o->w = d2_Pics[pic].w;
    o->h = d2_Pics[pic].h;
    o->clipy0 = 0;
    o->clipy1 = d2_ScreenHVar;
    o->clipx0 = 0;
    o->clipx1 = d2_ScreenWidth;
    if (o->type < 0x40)
      d2_AddRefcount(o->pic);
  }
}
/* 0x469310, draws the frame of a dialog with its caption number */

void d2_DrawFrame(D2INPUT *dlg, void *arg) {
  D2OBJ *o = &d2_Objs_ptr[dlg->obj];
  void *pic = d2_GetPic(d2_FramePic);
  D2SHP *f0 = d2_GetFrame(pic, 0);
  D2SHP *f1 = d2_GetFrame(pic, 1);
  D2SHP *f3;
  int x, y;
  char buf[24];

  d2_GetFrame(pic, 2);
  f3 = d2_GetFrame(pic, 3);
  x = o->x - 0x20;
  y = (dlg->frameY - f0->h) - 100;
  d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
  d2_DrawShape(x, y, arg, pic, 0);
  d2_DrawShape(x, f0->h + 100 + y, arg, pic, 1);
  d2_DrawShape(x, f0->h + y, arg, pic, 2);
/* the TL keeps no dirty rectangles (tl:0x45a020) */
  y = dm_L.y - (f3->h >> 1);
  x += (f0->w >> 1) - (f3->w >> 1);
  d2_DrawShape(x, y, arg, pic, 3);
  d2_PointerXVal = x;
  d2_PtrYVal = y;
  if (dlg->value < 100000 && -100000 < dlg->value) {
    d2_SetFont(d2_DefaultFont + 1);
    itoa(dlg->value, buf, 10);
/* tl:0x45a0bb: the locals */
    d2_DrawTextBox(x, y, f3->w, f3->h, arg, buf, 8);
  }
}
/* 0x4694c0, draws an input field (and the slider-like frame around it) */
/* tl:0x45a0d0. The pull-down frame's clip rectangle is passed as o->x + p0->w written out twice (tl:0x45a3e5: a
   CSE, no named x0, keeps o->x in eax and the scratch rotation of the tile loop the image's) */

void d2_DrawInput(int idx, D2SURF *surf) {
  D2INPUT *in = &d2_Inputs_arr[idx];
  D2OBJ *o;
  D2BANK *pic;
  D2BANK *ip;
  D2SHP *p0, *p1, *p2;
  unsigned int flags;
  int n, v, bw, i, hv, y1, id;
  char text[32];
  char fmt[32];
  char pct[64];

  d2_SetFont(in->font);
  flags = in->flags;
  if (flags & 1) {
    if (in->icon == -1 && !(flags & 0x200))
      in->w = d2_TextWidth(in->text, in->font);
    else
      in->w = d2_Objs_ptr[in->obj].w;
    if (in->w < 0x30)
      in->w = 0x30;
    if (in->maxw > 0)
      in->w = min(in->w, in->maxw);
    d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
    d2_Objs_ptr[in->obj].w = in->w;
    id = in->obj;
    if (d2_Objs_ptr[id].highlighted == 0 && d2_PointerObj != id)
      d2_DrawText(in->x, in->y, surf, in->text, 0);
    else
      d2_DrawText(in->x, in->y, surf, in->text, 2);
  } else if (flags & 2) {
    n = 0;
    v = in->maxval;
    do {
      if (v <= 0)
        break;
      v /= 10;
      n++;
    } while (n < 10);
    in->ndigits = n;
    if (flags & 4) {
      if (in->mult * in->value < 1000)
        sprintf(text, "%li g", in->mult * in->value);
      else if (in->mult * in->value < 1000000)
        sprintf(text, "%.1f kg", in->mult * in->value * 0.001);
      else
        sprintf(text, "%.1f t", in->mult * in->value * 1e-06);
    } else if (flags & 8) {
      sprintf(fmt, "%%0%ii Stk.", in->ndigits);
      sprintf(text, fmt, in->mult * in->value);
    } else {
      sprintf(text, "%i", in->value);
    }
    if (in->icon == -1) {
      o = &d2_Objs_ptr[in->obj];
      pic = d2_GetPic(d2_ButtonPulldownPic);
      p0 = d2_GetFrame(pic, 0);
      p1 = d2_GetFrame(pic, 1);
      p2 = d2_GetFrame(pic, 2);
      in->w = p0->w + in->ndigits * 0xe + p1->w;
      o->w = in->w;
      o->x = in->x;
      bw = o->w - p0->w - p1->w;
      d2_DrawShape(o->x, o->y, surf, pic, 0);
      d2_DrawShape(o->x - p1->w + o->w, o->y, surf, pic, 1);
      d2_SetClipRect(o->x + p0->w - 1, d2_ClipTop, o->x + p0->w + bw, d2_ClipBottom);
      i = 0;
      if ((double)(bw / p2->w) + 0.5 > 0.0) {
        do {
          d2_DrawShape(p2->w * i + p0->w + o->x, o->y, surf, pic, 2);
          i++;
        } while ((double)i < (double)(bw / p2->w) + 0.5);
      }
      d2_SetFont(d2_DefaultFont);
      d2_DrawTextBox(o->x, o->y + 1, bw, o->h, surf, text, 0x10);
    } else {
      ip = d2_GetPic(in->icon);
      d2_Objs_ptr[in->obj].picW = ip->w;
      d2_Objs_ptr[in->obj].picH = ip->h;
/* tl:0x45a531: no shadow; a greyed empty icon drawn in mode 2 instead of plain */
      o = &d2_Objs_ptr[in->obj];
      if (d2_Objs_ptr[in->obj].greyed && o->fillFraction == 0.0f)
        d2_DrawShapeMode2(in->x, in->y, surf, ip, d2_PicShift);
      else
        d2_DrawShape(in->x, in->y, surf, ip, d2_PicShift);
      o = &d2_Objs_ptr[in->obj];
      if (d2_Objs_ptr[in->obj].fillFraction != 0.0f) {
        hv = d2_ClipBottom;
        y1 = (int)((1.0 - o->fillFraction) * o->h + in->y);
        if (d2_ClipBottom < y1)
          y1 = d2_ClipBottom;
        d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, y1);
        d2_DrawShapeMode2(in->x, in->y, d2_ScreenSurf, ip, d2_PicShift);
        d2_SetClipRect(d2_ClipLeft, d2_ClipTop, d2_ClipRight, hv);
        if (d2_PointerObj != o->id) {
          sprintf(pct, "%i%%",
                  (int)((d2_Objs_ptr[in->obj].fillFraction > 1.0
                             ? 1.0
                             : d2_Objs_ptr[in->obj].fillFraction) *
                        100.0));
          d2_SetFont(d2_DefaultFont + 1);
          d2_DrawTextBox(in->x, o->y + o->h - 0xf, ip->w, in->h, surf, pct,
                         0x28);
        }
      }
    }
    if (in->icon == -1 || (in->flags & 0x100) || in->value == 0 ||
        (in->flags & 0x20)) {
      strcpy(in->text, text);
    } else if (d2_Objs_ptr[in->obj].highlighted) {
      d2_DrawText(in->x, d2_Pics[in->icon].h + in->y, surf, text, 2);
    } else {
      d2_DrawText(in->x, d2_Pics[in->icon].h + in->y, surf, text, 0);
    }
  }
  if (d2_HitObjId != -1) {
    o = &d2_Objs_ptr[in->obj];
/* tl:0x45a7e6 reads the caption (tl:0xcc), 0x24 past the label in the TL's D2OBJ */
    if (d2_Objs_ptr[in->obj].caption[0] && d2_Objs_ptr + d2_HitObjId == o &&
        d2_FocusedInput == 0) {
      d2_PendingCaptionObj = o;
      d2_PendingCaptionWin = o->win;
    }
  }
}
/* 0x469ca0, opens a number input with an icon */

int d2_OpenInputIcon(int x, int y, int icon, unsigned char flags) {
  int i;
  int obj;
  D2INPUT *in;
  D2PIC *ic;
  int sh;
  int n, v;
  char fmt[8];
  char buf[16];

  i = 1;
  if (d2_Inputs_arr[1].used) {
    while (d2_Inputs_arr[++i].used)
      ;
    if (i > 0x7f) {
      err_Message("d2_OpenInputIcon(): Too many inputs on screen...");
      return -1;
    }
  }
  in = &d2_Inputs_arr[i];
  in->x = x;
  in->y = y;
  in->icon = icon;
  in->id = i;
  ic = &d2_Pics[icon];
  in->w = ic->w;
  in->h = ic->h;
  in->minval = 0;
  in->value = 0;
  in->flags = flags | 0x100;
  in->maxval = 999;
  in->ndigits = 3;
  in->used = 1;
  in->font = d2_FindPic("_FONT");
  d2_AddRefcount(icon);
  if (flags & 2) {
    n = 0;
    v = in->maxval;
    do {
      if (v <= 0)
        break;
      v /= 10;
      n++;
    } while (n < 10);
    in->ndigits = n;
    sprintf(fmt, "%%0%ii", in->ndigits);
    sprintf(buf, fmt, in->mult * in->value);
  }
  if (flags & 0x80) {
    in->maxval = max(in->maxval, 0x19);
  }
  obj = d2_NewObject();
  d2_Objs_ptr[obj].type = 0x41;
  d2_Objs_ptr[obj].x = in->x;
  d2_Objs_ptr[obj].y = in->y;
  d2_Objs_ptr[obj].w = in->w;
  d2_Objs_ptr[obj].h = in->h;
  d2_Objs_ptr[obj].pic = icon;
  d2_Objs_ptr[obj].input = i;
  d2_Objs_ptr[obj].drawFrames = 2;
  d2_Objs_ptr[obj].clipy0 = 0;
  d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[obj].clipx0 = 0;
  d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
  d2_Objs_ptr[obj].data = in;
  d2_Objs_ptr[obj].font = d2_DefaultFont;
  in->obj = obj;
  return obj;
}
/* 0x469ee0, the same on a window */

int d2_WinOpenInputIcon(int x, int y, int icon, unsigned char flags, int win) {
  D2WIN *w = &d2_WinsTbl[win];
  int obj;

  if (!w->active)
    return -1;
  if (w->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
  obj = d2_OpenInputIcon(w->x + x, w->y - w->scrollY + y, icon, flags);
  d2_AddToDrawOrder(obj, w);
  d2_Objs_ptr[obj].win = w;
  d2_Objs_ptr[obj].buf = d2_Objs_ptr[w->parent].buf;
  d2_Inputs_arr[d2_Objs_ptr[obj].input].font = w->font;
  w->objs[w->nobjs] = obj;
  w->nobjs++;
  if (y > w->contentHeight)
    w->contentHeight = y + 4;
  return obj;
}
/* 0x469fe0, puts string number str (txt_Ptrs) into the input's text buffer, in front of the window text */

void d2_InputSetString(int in, int str) {
  D2INPUT *p = &d2_Inputs_arr[in];
  D2WIN *w = d2_Objs_ptr[p->obj].win;

  if (w && p->buf) {
    if (p->buflen)
      memmove(p->buf, p->buf + p->buflen,
              strlen(w->text) + (w->text - p->buf) + 1);
    p->buflen = strlen(txt_Ptrs[str]);
    memmove(p->buf + p->buflen, p->buf,
            strlen(w->text) + (w->text - p->buf) + 1);
    memcpy(p->buf, txt_Ptrs[str], p->buflen);
    p->w = d2_TextWidth(txt_Ptrs[str], p->font);
    d2_Objs_ptr[p->obj].w = p->w;
  }
}
/* 0x46a110, opens a number input without icon at x, y (w x h, flags: 2 sizes it to the digits of maxval, 1 a text
   input of 0x20 characters, 0x30 hidden) in the first free d2_Inputs_arr slot with its d2_Objs_ptr object; returns the object */

int d2_OpenInput(int x, int y, int w, int h, unsigned char flags) {
  int i;
  int obj;
  D2INPUT *in;
  int n, v;
  char fmt[8];
  char buf[16];

  i = 1;
  if (d2_Inputs_arr[1].used) {
    while (d2_Inputs_arr[++i].used)
      ;
    if (i > 0x7f) {
      err_Message("d2_OpenInputIcon(): Too many inputs on screen...");
      return -1;
    }
  }
  in = &d2_Inputs_arr[i];
  in->id = i;
  in->x = x;
  in->y = y;
  in->w = w;
  in->h = h;
  in->maxval = 999;
  in->minval = 0;
  in->value = 0;
  in->mult = 1;
  in->step = 1;
  in->ndigits = 3;
  in->flags = flags;
  in->used = 1;
  in->font = d2_FindPic("_FONT");
  in->icon = -1;
  in->buf = 0;
  obj = d2_NewObject();
  if (flags & 2) {
    n = 0;
    v = in->maxval;
    do {
      if (v <= 0)
        break;
      v /= 10;
      n++;
    } while (n < 10);
    in->ndigits = n;
    sprintf(fmt, "%%0%ii", in->ndigits);
    sprintf(buf, fmt, in->value * in->mult);
    in->w = d2_TextWidth(buf, in->font);
  }
  if (flags & 1)
    in->maxval = 0x20;
  if (flags & 0x30)
    d2_Objs_ptr[obj].hidden = 1;
  d2_Objs_ptr[obj].type = 0x41;
  d2_Objs_ptr[obj].x = in->x;
  d2_Objs_ptr[obj].y = in->y;
  d2_Objs_ptr[obj].w = in->w;
  d2_Objs_ptr[obj].h = in->h;
  d2_Objs_ptr[obj].pic = 0;
  d2_Objs_ptr[obj].input = in->id;
  d2_Objs_ptr[obj].drawFrames = 2;
  d2_Objs_ptr[obj].clipy0 = in->y;
  d2_Objs_ptr[obj].clipx0 = in->x;
  d2_Objs_ptr[obj].clipx1 = in->w + in->x;
  d2_Objs_ptr[obj].clipy1 = in->h + in->y;
  d2_Objs_ptr[obj].data = in;
  in->obj = obj;
  return obj;
}
/* 0x46a360, the same on a window */

int d2_WinOpenInput(int x, int y, int w, int h, unsigned char flags, int win) {
  D2WIN *wn = &d2_WinsTbl[win];
  int obj;

  if (!wn->active)
    return -1;
  if (wn->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
  obj = d2_OpenInput(wn->x + x, wn->y - wn->scrollY + y, w, h, flags);
  d2_AddToDrawOrder(obj, wn);
  d2_Objs_ptr[obj].win = wn;
  d2_Objs_ptr[obj].buf = d2_Objs_ptr[wn->parent].buf;
  d2_Objs_ptr[obj].clipy0 = wn->y;
  d2_Objs_ptr[obj].clipy1 = wn->h + wn->y;
  d2_Objs_ptr[obj].clipx0 = wn->x;
  d2_Objs_ptr[obj].clipx1 = wn->x + wn->w;
  d2_Inputs_arr[d2_Objs_ptr[obj].input].font = wn->font;
  d2_Inputs_arr[d2_Objs_ptr[obj].input].maxw = wn->x - d2_Objs_ptr[obj].x - wn->mr + wn->w;
  wn->objs[wn->nobjs] = obj;
  wn->nobjs++;
  return obj;
}
/* 0x46a4c0, opens a slider: flags 1 vertical, 2 horizontal; pic is the first of the icons for its end caps,
   body and thumb */

int d2_OpenSlider(int x, int y, int len, int p4, int p5, int pic,
                  unsigned int flags) {
  int obj;
  int i, cnt;
  int mw, mh;
  D2PIC *ic0, *ic1, *ic3;
  D2BANK *frame;
  D2SURF desc;

  obj = d2_NewObject();
  ic1 = &d2_Pics[pic + 1];
  ic0 = &d2_Pics[pic];
  ic3 = &d2_Pics[pic + 3];
  if (flags & 1) {
    cnt = len / ic1->h;
    if (len % ic1->h)
      cnt++;
    mh = ic1->h * cnt + ic0->h * 2;
    mw = max(ic1->w, ic0->w);
    mw = max(mw, ic3->w);
    d2_Objs_ptr[obj].w = mw;
    d2_Objs_ptr[obj].h = ic0->h * 2 + len;
  } else if (flags & 2) {
    cnt = len / ic1->w;
    if (len % ic1->w)
      cnt++;
    mw = ic1->w * cnt + ic0->w * 2;
    mh = max(ic1->h, ic0->h);
    mh = max(mh, ic3->h);
    d2_Objs_ptr[obj].w = len + ic0->w * 2;
    d2_Objs_ptr[obj].h = mh;
  }
  d2_Objs_ptr[obj].type = 0x45;
  d2_Objs_ptr[obj].interactive = 1;
  d2_Objs_ptr[obj].x = x;
  d2_Objs_ptr[obj].y = y;
  d2_Objs_ptr[obj].pic = 0;
  d2_Objs_ptr[obj].u.s.value = p4;
  d2_Objs_ptr[obj].u.s.max = p5;
  d2_Objs_ptr[obj].u.s.flags = flags;
  d2_Objs_ptr[obj].u.s.min = p4;
  d2_Objs_ptr[obj].u.s.len = len;
  d2_Objs_ptr[obj].u.s.value2 = p5 / 2;
  d2_Objs_ptr[obj].u.s.firstPic = pic;
/* the TL's D2OBJ has no scale (include/d2_types.h) */
  d2_Objs_ptr[obj].clipy0 = 0;
  d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[obj].clipx0 = 0;
  d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
/* tl:0x45b1f2: the TL keeps no track image; the data is the slider's picture */
  d2_Objs_ptr[obj].data = d2_GetPic(pic);
  return obj;
}
/* 0x46a960, the same on a window */

int d2_WinOpenSlider(int x, int y, int len, int p4, int p5, int pic,
                     unsigned int flags, int win) {
  D2WIN *w;
  int obj;

  if (win >= 0 && win <= 0x60 && (w = &d2_WinsTbl[win])->active) {
    if (w->nobjs >= 0x180) {
      err_Message("Too many objects on window!");
    } else {
      obj = d2_OpenSlider(w->x + x, w->y - w->scrollY + y, len, p4, p5, pic,
                          flags);
      d2_AddToWin(obj, win);
      return obj;
    }
  }
  return -1;
}
/* 0x46aa00, draws a slider (flags 2: horizontal, 1: vertical): track, filled part, thumb, arrows, value */

/* tl:0x45b2a0, the TL's: the track drawn as shape tiles (frame 1 the track, 4 the second value, 2 / 1 the filled
   part; greyed with mode 2 while clickDisabled), the tile counts in d2_HelpX (horizontal) / d2_HelpY (vertical);
   flags 0x400 fills with two quads of the background tile in the value's colour (d2_SetMode5Colour); the arrows
   take frame 6's size when the bank has one, else the thumb's (3); no dirty rectangles; the vertical slider draws
   only its track. Draft (tails, noted): VC6 hoists spr0->h and the frame 0 (`push ecx`) above the greyed test where
   the image pushes 0 and loads spr0->h in each arm (+0x942); operand / load order in the arrows' x sums and in the
   vertical loops' y (fild / imul order, +0x10de); every spelling of the sums tried compiles the same. Round 13:
   the image's greyed arm takes spr0->h in eax and copies it to ecx (tl:0x45bbfd mov ecx, eax), its plain arm in
   ecx: the arms start differently, so no head merge; ours picks ecx in both (the scratch rover one step apart)
   and VC6 hoists the common head. The masked compare shows no statement of the image's missing: the 11 bytes
   are such copies (also tl:0x45c2e3) and load orders. Round 43: the vertical loops' y is the image's
   `fild w->h; fsub pos; fisub spr0->h; fiadd (spr1->h * k + w->y)` (tl:0x45c3bb) with the float part
   parenthesised; the function is 4688 against its room 4704 until the greyed arm's head (+0x942) is found: the
   image evaluates the subtrahends of `(spr3->h - spr0->h) / 2` and `(spr3->w - spr1->w) / 2` first (the
   eviction `mov ecx, eax`, tl:0x45bbfd; tl:0x45c3cd), ours the minuends; no spelling, cast or declaration
   order found gives that order (notes/tl-layout-deferred.md, round 43). Round 45 (tools/c1ids): every
   remaining difference is an operand order decided by the residues (id & 3) of field-address temporaries; the
   oracle (C2's hash hooked) gives the image's bytes under five residue relations. `x = w->x;` before the three
   clip / hit tests and `(flen = (float)len) - pos1` move the value-number walk so that four of them hold (2257 ->
   554, size back at the room); round 46: the spr1->w / spr3->w pair of the vertical loops and the w->y / w->h
   pair need two more walk entries anywhere between w->x's and spr3->h's first entries, or the equivalent; the
   `(float)` around the quotient in the first pos1 arm's tile count and in n (one cvt entry each: c1ids solve,
   code-neutral otherwise) gives the image's bytes. Ours: the image only shows the operand orders; the same cast
   in the other pos1 arm instead is byte too, the cast on every tile count is not (notes/tl-layout-deferred.md,
   round 46) */
void d2_DrawSlider(int id, D2SURF *surf) {
  D2OBJ *w;
  D2SHP *spr0, *spr1, *spr3, *spr6;
  void *sprites;
  unsigned int flags;
  int len, value, max, min, range;
  float flen, pos1, pos2, t;
  int hilo = 0, hihi = 0;
  int k, n, mx, ip, dy, tx, ty, tw, x, x1, y1;
  unsigned char color;
  struct D2QUAD *q;
  unsigned char rgb[3];
  char buf2[32];
  char buf[512];

  sprites = d2_Objs_ptr[id].data;
  w = &d2_Objs_ptr[id];
  spr1 = d2_GetFrame(sprites, 1);
  spr0 = d2_GetFrame(sprites, 0);
  spr3 = d2_GetFrame(sprites, 3);
  spr6 = d2_GetFrame(sprites, 6);
  value = w->u.s.value;
  max = w->u.s.max;
  flags = w->u.s.flags;
  min = w->u.s.min;
  len = w->u.s.len;
  range = max - min;
  if (range == 0) {
    pos1 = pos2 = (float)min;
  } else {
    float scale = (float)len / range;
    pos1 = (value - min) * scale;
    pos2 = (w->u.s.value2 - min) * scale;
  }
  if (pos1 > 0.0f && pos1 < 1.0f)
    pos1 = 1.0f;
  if (pos2 > 0.0f && pos2 < 1.0f)
    pos2 = 1.0f;
  if (flags & 2) {
    x = w->x;
    d2_SetClipRect(x, surf->top, spr0->w + x + len, surf->bottom);
    if ((flen = (float)len) - pos1 > 0.0f && !(flags & 8)) {
      d2_HelpX = (int)(flen / spr1->w + 1.0f);
      if (max == min)
        d2_HelpX = 1;
      if (w->clickDisabled) {
        for (k = 0; k < d2_HelpX; k++)
          d2_DrawShapeMode2(spr1->w * k + spr0->w + w->x,
                            (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 1);
      } else {
        for (k = 0; k < d2_HelpX; k++)
          d2_DrawShape(spr1->w * k + spr0->w + w->x,
                       (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 1);
      }
    }
    if (!(flags & 0x400)) {
      if ((flags & 0x10) && pos2 > 0.0f) {
        d2_SetClipRect(w->x, surf->top, (int)(spr0->w + w->x + pos2),
                       surf->bottom);
        d2_HelpX = (int)(pos2 / spr1->w + 1.0f);
        for (k = 0; k < d2_HelpX; k++)
          d2_DrawShape(spr1->w * k + spr0->w + w->x,
                       (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 4);
        d2_SetClipRect(w->x, surf->top, spr0->w + w->x + len, surf->bottom);
      }
      if (pos1 > 0.0f) {
        if (!(flags & 8)) {
          d2_SetClipRect(spr0->w + w->x, surf->top,
                         (int)(spr0->w + w->x + pos1), surf->bottom);
          d2_HelpX = (int)((float)(pos1 / spr1->w) + 1.0f);
          if (w->clickDisabled) {
            for (k = 0; k < d2_HelpX; k++)
              d2_DrawShapeMode2(spr1->w * k + spr0->w + w->x,
                                (spr3->h - spr1->h) / 2 + w->y, surf, sprites,
                                2);
          } else {
            for (k = 0; k < d2_HelpX; k++)
              d2_DrawShape(spr1->w * k + spr0->w + w->x,
                           (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 2);
          }
          d2_SetClipRect(w->x, surf->top, spr0->w + w->x + len, surf->bottom);
        } else {
          d2_SetClipRect(spr0->w + w->x, surf->top,
                         (int)(spr0->w + w->x + pos1), surf->bottom);
          d2_HelpX = (int)(pos1 / spr1->w + 1.0f);
          if (w->clickDisabled) {
            for (k = 0; k < d2_HelpX; k++)
              d2_DrawShapeMode2(spr1->w * k + spr0->w + w->x,
                                (spr3->h - spr1->h) / 2 + w->y, surf, sprites,
                                1);
          } else {
            for (k = 0; k < d2_HelpX; k++)
              d2_DrawShape(spr1->w * k + spr0->w + w->x,
                           (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 1);
          }
        }
      }
      d2_SetClipRect(w->x, surf->top, w->x + spr0->w * 2 + len, surf->bottom);
    } else {
      dd_RGB(0xff, 0x80, 0);
      t = (float)(pos1 / flen * 2.0);
      if (t < 1.0) {
        rgb[0] = 0xc4 - (int)(-24.0f * t);
        rgb[1] = (int)(220.0f * t);
        rgb[2] = (int)(t * 0.0f);
      } else {
        t -= 1.0;
        rgb[0] = 0xdc - (int)(194.0 * t);
        rgb[1] = 0xdc - (int)(135.0 * t);
        rgb[2] = (int)(t * 0.0);
      }
      d2_SetMode5Colour(rgb[0], rgb[1], rgb[2]);
      q = d2_QueueQuad(w->x, (spr3->h - spr1->h) / 2 + w->y, w->w, w->h,
                       d2_BackgroundTile->tex, 0);
      if (q)
        d2_SetQuadColour(q, 1, 1, 1);
      d2_SetClipRect(spr0->w + w->x, surf->top, (int)(spr0->w + w->x + pos1),
                     surf->bottom);
      q = d2_QueueQuad(spr0->w + w->x, (spr3->h - spr1->h) / 2 + w->y,
                       (int)pos1, w->h, d2_BackgroundTile->tex, 0);
      if (q)
        d2_SetQuadColour(q, rgb[0], rgb[1], rgb[2]);
      x = w->x;
      d2_SetClipRect(x, surf->top, spr0->w + x + len, surf->bottom);
      if (!(flags & 8)) {
        n = (int)((float)(flen / spr1->w) + 1.0f);
        for (k = 0; k < n; k++)
          d2_DrawShape(spr1->w * k + spr0->w + w->x,
                       (spr3->h - spr1->h) / 2 + w->y, surf, sprites, 1);
      }
      d2_SetClipRect(w->clipx0, w->clipy0, w->clipx1, w->clipy1);
    }
    if (!(flags & 0x20)) {
      if (d2_PointerObj == w->id && !(flags & 0x40)) {
        if (w->buf && w->buf->loaded)
          mx = d2_PointerXVal;
        else
          mx = d2_iMouseX;
        if (spr6) {
          if (mx >= w->x && mx < spr6->w + w->x)
            hilo = 1;
          else if (mx >= w->w - spr6->w + w->x && mx < w->w + w->x)
            hihi = 1;
        } else {
          x = w->x;
          if (mx >= x && mx < spr3->w + x)
            hilo = 1;
          else if (mx >= w->w - spr3->w + x && mx < w->w + x)
            hihi = 1;
        }
      }
      w->hilo = hilo;
      w->hihi = hihi;
      if (w->greyed) {
        d2_DrawShapeMode2(w->x, (spr3->h - spr0->h) / 2 + w->y, surf, sprites,
                          0);
        if (!d2_DrawShapeMode2(spr0->w + w->x + len,
                               (spr3->h - spr0->h) / 2 + w->y, surf, sprites, 5))
          d2_DrawShapeMode2(spr0->w + w->x + len,
                            (spr3->h - spr0->h) / 2 + w->y, surf, sprites, 0);
      } else {
        d2_DrawShape(w->x, (spr3->h - spr0->h) / 2 + w->y, surf, sprites, 0);
        if (!d2_DrawShape(spr0->w + w->x + len, (spr3->h - spr0->h) / 2 + w->y,
                          surf, sprites, 5))
          d2_DrawShape(spr0->w + w->x + len, (spr3->h - spr0->h) / 2 + w->y,
                       surf, sprites, 0);
      }
      if (hilo) {
        if (spr6)
          d2_DrawShapeMode3(w->x, (spr3->h - spr0->h) / 2 + w->y, surf,
                            sprites, 6);
        else
          d2_DrawShapeMode3(w->x, (spr3->h - spr0->h) / 2 + w->y, surf,
                            sprites, 3);
      } else if (hihi) {
        d2_SetClipRect(w->clipx0, w->clipy0, w->clipx1, w->clipy1);
        if (spr6)
          d2_DrawShapeMode3(w->w - spr6->w + w->x,
                            (spr6->h - spr0->h) / 2 + w->y, surf, sprites, 7);
        else
          d2_DrawShapeMode3(w->w - spr3->w + w->x,
                            (spr3->h - spr0->h) / 2 + w->y, surf, sprites, 3);
      }
    }
    if (!(flags & 0x48)) {
      ip = (int)pos1;
      d2_DrawShape(spr0->w - spr3->w / 2 + ip + w->x, w->y, surf, sprites, 3);
      if (w->list[0]) {
        d2_ListCopyItem(id, value, buf);
        if (w->font)
          d2_SetFont(w->font);
        else
          d2_SetFont(d2_DefaultFont + 1);
        d2_DrawTextBox(spr0->w - spr3->w / 2 + ip + w->x,
                       spr3->h / 2 - d2_FontHeight_val / 2 + w->y + 1, spr3->w,
                       spr3->h, surf, buf, 8);
      } else {
        if (w->font)
          d2_SetFont(w->font);
        else
          d2_SetFont(d2_DefaultFont + 1);
        x1 = spr0->w - spr3->w / 2 + ip + w->x;
        y1 = spr3->h / 2 - d2_FontHeight_val / 2 + w->y + 2;
        if (flags & 0x1000)
          sprintf(buf, "%i%%", value);
        else if (flags & 0x800)
          sprintf(buf, "%i%%", (int)(value * 100.0f / max + 0.5));
        else
          sprintf(buf, "%i", value);
        d2_DrawTextBox(x1, y1, spr3->w, spr3->h, surf, buf, 8);
      }
    }
    if (flags & 4) {
      d2_SetClipRect(0, 0, surf->w, surf->h);
      if (w->font)
        d2_SetFont(w->font);
      else if (w->win)
        d2_SetFont(w->win->font);
      else
        d2_SetFont(d2_DefaultFont + 1);
      if (w->dirty) {
        itoa(value, buf2, 10);
        d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
        d2_DrawText((int)pos1 + w->x, w->y - 0x10, surf, buf2, 0);
      }
      sprintf(buf2, "%i", min);
      dy = (d2_FontHeight_val - spr0->h) / 2 - 1;
      d2_DrawText(w->x - d2_TextWidth(buf2, d2_CurrentFont) - 4, w->y - dy,
                  surf, buf2, 0);
      sprintf(buf2, "%i", max);
      d2_DrawText(w->w + w->x + 4, w->y - dy, surf, buf2, 0);
    }
    if (w->label[0]) {
      color = 8;
      d2_SetClipRect(0, 0, surf->w, surf->h);
      if (w->font)
        d2_SetFont(w->font);
      else
        d2_SetFont(d2_DefaultFont + 1);
      tx = w->x;
      ty = w->y - 0xd;
      tw = w->w;
      if (flags & 0x80) {
        tw = d2_TextWidth(w->label, d2_DefaultFont);
        ty = w->y;
        tx = w->x - tw - 0x18;
        color = 0x10;
      }
      d2_DrawTextBox(tx, ty, tw, 0x20, surf, w->label, color);
    }
  } else if (flags & 1) {
    flen = (float)len;
    if (flen - pos1 > 0.0f && !(flags & 8)) {
      d2_HelpY = (int)(flen / spr1->h + 1.0f);
      for (k = 0; k < d2_HelpY; k++)
        d2_DrawShape((spr3->w - spr1->w) / 2 + w->x,
                     (k - 1) * spr1->h + spr0->h + w->y, surf, sprites, 1);
    }
    if ((flags & 0x10) && pos2 > 0.0f) {
      d2_SetClipRect(w->x, spr0->h + w->y, w->w + w->x,
                     w->y - spr0->h + w->h);
      d2_HelpY = (int)(pos2 / spr1->h + 1.0f);
      for (k = 0; k < d2_HelpY; k++)
        d2_DrawShape((spr3->w - spr1->w) / 2 + w->x,
                     (int)((w->h - pos2 - spr0->h) + (spr1->h * k + w->y)), surf,
                     sprites, 4);
    }
    if (pos1 > 0.0f) {
      d2_SetClipRect(w->x, (int)(w->h - spr0->h + w->y - pos1), w->w + w->x,
                     w->h - spr0->h + w->y);
      d2_HelpY = (int)(pos1 / spr1->h + 1.0f);
      for (k = 0; k < d2_HelpY; k++)
        d2_DrawShape((spr3->w - spr1->w) / 2 + w->x,
                     (int)((w->h - pos1 - spr0->h) + (spr1->h * k + w->y)), surf,
                     sprites, 1);
    }
  }
  w->dirty = 0;
}
/* 0x46bc70, sets the widget's label (label, 0x3f bytes) */

void d2_SetLabel(int id, char *s) { strncpy(d2_Objs_ptr[id].label, s, 0x3f); }
/* 0x46bca0, sets the widget's item list: the n strings joined as "a|b|c|" */

void d2_SetList(int id, int n, ...) {
  D2OBJ *w;
  va_list ap;
  int i;

  w = &d2_Objs_ptr[id];
  w->list[0] = 0;
  va_start(ap, n);
  for (i = 0; i < n; i++) {
    strcat(w->list, va_arg(ap, char *));
    strcat(w->list, "|");
  }
  va_end(ap);
}
/* 0x46bd30, copies item idx of the widget's list to out */

void d2_ListCopyItem(int id, int idx, char *out) {
  char buf[1024];
  char *p, *q;
  int i;

  i = 0;
  strcpy(buf, d2_Objs_ptr[id].list);
  p = buf;
  q = strchr(buf + 1, '|');
  for (; i < idx; i++) {
    if (!q)
      return;
    p = q;
    q = strchr(q + 1, '|');
  }
  if (q) {
    *q = 0;
    strcpy(out, p);
  }
}
/* 0x46bdd0, sets the slider's flags (u.s.flags) */

void d2_SetSliderFlags(int id, int flags) { d2_Objs_ptr[id].u.s.flags = flags; }
/* 0x46be00, creates a slider widget */

int d2_CreateSlider(int x, int y, int kind, char *caption) {
  int id;

  id = d2_NewObject();
  d2_Objs_ptr[id].type = 9;
  d2_Objs_ptr[id].interactive = 1;
  d2_Objs_ptr[id].style = 3;
  d2_Objs_ptr[id].x = x;
  d2_Objs_ptr[id].h = d2_Pics[kind].h;
  d2_Objs_ptr[id].y = y;
  d2_Objs_ptr[id].pic = kind;
  d2_Objs_ptr[id].clipy0 = 0;
  d2_Objs_ptr[id].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[id].clipx0 = 0;
  d2_Objs_ptr[id].clipx1 = d2_ScreenWidth;
  d2_Objs_ptr[id].font = d2_DefaultFont;
  d2_Objs_ptr[id].data = d2_GetPic(kind);
  d2_SetCaption(id, caption);
  d2_AddRefcount(kind);
  return id;
}
/* 0x46bf10, creates a slider in a dialog (position relative to the dialog) */

int d2_WinCreateSlider(int x, int y, int kind, char *caption, int dlg) {
  int id;

  id = d2_CreateSlider(d2_WinsTbl[dlg].x + x, d2_WinsTbl[dlg].y + y, kind, caption);
  d2_AddToWin(id, dlg);
  return id;
}
/* 0x46bf60, draws a button: left cap, right cap, the middle tiled, then the caption */

void d2_DrawButton(int id, D2SURF *surf) {
  D2OBJ *w;
  D2SHP *l, *r, *m;
  unsigned int style;
  void *sprites;
  int len, i;
  int frame = 0;
/* tl:0x45c7e1: a byte */
  unsigned char color = 8;

  w = &d2_Objs_ptr[id];
  style = w->style;
  if ((style & 2) && !d2_FocusedInput) {
    if ((&d2_Objs_ptr[d2_PointerObj] == w || w->checked) && !w->clickDisabled) {
      if (style & 1)
        d2_Objs_ptr[id].highlighted = 1;
    } else if (style & 1)
      d2_Objs_ptr[id].highlighted = 0;
  }
  if (!(style & 2) && w->checkable && !w->clickDisabled)
    w->highlighted = w->checked;
  if (w->highlighted)
    color = 10;
  else if (w->greyed)
    color = 9;
  d2_SetFont(w->font);
  sprites = w->data;
  l = d2_GetFrame(sprites, 0);
  r = d2_GetFrame(sprites, 1);
  m = d2_GetFrame(sprites, 2);
  len = w->w - r->w - l->w;
  if (w->highlighted)
    frame = 3;
  d2_DrawShape(w->x, w->y, surf, sprites, frame);
  d2_DrawShape(w->w - r->w + w->x, w->y, surf, sprites, frame + 1);
  d2_SetClipRect(w->x + l->w - 1, d2_ClipTop, w->x + l->w + len, d2_ClipBottom);
  for (i = 0; i < len / m->w + 0.5; i++)
    d2_DrawShape(m->w * i + w->x + l->w, w->y, surf, sprites, frame + 2);
  d2_DrawTextBox(w->x, (l->h >> 1) - d2_FontHeight_val / 2 + 1 + w->y, w->w, w->h,
                 surf, w->u.text, color);
}
/* 0x46c1d0, centres an object (flag centred) horizontally on its window or on the screen */

void d2_CenterObj(int obj) {
#ifdef _MSC_VER
  /* clang-format off */
  void d2_MoveObj();  /* @original: no prototype here: d2_MoveObj (short x, y) is defined below; the call pushes promoted ints (movsx).
     Not standard C (an empty-parentheses declaration is not compatible with short parameters), and no conforming
     spelling keeps the bytes: an old-style definition makes the game units' and d2.c's other calls (16-bit sums
     under the short prototype) push promoted ints too (17 functions fell), and under the short prototype VC6 loads
     o->y as a word (`mov dx,word`) however the argument is spelled (a cast, an int local). */
/* clang-format on */
#else
  void d2_MoveObj(int x, int y, int obj); /* the TL's takes ints (defined below) */
#endif
  D2OBJ *o = &d2_Objs_ptr[obj];
  int x, y;

  if (o->centred) {
    if (o->win) {
      x = o->win->w / 2 - o->w / 2 + o->win->x;
      y = o->y;
    } else {
      x = d2_ScreenWidth / 2 - o->w / 2;
      y = o->y;
    }
    d2_MoveObj(x, y, obj);
  }
}
/* 0x46c260, sets the width of an object and centres it again */

void d2_SetObjWidth(int obj, int w) {
  d2_Objs_ptr[obj].w = w;
  d2_CenterObj(obj);
}
/* 0x46c290, opens an object with w x h 16-bit pixels of its own, copied from src if given */

/* tl:0x45cac0: the pixels go into a 16-bit (R5G6B5) texture of their own, row by row */
int d2_OpenRaw(int x, int y, int w, int h, void *src) {
  int obj, i;
  D2SURF desc;
  D2SURF *s;
  char *p;

  obj = d2_NewObject();
  d2_Objs_ptr[obj].type = 0x47;
  d2_Objs_ptr[obj].x = x;
  d2_Objs_ptr[obj].y = y;
  d2_Objs_ptr[obj].h = h;
  d2_Objs_ptr[obj].w = w;
  d2_Objs_ptr[obj].pic = -1;
  d2_Objs_ptr[obj].clipy0 = 0;
  d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[obj].clipx0 = 0;
  d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
  D3_ZERO(&desc, sizeof(desc));
  desc.w = w;
  desc.h = h;
  desc.format = D3DFMT_R5G6B5;
  d2_Objs_ptr[obj].u.raw = (unsigned short *)d2_MakeSurface(&desc, 0);
  s = (D2SURF *)d2_Objs_ptr[obj].u.raw;
  if (d2_LockSurface(s) != 0) {
    for (i = 0; i < h; i++) {
      p = (char *)src + w * 2 * i;
      memcpy(s->bits + s->pitch * i, p, w * 2);
    }
    d2_UnlockSurface((D2SURF *)d2_Objs_ptr[obj].u.raw);
  }
  return obj;
}
/* 0x46c390, the same on a window */

int d2_WinOpenRaw(int x, int y, int w, int h, void *src, int win) {
  int obj;

  obj = d2_OpenRaw(d2_WinsTbl[win].x + x, d2_WinsTbl[win].y + y, w, h, src);
  d2_AddToWin(obj, win);
  return obj;
}
/* 0x46c3f0, copies the pixels of a raw object to the surface (clipped at the top and bottom) */

/* tl:0x45cca0: the object's texture as a quad, at full brightness */
void d2_DrawRaw(int obj, D2SURF *surf) {
  D2OBJ *o = &d2_Objs_ptr[obj];
  RECT r;
  struct D2QUAD *q;

  r.left = 0;
  r.right = ((D2SURF *)o->u.raw)->texW;
  r.top = 0;
  r.bottom = ((D2SURF *)o->u.raw)->texH;
  q = d2_QueueQuad(o->x, o->y, o->w, o->h, ((D2SURF *)o->u.raw)->tex, &r);
  if (q != 0)
    d2_SetQuadColour(q, 0xff, 0xff, 0xff);
}
/* 0x46c490, makes a radio button group of the n objects given; -1 if there is no free group */

int d2_CreateRadioGroup(int n, ...) {
  va_list ap;
  int i;
  int j;

  for (i = 0; i < 8; i++)
    if (!d2_arRadios[i].n)
      break;
  if (i >= 8)
    return -1;
  if (n > 0x20) {
    err_Message("d2_CreateRadioGroup: Too many objecthandles...");
    return -1;
  }
  d2_arRadios[i].n = n;
  d2_arRadios[i].sel = -1;
  va_start(ap, n);
  for (j = 0; j < n; j++) {
    d2_arRadios[i].objs[j] = va_arg(ap, int);
    d2_Objs_ptr[d2_arRadios[i].objs[j]].checkable = 1;
    d2_Objs_ptr[d2_arRadios[i].objs[j]].style &= ~2;
  }
  va_end(ap);
  return i;
}
/* 0x46c560, adds an object to a radio button group (the first one gets selected) */

void d2_RadioAdd(int g, int obj) {
  d2_arRadios[g].objs[d2_arRadios[g].n] = obj;
  d2_Objs_ptr[obj].checkable = 1;
  d2_Objs_ptr[obj].style &= ~2;
  d2_arRadios[g].n++;
  if (d2_arRadios[g].sel == -1)
    d2_RadioSelect(g, 0);
}
/* 0x46c600, frees a radio button group */

void d2_RadioClear(int g) { memset(&d2_arRadios[g], 0, sizeof(D2RADIO)); }
/* 0x46c630, selects button sel of a radio button group */

void d2_RadioSelect(int g, int sel) {
  int i;

  for (i = 0; i < d2_arRadios[g].n; i++)
    if (i != sel)
      d2_SetObjValue(d2_arRadios[g].objs[i], 0);
    else
      d2_SetObjValue(d2_arRadios[g].objs[i], 1);
  d2_arRadios[g].sel = sel;
}
/* 0x46c6a0, the selected button of a radio button group */

int d2_RadioGetSel(int g) { return d2_arRadios[g].sel; }
/* 0x46c6c0, keyboard / pointer navigation through a menu (arrow keys, enter) */

void d2_MenuNavigate(menu) int menu;
{
  int count, cur, sel, i, id;
  D2OBJ *o;

  count = d2_arRadios[menu].n;
  if (count <= 0)
    return;
  cur = d2_arRadios[menu].sel;
  sel = d2_arRadios[menu].sel;
  if (d2_PointerMoved == 0) {
    if (d2_LastPointerX != dm_L.x || d2_LastPointerY != dm_L.y) {
      d2_PointerMoved = 1;
      goto check;
    }
  } else {
  check:
    if (d2_FocusedInput == 0) {
      for (i = 0; i < count; i++) {
        if (d2_arRadios[menu].objs[i] == d2_PointerObj &&
            ((d2_arRadios[menu].flags & 1) == 0 || dm_L.lup != 0))
          sel = i;
      }
      if (sel == cur)
        d2_PointerMoved = 0;
    }
  }
  if (dii_Last == DIK_UP || (dm_L.wup != 0 && d2_PointerWinVisible == -1)) {
    sel--;
    d2_PointerMoved = 0;
    d2_LastPointerX = dm_L.x;
    d2_LastPointerY = dm_L.y;
    if (sel < 0)
      sel = count - 1;
    sel = sel % count;
    if (dm_L.wup != 0) {
      o = &d2_Objs_ptr[d2_arRadios[menu].objs[sel]];
/* tl:0x45d0a1: in double */
      di_SetMousePos((int)(o->w * 0.5 + o->x), (int)(o->h * 0.5 + o->y));
    }
  } else if (dii_Last == DIK_DOWN ||
             (dm_L.wdown != 0 && d2_PointerWinVisible == -1)) {
    sel++;
    d2_PointerMoved = 0;
    d2_LastPointerX = dm_L.x;
    d2_LastPointerY = dm_L.y;
    if (sel < 0)
      sel = count - 1;
    sel = sel % count;
    if (dm_L.wdown != 0) {
      o = &d2_Objs_ptr[d2_arRadios[menu].objs[sel]];
/* tl:0x45d0a1: in double */
      di_SetMousePos((int)(o->w * 0.5 + o->x), (int)(o->h * 0.5 + o->y));
    }
  }
  if (sel != -1) {
    if (sel < 0)
      sel = d2_arRadios[menu].n - 1;
    sel = sel % d2_arRadios[menu].n;
    if (sel != d2_arRadios[menu].sel || d2_PointerMoved == 0)
      d2_RadioSelect(menu, sel);
    if (dii_Last == DIK_RETURN) {
      dm_L.lclick = 1;
      dii_Last = 0;
      id = d2_arRadios[menu].objs[sel];
      d2_PointerObj = id;
      o = &d2_Objs_ptr[id];
      if (o->type == 9)
/* tl:0x45d159: 1 or 2, as d2_HitTest */
        d2_ClickId = ((unsigned char)o->style & 0x10) ? 1 : 2;
      else
        d2_ClickId = o->pic;
    }
  } else {
    if (d2_arRadios[menu].sel != -1)
      d2_RadioSelect(menu, -1);
  }
}
/* 0x46c9e0, forwards to d2_RemoveObj (removes the object) */

void d2_DeleteObject(int obj) { d2_RemoveObj(obj); }
/* 0x46c9f0, takes a free object and puts it into the draw order list */

int d2_NewObject(void) {
  int n, i;
  D2OBJ *o;

  n = d2_FindFreeObj();
  if (n == -1)
    return -1;
  o = &d2_Objs_ptr[n];
  for (i = 0x2ff; i >= 0; i--)
    if (d2_DrawOrder[i]) {
      i++;
      if (i >= 0)
        goto found;
      break;
    }
  i = 0;
found:
  d2_DrawOrder[i] = o;
  if (n > d2_HighestObj)
    d2_HighestObj = n;
  d2_Objs_ptr[n].used = 1;
  return n;
}
/* 0x46ca60, one more user of a picture (a frame counts for its base picture) */

void d2_AddRefcount(int pic) {
  D2PIC *p = &d2_Pics[pic];

  if ((p->type == 5 || p->type == 8) && p->offset == 0)
    pic = p->base;
  d2_Pics[pic].refs++;
  d2_Pics[pic].lastuse = d3_Time;
}
/* 0x46cac0, one user less */

void d2_SubRefcount(int pic) {
  D2PIC *p = &d2_Pics[pic];
  int *r;

  if ((p->type == 5 || p->type == 8) && p->offset == 0)
    pic = p->base;
  r = &d2_Pics[pic].refs;
  if (*r > 0)
    (*r)--;
  else
    err_Message("d2_SubRefcount: invalid refcount!");
}
/* 0x46cb20, creates an object showing a picture at x, y */

/* tl:0x45d2e0. Each case returns n itself (the exe's case 5 / 8 breaks to the final return): the reference in that
   block lifts n's priority from 51 to 74, above set's 56, so n takes ebp before set does and pic ebx (c2trace
   --prio; with the break ours had pic in ebp and n in ebx; the exe's n has a third use in its record index) */
int d2_OpenPic(int x, int y, int pic) {
  int n;
  D2OBJ *o;
  void *data = 0;
  int real, p;
  D2BANK *set;
  D2PICHDR11 *set17;
  D2SHP *spr;

  if (pic > d2_NPics)
    return -1;
  n = d2_NewObject();
  o = &d2_Objs_ptr[n];
  if (n >= 0x300)
    return -1;
  d2_GetPicEx(pic, &data, &real);
  o->data = data;
  p = real;
  o->pic = p;
  o->type = d2_Pics[p].type;
/* tl:0x45d36d: dwords, and the default font (tl:0x45d39c) */
  o->x = x;
  o->y = y;
  o->clipx0 = d2_ClipLeft;
  o->clipx1 = d2_ClipRight;
  o->clipy0 = d2_ClipTop;
  o->clipy1 = d2_ClipBottom;
  o->drawFrames = 2;
  o->font = d2_DefaultFont;
  d2_AddRefcount(p);
  if (o->type == 8)
    o->interactive = 1;
  o->icon = -1;
  o->iconx = 0;
  o->icony = 0;
  switch (o->type) {
  case 1:
    set = (D2BANK *)d2_Objs_ptr[n].data;
    o->w = set->w;
    o->h = set->h;
    return n;
  case 4:
    d2_Objs_ptr[n].input = d2_StartAnim(x, y, d2_Objs_ptr[n].data, 0);
    set = (D2BANK *)d2_Objs_ptr[n].data;
    d2_Objs_ptr[n].w = set->w;
    d2_Objs_ptr[n].h = set->h;
    return n;
  case 0x11:
    set17 = (D2PICHDR11 *)d2_Objs_ptr[n].data;
/* tl:0x45d46f: signed */
    d2_Objs_ptr[n].w = (short)set17->w;
    d2_Objs_ptr[n].h = (short)set17->h;
    d2_Objs_ptr[n].input = 2;
    return n;
  case 5:
  case 8:
    o->input = d2_PicShift;
    set = (D2BANK *)d2_Objs_ptr[n].data;
    spr = d2_GetFrame(set, d2_Objs_ptr[n].input);
    o->w = spr->w;
    o->h = spr->h;
    o->captionX = -1;
    o->captionY = -1;
    o->picW = set->w;
    o->picH = set->h;
    d2_Objs_ptr[n].shadowX = 8;
    d2_Objs_ptr[n].shadowY = 8;
    return n;
  }
  return n;
}
/* 0x46cd80, thunk */

int d2_CreatePicObj(int x, int y, int pic) { return d2_OpenPic(x, y, pic); }

void d2_MoveObj(int x, int y, int obj);

/* 0x46cda0, moves an object (and, for a window, the objects on it) to x, y and recomputes its clip rectangle. d2.h
   does not declare it (d2_CenterObj above calls it unprototyped under VC6, gfx.c with int parameters, both pushing
   ints); cm.h does, for the game units */
void d2_MoveObj(int x, int y, int obj) {
  D2OBJ *o;
  D2WIN *win, *w;
  int type, n, i, id;
  int oldx, oldy;

  type = d2_Objs_ptr[obj].type;
  o = &d2_Objs_ptr[obj];
  o->x = x;
  o->y = y;
  o->shadowX = 8;
  o->shadowY = 8;
  if (type != 0x40) {
    o->clipy0 = 0;
    o->clipy1 = d2_ScreenHVar;
    o->clipx0 = 0;
    o->clipx1 = d2_ScreenWidth;
  } else {
    o->clipy0 = y;
    o->clipy1 = o->h + y;
    o->clipx0 = x;
    o->clipx1 = o->w + x;
  }
  win = o->win;
  if (win) {
    o->clipy0 = max(win->y, o->clipy0);
    o->clipy1 = min(win->h + win->y, o->clipy1);
    o->clipy1 = min(o->clipy1, d2_ScreenHVar);
    o->clipx0 = max(win->x, o->clipx0);
    o->clipx1 = min(win->w + win->x, o->clipx1);
    o->clipx1 = min(o->clipx1, d2_ScreenWidth);
  }
  switch (type) {
  case 0x41:
    d2_Inputs_arr[o->input].x = x;
    d2_Inputs_arr[o->input].y = o->y;
    break;
  case 0x40:
    n = o->input;
    w = &d2_WinsTbl[n];
    oldx = w->x;
    oldy = w->y;
/* tl:0x45d6ae: x first */
    w->x = x;
    w->y = y;
    if (o->clipx1 > d2_ScreenWidth)
      o->clipx1 = d2_ScreenWidth;
    if (o->clipy1 > d2_ScreenHVar)
      o->clipy1 = d2_ScreenHVar;
    for (i = 0; i < w->nobjs; i++) {
      id = w->objs[i];
      d2_MoveObj(d2_Objs_ptr[id].x - oldx + w->x, d2_Objs_ptr[id].y - oldy + w->y, id);
    }
    break;
  case 4:
/* tl:0x45d720: both read back from the object */
    d2_Anims[o->input].x = o->x;
    d2_Anims[o->input].y = o->y;
    break;
  }
}
/* 0x46cfd0, redraws a picture and flips */

/* tl:0x45d750, the TL's: the picture becomes the background d2_DrawObjects draws first (d2_BackgroundTex, its
   reference held in d2_BackgroundPic) */
void d2_ShowPicture(int pic) {
  if (d2_BackgroundTex)
    d2_HidePicture();
  d2_GetPicEx(pic, &d2_BackgroundTex, &d2_BackgroundPic);
  d2_AddRefcount(d2_BackgroundPic);
}
/* tl:0x45d790 (TL only), takes the background picture away: releases its reference and forgets it and its
   texture (main_CloseLoadingScreen, main_Menue, main_HostNetworkGame, main_EndRound, lobby, cm's cutscenes, the TL's
   d2_ShowPicture before a new one). The name is ours */

void d2_HidePicture(void) {
  if (d2_BackgroundPic != -1)
    d2_SubRefcount(d2_BackgroundPic);
  d2_BackgroundPic = -1;
  d2_BackgroundTex = 0;
}
/* not in the TL: the exe's d2_DrawPic (0x46d040, the only caller of d2_AddDirty here) is not in the image and
   no TL code calls it */
/* 0x46d220, draws the caption of an object (style bit 4: below it, bit 0x20: with a sprite behind) */

void d2_DrawObjCaption(D2OBJ *o) {
  unsigned char flags; /* tl:0x45d7ed, a byte */
  int x, y, font;

  if (o->caption[0] == 0 || (o->style & 0x40) != 0)
    return;
  flags = 8;
  if (o->greyed)
    flags = 9;
  if (o->rightAligned)
    flags |= 0x10;
  if (o->textShadow)
    flags |= 4;
  if (o->style & 8)
    flags |= 0x20;
  x = o->captionX != -1 ? o->x + o->captionX : o->x;
  if (o->captionY != -1)
    y = o->y + o->captionY;
  else
    y = o->y - 0x10;
  font = o->capfont;
  if (font == 0)
    font = d2_DefaultFont + 1;
  d2_SetFont(font);
  if (o->style & 0x20) {
/* tl:0x45d864: the queued quads first, then the caption texture over the picture */
    d2_FlushQuads(0, 0, 0);
    d2_DrawTexNow(o->x, o->y, o->picW, o->picH, d2_CaptionTex->d3dtex, 0.5f);
  }
  if (o->style & 4) {
    d2_DrawTextBox(o->x - 0x30, o->y + o->h, o->picW + 0x60, o->h,
                   d2_ScreenSurf, o->caption, flags);
    return;
  }
  d2_DrawTextBox(x - 0x30, y, o->picW + 0x60, o->h, d2_ScreenSurf, o->caption,
                 flags);
}
/* 0x46d3d0, draws all objects in drawing order, each clipped to its windows */

/* tl:0x45d900, the TL's: full (1 from d2_DrawAll and sv_SceneLoadProgress, (mask & 0x40) == 0 from sv_RunFrame)
   clears the whole screen, else only the bands above and below the 3D viewport; the objects go into the quad
   queue (no dirty rectangles, no type 0x11 / 0x44 objects, no frame inset of the window clip), then the pointer at
   d2_PointerOffX / Y, the queue flushed and the fades drawn */
void d2_DrawObjects(int full) {
  D2OBJ *o, *p;
  D2WIN *win;
  D2BANK *pic;
  int i, x, y, x0, x1, y0, y1, yy, mode, font, tx, ty, tw, th;
  float scale, scale5;
  D2VIEWPORT8 vp;

  i = 0;
  d2_PendingCaptionWin = 0;
  d2_PendingCaptionObj = 0;
  d2_StepAnims();
  vp.X = 0;
  vp.Y = 0;
  vp.Width = d2_ScreenWidth;
  vp.Height = d2_ScreenHVar;
  vp.MinZ = 0.0f;
  vp.MaxZ = 1.0f;
  d8_Device->lpVtbl->SetViewport(d8_Device, &vp);
  if (full)
    d8_Device->lpVtbl->Clear(d8_Device, 0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
  else {
    D2RECT8 rects[2];
    DWORD n = 0;


    if (d3d_Viewport.Y > 0) {
      rects[0].x1 = 0;
      rects[0].x2 = d2_ScreenWidth;
      rects[0].y1 = 0;
      rects[0].y2 = d3d_Viewport.Y;
      n = 1;
    }
    if (d3d_Viewport.Height < d2_ScreenHVar - d3d_Viewport.Y) {
      rects[n].x1 = 0;
      rects[n].x2 = d2_ScreenWidth;
      rects[n].y1 = d3d_Viewport.Y + d3d_Viewport.Height;
      rects[n].y2 = d2_ScreenHVar;
      n++;
    }
    if (n)
      d8_Device->lpVtbl->Clear(d8_Device, n, rects, D3DCLEAR_TARGET, 0, 1.0f, 0);
  }
  if (d2_BackgroundTex) {
    d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
    d2_DrawShape(0, 0, d2_ScreenSurf, d2_BackgroundTex, 0);
  }
  for (; d2_DrawOrder[i] && i < 0x2fe; i++) {
    o = d2_DrawOrder[i];
    x = o->x;
    y = o->y;
    if ((!o->buf || !o->buf->loaded) && o->used && !o->disabled) {
      x0 = o->clipx0;
      x1 = o->clipx1;
      y0 = o->clipy0;
      y1 = o->clipy1;
      for (win = o->win; win; win = p->win) {
        p = &d2_Objs_ptr[win->parent];
        if (p->clipx0 > x0)
          x0 = p->clipx0;
        if (p->clipx1 < x1)
          x1 = p->clipx1;
        if (p->clipy0 > y0)
          y0 = p->clipy0;
        if (p->clipy1 < y1)
          y1 = p->clipy1;
      }
      if (d2_PendingCaptionObj &&
          (o->win != d2_PendingCaptionWin || !d2_PendingCaptionObj->win)) {
        d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
        d2_DrawObjCaption(d2_PendingCaptionObj);
        d2_PendingCaptionWin = o->win;
        d2_PendingCaptionObj = 0;
      }
      d2_SetClipRect(x0, y0, x1, y1);
      switch (o->type) {
      case 1:
        if (o->icon != -1) {
          pic = d2_GetPic(o->icon);
          d2_DrawShape(o->x + o->iconx, o->y + o->icony, d2_ScreenSurf, pic, d2_PicShift);
        }
        if (o->style & 2) {
          if ((&d2_Objs_ptr[d2_PointerObj] == o || o->checked) && !o->clickDisabled) {
            if (o->style & 1)
              o->highlighted = 1;
          } else if (o->style & 1)
            o->highlighted = 0;
        }
        if (o->picScale != 0 && o->picScale != 1 && o->picScale != -1) {
          scale = d2_ScaleFactors[o->picScale + 2];
          if (o->highlighted)
            d2_DrawShapeScaledLit(x, y, d2_ScreenSurf, o->data, 0, scale, 1);
          else
            d2_DrawShapeScaledLit(x, y, d2_ScreenSurf, o->data, 0, scale, 0);
        } else {
          if (!o->darkened)
            d2_DrawShape(x, y, d2_ScreenSurf, o->data, 0);
          if (o->highlighted)
            d2_DrawShapeMode3(x, y, d2_ScreenSurf, o->data, 0);
          else if (o->darkened)
            d2_DrawShape(x, y, d2_ScreenSurf, o->data, 0);
          else if (o->greyed)
            d2_DrawShapeMode2(x, y, d2_ScreenSurf, o->data, 0);
        }
        break;
      case 4:
        d2_DrawAnim(o->input, d2_ScreenSurf);
        break;
      case 5:
      case 8:
        if (o->icon != -1) {
          pic = d2_GetPic(o->icon);
          d2_DrawShape(o->x + o->iconx, o->y + o->icony, d2_ScreenSurf, pic, d2_PicShift);
        }
        if (&d2_Objs_ptr[d2_PointerObj] != o && !o->checked) {
          if (o->style & 1)
            o->highlighted = 0;
        } else if (o->style & 1)
          o->highlighted = 1;
        if (o->picScale != 0 && o->picScale != 1 && o->picScale != -1) {
          scale5 = d2_ScaleFactors[o->picScale + 2];
          if (o->highlighted)
            d2_DrawShapeScaledLit(x, y, d2_ScreenSurf, o->data, o->input, scale5, 1);
          else
            d2_DrawShapeScaledLit(x, y, d2_ScreenSurf, o->data, o->input, scale5, 0);
        } else {
          if (o->highlighted)
            d2_DrawShapeMode3(x, y, d2_ScreenSurf, o->data, o->input);
          else if (o->greyed && o->fillFraction == 0.0f)
            d2_DrawShapeMode2(x, y, d2_ScreenSurf, o->data, o->input);
          else
            d2_DrawShape(x, y, d2_ScreenSurf, o->data, o->input);
          if (o->fillFraction != 0.0f) {
            pic = o->data;
            yy = (int)((1.0f - o->fillFraction) * o->h) + y;
            if (y1 < yy)
              yy = y1;
            d2_SetClipRect(x0, y0, x1, yy);
            d2_DrawShapeMode2(x, y, d2_ScreenSurf, pic, o->input);
            d2_SetClipRect(x0, y0, x1, y1);
            if (d2_PointerObj != o->id) {
              char buf[64];

              sprintf(buf, "%i%%",
                      (int)((o->fillFraction > 1.0 ? 1.0 : o->fillFraction) * 100.0));
              d2_SetFont(d2_DefaultFont + 1);
              d2_DrawTextBox(o->x, o->y + o->h - 15, pic->w, o->h, d2_ScreenSurf, buf, 0x28);
            }
          }
        }
        if (o->u.text[0]) {
          int w;

          if (o->font)
            d2_SetFont(o->font);
          if (p)
            d2_SetClipRect(x0, y0, x1, y1);
          else
            d2_SetClipRect(0, 0, 800, 600);
          mode = 0;
          if (o->highlighted)
            mode = 2;
          else if (o->greyed)
            mode = 1;
          if (o->centred)
            mode |= 8;
          if (o->rightAligned)
            mode |= 0x10;
          d2_GetObjPicSize(o->id, &tw, &th);
          if (o->captionX != -1) {
            tx = o->x + o->captionX;
            w = o->w;
          } else {
            tx = o->x + tw + 6;
            w = o->w;
          }
          if (o->captionY != -1)
            ty = o->y + o->captionY;
          else
            ty = o->y - 1;
          d2_DrawTextBox(tx, ty, w, o->h, d2_ScreenSurf, o->u.text, mode);
        }
        if (o->caption[0] && &d2_Objs_ptr[d2_PointerObj] == o && !d2_FocusedInput &&
            !(o->style & 0x40) && !o->clickDisabled) {
          d2_PendingCaptionObj = o;
          d2_PendingCaptionWin = o->win;
        }
        break;
      case 0x40:
        if (o->drawFrames > 0)
          d2_DrawWindow(o->input, d2_ScreenSurf);
        break;
      case 0x41:
        d2_DrawInput(o->input, d2_ScreenSurf);
        break;
      case 0x43:
        if (o->drawFrames > 0 && !o->hidden) {
          if (o->style & 2) {
            if (&d2_Objs_ptr[d2_PointerObj] == o || o->checked) {
              if (o->style & 1)
                o->highlighted = 1;
            } else if (o->style & 1)
              o->highlighted = 0;
          }
          if (o->drawFrames == 2)
            o->drawFrames = 1;
          font = d2_CurrentFont;
          d2_SetFont(o->font);
          mode = 0;
          if (o->highlighted)
            mode = 2;
          else if (o->greyed)
            mode = 1;
          if (o->centred)
            mode |= 8;
          if (o->rightAligned)
            mode |= 0x10;
          if (o->textShadow)
            mode |= 4;
          d2_DrawTextBox(o->x, o->y, o->w, o->h, d2_ScreenSurf, o->text, mode);
          o->h = d2_TextDrawnH;
          d2_SetFont(font);
        }
        break;
      case 0x45:
        if (o->win)
          d2_SetSurfaceClip(o->clipx0, o->clipy0, o->win->w, o->win->h, d2_ScreenSurf);
        d2_DrawSlider(o->id, d2_ScreenSurf);
        d2_SetSurfaceClip(0, 0, d2_ScreenWidth, d2_ScreenHVar, d2_ScreenSurf);
        break;
      case 9:
        d2_DrawButton(o->id, d2_ScreenSurf);
        break;
      case 0x47:
        o->clipy0 = y0;
        o->clipy1 = y1;
        d2_DrawRaw(o->id, d2_ScreenSurf);
        break;
      }
    }
    d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
  }
  if (d2_PendingCaptionObj) {
    d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
    d2_DrawObjCaption(d2_PendingCaptionObj);
    d2_PendingCaptionWin = 0;
    d2_PendingCaptionObj = 0;
  }
  if (d2_FocusedInput && (d2_FocusedInput->flags & 0x80) &&
      d2_FocusedInput->value != -1 &&
      d2_FocusedInput->maxval > d2_FocusedInput->minval && dm_L.lhold)
    d2_DrawFrame(d2_FocusedInput, d2_ScreenSurf);
  d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
  d2_DrawMousePointer(d2_PointerOffX, d2_PointerOffY);
  d2_FlushQuads(0, 0, 0);
  d2_DrawFades();
  d2_FontPic = d2_GetPic(d2_FindPic("_FONT"));
  d2_FontHeight_val = 0x18;
  d2_FrameCounter++;
}
/* 0x46e150, draws all objects and shows the frame */

void d2_DrawAll(void) {
/* tl:0x45e420 */
  d2_DrawObjects(1);
  dd_Flip();
}
/* 0x46e190, window (type 0x40 object) under the point, -1 if there is none */

int d2_FindWindowAt(int x, int y) {
  int i, busy;
  D2OBJ *o;

  d2_PointerWin = -1;
  for (i = 0x2ff; i >= 0; i--) {
    busy = 0;
    o = d2_DrawOrder[i];
    if (o) {
      if (o->buf)
        busy = o->buf->loaded;
      if (x >= o->x && x <= o->x + o->w && y >= o->y && y <= o->y + o->h &&
          !busy && y >= o->clipy0 && y <= o->clipy1 && !o->clickDisabled &&
          !o->disabled && d2_Objs_ptr[o->id].type == 0x40) {
        d2_PointerWin = o->input;
        break;
      }
    }
  }
  return d2_PointerWin;
}
/* 0x46e260, hit test through the textures of the 3D views: the object under the point on a texture */

int d2_HitTestViews(int x, int y) {
  D2VIEW *v;
  TSTEXTURE *t;
  D2WIN *win;
  D2OBJ *o;
  char *s;
  float u, w;
  int n, j, k, i, px;

  d2_PointerXVal = 0;
  d2_PtrYVal = 0;
  d2_szNamePointerTex[0] = 0;
  for (n = 0; n < 0x30; n++) {
    v = &d2_Views_jzo5[n];
    if (v->active && v->loaded && v->shown) {
      for (j = 0; j < 2; j++) {
        if (j == 0)
          s = v->tex1;
        else if (j == 1)
          s = v->tex2;
        else
          continue;
/* tl:0x45e538: no 5 pixels down */
        if (*s && (t = tex_Find(s)) != NULL &&
            d3_ScreenToUV((float)x, (float)y, 0, t, &u, &w)) {
          px = (int)(u * t->size);
          y = (int)(w * t->size);
          if (j == 1)
            y += 0x100;
          d2_PointerXVal = px;
          d2_PtrYVal = y;
          strcpy(d2_szNamePointerTex, (char *)t);
          for (k = v->nwins - 1; k >= 0; k--) {
            win = &d2_WinsTbl[v->wins[k]];
            for (i = 0; i < win->nobjs; i++) {
              o = &d2_Objs_ptr[win->objs[i]];
              if (px >= o->x && px <= o->x + o->w && y >= o->y &&
                  y <= o->y + o->h) {
                if (o->type != 0x40) {
                  d2_PointerObj = win->objs[i];
                  if (o->win)
                    d2_PointerWin = o->win->id;
                  return o->pic;
                }
                d2_PointerWin = o->input;
              }
            }
          }
          d2_PointerObj = -1;
          return -1;
        }
      }
    }
  }
  return -1;
}
/* 0x46e460, the object under the pointer: sets d2_PointerObj / 714 / 72c / 730, returns its unk08 */

int d2_HitTest(int x, int y) {
  int i, busy, ret;
  int x0, x1, y0, y1;
  D2OBJ *o, *p;
  D2WIN *win;

  d2_FindWindowAt(x, y);
  d2_PointerWinVisible = -1;
  d2_HitObjId = -1;
  for (i = 0x2ff; i >= 0; i--) {
    busy = 0;
    o = d2_DrawOrder[i];
    if (o) {
      if (o->buf)
        busy = o->buf->loaded;
      if (x >= o->x && x <= o->x + o->w && y >= o->y && y <= o->y + o->h &&
          !busy && y >= o->clipy0 && y <= o->clipy1 && !o->clickDisabled &&
          !o->disabled && d2_Objs_ptr[o->id].type == 0x40 &&
          d2_WinsTbl[o->input].visible) {
        d2_PointerWinVisible = o->input;
        break;
      }
    }
  }
  for (i = 0x2ff; i >= 0; i--) {
    o = d2_DrawOrder[i];
    busy = 0;
    if (o) {
      if (o->buf)
        busy = o->buf->loaded;
      if (x >= o->x && x <= o->x + o->w && y >= o->y && y <= o->y + o->h &&
          !busy) {
        win = o->win;
        if (win) {
          p = &d2_Objs_ptr[win->parent];
          x0 = win->x > p->clipx0 ? win->x : p->clipx0;
          x1 = win->x + win->w < p->clipx1 ? win->x + win->w : p->clipx1;
          y0 = win->y > p->clipy0 ? win->y : p->clipy0;
          y1 = win->y + win->h < p->clipy1 ? win->y + win->h : p->clipy1;
        } else {
          x0 = o->clipx0;
          x1 = o->clipx1;
          y0 = o->clipy0;
          y1 = o->clipy1;
        }
        if (y >= y0 && y <= y1 && x >= x0 && x <= x1 && !o->disabled &&
            (o->interactive || o->checkable || o->type == 0x41 ||
             o->hitTestable)) {
          if (!o->clickDisabled) {
            d2_HitObjId = d2_PointerObj = o->id;
            if (o->win)
              d2_PointerWin = o->win->id;
            if (o->type == 9) {
/* tl:0x45e90f: 1 when bit 0x10 is set, else 2 */
              return ((unsigned char)o->style & 0x10) ? 1 : 2;
            }
            return o->pic;
          }
          if (d2_HitObjId == -1)
            d2_HitObjId = o->id;
          d2_PointerObj = -1;
        }
      }
    }
  }
  ret = d2_HitTestViews(x, y);
  if (ret == -1)
    ret = d2_PointerObj = -1;
  return ret;
}
/* 0x46e710, removes object obj: frees what its type owns, unlinks it from its window and the draw list,
   marks its rectangle dirty and clears the entry */

void d2_RemoveObj(int obj) {
  D2OBJ *o;
  D2WIN *w;
  D2INPUT *in;
  int i, n;

  o = &d2_Objs_ptr[obj];
  if (!o->used)
    return;
  switch (o->type) {
  case 0x43:
    if (o->text)
      mem_Free(o->text);
    break;
  case 4:
    d2_FreeAnim(o->input);
    break;
  case 0x40:
    d2_CloseWindow(o->input);
    break;
  case 0x41:
    in = &d2_Inputs_arr[o->input];
    if (d2_FocusedInput == &d2_Inputs_arr[o->input])
      d2_FocusedInput = 0;
    if (in->icon != -1)
      d2_SubRefcount(in->icon);
    memset(in, 0, sizeof(D2INPUT));
    break;
  case 0x45:
/* the TL's slider has no track image (include/d2_types.h) */
    break;
  case 9:
    if (o->win)
      o->win->sizedObjCount = 0;
    break;
  case 0x47:
/* tl:0x45ea06: the raw object's texture surface (d2_OpenRaw) */
    if (o->u.raw)
      d2_FreeSurface((D2SURF *)o->u.raw);
    break;
  }
  if (o->type < 0x40)
    d2_SubRefcount(o->pic);
  w = o->win;
  if (w) {
    n = w->nobjs;
    i = 0;
    while (i < n && w->objs[i++] != obj)
      ;
    i--;
    if (i != n)
      memmove(&w->objs[i], &w->objs[i + 1], (n - i) * 4);
    w->nobjs--;
  }
/* no dirty rectangles in the TL */
  if (o->buf && o->buf->loaded)
    d2_AddShape(o->x, o->y, o->w, o->h, o->buf);
  for (i = 0; i < 0x2ff; i++) {
    if (d2_DrawOrder[i] == o) {
      if (i == 0x2ff)
        d2_DrawOrder[0x2ff] = 0;
      else
        memmove(&d2_DrawOrder[i], &d2_DrawOrder[i + 1], (0x2fe - i) * 4);
      break;
    }
  }
  if (obj == d2_HighestObj)
    d2_HighestObj = obj - 1;
  memset(&d2_Objs_ptr[obj], 0, sizeof(D2OBJ));
  d2_Objs_ptr[obj].id = obj;
}
/* 0x46e990, clears the screen (fades drawn), flips, clears both surfaces again */

/* tl:0x45eb70, the TL's: the device cleared, the background picture taken away */
void d2_ClearScreen(void) {
  d8_Device->lpVtbl->Clear(d8_Device, 0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
  if (d2_BackgroundTex)
    d2_HidePicture();
}
/* 0x46ea10, width in pixels of text in the font with index font ('~' is skipped) */

int d2_TextWidth(char *text, int font) {
  D2BANK *f;
  D2SHP *g;
  int i, w, len;
  unsigned char c;
  w = 0;
  len = strlen(text);
  f = d2_GetPic(font);
  for (i = 0; i < len; i++) {
    c = text[i];
    if (c != '~') {
      g = d2_GetFrame(f, c);
      if (i != 0 && text[i - 1] != ' ')
        w -= g->kern;
      if (c != ' ')
        w += g->adv + d2_LetterGap;
      else
        w += g->adv + d2_SpaceWidth + d2_LetterGap;
    }
  }
  return d2_LetterGap + w;
}
/* 0x46ead0, draws the pieces of text collected in d2_TextSegs_tbl in one line at y of window win, starting at x and
   ending at right: justified by the window's flags (0x80: spread, 0x40: right, 0x100: centered), pieces move
   right past the objects of the window; "$T" jumps to a position, "$H" draws with a second pass, "$[" "$]" draw
   glyph 0 */
/* tl:0x45ec70, the TL's: flag 0x20 skips two more objects; "$[" and "$]" draw glyphs 0 and 1 of the headline
   picture of the current font (d2_TextCursorPic's slot, see d2_Open); a coloured piece in font 0x55 / 0x56 is drawn
   in 0x53 / 0x54; "$H" draws mode 3 alone; each letter drawn brings the next quad forward (d2_QuadZ). The image
   stores -1 at tl:0x45ec93 into [esp + 0x2c] with two pushes pending: frame offset 0x24, font's slot (tl:0x45eef1
   stores d2_CurrentFont at [esp + 0x34] with four pushed), so font = -1 at the top; the in-loop start reads
   w->flags as a dword (tl:0x45ee04 mov eax, [ebp + 0x14]; movsx esi, al): saved = w->flags again. The per-piece
   resets skip = 0 / glyph = -1 stand behind start (round 46): the image reads text[0] into al and schedules the two
   stores around the compare (tl:0x45ee17 mov al, [edi + d2_TextSegs_tbl]; mov [esp + 0x58], 0; cmp al, 0x24;
   mov [esp + 0x60], -1); in front of start they gave another allocation (the segment offset j * 0x10c in memory
   with savings 0 instead of edi through the head, 48 bytes over the room) */
void d2_DrawTextLine(int a, int y, D2SURF *surf, int win, char nojustify,
                     int flags, int x, int right) {
  D2WIN *w;
  D2OBJ *o;
  D2SHP *g;
  D2BANK *gfont;
  int (*draw)(int, int, D2SURF *, D2BANK *, int); /* the glyph an int: the image zero-extends c for draw too
                                                    (tl:0x45f102 and esi, 0xff; tl:0x45f12e push esi) */
  int pos, gap, extra, saved, total, start, glyph, i, j, k, hl, savedflags, font;
  char skip;
  unsigned char
      c; /* a glyph byte: the original zero-extends it into d2_GetFrame's index */

  total = 0;
  extra = 0;
  hl = 0;
  font = -1;
  w = &d2_WinsTbl[win];
  gap = d2_SpaceWidth;
  savedflags = w->flags;
  if (flags != 0)
    w->flags = flags;
  if (d2_LayoutMode != 1) {
    for (i = 0; i < d2_TextSegCount; i++)
      total += d2_TextSegs_tbl[i].w;
    saved = w->flags;
    if ((signed char)saved & 8)
      start = 1;
    else
      start = 0;
    if (saved & 0x20)
      start += 2;
    for (k = start; k < w->nobjs; k++) {
      o = &d2_Objs_ptr[w->objs[k]];
      if (o->hidden == 0 && d2_FontHeight_val + y > o->y && y < o->y + o->h &&
          flags != 0x40)
        total += 6 + o->w + d2_LetterGap;
    }
    pos = x;
    if ((saved & 0x80) && d2_TextSegCount > 1 && nojustify == 0) {
      k = right - total - x;
      extra = k % (d2_TextSegCount - 1);
      gap = k / (d2_TextSegCount - 1);
    } else if (saved & 0x40)
      pos = right - (d2_TextSegCount - 1) * gap - total;
    else if (saved & 0x100)
      pos = x + (right - (d2_TextSegCount - 1) * gap - total - x) / 2;
    for (j = 0; j < d2_TextSegCount; j++) {
      saved = w->flags;
      if ((signed char)saved & 8)
        start = 1;
      else
        start = 0;
      if (saved & 0x20)
        start += 2;
      skip = 0;
      glyph = -1;
      if (d2_TextSegs_tbl[j].text[0] == '$') {
        switch (d2_TextSegs_tbl[j].text[1]) {
        case 'T':
          pos = d2_TextSegs_tbl[j].w;
          skip = 1;
          break;
        case 'H':
          hl = 1;
        case 'M':
          skip = 1;
          break;
        case '[':
          gfont = d2_GetPic(d2_TextCursorPic + (d2_CurrentFont - d2_DefaultFont) * 2);
          glyph = 0;
          break;
        case ']':
          gfont = d2_GetPic(d2_TextCursorPic + (d2_CurrentFont - d2_DefaultFont) * 2);
          glyph = 1;
        }
      }
      if (d2_TextSegs_tbl[j].flags & 0x40) {
        d2_SetTextColour(d2_TextSegs_tbl[j].r, d2_TextSegs_tbl[j].g, d2_TextSegs_tbl[j].b);
        draw = d2_DrawShapeMode5;
        font = d2_CurrentFont;
        if (d2_CurrentFont == 0x55)
          d2_SetFont(0x53);
        else if (d2_CurrentFont == 0x56)
          d2_SetFont(0x54);
      } else
        draw = d2_DrawShape;
      if (!skip) {
        for (k = start; k < w->nobjs; k++) {
          o = &d2_Objs_ptr[w->objs[k]];
          if (o->hidden == 0) {
            while (1) {
              if (!(d2_TextSegs_tbl[j].w + pos > o->x && pos < o->x + o->w + 6 &&
                    d2_FontHeight_val + y > o->y && y < o->y + o->h &&
                    flags != 0x40))
                break;
              pos = o->x + o->w + 6;
            }
          }
        }
        if (glyph != -1) {
          g = d2_GetFrame(gfont, glyph);
          if (d2_DrawShape(pos, y, surf, gfont, glyph))
            pos += g->adv + d2_LetterGap;
        } else {
          /* the image reads the segment's text indexed at every use and calls strlen in each loop test,
             compared signed (tl:0x45f032 test ecx, ecx; jle, tl:0x45f0c4 cmp ebp, ecx; jl) */
          if (hl) {
            for (i = 0; i < (int)strlen(d2_TextSegs_tbl[j].text); i++) {
              c = d2_TextSegs_tbl[j].text[i];
              if (c != '~') {
                g = d2_GetFrame(d2_FontPic, c);
                if (i != 0)
                  pos -= g->kern;
                if (d2_DrawShapeMode3(pos, y, surf, d2_FontPic, c))
                  pos += g->adv + d2_LetterGap;
              }
              if (pos > right)
                break;
            }
          } else {
            for (i = 0; i < (int)strlen(d2_TextSegs_tbl[j].text); i++) {
              c = d2_TextSegs_tbl[j].text[i];
              if (c != '~') {
                g = d2_GetFrame(d2_FontPic, c);
                if (i != 0)
                  pos -= g->kern;
                if (draw(pos, y, surf, d2_FontPic, c)) {
                  pos += g->adv + d2_LetterGap;
                  d2_QuadZ--;
                }
              }
              if (pos > right)
                break;
            }
          }
          hl = 0;
        }
      }
      if (c != '~' && !skip) {
        pos += gap;
        if (extra != 0) {
          pos++;
          extra--;
        }
      }
      if ((d2_TextSegs_tbl[j].flags & 0x40) && d2_CurrentFont != font)
        d2_SetFont(font);
    }
    d2_TextSegCount = 0;
  }
  w->flags = savedflags;
}
/* 0x46f000, draws text at (x, y) in the font "_FONT"; flags 4: shadow, 2 and 1: extra passes; '~' is skipped;
   stops at the right screen edge; leaves the size drawn in d2_TextDrawnW / d2_TextDrawnH */

/* tl:0x45f240, the TL's: no shadow pass, one draw per letter (mode 3, mode 2 or plain); i is signed */
void d2_DrawText(int x, int y, D2SURF *surf, char *text, unsigned char flags) {
  D2SHP *g;
  int i;
  int x0;
  unsigned char c;

  x0 = x;
  if (d2_FontPic == 0)
    d2_FontPic = d2_GetPic(d2_FindPic("_FONT"));
  d2_FontHeight_val = d2_FontPic->h;
  for (i = 0; i < (int)strlen(text); i++) {
    c = text[i];
    g = d2_GetFrame(d2_FontPic, c);
    x -= g->kern;
    if (c != '~') {
      if (c != ' ') {
        if (flags & 2)
          d2_DrawShapeMode3(x, y, surf, d2_FontPic, c);
        else if (flags & 1)
          d2_DrawShapeMode2(x, y, surf, d2_FontPic, c);
        else
          d2_DrawShape(x, y, surf, d2_FontPic, c);
        x += g->adv + d2_LetterGap;
      } else
        x += d2_SpaceWidth;
    }
    if (x >= d2_ScreenWidth)
      break;
  }
  d2_TextDrawnH = d2_FontHeight_val;
  d2_TextDrawnW = x - x0;
}
/* 0x46f180, sets the text colour (a, b, c) of the 5-bit modes */

void d2_SetTextColour(unsigned char a, unsigned char b, unsigned char c) {
  d2_SetMode5Colour(a, b, c);
}
/* 0x46f1a0, draws text word-wrapped into the box x, y, w, h (flags 8: centered, 0x10: right aligned, 4 / 2 / 1:
   shadow and extra passes, 0x40: colored, 0x20 / 0x80: background sprite, 0x80 keeps the box on the screen,
   0x100: box is given); with surf 0 it only measures. Leaves left edge, top and size in d2_TextDrawnW..74 */

void d2_DrawTextBox(int x, int y, int w, int h, D2SURF *surf, char *text,
                    unsigned int flags) {
  char lines[16][0x60];
/* the glyph passed as an int, as to d2_DrawShapeMode2 / 3 (tl:0x45f4ec pushes the same register) */
  int (*draw)(int, int, void *, void *, int);
  D2SHP *g;
  char *sp, *p;
  int lw, len, pos, ln, wd, x0, y0, bx, bw, bh, vis, sw, yy, k, wl,
      n, j, i, cx;
  unsigned char c;

  lw = 0;
  x0 = x;
  y0 = y;
  d2_TextDrawnW = 0;
  d2_TextDrawnH = 0;
  d2_TextLeft = 9999;
  d2_TextTop = y;
  if (d2_FontPic == 0)
    d2_FontPic = d2_GetPic(d2_FindPic("_FONT"));
  d2_FontHeight_val = d2_FontPic->h;
  memset(lines, 0, sizeof(lines));
  if (surf != 0 && (flags & 0xa0)) {
    vis = 1;
/* tl:0x45f458: the box is always measured (no flag 0x100) */
    d2_DrawTextBox(x, y, w, h, 0, text, flags);
    bw = d2_TextDrawnW - d2_TextLeft + x;
    bx = d2_TextLeft;
    bh = d2_TextDrawnH;
    yy = d2_TextTop;
    if (flags & 0x80) {
      sw = d2_ScreenWidth;
      if (bx + bw > sw) {
        bx = sw - bw;
        x = sw - d2_TextDrawnW;
        x0 = x;
        d2_TextLeft = x;
      }
      if (yy + bh > d2_ScreenHVar) {
        yy = d2_ScreenHVar - bh;
        y = yy;
        y0 = yy;
        d2_TextTop = yy;
      }
    }
    if (yy + bh < d2_ClipTop)
      vis = 0;
    if (yy > d2_ClipBottom)
      vis = 0;
    if (yy < d2_ClipTop) {
      bh = d2_ClipTop - yy;
      yy = d2_ClipTop;
    }
    if (yy + bh > d2_ClipBottom)
      bh = d2_ClipBottom - yy;
/* tl:0x45f516: the black texture as a quad under the text */
    if (vis)
      d2_DrawTexNow(bx, yy, bw, bh, d2_CaptionTex->d3dtex, 0.7f);
    d2_TextDrawnW = bw;
    d2_TextDrawnH = bh;
  }
  pos = 0;
  ln = 0;
  if (flags & 0x40)
    draw = d2_DrawShapeMode5;
  else
    draw = d2_DrawShape;
  len = strlen(text);
  if (len > 0) {

    do {
      strcpy(lines[ln], text + pos);
      sp = strchr(lines[ln], ' ');
      if (sp)
        *sp = 0;
      else
        sp = strchr(lines[ln], 0);
      pos = pos + (sp - lines[ln]) + 1;
      wd = d2_TextWidth(lines[ln], d2_CurrentFont);
      x += wd;
      lw += wd;
      if (pos <= len) {
        lw += d2_SpaceWidth;
        x += d2_SpaceWidth;
      }
      ln++;
      if (x >= x0 + w || pos >= len || sp[-1] == '~') {
        if (lw > w) {
          wl = strlen(lines[ln - 1]);
          lw -= wd;
          for (k = wl; k >= 0; k--) {
            if (lines[ln - 1][k] == '~' || lines[ln - 1][k] == '-') {
              if (lines[ln - 1][k] == '~')
                lines[ln - 1][k] = '-';
              lines[ln - 1][k + 1] = 0;
              if (d2_TextWidth(lines[ln - 1], d2_CurrentFont) + lw <= w)
                break;
            }
          }
          if (k < 0) {
            if (ln >= 2) {
              lw = 0;
              pos += -1 - wl;
              ln--;
              for (j = 0; j < ln; j++) {
                lw += d2_TextWidth(lines[j], d2_CurrentFont);
                lw += d2_SpaceWidth;
              }
              lw -= d2_SpaceWidth;
            } else
              lw += wd;
          } else {
            pos += k - wl;
            lw = 0;
            for (j = 0; j < ln; j++) {
              lw += d2_TextWidth(lines[j], d2_CurrentFont);
              lw += d2_SpaceWidth;
            }
            lw -= d2_SpaceWidth;
          }
        } else
          lw -= d2_SpaceWidth;
        if ((flags & 8) && lw <= w)
          cx = (w - lw) / 2 + x0;
        else if (flags & 0x10)
          cx = x0 - lw + w;
        else
          cx = x0;
        yy = y;
        if (d2_TextLeft >= cx)
          d2_TextLeft = cx;
        for (n = 0; n < ln; n++) {
          i = 0;
/* tl:0x45f5eb: signed */
          if (i < (int)strlen(lines[n])) {
            p = lines[n];
            /* @original: a test VC6 folds only after its loop optimizer; it keeps p from
               being an induction variable merged into i, so p's store lands behind the
               strlen guard as in the original (no code is left) */
            if (p == lines[n])
              do {
                c = *p;
                if (c != '~') {
                  g = d2_GetFrame(d2_FontPic, c);
                  if (i != 0)
                    cx -= g->kern;
                  if (c != ' ') {
/* tl:0x45f49e: no shadow, one draw per letter; a plain one brings the next quad forward */
                    if (surf != 0) {
                      if (flags & 2)
                        d2_DrawShapeMode3(cx, yy, surf, d2_FontPic, c);
                      else if (flags & 1)
                        d2_DrawShapeMode2(cx, yy, surf, d2_FontPic, c);
                      else if (draw(cx, yy, surf, d2_FontPic, c))
                        d2_QuadZ--;
                    }
                    cx += g->adv + d2_LetterGap;
                  }
                }
                if (cx > x0 + w + d2_LetterGap) {
                  yy += d2_FontHeight_val;
                  cx = x0;
                }
                i++;
                p++;
              } while (i < (int)strlen(lines[n]));
          }
          if (cx - x0 > d2_TextDrawnW)
            d2_TextDrawnW = cx - x0;
          cx += d2_SpaceWidth;
        }
        x = x0;
        y += d2_FontHeight_val;
        lw = 0;
        ln = 0;
      }
    } while (pos < len);
  }
  if (d2_TextDrawnH <= y - y0)
    d2_TextDrawnH = y - y0;
}
/* 0x46f840, scrolls a window one step (scrollStep pixels) towards its target, follows its scroll bar and moves its
   objects by the change */

void d2_ScrollWindow(int win) {
  D2WIN *w = &d2_WinsTbl[win];
  D2OBJ *o;
  int i, id, v, f;

  if (w->scrollRemY < 0) {
    w->scrollY -= w->scrollStep;
    w->scrollRemY += w->scrollStep;
    if (w->scrollRemY > 0) {
      w->scrollY += w->scrollRemY;
      w->scrollRemY = 0;
    }
    if (w->scrollY < 0) {
      w->scrollY = 0;
      w->scrollRemY = 0;
    }
  } else if (w->scrollRemY > 0) {
    w->scrollY += w->scrollStep;
    w->scrollRemY -= w->scrollStep;
    if (w->scrollRemY < 0) {
      w->scrollY += w->scrollRemY;
      w->scrollRemY = 0;
    }
    if (w->scrollY > w->contentHeight) {
      w->scrollY = w->contentHeight;
      w->scrollRemY = 0;
    }
  }
  if (w->scrollRemX < 0) {
    w->scrollX -= w->scrollStep;
    w->scrollRemX += w->scrollStep;
    if (w->scrollRemX > 0) {
      w->scrollX += w->scrollRemX;
      w->scrollRemX = 0;
    }
  } else if (w->scrollRemX > 0) {
    w->scrollX += w->scrollStep;
    w->scrollRemX -= w->scrollStep;
  }
/* the TL's D2WIN has no scrollBar, cornerObj, extraObj (include/d2_types.h) */
  if (w->scrollY != w->appliedScrollY || w->scrollX != w->appliedScrollX) {
    f = w->flags;
    if ((signed char)f & 8)
      i = 1;
    else
      i = 0;
    if (f & 0x20)
      i += 2;
    for (; i < w->nobjs; i++) {
      id = w->objs[i];
      o = &d2_Objs_ptr[id];
      d2_MoveObj(o->x - w->scrollX + w->appliedScrollX,
                 o->y - w->scrollY + w->appliedScrollY, id);
      if (o->type == 0x11)
        o->input = 2;
    }
  }
  w->appliedScrollY = w->scrollY;
  w->appliedScrollX = w->scrollX;
}
/* 0x46fad0, gives all buttons (type 9) of a window the width of the widest one plus 8 (at least 0x80) and
   centres them */

void d2_LayoutButtons(int win) {
  D2WIN *w = &d2_WinsTbl[win];
  D2OBJ *o;
  int i, max = 0;

  for (i = 0; i < w->nobjs; i++) {
    o = &d2_Objs_ptr[w->objs[i]];
    if (o->type == 9 && o->w > max)
      max = o->w;
  }
  max += 8;
  if (max < 0x80)
    max = 0x80;
  for (i = 0; i < w->nobjs; i++) {
    o = &d2_Objs_ptr[w->objs[i]];
    if (o->type == 9) {
      o->centred = 1;
      d2_SetObjWidth(w->objs[i], max);
    }
  }
}
/* 0x46fba0, lays out and draws the text of window win onto surf: words are wrapped (at '~' and '-' too) and
   collected in d2_TextSegs_tbl, d2_DrawTextLine draws each line. Commands start with '%' or '$' and an optional
   digit n: A (new line, n lines high), N / Y (paragraph, half line), < > (right / left margin n "M"s),
   T (tab), B Z R L (spread, centered, right, left), F (font n, FF: color n), C (clear), M, [ ], i (picture
   or button), l, m / mt (inputs), t (text of an input); the arguments of i, l, m, t come from w->args.
   The TL's (tl:0x45fc20): no frame inset, 12 pixels kept for a scroll bar, no '$' case, the headline glyph's width
   for $[ / $], colour 2 0x60 0x60 0xdc, the scroll bar's buttons skipped in the object walk, the int d2_MoveObj.
   The image loads w->flags once as a dword (tl:0x460f98, `movsx ecx, al` for the signed byte test, `test al,
   0x20`): with both tests on (signed char)w->flags ours loads the byte (mov al); a copy of the flags in the int k
   gives the dword load (round 18, kept below). The object walk's hit test (tl:0x460fef..0x461017) sums o->x + o->w
   into the register holding the o->x it compared (ecx) from o->w loaded into edx first; see the comment there. */

void d2_DrawWindowText(D2SURF *surf, int win) {
  char tmp1[256];
  char tmp2[256];
  char errbuf[256];
  char buf128[128];
  char word[256];
  int c3, c2, c1, c0;
  int bottom, hasinputs, maxw;
  int pctflag, len;
  D2WIN *w;
  int top;
  D2RGB col;
  int width, extra, num, nlines, align, right, i, argi, left, pos;
  intptr_t arg; /* a text command's argument; "%t" a text id or a string */
  int id, h, xx, yy, k, t;
  short pw;
  char *text, *start, *end, *p, *q;
  D2OBJ *o;
  D2INPUT *in;

  argi = 0;
  extra = 0;
  hasinputs = 0;
  nlines = 0;
  align = 0;
  pctflag = 0;
  w = &d2_WinsTbl[win];
  if (w->font)
    d2_SetFont(w->font);
  else
    d2_SetFont(d2_FindPic("_FONT"));
  d2_TextSegFlags = 0;
  if (w->text) {
    left = w->ml + w->x;
    right = w->w - w->mr + w->x;
    top = w->mt + w->y;
    bottom = w->h - w->mb + top;
    maxw = w->w;
    if (w->flags & 8)
      top = w->y + 0xc;
/* tl:0x45fccf: the TL keeps no frame inset; a scroll bar (flag 0x20) takes 12 pixels */
    if (w->flags & 0x20)
      right = w->w + w->x - 0xc;
    c0 = d2_ClipLeft;
    c1 = d2_ClipTop;
    c2 = d2_ClipRight;
    c3 = d2_ClipBottom;
    d2_HelpY = top - w->scrollY;
    d2_HelpX = left;
    d2_FontHeight_val = d2_FontPic->h;
    d2_TextSegCount = 0;
    len = strlen(w->text);
    {
      for (pos = 0; pos < len;) {
        if (!w->text[pos])
          break;
        d2_TextSegs_tbl[d2_TextSegCount].flags = 0;
        while (w->text[pos] == '%' || w->text[pos] == '$') {
          pos++;
          if (isdigit(w->text[pos])) {
            num = w->text[pos] - '0';
            pos++;
          } else
            num = -1;
          text = w->text;
          switch (text[pos]) {
          case 'A':
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            k = w->text[pos - 1] - '0';
            if (k > 0 && k < 9)
              h = d2_FontHeight_val * k;
            else
              h = d2_FontHeight_val;
            if (extra) {
              h = extra;
              extra = 0;
            }
            d2_HelpX = left;
            d2_HelpY += h;
            d2_TextSegFlags = 0;
            pos++;
            nlines++;
            break;
          case 'N':
            if (text[pos - 1] != '$')
              break;
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            d2_HelpX = left;
            h = d2_FontHeight_val * 3 / 2;
            if (extra) {
              h = extra;
              extra = 0;
            }
            d2_TextSegFlags = 0;
            d2_HelpY += h;
            pos++;
            nlines++;
            break;
          case 'Y':
            if (text[pos - 1] != '$')
              break;
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            d2_HelpX = left;
            h = d2_FontHeight_val / 2;
            if (extra) {
              h = extra;
              extra = 0;
            }
            d2_HelpY += h;
            pos++;
            nlines++;
            break;
          case 'i':
            if (text[pos + 1] == 'a' || text[pos + 1] == 'n') {
              hasinputs = 1;
              if (w->args[argi] == -1) {
                k = d2_FindPic("_BUTTON_RED");
                id =
                    d2_WinCreateSlider(d2_HelpX - w->x, d2_HelpY - w->y,
                                       k, "", win);
                if (w->text[pos + 2] == '[') {
                  char buf512[512];
                  D3_ZERO(buf512, 0x200);
                  start = w->text + pos + 3;
                  q = strchr(start, ']');
                  if (!q) {
                    sprintf(errbuf, "Missing ']'");
                    break;
                  }
                  strncpy(buf512, start, q - start);
                  d2_SetCaption(id, buf512);
                  if (!q[1])
                    w->text[pos + 2] = 0;
                  else
                    memmove(w->text + pos + 2, q + 1, strlen(q + 1) + 2);
                }
                if (w->text[pos + 1] == 'n')
                  d2_Objs_ptr[id].style |= 0x10;
                w->args[argi] = -1;
                d2_HelpX += d2_Objs_ptr[id].w;
                w->args[argi] = id;
                extra = d2_Objs_ptr[id].h + 7;
              } else
                extra = d2_Objs_ptr[w->args[argi]].h + 7;
            } else {
              arg = w->args[argi];
              if (arg != -1) {
                yy = w->scrollY + d2_HelpY;
                xx = d2_HelpX;
                if (arg == D2PIC_BLANK || arg == d2_MiscPic || arg == d2_MiscPic + 1)
                  yy += 2;
                pw = d2_Pics[arg].w;
                if (pw + d2_HelpX > right) {
                  xx = left;
                  yy += d2_FontHeight_val;
                }
                if (pw <= w->w) {
                if (d2_HelpX > left)
                  xx += 6;
                id = d2_WinOpenPic((short)(xx - w->x), (short)(yy - w->y), arg, win);
                if (id != -1) {
                  if (w->text[pos + 1] == 'c') {
                    d2_Objs_ptr[id].interactive = 0;
                    d2_Objs_ptr[id].checkable = 1;
                  } else if (w->text[pos + 1] == 'i') {
                    d2_Objs_ptr[id].interactive = 0;
                    d2_Objs_ptr[id].checkable = 0;
                  } else if (w->text[pos + 1] == 'b') {
                    d2_Objs_ptr[id].interactive = 1;
                    d2_Objs_ptr[id].checkable = 0;
                  } else if ((w->text[pos + 1] == 't' ||
                              w->text[pos + 1] == 'a' ||
                              w->text[pos + 1] == 'n') &&
                             w->text[pos + 2] == '[') {
                    D3_ZERO(buf128, 0x80);
                    d2_Objs_ptr[id].interactive = 1;
                    d2_Objs_ptr[id].font = w->font;
                    d2_Objs_ptr[id].style = 3;
                    start = w->text + pos + 3;
                    q = strchr(start, ']');
                    if (!q) {
                      sprintf(errbuf, "Missing ']'");
                      break;
                    }
                    strncpy(buf128, start, q - start);
                    d2_SetCaption(id, buf128);
                    if (!q[1])
                      w->text[pos + 2] = 0;
                    else
                      memmove(w->text + pos + 2, q + 1, strlen(q + 1) + 2);
                  }
                }
                w->args[argi] = -1;
                d2_HelpX += d2_Objs_ptr[id].w;
                } else {
                  pos++;
                  break;
                }
              }
            }
            pos += 2;
            argi++;
            break;
          case 'C':
            memmove(text, text + pos + 1, strlen(text + pos + 1) + 1);
            d2_HelpY = top - w->scrollY;
            d2_HelpX = left;
            pos = 0;
            w->textReset = 0;
            break;
          case 'm':
            if (text[pos + 1] != 't') {
              pos++;
              if (w->args[argi] == -1) {
                xx = d2_HelpX;
                if (xx > left)
                  xx += 6;
                id = d2_WinOpenInput(xx - w->x, d2_HelpY - w->y, 0x10,
                                     d2_FontHeight_val, 0x82, win);
                k = d2_Objs_ptr[id].input;
                w->args[argi] = k;
                d2_HelpX = d2_HelpX + 6 + d2_Inputs_arr[k].w;
              }
              argi++;
            } else {
              pos += 2;
              if (w->args[argi] != -1) {
                id = d2_WinOpenInput(d2_HelpX - w->x, d2_HelpY - w->y,
                                     8, d2_FontHeight_val, 0x10, win);
                d2_Objs_ptr[id].hidden = 1;
                k = d2_Objs_ptr[id].input;
                d2_Inputs_arr[k].firstTextId = w->args[argi];
                d2_Inputs_arr[k].textCount = num;
                d2_Inputs_arr[k].currentTextId = w->args[argi + 1];
                d2_Inputs_arr[k].buf = w->text + pos;
                d2_InputSetString(k, w->args[argi + 1]);
                w->args[argi] = -1;
                w->args[argi + 1] = k;
                len = strlen(w->text);
              }
              d2_Inputs_arr[w->args[argi + 1]].buf = w->text + pos;
/* the TL's d2_MoveObj takes ints (include/d2.h) */
              d2_MoveObj(d2_HelpX, d2_HelpY, d2_Inputs_arr[w->args[argi + 1]].obj);
              argi += 2;
            }
            break;
          case 'l':
            pos++;
            if (w->args[argi] != -1) {
              id = d2_CreateWinCaption((short)(d2_HelpX - w->x),
                                       (short)(d2_HelpY - w->y),
                                       (char *)w->args[argi], win);
              d2_Objs_ptr[id].hidden = 1;
              d2_Objs_ptr[id].u.raw = (unsigned short *)(w->text + pos);
              d2_ReplaceInputText(id, (char *)w->args[argi]);
              w->args[argi] = -1;
              len = strlen(w->text);
            }
            argi++;
            break;
          case 'M':
            memmove(text + pos - 1, text + pos + 1, strlen(text) - pos + 1);
            strcpy(d2_TextSegs_tbl[d2_TextSegCount].text, "$M");
            d2_TextSegs_tbl[d2_TextSegCount++].w = 0;
            break;
          case 't':
            if (w->args[argi] != -1 && ((text[pos - 1] == '%' && num == -1) ||
                                        (text[pos - 2] == '%' && num != -1))) {
              xx = d2_HelpX;
              if (xx > left)
                xx += 6;
              id = d2_WinOpenInput(xx - w->x, d2_HelpY - w->y, 0,
                                   d2_FontHeight_val, 1, win);
              in = &d2_Inputs_arr[d2_Objs_ptr[id].input];
              arg = w->args[argi];
              if (arg > 0x4800)
                strcpy(in->text, (char *)arg);
              else
                strcpy(in->text, txt_Ptrs[arg]);
              in->w = d2_TextWidth(in->text, in->font);
              d2_Objs_ptr[in->obj].w = in->w;
              w->args[argi] = -1;
            }
            pos++;
            argi++;
            break;
          case 'T':
            if (num == -1)
              num = 1;
            xx = left + d2_TextWidth("M", w->font) * num * 3;
            if (xx > d2_HelpX) {
              d2_HelpX = xx;
              if (xx > right) {
                d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                                left, right);
                d2_HelpY += d2_FontHeight_val;
                d2_HelpX = left;
              }
              strcpy(d2_TextSegs_tbl[d2_TextSegCount].text, "$T");
              d2_TextSegs_tbl[d2_TextSegCount].w = xx;
              d2_TextSegCount++;
            }
            pos++;
            break;
          case '>':
            if (num == -1)
              num = 0;
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            xx = d2_TextWidth("M", w->font) * num * 2;
            d2_HelpX = left = xx + w->ml + w->x;
            pos++;
            break;
          case '<':
            if (num == -1)
              num = 0;
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            xx = d2_TextWidth("M", w->font) * num * 2;
            right = w->x - w->mr - xx + w->w;
            pos++;
            break;
          case '[':
            strcpy(d2_TextSegs_tbl[d2_TextSegCount].text, "$[");
/* tl:0x460988: the headline glyph's width (the font's picture in d2_TextCursorPic's slot) */
            d2_TextSegs_tbl[d2_TextSegCount++].w =
                d2_Pics[d2_TextCursorPic + (d2_CurrentFont - d2_DefaultFont) * 2].w;
            pos++;
            break;
          case ']':
            strcpy(d2_TextSegs_tbl[d2_TextSegCount].text, "$]");
            d2_TextSegs_tbl[d2_TextSegCount++].w =
                d2_Pics[d2_TextCursorPic + (d2_CurrentFont - d2_DefaultFont) * 2].w;
            pos++;
            break;
          case 'Z':
            align = 0x100;
            pos++;
            break;
          case 'R':
            d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align,
                            left, right);
            align = 0x40;
            pos++;
            break;
          case 'B':
            align = 0x80;
            pos++;
            break;
          case 'L':
            align = 0;
            d2_HelpX = left;
            pos++;
            break;
          case 'F':
            if (text[pos + 1] != 'F') {
              d2_SetFont(d2_DefaultFont + num);
            } else {
/* tl:0x460ad6: colour 2 is 0x60 0x60 0xdc in the TL */
              unsigned char tab[27] = {0xdc, 0,    0,    0,    0xdc, 0,    0x60,
                                       0x60, 0xdc, 0xff, 0xff, 0,    0xff, 0,
                                       0xa8, 0xff, 0xff, 0xff, 0xa8, 0xa8, 0xa8,
                                       0,    0xff, 0xc4, 0x96, 3,    3};

              if (num == 9) {
                d2_TextSegFlags &= ~0x40;
              } else {
                d2_TextSegFlags |= 0x40;
                col.r = tab[num * 3];
                col.g = tab[num * 3 + 1];
                col.b = tab[num * 3 + 2];
              }
              pos++;
            }
            pos++;
            break;
/* the TL's switch has no '$' case (tl:0x45fdea: '%' .. 't'); "$$" goes to the default */
          case '%':
            pctflag = 1;
            break;
          default:
            sprintf(errbuf, "Unknown textparameter: %%%c", text[pos - 1]);
            break;
          }
        }
        if (w->text[pos]) {
          int wl;
          while (w->text[pos] == ' ')
            pos++;
          start = w->text + pos;
          end = strchr(start, ' ');
          if (!end)
            end = w->text + len;
          if (!pctflag && (p = strchr(start, '%')) != 0 && p <= end &&
              p[1] != '%')
            end = p;
          pctflag = 0;
          p = strchr(start, '$');
          if (p && p < end)
            end = p;
          wl = end - start;
          if (wl) {
            memset(word, 0, sizeof(word));
            if (start && wl >= 0) {
              memcpy(word, start, wl);
              word[wl + 1] = 0;
            }
            width = d2_TextWidth(word, w->font);
            if (width + d2_HelpX > right) {
              if (w->flags & 0x2000) {
                if (width + d2_HelpX < d2_ScreenWidth)
                  d2_ResizeWindow((short)(w->w + width), (short)w->h, win);
                else {
                  d2_ResizeWindow((short)(d2_ScreenWidth - w->x), (short)w->h,
                                  win);
                  d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 0,
                                  align, left, right);
                  d2_HelpX = left;
                  d2_HelpY += d2_FontHeight_val;
                  w->lines[w->firstline + nlines] = pos;
                  nlines++;
                }
              } else {
                t = 0;
                xx = strlen(word);
                strcpy(tmp1, word);
                strcpy(tmp2, word);
                for (k = xx; k >= 0; k--) {
                  if (word[k] == '~' || word[k] == '-') {
                    strcpy(tmp1, &word[k]);
                    t = 0;
                    if (word[k] == '-')
                      t = 1;
                    word[k] = '-';
                    word[k + 1] = 0;
                    if (d2_TextWidth(word, w->font) + d2_HelpX <= right)
                      break;
                  }
                }
                if (k > 0) {
                  k += t;
                  wl = strlen(word);
                  memcpy(d2_TextSegs_tbl[d2_TextSegCount].text, word, wl + 1);
                  d2_TextSegs_tbl[d2_TextSegCount++].w =
                      d2_TextWidth(word, w->font);
                  pos += t + wl - 1;
                } else
                  strcpy(word, tmp2);
                d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 0, align,
                                left, right);
                d2_HelpX = left;
                d2_HelpY += d2_FontHeight_val;
                w->lines[w->firstline + nlines] = pos;
                nlines++;
                if (k > 0) {
                  strcpy(word, &tmp2[k]);
                  wl = strlen(word);
                  width = d2_TextWidth(word, w->font);
                }
              }
            }
            w->nlines = w->firstline + nlines;
            /* the flags through the int k: the image loads them once as a dword (tl:0x460f98, movsx ecx, al
               / test al, 0x20); ours (round 18, kept as the closer form: 8 -> 7 bytes) */
            k = w->flags;
            if ((signed char)k & 8)
              i = 1;
            else
              i = 0;
/* tl:0x460fac: the scroll bar's two buttons are skipped too */
            if ((signed char)k & 0x20)
              i += 2;
            for (; i < w->nobjs; i++) {
              o = &d2_Objs_ptr[w->objs[i]];
              while (!o->hidden && width + d2_HelpX > (id = o->x)) {
/* tl:0x460fff: the TL adds o->w to the o->x it compared: `mov edx, [o + 0x18]; add ecx, edx`, ecx the o->x of the
   compare. The image proves that order and the unfolded load, not the spelling. `id += o->w` (the exe's) gives
   the registers but loads o->w inside the add (C2's read-modify-write split makes `mov edx, [o + 0x18]` and puts
   it back after scheduling: FUN_107164e2 / FUN_10717557 merge a split load into the very next instruction);
   `o->x + o->w` sorts the field load first (a load outranks the o->x temporary in the commutative key) and adds
   into it (`mov ecx, [o + 0x18]; add ecx, edx`). OURS-FIT (round 84): a zero test of o->w whose arms are both
   o->w makes it a temporary of its own: o->x is the add's first operand, the load stays in edx (no code for the
   test). `v != 0 ? v : v`, `!v ? v : v` do the same; `v ? v : 0`, the test on the whole sum and the ternary as
   the FIRST term make this function byte too but d2_DrawWindow falls (fild / fdivp for its fidiv, tl:0x461875);
   casts, volatile, locals, parentheses, labels, self stores and dead copies of o->w change nothing. */
                id = o->x + (o->w ? o->w : o->w);
                if (d2_HelpX >= id ||
                    d2_FontHeight_val + d2_HelpY <= o->y ||
                    d2_HelpY >= o->h + o->y)
                  break;
                d2_HelpX = id + 6;
                if (width + d2_HelpX > right) {
                  d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 0,
                                  align, left, right);
                  d2_HelpX = left;
                  d2_HelpY += d2_FontHeight_val;
                  w->lines[w->firstline + nlines] = pos;
                  nlines++;
                }
              }
            }
            if (d2_SpaceWidth - w->x + width + d2_HelpX > maxw)
              maxw = d2_SpaceWidth - w->x + width + d2_HelpX;
            if (wl)
              d2_HelpX += d2_SpaceWidth + width;
            memcpy(d2_TextSegs_tbl[d2_TextSegCount].text, word, wl + 1);
            d2_TextSegs_tbl[d2_TextSegCount].w = width;
            d2_TextSegs_tbl[d2_TextSegCount].flags = d2_TextSegFlags;
            d2_TextSegs_tbl[d2_TextSegCount].col = col;
            d2_TextSegCount++;
            pos += wl;
            if (d2_TextSegCount > 0x20)
              d2_TextSegCount = 0;
          }
        }
      }
    }
    d2_DrawTextLine(d2_HelpX, d2_HelpY, surf, win, 1, align, left,
                    right);
    if (w->flags & 0x4000) {
      if (d2_FontHeight_val + d2_HelpY - 8 > d2_ScreenHVar) {
        D2WIN *pw2 = d2_Objs_ptr[w->parent].win;
        if (pw2)
          d2_MoveObj(pw2->x, pw2->y - d2_FontHeight_val - d2_HelpY + d2_ScreenHVar + 8,
                     pw2->parent);
        else
          d2_MoveObj(w->x, d2_ScreenHVar - d2_FontHeight_val - d2_HelpY + w->y - 8,
                     w->parent);
      }
      d2_ResizeWindow((short)w->w, (short)(d2_FontHeight_val - w->y + d2_HelpY),
                      win);
    }
    d2_HelpY += d2_FontHeight_val;
    if (w->flags & 0x2000)
      d2_ResizeWindow((short)maxw, (short)w->h, win);
    if (d2_HelpY - w->y > w->contentHeight)
      w->contentHeight = d2_HelpY - w->y;
    d2_SetClipRect(c0, c1, c2, c3);
    if (w->flags & 0x20) {
      yy = (bottom - top - 0x10) / w->contentHeight + top;
      if (!d2_LayoutMode)
        d2_DrawShape(right + 1, yy, surf, d2_GetPic(d2_ScrollMarkerPic), 5);
    }
    if (w->sizedObjCount != w->nobjs && hasinputs) {
      d2_LayoutButtons(win);
      w->sizedObjCount = w->nobjs;
    }
  }
}
/* 0x4713c0, draws the background of window w onto surf: frame, saved images, sprite backgrounds, the tiled
   pictures (scrolled with the text) and the overlay image. The window's backgroundState picks the saved-image
   path (2: save the window's area into surf0, 1: put the saved image back, 0: nothing pending); the global
   d2_NoBackgroundRestore (char, role from its six tests: 1 draws the caption texture without the
   saved-background path; nothing in the sources writes it) forces the alternate path. */

/* tl:0x4613e0, the TL's: flag 0x400 a black quad of the background tile's texture, the background texture
   (d2_CaptionTex with flag 1, else the window's sprite) drawn at once, else the town map picture bgImage; the tiled
   picture without the frame inset, the overlay surface as a quad; no saved background, no outline */
void d2_DrawWindowBackground(D2WIN *w, D2SURF *surf) {
  int x0, y0, ww, hh;
  void *pic;
  D2PIC *p;
  struct D2QUAD *q;
  int c0, c1, c2, c3;
  int i, j, yy;

  if (w->flags & 0x400) {
    q = d2_QueueQuad(w->x, w->y, w->w, w->h, d2_BackgroundTile->tex, 0);
    if (q)
      d2_SetQuadColour(q, 0, 0, 0);
  }
  x0 = w->padl + w->x;
  y0 = w->padt + w->y;
  ww = w->w - w->padr - w->padl;
  hh = w->h - w->padb - w->padt;
  if (w->flags & 1)
    d2_DrawTexNow(x0, y0, ww, hh, d2_CaptionTex->d3dtex, w->alpha);
  else if (w->spr)
    d2_DrawTexNow(x0, y0, ww, hh, w->spr->d3dtex, w->alpha);
  else if (w->bgImage)
    d2_ShpBlit(w->x - w->scrollX, w->y - w->scrollY, surf, w->bgImage);
  if (w->bgpic != -1 && (pic = d2_GetPic(w->bgpic)) != 0) {
    c0 = d2_ClipLeft;
    c1 = d2_ClipTop;
    c2 = d2_ClipRight;
    c3 = d2_ClipBottom;
    d2_SetClipRect(w->x, w->y, w->w + w->x, w->h + w->y);
    p = &d2_Pics[w->bgpic];
    if (w->scrollY >= 0)
      yy = w->y - w->scrollY % p->h;
    else
      yy = w->y - w->scrollY % p->h - p->h;
    for (j = 0; j < w->h / p->h + 1.5; j++)
      for (i = 0; i < w->w / p->w; i++)
        d2_DrawShape(w->x + p->w * i, p->h * j + yy, surf, pic, 0);
    d2_SetClipRect(c0, c1, c2, c3);
  }
  if (w->surf2)
    d2_DrawQuadNow(w->x, w->y, w->surf2->w, w->surf2->h, w->surf2->tex, 1.0f);
}

/* @original why: d2_CreateScrollButtons computes the window's byte offset once, before its first test, and
   addresses every field as [o + d2_WinsTbl.field]; the index form d2_WinsTbl[win] sinks the offset into the branch and
   recomputes it (draft), a D2WIN * at the top adds the base (shape). o is win * sizeof(D2WIN), so the macro is
   the window, not a layout offset. */
#define D2WOP(o) ((D2WIN *)((char *)d2_WinsTbl + (o)))

/* 0x471a90, draws a window: its objects, scroll buttons, background and frame */
/* tl:0x461670, the TL's: the queued quads flushed before a transparent or textured background; a frame other than
   the window borders is drawn corners first, then its top and bottom pieces (frames 4..7 in turn, 10 pixels in)
   and its sides (8 first, 9 last, 10..13 between). The top / bottom pieces' shape number is no local (a k = i % 4
   + 4 local took a register and moved every slot; the image computes it per piece into its push temp,
   tl:0x461a35..0x461a59), the x offset is sw * k (strength-reduced into the slot tl:0x461aa9 stores). The scroll
   window w2 is reached through w->btndown read again (the same load as ob's, no code of its own): with ob instead
   the optimizer temporaries' ids of the later code differ and every `w->h + w->y` sum loads h first (the image y
   first, tl:0x4619a4 ..; tools/c2dag/c2ids.py --keys). The side loop counts with the object loop's i and the top
   pieces' loop with k: with k for the sides sh * k ranks k first (ours `imul edx, ecx` into k's register, the
   image `mov eax, ecx` hoisted above the arm test, tl:0x461b4f) and the k == n - 1 arm's second call was
   cross-jumped into the last arm's (32 bytes short). The image keeps saved with the two frame loops' counter at
   [esp+0x10] (tl:0x461af6 / 0x461a27): round 18 (climb.py) counts both frame loops with saved itself (its
   value is restored to d2_LayoutMode above and dead here), the plain border's side loop with ph, and writes
   the plain border's arm first (the condition negated): 31 -> 4 differing bytes, kept as the closer form. The
   last 4 bytes, two loads at the side loop's head in the other order (tl:0x461b0c), go with an earlier reference
   of n (round 41, below). */
void d2_DrawWindow(win, surf) int win;
D2SURF *surf;
{
  int saved;
  D2WIN *w = &d2_WinsTbl[win];
  D2WIN *w2;
  int i, ob, in, v, n, p, pw, ph, sw, sh, k;
  char buf[32];
  void *pic;

  /* OURS (round 41): a dead store, not the original's text; it leaves no code. Without it the side loop's head
     loads its two operands in the other order (tl:0x461b0c: the image `mov eax, [esp + 0x48]` after the other
     load); an earlier reference of n gives the image's order (a sweep over every local: only n does it). */
  if (0) n = 0;
  if (w->active) {
    saved = d2_LayoutMode;
    i = 0;
    d2_LayoutMode = 1;
    if (w->nobjs > 0) {
      do {
        ob = w->objs[i];
        if (d2_Objs_ptr[ob].type == 0x40) {
          in = d2_Objs_ptr[ob].input;
          if (d2_WinsTbl[in].flags & 0x4000)
            d2_DrawWindowText(0, in);
        }
        i++;
      } while (i < w->nobjs);
    }
    if (w->flags & 0x4000)
      d2_DrawWindowText(0, win);
    v = w->visible;
    d2_LayoutMode = saved;
    if (v != 0) {
      if (v % 8 == 0)
        w->scrollStep = 8;
      else if (v % 6 == 0)
        w->scrollStep = 6;
      else if (v % 4 == 0)
        w->scrollStep = 4;
      else if (v % 2 == 0)
        w->scrollStep = 2;
    }
    if (w->btnup != -1 || w->btndown != -1) {
      ob = w->btndown;
      w2 = &d2_WinsTbl[d2_Objs_ptr[w->btndown].winIndex];
      if (ob != -1) {
        if (w2->contentHeight < w2->h + w2->visible)
          d2_SetObjEnabled(ob, 0);
        else
          d2_SetObjEnabled(ob, 1);
        if (w2->scrollRemY + w2->scrollY + w2->h < w2->contentHeight)
          d2_SetObjEnabled(w->btndown, 1);
        else
          d2_SetObjEnabled(w->btndown, 0);
      }
      if (w->btnup != -1) {
        if (w2->scrollY == 0)
          d2_SetObjEnabled(w->btnup, 0);
        else
          d2_SetObjEnabled(w->btnup, 1);
      }
      if (w->bar != -1) {
        itoa((int)((float)w2->contentHeight / w2->visible + 0.5f), buf, 10);
        d2_SetObjText(w->bar, buf);
      }
    }
    d2_ScrollWindow(win);
    if (d2_LayoutMode == 0) {
      if ((w->flags & 1) || w->spr)
        d2_FlushQuads(0, 0, 0);
      d2_DrawWindowBackground(w, surf);
    }
    if (w->flags & 0x10)
      d2_DrawWindowText(surf, win);
    d2_SetClipRect(w->x, w->y, w->w + w->x, w->h + w->y);
    if ((w->flags & 4) && d2_LayoutMode == 0) {
      pic = d2_GetPic(w->frame);
      p = w->frame;
      if (!(p != d2_WinBorderPic && p != d2_WinBorderPergaPic)) {
        d2_DrawShape(w->x, w->y, surf, pic, 0);
        d2_DrawShape(w->w - 8 + w->x, w->y, surf, pic, 1);
        d2_DrawShape(w->x, w->h - 8 + w->y, surf, pic, 2);
        d2_DrawShape(w->w - 8 + w->x, w->h - 8 + w->y, surf, pic, 3);
        n = (w->w - 0x10) >> 3;
        for (i = 0; i < n; i++) {
          d2_DrawShape(w->x + 8 + i * 8, w->y, surf, pic, 5);
          d2_DrawShape(w->x + 8 + i * 8, w->h - 8 + w->y, surf, pic, 8);
        }
        n = (w->h - 0x10) >> 3;
        for (ph = 0; ph < n; ph++) {
          d2_DrawShape(w->x, w->y + 8 + ph * 8, surf, pic, 0xb);
          d2_DrawShape(w->w - 8 + w->x, w->y + 8 + ph * 8, surf, pic, 0xd);
        }
        if (w->flags & 0x8000) {
          d2_DrawShape(w->x - 2, w->y - 2, surf, pic, 0x10);
          d2_DrawShape(w->w - 6 + w->x, w->y - 2, surf, pic, 0x10);
          d2_DrawShape(w->x - 2, w->h - 6 + w->y, surf, pic, 0x10);
          d2_DrawShape(w->w - 6 + w->x, w->h - 6 + w->y, surf, pic, 0x10);
        }
      } else {
        pw = d2_Pics[p].w;
        ph = d2_Pics[p].h;
        d2_DrawShape(w->x, w->y, surf, pic, 0);
        d2_DrawShape(w->x - pw + w->w, w->y, surf, pic, 1);
        d2_DrawShape(w->x, w->y - ph + w->h, surf, pic, 2);
        d2_DrawShape(w->x - pw + w->w, w->y - ph + w->h, surf, pic, 3);
        sw = d2_Pics[w->frame + 4].w;
        sh = d2_Pics[w->frame + 4].h;
        n = (w->w - pw * 2) / sw;
        for (saved = 0; saved < n; saved++) {
          d2_DrawShape(w->x + sw * saved + pw, w->y + 10, surf, pic, saved % 4 + 4);
          d2_DrawShape(w->x + sw * saved + pw, w->y - sh + w->h - 11, surf, pic, saved % 4 + 4);
        }
        sw = d2_Pics[w->frame + 10].w;
        sh = d2_Pics[w->frame + 10].h;
        n = (w->h - ph * 2) / sh;
        for (saved = 0; saved < n; saved++) {
          if (saved == 0) {
            d2_DrawShape(w->x + 10, w->y + ph, surf, pic, 8);
            d2_DrawShape(w->x - sw + w->w - 10, w->y + ph, surf, pic, 8);
          } else if (saved == n - 1) {
            d2_DrawShape(w->x + 10, w->y + sh * saved + ph, surf, pic, 9);
            d2_DrawShape(w->x - sw + w->w - 10, w->y + sh * saved + ph, surf, pic, 9);
          } else {
            d2_DrawShape(w->x + 10, w->y + sh * saved + ph, surf, pic, saved % 4 + 10);
            d2_DrawShape(w->x - sw + w->w - 10, w->y + sh * saved + ph, surf, pic, (saved - 1) % 4 + 10);
          }
        }
      }
    }
    if (w->backgroundState)
      w->backgroundState--;
    d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
  }
}
/* 0x4721e0, d2_SetBackgroundTexture (error string): sets (or removes) the background texture of a window */

void d2_SetBackgroundTexture(name, win) char *name;
int win;
{
  char buf[1024];
  D2WIN *w = &d2_WinsTbl[win];

  if (w->spr) {
    d3if_FreeSprite(w->spr);
    w->spr = 0;
  }
  if (name && *name) {
    w->spr = d3if_LoadSprite(name, 1);
    if (!w->spr) {
      sprintf(buf, "d2_SetBackgroundTexture(): Could not open %s.BMP name");
      err_Message(buf);
    }
    w->alpha = 0.5f;
  }
}
/* 0x472270, creates the two scroll buttons of a window. The body reaches the window through D2WOP(o), the
   window at the byte offset o = win * sizeof(D2WIN) computed once at the top (see D2WOP; the index form
   d2_WinsTbl[win] is draft, a D2WIN * shape). */

void d2_CreateScrollButtons(x, y, win, obj, pic) int x;
int y;
int win;
int obj;
int pic;
{
  int i;
  int o = win * sizeof(D2WIN);

  if (x == -1 && y == -1) {
    x = D2WOP(o)->w - 0x20;
    y = D2WOP(o)->h - 0x20;
  }
/* tl:0x461e97: the position sign-extended from 16 bits */
  i = d2_WinOpenPic((short)x, (short)y, pic, win);
  D2WOP(o)->btndown = i;
  d2_Objs_ptr[i].winIndex = obj;
  d2_Objs_ptr[D2WOP(o)->btndown].style = 3;
  i = d2_WinOpenPic((short)(x - 0x20), (short)y, pic + 1, win);
  D2WOP(o)->btnup = i;
  d2_Objs_ptr[i].winIndex = obj;
  d2_Objs_ptr[D2WOP(o)->btnup].style = 3;
  D2WOP(o)->scrollY = 0;
  d2_WinsTbl[obj].visible = 0x30;
}
/* 0x472390, creates a window; returns its index, -1 if there is no free one, 0 if a surface could not be made */

/* tl:0x461f70: x, y, w read as dwords. The scan is the exe's (src/d2.c): `j = -1; for (ob ..) if (!active) { j =
   ob; break; } i = j; if (j == -1) return j;` (tl:0x461f8f..0x461fc4). The field stores are in declaration order
   x, y, w, h, flags (tl:0x461fea..0x462008) and drawFrames is stored before parent and backgroundState
   (tl:0x462221..0x46223b).
   The image's allocation (flags ebx, the zero ebp, j in its slot; ours otherwise ranks j above both, c2prio
   explain, round 61) needs x to be a register candidate referenced twice in the block from `win = ..` to
   `if (flags & 4)`, and the second reference leaves no instruction (tl:0x461fea..0x461fee is the one load and
   store of x). What the original wrote there is not known. OURS-FIT (round 62): `x ? x : x` in the store; the
   zero test and the equal arms reach the allocator and are merged away after it (no code). Removed before
   allocation and so without effect: x = x, (void)x, `if (0)` uses, identity arithmetic, a second store, dead
   stores, `x ? x : 0`, `x > 0 ? x : x` (round 61 / 62). */
int d2_CreateWindow(x, y, w, h, flags)
int x, y, w;
int h;
unsigned int flags;
{
  D2SURF desc;
  int i, j, ob;
  D2WIN *win;
  D2SURF *surf;

  d2_WindowsOpen++;
  if (d2_WindowsOpen > 0x60)
    d2_WindowsOpen = 1;
  j = -1;
  for (ob = 0; ob < 0x60; ob++) {
    if (!d2_WinsTbl[ob].active) {
      j = ob;
      break;
    }
  }
  i = j;
  if (j == -1)
    return j;
  win = &d2_WinsTbl[j];
  win->x = x ? x : x; /* OURS-FIT (round 62): see above */
  win->y = y;
  win->w = w;
  win->h = h;
  win->flags = flags;
  win->ml = 4;
  win->mr = 4;
  win->mt = 4;
  win->mb = 4;
  win->spr = 0;
  win->scrollStep = 4;
  win->visible = 0;
  if (flags & 4)
    win->frame = d2_WinBorderPic;
  if (flags & 0x200) {
    win->scrollY = -win->h;
    win->contentHeight = win->h;
    win->appliedScrollY = -win->h;
  }
  if (flags & 1)
    win->alpha = 0.65f;
  if (flags & 0x1000) {
    memset(&desc, 0, sizeof desc);
    desc.w = w;
    desc.h = win->h;
    win->surf0 = d2_MakeSurface(&desc, 0xb);
    if (!win->surf0)
      return 0;
  }
  if ((win->flags & 1) && (win->flags & 0x1000)) {
    memset(&desc, 0, sizeof desc);
    desc.w = win->w;
    desc.h = win->h;
    win->surf1 = d2_MakeSurface(&desc, 0xb);
    if (!win->surf1)
      return 0;
  }
  if (win->flags & 0x10000) {
    memset(&desc, 0, sizeof desc);
    desc.w = win->w;
    desc.h = win->h;
/* tl:0x462113: an A8R8G8B8 surface (flags 0xa) */
    desc.format = 0x15;
    surf = d2_MakeSurface(&desc, 0xa);
    win->surf2 = surf;
    d2_ClearSurface(surf);
    if (!win->surf2)
      return 0;
  }
  ob = d2_NewObject();
  d2_Objs_ptr[ob].type = 0x40;
  d2_Objs_ptr[ob].x = win->x;
  d2_Objs_ptr[ob].y = win->y;
  d2_Objs_ptr[ob].w = win->w;
  d2_Objs_ptr[ob].h = win->h;
  d2_Objs_ptr[ob].pic = i + 0x400;
  d2_Objs_ptr[ob].input = i;
  d2_Objs_ptr[ob].clipy0 = win->y;
  d2_Objs_ptr[ob].clipx1 = win->w + win->x;
  d2_Objs_ptr[ob].clipx0 = win->x;
  d2_Objs_ptr[ob].clipy1 = win->h + win->y;
  d2_Objs_ptr[ob].drawFrames = 2;
  d2_Objs_ptr[ob].data = win;
  d2_Objs_ptr[ob].win = 0;
  win->drawFrames = 2;
  win->parent = ob;
  win->backgroundState = 1;
  win->bgpic = -1;
  win->font = d2_DefaultFont;
/* the TL's D2WIN has none of the three (include/d2_types.h) */
  win->spareObj = -1;
  win->active = 1;
  win->btndown = -1;
  win->btnup = -1;
  win->bar = -1;
  win->objs = mem_Alloc(0x600, "d2:win_obj");
  win->padl = 0;
  win->padt = 0;
  win->padr = 0;
  win->padb = 0;
  if (flags & 8)
    d2_WinOpenPic(3, 3, d2_ScrollMarkerPic, i);
  if (flags & 0x20) {
/* tl:0x4622af: 16-bit positions */
    d2_WinOpenPic((short)(win->w - 0xc), 3, d2_ScrollMarkerPic + 1, i);
    d2_WinOpenPic((short)(win->w - 0xc), (short)(win->h - 10), d2_ScrollMarkerPic + 2, i);
  }
  if (flags & 0x10)
    win->text = mem_Alloc(0x17d0, "d2_t:w->txt");
  d2_LastWindowPtr = win;
  d2_LastWindow = i;
  return i;
}
/* 0x472760, scrolls the content of a window. The body reads/writes the window through w = &d2_WinsTbl[win] (the
   index form d2_WinsTbl[win] everywhere is shape); one access, d2_WinsTbl[win].scrollRemY += t, is the index form
   (comment in the body). */

void d2_ScrollWindowBy(a, b, win) int a;
int b;
int win;
{
  D2WIN *w = &d2_WinsTbl[win];
  int t;

  if (w->scrollY + w->scrollRemY > 0 && b < 0) {
    t = -(w->scrollY + w->scrollRemY);
    if (b > t)
      t = b;
    w->scrollRemY = t;
  } else if (w->h + w->scrollY + w->scrollRemY < w->contentHeight && b > 0) {
    t = w->contentHeight - w->h - w->scrollY - w->scrollRemY;
    if (b < t)
      t = b;
    d2_WinsTbl[win].scrollRemY +=
        t; /* the index form: no reuse of the loaded scrollRemY, add [mem] */
  }
  w->scrollRemX += a;
}
/* 0x472800, resizes a window (grows in height so that all objects fit) */

/* tl:0x4623d0, the TL's: no dirty rectangle; a framed window (flag 4) is snapped to whole frame pieces (the frame's
   corner pictures twice plus whole edge pieces, d2_Pics[frame + 4] across and [frame + 10] down), once after
   the resize and again after the screen clamp (the second snap reads the corner sizes first) */
void d2_ResizeWindow(int w, int h, int win) {
  D2WIN *wn = &d2_WinsTbl[win];
  int delta, dw, i;
  D2SURF desc;
  D2OBJ *o;
  D2PIC *p;
  int fw, fh, ew, eh;
  void *ns;
  D2SURF *old;

  if (wn->active) {
    dw = w - wn->w;
    delta = h - wn->h;
    for (i = 0; i < wn->nobjs; i++) {
      o = &d2_Objs_ptr[wn->objs[i]];
      if (wn->y + wn->h + delta < o->y + o->h)
        delta = o->y - wn->y - wn->h + 8 + o->h;
    }
    if (wn->surf0) {
      mem_Free(wn->surf0);
      wn->surf0 = 0;
    }
    if (wn->surf1) {
      mem_Free(wn->surf1);
      wn->surf1 = 0;
    }
    if (wn->surf2) {
      memset(&desc, 0, sizeof desc);
      desc.w = w;
      desc.h = h;
      ns = d2_MakeSurface(&desc, 0xb);
      old = wn->surf2;
      d2_BlitPart(0, 0, old->w, old->h, old, 0, 0, ns);
      d2_FreeSurface(wn->surf2);
      wn->surf2 = ns;
    }
    wn->w += dw;
    wn->h += delta;
    if (wn->flags & 4) {
      p = &d2_Pics[wn->frame];
      fw = p[0].w;
      ew = p[4].w;
      fh = p[0].h;
      eh = p[10].h;
      wn->w = (wn->w - fw * 2) / ew * ew + fw * 2;
      wn->h = (wn->h - fh * 2) / eh * eh + fh * 2;
    }
    o = &d2_Objs_ptr[wn->parent];
    o->clipy1 = wn->y + wn->h;
    o->clipx1 = wn->w + wn->x;
    if (wn->y + wn->h > d2_ScreenHVar)
      wn->h = d2_ScreenHVar - wn->y;
    if (wn->w + wn->x > d2_ScreenWidth)
      wn->w = d2_ScreenWidth - wn->x;
    if (wn->flags & 4) {
      p = &d2_Pics[wn->frame];
      fw = p[0].w;
      fh = p[0].h;
      ew = p[4].w;
      eh = p[10].h;
      wn->w = (wn->w - fw * 2) / ew * ew + fw * 2;
      wn->h = (wn->h - fh * 2) / eh * eh + fh * 2;
    }
    for (i = 0; i < wn->nobjs; i++) {
      o = &d2_Objs_ptr[wn->objs[i]];
      o->clipy1 = wn->y + wn->h;
      o->clipx1 = wn->w + wn->x;
    }
    o = &d2_Objs_ptr[wn->parent];
    o->w = wn->w;
    o->h = wn->h;
  }
}
/* 0x472aa0, creates a window inside another one (relative to its scroll position) */

int d2_CreateChildWindow(int x, int y, int pw, int h,
                         unsigned int flags, int win) {
  D2WIN *w = &d2_WinsTbl[win];
  int n;
  int ww, hh;

  if (!w->active)
    return -1;
  n = d2_CreateWindow(w->x - w->scrollX + x, w->y - w->scrollY + y, pw, h,
                      flags);
/* tl:0x462690 does not add it to the drawing order */
  w->objs[w->nobjs] = d2_WinsTbl[n].parent;
  d2_Objs_ptr[d2_WinsTbl[n].parent].win = w;
  d2_Objs_ptr[d2_WinsTbl[n].parent].clipy0 = w->y + y;
  d2_Objs_ptr[d2_WinsTbl[n].parent].clipy1 = y + h + w->y;
  d2_Objs_ptr[d2_WinsTbl[n].parent].clipx0 = w->x + x;
  d2_Objs_ptr[d2_WinsTbl[n].parent].clipx1 = w->x + x + pw;
  d2_Objs_ptr[d2_WinsTbl[n].parent].buf = d2_Objs_ptr[w->parent].buf;
  w->nobjs++;
/* no frame border added */
  if (d2_WinsTbl[n].h + y > w->contentHeight)
    w->contentHeight = d2_WinsTbl[n].h + y;
  return n;
}
/* 0x472c80, size of the frame pieces of a window (0 if it has no frame) */

void d2_GetFrameSize(win, w, h) D2WIN *win;
int *w;
int *h;
{
  void *pic;

  if (win->flags & 4) {
    pic = d2_GetPic(win->frame);
    *h = d2_GetFrame(pic, 4)->h;
    *w = d2_GetFrame(pic, 6)->w;
    return;
  }
  *h = 0;
  *w = 0;
}
/* 0x472ce0, removes the object of a window */

int d2_RemoveWindow(win)
int win;
{
  if (d2_WinsTbl[win].active) {
    d2_RemoveObj(d2_WinsTbl[win].parent);
    return 1;
  }
  return 0;
}
/* 0x472d20, removes the objects of a window (all of them, or all but the frame) */

int d2_RemoveWindowObjects(win, all)
int win;
int all;
{
  int i, ob;

  if (win > 0x60)
    return 0;
  if (!d2_WinsTbl[win].active)
    return 0;
  {
    for (i = d2_WinsTbl[win].nobjs - 1; i >= 0; i--) {
      ob = d2_WinsTbl[win].objs[i];
      if (ob == d2_WinsTbl[win].btnup)
        d2_WinsTbl[win].btnup = -1;
      else if (ob == d2_WinsTbl[win].btndown)
        d2_WinsTbl[win].btndown = -1;
      else if (ob == d2_WinsTbl[win].bar)
        d2_WinsTbl[win].bar = -1;
      ob = d2_WinsTbl[win].objs[i];
      if (d2_Objs_ptr[ob].type != 0x40 || all != 0)
        d2_RemoveObj(ob);
    }
    if (d2_WinsTbl[win].text)
      *d2_WinsTbl[win].text = 0;
/* tl:0x4628fe: the applied offset set to -1, no scroll rest */
    d2_WinsTbl[win].appliedScrollY = -1;
    d2_WinsTbl[win].scrollY = 0;
    d2_WinsTbl[win].contentHeight = 0;
    return 1;
  }
}
/* 0x472e00, closes a window and everything on it; 0 if there is no such window */

int d2_CloseWindow(int win) {
  D2WIN *w;

  if (win > 0x60)
    return 0;
  w = &d2_WinsTbl[win];
  if (w->active == 0)
    return 0;
  while (w->nobjs != 0)
    d2_RemoveObj(w->objs[0]);
  if (w->objs) {
    mem_Free(w->objs);
    w->objs = 0;
  }
/* tl:0x462920: no saved background */
  if (w->surf0)
    d2_FreeSurface(w->surf0);
  if (w->surf1)
    d2_FreeSurface(w->surf1);
  if (w->surf2)
    d2_FreeSurface(w->surf2);
  if (w->spr)
    d3if_FreeSprite(w->spr);
/* tl:0x4629c5: the tiled picture's reference */
  if (w->bgpic != -1)
    d2_SubRefcount(w->bgpic);
  if (w->text) {
    mem_Free(w->text);
    w->text = 0;
  }
/* the TL's D2WIN has none of the three (include/d2_types.h) */
  memset(w, 0, sizeof(D2WIN));
  w->id = win;
  w->bar = -1;
  d2_WindowsOpen--;
  return 1;
}
/* 0x472f50, moves an object up to the end of its run in the draw order list */

void d2_RaiseObject(int obj) {
  int i, first;

  first = -1;
  for (i = 0x2ff; i > 0; i--) {
    if (d2_DrawOrder[i] == &d2_Objs_ptr[obj]) {
      if (first != -1) {
        d2_DrawOrder[first] = d2_DrawOrder[i];
        memmove(&d2_DrawOrder[i], &d2_DrawOrder[i + 1], 0xbf8 - i * 4);
      }
      return;
    }
    if (d2_DrawOrder[i] != 0 && first == -1)
      first = i + 1;
  }
}
/* 0x472fd0, moves the objects of a window (and the window's parent run) to the top of the draw order list */

void d2_RaiseWindow(int win) {
  D2WIN *w;
  D2OBJ *tmp[385];
  D2OBJ *o;
  int i, j, first, n;

  first = -1;
  j = -1;
  w = &d2_WinsTbl[win];
  for (i = 0x2ff; i >= 0; i--) {
    o = d2_DrawOrder[i];
    if (o != 0) {
      if (o->id == w->parent) {
        j = i;
        break;
      }
      /* @original the entry tested again (a second test eax,eax) */
      if (d2_DrawOrder[i] != 0 && o->win == w && first == -1)
        first = i;
    }
  }
  if (first == -1)
    first = j;
  n = (first - j) * 4 + 4;
  memcpy(tmp, &d2_DrawOrder[j], n);
  memmove(&d2_DrawOrder[j], &d2_DrawOrder[first + 1], 0xbf8 - first * 4);
  for (i = 0x2ff; i >= 0; i--)
    if (d2_DrawOrder[i] != 0)
      break;
  memcpy(&d2_DrawOrder[i + 1], tmp, n);
  for (i = 0; i < w->nobjs; i++)
    d2_RaiseObject(w->objs[i]);
}
/* 0x4730e0, puts an object into the draw order list just above its window */

void d2_AddToDrawOrder(int obj, D2WIN *win) {
  D2OBJ *p;
  int i;

  i = 0;
  do {
    if (d2_DrawOrder[i] == &d2_Objs_ptr[obj]) {
      if (i == 0x2ff)
        d2_DrawOrder[0x2ff] = 0;
      else
        memmove(&d2_DrawOrder[i], &d2_DrawOrder[i + 1], 0xbf8 - i * 4);
      break;
    }
    i++;
  } while (i < 0x2ff);
  i = 0x2ff;
  while ((p = d2_DrawOrder[i], p == 0 || ((p->win != win || p->type == 0x40) &&
                                          p->id != win->parent))) {
    i--;
    if (i < 0) {
      err_Message("Toby, wir haben ein Problem...");
      return;
    }
  }
  if (i >= 0) {
    memmove(&d2_DrawOrder[i + 2], &d2_DrawOrder[i + 1], 0xbf8 - i * 4);
    d2_DrawOrder[i + 1] = &d2_Objs_ptr[obj];
    return;
  }
  err_Message("Toby, wir haben ein Problem...");
}

/* 0x4731d0, creates a picture object on a window (position scrolled in both directions) */
int d2_WinOpenPic(int x, int y, int pic, int win) {
  D2WIN *w = &d2_WinsTbl[win];
  int obj;

  if (!w->active)
    return -1;
  if (w->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
  w->objs[w->nobjs] = d2_CreatePicObj(w->x - w->scrollX + x, w->y - w->scrollY + y, pic);
  obj = w->objs[w->nobjs];
  if (obj != -1)
    d2_AddToWin(obj, win); /* tl:0x462d2b: the window and clip set up there */
  return obj;
}
/* 0x473350, the same without the horizontal scroll, and with a style */

int d2_WinOpenPicStyled(int x, int y, int pic, int win, int a) {
  D2WIN *w = &d2_WinsTbl[win];
  int obj, bw, bh;

  if (!w->active)
    return -1;
  if (w->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
/* tl:0x462d84..0x462da4: both sums in 16 bits, sign-extended */
  w->objs[w->nobjs] = d2_CreatePicObj((short)(w->x + x), (short)(w->y - w->scrolly + y), pic);
  obj = w->objs[w->nobjs];
  if (obj != -1) {
    d2_AddToDrawOrder(obj, w);
    d2_Objs_ptr[obj].win = w;
    d2_Objs_ptr[obj].clipy0 = 0;
    d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
    d2_Objs_ptr[obj].clipx0 = 0;
    d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
    d2_Objs_ptr[obj].buf = d2_Objs_ptr[w->parent].buf;
    d2_Objs_ptr[obj].disabled = d2_Objs_ptr[w->parent].disabled;
    d2_ScaleObject(obj, a);
    w->nobjs++;
/* tl:0x462e65: no frame border added */
    if (y + d2_Objs_ptr[obj].h > w->contentHeight)
      w->contentHeight = y + d2_Objs_ptr[obj].h;
  }
  return obj;
}
/* 0x4734d0, sets the text of a text object */

void d2_SetObjText(int obj, char *text) {

  strcpy(d2_Objs_ptr[obj].text, text);
  if (d2_Objs_ptr[obj].centred == 0 && d2_Objs_ptr[obj].rightAligned == 0)
    d2_Objs_ptr[obj].w = d2_TextWidth(text, d2_Objs_ptr[obj].font);
}
/* 0x473540, sets the caption of a button and its width */

void d2_SetCaption(int obj, char *text) {
  D2OBJ *o = &d2_Objs_ptr[obj];
  void *pic;
  D2SHP *f0, *f1;
  int a, b;

  if (d2_Objs_ptr[obj].type == 9) {
    pic = o->data;
    f0 = d2_GetFrame(pic, 0);
    f1 = d2_GetFrame(pic, 1);
    a = d2_TextWidth(text, d2_DefaultFont) + f1->w + 4 + f0->w;
    strncpy(o->u.text, text, 0x3f);
    d2_Objs_ptr[obj].w = a;
    return;
  }
  if (d2_GetObjPicSize(obj, &a, &b) == 0)
    a = 0x18;
  strncpy(d2_Objs_ptr[obj].u.text, text, 0x3f);
  if (d2_Objs_ptr[obj].centred == 0) {
    d2_Objs_ptr[obj].w = d2_TextWidth(text, d2_Objs_ptr[obj].font) + 6 + a;
    return;
  }
  d2_Objs_ptr[obj].w = a;
}
/* 0x473650, creates a text label on a window */

int d2_CreateWinText(int x, int y, char *text, int win) {
  D2WIN *w = &d2_WinsTbl[win];
  int obj;

  if (!w->active)
    return -1;
  if (w->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
  obj = d2_NewObject();
  d2_Objs_ptr[obj].text = mem_Alloc(0x101, "d2:ShowTxt");
  if (d2_Objs_ptr[obj].text == 0)
    return -1;
  strcpy(d2_Objs_ptr[obj].text, text);
  if (w->font != 0)
    d2_Objs_ptr[obj].font = w->font;
  else
    d2_Objs_ptr[obj].font = d2_DefaultFont;
  d2_Objs_ptr[obj].type = 0x43;
  d2_Objs_ptr[obj].x = w->x + x;
/* tl:0x463020: the dword scroll offset; the height is the font bank's (tl:0x463156) */
  d2_Objs_ptr[obj].y = (w->y - w->scrollY) + y;
  d2_Objs_ptr[obj].w = d2_TextWidth(text, d2_Objs_ptr[obj].font) + 0x60;
  d2_Objs_ptr[obj].h = ((D2BANK *)d2_GetPic(d2_Objs_ptr[obj].font))->h;
  d2_Objs_ptr[obj].drawFrames = 2;
  d2_Objs_ptr[obj].win = w;
  d2_Objs_ptr[obj].data = w;
  d2_Objs_ptr[obj].clipy0 = w->y;
  d2_Objs_ptr[obj].clipy1 = w->h + w->y;
  d2_Objs_ptr[obj].clipx0 = w->x;
  d2_Objs_ptr[obj].clipx1 = w->w + w->x;
  d2_Objs_ptr[obj].buf = d2_Objs_ptr[w->parent].buf;
  if (y + d2_Objs_ptr[obj].h > w->contentHeight)
    w->contentHeight = y + d2_Objs_ptr[obj].h;
  d2_AddToDrawOrder(obj, w);
  w->objs[w->nobjs] = obj;
  w->nobjs++;
  return obj;
}
/* 0x473860, creates a text label on the screen */

int d2_CreateScreenText(int x, int y, char *text) {
  int obj;
/* tl:0x4632d5: the width is not cut to 16 bits */
  int tw;

  obj = d2_NewObject();
  d2_Objs_ptr[obj].text = mem_Alloc(0x101, "d2:ShowTxt");
  if (d2_Objs_ptr[obj].text == 0)
    return -1;
  strcpy(d2_Objs_ptr[obj].text, text);
  d2_Objs_ptr[obj].font = d2_DefaultFont;
  d2_Objs_ptr[obj].type = 0x43;
  d2_Objs_ptr[obj].x = x;
  d2_Objs_ptr[obj].y = y;
  tw = d2_TextWidth(text, d2_Objs_ptr[obj].font);
  d2_Objs_ptr[obj].w = tw + 0x60;
  d2_Objs_ptr[obj].h = d2_FontHeight_val;
  d2_Objs_ptr[obj].drawFrames = 2;
  d2_Objs_ptr[obj].clipy0 = 0;
  d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[obj].clipx0 = 0;
  d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
  return obj;
}
/* 0x473980, creates a caption object on a window */

/* tl:0x463350: dword coordinates */
int d2_CreateWinCaption(int x, int y, char *text, int win) {
  D2WIN *w = &d2_WinsTbl[win];
  int obj;

  if (!w->active)
    return -1;
  if (w->nobjs >= 0x180) {
    err_Message("Too many objects on window!");
    return -1;
  }
  obj = d2_NewObject();
  strcpy(&d2_Objs_ptr[obj].u.text[4], text);
  if (w->font != 0)
    d2_Objs_ptr[obj].font = w->font;
  else
    d2_Objs_ptr[obj].font = d2_DefaultFont;
  d2_Objs_ptr[obj].type = 0x46;
  d2_Objs_ptr[obj].x = w->x + x;
  d2_Objs_ptr[obj].y = (w->y - w->scrollY) + y;
  d2_Objs_ptr[obj].w = d2_TextWidth(text, d2_Objs_ptr[obj].font) + 0x60;
  d2_Objs_ptr[obj].h = d2_FontHeight_val;
  d2_Objs_ptr[obj].drawFrames = 2;
  d2_Objs_ptr[obj].win = w;
  d2_Objs_ptr[obj].data = w;
  d2_Objs_ptr[obj].clipy0 = 0;
  d2_Objs_ptr[obj].clipy1 = d2_ScreenHVar;
  d2_Objs_ptr[obj].clipx0 = 0;
  d2_Objs_ptr[obj].clipx1 = d2_ScreenWidth;
  d2_Objs_ptr[obj].buf = d2_Objs_ptr[w->parent].buf;
  d2_AddToDrawOrder(obj, w);
  w->objs[w->nobjs] = obj;
  w->nobjs++;
  return obj;
}
/* 0x473b30, replaces the string of an input object inside the window text */

void d2_ReplaceInputText(int obj, char *text) {
  D2OBJ *o = &d2_Objs_ptr[obj];
  D2WIN *w = o->win;
  char *buf;
  int len, old;

  if (w && (buf = (char *)o->u.s.value) != 0) {
    old = o->insertedLen;
    if (old)
      memmove(buf, buf + old, strlen(w->text) + (w->text - buf) + 1);
    len = strlen(text);
    o->insertedLen = len;
    memmove((char *)o->u.s.value + len, (char *)o->u.s.value,
            strlen(w->text) + (w->text - (char *)o->u.s.value) + 1);
    memcpy((char *)o->u.s.value, text, len);
    o->w = d2_TextWidth(text, o->font);
    strcpy(&o->u.text[4], text);
  }
}
/* 0x473c10, d2_Open (error strings): allocates the lists, reads the picture table of the gfx file dir\gfx\file,
   loads the locked pictures, makes the surfaces and finds the standard pictures; 0 on failure */

/* tl:0x4635e0, the TL's: the texture limits from the device's caps, the list of banks kept uncompressed
   (gfx\no_compression.ini, names in quotes), the screen surface around the device's back buffer, a white 32 x 32
   background tile, no back or front surface; the slot of d2_TextCursorPic (tl:0x627bbc) holds "_HEADLINE_GOLD_BIG",
   the headline font's picture (d2_DrawTextLine tl:0x45ee69 and d2_DrawWindowText tl:0x4609c6 add twice the font's
   offset from the default font to it) */
int d2_Open(int hwnd, int w, int h, char *dir, char *file) {
  D2SURF desc;
  D2SURFDESC8 sd;
  char path[256];
  char line[256];
  char name[256];
  char msg[1024];
  int i, x, y;
  char *p;

  d2_MainWindow = 0;
  d2_DrawOrder = mem_Alloc(0x300 * sizeof(D2OBJ *), "d2:zorder");
  d2_Objs_ptr = mem_Alloc(0x300 * sizeof(D2OBJ), "d2:obj");
  d2_Pics = mem_Alloc(0x800 * sizeof(D2PIC), "d2:fileobj");
  d2_Dirty[0] = mem_Alloc(0x300 * sizeof(D2RECT), "d2:d2_RedrawInfo0");
  d2_Dirty[1] = mem_Alloc(0x300 * sizeof(D2RECT), "d2:d2_RedrawInfo1");
  d2_RedrawInfo2 = mem_Alloc(0x3000, "d2:d2_RedrawInfo2");
  d2_Shapes = mem_Alloc(0x300 * sizeof(D2SHAPE), "d2:RedrawInfoVirtual");
  d2_ShapeMaxTile = d8_D3DCaps.MaxTextureWidth;
  if (d8_D3DCaps.MaxTextureWidth >= d8_D3DCaps.MaxTextureHeight)
    d2_ShapeMaxTile = d8_D3DCaps.MaxTextureHeight;
  d2_ShapeDXT5 = 1;
  d2_TexPow2 = (char)(d8_D3DCaps.TextureCaps & 2);
  d2_TexSquare = (char)(d8_D3DCaps.TextureCaps & 0x20);
  d2_MaxTexSize = d8_D3DCaps.MaxTextureWidth;
  if (d8_D3DCaps.MaxTextureWidth >= d8_D3DCaps.MaxTextureHeight)
    d2_MaxTexSize = d8_D3DCaps.MaxTextureHeight;
  d2_InitRenderTarget();
  d2_InitShapes();
  memset(d2_WinsTbl, 0, 0x60 * sizeof(D2WIN));
  d2_Objs_ptr[0].id = 0;
  memset(d2_Pics, 0, 4);
  d2_DrawOrder[0] = 0;
  memset(&d2_rRectDirty, 0, sizeof(d2_rRectDirty));
  memset(d2_FadingsArray, 0, sizeof(d2_FadingsArray));
  for (i = 0; i < 0x30; i++)
    d2_Views_jzo5[i].id = i;
  for (i = 0; i < 0x60; i++)
    d2_WinsTbl[i].id = i;
  for (i = 0; i < 0x300; i++)
    d2_Objs_ptr[i].id = i;
  if (d2_File)
    return 0;
  sprintf(path, "%sgfx\\%s", dir, file);
  strcpy(d2_GraphicsPathname, path);
  strcpy(d2_szGfxDir, path);
  p = strrchr(d2_szGfxDir, '\\');
  if (p)
    p[1] = 0;
  d2_File = fopen(path, "rb");
  if (!d2_File) {
    sprintf(msg, "Could not open graphicfile:%s", path);
    return 0;
  }
  fread(&d2_NPics, sizeof(d2_NPics), 1, d2_File);
  if (d2_NPics > 0x800) {
    fclose(d2_File);
    err_Message("d2_Open:Too many Objects in GFX-File...");
    return 0;
  }
  for (i = 0; i < d2_NPics; i++)
    fread(&d2_Pics[i], sizeof(d2_Pics[i]), 1, d2_File);
  fclose(d2_File);
  sprintf(path, "%sgfx\\no_compression.ini", dir);
  d2_File = fopen(path, "rt");
  if (d2_File) {
    d2_NoDxtCount = 0;
    fseek(d2_File, 0, 0);
    do {
      memset(line, 0, 0x60);
      fgets(line, 0x60, d2_File);
      p = strchr(line, '"');
      if (p) {
        p++;
        *strchr(p, '"') = 0;
        strcpy(name, p);
        d2_NoDxtCount++;
      }
    } while (!feof(d2_File));
    d2_NoDxtNames = mem_Alloc(d2_NoDxtCount * 0x30, "d2:compinfo");
    fseek(d2_File, 0, 0);
    d2_NoDxtCount = 0;
    do {
      memset(line, 0, 0x60);
      fgets(line, 0x60, d2_File);
      p = strchr(line, '"');
      if (p) {
        p++;
        *strchr(p, '"') = 0;
        strcpy(name, p);
        strcpy(d2_NoDxtNames[d2_NoDxtCount++], name);
      }
    } while (!feof(d2_File));
    fclose(d2_File);
  }
  d2_SetColourFormat(0, 1);
  for (i = 0; i < d2_NPics; i++)
    if ((d2_Pics[i].flags & 1) && d2_Pics[i].size)
      d2_LoadPic(i, 0);
  d2_ScreenScale = (float)w * 0.00125f;
  if (w == 800)
    d2_PicBase = 0;
  else if (w == 0x400)
    d2_PicBase = 1;
  else if (w == 0x480)
    d2_PicBase = 2;
  d2_MainWindow = hwnd;
  d2_ScreenHVar = h;
  d2_ScreenWidth = w;
  d2_SetClipRect(0, 0, w, h);
  d2_HalfScreenW = d8_DisplayMode.Width / 2;
  d2_HalfScreenH = d8_DisplayMode.Height / 2;
  memset(&desc, 0, sizeof desc);
  d2_ScreenSurf = 0;
  desc.w = d8_DisplayMode.Width;
  desc.h = d8_DisplayMode.Height;
  d8_Device->lpVtbl->GetBackBuffer(d8_Device, 0, 0, &desc.surf);
  d2_ScreenSurf = d2_MakeSurface(&desc, 4);
  if (!d2_ScreenSurf)
    return 0;
  d2_GetSurfaceDesc(d2_ScreenSurf, (struct _DDSURFACEDESC2 *)&sd);
  if (d2_LockSurface(d2_ScreenSurf)) {
    d2_ClearSurface(d2_ScreenSurf);
    d2_UnlockSurface(d2_ScreenSurf);
  }
  memset(&desc, 0, sizeof desc);
  desc.w = 0x20;
  desc.h = 0x20;
  desc.format = d2_ShapeFormat;
  d2_BackgroundTile = d2_MakeSurface(&desc, 2);
  if (!d2_BackgroundTile)
    return 0;
  d2_LockSurface(d2_BackgroundTile);
  for (y = 0; y < 0x20; y++)
    for (x = 0; x < 0x20; x++)
      d2_PutPixelRGB(x, y, 0xff, 0xff, 0xff, d2_BackgroundTile);
  d2_UnlockSurface(d2_BackgroundTile);
  d2_SetFont(d2_FindPic("_FONT"));
  d2_CaptionTex = d3if_LoadSprite("BLACK", 0);
  if (!d2_CaptionTex)
    err_Message("d2_Open: Could not init transparency...");
  d2_ScrollMarkerPic = d2_FindPic("_WIN_ICONS");
  d2_FramePic = d2_FindPic("_SLIDER_INPUT");
  d2_DefaultFont = d2_FindPic("_FONT");
  d2_ButtonPulldownPic = d2_FindPic("_BUTTON_PULLDOWN");
  d2_WinBorderPic = d2_FindPic("_WIN_BORDER");
  d2_WinBorderPergaPic = d2_FindPic("_WIN_BORDER_PERGA");
  d2_MiscPic = d2_FindPic("_MISC");
  d2_PointerPicIndex = d2_FindPic("_MOUSE_CURSOR");
  d2_ExtraSymbolsPic = d2_FindPic("_EXTRA_SYMBOLS");
  d2_TextCursorPic = d2_FindPic("_HEADLINE_GOLD_BIG");
  return 1;
}
/* 0x4741a0, raises the windows of view v to the top of the draw order */

void d2_RaiseViewWindows(int v) {
  int i;

  for (i = 0; i < d2_Views_jzo5[v].nwins; i++)
    d2_RaiseWindow(d2_Views_jzo5[v].wins[i]);
}

/* 0x474b30 in the order of the file: 0x4741f0 first (loads the view), below */

/* 0x4741f0, loads the form file x (forms\x.form) as a view: one window per record, the items (pictures, texts,
   inputs, sliders) become objects; the view is moved to (x, y) unless one of them is 0 and kept inside the screen;
   returns the number of the view, or -1 */
/* tl:0x463d60, the TL's: a picture item is opened with whatever d2_FindPic returns (tl:0x46426a..0x46428f: no -1
   test between the call and d2_WinOpenPic, the exe's has one); the version-0 font: the image tests fnt and lays the
   movsx arm first (tl:0x46453c je / movsx eax, ax / jmp), so fnt != 0 is the if; the move at the end runs when x
   OR y is set (tl:0x464618 jne past the y test into the d2_MoveObj call); the version-0 parent read twice as the
   version-2 one (one load, kept in esi).
   Byte since round 89. What the image proves is three operand orders, all decided by optimizer ids (C2 sorts a
   sum's operands by (id & 0x3ff) << 6 for a temporary, id << 5 for a global): the four stores
   d2_Objs_ptr[pic].checkable / interactive add the global first (tl:0x4642b2 [edx + ecx + 0x58]), the text
   item's two add it second (tl:0x46439f [edi + edx + 8]), and both parent sums add view * 0xaf second
   (tl:0x463fe4 add eax, ecx; tl:0x463faa lea edx, [esi + ecx]). With Qp / Qt the ids of pic * 0x2f4 / o * 0x2f4,
   B of view * 0xaf and A1 / A2 of the version-2 / version-0 parent loads as the strength reducer re-expresses
   them: (Qp & 0x3ff) <= 0x17 < (Qt & 0x3ff), (B & 0x3ff) < (A1 & 0x3ff), (A2 & 0x3ff), i.e. A2 - Qp <= 1023 - x
   and A1 - B >= 1025 with x = Qp & 0x3ff in 8..23. Three things of ours meet them (OURS-FIT, each marked where
   it stands; notes/tl-layout-deferred.md, round 89):
   - the version records through casts of r, no D2FORM2 * / D2FORM0 * block locals: a copy local costs about
     eight walk entries a field when C2 propagates it (105 here, all between Qp and A1), and A2 - Qp was 1104;
   - five self-assignments in front of the parent object's store: 20 walk entries between B and Qp and 3
     behind (A1 - B 1004 -> 1027, A2 - Qp 999 -> 1002), no instruction;
   - the disabled sum at the end with 82 terms: the optimizer's first id 0x720, Qp 0x812 */
int d2_OpenForm(int x, int y, char *name) {
  char buf[0x100] = "";
  char msg[0x100];
  char hdr[5];
  unsigned char fl;
  void *f;
  int n, ver, view, i, k, win, pw, o, pic, idx;
  D2WIN *ww, *pww;
  D2FORMH *r;

  strcpy(buf, name);
  if (d2_FullFormPath == 0) {
    strcpy(buf, d2_FormsDir);
    strcat(buf, name);
    strcat(buf, ".form");
  }
  f = vfs_Tfopen(buf, "rb", vfs_Root);
  if (f == 0) {
    sprintf(msg, "Konnte die Form\n %s\nnicht laden...", name);
    return -1;
  }
  vfs_fread(hdr, 1, 4, f);
  hdr[4] = 0;
  ver = hdr[3] - '0';
  if (ver == 2) {
    vfs_fread(&n, sizeof(n), 1, f);
    vfs_fread(d2_Forms2, sizeof(D2FORM2), n, f);
  } else {
    ver = 0;
    vfs_fseek(f, 0, 0);
    vfs_fread(&n, sizeof(n), 1, f);
    vfs_fread(d2_Forms0, sizeof(D2FORM0), n, f);
  }
  vfs_fclose(f);
  for (i = 1; d2_Views_jzo5[i].nwins != 0; i++)
    if (i >= 0x30)
      return -1;
  if (i >= 0x30)
    return -1;
  view = i;
  d2_Views_jzo5[view].firstObj = d2_HighestObj - 1;
  for (i = 0; i < n; i++) {
    r = &d2_Forms2[i].h;
    if (ver == 0) {
      r = &d2_Forms0[i].h;
      if (d2_Forms0[i].parent != 0) {
        pw = d2_Views_jzo5[view].wins[d2_Forms0[i].parent - 1];
        pww = &d2_WinsTbl[pw];
      }
    } else if (ver == 2) {
      if (d2_Forms2[i].parent != 0) {
        pw = d2_Views_jzo5[view].wins[d2_Forms2[i].parent - 1];
        pww = &d2_WinsTbl[pw];
      }
      if (d2_Forms2[i].parent != 0)
/* tl:0x463ff6: 16-bit positions (the TL's d2_CreateChildWindow takes ints) */
        d2_Views_jzo5[view].wins[i] = d2_CreateChildWindow((short)(r->x - pww->x), (short)(d2_Forms2[i].h.y - pww->y),
                                   d2_Forms2[i].h.w, d2_Forms2[i].h.h, d2_Forms2[i].h.flags, pw);
      else
        d2_Views_jzo5[view].wins[i] = d2_CreateWindow(r->x, d2_Forms2[i].h.y, d2_Forms2[i].h.w, d2_Forms2[i].h.h, d2_Forms2[i].h.flags);
      if (d2_Forms2[i].bg[0] != 0)
        d2_SetBackgroundTexture(d2_Forms2[i].bg, d2_LastWindow);
      if ((d2_WinsTbl[d2_LastWindow].flags & 1) && d2_Forms2[i].alpha == 0.0f)
        d2_WinsTbl[d2_LastWindow].alpha = 0.65f;
      else
        d2_WinsTbl[d2_LastWindow].alpha = d2_Forms2[i].alpha;
    }
    if (ver == 0) {
      if (d2_Forms0[i].parent != 0)
/* tl:0x4640ee: 16-bit positions */
        d2_Views_jzo5[view].wins[i] = d2_CreateChildWindow((short)(d2_Forms0[i].h.x - pww->x),
                                   (short)(d2_Forms0[i].h.y - pww->y), d2_Forms0[i].h.w, d2_Forms0[i].h.h,
                                   d2_Forms0[i].h.flags, pw);
      else /* @original x through r, the rest by index: the original's record pointer of this loop starts at d2_Forms0
              itself (0x4743d7), which VC6 only picks when this last call does not end on d2_Forms0[i].h.x */
        d2_Views_jzo5[view].wins[i] = d2_CreateWindow(r->x, d2_Forms0[i].h.y, d2_Forms0[i].h.w, d2_Forms0[i].h.h, d2_Forms0[i].h.flags);
    }
    ww = &d2_WinsTbl[d2_Views_jzo5[view].wins[i]];
    if (ver == 2) {
      if (((D2FORM2 *)r)->font[0] != 0)
        ww->font = d2_FindPic(((D2FORM2 *)r)->font);
      else
        ww->font = d2_FindPic("_FONT");
      if (((D2FORM2 *)r)->pic[0] != 0) {
        ww->bgpic = d2_FindPic(((D2FORM2 *)r)->pic);
        d2_AddRefcount(ww->bgpic);
      }
/* tl:0x4641aa: the image stores left, top, right, bottom; the statements in the exe's order (left, right, top,
   bottom) are the ones VC6 schedules so */
      ww->ml = ((D2FORM2 *)r)->m[0];
      ww->mr = ((D2FORM2 *)r)->m[1];
      ww->mt = ((D2FORM2 *)r)->m[2];
      ww->mb = ((D2FORM2 *)r)->m[3];
      if (ww->flags & 4) {
        idx = d2_FindPic(((D2FORM2 *)r)->frame);
        ww->frame = idx;
        if (idx == -1)
          ww->frame = d2_WinBorderPic;
      }
    }
    /* OURS-FIT, no instruction (VC6 drops a store of the value just loaded): these five self-assignments are 20
       entries of the optimizer's expression walk between view * 0xaf (the version-0 parent statement) and
       pic * 0x2f4 and 3 behind it, which the two parent sums and the picture item's stores need (the function's
       comment). What stood here in the original is not known */
    d2_Objs_ptr[ww->parent].x = d2_Objs_ptr[ww->parent].x;
    d2_Objs_ptr[ww->parent].y = d2_Objs_ptr[ww->parent].y;
    d2_Objs_ptr[ww->parent].w = d2_Objs_ptr[ww->parent].w;
    d2_Objs_ptr[ww->parent].h = d2_Objs_ptr[ww->parent].h;
    ww->x = ww->x;
    d2_Objs_ptr[d2_WinsTbl[d2_Views_jzo5[view].wins[i]].parent].buf = &d2_Views_jzo5[view];
    win = d2_Views_jzo5[view].wins[i];
    d2_Views_jzo5[view].nwins++;
    for (k = 0; k < r->n; k++) {
      if (r->type[k] < 0x40) {
        /* @original a second index variable: the image adds d2_Objs_ptr first in these four stores (tl:0x4642b2
           [edx + ecx + 0x58]) and second in the text item's two (tl:0x46439f [edi + edx + 8]); VC6 makes one
           CSE temporary per expression text, so with o in both they share one id and one order. Which branch had
           the other name is ours (pic, declared by the exe's copy; idx in the text branch compiles alike) */
        pic = d2_WinOpenPic(r->ix[k], r->iy[k], d2_FindPic(r->name[k]), win);
        if (r->kind[k] == 0x12) {
          d2_Objs_ptr[pic].checkable = 1;
          d2_Objs_ptr[pic].interactive = 0;
        }
        if (r->kind[k] == 8) {
          d2_Objs_ptr[pic].checkable = 0;
          d2_Objs_ptr[pic].interactive = 1;
        }
        d2_Objs_ptr[pic].buf = &d2_Views_jzo5[view];
      }
      if (r->type[k] == 0x43 && strcmp(r->name[k], "") != 0) {
        idx = txt_FindKey(r->name[k]);
        if (idx != -1) {
          o = d2_CreateWinText(r->ix[k], r->iy[k], txt_Ptrs[idx], win);
          d2_Objs_ptr[o].pic = txt_FindKey(r->name[k]);
          d2_Objs_ptr[o].buf = &d2_Views_jzo5[view];
        }
        continue;
      }
      if (r->type[k] == 0x41) {
        int w, h;

        fl = (unsigned char)r->kind[k];
        w = (r->kind[k] >> 8) & 0xff;
        h = (r->kind[k] >> 16) & 0xff;
        o = d2_WinOpenInput(r->ix[k], r->iy[k], w, h, fl, win);
        d2_Objs_ptr[o].buf = &d2_Views_jzo5[view];
      } else if (r->type[k] == 0x45) {
        fl = (unsigned char)r->kind[k];
        o = d2_WinOpenSlider(r->ix[k], r->iy[k], ((D2FORM2 *)r)->slen[k], 0,
                             100, d2_FindPic(r->name[k]), fl, win);
        d2_Objs_ptr[o].buf = &d2_Views_jzo5[view];
      }
    }
    if (r->key[0] != 0) {
      idx = txt_FindKey(r->key);
      if (idx != -1)
        strcpy(ww->text, txt_Ptrs[idx]);
      ww->keyidx = idx;
    } else
      ww->keyidx = -1;
    if (ver == 0) {
      short fnt;

      ww->ml = ((D2FORM0 *)r)->m[0];
      ww->mr = ((D2FORM0 *)r)->m[1];
      ww->mt = ((D2FORM0 *)r)->m[2];
      ww->mb = ((D2FORM0 *)r)->m[3];
      fnt = (short)((D2FORM0 *)r)->font;
      if (fnt != 0)
        ww->font = fnt;
      else
        ww->font = d2_FindPic("_FONT");
      if (((D2FORM0 *)r)->bgpic > 0)
        ww->bgpic = ((D2FORM0 *)r)->bgpic;
    }
  }
  d2_Views_jzo5[view].active = 1;
  d2_Views_jzo5[view].shown = 1;
  d2_Views_jzo5[view].enabled = 1;
  d2_Views_jzo5[view].id = view;
  d2_CurrentView = view;
  d2_FullFormPath = 0;
  strcpy(d2_Views_jzo5[view].pad22c, name);
  ww = &d2_WinsTbl[d2_Views_jzo5[view].wins[0]];
  if (x != 0 || y != 0)
    d2_MoveObj(x, y, ww->parent);
  if (ww->x + ww->w > d2_ScreenWidth)
    d2_MoveObj(d2_ScreenWidth - ww->w, ww->y, ww->parent);
  /* OURS-FIT (OURS-IDSHIFT), dead code, no instruction: VC6 orders the commutative operands of a sum by a hash of
     their symbol / temporary ids (vc6-matching, "The hash in a commutative operand's sort key"); this sum's C1
     temporaries come in blocks of 32 ids (about one block per two terms) and set the optimizer's first id: 0x720
     with 81 to 83 terms (0x380 without the sum), which puts pic * 0x2f4 at 0x812 (& 0x3ff = 0x12, below
     d2_Objs_ptr's 0x2f / 2) and with it every id-ordered sum of the function into the image's order (the function's
     comment; tl:0x463faa, tl:0x463fe4, tl:0x4642b2, tl:0x46439f, the tail strcpy's [ecx + esi] at tl:0x4645ea) */
  if (0) {
    n = d2_Views_jzo5[view + 0].wins[i + 0] + d2_Views_jzo5[view + 1].wins[i + 1] + d2_Views_jzo5[view + 2].wins[i + 2] +
        d2_Views_jzo5[view + 3].wins[i + 3] + d2_Views_jzo5[view + 4].wins[i + 4] + d2_Views_jzo5[view + 5].wins[i + 5] +
        d2_Views_jzo5[view + 6].wins[i + 6] + d2_Views_jzo5[view + 7].wins[i + 7] + d2_Views_jzo5[view + 8].wins[i + 8] +
        d2_Views_jzo5[view + 9].wins[i + 9] + d2_Views_jzo5[view + 10].wins[i + 10] + d2_Views_jzo5[view + 11].wins[i + 11] +
        d2_Views_jzo5[view + 12].wins[i + 12] + d2_Views_jzo5[view + 13].wins[i + 13] +
        d2_Views_jzo5[view + 14].wins[i + 14] + d2_Views_jzo5[view + 15].wins[i + 15] +
        d2_Views_jzo5[view + 16].wins[i + 16] + d2_Views_jzo5[view + 17].wins[i + 17] +
        d2_Views_jzo5[view + 18].wins[i + 18] + d2_Views_jzo5[view + 19].wins[i + 19] +
        d2_Views_jzo5[view + 20].wins[i + 20] + d2_Views_jzo5[view + 21].wins[i + 21] +
        d2_Views_jzo5[view + 22].wins[i + 22] + d2_Views_jzo5[view + 23].wins[i + 23] +
        d2_Views_jzo5[view + 24].wins[i + 24] + d2_Views_jzo5[view + 25].wins[i + 25] +
        d2_Views_jzo5[view + 26].wins[i + 26] + d2_Views_jzo5[view + 27].wins[i + 27] +
        d2_Views_jzo5[view + 28].wins[i + 28] + d2_Views_jzo5[view + 29].wins[i + 29] +
        d2_Views_jzo5[view + 30].wins[i + 30] + d2_Views_jzo5[view + 31].wins[i + 31] +
        d2_Views_jzo5[view + 32].wins[i + 32] + d2_Views_jzo5[view + 33].wins[i + 33] +
        d2_Views_jzo5[view + 34].wins[i + 34] + d2_Views_jzo5[view + 35].wins[i + 35] +
        d2_Views_jzo5[view + 36].wins[i + 36] + d2_Views_jzo5[view + 37].wins[i + 37] +
        d2_Views_jzo5[view + 38].wins[i + 38] + d2_Views_jzo5[view + 39].wins[i + 39] +
        d2_Views_jzo5[view + 40].wins[i + 40] + d2_Views_jzo5[view + 41].wins[i + 41] +
        d2_Views_jzo5[view + 42].wins[i + 42] + d2_Views_jzo5[view + 43].wins[i + 43] +
        d2_Views_jzo5[view + 44].wins[i + 44] + d2_Views_jzo5[view + 45].wins[i + 45] +
        d2_Views_jzo5[view + 46].wins[i + 46] + d2_Views_jzo5[view + 47].wins[i + 47] +
        d2_Views_jzo5[view + 48].wins[i + 48] + d2_Views_jzo5[view + 49].wins[i + 49] +
        d2_Views_jzo5[view + 50].wins[i + 50] + d2_Views_jzo5[view + 51].wins[i + 51] +
        d2_Views_jzo5[view + 52].wins[i + 52] + d2_Views_jzo5[view + 53].wins[i + 53] +
        d2_Views_jzo5[view + 54].wins[i + 54] + d2_Views_jzo5[view + 55].wins[i + 55] +
        d2_Views_jzo5[view + 56].wins[i + 56] + d2_Views_jzo5[view + 57].wins[i + 57] +
        d2_Views_jzo5[view + 58].wins[i + 58] + d2_Views_jzo5[view + 59].wins[i + 59] +
        d2_Views_jzo5[view + 60].wins[i + 60] + d2_Views_jzo5[view + 61].wins[i + 61] +
        d2_Views_jzo5[view + 62].wins[i + 62] + d2_Views_jzo5[view + 63].wins[i + 63] +
        d2_Views_jzo5[view + 64].wins[i + 64] + d2_Views_jzo5[view + 65].wins[i + 65] +
        d2_Views_jzo5[view + 66].wins[i + 66] + d2_Views_jzo5[view + 67].wins[i + 67] +
        d2_Views_jzo5[view + 68].wins[i + 68] + d2_Views_jzo5[view + 69].wins[i + 69] +
        d2_Views_jzo5[view + 70].wins[i + 70] + d2_Views_jzo5[view + 71].wins[i + 71] +
        d2_Views_jzo5[view + 72].wins[i + 72] + d2_Views_jzo5[view + 73].wins[i + 73] +
        d2_Views_jzo5[view + 74].wins[i + 74] + d2_Views_jzo5[view + 75].wins[i + 75] +
        d2_Views_jzo5[view + 76].wins[i + 76] + d2_Views_jzo5[view + 77].wins[i + 77] +
        d2_Views_jzo5[view + 78].wins[i + 78] + d2_Views_jzo5[view + 79].wins[i + 79] +
        d2_Views_jzo5[view + 80].wins[i + 80] + d2_Views_jzo5[view + 81].wins[i + 81];
  }
  return view;
}
/* 0x474b30, loads a view and makes it ready: its objects are hidden, the two images are created */

int d2_LoadView(int x, int y, char *name) {
  int view, i, j;
  D2VIEW *v;
  D2WIN *w;
  D2SURF desc;

  view = d2_OpenForm(x, y, name);
  if (view != 0) {
    v = &d2_Views_jzo5[view];
    for (i = 0; i < v->nwins; i++) {
      w = &d2_WinsTbl[v->wins[i]];
      d2_Objs_ptr[w->parent].disabled = 1;
      for (j = 0; j < w->nobjs; j++)
        d2_Objs_ptr[w->objs[j]].disabled = 1;
    }
    v->loaded = 1;
/* tl:0x464740: two 256 x 256 render targets in the display format for each view surface and
                        its texture */
    for (i = 0; i < 2; i++) {
      memset(&desc, 0, sizeof(desc));
      desc.w = 0x100;
      desc.h = 0x100;
      desc.format = d8_DisplayMode.Format;
      (&v->viewSurf)[i] = d2_MakeSurface(&desc, 0x10);
      memset(&desc, 0, sizeof(desc));
      desc.w = 0x100;
      desc.h = 0x100;
      desc.format = d8_DisplayMode.Format;
      (&v->viewTex)[i] = d2_MakeSurface(&desc, 0x10);
    }
    return view;
  }
  return 0;
}
/* 0x474ca0, sets the two textures of a view from two picture names: clears the old textures, fills in the new
   pictures and redraws the view; returns 0 when the view is not active or not loaded, else 1 */

int d2_SetViewTextures(int view, char *tex1, char *tex2) {
  D2VIEW *v = &d2_Views_jzo5[view];

  if (v->active == 0)
    return 0;
  if (v->loaded == 0)
    return 0;
  if (tex1 != 0 && tex2 != 0) {
    d2_ClearViewTextures(view);
    d2_FillViewTextures(view, tex1, tex2);
    d2_RedrawView(view);
  }
  return 1;
}
/* tl:0x464840, the TL's: copies each view texture's Direct3D texture back into its view surface (viewTex into
   viewSurf, texTex into texSurf) and forgets the two texture names (the walk is the image's: one pointer over viewTex /
   texTex, the view surface two slots before it) */

void d2_ClearViewTextures(int view) {
  D2VIEW *v = &d2_Views_jzo5[view];
  D2SURF **t;
  int i;

  for (i = 0, t = &v->viewTex; i < 2; i++, t++)
    d2_BlitPartFromDD(0, 0, (*t)->w, (*t)->h, (*t)->tex, 0, 0, t[-2]);
  v->tex1[0] = 0;
  v->tex2[0] = 0;
}
/* tl:0x4648b0, the TL's: copies the textures named tex1 / tex2 (in the display's format) into the view's texture
   surfaces, tex1 into viewTex, tex2 into texTex below tex1's height */

void d2_FillViewTextures(int view, char *tex1, char *tex2) {
  D2VIEW *v = &d2_Views_jzo5[view];
  TSTEXTURE *t1 = 0;
  TSTEXTURE *t2;
  char *s, *d;
  char c;

  if (tex1 != 0) {
    s = tex1;
    d = v->tex1;
    do {
      c = *s;
      d[s - tex1] = c;
      s++;
    } while (c != 0);
    t1 = tex_Find(tex1);
    if (t1 != 0) {
      tex_SetFormat(t1, d8_DisplayMode.Format);
      d2_BlitPartFromDD(0, 0, t1->size, t1->size, t1->d3dtex, 0, 0, v->viewTex);
    }
  }
  if (tex2 != 0) {
    s = tex2;
    d = v->tex2;
    do {
      c = *s;
      d[s - tex2] = c;
      s++;
    } while (c != 0);
    t2 = tex_Find(tex2);
    if (t2 != 0) {
      tex_SetFormat(t2, d8_DisplayMode.Format);
      d2_BlitPartFromDD(0, 0, t2->size, v->texTex->h, t2->d3dtex, 0, t1->size, v->texTex);
    }
  }
}
/* 0x474e80, draws the windows of a view onto its image and copies the image onto the textures */

/* tl:0x464990, the TL's: the view is drawn in two 256-pixel halves, each onto its render target (viewSurf, then
   texSurf, each first filled from its texture), the windows and objects moved up by 256 for the second; no shape
   rectangles; the quads queued since the call are flushed into each target. The clip's left edge is max(0, clipx0)
   (tl:0x464b28 setl; the top edge max(.., 0), setle). The halves are counted by k with yoff = -0x100 * k (round 65):
   the image's yoff is the strength-reduced induction variable of that product (tl:0x464e87 sub edi, 0x100; cmp edi,
   -0x200, the counter gone), which is why yoff is the first term of every sum it is in (tl:0x464a6b lea ecx, [edi +
   esi]; the caption's and the slider's yoff - viewY first); a yoff variable stepped by itself sorts last. The texture
   pointer tp = &v->viewTex + k and the do-while are ours (OURS-FIT): of the forms tried only this pair gives the o->x
   address temporary an id = 0 mod 4, which puts tw first in the caption's tw - viewX + o->x + 6 (tl:0x464cc9); the
   for loop over (&v->viewSurf)[k] / (&v->viewTex)[k] is the image but for that sum. */
void d2_RedrawView(int view) {
  D2VIEW *v;
  D2OBJ *o;
  D2WIN *w;
  D2SURF *surf;
  D2SURF **tp;
  int i, j, k, x, y, tw, th, first, yoff, wx, wy;
  unsigned int mode;

  first = d2_QuadCount;
  v = &d2_Views_jzo5[view];
  if (v->active != 0 && v->loaded != 0) {
    d2_RestoreShapes(v);
    k = 0;
    do {
      yoff = -0x100 * k;
      tp = &v->viewTex + k;
      surf = tp[-2];
      if (!(surf->makeFlags & 0x10)) {
        err_Message("Invalid form surface flags nicht da.... blah");
        return;
      }
      d2_BlitPartFromDD(0, 0, (*tp)->w, (*tp)->h, (*tp)->tex, 0, 0, surf);
      for (i = 0; i < v->nwins; i++) {
        int win = v->wins[i];

        w = &d2_WinsTbl[win];
        wy = w->y;
        wx = w->x;
        w->y = yoff + wy;
        d2_DrawWindow(win, surf);
        w->x = wx;
        w->y = wy;
        for (j = 0; j < w->nobjs; j++) {
          o = &d2_Objs_ptr[w->objs[j]];
          x = o->x - v->viewX;
          y = yoff - v->viewY + o->y;
          if (o->used != 0) {
            d2_SetClipRect(max(0, o->clipx0), max(o->clipy0 + yoff, 0), min(o->clipx1, 0x100),
                           min(o->clipy1 + yoff, 0x100));
            switch (o->type) {
            case 1:
              if (o->highlighted != 0)
                d2_DrawShapeMode3(x, y, surf, o->data, 0);
              else
                d2_DrawShape(x, y, surf, o->data, 0);
              break;
            case 4:
              d2_DrawAnim(o->input, surf);
              break;
            case 5:
            case 8:
              if (o->style & 2) {
                if (&d2_Objs_ptr[d2_PointerObj] == o || o->checked != 0) {
                  if (o->style & 1)
                    o->highlighted = 1;
                } else if (o->style & 1)
                  o->highlighted = 0;
              }
              if (o->highlighted != 0)
                d2_DrawShapeMode3(x, y, surf, o->data, o->input);
              else
                d2_DrawShape(x, y, surf, o->data, o->input);
              if (o->u.text[0] != 0) {
                int ex, ey, ew;

                if (o->font != 0)
                  d2_SetFont(o->font);
                mode = 0;
                if (o->highlighted)
                  mode = 2;
                else if (o->greyed)
                  mode = 1;
                if (o->centred != 0)
                  mode |= 8;
                if (o->rightAligned != 0)
                  mode |= 0x10;
                d2_GetObjPicSize(o->id, &tw, &th);
                if (o->captionX != -1) {
                  ex = o->captionX - v->viewX;
                  ew = o->w;
                } else {
                  ex = tw - v->viewX + o->x + 6;
                  ew = tw * 3 + o->w;
                }
                if (o->captionY != -1)
                  ey = yoff - v->viewY + o->captionY;
                else
                  ey = yoff - v->viewY + o->y - 1;
                d2_DrawTextBox(ex, ey, ew, o->h, surf, o->u.text, mode);
              }
              break;
            case 0x41:
              d2_DrawInput(o->input, surf);
              break;
            case 0x43:
              if (o->drawFrames > 0) {
                int font;

                d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
                font = d2_CurrentFont;
                d2_SetFont(o->font);
                mode = 0;
                if (o->highlighted)
                  mode = 2;
                else if (o->greyed)
                  mode = 1;
                if (o->centred != 0)
                  mode |= 8;
                d2_DrawTextBox(x, y, o->w, o->h, surf, o->text, mode);
                d2_SetFont(font);
              }
              break;
            case 0x45: {
              int sx = o->x, sy = o->y;

              o->x = sx - v->viewX;
              o->y = yoff - v->viewY + sy;
              d2_DrawSlider(o->id, surf);
              o->x = sx;
              o->y = sy;
              break;
            }
            }
          }
          d2_SetClipRect(0, 0, d2_ScreenWidth, d2_ScreenHVar);
        }
      }
      d2_FlushQuads(first, d2_RenderTarget, surf);
    } while (++k < 2);
  }
}

/* 0x4754d0, sets D2OBJ::clickDisabled of every object on the windows of a view */

void d2_EnableViewObjects(int view, int on) {
  D2VIEW *v = &d2_Views_jzo5[view];
  int i, j;

  if (v->active != 0) {
    for (i = 0; i < v->nwins; i++) {
      D2WIN *w = &d2_WinsTbl[v->wins[i]];

      for (j = 0; j < w->nobjs; j++)
        d2_Objs_ptr[w->objs[j]].clickDisabled = (on == 0);
    }
    v->shown = on;
  }
}
/* 0x475590, enables / disables the objects of a view */

void d2_SetViewEnabled(int view, int on) {
  D2VIEW *v = &d2_Views_jzo5[view];
  int i;

  if (v->active) {
    for (i = 0; i < 0x300; i++) {
      if (d2_Objs_ptr[i].type != 0 && d2_Objs_ptr[i].buf == v)
/* tl:0x465031: the flag set in place */
        d2_Objs_ptr[i].disabled = on == 0;
    }
    v->enabled = on;
  }
}
/* 0x475600, centres the windows of a view */

void d2_CentreViewWindows(int view) {
  D2VIEW *v = &d2_Views_jzo5[view];
  int i;

  for (i = 0; i < v->nwins; i++) {
    D2WIN *w = &d2_WinsTbl[v->wins[i]];
    if (d2_Objs_ptr[w->parent].win == 0)
      d2_MoveObj(d2_HalfScreenW - w->w / 2, d2_HalfScreenH - w->h / 2,
                 w->parent);
  }
}
/* 0x4756b0, places a window: flags 1 = centred in x, 2 = centred in y */

void d2_PlaceWindow(int win, unsigned char flags) {
  D2WIN *w = &d2_WinsTbl[win];
  int x, y;

  if (flags & 1)
    x = d2_HalfScreenW - w->w / 2;
  else
    x = w->x;
  if (flags & 2)
    y = d2_HalfScreenH - w->h / 2;
  else
    y = w->y;
  d2_MoveObj(x, y, w->parent);
}
/* 0x475730, the same with float coordinates, kept on the screen */

void d2_PlaceWindowScaled(win, fl) int win;
int fl;
{
  D2WIN *w = &d2_WinsTbl[win];
  float x, y;
  int h, h2;
  unsigned char flags = (unsigned char)fl;

  if (flags & 1) {
    h = w->w / 2;
    x = (float)(w->x + h) - d2_HalfScreenW / d2_ScreenScale + d2_HalfScreenW -
        h;
  } else {
    x = w->x;
  }
  if (flags & 2) {
    h2 = w->h / 2;
    y = (float)(w->y + h2) * d2_ScreenScale - h2;
  } else {
    y = w->y;
  }
  if ((float)(d2_ScreenWidth - w->w) < x)
    x = (float)(d2_ScreenWidth - w->w);
  y = min((float)(d2_ScreenHVar - w->h), y);
  d2_MoveObj((int)x, (int)y, w->parent);
}
/* 0x475850, places the view's first window (the form's main window) with the placement flags, screen-scaled */

void d2_PlaceMainWindow(int view, int fl) {
  d2_PlaceWindowScaled(d2_Views_jzo5[view].wins[0], fl);
}
/* 0x475870, places every window of a view that is not a child window, flags as in d2_PlaceWindow */

void d2_PlaceViewWindows(int view, unsigned char flags) {
  D2VIEW *v = &d2_Views_jzo5[view];
  int i;

  for (i = 0; i < v->nwins; i++) {
    if (d2_Objs_ptr[d2_WinsTbl[v->wins[i]].parent].win == 0)
      d2_PlaceWindow(v->wins[i], flags);
  }
}
/* 0x4758f0, closes a view. The active / nwins tests read d2_Views_jzo5[view] by index, the rest through v (all
   through v is shape). */

void d2_CloseView(int view) {
  D2VIEW *v;
  int i;

  if (view <= 0x30 || view >= 1) {
    v = &d2_Views_jzo5[view];
/* the TL tests it through v */
    if (v->active) {
      for (i = d2_Views_jzo5[view].nwins - 1; i >= 0; i--)
        d2_RemoveWindow(d2_Views_jzo5[view].wins[i]);
/* tl:0x46539c: each view surface and its texture surface */
      for (i = 0; i < 2; i++) {
        if ((&v->viewSurf)[i])
          d2_FreeSurface((&v->viewSurf)[i]);
        if ((&v->viewTex)[i])
          d2_FreeSurface((&v->viewTex)[i]);
      }
      memset(v, 0, sizeof(D2VIEW));
    }
  }
}
/* 0x475980, value of an input / slider / counter object; -1 if it has none */

int d2_GetObjValue(int obj) {
  D2OBJ *o = &d2_Objs_ptr[obj];
  D2INPUT *in;

  if (o->type == 0x41) {
    in = (D2INPUT *)o->data;
    if (in->flags & 0x10)
      return in->currentTextId;
    if (in->flags & 1)
      return (int)in->text;
    if (in->flags & 2)
      return in->value;
  }
  if (o->checkable)
    return o->checked;
  if (o->type == 0x45)
    return o->u.s.value;
  return -1;
}
/* 0x4759f0, size of a picture object; 0 if it has none. A picture of type 8 / 5 is a shape bank (D2BANK,
   shp.h): its offset table entry for the object's input holds the frame's offset. */

int d2_GetObjPicSize(int obj, int *w, int *h) {
  D2OBJ *o;
  D2BANK *p;
  D2SHP *f;

  if (obj != -1) {
    o = &d2_Objs_ptr[obj];
    if (o->type == 1 || o->type == 8 || o->type == 5) {
      p = d2_GetPic(o->pic);
      if (p) {
        if (o->type != 8 && o->type != 5) {
          *w = p->w;
          *h = p->h;
          return 1;
        }
/* tl:0x4654c0: the TL bank's frame table */
        f = p->frames[o->input];
        if (f) {
          *w = f->w;
          *h = f->h;
        }
        return 1;
      }
    }
  }
  return 0;
}
/* 0x475aa0, marks an object and everything on it as disabled (on = 0) or enabled */

void d2_EnableObject(int obj, int on) {
  D2OBJ *o = &d2_Objs_ptr[obj];
  D2WIN *w;
  int i;

  o->disabled = (on == 0);
  if (o->type == 0x40) {
    w = &d2_WinsTbl[o->input];
    for (i = 0; i < w->nobjs; i++)
      d2_EnableObject(w->objs[i], on);
/* the TL's D2WIN has none of the three (include/d2_types.h) */
  }
}
/* 0x475b80, k-th object of window idx (of a view if view != -1); -1 if there is none */

int d2_GetWinObj(int view, int idx, int k) {
  D2WIN *w;

  if (view != -1)
    w = &d2_WinsTbl[d2_Views_jzo5[view].wins[idx]];
  else
    w = &d2_WinsTbl[idx];
  if (k > w->nobjs)
    return -1;
  return w->objs[k];
}
/* 0x475bf0, step of a counter by its range */

int d2_InputStep(D2INPUT *in) {
  int r = 1;
  int d = in->maxval - in->minval;

  if (d >= 125000)
    return 10000;
  if (d >= 100000)
    return 5000;
  if (d >= 75000)
    return 4000;
  if (d >= 50000)
    return 3000;
  if (d >= 37500)
    return 2000;
  if (d >= 25000)
    return 1500;
  if (d >= 12500)
    return 1000;
  if (d >= 5000)
    return 500;
  if (d >= 2500)
    return 200;
  if (d >= 1000)
    return 100;
  if (d >= 250)
    return 50;
  if (d >= 100)
    r = 10;
  return r;
}
/* 0x475cb0, sets the value (and range) of an input / slider / counter object */

void d2_SetObjValue(int obj, ...) {
  D2OBJ *o;
  D2INPUT *in;
  int k, mn, mx, v;
  unsigned int fl;
  va_list ap;
  int a, b, c, d;
  char *s;

  if (obj == -1)
    return;
  if (obj > 0x300)
    return;
  o = &d2_Objs_ptr[obj];
  va_start(ap, obj);
  if (o->type == 0x41) {
    in = (D2INPUT *)o->data;
    if (in->flags & 1) {
      s = va_arg(ap, char *);
      va_end(ap);
      if (strlen(s) > 0xfe)
        return;
      strcpy(in->text, s);
      return;
    }
    if (in->flags & 2) {
      a = va_arg(ap, int);
      b = va_arg(ap, int);
      c = va_arg(ap, int);
      va_end(ap);
      in->minval = a;
      in->maxval = b;
      in->value = c;
      itoa(c, in->text, 10);
      fl = in->flags;
      if (!(fl & 0x80))
        return;
      k = d2_InputStep(in);
      in->maxval = in->maxval - (in->maxval - in->minval) % k;
      in->minval = (in->maxval - in->minval) % k + in->minval;
      in->value = (in->value / k) * k;
      if ((in->maxval - in->minval) / k > 0x19)
        in->maxval = k * 0x19;
      if (in->value == -1 && (fl & 0x40))
        return;
      v = in->minval;
      if (in->minval <= in->value)
        v = in->value;
      in->value = v;
      return;
    }
  }
  if (o->type == 0x45) {
    a = va_arg(ap, int);
    b = va_arg(ap, int);
    c = va_arg(ap, int);
    d = va_arg(ap, int);
    va_end(ap);
    o->u.s.min = a;
    o->u.s.max = b;
    o->u.s.value = c;
    fl = o->u.s.flags;
    if (fl & 0x10) {
      o->u.s.value2 = d;
      return;
    }
  } else if (o->checkable != 0 || o->interactive != 0) {
    a = va_arg(ap, int);
    va_end(ap);
    o->checked = a & 0xff;
    o->highlighted = a & 0xff;
  }
}
/* 0x475e40, enables / disables an object: clickDisabled and greyed are set when on is 0; obj -1 is ignored */

void d2_SetObjEnabled(int obj, int on) {
  if (obj != -1) {
    d2_Objs_ptr[obj].clickDisabled = (on == 0);
    d2_Objs_ptr[obj].greyed = (on == 0);
  }
}
/* 0x475e80, scales a picture object: a > 1 times, a < -1 times smaller */

void d2_ScaleObject(int obj, int a) {
  int w, h, n;

  if (obj != -1) {
    if (d2_GetObjPicSize(obj, &w, &h) == 0) {
      d2_GetObjPicSize(obj, &w, &h);
      return;
    }
    d2_Objs_ptr[obj].picScale = a;
/* tl:0x465870: dword sizes */
    if (a > 1) {
      d2_Objs_ptr[obj].w = w * a;
      d2_Objs_ptr[obj].h = h * a;
    }
    if (a < -1) {
      n = abs(a);
      d2_Objs_ptr[obj].w = w / n;
      d2_Objs_ptr[obj].h = h / n;
    }
  }
}
/* 0x475f40, sets the maximum value (the range) of the input / slider object obj belongs to */

void d2_SetObjMax(int obj, int v) { d2_Inputs_arr[d2_Objs_ptr[obj].input].maxval = v; }
/* 0x475f70, selects the current window by its number in a view */

int d2_SetForm(int view, int n) {
  if (view != 0)
    d2_CurrentView = view;
  if (n <= d2_Views_jzo5[d2_CurrentView].nwins && n >= 0) {
    d2_LastWindow = d2_Views_jzo5[d2_CurrentView].wins[n];
    d2_LastWindowPtr = &d2_WinsTbl[d2_Views_jzo5[d2_CurrentView].wins[n]];
    return 1;
  }
  err_Message("d2_SetForm(): invalid win number");
  return 0;
}

/* 0x475ff0, window i of a view, -1 if out of range */
int d2_GetViewWin(int view, int i) {
  if (i <= d2_Views_jzo5[view].nwins && i >= 0)
    return d2_Views_jzo5[view].wins[i];
  return -1;
}
/* 0x476030, selects the font; 0 if the picture is no font */

void *d2_SetFont(int font) {
  if (d2_Pics[font].type != 7)
    return 0;
  d2_FontPic = d2_GetPic(font);
  d2_CurrentFont = font;
  d2_FontHeight_val = d2_FontPic->h;
  if (font == d2_DefaultFont || font == d2_DefaultFont + 2)
    d2_SpaceWidth = 8;
  else
    d2_SpaceWidth = 4;
  d2_LetterGap = 2;
  return d2_FontPic;
}
/* 0x4760b0, sets the font of an object (and of its window / input) */

void d2_SetObjFont(int obj, int font) {
  D2OBJ *o = &d2_Objs_ptr[obj];

/* dwords in the TL */
  o->font = font;
  switch (o->type) {
  case 0x40:
    d2_WinsTbl[o->input].font = font;
    break;
  case 0x41:
    d2_Inputs_arr[o->input].font = font;
    break;
  }
}
/* not in the TL: the exe's d2_DissolveStep (0x476110, it copies to the screen with the exe's dd_StridePixelsVal)
   is not in the image and no TL code calls it */
/* 0x476220, plots a point (pen size 0, 1 or 2) on the paintbox of the current window */

void d2_Plot(int x, int y, unsigned char r, unsigned char g, unsigned char b) {
  D2WIN *w = &d2_WinsTbl[d2_LastWindow];
  int pen;

  if (w->active == 0)
    return;
  if (w->surf2 == 0) {
    err_Message("d2_Plot:Window is not a paintbox!");
    return;
  }
  pen = d2_PenSize;
  if (x < pen || x > w->w - pen || y < pen || y > w->h - pen)
    return;
  d2_LockSurface(w->surf2);
  switch (d2_PenSize) {
  case 0:
    d2_PutPixelRGB(x, y, r, g, b, w->surf2);
    break;
  case 1:
    d2_PutPixelRGB(x - 1, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x + 1, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y + 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y - 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y, r, g, b, w->surf2);
    break;
  case 2:
    d2_PutPixelRGB(x - 1, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x + 1, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x - 2, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x + 2, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y + 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y - 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y + 2, r, g, b, w->surf2);
    d2_PutPixelRGB(x, y - 2, r, g, b, w->surf2);
    d2_PutPixelRGB(x + 1, y + 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x - 1, y - 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x - 1, y + 1, r, g, b, w->surf2);
    d2_PutPixelRGB(x + 1, y - 1, r, g, b, w->surf2);
    break;
  }
  d2_UnlockSurface(w->surf2);
}
/* 0x4764f0, line on the paintbox (Bresenham) */
void d2_PlotLine(int x0, int y0, int x1, int y1, unsigned char r,
                 unsigned char g, unsigned char b) {
  int i, n, e, straight, diagonal, sx, sy, dx, dy;

  if (y0 == y1) {
    if (x1 < x0) {
      n = x0 - x1;
      for (i = 0; i < n; i++)
        d2_Plot(x1++, y0, r, g, b);
    } else {
      n = x1 - x0;
      for (i = 0; i < n; i++)
        d2_Plot(x0++, y0, r, g, b);
    }
  } else if (x0 == x1) {
    if (y1 < y0) {
      n = y0 - y1;
      for (i = 0; i < n; i++)
        d2_Plot(x1, y1++, r, g, b);
    } else {
      n = y1 - y0;
      for (i = 0; i < n; i++)
        d2_Plot(x1, y0++, r, g, b);
    }
  } else {
    if (x0 < x1) {
      sx = 1;
      dx = x1 - x0;
    } else {
      sx = -1;
      dx = x0 - x1;
    }
    if (y0 < y1) {
      sy = 1;
      dy = y1 - y0;
    } else {
      sy = -1;
      dy = y0 - y1;
    }
    d2_Plot(x0, y0, r, g, b);
    if (dx > dy) {
      diagonal = (dy - dx) * 2;
      straight = dy * 2;
      e = straight - dx;
      do {
        x0 += sx;
        if (e >= 0) {
          y0 += sy;
          e += diagonal;
        } else {
          e += straight;
        }
        d2_Plot(x0, y0, r, g, b);
      } while (x0 != x1);
    } else {
      diagonal = (dx - dy) * 2;
      straight = dx * 2;
      e = straight - dy;
      do {
        y0 += sy;
        if (e >= 0) {
          x0 += sx;
          e += diagonal;
        } else {
          e += straight;
        }
        d2_Plot(x0, y0, r, g, b);
      } while (y0 != y1);
    }
  }
}
/* 0x476710, clears the paintbox of the current window */

void d2_ClearPaintbox(void) {
  D2WIN *w = &d2_WinsTbl[d2_LastWindow];

  if (w->active == 0) {
    err_Message("d2_ClearPaintbox:Invalidate window!");
    return;
  }
  if (w->surf2 == 0) {
    err_Message("d2_ClearPaintbox:Window has no paintbox!");
    return;
  }
  d2_ClearSurface(w->surf2);
}
/* 0x476760, fills a rectangle of the paintbox of the current window */

void d2_FillPaintbox(int x, int y, int w, int h) {
  D2WIN *win = &d2_WinsTbl[d2_LastWindow];

  if (win->active == 0) {
    err_Message("d2_ClearPaintbox:Invalidate window!");
    return;
  }
  if (win->surf2 == 0) {
    err_Message("d2_ClearPaintbox:Window has no paintbox!");
    return;
  }
  d2_ClearRect(x, y, w, h, win->surf2);
}
/* 0x4767d0, starts a fade of a sprite over a rectangle; NULL if all 0x20 slots are used */

D2FADE *d2_StartFade(int x, int y, int w, int h, char *name, int dur,
                     unsigned int flags) {
  D2FADE *f;
  int i;

  for (i = 0; i < 0x20; i++) {
    if (d2_FadingsArray[i] == 0)
      break;
  }
  if (i >= 0x20)
    return 0;
  f = (D2FADE *)mem_Alloc(sizeof(D2FADE), "d2:fadeinfo");
  f->x = x;
  f->y = y;
  f->w = w;
  f->h = h;
  f->flags = flags;
  f->dur = dur;
  f->sprite = d3if_LoadSprite(name, 0); /* tl:0x46610c: without glow */
  f->start = tb_Calls;
  f->last = tb_Calls;
  d2_FadingsArray[i] = f;
  return f;
}
/* 0x476860, frees a fade */

void d2_ReleaseFade(D2FADE *f) {
  int i;

  for (i = 0; i < 0x20; i++) {
    if (d2_FadingsArray[i] == f) {
      d2_FadingsArray[i] = 0;
/* tl:0x466183: only a fade with a sprite frees it */
      if (f->sprite)
        d3if_FreeSprite(f->sprite);
      mem_Free(f);
      return;
    }
  }
}
/* 0x4768a0, one frame of a fade: draws the sprite with the alpha of the elapsed time */

/* tl:0x4661a0, the TL's: the sprite's texture drawn as a quad of the fade's rectangle with the alpha, no dirty
   rectangles */
void d2_DrawFade(D2FADE *f, D2SURF *surf) {
  float e, a;

  e = (float)(tb_Calls - f->start);
  if (tb_Calls - f->last > 3)
    e = (float)(int)(f->last + 3) - (int)f->start;
  if (f->flags & 1)
    a = e / (float)(int)f->dur;
  else if (f->flags & 2)
    a = 1.0f - e / (float)(int)f->dur;
  if (!(a > 0.0f))
    a = 0.0f;
  else if (!(a < 1.0f))
    a = 1.0f;
  if (f->sprite)
    d2_DrawTexNow(f->x, f->y, f->w, f->h, f->sprite->d3dtex, a);
  if ((f->flags & 4) && (f->flags & 8)) {
    d2_ReleaseFade(f);
    return;
  }
  if (((f->flags & 1) && a == 1.0f) || ((f->flags & 2) && a == 0.0f))
    f->flags |= 4;
  f->last = tb_Calls;
}
/* 0x476b10, draws all fades */

void d2_DrawFades(void) {
  int i;

  for (i = 0; i < 0x20; i++)
    if (d2_FadingsArray[i] != 0) {
      d2_DrawFade(d2_FadingsArray[i], d2_ScreenSurf);
    }
}
/* 0x476b40, frees all fades */

void d2_FreeFades(void) {
  int i;

  for (i = 0; i < 0x20; i++)
    if (d2_FadingsArray[i] != 0) {
      d2_ReleaseFade(d2_FadingsArray[i]);
      d2_FadingsArray[i] = 0;
    }
}
/* tl:0x466330 (the exe's 0x472a60, among the window functions), ends every live fade: frees the ones flagged remove-when-done (8), marks the others done (4) */

void d2_FinishFades(void) {
  int i;
  D2FADE *p;

  for (i = 0; i < 32; i++) {
    p = d2_FadingsArray[i];
    if (p) {
      if (p->flags & 8) {
        d2_ReleaseFade(p);
        d2_FadingsArray[i] = 0;
      } else
        p->flags |= 4;
    }
  }
}
/* tl:0x466370 (TL only), releases the screen surface's Direct3D surface (the back buffer; before a device reset,
   main_WindowProc tl:0x51fc01). The names of the pair are ours */

void d2_LostScreenSurface(void) {
  d8_RefCount = ((D8COM *)d2_ScreenSurf->surf)->lpVtbl->Release((D8COM *)d2_ScreenSurf->surf);
  d2_ScreenSurf->surf = 0;
}
/* tl:0x4663a0 (TL only), takes the device's back buffer as the screen surface's again (after a device reset,
   main_WindowProc tl:0x51fc1f) */

void d2_ResetScreenSurface(void) {
  d8_Device->lpVtbl->GetBackBuffer(d8_Device, 0, 0, &d2_ScreenSurf->surf);
}
/* 0x476b70, clears the pending input state */

void d2_ClearInput(void) {
  d2_ClickId = -1;
  di_ClearButtons();
  dii_Last = 0;
}

/* unlinked: an empty function; LINK folds it (/OPT:ICF) into d3io_NoopCallback, 0x44ee40, where the original's
   calls of it for the object type 0x11 in d2_DrawObject / d2_DrawAll (x, y, surface, data) point */
void d2_DrawNothing(int x, int y, D2SURF *surf, void *data) {}
/* unlinked, removed by /OPT:REF: the first user of "SHAPBANK" (the string after d2's "d2:fadeinfo", before
   gfx's data; its first surviving user is shp's d2_BankAppendShape): 1 when the memory holds a shape bank */

int d2_IsBank(void *p) {
  return p != 0 && memcmp(p, "SHAPBANK", 8) == 0;
}
/* unlinked, removed by /OPT:REF: the game's "..." (d2's last string, before gfx's data; the original has no
   "..." of LIBC's assert.obj in .rdata, this one stands for it): cuts a text to max characters, "..." at its end */

void d2_ShortenText(char *s, int max) {
  if (max > 3 && (int)strlen(s) > max)
    strcpy(s + max - 3, "...");
}
/* unlinked, removed by /OPT:REF: the TL's perror call. LIBCMT's perror.obj (its text dropped) loads syserr.obj, the
   error texts the image holds with no reader (after a_str's data, before fpexcept's), and osfinfo.obj; the image's
   LIBCMT code puts commit.obj (fflush's, first named by gzio) before osfinfo.obj, and floor.obj (amr) follows
   them: so the first perror reference lies between gzio and amr in the link, in the TL's d2 unit or one after it.
   Which function and its body are ours: 1 when the file opens for reading, else perror's message */
int d2_FileReadable(char *path) {
  FILE *f;

  f = fopen(path, "rb");
  if (f == 0) {
    perror(path);
    return 0;
  }
  fclose(f);
  return 1;
}
