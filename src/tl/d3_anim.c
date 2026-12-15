/* d3_anim.c (GildeGold_TL.exe) -- the TL's d3_anim (tl:0x42a8b0..0x42ffc0, before d3_d3d): src/d3_anim.c with the
   animated points written into a D3DX mesh. The cache, slots, root motion, bones and path animations are the exe's;
   d3anim_Purge follows d3anim_Release and d3anim_StartAnim / d3anim_CalculateAnimNormals come before
   d3anim_MaxRadius in the image. New in the TL: d3anim_CreateAnimMesh (tl:0x42e9d0, the dynamic mesh of an animated
   stock object, d3anim_StartAnim makes it), d3anim_BlendWeights (tl:0x42ecd0, d3_vtx's d3_AnimBlendWeights),
   d3anim_WriteVerts (tl:0x42ee30, d3_vtx's d3_TransformVerts into the vertex buffer) and d3anim_GetMesh (tl:0x42fe50).
   Names are ours. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include "d8_vesa.h"
#include "d3.h"
#include "d3_anim.h"
#include "d3_engine.h"
#include "d3_light.h"
#include "d3_vec.h"
#include "mem.h"
#include "ts_texture.h"
#include "d3_pose.h"
#include "d3_io_t.h" /* D3BGF: the meshes d3anim_CreateMorphAnim morphs between */

extern D3ANIMDATA
    d3engine_First; /* tl:0xfe74c0, list head */
unsigned int d3anim_CacheMax = 4194304; /* tl:0x624d3c, bytes */

ID3DXMesh *d3anim_CreateAnimMesh(D3BGF *m); /* tl:0x42e9d0 */

/* the copy of d3anim_CreateAnimMesh: dst named in the asm, src and size through temps (as d3_d3d.h's D3_COPY_TO) */
/* clang-format off */
#define D3ANIM_COPY_TO(var, src, size) {                            \
    int _cn = (size); void *_cs = (src);                            \
    __asm mov edi, var                                              \
    __asm mov esi, _cs                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle D3_COPY_LABEL(__LINE__)                               \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm D3_COPY_LABEL(__LINE__): add ecx, ebx                     \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* tl:0x42a8b0, applies the root motion between two key frames: adds the frames' move delta (flags bit 0), in
   object space, to the object position, and the turn delta (flags bit 1) to its rotation. No return value */
void d3anim_ApplyRootMotion(D3OBJECT *obj, D3ANIMSLOT *s, int from, int to,
                            int flags) {
  D3VECTOR4 d, v;

  if ((flags & 1) == 1) {
    d.x = s->data->frames[to].move.x - s->data->frames[from].move.x;
    d.y = s->data->frames[to].move.y - s->data->frames[from].move.y;
    d.z = s->data->frames[to].move.z - s->data->frames[from].move.z;
    v.x = d.x * obj->matrix._11 + d.y * obj->matrix._21 + d.z * obj->matrix._31;
    v.y = d.x * obj->matrix._12 + d.y * obj->matrix._22 + d.z * obj->matrix._32;
    v.z = d.x * obj->matrix._13 + d.y * obj->matrix._23 + d.z * obj->matrix._33;
    v.x += obj->pos.x;
    v.y += obj->pos.y;
    v.z += obj->pos.z;
    d3_SetObjectPos(obj, &v.v);
  }
  if ((flags & 2) == 2) {
    d.x = s->data->frames[to].turn.x - s->data->frames[from].turn.x;
    d.y = s->data->frames[to].turn.y - s->data->frames[from].turn.y;
    d.z = s->data->frames[to].turn.z - s->data->frames[from].turn.z;
    d.x += obj->rotation.x;
    d.y += obj->rotation.y;
    d.z += obj->rotation.z;
    d3_SetObjectRot(obj, &d.v);
  }
}
/* tl:0x42aa40, applies the root-motion translation from the slot's last position (lastFrame/lastSub) up to
   frame/sub (flags bit 0), then stores that position in the slot. No return value */

void d3anim_ApplyMotionTo(D3OBJECT *obj, D3ANIMSLOT *s, int sub, int frame,
                          int flags) {
  D3ANIMDATA *data = s->data;
  int key = s->lastFrame;
  int n1 = data->frames[frame].count;
  int sub0 = s->lastSub;
  int n0 = data->frames[key].count;
  D3VECTOR4 d, sum;
  float f;
  int i;

  if (sub != sub0 || frame != key) {
    if ((flags & 1) == 1) {
      if (key < frame) {
        f = 1.0f - (float)sub0 / n0;
        d.x = data->frames[key + 1].move.x - data->frames[key].move.x;
        d.y = data->frames[key + 1].move.y - data->frames[key].move.y;
        d.z = data->frames[key + 1].move.z - data->frames[key].move.z;
        sum.x = d.x * f;
        sum.y = d.y * f;
        sum.z = d.z * f;
      } else {
        sum.x = 0.0f;
        sum.y = 0.0f;
        sum.z = 0.0f;
      }
      for (i = key + 1; i < frame; i++) {
        d.x = data->frames[i + 1].move.x - data->frames[i].move.x;
        d.y = data->frames[i + 1].move.y - data->frames[i].move.y;
        d.z = data->frames[i + 1].move.z - data->frames[i].move.z;
        sum.x += d.x;
        sum.y += d.y;
        sum.z += d.z;
      }
      if (key == frame)
        f = (float)(sub - sub0) / n1;
      else
        f = (float)sub / n1;
      d.x = data->frames[frame + 1].move.x - data->frames[frame].move.x;
      d.y = data->frames[frame + 1].move.y - data->frames[frame].move.y;
      d.z = data->frames[frame + 1].move.z - data->frames[frame].move.z;
      d.x *= f;
      d.y *= f;
      d.z *= f;
      sum.x += d.x;
      sum.y += d.y;
      sum.z += d.z;
      d.x = sum.x * obj->matrix._11 + sum.y * obj->matrix._21 +
            sum.z * obj->matrix._31;
      d.y = sum.x * obj->matrix._12 + sum.y * obj->matrix._22 +
            sum.z * obj->matrix._32;
      d.z = sum.x * obj->matrix._13 + sum.y * obj->matrix._23 +
            sum.z * obj->matrix._33;
      d.x += obj->pos.x;
      d.y += obj->pos.y;
      d.z += obj->pos.z;
      d3_SetObjectPos(obj, &d.v);
    }
    s->lastFrame = frame;
    s->lastSub = sub;
  }
}
/* tl:0x42acd0, maps the bones of the object's skeleton animations to its child objects (by name). */

char d3anim_MapBones(D3OBJECT *obj) {
  D3ANIMSLOT *bs;
  D3ANIMDATA *anim;
  D3OBJECT *c;
  D3MESH *mat;
  /* @original k's initializer emits no code; it is the one zero piece more the original's
     allocation shows: the k-loop latch reloads obj before anim (ours without it: anim first) */
  int i, k = 0, n;

  if (obj && (mat = obj->material)) {
    for (i = 0; i < 3; i++) {
      bs = &mat->surf[0].slots[i];
      if (anim = bs->data) {
        bs->mapAll = -1;
        n = 0;
        for (k = 0; n < 4 && k < anim->nbones; k++) {
          for (c = obj->child; c; c = c->next)
            if (!strcmp(c->material->boneName, D3ANIM_BONENAME(anim, k)))
              bs->map[n++] = k;
        }
      }
    }
  }
  return 0;
}

typedef struct
    D3BONEACC { /* 0xa4 bytes, a bone blended over the running skeleton animations */
  char name[0x40];
  int n;            /* 0x40, animations added */
  D3VECTOR4 pos;    /* 0x44 */
  D3VECTOR4 base;   /* 0x54, rest position */
  union {           /* 0x64, rotation matrix */
    D3VECTOR4 m[4]; /* its rows */
    D3MATRIX mat;
  };
} D3BONEACC;

/* tl:0x42add0, poses the child objects (bones) from the skeleton animations of the object's slots, weighted;
   without a running animation, the bones get the mesh's rest pose. Per bone the first slot sets the accumulator
   (base = rest position, pos = base + weight * (lerped pos - base), m = lerped rotation rows), later slots add
   weight * (lerped pos - pos) and their rows; the rows are averaged before the angles are taken. The weight is
   written parenthesised, (s->weight) * v.x: VC6 orders the two fmul operands by it (weight loaded first, as in the
   original - plausibly a macro argument there). The 1.0f of the average is the pooled literal: written as
   ai_FloatOne (the same address) VC6 orders the code differently. */
void d3anim_PoseBones(D3OBJECT *obj) {
  D3BONEACC acc[4];
  D3VECTOR4 m1[4], m0[4];
  D3ANIMSLOT *s;
  D3ANIMDATA *data;
  D3BGF *mesh;
  D3OBJECT *c;
  char *name;
  float t;
  int n, i, k, b, bone, r;

  if (obj && obj->material && obj->material->surf[0].mesh) {
    n = 0;
    if (obj->material->surf[0].active) {
      D3_ZERO(acc, sizeof(acc));
      for (k = 0; k < 3; k++) {
        s = &obj->material->surf[0].slots[k];
        if (data = s->data) {
          D3VECTOR4 v;

          for (b = 0; b < 4; b++) {
            if (s->map[b] < 0xff) {
              bone = s->map[b];
              name = (char *)data + (bone + 1) * 0x40;
              for (i = 0; i < n; i++)
                if (!strcmp(acc[i].name, name))
                  break;
              if (i >= n) {
                if (n < 4) {
                  D3BGF *skel = obj->material->surf[0].mesh;

                  strcpy(acc[n].name, name);
                  for (i = 0; i < skel->nattach; i++) {
                    if (!strcmp(skel->attach[i].name, name)) {
                      acc[n].base.x = skel->attach[i].pos.x;
                      acc[n].base.y = skel->attach[i].pos.y;
                      acc[n].base.z = skel->attach[i].pos.z;
                      break;
                    }
                  }
                  t = (float)s->subFrame / data->frames[s->frame].count;
                  d3_Lerp3(&data->frames[s->frame].bone[bone].pos,
                           &data->frames[s->nextFrame].bone[bone].pos, t, &v.v);
                  v.x -= acc[n].base.x;
                  v.y -= acc[n].base.y;
                  v.z -= acc[n].base.z;
                  acc[n].pos.x = ((s->weight) * v.x);
                  acc[n].pos.y = ((s->weight) * v.y);
                  acc[n].pos.z = ((s->weight) * v.z);
                  acc[n].pos.x = acc[n].pos.x + acc[n].base.x;
                  acc[n].pos.y = acc[n].pos.y + acc[n].base.y;
                  acc[n].pos.z = acc[n].pos.z + acc[n].base.z;
                  d3_MatFromAngles(&data->frames[s->frame].bone[bone].rot,
                                   (D3MATRIX *)m0);
                  d3_MatFromAngles(&data->frames[s->nextFrame].bone[bone].rot,
                                   (D3MATRIX *)m1);
                  for (r = 0; r < 3; r++)
                    d3_Lerp3(&m0[r].v, &m1[r].v, t, &acc[n].m[r].v);
                  acc[n].n = 1;
                  n++;
                }
              } else {
                t = (float)s->subFrame / data->frames[s->frame].count;
                d3_Lerp3(&data->frames[s->frame].bone[bone].pos,
                         &data->frames[s->nextFrame].bone[bone].pos, t, &v.v);
                v.x -= acc[i].pos.x;
                v.y -= acc[i].pos.y;
                v.z -= acc[i].pos.z;
                acc[i].pos.x += (s->weight) * v.x;
                acc[i].pos.y += (s->weight) * v.y;
                acc[i].pos.z += (s->weight) * v.z;
                d3_MatFromAngles(&data->frames[s->frame].bone[bone].rot,
                                 (D3MATRIX *)m0);
                d3_MatFromAngles(&data->frames[s->nextFrame].bone[bone].rot,
                                 (D3MATRIX *)m1);
                for (r = 0; r < 3; r++) {
                  d3_Lerp3(&m0[r].v, &m1[r].v, t, &v.v);
                  acc[i].m[r].x += v.x;
                  acc[i].m[r].y += v.y;
                  acc[i].m[r].z += v.z;
                }
                acc[i].n++;
              }
            }
          }
        }
      }
    }
    if (!n) {
      mesh = obj->material->surf[0].mesh;
      for (c = obj->child; c; c = c->next) {
        if (c->material && c->material->boneName[0]) {
          for (i = 0; i < mesh->nattach; i++)
            if (!strcmp(mesh->attach[i].name, c->material->boneName))
              break;
          if (i < mesh->nattach) {
            d3_SetObjectPos(c, &mesh->attach[i].pos);
            d3_SetObjectRot(c, &mesh->attach[i].rot);
          }
        }
      }
    } else {
      float s;
      D3VECTOR rot;

      for (i = 0; i < n; i++) {
        s = 1.0f / acc[i].n;
        for (r = 0; r < 3; r++) {
          acc[i].m[r].x *= s;
          acc[i].m[r].y *= s;
          acc[i].m[r].z *= s;
        }
        d3_MatToAngles(&acc[i].mat, &rot);
        for (c = obj->child; c; c = c->next) {
          if (c->material && !strcmp(acc[i].name, c->material->boneName)) {
            d3_SetObjectPos(c, &acc[i].pos.v);
            d3_SetObjectRot(c, &rot);
          }
        }
      }
    }
  }
}
/* tl:0x42b480, the object's position at frame/sub of the slot's animation (root motion, without moving it): relative
   animations sum the frames' move deltas from the slot's last position (lastFrame / lastSub) up to frame / sub and
   rotate the sum by the object's matrix, the others interpolate between the slot's frame and nextFrame; posOffset
   is added to both. The else branch indexes data->frames[s->frame] at each use (no frame pointer locals).
   @original sum is not set when key >= frame (no else as in d3anim_ApplyMotionTo): for key == frame with another
   sub the sum reads uninitialised stack. */

