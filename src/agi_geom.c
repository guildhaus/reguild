/* agi_geom: the functions 0x0044e8d0..0x0044eea0 of the original, split from d3_io_a
   unit 0x0044e8d0..0x0044eea0, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d3_io_a.h"
#include "agi_geom.h"
#include "d3_io_b.h"
#include "bio.h"
#include "bmp.h"
#include "mem.h"
#include "ts_texture.h"

#define AGI_TOK(sep) strtok(0, sep)
#define AGI_M(c) ((c)->mats[(c)->cur])

extern const char agi_SepSpace[4];
extern const char agi_SepQuote[4];

/* The keyword tables of the AGI text reader: {keyword, line handler or sub table, entries of the sub table}, each
   opened by "*INIT*" and closed by "*DONE*" (the handlers run when the reader enters / leaves the block). The
   reader that walked them is not in the image (/OPT:REF removed it; .data keeps the tables, and they keep the
   handlers): no code refers to them. The materials' "*DONE*" handler is 0x44f000 (bgi_NextMat, the one body the
   linker kept for the identical "next material" handlers of both readers). The names are ours. */
typedef struct AGIENT { /* 12 bytes */
  char *key;            /* the keyword */
  void *fn; /* handler (unused, ctx), or the sub table when n != 0 */
  int n;    /* entries of the sub table */
} AGIENT;

extern AGIENT agi_TabMat[16];
extern AGIENT agi_TabMats[4];
extern AGIENT agi_TabPoly[6];
extern AGIENT agi_TabGeom[7];
extern AGIENT agi_TabObj[5];
extern AGIENT agi_TabTop[5];
/* clang-format on */

/* 0x44e8d0, text-format line handler: reads the current material's b1 byte from the next token */

void agi_MatB1(void *unused, AGICTX *c) {
  AGI_M(c).b1 = atoi(AGI_TOK(agi_SepSpace));
}
/* 0x44e910, text-format line handler: reads the current material's b2 byte from the next token */

void agi_MatB2(void *unused, AGICTX *c) {
  AGI_M(c).b2 = atoi(AGI_TOK(agi_SepSpace));
}
/* 0x44e950, text-format line handler: reads the current material's b4 byte from the next token */

void agi_MatB4(void *unused, AGICTX *c) {
  AGI_M(c).b4 = atoi(AGI_TOK(agi_SepSpace));
}
/* 0x44e990, text-format line handler: reads the current material's b8 byte from the next token */

void agi_MatB8(void *unused, AGICTX *c) {
  AGI_M(c).b8 = atoi(AGI_TOK(agi_SepSpace));
}
/* 0x44e9d0, text-format line handler: reads the current material's f[0] float from the next token */

