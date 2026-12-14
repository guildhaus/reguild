/* d3_sky.c (GildeGold_TL.exe) -- the TL's d3_sky (D:\develop\Units\d3\d3_sky.c; tl:0x44e5c0..0x44f3a0, between d3s
   and d3_sm): src/d3_sky.c with the dome's vertices and indices in a Direct3D 8 vertex / index buffer. d3sky_Init
   only computes the directions' angles; d3sky_DrawLayer places the vertices on the screen while it fills the
   buffer; d3sky_Draw sets the stream itself and draws without a scene of its own. TL-only: d3sky_CreateBuffers
   (tl:0x44f1d0) and d3sky_FreeBuffers (tl:0x44f250), also called around a device reset (tl:0x43417d .. 0x434267);
   their names are ours. Functions are kept in their original order. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include "d8_vesa.h"
/* d3.h declares these with the exe's parameters */
#define d3_BeginScene d3_BeginScene_int
#define d3_SetBlendState d3_SetBlendState_int
#include "d3.h"
#undef d3_BeginScene
#undef d3_SetBlendState
#include "d3_sky.h"
#include "d3_engine.h"
#include "d3_vec.h"
#include "mem.h"
#include "ts_texture.h"

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided); /* tl:0x4307d0 */
extern unsigned char d3d_zbuffer;                  /* tl:0x624f10, d3_d3d */
extern char d3d_ZEnabled;                          /* tl:0x661319, d3_d3d */
extern int d3_Busy;                                /* tl:0x6619f4 */

D3SKY *d3_Sky = 0; /* tl:0x661ce0 */
D3COLORU d3sky_Colors
    [6]; /* tl:0xfe5a20, the sky colour of each day-time light set (d3_SetLightSet blends [set] and [(set + 1) % 7]: set 6 reads the dword after the array) */
/* tl:0x44e5c0, draws one sky layer: sets its texture and blend, places, tints and maps the dome's visible vertices
   in the vertex buffer, then draws the indices d3sky_Build left. The rows count with y and the vertex index is
   i = y * D3SKY_COLS + x in the column loop (round 21): the vertex offset and the direction pointer are then
   strength-reduced over both loops (set once at tl:0x44e700, s in edi); with i counted along (x++, i++) they
   restart from i at each row. The vertex fields are stored in their order, sx first (tl:0x44e729; round 18's sx
   last was a local optimum of the other loop form). Draft (10 bytes): the image stores (right - left) for its fild
   before loading top for dy (tl:0x44e6b3), ours loads top first (dx / dy spellings, casts and the order of the
   statements in front of the loop tried). */
char d3sky_DrawLayer(D3SKY *s, D3SKYLAYER *l) {
  union {
    unsigned long d;
    D3COLOR c;
  } col;
  D3SKYVERTEX *v;
  float scale, sx, sy, dx, dy;
  int i, x, y;

  if (!s || s->num_buffer <= 0 || !l || !l->t)
    return 0;
  scale = (l->scale * 0.5f) / 3.1415927f;
  if (!l->alpha)
    return 1;
  d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)l->t->d3dtex);
  d3_SetBlendState(l->alpha, l->flags.b[2] & 1, 0, (l->flags.b[2] >> 1) & 1, 0);
  if (l->flags.b[2] & 1) {
    col.c.r = s->color.c.r * s->color.c.a >> 8;
    col.c.g = s->color.c.g * s->color.c.a >> 8;
    col.c.b = s->color.c.b * s->color.c.a >> 8;
  } else
    col.d = D3DCOLOR_ARGB(l->alpha, s->color.c.r, s->color.c.g, s->color.c.b);
  dx = (d3engine_ViewportInfo.right - d3engine_ViewportInfo.left) * 0.14285715f;
  dy = (d3engine_ViewportInfo.bottom - d3engine_ViewportInfo.top) * 0.2f;
  s->vb->lpVtbl->Lock(s->vb, 0, s->num_buffer * sizeof(D3SKYVERTEX), (BYTE **)&v, D3DLOCK_DISCARD);
  sy = (float)d3engine_ViewportInfo.top;
  for (y = 0; y < D3SKY_ROWS; y++) {
    sx = (float)d3engine_ViewportInfo.left;
    for (x = 0; x < D3SKY_COLS; x++) {
      i = y * D3SKY_COLS + x;
      if (s->visible[i]) {
        v[i].sx = sx;
        v[i].sy = sy;
        v[i].sz = 1.0f;
        v[i].rhw = 1.0f;
        v[i].color = col.d;
        v[i].fog = s->fog[i];
        v[i].tu = (s->dir[i].w + s->rot) * scale + l->offset;
        v[i].tv = (-(l->vscale * s->dir[i].y)) + l->voffset;
      }
      sx += dx;
    }
    sy += dy;
  }
  s->vb->lpVtbl->Unlock(s->vb);
  if (s->num_buffer && s->num_indices)
    d8_Device->lpVtbl->DrawIndexedPrimitive(d8_Device, D3DPT_TRIANGLELIST, 0, s->num_buffer, 0,
                                            s->num_indices / 3);
  return 1;
}
/* tl:0x44e810, rebuilds the directions, visibility, fog and the index buffer from the camera. Open (draft): the
   image walks the index loop's visible / fog tests through one pointer into fog (ebx, the visible - fog distance
   kept at esp+0x1c since the first loop) with s in edi. The first loop's local i is what gave the image's pointer
   walk there (308 differing bytes from 855); the index loop's tests read the same i = y * 8 + x (round 21; the
   indices pushed stay x + .. + y * 8): fog[i] then shares the first loop's walk and distance (tl:0x44ec35). i is
   unsigned (climb.py): with an int i the fog walk and the distance sort the other way in [ebx + edx]
   (tl:0x44ec3d). */

