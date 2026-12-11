/* d3_d3d (GildeGold_TL.exe) -- the TL's d3_d3d.c, tl:0x42ffc0..0x430660 (between d3_anim and d3_scene, which is
   our split of the same file): the Direct3D 8 render states, viewport / projection and texture creation. The exe's
   Direct3D 6 device setup (d3d_Init, d3d_CreateDevice, the format enumeration, d3d_Clear, the vertex buffer,
   d3d_Exit) is not here: the TL's d8_vesa holds its device (notes/build-reasons.md, Target tl, units). No call is
   checked (no D3DCHECK in the image's code). Names are the exe's for the same roles, else ours. */
/* clang-format off */
#line 1 "D:\\develop\\Units\\d3\\d3_d3d.c"
/* clang-format on */
#include <stdio.h>
#include <windows.h>
#include "d8_vesa.h"
#include "d3.h"
#include "mem.h"
#include "vfs.h"

/* d3_d3d.h's D3_COPY_AT (that header needs <d3d.h>) */
/* Same with both operands named directly in the asm. */
/* clang-format off */
#define D3_COPY_AT(dvar, svar, size) {                              \
    int _cn = (size);                                               \
    __asm mov edi, dvar                                             \
    __asm mov esi, svar                                             \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle D3_COPY_LABEL(__LINE__)                               \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm D3_COPY_LABEL(__LINE__): add ecx, ebx                     \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* the TL's render options, 8 bytes (d3d_SetConfig copies 8 into d3d_Cfg); the exe's first byte (bit 1: bilinear
   filtering, the one bit read here) */
typedef struct D3DCONFIG {
  unsigned char antialias : 1;
  unsigned char filter : 1;
  unsigned char dither : 1;
  unsigned char perspective : 1;
  unsigned char subpixel : 1;
  unsigned char unk5 : 1;
  unsigned char mirrors : 1;
  unsigned char unk7 : 1;
  unsigned char shadows : 3;
  char pad02[2];
  int fillmode; /* 0x04 */
} D3DCONFIG;

DWORD d3d_MinMipSize = 4; /* tl:0x624eec, the exe's datum; no instruction of the TL reads it */
float d3d_ViewW = -1.0f;  /* tl:0x624ef0, the last viewport set, -1 = none */
float d3d_ViewH = -1.0f;  /* tl:0x624ef4 */
float d3d_ViewX = -1.0f;  /* tl:0x624ef8 */
float d3d_ViewY = -1.0f;  /* tl:0x624efc */
float d3d_Near = -1.0f;   /* tl:0x624f00, the last projection set */
float d3d_Far = -1.0f;    /* tl:0x624f04 */
float d3d_Fov = -1.0f;    /* tl:0x624f08 */
float d3d_Aspect = -1.0f; /* tl:0x624f0c */
unsigned char d3d_zbuffer = 1; /* tl:0x624f10, z buffer on (d3_BeginScene) */
int d3d_UnreadBss[2] = {0};    /* tl:0x661310, as the exe's: no instruction refers to it */
unsigned char d3_MipSkip = 0;  /* tl:0x661318 */
char d3d_ZEnabled = 0;         /* tl:0x661319, w buffer on (d3d_SetWBuffer) */
unsigned char d3d_balpha = 0;  /* tl:0x66131a */
unsigned char d3d_glow = 0;    /* tl:0x66131b */
unsigned char d3d_colorkey = 0; /* tl:0x66131c */
unsigned char d3d_fog = 0;      /* tl:0x66131d */
unsigned char d3d_TwoSided = 0; /* tl:0x66131e, culling off (d3_SetBlendState) */
unsigned char d3d_EnvMap = 0;   /* tl:0x66131f, the reflection texture coordinates on (d3_SetBlendState) */
unsigned char d3d_Mirrored = 0; /* tl:0x661320, the mirrored draw (d3_mir) culls the other way */
unsigned char d3d_Filter = 0;   /* tl:0x661321, the filtering set last (d3d_SetConfig) */
D3DCONFIG d3d_Cfg;           /* tl:0xff7ad0 */
float d3d_MatAlpha;          /* tl:0xff7ad8, the material set last (d3_SetBlendState) */
DWORD d3d_MatColour;         /* tl:0xff7adc */
D3DVIEWPORT8 d3d_Viewport;   /* tl:0xff7ae0 */
D3DXMATRIX d3d_Projection;   /* tl:0xff7b00 */
unsigned char d3d_MatFlags;  /* tl:0xff7b40 */

/* tl:0x42ffc0, sets the fixed render and texture-stage states, the filtering of c (or the one set before when c is
   0) and the texture transform that maps camera-space reflections into the texture; keeps c */

