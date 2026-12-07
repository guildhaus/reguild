/* menu.c -- the screen / front-end module (0x5d33b0 .. 0x5d9de0; no leaked name): the file selector,
   the save / load windows, the options reader / writer and screens, the options menu, credits, pause and
   message filter, the gypsy / tailor contact windows. The poker windows 0x5d9de0.. are their own object
   (pokerwin.c: the plain block ai_PokerUi 0x62dda0 follows this unit's last string, data layout s11).
   Start (plausible): its first literal "%s_%s" 0x62d7d8 follows the previous unit's last literal "special_uni"
   0x62d6bc and the subject changes from the action records of the table 0x62c420 to the screens. End: the
   end of the game code (the last function 0x5dd100 returns at 0x5dd3d6, nop fill to 0x5dd3e0); dinput.lib's
   c_dfDIKeyboard / c_dfDIMouse object tables follow, library data (config/symbols/game_range.toml).
   Open: d2.h is not included yet: the unit declares d2_ScreenSurf / d2_Inputs / d2_LockSurface / d2_UnlockSurface
   itself with d2.h's types (D2SURF, D2INPUT from d2_types.h); the fades are d2_types.h's D2FADE.
   Open: not included yet (dcp headers conflicts menu HEADER): ch.h cm.h d2.h d3_int_io.h gfx.h; held by
   own declarations that differ from the owner's: d2_ScreenSurf,
   d2_Inputs, d2_LockSurface, d2_UnlockSurface, ch_List, d3io_Lod.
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

extern struct D2OBJ *d2_Objs; /* 0xf8f080, d2.h: D2OBJ * */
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
int d2_CreateWinText(short x, short y, char *text, int win);
void d2_SetObjText(int obj, char *text);
char *itoa(int, char *, int); /* 0x5e56c4, the library's integer to text (base 10 here) */
void d2_SetObjFont(int obj, int font); /* 0x4760b0 */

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
    ctrl = d2_CreateWinText(0, i * 0x18, recs[i].name, d2_LastWindow);
    recs[i].ctrl = ctrl;
    d2_Objs[ctrl].interactive = 1;
    d2_Objs[recs[i].ctrl].centred = 1;
    d2_Objs[recs[i].ctrl].w = d2_LastWindowPtr->w;
    d2_Objs[recs[i].ctrl].style = 3;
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
    if (d2_ClickedId != -1 && d2_PointerObj == okBtn) {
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
    if (d2_Objs[id].type != 0x40)
      d2_RadioAdd(list, id);
  }
  while (sv_RunFrame(ai_MessageBox, mask) != 0) {
    d2_MenuNavigate(list);
    if ((flags & 0x40) != 0)
      d2_RaiseViewWindows(win);
    if (d2_ClickedId != 0) {
      if (d2_ClickedId == 1) {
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

extern D2INPUT d2_Inputs[0x80];         /* 0xfa6020, d2.h */
extern int d2_FontHeight;               /* 0xf8f084, d2.h */
extern struct D2INPUT *d2_FocusedInput; /* 0x6ed9dc, d2.h: D2INPUT * */
int d2_WinCreateSlider(int x, int y, int pic, char *caption,
                       int win);       /* 0x46bf10, d2.h: D2OBJ *d2_Objs */
void d2_SetObjWidth(int obj, short w); /* 0x46c260, d2.h */
int d2_OpenInput(int x, int y, int w, int h,
                 unsigned char flags); /* 0x46a110 */
void d2_RemoveObj(int obj);            /* 0x46e710 */
void d2_SetObjMax(int obj, int v); /* 0x475f40 */

/* d2's window records, as d2.c defines them (D2WIN, d2_types.h) */
extern D2WIN d2_Wins[]; /* 0xf8f120, d2.h: D2WIN d2_Wins[0x61] */
/* clang-format off */
int d2_CreateWindow(); /* 0x472390, d2.c; @original why: d2_CreateWindow is a K&R definition, the original's calls push movsx-promoted ints (byte-matched d2_CreateChildWindow) */
/* clang-format on */
void d2_PlaceWindowScaled(int win, int flags); /* 0x475730, d2.c */
int d2_RemoveWindow(int win);                  /* 0x472ce0, d2.c */
extern short d2_ScreenW; /* 0xfb9072, d2.h */
extern short d2_ScreenH; /* 0xfb9070, d2.h */
D2FADE *d2_StartFade(int x, int y, int w, int h, char *name, int dur,
                     unsigned int flags); /* 0x4767d0, d2.h */
void d2_ReleaseFade(D2FADE *f);           /* 0x476860, d2.h */
void d2_ClearScreen(void);                /* 0x46e990, d2.h */
void d2_ShowPicture(int pic);             /* 0x46cfd0, d2.h */
void d2_FocusInput(int obj);  /* 0x478320 */

int d2_CreateChildWindow(short x, short y, short w, short h, unsigned int flags,
                         int win); /* 0x472aa0, d2.h */
int d2_WinOpenRaw(int x, int y, int w, int h, void *src,
                  int win); /* 0x46c390, d2.h */
int d2_WinOpenPic(short x, short y, int pic,
                  int win); /* 0x4731d0, d2.h: creates a picture object */
void d2_EnableObject(
    int obj,
    int on); /* 0x475aa0, d2.h: enables / disables an object and its items */

OPTIONBYTES ai_GfxResolution = {0}; /* 0x6f2f94: byte 0 cur_res */
MENUOPTIONS
ai_Options; /* 0x6f35c0 .. 0x6f3670, the profile's option values (menu_types.h: the old names are its field macros) */
extern int ai_Opponents[7];
extern char ai_OptionsFile[288];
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
        0, slot * 0x82, d2_LastWindowPtr->w - 0x10, 0x82, 0x10, d2_LastWindow);
    d2_Wins[slots[slot].win].font = 0x54;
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
        ai_ScreenImage[i * 0xa0] = 0;
        ai_ScreenImage[i * 0xa0 + 0x9f] = 0;
      }
      for (i = 0; i < 0xa0; i++) {
        ai_ScreenImage[i] = 0;
        ai_ScreenImage[0x4a60 + i] = 0;
      }
      d2_WinOpenRaw(0, 0, 0xa0, 0x78, ai_ScreenImage, d2_LastWindow);
    }
    d2_Objs[slots[slot].obj].interactive = 1;
    d2_Objs[slots[slot].obj].w = d2_LastWindowPtr->w - 0xa0;
    d2_Objs[slots[slot].obj].style = 3;
    d2_CreateChildWindow(0xa4, 0x12, d2_LastWindowPtr->w - 0xb0, 0x6e, 0x10,
                         d2_LastWindow);
    d2_Wins[d2_LastWindow].font = 0x54;
    d2_Wins[d2_LastWindow].mt = 0;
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
  memset(ai_ScreenImage, 0, 0x9600);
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
        0, slot * 0x82, d2_LastWindowPtr->w - 0x10, 0x78, 0x10, d2_LastWindow);
    d2_Wins[slots[slot].win].font = 0x54;
    slots[slot].obj =
        d2_CreateWinText(0xa8, 0, slots[slot].req.name, d2_LastWindow);
    d2_SetObjFont(slots[slot].obj, 0x53);
    d2_WinOpenRaw(0, 0, 0xa0, 0x78, ai_ScreenImage, d2_LastWindow);
    d2_WinOpenPic(0x3c, 0x20, 0x4fb, d2_LastWindow);
    d2_Objs[slots[slot].obj].interactive = 1;
    d2_Objs[slots[slot].obj].w = d2_LastWindowPtr->w - 0xa0;
    d2_Objs[slots[slot].obj].style = 3;
    d2_CreateChildWindow(0xa4, 0x18, d2_LastWindowPtr->w - 0xb0, 0x60, 0x10,
                         d2_LastWindow);
    d2_Wins[d2_LastWindow].font = 0x54;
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
   (ai_MessageBox 0x101) while a game runs, then writes "Gamedata\Saves\<name>.SAV" into main_NetSaveName,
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
             (d2_HitWindow != -1 && d2_Objs[d2_Wins[d2_HitWindow].parent].win ==
                                        &d2_Wins[slots[i].win]))) {
          if (ai_GameState == 0 ||
              ai_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE],
                  0x101) != 0) {
            sprintf(path, "Gamedata\\Saves\\%s.SAV", slots[i].req.name);
            strcpy(main_NetSaveName, path);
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
   slot's name into main_NetSaveName (the caller opens "gamedata/network/<name>.SAV"), asks the screen to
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
             (d2_HitWindow != -1 && d2_Objs[d2_Wins[d2_HitWindow].parent].win ==
                                        &d2_Wins[slots[i].win]))) {
          if (ai_GameState == 0 ||
              ai_MessageBox(
                  (intptr_t)
                      txt_Ptrs[TXT_OPTIONEN_LOAD_GAME_SICHERHEITS_ABFRAGE],
                  0x101) != 0) {
            strcpy(main_NetSaveName, slots[i].req.name);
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
   value 0x1f. The pump runs with this function; Enter (kb_Last 0x1c) copies the edited text
   (d2_GetObjValue) into text, the mouse event or a lost focus (d2_FocusedInput == 0) only closes the
   dialog; sv_PopRequest asks MASTER to pop the screen. d2_RemoveObj destroys the control at the end.
   Returns 1 when the text was taken over, else 0. */

int ai_EditText(int x, int y, char *text) {
  int id;
  int ret;
  int *input;

  ret = 0;
  id = d2_OpenInput(x, y, 0, d2_FontHeight, 1);
  d2_SetObjFont(id, 0x53);
  d2_SetObjValue(id, text);
  d2_FocusInput(id);
  input = &d2_Objs[id].input;
  d2_Inputs[*input].w = 0x80;
  d2_Inputs[*input].maxw = 0x110;
  d2_SetObjMax(id, 0x1f);
  while (sv_RunFrame(ai_EditText, sv_FrameMask) != 0) {
    if (kb_Last == 0x1c) {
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
   into ai_ScreenImage, ls_SaveSlot = i, the message box 0x14414e8, ls_SaveGame (name, title, 1), the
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
    if (dm_L.lclick != 0 && d2_Wins[obj].scrollRemY == 0) {
      for (i = 2; i < 0x10; i++) {
        if (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
            (d2_HitWindow != -1 && d2_Objs[d2_Wins[d2_HitWindow].parent].win ==
                                       &d2_Wins[slots[i].win])) {
          exists = 0;
          sprintf(path, "Gamedata\\Saves\\%s.SAV", slots[i].req.name);
          if (vfs_FindFile(path, vfs_Root, &found) != 0)
            exists = 1;
          d2_EnableObject(slots[i].obj, 0);
          if (ai_EditText(d2_Objs[slots[i].obj].x, d2_Objs[slots[i].obj].y,
                          slots[i].req.title) == 0) {
            d2_EnableObject(slots[i].obj, 1);
            break;
          }
          if (exists == 0 ||
              ai_MessageBox(
                  (intptr_t)txt_Ptrs[TXT_OPTIONEN_SAVE_GAME_OVERWRITE],
                  0x101) != 0) {
            sprintf(name, "Gamedata/saves/GILDE_SAVEGAME_%i.SAV", i);
            memcpy(ai_ScreenImage, image, 0x9600);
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
    if (dm_L.lclick != 0 && d2_Wins[obj].scrollRemY == 0) {
      for (i = 2; i < 0x10; i++) {
        if (d2_PointerObj == slots[i].obj || d2_HitWindow == slots[i].win ||
            (d2_HitWindow != -1 && d2_Objs[d2_Wins[d2_HitWindow].parent].win ==
                                       &d2_Wins[slots[i].win])) {
          exists = 0;
          sprintf(path, "Gamedata\\network\\%s.SAV", slots[i].req.name);
          if (vfs_FindFile(path, vfs_Root, &found) != 0)
            exists = 1;
          d2_EnableObject(slots[i].obj, 0);
          if (ai_EditText(d2_Objs[slots[i].obj].x, d2_Objs[slots[i].obj].y,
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
   the INI ai_OptionsFile (the sections "Gfx", "Sound", "Game") after a _itoa of a byte or word of
   the option globals (the 12 screen tuning floats scaled by 100, the sound options, the speed keys,
   the switches, the panel options, the seven opponents and the town name written as it is). */

void ai_SaveOptions(void) {
  char buf[0x20];

  itoa(ai_GfxTextureScale, buf, 10);
  WritePrivateProfileStringA("Gfx", "texture_scale", buf, ai_OptionsFile);
  itoa(ai_GfxDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "details", buf, ai_OptionsFile);
  itoa(ai_GfxLodHandling, buf, 10);
  WritePrivateProfileStringA("Gfx", "lod_handling", buf, ai_OptionsFile);
  itoa(ai_GfxShadowDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "shadow_detail", buf, ai_OptionsFile);
  itoa(ai_GfxFloor, buf, 10);
  WritePrivateProfileStringA("Gfx", "floor_mipmapping", buf, ai_OptionsFile);
  itoa(ai_GfxSet.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "gfx_set", buf, ai_OptionsFile);
  itoa(ai_GfxCameraLimits, buf, 10);
  WritePrivateProfileStringA("Gfx", "camera_limits", buf, ai_OptionsFile);
  itoa(ai_GfxFloorLod, buf, 10);
  WritePrivateProfileStringA("Gfx", "floor_lod", buf, ai_OptionsFile);
  itoa(ai_GfxCharDetail, buf, 10);
  WritePrivateProfileStringA("Gfx", "character_detail", buf, ai_OptionsFile);
  itoa(ai_GfxFog.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "fog_plane", buf, ai_OptionsFile);
  itoa(ai_GfxResolution.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Gfx", "cur_res", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[0] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_r", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[1] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_g", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[2] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_b", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[3] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "brightness_a", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[4] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_r", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[5] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_g", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[6] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_b", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[7] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "contrast_a", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[8] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_r", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[9] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_g", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[10] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_b", buf, ai_OptionsFile);
  itoa((int)(ai_ScreenTuning[11] * 100.0f), buf, 10);
  WritePrivateProfileStringA("Gfx", "gamma_a", buf, ai_OptionsFile);
  itoa(ai_SoundOptions.masterVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "master_vol", buf, ai_OptionsFile);
  itoa(ai_SoundOptions.sfxVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "sfx_vol", buf, ai_OptionsFile);
  itoa(ai_SoundOptions.msxVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "msx_vol", buf, ai_OptionsFile);
  itoa(ai_SoundOptions.voiceVolume, buf, 10);
  WritePrivateProfileStringA("Sound", "speech_vol", buf, ai_OptionsFile);
  itoa(ai_SoundOptions.msxFreq & 0xff, buf, 10);
  WritePrivateProfileStringA("Sound", "msx_freq", buf, ai_OptionsFile);
  itoa(ai_OptionSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "speed", buf, ai_OptionsFile);
  itoa(ai_OptionMouseSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "mouse_speed", buf, ai_OptionsFile);
  itoa(ai_OptionScrollSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "scroll_speed", buf, ai_OptionsFile);
  itoa(ai_OptionCameraSpeed, buf, 10);
  WritePrivateProfileStringA("Game", "camera_speed", buf, ai_OptionsFile);
  itoa(ai_GameSwitches.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "invert_mouse", buf, ai_OptionsFile);
  itoa(ai_GameSwitches.byte[1], buf, 10);
  WritePrivateProfileStringA("Game", "nachtwaechter", buf, ai_OptionsFile);
  WritePrivateProfileStringA("Game", "stadt", ai_TownName, ai_OptionsFile);
  itoa(ai_OptionHistorie, buf, 10);
  WritePrivateProfileStringA("Game", "historie", buf, ai_OptionsFile);
  itoa(ai_OptionMission, buf, 10);
  WritePrivateProfileStringA("Game", "mission", buf, ai_OptionsFile);
  itoa(ai_OptionNetMission, buf, 10);
  WritePrivateProfileStringA("Game", "net_mission", buf, ai_OptionsFile);
  itoa(ai_GameSwitches.byte[2], buf, 10);
  WritePrivateProfileStringA("Game", "show_cursor_txt", buf, ai_OptionsFile);
  itoa(ai_GameSwitches.byte[3], buf, 10);
  WritePrivateProfileStringA("Game", "show_geb_info", buf, ai_OptionsFile);
  itoa(ai_GamePanel.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "panel_mode", buf, ai_OptionsFile);
  itoa(ai_GamePanel.byte[1], buf, 10);
  WritePrivateProfileStringA("Game", "help_events", buf, ai_OptionsFile);
  itoa(ai_GamePanel.byte[2], buf, 10);
  WritePrivateProfileStringA("Game", "difficulty", buf, ai_OptionsFile);
  itoa(ai_GamePanel.byte[3], buf, 10);
  WritePrivateProfileStringA("Game", "hints", buf, ai_OptionsFile);
  itoa(ai_OptionPanelHelp.word & 0xff, buf, 10);
  WritePrivateProfileStringA("Game", "panel_help", buf, ai_OptionsFile);
  itoa(ai_Opponents[0], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_a", buf, ai_OptionsFile);
  itoa(ai_Opponents[1], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_b", buf, ai_OptionsFile);
  itoa(ai_Opponents[2], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_c", buf, ai_OptionsFile);
  itoa(ai_Opponents[3], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_d", buf, ai_OptionsFile);
  itoa(ai_Opponents[4], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_e", buf, ai_OptionsFile);
  itoa(ai_Opponents[5], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_f", buf, ai_OptionsFile);
  itoa(ai_Opponents[6], buf, 10);
  WritePrivateProfileStringA("Game", "opponent_g", buf, ai_OptionsFile);
}
/* 0x5d5640, the options reader (1523 B), the twin of ai_SaveOptions: every option is read with
   GetPrivateProfileIntA from the INI ai_OptionsFile (the sections "Gfx", "Sound", "Game") into the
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

  v = GetPrivateProfileIntA("Gfx", "texture_scale", 0, ai_OptionsFile);
  ai_GfxTextureScale = v;
  v = GetPrivateProfileIntA("Gfx", "details", 0, ai_OptionsFile);
  ai_GfxDetail = v;
  v = GetPrivateProfileIntA("Gfx", "lod_handling", 0, ai_OptionsFile);
  ai_GfxLodHandling = v;
  v = GetPrivateProfileIntA("Gfx", "shadow_detail", 0, ai_OptionsFile);
  ai_GfxShadowDetail = v;
  v = GetPrivateProfileIntA("Gfx", "floor_mipmapping", 0, ai_OptionsFile);
  ai_GfxFloor = v;
  v = GetPrivateProfileIntA("Gfx", "camera_limits", 0, ai_OptionsFile);
  ai_GfxCameraLimits = v;
  v = GetPrivateProfileIntA("Gfx", "floor_lod", 0, ai_OptionsFile);
  ai_GfxFloorLod = v;
  v = GetPrivateProfileIntA("Gfx", "character_detail", 1, ai_OptionsFile);
  ai_GfxCharDetail = v;
  v = GetPrivateProfileIntA("Gfx", "fog_plane", 0, ai_OptionsFile);
  ai_GfxFog.byte[0] = v;
  v = GetPrivateProfileIntA("Gfx", "brightness_r", 0, ai_OptionsFile);
  ai_ScreenTuning[0] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_g", 0, ai_OptionsFile);
  ai_ScreenTuning[1] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_b", 0, ai_OptionsFile);
  ai_ScreenTuning[2] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "brightness_a", 50, ai_OptionsFile);
  ai_ScreenTuning[3] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_r", 100, ai_OptionsFile);
  ai_ScreenTuning[4] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_g", 100, ai_OptionsFile);
  ai_ScreenTuning[5] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_b", 100, ai_OptionsFile);
  ai_ScreenTuning[6] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "contrast_a", 100, ai_OptionsFile);
  ai_ScreenTuning[7] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_r", 100, ai_OptionsFile);
  ai_ScreenTuning[8] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_g", 100, ai_OptionsFile);
  ai_ScreenTuning[9] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_b", 100, ai_OptionsFile);
  ai_ScreenTuning[10] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gamma_a", 100, ai_OptionsFile);
  ai_ScreenTuning[11] = (float)v * 0.01f;
  v = GetPrivateProfileIntA("Gfx", "gfx_set", 0, ai_OptionsFile);
  ai_GfxSet.byte[0] = v;
  v = GetPrivateProfileIntA("Gfx", "cur_res", 0, ai_OptionsFile);
  ai_GfxResolution.byte[0] = v;
  ai_ScreenModeW = ai_ScreenModes[ai_GfxResolution.byte[0]].w;
  ai_ScreenModeH = ai_ScreenModes[ai_GfxResolution.byte[0]].h;
  v = GetPrivateProfileIntA("Sound", "master_vol", 0, ai_OptionsFile);
  ai_SoundOptions.masterVolume = v;
  v = GetPrivateProfileIntA("Sound", "sfx_vol", 0, ai_OptionsFile);
  ai_SoundOptions.sfxVolume = v;
  v = GetPrivateProfileIntA("Sound", "msx_vol", 0, ai_OptionsFile);
  ai_SoundOptions.msxVolume = v;
  v = GetPrivateProfileIntA("Sound", "speech_vol", 0, ai_OptionsFile);
  ai_SoundOptions.voiceVolume = v;
  v = GetPrivateProfileIntA("Sound", "msx_freq", 0, ai_OptionsFile);
  ai_SoundOptions.msxFreqByte[0] = v;
  v = GetPrivateProfileIntA("Game", "speed", 0, ai_OptionsFile);
  ai_OptionSpeed = v;
  v = GetPrivateProfileIntA("Game", "mouse_speed", 0, ai_OptionsFile);
  ai_OptionMouseSpeed = v;
  v = GetPrivateProfileIntA("Game", "camera_speed", 0, ai_OptionsFile);
  ai_OptionCameraSpeed = v;
  v = GetPrivateProfileIntA("Game", "scroll_speed", 0, ai_OptionsFile);
  ai_OptionScrollSpeed = v;
  v = GetPrivateProfileIntA("Game", "invert_mouse", 0, ai_OptionsFile);
  ai_GameSwitches.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "nachtwaechter", 1, ai_OptionsFile);
  ai_GameSwitches.byte[1] = v;
  v = GetPrivateProfileIntA("Game", "show_cursor_txt", 1, ai_OptionsFile);
  ai_GameSwitches.byte[2] = v;
  v = GetPrivateProfileIntA("Game", "show_geb_info", 1, ai_OptionsFile);
  ai_GameSwitches.byte[3] = v;
  ai_GameSwitches.byte[0] = 0;
  GetPrivateProfileStringA("Game", "stadt", "Augsburg", ai_TownName, 0x40,
                           ai_OptionsFile);
  v = GetPrivateProfileIntA("Game", "historie", 0, ai_OptionsFile);
  ai_OptionHistorie = v;
  v = GetPrivateProfileIntA("Game", "mission", 1, ai_OptionsFile);
  ai_OptionMission = v;
  v = GetPrivateProfileIntA("Game", "net_mission", 1, ai_OptionsFile);
  ai_OptionNetMission = v;
  v = GetPrivateProfileIntA("Game", "panel_mode", 1, ai_OptionsFile);
  ai_GamePanel.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "help_events", 1, ai_OptionsFile);
  ai_GamePanel.byte[1] = v;
  v = GetPrivateProfileIntA("Game", "difficulty", 1, ai_OptionsFile);
  ai_GamePanel.byte[2] = v;
  v = GetPrivateProfileIntA("Game", "hints", 1, ai_OptionsFile);
  ai_GamePanel.byte[3] = v;
  v = GetPrivateProfileIntA("Game", "panel_help", 1, ai_OptionsFile);
  ai_OptionPanelHelp.byte[0] = v;
  v = GetPrivateProfileIntA("Game", "opponent_a", 2, ai_OptionsFile);
  ai_Opponents[0] = v;
  v = GetPrivateProfileIntA("Game", "opponent_b", 2, ai_OptionsFile);
  ai_Opponents[1] = v;
  v = GetPrivateProfileIntA("Game", "opponent_c", 2, ai_OptionsFile);
  ai_Opponents[2] = v;
  v = GetPrivateProfileIntA("Game", "opponent_d", 2, ai_OptionsFile);
  ai_Opponents[3] = v;
  v = GetPrivateProfileIntA("Game", "opponent_e", 2, ai_OptionsFile);
  ai_Opponents[4] = v;
  v = GetPrivateProfileIntA("Game", "opponent_f", 2, ai_OptionsFile);
  ai_Opponents[5] = v;
  v = GetPrivateProfileIntA("Game", "opponent_g", 2, ai_OptionsFile);
  ai_Opponents[6] = v;
}

extern unsigned int d3s_TexSize;    /* 0xfb9260, d3s.c */
extern unsigned int d3s_MaxTexSize; /* 0xfb91dc, d3s.c */
extern D3SCENE d3_Scenes[];         /* 0xfd7ba0 */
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

/* 0x5d5c40, applies the graphics options to the scene: the shadow detail (ai_GfxShadowDetail) picks the
   character shadow flag ch_ShadowEnabled and the shadow texture size (0x20 / 0x40), a changed size resets / frees
   every shadow and updates the scene, the map's detail level is set (init_SetDetailLevel), the LOD handling
   (ai_GfxLodHandling) selects d3io_Lod.mode and reloads the meshes with the scene deselected, d3_ApplyGraphicsOptions gets
   the floor mipmapping (ai_GfxFloor), the texture scale (2 - ai_GfxTextureScale) and the changed flag, the fog scale follows ai_GfxFog
   while no building is shown, the bodies of the town scene's characters get the shadow bit (+0x211 bit 3),
   ch_SetLowPoly gets the character detail (ai_GfxCharDetail), the camera limit pair of the camera_limits byte
   (ai_GfxCameraLimits) is copied to sv_CameraHeightNear .. sv_CameraAngleFar, the game state re-places the
   camera, the mipmaps follow the floor setting and the scene is selected around the build-site check and the
   red lights */
void ai_ApplyGfxOptions(void) {
  unsigned char level, changed;
  unsigned size;
  int lod, scene, i;
  CHARACTER *c;

  lod = 0;
  level = ai_GfxShadowDetail;
  changed = 0;
  size = d3s_TexSize;
  if (level == 0) {
    changed = 0;
    ch_ShadowEnabled = 1;
    size = 0x20;
  } else if (level == 1) {
    ch_ShadowEnabled = 1;
    size = 0x20;
    changed = 1;
  } else if (level == 2) {
    ch_ShadowEnabled = 0;
    size = 0x40;
    changed = 1;
  }
  if (size != d3s_TexSize) {
    d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3s_ResetShadows);
    d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3s_FreeShadows);
    d3s_TexSize = size;
    if (size >= d3s_MaxTexSize)
      d3s_TexSize = d3s_MaxTexSize;
    d3_UpdateAll(0);
  }
  init_SetDetailLevel(ai_MapRefs, 0);
  if (ai_GfxLodHandling == 0)
    lod = 2;
  else if (ai_GfxLodHandling == 1)
    lod = 4;
  if (lod != (int)d3io_Lod.all) {
    scene = d3_CurrentScene;
    d3io_Lod.all = lod;
    d3if_SelectScene(0, 0);
    d3_ReloadMeshes(0x40, 3, 0);
    d3if_SelectScene(scene, 0);
  }
  d3_ApplyGraphicsOptions(ai_GfxFloor, 0, 2 - ai_GfxTextureScale, changed, 0);
  if (ai_PlayerBuilding == 0 && ai_FallbackBuilding == 0)
    d3o_FogScale = 1.0 - ai_GfxFog.byte[0] * 0.01;
  for (i = 0; i < 0x300; i++) {
    c = ch_List[i];
    if (c != 0 && c->scene == d3_Scenes)
      c->obj->objectFlags =
          ((ch_ShadowEnabled << 3 ^ c->obj->objectFlags) & 8) ^
          c->obj->objectFlags;
  }
  ch_SetLowPoly(ai_GfxCharDetail);
  sv_CameraHeightNear = sv_CameraLimits[ai_GfxCameraLimits * 2];
  sv_CameraAngleNear = sv_CameraLimits[ai_GfxCameraLimits * 2 + 1];
  sv_CameraHeightFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 6];
  sv_CameraAngleFar = sv_CameraLimits[ai_GfxCameraLimits * 2 + 7];
  if (ai_GameState != 0)
    sv_PlaceCamera(sv_CameraAngleFactor);
  if (d3fl_Mips != (char)ai_GfxFloor)
    d3fl_SetMips(ai_GfxFloor);
  scene = d3_CurrentScene;
  d3if_SelectScene(0, 1);
  ai_CheckBuildSites();
  if (ai_GfxDetail == 0)
    d3_SetRLights(0);
  else
    d3_SetRLights(1);
  d3if_SelectScene(scene, 1);
}
/* 0x5d5e90, applies the option values to the run time (117 B): the game speed factor cm_SpeedFactor
   from the "speed" option (ai_OptionSpeed * 0.00625 + 0.25; in a network game (ai_GameFlags & 4) from
   the shared speed level cm_SpeedLevel: (level * 0.25 + 0.5) * 0.8), the input base kb_SetBase
   (ai_OptionMouseSpeed - 0x40), the camera step ai_CameraStep = 100 - the low byte of the
   "camera_speed" option and di_SwapLR = 0. Called on every option apply, at the game start and by the
   speed keys (0x589cf0). */

void ai_ApplyOptions(void) {
  double speed;

  di_SwapLR = 0;
  if ((ai_GameFlags & 4) != 0)
    speed = ((double)(unsigned int)cm_SpeedLevel * 0.25 + 0.5) * 0.8;
  else
    speed = (float)ai_OptionSpeed * 0.00625f + 0.25;
  cm_SpeedFactor = (float)speed;
  kb_SetBase(ai_OptionMouseSpeed - 0x40);
  ai_CameraStep = 100 - (ai_OptionCameraSpeed);
}
/* 0x5d5f10, applies the sound option volumes to the mixer (192 B): the master volume scales the sound
   driver (sb_SetMasterVolume, sfx * master / 127) and the music volume (msx_SetVolume, msx * master /
   127); the ambient driver gets the sfx volume (msx_SetAmbVolume). snd_VoiceVolume = speech / 127 and
   snd_MusicVolume = the low byte of the msx_freq option * 0.25. Called on every option apply. */

void ai_ApplyVolumes(void) {
  float master;

  master = (float)ai_SoundOptions.masterVolume * (1.0f / 127.0f);
  sb_SetMasterVolume((int)((float)ai_SoundOptions.sfxVolume * master));
  msx_SetVolume((int)((float)ai_SoundOptions.msxVolume * master));
  msx_SetAmbVolume((int)((float)ai_SoundOptions.sfxVolume * master));
  snd_VoiceVolume = (float)ai_SoundOptions.voiceVolume * (1.0f / 127.0f);
  snd_MusicVolume = (float)(ai_SoundOptions.msxFreq & 0xff) * 0.25f;
}
/* 0x5d5fd0, the graphics options screen "menu\options_gfx" 0x62daf8 (1454 B): opens the form, fills its nine controls
   of the view 1 (0 the resolution list, 1 .. 3 the detail / shadow / texture lists, 4 .. 6 the floor options, 7 the fog
   slider (shown as 100 - the stored fog), 8 the last list) from the option bytes (ai_GfxResolution, ai_GfxDetail,
   ai_GfxFloor, ai_GfxFog) with their labels and item lists, disables the resolution control while a game runs, and pumps the
   screen (sv_RunFrame, this function as the callback): a click or the right button pops it, the first button of the row
   (d2_PointerObj == ids[0]) applies. On apply it reads the controls back into the option bytes and writes the INI
   (ai_SaveOptions) and applies the gfx options (ai_ApplyGfxOptions); a changed resolution is stored, saved, flags the
   game for a restart (ai_LeaveGame 0, ai_GameOver 1, main_ScreenRestart 1) and reloads the options (ai_LoadOptions). Void; opened by the
   options menu 0x5d7770 and main.c.
   Text slots (txt_Ptrs 0x1c67 ..): the labels of the nine controls 0x1c67 .. 0x1c6f, the item lists 0x1c70 .. 0x1c75 and
   0x1c7b / 0x1c7c, the two buttons 0x1ca2 / 0x1ca3 (read off the original's loads, not named by the text files).
   @original without the 1024x768 mode the resolution default is dflt, never assigned: the original reads an
   uninitialised stack slot there. */

void ai_OptionsGfxScreen(void) {
  unsigned mask;
  int form, apply, mode;
  int res, obj1, obj2, obj3, obj4, obj5, obj6, obj8, obj7;
  int ids[4];
  int okId, cancelId;
  int dflt;

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_gfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 3);
  d2_SetForm(form, 1);
  res = d2_GetWinObj(form, 1, 0);
  obj1 = d2_GetWinObj(form, 1, 1);
  obj2 = d2_GetWinObj(form, 1, 2);
  obj3 = d2_GetWinObj(form, 1, 3);
  obj4 = d2_GetWinObj(form, 1, 4);
  obj5 = d2_GetWinObj(form, 1, 5);
  obj6 = d2_GetWinObj(form, 1, 6);
  obj7 = d2_GetWinObj(form, 1, 7);
  obj8 = d2_GetWinObj(form, 1, 8);
  if (dd_Has1024x768 != 0)
    mode = 1;
  else
    mode = dflt;
  if (dd_Has1152x864 != 0)
    mode = 2;
  d2_SetObjValue(res, 0, mode, ai_GfxResolution.word & 0xff);
  d2_SetSliderFlags(res, 0x82);
  d2_SetLabel(res, txt_Ptrs[TXT_OPTIONEN_GFX]);
  d2_SetList(res, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN_RES],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_RES + 2]);
  d2_SetObjValue(obj1, 0, 2, ai_GfxDetail);
  d2_SetSliderFlags(obj1, 0x82);
  d2_SetLabel(obj1, txt_Ptrs[TXT_OPTIONEN_GFX + 1]);
  d2_SetList(obj1, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj2, 0, 2, ai_GfxTextureScale);
  d2_SetSliderFlags(obj2, 0x82);
  d2_SetLabel(obj2, txt_Ptrs[TXT_OPTIONEN_GFX + 2]);
  d2_SetList(obj2, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj3, 0, 2, ai_GfxFloorLod);
  d2_SetSliderFlags(obj3, 0x82);
  d2_SetLabel(obj3, txt_Ptrs[TXT_OPTIONEN_GFX + 3]);
  d2_SetList(obj3, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj4, 0, 1, ai_GfxFloor);
  d2_SetSliderFlags(obj4, 0x82);
  d2_SetLabel(obj4, txt_Ptrs[TXT_OPTIONEN_GFX + 4]);
  d2_SetList(obj4, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(obj5, 0, 1, ai_GfxLodHandling);
  d2_SetSliderFlags(obj5, 0x82);
  d2_SetLabel(obj5, txt_Ptrs[TXT_OPTIONEN_GFX + 5]);
  d2_SetList(obj5, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj6, 0, 2, ai_GfxShadowDetail);
  d2_SetSliderFlags(obj6, 0x82);
  d2_SetLabel(obj6, txt_Ptrs[TXT_OPTIONEN_GFX + 6]);
  d2_SetList(obj6, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  d2_SetObjValue(obj7, 0x32, 100, 100 - (ai_GfxFog.word & 0xff));
  d2_SetSliderFlags(obj7, 0x882);
  d2_SetLabel(obj7, txt_Ptrs[TXT_OPTIONEN_GFX + 7]);
  d2_SetObjValue(obj8, 0, 2, ai_GfxCameraLimits);
  d2_SetSliderFlags(obj8, 0x82);
  d2_SetLabel(obj8, txt_Ptrs[TXT_OPTIONEN_GFX + 8]);
  d2_SetList(obj8, 3, txt_Ptrs[TXT_OPTIONEN_STUFEN],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN + 2]);
  if (ai_GameState != 0)
    d2_EnableObject(res, 0);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsGfxScreen, mask) != 0) {
    if (dm_L.rup != 0 || kb_Last == 1)
      sv_PopRequest = 1;
    if (d2_ClickedId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
  }
  if (apply != 0) {
    ai_GfxDetail = d2_GetObjValue(obj1);
    ai_GfxTextureScale = d2_GetObjValue(obj2);
    ai_GfxLodHandling = d2_GetObjValue(obj5);
    ai_GfxShadowDetail = d2_GetObjValue(obj6);
    ai_GfxFloor = d2_GetObjValue(obj4);
    ai_GfxCameraLimits = d2_GetObjValue(obj8);
    ai_GfxFloorLod = d2_GetObjValue(obj3);
    ai_GfxFog.byte[0] = 100 - d2_GetObjValue(obj7);
    ai_SaveOptions();
    ai_ApplyGfxOptions();
  }
  if (d2_GetObjValue(res) != (ai_GfxResolution.word & 0xff) && apply != 0) {
    ai_GfxResolution.byte[0] = d2_GetObjValue(res);
    ai_SaveOptions();
    ai_LeaveGame = 0;
    ai_GameOver = 1;
    main_ScreenRestart = 1;
    ai_LoadOptions();
  }
  d2_CloseView(form);
}
/* 0x5d6580, the sound options screen "menu\options_sfx" 0x62db1c (974 B): the same window family as
   0x5d5fd0. Fills five controls of the view 1 from ai_SoundOptions: four volume sliders (0 .. 0x7f: master, sfx, msx,
   speech) and the msx_freq list (5 items), then pumps the screen (sv_RunFrame, this function as the callback): a click or the
   right button pops it, the first button of the row applies. While the left button is down on a volume slider the new
   values are previewed live (sb_SetMasterVolume of sfx * master / 100, msx_SetVolume of msx * master / 100; master is the
   slider * 0.01) and the first press on the sfx slider plays the sample "NeuesUpgrade_s" 0x62db0c of the system bank
   (once per visit). On apply the five controls are read back into ai_SoundOptions, the INI is written (ai_SaveOptions)
   and the volumes applied (ai_ApplyVolumes). Void; opened by the options menu 0x5d7770.
   Text slots (txt_Ptrs): the labels 0x1c91 .. 0x1c95, the msx_freq items 0x1c87 .. 0x1c8b, the buttons 0x1ca2 / 0x1ca3. */

void ai_OptionsSfxScreen(void) {
  unsigned mask;
  int form, apply, sample;
  int master, sfx, msx, speech, freq;
  int ids[2];
  int okId, cancelId;
  float fMaster, fSfx, fMsx;

  apply = 0;
  sample = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_sfx");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 4);
  d2_SetForm(form, 1);
  master = d2_GetWinObj(form, 1, 0);
  sfx = d2_GetWinObj(form, 1, 1);
  msx = d2_GetWinObj(form, 1, 2);
  speech = d2_GetWinObj(form, 1, 3);
  freq = d2_GetWinObj(form, 1, 4);
  d2_SetObjValue(master, 0, 0x7f, ai_SoundOptions.masterVolume);
  d2_SetSliderFlags(master, 0x882);
  d2_SetLabel(master, txt_Ptrs[TXT_OPTIONEN_SFX]);
  d2_SetObjValue(sfx, 0, 0x7f, ai_SoundOptions.sfxVolume);
  d2_SetSliderFlags(sfx, 0x882);
  d2_SetLabel(sfx, txt_Ptrs[TXT_OPTIONEN_SFX + 1]);
  d2_SetObjValue(msx, 0, 0x7f, ai_SoundOptions.msxVolume);
  d2_SetSliderFlags(msx, 0x882);
  d2_SetLabel(msx, txt_Ptrs[TXT_OPTIONEN_SFX + 2]);
  d2_SetObjValue(speech, 0, 0x7f, ai_SoundOptions.voiceVolume);
  d2_SetSliderFlags(speech, 0x882);
  d2_SetLabel(speech, txt_Ptrs[TXT_OPTIONEN_SFX + 3]);
  d2_SetObjValue(freq, 0, 4, ai_SoundOptions.msxFreq & 0xff);
  d2_SetSliderFlags(freq, 0x82);
  d2_SetLabel(freq, txt_Ptrs[TXT_OPTIONEN_SFX + 4]);
  d2_SetList(freq, 5, txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 2],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 3],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_FREQ + 4]);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsSfxScreen, mask) != 0) {
    if (dm_L.rup != 0 || kb_Last == 1)
      sv_PopRequest = 1;
    if (d2_ClickedId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
    if (dm_L.ldown != 0 && (d2_PointerObj == master || d2_PointerObj == sfx ||
                            d2_PointerObj == msx || d2_PointerObj == speech)) {
      fMaster = (float)d2_GetObjValue(master) * 0.01f;
      fSfx = (float)d2_GetObjValue(sfx);
      fMsx = (float)d2_GetObjValue(msx);
      sb_SetMasterVolume((int)(fSfx * fMaster));
      msx_SetVolume((int)(fMsx * fMaster));
      if (d2_PointerObj == sfx && sample == 0)
        sample = (int)sb_PlaySample(snd_SystemBank, "NeuesUpgrade_s", 1, 0x3f,
                                    0x7f, 0, 0);
    }
  }
  if (apply != 0) {
    ai_SoundOptions.masterVolume = d2_GetObjValue(master);
    ai_SoundOptions.sfxVolume = d2_GetObjValue(sfx);
    ai_SoundOptions.msxVolume = d2_GetObjValue(msx);
    ai_SoundOptions.voiceVolume = d2_GetObjValue(speech);
    ai_SoundOptions.msxFreqByte[0] = d2_GetObjValue(freq);
    ai_SaveOptions();
    ai_ApplyVolumes();
  }
  d2_CloseView(form);
}
/* 0x5d6950, the game options screen "menu\options_game" 0x62db30 (1514 B): the same window family as 0x5d5fd0. Fills
   eleven controls of the view 1: four sliders (the game speed ai_OptionSpeed 0 .. 0xa0, the mouse speed 0 .. 0x1f4, the scroll
   speed 0 .. 100, the camera speed byte 0 .. 100) and seven two-state / list options from ai_GameSwitches (bytes 0, 2, 3), ai_GamePanel
   (the panel list 0 .. 4, bytes 1 and 3) and ai_OptionPanelHelp; the switch byte 0 and the panel byte 1 are shown disabled. Pumps
   the screen (sv_RunFrame, this function as the callback): a click or the right button pops it, the first button of the row applies.
   On apply the controls are read back into the option globals (switch byte 0 is cleared, its control is not read) and, when the
   panel list changed, the stored panel is updated, the view is disabled and, while a game runs, the screen is rebuilt
   (sv_DestroyScreen, sv_BuildScreenLayout of sv_PanelImage, the fade ai_LeaveGameScreen, sv_ScreenDirty = 1); then the INI is
   written (ai_SaveOptions) and the speed factor applied (ai_ApplyOptions). Void; opened by the options menu 0x5d7770 and main.c.
   Text slots (txt_Ptrs): the labels 0x1c96 .. 0x1ca1 (0x1c9f unused), the two-state items 0x1c7b / 0x1c7c, the panel items
   0x1c76 .. 0x1c7a, the buttons 0x1ca2 / 0x1ca3. */

void ai_OptionsGameScreen(void) {
  unsigned mask;
  int form, apply;
  int ids[2];
  int okId, cancelId;
  int speed, mouse, scroll, camera, sw0, sw2, sw3, panel, panel1, help, panel3;

  apply = 0;
  mask = sv_FrameMask & 0xffffdfff;
  form = d2_OpenForm(0, 0, "menu\\options_game");
  sv_SetScreenCenter(mask);
  d2_PlaceViewWindows(form, 1);
  d2_PlaceMainWindow(form, 2);
  d2_SetForm(form, 0);
  sv_FitForm(d2_LastWindow);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(form, 2);
  io_PrintText(TXT_OPTIONEN_UEBERSCHRIFT + 2);
  d2_SetForm(form, 1);
  speed = d2_GetWinObj(form, 1, 0);
  mouse = d2_GetWinObj(form, 1, 1);
  scroll = d2_GetWinObj(form, 1, 2);
  camera = d2_GetWinObj(form, 1, 3);
  sw0 = d2_GetWinObj(form, 1, 4);
  sw2 = d2_GetWinObj(form, 1, 5);
  sw3 = d2_GetWinObj(form, 1, 6);
  panel = d2_GetWinObj(form, 1, 9);
  panel1 = d2_GetWinObj(form, 1, 10);
  panel3 = d2_GetWinObj(form, 1, 11);
  help = d2_GetWinObj(form, 1, 12);
  d2_SetObjValue(speed, 0, 0xa0, ai_OptionSpeed);
  d2_SetSliderFlags(speed, 0x882);
  d2_SetLabel(speed, txt_Ptrs[TXT_OPTIONEN_GAME]);
  d2_SetObjValue(mouse, 0, 0x1f4, ai_OptionMouseSpeed);
  d2_SetSliderFlags(mouse, 0x882);
  d2_SetLabel(mouse, txt_Ptrs[TXT_OPTIONEN_GAME + 1]);
  d2_SetObjValue(scroll, 0, 100, ai_OptionScrollSpeed);
  d2_SetSliderFlags(scroll, 0x882);
  d2_SetLabel(scroll, txt_Ptrs[TXT_OPTIONEN_GAME + 2]);
  d2_SetObjValue(camera, 0, 100, ai_OptionCameraSpeed);
  d2_SetSliderFlags(camera, 0x882);
  d2_SetLabel(camera, txt_Ptrs[TXT_OPTIONEN_GAME + 3]);
  d2_SetObjValue(sw0, 0, 1, ai_GameSwitches.word & 0xff);
  d2_SetSliderFlags(sw0, 0x82);
  d2_SetLabel(sw0, txt_Ptrs[TXT_OPTIONEN_GAME + 4]);
  d2_SetList(sw0, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_EnableObject(sw0, 0);
  d2_SetObjValue(sw2, 0, 1, ai_GameSwitches.byte[2]);
  d2_SetSliderFlags(sw2, 0x82);
  d2_SetLabel(sw2, txt_Ptrs[TXT_OPTIONEN_GAME + 5]);
  d2_SetList(sw2, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(sw3, 0, 1, ai_GameSwitches.byte[3]);
  d2_SetSliderFlags(sw3, 0x82);
  d2_SetLabel(sw3, txt_Ptrs[TXT_OPTIONEN_GAME + 6]);
  d2_SetList(sw3, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(panel, 0, 4, ai_GamePanel.word & 0xff);
  d2_SetSliderFlags(panel, 0x82);
  d2_SetLabel(panel, txt_Ptrs[TXT_OPTIONEN_GAME + 7]);
  d2_SetList(panel, 5, txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 1],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 2],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 3],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_PANEL + 4]);
  d2_SetObjValue(panel1, 0, 1, ai_GamePanel.byte[1]);
  d2_SetSliderFlags(panel1, 0x82);
  d2_SetLabel(panel1, txt_Ptrs[TXT_OPTIONEN_GAME + 8]);
  d2_SetList(panel1, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_EnableObject(panel1, 0);
  d2_SetObjValue(help, 0, 1, ai_OptionPanelHelp.word & 0xff);
  d2_SetSliderFlags(help, 0x82);
  d2_SetLabel(help, txt_Ptrs[TXT_OPTIONEN_GAME + 11]);
  d2_SetList(help, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetObjValue(panel3, 0, 1, ai_GamePanel.byte[3]);
  d2_SetSliderFlags(panel3, 0x82);
  d2_SetLabel(panel3, txt_Ptrs[TXT_OPTIONEN_GAME + 10]);
  d2_SetList(panel3, 2, txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS],
             txt_Ptrs[TXT_OPTIONEN_STUFEN_AN_AUS + 1]);
  d2_SetForm(form, 3);
  sv_ButtonRow(d2_LastWindow, 0, ids, 2, txt_Ptrs[TXT_OPTIONEN_BUTTONS],
               txt_Ptrs[TXT_OPTIONEN_BUTTONS + 1]);
  okId = ids[0];
  cancelId = ids[1];
  while (sv_RunFrame(ai_OptionsGameScreen, mask) != 0) {
    if (dm_L.rup != 0 || kb_Last == 1)
      sv_PopRequest = 1;
    if (d2_ClickedId != -1) {
      if (d2_PointerObj == okId) {
        apply = 1;
        sv_PopRequest = 1;
      } else if (d2_PointerObj == cancelId)
        sv_PopRequest = 1;
    }
  }
  if (apply != 0) {
    ai_OptionSpeed = d2_GetObjValue(speed);
    ai_OptionCameraSpeed = d2_GetObjValue(camera);
    ai_OptionMouseSpeed = d2_GetObjValue(mouse);
    ai_OptionScrollSpeed = d2_GetObjValue(scroll);
    ai_GameSwitches.byte[0] = 0;
    ai_GameSwitches.byte[2] = d2_GetObjValue(sw2);
    ai_GameSwitches.byte[3] = d2_GetObjValue(sw3);
    ai_GamePanel.byte[1] = d2_GetObjValue(panel1);
    ai_GamePanel.byte[3] = d2_GetObjValue(panel3);
    ai_OptionPanelHelp.byte[0] = d2_GetObjValue(help);
    if (d2_GetObjValue(panel) != (ai_GamePanel.word & 0xff)) {
      ai_GamePanel.byte[0] = d2_GetObjValue(panel);
      d2_SetViewEnabled(form, 0);
      if (ai_GameState != 0) {
        sv_DestroyScreen();
        sv_BuildScreenLayout(sv_PanelImage());
        ai_LeaveGameScreen();
        sv_ScreenDirty = 1;
      }
    }
    ai_SaveOptions();
    ai_ApplyOptions();
  }
  d2_CloseView(form);
}

/* d2.h's D2SURF (the 0x40-byte screen surface): the two fields the screen shot reads. Type debt: d2.c
   defines d2_ScreenSurf as void * (D2SURF itself is in d2_types.h). */
extern D2SURF *d2_ScreenSurf; /* 0x6ed924, d2.h */
int d2_LockSurface(
    D2SURF *surf); /* 0x479020, d2.h: locks the surface (pixels in bits) */
int d2_UnlockSurface(D2SURF *surf);   /* 0x4790e0, d2.h */

/* cm.h's save-request state (the 0x0f the network message carries) and the acknowledgement slots. */
extern int
    cm_RequestedSaveSlot; /* 0x6f25c8, cm.h: the save slot the request asked for */
extern char cm_RequestedSaveName
    []; /* 0x6f25d0, cm.h: the save name the request carried */
extern int cm_SaveAcks
    []
    [2]; /* 0x76fa20, cm.h: 8 slots; [0] = the player's netId, [1] = the
            save name hash, -1 when empty (message 0x10 fills the first free) */

/* 0x5d6f40, creates one menu button of an options dialog (84 B): a control of the dialog (picture
   0xbf, the caption texts text1 / text2) at x 0x20 and the row's y, centred (d2_Objs[id].centred,
   d2_SetObjWidth re-centres it on the 300 width). The twin of main_MenuButton (row stride 0x2b).
   Returns the control id. */
int ai_MenuButton(int row, char *text, int win) {
  int id;

  id = d2_WinCreateSlider(0x20, row * 0x2e + 10, 0xbf, text, win);
  d2_Objs[id].centred = 1;
  d2_SetObjWidth(id, 300);
  return id;
}
/* 0x5d6fa0, the black fade in of a screen change (259 B): d2_StartFade (0, 0, screen width
   0xfb9072, height 0xfb9070, "BLACK" 0x5fea38, 0x1e, 1) runs until the fade record's flags byte has bit 2,
   pumping sv_RunFrame with the frame flags 0x760638 & ~0x2000 | 0x100000. Then the dirty-guard rectangle
   0xfb9060 .. 0xfb906c takes the current screen size (right = top = 0, so every d2_AddDirty test hits and
   the game screen redraws fully), 0x760638 = 0x24087, and the engine is reset
   (sv_DisableVisibleWidgets (1), d2_ClearScreen, d2_ShowPicture (0x794), d2_ReleaseFade (fade),
   sv_SetPanelEnabled (0)) and a second black fade (0x32, 10) is started as the new screen's black cover. */

void ai_LeaveGameScreen(void) {
  D2FADE *fade;
  int flags;
  short w, h;

  flags = (sv_FrameMask & ~0x2000) | 0x100000;
  fade = d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x1e, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, flags);
  }
  d2_DirtyRect.right = 0;
  w = d2_ScreenW;
  d2_DirtyRect.left = w;
  d2_DirtyRect.top = 0;
  h = d2_ScreenH;
  d2_DirtyRect.bottom = h;
  sv_FrameMask = 0x24087;
  sv_DisableVisibleWidgets(1);
  d2_ClearScreen();
  d2_ShowPicture(0x794);
  d2_ReleaseFade(fade);
  sv_SetPanelEnabled(0);
  d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x32, 10);
}
/* 0x5d7080, the black fade out back to the game (222 B), the twin of 0x5d6fa0: d2_StartFade
   (0, 0, width, height, "BLACK", 0x1e, 1) runs until bit 2, pumping sv_RunFrame (0, 0x24087). When the
   game is not over (ai_GameOver 0x6f259c == 0) the dirty-guard rectangle 0xfb9060 .. 0xfb906c is restored
   from sv_ViewRectLeft .. sv_ViewRectBottom 0x6248a4 .. 0x6248b0, the engine resumes
   (d2_ClearScreen, sv_SetPanelEnabled (1), sv_RedrawScreen, sv_DisableVisibleWidgets (0),
   d2_ReleaseFade, then the black cover d2_StartFade (.., 0x32, 10)); when the game is over only
   d2_ClearScreen / d2_ReleaseFade run and ai_FrameWait 0x6f22bc = 3 keeps the frame for 3 more rounds. */

void ai_ResumeGameScreen(void) {
  D2FADE *fade;

  fade = d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x1e, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, 0x24087);
  }
  if (ai_GameOver != 0) {
    d2_ClearScreen();
    d2_ReleaseFade(fade);
    ai_FrameWait = 3;
    return;
  }
  d2_DirtyRect.right = sv_ViewRectRight;
  d2_DirtyRect.left = sv_ViewRectLeft;
  d2_DirtyRect.top = sv_ViewRectTop;
  d2_DirtyRect.bottom = sv_ViewRectBottom;
  d2_ClearScreen();
  sv_SetPanelEnabled(1);
  sv_RedrawScreen();
  sv_DisableVisibleWidgets(0);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x32, 10);
}
/* 0x5d7160, the screenshot into the small screen image ai_ScreenImage (690 B): locks the screen
   surface (d2_ScreenSurf), samples its pixels (+0x1c, pitch +0x10) into a 0x25800 byte 16-bit buffer
   (mem_Alloc "!f3:ScreenShot") at the scale 0.003125 per source pixel - the original keeps one float
   step, width * 0.003125, and advances it over the 0x140 columns and the 0xf0 rows with an x / y
   accumulator (the row and column are the float -> int converts 0x5de518). Then surf_ScaleBlit
   0x420140 shrinks the buffer into the 0x78 x 0xa0 image ai_ScreenImage 0x766320 (pitch 0x140; the
   source desc carries the display masks dd_RMask / dd_GMask / dd_BMask, both descs are 16 bpp) and the
   buffer is freed. Void; when the surface does not lock it returns early. */

void ai_Screenshot(void) {
  DDSURFACEDESC2 src, dst;
  unsigned short *buf;
  float step, xf;
  int i = 0, x, y;
  float yf = 0.0f;

  step = (float)d2_ScreenW * 0.003125f;
  if (d2_LockSurface(d2_ScreenSurf) == 0)
    return;
  buf = mem_Alloc(0x25800, "!f3:ScreenShot");
  for (y = 0xf0; y != 0; y--) {
    int row;

    xf = 0.0f;
    row = (int)yf * d2_ScreenSurf->pitch;
    for (x = 0x140; x != 0; x--) {
      int col = (int)xf;
      xf += step;
      buf[i++] = d2_ScreenSurf->bits[col + row];
    }
    yf += step;
  }
  d2_UnlockSurface(d2_ScreenSurf);
  D3_ZERO(&src, sizeof(src));
  src.dwSize = sizeof(src);
  src.dwWidth = 0x140;
  src.dwHeight = 0xf0;
  src.lPitch = 0x280; /* 0x140 pixels of 16 bits */
  src.lpSurface = buf;
  src.ddpfPixelFormat.dwRBitMask = dd_RMask;
  src.ddpfPixelFormat.dwGBitMask = dd_GMask;
  src.ddpfPixelFormat.dwBBitMask = dd_BMask;
  src.ddpfPixelFormat.dwRGBBitCount = 0x10;
  D3_ZERO(&dst, sizeof(dst));
  dst.dwSize = sizeof(dst);
  dst.dwWidth = 0xa0;
  dst.dwHeight = 0x78;
  dst.lPitch = 0x140; /* 0xa0 pixels of 16 bits */
  dst.lpSurface = ai_ScreenImage;
  dst.ddpfPixelFormat.dwRGBBitCount = 0x10;
  surf_ScaleBlit(&dst, &src);
  mem_Free(buf);
}
/* 0x5d7320, loads the loading screen image (275 B): opens path (vfs_Tfopen, "rb", vfs_Root), reads
   0xe100 bytes (ls_Read 0x51c920, 0x78 x 0xa0 RGB triples) and converts them to the 16-bit pixels of
   ai_ScreenImage 0x766320 (dd_RGB, the pixel index runs across both loops), then frees the buffer and
   closes. Returns nothing (the original returns no value; the callers ignore it). */

void ai_LoadScreenImage(char *path) {
  unsigned char *buf;
  VFSFILE *h;
  int i = 0, x, y;

  h = vfs_Tfopen(path, "rb", vfs_Root);
  if (h == 0)
    return;
  buf = (unsigned char *)mem_Alloc(0xe100, "ls:tmp");
  ls_Read(buf, 0xe100, 1, h);
  for (y = 0; y < 0x78; y++) {
    for (x = 0; x < 0xa0; x++) {
      ai_ScreenImage[i] = dd_RGB(buf[i * 3], buf[i * 3 + 1], buf[i * 3 + 2]);
      i++;
    }
  }
  if (buf != 0)
    mem_Free(buf);
  vfs_fclose(h);
}
/* 0x5d73e0, is there a character that can be quicksaved (78 B): 0 -> no game (ai_GameState 0x6f25ac
   == 0); otherwise walks the character records (ai_Chars + 2, stride 0x21c) for a living player (kind
   6 / 7) that belongs to a scene party (partyId != -1); 0 if found, 1 when the walk passes
   the last record (its kind byte at 0x7d5f82) */

int ai_HasQuicksavePlayer(void) {
  AICHAR *p;
  int r;

  r = 1;
  if (ai_GameState == 0)
    r = 0;
  else {
    p = ai_Chars;
    do {
      if (p->health > 0 && (p->kind == 6 || p->kind == 7) && p->partyId != -1)
        return 0;
      p++;
    } while ((intptr_t)&p->kind < (intptr_t)&ai_Chars[0x300].kind);
  }
  return r;
}
/* 0x5d7430, the quicksave: in a normal game (ai_GameFlags bit 2 clear, bit 7 clear) it shows the
   "Quicksave" status text (sv_SetStatusText 0x52e330), pumps one frame (sv_RunFrame 0x5309a0 (0,
   0x657c7)), takes the screenshot (ai_Screenshot 0x5d7160), sets the save slot (ls_SaveSlot = 1),
   writes the save (ls_SaveGame 0x5190b0: "Gamedata\Saves\Quicksave.SAV" 0x62db54, "Quicksave"
   0x62db74, 1) and clears the status text (ch_EmptyName 0x631090). In a network game (bit 2): without
   bit 4 it shows TXT_OPTIONEN_NETZWERK_STATUS_SERVER_ONLY; when ai_HasQuicksavePlayer finds no saveable player it
   shows TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE; otherwise it sends the 0xf request (CMQUICKSAVE: slot 1, name
   "QUICKSAVE" 0x624528) through cm_SendExSysMessage, then waits for the message slot to change
   (cm_GetSlotState) while pumping the net (sv_PumpNet 0x52fe00). Void; the callers ignore the result. */

void ai_Quicksave(void) {
  CMQUICKSAVE rec;
  char flags;
  int msg;
  int r;

  flags = ai_GameFlags;
  if ((flags & 4) != 0) {
    if ((flags & 0x10) == 0) {
      sv_SetStatusText(txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SERVER_ONLY]);
      return;
    }
    if (ai_HasQuicksavePlayer() == 0) {
      sv_SetStatusText(txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_NO_SAVE]);
      return;
    }
    memset(&rec, 0, sizeof(rec));
    rec.slot = 1;
    strcpy(rec.name, "QUICKSAVE");
    msg = cm_SendExSysMessage(0xf, &rec);
    r = cm_GetSlotState(msg);
    if (r == 0) {
      do {
        sv_PumpNet();
        r = cm_GetSlotState(msg);
      } while (r == 0);
    }
    return;
  }
  if ((flags & 0x80) != 0)
    return;
  sv_SetStatusText("Quicksave");
  sv_RunFrame(0, 0x657c7);
  ai_Screenshot();
  ls_SaveSlot = 1;
  ls_SaveGame("Gamedata\\Saves\\Quicksave.SAV", "Quicksave", 1);
  sv_SetStatusText(ch_EmptyName);
  return;
}
/* 0x5d7530, saves a network game (0x237 B): saveName is the file name under Gamedata/network, name the
   save name recorded in the header. sv_FrameMask gets 0x20000 and the 8 acknowledgement slots cm_SaveAcks
   are cleared; only in a network game (ai_GameFlags bit 2): the other players are told the status text
   TXT_OPTIONEN_NETZWERK_STATUS_SAVE (sv_BroadcastText), the player count (kind 6 / 7 records with an id) goes into
   ai_NumPlayers, name into ls_SavePath, ls_SaveSlot takes the requested slot cm_RequestedSaveSlot, the
   standard city screen is shown, then a .SAV file is created with the save header (flag 5) and read back
   to hash the header's 0x78 bytes (util_Hash). The hash and the local player's netId (ai_Chars) go into
   the 0x7c-byte system message 0x10, which the peers acknowledge by filling cm_SaveAcks; the function
   pumps the network until as many slots are filled as there are players, then writes the .SRV (flag 6)
   and .SAV (flag 5) saves (ls_SaveGame) and clears the status line. Void; outside a network game it only
   clears the slots. */

void ai_SaveNetworkGame(char *saveName, char *name) {
  char path[MAX_PATH];
  LSHDR hdr;
  int rec[0x1f];
  VFSFILE *h;
  unsigned int hash = 0;
  AICHAR *c;
  int i, n;

  sv_FrameMask |= 0x20000;
  for (i = 0; i < 8; i++)
    cm_SaveAcks[i][0] = -1;
  if ((ai_GameFlags & 4) == 0)
    return;
  sv_BroadcastText(sv_FrameMask, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SAVE]);
  ai_NumPlayers = 0;
  for (i = 0; i < 768; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && (c->kind == 6 || c->kind == 7))
      ai_NumPlayers++;
  }
  strcpy(ls_SavePath.path, name);
  ls_SaveSlot = cm_RequestedSaveSlot;
  ai_LoadScreenImage("Gamedata/cities/standard.scr");
  sprintf(path, "Gamedata\\network\\%s.SAV", saveName);
  h = vfs_Tfopen(path, "wb", vfs_Root);
  if (h != 0) {
    ls_WriteSaveHeader(h, 5);
    vfs_fclose(h);
  }
  h = vfs_Tfopen(path, "rb", vfs_Root);
  if (h != 0) {
    ls_ReadSaveHeader(h, &hdr);
    hash = util_Hash((unsigned char *)&hdr, 0x78);
    vfs_fclose(h);
  }
  memset(rec, 0, sizeof(rec));
  rec[0] = ai_Chars[ai_PlayerId].netId;
  rec[1] = hash;
  cm_SendExSysMessage(0x10, rec);
  if (ai_NumPlayers > 0) {
    do {
      n = 0;
      for (i = 0; i < 8; i++)
        if (cm_SaveAcks[i][0] != -1)
          n++;
      sv_PumpNet();
    } while (n < ai_NumPlayers);
  }
  sv_BroadcastText(sv_FrameMask, txt_Ptrs[TXT_OPTIONEN_NETZWERK_STATUS_SAVE]);
  sprintf(path, "Gamedata\\network\\%s.SRV", saveName);
  ls_SaveGame(path, name, 6);
  sprintf(path, "Gamedata\\network\\%s.SAV", saveName);
  ls_SaveGame(path, name, 5);
  sv_SetStatusText(ch_EmptyName);
}

