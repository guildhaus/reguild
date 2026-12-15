/* surface.c (GildeGold_TL.exe) -- the TL's surfaces of the 2D layer (GFX.C's surface part), tl:0x467fd0..0x469280
   (between gfx and shp). The Direct3D 8 build keeps a surface as a texture (or an image surface) of its own
   D2SURF of 0x5c bytes (include/d2_types.h, DCP_TARGET_tl): locked through LockRect, blitted by CopyRects or, into a
   render target, by drawing a textured quad through D3DX's render-to-surface. Of the exe's functions
   (src/surface.c) d2_SetColour, d2_ConvertRgbTo16, d2_Convert16ToRgb, d2_BlitPartToDD, d2_CopySurface,
   d2_PutPixel, d2_PutPixelClipped and d2_DrawRectOutline are not in the image; the rest is here in the image's order
   (d2_MakeSurface after d2_SetSurfaceClip, d2_ClearRect behind it), each as the TL has it (tl: address at each),
   with the TL's own functions among them. Names are ours, as in src/surface.c.
   .data tl:0x6280d0 (d2_TexPow2 .. d2_MaxTexSize, then the literals "tmp" and "gfx:gfx_CreateSurface:s"), .bss
   tl:0x71b90c (d2_RenderTarget). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>
#include "d2_types.h"
#include "d8_vesa.h"
#include "mem.h"

/* shp (the TL's shape drawing): the quad of a blit and the vertex buffer it is drawn from */
typedef struct D2VERTEX { /* D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x1c bytes */
  float x, y, z, rhw;
  DWORD color;
  float u, v;
} D2VERTEX;
int d2_SetQuad(int x, int y, int w, int h, D2VERTEX *v); /* tl:0x46a8a0 */
extern LPDIRECT3DVERTEXBUFFER8 d2_ShapeVB;               /* tl:0x71b934 */
/* d3_scene's TL form (tl:0x4307d0, src/tl/d3_scene.c) */
void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided);

D2SURF *d2_MakeSurface(D2SURF *desc, int flags);
int d2_UnlockSurface(D2SURF *s);

/* .data tl:0x6280d0: what the card wants of a texture, set by d2_Open from the device caps (TextureCaps
   D3DPTEXTURECAPS_POW2 / SQUAREONLY, the smaller of MaxTextureWidth / Height; tl:0x4636b5) */
char d2_TexPow2 = 1;      /* tl:0x6280d0 */
char d2_TexSquare = 1;    /* tl:0x6280d1 */
int d2_MaxTexSize = 0x100; /* tl:0x6280d4 */

/* .bss tl:0x71b90c */
LPD3DXRENDERTOSURFACE d2_RenderTarget = NULL; /* tl:0x71b90c, d2_InitRenderTarget's (256 x 256, the screen's format) */

/* tl:0x467fd0, 0 if the two colours are equal, else 1 */
int d2_CompareColour(char *a, char *b) {
  if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2])
    return 0;
  return 1;
}

/* tl:0x468000, width | height << 16 of a 24 bit bmp, -1 if it can not be opened, -2 if it is not 24 bit */
unsigned int d2_GetBmpSize(char *name) {
  FILE *f;
  BITMAPINFOHEADER bi;

  f = fopen(name, "rb");
  if (f != 0) {
    fseek(f, 0xe, 0);
    fread(&bi, 1, 0x28, f);
    fclose(f);
    if (bi.biPlanes == 1 && bi.biBitCount == 0x18 && bi.biCompression == 0)
      return bi.biHeight << 16 | bi.biWidth;
    return 0xfffffffe;
  }
  return 0xffffffff;
}

