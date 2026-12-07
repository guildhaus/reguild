/* rdpoint: the functions 0x004bc2e0..0x004bc5a0 of the original, split from anm
   unit 0x004bc2e0..0x004bc5a0, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <string.h>
#include "anm.h"
#include "rdpoint.h"
#include "f3gm.h"
#include "mem.h"
#include "tr.h"
#include "ch.h"
#include "d3_engine.h"
#include "d3_interface.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "d3_pose.h"
#include "menu.h"
#include "ai_bld.h" /* AIBLD */
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

/* 0x4bc2e0, pos = the "dummy_TUER" (or the object) of a random building of the gm_BuildQuery(1, 6) list */
int rd_DoorPos(D3VECTOR *pos) {
  AIBLD *bs[0x100];
  int n;
  AIBLD *b;
  struct D3OBJECT *o;

  n = 0;
  b = gm_BuildQuery(1, 6);
  while (b != 0) {
    if (gm_IsHomeType(b) == 0 && gm_IsType10(b) == 0 && b->object != 0)
      bs[(unsigned short)n++] = b;
    b = gm_BuildNext();
  }
  b = bs[util_Random(n)];
  o = d3_FindObject(b->object, 0x300, 0, "dummy_TUER");
  if (o != 0)
    d3_PointToWorld(o, &o->pos, pos);
  else
    d3_PointToWorld(b->object, &b->object->pos, pos);
  return 1;
}
/* 0x4bc390, n points pts near pos (a free cell within -4..5 cells, else pos's cell); returns n */

int rd_PointsNear(D3VECTOR *pos, int n, D3VECTOR4 *pts) {
  D3SM *h;
  int px, pz;
  float py;
  int x, z;
  int i;

  h = d3_DefaultScene->hmap;
  d3_GetHeightAt(h, pos, &px, &pz, &py);
  for (i = 0; i < n; i++) {
    x = util_Random(10) - 4 + px;
    z = util_Random(10) - 4 + pz;
    if (h->size - 2 < x)
      x = h->size - 2;
    if (x < 2)
      x = 2;
    if (h->size - 2 < z)
      z = h->size - 2;
    if (z < 2)
      z = 2;
    if (ch_FindFreeCell(h, pos, pos, x, z, &x, &z, 600, 0))
      d3sm_GetVertex(h, x, z, &pts[i].v);
    else
      d3sm_GetVertex(h, px, pz, &pts[i].v);
  }
  return n;
}
/* 0x4bc4b0, d3_ForEachObject callback: collects the objects named f->name (at most 32) */

char rd_CollectNamed(struct D3OBJECT *obj, void *ctx) {
  G15FIND *f = ctx;

  if (strcmp(obj->name, f->name) == 0)
    f->objs[f->n++] = obj;
  return f->n < 0x20;
}
/* 0x4bc520, a random object of the default scene named name, 0 if none */

struct D3OBJECT *rd_RandomNamedObject(char *name) {
  G15FIND f;

  f.n = 0;
  strcpy(f.name, name);
  d3_ForEachObject(d3_DefaultScene, 0, 0x380, rd_CollectNamed, &f);
  if (f.n == 0)
    return 0;
  return f.objs[util_Random(f.n)];
}
