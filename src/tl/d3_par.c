/* d3_par.c (GildeGold_TL.exe) -- the TL's d3_par (tl:0x447b30..0x449e10, between d3_mir and d3_quad): src/d3_par.c
   with the particles drawn as Direct3D 8 point sprites. par_Init sets up the vertex format (with the point size where
   the device takes one) and the dynamic vertex buffer d3_ParVB; par_Draw sorts a system's live particles by
   texture and draws each texture's as one point list; par_DrawAll (d3_Render's) sets the stream and draws every
   system of the default scene. TL-only: par_FreeBuffers (tl:0x447bf0) and par_CreateBuffers (tl:0x447c10), also
   called around a device reset. The list handling and the emitters are the exe's. Names are ours.
   Open: ecmd.h's par_CreateEmitter prototype has the names of the first and third parameters swapped
   (count / parent; the real order is parent, pos, count). */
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
#include "d3_vec.h"
#include "d3_engine.h"
#include "mem.h"
#include "ecmd.h"
#include "d3_par.h"
#include "data_views.h"
#include "d3_tools.h"
#include "ts_texture.h"
#include "d3_pose.h"

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided); /* tl:0x4307d0, d3_scene */
extern int d3_ParMax;
extern DWORD d3_ParFVF;
extern int d3_ParStride;
extern int d3_ParUsed;
extern IDirect3DVertexBuffer8 *d3_ParVB;
extern int d3_DrawnVerts_ari3; /* tl:0xff7aac, d3_engine */

/* tl:0x447b30 (0x455630), empties the default scene's particle list (the head d3_ParHead becomes the end marker
   d3_ParEnd, the tail d3_ParTail the head node d3if_ParLst), picks the vertex format (position and colour, the
   point size where the device's FVF caps allow it) and creates the vertex buffer for d3_ParMax points */

void par_Init(void) {
  d3_ParFVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | (d8_D3DCaps.FVFCaps & D3DFVFCAPS_PSIZE ? D3DFVF_PSIZE : 0);
  d3_ParHead = &d3_ParEnd;
  d3_ParEnd.next = 0;
  d3if_ParLst.prev = 0;
  d3_ParTail = &d3if_ParLst;
  d3_ParStride = d3_ParFVF & D3DFVF_PSIZE ? 20 : 16;
  d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, d3_ParMax * d3_ParStride,
                                        D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC | D3DUSAGE_POINTS, d3_ParFVF,
                                        D3DPOOL_DEFAULT, &d3_ParVB);
  d3_ParUsed = 0;
}
/* tl:0x447bb0 (0x4556b0), deletes every particle system of the default scene (from the head until the end marker)
   and releases the vertex buffer */

void par_DeleteAll(void) {
  while (d3_ParHead != &d3_ParEnd)
    par_Delete(d3_ParHead);
  d8_RefCount = d3_ParVB->lpVtbl->Release(d3_ParVB);
  d3_ParVB = 0;
}
/* tl:0x447bf0, releases the vertex buffer (before a device reset) */

void par_FreeBuffers(void) {
  d8_RefCount = d3_ParVB->lpVtbl->Release(d3_ParVB);
  d3_ParVB = 0;
}
/* tl:0x447c10, creates the vertex buffer again (after a device reset) */

void par_CreateBuffers(void) {
  d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, d3_ParMax * d3_ParStride,
                                        D3DUSAGE_WRITEONLY | D3DUSAGE_DYNAMIC | D3DUSAGE_POINTS, d3_ParFVF,
                                        D3DPOOL_DEFAULT, &d3_ParVB);
  d3_ParUsed = 0;
}
/* 0x4556e0, unlinks a particle system: fixes the neighbours (or the scene's head / tail when it is the first /
   last system) and, in the default scene, the global list head / tail */

void par_Unlink(D3PARTSYS *ps) {
  D3SCENE *s = ps->obj.scene;

  if (ps->prev == &d3if_ParLst)
    s->parHead = ps->next;
  else
    ps->prev->next = ps->next;
  if (ps->next == &d3_ParEnd)
    s->parTail = ps->prev;
  else
    ps->next->prev = ps->prev;
  if (s == d3_DefaultScene) {
    d3_ParHead = s->parHead;
    d3_ParTail = s->parTail;
  }
}
/* 0x455760, deletes a particle system: unlinks it from its scene (or its list), releases its texture and
   frees its particle, point and polygon arrays and the system itself */

