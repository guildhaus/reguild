/* di_input.c -- original file name unknown: see include/di_input.h. Names are ours.
   unit of rea 8cef7d5b (src/game/di_input.c); boundaries in decl/text.dcl */
#ifdef REGUILD_TARGET_tl
/* the TL creates DirectInput 8 (DirectInput8Create, version 0x800 at 0x4104a4) */
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <stdio.h>
#include <stdarg.h>
#include <windows.h>
#include <dinput.h>
#ifndef DISCL_NOWINKEY /* ours: DirectX 6.1's dinput.h (the exe's) has no DISCL_NOWINKEY; the image passes 0x15 */
#define DISCL_NOWINKEY 0x00000010
#endif
#include "di_input.h"
#include "tb.h"
#ifdef REGUILD_TARGET_tl
/* the device methods the unit calls sit at the same vtable slots in IDirectInputDevice8 */
#define LPDIRECTINPUT LPDIRECTINPUT8
#define LPDIRECTINPUTDEVICE LPDIRECTINPUTDEVICE8
#endif

int kb_Base = 0x200; /* 0x5f3234 */
int di_MaxX = 790;   /* 0x5f3238 mouse limits (as in the exe image) */
int di_MaxY = 599;   /* 0x5f323c */
int di_Absolute = 1; /* 0x5f3240 mouse position from GetCursorPos */
extern LPDIRECTINPUT di_Main_hz6;
extern LPDIRECTINPUTDEVICE di_MouseData;
extern LPDIRECTINPUTDEVICE di_Kbd;
extern HANDLE di_Event;
extern HWND di_Hwnd;
extern HINSTANCE di_InstData;
unsigned int kb_RepeatTime = 0; /* 0x631098 */
int di_UnreadBss[5] = {
    0}; /* 0x63109c, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int di_MinX = 0;           /* 0x6310b0 */
int di_MinY = 0;           /* 0x6310b4 */
unsigned int di_Flags = 0; /* 0x6310b8 */
int di_GuiClick =
    0; /* 0x6310bc, set by the GUI (gfx.c) when a left click hit a control: the button release is then swallowed */
int di_Disabled = 0;   /* 0x6310c0 */
int di_SwapLR = 0;     /* 0x6310c4 */
int di_LDownTime = 0;  /* 0x6310c8 */
int di_RDownTime = 0;  /* 0x6310cc */
int di_MDownTime = 0;  /* 0x6310d0 */
int di_PressX = 0;     /* 0x6310d4 */
int di_PressY = 0;     /* 0x6310d8 */
int di_LClickTime = 0; /* 0x6310dc (.bss: 0 at start) */
union {
  int i;
  unsigned char b;
} kb_RepeatKey = {0};            /* 0x6310e0 */
HWND di_Hwnd;                    /* 0x146735c */
LPDIRECTINPUTDEVICE di_MouseData;    /* 0x1467360 */
HINSTANCE di_InstData;              /* 0x1467364 */
DIMOUSEST dm_L;                  /* 0x1467380 */
LPDIRECTINPUTDEVICE di_Kbd; /* 0x14673cc */
DIMOUSEST dm_rS;                  /* 0x14673e0 */
DIMOUSEST diinput_Q_arr[32];              /* 0x1467440 */
unsigned short kb_Map_tbl[512];      /* 0x1467dc0 */
unsigned char kb_Down[512];      /* 0x14681c0 */
DIMOUSEST dm_P_rec;                  /* 0x14683c0 */
HANDLE di_Event;                 /* 0x146840c */
unsigned char dii_Last;           /* 0x1468410 */
LPDIRECTINPUT di_Main_hz6;           /* 0x1468414 */
unsigned char kb_Hit_str[512];   /* 0x1468420 */

/* 0x4104e0, fill kb_Map_tbl[256] with the VkKeyScan / MapVirtualKey code of every character, 0xffff when no key; always returns 1 */

