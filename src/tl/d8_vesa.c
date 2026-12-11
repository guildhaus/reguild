/* d8_vesa.c -- the TL's display layer (GildeGold_TL.exe), the Direct3D 8 counterpart of dd_vesa.c: the adapters
   and their display modes (Direct3DCreate8), the adapter / mode dialog of d8_resource.dll with the choice kept as
   "d8_Guid" / "d8_Mode" under "d8_vesa", the device, the gamma ramp, a vertex buffer of lines (dd_Line) and the
   pixel format helpers. The name is the image's own: "Too many lines in dd_Line(): Increase dd_MAX_LINES in
   d8_vesa.c!" (tl:0x622778). Code tl:0x417fe0..0x419969 (between d3_snd and qnt), .data tl:0x622698..0x622805,
   .rdata tl:0x615a68..0x615b33, .bss tl:0x65f0f0..0x65f123, its commons tl:0x1473628..0x147376f. It holds what the
   exe's dd_vesa and dd_color (our split of Dd_vesa.c) held: dd_RGB, dd_SplitRGB and dd_Line are here.
   Names are ours but for dd_Line / dd_BeginLines / dd_EndLines / dd_MAX_LINES (the messages); the exe's names are
   kept where the TL function does the exe's job (dd_GuidToString unchanged, dd_StringToGuid, dd_Exit, dd_Flip,
   dd_RGB, dd_SplitRGB). The commons are named in C1's bucket order (notes/vc6-data.md): d8_RefCount 27,
   d8_DevType 61, d8_DevWindow 102, d8_D3DCaps 204, d8_PresParams 295, d8_DisplayMode 661. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>
#include "txt_views.h"
#include "d8_vesa.h"
#include "err.h"
#include "mem.h"
#include "reg.h"
#include "txt.h"

/* the D3_COPY of d3_d3d.h with the destination named directly in the asm and the source through a temp */
#define D8_COPY_LABEL(n) D8_COPY_CAT(d8_copy_tail, n)
#define D8_COPY_CAT(a, b) a##b
/* clang-format off */
#define D8_COPY_TO(var, src, size) {                                \
    int _cn = (size); void *_cs = (src);                            \
    __asm mov edi, var                                              \
    __asm mov esi, _cs                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle D8_COPY_LABEL(__LINE__)                               \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm D8_COPY_LABEL(__LINE__): add ecx, ebx                     \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* .data tl:0x622698 */
static int d8_LastAdapter = -1;                     /* tl:0x622698, the dialog's adapter whose modes are listed */
static int dd_NumLineVerts = -1;                    /* tl:0x62269c, -1 outside dd_BeginLines .. dd_EndLines */
static float d8_GammaGain[3] = {1.0f, 1.0f, 1.0f};  /* tl:0x6226a0 */
static float d8_Gamma[3] = {1.0f, 1.0f, 1.0f};      /* tl:0x6226ac */

/* .rdata tl:0x615a68: the names and bits of D3DFMT_R8G8B8 (20) .. D3DFMT_A2B10G10R10 (31), D3DFMT_A8 without */
static const char d8_FormatNames[12][12] = {"R8G8B8",   "A8R8G8B8", "X8R8G8B8", "R5G6B5",
                                            "X1R5G5B5", "A1R5G5B5", "A4R4G4B4", "R3G3B2",
                                            "",         "A8R3G3B2", "X4R4G4B4", "A2B10G10R10"};
static const UINT d8_FormatBitCounts[12] = {24, 32, 32, 16, 16, 16, 16, 8, 0, 16, 16, 32}; /* tl:0x615af8 */

/* .bss tl:0x65f0f0 (= 0 keeps the declaration order) */
static D8ADAPTER *d8_Adapters = NULL;         /* tl:0x65f0f0 */
static HWND d8_ModeCombo = NULL;              /* tl:0x65f0f4, dialog item 103 */
static HWND d8_AdapterCombo = NULL;           /* tl:0x65f0f8, dialog item 102 */
LPDIRECT3D8 d8_D3D = NULL;                    /* tl:0x65f0fc */
LPDIRECT3DDEVICE8 d8_Device = NULL;           /* tl:0x65f100 */
static LPD3DXFONT d8_Font = NULL;             /* tl:0x65f104 */
static UINT d8_NumAdapters = 0;               /* tl:0x65f108 */
static char d8_ModeByCaller = 0;              /* tl:0x65f10c, the dialog picks the adapter only */
static D8LINEVERTEX *dd_LineVerts = NULL;     /* tl:0x65f110, locked by dd_BeginLines */
static LPDIRECT3DVERTEXBUFFER8 dd_LineBuffer = NULL; /* tl:0x65f114 */
static float d8_GammaOffset[3] = {0};         /* tl:0x65f118 */

/* commons tl:0x1473628 */
ULONG d8_RefCount;
D3DDEVTYPE d8_DevType;
HWND d8_DevWindow;
D3DCAPS8 d8_D3DCaps;
D3DPRESENT_PARAMETERS d8_PresParams;
D3DDISPLAYMODE d8_DisplayMode;

/* tl:0x417fe0, frees every adapter (also inlined into d8_EnumAdapters) */
__inline void d8_FreeAdapters(void) {
  while (d8_NumAdapters > 0)
    d8_RemoveAdapter(0);
}
/* tl:0x418000, frees adapter i and its modes and closes the gap */
void d8_RemoveAdapter(UINT i) {
  mem_Free(d8_Adapters[i].modes);
  d8_Adapters[i].modes = NULL;
  if (--d8_NumAdapters) {
    mem_Free(d8_Adapters[i].modes);
    d8_Adapters[i].modes = NULL;
    memmove(&d8_Adapters[i], &d8_Adapters[i + 1], (d8_NumAdapters - i) * sizeof(D8ADAPTER));
  } else {
    mem_Free(d8_Adapters);
    d8_Adapters = NULL;
  }
}
/* tl:0x4180c0, lists the adapters with their HAL caps and the display modes of at least w x h that the HAL
   renders (windowed: in the desktop's format), each with a depth format if the HAL has no hidden surface removal
   (RefreshRate: D32, D24X8 or D16); drops duplicates, sorts the modes and drops the adapters without one */