/* the callees of the front-end stretch (their units' headers are not included here, so their
   prototypes are repeated as the definitions spell them; the building pointers are this TU's ints) */
struct AIBLD;
struct AIOBJ;
void ai_TradeSearchWindow(
    struct AIBLD *bld,
    struct AIOBJ *room); /* 0x595480, lc.c: "HANDEL\HANDEL_SUCHEN" */
int d2_RemoveWindow();

/* 0x5d7770, the options menu screen (1112 B): param none, void. The game screen 0x5d7160 is copied
   into the local 0x2580-dword image, the screen fades black (0x5d6fa0), the window "menu\options"
   0x62dbb8 (0x4741f0 / 0x475870 (1) / 0x475850 (2) / d2_SetForm (0)) with the screen 0x52ea30
   (0x6ed938) and 0x520f20 is shown and the seven buttons are built by 0x5d6f40 (the texts 0x1441330
   .. 0x1441348, the font 0x6ed938): ids 0 / 1 (load / save: 0x475e40 off in a network game), 2 (leave
   the game, confirmed in the 0x200-byte text buffer), 3 (graphics options 0x5d5fd0), 4 (sound options
   0x5d6580), 5 (game options 0x5d6950) and 7 (back), then the radio group 0x46c490 (7, id0, id1, id2,
   id3, id4, id5, id7), 0x423a50 (0) and the frame flags 0x6f0b60 saved / cleared, 0x4c3140. The pump
   0x5309a0 (0x5d7770, 0x24087) loops: d2_MenuNavigate (group); a pending screen 0x6f22a0 = 1 on
   0x14673a0 / 0x1468410; a click 0x5fe710: id0 -> 0x475590 (wnd, 0), 0x5d4080 () -> the game start
   (0x6f25a0 = 0x6f259c = 1, 0x52fb50 (0x53bb20)); id1 -> 0x5d4920 / 0x5d45d0 (the image); id5 ->
   0x5d6950; id2 -> the confirmation text 0x5176d0 (id 0x1ca4) + the box 0x5d3810 -> 0x4c3f90 /
   0x4c3ae0 wait, 0x6f259c = 1, 0x52fb50; id3 -> 0x5d5fd0; id4 -> 0x5d6580; id7 -> 0x6f22a0 = 1.
   The click chain order is id0, id1, id5, id2, id3, id4, id7 (the original's compare order, not the
   creation order). On a zero pump: 0x5d7080 (fade out), 0x6333e0 = 0, 0x6f25ae = 0, d2_RadioClear,
   d2_CloseView, the ambient volume restored from the sfx option byte, 0x6f0b60 restored, 0x4c30e0,
   and with the sign bit of the game flags set and no game end (0x6f259c) 0x576030 (tail call). */