void d3sky_Build(D3SKY *s) {
  D3MATRIX m;
  D3VECTOR4 dir;
  D3VECTOR4 corner[4];
  D3VECTOR4 edge[2];
  unsigned short *indices;
  int x, y, n;
  unsigned int i;

  if (!s)
    return;
  dir.x = d3_ZAxis.x * d3_pCamera->matrix._11 +
          d3_ZAxis.y * d3_pCamera->matrix._21 +
          d3_ZAxis.z * d3_pCamera->matrix._31;
  dir.y = d3_ZAxis.x * d3_pCamera->matrix._12 +
          d3_ZAxis.y * d3_pCamera->matrix._22 +
          d3_ZAxis.z * d3_pCamera->matrix._32;
  dir.z = d3_ZAxis.x * d3_pCamera->matrix._13 +
          d3_ZAxis.y * d3_pCamera->matrix._23 +
          d3_ZAxis.z * d3_pCamera->matrix._33;
  s->rot = (float)fmod(d3_VecAngle(&d3_ZAxis.v, &dir.v), 6.2831855f);
  s->num_buffer = D3SKY_ROWS * D3SKY_COLS;
  d3_MatTranspose(&d3_pCamera->matrix, &m);
  corner[0].x = d3engine_Frustum[3].x * m._11 + d3engine_Frustum[3].y * m._21 +
                d3engine_Frustum[3].z * m._31;
  corner[0].y = d3engine_Frustum[3].x * m._12 + d3engine_Frustum[3].y * m._22 +
                d3engine_Frustum[3].z * m._32;
  corner[0].z = d3engine_Frustum[3].x * m._13 + d3engine_Frustum[3].y * m._23 +
                d3engine_Frustum[3].z * m._33;
  corner[1].x = d3engine_Frustum[2].x * m._11 + d3engine_Frustum[2].y * m._21 +
                d3engine_Frustum[2].z * m._31;
  corner[1].y = d3engine_Frustum[2].x * m._12 + d3engine_Frustum[2].y * m._22 +
                d3engine_Frustum[2].z * m._32;
  corner[1].z = d3engine_Frustum[2].x * m._13 + d3engine_Frustum[2].y * m._23 +
                d3engine_Frustum[2].z * m._33;
  corner[2].x = d3engine_Frustum[1].x * m._11 + d3engine_Frustum[1].y * m._21 +
                d3engine_Frustum[1].z * m._31;
  corner[2].y = d3engine_Frustum[1].x * m._12 + d3engine_Frustum[1].y * m._22 +
                d3engine_Frustum[1].z * m._32;
  corner[2].z = d3engine_Frustum[1].x * m._13 + d3engine_Frustum[1].y * m._23 +
                d3engine_Frustum[1].z * m._33;
  corner[3].x = d3engine_Frustum[0].x * m._11 + d3engine_Frustum[0].y * m._21 +
                d3engine_Frustum[0].z * m._31;
  corner[3].y = d3engine_Frustum[0].x * m._12 + d3engine_Frustum[0].y * m._22 +
                d3engine_Frustum[0].z * m._32;
  corner[3].z = d3engine_Frustum[0].x * m._13 + d3engine_Frustum[0].y * m._23 +
                d3engine_Frustum[0].z * m._33;
  for (y = 0; y < D3SKY_ROWS; y++) {
    d3_Lerp3(&corner[0].v, &corner[2].v, y * 0.2f, &edge[0].v);
    d3_Lerp3(&corner[1].v, &corner[3].v, y * 0.2f, &edge[1].v);
    for (x = 0; x < D3SKY_COLS; x++) {
      i = y * D3SKY_COLS + x;
      d3_Lerp3(&edge[0].v, &edge[1].v, x * 0.14285715f,
               &s->dir[i].v);
      d3_Normalize(&s->dir[i].v);
      s->visible[i] = s->dir[i].y > s->horizon;
      s->fog[i] = (unsigned char)min(
          255.0f, max(0.0f, (s->dir[i].y - s->fogstart) *
                                s->fogscale));
    }
  }
  n = 0;
  s->ib->lpVtbl->Lock(s->ib, 0, D3SKY_INDICES * sizeof(unsigned short), (BYTE **)&indices, D3DLOCK_DISCARD);
  for (y = 0; y < D3SKY_ROWS - 1; y++) {
    for (x = 0; x < D3SKY_COLS - 1; x++) {
      /* the last fog test reads visible[.. + 9] (tl:0x44ec71 tests the byte loaded for the visibility test) */
      i = y * 8 + x;
      if (s->visible[i] && s->visible[i + 1] &&
          s->visible[i + 8] && s->visible[i + 9] &&
          (s->fog[i] > 0 || s->fog[i + 1] > 0 ||
           s->fog[i + 8] > 0 || s->visible[i + 9] > 0)) {
        indices[n++] = x + y * 8;
        indices[n++] = x + 1 + y * 8;
        indices[n++] = x + 8 + y * 8;
        indices[n++] = x + 1 + y * 8;
        indices[n++] = x + 9 + y * 8;
        indices[n++] = x + 8 + y * 8;
      }
    }
  }
  s->ib->lpVtbl->Unlock(s->ib);
  s->num_indices = n;
}
/* tl:0x44ecf0, draws the sky: advances every layer's fade and texture offset by the elapsed time, picks the lowest
   layer that is fully opaque and not additive, and draws it and its successors from the sky's buffers without
   clipping or z buffer (not while another sky draw is in flight); returns 0 without a sky, else 1 */

