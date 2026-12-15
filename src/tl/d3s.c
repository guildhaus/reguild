/* d3s.c (GildeGold_TL.exe) -- the TL's d3s (tl:0x44bcf0..0x44e5c0, between d3_quad and d3_sky): src/d3s.c with the
   shadows rendered by Direct3D 8. Of the exe's span and triangle rasterizer only the shadow map's part is in the image,
   before this unit's start (tl:0x44b450..0x44bcf0, seven functions after d3_GetBoxVerts; d3s_ShadowTriangle's TL form
   tl:0x44b840 is called by d3sm_ShadowCB tl:0x44fa90; not written yet): the TL renders an
   object's D3DX mesh, flattened onto the ground plane by D3DXMatrixShadow, into a cached shadow texture through an
   ID3DXRenderToSurface per texture size (d3s_ShadowSurf), and each shadow slot (D3MESHSUB) keeps its own vertex and
   index buffer for the quad or terrain patch the texture lies on. The lights come from d3_light's shadow light
   list (d3l_ShadowLights), the objects from its visible and culled lists. The texture cache, the shadow slots'
   bookkeeping and the projection of the bounds are the exe's. Names are ours. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include "d8_vesa.h"
/* d3.h declares it with the exe's parameters */
#define d3_SetBlendState d3_SetBlendState_exe
#include "d3.h"
#undef d3_SetBlendState
#include "d3_fl.h"
#include "d3_sm.h"
#include "d3s.h"
#include "d3_engine.h"
#include "d3_vec.h"
#include "mem.h"
#include "ts_texture.h"

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided);             /* tl:0x4307d0, d3_scene */
HRESULT d3d_BuildMipmaps(LPDIRECT3DTEXTURE8 tex);          /* tl:0x4304d0, d3_d3d */
ID3DXMesh *d3anim_GetMesh(D3SURF *s, float *radius);       /* tl:0x42fe50, d3_anim */
extern D3OBJECT *d3l_ShadowLights;                         /* tl:0x661a00, d3_light */
extern D3OBJECT *d3l_Visible;                              /* tl:0x661a0c, d3_light */
extern D3OBJECT *d3l_FirstCull;                               /* tl:0xfe7140, d3_light */
extern D3DMATRIX d3d_Projection;                           /* tl:0xff7b00, d3_d3d */
extern int d3_DrawnVerts_ari3;                             /* tl:0xff7aac, d3_engine */
extern char d3d_ZEnabled;                                  /* tl:0x661319, d3_d3d */
extern unsigned int d3_SortCount_cnt;                      /* tl:0xfe7908, d3_engine */

/* a vertex of a shadow quad or patch (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1) */
typedef struct D3SVERTEX {
  float x, y, z;
  DWORD color;
  float u, v;
} D3SVERTEX;
#define D3S_FVF (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1)

unsigned int d3s_CacheCount = 0; /* tl:0x661cc8 */
unsigned int d3s_CacheAge = 0;   /* tl:0x661ccc */
int d3s_ShadowMapSize = 0;       /* tl:0x661cd0, d3_InitShadows' last argument; nothing in the image reads it */
D3SCENT *d3s_Cache = 0;          /* tl:0x661cd4 */
D3DFORMAT d3s_Format = 0;        /* tl:0x661cd8, the shadow textures' format (d3_InitShadows) */
char d3s_HasAlpha = 0;           /* tl:0x661cdc, the format has alpha: the shadows are blended by it, else
                                    multiplied (d3s_DrawShadows) */
char d3s_RenderTarget = 0;       /* tl:0x661cdd, the format can be a render target (d3s_CacheBind's usage) */
const float d3s_Dist[2] = {60.0f, 200.0f}; /* tl:0x615ca0, the diagonals above which the texture size doubles */

char d3s_LodTexSize;               /* tl:0xfe5a38, 1: the shadow texture size follows the mesh size */
unsigned int d3s_MaxTextureSz;     /* tl:0xfe5a3c */
char d3s_Enabled;                  /* tl:0xfe5a40 */
unsigned char d3s_ShadowMips;      /* tl:0xfe5a41, mip flag of the cached shadow textures */
ID3DXRenderToSurface *d3s_ShadowSurf[3]; /* tl:0xfe5a50, one per texture size (d3s_TextureSizeVar times 1, 2, 4) */
unsigned int d3s_TextureSizeVar;   /* tl:0xfe5a5c */
int d3s_ShadowRadVar;               /* tl:0xfe5a60, the radius of the marked circle around each shadow pixel */
D3SMENTRY *d3s_SpanRow_asu2;       /* tl:0xfe5a64, the span buffer (the whole map: the spans get the row) */

/* the exe's rasterizer state (src/tl/d3_engine.c) */
extern int d3e_EdgeXArray[4], d3s_EdgeYTbl[4], d3s_CEdge[3];
extern int d3e_SlopeL_val, d3e_SlopeR, d3engine_SlopeC_val, d3s_nXL, d3s_XRVal, d3s_CL_ps7, d3s_Area_kz7;
extern int d3s_SpanLength;
extern unsigned char *d3s_Dst;

/* the TL's shadow map rasterizer, tl:0x44b450..0x44bcf0: what is left of the exe's span and triangle rasterizer
   (the shadow textures are Direct3D's now), d3sm_ShadowCB's (tl:0x44fa90) only. The image computes the slopes
   without the exe's inline assembly: the short edges' (x[b] - x[a] * q) >> 14 as it stands (the exe's
   d3s_MulShr14 of the difference, the TL's precedence), the long edges' in 64 bits (_allmul / _alldiv). The
   spans keep the brightest value per pixel and mark a diamond of radius cells around the span's first pixel in
   the whole map (the row passed down, no widening of the rows above and below). Names are the exe's; the three
   span functions' are ours. */

/* float to int with fistp (current rounding mode), the exe's (tl:0x44ba62: fld, mov edx, fistp [edx]) */
__inline void d3s_FtoI(int *dst, float f) {
  /* clang-format off */
    __asm fld f
    __asm mov edx, dst
    __asm fistp dword ptr [edx]
  /* clang-format on */
}

/* tl:0x44b450, x slope (d3e_SlopeR) and the x at the first pixel row of the edge from vertex a to vertex b */
void d3s_RightEdge(int a, int b) {
  int dy = d3s_EdgeYTbl[b] - d3s_EdgeYTbl[a];

  if (dy < 0x10000)
    d3e_SlopeR = d3e_EdgeXArray[b] - d3e_EdgeXArray[a] * (0x40000000 / dy) >> 14;
  else
    d3e_SlopeR = (int)(((__int64)d3e_EdgeXArray[b] - d3e_EdgeXArray[a]) * 0x10000 / dy);
  d3s_XRVal = d3e_EdgeXArray[a] + ((((d3s_EdgeYTbl[a] + 0xffff) & ~0xffff) - d3s_EdgeYTbl[a]) * d3e_SlopeR >> 16);
}

typedef void (*D3SSPANFN)(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y,
                          int w, int radius);
void d3s_SpanFillMark(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                      int radius);
void d3s_SpanFill(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                  int radius);
void d3s_SpanMark(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                  int radius);

/* tl:0x44b4f0, steps down the rows of a triangle along the edges d3s_nXL / d3s_XRVal and hands each span to the
   span function of the flags (2: the value, 5: the marks, 0xb for the border when 1 is clear) */
void d3s_DrawSpans(int rows, int w, unsigned char flags, char top, int y0) {
  int x0, row, fill;
  char marked;
  D3SSPANFN span;

  fill = 0;
  marked = (flags & 5) != 0;
  if (marked && !(flags & 1))
    fill = 0xb;
  if (marked) {
    if (flags & 2)
      span = d3s_SpanFillMark;
    else
      span = d3s_SpanMark;
  } else
    span = d3s_SpanFill;
  for (row = 0; row < rows; row++) {
    x0 = d3s_nXL + 0xffff >> 16;
    if ((d3s_SpanLength = (d3s_XRVal + 0xffff >> 16) - x0) > 0)
      span(d3s_CL_ps7 + (((x0 << 16) - d3s_nXL) * d3s_Area_kz7 >> 16), d3s_Area_kz7, fill, d3s_SpanLength,
           d3s_Dst + x0, d3s_SpanRow_asu2, x0, row + y0, w, d3s_ShadowRadVar);
    d3s_nXL += d3e_SlopeL_val;
    d3s_XRVal += d3e_SlopeR;
    d3s_CL_ps7 += d3engine_SlopeC_val;
    d3s_Dst += w;
  }
}

