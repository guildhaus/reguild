/* d3_scene (GildeGold_TL.exe) -- the TL's d3_BeginScene / d3_EndScene / d3_SetBlendState, tl:0x430660..0x430ae0,
   the end of the TL's d3_d3d.c (our split, as in the exe; src/tl/d3_d3d.c holds the rest): Direct3D 8 render
   states and the material of the alpha and colour drawn next (d3_SetMaterial, src/tl/d3_light.c). */
/* clang-format off */
#line 1 "D:\\develop\\Units\\d3\\d3_d3d.c"
/* clang-format on */
#include <windows.h>
#include "d8_vesa.h"
/* d3.h declares these with the exe's parameters */
#define d3_BeginScene d3_BeginScene_int
#define d3_SetBlendState d3_SetBlendState_int
#include "d3.h"
#undef d3_BeginScene
#undef d3_SetBlendState

/* dcp unit split: the definitions of d3_d3d (src/tl/d3_d3d.c) the functions of d3_scene use */
extern unsigned char d3d_zbuffer, d3d_balpha, d3d_glow, d3d_colorkey, d3d_fog, d3d_TwoSided, d3d_EnvMap,
    d3d_Mirrored, d3d_MaterialBits;
extern char d3d_ZEnabled;
extern float d3d_MatAlphaVal;
extern DWORD d3d_MatColourVal;
extern D3VECTOR4 d3_AmbientColor; /* tl:0x626494, d3_light */

void d3_SetMaterial(float alpha, D3VECTOR4 *amb, DWORD col, unsigned char glow); /* tl:0x446740, d3_light */

/* tl:0x430660, begins the scene: no texture, the full material, fog (fogcol) and the z buffer as given */

void d3_BeginScene(unsigned char fog, DWORD fogcol, unsigned char zbuffer) {
  d8_Device->lpVtbl->BeginScene(d8_Device);
  d8_Device->lpVtbl->SetTexture(d8_Device, 0, NULL);
  d3_SetMaterial(1.0f, &d3_AmbientColor, 0, 0);
  d3d_MatAlphaVal = 1.0f;
  d3d_MatColourVal = 0;
  d3d_MaterialBits = 0;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGENABLE, fog);
  if (fog)
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGCOLOR, fogcol);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE,
                                    zbuffer ? (d3d_ZEnabled ? D3DZB_USEW : D3DZB_TRUE) : D3DZB_FALSE);
  if (zbuffer) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZWRITEENABLE, zbuffer && !d3d_balpha);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZBIAS, d3d_balpha ? 16 : 0);
  }
  d3d_fog = fog;
  d3d_zbuffer = zbuffer;
}
/* tl:0x430770, ends the scene: fog off, no texture, index buffer or stream */

void d3_EndScene(void) {
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGENABLE, FALSE);
  d3d_fog = 0;
  d8_Device->lpVtbl->SetTexture(d8_Device, 0, NULL);
  d8_Device->lpVtbl->SetIndices(d8_Device, NULL, 0);
  d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, NULL, 0);
  d8_Device->lpVtbl->EndScene(d8_Device);
}
/* tl:0x4307d0, the states of what is drawn next: alpha (0xff opaque), flags bit 0 additive (glow), bit 1 the
   reflection texture coordinates, the material colour col, the colour key and two-sided drawing. The image keeps
   alpha / 255 twice, in alpha's slot (a: compared and stored) and in a frame dword of its own (tl:0x4307e5 fst
   [esp+4], passed to d3_SetMaterial): the call writes the product out again, a common subexpression VC6 gives its
   own temporary (a second variable, a = m = ... or m = a, is merged into a); d3d_MatAlphaVal is stored before
   d3d_MaterialBits (tl:0x4309b3). */

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided) {
  float a = alpha * (1.0f / 255.0f);

  if (alpha < 0xff || flags & 1) {
    if (!d3d_balpha) {
      if (d3d_zbuffer) {
        d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZBIAS, 16);
        d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZWRITEENABLE, FALSE);
      }
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHABLENDENABLE, TRUE);
      d3d_balpha = 1;
    }
    if (flags & 1 && !d3d_glow) {
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_ONE);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_ONE);
      if (d3d_fog)
        d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGENABLE, FALSE);
      d3d_glow = 1;
    } else if (!(flags & 1)) {
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
      if (d3d_fog)
        d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGENABLE, TRUE);
      d3d_glow = 0;
    }
  } else if (d3d_balpha) {
    if (d3d_zbuffer) {
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZBIAS, 0);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZWRITEENABLE, TRUE);
    }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHABLENDENABLE, FALSE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_ZERO);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_ONE);
    d3d_balpha = 0;
    d3d_glow = 0;
  }
  if (a != d3d_MatAlphaVal || col != d3d_MatColourVal) {
    d3_SetMaterial(alpha * (1.0f / 255.0f), &d3_AmbientColor, col, flags & 1);
    d3d_MatAlphaVal = a;
    d3d_MaterialBits = flags;
    d3d_MatColourVal = col;
  }
  if (colorkey != d3d_colorkey) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHATESTENABLE, colorkey);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_ALPHAOP,
                                            colorkey ? D3DTOP_MODULATE : D3DTOP_SELECTARG2);
    d3d_colorkey = colorkey;
  }
  if (colorkey)
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHAREF, d3d_balpha ? 0 : 0xbf);
  if (twosided != d3d_TwoSided) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CULLMODE,
                                      twosided ? D3DCULL_NONE : (d3d_Mirrored ? D3DCULL_CW : D3DCULL_CCW));
    d3d_TwoSided = twosided;
  }
  if (((flags >> 1) & 1) != d3d_EnvMap) {
    d3d_EnvMap = (flags >> 1) & 1;
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_TEXCOORDINDEX,
                                            d3d_EnvMap ? D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR : 0);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_TEXTURETRANSFORMFLAGS,
                                            d3d_EnvMap ? D3DTTFF_COUNT2 : D3DTTFF_DISABLE);
  }
}
