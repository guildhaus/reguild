/* cmfight.c (server.dll) -- the server's trimmed view of src/cmfight.c: only the functions and data server.dll
   holds of the file, in src/cmfight.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/cmfight.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
#include "d2_types.h"
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "net.h"
#include "cm.h"
#include "cmfight.h"
#include "d2.h"
#include "d3.h"


#include "d3_tools.h"
#include "d3_quad.h"
#include "d3_light.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#include "menu_types.h"


/* the block at 0x936420 is 0x24 bytes: the count then the eight player states at +4 (one object, so the
   0x24-byte memset / memcpy in 0x4cd580 and 0x4cdxx cannot run over a neighbour that LINK placed there) */

#include "f3init.h"
#include "sv.h"
#include "ahm.h"
#include "ai.h"
#include "ch.h"
#include "d3_anim.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_io_a.h"
#include "d3_io_t.h"
#include "d3_sky.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "err.h"
#include "f3snd.h"
#include "io_text.h"
#include "ls.h"
#include "main.h"
#include "mem.h"
#include "msx.h"
#include "rd.h"
#include "sblib.h"
#include "tb.h"
#include "tr.h"
#include "d3_pose.h"
#include "sv_t.h"
#include "lc.h"
#include "shp.h"
#include "f3gm_types.h"
#include "f3gm.h"
#include "he.h"
#include "amt.h"
#include "am_types.h"
#include "mission.h"
#include "gv.h"
#include "poker.h"
#include "gfx.h"


/* dcp unit split: the declarations of cm before the moved functions */

/* clang-format off */
AIWEAPON ai_WeaponRecords[10] = {  /* server:0x1002a188, the ten records ai_FindWeaponRecord searches; the last has id 0, the fallback */
    { ob_DOLCH, 120, 5, 20, 0, 1, 4, 1, 0, 80.0f, 2, "kampf/stich", TXT_K_EINHEITEN, 0 },
    { ob_RAPIER, 95, 10, 15, 0, 1, 4, 1, 0, 80.0f, 5, "kampf/streich", TXT_K_EINHEITEN + 1, 0 },
    { ob_GROSSSCHWERT, 80, 20, 40, 0, 1, 4, 1, 0, 80.0f, 10, "kampf/hieb", TXT_K_EINHEITEN + 2, 0 },
    { ob_SCHATTENDOLCH, 110, 5, 10, 0, 1, 5, 0, 0, 80.0f, 10, "kampf/stich", TXT_K_EINHEITEN + 3, 0 },
    { ob_GIFTDOLCH, 100, 5, 10, 0, 1, 5, 0, 0, 80.0f, 10, "kampf/stich", TXT_K_EINHEITEN + 4, 0 },
    { ob_BOMBE, 100, 0, 30, 1, 2, 6, 0, 0, 200.0f, 2, "kampf/werfen", TXT_K_EINHEITEN + 5, 2 },
    { ob_TOPFGRANATE, 90, 0, 30, 1, 1, 6, 0, 0, 200.0f, 2, "kampf/werfen", TXT_K_EINHEITEN + 6, 2 },
    { ob_PISTOLE, 60, 5, 20, 1, 1, 3, 0, 0, 400.0f, 5, "kampf/schiessen_pistole", TXT_K_EINHEITEN + 7, 1 },
    { ob_ARMBRUST, 70, 10, 30, 1, 1, 3, 0, 0, 600.0f, 5, "kampf/schiessen_armbrust", TXT_K_EINHEITEN + 8, 1 },
    { 0x0, 150, 2, 8, 0, 1, 5, 1, 0, 80.0f, 2, "kampf/schlagen1", TXT_K_EINHEITEN, 0 }
};
/* clang-format on */
float cm_DefenseFactor = 1.0f;     /* server:0x1002a520 */
int cm_FightOwner = -1;            /* server:0x1002a524 */


/* server:0x1000b930, the weapon record (AIWEAPON) of the ten at ai_WeaponRecords with the goods item id id, 0: none */