void par_Delete(D3PARTSYS *ps) {
  D3SCENE *s = ps->obj.scene;

  if (s == d3_DefaultScene) {
    ps->next->prev = ps->prev;
    ps->prev->next = ps->next;
    if (ps == s->parHead)
      s->parHead = ps->next;
    if (ps == s->parTail)
      s->parTail = ps->next;
  } else
    par_Unlink(ps);
  if (ps->tex)
    tex_Release(ps->tex);
  mem_Free(ps->particles);
  ps->particles = 0;
  mem_Free(ps->texs);
  ps->texs = 0;
  mem_Free(ps->live);
  ps->live = 0;
  mem_Free(ps);
}

/* the particle at byte offset j, j a multiple of sizeof(D3PARTICLE). @original why: par_Create's init loop
   addresses [particles + j + field] with the base first; ps->particles[i] (any operand order, i or j as the index)
   gives [j + particles + field] (shape, 22 ins), a D3PARTICLE * walk is draft. */
#define PAR_AT(ps, j) ((D3PARTICLE *)((char *)(ps)->particles + (j)))

/* tl:0x447d90 (0x455830), allocates a particle system for count particles with texture tex, initializes every particle
   and appends the system to the default scene's list (d3_ParTail / d3_ParEnd). Returns 0 when size or
   count is not positive or the texture cannot be loaded. */
D3PARTSYS *par_Create(int count, char *tex, D3TEXFLAGS flags, float size,
                      void *parent, D3PARTCB cb) {
  D3PARTSYS *ps = 0;
  struct TSTEXTURE *h;
  int i;
  unsigned long now;
  unsigned int j;

  if (size > 0.0 && (unsigned)count > 0) {
    h = tex_Load(tex, flags, 0, 0);
    if (h) {
      tex_Reload(h);
      ps = mem_Alloc(0x31c, "d3_par:ParticleSystem");
      ps->tex = h;
      ps->texindex = h - tst_Textures;
      ps->count = count;
      ps->size = size;
      ps->callback = cb;
      ps->particles = mem_Alloc(count * 0x54, "d3_par:Particles");
      ps->texs = mem_Alloc(ps->count * 4, "d3_par:TexIndices");
      ps->live = mem_Alloc(ps->count * 4, "d3_par:PartIndices");
      i = 0;
      ps->v00.x = 0;
      ps->v00.y = 0;
      ps->v00.z = 0;
      ps->v00.w = 0;
      ps->v10.x = 0;
      ps->v10.y = 0;
      ps->v10.z = 0;
      ps->v10.w = 0;
      ps->lasttime = 0;
      ps->flags = 0;
      now = d3_Time;
      if (i < ps->count) {
        j = 0;
        do {
          PAR_AT(ps, j)->pos.x = 0;
          PAR_AT(ps, j)->pos.y = 0;
          PAR_AT(ps, j)->pos.z = 0;
          PAR_AT(ps, j)->vel.x = 0;
          PAR_AT(ps, j)->vel.y = 0;
          PAR_AT(ps, j)->vel.z = 0;
          PAR_AT(ps, j)->time = now;
          PAR_AT(ps, j)->size = ps->size;
          PAR_AT(ps, j)->flags &= 0xfe;
          PAR_AT(ps, j)->frame = 0;
          PAR_AT(ps, j)->color = 0xffffffff;
          i++;
          j += sizeof(D3PARTICLE);
        } while (i < ps->count);
      }
      ps->obj.flags |= D3OF_F3;
      d3_InitObject(&ps->obj);
      ps->obj.parent = parent;
      ps->obj.scene = d3_DefaultScene;
      ps->prev = d3_ParTail;
      ps->next = &d3_ParEnd;
      d3_ParTail->next = ps;
      d3_ParTail = ps;
    }
  }
  return ps;
}
/* 0x455a20, moves the position of the system's embedded object (the particles are placed relative to it) */

void par_SetPos(D3PARTSYS *ps, const D3VECTOR *pos) {
  if (ps)
    d3_SetObjectPos(&ps->obj, pos);
}
/* 0x455a40, orientation from a direction and a roll angle */

void par_SetDir(D3PARTSYS *ps, D3VECTOR *dir, float roll) {
  D3MATRIX m;
  D3VECTOR rot;

  if (ps) {
    d3_MakeBasis(dir, roll, &m);
    d3_MatToAngles(&m, &rot);
    d3_SetObjectRot(&ps->obj, &rot);
  }
}
/* the point sprites in d3_ParVB: with the point size (D3DFVF_PSIZE) and without */
typedef struct PARPOINTS {
  float x, y, z;
  float size;
  DWORD color;
} PARPOINTS;
typedef struct PARPOINT {
  float x, y, z;
  DWORD color;
} PARPOINT;

