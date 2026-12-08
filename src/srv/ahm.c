/* ahm.c (server.dll) -- the server's trimmed view of src/ahm.c: only the functions and data server.dll
   holds of the file, in src/ahm.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/ahm.c, which describes the file; the address comments here carry the server's addresses only. */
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


/* server:0x1000b080, 1 when the character c (flag 4 of +0x1cc) has an object (+0x16c) of the building kind 0x1e with a record at +0x65 */

int ahm_HasRecord(AICHAR *c) {
  AICHAR *ch = c;

  if ((ch->flags1cc & 4) != 0 && ch->bld != 0) {
    if (ai_BTypesPtr[ch->bld->type].kind == 0x1e)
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
