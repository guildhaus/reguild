/* gs.c (server.dll) -- the server's trimmed view of src/gs.c: only the functions and data server.dll
   holds of the file, in src/gs.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/gs.c, which describes the file; the address comments here carry the server's addresses only. */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "gv.h"
#include "grave.h"
#include "gs.h"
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


int ai_NextCrimeId = 0; /* server:0x10031ff8 */


/* the worth each rank needs (src/gs.c's table, the exe's 0x5ee0f8): the image's .rdata holds the exe's ten values
   at server:0x10024800, after grave's literals (and the doubles 0.5 / 1.0 at 0x100247f0, whose object is not known)
   and before hmt's 210.0f; no surviving server code reads it (gv_CheckRankUp and hmt's council founders, its readers
   in the exe, are not in the DLL) */
const int gv_RankWorth[10] = {
    0,       160000,  320000,   640000,  1600000, 3200000,
    6400000, 8000000, 16000000, 32000000}; /* server:0x10024800 */

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 24). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (24 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int gv_CrimeGoodBldSum(void) {
  return gm_GoodBld[356] + gm_GoodBld[357] + gm_GoodBld[358] + gm_GoodBld[359] + gm_GoodBld[360] +
         gm_GoodBld[361] + gm_GoodBld[362] + gm_GoodBld[363] + gm_GoodBld[364] + gm_GoodBld[365] +
         gm_GoodBld[366] + gm_GoodBld[367] + gm_GoodBld[368] + gm_GoodBld[369] + gm_GoodBld[370] +
         gm_GoodBld[371] + gm_GoodBld[372] + gm_GoodBld[373] + gm_GoodBld[374] + gm_GoodBld[375] +
         gm_GoodBld[376] + gm_GoodBld[377] + gm_GoodBld[378] + gm_GoodBld[379];
}
