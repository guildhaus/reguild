/* gfx.c -- 0x476b90..0x479d00 of the "d2" 2D layer, probably D:\develop\Units\d2.v1\GFX.C (its own TU,
   not d2.c's): the item list shown next to the pointer (id / amount pairs, drawn with the pointer picture), pointer
   picture, hover and scroll wheel handling of windows, the surfaces of the item list, editing of input fields
   (keys, mouse drag, slider objects), input focus, mouse handling and hit rectangles, 24 bit bmp loading, and the
   GFX.C surfaces (create, free, lock, unlock, blits, pixels, clip). One TU: d2_FocusInput matches only with
   d2_CountPointerItems defined above it; the GFX.C __LINE__ 0x43f inside d2_MakeSurface fits a file that starts
   about at 0x476c00. Ends where shp.c's .data starts (0x5fed74). Names are ours.
   Open: the start (the d2.c seam near 0x476b90) is unproven; .bss is COMMON, no lead.
   Open: gfx.h is not canonical - most gfx.c functions are declared in d2.h, with copies in cm.h / rt.h.
   unit of rea 8cef7d5b (src/game/gfx.c); boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include "d3.h"
#include "di_input.h"
#include "tb.h"
#include "txt.h"
#include "txt_views.h"
#include "dd_vesa.h"
#include "gfx.h"
#include "shp_bank.h"
#ifdef REA_FRAME_DUMP
#include "rea_dump.h" /* debug build: REA_DUMP_TRACE */
#endif
#include "data_views.h"
#include "d3_io_a.h"
#include "f3init.h"
#include "mem.h"
#include "sblib.h"
#include "sv.h"
#include "d2.h"
void d2_ScrolledNotify(
    int win); /* unlinked, defined at the end of the unit (an empty body above its caller would let VC6 drop the call) */
/* clang-format off */
void d2_MoveObj(int x, int y, int obj);  /* 0x46cda0, @original: d2.c defines it with short x, y (d2.h does not declare it, cm.h is not included); this unit pushes int coordinates (movsx) */
/* clang-format on */

/* 0x476b90, adds amount to the item list drawn next to the pointer: the entry of picture id (first match, else
   the first free one); no effect when amount is 0 or the list is full (6 entries) */
void d2_AddPointerItem(int id, int amount) {
  int i;

  if (amount != 0) {
    for (i = 0; i < 6; i++)
      if (d2_ItemsPointer[i].id == id)
        break;
    if (i == 6) {
      for (i = 0; i < 6; i++)
        if (d2_ItemsPointer[i].id == -1)
          break;
      if (i == 6)
        return;
    }
    d2_ItemsPointer[i].id = id;
    d2_ItemsPointer[i].amount += amount;
  }
}
/* 0x476c00, sets the entry of picture id in the item list drawn next to the pointer (first match, else the
   first free one); amount 0 frees the entry, a full list is no effect */

void d2_SetPointerItem(int id, int amount) {
  int i;

  for (i = 0; i < 6; i++)
    if (d2_ItemsPointer[i].id == id)
      break;
  if (i == 6) {
    for (i = 0; i < 6; i++)
      if (d2_ItemsPointer[i].id == -1)
        break;
    if (i == 6)
      return;
  }
  d2_ItemsPointer[i].id = id;
  d2_ItemsPointer[i].amount = amount;
  if (amount == 0) {
    d2_ItemsPointer[i].amount = 0;
    d2_ItemsPointer[i].id = -1;
  }
}
/* 0x476c70, empties the item list drawn next to the pointer (all 6 entries free) */

void d2_ClearPointerItems(void) {
  int i;

  for (i = 0; i < 6; i++) {
    d2_ItemsPointer[i].amount = 0;
    d2_ItemsPointer[i].id = -1;
  }
}
/* 0x476c90, number of entries in use (id != -1) of the item list drawn next to the pointer */

int d2_CountPointerItems(void) {
  int i, n = 0;

  for (i = 0; i < 6; i++)
    if (d2_ItemsPointer[i].id != -1)
      n++;
  return n;
}
/* 0x476cb0, draws the pointer at x, y on surf: the pointer picture (or the pointer sprite d2_PointerSprite when
   one is set, moved to x, y) and the item list drawn next to it, amounts under the pictures; locks the surface
   while it draws and unlocks it again unless the caller held it locked; no effect during a cutscene */

#ifdef DCP_TARGET_tl
/* tl:0x466500, the TL's: no surface lock and no dirty rectangle; the item pictures at half size through
   d2_DrawShapeScaledLit */
