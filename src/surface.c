/* surface: the functions 0x00478930..0x00479d00 of the original, split from gfx
   unit 0x00478930..0x00479d00, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include "d3.h"
#include "di_input.h"
#include "tb.h"
#include "txt.h"
#include "txt_views.h"
#include "dd_vesa.h"
#include "gfx.h"
#include "surface.h"
#include "shp_bank.h"
#ifdef REA_FRAME_DUMP
#include "rea_dump.h" /* debug build: REA_DUMP_TRACE */
#endif
#include "data_views.h"
#include "d3_io_a.h"
#include "f3init.h"
#include "mem.h"
#include "sblib.h"
#include "sv.h"
#include "d2.h"
void d2_ScrolledNotify(
    int win); /* unlinked, defined at the end of the unit (an empty body above its caller would let VC6 drop the call) */
/* clang-format off */
void d2_MoveObj(int x, int y, int obj);  /* 0x46cda0, @original: d2.c defines it with short x, y (d2.h does not declare it, cm.h is not included); this unit pushes int coordinates (movsx) */
/* clang-format on */

/* 0x478930, 0 if the two colours are equal, else 1 */

int d2_CompareColour(char *a, char *b) {
  if (a[0] == b[0] && a[1] == b[1] && a[2] == b[2])
    return 0;
  return 1;
}
/* 0x478960, sets a 24-bit pixel (the byte order d2_CompareColour compares) */

void d2_SetColour(unsigned char *c, unsigned char r, unsigned char g,
                  unsigned char b) {
  c[0] = r;
  c[1] = g;
  c[2] = b;
}
/* 0x478980, width | height << 16 of a 24 bit bmp, -1 if it can not be opened, -2 if it is not 24 bit */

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
/* 0x478a00, reads the pixels of a 24 bit bmp (bottom-up files flipped, bgr turned to rgb) to dst */

int d2_ReadBmpPixels(char *name, unsigned char *dst) {
  FILE *f;
  BITMAPINFOHEADER bi;
  int i, flip, n;
  int w3;
  unsigned char *p, t;

  f = fopen(name, "rb");
  if (f != 0) {
    fseek(f, 0xe, 0);
    fread(&bi, 1, 0x28, f);
    fseek(f, bi.biClrUsed * 4 + 0x36, 0);
    if (bi.biCompression == 0 && bi.biPlanes == 1 && bi.biBitCount == 0x18) {
      flip = bi.biHeight >= 0;
      bi.biHeight = abs(bi.biHeight);
      w3 = bi.biWidth * 3;
      for (i = 0; i < bi.biHeight; i++) {
        if (flip == 0)
          fread(dst + i * bi.biWidth * 3, 1, bi.biWidth * 3, f);
        else
          fread(dst + (bi.biHeight - i - 1) * bi.biWidth * 3, 1, bi.biWidth * 3,
                f);
        if ((w3 & 3) != 0)
          fseek(f, 4 - (w3 & 3), 1);
      }
      fclose(f);
      n = bi.biWidth * bi.biHeight;
      if (n > 0) {
        p = dst + 2;
        for (; n != 0; n--) {
          t = p[-2];
          p[-2] = *p;
          *p = t;
          p += 3;
        }
      }
    } else {
      fclose(f);
    }
    return 1;
  }
  return 0;
}
/* 0x478b50, makes a 24 bit surface of a bmp, 0 on failure */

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
  d.h = h;
  d.w = w;
  d.bpp = 0x18;
  s = d2_MakeSurface(&d, 0);
  if (s == 0)
    return 0;
  d2_ReadBmpPixels(name, s->bytes);
  return s;
}
/* 0x478bd0, rgb bytes (w x h) to the 16 bit pixels of surface s */

void d2_ConvertRgbTo16(int a, int b, unsigned int w, unsigned int h,
                       unsigned char *src, int c, int d, D2SURF *s) {
  unsigned int x, y;

  for (y = 0; y < h; y++) {
    for (x = 0; x < w; x++)
      s->bits[s->pitch * y + x] =
          (unsigned short)dd_RGB(src[(y * w + x) * 3], src[(y * w + x) * 3 + 1],
                                 src[(y * w + x) * 3 + 2]);
  }
}
/* 0x478c50, 16 bit pixels of src (w x h) to rgb bytes */

