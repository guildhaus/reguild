/* menu.c -- the screen / front-end module (0x5d33b0 .. 0x5d9de0; no leaked name): the file selector,
   the save / load windows, the options reader / writer and screens, the options menu, credits, pause and
   message filter, the gypsy / tailor contact windows. The poker windows 0x5d9de0.. are their own object
   (pokerwin.c: the plain block ai_PokerUi 0x62dda0 follows this unit's last string, data layout s11).
   Start (plausible): its first literal "%s_%s" 0x62d7d8 follows the previous unit's last literal "special_uni"
   0x62d6bc and the subject changes from the action records of the table 0x62c420 to the screens. End: the
   end of the game code (the last function 0x5dd100 returns at 0x5dd3d6, nop fill to 0x5dd3e0); dinput.lib's
   c_dfDIKeyboard / c_dfDIMouse object tables follow, library data (config/symbols/game_range.toml).
   Open: d2.h is not included yet: the unit declares d2_ScreenSurf / d2_Inputs_arr / d2_LockSurface / d2_UnlockSurface
   itself with d2.h's types (D2SURF, D2INPUT from d2_types.h); the fades are d2_types.h's D2FADE.
   Open: not included yet (dcp headers conflicts menu HEADER): ch.h cm.h d2.h d3_int_io.h gfx.h; held by
   own declarations that differ from the owner's: d2_ScreenSurf,
   d2_Inputs_arr, d2_LockSurface, d2_UnlockSurface, ch_List, d3io_Lod.
   Data: the four floor option bytes 0x6f35c8 .. 0x6f35cb are objects of their own (ai_GfxFloor, ai_GfxCameraLimits,
   ai_GfxFloorLod, ai_GfxCharDetail): ai_ApplyGfxOptions reads 0x6f35c9 as a byte (mov al, byte ptr) where a union gives a dword load.
   unit of rea 8cef7d5b (src/game/unk_5d33b0.c); boundaries in decl/text.dcl */
#include "txt_views.h"
#include <windows.h>
#include <ddraw.h>
#include <stdio.h>
#include <string.h>
#include "vfs.h"
#include "di_input.h"
#include "f3snd.h"
#include "tb.h"
#include "d3.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "surf.h"
#include "menu.h"
#include "sv_t.h"
#include "lc.h"
#include "data_views.h"
#include "d2_types.h" /* D2OBJ, D2WIN, D2PIC: the records of d2_Objs, d2_LastWindowPtr, d2_Pics */
#include "ls.h" /* ls_SavePath */
#include "ahm.h"
#include "ai.h"
#include "amt.h"
#include "anm.h"
#include "bio.h"
#include "d3_interface.h"
#include "d3s.h"
#include "f3gm.h"
#include "f3init.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "msx.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "poker.h"
#include "mission.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "dd_vesa.h"
#include "ch.h"
int util_Random(
    unsigned short
        n); /* 0x42ec00, tr.c (its two calls here store the result into AITIME.hour, a 16-bit field: the 16-bit declaration of the other units compiles the same) */

extern OPTIONBYTES ai_GfxResolution;
/* full rebuild: the symbols whose original addresses the code above spells literally */

extern struct D2OBJ *d2_Objs_ptr; /* 0xf8f080, d2.h: D2OBJ * */
extern struct D2WIN *
    d2_LastWindowPtr; /* 0x6ed980, d2.h: the window a screen works in (created last) */

int sprintf(char *buf, const char *fmt,
            ...); /* 0x5de652, the CRT's sprintf (no CRT symbol available) */
/* 0x5d33b0, the file list of a directory (256 B): lists the files of dirPath whose extension equals ext
   (compared case-insensitively) into records (0x210 bytes each: the name at +9, the full
   "<dirPath>/<name>" path at +0x109 with its extension cut off; the 9 bytes in front of the name are the
   caller's slot header). vfs_FindDir (dirPath, vfs_Root) gives the directory; each name is copied and
   formatted with "%s/%s" (0x62d7d8). Returns the number of entries written. */

int ai_ListFiles(char *dirPath, const char *ext, FILEREC *records) {
  VFSDIR *dir;
  VFSENTRY *entry;
  char foundExt[0x20];
  char *dot;
  char *out;
  int i;
  int count;

  dir = vfs_FindDir(dirPath, vfs_Root);
  if (dir == 0)
    return 0;
  count = 0;
  i = 0;
  if (i < dir->nentries) {
    out = records->name;
    do {
      entry = &dir->entries[i];
      dot = strrchr(entry->name, '.');
      if (dot != 0)
        strncpy(foundExt, dot, 0x20);
      if (strcmpi(foundExt, ext) == 0) {
        strcpy(out, entry->name);
        sprintf(out + 0x100, "%s/%s", dirPath, entry->name);
        dot = strrchr(out, '.');
        if (dot != 0)
          *dot = '\0';
        count++;
        out += sizeof(FILEREC);
      }
      i++;
    } while (i < dir->nentries);
  }
  return count;
}

int d2_GetWinObj(int view, int idx, int k);
/* Callees whose units have no header here (type debt: the canonical prototypes live in d2.h, f3gm.c,
   gv.h, cm.h and he.h; the pointer views follow this TU's declarations). */
int d2_GetViewWin(
    int view,
    int i); /* 0x475ff0, d2.h: window i of a view, -1 if out of range */
void cm_SendProofExecuted(
    int record,
    int character); /* 0x4c4ed0, cm.c: message 0x24, the pair (character,
             record) into the executed table 0x91b6e0 */
int d2_GetObjValue(int obj);
#ifdef DCP_TARGET_tl
int d2_CreateWinText(int x, int y, char *text, int win);
#else
int d2_CreateWinText(short x, short y, char *text, int win);
#endif
void d2_SetObjText(int obj, char *text);
char *itoa(int, char *, int); /* 0x5e56c4, the library's integer to text (base 10 here) */
void d2_SetObjFont(int obj, int font); /* 0x4760b0 */
#ifdef DCP_TARGET_tl /* d2.h's D2CLICK_TEXT (this unit does not include d2.h): the id of a plain text link */
#define D2CLICK_TEXT 2
#else
#define D2CLICK_TEXT 0
#endif

/* The file and save slot rows hand d2_CreateWinText / d2_CreateChildWindow their y and width as shorts: the TL
   computes them in 16 bits and sign-extends them for its int parameters (ai_FilePickWindow tl:0x5c1211,
   ai_FillSaveSlots tl:0x5c17b3 and its three other rows); the exe's parameters are shorts, so the cast is the
   identity there (one text for both). */
#define MENU_SHORT(v) ((short)(v))
/* 0x5d34b0, the file selector window "menu\fileselector": lists the files of dir with the extension ext
   (ai_ListFiles, up to 32) under the caption, with their count. With bit 0 of flags a click on a file writes
   "<dir>\<name><ext>" into out and returns 1; without it the click puts the name into the name input
   (preset TXT_OPTIONEN_FILESELECTOR_NEW1) and the button 0x1ccc writes the input's name into out and returns 1. A right
   click leaves (0). mask is the frame pump's mask (sv_RunFrame) */