void d2_DrawPointer(D2SURF *surf, int x, int y, int a, int b) {
  int n, px, py, saved, i;
  int c0, c1, c2, c3;
  void *pic;
  int amt, id;
  D2FRCT *f;
  char buf[0x40];
  char *s, *d;

  if (d2_CutsceneActive == 0) {
    c0 = d2_ClipLeft;
    c1 = d2_ClipTop;
    c2 = d2_ClipRight;
    c3 = d2_ClipBottom;
    d2_SetClipRect(0, 0, surf->w, surf->h);
    if (d2_PointerSprite == -1) {
      /* draft: tl:0x46655d reads d2_PointerLook as a dword and masks it (and eax, 0xffff), as if this unit saw it
         as an int; ours loads the short (xor / mov ax); & 0xffff compiles the same. (unsigned)d2_PointerLook &
         0xffff gets the and but loads the word (mov ax); casts through int, long, unsigned short, % 0x10000 and
         shifts do not load the dword. The setter in this unit (tl:0x4667f8) stores a word. */
      d2_DrawShape(x, y, surf, d2_PointerPic, (unsigned short)d2_PointerLook);
    } else {
      d2_Anims[d2_PointerSprite].x = (short)x;
      d2_Anims[d2_PointerSprite].y = (short)y;
      d2_DrawAnim(d2_PointerSprite, surf);
    }
    saved = d2_CurrentFont;
    d2_SetFont(d2_DefaultFont + 1);
    n = 0;
    for (i = 0; i < 6; i++) {
      f = &d2_ItemsPointer[i];
      if (f->id != -1) {
        px = x + d2_Pics[d2_PointerPicIndex].w + (n % 3) * 0x1a;
        py = (d2_FontHeight_val + 0x1a) * (n / 3) + y;
        pic = d2_GetPic(f->id);
        if (d2_DrawShapeScaledLit(px, py, surf, pic, d2_PicShift, 0.5f, 0)) {
          amt = f->amount;
          id = f->id;
          if (id >= 0xdf && id < 0x3bb) {
            if (amt != -1) {
              sprintf(buf, "%i", amt);
            } else {
              s = txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 6];
              d = buf;
              while ((*d++ = *s++) != 0)
                ;
            }
          } else {
            sprintf(buf, "%i", amt);
          }
          d2_DrawTextBox(px - 8, py + 0x18, 0x28, d2_FontHeight_val, surf, buf, 8);
        }
        n++;
      }
    }
    d2_SetFont(saved);
    d2_SetClipRect(c0, c1, c2, c3);
  }
}
#else
void d2_DrawPointer(D2SURF *surf, int x, int y, int a, int b) {
  int n, px, py, saved, hold, i;
  int c0, c1, c2, c3;
  void *pic;
  int amt, id;
  D2FRCT *f;
  char buf[0x40];
  char *s, *d;

  if (d2_CutsceneActive == 0 &&
      ((hold = surf->locked) != 0 || d2_LockSurface(surf) != 0)) {
    c0 = d2_ClipLeft;
    c1 = d2_ClipTop;
    c2 = d2_ClipRight;
    c3 = d2_ClipBottom;
    d2_SetClipRect(0, 0, surf->w, surf->h);
    if (d2_PointerSprite == -1) {
      d2_DrawShape(x, y, surf, d2_PointerPic, (unsigned char)d2_PointerLook);
    } else {
      d2_Anims[d2_PointerSprite].x = (short)x;
      d2_Anims[d2_PointerSprite].y = (short)y;
      d2_DrawAnim(d2_PointerSprite, surf);
    }
    saved = d2_CurrentFont;
    d2_SetFont(d2_DefaultFont + 1);
    n = 0;
    for (i = 0; i < 6; i++) {
      f = &d2_ItemsPointer[i];
      if (f->id != -1) {
        px = x + d2_Pics[d2_PointerPicIndex].w + (n % 3) * 0x1a;
        py = (d2_FontHeight_val + 0x1a) * (n / 3) + y;
        pic = d2_GetPic(f->id);
        if (d2_DrawShapeScaled(px, py, surf, pic, d2_PicShift, -2, 0)) {
          amt = f->amount;
          id = f->id;
          if (id >= 0xdf && id < 0x3bb) {
            if (amt != -1) {
              sprintf(buf, "%i", amt);
            } else {
              s = txt_Ptrs[TXT_M_HANDEL_TRANSPORT_OPTIONEN + 6];
              d = buf;
              while ((*d++ = *s++) != 0)
                ;
            }
          } else {
            sprintf(buf, "%i", amt);
          }
          d2_DrawTextBox(px - 8, py + 0x18, 0x28, d2_FontHeight_val, surf, buf, 8);
        }
        n++;
      }
    }
    d2_AddDirty(x, y, 0x80, 0x80);
    d2_SetFont(saved);
    d2_SetClipRect(c0, c1, c2, c3);
    if (hold == 0)
      d2_UnlockSurface(surf);
  }
}
#endif
/* 0x476f00, draws the pointer at the mouse position plus x, y */

int d2_DrawMousePointer(int x, int y) {
  int a = 6, b = 6;
  int px = d2_iMouseX + x;
  int py = gfx_MouseY_val + y;
  if (d2_PointerPic == 0)
    d2_PointerPic = d2_GetPic(d2_FindPic("_MOUSE_CURSOR"));
  if (dm_L.ldown != 0) {
    px--;
    py++;
    a = 7;
    b = 5;
  }
  d2_DrawPointer(d2_ScreenSurf, px, py, a, b);
  return 1;
}
/* 0x476f80, sets (pic != 0) or removes the sprite of the pointer */

void d2_SetPointerSprite(int a, int pic) {
  if (pic != 0) {
    if (d2_PointerSprite != -1) {
      d2_FreeAnim(d2_PointerSprite);
      d2_PointerSprite = -1;
    }
    d2_PointerSprite = d2_StartAnim(d2_iMouseX, gfx_MouseY_val, d2_GetPic(pic), 0);
    return;
  }
  if (d2_PointerSprite != -1) {
    d2_FreeAnim(d2_PointerSprite);
    d2_PointerSprite = -1;
  }
  d2_PointerLook = 0;
}
/* 0x477000, hover time and the scroll wheel / scroll buttons of windows */

