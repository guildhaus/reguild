/* d3_fl.c (GildeGold_TL.exe) -- the TL's d3_fl (tl:0x4346a0..0x43ad60, between d3_event and d3_interface): src/d3_fl.c
   with the ground drawn by Direct3D 8. None of the exe's texture cache, blenders or tile rasterizer is in the image:
   each tile keeps, per tile type, a D3DX mesh of the cells of that type alone and one of the cells it shares with
   other types (d3fl_BuildLayers, "d3fl:UniqueIndices" / "d3fl:BlendIndices"), drawn with the type's texture and
   the vertices' alpha (d3fl_DrawTiles); the map keeps the types' textures (tex[8]) and per point texture
   coordinates ("d3fl:TexUVs"). The water of a tile is a vertex and an index buffer of its own (d3fl_PrepareWater,
   d3fl_DrawWater). Map loading, the divide and light maps, the water regions, map_Pick / map_Region and
   d3fl_FarDist are the exe's. Names are ours. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include "d8_vesa.h"
/* d3.h declares it with the exe's parameters */
#define d3_SetBlendState d3_SetBlendState_exe
#include "d3.h"
#undef d3_SetBlendState
/* d3_fl.h and d3_engine.h declare the exe's d3fl_Init (4 parameters) */
#define d3fl_Init d3fl_Init_exe
#include "d3_engine.h"
#include "d3_fl.h"
#undef d3fl_Init
#include "d3_light.h"
#include "d3_vec.h"
#include "bmp.h"
#include "mem.h"
#include "ts_texture.h"
#include "vfs.h"
#include "ch.h"

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided);  /* tl:0x4307d0, d3_scene */
char *tex_FindFile(char *name);                 /* tl, ts_texture */
extern D3DVIEWPORT8 d3d_Viewport;               /* tl:0xff7ae0, d3_d3d */
extern D3DXMATRIX d3d_Projection;               /* tl:0xff7b00, d3_d3d */
extern int d3_DrawnVerts_ari3;                  /* tl:0xff7aac, d3_engine */
extern unsigned int d3_SortCount_cnt;           /* tl:0xfe7908, d3_engine */

/* a ground or water vertex (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1) */
typedef struct D3FLVERT {
  float x, y, z;
  DWORD color;
  float u, v;
} D3FLVERT;
#define D3FL_FVF (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1)

/* a map point's texture coordinates (map->lightofs, "d3fl:TexUVs") are a D3FLUV (d3_fl.h) */

void d3fl_BuildLayers(D3FLMAP *map); /* tl:0x435210 */

/* tl:0x4346a0, releases the tiles' D3D resources: the water vertex buffers and the type meshes (the device reset,
   d3_DeflateScene) */
void d3fl_FreeTiles(D3FLMAP *map) {
  D3FLTILE *t;
  D3FLLAYER *l;
  int i, j, k;

  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++) {
      t = &map->tiles[j][i];
      if (t->water && t->wvb) {
        d8_RefCount = t->wvb->lpVtbl->Release(t->wvb);
        t->wvb = 0;
      }
      for (k = 0, l = t->layers; k < 8; k++, l++) {
        if (l->unique) {
          d8_RefCount = l->unique->lpVtbl->Release(l->unique);
          l->unique = 0;
        }
        if (l->blend) {
          d8_RefCount = l->blend->lpVtbl->Release(l->blend);
          l->blend = 0;
        }
      }
    }
}
/* tl:0x434740, creates the tiles' D3D resources: a water tile's dynamic vertex buffer and the type meshes with
   their index (and blend attribute) buffers, then fills the vertices (d3fl_MakeLight). The attribute pointer a is
   a block local (its slot below the layer pointer's, ebp-0xc, tl:0x4348d7). */
void d3fl_Inflate(D3FLMAP *map) {
  D3FLTILE *t;
  D3FLLAYER *l;
  void *p;
  int i, j, k;

  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++) {
      t = &map->tiles[j][i];
      if (t->water && !t->wvb)
        d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, t->nwpoints * sizeof(D3FLVERT),
                                              D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC, D3FL_FVF, D3DPOOL_DEFAULT,
                                              &t->wvb);
      for (k = 0, l = t->layers; k < 8; k++, l++) {
        if (l->unique) {
          d8_RefCount = l->unique->lpVtbl->Release(l->unique);
          l->unique = 0;
        }
        if (l->nUniqueFaces > 0 && l->nUniqueVerts > 0) {
          D3DXCreateMeshFVF(l->nUniqueFaces, l->nUniqueVerts, D3DXMESH_VB_WRITEONLY | D3DXMESH_VB_DYNAMIC | D3DXMESH_IB_MANAGED | D3DXMESH_IB_WRITEONLY, D3FL_FVF,
                            d8_Device, &l->unique);
          l->unique->lpVtbl->LockIndexBuffer(l->unique, 0, (BYTE **)&p);
          D3FL_COPY_TO(p, l->uniqueIdx, l->nUniqueFaces * 3 * sizeof(WORD));
          l->unique->lpVtbl->UnlockIndexBuffer(l->unique);
        }
        if (l->blend) {
          d8_RefCount = l->blend->lpVtbl->Release(l->blend);
          l->blend = 0;
        }
        if (l->nBlendFaces > 0 && l->nBlendVerts > 0) {
          D3DXCreateMeshFVF(l->nBlendFaces, l->nBlendVerts, D3DXMESH_VB_WRITEONLY | D3DXMESH_VB_DYNAMIC | D3DXMESH_IB_MANAGED | D3DXMESH_IB_WRITEONLY, D3FL_FVF,
                            d8_Device, &l->blend);
          l->blend->lpVtbl->LockIndexBuffer(l->blend, 0, (BYTE **)&p);
          D3FL_COPY_TO(p, l->blendIdx, l->nBlendFaces * 3 * sizeof(WORD));
          l->blend->lpVtbl->UnlockIndexBuffer(l->blend);
          if (l->blendAttr) {
            DWORD *a;

            l->blend->lpVtbl->LockAttributeBuffer(l->blend, D3DLOCK_DISCARD, &a);
            D3FL_COPY_TO(a, l->blendAttr, l->nBlendFaces * sizeof(DWORD));
            l->blend->lpVtbl->UnlockAttributeBuffer(l->blend);
          }
        }
      }
    }
  d3fl_MakeLight(map);
}
/* tl:0x434980 */
void d3fl_SetMips(char on) {
  d3fl_Mips = on;
}
/* tl:0x434990, d3_Init's: the mip mode and the tile shift of the maps loaded later */
void d3fl_Init(char mips, char shift) {
  d3fl_Mips = mips;
  d3fl_MapShift = shift;
}
/* empty in the TL: d3_Shutdown calls the empty functions' survivor in its place (tl:0x43257c) */
void d3fl_Exit(void) {
}
/* tl:0x4349b0, frees a floor map and everything it owns: the types' textures, every tile's meshes and buffers (and
   its water data), the height / type / water / light / uv arrays, the regions' textures and the divide arrays,
   then the map itself */
void d3fl_FreeMap(D3FLMAP *map) {
  int i, j, k;

  for (i = 0; i < 8; i++)
    if (map->tex[i])
      tex_Release(map->tex[i]);
  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++) {
      if (map->tiles[j][i].water) {
        mem_Free(map->tiles[j][i].wregions);
        map->tiles[j][i].wregions = 0;
        mem_Free(map->tiles[j][i].wtregs);
        map->tiles[j][i].wtregs = 0;
        if (map->tiles[j][i].wib) {
          d8_RefCount = map->tiles[j][i].wib->lpVtbl->Release(map->tiles[j][i].wib);
          map->tiles[j][i].wib = 0;
        }
        if (map->tiles[j][i].wvb) {
          d8_RefCount = map->tiles[j][i].wvb->lpVtbl->Release(map->tiles[j][i].wvb);
          map->tiles[j][i].wvb = 0;
        }
      }
      for (k = 0; k < 8; k++) {
        if (map->tiles[j][i].layers[k].unique) {
          d8_RefCount = map->tiles[j][i].layers[k].unique->lpVtbl->Release(map->tiles[j][i].layers[k].unique);
          map->tiles[j][i].layers[k].unique = 0;
        }
        if (map->tiles[j][i].layers[k].blend) {
          d8_RefCount = map->tiles[j][i].layers[k].blend->lpVtbl->Release(map->tiles[j][i].layers[k].blend);
          map->tiles[j][i].layers[k].blend = 0;
        }
        if (map->tiles[j][i].layers[k].uniqueVerts) {
          mem_Free(map->tiles[j][i].layers[k].uniqueVerts);
          map->tiles[j][i].layers[k].uniqueVerts = 0;
        }
        if (map->tiles[j][i].layers[k].blendVerts) {
          mem_Free(map->tiles[j][i].layers[k].blendVerts);
          map->tiles[j][i].layers[k].blendVerts = 0;
        }
        if (map->tiles[j][i].layers[k].uniqueIdx) {
          mem_Free(map->tiles[j][i].layers[k].uniqueIdx);
          map->tiles[j][i].layers[k].uniqueIdx = 0;
        }
        if (map->tiles[j][i].layers[k].blendIdx) {
          mem_Free(map->tiles[j][i].layers[k].blendIdx);
          map->tiles[j][i].layers[k].blendIdx = 0;
        }
        if (map->tiles[j][i].layers[k].blendAttr) {
          mem_Free(map->tiles[j][i].layers[k].blendAttr);
          map->tiles[j][i].layers[k].blendAttr = 0;
        }
      }
    }
  if (map->height) {
    mem_Free(map->height);
    map->height = 0;
  }
  if (map->types) {
    mem_Free(map->types);
    map->types = 0;
  }
  if (map->water) {
    mem_Free(map->water);
    map->water = 0;
  }
  if (map->light) {
    mem_Free(map->light);
    map->light = 0;
  }
  if (map->lightofs) {
    mem_Free(map->lightofs);
    map->lightofs = 0;
  }
  if (map->regions) {
    for (i = 0; i < map->nregions; i++)
      tex_Release(map->regions[i].tex);
    mem_Free(map->regions);
    map->regions = 0;
  }
  for (i = 0; i < 3; i++)
    if (map->divide[i]) {
      mem_Free(map->divide[i]);
      map->divide[i] = 0;
    }
  mem_Free(map);
}
/* tl:0x434be0, marks the map dirty and every tile's lod invalid (-1), so the next use recomputes them */

void d3fl_Invalidate(D3FLMAP *map) {
  int i, j;

  map->dirty = 1;
  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++)
      map->tiles[j][i].lod = -1;
}
/* tl:0x434c20, flood fill */

void d3fl_Fill(unsigned char *map, int size, int x, int y, unsigned char from,
               unsigned char to) {
  map[y * size + x] = to;
  if (x + 1 < size && map[y * size + x + 1] == from)
    d3fl_Fill(map, size, x + 1, y, from, to);
  if (x - 1 >= 0 && map[y * size + x - 1] == from)
    d3fl_Fill(map, size, x - 1, y, from, to);
  if (y + 1 < size && map[(y + 1) * size + x] == from)
    d3fl_Fill(map, size, x, y + 1, from, to);
  if (y - 1 >= 0 && map[(y - 1) * size + x] == from)
    d3fl_Fill(map, size, x, y - 1, from, to);
}
/* tl:0x434d30, the index of a tile's water point at x, y in its vertex buffer, or -1; a row's region byte still
   0xff gets flag (unsigned: the compare takes the -1 of idx in al) */

int d3fl_WaterPoint(D3FLTILE *t, int x, int y, char flag) {
  int idx = -1;
  D3FLWREG *r;

  if (t && t->wregions) {
    for (r = t->wregions; r->y >= 0; r++)
      if (y == r->y && x >= r->x0 && x <= r->x1) {
        if (r->flag == 0xff)
          r->flag = flag;
        idx = r->idx - r->x0 + x;
        break;
      }
  }
  return idx;
}
/* tl:0x434d90, linear ramp from v0 at p[a] to v1 at p[b] */

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d3fl_WaterPoint and d3fl_Ramp) are ours, the
   minimum that has the fitted key (64, 1): 12 stores through p, 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3_fl_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
}
void d3fl_Ramp(unsigned char *p, int a, int b, unsigned char v0,
               unsigned char v1) {
  float step = (float)(v1 - v0) / (b - a);
  float f = v0;
  int i;

  for (i = a; i <= b; i++) {
    p[i] = (unsigned char)(f + 0.5f);
    f += step;
  }
}
/* tl:0x434e00, 1 if all map points of the (n + 1)^2 square at x, y have the same tile type */

char d3fl_SameType(D3FLMAP *map, int x, int y, int n) {
  int i, j;
  unsigned char t = 0xff;

  for (j = y; j <= y + n; j++)
    for (i = x; i <= x + n; i++) {
      int k = (i & map->mask) + (j & map->mask) * map->size;

      if (t == 0xff)
        t = map->types[k];
      else if (t != map->types[k])
        return 0;
    }
  return 1;
}
/* tl:0x434e90, the divide maps: per map quad, which diagonal splits it (bit 7) and whether all its
   corners have the same tile type (bit 6); then the height range of each tile.
   The level loop's divide store after d3fl_SameType (tl:0x43505a) takes the image's registers once the level-0
   pass counts its columns with j (round 18; with x: the other order, 28 bytes). The d3 polish pass had swept the exe's dead probe blocks below: the first block's product lines
   70..94 and the second block's 0..40 (only the present 82 + 1 keep the layout; nothing reaches the image's
   order); 0..63 dummy externs: no change */

