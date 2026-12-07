/* dd_color: the functions 0x0041e670..0x0041ebc0 of the original, split from dd_vesa
   unit 0x0041e670..0x0041ebc0, named by guess; boundaries in decl/text.dcl */
#line 1 "D:\\develop\\Units\\dd_vesa\\Dd_vesa.c"
/* dd_vesa.c -- D:\develop\Units\dd_vesa\Dd_vesa.c (leaked assert path), the DirectDraw display layer:
   driver and device enumeration (with a selection dialog from d3_resource.dll), mode setup in a window,
   fullscreen or through GDI, locking, clearing, flipping and pixel format helpers.
   Extent in GildeGold.exe: 0x41bdd0..0x41ebc0. Functions are kept in their original order. Names are ours
   unless quoted in dd_vesa.h.
   @named_by leaked
   @boundary plausible */
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include "d3.h"
#include "dd_vesa.h"
#include "dd_color.h"
#ifdef REA_FRAME_DUMP
#include "rea_dump.h" /* debug build: REA_DUMP_TRIGGER / REA_DUMP_BACKBUFFER */

#endif
#include "data_views.h"
#include "ahm.h"
#include "di_input.h"
#include "err.h"
#include "mem.h"
#include "txt.h"

/* full rebuild: the symbols whose original addresses the code above spells literally */

/* 0x418ce0..0x41bdd0: unk_418ce0.c until layout 2026-10-22 (character to key code table, DirectDraw / Direct3D
   error text); joined: the .data block starts with dd_vesa's -1 at 0x5f3c48, then d3d_Error's texts, then the
   Dd_vesa.c path 0x5f65e0 (one block). */

/* dcp unit split: the declarations of dd_vesa before the moved functions */
__inline char dd_CpuHasMMX(void) {
    __asm {
        pushfd
        pop ecx
        mov eax, ecx
        xor eax, 0x200000
        push eax
        popfd
        pushfd
        pop eax
        xor eax, ecx
        test eax, 0x200000
        mov eax, 0
        je nocpuid
        inc eax
        cpuid
        test edx, 0x800000
        setne al
    nocpuid:
    }
}

/* dcp unit split: the definitions of dd_vesa the functions of dd_color use */
extern long d3d_hr_ayu7;

/* 0x41e670, packs r/g/b into the current display's pixel format */

DWORD dd_RGB(unsigned char r, unsigned char g, unsigned char b) {
  return (r >> dd_RLoss_apu7 << dd_ShiftR) | (g >> dd_GLoss_abi2 << dd_bGShift) |
         (b >> ddv_BLoss << dd_bShiftB);
}
/* 0x41e6d0, splits the packed color c into r / g / b through the pixel format's shifts and losses
   (dd_ShiftR / dd_bGShift / dd_bShiftB, dd_RLoss_apu7 / dd_GLoss_abi2 / ddv_BLoss) */

void dd_SplitRGB(DWORD c, unsigned char *r, unsigned char *g,
                 unsigned char *b) {
  *r = (unsigned char)(c >> dd_ShiftR) << dd_RLoss_apu7;
  *g = (unsigned char)(c >> dd_bGShift) << dd_GLoss_abi2;
  *b = (unsigned char)(c >> dd_bShiftB) << ddv_BLoss;
}
/* 0x41e720, releases the surface (ddvesa_RefCount = the Release result, the last one is the ComRefCount) */

void dd_ReleaseSurface(LPDIRECTDRAWSURFACE4 surf) {
  if (surf)
    ddvesa_RefCount = surf->lpVtbl->Release(surf);
}
/* 0x41e740, unlocks the surface, nothing when surf is NULL */

void dd_UnlockSurface(LPDIRECTDRAWSURFACE4 surf) {
  if (surf)
    surf->lpVtbl->Unlock(surf, NULL);
}
/* 0x41e760, Bresenham into the locked 16-bit dd_lpSurface */

