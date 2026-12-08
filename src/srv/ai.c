/* ai.c (server.dll) -- the server's trimmed view of src/ai.c: only the functions and data server.dll
   holds of the file, in src/ai.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/ai.c, which describes the file; the address comments here carry the server's addresses only. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "txt_views.h"

#include "net.h"
#include "ai.h"
#include "data_views.h"
#include "d3_types.h"
#include "am_types.h" /* AIACT */
#include "ahm.h"
#include "am.h"
#include "anm.h"
#include "cm.h"
#include "f3gm.h"
#include "f3init.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "ls.h"
#include "rd.h"
#include "d3_fl.h" /* D3FLMAP: a scene's terrain map */
#include "sv.h"
#include "tr.h"
#include "mission.h"
#include "sv_t.h"
#include "lc.h"
#include "ch.h"
#include "lcmap.h" /* the town map unit split from lc (ai_KindMaskTable); ai calls five of its functions */
#include "menu.h"  /* gm_AddTime, gm_MinutesBetween, gm_PlayerRecord, cm_SendRelations, txt_Format .. */
#include "f3snd.h" /* ai_PlayerBuilding, ai_MarketBuilding, ai_FallbackBuilding, util_RandomF */
#include "mem.h"


/* server:0x1000b030, resets the job state of a working character (kinds 1 / 2 with a job): clears the 16 bytes
   at 0x1b4 (the flags, budget, product and target) and sets the job flag bit 0 */

void ai_ResetJob(AICHAR *c) {
  unsigned int *f;

  if ((c->kind == 1 || c->kind == 2) && c->jobId) {
    memset(&c->flags1b4, 0, 16);
    c->target = -1;
    c->flags1b4 |= 1;
  }
}


AIUPDATE ai_UpdateInfo;     /* server:0x101db160, the per-frame character update cycle */
/* src/ai.c's plain .data (1.0f and 0.5f), between amt's literal and ahm_net's in the image: ai's object holds them;
   no surviving instruction of server.dll reads them (src/ai.c's per-frame loop 0x47e560 writes them; the DLL has not got it) */
float ai_DifficultyValue = 1.0f; /* server:0x100282ec */
float ai_DifficultyScale = 0.5f; /* server:0x100282f0 */


