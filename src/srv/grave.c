/* grave.c (server.dll) -- the server's trimmed view of src/grave.c: only the functions and data server.dll
   holds of the file, in src/grave.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/grave.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "grave.h"
#include "am.h" /* the decision callbacks ai_Decide* of gv_Decisions (AIDEC.fn) */
#include "d3_types.h" /* D3COLOR, for d3_tools.h */
#include "d3_tools.h"
#include "data_views.h"


/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "amt_types.h"
#include "ls.h"
#include "ahm.h"
#include "ai.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "d3_snd.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "mission.h"
#include "lc.h"
#include "vfs.h"
#include "d3_interface.h"
#include "d3_pose.h"
#include "d3_engine.h"
#include "menu.h"
#include "net.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

extern const float gv_SaleShares[];
extern const float gv_GraveWear[];


/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef3c0): the number of small (0x44-byte) graves of the graveyard building o by its type's level (AIBTYPE +0x247) and the
   sizes in use (GVYARD.open): level 1: 8, 16 with open[1]; level 2: 12 / 24 with open[1], + 8 with open[2]; else 16 / 32 with
   open[1], + 16 with open[2], + 8 with open[3] */

int gv_GraveCount(AIBLD *bld) {
  AIBTYPE *bt;
  GVYARD *g;
  int n;

  bt = &ai_BTypesPtr[bld->type];
  g = bld->yard;
  if (bt->level == 1) {
    n = 8;
    if (g->open[1] == 1)
      return 0x10;
  } else if (bt->level == 2) {
    n = 0xc;
    if (g->open[1] == 1)
      n = 0x18;
    if (g->open[2] == 1)
      n = n + 8;
  } else {
    n = 0x10;
    if (g->open[1] == 1)
      n = 0x20;
    if (g->open[2] == 1)
      n = n + 0x10;
    if (g->open[3] == 1)
      n = n + 8;
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef440): how many of the graves of gv_GraveCount are in use (GVYARD.graves, GVGRAVE.id not -1) */

int gv_GravesInUse(AIBLD *bld) {
  GVGRAVE *g;
  int n, cnt;

  n = gv_GraveCount(bld);
  cnt = 0;
  if (n == 0)
    return 0;
  if (n > 0) {
    g = bld->yard->graves;
    do {
      if (g->id != -1)
        cnt++;
      g++;
      n--;
    } while (n != 0);
  }
  return cnt;
}

/* server:0x1000f2d0, the number of grave entries (GVYARD.entries, 0x14 bytes each) the graveyard building o has in use, as gv_GraveCount
   by its type's level and GVYARD.open: level 1: 8, 12 with open[1]; level 2: 12 / 18 with open[1], + 2 with open[2]; else
   16 / 24 with open[1], + 4 with open[2], + 2 with open[3] (each open size adds its entries, gv_AllocGraveyard) */

int gv_EntryCount(AIBLD *bld) {
  AIBTYPE *bt;
  GVYARD *g;
  int n;

  bt = &ai_BTypesPtr[bld->type];
  g = bld->yard;
  if (bt->level == 1) {
    n = 8;
    if (g->open[1] == 1)
      return 0xc;
  } else if (bt->level == 2) {
    n = 0xc;
    if (g->open[1] == 1)
      n = 0x12;
    if (g->open[2] == 1)
      n = n + 2;
  } else {
    n = 0x10;
    if (g->open[1] == 1)
      n = 0x18;
    if (g->open[2] == 1)
      n = n + 4;
    if (g->open[3] == 1)
      n = n + 2;
  }
  return n;
}
/* server:0x1000f350, 1 unless the part i (0 .. 3) of the record r is missing (the pointer at +8 + 4 * i is 0 or the flag byte at +0x18 + i is 0) */

int gv_SizeOpen(GVYARD *g, int i) {

  if (i == 0) {
    if (g->lists[0] == 0 || g->open[0] == 0)
      return 0;
  } else if (i == 1) {
    if (g->lists[1] == 0 || g->open[1] == 0)
      return 0;
  } else if (i == 2) {
    if (g->lists[2] == 0 || g->open[2] == 0)
      return 0;
  } else if (i == 3 && (g->lists[3] == 0 || g->open[3] == 0))
    return 0;
  return 1;
}
/* server:0x1000f3d0, the entry n (0x14 bytes) of the list i (0 .. 3, the grave size) of the graveyard record r, when that size is open
   (gv_SizeOpen) and n is below the size's entry count for the record's kind (list 0: 8 / 12 / 16, list 1: 4 / 6 / 8,
   list 2: - / 2 / 4, list 3: - / - / 2 for kind 1 / 2 / 3); 0 when r->kind is not 1 .. 3 or n is out of range */

GVENTRY *gv_ListEntry(GVYARD *r, int i, unsigned char n) {
  GVYARD *g =
      r; /* the original reads the yard through a local copy (r read directly: 20 bytes shorter, draft) */
  int kind;

  kind = g->kind;
  if (kind < 1 || kind > 3)
    return 0;
  if (i == 0) {
    if (gv_SizeOpen(r, i) == 0)
      return 0;
    if (kind == 1 && n >= 8)
      return 0;
    if (kind == 2 && n >= 0xc)
      return 0;
    if (kind == 3 && n >= 0x10)
      return 0;
    return &g->lists[0][n];
  }
  if (i == 1) {
    if (gv_SizeOpen(r, i) == 0)
      return 0;
    if (kind == 1 && n >= 4)
      return 0;
    if (kind == 2 && n >= 6)
      return 0;
    if (kind == 3 && n >= 8)
      return 0;
    return &g->lists[1][n];
  }
  if (i == 2) {
    if (gv_SizeOpen(r, i) == 0)
      return 0;
    if (kind == 1)
      return 0;
    if (kind == 2 && n >= 2)
      return 0;
    if (kind == 3 && n >= 4)
      return 0;
    return &g->lists[2][n];
  }
  if (i == 3) {
    if (gv_SizeOpen(r, i) == 0)
      return 0;
    if (kind == 1)
      return 0;
    if (kind == 2)
      return 0;
    if (kind == 3 && n >= 2)
      return 0;
    return &g->lists[3][n];
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef6b0): the index of the entry e (GVENTRY, its size the list 0 .. 3) within its list of the graveyard record r (GVYARD.lists); -1 for another list */

int gv_EntryIndex(GVYARD *g, GVENTRY *e) {
  if (e->size == 0)
    return e - g->lists[0];
  if (e->size == 1)
    return e - g->lists[1];
  if (e->size == 2)
    return e - g->lists[2];
  if (e->size == 3)
    return e - g->lists[3];
  return -1;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef710): 1 when the entry b is held by the character a (GVENTRY.w08 == AICHAR.w050) and the holder is not 0x7fff */

int gv_EntryHeldBy(AICHAR *a, GVENTRY *e) {
  AICHAR *ch = a;
  unsigned short v;

  v = ch->w050;
  if (e->w08 == v && v != 0x7fff)
    return 1;
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef740): 1 when the +4 words of a and b are equal */

int gv_EntrySameId(int *a, int *b) { return b[1] == a[1]; }


/* server:0x1000f510, 1 when the +4 word of b is -1 */

int gv_EntryIsFree(int *a, int *b) { return b[1] == -1; }

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef770): 1 when the +4 word of b is not -1 */

int gv_EntryIsUsed(int *a, int *b) { return b[1] != -1; }

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef780): 1 when the id a[0] is in the table (+0x10, 0x44 bytes per entry, gv_EntryCounts[b[0]] of them) of the entry b */

