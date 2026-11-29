/* f3gm -- the character income / statistics screen, the character names and heads, the richest character, homes,
   character creation, the icon names and the character count (0x4f9e30 .. 0x4fe140), and in front of them the
   kind record copy and the grid statistics 0x4f8890 .. 0x4f9e30 (moved from ord: gm_FindHome is compiled
   knowing ord_GetKindRecord, its kind records do not escape); the name is the old whole
   unit's, the allocation tags "f3_gm:" are f3gmt's. Its .data block is the head tables gm_BoyHead 0x6118a8 ..
   gm_BirthChance with its strings 0x61774c .. 0x617818 ("misc\statistics_taxes" ..), its .rdata literals end at
   0x5ee158, its .bss is 0x6f1b90 .. 0x6f1bb4; f3gmt (0x4fe140, the game clock and the tables) follows.
   Several Open lines below were written for the whole unit and now concern f3gmt's functions.
   Open: many callees are still declared K&R in this file (amt_HasTownObject must stay K&R: the typed prototype
   costs gm_Unk4fa4b0 a byte).
   gm_GetWorth is int in every header.
   Open: gm_IsBankrupt calls ai_LiquidateAssets (0x5b92e0: netId, character, amount, message) without a prototype;
   its definition in lc.c is still a one-parameter skeleton.
   Open: ai.h is not includable here, so the character / building / object records are read through gv.h's views
   AICHAR / AIBLD / AIOBJ, the job record as ai_types.h's AIJOB, the crime records ai_Crimes (cm_types.h CRIME,
   0x200 of them), the goods prototypes through AIGOOD (AIGOOD, GM_GOOD), the goods records of the
   stock blocks as gm_StockBlocks[p] (GMBLOCK / GMSTOCK, f3gm_types.h; f3init.c / hst.c / ls.c use them too),
   the building types as ai_BTypes[k] (AIBTYPE, ai_bld.h; older functions still by
   byte offset), the kind 0x23 (loan) events as AIJOB, or by byte offset (the rest, GM_GOODS).
   Open: gm_QueryNext returns unsigned short * in every header though the cursor is an AIOBJ *.
   Open: not included yet (dcp headers conflicts f3gm HEADER): ai.h anm.h cm.h d3_interface.h d3_tools.h
   gfx.h hmt.h hst.h rt.h d3_pose.h mission.h; held by own declarations that differ from the owner's:
   gm_MinutesBetween, gm_ClockSeason, gm_CompareTime; calls whose argument count differs from the
   definition (read the original's pushes): gm_Liking.
   unit of rea 8cef7d5b (src/game/f3gm.c); boundaries in decl/text.dcl */
struct CHARACTER;
struct CHTRANSPORT;
struct AICHAR;
#include "d2_types.h"
#include "f3gm_types.h"
#include "txt_views.h"
#include "d2.h"
#include <windows.h>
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
#define GAPDATA __declspec(align(1)) unsigned char
#define GM_TABLE_A(p)                                                          \
  (ai_PlayerSlots[p].inhabitants) /* the player slot's first yearly table */
#define GM_TABLE_B(p)                                                          \
  (ai_PlayerSlots[p].splendour) /* its second yearly table */
#define GM_OBJ_PROTO_MASK                                                      \
  0xffffff /* the prototype reference's index bits of a scene object's pickId (D3OBJECT +0x48) */

#include "am_types.h"
/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "d3_types.h"
#include "amt_types.h"

#include "ai_types.h"
extern int gm_TreeNodeCount;
void gm_FreeObjectExtra(struct AIOBJ *o);
unsigned short gm_ObjectOwnerNo(struct AIOBJ *o);
void gm_UpdatePrices(unsigned p, void *t);

struct AITIME; /* f3gm.h typedef; file-scope tag for the gm_AddTime prototype */
struct
    D3SURF; /* d3_engine.h typedef; file-scope tag for the d3if_SelectTextureSet prototype */

extern int gm_NetMsgCount;
extern int gm_RichestYear;
extern int gm_RichestWorth;
extern struct AICHAR *gm_RichestChar;
/* The five income sums are the last int of the five 17-int rows of gm_IncomeHistory (0x91b580, 0x154
   bytes): the rows start 0x44 apart, so these aliases sit at the end of each row. They are views, not
   separate globals - a separate definition would reserve its own memory here and the 0x154-byte
   ord_ResetStatistics memset would zero whatever the COMMON linker put inside it (it hit ai_BTypes). */
#include "f3gm_carry.h" /* GMCARRYSPEC, GMCARRYREC, GMCARRY, gm_CarryRecs */

int gm_IsUnderAge(unsigned short id); /* 0x4fd7e0 */

#define REC_RATE(rec) ((rec)[6])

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
void *ai_ProdSetting(AIBLD *bld); /* 0x5a8560 */
extern struct D2COLKEY
    d2_TransparentColour; /* 0x6f0454, shp.c (the type in shp.h) */
/* clang-format off */
#define d2_TransparentBytes ((unsigned char *)&d2_TransparentColour)  /* 0x6f0454, the key's bytes r, g, b (shp.h's D2COLKEY .r / .g / .b; shp.h is not included here): unk_LoadIconNames stores them one by one */
/* clang-format on */
#include "cm.h"
#include "d3_sm.h"
#define ORD_FLAG_BLOCKED                                                       \
  0x400000 /* the privilege flag that blocks the misappropriation order (0x4f6b40) */
/* the clock's hour as am.h / cm.h / amt.h declare it: a view of gv.h's ai_Time (0x770ae0 + 4), so it is not
   an object of its own in the data area */
/* the engine's generic unaligned block copy (D3_COPY in d3.h, which needs the DirectX headers): size and
   destination through temps, the source named directly in the asm (0x4f9190 copies the record 0x91b480) */
#define ORD_CAT(a, b) a##b
#define ORD_LABEL(name, n) ORD_CAT(name, n)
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
/* both operands through temps (0x4f9220 copies the local record into the message out) */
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
/* both operands named directly in the asm (0x4f9710 copies the message into the record 0x91b480) */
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
/* the statistics record views of 0x4f9020 (unit-private: gv.h's AICHAR is the shared character view) */
typedef struct ORDSAVE { /* the saved record of 0x4f9020 (15 words) */
  float col[4];          /* 0x00, ORDSTATS */
  int chars;             /* 0x10 */
  float rating;          /* 0x14 */
  float base;            /* 0x18 */
  int sumC, sumA;        /* 0x1c, 0x20 */
  float score;           /* 0x24 */
  float rate;            /* 0x28, ord_RatingRate */
  AITIME clock;          /* 0x2c, the clock stamp (ord_StatisticsClock) */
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
extern ORDSTATROUND ord_StatisticsHistory [16];
extern ORDMSGREC ord_MessageRecord;
extern ORDSTATS ord_Statistics;
extern GMHEAD gm_OwnNameHeads [8];
extern AIGRID ai_Grid[8][8];
extern GMCHARSTATS gm_CharacterStatistics;

/* dcp unit split: the declarations of ord before the moved functions */
#define ORD_CELLS                                                              \
  ((AIGRID *)ai_Grid) /* the grid as flat cells (row y, column x = y * 8 + x) */

/* dcp unit split: the definitions of ord the functions of f3gm use */
int ord_GetGridCell(struct D3VECTOR *p, int *x, int *y);

float
    ord_RatingRate; /* 0x91aaf4, the change rate of the rating (ord_AdvanceRatingBase; ls.c saves it) */
char ord_RatingBytes[16]; /* 0x91b460, 5 + 1 bytes */
AITIME
ord_StatisticsClock; /* 0x91b470, the clock of the last rating step (ord_AdvanceRatingBase) */

/* 0x4f8890, copies the kind record i (below 0x58) of ord_KindTable to out; 0 for a bad i */
int ord_GetKindRecord(int i, ORDKIND *out) {
  if (i >= 0x58)
    return 0;
  out->pair[0] = ord_KindTable[i].pair[0];
  out->pair[1] = ord_KindTable[i].pair[1];
  return 1;
}
/* 0x4f88c0, shifts the 15 rounds of ord_StatisticsHistory down by one (the oldest drops out) and fills the last one from ord_Statistics (out[1] .. out[3] and the score out[9]) and ai_RatingBase truncated */

void ord_AppendStatisticsRound(void) {
  memmove(&ord_StatisticsHistory[0], &ord_StatisticsHistory[1], 0x12c);
  ord_StatisticsHistory[15].noFirst = ord_Statistics.col[1];
  ord_StatisticsHistory[15].combined = ord_Statistics.col[2];
  ord_StatisticsHistory[15].noSecond = ord_Statistics.col[3];
  ord_StatisticsHistory[15].score = ord_Statistics.score;
  ord_StatisticsHistory[15].base = (int)ai_RatingBase;
}
/* 0x4f8920, rebuilds the three float sums of every cell of the 8 x 8 grid ai_Grid from the open crimes of ai_Crimes
   (state set, id not -1): the building of the crime's place (gm_BuildQuery(1, 1, place)) must have a scene object
   and a kind outside 0xb .. 0xd and not 0x10; its cell x, y (ord_GetGridCell), the law record of the crime
   (gv_GetTableRecord): w = count / crimeCount * guilt (the share of the crime's weight still to run); the center
   cell gets w * 0.5 in halfWeightSum, each cell of the 3 x 3 neighbourhood w in weightSum and w * 0.5 in
   halfWeightSum */

void ord_RebuildGridSums(void) {
  CRIME *p;
  CRIME r;
  AIDEC dec;
  int x;
  int y;
  float w;
  AIBLD *b;
  AIBTYPE *bt;
  struct D3OBJECT *q;
  int n;
  int i;
  int j;
  int xhi;
  int yhi;
  int xlo;
  int ylo;

  for (i = 0; i < 8; i++) {
    for (j = 0; j < 8; j++) {
      ai_Grid[i][j].weightSum = 0;
      ai_Grid[i][j].halfWeightSum = 0;
      ai_Grid[i][j].buildingCount = 0;
    }
  }
  for (n = 0; n < 0x200; n++) {
    p = &ai_Crimes[n];
    if (p->state == 0 || p->id == -1)
      continue;
    r = *p;
    b = gm_BuildQuery(1, 1, r.place);
    if (b == 0 || b->type == 0)
      continue;
    bt = &ai_BTypes[b->type];
    q = b->object;
    if (q == 0)
      continue;
    if ((bt->kind >= 0xb && bt->kind <= 0xd) || bt->kind == 0x10)
      continue;
    if (ord_GetGridCell(&q->pos, &x, &y) == 0)
      continue;
    gv_GetTableRecord(r.law, &dec);
    w = (float)r.count / dec.crimeCount * dec.guilt;
    ai_Grid[x][y].halfWeightSum += w * 0.5f;
    xhi = x + 1 > 8 ? 8 : x + 1;
    yhi = y + 1 > 8 ? 8 : y + 1;
    xlo = x - 1 < 0 ? 0 : x - 1;
    for (i = xlo; i <= xhi; i++) {
      ylo = y - 1 < 0 ? 0 : y - 1;
      for (j = ylo; j <= yhi; j++) {
        ORD_CELLS[j + i * 8].weightSum += w;
        ORD_CELLS[j + i * 8].halfWeightSum += w * 0.5f;
      }
    }
  }
}

float gm_IncomeRating();        /* 0x4f9ec0 */

/* 0x4f8ae0, the statistics of the characters and buildings into the 10-dword record out (floats but for the ints
   out[4], out[7], out[8]): counts the characters of kind 0 / 1 and their two buildings (bld / bld2), adds 1.0 to
   the grid cell of each building object (but kinds 0xb .. 0xd and 0x10); sums the kind table values of the 0x100
   building records (kind below 0x44, with an owner) and the building kind bytes +0x247 / +0x248; then normalises
   the grid cells and rates the result (ord_WeightedRecordSum, ord_StatisticsRating, gm_IncomeRating). out[0] the
   income rating, out[1] / out[3] the shares without a bld / bld2, out[2] the combined rating, out[4] the number of
characters, out[5] the rating, out[7] / out[8] the kind sums, out[9] the overall score */
void ord_ComputeStatistics(ORDSTATS *out) {
  int cnt, n1, n0, i, j, k;
  int sumA, sumC, sumD, s58, s54, s50, s4c;
  float cntf, f, m, sum, w, g;
  float q3, q1, q2,
      income; /* the inverted shares and the income rating of out->score */
  AICHAR *c;
  AIBLD *p;
  unsigned char *b;
  unsigned char *bt;
  ORDKIND *t;
  int rec[12];

  cnt = 0;
  n1 = 0;
  n0 = 0;
  sumA = 0;
  sumD = 0;
  sumC = 0;
  m = 0;
  sum = 0;
  ord_RebuildGridSums();
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id == 0xffff || c->kind != 0 && c->kind != 1)
      continue;
    cnt++;
    if (c->bld != 0) {
      int x, y;

      bt = (unsigned char *)ai_BTypes + c->bld->type * 0x24d;
      n0++;
      if (c->bld->object != 0 && (*bt < 0xb || *bt > 0xd) && *bt != 0x10 &&
          ord_GetGridCell(&c->bld->object->pos, &x, &y) != 0)
        ai_Grid[x][y].buildingCount += 1.0f;
    }
    if (c->bld2 != 0) {
      int x, y;

      bt = (unsigned char *)ai_BTypes + c->bld2->type * 0x24d;
      n1++;
      if (c->bld2->object != 0 && (*bt < 0xb || *bt > 0xd) && *bt != 0x10 &&
          ord_GetGridCell(&c->bld2->object->pos, &x, &y) != 0)
        ai_Grid[x][y].buildingCount += 1.0f;
    }
  }
  s50 = 0;
  s58 = 0;
  s4c = 0;
  s54 = 0;
  p = ai_Blds;
  for (i = 0; i < 0x100; i++, p++) {
    if (p->type == 0 || p->type >= 0x44 || p->owner == 0xffff)
      continue;
    t = &ord_KindTable[p->type];
    b = (unsigned char *)ai_BTypes + p->type * 0x24d;
    sumA += t->residents;
    sumC += t->w4;
    sumD += t->w2;
    if (t->w2 > 0) {
      s58 += b[0x247];
      s54 += b[0x248];
    }
    if (t->w6 != 0) {
      s50 += b[0x247];
      s4c += b[0x248];
    }
  }
  k = ord_KindTable[1].residents * 2;
  if (sumA <= k)
    sumA = k;
  cntf = (float)cnt;
  out->rating =
      cntf / sumA * ((float)s50 / s4c * ((float)s58 / s54) + 0.5) * sumD;
  out->sumC = sumC;
  out->chars = cnt;
  out->sumA = sumA;
  out->col[0] = gm_IncomeRating();
  /* @original the shares divide in double: two float divisions by cntf become one shared reciprocal (VC6), the
     original divides twice */
  out->col[3] = 1.0f - (float)(n1 / (double)cntf);
  out->col[1] = 1.0f - (float)(n0 / (double)cntf);

  for (i = 0; i < 8; i++) {
    for (j = 0; j < 8; j++) {
      m = max(m, ai_Grid[i][j].halfWeightSum);
      w = ai_Grid[i][j].weightSum > 1.0f ? ai_Grid[i][j].weightSum : 1.0f;
      ai_Grid[i][j].weightSum = w;
      g = ai_Grid[i][j].buildingCount / (cntf + cntf);
      ai_Grid[i][j].buildingCount = g;
      sum += ai_Grid[i][j].halfWeightSum / w * g;
    }
  }
  f = ord_WeightedRecordSum(rec);
  f = (float)((1.0 - (f * 0.7f + ord_StatisticsRating(rec) * 0.3)) * sum);
  out->col[2] = f;
  q3 = 1.0f - out->col[3];
  q1 = 1.0f - out->col[1];
  income = out->col[0];
  q2 = 1.0f - f;
  out->score = ((q2 + income + q1 + q3) * 0.25f + q2 * income * q1 * q3 * 2) *
               0.33333334f;
}
/* 0x4f8ed0, recomputes the statistics (ord_ComputeStatistics) into ord_Statistics, smooths the rating out[5] into
   ai_Rating (the first time ai_RatingBase starts at 0.95 of it), sets the change rate ord_RatingRate from the gap
   between the two, stamps ord_StatisticsClock and sends the record as message 0x41 (the ORDSAVE ord_LoadStatistics
   restores). The copy into ord_Statistics stands in both arms (VC6 hoists it in front of the branch, in the
   original's edi / esi / ecx order). */

void ord_UpdateStatistics(void) {
  ORDSTATS st;
  ORDSAVE m;

  ord_ComputeStatistics(&st);
  if (ai_RatingBase == 0.0f) {
    memcpy(&ord_Statistics, &st, sizeof ord_Statistics);
    ai_Rating = st.rating;
    ai_RatingBase = st.rating * 0.95;
  } else {
    memcpy(&ord_Statistics, &st, sizeof ord_Statistics);
    ai_Rating = (st.rating - ai_Rating) * 0.5f + ai_Rating;
  }
  ord_Statistics.rating = ai_Rating;
  ord_Statistics.base = ai_RatingBase;
  ord_RatingRate = (ai_Rating - ai_RatingBase) * 0.0007336182331406322;
  ord_StatisticsClock = ai_Time;
  m.col[0] = ord_Statistics.col[0];
  m.col[1] = ord_Statistics.col[1];
  m.col[2] = ord_Statistics.col[2];
  m.col[3] = ord_Statistics.col[3];
  m.chars = ord_Statistics.chars;
  m.rating = ai_Rating;
  m.base = ai_RatingBase;
  m.sumC = ord_Statistics.sumC;
  m.sumA = ord_Statistics.sumA;
  m.score = ord_Statistics.score;
  m.rate = ord_RatingRate;
  m.clock = ord_StatisticsClock;
  cm_SendMessage41(&m);
}
/* 0x4f9020, restores the statistics record from a saved record of 15 words (the fields of ORDSAVE): the five
   columns, ai_Rating / ai_RatingBase, the three values, the rate and the clock stamp; then rebuilds the rating
   bytes 0x91b460[0..4] from the characters' skill bytes +0x80..+0x84 (kind below 10, health above 0) and [5] from
   the weighted level +0xd, and runs ord_ReportStatistics. The inverse of ord_UpdateStatistics (0x4f8ed0).














   */