int kb_BuildMap(void) {
  int i;
  unsigned int v;
  SHORT s;

  for (i = 0; i < 256; i++) {
    s = VkKeyScan((CHAR)i);
    v = s;
    if (v != 0xffffffff) {
      if ((v & 0xff00) == 0x600)
        v = 0x400 | (v & 0xff);
      kb_Map_tbl[i] = ((MapVirtualKey(v & 0xff, 0) ^ v) & 0xff) ^ v;
    } else
      kb_Map_tbl[i] = 0xffff;
  }
  return 1;
}
/* 0x410560, keyboard scan code of a character with the shift / ctrl / alt modifiers; the numpad keys (DIK_NUMPAD0 .. DIK_NUMPAD9, DIK_SUBTRACT, DIK_ADD) give '0'..'9', '-' and '+', 0 when no key matches */

unsigned char kb_FindKey(int shift, int ctrl, int alt, signed char code) {
  unsigned int v = code;
  int i;

  if (v == DIK_NUMPAD0)
    return '0';
  if (v == DIK_NUMPAD1)
    return '1';
  if (v == DIK_NUMPAD2)
    return '2';
  if (v == DIK_NUMPAD3)
    return '3';
  if (v == DIK_NUMPAD4)
    return '4';
  if (v == DIK_NUMPAD5)
    return '5';
  if (v == DIK_NUMPAD6)
    return '6';
  if (v == DIK_NUMPAD7)
    return '7';
  if (v == DIK_NUMPAD8)
    return '8';
  if (v == DIK_NUMPAD9)
    return '9';
  if (v == DIK_SUBTRACT)
    return '-';
  if (v == DIK_ADD)
    return '+';
  if (shift)
    v |= 0x100;
  if (ctrl)
    v |= 0x200;
  if (alt)
    v |= 0x400;
  for (i = 0; i < 256; i++) {
    if (kb_Map_tbl[i] == v)
      return i;
  }
  return 0;
}
/* 0x410610, set the mouse speed base (kb_Base = v + 0x100) */

void kb_SetBase(int v) { kb_Base = v + 0x100; }

#define di_A (&dm_L.ldown) /* 0x1467390 */
#define di_B (&dm_P_rec.ldown) /* 0x14683d0 */
#define di_C (&dm_rS.ldown) /* 0x14673f0 */

/* 0x410620, clear the button events (ldown / lhold / lclick / rup / rdown / rhold / rclick, not lextra) of dm_L, dm_P_rec and dm_rS */
void di_ClearButtons(void) {
  di_A[2] = 0;
  di_B[2] = 0;
  di_C[2] = 0;
  di_A[0] = 0;
  di_B[0] = 0;
  di_C[0] = 0;
  di_A[1] = 0;
  di_B[1] = 0;
  di_C[1] = 0;
  di_A[7] = 0;
  di_B[7] = 0;
  di_C[7] = 0;
  di_A[4] = 0;
  di_B[4] = 0;
  di_C[4] = 0;
  di_A[5] = 0;
  di_B[5] = 0;
  di_C[5] = 0;
  di_A[6] = 0;
  di_B[6] = 0;
  di_C[6] = 0;
}
/* 0x410690, clear the right-button event fields (rup / rdown / rhold / rclick) of dm_L, dm_P_rec and dm_rS */

void di_ClearAxes(void) {
  di_A[7] = 0;
  di_B[7] = 0;
  di_C[7] = 0;
  di_A[4] = 0;
  di_B[4] = 0;
  di_C[4] = 0;
  di_A[5] = 0;
  di_B[5] = 0;
  di_C[5] = 0;
  di_A[6] = 0;
  di_B[6] = 0;
  di_C[6] = 0;
}
/* 0x4106d0, format fmt and the HRESULT ("Error = %08x") into a local buffer; the original has no output call */

void di_Error(int unk, int hr, char *fmt, ...) {
  char buf[1024];
  char *p;
  va_list ap;

  va_start(ap, fmt);
  p = buf + wsprintf(buf, fmt, ap);
  wsprintf(p, "\n\nError = %08x", hr);
}
/* 0x410710, acquire (on) or unacquire the mouse device; 0 when there is no device or Acquire fails */

int di_AcquireMouse(int on) {
  if (!di_MouseData)
    return 0;
  if (on) {
    if (di_MouseData->lpVtbl->Acquire(di_MouseData) < 0)
      return 0;
  } else
    di_MouseData->lpVtbl->Unacquire(di_MouseData);
  return 1;
}
/* 0x410740, acquire (on) or unacquire the keyboard device; 0 when there is no device or Acquire fails */

