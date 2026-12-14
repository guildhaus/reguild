/* shp.c (GildeGold_TL.exe) -- the TL's shapes, first of two objects: what is left of the exe's shp.c (src/shp.c),
   tl:0x469280..0x469560 (after surface), d2_SetColourFormat .. d2_FreeAnim in the exe's order with d2_GetFileShape
   where the exe has d2_GetFrame. The Direct3D 8 shape code that follows (d2_PlanTiles tl:0x469560 .. d2_ResetShapes
   tl:0x46be40, before ai) is a second object, src/tl/shp_d3d.c (round 34): d2_LoadBank does not know d2_GetFileShape
   (its notes). The TL keeps the exe's d2_GrabShape, d2_GetFrame, d2_ShpBlit, d2_DrawShape* and d2_DrawAnim there, in
   their TL form; the run-length grabbers, blitters, converters and the light table are not in the image. Every
   function at its tl: address, in the image's order. Names are ours, as in src/shp.c.
   Data: the exe's shp data opens each block and the Direct3D shape data follows it, so this object's is each
   block's head: .data tl:0x6280f4..0x628108 (the marker colours, the clip rectangle's right / bottom, d2_SurfPitch;
   shp_d3d's from d2_ShapeFormat tl:0x628108), zero-initialised data tl:0x71b910..0x71b924 (shp_d3d's from
   d2_QuadCount tl:0x71b924), .bss d2_Anims tl:0xfb62e0..0xfb66b8. d2_Quads (tl:0x14f6f40, read by shp_d3d only)
   is not this object's common: its tentative definition is in src/bmp.c (round 38, the image's common order). */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>
#include "d2_types.h"
#include "d8_vesa.h"
#include "err.h"
#include "mem.h"
#include "tb.h"

/* the TL's textured quads (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x1c bytes a vertex) */
typedef struct D2VERTEX {
  float x, y, z, rhw;
  DWORD color;
  float u, v;
} D2VERTEX;

/* d3.h (through shp.h) declares it with the exe's parameters */
#define d3_SetBlendState d3_SetBlendState_exe
#include "shp.h"
#undef d3_SetBlendState
#include "shp_bank.h"
#include "d3.h"
#include "d3_interface.h"

typedef struct D2SHPCOORD { /* where a part of a shape lies in a texture (12 bytes, "shape_u_coords") */
  float u, v;               /* 0x00, the part's top left corner in the texture, 0..1 */
  D2SURF *surf;             /* 0x08 */
} D2SHPCOORD;

typedef struct D2QUAD { /* a queued quad: two triangles and their texture (0xac bytes) */
  D2VERTEX v[6];
  LPDIRECT3DTEXTURE8 tex; /* 0xa8 */
} D2QUAD;

/* surface.c's (src/tl/surface.c) and d3_scene's (src/tl/d3_scene.c) */
D2SURF *d2_MakeSurface(D2SURF *desc, int flags);
int d2_FreeSurface(D2SURF *s);
int d2_LockSurface(D2SURF *s);
int d2_UnlockSurface(D2SURF *s);
int d2_UpdateSurfaceMem(D2SURF *s);
void d2_BlitPart(int sx, int sy, int w, int h, D2SURF *src, int x, int y, D2SURF *dst);
void d2_GetPixelColour(int x, int y, D2SURF *surf, unsigned char *rgb);
int d2_PutPixelRGB(int x, int y, unsigned char r, unsigned char g, unsigned char b, D2SURF *surf);
int d2_NextPow2(int v);
void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided);

D2QUAD *d2_QueueQuad(int x, int y, int w, int h, LPDIRECT3DTEXTURE8 tex, RECT *src);
D2QUAD *d2_QueueAtlasQuad(float u, float v, int w, int h, D2SURF *surf, int x, int y);

/* .data tl:0x6280f4 */
D2COLKEY d2_EndMarkerColour = {0, 0xff00}; /* tl:0x6280f4, blue (0, 0, 255) */
D2COLKEY d2_StartMarkerColour = {0xff, 0}; /* tl:0x6280f8, red (255, 0, 0) */
int d2_ClipRight = 640;                    /* tl:0x6280fc, width of the screen */
int d2_ClipBottom = 480;                   /* tl:0x628100, height of the screen */
int d2_SurfPitch = 800;                    /* tl:0x628104 */

/* zero-initialised data tl:0x71b910 */
short d2_ShpW = 0;          /* tl:0x71b910 */
short d2_ShpH = 0;          /* tl:0x71b912 */
int d2_ColourFormatSet = 0; /* tl:0x71b914 */
int d2_ClipLeft = 0;        /* tl:0x71b918, clip left */
int d2_ClipTop = 0;         /* tl:0x71b91c, clip top */
unsigned int d2_LastAnimTick = 0; /* tl:0x71b920, tick of the last animation step */

/* .bss */
extern D2ANIM d2_Anims[0x30];   /* tl:0xfb62e0, shp_d3d's common (src/tl/shp_d3d.c, round 38) */
unsigned short d2_wMaskBitHigh; /* tl:0xfb66a0 */
int d2_LightTableExt;           /* tl:0xfb66a4 */
D2COLKEY d2_TransparentCol;  /* tl:0xfb66a8, the colour key of the transparent pixels */
unsigned int d2_Mode5Color;     /* tl:0xfb66ac, colour twice, 16 bit */
D2COLKEY d2_Mode5Colour;        /* tl:0xfb66b0, the colour of mode 5 shapes */
int d2_PalDepth;                /* tl:0xfb66b4 */
extern D2QUAD d2_Quads[0x400]; /* tl:0x14f6f40, bmp's common (src/bmp.c) */

