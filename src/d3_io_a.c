/* d3_io_a.c -- AGI / AGF text model reader ("d3_io_a:" allocation tags): line handlers that fill a reader
   context (materials, points, polygons). Extent in GildeGold.exe: 0x44e570 (right after the object /
   animation loaders of d3_io_t.c) .. 0x44eea0, where the binary reader d3_io_b.c follows. Two objects: the
   .data strings of agi_Kind ("ANIM", "LOCAL" 0x5fc6e4..) close this unit's string run, and d3_io_b.c's
   handler tables (0x5fc6f8) start a new plain .data block after them. Names are ours.
   unit of rea 8cef7d5b (src/game/d3_io_a.c); boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d3_io_a.h"
#include "d3_io_b.h"
#include "bio.h"
#include "bmp.h"
#include "mem.h"
#include "ts_texture.h"

#define AGI_TOK(sep) strtok(0, sep)
#define AGI_M(c) ((c)->mats[(c)->cur])

/* the strtok separators of the line handlers: named read-only arrays, not literals (the original has them in
   .rdata, its string literals in .data), 4 bytes each (a char[2] would put the second at +2) */
const char agi_SepSpace[4] = " ";  /* 0x5ebb58 */
const char agi_SepQuote[4] = "\""; /* 0x5ebb5c */

/* The keyword tables of the AGI text reader: {keyword, line handler or sub table, entries of the sub table}, each
   opened by "*INIT*" and closed by "*DONE*" (the handlers run when the reader enters / leaves the block). The
   reader that walked them is not in the image (/OPT:REF removed it; .data keeps the tables, and they keep the
   handlers): no code refers to them. The materials' "*DONE*" handler is agi_NextMat, this unit's "next material"
   handler: identical to d3_io_b.c's bgi_NextMat, so /OPT:ICF keeps one body for both, in the exe bgi_NextMat's
   (0x44f000, the table points there), in the TL this unit's (tl:0x442d10, right after agi_CheckBitmap; the TL's
   table points there). The names are ours. */
#ifdef REGUILD_TARGET_tl
void agi_NextMat(void *unused, AGICTX *c);
#define AGI_NEXTMAT agi_NextMat
#else
#define AGI_NEXTMAT bgi_NextMat
#endif

typedef struct AGIENT { /* 12 bytes */
  char *key;            /* the keyword */
  void *fn; /* handler (unused, ctx), or the sub table when n != 0 */
  int n;    /* entries of the sub table */
} AGIENT;

/* clang-format off */
AGIENT agi_TabMat[16] = {  /* 0x5fc2c8, the keywords of one material */
    {"*INIT*", 0, 0}, {"*DONE*", AGI_NEXTMAT, 0}, {"BASE_MAP", agi_Bitmap0, 0}, {"BUMP_MAP", agi_Bitmap1, 0},
    {"ENVIRONMENT_MAP", agi_Bitmap2, 0}, {"ALPHA_TYPE", agi_Blend, 0}, {"ALPHA_VALUE", agi_MatB1, 0},
    {"COLORKEYING", agi_MatB2, 0}, {"NO_MIPMAP", agi_MatB4, 0}, {"SCROLL_X", agi_MatB8, 0}, {"SCROLL_Y", agi_MatB8, 0},
    {"U_TILE", agi_MatF0, 0}, {"V_TILE", agi_MatF1, 0}, {"U_OFFSET", agi_MatF2, 0}, {"V_OFFSET", agi_MatF3, 0},
    {"UVW_ROTATE", agi_MatF4, 0}
};
AGIENT agi_TabMats[4] = {  /* 0x5fc388, the materials block */
    {"*INIT*", 0, 0}, {"*DONE*", 0, 0}, {"NUM_MATERIALS", agi_Materials, 0}, {"MATERIAL", agi_TabMat, 16}
};
AGIENT agi_TabPoly[6] = {  /* 0x5fc3b8, the keywords of one face */
    {"*INIT*", d3io_NoopCallback, 0}, {"*DONE*", 0, 0}, {"INDEX", agi_PolyVerts, 0}, {"UUUVVVWWW", agi_PolyUV, 0},
    {"NORMAL", d3io_NoopCallback, 0}, {"MATERIAL_REF", agi_PolyMat, 0}
};
AGIENT agi_TabGeom[7] = {  /* 0x5fc400, the mesh block */
    {"*INIT*", 0, 0}, {"*DONE*", agi_EndObject, 0}, {"TIME_INDEX", agi_GeomInt, 0}, {"NUM_VERTICES", agi_NumPoints, 0},
    {"NUM_FACES", agi_NumPolys, 0}, {"VERTICES", agi_Points, 0}, {"FACES", agi_TabPoly, 6}
};
AGIENT agi_TabObj[5] = {  /* 0x5fc454, the object block */
    {"*INIT*", 0, 0}, {"*DONE*", 0, 0}, {"NAME", d3io_NoopCallback, 0}, {"HAS_SHADOW", d3io_NoopCallback, 0},
    {"MESH", agi_TabGeom, 7}
};
AGIENT agi_TabTop[5] = {  /* 0x5fc490, the file's top level */
    {"*INIT*", 0, 0}, {"*DONE*", 0, 0}, {"SPACE", agi_Kind, 0}, {"MATERIALS", agi_TabMats, 4}, {"OBJECT", agi_TabObj, 5}
};
/* clang-format on */

