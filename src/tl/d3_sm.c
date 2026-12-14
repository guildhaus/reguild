/* d3_sm.c (GildeGold_TL.exe) -- the TL's d3_sm (terrain height / shadow map): src/d3_sm.c's TL form (notes/build-reasons.md, Target tl, units).
   The description below is the exe file's; addresses are the exe's unless marked tl:. */
/* d3_sm.c -- original file name unknown; allocation tags "d3_sm:...", debug output "d3sm_...".
   Terrain height map with ground types and object shadows, sampled from a terrain.
   Extent in GildeGold.exe (inferred from .data and the call graph): 0x45db40..0x45f610.
   Functions are kept in their original order. Names are ours.
   unit of rea 8cef7d5b (src/game/d3_sm.c); boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_sm.h"
#include "d3_fl.h"
#include "data_views.h"
#include "d3_engine.h"
#include "d3_vec.h"
#include "d3s.h"
#include "mem.h"
#include "ts_texture.h"

void d3_TransformMeshes(void); /* 0x43d840 */

const char d3sm_GroundNames[15][9] =
    {
        "_ill*",    "_unk*",  "SAND", "ERDE", "WIESE",  "MOOR",
        "PFLASTER", "KIESEL", "FELS", "EIS",  "WASSER", "WEG",
        "WEG",      "_ill*",  ""}; /* tl:0x615cc8, in .rdata in the TL (before this unit's float constants): const */

int d3sm_Ground[8] = {0}; /* 0x633dd8, ground type per terrain material */
D3SM *d3sm_Shadow = 0;    /* 0x633df8 */
D3FLMAP *d3sm_Last = 0;   /* 0x633dfc, terrain d3sm_Ground was built for */
/* 0x45db40, ground type at (x, z) of the terrain */
int d3sm_GetGround(unsigned int x, unsigned int z, D3FLMAP *t) {
  int idx, i, k;

  idx = (t->size - 1 & z) * t->size + (t->size - 1 & x);
  if (t->types[idx] & 0x80)
    return 0;
  if (d3sm_Last != t) {
    for (i = 0; i < 8; i++) {
      d3sm_Ground[i] = 1;
      if (t->typenames[i][0]) {
        for (k = 0; k < 15; k++) {
          if (strstr(strupr(t->typenames[i]), d3sm_GroundNames[k])) {
            d3sm_Ground[i] = k;
            break;
          }
        }
      }
    }
    d3sm_Last = t;
  }
  return d3sm_Ground[t->types[idx]];
}
/* 0x45dc00, samples the heights and ground types of the terrain into the map */

