/* d3_scene: the functions 0x004385a0..0x00438c30 of the original, split from d3_d3d
   unit 0x004385a0..0x00438c30, named by guess; boundaries in decl/text.dcl */
/* clang-format off */
#line 1 "D:\\develop\\Units\\d3\\d3_d3d.c"
/* d3_d3d.c -- original path D:\develop\Units\d3\d3_d3d.c
   Direct3D 6 device setup, render states, texture surfaces. Extent in GildeGold.exe (inferred, not
   proven): 0x4359f0..0x438c30; the functions before it use d3_anim.c's data, the ones after it no D3D.
   Functions are kept in their original order. Names are ours except where the D3DCHECK texts give them.
   @named_by leaked
   @boundary proven */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
/* d3.h declares these with int parameters; they take chars. */
#define d3_BeginScene d3_BeginScene_int
#define d3_SetBlendState d3_SetBlendState_int
#include "d3.h"
#undef d3_BeginScene
#undef d3_SetBlendState
#include "d3_d3d.h"
#include "d3_scene.h"
extern D3DTEXFMTCTX d3d_UsedTexFormat;
#include "surf.h"
#include "di_input.h"
#ifdef REA_FRAME_DUMP
#include "rea_dump.h"           /* debug build: REA_DUMP_TRIGGER / REA_DUMP_BACKBUFFER */
#endif
#include "data_views.h"
#include "bmp.h"
#include "d3_tools.h"
#include "dd_vesa.h"
#include "err.h"
#include "mem.h"
#include "ts_texture.h"
extern char dd_BitsR, dd_cGBits, dd_BBitsVal;  /* 0x1463570, 0x1463580, 0x1464fbd, @original why: d3d_EnumTextureFormatsCallback (byte-matched) sign-extends them (movsx) where dd_vesa.c defines and d3_engine.c reads them unsigned char; header drift, dd_vesa.h no longer declares them */
extern unsigned char d3_MipSkip;

/* dcp unit split: the definitions of d3_d3d the functions of d3_scene use */
extern struct IDirect3DDevice3 *d3d_Device;

/* 0x4385a0, d3.h: d3_BeginScene */

void d3_BeginScene(unsigned char fog, DWORD fogcol, unsigned char zbuffer) {
  /* clang-format off */
#line 1227
  D3DCHECK(d3d_Device->lpVtbl->BeginScene(d3d_Device));
  D3DCHECK(d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, NULL));
  D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAREF, 0xbf));
  D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHAFUNC, D3DCMP_GREATER));
  /* clang-format on */
  if (fog) {
    /* clang-format off */
#line 1233
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGCOLOR, fogcol));
    /* clang-format on */
  }
  /* clang-format off */
#line 1234
  D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, fog));
#line 1236
  D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZENABLE, zbuffer ? d3d_UsedCard.info.zmode : D3DZB_FALSE));
  D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, zbuffer && !d3d_balpha));
  /* clang-format on */
  d3d_zbuffer = zbuffer;
  d3d_fog = fog;
}
/* 0x438780, d3.h: d3_EndScene */

void d3_EndScene(void) {
#ifdef REA_FRAME_DUMP
  int rd_n;
#endif
  /* clang-format off */
#line 1264
  D3DCHECK(d3d_Device->lpVtbl->EndScene(d3d_Device));
/* clang-format on */
#ifdef REA_FRAME_DUMP
  /* debug build (dd_vesa.h): while dump.trigger holds a count > 0, dump the back buffer after every scene */
  REA_DUMP_TRIGGER(rd_n);
  if (rd_n > 0)
    REA_DUMP_BACKBUFFER("scene");
#endif
}
/* 0x4387b0, d3.h: d3_SetBlendState; alpha blending (balpha), additive blending (glow), color key. */

void d3_SetBlendState(unsigned char balpha, unsigned char glow,
                      unsigned char colorkey) {
  if (balpha || glow) {
    if (!d3d_balpha) {
      /* clang-format off */
#line 1285
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 16));
      /* clang-format on */
      if (d3d_zbuffer) {
        /* clang-format off */
#line 1287
        D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, FALSE));
        /* clang-format on */
      }
      /* clang-format off */
#line 1288
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, TRUE));
      /* clang-format on */
      if (d3d_UsedCard.info.stippled) {
        /* clang-format off */
#line 1290
        D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, TRUE));
        /* clang-format on */
      }
      d3d_balpha = 1;
    }
    if (glow) {
      if (!d3d_glow) {
        /* clang-format off */
#line 1295
        D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, d3d_UsedCard.info.glow_destblend));
        D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, d3d_UsedCard.info.glow_srcblend));
        /* clang-format on */
        if (d3d_fog) {
          /* clang-format off */
#line 1298
          D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, FALSE));
          /* clang-format on */
        }
        d3d_glow = 1;
      }
    } else {
      /* clang-format off */
#line 1303
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, d3d_UsedCard.info.trans_destblend));
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, d3d_UsedCard.info.trans_srcblend));
      /* clang-format on */
      if (d3d_fog) {
        /* clang-format off */
#line 1306
        D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_FOGENABLE, TRUE));
        /* clang-format on */
      }
      d3d_glow = 0;
    }
  } else if (d3d_balpha) {
    /* clang-format off */
#line 1312
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZBIAS, 0));
    /* clang-format on */
    if (d3d_zbuffer) {
      /* clang-format off */
#line 1314
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ZWRITEENABLE, TRUE));
      /* clang-format on */
    }
    /* clang-format off */
#line 1315
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHABLENDENABLE, FALSE));
    /* clang-format on */
    if (d3d_UsedCard.info.stippled) {
      /* clang-format off */
#line 1317
      D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_STIPPLEDALPHA, FALSE));
      /* clang-format on */
    }
    /* clang-format off */
#line 1318
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_DESTBLEND, D3DBLEND_ZERO));
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE));
    /* clang-format on */
    d3d_balpha = 0;
    d3d_glow = 0;
  }
  if (colorkey != d3d_colorkey) {
    /* clang-format off */
#line 1324
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_COLORKEYENABLE, colorkey));
    /* clang-format on */
    d3d_colorkey = colorkey;
  }
  if ((colorkey && !d3d_balpha) != d3d_alphatest) {
    /* clang-format off */
#line 1329
    D3DCHECK(d3d_Device->lpVtbl->SetRenderState(d3d_Device, D3DRENDERSTATE_ALPHATESTENABLE, colorkey && !d3d_balpha));
    /* clang-format on */
    d3d_alphatest = colorkey && !d3d_balpha;
  }
}