void d3anim_RootPosAt(D3OBJECT *obj, D3ANIMSLOT *s, int frame, int sub,
                      D3VECTOR *out) {
  D3ANIMDATA *data = s->data;
  D3VECTOR4 d, sum;
  float t;
  int key, sub0, n0, n1, i;

  out->x = 0;
  out->y = 0;
  out->z = 0;
  if (data->relative) {
    n1 = data->frames[frame].count;
    key = s->lastFrame;
    sub0 = s->lastSub;
    n0 = data->frames[key].count;
    if (sub == sub0 && key == frame) {
      out->x = obj->posOffset.x + obj->pos.x;
      out->y = obj->posOffset.y + obj->pos.y;
      out->z = obj->posOffset.z + obj->pos.z;
      return;
    }
    if (key < frame) {
      t = 1.0f - (float)sub0 / n0;
      d.x = data->frames[key + 1].move.x - data->frames[key].move.x;
      d.y = data->frames[key + 1].move.y - data->frames[key].move.y;
      d.z = data->frames[key + 1].move.z - data->frames[key].move.z;
      sum.x = d.x * t;
      sum.y = d.y * t;
      sum.z = d.z * t;
    }
    for (i = key + 1; i < frame; i++) {
      d.x = data->frames[i + 1].move.x - data->frames[i].move.x;
      d.y = data->frames[i + 1].move.y - data->frames[i].move.y;
      d.z = data->frames[i + 1].move.z - data->frames[i].move.z;
      sum.x += d.x;
      sum.y += d.y;
      sum.z += d.z;
    }
    if (key == frame) {
      sub -= sub0;
      t = (float)sub / n1;
    } else
      t = (float)sub / n1;
    d.x = data->frames[frame + 1].move.x - data->frames[frame].move.x;
    d.y = data->frames[frame + 1].move.y - data->frames[frame].move.y;
    d.z = data->frames[frame + 1].move.z - data->frames[frame].move.z;
    d.x *= t;
    d.y *= t;
    d.z *= t;
    sum.x += d.x;
    sum.y += d.y;
    sum.z += d.z;
    d.x = sum.x * obj->matrix._11 + sum.y * obj->matrix._21 +
          sum.z * obj->matrix._31;
    d.y = sum.x * obj->matrix._12 + sum.y * obj->matrix._22 +
          sum.z * obj->matrix._32;
    d.z = sum.x * obj->matrix._13 + sum.y * obj->matrix._23 +
          sum.z * obj->matrix._33;
    out->x = d.x + obj->pos.x;
    out->y = d.y + obj->pos.y;
    out->z = d.z + obj->pos.z;
  } else {
    d.x = data->frames[s->frame].move.x;
    d.y = data->frames[s->frame].move.y;
    d.z = data->frames[s->frame].move.z;
    sum.x = data->frames[s->nextFrame].move.x - d.x;
    sum.y = data->frames[s->nextFrame].move.y - d.y;
    sum.z = data->frames[s->nextFrame].move.z - d.z;
    t = (float)s->subFrame / data->frames[s->frame].count;
    d.x = sum.x * t + d.x;
    d.y = sum.y * t + d.y;
    d.z = sum.z * t + d.z;
    sum.x =
        d.x * obj->matrix._11 + d.y * obj->matrix._21 + d.z * obj->matrix._31;
    sum.y =
        d.x * obj->matrix._12 + d.y * obj->matrix._22 + d.z * obj->matrix._32;
    sum.z =
        d.x * obj->matrix._13 + d.y * obj->matrix._23 + d.z * obj->matrix._33;
    out->x = sum.x + obj->pos.x;
    out->y = sum.y + obj->pos.y;
    out->z = sum.z + obj->pos.z;
  }
  out->x = obj->posOffset.x + out->x;
  out->y = obj->posOffset.y + out->y;
  out->z = obj->posOffset.z + out->z;
}
/* tl:0x42b7d0, the next frame after frame (reverse, loop and ping-pong flags in f.b[1]). */

int d3anim_NextFrame(D3ANIMFLAGS f, int frame, int a, int b, int c) {
  if (f.b[1] & 2) {
    if (frame > a)
      return frame - 1;
    return a + 1;
  }
  if (frame >= b) {
    if (f.b[1] & 0x10) {
      if (frame + 1 <= c - 1)
        return frame + 1;
      return c - 1;
    }
    if (f.b[1] & 1)
      return frame - 1;
    return a;
  }
  return frame + 1;
}
/* tl:0x42b820, spline tangents at k1 from the mean slope of the segments k0-k1 and k1-k2. */

void d3path_Tangents(D3PATHKEY *k0, D3PATHKEY *k1, D3PATHKEY *k2) {
  D3VECTOR4 a, b;
  float t, f;

  a.x = k1->pos.x - k0->pos.x;
  a.y = k1->pos.y - k0->pos.y;
  a.z = k1->pos.z - k0->pos.z;
  f = 1.0f / k0->time;
  a.x *= f;
  a.y *= f;
  a.z *= f;
  b.x = k2->pos.x - k1->pos.x;
  b.y = k2->pos.y - k1->pos.y;
  b.z = k2->pos.z - k1->pos.z;
  t = (float)k1->time;
  f = 1.0f / t;
  b.x *= f;
  b.y *= f;
  b.z *= f;
  a.x = b.x + a.x;
  a.y = b.y + a.y;
  a.z = b.z + a.z;
  a.x *= 0.5f;
  a.y *= 0.5f;
  a.z *= 0.5f;
  k1->posin.x = t * a.x;
  k1->posin.y = t * a.y;
  k1->posin.z = t * a.z;
  f = (float)k0->time;
  k0->posout.x = f * a.x;
  k0->posout.y = f * a.y;
  k0->posout.z = f * a.z;

  a.x = k1->rot.x - k0->rot.x;
  a.y = k1->rot.y - k0->rot.y;
  a.z = k1->rot.z - k0->rot.z;
  f = 1.0f / f;
  a.x *= f;
  a.y *= f;
  a.z *= f;
  b.x = k2->rot.x - k1->rot.x;
  b.y = k2->rot.y - k1->rot.y;
  b.z = k2->rot.z - k1->rot.z;
  t = (float)k1->time;
  f = 1.0f / t;
  b.x *= f;
  b.y *= f;
  b.z *= f;
  a.x = b.x + a.x;
  a.y = b.y + a.y;
  a.z = b.z + a.z;
  a.x *= 0.5f;
  a.y *= 0.5f;
  a.z *= 0.5f;
  k1->rotin.x = t * a.x;
  k1->rotin.y = t * a.y;
  k1->rotin.z = t * a.z;
  f = (float)k0->time;
  k0->rotout.x = f * a.x;
  k0->rotout.y = f * a.y;
  k0->rotout.z = f * a.z;
}

char tex_Animate(D3OBJECT *obj, unsigned int time); /* 0x460b90 */
void d3_RelightObjectFrame(
    D3OBJECT *obj,
    D3ANIMFRAME *
        f); /* 0x4535b0, d3_light.h's canonical prototype; d3_anim.c keeps this local copy, the include is WORSE for d3anim_CreatePath / d3anim_CreateMorphAnim (+2 instructions each) */

/* the shared 1.0f both paths' key fractions are subtracted from (the original loads it from memory) */

/* tl:0x42ba40, the per-object animation step (d3_ForEachObject callback, ctx = d3_Time, | 0x80000000 in the
   second pass): steps the three vertex animation slots of every active control of the mesh material, then
   the object's path animation (hermite through the keys). The TL's has no relighting at the end (the exe's
   d3_RelightObjectFrame of the shown frame when a slot or the path ran past the light time). */
