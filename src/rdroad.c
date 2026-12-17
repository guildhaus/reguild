/* rdroad: the functions 0x004bcc20..0x004bd950 of the original, split from rd
   unit 0x004bcc20..0x004bd950, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "anm.h"
#include "f3gm.h"
#include "d3.h"
#include "d3_light.h"
#include "data_views.h"
#include "d3_sm.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_interface.h"
#include "d3_vec.h"
#include "f3init.h"
#include "path.h"
#include "tr.h"
#include "d3_pose.h"
#include "lc.h"
#include "ch.h"
#include "rdroad.h"

G15ROAD rd_Road;                             /* 0xf81300 */
int ai_NSites;   /* 0xf812e0, the number of building sites */
G15BK *ai_Bauplaetze; /* 0xf812e4, the building sites */

/* 0x4bcc20, lays a road from the building site of object obj (name: 0x58f640) to the next road (marks its cells
   as ground type "EINFACHER_WEG" on the town map, around each cell before 0x780). The parenthesized corner
   values are what VC6 needs to keep the original's store order around the rd_WorldToCell pushes, as in
   rd_AllBauplatzToSupermap (likely a macro's expansion). */

int rd_BuildRoad(struct D3OBJECT *obj, int name) {
  G15BKFIND f;
  G15BK *bk;
  D3VECTOR4 v;
  float ax, az, bx, bz;
  float dx, dz;
  float x, z, step;
  int i, j, k;
  struct D3OBJECT *o;
  int px, pz;
  char buf[0x40];

  rd_Road.map = ai_MapRefs;
  if (ai_MapRefs == 0)
    return 0;
  rd_Road.grid = d3sm_Create(ai_MapRefs, ai_MapRefs->size, 2);
  if (rd_Road.grid == 0)
    return 0;
  rd_Road.prunk = -1;
  rd_Road.simple = -1;
  for (i = 0; i < 8; i++) {
    strcpy(buf, rd_Road.map->typenames[i]);
    strupr(buf);
    if (strstr(buf, "EINFACHER_WEG"))
      rd_Road.simple = i;
    if (strstr(buf, "PRUNK_WEG"))
      rd_Road.prunk = i;
  }
  if (rd_Road.prunk == -1)
    rd_Road.prunk = 1;
  if (rd_Road.simple == -1)
    rd_Road.simple = 2;
  rd_AddBauplaetze(&rd_Road);
  if (!ai_BuildingName(name, f.name)) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  v.x = 0.0f;
  v.y = 0.0f;
  v.z = 0.0f;
  d3_LocalToWorld(obj, &v.v, &f.pos.v);
  f.found = 0;
  d3_ForEachObject(d3_DefaultScene, 0, 0x180, rd_FindSiteCB, &f);
  if (f.found == 0) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  bk = rd_GetBKSize(f.found->name);
  if (bk == 0) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  v.x = (rd_Road.map->scale + bk->x0);
  v.y = (bk->y0);
  v.z = (rd_Road.map->negScale + bk->z0);
  rd_WorldToCell(&ax, &az, &v.v, f.found, &rd_Road);
  v.x = (bk->x1 - rd_Road.map->scale);
  v.y = (bk->y0);
  v.z = (rd_Road.map->negScale + bk->z0);
  rd_WorldToCell(&bx, &bz, &v.v, f.found, &rd_Road);
  if (!rd_PathToRoad(&rd_Road, (int)ax, (int)az, -1, -1)) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  memcpy(rd_Road.path2, rd_Road.path, sizeof(rd_Road.path));
  rd_Road.n2 = rd_Road.out.count;
  if (!rd_PathToRoad(&rd_Road, (int)bx, (int)bz, -1, -1)) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  if (rd_Road.n2 > rd_Road.out.count) {
    if (rd_Road.n2 >= 5) {
      memcpy(rd_Road.path2, rd_Road.path, sizeof(rd_Road.path));
      rd_Road.n2 = rd_Road.out.count;
    } else {
      memcpy(rd_Road.path2[rd_Road.n2], rd_Road.path, sizeof(rd_Road.path));
      rd_Road.n2 += rd_Road.out.count;
    }
  } else if (rd_Road.n2 < 5) {
    memcpy(rd_Road.path2[rd_Road.n2], rd_Road.path, sizeof(rd_Road.path));
    rd_Road.n2 += rd_Road.out.count;
  }
  dx = bx - ax;
  dz = bz - az;
  if (fabs(dx) > fabs(dz)) {
    dz = dz / fabs(dx);
    step = dx > 0.0f ? 1.0f : -1.0f;
    x = ax;
    z = az;
    while ((int)x != (int)bx) {
      rd_Road.path2[rd_Road.n2][0] = (unsigned char)(int)x;
      rd_Road.path2[rd_Road.n2][1] = (unsigned char)(int)z;
      rd_Road.n2++;
      rd_Road.grid->entries[(int)z * rd_Road.map->size + (int)x].type = 6;
      x += step;
      z += dz;
    }
  } else {
    dx = dx / fabs(dz);
    step = dz > 0.0f ? 1.0f : -1.0f;
    x = ax;
    z = az;
    while ((int)z != (int)bz) {
      rd_Road.path2[rd_Road.n2][0] = (unsigned char)(int)x;
      rd_Road.path2[rd_Road.n2][1] = (unsigned char)(int)z;
      rd_Road.n2++;
      rd_Road.grid->entries[rd_Road.map->size * (int)z + (int)x].type = 6;
      x += dx;
      z += step;
    }
  }
  o = d3_FindObject(obj, 0x100, 0, "dummy_TUER");
  if (o == 0)
    o = obj;
  d3_PointToWorld(o, &o->pos, &v.v);
  if (!d3_GetHeightAt(rd_Road.grid, &v.v, &px, &pz, 0)) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  if (!rd_PathToRoad(&rd_Road, px, pz, -1, -1)) {
    d3sm_Destroy(rd_Road.grid);
    return 0;
  }
  d3sm_Destroy(rd_Road.grid);
  if (ai_MapSz >= 0x780) {
    for (i = 0; i < rd_Road.n2; i++)
      rd_Road.map->types[rd_Road.path2[i][1] * rd_Road.map->size +
                         rd_Road.path2[i][0]] = (unsigned char)rd_Road.simple;
    for (i = 0; i < rd_Road.out.count; i++)
      rd_Road.map
          ->types[rd_Road.path[i][1] * rd_Road.map->size + rd_Road.path[i][0]] =
          (unsigned char)rd_Road.simple;
  } else {
    for (i = 0; i < rd_Road.n2; i++) {
      for (j = -1; j < 2; j++) {
        for (k = -1; k < 2; k++)
          rd_Road.map->types[(rd_Road.path2[i][1] + j) * rd_Road.map->size + k +
                             rd_Road.path2[i][0]] =
              (unsigned char)rd_Road.simple;
      }
    }
    for (i = 0; i < rd_Road.out.count; i++) {
      for (j = -1; j < 2; j++) {
        for (k = -1; k < 2; k++)
          rd_Road.map->types[(rd_Road.path[i][1] + j) * rd_Road.map->size + k +
                             rd_Road.path[i][0]] =
              (unsigned char)rd_Road.simple;
      }
    }
  }
  if ((d3_Scenes_afa5[0].sceneFlags & 2) == 0)
#ifdef REGUILD_TARGET_tl /* the TL leaves the division to the game frame (tl:0x4ab746; ai_GameFrame tl:0x57f686) */
    init_TerrainDivide = 1;
#else
    d3fl_MakeDivide(rd_Road.map);
#endif
  return 1;
}
/* 0x4bd340, path_Find from cell x / z to tx / tz (both < 0: the nearest road cell, type 6 / 0xb); 1 if found */

