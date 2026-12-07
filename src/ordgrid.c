/* ordgrid: the functions 0x004f8300..0x004f8890 of the original, split from ord
   unit 0x004f8300..0x004f8890, named by guess; boundaries in decl/text.dcl */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "di_input.h"
#include "data_views.h"
#include "d3_types.h"
#include "ahm.h"
#include "f3gm_types.h"
#include "ai.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "he.h"
#include "io_text.h"
#include "txt_views.h"
#include "sv.h"
#include "tr.h"
#include "lc.h"
#include "ch.h"
#include "d2.h"
#include "d3_sm.h"
#include "ordgrid.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

#define ORD_FLAG_BLOCKED                                                       \
  0x400000 /* the privilege flag that blocks the misappropriation order (0x4f6b40) */

/* the clock's hour as am.h / cm.h / amt.h declare it: a view of gv.h's ai_Time_rec (0x770ae0 + 4), so it is not
   an object of its own in the data area */

/* the engine's generic unaligned block copy (D3_COPY in d3.h, which needs the DirectX headers): size and
   destination through temps, the source named directly in the asm (0x4f9190 copies the record 0x91b480) */
#define ORD_CAT(a, b) a##b
#define ORD_LABEL(name, n) ORD_CAT(name, n)
/* clang-format off */
#define ORD_COPY(dst, src, size) {                                  \
    int _cn = (size); void *_cd = (dst);                            \
    __asm mov edi, _cd                                              \
    __asm mov esi, src                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copy_tail, __LINE__)                    \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copy_tail, __LINE__): add ecx, ebx          \
    __asm rep movsb                                                 \
}
/* clang-format on */
/* both operands through temps (0x4f9220 copies the local record into the message out) */
/* clang-format off */
#define ORD_COPY3(dst, src, size) {                                 \
    int _cn = (size); void *_cs = (src); void *_cd = (dst);         \
    __asm mov edi, _cd                                              \
    __asm mov esi, _cs                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copy3_tail, __LINE__)                   \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copy3_tail, __LINE__): add ecx, ebx         \
    __asm rep movsb                                                 \
}
/* clang-format on */
/* both operands named directly in the asm (0x4f9710 copies the message into the record 0x91b480) */
/* clang-format off */
#define ORD_COPY_AT(dvar, svar, size) {                             \
    int _cn = (size);                                               \
    __asm mov edi, dvar                                             \
    __asm mov esi, svar                                             \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle ORD_LABEL(ord_copyat_tail, __LINE__)                  \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm ORD_LABEL(ord_copyat_tail, __LINE__): add ecx, ebx        \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* the statistics record views of 0x4f9020 (unit-private: gv.h's AICHAR is the shared character view) */
typedef struct ORDSAVE { /* the saved record of 0x4f9020 (15 words) */
  float col[4];          /* 0x00, ORDSTATS */
  int chars;             /* 0x10 */
  float rating;          /* 0x14 */
  float base;            /* 0x18 */
  int sumC, sumA;        /* 0x1c, 0x20 */
  float score;           /* 0x24 */
  float rate;            /* 0x28, ord_RatingRate */
  AITIME clock;          /* 0x2c, the clock stamp (ord_StatisticsClockRec) */
} ORDSAVE;
typedef struct ORDCHARKIND { /* the character record seen from its kind byte */
  unsigned char kind;        /* 0x00 (AICHAR + 0x02) */
  char pad01[5];
  unsigned char health; /* 0x06 (AICHAR + 0x08) */
  char pad07[4];
  unsigned char level; /* 0x0b (AICHAR + 0x0d) */
  char pad0c[0x72];
  unsigned char stats
      [5]; /* 0x7e (AICHAR + 0x80), the five skill bytes 0x4f9020 averages */
  char pad83[0x21c - 0x83];
} ORDCHARKIND;
#define ORD_CHARKINDS ((ORDCHARKIND *)((char *)ai_Chars + 2))
extern ORDSTATROUND ord_StatisticsHistory_arr [16];
extern ORDMSGREC ord_MessageRecord;
extern ORDSTATS ord_StatisticsInfo;
extern GMHEAD gm_OwnNameHeadsTbl [8];
extern AIGRID ai_Grid[8][8];
extern char ord_RatingBytes_arr[16];
extern AITIME ord_StatisticsClockRec;
extern GMCHARSTATS gm_CharStatistics;

/* 0x4f8300, the 8 x 8 grid cell of a position: d3_GetHeightAt gives the cell on scene 0's height map (d3_Scenes[0].hmap) and x / y are divided by the map's cell count per side (D3SM.size, +0x20) over 8; 0 when the call fails. The height is unread: VC6 keeps h in y's dead parameter slot (the original passes &y as the float out) */

int ord_GetGridCell(struct D3VECTOR *p, int *x, int *y) {
  D3SM *hmap;
  int n;
  float h;

  hmap = d3_Scenes_afa5[0].hmap;
  n = hmap->size / 8;
  if (d3_GetHeightAt(hmap, p, x, y, &h) != 0) {
    *x = *x / n;
    *y = *y / n;
    return 1;
  }
  return 0;
}

#define ORD_CELLS                                                              \
  ((AIGRID *)ai_Grid) /* the grid as flat cells (row y, column x = y * 8 + x) */

/* 0x4f8360, fills the 8 x 8 grid ai_Grid (cells of 0x18 bytes: +4 the number of objects, +8 the average):
   counts the objects of kind 6 (0x501190 / 0x501030 iteration; +0x61 a pointer, its +0x4c the position through
   0x4f8300 -> x, y) per cell with the value 0x509b10 (o, o[0x5c]) stored in a local float table (stored, not summed:
   the last object of a cell wins, as the original), then cell +8 = value / count (0 for empty cells). No result.
   */
void ord_CountGridObjects(void) {
  float f[64];
  AIBLD *b;
  int y;
  int x;
  int i;
  int j;
  for (i = 0; i < 8; i++)
    for (j = 0; j < 8; j++) {
      f[i * 8 + j] = 0;
      ai_Grid[i][j].used = 0;
    }
  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (b->object != 0 && ord_GetGridCell(&b->object->pos, &x, &y) != 0) {
      f[y + x * 8] = (float)gm_EquipmentValue(b, b->level);
      ORD_CELLS[y + x * 8].used++;
    }
    b = gm_BuildNext();
  }
  for (i = 0; i < 8; i++) {
    for (j = 0; j < 8; j++) {
      if (ai_Grid[i][j].used != 0)
        ai_Grid[i][j].average = (int)(f[i * 8 + j] / ai_Grid[i][j].used);
      else
        ai_Grid[i][j].average = 0;
    }
  }
}