/* tl:0x44b620, the span's value (u's integer part, not stepped) where it is the brightest, and for each such
   pixel the diamond of radius cells around (x, y) marked fill */
void d3s_SpanFillMark(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                      int radius) {
  int i, yy, xx, d;
  unsigned char v;

  for (i = 0; i < n; i++, dst++) {
    v = u >> 16;
    if (v >= *dst) {
      *dst = v;
      for (yy = max(0, y - radius); yy <= min(w - 1, y + radius); yy++) {
        d = radius - abs(y - yy);
        for (xx = max(0, x - d); xx <= min(w - 1, x + d); xx++)
          row[yy * w + xx].type = fill;
      }
    }
  }
}

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d3s_SpanFillMark and d3s_SpanFill) are ours, the
   minimum that has the fitted key (16, 2): 2 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3s_1(int *p, int a) {
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
}
/* tl:0x44b720, the span's value where it is the brightest (the value in a byte local of the loop: dst in eax, the
   value in ecx as in the image) */
void d3s_SpanFill(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                  int radius) {
  int i;
  unsigned char c;

  for (i = 0; i < n; i++, dst++) {
    c = (unsigned char)(u >> 16);
    if (c >= *dst)
      *dst = c;
  }
}

/* tl:0x44b740, the marks of d3s_SpanFillMark without the value */
void d3s_SpanMark(int u, int step, int fill, int n, unsigned char *dst, D3SMENTRY *row, int x, int y, int w,
                  int radius) {
  int i, yy, xx, d;

  for (i = 0; i < n; i++, dst++) {
    if ((unsigned char)(u >> 16) >= *dst) {
      for (yy = max(0, y - radius); yy <= min(w - 1, y + radius); yy++) {
        d = radius - abs(y - yy);
        for (xx = max(0, x - d); xx <= min(w - 1, x + d); xx++)
          row[yy * w + xx].type = fill;
      }
    }
  }
}

void d3s_LeftEdgeColor(int a, int b);

/* tl:0x44b840, a shadow triangle (the exe's, tl:0x45a2e0): edges from the three points p (x, y pairs), colours c;
   the span buffer is the whole map (the spans get the row). Three spellings here are OURS-FIT (round 72, the image
   proves the code, not the text), each against the exe's (src/d3s.c, byte there):
   - the corner's e = d3_TriEdge[t][0] written in the test and again in each inner else arm, in front of the arm's
     t uses in the third one: the image keeps t in eax over the first two arms and reloads it in the third
     (tl:0x44b9de mov ecx,[t]), i.e. the first split of t is cut in the third arm (by b's esi) and not at the
     test (by e's ebx). With e defined up front the cut falls at the test, t is reloaded in all arms and the two
     `d = t` stores merge in front of the second test.
   - `y += n;` once in front of the left test (the image's add ebp,edi at tl:0x44bb41; the exe's two copies in
     the arms are hoisted to the same instruction): the arm blocks lose y and n, the second count ranks below e
     and b and shares e's ebx (tl:0x44bb4e), as the exe's count shares e's esi.
   - the left n as `- y` (the exe writes the top row out again): the rounded top row then ranks below minY and is
     computed in minY's ebp (tl:0x44bab2). */
void d3s_ShadowTriangle(float *p, unsigned char *c, unsigned char *dst, int pitch, unsigned char flags,
                        D3SMENTRY *base, int radius) {
  int i, t, b, d, e, y, n, l;
  int minY;
  int left;
  float area;

  minY = pitch << 16;
  t = -1;
  if (p[0] * p[5] + ((p[2] * p[1] + (p[3] * p[4] - p[2] * p[5])) - p[0] * p[3]) - p[4] * p[1] > 0.0) {
    for (i = 0; i < 3; i++) {
      d3e_EdgeXArray[i] = (int)(p[4 - i * 2] * 65536.0f);
      d3s_EdgeYTbl[i] = (int)(p[5 - i * 2] * 65536.0f);
      d3s_CEdge[i] = c[2 - i] << 16;
      if (d3s_EdgeYTbl[i] <= minY) {
        minY = d3s_EdgeYTbl[i];
        t = i;
      }
    }
  } else {
    for (i = 0; i < 3; i++) {
      d3e_EdgeXArray[i] = (int)(p[i * 2] * 65536.0f);
      d3s_EdgeYTbl[i] = (int)(p[i * 2 + 1] * 65536.0f);
      d3s_CEdge[i] = c[i] << 16;
      if (d3s_EdgeYTbl[i] <= minY) {
        minY = d3s_EdgeYTbl[i];
        t = i;
      }
    }
  }
  if (t != -1) {
    if (base == 0)
      flags &= 2;
    if (dst == 0)
      flags &= 5;
    if (flags != 0) {
      if (d3s_EdgeYTbl[d3_TriEdge[t][0]] == minY) {
        l = t;
        b = d3_TriEdge[t][1];
        d = d3_TriEdge[t][0];
        e = d3_TriEdge[d][0];
      } else {
        l = d3_TriEdge[t][1];
        if (d3s_EdgeYTbl[l] == minY) {
          d = t;
          b = d3_TriEdge[l][1];
          e = d3_TriEdge[t][0];
        } else {
          e = d3_TriEdge[t][0];
          b = l;
          d = t;
          l = t;
        }
      }
      area = (p[0] - p[2]) * (p[5] - p[3]) - (p[4] - p[2]) * (p[1] - p[3]);
      if (area == 0.0f)
        d3s_Area_kz7 = 0;
      else
        d3s_FtoI(&d3s_Area_kz7, 65536.0f / area *
                                    ((float)(c[0] - c[1]) * (p[5] - p[3]) - (float)(c[2] - c[1]) * (p[1] - p[3])));
      if (d3s_EdgeYTbl[b] - d3s_EdgeYTbl[l] > 0) {
        d3s_LeftEdgeColor(l, b);
        if (d3s_EdgeYTbl[e] - d3s_EdgeYTbl[d] > 0) {
          d3s_RightEdge(d, e);
          y = minY + 0xffff >> 16;
          d3s_Dst = dst + y * pitch;
          d3s_SpanRow_asu2 = base;
          d3s_ShadowRadVar = radius;
          left = d3s_EdgeYTbl[b] < d3s_EdgeYTbl[e];
          if (left)
            n = (d3s_EdgeYTbl[b] + 0xffff >> 16) - y;
          else
            n = (d3s_EdgeYTbl[e] + 0xffff >> 16) - y;
          d3s_DrawSpans(n, pitch, flags, 1, minY + 0xffff >> 16);
          if (d3s_EdgeYTbl[b] != d3s_EdgeYTbl[e]) {
            y += n;
            if (left) {
              d3s_LeftEdgeColor(b, e);
              i = (d3s_EdgeYTbl[e] + 0xffff >> 16) - (d3s_EdgeYTbl[b] + 0xffff >> 16);
            } else {
              d3s_RightEdge(e, b);
              i = (d3s_EdgeYTbl[b] + 0xffff >> 16) - (d3s_EdgeYTbl[e] + 0xffff >> 16);
            }
            d3s_DrawSpans(i, pitch, flags, 0, y);
          }
        }
      }
    }
  }
}

/* tl:0x44bbc0, as d3s_RightEdge for the left edge with a second interpolated value (d3s_CEdge, slope
   d3engine_SlopeC_val, start d3s_CL_ps7) */
void d3s_LeftEdgeColor(int a, int b) {
  int dy = d3s_EdgeYTbl[b] - d3s_EdgeYTbl[a];
  int q, d;

  if (dy < 0x10000) {
    q = 0x40000000 / dy;
    d3e_SlopeL_val = d3e_EdgeXArray[b] - d3e_EdgeXArray[a] * q >> 14;
    d3engine_SlopeC_val = d3s_CEdge[b] - d3s_CEdge[a] * q >> 14;
  } else {
    d3e_SlopeL_val = (int)(((__int64)d3e_EdgeXArray[b] - d3e_EdgeXArray[a]) * 0x10000 / dy);
    d3engine_SlopeC_val = (int)(((__int64)d3s_CEdge[b] - d3s_CEdge[a]) * 0x10000 / dy);
  }
  d = ((d3s_EdgeYTbl[a] + 0xffff) & 0xffff0000) - d3s_EdgeYTbl[a];
  d3s_nXL = d3e_EdgeXArray[a] + (d * d3e_SlopeL_val >> 16);
  d3s_CL_ps7 = d3s_CEdge[a] + (d * d3engine_SlopeC_val >> 16);
}

/* tl:0x44bcf0, allocates n shadow texture cache entries */