/* tl:0x447ff0 (0x455a90), per-frame update and draw of a particle system: runs its callback (no callback or a zero
   return deletes the system), lists the live particles with their textures (the animation frame's), then draws
   them texture by texture as point lists from d3_ParVB in the system's world transform: each particle's own size
   where the device takes one, else their mean size as the point size. The vertices used grow by the live count
   per texture. The point pointer vs is a block local of the per-particle-size branch (round 18, climb.py):
   then the first loop's particle offset shares vs / ps's argument slot (esp+0x74) as in the image; as a
   function-scope local vs was live for the frame packer across the first loop and the offset took a slot of its
   own (15 bytes; round 12's c2frame finding). */

void par_Draw(D3PARTSYS *ps) {
  D3MATRIX m;
  D3PARTICLE *p;
  TSTEXTURE *tex;
  PARPOINT *v;
  float size;
  int i, k, n, cnt;
  unsigned int j;

  if (ps->callback && ps->callback(ps, d3_Time)) {
    d3_TriCnt_val += ps->count * 2;
    d3_VertexCount += ps->count * 4;
    n = 0;
    for (i = 0; i < ps->count; i++) {
      p = &ps->particles[i];
      if ((p->flags & 1) && p->a > 0) {
        ps->texs[n] = p->frame > 0 ? tex_GetFrame(ps->texindex, p->frame) : ps->tex;
        ps->live[n] = p;
        n++;
      }
    }
    d3_WorldMatrix(&ps->obj, (ps->obj.state & D3OF_NOCAMERA) ? 0 : d3_pCamera, 0, &m);
    d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, (D3DMATRIX *)&m);
    for (i = 0; i < n; i++) {
      tex = ps->texs[i];
      if (tex) {
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)tex->d3dtex);
        d3_SetBlendState(tex->flags.b[0], tex->flags.b[2] & 1, tex->colorkey, (tex->flags.b[2] >> 1) & 1, 1);
        if (n - i > d3_ParMax - d3_ParUsed)
          d3_ParUsed = 0;
        cnt = 0;
        if (d3_ParFVF & D3DFVF_PSIZE) {
          PARPOINTS *vs; /* a block local: its slot is ps's argument slot (esp+0x74) */
          d3_ParVB->lpVtbl->Lock(d3_ParVB, d3_ParUsed * d3_ParStride, (n - i) * d3_ParStride, (BYTE **)&vs,
                                 d3_ParUsed ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD);
          for (k = i; k < n; k++) {
            if (ps->texs[k] == ps->texs[i]) {
              p = ps->live[k];
              vs->x = p->pos.x;
              vs->y = p->pos.y;
              vs->z = p->pos.z;
              vs->size = p->size;
              if (tex->flags.b[2] & 1)
                vs->color = D3DCOLOR_ARGB(p->a, p->r * p->a >> 8, p->g * p->a >> 8, p->b * p->a >> 8);
              else
                vs->color = p->color;
              vs++;
              cnt++;
              if (k > i)
                ps->texs[k] = 0;
            }
          }
        } else {
          size = 0;
          d3_ParVB->lpVtbl->Lock(d3_ParVB, d3_ParUsed * d3_ParStride, (n - i) * d3_ParStride, (BYTE **)&v,
                                 d3_ParUsed ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD);
          for (k = i; k < n; k++) {
            if (ps->texs[k] == ps->texs[i]) {
              p = ps->live[k];
              v->x = p->pos.x;
              v->y = p->pos.y;
              v->z = p->pos.z;
              size += p->size;
              if (tex->flags.b[2] & 1)
                v->color = D3DCOLOR_ARGB(p->a, p->r * p->a >> 8, p->g * p->a >> 8, p->b * p->a >> 8);
              else
                v->color = p->color;
              v++;
              cnt++;
              if (k > i)
                ps->texs[k] = 0;
            }
          }
          size /= cnt;
          d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_POINTSIZE, *(DWORD *)&size);
        }
        d3_ParVB->lpVtbl->Unlock(d3_ParVB);
        d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_POINTLIST, d3_ParUsed, cnt);
        d3_ParUsed += n;
        ps->texs[i] = 0;
      }
    }
    d3_DrawnVerts_ari3 += n;
    d3_SortCount_cnt += n;
  } else
    par_Delete(ps);
}
/* tl:0x448470, draws the default scene's particle systems (d3_Render): the vertex colours on, the stream d3_ParVB in
   its format, then par_Draw for each system */