void d2_UpdateHoverScroll(void) {
  int saved = -1;
  D2WIN *w, *tw;
  int i, step, bd, bu;

  if (d2_HoverObj != d2_HoverPrevObj || d2_iMouseX < d2_HoverX - 5 ||
      gfx_MouseY_val < d2_HoverY - 5 || d2_iMouseX > d2_HoverX + 5 ||
      gfx_MouseY_val > d2_HoverY + 5 || dm_L.ldown != 0) {
    d2_RightHeldObjectVal = -1;
    gfx_TickHover = tb_AnimTick;
#ifdef DCP_TARGET_tl /* tl:0x466880: after the position */
    d2_HoverX = d2_iMouseX;
    d2_HoverY = gfx_MouseY_val;
    d2_RightHolding = 0;
#else
    d2_RightHolding = 0;
    d2_HoverX = d2_iMouseX;
    d2_HoverY = gfx_MouseY_val;
#endif
  }
  if (d2_RightHeldObjectVal == -1) {
    if (d2_HoverObj != -1 && dm_L.rhold != 0) {
      d2_RightHeldObjectVal = d2_HoverObj;
      d2_HoverX = d2_iMouseX;
      d2_HoverY = gfx_MouseY_val;
      d2_RightHolding = 1;
      goto held;
    }
  } else if (d2_RightHolding != 0) {
  held:
    if (dm_L.rhold == 0) {
      d2_RightHeldObjectVal = -1;
      gfx_TickHover = tb_AnimTick;
      d2_HoverX = d2_iMouseX;
      d2_HoverY = gfx_MouseY_val;
      d2_RightHolding = 0;
      di_ClearEvents(0x10);
    }
  }
  d2_HoverPrevObj = d2_HoverObj;
  d2_TailXMouse = d2_iMouseX;
  d2_YLastMouse = gfx_MouseY_val;
  if (d2_CurrentFont != -1)
    saved = d2_CurrentFont;
  for (i = 0; i < 0x60; i++) {
    w = &d2_WinsTbl[i];
    if ((w->flags & 0x200) && w->active == 1 && w->font != 0)
      d2_SetFont(w->font);
  }
  if (d2_HitWindow != -1 && (w = &d2_WinsTbl[d2_HitWindow]) != 0 &&
      dm_L.ldown != 0 && (bd = w->btndown) != -1 && (bu = w->btnup) != -1 &&
      d2_FocusedInput == 0) {
    if (d2_PointerObj == bd) {
      tw = &d2_WinsTbl[d2_Objs_ptr[bd].winIndex];
      if (tw->scrollRemY == tw->scrollStep || tw->scrollRemY == 0)
        d2_ScrollWindowBy(0, tw->visible, tw->id);
    } else if (d2_PointerObj == bu) {
      tw = &d2_WinsTbl[d2_Objs_ptr[bu].winIndex];
      if (tw->scrollRemY == tw->scrollStep || tw->scrollRemY == 0)
        d2_ScrollWindowBy(0, -tw->visible, tw->id);
    }
  }
  if (d2_PointerWinVisible != -1) {
    w = &d2_WinsTbl[d2_PointerWinVisible];
    if (w != 0) {
      if (dm_L.wup - dm_L.wdown != 0 && (step = w->visible) != 0 &&
          d2_FocusedInput == 0) {
        if (dm_L.wup != 0)
          d2_ScrollWindowBy(0, -step, w->id);
        else if (dm_L.wdown != 0)
          d2_ScrollWindowBy(0, step, w->id);
      }
    }
  }
  if (saved != -1)
    d2_SetFont(saved);
}
/* 0x477320, creates the surfaces of the item list: one 64x64 (d2_SurfListItem64), three 128x128 and one 256x256
   slot (keys -1, empty); resets the pointer picture, the text cursor offset (-7 when the cursor picture is the
   extra symbols') and the six held pointer items */

void d2_CreateItemListSurfaces(void) {
  D2SURF desc;
  int i;

  d2_PointerPic = 0;
  d2_PointerLook = 0;
#ifndef DCP_TARGET_tl /* the TL's text cursor is always 7 pixels up (tl:0x466af0 has no such store) */
  d2_TextCursorOffset = (d2_TextCursorPic != d2_ExtraSymbolsPic) ? 0 : -7;
#endif
  memset(&desc, 0, sizeof desc);
  desc.w = 0x40;
  desc.h = 0x40;
  d2_SurfListItem64 = d2_MakeSurface(&desc, 1);
  for (i = 0; i < 3; i++) {
    memset(&desc, 0, sizeof desc);
    d2_ItemListSurf128[i].key0 = -1;
    d2_ItemListSurf128[i].key1 = -1;
    desc.w = 0x80;
    desc.h = 0x80;
    d2_ItemListSurf128[i].surf = d2_MakeSurface(&desc, 3);
  }
  memset(&desc, 0, sizeof desc);
  d2_ItemListSurf256Data.key0 = -1;
  d2_ItemListSurf256Data.key1 = -1;
  desc.w = 0x100;
  desc.h = 0x100;
  d2_ItemListSurf256Data.surf = d2_MakeSurface(&desc, 3);
  for (i = 0; i < 6; i++) {
    d2_ItemsPointer[i].id = -1;
    d2_ItemsPointer[i].amount = 0;
  }
}
/* 0x477420, frees the surfaces of the item list, the slots' keys set back to -1 (empty) */

void d2_FreeItemListSurfaces(void) {
  int i;

  if (d2_SurfListItem64 != 0) {
    d2_FreeSurface(d2_SurfListItem64);
    d2_SurfListItem64 = 0;
  }
  for (i = 0; i < 3; i++) {
    if (d2_ItemListSurf128[i].surf != 0) {
      d2_FreeSurface(d2_ItemListSurf128[i].surf);
      d2_ItemListSurf128[i].surf = 0;
      d2_ItemListSurf128[i].key0 = -1;
      d2_ItemListSurf128[i].key1 = -1;
    }
  }
  d2_FreeSurface(d2_ItemListSurf256Data.surf);
  d2_ItemListSurf256Data.key0 = -1;
  d2_ItemListSurf256Data.key1 = -1;
  d2_ItemListSurf256Data.surf = 0;
}
/* 0x4774a0, sets the value of a number input from the mouse drag (val at y0, now at y1) */

void d2_DragInputValue(D2INPUT *in, int val, int y0, int y1) {
  int step, max, min;

  step = d2_InputStep(in);
  in->value = val - step * ((y1 - y0) / 4);
  val = in->value;
  max = in->maxval;
  if (val > max) {
    in->value = max;
  } else {
    min = in->minval;
    if (val < min) {
      if (((char)in->flags & 0x40) == 0 || val != -1 || min != 0 || max != 0)
        in->value = min;
      else
        in->value = -1;
    }
  }
  itoa(in->value, in->text, 10);
}
/* 0x477530, ends the editing of the input field */

void d2_EndInputEdit(void) {
  if (d2_FocusedInput != 0) {
    d2_Objs_ptr[D2CUR->obj].highlighted = 0;
    d2_FocusedInput = 0;
    if (d2_LimitsChanged != -1) {
      d2_LimitsChanged = -1;
      di_MaxY = d2_SavedMaxYVal;
      di_MinY = d2_YSavedMin;
    }
  }
}

#define FOCUS_SET                                                              \
  d2_Objs_ptr[D2CUR->obj].highlighted = 1;                                         \
  d2_InputDragOffsetY = di_MaxY - y;                                           \
  d2_DragValueInput = D2CUR->value;                                            \
  d2_ReleasedDragInput = 0;