UINT d8_EnumAdapters(UINT w, UINT h, unsigned char windowed) {
  D3DDISPLAYMODE cur;
  UINT a, m, k;
  char zbuf;

  if (!d8_D3D)
    d8_D3D = Direct3DCreate8(D3D_SDK_VERSION);
  if (d8_D3D) {
    d8_FreeAdapters();
    d8_NumAdapters = d8_D3D->lpVtbl->GetAdapterCount(d8_D3D);
    d8_Adapters = mem_Alloc(d8_NumAdapters * sizeof(D8ADAPTER), "dd:AdapterInfo");
    for (a = 0; a < d8_NumAdapters; a++) {
      d8_D3D->lpVtbl->GetAdapterIdentifier(d8_D3D, a, D3DENUM_NO_WHQL_LEVEL, &d8_Adapters[a].id);
      d8_D3D->lpVtbl->GetDeviceCaps(d8_D3D, a, D3DDEVTYPE_HAL, &d8_Adapters[a].caps);
      d8_D3D->lpVtbl->GetAdapterDisplayMode(d8_D3D, a, &cur);
      zbuf = !(d8_Adapters[a].caps.RasterCaps & D3DPRASTERCAPS_ZBUFFERLESSHSR);
      d8_Adapters[a].nModes = d8_D3D->lpVtbl->GetAdapterModeCount(d8_D3D, a);
      d8_Adapters[a].modes = mem_Alloc(d8_Adapters[a].nModes * sizeof(D3DDISPLAYMODE), "dd:ModeInfo");
      for (m = 0; m < d8_Adapters[a].nModes; m++)
        d8_D3D->lpVtbl->EnumAdapterModes(d8_D3D, a, m, &d8_Adapters[a].modes[m]);
      for (m = 0; m < d8_Adapters[a].nModes; m++) {
        for (k = m + 1; k < d8_Adapters[a].nModes; k++) {
          if (d8_Adapters[a].modes[m].Format == d8_Adapters[a].modes[k].Format &&
              d8_Adapters[a].modes[m].Width == d8_Adapters[a].modes[k].Width &&
              d8_Adapters[a].modes[m].Height == d8_Adapters[a].modes[k].Height) {
            d8_Adapters[a].nModes--;
            memmove(&d8_Adapters[a].modes[k], &d8_Adapters[a].modes[k + 1],
                    (d8_Adapters[a].nModes - k) * sizeof(D3DDISPLAYMODE));
            k--;
          }
        }
        if (d8_Adapters[a].modes[m].Width >= w && d8_Adapters[a].modes[m].Height >= h &&
            d8_D3D->lpVtbl->CheckDeviceType(d8_D3D, a, D3DDEVTYPE_HAL, d8_Adapters[a].modes[m].Format,
                                            d8_Adapters[a].modes[m].Format, windowed) >= 0 &&
            (!windowed || d8_Adapters[a].modes[m].Format == cur.Format)) {
          d8_Adapters[a].modes[m].RefreshRate = 0;
          if (zbuf) {
            if (d8_D3D->lpVtbl->CheckDeviceFormat(d8_D3D, a, D3DDEVTYPE_HAL, d8_Adapters[a].modes[m].Format,
                                                  D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D32) >= 0 &&
                d8_D3D->lpVtbl->CheckDepthStencilMatch(d8_D3D, a, D3DDEVTYPE_HAL, d8_Adapters[a].modes[m].Format,
                                                       d8_Adapters[a].modes[m].Format, D3DFMT_D32) >= 0)
              d8_Adapters[a].modes[m].RefreshRate = D3DFMT_D32;
            else if (d8_D3D->lpVtbl->CheckDeviceFormat(d8_D3D, a, D3DDEVTYPE_HAL, d8_Adapters[a].modes[m].Format,
                                                       D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D24X8) >= 0 &&
                     d8_D3D->lpVtbl->CheckDepthStencilMatch(d8_D3D, a, D3DDEVTYPE_HAL,
                                                            d8_Adapters[a].modes[m].Format,
                                                            d8_Adapters[a].modes[m].Format, D3DFMT_D24X8) >= 0)
              d8_Adapters[a].modes[m].RefreshRate = D3DFMT_D24X8;
            /* the original's test (tl:0x418457 jge -> keep, tl:0x41847f jge -> remove): D16 is kept when the
               format check succeeds or the depth-stencil match fails. Its block order (keep first, remove after)
               is still open: this form lays them out the other way round */
            else if (d8_D3D->lpVtbl->CheckDeviceFormat(d8_D3D, a, D3DDEVTYPE_HAL, d8_Adapters[a].modes[m].Format,
                                                       D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, D3DFMT_D16) >= 0 ||
                     d8_D3D->lpVtbl->CheckDepthStencilMatch(d8_D3D, a, D3DDEVTYPE_HAL,
                                                            d8_Adapters[a].modes[m].Format,
                                                            d8_Adapters[a].modes[m].Format, D3DFMT_D16) < 0)
              d8_Adapters[a].modes[m].RefreshRate = D3DFMT_D16;
            else {
              d8_Adapters[a].nModes--;
              memmove(&d8_Adapters[a].modes[m], &d8_Adapters[a].modes[m + 1],
                      (d8_Adapters[a].nModes - m) * sizeof(D3DDISPLAYMODE));
              m--;
            }
          }
        } else {
          d8_Adapters[a].nModes--;
          memmove(&d8_Adapters[a].modes[m], &d8_Adapters[a].modes[m + 1],
                  (d8_Adapters[a].nModes - m) * sizeof(D3DDISPLAYMODE));
          m--;
        }
      }
      qsort(d8_Adapters[a].modes, d8_Adapters[a].nModes, sizeof(D3DDISPLAYMODE), d8_CompareModes);
    }
    for (a = 0; a < d8_NumAdapters; a++) {
      if ((windowed && !(d8_Adapters[a].caps.Caps2 & D3DCAPS2_CANRENDERWINDOWED)) || !(d8_Adapters[a].nModes > 0)) {
        d8_RemoveAdapter(a);
        a--;
      }
    }
  }
  return d8_NumAdapters;
}
/* tl:0x418610, qsort order of the modes: width, height, bits per pixel */
int __cdecl d8_CompareModes(const void *a, const void *b) {
  const D3DDISPLAYMODE *ma = a, *mb = b;

  if (ma->Width < mb->Width)
    return -1;
  if (ma->Width > mb->Width)
    return 1;
  if (ma->Height < mb->Height)
    return -1;
  if (ma->Height > mb->Height)
    return 1;
  if (d8_FormatBits(ma->Format) < d8_FormatBits(mb->Format))
    return -1;
  return d8_FormatBits(ma->Format) > d8_FormatBits(mb->Format);
}
/* tl:0x418690, bits per pixel of a display format (0 if unknown) */
UINT d8_FormatBits(D3DFORMAT fmt) {
  if (fmt >= D3DFMT_R8G8B8 && fmt <= D3DFMT_A2B10G10R10)
    return d8_FormatBitCounts[fmt - D3DFMT_R8G8B8];
  return 0;
}
/* tl:0x4186b0, creates d8_Device on the adapter and mode of the settings (the dialog asks until there are some):
   pick chooses the mode among the adapter's (windowed play), else the mode nearest the stored one; hardware
   vertex processing (pure) if the HAL has 8 lights, else hardware, else software; with triple buffering each
   creation is tried twice (D3D corrects BackBufferCount when it fails). Draft: the image keeps wnd in ebx, pick in
   edi, &d8_Adapters[adapter] in edi and sel in memory (frame 0x1c); ours puts wnd in edi and spills (frame 0x20).
   The gotos give the image's jumps to the copy (tl:0x418a08) and its size */
