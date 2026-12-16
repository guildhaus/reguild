/* f3gmt.c (server.dll) -- the server's trimmed view of src/f3gmt.c: only the functions and data server.dll
   holds of the file, in src/f3gmt.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/f3gmt.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
/* the declaration set: four unused typedefs stand for the symbols the dropped exe-only functions of src/f3gmt.c
   counted before gm_RefreshGoodsLists, whose register tie-break follows the front end's symbol count (dcp grade:
   byte under a declaration set of 4 unused typedefs at the unit's start) */
typedef int f3gmt_DeclSet1;
typedef int f3gmt_DeclSet2;
typedef int f3gmt_DeclSet3;
typedef int f3gmt_DeclSet4;
struct CHARACTER;

struct AICHAR;
#include "d2_types.h"
#include "f3gm_types.h"
#include "txt_views.h"
#include "d2.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "di_input.h"
#include "data_views.h"
#include "amt.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

#define GM_TABLE_A(p)                                                          \
  (ai_PlayerSlotsArr[p].inhabitants) /* the player slot's first yearly table */
#define GM_TABLE_B(p)                                                          \
  (ai_PlayerSlotsArr[p].splendour) /* its second yearly table */


#include "am_types.h"
/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "d3_types.h"
#include "amt_types.h"

#include "ai_types.h"

void gm_FreeObjectExtra(struct AIOBJ *o);
unsigned short gm_ObjectOwnerNo(struct AIOBJ *o);


struct AITIME; /* f3gm.h typedef; file-scope tag for the gm_AddTime prototype */


/* The five income sums are the last int of the five 17-int rows of gm_IncomeHistory (0x91b580, 0x154
   bytes): the rows start 0x44 apart, so these aliases sit at the end of each row. They are views, not
   separate globals - a separate definition would reserve its own memory here and the 0x154-byte
   ord_ResetStatistics memset would zero whatever the COMMON linker put inside it (it hit ai_BTypesPtr). */
#include "f3gm_carry.h" /* GMCARRYSPEC, GMCARRYREC, GMCARRY, gm_CarryRecs */


#include "io_text.h"
#include "ls.h"
#include "ahm.h"
#include "d3_io_a.h"
#include "err.h"
#include "f3init.h"
#include "he.h"
#include "main.h"
#include "mem.h"
#include "sv.h"
#include "tr.h"
#include "txt.h"
#include "sv_t.h"
#include "lc.h"
#include "d3_engine.h"
#include "ch.h"
#include "cm_types.h"
#include "net.h"
#include "rd.h"
#include "ai.h"
#include "anm.h"
#include "d3_interface.h"
#include "d3_tools.h"
#include "hmt.h"
#include "hst.h"
#include "d3_pose.h"
#include "mission.h"
#include "f3gm.h"
#include "f3gmt.h"


int gm_SexForTitle(int x);                 /* 0x503f50 */


extern int gm_ClassBuildingTbl[32];
extern int gm_GoodBld[732];
extern GMSTOCK gm_DefaultStock[0x55];
void util_Randomize();                /* 0x42ec80 */


/* server:0x10014020, adds hours / minutes / seconds (any sign for the hours) to the clock c, carrying into the days (the minutes and seconds only upward) */
void gm_AddTime(AITIME *c, int hours, int mins, int secs) {
  int h;

  c->sec += secs;
  c->min += c->sec / 60;
  c->sec %= 60;
  c->min += mins;
  c->hour += c->min / 60;
  c->min %= 60;
  h = c->hour + hours;
  while (h >= 24) {
    h -= 24;
    c->year++;
  }
  while (h < 0) {
    h += 24;
    c->year--;
  }
  c->hour = h;
}
/* server:0x100140c0, sets the time of day of the clock c (hour, minute, second) */

void gm_SetTime(AITIME *c, unsigned char hour, unsigned char min,
                unsigned char sec) {
  c->sec = sec;
  c->hour = hour;
  c->min = min;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe210): compares two clocks: -1 when a is earlier, 1 when later, 0 when equal */

int gm_CompareTime(AITIME *a, AITIME *b) {
  int x, y;

  if (a->year < b->year)
    return -1;
  if (a->year > b->year)
    return 1;
  x = a->sec + (a->min + a->hour * 60) * 60;
  y = b->sec + (b->min + b->hour * 60) * 60;
  if (x < y)
    return -1;
  return x > y;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe280): the minutes from clock a to clock b (days, hours and minutes; the seconds are not used) */

int gm_MinutesBetween(AITIME *a, AITIME *b) {
  return ((((b->year - a->year) * 0x18 - a->hour) + b->hour) * 0x3c - a->min) +
         b->min;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe2c0): converts the clock c into the calendar record d: the season's first month (the day % 4 * 3 + 1),
   the year (day + 0x578), the hour, the minute and the seconds */

void gm_ClockToDate(AITIME *c, GMDATE *d) {
  int r;

  d->year = (short)c->year + 0x578;
  r = c->year % 4;
  d->day = 1;
  d->month = (char)r * 3 + 1;
  d->hour = (char)c->hour;
  d->min = (char)c->min;
  d->sec = c->sec;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe310): a forward to 0x4fe140 with the first two arguments left out (the second is unused) */

void gm_AddTime2(AITIME *c, int unused, int hours, int mins, int secs) {
  gm_AddTime(c, hours, mins, secs);
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe330): the season (word at +2 modulo 4) of a calendar record */

int gm_Season(GMDATE *d) { return d->year % 4; }

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe350): the season of the clock c (day % 4) */

int gm_ClockSeason(AITIME *c) { return c->year % 4; }


/* server:0x100140f0, builds the building lookup tables: gm_ClassBuildingTbl (the first building type of the goods classes 6 .. 16, fixed numbers) and gm_GoodBld (for every good in a building type's slot list: the first building type of its class plus the class run length * the position of this building type in its run of equal kinds / that run's length, the smallest such); goods in no slot list get the first building type of their class */

void gm_InitBuildingTables(void) {
  int run, len, i, k, u, base, cnt;
  int cur, kind, kind2;
  AIBTYPE *bt;
  unsigned short *slot;

  memset(gm_ClassBuildingTbl, 0, 0x64);
  for (i = 0; i < 0x2dc; i++)
    gm_GoodBld[i] = 0x58;
  run = 0;
  len = 0;
  gm_ClassBuildingTbl[8] = 0x2f;
  gm_ClassBuildingTbl[7] = 0x32;
  gm_ClassBuildingTbl[6] = 0x29;
  gm_ClassBuildingTbl[10] = 0x21;
  gm_ClassBuildingTbl[14] = 0x1e;
  gm_ClassBuildingTbl[15] = 0x1f;
  gm_ClassBuildingTbl[16] = 0x20;
  gm_ClassBuildingTbl[11] = 0x17;
  gm_ClassBuildingTbl[12] = 0x35;
  gm_ClassBuildingTbl[9] = 0x14;
  cur = 0x58;
  for (i = 0; i < 0x58; i++) {
    bt = &ai_BTypesPtr[i];
    kind = bt->kind;
    if (kind != cur) {
      run = 0;
      cur = kind;
      for (len = 0; i + len < 0x58 && ai_BTypesPtr[i + len].kind == kind; len++)
        ;
    } else {
      run++;
    }
    k = 0;
    if (bt->nslots > 0) {
      for (slot = bt->objs; k < bt->nslots; k++, slot++) {
        if (*slot != 0xffff) {
          u = *slot & 0x7fff;
          base = gm_ClassBuildingTbl[ai_Goods[u].cls];
          kind2 = ai_BTypesPtr[base].kind;
          for (cnt = 0; base + cnt < 0x58 && ai_BTypesPtr[base + cnt].kind == kind2; cnt++)
            ;
          base += cnt * run / len;
          if (base < gm_GoodBld[u])
            gm_GoodBld[u] = base;
        }
      }
    }
  }
  for (i = 0; i < 0x2dc; i++) {
    if (gm_GoodBld[i] == 0x58)
      gm_GoodBld[i] = gm_ClassBuildingTbl[ai_Goods[i].cls];
  }
}
/* server:0x100142f0, loads the building and object tables of the data path root: resets the player records at 0x7d6a64 (stride 0xaa4 ints, each gets the 0xaa0 ints 0x6178c8), allocates the building prototypes (0xca78 = 0x58 * 0x24d, "f3_gm:lpGebaeudePROT") and instances (0xa900, "..INST"), reads "<root>A_Geb.dat" (0x58 records of 0x24d bytes), the object prototypes (0xb9dc = 0x2dc * 0x41, "..PROT"), instances (0x14f218) and "<root>A_Obj.dat"; builds the lookup tables (0x4fe370, 0x503e80) and adds the count of the flagged (bit 15) objects of the kinds 2 / 6 (except 0xfd) to each building type's extensions. Returns 0, or -1 .. -6 for the failed step. */

int gm_LoadTables(char *root) {
  char path[512];
  FILE *f;
  int i, n, cnt, id;
  unsigned short u;
  AIGOOD *g;

  /* every stock block: its header from the player slot (+0x68, +0xb8) and the factors 1000, its records from the template */
  for (i = 0; i < 5; i++) {
    gm_StockBlocks_abu7[i].demandIndex = GM_TABLE_A(i)[0].value;
    gm_StockBlocks_abu7[i].demandFactor = 1000;
    gm_StockBlocks_abu7[i].indexB = GM_TABLE_B(i)[0].value;
    gm_StockBlocks_abu7[i].factorB = 1000;
    memcpy(gm_StockBlocks_abu7[i].goods, gm_DefaultStock,
           sizeof(gm_StockBlocks_abu7[i].goods));
  }
  ai_BTypesPtr = (AIBTYPE *)mem_Alloc(0x58 * sizeof(AIBTYPE), "f3_gm:lpGebaeudePROT");
  if (ai_BTypesPtr == 0)
    return -1;
  ai_lpBuildings = mem_Alloc(0x100 * sizeof(AIBLD), "f3_gm:lpGebaeudeINST");
  memset(ai_lpBuildings, 0, 0x100 * sizeof(AIBLD));
  if (ai_lpBuildings == 0)
    return -2;
  sprintf(path, "%s%s", root, "A_Geb.dat");
  f = fopen(path, "rb");
  if (f == 0)
    return -3;
  fread(ai_BTypesPtr, sizeof(AIBTYPE), 0x58, f);
  fclose(f);
  ai_Goods = (AIGOOD *)mem_Alloc(0x2dc * sizeof(AIGOOD), "f3_gm:lpObjektePROT");
  if (ai_Goods == 0)
    return -4;
  ai_Objects = mem_Alloc(0x5008 * sizeof(AIOBJ), "f3_gm:lpObjekteINST");
  if (ai_Objects == 0)
    return -5;
  memset(ai_Objects, 0, 0x5008 * sizeof(AIOBJ));
  sprintf(path, "%s%s", root, "A_Obj.dat");
  f = fopen(path, "rb");
  if (f == 0)
    return -6;
  fread(ai_Goods, sizeof(AIGOOD), 0x2dc, f);
  fclose(f);
  gm_InitBuildingTables();
  gm_ResetCharacters();
  for (i = 0; i < 0x58; i++) {
    cnt = 0;
    for (n = 0; n < 0x40; n++) {
      u = ai_BTypesPtr[i].objs[n];
      if (u != 0xffff) {
        id = u & 0x7fff;
        g = (&ai_Goods[id]);
        if ((g->type == 2 || g->type == 6) && id != 0xfd && (u & 0x8000) != 0)
          cnt++;
      }
    }
    ai_BTypesPtr[i].extensions += cnt;
  }
  util_Randomize();
  return 0;
}

extern int f3gm_ObjectCount; /* 0x6f1bdc */


/* server:0x10014570, frees every building of the instance table (0x5012e0) and clears the table (0x100 records of 0xa9 bytes) */
void gm_ClearBuildings(void) {
  int i;

  i = 0;
  do {
    if (((char *)ai_lpBuildings)[i] != 0)
      gm_FreeBuilding((AIBLD *)((char *)ai_lpBuildings + i));
    i += 0xa9;
  } while (i < 0xa900);
  memset(ai_lpBuildings, 0, 0x100 * sizeof(AIBLD));
}
/* server:0x100145b0, runs through the object instances (0x5008 records of 0x43 bytes: word +0 the prototype, int +6 the owner id): the owner (found by 0x4fea50 as a building / object / character) gets the instance back (0x4ffff0 on its list at +0x5d / +0x14 / +0x178), an instance without a live owner is freed (0x500080); then the table is cleared */

void gm_ClearObjects(void) {
  int i;
  AIOBJ **list;
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;

  for (i = 0; i < 0x5008; i++) {
    if (ai_Objects[i].type != 0) {
      gm_FindById(&b, &o, &c, ai_Objects[i].ownerId);
      if (b != 0)
        list = &b->objList;
      else if (o != 0)
        list = &o->list;
      else if (c != 0)
        list = &c->inventory;
      else
        list = 0;
      if (list != 0) {
        gm_RemoveObject(list, ai_Objects[i].type);
      } else {
        gm_FreeObjectExtra(&ai_Objects[i]);
        ai_Objects[i].type = 0;
        f3gm_ObjectCount--;
      }
    }
  }
  memset(ai_Objects, 0, 0x5008 * sizeof(AIOBJ));
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe900): the number of the object prototype with the given name (case-insensitive; the name is at +1 of each 0x41-byte record), 0 when none */