int ai_FilePickWindow(unsigned mask, int flags, char *caption, char *dir,
                      char *ext, char *out) {
  FILEREC recs[32];
  char num[0x20];
  int win;
  int n;
  int i;
  int ctrl;
  int input;
  int count;
  int okBtn;
  int slidA;
  int slidB;
  int direct;
  int ret;

  input = -1;
  count = -1;
  okBtn = -1;
  ret = 0;
  win = d2_OpenForm(0, 0, "menu\\fileselector");
  d2_CentreViewWindows(win);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(win, 2);
  io_PrintText((intptr_t)caption);
  d2_SetForm(win, 0);
  sv_CreateScrollButtons(0x140, 0x100, d2_LastWindow, d2_GetViewWin(win, 1),
                         0x18, &slidA, &slidB, &count);
  memset(recs, 0, sizeof(recs));
  n = ai_ListFiles(dir, ext, recs);
  direct = flags & 1;
  if (direct == 0) {
    d2_SetForm(win, 3);
    okBtn = d2_GetWinObj(win, 3, io_PrintText(TXT_OPTIONEN_FILESELECTOR_NEW0));
    d2_SetForm(win, 0);
    input = d2_GetWinObj(win, 0, 0);
    d2_SetObjValue(input, txt_Ptrs[TXT_OPTIONEN_FILESELECTOR_NEW1]);
  }
  d2_SetForm(win, 1);
  for (i = 0; i < n; i++) {
    ctrl = d2_CreateWinText(0, MENU_SHORT(i * 0x18), recs[i].name, d2_LastWindow);
    recs[i].ctrl = ctrl;
    d2_Objs_ptr[ctrl].interactive = 1;
    d2_Objs_ptr[recs[i].ctrl].centred = 1;
    d2_Objs_ptr[recs[i].ctrl].w = d2_LastWindowPtr->w;
    d2_Objs_ptr[recs[i].ctrl].style = 3;
  }
  itoa(n, num, 10);
  d2_SetObjText(count, num);
  d2_SetObjFont(count, 0x54);
  while (sv_RunFrame(ai_FilePickWindow, mask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0) {
      for (i = 0; i < n; i++) {
        if (d2_PointerObj == recs[i].ctrl) {
          if (direct != 0) {
            sprintf(out, "%s\\%s%s", dir, recs[i].name, ext);
            sv_PopRequest = 1;
            ret = 1;
          } else {
            d2_SetObjValue(input, recs[i].name);
          }
          break;
        }
      }
    }
    if (d2_ClickId != -1 && d2_PointerObj == okBtn) {
      if (direct == 0)
        sprintf(out, "%s\\%s%s", dir, (char *)d2_GetObjValue(input), ext);
      sv_PopRequest = 1;
      ret = 1;
    }
  }
  d2_CloseView(win);
  return ret;
}

void d2_RadioAdd(int g, int obj);
void d2_RaiseViewWindows(int view);

/* clang-format off */
#define ai_MessageBoxOpen (ai_GfxResolution.byte[1])  /* 0x6f2f95, 1 while ai_MessageBox runs (a second box returns 0 at once) */
/* clang-format on */

/* 0x5d3810, shows the message box with the text `text` (io_PrintText) and waits for its answer: the form by the
   flags (2 "misc\Messagebox_Autosize", 0x10 _BIG, 0x20 _VERY_BIG, 0x100 _NONE_PERGA on form page 1, else
   "misc\Messagebox"); 8 pumps with the mask 0x717c6 instead of the frame's own (less the bits 0x38), 0x40 raises
   the windows every frame, 4 closes the box 500 ms after it opened. Every control of the window but the type 0x40
   ones joins a radio group the keys walk; the button 0 answers 1 (yes), the button 1 answers 0, a right click
   closes it. Returns the answer, 0 when another box is open. */
int ai_MessageBox(intptr_t text, int flags) {
  int win;
  int list;
  int id;
  int i;
  int ret;
  unsigned mask;
  unsigned long start;

  start = d3_Time;
  ret = 0;
  if (ai_MessageBoxOpen != 0)
    return 0;
  mask = sv_FrameMask & ~0x38;
  if ((flags & 2) != 0)
    win = d2_OpenForm(0, 0, "misc\\Messagebox_Autosize");
  else if ((flags & 0x10) != 0)
    win = d2_OpenForm(0, 0, "misc\\Messagebox_BIG");
  else if ((flags & 0x20) != 0)
    win = d2_OpenForm(0, 0, "misc\\Messagebox_VERY_BIG");
  else if ((flags & 0x100) != 0) {
    win = d2_OpenForm(0, 0, "misc\\Messagebox_NONE_PERGA");
    d2_SetForm(win, 1);
  } else
    win = d2_OpenForm(0, 0, "misc\\Messagebox");
  if ((flags & 8) != 0)
    mask = 0x717c6;
  io_PrintText(text);
  d2_CentreViewWindows(win);
  ai_MessageBoxOpen = 1;
  list = d2_CreateRadioGroup(0);
  for (i = 0; i < d2_LastWindowPtr->nobjs; i++) {
    id = d2_LastWindowPtr->objs[i];
    if (d2_Objs_ptr[id].type != 0x40)
      d2_RadioAdd(list, id);
  }
  while (sv_RunFrame(ai_MessageBox, mask) != 0) {
    d2_MenuNavigate(list);
    if ((flags & 0x40) != 0)
      d2_RaiseViewWindows(win);
    if (d2_ClickId != D2CLICK_TEXT) {
      if (d2_ClickId == 1) {
        sv_PopRequest = 1;
        ret = 0;
      }
    } else {
      sv_PopRequest = 1;
      ret = 1;
    }
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if ((flags & 4) != 0 && d3_Time > start + 500)
      sv_PopRequest = 1;
  }
  ai_MessageBoxOpen = 0;
  d2_RadioClear(list);
  d2_CloseView(win);
  return ret;
}
/* the two records 0x5d3ab0 builds: the request (a file entry of ai_ListFiles, or an empty slot) and one slot
   of the save / load window, which ai_RegisterSaveSlot (0x5d3a00) fills with a copy of the request */
#pragma pack(push, 1)
typedef struct SAVESLOTVIEW { /* 0x220, one slot of the save / load window */
  unsigned char
      kind; /* +0x00, the slot kind (ls_SaveSlot for a registered save) */
  char pad01[3];
  int obj;            /* +0x04, the slot's caption text object, -1 = none */
  int win;            /* +0x08, the slot's child window, -1 = free */
  unsigned char used; /* +0x0c, 1: a filled slot, 0: an empty one */
  char pad0d[3];
  FILEREC
  req; /* +0x10, the request ai_RegisterSaveSlot copied: req.name the caption,
          req.title the save's title (the header's +0x9c) */
} SAVESLOTVIEW; /* 0x220 */
#pragma pack(pop)

/* 0x5d3a00, puts the save request req into its slot of the save / load window: the request named "QUICKSAVE"
   takes the slot 1 and "AUTOSAVE" the slot 0 whatever slot says, and the slots 0 / 1 take no other name (a
   case-insensitive compare); a free slot (win -1) gets the kind byte and a copy of the request. Returns the
   slot, -1 when it is taken, the name does not fit it or slot is -1. count (0x10) is not read. */