void d3sm_Sample(D3FLMAP *t, D3SM *h) {
  unsigned int count[15];
  unsigned int n, ts, step, half, f, x, z, xx, zz, k, best, max, sum;

  float inv;
  unsigned int mask, cells;

  n = h->size;
  ts = t->size;
  step = n / ts;
  inv = (1.0f / h->cell.y);
  if (step == 0) {
    f = ts / n;
    for (z = 0; z < n; z++) {
      for (x = 0; x < n; x++) {
        sum = 0;
        for (zz = z * f; zz < z * f + f; zz++) {
          for (xx = x * f; xx < x * f + f; xx++)
            sum += (int)(((t->height[zz * ts + xx] * t->hscale + t->orgy) -
                          h->origin.y) *
                         inv);
        }
        h->data[z * n + x] = sum / (f * f);
        D3_ZERO(count, sizeof(count));
        for (zz = z * f; zz < z * f + f; zz++) {
          for (xx = x * f; xx < x * f + f; xx++)
            count[d3sm_GetGround(xx, zz, t)]++;
        }
        max = 0;
        best = -1;
        for (k = 0; k < 15; k++) {
          if (count[k] > max) {
            max = count[k];
            best = k;
          }
        }
        if (best != -1)
          h->entries[z * n + x].type = best;
        else
          h->entries[z * n + x].type = 0;
      }
    }
    return;
  }
  for (z = 0; z < ts; z++) {
    for (x = 0; x < ts; x++) {
      h->data[(z * n + x) * step] =
          (int)(((t->height[z * ts + x] * t->hscale + t->orgy) - h->origin.y) *
                inv);
      h->entries[(z * n + x) * step].type = d3sm_GetGround(x, z, t);
    }
  }
  mask = n - 1;
  for (; step > 1; step >>= 1) {
    half = step >> 1;
    cells = n / step;
    for (z = 0; z < cells; z++) {
      for (x = 0; x < cells; x++) {
        sum = (h->data[z * step * n + x * step] +
               h->data[z * step * n + (x * step + step & mask)] +
               h->data[(z * step + step & mask) * n + x * step] +
               h->data[(z * step + step & mask) * n + (x * step + step & mask)]) /
              4;
        h->data[z * step * n + x * step + half] =
            (sum + (h->data[z * step * n + x * step] +
                    h->data[z * step * n + (x * step + step & mask)]) *
                       2) /
            5;
        h->data[(z * step + half) * n + x * step] =
            (sum + (h->data[z * step * n + x * step] +
                    h->data[(z * step + step & mask) * n + x * step]) *
                       2) /
            5;
        h->data[(z * step + half) * n + x * step + half] = sum;
        h->entries[z * step * n + x * step + half].type =
            h->entries[z * step * n + x * step].type;
        h->entries[(z * step + half) * n + x * step].type =
            h->entries[z * step * n + x * step].type;
        h->entries[(z * step + half) * n + x * step + half].type =
            h->entries[z * step * n + x * step].type;
      }
    }
  }
}
/* 0x45e180, d3_ForEachObject callback: grows box[0..1] (min, max) by the object's vertices */

char d3sm_BoundsCB(D3OBJECT *obj, D3VECTOR4 *box) {
  D3SURF *m = obj->info;
  D3VERTEX *v;
  int i, k;

  /* tl:0x44f9d0, the TL's: the eight corners of the stock object's box (GetBox, world space); a transient object
     counts when blocked or 8 is set */
  if (obj->material && (m = obj->info) &&
      (!(obj->stateFlags & D3OF_TRANSIENT) || (obj->stateFlags & (D3OF_BLOCKED | D3OF_S5)))) {
    if (!(obj->stateFlags & D3OF_WORLDCURRENT))
      d3_UpdateWorldMatrix(obj, d3_pCamera, 0);
    v = m->mesh->GetBox(obj, m, &obj->material->worldMatrix);
    for (i = 0; i < 8; i++, v++) {
      for (k = 0; k < 3; k++) {
        (&box[0].x)[k] = min((&box[0].x)[k], (&v->x)[k]);
        (&box[1].x)[k] = max((&box[1].x)[k], (&v->x)[k]);
      }
    }
  }
  return 1;
}
/* 0x45e210, d3_ForEachObject callback: maps the object's vertices into the height map and queues its
   shadow casting triangles.
   tl:0x44fa90, the TL's (below): transforms the stock object's points by the world matrix into a temporary vertex
   array ("d3sm:Points", nkeys * 0x50), works out the radius itself and rasterizes each shadow casting triangle at
   once (the exe's d3sm_Build loop body, indices from D3BGF tl:0x280) through d3s_ShadowTriangle (tl:0x44b840,
   src/tl/d3s.c); no sort, no tri flags, the object's flags for every triangle.
   @original the cross term's parenthesized (b->gx) of the second product: the original loads b before c
   before a in all six products; VC6 ranks a parenthesized member read on its own, and only this one gives
   that operand order (the bare form loads gz first in three products). */