char d3anim_StepObject(D3OBJECT *obj, void *ctx) {
  unsigned int now = (unsigned int)ctx & 0x7fffffff;
  char second = ((unsigned int)ctx >> 31) & 1;
  unsigned int dt = now - obj->animTime;
  D3ANIMSLOT *s;
  D3ANIMDATA *data;
  D3PATH *P;
  int i, j, n, last, limit, nframes, nk, half, endFrame;
  char done, released;
  float acc, t, u;
  D3VECTOR4 v;
  unsigned char f1;

  obj->animTime = now;
  if (dt == 0)
    return 1;
  if (obj->material) {
    if (!second && obj->info && !(obj->material->flags & 0x40) &&
        obj->type == 4)
      tex_Animate(obj, now);
    for (i = 0; i < obj->material->nsurf; i++) {
      /* @original: the test written twice is ours, not the original's text (one test is emitted). The
         second copy adds one value number before s->data's (in the exe it sorts the sum in
         `shown = &s->data->frames[s->frame]`; the TL keeps the copy, the function is byte with it). */
      if (!obj->material->surf[i].active && !obj->material->surf[i].active)
        continue;
      for (j = 0; j < 3; j++) {
        s = &obj->material->surf[i].slots[j];
        data = s->data;
        /* @original: the play bit tested as an unsigned "> 0" (jbe, not je) */
        if (data && (s->flags.b[8] & 2u) > 0) {
          last = data->first;
          if (s->flags.b[1] & 0x10) {
            limit = data->nframes - 1;
            if (!data->relative)
              s->lastFrame = 0;
          } else
            limit = data->last;
          nframes = data->nframes;
          s->flags.b[1] &= ~0x20;
          data->lastuse = d3_FrameCount;
          d3_UpdateObject(obj, 1);
          done = 0;
          if (s->fadeStart != s->fadeEnd) {
            if ((unsigned int)s->fadeEnd <= now) {
              s->fadeEnd = 0;
              s->fadeStart = 0;
              s->weight = s->fadeTo;
              if (s->weight == 0.0)
                done = 1;
            } else
              s->weight = (float)(now - s->fadeStart) /
                              (unsigned int)(s->fadeEnd - s->fadeStart) *
                              (s->fadeTo - s->fadeFrom) +
                          s->fadeFrom;
          }
          acc = ((s->flags.b[8] >> 1) & 1) * s->speed * dt + s->frameTime;
          s->frameTime = acc;
          if (s->flags.b[1] & 2) {
            n = (int)acc;
            s->subFrame -= n;
          } else {
            n = (int)acc;
            s->subFrame += n;
          }
          s->frameTime = acc - n;
        normalize:
          if (s->flags.b[1] & 2) {
            n = s->subFrame;
            if (n < 0) {
              if (s->nextFrame <= last) {
                /* @original: the b[8] clear written in both arms (VC6 hoists it above the test) and the
                   b[1] store first: that order makes the b[1] temp overlap n, so n takes edi, not edx */
                if (s->flags.b[1] & 1) {
                  s->flags.b[1] &= ~2;
                  s->flags.b[8] &= ~0x10;
                  s->subFrame = -n;
                  s->frame = last;
                  s->nextFrame =
                      d3anim_NextFrame(s->flags, last, last, limit, nframes);
                  if (s->flags.b[0] > 0) {
                    s->flags.b[0]--;
                    if (s->flags.b[0] == 1)
                      s->flags.b[1] |= 0x10;
                  }
                } else {
                  s->flags.b[8] &= ~0x10;
                  if (s->flags.b[0] > 0) {
                    s->flags.b[0]--;
                    if (s->flags.b[0] == 1)
                      s->flags.b[1] |= 0x10;
                  }
                  s->frame = limit;
                  s->subFrame = data->frames[limit].count + n;
                  s->nextFrame =
                      d3anim_NextFrame(s->flags, limit, last, limit, nframes);
                }
              } else {
                s->frame--;
                s->nextFrame =
                    d3anim_NextFrame(s->flags, s->frame, last, limit, nframes);
                s->subFrame = data->frames[s->nextFrame].count + n;
              }
            }
          } else {
            if (s->subFrame >= data->frames[s->frame].count) {
              if (s->frame + 1 >= limit) {
              if (s->flags.b[1] & 0x10) {
                done = 1;
                endFrame = limit;
                s->subFrame = data->frames[s->frame].count - 1;
              } else if (s->flags.b[1] & 1) {
                s->flags.b[1] |= 2;
                s->subFrame = data->frames[s->frame].count - ((s->flags.b[8] >> 1) & 1) - 1;
                s->frame = s->nextFrame;
                if (s->flags.b[0] > 0) {
                  s->flags.b[0]--;
                  if (s->flags.b[0] == 1)
                    s->flags.b[1] |= 0x10;
                }
              } else {
                s->flags.b[8] &= ~0x10;
                if (s->flags.b[0] > 0) {
                  s->flags.b[0]--;
                  if (s->flags.b[0] == 1)
                    s->flags.b[1] |= 0x10;
                }
                s->subFrame -= data->frames[s->frame].count;
                s->frame = last;
                if (!data->relative)
                  d3anim_ApplyRootMotion(obj, s, s->lastFrame, limit, s->turn);
              }
              } else {
                s->subFrame -= data->frames[s->frame].count;
                s->frame++;
              }
              s->nextFrame =
                  d3anim_NextFrame(s->flags, s->frame, last, limit, nframes);
            }
          }
          if (s->flags.b[8] & 4) {
            D3VECTOR4 out;
            n = data->frames[s->frame].count;
            half = n / 2;
            if (s->subFrame >= 0 && s->subFrame < n)
              half = s->subFrame;
            d3anim_RootPosAt(obj, s, s->frame, half, &out.v);
            if (fabs(out.x - s->stopPos.x) < s->stopRadius &&
                fabs(out.z - s->stopPos.z) < s->stopRadius) {
              s->subFrame = half;
              s->flags.b[8] |= 8;
              done = 1;
            }
          }
          if (!done) {
            if (s->subFrame < 0)
              goto normalize;
            if (s->subFrame >= data->frames[s->frame].count &&
                !(s->flags.b[1] & 2))
              goto normalize;
            if (s->subFrame >= data->frames[s->nextFrame].count &&
                (s->flags.b[1] & 2))
              goto normalize;
          }
          if (data->relative)
            d3anim_ApplyMotionTo(obj, s, s->subFrame, s->frame, s->turn);
          if (s->attachFirst != -1 && s->attachLast != -1 &&
              s->attachBone != -1 && s->attached) {
            if (s->frame >= s->attachFirst) {
              if (s->frame >= s->attachLast) {
                if (s->flags.b[8] & 0x40) {
                  s->flags.b[8] &= ~0x40;
                  s->attached = 0;
                  s->attachFirst = s->attachLast = s->attachBone = -1;
                }
              } else {
                D3OBJECT *att = s->attached;
                D3VECTOR4 v, w, b, p;
                if (!(s->flags.b[8] & 0x40)) {
                  s->flags.b[8] |= 0x40;
                  s->attachPos.x = att->pos.x;
                  s->attachPos.y = att->pos.y;
                  s->attachPos.z = att->pos.z;
                }
                d3_Lerp3(&data->frames[s->frame].bone[s->attachBone].pos,
                         &data->frames[s->nextFrame].bone[s->attachBone].pos,
                         (float)s->subFrame / data->frames[s->frame].count, &v.v);
                p.x = data->frames[s->attachFirst].bone[s->attachBone].pos.x;
                p.y = data->frames[s->attachFirst].bone[s->attachBone].pos.y;
                p.z = data->frames[s->attachFirst].bone[s->attachBone].pos.z;
                w.x = p.x - v.x;
                w.y = p.y - v.y;
                w.z = p.z - v.z;
                d3_DirToWorld(obj, &w.v, &b.v);
                w.x = b.x * att->matrix._11 + b.y * att->matrix._21 +
                        b.z * att->matrix._31;
                w.y = b.x * att->matrix._12 + b.y * att->matrix._22 +
                        b.z * att->matrix._32;
                w.z = b.x * att->matrix._13 + b.y * att->matrix._23 +
                        b.z * att->matrix._33;
                w.x += s->attachPos.x;
                w.y += s->attachPos.y;
                w.z += s->attachPos.z;
                d3_SetObjectPos(att, &w.v);
              }
            }
          }
          released = 0;
          if (done) {
            s->flags.b[8] &= ~2;
            if (!(s->flags.b[1] & 8)) {
              released = 1;
              if (!data->relative)
                d3anim_ApplyRootMotion(obj, s, s->lastFrame, endFrame, s->turn);
              d3_ReleaseTexture(&obj->material->surf[i], (char *)data);
            } else
              s->flags.b[1] |= 0x20;
          }
        }
      }
    }
  }
  d3anim_PoseBones(obj);
  P = obj->path;
  if (P && (P->flags.b[8] & 2)) {
    nframes = P->nkeys;
    P->flags.b[1] &= ~0x20;
    if (P->flags.rev) {
      u = (float)P->time / P->keys[P->next].time;
      t = 1.0f - u;
    } else {
      t = (float)P->time / P->keys[P->key].time;
      u = 1.0f - t;
    }
    if (P->flags.b[1] & 4) {
      if (P->flags.rev) {
        D3VECTOR4 tin, tout;

        tin.x = -P->keys[P->next].posin.x;
        tin.y = -P->keys[P->next].posin.y;
        tin.z = -P->keys[P->next].posin.z;
        tout.x = -P->keys[P->next].posout.x;
        tout.y = -P->keys[P->next].posout.y;
        tout.z = -P->keys[P->next].posout.z;
        tout.x = d3_Hermite(P->keys[P->key].pos.x, P->keys[P->next].pos.x,
                            tout.x, tin.x, t);
        tout.y = d3_Hermite(P->keys[P->key].pos.y, P->keys[P->next].pos.y,
                            tout.y, tin.y, t);
        tout.z = d3_Hermite(P->keys[P->key].pos.z, P->keys[P->next].pos.z,
                            tout.z, tin.z, t);
        tout.x += P->pos.x;
        tout.y += P->pos.y;
        tout.z += P->pos.z;
        d3_SetObjectPos(obj, &tout.v);
        if (obj->type < 5) {
          tin.x = -P->keys[P->next].rotin.x;
          tin.y = -P->keys[P->next].rotin.y;
          tin.z = -P->keys[P->next].rotin.z;
          tout.x = -P->keys[P->next].rotout.x;
          tout.y = -P->keys[P->next].rotout.y;
          tout.z = -P->keys[P->next].rotout.z;
          tout.x = d3_Hermite(P->keys[P->key].rot.x, P->keys[P->next].rot.x,
                              tout.x, tin.x, t);
          tout.y = d3_Hermite(P->keys[P->key].rot.y, P->keys[P->next].rot.y,
                              tout.y, tin.y, t);
          tout.z = d3_Hermite(P->keys[P->key].rot.z, P->keys[P->next].rot.z,
                              tout.z, tin.z, t);
          tout.x += P->rot.x;
          tout.y += P->rot.y;
          tout.z += P->rot.z;
          d3_SetObjectRot(obj, &tout.v);
        }
      } else {
        v.x = d3_Hermite(P->keys[P->key].pos.x, P->keys[P->next].pos.x,
                         P->keys[P->key].posin.x, P->keys[P->key].posout.x, t);
        v.y = d3_Hermite(P->keys[P->key].pos.y, P->keys[P->next].pos.y,
                         P->keys[P->key].posin.y, P->keys[P->key].posout.y, t);
        v.z = d3_Hermite(P->keys[P->key].pos.z, P->keys[P->next].pos.z,
                         P->keys[P->key].posin.z, P->keys[P->key].posout.z, t);
        v.x += P->pos.x;
        v.y += P->pos.y;
        v.z += P->pos.z;
        d3_SetObjectPos(obj, &v.v);
        if (obj->type < 5) {
          v.x =
              d3_Hermite(P->keys[P->key].rot.x, P->keys[P->next].rot.x,
                         P->keys[P->key].rotin.x, P->keys[P->key].rotout.x, t);
          v.y =
              d3_Hermite(P->keys[P->key].rot.y, P->keys[P->next].rot.y,
                         P->keys[P->key].rotin.y, P->keys[P->key].rotout.y, t);
          v.z =
              d3_Hermite(P->keys[P->key].rot.z, P->keys[P->next].rot.z,
                         P->keys[P->key].rotin.z, P->keys[P->key].rotout.z, t);
          v.x += P->rot.x;
          v.y += P->rot.y;
          v.z += P->rot.z;
          d3_SetObjectRot(obj, &v.v);
        }
      }
    } else {
      D3VECTOR4 w;

      v.x = u * P->keys[P->key].pos.x;
      v.y = u * P->keys[P->key].pos.y;
      v.z = u * P->keys[P->key].pos.z;
      w.x = t * P->keys[P->next].pos.x;
      w.y = t * P->keys[P->next].pos.y;
      w.z = t * P->keys[P->next].pos.z;
      v.x += w.x;
      v.y += w.y;
      v.z += w.z;
      if (!d3_VecEqual(&v.v, &d3_Origin.v, 0.0f)) {
        v.x += P->pos.x;
        v.y += P->pos.y;
        v.z += P->pos.z;
        d3_SetObjectPos(obj, &v.v);
      }
      if (obj->type < 5) {
        v.x = u * P->keys[P->key].rot.x;
        v.y = u * P->keys[P->key].rot.y;
        v.z = u * P->keys[P->key].rot.z;
        w.x = t * P->keys[P->next].rot.x;
        w.y = t * P->keys[P->next].rot.y;
        w.z = t * P->keys[P->next].rot.z;
        v.x += w.x;
        v.y += w.y;
        v.z += w.z;
        v.x += P->rot.x;
        v.y += P->rot.y;
        v.z += P->rot.z;
        d3_SetObjectRot(obj, &v.v);
      }
    }
    f1 = P->flags.b[1];
    done = 0;
    if ((f1 & 4) && (f1 & 0x10) && !(f1 & 1) && !(P->flags.b[8] & 0x20) &&
        P->key < P->nkeys - 1) {
      P->flags.b[8] |= 0x20;
      P->keys[P->nkeys - 1].posin.x = 0;
      P->keys[P->nkeys - 1].posin.y = 0;
      P->keys[P->nkeys - 1].posin.z = 0;
      P->keys[P->nkeys - 2].posout.x = 0;
      P->keys[P->nkeys - 2].posout.y = 0;
      P->keys[P->nkeys - 2].posout.z = 0;
      P->keys[P->nkeys - 1].rotin.x = 0;
      P->keys[P->nkeys - 1].rotin.y = 0;
      P->keys[P->nkeys - 1].rotin.z = 0;
      P->keys[P->nkeys - 2].rotout.x = 0;
      P->keys[P->nkeys - 2].rotout.y = 0;
      P->keys[P->nkeys - 2].rotout.z = 0;
    }
    acc = ((P->flags.b[8] >> 1) & 1) * P->fadeEnd * dt + P->frameTime;
    P->frameTime = acc;
    if (P->flags.b[1] & 2)
      P->time -= (int)acc;
    else
      P->time += (int)acc;
    P->frameTime = acc - (int)acc;
    for (;;) {
      f1 = P->flags.b[1];
      if (f1 & 2) {
        if (P->time < 0) {
          nk = P->next;
          if (nk <= 0) {
            if (f1 & 0x10) {
              P->key = 0;
              P->time = 0;
              done = 1;
            } else {
              /* @original: the loop counter written in both arms; the original lays the
                 counter behind the bounce arm and the other arm jumps into it (cross-jumped) */
              if (f1 & 1) {
                P->time = -P->time;
                P->key = 0;
                P->flags.b[8] &= ~0x10;
                P->flags.b[1] = f1 &= ~2;
                if (P->flags.b[0] > 0) {
                  P->flags.b[0]--;
                  if (P->flags.b[0] == 1)
                    P->flags.b[1] = f1 | 0x10;
                }
              } else {
                P->key = nframes - 1;
                P->time = P->keys[P->key].time + P->time;
                P->flags.b[8] &= ~0x10;
                if (P->flags.b[0] > 0) {
                  P->flags.b[0]--;
                  if (P->flags.b[0] == 1)
                    P->flags.b[1] = f1 | 0x10;
                }
              }
            }
          } else if (P->key - 1 == 0 && (f1 & 0x10)) {
            done = 1;
            P->key = 0;
            P->time = 0;
          } else {
            P->flags.b[8] &= ~0x10;
            P->time = P->keys[nk].time + P->time;
            P->key = P->key - 1;
          }
          P->next = d3anim_NextFrame(P->flags, P->key, 0, nframes - 1, nframes);
          goto stepped;
        }
      } else if (P->time >= P->keys[P->key].time) {
        if (P->key + 1 >= nframes - 1 && (f1 & 1)) {
          P->flags.b[1] |= 2;
          P->time = P->keys[P->key].time - ((P->flags.b[8] >> 1) & 1) - 1;
          P->key = P->next;
        } else if (P->key < nframes - 1 &&
                   !(P->key + 1 >= nframes - 1 && (f1 & 0x10) && !(f1 & 1))) {
          if ((P->flags.b[8] & 0x10) && !(f1 & 0x11) && (f1 & 4)) {
            d3path_Tangents(&P->keys[P->nkeys - 1], P->keys, &P->keys[1]);
            P->flags.b[8] &= ~0x10;
          }
          P->time -= P->keys[P->key].time;
          P->key++;
        } else if (f1 & 0x10) {
          if (f1 & 1) {
            goto bounce;
          } else {
            done = 1;
            P->key = P->nkeys - 1;
            P->time = P->keys[P->key].time - 1;
          }
        } else if (f1 & 1) {
        bounce:
          P->flags.b[1] |= 2;
          P->time = P->keys[P->key].time - ((P->flags.b[8] >> 1) & 1) - 1;
          P->key = P->next;
        } else {
          P->time -= P->keys[P->key].time;
          P->key = 0;
          if (P->flags.b[0] > 0) {
            P->flags.b[0]--;
            if (P->flags.b[0] == 1)
              P->flags.b[1] |= 0x10;
          }
        }
        P->next = d3anim_NextFrame(P->flags, P->key, 0, nframes - 1, nframes);
      stepped:
        if (done) {
          v.x = P->keys[P->next].pos.x + P->pos.x;
          v.y = P->keys[P->next].pos.y + P->pos.y;
          v.z = P->keys[P->next].pos.z + P->pos.z;
          d3_SetObjectPos(obj, &v.v);
          v.x = P->keys[P->next].rot.x + P->rot.x;
          v.y = P->keys[P->next].rot.y + P->rot.y;
          v.z = P->keys[P->next].rot.z + P->rot.z;
          d3_SetObjectRot(obj, &v.v);
          if (!(P->flags.b[1] & 8))
            d3anim_FreePath(obj);
          else {
            P->flags.b[8] &= ~2;
            P->flags.b[1] |= 0x20;
          }
          break;
        }
      }
      if (P->time >= 0 &&
          !(P->time >= P->keys[P->key].time && !(P->flags.b[1] & 2)) &&
          !(P->time >= P->keys[P->next].time && (P->flags.b[1] & 2)))
        break;
    }
  }
  return 1;
}
/* tl:0x42cd40, frees the object's path animation (its keys, then the D3PATH) and clears obj->path */