void d3s_CacheInit(int n, int age) {
  d3s_CacheCount = n;
  d3s_CacheAge = age;
  d3s_Cache = mem_Alloc(n * 0x14, "d3s:Cache");
}
/* tl:0x44bd20, frees the shadow texture cache */

void d3s_CacheFree(void) {
  d3s_CacheAge = 0;
  d3s_CacheCount = 0;
  mem_Free(d3s_Cache);
  d3s_Cache = 0;
}
/* tl:0x44bd50, gives the cache entry c to slot, (re)creating its texture (in d3s_Format, a render target where the
   format allows it) if size or flag differ */

struct TSTEXTURE *d3s_CacheBind(D3SCENT *c, D3MESHSUB *slot, signed char flag,
                                int size, unsigned int time) {
  TSFLAGS f;

  c->time = time;
  slot->cache = c;
  if (c->size > 0 && c->owner)
    *c->owner = 0;
  c->owner = (void **)slot;
  if (c->size != size || c->flag != flag) {
    if (c->tex)
      tex_Release(c->tex);
    c->size = size;
    c->flag = flag;
    memset(&f, 0, sizeof(f));
    f.b[0] = 0x7f;
    f.b[2] |= 2;
    c->tex = tex_Create("*shadow", size, d3s_Format, d3s_RenderTarget ? D3DUSAGE_RENDERTARGET : 0, f, 0, 0,
                        flag);
  }
  return c->tex;
}
/* tl:0x44bdf0, a texture of size for slot: a free entry, the oldest of the same kind, or any other of the flag */

struct TSTEXTURE *d3s_CacheTexture(D3MESHSUB *slot, signed char flag, int size,
                                   unsigned int time, D3SCENT **unused) {
  D3SCENT *c, *best;
  unsigned int i, oldest;

  best = 0;
  oldest = time;
  for (i = 0, c = d3s_Cache; i < d3s_CacheCount; i++, c++) {
    if (c->size == size && c->flag == flag && c->time < oldest) {
      oldest = c->time;
      best = c;
    }
    if (c->size == 0)
      return d3s_CacheBind(c, slot, flag, size, time);
  }
  if (best && time - oldest > d3s_CacheAge)
    return d3s_CacheBind(best, slot, flag, size, time);
  best = 0;
  oldest = time;
  for (i = 0, c = d3s_Cache; i < d3s_CacheCount; i++, c++) {
    if (c->size > 0 && c->flag == flag && c->time < oldest) {
      oldest = c->time;
      best = c;
    }
  }
  if (best && time - oldest > 1)
    return d3s_CacheBind(best, slot, flag, size, time);
  return 0;
}

void d3s_CreateTargets(void);

/* the first of the formats the adapter offers for a render target texture in the display's format */
#define D3S_TRYFORMAT(fmt)                                                                                   \
  if (!d3s_Format && d8_D3D->lpVtbl->CheckDeviceFormat(d8_D3D, d8_D3DCaps.AdapterOrdinal, d8_DevType,      \
                                                        d8_DisplayMode[0].Format, D3DUSAGE_RENDERTARGET,       \
                                                        D3DRTYPE_TEXTURE, fmt) >= 0)                        \
    d3s_Format = fmt;

/* tl:0x44bf10, sets up the shadow system: the texture sizes, the cache, the texture format (with alpha when alpha
   asks for it and the adapter has one, else one without, else the display's) and the render-to-surface objects
   (d3s_CreateTargets) */

void d3_InitShadows(unsigned int size, unsigned int maxsize, int ncache, int age, char mips, char alpha,
                    int mapsize) {
  if (maxsize >= d8_D3DCaps.MaxTextureWidth)
    maxsize = d8_D3DCaps.MaxTextureWidth;
  d3s_MaxTextureSz = maxsize;
  d3s_TextureSizeVar = size;
  if (size >= maxsize)
    d3s_TextureSizeVar = maxsize;
  d3s_ShadowMapSize = mapsize;
  d3s_Enabled = 1;
  d3s_ShadowMips = mips;
  d3s_LodTexSize = 1;
  d3s_CacheInit(ncache, age);
  d3s_Format = 0;
  if (alpha) {
    D3S_TRYFORMAT(D3DFMT_A8)
    D3S_TRYFORMAT(D3DFMT_A1R5G5B5)
    D3S_TRYFORMAT(D3DFMT_A4R4G4B4)
    D3S_TRYFORMAT(D3DFMT_A8R3G3B2)
    D3S_TRYFORMAT(D3DFMT_A8R8G8B8)
    D3S_TRYFORMAT(D3DFMT_A2B10G10R10)
  }
  d3s_HasAlpha = d3s_Format != 0;
  if (!d3s_Format) {
    D3S_TRYFORMAT(D3DFMT_R3G3B2)
    D3S_TRYFORMAT(D3DFMT_R5G6B5)
    D3S_TRYFORMAT(D3DFMT_X1R5G5B5)
    D3S_TRYFORMAT(D3DFMT_X4R4G4B4)
    D3S_TRYFORMAT(D3DFMT_R8G8B8)
    D3S_TRYFORMAT(D3DFMT_X8R8G8B8)
    if (!d3s_Format)
      d3s_Format = d8_DisplayMode[0].Format;
  }
  d3s_RenderTarget = d8_D3D->lpVtbl->CheckDeviceFormat(d8_D3D, d8_D3DCaps.AdapterOrdinal, d8_DevType,
                                                       d8_DisplayMode[0].Format, D3DUSAGE_RENDERTARGET,
                                                       D3DRTYPE_TEXTURE, d3s_Format) >= 0;
  d3s_CreateTargets();
}
/* tl:0x44c2d0, frees the texture of slot and clears the cache entry that owned it, and its buffers */

void d3s_FreeSlot(D3MESHSUB *slot) {
  D3SCENT *c;

  if (slot->tex) {
    if (c = slot->cache) {
      c->owner = 0;
      c->tex = 0;
      c->size = 0;
    }
    tex_Release(slot->tex);
    slot->tex = 0;
    slot->cache = 0;
  }
  if (slot->vb) {
    d8_RefCount = slot->vb->lpVtbl->Release(slot->vb);
    slot->vb = 0;
  }
  if (slot->ib) {
    d8_RefCount = slot->ib->lpVtbl->Release(slot->ib);
    slot->ib = 0;
  }
  slot->maxTris = 0;
  slot->maxVerts = 0;
}
/* tl:0x44c340, frees the four shadow slots of obj and forgets their lights and directions */

void d3s_FreeShadows(D3OBJECT *obj) {
  int i;

  if ((obj->objectFlags & D3OF_SHADOWCASTER) && obj->material) {
    for (i = 0; i < 4; i++) {
      if (obj->material->sub[i].tex) {
        d3s_FreeSlot(&obj->material->sub[i]);
        obj->material->sub[i].light = 0;
        obj->material->sub[i].dir.x = 0;
        obj->material->sub[i].dir.y = 0;
        obj->material->sub[i].dir.z = 0;
      }
    }
  }
}
/* tl:0x44c3d0, releases the render-to-surface objects (before a device reset, tl:0x4341db) */

void d3s_ReleaseTargets(void) {
  unsigned int size, i;

  i = 0;
  for (size = d3s_TextureSizeVar; size <= d3s_MaxTextureSz; size *= 2, i++) {
    if (i > 2)
      return;
    if (d3s_ShadowSurf[i]) {
      d8_RefCount = d3s_ShadowSurf[i]->lpVtbl->Release(d3s_ShadowSurf[i]);
      d3s_ShadowSurf[i] = 0;
    }
  }
}
/* tl:0x44c420, frees the shadows of every object of the current scene (before a device reset, tl:0x434185) */

void d3s_FreeAll(void) {
  d3_ForEachObject2(d3_DefaultScene, 0, 0xc0, (void (*)(D3OBJECT *))d3s_FreeShadows);
}
/* tl:0x44c440, creates a render-to-surface object for each texture size from d3s_TextureSizeVar up to
   d3s_MaxTextureSz (at most three), the others none */

void d3s_CreateTargets(void) {
  unsigned int size, i;

  if (d3s_TextureSizeVar > 0 && d3s_MaxTextureSz > 0) {
    i = 0;
    for (size = d3s_TextureSizeVar; size <= d3s_MaxTextureSz; size *= 2, i++) {
      if (i > 2)
        return;
      D3DXCreateRenderToSurface(d8_Device, size, size, d3s_Format, FALSE, D3DFMT_UNKNOWN, &d3s_ShadowSurf[i]);
    }
  } else
    i = 0;
  for (; i <= 2; i++)
    d3s_ShadowSurf[i] = 0;
}
/* tl:0x44c4b0, shuts the shadow system down */

