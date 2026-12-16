/* ahm.c (server.dll) -- the server's trimmed view of src/ahm.c: only the functions and data server.dll
   holds of the file, in src/ahm.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/ahm.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ahm.h"
#include "ai_char.h"
#include "f3gm.h"
#include "net.h"
#include "vfs.h"
#include "he.h"
#include "ls.h"
#include "main.h"
#include "mem.h"
#include "tr.h"


/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4eaa50): the character the alchemist object p (building kind 0x1e) belongs to: the character with the id of the record at +0x65; 0 when p is another kind or has no record */
AICHAR *ahm_OwnerChar(AIBLD *p) {
  AIBLD *o = p;

  if (ai_BTypesPtr[o->type].kind == gt_DOMIZIL && o->ahm != 0)
    return gm_FindChar(o->ahm->id);
  return 0;
}

/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4eaa90): the number of the places in use (the six AHMSLOT at +0xc of the record) of the object of the character c (0x4eaad0), 0 when it has none */

int ahm_UsedSlots(AICHAR *c) {
  int n, i;
  AHMSLOT *p;

  if (ahm_HasRecord(c) == 0)
    return 0;
  n = 0;
  p = c->bld->ahm->slots;
  for (i = 6; i != 0; i--) {
    if (p->id != 0)
      n++;
    p++;
  }
  return n;
}

/* server:0x1000b080, 1 when the character c (flag 4 of +0x1cc) has an object (+0x16c) of the building kind 0x1e with a record at +0x65 */

int ahm_HasRecord(AICHAR *c) {
  AICHAR *ch = c;

  if ((ch->flags1cc & 4) != 0 && ch->bld != 0) {
    if (ai_BTypesPtr[ch->bld->type].kind == gt_DOMIZIL)
      return ch->bld->ahm != 0;
    return 0;
  }
  return 0;
}
/* removed by /OPT:REF: the image defines 252.0f at server:0x100246c8, after ai's literal pool (ai_GrowNeeds' 0.0 at
   0x100246c0) and before ahm_Share's 1 / 252 (0x100246cc): an object between ai and ahm_net emitted it first (ahm_net's
   ahm_SetShare emits it after its 0.5f .. 7.0f), and no function of the exe's ai.c or ahm.c does with literals the
   image holds. The share scale 252 is the alchemist's (ahm_Share / ahm_SetShare): a function of ahm before ahm_Share.
   Name and body are ours, the minimum the evidence asks for (a share 0 .. 1 as its byte) */

float ahm_ShareToByte(float v) { return v * 252.0f; }
/* removed by /OPT:REF (no server code calls it): src/ahm.c's ahm_Share (the exe's 0x4eab20), the share (byte /
   252) number i (0 .. 3) of the record of the character c's object (+8 .. +0xb); -1.0 when it has none. The image
   defines 0.003968254f (= 1 / 252) at server:0x100246cc, before ahm_net's literals (0.5f at 0x100246d0 ..), while
   ahm_net's ahm_CreateAlchemist, its only surviving user, emits it after 0.5f: an earlier object defined it, and the
   exe's only function of ai / ahm that emits it with no literal the image lacks is this one (-1.0f is defined at
   0x10024330). Not explained by it: 252.0f (0x100246c8) before it, which ahm_net's ahm_SetShare emits last */

float ahm_Share(AICHAR *c, int i) {
  if (ahm_HasRecord(c) != 0) {
    if (i == 0)
      return (float)(c)->bld->ahm->share[0] * 0.003968254f;
    if (i == 1)
      return (float)(c)->bld->ahm->share[1] * 0.003968254f;
    if (i == 2)
      return (float)(c)->bld->ahm->share[2] * 0.003968254f;
    if (i == 3)
      return (float)(c)->bld->ahm->share[3] * 0.003968254f;
  }
  return -1.0f;
}

/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4eabd0): the place of c's record with the id (a forwarding function to 0x4eabe0) */

AHMSLOT *ahm_SlotOf(AICHAR *c, int id) { return ahm_FindSlot(c, id); }

/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4eabe0): the place of the record of the character c with the good id; 0 when there is none */

AHMSLOT *ahm_FindSlot(AICHAR *c, int id) {
  int i;

  if (ahm_HasRecord(c) != 0) {
    for (i = 0; i < 6; i++) {
      if (c->bld->ahm->slots[i].id == id)
        return c->bld->ahm->slots + i;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4eb130): the factor of the place with the good id of the character c: 1.0 + share 1 * the value of the place; 1.0 when it has no place */

float ahm_PlaceFactor(AICHAR *c, int id) {
  AHMSLOT *slot;

  slot = ahm_FindSlot(c, id);
  if (ahm_HasRecord(c) == 0)
    return 1.0f;
  if (slot == 0)
    return 1.0f;
  return ahm_Share(c, 1) * slot->v + 1.0f;
}

/* removed by /OPT:REF, reinstated from src/ahm.c (the exe's 0x4ebf50): the object id of the name without its "ob_" prefix (0x4fe900; the tail call) */

int ahm_ObjectId(char *name) { return gm_FindObjectProto(name + 3); }

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 25). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (25 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int ahm_GoodBldSum(void) {
  return gm_GoodBld[331] + gm_GoodBld[332] + gm_GoodBld[333] + gm_GoodBld[334] + gm_GoodBld[335] +
         gm_GoodBld[336] + gm_GoodBld[337] + gm_GoodBld[338] + gm_GoodBld[339] + gm_GoodBld[340] +
         gm_GoodBld[341] + gm_GoodBld[342] + gm_GoodBld[343] + gm_GoodBld[344] + gm_GoodBld[345] +
         gm_GoodBld[346] + gm_GoodBld[347] + gm_GoodBld[348] + gm_GoodBld[349] + gm_GoodBld[350] +
         gm_GoodBld[351] + gm_GoodBld[352] + gm_GoodBld[353] + gm_GoodBld[354] + gm_GoodBld[355];
}
