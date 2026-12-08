/* ai.c (server.dll) -- the server's trimmed view of src/ai.c: only the functions and data server.dll
   holds of the file, in src/ai.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/ai.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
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


/* removed by /OPT:REF, reinstated from src/ai.c (the exe's 0x47da80): updates the needs of every character in use */

void ai_UpdateNeeds(void) {
  AICHAR *c;

  c = ai_Chars;
  do {
    if (c->id != 0xffff)
      ai_GrowNeeds(c);
    c++;
  } while ((int)c < (int)(ai_Chars + 768));
}

/* removed by /OPT:REF (no server code calls it). The image proves ai's literal pool: right after amt's named
   constants (amt_Pay ends at server:0x100246a8) and before ahm_net's literals the .rdata holds 1000.0f
   (0x100246a8), then the doubles 2.0 (0x100246b0), 1000.0 (0x100246b8) and 0.0 (0x100246c0): src/ai.c's
   ai_GrowNeeds (the exe's 0x47dab0) emits 50.0f, 1000.0f, 2.0, 0.002, 1000.0, 0.0 in this order, no other function
   of the exe's ai.c or amt.c emits any of the four, and the image holds neither 0.002 nor 50.0f (nor 0.001,
   0.001f or 0.002f) anywhere. So the server's ai.c held an earlier ai_GrowNeeds: the exe's, but the selected need's
   weight without a literal factor on the satiety need and the reduction of a saturated need without 50.0f.
   Ours: those two expressions (the weight reads the satiety need's own rate, mood[13][1]; the reduction stores
   950.0f, which VC6 writes as an immediate and which equals the exe's *p - 50 for the clamped *p == 1000) */

void ai_GrowNeeds(AICHAR *c) {
  float *p;
  union {
    float f;
    int i;
  } best;
  int i, bi;

  c->mood[13][2] = min(max(0.0, (c->mood[13][0] + c->mood[13][2]) -
                                    c->mood[13][1] * c->mood[13][2]),
                       1000.0);
  best.f = 0.0;
  bi = best.i;
  for (i = 0; i < 13; i++) {
    if (i != c->sel) {
      if (i == 1)
        c->mood[1][2] = 0;
      else if (i == 0) {
        if (c->money <= 6)
          goto grow;
        c->mood[0][2] = 0;
      } else if (i == 2) {
        if (c->bld2 == 0 && c->kind != 3)
          goto grow;
        c->mood[2][2] = 0;
      } else if (i == 3) {
        c->mood[3][2] =
            min(max(0.0, ((c->mood[3][0]) * c->mood3Rate + c->mood[3][2]) -
                             c->mood[3][1] * c->mood[3][2]),
                1000.0);
      } else {
      grow:
        p = &c->mood[i][2];
        *p = min(max(0.0, (c->mood[i][0] + *p) - c->mood[i][1] * *p), 1000.0);
      }
    }
    if (i == c->sel) {
      if ((2.0 - c->mood[13][2] * c->mood[13][1]) * c->mood[i][2] >= best.f) {
        bi = i;
        best.f = (2.0 - c->mood[13][2] * c->mood[13][1]) * c->mood[i][2];
      }
    } else if (c->mood[i][2] >= best.f) {
      best.f = c->mood[i][2];
      bi = i;
    }
  }
  if (bi != c->sel) {
    p = &c->mood[c->sel][2];
    if (*p >= 1000.0f)
      *p = 950.0f;
    c->sel = (unsigned char)bi;
    c->mood[13][2] = 0;
  }
}

/* removed by /OPT:REF, reinstated from src/ai.c (the exe's 0x47dd70): a character kind that works for a master (2..5) */