void d3_ExitShadows(void) {
  int i;

  for (i = 0; i <= 2; i++) {
    if (d3s_ShadowSurf[i]) {
      d8_RefCount = d3s_ShadowSurf[i]->lpVtbl->Release(d3s_ShadowSurf[i]);
      d3s_ShadowSurf[i] = 0;
    }
  }
  d3s_MaxTextureSz = 0;
  d3s_TextureSizeVar = 0;
  d3s_CacheFree();
  if (d3sm_Shadow) {
    d3sm_Destroy(d3sm_Shadow);
    d3sm_Shadow = 0;
  }
}
/* tl:0x44c510, d3_ForEachObject callback: frees the shadows of obj cast by light */

char d3s_FreeLightCB(D3OBJECT *obj, D3OBJECT *light) {
  int i;

  if ((obj->objectFlags & D3OF_SHADOWCASTER) && obj->material) {
    for (i = 0; i < 4; i++) {
      if (obj->material->sub[i].tex && obj->material->sub[i].light == light) {
        d3s_FreeSlot(&obj->material->sub[i]);
        obj->material->sub[i].light = 0;
        obj->material->sub[i].dir.x = 0;
        obj->material->sub[i].dir.y = 0;
        obj->material->sub[i].dir.z = 0;
      }
    }
  }
  return 1;
}
/* tl:0x44c5b0, drops the light direction of every shadow slot of obj, so its shadows are made again */

void d3s_ResetShadows(D3OBJECT *obj) {
  int i;

  if ((obj->objectFlags & D3OF_SHADOWCASTER) && obj->material) {
    for (i = 0; i < 4; i++) {
      if (obj->material->sub[i].tex) {
        obj->material->sub[i].dir.x = 0;
        obj->material->sub[i].dir.y = 0;
        obj->material->sub[i].dir.z = 0;
      }
    }
  }
}

void d3s_UpdateObjectAt(D3OBJECT *obj);

/* tl:0x44c610, makes the shadows of the visible and the culled meshes (d3_Render's, before the scene): no
   blending, no z buffer, no texture; the projection back to the camera's afterwards */

void d3s_UpdateShadows(void) {
  D3OBJECT *obj;

  d3_SetBlendState(0xff, 0, 0, 0, 1);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, D3DZB_FALSE);
  d8_Device->lpVtbl->SetTexture(d8_Device, 0, 0);
  if (d3s_Enabled) {
    for (obj = d3l_Visible; obj; obj = obj->nextLight)
      d3s_UpdateObjectAt(obj);
    for (obj = d3l_FirstCull; obj; obj = obj->nextLight)
      d3s_UpdateObjectAt(obj);
  }
  d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_PROJECTION, &d3d_Projection);
}

float d3s_GetGround(D3OBJECT *obj, D3SURF *info, D3OBJECT *light);
char d3s_Update(D3OBJECT *obj, D3OBJECT *light, D3FLMAP *t, float y);

void d3_DirToWorld(D3OBJECT *obj, const D3VECTOR *in, D3VECTOR *out); /* tl:0x44a9f0, d3_pose.h */
/* tl:0x44c6b0, makes the shadows of obj: projects its box along each shadow light onto the ground, and updates
   the shadow of every light whose projected box is on screen */

void d3s_UpdateObjectAt(D3OBJECT *obj) {
  D3OBJECT *light;
  D3SURF *info;
  D3VERTEX *verts, *box;
  D3VECTOR4
  d; /* the light's ray through a corner, then the point relative to the camera */
  D3VECTOR4 lpos, ldir;
  D3VECTOR4 p; /* the corner projected onto the ground */
  float y, f;
  int k;

  obj->D3OF_SHADOWVISIBLE_B &= ~D3OF_SHADOWVISIBLE;
  if (!(obj->objectFlags & D3OF_SHADOWCASTER) || !obj->material)
    return;
  if (!(obj->stateFlags & D3OF_WORLDCURRENT))
    d3_UpdateWorldMatrix(obj, obj->state & D3OF_NOCAMERA ? 0 : d3_pCamera, 0);
  for (light = d3l_ShadowLights; light; light = light->nextLight) {
    info = obj->info;
    if (!info)
      return;
    d3_PointToWorld(light, &light->pos, &lpos.v);
    d3_DirToWorld(light, &d3_ZAxis.v, &ldir.v);
    y = d3s_GetGround(obj, info, light);
    verts = info->mesh->GetBox(obj, info, &obj->material->worldMatrix);
    for (k = 8, box = verts; k; k--, box++) {
      if (light->objectFlags & D3OF_KEEPDIR) {
        f = -((box->y - y) / ldir.y);
        p.x = ldir.x * f + box->x;
        p.y = ldir.y * f + box->y;
        p.z = ldir.z * f + box->z;
      } else {
        d.x = lpos.x - box->x;
        d.y = lpos.y - box->y;
        d.z = lpos.z - box->z;
        f = -((lpos.y - y) / d.y);
        p.x = d.x * f + lpos.x;
        p.y = d.y * f + lpos.y;
        p.z = d.z * f + lpos.z;
      }
      d.x = p.x - d3_pCamera->pos.x;
      d.y = p.y - d3_pCamera->pos.y;
      d.z = p.z - d3_pCamera->pos.z;
      box->x = d.x * d3_pCamera->matrix._11 + d.y * d3_pCamera->matrix._21 +
               d.z * d3_pCamera->matrix._31 + d3_pCamera->matrix._41;
      box->y = d.x * d3_pCamera->matrix._12 + d.y * d3_pCamera->matrix._22 +
               d.z * d3_pCamera->matrix._32 + d3_pCamera->matrix._42;
      box->z = d.x * d3_pCamera->matrix._13 + d.y * d3_pCamera->matrix._23 +
               d.z * d3_pCamera->matrix._33 + d3_pCamera->matrix._43;
    }
    if (!(d3_ClipBox(verts, 0, 0) & 0x40)) {
      obj->D3OF_SHADOWVISIBLE_B |= D3OF_SHADOWVISIBLE;
      d3s_Update(obj, light, d3_Terrain, y);
    }
  }
}
/* tl:0x44c900, height of the ground below obj (a shadow of a parent, or the bottom of its box) */

float d3s_GetGround(D3OBJECT *obj, D3SURF *info, D3OBJECT *light) {
  float y;
  D3VECTOR4 pos;
  D3OBJECT *p;
  D3VERTEX *box;
  int i;
  char found;

  y = 0.0f;
  found = 0;
  d3_PointToWorld(obj, &obj->pos, &pos.v);
  if (obj->parent) {
    p = obj->parent;
    while (p) {
      if ((p->objectFlags & D3OF_SHADOWCASTER) && p->material) {
        for (i = 0; i < 4 && !found; i++) {
          if (p->material->sub[i].tex &&
              p->material->sub[i].dir.x * p->material->sub[i].dir.x +
                      p->material->sub[i].dir.y * p->material->sub[i].dir.y +
                      p->material->sub[i].dir.z * p->material->sub[i].dir.z >
                  0.0f) {
            y = p->material->sub[i].y;
            found = 1;
          }
        }
      }
      p = p->parent;
    }
  }
  if (!found && obj->material) {
    if (obj->objectFlags & 0x10) /* tl:0x44c9c6: the exe's fake-shadow test on bit 0x10, the bit d3_ClipObject
                                    reads as mirrored (include/d3.h); its name here is open */
      return pos.y - info->mesh->radius + obj->material->groundOffset;
    box = info->mesh->GetBox(obj, info, &obj->material->worldMatrix);
    y = 1e10f;
    for (i = 8; i; i--, box++)
      y = min(y, box->y);
    y += obj->material->groundOffset;
  }
  return y;
}

void d3s_Project(D3OBJECT *obj, D3SURF *info, D3SURF *mesh, D3FLMAP *t, D3VECTOR *ldir, D3VECTOR *lpos,
                 D3OBJECT *light, D3MESHSUB *slot, float y);
char d3s_AddShadow(D3MESHSUB *slot, D3FLMAP *grid);

/* tl:0x44ca50, updates the shadow of obj cast by light on the ground at height y */