/* 0x477590, keyboard input of the input field being edited */
void d2_InputKey(void) {
  int y = dm_L.y;
  int len, max, i;
  D2WIN *w;

  if (dii_Last == 0)
    return;
  switch (dii_Last) {
  case 0xe:
    len = strlen(D2CUR->text);
    if (len > 0)
      D2CUR->text[len - 1] = 0;
    dii_Last = 0;
    break;
  case 0x1c:
    d2_Objs_ptr[D2CUR->obj].highlighted = 0;
    d2_FocusedInput = 0;
    d2_ClickUsed = 0;
    if (d2_TextCursorSprite != -1) {
      d2_RemoveObj(d2_TextCursorSprite);
      d2_TextCursorSprite = -1;
    }
    break;
  case 1:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x57:
  case 0x58:
    break;
  case 0xf:
    w = d2_Objs_ptr[D2CUR->obj].win;
    if (kb_Down[0x36] == 0 && kb_Down[0x2a] == 0) {
      if (gfx_FocusObjIdx >= w->nobjs - 1)
        gfx_FocusObjIdx = -1;
      for (i = gfx_FocusObjIdx + 1; i < w->nobjs; i++) {
        if (d2_Objs_ptr[w->objs[i]].type == 0x41 &&
            d2_Objs_ptr[w->objs[i]].disabled == 0) {
          gfx_FocusObjIdx = i;
          d2_Objs_ptr[D2CUR->obj].highlighted = 0;
          d2_FocusedInput = (D2INPUT *)d2_Objs_ptr[w->objs[i]].data;
          FOCUS_SET
          break;
        }
      }
    } else {
      if (gfx_FocusObjIdx == 0)
        gfx_FocusObjIdx = w->nobjs;
      for (i = gfx_FocusObjIdx - 1; i >= 0; i--) {
        if (d2_Objs_ptr[w->objs[i]].type == 0x41 &&
            d2_Objs_ptr[w->objs[i]].disabled == 0) {
          gfx_FocusObjIdx = i;
          d2_Objs_ptr[D2CUR->obj].highlighted = 0;
          d2_FocusedInput = (D2INPUT *)d2_Objs_ptr[w->objs[i]].data;
          FOCUS_SET
          break;
        }
      }
    }
    if (d2_TextCursorSprite != -1) {
      d2_RemoveObj(d2_TextCursorSprite);
      d2_TextCursorSprite = -1;
    }
    if ((D2CUR->flags & 1) != 0) {
      d2_XCursorText = d2_TextWidth(D2CUR->text, D2CUR->font) + D2CUR->x;
      d2_TxtCursorY_idx = D2CUR->y;
      if (d2_TextCursorSprite == -1)
#ifdef DCP_TARGET_tl /* tl:0x4672ed: the coordinates sign-extended */
        d2_TextCursorSprite = d2_CreatePicObj(
            (short)d2_XCursorText, (short)(d2_TxtCursorY_idx - 7), d2_ExtraSymbolsPic + 8);
#else
        d2_TextCursorSprite = d2_CreatePicObj(
            d2_XCursorText, d2_TxtCursorY_idx - 7, d2_ExtraSymbolsPic + 8);
#endif
      else
        d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - 7, d2_TextCursorSprite);
    }
    dii_Last = 0;
    break;
  default:
    if (D2CUR->flags & 2) {
      if (dii_Last < 2 || dii_Last > 0xb || kb_Down[0x36] != 0 ||
          kb_Down[0x2a] != 0)
        break;
      itoa(D2CUR->value, D2CUR->text, 10);
    }
    len = strlen(D2CUR->text);
    if (D2CUR->flags & 1)
      max = D2CUR->maxval;
    else
      max = D2CUR->ndigits;
    if (len < max &&
        (D2CUR->maxw == 0 || d2_XCursorText <= D2CUR->x + D2CUR->maxw)) {
      if (kb_Down[0x36] == 0 && kb_Down[0x2a] == 0)
        D2CUR->text[len] = kb_FindKey(0, 0, 0, dii_Last);
      else
        D2CUR->text[len] = kb_FindKey(1, 0, 0, dii_Last);
      D2CUR->text[len + 1] = 0;
    }
    dii_Last = 0;
    break;
  }
  if (d2_FocusedInput != 0) {
    if (D2CUR->flags & 2)
      D2CUR->value = atoi(D2CUR->text);
    d2_XCursorText = d2_TextWidth(D2CUR->text, D2CUR->font) + D2CUR->x;
    if (d2_TextCursorSprite != -1)
      d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - 7, d2_TextCursorSprite);
  }
}
/* 0x477a70, mouse drag on a number input */

