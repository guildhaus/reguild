/* d8_vesa.h -- the TL's display layer (GildeGold_TL.exe only, src/tl/d8_vesa.c): Direct3D 8 in the place of
   dd_vesa's DirectDraw. Needs the DirectX 8.1 SDK's <d3d8.h> and <d3dx8.h> (the TL's include path). The names are
   ours but for the ones the image spells: dd_Line, dd_BeginLines, dd_EndLines, dd_MAX_LINES (its messages), the
   settings "d8_Guid" / "d8_Mode" and the module tag "d8_vesa". */
#ifndef D8_VESA_H
#define D8_VESA_H
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>

typedef struct D8ADAPTER { /* 0x508 bytes, one per adapter of d8_Adapters ("dd:AdapterInfo") */
  D3DADAPTER_IDENTIFIER8 id; /* 0x000, the dialog lists Description, Driver and DriverVersion */
  D3DCAPS8 caps;             /* 0x42c, the HAL's */
  UINT nModes;               /* 0x500 */
  D3DDISPLAYMODE *modes; /* 0x504, "dd:ModeInfo"; RefreshRate holds the depth format d8_EnumAdapters chose */
} D8ADAPTER;

typedef struct D8LINEVERTEX { /* 20 bytes, D3DFVF_XYZRHW | D3DFVF_DIFFUSE */
  float x, y, z, rhw;
  DWORD color;
} D8LINEVERTEX;

#define dd_MAX_LINES 32 /* "Increase dd_MAX_LINES in d8_vesa.c!": the vertex buffer holds 64 vertices */

extern LPDIRECT3D8 d8_D3D;          /* tl:0x65f0fc */
extern LPDIRECT3DDEVICE8 d8_Device; /* tl:0x65f100 */

extern ULONG d8_RefCount;                     /* tl:0x1473628, the result of the last Release */
extern D3DDEVTYPE d8_DevType;                 /* tl:0x147362c */
extern HWND d8_DevWindow;                     /* tl:0x1473630 */
extern D3DCAPS8 d8_D3DCaps;                   /* tl:0x1473640, the device's (MaxActiveLights at least 8) */
extern D3DPRESENT_PARAMETERS d8_PresParams;   /* tl:0x1473720 */
extern D3DDISPLAYMODE d8_DisplayMode[2];      /* tl:0x1473760, the exe's dd_WVar / dd_HVal are [0]'s Width / Height */

void d8_FreeAdapters(void);                                           /* tl:0x417fe0 */
void d8_RemoveAdapter(UINT i);                                        /* tl:0x418000 */
UINT d8_EnumAdapters(UINT w, UINT h, unsigned char windowed);         /* tl:0x4180c0 */
int __cdecl d8_CompareModes(const void *a, const void *b);            /* tl:0x418610 */
UINT d8_FormatBits(D3DFORMAT fmt);                                    /* tl:0x418690 */
char d8_CreateDevice(HWND wnd, int (*pick)(UINT n, D3DDISPLAYMODE *modes), unsigned char windowed,
                     unsigned char triple);                           /* tl:0x4186b0 */
char d8_DeviceDialog(int unused, HWND parent);                        /* tl:0x418ac0 */
BOOL CALLBACK d8_DlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp);   /* tl:0x418b00 */
char *d8_FormatName(D3DFORMAT fmt);                                   /* tl:0x418f00 */
char *dd_GuidToString(GUID *guid, char *s);                           /* tl:0x418f20 */
char *d8_ModeToString(D3DDISPLAYMODE *mode, char *s);                 /* tl:0x418f90 */
char d8_LoadSettings(int *adapter, D3DDISPLAYMODE *mode);             /* tl:0x418fd0 */
char dd_StringToGuid(char *s, GUID *guid);                            /* tl:0x4190e0 */
char d8_StringToMode(char *s, D3DDISPLAYMODE *mode);                  /* tl:0x4191b0 */
void dd_Exit(void);                                                   /* tl:0x4191f0 */
void dd_BeginLines(void);                                             /* tl:0x419250 */
void dd_Line(int x0, int y0, int x1, int y1, DWORD color);            /* tl:0x419290 */
void dd_EndLines(void);                                               /* tl:0x4193a0 */
void d8_InvalidateObjects(void);                                      /* tl:0x419460 */
char d8_Reset(void);                                                  /* tl:0x419490 */
void d8_SetGamma(float *offset, float *gain, float *gamma);           /* tl:0x4194c0 */
void d8_ApplyGamma(void);                                             /* tl:0x419510 */
void d8_RestoreObjects(void);                                         /* tl:0x4196e0 */
HRESULT d8_TestCooperativeLevel(void);                                /* tl:0x419740 */
DWORD dd_RGB(unsigned char r, unsigned char g, unsigned char b);      /* tl:0x419760 */
void dd_SplitRGB(DWORD c, unsigned char *r, unsigned char *g, unsigned char *b); /* tl:0x419810 */
void dd_Flip(void);                                                   /* tl:0x419950 */

#endif