/* 0x4f8460, adds the guilt weight (+0x0c, AIDEC.guilt) of the decision record kind (gv_GetTableRecord) to the sums (+2, a short) of the cell of the 8 x 8 grid 0x91ae60 at the position of an object (gm_FindById gives the object of who; ord_GetGridCell the cell x, y of its +0x61 record's +0x4c), and to the +0 sums of its 3 x 3 neighbourhood, clamped to the grid; x, y start as random cells (util_Random(8)) for when ord_GetGridCell fails; the cell x, y go to *px / *py */

void ord_AddGridAmount(int who, unsigned char kind, int *px, int *py) {
  AIDEC rec;
  AIBLD *b;
  int x;
  int y;
  int xhi;
  int yhi;
  int xlo;
  int ylo;
  int i;
  int j;

  gv_GetTableRecord(kind, &rec);
  gm_FindById(&b, 0, 0, who);
  x = util_Random(8);
  y = util_Random(8);
  if (b != 0 && b->object != 0) {
    ord_GetGridCell(&b->object->pos, &x, &y);
    ORD_CELLS[y + x * 8].b += rec.guilt;
    xhi = x + 1 > 8 ? 8 : x + 1;
    yhi = y + 1 > 8 ? 8 : y + 1;
    xlo = x - 1 < 0 ? 0 : x - 1;
    for (i = xlo; i <= xhi; i++) {
      ylo = y - 1 < 0 ? 0 : y - 1;
      for (j = ylo; j <= yhi; j++)
        ORD_CELLS[j + i * 8].a += rec.guilt;
    }
    *px = x;
    *py = y;
  }
}
/* 0x4f8590, the counterpart of ord_AddGridAmount: subtracts the guilt weight (AIDEC.guilt) of the decision record kind from the cell of the object (+2) and its 3 x 3 neighbourhood (+0); no outputs */