/* tl:0x469280, sets the colour format: no light table and a fixed high-bit mask in the TL */
int d2_SetColourFormat(int external, int paletteDepth) {
  d2_PalDepth = paletteDepth;
  d2_ColourFormatSet = 1;
  d2_LightTableExt = external;
  d2_wMaskBitHigh = 0xbdef;
  return 1;
}

/* the light table's free (d2_Exit tl:0x45997c): the TL has no light table, the function is empty and /OPT:ICF folded
   it into the first empty function of the link (tl:0x413700); its place here is ours */
void d2_FreeLightTable(void) {}

/* tl:0x4692b0, sets the colour of mode 5 shapes; the TL keeps it as bytes too (d2_DrawShapeMode5) */
void d2_SetMode5Colour(unsigned char r, unsigned char g, unsigned char b) {
  unsigned int c = dd_RGB(r, g, b);

  d2_Mode5Colour.b = b;
  d2_Mode5Color = c << 16 | c;
  d2_Mode5Colour.r = r;
  d2_Mode5Colour.g = g;
}

/* tl:0x4692f0, sets the clip rectangle */
void d2_SetClipRect(int x0, int y0, int x1, int y1) {
  d2_ClipLeft = x0;
  d2_ClipTop = y0;
  d2_ClipRight = x1;
  d2_ClipBottom = y1;
}

/* tl:0x469320, shape i of a shape file's bank. d2_LoadBank (src/tl/shp_d3d.c) calls it as an unknown function:
   its min / max loop reads f->n anew after each call (tl:0x469de6 `mov ax, [esi + 0x2a]`) and keeps nothing in edx
   across it, which a caller in this object would (round 22 had a dead write of bank->n here for the reload; round
   34: the object boundary gives both, the dead write is gone) */
D2FILESHP *d2_GetFileShape(D2FILEBANK *bank, int i) {
  if (bank == 0)
    return 0;
  return (D2FILESHP *)((char *)bank + bank->offs[i]);
}

/* tl:0x469340, steps all animations; the TL's bank has no frame table: an animation shows its frames in order */
/* The frame step's movsx of a->frame takes eax and b->n's extension edx (tl:0x4693dc), as the image, only with the
   timer read through a float local t for its byte test (and a->back read at both tests): ours, found by climb.py
   (round 18); every int / char / short type for t, or t with the back local kept, leaves eax / edx rotated (4
   bytes). The conversions leave no code (the test is the image's movsx / cmp). Round 4..12 had tried the compare
   forms, +=, else if, the statement orders, the 0x19 test's and the step computation's spellings. */
void d2_StepAnims(void) {
  int i, ok;
  int step;
  float t;
  D2ANIM *a;
  D2BANK *b;

  ok = 1;
  if (tb_AnimTick - d2_LastAnimTick != 0) {
    if (tb_AnimTick - d2_LastAnimTick < 1)
      step = 1;
    else
      step = tb_AnimTick - d2_LastAnimTick;
    d2_LastAnimTick = tb_AnimTick;
    for (i = 0; i < 0x30; i++) {
      a = &d2_Anims[i];
      b = a->bank;
      if (b != 0 && a->frame >= 0) {
        a->timer = a->timer + step;
        t = a->timer;
        if ((unsigned char)t > 1) {
          if (a->back == 0)
            a->frame++;
          if (a->back == 1)
            a->frame--;
          a->timer = 0;
          if (a->frame == 0x19)
            a->frame = 0x19;
          if (a->frame >= b->n && a->back == 0) {
            if (b->loop == 0) {
              a->frame = 0;
              a->shape = 0;
            }
            if (b->loop == 1) {
              a->frame = -1;
              a->shape = 0;
            }
            if (b->loop == 3) {
              a->frame = 0;
              a->shape = 0;
              d2_FreeAnim(i);
            }
            ok = 0;
          }
          if (a->frame < 0 && a->back == 1) {
            if (b->loop == 0) {
              a->frame = b->n - 2;
              a->shape = a->frame;
            }
            if (b->loop == 1) {
              a->frame = -1;
              a->shape = 0;
            }
            if (b->loop == 3) {
              a->frame = 0;
              a->shape = 0;
              d2_FreeAnim(i);
            }
            ok = 0;
          } else if (ok) {
            a->shape = a->frame;
          }
          if (a->shape > a->bank->n)
            a->shape = a->bank->n - 1;
        }
      }
    }
  }
}

/* tl:0x4694b0, starts an animation of a bank at (x, y): the first free of the 0x30 slots; its number or -1 */
int d2_StartAnim(short x, short y, D2BANK *data, unsigned char z) {
  int i;

  for (i = 0; i < 0x30; i++)
    if (d2_Anims[i].bank == 0)
      break;
  if (i >= 0x30)
    return -1;
  d2_Anims[i].bank = data;
  d2_Anims[i].x = x;
  d2_Anims[i].frame = 0;
  d2_Anims[i].timer = 0;
  d2_Anims[i].y = y;
  d2_Anims[i].shape = 0;
  if (z & 1)
    d2_Anims[i].shadow = 1;
  return i;
}

/* tl:0x469530, frees animation n */
void d2_FreeAnim(int n) { memset(&d2_Anims[n], 0, sizeof(D2ANIM)); }

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 37's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after d2_FreeAnim, the unit's last
   function) are ours, the minimum that has the fitted key (80, 6):
   9 stores through p, 6 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_shp_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
}