char d3s_Update(D3OBJECT *obj, D3OBJECT *light, D3FLMAP *t, float y) {
  D3MESHSUB *slot = 0;
  D3SURF *info, *mesh;
  D3VECTOR4 ldir, lpos, opos;
  TSFLAGS f;
  unsigned int size, n;
  int i, j, k;
  float eps, dist;
  char redo;
  unsigned char mh;

  if (!d3s_TextureSizeVar || obj->type >= 5 || !(obj->objectFlags & D3OF_SHADOWCASTER) ||
      !obj->material || !(light->objectFlags & D3OF_SHADOWCASTER) || light->lightParams.y == 0.0)
    return 0;
  for (k = 0; k < 4; k++) {
    if (obj->material->sub[k].tex && obj->material->sub[k].light == light) {
      slot = &obj->material->sub[k];
      break;
    }
  }
  if (k == 4) {
    for (k = 0; k < 4; k++)
      if (!obj->material->sub[k].tex)
        goto found;
    return 0;
  found:
    slot = &obj->material->sub[k];
    slot->light = light;
    slot->map = 0;
    slot->size = 0;
    slot->maxh = 0;
    slot->bz0 = -1;
    slot->simple = obj->objectFlags >> D3OF_SIMPLESHADOW_SH & 1;
    slot->dir.x = 0;
    slot->dir.y = 0;
    slot->dir.z = 0;
    if (slot->simple) {
      f.all = 0;
      f.b[0] = 0x7f;
      f.b[2] |= 2;
      slot->tex = tex_Load("Schatten", f, 0, 0);
      if (slot->tex && !slot->tex->d3dtex)
        tex_Reload(slot->tex);
    } else {
      size = d3s_TextureSizeVar;
      if (obj->info->mesh && d3s_LodTexSize) {
        dist = obj->info->mesh->diagonal;
        for (n = 0; n < 2 && !(dist < d3s_Dist[n]); n++)
          size *= 2;
        size = min(size, d3s_MaxTextureSz);
      }
      slot->tex = d3s_CacheTexture(slot, d3s_ShadowMips, size, d3_FrameCount, &slot->cache);
    }
  }
  if (!slot || !slot->tex || !slot->tex->d3dtex)
    return 0;
  if (slot->cache)
    slot->cache->time = d3_FrameCount;
  mesh = obj->info;
  info = mesh;
  if (obj->material->surf[3].ntris > 0 && obj->material->surf[3].nkeys > 0)
    mesh = &obj->material->surf[3];
  d3_PointToWorld(light, &light->pos, &lpos.v);
  if (light->objectFlags & D3OF_KEEPDIR) {
    eps = 0.01f;
    d3_DirToWorld(light, &d3_ZAxis.v, &ldir.v);
  } else {
    eps = 1.0f;
    d3_PointToWorld(obj, &obj->pos, &opos.v);
    ldir.x = opos.x - lpos.x;
    ldir.y = opos.y - lpos.y;
    ldir.z = opos.z - lpos.z;
  }
  redo = !d3_VecEqual(&ldir.v, &slot->dir, eps) || info->active ? 1 : 0;
  if (t) {
    if (!redo) {
      j = slot->bz0;
      if (j != -1 && !slot->simple) {
        mh = 0;
        for (; j <= slot->bz1; j++)
          for (i = slot->bx0; i <= slot->bx1; i++)
            mh = max(mh, t->tiles[j][i].lodLevel);
        if (!mh)
          return 0;
        if (mh != slot->maxh)
          redo = 1;
      }
    }
  }
  if (redo) {
    d3s_Project(obj, info, mesh, t, &ldir.v, &lpos.v, light, slot, y);
    d3s_AddShadow(slot, d3_Terrain);
  }
  return 0;
}

int d3s_TerrainShadowMesh(IDirect3DVertexBuffer8 *vb, IDirect3DIndexBuffer8 *ib, D3FLMAP *g, int step,
                          int *rect, float *uv, unsigned long color);
int d3s_MeshFromMap(IDirect3DVertexBuffer8 *vb, IDirect3DIndexBuffer8 *ib, int *rect, int stride,
                    unsigned char *map, float *origin, float *cell, float *uv, unsigned long color);

/* tl:0x44cdf0, fills the buffers of slot with the ground under its shadow texture: the terrain patch (or the shadow
   map's) under the texture's rectangle, or a plain quad for a simple shadow; the colour is the light's (dimmed by
   its power where the texture has no alpha). Returns whether there are triangles. The clamped corners divide in
   double (tl:0x44cfcd / 0x44cfef fdiv dword [fw] / [fh]): with both float divisions VC6 shares one reciprocal 1 / fw
   (1 / fh) between them; 1 - 2 half is a (lifted) local. */