char d8_CreateDevice(HWND wnd, int (*pick)(UINT n, D3DDISPLAYMODE *modes), unsigned char windowed, unsigned char triple) {
  D3DDISPLAYMODE mode;
  int adapter;
  int best, d;
  UINT i, sel;
  char hw;

  d8_DevWindow = wnd;
  if (d8_D3D && d8_NumAdapters > 0) {
    d8_ModeByCaller = pick != NULL;
    adapter = -1;
    if (!d8_LoadSettings(&adapter, &mode))
      while (d8_DeviceDialog(0, wnd) && !d8_LoadSettings(&adapter, &mode))
        ;
    if (adapter < 0) {
      adapter = 0;
      mode = d8_Adapters[0].modes[0];
    }
    if (pick) {
      sel = pick(d8_Adapters[adapter].nModes, d8_Adapters[adapter].modes);
      if ((int)sel < 0 || (int)sel >= (int)d8_Adapters[adapter].nModes)
        return 0;
    } else {
      best = 0x40000000;
      for (i = 0; i < d8_Adapters[adapter].nModes; i++) {
        d = (abs(mode.Height - d8_Adapters[adapter].modes[i].Height) +
             abs(mode.Width - d8_Adapters[adapter].modes[i].Width)) * 4 +
            abs(mode.Format - d8_Adapters[adapter].modes[i].Format);
        if (d < best) {
          best = d;
          sel = i;
          if (d == 0)
            break;
        }
      }
    }
    mode = d8_Adapters[adapter].modes[sel];
    d8_PresParams.BackBufferWidth = mode.Width;
    d8_PresParams.BackBufferHeight = mode.Height;
    d8_PresParams.BackBufferFormat = mode.Format;
    d8_PresParams.BackBufferCount = triple + 1;
    d8_PresParams.MultiSampleType = D3DMULTISAMPLE_NONE;
    d8_PresParams.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d8_PresParams.hDeviceWindow = wnd;
    d8_PresParams.Windowed = windowed;
    d8_PresParams.EnableAutoDepthStencil = mode.RefreshRate != 0;
    d8_PresParams.AutoDepthStencilFormat = mode.RefreshRate;
    d8_PresParams.Flags = 0;
    d8_PresParams.FullScreen_RefreshRateInHz = 0;
    d8_PresParams.FullScreen_PresentationInterval = 0;
    hw = d8_Adapters[adapter].caps.MaxActiveLights >= 8 &&
         (d8_Adapters[adapter].caps.VertexProcessingCaps & D3DVTXPCAPS_DIRECTIONALLIGHTS) &&
         (d8_Adapters[adapter].caps.VertexProcessingCaps & D3DVTXPCAPS_POSITIONALLIGHTS);
    d8_Device = NULL;
    if (hw) {
      d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_PUREDEVICE, &d8_PresParams, &d8_Device);
      if (d8_Device)
        goto ok;
      if (triple) {
        d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_PUREDEVICE, &d8_PresParams, &d8_Device);
        if (d8_Device)
          goto ok;
      }
      d8_PresParams.BackBufferCount = triple + 1;
      d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &d8_PresParams, &d8_Device);
      if (d8_Device)
        goto ok;
      if (triple) {
        d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_HARDWARE_VERTEXPROCESSING, &d8_PresParams, &d8_Device);
        if (d8_Device)
          goto ok;
      }
    }
    d8_PresParams.BackBufferCount = triple + 1;
    d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d8_PresParams, &d8_Device);
    if (d8_Device)
      goto ok;
    if (triple) {
      d8_D3D->lpVtbl->CreateDevice(d8_D3D, adapter, D3DDEVTYPE_HAL, wnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d8_PresParams, &d8_Device);
      if (d8_Device)
        goto ok;
    }
    return 0;
  ok:
    if (d8_Device) {
      D8_COPY_TO(offset d8_D3DCaps, &d8_Adapters[adapter].caps, sizeof(D3DCAPS8));
      if (d8_D3DCaps.MaxActiveLights < 8)
        d8_D3DCaps.MaxActiveLights = 8;
      D8_COPY_TO(offset d8_DisplayMode, &mode, sizeof(D3DDISPLAYMODE));
      d8_DevType = D3DDEVTYPE_HAL;
      d8_RestoreObjects();
    }
  }
  return d8_Device != NULL;
}
/* tl:0x418ac0, the adapter / mode dialog (resource 101 in d8_resource.dll); 1 if it was shown */
char d8_DeviceDialog(int unused, HWND parent) {
  HINSTANCE lib;

  if (d8_NumAdapters > 0 && (lib = LoadLibrary("d8_resource.dll")) != NULL) {
    DialogBoxParam(lib, MAKEINTRESOURCE(101), parent, d8_DlgProc, 0);
    FreeLibrary(lib);
    return 1;
  }
  return 0;
}
/* tl:0x418b00, adapter (102) and mode (103) selection; the choice is stored as "d8_Guid" / "d8_Mode" */
BOOL CALLBACK d8_DlgProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp) {
  char str[0x100];
  char buf[0x200];
  UINT m;
  int i, idx;
  HKEY cfg;
  GUID *guid;
  D3DDISPLAYMODE *mode;
  char *s;

  switch (msg) {
  case WM_COMMAND:
    switch (LOWORD(wp)) {
    case IDOK:
      PostMessage(dlg, WM_CLOSE, 0, 0);
      return 1;
    case 102:
      i = SendMessage(d8_AdapterCombo, CB_GETCURSEL, 0, 0);
      if (i == d8_LastAdapter)
        return 1;
      d8_LastAdapter = i;
      SendMessage(d8_ModeCombo, CB_RESETCONTENT, 0, 0);
      for (m = 0; m < d8_Adapters[i].nModes; m++) {
        sprintf(buf, "%i x %i x %i (%s)", d8_Adapters[i].modes[m].Width, d8_Adapters[i].modes[m].Height,
                d8_FormatBits(d8_Adapters[i].modes[m].Format), d8_FormatName(d8_Adapters[i].modes[m].Format));
        idx = SendMessage(d8_ModeCombo, CB_ADDSTRING, 0, (LPARAM)buf);
        SendMessage(d8_ModeCombo, CB_SETITEMDATA, idx, (LPARAM)&d8_Adapters[i].modes[m]);
      }
      SendMessage(d8_ModeCombo, CB_SETCURSEL, 0, 0);
      return 1;
    }
    break;
  case WM_INITDIALOG:
    d8_AdapterCombo = GetDlgItem(dlg, 102);
    d8_ModeCombo = GetDlgItem(dlg, 103);
    SetWindowText(dlg, txt_Ptrs[TXT_MAILAND + 154]);
    SetDlgItemText(dlg, 104, txt_Ptrs[TXT_MAILAND + 155]);
    SetDlgItemText(dlg, 105, txt_Ptrs[TXT_MAILAND + 157]);
    while (ShowCursor(TRUE) < 1)
      ;
    SendMessage(d8_AdapterCombo, CB_RESETCONTENT, 0, 0);
    for (m = 0; m < d8_NumAdapters; m++) {
      sprintf(buf, "%s (%s %i.%i.%i.%i)", d8_Adapters[m].id.Description, d8_Adapters[m].id.Driver,
              HIWORD(d8_Adapters[m].id.DriverVersion.HighPart), LOWORD(d8_Adapters[m].id.DriverVersion.HighPart),
              HIWORD(d8_Adapters[m].id.DriverVersion.LowPart), LOWORD(d8_Adapters[m].id.DriverVersion.LowPart));
      idx = SendMessage(d8_AdapterCombo, CB_ADDSTRING, 0, (LPARAM)buf);
      SendMessage(d8_AdapterCombo, CB_SETITEMDATA, idx, (LPARAM)&d8_Adapters[m].id.DeviceIdentifier);
    }
    SendMessage(d8_AdapterCombo, CB_SETCURSEL, 0, 0);
    if (d8_ModeByCaller) {
      EnableWindow(d8_ModeCombo, FALSE);
      if (d8_NumAdapters <= 1)
        PostMessage(dlg, WM_CLOSE, 0, 0);
    }
    BringWindowToTop(dlg);
    return 1;
  case WM_CLOSE:
    cfg = reg_OpenKey("d8_vesa", 2);
    if (cfg) {
      i = SendMessage(d8_AdapterCombo, CB_GETCURSEL, 0, 0);
      if (i >= 0) {
        guid = (GUID *)SendMessage(d8_AdapterCombo, CB_GETITEMDATA, i, 0);
        if (guid && (s = dd_GuidToString(guid, str)) != NULL)
          reg_SetString(cfg, "d8_Guid", s);
      }
      i = SendMessage(d8_ModeCombo, CB_GETCURSEL, 0, 0);
      if (i >= 0) {
        mode = (D3DDISPLAYMODE *)SendMessage(d8_ModeCombo, CB_GETITEMDATA, i, 0);
        if (mode && (s = d8_ModeToString(mode, str)) != NULL)
          reg_SetString(cfg, "d8_Mode", s);
      }
      reg_CloseKey(cfg);
    }
    while (ShowCursor(FALSE) > 0)
      ;
    EndDialog(dlg, 0);
    return 1;
  }
  return 0;
}
/* tl:0x418f00, the name of a display format (NULL if unknown) */
char *d8_FormatName(D3DFORMAT fmt) {
  if (fmt >= D3DFMT_R8G8B8 && fmt <= D3DFMT_A2B10G10R10)
    return (char *)d8_FormatNames[fmt - D3DFMT_R8G8B8];
  return NULL;
}
/* tl:0x418f20, for the "d8_Guid" setting (dd_vesa's, unchanged) */
char *dd_GuidToString(GUID *guid, char *s) {
  char *ret = NULL;

  if (guid && s) {
    sprintf(s, "%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x", guid->Data1, guid->Data2, guid->Data3,
            guid->Data4[0], guid->Data4[1], guid->Data4[2], guid->Data4[3], guid->Data4[4], guid->Data4[5],
            guid->Data4[6], guid->Data4[7]);
    ret = s;
  }
  return ret;
}
/* tl:0x418f90, for the "d8_Mode" setting: width x height x format x depth format */
char *d8_ModeToString(D3DDISPLAYMODE *mode, char *s) {
  char *ret = NULL;

  if (mode && s) {
    sprintf(s, "%ux%ux%ux%u", mode->Width, mode->Height, mode->Format, mode->RefreshRate);
    ret = s;
  }
  return ret;
}
/* tl:0x418fd0, reads "d8_Guid" / "d8_Mode": the adapter's index (-1 if none matches) and its mode; 1 if both */
char d8_LoadSettings(int *adapter, D3DDISPLAYMODE *mode) {
  HKEY cfg;
  GUID g;
  char buf[0x100];
  UINT i;
  char found = 0;

  mode->Width = 0;
  *adapter = -1;
  cfg = reg_OpenKey("d8_vesa", 1);
  if (cfg != (HKEY)-1) {
    if (reg_GetString(cfg, "d8_Guid", buf) && dd_StringToGuid(buf, &g)) {
      for (i = 0; i < d8_NumAdapters; i++) {
        if (!memcmp(&g, &d8_Adapters[i].id.DeviceIdentifier, sizeof(GUID))) {
          *adapter = i;
          if (reg_GetString(cfg, "d8_Mode", buf) && d8_StringToMode(buf, mode))
            found = 1;
        }
      }
    }
    reg_CloseKey(cfg);
  }
  return found;
}
/* tl:0x4190e0, parses "xxxxxxxx-xxxx-xxxx-xxxxxxxxxxxxxxxx" into guid: 1 if all eleven fields were read */
char dd_StringToGuid(char *s, GUID *guid) {
  int d1, d2, d3;
  int b0, b1, b2, b3, b4, b5, b6, b7;
  char ok = 0;

  if (s && *s && guid) {
    ok = sscanf(s, "%08x-%04x-%04x-%02x%02x%02x%02x%02x%02x%02x%02x", &d1, &d2, &d3, &b0, &b1, &b2, &b3, &b4, &b5,
                &b6, &b7) == 11;
    guid->Data1 = d1;
    guid->Data2 = d2;
    guid->Data3 = d3;
    guid->Data4[0] = b0;
    guid->Data4[1] = b1;
    guid->Data4[2] = b2;
    guid->Data4[3] = b3;
    guid->Data4[4] = b4;
    guid->Data4[5] = b5;
    guid->Data4[6] = b6;
    guid->Data4[7] = b7;
  }
  return ok;
}
/* tl:0x4191b0, parses a "d8_Mode" setting */
char d8_StringToMode(char *s, D3DDISPLAYMODE *mode) {
  char ok = 0;

  if (s && *s && mode) {
    mode->RefreshRate = 0;
    ok = sscanf(s, "%ux%ux%ux%u", &mode->Width, &mode->Height, &mode->Format, &mode->RefreshRate) == 4;
  }
  return ok;
}
/* tl:0x4191f0, releases the font, the device and Direct3D */
void dd_Exit(void) {
  d8_InvalidateObjects();
  if (d8_Font) {
    d8_RefCount = d8_Font->lpVtbl->Release(d8_Font);
    d8_Font = NULL;
  }
  if (d8_Device) {
    d8_RefCount = d8_Device->lpVtbl->Release(d8_Device);
    d8_Device = NULL;
  }
  if (d8_D3D) {
    d8_RefCount = d8_D3D->lpVtbl->Release(d8_D3D);
    d8_D3D = NULL;
  }
}
/* tl:0x419250, starts collecting lines: locks the line vertex buffer */
void dd_BeginLines(void) {
  if (dd_NumLineVerts != -1)
    err_Message("Missing dd_EndLines!");
  dd_NumLineVerts = 0;
  dd_LineBuffer->lpVtbl->Lock(dd_LineBuffer, 0, 0, (BYTE **)&dd_LineVerts, D3DLOCK_DISCARD);
}
/* tl:0x419290, adds a screen space line */
void dd_Line(int x0, int y0, int x1, int y1, DWORD color) {
  if (dd_NumLineVerts == -1)
    err_Message("dd_Line called w/o dd_BeginLines!");
  if (dd_NumLineVerts < dd_MAX_LINES * 2) {
    dd_LineVerts[dd_NumLineVerts].x = (float)x0;
    dd_LineVerts[dd_NumLineVerts].y = (float)y0;
    dd_LineVerts[dd_NumLineVerts].z = 0.0f;
    dd_LineVerts[dd_NumLineVerts].rhw = 1.0f;
    dd_LineVerts[dd_NumLineVerts].color = color;
    dd_NumLineVerts++;
    dd_LineVerts[dd_NumLineVerts].x = (float)x1;
    dd_LineVerts[dd_NumLineVerts].y = (float)y1;
    dd_LineVerts[dd_NumLineVerts].z = 0.0f;
    dd_LineVerts[dd_NumLineVerts].rhw = 1.0f;
    dd_LineVerts[dd_NumLineVerts].color = color;
    dd_NumLineVerts++;
  } else
    err_Message("Too many lines in dd_Line(): Increase dd_MAX_LINES in d8_vesa.c!");
}
/* tl:0x4193a0, draws the collected lines */
void dd_EndLines(void) {
  if (dd_NumLineVerts == -1)
    err_Message("dd_EndLines called w/o dd_BeginLines!");
  if (dd_NumLineVerts >= 0) {
    dd_LineBuffer->lpVtbl->Unlock(dd_LineBuffer);
    if (dd_NumLineVerts > 0 && d8_Device->lpVtbl->BeginScene(d8_Device) >= 0) {
      d8_Device->lpVtbl->SetVertexShader(d8_Device, D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
      d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, dd_LineBuffer, sizeof(D8LINEVERTEX));
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, FALSE);
      d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_LINELIST, 0, dd_NumLineVerts / 2);
      d8_Device->lpVtbl->EndScene(d8_Device);
    }
  }
  dd_NumLineVerts = -1;
}
/* tl:0x419460, before a Reset: the objects of the default pool go */
void d8_InvalidateObjects(void) {
  if (d8_Font)
    d8_Font->lpVtbl->OnLostDevice(d8_Font);
  if (dd_LineBuffer) {
    d8_RefCount = dd_LineBuffer->lpVtbl->Release(dd_LineBuffer);
    dd_LineBuffer = NULL;
  }
}
/* tl:0x419490, resets the device with d8_PresParams; 1 on success */
char d8_Reset(void) {
  HRESULT hr = E_FAIL;

  if (d8_Device)
    hr = d8_Device->lpVtbl->Reset(d8_Device, &d8_PresParams);
  return hr == D3D_OK;
}
/* tl:0x4194c0, sets the gamma ramp's offset, gain and gamma of each channel */
void d8_SetGamma(float *offset, float *gain, float *gamma) {
  int i;

  for (i = 0; i < 3; i++) {
    d8_GammaOffset[i] = offset[i];
    d8_GammaGain[i] = gain[i];
    d8_Gamma[i] = gamma[i];
  }
  d8_ApplyGamma();
}
/* tl:0x419510, the gamma ramp from d8_GammaOffset / d8_GammaGain / d8_Gamma */
void d8_ApplyGamma(void) {
  D3DGAMMARAMP ramp;
  double e0, e1, e2;
  float f;
  int i;

  e0 = 1.0 / d8_Gamma[0];
  e1 = 1.0 / d8_Gamma[1];
  e2 = 1.0 / d8_Gamma[2];
  for (i = 0; i < 256; i++) {
    f = i * (1.0f / 255.0f);
    ramp.blue[i] = (WORD)(__min(1.0, __max(0.0, pow(d8_GammaGain[0] * f, e2) + d8_GammaOffset[0])) * 65535.0);
    ramp.green[i] = (WORD)(__min(1.0, __max(0.0, pow(d8_GammaGain[1] * f, e1) + d8_GammaOffset[1])) * 65535.0);
    ramp.red[i] = (WORD)(__min(1.0, __max(0.0, pow(d8_GammaGain[2] * f, e0) + d8_GammaOffset[2])) * 65535.0);
  }
  d8_Device->lpVtbl->SetGammaRamp(d8_Device, 0, &ramp);
}
/* tl:0x4196e0, after a Reset or the creation: the font, the line vertex buffer, the gamma ramp */
void d8_RestoreObjects(void) {
  if (!d8_Font)
    D3DXCreateFont(d8_Device, (HFONT)GetStockObject(ANSI_VAR_FONT), &d8_Font);
  if (d8_Font)
    d8_Font->lpVtbl->OnResetDevice(d8_Font);
  d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, dd_MAX_LINES * 2 * sizeof(D8LINEVERTEX),
                                        D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3DFVF_XYZRHW | D3DFVF_DIFFUSE,
                                        D3DPOOL_DEFAULT, &dd_LineBuffer);
  d8_ApplyGamma();
}
/* tl:0x419740, the device's TestCooperativeLevel (E_FAIL without a device) */
HRESULT d8_TestCooperativeLevel(void) {
  HRESULT hr = E_FAIL;

  if (d8_Device)
    hr = d8_Device->lpVtbl->TestCooperativeLevel(d8_Device);
  return hr;
}
/* tl:0x419760, packs r/g/b into the display format (-1 if it is none of the four) */
DWORD dd_RGB(unsigned char r, unsigned char g, unsigned char b) {
  DWORD c = 0xffffffff;

  if (d8_DisplayMode.Format == D3DFMT_R5G6B5)
    c = (r >> 3 << 11) | (g >> 2 << 5) | (b >> 3);
  else if (d8_DisplayMode.Format == D3DFMT_X1R5G5B5)
    c = (r >> 3 << 10) | (g >> 3 << 5) | (b >> 3);
  else if (d8_DisplayMode.Format == D3DFMT_A8R8G8B8)
    c = (b << 24) | (g << 16) | (r << 8) | 0xff;
  else if (d8_DisplayMode.Format == D3DFMT_X8R8G8B8)
    c = (b << 24) | (g << 16) | (r << 8);
  return c;
}
/* tl:0x419810, splits the packed color c of the display format into r / g / b */
void dd_SplitRGB(DWORD c, unsigned char *r, unsigned char *g, unsigned char *b) {
  if (d8_DisplayMode.Format == D3DFMT_R5G6B5) {
    DWORD col = c;
    unsigned char rr = 0, gg = 0, bb = 0;
    /* clang-format off */
    __asm {
      pusha
      xor ebx, ebx
      xor eax, eax
      mov bx, word ptr col
      mov ax, bx
      and ax, 0xf800
      shr ax, 11
      mov rr, al
      mov ax, bx
      and ax, 0x7e0
      shr ax, 5
      mov gg, al
      mov ax, bx
      and ax, 0x1f
      mov bb, al
      popa
    }
    /* clang-format on */
    *r = rr << 3;
    *g = gg << 2;
    *b = bb << 3;
  } else if (d8_DisplayMode.Format == D3DFMT_X1R5G5B5) {
    DWORD col = c;
    unsigned char rr = 0, gg = 0, bb = 0;
    /* clang-format off */
    __asm {
      pusha
      xor ebx, ebx
      xor eax, eax
      mov bx, word ptr col
      mov ax, bx
      and ax, 0x7c00
      shr ax, 10
      mov rr, al
      mov ax, bx
      and ax, 0x3e0
      shr ax, 5
      mov gg, al
      mov ax, bx
      and ax, 0x1f
      mov bb, al
      popa
    }
    /* clang-format on */
    *r = rr << 3;
    *g = gg << 3;
    *b = bb << 3;
  } else if (d8_DisplayMode.Format == D3DFMT_A8R8G8B8 || d8_DisplayMode.Format == D3DFMT_X8R8G8B8) {
    *b = (unsigned char)(c >> 24);
    *g = (unsigned char)(c >> 16);
    *r = (unsigned char)(c >> 8);
  }
}
/* tl:0x419950, presents the back buffer */
void dd_Flip(void) {
  d8_Device->lpVtbl->Present(d8_Device, NULL, NULL, d8_DevWindow, NULL);
}