char d3sky_Draw(D3SKY *s) {
  D3SKYLAYER *l, *base;
  int a;

  if (s) {
  if (s->num_buffer == -1)
    d3sky_Build(s);
  s->dt = (float)(d3_Time - s->lasttime);
  s->lasttime = d3_Time;
  if (s->layers) {
    for (l = s->layers; l; l = l->next) {
      if ((l->fade = l->fadespeed * s->dt + l->fade) > 1.0) {
        l->fadespeed = 0;
        l->fade = 1.0f;
      }
      a = (int)((float)l->alpha0 +
                ((float)l->alpha1 - (float)l->alpha0) * l->fade);
      if (a > 0xff)
        a = 0xff;
      l->alpha = a;
      l->offset = (float)fmod(l->speed * s->dt + l->offset, 1.0);
    }
    base = s->layers;
    for (l = base->next; l; l = l->next) {
      if (l->alpha == 0xff && !(l->flags.b[2] & 1) && !(l->flags.b[2] & 2))
        base = l;
    }
    if (base && s->num_buffer > 0 && d3_Busy <= 1) {
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, FALSE);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, D3DZB_FALSE);
      d8_Device->lpVtbl->SetVertexShader(d8_Device, D3SKY_FVF);
      d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, s->vb, sizeof(D3SKYVERTEX));
      d8_Device->lpVtbl->SetIndices(d8_Device, s->ib, 0);
      for (l = base; l; l = l->next)
        d3sky_DrawLayer(s, l);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, TRUE);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE,
                                        d3d_zbuffer ? (d3d_ZEnabled ? D3DZB_USEW : D3DZB_TRUE) : D3DZB_FALSE);
    }
  }
  return 1;
  }
  return 0;
}
/* tl:0x44eed0, the angle of each vertex's view direction; build: also for a new sky (else only marks it for
   d3sky_Build) */