/* tl:0x44fa90. Draft (at its room since round 32): the logic is the image's. The image materializes the winding test
   into a byte (tl:0x44fda8 mov al, 1 / xor al, al) before it clears solid (tl:0x44fdb0): ccw; the radius clamp
   keeps 4 out of line (tl:0x44fb4d jg). nrm is the triangle loop's block local (as the exe's): it shares inv's
   slot (both at [esp+0x40], tl:0x44fd2c), the frame is the image's 0x58. The triangle walk indexes
   s->mesh->indices[i * 3 + ..] (no index pointer): i * 3 stepped by 3 for the edge lookups (tl:0x44ff4d) beside
   i * 6 for the k loops. lim is set before each k loop (its fild in front of the loop label, tl:0x450059 /
   tl:0x45012a); the plain arm reads pts[..] per field (the index loaded three times per k, tl:0x450138..).
   The k loops read the mesh through a block local m = s->mesh of each arm (the image loads s->mesh once in front
   of each k loop, tl:0x44fed3 / tl:0x45012e mov esi, [edx + 0x318], and indexes [esi + 0x280] behind it): with
   s->mesh written out in the loops s keeps a register through the triangle loop (its references at loop depth 2
   rank it above c); with m, s lives in ebx and its slot as in the image, a / b / c take esi / ebp / ebx, frame
   0x58 (round 32: 2064 -> 2048). Open: the transform loop's operand order (pt.z loaded first), and the scratch
   registers of the flags byte and of the solid arm's edge test. */
char d3sm_ShadowCB(D3OBJECT *obj, D3SM *h) {
  D3SURF *s;
  D3VERTEX *pts, *v, *a, *b, *c;
  float inv[3];
  float uv[3][2];
  unsigned char hs[3];
  float f, lo, hi, dx, dz, lim;
  int i, k, j, last, radius;
  unsigned char fl, solid, ccw;

  s = obj->info;
  if (s && obj->material &&
      !((h->mask & (obj->stateFlags >> D3OF_TRANSIENT_SH & 3)) && !(obj->stateFlags & D3OF_BLOCKED))) {
    pts = mem_Alloc(s->nkeys * sizeof(D3VERTEX), "d3sm:Points");
    fl = (!(h->mask & (obj->stateFlags >> D3OF_TRANSIENT_SH & 3)) | ((obj->stateFlags & D3OF_S5) == D3OF_S5) << 1)
             << 1 |
         (obj->stateFlags & D3OF_BLOCKED) == D3OF_BLOCKED;
    radius = (int)(50.0f / h->cell.x + 0.5f) / 4;
    if (radius <= 4) {
      if (radius < 1)
        radius = 1;
    } else
      radius = 4;
    for (i = 0; i < 3; i++)
      inv[i] = 1.0f / (&h->cell.x)[i];
    for (i = 0, v = pts; i < s->nkeys; i++, v++) {
      v->x = s->mesh->points[i].z * obj->material->worldMatrix._31 +
             s->mesh->points[i].y * obj->material->worldMatrix._21 +
             obj->material->worldMatrix._11 * s->mesh->points[i].x + obj->material->worldMatrix._41;
      v->y = s->mesh->points[i].z * obj->material->worldMatrix._32 +
             s->mesh->points[i].y * obj->material->worldMatrix._22 +
             obj->material->worldMatrix._12 * s->mesh->points[i].x + obj->material->worldMatrix._42;
      v->z = s->mesh->points[i].z * obj->material->worldMatrix._33 +
             s->mesh->points[i].y * obj->material->worldMatrix._23 +
             obj->material->worldMatrix._13 * s->mesh->points[i].x + obj->material->worldMatrix._43;
      v->gx = (v->x - h->origin.x) * inv[0] + 0.875f;
      v->gz = (v->z - h->origin.z) * inv[2] + 0.875f;
      v->hmHeight = (unsigned char)min(254.0f, max(1.0f, (v->y - h->origin.y) * inv[1]));
    }
    for (i = 0; i < s->ntris; i++) {
      D3VECTOR4 nrm;

      a = &pts[s->mesh->indices[i * 3]];
      b = &pts[s->mesh->indices[i * 3 + 1]];
      c = &pts[s->mesh->indices[i * 3 + 2]];
      d3_TriNormal(&a->pos, &b->pos, &c->pos, &nrm.v);
      if (fabs(nrm.y) < 0.05f && !(obj->stateFlags & D3OF_S6))
        solid = 1;
      else {
        ccw = c->gx * b->gz - b->gx * c->gz + b->gx * a->gz - a->gx * b->gz + a->gx * c->gz - c->gx * a->gz < 0.0f;
        solid = 0;
        if (!ccw)
          continue;
      }
      if (a->gx >= 0.0f && a->gx < h->size && a->gz >= 0.0f && a->gz < h->size && b->gx >= 0.0f &&
          b->gx < h->size && b->gz >= 0.0f && b->gz < h->size && c->gx >= 0.0f && c->gx < h->size &&
          c->gz >= 0.0f && c->gz < h->size) {
        if (solid) {
          struct D3BGF *m = s->mesh;

          lo = 1e10f;
          hi = -1e10f;
          for (k = 0; k < 3; k++) {
            v = &pts[m->indices[i * 3 + k]];
            f = v->y;
            uv[k][0] = v->gx;
            uv[k][1] = v->gz;
            hs[k] = v->hmHeight;
            if (f > hi) {
              hi = f;
              last = k;
            }
            if (f < lo) {
              lo = f;
              j = k;
            }
          }
          if (fabs(pts[m->indices[i * 3 + d3_TriEdge[j][1]]].y +
                   pts[m->indices[i * 3 + d3_TriEdge[j][0]]].y - (lo + lo)) <
              fabs(pts[m->indices[i * 3 + d3_TriEdge[last][1]]].y +
                   pts[m->indices[i * 3 + d3_TriEdge[last][0]]].y - (hi + hi)))
            j = last;
          dx = nrm.x * 0.875f;
          uv[j][0] -= dx;
          dz = nrm.z * 0.875f;
          uv[j][1] -= dz;
          uv[(j + 1) % 3][0] += dx;
          uv[(j + 1) % 3][1] += dz;
          uv[(j + 2) % 3][0] += dx;
          uv[(j + 2) % 3][1] += dz;
          lim = (float)(h->size - 1);
          for (k = 0; k < 3; k++) {
            uv[k][0] = max(0.0f, min(lim, uv[k][0]));
            uv[k][1] = max(0.0f, min(lim, uv[k][1]));
            hs[k] = pts[m->indices[i * 3 + k]].hmHeight;
          }
        } else {
          struct D3BGF *m = s->mesh;

          lim = (float)(h->size - 1);
          for (k = 0; k < 3; k++) {
            uv[k][0] = max(0.0f, min(lim, pts[m->indices[i * 3 + k]].gx));
            uv[k][1] = max(0.0f, min(lim, pts[m->indices[i * 3 + k]].gz));
            hs[k] = pts[m->indices[i * 3 + k]].hmHeight;
          }
        }
        d3s_ShadowTriangle(&uv[0][0], hs, h->data, h->size, fl, h->entries, radius);
      }
    }
    mem_Free(pts);
  }
  return 1;
}
/* 0x45e560, cells of type from enclosed by from/to on all four sides become to */