void par_DrawAll(void) {
  D3PARTSYS *ps, *next;

  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_COLORVERTEX, TRUE);
  d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, d3_ParVB, d3_ParStride);
  d8_Device->lpVtbl->SetVertexShader(d8_Device, d3_ParFVF);
  for (ps = d3_ParHead; ps != &d3_ParEnd; ps = next) {
    next = ps->next;
    par_Draw(ps);
  }
  d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, 0, 0);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_COLORVERTEX, FALSE);
}
/* 0x456350, emitter type 0: particles start on a sphere shell (radius between size[0] and size[1]) and
   fly outwards (inwards if size[0] > size[1]) with the speed of dir */

char par_EmitterCB0(D3PARTSYS *ps, unsigned long time) {
  int frames = 1;
  D3PARTICLE *p;
  D3PARTSYS *e;
  D3VECTOR4 r;
  float dt, s, speed, rad;
  int max, spawned, i, age;
  unsigned char fl;
  float *sz;

  e = ps;
  if (ps->lasttime == time)
    return 1;
  s = (float)sqrt(e->dir.x * e->dir.x + e->dir.y * e->dir.y +
                  e->dir.z * e->dir.z);
  speed = s;
  if (e->psize[0] > e->psize[1])
    speed = -speed;
  if (e->istrigger)
    max = (int)(ps->count * e->maxtrigger);
  else
    max = ps->count;
  if (ps->tex && ps->tex->frames > 0)
    frames = ps->tex->frames;
  ps->inv_alpha0 = 1.0f / e->alpha[0];
  ps->inv_alpha_gap = 1.0f / (e->alpha[2] - e->alpha[1]);
  ps->inv_size = 1.0f / (float)fabs(e->psize[1] - e->psize[0]);
  spawned = 0;
  p = ps->particles;
  for (i = 0; i < ps->count; i++, p++) {
    if (!(p->flags & 1)) {
      if (spawned < max && (!e->istrigger || e->trigger)) {
        spawned++;
        p->phase[0] = PAR_RND() * 6.2831855f;
        p->phase[1] = PAR_RND() * 6.2831855f;
        p->phase[2] = PAR_RND() * 6.2831855f;
        p->phase[3] = PAR_RND() * 6.2831855f;
        p->vel.w = PAR_RND() * 6.2831855f;
        p->frame = i % frames;
        p->r = (rand() & e->a) + e->r;
        p->g = (rand() & e->a) + e->g;
        p->b = (rand() & e->a) + e->b;
        p->a = 0;
        p->time = time;
        r.x = PAR_RND() - 0.5f;
        r.y = PAR_RND() - 0.5f;
        r.z = PAR_RND() - 0.5f;
        d3_Normalize(&r.v);
        if (!e->initfill && !e->rebirthfill) {
          p->birth = time;
          p->base[0] = (e->psize[0]) * r.x;
          p->base[1] = (e->psize[0]) * r.y;
          p->base[2] = (e->psize[0]) * r.z;
        } else {
          float f = PAR_RND();
          p->birth = (unsigned long)(time - e->alpha[2] * f);
          rad = min(e->psize[0], e->psize[1]);
          rad += (max(e->psize[0], e->psize[1]) - rad) * f;
          p->base[0] = r.x * rad;
          p->base[1] = r.y * rad;
          p->base[2] = r.z * rad;
        }
        p->vel.x = r.x * speed;
        p->vel.y = r.y * speed;
        p->vel.z = r.z * speed;
        r.x = PAR_RND();
        r.y = PAR_RND();
        r.z = PAR_RND();
        r.x *= e->rnd[0];
        r.y *= e->rnd[1];
        r.z *= e->rnd[2];
        p->vel.x += r.x;
        p->vel.y += r.y;
        p->vel.z += r.z;
        r.x = (float)sin(p->phase[0]);
        r.y = (float)sin(p->phase[1]);
        r.z = (float)sin(p->phase[2]);
        r.w = (float)sin(p->phase[3]);
        p->pos.x = r.x * e->amp[0] + p->base[0];
        p->pos.y = r.y * e->amp[1] + p->base[1];
        p->pos.z = r.z * e->amp[2] + p->base[2];
        /* mark alive; the flags read before the size store and the size written through a pointer are
           needed for VC6's order (flags load hoisted, byte store after the size fstp) */
        fl = p->flags | 1;
        sz = &p->size;
        *sz = r.w * e->amp3 + ps->size;
        p->flags = fl;
      }
    } else {
      dt = (float)(time - p->time);
      if (dt > 150.0f) {
        dt = 0.0f;
        p->birth += time - p->time;
      }
      age = time - p->birth;
      p->time = time;
      if (e->texmode)
        p->frame = age / e->texmode % frames;
      p->phase[0] += dt * e->phase[0];
      p->phase[1] += dt * e->phase[1];
      p->phase[2] += dt * e->phase[2];
      p->phase[3] += dt * e->phase3;
      p->phase[0] = (float)fmod(p->phase[0], 6.2831855f);
      p->phase[1] = (float)fmod(p->phase[1], 6.2831855f);
      p->phase[2] = (float)fmod(p->phase[2], 6.2831855f);
      p->phase[3] = (float)fmod(p->phase[3], 6.2831855f);
      p->vel.w = (float)fmod(dt * e->phase4 + p->vel.w, 6.2831855f);
      p->vel.x += dt * e->acc[0];
      p->vel.y += dt * e->acc[1];
      p->vel.z += dt * e->acc[2];
      r.x = e->vel[0] + p->vel.x;
      r.y = e->vel[1] + p->vel.y;
      r.z = e->vel[2] + p->vel.z;
      p->base[0] += dt * r.x;
      p->base[1] += dt * r.y;
      p->base[2] += dt * r.z;
      r.x = (float)sin(p->phase[0]);
      r.y = (float)sin(p->phase[1]);
      r.z = (float)sin(p->phase[2]);
      r.w = (float)sin(p->phase[3]);
      p->pos.x = r.x * e->amp[0] + p->base[0];
      p->pos.y = r.y * e->amp[1] + p->base[1];
      p->pos.z = r.z * e->amp[2] + p->base[2];
      p->size = r.w * e->amp3 + ps->size;
      p->pos.w = (float)sin(p->vel.w) * e->amp4 + e->time;
      if ((e->plane3 < 0.0f && p->pos.z < e->plane3) ||
          (e->plane3 > 0.0f && p->pos.z > e->plane3)) {
        p->pos.z = e->plane3;
        p->vel.x *= e->plane[0];
        p->vel.y *= e->plane[1];
        p->vel.z *= e->plane[2];
      }
      if (age < e->alpha[0]) {
        p->a = (unsigned char)max(
            0.0f, min(255.0f, (1.0f - (e->alpha[0] - age) * ps->inv_alpha0) *
                                  p->pos.w));
      } else if (age < e->alpha[1]) {
        p->a = (unsigned char)max(0.0f, min(255.0f, p->pos.w));
      } else if (age < e->alpha[2]) {
        p->a = (unsigned char)max(
            0.0f,
            min(255.0f, ((e->alpha[2] - age) * p->pos.w) * ps->inv_alpha_gap));
      } else {
        p->flags &= ~1;
        ps->flags++;
      }
    }
  }
  if (e->initfill)
    e->initfill = 0;
  if (e->trigger)
    e->trigger = 0;
  ps->lasttime = time;
  return !(e->triggeronce && (int)ps->flags >= max);
}
/* 0x456b60, emitter type 1: particles start on a disc of radius size[0] and fly towards the disc of
   radius size[1] at height size[2] (a cone) */

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between par_EmitterCB0 and par_EmitterCB1) are ours, the
   minimum that has the fitted key (144, 12): 21 stores through p, 12 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_d3_par_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
}
char par_EmitterCB1(D3PARTSYS *ps, unsigned long time) {
  int frames = 1;
  D3PARTICLE *p;
  D3PARTSYS *e;
  D3VECTOR4 r;
  float dt, s, speed, rad;
  int max, spawned, i, age;

  e = ps;
  if (ps->lasttime == time)
    return 1;
  s = (float)sqrt(e->dir.x * e->dir.x + e->dir.y * e->dir.y +
                  e->dir.z * e->dir.z);
  speed = s;
  if (e->istrigger)
    max = (int)(ps->count * e->maxtrigger);
  else
    max = ps->count;
  if (ps->tex && ps->tex->frames > 0)
    frames = ps->tex->frames;
  ps->inv_alpha0 = 1.0f / e->alpha[0];
  ps->inv_alpha_gap = 1.0f / (e->alpha[2] - e->alpha[1]);
  ps->inv_size = 1.0f / e->psize[2];
  ps->size_ratio = e->psize[1] / e->psize[0];
  spawned = 0;
  p = ps->particles;
  for (i = 0; i < ps->count; i++, p++) {
    if (!(p->flags & 1)) {
      if (spawned < max && (!e->istrigger || e->trigger)) {
        spawned++;
        p->phase[0] = PAR_RND() * 6.2831855f;
        p->phase[1] = PAR_RND() * 6.2831855f;
        p->phase[2] = PAR_RND() * 6.2831855f;
        p->phase[3] = PAR_RND() * 6.2831855f;
        p->vel.w = PAR_RND() * 6.2831855f;
        p->frame = i % frames;
        p->r = (rand() & e->a) + e->r;
        p->g = (rand() & e->a) + e->g;
        p->b = (rand() & e->a) + e->b;
        p->a = 0;
        p->time = time;
        r.x = PAR_RND() - 0.5f;
        r.y = (float)rand() / RAND_MAX - 0.5f;
        r.z = 0.0f;
        d3_Normalize(&r.v);
        if (!e->initfill && !e->rebirthfill) {
          p->birth = time;
          rad = PAR_RND() * e->psize[0];
          p->base[0] = r.x * rad;
          p->base[1] = r.y * rad;
          p->base[2] = r.z * rad;
          if (e->psize[0] != 0.0f)
            rad *= ps->size_ratio;
          else {
            p->base[0] = 0.0f;
            p->base[1] = 0.0f;
            p->base[2] = 0.0f;
            rad = PAR_RND() * e->psize[1];
          }
          r.x *= rad;
          r.y *= rad;
          r.z = e->psize[2];
          r.x -= p->base[0];
          r.y -= p->base[1];
          r.z -= p->base[2];
          d3_Normalize(&r.v);
          p->vel.x = r.x * speed;
          p->vel.y = r.y * speed;
          p->vel.z = r.z * speed;
        } else {
          float f;
          if (e->psize[0] != 0.0f) {
            rad = PAR_RND() * e->psize[0];
            p->base[0] = r.x * rad;
            p->base[1] = r.y * rad;
            p->base[2] = r.z * rad;
            rad *= ps->size_ratio;
          } else {
            p->base[0] = 0.0f;
            p->base[1] = 0.0f;
            p->base[2] = 0.0f;
            rad = PAR_RND() * e->psize[1];
          }
          r.x *= rad;
          r.y *= rad;
          r.z = e->psize[2];
          r.x -= p->base[0];
          r.y -= p->base[1];
          r.z -= p->base[2];
          d3_Normalize(&r.v);
          f = PAR_RND();
          p->birth = (unsigned long)(time - e->alpha[2] * f);
          f *= e->psize[2];
          p->base[0] += r.x * f;
          p->base[1] += r.y * f;
          p->base[2] += f * r.z;
          /* the velocity written in both arms (VC6 tail-merges them) gives speed the weight
             that puts it into the dead `time` slot, as in the original */
          p->vel.x = r.x * speed;
          p->vel.y = r.y * speed;
          p->vel.z = r.z * speed;
        }
        r.x = PAR_RND();
        r.y = PAR_RND();
        r.z = PAR_RND();
        r.x *= e->rnd[0];
        r.y *= e->rnd[1];
        r.z *= e->rnd[2];
        p->vel.x += r.x;
        p->vel.y += r.y;
        p->vel.z += r.z;
        r.x = (float)sin(p->phase[0]);
        r.y = (float)sin(p->phase[1]);
        r.z = (float)sin(p->phase[2]);
        r.w = (float)sin(p->phase[3]);
        p->pos.x = r.x * e->amp[0] + p->base[0];
        p->pos.y = r.y * e->amp[1] + p->base[1];
        p->pos.z = r.z * e->amp[2] + p->base[2];
        p->size = r.w * e->amp3 + ps->size;
        p->flags |= 1;
      }
    } else {
      dt = (float)(time - p->time);
      if (dt > 150.0f) {
        dt = 0.0f;
        p->birth += time - p->time;
      }
      age = time - p->birth;
      p->time = time;
      if (e->texmode)
        p->frame = age / e->texmode % frames;
      p->phase[0] += dt * e->phase[0];
      p->phase[1] += dt * e->phase[1];
      p->phase[2] += dt * e->phase[2];
      p->phase[3] += dt * e->phase3;
      p->phase[0] = (float)fmod(p->phase[0], 6.2831855f);
      p->phase[1] = (float)fmod(p->phase[1], 6.2831855f);
      p->phase[2] = (float)fmod(p->phase[2], 6.2831855f);
      p->phase[3] = (float)fmod(p->phase[3], 6.2831855f);
      p->vel.w = (float)fmod(dt * e->phase4 + p->vel.w, 6.2831855f);
      p->vel.x += dt * e->acc[0];
      p->vel.y += dt * e->acc[1];
      p->vel.z += dt * e->acc[2];
      r.x = e->vel[0] + p->vel.x;
      r.y = e->vel[1] + p->vel.y;
      r.z = e->vel[2] + p->vel.z;
      p->base[0] += dt * r.x;
      p->base[1] += dt * r.y;
      p->base[2] += dt * r.z;
      r.x = (float)sin(p->phase[0]);
      r.y = (float)sin(p->phase[1]);
      r.z = (float)sin(p->phase[2]);
      r.w = (float)sin(p->phase[3]);
      p->pos.x = r.x * e->amp[0] + p->base[0];
      p->pos.y = r.y * e->amp[1] + p->base[1];
      p->pos.z = r.z * e->amp[2] + p->base[2];
      p->size = r.w * e->amp3 + ps->size;
      p->pos.w = (float)sin(p->vel.w) * e->amp4 + e->time;
      if ((e->plane3 < 0.0f && p->pos.z < e->plane3) ||
          (e->plane3 > 0.0f && p->pos.z > e->plane3)) {
        p->pos.z = e->plane3;
        p->vel.x *= e->plane[0];
        p->vel.y *= e->plane[1];
        p->vel.z *= e->plane[2];
      }
      if (age < e->alpha[0]) {
        p->a = (unsigned char)max(
            0.0f, min(255.0f, (1.0f - (e->alpha[0] - age) * ps->inv_alpha0) *
                                  p->pos.w));
      } else if (age < e->alpha[1]) {
        p->a = (unsigned char)max(0.0f, min(255.0f, p->pos.w));
      } else if (age < e->alpha[2]) {
        p->a = (unsigned char)max(
            0.0f,
            min(255.0f, ((e->alpha[2] - age) * p->pos.w) * ps->inv_alpha_gap));
      } else {
        p->flags &= ~1;
        ps->flags++;
      }
    }
  }
  if (e->initfill)
    e->initfill = 0;
  if (e->trigger)
    e->trigger = 0;
  ps->lasttime = time;
  return !(e->triggeronce && (int)ps->flags >= max);
}
/* 0x457460, emitter type 2: particles drift on a sine wave around a moving base position */