AIWEAPON *ai_FindWeaponRecord(int id) {
  int i = 0;
  AIWEAPON *p;

  for (p = ai_WeaponRecords; (intptr_t)p < (intptr_t)(ai_WeaponRecords + 10);
       p++) {
    if (p->id == id)
      return ai_WeaponRecords + i;
    i++;
  }
  return 0;
}

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 101). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (101 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int cm_FightGoodBldSum(void) {
  return gm_GoodBld[147] + gm_GoodBld[148] + gm_GoodBld[149] + gm_GoodBld[150] + gm_GoodBld[151] +
         gm_GoodBld[152] + gm_GoodBld[153] + gm_GoodBld[154] + gm_GoodBld[155] + gm_GoodBld[156] +
         gm_GoodBld[157] + gm_GoodBld[158] + gm_GoodBld[159] + gm_GoodBld[160] + gm_GoodBld[161] +
         gm_GoodBld[162] + gm_GoodBld[163] + gm_GoodBld[164] + gm_GoodBld[165] + gm_GoodBld[166] +
         gm_GoodBld[167] + gm_GoodBld[168] + gm_GoodBld[169] + gm_GoodBld[170] + gm_GoodBld[171] +
         gm_GoodBld[172] + gm_GoodBld[173] + gm_GoodBld[174] + gm_GoodBld[175] + gm_GoodBld[176] +
         gm_GoodBld[177] + gm_GoodBld[178] + gm_GoodBld[179] + gm_GoodBld[180] + gm_GoodBld[181] +
         gm_GoodBld[182] + gm_GoodBld[183] + gm_GoodBld[184] + gm_GoodBld[185] + gm_GoodBld[186] +
         gm_GoodBld[187] + gm_GoodBld[188] + gm_GoodBld[189] + gm_GoodBld[190] + gm_GoodBld[191] +
         gm_GoodBld[192] + gm_GoodBld[193] + gm_GoodBld[194] + gm_GoodBld[195] + gm_GoodBld[196] +
         gm_GoodBld[197] + gm_GoodBld[198] + gm_GoodBld[199] + gm_GoodBld[200] + gm_GoodBld[201] +
         gm_GoodBld[202] + gm_GoodBld[203] + gm_GoodBld[204] + gm_GoodBld[205] + gm_GoodBld[206] +
         gm_GoodBld[207] + gm_GoodBld[208] + gm_GoodBld[209] + gm_GoodBld[210] + gm_GoodBld[211] +
         gm_GoodBld[212] + gm_GoodBld[213] + gm_GoodBld[214] + gm_GoodBld[215] + gm_GoodBld[216] +
         gm_GoodBld[217] + gm_GoodBld[218] + gm_GoodBld[219] + gm_GoodBld[220] + gm_GoodBld[221] +
         gm_GoodBld[222] + gm_GoodBld[223] + gm_GoodBld[224] + gm_GoodBld[225] + gm_GoodBld[226] +
         gm_GoodBld[227] + gm_GoodBld[228] + gm_GoodBld[229] + gm_GoodBld[230] + gm_GoodBld[231] +
         gm_GoodBld[232] + gm_GoodBld[233] + gm_GoodBld[234] + gm_GoodBld[235] + gm_GoodBld[236] +
         gm_GoodBld[237] + gm_GoodBld[238] + gm_GoodBld[239] + gm_GoodBld[240] + gm_GoodBld[241] +
         gm_GoodBld[242] + gm_GoodBld[243] + gm_GoodBld[244] + gm_GoodBld[245] + gm_GoodBld[246] + gm_GoodBld[247];
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4cda00): the first weapon record (ai_FindWeaponRecord) of the kind 5 items of the character c's inventory */

AIWEAPON *cm_CharWeaponAny(AICHAR *c) {
  AIOBJ *q;
  AIWEAPON *r;

  for (q = gm_Query(c->inventory, 1, 5); q != 0; q = gm_QueryNext()) {
    r = ai_FindWeaponRecord(q->id);
    if (r != 0)
      return r;
  }
  return ai_FindWeaponRecord(0);
}


/* server:0x1000b960, as cm_CharWeaponAny; a record of kind 1 / 2 whose item has nothing left (AIOBJ.usesLeft) is not taken */

AIWEAPON *cm_CharWeapon(AICHAR *c) {
  AIOBJ *q;
  AIWEAPON *r;

  for (q = gm_Query(c->inventory, 1, 5); q != 0; q = gm_QueryNext()) {
    r = ai_FindWeaponRecord(q->id);
    if (r != 0) {
      if ((r->kind == 1 || r->kind == 2) && q->usesLeft <= 0)
        return ai_FindWeaponRecord(0);
      return r;
    }
  }
  return ai_FindWeaponRecord(0);
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4cdac0): the inventory entry (AIOBJ, not its weapon record) of the search cm_CharWeapon does, 0: none */

AIOBJ *cm_CharWeaponItem(AICHAR *c) {
  AIOBJ *q;
  AIWEAPON *r;

  for (q = gm_Query(c->inventory, 1, 5); q != 0; q = gm_QueryNext()) {
    r = ai_FindWeaponRecord(q->id);
    if (r != 0) {
      if ((r->kind == 1 || r->kind == 2) && q->usesLeft <= 0)
        return 0;
      return q;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4cdf00): the record of the character c in the 16 records (0x2c bytes, id at +0) of rec + 0x94, else a free one
   (id -1), 0: none */

CMCUTENTRY *cm_CutEntrySlot(CMCUTINFO *rec, AICHAR *c) {
  CMCUTINFO *r = rec;
  int id = c->netId;
  int i;

  for (i = 0; i < 16; i++) {
    if (r->entries[i].charId == id)
      return &r->entries[i];
  }
  for (i = 0; i < 16; i++) {
    if (r->entries[i].charId == -1) {
      memset(&r->entries[i], 0, sizeof(CMCUTENTRY));
      r->entries[i].charId = c->netId;
      r->entries[i].state = 0;
      return &r->entries[i];
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4ce1b0): the distance of the character c's model to the object o (x / z) */

float cm_CharObjDistXZ(AICHAR *c, D3OBJECT *o) {
  D3VECTOR4 v, d;

  v.x = o->pos.x;
  v.z = o->pos.z;
  d.x = c->scene->obj->pos.x;
  d.z = c->scene->obj->pos.z;
  d.x = v.x - d.x;
  d.z = v.z - d.z;
  return (float)sqrt(d.z * d.z + d.x * d.x);
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4ce270): 1 when the two characters are not in the same building (+0x16c) */

int cm_OtherBuilding(AICHAR *a, AICHAR *b) { return a->bld != b->bld; }

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4ceb70): the game record the object c stands for (its owner) */

void *cm_ObjectOwner(D3OBJECT *c) { return c->owner; }

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4d0cd0): the first free (-1) netId slot of the 16 of a fight party's defenders (G28REC.fight), else -1 */

int cm_FreeNetIdSlot(int *a) {
  int i;

  for (i = 0; i < 16; i++) {
    if (a[i] == -1)
      return i;
  }
  return -1;
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4d0f80): the object walk's callback: an object of kind 3 gets its mask (D3OBJECT.mask) cleared; returns 1 */

char cm_ClearKind3MaskCB(D3OBJECT *o) {
  if (o->kind == 3)
    o->mask = 0;
  return 1;
}

/* removed by /OPT:REF, reinstated from src/cmfight.c (the exe's 0x4d4050): the fight role of a building kind (first byte of its 0x24d-byte record): 0x13 -> 0, 0x10 -> 1, 4 -> 2, else 0 */

int cm_FightRole(AIBLD *b) {
  AIBTYPE *t = &ai_BTypesPtr[b->type];

  if (t->kind == gt_STADTWACHE)
    return 0;
  if (t->kind == gt_RAEUBERLAGER)
    return 1;
  return t->kind == gt_DIEBESGILDE ? 2 : 0;
}