void ord_LoadStatistics(void *p) {
  ORDSAVE *s = p;
  AITIME *clk;
  float rating, base;
  int sum[5];
  int n, w, i, j;

  n = 0;
  w = 0;
  ord_Statistics.col[0] = s->col[0];
  ord_Statistics.col[1] = s->col[1];
  ord_Statistics.col[2] = s->col[2];
  ord_Statistics.col[3] = s->col[3];
  ord_Statistics.chars = s->chars;
  rating = s->rating;
  ord_Statistics.rating = rating;
  base = s->base;
  ord_Statistics.base = base;
  ord_Statistics.sumC = s->sumC;
  ord_Statistics.sumA = s->sumA;
  ord_Statistics.score = s->score;
  ord_RatingRate = s->rate;
  clk = &s->clock;
  ord_StatisticsClock = *clk;
  ai_RatingBase = base;
  ai_Rating = rating;
  for (i = 0; i < 5; i++)
    sum[i] = 0;
  for (j = 0; j < 768; j++) {
    if (ai_Chars[j].id != 0xffff && ORD_CHARKINDS[j].kind < 10 &&
        ORD_CHARKINDS[j].health > 0) {
      n++;
      i = 0;
      w += ORD_CHARKINDS[j].level * 5;
      for (; i < 5; i++)
        sum[i] += ORD_CHARKINDS[j].stats[i];
    }
  }
  for (i = 0; i < 5; i++)
    ord_RatingBytes[i] = (char)(int)((double)sum[i] / (double)n);
  ord_RatingBytes[5] = (char)(int)((double)w / (double)n);
  ord_ReportStatistics();
}

/* 0x4f9170, copies the 9 ints of the record 0x91b480 (the clear-able table of 0x4f82a0) to out */
void ord_GetMessageRecord(ORDMSGREC *out) {
  memcpy(out, &ord_MessageRecord, 0x24);
}
/* 0x4f9190, sends the message 0x4c5e80 built from the record 0x91b480 with its fields replaced by
   (a, 0, ai_Time, b, c, 0, d, 0, 0) and the tag 'init' at +0x24: the first frame of a game */

void ord_InitMessageRecord(int a, float b, float c, float d) {
  ORDINITMSG m;

  ORD_COPY(&m, offset ord_MessageRecord, 0x24);
  m.tag = 0x696e6974;
  m.record.enabled = a;
  m.record.count = 0;
  m.record.time = ai_Time.year;
  m.record.base = b;
  m.record.scale = c;
  m.record.value = 0.0f;
  m.record.limit = d;
  m.record.phase = 0;
  m.record.stage = 0;
  cm_SendMessage56(&m);
}

/* 0x4f9220, advances the message event record 0x91b480 (ORDMSGREC): disabled it does nothing; idle (phase 0) it
   adds random * scale + base to the accumulator and, above the limit, counts the message, timestamps the record,
   picks the next phase from a 16-entry table chosen by the stage (stage 0 goes straight to phase 3, stage 4 resets
   the stage), sends the long message 0x59 / 0x4e / 0x50 to the player (character ai_PlayerChar, gm_AddTime later)
   and finally the whole record (message 0x4c5e80, tag 'set '); running, it returns while he_FindEvent (1, 0, the
   phase's event) exists, else clears the phase and the accumulator. */
void ord_UpdateMessageEvent(void) {
  ORDMSGREC r;
  ORDINITMSG out;
  AIMSG msg;

  if (ord_MessageRecord.enabled != 1)
    return;
  r = ord_MessageRecord;
  if (ord_MessageRecord.phase > 0) {
    if (ord_MessageRecord.phase == 1) {
      if (he_FindEvent(1, 0, 0x59) != 0)
        return;
    } else if (ord_MessageRecord.phase == 2) {
      if (he_FindEvent(1, 0, 0x4e) != 0)
        return;
    } else if (ord_MessageRecord.phase == 3) {
      if (he_FindEvent(1, 0, 0x50) != 0)
        return;
    }
    r.phase = 0;
    r.value = 0.0f;
  } else if ((r.value = util_RandomF() * r.scale + r.base + r.value) >
             r.limit) {
    memset(&msg, 0, sizeof(msg));
    r.count++;
    r.time = ai_Time.year;
    if (r.stage >= 4) {
      r.stage = 0;
      r.phase = 3;
    } else if (r.stage == 0) {
      r.phase = 3;
    } else if (r.stage == 1) {
      int t[16] = {0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2};

      r.phase = t[util_Random(0x10)] + 1;
    } else if (r.stage == 2) {
      int t[16] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 2, 2};

      r.phase = t[util_Random(0x10)] + 1;
    } else {
      int t[16] = {0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 2, 2};

      r.phase = t[util_Random(0x10)] + 1;
    }
    if (r.phase == 1) {
      msg.type = 0x59;
      msg.to = ai_PlayerChar->netId;
      msg.fromId = -1;
      msg.time = ai_Time;
      msg.flags = 2;
      msg.arg[0] = util_Random(3) * 3;
      msg.time = ai_Time;
      msg.time.min = 0;
      if (ai_Time.hour < 0x17 && ai_Time.hour >= 7)
        gm_AddTime(&msg.time, util_Random(4), util_Random(2) * 0x1e, 0);
      else
        gm_AddTime(&msg.time, util_Random(4) + 7, util_Random(2) * 0x1e, 0);
      cm_SendLongMessage(&msg);
    } else if (r.phase == 2) {
      msg.type = 0x4e;
      msg.to = ai_PlayerChar->netId;
      msg.fromId = -1;
      msg.arg[0] = -1;
      msg.flags = 1;
      msg.word9c = 1000;
      msg.time = ai_Time;
      msg.time.min = 0;
      if (ai_Time.hour >= 0x17)
        gm_AddTime(&msg.time, util_Random(4) + 7, util_Random(2) * 0x1e, 0);
      else
        gm_AddTime(&msg.time, util_Random(4), util_Random(2) * 0x1e, 0);
      cm_SendLongMessage(&msg);
    } else if (r.phase == 3) {
      msg.type = 0x50;
      msg.to = ai_PlayerChar->netId;
      msg.fromId = -1;
      msg.time = ai_Time;
      msg.flags = 2;
      msg.arg[0] = -1;
      msg.word9c = 1000;
      if (ai_Time.hour >= 0x17)
        gm_AddTime(&msg.time, util_Random(4) + 7, util_Random(2) * 0x1e, 0);
      else
        gm_AddTime(&msg.time, util_Random(4), util_Random(2) * 0x1e, 0);
      cm_SendLongMessage(&msg);
    }
    r.stage = r.phase;
  }
  ORD_COPY3(&out, &r, 0x24);
  out.tag = 0x73657420;
  cm_SendMessage56(&out);
}
/* 0x4f9710, the handler of the message 0x4c5e80 sends (0x4f9190): the tag at +0x24 'init' / 'set ' (stored
   byte-swapped, as the message carries it) copies the 9 ints to the record 0x91b480 (1); 'dsbl' / 'enbl' clear /
   set its first int (1); anything else 0 */

int ord_HandleMessageRecord(ORDINITMSG *m) {
  switch ((unsigned)m->tag) {
  case 0x656e626c: /* 'enbl' */
    ord_MessageRecord.enabled = 1;
    break;
  case 0x6473626c: /* 'dsbl' */
    ord_MessageRecord.enabled = 0;
    break;
  case 0x696e6974: /* 'init' */
  case 0x73657420: /* 'set ' */
    ORD_COPY_AT(offset ord_MessageRecord, m, 0x24);
    break;
  default:
    return 0;
  }
  return 1;
}
/* 0x4f97a0, byte i (below 5) of 0x91b460, 0x7e for others */

unsigned char ord_GetRatingByte(int i) {
  if (i >= 5)
    return 0x7e;
  return ord_RatingBytes[i];
}
/* 0x4f97c0, the ratio of the sums of the bytes +0x247 and +0x248 of the building records (ai_BTypes, 0x24d bytes per kind) of the 32 slots (0xa9 bytes each, the byte +0xa9 of the table 0x889f74 points to = the kind, 0 = free); the first sum over the second, 0 when the second is 0 */

float ord_BuildingCapacityRatio(void) {
  int a;
  int b;
  int i;
  AIBLD *p;
  AIBTYPE *r;

  a = 0;
  b = 0;
  p = &ai_Blds[1];
  for (i = 0; i < 0x20; i++) {
    if (p->type != 0) {
      r = &ai_BTypes[p->type];
      a += r->level;
      b += r->maxLevel;
    }
    p++;
  }
  if (b != 0)
    return (float)a / b;
  return 0.0f;
}
/* 0x4f9850, ord_ReportStatistics, in a game year >= 8 divisible by 4: averages the last four rounds of the
   statistics history (ord_StatisticsHistory[12..15]) into a = the share without the second object, b = the share
   without the first object, c = the combined score and d = the overall score; rates a / b / c against 0.15 (the
   texts 0x1c11 .. 0x1c14 when the share is low, 0x1c15 .. 0x1c18 when it is high) and the income rating of
   gm_IncomeRating (0x4f9ec0) against 0 (0x1c13 / 0x1c17). The lowest m of a / b / c and the rating above 0.2
   picks the tier phrase, k being the last column greater than the minimum so far (the original's test, not the
   column of the minimum): below 0.3 the base text id ids[k], below
   0.5 ids[k + 2], else ids[k + 4], formatted as ids[x] and ids[x] + 1 with "%s%s"; the four base ids are 0x1bf5 /
   0x1bfb / 0x1c01 / 0x1c07. d above 0.55 formats the sentence 0x1c0d (ending 0x1c0e), below 0.45 the sentence
   0x1c0f (ending 0x1c10), and sends it (flag 1) and then the tier phrase to every player character (kind 6, its
   netId) through he_ShowNews (0x53dda0, event 0x5f8); with a d in between the tier phrase goes out alone. */

void ord_ReportStatistics(void) {
  float a, b, c, d, v, m;
  int txt0, txt1, txt2, txt3, k, i;
  int ids
      [4]; /* the base text id of the four columns; the higher tiers are the entries
              2 / 4 further, as the original indexes them (the tie k on a 4-element
              table is the original's own indexing, kept for the byte check) */
  char sentence[0x200];
  char tierText[0x200];
  int any;

  if (ai_Time.year < 8 || ai_Time.year % 4 != 0)
    return;
  a = (ord_StatisticsHistory[15].noSecond + ord_StatisticsHistory[14].noSecond +
       ord_StatisticsHistory[13].noSecond +
       ord_StatisticsHistory[12].noSecond) *
      0.25f;
  b = (ord_StatisticsHistory[15].noFirst + ord_StatisticsHistory[14].noFirst +
       ord_StatisticsHistory[13].noFirst + ord_StatisticsHistory[12].noFirst) *
      0.25f;
  c = (ord_StatisticsHistory[15].combined + ord_StatisticsHistory[14].combined +
       ord_StatisticsHistory[13].combined +
       ord_StatisticsHistory[12].combined) *
      0.25f;
  d = (ord_StatisticsHistory[15].score + ord_StatisticsHistory[14].score +
       ord_StatisticsHistory[13].score + ord_StatisticsHistory[12].score) *
      0.25f;
  v = gm_IncomeRating();
  txt0 = a <= 0.15 ? 0x1c11 : 0x1c15;
  txt1 = b <= 0.15 ? 0x1c12 : 0x1c16;
  txt2 = v >= 0.0 ? 0x1c13 : 0x1c17;
  txt3 = c <= 0.15 ? 0x1c14 : 0x1c18;
  k = 0;
  any = 0;
  m = a;
  if (b > m)
    k = 1;
  m = m < b ? m : b;
  if (v > m)
    k = 2;
  m = m < v ? m : v;
  if (c > m)
    k = 3;
  m = m < c ? m : c;
  if (m > 0.2) {
    ids[0] = 0x1bf5;
    ids[1] = 0x1bfb;
    ids[2] = 0x1c01;
    ids[3] = 0x1c07;
    if (m < 0.3) {
      txt_Format(tierText, (intptr_t)"%s%s", ids[k], ids[k] + 1);
      any = 1;
    } else if (m < 0.5) {
      txt_Format(tierText, (intptr_t)"%s%s", ids[k + 2], ids[k + 2] + 1);
      any = 1;
    } else {
      txt_Format(tierText, (intptr_t)"%s%s", ids[k + 4], ids[k + 4] + 1);
      any = 1;
    }
  }
  if (d > 0.55) {
    txt_Format(sentence, 0x1c0d, txt0, txt1, txt2, txt3, 0x1c0e);
    for (i = 0; i < 768; i++)
      if (ai_Chars[i].kind == 6) {
        he_ShowNews(ai_Chars[i].netId, -1, sentence, 1, 0x5f8, 0);
        if (any)
          he_ShowNews(ai_Chars[i].netId, -1, tierText, 0, 0x5f8, 0);
      }
    return;
  }
  if (d < 0.45) {
    txt_Format(sentence, 0x1c0f, txt0, txt1, txt2, txt3, 0x1c10);
    for (i = 0; i < 768; i++)
      if (ai_Chars[i].kind == 6) {
        he_ShowNews(ai_Chars[i].netId, -1, sentence, 1, 0x5f8, 0);
        if (any)
          he_ShowNews(ai_Chars[i].netId, -1, tierText, 0, 0x5f8, 0);
      }
    return;
  }
  if (any) {
    for (i = 0; i < 768; i++)
      if (ai_Chars[i].kind == 6)
        he_ShowNews(ai_Chars[i].netId, -1, tierText, 0, 0x5f8, 0);
  }
}
/* 0x4f9c00, advances the float 0x6f1b9c by the time since the stamp 0x91b470 (14 bytes, the layout of the clock 0x770ae0): 0x4fe280 (stamp, clock) gives the elapsed steps k; no step: the stamp is set to the clock; otherwise, when the float 0x6f1ba0 is not 0 and the clock's hour (word at +4) is between 7 and 0x14, 0x6f1b9c += k * the float 0x91aaf4, clamped to 0x6f1ba0 * 0.25, and the stamp = the clock */

void ord_AdvanceRatingBase(void) {
  int k;
  double lim;

  k = gm_MinutesBetween(&ord_StatisticsClock, &ai_Time);
  if (k == 0) {
    ord_StatisticsClock = ai_Time;
    return;
  }
  if (ai_Rating != 0 && ai_Time.hour > 6 && ai_Time.hour < 0x15) {
    ai_RatingBase = k * ord_RatingRate + ai_RatingBase;
    lim = ai_Rating * 0.25;
    if (ai_RatingBase < lim)
      ai_RatingBase = (float)lim;
    ord_StatisticsClock = ai_Time;
  }
}
/* 0x4f9ce0, a rating from the table records 0 and 1 of 0x4f2720 (their int +0x18): (4 - rec0[6]) * 0.25 * 0.75 + (1 - rec1[6]) * 0.25 */

float ord_StatisticsRating(int *rec) {
  AIDEC ra;
  AIDEC rb;

  gv_GetTableRecord(0, &ra);
  gv_GetTableRecord(1, &rb);
  return (float)(4 - ra.cur) * 0.25f * 0.75 + (1 - rb.cur) * 0.25;
}
/* 0x4f9d40, the weighted sum of the +0x18 ints (rec[6]) of the twelve table records 0x11 .. 0x1c of gv_GetTableRecord (0x4f2720) with the weights 0.06 0.05 0.08 0.04 0.13 0.1 0.13 0.12 0.14 0.15 and two zeros (the array is twelve long like the record range); the ints themselves are stored to out[0 .. 11]
   @deep deep s77: c2trace --raw: i and the w pointer IV k#e4 queue at prio 64 sav 14 refs 5 each; the tie
   field is i 25 against the IV 24 (a probe before the loop raises both by one, one after the loop neither,
   one inside the loop adds 11 prio to both: the tie is no lever reachable by placing statements). --prio:
   the same three blocks for both (block 0 def +6, the empty preheader -2, the loop body +60). flip.py
   --want 'mov edi, 17': only meaning changes hit (the out store duplicated = one more IV reference, i as
   short / char); probe3 sweeps without a hit: the s75 IL-volume round (if (0) calls, dead loads, extern
   probe stores; 1-40 copies at five places: only 7+ probe stores IN the loop flip it, by pressure, and
   they emit code), and 32 whole-function variants (rec / fv declared in the loop body, long i, i < 0x11 +
   12, sum declared after w). sum += out[i - 0x11] * w[..] (reading the stored int back) loads rec.cur
   again (18 ins). Untried idea: something that adds an IV reference without code (a second use of &w[i -
   0x11] or of out[i - 0x11] that VC6 folds). prior: deep s33: rec is the AIDEC record gv_GetTableRecord
   fills (rec.cur = +0x18; same code). Mechanism (c2trace --seq): i and the w pointer IV (k#e4) tie at prio
   64 (both referenced in the same three blocks with equal costs: i push / cmp / inc, the IV fmul / out
   store / add); the tie key gives i 25 and the IV 24 (always i's key minus one: probe statements at the
   top / in the loop / after it move both), so i takes esi first. The original's IV in esi needs it above i
   by priority: one more IV reference in the loop body or one fewer of i, without a code change. Tried: int
   i = 0 / ++i (= control), i initialized at the declaration / as its own statement / while form (=
   control), i = 0x11 first in the function (16 ins, same loop), w before sum (18). climb --rounds 2: best
   = start. */