void d3anim_FreePath(D3OBJECT *obj) {
  if (obj->path) {
    mem_Free(obj->path->keys);
    obj->path->keys = 0;
    mem_Free(obj->path);
    obj->path = 0;
  }
}
/* tl:0x42cd80, spline tangents of all keys (flags.b[1] & 4: smooth); b[8] & 1 wraps the angles first.
   The flags are read through a pointer to them (f), which puts loop 1's strength-reduced key offset after
   the keys base ([ecx+edi+0x20]) as in the original.
   Q2: the callee 0x453d60 is d3_UnwrapAngles in d3_vec.c, but d3.h declares the D3VECTOR* view as
   d3_UnwrapAngles, so naming it needs a shared-header decision. */

void d3path_Init(D3PATH *p) {
  int i;
  D3ANIMFLAGS *f;

  if (p == 0)
    return;
  f = &p->flags;
  if (f->b[1] & 4) {
    if (p->nkeys <= 2) {
      for (i = 0; i < p->nkeys; i++) {
        if ((f->b[8] & 1) && i < p->nkeys - 1)
          d3_UnwrapAngles(&p->keys[i + 1].rot, &p->keys[i].rot,
                          &p->keys[i + 1].rot, &p->keys[i].rot);
        p->keys[i].posin.x = 0;
        p->keys[i].posin.y = 0;
        p->keys[i].posin.z = 0;
        p->keys[i].posout.x = 0;
        p->keys[i].posout.y = 0;
        p->keys[i].posout.z = 0;
        p->keys[i].rotin.x = 0;
        p->keys[i].rotin.y = 0;
        p->keys[i].rotin.z = 0;
        p->keys[i].rotout.x = 0;
        p->keys[i].rotout.y = 0;
        p->keys[i].rotout.z = 0;
      }
    } else {
      for (i = 0; i < p->nkeys; i++) {
        if ((f->b[8] & 1) && i < p->nkeys - 1)
          d3_UnwrapAngles(&p->keys[i + 1].rot, &p->keys[i].rot,
                          &p->keys[i + 1].rot, &p->keys[i].rot);
        if (i == 0) {
          p->keys[0].posin.x = 0;
          p->keys[0].posin.y = 0;
          p->keys[0].posin.z = 0;
          p->keys[0].rotin.x = 0;
          p->keys[0].rotin.y = 0;
          p->keys[0].rotin.z = 0;
        } else if (i < p->nkeys - 1) {
          if (i == p->nkeys - 2 &&
              ((f->b[1] & 1) || (f->b[1] & 0x10))) {
            p->keys[i].posout.x = 0;
            p->keys[i].posout.y = 0;
            p->keys[i].posout.z = 0;
            p->keys[i].rotout.x = 0;
            p->keys[i].rotout.y = 0;
            p->keys[i].rotout.z = 0;
          }
          d3path_Tangents(&p->keys[i - 1], &p->keys[i], &p->keys[i + 1]);
        } else if (!(f->b[1] & 1) && !(f->b[1] & 0x10))
          d3path_Tangents(&p->keys[i - 1], &p->keys[i], &p->keys[0]);
        else {
          p->keys[i].posin.x = 0;
          p->keys[i].posin.y = 0;
          p->keys[i].posin.z = 0;
          p->keys[i].posout.x = 0;
          p->keys[i].posout.y = 0;
          p->keys[i].posout.z = 0;
          p->keys[i].rotin.x = 0;
          p->keys[i].rotin.y = 0;
          p->keys[i].rotin.z = 0;
          p->keys[i].rotout.x = 0;
          p->keys[i].rotout.y = 0;
          p->keys[i].rotout.z = 0;
        }
      }
    }
  }
}
/* tl:0x42cfa0, gives the object a path animation through nkeys keys (copied; times in frames). The TL's does not
   test the saved type0 (d3if_Show). */

D3PATH *d3anim_CreatePath(D3OBJECT *obj, D3ANIMFLAGS f, int nkeys,
                          D3ANIMKEY *keys) {
  D3PATH *p = 0;
  int i;

  if (obj->path)
    d3anim_FreePath(obj);
  if (obj->type == 4 || obj->type == 3) {
    p = mem_Alloc(sizeof(D3PATH), "d3_int:CreateObjAnim");
    p->nkeys = nkeys;
    p->flags = f;
    p->maxStep = 100;
    p->fadeEnd = 1.0f;
    p->flags.b[1] &= ~0x20;
    p->flags.b[8] = p->flags.b[8] & ~0x20 | 0x10;
    p->frameTime = 0;
    p->keys = mem_Alloc(nkeys * sizeof(D3PATHKEY), "d3_int:CrObjAnimFrameData");
    D3PATH_COPY(p->keys, keys, p->nkeys * sizeof(D3PATHKEY));
    p->keys[p->nkeys - 1].time = p->keys[p->nkeys - 2].time;
    for (i = 0; i < p->nkeys; i++)
      p->keys[i].time *= 3;
    p->pos.x = obj->pos.x;
    p->pos.y = obj->pos.y;
    p->pos.z = obj->pos.z;
    p->rot.x = obj->rotation.x;
    p->rot.y = obj->rotation.y;
    p->rot.z = obj->rotation.z;
    if (!(p->flags.b[1] & 2)) {
      p->key = 0;
      p->time = 0;
      p->next = 1;
    } else {
      p->key = p->nkeys - 1;
      p->time = p->keys[p->key].time - 1;
      p->next = d3anim_NextFrame(p->flags, p->key, 0, p->key, p->key);
    }
    d3path_Init(p);
  }
  obj->path = p;
  obj->animTime = d3_Time;
  return p;
}
/* tl:0x42d160, the cached animation with this name, 0 if not loaded. */

D3ANIMDATA *d3_FindAnim(char *name) {
  D3ANIMDATA *a;

  for (a = d3engine_First.next; a != &d3anim_Last; a = a->next)
    if (!strcmpi(name, a->name))
      return a;
  return 0;
}
/* The copy of the morph frames' vertex arrays: bytes up to the next dword boundary, dwords, the rest (inlined at
   its four calls; the original has no function for it). A macro as the unit's other copies are written (D3_COPY in
   d3.h, D3PATH_COPY in d3_anim.h, D3ANIM_COPY_TO above): size, source and destination through temps, in this order
   (the other orders change d3anim_CreateMorphAnim's code). The exe's src/d3_anim.c has it as a static __inline
   function (ours): the same code, but one function's declarations more in front of the morph, which the exe's
   count needs and the TL's does not (round 23, notes/tl-layout-deferred.md: with the function the TL's
   d3anim_CreateMorphAnim is 8 bytes off, two parameter reloads in the other order). */
/* clang-format off */
#define D3ANIM_COPY3_LABEL(n) D3_ZERO_CAT(d3anim_copy_tail, n)
#define D3ANIM_COPY3(dst, src, len) {                               \
    int _cn = (len); void *_cs = (src); void *_cd = (dst);          \
    __asm mov edi, _cd                                              \
    __asm mov esi, _cs                                              \
    __asm mov ebx, _cn                                              \
    __asm lea ecx, [edi+edi*2]                                      \
    __asm and ecx, 3                                                \
    __asm sub ebx, ecx                                              \
    __asm jle D3ANIM_COPY3_LABEL(__LINE__)                          \
    __asm rep movsb                                                 \
    __asm mov ecx, ebx                                              \
    __asm and ebx, 3                                                \
    __asm shr ecx, 2                                                \
    __asm rep movsd                                                 \
    __asm D3ANIM_COPY3_LABEL(__LINE__): add ecx, ebx                \
    __asm rep movsb                                                 \
}
/* clang-format on */

/* tl:0x42d1a0, creates a two-frame morph animation from frame (of mesh) to dframe, or to the shape of dmesh;
   bone transforms are matched by name. For a target mesh the packed (byte) positions are rebuilt: the per-vertex
   differences go to a temporary array, their bounding box (mn / mx, D3VECTOR4 as in the original's frame) gives
   base and scale, and each difference is quantised as (v * 255) / extent. 
   The TL's reads the stock objects' points (D3BGF tl:0x27c). Declaration-set sensitive (two parameter reloads
   swap with the count in front of it): byte with D3ANIM_COPY3 a macro (above). */