void ai_OptionsMenu(void) {
  int image[0x2580];
  char text[0x200];
  int wnd, group, pump;
  int id0, id1, id2, id3, id4, id5, id7;
  int saved;
  int click;

  ai_Screenshot();
  memcpy(image, ai_ScreenImage, sizeof(image));
  ai_LeaveGameScreen();
  wnd = d2_OpenForm(0, 0, "menu\\options");
  sv_SetScreenCenter(0x24087);
  d2_PlaceViewWindows(wnd, 1);
  d2_PlaceMainWindow(wnd, 2);
  d2_SetForm(wnd, 0);
  sv_FitForm(d2_LastWindow);
  sv_ResetScreenClip();
  d2_SetForm(0, 0);
  id0 = ai_MenuButton(0, txt_Ptrs[TXT_OPTIONEN_MENUE_LOAD], d2_LastWindow);
  id1 = ai_MenuButton(1, txt_Ptrs[TXT_OPTIONEN_MENUE_SAVE], d2_LastWindow);
  if ((ai_GameFlags & 4) != 0) {
    d2_SetObjEnabled(id0, 0);
    if ((ai_GameFlags & 0x10) == 0)
      d2_SetObjEnabled(id1, 0);
  }
  if ((ai_GameFlags & 0x80) != 0) {
    unk_ClearEndGameGate();
    d2_SetObjEnabled(id0, 0);
    d2_SetObjEnabled(id1, 0);
  }
  sv_MenuOpen = 1;
  id2 = ai_MenuButton(2, txt_Ptrs[TXT_OPTIONEN_MENUE_GAME], d2_LastWindow);
  id3 = ai_MenuButton(3, txt_Ptrs[TXT_OPTIONEN_MENUE_GFX], d2_LastWindow);
  id4 = ai_MenuButton(4, txt_Ptrs[TXT_OPTIONEN_MENUE_SFX], d2_LastWindow);
  id5 = ai_MenuButton(5, txt_Ptrs[TXT_OPTIONEN_MENUE_EXIT], d2_LastWindow);
  if ((ai_GameFlags & 4) == 0)
    tb_Paused = 1;
  id7 = ai_MenuButton(7, txt_Ptrs[TXT_OPTIONEN_MENUE_ZURUECK], d2_LastWindow);
  group = d2_CreateRadioGroup(7, id0, id1, id2, id3, id4, id5, id7);
  msx_SetAmbVolume(0);
  saved = snd_AmbientOn;
  snd_AmbientOn = 0;
  snd_StopMarketAmbience();
  pump = sv_RunFrame(ai_OptionsMenu, 0x24087);
  while (pump != 0) {
    d2_MenuNavigate(group);
    if (dm_L.rup != 0 || kb_Last == 1)
      sv_PopRequest = 1;
    if (dm_L.lclick != 0 && (click = d2_PointerObj) != -1) {
      if (click == id0) {
        d2_SetViewEnabled(wnd, 0);
        if (ai_LoadGameWindow() != 0) {
          ai_LeaveGame = 1;
          ai_GameOver = 1;
          sv_PopTo(main_GameLoop);
        } else {
          d2_SetViewEnabled(wnd, 1);
        }
      } else if (click == id1) {
        d2_SetViewEnabled(wnd, 0);
        if ((ai_GameFlags & 4) == 0)
          ai_SaveOptionWindow(image);
        else
          ai_SaveNameWindow(image);
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id5) {
        d2_SetViewEnabled(wnd, 0);
        txt_Format(
            text,
            TXT_OPTIONEN_VERLASSEN); /* 0x1ca4: the "leave the game?" text of the text table */
        if (ai_MessageBox((intptr_t)text, 1) != 0) {
          int r = cm_SendPlayerId();
          if (r != -1) {
            do {
              if (cm_GetSlotState(r) != 0)
                break;
              sv_PumpNet();
            } while (1);
          }
          ai_GameOver = 1;
          sv_PopTo(main_GameLoop);
        } else {
          d2_SetViewEnabled(wnd, 1);
        }
      } else if (click == id2) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsGameScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id3) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsGfxScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id4) {
        d2_SetViewEnabled(wnd, 0);
        ai_OptionsSfxScreen();
        d2_SetViewEnabled(wnd, 1);
      } else if (click == id7) {
        sv_PopRequest = 1;
      }
    }
    pump = sv_RunFrame(ai_OptionsMenu, 0x24087);
  }
  ai_ResumeGameScreen();
  if ((ai_GameFlags & 4) == 0)
    tb_Paused = 0;
  sv_MenuOpen = 0;
  d2_RadioClear(group);
  d2_CloseView(wnd);
  msx_SetAmbVolume(ai_SoundOptions.sfxVolume);
  snd_AmbientOn = saved;
  snd_StartMarketAmbience();
  if ((ai_GameFlags & 0x80) != 0 && ai_GameOver == 0)
    unk_SetEndGameGate();
}