float ord_WeightedRecordSum(int *out) {
  float sum = 0;
  float w[12] = {0.06f, 0.05f, 0.08f, 0.04f, 0.13f,
                 0.1f,  0.13f, 0.12f, 0.14f, 0.15f};
  AIDEC rec;
  int i;
  float fv;

  for (i = 0x11; i < 0x1d; i++) {
    gv_GetTableRecord(i, &rec);
    fv = (float)rec.cur;
    out[i - 0x11] = rec.cur;
    sum += fv * w[i - 0x11];
  }
  return sum;
}
/* 0x4f9e00, copies the last statistics record (ord_Statistics, ten floats) to o, overwrites out[6] with the float
   bits of ord_Statistics's base field's live value (ai_RatingBase) and returns out[9] (the score); 0 for no o */

float ord_GetStatistics(ORDSTATS *o) {
  if (o == 0)
    return 0.0f;
  memcpy(o, &ord_Statistics, sizeof(*o));
  o->base = ai_RatingBase;
  return o->score;
}

/* 0x4f9e30, the statistics screen: opens the form "misc\statistics_taxes", prints one line per round
   ("Runde %i:   %T$N": the game time - 0x10 + i and the round's value of the income history, 17 of them),
   then waits in the sv_RunFrame loop until a mouse event pops the request */

void gm_StatisticsScreen(void) {
  int f;
  int i;

  f = d2_OpenForm(0, 0, "misc\\statistics_taxes");
  d2_CentreViewWindows(f);
  d2_SetPointerSprite(0, 0);
  d2_SetForm(f, 0);
  for (i = 0; i < 0x11; i++)
    io_PrintText((intptr_t)"Runde %i:   %T$N", ai_Time.year - 0x10 + i,
                 gm_IncomeHistory[0][i]);
  do {
    if (dm_L.rup != 0)
      sv_PopRequest = 1;
  } while (sv_RunFrame(gm_StatisticsScreen, 0x677c7) != 0);
  d2_CloseView(f);
}
/* 0x4f9ec0, the income rating 0 .. 1: a weighted sum over the income kinds 9 .. 0xf of the table 0x4f2720
   (weights 0.3 0.25 0.12 0.1 0.05 0.08 0.1), each value normalized by its record's range:
   sum of (1 - (v - lo) / (hi - lo)) * weight; the original's return adds the last term x once more */

float gm_IncomeRating(void) {
  float w[7];
  float sum;
  float x;
  AIDEC rec;
  int i;

  w[0] = 0.3f;
  w[1] = 0.25f;
  w[2] = 0.12f;
  w[3] = 0.1f;
  w[4] = 0.05f;
  w[5] = 0.08f;
  w[6] = 0.1f;
  sum = 0.0f;
  for (i = 9; i <= 0xf; i++) {
    gv_GetTableRecord(i, &rec);
    x = (1.0 - ((double)rec.cur - rec.min) / ((double)rec.max - rec.min)) *
        w[i - 9];
    sum = sum + x;
  }
  return sum + x;
}
/* 0x4f9f60, income kind 1 of the character id (rate of the record 9 * 0.01 * the character's int at +0x19c, not below 0): stores kind 1, the amount (+8 + 4k) and the record's rate (+0x20 + 4k) in the first free slot k of the 6 of out;
   flag 1 sends the amount to the player, flag 2 adds it to the sum 0x91b5c0. Returns 1 (slot found) or 0 */

int gm_IncomeKind1(unsigned id, GMINCOME *out, unsigned char flags) {
  AIDEC rec;
  int k, n, cnt;
  float x;
  AIBLD *b;
  AIOBJ *o;

  gv_GetTableRecord(9, &rec);
  for (k = 0; k < 6; k++) {
    if (out->kind[k] == 0)
      break;
  }
  if (k >= 6)
    return 0;
  cnt = ai_Chars[(unsigned short)id].wage;
  x = rec.cur * 0.01f;
  x = x * cnt;
  if (!(x > 0.0f))
    x = 0.0f;
  n = (int)x;
  if (cnt > 0) {
    out->kind[k] = 1;
    out->amount[k] = n;
    out->rate[k] = rec.cur;
    if (flags & 1) {
      b = gm_FirstBuilding(1);
      o = gm_Query(b->objList, 2, 6, 0, 0x115);
      cm_SendMoveGoodsUnchecked(o->objId, ai_Chars[(unsigned short)id].netId, 0,
                                n);
      gm_NetMsgCount++;
    }
    if (flags & 2)
      gm_IncomeHistory[0][16] += n;
  }
  return 1;
}
/* 0x4fa060, income kind 2 (the record 10, the int at +0x19c; sum 0x91b604): a copy of 0x4f9f60 */

int gm_IncomeKind2(unsigned id, GMINCOME *out, unsigned char flags) {
  AIDEC rec;
  int k, n, cnt;
  float x;
  AIBLD *b;
  AIOBJ *o;

  gv_GetTableRecord(10, &rec);
  for (k = 0; k < 6; k++) {
    if (out->kind[k] == 0)
      break;
  }
  if (k >= 6)
    return 0;
  cnt = ai_Chars[(unsigned short)id].wage;
  x = rec.cur * 0.01f;
  x = x * cnt;
  if (!(x > 0.0f))
    x = 0.0f;
  n = (int)x;
  if (cnt > 0) {
    out->kind[k] = 2;
    out->amount[k] = n;
    out->rate[k] = rec.cur;
    if (flags & 1) {
      b = gm_FirstBuilding(1);
      o = gm_Query(b->objList, 2, 6, 0, 0x115);
      cm_SendMoveGoodsUnchecked(o->objId, ai_Chars[(unsigned short)id].netId, 0,
                                n);
      gm_NetMsgCount++;
    }
    if (flags & 2)
      gm_IncomeHistory[1][16] += n;
  }
  return 1;
}
/* 0x4fa160, the income kind 3 of the character id: the rate of the decision 0xd percent of the character's v1a8
   into the first free entry of out (0 when out is full; no entry, but 1, when v1a8 is not positive); flags 1 moves
   the amount from the character to the player's object of the first building when the character's goods are
   worth it, flags 2 clears v1a8 and adds the amount to the income sum of row 2 */

int gm_IncomeKind3(unsigned id, GMINCOME *out, unsigned char flags) {
  int rate;
  AIDEC rec;
  int k, n, base;
  float x;
  AIBLD *b;
  AIOBJ *o;

  gv_GetTableRecord(0xd, &rec);
  rate = rec.cur;
  b = gm_FirstBuilding(1);
  gm_Query(b->objList, 2, 6, 0, 0x115);
  for (k = 0; k < 6; k++) {
    if (out->kind[k] == 0)
      break;
  }
  if (k >= 6)
    return 0;
  id &= 0xffff;
  base = ai_Chars[id].v1a8;
  x = rate * 0.01f;
  x = x * base;
  if (!(x > 0))
    x = 0;
  n = (int)x;
  if (base > 0) {
    out->kind[k] = 3;
    out->amount[k] = n;
    out->rate[k] = rate;
    if (flags & 1) {
      b = gm_FirstBuilding(1);
      o = gm_Query(b->objList, 2, 6, 0, 0x115);
      if (gm_GetGoodsValue(&ai_Chars[id]) >= n)
        cm_SendMoveGoodsUnchecked(o->objId, ai_Chars[id].netId, ai_OwnPlayer,
                                  n);
    }
    if (flags & 2) {
      ai_Chars[id].v1a8 = 0;
      gm_IncomeHistory[2][16] += n;
    }
  }
  return 1;
}
/* 0x4fa2a0, the income kind 4 of the character id: the rate of the decision 0xc percent of the character's trade
   sums v1a0 + v1a4 into the first free entry of out (0 when out is full; no entry, but 1, when the sum is not
   positive); flags 1 moves the amount from the character to the object of the first building (one more net
   message), flags 2 adds it to the income sum of row 3 */

int gm_IncomeKind4(unsigned id, GMINCOME *out, unsigned char flags) {
  int rate;
  AIDEC rec;
  int k, n, base;
  float x;
  AIBLD *b;
  AIOBJ *o;

  gv_GetTableRecord(0xc, &rec);
  rate = rec.cur;
  b = gm_FirstBuilding(1);
  gm_Query(b->objList, 2, 6, 0, 0x115);
  id &= 0xffff;
  base = ai_Chars[id].v1a0 + ai_Chars[id].v1a4;
  x = (float)(rate * 0.01f);
  x = (float)(x * base);
  if (!(x > 0))
    x = 0;
  n = (int)x;
  for (k = 0; k < 6; k++) {
    if (out->kind[k] == 0)
      break;
  }
  if (k >= 6)
    return 0;
  if (base > 0) {
    out->kind[k] = 4;
    out->rate[k] = rate;
    out->amount[k] = n;
    if (flags & 1) {
      b = gm_FirstBuilding(1);
      o = gm_Query(b->objList, 2, 6, 0, 0x115);
      cm_SendMoveGoodsUnchecked(o->objId, ai_Chars[id].netId, 0, n);
      gm_NetMsgCount++;
    }
    if (flags & 2)
      gm_IncomeHistory[3][16] += n;
  }
  return 1;
}
/* 0x4fa3d0, income kind 5 of the character id: the rate of the record 0xb percent of the character's wage at
   0x19c into the first free entry of out; flag 1 sends the amount from the character to all players (-1), flag 2
   adds it to the income sum of row 4 */

int gm_IncomeKind5(unsigned id, GMINCOME *out, unsigned char flags) {
  AIDEC rec;
  int k, n, cnt;
  float x;

  gv_GetTableRecord(0xb, &rec);
  for (k = 0; k < 6; k++) {
    if (out->kind[k] == 0)
      break;
  }
  if (k >= 6)
    return 0;
  cnt = ai_Chars[(unsigned short)id].wage;
  x = rec.cur * 0.01f;
  x = x * cnt;
  if (!(x > 0.0f))
    x = 0.0f;
  n = (int)x;
  if (cnt > 0) {
    out->kind[k] = 5;
    out->amount[k] = n;
    out->rate[k] = rec.cur;
    if (flags & 1) {
      cm_SendMoveGoodsUnchecked(-1, ai_Chars[(unsigned short)id].netId, 0, n);
      gm_NetMsgCount++;
    }
    if (flags & 2)
      gm_IncomeHistory[4][16] += n;
  }
  return 1;
}
/* 0x4fa4b0, collects the incomes of the character id into the record out (cleared first): none (0) for a free
   record, one not in use (health 0) or one under age (gm_IsUnderAge); else the kind 1 or 2 (2 when the title group
   of the character's job has a town object, amt_HasTownObject), 5, 3 (only when v1a8 is positive) and 4. Returns 1 */

int gm_CharacterIncomes(unsigned id, GMINCOME *out, unsigned char flags) {
  int i, k;
  AICHAR *c;

  i = (unsigned short)id;
  c = &ai_Chars[i];
  for (k = 0; k < 0xe; k++)
    ((int *)out)[k] = 0;
  if (c->id == 0xffff)
    return 0;
  if (c->health == 0)
    return 0;
  if (gm_IsUnderAge(id) != 0)
    return 0;
  if (amt_HasTownObject(gm_TitleGroup(c->jobId)) != 0)
    gm_IncomeKind2(id, out, flags);
  else
    gm_IncomeKind1(id, out, flags);
  gm_IncomeKind5(id, out, flags);
  if (ai_Chars[i].v1a8 > 0)
    gm_IncomeKind3(id, out, flags);
  gm_IncomeKind4(id, out, flags);
  return 1;
}

struct AMTKIND;
void gm_ShiftLoyalty();                                  /* 0x4fb0e0 */

/* 0x4fa580, the upkeep of the characters: rate = gm_PlayerFactor (0xe - the decision 5's value, the own player); for
   every character in use of the kind 0 with a home (bld2): in debt (gm_GetGoodsValue negative), one without a
   building or partner whose debt is above twice the rate loses 5000 health, one with a building lowers its relation
   to the building's owner by 10; then a home of the building kind 1 pays the rate to the player's seat object
   (gm_PlayerSeat (1)). Pumps the net after every 0x40 messages */
void gm_CharacterUpkeep(void) {
  AIOBJ *seat;
  AIDEC rec;
  AICHAR *c;
  char *b;
  int rate, i, v;

  seat = gm_PlayerSeat(1);
  gv_GetTableRecord(5, &rec);
  rate = 0xe - rec.cur;
  rate = gm_PlayerFactor(rate, ai_OwnPlayer);
  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
    if (c->id == 0xffff || c->health == 0 || c->kind != 0 || c->bld2 == 0)
      continue;
    b = (char *)ai_BTypes + c->bld2->type * 0x24d;
    v = gm_GetGoodsValue(c);
    if (v < 0) {
      if (c->bld == 0 && c->relatives[0] == -1 && abs(v) > rate * 2) {
        gm_AddHealth(i, -5000);
        gm_NetMsgCount++;
        continue;
      }
      if (c->bld != 0) {
        cm_SendRelations(ai_Chars[c->bld->owner].netId, c->netId, -10, 1);
        gm_NetMsgCount++;
      }
    }
    if (*b == 1) {
      cm_SendMoveGoodsUnchecked(seat->objId, c->netId, 0, rate);
      gm_NetMsgCount++;
    }
  }
  gm_NetMsgCount = 0;
}
/* 0x4fa700, the wages of the character id: out gets the two profession ids, the wage kind 0x23 .. 0x27 by the
   highest privilege flag 0x200 .. 0x2000 (0x1000 first), and for a person in use (kind below 10, alive) with a
   profession or a privilege the three wages: the AMTKIND salary of each times 32 times amt_Pay of the decision
   0xf's value. flag != 0 pays them (the player's seat object must exist): one goods move each from the character,
   and for the kind 3 a random extra ((0 .. level + 1) + level) * 0x1900 and a money delta of the level.
   Returns 1 when the wages were computed */

int gm_CharacterWages(
    unsigned short id, int flag,
    ORDWAGES *
        out) /* the callers pass a 16-bit id and the original call site loads it without an extension (0x4f5a80: mov cx,[esi]) */
{
  int res;
  AMTKIND kind;
  AIDEC rec;
  float pay;
  AIBLD *b;
  int f, k;
  int extra;

  res = 0;
  out->job = ai_Chars[id].officeKind;
  out->job2 = ai_Chars[id].secondOffice;
  f = ai_Chars[id].flags1cc;
  if (f & 0x1000)
    k = 0x26;
  else if (f & 0x2000)
    k = 0x27;
  else if (f & 0x800)
    k = 0x25;
  else if (f & 0x400)
    k = 0x24;
  else
    k = (f & 0x200) ? 0x23 : 0;
  out->kind = k;
  out->amount = 0;
  out->amount2 = 0;
  out->amount3 = 0;
  if (ai_Chars[id].id != 0xffff && ai_Chars[id].kind < 10 &&
      ai_Chars[id].health > 0 &&
      (ai_Chars[id].officeKind != 0 || ai_Chars[id].secondOffice != 0 ||
       (ai_Chars[id].flags1cc & 0xe00) != 0)) {
    gv_GetTableRecord(0xf, &rec);
    pay = amt_Pay[rec.cur];
    amt_GetKind(ai_Chars[id].secondOffice, &kind);
    out->amount2 = (int)(kind.salary * 32 * pay);
    amt_GetKind(ai_Chars[id].officeKind, &kind);
    out->amount = (int)(kind.salary * 32 * pay);
    amt_GetKind(out->kind, &kind);
    out->amount3 = (int)(kind.salary * 32 * pay);
    res = 1;
    if (flag != 0) {
      b = gm_FirstBuilding(1);
      if (b == 0)
        return 0;
      if (gm_Query(b->objList, 2, 6, 0, 0x115) == 0)
        return 0;
      if (out->amount != 0) {
        cm_SendMoveGoodsUnchecked(ai_Chars[id].netId, -1, 0, out->amount);
        gm_NetMsgCount++;
      }
      if (out->amount2 != 0) {
        cm_SendMoveGoodsUnchecked(ai_Chars[id].netId, -1, 0, out->amount2);
        gm_NetMsgCount++;
      }
      if (out->amount3 != 0) {
        cm_SendMoveGoodsUnchecked(ai_Chars[id].netId, -1, 0, out->amount3);
        gm_NetMsgCount++;
      }
      if (ai_Chars[id].kind == 3) {
        extra = (util_Random(kind.level + 2) + kind.level) * 0x1900;
        cm_SendMoveGoodsUnchecked(ai_Chars[id].netId, -1, 0, extra);
        cm_SendMoneyDelta(ai_Chars[id].netId, kind.level);
        gm_NetMsgCount += 2;
      }
    }
  }
  return res;
}
/* 0x4fa9b0, runs 0x4fa700 (i, 1, out) for all 0x300 characters, flushing the messages every 0x40 */