void d3fl_MakeDivide(D3FLMAP *map) {
  unsigned char step[3] = {1, 2, 4};
  unsigned int mask = map->mask;
  int size = map->size;
  int x, y, l, s, n, i, j;
  unsigned int x1, y1;
  unsigned char *h;
  unsigned char mn, mx, v;
  int k;

  /* @original a disabled water-aware form of the level-0 pass. Its text is ours, not recovered: the original
     function holds statements that leave no code. Their IL is counted in C2's symbol ids, and the ids order
     the operands of the live sums (notes/vc6-matching.md, "Operand order of commutative ops"): the level
     loop's `y1 + x * s` (the original's in-place `add edi,ecx`) needs y1 to be a local of the SECOND locals'
     block (32 local ids in front of it) and the x * s induction temporary's id far enough from it, and the
     tile loop's `map->height[idx]` (`[ecx+esi]`) needs the index temporary's id past the 0x400 wrap.
     Measured with dead probes (c2ids.py --acct / --raw): the level-0 pass is written inline (its `(x + 1) &
     mask` a pure CSE temporary, which is what lets the mask reload lead the block ahead of the map->height
     load), and it needs 104 blocks of 32 C1 expression temporaries (the live code has 13; the 82 + 1
     product lines give exactly that, 103 or 105 lose the pass): the optimizer's temporaries then start at
     0xd20. The first locals' block must hold y, x, n, h and i in this order of first reference (the `= 0`
     lines; i ahead of j orders the tile loop's two reloads) and end with the level loop's s and size, so
     that y1 and x1 open the second block: this block's fourteen locals (e1, e2 are only counted). That
     second block lies behind the C1 blocks in front of the level loop, one per product line: 83 lines
     would put it at id 0x800, where the hash wraps to 0 and y1 loses to the x * s temp, so one line stands
     in a second disabled block behind the level loop (y1 = 0x7e0; 1..40 lines there all give the
     original's code). */
  if (0) {
    int h00, h01, h10, h11, w00, w01, w10, w11, d0, d1, lo, hi, e1, e2;

    y = x = n = 0;
    h = 0;
    i = 0;
    for (j = 0; j < size; j++)
      for (i = 0; i < size; i++) {
        e1 = j;
        e2 = j;
        h00 = map->height[(j & mask) * size + (i & mask)];
        h01 = map->height[(j & mask) * size + ((i + 1) & mask)];
        h10 = map->height[((j + 1) & mask) * size + (i & mask)];
        h11 = map->height[((j + 1) & mask) * size + ((i + 1) & mask)];
        w00 = map->water ? map->water[(j & mask) * size + (i & mask)] : 0;
        w01 = map->water ? map->water[(j & mask) * size + ((i + 1) & mask)] : 0;
        w10 = map->water ? map->water[((j + 1) & mask) * size + (i & mask)] : 0;
        w11 = map->water ? map->water[((j + 1) & mask) * size + ((i + 1) & mask)] : 0;
        d0 = abs(h00 + w00 - h11 - w11) * 2 + abs(w00 - w11) + abs(h00 - h11);
        d1 = abs(h01 + w01 - h10 - w10) * 2 + abs(w01 - w10) + abs(h01 - h10);
        i = map->height[i + 1] * map->height[j + 1] + map->height[i - 1] * map->height[j - 1];
        i = map->height[i + 2] * map->height[j + 2] + map->height[i - 2] * map->height[j - 2];
        i = map->height[i + 3] * map->height[j + 3] + map->height[i - 3] * map->height[j - 3];
        i = map->height[i + 4] * map->height[j + 4] + map->height[i - 4] * map->height[j - 4];
        i = map->height[i + 5] * map->height[j + 5] + map->height[i - 5] * map->height[j - 5];
        i = map->height[i + 6] * map->height[j + 6] + map->height[i - 6] * map->height[j - 6];
        i = map->height[i + 7] * map->height[j + 7] + map->height[i - 7] * map->height[j - 7];
        i = map->height[i + 8] * map->height[j + 8] + map->height[i - 8] * map->height[j - 8];
        i = map->height[i + 9] * map->height[j + 9] + map->height[i - 9] * map->height[j - 9];
        i = map->height[i + 10] * map->height[j + 10] + map->height[i - 10] * map->height[j - 10];
        i = map->height[i + 11] * map->height[j + 11] + map->height[i - 11] * map->height[j - 11];
        i = map->height[i + 12] * map->height[j + 12] + map->height[i - 12] * map->height[j - 12];
        i = map->height[i + 13] * map->height[j + 13] + map->height[i - 13] * map->height[j - 13];
        i = map->height[i + 14] * map->height[j + 14] + map->height[i - 14] * map->height[j - 14];
        i = map->height[i + 15] * map->height[j + 15] + map->height[i - 15] * map->height[j - 15];
        i = map->height[i + 16] * map->height[j + 16] + map->height[i - 16] * map->height[j - 16];
        i = map->height[i + 17] * map->height[j + 17] + map->height[i - 17] * map->height[j - 17];
        i = map->height[i + 18] * map->height[j + 18] + map->height[i - 18] * map->height[j - 18];
        i = map->height[i + 19] * map->height[j + 19] + map->height[i - 19] * map->height[j - 19];
        i = map->height[i + 20] * map->height[j + 20] + map->height[i - 20] * map->height[j - 20];
        i = map->height[i + 21] * map->height[j + 21] + map->height[i - 21] * map->height[j - 21];
        i = map->height[i + 22] * map->height[j + 22] + map->height[i - 22] * map->height[j - 22];
        i = map->height[i + 23] * map->height[j + 23] + map->height[i - 23] * map->height[j - 23];
        i = map->height[i + 24] * map->height[j + 24] + map->height[i - 24] * map->height[j - 24];
        i = map->height[i + 25] * map->height[j + 25] + map->height[i - 25] * map->height[j - 25];
        i = map->height[i + 26] * map->height[j + 26] + map->height[i - 26] * map->height[j - 26];
        i = map->height[i + 27] * map->height[j + 27] + map->height[i - 27] * map->height[j - 27];
        i = map->height[i + 28] * map->height[j + 28] + map->height[i - 28] * map->height[j - 28];
        i = map->height[i + 29] * map->height[j + 29] + map->height[i - 29] * map->height[j - 29];
        i = map->height[i + 30] * map->height[j + 30] + map->height[i - 30] * map->height[j - 30];
        i = map->height[i + 31] * map->height[j + 31] + map->height[i - 31] * map->height[j - 31];
        i = map->height[i + 32] * map->height[j + 32] + map->height[i - 32] * map->height[j - 32];
        i = map->height[i + 33] * map->height[j + 33] + map->height[i - 33] * map->height[j - 33];
        i = map->height[i + 34] * map->height[j + 34] + map->height[i - 34] * map->height[j - 34];
        i = map->height[i + 35] * map->height[j + 35] + map->height[i - 35] * map->height[j - 35];
        i = map->height[i + 36] * map->height[j + 36] + map->height[i - 36] * map->height[j - 36];
        i = map->height[i + 37] * map->height[j + 37] + map->height[i - 37] * map->height[j - 37];
        i = map->height[i + 38] * map->height[j + 38] + map->height[i - 38] * map->height[j - 38];
        i = map->height[i + 39] * map->height[j + 39] + map->height[i - 39] * map->height[j - 39];
        i = map->height[i + 40] * map->height[j + 40] + map->height[i - 40] * map->height[j - 40];
        i = map->height[i + 41] * map->height[j + 41] + map->height[i - 41] * map->height[j - 41];
        i = map->height[i + 42] * map->height[j + 42] + map->height[i - 42] * map->height[j - 42];
        i = map->height[i + 43] * map->height[j + 43] + map->height[i - 43] * map->height[j - 43];
        i = map->height[i + 44] * map->height[j + 44] + map->height[i - 44] * map->height[j - 44];
        i = map->height[i + 45] * map->height[j + 45] + map->height[i - 45] * map->height[j - 45];
        i = map->height[i + 46] * map->height[j + 46] + map->height[i - 46] * map->height[j - 46];
        i = map->height[i + 47] * map->height[j + 47] + map->height[i - 47] * map->height[j - 47];
        i = map->height[i + 48] * map->height[j + 48] + map->height[i - 48] * map->height[j - 48];
        i = map->height[i + 49] * map->height[j + 49] + map->height[i - 49] * map->height[j - 49];
        i = map->height[i + 50] * map->height[j + 50] + map->height[i - 50] * map->height[j - 50];
        i = map->height[i + 51] * map->height[j + 51] + map->height[i - 51] * map->height[j - 51];
        i = map->height[i + 52] * map->height[j + 52] + map->height[i - 52] * map->height[j - 52];
        i = map->height[i + 53] * map->height[j + 53] + map->height[i - 53] * map->height[j - 53];
        i = map->height[i + 54] * map->height[j + 54] + map->height[i - 54] * map->height[j - 54];
        i = map->height[i + 55] * map->height[j + 55] + map->height[i - 55] * map->height[j - 55];
        i = map->height[i + 56] * map->height[j + 56] + map->height[i - 56] * map->height[j - 56];
        i = map->height[i + 57] * map->height[j + 57] + map->height[i - 57] * map->height[j - 57];
        i = map->height[i + 58] * map->height[j + 58] + map->height[i - 58] * map->height[j - 58];
        i = map->height[i + 59] * map->height[j + 59] + map->height[i - 59] * map->height[j - 59];
        i = map->height[i + 60] * map->height[j + 60] + map->height[i - 60] * map->height[j - 60];
        i = map->height[i + 61] * map->height[j + 61] + map->height[i - 61] * map->height[j - 61];
        i = map->height[i + 62] * map->height[j + 62] + map->height[i - 62] * map->height[j - 62];
        i = map->height[i + 63] * map->height[j + 63] + map->height[i - 63] * map->height[j - 63];
        i = map->height[i + 64] * map->height[j + 64] + map->height[i - 64] * map->height[j - 64];
        i = map->height[i + 65] * map->height[j + 65] + map->height[i - 65] * map->height[j - 65];
        i = map->height[i + 66] * map->height[j + 66] + map->height[i - 66] * map->height[j - 66];
        i = map->height[i + 67] * map->height[j + 67] + map->height[i - 67] * map->height[j - 67];
        i = map->height[i + 68] * map->height[j + 68] + map->height[i - 68] * map->height[j - 68];
        i = map->height[i + 69] * map->height[j + 69] + map->height[i - 69] * map->height[j - 69];
        i = map->height[i + 70] * map->height[j + 70] + map->height[i - 70] * map->height[j - 70];
        i = map->height[i + 71] * map->height[j + 71] + map->height[i - 71] * map->height[j - 71];
        i = map->height[i + 72] * map->height[j + 72] + map->height[i - 72] * map->height[j - 72];
        i = map->height[i + 73] * map->height[j + 73] + map->height[i - 73] * map->height[j - 73];
        i = map->height[i + 74] * map->height[j + 74] + map->height[i - 74] * map->height[j - 74];
        i = map->height[i + 75] * map->height[j + 75] + map->height[i - 75] * map->height[j - 75];
        i = map->height[i + 76] * map->height[j + 76] + map->height[i - 76] * map->height[j - 76];
        i = map->height[i + 77] * map->height[j + 77] + map->height[i - 77] * map->height[j - 77];
        i = map->height[i + 78] * map->height[j + 78] + map->height[i - 78] * map->height[j - 78];
        i = map->height[i + 79] * map->height[j + 79] + map->height[i - 79] * map->height[j - 79];
        i = map->height[i + 80] * map->height[j + 80] + map->height[i - 80] * map->height[j - 80];
        i = map->height[i + 81] * map->height[j + 81] + map->height[i - 81] * map->height[j - 81];
        i = map->height[i + 82] * map->height[j + 82] + map->height[i - 82] * map->height[j - 82];
        lo = min(min(h00 + w00, h01 + w01), min(h10 + w10, h11 + w11));
        hi = max(max(h00 + w00, h01 + w01), max(h10 + w10, h11 + w11));
        map->tiles[j * 8 / size][i * 8 / size].hmin =
            min(map->tiles[j * 8 / size][i * 8 / size].hmin, lo);
        map->tiles[j * 8 / size][i * 8 / size].hmax =
            max(map->tiles[j * 8 / size][i * 8 / size].hmax, hi);
        map->tiles[j * 8 / size][i * 8 / size].lod =
            max(map->tiles[j * 8 / size][i * 8 / size].lod, hi - lo);
        map->divide[0][j * size + i] =
            ((d0 <= d1) << 1 | d3fl_SameType(map, i, j, 1)) << 6;
      }
  }
  n = size;
  /* the level-0 pass counts its columns with j, not x (round 18, climb.py: ours; with x 28 bytes of the level
     loop's registers differ) */
  for (y = 0; y < n; y++) {
    for (j = 0; j < n; j++) {
      map->divide[0][y * n + j] =
          ((abs(map->height[y * n + j] - map->height[((y + 1) & mask) * n + ((j + 1) & mask)]) <=
            abs(map->height[y * n + ((j + 1) & mask)] - map->height[((y + 1) & mask) * n + j]))
               << 1 |
           d3fl_SameType(map, j, y, 1))
          << 6;
    }
  }
  for (l = 1; l < 3; l++) {
    s = step[l];
    n = map->size / s;
    for (y = 0; y < n; y++) {
      for (x = 0; x < n; x++) {
        int size = map->size;

        y1 = ((y * s + s) & mask) * size;
        x1 = (x * s + s) & mask;
        h = map->height;
        map->divide[l][y * n + x] =
            ((abs(h[(y * size + x) * s] - h[y1 + x1]) <=
              abs(h[y * s * size + x1] - h[y1 + x * s]))
                 << 1 |
             d3fl_SameType(map, x * s, y * s, s))
            << 6;
      }
    }
  }
  /* @original the rest of the disabled block above: its C1 temporaries count for the optimizer's ids but, behind
     the level loop, not for the id of the second locals' block (y1, x1) */
  if (0) {
    i = map->height[i + 1] * map->height[j + 1] + map->height[i - 1] * map->height[j - 1];
  }
  d3fl_PrepareWater(map);
  for (y = 0; y < 8; y++)
    for (x = 0; x < 8; x++) {
      mx = 0;
      mn = 0xff;
      i = map->n * x;
      j = map->n * y;
      for (l = 0; l <= map->n; l++)
        for (k = 0, x1 = i; k++ <= map->n; x1++) {
          /* @original: the zero index l - l keeps this height load a value
             of its own (made after the index), so its hash wins and the
             index sum is [esi+ecx]; it folds to map->height later */
          v = (&map->height)[l - l][(x1 & mask) + ((j + l) & mask) * map->size];
          if (mx <= v)
            mx = v;
          if (mn >= v)
            mn = v;
          if (map->water && (v = map->water[(x1 & mask) + ((j + l) & mask) * map->size]) > 0) {
            if (mx <= v)
              mx = v;
            if (mn >= v)
              mn = v;
          }
        }
      map->tiles[y][x].hmax = mx;
      map->tiles[y][x].hmin = mn;
      map->tiles[y][x].lod = -1;
    }
  map->jitter = 0.05f;
  map->uvScale = 0.25f;
  d3fl_BuildLayers(map);
  d3fl_Inflate(map);
  map->dirty = 1;
}
/* tl:0x435210, builds every tile's type layers (the inputs of d3fl_Inflate's meshes): bit 7 of the level-0 divide
   map from the types at the cell's corners, then per tile the set of base types (mode 1) whose blend cells can be
   drawn opaque at the least overdraw (the mask search), and per type the vertices (map index, alpha in the top
   byte; random texture coordinates inside the tile, "d3fl:TexUVs") and triangles of its cells: the cells with that
   type at all four corners (unique) and those with it at one to three corners (blend). blendVerts is freed
   twice, as in the image (tl:0x43560c / 0x435628). 
   The corner tests index map->types per row (tl:0x4353f3 / 0x435731: the row below recomputed as (y + 1) *
   size + x, the row's first byte a CSE in a frame slot), no cell pointer.
   The layer's counts are cleared nBlendVerts first (tl:0x4355eb, the chain written from nUniqueFaces).
   What the image proves (round 14): the cell's diagonal is bit 7 of the divide byte tested with & 0x80 (`cmp
   byte ptr [..], 0; jns` at tl:0x435e2a / 0x43660a, a signed `< 0` gives jge); the texture coordinates are
   stored through map->lightofs read again per store (`mov reg, [esi + 0x20]` at tl:0x435a6f), no local; the
   jitter term is ((float)rand() / RAND_MAX) * ju * 2 (fmul 1/32767, fmul ju, fadd st(0), st at tl:0x435a4f; without
   the parentheses VC6 folds 2 / RAND_MAX into one constant); the mode loop indexes layers[k] like the loop
   before it (the image keeps the first loop's start address for it: `mov eax, ecx` at tl:0x435582); the blend
   part sets nv before blendAdd (tl:0x435f02); a base type's added cell sets attr[0] before attr[1] (tl:0x4365d6).
   The image's frame (round 22) says which values are separate variables: the unique and the blend vertex
   counts (n, nb: tl:0x43581d at [ebp - 0x20] with v00, tl:0x435f09 at [ebp - 0x3c]), the vertex index of each
   pass (nv, nbv), the overdraw loop's type counter (i, k's slot [ebp - 0x34], tl:0x4353cc), and the blend pass's
   own idx / xlim / ylim (bidx, bxlim, bylim); nunique / nblend are cleared beside the count chain, nblend's slot
   first (tl:0x4355e5 [ebp - 0x44], 0x4355e8 [ebp - 0x1c]: `nunique = nblend = 0`).
   The overdraw loop's rows (round 58) are a counter of their own (u): its row temporaries take other slots than
   the cell loop's (tl:0x4353e2 [ebp - 0x58] / 0x4353e5 [ebp - 0x50] against tl:0x435713 [ebp - 0x50] / 0x43571d
   [ebp - 0x58]), so the two loops' (row + x) address and type byte are four temporaries, not two shared ones
   (with y in both loops c2frame lists them as one pair, count 5 / 4, in [ebp - 0x20] / [ebp - 0x14]). The name
   u is ours; the cost loop's y / x are code-neutral either way. m is set and stepped before i (m at
   [ebp - 0x4c] with idx, tl:0x4353c9 / 0x435497; i in k's slot): with i first, i reaches its count (4) first,
   takes [ebp - 0x4c] and m goes to k's slot. The unique pass steps idx in both arms of the diagonal test (the
   tail merge joins the two `add 6`; c2frame counts both, so idx lists ahead of m and opens [ebp - 0x4c] for it;
   the blend pass's single `bidx += 6` is neutral).
   The mask search runs its body under `if (m == 0)` (round 41): with `if (m) continue;` the edge of the continue
   is the loop step's first predecessor, the step joins the loop head's allocation region and mask keeps one
   register piece (edi) over head and step; with the body nested the step joins the cost test's region, mask is
   cut there and lives in memory at the step, its head piece in eax with the reload on the back edge (tl:0x43531f,
   the `jmp` over it at tl:0x43531d) as in the image.
   Draft (registers only, every frame slot the image's): the (n + 1) temporary of the vertex sums in edx where
   the image has ecx (tl:0x4359a9 / 0x4360b7), v10 in ecx in the blend pass where the image keeps it in memory
   (ours reloads it at +0xfe9, before tl:0x4361f7). Probes (round 58): n+1 above the v00 / v10 def pieces of the
   later passes and the blend v10 piece unprofitable give the image's whole register skeleton; no source form
   found (notes/tl-layout-deferred.md, round 58). Round 59 measured the three decisions (tools/c2dag/c2prio.py
   race): n+1's priority (ours 1536 = 3 references * 2 * P 8 * w 32, from pass 1) must lie in 2560..4095 in the
   unique pass and in 3200..3599 in the blend pass (7 references at P 8 = 3584 is in both), and the blend v10
   piece's savings (192) must be 0; no single other queue insert of the 549 matters. No spelling of the two
   sums gives n+1 another reference count with this code (notes, round 59). Round 89: the three decisions are
   one fact about the two sums. When both are built in scratch temporaries and stored to the slots (measured
   with stores through `*(volatile int *)&v00` / `&v10`, a probe, not applied), n+1 is the block's only
   candidate and takes ecx, v10 has no register piece and the blend pass reads `inc ecx`: the blend pass is
   then the image's and the unique pass differs in one instruction (the first compare's two reloads take ecx /
   edx the other way round, tl:0x4359c7). No plain spelling leaves both sums in scratch temporaries (notes,
   round 89; `c2prio.py il` shows which a spelling gives). */