void d3sky_Init(D3SKY *s, char build) {
  D3VECTOR4 dir, edge[2];
  int x, y;

  if (!s)
    return;
  s->num_buffer = -1;
  if (!build)
    return;
  for (y = 0; y < D3SKY_ROWS; y++) {
    d3_Lerp3(&d3engine_Frustum[3].v, &d3engine_Frustum[1].v, y * 0.2f, &edge[0].v);
    d3_Lerp3(&d3engine_Frustum[2].v, &d3engine_Frustum[0].v, y * 0.2f, &edge[1].v);
    for (x = 0; x < D3SKY_COLS; x++) {
      d3_Lerp3(&edge[0].v, &edge[1].v, x * 0.14285715f, &dir.v);
      d3_Normalize(&dir.v);
      s->dir[y * D3SKY_COLS + x].w = (float)atan2(dir.x, dir.z);
    }
  }
}
/* tl:0x44efb0, unlinks the layer l from the sky's list (the head or after its predecessor), releases its texture and frees the layer; does nothing without a sky or layer */

void d3sky_DeleteLayer(D3SKY *s, D3SKYLAYER *l) {
  D3SKYLAYER *p;

  if (s && l) {
    if (s->layers == l)
      s->layers = l->next;
    else {
      for (p = s->layers; p && p->next != l; p = p->next)
        ;
      if (p && p->next == l)
        p->next = l->next;
    }
    tex_Release(l->t);
    mem_Free(l);
  }
}
/* tl:0x44f030, creates a sky layer with texture tex and links it into s: at the head when first, else at the
   tail; returns the layer, 0 when s or tex is missing or the allocation fails */

D3SKYLAYER *d3sky_CreateLayer(D3SKY *s, int first, char *tex, D3TEXFLAGS flags,
                              float scale, float offset, float vscale,
                              float voffset) {
  D3SKYLAYER *l, *ret = 0;
  D3SKYLAYER *p;

  if (s && tex) {
    if (l = mem_Alloc(sizeof(D3SKYLAYER), "d3_sky:CreateLayer")) {
      l->scale = scale;
      l->offset = offset;
      l->speed = 0;
      l->vscale = vscale;
      l->voffset = voffset;
      l->alpha0 = flags.b[0];
      l->alpha1 = flags.b[0];
      l->fade = 1.0f;
      l->fadespeed = 0;
      l->flags = flags;
      l->t = tex_Load(tex, flags, 0, 0);
      if (l->t)
        tex_Reload(l->t);
      if (!first) {
        l->next = 0;
        if (s->layers) {
          for (p = s->layers; p->next; p = p->next)
            ;
          p->next = l;
          return l;
        }
        s->layers = l;
      } else {
        l->next = s->layers;
        s->layers = l;
      }
    }
    ret = l;
  }
  return ret;
}
/* tl:0x44f100, sets the scroll speed of the layer (the caller's units scaled by -1e-06 into the layer's per-ms speed); 0 stops it */

void d3sky_SetLayerSpeed(D3SKY *s, D3SKYLAYER *l, float speed) {
  if (s && l) {
    if (speed != 0.0f)
      l->speed = speed * -1e-06f;
    else
      l->speed = 0;
  }
}
/* tl:0x44f140, fades the layer to alpha in time ms */

void d3sky_FadeLayer(D3SKY *s, D3SKYLAYER *l, unsigned char alpha, float time) {
  if (s && l) {
    /* alpha0 is stored in both arms and the statement order is needed for VC6's registers */
    if (time != 0.0f) {
      l->alpha0 = l->alpha;
      l->fadespeed = 1.0f / time;
      l->alpha1 = alpha;
      l->fade = 0;
    } else {
      l->alpha0 = l->alpha;
      l->fade = 1.0f;
      l->fadespeed = 0;
      l->alpha1 = l->alpha;
    }
  }
}
/* tl:0x44f190, replaces the layer's texture: releases the old one, loads name with the layer's flags and reloads it; the layer keeps no texture when the load fails */