#ifdef DCP_TARGET_tl
int d2_DragInput(void) {
#else
void d2_DragInput(void) {
#endif
  int step;
  char fl;

  if (d2_FocusedInput != 0 && (D2CUR->flags & 2) != 0) {
    if (dm_L.lextra != 0 && D2CUR->value < D2CUR->maxval)
      D2CUR->value = D2CUR->maxval;
    if (dm_L.ldown != 0 && D2CUR->value != -1) {
      if (d2_DragActive == 0) {
        step = d2_InputStep(D2CUR);
        d2_DragActive = 1;
        d2_SavedMaxYVal = di_MaxY;
        d2_YSavedMin = di_MinY;
        d2_DragStartValue = D2CUR->value;
        d2_DragStartX = dm_L.x;
        d2_DragStartY = dm_L.y;
        fl = (char)D2CUR->flags;
        if (fl & 0x80) {
          di_MaxY =
              ((d2_DragStartValue - D2CUR->minval) * 4) / step + d2_DragStartY;
          di_MinY =
              ((d2_DragStartValue - D2CUR->maxval) * 4) / step + d2_DragStartY;
        }
        D2CUR->frameY =
            ((d2_DragStartValue - D2CUR->minval) * 4) / step + d2_DragStartY;
      }
      d2_DragInputValue(D2CUR, d2_DragStartValue, d2_DragStartY, dm_L.y);
#ifdef DCP_TARGET_tl
      return 1;
#endif
    }
  }
#ifdef DCP_TARGET_tl
  return 0;
#endif
}
/* 0x477ba0, mouse and keys on the focused slider object */
#ifdef DCP_TARGET_tl
/* tl:0x466d40, the TL's: no held slider (d2_DragSlider), the value from the pointer whenever it is between the
   end caps (in float), the arrow keys step the same way for both orientations */
void d2_SliderInput(void) {
  D2OBJ *o;
  struct D2SHP *f0, *f6;
  void *h;
  int px, py, v, mn, mx, len, v2, d;
  unsigned int fl;

  if (d2_PointerObj == -1)
    return;
  o = &d2_Objs_ptr[d2_PointerObj];
  if (o->type != 0x45)
    return;
  if (o->u.s.flags & 0x40)
    return;
  if (o->buf == 0 || o->buf->loaded == 0) {
    px = dm_L.x;
    py = dm_L.y;
  } else {
    px = d2_PointerXVal;
    py = d2_PtrYVal;
  }
  if (dm_L.ldown != 0) {
    h = o->data;
    f0 = d2_GetFrame(h, 0);
    d2_GetFrame(h, 1);
    d2_GetFrame(h, 3);
    f6 = d2_GetFrame(h, 6);
    o = &d2_Objs_ptr[d2_PointerObj];
    fl = o->u.s.flags;
    mx = o->u.s.max;
    mn = o->u.s.min;
    len = o->u.s.len;
    v2 = o->u.s.value2;
    d = mx - mn;
    if ((fl & 0x48) == 0 && px > f6->w + o->x && px < o->w - f6->w + o->x) {
      if (fl & 2)
        v = (int)((px - f0->w - o->x) * ((float)d / len) + mn + 0.5f);
      else if (fl & 1)
        v = (int)((o->h - f0->h + o->y - py) * ((float)d / len) + mn + 0.5f);
      if (v < mn)
        v = mn;
      else if ((fl & 0x10) && v > v2)
        v = v2;
      else if (v > mx)
        v = mx;
      o->dirty = 1;
      d2_Objs_ptr[d2_PointerObj].u.s.value = v;
    }
  }
  if (dm_L.lclick == 0) {
    if (dm_L.lhold == 0)
      return;
    if (d2_Objs_ptr[d2_PointerObj].u.s.max < 100)
      return;
  }
  o = &d2_Objs_ptr[d2_PointerObj];
  v = o->u.s.value;
  mx = o->u.s.max;
  mn = o->u.s.min;
  if (o->hilo != 0)
    v--;
  else if (o->hihi != 0)
    v++;
  if (v < mn)
    v = mn;
  else if ((fl & 0x10) && v > v2)
    v = v2;
  else if (v > mx)
    v = mx;
  o->dirty = 1;
  d2_Objs_ptr[d2_PointerObj].u.s.value = v;
}
#else
void d2_SliderInput(void) {
  D2OBJ *o;
  struct D2SHP *f0, *f6;
  void *h;
  int px, py, v, mn, mx, len, v2, d, a, bottom;
  unsigned int fl;
  int drag;

  if (dm_L.ldown == 0 || d2_DragSlider == -1)
    d2_DragSlider = -1;
  else
    d2_PointerObj = d2_DragSlider;
  if (d2_PointerObj == -1)
    return;
  o = &d2_Objs_ptr[d2_PointerObj];
  if (o->type != 0x45)
    return;
  if (o->u.s.flags & 0x40)
    return;
  if (o->buf == 0 || o->buf->loaded == 0) {
    px = dm_L.x;
    py = dm_L.y;
  } else {
    px = d2_PointerXVal;
    py = d2_PtrYVal;
  }
  if (dm_L.ldown != 0) {
    h = o->data;
    f0 = d2_GetFrame(h, 0);
    d2_GetFrame(h, 1);
    d2_GetFrame(h, 3);
    f6 = d2_GetFrame(h, 6);
    o = &d2_Objs_ptr[d2_PointerObj];
    fl = o->u.s.flags;
    mx = o->u.s.max;
    mn = o->u.s.min;
    len = o->u.s.len;
    v2 = o->u.s.value2;
    d = mx - mn;
    d2_DragSlider = d2_PointerObj;
    drag = 0;
    if ((fl & 0x48) == 0) {
      if ((fl & 2) && px > f6->w + o->x && px < o->w - f6->w + o->x) {
        a = px - f0->w - o->x;
        v = (int)(a * ((double)d / len) + mn + 0.5);
        drag = 1;
      } else if (fl & 1) {
        v = o->y;
        if (py > f6->h + v) {
          v = o->h;
          bottom = o->y + v;
          if (py < bottom - f6->h) {
            a = bottom - f0->h - py;
            v = (int)(a * ((double)d / len) + mn + 0.5);
            drag = 1;
          }
        }
      }
      if (drag) {
        if (v < mn)
          v = mn;
        else if ((fl & 0x10) && v > v2)
          v = v2;
        else if (v > mx)
          v = mx;
        o->dirty = 1;
        d2_Objs_ptr[d2_PointerObj].u.s.value = v;
      }
    }
  }
  if (dm_L.lclick == 0) {
    if (dm_L.lhold == 0)
      return;
    if (d2_Objs_ptr[d2_PointerObj].u.s.max < 100)
      return;
  }
  mx = d2_Objs_ptr[d2_PointerObj].u.s.max;
  mn = d2_Objs_ptr[d2_PointerObj].u.s.min;
  o = &d2_Objs_ptr[d2_PointerObj];
  v = o->u.s.value;
  if (fl & 2) {
    if (o->hilo != 0)
      v--;
    else if (o->hihi != 0)
      v++;
  } else {
    if (o->hilo != 0)
      v++;
    else if (o->hihi != 0)
      v--;
  }
  if (v < mn)
    v = mn;
  else if ((fl & 0x10) && v > v2)
    v = v2;
  else if (v > mx)
    v = mx;
  o->dirty = 1;
  d2_Objs_ptr[d2_PointerObj].u.s.value = v;
}
#endif
/* 0x477ed0, per frame handling of the input fields and sliders */

int d2_UpdateInput(void) {
  D2OBJ *o;
  D2INPUT *p;
  D2WIN *w;
  int y, i;

  if (d2_DragActive != 0 && dm_L.lextra == 0 &&
      (dm_L.ldown == 0 || d2_FocusedInput == 0 || (D2CUR->flags & 2) == 0)) {
    d2_DragActive = 0;
    di_MaxY = d2_SavedMaxYVal;
    di_MinY = d2_YSavedMin;
    d2_EndInputEdit();
  }
  y = dm_L.y;
  if (dm_L.ldown == 0)
    d2_ClickUsed = 0;
  if (d2_FocusedInput == 0 && d2_TextCursorSprite != -1) {
    d2_RemoveObj(d2_TextCursorSprite);
    d2_TextCursorSprite = -1;
  }
  if (d2_PointerObj == -1 || (o = &d2_Objs_ptr[d2_PointerObj])->type != 0x41 ||
      d2_PointerObj != (p = (D2INPUT *)o->data)->obj) {
  focus:
    if (dm_L.ldown == 0)
      goto click;
    if (d2_FocusedInput != 0) {
      d2_ClickUsed = 1;
      goto click;
    }
  } else {
    if (dm_L.ldown != 0) {
      if (D2CUR != p && d2_ClickUsed == 0) {
        if (D2CUR != 0)
          d2_Objs_ptr[D2CUR->obj].highlighted = 0;
        d2_FocusedInput = p;
        d2_Objs_ptr[p->obj].highlighted = 1;
        d2_InputDragOffsetY = di_MaxY - y;
        d2_DragValueInput = p->value;
        d2_ReleasedDragInput = 0;
        w = d2_Objs_ptr[D2CUR->obj].win;
        i = 0;
        if (w != 0) {
          while (1) {
            if (i >= w->nobjs)
              break;
            if (w->objs[i] == p->obj)
              gfx_FocusObjIdx = i;
            i++;
          }
        }
        if ((D2CUR->flags & 0x40) != 0 && D2CUR->maxval == 0 &&
            D2CUR->minval == 0) {
          if (d2_CountPointerItems() == 0 && D2CUR->value == 0) {
            D2CUR->value = -1;
          }
        }
        if (D2CUR->flags & 1) {
          d2_XCursorText = d2_TextWidth(D2CUR->text, D2CUR->font) + D2CUR->x;
          d2_TxtCursorY_idx = D2CUR->y;
#ifdef DCP_TARGET_tl /* tl:0x4677a8: the cursor is always _EXTRA_SYMBOLS' frame 8, 7 pixels up */
          if (d2_TextCursorSprite == -1) {
            d2_TextCursorSprite = d2_CreatePicObj(
                (short)d2_XCursorText, (short)(d2_TxtCursorY_idx - 7), d2_ExtraSymbolsPic + 8);
          } else {
            d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - 7, d2_TextCursorSprite);
          }
#else
          if (d2_TextCursorSprite == -1) {
            d2_TextCursorSprite = d2_CreatePicObj(
                d2_XCursorText, d2_TxtCursorY_idx - d2_TextCursorOffset,
                d2_TextCursorPic);
          } else {
            d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - d2_TextCursorOffset,
                       d2_TextCursorSprite);
          }
#endif
        } else {
          if (d2_TextCursorSprite != -1) {
            d2_RemoveObj(d2_TextCursorSprite);
            d2_TextCursorSprite = -1;
          }
        }
      }
      goto focus;
    }
  click:
    if (d2_FocusedInput != 0 && d2_PointerObj == D2CUR->obj &&
        (D2CUR->flags & 2) != 0 && dm_L.lclick != 0) {
      if (D2CUR->maxval > D2CUR->value && D2CUR->value != -1 &&
          D2CUR->icon != -1) {
        D2CUR->value += d2_InputStep(D2CUR);
      }
      if (D2CUR->maxval == 0 && D2CUR->minval == 0) {
        if (d2_CountPointerItems() == 0 && D2CUR->value == 0 &&
            (D2CUR->flags & 0x40) != 0) {
          D2CUR->value = -1;
        }
      }
    }
  }
  if (dm_L.rup != 0) {
    if (d2_FocusedInput == 0)
      goto last;
    if ((D2CUR->flags & 1) != 0) {
      di_ClearEvents(0x10);
    }
    d2_Objs_ptr[D2CUR->obj].highlighted = 0;
    d2_FocusedInput = 0;
    d2_ClickUsed = 0;
    if (d2_TextCursorSprite == -1)
      goto last;
    d2_RemoveObj(d2_TextCursorSprite);
    d2_TextCursorSprite = -1;
  }
  if (d2_FocusedInput != 0) {
    if (dm_L.ldown == 0) {
      d2_ReleasedDragInput = 1;
      dm_L.lclick = 0;
    }
    d2_InputKey();
#ifdef DCP_TARGET_tl
    if (d2_DragInput())
      return 1;
#else
    d2_DragInput();
#endif
    if (d2_FocusedInput != 0 && (D2CUR->flags & 0x10) != 0 &&
        d2_PointerObj == D2CUR->obj && dm_L.lclick != 0) {
      D2CUR->currentTextId = D2CUR->currentTextId + 1;
      if (D2CUR->currentTextId > D2CUR->textCount - 1 + D2CUR->firstTextId)
        D2CUR->currentTextId = D2CUR->firstTextId;
      d2_InputSetString(D2CUR->id, D2CUR->currentTextId);
    }
  }
