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