int ai_RegisterSaveSlot(int count, SAVESLOTVIEW *slots, int slot,
                        FILEREC *req) {
  char *name;

  name = req->name;
  if (strcmpi(name, "QUICKSAVE") == 0)
    slot = 1;
  else if (strcmpi(name, "AUTOSAVE") == 0) {
    slot = 0;
    /* @original: this path compares the name with "AUTOSAVE" a second time (the original's third
       strcmpi call runs here too); VC6 merges this copy into the slot 0 check below */
    if (strcmpi(name, "AUTOSAVE") != 0)
      slot = -1;
  } else if (slot == 0) {
    if (strcmpi(name, "AUTOSAVE") != 0)
      slot = -1;
  }
  if (slot == 1 && strcmpi(name, "QUICKSAVE") != 0)
    slot = -1;
  else if (slot != -1) {
    if (slots[slot].win != -1)
      return -1;
    slots[slot].kind = slot;
    slots[slot].req = *req;
  }
  return slot;
}

/* views of d2.h's D2OBJ / D2INPUT (d2.h is not included yet: the unit's own d2_* declarations disagree with
   d2.h's, see the lead comment) */

extern D2INPUT d2_Inputs_arr[0x80];         /* 0xfa6020, d2.h */
extern int d2_FontHeight_val;               /* 0xf8f084, d2.h */
extern struct D2INPUT *d2_FocusedInput; /* 0x6ed9dc, d2.h: D2INPUT * */
int d2_WinCreateSlider(int x, int y, int pic, char *caption,
                       int win);       /* 0x46bf10, d2.h: D2OBJ *d2_Objs_ptr */
void d2_SetObjWidth(int obj, short w); /* 0x46c260, d2.h */
int d2_OpenInput(int x, int y, int w, int h,
                 unsigned char flags); /* 0x46a110 */
void d2_RemoveObj(int obj);            /* 0x46e710 */
void d2_SetObjMax(int obj, int v); /* 0x475f40 */

/* d2's window records, as d2.c defines them (D2WIN, d2_types.h) */
extern D2WIN d2_WinsTbl[]; /* 0xf8f120, d2.h: D2WIN d2_WinsTbl[0x61] */
/* clang-format off */
int d2_CreateWindow(); /* 0x472390, d2.c; @original why: d2_CreateWindow is a K&R definition, the original's calls push movsx-promoted ints (byte-matched d2_CreateChildWindow) */
/* clang-format on */
void d2_PlaceWindowScaled(int win, int flags); /* 0x475730, d2.c */
int d2_RemoveWindow(int win);                  /* 0x472ce0, d2.c */
#ifdef DCP_TARGET_tl /* dwords in the TL (tl:0xfe58f0 / 0xfe58f4, read with mov / fild dword) */
extern int d2_ScreenWidth; /* 0xfb9072, d2.h */
extern int d2_ScreenHVar; /* 0xfb9070, d2.h */
#else
extern short d2_ScreenWidth; /* 0xfb9072, d2.h */
extern short d2_ScreenHVar; /* 0xfb9070, d2.h */
#endif
D2FADE *d2_StartFade(int x, int y, int w, int h, char *name, int dur,
                     unsigned int flags); /* 0x4767d0, d2.h */
void d2_ReleaseFade(D2FADE *f);           /* 0x476860, d2.h */
void d2_ClearScreen(void);                /* 0x46e990, d2.h */
void d2_ShowPicture(int pic);             /* 0x46cfd0, d2.h */
void d2_FocusInput(int obj);  /* 0x478320 */

#ifdef DCP_TARGET_tl
int d2_CreateChildWindow(int x, int y, int w, int h, unsigned int flags,
                         int win); /* 0x472aa0, d2.h */
#else
int d2_CreateChildWindow(short x, short y, short w, short h, unsigned int flags,
                         int win); /* 0x472aa0, d2.h */
#endif
int d2_WinOpenRaw(int x, int y, int w, int h, void *src,
                  int win); /* 0x46c390, d2.h */
#ifdef DCP_TARGET_tl
int d2_WinOpenPic(int x, int y, int pic,
                  int win); /* 0x4731d0, d2.h: creates a picture object */
#else
int d2_WinOpenPic(short x, short y, int pic,
                  int win); /* 0x4731d0, d2.h: creates a picture object */
#endif
void d2_EnableObject(
    int obj,
    int on); /* 0x475aa0, d2.h: enables / disables an object and its items */

OPTIONBYTES ai_GfxResolution = {0}; /* 0x6f2f94: byte 0 cur_res */
MENUOPTIONS
ai_Options; /* 0x6f35c0 .. 0x6f3670, the profile's option values (menu_types.h: the old names are its field macros) */
extern int ai_Rivals[7];
extern char ai_OptionsFileArray[288];
typedef struct SCREENMODE { /* 8 bytes, a screen mode of the table 0x62d7b8 */
  int w;                    /* +0x0, the width */
  int h;                    /* +0x4, the height */
} SCREENMODE;
unsigned char
    menu_UnreadData[240] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x32, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00,
                            0x01, 0x00, 0x01, 0x01, 0x01, 0x14, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x01, 0x02, 0x00, 0x02, 0x00, 0x02,
                            0x02, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01,
                            0x00, 0x01, 0x00, 0x01, 0x01, 0x02, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00}; /* 0x62d6c8, menu's first .data datum (after lcamt's last literal "special\uni" 0x62d6bc): no instruction operand or image dword points into it */
SCREENMODE ai_ScreenModes[3] = {
    {800, 600},
    {1024, 768},
    {1152, 864}}; /* 0x62d7b8, the 800x600 / 1024x768 / 1152x864 modes */
int ai_ScreenModeW =
    800; /* 0x62d7d0, the width of the mode ai_GfxResolution picks */
int ai_ScreenModeH = 600; /* 0x62d7d4, its height */

/* 0x5d3ab0, fills the 16 slots of a save / load window (1488 B): view / form the window's form
   (d2_SetForm), slots the 16 slot records, files the 0x210-byte file list buffer and dir the save
   directory. The slots are cleared and marked free (-1), then ai_ListFiles (dir, ".SAV") lists the
   saved games (at most 16): each entry's file (the path at +0x109) is opened, its header read
   (ls_ReadSaveHeader); a map-only save (flags bit 2) is skipped. ai_RegisterSaveSlot puts the entry
   into a free slot, which gets a child window, its caption (the save's title) and the save's date,
   money and difficulty (the texts 0x1cc5 / 0x1cc6, the difficulty name 0x14413f0). A second pass over
   the 16 records gives every still free slot an empty-slot caption ("Slot %i" 0x14414e0), the screen
   image 0x766320 and the text 0x1cc7. Returns nothing. */