/* unlinked, removed by /OPT:REF: the image's Rich header counts Implib700 25.9210 x6, the descriptor and null thunk
   members of three import libraries (d3d8, dinput8, ddraw); without a DirectDraw reference our link loads four.
   So the TL's code named a DDRAW.dll function that /OPT:REF removed with its import (the image imports nothing
   from DDRAW.dll). Which function, where and its body are ours: the exe's dd_EnumDrivers (src/dd_vesa.c) reduced
   to its import (ddraw.h and d3d8.h do not compile together, hence the declaration) */
HRESULT WINAPI DirectDrawEnumerateA(LPVOID callback, LPVOID context);
int dd_EnumDrivers(void) {
  return DirectDrawEnumerateA(NULL, NULL) == 0;
}

/* STUB, not in the image (it goes when the TL's other units are reconstructed): the exe's DirectDraw layer that
   the exe's sources of the other units still name (d3_d3d, d3_engine, d3_interface, d3_fl, d3s, d3_sky, d3_tools,
   d3_scene, ts_texture, surface, d2, svtip), so that the TL links. Defined here, after the real code and data, so
   that nothing of d8_vesa moves: each datum = 0 (.bss, no common), each function the minimum. The TL's own code
   calls none of it (tl:0x417fe0..0x419969 is above). */
