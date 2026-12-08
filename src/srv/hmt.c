/* hmt.c (server.dll) -- the server's trimmed view of src/hmt.c: only the functions and data server.dll
   holds of the file, in src/hmt.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/hmt.c, which describes the file; the address comments here carry the server's addresses only. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hmt.h"
#include "data_views.h"
#include "cm_types.h"
#include "ahm.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "txt_views.h"
#include "ls.h"
#include "mem.h"
#include "sv.h"
#include "tr.h"
#include "ch.h"
#include "gv.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */


#define HMT_START_MONEY                                                        \
  16000000 /* the money a historical character starts with (0xf42400, pushed as an immediate) */

/* server:0x10011020, makes c the historical event (type 0x15, bit 0x1000) or person (bit 0x2000) hmt_Event / hmt_Person:
   new relations to everybody, default values, skills 210..251, age 9, the names of the record; tells the first
   human player and moves on to the next record */
void hmt_Create(int type, int unk, unsigned short v, AICHAR *c) {
  char text[256];
  int kind;
  HMTREC *r;
  unsigned short pl;
  int i, j, k;

  if (type == 0x15) {
    c->flags1cc |= 0x1000;
    amt_SetEventOwner(c->netId);
  } else {
    c->flags1cc |= 0x2000;
    amt_SetPersonOwner(c->netId);
  }
  c->age = v;
  c->faith = 0;
  for (j = 0; j < 768; j++) {
    for (k = 0; k < 768; k++) {
      f3gmt_Relations_tbl[j][k] = (char)util_Random(0x40) - 0x20;
      ai_RelationMem_arr[j][k] = 0;
    }
  }
  c->w050 = 0x7fff;
  c->pregnancy = 0.0f;
  c->generation = 0;
  for (i = 0; i < 8; i++)
    c->relatives[i] = -1;
  c->bld2 = 0;
  c->bld = 0;
  c->f01c = 1000.0f;
  c->f014 = 1.0f;
  c->f020 = 12.0f;
  c->f010 = 330.0f;
  c->f018 = 1000.0f;
  for (j = 0; j < 5; j++)
    c->skills[j] = (unsigned char)(util_Random(0x2a) + 210.0f);
  c->level = 9;
  gm_AddObjekt(c->netId, ai_PlayerSlotsArr[ai_OwnPlayer].moneyGood,
               HMT_START_MONEY);
  util_Random(2); /* the server keeps no records, names, news or heads */
  c->kind = 3;
}

/* removed by /OPT:REF: the image holds the double 0.2 at server:0x10024830, right after hmt's 210.0f (hmt_Create's,
   0x10024828) and before f3gmt's const gm_MoodRanges: hmt's pool (or that of ls, lb, rd or f3gm, between hmt
   and f3gmt); no function of the exe's hmt.c, ls.c, lb.c, rd.c or f3gm.c that emits it fits. Name and body are
   ours, the minimum the evidence asks for */

double hmt_Fifth(double v) { return v * 0.2; }

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds. They are spread over the files in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 18). What the code did is unknown: name and body are ours, the minimum the
   evidence asks for (18 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int hmt_GoodBldSum(void) {
  return gm_GoodBld[480] + gm_GoodBld[481] + gm_GoodBld[482] + gm_GoodBld[483] + gm_GoodBld[484] +
         gm_GoodBld[485] + gm_GoodBld[486] + gm_GoodBld[487] + gm_GoodBld[488] + gm_GoodBld[489] +
         gm_GoodBld[490] + gm_GoodBld[491] + gm_GoodBld[492] + gm_GoodBld[493] + gm_GoodBld[494] +
         gm_GoodBld[495] + gm_GoodBld[496] + gm_GoodBld[497];
}
