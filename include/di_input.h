/* di_input.c -- original file name unknown: registry helpers ("Software\Ahead Entertainment\"), the
   keyboard scan code map and DirectInput (mouse device 0x1467360, keyboard device 0x14673cc). Starts at
   0x4103a0 (after the sound command registration, sndc.c) and ends at 0x411680 (d3_tools.c).
   Names are ours. */
#ifndef UNK_4103A0_H
#define UNK_4103A0_H

#include <windows.h>
#include <dinput.h>

/* DirectInput mouse state, 0x4c bytes: the working state dm_rS (0x14673e0), the latched state dm_L
   (0x1467380), the previous state dm_P_rec (0x14683c0) and the 32-entry event queue diinput_Q_arr (0x1467440).
   The union of two 3-short views at +0x00 is ours: no code reads vx / vy / vz, and volatile is not needed, but
   without the union VC6 allocates registers differently in functions of units that include this header,
   even ones that never touch a DIMOUSEST (gm_RefreshGoodsLists 0x4ff190; also ai_TutorialInitChapter2 / 3,
   ai_CharInfoPanel, tl's cm_RunTrial).
   Only DIMOUSEST holding a union of two anonymous structs of three members each matches (the names, and which
   three shorts, do not matter; one view, two or four extra members, an array view or a separate type do not):
   the original's definition of this struct had some shape we do not know. */
typedef struct {
  union {
    struct {
      short x, y, z; /* +0x00 */
    };
    struct {
      short vx, vy, vz; /* +0x00: a second view of x, y, z that no code uses (ours, see above) */
    };
  };
  short dx, dy, dz;                      /* +0x06 */
  int lup, ldown, lhold, lclick, lextra; /* +0x0c: left button */
  int rup, rdown, rhold, rclick;         /* +0x20: right button */
  int mup, mdown, mhold, mclick;         /* +0x30: middle button */
  int wdown, wup;                        /* +0x40: wheel */
  int valid;                             /* +0x48: queue entry in use */
} DIMOUSEST;

extern int kb_Base; /* 0x5f3234, initial 0x200 (mouse speed) */
extern int
    di_SwapLR; /* 0x6310c4, swap the left / right buttons; cleared on every option apply */
extern unsigned short kb_Map_tbl[512];    /* 0x1467dc0 */
extern DIMOUSEST dm_L;                /* 0x1467380 */
extern DIMOUSEST dm_rS;                /* 0x14673e0 */
extern DIMOUSEST dm_P_rec;                /* 0x14683c0 */
extern DIMOUSEST diinput_Q_arr[32];            /* 0x1467440 */
/* The game's key codes are DirectInput keyboard scan codes (the DIK_* macros of <dinput.h>, included above):
   kb_Down / kb_Hit_str are indexed by them and dii_Last holds the last one pressed. */
extern unsigned char kb_Down[512];    /* 0x14681c0 */
extern unsigned char kb_Hit_str[512]; /* 0x1468420 */
extern volatile int tb_Calls;         /* 0x6333d8, timer callbacks */

#include "reg.h"       /* the registry helpers (reg.c, 0x4103a0 .. 0x4104e0) */
int kb_BuildMap(void); /* 0x4104e0 */
unsigned char kb_FindKey(int shift, int ctrl, int alt,
                         signed char code);     /* 0x410560 */
void kb_SetBase(int v);                         /* 0x410610 */
void di_ClearButtons(void);                     /* 0x410620 */
void di_ClearAxes(void);                        /* 0x410690 */
void di_Error(int unk, int hr, char *fmt, ...); /* 0x4106d0 */
int di_AcquireMouse(int on);                    /* 0x410710 */
int di_AcquireKeyboard(int on);                 /* 0x410740 */
int di_Init(
    HWND hwnd, HINSTANCE hinst,
    unsigned int
        flags); /* 0x410770, flags 1 kbd exclusive, 2 mouse background, 4 cursor */
void di_Exit(void);                      /* 0x410a50 */
void di_UpdateButtons(void);             /* 0x410ac0 */
void di_SwapButtons(void);               /* 0x410ed0 */
void di_PollMouse(void);                 /* 0x410f20 */
void di_PollKeyboard(void);              /* 0x4112e0 */
void di_SetMousePos(int x, int y);       /* 0x4113f0 */
void di_GetMouse(void);                  /* 0x411440 */
void di_ClearEvents(unsigned char mask); /* 0x4115b0 */

/* declared in other units' headers before (moved to the owner) */
extern int di_Absolute;       /* 0x5f3240 */
extern unsigned char dii_Last; /* 0x1468410, the DIK_* code of the last key pressed (0: none) */
extern int di_GuiClick;       /* 0x6310bc */
extern int di_MaxY;           /* 0x5f323c */
extern int di_MinY;           /* 0x6310b4 */

#endif