void ai_FillSaveSlots(int view, int form, SAVESLOTVIEW *slots, FILEREC *files,
                      char *dir, int reserved) {
  LSHDR hdr;
  char timebuf[0x40];
  FILEREC req;
  FILEREC *rec;
  int n;
  int i;
  int slot;
  VFSFILE *file;
  int k;

  (void)reserved;
  memset(slots, 0, 0x2100);
  for (i = 0; i < 0x10; i++) {
    slots[i].obj = -1;
    slots[i].win = -1;
  }
  n = ai_ListFiles(dir, ".SAV", files);
  if (n > 0x10)
    n = 0x10;
  for (k = 0; k < n; k++) {
    rec = files + k;
    file = vfs_Tfopen(rec->path, "rb", vfs_Root);
    if (file == 0)
      continue;
    if (ls_ReadSaveHeader(file, &hdr) == 0 || (hdr.flags & 2) != 0) {
      vfs_fclose(file);
      continue;
    }
    vfs_fclose(file);
    slot = ai_RegisterSaveSlot(0x10, slots, hdr.slot, rec);
    if (slot == -1)
      continue;
    d2_SetForm(view, form);
    slots[slot].win = d2_CreateChildWindow(
        0, MENU_SHORT(slot * 0x82), MENU_SHORT(d2_LastWindowPtr->w - 0x10), 0x82, 0x10, d2_LastWindow);
    d2_WinsTbl[slots[slot].win].font = 0x54;
    slots[slot].obj = d2_CreateWinText(0xa8, -2, hdr.title, d2_LastWindow);
    d2_SetObjFont(slots[slot].obj, 0x53);
    {
      char *src = hdr.title;
      char *dst = slots[slot].req.title;

      while ((*dst++ = *src++))
        ;
    }
    slots[slot].used = 1;
    if (ls_Version >= 0x10028) {
      for (i = 0; i < 0x78; i++) {
        ai_ScrImage_arr[i * 0xa0] = 0;
        ai_ScrImage_arr[i * 0xa0 + 0x9f] = 0;
      }
      for (i = 0; i < 0xa0; i++) {
        ai_ScrImage_arr[i] = 0;
        ai_ScrImage_arr[0x4a60 + i] = 0;
      }
      d2_WinOpenRaw(0, 0, 0xa0, 0x78, ai_ScrImage_arr, d2_LastWindow);
    }
    d2_Objs_ptr[slots[slot].obj].interactive = 1;
    d2_Objs_ptr[slots[slot].obj].w = d2_LastWindowPtr->w - 0xa0;
    d2_Objs_ptr[slots[slot].obj].style = 3;
    d2_CreateChildWindow(0xa4, 0x12, MENU_SHORT(d2_LastWindowPtr->w - 0xb0), 0x6e, 0x10,
                         d2_LastWindow);
    d2_WinsTbl[d2_LastWindow].font = 0x54;
    d2_WinsTbl[d2_LastWindow].mt = 0;
    sprintf(timebuf, "%i%c", hdr.worth, 0x11);
    io_PrintText(TXT_OPTIONEN_LOAD_GAME_SLOT_INFO, hdr.player,
                 hdr.time.year + 0x578, hdr.time.hour, hdr.time.min % 0x3c);
    io_PrintText(TXT_OPTIONEN_LOAD_GAME_SLOT_INFO + 1,
                 (hdr.char09 ? TXT_TITEL_WEIBLICH : TXT_TITEL_MAENNLICH) +
                     hdr.char0d,
                 hdr.charText1, (hdr.char09 ? 0x18f : 0x130) + hdr.char164,
                 (hdr.char09 ? 0x27b : 0x253) + hdr.char166, timebuf,
                 txt_Ptrs[TXT_OPTIONEN_STUFEN_SCHWIERIGKEIT + hdr.difficulty]);
  }
  memset(ai_ScrImage_arr, 0, 0x9600);
  for (i = 0; i < 0x10; i++) {
    if (slots[i].win != -1)
      continue;
    memset(&req, 0, 0x210);
    sprintf(req.name, txt_Ptrs[TXT_OPTIONEN_LOAD_GAME_SLOT_INFO_LEER + 1], i);
    slot = ai_RegisterSaveSlot(0x10, slots, i, &req);
    if (slot == -1)
      continue;
    d2_SetForm(view, form);
    slots[slot].used = 0;
    slots[slot].win = d2_CreateChildWindow(
        0, MENU_SHORT(slot * 0x82), MENU_SHORT(d2_LastWindowPtr->w - 0x10), 0x78, 0x10, d2_LastWindow);
    d2_WinsTbl[slots[slot].win].font = 0x54;
    slots[slot].obj =
        d2_CreateWinText(0xa8, 0, slots[slot].req.name, d2_LastWindow);
    d2_SetObjFont(slots[slot].obj, 0x53);
    d2_WinOpenRaw(0, 0, 0xa0, 0x78, ai_ScrImage_arr, d2_LastWindow);
    d2_WinOpenPic(0x3c, 0x20, 0x4fb, d2_LastWindow);
    d2_Objs_ptr[slots[slot].obj].interactive = 1;
    d2_Objs_ptr[slots[slot].obj].w = d2_LastWindowPtr->w - 0xa0;
    d2_Objs_ptr[slots[slot].obj].style = 3;
    d2_CreateChildWindow(0xa4, 0x18, MENU_SHORT(d2_LastWindowPtr->w - 0xb0), 0x60, 0x10,
                         d2_LastWindow);
    d2_WinsTbl[d2_LastWindow].font = 0x54;
    io_PrintText(TXT_OPTIONEN_LOAD_GAME_SLOT_INFO_LEER);
  }
}
/* 0x5d4080, the load-game window (558 B): opens the form "menu\loadgame_new" (d2_OpenForm), places
   its views (d2_PlaceViewWindows 1 / d2_PlaceMainWindow 2), fits the form (sv_FitForm), sets the
   pointer sprite (d2_SetPointerSprite 0, 0), prints the caption 0x1c57 and builds the slider
   (sv_CreateScrollButtons 0x214 x 0x168, step 0x82) of the list control d2_GetViewWin (win, 1); then
   ai_FillSaveSlots (win, 1) fills the 16 slots from "gamedata/saves". The pump sv_RunFrame
   (0x5309a0) runs with this function and the mask of the frame; per frame a mouse event asks the
   screen to pop and, when dm_L.lclick is set, the 16 slots are walked: the slot is hit when the click
   is on its caption object (d2_PointerObj), in its window (d2_HitWindow) or in a control of it (the
   parent object of the clicked window belongs to the slot's window). A hit asks for confirmation
   (ai_MessageBox 0x101) while a game runs, then writes "Gamedata\Saves\<name>.SAV" into main_NetSaveName_str,
   sets the load mode (ai_GameFlags 10) and the pop request and returns 1. Returns 0 otherwise. */

