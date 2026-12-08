/* gv.c (server.dll) -- the server's trimmed view of src/gv.c: only the functions and data server.dll
   holds of the file, in src/gv.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/gv.c, which describes the file; the address comments here carry the server's addresses only. */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "am.h" /* the decision callbacks ai_Decide* of gv_Decisions (AIDEC.fn) */
#include "d3_types.h" /* D3COLOR, for d3_tools.h */
#include "d3_tools.h"
#include "data_views.h"


/* full rebuild: the symbols whose original addresses the code above spells literally */
#include "amt_types.h"
#include "ls.h"
#include "ahm.h"
#include "ai.h"
#include "amt.h"
#include "anm.h"
#include "cm.h"
#include "d3_snd.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "main.h"
#include "mem.h"
#include "sblib.h"
#include "sv.h"
#include "tr.h"
#include "mission.h"
#include "lc.h"
#include "vfs.h"
#include "d3_interface.h"
#include "d3_pose.h"
#include "d3_engine.h"
#include "menu.h"
#include "net.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */


/* server:0x1000b8c0, picks a free avatar record (byte +0xf2 = 0) starting at a random one of the 32 (cyclic), marks it used (+0xf2 = 1) after setting the 14 floats at +0x30, +0x3c .. to the floats before them (+0x2c ..)
   times 0.001, and returns it; 0 when all are in use */

GVAVATAR *gv_AllocAvatar(void) {
  unsigned i;
  int n;
  int j;

  i = util_Random(0x20);
  n = 0x20;
  do {
    if (gv_Avatars[i].used == 0) {
      for (j = 0; j < 0xe; j++)
        gv_Avatars[i].mood[j][1] = (float)(gv_Avatars[i].mood[j][0] * 0.001);
      gv_Avatars[i].used = 1;
      return &gv_Avatars[i];
    }
    n--;
    i = (i + 1) & 0x1f;
  } while (n != 0);
  return 0;
}