char d3s_AddShadow(D3MESHSUB *slot, D3FLMAP *grid) {
  D3OBJECT *light;
  D3SVERTEX *v = 0;
  WORD *idx = 0;
  float u0, v0, du, dv, fw, fh, half, a;
  float uv[4];
  int rect[4];
  int x0, x1, z0, z1, w, h;
  union {
    unsigned long d;
    D3COLOR c;
  } col;

  if (grid && !slot->maxh && !slot->simple)
    return 0;
  light = slot->light;
  if (!d3s_HasAlpha) {
    a = light->power * 0.5f;
    a *= 1.0f / 255.0f;
    col.c.r = (unsigned char)((255.0f - light->lightColor.x) * a);
    col.c.g = (unsigned char)((255.0f - light->lightColor.y) * a);
    col.c.b = (unsigned char)((255.0f - light->lightColor.z) * a);
    col.c.a = 0xff;
  } else {
    col.c.r = (unsigned char)light->lightColor.x;
    col.c.g = (unsigned char)light->lightColor.y;
    col.c.b = (unsigned char)light->lightColor.z;
    col.c.a = (unsigned char)(light->power * 0.5f);
  }
  slot->nverts = 0;
  slot->color = col.d;
  slot->ntris = 0;
  if (d3s_Enabled && slot->map && slot->size && !slot->simple) {
    if (slot->ix0 >= slot->size || slot->ix1 < 0 || slot->iz0 >= slot->size || slot->iz1 < 0 ||
        slot->ix1 - slot->ix0 <= 0 || slot->iz1 - slot->iz0 <= 0)
      return 0;
    x0 = slot->ix0;
    x1 = slot->ix1;
    z0 = slot->iz0;
    z1 = slot->iz1;
    half = 0.5f / slot->tex->size;
    u0 = half;
    v0 = 1.0f - half;
    a = 1.0f - (half + half);
    fw = (float)(x1 - x0);
    du = a / fw;
    fh = (float)(z1 - z0);
    dv = -(a / fh);
    if (x0 < 0) {
      u0 = (double)-x0 / fw;
      x0 = 0;
    }
    if (x1 >= slot->size)
      x1 = slot->size - 1;
    if (z0 < 0) {
      v0 = (double)z0 / fh;
      z0 = 0;
    }
    if (z1 >= slot->size)
      z1 = slot->size - 1;
    w = x1 - x0;
    h = z1 - z0;
    if (slot->ib && (slot->maxVerts < (h + 1) * (w + 1) || slot->maxTris < h * w * 2)) {
      d8_RefCount = slot->ib->lpVtbl->Release(slot->ib);
      slot->ib = 0;
      d8_RefCount = slot->vb->lpVtbl->Release(slot->vb);
      slot->vb = 0;
    }
    if (!slot->ib) {
      slot->maxVerts = (h + 1) * (w + 1);
      slot->maxTris = h * w * 2;
      d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, slot->maxVerts * sizeof(D3SVERTEX),
                                            D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3S_FVF, D3DPOOL_DEFAULT,
                                            &slot->vb);
      d8_Device->lpVtbl->CreateIndexBuffer(d8_Device, slot->maxTris * 3 * sizeof(WORD),
                                           D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFMT_INDEX16,
                                           D3DPOOL_DEFAULT, &slot->ib);
    }
    if (slot->ib) {
      uv[0] = u0;
      uv[1] = du;
      uv[2] = v0;
      uv[3] = dv;
      rect[0] = x0;
      rect[1] = x1;
      rect[2] = z0;
      rect[3] = z1;
      slot->nverts = (h + 1) * (w + 1);
      if (grid)
        slot->ntris = d3s_TerrainShadowMesh(slot->vb, slot->ib, grid, slot->maxh, rect, uv, col.d);
      else
        slot->ntris = d3s_MeshFromMap(slot->vb, slot->ib, rect, slot->size, slot->map, &slot->origin.x,
                                      &slot->cell.x, uv, col.d);
    }
    return slot->ntris > 0;
  }
  if (slot->ib && (slot->maxVerts < 4 || slot->maxTris < 2)) {
    d8_RefCount = slot->ib->lpVtbl->Release(slot->ib);
    slot->ib = 0;
    d8_RefCount = slot->vb->lpVtbl->Release(slot->vb);
    slot->vb = 0;
  }
  if (!slot->ib) {
    slot->maxVerts = 4;
    slot->maxTris = 2;
    d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, 4 * sizeof(D3SVERTEX), D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC,
                                          D3S_FVF, D3DPOOL_DEFAULT, &slot->vb);
    d8_Device->lpVtbl->CreateIndexBuffer(d8_Device, slot->maxTris * 3 * sizeof(WORD),
                                         D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFMT_INDEX16, D3DPOOL_DEFAULT,
                                         &slot->ib);
  }
  slot->nverts = 4;
  slot->ntris = 2;
  slot->vb->lpVtbl->Lock(slot->vb, 0, 4 * sizeof(D3SVERTEX), (BYTE **)&v, D3DLOCK_DISCARD);
  slot->ib->lpVtbl->Lock(slot->ib, 0, slot->ntris * 3 * sizeof(WORD), (BYTE **)&idx, D3DLOCK_DISCARD);
  v[0].x = slot->x0;
  v[0].y = slot->y;
  v[0].z = slot->z1;
  v[0].color = col.d;
  v[0].u = 0;
  v[0].v = 1.0f;
  v[1].x = slot->x1;
  v[1].y = slot->y;
  v[1].z = slot->z1;
  v[1].color = col.d;
  v[1].u = 1.0f;
  v[1].v = 1.0f;
  v[2].x = slot->x0;
  v[2].y = slot->y;
  v[2].z = slot->z0;
  v[2].color = col.d;
  v[2].u = 0;
  v[2].v = 0;
  v[3].x = slot->x1;
  v[3].y = slot->y;
  v[3].z = slot->z0;
  v[3].color = col.d;
  v[3].u = 1.0f;
  v[3].v = 0;
  idx[0] = 0;
  idx[1] = 1;
  idx[2] = 2;
  idx[3] = 1;
  idx[4] = 3;
  idx[5] = 2;
  if (v)
    slot->vb->lpVtbl->Unlock(slot->vb);
  if (idx)
    slot->ib->lpVtbl->Unlock(slot->ib);
  return slot->ntris > 0;
}
/* tl:0x44d3d0, the terrain patch under rect (map points, every step-th: the coarsest level of detail of its
   tiles) as vertices of the terrain's height and an index list; the triangles of a cell split along the diagonal
   the terrain's division map (divide) gives. Returns the triangles. Read from the image (round 16): v, idx and
   ntris are cleared after nx / nz (tl:0x44d404; idx then takes rect's argument slot, tl:0x44d40a); v is cleared
   again after the vertex buffer's Unlock (tl:0x44d59e, as in d3s_MeshFromMap); the height is converted before
   v->x is stored (fild, then `fld st(2)` for xc, tl:0x44d511: a float temporary, ours h); the vertex fields in
   struct order; the corner indices written out as k * m + i and (k + 1) * m + i (the image
   multiplies them per row after the row's nx > 0 guard, tl:0x44d5dd..0x44d5f2, and tests the diagonal with
   `test byte, 0x80`, tl:0x44d5f5); idx[0..5] in order; `idx += 6; ntris += 2;` in both arms (ntris added in
   memory per cell, tl:0x44d677). The frame is 0x30 bytes of locals: v, ntris, nx, nz, then dx / hs / dz at
   [esp+0x20..0x28] (tl:0x44d48d, 0x44d489, 0x44d496) with [esp+0x2c] unreferenced, and x / y at [esp+0x30] /
   [esp+0x34] (tl:0x44d4bd, 0x44d4ca) with [esp+0x38..0x3c] unreferenced: two arrays of four floats, the same
   cell / origin triples d3s_MeshFromMap takes as pointers. cell[4] / org[4] are ours (their names and the
   fourth element); as plain floats the frame was 0x24. m = nx + 1 (round 67, d3s_MeshFromMap's cause: a
   register value in the head, `lea ecx, [ebx + 1]` tl:0x44d3ff, propagated into the loops; with (nx + 1) the
   head's scratch registers and the clears' order differed, dcp 53 -> 1). The vertex loop counts with i, as
   d3s_MeshFromMap's does (round 88; ours had a separate xi): the image's diagonal test is `test byte ptr [ebx +
   eax], 0x80` (tl:0x44d5f5, row in ebx, i in eax), the sum row + i with row first, i.e. row's symbol id above i's
   (both are symbols, key 0x10000 | id << 5, ids by first mention). With xi, i was first mentioned in the cell
   loop after row (row 0x1d, i 0x1f: `[eax + ebx]`); with i in the vertex loop it is mentioned before row. The
   code of the vertex loop is the same either way. */

int d3s_TerrainShadowMesh(IDirect3DVertexBuffer8 *vb, IDirect3DIndexBuffer8 *ib, D3FLMAP *g, int step,
                          int *rect, float *uv, unsigned long color) {
  D3SVERTEX *v;
  WORD *idx;
  unsigned char *row;
  float fs, cell[4], org[4], z, u, w, h;
  int m, nx, nz, i, k, zi, ntris;

  nx = (rect[1] - rect[0]) / step;
  nz = (rect[3] - rect[2]) / step;
  m = nx + 1;
  v = 0;
  idx = 0;
  ntris = 0;
  vb->lpVtbl->Lock(vb, 0, (nz + 1) * m * sizeof(D3SVERTEX), (BYTE **)&v, D3DLOCK_DISCARD);
  ib->lpVtbl->Lock(ib, 0, nz * nx * 6 * sizeof(WORD), (BYTE **)&idx, D3DLOCK_DISCARD);
  if (v && idx) {
    fs = (float)step;
    cell[0] = fs * g->scale;
    cell[1] = g->hscale;
    cell[2] = fs * g->negScale;
    uv[1] *= fs;
    uv[3] *= fs;
    org[0] = rect[0] * cell[0] + g->orgx;
    org[1] = g->orgy + 0.5f;
    z = rect[2] * cell[2] + g->orgz;
    w = uv[2];
    for (zi = rect[2]; zi <= rect[3]; zi += step) {
      float xc = org[0];
      u = uv[0];
      for (i = rect[0]; i <= rect[1]; i += step) {
        h = g->height[g->size * zi + i];
        v->x = xc;
        v->y = h * cell[1] + org[1];
        v->z = z;
        v->color = color;
        v->u = u;
        v->v = w;
        xc += cell[0];
        u += uv[1];
        v++;
      }
      z += cell[2];
      w += uv[3];
    }
    vb->lpVtbl->Unlock(vb);
    v = 0;
    row = g->divide[step >> 1] + rect[2] / step * g->size / step + rect[0] / step;
    for (k = 0; k < nz; k++) {
      for (i = 0; i < nx; i++) {
        if (row[i] & 0x80) {
          idx[0] = k * m + i;
          idx[1] = k * m + i + 1;
          idx[2] = (k + 1) * m + i;
          idx[3] = (k + 1) * m + i;
          idx[4] = k * m + i + 1;
          idx[5] = (k + 1) * m + i + 1;
          idx += 6;
          ntris += 2;
        } else {
          idx[0] = (k + 1) * m + i;
          idx[1] = k * m + i;
          idx[2] = (k + 1) * m + i + 1;
          idx[3] = (k + 1) * m + i + 1;
          idx[4] = k * m + i;
          idx[5] = k * m + i + 1;
          idx += 6;
          ntris += 2;
        }
      }
      row += g->size / step;
    }
    ib->lpVtbl->Unlock(ib);
    idx = 0;
  }
  if (v)
    vb->lpVtbl->Unlock(vb);
  if (idx)
    ib->lpVtbl->Unlock(ib);
  return ntris;
}
/* tl:0x44d700, the patch of a height map (the shadow map's, d3sm) under rect as vertices and an index list,
   leaving out the triangles whose corners differ by more than 25 world units in height. Returns the triangles.
   Read from the image (round 16): v, idx and ntris are cleared after nx / nz (tl:0x44d70b, idx then takes rect's
   argument slot, tl:0x44d71c); the height is converted before v->x is stored (fild, then `fld st(2)` for xc,
   tl:0x44d813: a float temporary on the FPU stack, ours h); idx[0] before idx[1] (tl:0x44d959). The frame is
   0x20 bytes of locals: v, ntris, nx, nz, the start x (tl:0x44d7a5, [esp+0x20]) and y (tl:0x44d7c7, [esp+0x24]),
   then two slots nothing references ([esp+0x28], [esp+0x2c]). org[4] is ours: the minimal local that gives x and y
   that layout (as plain floats x takes origin's dead argument slot and the frame is 0x14; a dead `x = 0` at the
   top, block-scoped x / y0, float[2] / float[3] / D3DVECTOR did not move it). m = nx + 1 (round 67; the exe's
   d3s_MeshFromMap has the same `m = nx + 1`, its row stride): VC6 propagates the copy into every use, so the loops
   recompute nx + 1 from memory as the image does (`mov edx, [nx]; inc edx`, tl:0x44d944), but in the head m is
   a register value (ecx, `lea ecx, [ebx + 1]`, tl:0x44d732). Written as (nx + 1) the head's sum is a scratch
   temporary and every scratch register from there on is one rover step off: the vertex count's (ours eax, image
   ecx), the Lock calls' vtables (ecx / edx), through the RMW split's own rover the rect[0] / rect[2] loads
   (tl:0x44d710 / 0x44d715: edx / ecx, ours ecx / ebp), and the nx load of the first triangle (eax, so `lea edx,
   [eax + 1]` instead of the image's `inc edx`). */