D3ANIMDATA *d3anim_CreateMorphAnim(D3BGF *mesh, D3ANIMDATA *src,
                                   D3ANIMFRAME *frame, D3ANIMDATA *dst,
                                   D3ANIMFRAME *dframe, D3BGF *dmesh,
                                   char *name, int n) {
  D3ANIMDATA *a = 0;
  int i, k, count;

  if (frame && mesh && (dmesh || (dst && dframe)) && n > 1) {
    a = mem_Alloc(sizeof(D3ANIMDATA), "d3_anim:CreateMorphAnim");
    a->nverts = mesh->nverts;
    a->nframes = 2;
    strcpy(a->name, name);
    a->frames = mem_Alloc(a->nframes * sizeof(D3ANIMFRAME),
                          "d3_anim:CreateMorphAnimFrame");
    a->frames[0].time = 0;
    a->frames[0].count = count = n * 3;
    a->frames[0].move.x = frame->move.x;
    a->frames[0].move.y = frame->move.y;
    a->frames[0].move.z = frame->move.z;
    a->frames[0].turn.x = frame->turn.x;
    a->frames[0].turn.y = frame->turn.y;
    a->frames[0].turn.z = frame->turn.z;
    if (frame->pos) {
      a->frames[0].pos = mem_Alloc(a->nverts * sizeof(D3VECTOR),
                                   "d3_anim:CreateMorphAnimPoints0");
      D3ANIM_COPY3(a->frames[0].pos, frame->pos, a->nverts * sizeof(D3VECTOR));
      a->frames[1].pos = mem_Alloc(a->nverts * sizeof(D3VECTOR),
                                   "d3_anim:CreateMorphAnimPoints1");
    }
    if (frame->packed) {
      a->frames[0].packed =
          mem_Alloc(a->nverts * 3, "d3_anim:CreateMorphAnimWPoints0");
      D3ANIM_COPY3(a->frames[0].packed, frame->packed, a->nverts * 3);
      a->frames[0].base.x = frame->base.x;
      a->frames[0].base.y = frame->base.y;
      a->frames[0].base.z = frame->base.z;
      a->frames[0].scale.x = frame->scale.x;
      a->frames[0].scale.y = frame->scale.y;
      a->frames[0].scale.z = frame->scale.z;
      a->frames[1].packed =
          mem_Alloc(a->nverts * 3, "d3_anim:CreateMorphAnimWPoints1");
    }
    a->frames[1].time = n;
    a->frames[1].count = count;
    /* @original: this disabled block is ours, not the original's text (user-approved). It leaves no code;
       its lines (13..24 work) only raise the function's count of C1 expression temporaries, so that the
       optimizer's ids cross the 0x400 wrap of the operand-sort hash and the six stores of the attach loop
       below come out [frames + index] (base first) as in the original. No real construct with that effect
       was found. */
    if (0) {
      a->frames[1].bone[0].pos.x = frame->bone[0].pos.x;
      a->frames[1].bone[0].pos.y = frame->bone[0].pos.y;
      a->frames[1].bone[0].pos.z = frame->bone[0].pos.z;
      a->frames[1].bone[0].rot.x = frame->bone[0].rot.x;
      a->frames[1].bone[0].rot.y = frame->bone[0].rot.y;
      a->frames[1].bone[0].rot.z = frame->bone[0].rot.z;
      a->frames[1].bone[1].pos.x = frame->bone[1].pos.x;
      a->frames[1].bone[1].pos.y = frame->bone[1].pos.y;
      a->frames[1].bone[1].pos.z = frame->bone[1].pos.z;
      a->frames[1].bone[1].rot.x = frame->bone[1].rot.x;
      a->frames[1].bone[1].rot.y = frame->bone[1].rot.y;
      a->frames[1].bone[1].rot.z = frame->bone[1].rot.z;
      a->frames[1].bone[2].pos.x = frame->bone[2].pos.x;
      a->frames[1].bone[2].pos.y = frame->bone[2].pos.y;
      a->frames[1].bone[2].pos.z = frame->bone[2].pos.z;
    }
    a->nbones = src->nbones;
    for (i = 0; i < a->nbones; i++) {
      strcpy(D3ANIM_BONENAME(a, i), D3ANIM_BONENAME(src, i));
      a->frames[0].bone[i].pos.x = frame->bone[i].pos.x;
      a->frames[0].bone[i].pos.y = frame->bone[i].pos.y;
      a->frames[0].bone[i].pos.z = frame->bone[i].pos.z;
      a->frames[0].bone[i].rot.x = frame->bone[i].rot.x;
      a->frames[0].bone[i].rot.y = frame->bone[i].rot.y;
      a->frames[0].bone[i].rot.z = frame->bone[i].rot.z;
    }
    if (dmesh) {
      for (i = 0; i < a->nbones; i++) {
        for (k = 0; k < 4; k++) {
          if (!strcmp(D3ANIM_BONENAME(a, i), dmesh->attach[k].name)) {
            a->frames[1].bone[i].pos.x = dmesh->attach[k].pos.x;
            a->frames[1].bone[i].pos.y = dmesh->attach[k].pos.y;
            a->frames[1].bone[i].pos.z = dmesh->attach[k].pos.z;
            a->frames[1].bone[i].rot.x = dmesh->attach[k].rot.x;
            a->frames[1].bone[i].rot.y = dmesh->attach[k].rot.y;
            a->frames[1].bone[i].rot.z = dmesh->attach[k].rot.z;
          }
        }
      }
      a->frames[1].move.x = dmesh->pos.x - mesh->pos.x;
      a->frames[1].move.y = dmesh->pos.y - mesh->pos.y;
      a->frames[1].move.z = dmesh->pos.z - mesh->pos.z;
      a->frames[1].move.y = 0.0f;
      a->frames[1].turn.x = dmesh->rot.x - mesh->rot.x;
      a->frames[1].turn.y = dmesh->rot.y - mesh->rot.y;
      a->frames[1].turn.z = dmesh->rot.z - mesh->rot.z;
      if (frame->pos) {
        for (i = 0; i < a->nverts; i++) {
          a->frames[1].pos[i].x = dmesh->points[i].x - mesh->points[i].x;
          a->frames[1].pos[i].y = dmesh->points[i].y - mesh->points[i].y;
          a->frames[1].pos[i].z = dmesh->points[i].z - mesh->points[i].z;
        }
      }
      if (frame->packed) {
        D3VECTOR4 *tmp;
        D3VECTOR4 mn, mx, d, v;

        tmp = mem_Alloc(a->nverts * sizeof(D3VECTOR4),
                        "d3_anim:CreateMorph(TempWPoints)");
        mx.z = -1e10f;
        mn.x = 1e10f;
        mn.y = 1e10f;
        mn.z = 1e10f;
        mx.x = -1e10f;
        mx.y = -1e10f;
        for (i = 0; i < a->nverts; i++) {
          tmp[i].x = dmesh->points[i].x - mesh->points[i].x;
          tmp[i].y = dmesh->points[i].y - mesh->points[i].y;
          tmp[i].z = dmesh->points[i].z - mesh->points[i].z;
          mn.x = min(mn.x, tmp[i].x);
          mn.y = min(mn.y, tmp[i].y);
          mn.z = min(mn.z, tmp[i].z);
          mx.x = max(mx.x, tmp[i].x);
          mx.y = max(mx.y, tmp[i].y);
          mx.z = max(mx.z, tmp[i].z);
        }
        d.x = mx.x - mn.x;
        a->frames[1].base.x = mn.x;
        d.y = mx.y - mn.y;
        a->frames[1].base.y = mn.y;
        a->frames[1].base.z = mn.z;
        d.z = mx.z - mn.z;
        a->frames[1].scale.x = d.x * (1.0f / 255.0f);
        a->frames[1].scale.y = d.y * (1.0f / 255.0f);
        a->frames[1].scale.z = d.z * (1.0f / 255.0f);
        for (i = 0; i < a->nverts; i++) {
          v.x = tmp[i].x - mn.x;
          v.y = tmp[i].y - mn.y;
          v.z = tmp[i].z - mn.z;
          a->frames[1].packed[i * 3] = (unsigned char)((v.x * 255.0f) / d.x);
          a->frames[1].packed[i * 3 + 1] =
              (unsigned char)((v.y * 255.0f) / d.y);
          a->frames[1].packed[i * 3 + 2] =
              (unsigned char)((v.z * 255.0f) / d.z);
        }
        mem_Free(tmp);
      }
    } else {
      for (i = 0; i < a->nbones; i++) {
        for (k = 0; k < 4; k++) {
          if (!strcmp(D3ANIM_BONENAME(a, i), D3ANIM_BONENAME(dst, k))) {
            a->frames[1].bone[i].pos.x = dframe->bone[k].pos.x;
            a->frames[1].bone[i].pos.y = dframe->bone[k].pos.y;
            a->frames[1].bone[i].pos.z = dframe->bone[k].pos.z;
            a->frames[1].bone[i].rot.x = dframe->bone[k].rot.x;
            a->frames[1].bone[i].rot.y = dframe->bone[k].rot.y;
            a->frames[1].bone[i].rot.z = dframe->bone[k].rot.z;
          }
        }
      }
      a->frames[1].move.x = dframe->move.x;
      a->frames[1].move.y = dframe->move.y;
      a->frames[1].move.z = dframe->move.z;
      a->frames[1].turn.x = dframe->turn.x;
      a->frames[1].turn.y = dframe->turn.y;
      a->frames[1].turn.z = dframe->turn.z;
      if (frame->pos)
        D3ANIM_COPY3(a->frames[1].pos, dframe->pos,
                     a->nverts * sizeof(D3VECTOR));
      if (frame->packed) {
        D3ANIM_COPY3(a->frames[1].packed, dframe->packed, a->nverts * 3);
        a->frames[1].base.x = dframe->base.x;
        a->frames[1].base.y = dframe->base.y;
        a->frames[1].base.z = dframe->base.z;
        a->frames[1].scale.x = dframe->scale.x;
        a->frames[1].scale.y = dframe->scale.y;
        a->frames[1].scale.z = dframe->scale.z;
      }
    }
    a->prev = d3anim_Last.prev;
    d3anim_Last.prev = a;
    a->next = &d3anim_Last;
    a->prev->next = a;
  }
  return a;
}
/* tl:0x42dcb0, bytes used by a cached animation, -1 if not loaded. */

int d3anim_GetSize(D3ANIMDATA *a) {
  int size = 0;

  if (a && a->frames) {
    if (a->frames->pos)
      size = a->nverts * 12;
    if (a->frames->packed)
      size += a->nverts * 3;
    if (a->frames->normals)
      size += a->nverts * 3;
    return a->nframes * (size + sizeof(D3ANIMFRAME)) + sizeof(D3ANIMDATA);
  }
  return -1;
}
/* tl:0x42dd20, drops a reference; unreferenced animations stay cached while they fit. */

void d3anim_Release(D3ANIMDATA *a, char now) {
  D3ANIMDATA *p;
  int i, used, size;

  if (--a->refs > 0)
    return;
  if (now) {
    a->next->prev = a->prev;
    a->prev->next = a->next;
    for (i = 0; i < a->nframes; i++) {
      if (a->frames[i].pos) {
        mem_Free(a->frames[i].pos);
        a->frames[i].pos = 0;
      }
      if (a->frames[i].packed) {
        mem_Free(a->frames[i].packed);
        a->frames[i].packed = 0;
      }
      if (a->frames[i].normals) {
        mem_Free(a->frames[i].normals);
        a->frames[i].normals = 0;
      }
    }
    mem_Free(a->frames);
    a->frames = 0;
    mem_Free(a);
    return;
  }
  a->refs = 0;
  used = 0;
  for (p = d3engine_First.next; p != &d3anim_Last; p = p->next) {
    if (p->refs == 0)
      used += d3anim_GetSize(p);
  }
  size = d3anim_GetSize(a);
  if (size + used <= d3anim_CacheMax)
    return;
  if (d3anim_Purge(d3anim_CacheMax - size, used))
    return;
  d3anim_Release(a, 1);
}
/* tl:0x42deb0, frees the least recently used unreferenced animations until size <= limit. */

char d3anim_Purge(int limit, int size) {
  D3ANIMDATA *a, *oldest;
  unsigned int t;

  if (limit < 0)
    return 0;
  while (size > limit) {
    oldest = 0;
    t = d3_FrameCount;
    for (a = d3engine_First.next; a != &d3anim_Last; a = a->next) {
      if (a->refs == 0 && a->lastuse <= t) {
        t = a->lastuse;
        oldest = a;
      }
    }
    if (!oldest)
      return 0;
    size -= d3anim_GetSize(oldest);
    d3anim_Release(oldest, 1);
  }
  return 1;
}
/* tl:0x42df30, starts the cached animation name in a free slot of the animation control: marks the control
   active, takes a reference on the data (calculating its normals once), sets up frame/nextFrame, speed,
   timeout and the attach fields of the slot and poses the bones. Returns the slot, 0 when there is no free
   slot, the data is missing or the vertex counts differ. */

D3ANIMSLOT *d3anim_StartAnim(D3SURF *ctl, char *name, D3ANIMFLAGS f) {
  D3ANIMDATA *data;
  D3ANIMSLOT *s;
  D3OBJECT *obj;
  int i;

  if (ctl) {
    data = d3_FindAnim(name);
    for (i = 0; i < 3; i++)
      if (!ctl->slots[i].data)
        break;
    if (data && data->nverts == ctl->nkeys && i < 3) {
      d3_Busy++;
      s = &ctl->slots[i];
      obj = ctl->owner;
      obj->animTime = d3_Time;
      ctl->active = 1;
      s->data = data;
      s->speed = 1.0f;
      s->frameTime = 0;
      s->timeout = 100;
      data->refs++;
      data->lastuse = d3_FrameCount;
      if (!data->normals && ctl->mesh) {
        d3anim_CalculateAnimNormals(data, ctl->mesh);
        data->normals = 1;
      }
      s->flags = f;
      s->flags.b[1] &= ~0x20;
      s->flags.b[8] = s->flags.b[8] & ~0x48 | 0x10;
      if (f.b[0] == 1)
        s->flags.b[1] |= 0x10;
      s->attachFirst = s->attachLast = s->attachBone = -1;
      s->attached = 0;
      s->fadeStart = s->fadeEnd = 0;
      s->weight = s->fadeFrom = s->fadeTo = 1.0f;
      s->lastSub = 0;
      if (data->relative)
        s->lastFrame = 0;
      else
        s->lastFrame = data->first;
      if (s->flags.b[1] & 2) {
        s->frame = data->nframes - 1;
        s->subFrame = data->frames[s->frame].count - 1;
        s->nextFrame = d3anim_NextFrame(s->flags, s->frame, data->first,
                                        data->last, data->nframes);
      } else {
        s->subFrame = 0;
        s->frame = 0;
        s->nextFrame = 1;
      }
      /* the TL: an animated stock object's mesh for the points (d3anim_GetMesh), tl:0x42e0f5 */
      if (ctl->mesh && ctl->mesh->dxMesh && (ctl->mesh->tlflags & 2) && !ctl->mesh->animMesh)
        ctl->mesh->animMesh = d3anim_CreateAnimMesh(ctl->mesh);
      d3anim_MapBones(obj);
      d3anim_PoseBones(obj);
      d3_Busy--;
      return s;
    }
  }
  return 0;
}
typedef struct D3ANIMBOX {
  D3VECTOR4 min, max;
} D3ANIMBOX;