void d3fl_BuildLayers(D3FLMAP *map) {
  D3FLLAYER *R;
  unsigned char *mat, *ovr, *best;
  int *vmap;
  WORD *idx, *bidx;
  DWORD *attr;
  unsigned char *c;
  int x, y, u, tx, ty, i, k, m, mask, bestmask, cost, bestcost;
  int nunique, nblend, nv, n, nb, nbv, xlim, ylim, bxlim, bylim, v00, v10;
  float ju, jv, jbu, jbv;

  for (ty = 0; ty < map->size - 1; ty++)
    for (tx = 0; tx < map->size - 1; tx++) {
      if (map->types[ty * map->size + tx] != map->types[(ty + 1) * map->size + tx + 1])
        map->divide[0][ty * map->size + tx] |= 0x80;
      else if (map->types[ty * map->size + tx + 1] != map->types[(ty + 1) * map->size + tx])
        map->divide[0][ty * map->size + tx] &= 0x7f;
    }
  mat = mem_Alloc(map->n * map->n, "d3fl:MaterialSubMap");
  ovr = mem_Alloc(map->n * map->n, "d3fl:OverDrawSubMap");
  best = mem_Alloc(map->n * map->n, "d3fl:BestOverDrawSubMap");
  vmap = mem_Alloc((map->n + 1) * (map->n + 1) * sizeof(int), "d3fl:VertexSubMap");
  for (ty = 0; ty < 8; ty++)
    for (tx = 0; tx < 8; tx++) {
      bestmask = -1;
      bestcost = 0x40000000;
      for (mask = 1; mask < 0x100 && bestcost > 0; mask++) {
        /* only the types with a texture */
        for (m = mask, k = 0; m > 0; m >>= 1, k++)
          if ((m & 1) == 1 && !map->tex[k])
            break;
        if (m == 0) {
          D3_ZERO_AT(ovr, map->n * map->n);
          for (u = map->n * ty; u < min(map->size - 1, (ty + 1) * map->n); u++)
            for (x = map->n * tx; x < min(map->size - 1, (tx + 1) * map->n); x++)
              for (m = mask, i = 0; i < 8; m >>= 1, i++) {
                if ((map->types[u * map->size + x] == i || map->types[u * map->size + x + 1] == i ||
                     map->types[(u + 1) * map->size + x] == i || map->types[(u + 1) * map->size + x + 1] == i) &&
                    (map->types[u * map->size + x] != i || map->types[u * map->size + x + 1] != i ||
                     map->types[(u + 1) * map->size + x] != i || map->types[(u + 1) * map->size + x + 1] != i)) {
                  ovr[(u - map->n * ty) * map->n + x - map->n * tx] |= 0x10;
                  if ((m & 1) == 1)
                    ovr[(u - map->n * ty) * map->n + x - map->n * tx]++;
                }
              }
          cost = 0;
          for (y = 0; y < map->n && cost < 0x40000000; y++)
            for (x = 0, c = &ovr[y * map->n]; x < map->n; x++, c++)
              if ((*c & 0x10) == 0x10) {
                if (!(*c & 0xf)) {
                  cost = 0x40000000;
                  break;
                }
                cost += (*c & 0xf) - 1;
              }
          if (cost < bestcost) {
            bestcost = cost;
            bestmask = mask;
            D3FL_COPY_CV(best, ovr, map->n * map->n);
          }
        }
      }
      for (k = 0; k < 8; k++)
        map->tiles[ty][tx].layers[k].mode = 2;
      if (bestcost < 0x40000000)
        for (m = bestmask, k = 0; m > 0; m >>= 1, k++)
          map->tiles[ty][tx].layers[k].mode = (m & 1) == 1 ? 1 : 2;
      for (k = 0; k < 8; k++) {
        R = &map->tiles[ty][tx].layers[k];
        nunique = nblend = 0;
        R->nUniqueFaces = R->nBlendFaces = R->nUniqueVerts = R->nBlendVerts = 0;
        if (R->uniqueVerts) {
          mem_Free(R->uniqueVerts);
          R->uniqueVerts = 0;
        }
        if (R->blendVerts) {
          mem_Free(R->blendVerts);
          R->blendVerts = 0;
        }
        if (R->blendVerts) {
          mem_Free(R->blendVerts);
          R->blendVerts = 0;
        }
        if (R->uniqueIdx) {
          mem_Free(R->uniqueIdx);
          R->uniqueIdx = 0;
        }
        if (R->blendIdx) {
          mem_Free(R->blendIdx);
          R->blendIdx = 0;
        }
        if (R->blendAttr) {
          mem_Free(R->blendAttr);
          R->blendAttr = 0;
        }
        /* the cells of type k: 1 all four corners, 2 one to three */
        D3_ZERO_AT(mat, map->n * map->n);
        for (y = map->n * ty; y < min(map->size - 1, (ty + 1) * map->n); y++)
          for (x = map->n * tx; x < min(map->size - 1, (tx + 1) * map->n); x++) {
            if (map->types[y * map->size + x] == k && map->types[y * map->size + x + 1] == k &&
                map->types[(y + 1) * map->size + x] == k && map->types[(y + 1) * map->size + x + 1] == k) {
              mat[(y - map->n * ty) * map->n + x - map->n * tx] = 1;
              nunique++;
            } else if (map->types[y * map->size + x] == k || map->types[y * map->size + x + 1] == k ||
                       map->types[(y + 1) * map->size + x] == k || map->types[(y + 1) * map->size + x + 1] == k) {
              mat[(y - map->n * ty) * map->n + x - map->n * tx] = 2;
              nblend++;
            }
          }
        if (nunique > 0) {
          /* four vertices a cell, less the ones shared with the next cells */
          n = nunique * 4;
          D3FL_FILL(vmap, -1, (map->n + 1) * (map->n + 1) * sizeof(int));
          for (y = 0; y < map->n; y++)
            for (x = 0; x < map->n; x++)
              if (mat[y * map->n + x] == 1) {
                if (x < map->n - 1 && y < map->n - 1 && mat[y * map->n + x + 1] == 1 &&
                    mat[(y + 1) * map->n + x] == 1)
                  n -= 3;
                else if (x < map->n - 1 && mat[y * map->n + x + 1] == 1)
                  n -= 2;
                else if (y < map->n - 1 && mat[(y + 1) * map->n + x] == 1)
                  n -= 2;
                else if (x < map->n - 1 && y < map->n - 1 && mat[(y + 1) * map->n + x + 1] == 1)
                  n--;
              }
          R->nUniqueVerts = n;
          R->uniqueVerts = mem_Alloc(n * sizeof(DWORD), "d3fl:UniqueVertexIndices");
          R->nUniqueFaces = nunique * 2;
          idx = R->uniqueIdx = mem_Alloc(R->nUniqueFaces * 3 * sizeof(WORD), "d3fl:UniqueIndices");
          xlim = tx == 7 ? map->n - 4 : map->n;
          ylim = ty == 7 ? map->n - 4 : map->n;
          nv = 0;
          R->nUniqueFaces = 0;
          for (y = 0; y < ylim; y++)
            for (x = 0; x < xlim; x++)
              if (mat[y * map->n + x] == 1) {
                v00 = y * (map->n + 1) + x;
                v10 = (y + 1) * (map->n + 1) + x;
                if (vmap[v00] == -1) {
                  R->uniqueVerts[nv] = (map->n * ty + y) * map->size + x + map->n * tx + 0xff000000;
                  vmap[v00] = nv++;
                  ju = x == 0 ? 0 : map->jitter;
                  jv = y == 0 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x].u =
                      ((float)rand() / RAND_MAX) * ju * 2 + (map->n * tx + x) * map->uvScale - ju;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x].v =
                      ((float)rand() / RAND_MAX) * jv * 2 + (map->n * ty + y) * map->uvScale - jv;
                }
                if (vmap[v00 + 1] == -1) {
                  R->uniqueVerts[nv] = (map->n * ty + y) * map->size + x + map->n * tx + 1 + 0xff000000;
                  vmap[v00 + 1] = nv++;
                  ju = x == map->n - 1 ? 0 : map->jitter;
                  jv = y == 0 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x + 1].u =
                      ((float)rand() / RAND_MAX) * ju * 2 + (map->n * tx + x + 1) * map->uvScale - ju;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x + 1].v =
                      ((float)rand() / RAND_MAX) * jv * 2 + (map->n * ty + y) * map->uvScale - jv;
                }
                if (vmap[v10] == -1) {
                  R->uniqueVerts[nv] = (map->n * ty + y + 1) * map->size + x + map->n * tx + 0xff000000;
                  vmap[v10] = nv++;
                  ju = x == 0 ? 0 : map->jitter;
                  jv = y == map->n - 1 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x].u =
                      ((float)rand() / RAND_MAX) * ju * 2 + (map->n * tx + x) * map->uvScale - ju;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x].v =
                      ((float)rand() / RAND_MAX) * jv * 2 + (map->n * ty + y + 1) * map->uvScale - jv;
                }
                if (vmap[v10 + 1] == -1) {
                  R->uniqueVerts[nv] = (map->n * ty + y + 1) * map->size + x + map->n * tx + 1 + 0xff000000;
                  vmap[v10 + 1] = nv++;
                  ju = x == map->n - 1 ? 0 : map->jitter;
                  jv = y == map->n - 1 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x + 1].u =
                      ((float)rand() / RAND_MAX) * ju * 2 + (map->n * tx + x + 1) * map->uvScale - ju;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x + 1].v =
                      ((float)rand() / RAND_MAX) * jv * 2 + (map->n * ty + y + 1) * map->uvScale - jv;
                }
                if (map->divide[0][(map->n * ty + y) * map->size + map->n * tx + x] & 0x80) {
                  idx[0] = vmap[v00];
                  idx[1] = vmap[v00 + 1];
                  idx[2] = vmap[v10];
                  idx[3] = vmap[v10];
                  idx[4] = vmap[v00 + 1];
                  idx[5] = vmap[v10 + 1];
                  idx += 6;
                } else {
                  idx[0] = vmap[v10];
                  idx[1] = vmap[v00];
                  idx[2] = vmap[v10 + 1];
                  idx[3] = vmap[v10 + 1];
                  idx[4] = vmap[v00];
                  idx[5] = vmap[v00 + 1];
                  idx += 6;
                }
                R->nUniqueFaces += 2;
              }
          R->nUniqueVerts = nv;
        }
        if (nblend > 0) {
          nb = nblend * 4;
          R->blendAdd = 0;
          D3FL_FILL(vmap, -1, (map->n + 1) * (map->n + 1) * sizeof(int));
          for (y = 0; y < map->n; y++)
            for (x = 0; x < map->n; x++)
              if (mat[y * map->n + x] == 2) {
                if (x < map->n - 1 && y < map->n - 1 && mat[y * map->n + x + 1] == 2 &&
                    mat[(y + 1) * map->n + x] == 2)
                  nb -= 3;
                else if (x < map->n - 1 && mat[y * map->n + x + 1] == 2)
                  nb -= 2;
                else if (y < map->n - 1 && mat[(y + 1) * map->n + x] == 2)
                  nb -= 2;
                else if (x < map->n - 1 && y < map->n - 1 && mat[(y + 1) * map->n + x + 1] == 2)
                  nb--;
              }
          R->nBlendVerts = nb;
          R->blendVerts = mem_Alloc(nb * sizeof(DWORD), "d3fl:BlendVertexIndices");
          R->nBlendFaces = nblend * 2;
          bidx = R->blendIdx = mem_Alloc(R->nBlendFaces * 3 * sizeof(WORD), "d3fl:BlendIndices");
          attr = R->blendAttr = mem_Alloc(R->nBlendFaces * sizeof(DWORD), "d3fl:BlendAttributes");
          bxlim = tx == 7 ? map->n - 4 : map->n;
          bylim = ty == 7 ? map->n - 4 : map->n;
          nbv = 0;
          R->nBlendFaces = 0;
          for (y = 0; y < bylim; y++)
            for (x = 0; x < bxlim; x++)
              if (mat[y * map->n + x] == 2) {
                v00 = y * (map->n + 1) + x;
                v10 = (y + 1) * (map->n + 1) + x;
                if (vmap[v00] == -1) {
                  R->blendVerts[nbv] =
                      (map->types[(map->n * ty + y) * map->size + map->n * tx + x] == k ? 0xff000000 : 0) + (map->n * ty + y) * map->size + map->n * tx + x;
                  vmap[v00] = nbv++;
                  jbu = x == 0 ? 0 : map->jitter;
                  jbv = y == 0 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x].u =
                      ((float)rand() / RAND_MAX) * jbu * 2 + (map->n * tx + x) * map->uvScale - jbu;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x].v =
                      ((float)rand() / RAND_MAX) * jbv * 2 + (map->n * ty + y) * map->uvScale - jbv;
                }
                if (vmap[v00 + 1] == -1) {
                  R->blendVerts[nbv] =
                      (map->types[(map->n * ty + y) * map->size + map->n * tx + x + 1] == k ? 0xff000000 : 0) + (map->n * ty + y) * map->size + map->n * tx + x + 1;
                  vmap[v00 + 1] = nbv++;
                  jbu = x == map->n - 1 ? 0 : map->jitter;
                  jbv = y == 0 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x + 1].u =
                      ((float)rand() / RAND_MAX) * jbu * 2 + (map->n * tx + x + 1) * map->uvScale - jbu;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y) * map->size + map->n * tx + x + 1].v =
                      ((float)rand() / RAND_MAX) * jbv * 2 + (map->n * ty + y) * map->uvScale - jbv;
                }
                if (vmap[v10] == -1) {
                  R->blendVerts[nbv] =
                      (map->types[(map->n * ty + y + 1) * map->size + map->n * tx + x] == k ? 0xff000000 : 0) + (map->n * ty + y + 1) * map->size + map->n * tx + x;
                  vmap[v10] = nbv++;
                  jbu = x == 0 ? 0 : map->jitter;
                  jbv = y == map->n - 1 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x].u =
                      ((float)rand() / RAND_MAX) * jbu * 2 + (map->n * tx + x) * map->uvScale - jbu;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x].v =
                      ((float)rand() / RAND_MAX) * jbv * 2 + (map->n * ty + y + 1) * map->uvScale - jbv;
                }
                if (vmap[v10 + 1] == -1) {
                  R->blendVerts[nbv] =
                      (map->types[(map->n * ty + y + 1) * map->size + map->n * tx + x + 1] == k ? 0xff000000 : 0) + (map->n * ty + y + 1) * map->size + map->n * tx + x + 1;
                  vmap[v10 + 1] = nbv++;
                  jbu = x == map->n - 1 ? 0 : map->jitter;
                  jbv = y == map->n - 1 ? 0 : map->jitter;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x + 1].u =
                      ((float)rand() / RAND_MAX) * jbu * 2 + (map->n * tx + x + 1) * map->uvScale - jbu;
                  ((D3FLUV *)map->lightofs)[(map->n * ty + y + 1) * map->size + map->n * tx + x + 1].v =
                      ((float)rand() / RAND_MAX) * jbv * 2 + (map->n * ty + y + 1) * map->uvScale - jbv;
                }
                /* a base type's cell another type overdraws: drawn once more, added (subset 1) */
                if (R->mode == 1 && (best[y * map->n + x] & 0xf) > 1) {
                  best[y * map->n + x]--;
                  attr[0] = 1;
                  attr[1] = 1;
                  R->blendAdd = 1;
                }
                attr += 2;
                if (map->divide[0][(map->n * ty + y) * map->size + map->n * tx + x] & 0x80) {
                  bidx[0] = vmap[v00];
                  bidx[1] = vmap[v00 + 1];
                  bidx[2] = vmap[v10];
                  bidx[3] = vmap[v10];
                  bidx[4] = vmap[v00 + 1];
                  bidx[5] = vmap[v10 + 1];
                } else {
                  bidx[0] = vmap[v10];
                  bidx[1] = vmap[v00];
                  bidx[2] = vmap[v10 + 1];
                  bidx[3] = vmap[v10 + 1];
                  bidx[4] = vmap[v00];
                  bidx[5] = vmap[v00 + 1];
                }
                bidx += 6;
                R->nBlendFaces += 2;
              }
          if (!R->blendAdd) {
            mem_Free(R->blendAttr);
            R->blendAttr = 0;
          }
          R->nBlendVerts = nbv;
        }
      }
    }
  mem_Free(vmap);
  mem_Free(ovr);
  mem_Free(best);
  mem_Free(mat);
}
/* tl:0x436740, finds the water tile type ("WASSER"), builds the water height map, its regions and the water
   strips of the tiles, their index buffers (the triangles region by region, "d3fl:TileRegions") and the size of
   their vertex buffers (d3fl_Inflate creates them). The exe's d3fl_PrepareWater (src/d3_fl.c) with the software
   renderer's points and polygons replaced by the index buffer; the TL's new locals are block locals of the tile
   block, the region loops count rows with j and columns with i like the rest of the function (round 57: the
   evidence at each place). */