void d3d_SetConfig(D3DCONFIG *c) {
  float f;
  D3DXMATRIX m;

  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_LOCALVIEWER, FALSE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DITHERENABLE, TRUE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_COLORVERTEX, FALSE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSPRITEENABLE, TRUE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSCALEENABLE, TRUE);
  f = 0.0f;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSCALE_A, *(DWORD *)&f);
  f = 0.0f;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSCALE_B, *(DWORD *)&f);
  f = 1.0f;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSCALE_C, *(DWORD *)&f);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_RANGEFOGENABLE, TRUE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHAFUNC, D3DCMP_GREATER);
  if (c && c->filter || d3d_Filter) {
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MIPFILTER, D3DTEXF_LINEAR);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MINFILTER, D3DTEXF_ANISOTROPIC);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MAXANISOTROPY, d8_D3DCaps.MaxAnisotropy);
  } else {
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MAGFILTER, D3DTEXF_LINEAR);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MIPFILTER, D3DTEXF_POINT);
    d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_MINFILTER, D3DTEXF_LINEAR);
  }
  if (c)
    d3d_Filter = c->filter;
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHABLENDENABLE, FALSE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_ZERO);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_ONE);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHATESTENABLE, FALSE);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_TEXCOORDINDEX, 0);
  d8_Device->lpVtbl->SetTextureStageState(d8_Device, 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
  d3d_balpha = 0;
  d3d_glow = 0;
  d3d_colorkey = 0;
  d3d_fog = 0;
  d3d_EnvMap = 0;
  m._11 = 0.5f;
  m._12 = 0.0f;
  m._13 = 0.0f;
  m._14 = 0.0f;
  m._21 = 0.0f;
  m._22 = 0.5f;
  m._23 = 0.0f;
  m._24 = 0.0f;
  m._31 = 0.0f;
  m._32 = 0.0f;
  m._33 = 1.0f;
  m._34 = 0.0f;
  m._41 = 0.5f;
  m._42 = 0.5f;
  m._43 = 0.0f;
  m._44 = 1.0f;
  d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_TEXTURE0, &m);
  if (c)
    D3_COPY_AT(offset d3d_Cfg, c, sizeof(D3DCONFIG));
}
/* tl:0x430310, sets the viewport (w x h at x, y) and the projection (field of view, aspect, near and far plane);
   both are cached */

void d3d_SetViewport(float fov, float aspect, float w, float h, float x, float y, float zn, float zf) {
  LPDIRECT3DDEVICE8 dev = d8_Device;

  if (dev) {
    if (w != d3d_ViewW || h != d3d_ViewH || x != d3d_ViewX || y != d3d_ViewY) {
      d3d_Viewport.Width = (DWORD)w;
      d3d_Viewport.Height = (DWORD)h;
      d3d_Viewport.MinZ = 0.0f;
      d3d_Viewport.MaxZ = 1.0f;
      d3d_Viewport.X = (DWORD)x;
      d3d_Viewport.Y = (DWORD)y;
      dev->lpVtbl->SetViewport(dev, &d3d_Viewport);
      d3d_ViewW = w;
      d3d_ViewH = h;
      d3d_ViewX = x;
      d3d_ViewY = y;
    }
    if (fov != d3d_Fov || aspect != d3d_Aspect || zn != d3d_Near || zf != d3d_Far) {
      D3DXMatrixPerspectiveFovLH(&d3d_Projection, fov, aspect, zn, zf);
      d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_PROJECTION, &d3d_Projection);
      d3d_Near = zn;
      d3d_Far = zf;
      d3d_Aspect = aspect;
      d3d_Fov = fov;
    }
  }
}
/* tl:0x430490, switches between z buffer and w buffer where the device has one */

void d3d_SetWBuffer(char w) {
  if (d8_Device && (d8_D3DCaps.RasterCaps & D3DPRASTERCAPS_WBUFFER) && w != d3d_ZEnabled) {
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, w ? D3DZB_USEW : D3DZB_TRUE);
    d3d_ZEnabled = w;
  }
}
/* tl:0x4304d0, fills the mip levels of a texture from its first (missing from our link until the TL's caller in d3s,
   tl:0x44e391, is written: the exe's d3s.c passes a DirectDraw surface) */

HRESULT d3d_BuildMipmaps(LPDIRECT3DTEXTURE8 tex) {
  return D3DXFilterTexture((LPDIRECT3DBASETEXTURE8)tex, NULL, D3DX_DEFAULT, D3DX_DEFAULT);
}
/* tl:0x4304f0, loads an image file into *tex (released first) at w x h (smaller by d3_MipSkip), mips levels, the
   format given, black transparent; w * h * 4 + 0x1036 bytes are read */

void d3d_LoadTexture(char *name, D3DFORMAT format, LPDIRECT3DTEXTURE8 *tex, int mips, unsigned int w,
                     unsigned int h) {
  char msg[0x100];
  VFSFILE *f;
  unsigned int n;
  int size;
  void *buf;

  if (*tex) {
    d8_RefCount = (*tex)->lpVtbl->Release(*tex);
    *tex = 0;
  }
  size = w * h * 4 + 0x1036;
  buf = mem_Alloc(size, "d3d:LoadTexture");
  f = vfs_Tfopen(name, "rb", vfs_Root);
  if (f) {
    n = vfs_fread(buf, size, 1, f);
    if ((int)n >= size) {
      sprintf(msg, "Memory size estimate for \"%s\" is too small!", name);
      err_Message(msg);
    }
    vfs_fclose(f);
  }
  w >>= d3_MipSkip;
  h >>= d3_MipSkip;
  D3DXCreateTextureFromFileInMemoryEx(d8_Device, buf, n, w, h, (unsigned char)mips, 0, format, D3DPOOL_MANAGED,
                                      D3DX_DEFAULT, D3DX_DEFAULT, 0xff000000, NULL, NULL, tex);
  mem_Free(buf);
}
/* tl:0x430610, creates *tex (released first): size x size, mips + 1 levels, managed unless a render target */

void d3d_CreateTexture(unsigned int size, D3DFORMAT format, DWORD usage, LPDIRECT3DTEXTURE8 *tex,
                       unsigned char mips) {
  if (*tex) {
    d8_RefCount = (*tex)->lpVtbl->Release(*tex);
    *tex = 0;
  }
  D3DXCreateTexture(d8_Device, size, size, mips + 1, usage, format, !(usage & D3DUSAGE_RENDERTARGET), tex);
}