int gm_FindObjectProto(char *name) {
  int n;

  for (n = 0; n < 0x2dc; n++) {
    if (stricmp(name, (&ai_Goods[n])->name) == 0)
      return n;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4fe940): 1 when the object prototype n is a building part of the kinds 1, 3, 4, 0xb, 0x1a, 0x1b, 0x1c */

int gm_IsBuildingKind(int n) {
  char *g;

  g = (char *)ai_Goods + n * 0x41;
  if (*g == 1 || *g == 0x1a || *g == 0x0b || *g == 0x1c || *g == 0x1b ||
      *g == 3 || *g == 4)
    return 1;
  return 0;
}


/* server:0x10014680, the object instance with the id (int at +2) in the instance table, 0 when none */

AIOBJ *gm_FindObjectInst(int id) {
  int i;
  AIOBJ *o;

  i = 0;
  o = ai_Objects;
  while (o->type == 0 || o->objId != id) {
    i++;
    o++;
    if (i >= 0x5008)
      return 0;
  }
  return &ai_Objects[i];
}
/* server:0x100146c0, frees the buildings of the group (1, 6) and the four tables (building prototypes, building instances, object prototypes, object instances) */

void gm_Free(void) {
  AIBLD *o;

  o = gm_BuildQuery(1, 6);
  while (o != 0) {
    gm_FreeBuilding(o);
    o = gm_BuildNext();
  }
  if (ai_BTypesPtr != 0) {
    mem_Free(ai_BTypesPtr);
    ai_BTypesPtr = 0;
  }
  if (ai_lpBuildings != 0) {
    mem_Free(ai_lpBuildings);
    ai_lpBuildings = 0;
  }
  if (ai_Goods != 0) {
    mem_Free(ai_Goods);
    ai_Goods = 0;
  }
  if (ai_Objects != 0) {
    mem_Free(ai_Objects);
    ai_Objects = 0;
  }
}
/* server:0x10014750, finds what has the id: a character (0x300 records, int +4; stored in *chr, returns 3), a building (*bld, returns 1) or an object instance (*obj, returns 2); each result pointer is cleared first; 0 when nothing (or the prototype table is not loaded) */

int gm_FindById(AIBLD **bld, AIOBJ **obj, AICHAR **chr, int id) {
  AICHAR *c;
  AIBLD *b;
  AIOBJ *o;
  int i;

  if (ai_Goods != 0) {
    if (bld != 0)
      *bld = 0;
    if (obj != 0)
      *obj = 0;
    if (chr != 0) {
      *chr = 0;
      c = ai_Chars;
      i = 0;
      do {
        if (c->id != 0xffff && c->netId == id) {
          *chr = c;
          return 3;
        }
        c++;
        i++;
      } while (i < 0x300);
    }
    if (bld != 0) {
      i = 0;
      b = ai_lpBuildings;
      do {
        if (b->type != 0 && b->id == id) {
          *bld = b;
          return 1;
        }
        i++;
        b++;
      } while (i < 0x100);
    }
    if (obj != 0 && (i = 0, o = ai_Objects, 0 < f3gm_ObjectCount)) {
      do {
        if (o->type != 0) {
          if (o->objId == id) {
            *obj = o;
            return 2;
          }
          i++;
        }
        o++;
      } while (i < f3gm_ObjectCount);
    }
  }
  return 0;
}


int gm_FreeList(struct AIOBJ **list);                       /* 0x500140 */


/* server:0x10014830, refreshes the goods lists of the own player p (as the first part of gm_SyncMarket): clears the amount flag of the 0x55 goods records, flags the goods a building of the town (group (1, 6), not kind 10) holds in its store (its 0xff object) and the goods those need (the four words at +0x2e of the ai_Goods record), creates the flagged goods missing in the store of their market object (marketKind) there (gm_CreateObject), and sets the level byte +0x1c of the kind 0x11 object of the market objects 0x92 .. 0x97 / 0x2db to their goods count */
void gm_RefreshGoodsLists(unsigned p) {
  int list[8];
  GMSTOCK *stock, *g, *g2;
  AIBLD *b;
  AIOBJ *o, *o2;
  AIGOOD *gp;
  int i, j, k, cnt;

  list[0] = 0x92;
  list[1] = 0x93;
  list[2] = 0x94;
  list[3] = 0x95;
  list[4] = 0x96;
  list[5] = 0x97;
  list[6] = 0x2db;
  list[7] = 0;
  ai_MarketBuilding = gm_BuildQuery(1, 5, gt_MARKTPLATZ);
  if (ai_MarketBuilding == 0)
    return;
  stock = gm_StockBlocks_abu7[p].goods;
  if (p != ai_OwnPlayer)
    return;
  for (i = 0; i < 0x55; i++)
    stock[i].amount = 0;
  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (ai_BTypesPtr[b->type].kind != gt_MARKTPLATZ) {
      o = gm_Query(b->objList, 1, 0, ob_POTENTIAL);
      for (i = 0; o != 0 && i < 0x55; i++) {
        g = &stock[i];
        if (g->item != 0 && gm_Query(o->list, 1, 0, g->item) != 0) {
          g->amount = 1;
          gp = &ai_Goods[g->item];
          for (j = 0; j < 0x55; j++) {
            g2 = &stock[j];
            for (k = 0; k < 4; k++)
              if (g2->item == gp->in[k])
                g2->amount = 1;
          }
        }
      }
    }
    b = gm_BuildNext();
  }
  for (i = 0; i < 0x55; i++) {
    g = &stock[i];
    o = gm_Query(ai_MarketBuilding->objList, 1, 0, g->marketKind);
    if (o != 0) {
      o = gm_Query(o->list, 1, 0, ob_POTENTIAL);
      if (g->amount != 0 && gm_Query(o->list, 1, 0, g->item) == 0)
        gm_CreateObject(o->objId, g->item, 1);
    }
  }
  for (i = 0; list[i] != 0; i++) {
    cnt = 0;
    o = gm_Query(ai_MarketBuilding->objList, 1, 0, list[i]);
    if (o != 0 && (o2 = gm_Query(o->list, 1, 0, ob_POTENTIAL)) != 0) {
      o2 = gm_Query(o2->list, 1, 5);
      while (o2 != 0) {
        cnt++;
        o2 = gm_QueryNext();
      }
      o = gm_Query(o->list, 1, 4, 0x11);
      if (o != 0 && o->lvl1c != cnt)
        o->lvl1c = (unsigned char)cnt;
    }
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x4ff950): the stock of the goods record i of the player p: 0.5 times the sum over its four production groups
   of the group's factor taken once per building of the group (gm_BuildQuery(1, 5, group) / gm_BuildNext), scaled
   by mean / demand when the mean is not 0; 0 when the record's first group is unset */

int gm_GoodsStock(int p, int i) {
  int sum;
  GMSTOCK *g;
  GMSTOCKGROUP *s;
  int k;
  AIBLD *o;

  sum = 0;
  g = &gm_StockBlocks_abu7[p].goods[i];
  s = g->groups;
  if (s->group == 0)
    return 0;
  for (k = 4; k != 0; k--, s++) {
    if (s->group != 0 && (o = gm_BuildQuery(1, 5, s->group)) != 0) {
      do {
        sum = (int)((float)sum + s->factor);
        o = gm_BuildNext();
      } while (o != 0);
    }
  }
  sum = (int)(sum * 0.5);
  if (g->mean != 0.0f)
    sum = (int)(g->mean / g->demand * sum);
  return sum;
}


/* server:0x10014af0, the goods record of the player p with the word at +0 equal to id, 0 when none */

GMSTOCK *gm_FindGoods(int p, unsigned id) {
  int i;
  GMSTOCK *q;

  i = 0;
  q = gm_StockBlocks_abu7[p].goods;
  do {
    if (q->item == id)
      return &gm_StockBlocks_abu7[p].goods[i];
    i++;
    q++;
  } while (i < 0x55);
  return 0;
}


extern int gm_QueryType;
extern int gm_QueryOwner;
extern unsigned short gm_QueryOwnerNo;
extern unsigned char gm_QueryKind;
extern char gm_QueryFirst, gm_QueryScanAll, gm_QueryChildren,
    gm_QueryStopFirst; /* 0x6f1be0, 0x6f1be8, 0x6f1be9, 0x6f1bea, first-step flag, scan all, descend into children, stop at the first */
extern int gm_QueryScanned;
extern AIOBJ *gm_QueryCursor;
extern int gm_QueryDepth_gxu7;
extern AIOBJ *f3gmt_QueryChildStack[20488];

/* server:0x10014b40, the next match of the object query gm_Query set up: from the cursor record it walks the whole instance table (gm_QueryScanAll, skipping empty records, counting them in gm_QueryScanned) or the next pointers of the list (with gm_QueryChildren the child lists go on f3gmt_QueryChildStack and are walked when a list ends), tests each record against the set criteria (prototype, owner id, the owner's character number gm_ObjectOwnerNo, the prototype kind) and returns the last record that matched before the first match ends the walk (or, with gm_QueryStopFirst, the first record looked at); 0 when none */

struct AIOBJ *gm_QueryNext(void) {
  AIOBJ *res;
  char m;

  res = 0;
  m = 0;
  if (gm_QueryCursor == 0)
    return 0;
  if (gm_QueryFirst != 0) {
    gm_QueryFirst = 0;
    if (gm_QueryChildren != 0 && gm_QueryCursor->list != 0)
      f3gmt_QueryChildStack[gm_QueryDepth_gxu7++] = gm_QueryCursor->list;
  }
  while (gm_QueryScanned < f3gm_ObjectCount) {
    if (gm_QueryCursor == 0 || m)
      break;
    while (gm_QueryCursor->type == 0)
      gm_QueryCursor++;
    if (gm_QueryStopFirst != 0)
      m = 1;
    if (gm_QueryType != 0x7fff) {
      if (gm_QueryCursor->type == gm_QueryType)
        m = 1;
      else {
        m = 0;
        goto next;
      }
    }
    if (gm_QueryOwner != -1) {
      if (gm_QueryCursor->objId == gm_QueryOwner)
        m = 1;
      else {
        m = 0;
        goto next;
      }
    }
    if (gm_QueryOwnerNo != 0xffff) {
      if (gm_ObjectOwnerNo(gm_QueryCursor) == gm_QueryOwnerNo)
        m = 1;
      else {
        m = 0;
        goto next;
      }
    }
    if (gm_QueryKind != 0xff)
      m = ai_Goods[gm_QueryCursor->type].type == (signed char)gm_QueryKind;
  next:
    if (gm_QueryScanAll != 0) {
      if (m)
        res = gm_QueryCursor;
      gm_QueryCursor++;
      gm_QueryScanned++;
    } else {
      if (m)
        res = gm_QueryCursor;
      gm_QueryCursor = gm_QueryCursor->next;
      if (gm_QueryCursor != 0) {
        if (gm_QueryCursor->list != 0 && gm_QueryChildren != 0)
          f3gmt_QueryChildStack[gm_QueryDepth_gxu7++] = gm_QueryCursor->list;
      } else if (gm_QueryChildren != 0 && gm_QueryDepth_gxu7 != 0) {
        gm_QueryCursor = f3gmt_QueryChildStack[--gm_QueryDepth_gxu7];
        if (gm_QueryCursor->list != 0)
          f3gmt_QueryChildStack[gm_QueryDepth_gxu7++] = gm_QueryCursor->list;
      }
    }
  }
  return res;
}
/* server:0x10014d10, starts an object query over the list (or, with the flag 7, over the whole instance table) and returns the first match (gm_QueryNext): n criteria follow as (kind, value) pairs: kind 0 = prototype, 1 = owner id, 3 = the owner's character number (gm_ObjectOwnerNo), 4 = the prototype kind (each with a value), 5 = stop at the first match, 6 = descend into the children, 7 = scan the whole table (without value). Not set criteria match everything; 0 without the goods table or a list, and for 6 together with 7. Used as gm_Query (list, 2, 6, 0, 0x115) .. all over the exe */
struct AIOBJ *gm_Query(void *list, int n, ...) {
  va_list ap;
  char scan, kids;
  int i;

  if (ai_Goods == 0)
    return 0;
  gm_QueryType = 0x7fff;
  gm_QueryOwner = -1;
  gm_QueryOwnerNo = 0xffff;
  gm_QueryKind = 0xff;
  gm_QueryStopFirst = 0;
  scan = 0;
  gm_QueryScanAll = scan;
  kids = 0;
  gm_QueryChildren = kids;
  gm_QueryFirst = 1;
  gm_QueryScanned = 0;
  gm_QueryDepth_gxu7 = 0;
  if (n > 0) {
    va_start(ap, n);
    for (i = n; i > 0; i--) {
      switch ((unsigned char)va_arg(ap, int)) {
      case 0:
        gm_QueryType = (unsigned short)va_arg(ap, int);
        break;
      case 1:
        gm_QueryOwner = va_arg(ap, int);
        break;
      case 3:
        gm_QueryOwnerNo = (unsigned short)va_arg(ap, int);
        break;
      case 4:
        gm_QueryKind = (unsigned char)va_arg(ap, int);
        break;
      case 5:
        gm_QueryStopFirst = 1;
        break;
      case 6:
        kids = 1;
        break;
      case 7:
        scan = 1;
        break;
      }
    }
    va_end(ap);
    gm_QueryScanAll = scan;
    gm_QueryChildren = kids;
  }
  if (scan != 0) {
    if (kids != 0)
      return 0;
    list = ai_Objects;
  } else if (list == 0)
    return 0;
  gm_QueryCursor = list;
  return gm_QueryNext();
}

extern float gm_DayStartHours[];
extern float gm_DayEndHours[];
extern GMDISEASE gm_Diseases[10];
extern G7GRP gm_BuildingItemGroups[37];
extern unsigned char gm_BQType;
extern int gm_BQId;
extern unsigned short gm_BQMaster;
extern unsigned short gm_BQOwner;
extern unsigned char gm_BQClass;
/* ---- layout 2026-10-23: the value / price helpers 0x5085b0 .. 0x509ee0 (ROUGH drafts) ---- */
extern int gm_CurrencyRates[16]; /* 0x61a9a0 */
extern int ai_NextCharNumber;
extern int ai_NextPlayerNumber;
extern char *gm_BQName;
extern char gm_BQStopFirst;
extern char gm_BQFirstCall;
extern int gm_BQTested;
extern char gm_QueryFirst;
extern char gm_QueryScanAll;
extern char gm_QueryChildren;
extern char gm_QueryStopFirst;
/* 0x500190 */

extern unsigned short gm_BQMaster, gm_BQOwner; /* 0x61a674 / 0x61a676 */
extern char gm_BQStopFirst,
    gm_BQFirstCall; /* 0x6f1bd4, 0x6f1bd5, stop at the first, first call */
extern AIBLD *gm_BQCursor;
void rt_FreePoints(struct RTPOINT *p); /* 0x4bd9e0 */
/* 0x500190 */

extern int gm_QueryUnreadBss; /* server:0x10032050 */

/* removed by /OPT:REF: a reader of gm_QueryUnreadBss (server:0x10032050, an unread int among gm_Query's state between
   gm_QueryStopFirst and gm_BQCursor: data of a function the link removed). What it did is not in the image: the name
   and body (a reset of the query state) are ours, the minimum the evidence asks for. Its size is evidence too: see
   gm_SrvCountKinds (src/srv/f3gm.c) */

void gm_QueryReset(char all, char children) {
  gm_QueryFirst = 1;
  gm_QueryScanned = 0;
  gm_QueryScanAll = all;
  gm_QueryChildren = children;
  gm_QueryUnreadBss = all ? -1 : children * 4;
}

/* server:0x10014e40, the first free record (prototype 0) of the object instance table ai_Objects (0x5008 records of 0x43 bytes), 0 when it is full */

AIOBJ *gm_FindFreeObject(void) {
  int i;
  AIOBJ *p, *res;

  res = 0;
  i = 0;
  p = ai_Objects;
  while (res == 0 && i < 0x5008) {
    if (p->type != 0) {
      i++;
      p++;
    } else
      res = p;
  }
  return res;
}
/* server:0x10014e70, removes the object instance with the prototype id from the singly linked list whose head pointer is *list (the next pointer sits at +0x3f of each node): frees its extra part (0x500140 of the pointer at +0x14), the node itself (0x500080), relinks, marks the record free and decrements the count 0x6f1bdc. Returns 0, -1 for an empty list, -2 when not found */

int gm_RemoveObject(AIOBJ **list, unsigned id) {
  AIOBJ *prev, *cur;
  int n;

  prev = 0;
  if (list == 0)
    return -1;
  if (*list == 0)
    return -1;
  n = 0;
  cur = *list;
  do {
    if (cur->type == id) {
      if (cur->list != 0)
        gm_FreeList(&cur->list);
      gm_FreeObjectExtra(cur);
      if (n == 0)
        *list = cur->next;
      else
        prev->next = cur->next;
      cur->type = 0;
      f3gm_ObjectCount--;
      return 0;
    }
    n++;
    prev = cur;
    cur = cur->next;
  } while (cur != 0);
  return -2;
}
/* server:0x10014f00, the server's compiles to a bare ret: it holds no routes, its test of an object instance of the
   prototype kind 0x1d is left without the rt_FreePoints of src/f3gmt.c's. An empty body would not do: cl drops the
   calls of gm_RemoveOwned / gm_FreeList to an empty function defined before them, the original's call it */

void gm_FreeObjectExtra(AIOBJ *obj) {
  if (ai_Goods[obj->type].type == 0x1d && obj->route != 0) {
  }
}
/* server:0x10014f10, removes the object instance whose own id (objId, +2) is id from the singly linked list *list (the next pointer sits at +0x3f of each node): like 0x4ffff0 but compared by objId instead of the prototype id; frees the node's extra list and part, relinks, marks the record free and decrements the count 0x6f1bdc. Returns 0, -1 for an empty list, -2 when not found */

int gm_RemoveOwned(AIOBJ **list, int id) {
  AIOBJ *prev, *cur;
  int n;

  prev = 0;
  if (*list == 0)
    return -1;
  n = 0;
  cur = *list;
  do {
    if (cur->objId == id) {
      if (cur->list != 0)
        gm_FreeList(&cur->list);
      gm_FreeObjectExtra(cur);
      if (n == 0)
        *list = cur->next;
      else
        prev->next = cur->next;
      cur->type = 0;
      f3gm_ObjectCount--;
      return 0;
    }
    n++;
    prev = cur;
    cur = cur->next;
  } while (cur != 0);
  return -2;
}
/* server:0x10014f90, frees a whole list of object instances (and, recursively, the lists they hold at +0x14): walks the next pointers from *list */

int gm_FreeList(AIOBJ **list) {
  AIOBJ *o;

  if (list != 0) {
    o = *list;
    if (o == 0)
      return -1;
    do {
      *list = o->next;
      if (o->list != 0)
        gm_FreeList(&o->list);
      gm_FreeObjectExtra(o);
      o = *list;
    } while (o != 0);
  }
  return 0;
}
/* server:0x10014fe0, creates an object instance of the prototype proto with the amount n in the list of the holder id (a building, an object or a character, gm_FindById): takes a free record (gm_FindFreeObject) and appends it to the holder's list (AIBLD.objList, AIOBJ.list or the character's list at +0x178), fills it (the prototype, a new object id ai_NextObjectId, the holder id, the holder's own id, the amount, fill 100) and counts it (f3gm_ObjectCount); a few prototypes get their own start values (0xb8, 300, 0x12d, 0x15e / 0x160, 0x174 / 0x176, 0x24b / 0x256 / 0x266), the goods kinds 0x17 / 0x20 / 0x25 clear +0x1c, and the three carts 0x134 / 0x135 / 0x136 get the id of their building, a load object (prototype 0x1dd), a model (a cart man or the horse, ch_Create at the building's "dummy_TRANSPORTER") pulling the cart object ob_KARREN_klein / _mittel / _GROSS (textured by the owner character's v054). Returns the instance, 0 on failure */
AIOBJ *gm_CreateObject(int id, int proto, int n) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ *last;
  AIOBJ *r;
  AIOBJ **list;
  char *pr;
  char buf[1024];
  D3VECTOR4 pos;
  D3VECTOR rot;
  AIOBJ *it;
  AIOBJ *load;
  AIBLD *home;
  int scene, saved, holder;
  D3OBJECT *dummy;
  D3OBJECT *cart;
  CHARACTER *model;
  AICHAR *owner;
  char *name;
  unsigned char set;
  int found;

  int pick;

  o = 0;
  b = 0;
  c = 0;
  last = 0;
  r = 0;
  if (ai_Goods == 0 || id == -1 || gm_FindById(&b, &o, &c, id) == 0)
    return 0;
  if (b != 0)
    list = &b->objList;
  else if (o != 0)
    list = &o->list;
  else if (c != 0)
    list = &c->inventory;
  else
    return 0;
  if (list != 0) {
    if (*list != 0) {
      for (it = *list; it != 0; it = it->next)
        last = it;
      r = gm_FindFreeObject();
      if (r == 0)
        return 0;
      last->next = r;
    } else {
      r = gm_FindFreeObject();
      if (r == 0)
        return 0;
      *list = r;
    }
  }
  pr = (char *)(&ai_Goods[proto]);
  r->type = (unsigned short)proto;
  sprintf(buf, "----->ObjID= %i ObjProt= %i", ai_NextObjectId, proto & 0xffff);
  r->objId = ai_NextObjectId;
  ai_NextObjectId++;
  if (b != 0)
    r->holderId = b->id;
  else if (o != 0)
    r->holderId = o->holderId;
  else if (c != 0)
    r->holderId = c->netId;
  r->ownerId = id;
  r->count = n;
  r->fill = 100;
  r->flags13 = 0;
  r->list = 0;
  r->next = 0;
  f3gm_ObjectCount++;
  memset(&r->kindData, 0, 0x1f);
  switch (proto) {
  case ob_DUNKLE_ECKE:
    r->recs[0] = -1;
    r->recs[1] = -1;
    r->recs[2] = -1;
    r->cornerYear = ai_Time_rec.year - 1;
    break;
  case ob_STAMMTISCH:
    r->seats[0] = -1;
    r->seats[1] = -1;
    r->seats[2] = -1;
    r->seats[3] = -1;
    break;
  case ob_GEFANGENENLITERATUR:
    r->lvl1c = 6;
    break;
  case ob_KARREN:
  case ob_KARREN_MITTEL:
  case ob_KARREN_GROSS:
    if (b != 0)
      r->holderId = ai_Chars[b->owner].netId;
    else if (o != 0)
      r->holderId = gm_ObjectBuildingOwner(o)->netId;
    else if (c != 0)
      r->holderId = c->netId;
    holder = id;
    found = gm_FindById(&b, &o, &c, holder);
    while (found != 0 && b == 0) {
      if (o != 0)
        holder = o->ownerId;
      found = gm_FindById(&b, &o, &c, holder);
    }
    r->escort = 0;
    r->patrolLevel = 2;
    if (b != 0)
      r->bldId = b->id;
    else
      r->bldId = -1;
    load = gm_CreateObject(r->objId, ob_LAGERFLAECHE_TRANSPORT, 1);
    load->count = r->type - 0x133;
    load->lvl1c = (unsigned char)r->type - 0x33; /* the server keeps no carts */
    break;
  case ob_PISTOLE:
  case ob_ARMBRUST:
    r->usesLeft = 0xf;
    break;
  case ob_BOMBE:
  case ob_TOPFGRANATE:
    r->usesLeft = 6;
    break;
  case ob_ALCHIMISTENKAMMER:
  case ob_KANONENTURM:
  case ob_GEHEIMKABINETT:
    r->lab.broken = 0;
    r->lab.repair = 0;
    break;
  }
  if (*pr == 0x17 || *pr == ' ' || *pr == '%')
    r->reserve = 0;
  return r;
}
/* server:0x100154f0, adds the amount n of the object prototype proto to the owner id (a building / object / character found by 0x4fea50): an existing instance gets +n (+0xe), else 0x500190 creates one; an unknown owner writes the message "gm_AddObjekt(): Parent not found. ObjProt:%i Menge:%i" (the buffer is not shown). Returns the instance or 0 */

int gm_AddObjekt(int id, int proto, int n) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ **list;
  AIOBJ *r;
  char buf[512];

  if (proto == 0)
    return 0;
  if (gm_FindById(&b, &o, &c, id) == 0) {
    sprintf(buf, "gm_AddObjekt(): Parent not found. ObjProt:%i Menge:%i", proto,
            n);
    return 0;
  }
  if (b != 0)
    list = &b->objList;
  else if (o != 0)
    list = &o->list;
  else if (c != 0)
    list = &c->inventory;
  else
    return 0;
  r = gm_Query(*list, 1, 0, proto);
  if (r == 0)
    return (int)gm_CreateObject(id, proto, n);
  r->count += n;
  return (int)r;
}
/* server:0x100155c0, takes the amount n of the prototype proto from the owner id: 1 when it had enough (the instance is removed when it drops to 0 or below), else 0 */

int gm_TakeObjekt(int id, int proto, int n) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ **list;
  AIOBJ *r;

  if (gm_FindById(&b, &o, &c, id) == 0)
    return 0;
  if (b != 0)
    list = &b->objList;
  else if (o != 0)
    list = &o->list;
  else if (c != 0)
    list = &c->inventory;
  else
    return 0;
  r = gm_Query(*list, 1, 0, proto);
  if (r == 0 || r->count < n)
    return 0;
  r->count -= n;
  if (r->count <= 0)
    gm_RemoveObject(list, proto);
  return 1;
}
/* server:0x10015660, like 0x500a40 but creates a missing instance with 0 first and removes it when the amount is exactly 0 (a negative stock is possible) */

int gm_AddNegative(int id, int proto, int n) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ **list;
  AIOBJ *r;

  if (gm_FindById(&b, &o, &c, id) == 0)
    return 0;
  if (b != 0)
    list = &b->objList;
  else if (o != 0)
    list = &o->list;
  else if (c != 0)
    list = &c->inventory;
  else
    return 0;
  r = gm_Query(*list, 1, 0, proto);
  if (r == 0) {
    r = gm_CreateObject(id, proto, 1);
    r->count = 0;
  }
  r->count -= n;
  if (r->count == 0)
    gm_RemoveObject(list, proto);
  return 1;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x500ec0): the market object of the town market building (0x6f1bc5's market 0x6f1bc8) that holds the goods id: looks through its objects 0x92 .. 0x97 / 0x2db for one with the goods id (query (2, 6, 0, id)) and returns its 0x116 object, 0 when none */

AIOBJ *gm_FindMarketObject(int id) {
  AIOBJ *l[8];
  AIOBJ *o;
  int i;

  if (ai_MarketBuilding != 0) {
    l[0] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_TISCHLER_SCHMIEDE);
    l[1] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_STEINMETZ_WIRT);
    l[2] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_PARFUM_KRAEUTER);
    l[3] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_ROHSTOFFE);
    l[4] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_IMPORTEUR);
    l[5] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_KIRCHE);
    l[6] = gm_Query(ai_MarketBuilding->objList, 1, 0, ob_MARKTSTAND_OKKULT);
    l[7] = 0;
    for (i = 0; l[i] != 0; i++) {
      if (gm_Query(l[i]->list, 2, 6, 0, id) != 0)
        return gm_Query(l[i]->list, 1, 0, ob_LAGERFLAECHE_ALLGEMEIN);
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x501000): the building of the type 0x47 (group (1, 0, 0x47)) whose int at +0x65 is the player p, 0 when none */

AIBLD *gm_FindPlayerBuilding(int p) {
  AIBLD *b;

  b = gm_BuildQuery(1, 0, gb_KONTOR);
  while (b != 0) {
    if (b->playerSlot == p)
      return b;
    b = gm_BuildNext();
  }
  return 0;
}


/* server:0x10015710, the next building of the query gm_BuildQuery (0x501190) started: walks the cursor gm_BQCursor over the used records of ai_lpBuildings and returns the first that matches every set criterion (type, id, master, owner, the class of its type; gm_BQStopFirst takes any); 0 when the table ends (the cursor is cleared) or more than 0x100 records were tested */

struct AIBLD *gm_BuildNext(void) {
  char m;
  AIBLD *end;

  m = 0;
  end = ai_lpBuildings + 0x100;
  if (ai_BTypesPtr == 0)
    return 0;
  if (gm_BQTested > 0x100)
    return 0;
  if (gm_BQFirstCall) {
    gm_BQFirstCall = 0;
    while (gm_BQCursor < end && gm_BQCursor->type == 0)
      gm_BQCursor++;
  } else {
    do
      gm_BQCursor++;
    while (gm_BQCursor < end && gm_BQCursor->type == 0);
  }
  /* @original end computed again after the walks (no code: VC6 reuses the value); the statement keeps the
     first-call walk's exit jumping to the shared end check instead of threading it into a return-0 copy */
  end = ai_lpBuildings + 0x100;
  if (gm_BQCursor >= end)
    return 0;
  for (;;) {
    if (gm_BQStopFirst)
      m = 1;
    /* @original: each criterion's mismatch jumps to one m = 0 block that VC6 lays out after the
       returns; the original reached it from every test as the else of the match (goto no) */
    if (gm_BQType == 0xff || gm_BQCursor->type == gm_BQType) {
      if (gm_BQType != 0xff)
        m = 1;
      if (gm_BQId != -1) {
        if (gm_BQCursor->id == gm_BQId)
          m = 1;
        else
          goto no;
      }
      if (gm_BQMaster != 0x7fff) {
        if (gm_BQCursor->masterId == gm_BQMaster)
          m = 1;
        else
          goto no;
      }
      if (gm_BQOwner != 0x7fff) {
        if (gm_BQCursor->owner == gm_BQOwner)
          m = 1;
        else
          goto no;
      }
      if (gm_BQClass != 0xff)
        m = ai_BTypesPtr[gm_BQCursor->type].kind == gm_BQClass;
    } else {
    no:
      m = 0;
    }
    gm_BQTested++;
    if (!m) {
      do
        gm_BQCursor++;
      while (gm_BQCursor < end && gm_BQCursor->type == 0);
    }
    if (gm_BQCursor >= end) {
      if (!m)
        gm_BQCursor = 0;
      break;
    }
    if (m)
      break;
  }
  return gm_BQCursor;
}
/* server:0x10015870, starts a building query and returns its first match (gm_BuildNext): resets the criteria, then reads n (kind, value) pairs: 0 the type, 1 the id, 2 a name (copied to gm_BQName, never tested), 3 the master id, 4 the owner, 5 the class of the type, 6 stop at the first (no value); the cursor starts at ai_lpBuildings. Used all over the exe (gm_BuildQuery(1, 5, 10) ..) */

struct AIBLD *gm_BuildQuery(int n, ...) {
  va_list ap;
  int i;

  if (ai_BTypesPtr == 0)
    return 0;
  gm_BQType = 0xff;
  gm_BQId = -1;
  gm_BQName = 0;
  gm_BQMaster = 0x7fff;
  gm_BQClass = 0xff;
  gm_BQOwner = 0x7fff;
  gm_BQFirstCall = 1;
  gm_BQTested = 0;
  gm_BQStopFirst = 0;
  if (n > 0) {
    va_start(ap, n);
    for (i = n; i != 0; i--) {
      switch ((unsigned char)va_arg(ap, int)) {
      case 0:
        gm_BQType = (unsigned char)va_arg(ap, int);
        break;
      case 1:
        gm_BQId = va_arg(ap, int);
        break;
      case 2:
        strcpy(gm_BQName, va_arg(ap, char *));
        break;
      case 3:
        gm_BQMaster = (unsigned short)va_arg(ap, int);
        break;
      case 4:
        gm_BQOwner = (unsigned short)va_arg(ap, int);
        break;
      case 5:
        gm_BQClass = (unsigned char)va_arg(ap, int);
        break;
      case 6:
        gm_BQStopFirst = 1;
        break;
      }
    }
    va_end(ap);
  }
  gm_BQCursor = ai_lpBuildings;
  return gm_BuildNext();
}
/* server:0x10015990, the first free record of the building table (0x100 records of 0xa9 bytes), 0 when it is full */

AIBLD *gm_FindFreeBuilding(void) {
  AIBLD *end, *b;

  end = ai_lpBuildings + 0x100;
  for (b = ai_lpBuildings; b < end; b++) {
    if (b->type == 0)
      break;
  }
  if (b >= end)
    return 0;
  return b;
}
/* server:0x100159c0, frees the building b: a player's building (its owner a character of kind 6) frees its production setting (ai_FreeProdSetting); by type, 0x1e frees its plant records, 0x48 .. 0x4a its graveyard record, 0x4b .. 0x4d its heap block; every character living or working in it loses it, its object list is freed and the type set to 0 (free). Returns 0, -1 for no building, -2 for one already free */

int gm_FreeBuilding(AIBLD *b) {
  int i;

  if (b == 0)
    return -1;
  if (b->type == 0)
    return -2;
  switch (b->type) {
  case gb_WALDSTUECK:
    if (b->plants != 0) {
      mem_Free(b->plants);
      b->plants = 0;
    }
    b->plants = 0;
    break;
  case gb_TOTENFELD:
  case gb_GOTTESACKER:
  case gb_FRIEDHOF:
    gv_FreeGraveyard((int *)b->yard);
    b->yard = 0;
    break;
  case gb_DOMIZIL:
  case gb_BURG:
  case gb_SCHLOSS:
    mem_Free(b->ahm);
    b->ahm = 0;
    break;
  }
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].bld2 == b)
      ai_Chars[i].bld2 = 0;
    if (ai_Chars[i].bld == b)
      ai_Chars[i].bld = 0;
  }
  if (b->objList != 0)
    gm_FreeList(&b->objList);
  b->type = 0;
  return 0;
}