void d3fl_PrepareWater(D3FLMAP *map) {
  char msg[256];
  char buf[64];
  unsigned char *mask, *cmask;
  D3FLREGION *regs;
  TSTEXTURE *tex;
  D3FLTILE *t;
  D3FLWREG *r;
  D3TEXFLAGS f;
  unsigned char seen[256];
  int oldn, i, j, x, y, k, x0, x1, y1, np, npoly, first, left, pos;
  unsigned char found, in, instrip, v, h0, h1, q;
  int tx, ty;

  oldn = map->nregions;
  map->nregions = 0;
  if (map->watertype == 0xff)
    for (tx = 0; tx < 8; tx++) {
      strcpy(buf, map->typenames[tx]);
      strupr(buf);
      if (strstr(buf, "WASSER")) {
        map->watertype = tx;
        break;
      }
    }
  for (y = 0; y < 8; y++)
    for (x = 0; x < 8; x++)
      map->tiles[y][x].water = 0;
  if (map->watertype < 0xff) {
    found = 0;
    mask = mem_Alloc(map->size * map->size, "d3_fl:Water(water_mask)");
    for (y = 0; y < map->size - 4; y++)
      for (x = 0; x < map->size - 4; x++) {
        k = map->size * y + x;
        if (map->types[k] == map->watertype) {
          found = 1;
          ty = y / map->n;
          tx = x / map->n;
          map->tiles[ty][tx].water = 1;
          if (y % map->n == 0 && y > 0)
            map->tiles[ty - 1][tx].water = 1;
          if (x % map->n == 0 && x > 0)
            map->tiles[ty][tx - 1].water = 1;
          if (x % map->n == 0 && x > 0 && y % map->n == 0 && y > 0)
            map->tiles[ty - 1][tx - 1].water = 1;
          mask[k] = 0xff;
          mask[map->size * y + ((x - 1) & map->mask)] = 0xff;
          mask[map->size * y + ((x + 1) & map->mask)] = 0xff;
          mask[((y - 1) & map->mask) * map->size + ((x - 1) & map->mask)] =
              0xff;
          mask[((y - 1) & map->mask) * map->size + x] = 0xff;
          mask[((y - 1) & map->mask) * map->size + ((x + 1) & map->mask)] =
              0xff;
          mask[((y + 1) & map->mask) * map->size + ((x - 1) & map->mask)] =
              0xff;
          mask[((y + 1) & map->mask) * map->size + x] = 0xff;
          mask[((y + 1) & map->mask) * map->size + ((x + 1) & map->mask)] =
              0xff;
        }
      }
    if (found) {
      if (map->water) {
        for (k = 0; k < map->size * map->size; k++) {
          map->water[k] &= mask[k];
          if (mask[k] == 0xff && !map->water[k])
            map->water[k] = 0xff;
        }
      } else {
        map->water = mem_Alloc(map->size * map->size, "d3_fl:Water(height)");
        D3_COPY(map->water, mask, map->size * map->size);
      }
      /* ramps from the shore height into the water, row by row */
      for (j = 0; j < map->size; j++) {
        in = 0;
        for (i = 0; i < map->size; i++) {
          k = map->size * j + i;
          v = map->water[k];
          if (map->water[k] == 0xff && !in) {
            in = 1;
            x0 = i;
            if (i > 0 && map->water[k - 1] > 0)
              h0 = max(1, map->water[k - 1]);
            else
              h0 = max(1, map->height[k] - 2);
          } else if (v != 0xff && in) {
            in = 0;
            if (v > 0)
              h1 = max(1, v);
            else
              h1 = max(1, map->height[k - 1] - 2);
            d3fl_Ramp(&map->water[map->size * j], x0, i - 1, h0, h1);
          }
        }
        if (in) {
          h1 = max(1, map->height[(j + 1) * map->size - 1] - 2);
          d3fl_Ramp(&map->water[map->size * j], x0, map->size - 1, h0, h1);
        }
      }
      /* diagonals of the quads at the shore */
      for (j = 0; j < map->size; j++)
        for (i = 0; i < map->size; i++) {
          /* the water corners of the quad as bits: (i, j) 8, (i, j + 1) 4, (i + 1, j) 2, (i + 1, j + 1) 1 */
          q = map->types[map->size * j + i] == map->watertype;
          q = q * 2 | map->types[((j + 1) & map->mask) * map->size + i] ==
                          map->watertype;
          q = q * 2 | map->types[map->size * j + ((i + 1) & map->mask)] ==
                          map->watertype;
          q *= 2;
          switch (q |
                  (unsigned char)(map->types[((j + 1) & map->mask) * map->size +
                                             ((i + 1) & map->mask)] ==
                                  map->watertype)) {
          case 2:
          case 4:
          case 6:
          case 11:
          case 13:
            map->divide[0][map->size * j + i] &= 0x7f;
            break;
          case 1:
          case 7:
          case 8:
          case 9:
          case 14:
            map->divide[0][map->size * j + i] |= 0x80;
            break;
          }
        }
      /* regions: connected quads with water at all four corners */
      cmask = mem_Alloc(map->size * map->size, "d3_fl:Water(CalcRegions)");
      D3FL_FILL(cmask, 0xff, map->size * map->size);
      /* rows j, columns i (the exe's loops count rows with i): the walk entries of these counters put the
         t->wtregs load's address temporary at the image's residue, which orders `[edi + edx]` in the
         TileRegions stores (tl:0x43768b, 0x4376a8, 0x4376c1, 0x4376d6) */
      for (j = 0; j < map->size - 1; j++)
        for (i = 0; i < map->size - 1; i++) {
          if (cmask[map->size * j + i] == 0xff &&
              map->water[map->size * j + i] > 0 &&
              map->water[(j + 1) * map->size + i] > 0 &&
              map->water[map->size * j + i + 1] > 0 &&
              map->water[(j + 1) * map->size + i + 1] > 0)
            cmask[map->size * j + i] = 0xfe;
        }
      for (j = 0; j < map->size - 1; j++)
        for (i = 0; i < map->size - 1; i++)
          if (cmask[map->size * j + i] == 0xfe)
            d3fl_Fill(cmask, map->size, i, j, 0xfe, map->nregions++);
      if (map->nregions != oldn) {
        regs = mem_Alloc(map->nregions * sizeof(D3FLREGION),
                         "d3_fl:Water(Regions)");
        if (oldn > map->nregions)
          D3FL_COPY_TO(regs, map->regions, map->nregions * sizeof(D3FLREGION))
        else {
          first = 0;
          if (oldn > 0) {
            D3FL_COPY_TO(regs, map->regions, oldn * sizeof(D3FLREGION));
            first = oldn;
          }
          if (!(tex = tex_Find("EF_WASS_06A_2T_W_AN0"))) {
            f.all = 0;
            f.b[0] = 0xac;
            if (tex = tex_Load("EF_WASS_06A_2T_W_AN0", f, 0, 0))
              tex_Reload(tex);
          }
          for (j = first; j < map->nregions; j++) {
            regs[j].tex = regs[j].tex2 = tex;
            if (tex) {
              regs[j].flags = tex->flags;
              /* @original the test reads first, not j (cmp of the first slot with nregions - 1 in
                 every pass): each new region adds a reference unless only the last one is new */
              if (first < map->nregions - 1)
                tex_AddRef(tex, 1);
            } else
              regs[j].flags.all = 0;
            regs[j].f14 = 63.0f;
            regs[j].speed[0] = 0.023f;
            regs[j].speed[1] = 0.02f;
            regs[j].speed[2] = 0.027f;
            regs[j].speed[3] = 0.03f;
            regs[j].amp[0] = 1.0f;
            regs[j].amp[1] = 1.0f;
            regs[j].amp[2] = 1.0f;
            regs[j].amp[3] = 31.0f;
            regs[j].scrollSpeedU = 0;
            regs[j].scrollSpeedV = 0;
            regs[j].time = d3_Time;
            regs[j].vOfs = 0;
            regs[j].uOfs = 0;
            regs[j].wavePhase[0] = 0;
            regs[j].wavePhase[1] = 0;
            regs[j].wavePhase[2] = 0;
            regs[j].wavePhase[3] = 0;
          }
        }
        if (map->regions) {
          mem_Free(map->regions);
          map->regions = 0;
        }
        map->regions = regs;
      }
      /* water strips, points and polygons of the tiles */
      for (j = 0; j < 8; j++)
        for (i = 0; i < 8; i++)
          if (map->tiles[j][i].water) {
            /* @original block locals (the TL's additions to the exe's function). ip's address goes to Lock:
               declared at function scope its slot conflicts with every other local, while the image's
               [ebp - 0x24] holds ip, h0 and regs (tl:0x4373c6, 0x436ac6, 0x436ff5); with the ints here too the
               seen loop's row bound and column start get the image's slots ([ebp - 8] / [ebp - 0x2c],
               tl:0x4372f4 / 0x437302). */
            WORD *ip;
            int n, reg, nidx, start, vmin, vmax, i0, i1, i2;

            t = &map->tiles[j][i];
            if (!t->wregions)
              t->wregions = mem_Alloc(map->n * map->n / 2 * sizeof(D3FLWREG),
                                      "d3_fl:Water(strips)");
            r = t->wregions;
            np = 0;
            npoly = 0;
            y1 = j == 7 ? map->size - 4 : (j + 1) * map->n;
            for (y = map->n * j; y <= y1; y++) {
              instrip = 0;
              x1 = i == 7 ? map->size - 4 : (i + 1) * map->n;
              for (x = map->n * i; x <= x1; x++) {
                k = (y & map->mask) * map->size + (x & map->mask);
                if (!instrip) {
                  if (map->water[k] > 0 &&
                      ((y < (j + 1) * map->n && x < (i + 1) * map->n &&
                        cmask[k] < 0xff) ||
                       (y > map->n * j && cmask[k - map->size] < 0xff) ||
                       (x > map->n * i && cmask[k - 1] < 0xff))) {
                    instrip = 1;
                    r->y = y;
                    r->x0 = x;
                    r->idx = np;
                    r->flag = 0xff;
                  }
                } else if (!map->water[k]) {
                  instrip = 0;
                  r->x1 = x - 1;
                  if (r->x0 < r->x1) {
                    np += r->x1 - r->x0 + 1;
                    r++;
                  }
                }
                if (y < (j + 1) * map->n && x < (i + 1) * map->n &&
                    cmask[k] < 0xff)
                  npoly += 2;
              }
              if (instrip) {
                r->x1 = (i + 1) * map->n;
                if (r->x0 < r->x1) {
                  np += r->x1 - r->x0 + 1;
                  r++;
                }
              }
            }
            r->y = -1;
            if (t->wvb && t->nwpoints != np) {
              d8_RefCount = t->wvb->lpVtbl->Release(t->wvb);
              t->wvb = 0;
            }
            t->nwpoints = np;
            if (t->wib && t->nwpolys != npoly) {
              d8_RefCount = t->wib->lpVtbl->Release(t->wib);
              t->wib = 0;
            }
            t->nwpolys = npoly;
            if (!t->wib)
              d8_Device->lpVtbl->CreateIndexBuffer(d8_Device, npoly * 3 * sizeof(WORD), D3DUSAGE_WRITEONLY,
                                                   D3DFMT_INDEX16, D3DPOOL_MANAGED, &t->wib);
            /* the regions in the tile, one index range each */
            D3_ZERO(seen, sizeof(seen));
            n = 0;
            for (y = map->n * j; y < (j + 1) * map->n; y++)
              for (x = map->n * i; x < (i + 1) * map->n; x++) {
                k = cmask[(y & map->mask) * map->size + (x & map->mask)];
                if (!seen[k]) {
                  seen[k] = 1;
                  /* unsigned: jae at tl:0x437340 */
                  if ((unsigned)k < 0xff)
                    n++;
                }
              }
            if (t->wtregs && t->nwtregs != n) {
              mem_Free(t->wtregs);
              t->wtregs = 0;
            }
            t->nwtregs = n;
            if (!t->wtregs)
              t->wtregs = mem_Alloc(n * sizeof(D3FLTREG), "d3fl:TileRegions");
            nidx = 0;
            t->wib->lpVtbl->Lock(t->wib, 0, 0, (BYTE **)&ip, 0);
            /* the regions below 0xff (cmask's no-water mark): the row offset stops at
               0x156a8 = 0xff * 0x158 (tl:0x4376ef) */
            for (reg = 0, n = 0; reg < 0xff; reg++)
              if (seen[reg]) {
                start = nidx;
                vmin = 0x40000000;
                vmax = 0;
                for (y = map->n * j; y < (j + 1) * map->n; y++)
                  for (x = map->n * i; x < (i + 1) * map->n; x++) {
                    k = (y & map->mask) * map->size + (x & map->mask);
                    if (cmask[k] == reg) {
                      i0 = d3fl_WaterPoint(t, x, y, cmask[k]);
                      i1 = d3fl_WaterPoint(t, x + 1, y + 1, cmask[k]);
                      i2 = d3fl_WaterPoint(t, x, y + 1, cmask[k]);
                      vmin = min(i0, min(i1, min(i2, vmin)));
                      vmax = max(i0, max(i1, max(i2, vmax)));
                      ip[0] = i0;
                      ip[1] = i1;
                      ip[2] = i2;
                      i0 = d3fl_WaterPoint(t, x, y, cmask[k]);
                      i1 = d3fl_WaterPoint(t, x + 1, y, cmask[k]);
                      i2 = d3fl_WaterPoint(t, x + 1, y + 1, cmask[k]);
                      vmin = min(i0, min(i1, min(i2, vmin)));
                      vmax = max(i0, max(i1, max(i2, vmax)));
                      ip[3] = i0;
                      ip[4] = i1;
                      ip[5] = i2;
                      ip += 6;
                      nidx += 6;
                    }
                  }
                t->wtregs[n].start = start;
                t->wtregs[n].nprims = (nidx - start) / 3;
                t->wtregs[n].vmin = vmin;
                t->wtregs[n].nverts = vmax - vmin + 1;
                t->wtregs[n].region = &map->regions[reg];
                n++;
              }
            t->wib->lpVtbl->Unlock(t->wib);
            /* left: the rows the buffer holds, pos: r's index in it */
            left = map->n * map->n / 2;
            pos = 0;
            r = t->wregions;
            while (r->y != -1)
              if (r->flag == 0xff) {
                sprintf(msg,
                        "PrepareFloorWater: removed region @ %i:[%i - %i] idx "
                        "%i (hsize = %i)",
                        r->y, r->x0, r->x1, r->idx, map->size);
                memmove(r, r + 1, (left - pos - 1) * sizeof(D3FLWREG));
                left--;
              } else {
                r++;
                pos++;
              }
          }
      mem_Free(cmask);
    } else {
      map->watertype = 0xff;
    }
    mem_Free(mask);
  }
  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++)
      if (!map->tiles[j][i].water) {
        if (map->tiles[j][i].wregions) {
          mem_Free(map->tiles[j][i].wregions);
          map->tiles[j][i].wregions = 0;
        }
        if (map->tiles[j][i].wtregs) {
          mem_Free(map->tiles[j][i].wtregs);
          map->tiles[j][i].wtregs = 0;
        }
        if (map->tiles[j][i].wib) {
          d8_RefCount = map->tiles[j][i].wib->lpVtbl->Release(map->tiles[j][i].wib);
          map->tiles[j][i].wib = 0;
        }
        if (map->tiles[j][i].wvb) {
          d8_RefCount = map->tiles[j][i].wvb->lpVtbl->Release(map->tiles[j][i].wvb);
          map->tiles[j][i].wvb = 0;
        }
      }
  if (map->watertype == 0xff) {
    if (map->regions) {
      for (i = 0; i < map->nregions; i++)
        tex_Release(map->regions[i].tex);
      mem_Free(map->regions);
      map->regions = 0;
    }
    map->nregions = 0;
    if (map->water) {
      mem_Free(map->water);
      map->water = 0;
    }
  }
  map->dirty = 1;
}