last:
  d2_SliderInput();
  if (d2_PointerObj != -1 && (d2_Objs_ptr[d2_PointerObj].style & 0x40) != 0)
    d2_CopyCaption(d2_Objs_ptr[d2_PointerObj].caption);
  return 0;
}
/* 0x478320, gives the input object obj the focus */

void d2_FocusInput(int obj) {
  D2INPUT *in;
  D2WIN *w;
  int i;

  in = (D2INPUT *)d2_Objs_ptr[obj].data;
  if (d2_FocusedInput != in) {
    if (d2_FocusedInput != 0)
      d2_Objs_ptr[D2CUR->obj].highlighted = 0;
    d2_FocusedInput = in;
    d2_Objs_ptr[in->obj].highlighted = 1;
    w = d2_Objs_ptr[D2CUR->obj].win;
    i = 0;
    if (w != 0) {
      while (1) {
        if (i >= w->nobjs)
          break;
        if (w->objs[i] == in->obj)
          gfx_FocusObjIdx = i;
        i++;
      }
    }
    if ((D2CUR->flags & 0x40) != 0 && D2CUR->maxval == 0 &&
        D2CUR->minval == 0) {
      if (d2_CountPointerItems() == 0 && D2CUR->value == 0)
        D2CUR->value = -1;
    }
    if ((D2CUR->flags & 2) != 0 && D2CUR->maxval != 0)
      D2CUR->value = 1;
    if ((D2CUR->flags & 1) != 0) {
      d2_XCursorText = d2_TextWidth(D2CUR->text, D2CUR->font) + D2CUR->x;
      d2_TxtCursorY_idx = D2CUR->y;
#ifdef DCP_TARGET_tl /* the TL's cursor, as in d2_UpdateInput */
      if (d2_TextCursorSprite == -1)
        d2_TextCursorSprite = d2_CreatePicObj(
            (short)d2_XCursorText, (short)(d2_TxtCursorY_idx - 7), d2_ExtraSymbolsPic + 8);
      else
        d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - 7, d2_TextCursorSprite);
#else
      if (d2_TextCursorSprite == -1)
        d2_TextCursorSprite = d2_CreatePicObj(
            d2_XCursorText, d2_TxtCursorY_idx - d2_TextCursorOffset,
            d2_TextCursorPic);
      else
        d2_MoveObj(d2_XCursorText, d2_TxtCursorY_idx - d2_TextCursorOffset,
                   d2_TextCursorSprite);
#endif
    } else if (d2_TextCursorSprite != -1) {
      d2_RemoveObj(d2_TextCursorSprite);
      d2_TextCursorSprite = -1;
    }
  }
}