void gm_PayAllCharacterWages(void) {
  ORDWAGES out;
  int i;

  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    gm_CharacterWages(i, 1, &out);
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
  }
  gm_NetMsgCount = 0;
}
/* 0x4faa00, the worth mood of the characters: for every character in use (kind below 10, alive) shifts the worth
   history down (worth[0 .. 2] = worth[1 .. 3]) and stores the current worth (gm_GetWorth) in worth[3], as one field
   block; moves mood3Rate halfway to the mean of min (the history's average / the worth, 1) and 1 - the worth / the
   richest character's (gm_FindRichest); lowers the mood 3 value by 5 percent. Pumps the net after every 0x40
   messages */

void gm_UpdateWorthMood(void) {
  short id;
  int top;
  AICHAR *c;
  int i, k, sum, cnt, avg, a, v;
  float q, lim;

  gm_FindRichest(&id, &top);
  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
    if (c->id == 0xffff || c->kind >= 10 || !(c->health > 0))
      continue;
    sum = 0;
    cnt = 0;
    a = gm_GetWorth(c->id);
    cm_BeginFieldBlock(c, c->netId);
    for (k = 0; k < 3; k++) {
      v = c->worth[k + 1];
      sum += v;
      cnt += v != 0;
      cm_AddFieldDelta(4, 1, (short)((char *)&c->worth[k] - cm_FieldObject),
                       &v);
    }
    avg = (a + sum) / (cnt + 1);
    cm_AddFieldDelta(4, 1, (short)((char *)&c->worth[3] - cm_FieldObject), &a);
    lim = (float)avg / (float)a < 1.0 ? (float)avg / (float)a : 1.0;
    q = 1.0f - (float)a / top;
    cm_SendFieldDeltas();
    gm_NetMsgCount++;
    cm_SendFloatDelta(c->netId, 0x1e4,
                      -(c->mood3Rate - (float)((lim + q) * 0.5)));
    q = -(c->mood[3][2] - c->mood[3][2] * 0.95);
    ai_BeginNeedBlock(c);
    ai_AddNeedDelta(3, q);
    ai_SendNeedBlock();
    gm_NetMsgCount++;
  }
  gm_NetMsgCount = 0;
}
/* 0x4fabe0, the end of the day for the incomes: shifts the 17-round history of each of the five income sums one
   place and clears the current sums; settles every character's incomes (gm_CharacterIncomes) and clears its
   v198 / wage; with flag 1 also shifts the loyalties (gm_ShiftLoyalty) and lists up to 8 owned buildings of the
   query (1, 5, 7) with their type levels (the list is not used further); then clears every building's roundSum
   and, for the kinds 11 .. 13, its daySum. */

void gm_EndDayIncomes(unsigned flags) {
  AIBLD *b;
  int i, n;
  AIBTYPE *bt;
  unsigned levels[8];
  union { /* one buffer: the original's frame holds the list where the incomes were */
    GMINCOME inc;
    AIBLD *list[8];
  } u;

  memmove(gm_IncomeHistory[0], gm_IncomeHistory[0] + 1, 16 * sizeof(int));
  memmove(gm_IncomeHistory[1], gm_IncomeHistory[1] + 1, 16 * sizeof(int));
  memmove(gm_IncomeHistory[2], gm_IncomeHistory[2] + 1, 16 * sizeof(int));
  memmove(gm_IncomeHistory[3], gm_IncomeHistory[3] + 1, 16 * sizeof(int));
  memmove(gm_IncomeHistory[4], gm_IncomeHistory[4] + 1, 16 * sizeof(int));
  gm_IncomeHistory[0][16] = 0;
  gm_IncomeHistory[1][16] = 0;
  gm_IncomeHistory[2][16] = 0;
  gm_IncomeHistory[3][16] = 0;
  gm_IncomeHistory[4][16] = 0;
  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    gm_CharacterIncomes(i, &u.inc, flags);
    ai_Chars[i].wage = 0;
    ai_Chars[i].spent198 = 0;
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
  }
  if (flags & 1)
    gm_ShiftLoyalty();
  if (flags & 1) {
    b = gm_BuildQuery(1, 5, 7);
    n = 0;
    while (b != 0 && n < 8) {
      if (b->owner != 0xffff) {
        bt = &ai_BTypes[b->type];
        levels[n] = bt->level;
        /* @original the level is stored twice: VC6 drops the repeated store after allocation and
           leaves its address (a dead lea ecx,[ebx+ecx*4]) behind, as the original has it */
        levels[n] = bt->level;
        u.list[n] = b;
        n++;
      }
      b = gm_BuildNext();
    }
  }
  for (i = 0; i < 0x100; i++) {
    ai_Blds[i].roundSums[0] = 0;
    if (ai_Blds[i].type >= 11 && ai_Blds[i].type <= 13)
      ai_Blds[i].daySum = 0;
  }
}
/* 0x4fad60, finds the richest character (the highest gm_GetWorth of the used records of kind < 10 that are alive),
   searching again only when the cached one is gone or the game year has advanced; out: its id (-1 when none) and
   its worth (0xc80 when none). Returns 1 when one was found */

int gm_FindRichest(short *id, int *worth) {
  int best, bi, i, v, r;

  best = -100000;
  bi = 0xffff;
  if (gm_RichestChar == 0 || gm_RichestYear < ai_Time.year ||
      gm_RichestChar->id == 0xffff || gm_RichestChar->health == 0) {
    gm_RichestYear = ai_Time.year;
    for (i = 0; i < 0x300; i++) {
      if (ai_Chars[i].id != 0xffff && ai_Chars[i].kind < 10 &&
          ai_Chars[i].health > 0) {
        v = gm_GetWorth(i);
        if (v > best) {
          best = v;
          bi = i;
        }
      }
    }
    if (bi != 0xffff) {
      gm_RichestWorth = best;
      gm_RichestChar = &ai_Chars[bi];
    } else {
      gm_RichestChar = 0;
      gm_RichestWorth = 0xc80;
    }
  }
  if (gm_RichestChar != 0) {
    r = 1;
    *id = gm_RichestChar->id;
  } else {
    r = 0;
    *id = -1;
  }
  *worth = gm_RichestWorth;
  return r;
}
/* 0x4fae50, the owner of the building b hands out money to the other characters (in use, of kind < 10 but not 6 / 7 / 8,
   not the owner): each one with the chance b1b0 * 0.25 * (1 + 0.0125 * the building's skill 9), times 0.8 / 0.7 / 0.6
   when its b00c differs from the owner's (the decision 2's value 2 / equal to the owner's / else), gets
   (max(its worth / the richest worth * 160, 0) + 160) * that chance; its loyalty moves by +0.05 (same b00c) or -0.05
   while inside 0.05 .. 0.95, and with a partner in out->partner the relation is sent too. out->count = the number of
   characters paid, out->sum = the sum (the caller takes it from the owner). Returns 1, or 0 when b has no owner.
   out->partner: the tavern run handler he_RunTavern passes its hired helper there (0 for none). */

int gm_HandOutMoney(AIBLD *b, GMHANDOUT *out) {
  int n, sum, i, a, v, top;
  short id;
  AIDEC rec;
  AICHAR *c;
  AICHAR *u;
  float f, p, lo;

  sum = 0;
  n = 0;
  gm_FindRichest(&id, &top);
  if (b->owner == 0xffff)
    return 0;
  u = &ai_Chars[b->owner];
  gm_GetSkill(u, 4);
  gv_GetTableRecord(2, &rec);
  f = (float)gm_BuildingSkill(b, 9, 1) * 0.0125f + 1.0f;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && c->kind != 6 && c->kind != 7 && c->kind != 8 &&
        c->kind < 10 && c->netId != u->netId) {
      p = (float)c->b1b0 * 0.25f;
      if (c->faith == u->faith) {
        p *= f;
        lo = 0.05f;
      } else {
        if (rec.cur == 2)
          p = (float)((double)p * f * 0.8);
        else if (u->faith == rec.cur)
          p = (float)((double)p * f * 0.7);
        else
          p = (float)((double)p * f * 0.6);
        lo = -0.05f;
      }
      if (util_RandomF() * 2.0f <= p) {
        v = (int)((((float)gm_GetWorth(c->id) / (float)top * 160.0f > 0.0f
                        ? (float)gm_GetWorth(c->id) / (float)top * 160.0f
                        : 0.0f) +
                   160.0f) *
                  p);
        sum += v;
        cm_SendMoveGoodsUnchecked(-1, c->netId, ai_OwnPlayer, v);
        n++;
        if (c->loyalty < 0.95f && c->loyalty > 0.05f)
          cm_SendFloatDelta(c->netId, 0x1d0, lo);
        if (out->partner != 0) {
          a = (int)(gm_Mix(u, c, 4) * 10.0f + 1.0f);
          cm_SendRelations(out->partner->netId, c->netId, a, 1);
        }
      }
    }
  }
  out->count = n;
  out->sum = sum;
  return 1;
}
/* 0x4fb0e0, every fourth year (ai_Time.year % 4 == 0), over the characters in use of kind 1 .. 9 but not 6 / 7 / 8 and
   w00a >= 12: when the decision 2's value is 2, each whose loyalty is below a random 0 .. 0.2 flips its b00c and gets
   0.25 .. 0.75 added to the loyalty; else each whose b00c differs from (value != 0) is accused (gv_Accuse 2) and
   loses 0.1 loyalty while above 0.1. Pumps the net every 0x40 messages. */

void gm_ShiftLoyalty(void) {
  AIDEC rec;
  int t, m, i, faith, other;
  AICHAR *c;
  unsigned flip;

  if (ai_Time.year % 4 != 0)
    return;
  gv_GetTableRecord(2, &rec);
  if (rec.cur == 2) {
    gm_NetMsgCount = 0;
    for (i = 0; i < 0x300; i++) {
      c = &ai_Chars[i];
      if (c->id != 0xffff && c->kind < 10 && c->kind > 0 && c->kind != 6 &&
          c->kind != 7 && c->kind != 8 && c->age >= 12 &&
          util_RandomF() * 0.2f > c->loyalty) {
        flip = c->faith == 0;
        cm_SendFloatDelta(c->netId, 0x1d0, util_RandomF() * 0.5f + 0.25f);
        gm_NetMsgCount++;
        cm_BeginFieldBlock(c, c->netId);
        cm_AddFieldDelta(1, 1, 0xc, &flip);
        cm_SendFieldDeltas();
        gm_NetMsgCount++;
        if (gm_NetMsgCount > 0x40) {
          sv_PumpNet();
          gm_NetMsgCount = 0;
        }
      }
    }
    gm_NetMsgCount = 0;
    return;
  }
  if (rec.cur == 0) {
    faith = 0;
    other = 1;
  } else {
    faith = 1;
    other = 0;
  }
  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && c->kind < 10 && c->kind > 0 && c->kind != 6 &&
        c->kind != 7 && c->kind != 8 && c->age >= 12 && c->faith != faith) {
      t = -1;
      if (c->bld2 != 0)
        t = c->bld2->id;
      m = gv_Accuse(2, other, c->netId, -1, t);
      if (m != -1)
        gm_NetMsgCount++;
      if (c->loyalty > 0.1f)
        cm_SendFloatDelta(c->netId, 0x1d0, -0.1f);
      gm_NetMsgCount++;
      if (gm_NetMsgCount > 0x40) {
        sv_PumpNet();
        gm_NetMsgCount = 0;
      }
    }
  }
  gm_NetMsgCount = 0;
}

/* the head tables (records of 0x44 bytes: +0 the id, +4 the name, +0x34 four head numbers): 0x6118a8 / 0x6118f0 (the two default entries), 0x611938 (0x23 records, kind 0), 0x612288, 0x612bd8 (0x5f records, kind 0) / 0x614518 (0x5f, kind 1), 0x617398 (3 records), the history 0x91ac40 (8 records) */
extern GMHEAD gm_BoyHead[1], gm_GirlHead[1], gm_TitleHeadsMale[35],
    gm_TitleHeadsFemale[35], gm_JobHeadsMale[95], gm_JobHeadsFemale[95],
    gm_SpyHeads[3],
    gm_OwnNameHeads
        [8]; /* 0x6118a8, 0x6118f0, 0x611938, 0x612288, 0x612bd8, 0x614518, 0x617398, 0x91ac40 */
int gm_IconNameCount = 0; /* 0x6f1b90, the number of icon names */
char *gm_IconNames = 0;   /* 0x6f1b94, the icon names ( */
int gm_NetMsgCount = 0;   /* 0x6f1b98, the number of queued messages ( */
float ai_RatingBase =
    0; /* 0x6f1b9c, the running rating (it moves towards ai.h's ai_Rating) */
float ai_Rating =
    0; /* 0x6f1ba0, the smoothed game rating (statistics out[5]; the running rating ai_RatingBase follows it) */
int gm_UnreadBss[2] = {
    0}; /* 0x6f1ba4, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
AICHAR *gm_RichestChar =
    0; /* 0x6f1bac, the richest character of gm_FindRichest's last search, 0 = none */
int gm_OwnNameHeadLast = 0; /* 0x6f1bb0 */
void gm_ResolveHeadIcons(GMHEAD *rec);

/* 0x4fb330, the record of the table kind (0: 0x612bd8, 1: 0x614518) with the id: prepared by 0x4fb620 (the head numbers); the first free record when the id is not found (0x5f records of 0x44 bytes); 0 for another kind */
GMHEAD *gm_NameRecord(int kind, int id) {
  GMHEAD *t;
  int i;

  i = 0;
  if (kind == 0)
    t = gm_JobHeadsMale;
  else if (kind == 1)
    t = gm_JobHeadsFemale;
  else
    return 0;
  do {
    if (t[i].key == 0)
      break;
    if ((unsigned)t[i].key == (unsigned)id) {
      gm_ResolveHeadIcons(&t[i]);
      return &t[i];
    }
    i++;
  } while (i < 0x5f);
  return &t[i];
}
/* 0x4fb390, the head record of the character id: a child (jobId 0, w00a below f020) gets the boy / girl head; a
   character with its own name and a picture gets a copy in the next record of the ring gm_OwnNameHeads (the four
   head numbers = the picture - 0x639); a spy (kind 0x11) one of the three spy heads; else the record of its job,
   or of its title, in the table of its sex (resolving its head icons), the table's first record when the title is
   not listed.
   @deep match-deep s82 (tree 47 ins: no k local, the tests and loop compares on ai_Chars[id].jobId /
   .title, the own-name record through a block-local pointer h with v a block local). Original: no frame
   (the child test's int-to-float temporary in the dead parameter slot), the job / title value in bl (mov
   bl,[..]; test bl,bl; mov ecx,ebx; and ecx,0xff in the loops), p ebp from xor ebp,ebp (its child piece p
   = gm_BoyHead in eax, je straight to the final pops), i edx, v edi, in the own-name block the source
   pointer esi (lea esi,[ecx+ownName] at the test, mov ecx,esi for the copy loop), the ring index n*0x44
   kept in eax with the base folded into every store ([eax+0x91ac74]) and lea eax,[eax+0x91ac40] at the
   return, the copy's delta (n*0x44 - src) + base+4 (mov edx,eax; sub edx,esi; lea esi,[edx+0x91ac44]), add
   edi,-0x639. Ours (47): behind the own-name block all the original's but the child's p piece (ebp, not
   eax); the own-name block forms h (lea eax,[edx*4+base]; stores [eax+0x34]), v ebx, the source edi.
   Without h (the index form, 108) the addressing is the original's but the delta is (n*0x44 + base+4) -
   src (c2ids --line on the strcpy: the optimizer temp temp#197, key 165c0, sorts before the C1 temp
   temp#82, key 12080; a flip by id volume needs about 21 more C1 blocks, dead if (0) text adds none here),
   so the source pointer is the copy loop's pointer itself (prefs edx) and i takes esi (c2trace --raw: i's
   ASSIGN scores edx=1); every later register follows. flip.py on the 47 text (want the source in esi) hits
   only DUPLICATED tests (the spy test, a loop's key == 0 test, the child's sex test): 37, the own-name
   block then the original's but for the h addressing; the same duplications on the index form = 109.
   Tried: unsigned char / int / no k (no k best), v forms ((v = picture) != -1 at function or block scope
   brings the frame back: 92), v - 0x639 spellings and ring index spellings (one code), strcpy operand
   spellings, h for the stores only / the copy only (124..129), h at function scope (= control), the stores
   before the copy (46), the child arm as returns or with its own return p (52), dead if (0) blocks up to
   28 (no effect), climb 2 rounds (46). Open: the index form with the original's delta order
   (reassociation), or what else makes the source pointer prefer ecx. prior: match-deep s82 (tree: int k,
   76 ins, frame and block structure the original's). The original: no frame (the int-to-float temporary of
   the child test in the dead parameter slot [esp+0x14]); k an unsigned char in bl for its whole life (mov
bl,[jobId]; test bl,bl at both tests; mov ecx,ebx; and ecx,0xff in the loop compare; mov bl,[title] again), p ebp from xor ebp,ebp at the top, i edx (caller-saved: the found paths form lea esi,[ebp+i*0x44] before gm_ResolveHeadIcons and return esi), v edi, the walkers esi / edi. Mechanism (c2trace, unsigned char k): the tests are forwarded to the load's value web k#4 (ebx) but the loop compares are not (no forwarding into the loop), so k has one reference per loop (k#1 / k#2, prio -2) and lives in memory; with int k the copy is a zero extension, not forwarded, k is one web but the loads are xor / mov al / mov esi. Best layouts: (a) unsigned char k with v a block local of the own-name block (int v = picture;): 132, p ebp / v edi / tests ebx as the original, the loop k pieces edx / edi and i esi left; (b) no k at all, every test and loop compare on the field (ai_Chars[id].jobId / .title) with that block-local v: 108, no frame, the job value one web in ebx with mov edx,ebx; and edx,0xff in the loop (the original's form, other register), the title value in dl (the original bl), i esi instead of edx, the child's p = gm_BoyHead in ebp instead of eax; found paths as p += i / p = &p[i] and the p / i init order = the same code. Also tried (unsigned char k): test spellings, register, casts in k's definition, do-while loops, (unsigned) compares, fields in the loops only, p = 0 / i = 0 later in the paths: control or worse. flip.py (block-local v, want mov ecx,ebx; and ecx,255): only deleting the job loop's return &p[i] (145). Open: (b) with the title in bl and i in edx; or what makes the loop compares join the tests' web. c2ids --line --keys on the strcpy of the index form: the operand pair is the copy's source address (C1 temp #82, the ownName pointer) against the optimizer temp #197; their keys cannot cross without about 21 more C1 blocks, so the order is not an id-volume question; climb 3 rounds from the index form without the local operator: nothing. prior: deep s71: meaning re-read against the original block by block (child test jp = age >= f020 goes to the adult path, own-name ring copy, spy util_Random & 0xffff, job do-loop with &p[i] fallthrough, title loop with the i < 0x23 test, the title fallback keeping p when sex is neither 0 nor 1): equal; the 58-byte gap is the frame (sub esp 8 / add esp 8 at every exit), the spilled p / k and the merged found-path copies. What the original has: k ONE byte candidate in ebx (test bl,bl at both tests, mov ecx,ebx / and 0xff at each compare, the title key then in esi with the walker in edi), p split: the child piece in eax (p = gm_BoyHead scheduled as mov eax,X before the je into the final epilogue) and the main piece in ebp. Ours (uchar k): k's tests use a separate CSE web k#4 (ebx / eax), k itself only the two loop compares (k#1 / k#2, prio -2), p prio -7 loses to v and ends in memory. Rounds: int k = 76 ins / size -11 (p in ebp, structure right, but k via xor/mov al/mov esi and p = Boy in ebp, not split); char 98; unsigned int = control-like; no k local (field at each use) 92-99; k assigned in the condition, two locals for job / title k, (int) / (unsigned) / swapped compare, inverted child test (!k && ..), child arm as two returns / p = Girl / return p in the arm, title fallback returning Male directly, do-while loops (gm_NameRecord's form): = control or worse. climb 2 rounds (beam 3): 125 via an assignment-in-expression only. Next: what makes the uchar k one web (the tests not CSE'd apart from k): c2trace --raw on the k#4 temp's creation; then p's split (needs pressure: p must lose the first assignment). */