typedef struct D3FLLIGHTCTX {
  D3FLMAP *map;
  D3OBJECT *light;
} D3FLLIGHTCTX;

/* tl:0x437900, d3_ForEachObject callback of d3fl_MakeLight: finds the sun (type 7) and marks the map
   points lit by the other lights (bit 7 of the light map) */
char d3fl_LightCB(D3OBJECT *obj, void *ctx) {
  D3FLMAP *map;
  D3VECTOR4 pos;
  float h, r, d, t, q;
  int x, y, n, n2, xx, yy, x0, x1, y0, y1, k;

  if (obj->type == 7) {
    if ((obj->objectFlags & D3OF_KEEPDIR) && !((D3FLLIGHTCTX *)ctx)->light) {
      ((D3FLLIGHTCTX *)ctx)->light = obj;
      return 1;
    }
  } else if (obj->power > 0.0 && obj->range > 0.0) {
    map = ((D3FLLIGHTCTX *)ctx)->map;
    r = obj->range;
    d3_PointToWorld(obj, &obj->pos, &pos.v);
    if (map_Pick(map, &pos.v, 0, &x, &y, &h)) {
      d = pos.y - h;
      t = r * r - d * d;
      if (t > 0.0) {
        q = (float)sqrt(t) / (d3fl_LightMargin + map->scale);
        k = map->size * y + x;
        if (q > 1.0) {
          n = (int)q;
          n2 = (int)(q * q + 0.5f);
          y1 = min(map->size - 1, y + n);
          y0 = max(0, y - n);
          for (yy = y0; yy <= y1; yy++) {
            x1 = min(map->size - 1, x + n);
            x0 = max(0, x - n);
            for (xx = x0; xx <= x1; xx++)
              if ((xx - x) * (xx - x) + (yy - y) * (yy - y) < n2)
                map->light[map->size * yy + xx] |= 0x80;
          }
        } else
          map->light[k] |= 0x80;
      }
    }
  }
  return 1;
}
/* a type mesh's vertex from its map index (the top byte of vi is the alpha): position, the light map's color
   (bit 7: lit by the sun as well) and the texture coordinates */
#define D3FL_VERTEX(v, vi)                                                     \
  {                                                                            \
    idx = (vi) & 0xffffff;                                                     \
    v->x = (float)(idx % map->size) * map->scale;                             \
    v->y = map->height[idx] * map->hscale;                                     \
    v->z = (float)(idx / map->size) * map->negScale;                          \
    lv = map->light[idx];                                                      \
    f = (lv & 0x7f) * 2.0f;                                                    \
    if (lv & 0x80) {                                                           \
      d3fl_FtoI2((f * map->ambient[0] + d3_AmbientColor.x) + d3_SunColor.x,   \
                 (int *)&rc);                                                  \
      if (rc > 0xff)                                                           \
        rc = 0xff;                                                             \
      d3fl_FtoI2((f * map->ambient[1] + d3_AmbientColor.y) + d3_SunColor.y,   \
                 (int *)&gc);                                                  \
      if (gc > 0xff)                                                           \
        gc = 0xff;                                                             \
      d3fl_FtoI2((f * map->ambient[2] + d3_AmbientColor.z) + d3_SunColor.z,   \
                 (int *)&bc);                                                  \
      if (bc > 0xff)                                                           \
        bc = 0xff;                                                             \
    } else {                                                                   \
      d3fl_FtoI2(f * map->ambient[0] + d3_AmbientColor.x, (int *)&rc);        \
      rc = (unsigned char)min(0xff, rc);                                       \
      d3fl_FtoI2(f * map->ambient[1] + d3_AmbientColor.y, (int *)&gc);        \
      gc = (unsigned char)min(0xff, gc);                                       \
      d3fl_FtoI2(f * map->ambient[2] + d3_AmbientColor.z, (int *)&bc);        \
      bc = (unsigned char)min(0xff, bc);                                       \
    }                                                                          \
    v->color = ((vi) & 0xff000000) + ((rc << 8) + gc << 8) + bc;               \
    v->u = ((D3FLUV *)map->lightofs)[idx].u;                                   \
    v->v = ((D3FLUV *)map->lightofs)[idx].v;                                   \
  }