int ai_LoadGameWindow(void) {
  int ret;
  unsigned mask;
  int win;
  int up, bar, down;
  char path[0x104];
  SAVESLOTVIEW slots[0x10];
  FILEREC list[32];
  int i;

  ret = 0;
  mask = sv_FrameMask;
  win = d2_OpenForm(0, 0, "menu\\loadgame_new");
  d2_PlaceViewWindows(win, 1);
  d2_PlaceMainWindow(win, 2);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(0, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT);
  d2_SetForm(0, 0);
  sv_CreateScrollButtons(0x214, 0x168, d2_LastWindow, d2_GetViewWin(win, 1),
                         0x82, &down, &up, &bar);
  ai_FillSaveSlots(win, 1, slots, list, "gamedata/saves", 0);
  while (sv_RunFrame(ai_LoadGameWindow, mask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0) {
      for (i = 0; i < 0x10; i++) {
        if (slots[i].used != 0 && slots[i].win != -1 &&
            (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
             (d2_HitWindow != -1 && d2_Objs_ptr[d2_WinsTbl[d2_HitWindow].parent].win ==
                                        &d2_WinsTbl[slots[i].win]))) {
          if (ai_GameState == 0 ||
              ai_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE],
                  0x101) != 0) {
            sprintf(path, "Gamedata\\Saves\\%s.SAV", slots[i].req.name);
            strcpy(main_NetSaveName_str, path);
            ai_GameFlags = 10;
            sv_PopRequest = 1;
            ret = 1;
          }
          break;
        }
      }
    }
  }
  d2_CloseView(win);
  return ret;
}
/* 0x5d42b0, the window that picks a saved network game to join (520 B): the twin of ai_LoadGameWindow
   (the same form "menu\loadgame_new", the view placement, the fitted form, the pointer sprite, the
   caption 0x1c57, the slider 0x214 x 0x168 (step 0x82) of the list control d2_GetViewWin (win, 1)) with
   ai_FillSaveSlots (win, 1, "gamedata/network", mode 1). The pump sv_RunFrame runs with this function
   and the frame's mask; a mouse event asks the screen to pop, and when dm_L.lclick is set the 16 slots
   are walked (the same hit test as ai_LoadGameWindow: the caption object, the slot's window, or a
   control of it). A hit asks for confirmation (ai_MessageBox 0x101) while a game runs, then copies the
   slot's name into main_NetSaveName_str (the caller opens "gamedata/network/<name>.SAV"), asks the screen to
   pop and returns 1. Returns 0 otherwise. */

int ai_JoinGameWindow(void) {
  int ret;
  unsigned mask;
  int win;
  int up, bar, down;
  SAVESLOTVIEW slots[0x10];
  FILEREC list[32];
  int i;

  ret = 0;
  mask = sv_FrameMask;
  win = d2_OpenForm(0, 0, "menu\\loadgame_new");
  d2_PlaceViewWindows(win, 1);
  d2_PlaceMainWindow(win, 2);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(0, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT);
  d2_SetForm(0, 0);
  sv_CreateScrollButtons(0x214, 0x168, d2_LastWindow, d2_GetViewWin(win, 1),
                         0x82, &down, &up, &bar);
  ai_FillSaveSlots(win, 1, slots, list, "gamedata/network", 1);
  while (sv_RunFrame(ai_JoinGameWindow, mask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0) {
      for (i = 0; i < 0x10; i++) {
        if (slots[i].used != 0 && slots[i].win != -1 &&
            (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
             (d2_HitWindow != -1 && d2_Objs_ptr[d2_WinsTbl[d2_HitWindow].parent].win ==
                                        &d2_WinsTbl[slots[i].win]))) {
          if (ai_GameState == 0 ||
              ai_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE],
                  0x101) != 0) {
            strcpy(main_NetSaveName_str, slots[i].req.name);
            sv_PopRequest = 1;
            ret = 1;
          }
          break;
        }
      }
    }
  }
  d2_CloseView(win);
  return ret;
}
/* 0x5d44c0, an edit field dialog (261 B): opens an input at (x, y) with the font height, font 0x53,
   the text and the focus; the width / max width of its D2INPUT become 0x80 / 0x110 and its maximum
   value 0x1f. The pump runs with this function; Enter (DIK_RETURN) copies the edited text
   (d2_GetObjValue) into text, the mouse event or a lost focus (d2_FocusedInput == 0) only closes the
   dialog; sv_PopRequest asks MASTER to pop the screen. d2_RemoveObj destroys the control at the end.
   Returns 1 when the text was taken over, else 0. */

int ai_EditText(int x, int y, char *text) {
  int id;
  int ret;
  int *input;

  ret = 0;
  id = d2_OpenInput(x, y, 0, d2_FontHeight_val, 1);
  d2_SetObjFont(id, 0x53);
  d2_SetObjValue(id, text);
  d2_FocusInput(id);
  input = &d2_Objs_ptr[id].input;
  d2_Inputs_arr[*input].w = 0x80;
  d2_Inputs_arr[*input].maxw = 0x110;
  d2_SetObjMax(id, 0x1f);
  while (sv_RunFrame(ai_EditText, sv_FrameMask) != 0) {
    if (dii_Last == DIK_RETURN) {
      strcpy(text, (char *)d2_GetObjValue(id));
      sv_PopRequest = 1;
      ret = 1;
    }
    if (dm_L.rup != 0 || d2_FocusedInput == 0)
      sv_PopRequest = 1;
  }
  d2_RemoveObj(id);
  return ret;
}
int cm_SendExSysMessage(unsigned char id, void *msg); /* 0x4c4db0, as in cm.h */
void ai_LeaveGameScreen(void);                        /* 0x5d6fa0, below */
int ai_HasQuicksavePlayer(void);                       /* 0x5d73e0, below */

/* 0x5d45d0, the save window (839 B): the twin of ai_LoadGameWindow (the same form "menu\loadgame_new",
   the view placement, the fitted form, the pointer sprite, the caption 0x1c58, the slider 0x214 x 0x168
   of the list control, ai_FillSaveSlots (win, 1, "gamedata/saves", mode 0)), but the two autosave /
   quicksave slots (0 / 1) are disabled (d2_SetObjEnabled 0) and only the slots 2 .. 15 are clickable.
   The pump sv_RunFrame runs with this function and the frame's mask; a mouse event asks the screen to
   pop and, when dm_L.lclick is set and the list is not scrolling (the window's scrollRemY is 0), the
   slots 2 .. 15 are walked with the hit test of ai_LoadGameWindow. A hit disables the slot object and
   opens the name editor (ai_EditText) at the caption's position on the slot's title; a name that is
   not cancelled (ai_MessageBox 0x101 asks first when "Gamedata\Saves\<name>.SAV" already exists) is
   saved: the file name "Gamedata/saves/GILDE_SAVEGAME_<i>.SAV", the screen image image (0x9600 bytes)
   into ai_ScrImage_arr, ls_SaveSlot = i, the message box 0x14414e8, ls_SaveGame (name, title, 1), the
   pop request. The slot object is enabled again. Returns 0. */