/* 0x44e570, exactly one bit set */
char agi_IsPow2(int n) {
  int i;
  int bits = 0;

  for (i = 0; i < 32; i++) {
    bits += n & 1;
    n >>= 1;
  }
  return bits == 1;
}
/* 0x44e5a0, checks that a bitmap exists, is square and has power of 2 dimensions; the messages are built
   in a local buffer that nothing reads */

int agi_CheckBitmap(char *name, char report) {
  char buf[256];
  char *path;
  int w, h, ok = 0;

  path = tex_FindFile(name);
  if (path)
    ok = bmp_GetInfo(path, &w, &h, 0);
  if (!ok) {
    if (report) {
      h = -1;
      w = -1;
      strcpy(buf, path);
      strcat(buf, " is an unknown Bitmap-Type!");
      return 0;
    }
  }
  if (w != h && report) {
    strcpy(buf, path);
    strcat(buf, " is not square!");
    return -2;
  }
  if (!(agi_IsPow2(w) && agi_IsPow2(h)) && report) {
    strcpy(buf, path);
    strcat(buf, " does not have power of 2 dimensions!");
    return 0;
  }
  return 1;
}
#ifdef REGUILD_TARGET_tl
/* the materials' "*DONE*" handler: the next material. The TL image has it at tl:0x442d10 between agi_CheckBitmap
   and agi_Bitmap0 (`mov eax, [esp + 8]; inc dword [eax + 8]; ret`, AGICTX.cur), the /OPT:ICF survivor that
   agi_TabMat (tl:0x625af0 + 0x10) and d3_io_b's table reach; the name is ours. The exe's image cannot show it (its
   table reaches bgi_NextMat, 0x44f000, where a folded copy would also land); in the exe's link it would be one more
   COMDAT of the fitted /OPT:ICF key sequence (it moves the exe's survivors), so the exe's table keeps bgi_NextMat. */

void agi_NextMat(void *unused, AGICTX *c) { c->cur++; }
#endif
/* 0x44e6f0, text-format line handler: stores the quoted first bitmap name of the current material
   (file extension stripped) and checks that bitmap */

void agi_Bitmap0(void *unused, AGICTX *c) {
  char *s = AGI_TOK(agi_SepQuote);
  char *dot = strrchr(s, '.');

  if (dot)
    *dot = 0;
  strcpy(AGI_M(c).name[0], s);
  agi_CheckBitmap(AGI_M(c).name[0], 1);
}
/* 0x44e760, text-format line handler: stores the quoted second bitmap name of the current material
   (file extension stripped) and checks that bitmap */

void agi_Bitmap1(void *unused, AGICTX *c) {
  char *s = AGI_TOK(agi_SepQuote);
  char *dot = strrchr(s, '.');

  if (dot)
    *dot = 0;
  strcpy(AGI_M(c).name[1], s);
  agi_CheckBitmap(AGI_M(c).name[1], 1);
}
/* 0x44e7d0, text-format line handler: stores the quoted third bitmap name of the current material
   (file extension stripped) and checks that bitmap */

void agi_Bitmap2(void *unused, AGICTX *c) {
  char *s = AGI_TOK(agi_SepQuote);
  char *dot = strrchr(s, '.');

  if (dot)
    *dot = 0;
  strcpy(AGI_M(c).name[2], s);
  agi_CheckBitmap(AGI_M(c).name[2], 1);
}
/* 0x44e840, text-format line handler: sets the current material's blend mode from the next token,
   "MIX" = 1, "ADD" = 2, anything else = 0 */

void agi_Blend(void *unused, AGICTX *c) {
  char *s = AGI_TOK(agi_SepQuote);

  AGI_M(c).mode = 0;
  if (!strcmp(s, "MIX")) {
    AGI_M(c).mode = 1;
    return;
  }
  if (!strcmp(s, "ADD"))
    AGI_M(c).mode = 2;
}