/* tl:0x437af0, the light map: bit 7 = lit by a point light (d3fl_LightCB), bits 0..6 = sun shade by the
   terrain normal; then the vertices of the tiles' type meshes 
   The lit color sums are parenthesized (f * ambient + AmbientColor) + SunColor: the image adds AmbientColor first
   and hoists that common head of both arms above the bit 7 test (tl:0x437e40 fadd AmbientColor before the jns); the
   bare sum ranks SunColor first and leaves the head in the arms (0x20 longer, d3fl_DrawWater's vertex loop 0x10).
   The unlit arm clamps with min(0xff, c) (`cmp eax, 0xff; jbe` at tl:0x437ee3; min(c, 0xff) gives jb); the layer
   loop indexes layers[k] (the image's strength-reduced pointer starts at the first field read, nUniqueVerts:
   `lea eax, [esi + 0xc0]` at tl:0x437d79; with l stepped by l++ it starts at +0x14).
   v, rc, gc and bc are block locals of the layer loop: the image's slots show it. Both vertex loops' rc, gc and
   bc share one slot each, and that slot also holds the sun loop's locals (size and rc in [ebp-4], tl:0x437b27 /
   0x437e52). v shares map's slot [ebp+8] with the D3_ZERO count and the sun loop's row offset (tl:0x437b2a /
   0x437c1b / 0x437da4). As function-scope locals (address-taken: d3fl_FtoI2, LockVertexBuffer), they keep slots
   of their own (the frame was 0x84; the image's is 0x70). The vertex loops step v++ before i++: the image holds v
   in ebx (add ebx, 0x18 / mov [ebp+8], ebx, tl:0x437f93).
   The height load map->height[idx] is `[ecx+eax]` (idx first) in the image (tl:0x437df3 / 0x43800c): it follows
   the order of h = map->height and mask = size - 1 in the sun loop's setup (optimizer ids). */

void d3fl_MakeLight(D3FLMAP *map) {
  D3FLLIGHTCTX ctx;
  D3VECTOR4 n;
  int size, mask, x, y, dx, dz;
  unsigned char *h, *lp;
  float kx, ky, kz, ky2, half, fx, fz, inv, d, f;
  D3FLLAYER *l;
  unsigned int i, idx;
  int tx, ty, k;
  unsigned char lv;

  if (!map->nolight && map->light) {
    d3fl_Invalidate(map);
    size = map->size;
    D3_ZERO(map->light, size * size);
    {
      int iv;

      ctx.map = map;
      ctx.light = 0;
      d3_ForEachObject(d3_DefaultScene, 0, 0xe, d3fl_LightCB, &ctx);
      if (ctx.light) {
        D3VECTOR4 dir;

        half = ctx.light->power * 0.5f;
        map->ambient[0] = ctx.light->lightColor.x * (1.0f / 255.0f);
        map->ambient[1] = ctx.light->lightColor.y * (1.0f / 255.0f);
        map->ambient[2] = ctx.light->lightColor.z * (1.0f / 255.0f);
        d3_DirToWorld(ctx.light, &d3_ZAxis.v, &dir.v);
        /* @original: h is read first, then the mask is set, then lp (tl:0x437bd7 / 0x437bda): with h after the
           mask the height loads of the vertex loops below took [eax + ecx] (round 18, climb.py: this order alone
           gives the image's [ecx + eax] at tl:0x437df3 / 0x43800c, the operand order of map->height + idx) */
        h = map->height;
        mask = size - 1;
        lp = map->light;
        kx = map->negScale * map->hscale * 2.0f;
        ky = map->negScale * map->scale * -4.0f;
        kz = map->hscale * map->scale * 2.0f;
        for (y = 0; y < size; y++) {
          ky2 = ky * ky;
          for (x = 0; x < size; x++) {
            dx = h[y * size + ((x + 1) & mask)] -
                 h[y * size + ((x - 1) & mask)];
            fx = dx * kx;
            dz = h[((y + 1) & mask) * size + x] -
                 h[((y - 1) & mask) * size + x];
            fz = dz * kz;
            inv = 1.0f / (float)sqrt(fx * fx + fz * fz + ky2);
            n.x = inv * fx;
            n.y = ky * inv;
            n.z = inv * fz;
            d = n.x * dir.x + n.y * dir.y + n.z * dir.z;
            if (d < 0.0f) {
              d3fl_FtoI2(half * d3fl_Shade[(int)(d * -1023.0)], &iv);
              lp[y * size + x] |= min(0x7f, (unsigned int)iv);
            }
          }
        }
      } else {
        map->ambient[0] = 255.0f;
        map->ambient[1] = 255.0f;
        map->ambient[2] = 255.0f;
      }
      /* the vertices of the type meshes: position, color from the light map, texture coordinates */
      for (ty = 0; ty < 8; ty++)
        for (tx = 0; tx < 8; tx++)
          for (k = 0; k < 8; k++) {
            D3FLVERT *v;
            unsigned int rc, gc, bc;

            l = &map->tiles[ty][tx].layers[k];
            if (l->nUniqueVerts > 0) {
              l->unique->lpVtbl->LockVertexBuffer(l->unique, D3DLOCK_DISCARD, (BYTE **)&v);
              for (i = 0; i < l->nUniqueVerts; v++, i++)
                D3FL_VERTEX(v, l->uniqueVerts[i])
              l->unique->lpVtbl->UnlockVertexBuffer(l->unique);
            }
            if (l->nBlendVerts > 0) {
              l->blend->lpVtbl->LockVertexBuffer(l->blend, D3DLOCK_DISCARD, (BYTE **)&v);
              for (i = 0; i < l->nBlendVerts; v++, i++)
                D3FL_VERTEX(v, l->blendVerts[i])
              l->blend->lpVtbl->UnlockVertexBuffer(l->blend);
            }
          }
    }
  }
}
/* tl:0x438210, resets a tile's level of detail and, without water strips, its water */

void d3fl_InitTile(D3FLTILE *t, unsigned int n, unsigned char shift) {
  t->lodLevel = 0xff;
  t->lodDelay = 0;
  t->nextLod = 0;
  t->npolys = 0;
  t->npoints = 0;
  if (!t->wregions) {
    t->water = 0;
    t->nwpolys = 0;
    t->nwpoints = 0;
  }
}
/* tl:0x438260, allocates the divide, light and uv maps of a freshly loaded map and resets its tiles */
void d3fl_InitMap(D3FLMAP *map) {
  int i, j;

  map->watertype = 0xff;
  map->divide[0] = mem_Alloc(map->size * map->size, "d3_fl:Divide0");
  map->divide[1] =
      mem_Alloc((unsigned int)(map->size * map->size) >> 2, "d3_fl:Divide1");
  map->divide[2] =
      mem_Alloc((unsigned int)(map->size * map->size) >> 4, "d3_fl:Divide2");
  map->light = mem_Alloc(map->size * map->size, "d3_fl:Light");
  if (!map->lightofs)
    map->lightofs = mem_Alloc(map->size * map->size * sizeof(D3FLUV), "d3fl:TexUVs");
  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++) {
      D3_ZERO(&map->tiles[j][i], sizeof(D3FLTILE));
      d3fl_InitTile(&map->tiles[j][i], map->n, map->shift);
    }
  d3fl_MakeDivide(map);
  map->dirty = 1;
}
/* tl:0x438390, loads the texture "<name>_high" of tile type idx (< 0: the first free one) */

int d3fl_LoadTexture(D3FLMAP *map, char *name, int idx) {
  char buf[256];
  char path[256];
  D3TEXFLAGS f;
  int k;

  if (idx < 0)
    for (k = 0; map->typenames[k][0]; k++)
      ;
  else
    k = idx;
  if (k < 8) {
    strcpy(map->typenames[k], "");
    if (map->tex[k]) {
      tex_Release(map->tex[k]);
      map->tex[k] = 0;
    }
    strcpy(path, name);
    strcat(path, "_high");
    if (tex_FindFile(path)) {
      strncpy(map->typenames[k], name, 0x40);
      strcpy(buf, name);
      strcat(buf, "_high");
      if (tex_FindFile(buf)) {
        f.all = 0;
        f.b[0] = 0xff;
        if (map->tex[k] = tex_Load(buf, f, 0, 0)) {
          tex_Reload(map->tex[k]);
          return k;
        }
      } else
        strcat(buf, " not found (FloorTexture)!");
      return k;
    }
    sprintf(buf, "Floor-Texture \"%s\" not found!", name);
  }
  return -1;
}
/* tl:0x438540, replaces the texture of tile type idx */

int d3fl_ReplaceTexture(D3FLMAP *map, char *name, int idx) {
  int i;

  strcpy(map->typenames[idx], "");
  i = d3fl_LoadTexture(map, name, idx);
  if (i >= 0)
    d3fl_Invalidate(map);
  return i;
}

#define D3FL_CORNER(i, X0, Z0, H)                                              \
  p.x = (d3fl_AxisX_rec.x * (X0)) + d3fl_OrgRec.x;                                 \
  p.y = (d3fl_AxisX_rec.y * (X0)) + d3fl_OrgRec.y;                                 \
  p.z = (d3fl_AxisX_rec.z * (X0)) + d3fl_OrgRec.z;                                 \
  q.x = (d3fl_AxisZ.x * (Z0)) + p.x;                                           \
  q.y = (d3fl_AxisZ.y * (Z0)) + p.y;                                           \
  q.z = (d3fl_AxisZ.z * (Z0)) + p.z;                                           \
  d3fl_Box[i].x = (d3fl_DirY.x * (H)) + q.x;                                  \
  d3fl_Box[i].y = (d3fl_DirY.y * (H)) + q.y;                                  \
  d3fl_Box[i].z = (d3fl_DirY.z * (H)) + q.z;

/* tl:0x438580, creates a terrain map from a description: height, water and texture maps either from memory or from
   "boden/<name>.bmp", "boden/<name>_w.bmp" and "boden/<texname>.bmp" */

D3FLMAP *d3fl_LoadMap(D3FLDESC *desc) {
  char path[256];
  char msg[256];
  char dir[256];
  D3FLMAP *map;
  char *p;
  int w, h;
  int i, n, mn, mx, v;

  map = mem_Alloc(sizeof(D3FLMAP), "d3_fl:Floor");
  strcpy(map->name, desc->name);
  strcpy(map->texname, desc->texname);
  map->shift = d3fl_MapShift;
  if (desc->height && (n = desc->size) > 0) {
    map->size = n;
    map->height = mem_Alloc(n * n, "d3_fl:Height");
    D3FL_COPY(map->height, desc->height, map->size * map->size);
  } else {
    vfs_DirPath(d3io_StockDirectory, vfs_Root, path);
    strcat(path, "boden/");
    strcpy(dir, path);
    strcat(path, desc->name);
    strcat(path, ".bmp");
    if (!bmp_GetInfo(path, &w, &h, 0) || w != h)
      sprintf(msg,
              "Could not open HeightMap-File %s or HeightMap has wrong size!!!",
              path);
    else {
      map->size = w;
      map->height = mem_Alloc(w * w, "d3_fl:Height");
      bmp_Load(path, map->height, 0, 5);
    }
  }
  /* @original: size read anew (sizeFresh) for mask and the transform, no reuse of an earlier load */
  n = map->sizeFresh;
  map->idxMask = n * n - 1 | n - 1;
  map->mask = map->sizeFresh - 1;
  if (desc->nregions > 0 && desc->regions) {
    if (desc->water && desc->size > 0) {
      map->water = mem_Alloc(map->size * map->size, "d3_fl:Water(height)");
      D3FL_COPY(map->water, desc->water, map->size * map->size);
    } else {
      strcpy(path, dir);
      strcat(path, desc->name);
      strcat(path, "_w.bmp");
      if (!bmp_GetInfo(path, &w, &h, 0) || w != h || w != map->size)
        sprintf(msg,
                "Could not open WaterMap-File %s or WaterMap has wrong size!!!",
                path);
      else {
        map->water = mem_Alloc(map->size * map->size, "d3_fl:Water(height)");
        bmp_Load(path, map->water, 0, 5);
      }
    }
    map->nregions = desc->nregions;
    map->regions =
        mem_Alloc(map->nregions * sizeof(D3FLREGION), "d3_fl:Water(regions)");
    D3FL_COPY(map->regions, desc->regions, map->nregions * sizeof(D3FLREGION));
  }
  if (desc->types && desc->size > 0) {
    map->types = mem_Alloc(map->size * map->size, "d3_fl:Texture");
    D3FL_COPY(map->types, desc->types, map->size * map->size);
  } else {
    strcpy(path, dir);
    strcat(path, desc->texname);
    strcat(path, ".bmp");
    if (!bmp_GetInfo(path, &w, &h, 0) || w != h || w != map->size)
      sprintf(msg,
              "Could not open Texture-Information-File %s or "
              "Texture-Information has wrong size!!!",
              path);
    else {
      map->types = mem_Alloc(map->size * map->size, "d3_fl:Texture");
      bmp_Load(path, map->types, 0, 5);
    }
  }
  if (map->types && map->height) {
    map->orgx = (float)-map->sizeFresh * desc->scale * 0.5f;
    map->orgy = desc->hscale * -64.0f;
    map->orgz = (float)map->size * desc->scale * 0.5f;
    map->scale = (desc->scale);
    map->xAxisY = 0.0f;
    map->xAxisZ = 0.0f;
    map->zAxisX = 0.0f;
    map->zAxisY = 0.0f;
    map->negScale = -desc->scale;
    map->yAxisX = 0.0f;
    map->hscale = (desc->hscale);
    map->yAxisZ = 0.0f;
    map->n = map->sizeFresh / 8;
    map->lodDist2 = 20.0f;
    map->lodDist4 = 40.0f;
    map->nolight = 0;
    map->lod = 0;
    for (i = 0; i < 8; i++) {
      strcpy(map->typenames[i], "");
      p = desc->typenames[i];
      if (p && *p)
        d3fl_LoadTexture(map, p, -1);
    }
    n = map->size * map->size;
    mn = 0xff;
    mx = 0;
    for (i = 0; i < n; i++) {
      v = map->types[i];
      mx = max(mx, v);
      mn = min(mn, v);
    }
    for (i = 0; i < map->size * map->size; i++)
      map->types[i] -= mn;
    d3fl_InitMap(map);
    return map;
  }
  d3fl_FreeMap(map);
  return 0;
}
/* tl:0x438c20, the bounding box of tile (tx, ty) in world space (bottom from t->hmin, top from the map's tile) */
D3VERTEX *d3fl_TileBox(D3FLMAP *map, D3FLTILE *t, int tx, int ty) {
  D3VECTOR4 p, q;
  float x0, x1, z0, z1, h;

  x0 = (float)(map->n * tx);
  x1 = (float)((tx + 1) * map->n);
  z0 = (float)(map->n * ty);
  z1 = (float)((ty + 1) * map->n);
  h = t->hmin;
  D3FL_CORNER(0, x0, z0, h)
  D3FL_CORNER(1, x1, z0, h)
  D3FL_CORNER(2, x1, z1, h)
  D3FL_CORNER(3, x0, z1, h)
  h = map->tiles[ty][tx].hmax;
  D3FL_CORNER(4, x0, z0, h)
  D3FL_CORNER(5, x1, z0, h)
  D3FL_CORNER(6, x1, z1, h)
  D3FL_CORNER(7, x0, z1, h)
  return d3fl_Box;
}
/* tl:0x439030, animates n water regions: texture frame, texture offsets and the 16 wave vectors */

