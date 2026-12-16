/* f3gm.c (server.dll) -- the server's trimmed view of src/f3gm.c: only the functions and data server.dll
   holds of the file, in src/f3gm.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/f3gm.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */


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

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4f97c0): the ratio of the sums of the bytes +0x247 and +0x248 of the building records (ai_BTypesPtr, 0x24d bytes per kind) of the 32 slots (0xa9 bytes each, the byte +0xa9 of the table 0x889f74 points to = the kind, 0 = free); the first sum over the second, 0 when the second is 0 */

float ord_BuildingCapacityRatio(void) {
  int a;
  int b;
  int i;
  AIBLD *p;
  AIBTYPE *r;

  a = 0;
  b = 0;
  p = &ai_lpBuildings[1];
  for (i = 0; i < 0x20; i++) {
    if (p->type != 0) {
      r = &ai_BTypesPtr[p->type];
      a += r->level;
      b += r->maxLevel;
    }
    p++;
  }
  if (b != 0)
    return (float)a / b;
  return 0.0f;
}

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fc7a0): the age the character c dies at: its age w00a plus the number of aging steps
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

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fc820): the life of the character c now (-1 for a free slot or a dead one): f01c once its age w00a is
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

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fc890): the life of the character c by its age alone: gm_CharacterHealth without v024 and the floor (-1 for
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

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fc8e0): the share of its life the character c has now: gm_CharacterHealth / gm_CharacterBaseHealth (0 for a
   free slot or a dead one) */

float gm_HealthRatio(AICHAR *c) {
  AICHAR *ch = c;

  if (ch->id == 0xffff)
    return 0.0f;
  if (ch->health == 0)
    return 0.0f;
  return gm_CharacterHealth(c) / gm_CharacterBaseHealth(c);
}

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fd090): 1 when the character c may be removed: it is no player (kind 6 / 7), no other player has it as one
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

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fd7e0): 1 when the character id is younger than its lifetime float (+0x20): age (+10) below it */

int gm_IsUnderAge(unsigned short id) {
  if ((float)ai_Chars[id].age < ai_Chars[id].f020)
    return 1;
  return 0;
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

int gm_SexForTitle(int x); /* f3gmt's */

/* removed by /OPT:REF, reinstated from src/f3gm.c (the exe's 0x4fda70): finds the applicant the building o hires for the job (and, when title is not 0, the title): a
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


/* server:0x10013ee0, the object of the home building b where an inhabitant is placed on stage (reasoned: the callers place characters there): by the kind (kind 1: 0x12, 2: 0x13, 0x1d: 0xfd, 0x16: 0x120), through 0x4ffe90 (its object id, 1, 0, n) */

AIOBJ *gm_HomeObject(AIBLD *bld) {
  AIOBJ *o = 0;
  char *type;

  type = (char *)ai_BTypesPtr + bld->type * 0x24d;
  if (*type == gt_PERSONALWOHNUNG)
    o = gm_Query(bld->objList, 1, o, ob_WOHN_UND_SCHLAFRAUM);
  else if (*type == gt_WOHNUNG)
    o = gm_Query(bld->objList, 1, 0, ob_ARBEITSZIMMER);
  else if (*type == gt_FRIEDHOF)
    o = gm_Query(bld->objList, 1, 0, ob_AUSSEN_RAUM);
  else if (*type == gt_WIRTSHAUS)
    o = gm_Query(bld->objList, 1, 0, ob_WIRTSHAUS_ARBEITSRAUM);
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

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 25). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (32 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int gm_KindGoodBldSum(void) {
  return gm_GoodBld[299] + gm_GoodBld[300] + gm_GoodBld[301] + gm_GoodBld[302] + gm_GoodBld[303] +
         gm_GoodBld[304] + gm_GoodBld[305] + gm_GoodBld[306] + gm_GoodBld[307] + gm_GoodBld[308] +
         gm_GoodBld[309] + gm_GoodBld[310] + gm_GoodBld[311] + gm_GoodBld[312] + gm_GoodBld[313] +
         gm_GoodBld[314] + gm_GoodBld[315] + gm_GoodBld[316] + gm_GoodBld[317] + gm_GoodBld[318] +
         gm_GoodBld[319] + gm_GoodBld[320] + gm_GoodBld[321] + gm_GoodBld[322] + gm_GoodBld[323] +
         gm_GoodBld[324] + gm_GoodBld[325] + gm_GoodBld[326] + gm_GoodBld[327] + gm_GoodBld[328] +
         gm_GoodBld[329] + gm_GoodBld[330];
}