void dd_DrawLine16(int x0, int y0, int x1, int y1, int color) {
  int dx, dy, sx, sy, e, n, p, inc1, inc2;

  if (y0 == y1) {
    if (x1 < x0) {
      p = dd_StridePixelsVal * y0 + x1;
      n = x0 - x1;
    } else {
      p = dd_StridePixelsVal * y0 + x0;
      n = x1 - x0;
    }
    for (; n > 0; n--)
      ((unsigned short *)dd_lpSurface)[p++] = color;
  } else if (x0 == x1) {
    if (y1 < y0) {
      p = dd_StridePixelsVal * y1 + x0;
      n = y0 - y1;
    } else {
      p = dd_StridePixelsVal * y0 + x0;
      n = y1 - y0;
    }
    for (; n > 0; n--) {
      ((unsigned short *)dd_lpSurface)[p] = color;
      p += dd_StridePixelsVal;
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
    ((unsigned short *)dd_lpSurface)[dd_StridePixelsVal * y0 + x0] = color;
    if (dx > dy) {
      inc2 = 2 * (dy - dx);
      inc1 = 2 * dy;
      e = inc1 - dx;
      do {
        x0 += sx;
        if (e >= 0) {
          y0 += sy;
          e += inc2;
        } else
          e += inc1;
        ((unsigned short *)dd_lpSurface)[dd_StridePixelsVal * y0 + x0] = color;
      } while (x0 != x1);
    } else {
      inc2 = 2 * (dx - dy);
      inc1 = 2 * dx;
      e = inc1 - dy;
      do {
        y0 += sy;
        if (e >= 0) {
          x0 += sx;
          e += inc2;
        } else
          e += inc1;
        ((unsigned short *)dd_lpSurface)[dd_StridePixelsVal * y0 + x0] = color;
      } while (y0 != y1);
    }
  }
}
/* 0x41e8f0, draws a line (0x41e760) into the drawing surface when the lock succeeds */

void dd_Line(int x0, int y0, int x1, int y1, int color) {
  if (dd_Lock()) {
    dd_DrawLine16(x0, y0, x1, y1, color);
    dd_Unlock();
  }
}
/* 0x41e920, shift and lost bits of each channel of a pixel format */

void dd_GetMaskShifts(DWORD rmask, DWORD gmask, DWORD bmask,
                      unsigned char *rloss, unsigned char *rshift,
                      unsigned char *gloss, unsigned char *gshift,
                      unsigned char *bloss, unsigned char *bshift) {
  unsigned char bs = 0, gs = 0, rs = 0;
  unsigned char rb, gb, bb;
  int i;

  for (i = 32; i; i--) {
    if (!(rmask & 1)) {
      rmask >>= 1;
      rs++;
    }
    if (!(gmask & 1)) {
      gmask >>= 1;
      gs++;
    }
    if (!(bmask & 1)) {
      bmask >>= 1;
      bs++;
    }
  }
  rb = gb = bb = 0;
  for (i = 32; i; i--) {
    if ((rmask & 1) == 1) {
      rmask >>= 1;
      rb++;
    }
    if ((gmask & 1) == 1) {
      gmask >>= 1;
      gb++;
    }
    if ((bmask & 1) == 1) {
      bmask >>= 1;
      bb++;
    }
  }
  *rloss = 8 - rb;
  *gloss = 8 - gb;
  *bloss = 8 - bb;
  *rshift = rs;
  *gshift = gs;
  *bshift = bs;
}
/* 0x41ea20, three 256-entry tables mapping 8-bit channel values to pixel bits */

void dd_MakeColorTables(DWORD rmask, DWORD gmask, DWORD bmask, DWORD *tab) {
  unsigned char rl, rs, gl, gs, bl, bs;
  DWORD i;

  dd_GetMaskShifts(rmask, gmask, bmask, &rl, &rs, &gl, &gs, &bl, &bs);
  for (i = 0; i < 256; i++) {
    tab[i] = i >> rl << rs;
    tab[256 + i] = i >> gl << gs;
    tab[512 + i] = i >> bl << bs;
  }
}
/* 0x41eb00, tags a surface with a name for debugging */

char dd_SetSurfaceName(LPDIRECTDRAWSURFACE4 surf, char *data, char unk) {
  GUID userdata = {0xf0eb1210,
                   0xaa9c,
                   0x4919,
                   {0x9c, 0x15, 0x65, 0x99, 0x04, 0xd9, 0x8f, 0x51}};

  if (!surf)
    return 0;
  userdata.Data4[7] += unk;
  /* clang-format off */
#line 2609
  D3DCHECK(surf->lpVtbl->SetPrivateData(surf, &userdata, (void *)data, strlen(data) + 1, 0));
  /* clang-format on */
  return d3d_hr_ayu7 == 0;
}
