/* cmfight.c (server.dll) -- the server's trimmed view of src/cmfight.c: only the functions and data server.dll
   holds of the file, in src/cmfight.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/cmfight.c, which describes the file; the address comments here carry the server's addresses only. */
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
    { 0x154, 120, 5, 20, 0, 1, 4, 1, 0, 80.0f, 2, "kampf/stich", TXT_K_EINHEITEN, 0 },
    { 0x156, 95, 10, 15, 0, 1, 4, 1, 0, 80.0f, 5, "kampf/streich", TXT_K_EINHEITEN + 1, 0 },
    { 0x158, 80, 20, 40, 0, 1, 4, 1, 0, 80.0f, 10, "kampf/hieb", TXT_K_EINHEITEN + 2, 0 },
    { 0x172, 110, 5, 10, 0, 1, 5, 0, 0, 80.0f, 10, "kampf/stich", TXT_K_EINHEITEN + 3, 0 },
    { 0x16e, 100, 5, 10, 0, 1, 5, 0, 0, 80.0f, 10, "kampf/stich", TXT_K_EINHEITEN + 4, 0 },
    { 0x174, 100, 0, 30, 1, 2, 6, 0, 0, 200.0f, 2, "kampf/werfen", TXT_K_EINHEITEN + 5, 2 },
    { 0x176, 90, 0, 30, 1, 1, 6, 0, 0, 200.0f, 2, "kampf/werfen", TXT_K_EINHEITEN + 6, 2 },
    { 0x15e, 60, 5, 20, 1, 1, 3, 0, 0, 400.0f, 5, "kampf/schiessen_pistole", TXT_K_EINHEITEN + 7, 1 },
    { 0x160, 70, 10, 30, 1, 1, 3, 0, 0, 600.0f, 5, "kampf/schiessen_armbrust", TXT_K_EINHEITEN + 8, 1 },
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