int d3s_MeshFromMap(IDirect3DVertexBuffer8 *vb, IDirect3DIndexBuffer8 *ib, int *rect, int stride,
                    unsigned char *map, float *origin, float *cell, float *uv, unsigned long color) {
  D3SVERTEX *v;
  WORD *idx;
  float org[4], z, u, w, h;
  int m, nx, nz, i, k, zi, lim, ha, hb, hc, hd, ntris;

  /* round 18 (climb.py, ours): v = 0 first (374 -> 253 with round 18's parenthesised cell[2], not proven by
     the image). Round 43: `z += cell[2]` plain is the image's `fxch; fadd [edi + 8]; fxch` (tl:0x44d877; the
     parenthesised form gave `fld; faddp`). Round 67: m (above) made it byte. */
  v = 0;
  nx = rect[1] - rect[0];
  nz = rect[3] - rect[2];
  m = nx + 1;
  idx = 0;
  ntris = 0;
  vb->lpVtbl->Lock(vb, 0, (nz + 1) * m * sizeof(D3SVERTEX), (BYTE **)&v, D3DLOCK_DISCARD);
  ib->lpVtbl->Lock(ib, 0, nz * nx * 6 * sizeof(WORD), (BYTE **)&idx, D3DLOCK_DISCARD);
  if (v && idx) {
    org[0] = rect[0] * cell[0] + origin[0];
    org[1] = (d3d_ZEnabled ? 2.5f : 1.5f) + origin[1];
    z = rect[2] * cell[2] + origin[2];
    w = uv[2];
    for (zi = rect[2]; zi <= rect[3]; zi++) {
      float xc = org[0];
      u = uv[0];
      for (i = rect[0]; i <= rect[1]; i++) {
        h = map[zi * stride + i];
        v->x = xc;
        v->y = h * cell[1] + org[1];
        v->z = z;
        v->color = color;
        v->u = u;
        v->v = w;
        xc += cell[0];
        u += uv[1];
        v++;
      }
      z += cell[2];
      w += uv[3];
    }
    vb->lpVtbl->Unlock(vb);
    v = 0;
    lim = (int)(25.0f / cell[1]);
    for (k = 0; k < nz; k++) {
      for (i = 0; i < nx; i++) {
        ha = map[(rect[2] + k) * stride + rect[0] + i];
        hb = map[(rect[2] + k) * stride + rect[0] + i + 1];
        hc = map[(rect[2] + k + 1) * stride + rect[0] + i];
        if (abs(ha - hb) <= lim && abs(ha - hc) <= lim && abs(hb - hc) <= lim) {
          idx[0] = k * m + i;
          idx[1] = k * m + i + 1;
          idx[2] = (k + 1) * m + i;
          idx += 3;
          ntris++;
        }
        hd = map[(rect[2] + k + 1) * stride + rect[0] + i + 1];
        if (abs(hd - hb) <= lim && abs(hd - hc) <= lim && abs(hb - hc) <= lim) {
          idx[0] = k * m + i + 1;
          idx[1] = (k + 1) * m + i + 1;
          idx[2] = (k + 1) * m + i;
          idx += 3;
          ntris++;
        }
      }
    }
    ib->lpVtbl->Unlock(ib);
    idx = 0;
  }
  if (v)
    vb->lpVtbl->Unlock(vb);
  if (idx)
    ib->lpVtbl->Unlock(ib);
  return ntris;
}
/* tl:0x44da90, projects the mesh's box along the light onto the ground at height y, fits the shadow's rectangle to
   the terrain (or the shadow map) and renders the mesh, flattened by D3DXMatrixShadow and seen from above, into the
   slot's texture. Read from the image (round 16): z0 / z1 through min / max (the fld / fstp copies after `fld
   [v+8]; fcomp z0; and eax,0x4100; je`, tl:0x44dc12), x0 / x1 as `if (!(..))` (mov copies, tl:0x44dc3e); the
   render part re-reads slot->tex (tl:0x44df71, 0x44e23d, 0x44e269), only the mipmap call uses the tex read at the
   top (tl:0x44e389); vp's Width before Height, X / Y stored after MaxZ, Y first (tl:0x44e235..0x44e256); the
   subsets counted unsigned (jb, tl:0x44e357: s reused); surf a block local of the render part (it shares
   tl:0x20 with slot->iz0's spill, tl:0x44ddbc; frame 0x104, was 0x108). Was open: the t arm's allocation:
   the image spills slot->iz0's CSE to 0x20 with a piece in ebx (zero re-made at tl:0x44df34) and keeps cz0 in
   memory (tl:0x44ddf9), ours re-reads slot->iz0 and keeps cz0 in ebp; then the scheduling of the slot->x0..y
   stores and of lv's copy. Earlier: ldir in ebx where the image has ebp; without the size local, without s, or
   with the clamps inline it stayed the same. Byte since round 20 (climb.py): the box loop counts with m, the
   mask's local (one slot / register web for both), not k; the t arm's allocation above follows from that. */