/* server:0x10015ab0, stocks a new building b with the objects its building kind needs (gm_BuildingItemGroups: the kind byte and ten object prototypes): the container object 0xff (query (2, 6, 0, 0xff), created by gm_CreateObject when missing) gets each listed object with the amount 2 when it has none */
void gm_StockBuildingObjects(AIBLD *b) {
  AIOBJ *o;
  int i, k;

  for (i = 0; i < 37; i++) {
    if (b->type == gm_BuildingItemGroups[i].key) {
      o = gm_Query(b->objList, 2, 6, 0, ob_POTENTIAL);
      if (o != 0 || (o = gm_CreateObject(b->id, ob_POTENTIAL, 1)) != 0) {
        for (k = 0; k < 10; k++) {
          if (gm_BuildingItemGroups[i].items[k] != 0 &&
              gm_Query(o->list, 1, 0, gm_BuildingItemGroups[i].items[k]) == 0)
            gm_CreateObject(o->objId, gm_BuildingItemGroups[i].items[k], 2);
        }
      }
    }
  }
}
/* server:0x10015b60, sets the capacities of the objects of building b from its kind record (bytes +0x23d / +0x23e / +0x23f): the object 0x2a gets cap[0] = the first, cap[1] = the second (each at least 2), or cap[0] = the third when the first two are 0; the object 0x116 gets the third in cap[0] in that case */

void gm_SetCapacities(AIBLD *b) {
  AIBTYPE *k;
  AIOBJ *o;

  k = &ai_BTypesPtr[b->type];
  o = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE, 6);
  if (o != 0) {
    if (k->roomCap0 == 0 && k->roomCap1 == 0 && k->roomCapOnly != 0) {
      o->cap[0] = k->roomCapOnly;
    } else {
      o->cap[0] = k->roomCap0 < 2 ? 2 : k->roomCap0;
      o->cap[1] = k->roomCap1 < 2 ? 2 : k->roomCap1;
    }
  }
  o = gm_Query(b->objList, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6);
  if (o != 0 && k->roomCap0 == 0 && k->roomCap1 == 0 && k->roomCapOnly != 0)
    o->cap[0] = k->roomCapOnly;
}

/* server:0x10015c30, creates a building of the kind k for the owner own (a character slot, 0xffff none) in the next free instance (gm_FindFreeBuilding): a new id (ai_NextObjectId), the owner and master words, the start values (budget 0x7d00, wage rate 100, level 100, price factor 1.0, no smoke effect), a player's production setting (ai_ProdSetting), a name picked at random from the up to 12 names of its kind that no building has yet (the kind's own name when none is free; "Building name too long: %s" is the unused error text), the objects of its prototype (the rooms of the kinds 2 / 6 by gm_AllocRaum, the others while no room came before), its main room and the per-kind extras: the creation time and the owner's netId for the kinds 4 .. 7, -1 for 0xb .. 0xd, 10 / 3 / 5 for 0xe .. 0x10, the object 0x1b5 for 0x14 .. 0x16, the "f3_gm:PlantMap" of 0x1e, the price factor 0.8 of 0x1e .. 0x20, the graveyard of 0x48 .. 0x4a, the "AHM_INFO" block of 0x4b .. 0x4d; then the capacities and the kind's stock (gm_SetCapacities, gm_StockBuildingObjects). Returns the building, 0 when there are no tables or no free instance */
AIBLD *gm_CreateBuilding(unsigned char k, unsigned short own) {
  AIBLD *b;
  AIBTYPE *base;
  AIBTYPE *bt;
  AHMREC *info;
  char buf[0x400];
  int i, any, id;
  AIGOOD *g;
  unsigned short u;
  AIOBJ *s;
  AIOBJ *o;

  base = ai_BTypesPtr;
  if (base == 0)
    return 0;
  any = 0;
  b = gm_FindFreeBuilding();
  if (b == 0)
    return 0;
  bt = base + k;
  b->type = k;
  sprintf(buf, "----->GebID= %i GebProt= %i", ai_NextObjectId, k);
  b->id = ai_NextObjectId;
  ai_NextObjectId++;
  b->masterId = own;
  b->owner = own;
  b->mainRoom = 0;
  b->saved2b = 0;
  b->saved2f = 0;
  b->objList = 0;
  b->object = 0;
  b->travel30 = 0;
  b->budget = 0x7d00;
  b->wageRate = 100;
  b->workRate = 2;
  b->priceRate = 100;
  b->priceFactor = 1.0f;
  b->level = 100;
  b->smokeEffect = -1;
  memset(&b->workSet, 0, sizeof(b->workSet));
  b->workSet.target = -1;
  b->workSet.flags |= 1;
  AI_ZERO(b->kindData, 0x30);
  for (i = 0; i < 0x40; i++) {
    u = bt->objs[i];
    if (u == 0)
      break;
    if (u != 0xffff) {
      id = u & 0x7fff;
      g = (&ai_Goods[id]);
      /* @original: two arms (cross-jumped later): with the 0x1e case's own stores
         below they give 100 basic blocks, so VC6 runs the bulk split in regions
         (any in edi, the zero in ebx and the objs pointer in n's slot) */
      if (g->type == 2)
        any = 1;
      else if (g->type == 6)
        any = 1;
      if (u & 0x8000) {
        if (g->type == 2 || g->type == 6) {
          any = 1;
          gm_AllocRaum(b, id);
        } else if (any == 0)
          gm_CreateObject(b->id, id, 1);
      }
    }
  }
  s = gm_Query(b->objList, 1, 4, 2);
  while (s != 0) {
    if (s->type != ob_AUSSEN_RAUM) {
      b->mainRoom = s->type;
      break;
    }
    s = gm_QueryNext();
  }
  s = gm_GetGebaeudeHauptraum(b);
  if (s != 0)
    b->mainRoom = s->type;
  if (gm_IsHomeType(b) != 0)
    b->travel30 = 0x1388;
  switch (k) {
  case gb_HAUS:
  case gb_BUERGERHAUS:
  case gb_VILLA:
  case gb_PALAZZO:
    b->created = ai_Time_rec;
    if (own != 0xffff)
      b->ownerNetId = ai_Chars[own].netId;
    else
      b->ownerNetId = -1;
    break;
  case gb_KIRCHE:
  case gb_DOM:
  case gb_KATHEDRALE:
    o = gm_CreateObject(b->id, ob_THEMA_PREDIGT, 1);
    if (o != 0) {
      o->sermon.enabled = 0;
      o->sermon.text1 = -1;
      o->sermon.text2 = -1;
      o->sermon.priest = -1;
    }
    break;
  case gb_KONTOR:
    b->travel30 = 0x13880;
    break;
  case gb_WALDSTUECK:
    b->plants = (struct G15PLANT *)mem_Alloc(0x40 * sizeof(G15PLANT), "f3_gm:PlantMap");
    for (i = 0; i < 0x40; i++) {
      b->plants[i].state = -1;
      b->plants[i].obj = 0;
    }
    b->travel30 = 100;
    b->priceFactor = 0.8f;
    break;
  case gb_STEINBRUCH:
  case gb_MINE:
    b->travel30 = 100;
    b->priceFactor = 0.8f;
    break;
  case gb_SCHAENKE:
  case gb_WIRTSHAUS:
  case gb_GASTHAUS:
    b->inn.takings = 0;
    b->inn.guests = 0;
    b->inn.served = 0;
    b->inn.lastTakings = 0;
    break;
  case gb_SCHMUGGLERLOCH:
  case gb_UNTERSCHLUPF:
  case gb_DIEBESGILDE:
    b->hostage = -1;
    break;
  case gb_WECHSELSTUBE:
  case gb_GELDLEIHE:
  case gb_BANKHAUS:
    b->interest = 10;
    b->messengerFee = 3;
    b->exchangeFee = 5;
    break;
  case gb_TOTENFELD:
  case gb_GOTTESACKER:
  case gb_FRIEDHOF:
    b->yard = gv_AllocGraveyard(b);
    gv_BuryNewDead(b, 3);
    break;
  case gb_DOMIZIL:
  case gb_BURG:
  case gb_SCHLOSS:
    info = mem_Alloc(sizeof(AHMREC), "AHM_INFO");
    b->ahm = info;
    info->id = -1;
  }
  if (b->type == gb_RATHAUS)
    b->mainRoom = ob_RATHAUS_HALLE;
  gm_SetCapacities(b);
  gm_BuildingClass(b->type);
  gm_StockBuildingObjects(b);
  return b;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x501b50): the main object of the building b, chosen by its building class (gm_BuildingClass): the classes 1 / 7 / 8 look by kind for the object 0x205 (kind 0x1d), 0x12e (0x16), 0x54 (4) or 0xfd (0x1f); class 4 takes the object 0xf7, a home (gm_IsHomeType) the 0xfd; otherwise (or when that object is missing) the first room of the kind's prototype list (an object of goods class 2 other than 0xfd). Returns the object, 0 when there is none */
AIOBJ *gm_BuildingMainObject(AIBLD *b) {
  AIBTYPE *bt;
  AIGOOD *g;
  AIOBJ *o;
  int cls, i;
  unsigned id;

  o = 0;
  cls = gm_BuildingClass(b->type);
  bt = &ai_BTypesPtr[b->type];
  if (cls != 1 && cls != 7 && cls != 8) {
    if (cls == 4)
      o = gm_Query(b->objList, 1, 0, ob_KIRCHE_SCRIPTORIUM);
    else if (gm_IsHomeType(b) != 0)
      o = gm_Query(b->objList, 1, 0, ob_AUSSEN_RAUM);
    else {
      for (i = 0; i < 0x40; i++) {
        if (bt->objs[i] != 0xffff) {
          id = bt->objs[i] & 0x7fff;
          g = (&ai_Goods[id]);
          if (g->type == 2 && id != 0xfd)
            return gm_Query(b->objList, 1, 0, id);
        }
      }
    }
  } else {
    if (bt->kind == gt_FRIEDHOF)
      o = gm_Query(b->objList, 1, 0, ob_FRIEDHOFSKAPELLE);
    else if (bt->kind == gt_WIRTSHAUS)
      o = gm_Query(b->objList, 1, 0, ob_WIRTSHAUS_KELLER);
    else if (bt->kind == gt_DIEBESGILDE)
      o = gm_Query(b->objList, 1, 0, ob_DIEBESGILDE_AUFENTHALTSRAUM);
    else if (bt->kind == gt_ZIGEUNERLAGER)
      o = gm_Query(b->objList, 1, 0, ob_AUSSEN_RAUM);
    if (o == 0) {
      for (i = 0; i < 0x40; i++) {
        if (bt->objs[i] != 0xffff) {
          id = bt->objs[i] & 0x7fff;
          g = (&ai_Goods[id]);
          if (g->type == 2 && id != 0xfd)
            return gm_Query(b->objList, 1, 0, id);
        }
      }
    }
  }
  return o;
}


/* server:0x10016040, the main room of the building b ("gm_GetGebaeudeHauptraum", ai.c's error texts): the object 0xfd of a home (gm_IsHomeType), the 0x54 of a kind-type 4 building, else the first object of the goods class 2 in its list that is not the 0xfd; 0 when there is none */

AIOBJ *gm_GetGebaeudeHauptraum(AIBLD *b) {
  unsigned char *k;
  AIOBJ *o;

  gm_BuildingClass(b->type);
  k = (unsigned char *)ai_BTypesPtr + b->type * 0x24d;
  if (gm_IsHomeType(b) != 0)
    return gm_Query(b->objList, 1, 0, ob_AUSSEN_RAUM);
  if (*k == 4)
    return gm_Query(b->objList, 1, 0, ob_DIEBESGILDE_AUFENTHALTSRAUM);
  o = gm_Query(b->objList, 1, 4, 2);
  while (o != 0 && o->type == ob_AUSSEN_RAUM)
    o = gm_QueryNext();
  return o;
}
/* server:0x100160e0, the class of a building kind (the type byte of the kind record): 3 for 1 / 3 / 6 / 0xf, 6 for 2 / 0x1e, 8 for 4 / 5 / 9, 4 for 7, 1 for 8 / 0xe / 0x12 / 0x14 .. 0x16 / 0x1d / 0x1f / 0x20, 2 for 0xb .. 0xd, 7 for 0x13, 5 for 0x17 .. 0x1a, 9 for 0x21, else 0 */

int gm_BuildingClass(int kind) {
  switch (ai_BTypesPtr[kind].kind) {
  case gt_WALDSTUECK:
  case gt_STEINBRUCH:
  case gt_MINE:
    return 2;
  case gt_STADTWACHE:
    return 7;
  case gt_DIEBESGILDE:
  case gt_GELDLEIHE:
  case gt_LAGERHAUS:
    return 8;
  case gt_KRAEUTERLADEN:
  case gt_PARFUMERIE:
  case gt_SCHMIEDE:
  case gt_STEINMETZ:
  case gt_TISCHLER:
  case gt_WIRTSHAUS:
  case gt_FRIEDHOF:
  case gt_ZIGEUNERLAGER:
  case gt_SCHNEIDEREI:
    return 1;
  case gt_PERSONALWOHNUNG:
  case gt_BRUNNEN:
  case gt_GEFAENGNIS:
  case gt_RATHAUS:
    return 3;
  case gt_KIRCHE:
    return 4;
  case gt_ZUNFTHAUS_PARFUMEURE:
  case gt_ZUNFTHAUS_SCHMIEDE:
  case gt_ZUNFTHAUS_STEINMETZ:
  case gt_ZUNFTHAUS_TISCHLER:
    return 5;
  case gt_WOHNUNG:
  case gt_DOMIZIL:
    return 6;
  case gt_STATUE:
    return 9;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x501f60): the building of the kind kind nearest to the building b (by the scene positions of their objects) among those without an owner, as gm_NearestBuilding (0x501e40) but owner 0xffff only: of the query (1, 6), not a home (gm_IsHomeType), not of type 10 (gm_IsType10), with a scene object, not b itself. Returns it, 0 when there is none */

AIBLD *gm_NearestFreeBuilding(AIBLD *p, unsigned kind) {
  AIBLD *b = p;
  float best, d, dx, dy, dz;
  AIBLD *r, *q;
  struct D3OBJECT *o;

  best = 1e+08f;
  r = 0;
  q = gm_BuildQuery(1, 6);
  while (q != 0) {
    if (gm_IsHomeType(q) == 0 && gm_IsType10(q) == 0 && (o = q->object) != 0 &&
        q != b && q->type == kind && q->owner == 0xffff) {
      dx = o->pos.x - b->object->pos.x;
      dy = o->pos.y - b->object->pos.y;
      dz = o->pos.z - b->object->pos.z;
      d = (float)sqrt(dx * dx + dy * dy + dz * dz);
      if (d < best) {
        r = q;
        best = d;
      }
    }
    q = gm_BuildNext();
  }
  return r;
}


/* server:0x100161a0, the building with the id (+1) in the building table, 0 when none */

struct AIBLD *gm_FindBuildingById(int id) {
  int i;
  AIBLD *p;

  i = 0;
  p = ai_lpBuildings;
  while (p->type == 0 || p->id != id) {
    i++;
    p++;
    if (i >= 0x100)
      return 0;
  }
  return &ai_lpBuildings[i];
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x502060): the number of the building kind with the name (case-insensitive; the name is at +1 of each 0x24d-byte record), 0 when none */

int gm_FindBuildingKind(char *name) {
  int n;

  for (n = 0; n < 0x58; n++) {
    if (stricmp(name, ai_BTypesPtr[n].name) == 0)
      return n;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5020a0): writes the numbers of all building kinds with the type byte t into out and returns their count */

int gm_ListBuildingsOfType(unsigned t, int *out) {
  int k, n;

  n = 0;
  for (k = 0; k < 0x58; k++) {
    if (ai_BTypesPtr[k].kind == t) {
      out[n] = k;
      n++;
    }
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5024f0): 1 when the building b is of the type 10 (the town market) */

int gm_IsType10(AIBLD *b) { return ai_BTypesPtr[b->type].kind == gt_MARKTPLATZ; }


/* server:0x100161e0, 1 when the building b is a home (the types 0xb, 0xc, 0xd, 0x10, 0x1c, 0x1d, 0x1f) */

int gm_IsHomeType(AIBLD *b) {
  char *k;

  if (b == 0)
    return 0;
  k = (char *)ai_BTypesPtr + b->type * 0x24d;
  if (*k == 0x0b || *k == 0x0d || *k == 0x0c || *k == 0x10 || *k == 0x1c ||
      *k == 0x1d || *k == 0x1f)
    return 1;
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x502570): the string-table number (0x60e + n) of the picture of the good o (an object of the kinds 2 / 6): the pairs (prototype number, n) of a local table (0x13 -> 1, 0x54 -> 2, 0x15 -> 4 ..), searched for the object's prototype number up to the 0 entry; -1 when it is not in it or the object is of another kind */
int gm_GoodPicture(AIOBJ *o) {
  int t[55][2] = {
      {0x13, 0x1},   {0x54, 0x2},   {0x15, 0x4},   {0x18, 0xd},   {0x14, 0x9},
      {0x16, 0x18},  {0x17, 0xf},   {0x37, 0x0},   {0x12, 0x19},  {0x9, 0x1},
      {0xcf, 0x20},  {0xd6, 0x1b},  {0xdd, 0x1f},  {0x120, 0xa},  {0x12e, 0x1c},
      {0x10e, 0x1d}, {0x110, 0x1},  {0x114, 0x1e}, {0x139, 0x1e}, {0x138, 0x1},
      {0x137, 0x1d}, {0xf2, 0xe},   {0xe6, 0x21},  {0xe5, 0x21},  {0xf0, 0xb},
      {0xf7, 0x1c},  {0xb7, 0x15},  {0xba, 0x1a},  {0xbb, 0x5},   {0x4d, 0x7},
      {0x5c, 0x14},  {0x60, 0x12},  {0x65, 0x1a},  {0x145, 0x2},  {0x146, 0x15},
      {0x14c, 0x16}, {0x74, 0x20},  {0x85, 0x20},  {0x118, 0x20}, {0x9b, 0x20},
      {0xa5, 0x1c},  {0xf3, 0x22},  {0x205, 0x23}, {0x21b, 0x24}, {0x211, 0x25},
      {0x276, 0x26}, {0x28a, 0x27}, {0x27f, 0x28}, {0x24b, 0x29}, {0x256, 0x2a},
      {0x266, 0x9},  {0x2c, 0x20},  {0x2d, 0x20},  {0x33, 0x20},  {0x0, -1}};
  char *g;
  int i;

  g = (char *)ai_Goods + o->type * 0x41;
  if (*g == 2 || *g == 6) {
    i = 0;
    do {
      if (t[i][0] == o->type)
        return t[i][1] + 0x60e;
      i++;
    } while (t[i][0] != 0);
  }
  return -1;
}

extern int ai_CharCount, ai_NextCharNumber,
    ai_NextPlayerNumber; /* 0x6f1bc0, 0x6f1bb8, 0x6f1bbc */


/* server:0x10016230, hands the building b to the owner own (a character slot, 0xffff: only the master is set) with the master character master: a player owner (kind 6) loses the building's production setting (ai_FreeProdSetting), a player new owner gets one (ai_ProdSetting); the old owner's home (bld2) link is cleared; a home (type 2) shows its objects (gm_ShowBuildingObjects) and becomes the new owner's home unless it has one of a higher type; for a person owner (kind 6 / 7) the character working there under the master (gm_FindCharacterByMaster) loses title and flag, and its building for the types 5 / 9; every cart (goods kind 0x1d) of the building gets the owner's netId and its model the owner's texture set (v054 - 0x599 for the kinds 5 / 6 / 7); last the banners are removed in scene 0 (sv_RemoveBanners) and, for another character of kind 5 / 6 / 7 than the player's with a model, made again (sv_CreateBanners) */
void gm_AssignBuilding(AIBLD *b, unsigned master, unsigned own) {
  AIBLD *bd;
  unsigned char *p;
  unsigned short o;
  AIBLD *home;
  AICHAR *per;
  AIOBJ *w;
  int cnt;
  char t;

  /* the server keeps no production settings, objects shown, models, texture sets or banners */
  bd = b;
  p = (unsigned char *)ai_BTypesPtr + bd->type * 0x24d;
  bd->masterId = master;
  if (own != 0xffff) {
    o = bd->owner;
    if (o != 0xffff && ai_Chars[o].bld2 == bd)
      ai_Chars[o].bld2 = 0;
    bd->owner = own;
    if (*p == 2) {
      home = ai_Chars[bd->owner].bld2;
      if (home == 0 || home->type <= bd->type)
        ai_Chars[bd->owner].bld2 = bd;
    }
    t = ai_Chars[own].kind;
    if (t == 6 || t == 7) {
      per = gm_FindCharacterByMaster(b);
      if (per != 0) {
        per->title = 0;
        per->flags1b4 &= ~1u;
        if (*p == 5 || *p == 9)
          per->bld = 0;
      }
    }
    cnt = 0x5008;
    w = ai_Objects;
    do {
      if (w->type != 0 && ai_Goods[w->type].type == 0x1d &&
          w->bldId == bd->id) {
        w->holderId = ai_Chars[own].netId;
        if (w->list != 0)
          w->list->holderId = ai_Chars[own].netId;
      }
      w++;
      cnt--;
    } while (cnt != 0);
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x502eb0): lists the characters working in the building b (their building, bld, is b) into out and returns their number (also out[0]): out[1 ..] (0xc) those with the title of the kind's first job rank (+0x22f), out[0xd ..] (0xc) of the second (+0x230), out[0x19 ..] (0xc) the others, out[0x25] the one whose job is one of the kind's two jobs (+0x223 / +0x224, both set); the lists are filled with 0xffff */
int gm_ListWorkers(AIBLD *b, int *out) {
  int i, n, j;
  int n1, n2, n3;
  unsigned char *k;

  k = (unsigned char *)ai_BTypesPtr + b->type * 0x24d;
  out[0] = 0;
  for (j = 0; j < 0x18; j++)
    out[1 + j] = 0xffff;
  for (j = 0; j < 0xc; j++)
    out[0x19 + j] = 0xffff;
  out[0x25] = 0xffff;
  n = 0;
  n1 = 0;
  n2 = 0;
  n3 = 0;
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].bld == b) {
      if (k[0x22f] == (unsigned char)ai_Chars[i].title)
        out[1 + n1++] = ai_Chars[i].id;
      else if (k[0x230] == (unsigned char)ai_Chars[i].title)
        out[0xd + n2++] = ai_Chars[i].id;
      else if (k[0x223] != 0 && k[0x224] != 0 &&
               (k[0x223] == ai_Chars[i].jobId || k[0x224] == ai_Chars[i].jobId))
        out[0x25] = i;
      else
        out[0x19 + n3++] = ai_Chars[i].id;
      n++;
    }
  }
  out[0] = n;
  return n;
}


/* server:0x10016370, "gm_AllocRaum": creates the room object n of the building b with its sub-objects: the object list of the building kind (the words at +0x23, 0x40 of them) after n, up to the next room (goods kind 2 / 6) or the 0 end, the words with the top bit set; the room's first object 0x2a gets the count 2, the building as owner and the capacities +0x23d / +0x23e of the kind (at least 2; the kind's +0x23f alone when only it is set), its object 0x116 (kind 6) the same with the room as owner and at least 6; a market stall (0x92 .. 0x97, 0x2db) also makes its store room ob_LAGERFLAECHE_ALLGEMEIN (capacity 0xc, count 3) and an object 0xff holding up to 0x10 goods of the template gm_DefaultStock that the own player's stock records give to this stall kind. Returns the room, 0 without tables or room for 0x40 more objects */
AIOBJ *gm_AllocRaum(AIBLD *b, unsigned n) {
  AIOBJ *o, *g;
  AIOBJ *bi;
  AIBTYPE *bp;
  unsigned short *q;
  char *k;
  unsigned short w;
  GMSTOCK *s, *t;
  int i, j, cnt;

  if (ai_Goods == 0 || ai_BTypesPtr == 0 || f3gm_ObjectCount + 0x40 >= 0x5008)
    return 0;
  o = gm_CreateObject(b->id, n, 1);
  bp = &ai_BTypesPtr[b->type];
  i = 0;
  for (q = bp->objs; (*q & 0x7fff) != n; q++)
    i++;
  for (i++; i < 0x40; i++) {
    w = bp->objs[i];
    if (w == 0)
      break;
    if (w != 0xffff) {
      k = (char *)ai_Goods + (w & 0x7fff) * 0x41;
      if (*k == 2 || *k == 6)
        i = 0x40;
      else if (w & 0x8000)
        gm_CreateObject(o->objId, w & 0x7fff, 1);
    }
  }
  g = gm_Query(o->list, 1, 0, ob_LAGERFLAECHE);
  if (g != 0) {
    g->ownerId = b->id;
    g->count = 2;
    if (bp->roomCap0 == 0 && bp->roomCap1 == 0 && bp->roomCapOnly != 0)
      g->cap[0] = bp->roomCapOnly;
    else {
      g->cap[0] = bp->roomCap0 < 2 ? 2 : bp->roomCap0;
      g->cap[1] = bp->roomCap1 < 2 ? 2 : bp->roomCap1;
    }
  }
  g = gm_Query(o->list, 2, 0, ob_LAGERFLAECHE_ALLGEMEIN, 6);
  if (g != 0) {
    g->ownerId = o->objId;
    g->count = 2;
    if (bp->roomCap0 == 0 && bp->roomCap1 == 0 && bp->roomCapOnly != 0)
      g->cap[0] = bp->roomCapOnly < 6 ? 6 : bp->roomCapOnly;
    else {
      g->cap[0] = bp->roomCap0 < 6 ? 6 : bp->roomCap0;
      g->cap[1] = bp->roomCap1 < 6 ? 6 : bp->roomCap1;
    }
  }
  if ((o->type >= 0x92 && o->type <= 0x97) || o->type == ob_MARKTSTAND_OKKULT) {
    s = gm_StockBlocks_abu7[ai_OwnPlayer].goods;
    g = gm_Query(o->list, 1, 0, ob_LAGERFLAECHE_ALLGEMEIN);
    if (g != 0) {
      g->cap[0] = 0xc;
      g->cap[1] = 0;
      g->count = 3;
    } else
      err_Message("gm_AllocRaum(): ob_LAGERFLAECHE_ALLGEMEIN is missing in "
                  "ob_MARKTSTAND!");
    bi = gm_CreateObject(o->objId, ob_POTENTIAL, 1);
    cnt = 0;
    t = gm_DefaultStock;
    for (j = 0; j < 0x55; j++) {
      if (s[j].marketKind == o->type && s[j].amount != 0 && cnt < 0x10) {
        gm_CreateObject(bi->objId, t[j].item, 1);
        cnt++;
      }
    }
  }
  return o;
}
/* server:0x10016640, removes the object instance with the id from the list of the building b (0x4ffff0): 0 when it was there, -3 otherwise */

int gm_RemoveObjectFromBuilding(AIBLD *b, int id) {
  int r;

  r = gm_RemoveObject(&b->objList, id);
  return (r != -2) ? 0 : -3;
}
/* server:0x10016670, frees the object o: its job is posted again and the new slot kept when the job's option 2 is set
   (0x4c4c60), its model character is deleted in its own scene (0x4028a0), and its record is removed from the
   list of the building that holds it (0x50a0f0 finds the building, 0x5000c0 frees the record by its objId) */

void gm_FreeObject(AIOBJ *obj) {
  AIBLD *bld;

  bld = gm_ObjectBuilding(obj); /* the server keeps no jobs or models */
  if (bld != 0)
    gm_RemoveOwned(&bld->objList, obj->objId);
}


/* server:0x100166a0, releases what hangs on the character c before it dies or its slot is freed (nothing for a free slot, id 0xffff): moves it out of its group (sv_MoveToGroup), ends the events it takes part in (he_EndPersonEvents, he_EndKind23Events), the empty callback 0x44ee40 and gives up its offices (amt_ClearOffices) */

void gm_ReleaseCharacter(AICHAR *c) {
  if (c != 0 && c->id != 0xffff) {
    amt_ClearOffices(c);
  }
}
/* server:0x100166c0, "gm_KillSpieler": kills the character c. Unless it is dead already (kind 0xf): its health is cleared,
   the day stamped at +0x28, what hangs on it released (gm_ReleaseCharacter), its kind set to 0xf, and every crime
   record it is the culprit of is freed together with the evidence pairs of that crime (when the player's character
   held some, ai_ShowEvidenceVoidNews tells him). Then always: its inventory is freed, its model deleted, a home of
   the class 1 loses an inhabitant, the two building links are cleared. mode 0 keeps the record ("holding data");
   otherwise the record is removed for good: the count of the living (ai_CharCount) drops, its netId is cleared in
   every relative list, the record zeroed and freed (id 0xffff, netId -1, no relatives); mode 1 logs "permanently" */
void gm_KillSpieler(int c, int mode) {
  char buf[0x200];
  AICHAR *ch;
  AICHAR *peer;
  int netId;
  int crime;
  int cnt;
  int i;
  int j;

  ch = &ai_Chars[c];
  netId = ch->netId;
  if (ch->kind != 0xf) {
    ch->health = 0;
    ch->w028 = (short)ai_Time_rec.year;
    gm_ReleaseCharacter(ch);
    ch->kind = 0xf;
  }
  gm_FreeList(&ch->inventory);
  if (mode != 0) {
    if (ch->id != 0xffff)
      ai_CharCount--;
    for (j = 0; j < 0x300; j++) {
      for (i = 0; i < 8; i++) {
        if (ai_Chars[j].relatives[i] == ch->netId)
          ai_Chars[j].relatives[i] = -1;
      }
    }
    memset(ch, 0, sizeof(AICHAR));
    ai_Chars[c].id = 0xffff;
    ai_Chars[c].netId = -1;
    for (i = 0; i < 8; i++)
      ai_Chars[c].relatives[i] = -1;
    if (mode == 1)
      sprintf(buf, "gm_KillSpieler: Killing Player <id = %i> permanently",
              netId);
  } else {
    sprintf(buf, "gm_KillSpieler: Killing Player <id = %i>, holding data",
            netId);
  }
}
/* server:0x100167e0, resets the character state: kills every one of the 0x300 characters for good (gm_KillSpieler mode 2), clears the 16 player records gm_PlayerRecsArr (AIFIN, the first word 0xffff: free) and the three counters ai_CharCount / ai_NextCharNumber / ai_NextPlayerNumber */
void gm_ResetCharacters(void) {
  int i;
  AIFIN *rec;

  for (i = 0; i < 0x300; i++)
    gm_KillSpieler(i, 2);
  for (i = 0; i < 0x10; i++) {
    rec = &gm_PlayerRecsArr[i];
    memset(rec, 0, sizeof(AIFIN));
    rec->w00 = 0xffff;
  }
  ai_CharCount = 0;
  ai_NextCharNumber = 0;
  ai_NextPlayerNumber = 0;
}

extern JOBTALENTS gm_JobTalents[0x60]; /* 0x61a688 */


/* server:0x10016840, the sex the job x needs: 0 when its group (gm_TitleGroup) is 10 .. 14, else 2 = either (reasoned
   guess: 0 men only; gm_FindApplicant compares it with the sex byte) */

int gm_SexForJob(int x) {
  int k;

  k = gm_TitleGroup(x);
  if (k >= 10 && k <= 14)
    return 0;
  return 2;
}
/* server:0x10016860, the sex the title x needs: 0 for the titles 1 .. 4, 7 .. 0xc and 0xf .. 0x18, 2 = either for the
   titles 5, 6, 0xd, 0xe, 0x19, 0x1a (named in the switch: its table runs to 0x1a) and any other (reasoned guess:
   0 men only, as gm_SexForJob) */

int gm_SexForTitle(int x) {
  switch (x) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
    return 0;
  case 5:
  case 6:
  case 0xd:
  case 0xe:
  case 0x19:
  case 0x1a:
    return 2;
  }
  return 2;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x503fa0): the building type of the job of the title x (gm_TitleGroup maps x to its job group first): the same
   table as gm_JobBuildingType, written out here (1 -> 0x12, 2 -> 0x14, 3 -> 0x15, 4 -> 0x16, 5 -> 0xe, 6 -> 8,
   7 -> 7, 8 -> 9, 9 -> 5, 10 -> 0x13, 0xb -> 4, 0xc -> 0x10, 0xd -> 0x1d; the groups 0xe .. 0x10 and none: 0) */
