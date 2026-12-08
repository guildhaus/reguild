/* gv.c (server.dll) -- the server's trimmed view of src/gv.c: only the functions and data server.dll
   holds of the file, in src/gv.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/gv.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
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

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4ed1e0): writes the avatar table to the file f: the count 0x20, then per record the id (+0) and the used byte (+0xf2); 1 when all was written */

int gv_WriteAvatars(struct VFSFILE *f) {
  unsigned n, i;

  n = 0x20;
  if (f == 0)
    return 0;
  if (vfs_fwrite(&n, 4, 1, f) == 0)
    return 0;
  for (i = 0; i < n; i++) {
    if (vfs_fwrite(&gv_Avatars[i].id, 4, 1, f) == 0)
      return 0;
    if (vfs_fwrite(&gv_Avatars[i].used, 1, 1, f) == 0)
      return 0;
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4ed270): reads the avatar table of 0x4ed1e0 from the file f: the used bytes are first all 0xff, then each saved (id, used) pair sets the record of that id; an unknown id and a record without a pair
   are reported (0x5de652, "Avatar >%s< not found in savegame, initializing to >unused<") and the count must be 0x20 ("Inconsisten Avatar count"); 1 when all was read. The reports are only
   formatted into a local buffer, never shown. */

int gv_ReadAvatars(struct VFSFILE *f) {
  unsigned n, i, j;
  unsigned id;
  unsigned char used;
  char buf[256];

  if (f == 0)
    return 0;
  if (ls_Read(&n, 4, 1, f) == 0)
    return 0;
  if (n != 0x20)
    sprintf(buf, "Inconsisten Avatar count: <Expected: %i> <Found: %i>", 0x20,
            n);
  for (i = 0; i < 0x20; i++)
    gv_Avatars[i].used = 0xff;
  for (i = 0; i < n; i++) {
    if (ls_Read(&id, 4, 1, f) == 0)
      return 0;
    if (ls_Read(&used, 1, 1, f) == 0)
      return 0;
    for (j = 0; j < 0x20; j++) {
      if (gv_Avatars[j].id == id) {
        gv_Avatars[j].used = used;
        goto next;
      }
    }
    {
      char name[5] = {0};

      name[3] = (char)id;
      name[2] = (char)(id >> 8);
      name[4] = 0;
      name[1] = (char)(id >> 16);
      name[0] = (char)(id >> 24);
      sprintf(buf,
              "Avatar >%s< not found in savegame, initializing to >unused<",
              name);
    }
  next:;
  }
  for (i = 0; i < 0x20; i++) {
    if (gv_Avatars[i].used == 0xff) {
      sprintf(buf,
              "Avatar >%s< not found in savegame, initializing to >unused<",
              gv_Avatars[i].name);
      gv_Avatars[i].used = 0;
    }
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4eded0): the effect slot (gv_Effects) whose id (+0) is id, 0 when none; -1 never matches */

GVEFFECT *gv_FindEffect(int id) {
  int *p;
  int i;

  if (id != -1) {
    i = 0;
    p = (int *)gv_Effects;
    do {
      if (*p == id)
        return &gv_Effects[i];
      p += 0x5c;
      i++;
    } while ((intptr_t)p < (intptr_t)&gv_Effects[8]);
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4edf10): releases the effect slot of the id: marks it (flags 4) and frees it (id -1, flags 0) unless one of its 3
   parts is still in use (part flags 2) */

void gv_ReleaseEffect(int id) {
  int i, n;

  if (id != -1) {
    for (i = 0; i < 8; i++) {
      if (gv_Effects[i].id == id)
        goto found;
    }
    return;
  found:
    gv_Effects[i].flags |= 4;
    for (n = 0; n < 3; n++) {
      if ((gv_Effects[i].parts[n].state & 2) != 0)
        return;
    }
    gv_Effects[i].id = -1;
    gv_Effects[i].flags = 0;
  }
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4eeaa0): reserves the effect slot of the id: 1 when it has one already or a free one (id -1) is found (the first free one is taken);
   0 for id -1. The original tests first >= -1, so with no free slot it writes the id before slot 0 and returns 1 as well; the slots
   are walked as ints compared signed (the original's jl) */

int gv_ReserveEffect(int id) {
  int *p;
  int first, i;

  first = -1;
  if (id != -1) {
    i = 0;
    p = (int *)gv_Effects;
    do {
      if (*p == -1) {
        if (first == -1)
          first = i;
      } else if (*p == id)
        return 1;
      p += 0x5c;
      i++;
    } while ((intptr_t)p < (intptr_t)&gv_Effects[8]);
    if (first >= -1) {
      p = (int *)gv_Effects;
      p[first * 0x5c] = id;
      return 1;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4eeb00): stops the effect slot of the id (a server message, cm.c): sets its flags to 4 (to be released) and frees it (id -1,
   flags 0) when none of its 3 parts is active (state 0); 1 when the slot exists, 0 otherwise */

int gv_StopEffect(int id) {
  int i, n;

  if (id != -1) {
    for (i = 0; i < 8; i++) {
      if (gv_Effects[i].id == id)
        goto found;
    }
  }
  return 0;
found:
  gv_Effects[i].flags = 4;
  for (n = 0; n < 3; n++) {
    if (gv_Effects[i].parts[n].state != 0)
      return 1;
  }
  gv_Effects[i].id = -1;
  gv_Effects[i].flags = 0;
  return 1;
}

/* removed by /OPT:REF, reinstated from src/gv.c (the exe's 0x4eedd0): the effect slot of the id or 0 */

GVEFFECT *gv_GetEffect(int id) {
  GVEFFECT *p;
  int i;

  i = 0;
  p = gv_Effects;
  do {
    if (p->id == id)
      return &gv_Effects[i];
    p++;
    i++;
  } while ((intptr_t)p < (intptr_t)&gv_Effects[8]);
  return 0;
}


/* the cannon kinds' balls (src/gv.c's table, the exe's 0x5edfe0): the image's .rdata holds its 0x3c bytes at
   server:0x100246f8, the exe's values, between the double 0.001 (0x100246f0) and the literal 0.25f (0x10024734);
   nothing of the server reads it (am.c / sv_t.c, its readers in the exe, are not in the DLL) */
const G9BALL ai_CannonBalls[5] = {
    {2000.0f, 3000.0f, 0.0599999987f},
    {2450.0f, 3850.0f, 0.0649999976f},
    {3600.0f, 5950.0f, 0.075000003f},
    {4200.0f, 7200.0f, 0.0799999982f},
    {4800.0f, 8600.0f, 0.0850000009f}}; /* server:0x100246f8 */
GVAVATAR gv_Avatars[0x20] = {
    {0x6d56656e,
     "Maven",
     "of Reading",
     {64, 32, 96, 96, 64},
     {0},
     {{2.6f, 0.0026f, 920.0f},
      {2.4f, 0.0024f, 890.0f},
      {2.1f, 0.0021f, 880.0f},
      {2.5f, 0.0025f, 903.0f},
      {2.65f, 0.0026500002f, 910.0f},
      {2.7f, 0.0027f, 920.0f},
      {2.65f, 0.0026500002f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.75f, 0.00275f, 905.0f},
      {2.35f, 0.00235f, 880.0f},
      {2.75f, 0.00275f, 912.0f},
      {2.55f, 0.0025499999f, 900.0f},
      {2.75f, 0.00275f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     3,
     0,
     1,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x6e524147,
     "Rangaroek",
     "Lhutien",
     {84, 10, 96, 64, 84},
     {0},
     {{2.7f, 0.0027f, 920.0f},
      {2.4f, 0.0024f, 890.0f},
      {2.1f, 0.0021f, 880.0f},
      {2.5f, 0.0025f, 903.0f},
      {2.65f, 0.0026500002f, 910.0f},
      {2.7f, 0.0027f, 920.0f},
      {2.35f, 0.00235f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.75f, 0.00275f, 905.0f},
      {2.4f, 0.0024f, 880.0f},
      {2.7f, 0.0027f, 912.0f},
      {2.6f, 0.0026f, 900.0f},
      {2.6f, 0.0026f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     41,
     0,
     1,
     {122, 105, 103, 101, 117, 110, 101, 114, 95, 77, 65, 78, 78, 0,
      0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  -1, -1},
     0},
    {0x73574e65,
     "Swine",
     "von Severing",
     {64, 128, 64, 32, 64},
     {0},
     {{2.6f, 0.0026f, 920.0f},
      {2.4f, 0.0026f, 890.0f},
      {2.1f, 0.0026f, 880.0f},
      {2.5f, 0.0026f, 903.0f},
      {2.65f, 0.0026f, 910.0f},
      {2.7f, 0.0026f, 920.0f},
      {2.65f, 0.0026f, 890.0f},
      {2.8f, 0.0026f, 915.0f},
      {2.75f, 0.0026f, 905.0f},
      {2.35f, 0.0026f, 880.0f},
      {2.75f, 0.0026f, 912.0f},
      {2.55f, 0.0026f, 900.0f},
      {2.75f, 0.0026f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     58,
     0,
     1,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x4445585f,
     "Dex",
     "Loomer",
     {128, 25, 64, 48, 40},
     {0},
     {{2.6f, 0.0026f, 920.0f},
      {2.4f, 0.0026f, 890.0f},
      {2.1f, 0.0026f, 880.0f},
      {2.5f, 0.0026f, 903.0f},
      {2.65f, 0.0026f, 910.0f},
      {2.7f, 0.0026f, 920.0f},
      {2.65f, 0.0026f, 890.0f},
      {2.8f, 0.0026f, 915.0f},
      {2.75f, 0.0026f, 905.0f},
      {2.35f, 0.0026f, 880.0f},
      {2.75f, 0.0026f, 912.0f},
      {2.55f, 0.0026f, 900.0f},
      {2.75f, 0.0026f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     7,
     0,
     1,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x5f4d4154,
     "Matti",
     "der Heilige",
     {32, 0, 64, 32, 128},
     {0},
     {{2.6f, 0.0026f, 920.0f},
      {2.4f, 0.0026f, 890.0f},
      {2.1f, 0.0026f, 880.0f},
      {2.5f, 0.0026f, 903.0f},
      {2.65f, 0.0026f, 910.0f},
      {2.7f, 0.0026f, 920.0f},
      {2.65f, 0.0026f, 890.0f},
      {2.8f, 0.0026f, 915.0f},
      {2.75f, 0.0026f, 905.0f},
      {2.35f, 0.0026f, 880.0f},
      {2.75f, 0.0026f, 912.0f},
      {2.55f, 0.0026f, 900.0f},
      {2.75f, 0.0026f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     14,
     0,
     1,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x2a564943,
     "Vic",
     "Frag",
     {64, 64, 128, 32, 64},
     {0},
     {{2.6f, 0.0026f, 920.0f},
      {2.4f, 0.0026f, 890.0f},
      {2.1f, 0.0026f, 880.0f},
      {2.5f, 0.0026f, 903.0f},
      {2.65f, 0.0026f, 910.0f},
      {2.7f, 0.0026f, 920.0f},
      {2.65f, 0.0026f, 890.0f},
      {2.8f, 0.0026f, 915.0f},
      {2.75f, 0.0026f, 905.0f},
      {2.35f, 0.0026f, 880.0f},
      {2.75f, 0.0026f, 912.0f},
      {2.55f, 0.0026f, 900.0f},
      {2.75f, 0.0026f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     22,
     0,
     1,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x7354674d,
     "Francois de",
     "Saint-Germain",
     {21, 0, 84, 21, 126},
     {0},
     {{2.75f, 0.00275f, 920.0f},
      {2.1f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.3f, 0.0025f, 903.0f},
      {2.1f, 0.0026500002f, 910.0f},
      {2.5f, 0.0027f, 920.0f},
      {3.0f, 0.0026500002f, 890.0f},
      {3.0f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.2f, 0.00235f, 880.0f},
      {2.6f, 0.00275f, 912.0f},
      {2.8f, 0.0025499999f, 900.0f},
      {2.1f, 0.00275f, 920.0f},
      {21.5f, 0.0205f, 910.0f}},
     3,
     0,
     0,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x6d4c4d71,
     "Don Alfonso",
     "de Melmaque",
     {42, 0, 63, 84, 42},
     {0},
     {{2.35f, 0.00275f, 920.0f},
      {2.3f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {3.0f, 0.0025f, 903.0f},
      {2.3f, 0.0026500002f, 910.0f},
      {2.4f, 0.0027f, 920.0f},
      {2.6f, 0.0026500002f, 890.0f},
      {3.0f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.0f, 0.00235f, 880.0f},
      {2.8f, 0.00275f, 912.0f},
      {2.4f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {20.5f, 0.0205f, 910.0f}},
     3,
     0,
     0,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x76465242,
     "Walther",
     "von F\374rstenberg",
     {42, 0, 21, 84, 105},
     {0},
     {{2.6f, 0.00275f, 920.0f},
      {2.1f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.5f, 0.0025f, 903.0f},
      {2.1f, 0.0026500002f, 910.0f},
      {2.65f, 0.0027f, 920.0f},
      {2.8f, 0.0026500002f, 890.0f},
      {2.9f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.2f, 0.00235f, 880.0f},
      {2.7f, 0.00275f, 912.0f},
      {2.6f, 0.0025499999f, 900.0f},
      {2.6f, 0.00275f, 920.0f},
      {21.8f, 0.0205f, 910.0f}},
     3,
     0,
     0,
     {68, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,  0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x72655243,
     "Rowenna",
     "Eriksson",
     {63, 84, 21, 42, 42},
     {0},
     {{2.8f, 0.00275f, 920.0f},
      {2.7f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.5f, 0.0025f, 903.0f},
      {2.7f, 0.0026500002f, 910.0f},
      {2.85f, 0.0027f, 920.0f},
      {2.7f, 0.0026500002f, 890.0f},
      {2.4f, 0.0028f, 915.0f},
      {2.6f, 0.00275f, 905.0f},
      {2.3f, 0.00235f, 880.0f},
      {2.5f, 0.00275f, 912.0f},
      {2.5f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {20.2f, 0.0205f, 910.0f}},
     36,
     1,
     0,
     {90, 105, 103, 101, 117, 110, 101, 114, 105, 110, 95, 70, 82, 65,
      85, 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,  -1, -1},
     0},
    {0x676c6442,
     "Stefan",
     "Goldberg",
     {84, 84, 0, 42, 42},
     {0},
     {{2.45f, 0.00275f, 920.0f},
      {2.5f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.7f, 0.0025f, 903.0f},
      {2.5f, 0.0026500002f, 910.0f},
      {2.45f, 0.0027f, 920.0f},
      {2.55f, 0.0026500002f, 890.0f},
      {2.6f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.55f, 0.00235f, 880.0f},
      {2.35f, 0.00275f, 912.0f},
      {2.4f, 0.0025499999f, 900.0f},
      {2.15f, 0.00275f, 920.0f},
      {20.0f, 0.0205f, 910.0f}},
     61,
     0,
     0,
     {72, 97, 110, 100, 119, 101, 114, 107, 101, 114, 50, 95, 77, 65,
      78, 78, 0,   0,   0,   0,   0,   0,   0,   0,   0,  -1, -1},
     0},
    {0x41677043,
     "Boktorus",
     "Apagack",
     {0, 0, 126, 0, 126},
     {0},
     {{2.85f, 0.00275f, 920.0f},
      {2.3f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {3.0f, 0.0025f, 903.0f},
      {2.3f, 0.0026500002f, 910.0f},
      {2.95f, 0.0027f, 920.0f},
      {3.0f, 0.0026500002f, 890.0f},
      {3.0f, 0.0028f, 915.0f},
      {2.1f, 0.00275f, 905.0f},
      {2.0f, 0.00235f, 880.0f},
      {2.9f, 0.00275f, 912.0f},
      {2.4f, 0.0025499999f, 900.0f},
      {2.3f, 0.00275f, 920.0f},
      {22.0f, 0.0205f, 910.0f}},
     42,
     0,
     0,
     {114, 97, 101, 117, 98, 101, 114, 109, 101, 105, 115, 116, 101, 114,
      95,  83, 79,  76,  68, 65,  84,  0,   0,   0,   0,   -1,  -1},
     0},
    {0x77644c66,
     "Cathringin",
     "Widolf",
     {105, 63, 0, 42, 42},
     {0},
     {{2.35f, 0.00275f, 920.0f},
      {2.8f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.8f, 0.0026500002f, 910.0f},
      {2.35f, 0.0027f, 920.0f},
      {2.6f, 0.0026500002f, 890.0f},
      {2.1f, 0.0028f, 915.0f},
      {2.3f, 0.00275f, 905.0f},
      {2.3f, 0.00235f, 880.0f},
      {2.4f, 0.00275f, 912.0f},
      {2.4f, 0.0025499999f, 900.0f},
      {2.5f, 0.00275f, 920.0f},
      {21.6f, 0.0205f, 910.0f}},
     67,
     1,
     0,
     {72, 97, 110, 100, 119, 101, 114, 107, 101, 114, 105, 110, 51, 95,
      70, 82, 65,  85,  0,   0,   0,   0,   0,   0,   0,   -1,  -1},
     0},
    {0x734e4842,
     "Eginhard",
     "Eisenheber",
     {84, 63, 0, 21, 84},
     {0},
     {{2.55f, 0.00275f, 920.0f},
      {2.25f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.6f, 0.0025f, 903.0f},
      {2.25f, 0.0026500002f, 910.0f},
      {2.75f, 0.0027f, 920.0f},
      {2.7f, 0.0026500002f, 890.0f},
      {2.65f, 0.0028f, 915.0f},
      {2.45f, 0.00275f, 905.0f},
      {2.75f, 0.00235f, 880.0f},
      {2.25f, 0.00275f, 912.0f},
      {2.55f, 0.0025499999f, 900.0f},
      {2.3f, 0.00275f, 920.0f},
      {20.6f, 0.0205f, 910.0f}},
     67,
     0,
     1,
     {119, 105, 114, 116, 51, 95, 77, 65, 78, 78, 0, 0,  0, 0,
      0,   0,   0,   0,   0,  0,  0,  0,  0,  0,  0, -1, -1},
     0},
    {0x676c4467,
     "Getrud",
     "Goldgier",
     {84, 84, 63, 0, 21},
     {0},
     {{2.25f, 0.00275f, 920.0f},
      {2.7f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.7f, 0.0026500002f, 910.0f},
      {2.15f, 0.0027f, 920.0f},
      {2.55f, 0.0026500002f, 890.0f},
      {2.3f, 0.0028f, 915.0f},
      {2.25f, 0.00275f, 905.0f},
      {2.25f, 0.00235f, 880.0f},
      {2.65f, 0.00275f, 912.0f},
      {2.6f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {19.8f, 0.0205f, 910.0f}},
     72,
     1,
     0,
     {66, 117, 101, 114, 103, 101, 114, 105, 110, 51, 95, 70, 82, 65,
      85, 0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  -1, -1},
     0},
    {0x686c5654,
     "Marcus",
     "Helveticus",
     {84, 84, 21, 42, 21},
     {0},
     {{2.85f, 0.00275f, 920.0f},
      {2.7f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.7f, 0.0026500002f, 910.0f},
      {2.65f, 0.0027f, 920.0f},
      {2.45f, 0.0026500002f, 890.0f},
      {2.2f, 0.0028f, 915.0f},
      {2.65f, 0.00275f, 905.0f},
      {2.15f, 0.00235f, 880.0f},
      {2.85f, 0.00275f, 912.0f},
      {2.3f, 0.0025499999f, 900.0f},
      {2.6f, 0.00275f, 920.0f},
      {19.8f, 0.0205f, 910.0f}},
     20,
     0,
     0,
     {98, 117, 101, 114, 103, 101, 114, 50, 95, 77, 65, 78, 78, 0,
      0,  0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  -1, -1},
     0},
    {0x53666c73,
     "Darion",
     "Sturmfels",
     {0, 21, 42, 84, 105},
     {0},
     {{2.25f, 0.00275f, 920.0f},
      {2.2f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.4f, 0.0025f, 903.0f},
      {2.2f, 0.0026500002f, 910.0f},
      {2.45f, 0.0027f, 920.0f},
      {2.9f, 0.0026500002f, 890.0f},
      {3.0f, 0.0028f, 915.0f},
      {2.65f, 0.00275f, 905.0f},
      {2.7f, 0.00235f, 880.0f},
      {2.3f, 0.00275f, 912.0f},
      {2.3f, 0.0025499999f, 900.0f},
      {2.2f, 0.00275f, 920.0f},
      {20.25f, 0.0205f, 910.0f}},
     48,
     0,
     0,
     {98, 117, 101, 114, 103, 101, 114, 95, 77, 65, 78, 78, 0, 0,
      0,  0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  -1, -1},
     0},
    {0x7263684c,
     "Armand Jean",
     "de Richelieu",
     {42, 0, 84, 21, 105},
     {0},
     {{2.55f, 0.00275f, 920.0f},
      {2.8f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.7f, 0.0025f, 903.0f},
      {2.8f, 0.0026500002f, 910.0f},
      {2.45f, 0.0027f, 920.0f},
      {2.7f, 0.0026500002f, 890.0f},
      {2.95f, 0.0028f, 915.0f},
      {2.95f, 0.00275f, 905.0f},
      {2.25f, 0.00235f, 880.0f},
      {2.75f, 0.00275f, 912.0f},
      {2.25f, 0.0025499999f, 900.0f},
      {2.1f, 0.00275f, 920.0f},
      {21.45f, 0.0205f, 910.0f}},
     13,
     0,
     0,
     {97, 98, 116, 95, 75, 85, 84, 84, 69, 0, 0, 0,  0, 0,
      0,  0,  0,   0,  0,  0,  0,  0,  0,  0, 0, -1, -1},
     0},
    {0x5350476c,
     "Sascha",
     "Spiegel",
     {84, 0, 42, 42, 84},
     {0},
     {{2.25f, 0.00275f, 920.0f},
      {2.2f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.7f, 0.0025f, 903.0f},
      {2.2f, 0.0026500002f, 910.0f},
      {2.6f, 0.0027f, 920.0f},
      {2.6f, 0.0026500002f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.6f, 0.00235f, 880.0f},
      {2.3f, 0.00275f, 912.0f},
      {2.4f, 0.0025499999f, 900.0f},
      {2.3f, 0.00275f, 920.0f},
      {21.85f, 0.0205f, 910.0f}},
     27,
     0,
     0,
     {100, 105, 101, 98, 95, 77, 65, 78, 78, 50, 0, 0,  0, 0,
      0,   0,   0,   0,  0,  0,  0,  0,  0,  0,  0, -1, -1},
     0},
    {0x776c7453,
     "Sarif",
     "Weltenstein",
     {42, 105, 42, 0, 63},
     {0},
     {{2.55f, 0.00275f, 920.0f},
      {2.95f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.95f, 0.0026500002f, 910.0f},
      {2.2f, 0.0027f, 920.0f},
      {2.9f, 0.0026500002f, 890.0f},
      {2.6f, 0.0028f, 915.0f},
      {2.45f, 0.00275f, 905.0f},
      {2.2f, 0.00235f, 880.0f},
      {2.65f, 0.00275f, 912.0f},
      {2.1f, 0.0025499999f, 900.0f},
      {2.25f, 0.00275f, 920.0f},
      {21.35f, 0.0205f, 910.0f}},
     35,
     0,
     1,
     {80, 97, 116, 114, 105, 122, 105, 101, 114, 95, 77, 65, 78, 78,
      50, 0,  0,   0,   0,   0,   0,   0,   0,   0,  0,  -1, -1},
     0},
    {0x4c624c73,
     "Tirzah",
     "Liebenfels",
     {84, 105, 42, 0, 21},
     {0},
     {{2.85f, 0.00275f, 920.0f},
      {2.8f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.55f, 0.0025f, 903.0f},
      {2.8f, 0.0026500002f, 910.0f},
      {2.8f, 0.0027f, 920.0f},
      {2.55f, 0.0026500002f, 890.0f},
      {2.25f, 0.0028f, 915.0f},
      {2.65f, 0.00275f, 905.0f},
      {2.25f, 0.00235f, 880.0f},
      {2.55f, 0.00275f, 912.0f},
      {2.65f, 0.0025499999f, 900.0f},
      {2.3f, 0.00275f, 920.0f},
      {21.95f, 0.0205f, 910.0f}},
     71,
     1,
     1,
     {80, 97, 116, 114, 105, 122, 105, 101, 114, 105, 110, 95, 70, 82,
      65, 85, 0,   0,   0,   0,   0,   0,   0,   0,   0,   -1, -1},
     0},
    {0x6c517545,
     "Kagaine G. J.",
     "Laque",
     {84, 0, 42, 84, 63},
     {0},
     {{2.65f, 0.00275f, 920.0f},
      {2.4f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.6f, 0.0025f, 903.0f},
      {2.4f, 0.0026500002f, 910.0f},
      {2.9f, 0.0027f, 920.0f},
      {2.6f, 0.0026500002f, 890.0f},
      {2.4f, 0.0028f, 915.0f},
      {2.85f, 0.00275f, 905.0f},
      {2.3f, 0.00235f, 880.0f},
      {2.8f, 0.00275f, 912.0f},
      {2.6f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {21.25f, 0.0205f, 910.0f}},
     26,
     1,
     1,
     {66, 117, 101, 114, 103, 101, 114, 105, 110, 95, 70, 82, 65, 85,
      0,  0,   0,   0,   0,   0,   0,   0,   0,   0,  0,  -1, -1},
     0},
    {0x4d764c53,
     "Dorahn",
     "Mavelius",
     {84, 105, 0, 21, 42},
     {0},
     {{2.15f, 0.00275f, 920.0f},
      {2.6f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.4f, 0.0025f, 903.0f},
      {2.6f, 0.0026500002f, 910.0f},
      {2.3f, 0.0027f, 920.0f},
      {2.4f, 0.0026500002f, 890.0f},
      {2.45f, 0.0028f, 915.0f},
      {2.35f, 0.00275f, 905.0f},
      {2.3f, 0.00235f, 880.0f},
      {2.4f, 0.00275f, 912.0f},
      {2.3f, 0.0025499999f, 900.0f},
      {2.75f, 0.00275f, 920.0f},
      {21.25f, 0.0205f, 910.0f}},
     64,
     0,
     1,
     {72, 97, 110, 100, 119, 101, 114, 107, 101, 114, 95, 77, 65, 78,
      78, 0,  0,   0,   0,   0,   0,   0,   0,   0,   0,  -1, -1},
     0},
    {0x65537442,
     "Ferrando",
     "Esteban",
     {42, 21, 105, 0, 84},
     {0},
     {{2.55f, 0.00275f, 920.0f},
      {2.2f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.75f, 0.0025f, 903.0f},
      {2.2f, 0.0026500002f, 910.0f},
      {2.9f, 0.0027f, 920.0f},
      {2.25f, 0.0026500002f, 890.0f},
      {2.95f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.5f, 0.00235f, 880.0f},
      {2.5f, 0.00275f, 912.0f},
      {2.85f, 0.0025499999f, 900.0f},
      {2.1f, 0.00275f, 920.0f},
      {20.85f, 0.0205f, 910.0f}},
     1,
     0,
     1,
     {100, 105, 101, 98, 52, 95, 75, 85, 84, 84, 69, 0,  0, 0,
      0,   0,   0,   0,  0,  0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x62524e6c,
     "Friedrich",
     "Bernoulli",
     {105, 21, 21, 0, 126},
     {0},
     {{2.85f, 0.00275f, 920.0f},
      {2.1f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.4f, 0.0025f, 903.0f},
      {2.1f, 0.0026500002f, 910.0f},
      {2.3f, 0.0027f, 920.0f},
      {2.8f, 0.0026500002f, 890.0f},
      {3.0f, 0.0028f, 915.0f},
      {2.9f, 0.00275f, 905.0f},
      {2.5f, 0.00235f, 880.0f},
      {2.3f, 0.00275f, 912.0f},
      {2.6f, 0.0025499999f, 900.0f},
      {2.2f, 0.00275f, 920.0f},
      {21.65f, 0.0205f, 910.0f}},
     58,
     0,
     1,
     {80, 114, 105, 101, 115, 116, 101, 114, 95, 75, 85, 84, 84, 69,
      0,  0,   0,   0,   0,   0,   0,   0,   0,  0,  0,  -1, -1},
     0},
    {0x42726252,
     "Bernhart",
     "Bierbrauer",
     {63, 42, 42, 21, 84},
     {0},
     {{2.35f, 0.00275f, 920.0f},
      {2.3f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.3f, 0.0026500002f, 910.0f},
      {2.4f, 0.0027f, 920.0f},
      {2.7f, 0.0026500002f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.1f, 0.00235f, 880.0f},
      {2.8f, 0.00275f, 912.0f},
      {2.2f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {21.35f, 0.0205f, 910.0f}},
     8,
     0,
     0,
     {82, 97, 116, 115, 104, 101, 114, 114, 50, 95, 75, 85, 84, 84,
      69, 0,  0,   0,   0,   0,   0,   0,   0,  0,  0,  -1, -1},
     0},
    {0x474d4c69,
     "Gimli",
     "Zwergenh\366h",
     {42, 21, 169, 84, 21},
     {0},
     {{2.45f, 0.00275f, 920.0f},
      {2.3f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.7f, 0.0025f, 903.0f},
      {2.3f, 0.0026500002f, 910.0f},
      {2.7f, 0.0027f, 920.0f},
      {2.2f, 0.0026500002f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.1f, 0.00275f, 905.0f},
      {2.2f, 0.00235f, 880.0f},
      {2.5f, 0.00275f, 912.0f},
      {2.8f, 0.0025499999f, 900.0f},
      {2.4f, 0.00275f, 920.0f},
      {20.55f, 0.0205f, 910.0f}},
     49,
     0,
     0,
     {72, 97, 110, 100, 119, 101, 114, 107, 101, 114, 50, 95, 77, 65,
      78, 78, 0,   0,   0,   0,   0,   0,   0,   0,   0,  -1, -1},
     0},
    {0x67724d4e,
     "Germanicus",
     "von Mailand",
     {21, 84, 21, 84, 42},
     {0},
     {{2.55f, 0.00275f, 920.0f},
      {2.25f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.45f, 0.0025f, 903.0f},
      {2.25f, 0.0026500002f, 910.0f},
      {2.3f, 0.0027f, 920.0f},
      {2.4f, 0.0026500002f, 890.0f},
      {2.8f, 0.0028f, 915.0f},
      {2.5f, 0.00275f, 905.0f},
      {2.7f, 0.00235f, 880.0f},
      {2.4f, 0.00275f, 912.0f},
      {2.6f, 0.0025499999f, 900.0f},
      {2.5f, 0.00275f, 920.0f},
      {22.0f, 0.0205f, 910.0f}},
     19,
     0,
     0,
     {98, 117, 101, 114, 103, 101, 114, 95, 77, 65, 78, 78, 0, 0,
      0,  0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  -1, -1},
     0},
    {0x736e4874,
     "Alchatron",
     "Eisenhart",
     {42, 84, 0, 126, 0},
     {0},
     {{2.2f, 0.00275f, 920.0f},
      {2.5f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.4f, 0.0025f, 903.0f},
      {2.5f, 0.0026500002f, 910.0f},
      {2.5f, 0.0027f, 920.0f},
      {2.2f, 0.0026500002f, 890.0f},
      {2.3f, 0.0028f, 915.0f},
      {2.2f, 0.00275f, 905.0f},
      {2.8f, 0.00235f, 880.0f},
      {2.4f, 0.00275f, 912.0f},
      {3.0f, 0.0025499999f, 900.0f},
      {2.2f, 0.00275f, 920.0f},
      {21.5f, 0.0205f, 910.0f}},
     53,
     0,
     0,
     {114, 97, 116, 115, 104, 101, 114, 114, 95, 83, 79, 76, 68, 65,
      84,  0,  0,   0,   0,   0,   0,   0,   0,  0,  0,  -1, -1},
     0},
    {0x526d7352,
     "Gerhard",
     "Riemeister",
     {105, 84, 0, 21, 42},
     {0},
     {{2.33f, 0.00275f, 920.0f},
      {2.55f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.7f, 0.0025f, 903.0f},
      {2.55f, 0.0026500002f, 910.0f},
      {2.77f, 0.0027f, 920.0f},
      {2.5f, 0.0026500002f, 890.0f},
      {2.45f, 0.0028f, 915.0f},
      {2.44f, 0.00275f, 905.0f},
      {2.65f, 0.00235f, 880.0f},
      {2.33f, 0.00275f, 912.0f},
      {2.35f, 0.0025499999f, 900.0f},
      {2.35f, 0.00275f, 920.0f},
      {21.8f, 0.0205f, 910.0f}},
     25,
     0,
     1,
     {98, 117, 101, 114, 103, 101, 114, 51, 95, 68, 73, 67, 75, 69,
      82, 0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  -1, -1},
     0},
    {0x7244684d,
     "Johannes I.",
     "von R\374desheim",
     {84, 84, 21, 21, 42},
     {0},
     {{2.77f, 0.00275f, 920.0f},
      {2.6f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.8f, 0.0025f, 903.0f},
      {2.6f, 0.0026500002f, 910.0f},
      {2.0f, 0.0027f, 920.0f},
      {2.45f, 0.0026500002f, 890.0f},
      {2.65f, 0.0028f, 915.0f},
      {2.33f, 0.00275f, 905.0f},
      {2.35f, 0.00235f, 880.0f},
      {2.6f, 0.00275f, 912.0f},
      {2.35f, 0.0025499999f, 900.0f},
      {2.5f, 0.00275f, 920.0f},
      {21.6f, 0.0205f, 910.0f}},
     35,
     0,
     1,
     {98, 97, 117, 101, 114, 95, 77, 65, 78, 78, 50, 0,  0, 0,
      0,  0,  0,   0,   0,   0,  0,  0,  0,  0,  0,  -1, -1},
     0},
    {0x6d54416e,
     "Wotan",
     "von Meucheltann",
     {63, 21, 63, 21, 84},
     {0},
     {{2.45f, 0.00245f, 920.0f},
      {2.55f, 0.0024f, 890.0f},
      {2.0f, 0.0021f, 880.0f},
      {2.55f, 0.0025f, 903.0f},
      {2.75f, 0.0026500002f, 910.0f},
      {2.6f, 0.0027f, 920.0f},
      {2.5f, 0.0026500002f, 890.0f},
      {2.7f, 0.0028f, 915.0f},
      {2.64f, 0.00275f, 905.0f},
      {2.1f, 0.00235f, 880.0f},
      {2.7f, 0.00275f, 912.0f},
      {2.15f, 0.0025499999f, 900.0f},
      {2.75f, 0.00275f, 920.0f},
      {21.2f, 0.0205f, 910.0f}},
     51,
     0,
     0,
     {98, 117, 101, 114, 103, 101, 114, 51, 95, 68, 73, 67, 75, 69,
      82, 0,   0,   0,   0,   0,   0,   0,  0,  0,  0,  -1, -1},
     0}}; /* server:0x10028308 */


/* gv's .bss as in the exe (0x6f0e38 .. 0x6f1b88, 0xd50 bytes): the image's unread block 0x100312a8 .. 0x10031ff8
   right before gs's ai_NextCrimeId has its size, as the exe's gv block sits right before gs's there; no surviving
   instruction of server.dll reads them (the effect slots' functions are not in the DLL) */
AITIME gv_LastTime = {0};           /* server:0x100312a8 */
GVEFFARG gv_EffectArgs[8] = {0};    /* server:0x100312b8 */
GVEFFECT gv_Effects[8] = {0};       /* server:0x10031478 */

/* removed by /OPT:REF: the image's gv pool is the float 0.25f at server:0x10024734, right after gv's const
   ai_CannonBalls (0x100246f8 .. 0x10024734) and before cm_SpeedTicks (0x10024738); the server's
   surviving gv code emits no 0.25f (f3gmt's users come later), and no function of the exe's gv.c that emits it fits
   (ExplodeShot / SalvoCharge need literals the image lacks). Name and body are ours, the minimum the evidence asks for */

float gv_Quarter(float v) { return v * 0.25f; }

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds. They are spread over the files in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 16). What the code did is unknown: name and body are ours, the minimum the
   evidence asks for (16 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int gv_GoodBldSum(void) {
  return gm_GoodBld[500] + gm_GoodBld[501] + gm_GoodBld[502] + gm_GoodBld[503] + gm_GoodBld[504] +
         gm_GoodBld[505] + gm_GoodBld[506] + gm_GoodBld[507] + gm_GoodBld[508] + gm_GoodBld[509] +
         gm_GoodBld[510] + gm_GoodBld[511] + gm_GoodBld[512] + gm_GoodBld[513] + gm_GoodBld[514] + gm_GoodBld[515];
}