/* 0x5d7ba0, the credits screen (649 B), opened by the credits button of the main menu (main.c
   0x533850, "ZumGutenEnd.mp3"): a black cover fades in (d2_StartFade 0x4767d0 (0, 0, width, height,
   "BLACK", 0x3c, 1), its flags byte bit 2 = done, pumped with sv_RunFrame 0x5309a0 (0, 0x24087)),
   then the screen switches (d2_ReleaseFade 0x476860, d2_ClearScreen 0x46e990, d2_ShowPicture 0x46cfd0
   (0x7ad), a new black cover (.., 0x3c, 10)) and the credits scroll in a 600-wide window at (100, 0)
   (d2_CreateWindow 0x472390, d2_PlaceWindowScaled 0x475730 (bar, 1)): the text (io_PrintText 0x515960
   (0x2004)) starts one screen height above the window (scrollY = -height) and the window is pumped
   (sv_RunFrame (this, 0x24087)) until the pump returns 0, a key / the mouse or the text bottom
   (height * 1.5 + scrollY > contentHeight) sets the screen close request sv_PopRequest; the frame
   skip of the scroll is the frame rate sv_FramesPerTick 0x62378c (>= 80: 4 rows, >= 30: 2, below: 1
   per frame). A second fade loop (the new black cover, .., 0x3c, 1) scrolls on until that cover ends;
   then the window is removed (d2_RemoveWindow 0x472ce0), the picture 0x797 is shown, the cover
   released and the final black cover (.., 0x3c, 10) drawn with d2_CutsceneActive 0x6ed9d4 cleared. */