int gm_BuildingTypeOfJob(int x) {
  int k;

  k = gm_TitleGroup(x);
  if (k != 0) {
    switch (k) {
    case 0xb:
      return 4;
    case 9:
      return 5;
    case 7:
      return 7;
    case 6:
      return 8;
    case 8:
      return 9;
    case 5:
      return 0xe;
    case 0xc:
      return 0x10;
    case 1:
      return 0x12;
    case 10:
      return 0x13;
    case 2:
      return 0x14;
    case 3:
      return 0x15;
    case 4:
      return 0x16;
    case 0xd:
      return 0x1d;
    case 0xe:
    case 0xf:
    case 0x10:
      return 0;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504050): the building type of the job group x (1 -> 0x12, 2 -> 0x14, 3 -> 0x15, 4 -> 0x16, 5 -> 0xe, 6 -> 8,
   7 -> 7, 8 -> 9, 9 -> 5, 10 -> 0x13, 0xb -> 4, 0xc -> 0x10, 0xd -> 0x1d; the groups 0xe .. 0x10 and any other: 0);
   the cases are listed by building type */
int gm_JobBuildingType(int x) {
  switch (x) {
  case 0xb:
    return 4;
  case 9:
    return 5;
  case 7:
    return 7;
  case 6:
    return 8;
  case 8:
    return 9;
  case 5:
    return 0xe;
  case 0xc:
    return 0x10;
  case 1:
    return 0x12;
  case 10:
    return 0x13;
  case 2:
    return 0x14;
  case 3:
    return 0x15;
  case 4:
    return 0x16;
  case 0xd:
    return 0x1d;
  case 0xe:
  case 0xf:
  case 0x10:
    return 0;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504100): the two small numbers a / b of the job group job (the job tables of the characters; reasoned guess: two
   staff counts of its building, the cases are listed by the building type as in gm_JobBuildingType): 2 -> 1, 0;
   4 -> 1, 2; 5 -> 1, 0; 6 -> 0, 1; 7 -> 4, 1; 8 -> 0, 3; 9 -> 0, 4; 10 -> 3, 2; 11 -> 2, 3; 12 -> 3, 2; 13 -> 2, 0;
   1, 3, 0xe .. 0x10 and any other 1, 0. Returns 1. Every listed group has a case body of its own, in
   building-type order with 0xe .. 0x10 after 8; VC6 cross-jumps the equal 1, 0 bodies into the default */
int gm_JobSlots(int job, int *a, int *b) {
  switch (job) {
  case 0xb:
    *a = 2;
    *b = 3;
    break;
  case 9:
    *a = 0;
    *b = 4;
    break;
  case 7:
    *a = 4;
    *b = 1;
    break;
  case 6:
    *a = 0;
    *b = 1;
    break;
  case 8:
    *a = 0;
    *b = 3;
    break;
  case 0xe:
  case 0xf:
  case 0x10:
    *a = 1;
    *b = 0;
    break;
  case 5:
    *a = 1;
    *b = 0;
    break;
  case 0xc:
    *a = 3;
    *b = 2;
    break;
  case 1:
    *a = 1;
    *b = 0;
    break;
  case 0xa:
    *a = 3;
    *b = 2;
    break;
  case 2:
    *a = 1;
    *b = 0;
    break;
  case 3:
    *a = 1;
    *b = 0;
    break;
  case 4:
    *a = 1;
    *b = 2;
    break;
  case 0xd:
    *a = 2;
    *b = 0;
    break;
  default:
    *a = 1;
    *b = 0;
    break;
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504290): the first title number of the job group that 0x504ad0 gives for x (1 -> 0x29, 2 -> 0x2f, 3 -> 0x32 .. 0xf -> 0x51), 0 for none */

int gm_FirstTitleNumber(int x) {
  int k;

  k = gm_TitleGroup(x);
  if (k != 0) {
    switch (k) {
    case 0xb:
      return 0xb;
    case 9:
      return 0xe;
    case 7:
      return 0x14;
    case 6:
      return 0x17;
    case 8:
      return 0x1a;
    case 5:
      return 0x21;
    case 0xc:
      return 0x27;
    case 1:
      return 0x29;
    case 0xa:
      return 0x2c;
    case 2:
      return 0x2f;
    case 3:
      return 0x32;
    case 4:
      return 0x35;
    case 0xd:
      return 0x48;
    case 0xf:
      return 0x51;
    case 0xe:
      return 0x4e;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504350): the group of the title number n (1 .. 6 and 0x28 .. 0x2d: 7; 0x23 .. 0x27: 2; 0x2e .. 0x33: 3; 0x3a .. 0x3f: 4; 0x40 .. 0x45: 5), 0 else */

int gm_TitleNumberGroup(int n) {
  if (n >= 1 && n <= 6)
    return 7;
  if (n >= 0x28 && n <= 0x2d)
    return 7;
  if (n >= 0x23 && n <= 0x27)
    return 2;
  if (n >= 0x2e && n <= 0x33)
    return 3;
  if (n >= 0x3a && n <= 0x3f)
    return 4;
  if (n >= 0x40 && n <= 0x45)
    return 5;
  if (n >= 0xd && n <= 6) /* never true: the original's range is empty */
    return 6;
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5043d0): the title number of the rank r in the job group a: the last title number of the group (1 -> 0x33, 2 -> 0x3f, 3 -> 0x45 .. 0xf -> 0x5e) minus (r - 1); 0 for group 0 or an unknown one */

int gm_TitleNumber(int a, int r) {
  /* the cases are in the order of their title numbers (the original's case bodies lie so) */
  if (a != 0) {
    r = r - 1;
    switch (a) {
    case 0xb:
      return 6 - r;
    case 9:
      return 0xc - r;
    case 7:
      return 0x12 - r;
    case 6:
      return 0x18 - r;
    case 8:
      return 0x1e - r;
    case 5:
      return 0x27 - r;
    case 0xc:
      return 0x2d - r;
    case 1:
      return 0x33 - r;
    case 0xa:
      return 0x39 - r;
    case 2:
      return 0x3f - r;
    case 3:
      return 0x45 - r;
    case 4:
      return 0x4b - r;
    case 0xd:
      return 0x51 - r;
    case 0xf:
      return 0x5e - r;
    case 0xe:
      return 0x58 - r;
    case 0x10:
      return 0;
    }
  }
  return 0;
}


/* server:0x100168b0, the job byte (+0x164) of the character i when its group (0x504ad0) is p, else the byte of the job record of the character (0x506430, +0x74 + p) or 0 */

int gm_TitleJob(int i, int p) {
  AIFIN *rec; /* the job record: a job byte per group (jobByGroup) */

  if (gm_TitleGroup((unsigned char)ai_Chars[i].jobId) == p)
    return (unsigned char)ai_Chars[i].jobId;
  rec = gm_PlayerRecord(&ai_Chars[i]);
  if (rec == 0)
    return 0;
  return rec->jobByGroup[p];
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5048e0): the job group of a building type (the inverse of 0x504050; 4 -> 0xb, 5 -> 9, 7 -> 7, 8 -> 6, 9 -> 8, 0xe -> 5, 0x10 -> 0xc, 0x12 -> 1, 0x13 -> 10, 0x14 -> 2, 0x15 -> 3, 0x16 -> 4, 0x1d -> 0xd, 0x1f -> 0xe, 0x20 -> 0xf, else 0) */

int gm_BuildingJob(int t) {
  switch (t) {
  case 4:
    return 0xb;
  case 5:
    return 9;
  case 7:
    return 7;
  case 8:
    return 6;
  case 9:
    return 8;
  case 0xe:
    return 5;
  case 0x10:
    return 0xc;
  case 0x12:
    return 1;
  case 0x13:
    return 0xa;
  case 0x14:
    return 2;
  case 0x15:
    return 3;
  case 0x16:
    return 4;
  case 0x1d:
    return 0xd;
  case 0x1f:
    return 0xe;
  case 0x20:
    return 0xf;
  default:
    return 0;
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5049c0): 1 when the player p has a building (0x50b010 (p) is not 0) */

int gm_HasBuilding(int p) { return gm_FirstBuilding(p) != 0; }

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504a80): the object 0x115 (player 1) or 0x142 (the others) of the building of the player p */

struct AIOBJ *gm_PlayerSeat(int p) {
  AIBLD *b = gm_FirstBuilding(p);

  if (p == 1)
    return gm_Query(b->objList, 2, 6, 0, ob_STADTKASSE);
  return gm_Query(b->objList, 2, 6, 0, ob_ZUNFTKASSE);
}


/* server:0x10016910, the job group (0 .. 0x10) of a title number n (six numbers per group: 1 .. 6 -> 0xb, 7 .. 12 -> 9, 13 .. 18 -> 7, 19 .. 24 -> 6, 25 .. 30 -> 8, 31 .. 33 -> 0x10, 34 .. 39 -> 5, 40 .. 45 -> 0xc, 46 .. 51 -> 1, 52 .. 57 -> 10, 58 .. 63 -> 2, 64 .. 69 -> 3, 70 .. 75 -> 4, 76 .. 81 -> 0xd, 83 .. 88 -> 0xe, 89 .. 94 -> 0xf), 0 for others */

int gm_TitleGroup(int n) {
  switch (n) {
  case 0:
    return 0;
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
    return 0xb;
  case 7:
  case 8:
  case 9:
  case 0xa:
  case 0xb:
  case 0xc:
    return 9;
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
    return 7;
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
    return 6;
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    return 8;
  case 0x1f:
  case 0x20:
  case 0x21:
    return 0x10;
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
    return 5;
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
    return 0xc;
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
    return 1;
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
    return 10;
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
    return 2;
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
    return 3;
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
    return 4;
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
    return 0xd;
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
    return 0xf;
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
    return 0xe;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x504c00): the job group of a job-pair number n (two numbers per group: 1 .. 2 -> 0xb, 3 .. 4 -> 7, ..) */

int gm_TitleJobGroup(int n) {
  switch (n) {
  case 0:
    return 0;
  case 1:
  case 2:
    return 0xb;
  case 3:
  case 4:
    return 7;
  case 5:
  case 6:
    return 6;
  case 7:
  case 8:
    return 8;
  case 0xd:
  case 0xe:
    return 5;
  case 0xf:
  case 0x10:
    return 0xc;
  case 0x11:
  case 0x12:
    return 1;
  case 0x13:
  case 0x14:
    return 10;
  case 0x15:
  case 0x16:
    return 2;
  case 0x17:
  case 0x18:
    return 3;
  case 0x19:
  case 0x1a:
    return 4;
  case 0x1b:
  case 0x1c:
    return 0xd;
  case 0x1f:
  case 0x20:
    return 0xe;
  case 0x21:
  case 0x22:
    return 0xf;
  }
  return 0;
}


/* server:0x10016a40, the number of titles left in the group of the title number n: the end of its group of six minus n (n in 1 .. 6: 7 - n, 7 .. 12: 13 - n, ..), 0 for others */

int gm_TitlesLeft(int n) {
  int r;

  r = 0;
  if (n >= 1 && n <= 6)
    return 7 - n;
  if (n >= 7 && n <= 0xc)
    return 0xd - n;
  if (n >= 0x22 && n <= 0x27)
    return 0x28 - n;
  if (n >= 0x28 && n <= 0x2d)
    return 0x2e - n;
  if (n >= 0x2e && n <= 0x33)
    return 0x34 - n;
  if (n >= 0x3a && n <= 0x3f)
    return 0x40 - n;
  if (n >= 0x40 && n <= 0x45)
    return 0x46 - n;
  if (n >= 0x46 && n <= 0x4b)
    return 0x4c - n;
  if (n >= 0xd && n <= 0x12)
    return 0x13 - n;
  if (n >= 0x34 && n <= 0x39)
    return 0x3a - n;
  if (n >= 0x19 && n <= 0x1e)
    return 0x1f - n;
  if (n >= 0x13 && n <= 0x18)
    return 0x19 - n;
  if (n >= 0x4c && n <= 0x51)
    return 0x52 - n;
  if (n >= 0x59 && n <= 0x5e)
    return 0x5f - n;
  if (n >= 0x53 && n <= 0x58)
    r = 0x59 - n;
  return r;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5051d0): the record n (3 ints; kinds above 9: the first one) of the table 0x617850 into out; 1 for n <= 9, else 0 */

int gm_GetDisease(int n, GMDISEASE *out) {
  if (n >= 10) {
    *out = gm_Diseases[0];
    return 0;
  }
  *out = gm_Diseases[n];
  return 1;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505be0): fills the bytes out[0 .. n-1] with 0 .. n-1 and shuffles them (as 0x505ca0 for bytes) */

void gm_ShuffledBytes(unsigned char n, unsigned char *out) {
  unsigned char i, swaps, cnt, a, b, t;
  int m;

  for (i = 0; i < n; i++)
    out[i] = i;
  if (n >= 2) {
    if ((n & 0xfc) > 4)
      m = n >> 2;
    else
      m = 1;
    swaps = 0;
    cnt = (n >> 1) + m;
    while (swaps < cnt) {
      a = (unsigned char)util_Random(n);
      b = (unsigned char)util_Random(n);
      if (a != b) {
        t = out[a];
        out[a] = out[b];
        swaps++;
        out[b] = t;
      }
    }
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505ca0): fills out[0 .. n-1] with 0 .. n-1 and shuffles it with (n / 2 + max (1, n / 4)) random swaps of different places (n > 1) */

void gm_Shuffled(unsigned char n, int *out) {
  int i, cnt, swaps;
  int a, b;
  int t;

  for (i = 0; i < n; i++)
    out[i] = i;
  if (n >= 2) {
    cnt = n / 2 + (n / 4 > 1 ? n / 4 : 1);
    for (swaps = 0; swaps < cnt;) {
      a = util_Random(n);
      b = util_Random(n);
      if (a != b) {
        t = out[a];
        out[a] = out[b];
        out[b] = t;
        swaps++;
      }
    }
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505d30): shuffles the n ints at out in place (n / 2 + max (1, n / 4) swaps of different places) */

void gm_Shuffle(unsigned n, int *out) {
  unsigned m, a, b;
  int cnt, swaps, t;

  if (n >= 2) {
    m = n >> 2;
    if (m <= 1)
      m = 1;
    swaps = 0;
    cnt = (n >> 1) + m;
    if (0 < cnt) {
      do {
        a = util_Random(n);
        b = util_Random(n);
        if (a != b) {
          t = out[a];
          out[a] = out[b];
          out[b] = t;
          swaps++;
        }
      } while (swaps < cnt);
    }
  }
}


/* server:0x10016b60, a random age for the value n: for 0 a value of 0x15 .. 0x3e, below 42 n + (0 .. 5), else n + (0 .. 10) */

char gm_RandomAge(unsigned char n) {
  char r;
  /* @original: the float compare reads the parameter's slot (mov eax,[n]; and eax,0xff)
     while n itself is held as a byte in bl; read through a pointer it does the same.
     Plain forms tried (all compile to mov eax,ebx): K&R `unsigned char n;` / `char n;`,
     an int parameter, a float local, `n >= 42.0f`, a byte copy of n in a local
     (copy-propagated), if/else and a lim local (worse) */
  unsigned char *p = &n;

  if (n == 0) {
    r = (char)util_Random(0x2a);
    r += 0x15;
    return r;
  }
  r = (char)util_Random((float)*p >= 42.0f ? 0xb : 6);
  n += r;
  return n;
}
/* server:0x10016bb0, the character in use whose netId is id, 0 when none */

struct AICHAR *gm_FindChar(int id) {
  int i;

  for (i = 0; i < 768; i++)
    if (ai_Chars[i].id != 0xffff && ai_Chars[i].netId == id)
      return &ai_Chars[i];
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505e30): the age (its w00a word) of the character with the number id as a float */

float gm_CharAge(unsigned short id) { return (float)ai_Chars[id].age; }

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505e60): the level of the character id: 0 for a free slot or a dead one, 1 when its job has no kind record
   (amt_GetKind), else the kind's level + 1; below the top level 10 and unless again is set, the level of its
   parent (relatives[1]) when that is not lower */

int gm_CharLevel(unsigned short id, int again) {
  AMTKIND kind;
  AICHAR *parent;
  int level;

  if (ai_Chars[id].netId == -1 || ai_Chars[id].health <= 0)
    return 0;
  if (amt_GetKind(ai_Chars[id].officeKind, &kind) == 0)
    return 1;
  level = kind.level + 1;
  if (kind.level == 10)
    return level;
  if (again != 0)
    return level;
  parent = gm_FindChar(ai_Chars[id].relatives[1]);
  if (parent != 0) {
    if (level > gm_CharLevel(parent->id, 1))
      return level;
    return gm_CharLevel(parent->id, 1);
  }
  return level;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x505f30): gm_CharLevel for the character's previous office (prevOffice +0x167): 0 for a free slot or a dead one,
   1 when the office has no kind record, else its level + 1, raised to the parent's (relatives[1]) when that is not
   lower (below the top level 10, unless again is set) */

int gm_CharPrevLevel(unsigned short id, int again) {
  AMTKIND kind;
  AICHAR *parent;
  int level;

  if (ai_Chars[id].netId == -1 || ai_Chars[id].health <= 0)
    return 0;
  if (amt_GetKind(ai_Chars[id].prevOffice, &kind) == 0)
    return 1;
  level = kind.level + 1;
  if (kind.level == 10)
    return level;
  if (again != 0)
    return level;
  parent = gm_FindChar(ai_Chars[id].relatives[1]);
  if (parent != 0) {
    if (level > gm_CharPrevLevel(parent->id, 1))
      return level;
    return gm_CharPrevLevel(parent->id, 1);
  }
  return level;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x506000): the birthday of the character c as a calendar record in out: the birth year is the clock's year (a dead
   character's: w028) minus the age w00a, the month ((x >> 3) % 13 + year % 11) % 12 + 1 and the day (x >> 5) % 28 + 1
   with x = the first name's first four bytes xor the calendar year, so it stays the same from year to year */

void gm_BirthDate(AICHAR *c, GMDATE *out) {
  AITIME clk;
  GMDATE d;
  unsigned x;

  clk = ai_Time_rec;
  if (c->health == 0)
    clk.year = c->w028;
  clk.year -= c->age;
  gm_ClockToDate(&clk, &d);
  x = c->nameKey ^ d.year;
  d.month = (char)(((x >> 3) % 13 + clk.year % 11) % 12) + 1;
  d.day = (unsigned char)((x >> 5) % 28) + 1;
  *out = d;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5060d0): the day of death of the character c as a calendar record in out: 0 for a living one, else 1 with the
   year w028 and a month ((x >> 3) % 7 + year % 19) % 12 + 1 and day (x >> 5) % 28 + 1 from x = the first name's first
   four bytes xor the calendar year (gm_BirthDate's scheme) */

int gm_DeathDate(AICHAR *c, GMDATE *out) {
  AITIME clk;
  GMDATE d;
  int year;
  unsigned x;

  if (c->health != 0)
    return 0;
  clk.year = c->w028;
  year = clk.year;
  gm_ClockToDate(&clk, &d);
  x = c->nameKey ^ d.year;
  d.month = (char)(((x >> 3) % 7 + year % 19) % 12) + 1;
  d.day = (unsigned char)((x >> 5) % 28) + 1;
  *out = d;
  return 1;
}


/* server:0x10016bf0, the player record (gm_PlayerRecsArr, AIFIN) of the character c: for the kinds 5 / 6 / 7 whose
   w050 has the top bit set its low 4 bits are the slot; 0 for any other character */

AIFIN *gm_PlayerRecord(AICHAR *c) {
  AICHAR *ch = c;
  int slot;

  if ((ch->kind == 6 || ch->kind == 7 || ch->kind == 5) && (ch->w050 & 0x8000))
    slot = ch->w050 & 0xf;
  else
    slot = -1;
  if (slot >= 0 && slot < 0x10)
    return &gm_PlayerRecsArr[slot];
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x506480): counts the character c's five active relatives (relatives[3] .. relatives[7] at +0x68: gm_FindChar
   finds each id, its health at +8 set) into *n and returns 1 when one of them is older than 0xb (its age at +0xa) */

int gm_HasAdultRelative(AICHAR *c, int *n) {
  AICHAR *ch = c;
  AICHAR *rel;
  int r, cnt, k;
  int *q;

  r = 0;
  cnt = 0;
  q = &ch->relatives[3];
  for (k = 5; k != 0; k--, q++) {
    rel = gm_FindChar(*q);
    if (rel != 0 && rel->health > 0 && (cnt++, 0xb < rel->age))
      r = 1;
  }
  if (n != 0)
    *n = cnt;
  return r;
}


/* server:0x10016c40, the character a (netId) takes over the character b: a's buildings of class 2 go to the player's
   character, a's events are rechecked and ended (he_RecheckPersonEvents, he_EndPersonEvents for both) and its offices are given up; a's slot gets
   b's record under a's id, netId, kind, level and home (the title kept when b's title group has room, else a's; the
   head name and picture copied from a when the sex is the same, else looked up for b's sex and title), b's slot
   gets a's old record under b's id and netId as a kind 9 character. The inventories are re-pointed at the new
   netIds, a and b are swapped in every character's relatives, the kind 9 goods of a's old inventory are added to
   a, a's worth is put into v1a8 and b's slot is removed (gm_KillSpieler). Returns a's slot, -1 / -2 when a / b
   is unknown */

unsigned gm_TakeOverCharacter(int a, int b) {
  AICHAR *ca, *cb;
  AICHAR newA, oldA;
  unsigned short sa, sb;
  int worth, group, job, left;
  unsigned i, k;
  short j;
  AIFIN *rec;
  GMHEAD *head;
  AIBLD *bl;
  AIOBJ *o;

  ca = (AICHAR *)(gm_FindChar(a));
  if (ca == 0)
    return -1;
  for (j = 0; j < 0x100; j++) {
    bl = &ai_lpBuildings[j];
    if (bl->type != 0 && gm_BuildingClass(bl->type) == 2 && bl->owner == ca->id)
      gm_AssignBuilding(bl, ai_PlayerChar->id, ai_PlayerChar->id);
  }
  sa = ca->id;
  worth = gm_GetWorth(sa);
  cb = (AICHAR *)(gm_FindChar(b));
  if (cb == 0)
    return -2;
  sb = cb->id;
  if (ca->w050 != cb->w050)
    cb->w050 = ca->w050;
  amt_ClearOffices(ca);
  newA = *cb;
  newA.id = ca->id;
  newA.netId = ca->netId;
  newA.kind = ca->kind;
  newA.level = ca->level;
  newA.bld2 = ca->bld2;
  group = gm_TitleGroup(cb->jobId);
  if (group != 0) {
    rec = gm_PlayerRecord(ca);
    if (rec != 0) {
      job = gm_TitleJob(ca->id, group);
      if (job != 0) {
        left = gm_TitlesLeft(cb->jobId);
        if (gm_TitlesLeft(job) < left)
          rec->jobByGroup[group] =
              cb->jobId; /* the player record's title byte of the group */
        else
          newA.jobId = ca->jobId;
      }
    }
  } else {
    newA.jobId = ca->jobId;
  }
  oldA = *ca;
  oldA.netId = cb->netId;
  oldA.id = cb->id;
  oldA.kind = 9;
  ai_Chars[sa] = newA;
  ai_Chars[sb] = oldA;
  for (o = ai_Chars[sa].inventory; o != 0; o = o->next)
    o->ownerId = ai_Chars[sa].netId;
  for (o = ai_Chars[sb].inventory; o != 0; o = o->next)
    o->ownerId = ai_Chars[sb].netId;
  for (k = 0; k < 0x300; k++) {
    for (i = 0; i < 8; i++) {
      if (ai_Chars[k].relatives[i] == a)
        ai_Chars[k].relatives[i] = b;
      else if (ai_Chars[k].relatives[i] == b)
        ai_Chars[k].relatives[i] = a;
    }
  }
  for (o = oldA.inventory; o != 0; o = o->next) {
    if (o->type != 0 && ai_Goods[o->type].type == 9)
      gm_AddObjekt(newA.netId, o->type, o->count);
  }
  ai_Chars[sa].v1a8 = worth;
  ai_Chars[sa].money = 4;
  ai_Chars[sa].flags1c8 = 0;
  gm_KillSpieler(oldA.id, 0);
  return sa;
}


extern float gm_DayStartHours[], gm_DayEndHours[]; /* 0x617830 / 0x617840 */


#define PLW54(k)                                                               \
  (ai_PlayerSlotsArr[(unsigned char)(k)]                                          \
       .moneyGood) /* the city id of the player slot k */

extern int ai_CharCount, ai_NextCharNumber, ai_NextPlayerNumber, gm_AllowAll,
    ai_NextObjectId; /* 0x6f1bc0, 0x6f1bb8, 0x6f1bbc, 0x6f2448, 0x61a654 */

extern const float gm_MoodRanges[476];
int sprintf(char *buf, const char *fmt, ...); /* 0x5de652 */

extern JOBTALENTS gm_TitleTalents[0x24]; /* 0x61a8c8 */

/* server:0x10016f60, creates a character of the kind type in the first free slot (id 0xffff; with none, the first of kind 0xf
   is reused) and returns its slot, 0xffff when there is none (or no player number is left for a player kind 5 / 6 /
   7). The record is cleared and gets its id, netId (ai_NextObjectId), kind, job a6, title a7, age a4, health 100,
   level 1 (2 for the kinds 3 / 0x10 / 0x13). Kind 0x10 takes a free avatar record (gv_AllocAvatar: names, skills,
   moods, head) and becomes kind 3; the kinds 0x15 / 0x16 are made by hmt_Create. Else the building a5 becomes its
   home (kind 1) or its workplace (bld), the sex is a8 (2: random) or what the job / title needs, and with both
   parents a2 / a3 (netIds) found it inherits from them (b00c, loyalty, b217 from a player parent or the one of the
   higher level, the moods mixed at random, the skills: half the parents' best, else half a random mix), is entered
   as their child, takes the number, generation and v054 of a player mother a3 (else of a2) and that one's family
   name; else the moods come from the title group's ranges (ai_Unk5ee160), the skills from the title's
   (gm_TitleTalents, a7 without a6) or the job's talents (gm_JobTalents), it gets a player number (kinds 5 / 6 / 7:
   also its player record and, for 5 / 7, the first free v054 0x59a .. 0x5a1) or a character number and a random
   family name. Then a random first name by sex, the life values (f014 by chance or from the parents, f01c 1000 aged
   down to its age), the head (gm_ChooseHeadIcon), the job reset (ai_ResetJob) and, for the kinds 2 / 3 / 4 / 0x13,
   0x2a more of a random one of the skills 2 .. 4 */
unsigned short gm_CreateCharacter(int type, int a2, int a3, unsigned short a4,
                                  struct AIBLD *a5, unsigned a6, int a7,
                                  int a8) {
  int idx, i, k, w, r, n, mx1, mx2, v;
  AICHAR *c;
  AICHAR *p1;
  AICHAR *p2;
  GVAVATAR *av;
  AIFIN *rec;
  float f, a, l, life, rr;
  unsigned char *t;
  char buf[0x400];

  for (idx = 0; idx < 0x300; idx++)
    if (ai_Chars[idx].id == 0xffff)
      break;
  if (idx == 0x300)
    for (idx = 0; idx < 0x300; idx++)
      if (ai_Chars[idx].kind == 0xf)
        break;
  if (ai_Chars[idx].kind == 0xf)
    ai_CharCount--;
  if (idx == 0x300)
    return 0xffff;
  c = &ai_Chars[idx];
  memset(&ai_Chars[idx], 0, sizeof(AICHAR));
  ai_Chars[idx].netId = -1;
  ai_Chars[idx].id = 0xffff;
  ai_CharCount++;
  for (i = 0; i < 8; i++)
    ai_Chars[idx].relatives[i] = -1;
  c->id = (unsigned short)idx;
  c->kind = (unsigned char)type;
  c->bld2 = 0;
  c->bld = 0;
  c->v1f0 = 0;
  c->partner = -1;
  c->b215 = 0;
  c->b216 = 0;
  c->b217 = 0;
  c->mask = 1;
  sprintf(buf, "----->SpID= %i playermode= %i", ai_NextObjectId, type);
  c->netId = ai_NextObjectId;
  ai_NextObjectId++;
  c->mood3Rate = 1.0f;
  c->health = 100;
  c->age = (unsigned short)a4;
  c->jobId = (unsigned char)a6;
  c->officeKind = 0;
  c->title = (char)a7;
  c->ownName[0] = 0;
  c->picture = -1;
  c->partyId = -1;
  c->v190 = 4;
  c->money = 0;
  c->level = 1;
  if (c->kind == 3 || c->kind == 0x10 || c->kind == 0x13) {
    c->flags1e8 = 1;
    c->level = 2;
  }
  if (c->kind == 0x10) {
    av = gv_AllocAvatar();
    c->kind = 3;
    if (av != 0) {
      r = util_Random(8);
      c->v1f0 = av->id;
      c->jobId = av->jobId;
      c->sex = av->sex;
      c->faith = av->b00c;
      strcpy(c->first, av->name);
      strcpy(c->family, av->title);
      strcpy(c->ownName, av->ownName);
      memcpy(c->skills, av->skills, sizeof(c->skills));
      memcpy(c->mood, av->mood, sizeof(c->mood));
      c->loyalty = util_RandomF() * 0.5f + 0.25f;
      c->f01c = 1000.0f;
      c->w050 = (unsigned short)ai_NextCharNumber++;
      c->f014 = util_RandomSq() * 7.0f + 30.0f;
      c->f020 = 12.0f;
      c->f010 =
          util_Random((int)(c->f01c * 0.2)) + c->f01c * 0.33f - c->f01c * 0.1f;
      c->f018 = c->f01c;
      if (r < 2)
        c->b217 = 0x58;
      else if (r < 4)
        c->b217 = 0x5c;
      c->b217 =
          r < 6 ? 0xc2 : 0x3c; /* as the original: overrides the two above */
      {
        float life;
        a = (float)c->age;
        if (a > c->f020) {
          l = c->f01c;
          life = c->f014;
          for (n = (int)(a - c->f020); n > 0; n--) {
            float d = life / l;
            l = l - life + d;
          }
          if (!(l > 1.0f))
            l = 1.0f;
          c->f01c = l;
        }
      }
      return c->id;
    }
  }
  if (c->kind == 0x15 || c->kind == 0x16) {
    hmt_Create(c->kind, a2, (unsigned short)a4, c);
    return c->id;
  }
  if (a5 != 0) {
    t = (unsigned char *)ai_BTypesPtr +
        a5->type * 0x24d; /* the type record: its first byte is the kind */
    if (*t != 1) {
      if (*t > 3 && *t < 0x17 && *t != 10 && *t != 0xf && *t != 0x11)
        c->bld = a5;
    } else
      c->bld2 = a5;
  }
  c->level = (c->officeKind != 0) + 1;
  if (type != 6 && type != 7 && type < 10)
    c->b1b0 = (unsigned char)util_Random(8);
  if (a8 == 2)
    c->sex = (unsigned char)util_Random(2);
  else
    c->sex = (unsigned char)a8;
  if (type < 4 || type == 0xb) {
    w = 2;
    if (a7 != 0)
      w = gm_SexForTitle(a7);
    else if (a6 != 0)
      w = gm_SexForJob(a6);
    if (w != 2)
      c->sex = (unsigned char)w;
  }
  p1 = gm_FindChar(a2);
  p2 = gm_FindChar(a3);
  if (p1 != 0 && p2 != 0) {
    c->level = 1;
    if (p1->kind == 6 || p1->kind == 7 || p1->kind == 5) {
      c->faith = p1->faith;
      c->loyalty = p1->loyalty;
      c->b217 = p1->b217;
    } else if (p2->kind == 6 || p2->kind == 7 || p2->kind == 5) {
      c->faith = p2->faith;
      c->loyalty = p2->loyalty;
      c->b217 = p2->b217;
    } else if (p1->level >= p2->level) {
      c->faith = p1->faith;
      c->loyalty = p1->loyalty;
      c->b217 = p1->b217;
    } else {
      c->faith = p2->faith;
      c->loyalty = p2->loyalty;
      c->b217 = p2->b217;
    }
    for (i = 0; i < 14; i++) {
      f = util_RandomF();
      c->mood[i][0] = (float)(1.0 - f) * p2->mood[i][0] + f * p1->mood[i][0];
      rr = util_Random(10);
      c->mood[i][2] = rr + 900.0;
      c->mood[i][1] = c->mood[i][0] * 0.001;
    }
    c->mood[13][0] = (util_RandomF() + 2.0) * 8.0;
    c->mood[13][1] = c->mood[13][0] * 0.001;
    /* the best skill of either parent */
    mx1 = 0;
    mx2 = 0;
    for (k = 1; k < 5; k++) {
      if (p1->skills[k] > p1->skills[mx1])
        mx1 = k;
      if (p2->skills[k] > p2->skills[mx2])
        mx2 = k;
    }
    for (i = 0; i < 5; i++) {
      f = util_RandomF();
      if (i == mx2)
        c->skills[i] = (unsigned char)(p2->skills[i] * 0.5f);
      else if (i == mx1)
        c->skills[i] = (unsigned char)(p1->skills[i] * 0.5f);
      else
        c->skills[i] = (unsigned char)(((float)(1.0 - f) * p2->skills[i] +
                                        p1->skills[i] * f) *
                                       0.5f);
    }
    c->relatives[1] = a2;
    c->relatives[2] = a3;
    for (k = 3; k < 8; k++)
      c->relatives[k] = -1;
    /* entered as a child of both parents: the first free child place or one of a dead child (kind 0xf) */
    for (k = 3; k < 8; k++) {
      if (p1->relatives[k] == -1) {
        p1->relatives[k] = c->netId;
        break;
      }
      if (gm_FindChar(p1->relatives[k])->kind == 0xf) {
        p1->relatives[k] = c->netId;
        break;
      }
    }
    for (k = 3; k < 8; k++) {
      if (p2->relatives[k] == -1) {
        p2->relatives[k] = c->netId;
        break;
      }
      if (gm_FindChar(p2->relatives[k])->kind == 0xf) {
        p2->relatives[k] = c->netId;
        break;
      }
    }
    c->pregnancy = 0;
    if (p2->kind == 6 || p2->kind == 7 || p2->kind == 5) {
      c->w050 = p2->w050;
      c->generation = p2->generation + 1;
      c->ref54 = p2->ref54;
    } else {
      c->w050 = p1->w050;
      c->generation = p1->generation + 1;
      c->ref54 = p1->ref54;
    }
    c->f01c = 1000.0f;
    c->f014 =
        (util_RandomSq() * 7.0f + 30.0f) * 0.6f + (p2->f014 + p1->f014) * 0.2;
    c->f020 = 12.0f;
    c->f010 =
        util_Random((int)(c->f01c * 0.2)) + c->f01c * 0.33f - c->f01c * 0.1f;
    c->f018 = c->f01c;
    for (i = 0; i < 0x300; i++) {
      f3gmt_Relations_tbl[i][c->id] = (char)(util_Random(0x40) - 0x20);
      ai_RelationMem_arr[i][c->id] = 0;
      f3gmt_Relations_tbl[c->id][i] = (char)(util_Random(0x40) - 0x20);
      ai_RelationMem_arr[c->id][i] = 0;
    }
    f3gmt_Relations_tbl[c->id][p1->id] = 0x7f - util_Random(0x20);
    f3gmt_Relations_tbl[p1->id][c->id] = 0x7f - util_Random(0x20);
    f3gmt_Relations_tbl[c->id][p2->id] = 0x7f - util_Random(0x20);
    f3gmt_Relations_tbl[p2->id][c->id] = 0x7f - util_Random(0x20);
  } else {
    c->jobId = (unsigned char)a6;
    c->officeKind = 0;
    c->title = (char)a7;
    w = gm_TitleGroup((unsigned char)a6);
    r = util_Random(8);
    if (c->kind != 3) {
      if (w == 0xb || w == 0xc)
        c->b217 = r >= 4 ? 0x56 : 0x4e;
      else if (r < 3)
        c->b217 = 0x3e;
      else
        c->b217 = r < 6 ? 0x56 : 0x4e;
    } else if (w == 0xb || w == 0xc) {
      if (r < 3)
        c->b217 = 0x58;
      else
        c->b217 = r < 6 ? 0x5c : 0xc2;
    } else if (r < 3)
      c->b217 = 0x3c;
    else
      c->b217 = r < 6 ? 0x5c : 0x58;
    for (i = 0; i < 14; i++) {
      c->mood[i][0] = util_RandomF() * (gm_MoodRanges[w * 0x1c + i * 2 + 1] -
                                        gm_MoodRanges[w * 0x1c + i * 2]) +
                      gm_MoodRanges[w * 0x1c + i * 2];
      rr = util_Random(10);
      c->mood[i][2] = rr + 900.0;
      c->mood[i][1] = c->mood[i][0] * 0.001;
    }
    c->mood[13][0] = (util_RandomF() + 2.0) * 8.0;
    c->mood[13][1] = c->mood[13][0] * 0.001;
    for (i = 0; i < 0x300; i++) {
      f3gmt_Relations_tbl[i][c->id] = (char)(util_Random(0x40) - 0x20);
      ai_RelationMem_arr[i][c->id] = 0;
      f3gmt_Relations_tbl[c->id][i] = (char)(util_Random(0x40) - 0x20);
      ai_RelationMem_arr[c->id][i] = 0;
    }
    c->faith = (unsigned char)util_Random(2);
    c->loyalty = util_RandomF() * 0.5f + 0.25f;
    if (a7 != 0 && a6 == 0) {
      for (i = 0; i < 5; i++)
        c->skills[i] =
            gm_RandomAge(gm_TitleTalents[(unsigned char)c->title].skills[i]);
    } else {
      for (i = 0; i < 5; i++)
        c->skills[i] = gm_RandomAge(gm_JobTalents[c->jobId].skills[i]);
    }
    if (type != 6 && type != 7)
      c->level = gm_JobTalents[c->jobId].rank;
    for (i = 0; i < 8; i++)
      c->relatives[i] = -1;
    c->relatives[2] = a3;
    c->generation = 1;
    if (p2 != 0) {
      c->generation = p2->generation + 1;
      for (k = 3; k < 8; k++) {
        if (p2->relatives[k] == -1) {
          p2->relatives[k] = c->netId;
          break;
        }
      }
    }
    if (type != 6 && type != 7 && type != 5) {
      if (type >= 10)
        c->w050 = 0x7fff;
      else
        c->w050 = (unsigned short)ai_NextCharNumber++;
    } else {
      if (ai_NextPlayerNumber >= 0x10)
        return 0xffff;
      c->w050 = (unsigned short)ai_NextPlayerNumber | 0x8000;
      ai_NextPlayerNumber++;
    }
    c->f01c = 1000.0f;
    c->f014 = util_RandomSq() * 7.0f + 30.0f;
    c->f020 = 12.0f;
    c->f010 =
        util_Random((int)(c->f01c * 0.2)) + c->f01c * 0.33f - c->f01c * 0.1f;
    c->f018 = c->f01c;
    util_Random(0x10); /* the server keeps no names */
  }
  util_Random(0x10);
  a = (float)c->age;
  if (a > c->f020) {
    l = c->f01c;
    life = c->f014;
    for (n = (int)(a - c->f020); n > 0; n--) {
      float d = life / l;
      l = l - life + d;
    }
    if (!(l > 1.0f))
      l = 1.0f;
    c->f01c = l;
  }
  memset(&c->flags1b4, 0, 0x10);
  ai_ResetJob(c);
  if (c->kind == 3 || c->kind == 4 || c->kind == 2 || c->kind == 0x13)
    c->skills[2 + util_Random(3)] += 0x2a;
  sprintf(buf, "----->PlayerID= %i PlayerName= %s", ai_NextObjectId, c->first);
  return (unsigned short)idx;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5085b0): a / the divisor of the player slot k, rounded */

int gm_ConvertMoney(int a, unsigned char k) {
  return (int)((double)a / gm_CurrencyRates[PLW54(k) - 0x3d] + 0.5);
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5085f0): a * the factor of the player slot k */

int gm_PlayerFactor(int a, unsigned char k) {
  return gm_CurrencyRates[PLW54(k) - 0x3d] * a;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x508620): the amount a scaled by the rate of the currency object i (gm_CurrencyRates; a
   player slot's currency is the Waehrung object's prototype id at its +0x54) */

int gm_CurrencyFactor(int a, int i) { return gm_CurrencyRates[i - 0x3d] * a; }

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x508640): the amount a divided by the rate of the currency object i (the inverse of gm_CurrencyFactor) */

int gm_CurrencyDivide(int a, int i) { return a / gm_CurrencyRates[i - 0x3d]; }


/* server:0x10017d30, the sum of the amounts of the objects of the list (prototype kind 9, group 1) whose prototype word is
   the currency object the player slot p carries at +0x54 */

int gm_SumSlotAmounts(void *list, unsigned char p) {
  int s;
  AIOBJ *o;

  s = 0;
  o = gm_Query(list, 1, 4, 9);
  if (o) {
    do {
      if (PLW54(p) == o->type)
        s += o->count;
      o = gm_QueryNext();
    } while (o);
  }
  return s;
}


/* removed by /OPT:REF (no server code calls it): src/f3gmt.c's gm_ObjectValue (the exe's 0x5086b0), the value of
   the goods n: the two base values of the building type that makes it (gm_GoodBld; the bytes +0x233 / +0x234 of its
   type record) times 896 / 720, times its production time per unit of a run (workTime / batch). The image's f3gmt
   pool holds 1/720 (double, 0x10024fc0) and 896.0f (0x10024fc8) right after gm_CreateCharacter's 900.0 and before
   gm_ItemPrice's 0.06875f / 2.2f, where gm_ItemPrice alone would emit them after its own: the exe's function between
   the two, gm_ObjectValue, emits exactly 1/720 and 896.0f (the next one, gm_JobWage, needs 0.25 (double), which the
   image lacks) */

float gm_ObjectValue(int n) {
  float f;
  int i;
  unsigned char *t;

  f = 0.0f;
  i = 0;
  t = (unsigned char *)ai_BTypesPtr + gm_GoodBld[n] * 0x24d + 0x233;
  for (; i < 2; i++)
    f += t[i] * 896.0f * 0.0013888888888888887;
  return f * (&ai_Goods[n])->workTime / (&ai_Goods[n])->batch;
}


/* server:0x10017d80, the price of n pieces of the goods item: cached in the prototype (price, the price / 32 of 100 pieces;
   x 1.5 for the class 3). Else computed and cached: the base value (4.0 without a building type that makes it, else
   the two values of its type record +0x233, as gm_ObjectValue) times half its production time per unit
   (workTime / batch); the goods of type 0x17 return that x 2.2 uncached; else the prices of the goods it is made of
   (in[], up to 4, each need[] / batch of them; 0xffff is reported as missing) are added */

float gm_ItemPrice(int item, unsigned char n) {
  AIGOOD *g;
  float s, f, rate;
  int i;
  unsigned char *t;

  g = (&ai_Goods[item]);
  if (g->price != 0) {
    f = (float)(g->price << 5) * n * 0.01f;
    if (g->cls == 3)
      f *= 1.5f;
    return f;
  }
  rate = (float)g->workTime / ((g->batch == 0) + g->batch);
  t = (unsigned char *)ai_BTypesPtr +
      gm_GoodBld[item] * 0x24d; /* its building type's record */
  if (gm_GoodBld[item] != 0) {
    f = 0.0f;
    for (i = 0; i < 2; i++)
      f += t[0x233 + i] * 896.0f * 0.0013888888888888887;
  } else
    f = 4.0f;
  s = rate * (f * 0.5);
  if (g->type == 0x17)
    return s * 2.2f;
  for (i = 0; i < 4; i++) {
    if (g->in[i] == 0)
      break;
    if (g->in[i] != 0xffff)
      s = gm_ItemPrice(g->in[i], n) * g->need[i] / g->batch + s;
  }
  g->price = (int)(s * 0.06875f);
  f = n * s * 0.01f;
  return f * 2.2f;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5089c0): the price of the goods id for the player slot p: the stored price of its stock record (GMSTOCK.price)
   or the base price (gm_ItemPrice at 100) when the block has no record for it */

float gm_GoodsPrice(unsigned id, unsigned char p) {
  int i;
  GMSTOCK *r;

  i = 0;
  r = gm_StockBlocks_abu7[p].goods;
  do {
    if (r->item == id)
      return gm_StockBlocks_abu7[p].goods[i].price;
    i++;
    r++;
  } while (i < 0x55);
  return gm_ItemPrice(id, 100);
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x508cc0): the goods a building b (of the type b[0]) lists after the goods *proto in the goods words of its type
   record (+0x23, the low 15 bits; +0x22 of them searched, 0x40 at most): counts the following ones up to a 0 word or
   one of type 2 / 6 (type 0x21 not counted) and stores their ids at out[1 ..] (out may be 0); 0 when *proto is not
   listed */
int gm_ListObjectsAfter(AIBLD *b, AIOBJ *proto, int *out) {
  AIBTYPE *bt;
  AIGOOD *g;
  int n, i;
  unsigned id;

  n = 0;
  bt = &ai_BTypesPtr[b->type];
  for (i = 0; i < bt->nslots; i++)
    if ((unsigned short)(bt->objs[i] & 0x7fff) == proto->type)
      break;
  if (i >= bt->nslots)
    return 0;
  for (i++; i < 0x40; i++) {
    if (bt->objs[i] == 0)
      break;
    id = bt->objs[i] & 0x7fff;
    g = (&ai_Goods[id]);
    if (g->type == 2 || g->type == 6)
      break;
    if (g->type != 0x21)
      n++;
    if (out != 0)
      out[n] = id;
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x508d70): the building's level (its byte at +0x5c) */

int gm_BuildingLevel(AIBLD *b) { return b->level; }

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509060): up to three carts of the building b: the instance table's objects of the goods kind 0x1d whose cartBld (+0x1c) is the building's id; returns the count and stores the objects in out */

int gm_BuildingCarts(AIBLD *b, AIOBJ **out) {
  int n;
  AIOBJ *o;

  n = 0;
  o = gm_Query(0, 2, 7, 4, 0x1d);
  while (o && n < 3) {
    if (o->bldId == b->id) {
      if (out)
        out[n] = o;
      n++;
    }
    o = gm_QueryNext();
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5090b0): the rank byte (+0x247) of the building b's kind record. The original switches on the kind's class
   (the record's first byte) into case bodies listed by their first class, 2, 4 / 0xb .. 0xd / 0x10 / 0x13, 5 / 7
   and the default, that all return the same byte (VC6 cross-jumps the equal bodies into two: 2 / 5 / 7 and the
   rest) */

int gm_BuildingRank(AIBLD *b) {
  AIBTYPE *bt;

  bt = &ai_BTypesPtr[b->type];
  switch (bt->kind) {
  case gt_WOHNUNG:
    return bt->level;
  case gt_DIEBESGILDE:
  case gt_WALDSTUECK:
  case gt_STEINBRUCH:
  case gt_MINE:
  case gt_RAEUBERLAGER:
  case gt_STADTWACHE:
    return bt->level;
  case gt_GELDLEIHE:
  case gt_KIRCHE:
    return bt->level;
  default:
    return bt->level;
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509120): 1 when the rank of the building c (gm_BuildingRank) fits the limit that the kind rank of the
   building b (+0x247) sets: 1 allows c's rank below 2, 2 below 3, 3 up to 7, anything else only 0; the
   gate of the burglary window (ai_BurglaryWindow on the player's building) */

int gm_BuildingRankGate(AIBLD *b, AIBLD *c) {
  char *p;
  int r, lim;

  lim = 0;
  p = (char *)ai_BTypesPtr + (unsigned)b->type * 0x24d;
  r = gm_BuildingRank(c);
  if (p[0x247] == 1)
    lim = 1;
  else if (p[0x247] == 2)
    lim = 2;
  else if (p[0x247] == 3)
    lim = 7;
  return lim >= r;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x5093a0): the sum over the building kind `kind` alone (the same as gm_BuildingSkill's, without the query for
   the instance): of the kind record's 0x40 object slots (+0x23) those whose skill byte (+0x1a3) is k add
   their value (+0x1e3) */

int gm_BuildingKindSkill(int kind, unsigned k) {
  AIBTYPE *p;
  int i, s;
  unsigned short *slot;

  i = 0;
  p = &ai_BTypesPtr[kind];
  s = 0;
  slot = p->objs;
  do {
    if ((*slot & 0x7fff) != 0 && p->objClass[s] == k)
      i += p->objValue[s];
    s++;
    slot++;
  } while (s < 0x40);
  return i;
}


/* server:0x10017f10, the value of the building b at the level (percent): its type's base value x 0xf00 plus the price (gm_ItemPrice) of its equipment: each object of the type's list of the kinds 2 / 6 that the building holds, and the objects listed after it (up to the next kind 2 / 6) held inside that one; the sum times level / 100 */

int gm_EquipmentValue(AIBLD *b, int level) {
  char k, found;
  int i;
  unsigned id;
  AIOBJ *holder, *o;
  unsigned short *w;
  AIBTYPE *t;
  AIGOOD *g;
  int value;

  holder = 0;
  found = 0;
  t = &ai_BTypesPtr[b->type];
  value = t->baseValue * 0xf00;
  i = 0;
  w = &t->objs[1];
  do {
    if (w[-1] == 0)
      break;
    id = w[-1] & 0x7fff;
    g = (&ai_Goods[id]);
    if (!found) {
      if (g->type == 2 || g->type == 6) {
        holder = gm_Query(b->objList, 1, 0, id);
        if (holder != 0) {
          value += gm_ItemPrice(holder->type, holder->fill);
          if (i < 0x3f && (k = (&ai_Goods[*w & 0x7fff])->type) != 2 && k != 6)
            found = 1;
        }
      }
    } else if (holder != 0) {
      o = gm_Query(holder->list, 1, 0, id);
      if (o != 0)
        value += gm_ItemPrice(o->type, o->fill);
      if (i < 0x3f && ((k = (&ai_Goods[*w & 0x7fff])->type) == 2 || k == 6))
        found = 0;
    }
    i++;
    w++;
  } while (i < 0x40);
  return (int)(value * (level * 0.01f));
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509c80): the worth of the building b's owner: the value of the owning character's goods (gm_GetGoodsValue) when it is a person (kind below 10), plus with flag the prices (gm_GoodsPrice for the own player) of the goods in the building's stall (its first object 0x2a) */

int gm_OwnerWorth(AIBLD *b, int flag) {
  AIBLD *bld = b;
  unsigned short id;
  int v;
  AIOBJ *stall, *o;

  v = 0;
  id = bld->owner;
  if (id != 0xffff && ai_Chars[id].kind < 10)
    v = gm_GetGoodsValue(&ai_Chars[id]);
  if (flag != 0 && (stall = gm_Query(bld->objList, 2, 6, 0, ob_LAGERFLAECHE)) != 0) {
    o = gm_Query(stall->list, 1, 5);
    while (o != 0) {
      v += gm_GoodsPrice(o->type, ai_OwnPlayer);
      o = gm_QueryNext();
    }
  }
  return v;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509d30): the value of a new building of the kind: its type's base value x 0xf00 plus the price (gm_ItemPrice, 100) of each object of the type's list that is flagged (bit 15); the first argument is the goods' type byte, as the original passes it */

int gm_BuildingKindValue(int kind) {
  unsigned short w;
  unsigned short *p;
  int i;
  AIBTYPE *t;
  AIGOOD *g;
  int value;

  t = &ai_BTypesPtr[kind];
  value = t->baseValue * 0xf00;
  p = t->objs;
  i = 0;
  do {
    w = *p;
    if (w == 0)
      break;
    g = (&ai_Goods[w & 0x7fff]);
    if (w & 0x8000)
      value += gm_ItemPrice((unsigned char)g->type, 100);
    i++;
    p++;
  } while (i < 0x40);
  return value;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509e30): the sum of the amounts of the objects in the list (prototype kind 9, group 1) */

int gm_SumListAmounts(void *list, unsigned char p) {
  int s;
  AIOBJ *o;

  s = 0;
  o = gm_Query(list, 1, 4, 9);
  while (o) {
    s += o->count;
    o = gm_QueryNext();
  }
  return s;
}


/* server:0x10018080, the amount of the character c's objects of the prototype word of the player 0x6f1bc5 */

int gm_GetGoodsValue(AICHAR *c) {
  int s;
  AIOBJ *o;

  s = 0;
  o = gm_Query(c->inventory, 1, 0, PLW54(ai_OwnPlayer));
  while (o) {
    s += o->count;
    o = gm_QueryNext();
  }
  return s;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509eb0): the character c's money: the sum of the amounts (count +0x0e) of its inventory's objects of the prototype kind 9 */

int gm_CharSumAmounts(AICHAR *c) {
  int s;
  AIOBJ *o;

  s = 0;
  o = gm_Query(c->inventory, 1, 4, 9);
  while (o) {
    s += o->count;
    o = gm_QueryNext();
  }
  return s;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509ee0): the amount (count) of the character c's currency: the object of its inventory whose prototype is the city id of the player p (each city has its own money) */

int gm_CharCurrency(AICHAR *c, signed char p) {
  AIOBJ *o;
  int v;

  v = 0;
  o = gm_Query(c->inventory, 1, 0, ai_PlayerSlotsArr[p].moneyGood);
  if (o)
    v = o->count;
  return v;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509f20): the money of the character record at slot c: the sum of the amounts (count +0x0e) of the inventory's
   objects of the prototype kind 9, the record found by its netId (+0x4) through gm_FindChar; -1 when there is none */

int gm_CharMoney(int c) {
  AICHAR *p;
  int s;
  AIOBJ *o;

  p = gm_FindChar(ai_Chars[c].netId);
  if (p == 0)
    return -1;
  s = 0;
  o = gm_Query(p->inventory, 1, 4, 9);
  while (o) {
    s += o->count;
    o = gm_QueryNext();
  }
  return s;
}


/* server:0x100180d0, the value of the goods in the building b's stall (its first object 0x2a): the sum of their prices (gm_ItemPrice of the prototype and fill) */

int gm_StallValue(AIBLD *b) {
  int v;
  AIOBJ *stall, *o;

  v = 0;
  stall = gm_Query((b)->objList, 2, 6, 0, ob_LAGERFLAECHE);
  if (stall) {
    o = gm_Query(stall->list, 1, 5);
    while (o) {
      v += gm_ItemPrice(o->type, o->fill);
      o = gm_QueryNext();
    }
  }
  return v;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x509ff0): the character that owns the object o: the character of its holderId (+0x0a), else the master
   (+0x25) of the building holding it, else 0 (VC6 packs the found character c into o's dead argument slot) */

AICHAR *gm_ObjectOwnerChar(AIOBJ *o) {
  AIBLD *b;
  AICHAR *c;

  gm_FindById(&b, 0, &c, o->holderId);
  if (c == 0) {
    if (b != 0 && b->masterId != 0xffff)
      return &ai_Chars[b->masterId];
    c = 0;
  }
  return c;
}


/* server:0x10018140, the same with the owner word (+0x27) */

AICHAR *gm_ObjectBuildingOwner(AIOBJ *o) {
  AIBLD *b;
  AICHAR *c;

  gm_FindById(&b, 0, &c, o->holderId);
  if (c == 0) {
    if (b != 0 && b->owner != 0xffff)
      return &ai_Chars[b->owner];
    c = 0;
  }
  return c;
}
/* server:0x100181a0, the character number of the owner of the object o: the id (+0x00) of the character holding
   it (holderId +0x0a), else the owner word (+0x27) of the building holding it, else 0xffff */

unsigned short gm_ObjectOwnerNo(AIOBJ *o) {
  AIBLD *b;

  gm_FindById(&b, 0, (AICHAR **)&o, o->holderId);
  if (o != 0)
    return o->id;
  if (b != 0)
    return b->owner;
  return 0xffff;
}
/* server:0x100181e0, the building that holds the object o, through any objects holding it in turn: its holder's id (ownerId) is looked up (gm_FindById) until a building is found; 0 when a character holds it or an id is unknown */

AIBLD *gm_ObjectBuilding(AIOBJ *o) {
  int id;
  AIBLD *bld;
  AIOBJ *holder;
  AICHAR *chr;

  id = o->ownerId;
  while (id != -1) {
    if (gm_FindById(&bld, &holder, &chr, id) == 0)
      break;
    if (bld != 0)
      return bld;
    if (chr != 0)
      break;
    if (holder != 0)
      id = holder->ownerId;
  }
  return 0;
}


/* server:0x10018240, the worth of the character id: its objects (0x509e60) plus the buildings it owns (query kind 3 of the owner): 0x509b10 and 0x509f80 per building; -1 for a free slot */

int gm_GetWorth(unsigned short id) {
  int v;
  AIBLD *bl;
  AICHAR *c;

  if (id >= 0x300)
    return -1;
  c = &ai_Chars[id];
  if (c->id == 0xffff)
    return -1;
  v = gm_GetGoodsValue(c);
  for (bl = gm_BuildQuery(1, 3, id); bl != 0; bl = gm_BuildNext()) {
    v += gm_EquipmentValue(bl, bl->level);
    v += gm_StallValue(bl);
  }
  return v;
}


/* server:0x100182c0, the first character of the kinds 6 / 7 / 1 / 2 with a job (jobId) whose building (bld) is m; 0 when none
   or m is 0 */

struct AICHAR *gm_FindCharacterByMaster(AIBLD *m) {
  AICHAR *found = 0;
  int i;

  if (m == 0)
    return found;
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].jobId != 0 && ai_Chars[i].bld == m &&
        (ai_Chars[i].kind == 6 || ai_Chars[i].kind == 7 ||
         ai_Chars[i].kind == 1 || ai_Chars[i].kind == 2)) {
      found = &ai_Chars[i];
      break;
    }
  }
  return found;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50aa00): the goods list of the stall object 0x1dd held by the object c, in gm_BuildingGoodsList's out record:
   out[0] the stall's capacity (lvl1c), out[1] the number of entries, per entry its stock (gm_ListStock) at
   out[2 + n], its item at the shorts from out[0x12], its count at out[0x1a + n]; out[0x2a] / [0x2b] the stock and
   count sums, out[0x2c] the goods' value (gm_ItemPrice at 100 times the count), out[0x2d] the stall; 0 when c
   holds no stall */

int gm_StallGoodsList(AIOBJ *c, AIRECIPE *out) {
  AIOBJ *stall, *o;

  memset(out, 0, sizeof(*out));
  stall = gm_Query(c->list, 1, 0, ob_LAGERFLAECHE_TRANSPORT);
  if (stall == 0)
    return 0;
  o = gm_Query(stall->list, 1, 5);
  out->n = stall->lvl1c;
  while (o) {
    out->amount[out->count] = o->count;
    out->max[out->count] = gm_ListStock(stall, o->type);
    out->stockSum += out->max[out->count];
    out->amountSum += o->count;
    out->item[out->count] = o->type;
    out->count++;
    out->value = (int)(gm_ItemPrice(o->type, 100) * o->count + out->value);
    o = gm_QueryNext();
  }
  out->stall = stall;
  return 1;
}


/* server:0x10018330, the amount of the object o in the list object l: minus one for the stall objects 0x2a / 0x116 / 0x1db / 0x1dc (the stall itself) */

int gm_ListAmount(AIOBJ *l, AIOBJ *o) {
  short k;

  k = l->type;
  if (k != ob_LAGERFLAECHE && k != ob_LAGERFLAECHE_ALLGEMEIN && k != ob_IMPORTLAGER && k != ob_EXPORTLAGER)
    return o->count;
  return o->count - 1;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50ab20): the amount (0x50aaf0) of the object id in the list of l */

int gm_ListAmountById(AIOBJ *l, int id) {
  AIOBJ *o;

  o = gm_Query(l->list, 1, 0, id);
  if (o == 0)
    return 0;
  return gm_ListAmount(l, o);
}


/* server:0x10018360, the stock a list object l holds: (amount + 2) * 5 for the stall 0x1dd, 0x50 for 3, else 0x14 per amount */

int gm_ListStock(AIOBJ *l, int id) {
  if (l->type == ob_LAGERFLAECHE_TRANSPORT)
    return (l->count + 2) * 5;
  if (l->count == 3)
    return 0x50;
  return l->count * 0x14;
}
/* server:0x10018390, how many of the goods id the stall object l can still take, at most n: the room left on its stock
   (gm_ListStock less the amount it holds) when it holds the goods already; else none when its places are full,
   counting in a stall 0x2a only the goods of the same group (the goods of the type 0x17 / 0x25 against cap[0], the
   others against cap[1]; in a building of the class 2 only the type 0x17 is that group), in another stall all
   goods against cap[0]; else the stock, at most n */

int gm_FreeCapacity(AIOBJ *s, int id, int n) {
  unsigned char *b;
  AIOBJ *o;
  AIGOOD *g;
  int cls2, stock, held, cnt, grp;

  b = (unsigned char *)gm_ObjectBuilding(s);
  if (b == 0)
    return 0;
  cls2 = gm_BuildingClass(*b) == 2;
  stock = gm_ListStock(s, id);
  o = gm_Query(s->list, 1, 0, id);
  if (o != 0) {
    held = gm_ListAmount(s, o);
    if (stock - held > n)
      return n;
    return stock - held;
  }
  g = (&ai_Goods[id]);
  if (cls2)
    grp = g->type == 0x17;
  else
    grp = g->type == 0x17 || g->type == 0x25;
  if (s->type == ob_LAGERFLAECHE) {
    cnt = 0;
    for (o = gm_Query(s->list, 1, 5); o != 0; o = gm_QueryNext()) {
      g = (&ai_Goods[o->type]);
      if (cls2) {
        if (grp) {
          if (g->type == 0x17)
            cnt++;
        } else if (g->type != 0x17)
          cnt++;
      } else {
        if (grp) {
          if (g->type == 0x17 || g->type == 0x25)
            cnt++;
        } else if (g->type != 0x17 && g->type != 0x25)
          cnt++;
      }
    }
    if (grp) {
      if (cnt >= s->cap[0])
        return 0;
    } else if (cnt >= s->cap[1])
      return 0;
  } else {
    cnt = 0;
    for (o = gm_Query(s->list, 1, 5); o != 0; o = gm_QueryNext())
      cnt++;
    if (cnt >= s->cap[0])
      return 0;
  }
  if (stock < n)
    return stock;
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50acf0): how many of the goods id the stall object l can still take, at most n, as gm_FreeCapacity without the
   goods groups: the room left on its stock (gm_ListStock less the held object's count) when it holds the goods
   already; else none when its goods fill cap[0], else the stock */

int gm_FreeStallCapacity(AIOBJ *s, int id, int n) {
  AIOBJ *o;
  AIGOOD *g;
  int stock, cnt;

  stock = gm_ListStock(s, id);
  o = gm_Query(s->list, 1, 0, id);
  if (o != 0) {
    if (stock - o->count > n)
      return n;
    return stock - o->count;
  }
  cnt = 0;
  for (o = gm_Query(s->list, 1, 5); o != 0; o = gm_QueryNext()) {
    /* @original: an unused goods record per object (gm_FreeCapacity's group count without its tests); the
       dead g leaves no code but makes cnt outrank stock for the callee-saved registers; no plain spelling
       found (for-init / while / else-block like gm_FreeCapacity's: shape 32; cap <= cnt, cap - cnt <= 0,
       an early return in the loop, a ternary tail, held in cnt or stock -= count: all further) */
    g = &ai_Goods[o->type];
    cnt++;
  }
  if (cnt >= s->cap[0])
    return 0;
  if (stock < n)
    return stock;
  return n;
}


/* server:0x10018500, how many of the object id the character c may take (n wanted, at most 3 of one kind, at most 5 kinds); only the kinds 8 0xc 0x12 0x19 0x22 0x20 0x27 count (kind 9: n), none of the 0x179 / 0x17a and none that the town forbids (0x4cd9d0) for the kinds 6 / 7 */

int gm_TakeableCount(AICHAR *c, int proto, int n) {
  AICHAR *ch;
  int found, kinds, v;
  int counted[8] = {8, 0xc, 0x12, 0x19, 0x22, 0x20, 0x27, 0};
  int i;
  AIGOOD *g;
  AIOBJ *o;
  AIOBJ *w;

  found = 0;
  g = (&ai_Goods[proto]);
  v = 0;
  if (g->type == 9)
    return n;
  for (i = 0; counted[i] != 0; i++)
    if (counted[i] == (unsigned char)g->type) {
      found = 1;
      break;
    }
  ch = c;
  if (((ch->kind == 6 || ch->kind == 7) && ai_FindWeaponRecord(proto) != 0) ||
      proto == ob_KOERNERMAHZEIT || proto == ob_DUENNBIER || !found)
    return 0;
  o = gm_Query(ch->inventory, 1, 0, proto);
  if (o != 0) {
    ai_FindWeaponRecord(proto);
    if (o->count + n > 3)
      v = 3 - o->count;
    else
      v = n;
  } else {
    kinds = 0;
    w = gm_Query(ch->inventory, 1, 5);
    if (w != 0) {
      do {
        if ((&ai_Goods[w->type])->type != 9)
          kinds++;
        w = gm_QueryNext();
      } while (w != 0);
    }
    if (kinds < 6) {
      v = n > 3 ? 3 : n;
    }
  }
  return v < 0 ? 0 : v;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50b010): the first building of the class n (1 .. 5: the types 0xf, 0x17 .. 0x1a); 0 for 6 / 7 */

AIBLD *gm_FirstBuilding(int n) {
  AIBLD *r;

  r = 0;
  switch (n) {
  case 1:
    r = gm_BuildQuery(1, 5, gt_RATHAUS);
    break;
  case 6:
  case 7:
    return 0;
  case 2:
    r = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_PARFUMEURE);
    break;
  case 3:
    r = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_SCHMIEDE);
    break;
  case 4:
    r = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_STEINMETZ);
    break;
  case 5:
    r = gm_BuildQuery(1, 5, gt_ZUNFTHAUS_TISCHLER);
    break;
  }
  return r;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50b090): the class number (out) of the building kind k: 1 for 0xf, 2 .. 5 for 0x17 .. 0x1a (returns 1), 6 / 7 / 7 for 7 / 4 / 0x10 (returns 0) */

int gm_ResearchClass(int k, int *out) {
  int r;

  r = 1;
  switch ((unsigned char)ai_BTypesPtr[k].kind) {
  case gt_RATHAUS:
    *out = 1;
    break;
  case gt_ZUNFTHAUS_PARFUMEURE:
    *out = 2;
    break;
  case gt_ZUNFTHAUS_SCHMIEDE:
    *out = 3;
    break;
  case gt_ZUNFTHAUS_STEINMETZ:
    *out = 4;
    break;
  case gt_ZUNFTHAUS_TISCHLER:
    *out = 5;
    break;
  case gt_KIRCHE:
    *out = 6;
    r = 0;
    break;
  case gt_DIEBESGILDE:
    *out = 7;
    r = 0;
    break;
  case gt_RAEUBERLAGER:
    *out = 7;
    r = 0;
    break;
  default:
    r = 0;
  }
  return r;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50b170): the rank (1 = best) of the character c by the sum given to the church (plus d) among the living persons (kind below 10); 0 for a c out of range */

int gm_DonationRank(int c, int d) {
  int r, i, s;

  r = 1;
  if (c >= 0 && c < 0x300) {
    s = ai_Chars[c].donated + d;
    for (i = 0; i < 0x300; i++) {
      if (s <= ai_Chars[i].donated && ai_Chars[i].id != 0xffff &&
          ai_Chars[i].kind < 10 && i != c)
        r++;
    }
    return r;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50b1e0): the five characters (in use, kind below 10) who gave the church the most: ids[0 .. 4] (0xffff = none) and their sums sc[0 .. 4], best first */

void gm_DonationTop5(unsigned *ids, int *sc) {
  int i, j;

  for (i = 0; i < 5; i++) {
    ids[i] = 0xffff;
    sc[i] = 0;
  }
  for (i = 0; i < 0x300; i++) {
    if (ai_Chars[i].netId != 0xffffffff && ai_Chars[i].kind < 10 &&
        ai_Chars[i].donated > sc[4]) {
      sc[4] = ai_Chars[i].donated;
      ids[4] = ai_Chars[i].id;
      for (j = 3; j > -1; j--) {
        if (ai_Chars[i].donated <= sc[j] || ai_Chars[i].kind >= 10)
          break;
        sc[j + 1] = sc[j];
        ids[j + 1] = ids[j];
        sc[j] = ai_Chars[i].donated;
        ids[j] = ai_Chars[i].id;
      }
    }
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50c520): the opinion of the character a of the character b (0x7f for oneself) */

int gm_Opinion(int a, int b) {
  if (a == b)
    return 0x7f;
  return f3gmt_Relations_tbl[a][b];
}


extern GMBLOCK gm_StockBlocks_abu7[5];


/* server:0x10018690, sets the amount of every object in the first object (0xff) of the buildings of the type 0x1e to 2 */

void gm_ResetStock(void) {
  AIBLD *b;
  AIOBJ *l, *o;

  b = gm_BuildQuery(1, 0, gb_WALDSTUECK);
  while (b != 0) {
    l = gm_Query(b->objList, 1, 0, ob_POTENTIAL);
    if (l != 0) {
      o = gm_Query(l->list, 1, 5);
      while (o != 0) {
        if (o->count != 2)
          o->count = 2;
        o = gm_QueryNext();
      }
    }
    b = gm_BuildNext();
  }
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50ccd0): 1 when the character c (flag b1b1 set) owns no home: none of the 0x100 buildings has a type of
   the class 4 and the owner's netId (+0x65) equal to c's netId */

int gm_Homeless(AICHAR *c) {
  int i;
  AIBLD *b;

  if (c->heldRounds == 0)
    return 0;
  b = ai_lpBuildings;
  for (i = 0; i < 0x100; i++) {
    if (b->type != 0 && ai_BTypesPtr[b->type].kind == gt_DIEBESGILDE &&
        b->ownerNetId == (int)c->netId)
      return 0;
    b++;
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50cf60): the number of the kitchen / bath objects (0x27a, 0x27b, 0x292) the building b has: 1 plus one
   per prototype found in its object list */

int gm_BathObjectCount(AIBLD *b) {
  int n;
  AIBLD *bld;

  bld = b;
  n = 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_SIPPENBILDNIS) != 0)
    n = 2;
  if (gm_Query(bld->objList, 2, 6, 0, ob_SIPPENCHRONIK) != 0)
    n = n + 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_GIFTDOLCHSAMMLUNG) != 0)
    n = n + 1;
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50cfd0): the number of the curse objects (0x274, 0x27e, 0x28e, 0x291) the building b has: 2 plus one per
   prototype found in its object list (the count gm_BathObjectCount keeps for the kitchen / bath) */

int gm_CurseObjectCount(AIBLD *b) {
  int n;
  AIBLD *bld;

  bld = b;
  n = 2;
  if (gm_Query(bld->objList, 2, 6, 0, ob_STEIN_DER_STRAFE) != 0)
    n = 3;
  if (gm_Query(bld->objList, 2, 6, 0, ob_SPUCKNAPF) != 0)
    n = n + 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_FAULIGES_GEBISS) != 0)
    n = n + 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_KNOCHENFEUER) != 0)
    n = n + 1;
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50d060): the trial building's kind (the trial of the event 0xa0, 0x5741f0): 1, plus one for each of the
   trial objects it holds (the 0x285 gives 2, the 0x288 one more, so 3 with both) */

int gm_TrialBuildingKind(AIBLD *b) {
  AIBLD *bld;
  int n;

  bld = b;
  n = 1;
  if (gm_Query(bld->objList, 2, 6, 0, ob_ZIGEUNER_SCHEMEL) != 0)
    n = 2;
  if (gm_Query(bld->objList, 2, 6, 0, ob_LIEGEKISSEN) != 0)
    n = n + 1;
  return n;
}

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x50d0b0): the number of curse victims the building b offers (the range of the strength slider of the curse
   target window, 0x5d90e0): 4, 7 with the curse object 0x284, plus 3 with the 0x289 */

int gm_CurseTargetCount(AIBLD *bld) {
  int n;

  n = 4;
  if (gm_Query(bld->objList, 2, 6, 0, ob_MANUSKRIPTSAMMLUNG) != 0)
    n = 7;
  if (gm_Query(bld->objList, 2, 6, 0, ob_BUECHERSTAPEL) != 0)
    n = n + 3;
  return n;
}


/* the unit's data in the original's order: .rdata gm_MoodRanges 0x5ee160 (the first named constant after f3gm.c's
   literals); .data the plain block gm_DayStartHours 0x617830 .. gm_CurrencyRates, then the strings (the allocation tags
   "f3_gm:lp.." and the rank log format are literals of the run);
   .bss ai_NextCharNumber 0x6f1bb8 .. gm_QueryCursor (after f3gm.c's gm_HomeSearchStart 0x6f1bb4); the common rows only
   this unit reads */
float gm_DayStartHours[] = {8.0f, 7.0f, 8.0f, 9.0f};   /* server:0x1002aea0 */
float gm_DayEndHours[] = {20.0f, 21.0f, 20.0f, 19.0f}; /* server:0x1002aeb0 */
GMDISEASE gm_Diseases[10] = {{0, 0.0f, 1},   {1, 40.0f, 16}, {2, 15.0f, 16},
                             {3, 20.0f, 16}, {4, 10.0f, 4},  {5, 0.0f, 8},
                             {6, 8.0f, 8},   {7, 5.0f, 8},   {8, 3.0f, 4},
                             {9, 12.0f, 16}}; /* server:0x1002aec0, the disease kinds */
/* clang-format off */
GMSTOCK gm_DefaultStock[0x55] = {  /* server:0x1002af38, the template of the 0x55 goods records (gm_InitPlayerRecord, gm_AllocRaum) */
    { ob_BESCHLAG, { 0 }, 0, 5.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE, { 0 }, { { { 18, { 0 }, 12.0f }, { 21, { 0 }, 12.0f }, { 7, { 0 }, 6.0f } } } },
    { ob_SILBERRING, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_RAPIER, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_SILBERKETTE, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_GROSSSCHWERT, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_GOLDKETTE, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_GUERTEL_DER_METAPHYSIK, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_ZAPFEN, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE, { 0 }, { { { 21, { 0 }, 0.0f }, { 14, { 0 }, 6.0f }, { 8, { 0 }, 12.0f }, { 22, { 0 }, 6.0f } } } },
    { ob_GEHSTOCK, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_SCHUTZKREUZ, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_KAMM, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_PISTOLE, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_STAB_DES_EDELMANNS, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_ARMBRUST, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_TISCHLER_SCHMIEDE },
    { ob_SCHLEIFPAPIER, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT, { 0 }, { { { 18, { 0 }, 6.0f }, { 21, { 0 }, 6.0f }, { 20, { 0 }, 6.0f }, { 7, { 0 }, 6.0f } } } },
    { ob_SCHLEIFSTEIN, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_STEINKREISEL, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_STEINSOLDAT, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_SCHIEFERTAFEL, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_DIAMANT, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_GLUECKSSTEIN, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_POLITUR, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER, { 0 }, { { { 18, { 0 }, 6.0f }, { 21, { 0 }, 6.0f }, { 20, { 0 }, 6.0f }, { 7, { 0 }, 6.0f } } } },
    { ob_BLUME_DER_ZWIETRACHT, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_GIFTDOLCH, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_DARTAGNANS_DUFT, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_MOSCHUSDUFT, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_HEILGENDUFT, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_SCHATTENDOLCH, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_FARBE, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER, { 0 }, { { { 18, { 0 }, 7.0f }, { 20, { 0 }, 6.0f }, { 7, { 0 }, 5.0f }, { 14, { 0 }, 6.0f } } } },
    { ob_AUSDAUERTRANK, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_BOMBE, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_LEBENSELEXIR, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_TOPFGRANATE, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_KROETENSCHLEIM, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_UNKENDUNK, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_PARFUM_KRAEUTER },
    { ob_WEINGEIST, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT, { 0 }, { { { 14, { 0 }, 7.0f }, { 8, { 0 }, 7.0f }, { 22, { 0 }, 7.0f } } } },
    { ob_KOERNERMAHZEIT, { 0 }, 0, 12.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_DUENNBIER, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_STARKBIER, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_FAHNENBRAEU_PILSENER, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_SCHAEDELBRAND, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_KRAEUTERSCHNAPPS, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_STEINMETZ_WIRT },
    { ob_EISEN, { 0 }, 0, 50.0f, -1, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 18, { 0 }, 26.0f }, { 21, { 0 }, 8.0f }, { 14, { 0 }, 4.0f }, { 8, { 0 }, 6.0f } } } },
    { ob_SILBER, { 0 }, 0, 30.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 10, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 18, { 0 }, 10.0f }, { 21, { 0 }, 10.0f } } } },
    { ob_GOLD, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 10, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 18, { 0 }, 2.0f }, { 21, { 0 }, 2.0f }, { 20, { 0 }, 8.0f }, { 7, { 0 }, 4.0f } } } },
    { ob_EDELSTEIN, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 10, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 18, { 0 }, 2.0f }, { 20, { 0 }, 2.0f } } } },
    { ob_KIEFERNBRETT, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 21, { 0 }, 26.0f }, { 7, { 0 }, 38.0f } } } },
    { ob_BUCHENBRETT, { 0 }, 0, 15.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 21, { 0 }, 28.0f }, { 7, { 0 }, 26.0f } } } },
    { ob_EICHENBRETT, { 0 }, 0, 20.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 18, { 0 }, 8.0f }, { 21, { 0 }, 20.0f }, { 20, { 0 }, 4.0f } } } },
    { ob_ZIEGEL, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 20, { 0 }, 18.0f } } } },
    { ob_GRANIT, { 0 }, 0, 40.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 20, { 0 }, 28.0f }, { 8, { 0 }, 2.0f } } } },
    { ob_SCHIEFER, { 0 }, 0, 25.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, ob_MARKTSTAND_ROHSTOFFE, { 0 }, { { { 20, { 0 }, 8.0f } } } },
    { ob_PAPIER, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_KIRCHE, { 0 }, { { { 7, { 0 }, 12.0f } } } },
    { ob_GEDICHT, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_UEBER_TALENTE_I, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_HASSTIRADE, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_BRIEF_AUS_ROM, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_LAGERPLAN, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_UEBER_TALENTE_II, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_KIRCHE },
    { ob_MOSCHUS, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 40, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR, { 0 }, { { { 14, { 0 }, 13.0f }, { 8, { 0 }, 13.0f } } } },
    { ob_GERSTE, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 30, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR, { 0 }, { { { 22, { 0 }, 46.0f } } } },
    { ob_ROGGEN, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 30, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR, { 0 }, { { { 22, { 0 }, 50.0f } } } },
    { ob_WOLLE, { 0 }, 0, 10.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 30, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR, { 0 }, { { { 32, { 0 }, 60.0f } } } },
    { 0, { 0 }, 0, 25.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 20, 0, 0.0f, 0, { 0 }, { { { 0, { 0 }, 8.0f } } } },
    { ob_ECTOPLASMA, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_OKKULT, { 0 }, { { { 29, { 0 }, 12.0f } } } },
    { ob_KNOCHENARMREIF, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_SCHAEDELKERZE, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_HEXERDOKUMENT_I, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_DUNKLER_VERFALL, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_HEXERDOKUMENT_II, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_NEKROMANTENROBE, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_TUCH, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR, { 0 }, { { { 32, { 0 }, 12.0f } } } },
    { ob_WARME_SOCKEN, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_WOLLUMHANG, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_LEDERWAMS, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_WAFFENROCK, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_GOLDGEWIRKTE_SCHAERPE, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_ZAUBERHUT, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_IMPORTEUR },
    { ob_LEDER, { 0 }, 0, 50.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 15, 0, 0.0f, ob_MARKTSTAND_OKKULT, { 0 }, { { { 32, { 0 }, 12.0f }, { 31, { 0 }, 12.0f } } } },
    { ob_FLOETE, { 0 }, 0, 6.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_WEIDENRUTE, { 0 }, 0, 3.0f, 0, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_HYPNOSEPENDEL, { 0 }, 0, 2.0f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_DORNROESCHENSPINDEL, { 0 }, 0, 1.5f, 40, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_KRISTALLKUGEL_OBJEKT, { 0 }, 0, 1.2f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT },
    { ob_VOODOOPUPPE, { 0 }, 0, 1.0f, 80, { 0, 0, 0, 0 }, 0.0f, 0.0f, 0, { 0 }, 0.0f, 0, 0, 0.0f, ob_MARKTSTAND_OKKULT }
};
/* clang-format on */
/* clang-format off */
G7GRP gm_BuildingItemGroups[37] = {
    {gb_GIESSEREI, {0, 0, ob_BESCHLAG, ob_SILBERRING, ob_RAPIER, 0, 0, 0, 0, 0}},
    {gb_SCHMIEDE, {0, 0, ob_BESCHLAG, ob_SILBERRING, ob_RAPIER, ob_GROSSSCHWERT, ob_SILBERKETTE, 0, 0, 0}},
    {gb_GOLDSCHMIEDE, {0, 0, ob_BESCHLAG, 0, ob_SILBERRING, ob_RAPIER, ob_GROSSSCHWERT, ob_SILBERKETTE, ob_GOLDKETTE, ob_GUERTEL_DER_METAPHYSIK}},
    {gb_TISCHLEREI, {ob_ZAPFEN, 0, 0, ob_GEHSTOCK, ob_SCHUTZKREUZ, 0, 0, 0, 0, 0}},
    {gb_DRECHSLEREI, {ob_ZAPFEN, 0, ob_GEHSTOCK, ob_SCHUTZKREUZ, ob_KAMM, ob_PISTOLE, 0, 0, 0, 0}},
    {gb_SAEGEWERK, {ob_ZAPFEN, 0, ob_GEHSTOCK, ob_SCHUTZKREUZ, ob_KAMM, ob_PISTOLE, ob_ARMBRUST, ob_STAB_DES_EDELMANNS, 0, 0}},
    {gb_SIEDEREI, {ob_POLITUR, 0, 0, 0, ob_BLUME_DER_ZWIETRACHT, ob_GIFTDOLCH, 0, 0, 0, 0}},
    {gb_DUFTWERKSTATT, {ob_POLITUR, 0, 0, 0, ob_BLUME_DER_ZWIETRACHT, ob_GIFTDOLCH, ob_DARTAGNANS_DUFT, ob_MOSCHUSDUFT, 0, 0}},
    {gb_PARFUMERIE, {ob_POLITUR, 0, 0, 0, ob_BLUME_DER_ZWIETRACHT, ob_GIFTDOLCH, ob_DARTAGNANS_DUFT, ob_MOSCHUSDUFT, ob_HEILGENDUFT, ob_SCHATTENDOLCH}},
    {gb_TINKTUREI, {ob_FARBE, 0, 0, ob_AUSDAUERTRANK, ob_BOMBE, 0, 0, 0, 0, 0}},
    {gb_KRAEUTERLADEN, {ob_FARBE, 0, 0, ob_AUSDAUERTRANK, ob_BOMBE, ob_LEBENSELEXIR, ob_KROETENSCHLEIM, 0, 0, 0}},
    {gb_ALCHIMISTENSTUBE, {ob_FARBE, 0, 0, ob_AUSDAUERTRANK, ob_BOMBE, ob_LEBENSELEXIR, ob_KROETENSCHLEIM, ob_UNKENDUNK, ob_TOPFGRANATE, 0}},
    {gb_MAUREREI, {ob_SCHLEIFPAPIER, 0, 0, ob_SCHLEIFSTEIN, ob_STEINKREISEL, 0, 0, 0, 0, 0}},
    {gb_STEINSCHNEIDEREI, {ob_SCHLEIFPAPIER, 0, 0, ob_SCHLEIFSTEIN, ob_STEINKREISEL, ob_STEINSOLDAT, ob_SCHIEFERTAFEL, 0, 0, 0}},
    {gb_STEINMETZHUETTE, {ob_SCHLEIFPAPIER, 0, 0, ob_SCHLEIFSTEIN, ob_STEINKREISEL, ob_STEINSOLDAT, ob_SCHIEFERTAFEL, ob_DIAMANT, ob_GLUECKSSTEIN, 0}},
    {gb_SCHAENKE, {0, 0, 0, 0, ob_WEINGEIST, ob_KOERNERMAHZEIT, ob_DUENNBIER, 0, 0, 0}},
    {gb_WIRTSHAUS, {0, 0, 0, ob_WEINGEIST, ob_KOERNERMAHZEIT, ob_DUENNBIER, ob_STARKBIER, ob_FAHNENBRAEU_PILSENER, 0, 0}},
    {gb_GASTHAUS, {0, 0, 0, ob_WEINGEIST, ob_KOERNERMAHZEIT, ob_DUENNBIER, ob_STARKBIER, ob_FAHNENBRAEU_PILSENER, ob_SCHAEDELBRAND, ob_KRAEUTERSCHNAPPS}},
    {gb_KIRCHE, {ob_PAPIER, 0, 0, 0, ob_GEDICHT, ob_UEBER_TALENTE_I, 0, 0, 0, 0}},
    {gb_DOM, {ob_PAPIER, 0, 0, 0, ob_GEDICHT, ob_UEBER_TALENTE_I, ob_HASSTIRADE, ob_BRIEF_AUS_ROM, 0, 0}},
    {gb_KATHEDRALE, {ob_PAPIER, 0, 0, 0, ob_GEDICHT, ob_UEBER_TALENTE_I, ob_HASSTIRADE, ob_BRIEF_AUS_ROM, ob_LAGERPLAN, ob_UEBER_TALENTE_II}},
    {gb_TOTENFELD, {ob_ECTOPLASMA, 0, 0, 0, ob_KNOCHENARMREIF, ob_SCHAEDELKERZE, 0, 0, 0, 0}},
    {gb_GOTTESACKER, {ob_ECTOPLASMA, 0, 0, 0, ob_KNOCHENARMREIF, ob_SCHAEDELKERZE, ob_HEXERDOKUMENT_I, ob_DUNKLER_VERFALL, 0, 0}},
    {gb_FRIEDHOF, {ob_ECTOPLASMA, 0, 0, 0, ob_KNOCHENARMREIF, ob_SCHAEDELKERZE, ob_HEXERDOKUMENT_I, ob_DUNKLER_VERFALL, ob_HEXERDOKUMENT_II, ob_NEKROMANTENROBE}},
    {gb_STEINBRUCH, {ob_SCHIEFER, ob_ZIEGEL, ob_GRANIT, 0, 0, 0, 0, 0, 0, 0}},
    {gb_DOMIZIL, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {gb_BURG, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {gb_SCHLOSS, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
    {gb_NAEHSTUBE, {ob_TUCH, 0, 0, 0, ob_WARME_SOCKEN, ob_WOLLUMHANG, 0, 0, 0, 0}},
    {gb_SCHNEIDEREI, {ob_TUCH, 0, 0, 0, ob_WARME_SOCKEN, ob_WOLLUMHANG, ob_LEDERWAMS, ob_WAFFENROCK, 0, 0}},
    {gb_GEWANDSCHNEIDEREI, {ob_TUCH, 0, 0, 0, ob_WARME_SOCKEN, ob_WOLLUMHANG, ob_LEDERWAMS, ob_WAFFENROCK, ob_GOLDGEWIRKTE_SCHAERPE, ob_ZAUBERHUT}},
    {gb_VAGABUNDENLAGER, {ob_LEDER, ob_FLOETE, ob_WEIDENRUTE, 0, 0, 0, 0, 0, 0, 0}},
    {gb_ZIGEUNERLAGER, {ob_LEDER, ob_FLOETE, ob_WEIDENRUTE, ob_HYPNOSEPENDEL, ob_DORNROESCHENSPINDEL, 0, 0, 0, 0, 0}},
    {gb_LAGER_DER_FAHRENSLEUTE, {ob_LEDER, ob_FLOETE, ob_WEIDENRUTE, ob_HYPNOSEPENDEL, ob_DORNROESCHENSPINDEL, ob_KRISTALLKUGEL_OBJEKT, ob_VOODOOPUPPE, 0, 0, 0}},
    {gb_MINE, {ob_EISEN, ob_SILBER, ob_GOLD, ob_EDELSTEIN, 0, 0, 0, 0, 0, 0}},
    {gb_WALDSTUECK, {ob_KIEFERNBRETT, ob_BUCHENBRETT, ob_EICHENBRETT, 0, 0, 0, 0, 0, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}
}; /* server:0x1002d9b8, 37 item groups: a building kind and up to ten object prototypes */
/* clang-format on */
int ai_NextObjectId = 1; /* server:0x1002dcc4, the next object id */
int ai_NextPartyId =
    1; /* server:0x1002dcc8, the next party id (ls.c saves and loads it): in this unit's .data block right after ai_NextObjectId */
unsigned char gm_UnreadData[16] = {
    0, 0, 0, 1, 1, 1, 1, 1, 2,
    2, 3, 4, 5, 0, 0, 0}; /* server:0x1002dccc, a byte table no surviving
code reads (no instruction operand or image dword points into it: data of functions /OPT:REF removed), between
ai_NextPartyId and gm_BQType in the plain block; the original's bytes */
unsigned char gm_BQType =
    0xff; /* server:0x1002dcdc, the building query: the building type (AIBLD.type, 0xff = any) */
int gm_BQId = -1; /* server:0x1002dce0, the query: id (-1 = any) */
unsigned short gm_BQMaster =
    32767; /* server:0x1002dce4, the query: the master id (AIBLD.masterId, 0x7fff = any) */
unsigned short gm_BQOwner =
    32767; /* server:0x1002dce6, the query: the owner (AIBLD.owner, 0x7fff = any) */
unsigned char gm_BQClass =
    0xff; /* server:0x1002dce8, the query: the class of the type (the first byte of its ai_BTypesPtr record, 0xff = any) */
int gm_QueryType = 32767; /* server:0x1002dcec, the query: object prototype ( */
int gm_QueryOwner = -1;   /* server:0x1002dcf0, the query: owner id (-1 = any) */
unsigned short gm_QueryOwnerNo =
    0xffff; /* server:0x1002dcf4, the query: the owner character number gm_ObjectOwnerNo must give (0xffff = any) */
unsigned char gm_QueryKind =
    0xff; /* server:0x1002dcf6, the query: prototype kind (AIGOOD.type, 0xff = any) */
JOBTALENTS gm_JobTalents[0x60] = {
    {{0, 0, 0, 0, 0}, 0},
    {{105, 105, 231, 231, 105}, 4},
    {{63, 63, 189, 189, 63}, 3},
    {{63, 63, 126, 126, 42}, 2},
    {{63, 42, 84, 84, 21}, 2},
    {{63, 21, 84, 84, 21}, 1},
    {{42, 21, 84, 84, 21}, 1},
    {{147, 105, 147, 105, 189}, 4},
    {{105, 63, 105, 63, 147}, 3},
    {{105, 42, 84, 63, 105}, 2},
    {{105, 21, 63, 42, 63}, 2},
    {{105, 21, 63, 21, 63}, 1},
    {{84, 21, 63, 21, 63}, 1},
    {{105, 126, 147, 105, 210}, 4},
    {{63, 84, 105, 63, 168}, 3},
    {{63, 63, 84, 63, 126}, 2},
    {{63, 63, 63, 21, 84}, 2},
    {{42, 63, 63, 21, 84}, 1},
    {{21, 63, 63, 21, 84}, 1},
    {{210, 168, 105, 105, 105}, 4},
    {{168, 126, 63, 63, 63}, 3},
    {{126, 105, 63, 42, 63}, 2},
    {{84, 84, 63, 21, 42}, 2},
    {{84, 84, 63, 21, 21}, 1},
    {{84, 84, 42, 21, 21}, 1},
    {{231, 105, 105, 105, 147}, 4},
    {{189, 63, 63, 63, 105}, 3},
    {{147, 63, 63, 42, 84}, 2},
    {{126, 21, 42, 42, 63}, 2},
    {{126, 21, 42, 42, 42}, 1},
    {{105, 21, 42, 42, 42}, 1},
    {{84, 105, 63, 84, 42}, 2},
    {{84, 105, 63, 84, 42}, 2},
    {{84, 105, 63, 84, 42}, 2},
    {{168, 189, 105, 105, 126}, 4},
    {{126, 147, 63, 63, 84}, 3},
    {{105, 105, 63, 63, 63}, 2},
    {{84, 105, 42, 21, 42}, 2},
    {{84, 105, 21, 21, 42}, 1},
    {{84, 84, 21, 21, 42}, 1},
    {{105, 105, 168, 210, 105}, 4},
    {{63, 63, 126, 168, 63}, 3},
    {{63, 63, 105, 126, 42}, 2},
    {{42, 21, 84, 126, 21}, 2},
    {{42, 21, 84, 105, 21}, 1},
    {{42, 21, 84, 84, 21}, 1},
    {{168, 210, 105, 105, 105}, 4},
    {{126, 168, 63, 63, 63}, 3},
    {{105, 126, 63, 63, 42}, 2},
    {{84, 126, 42, 21, 21}, 2},
    {{84, 126, 21, 21, 21}, 1},
    {{84, 105, 21, 21, 21}, 1},
    {{105, 105, 168, 210, 105}, 4},
    {{63, 63, 126, 168, 63}, 3},
    {{63, 63, 105, 126, 42}, 2},
    {{63, 21, 105, 84, 21}, 2},
    {{42, 21, 105, 84, 21}, 1},
    {{42, 21, 84, 84, 21}, 1},
    {{168, 210, 105, 105, 105}, 4},
    {{126, 168, 63, 63, 63}, 3},
    {{105, 126, 63, 63, 42}, 2},
    {{84, 126, 42, 21, 21}, 2},
    {{84, 126, 21, 21, 21}, 1},
    {{84, 105, 21, 21, 21}, 1},
    {{168, 210, 105, 105, 105}, 4},
    {{126, 168, 63, 63, 63}, 3},
    {{105, 126, 63, 63, 42}, 2},
    {{84, 126, 42, 21, 21}, 2},
    {{84, 126, 21, 21, 21}, 1},
    {{84, 105, 21, 21, 21}, 1},
    {{189, 168, 105, 105, 126}, 4},
    {{147, 126, 63, 63, 84}, 3},
    {{105, 105, 63, 42, 84}, 2},
    {{84, 105, 42, 21, 42}, 2},
    {{84, 84, 42, 21, 42}, 1},
    {{84, 84, 21, 21, 42}, 1},
    {{147, 147, 189, 105, 105}, 4},
    {{105, 105, 147, 63, 63}, 3},
    {{84, 84, 105, 42, 63}, 2},
    {{63, 84, 84, 21, 21}, 2},
    {{63, 63, 84, 21, 21}, 1},
    {{63, 63, 84, 21, 21}, 1},
    {{0, 0, 0, 0, 0}, 1},
    {{189, 147, 147, 105, 105}, 4},
    {{147, 105, 105, 63, 63}, 3},
    {{105, 84, 84, 42, 63}, 2},
    {{84, 63, 63, 21, 21}, 2},
    {{84, 63, 63, 21, 21}, 1},
    {{84, 63, 63, 21, 21}, 1},
    {{168, 189, 105, 105, 126}, 4},
    {{126, 147, 63, 63, 84}, 3},
    {{105, 105, 63, 42, 84}, 2},
    {{105, 84, 42, 21, 42}, 2},
    {{84, 84, 42, 21, 42}, 1},
    {{84, 84, 21, 21, 42}, 1},
    {{0, 0, 0, 0, 0},
     0}}; /* server:0x1002dcf8, the talents record per job (gm_GetJobTalents: jobs 0 .. 0x5e; the last record is zero) */
JOBTALENTS gm_TitleTalents[0x24] = {
    {{0, 0, 0, 0, 0}, 0},
    {{42, 0, 126, 126, 21}, 0},
    {{21, 0, 84, 84, 0}, 0},
    {{84, 84, 0, 0, 84}, 0},
    {{21, 42, 0, 0, 42}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{42, 0, 126, 126, 21}, 0},
    {{21, 0, 84, 84, 0}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{42, 0, 126, 126, 21}, 0},
    {{21, 0, 84, 84, 0}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{42, 42, 0, 0, 21}, 0},
    {{84, 84, 21, 21, 42}, 0},
    {{0, 0, 0, 0, 0}, 0},
    {{0, 0, 0, 0, 0}, 0},
    {{0, 0, 0, 0, 0},
     0}}; /* server:0x1002df38, the talents record per title (AICHAR.title, gm_CreateCharacter); the records from 0x21 on are zero (the count is a reasoned guess: the table tiles the bytes up to gm_CurrencyRates) */
int gm_CurrencyRates[16] = {
    32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32}; /* server:0x1002e010, the rate per currency object, indexed by its prototype id - 0x3d (the code indexes from 0x61a8ac: VC6 folds the base; gm_PlayerFactor ..) */
const float gm_MoodRanges[476] = {
    2.0f,        3.0f,        2.0f,        3.0f,        2.0f,
    3.0f,        2.0f,        3.0f,        2.0f,        3.0f,
    2.0f,        3.0f,        2.0f,        3.0f,        2.0f,
    3.0f,        2.0f,        3.0f,        2.0f,        3.0f,
    2.0f,        3.0f,        2.0f,        3.0f,        2.0f,
    3.0f,        16.0f,       24.0f,       2.20000005f, 2.79999995f,
    2.4000001f,  3.0f,        2.0f,        3.0f,        2.29999995f,
    2.9000001f,  2.4000001f,  3.0f,        2.0f,        2.70000005f,
    2.29999995f, 2.9000001f,  2.5f,        3.0f,        2.0999999f,
    2.70000005f, 2.5f,        3.0f,        2.0f,        2.5999999f,
    2.4000001f,  3.0f,        2.4000001f,  3.0f,        16.0f,
    24.0f,       2.20000005f, 2.79999995f, 2.4000001f,  3.0f,
    2.0f,        3.0f,        2.29999995f, 2.9000001f,  2.4000001f,
    3.0f,        2.0f,        2.70000005f, 2.29999995f, 2.9000001f,
    2.5f,        3.0f,        2.0999999f,  2.70000005f, 2.5f,
    3.0f,        2.0f,        2.5999999f,  2.4000001f,  3.0f,
    2.4000001f,  3.0f,        16.0f,       24.0f,       2.20000005f,
    2.79999995f, 2.4000001f,  3.0f,        2.0f,        3.0f,
    2.29999995f, 2.9000001f,  2.4000001f,  3.0f,        2.0f,
    2.70000005f, 2.29999995f, 2.9000001f,  2.5f,        3.0f,
    2.0999999f,  2.70000005f, 2.5f,        3.0f,        2.0f,
    2.5999999f,  2.4000001f,  3.0f,        2.4000001f,  3.0f,
    16.0f,       24.0f,       2.29999995f, 2.79999995f, 2.29999995f,
    2.79999995f, 2.0f,        3.0f,        2.29999995f, 2.79999995f,
    2.4000001f,  3.0f,        2.20000005f, 2.9000001f,  2.29999995f,
    2.9000001f,  2.5f,        3.0f,        2.0f,        2.5999999f,
    2.4000001f,  2.79999995f, 2.20000005f, 2.79999995f, 2.4000001f,
    3.0f,        2.20000005f, 3.0f,        16.0f,       24.0f,
    2.29999995f, 2.79999995f, 2.29999995f, 2.79999995f, 2.0f,
    3.0f,        2.29999995f, 2.79999995f, 2.4000001f,  3.0f,
    2.20000005f, 2.9000001f,  2.29999995f, 2.9000001f,  2.5f,
    3.0f,        2.29999995f, 2.79999995f, 2.4000001f,  2.79999995f,
    2.20000005f, 2.79999995f, 2.29999995f, 2.79999995f, 2.4000001f,
    3.0f,        16.0f,       24.0f,       2.29999995f, 2.79999995f,
    2.29999995f, 2.79999995f, 2.0f,        3.0f,        2.29999995f,
    2.79999995f, 2.4000001f,  3.0f,        2.20000005f, 2.9000001f,
    2.20000005f, 2.70000005f, 2.5f,        3.0f,        2.5f,
    3.0f,        2.4000001f,  2.70000005f, 2.29999995f, 2.9000001f,
    2.20000005f, 2.79999995f, 2.0f,        3.0f,        16.0f,
    24.0f,       2.4000001f,  3.0f,        2.5f,        3.0f,
    2.0f,        3.0f,        2.0999999f,  2.9000001f,  2.5f,
    3.0f,        2.0f,        2.5f,        2.5f,        3.0f,
    2.5f,        3.0f,        2.5f,        3.0f,        2.20000005f,
    3.0f,        2.0f,        2.5999999f,  2.4000001f,  3.0f,
    2.20000005f, 3.0f,        16.0f,       24.0f,       2.29999995f,
    2.79999995f, 2.29999995f, 2.9000001f,  2.0f,        3.0f,
    2.0999999f,  2.9000001f,  2.20000005f, 2.70000005f, 2.0f,
    2.79999995f, 2.0999999f,  2.5999999f,  2.20000005f, 2.70000005f,
    2.20000005f, 2.70000005f, 2.20000005f, 2.70000005f, 2.29999995f,
    2.79999995f, 2.5f,        3.0f,        2.29999995f, 2.79999995f,
    16.0f,       24.0f,       2.5f,        2.9000001f,  2.4000001f,
    2.9000001f,  2.0f,        3.0f,        2.0999999f,  2.9000001f,
    2.0f,        2.9000001f,  2.0f,        2.5999999f,  2.5999999f,
    2.9000001f,  2.29999995f, 2.79999995f, 2.4000001f,  2.79999995f,
    2.20000005f, 2.79999995f, 2.29999995f, 2.79999995f, 2.5f,
    3.0f,        2.29999995f, 2.79999995f, 16.0f,       24.0f,
    2.5f,        2.9000001f,  2.29999995f, 2.79999995f, 2.0f,
    3.0f,        2.4000001f,  2.9000001f,  2.5f,        2.9000001f,
    2.0999999f,  2.9000001f,  2.0999999f,  2.79999995f, 2.0999999f,
    2.9000001f,  2.5f,        2.79999995f, 2.5999999f,  2.9000001f,
    2.5f,        3.0f,        2.29999995f, 2.79999995f, 2.29999995f,
    2.70000005f, 16.0f,       24.0f,       2.29999995f, 2.9000001f,
    2.29999995f, 3.0f,        2.0f,        3.0f,        2.4000001f,
    2.9000001f,  2.5f,        3.0f,        2.0999999f,  3.0f,
    2.0f,        2.70000005f, 2.0f,        2.9000001f,  2.29999995f,
    2.79999995f, 2.0f,        2.29999995f, 2.5999999f,  3.0f,
    2.0f,        2.4000001f,  2.29999995f, 2.70000005f, 16.0f,
    24.0f,       2.29999995f, 2.9000001f,  2.0999999f,  2.70000005f,
    2.0f,        3.0f,        2.4000001f,  2.9000001f,  2.5f,
    3.0f,        2.0999999f,  3.0f,        2.0f,        2.70000005f,
    2.29999995f, 2.9000001f,  2.0f,        2.79999995f, 2.0999999f,
    2.29999995f, 2.5999999f,  3.0f,        2.0f,        2.4000001f,
    2.29999995f, 2.70000005f, 16.0f,       24.0f,       2.29999995f,
    2.9000001f,  2.0999999f,  2.70000005f, 2.0f,        3.0f,
    2.4000001f,  2.9000001f,  2.5f,        3.0f,        2.0999999f,
    3.0f,        2.0f,        2.70000005f, 2.29999995f, 2.9000001f,
    2.0f,        2.79999995f, 2.0999999f,  2.29999995f, 2.5999999f,
    3.0f,        2.0f,        2.4000001f,  2.29999995f, 2.70000005f,
    16.0f,       24.0f,       2.0f,        3.0f,        2.0f,
    3.0f,        2.0f,        3.0f,        2.0f,        3.0f,
    2.0f,        3.0f,        2.0f,        3.0f,        2.0f,
    3.0f,        2.0f,        3.0f,        2.0f,        3.0f,
    2.0f,        3.0f,        2.0f,        3.0f,        2.0f,
    3.0f,        2.0f,        3.0f,        16.0f,       24.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f,        0.0f,        0.0f,        0.0f,        0.0f,
    0.0f}; /* server:0x10024838, per title group (gm_TitleGroup) the (low, high) range of each of the 14 moods of a new character */
int ai_NextCharNumber = 0;   /* server:0x1003201c */
int ai_NextPlayerNumber = 0; /* server:0x10032020 */
int ai_CharCount = 0;        /* server:0x10032024 */
unsigned char gm_UnreadByte =
    0; /* server:0x10032028, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
unsigned char ai_OwnPlayer =
    0; /* server:0x10032029, the local player (f3gmt's by place: its .bss block runs 0x6f1bb8 .. 0x6f1bf8) */
AIBLD *ai_MarketBuilding =
    0; /* server:0x1003202c, the market building (gm_BuildQuery(1, 5, 10)) */
int ls_SpareInt = 0;       /* server:0x10032030 */
char *gm_BQName = 0;       /* server:0x10032034 */
char gm_BQStopFirst = 0;   /* server:0x10032038 */
char gm_BQFirstCall = 0;   /* server:0x10032039, stop at the first, first call */
int gm_BQTested = 0;       /* server:0x1003203c, the number of records tested */
int f3gm_ObjectCount = 0;  /* server:0x10032040, the number of object instances in use */
char gm_QueryFirst = 0;    /* server:0x10032044 */
int gm_QueryScanned = 0;   /* server:0x10032048, the number of records scanned */
char gm_QueryScanAll = 0;  /* server:0x1003204c */
char gm_QueryChildren = 0; /* server:0x1003204d */
char gm_QueryStopFirst =
    0; /* server:0x1003204e, first-step flag, scan all, descend into children, stop at the first */
int gm_QueryUnreadBss =
    0; /* server:0x10032050, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
AIBLD *gm_BQCursor = 0;    /* server:0x10032054, the current building of the query */
AIOBJ *gm_QueryCursor = 0; /* server:0x10032058, the current record */
AICHAR *ai_PlayerChar = 0; /* server:0x1003205c, the player's character */
/* the judges and the characters of the kind 0xb: src/f3init.c's in the exe, whose .bss follows f3gmt's there too;
   server.dll has no f3init, and these three are its .bss after f3gmt's (the CRT's follows), read by ls_ReadCharacters */
struct AICHAR *ai_JudgeCatholic = 0;   /* server:0x10032060 */
struct AICHAR *ai_JudgeProtestant = 0; /* server:0x10032064 */
AICHAR *ai_KindBChars[8] = {0};        /* server:0x10032068 */


GMBLOCK gm_StockBlocks_abu7
    [5]; /* server:0x10098340, the five stock blocks (four header ints, then 0x55 goods records of 0x80 bytes) */
struct AIOBJ *ai_Objects; /* server:0x100a5814, the object instances (AIOBJ, ai.h) */
int gm_QueryDepth_gxu7;        /* server:0x100a5818, the depth of the child stack */
int f3gmt_NOffers_cnt;           /* server:0x100a581c, the number of offers */

AIOBJ *f3gmt_QueryChildStack
    [20488]; /* server:0x10136480, the child stack of gm_QueryNext (the child lists still to walk) */


AITIME ai_Time_rec;                     /* server:0x10032470, the game clock */
AICHAR ai_Chars[768];               /* server:0x10032480, the characters */
AIBTYPE *ai_BTypesPtr;                 /* server:0x100a5810 */
signed char f3gmt_Relations_tbl[768][768]; /* server:0x100a6400 */
AIFIN gm_PlayerRecsArr[16];         /* server:0x10097880, the 16 player records */
int gm_ClassBuildingTbl[32];           /* server:0x10136400 */
GMPLAYERSLOT ai_PlayerSlotsArr
    [4]; /* server:0x100a5820, the player slots: per player the town it plays in */

/* removed by /OPT:REF, reinstated from src/f3gmt.c (the exe's 0x503ee0): the talents record of the job, by value (the hidden result pointer; jobs 0x5f and above: the first record) */

JOBTALENTS gm_GetJobTalents(int job) {
  if (job >= 0x5f)
    return gm_JobTalents[0];
  return gm_JobTalents[job];
}

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 48). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (51 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int gm_GoodBldSum(void) {
  return gm_GoodBld[248] + gm_GoodBld[249] + gm_GoodBld[250] + gm_GoodBld[251] + gm_GoodBld[252] +
         gm_GoodBld[253] + gm_GoodBld[254] + gm_GoodBld[255] + gm_GoodBld[256] + gm_GoodBld[257] +
         gm_GoodBld[258] + gm_GoodBld[259] + gm_GoodBld[260] + gm_GoodBld[261] + gm_GoodBld[262] +
         gm_GoodBld[263] + gm_GoodBld[264] + gm_GoodBld[265] + gm_GoodBld[266] + gm_GoodBld[267] +
         gm_GoodBld[268] + gm_GoodBld[269] + gm_GoodBld[270] + gm_GoodBld[271] + gm_GoodBld[272] +
         gm_GoodBld[273] + gm_GoodBld[274] + gm_GoodBld[275] + gm_GoodBld[276] + gm_GoodBld[277] +
         gm_GoodBld[278] + gm_GoodBld[279] + gm_GoodBld[280] + gm_GoodBld[281] + gm_GoodBld[282] +
         gm_GoodBld[283] + gm_GoodBld[284] + gm_GoodBld[285] + gm_GoodBld[286] + gm_GoodBld[287] +
         gm_GoodBld[288] + gm_GoodBld[289] + gm_GoodBld[290] + gm_GoodBld[291] + gm_GoodBld[292] +
         gm_GoodBld[293] + gm_GoodBld[294] + gm_GoodBld[295] + gm_GoodBld[296] + gm_GoodBld[297] + gm_GoodBld[298];
}