/* tl:0x42e160, per key frame: vertex normals (3 bytes, 0..255), radius and bounding box; the boxes are
   then widened to cover the neighbouring frames. 
   The TL's reads the stock object's points and indices (D3BGF tl:0x27c / 0x280, d3iot_CreateMesh): d3iot_Finish has
   freed its vtx and polys. 
   Draft: 6 bytes, base and index of the frames' loads in the first box loop in the other order. The d3 polish pass
   tried (= control or worse): every f / i / j / k assignment of the three box loops (64) and of the frame loop's
   four inner loops (54); struct copies of min / max (D3VECTOR) and a frame pointer in the first / last box loop;
   0..63 dummy externs in front (not declaration-set sensitive). Round 12 (c2ids): the sum is [index + load] with
   the load `a->frames` (base temp 0x3cc, hash 7) and the index the strength-reduced offset 0x807 (hash 0x1c0); the
   exe's own copy of this loop has the index at 0x800 exactly (hash 0, the image's order there too): ours has 7
   more strength-reduction / copy temporaries (804 against the exe's 797), from the TL's points / indices loops.
   The load would also lead with the base temp's id & 3 != 0 (one to three VN entries more or fewer before
   `a->frames`), but the alloc sizes' spellings (36), the frame pointer forms and a D3TRI view of the indices
   move neither count. */
void d3anim_CalculateAnimNormals(D3ANIMDATA *a, D3BGF *mesh) {
  D3VECTOR4 *points;
  D3VECTOR4 *normals;
  D3ANIMBOX *bbox;
  D3ANIMFRAME *fr;
  D3VECTOR4 n;
  D3VECTOR4 mn, mx;
  int f, i, k;

  points = mem_Alloc(mesh->nverts << 4, "d3_anim:CalculateAnimNormals(points)");
  normals =
      mem_Alloc(mesh->npolys << 4, "d3_anim:CalculateAnimNormals(normals)");
  for (f = 0; f < a->nframes; f++) {
    fr = &a->frames[f];
    fr->normals = mem_Alloc(mesh->nverts * 3, "d3_anim:CalculateAnimNormals");
    if (fr->pos) {
      for (i = 0; i < a->nverts; i++) {
        points[i].x = mesh->points[i].x + fr->pos[i].x;
        points[i].y = mesh->points[i].y + fr->pos[i].y;
        points[i].z = mesh->points[i].z + fr->pos[i].z;
      }
    } else {
      for (i = 0; i < a->nverts; i++) {
        n.x = (float)fr->packed[i * 3] * fr->scale.x + fr->base.x;
        n.y = (float)fr->packed[i * 3 + 1] * fr->scale.y + fr->base.y;
        n.z = (float)fr->packed[i * 3 + 2] * fr->scale.z + fr->base.z;
        points[i].x = n.x + mesh->points[i].x;
        points[i].y = n.y + mesh->points[i].y;
        points[i].z = n.z + mesh->points[i].z;
      }
    }
    fr->radius = mesh->radius - d3anim_MaxRadius(points, mesh->nverts);
    for (i = 0; i < mesh->npolys; i++)
      d3_TriNormal(&points[mesh->indices[i * 3 + 0]].v,
                   &points[mesh->indices[i * 3 + 1]].v,
                   &points[mesh->indices[i * 3 + 2]].v, &normals[i].v);
    mn.z = mn.y = mn.x = 1e10f;
    mx.z = mx.y = mx.x = -1e10f;
    for (i = 0; i < a->nverts; i++) {
      mn.x = min(mn.x, points[i].x);
      mn.y = min(mn.y, points[i].y);
      mn.z = min(mn.z, points[i].z);
      mx.x = max(mx.x, points[i].x);
      mx.y = max(mx.y, points[i].y);
      mx.z = max(mx.z, points[i].z);
      n.z = n.y = n.x = 0.0f;
      for (k = 0; k < mesh->npolys; k++) {
        if (mesh->indices[k * 3 + 0] == i || mesh->indices[k * 3 + 1] == i ||
            mesh->indices[k * 3 + 2] == i) {
          n.x += normals[k].x;
          n.y += normals[k].y;
          n.z += normals[k].z;
        }
      }
      d3_Normalize(&n.v);
      n.x += 1.0f;
      n.y += 1.0f;
      n.z += 1.0f;
      fr->normals[i * 3] = (unsigned char)(n.x * 127.5);
      fr->normals[i * 3 + 1] = (unsigned char)(n.y * 127.5);
      fr->normals[i * 3 + 2] = (unsigned char)(n.z * 127.5);
    }
    fr->min.x = mn.x;
    fr->min.y = mn.y;
    fr->min.z = mn.z;
    fr->max.x = mx.x;
    fr->max.y = mx.y;
    fr->max.z = mx.z;
  }
  mem_Free(normals);
  mem_Free(points);
  bbox =
      mem_Alloc(a->nframes << 5, "d3_anim:CalculateAnimNormals(bbox_points)");
  for (i = 0; i < a->nframes; i++) {
    bbox[i].min.x = a->frames[i].min.x;
    bbox[i].min.y = a->frames[i].min.y;
    bbox[i].min.z = a->frames[i].min.z;
    bbox[i].max.x = a->frames[i].max.x;
    bbox[i].max.y = a->frames[i].max.y;
    bbox[i].max.z = a->frames[i].max.z;
  }
  for (i = 0; i < a->nframes; i++) {
    if (i > 0) {
      bbox[i].min.x = min(bbox[i].min.x, a->frames[i - 1].min.x);
      bbox[i].min.y = min(bbox[i].min.y, a->frames[i - 1].min.y);
      bbox[i].min.z = min(bbox[i].min.z, a->frames[i - 1].min.z);
      bbox[i].max.x = max(bbox[i].max.x, a->frames[i - 1].max.x);
      bbox[i].max.y = max(bbox[i].max.y, a->frames[i - 1].max.y);
      bbox[i].max.z = max(bbox[i].max.z, a->frames[i - 1].max.z);
    }
    if (i < a->nframes - 1) {
      bbox[i].min.x = min(bbox[i].min.x, a->frames[i + 1].min.x);
      bbox[i].min.y = min(bbox[i].min.y, a->frames[i + 1].min.y);
      bbox[i].min.z = min(bbox[i].min.z, a->frames[i + 1].min.z);
      bbox[i].max.x = max(bbox[i].max.x, a->frames[i + 1].max.x);
      bbox[i].max.y = max(bbox[i].max.y, a->frames[i + 1].max.y);
      bbox[i].max.z = max(bbox[i].max.z, a->frames[i + 1].max.z);
    }
  }
  for (i = 0; i < a->nframes; i++) {
    a->frames[i].min.x = bbox[i].min.x;
    a->frames[i].min.y = bbox[i].min.y;
    a->frames[i].min.z = bbox[i].min.z;
    a->frames[i].max.x = bbox[i].max.x;
    a->frames[i].max.y = bbox[i].max.y;
    a->frames[i].max.z = bbox[i].max.z;
  }
  mem_Free(bbox);
}
/* tl:0x42e970, the largest vector length. */

float d3anim_MaxRadius(D3VECTOR4 *v, int n) {
  float r = -1.0f;
  float d;

  int i;
  for (i = 0; i < n; i++) {
    d = v[i].x * v[i].x + v[i].y * v[i].y + v[i].z * v[i].z;
    r = max(r, d);
  }
  return (float)sqrt(r);
}

/* tl:0x42e9d0, the mesh an animated stock object's points are written into (d3anim_GetMesh, d3anim_StartAnim when
   the mesh has flag 2): a dynamic D3DX mesh of the points with one copy per uv (d3iot_ExpandVerts), its attribute
   and index buffers copied from the stock object's materials and expanded indices */
ID3DXMesh *d3anim_CreateAnimMesh(D3BGF *m) {
  ID3DXMesh *mesh;
  void *attr, *idx;

  D3DXCreateMeshFVF(m->npolys, m->nexpVerts,
                    D3DXMESH_VB_WRITEONLY | D3DXMESH_IB_WRITEONLY | D3DXMESH_VB_DYNAMIC | D3DXMESH_IB_MANAGED,
                    D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1, d8_Device, &mesh);
  if (mesh->lpVtbl->LockAttributeBuffer(mesh, 0, (DWORD **)&attr) >= 0) {
    D3ANIM_COPY_TO(attr, m->materials, m->npolys * 4);
    mesh->lpVtbl->UnlockAttributeBuffer(mesh);
  }
  if (mesh->lpVtbl->LockIndexBuffer(mesh, 0, (BYTE **)&idx) >= 0) {
    D3ANIM_COPY_TO(idx, m->expIndices, m->npolys * 6);
    mesh->lpVtbl->UnlockIndexBuffer(mesh);
  }
  return mesh;
}
/* tl:0x42eac0, stops the animation name. */

void d3_ReleaseTexture(D3SURF *ctl, char *name) {
  D3OBJECT *obj;
  int i;

  if (ctl) {
    obj = ctl->owner;
    for (i = 0; i < 3; i++) {
      if (ctl->slots[i].data && !strcmp(name, ctl->slots[i].data->name)) {
        ctl->slots[i].flags.b[8] &= ~2;
        d3anim_Release(ctl->slots[i].data, 0);
        ctl->slots[i].data = 0;
      }
    }
    for (i = 0; i < 3; i++)
      if (ctl->slots[i].data)
        break;
    if (i == 3)
      ctl->active = 0;
    d3anim_MapBones(obj);
    d3anim_PoseBones(obj);
  }
}
/* tl:0x42eb90, pauses the slot that plays the animation name: clears its play flag (the slot and its data
   stay loaded; ch_PauseAnim calls this with pause = 1). */

void d3anim_PauseAnim(D3SURF *ctl, char *name) {
  int i;

  if (ctl) {
    for (i = 0; i < 3; i++)
      if (ctl->slots[i].data && !strcmp(name, ctl->slots[i].data->name))
        ctl->slots[i].flags.b[8] &= ~2;
  }
}
/* tl:0x42ebf0, starts or stops the slot of the animation name (its play flag = on) and marks the object's
   animation time as current. */

void d3anim_PlayAnim(D3SURF *ctl, char *name, char on) {
  D3OBJECT *obj;
  int i;

  if (ctl) {
    obj = ctl->owner;
    obj->animTime = d3_Time;
    for (i = 0; i < 3; i++)
      if (ctl->slots[i].data && !strcmp(name, ctl->slots[i].data->name))
        ctl->slots[i].play = on;
  }
}
/* tl:0x42ec80, the running slot with the largest weight. */

D3ANIMSLOT *d3anim_GetMainSlot(D3SURF *ctl) {
  float best = 0.0f;
  D3ANIMSLOT *s = 0;
  int i;

  if (ctl->active) {
    for (i = 2; i >= 0; i--) {
      if (ctl->slots[i].data && best < ctl->slots[i].weight) {
        best = ctl->slots[i].weight;
        s = &ctl->slots[i];
      }
    }
  }
  return s;
}
/* tl:0x42ecd0, d3_AnimBlendWeights (src/d3_vtx.c) in the TL's d3_anim: the blend weights of the two key frames
   around the current sub-frame time of a vertex animation slot (the TL's d3_vtx keeps only d3_GetBoxVerts). The
   name is ours (d3_vtx.c's is in the TL link too). */
void d3anim_BlendWeights(D3ANIMSLOT *s, float *a, float *b) {
  D3ANIMDATA *d = s->data;
  int n;
  float t;
  union {
    volatile float v;
    float f;
  } r;

  if (s->flags.b[1] & 2) {
    t = s->subFrame * (1.0f / d->frames[s->nextFrame].count);
    if (s->flags.b[1] & 4) {
      n = d->nframes;
      if (n <= 2 && !(0 < s->nextFrame)) {
        t = ((float)cos(t * 3.14159274f) + 1.0f) * 0.5f;
        t = 1.0f - t;
      } else if (!(0 < s->nextFrame)) {
        t = (float)cos(t * 1.5707964f);
        t = 1.0f - t;
      } else if (s->frame >= n - 1) {
        t = (float)cos((t + 1.0f) * 1.5707964f) + 1.0f;
        t = 1.0f - t;
      }
    }
    r.v = t - (1.0f / d->frames[s->nextFrame].count) * s->frameTime;
    *a = 1.0f - r.f;
    *b = r.v;
  } else {
    t = s->subFrame * (1.0f / d->frames[s->frame].count);
    if (s->flags.b[1] & 4) {
      n = d->nframes;
      if (n <= 2 && s->frame + 1 >= n - 1) {
        t = ((float)cos(t * 3.14159274f) + 1.0f) * 0.5f;
        t = 1.0f - t;
      } else if (s->nextFrame >= n - 1) {
        t = (float)cos((t + 1.0f) * 1.5707964f) + 1.0f;
        t = 1.0f - t;
      } else if (!(0 < s->frame)) {
        t = (float)cos(t * 1.5707964f);
        t = 1.0f - t;
      }
    }
    t = (1.0f / d->frames[s->frame].count) * s->frameTime + t;
    r.v = 1.0f - t;
    *a = t;
    *b = r.v;
  }
}

/* an animated mesh vertex (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1) */
typedef struct D3ANIMVERT {
  float x, y, z;
  float nx, ny, nz;
  float u, v;
} D3ANIMVERT;