void ai_CreditsScreen(void) {
  D2FADE *fade;
  int bar, frames, pump, step;

  step = 4;
  fade = d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x3c, 1);
  while ((fade->flags & 4) == 0)
    sv_RunFrame(0, 0x24087);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x3c, 10);
  d2_ClearScreen();
  d2_ShowPicture(0x7ad);
  bar = d2_CreateWindow(100, 0, 600, d2_ScreenH, 0x10);
  d2_PlaceWindowScaled(bar, 1);
  io_PrintText(TXT_CREDITS);
  d2_LastWindowPtr->scrollY = -d2_ScreenH;
  frames = 0;
  d2_CutsceneActive = 1;
  pump = sv_RunFrame(ai_CreditsScreen, 0x24087);
  while (pump != 0) {
    if (dm_L.rup != 0 || kb_Last != 0)
      sv_PopRequest = 1;
    d2_LastWindowPtr = &d2_Wins[bar];
    if (frames % step == 0)
      d2_LastWindowPtr->scrollY = d2_LastWindowPtr->scrollY + 1;
    frames++;
    if ((double)d2_LastWindowPtr->h * 1.5 + (double)d2_LastWindowPtr->scrollY >
        (double)d2_LastWindowPtr->contentHeight)
      sv_PopRequest = 1;
    if (sv_FramesPerTick >= 80.0f)
      step = 4;
    else if (sv_FramesPerTick >= 30.0f)
      step = 2;
    else if (sv_FramesPerTick < 30.0f)
      step = 1;
    pump = sv_RunFrame(ai_CreditsScreen, 0x24087);
  }
  fade = d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x3c, 1);
  while ((fade->flags & 4) == 0) {
    sv_RunFrame(0, 0x24087);
    d2_LastWindowPtr = &d2_Wins[bar];
    if (frames % step == 0)
      d2_LastWindowPtr->scrollY++;
    if (sv_FramesPerTick >= 80.0f)
      step = 4;
    else if (sv_FramesPerTick >= 30.0f)
      step = 2;
    else if (sv_FramesPerTick < 30.0f)
      step = 1;
    frames++;
  }
  d2_RemoveWindow(bar);
  d2_ShowPicture(0x797);
  d2_ReleaseFade(fade);
  d2_StartFade(0, 0, d2_ScreenW, d2_ScreenH, "BLACK", 0x3c, 10);
  d2_CutsceneActive = 0;
}
/* 0x5d7e90, the pause loop (120 B): sets tb_Paused, shows the "Pause" text (sv_SetStatusText) and
   clears ai_GameState; the pump sv_RunFrame (frame flags sv_FrameMask & ~0x2000 | 0x100000) runs
   while it returns nonzero and the last key (kb_Last) is not '9'. Then the status text is reset
   (ch_EmptyName), tb_Paused cleared and ai_GameState set. */