char par_EmitterCB2(D3PARTSYS *ps, unsigned long time) {
  int frames = 1;
  D3PARTICLE *p;
  D3PARTSYS *e;
  D3VECTOR4 r;
  float s0, s1, s2, s3;
  float dt;
  int max, spawned, i, age;

  e = ps;
  if (ps->lasttime == time)
    return 1;
  if (e->istrigger)
    max = (int)(ps->count * e->maxtrigger);
  else
    max = ps->count;
  if (ps->tex && ps->tex->frames > 0)
    frames = ps->tex->frames;
  ps->inv_alpha0 = 1.0f / e->alpha[0];
  ps->inv_alpha_gap = 1.0f / (e->alpha[2] - e->alpha[1]);
  spawned = 0;
  p = ps->particles;
  for (i = 0; i < ps->count; i++, p++) {
    if (!(p->flags & 1)) {
      if (spawned < max && (!e->istrigger || e->trigger)) {
        spawned++;
        p->phase[0] = PAR_RND() * 6.2831855f;
        p->phase[1] = PAR_RND() * 6.2831855f;
        p->phase[2] = PAR_RND() * 6.2831855f;
        p->phase[3] = PAR_RND() * 6.2831855f;
        p->vel.w = PAR_RND() * 6.2831855f;
        p->frame = i % frames;
        p->r = (rand() & e->a) + e->r;
        p->g = (rand() & e->a) + e->g;
        p->b = (rand() & e->a) + e->b;
        p->a = 0;
        p->time = time;
        r.x = PAR_RND() * 2.0f - 1.0f;
        r.y = PAR_RND() * 2.0f - 1.0f;
        r.z = PAR_RND() * 2.0f - 1.0f;
        p->base[0] = r.x * e->psize[0];
        p->base[1] = r.y * e->psize[1];
        p->base[2] = r.z * e->psize[2];
        if (e->rebirthfill) {
          float f = PAR_RND();
          p->birth = (unsigned long)(time - e->alpha[2] * f);
        } else
          p->birth = time;
        p->vel.x = PAR_RND();
        p->vel.y = PAR_RND();
        p->vel.z = PAR_RND();
        p->vel.x = e->rnd[0] * p->vel.x;
        p->vel.y = e->rnd[1] * p->vel.y;
        p->vel.z = e->rnd[2] * p->vel.z;
        p->flags |= 1;
      }
    } else {
      dt = (float)(time - p->time);
      if (dt > 150.0f) {
        dt = 0.0f;
        p->birth += time - p->time;
      }
      p->time = time;
      if (e->texmode)
        p->frame = (int)(time - p->birth) / e->texmode % frames;
      p->phase[0] += dt * e->phase[0];
      p->phase[1] += dt * e->phase[1];
      p->phase[2] += dt * e->phase[2];
      p->phase[3] += dt * e->phase3;
      p->phase[0] = s0 = (float)fmod(p->phase[0], 6.2831855f);
      p->phase[1] = s1 = (float)fmod(p->phase[1], 6.2831855f);
      p->phase[2] = s2 = (float)fmod(p->phase[2], 6.2831855f);
      p->phase[3] = s3 = (float)fmod(p->phase[3], 6.2831855f);
      p->vel.w = (float)fmod(dt * e->phase4 + p->vel.w, 6.2831855f);
      p->vel.x += dt * e->acc[0];
      p->vel.y += dt * e->acc[1];
      p->vel.z += dt * e->acc[2];
      r.x = e->vel[0] + p->vel.x;
      r.y = e->vel[1] + p->vel.y;
      r.z = e->vel[2] + p->vel.z;
      p->base[0] += dt * r.x;
      p->base[1] += dt * r.y;
      p->base[2] += dt * r.z;
      r.x = (float)sin(s0);
      r.y = (float)sin(s1);
      r.z = (float)sin(s2);
      r.w = (float)sin(s3);
      p->pos.x = r.x * e->amp[0] + p->base[0];
      p->pos.y = r.y * e->amp[1] + p->base[1];
      p->pos.z = r.z * e->amp[2] + p->base[2];
      p->size = r.w * e->amp3 + ps->size;
      p->pos.w = (float)sin(p->vel.w) * e->amp4 + e->time;
      if ((e->plane3 < 0.0f && p->pos.z < e->plane3) ||
          (e->plane3 > 0.0f && p->pos.z > e->plane3)) {
        p->pos.z = e->plane3;
        p->vel.x *= e->plane[0];
        p->vel.y *= e->plane[1];
        p->vel.z *= e->plane[2];
      }
      age = time - p->birth;
      if (age < e->alpha[0]) {
        p->a = (unsigned char)max(
            0.0f, min(255.0f, (1.0f - (e->alpha[0] - age) * ps->inv_alpha0) *
                                  p->pos.w));
      } else if (age < e->alpha[1]) {
        p->a = (unsigned char)max(0.0f, min(255.0f, p->pos.w));
      } else if (age < e->alpha[2]) {
        p->a = (unsigned char)max(
            0.0f,
            min(255.0f, (e->alpha[2] - age) * ps->inv_alpha_gap * p->pos.w));
      } else {
        p->flags &= ~1;
        ps->flags++;
      }
    }
  }
  if (e->initfill)
    e->initfill = 0;
  if (e->trigger)
    e->trigger = 0;
  ps->lasttime = time;
  return !(e->triggeronce && (int)ps->flags >= max);
}
/* 0x457b30. The first parameter is the parent (ecmd.h names it count), the third the particle count. */