void d2_Convert16ToRgb(int a, int b, unsigned int w, unsigned int h,
                       unsigned short *src, int c, int d, unsigned char *dst) {
  unsigned int x, y;

  for (y = 0; y < h; y++) {
    for (x = 0; x < w; x++)
      dd_SplitRGB(src[dd_StridePixelsVal * y + x], &dst[(y * w + x) * 3],
                  &dst[(y * w + x) * 3 + 1], &dst[(y * w + x) * 3 + 2]);
  }
}

#line 1 "D:\\develop\\Units\\d2.v1\\GFX.C"

/* 0x478cc0, creates a surface of the description desc (0x40 bytes); flags 1: depth of the screen, 2: a DirectDraw
   surface, 4: wraps an existing one, 8: system memory */
D2SURF *d2_MakeSurface(D2SURF *desc, int flags) {
  LPDIRECTDRAWSURFACE4 dd_DDSOne;
  DDCOLORKEY ck;
  DDSURFACEDESC2 ddsd;
  DDSURFACEDESC2 sd;
  D2SURF *s;

  ck.dwColorSpaceLowValue = 0;
  ck.dwColorSpaceHighValue = 0;
  s = (D2SURF *)mem_Alloc(0x40, "gfx:gfx_CreateSurface:s");
  if (s == 0)
    return 0;
  *s = *desc;
  if (flags & 4)
    s->external = 1;
  if (flags & 1)
    s->bpp = dd_BitPlanes;
  if (s->DDSurface == 0) {
    if (s->external == 0) {
      if (!(flags & 2)) {
        s->rowbytes = (s->bpp >> 3) * s->w;
        s->bits = (unsigned short *)mem_Alloc(s->h * s->rowbytes,
                                              "gfx:gfx_CreateSurface:s->data");
      }
    }
  }
  if (s->external != 0 && s->DDSurface != 0) {
    sd.dwSize = 0x7c;
    s->DDSurface->lpVtbl->GetSurfaceDesc(s->DDSurface, &sd);
    s->h = sd.dwHeight;
    s->w = sd.dwWidth;
    s->bpp = (unsigned char)sd.ddpfPixelFormat.dwRGBBitCount;
    s->rowbytes = sd.lPitch;
    s->bits = 0;
  }
  if ((flags & 2) && s->external == 0) {
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = 0x7c;
    if (flags & 1) {
      dd_BackBuffer->lpVtbl->GetSurfaceDesc(dd_BackBuffer, &ddsd);
      ddsd.dwFlags = 0x1007;
      if ((signed char)flags & 8)
        ddsd.ddsCaps.dwCaps = 0x840;
      else
        ddsd.ddsCaps.dwCaps = 0x40;
      ddsd.dwHeight = s->h;
      ddsd.dwWidth = s->w;
    } else {
      ddsd.dwFlags = 0x1007;
      if ((signed char)flags & 8)
        ddsd.ddsCaps.dwCaps = 0x840;
      else
        ddsd.ddsCaps.dwCaps = 0x40;
      ddsd.dwHeight = s->h;
      ddsd.dwWidth = s->w;
      ddsd.ddpfPixelFormat.dwSize = 0x20;
      switch (s->bpp) {
      case 8:
        ddsd.ddpfPixelFormat.dwFlags = 0x60;
        break;
      case 0xf:
        ddsd.ddpfPixelFormat.dwFlags = 0x40;
        ddsd.ddpfPixelFormat.dwRBitMask = 0x7c00;
        ddsd.ddpfPixelFormat.dwGBitMask = 0x3e0;
        ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
        ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
        break;
      case 0x10:
        ddsd.ddpfPixelFormat.dwFlags = 0x40;
        ddsd.ddpfPixelFormat.dwRBitMask = 0xf800;
        ddsd.ddpfPixelFormat.dwGBitMask = 0x7e0;
        ddsd.ddpfPixelFormat.dwBBitMask = 0x1f;
        ddsd.ddpfPixelFormat.dwRGBAlphaBitMask = 0;
        break;
      }
      ddsd.ddpfPixelFormat.dwRGBBitCount = s->bpp;
    }
    /* clang-format off */
#line 1087
    D3DCHECK(dd_DD->lpVtbl->CreateSurface( dd_DD, &ddsd, &dd_DDSOne, NULL ));
    /* clang-format on */
    dd_SetSurfaceName(dd_DDSOne, "gfx_CreateSurface", 0);
    s->DDSurface = dd_DDSOne;
    dd_DDSOne->lpVtbl->SetColorKey(dd_DDSOne, 8, &ck);
    if (dd_DDSOne == 0) {
      mem_Free(s);
      return 0;
    }
    sd.dwSize = 0x7c;
    s->DDSurface->lpVtbl->GetSurfaceDesc(s->DDSurface, &sd);
    s->h = sd.dwHeight;
    s->w = sd.dwWidth;
    s->bpp = (unsigned char)sd.ddpfPixelFormat.dwRGBBitCount;
    s->rowbytes = sd.lPitch;
  }
  s->left = 0;
  s->pitch = s->rowbytes / (s->bpp >> 3);
  s->right = desc->w;
  s->top = 0;
  s->bottom = desc->h;
  return s;
}
/* 0x478fc0, frees a surface */