void d3sky_SetLayerTex(D3SKYLAYER *l, char *name) {
  tex_Release(l->t);
  l->t = tex_Load(name, l->flags, 0, 0);
  if (l->t)
    tex_Reload(l->t);
}
/* tl:0x44f1d0, (re)creates the sky's vertex and index buffers (dynamic, write-only, the default pool) and marks the
   sky for d3sky_Build; also after a device reset (name ours) */

void d3sky_CreateBuffers(D3SKY *s) {
  if (s) {
    if (s->vb) {
      d8_RefCount = s->vb->lpVtbl->Release(s->vb);
      s->vb = 0;
    }
    d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, D3SKY_ROWS * D3SKY_COLS * sizeof(D3SKYVERTEX),
                                          D3DUSAGE_WRITEONLY | D3DUSAGE_DONOTCLIP | D3DUSAGE_DYNAMIC, D3SKY_FVF,
                                          D3DPOOL_DEFAULT, &s->vb);
    if (s->ib) {
      d8_RefCount = s->ib->lpVtbl->Release(s->ib);
      s->ib = 0;
    }
    d8_Device->lpVtbl->CreateIndexBuffer(d8_Device, D3SKY_INDICES * sizeof(unsigned short),
                                         D3DUSAGE_WRITEONLY | D3DUSAGE_DONOTCLIP | D3DUSAGE_DYNAMIC, D3DFMT_INDEX16,
                                         D3DPOOL_DEFAULT, &s->ib);
    s->num_buffer = -1;
  }
}
/* tl:0x44f250, releases the sky's index and vertex buffers (also before a device reset; name ours) */

void d3sky_FreeBuffers(D3SKY *s) {
  if (s) {
    if (s->ib) {
      d8_RefCount = s->ib->lpVtbl->Release(s->ib);
      s->ib = 0;
    }
    if (s->vb) {
      d8_RefCount = s->vb->lpVtbl->Release(s->vb);
      s->vb = 0;
    }
    s->num_buffer = -1;
  }
}
/* tl:0x44f2a0, allocates a sky (0x390 bytes, colour white), stores the horizon and fog parameters, creates its buffers, initialises its directions and returns it; 0 when the allocation fails */

D3SKY *d3sky_Create(float horizon, float fogstart, float fogscale) {
  D3SKY *s = mem_Alloc(sizeof(D3SKY), "d3_sky:Create");

  if (s) {
    s->color.col = 0xffffffff;
    s->layers = 0;
    s->horizon = horizon;
    s->lasttime = d3_Time;
    s->dt = 0;
    s->fogstart = fogstart;
    s->fogscale = fogscale;
    d3sky_CreateBuffers(s);
    d3sky_Init(s, 1);
  }
  return s;
}
/* tl:0x44f300, frees a sky: deletes its layers one by one, releases its buffers, then frees the sky itself */

void d3sky_Destroy(D3SKY *s) {
  if (s) {
    while (s->layers)
      d3sky_DeleteLayer(s, s->layers);
    d3sky_FreeBuffers(s);
    mem_Free(s);
  }
}
/* tl:0x44f340, stores the six sky colours of the light sets in d3sky_Colors (dark blue, then rose, light gray, white, light gray, rose) */

void d3sky_InitColors(void) {
  d3sky_Colors[0].col = D3SKY_COLOR0;
  d3sky_Colors[1].col = D3SKY_COLOR_EDGE;
  d3sky_Colors[2].col = D3SKY_COLOR_INNER;
  d3sky_Colors[3].col = D3SKY_COLOR_CENTER;
  d3sky_Colors[4].col = D3SKY_COLOR_INNER;
  d3sky_Colors[5].col = D3SKY_COLOR_EDGE;
}
/* tl:0x44f380, destroys the current sky and clears it */

void d3sky_Free(void) {
  if (d3_Sky) {
    d3sky_Destroy(d3_Sky);
    d3_Sky = 0;
  }
}
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after d3sky_Free, the unit's last
   function) are ours, the minimum that has the fitted key (16, 1):
   1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3_sky_1(int *p, int a) {
  gm_GoodBld[0] = a;
}
