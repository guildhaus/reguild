/* d8_com.h -- the TL's (GildeGold_TL.exe) Direct3D 8 calls for units that cannot include <d3d8.h> beside the exe's
   <d3d.h> (dd_vesa.h, ts_texture.h): src/tl/d2.c, src/tl/d3_tools.c, d3_interface.c, sv.c. Tested: after the
   DirectX 6.1 <d3d.h> a <d3d8.h> is empty (its DIRECT3D_VERSION 0x0800 test fails on <d3d.h>'s), and with the
   version forced its d3d8types.h redefines _D3DVECTOR, _D3DMATRIX, the render state enums (C2011). The vtable slots are <d3d8.h>'s (IUnknown::Release 8,
   IDirect3DDevice8::GetBackBuffer 0x40, CreateVertexBuffer 0x5c, Clear 0x90, SetViewport 0xa0, SetTexture 0xf4,
   DrawPrimitive 0x118, SetVertexShader 0x130, SetStreamSource 0x14c; IDirect3DResource8 / IDirect3DVertexBuffer8's
   PreLoad 0x24, Lock 0x2c, Unlock 0x30); the calls compile as through <d3d8.h>.
   Ours: in the image these units are the TL's own sources on <d3d8.h>. */
#ifndef D8_COM_H
#define D8_COM_H
#include <windows.h>

typedef struct D8COM D8COM;
typedef struct D8COMVTBL {
  void *QueryInterface, *AddRef;
  ULONG(__stdcall *Release)(D8COM *self); /* 0x08 */
  void *slot3[13];
  HRESULT(__stdcall *GetBackBuffer)(D8COM *self, UINT n, int type, void *surf); /* 0x40 */
  void *slot17[6];
  HRESULT(__stdcall *CreateVertexBuffer)(D8COM *self, UINT length, DWORD usage, DWORD fvf, int pool,
                                         void *vb); /* 0x5c */
  void *slot24[12];
  HRESULT(__stdcall *Clear)(D8COM *self, DWORD count, const void *rects, DWORD flags, DWORD color, float z,
                            DWORD stencil); /* 0x90 */
  void *slot37[3];
  HRESULT(__stdcall *SetViewport)(D8COM *self, void *viewport); /* 0xa0 */
  void *slot41[20];
  HRESULT(__stdcall *SetTexture)(D8COM *self, DWORD stage, void *tex); /* 0xf4 */
  void *slot62[8];
  HRESULT(__stdcall *DrawPrimitive)(D8COM *self, int type, UINT start, UINT count); /* 0x118 */
  void *slot71[5];
  HRESULT(__stdcall *SetVertexShader)(D8COM *self, DWORD fvf); /* 0x130 */
  void *slot77[6];
  HRESULT(__stdcall *SetStreamSource)(D8COM *self, UINT stream, void *vb, UINT stride); /* 0x14c */
} D8COMVTBL;
struct D8COM {
  D8COMVTBL *lpVtbl;
};

/* a Direct3D 8 resource (IDirect3DResource8: a vertex buffer, a texture): Release 8, PreLoad 0x24; a vertex
   buffer's Lock 0x2c / Unlock 0x30 */
typedef struct D8RES D8RES;
typedef struct D8RESVTBL {
  void *QueryInterface, *AddRef;
  ULONG(__stdcall *Release)(D8RES *self); /* 0x08 */
  void *slot3[6];
  void(__stdcall *PreLoad)(D8RES *self); /* 0x24 */
  void *GetType;
  HRESULT(__stdcall *Lock)(D8RES *self, UINT offset, UINT size, void *data, DWORD flags); /* 0x2c */
  HRESULT(__stdcall *Unlock)(D8RES *self);                                               /* 0x30 */
} D8RESVTBL;
struct D8RES {
  D8RESVTBL *lpVtbl;
};

/* <d3d8types.h>'s D3DCOLOR_RGBA: each channel masked to a byte (the exe's <d3d.h> RGBA_MAKE does not mask) */
#define D8COLOR_RGBA(r, g, b, a)                                                                                     \
  ((DWORD)((((a)&0xff) << 24) | (((r)&0xff) << 16) | (((g)&0xff) << 8) | ((b)&0xff)))

/* the transformed points the TL's 2D effects write into their vertex buffers (ours) */
typedef struct D8PTVERTEX { /* 20 bytes, D3DFVF_XYZRHW | D3DFVF_DIFFUSE (0x44) */
  float x, y, z, rhw;
  DWORD color;
} D8PTVERTEX;
typedef struct D8TEXVERTEX { /* 28 bytes, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1 (0x144) */
  float x, y, z, rhw;
  DWORD color;
  float tu, tv;
} D8TEXVERTEX;

extern D8COM *d8_Device; /* tl:0x65f100, d8_vesa.h's LPDIRECT3DDEVICE8 */
extern ULONG d8_RefCount; /* tl:0x1473628, the result of the last Release */

/* <d3d8types.h>'s names these units use, with its values (the exe's <d3d.h> has none of them; ours: the TL's
   sources had them from <d3d8.h>; D3DPOOL / D3DFORMAT are enums there) */
#ifndef D3DLOCK_DISCARD
#define D3DLOCK_DISCARD 0x00002000L
#define D3DUSAGE_WRITEONLY 0x00000008L
#define D3DUSAGE_DONOTCLIP 0x00000020L
#define D3DUSAGE_DYNAMIC 0x00000200L
#define D3DPOOL_DEFAULT 0
#define D3DFMT_A8R8G8B8 21
#define D3DFMT_R5G6B5 23
#endif

#endif
