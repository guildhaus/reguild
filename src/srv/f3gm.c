/* f3gm.c (server.dll) -- the server's trimmed view of src/f3gm.c: only the functions and data server.dll
   holds of the file, in src/f3gm.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/f3gm.c, which describes the file; the address comments here carry the server's addresses only. */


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


#include "am_types.h"
/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "d3_types.h"
#include "amt_types.h"

#include "ai_types.h"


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


#include "cm.h"
#include "d3_sm.h"


/* server:0x10013c30, copies the kind record i (below 0x58) of ord_KindTable to out; 0 for a bad i */
int ord_GetKindRecord(int i, ORDKIND *out) {
  if (i >= 0x58)
    return 0;
  out->pair[0] = ord_KindTable[i].pair[0];
  out->pair[1] = ord_KindTable[i].pair[1];
  return 1;
}


/* server:0x10013c60, creates the child (aged age) of two random parents and returns its id (0 when no parents are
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


/* server:0x10013e80, makes the building b the home (bld2) of the character c when b still has room for one more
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


/* server:0x10013ee0, the object of the home building b where an inhabitant is placed on stage (reasoned: the callers place characters there): by the kind (kind 1: 0x12, 2: 0x13, 0x1d: 0xfd, 0x16: 0x120), through 0x4ffe90 (its object id, 1, 0, n) */

AIOBJ *gm_HomeObject(AIBLD *bld) {
  AIOBJ *o = 0;
  char *type;

  type = (char *)ai_BTypesPtr + bld->type * 0x24d;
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


extern int gm_SrvUnreadBss[7];

/* removed by /OPT:REF: a reader of gm_SrvUnreadBss (f3gm's 0x1c unread .bss bytes, server:0x10032000: data of functions
   the link removed, so such a function existed). What it did is not in the image: the name and body are ours, the
   minimum the evidence asks for (it fills the seven ints from a kind list). Its size is evidence too: /OPT:ICF keeps the image's survivor of every fold group (cm's handler groups, a_map's strncnt, initmon's
   fix_grouping, ...) only with three such removed functions of these sizes: srv_net's after srv_NetError (raw 208, 4
   relocations), f3gm's between gm_HomeObject and gm_SpawnCharacter (raw 272, 4) and f3gmt's after gm_Query (raw 64,
   6), LINK's VC6 qsort of all COMDATs by (size, relocations) putting equal bodies in that order (simulated) */

void gm_SrvCountKinds(unsigned char *kinds, int n, int scale) {
  int t[7];
  int i, k, sum, lo, hi;

  for (k = 0; k < 7; k++)
    t[k] = 0;
  lo = 0x7fffffff;
  hi = 0;
  for (i = 0; i < n; i++) {
    k = kinds[i];
    if (k > 6)
      k = 6;
    t[k] += scale + k * scale / 7;
    if (kinds[i] < lo)
      lo = kinds[i];
    if (kinds[i] > hi)
      hi = kinds[i];
  }
  for (k = 0; k < 6; k++)
    if (t[k] > t[k + 1]) {
      i = t[k];
      t[k] = t[k + 1];
      t[k + 1] = i;
    }
  sum = 0;
  for (k = 0; k < 7; k++) {
    sum += t[k];
    t[k] = sum;
  }
  for (k = 0; k < 7; k++)
    gm_SrvUnreadBss[k] = sum > 0 ? t[k] * 100 / sum : 0;
  if (n > 0) {
    gm_SrvUnreadBss[0] = lo;
    gm_SrvUnreadBss[6] = hi;
    gm_SrvUnreadBss[3] = (lo + hi) / 2;
  }
}

/* server:0x10013f80, creates a character: flags bit 0 = gm_CreateRandomChild(age), else gm_CreateCharacter(type, -1, -1, age, 0, job, title, 2); bit 1 (random child only): sets its jobId / title; bit 2: places it on the stage of the building bld at its gm_HomeObject. Returns the character or 0 */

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
  return c;
}


extern int gm_GoodBld[732];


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
    {{0, 0, 0, 0}}}; /* server:0x1002abd8, the kind records ord.c reads (ord_GetKindRecord, ord_ComputeStatistics): f3gm's by place, in its .data block between gm_SpyHeads and gm_RichestYear (the name keeps the users' prefix) */
int gm_Unk617728 =
    1; /* server:0x1002ae98, the int after ord_KindTable (no reader in the build) */

/* f3gm's .bss: 0x1c unread bytes between rd's veg_NextId (0x10031ffc) and f3gmt's ai_NextCharNumber (0x1003201c);
   no instruction or pointer refers to them (the exe's f3gm block 0x6f1b90 .. 0x6f1bb8 is 0x28 bytes, its readers
   are not in the DLL): .bss of functions /OPT:REF removed, f3gm's by place (rd's exe block is veg_NextId alone) */
int gm_SrvUnreadBss[7] = {0}; /* server:0x10032000, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */


AIBLD *ai_lpBuildings;                          /* server:0x1014a4a0, the buildings ( */
signed char ai_RelationMem_arr[768][768]; /* server:0x1014a4c0 */
int gm_GoodBld[732];                /* server:0x101da4c0 */
AIGOOD *ai_Goods;                        /* server:0x101db030, the object prototypes ( */