int rd_PathToRoad(G15ROAD *r, int x, int z, int tx, int tz) {
  int n;
  int i, j;
  D3SMENTRY *c;
  float d, best;
  D3SM *g;

  if (tx < 0 || tz < 0) {
    g = r->grid;
    n = g->size;
    best = (float)(n * n * 2);
    tx = -1;
    tz = -1;
    for (i = 0; i < g->size; i++) {
      for (j = 0; j < g->size; j++) {
        c = &g->entries[i * g->size + j];
        if ((c->type == 6 || c->type == 0xb) &&
            (d = (float)((i - z) * (i - z) + (j - x) * (j - x))) < best) {
          tx = j;
          tz = i;
          best = d;
        }
      }
    }
  }
  if (tx >= 0 && tz >= 0) {
    r->out.count = 0;
    r->out.max = 0x400;
    r->out.xy = r->path[0];
    return path_Find(&r->out, r->grid, x, z, tx, tz, 3) != 0xffff;
  }
  return 0;
}
/* 0x4bd4a0, puts every building site (0x58f7a0's list) on the grid */

void rd_AddBauplaetze(G15ROAD *r) {
  D3OBJECT *list[0x100];
  int n, i;

  memset(list, 0, sizeof(list));
  n = ai_FindBauplaetze(0, list);
  if (n != 0) {
    for (i = 0; i < n; i++) {
      if (list[i] != 0)
        rd_AllBauplatzToSupermap(r, list[i]);
    }
  }
}
/* 0x4bd500, marks the area of building site name (its four corners, 0x4bd760). @original the parenthesized
   corner copies (likely a macro's expansion) are what makes VC6 copy them through the FPU (fld/fstp, the last
   store sunk past the call's pushes); plain `v[0] = bk->x0` copies with integer moves. */