void d3sm_Replace(D3SM *h, int from, int to) {
  D3SMENTRY *e;
  int x, z;

  for (z = 1; z < h->size - 1; z++) {
    e = &h->entries[h->size * z + 1];
    for (x = 1; x < h->size - 1; x++, e++) {
      if (e->type == from &&
          (e[-h->size].type == from || e[-h->size].type == to) &&
          (e[h->size].type == from || e[h->size].type == to) &&
          (e[-1].type == from || e[-1].type == to) &&
          (e[1].type == from || e[1].type == to))
        e->type = to;
    }
  }
}
/* 0x45e620, (re)builds the map from the terrain and the objects of the default scene.
   tl:0x450350: the TL's does not move the camera, transforms nothing and leaves the triangles to d3sm_ShadowCB.
   Draft (tl): the three corner[3] sums load corner[2] first (the image: ax / ay / az), and the callback is the exe's
   d3sm_ShadowCB. The d3 polish pass tried (= control): the sums' operands swapped or parenthesized, ax / ay / az
   assigned in statements of their own or after o in corner[1]'s sums, declared first in the block or at the
   function's top; round 16: a zero index on corner[2] (`corner[i - i + 2]`), `(&corner[2])->x`, and
   `corner[3].x = ax; corner[3].x += corner[2].x` (all one code), a D3VECTOR for ax / ay / az (104). */