/* 0x4784c0, mouse handling: object and window under the pointer, clicks (sound, radio groups, toggles), the hit
   rectangles, dragging the scroll bar of a window */
void d2_MouseUpdate(void) {
  D2OBJ *o;
  D2VIEW *c;
  D2HIT *h;
  D2WIN *w;
  int i, j, m, found, win, line;
#ifdef DCP_TARGET_tl
  int mx, my;

  if (di_Absolute) { /* tl:0x467b81: an absolute pointer takes the previous mouse state's position */
    d2_iMouseX = dm_P_rec.x;
    gfx_MouseY_val = dm_P_rec.y;
  }
#else
  short mx, my;
#endif

  d2_HoverObj = d2_HitTest(d2_iMouseX, gfx_MouseY_val);
  d2_UpdateInput();
  if (d2_PointerWin != -1) {
    d2_HitWindow = d2_PointerWin;
    d2_PointerSlotObj = -1;
    w = &d2_WinsTbl[d2_PointerWin];
    for (i = 0; i < w->nobjs; i++) {
      if (w->objs[i] == d2_PointerObj) {
        d2_PointerSlotObj = i;
        break;
      }
    }
  } else {
    d2_HitWindow = -1;
  }
  d2_UpdateHoverScroll();
  if (dm_L.lclick != 0) {
    if (d2_HoverObj != -1 &&
        ((o = &d2_Objs_ptr[d2_PointerObj])->checkable != 0 ||
         o->interactive != 0) &&
        o->type != 0x45) {
      d2_ClickId = d2_HoverObj;
      di_GuiClick = 1;
      c = o->buf;
      if (c != 0) {
        if (c->shown != 0 && c->loaded == 0)
          gfx_ClickedForm = c->id;
      } else {
        gfx_ClickedForm = -1;
      }
      if (o->checkable != 0) {
        o->checked ^= 1;
        d2_Objs_ptr[d2_PointerObj].highlighted = d2_Objs_ptr[d2_PointerObj].checked;
        sb_PlaySample(d2_ClickBank, "MausclickLinks_s_01", 1, 0x3f, 0x7f, 0, 0);
      } else if (d2_HoverObj == 1) {
        sb_PlaySample(d2_ClickBank, "MausclickRechts_s_01", 1, 0x3f, 0x7f, 0,
                      0);
      } else {
        sb_PlaySample(d2_ClickBank, "MausclickLinks_s_01", 1, 0x3f, 0x7f, 0, 0);
      }
      found = 0;
      for (i = 0; i < 8; i++) {
        if (found)
          break;
        for (j = 0; j < d2_arRadios[i].n; j++) {
          if (d2_arRadios[i].objs[j] == d2_PointerObj) {
            for (m = 0; m < d2_arRadios[i].n; m++) {
              if (d2_arRadios[i].objs[m] != d2_PointerObj) {
                d2_SetObjValue(d2_arRadios[i].objs[m], 0);
              } else {
                d2_SetObjValue(d2_arRadios[i].objs[m], 1);
                d2_arRadios[i].sel = m;
              }
            }
            found = 1;
          }
        }
      }
      if (d2_ClickId != d2_LastClickedId)
        d2_LastClickedId = d2_ClickId;
      d2_ClickSlot = d2_PointerSlotObj;
    }
    if (d2_PointerObj != -1)
      d2_ClickObj = &d2_Objs_ptr[d2_PointerObj];
  } else {
    d2_ClickId = -1;
    d2_ClickObj = 0;
    d2_ClickSlot = -1;
  }
#ifdef DCP_TARGET_tl
  mx = d2_iMouseX;
  my = gfx_MouseY_val;
#else
  my = gfx_MouseY_val;
  mx = d2_iMouseX;
#endif
  d2_HitClicked = -1;
  d2_HitUnderPointer = -1;
  for (i = 0; i < 0x20; i++) {
    h = &d2_RectsPressed[i];
    if (!(mx < h->x || mx > h->x + h->w || my < h->y || my > h->y + h->h ||
          h->used == 0)) {
      d2_HitUnderPointer = i;
      if (dm_L.lclick != 0)
        d2_HitClicked = i;
      break;
    }
  }
  win = d2_HitWindow;
  if (win != -1) {
    w = &d2_WinsTbl[win];
    if (dm_L.ldown != 0 && (w->flags & 0x20) != 0 && mx > w->w + w->x - 0xc &&
        my > w->y + 10 && my < w->h + w->y - 10) {
      w->scrollY = ((my - w->y - 0xc) * w->contentHeight) / (w->h - 0x18) + 4;
      line = w->scrollY / d2_FontHeight_val;
      w->firstline = line;
      w->textPos = w->linePos[line];
      if (w->scrollY != w->appliedScrollY)
        d2_ScrolledNotify(win);
    }
  }
}
/* 0x478870, copies a string to d2_TitleCopyArr */