void d3fl_UpdateWater(unsigned long time, unsigned int n, D3FLREGION *r) {
  unsigned int k;
  int i, dt;
  float t, *w;
  D3VECTOR4 v;
  float f;

  for (k = 0; k < n; k++, r++) {
    if (r->tex && r->tex->frames > 0 && r->tex->speed > 0)
      r->tex2 =
          tex_GetFrame(r->tex - tst_Textures,
                       time / d3_AnimDiv[r->tex->speed - 1] % r->tex->frames);
    dt = time - r->time;
    if (dt > 0) {
      t = (float)dt;
      r->uOfs = (float)fmod(t * r->scrollSpeedU + r->uOfs, 1.0);
      r->vOfs = (float)fmod(t * r->scrollSpeedV + r->vOfs, 1.0);
      for (i = 0; i < 4; i++)
        r->wavePhase[i] =
            (float)fmod(t * r->speed[i] + r->wavePhase[i], D3FL_2PI);
      for (i = 0; i < 16; i++) {
        w = r->wave[i >> 2][i & 3];
        f = i;
        v.x = (float)sin(cos(2.7 * f) * D3FL_2PI + r->wavePhase[0] + f);
        v.y = (float)cos(sin(3.1415927f - 2.4 * f) * D3FL_2PI +
                         r->wavePhase[1] + f);
        v.z = (float)sin(f - cos(2.5 * f) * D3FL_2PI + r->wavePhase[2] + 2.2);
        v.w = (float)cos(f - sin(2.6 * f + 3.1415927f) * D3FL_2PI +
                         r->wavePhase[3] + 4.0);
        w[0] = v.x * r->amp[0];
        w[1] = v.y * r->amp[1];
        w[2] = v.z * r->amp[2];
        w[3] = v.w * r->amp[3];
      }
      r->time = time;
    }
  }
}
/* tl:0x439230, fills a tile's water vertex buffer (the points moved by the waves, lit from the light map, alpha from
   the wave height) and draws its regions' triangles with their textures 
   The unlit arm clamps with min(0xff, c) (`jbe` at tl:0x4396e3), as d3fl_MakeLight. The region's f is assigned
   inside the p.x sum (`fst [esp+0x1c]` kept on the stack, tl:0x439381; a statement of its own gives fstp / fld),
   before reg. The vertex loops step v++ before x++ (add ebx, 0x18 before inc ebp, tl:0x4394ff). The draw loop
   reads the texture into a local at the loop's head (`mov ebp, [ecx+4]` before the blend state, tl:0x4398a7).
   Round 18 (climb.py, three moves; ours): size read before mask and water, row = (r->y & mask) * size after the
   first x position, and the DrawIndexedPrimitive arguments read through t->wtregs[i] with no tr local give the
   image's registers and slots at tl:0x4392c2, tl:0x439335 and tl:0x4398f5 (141 bytes before). */

void d3fl_DrawWater(D3FLMAP *map, D3FLTILE *t) {
  D3VECTOR4 sun;
  D3VECTOR4 p;
  D3FLWREG *r;
  D3FLREGION *reg;
  D3FLVERT *v;
  float k, fy, h, f;
  unsigned int mask, rc, gc, bc;
  int size, row, ym, x, idx, a, i;
  unsigned char *water;
  unsigned char l;
  struct TSTEXTURE *tex;

  if (map && t && t->lodLevel && t->water && t->wib && t->wvb) {
    sun.x = d3fl_DirY.x;
    sun.y = d3fl_DirY.y;
    sun.z = d3fl_DirY.z;
    d3_Normalize(&sun.v);
    /* round 18 (climb.py): size read before mask and water, the row offset computed after the first x,
       the draw call's fields read through t->wtregs[i] (no tr): the image's register and slot choices */
    size = map->size;
    mask = map->mask;
    water = map->water;
    k = 0.5f - (float)fabs(d3_ZAxis.x * sun.x + d3_ZAxis.y * sun.y + d3_ZAxis.z * sun.z);
    t->wvb->lpVtbl->Lock(t->wvb, 0, 0, (BYTE **)&v, D3DLOCK_DISCARD);
    for (r = t->wregions; r->y >= 0; r++) {
      fy = (float)r->y;
      p.x = map->zAxisX * fy;
      p.y = map->zAxisY * fy;
      p.z = map->negScale * fy;
      p.x = map->scale * (f = (float)r->x0) + p.x;
      row = (r->y & mask) * size;
      reg = &map->regions[r->flag];
      p.y = map->xAxisY * f + p.y;
      p.z = map->xAxisZ * f + p.z;
      h = k * reg->f14 + reg->flags.b[0];
      ym = r->y & 3;
      if (reg->flags.b[2] & 1)
        for (x = r->x0; x <= r->x1; v++, x++) {
          idx = (x & mask) + row;
          f = water[idx];
          v->x = p.x + reg->wave[ym][x & 3][0];
          v->y = f * map->hscale + reg->wave[ym][x & 3][1] + p.y;
          v->z = p.z + reg->wave[ym][x & 3][2];
          a = (int)min(255.0f, max(0.0f, h + reg->wave[ym][x & 3][3]));
          v->color = D3DCOLOR_ARGB(0xff, a, a, a);
          v->u = x + reg->uOfs;
          v->v = r->y + reg->vOfs;
          p.x += map->scale;
        }
      else
        for (x = r->x0; x <= r->x1; v++, x++) {
          idx = (x & mask) + row;
          f = water[idx];
          v->x = p.x + reg->wave[ym][x & 3][0];
          v->y = f * map->hscale + reg->wave[ym][x & 3][1] + p.y;
          v->z = p.z + reg->wave[ym][x & 3][2];
          a = (int)min(255.0f, max(0.0f, h + reg->wave[ym][x & 3][3]));
          l = map->light[idx];
          f = (l & 0x7f) * 2.0f;
          if (l & 0x80) {
            d3fl_FtoI2((f * map->ambient[0] + d3_AmbientColor.x) + d3_SunColor.x, (int *)&rc);
            if (rc > 0xff)
              rc = 0xff;
            d3fl_FtoI2((f * map->ambient[1] + d3_AmbientColor.y) + d3_SunColor.y, (int *)&gc);
            if (gc > 0xff)
              gc = 0xff;
            d3fl_FtoI2((f * map->ambient[2] + d3_AmbientColor.z) + d3_SunColor.z, (int *)&bc);
            if (bc > 0xff)
              bc = 0xff;
          } else {
            d3fl_FtoI2(f * map->ambient[0] + d3_AmbientColor.x, (int *)&rc);
            rc = (unsigned char)min(0xff, rc);
            d3fl_FtoI2(f * map->ambient[1] + d3_AmbientColor.y, (int *)&gc);
            gc = (unsigned char)min(0xff, gc);
            d3fl_FtoI2(f * map->ambient[2] + d3_AmbientColor.z, (int *)&bc);
            bc = (unsigned char)min(0xff, bc);
          }
          v->color = D3DCOLOR_ARGB(a, rc, gc, bc);
          v->u = x + reg->uOfs;
          v->v = r->y + reg->vOfs;
          p.x += map->scale;
        }
    }
    t->wvb->lpVtbl->Unlock(t->wvb);
    d3_TriCnt_val += t->nwpolys;
    d3_SortCount_cnt += t->nwpolys;
    d3_VertexCount += t->nwpoints;
    d3_DrawnVerts_ari3 += t->nwpoints;
    d8_Device->lpVtbl->SetVertexShader(d8_Device, D3FL_FVF);
    d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, t->wvb, sizeof(D3FLVERT));
    d8_Device->lpVtbl->SetIndices(d8_Device, t->wib, 0);
    for (i = 0; i < t->nwtregs; i++) {
      reg = t->wtregs[i].region;
      tex = reg->tex2;
      d3_SetBlendState(reg->flags.b[0], reg->flags.b[2] & 1, 0, (reg->flags.b[2] >> 1) & 1, 0);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZBIAS, 0);
      d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)tex->d3dtex);
      d8_Device->lpVtbl->DrawIndexedPrimitive(d8_Device, D3DPT_TRIANGLELIST, t->wtregs[i].vmin,
                                              t->wtregs[i].nverts, t->wtregs[i].start, t->wtregs[i].nprims);
    }
  }
}
/* tl:0x439930, d3_Render's: animates the water (animate != 0) and draws the water of the visible tiles in the map's
   world transform */

void d3fl_DrawWaters(D3FLMAP *map, char animate) {
  D3DXMATRIX m;
  D3FLTILE *t;
  int i, j;

  D3DXMatrixTranslation(&m, map->orgx - d3_pCamera->pos.x, map->orgy - d3_pCamera->pos.y,
                        map->orgz - d3_pCamera->pos.z);
  D3DXMatrixMultiply(&m, &m, (D3DXMATRIX *)&d3_pCamera->matrix);
  d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, &m);
  if (animate)
    d3fl_UpdateWater(d3_Time, map->nregions, map->regions);
  for (j = 0; j < 8; j++)
    for (i = 0; i < 8; i++) {
      t = &map->tiles[j][i];
      if (t->lodLevel)
        d3fl_DrawWater(map, t);
    }
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZBIAS, 16);
}
/* tl:0x439a10, d3_Render's: puts the map axes into camera space, culls the tiles against the view (lodLevel 0:
   culled, 1: visible) and counts their meshes' triangles and vertices; returns the number of visible tiles. The
   distance through a float local d (the image pops c before the store, tl:0x439cb7). The map origin relative to
   the camera goes through the vector c as well (ours; the exe's d3fl_Draw has three float locals): the members of
   one local make the first product's fld st(2) wait for the last subtraction (latency 3, not the stack order's 1),
   and the prologue's push edi and n = 0 fill that gap in front of it as in the image (tl:0x439a33; round 78) */

int d3fl_Prepare(D3FLMAP *map) {
  D3OBJECT *cam;
  D3FLTILE *t;
  D3FLLAYER *l;
  D3VERTEX *box;
  unsigned int x, y;
  int i, k, n = 0;
  D3VECTOR4 c;
  float d;

  cam = d3_pCamera;
  c.x = map->orgx - cam->pos.x;
  c.y = map->orgy - cam->pos.y;
  c.z = map->orgz - cam->pos.z;
  d3fl_OrgRec.v.e[0] = c.x * cam->matrix._11 + c.y * cam->matrix._21 + c.z * cam->matrix._31;
  d3fl_OrgRec.v.e[1] = c.x * cam->matrix._12 + c.y * cam->matrix._22 + c.z * cam->matrix._32;
  d3fl_OrgRec.v.e[2] = c.x * cam->matrix._13 + c.y * cam->matrix._23 + c.z * cam->matrix._33;
  d3fl_AxisX_rec.v.e[0] = map->scale * cam->matrix._11 + map->xAxisY * cam->matrix._21 + map->xAxisZ * cam->matrix._31;
  d3fl_AxisX_rec.v.e[1] = map->scale * cam->matrix._12 + map->xAxisY * cam->matrix._22 + map->xAxisZ * cam->matrix._32;
  d3fl_AxisX_rec.v.e[2] = map->scale * cam->matrix._13 + map->xAxisY * cam->matrix._23 + map->xAxisZ * cam->matrix._33;
  d3fl_AxisZ.v.e[0] = map->zAxisX * cam->matrix._11 + map->zAxisY * cam->matrix._21 + map->negScale * cam->matrix._31;
  d3fl_AxisZ.v.e[1] = map->zAxisX * cam->matrix._12 + map->zAxisY * cam->matrix._22 + map->negScale * cam->matrix._32;
  d3fl_AxisZ.v.e[2] = map->zAxisX * cam->matrix._13 + map->zAxisY * cam->matrix._23 + map->negScale * cam->matrix._33;
  d3fl_DirY.v.e[0] = map->yAxisX * cam->matrix._11 + map->hscale * cam->matrix._21 + map->yAxisZ * cam->matrix._31;
  d3fl_DirY.v.e[1] = map->yAxisX * cam->matrix._12 + map->hscale * cam->matrix._22 + map->yAxisZ * cam->matrix._32;
  d3fl_DirY.v.e[2] = map->yAxisX * cam->matrix._13 + map->hscale * cam->matrix._23 + map->yAxisZ * cam->matrix._33;
  for (y = 0; y < 8; y++)
    for (x = 0; x < 8; x++) {
      t = &map->tiles[y][x];
      box = d3fl_TileBox(map, t, x, y);
      if ((t->clip = d3_ClipBox(box, &t->zmin, &t->zmax)) & 0x40)
        t->lodLevel = 0;
      else {
        t->lodLevel = 1;
        c.x = box[0].x;
        c.y = box[0].y;
        c.z = box[0].z;
        for (i = 1; i < 8; i++) {
          c.x += box[i].x;
          c.y += box[i].y;
          c.z += box[i].z;
        }
        n++;
        c.x *= 0.125f;
        c.y *= 0.125f;
        c.z *= 0.125f;
        t->center.x = c.x;
        t->center.y = c.y;
        t->center.z = c.z;
        d = (float)sqrt(c.x * c.x + c.y * c.y + c.z * c.z);
        t->centerDist = d;
      }
      for (k = 0, l = t->layers; k < 8; k++, l++) {
        if (l->blend) {
          if (t->lodLevel > 0) {
            d3_DrawnVerts_ari3 += l->blend->lpVtbl->GetNumVertices(l->blend);
            d3_SortCount_cnt += l->blend->lpVtbl->GetNumFaces(l->blend);
          }
          d3_TriCnt_val += l->blend->lpVtbl->GetNumFaces(l->blend);
          d3_VertexCount += l->blend->lpVtbl->GetNumVertices(l->blend);
        }
        if (l->unique) {
          if (t->lodLevel > 0) {
            d3_DrawnVerts_ari3 += l->unique->lpVtbl->GetNumVertices(l->unique);
            d3_SortCount_cnt += l->unique->lpVtbl->GetNumFaces(l->unique);
          }
          d3_TriCnt_val += l->unique->lpVtbl->GetNumFaces(l->unique);
          d3_VertexCount += l->unique->lpVtbl->GetNumVertices(l->unique);
        }
      }
    }
  return n;
}
/* tl:0x439dc0, d3_Render's: draws the visible tiles' meshes in the map's world transform, type by type: first the
   cells of one type opaque, then the blend meshes of the tiles' base types opaque with the vertices' alpha, then the
   other blend meshes blended without z writes (subset 1 a second time). The third pass's own counter n gives its
   [edi + esi] addresses (tl:0x439fe1) */