/* tl:0x468080, reads the pixels of a 24 bit bmp into a buffer ("tmp", bottom-up files flipped, bgr turned to rgb)
   and from there into the locked 32-bit surface s (a black pixel transparent).
   The swap loop as a do-while under its own guard (the image's buf + 2 after the w * h test, tl:0x4681bb; a for
   inside the if tests twice). The self store `p[1] = p[1];` behind p's assignment is ours, a fit (round 81): the
   image's sum loads p[0] first (tl:0x46820e, `mov bl, [eax + ecx]`), which needs add(p, 1)'s optimizer id
   residue 3 with add(p, 2)'s not 3; C1 enters the sum as p[2], p[1], p[0] in every source order, each term four
   walk entries, so the two residues were always equal. The self store enters add(p, 1) ahead of the sum (rank 47,
   r3) and C2 removes the store (no code). Not the original's text, whatever that was: every order / grouping of
   the three terms, casts, an int sum split over statements, p's and buf[]'s spellings, RGBTRIPLE fields and the
   other self stores and positions measured the same 15 bytes or worse (rounds 12, 46, 47, 81) */
int d2_ReadBmpPixels(char *name, D2SURF *s) {
  FILE *f;
  BITMAPINFOHEADER bi;
  int i, flip, x, y;
  int w3;
  unsigned char *buf, *p, *d, t;

  f = fopen(name, "rb");
  if (f != 0) {
    fseek(f, 0xe, 0);
    fread(&bi, 1, 0x28, f);
    fseek(f, bi.biClrUsed * 4 + 0x36, 0);
    if (bi.biCompression == 0 && bi.biPlanes == 1 && bi.biBitCount == 0x18) {
      flip = bi.biHeight >= 0;
      bi.biHeight = abs(bi.biHeight);
      buf = (unsigned char *)mem_Alloc(abs(bi.biHeight) * bi.biWidth * 3, "tmp");
      w3 = bi.biWidth * 3;
      for (i = 0; i < bi.biHeight; i++) {
        if (flip == 0)
          fread(buf + i * bi.biWidth * 3, 1, bi.biWidth * 3, f);
        else
          fread(buf + (bi.biHeight - i - 1) * bi.biWidth * 3, 1, bi.biWidth * 3, f);
        if ((w3 & 3) != 0)
          fseek(f, 4 - (w3 & 3), 1);
      }
      fclose(f);
      i = 0;
      if (bi.biWidth * bi.biHeight > 0) {
        p = buf + 2;
        do {
          t = p[-2];
          p[-2] = *p;
          *p = t;
          i++;
          p += 3;
        } while (i < bi.biWidth * bi.biHeight);
      }
      if (s->format == D3DFMT_A8R8G8B8 || s->format == D3DFMT_X8R8G8B8) {
        for (y = 0; y < bi.biHeight; y++) {
          for (x = 0; x < bi.biWidth; x++) {
            p = buf + (y * bi.biWidth + x) * 3;
            p[1] = p[1]; /* ours: a fit for the sum's load order (see above), no code */
            d = s->bytes + (s->pitch * y + x) * 4;
            if (p[0] + p[1] + p[2] == 0)
              d[3] = 0;
            else
              d[3] = 0xff;
            d[2] = p[0];
            d[1] = p[1];
            d[0] = p[2];
          }
        }
      }
      mem_Free(buf);
      return 1;
    }
    fclose(f);
    return 1;
  }
  return 0;
}

int d2_LockSurface(D2SURF *s); /* tl:0x468380, below */
/* tl:0x468290, makes a surface of a bmp (an image surface when it is larger than the card's textures), 0 on
   failure */
D2SURF *d2_LoadBmpSurface(char *name) {
  D2SURF d;
  D2SURF *s;
  unsigned int v;
  int w, h;

  memset(&d, 0, sizeof(d));
  v = d2_GetBmpSize(name);
  if ((int)v < 0)
    return 0;
  w = v & 0xffff;
  h = (int)v >> 16;
  if (h < 0)
    h = abs(h);
  d.w = w;
  d.h = h;
  d.bpp = 0x18;
  if (w > d2_MaxTexSize || h > d2_MaxTexSize)
    s = d2_MakeSurface(&d, 0x22);
  else
    s = d2_MakeSurface(&d, 2);
  if (s == 0)
    return 0;
  d2_LockSurface(s);
  d2_ReadBmpPixels(name, s);
  d2_UnlockSurface(s);
  return s;
}

/* tl:0x468330, frees a surface */
int d2_FreeSurface(D2SURF *s) {
  if (s == 0)
    return 0;
  if (s->locked != 0)
    d2_UnlockSurface(s);
  if (s->external == 0) {
    if (s->surf != 0)
      s->surf->lpVtbl->Release(s->surf);
    if (s->tex != 0)
      s->tex->lpVtbl->Release(s->tex);
  }
  mem_Free(s);
  return 1;
}