/* the normal of a packed byte normal pair (0..255 around 128). The macro is ours; the expression is written without
   an outer paren (chosen by the image, round 52): a paren around the whole float expression is a no-code x87 node
   (op 263) per normal line, and with it the scheduling region of case 2's loop body (81 tuples) is cut three nodes
   earlier, in front of the nz line's fild, so its fsub / fmul wait behind integer loads (ours) where the image
   issues fild; fsub immediately (tl:0x42fa31). Same code otherwise. Cases 3 and 2 (and the dead copy of case 3)
   write the normal in two statements instead (d3anim_WriteVerts, round 56); case 1 and the dead one-slot loop use
   this macro. */
#define D3ANIM_N(p, q, i, wa, wb) (((p)[i] - 128.0f) * (wa) + ((q)[i] - 128.0f) * (wb)) * (1.0f / 127.5f)

/* tl:0x42ee30, the TL's d3_TransformVerts (src/d3_vtx.c): writes the animated points of a surf into the vertex
   buffer vb of its mesh's animMesh (d3anim_GetMesh): per active slot the two key frames' packed points, scaled by
   the slot's weight and the blend weights, summed over the slots (the main slot first, d3anim_GetMainSlot) on the
   stock object's points; the normal blended from the main slot's frames; each point repeated (repeat, the copies
   per uv, d3iot_ExpandVerts) with its uv. One loop per count of active slots (3, 2, 1). radius gets the largest
   frame radius of the slots. d3_ScreenToUV's neighbour tl:0x43cf1f calls it too. 
   The image keeps each weighted scale / base (weight * frame value) in a frame temporary (tl:0x42eed1 `fst [esp
   + 0x60]` beside the store into S / B) and multiplies the blend weight by the temporary after
   d3anim_BlendWeights (tl:0x42f02e `fld [w]; fmul [esp + 0x60]`): the twelve scalars. f2 is computed after f1's
   six products (tl:0x42ef5d loads nextFrame there), and the point loops read m->points[i] per component
   (tl:0x42f32a reloads m->points each time).
   Read from the image (round 15): every weight product loads the weight first (tl:0x42eeaf `fld [esi + 0x3c];
   fmul [ebx + 0x14]`, tl:0x42f02e `fld [w]; fmul [tmp]`), as d3_TransformVerts' `(sl->weight) * s1.x`: the
   parenthesised member / element is the first operand; the radius test keeps *radius when it is larger
   (tl:0x42f122 `fcomp [ecx]; test ah, 5; jp`: max(*radius, ..)); the copy loops step v and uv before j
   (tl:0x42f664); the point loops read repeat[i] through a copy made in each case's preheader (tl:0x42f1c5 `mov
   [esp + 0x3c], ecx` from the parameter).
   @original the slot walk's pointer is at nextFrame, as in d3_InitSurf (src/tl/d3_engine.c, byte in exe and TL):
   the image keeps esi = &s->slots[j].nextFrame (tl:0x42ee6a `lea esi, [edi + 0x32c]`, `add esi, 0x7c` at
   tl:0x42f15f) and reads data [esi + 0x64], weight [esi + 0x3c] and the slot as `lea [esi - 4]` (tl:0x42ee9f).
   With `sl = &s->slots[j]` the weight's 13 reads make its address the base (c2base: the merge is by use counts,
   notes/vc6-matching.md); a user pointer variable stepped by the loop is kept as the base whatever the counts,
   and the slot is reached as `(D3ANIMSLOT *)(t - 1)` (no slot variable: a `sl = (D3ANIMSLOT *)(t - 1)` local
   gives the weight base again). The macro sl is ours (the cast written out each time is the same code).
   The first scale product of each frame reads through the array, the frame pointer is taken behind it (ours,
   chosen by the image, round 50): the image reads the frame index through the slot register (tl:0x42eead `mov
   eax, [ecx]`, ecx = `lea [esi - 4]`, pushed for d3anim_BlendWeights), scales it in its own register and adds
   the frames base as a separate step (tl:0x42eebc `lea ebx, [eax + edx]`). With `f1 = &..frames[..frame]` first
   VC6 builds the scaled index in f1's register (`mov ebx, [esi - 4]; lea ebx, [ebx + ebx*2]; shl ebx, 6; add
   ebx, edx`, the load folded onto esi): the index product must be a common subexpression of two uses (the first
   product's address and the pointer) to be kept apart. Both frames written so: f1 alone gives f1 / f2 in ebp /
   ebx (the image's ebx / ebp only with f2 alike).
   The three point lines of each case are written alike in the plain order (slot 0 frame 1, slot 0 frame 2, slot
   1, ..). What the image proves about them: VC6's strength reducer walks the packed arrays on three registers per
   case and keeps every other array as a difference to them, made in the loop's preheader in the order of its
   candidate lists (tl:0x42f1b4 case 3, tl:0x42f729 case 2, tl:0x42fb4c case 1; `tools/c1ids/mention.py subs`
   prints them). A list is the line's terms after C2's first commutative sort, by the sum of the two symbol ids
   of a term (pk[a][b] and S[a][c], numbered in the order the function first mentions them), descending. After
   strength reduction the terms are sorted again, now by (difference id + 2 * base id + S id) mod 0x400 for a
   `[difference + base]` read, ties in the first order: that is the order the image emits the products of a line
   in (tl:0x42f2d3.. case 3 x: S[2][3], S[1][0], S[0][0], S[0][3], S[2][0], S[1][3]; y from tl:0x42f3a4; z from
   tl:0x42f48b; the S reads differ from ours only in [esp + X], so a masked compare does not show them). All of
   case 3's emission orders, the nine lists and case 2 / case 1 together need S pieces numbered with gaps the
   live text cannot give (S[2][4] at least 10 above S[1][1], S[2][5] 10 above S[1][2], S[0][3] 12 above S[2][0]):
   the disabled block of S stores in front of the switch numbers them (below; round 55).
   The m->points read of case 3 adds the i * 12 register first (tl:0x42f34a `fadd [ebx + edx]`, +4, +8), cases 2
   and 1 add the points load first (tl:0x42f826, tl:0x42fbed): the load's key keeps only (id & 3) << 14 of the
   `m + 0x27c` temporary, so its walk rank must be 2 mod 4 (between case 1's i * 12 hash and case 3's). The
   parens around f1->radius / f2->radius inside the max are two walk entries in front of it (ours, chosen by the
   image: the code is the same).
   The slot index is an if / else, not `k = main != sl ? n : 0` (chosen by the image, round 56): the conditional
   expression is one select tuple whose later walks add 9 entries behind the m->points temporary (same code), and
   with them case 2's pk[0][0] difference (tl:0x42f854 `mov dl, [ebx + ecx]`) wraps past 0x400 below its base.
   Any 1..8 entries fewer there keep it; the if / else gives 9 fewer and changes nothing else.
   first is a block local of each point loop (read from the image's frame, round 56): the image keeps the three
   loops' first in three different frame slots (each shared with other short-lived values of its loop), where one
   function-scope first is one symbol with the summed count, listed early, and the packer gave it a slot of its
   own with n; that one count moved the density sort of the whole frame (about 30 four-byte slots, 115
   instructions). As block locals every slot is the image's.
   The normals of cases 3 and 2 (and of the dead copy of case 3) are two statements, `v->nx = sum; v->nx /=
   127.5f;` (chosen by the image, round 56): the same code as the macro's one statement, but without its rounding
   node (op 263, no code) for the parenthesised sum. With the macro, case 2's scheduling region that ends at the
   nz line's fild / fsub held one node too many and cut its fmul in front of integer loads (tl:0x42fa3b; the cut
   proved with tools/c2dag's C2DAG_CUT). Which cases use which form is the image's: all three cases in two
   statements, or case 1 alone, move the walk ids that order case 2's and case 1's `[difference + pointer]`
   reads; cases 3 and 2 alone give the image's. Byte, notes/tl-layout-deferred.md rounds 54 to 56. */