void d3sm_Build(D3SM *h, D3FLMAP *t) {
  D3VECTOR4 pos;
  D3VECTOR rot;
  float uv[3][2];
  unsigned char hs[3];
  D3VECTOR4 box[2];
  float f, lo, hi;
  int top, bot;
  int i, j, k, radius, last;
  D3TRI *tri;
  D3SMENTRY *e;

  if (!h || h->size <= 0 || !h->data || !d3_pCamera)
    return;
/* the TL's (tl:0x450350): world space, nothing transformed here, no busy count */
  box[0].x = 1e10f;
  box[0].y = 1e10f;
  box[0].z = 1e10f;
  box[1].x = -1e10f;
  box[1].y = -1e10f;
  box[1].z = -1e10f;
  d3_ForEachObject(d3_DefaultScene, 0, 0x40, (D3OBJECTCB)d3sm_BoundsCB, box);
  if (h->entries) {
    D3_ZERO(h->entries, h->size * h->size * sizeof(D3SMENTRY));
    for (i = 0, e = h->entries; i < h->size * h->size; i++, e++)
      e->type = 1;
  }
  if (t) {
    D3VECTOR4 corner[8];
    D3VECTOR4 mn;
    D3VECTOR4 mx;
    D3VECTOR4 o;
    D3VECTOR4 d;
    float ax, ay, az;

    top = 0;
    bot = 0xff;
    for (i = 0; i < 8; i++) {
      for (k = 0; k < 8; k++) {
        top = max(top, t->tiles[i][k].hmax);
        bot = min(bot, t->tiles[i][k].hmin);
      }
    }
    top -= bot;
    o.x = bot * t->yAxisX + t->orgx;
    o.y = bot * t->hscale + t->orgy;
    o.z = bot * t->yAxisZ + t->orgz;
    corner[0].x = o.x;
    corner[0].y = o.y;
    corner[0].z = o.z;
    f = (float)t->size;
    corner[1].x = (ax = f * t->scale) + o.x;
    corner[1].y = (ay = f * t->xAxisY) + o.y;
    corner[1].z = (az = f * t->xAxisZ) + o.z;
    corner[2].x = f * t->zAxisX + o.x;
    corner[2].y = f * t->zAxisY + o.y;
    corner[2].z = f * t->negScale + o.z;
    corner[3].x = corner[2].x + ax;
    corner[3].y = corner[2].y + ay;
    corner[3].z = corner[2].z + az;
    d.x = top * t->yAxisX;
    d.y = top * t->hscale;
    d.z = top * t->yAxisZ;
    for (i = 0; i < 4; i++) {
      corner[i + 4].x = d.x + corner[i].x;
      corner[i + 4].y = d.y + corner[i].y;
      corner[i + 4].z = d.z + corner[i].z;
    }
    mn.x = 1e10f;
    mn.y = 1e10f;
    mn.z = 1e10f;
    mx.x = -1e10f;
    mx.y = -1e10f;
    mx.z = -1e10f;
    for (i = 0; i < 8; i++) {
      mn.x = min(mn.x, corner[i].x);
      mn.y = min(mn.y, corner[i].y);
      mn.z = min(mn.z, corner[i].z);
      mx.x = max(mx.x, corner[i].x);
      mx.y = max(mx.y, corner[i].y);
      mx.z = max(mx.z, corner[i].z);
    }
    box[0].y = min(box[0].y, mn.y);
    box[1].y = max(box[1].y, mx.y);
    box[0].x = mn.x;
    box[1].x = mx.x;
    box[0].z = mn.z;
    box[1].z = mx.z;
  }
  h->origin.y = (box[0].y + 1.0f);
  h->origin.x = box[0].x;
  h->origin.z =
      box[1]
          .z; /* z runs from the far edge: origin at the maximum, a negative cell (0x45ea01 / 0x45ea27) */
  h->cell.x = (box[1].x - box[0].x) / ((float)h->size - 1.75f);
  h->cell.y = (box[1].y - box[0].y) * (1.0f / 253.0f);
  h->cell.z = (box[0].z - box[1].z) / ((float)h->size - 1.75f);
/* the TL's d3sm_ShadowCB works out the radius */
  if (t)
    d3sm_Sample(t, h);
  else
    D3_ZERO(h->data, h->size * h->size);
  /* the TL's d3sm_ShadowCB (tl:0x44fa90) rasterizes each object's triangles itself: no sort */
  d3_ForEachObject(d3_DefaultScene, 0, 0x40, (D3OBJECTCB)d3sm_ShadowCB, h);
  if (h->entries) {
    d3sm_Replace(h, 0xb, 0xc);
    for (i = 0; i < h->size; i++) {
      h->entries[i].type = 0xd;
      h->entries[(h->size - 1) * h->size + i].type = 0xd;
      h->entries[h->size * i].type = 0xd;
      h->entries[h->size * (i + 1) - 1].type = 0xd;
    }
  }
}
/* 0x45eeb0, size < 0: shadow map (no ground types) */