int d2_FreeSurface(D2SURF *s) {
  if (s == 0)
    return 0;
  if (s->locked != 0)
    d2_UnlockSurface(s);
  if (s->external == 0) {
    if (s->bits != 0) {
      mem_Free(s->bits);
      s->bits = 0;
    }
    if (s->DDSurface != 0)
      dd_ReleaseSurface(s->DDSurface);
  }
  mem_Free(s);
  return 1;
}
/* 0x479020, locks a surface: its pixels are at bits */

int d2_LockSurface(D2SURF *s) {
  DDSURFACEDESC2 ddsd;

  if (s == 0)
    return 0;
  if (s->locked != 0)
    return 1;
  if (s->DDSurface != 0) {
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = 0x7c;
    if (ddvesa_Mode_val == 3) {
      /* clang-format off */
#line 1178
      D3DCHECK(s->DDSurface->lpVtbl->Lock( s->DDSurface, NULL, &ddsd, DDLOCK_WAIT, NULL ));
      /* clang-format on */
    } else {
      /* clang-format off */
#line 1180
      D3DCHECK(s->DDSurface->lpVtbl->Lock( s->DDSurface, NULL, &ddsd, DDLOCK_WAIT | DDLOCK_NOSYSLOCK, NULL ));
      /* clang-format on */
    }
    s->bits = (unsigned short *)ddsd.lpSurface;
  }
  s->locked = 1;
  return 1;
}
/* 0x4790e0, unlocks a surface */

int d2_UnlockSurface(D2SURF *s) {
  if (s->locked == 0)
    return 0;
  if (s->DDSurface != 0) {
    dd_UnlockSurface(s->DDSurface);
    s->bits = 0;
  }
  s->locked = 0;
  return 1;
}
/* 0x479120, fills desc with the description of the DirectDraw surface of s */

int d2_GetSurfaceDesc(D2SURF *s, DDSURFACEDESC2 *desc) {
  if (s->DDSurface == 0)
    return 0;
  desc->dwSize = 0x7c;
  return s->DDSurface->lpVtbl->GetSurfaceDesc(s->DDSurface, desc) == 0;
}
/* 0x479150, copies the part (sx, sy, w, h) of src to (x, y) of dst, clipped to both; mode 1: with the colour key */