/* tl:0x468380, locks a surface: its pixels are at bits, rowbytes / pitch the locked rectangle's */
int d2_LockSurface(D2SURF *s) {
  D3DLOCKED_RECT lr;

  if (s == 0 || s->valid == 0)
    return 0;
  if (s->locked != 0)
    return 1;
  if (s->tex != 0) {
    s->tex->lpVtbl->LockRect(s->tex, 0, &lr, NULL, 0);
    s->bits = (unsigned short *)lr.pBits;
    s->rowbytes = lr.Pitch;
    s->pitch = lr.Pitch / (s->bpp >> 3);
  } else if (s->surf != 0) {
    if (s->surf->lpVtbl->LockRect(s->surf, &lr, NULL, 0) < 0)
      return 0;
    s->bits = (unsigned short *)lr.pBits;
    s->rowbytes = lr.Pitch;
    s->pitch = lr.Pitch / (s->bpp >> 3);
  }
  s->locked = 1;
  return 1;
}

/* tl:0x468410, unlocks a surface */
int d2_UnlockSurface(D2SURF *s) {
  if (s->locked == 0)
    return 0;
  if (s->tex != 0) {
    s->tex->lpVtbl->UnlockRect(s->tex, 0);
    s->bits = 0;
    s->rowbytes = 0;
    s->pitch = 0;
  } else if (s->surf != 0) {
    s->surf->lpVtbl->UnlockRect(s->surf);
    s->bits = 0;
    s->rowbytes = 0;
    s->pitch = 0;
  }
  s->locked = 0;
  return 1;
}

/* tl:0x468470, fills desc with the description of level 0 of the texture of s */
int d2_GetSurfaceDesc(D2SURF *s, D3DSURFACE_DESC *desc) {
  if (s->tex == 0)
    return 0;
  return s->tex->lpVtbl->GetLevelDesc(s->tex, 0, desc) == 0;
}

/* tl:0x468490, the memory a surface takes: its texture's bytes and the D2SURF (the shape grabbers of shp call it) */
int d2_UpdateSurfaceMem(D2SURF *s) {
  D3DSURFACE_DESC desc;

  if (d2_GetSurfaceDesc(s, &desc) != 0) {
    s->memSize = desc.Size + sizeof(D2SURF);
    return 1;
  }
  return 0;
}

/* tl:0x4684d0, the hardware blit of d2_BlitPartMode: into a render target (dst made with flags 0x10) the part
   (sx, sy, w, h) as a textured quad of src's texture through d2_RenderTarget, else CopyRects from the level-0
   surface of src to dst's */