void agi_MatF0(void *unused, AGICTX *c) {
  AGI_M(c).f[0] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44ea10, text-format line handler: reads the current material's f[1] float from the next token */

void agi_MatF1(void *unused, AGICTX *c) {
  AGI_M(c).f[1] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44ea50, text-format line handler: reads the current material's f[2] float from the next token */

void agi_MatF2(void *unused, AGICTX *c) {
  AGI_M(c).f[2] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44ea90, text-format line handler: reads the current material's f[3] float from the next token */

void agi_MatF3(void *unused, AGICTX *c) {
  AGI_M(c).f[3] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44ead0, text-format line handler: reads the current material's f[4] float from the next token */

void agi_MatF4(void *unused, AGICTX *c) {
  AGI_M(c).f[4] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44eb10, number of materials */

void agi_Materials(void *unused, AGICTX *c) {
  int n = atoi(AGI_TOK(agi_SepSpace));

  c->nmats = n;
  c->cur = 0;
  if (n > 0)
    c->mats =
        (AGIMAT *)mem_Alloc(n * sizeof(AGIMAT), "d3_io_a:AGIMaterialBuffer");
}
/* 0x44eb60, the three point indices of a polygon */

void agi_PolyVerts(void *unused, AGICTX *c) {
  char *t;

  t = AGI_TOK(agi_SepSpace);
  c->polys[c->polyidx].v[0] = atoi(t) + c->ptbase;
  t = AGI_TOK(agi_SepSpace);
  c->polys[c->polyidx].v[1] = atoi(t) + c->ptbase;
  t = AGI_TOK(agi_SepSpace);
  c->polys[c->polyidx].v[2] = atoi(t) + c->ptbase;
}
/* 0x44ebf0, the texture coordinates of a polygon: three u, then three v */

void agi_PolyUV(void *unused, AGICTX *c) {
  int i;

  for (i = 0; i < 3; i++)
    c->polys[c->polyidx].uv[i][0] = atof(AGI_TOK(agi_SepSpace));
  for (i = 0; i < 3; i++)
    c->polys[c->polyidx].uv[i][1] = atof(AGI_TOK(agi_SepSpace));
}
/* 0x44ec60, the material of a polygon; ends the polygon */

void agi_PolyMat(void *unused, AGICTX *c) {
  char *t = AGI_TOK(agi_SepSpace);

  c->polys[c->polyidx].tex = -1;
  c->polys[c->polyidx].mat = atoi(t);
  c->polyidx++;
}
/* 0x44ecb0, ends an object: its polygons and points count for the following objects */

void agi_EndObject(void *unused, AGICTX *c) {
  c->polybase += c->npoly;
  c->npoly = 0;
  c->ptbase += c->npts;
  c->npts = 0;
}
/* 0x44ece0, text-format line handler: reads the object geometry int from the next token into the reader
   context (the field the binary reader's chunk 0x18 fills) */

void agi_GeomInt(void *unused, AGICTX *c) {
  c->geomInt = atoi(AGI_TOK(agi_SepSpace));
}
/* 0x44ed00, number of points of an object; allocates the point buffer once */

void agi_NumPoints(void *unused, AGICTX *c) {
  int n = atoi(AGI_TOK(agi_SepSpace));

  c->npts = n;
  if (n > 0 && !c->pts) {
    c->ptidx = 0;
    c->ptbase = 0;
    c->pts = (AGIPOINT *)mem_Alloc(0x4000 * sizeof(AGIPOINT), "d3_io_a:AGIPointBuffer");
  }
}
/* 0x44ed50, number of polygons of an object; allocates the polygon buffer once */

void agi_NumPolys(void *unused, AGICTX *c) {
  int n = atoi(AGI_TOK(agi_SepSpace));

  c->npoly = n;
  if (n > 0 && !c->polys) {
    c->polyidx = 0;
    c->polybase = 0;
    c->polys = (AGIPOLY *)mem_Alloc(0x4000 * sizeof(AGIPOLY), "d3_io_a:AGIPolyBuffer");
  }
}
/* 0x44eda0, reads the points, one line each */

void agi_Points(void *f, AGICTX *c) {
  char *line;
  int i;

  for (i = 0; i < c->npts; i++) {
    line = util_ReadLine(f);
    c->pts[c->ptidx].x = atof(strtok(line, agi_SepSpace));
    c->pts[c->ptidx].y = atof(strtok(0, agi_SepSpace));
    c->pts[c->ptidx].z = atof(strtok(0, agi_SepSpace));
    c->ptidx++;
  }
  util_ReadLine(f);
}
/* 0x44ee40, empty body: the no-op default used wherever a triangle / picture callback is required
   (d3_TriangleFuncs entries, skipped picture types), called with different signatures */

void d3io_NoopCallback(void *t) {}
/* 0x44ee50, "LOCAL" / "ANIM" keyword of the text format */
void agi_Kind(void *unused, char *out) {
  char *tok = strtok(0, agi_SepSpace);

  *out = 0;
  if (!strcmp(tok, "LOCAL")) {
    *out = 1;
    return;
  }
  if (!strcmp(tok, "ANIM"))
    *out = 2;
}