void ai_PauseGame(void) {
  int flags;
  int r;

  flags = sv_FrameMask & ~0x2000 | 0x100000;
  tb_Paused = 1;
  sv_SetStatusText("Pause");
  ai_GameState = 0;
  r = sv_RunFrame(0, flags);
  while (r != 0 && kb_Last != '9')
    r = sv_RunFrame(0, flags);
  sv_SetStatusText(ch_EmptyName);
  tb_Paused = 0;
  ai_GameState = 1;
}

/* The message filter's row captions (the text system fills the 0x1441500 .. slots at run time) and
   the getter / setter of its mask (he.c: message kind 0x605 .. 0x60d <-> bit 0 .. 0x100 of 0x6f263c). */
void he_SetMessageKindFiltered(
    int kind, int filtered); /* 0x575710, he.c: sets / clears the kind's bit */
void d2_SetCaption(
    int obj, char *text); /* 0x473540, d2.h: sets the caption and its width */

/* 0x5d7f10, the message filter window "menu\messagefilter" 0x62dbc8 (390 B), opened from the message
   box's menu: the nine message kinds 0x605 .. 0x60d become a column of checkbox rows (d2_WinOpenPic
   0x4731d0 at x 8, y i * 0x1c + 10, the picture i + 0x605, on the window 0x6ed938): each row is a
   checkbox (checkable and interactive), gets the font 0x55 and the caption TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG + i,
   a 0x78 x 0x1e text box (picW, captionX 0x1e, captionY 3) and is checked while the kind is not
   filtered (he_IsMessageKindFiltered 0x575640). The screen is pumped (sv_RunFrame 0x5309a0 (this,
   0x677c7)) until the pump returns 0; a mouse event / the key 1 closes it (sv_PopRequest 0x6f22a0)
   after every row's checkbox state has been written back into the filter mask
   (he_SetMessageKindFiltered 0x575710, checked = not filtered), and d2_CloseView 0x4758f0 frees the
   view. Void. */