int d2_BlitPartD3D(int sx, int sy, int w, int h, D2SURF *src, int x, int y, D2SURF *dst) {
  if ((dst->makeFlags & 0x10) && d2_RenderTarget != 0) {
    D3DVIEWPORT8 vp;
    BYTE *vb;
    struct {
      D2VERTEX v[6];
      LPDIRECT3DTEXTURE8 tex; /* ours: the image stores src->tex behind the six vertices (tl:0x468545) and
                                 never reads it, a record of the quad and its texture */
    } quad;

    if (d2_SetQuad(sx, sy, w, h, quad.v) == 0)
      return 0;
    quad.tex = src->tex;
    if (d2_ShapeVB->lpVtbl->Lock(d2_ShapeVB, 0, 0x18, &vb, D3DLOCK_DISCARD) < 0)
      return 0;
    memcpy(vb, quad.v, sizeof(quad.v));
    d2_ShapeVB->lpVtbl->Unlock(d2_ShapeVB);
    d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, d2_ShapeVB, 0x1c);
    d8_Device->lpVtbl->SetVertexShader(d8_Device, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    d3_SetBlendState(0xfe, 0, 0, 1, 1);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
    vp.Width = dst->texW;
    vp.Height = dst->texH;
    vp.X = 0;
    vp.Y = 0;
    vp.MaxZ = 1.0f;
    vp.MinZ = 0.0f;
    if (d2_RenderTarget->lpVtbl->BeginScene(d2_RenderTarget, dst->surf, &vp) >= 0) {
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
      d8_Device->lpVtbl->Clear(d8_Device, 0, NULL, D3DCLEAR_TARGET, 0xff, 1.0f, 0);
      d8_Device->lpVtbl->SetTexture(d8_Device, 0, (LPDIRECT3DBASETEXTURE8)src->tex);
      d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_TRIANGLELIST, 0, 2);
      d2_RenderTarget->lpVtbl->EndScene(d2_RenderTarget);
    }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 1);
    return 1;
  } else {
    LPDIRECT3DSURFACE8 ss, ds;
    RECT r;
    POINT p;

    p.x = x;
    p.y = y;
    r.left = sx;
    r.top = sy;
    r.bottom = sy + h;
    r.right = sx + w;
    if (dst->tex != 0 && dst->surf == 0) {
      if (dst->tex->lpVtbl->GetSurfaceLevel(dst->tex, 0, &ds) != 0)
        return 0;
      dst->surf = ds;
    } else {
      ds = dst->surf;
    }
    if (src->tex != 0 && src->surf == 0) {
      if (src->tex->lpVtbl->GetSurfaceLevel(src->tex, 0, &ss) != 0)
        return 0;
      src->surf = ss;
    } else {
      ss = src->surf;
    }
    d8_Device->lpVtbl->CopyRects(d8_Device, ss, &r, 1, ds, &p);
    return 1;
  }
}

/* tl:0x468790, copies the part (sx, sy, w, h) of src to (x, y) of dst, clipped to both: d2_BlitPartD3D when both
   have textures (or surfaces), else by hand; the TL has no colour-key blit (mode is not read) */
int d2_BlitPartMode(int sx, int sy, int w, int h, D2SURF *src, int x, int y, D2SURF *dst, unsigned char mode) {
  int so, d, i, srcLocked, dstLocked;
  unsigned int len;
  unsigned char *bs, *bd;

  if (y < dst->top) {
    sy = sy + (dst->top - y);
    h = h + (y - dst->top);
    y = dst->top;
  }
  if (x < dst->left) {
    sx = sx + (dst->left - x);
    w = w + (x - dst->left);
    x = dst->left;
  }
  if (sy < src->top) {
    h = h + (sy - src->top);
    sy = src->top;
  }
  if (sx < src->left) {
    w = w + (sx - src->left);
    sx = src->left;
  }
  if (h + y > dst->bottom)
    h = dst->bottom - y;
  if (h + sy > src->bottom)
    h = src->bottom - sy;
  if (w + x > dst->right)
    w = dst->right - x;
  if (w + sx > src->right)
    w = src->right - sx;
  if (h <= 0 || w <= 0)
    return 0;
  dstLocked = dst->locked;
  srcLocked = src->locked;
  if ((dst->tex != 0 && src->tex != 0 || dst->surf != 0 && src->surf != 0) && dst->manualBlit == 0 &&
      src->manualBlit == 0) {
    if (d2_BlitPartD3D(sx, sy, w, h, src, x, y, dst) == 0)
      return 0;
  } else if (d2_LockSurface(dst) != 0 && d2_LockSurface(src) != 0) {
    so = (src->bpp >> 3) * sx + src->rowbytes * sy;
    d = (dst->bpp >> 3) * x + dst->rowbytes * y;
    for (i = 0; i < h; i++) {
      len = (src->bpp >> 3) * w;
      bs = src->bytes + src->rowbytes * i + so;
      bd = dst->bytes + dst->rowbytes * i + d;
      memcpy(bd, bs, len);
    }
  }
  if (dstLocked != 0)
    d2_LockSurface(dst);
  else
    d2_UnlockSurface(dst);
  if (srcLocked != 0) {
    d2_LockSurface(src);
    return 1;
  }
  d2_UnlockSurface(src);
  return 1;
}