void d3fl_DrawTiles(D3FLMAP *map) {
  D3DXMATRIX m;
  D3FLTILE *t;
  unsigned int k, n;
  int i, j;

  if (d3_pCamera) {
    D3DXMatrixTranslation(&m, map->orgx - d3_pCamera->pos.x, map->orgy - d3_pCamera->pos.y,
                          map->orgz - d3_pCamera->pos.z);
    D3DXMatrixMultiply(&m, &m, (D3DXMATRIX *)&d3_pCamera->matrix);
    d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, &m);
    d3_SetBlendState(0xff, 0, 0, 0, 0);
    for (k = 0; k < 8; k++)
      if (map->tex[k]) {
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)map->tex[k]->d3dtex);
        for (j = 0; j < 8; j++)
          for (i = 0; i < 8; i++) {
            t = &map->tiles[j][i];
            if (t->lodLevel > 0 && t->layers[k].unique)
              t->layers[k].unique->lpVtbl->DrawSubset(t->layers[k].unique, 0);
          }
      }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHABLENDENABLE, TRUE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_COLORVERTEX, TRUE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    for (k = 0; k < 8; k++)
      if (map->tex[k]) {
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)map->tex[k]->d3dtex);
        for (j = 0; j < 8; j++)
          for (i = 0; i < 8; i++) {
            t = &map->tiles[j][i];
            if (t->lodLevel > 0 && t->layers[k].blend && t->layers[k].mode == 1)
              t->layers[k].blend->lpVtbl->DrawSubset(t->layers[k].blend, 0);
          }
      }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZWRITEENABLE, FALSE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_ONE);
    for (n = 0; n < 8; n++)
      if (map->tex[n]) {
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)map->tex[n]->d3dtex);
        for (j = 0; j < 8; j++)
          for (i = 0; i < 8; i++) {
            t = &map->tiles[j][i];
            if (t->lodLevel > 0 && t->layers[n].blend) {
              if (t->layers[n].mode != 1)
                t->layers[n].blend->lpVtbl->DrawSubset(t->layers[n].blend, 0);
              if (t->layers[n].blendAdd > 0)
                t->layers[n].blend->lpVtbl->DrawSubset(t->layers[n].blend, 1);
            }
          }
      }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ALPHABLENDENABLE, FALSE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_SRCBLEND, D3DBLEND_ONE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_DESTBLEND, D3DBLEND_ZERO);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_COLORVERTEX, FALSE);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZWRITEENABLE, TRUE);
  }
}
/* tl:0x43a0a0, map point under the world position pos (x/z) and, if h is given, the ground height there,
   interpolated on the triangle of the (lod: current detail level) mesh */

char map_Pick(D3FLMAP *map, D3VECTOR *pos, char lod, int *px, int *py,
              float *h) {
  D3VECTOR4 d;
  float u, v, h0, du, dv;
  int x, y, k, ix;
  unsigned int s;
  unsigned char *div;

  if (!map)
    return 0;
  d.x = pos->x - map->orgx;
  d.z = pos->z - map->orgz;
  if (map->scale != 0.0f)
    d.x /= map->scale;
  if (map->negScale != 0.0f)
    d.z /= map->negScale;
  *px = x = (int)(d.x + 0.5f);
  *py = (int)(d.z + 0.5f);
  if (*px < 0 || *px >= map->size || *py < 0 || *py >= map->size)
    return 0;
  if (h) {
    div = map->divide[0];
    s = 1;
    if (lod) {
      k = map->tiles[*py / map->n][x / map->n].lodLevel;
      if (k == 2 || k == 4) {
        s = k;
        div = map->divide[k >> 1];
      }
    }
    ix = x & ~(s - 1);
    y = *py & ~(s - 1);
    u = (d.x - ix) / s;
    v = (d.z - y) / s;
    if (div && (div[y / s * map->size / s + ix / s] & 0x80)) {
      if (u + v > 1.0f) {
        h0 = map->height[((y + s) & map->mask) * map->size +
                         ((ix + s) & map->mask)];
        du = map->height[((y + s) & map->mask) * map->size + ix] - h0;
        dv = map->height[y * map->size + ((ix + s) & map->mask)] - h0;
        u = 1.0f - u;
        v = 1.0f - v;
      } else {
        h0 = map->height[y * map->size + ix];
        du = map->height[y * map->size + ((ix + s) & map->mask)] - h0;
        dv = map->height[((y + s) & map->mask) * map->size + ix] - h0;
      }
    } else if (u + (1.0f - v) > 1.0f) {
      h0 = map->height[y * map->size + ((ix + s) & map->mask)];
      du = map->height[y * map->size + ix] - h0;
      dv = map->height[((y + s) & map->mask) * map->size +
                       ((ix + s) & map->mask)] -
           h0;
      u = 1.0f - u;
    } else {
      h0 = map->height[((y + s) & map->mask) * map->size + ix];
      du = map->height[((y + s) & map->mask) * map->size +
                       ((ix + s) & map->mask)] -
           h0;
      dv = map->height[y * map->size + ix] - h0;
      v = 1.0f - v;
    }
    *h = (du * u + dv * v + h0) * map->hscale + map->orgy;
  }
  return 1;
}
/* tl:0x43a430, the map point nearest to the screen position x, y within r pixels (weighted by depth), projected
   through the map's world transform: returns its map position as y << 16 | x and its screen position in out, or
   -1. The projected point w is a block local of the inner loop (the *h load ahead of its stores: w has not
   escaped yet, tl:0x43a63e); dy before dx, h stepped before i. */

int map_PickScreen(D3FLMAP *map, int x, int y, float r, D3VECTOR *out) {
  D3DXMATRIX m, ident;
  D3DXVECTOR3 s;
  D3VECTOR4 p, q;
  unsigned char *h;
  int tx, ty, i, j, ret;
  float r2, best, dx, dy, d, f;

  if (!map)
    return -1;
  D3DXMatrixTranslation(&m, map->orgx - d3_pCamera->pos.x, map->orgy - d3_pCamera->pos.y,
                        map->orgz - d3_pCamera->pos.z);
  D3DXMatrixMultiply(&m, &m, (D3DXMATRIX *)&d3_pCamera->matrix);
  r2 = r * r;
  D3DXMatrixIdentity(&ident);
  best = 1.0f;
  ret = -1;
  for (ty = 0; ty < 8; ty++)
    for (tx = 0; tx < 8; tx++)
      if (map->tiles[ty][tx].lodLevel > 0) {
        p.x = (float)(map->n * ty) * map->zAxisX;
        p.y = (float)(map->n * ty) * map->zAxisY;
        p.z = (float)(map->n * ty) * map->negScale;
        f = (float)(map->n * tx);
        p.x = f * map->scale + p.x;
        p.y = f * map->xAxisY + p.y;
        p.z = f * map->xAxisZ + p.z;
        for (j = 0; j < map->n; j++) {
          h = &map->height[(map->n * ty + j) * map->size + map->n * tx];
          q.x = p.x;
          q.y = p.y;
          q.z = p.z;
          for (i = 0; i < map->n; h++, i++) {
            D3DXVECTOR3 w;

            w.x = q.x;
            w.y = *h * map->hscale + q.y;
            w.z = q.z;
            D3DXVec3Project(&s, &w, &d3d_Viewport, &d3d_Projection, &ident, &m);
            if (s.x >= d3d_Viewport.X && s.x <= d3d_Viewport.X + d3d_Viewport.Width && s.y >= d3d_Viewport.Y &&
                s.y <= d3d_Viewport.Y + d3d_Viewport.Height && s.z >= 0.0f && s.z < 1.0f) {
              dy = y - s.y;
              dx = x - s.x;
              d = dx * dx + dy * dy;
              if (d < r2) {
                f = (float)sqrt(d) / r * (s.z / d3_fZMax);
                if (f < best && map->n * ty + j < map->size && map->n * tx + i < map->size) {
                  ret = (map->n * ty + j) << 16 | (map->n * tx + i);
                  best = f;
                  out->x = s.x;
                  out->y = s.y;
                  out->z = s.z;
                }
              }
            }
            q.x += map->scale;
            q.y += map->xAxisY;
            q.z += map->xAxisZ;
          }
          p.x += map->zAxisX;
          p.y += map->zAxisY;
          p.z += map->negScale;
        }
      }
  return ret;
}
/* tl:0x43a890, water region flag of the map point x, y, or -1 */

int map_Region(D3FLMAP *map, int x, int y) {
  D3FLWREG *r;

  if (x > 0 && y > 0 && x < map->size && y < map->size)
    for (r = map->tiles[y / map->n][x / map->n].wregions; r && r->y >= 0; r++)
      if (y == r->y && x >= r->x0 && x <= r->x1)
        return r->flag;
  return -1;
}

/* the exe's map_UnderWater (unlinked, the first user of 6.0f there) is not in the TL's unit: the TL's d3_fl literals
   go from 16.0f to the double 1e10 (tl:0x615be0) without it; 6.0f lies at tl:0x617054, a game unit's */
/* tl:0x43a910, distance along the view rays to the edge of the map volume (4 planes through the corners) */
float d3fl_FarDist(D3FLMAP *map, D3VECTOR *pos, D3MATRIX *m) {
  D3VECTOR4 pl[4];
  D3VECTOR4 u, v;
  float f, best, zmin, t;
  int i, j;
  D3VECTOR d;
  D3VECTOR4 *r;

  v.x = map->orgx - pos->x;
  v.y = map->orgy - pos->y;
  v.z = map->orgz - pos->z;
  u.x = v.x * m->_11 + v.y * m->_21 + v.z * m->_31;
  u.y = v.x * m->_12 + v.y * m->_22 + v.z * m->_32;
  u.z = v.x * m->_13 + v.y * m->_23 + v.z * m->_33;
  d.x = 0.0f;
  d.y = 0.0f;
  d.z = -1.0f;
  pl[0].x = m->_11 * d.x + m->_21 * d.y + m->_31 * d.z;
  pl[0].y = m->_12 * d.x + m->_22 * d.y + m->_32 * d.z;
  pl[0].z = m->_13 * d.x + m->_23 * d.y + m->_33 * d.z;
  pl[0].w = pl[0].x * u.x + pl[0].y * u.y + pl[0].z * u.z;
  d.x = 1.0f;
  d.z = 0.0f;
  pl[1].x = m->_11 * d.x + m->_21 * d.y + m->_31 * d.z;
  pl[1].y = m->_12 * d.x + m->_22 * d.y + m->_32 * d.z;
  pl[1].z = m->_13 * d.x + m->_23 * d.y + m->_33 * d.z;
  pl[1].w = pl[1].x * u.x + pl[1].y * u.y + pl[1].z * u.z;
  f = (float)(map->size - 4);
  v.x = f * map->scale + map->orgx;
  v.y = f * map->xAxisY + map->orgy;
  v.z = f * map->xAxisZ + map->orgz;
  v.x = f * map->zAxisX + v.x;
  v.y = f * map->zAxisY + v.y;
  v.z = f * map->negScale + v.z;
  v.x -= pos->x;
  v.y -= pos->y;
  v.z -= pos->z;
  u.x = v.x * m->_11 + v.y * m->_21 + v.z * m->_31;
  u.y = v.x * m->_12 + v.y * m->_22 + v.z * m->_32;
  u.z = v.x * m->_13 + v.y * m->_23 + v.z * m->_33;
  d.x = -1.0f;
  pl[2].x = m->_11 * d.x + m->_21 * d.y + m->_31 * d.z;
  pl[2].y = m->_12 * d.x + m->_22 * d.y + m->_32 * d.z;
  pl[2].z = m->_13 * d.x + m->_23 * d.y + m->_33 * d.z;
  pl[2].w = pl[2].x * u.x + pl[2].y * u.y + pl[2].z * u.z;
  d.x = 0.0f;
  d.z = 1.0f;
  pl[3].x = m->_11 * d.x + m->_21 * d.y + m->_31 * d.z;
  pl[3].y = m->_12 * d.x + m->_22 * d.y + m->_32 * d.z;
  pl[3].z = m->_13 * d.x + m->_23 * d.y + m->_33 * d.z;
  pl[3].w = pl[3].x * u.x + pl[3].y * u.y + pl[3].z * u.z;
  zmin = min(pl[0].w, min(pl[1].w, min(pl[2].w, pl[3].w)));
  best = 1e10f;
  for (r = d3engine_Frustum, i = 0; i < 5; i++, r++)
    for (j = 0; j < 4; j++) {
      t = (pl[j].x) * r->x + pl[j].y * (r->y) + (pl[j].z) * (r->z);
      if (t < -1e-07f || t > 1e-07f) {
        t = pl[j].w / t;
        if (t > 0.0f && t > zmin && t < best)
          best = t;
      }
    }
  if (best == 1e10)
    return fabs(zmin);
  return best;
}
/* tl:0x43ad20, sets the tile shift (low nibble of map->flags byte tl:0x8037) and relights the map */

void d3fl_SetShift(D3FLMAP *map, unsigned char shift, char light) {
  if (map->shift != shift) {
    map->shift = shift;
    if (light)
      d3fl_MakeLight(map);
  }
}

D3VERTEX d3fl_Box[8] = {0}; /* tl:0x6613a0, result of d3fl_TileBox */
D3FLMAP *d3_Terrain = 0;    /* tl:0x661620, the current scene's terrain map */
char d3fl_Mips = 0;         /* tl:0x661624 */
char d3fl_MapShift = 0;     /* tl:0x661625, tile shift copied into D3FLMAP.shift (d3fl_Init) */
float d3fl_LightMargin = 0; /* tl:0x661628, world units added to map->scale when a light's ground radius is
                               converted to map cells (d3fl_LightCB; no writer) */
D3VECTOR4 d3fl_AxisZ;     /* tl:0xfe7460, world step per map y (camera space, d3fl_Prepare) */
D3VECTOR4 d3fl_DirY;      /* tl:0xfe7470, world step per height unit */
D3VECTOR4 d3fl_OrgRec;    /* tl:0xfe7480, map point (0, 0, 0) */
D3VECTOR4 d3fl_AxisX_rec; /* tl:0xfe7490, world step per map x */