void ai_MessageFilterScreen(void) {
  int wnd, pump, i, id;
  int rows[16]; /* the nine checkbox rows (the frame holds 16) */

  wnd = d2_OpenForm(0, 0, "menu\\messagefilter");
  d2_CentreViewWindows(wnd);
  d2_SetForm(wnd, 2);
  i = 0;
  do {
    id = d2_WinOpenPic(8, i * 0x1c + 10, i + 0x605, d2_LastWindow);
    rows[i] = id;
    d2_Objs[id].checkable = 1;
    d2_Objs[id].interactive = 1;
    d2_SetObjFont(id, 0x55);
    d2_SetCaption(id, txt_Ptrs[TXT_OPTIONEN_MESSAGE_FILTER_BEZEICHNUNG + i]);
    d2_Objs[id].picW = 0x78;
    d2_Objs[id].captionX = 0x1e;
    d2_Objs[id].captionY = 3;
    d2_SetObjValue(id, he_IsMessageKindFiltered(i + 0x605) == 0);
    i++;
  } while (i < 9);
  pump = sv_RunFrame(ai_MessageFilterScreen, 0x677c7);
  while (pump != 0) {
    if (dm_L.rup != 0 || kb_Last == 1) {
      sv_PopRequest = 1;
      i = 0;
      do {
        he_SetMessageKindFiltered(i + 0x605, d2_GetObjValue(rows[i]) == 0);
        i++;
      } while (i < 9);
    }
    pump = sv_RunFrame(ai_MessageFilterScreen, 0x677c7);
  }
  d2_CloseView(wnd);
}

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