char d3d_DevsTbl[8 * 0x338] = {0};
int d3d_NumDevs_cnt = 0;
long d3d_hr_ayu7 = 0;
int dd_BBitsVal = 0, dd_BMaskVar = 0, dd_BitPlanes = 0, dd_BitsR = 0, dd_cGBits = 0, dd_dwRMask = 0;
void *dd_BackBuffer = 0, *dd_FrontBuffer = 0, *dd_DD = 0, *dd_lpSurface = 0;
char dd_Cleared = 0, dd_ZCleared = 0, dd_HasMMX = 0, dd_Has800x600 = 0, dd_Has1024x768 = 0, dd_Has1152x864 = 0;
int dd_WVar = 0, dd_HVal = 0, dd_Page = 0, dd_PixelFormat = 0, dd_StridePixelsVal = 0, ddv_Pitch = 0;
unsigned char dd_GLoss_abi2 = 0, dd_RLoss_apu7 = 0, dd_ShiftR = 0, dd_bGShift = 0, dd_bShiftB = 0, ddv_BLoss = 0;
int ddvesa_MaskG = 0, ddvesa_Mode_val = 0;
ULONG ddvesa_RefCount = 0;
int d8_StubCalls = 0; /* each stub stores its own number, so that /OPT:ICF folds none with the image's functions */
void d3d_Error(char *file, int line, char *call) { d8_StubCalls = 1; }
HRESULT WINAPI d3d_EnumDeviceCallback(GUID *guid, LPSTR desc, LPSTR name, void *hw, void *hel, LPVOID ctx) { return d8_StubCalls = 2; }
char dd_CheckModes(int mode, int bpp, HWND parent, int c) { return d8_StubCalls = 3; }
void dd_Clear(RECT *rect, int r, int g, int b) { d8_StubCalls = 4; }
void dd_DeviceDialog(int bpp, int unused, HWND parent, char flag, void *d3d3) { d8_StubCalls = 5; }
char dd_FillSurface(void *surf, RECT *rect, DWORD color) { return d8_StubCalls = 6; }
char dd_Init(int mode, int bpp, HWND parent, int unk) { return d8_StubCalls = 7; }
char dd_Lock(void) { return d8_StubCalls = 8; }
char dd_LockNoWait(void) { return d8_StubCalls = 9; }
void *dd_LockSurfaceFlags(void *surf, DWORD flags) { return (void *)(d8_StubCalls = 10); }
void dd_MakeColorTables(DWORD rmask, DWORD gmask, DWORD bmask, DWORD *tab) { d8_StubCalls = 11; }
void dd_ReleaseSurface(void *surf) { d8_StubCalls = 12; }
char dd_Restore(void) { return d8_StubCalls = 13; }
void dd_SetClipRect(int left, int top, int right, int bottom) { d8_StubCalls = 14; }
char dd_SetMode(int xres, int yres, int bpp, int mode, HWND wnd, int notused, char triple) { return d8_StubCalls = 15; }
char dd_SetSurfaceName(void *surf, char *data, char unk) { return d8_StubCalls = 16; }
void dd_Unlock(void) { d8_StubCalls = 17; }
void dd_UnlockSurface(void *surf) { d8_StubCalls = 18; }