/* tl:0x4689d0, d2_BlitPartMode with mode 0 */
void d2_BlitPart(int sx, int sy, int w, int h, D2SURF *src, int x, int y, D2SURF *dst) {
  d2_BlitPartMode(sx, sy, w, h, src, x, y, dst, 0);
}

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d2_BlitPart and d2_BlitPartFromDD) are ours, the
   minimum that has the fitted key (240, 22): 34 stores through p, 22 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_surface_1(int *p, int a) {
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
/* tl:0x468a10, blits the part (sx, sy, w, h) of the Direct3D texture img to (x, y) of surf through a D2SURF that
   wraps img (the d2 views' texture uploads call it); 1 on success */
int d2_BlitPartFromDD(int sx, int sy, int w, int h, LPDIRECT3DTEXTURE8 img, int x, int y, D2SURF *surf) {
  D2SURF desc;
  D2SURF *s;
  LPDIRECT3DSURFACE8 ds;

  if (sy < 0) {
    h += sy;
    sy = 0;
  }
  if (sx < 0) {
    w += sx;
    sx = 0;
  }
  if (x < 0) {
    sx -= x;
    w += x;
    x = 0;
  }
  if (y < 0) {
    sy -= y;
    h += y;
    y = 0;
  }
  if (h != 0 && w != 0 && img != 0 && surf != 0 && surf->tex != 0) {
    if (surf->surf == 0) {
      if (surf->tex->lpVtbl->GetSurfaceLevel(surf->tex, 0, &ds) != 0)
        return 0;
      surf->surf = ds;
    } else {
      ds = surf->surf;
    }
    memset(&desc, 0, sizeof(desc));
    desc.external = 1;
    desc.tex = img;
    s = d2_MakeSurface(&desc, 4);
    if (ds != 0 && s != 0 && d2_BlitPartD3D(sx, sy, w, h, s, x, y, surf) != 0) {
      d2_FreeSurface(s);
      return 1;
    }
  }
  return 0;
}

/* tl:0x468b90, clears the pixels of surf to 0 (locked for it) */
int d2_ClearSurface(D2SURF *surf) {
  int locked;

  if (surf == 0)
    return 0;
  locked = surf->locked;
  if (locked == 0)
    d2_LockSurface(surf);
  if (surf->bits != 0) {
    if (surf->bpp == 0x10)
      memset(surf->bits, 0, surf->texW * surf->h * 2);
    else if (surf->bpp == 0x18)
      memset(surf->bits, 0, surf->texW * surf->h * 3);
    else if (surf->bpp == 0x20)
      memset(surf->bits, 0, surf->texW * surf->h * 4);
    if (locked != 0)
      d2_LockSurface(surf);
    else
      d2_UnlockSurface(surf);
  }
  return 1;
}

/* tl:0x468c20, reads the colour of the pixel (x, y) of the locked surf into rgb[0..2] (r, g, b): 3 bytes for 24 bpp,
   the bytes 2 / 1 / 0 of the pixel for 32 bpp; 15 / 16 bpp and any other depth leave r / g / b unset */
void d2_GetPixelColour(int x, int y, D2SURF *surf, unsigned char *rgb) {
  unsigned char r, g, b;
  unsigned char *p;
  unsigned short c;
  unsigned int bytes = surf->bpp >> 3;

  switch (surf->bpp) {
  case 0xf:
  case 0x10:
    c = surf->bits[surf->pitch * y + x]; /* ours: a case of its own in the image's jump table (tl:0x468cc8) whose
                                            code is gone; a dead read of the pixel keeps it (the exe splits it) */
    break;
  case 0x18:
    r = surf->bytes[(surf->pitch * y + x) * bytes];
    g = surf->bytes[(surf->pitch * y + x) * bytes + 1];
    b = surf->bytes[(surf->pitch * y + x) * bytes + 2];
    break;
  case 0x20:
    p = surf->bytes + (surf->pitch * y + x) * 4;
    r = p[2];
    g = p[1];
    b = p[0];
    break;
  }
  rgb[0] = r;
  rgb[1] = g;
  rgb[2] = b;
}

/* tl:0x468ce0, plots the pixel (x, y) of surf in the colour (r, g, b) at the surface's depth (32 bpp: b, g, r and
   an opaque alpha), clipped to the surface's clip rectangle; 1 if plotted */
int d2_PutPixelRGB(int x, int y, unsigned char r, unsigned char g, unsigned char b, D2SURF *surf) {
  DWORD c;
  unsigned char *p;

  if (surf != 0 && x >= surf->left && x < surf->right && y >= surf->top && y < surf->bottom) {
    c = dd_RGB((unsigned char)r, (unsigned char)g, (unsigned char)b);
    switch (surf->bpp) {
    case 8:
      surf->bytes[surf->pitch * y + x] = (unsigned char)((int)((r & 0xff) + (g & 0xff) + (b & 0xff)) / 3);
      break;
    case 0xf:
    case 0x10:
      surf->bits[surf->pitch * y + x] = (unsigned short)c;
      break;
    case 0x18:
      p = surf->bytes + (surf->pitch * y + x) * 3;
      p[0] = r;
      p[1] = g;
      p[2] = b;
      break;
    case 0x20:
      p = surf->bytes + (surf->pitch * y + x) * 4;
      p[3] = 0xff;
      p[2] = r;
      p[1] = g;
      p[0] = b;
    }
    return 1;
  }
  return 0;
}

/* tl:0x468e40, sets the clip rectangle of surf to the w x h rectangle at (x, y); a NULL surf is ignored */
void d2_SetSurfaceClip(int x, int y, int w, int h, D2SURF *surf) {
  if (surf != 0) {
    surf->left = x;
    surf->top = y;
    surf->right = x + w;
    surf->bottom = y + h;
  }
}

/* tl:0x468e70, creates a surface of the description desc; flags 1: the screen's format, 4: wraps desc->surf,
   0x10: a render target, 0x20: an image surface (else a managed texture). Its texture is a power of two (and
   square) where the card needs it (d2_TexPow2 / d2_TexSquare), a render target always square.
   tw / th are esi / edi in the image (tl:0x468f24 mov esi, edx; mov edi, ebx): the two tie at priority 70 and
   tw has to win (round 4's trace; hksweep round 46: `C2HACK=_tw:20` alone gives the image's whole skeleton).
   th's doubling written `th <<= 1` (tw's stays `tw *= 2`) gives it (round 46, dcp try; same code). Ours: the
   image shows only the shift, not the spelling; the mixed spelling is what fits. `tw <<= 1`, `tw += tw`,
   self-assignments and dead blocks do not (they leave the tie as it is), and round 4's square-block and loop
   forms did not either. */
D2SURF *d2_MakeSurface(D2SURF *desc, int flags) {
  D2SURF *s;
  int fmt;
  int tw, th, n;

  s = (D2SURF *)mem_Alloc(sizeof(D2SURF), "gfx:gfx_CreateSurface:s");
  if (s == 0)
    return 0;
  *s = *desc;
  s->valid = 1;
  s->makeFlags = flags;
  if (flags & 4)
    s->external = 1;
  fmt = s->format;
  if (flags & 1) {
    fmt = d8_DisplayMode[0].Format;
    s->bpp = 0;
  } else if (s->bpp == 0x10) {
    fmt = D3DFMT_R5G6B5;
  } else if (s->bpp == 0x18 || s->bpp == 0x20) {
    fmt = D3DFMT_A8R8G8B8;
    s->bpp = 0x20;
  }
  if (s->bpp == 0) {
    if (fmt == D3DFMT_R5G6B5 || fmt == D3DFMT_A1R5G5B5)
      s->bpp = 0x10;
    else
      s->bpp = 0x20;
  }
  tw = s->w;
  th = s->h;
  if (d2_TexPow2) {
    for (n = 0; n < 0x18; n++) {
      if (tw <= 0)
        break;
      tw >>= 1;
    }
    tw = 1 << (n - 1);
    if (tw < s->w)
      tw *= 2;
    for (n = 0; n < 0x18; n++) {
      if (th <= 0)
        break;
      th >>= 1;
    }
    th = 1 << (n - 1);
    if (th < s->h)
      th <<= 1;
  }
  if (d2_TexSquare || (flags & 0x10)) {
    if (tw <= th)
      tw = th;
    th = tw;
  }
  if (s->external != 0 && s->surf != 0) {
    D3DSURFACE_DESC sd;

    s->surf->lpVtbl->GetDesc(s->surf, &sd);
    s->h = sd.Height;
    s->w = sd.Width;
    if (sd.Format == D3DFMT_X8R8G8B8)
      s->bpp = 0x20;
    else if (sd.Format == D3DFMT_R5G6B5)
      s->bpp = 0x10;
    s->bits = 0;
    s->valid = 0;
  }
  if (s->external == 0) {
    LPDIRECT3DTEXTURE8 tex = 0;
    D3DSURFACE_DESC sd;

    if (flags & 0x10)
      D3DXCreateTexture(d8_Device, tw, th, 1, D3DUSAGE_RENDERTARGET, fmt, D3DPOOL_DEFAULT, &tex);
    else if (flags & 0x20)
      d8_Device->lpVtbl->CreateImageSurface(d8_Device, tw, th, fmt, &s->surf);
    else
      D3DXCreateTexture(d8_Device, tw, th, 1, 0, fmt, D3DPOOL_MANAGED, &tex);
    if (tex != 0) {
      s->tex = tex;
      if (tex->lpVtbl->GetSurfaceLevel(tex, 0, &s->surf) != 0) {
        mem_Free(s);
        return 0;
      }
    }
    s->format = fmt;
    s->texW = tw;
    s->texH = th;
    d2_GetSurfaceDesc(s, &sd);
    s->memSize = sd.Size + sizeof(D2SURF);
  }
  s->pitch = 0;
  s->left = 0;
  s->right = desc->w;
  s->top = 0;
  s->bottom = desc->h;
  return s;
}

/* tl:0x4690b0, clears the rectangle (x, y, w, h) of surf to 0 row by row (locked for it) */
void d2_ClearRect(int x, int y, int w, int h, D2SURF *surf) {
  int locked, i;

  if (surf == 0)
    return;
  locked = surf->locked;
  if (d2_LockSurface(surf) == 0)
    return;
  if (surf->bpp == 0x10) {
    for (i = 0; i < h; i++)
      memset(&surf->bits[(y + i) * surf->pitch + x], 0, w * 2);
  } else if (surf->bpp == 0x20) {
    for (i = 0; i < h; i++)
      memset(&((DWORD *)surf->bits)[(y + i) * surf->pitch + x], 0, w * 4);
  } else if (surf->bpp == 0x18) {
    for (i = 0; i < h; i++)
      memset(&surf->bytes[((y + i) * surf->pitch + x) * 3], 0, w * 3);
  }
  if (locked != 0)
    d2_LockSurface(surf);
  else
    d2_UnlockSurface(surf);
}

/* tl:0x4691e0, the power of two above v (shp's shape grabber sizes its textures with it) */
int d2_NextPow2(int v) {
  int n, t, p;

  t = v;
  for (n = 0; n < 0x18; n++) {
    if (t <= 0)
      break;
    t >>= 1;
  }
  p = 1 << n;
  if (p < v)
    p *= 2;
  return p;
}

/* tl:0x469210, makes d2_RenderTarget (d2_Open) */
int d2_InitRenderTarget(void) {
  D3DXCreateRenderToSurface(d8_Device, 0x100, 0x100, d8_DisplayMode[0].Format, 0, D3DFMT_UNKNOWN,
                            &d2_RenderTarget);
  return 1;
}

/* tl:0x469240, releases d2_RenderTarget (no direct caller in the image) */
void d2_ReleaseRenderTarget(void) {
  if (d2_RenderTarget != 0) {
    d8_RefCount = d2_RenderTarget->lpVtbl->Release(d2_RenderTarget);
    d2_RenderTarget = 0;
  }
}

/* tl:0x469260, before a device reset (main_WindowProc tl:0x51fc06) */
void d2_LostRenderTarget(void) {
  if (d2_RenderTarget != 0)
    d2_RenderTarget->lpVtbl->OnLostDevice(d2_RenderTarget);
}

/* tl:0x469270, after a device reset (main_WindowProc tl:0x51fc1a) */
void d2_ResetRenderTarget(void) {
  if (d2_RenderTarget != 0)
    d2_RenderTarget->lpVtbl->OnResetDevice(d2_RenderTarget);
}