GMHEAD *gm_CharNameRecord(int id) {
  GMHEAD *p;
  int i;

  p = 0;
  i = 0;
  if (ai_Chars[id].jobId != 0 || !((float)ai_Chars[id].age < ai_Chars[id].f020)) {
    if (ai_Chars[id].ownName[0] != 0 && ai_Chars[id].picture != -1) {
      GMHEAD *h;
      int v = ai_Chars[id].picture;

      gm_OwnNameHeadLast = (gm_OwnNameHeadLast + 1) % 8;
      h = &gm_OwnNameHeads[gm_OwnNameHeadLast];
      strcpy(h->name, ai_Chars[id].ownName);
      v -= 0x639;
      h->heads[0] = v;
      h->heads[1] = v;
      h->heads[2] = v;
      h->heads[3] = v;
      return h;
    }
    if (ai_Chars[id].kind == 0x11)
      return gm_SpyHeads + util_Random(3);
    if (ai_Chars[id].jobId != 0) {
      if (ai_Chars[id].sex == 0)
        p = gm_JobHeadsMale;
      else if (ai_Chars[id].sex == 1)
        p = gm_JobHeadsFemale;
      for (; i < 0x5f; i++) {
        if (p[i].key == 0)
          break;
        if (p[i].key == ai_Chars[id].jobId) {
          gm_ResolveHeadIcons(&p[i]);
          return &p[i];
        }
      }
      return &p[i];
    }
    if (ai_Chars[id].title != 0) {
      if (ai_Chars[id].sex == 0)
        p = gm_TitleHeadsMale;
      else if (ai_Chars[id].sex == 1)
        p = gm_TitleHeadsFemale;
      for (; i < 0x23; i++) {
        if (p[i].key == 0)
          break;
        if (p[i].key == ai_Chars[id].title) {
          gm_ResolveHeadIcons(&p[i]);
          return &p[i];
        }
      }
      if (i < 0x23)
        return &p[i];
    }
    if (ai_Chars[id].sex == 0)
      p = gm_TitleHeadsMale;
    else if (ai_Chars[id].sex == 1)
      p = gm_TitleHeadsFemale;
  } else {
    p = gm_BoyHead;
    if (ai_Chars[id].sex != 0)
      return gm_GirlHead;
  }
  return p;
}
/* 0x4fb5a0, picks the texture set of the character o's model: its id modulo the set count of the body mesh (or
   id & 3 when there are 5 or more), unless the model is in the first scene (d3_Scenes[0]); when the model belongs to
   the current group (ch_CurrentGroup) the set is selected on the body at once. */

void gm_SelectModelVariant(AICHAR *o) {
  unsigned v;
  CHARACTER *m;
  D3SURF *surf;
  D3BGF *ops;

  v = 0;
  if (o != 0 && (m = o->scene) != 0) {
    surf = &m->obj->material->surf[0];
    ops = surf->mesh;
    if (m->scene != d3_Scenes) {
      if ((int)ops->nsets <= 4)
        v = o->netId % ops->nsets;
      else
        v = o->netId & 3;
      m->texSet = (unsigned char)v;
    }
    if (ch_CurrentGroup == m->group)
      d3if_SelectTextureSet(m->obj, surf, (unsigned char)v, 1);
  }
}
/* 0x4fb620, fills the four head numbers (+0x34 .. +0x40) of a head table record whose first is still 0xff: from the name (+4) split at the last '_' into name and suffix, the icon "%s_HEAD%i_%s_ICON.bmp" (or "%s_HEAD%i_ICON.bmp") is looked up in the icon names 0x6f1b94 (0x30 bytes each, 0x6f1b90 of them) for head 0 .. 3 */

void gm_ResolveHeadIcons(GMHEAD *rec) {
  char name[128], suffix[128], icon[128];
  char *u;
  int h, i;

  if (rec->heads[0] != 0xff)
    return;
  strcpy(name, rec->name);
  u = strrchr(name, '_');
  if (u != 0) {
    strcpy(suffix, u + 1);
    *u = 0;
  }
  for (h = 0; h < 4; h++) {
    sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", name, h, suffix);
    rec->heads[h] = 0xff;
    for (i = 0; i < gm_IconNameCount; i++) {
      if (gm_IconNames[i * 0x30] == 0)
        break;
      if (stricmp(icon, gm_IconNames + i * 0x30) == 0) {
        rec->heads[h] = i;
        goto next;
      }
    }
    sprintf(icon, "%s_HEAD%i_ICON.bmp", name, h);
    rec->heads[h] = 0xff;
    for (i = 0; i < gm_IconNameCount; i++) {
      if (gm_IconNames[i * 0x30] == 0)
        break;
      if (stricmp(icon, gm_IconNames + i * 0x30) == 0) {
        rec->heads[h] = i;
        break;
      }
    }
  next:;
  }
}
/* 0x4fb770, the number of the first head icon (of the heads 0 .. 3) that exists for the head name (split at its
   last '_' into name and suffix as in gm_ResolveHeadIcons; names with "zigeunermeister" use the form without the
   suffix), 0 when none. */

int gm_HeadIconNumber(char *name) {
  char buf[128], icon[128], suffix[128];
  char *u;
  int h, i, r;

  r = 0xff;
  strcpy(buf, name);
  u = strrchr(buf, '_');
  if (u != 0) {
    strcpy(suffix, u + 1);
    *u = 0;
  }
  for (h = 0; h < 4; h++) {
    if (r != 0xff)
      break;
    sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", buf, h, suffix);
    if (strstr(buf, "zigeunermeister") != 0)
      sprintf(icon, "%s_HEAD%i_ICON.bmp", buf, h);
    for (i = 0; i < gm_IconNameCount; i++) {
      if (gm_IconNames[i * 0x30] == 0)
        break;
      if (stricmp(icon, gm_IconNames + i * 0x30) == 0) {
        r = i;
        break;
      }
    }
  }
  if (r == 0xff)
    return 0;
  return r;
}

/* 0x4fb890, chooses the portrait of the character c (its picture = the icon index + 0x639). With a model outside the
   first scene and the icon names loaded: the first texture name of the body's current texture set containing
   "kopf" / "KOPF" / "HEAD" / "head" whose "%s_ICON.bmp" is an icon. Without them: one of the head icons of its head
   record (resolved as gm_ResolveHeadIcons does, "zigeunermeister" without the suffix), picked by its id modulo the
   number of resolved heads. Else the picture 0x639. */

void gm_ChooseHeadIcon(AICHAR *c) {
  char name[128], icon[128], suffix[128];
  char *u, *part;
  GMHEAD *rec;
  CHARACTER *m;
  D3SURF *surf;
  D3BGF *ops;
  int i, j, h, k, found, set;

  found = 0;
  i = 0;
  if (c == 0)
    return;
  m = c->scene;
  if (m != 0 && gm_IconNames != 0) {
    if (m->scene == d3_Scenes)
      return;
    surf = &m->obj->material->surf[0];
    ops = surf->mesh;
    set = surf->texSet;
    if (ops->ntex > 0) {
      do {
        if (found != 0)
          return;
        part = ops->texnames + (ops->ntex * set + i) * 0x40;
        if (*part != 0 &&
            (strstr(part, "kopf") != 0 || strstr(part, "KOPF") != 0 ||
             strstr(part, "HEAD") != 0 || strstr(part, "head") != 0)) {
          sprintf(icon, "%s_ICON.bmp", part);
          for (j = 0; j < gm_IconNameCount; j++) {
            if (gm_IconNames[j * 0x30] == 0)
              break;
            if (stricmp(icon, gm_IconNames + j * 0x30) == 0) {
              found = 1;
              c->picture = j + 0x639;
              break;
            }
          }
        }
        i++;
      } while (i < ops->ntex);
      if (found != 0)
        return;
    }
  } else {
    rec = gm_CharNameRecord(c->id);
    k = 0;
    if (rec->heads[0] == 0xff) {
      strcpy(name, rec->name);
      u = strrchr(name, '_');
      if (u != 0) {
        strcpy(suffix, u + 1);
        *u = 0;
      }
      rec->heads[0] = 0;
      for (h = 0; h < 4; h++) {
        sprintf(icon, "%s_HEAD%i_%s_ICON.bmp", name, h, suffix);
        if (strstr(name, "zigeunermeister") != 0)
          sprintf(icon, "%s_HEAD%i_ICON.bmp", name, h);
        rec->heads[h] = 0xff;
        for (j = 0; j < gm_IconNameCount; j++) {
          if (gm_IconNames[j * 0x30] == 0)
            break;
          if (stricmp(icon, gm_IconNames + j * 0x30) == 0) {
            rec->heads[h] = j;
            break;
          }
        }
      }
    }
    for (; k < 4; k++) {
      if (rec->heads[k] == 0xff)
        break;
    }
    if (k != 0) {
      c->picture = rec->heads[c->netId % k] + 0x639;
      return;
    }
  }
  c->picture = 0x639;
}
/* 0x4fbb80, creates the model of the character c (its model, ch_Create with the model name of its head record)
   in the scene scene: at the dummy named dummy of the object group obj when there is one (in world
   coordinates), else at p (the zero vector when p is 0; no model at all when p and ori are both 0), named
   "sp_<netId>", its body linked back to c (owner, pickId = id | 0x3000000) and turned to ori when given; copies
   the model name to c's own head name and chooses the variant and the head icon. The current scene is selected
   again at the end. Returns the model (0 when scene is negative). */

CHARACTER *gm_CreateCharModel(AICHAR *c, int scene, D3VECTOR *p, D3VECTOR *ori,
                              D3OBJECT *obj, char *dummy) {
  int saved;
  D3VECTOR4 zero;
  D3VECTOR4 pos;
  D3VECTOR *o, *src;
  D3OBJECT *it;
  GMHEAD *rec;
  char *name, *s, *d;
  CHARACTER *m;

  saved = d3_CurrentScene;
  zero.x = 0.0f;
  zero.y = 0.0f;
  zero.z = 0.0f;
  zero.w = 0.0f;
  src = p != 0 ? p : &zero.v;
  o = ori != 0 ? ori : &zero.v;
  if (scene < 0)
    return 0;
  d3if_SelectScene(scene, 1);
  it = 0;
  if (dummy != 0)
    it = d3_FindObject(obj, 0x100, 0, dummy);
  if (it == 0 && src == 0 && o == 0)
    goto done;
  if (it != 0)
    d3_PointToWorld(it, &it->pos, &pos.v);
  else {
    pos.x = src->x;
    pos.y = src->y;
    pos.z = src->z;
  }
  rec = gm_CharNameRecord(c->id);
  if (rec != 0) {
    name = rec->name;
    m = ch_Create(name, &pos.v);
    c->scene = m;
    if (m != 0) {
      sprintf(m->obj->name, "sp_%i", c->netId);
      c->scene->obj->owner = c;
      c->scene->obj->pickId = c->id | 0x3000000;
      if (ori != 0)
        d3_SetObjectRot(c->scene->obj, ori);
      s = name;
      d = c->ownName;
      while ((*d++ = *s++) != 0)
        ;
      gm_SelectModelVariant(c);
      gm_ChooseHeadIcon(c);
    }
  }
done:
  d3if_SelectScene(saved, 1);
  return c->scene;
}
/* 0x4fbd10, puts the character id (it must have no model yet) on the stage of its building, the building of
   the query (1, 1, a): with b != -1 at the object of the query (1, 1, b) over the building's object list,
   in the building's scene (a home type) or the object's (else the scene 0). The model (gm_CreateCharModel)
   stands at the dummy "dummy_TUER" of the building's object, or at the object's own dummy (ch_FindDummy,
   else "dummy_EINGANG") at p turned to ori; it preloads "bewegung/gehen", gets a and b as its group and
   script group, and is hidden when the shown building (ai_PlayerBuilding / ai_FallbackBuilding) is another.
   Returns the model or 0. */

CHARACTER *gm_PlaceOnStage(int id, int a, int b, D3VECTOR *p, D3VECTOR *ori) {
  int saved;
  AICHAR *c;
  AIBLD *o;
  struct AIOBJ *o2;
  int sc;
  D3OBJECT *d;

  o2 = 0;
  saved = d3_CurrentScene;
  c = gm_FindChar(id);
  if (c != 0 && c->scene == 0) {
    o = gm_BuildQuery(1, 1, a);
    if (o != 0) {
      if (b != -1) {
        o2 = gm_Query(o->objList, 1, 1, b);
        if (o2 == 0)
          return 0;
      }
      if (gm_IsHomeType(o))
        sc = init_BuildingSceneUniverse(o);
      else if (o2 != 0)
        sc = init_ObjectSceneUniverse(o2);
      else
        sc = 0;
      if (sc >= 0) {
        d3if_SelectScene(sc, 1);
        if (o2 != 0) {
          if ((d = ch_FindDummy()) != 0)
            gm_CreateCharModel(c, sc, p, ori, 0, d->name);
          else
            gm_CreateCharModel(c, sc, p, ori, 0, "dummy_EINGANG");
        } else
          gm_CreateCharModel(c, sc, 0, 0, o->object, "dummy_TUER");
        if (c->scene != 0)
          ch_PreloadAnims(c->scene, 1, "bewegung/gehen");
        d3if_SelectScene(saved, 1);
        if (c->scene != 0) {
          c->scene->group = a;
          c->scene->scriptGroup = b;
          if ((ai_PlayerBuilding != 0 && ai_PlayerBuilding != o) ||
              (ai_FallbackBuilding != 0 && ai_FallbackBuilding != o))
            ch_SetVisible(c->scene, 0);
          return c->scene;
        }
      }
    }
  }
  return 0;
}

void cm_SendKillCharacter(int a, int b); /* 0x4c4e00 */
int cm_AddFieldValue(unsigned char size, unsigned char n, unsigned short field,
                     void *v);                 /* 0x4c3d90 */
int cm_SendFieldValues(void);                  /* 0x4c49e0 */
void gm_PartnerStep(AICHAR *c);                         /* 0x4fccc0 */

/* sends the message 0x72 (the character c died) in the AIMSG m */
#define GM_SENDDEATH(m, c)                                                     \
  memset(&(m), 0, sizeof(m));                                                  \
  (m).type = 0x72;                                                             \
  (m).to = (c)->netId;                                                         \
  (m).fromId = -1;                                                             \
  (m).flags = 2;                                                               \
  (m).time = ai_Time;                                                          \
  (m).arg[0] = (m).to;                                                         \
  cm_SendLongMessage(&(m))