/* STUB, not in the image: surf (DirectDraw surface scaling) and shp_asm (the 8-bit shape blitters) are not TL
   objects (notes/build-reasons.md, Target tl, units); the exe's sources of d3_d3d, d3_tools, options and shp
   still name these until the TL's versions of their callers are reconstructed (none of the callers is in the image) */
void surf_ScaleBlit(void *dst, void *src) { d8_StubCalls = 19; }
void surf_Blit(void *dst, void *dstpal, void *src, void *srcpal) { d8_StubCalls = 20; }
void d2_ShpBlit8(int x, int y, void *bits, void *s) { d8_StubCalls = 21; }
void d2_ShpBlit8To16(int x, int y, void *bits, void *s) { d8_StubCalls = 22; }
void d2_ShpDarken16(void *dst, int w, int h) { d8_StubCalls = 23; }
int d2_ShpDataOfs = 0;




















































































/* STUB, not in the image: LINK's /OPT:ICF keeps, of a set of equal COMDATs, the one its qsort over all code
   COMDATs (by size, relocation count) puts first, so the whole set of COMDATs decides it. The image's survivor of
   the empty functions is d3_tools' d3t_InflateObjectTree tl:0x413700 (main_Init +0xf and gm_ReleaseCharacter +0x31
   reach it). This function and d8_StubPad1.. (their keys found by a search over LINK's sort: tools/icf/icfs.c on
   the array of a /VERBOSE link, LINK's duplicate COMDATs dropped first) restore it; any change of the TL's code
   COMDATs can move a survivor again, so the keys are refitted with such changes. They go with the stubs. */