void ord_SubGridAmount(int who, unsigned char kind) {
  AIDEC rec;
  AIBLD *b;
  int x;
  int y;
  int xhi;
  int yhi;
  int xlo;
  int ylo;
  int i;
  int j;

  gv_GetTableRecord(kind, &rec);
  gm_FindById(&b, 0, 0, who);
  x = util_Random(8);
  y = util_Random(8);
  if (b != 0 && b->object != 0) {
    ord_GetGridCell(&b->object->pos, &x, &y);
    ORD_CELLS[y + x * 8].b -= rec.guilt;
    xhi = x + 1 > 8 ? 8 : x + 1;
    yhi = y + 1 > 8 ? 8 : y + 1;
    xlo = x - 1 < 0 ? 0 : x - 1;
    for (i = xlo; i <= xhi; i++) {
      ylo = y - 1 < 0 ? 0 : y - 1;
      for (j = ylo; j <= yhi; j++)
        ORD_CELLS[j + i * 8].a -= rec.guilt;
    }
  }
}
/* 0x4f86a0, a random point inside the cell (x, y) of scene 0's height map (d3_Scenes[0].hmap; the map's cell count per side (D3SM.size, +0x20) over 8 is the span of the grid cell): d3sm_GetVertex (0x45f100) into *out; returns its found flag (the one caller, cm.c, ignores it) */

char ord_RandomCellPoint(int x, int y, D3VECTOR *out) {
  D3SM *hmap;
  int n;
  unsigned a;
  unsigned b;

  hmap = d3_Scenes_afa5[0].hmap;
  n = hmap->size / 8;
  a = util_Random(n) + n * x;
  b = util_Random(n) + n * y;
  return d3sm_GetVertex(hmap, a, b, out);
}
/* 0x4f8700, picks a random object id for the character c (-1 without one): the ids of its two buildings
   (bld / bld2, when their object is present) and, up to 0x20 times, of up to 3 random buildings (3 of 4
   chances each) of a random one of the 20 kinds of the table (4 x 5), through gm_BuildQuery(1, 5, kind),
until 16 are collected; then one of them at random */

int ord_RandomObjectId(AICHAR *c) {
  int kinds[20];
  int list[16];
  int n;
  int tries;
  int k;
  int idx;
  int kind;
  AIBLD *o;

  kinds[0] = 1;
  kinds[1] = 2;
  kinds[2] = 5;
  kinds[3] = 7;
  kinds[4] = 10;
  kinds[5] = 6;
  kinds[6] = 4;
  kinds[7] = 0x13;
  kinds[8] = 0x16;
  kinds[9] = 9;
  kinds[10] = 0xf;
  kinds[11] = 0x17;
  kinds[12] = 0x19;
  kinds[13] = 0x1a;
  kinds[14] = 0x18;
  kinds[15] = 8;
  kinds[16] = 0xe;
  kinds[17] = 0x12;
  kinds[18] = 0x14;
  kinds[19] = 0x15;
  if (c == 0)
    return -1;
  n = 0;
  tries = 0x20;
  if (c->bld != 0 && c->bld->object != 0) {
    list[0] = c->bld->id;
    n = 1;
  }
  if (c->bld2 != 0 && c->bld2->object != 0) {
    list[n] = c->bld2->id;
    n++;
  }
  while (n < 16 && tries != 0) {
    tries--;
    idx = util_Random(4) * 5 + util_Random(5);
    kind = kinds[idx];
    k = 0;
    o = gm_BuildQuery(1, 5, kind);
    while (o != 0 && k < 3) {
      if (n >= 16)
        break;
      if (util_Random(4) < 3) {
        list[n] = o->id;
        n++;
        k++;
      }
      o = gm_BuildNext();
    }
  }
  return list[util_Random(n)];
}