void d2_CopyCaption(char *s) {
  char c;
  int off = (int)d2_TitleCopyArr - (int)s;

  do {
    c = *s;
    s[off] = c;
    s++;
  } while (c != 0);
}
/* 0x478890, adds a hit rectangle, returns its number or 0 if the table is full */

int d2_AddHitRect(int x, int y, int w, int h, int user) {
  D2HIT *p;
  int i = d2_HitNum_cnt + 1;

  d2_HitNum_cnt = i;
  d2_HitUnderPointer = i;
  if (i > 0x40)
    return 0;
  p = &d2_RectsPressed[i];
  p->x = x;
  p->y = y;
  p->w = w;
  p->h = h;
  p->user = user;
  p->used = 1;
  return i;
}
/* 0x4788f0, removes hit rectangle i */

void d2_RemoveHitRect(int i) {
  if (d2_HitNum_cnt >= 1 && i >= 0) {
    memset(&d2_RectsPressed[i], 0, sizeof(D2HIT));
    d2_HitNum_cnt--;
  }
}

/* dcp unit split: the declarations that moved to surface (copies: drop what gfx does not use) */
#line 1 "D:\\develop\\Units\\d2.v1\\GFX.C"

#ifdef DCP_TARGET_tl
int d2_TailXMouse; /* tl:0xfb66b8 */
int d2_YLastMouse; /* tl:0xfb66bc */
#else
short d2_TailXMouse;     /* 0xf8a650 */
short d2_YLastMouse;     /* 0xf8a652 */
#endif
int gfx_TickHover;        /* 0xf8a654 */
int gfx_FocusObjIdx;    /* 0xf8a658 */
int d2_ClickSlot;      /* 0xf8a65c */
int d2_InputDragOffsetY; /* 0xf8a660 */
int d2_SavedMaxYVal;        /* 0xf8a664 */
int d2_YSavedMin;        /* 0xf8a66c */
D2OBJ *d2_ClickObj;    /* 0xf8a670 */
D2HIT d2_RectsPressed
    [0x40]; /* 0xf8a680 (d2_AddHitRect allows i = 0x40, one past: the original's latent overrun) */
int d2_PointerSlotObj;        /* 0xf8aa80 */
int d2_HitNum_cnt;              /* 0xf8aa84 */
D2SLOT d2_ItemListSurf256Data;    /* 0xf8aa90 */
int d2_LastClickedId;         /* 0xf8aa9c */
D2SLOT d2_ItemListSurf128[3]; /* 0xf8aaa0 */
int gfx_ClickedForm;           /* 0xf8aac4 */
int d2_RightHeldObjectVal;          /* 0xf8aac8 */
int d2_HoverObj;              /* 0xf8aacc */
int d2_XCursorText;           /* 0xf8aad4 */
int d2_TxtCursorY_idx;           /* 0xf8aad8 */
void *d2_SurfListItem64;      /* 0xf8aadc */
int d2_DragValueInput;        /* 0xf8ab60 */
int d2_HoverPrevObj;          /* 0xf8ab64 */
int d2_ReleasedDragInput;     /* 0xf8ab68 */
int d2_ClickId;             /* 0xf8a668 */
#ifdef DCP_TARGET_tl /* dwords in the TL (include/d2.h) */
int d2_iMouseX;              /* 0xf8a674, mouse x */
int gfx_MouseY_val;              /* 0xf8a676, mouse y */
#else
short d2_iMouseX;              /* 0xf8a674, mouse x */
short gfx_MouseY_val;              /* 0xf8a676, mouse y */
#endif
int d2_HitWindow;             /* 0xf8aad0 */
char d2_TitleCopyArr
    [0x80]; /* 0xf8aae0, the d2 caption / status text buffer (gfx.h's d2_TitleCopyArr, 0x80 bytes up to d2_DragValueInput at 0xf8ab60) */
int d2_PointerSprite = -1;    /* 0x5febc8, sprite of the pointer, -1: none */
#ifndef DCP_TARGET_tl /* not in the TL (tl:0x628080..0x6280a4 holds the others) */
int d2_TextCursorOffset = -7; /* 0x5febcc, -7 or 0 */
#endif
int d2_HitClicked = -1;       /* 0x5febd0 */
int d2_HitUnderPointer = -1;  /* 0x5febd4 */
int d2_UnreadData =
    -1; /* 0x5febd8, no surviving instruction or image dword reads it (holes.py --section data): data of
functions /OPT:REF removed; the original's value */
#ifdef DCP_TARGET_tl
int d2_HintAllowed = 1; /* tl:0x628090: 1 while the hint may show (sv_RunFrame tl:0x51f2aa, the only writer; no
                           reader survives) */
#endif
int d2_HoverX = -1;        /* 0x5febdc */
int d2_HoverY = -1;        /* 0x5febe0 */
int d2_LimitsChanged = -1; /* 0x5febe4 */
int d2_TextCursorSprite =
    -1;                 /* 0x5febe8, sprite of the text cursor, -1: none */
#ifndef DCP_TARGET_tl /* the TL holds no slider (d2_SliderInput tl:0x466d40) */
int d2_DragSlider = -1; /* 0x5febec */
#endif

/* unlinked: an empty function; LINK folds it (/OPT:ICF) into d3io_NoopCallback, 0x44ee40, where the original's call
   of it in d2_MouseUpdate (a dragged scroll bar moved the window's text: the window index pushed) points */
void d2_ScrolledNotify(int win) {}