int gv_EntryHasId(int *a, int *b) {
  int i, n;
  int *p;

  i = 0;
  n = gv_EntryCounts[b[0]];
  if (n > 0) {
    p = (int *)b[4];
    do {
      if (*p == a[0])
        return 1;
      i++;
      p += 0x11;
    } while (i < n);
  }
  return 0;
}


/* server:0x1000f520, the first entry (GVENTRY) of the list l (the grave size 0 .. 3; 0xff: all entries, GVYARD.entries) of the
   graveyard building o after the entry `after` (0: from the start) for which cb (a, entry) is true (no cb: any); the list
   ends after gv_ListEntries<l>[level] entries (0xff: gv_EntryCount); 0 when none or the size is not open (gv_SizeOpen).
   after walks as the cursor (the original keeps the two in one register) */

GVENTRY *gv_FindEntry(void *a, AIBLD *bld, GVENTRY *after, int (*cb)(), int l) {
  AIBTYPE *bt;
  GVYARD *g;
  GVENTRY *end;

  bt = &ai_BTypesPtr[bld->type];
  g = bld->yard;
  if (l != 0xff && gv_SizeOpen(g, l) == 0)
    return 0;
  if (l == 0)
    end = g->lists[0] + gv_ListEntries0[bt->cap247];
  else if (l == 1)
    end = g->lists[1] + gv_ListEntries1[bt->cap247];
  else if (l == 2)
    end = g->lists[2] + gv_ListEntries2[bt->cap247];
  else if (l == 3)
    end = g->lists[3] + gv_ListEntries3[bt->cap247];
  else if (l == 0xff)
    end = g->entries + gv_EntryCount(bld);
  else
    return 0;
  if (after == 0) {
    if (l == 0)
      after = g->lists[0];
    else if (l == 1)
      after = g->lists[1];
    else if (l == 2)
      after = g->lists[2];
    else if (l == 3)
      after = g->lists[3];
    else
      after = g->entries;
  } else
    after++;
  for (; after < end; after++) {
    if (cb == 0 || cb(a, after) != 0)
      return after;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef900): the first entry of the list 0xff of the object o whose +4 word is the callback's (0x4ef780) match for the entry e; 0 when e is 0 or e[0] is -1 */

GVENTRY *gv_LoadGraveyard(AIBLD *o, int *e) {
  if (e != 0 && e[0] != -1)
    return gv_FindEntry(e, o, 0, gv_EntryHasId, 0xff);
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4ef930): a random used grave (GVYARD.graves, first word not -1) of the graveyard building o, searched cyclically from a
   random start among its gv_GraveCount small graves; 0 when none or o is no graveyard (kind 0x1d) of level 1 .. 3 */

GVGRAVE *gv_RandomGrave(AIBLD *bld) {
  AIBTYPE *bt;
  GVYARD *g;
  int n, k, i;

  bt = &ai_BTypesPtr[bld->type];
  g = bld->yard;
  if (bt->kind == gt_FRIEDHOF && bt->cap247 >= 1 && bt->cap247 <= 3) {
    n = gv_GraveCount(bld);
    i = util_Random(n);
    k = n;
    if (n != 0) {
      do {
        if (g->graves[i].id != -1)
          return &g->graves[i];
        k--;
        i = (i + 1) % n;
      } while (k != 0);
    }
  }
  return 0;
}


/* server:0x1000f660, buries up to n new dead persons in the free entries of the smallest graves (list 0, gv_EntryIsFree) of the
   graveyard building o (kind 0x1d, level 1 .. 3): each grave gets a new object id, random traits, values and year, a random
   family and first name by sex and an icon from its gm_NameRecord; returns how many were buried (0 for no graveyard) */

int gv_BuryNewDead(AIBLD *bld, int n) {
  AIBTYPE *bt;
  GVENTRY *e;
  GMHEAD *rec;
  int i, k, r;

  bt = &ai_BTypesPtr[bld->type];
  if (bt->kind == gt_FRIEDHOF && bt->cap247 >= 1 && bt->cap247 <= 3) {
    for (i = 0; i < n; i++) {
      e = gv_FindEntry(0, bld, 0, gv_EntryIsFree, 0);
      if (e == 0)
        return i;
      e->grave->id = ai_NextObjectId;
      ai_NextObjectId++;
      e->id = e->grave->id;
      e->w08 = 0x7fff;
      e->until = (unsigned short)(ai_Time_rec.year + 5);
      e->b0c = 0xff;
      for (k = 0; k < 5; k++)
        e->grave->traits[k] =
            (unsigned char)(int)((float)util_Random(8) * 21.0f + 42.0f);
      e->grave->v2c = util_Random(9) + 1;
      e->grave->v30 = util_Random(2) + 1;
      e->grave->nameId = util_Random(0x5e) + 1;
      e->grave->year = ai_Time_rec.year - util_Random(4) - 1;
      e->grave->sex = util_Random(2);
      /* the server has no name texts and no icons: three numbers of 0 .. 0xf are drawn where the game draws the
         family name, the icon and the first name, and none is kept */
      util_Random(0x10);
      util_Random(0x10);
      util_Random(0x10);
    }
    return i;
  }
  return 0;
}
/* server:0x1000f7e0, allocates the graveyard record (GVYARD, "gv_AllocGraveyardField") of the graveyard building o (kind 0x1d, level
   1 .. 3) with its entries (gv_EntryTotals, "gv_Alloc:_all_graves") and graves (gv_GraveTotals, all free,
   "gv_Alloc:_all_zombies"); only the smallest size is open. The entries are laid out size by size, each pointing at its
   grave (0x44 << size bytes): level 1: 8 / 4, level 2: 12 / 6 / 2, level 3: 16 / 8 / 4 / 2 graves of the sizes 0 .. 3.
   Stores it as AIBLD.yard and returns it; 0 when out of memory or o is no graveyard */

GVYARD *gv_AllocGraveyard(AIBLD *bld) {
  AIBTYPE *bt;
  GVYARD *g;
  GVENTRY *e;
  GVGRAVE *gr;
  int i, ok;

  bt = &ai_BTypesPtr[bld->type];
  if (bt->kind == gt_FRIEDHOF && bt->cap247 >= 1 && bt->cap247 <= 3) {
    g = (GVYARD *)mem_Alloc(sizeof(GVYARD), "gv_AllocGraveyardField");
    if (g == 0)
      return 0;
    memset(g, 0, sizeof(GVYARD));
    g->id = bld->id;
    g->kind = bt->cap247;
    ok = 0;
    g->entries = (GVENTRY *)mem_Alloc(
        gv_EntryTotals[bt->cap247] * sizeof(GVENTRY), "gv_Alloc:_all_graves");
    if (g->entries != 0) {
      memset(g->entries, 0, gv_EntryTotals[bt->cap247] * sizeof(GVENTRY));
      g->graves =
          (GVGRAVE *)mem_Alloc(gv_GraveTotals[bt->cap247] * sizeof(GVGRAVE),
                               "gv_Alloc:_all_zombies");
      if (g->graves != 0)
        ok = 1;
    }
    if (ok == 0) {
      if (g->entries != 0) {
        mem_Free(g->entries);
        g->entries = 0;
      }
      if (g->graves != 0) {
        mem_Free(g->graves);
        g->graves = 0;
      }
      mem_Free(g);
      return 0;
    }
    memset(g->graves, 0, gv_GraveTotals[bt->cap247] * sizeof(GVGRAVE));
    for (i = 0; i < gv_GraveTotals[bt->cap247]; i++)
      g->graves[i].id = -1;
    e = g->entries;
    gr = g->graves;
    g->lists[0] = e;
    g->open[0] = 1;
    g->open[1] = 0;
    g->open[2] = 0;
    g->open[3] = 0;
    if (g->kind == 1) {
      g->lists[1] = e + 8;
      g->lists[2] = 0;
      g->lists[3] = 0;
      for (i = 0; i < 8; i++, gr += 1, e++) {
        e->size = 0;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 4; i++, gr += 2, e++) {
        e->size = 1;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      bld->yard = g;
      return g;
    } else if (g->kind == 2) {
      g->lists[1] = e + 12;
      g->lists[2] = e + 18;
      g->lists[3] = 0;
      for (i = 0; i < 12; i++, gr += 1, e++) {
        e->size = 0;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 6; i++, gr += 2, e++) {
        e->size = 1;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 2; i++, gr += 4, e++) {
        e->size = 2;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      bld->yard = g;
      return g;
    } else {
      g->lists[1] = e + 16;
      g->lists[2] = e + 24;
      g->lists[3] = e + 28;
      for (i = 0; i < 16; i++, gr += 1, e++) {
        e->size = 0;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 8; i++, gr += 2, e++) {
        e->size = 1;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 4; i++, gr += 4, e++) {
        e->size = 2;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      for (i = 0; i < 2; i++, gr += 8, e++) {
        e->size = 3;
        e->grave = gr;
        e->id = -1;
        e->w08 = 0xffff;
      }
      bld->yard = g;
      return g;
    }
  }
  return 0;
}
/* server:0x1000fb20, moves the graveyard building o to the record of its new level (the type's level one above GVYARD.kind, which
   is below 3): allocates the larger record (gv_AllocGraveyard), copies the graves of the old sizes and the entries' state
   (all but their grave pointers) over, takes the open flags and frees the old record (gv_FreeGraveyard); returns the new
   record, or 0 (the old one stays) when o does not qualify or there is no memory */

GVYARD *gv_GrowGraveyard(AIBLD *bld) {
  AIBTYPE *bt;
  GVYARD *old, *nw;
  int n[4], i; /* the entry count of each size (as lists[4]; [3] unused) */

  old = bld->yard;
  bt = &ai_BTypesPtr[bld->type];
  if (bt->kind == gt_FRIEDHOF && old != 0 && old->kind < 3 &&
      bt->cap247 - old->kind == 1) {
    bld->yard = 0;
    nw = gv_AllocGraveyard(bld);
    if (nw == 0) {
      bld->yard = old;
      return 0;
    }
    if (bt->cap247 == 2) { /* from level 1: 8 graves of size 0, 4 of size 1 */
      n[0] = 8;
      n[1] = 4;
      n[2] = 0;
      memcpy(nw->lists[0]->grave, old->lists[0]->grave, n[0] * sizeof(GVGRAVE));
      memcpy(nw->lists[1]->grave, old->lists[1]->grave,
             n[1] * 2 * sizeof(GVGRAVE));
    } else { /* from level 2: 12 / 6 / 2 graves of the sizes 0 .. 2 */
      n[0] = 12;
      n[1] = 6;
      n[2] = 2;
      memcpy(nw->lists[0]->grave, old->lists[0]->grave, n[0] * sizeof(GVGRAVE));
      memcpy(nw->lists[1]->grave, old->lists[1]->grave,
             n[1] * 2 * sizeof(GVGRAVE));
      memcpy(nw->lists[2]->grave, old->lists[2]->grave,
             n[2] * 4 * sizeof(GVGRAVE));
    }
    if (old->lists[0] != 0) {
      for (i = 0; i < n[0]; i++) {
        nw->lists[0][i].size = old->lists[0][i].size;
        nw->lists[0][i].id = old->lists[0][i].id;
        nw->lists[0][i].w08 = old->lists[0][i].w08;
        nw->lists[0][i].until = old->lists[0][i].until;
        nw->lists[0][i].b0c = old->lists[0][i].b0c;
      }
    }
    if (old->lists[1] != 0) {
      for (i = 0; i < n[1]; i++) {
        nw->lists[1][i].size = old->lists[1][i].size;
        nw->lists[1][i].id = old->lists[1][i].id;
        nw->lists[1][i].w08 = old->lists[1][i].w08;
        nw->lists[1][i].until = old->lists[1][i].until;
        nw->lists[1][i].b0c = old->lists[1][i].b0c;
      }
    }
    if (old->lists[2] != 0) {
      for (i = 0; i < n[2]; i++) {
        nw->lists[2][i].size = old->lists[2][i].size;
        nw->lists[2][i].id = old->lists[2][i].id;
        nw->lists[2][i].w08 = old->lists[2][i].w08;
        nw->lists[2][i].until = old->lists[2][i].until;
        nw->lists[2][i].b0c = old->lists[2][i].b0c;
      }
    }
    nw->open[0] = old->open[0];
    nw->open[1] = old->open[1];
    nw->open[2] = old->open[2];
    nw->open[3] = old->open[3];
    gv_FreeGraveyard((int *)old);
    return bld->yard;
  }
  return 0;
}
/* server:0x1000fd50, frees a graveyard record g: its graves (+0x1c), zombies (+0x20) and itself */

void gv_FreeGraveyard(int *g) {
  if (g != 0) {
    if (g[7] != 0) {
      mem_Free((void *)g[7]);
      g[7] = 0;
    }
    if (g[8] != 0) {
      mem_Free((void *)g[8]);
      g[8] = 0;
    }
    mem_Free(g);
  }
}


/* server:0x1000fda0, graveyard order (p: +4 the character, +8 the graveyard building, +0xc the grave size, +0x10 the entry): buries
   the dead character in the graves of that entry, in the first free grave or else the one buried longest ago (GVGRAVE.year):
   its id, names, skills, offices, sex and portrait and the burial year (ai_Time_rec); returns 0, or a negative reason: -1 no
   building or one without owner or the player's own, -2 no graveyard, -3 no graveyard record, -4 the size is not open,
   -6 no character, -7 no such entry or its w08 is not the character's AICHAR.w050 */

int gv_BuryCharacter(int *p) {
  AIBLD *bld;
  GVYARD *g;
  AICHAR *c;
  GVENTRY *e;
  GVGRAVE *lst, *best;
  int i, list;
  char *s, *d;
  char ch;

  gm_FindById(&bld, 0, 0, p[2]);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  g = bld->yard;
  if (g == 0)
    return -3;
  if (gv_SizeOpen(g, p[3]) == 0)
    return -4;
  gm_FindById(0, 0, &c, p[1]);
  if (c == 0)
    return -6;
  list = p[3];
  e = gv_ListEntry(g, list, (unsigned char)p[4]);
  if (e == 0 || e->w08 != c->w050)
    return -7;
  lst = e->grave;
  best = lst;
  for (i = 0; i < gv_EntryCounts[list]; i++) {
    if (best->id == -1)
      break;
    if (lst[i].id == -1) {
      best = &lst[i];
      break;
    }
    if (best->year > lst[i].year)
      best = &lst[i];
  }
  best->id = c->netId;
  s = c->first;
  d = best->first;
  do {
    ch = *s++;
    *d++ = ch;
  } while (ch != 0);
  s = c->family;
  d = best->family;
  do {
    ch = *s++;
    *d++ = ch;
  } while (ch != 0);
  memcpy(best->traits, c->skills, sizeof(best->traits));
  best->v2c = c->prevOffice;
  best->v30 = c->level;
  best->nameId = c->jobId;
  best->sex = c->sex;
  best->year = ai_Time_rec.year;
  best->icon = c->picture;
  return 0;
}


/* server:0x1000ff90, graveyard order type 1 (GVORDER m, sent by gv_OrderReserveGrave): reserves the first free entry of the size
   m->size of the graveyard building m->bld for the living character m->chr: the entry gets the character's netId and w050,
   runs until ai_Time_rec.year + m->years, its graves are freed; with a price the buyer pays it (gm_AddNegative), the owner gets
   the size's share of it (gv_SaleShares, gm_AddObjekt) and an owner that is a player character (kind 6) other than the
   buyer is told (ai_NotifySale). Returns 0, or a negative reason as gv_BuryCharacter (-5 the size is out of range, -7 no
   free entry) */

int gv_ReserveGrave(GVORDER *m) {
  AIBLD *bld;
  AICHAR *c, *owner;
  GVENTRY *e;
  int i;

  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  if (bld->yard == 0)
    return -3;
  if (gv_SizeOpen(bld->yard, m->size) == 0)
    return -4;
  gm_FindById(0, 0, &c, m->chr);
  if (c == 0)
    return -6;
  if (m->size >= 0 && m->size <= 3) {
    e = gv_FindEntry(c, bld, 0, gv_EntryIsFree, m->size);
    if (e == 0)
      return -7;
    e->id = c->netId;
    e->w08 = c->w050;
    e->until = m->years + (unsigned short)ai_Time_rec.year;
    e->b0c = 0xff;
    for (i = 0; i < gv_EntryCounts[m->size]; i++)
      e->grave[i].id = -1;
    if (m->price > 0) {
      gm_AddNegative(c->netId, ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood,
                     m->price);
      gm_AddObjekt(ai_Chars[bld->owner].netId,
                   ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood,
                   (int)(m->price * gv_SaleShares[m->size]));
    }
    return 0;
  }
  return -5;
}


/* server:0x10010190, graveyard order type 2 (GVORDER m): extends the lease of the entry m->entry of the size m->size of the graveyard
   building m->bld by m->years (GVENTRY.until); with a price the character m->chr pays it (gm_AddNegative) and the owner
   gets the size's share of it (gv_SaleShares, gm_AddObjekt). Returns 0, or a negative reason as gv_BuryCharacter (-7 no
   such entry) */

int gv_ExtendGrave(GVORDER *m) {
  AIBLD *bld;
  AICHAR *c;
  GVYARD *g;
  GVENTRY *e;

  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  g = bld->yard;
  if (g == 0)
    return -3;
  if (gv_SizeOpen(g, m->size) == 0)
    return -4;
  gm_FindById(0, 0, &c, m->chr);
  if (c == 0)
    return -6;
  e = gv_ListEntry(g, m->size, m->entry);
  if (e == 0)
    return -7;
  e->until += m->years;
  if (m->price > 0) {
    gm_AddNegative(c->netId, ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood, m->price);
    gm_AddObjekt(ai_Chars[bld->owner].netId,
                 ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood,
                 (int)(m->price * gv_SaleShares[m->size]));
  }
  return 0;
}


/* server:0x10010320, graveyard order type 3 (GVORDER m, sent by gv_OrderSetGraveHolder): makes the character m->chr the holder of
   the entry m->entry of the size m->size of the graveyard building m->bld (GVENTRY.id its netId, GVENTRY.w08 its
   AICHAR.w050), or frees the entry when m->chr is -1 (-1 / 0xffff). Returns 0, or a negative reason as gv_BuryCharacter
   (-6 no such character, -7 no such entry) */

int gv_SetGraveHolder(GVORDER *m) {
  AIBLD *bld;
  AICHAR *c;
  GVYARD *g;
  GVENTRY *e;
  int id;
  unsigned short key;

  id = -1;
  key = 0xffff;
  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  g = bld->yard;
  if (g == 0)
    return -3;
  if (gv_SizeOpen(g, m->size) == 0)
    return -4;
  if (m->chr != -1) {
    gm_FindById(0, 0, &c, m->chr);
    if (c == 0)
      return -6;
    id = m->chr;
    key = c->w050;
  }
  e = gv_ListEntry(g, m->size, m->entry);
  if (e == 0)
    return -7;
  e->w08 = key;
  e->id = id;
  return 0;
}


/* server:0x10010440, graveyard order type 4 (GVORDER m, sent by gv_OrderOpenSize): opens the grave sizes 1 .. m->size (GVYARD.open)
   of the graveyard building m->bld, when that size's list exists and the yard's level (GVYARD.kind) reaches it. Returns 0,
   -8 for a size other than 1 .. 3, -7 when the size cannot be opened, otherwise a negative reason as gv_BuryCharacter */

int gv_OpenSize(GVORDER *m) {
  AIBLD *bld;
  AICHAR *c;
  GVYARD *g;

  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  g = bld->yard;
  if (g == 0)
    return -3;
  gm_FindById(0, 0, &c, m->chr);
  if (c == 0)
    return -6;
  if (m->size == 3) {
    if (g->lists[3] != 0 && g->kind >= 3) {
      g->open[3] = 1;
      g->open[2] = 1;
      g->open[1] = 1;
      return 0;
    }
  } else if (m->size == 2) {
    if (g->lists[2] != 0 && g->kind >= 2) {
      g->open[2] = 1;
      g->open[1] = 1;
      return 0;
    }
  } else if (m->size == 1) {
    if (g->lists[1] == 0)
      return -7;
    g->open[1] = 1;
    return 0;
  } else {
    return -8;
  }
  return -7;
}


/* server:0x10010570, graveyard order type 5 (GVORDER m, sent by gv_OrderAdjustEntry): adds m->price (here a signed delta) to the
   byte GVENTRY.b0c of the entry m->entry of the size m->size of the graveyard building m->bld, clamped to 0 .. 0xff.
   Returns 0, or a negative reason as gv_BuryCharacter (-7 no such entry) */

int gv_AdjustEntry(GVORDER *m) {
  AIBLD *bld;
  GVENTRY *e;
  int size;
  int v;

  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  if (bld->yard == 0)
    return -3;
  size = m->size;
  if (gv_SizeOpen(bld->yard, size) == 0)
    return -4;
  e = gv_ListEntry(bld->yard, size, m->entry);
  if (e == 0)
    return -7;
  v = e->b0c + m->price;
  v = v <= 0 ? 0 : v;
  e->b0c = (unsigned char)(v >= 0xff ? 0xff : v);
  return 0;
}


/* server:0x10010660, graveyard order type 6 (p: +8 the object id, +0x13 the number): makes that many new dead (0x4ef9c0); 0 when some were made, else -4 */

int gv_AddNewDead(GVORDER *m) {
  AIBLD *bld;
  int n;

  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      (char *)&ai_Chars[bld->owner] == (char *)ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  if (bld->yard == 0)
    return -3;
  n = gv_BuryNewDead(bld, m->price);
  return (n > 0) - 1 & 0xfffffffc;
}


/* server:0x10010710, runs a grave move (GVMOVE m, message 0x61, sent by gv_OrderMoveGrave): the entry m->entry of the size m->from
   of the graveyard building m->bld, held by the character m->chr (GVENTRY.w08 == AICHAR.w050), moves to the first free
   entry of the size m->to (gv_FindEntry, gv_EntryIsFree): its dead (GVGRAVE records in use) are packed into the free
   records of the new entry and cleared at the old one; the holder goes over, the new lease runs to ai_Time_rec.year + 10.
   With a price the character pays it and the owner gets the target size's share (gv_SaleShares). Returns 0, or a
   negative reason as gv_BuryCharacter (-6 no such character, -7 no such held entry or no free one) */

int gv_MoveGrave(GVMOVE *m) {
  AIBLD *bld;
  AICHAR *c;
  GVENTRY *src;
  GVENTRY *dst;
  GVGRAVE *s;
  GVGRAVE *send;
  GVGRAVE *d;
  GVGRAVE *dend;
  int from;
  int n;

  gm_FindById(0, 0, &c, m->chr);
  if (c == 0)
    return -6;
  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return -1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return -2;
  if (bld->yard == 0)
    return -3;
  from = m->from;
  if (gv_SizeOpen(bld->yard, from) == 0)
    return -4;
  src = gv_ListEntry(bld->yard, from, m->entry);
  if (src == 0 || src->w08 != c->w050)
    return -7;
  s = src->grave;
  n = gv_EntryCounts[from];
  dst = gv_FindEntry(c, bld, 0, gv_EntryIsFree, m->to);
  if (dst == 0)
    return -7;
  d = dst->grave;
  dend = d + gv_EntryCounts[m->to];
  send = s + n;
  for (; d < dend; d++) {
    if (d->id == -1) {
      for (; s < send; s++) {
        if (s->id != -1) {
          *d = *s;
          memset(s, 0, sizeof(GVGRAVE));
          s->id = -1;
          break;
        }
      }
      if (s >= send)
        break;
    }
  }
moved:
  dst->id = src->id;
  src->id = -1;
  dst->w08 = src->w08;
  src->w08 = 0xffff;
  dst->until = (unsigned short)(ai_Time_rec.year + 10);
  dst->b0c = 0xff;
  src->until = 0xff;
  m->objId = ai_NextObjectId; /* the server hands out the ids */
  if (m->price > 0) {
    gm_AddNegative(c->netId, ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood, m->price);
    gm_AddObjekt(ai_Chars[bld->owner].netId,
                 ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood,
                 (int)(m->price * gv_SaleShares[m->to]));
  }
  return 0;
}


/* server:0x100109b0, runs a raising of a dead person (GVRAISE m, message 0x62, sent by gv_OrderRaiseDead): the dead GVGRAVE m->grave
   of the entry m->entry of the size m->size of the graveyard building m->bld becomes a living character of kind 0x14 in
   the first free ai_Chars slot (or one of kind 0xf, as ahm_CreateAlchemist): the building is its home, its title m->kind,
   its skills half the grave's traits, its names and sex the grave's, f014 = 1000 / (random * 4 + 8), its relations to
   all others random -0x20 .. 0x1f; it is placed at the building. The grave record is cleared; when the entry's id was
   this dead person's, it passes to the first other dead of the entry (none: the entry is freed). Returns the new
   character's id, 0xffff (no such entry or grave, no free slot) or a negative reason as gv_BuryCharacter (-6 another
   kind, -1 no owner or the player's own building, -2 not a graveyard, -3 no GVYARD, -4 the size not open) */

unsigned gv_RaiseDead(GVRAISE *m) {
  AIBLD *bld;
  GVENTRY *e;
  GVGRAVE *q, *z;
  AICHAR *c;
  int size, i, j, n, slot;
  float r;

  if (m->kind != 0x1b && m->kind != 0x1c)
    return (unsigned)-6;
  gm_FindById(&bld, 0, 0, m->bld);
  if (bld == 0 || bld->owner == 0xffff ||
      &ai_Chars[bld->owner] == ai_PlayerChar)
    return (unsigned)-1;
  if (ai_BTypesPtr[bld->type].kind != gt_FRIEDHOF)
    return (unsigned)-2;
  if (bld->yard == 0)
    return (unsigned)-3;
  size = m->size;
  if (gv_SizeOpen(bld->yard, size) == 0)
    return (unsigned)-4;
  e = gv_ListEntry(bld->yard, size, m->entry);
  if (e == 0)
    return 0xffff;
  i = 0;
  if (gv_EntryCounts[size] > 0) {
    do {
      q = &e->grave[i];
      if (q->id == m->grave)
        break;
      i++;
    } while (i < gv_EntryCounts[size]);
    if (q->id == m->grave) {
      for (slot = 0; slot < 0x300; slot++)
        if (ai_Chars[slot].id == 0xffff)
          break;
      if (slot == 0x300) {
        for (slot = 0; slot < 0x300; slot++)
          if (ai_Chars[slot].kind == 0x0f)
            break;
        if (slot == 0x300)
          return 0xffff;
      }
      if (ai_Chars[slot].kind == 0x0f)
        ai_CharCount--;
      c = &ai_Chars[slot];
      memset(c, 0, sizeof(AICHAR));
      ai_Chars[slot].netId = -1;
      ai_Chars[slot].id = 0xffff;
      for (i = 0; i < 8; i++)
        ai_Chars[slot].relatives[i] = -1;
      ai_CharCount++;
      c->netId = ai_NextObjectId;
      c->id = (unsigned short)slot;
      c->kind = 0x14;
      c->bld2 = bld;
      c->bld = bld;
      c->v1f0 = 0;
      c->partner = -1;
      c->b215 = 0;
      c->b216 = 0;
      c->b217 = 0;
      c->mask = 1;
      ai_NextObjectId++;
      c->mood3Rate = 1.0f;
      c->health = 100;
      c->age = 0x10;
      c->jobId = 0;
      c->officeKind = 0;
      c->title = (char)m->kind;
      c->ownName[0] = 0;
      c->picture = -1;
      c->partyId = -1;
      c->v190 = 4;
      c->money = 0;
      c->level = 1;
      c->w050 = 0x7fff;
      for (j = 0; j < 5; j++)
        c->skills[j] = q->traits[j] >> 1;
      c->sex = (unsigned char)q->sex;
      strcpy(c->first, q->first);
      strcpy(c->family, q->family);
      c->f010 = 0;
      r = util_RandomF();
      c->f018 = 0;
      c->f01c = 1000.0f;
      c->f020 = 0;
      c->v024 = 0;
      c->w028 = 0;
      c->ailments = 0;
      c->f014 = 1000.0f / (r * 4.0f + 8.0f);
      for (j = 0; j < 0x300; j++) {
        f3gmt_Relations_tbl[j][c->id] = (signed char)util_Random(0x40) - 0x20;
        ai_RelationMem_arr[j][c->id] = 0;
        f3gmt_Relations_tbl[c->id][j] = (signed char)util_Random(0x40) - 0x20;
        ai_RelationMem_arr[c->id][j] = 0;
      }
      if (q->id == e->id) {
        n = 0;
        if (gv_EntryCounts[m->size] > 0) {
          z = e->grave;
          do {
            if (z->id != -1 && z->id != q->id) {
              e->id = z->id;
              goto cleared;
            }
            n++;
            z++;
          } while (n < gv_EntryCounts[m->size]);
        }
        e->id = -1;
        e->w08 = 0xffff;
      }
    cleared:
      memset(q, 0, sizeof(GVGRAVE));
      q->id = -1;
      return c->id;
    }
  }
  return 0xffff;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4f17f0): writes the graveyard record of the object o to the file f: +0, +4 (4 each), the four flag bytes +0x18 .. +0x1b, the zombie records (0x44 bytes: 4, 0x10, 0x10, 5, then six ints) of the
   kind's table 0x5ee074, then the graves (+0 +4 +8 short +10 short +0xc byte, and the index of the zombie record at +0x10) of the table 0x5ee064; 1 when all was written */

int gv_WriteGraveyard(void *f, AIBLD *bld) {
  GVYARD *g;
  GVGRAVE *z;
  GVENTRY *e;
  int i, n, idx;

  g = bld->yard;
  if (g == 0)
    return 0;
  if (vfs_fwrite(&g->id, sizeof(g->id), 1, f) == 0)
    return 0;
  if (vfs_fwrite(&g->kind, sizeof(g->kind), 1, f) == 0)
    return 0;
  if (vfs_fwrite(&g->open[0], 1, 1, f) == 0)
    return 0;
  if (vfs_fwrite(&g->open[1], 1, 1, f) == 0)
    return 0;
  if (vfs_fwrite(&g->open[2], 1, 1, f) == 0)
    return 0;
  if (vfs_fwrite(&g->open[3], 1, 1, f) == 0)
    return 0;
  z = g->graves;
  i = 0;
  if (gv_GraveTotals[g->kind] > 0) {
    do {
      if (vfs_fwrite(&z->id, sizeof(z->id), 1, f) == 0)
        return 0;
      if (vfs_fwrite(z->first, sizeof(z->first), 1, f) == 0)
        return 0;
      if (vfs_fwrite(z->family, sizeof(z->family), 1, f) == 0)
        return 0;
      if (vfs_fwrite(z->traits, sizeof(z->traits), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->v2c, sizeof(z->v2c), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->v30, sizeof(z->v30), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->nameId, sizeof(z->nameId), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->sex, sizeof(z->sex), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->icon, sizeof(z->icon), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&z->year, sizeof(z->year), 1, f) == 0)
        return 0;
      i++;
      z++;
    } while (i < gv_GraveTotals[g->kind]);
  }
  e = g->entries;
  i = 0;
  if (gv_EntryTotals[g->kind] > 0) {
    do {
      if (vfs_fwrite(&e->size, sizeof(e->size), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&e->id, sizeof(e->id), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&e->w08, sizeof(e->w08), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&e->until, sizeof(e->until), 1, f) == 0)
        return 0;
      if (vfs_fwrite(&e->b0c, 1, 1, f) == 0)
        return 0;
      idx = e->grave - g->graves;
      if (vfs_fwrite(&idx, sizeof(idx), 1, f) == 0)
        return 0;
      i++;
      e++;
    } while (i < gv_EntryTotals[g->kind]);
  }
  return 1;
}


/* server:0x10010d70, reads the graveyard record of 0x4f17f0 from the file f for the object o (allocated by 0x4efc10): the same fields in the same order; the graves' zombie pointers are rebuilt from the saved indexes; 1 when all was read */

int gv_ReadGraveyard(void *f, AIBLD *o) {
  GVYARD *g;
  GVGRAVE *z;
  GVENTRY *e;
  int i, idx;

  g = gv_AllocGraveyard(o);
  if (g == 0)
    return 0;
  if (ls_Read(&g->id, sizeof(g->id), 1, f) == 0)
    return 0;
  if (ls_Read(&g->kind, sizeof(g->kind), 1, f) == 0)
    return 0;
  if (ls_Read(&g->open[0], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&g->open[1], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&g->open[2], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&g->open[3], 1, 1, f) == 0)
    return 0;
  z = g->graves;
  i = 0;
  if (gv_GraveTotals[g->kind] > 0) {
    do {
      if (ls_Read(&z->id, sizeof(z->id), 1, f) == 0)
        return 0;
      if (ls_Read(z->first, sizeof(z->first), 1, f) == 0)
        return 0;
      if (ls_Read(z->family, sizeof(z->family), 1, f) == 0)
        return 0;
      if (ls_Read(z->traits, sizeof(z->traits), 1, f) == 0)
        return 0;
      if (ls_Read(&z->v2c, sizeof(z->v2c), 1, f) == 0)
        return 0;
      if (ls_Read(&z->v30, sizeof(z->v30), 1, f) == 0)
        return 0;
      if (ls_Read(&z->nameId, sizeof(z->nameId), 1, f) == 0)
        return 0;
      if (ls_Read(&z->sex, sizeof(z->sex), 1, f) == 0)
        return 0;
      if (ls_Read(&z->icon, sizeof(z->icon), 1, f) == 0)
        return 0;
      if (ls_Read(&z->year, sizeof(z->year), 1, f) == 0)
        return 0;
      i++;
      z++;
    } while (i < gv_GraveTotals[g->kind]);
  }
  i = 0;
  e = g->entries;
  if (gv_EntryTotals[g->kind] > 0) {
    do {
      if (ls_Read(&e->size, sizeof(e->size), 1, f) == 0)
        return 0;
      if (ls_Read(&e->id, sizeof(e->id), 1, f) == 0)
        return 0;
      if (ls_Read(&e->w08, sizeof(e->w08), 1, f) == 0)
        return 0;
      if (ls_Read(&e->until, sizeof(e->until), 1, f) == 0)
        return 0;
      if (ls_Read(&e->b0c, 1, 1, f) == 0)
        return 0;
      if (ls_Read(&idx, sizeof(idx), 1, f) == 0)
        return 0;
      e->grave = g->graves + idx;
      e++;
      i++;
    } while (i < gv_EntryTotals[g->kind]);
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4f1d50): counts the raised dead persons of the graveyard building o (kind 0x14 characters whose bld is o) into *n
   (n may be 0); returns 1 while they are fewer than the building type's places k231 + k232, 0 when it is full, -1 for
   a building that is no graveyard (kind 0x1d) or has no GVYARD */

int gv_RoomForRaised(AIBLD *bld, int *n) {
  AIBTYPE *t;
  AICHAR *c;
  int places;
  int cnt;

  t = &ai_BTypesPtr[bld->type];
  if (t->kind != gt_FRIEDHOF)
    return -1;
  if (bld->yard == 0)
    return -1;
  places = t->k232 + t->k231;
  cnt = 0;
  for (c = ai_Chars; (intptr_t)&c->bld < (intptr_t)&ai_Chars[768].bld; c++) {
    if (c->id != 0xffff && c->kind == 0x14 && c->bld == bld)
      cnt++;
  }
  if (n != 0)
    *n = cnt;
  return cnt < places;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4f22a0): the entry of the list 0xff of the object o (0x4ef7c0 with 0x4ef770) whose byte +0xc is below m and the smallest of them; 0 when the owner is the player or has no item 0x1f8 (list 2, key 4) or none qualifies */

GVENTRY *gv_FindWornEntry(AIBLD *bld, unsigned char m) {
  GVENTRY *best;
  GVENTRY *e;

  best = 0;
  if (bld->owner != 0xffff && bld->owner != ai_PlayerChar->id &&
      gm_Query(bld->objList, 2, 4, 0x1f8, 6) != 0) {
    for (e = gv_FindEntry(0, bld, 0, gv_EntryIsUsed, 0xff); e != 0;
         e = gv_FindEntry(0, bld, e, gv_EntryIsUsed, 0xff)) {
      if (e->b0c < m && (best == 0 || e->b0c < best->b0c))
        best = e;
    }
    return best;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4f2540): finds the grave entry held by the character a (gv_EntryHeldBy, any size) in the first graveyard building
   (kind 0x1d) of the 256 that has one: *o = the building, *e = the entry, 1; 0 (both 0) when none has */

int gv_FindHeldEntry(void *a, AIBLD **o, GVENTRY **e) {
  int i;
  GVENTRY *r;
  AIBLD *b;

  *o = 0;
  *e = 0;
  for (i = 0, b = ai_lpBuildings; i < 0x100; i++, b++) {
    if (b->type != 0 && ai_BTypesPtr[b->type].kind == gt_FRIEDHOF) {
      r = gv_FindEntry(a, b, 0, gv_EntryHeldBy, 0xff);
      if (r != 0) {
        *o = b;
        *e = r;
        return 1;
      }
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/grave.c (the exe's 0x4f25d0): finds the grave entry reserved for the character a (gv_EntrySameId: its id is a's netId, any size) in the
   first graveyard building (kind 0x1d) of the 256 that has one: *o = the building, *e = the entry, 1; 0 (both 0) when none
   has */

int gv_FindReservedEntry(void *a, AIBLD **o, GVENTRY **e) {
  int i;
  GVENTRY *r;
  AIBLD *b;

  *o = 0;
  *e = 0;
  for (i = 0, b = ai_lpBuildings; i < 0x100; i++, b++) {
    if (b->type != 0 && ai_BTypesPtr[b->type].kind == gt_FRIEDHOF) {
      r = gv_FindEntry(a, b, 0, gv_EntrySameId, 0xff);
      if (r != 0) {
        *o = b;
        *e = r;
        return 1;
      }
    }
  }
  return 0;
}


/* the graveyard's named constants, this unit's first .rdata (0x5ee034..) */
const float gv_SaleShares[] = {
    0.800000012f, 0.699999988f, 0.600000024f,
    0.5f}; /* server:0x1002474c, the owner's share of a grave sale per size */
const float gv_GraveWear[] = {
    15.0f, 12.5f, 10.0f,
    7.5f}; /* server:0x1002475c, the care a grave entry of each size loses per step (gv_GraveyardTurn: times (random + 1) / 2 and the care / 255) */
const int gv_EntryCounts[] = {1, 2, 4, 8};    /* server:0x1002476c, entries per kind */
const int gv_EntryTotals[] = {0, 12, 20, 30}; /* server:0x1002477c */
const int gv_GraveTotals[] = {0, 16, 32, 64}; /* server:0x1002478c */
/* the entries of the lists l = 0 .. 3 (the grave sizes) by the building's level (AIBTYPE.cap247): four arrays, not one
   int[4][4]: VC6 gives a const object of 64 bytes or more 8-byte alignment (and its section), and the original's
   section of these constants starts at 0x5ee034 (4 mod 8), so no object in it is that large */
const int gv_ListEntries0[4] = {0, 8, 12, 16}; /* server:0x1002479c */
const int gv_ListEntries1[4] = {0, 4, 6, 8};   /* server:0x100247ac */
const int gv_ListEntries2[4] = {0, 0, 2, 4};   /* server:0x100247bc */
const int gv_ListEntries3[4] = {0, 0, 0, 2};   /* server:0x100247cc */

/* removed by /OPT:REF: the image holds the doubles 0.5 (server:0x100247f0) and 1.0 (0x100247f8) right after grave's
   literals (42.0f .. 4.0f, 0x100247dc .. 0x100247e8) and before gs's const gv_RankWorth (0x10024800): grave's (gs's
   literals would follow its const data; no object lies between them), and no function of the exe's grave.c or gs
   emits them with literals the image holds (gv_Accuse emits 0.5 alone but reads gv_Decisions, which the server
   lacks). Name and body are ours, the minimum the evidence asks for (VC6 lists a function's literals in the reverse
   of their use: 1.0 used first puts 0.5 first) */

double gv_HalfOfNext(double v) { return (v + 1.0) * 0.5; }

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 7). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (8 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int gv_GraveGoodBldSum(void) {
  return gm_GoodBld[466] + gm_GoodBld[467] + gm_GoodBld[468] + gm_GoodBld[469] + gm_GoodBld[470] +
         gm_GoodBld[471] + gm_GoodBld[472] + gm_GoodBld[473];
}
