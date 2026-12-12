/* d8_com.h -- the TL's (GildeGold_TL.exe) Direct3D 8 calls for units that cannot include <d3d8.h> beside the exe's
   <d3d.h> (dd_vesa.h, ts_texture.h): d2.c, d3_tools.c, sv.c. The vtable slots are <d3d8.h>'s (IUnknown::Release 8,
   IDirect3DDevice8::GetBackBuffer 0x40, CreateVertexBuffer 0x5c, Clear 0x90 and SetViewport 0xa0); the calls compile as through <d3d8.h>.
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
} D8COMVTBL;
struct D8COM {
  D8COMVTBL *lpVtbl;
};

extern D8COM *d8_Device; /* tl:0x65f100, d8_vesa.h's LPDIRECT3DDEVICE8 */
extern ULONG d8_RefCount; /* tl:0x1473628, the result of the last Release */

#endif