D3PARTSYS *par_CreateEmitter(int parent, const D3VECTOR *pos, int count,
                             char *tex, OCMDTEXFLAGS flags, float size,
                             D3EMITTERCFG *cfg) {
  D3PARTSYS *ps = 0;

  if (cfg->type == 0)
    ps =
        par_Create(count, tex, flags.tex, size, (void *)parent, par_EmitterCB0);
  else if (cfg->type == 1)
    ps =
        par_Create(count, tex, flags.tex, size, (void *)parent, par_EmitterCB1);
  else if (cfg->type == 2)
    ps =
        par_Create(count, tex, flags.tex, size, (void *)parent, par_EmitterCB2);
  if (ps) {
    par_SetPos(ps, pos);
    D3_COPY(&ps->cfg, cfg, sizeof(D3EMITTERCFG));
    par_SetDir(ps, &ps->dir, 0.0f);
    if (ps->triggeronce) {
      ps->flags = 0;
      ps->trigger = 1;
    }
  }
  return ps;
}

int d3_ParMax = 0x1000; /* tl:0x626504, the points d3_ParVB holds */
DWORD d3_ParFVF = 0;     /* tl:0x661a30, the points' vertex format (par_Init) */
int d3_ParStride = 0;    /* tl:0x661a34, their size: 20 with the point size, else 16 */
int d3_ParUsed = 0;      /* tl:0x661a38, the points of d3_ParVB used since its last discard */
D3PARTSYS d3_ParEnd; /* tl:0xfe5a80, particle system list end marker */
IDirect3DVertexBuffer8 *d3_ParVB; /* tl:0xfe5d9c, the points (par_Init, par_CreateBuffers) */