/* 0x4fbe90, the daily step of the character c; returns its new life value (-1 for no step). A free slot and a
   character of kind 0xf take no step (the latter is killed when gm_MayRemoveChar lets it go); a raised dead
   person (kind 0x14) decays (gv_DecayRaisedDead) and, used up, dies: the message 0x72, and the news 0x414a to
   the master of its building when that is a player (kind 6 / 7). Every other character halves the counters of
   v02c, then: one marked to die (flags1cc bit 2) loses 0x11 + random 0x10 of its life f01c and dies below 0
   (news 0x1c51); else its life moves toward f010 while it is younger (w00a) than f020, beyond that it loses f014
   less 3.75 % per point of the building skill 8 of its home, and when f01c + v024 is used up it dies (news
   0x1c51, or 0x4080 with its name and age for a flags1cc bit 4 one) - unless flags1cc bit 1 saves it (not a
   player): life 100, v024 0, flags1cc 2. A survivor runs gm_PartnerStep and ages by one. */

float gm_DailyCharacterStep(AICHAR *id) {
  AIMSG m;
  char buf[512];
  unsigned f, g;
  char b;
  float h, lo, t, fl;
  double d;
  short age;
  AICHAR *c = id;
  AIBLD *mst;

  age = 0;
  if (c->id == 0xffff)
    return -1.0f;
  if (c->kind == 0x0f) {
    if (gm_MayRemoveChar(c) != 0) {
      cm_SendKillCharacter(c->netId, 1);
      gm_NetMsgCount++;
    }
    return -1.0f;
  }
  if (c->kind == 0x14) {
    if (gv_DecayRaisedDead(c) == 1) {
      b = 0;
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValue(1, 1, (char *)&c->health - cm_FieldObject, &b);
      cm_SendFieldValues();
      GM_SENDDEATH(m, c);
      mst = c->bld;
      if (mst != 0 && mst->owner != 0xffff &&
          (ai_Chars[mst->owner].kind == 6 || ai_Chars[mst->owner].kind == 7)) {
        txt_Format(buf, 0x414a, c->id, mst);
        he_ShowNews(ai_Chars[c->bld->owner].netId, -1, buf, 0, 0x60a,
                    ch_EmptyName);
      }
    }
    return 0.0f;
  }
  f = c->ailments;
  if (f != 0) {
    if ((f & 0xf) != 0) {
      if ((f & 0xf) == 1)
        f &= 0xfffffff0;
      else
        f = (f & 0xfffffff0) | ((f >> 1) & 7);
    }
    g = (f >> 4) & 0xf;
    if (g != 0) {
      if (g == 1)
        f &= 0xffffff0f;
      else
        f = (f & 0xffffff0f) | ((f >> 1) & 0x70);
    }
    g = (f >> 8) & 0xf;
    if (g != 0) {
      if (g == 1)
        f &= 0xfffff0ff;
      else
        f = (f & 0xfffff0ff) | ((f >> 1) & 0x700);
    }
    g = (f >> 0xc) & 3;
    if (g != 0) {
      if (g == 1)
        f &= 0xffffcfff;
      else
        f = (f & 0xffffcfff) | ((f >> 1) & 0x1000);
    }
    g = (f >> 0xe) & 7;
    if (g != 0) {
      if (g == 1)
        f &= 0xfffe3fff;
      else
        f = (f & 0xfffe3fff) | ((f >> 1) & 0xc000);
    }
    g = (f >> 0x11) & 7;
    if (g != 0) {
      if (g == 1)
        f &= 0xfff1ffff;
      else
        f = (f & 0xfff1ffff) | ((f >> 1) & 0x60000);
    }
    g = (f >> 0x14) & 7;
    if (g != 0) {
      if (g == 1)
        f &= 0xff8fffff;
      else
        f = (f & 0xff8fffff) | ((f >> 1) & 0x300000);
    }
    g = (f >> 0x17) & 3;
    if (g != 0) {
      if (g == 1)
        f &= 0xfe7fffff;
      else
        f = (f & 0xfe7fffff) | ((f >> 1) & (1 << 23));
    }
    g = (f >> 0x19) & 0xf;
    if (g != 0) {
      if (g == 1)
        f &= 0xe1ffffff;
      else
        f = (f & 0xe1ffffff) | ((f >> 1) & 0xe000000);
    }
    cm_SendSetField(c->netId, 0x2c, 4, f, -1);
    gm_NetMsgCount++;
  }
  if (c->flags1cc & 2) {
    t = c->f01c - (util_Random(0x10) + 0x11);
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldDelta(4, 1, 0x1c, &t);
    cm_SendFieldDeltas();
    gm_NetMsgCount++;
    if (t <= 0.0f) {
      b = 0;
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValue(1, 1, (char *)&c->health - cm_FieldObject, &b);
      cm_SendFieldValues();
      gm_NetMsgCount++;
      GM_SENDDEATH(m, c);
      gm_NetMsgCount++;
      mst = c->bld;
      if (mst != 0 && mst->owner != 0xffff &&
          (ai_Chars[mst->owner].kind == 6 || ai_Chars[mst->owner].kind == 7)) {
        txt_Format(buf, 0x1c51, mst, c->id);
        he_ShowNews(ai_Chars[c->bld->owner].netId, -1, buf, 0, 0x60a,
                    ch_EmptyName);
        gm_NetMsgCount++;
      }
    }
    return t;
  }
  fl = (float)c->age;
  h = fl;
  if (h <= c->f020) {
    t = ((c->f01c - c->f010) / c->f020) * h + c->f010;
  } else {
    lo = c->f014;
    if (c->bld2 != 0) {
      float p; /* 3.75 % less per skill point */

      p = gm_BuildingSkill(c->bld2, 8, 1) * 0.0125f;
      p = p * -3.0f;
      lo += p;
    }
    t = lo / c->f01c;
    t += c->f01c - lo;
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldDelta(4, 1, 0x1c, &t);
    cm_SendFieldDeltas();
    gm_NetMsgCount++;
  }
  fl = (float)c->v024 + t;
  if (fl <= 0.0) {
    b = 0;
    if ((c->flags1cc & 1) != 0 && c->kind != 6 && c->kind != 7) {
      int zero = 0;

      t = 100.0f;
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldDelta(4, 1, 0x1c, &t);
      cm_AddFieldDelta(4, 1, 0x24, &zero);
      cm_SendFieldDeltas();
      gm_NetMsgCount++;
      cm_SendSetField(c->netId, 0x1cc, 4, 2, 0);
      gm_NetMsgCount++;
      return t;
    }
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldValue(1, 1, (char *)&c->health - cm_FieldObject, &b);
    cm_SendFieldValues();
    gm_NetMsgCount++;
    GM_SENDDEATH(m, c);
    gm_NetMsgCount++;
    mst = c->bld;
    if (mst != 0 && mst->owner != 0xffff &&
        (ai_Chars[mst->owner].kind == 6 || ai_Chars[mst->owner].kind == 7)) {
      if (c->flags1cc & 4) {
        txt_Format(buf, 0x4080, c->first, c->family, c->age);
        he_ShowNews(ai_Chars[c->bld->owner].netId, -1, buf, 0, 0x60a,
                    "_NACHRICHTEN_DOMIZIL_05");
      } else {
        txt_Format(buf, 0x1c51, mst, c->id);
        he_ShowNews(ai_Chars[c->bld->owner].netId, -1, buf, 0, 0x60a,
                    ch_EmptyName);
      }
      gm_NetMsgCount++;
    }
    return 0.0f;
  }
  gm_PartnerStep(c);
  if (fl > 0.0)
    d = (double)fl;
  else
    d = 0.0;
  age = c->age + 1;
  cm_BeginFieldBlock(c, c->netId);
  cm_AddFieldDelta(2, 1, 10, &age);
  cm_SendFieldDeltas();
  gm_NetMsgCount++;
  return (float)d;
}

void cm_SendCharModel(int a, const char *s); /* 0x4c5690 */
void gm_PopulationStep(void);

/* 0x4fc6f0, ages the character c to the age: its life f01c becomes f018 when the age is not above its f020,
   else f018 run through v = f014 / v + (v - f014) once per year above f020; the change goes out as a float
   delta of the field 0x1c, the age as the delta of w00a (0xa). */
void gm_AgeCharacter(AICHAR *c, unsigned short age) {
  AICHAR *ch;
  float a, k, v;
  int n;

  ch = c;
  if (ch != 0) {
    a = (float)age;
    if (a <= ch->f020) {
      v = ch->f018;
      cm_SendFloatDelta(ch->netId, 0x1c, v - ch->f01c);
    } else {
      v = ch->f018;
      k = ch->f014;
      n = (int)(a - ch->f020);
      if (n > 0) {
        do {
          n--;
          v = v - k + (k / v);
        } while (n != 0);
      }
      cm_SendFloatDelta(ch->netId, 0x1c, v - ch->f01c);
    }
    cm_BeginFieldBlock(c, ch->netId);
    cm_AddFieldDelta(2, 1, 10, &age);
    cm_SendFieldDeltas();
    gm_NetMsgCount++;
  }
}
/* 0x4fc7a0, the age the character c dies at: its age w00a plus the number of aging steps
   (v = f014 / v + (v - f014), as gm_AgeCharacter) its life f01c takes to fall to 1.0, plus the years it still
   has below f020 (none when it is older). */

int gm_ExpectedDeathAge(AICHAR *c) {
  AICHAR *ch = c;
  float k, v, r, t;
  int n;

  n = 0;
  v = ch->f01c;
  k = ch->f014;
  while (v > 1.0f) {
    t = k / v;
    v = v - k + t;
    n++;
  }
  r = ch->f020 - (float)ch->age;
  if (!(r > 0.0f))
    r = 0.0f;
  return (int)((float)(ch->age + n) + r);
}
/* 0x4fc820, the life of the character c now (-1 for a free slot or a dead one): f01c once its age w00a is
   above f020, before that the line from f010 to f01c over the years up to f020; plus v024, not below 0 */

float gm_CharacterHealth(AICHAR *c) {
  AICHAR *ch = c;
  float a, f;

  if (ch->id == 0xffff)
    return -1.0f;
  if (ch->health == 0)
    return -1.0f;
  a = (float)ch->age;
  if (a <= ch->f020)
    f = ((ch->f01c - ch->f010) / ch->f020) * a + ch->f010;
  else
    f = ch->f01c;
  f = f + ch->v024;
  return f > 0.0 ? f : 0.0;
}
/* 0x4fc890, the life of the character c by its age alone: gm_CharacterHealth without v024 and the floor (-1 for
   a free slot or a dead one) */

float gm_CharacterBaseHealth(AICHAR *c) {
  AICHAR *ch = c;
  float a;

  if (ch->id == 0xffff)
    return -1.0f;
  if (ch->health == 0)
    return -1.0f;
  a = (float)ch->age;
  if (a <= ch->f020)
    return ((ch->f01c - ch->f010) / ch->f020) * a + ch->f010;
  return ch->f01c;
}
/* 0x4fc8e0, the share of its life the character c has now: gm_CharacterHealth / gm_CharacterBaseHealth (0 for a
   free slot or a dead one) */

float gm_HealthRatio(AICHAR *c) {
  AICHAR *ch = c;

  if (ch->id == 0xffff)
    return 0.0f;
  if (ch->health == 0)
    return 0.0f;
  return gm_CharacterHealth(c) / gm_CharacterBaseHealth(c);
}
/* 0x4fc920, the daily step of all characters: every kind 0x12 character gets the kind byte 8 (a field delta of
   +2); then every active character of a kind below 10 or 0x14 runs gm_DailyCharacterStep, and one whose age
   w00a has reached f020 - 1 and that has a model gets the model "stallbursche_MANN" / "magd_FRAU" by its sex;
   then the population step */

void gm_DailyCharacters(void) {
  AICHAR *c;
  int i, v;

  gm_NetMsgCount = 0;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
    if (ai_Chars[i].kind == 0x12) { /* c->kind, read through the record */
      v = 8;
      cm_BeginFieldBlock(&ai_Chars[i], c->netId);
      cm_AddFieldDelta(1, 1, 2, &v);
      cm_SendFieldDeltas();
      gm_NetMsgCount++;
    }
  }
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (gm_NetMsgCount > 0x40) {
      sv_PumpNet();
      gm_NetMsgCount = 0;
    }
    if ((c->kind < 10 || c->kind == 0x14) && c->health != 0) {
      gm_DailyCharacterStep(c);
      v = c->age;
      if ((float)v == c->f020 - 1.0f && c->scene != 0) {
        if (c->sex == 0)
          cm_SendCharModel(c->netId, "stallbursche_MANN");
        else
          cm_SendCharModel(c->netId, "magd_FRAU");
        gm_NetMsgCount++;
      }
    }
  }
  gm_PopulationStep();
  gm_NetMsgCount = 0;
}
/* 0x4fca40, changes the life of the character id by d and returns the new life value (-1 for a free slot, a
   kind 10 character or a dead one; 0 when the change kills it: health 0 and the death message 0x72). A raised
   dead person (kind 0x14) has its life f01c moved by d; every other character has v024 moved by d, its life
   being f01c (or the line from f010 over the years up to f020) plus v024, not below 0 */

float gm_AddHealth(unsigned short id, int d) {
  AIMSG m;
  unsigned char b;
  AICHAR *c;
  float a, f;

  c = &ai_Chars[id];
  if (c->id == 0xffff || c->kind == 10 || c->health == 0)
    return -1.0f;
  if (c->kind != 0x14) {
    a = (float)c->age;
    if (a <= c->f020)
      f = ((c->f01c - c->f010) / c->f020) * a + c->f010;
    else
      f = c->f01c;
    f = (float)c->v024 + d + f;
    f = f > 0.0 ? f : 0.0;
    if (f <= 0.0) {
      b = 0;
      cm_BeginFieldBlock(c, c->netId);
      cm_AddFieldValue(1, 1, (char *)&c->health - cm_FieldObject, &b);
      cm_SendFieldValues();
      GM_SENDDEATH(m, c);
      return 0.0f;
    }
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldValues(4, 1, 0x24, &d);
    cm_SendFieldDeltas();
    return f;
  }
  a = (float)d;
  f = c->f01c;
  f += a;
  if (f <= 0.0) {
    b = 0;
    cm_BeginFieldBlock(c, c->netId);
    cm_AddFieldValue(1, 1, (char *)&c->health - cm_FieldObject, &b);
    cm_SendFieldValues();
    GM_SENDDEATH(m, c);
    return 0.0f;
  }
  cm_SendFloatDelta(c->netId, 0x1c, a);
  return f;
}

extern float gm_BirthChance[6];
int cm_SendCreateCharacter(unsigned char a, int b, int c, unsigned short d,
                           int e, unsigned char f, unsigned char g,
                           unsigned char h); /* 0x4c4650 */
void *cm_GetSlotValue(int h);                /* 0x4c3b10 */
int cm_SendNewParty(void *p);                /* 0x4c4fa0 */

/* 0x4fccc0, the birth step of the character c, a woman (sex 1, kind below 10, alive, b1b1 0, no flag 0x40000)
   with the partner o: a pregnancy above 1.0 is reset below 0 and, with the partner there, a child (kind 8) of
   the two is created at the house of the father or the mother; when one of the parents is a player (kind 6 / 7)
   the child is made kind 0x12 and gets a baptism party (kind 7, at 8 .. 11 o'clock the next 8 hours on) held
   by that parent. Otherwise, the partner alive and c at most 38 years old, a new pregnancy value is drawn from
   gm_BirthChance by the number of c's children, unless a child is a player or a kind 5 character, c has 4
   children or the player partner has 5 */
void gm_PartnerStep(AICHAR *c) {
  AICHAR *o, *mate, *child;
  int t, kids, n, m, k, h;
  float fv;
  char kind;

  if (c->kind >= 10 || c->health == 0 || c->sex != 1 || c->heldRounds > 0 ||
      (c->flags1c8 & 0x40000) != 0)
    return;
  o = gm_FindChar(c->relatives[0]);
  if (c->pregnancy > 1.0f) {
    AITIME clk;
    int arg;

    cm_SendFloatDelta(c->netId, 0x7c, util_RandomF() * -0.5f - c->pregnancy);
    gm_NetMsgCount++;
    mate = 0;
    if (o == 0)
      return;
    clk = ai_Time;
    arg = 2;
    gm_AddTime(&clk, 8, 0, 0);
    clk.hour = util_Random(4) + 8;
    clk.min = 0;
    t = c->bld2 != 0 ? c->bld2->id : -1;
    if (o->kind == 6 || o->kind == 7) {
      kids = 0;
      for (k = 3; k < 7; k++)
        if (o->relatives[k] != -1)
          kids++;
      if (kids == 0)
        arg = o->sex;
      /* @original mate = o is written in both arms: VC6 merges the two copies
         after allocation, but the doubled reference of o ranks o (ebp) above
         c; written once after the if / else, o and mate swap ebx / ebp */
      if (o->bld2 != 0) {
        t = o->bld2->id;
        mate = o;
      } else {
        t = c->bld2 != 0 ? c->bld2->id : -1;
        mate = o;
      }
    } else if (c->kind == 6 || c->kind == 7) {
      kids = 0;
      for (k = 3; k < 7; k++)
        if (c->relatives[k] != -1)
          kids++;
      if (kids == 0)
        arg = c->sex;
      if (c->bld2 != 0)
        t = c->bld2->id;
      else
        t = o->bld2 != 0 ? o->bld2->id : -1;
      mate = c;
    }
    h = cm_SendCreateCharacter(8, o->netId, c->netId, 0, t, 0, 0, arg);
    while (cm_GetSlotState(h) == 0)
      sv_PumpNet();
    if (cm_GetSlotState(h) == 2)
      return;
    child = (AICHAR *)(cm_GetSlotValue(h));
    if (mate != 0) {
      G28REC party;
      int newKind;

      memset(&party, 0, sizeof(party));
      newKind = 0x12;
      party.host = mate->netId;
      party.members[0] = party.host;
      party.kind = 7;
      party.flags = 0xa0;
      party.thing = -1;
      party.used = 2;
      party.members[1] = child->netId;
      party.time = clk;
      cm_BeginFieldBlock(child, party.members[1]);
      cm_AddFieldDelta(1, 1, 2, &newKind);
      cm_SendFieldDeltas();
      cm_SendNewParty(&party);
      gm_NetMsgCount++;
      return;
    }
  }
  if (o == 0 || o->health == 0 || c->age > 0x26)
    return;
  n = 0;
  for (k = 3; k < 8; k++) {
    if (c->relatives[k] != -1) {
      kind = gm_FindChar(c->relatives[k])->kind;
      if (kind == 6 || kind == 7 || kind == 5)
        return;
      if (kind != 0xf)
        n++;
    }
  }
  if (n == 4)
    return;
  if (o->kind == 6 || o->kind == 7) {
    m = 0;
    for (k = 3; k < 8; k++) {
      if (o->relatives[k] != -1) {
        kind = gm_FindChar(o->relatives[k])->kind;
        if (kind == 6 || kind == 7 || kind == 5)
          return;
        if (kind != 0xf)
          m++;
      }
    }
    if (m == 5)
      return;
  }
  fv = (util_RandomF() + 1.0f) * gm_BirthChance[n];
  cm_SendFloatDelta(c->netId, 0x7c, fv);
  gm_NetMsgCount++;
}
/* 0x4fd090, 1 when the character c may be removed: it is no player (kind 6 / 7), no other player has it as one
   of the relatives[0..2] (the partner and the parents), and no other player with fewer than
   5 children has it among the children (relatives[3..7]) */