int ai_SaveOptionWindow(int *image) {
  unsigned mask;
  int win;
  int obj;
  int down, up, bar;
  int exists;
  VFSDIR *found;
  int i;
  char path[0x104];
  char name[0x104];
  SAVESLOTVIEW slots[0x10];
  FILEREC list[32];
  int view;

  mask = sv_FrameMask;
  win = d2_OpenForm(0, 0, "menu\\loadgame_new");
  d2_PlaceViewWindows(win, 1);
  d2_PlaceMainWindow(win, 2);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(0, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 1);
  d2_SetForm(0, 0);
  sv_CreateScrollButtons(0x214, 0x168, d2_LastWindow, d2_GetViewWin(win, 1),
                         0x82, &down, &up, &bar);
  ai_FillSaveSlots(win, 1, slots, list, "gamedata/saves", 0);
  d2_SetObjEnabled(slots[0].obj, 0);
  d2_SetObjEnabled(slots[1].obj, 0);
  obj = d2_GetViewWin(win, 1);
  while (sv_RunFrame(ai_SaveOptionWindow, mask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0 && d2_WinsTbl[obj].scrollRemY == 0) {
      for (i = 2; i < 0x10; i++) {
        if (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
            (d2_HitWindow != -1 && d2_Objs_ptr[d2_WinsTbl[d2_HitWindow].parent].win ==
                                       &d2_WinsTbl[slots[i].win])) {
          exists = 0;
          sprintf(path, "Gamedata\\Saves\\%s.SAV", slots[i].req.name);
          if (vfs_FindFile(path, vfs_Root, &found) != 0)
            exists = 1;
          d2_EnableObject(slots[i].obj, 0);
          if (ai_EditText(d2_Objs_ptr[slots[i].obj].x, d2_Objs_ptr[slots[i].obj].y,
                          slots[i].req.title) == 0) {
            d2_EnableObject(slots[i].obj, 1);
            break;
          }
          if (exists == 0 ||
              ai_MessageBox(
                  (intptr_t)txt_Ptrs[TXT_OPTIONEN_SAVE_GAME_OVERWRITE],
                  0x101) != 0) {
            sprintf(name, "Gamedata/saves/GILDE_SAVEGAME_%i.SAV", i);
            memcpy(ai_ScrImage_arr, image, 0x9600);
            ls_SaveSlot = i;
            view = sv_OpenMessageBox(
                (intptr_t)txt_Ptrs[TXT_OPTIONEN_SAVE_GAME_WARTEN], 0);
            ls_SaveGame(name, slots[i].req.title, 1);
            d2_CloseView(view);
            sv_PopRequest = 1;
          }
          d2_EnableObject(slots[i].obj, 1);
        }
      }
    }
  }
  d2_CloseView(win);
  return 0;
}
/* 0x5d4920, the save window of a network game (836 B): the twin of ai_SaveOptionWindow (the same form
   "menu\loadgame_new", the view placement, the fitted form, the pointer sprite, the caption 0x1c58, the
   slider 0x214 x 0x168 of the list control, the one disabled autosave slot 0, the list control and its
   scrollRemY test, the slot walk 2 .. 15 with the same hit test, the name editor ai_EditText on the
   slot's title) but the save is the network request: "Gamedata\network\<name>.SAV" is looked up first
   (vfs_FindFile) and ai_MessageBox 0x101 asks when it exists; a saveable player
   (ai_HasQuicksavePlayer) sends the 0xf request with the CMQUICKSAVE record (slot i, the title as the
   name) through cm_SendExSysMessage, else the status text 0x14414a4 says there is no player to save.
   The slot object is enabled again. Returns 0. */

int ai_SaveNameWindow(int *image) {
  unsigned mask;
  int win;
  int obj;
  int down, up, bar;
  int exists;
  VFSDIR *found;
  int i;
  char path[0x104];
  CMQUICKSAVE rec;
  SAVESLOTVIEW slots[0x10];
  FILEREC list[32];

  (void)image;
  mask = sv_FrameMask;
  win = d2_OpenForm(0, 0, "menu\\loadgame_new");
  d2_PlaceViewWindows(win, 1);
  d2_PlaceMainWindow(win, 2);
  d2_SetForm(win, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(0, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 1);
  d2_SetForm(0, 0);
  sv_CreateScrollButtons(0x214, 0x168, d2_LastWindow, d2_GetViewWin(win, 1),
                         0x82, &down, &up, &bar);
  ai_FillSaveSlots(win, 1, slots, list, "gamedata/network", 1);
  d2_SetObjEnabled(slots[0].obj, 0);
  obj = d2_GetViewWin(win, 1);
  while (sv_RunFrame(ai_SaveNameWindow, mask) != 0) {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0 && d2_WinsTbl[obj].scrollRemY == 0) {
      for (i = 2; i < 0x10; i++) {
        if (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
            (d2_HitWindow != -1 && d2_Objs_ptr[d2_WinsTbl[d2_HitWindow].parent].win ==
                                       &d2_WinsTbl[slots[i].win])) {
          exists = 0;
          sprintf(path, "Gamedata\\network\\%s.SAV", slots[i].req.name);
          if (vfs_FindFile(path, vfs_Root, &found) != 0)
            exists = 1;
          d2_EnableObject(slots[i].obj, 0);
          if (ai_EditText(d2_Objs_ptr[slots[i].obj].x, d2_Objs_ptr[slots[i].obj].y,
                          slots[i].req.title) == 0) {
            d2_EnableObject(slots[i].obj, 1);
            break;
          }
          if (exists == 0 ||
              ai_MessageBox(
                  (intptr_t)txt_Ptrs[TXT_OPTIONEN_SAVE_GAME_OVERWRITE],
                  0x101) != 0) {
            if (ai_HasQuicksavePlayer() == 0) {
              sv_SetStatusText(txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE]);
            } else {
              memset(&rec, 0, sizeof rec);
              rec.slot = i;
              strcpy(rec.name, slots[i].req.title);
              cm_SendExSysMessage(0xf, &rec);
            }
            sv_PopRequest = 1;
          }
          d2_EnableObject(slots[i].obj, 1);
        }
      }
    }
  }
  d2_CloseView(win);
  return 0;
}
/* 0x5d4c70, the options writer (2509 B): every option is written with WritePrivateProfileStringA into
   the INI ai_OptionsFileArray (the sections "Gfx", "Sound", "Game") after a _itoa of a byte or word of
   the option globals (the 12 screen tuning floats scaled by 100, the sound options, the speed keys,
   the switches, the panel options, the seven opponents and the town name written as it is). */