int ai_WorksForMaster(AICHAR *c) {
  char k;

  k = c->kind;
  if (k != 2 && k != 5 && k != 4 && k != 3)
    return 0;
  return 1;
}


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

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 147). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (147 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int ai_GoodBldSum(void) {
  return gm_GoodBld[0] + gm_GoodBld[1] + gm_GoodBld[2] + gm_GoodBld[3] + gm_GoodBld[4] + gm_GoodBld[5] +
         gm_GoodBld[6] + gm_GoodBld[7] + gm_GoodBld[8] + gm_GoodBld[9] + gm_GoodBld[10] + gm_GoodBld[11] +
         gm_GoodBld[12] + gm_GoodBld[13] + gm_GoodBld[14] + gm_GoodBld[15] + gm_GoodBld[16] + gm_GoodBld[17] +
         gm_GoodBld[18] + gm_GoodBld[19] + gm_GoodBld[20] + gm_GoodBld[21] + gm_GoodBld[22] + gm_GoodBld[23] +
         gm_GoodBld[24] + gm_GoodBld[25] + gm_GoodBld[26] + gm_GoodBld[27] + gm_GoodBld[28] + gm_GoodBld[29] +
         gm_GoodBld[30] + gm_GoodBld[31] + gm_GoodBld[32] + gm_GoodBld[33] + gm_GoodBld[34] + gm_GoodBld[35] +
         gm_GoodBld[36] + gm_GoodBld[37] + gm_GoodBld[38] + gm_GoodBld[39] + gm_GoodBld[40] + gm_GoodBld[41] +
         gm_GoodBld[42] + gm_GoodBld[43] + gm_GoodBld[44] + gm_GoodBld[45] + gm_GoodBld[46] + gm_GoodBld[47] +
         gm_GoodBld[48] + gm_GoodBld[49] + gm_GoodBld[50] + gm_GoodBld[51] + gm_GoodBld[52] + gm_GoodBld[53] +
         gm_GoodBld[54] + gm_GoodBld[55] + gm_GoodBld[56] + gm_GoodBld[57] + gm_GoodBld[58] + gm_GoodBld[59] +
         gm_GoodBld[60] + gm_GoodBld[61] + gm_GoodBld[62] + gm_GoodBld[63] + gm_GoodBld[64] + gm_GoodBld[65] +
         gm_GoodBld[66] + gm_GoodBld[67] + gm_GoodBld[68] + gm_GoodBld[69] + gm_GoodBld[70] + gm_GoodBld[71] +
         gm_GoodBld[72] + gm_GoodBld[73] + gm_GoodBld[74] + gm_GoodBld[75] + gm_GoodBld[76] + gm_GoodBld[77] +
         gm_GoodBld[78] + gm_GoodBld[79] + gm_GoodBld[80] + gm_GoodBld[81] + gm_GoodBld[82] + gm_GoodBld[83] +
         gm_GoodBld[84] + gm_GoodBld[85] + gm_GoodBld[86] + gm_GoodBld[87] + gm_GoodBld[88] + gm_GoodBld[89] +
         gm_GoodBld[90] + gm_GoodBld[91] + gm_GoodBld[92] + gm_GoodBld[93] + gm_GoodBld[94] + gm_GoodBld[95] +
         gm_GoodBld[96] + gm_GoodBld[97] + gm_GoodBld[98] + gm_GoodBld[99] + gm_GoodBld[100] + gm_GoodBld[101] +
         gm_GoodBld[102] + gm_GoodBld[103] + gm_GoodBld[104] + gm_GoodBld[105] + gm_GoodBld[106] +
         gm_GoodBld[107] + gm_GoodBld[108] + gm_GoodBld[109] + gm_GoodBld[110] + gm_GoodBld[111] +
         gm_GoodBld[112] + gm_GoodBld[113] + gm_GoodBld[114] + gm_GoodBld[115] + gm_GoodBld[116] +
         gm_GoodBld[117] + gm_GoodBld[118] + gm_GoodBld[119] + gm_GoodBld[120] + gm_GoodBld[121] +
         gm_GoodBld[122] + gm_GoodBld[123] + gm_GoodBld[124] + gm_GoodBld[125] + gm_GoodBld[126] +
         gm_GoodBld[127] + gm_GoodBld[128] + gm_GoodBld[129] + gm_GoodBld[130] + gm_GoodBld[131] +
         gm_GoodBld[132] + gm_GoodBld[133] + gm_GoodBld[134] + gm_GoodBld[135] + gm_GoodBld[136] +
         gm_GoodBld[137] + gm_GoodBld[138] + gm_GoodBld[139] + gm_GoodBld[140] + gm_GoodBld[141] +
         gm_GoodBld[142] + gm_GoodBld[143] + gm_GoodBld[144] + gm_GoodBld[145] + gm_GoodBld[146];
}