void d8_StubPad0(void) { d8_StubCalls = (int)&d8_StubCalls + 100; }
/* STUB, not in the image: more /OPT:ICF keys (raw size, relocations) after d8_StubPad0, found by a search over
   LINK's sort (tools/icf/icfs.c on the link's array) so that the image's survivors come first: the empty functions'
   d3t_InflateObjectTree (tl:0x413700), the `return 0` and `return 1` groups (ai_LawSelectionEntry +0x2d,
   ai_DecideLeisureAction +0x2ef). Each body: R stores (10 bytes, one DIR32 each) and nop fill to its size. They
   go with the stubs once the TL's own empty functions (ch tl:0x402da0, usegood tl:0x5be140) are sources. */
void d8_StubPad1(void) { __asm mov dword ptr d8_StubCalls, 216 __asm mov dword ptr d8_StubCalls, 217 __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop }
void d8_StubPad2(void) { __asm mov dword ptr d8_StubCalls, 232 __asm nop __asm nop __asm nop __asm nop __asm nop }
void d8_StubPad3(void) { __asm mov dword ptr d8_StubCalls, 248 __asm mov dword ptr d8_StubCalls, 249 __asm mov dword ptr d8_StubCalls, 250 __asm mov dword ptr d8_StubCalls, 251 __asm mov dword ptr d8_StubCalls, 252 __asm mov dword ptr d8_StubCalls, 253 __asm mov dword ptr d8_StubCalls, 254 __asm mov dword ptr d8_StubCalls, 255 __asm mov dword ptr d8_StubCalls, 256 __asm mov dword ptr d8_StubCalls, 257 __asm mov dword ptr d8_StubCalls, 258 __asm mov dword ptr d8_StubCalls, 259 __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop __asm nop }
void d8_StubPad4(void) { __asm mov dword ptr d8_StubCalls, 264 __asm nop __asm nop __asm nop __asm nop __asm nop }
/* end of the ICF keys */

