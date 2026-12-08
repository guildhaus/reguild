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