void d3anim_WriteVerts(D3SURF *s, int *repeat, D3ANIMVERT *v, float *radius) {
  D3ANIMSLOT *main;
  D3ANIMFRAME *f1, *f2;
  D3BGF *m;
  float *uv;
  unsigned char *pk[3][2];
  unsigned char *nm[3][2];
  float w[3][2];
  float S[3][6];
  float B[3][6];
  float sx1, sy1, sz1, bx1, by1, bz1, sx2, sy2, sz2, bx2, by2, bz2;
  int n, k, j, i;
  int *t;

  main = d3anim_GetMainSlot(s);
  m = s->mesh;
  uv = m->expUV;
  n = 1;
  for (j = 0, t = &s->slots[0].nextFrame; j < 3; j++, t += sizeof(D3ANIMSLOT) / sizeof(int)) {
#define sl ((D3ANIMSLOT *)(t - 1)) /* ours: the slot the walk's pointer is in */
    if (sl->data && sl->weight != 0.0f) {
      if (main == sl)
        k = 0;
      else
        k = n;
      sx1 = (sl->weight) * sl->data->frames[sl->frame].scale.x;
      f1 = &sl->data->frames[sl->frame];
      S[k][0] = sx1;
      sy1 = (sl->weight) * f1->scale.y;
      S[k][1] = sy1;
      sz1 = (sl->weight) * f1->scale.z;
      S[k][2] = sz1;
      bx1 = (sl->weight) * f1->base.x;
      B[k][0] = bx1;
      by1 = (sl->weight) * f1->base.y;
      B[k][1] = by1;
      bz1 = (sl->weight) * f1->base.z;
      B[k][2] = bz1;
      sx2 = (sl->weight) * sl->data->frames[sl->nextFrame].scale.x;
      f2 = &sl->data->frames[sl->nextFrame];
      S[k][3] = sx2;
      sy2 = (sl->weight) * f2->scale.y;
      S[k][4] = sy2;
      sz2 = (sl->weight) * f2->scale.z;
      S[k][5] = sz2;
      bx2 = (sl->weight) * f2->base.x;
      B[k][3] = bx2;
      by2 = (sl->weight) * f2->base.y;
      B[k][4] = by2;
      bz2 = (sl->weight) * f2->base.z;
      B[k][5] = bz2;
      d3anim_BlendWeights(sl, &w[k][1], &w[k][0]);
      S[k][0] = (w[k][0]) * sx1;
      S[k][1] = (w[k][0]) * sy1;
      S[k][2] = (w[k][0]) * sz1;
      B[k][0] = (w[k][0]) * bx1;
      B[k][1] = (w[k][0]) * by1;
      B[k][2] = (w[k][0]) * bz1;
      S[k][3] = (w[k][1]) * sx2;
      S[k][4] = (w[k][1]) * sy2;
      S[k][5] = (w[k][1]) * sz2;
      B[k][3] = (w[k][1]) * bx2;
      B[k][4] = (w[k][1]) * by2;
      B[k][5] = (w[k][1]) * bz2;
      pk[k][0] = f1->packed;
      pk[k][1] = f2->packed;
      nm[k][0] = f1->normals;
      nm[k][1] = f2->normals;
      if (radius)
        *radius = max(*radius, max((f1->radius), (f2->radius)));
      if (k > 0)
        n++;
    }
  }
#undef sl
  /* @original disabled code that mentions the S pieces before the point lines. Its text is ours (a fit, round
     55), not recovered: C2 numbers the pieces of S by their first mention in the function's text, dead code
     included, and the image's product orders in case 3's three point lines (tl:0x42f2d3, tl:0x42f3a4,
     tl:0x42f48b) need them numbered in an order the live lines do not give (the header comment). The order
     here was solved for with the id model of notes/vc6-matching.md (round 55: the emission orders of all nine
     lines and the nine candidate lists) and checked on the compiler; S[0][3] and S[2][3] stay with their first
     live mention. Other orders do the same; the model found none with fewer than 16 stores (12: one line
     off). */
  if (0) {
    S[2][0] = 0.0f;
    S[0][2] = 0.0f;
    S[0][1] = 0.0f;
    S[1][1] = 0.0f;
    S[0][4] = 0.0f;
    S[1][2] = 0.0f;
    S[1][5] = 0.0f;
    S[1][4] = 0.0f;
    S[0][0] = 0.0f;
    S[1][3] = 0.0f;
    S[0][5] = 0.0f;
    S[2][1] = 0.0f;
    S[2][2] = 0.0f;
    S[1][0] = 0.0f;
    S[2][4] = 0.0f;
    S[2][5] = 0.0f;
  }
  switch (n) {
  case 3:
    for (i = 0; i < s->nkeys; i++) {
      D3ANIMVERT *first = v;
      v->x = pk[0][0][i * 3] * S[0][0] + pk[0][1][i * 3] * S[0][3] + pk[1][0][i * 3] * S[1][0] +
             pk[1][1][i * 3] * S[1][3] + pk[2][0][i * 3] * S[2][0] + pk[2][1][i * 3] * S[2][3] + m->points[i].x +
             B[0][0] + B[0][3] + B[1][0] + B[1][3] + B[2][0] + B[2][3];
      v->y = pk[0][0][i * 3 + 1] * S[0][1] + pk[0][1][i * 3 + 1] * S[0][4] + pk[1][0][i * 3 + 1] * S[1][1] +
             pk[1][1][i * 3 + 1] * S[1][4] + pk[2][0][i * 3 + 1] * S[2][1] + pk[2][1][i * 3 + 1] * S[2][4] +
             m->points[i].y + B[0][1] + B[0][4] + B[1][1] + B[1][4] + B[2][1] + B[2][4];
      v->z = pk[0][0][i * 3 + 2] * S[0][2] + pk[0][1][i * 3 + 2] * S[0][5] + pk[1][0][i * 3 + 2] * S[1][2] +
             pk[1][1][i * 3 + 2] * S[1][5] + pk[2][0][i * 3 + 2] * S[2][2] + pk[2][1][i * 3 + 2] * S[2][5] +
             m->points[i].z + B[0][2] + B[0][5] + B[1][2] + B[1][5] + B[2][2] + B[2][5];
      v->nx = (nm[0][0][i * 3] - 128.0f) * w[0][0] + (nm[0][1][i * 3] - 128.0f) * w[0][1];
      v->nx /= 127.5f;
      v->ny = (nm[0][0][i * 3 + 1] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 1] - 128.0f) * w[0][1];
      v->ny /= 127.5f;
      v->nz = (nm[0][0][i * 3 + 2] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 2] - 128.0f) * w[0][1];
      v->nz /= 127.5f;
      if (repeat[i] > 0) {
        v->u = uv[0];
        v->v = uv[1];
        uv += 2;
      }
      v++;
      for (j = 1; j < repeat[i]; v++, uv += 2, j++) {
        v->x = first->x;
        v->y = first->y;
        v->z = first->z;
        v->nx = first->nx;
        v->ny = first->ny;
        v->nz = first->nz;
        v->u = uv[0];
        v->v = uv[1];
      }
    }
    break;
  case 2:
    for (i = 0; i < s->nkeys; i++) {
      D3ANIMVERT *first = v;
      v->x = pk[0][0][i * 3] * S[0][0] + pk[0][1][i * 3] * S[0][3] + pk[1][0][i * 3] * S[1][0] + pk[1][1][i * 3] * S[1][3] + m->points[i].x + B[0][0] + B[0][3] + B[1][0] + B[1][3];
      v->y = pk[0][0][i * 3 + 1] * S[0][1] + pk[0][1][i * 3 + 1] * S[0][4] + pk[1][0][i * 3 + 1] * S[1][1] + pk[1][1][i * 3 + 1] * S[1][4] + m->points[i].y + B[0][1] + B[0][4] + B[1][1] + B[1][4];
      v->z = pk[0][0][i * 3 + 2] * S[0][2] + pk[0][1][i * 3 + 2] * S[0][5] + pk[1][0][i * 3 + 2] * S[1][2] + pk[1][1][i * 3 + 2] * S[1][5] + m->points[i].z + B[0][2] + B[0][5] + B[1][2] + B[1][5];
      v->nx = (nm[0][0][i * 3] - 128.0f) * w[0][0] + (nm[0][1][i * 3] - 128.0f) * w[0][1];
      v->nx /= 127.5f;
      v->ny = (nm[0][0][i * 3 + 1] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 1] - 128.0f) * w[0][1];
      v->ny /= 127.5f;
      v->nz = (nm[0][0][i * 3 + 2] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 2] - 128.0f) * w[0][1];
      v->nz /= 127.5f;
      if (repeat[i] > 0) {
        v->u = uv[0];
        v->v = uv[1];
        uv += 2;
      }
      v++;
      for (j = 1; j < repeat[i]; v++, uv += 2, j++) {
        v->x = first->x;
        v->y = first->y;
        v->z = first->z;
        v->nx = first->nx;
        v->ny = first->ny;
        v->nz = first->nz;
        v->u = uv[0];
        v->v = uv[1];
      }
    }
    break;
  case 1:
    for (i = 0; i < s->nkeys; i++) {
      D3ANIMVERT *first = v;
      v->x = pk[0][0][i * 3] * S[0][0] + pk[0][1][i * 3] * S[0][3] + m->points[i].x + B[0][0] + B[0][3];
      v->y = pk[0][0][i * 3 + 1] * S[0][1] + pk[0][1][i * 3 + 1] * S[0][4] + m->points[i].y + B[0][1] + B[0][4];
      v->z = pk[0][0][i * 3 + 2] * S[0][2] + pk[0][1][i * 3 + 2] * S[0][5] + m->points[i].z + B[0][2] + B[0][5];
      v->nx = D3ANIM_N(nm[0][0], nm[0][1], i * 3, w[0][0], w[0][1]);
      v->ny = D3ANIM_N(nm[0][0], nm[0][1], i * 3 + 1, w[0][0], w[0][1]);
      v->nz = D3ANIM_N(nm[0][0], nm[0][1], i * 3 + 2, w[0][0], w[0][1]);
      if (repeat[i] > 0) {
        v->u = uv[0];
        v->v = uv[1];
        uv += 2;
      }
      v++;
      for (j = 1; j < repeat[i]; v++, uv += 2, j++) {
        v->x = first->x;
        v->y = first->y;
        v->z = first->z;
        v->nx = first->nx;
        v->ny = first->ny;
        v->nz = first->nz;
        v->u = uv[0];
        v->v = uv[1];
      }
    }
    break;
  }
  /* @original disabled code behind the switch. Its text is ours, not recovered: a one-slot loop that writes only
     the point and the normal (no uv, no repeat: the shape of the exe's d3_TransformVerts, one loop per slot) and a
     copy of the three-slot loop. What the image proves is its volume: C1's expression temporaries of dead code
     are counted in the ids of C2's optimizer temporaries, and those ids order the operands of every `[difference
     + pointer]` read of the three live loops (the larger id << 6 mod 0x10000 first, notes/vc6-matching.md "The
     hash in a commutative operand's sort key"). With the S block in front of the switch (above) this volume
     (optimizer ids from 0x780) puts all 30 such reads and the m->points reads in the image's order; one C1 block
     more or less flips others (measured, notes/tl-layout-deferred.md rounds 54 to 56). The exe's function
     carries the same kind of block (src/d3_vtx.c). */
  if (0) {
    for (i = 0; i < s->nkeys; i++) {
      v->x = pk[0][0][i * 3] * S[0][0] + pk[0][1][i * 3] * S[0][3] + m->points[i].x + B[0][0] + B[0][3];
      v->y = pk[0][0][i * 3 + 1] * S[0][1] + pk[0][1][i * 3 + 1] * S[0][4] + m->points[i].y + B[0][1] + B[0][4];
      v->z = pk[0][0][i * 3 + 2] * S[0][2] + pk[0][1][i * 3 + 2] * S[0][5] + m->points[i].z + B[0][2] + B[0][5];
      v->nx = D3ANIM_N(nm[0][0], nm[0][1], i * 3, w[0][0], w[0][1]);
      v->ny = D3ANIM_N(nm[0][0], nm[0][1], i * 3 + 1, w[0][0], w[0][1]);
      v->nz = D3ANIM_N(nm[0][0], nm[0][1], i * 3 + 2, w[0][0], w[0][1]);
      v++;
    }
    for (i = 0; i < s->nkeys; i++) {
      D3ANIMVERT *first = v;
      v->x = pk[0][0][i * 3] * S[0][0] + pk[0][1][i * 3] * S[0][3] + pk[1][0][i * 3] * S[1][0] +
             pk[1][1][i * 3] * S[1][3] + pk[2][0][i * 3] * S[2][0] + pk[2][1][i * 3] * S[2][3] + m->points[i].x +
             B[0][0] + B[0][3] + B[1][0] + B[1][3] + B[2][0] + B[2][3];
      v->y = pk[0][0][i * 3 + 1] * S[0][1] + pk[0][1][i * 3 + 1] * S[0][4] + pk[1][0][i * 3 + 1] * S[1][1] +
             pk[1][1][i * 3 + 1] * S[1][4] + pk[2][0][i * 3 + 1] * S[2][1] + pk[2][1][i * 3 + 1] * S[2][4] +
             m->points[i].y + B[0][1] + B[0][4] + B[1][1] + B[1][4] + B[2][1] + B[2][4];
      v->z = pk[0][0][i * 3 + 2] * S[0][2] + pk[0][1][i * 3 + 2] * S[0][5] + pk[1][0][i * 3 + 2] * S[1][2] +
             pk[1][1][i * 3 + 2] * S[1][5] + pk[2][0][i * 3 + 2] * S[2][2] + pk[2][1][i * 3 + 2] * S[2][5] +
             m->points[i].z + B[0][2] + B[0][5] + B[1][2] + B[1][5] + B[2][2] + B[2][5];
      v->nx = (nm[0][0][i * 3] - 128.0f) * w[0][0] + (nm[0][1][i * 3] - 128.0f) * w[0][1];
      v->nx /= 127.5f;
      v->ny = (nm[0][0][i * 3 + 1] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 1] - 128.0f) * w[0][1];
      v->ny /= 127.5f;
      v->nz = (nm[0][0][i * 3 + 2] - 128.0f) * w[0][0] + (nm[0][1][i * 3 + 2] - 128.0f) * w[0][1];
      v->nz /= 127.5f;
      if (repeat[i] > 0) {
        v->u = uv[0];
        v->v = uv[1];
        uv += 2;
      }
      v++;
      for (j = 1; j < repeat[i]; v++, uv += 2, j++) {
        v->x = first->x;
        v->y = first->y;
        v->z = first->z;
        v->nx = first->nx;
        v->ny = first->ny;
        v->nz = first->nz;
        v->u = uv[0];
        v->v = uv[1];
      }
    }
  }
}
/* tl:0x42fe50, the D3DX mesh a surf is drawn with (d3_DrawObject, d3_MirDrawObject, d3s_Project): its stock
   object's dxMesh, or for a surf with a running vertex animation the stock object's animMesh (made here once,
   d3anim_CreateAnimMesh) with the animated points written into it (d3anim_WriteVerts). radius (if given) gets the
   largest frame radius of the running slots, 0 without.
   mesh = 0 and one final return: the 0 in eax for the radius and the result (tl:0x42fe56). Draft (70 bytes): the
   image's 0 exit joins the animated mesh's return (tl:0x42ff09) and the stock mesh's return is a tail of its own,
   ours joins the stock mesh's; the animMesh loads into eax then esi. Tried: early returns (152), the stock mesh
   returned in the block (152 / 212), the tests merged into one `!active || !(mesh = ..)` return (166), the anim
   mesh in a second local, `*(int *)radius = 0`. Round 15: the image's joins come with one `return
   s->mesh->dxMesh` after the active block and the anim block leaving by `goto` to the final `return mesh` (84:
   joins as the image, but mesh, 0 included, sits in esi throughout; the image keeps it in eax and copies to esi,
   tl:0x42fed5); a second local for the calls coalesces with it (84) or brings back ours (70); the anim block
   returning itself, `return 0`, mesh = 0 set late or in an else, or one negated test: 152..215 (the 0 becomes an
   immediate and gets its own epilogue). */
ID3DXMesh *d3anim_GetMesh(D3SURF *s, float *radius) {
  ID3DXMesh *mesh = 0;
  D3BGF *m;
  void *vb;

  if (radius)
    *radius = 0;
  if (s && s->mesh) {
    if (s->active) {
      if (s->mesh->dxMesh && (s->mesh->tlflags & 2) && !s->mesh->animMesh)
        s->mesh->animMesh = d3anim_CreateAnimMesh(s->mesh);
      if (s->active) {
        m = s->mesh;
        if ((mesh = m->animMesh) != 0) {
          if (mesh->lpVtbl->LockVertexBuffer(mesh, D3DLOCK_DISCARD, (BYTE **)&vb) >= 0) {
            d3anim_WriteVerts(s, m->repeat, vb, radius);
            mesh->lpVtbl->UnlockVertexBuffer(mesh);
          }
          return mesh;
        }
      }
    }
    mesh = s->mesh->dxMesh;
  }
  return mesh;
}
/* tl:0x42ff20, sets the slot's current frame (clamped to the last frame) and the sub-frame 0 or the frame's
   end, computes the next frame and marks the object for an update. */

void d3anim_SetFrame(D3OBJECT *obj, D3ANIMSLOT *s, int frame) {
  D3ANIMDATA *data;

  if (s && (data = s->data)) {
    if (frame >= data->last)
      frame = data->last - 1;
    if (frame < 0)
      frame = data->last - 1;
    if (frame + 1 >= data->last)
      s->subFrame = data->frames[frame].count - 1;
    else
      s->subFrame = 0;
    s->frame = frame;
    s->nextFrame = d3anim_NextFrame(s->flags, frame, data->first, data->last,
                                    data->nframes);
    d3_UpdateObject(obj, 1);
  }
}