void d3s_Project(D3OBJECT *obj, D3SURF *info, D3SURF *mesh, D3FLMAP *t, D3VECTOR *ldir, D3VECTOR *lpos,
                 D3OBJECT *light, D3MESHSUB *slot, float y) {
  struct TSTEXTURE *tex = slot->tex;
  D3VECTOR4 pos; /* the object's position, then the light-to-corner vector */
  D3VERTEX *v;
  D3DXVECTOR4 lv;
  D3DXVECTOR3 point, normal;
  D3DXPLANE plane;
  D3DXMATRIX ms, mt;
  D3DVIEWPORT8 vp;
  ID3DXMesh *dx;
  float f, x0, x1, z0, z1, fsize;
  int i, k, size, mh, m, level;
  unsigned int s;
  int cx0, cx1, cz0, cz1;

  slot->dir.x = ldir->x;
  slot->dir.y = ldir->y;
  slot->dir.z = ldir->z;
  x0 = z0 = 1e10f;
  x1 = z1 = -1e10f;
  if (slot->simple) {
    d3_PointToWorld(obj, &obj->pos, &pos.v);
    y += 5.0f;
    x0 = pos.x - 16.0f;
    x1 = pos.x + 16.0f;
    z0 = pos.z - 16.0f;
    z1 = pos.z + 16.0f;
  } else {
    v = info->mesh->GetBox(obj, info, &obj->material->worldMatrix);
    for (m = 8; m; m--, v++) {
      if (light->objectFlags & D3OF_KEEPDIR) {
        f = -((v->y - y) / ldir->y);
        v->x = f * ldir->x + v->x;
        v->y = f * ldir->y + v->y;
        v->z = f * ldir->z + v->z;
      } else {
        pos.x = lpos->x - v->x;
        pos.y = lpos->y - v->y;
        pos.z = lpos->z - v->z;
        f = -((lpos->y - y) / pos.y);
        v->x = pos.x * f + lpos->x;
        v->y = pos.y * f + lpos->y;
        v->z = f * pos.z + lpos->z;
      }
      z0 = min(z0, v->z);
      z1 = max(z1, v->z);
      if (!(x0 < v->x)) x0 = v->x;
      if (!(x1 > v->x)) x1 = v->x;
    }
  }
  if (fabs(x1) > 16384.0f || fabs(x0) > 16384.0f || fabs(z1) > 16384.0f ||
      fabs(z0) > 16384.0f || fabs(x1 - x0) > 16384.0f ||
      fabs(z1 - z0) > 16384.0f)
    return;
  slot->bz0 = -1;
  slot->map = 0;
  slot->size = 0;
  if (d3s_Enabled) {
    if (t && !slot->simple) {
      slot->ix0 = (int)((x0 - t->orgx) / t->scale);
      slot->ix1 = (int)((x1 - t->orgx) / t->scale + 1.0);
      slot->iz0 = (int)((z1 - t->orgz) / t->negScale);
      slot->iz1 = (int)((z0 - t->orgz) / t->negScale + 1.0);
      size = t->size;
      if (slot->ix0 < size && slot->ix1 > 0 && slot->iz0 < size &&
          slot->iz1 > 0) {
        mh = 0;
        cx0 = max(0, slot->ix0);
        cx1 = min(size - 1, slot->ix1);
        cz0 = max(0, slot->iz0);
        cz1 = min(size - 1, slot->iz1);
        slot->bx0 = cx0 / t->n;
        slot->bx1 = cx1 / t->n;
        slot->bz0 = cz0 / t->n;
        slot->bz1 = cz1 / t->n;
        for (k = slot->bz0; k <= slot->bz1; k++)
          for (i = slot->bx0; i <= slot->bx1; i++)
            mh = max(mh, t->tiles[k][i].lodLevel);
        slot->maxh = mh;
        if (mh > 1) {
          m = ~(mh - 1);
          slot->ix0 &= m;
          slot->ix1 = slot->ix1 & mh - 1u ? slot->ix1 + mh & m : slot->ix1;
          slot->iz0 &= m;
          slot->iz1 = slot->iz1 & mh - 1u ? slot->iz1 + mh & m : slot->iz1;
        }
        slot->map = t->height;
        slot->size = t->size - 1;
        slot->cell.x = t->scale;
        slot->cell.y = t->hscale;
        slot->cell.z = t->negScale;
        slot->origin.x = t->orgx;
        slot->origin.y = t->orgy;
        slot->origin.z = t->orgz;
        x0 = slot->ix0 * t->scale + t->orgx;
        x1 = slot->ix1 * t->scale + t->orgx;
        z0 = slot->iz0 * t->negScale + t->orgz;
        z1 = slot->iz1 * t->negScale + t->orgz;
      }
    } else if (d3sm_Shadow && !slot->simple) {
      slot->ix0 = (int)((x0 - d3sm_Shadow->origin.x) / d3sm_Shadow->cell.x);
      slot->ix1 =
          (int)((x1 - d3sm_Shadow->origin.x) / d3sm_Shadow->cell.x + 1.0);
      slot->iz0 = (int)((z1 - d3sm_Shadow->origin.z) / d3sm_Shadow->cell.z);
      slot->iz1 =
          (int)((z0 - d3sm_Shadow->origin.z) / d3sm_Shadow->cell.z + 1.0);
      if (slot->ix0 < d3sm_Shadow->size && slot->ix1 > 0 &&
          slot->iz0 < d3sm_Shadow->size && slot->iz1 > 0) {
        slot->map = d3sm_Shadow->data;
        slot->size = d3sm_Shadow->size;
        slot->cell.x = d3sm_Shadow->cell.x;
        slot->cell.y = d3sm_Shadow->cell.y;
        slot->cell.z = d3sm_Shadow->cell.z;
        slot->origin.x = d3sm_Shadow->origin.x;
        slot->origin.y = d3sm_Shadow->origin.y;
        slot->origin.z = d3sm_Shadow->origin.z;
        x0 = slot->ix0 * d3sm_Shadow->cell.x + d3sm_Shadow->origin.x;
        x1 = slot->ix1 * d3sm_Shadow->cell.x + d3sm_Shadow->origin.x;
        z0 = slot->iz0 * d3sm_Shadow->cell.z + d3sm_Shadow->origin.z;
        z1 = slot->iz1 * d3sm_Shadow->cell.z + d3sm_Shadow->origin.z;
      }
    }
  }
  slot->x0 = x0;
  slot->x1 = x1;
  slot->z0 = z0;
  slot->z1 = z1;
  slot->y = y;
  if (!slot->simple) {
    IDirect3DSurface8 *surf;
    fsize = (float)slot->tex->size;
    point.x = 0;
    point.y = y;
    point.z = 0;
    normal.x = 0;
    normal.y = 1.0f;
    normal.z = 0;
    D3DXPlaneFromPointNormal(&plane, &point, &normal);
    if (light->objectFlags & D3OF_KEEPDIR) {
      lv.x = -ldir->x;
      lv.y = -ldir->y;
      lv.z = -ldir->z;
      lv.w = 0;
    } else {
      lv.x = lpos->x;
      lv.y = lpos->y;
      lv.z = lpos->z;
      lv.w = 1.0f;
    }
    D3DXMatrixShadow(&ms, &lv, &plane);
    D3DXMatrixMultiply(&ms, (D3DXMATRIX *)&obj->material->worldMatrix, &ms);
    D3DXMatrixTranslation(&mt, 0, -y - 1.0f, 0);
    D3DXMatrixMultiply(&ms, &ms, &mt);
    D3DXMatrixRotationX(&mt, -1.57079637f);
    D3DXMatrixMultiply(&ms, &ms, &mt);
    vp.Height = vp.Width = (DWORD)fsize;
    vp.MinZ = 0;
    vp.MaxZ = 1.0f;
    vp.X = vp.Y = 0;
    slot->tex->d3dtex->lpVtbl->GetSurfaceLevel(slot->tex->d3dtex, 0, &surf);
    level = 0;
    for (s = d3s_TextureSizeVar; s != slot->tex->size; s *= 2)
      level++;
    if (d3s_ShadowSurf[level]->lpVtbl->BeginScene(d3s_ShadowSurf[level], surf, &vp) >= 0) {
      d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, &ms);
      D3DXMatrixOrthoOffCenterLH(&mt, x0, x1, z0, z1, 0.5f, 1.5f);
      d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_PROJECTION, &mt);
      d8_Device->lpVtbl->Clear(d8_Device, 0, 0, D3DCLEAR_TARGET, 0, 1.0f, 0);
      dx = d3anim_GetMesh(mesh, 0);
      for (s = 0; s < mesh->mesh->ntex; s++)
        dx->lpVtbl->DrawSubset(dx, s);
      d3s_ShadowSurf[level]->lpVtbl->EndScene(d3s_ShadowSurf[level]);
    }
    d8_RefCount = surf->lpVtbl->Release(surf);
    surf = 0;
    if (slot->cache->flag)
      d3d_BuildMipmaps(tex->d3dtex);
  }
}
void d3s_DrawObject(D3OBJECT *obj);

/* tl:0x44e3b0, draws the shadows of the visible and the culled meshes in camera space (d3_Render's, in the scene):
   multiplied onto the ground where the shadow textures have no alpha */

void d3s_DrawShadows(D3OBJECT *camera) {
  D3DXMATRIX m;
  D3OBJECT *obj;

  D3DXMatrixTranslation(&m, -camera->pos.x, -camera->pos.y, -camera->pos.z);
  D3DXMatrixMultiply(&m, &m, (D3DXMATRIX *)&camera->matrix);
  d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, &m);
  d8_Device->lpVtbl->SetVertexShader(d8_Device, D3S_FVF);
  d3_SetBlendState(0x7f, 0, 0, 1, 0);
  if (!d3s_HasAlpha) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_ZERO);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_INVSRCCOLOR);
  }
  for (obj = d3l_Visible; obj; obj = obj->nextLight)
    if (obj->D3OF_SHADOWVISIBLE_B & D3OF_SHADOWVISIBLE)
      d3s_DrawObject(obj);
  for (obj = d3l_FirstCull; obj; obj = obj->nextLight)
    if (obj->D3OF_SHADOWVISIBLE_B & D3OF_SHADOWVISIBLE)
      d3s_DrawObject(obj);
  if (!d3s_HasAlpha) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
  }
}
/* tl:0x44e4e0, draws the four shadows of obj from their buffers */

void d3s_DrawObject(D3OBJECT *obj) {
  D3MESHSUB *slot;
  int i;

  for (i = 0; i < 4; i++) {
    slot = &obj->material->sub[i];
    if (obj->material->sub[i].tex && slot->ntris > 0) {
      d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, slot->vb, sizeof(D3SVERTEX));
      d8_Device->lpVtbl->SetIndices(d8_Device, slot->ib, 0);
      d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)slot->tex->d3dtex);
      d8_Device->lpVtbl->DrawIndexedPrimitive(d8_Device, D3DPT_TRIANGLELIST, 0, slot->nverts, 0, slot->ntris);
      d3_DrawnVerts_ari3 += slot->nverts;
      d3_SortCount_cnt += slot->ntris;
    }
  }
}