void rd_AllBauplatzToSupermap(G15ROAD *r, D3OBJECT *site) {
  G15BK *bk;
  D3VECTOR4 v;
  float c[8];
  char buf[0x40];

  bk = rd_GetBKSize(site->name);
  if (bk == 0) {
    sprintf(buf, "rd_AllBauplatzToSupermap(): Unbekannter Bauplatz '%s'",
            site->name);
    return;
  }
  v.x = (bk->x0);
  v.y = (bk->y0);
  v.z = (bk->z0);
  rd_WorldToCell(&c[0], &c[1], &v.v, site, r);
  v.x = (bk->x1);
  v.y = (bk->y0);
  v.z = (bk->z0);
  rd_WorldToCell(&c[2], &c[3], &v.v, site, r);
  v.x = (bk->x1);
  v.y = (bk->y0);
  v.z = (bk->z1);
  rd_WorldToCell(&c[4], &c[5], &v.v, site, r);
  v.x = (bk->x0);
  v.y = (bk->y0);
  v.z = (bk->z1);
  rd_WorldToCell(&c[6], &c[7], &v.v, site, r);
  rd_FillQuad(r, c, 0xff, 0);
}
/* 0x4bd610, d3_ForEachObject callback: the object named f->name (or with one leading character more) within 100
   of f->pos; stops there */

char rd_FindSiteCB(D3OBJECT *obj, void *ctx) {
  G15BKFIND *f = ctx;
  D3VECTOR4 v;

  if (strnicmp(obj->name, f->name, strlen(f->name)) == 0 ||
      strnicmp(obj->name + 1, f->name, strlen(f->name)) == 0) {
    d3_PointToWorld(obj, &obj->pos, &v.v);
    if (d3_VecEqual(&f->pos.v, &v.v, 100.0f)) {
      f->found = obj;
      return 0;
    }
  }
  return 1;
}
/* 0x4bd6a0, the building site named name, 0 if unknown */

G15BK *rd_GetBKSize(char *name) {
  int i;
  char buf[0x40];

  for (i = 0; i < ai_NSites; i++) {
    if (strcmpi(name, ai_Bauplaetze[i].name) == 0)
      return &ai_Bauplaetze[i];
  }
  sprintf(buf, "rd_GetBKSize(): Unbekannter Bauplatz '%s'", name);
  return 0;
}
/* 0x4bd710, the town map cell x / z of v (local to obj) */

void rd_WorldToCell(float *x, float *z, const D3VECTOR *v, D3OBJECT *obj,
                    G15ROAD *r) {
  D3VECTOR4 w;

  d3_LocalToWorld(obj, v, &w.v);
  *x = (w.x - r->map->orgx) / r->map->scale;
  *z = (w.z - r->map->orgz) / r->map->negScale;
}
/* 0x4bd760, fills the quad c (four cells x / z) on the town map with ground type v (0xff: not) and on the grid with
   type t (0xff: not), two steps per cell */

void rd_FillQuad(G15ROAD *r, float *c, unsigned char v, int t) {
  float dx, dz, ex, ez;
  float a, b;
  float px, pz, qx, qz;
  float fx, fz, x, z;
  int n, m;

  px = c[0];
  pz = c[1];
  dx = c[2] - c[0];
  dz = c[3] - c[1];
  a = dz * dz + dx * dx;
  qx = c[6];
  qz = c[7];
  ex = c[4] - c[6];
  ez = c[5] - c[7];
  b = ez * ez + ex * ex;
  n = (int)(sqrt(a > b ? a : b) + 0.9) * 2;
  if (n < 1)
    n = 1;
  dx /= n;
  dz /= n;
  ex /= n;
  ez /= n;
  for (; n > 0; n--) {
    x = px;
    z = pz;
    fx = qx - px;
    fz = qz - pz;
    m = (int)(sqrt(fz * fz + fx * fx) + 0.9) * 2;
    if (m < 1)
      m = 1;
    fx /= m;
    fz /= m;
    for (; m > 0; m--) {
      if (v != 0xff)
        r->map->types[(int)z * r->map->size + (int)x] = v;
      if (t != 0xff)
        r->grid->entries[r->map->size * (int)z + (int)x].type = t;
      x += fx;
      z += fz;
    }
    px += dx;
    pz += dz;
    qx += ex;
    qz += ez;
  }
}