D3SM *d3sm_Create(D3FLMAP *t, int size, int mask) {
/* the TL's (tl:0x4507c0) prints nothing and returns h, 0 when size is 0 (esi pushed in
                        the prologue: h is live from the start) */
  D3SM *h = 0;

  if (size) {
    h = mem_Alloc(sizeof(D3SM), "d3_sm:Create");
    h->mask = mask;
    h->size = abs(size);
    h->data = mem_Alloc(h->size * h->size, "d3_sm:CreateHeight");
    if (size > 0)
      h->entries = mem_Alloc(h->size * h->size * sizeof(D3SMENTRY),
                             "d3_sm:CreateEntries");
    else
      h->entries = 0;
    if (h->data)
      d3sm_Build(h, t);
  }
  return h;
}
/* 0x45ef60, frees a height map with its entries and data; prints "d3sm_Destroy(shadow)" when it is the
   global d3sm_Shadow map */

void d3sm_Destroy(D3SM *h) {
  if (h) {
/* the TL's (tl:0x450850) prints nothing */
    if (h->entries) {
      mem_Free(h->entries);
      h->entries = 0;
    }
    if (h->data) {
      mem_Free(h->data);
      h->data = 0;
    }
    mem_Free(h);
  }
}
/* 0x45efc0, the cell nearest to (x, z) (in rings of growing distance) with a real ground type */