/* STUB, not in the image: keeps the D3DX8 functions the TL's other units call (each found at its call in the
   image) in the link until their sources do, so that LINK loads the D3DX8 and CRT members the TL holds
   (<d3dx8.h> declares them). */
#define D8_REFS(X)                                                                                                    \
  X(D3DXMatrixPerspectiveFovLH, (int, int, int, int, int))        /* -> 0x5ccd63 */                                   \
  X(D3DXMatrixOrthoOffCenterLH, (int, int, int, int, int, int, int)) /* -> 0x5ccdf7 */                                \
  X(D3DXCreateRenderToSurface, (int, int, int, int, int, int, int)) /* -> 0x5ceb8f */                                 \
  X(D3DXWeldVertices, (int, int, int, int, int, int))             /* -> 0x5d0ddf */                                   \
  X(D3DXCreateMeshFVF, (int, int, int, int, int, int))            /* -> 0x5d6f62 */                                   \
  X(D3DXCreateTexture, (int, int, int, int, int, int, int, int))  /* -> 0x5d9136 */                                   \
  X(D3DXLoadSurfaceFromSurface, (int, int, int, int, int, int, int, int)) /* -> 0x5d919c */                           \
  X(D3DXFilterTexture, (int, int, int, int))                      /* -> 0x5d93c8 */                                   \
  X(D3DXCreateTextureFromFileInMemoryEx, (int, int, int, int, int, int, int, int, int, int, int, int, int, int, int)) \
  X(D3DXSaveSurfaceToFileA, (int, int, int, int, int))            /* -> 0x5d8cf1 (or D3DXSaveVolumeToFileA) */        \
  X(D3DXVec3TransformCoord, (int, int, int))                      /* the fast-table thunks: g_D3DXFastTable 0x657140 */ \
  X(D3DXVec3TransformNormal, (int, int, int))                                                                         \
  X(D3DXVec3Project, (int, int, int, int, int, int))                                                                  \
  X(D3DXMatrixMultiply, (int, int, int))                                                                              \
  X(D3DXMatrixTranspose, (int, int))                                                                                  \
  X(D3DXMatrixInverse, (int, int, int))                                                                               \
  X(D3DXMatrixTranslation, (int, int, int, int))                                                                      \
  X(D3DXMatrixRotationX, (int, int))                                                                                  \
  X(D3DXMatrixShadow, (int, int, int))                                                                                \
  X(D3DXMatrixReflect, (int, int))                                                                                    \
  X(D3DXPlaneNormalize, (int, int))                                                                                   \
  X(D3DXPlaneFromPointNormal, (int, int, int))                                                                        \
  X(D3DXPlaneFromPoints, (int, int, int, int))                                                                        \
  X(D3DXPlaneTransform, (int, int, int))
#define D8_PTR(name, args) (void *)name,
void *d8_LibraryRefs[] = {D8_REFS(D8_PTR) 0};

/* STUB, not in the image: the functions of d8_vesa that the TL's other units call (main, the d3 engine, sv, ai,
   at the image's calls), kept in the link until those units' sources call them */
void *d8_CallerRefs[] = {(void *)d8_FreeAdapters, (void *)d8_EnumAdapters, (void *)d8_CreateDevice,
                         (void *)dd_Exit, (void *)dd_BeginLines, (void *)dd_Line, (void *)dd_EndLines,
                         (void *)d8_InvalidateObjects, (void *)d8_Reset, (void *)d8_SetGamma,
                         (void *)d8_TestCooperativeLevel, (void *)dd_Flip, (void *)d8_StubPad0, 0};