int d2_BlitPartMode(int sx, int sy, int w, int h, D2SURF *src, int x, int y,
                    D2SURF *dst, unsigned char mode) {
  RECT rs, rd;
  int so, d, i, srcLocked, dstLocked, n, bf;
  unsigned int len;
  unsigned int *ps, *pd;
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
  /* @original: the empty-rectangle test stands twice, nested (VC6 drops the inner one, but
     its references to h and w put src->bytes before so in the copy loops' sums) */
  if (h <= 0 || w <= 0) {
    if (h <= 0 || w <= 0)
      return 0;
  }
  so = (src->bpp >> 3) * sx + src->rowbytes * sy;
  d = (dst->bpp >> 3) * x + dst->rowbytes * y;
  dstLocked = dst->locked;
  srcLocked = src->locked;
#ifdef REA_FRAME_DUMP
  if (w > 300)
    REA_DUMP_TRACE((rd_f,
                    "%u BlitPart %dx%d from %d,%d to %d,%d srcbpp=%d dstbpp=%d "
                    "dd=%d,%d manual=%d,%d mode=%d\n",
                    GetTickCount(), w, h, sx, sy, x, y, src->bpp, dst->bpp,
                    src->DDSurface != 0, dst->DDSurface != 0, src->manualBlit,
                    dst->manualBlit, mode));
#endif
  if (dst->DDSurface == 0 || src->DDSurface == 0 || dst->manualBlit != 0 ||
      src->manualBlit != 0) {
    d2_LockSurface(dst);
    d2_LockSurface(src);
    {
      for (i = 0; i < h; i++) {
        len = (src->bpp >> 3) * w;
        bs = src->bytes + src->rowbytes * i + so;
        bd = dst->bytes + dst->rowbytes * i + d;
        memcpy(bd, bs, len);
      }
    }
  } else {
    if (dstLocked != 0)
      d2_UnlockSurface(dst);
    if (src->locked != 0)
      d2_UnlockSurface(src);
    rs.top = sy;
    rs.bottom = sy + h;
    rs.left = sx;
    rs.right = sx + w;
    rd.right = w + x;
    rd.bottom = h + y;
    rd.left = x;
    rd.top = y;
    bf = DDBLT_WAIT;
    if (mode & 1)
      bf = DDBLT_WAIT | DDBLT_KEYSRC;
    if (dst->DDSurface->lpVtbl->Blt(dst->DDSurface, &rd, src->DDSurface, &rs,
                                    bf, 0) != 0)
      return 0;
    if (d3d_hr_ayu7 == 0x80004001) {
      dst->manualBlit = 1;
      src->manualBlit = 1;
      d2_LockSurface(dst);
      d2_LockSurface(src);
      {
        for (i = 0; i < h; i++) {
          len = (src->bpp >> 3) * w;
          bs = src->bytes + src->rowbytes * i + so;
          bd = dst->bytes + dst->rowbytes * i + d;
          memcpy(bd, bs, len);
        }
      }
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
/* 0x479480, d2_BlitPartMode without the colour key */

void d2_BlitPart(int sx, int sy, int w, int h, D2SURF *src, int x, int y,
                 D2SURF *dst) {
  d2_BlitPartMode(sx, sy, w, h, src, x, y, dst, 0);
}
/* 0x4794c0, blits the part (sx, sy, w, h) of the surface src to (x, y) of the DirectDraw surface dst */

int d2_BlitPartToDD(int sx, int sy, int w, int h, D2SURF *src, int x, int y,
                    LPDIRECTDRAWSURFACE4 dst) {
  RECT rs, rd;
  int locked;

  if (sy < 0) {
    h = h + sy;
    sy = 0;
  }
  if (sx < 0) {
    w = w + sx;
    sx = 0;
  }
  if (x < 0) {
    sx = sx - x;
    w = w + x;
    x = 0;
  }
  if (y < 0) {
    sy = sy - y;
    h = h + y;
    y = 0;
  }
  if (h + sy > src->bottom)
    h = src->bottom - sy;
  if (sx + w > src->right)
    w = src->right - sx;
  if (h != 0 && w != 0) {
    locked = src->locked;
    if (src->DDSurface != 0 && src->manualBlit == 0) {
      if (locked != 0)
        d2_UnlockSurface(src);
      rs.left = sx;
      rs.top = sy;
      rs.bottom = sy + h;
      rs.right = sx + w;
      rd.left = x;
      rd.top = y;
      rd.right = x + w;
      rd.bottom = y + h;
      if (dst->lpVtbl->Blt(dst, &rd, src->DDSurface, &rs, DDBLT_WAIT, 0) != 0)
        return 0;
    }
    if (locked != 0) {
      d2_LockSurface(src);
      return 1;
    }
    d2_UnlockSurface(src);
    return 1;
  }
  return 0;
}
/* 0x479610, blits the part (sx, sy, w, h) of the DirectDraw surface img to (x, y) of the surface surf, clipped to
   the surface edges; 1 on success, 0 when the clip leaves nothing or img is NULL (the reverse of
   d2_BlitPartToDD, the d2.c texture upload calls it) */

int d2_BlitPartFromDD(int sx, int sy, int w, int h, LPDIRECTDRAWSURFACE4 img,
                      int x, int y, D2SURF *surf) {
  RECT src, dst;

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
  if (h != 0 && w != 0) {
    if (img != 0) {
      src.left = sx;
      src.top = sy;
      dst.top = y;
      src.bottom = sy + h;
      src.right = sx + w;
      dst.left = x;
      dst.bottom = y + h;
      dst.right = x + w;
      surf->DDSurface->lpVtbl->Blt(surf->DDSurface, &dst, img, &src, DDBLT_WAIT,
                                   0);
    }
    return 1;
  }
  return 0;
}
/* 0x4796c0, clears the pixels of surf to black: a memset for a system memory surface, a colour fill Blt for a
   DirectDraw one; returns 1 (0 only for a NULL surf) */

int d2_ClearSurface(D2SURF *surf) {
  int locked;
  DDBLTFX fx;

  if (surf == 0)
    return 0;
  locked = surf->locked;
  if (surf->DDSurface == 0) {
    if (locked != 0)
      d2_LockSurface(surf);
    memset(surf->bits, 0, surf->rowbytes * surf->h);
  } else {
    if (locked != 0)
      d2_UnlockSurface(surf);
    memset(&fx, 0, sizeof(fx));
    fx.dwFillColor = 0;
    fx.dwSize = 100;
    surf->DDSurface->lpVtbl->Blt(surf->DDSurface, 0, 0, 0,
                                 DDBLT_COLORFILL | DDBLT_WAIT, &fx);
  }
  if (locked != 0) {
    d2_LockSurface(surf);
    return 1;
  }
  d2_UnlockSurface(surf);
  return 1;
}
/* 0x479780, makes a copy of a surface: the same description and make flags, the whole source image blitted over;
   returns the new surface */

D2SURF *d2_CopySurface(D2SURF *surf) {
  D2SURF desc;
  D2SURF *ns;

  desc = *surf;
  desc.DDSurface = 0;
  desc.bits = 0;
  ns = d2_MakeSurface(&desc, surf->makeFlags);
  d2_BlitPart(0, 0, ns->w, ns->h, surf, 0, 0, ns);
  return ns;
}
/* 0x4797d0, clears the rectangle (x, y, w, h) of surf to black, clipped to the surface's width / height: a colour
   fill Blt for a DirectDraw surface, while a system memory surface is cleared whole (the rectangle is ignored);
   returns 1 (0 only for a NULL surf) */

int d2_ClearRect(int x, int y, int w, int h, D2SURF *surf) {
  int locked;
  int l;
  RECT r;
  DDBLTFX fx;

  if (surf == 0)
    return 0;
  locked = surf->locked;
  if (locked != 0)
    d2_UnlockSurface(surf);
  if (surf->DDSurface == 0) {
    memset(surf->bits, 0, surf->rowbytes * surf->h);
  } else {
    if (x < surf->left)
      x = surf->left;
    r.left = x;
    l = x;
    r.top = y;
    r.right = l + w;
    r.bottom = y + h;
    if (r.right > surf->w - 1)
      r.right = surf->w;
    if (r.bottom > surf->h - 1)
      r.bottom = surf->h;
    if (l < surf->w && y < surf->h) {
      memset(&fx, 0, sizeof(fx));
      fx.dwFillColor = 0;
      fx.dwSize = 100;
      surf->DDSurface->lpVtbl->Blt(surf->DDSurface, &r, 0, 0,
                                   DDBLT_COLORFILL | DDBLT_WAIT, &fx);
    }
  }
  if (locked != 0) {
    d2_LockSurface(surf);
    return 1;
  }
  d2_UnlockSurface(surf);
  return 1;
}
/* 0x4798f0, reads the colour of the pixel (x, y) of surf into rgb[0..2] (r, g, b): a 15 / 16 bpp pixel through
   dd_SplitRGB, the 3 bytes for 24 bpp; for 32 bpp r / g / b are the low bytes of the pixel's dword and of the
   next two dwords (the original indexes the dword array like the 3-byte case); any other depth leaves rgb
   untouched by the switch (it gets the caller's stack bytes) */

void d2_GetPixelColour(int x, int y, D2SURF *surf, unsigned char *rgb) {
  unsigned char r, g, b;
  unsigned int bytes = surf->bpp >> 3;

  switch (surf->bpp) {
  case 0xf:
  case 0x10:
    dd_SplitRGB(surf->bits[surf->pitch * y + x], &r, &g, &b);
    break;
  case 0x18:
    r = surf->bytes[(surf->pitch * y + x) * bytes];
    g = surf->bytes[(surf->pitch * y + x) * bytes + 1];
    b = surf->bytes[(surf->pitch * y + x) * bytes + 2];
    break;
  case 0x20:
    r = (unsigned char)((DWORD *)surf->bits)[surf->pitch * y + x];
    g = (unsigned char)((DWORD *)surf->bits)[surf->pitch * y + x + 1];
    b = (unsigned char)((DWORD *)surf->bits)[surf->pitch * y + x + 2];
    break;
  }
  rgb[0] = r;
  rgb[1] = g;
  rgb[2] = b;
}
/* 0x4799e0, plots the pixel (x, y) of surf in the colour (r, g, b) at the surface's depth (8 bpp: the grey
   average; 15 / 16 bpp: dd_RGB; 24 bpp: 3 bytes; 32 bpp: a dword), clipped to the surface's clip rectangle;
   1 if plotted, 0 when outside the clip or surf is NULL (the pen d2_Plot and the outline below use it) */

int d2_PutPixelRGB(int x, int y, unsigned char r, unsigned char g,
                   unsigned char b, D2SURF *surf) {
  unsigned char bpp;
  DWORD c;

  if (surf != 0 && x >= surf->left && x < surf->right && y >= surf->top &&
      y < surf->bottom) {
    bpp = surf->bpp >> 3;
    c = dd_RGB((unsigned char)r, (unsigned char)g, (unsigned char)b);
    switch (surf->bpp) {
    case 8:
      surf->bytes[surf->pitch * y + x] =
          (unsigned char)((int)((r & 0xff) + (g & 0xff) + (b & 0xff)) / 3);
      break;
    case 0xf:
    case 0x10:
      ((unsigned short *)surf->bits)[surf->pitch * y + x] = (unsigned short)c;
      break;
    case 0x18:
      x = bpp * x;
      surf->bytes[surf->pitch * y + x] = (unsigned char)r;
      surf->bytes[surf->pitch * y + x + 1] = (unsigned char)g;
      surf->bytes[surf->pitch * y + x + 2] = (unsigned char)b;
      break;
    case 0x20:
      ((DWORD *)surf->bits)[surf->pitch * y + x] = c;
    }
    return 1;
  }
  return 0;
}
/* 0x479b60, plots a 16 bit pixel */

int d2_PutPixel(int x, int y, unsigned short color, D2SURF *surf) {
  ((unsigned short *)surf->bits)[surf->pitch * y + x] = color;
  return 1;
}
/* 0x479b90, the same, clipped */

int d2_PutPixelClipped(int x, int y, unsigned short color, D2SURF *surf) {
  if (x >= 0 && x < surf->w && y >= 0 && y < surf->h && x >= surf->left &&
      x < surf->right && y >= surf->top && y < surf->bottom) {
    ((unsigned short *)surf->bits)[surf->pitch * y + x] = color;
    return 1;
  }
  return 0;
}
/* 0x479bf0, draws the outline of the w x h rectangle at (x, y) in the colour (r, g, b): the left / right columns,
   then the top / bottom rows, pixel by pixel through d2_PutPixelRGB; nothing at all when the blue byte is 0 or
   h < 1 (the d2.c window border with 0xff, 0xff, 0xff comes through here)
   */

void d2_DrawRectOutline(int x, int y, int w, int h, unsigned char r,
                        unsigned char g, unsigned char b, D2SURF *surf) {
  int i, j;

  if (b >= 1 && h >= 1) {
    for (i = 0; i < h; i++) {
      d2_PutPixelRGB(x, y + i, r, g, b, surf);
      d2_PutPixelRGB(x - 1 + w, y + i, r, g, b, surf);
    }
    for (i = 0; i < w; i++) {
      d2_PutPixelRGB(x + i, y, r, g, b, surf);
      d2_PutPixelRGB(x + i, y - 1 + h, r, g, b, surf);
    }
  }
}
/* 0x479cd0, sets the clip rectangle of surf to the w x h rectangle at (x, y): left / top / right / bottom (the
   same rectangle d2_SetClipRect sets on the screen globals); a NULL surf is ignored */

void d2_SetSurfaceClip(int x, int y, int w, int h, D2SURF *surf) {
  if (surf != 0) {
    surf->left = x;
    surf->top = y;
    surf->right = x + w;
    surf->bottom = y + h;
  }
}