char d3sm_FindGround(D3SM *h, int x, int z, int *ox, int *oz) {
  int r = 0, xx, zz, x1, z1, w;

  if (h && h->entries && ox && oz && h->size > 0) {
    do {
      z1 = min(h->size - 1, z + r);
      for (zz = max(0, z - r); zz <= z1; zz++) {
        w = r - abs(z - zz);
        x1 = min(h->size - 1, x + w);
        for (xx = max(0, x - w); xx <= x1; xx++) {
          if (zz >= 0 && zz < h->size && xx >= 0 && xx < h->size &&
              h->entries[zz * h->size + xx].type != 0 &&
              h->entries[zz * h->size + xx].type != 0xd) {
            *ox = xx;
            *oz = zz;
            return 1;
          }
        }
      }
      r++;
    } while (r < h->size);
  }
  return 0;
}
/* 0x45f100, world position of map vertex (x, z) */
char d3sm_GetVertex(D3SM *h, int x, int z, D3VECTOR *out) {
  if (h && x >= 0 && x < h->size && z >= 0 && z < h->size) {
    out->x = x * h->cell.x + h->origin.x;
    out->y = h->data[h->size * z + x] * h->cell.y + h->origin.y;
    out->z = z * h->cell.z + h->origin.z;
    return 1;
  }
  return 0;
}
/* 0x45f170, cell of pos and (h != 0) the interpolated height there */

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 38's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d3sm_GetVertex and d3_GetHeightAt) are ours, the
   minimum that has the fitted key (176, 6): 37 stores through p, 6 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3_sm_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  p[11] = a;
  p[12] = a;
  p[13] = a;
  p[14] = a;
  p[15] = a;
  p[16] = a;
  p[17] = a;
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
}
char d3_GetHeightAt(D3SM *h, D3VECTOR *pos, int *px, int *pz, float *py) {
  int x, z;
  float y, yz, yx;

  if (h) {
    x = (int)((pos->x - h->origin.x) / h->cell.x);
    z = (int)((pos->z - h->origin.z) / h->cell.z);
    if (x >= 0 && x < h->size && z >= 0 && z < h->size && px && pz) {
      *px = x;
      *pz = z;
      if (py) {
        y = (h->data[h->size * z + x] + 0.5f) * h->cell.y + h->origin.y;
        yz = (h->data[(z + 1 & h->size - 1) * h->size + x] + 0.5f) * h->cell.y +
             h->origin.y;
        yx = (h->data[h->size * z + (x + 1 & h->size - 1)] + 0.5f) * h->cell.y +
             h->origin.y;
        *py =
            (yz - y) * ((pos->z - (z * h->cell.z + h->origin.z)) / h->cell.z) +
            (yx - y) * ((pos->x - (x * h->cell.x + h->origin.x)) / h->cell.x) +
            y;
      }
      return 1;
    }
  }
  return 0;
}
/* tl:0x450b90 (the exe's 0x45f2b0), the map cell under the screen point (sx, sy): steps along the view ray. The
   TL's walk is shorter than the exe's: it stops at the first step off the map (no 0.75 / 1.75 margin) and takes the
   cell by truncation, no + 0.5 (tl:0x450d51 .. 0x450e40: (int)p.z then (int)p.x for the height read) */

char d3sm_Pick(D3SM *h, int sx, int sy, int *px, int *pz) {
  D3MATRIX m;
  D3VECTOR4 s, p,
      d; /* the screen point, the camera position and the ray, in cells */
  float step;
  int ix, iz;

  if (!h)
    return 0;
  p.x = d3_pCamera->pos.x - h->origin.x;
  p.y = d3_pCamera->pos.y - h->origin.y;
  p.z = d3_pCamera->pos.z - h->origin.z;
  p.x /= h->cell.x;
  p.y /= h->cell.y;
  p.z /= h->cell.z;
  s.x = (sx - d3_XCenter) / d3_ScaleXVal;
  s.y = (sy - d3_flCentreY) / d3e_ScaleY;
  d3_MatTranspose(&d3_pCamera->matrix, &m);
  d.x = m._21 * s.y + m._11 * s.x + m._31;
  d.y = m._22 * s.y + m._12 * s.x + m._32;
  d.z = m._23 * s.y + m._13 * s.x + m._33;
  d.x /= h->cell.x;
  d.y /= h->cell.y;
  d.z /= h->cell.z;
  if (fabs(d.x) < 0.0001f && fabs(d.z) < 0.0001f) {
    ix = (int)p.x;
    iz = (int)p.z;
    if (d.y > 0.0f && h->data[h->size * iz + ix] < p.y)
      return 0;
    *px = ix;
    *pz = iz;
    return 1;
  }
  step = 1.0f / (float)max(fabs(d.x), fabs(d.z));
  d.x *= step;
  d.y *= step;
  d.z *= step;
  while (p.x >= 0.0f) {
    if (!(p.x < h->size && p.z >= 0.0f && p.z < h->size))
      return 0;
    if (h->data[(int)p.z * h->size + (int)p.x] >= p.y) {
      *px = (int)p.x;
      *pz = (int)p.z;
      return 1;
    }
    p.x += d.x;
    p.y += d.y;
    p.z += d.z;
  }
  return 0;
}
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 38's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after d3sm_Pick, the unit's last function) are ours, the
   minimum that has the fitted key (16, 1): 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3_sm_2(int *p, int a) {
  gm_GoodBld[0] = a;
}