int gm_IsNoPlayerKin(AICHAR *c) {
  AICHAR *p;
  int id, i, k, n, found;

  if (c->kind == 6 || c->kind == 7)
    return 0;
  id = c->netId;
  for (i = 0; i < 0x300; i++) {
    p = &ai_Chars[i];
    found = 0;
    n = 0;
    if (p->netId != id && (p->kind == 6 || p->kind == 7)) {
      if (p->relatives[0] == id || p->relatives[1] == id ||
          p->relatives[2] == id)
        return 0;
      for (k = 3; k < 8; k++) {
        if (p->relatives[k] == id) {
          found |= 1;
          n++;
        } else if (p->relatives[k] != -1)
          n++;
      }
      if (found && n < 5)
        return 0;
    }
  }
  return 1;
}
/* 0x4fd120, the yearly population step. n counts the characters in use. A child (kind 3) without a profession or an
   office applied for that gm_IsNoPlayerKin lets go is removed (its whole life taken) when it is old enough (44 + random 4
   years) or when n has reached 652.8. Then, for every character with health above 1: over 652.8 characters a
   kind 8 one whose parents (relatives[1], [2]) are gone (none or kind 0xf) is removed the same way; else a
   grown-up (gm_IsUnderAge 0) kind 8 one with both parents gone becomes kind 3 with level 2 (if lower) and gets
   (random 0x800 + 0x800) * 2 * 32; every other one that works for a master counts as settled (and in kids when
   its v1f0 is set). Fewer than 6 of those: one time in 4 a newcomer of kind 0x10 arrives with
   (random 0x2000 + 10000) * 64. Up to 652.8 characters, (40 - settled) / 2 (below 30 settled; below 40: 1 .. 2)
   adults of kind 3 arrive with a random title, (random 0x400 + 0x400) * 64 and prevOffice 10 .. 21. */

void gm_PopulationStep(void) {
  AICHAR *c, *a, *b, *nc;
  int settled, n, kids, i, t, h;

  settled = 0;
  kids = 0;
  n = 0;
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && c->health != 0)
      n++;
  }
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && c->health != 0 && c->kind == 3 &&
        (c->age >= util_Random(4) + 0x2c || !((float)n < 652.80005f)) &&
        c->officeKind == 0 && c->appliedOffice == 0 && c->secondOffice == 0 &&
        gm_IsNoPlayerKin(c) != 0) {
      gm_AddHealth(c->id, (int)-(c->f01c + 1.0f));
      n--;
    }
  }
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id == 0xffff || c->health <= 1)
      continue;
    if ((float)n > 652.80005f && c->kind == 8) {
      a = gm_FindChar(c->relatives[1]);
      b = gm_FindChar(c->relatives[2]);
      if ((a == 0 || a->kind == 0xf) && (b == 0 || b->kind == 0xf)) {
        if (gm_IsNoPlayerKin(c) != 0) {
          gm_AddHealth(c->id, (int)-(c->f01c + 1.0f));
          n--;
        }
        continue;
      }
    }
    if (c->kind == 8 && gm_IsUnderAge(c->id) == 0) {
      a = gm_FindChar(c->relatives[1]);
      b = gm_FindChar(c->relatives[2]);
      if ((a == 0 || a->kind == 0xf) && (b == 0 || b->kind == 0xf)) {
        int kind = 3, level = 2;
        cm_BeginFieldBlock(c, c->netId);
        cm_AddFieldValue(1, 1, (char *)&c->kind - cm_FieldObject, &kind);
        if (c->level < 2)
          cm_AddFieldValue(1, 1, (char *)&c->level - cm_FieldObject, &level);
        cm_SendFieldValues();
        cm_SendMoveGoodsUnchecked(c->netId, -1, ai_OwnPlayer,
                                  (util_Random(0x800) + 0x800) * level * 0x20);
        settled++;
      }
      continue;
    }
    if (ai_WorksForMaster(c) != 0) {
      settled++;
      if (c->v1f0 != 0)
        kids++;
    }
  }
  if (kids < 6 && util_Random(4) == 0) {
    h = cm_SendCreateCharacter(0x10, -1, -1, util_Random(4) + 0x10, -1, 0, 0,
                               0);
    while (h != -1 && cm_GetSlotState(h) == 0)
      sv_PumpNet();
    if (cm_GetSlotState(h) == 1) {
      settled++;
      nc = (AICHAR *)(cm_GetSlotValue(h));
      cm_SendMoveGoodsUnchecked(nc->netId, -1, ai_OwnPlayer,
                                (util_Random(0x2000) + 10000) * 0x40);
    }
  }
  if (!((float)n > 652.80005f)) {
    t = settled < 0x1e   ? (0x28 - settled) / 2
        : settled < 0x28 ? util_Random(2) + 1
                         : 0;
    for (i = 0; i < t; i++) {
      h = cm_SendCreateCharacter(
          3, -1, -1, 0x14, -1,
          gm_TitleNumber(util_Random(0xc) + 1, util_Random(2) + 1), 0, 2);
      while (h != -1 && cm_GetSlotState(h) == 0)
        sv_PumpNet();
      if (cm_GetSlotState(h) == 1) {
        int office = util_Random(0xc) + 10;
        nc = (AICHAR *)(cm_GetSlotValue(h));
        cm_SendMoveGoodsUnchecked(nc->netId, -1, ai_OwnPlayer,
                                  (util_Random(0x400) + 0x400) * 0x40);
        cm_BeginFieldBlock(nc, nc->netId);
        cm_AddFieldValue(1, 1, (char *)&nc->prevOffice - cm_FieldObject,
                         &office);
        cm_SendFieldValues();
      }
    }
  }
}

extern char d2_GfxDir[256];
int gm_HomeSearchStart = 0; /* 0x6f1bb4 */
int gm_SexForTitle(int x);                 /* 0x503f50 */

/* 0x4fd5c0, creates the child (aged age) of two random parents and returns its id (0 when no parents are
   found). A parent is a character of a kind below 6, alive and grown up (w00a not below f020), taken with the
   chance chance[its number of children] in 256; each parent gets 16 draws, the range of the draw shrinking by
   a quarter on every free slot hit */
unsigned short gm_CreateRandomChild(int age) {
  int chance[6] = {0x60, 0x4b, 0x28, 0x17, 9, 0};
  int tries, n, k, range;
  unsigned short a, b;

  range = 0x300;
  for (tries = 0; tries < 0x10; tries++) {
    a = util_Random(range);
    if (ai_Chars[a].id == 0xffff)
      range = range * 3 / 4;
    else if (ai_Chars[a].kind < 6 &&
             !((float)ai_Chars[a].age < ai_Chars[a].f020) &&
             ai_Chars[a].health != 0) {
      n = 0;
      for (k = 3; k < 8; k++)
        if (ai_Chars[a].relatives[k] != -1)
          n++;
      if (util_Random(0x100) + 1 < chance[n])
        break;
    } else
      a = 0xffff;
  }
  if (a == 0xffff)
    return 0;
  for (tries = 0; tries < 0x10; tries++) {
    b = util_Random(range);
    if (ai_Chars[b].id == 0xffff)
      range = range * 3 / 4;
    else if (ai_Chars[b].kind < 6 &&
             !((float)ai_Chars[b].age < ai_Chars[b].f020) &&
             ai_Chars[b].health != 0) {
      n = 0;
      for (k = 3; k < 8; k++)
        if (ai_Chars[b].relatives[k] != -1)
          n++;
      if (util_Random(0x100) + 1 < chance[n])
        break;
    } else
      b = 0xffff;
  }
  if (b == 0xffff)
    return 0;
  return gm_CreateCharacter(0, ai_Chars[a].netId, ai_Chars[b].netId, age, 0, 0,
                            0, 2);
}
/* 0x4fd7e0, 1 when the character id is younger than its lifetime float (+0x20): age (+10) below it */

int gm_IsUnderAge(unsigned short id) {
  if ((float)ai_Chars[id].age < ai_Chars[id].f020)
    return 1;
  return 0;
}
/* 0x4fd820, finds a home with room for the building o's people: among the buildings of the query (1, 5, 1) with
   fewer people (+0x65) than their kind's capacity (ord_GetKindRecord [0]) and the flag 0x5a bit 0 clear, the
   nearest to o when o and the building both have a scene object, else the least full one (people / capacity);
   none: a random one of the first 16 of the query (1, 5, 0x16) with the flag clear. The first parameter is
   not read










   */

AIBLD *gm_FindHome(int unused, AIBLD *o) {
  float best, d;
  AIBLD *b, *pick;
  ORDKIND pickKind, kind;
  D3VECTOR4 v1, v2; /* the engine's 16-byte vectors */
  AIBLD *list[16];
  int n;

  pick = 0;
  best = 1e+08f;
  ord_GetKindRecord(1, &pickKind);
  b = gm_BuildQuery(1, 5, 1);
  if (b != 0) {
    do {
      ord_GetKindRecord(b->type, &kind);
      if ((unsigned short)b->residents < (unsigned short)kind.pair[0] &&
          (b->flags5a & 1) == 0) {
        if (o != 0 && o->object != 0 && b->object != 0) {
          d3_PointToWorld(b->object, &b->object->pos, &v1.v);
          d3_PointToWorld(o->object, &o->object->pos, &v2.v);
          v1.x -= v2.x;
          v1.y -= v2.y;
          v1.z -= v2.z;
          d = (float)sqrt(v1.z * v1.z + v1.y * v1.y + v1.x * v1.x);
          if (d < best) {
            pick = b;
            pickKind = kind;
            best = d;
          }
        } else if (pick == 0) {
          pick = b;
          pickKind = kind;
        } else if ((float)b->residents / (unsigned short)kind.pair[0] <
                   (float)pick->residents / (unsigned short)pickKind.pair[0])
          pick = b;
      }
      b = gm_BuildNext();
    } while (b != 0);
  }
  if (pick == 0) {
    b = gm_BuildQuery(1, 5, 0x16);
    memset(list, 0, sizeof(list));
    for (n = 0; b != 0 && (b->flags5a & 1) == 0 && n < 0x10; n++) {
      list[n] = b;
      b = gm_BuildNext();
    }
    return list[util_Random(n)];
  }
  return pick;
}
/* 0x4fda10, makes the building b the home (bld2) of the character c when b still has room for one more
   inhabitant (the kind's capacity, ord_GetKindRecord): b gains an inhabitant, the old home loses one */

void gm_MoveIntoHome(AICHAR *c, AIBLD *b) {
  ORDKIND cap;
  AICHAR *ch = c;
  AIBLD *bld = b;
  AIBLD *old;

  ord_GetKindRecord(bld->type, &cap);
  if (bld->residents < cap.residents) {
    old = ch->bld2;
    if (old != 0 && old->residents > 0)
      old->residents--;
    ch->bld2 = bld;
    bld->residents++;
  }
}
/* 0x4fda70, finds the applicant the building o hires for the job (and, when title is not 0, the title): a
   character in use, not yet taken (flags1c8 0x2000), of kind 0 / 1, with the job, no building, of the sex the
   job / title needs (gm_SexForJob / gm_SexForTitle, 2 = either), with the title or none and grown up (w00a
   not below f020) when a title is asked for, and one the master of o (its owner, 0xffff = none) does not
   dislike (gm_Opinion above -30); marks it taken and returns it, 0 when there is none (or neither title nor
   job is given) */

AICHAR *gm_FindApplicant(AIBLD *o, unsigned title, unsigned job) {
  int i, sex;

  if (title != 0) {
    for (i = 0; i < 0x300; i++) {
      if (ai_Chars[i].id != 0xffff && (ai_Chars[i].flags1c8 & 0x2000) == 0 &&
          ai_Chars[i].kind <= 1 &&
          ((unsigned char)ai_Chars[i].title == title ||
           ai_Chars[i].title == 0) &&
          ai_Chars[i].bld == 0 && (float)ai_Chars[i].age >= ai_Chars[i].f020 &&
          ai_Chars[i].jobId == job) {
        sex = gm_SexForTitle(title);
        if ((sex == 2 || ai_Chars[i].sex == sex) &&
            (o->owner == 0xffff || gm_Opinion(o->owner, i) > -0x1e))
          goto found;
      }
    }
  } else if (job != 0) {
    sex = gm_SexForJob((unsigned char)job);
    for (i = 0; i < 0x300; i++) {
      if (ai_Chars[i].id != 0xffff && (ai_Chars[i].flags1c8 & 0x2000) == 0 &&
          ai_Chars[i].kind <= 1 && ai_Chars[i].jobId == job &&
          ai_Chars[i].bld == 0 && (sex == 2 || ai_Chars[i].sex == sex) &&
          (o->owner == 0xffff || gm_Opinion(o->owner, i) > -0x1e))
        goto found;
    }
  }
  return 0;
found:
  ai_Chars[i].flags1c8 |= 0x2000;
  return &ai_Chars[i];
}
/* 0x4fdc10, the object of the home building b where an inhabitant is placed on stage (reasoned: the callers place characters there): by the kind (kind 1: 0x12, 2: 0x13, 0x1d: 0xfd, 0x16: 0x120), through 0x4ffe90 (its object id, 1, 0, n) */

AIOBJ *gm_HomeObject(AIBLD *bld) {
  AIOBJ *o = 0;
  char *type;

  type = (char *)ai_BTypes + bld->type * 0x24d;
  if (*type == 1)
    o = gm_Query(bld->objList, 1, o, 0x12);
  else if (*type == 2)
    o = gm_Query(bld->objList, 1, 0, 0x13);
  else if (*type == 0x1d)
    o = gm_Query(bld->objList, 1, 0, 0xfd);
  else if (*type == 0x16)
    o = gm_Query(bld->objList, 1, 0, 0x120);
  return o;
}
/* 0x4fdcb0, the home of the character c: its own building bld2 with the object of gm_HomeObject (out3 = its id, -1 without) and out2 = the building id; without one the next building of ai_Blds (round-robin from gm_HomeSearchStart) of kind 3 / 0x16 / 0x0f. Returns the building, 0 when none */

AIBLD *gm_CharacterHome(AICHAR *c, int *out2, int *out3) {
  AICHAR *ch = c;
  AIOBJ *o;
  AIBTYPE *type;
  int i;
  int n;

  n = 0xff;
  if (ch->bld2 != 0) {
    o = gm_HomeObject(ch->bld2);
    if (o != 0)
      *out3 = o->objId;
    else
      *out3 = -1;
    *out2 = ch->bld2->id;
    return ch->bld2;
  }
  i = gm_HomeSearchStart;
  for (; n != 0; n--) {
    if (ai_Blds[i].type != 0) {
      type = &ai_BTypes[ai_Blds[i].type];
      if (type->kind == 3 || type->kind == 0x16 || type->kind == 0x0f) {
        gm_HomeSearchStart = i + 1;
        *out3 = -1;
        *out2 = ai_Blds[i].id;
        return &ai_Blds[i];
      }
    }
    i = (i + 1) % 256;
  }
  return 0;
}
/* 0x4fddb0, creates a character: flags bit 0 = gm_CreateRandomChild(age), else gm_CreateCharacter(type, -1, -1, age, 0, job, title, 2); bit 1 (random child only): sets its jobId / title; bit 2: places it on the stage of the building bld at its gm_HomeObject. Returns the character or 0 */