int di_AcquireKeyboard(int on) {
  if (!di_Kbd)
    return 0;
  if (on) {
    if (di_Kbd->lpVtbl->Acquire(di_Kbd) < 0)
      return 0;
  } else
    di_Kbd->lpVtbl->Unacquire(di_Kbd);
  return 1;
}
/* 0x410770 */

int di_Init(HWND hwnd, HINSTANCE hinst, unsigned int flags) {
  HRESULT hr;
  DIPROPDWORD dp;

  di_InstData = hinst;
  di_Flags = flags;
  di_Hwnd = hwnd;
#ifdef REGUILD_TARGET_tl
  /* tl:0x4104b6, through the DINPUT8 import thunk 0x605590 */
  hr = DirectInput8Create(hinst, DIRECTINPUT_VERSION, &IID_IDirectInput8, (void **)&di_Main_hz6, NULL);
#else
  hr = DirectInputCreate(hinst, 0x700 /* DIRECTINPUT_VERSION of the DirectX 7 headers; ours are 6.1's (0x500) */, &di_Main_hz6, NULL);
#endif
  if (hr < 0) {
    if (hr == DIERR_BETADIRECTINPUTVERSION) {
      di_Error(0, hr, "DirectInputCreate-BetadiVersion");
      return 0;
    }
    if (hr == DIERR_INVALIDPARAM) {
      di_Error(0, hr, "DirectInputCreate-Invalidparam");
      return 0;
    }
    if (hr == DIERR_OLDDIRECTINPUTVERSION) {
      di_Error(0, hr, "DirectInputCreate-OldVersion");
      return 0;
    }
    if (hr == DIERR_OUTOFMEMORY)
      di_Error(0, hr, "DirectInputCreate-OutOfMemory");
    return 0;
  }
  hr = di_Main_hz6->lpVtbl->CreateDevice(di_Main_hz6, &GUID_SysMouse, &di_MouseData, NULL);
  if (hr < 0) {
    di_Error(0, hr, "CreateDevice(SysMouse)");
    return 0;
  }
  hr = di_MouseData->lpVtbl->SetDataFormat(di_MouseData, &c_dfDIMouse);
  if (hr < 0) {
    di_Error(0, hr, "SetDataFormat(SysMouse, dfDIMouse)");
    return 0;
  }
  if (flags & 2)
    hr = di_MouseData->lpVtbl->SetCooperativeLevel(di_MouseData, hwnd, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
  else
    hr = di_MouseData->lpVtbl->SetCooperativeLevel(di_MouseData, hwnd, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
  if (hr != 0) {
    if (hr == DIERR_INVALIDPARAM)
      di_Error(0, hr, "SetCooperativeLevel(SysMouse):InvalidParam");
    else if (hr == DIERR_NOTINITIALIZED)
      di_Error(0, hr, "SetCooperativeLevel(SysMouse):DIERR_NOTINITIALIZED ");
    else
      di_Error(0, hr, "SetCooperativeLevel(SysMouse):Unknown-error");
  }
  hr = di_MouseData->lpVtbl->SetEventNotification(di_MouseData, NULL);
  if (hr != 0) {
    di_Error(0, hr, "SetEventNotification(SysMouse)");
    return 0;
  }
  dp.diph.dwSize = sizeof(DIPROPDWORD);
  dp.diph.dwHeaderSize = sizeof(DIPROPHEADER);
  dp.diph.dwObj = 0;
  dp.diph.dwHow = DIPH_DEVICE;
  dp.dwData = 0x80;
  hr = di_MouseData->lpVtbl->SetProperty(di_MouseData, DIPROP_BUFFERSIZE, &dp.diph);
  if (hr < 0) {
    di_Error(0, hr, "Set buffer size(SysMouse)");
    return 0;
  }
  di_AcquireMouse(1);
  dm_rS.x = 200;
  dm_rS.y = 200;
  dm_rS.z = 0;
  hr = di_Main_hz6->lpVtbl->CreateDevice(di_Main_hz6, &GUID_SysKeyboard, &di_Kbd,
                                     NULL);
  if (hr < 0) {
    di_Error(0, hr, "CreateDevice(GUID_SysKeyboard)");
    return 0;
  }
  hr = di_Kbd->lpVtbl->SetDataFormat(di_Kbd, &c_dfDIKeyboard);
  if (hr < 0) {
    di_Error(0, hr, "SetDataFormat(&c_dfDIKeyboard)");
    return 0;
  }
  if (flags & 1)
    hr = di_Kbd->lpVtbl->SetCooperativeLevel(di_Kbd, hwnd, DISCL_NOWINKEY | DISCL_EXCLUSIVE | DISCL_FOREGROUND);
  else
    hr = di_Kbd->lpVtbl->SetCooperativeLevel(di_Kbd, hwnd, DISCL_NONEXCLUSIVE | DISCL_BACKGROUND);
  if (hr != 0)
    return 0;
  dp.diph.dwSize = sizeof(DIPROPDWORD);
  dp.diph.dwHeaderSize = sizeof(DIPROPHEADER);
  dp.diph.dwObj = 0;
  dp.diph.dwHow = DIPH_DEVICE;
  dp.dwData = 0x80;
  hr = di_Kbd->lpVtbl->SetProperty(di_Kbd, DIPROP_BUFFERSIZE,
                                        &dp.diph);
  if (hr < 0)
    return 0;
  di_AcquireKeyboard(1);
  kb_BuildMap();
  return 1;
}
/* 0x410a50, unacquire and release the keyboard, mouse and DirectInput objects, close di_Event, clear di_Hwnd */

void di_Exit(void) {
  di_Hwnd = 0;
  di_AcquireKeyboard(0);
  di_AcquireMouse(0);
  if (di_Kbd) {
    di_Kbd->lpVtbl->Release(di_Kbd);
    di_MouseData = 0;
  } else if (di_MouseData) {
    di_MouseData->lpVtbl->Release(di_MouseData);
    di_MouseData = 0;
  }
  if (di_Main_hz6) {
    di_Main_hz6->lpVtbl->Release(di_Main_hz6);
    di_Main_hz6 = 0;
  }
  if (di_Event) {
    CloseHandle(di_Event);
    di_Event = 0;
  }
}
/* 0x410ac0: button state machine (press timing, hold, double click) and event queue */

void di_UpdateButtons(void) {
  int i;
  int now = tb_Calls;

  if (di_Disabled)
    return;
  if (di_LDownTime != 0 && (now - di_LDownTime > 15 || dm_rS.x < di_PressX - 3 ||
                            dm_rS.x > di_PressX + 3 || dm_rS.y > di_PressY + 3 ||
                            dm_rS.y < di_PressY - 3)) {
    dm_rS.lhold = 1;
    di_LDownTime = 0;
    di_LClickTime = -1;
  }
  if (dm_rS.lup == 0 || di_GuiClick == 0) {
    if (dm_rS.ldown != 0 && di_LDownTime == 0) {
      di_LDownTime = now;
      di_PressX = dm_rS.x;
      di_PressY = dm_rS.y;
    }
    if (di_LClickTime != -1 && now - di_LClickTime > 40) {
      di_LDownTime = 0;
      di_LClickTime = -1;
    }
    if (dm_rS.lup != 0) {
      if (di_LClickTime == -1 || now - di_LClickTime >= 40) {
        di_LDownTime = 0;
        di_LClickTime = now;
        if (dm_rS.lhold != 0) {
          dm_rS.lup = 0;
          di_LClickTime = -1;
        }
        dm_rS.lhold = 0;
      } else {
        dm_rS.lextra = 1;
        dm_rS.lup = 0;
        di_LClickTime = -1;
        di_LDownTime = 0;
      }
    }
  } else {
    di_LDownTime = 0;
    di_GuiClick = 0;
    dm_rS.ldown = 0;
    dm_rS.lup = 0;
    di_LClickTime = -1;
    dm_rS.lhold = 0;
  }
  if (dm_rS.rdown != 0 && di_RDownTime == 0) {
    di_RDownTime = now;
    di_PressX = dm_rS.x;
    di_PressY = dm_rS.y;
  }
  if (di_RDownTime != 0) {
    if (dm_rS.rhold == 0 && dm_rS.rdown != 0) {
      if (now - di_RDownTime > 15) {
        di_RDownTime = 0;
        dm_rS.rhold = 1;
      }
      if (dm_rS.x < di_PressX - 3 || dm_rS.x > di_PressX + 3 ||
          dm_rS.y > di_PressY + 3 || dm_rS.y < di_PressY - 3) {
        di_RDownTime = 0;
        dm_rS.rhold = 1;
      }
    }
  }
  if (dm_rS.rup != 0) {
    if (dm_rS.rhold != 0) {
      dm_rS.rup = 0;
      dm_rS.rhold = 0;
      dm_rS.ldown = 0;
      dm_rS.lhold = 0;
    }
    di_RDownTime = 0;
  }
  if (dm_rS.mdown != 0 && di_MDownTime == 0) {
    di_MDownTime = now;
    di_PressX = dm_rS.x;
    di_PressY = dm_rS.y;
  }
  if (di_MDownTime != 0) {
    if (dm_rS.mhold == 0 && dm_rS.mdown != 0) {
      if (now - di_MDownTime > 15) {
        dm_rS.mhold = 1;
        di_MDownTime = 0;
      }
      if (dm_rS.x < di_PressX - 3 || dm_rS.x > di_PressX + 3 ||
          dm_rS.y > di_PressY + 3 || dm_rS.y < di_PressY - 3) {
        di_MDownTime = 0;
        dm_rS.mhold = 1;
      }
    }
  }
  if (dm_rS.mup != 0) {
    dm_rS.mup = 0;
    if (dm_rS.mhold != 0)
      dm_rS.mhold = 0;
    di_MDownTime = 0;
  }
  if ((dm_rS.lup != dm_P_rec.lup || dm_rS.ldown != dm_P_rec.ldown ||
       dm_rS.lhold != dm_P_rec.lhold || dm_rS.lextra != dm_P_rec.lextra ||
       dm_rS.rup != dm_P_rec.rup || dm_rS.rdown != dm_P_rec.rdown ||
       dm_rS.rhold != dm_P_rec.rhold || dm_rS.mup != dm_P_rec.mup ||
       dm_rS.mdown != dm_P_rec.mdown || dm_rS.mhold != dm_P_rec.mhold ||
       dm_rS.wup != dm_P_rec.wup || dm_rS.wdown != dm_P_rec.wdown)) {
    i = 31;
    while (diinput_Q_arr[i].valid == 0) {
      i--;
      if (i < 0) {
        i = 0;
        break;
      }
    }
    if (i < 31) {
      i++;
      diinput_Q_arr[i] = dm_rS;
      diinput_Q_arr[i].valid = 1;
    }
  }
  dm_P_rec = dm_rS;
}
/* 0x410ed0, with di_SwapLR set, exchange the left / right click and release flags of dm_rS */

void di_SwapButtons(void) {
  DIMOUSEST t;

  if (di_SwapLR != 0) {
    t = dm_rS;
    dm_rS.lup = dm_rS.rup;
    dm_rS.lclick = dm_rS.rclick;
    dm_rS.rclick = t.lclick;
    dm_rS.rup = t.lup;
  }
}
/* 0x410f20, drain the buffered mouse events into dm_rS (axes, wheel, buttons), clamp to the mouse limits, follow the cursor when di_Flags has bit 2, then di_UpdateButtons */

void di_PollMouse(void) {
  DWORD count = 1;
  DIDEVICEOBJECTDATA od;
  POINT pt;
  int v;

  dm_rS.dx = 0;
  dm_rS.dy = 0;
  dm_rS.dz = 0;
  if (di_MouseData == 0)
    return;
  while (1) {
    dm_rS.lclick = 0;
    dm_rS.lup = 0;
    dm_rS.lextra = 0;
    dm_rS.rclick = 0;
    dm_rS.rup = 0;
    dm_rS.mclick = 0;
    dm_rS.mup = 0;
    dm_rS.wdown = 0;
    dm_rS.wup = 0;
    v = di_MouseData->lpVtbl->GetDeviceData(di_MouseData, sizeof(od), &od, &count, 0);
    if (v < 0 || count == 0)
      break;
    switch (od.dwOfs) {
    case 0:
      dm_rS.dx = (int)((float)(kb_Base * 0.00390625f) * (int)od.dwData);
      dm_rS.x += dm_rS.dx;
      break;
    case 4:
      dm_rS.dy = (int)((float)(kb_Base * 0.00390625f) * (int)od.dwData);
      dm_rS.y += dm_rS.dy;
      break;
    case 8:
      v = (kb_Base * (int)od.dwData) >> 8;
      if (v > 0)
        dm_rS.wup = 1;
      else if (v < 0)
        dm_rS.wdown = 1;
      dm_rS.z += v;
      dm_rS.dz = v;
      di_UpdateButtons();
      break;
    case 0xc:

      if (od.dwData & 0x80) {
        dm_rS.ldown = 1;
        dm_rS.lup = 0;
        if (dm_L.rhold == 0)
          dm_rS.lclick = 1;
        di_SwapButtons();
        di_UpdateButtons();
      }
      if ((od.dwData & 0x80) == 0) {
        dm_rS.lup = 1;
        dm_rS.ldown = 0;
        di_SwapButtons();
        di_UpdateButtons();
      }
      break;
    case 0xd:

      if (od.dwData & 0x80) {
        dm_rS.rdown = 1;
        dm_rS.rup = 0;
        dm_rS.rclick = 1;
        di_SwapButtons();
        di_UpdateButtons();
      }
      if ((od.dwData & 0x80) == 0) {
        dm_rS.rup = 1;
        dm_rS.rdown = 0;
        di_SwapButtons();
        di_UpdateButtons();
      }
      break;
    case 0xe:

      if (od.dwData & 0x80) {
        dm_rS.mdown = 1;
        dm_rS.mup = 0;
        dm_rS.mclick = 1;
        di_SwapButtons();
        di_UpdateButtons();
      }
      if ((od.dwData & 0x80) == 0) {
        dm_rS.mup = 1;
        dm_rS.mdown = 0;
        di_SwapButtons();
        di_UpdateButtons();
      }
      break;
    }
  }
  if (dm_rS.x < di_MinX)
    dm_rS.x = di_MinX;
  if (dm_rS.x > di_MaxX)
    dm_rS.x = di_MaxX;
  if (dm_rS.y < di_MinY)
    dm_rS.y = di_MinY;
  if (dm_rS.y > di_MaxY)
    dm_rS.y = di_MaxY;
  if (di_Flags & 4) {
    GetCursorPos(&pt);
    ScreenToClient(di_Hwnd, &pt);
    if (di_Absolute == 0) {
      dm_rS.x += pt.x - dm_L.x;
      dm_rS.y += pt.y - dm_L.y;
      pt.x = dm_L.x;
      pt.y = dm_L.y;
      ClientToScreen(di_Hwnd, &pt);
      SetCursorPos(pt.x, pt.y);
      di_UpdateButtons();
      return;
    }
    dm_rS.x = max(di_MinX, min(pt.x, di_MaxX));
    dm_rS.y = max(di_MinY, min(pt.y, di_MaxY));
  }
  di_UpdateButtons();
}
/* 0x4112e0, drain the buffered keyboard events into kb_Down / kb_Hit_str, remember the last key and repeat it while it is held */

void di_PollKeyboard(void) {
  DWORD count;
  DIDEVICEOBJECTDATA od;
  int hr;

  dii_Last = 0;
  while (1) {
    count = 1;
    hr = di_Kbd->lpVtbl->GetDeviceData(di_Kbd, sizeof(od), &od,
                                            &count, 0);
    if (hr < 0 || count == 0)
      break;
    if (od.dwData & 0x80) {
      if (di_Disabled == 0) {
        dii_Last = (unsigned char)od.dwOfs;
        kb_Down[dii_Last] = 1;
      }
    } else if (di_Disabled == 0) {
      kb_Down[od.dwOfs] = 0;
      kb_Hit_str[od.dwOfs] = 1;
    }
  }
  if (dii_Last != 0) {
    kb_RepeatTime = tb_Calls + 9;
    kb_RepeatKey.b = dii_Last;
  }
  if (kb_RepeatKey.b != 0) {
    if (dii_Last == 0 && kb_Down[kb_RepeatKey.i & 0xff] != 0 &&
        tb_Calls > kb_RepeatTime + 5) {
      kb_RepeatTime = tb_Calls;
      dii_Last = kb_RepeatKey.b;
    }
    if (kb_Down[kb_RepeatKey.i & 0xff] == 0) {
      kb_RepeatKey.b = 0;
      kb_RepeatTime = 0x4e729fff;
    }
  }
}
/* 0x4113f0, set the mouse position in dm_P_rec, dm_rS and dm_L and on the cursor when not absolute */

void di_SetMousePos(int x, int y) {
  dm_P_rec.x = (short)x;
  dm_P_rec.y = (short)y;
  dm_rS.x = dm_P_rec.x;
  dm_rS.y = dm_P_rec.y;
  dm_L.x = dm_P_rec.x;
  dm_L.y = dm_P_rec.y;
  if (di_Absolute == 0)
    SetCursorPos(x, y);
}
/* 0x411440: latch the next queued mouse event into dm_L */

void di_GetMouse(void) {
  int i;

  if (di_Absolute != 0) {
    dm_L.x = dm_P_rec.x;
    dm_L.y = dm_P_rec.y;
    dm_L.z = dm_P_rec.z;
  }
  i = 0;
  dm_L.lup = 0;
  dm_L.lclick = 0;
  dm_L.rup = 0;
  dm_L.rclick = 0;
  dm_L.mup = 0;
  dm_L.mclick = 0;
  for (; i < 32; i++) {
    if (diinput_Q_arr[i].valid != 0) {
      dm_L.lup = diinput_Q_arr[i].lup;
      dm_L.ldown = diinput_Q_arr[i].ldown;
      dm_L.lhold = diinput_Q_arr[i].lhold;
      dm_L.lclick = diinput_Q_arr[i].lclick;
      dm_L.lextra = diinput_Q_arr[i].lextra;
      dm_L.rup = diinput_Q_arr[i].rup;
      dm_L.rdown = diinput_Q_arr[i].rdown;
      dm_L.rhold = diinput_Q_arr[i].rhold;
      dm_L.rclick = diinput_Q_arr[i].rclick;
      dm_L.mup = diinput_Q_arr[i].mup;
      dm_L.mdown = diinput_Q_arr[i].mdown;
      dm_L.mhold = diinput_Q_arr[i].mhold;
      dm_L.mclick = diinput_Q_arr[i].mclick;
      dm_L.wup = diinput_Q_arr[i].wup;
      dm_L.wdown = diinput_Q_arr[i].wdown;
      dm_L.dx = diinput_Q_arr[i].dx;
      dm_L.dy = diinput_Q_arr[i].dy;
      dm_L.dz = diinput_Q_arr[i].dz;
      diinput_Q_arr[i].valid = 0;
      di_PollKeyboard();
      return;
    }
  }
  di_PollKeyboard();
}
/* 0x4115b0, clear the click / button events selected by mask in dm_L and dm_P_rec (left and right swapped when di_SwapLR) */

void di_ClearEvents(unsigned char mask) {
  if (di_SwapLR != 0) {
    if (mask & 1) {
      dm_L.rclick = 0;
      dm_P_rec.rclick = 0;
    }
    if (mask & 2) {
      dm_L.rup = 0;
      dm_P_rec.rup = 0;
    }
    if (mask & 4) {
      dm_L.rdown = 0;
      dm_P_rec.rdown = 0;
    }
    if (mask & 8) {
      dm_L.lclick = 0;
      dm_P_rec.lclick = 0;
    }
    if (mask & 0x10) {
      dm_L.lup = 0;
      dm_P_rec.lup = 0;
    }
    if (mask & 0x20) {
      dm_L.ldown = 0;
      dm_P_rec.ldown = 0;
    }
  } else {
    if (mask & 1) {
      dm_L.lclick = 0;
      dm_P_rec.lclick = 0;
    }
    if (mask & 2) {
      dm_L.lup = 0;
      dm_P_rec.lup = 0;
    }
    if (mask & 4) {
      dm_L.ldown = 0;
      dm_P_rec.ldown = 0;
    }
    if (mask & 8) {
      dm_L.rclick = 0;
      dm_P_rec.rclick = 0;
    }
    if (mask & 0x10) {
      dm_L.rup = 0;
      dm_P_rec.rup = 0;
    }
    if (mask & 0x20) {
      dm_L.rdown = 0;
      dm_P_rec.rdown = 0;
    }
  }
}