void ai_SaveOptions(void) {
  char buf[0x20];

  itoa(ai_GfxTextureScale, buf, 10);
  WritePrivateProfileStringA("Gfx", "texture_scale", buf, ai_OptionsFileArray);
  itoa(ai_GfxDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "details", buf, ai_OptionsFileArray);
  itoa(ai_GfxLodHandling, buf, 10);
  WritePrivateProfileStringA("Gfx", "lod_handling", buf, ai_OptionsFileArray);
  itoa(ai_GfxShadowDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "shadow_detail", buf, ai_OptionsFileArray);
  itoa(ai_GfxFloor, buf, 10);
  WritePrivateProfileStringA("Gfx", "floor_mipmapping", buf, ai_OptionsFileArray);
  itoa(ai_GfxSet.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "gfx_set", buf, ai_OptionsFileArray);
  itoa(ai_GfxCameraLimits, buf, 10);
  WritePrivateProfileStringA("Gfx", "camera_limits", buf, ai_OptionsFileArray);
  itoa(ai_GfxFloorLod, buf, 10);
  WritePrivateProfileStringA("Gfx", "floor_lod", buf, ai_OptionsFileArray);
  itoa(ai_GfxCharDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "character_detail", buf, ai_OptionsFileArray);
  itoa(ai_GfxFog.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "fog_plane", buf, ai_OptionsFileArray);
  itoa(ai_GfxResolution.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "cur_res", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[0] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_r", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[1] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_g", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[2] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_b", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[3] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_a", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[4] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_r", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[5] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_g", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[6] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_b", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[7] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_a", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[8] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_r", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[9] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_g", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[10] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_b", buf, ai_OptionsFileArray);
  itoa((int)(ai_ScreenTuning[11] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_a", buf, ai_OptionsFileArray);
  itoa(ai_SoundOptions.masterVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "master_vol", buf, ai_OptionsFileArray);
  itoa(ai_SoundOptions.sfxVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "sfx_vol", buf, ai_OptionsFileArray);
  itoa(ai_SoundOptions.msxVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "msx_vol", buf, ai_OptionsFileArray);
  itoa(ai_SoundOptions.voiceVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "speech_vol", buf, ai_OptionsFileArray);
  itoa(ai_SoundOptions.msxFreq & 0xff, buf, 10);
  WritePrivateProfileStringA("Sound", "msx_freq", buf, ai_OptionsFileArray);
  itoa(ai_OptionSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "speed", buf, ai_OptionsFileArray);
  itoa(ai_OptionMouseSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "mouse_speed", buf, ai_OptionsFileArray);
  itoa(ai_OptionScrollSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "scroll_speed", buf, ai_OptionsFileArray);
  itoa(ai_OptionCameraSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "camera_speed", buf, ai_OptionsFileArray);
  itoa(ai_GameSwitches.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "invert_mouse", buf, ai_OptionsFileArray);
  itoa(ai_GameSwitches.byte[1], buf, 10);
  WritePrivateProfileStringA("Game", "nachtwaechter", buf, ai_OptionsFileArray);
  WritePrivateProfileStringA("Game", "stadt", ai_TownName, ai_OptionsFileArray);
  itoa(ai_OptionHistorie, buf, 10);
  WritePrivateProfileStringA("Game", "historie", buf, ai_OptionsFileArray);
  itoa(ai_OptionMission, buf, 10);
  WritePrivateProfileStringA("Game", "mission", buf, ai_OptionsFileArray);
  itoa(ai_OptionNetMission, buf, 10);
  WritePrivateProfileStringA("Game", "net_mission", buf, ai_OptionsFileArray);
  itoa(ai_GameSwitches.byte[2], buf, 10);
  WritePrivateProfileStringA("Game", "show_cursor_txt", buf, ai_OptionsFileArray);
  itoa(ai_GameSwitches.byte[3], buf, 10);
  WritePrivateProfileStringA("Game", "show_geb_info", buf, ai_OptionsFileArray);
  itoa(ai_GamePanel.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "panel_mode", buf, ai_OptionsFileArray);
  itoa(ai_GamePanel.byte[1], buf, 10);
  WritePrivateProfileStringA("Game", "help_events", buf, ai_OptionsFileArray);
  itoa(ai_GamePanel.byte[2], buf, 10);
  WritePrivateProfileStringA("Game", "difficulty", buf, ai_OptionsFileArray);
  itoa(ai_GamePanel.byte[3], buf, 10);
  WritePrivateProfileStringA("Game", "hints", buf, ai_OptionsFileArray);
  itoa(ai_OptionPanelHelp.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "panel_help", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[0], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_a", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[1], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_b", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[2], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_c", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[3], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_d", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[4], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_e", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[5], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_f", buf, ai_OptionsFileArray);
  itoa(ai_Rivals[6], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_g", buf, ai_OptionsFileArray);
}
/* 0x5d5640, the options reader (1523 B), the twin of ai_SaveOptions: every option is read with
   GetPrivateProfileIntA from the INI ai_OptionsFileArray (the sections "Gfx", "Sound", "Game") into the
   option globals: texture_scale / details / lod_handling / shadow_detail into the bytes 1 / 0 / 2 / 3
   of ai_GfxDetail, floor_mipmapping / camera_limits / floor_lod / character_detail into the bytes of
   ai_GfxFloor (character_detail defaults to 1), fog_plane, the 12 screen tuning floats (the key is the
   value * 100, brightness r / g / b default 0 and a 0x32, contrast and gamma 100), gfx_set, cur_res
   (it also picks the screen mode record: ai_ScreenModeW / H), the sound volumes and msx_freq, the
   speed keys (invert_mouse is forced to 0), the town name ("Augsburg" when the key is missing), the
   historic / mission numbers, the panel options and the seven opponents (default 2).
   The mode record is picked by the stored byte (ai_GfxResolution reread after the store, as the original does). */

void ai_LoadOptions(void) {
  unsigned v;

  v = GetPrivateProfileIntA("Gfx", "texture_scale", 0, ai_OptionsFileArray);
  ai_GfxTextureScale = v;
  v = GetPrivateProfileIntA("Gfx", "details", 0, ai_OptionsFileArray);
  ai_GfxDetail = v;
  v = GetPrivateProfileIntA("Gfx", "lod_handling", 0, ai_OptionsFileArray);
  ai_GfxLodHandling = v;
  v = GetPrivateProfileIntA("Gfx", "shadow_detail", 0, ai_OptionsFileArray);
  ai_GfxShadowDetail = v;
  v = GetPrivateProfileIntA("Gfx", "floor_mipmapping", 0, ai_OptionsFileArray);
  ai_GfxFloor = v;
  v = GetPrivateProfileIntA("Gfx", "camera_limits", 0, ai_OptionsFileArray);
  ai_GfxCameraLimits = v;
  v = GetPrivateProfileIntA("Gfx", "floor_lod", 0, ai_OptionsFileArray);
  ai_GfxFloorLod = v;
  v = GetPrivateProfileIntA("Gfx", "character_detail", 1, ai_OptionsFileArray);
  ai_GfxCharDetail = v;
  v = GetPrivateProfileIntA("Gfx", "fog_plane", 0, ai_OptionsFileArray);
  ai_GfxFog.byte[0] = v;
  v = GetPrivateProfileIntA("Gfx", "brightness_r", 0, ai_OptionsFileArray);
  ai_ScreenTuning[0] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_g", 0, ai_OptionsFileArray);
  ai_ScreenTuning[1] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_b", 0, ai_OptionsFileArray);
  ai_ScreenTuning[2] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_a", 50, ai_OptionsFileArray);
  ai_ScreenTuning[3] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_r", 100, ai_OptionsFileArray);
  ai_ScreenTuning[4] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_g", 100, ai_OptionsFileArray);
  ai_ScreenTuning[5] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_b", 100, ai_OptionsFileArray);
  ai_ScreenTuning[6] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_a", 100, ai_OptionsFileArray);
  ai_ScreenTuning[7] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_r", 100, ai_OptionsFileArray);
  ai_ScreenTuning[8] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_g", 100, ai_OptionsFileArray);
  ai_ScreenTuning[9] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_b", 100, ai_OptionsFileArray);
  ai_ScreenTuning[10] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_a", 100, ai_OptionsFileArray);
  ai_ScreenTuning[11] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gfx_set", 0, ai_OptionsFileArray);
  ai_GfxSet.byte[0] = v;
  v = GetPrivateProfileIntA("Gfx", "cur_res", 0, ai_OptionsFileArray);
  ai_GfxResolution.byte[0] = v;
  ai_ScreenModeW = ai_ScreenModes[ai_GfxResolution.byte[0]].w;
  ai_ScreenModeH = ai_ScreenModes[ai_GfxResolution.byte[0]].h;
  v = GetPrivateProfileIntA("Sound", "master_vol", 0, ai_OptionsFileArray);
  ai_SoundOptions.masterVolume = v;
  v = GetPrivateProfileIntA("Sound", "sfx_vol", 0, ai_OptionsFileArray);
  ai_SoundOptions.sfxVolume = v;
  v = GetPrivateProfileIntA("Sound", "msx_vol", 0, ai_OptionsFileArray);
  ai_SoundOptions.msxVolume = v;
  v = GetPrivateProfileIntA("Sound", "speech_vol", 0, ai_OptionsFileArray);
  ai_SoundOptions.voiceVolume = v;
  v = GetPrivateProfileIntA("Sound", "msx_freq", 0, ai_OptionsFileArray);
  ai_SoundOptions.msxFreqByte[0] = v;
  v = GetPrivateProfileIntA("Game", "speed", 0, ai_OptionsFileArray);
  ai_OptionSpeed = v;
  v = GetPrivateProfileIntA("Game", "mouse_speed", 0, ai_OptionsFileArray);
  ai_OptionMouseSpeed = v;
  v = GetPrivateProfileIntA("Game", "camera_speed", 0, ai_OptionsFileArray);
  ai_OptionCameraSpeed = v;
  v = GetPrivateProfileIntA("Game", "scroll_speed", 0, ai_OptionsFileArray);
  ai_OptionScrollSpeed = v;
  v = GetPrivateProfileIntA("Game", "invert_mouse", 0, ai_OptionsFileArray);
  ai_GameSwitches.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "nachtwaechter", 1, ai_OptionsFileArray);
  ai_GameSwitches.byte[1] = v;
  v = GetPrivateProfileIntA("Game", "show_cursor_txt", 1, ai_OptionsFileArray);
  ai_GameSwitches.byte[2] = v;
  v = GetPrivateProfileIntA("Game", "show_geb_info", 1, ai_OptionsFileArray);
  ai_GameSwitches.byte[3] = v;
  ai_GameSwitches.byte[0] = 0;
  GetPrivateProfileStringA("Game", "stadt", "Augsburg", ai_TownName, 0x40,
                           ai_OptionsFileArray);
  v = GetPrivateProfileIntA("Game", "historie", 0, ai_OptionsFileArray);
  ai_OptionHistorie = v;
  v = GetPrivateProfileIntA("Game", "mission", 1, ai_OptionsFileArray);
  ai_OptionMission = v;
  v = GetPrivateProfileIntA("Game", "net_mission", 1, ai_OptionsFileArray);
  ai_OptionNetMission = v;
  v = GetPrivateProfileIntA("Game", "panel_mode", 1, ai_OptionsFileArray);
  ai_GamePanel.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "help_events", 1, ai_OptionsFileArray);
  ai_GamePanel.byte[1] = v;
  v = GetPrivateProfileIntA("Game", "difficulty", 1, ai_OptionsFileArray);
  ai_GamePanel.byte[2] = v;
  v = GetPrivateProfileIntA("Game", "hints", 1, ai_OptionsFileArray);
  ai_GamePanel.byte[3] = v;
  v = GetPrivateProfileIntA("Game", "panel_help", 1, ai_OptionsFileArray);
  ai_OptionPanelHelp.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "opponent_a", 2, ai_OptionsFileArray);
  ai_Rivals[0] = v;
  v = GetPrivateProfileIntA("Game", "opponent_b", 2, ai_OptionsFileArray);
  ai_Rivals[1] = v;
  v = GetPrivateProfileIntA("Game", "opponent_c", 2, ai_OptionsFileArray);
  ai_Rivals[2] = v;
  v = GetPrivateProfileIntA("Game", "opponent_d", 2, ai_OptionsFileArray);
  ai_Rivals[3] = v;
  v = GetPrivateProfileIntA("Game", "opponent_e", 2, ai_OptionsFileArray);
  ai_Rivals[4] = v;
  v = GetPrivateProfileIntA("Game", "opponent_f", 2, ai_OptionsFileArray);
  ai_Rivals[5] = v;
  v = GetPrivateProfileIntA("Game", "opponent_g", 2, ai_OptionsFileArray);
  ai_Rivals[6] = v;
}

extern unsigned int d3s_TextureSizeVar;    /* 0xfb9260, d3s.c */
extern unsigned int d3s_MaxTextureSz; /* 0xfb91dc, d3s.c */
extern D3SCENE d3_Scenes_afa5[];         /* 0xfd7ba0 */
void d3_ReloadMeshes(unsigned int mask, int type,
                     void (*progress)(int a, int i,
                                      int n)); /* 0x43e090, d3_engine.c */
void d3_ApplyGraphicsOptions(unsigned char a, unsigned char b, unsigned char c,
                             unsigned char mode,
                             void (*progress)(int, int, int)); /* 0x43c4e0 */
void d3_SetRLights(unsigned char on);   /* 0x43e180, d3_engine.c */
struct D3FLMAP;
/* the LOD mask at 0x5fbf78 as this unit stores it (the whole dword, d3_int_io.h's D3IOLOD bits) */
typedef union INIT_LOD {
  unsigned int
      all; /* the whole dword, which is what the original compares and stores */
  struct {
    unsigned int mode : 7;   /* 1: all three LODs, 2: the best one found */
    unsigned int shadow : 1; /* the "_s" shadow variant */
  } bits;
} INIT_LOD;
extern INIT_LOD d3io_Lod; /* 0x5fbf78 */

/* dcp unit split: the declarations that moved to options (copies: drop what menu does not use) */
extern D2SURF *d2_ScreenSurf; /* 0x6ed924, d2.h */
int d2_LockSurface(
    D2SURF *surf); /* 0x479020, d2.h: locks the surface (pixels in bits) */
int d2_UnlockSurface(D2SURF *surf);   /* 0x4790e0, d2.h */
extern int
    cm_RequestedSaveSlot; /* 0x6f25c8, cm.h: the save slot the request asked for */
extern char cm_RequestedSaveName
    []; /* 0x6f25d0, cm.h: the save name the request carried */
extern int cm_SaveAcks
    []
    [2]; /* 0x76fa20, cm.h: 8 slots; [0] = the player's netId, [1] = the
            save name hash, -1 when empty (message 0x10 fills the first free) */
struct AIBLD;
struct AIOBJ;
void ai_TradeSearchWindow(
    struct AIBLD *bld,
    struct AIOBJ *room); /* 0x595480, lc.c: "HANDEL\HANDEL_SUCHEN" */
int d2_RemoveWindow();
void he_SetMessageKindFiltered(
    int kind, int filtered); /* 0x575710, he.c: sets / clears the kind's bit */
void d2_SetCaption(
    int obj, char *text); /* 0x473540, d2.h: sets the caption and its width */

/* dcp unit split: the declarations that moved to contacts2 (copies: drop what menu does not use) */
extern struct D2PIC *d2_Pics; /* 0x6ed918, d2.h: D2PIC * */
struct AITIME;
unsigned short ai_PokerStep();
float ai_NormalizeEffectScale(float x);

/* dcp unit split: the declarations that moved to shot (copies: drop what menu does not use) */
#include <math.h>
#undef SIGN
#undef DRAG
#undef WINDDRAG
#include <math.h>
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after ai_LoadOptions, the unit's last
   function) are ours, the minimum that has the fitted key (256, 20):
   39 stores through p, 20 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_menu_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  p[11] = a;
  p[12] = a;
  p[13] = a;
  p[14] = a;
  p[15] = a;
  p[16] = a;
  p[17] = a;
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  p[37] = a;
  p[38] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
  gm_GoodBld[12] = a;
  gm_GoodBld[13] = a;
  gm_GoodBld[14] = a;
  gm_GoodBld[15] = a;
  gm_GoodBld[16] = a;
  gm_GoodBld[17] = a;
  gm_GoodBld[18] = a;
  gm_GoodBld[19] = a;
}
#endif