AICHAR *gm_SpawnCharacter(unsigned char flags, int type, int age,
                          unsigned char job, unsigned char title, AIBLD *bld) {
  unsigned id;
  AICHAR *c;
  AIOBJ *o;

  if (flags & 1) {
    id = gm_CreateRandomChild(age);
    id &= 0xffff;
    if (id != 0xffff && (flags & 2)) {
      ai_Chars[id].title = title;
      ai_Chars[id].jobId = job;
    }
  } else {
    id = gm_CreateCharacter(type, -1, -1, age, 0, job, title, 2);
    id &= 0xffff;
  }
  if (id == 0xffff)
    return 0;
  c = &ai_Chars[id];
  if (flags & 4) {
    if (bld != 0 && (o = gm_HomeObject(bld)) != 0)
      gm_PlaceOnStage(c->netId, bld->id, o->objId, 0, 0);
    return c;
  }
  return c;
}
/* 0x4fde90, loads the icon names: counts the 0x80-byte records of "<root>Character_Names.dat" (0x6f1b90 of them), allocates 0x30 bytes per name (0x6f1b94) and copies each name; resets the three flag bytes at 0x6f0454 */

void unk_LoadIconNames(void) {
  char path[260], rec[260];
  char *s, *d;
  FILE *f;
  char ch;

  d2_TransparentBytes[1] = (char)0xff;
  d2_TransparentBytes[0] = 0;
  d2_TransparentBytes[2] = 0;
  gm_IconNameCount = 0;
  sprintf(path, "%sCharacter_Names.dat", d2_GfxDir);
  f = fopen(path, "rb");
  if (f != 0) {
    do {
      fread(rec, 0x80, 1, f);
      gm_IconNameCount++;
    } while (!feof(f));
    fclose(f);
  }
  gm_IconNames = (char *)mem_Alloc(gm_IconNameCount * 0x30, "tmp");
  gm_IconNameCount = 0;
  f = fopen(path, "rb");
  if (f != 0) {
    do {
      fread(rec, 0x80, 1, f);
      s = rec;
      d = gm_IconNames + gm_IconNameCount * 0x30;
      gm_IconNameCount++;
      do {
        ch = *s++;
        *d++ = ch;
      } while (ch != 0);
    } while (!feof(f));
    fclose(f);
  }
}
/* 0x4fdfb0, frees the icon names */

void gm_FreeIconNames(void) {
  if (gm_IconNames != 0) {
    mem_Free(gm_IconNames);
    gm_IconNames = 0;
  }
}
#define GM_MIN(a, b) ((a) < (b) ? (a) : (b))
#define GM_MAX(a, b) ((a) > (b) ? (a) : (b))

/* 0x4fdfd0, fills the character statistics gm_CharacterStatistics: the living persons of kind < 10, per age bucket (gm_CharAge / 10, clamped to 0 .. 7) their count, health in percent of the base health and average base health, and the share under age in percent */

void gm_CountCharacters(void) {
  AICHAR *c;
  int i, k;

  memset(&gm_CharacterStatistics, 0, sizeof(GMCHARSTATS));
  for (i = 0; i < 0x300; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff && c->health > 0 && c->kind < 10) {
      gm_CharacterStatistics.count++;
      k = (int)GM_MAX(GM_MIN(gm_CharAge(i) * 0.1f, 7.0f), 0.0f);
      gm_CharacterStatistics.ageCount[k]++;
      if (gm_IsUnderAge(i) != 0)
        gm_CharacterStatistics.underAge += 1.0f;
      gm_CharacterStatistics.health[k] += gm_CharacterHealth(c);
      gm_CharacterStatistics.baseHealth[k] += gm_CharacterBaseHealth(c);
    }
  }
  for (k = 0; k < 8; k++) {
    gm_CharacterStatistics.health[k] = gm_CharacterStatistics.health[k] /
                                       gm_CharacterStatistics.baseHealth[k] *
                                       100.0f;
    gm_CharacterStatistics.baseHealth[k] =
        gm_CharacterStatistics.baseHealth[k] /
        (float)gm_CharacterStatistics.ageCount[k];
  }
  gm_CharacterStatistics.underAge = gm_CharacterStatistics.underAge /
                                    (float)gm_CharacterStatistics.count *
                                    100.0f;
}

/* a job record (ai.h AIJOB, he_NextEvent's list) as gm_SellBuilding and gm_FreeObject stamp it */

extern int gm_ClassBuilding[32];
extern int gm_GoodBuilding[732];
void util_Randomize();                /* 0x42ec80 */

/* dcp unit split: the functions of f3gmt the rest of f3gm uses */
void gm_SyncMarket(unsigned p);
int gm_GoodsDemand(int p, int i); /* 0x4ff8c0 */
int gm_GoodsStock(int p, int i); /* 0x4ff950 */
int gm_FreeList(struct AIOBJ **list); /* 0x500140 */
int gm_ListBuildingsOfType(unsigned t, int *out);
int gm_CharSumAmounts(struct AICHAR *c); /* 0x509eb0 */
unsigned gm_TreeNodeRank(int p);
int gm_LayoutTree(struct AIBLD *bld, struct AIOBJ *item, int w, int h);
/* dcp unit split: the declarations that moved to f3gmt (copies: drop what f3gm does not use) */
extern int f3gm_ObjectCount; /* 0x6f1bdc */
void cm_SendGoodsDelta(struct GMSTOCK *p, unsigned char k); /* 0x4c5710 */
void cm_SendGoodsRecord(void *p, unsigned char k);         /* 0x4c56d0 */
void cm_BeginSendGroup(void);                              /* 0x4c3b30 */
void cm_EndSendGroup(void);                                /* 0x4c3b40 */
int cm_SendGroupState();                                   /* 0x4c3b50 */
extern int gm_QueryType;
extern int gm_QueryOwner;
extern unsigned short gm_QueryOwnerNo;
extern unsigned char gm_QueryKind;
extern char gm_QueryFirst, gm_QueryScanAll, gm_QueryChildren,
    gm_QueryStopFirst; /* 0x6f1be0, 0x6f1be8, 0x6f1be9, 0x6f1bea, first-step flag, scan all, descend into children, stop at the first */
extern int gm_QueryScanned;
extern AIOBJ *gm_QueryCursor;
extern int gm_QueryDepth;
extern AIOBJ *gm_QueryChildStack[20488];
extern unsigned short gm_BQMaster, gm_BQOwner; /* 0x61a674 / 0x61a676 */
extern char gm_BQStopFirst,
    gm_BQFirstCall; /* 0x6f1bd4, 0x6f1bd5, stop at the first, first call */
void rt_FreePoints(struct RTPOINT *p); /* 0x4bd9e0 */
extern int ai_CharCount, ai_NextCharNumber,
    ai_NextPlayerNumber; /* 0x6f1bc0, 0x6f1bb8, 0x6f1bbc */
int cm_SendOwnership(int a, int b, int c);                  /* 0x4c54a0 */
void cm_SendBoss(int a, int b);                             /* 0x4c5540 */
void he_MessageBoxQuickjump(int a1, int a2, char *text, int fl, int a5, int a6,
                            int a7, char *jump, char *text2); /* 0x53dee0 */
void he_EndPersonEvents(struct AICHAR *p);  /* 0x5538b0 */
void he_EndKind23Events(struct AICHAR *ev); /* 0x568aa0 */
extern int ai_Evidence[0x800][2]; /* 0x91b6e0 .. 0x91f6e0: pairs of ints */
extern int ai_Unk770ae0_day;      /* the clock's day (0x770ae0) */
#ifndef TIME_VIEW_H
#endif
extern char ai_Unk770ce4
    []; /* 0x770ce4: the field +0x164 of the character records (stride 0x21c) */
double _CIfmod();                                /* 0x5de73a: a CRT call */
int cm_SendMoveObject(int a, int b, int c);                /* 0x4c5010 */
extern float gm_DayStartHours[], gm_DayEndHours[]; /* 0x617830 / 0x617840 */
struct AIDEC;
int gv_GetTableRecord(int i, struct AIDEC *out); /* 0x4f2720 */
extern int ai_CharCount, ai_NextCharNumber, ai_NextPlayerNumber, gm_AllowAll,
    ai_NextObjectId; /* 0x6f1bc0, 0x6f1bb8, 0x6f1bbc, 0x6f2448, 0x61a654 */
int sprintf(char *buf, const char *fmt, ...); /* 0x5de652 */
void cm_SendBuildingDestroyed(int a);               /* 0x4c5510 */
extern int gm_TreeRanks;
/* clang-format off */
GMHEAD gm_BoyHead[1] = {  /* 0x6118a8, the head of a boy (gm_CharNameRecord) */
    { 0, "junge_JUNGE", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_GirlHead[1] = {  /* 0x6118f0, the head of a girl */
    { 0, "maedchen_MAEDCHEN", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_TitleHeadsMale[35] = {  /* 0x611938, the heads by title, male (0x23 records, key 0 ends) */
    { 12, "bergmann3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 10, "bergmann2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 11, "bergmann3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 10, "bergmann2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 9, "holzfaeller_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 10, "stallbursche_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 17, "handwerker4_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 18, "handwerker_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 23, "handwerker5_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 24, "handwerker2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 21, "handwerker5_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 22, "handwerker3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 25, "bergmann_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 26, "stallbursche_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 4, "Priester_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 3, "abt_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 14, "buerger2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 13, "buerger2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 1, "dieb4_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 2, "dieb_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 15, "raeubergeselle_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 16, "raeuberlehrling_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 19, "fechter_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 20, "musketenschuetze_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 7, "holzfaeller_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 8, "stallbursche_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 27, "Diener_KREATUR", { 0xff, 0xff, 0xff, 0xff } },
    { 28, "Diener_KREATUR", { 0xff, 0xff, 0xff, 0xff } },
    { 31, "zigeuner_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 32, "zigeuner_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 33, "schneider2_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 34, "schneider1_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "handwerker_MANN", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_TitleHeadsFemale[35] = {  /* 0x612288, the heads by title, female */
    { 14, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 13, "handwerkerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 5, "handwerkerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 6, "arbeiterin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 25, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 26, "waschfrau_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 27, "Friedhofsgehilfin_FRAU3", { 0xff, 0xff, 0xff, 0xff } },
    { 28, "Friedhofsgehilfin_FRAU3", { 0xff, 0xff, 0xff, 0xff } },
    { 33, "schneiderin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 34, "schneiderin1_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 31, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 32, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "minerin_FRAU", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_JobHeadsMale[95] = {  /* 0x612bd8, the heads by job, male (0x5f records, gm_NameRecord kind 0) */
    { 33, "feldarbeiter_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 32, "feldarbeiter_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 31, "feldarbeiter_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 46, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 47, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 48, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 49, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 50, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 51, "wirt_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 64, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 65, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 66, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 67, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 68, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 69, "wirt3_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 58, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 59, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 60, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 61, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 62, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 63, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 70, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 71, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 72, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 73, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 74, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 75, "wirt2_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 13, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 14, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 15, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 16, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 17, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 18, "domherr_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 34, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 35, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 36, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 37, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 38, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 39, "buerger_MANN", { 0xff, 0xff, 0xff, 0xff } },
    { 19, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 20, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 21, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 22, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 23, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 24, "bauer_MANN2", { 0xff, 0xff, 0xff, 0xff } },
    { 1, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 2, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 3, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 4, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 5, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 6, "DIEB2_KUTTE", { 0xff, 0xff, 0xff, 0xff } },
    { 40, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 41, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 42, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 43, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 44, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 45, "raeubermeister_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 52, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 53, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 54, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 55, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 56, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 57, "offizier_SOLDAT", { 0xff, 0xff, 0xff, 0xff } },
    { 25, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 26, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 27, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 28, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 29, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 30, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 7, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 8, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 9, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 10, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 11, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 12, "buerger3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 76, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 77, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 78, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 79, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 80, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 81, "Nekromant_MEISTER", { 0xff, 0xff, 0xff, 0xff } },
    { 83, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 84, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 85, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 86, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 87, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 88, "zigeunermeister_MANN3", { 0xff, 0xff, 0xff, 0xff } },
    { 89, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 90, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 91, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 92, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 93, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 94, "schneider3_DICKER", { 0xff, 0xff, 0xff, 0xff } },
    { 82, "wissenschaftler_KUTTE2", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "arbeiter_MANN", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_JobHeadsFemale[95] = {  /* 0x614518, the heads by job, female (kind 1) */
    { 33, "feldarbeiterin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 32, "feldarbeiterin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 31, "holzfaellerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 46, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 47, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 48, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 49, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 50, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 51, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 64, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 65, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 66, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 67, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 68, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 69, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 58, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 59, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 60, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 61, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 62, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 63, "handwerkerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 70, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 71, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 72, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 73, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 74, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 75, "magd_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 34, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 35, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 36, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 37, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 38, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 39, "buergerin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 19, "Bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 20, "bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 21, "bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 22, "bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 23, "bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 24, "bauerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 1, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 2, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 3, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 4, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 5, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 6, "zigeunerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 40, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 41, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 42, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 43, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 44, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 45, "minerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 52, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 53, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 54, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 55, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 56, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 57, "buergerin_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 25, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 26, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 27, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 28, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 29, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 30, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 7, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 8, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 9, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 10, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 11, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 12, "buergerin2_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 89, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 90, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 91, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 92, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 93, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 94, "schneiderin3_FRAU", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "minerin_FRAU", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_PatricianHeadsMale[40] = {  /* 0x615e58, a table of the patrician heads, male (no reader in the build) */
    { 0, "patrizier_MANN2", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_PatricianHeadsFemale[40] = {  /* 0x6168f8, female (no reader in the build) */
    { 0, "patrizierin_FRAU", { 0xff, 0xff, 0xff, 0xff } }
};
GMHEAD gm_SpyHeads[3] = {  /* 0x617398, the three spy heads */
    { 0, "spion_MEDIUM", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "spion2_MEDIUM", { 0xff, 0xff, 0xff, 0xff } },
    { 0, "spion2_MEDIUM", { 0xff, 0xff, 0xff, 0xff } }
};
/* clang-format on */
ORDKIND ord_KindTable[0x58] = {
    {{0, 0, 0, 0}},    {{8, 50, 0, 0}},    {{12, 75, 0, 0}},
    {{20, 125, 0, 0}}, {{0, 8, 0, 0}},     {{0, 12, 0, 0}},
    {{0, 15, 0, 0}},   {{0, 20, 0, 0}},    {{0, 10, 0, 3}},
    {{0, 15, 0, 9}},   {{0, 25, 0, 16}},   {{0, 20, 6, 20}},
    {{0, 30, 9, 60}},  {{0, 45, 12, 110}}, {{0, 30, 0, 10}},
    {{0, 45, 0, 30}},  {{0, 70, 0, 60}},   {{0, 10, 0, 10}},
    {{0, 20, 0, 30}},  {{0, 25, 0, 60}},   {{0, 30, 3, 15}},
    {{0, 45, 6, 50}},  {{0, 80, 9, 120}},  {{0, 30, 3, 20}},
    {{0, 50, 5, 50}},  {{0, 75, 6, 100}},  {{0, 30, 0, 15}},
    {{0, 50, 0, 35}},  {{0, 75, 0, 70}},   {{0, 0, 0, 0}},
    {{0, 30, 10, 30}}, {{0, 30, 10, 30}},  {{0, 30, 10, 30}},
    {{0, 30, 3, 20}},  {{0, 50, 5, 50}},   {{0, 75, 6, 100}},
    {{0, 20, 0, 5}},   {{0, 40, 0, 10}},   {{0, 100, 0, 20}},
    {{0, 30, 12, 30}}, {{0, 10, 0, 0}},    {{0, 30, 3, 20}},
    {{0, 50, 5, 50}},  {{0, 75, 6, 100}},  {{0, 30, 8, 20}},
    {{0, 50, 10, 40}}, {{0, 75, 12, 80}},  {{0, 30, 3, 20}},
    {{0, 50, 5, 50}},  {{0, 75, 6, 100}},  {{0, 30, 3, 20}},
    {{0, 50, 5, 50}},  {{0, 75, 6, 100}},  {{0, 30, 4, 25}},
    {{0, 50, 5, 40}},  {{0, 80, 6, 70}},   {{0, 20, 0, 5}},
    {{0, 40, 0, 10}},  {{0, 80, 0, 20}},   {{0, 20, 0, 5}},
    {{0, 40, 0, 10}},  {{0, 80, 0, 20}},   {{0, 20, 0, 5}},
    {{0, 40, 0, 10}},  {{0, 80, 0, 20}},   {{0, 20, 0, 5}},
    {{0, 40, 0, 10}},  {{0, 80, 0, 20}},   {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}},    {{0, 0, 0, 0}},     {{0, 0, 0, 0}},
    {{0, 0, 0, 0}}}; /* 0x617468, the kind records ord.c reads (ord_GetKindRecord, ord_ComputeStatistics): f3gm's by place, in its .data block between gm_SpyHeads and gm_RichestYear (the name keeps the users' prefix) */
int gm_Unk617728 =
    1; /* 0x617728, the int after ord_KindTable (no reader in the build) */
int gm_RichestYear =
    -1; /* 0x61772c, the game year (ai_Time.year) of gm_FindRichest's last search */
int gm_RichestWorth =
    -1000000; /* 0x617730, the worth of gm_RichestChar (0xc80 when none was found) */
float gm_BirthChance[6] = {
    0.240015402f,  0.222200006f, 0.125f, 0.0555500016f,
    0.0138499998f, 0.0f}; /* 0x617734, a float per number of children / relatives */
AIBLD *ai_Blds;                          /* 0x889f74, the buildings ( */
signed char ai_RelationMemory[768][768]; /* 0x889f80 */
int gm_GoodBuilding[732];                /* 0x919f80 */
AIGOOD *ai_Goods;                        /* 0x91aaf0, the object prototypes ( */
