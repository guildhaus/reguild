/* d3_engine.c (GildeGold_TL.exe) -- the TL's d3_engine: src/d3_engine.c with the TL's versions of the functions the
   Direct3D 8 build changed (D:\develop\Units\d3\d3_engine.c; tl:0x430ae0..0x4342a0, between d3_scene and d3_event).
   The exe compiles src/d3_engine.c, which describes the file; a function here that carries no tl: address is still the
   exe's text, to be matched. Changed for the TL: see each function's tl: comment. */
/* d3_engine.c -- original path D:\develop\Units\d3\d3_engine.c (assert ref 0x43a939)
   0x438c30..0x43e6b0: its .data starts at 0x5fb5b0 (d3_DefaultScene) right after d3_d3d.c's strings and
   holds the d3_engine.c path, and the first functions (0x438c30..) use d3_DefaultScene; its strings end with
   "_S" / "_1" / "_0" (0x5fb7fc); the event functions after it are d3_event.c's. Functions are kept in their
   original order. Names are ours.
   Open: d3_engine functions are still declared in other units' headers (d3.h, rd.h, ch.h, cm.h,
   d3_interface.h, d3_int_io.h; K&R aliases in f3init.c); their callers must include d3_engine.h first.
   Open: d3_CloneObject (and d3_mir.c's d3_MirDrawObject) flip with TU-global changes - definitions added
   above them, declarations added to or removed from d3_engine.h / d3.h - so header moves need both rechecked.
   unit of rea 8cef7d5b (src/game/d3_engine.c); boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>
#include "d8_vesa.h"
/* d3_fl.c defines these with char / unsigned int parameters; the 0x43c4e0 caller pushes ints. */
#define d3fl_SetMips d3fl_SetMips
#define d3fl_SetDetail d3fl_SetDetail
/* d3_engine.h and d3_fl.h declare the exe's d3fl_Init (4 parameters); the TL's: below */
#define d3fl_Init d3fl_Init_exe
/* d3.h declares d3_ForEachObject as void; it returns a char. */
#define d3_ForEachObject d3_ForEachObject_void
/* and d3_UpdateObject's second parameter as int; it is a byte. */
#define d3_UpdateObject d3_UpdateObject_int
/* and d3_UpdateWorldMatrix's third parameter as int; it is a char. */
#define d3_UpdateWorldMatrix d3_UpdateWorldMatrix_int
/* and d3_BeginScene / d3_SetBlendState with the exe's parameters (the TL's: below) */
#define d3_BeginScene d3_BeginScene_int
#define d3_SetBlendState d3_SetBlendState_int
#include "d3.h"
#undef d3_ForEachObject
#undef d3_UpdateObject
#undef d3_UpdateWorldMatrix
#undef d3_BeginScene
#undef d3_SetBlendState
#include "d3_sky.h"
#include "d3_vec.h"
#include "d3_engine.h"
extern unsigned char
    d3_NoTextures; /* 0x63345d, defined below; ecmd.c declares it int (it stores a dword) */
#include "d3_anim.h"
/* d3_mir.h types d3_MirDrawObject / d3_MirBeginFrame with D3MIRROR *; d3_engine.h keeps the D3OBJECT * views. */
#define d3_MirDrawObject d3_Unk4550e0_mirview
#define d3_MirBeginFrame d3_Unk4554b0_mirview
#include "d3_mir.h"
#undef d3_MirDrawObject
#undef d3_MirBeginFrame
#include "d3_light.h"
#include "data_views.h"
#include "d3_d3d.h"
#include "d3_fl.h"
#undef d3fl_Init
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_io_a.h"
#include "d3_io_t.h"
#include "d3_par.h"
#include "d3_sm.h"
#include "d3_snd.h"
#include "d3_tools.h"
#include "d3s.h"
#include "f3gm.h"
#include "f3init.h"
#include "mem.h"
#include "tb.h"
#include "ts_texture.h"
#include "d3_pose.h"
#include "d3_vtx.h"
#include "poker.h"
#include "ch.h"
#include "bio.h"
/* clang-format off */
void dd_Clear(D3RECT *rect, unsigned char r, unsigned char g, unsigned char b);  /* 0x41e100, @original: dd_vesa.c defines it with (RECT *, int r, int g, int b) and this unit does not include dd_vesa.h; it passes the fog colour's bytes unwidened (mov cl,al / mov al,ah / mov dl,[..]; push) and its D3RECT viewport */
/* clang-format on */
/* The stock list head lives inside its 0xfc2e00 head sentinel (the original's +0x1fc relationship). As a
   separate COMMON pointer the linker would not keep it adjacent, so the loader would link the first object
   into one address while the readers start from another. */
void d3fl_FreeMap(struct D3FLMAP *map); /* 0x43ff90, d3_fl.c */
/* tl: the frame's draw records (pool_Alloc(&d3_RenderPool, 0x2c, 0x10)): d3_DrawObject (tl:0x431830) and the mirror
   pass d3_MirDrawObject (tl:0x447830, its own copy) keep each translucent subset of a mesh here, d3_Render draws them
   after all objects (tl:0x433d02), group by group (one per record: next is always 0 as both fill it), each group with
   its own world transform and lights. The fields' places are the image's; the names are ours. */
typedef struct D3RENDERREC {
  D3OBJECT *obj;             /* 0x00, its info's pts rank the lights */
  D3MATRIX *matrix;          /* 0x04, the world transform: the mesh's camera matrix (the mirror's: tl:0x15fc) */
  ID3DXMesh *mesh;           /* 0x08 */
  TSTEXTURE *tex;            /* 0x0c */
  float radius;              /* 0x10, d3_LightSetup's */
  float scale;               /* 0x14 */
  unsigned int subset;       /* 0x18, the subset; bit 31 a mirror image (the mirror's light matrices), bit 27 the
                                other winding (D3DCULL_CW) */
  D3TEXFLAGS flags;          /* 0x1c, the texture's (the surf's for an alpha alias) */
  DWORD color;               /* 0x20, the texture's colour key and the surf's colour */
  struct D3RENDERREC *next;  /* 0x24, the group's next record */
  struct D3RENDERREC *nextGroup; /* 0x28 */
} D3RENDERREC;
/* the TL's other units (their prototypes on the exe's headers differ or are not there) */
void d3_BeginScene(unsigned char fog, DWORD fogcol, unsigned char zbuffer); /* tl:0x430660, d3_scene */
void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided); /* tl:0x4307d0, d3_scene */
void d3_LightCollect(D3OBJECT *camera, unsigned char types); /* tl:0x446890, d3_light */
void d3_LightSetup(float r, float scale, D3VECTOR4 *pts, D3MATRIX *posm, D3MATRIX *dirm); /* tl:0x446a70 */
extern D3OBJECT *d3l_Visible;                     /* tl:0x661a0c, d3_light */
ID3DXMesh *d3anim_GetMesh(D3SURF *s, float *radius); /* tl:0x42fe50, d3_anim */
void d3fl_Init(char mips, char shift);           /* tl:0x434990, d3_fl */
int d3fl_Prepare(struct D3FLMAP *map);            /* tl:0x439a10, d3_fl */
void d3fl_DrawTiles(struct D3FLMAP *map);         /* tl:0x439dc0, d3_fl */
void d3fl_DrawWaters(struct D3FLMAP *map, char water); /* tl:0x439930, d3_fl */
void d3s_UpdateShadows(void);                     /* tl:0x44c610, d3s */
void d3s_DrawShadows(D3OBJECT *camera);           /* tl:0x44e3b0, d3s */
void d3_MirRender(D3OBJECT *obj);                 /* tl:0x4476a0, d3_mir */
extern D3MATRIX d3_MirPosMatrix;                  /* tl:0xfe6100, d3_mir */
extern D3MATRIX d3_MirDirMatrix;                  /* tl:0xfe60c0, d3_mir */
void par_DrawAll(void);                           /* tl:0x448470, d3_par */
int pool_Clear(MPOOL **pool);                     /* tl:0x41bf30, mem */
extern MPOOL *d3_RenderPool;                      /* tl:0x661384, below */
extern D3RENDERREC *d3_RenderList;                /* tl:0x661388, below */
extern unsigned char d3d_TwoSided;                /* tl:0x66131e, d3_d3d */
extern D3DXMATRIX d3d_Projection;                 /* tl:0xff7b00, d3_d3d */
/* 0x438c30, the next sibling that starts a new group (state bit 0), for top-level objects. */
D3OBJECT *d3_NextGroup(D3OBJECT *obj) {
  D3OBJECT *parent = obj->parent;

  obj = obj->next;
  if (!parent)
    while (obj && !(obj->state & 1))
      obj = obj->next;
  return obj;
}
/* 0x438c60, whether an object type is selected by a d3_ForEachObject mask. */

char d3_TypeInMask(int type, unsigned int mask) {
  switch (type) {
  case 0:
    return (mask & 0x20) == 0x20;
  case 3:
    return (mask & 0x01) == 0x01;
  case 4:
    return (mask & 0x40) == 0x40;
  case 1:
    return (mask & 0x80) == 0x80;
  case 2:
    return (mask & 0x100) == 0x100;
  case 5:
    return (mask & 0x02) == 0x02;
  case 6:
    return (mask & 0x04) == 0x04;
  case 7:
    return (mask & 0x08) == 0x08;
  case 8:
    return (mask & 0x10) == 0x10;
  }
  return 0;
}
/* 0x438d40, calls cb for every object of the masked types below obj (all top-level objects of the
   scene if obj is 0). 0x200 in mask: obj only, not its siblings. cb returns 0 to stop, < 0 to skip
   the children. */

char d3_ForEachObject(D3SCENE *scene, D3OBJECT *obj, unsigned int mask,
                      D3OBJECTCB cb, void *ctx) {
  D3SCENE *s = scene;
  D3OBJECT *p;
  char r;

  if (!mask)
    return 0;
  if (obj) {
    do {
      r = 1;
      if (d3_TypeInMask(obj->type, mask) && !(r = cb(obj, ctx)))
        return 0;
      if (obj->child && !(r & 0x80))
        r = d3_ForEachObject(scene, obj->child, mask & ~0x200, cb, ctx);
      if (!r)
        return 0;
      if (mask & 0x200)
        return 1;
      obj = obj->next;
      if (!obj)
        return 1;
    } while (!(obj->state & 1));
    return 1;
  }
  if (scene == d3_DefaultScene) {
    s->first = d3_TopFirst;
    s->last = d3_TopLast;
    s->parHead = d3_ParHead;
    s->parTail = d3_ParTail;
  }
  for (p = s->first; p && p != &d3engine_ObjEnd; p = p->next)
    if (!d3_ForEachObject(scene, p, mask, cb, ctx))
      return 0;
  return 1;
}
/* 0x438e60, the same without a context and without stopping. */

char d3_ForEachObject2(D3SCENE *scene, D3OBJECT *obj, unsigned int mask,
                       void (*cb)(D3OBJECT *obj)) {
  D3SCENE *s = scene;
  D3OBJECT *p;

  if (!mask)
    return 0;
  if (obj) {
    do {
      if (d3_TypeInMask(obj->type, mask))
        cb(obj);
      if (obj->child)
        d3_ForEachObject2(scene, obj->child, mask & ~0x200, cb);
      if (mask & 0x200)
        break;
      obj = obj->next;
      if (!obj)
        break;
    } while (!(obj->state & 1));
  } else {
    if (scene == d3_DefaultScene) {
      s->first = d3_TopFirst;
      s->last = d3_TopLast;
      s->parHead = d3_ParHead;
      s->parTail = d3_ParTail;
    }
    for (p = s->first; p && p != &d3engine_ObjEnd; p = p->next)
      d3_ForEachObject2(scene, p, mask, cb);
  }
  return 1;
}

/* 0x438f60, projects the visible vertices of a mesh to the screen, sets fog and flat colors, and
culls back faces. */
void d3_ProjectMesh(D3OBJECT *obj) {
  unsigned int n = obj->info->nkeys;
  unsigned int i;
  D3VERTEX *v;
  D3TRI *t;
  D3VERTEX *v0, *v1, *v2;
  float rhw;
  unsigned long col;

  if (d3_Hardware) {
    if (d3_FogOn) {
      for (i = 0, v = obj->info->keys; i < n; i++, v++) {
        if (v->flags & 0x80) {
          rhw = 1.0f / v->z;
          v->sx = d3_ScaleXVal * v->x * rhw + d3_XCenter;
          v->sy = d3e_ScaleY * v->y * rhw + d3_flCentreY;
          v->color = v->specular;
          v->rhw = rhw;
          d3_Dist2 = (double)v->x * v->x + v->y * v->y + (double)v->z * v->z;
          v->fog = (unsigned char)(d3_Dist2 > d3e_FogBegin2
                                       ? 255.0 - min(255.0, (sqrt(d3_Dist2) -
                                                             d3_FogBegin_val) *
                                                                d3_FogFactor)
                                       : 255.0);
        }
      }
    } else {
      for (i = 0, v = obj->info->keys; i < n; i++, v++) {
        if (v->flags & 0x80) {
          rhw = 1.0f / v->z;
          v->sx = d3_ScaleXVal * v->x * rhw + d3_XCenter;
          v->sy = d3e_ScaleY * v->y * rhw + d3_flCentreY;
          v->color = v->specular;
          v->rhw = rhw;
        }
      }
    }
    if (obj->type >= 5) {
      if (obj->type == 8)
        col = 0x1f1fff;
      else
        col = D3DCOLOR_XRGB((unsigned char)obj->lightColor.x,
                       (unsigned char)obj->lightColor.y,
                       (unsigned char)obj->lightColor.z);
      for (i = 0, v = obj->info->keys; i < n; i++, v++)
        v->color = col;
    }
  } else {
    for (i = 0, v = obj->info->keys; i < n; i++, v++) {
      if (v->flags & 0x80) {
        rhw = 1.0f / v->z;
        v->c.r = v->s.r >> 2;
        v->sx = d3_ScaleXVal * v->x * rhw + d3_XCenter;
        v->sy = d3e_ScaleY * v->y * rhw + d3_flCentreY;
        v->rhw = rhw;
      }
    }
  }
  n = obj->info->ntris;
  for (i = 0, t = obj->info->tris; i < n; i++, t++) {
    if (t->flags & 0x80) {
      v0 = t->v[0];
      v1 = t->v[1];
      v2 = t->v[2];
      if (t->flags & 0x10)
        t->flags |= 0x40;
      else if (((double)v0->sx - v1->sx) * ((double)v0->sy - v2->sy) <
                   (v0->sx - v2->sx) * (v0->sy - v1->sy) &&
               !(t->drawFlags & 4))
        t->flags &= 0x7f;
    }
  }
}
/* 0x4391d0, sets up the view frustum planes (d3_Planes), the corner directions (d3engine_Frustum) and the
   plane lists of the 64 clip codes (d3engine_ClipInfo_tbl).
   */

void d3_SetupFrustum(void) { /* tl:0x430e10: no clip code table (the TL clips through the device) */
  D3MATRIX m;
  D3VECTOR rot;
  float a, b, na, nb;
  double ta, tb, s, c;

  /* */
  d3_Planes[0].y = 0.0f;
  d3_Planes[0].w = -1e-7f;
  d3_Planes[1].y = 0.0f;
  d3_Planes[1].w = 1e-7f;
  d3_Planes[2].x = 0.0f;
  d3_Planes[2].w = 1e-7f;
  d3_Planes[3].x = 0.0f;
  d3_Planes[3].w = -1e-7f;
  rot.z = 0.0f;
  d3_FovX_apu7 = a = (float)(ta = atan2(d3_WHalf, d3_ScaleXVal));
  /* @original: the casts stand in parentheses, ((float)c): each keeps its own x87 copy (fld st(0) / fstp
     for the cosines) and schedules the integer store of [3].z ahead of the fchs behind it */
  s = sin(ta);
  c = cos(ta);
  d3_Planes[0].x = ((float)c);
  d3_Planes[0].z = s;
  d3_Planes[1].x = -c;
  tb = atan2(d3_HalfH_val, -d3e_ScaleY);
  d3_Planes[1].z = s;
  d3e_FovYVar = b = (float)tb;
  s = sin(tb);
  c = cos(tb);
  d3_Planes[2].y = ((float)c);
  d3_Planes[2].z = s;
  d3_Planes[3].y = -c;
  d3_Planes[3].z = s;
  nb = ((float)-tb);
  rot.x = nb;
  rot.y = na = -ta;
  d3_MatFromAngles(&rot, &m);
  d3engine_Frustum[0].x = 0.0f * m._11 + 0.0f * m._21 + m._31;
  d3engine_Frustum[0].y = 0.0f * m._12 + 0.0f * m._22 + m._32;
  d3engine_Frustum[0].z = 0.0f * m._13 + 0.0f * m._23 + m._33;
  rot.x = nb;
  rot.y = a;
  rot.z = 0.0f;
  d3_MatFromAngles(&rot, &m);
  d3engine_Frustum[1].x = 0.0f * m._11 + 0.0f * m._21 + m._31;
  d3engine_Frustum[1].y = 0.0f * m._12 + 0.0f * m._22 + m._32;
  d3engine_Frustum[1].z = 0.0f * m._13 + 0.0f * m._23 + m._33;
  rot.x = b;
  rot.y = na;
  rot.z = 0.0f;
  d3_MatFromAngles(&rot, &m);
  d3engine_Frustum[2].x = 0.0f * m._11 + 0.0f * m._21 + m._31;
  d3engine_Frustum[2].y = 0.0f * m._12 + 0.0f * m._22 + m._32;
  d3engine_Frustum[2].z = 0.0f * m._13 + 0.0f * m._23 + m._33;
  rot.x = b;
  rot.y = a;
  rot.z = 0.0f;
  d3_MatFromAngles(&rot, &m);
  d3engine_Frustum[3].x = 0.0f * m._11 + 0.0f * m._21 + m._31;
  d3engine_Frustum[3].y = 0.0f * m._12 + 0.0f * m._22 + m._32;
  d3engine_Frustum[3].z = 0.0f * m._13 + 0.0f * m._23 + m._33;
  d3engine_Frustum[4].x = 0.0f;
  d3engine_Frustum[4].y = 0.0f;
  d3engine_Frustum[4].z = 1.0f;
  d3_Planes[4].x = 0.0f;
  d3_Planes[4].y = 0.0f;
  d3_Planes[4].z = 1.0f;
  d3_Planes[4].w = d3_fZNear;
  d3_Planes[5].x = 0.0f;
  d3_Planes[5].y = 0.0f;
  d3_Planes[5].z = -1.0f;
  d3_Planes[5].w = ((float)-d3_flFarZ);
}
/* 0x439650, clips the 8 corners of a box (camera space) against the view frustum; returns the
   combined clip code and the box's z range. */

unsigned char d3_ClipBox(void *box, float *zmin, float *zmax) {
  D3CLIP any, all, c;
  D3VERTEX *v;
  float mn, mx;
  int i;

  any.raw = 0;
  all.raw = 0x3f;
  for (i = 0, v = box; i < 8; i++, v++) {
    c.raw = 0;
    c.left =
        d3_Planes[0].x * v->x + d3_Planes[0].y * v->y + d3_Planes[0].z * v->z <
        d3_Planes[0].w;
    c.right =
        d3_Planes[1].x * v->x + d3_Planes[1].y * v->y + d3_Planes[1].z * v->z <
        d3_Planes[1].w;
    c.top =
        d3_Planes[2].x * v->x + d3_Planes[2].y * v->y + d3_Planes[2].z * v->z <
        d3_Planes[2].w;
    c.bottom =
        d3_Planes[3].x * v->x + d3_Planes[3].y * v->y + d3_Planes[3].z * v->z <
        d3_Planes[3].w;
    c.znear = v->z < d3_fZNear;
    c.zfar = v->z > d3_flFarZ;
    any.raw |= c.raw;
    all.raw &= c.raw;
  }
  any.out = all.raw != 0;
  if (!any.out) {
    mx = -1e10f;
    mn = 1e10f;
    for (i = 0, v = box; i < 8; i++, v++) {
      mn = min(mn, v->z);
      mx = max(mx, v->z);
    }
    if (zmin) {
      *zmin = mn;
      d3_MinZ_val = min(d3_MinZ_val, mn);
    }
    if (zmax) {
      *zmax = mx;
      d3_fZMax = max(d3_fZMax, mx);
    }
  }
  return any.raw;
}
/* 0x439870, updates the object's world matrix (mesh->worldMatrix) and its matrix relative to the
   camera (mesh->cameraMatrix) unless they are current. */

void d3_UpdateWorldMatrix(D3OBJECT *obj, D3OBJECT *camera, char force) {
  D3MATRIX m;

  if (!(obj->stateFlags & D3OF_WORLDCURRENT) || force) {
    d3_WorldMatrix(obj, 0, 0, &obj->material->worldMatrix);
    obj->stateFlags |= D3OF_WORLDCURRENT;
  }
  if (!(obj->D3OF_CAMCURRENT_B & D3OF_CAMCURRENT) || force || obj->material->camera != camera) {
    if (camera && !(obj->state & D3OF_NOCAMERA)) {
      D3E_COPY3(&m, &obj->material->worldMatrix, 0x40);
      m._41 -= camera->pos.x;
      m._42 -= camera->pos.y;
      m._43 -= camera->pos.z;
      m._41 -= camera->posOffset.x;
      m._42 -= camera->posOffset.y;
      m._43 -= camera->posOffset.z;
      d3_MatMul43(&m, &camera->matrix, &obj->material->cameraMatrix);
    } else
      D3E_COPY3(&obj->material->cameraMatrix, &obj->material->worldMatrix,
                0x40);
    obj->material->camera = camera;
    obj->D3OF_CAMCURRENT_B |= D3OF_CAMCURRENT;
  }
}
/* tl:0x4314c0 (0x4399e0), the object's clip code: clips its bounding box (the stock object's GetBox, put into camera
   space by m) against the view frustum (0x40 = outside) and stores the box's z range in the mesh (zMin / zMax). The
   TL's takes the matrix: its callers update the world matrix themselves (d3_DrawObjectCB, the mirror pass
   d3_MirDrawObject with its reflected matrix). The bit it tests is objectFlags 0x10 (the exe tests its shadowFake
   bit here). */

unsigned char d3_ClipObject(D3OBJECT *obj, D3SURF *info, D3MATRIX *m) {
  D3CLIP clip;
  void *box;

  if (obj->objectFlags & D3OF_MIRRORED) {
    clip.raw &= ~0x40;
    clip.raw |= 0x3f;
    return clip.raw;
  }
  box = 0;
  if (info && info->mesh)
    box = info->mesh->GetBox(obj, info, m);
  if (!box) {
    clip.raw |= 0x40;
    return clip.raw;
  }
  return d3_ClipBox(box, &obj->material->zMin, &obj->material->zMax);
}
/* 0x439a60, clips the vertices of a mesh against the planes selected in mask and marks the triangles
   (and their vertices) that are not completely outside one plane as visible. */

void d3_ClipMesh(D3CLIP mask, D3VERTEX *v, int nverts, D3TRI *t, int ntris) {
  D3CLIP *c;
  D3VERTEX *v0, *v1, *v2;
  int i;

  for (i = 0; i < nverts; i++) {
    c = &v[i].clip;
    c->raw = 0;
    if (mask.left)
      c->left =
          d3_Planes[0].x * v[i].x + d3_Planes[0].z * v[i].z < d3_Planes[0].w;
    if (mask.right)
      c->right =
          d3_Planes[1].x * v[i].x + d3_Planes[1].z * v[i].z < d3_Planes[1].w;
    if (mask.top)
      c->top =
          d3_Planes[2].z * v[i].z + d3_Planes[2].y * v[i].y < d3_Planes[2].w;
    if (mask.bottom)
      c->bottom =
          d3_Planes[3].z * v[i].z + d3_Planes[3].y * v[i].y < d3_Planes[3].w;
    if (mask.znear)
      c->znear = v[i].z < d3_fZNear;
    if (mask.zfar)
      c->zfar = v[i].z > d3_flFarZ;
  }
  for (i = 0; i < ntris; i++) {
    t[i].flags = 0;
    if (t[i].v[0] && !(t[i].drawFlags & 2)) {
      v0 = t[i].v[0];
      v1 = t[i].v[1];
      v2 = t[i].v[2];
      if (!((unsigned char)v0->flags & (unsigned char)v1->flags &
            (unsigned char)v2->flags & 0x3f)) {
        t[i].flags = ((unsigned char)v0->flags | (unsigned char)v1->flags |
                      (unsigned char)v2->flags) &
                         0x3f |
                     0x80;
        v0->rawFlags |= 0x80;
        v1->rawFlags |= 0x80;
        v2->rawFlags |= 0x80;
      }
    }
  }
}

__inline void d3_FtoI2(float f, int *dst){
    /* clang-format off */
    __asm fld f
    __asm mov edx, dst
    __asm fistp dword ptr [edx]
    /* clang-format on */
}

/* 0x439c90, clips the polygon in d3_ClipLstArr[0] (d3_ClipIn vertices) at the planes of info
(Sutherland-Hodgman); returns the vertex list of the result, d3_ClipOut vertices. */
D3VERTEX **d3_ClipPoly(D3CLIPINFO *info) {
  D3VERTEX **in, **out;
  D3VERTEX *a, *b;
  D3VERTEX *pool;
  D3VECTOR4 *p;
  unsigned int i, j;
  int ins, ins1;
  float d0, d1, t;
  D3VECTOR4 d;
  float df;
  int c;

  d3_ClipOut = 0;
  if (!((int)info->plane | info->n | (int)info))
    return 0;
  pool = d3_aClipPool;
  for (j = 0; j < info->n; j++) {
    d3_ClipOut = 0;
    p = &info->plane[j];
    in = d3_ClipLstArr[j & 1];
    a = in[0];
    d0 = a->z * p->z + a->y * p->y + a->x * p->x;
    in[d3_ClipIn] = a;
    out = d3_ClipLstArr[(j - 1) & 1];
    ins = 1;
    if (!(d0 >= p->w))
      ins = 0;
    for (i = 0; i < d3_ClipIn; i++, in++) {
      a = in[0];
      b = in[1];
      d1 = (b->x * p->x) + b->y * p->y + b->z * p->z;
      ins1 = d1 >= p->w;
      if (ins) {
        *out++ = a;
        d3_ClipOut++;
      }
      if (ins != ins1) {
        t = (p->w - d0) / (d1 - d0);
        d.x = b->x - a->x;
        d.y = b->y - a->y;
        d.z = b->z - a->z;
        d.w = b->u - a->u;
        pool->x = (d.x * t) + a->x;
        pool->y = (d.y * t) + a->y;
        pool->z = (d.z * t) + a->z;
        pool->u = (d.w * t) + a->u;
        pool->v = ((b->v - a->v) * t) + a->v;
        d.x = (float)(b->col[0] - a->col[0]);
        d.y = (float)(b->col[1] - a->col[1]);
        d.z = (float)(b->col[2] - a->col[2]);
        d.w = (float)(b->col[3] - a->col[3]);
        df = (float)(b->fog - a->fog);
        d3_FtoI2(d.x * t + a->col[0], &c);
        pool->col[0] = (unsigned char)c;
        d3_FtoI2(d.y * t + a->col[1], &c);
        pool->col[1] = (unsigned char)c;
        d3_FtoI2(d.z * t + a->col[2], &c);
        pool->col[2] = (unsigned char)c;
        d3_FtoI2(d.w * t + a->col[3], &c);
        pool->col[3] = (unsigned char)c;
        d3_FtoI2(df * t + a->fog, &c);
        pool->fog = (unsigned char)c;
        *out++ = pool;
        d3_ClipOut++;
        pool++;
      }
      ins = ins1;
      d0 = d1;
    }
    d3_ClipIn = d3_ClipOut;
  }
  return d3_ClipLstArr[j & 1];
}
/* 0x43a000, the surface (level of detail) to draw: from the distance to the camera, or fixed by
   flags bits 4-5. */

D3SURF *d3_SelectSurf(D3OBJECT *obj) {
  D3SURF *s = 0;
  D3MESH *m = obj->material;
  D3VECTOR4 d;
  float f, fn;
  int n, lod;

  if (m && m->nsurf > 0) {
    if (m->nsurf == 1) /* tl:0x431557: one surf needs no distance */
      s = &m->surf[0];
    else if (!(obj->flags & D3OF_LOD) && d3_pCamera) {
      d.x = obj->pos.x;
      d.y = obj->pos.y;
      d.z = obj->pos.z;
      d.x -= d3_pCamera->pos.x;
      d.y -= d3_pCamera->pos.y;
      d.z -= d3_pCamera->pos.z;
      n = obj->material->nsurf;
      fn = (float)n;
      f = ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) * fn) * d3_flInvFarZ;
      if ((int)f >= n)
        f = fn - 1.0f;
      else if (f < 0.0f)
        f = 0.0f;
      s = &m->surf[(int)f];
    } else {
      lod = ((obj->flags & D3OF_LOD) >> D3OF_LOD_SH) - 1;
      s = &m->surf[max(0, min(m->nsurf - 1, lod))];
    }
    if (!s->nkeys || !s->ntris)
      s = 0;
    else if (s != obj->info) /* tl: no lights-changed flag */
      obj->state |= D3OF_RECLIP;
  }
  return s;
}
/* tl:0x4316a0 (0x43a160), d3_ForEachObject callback of d3_LightCollect (d3_LightCollectCB): counts the object, picks
   its surf (d3_SelectSurf), takes over its dirty bit and, when it changed or must be clipped anew, updates its
   matrices, clips its box (d3_ClipObject) and keeps the box's corners and centre in the surf for the lights. A mesh
   already clipped this frame counts as culled. Returns the mesh's clip code (0x40 culled). The TL draws nothing
   here: d3_DrawObject draws the visible ones. The centre's zeros are stored from the register that holds 0
   (tl:0x43177d, as int stores; float stores of 0 take an immediate). Open (draft): the image pushes ebp after the
   surf test (tl:0x4316e0), ours at the entry (tried: m in the block, its assignment moved, declaration orders). */

char d3_DrawObjectCB(D3OBJECT *obj) {
  D3SURF *s;
  D3MESH *m;
  D3CLIP clip;
  unsigned char dirty;
  int i;

  clip.out = 1;
  d3_ObjectsTested++;
  s = d3_SelectSurf(obj);
  if (s) {
    m = obj->material;
    d3_TriCnt_val += s->ntris;
    d3_VertexCount += s->nkeys;
    obj->info = s;
    dirty = obj->bits.dirty;
    obj->bits.drawDirty = dirty;
    obj->bits.dirty = 0;
    if (m->frameStamp == d3_FrameCount) {
      m->flags |= 0x40;
      return m->flags;
    }
    if (dirty || obj->bits.reclip) {
      d3_UpdateWorldMatrix(obj, d3_pCamera, 0);
      m->flags = d3_ClipObject(obj, s, &obj->material->cameraMatrix);
      *(int *)&s->pts[8].x = 0;
      *(int *)&s->pts[8].y = 0;
      *(int *)&s->pts[8].z = 0;
      for (i = 0; i < 8; i++) {
        s->pts[i].x = s->box[i].x;
        s->pts[i].y = s->box[i].y;
        s->pts[i].z = s->box[i].z;
        s->pts[8].x += s->pts[i].x;
        s->pts[8].y += s->pts[i].y;
        s->pts[8].z += s->pts[i].z;
      }
      s->pts[8].x *= 0.125f;
      s->pts[8].y *= 0.125f;
      s->pts[8].z *= 0.125f;
    }
    return m->flags;
  }
  return clip.raw;
}
/* tl:0x431830, draws a visible mesh (d3_Render's pass over d3l_Visible): its D3DX mesh (d3anim_GetMesh, the
   animated copy where it has one) subset by subset with the surf's textures. An opaque texture of the stock mesh
   itself is drawn at once (the lights set up for the box once, the world transform the camera matrix); any other
   subset becomes a draw record, drawn after all objects by d3_Render. Marks the object as the frame's mirror when
   its stock object is a mirror. Counts the points and triangles. Returns 1. Names are ours. Open (draft, 6 bytes):
   the image keeps s->mesh in eax and obj->material in edx from tl:0x431899 and so reads s->mesh once for the loop;
   ours swaps the two and reloads it (tried: the radius / scale statements swapped, a mesh or material local, the
   loop's start, declaration orders). */

char d3_DrawObject(D3OBJECT *obj, void *unused) {
  D3SURF *s = obj->info;
  ID3DXMesh *mesh;
  float r, scale;
  D3RENDERREC *rec, *prev;
  TSTEXTURE *tex;
  char lit;
  int i;

  if (s->mesh && s->mesh->dxMesh && obj->material) {
    mesh = d3anim_GetMesh(s, &r);
    prev = 0;
    lit = 0;
    if (s->mesh->tlflags & 4)
      d3_MirrorObject = (int)obj;
    r += s->mesh->radiusAdd;
    scale = obj->material->lightScale;
    if (obj->kind == 1)
      scale = -scale;
    for (i = 0; i < s->mesh->ntex; i++) {
      tex = s->texHandles[s->mesh->ntex + i];
      if (mesh != s->mesh->animMesh && (tex->flags.b[0] < 0xff || tex->flags.b[2] & 1)) {
        rec = pool_Alloc(&d3_RenderPool, sizeof(D3RENDERREC), 0x10);
        rec->obj = obj;
        rec->matrix = &obj->material->cameraMatrix;
        rec->mesh = mesh;
        rec->tex = tex;
        rec->radius = r;
        rec->scale = scale;
        rec->subset = i;
        rec->flags = obj->objectFlags & D3OF_ALPHAALIAS ? s->flags.f : tex->flags;
        rec->color = tex->colorkey | s->color;
        rec->next = prev;
        if (prev) {
          rec->nextGroup = prev->nextGroup;
          prev = rec;
        } else {
          rec->nextGroup = d3_RenderList;
          d3_RenderList = rec;
        }
      } else {
        if (!lit) {
          d3_LightSetup(r, scale, s->pts, 0, 0);
          d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, (D3DMATRIX *)&obj->material->cameraMatrix);
          lit = 1;
        }
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)tex->d3dtex);
        d3_SetBlendState(tex->flags.b[0], (tex->bits & 1) * 2 | (tex->flags.b[2] & 1), tex->colorkey | s->color,
                         (tex->flags.b[2] >> 1) & 1, (tex->bits >> 3) & 1);
        mesh->lpVtbl->DrawSubset(mesh, i);
      }
    }
  }
  d3_DrawnVerts_ari3 += s->nkeys;
  d3_SortCount_cnt += s->ntris;
  d3_ObjectsDrawn++;
  return 1;
}
/* 0x43a610, sets the fog range: the fog scale (255 / (end - start)), the squared start, and when the
   fog is off, shrinks the far plane to the fog end; then refreshes all objects.
   d3engine_ScreenH_val / d3_ScreenW_ey6 (0xfc2df0, 0xfc2df4) are the int screen height / width d3_SetViewport
   (0x43b950) last took (every caller passes d2_ScreenWidth, d2_ScreenHVar or d3engine_CfgInfo.w, d3engine_CfgInfo.h); they are
   stored only for its change check, so this function passes them back unchanged */

void d3_SetFogRange(float start, float end) {
  float zf;

  if (d3_FogBegin_val != start || d3_flEndFog != end) {
    d3_FogBegin_val = start;
    d3_FogFactor = 255.0f / (end - start);
    d3_flEndFog = end;
    d3e_FogBegin2 = start * start;
    if (d3_FogOn)
      zf = d3e_ZSavedFar;
    else
      zf = d3e_ZSavedFar = d3_flFarZ;
    if (end < zf)
      d3_SetViewport(d3_ViewW_afi5, d3_ViewHeight, d3_ViewX_py9, d3_ViewY_fz7, d3_fZNear, end,
                     d3_ScaleXVal, d3_ScreenW_ey6, d3engine_ScreenH_val);
    d3_UpdateAll(0);
  }
}
/* 0x43a6f0, turns the fog on (start < end: sets the range through d3_SetFogRange) or off (start >= end:
   restores the viewport when the fog was on), then stores the fog range, the on flag and the colour
   */

void d3_SetFog(float start, float end, D3COLOR color) { /* tl:0x431b70: on every device, the range as render states */
  char on;

  if (start < end) {
    on = 1;
    d3_SetFogRange(start, end);
    d3_FogBegin1 = start;
    d3_FogEnd2_ay6 = end;
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGSTART, *(DWORD *)&d3_FogBegin_val);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGEND, *(DWORD *)&d3_flEndFog);
  } else {
    on = 0;
    if (d3_FogOn)
      d3_SetViewport(d3_ViewW_afi5, d3_ViewHeight, d3_ViewX_py9, d3_ViewY_fz7, d3_fZNear,
                     d3e_ZSavedFar, d3_ScaleXVal, d3_ScreenW_ey6, d3engine_ScreenH_val);
    d3_FogBegin1 = start;
    d3_FogEnd2_ay6 = end;
  }
  d3_FogOn = on;
  d3_fog_color.c = color;
}
/* 0x43b080, software rendering: draws the sorted triangles back to front, clipping the ones that cross
   a frustum plane into fans; a triangle whose clip info is the mirror outline's (D3CLIPINFO.mirror) always
   goes through d3_ClipPoly and its winding test is flipped. */

void d3_DrawSortedSW(void) {
  int i;
  int mode;
  D3TRI *t;
  D3CLIPINFO *clip;
  float *uv;
  TSTEXTURE *tex;
  unsigned char wrap;
  D3VERTEX **v;
  unsigned int k;
  float rhw;
  D3TRI tri;
  float tuv[14];
  D3VERTEX *p;

  d3_TexSwitches_val = 0;
  dd_LockNoWait();
  for (i = d3_SortCount_cnt - 1; i >= 0; i--) {
    mode = 4;
    t = d3_SortBuffer[i].item;
    wrap = 0;
    tex = t->tex;
    clip = t->clip;
    uv = t->uv;
    if (tex) {
      if (tex->flags.b[0] - (tex->flags.b[2] & 1) <
          0xff) /* tex_Load's flags: b[0] the alpha */
        mode = 3;
      wrap = tex->wrap;
    }
    p = t->v[0];
    if (!((p->flags | t->v[1]->flags | t->v[2]->flags) & 0x3f) &&
        !clip->mirror) {
      if (wrap) {
        p = t->v[0];
        uv[0] = p->tu;
        uv[1] = p->tv;
        p = t->v[1];
        uv[2] = p->tu;
        uv[3] = p->tv;
        p = t->v[2];
        uv[4] = p->tu;
        uv[5] = p->tv;
      }
      d3_TriangleFuncs[mode](t);
    } else {
      d3_ClipLstArr[0][0] = t->v[0];
      d3_ClipLstArr[0][1] = t->v[1];
      d3_ClipLstArr[0][2] = t->v[2];
      if (wrap) {
        p = t->v[0];
        p->u = p->tu;
        p->v = p->tv;
        p = t->v[1];
        p->u = p->tu;
        p->v = p->tv;
        p = t->v[2];
        p->u = p->tu;
        p->v = p->tv;
      } else {
        p = t->v[0];
        p->u = uv[0];
        p->v = uv[1];
        p = t->v[1];
        p->u = uv[2];
        p->v = uv[3];
        p = t->v[2];
        p->u = uv[4];
        p->v = uv[5];
      }
      d3_ClipIn = 3;
      v = d3_ClipPoly(clip);
      if (d3_ClipOut >= 3) {
        d3_ClipExtraTris += d3_ClipOut - 3;
        for (k = 0; k < d3_ClipOut; k++) {
          p = v[k];
          if (!(p->flags & 0x80)) {
            rhw = 1.0f / p->z;
            p->sx = d3_ScaleXVal * rhw * p->x + d3_XCenter;
            p->sy = d3e_ScaleY * p->y * rhw + d3_flCentreY;
          }
        }
        D3_COPY(&tri, t, sizeof(tri));
        p = v[0];
        tri.v[0] = p;
        tri.uv = tuv;
        tuv[0] = p->u;
        tuv[1] = p->v;
        for (k = 0; k < d3_ClipOut - 2; k++) {
          p = v[k + 1];
          tri.v[1] = p;
          tuv[2] = p->u;
          tuv[3] = p->v;
          p = v[k + 2];
          tri.v[2] = p;
          tuv[4] = p->u;
          tuv[5] = p->v;
          d3_TriangleFuncs[mode](&tri);
        }
      }
    }
  }
  dd_Unlock();
}
/* 0x43b300, sorts the n entries of d3_SortBuffer by key (radix sort on the low two or all four bytes,
   ping-ponging through d3engine_SortTmpPtr). */

void d3_RadixSort(unsigned int n, unsigned char twobytes) {
  if (n > 1) {
    d3_RadixSrc_tz8 = d3_SortBuffer;
    d3_lpDstRadix = d3engine_SortTmpPtr;
    D3_ZERO_AT(offset d3_RadixCnt, 0x400);
    D3E_RADIX(n, 0);
    d3_RadixSrc_tz8 = d3engine_SortTmpPtr;
    d3_lpDstRadix = d3_SortBuffer;
    D3_ZERO_AT(offset d3_RadixCnt, 0x400);
    D3E_RADIX(n, 1);
    if (!twobytes) {
      d3_RadixSrc_tz8 = d3_SortBuffer;
      d3_lpDstRadix = d3engine_SortTmpPtr;
      D3_ZERO_AT(offset d3_RadixCnt, 0x400);
      D3E_RADIX(n, 2);
      d3_RadixSrc_tz8 = d3engine_SortTmpPtr;
      d3_lpDstRadix = d3_SortBuffer;
      D3_ZERO_AT(offset d3_RadixCnt, 0x400);
      D3E_RADIX(n, 3);
    }
  }
}
/* 0x43b600, draws the sort buffer: sorts it back to front, calls the D3D or the software draw and
   resets the frame counters (sort buffer, triangle / vertex counts). */

void d3_DrawSorted(void) {
  d3_ClipExtraTris = 0;
  if (d3_Hardware) {
    d3_RadixSort(d3_SortCount_cnt, 1);
  } else {
    d3_RadixSort(d3_SortCount_cnt, 0);
    d3_DrawSortedSW();
  }
  d3_SortCount_cnt = 0;
  d3_TriCnt_val = 0;
  d3_VertexCount = 0;
  d3_DrawnVerts_ari3 = 0;
  d3_SortPtr = d3_SortBuffer;
}
/* 0x43b670, d3_ForEachObject callback of d3_UpdateObject: marks an object for an update. */

char d3_MarkDirtyCB(D3OBJECT *obj, unsigned char full) { /* tl:0x431c60, the TL's flag bits */
  obj->state |= 4;
  if (full)
    obj->stateFlags &= ~D3OF_WORLDCURRENT;
  obj->D3OF_CAMCURRENT_B &= ~D3OF_CAMCURRENT;
  return 1;
}
/* 0x43b6b0, marks obj and its group in the default scene for an update (d3_MarkDirtyCB: state
   bit 2, and with full also the world matrix bit). */

void d3_UpdateObject(D3OBJECT *obj, unsigned char full) {
  d3_ForEachObject(d3_DefaultScene, obj, 0x1ff, (D3OBJECTCB)d3_MarkDirtyCB,
                   (void *)full);
}
/* 0x43b6e0, marks all objects of the default scene for an update. */

void d3_UpdateAll(unsigned char full) {
  d3_ForEachObject(d3_DefaultScene, 0, 0x1ff, (D3OBJECTCB)d3_MarkDirtyCB,
                   (void *)full);
  if (d3_Sky)
    d3sky_Init(d3_Sky, 0);
  if (d3_Terrain)
    d3_Terrain->dirty = 1; /* tl: byte 0x8036 of the TL's D3FLMAP (open: d3_fl.h is the exe's) */
  /* tl:0x431cd0 ends here: the TL does not reset the shadow object (d3s_Object) */
}
/* 0x43b790, moves an object to pos, redoing its transform (the whole scene for the camera) and its shadows */

void d3_SetObjectPos(D3OBJECT *obj, const D3VECTOR *pos) {
  if (obj == d3_pCamera)
    d3_UpdateAll(1);
  else
    d3_UpdateObject(obj, 1);
  d3_ForEachObject2(d3_DefaultScene, obj, 0xc0, d3s_ResetShadows);
  obj->pos.x = pos->x;
  obj->pos.y = pos->y;
  obj->pos.z = pos->z;
}
/* 0x43b7f0, sets the object position from x / y / z through d3_SetObjectPos. */

void d3_SetObjectPosXYZ(D3OBJECT *obj, float x, float y, float z) {
  D3VECTOR4 v;

  v.x = x;
  v.y = y;
  v.z = z;
  d3_SetObjectPos(obj, &v.v);
}
/* 0x43b820, sets the object position offset (D3OBJECT.posOffset, added to pos by the update). */

void d3_SetObject078(D3OBJECT *obj, const D3VECTOR *v) {
  d3_UpdateObject(obj, 1);
  d3_ForEachObject2(d3_DefaultScene, obj, 0xc0, d3s_ResetShadows);
  obj->posOffset.x = v->x;
  obj->posOffset.y = v->y;
  obj->posOffset.z = v->z;
}
/* 0x43b860, sets the rotation angles (degrees) and rebuilds the object matrix; a type-3 object
   (the camera, d3_int_io.c) gets the matrix of the negated angles. */

void d3_SetObjectRot(D3OBJECT *obj, const D3VECTOR *rot) {
  D3VECTOR4 v;

  d3_UpdateObject(obj, 1);
  obj->rotation.x = rot->x;
  obj->rotation.y = rot->y;
  obj->rotation.z = rot->z;
  if (obj->type != 3) {
    d3_MatFromAngles(&obj->rotation, &obj->matrix);
    d3_ForEachObject2(d3_DefaultScene, obj, 0xc0, d3s_ResetShadows);
    return;
  }
  if (obj == d3_pCamera)
    d3_UpdateAll(0);
  v.x = -obj->rotation.x;
  v.y = -obj->rotation.y;
  v.z = -obj->rotation.z;
  d3_MatFromAngles(&v.v, &obj->matrix);
}
/* 0x43b920, sets the object rotation from x / y / z through d3_SetObjectRot. */

void d3_SetObjectRotXYZ(D3OBJECT *obj, float x, float y, float z) {
  D3VECTOR v;

  v.x = x;
  v.y = y;
  v.z = z;
  d3_SetObjectRot(obj, &v);
}
/* 0x43b950, sets the view rectangle, the depth range and the projection scale. d3engine_ScreenH_val / d3_ScreenW_ey6
   (0xfc2df0, 0xfc2df4) are the int screen height / width last set (every caller passes d2_ScreenWidth,
   d2_ScreenHVar or d3engine_CfgInfo.w, d3engine_CfgInfo.h); they are write-only - this function's change check compares them and
   d3_SetFogRange / d3_SetFog pass them back unchanged. d3_ViewBottomEffect_val is the bottom edge as 16.16 fixed, d3_flViewZScale a scale
   set to 1 (a reasoned guess: neither has a reader). */

extern float d3e_Aspect; /* tl:0xfe7918, below */

void d3_SetViewport(float w, float h, float x, float y, float zn, float zf,
                    float scale, int a, int b) { /* tl:0x431ee0, no d3_ViewBottomEffect_val / d3_flViewZScale / cleared flags; the
                                    projection goes to the device (d3d_SetViewport) after the frustum. Open: the image
                                    stores d3e_Aspect and loads it again (fstp / fld at +0x13f), ours keeps it (fst);
                                    tried: a cast, a chained assignment, double constants, the factors swapped */
  int left, top, right, bottom;
  float hw, hh;

  if (d3_ViewW_afi5 != w || d3_ViewHeight != h || d3engine_ViewportInfo.left != x ||
      d3engine_ViewportInfo.top != y || d3_ScaleXVal != scale || d3_fZNear != zn ||
      d3_flFarZ != zf || d3_ScreenW_ey6 != a || d3engine_ScreenH_val != b) {
    d3_WHalf = hw = w * 0.5f;
    d3_ScreenW_ey6 = a;
    d3engine_ScreenH_val = b;
    d3_ViewW_afi5 = w;
    d3_XCenter = hw + x;
    d3_ViewHeight = h;
    d3_fZNear = zn;
    d3_flFarZ = zf;
    d3_HalfH_val = hh = h * 0.5f;
    d3_ViewX_py9 = x;
    d3_ViewY_fz7 = y;
    d3_ScaleXVal = scale;
    d3_flCentreY = hh + y;
    d3_flInvFarZ = 1.0f / zf;
    d3e_Aspect = b * 4.0f / (a * 3.0f);
    d3e_ScaleY = d3e_Aspect * scale * -1.0f;
    left = (int)(x + 0.5f);
    top = (int)(y + 0.5f);
    right = (int)(w + x);
    bottom = (int)(h + y);
    if (left != d3engine_ViewportInfo.left || right != d3engine_ViewportInfo.right ||
        top != d3engine_ViewportInfo.top || bottom != d3engine_ViewportInfo.bottom) {
      d3engine_ViewportInfo.left = left;
      d3engine_ViewportInfo.top = top;
      d3engine_ViewportInfo.right = right;
      d3engine_ViewportInfo.bottom = bottom;
    }
    d3_SetupFrustum();
    d3d_SetViewport(d3e_FovYVar * 2, w / h, w, h, x, y, zn, zf);
    d3_UpdateAll(0);
  }
}
/* 0x43bb70, switches the hardware renderer on / off: switching on flushes the texture cache and
   re-inits the sky; when the mode changed it updates all objects, reloads the textures and the lights. */

void d3_SetHardwareMode(int on) {
  int old = d3_Hardware;

  if (d3_D3DActive && on) {
    d3_Hardware = 1;
    if (d3_EngineReady)
      d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3s_FreeShadows);
    d3fl_Flush();
    if (d3_Sky)
      d3sky_Init(d3_Sky, 1);
  } else
    d3_Hardware = 0;
  if (old != d3_Hardware && d3_EngineReady) {
    d3_UpdateAll(0);
    tex_ReloadAll(0);
    d3_LightInvalidate(1);
  }
}
/* 0x43bc20, starts the engine: copies the configuration, sets the display mode (and Direct3D), allocates
   the sort buffers and the shadow object, sets the viewport and fills the noise table; clears
   d3engine_CfgInfo.maxhicol and the write-only flags. unk is the instance, handed to dd_Init / d3d_Init / dd_SetMode. */

char d3_Init(D3INITCFG *cfg, HWND wnd, int unk) {
  int i, k, n;
  unsigned char x, y, c;

  d3_D3DActive = 0;
  d3_EditorMode = 0;
  D3E_COPY_AT(offset d3engine_CfgInfo, cfg, sizeof(D3INITCFG));
  if (d3engine_CfgInfo.viewW + d3engine_CfgInfo.viewX > (float)d3engine_CfgInfo.w)
    d3engine_CfgInfo.viewW = (float)d3engine_CfgInfo.w - d3engine_CfgInfo.viewX;
  if (d3engine_CfgInfo.viewH + d3engine_CfgInfo.viewY > (float)d3engine_CfgInfo.h)
    d3engine_CfgInfo.viewH = (float)d3engine_CfgInfo.h - d3engine_CfgInfo.viewY;
  if ((d3engine_CfgInfo.mode == 0 || d3engine_CfgInfo.mode == 2 || d3engine_CfgInfo.mode == 4) && d3engine_CfgInfo.d3d)
    d3engine_CfgInfo.d3d = 0;
  if (d3engine_CfgInfo.mode) {
    if (!dd_Init(d3engine_CfgInfo.mode, d3engine_CfgInfo.bpp, wnd, unk))
      return 0;
    if (d3engine_CfgInfo.d3d)
      d3_D3DActive = d3d_Init(d3engine_CfgInfo.bpp, wnd, unk);
    else
      d3_D3DActive = 0;
  }
  if (!dd_SetMode(d3engine_CfgInfo.w, d3engine_CfgInfo.h, d3engine_CfgInfo.bpp, d3engine_CfgInfo.mode, wnd, unk,
                  0)) /* the TL's D3INITCFG has no triple (include/d3_engine.h); d3_Init's TL form tl:0x432100 is not written */
    return 0;
  for (i = 0; i < 128; i++)
    d3_aClipPool[i].flags &= 0x7f;
  d3_ClipNone = 6;
  d3_ClipFlagA = 0;
  d3_ClipFlagB = 0;
  dd_SetClipRect((int)d3engine_CfgInfo.viewX, (int)d3engine_CfgInfo.viewY,
                 (int)(d3engine_CfgInfo.viewW + d3engine_CfgInfo.viewX - 1.0f),
                 (int)(d3engine_CfgInfo.viewH + d3engine_CfgInfo.viewY - 1.0f));
  d3_TriangleFuncs[0] = d3io_NoopCallback;
  d3_TriangleFuncs[1] = d3io_NoopCallback;
  d3_TriangleFuncs[3] = d3io_NoopCallback;
  d3_TriangleFuncs[2] = d3io_NoopCallback;
  d3_TriangleFuncs[4] = d3io_NoopCallback;
  d3_TriangleFuncs[5] = d3io_NoopCallback;
  d3_SortBuffer = mem_Alloc(d3engine_CfgInfo.maxpolys * sizeof(D3SORTENT), "d3:PolyList1");
  d3engine_SortTmpPtr = mem_Alloc(d3engine_CfgInfo.maxpolys * sizeof(D3SORTENT), "d3:PolyList2");
  d3_SortPtr = d3_SortBuffer;
  d3_SortCount_cnt = 0;
  d3engine_ObjEnd.flags |= D3OF_F3;
  d3e_TopHead_rec.flags |= D3OF_F3;
  d3_InitObject(&d3e_TopHead_rec);
  d3_InitObject(&d3engine_ObjEnd);
  d3_TopFirst = &d3engine_ObjEnd;
  d3_TopLast = &d3e_TopHead_rec;
  d3_pCamera = 0;
  d3engine_ListStockStart.next = &d3_LstEndStock;
  d3_LstEndStock.next = 0;
  d3engine_ListStockStart.prev = 0;
  d3_LstEndStock.prev = &d3engine_ListStockStart;
  d3anim_Last.next = 0;
  d3engine_First.prev = 0;
  d3engine_First.next = &d3anim_Last;
  d3anim_Last.prev = &d3engine_First;
  d3io_StockDirectory = 0;
  d3_ShadeInit(0x200, 1);
  d3_FrameCount = 0;
  tex_Init(d3engine_CfgInfo.texcount, 0, d3engine_CfgInfo.texParam, 0x40);
  if (d3_D3DActive) {
    d3_D3DActive = d3d_CreateDevice(
        8, d3engine_CfgInfo.texbpp, dd_BitsR + dd_cGBits + dd_BBitsVal, d3engine_CfgInfo.zbpp);
    if (d3_D3DActive) {
      d3d_SetConfig(&d3_DefaultD3DConfig);
      d3d_SetWBuffer(1);
      d3_fog_color.col = 0;
      d3_MipSkip = d3engine_CfgInfo.texShift;
    }
  }
  d3fl_Init(d3engine_CfgInfo.flArg, d3engine_CfgInfo.flFlag);
  /* the TL's shadows (src/tl/d3s.c): 0x100 cache entries, the texture format with alpha (tl:0x4322c8); no
     shadow object follows (tl:0x4322df) */
  d3_InitShadows(d3engine_CfgInfo.shadowSize, 0x80, 0x100, 0x20, 0, 1, 0x20);
  d3sky_InitColors();
  d3_SetHardwareMode(d3_D3DActive);
  d3_EngineReady = 1;
  d3_SetViewport(d3engine_CfgInfo.viewW, d3engine_CfgInfo.viewH, d3engine_CfgInfo.viewX, d3engine_CfgInfo.viewY,
                 d3engine_CfgInfo.zn, d3engine_CfgInfo.zf, d3engine_CfgInfo.scale, d3engine_CfgInfo.w, d3engine_CfgInfo.h);
  d3_CurrentScene = 0;
  d3engine_XAngleHalf = (float)atan2(d3_WHalf, d3_ScaleXVal);
  d3_YAngHalf = (float)atan2(d3_HalfH_val, d3e_ScaleY);
  D3_ZERO_AT(offset d3_Scenes_afa5, sizeof(d3_Scenes_afa5));
  for (i = 0; i < 256; i++)
    for (k = 0; k < 256; k++)
      d3_Noise_aho5[i][k] = rand() * 256 / RAND_MAX;
  for (n = 15; n; n--) {
    for (i = 0; i < 256; i++) {
      for (k = 0; k < 256; k++) {
        x = rand() * 256 / RAND_MAX;
        y = rand() * 256 / RAND_MAX;
        c = d3_Noise_aho5[x][y];
        d3_Noise_aho5[x][y] = d3_Noise_aho5[i][k];
        d3_Noise_aho5[i][k] = c;
      }
    }
  }
  par_Init();
  return 1;
}
/* 0x43c240, frees all scenes and the engine: the shadow object, then every scene's object, emitter, terrain,
   sky and event lists, then the two global lists (the mesh drivers from d3_StockListHead, the animations from d3engine_First), the
   sort buffers, the mirror planes, the sky, the shadows, the textures and finally Direct3D. */


void d3_Shutdown(void) { /* tl:0x4323a0: no shadow object, mirror or sort buffers; the draw records' pool */
  int cur;
  int i;

  if (d3_EngineReady) {
    d3_EngineReady = 0;
    cur = d3_CurrentScene;
    for (i = 0; i < D3_MAX_SCENES; i++) {
      if (i != cur && d3_Scenes_afa5[i].first) {
        d3if_SelectScene(i, 1);
        while (d3_TopFirst != &d3engine_ObjEnd)
          d3_DisposeObject(d3_TopFirst);
        d3if_MegaCam = 0;
        while (d3_ParHead != &d3_ParEnd)
          par_Delete(d3_ParHead);
        if (d3_Terrain) {
          d3fl_FreeMap(d3_Terrain);
          d3_Terrain = 0;
        }
        if (d3_Sky) {
          d3sky_Destroy(d3_Sky);
          d3_Sky = 0;
        }
        if (d3_DefaultScene->events) {
          mem_Free(d3_DefaultScene->events);
          d3_DefaultScene->events = 0;
        }
      }
    }
    if (cur != d3_CurrentScene)
      d3if_SelectScene(cur, 1);
    while (d3_TopFirst != &d3engine_ObjEnd)
      d3_DisposeObject(d3_TopFirst);
    if (d3_Terrain) {
      d3fl_FreeMap(d3_Terrain);
      d3_Terrain = 0;
    }
    if (d3_Sky) {
      d3sky_Destroy(d3_Sky);
      d3_Sky = 0;
    }
    par_DeleteAll();
    if (d3_DefaultScene->events) {
      mem_Free(d3_DefaultScene->events);
      d3_DefaultScene->events = 0;
    }
    while (d3engine_ListStockStart.next != &d3_LstEndStock)
      d3engine_ListStockStart.next->Release(d3engine_ListStockStart.next);
    while (d3engine_First.next != &d3anim_Last)
      d3anim_Release(d3engine_First.next, 1);
    pool_Destroy(&d3_RenderPool);
    d3sky_Free();
    d3_ExitShadows();
    d3fl_Exit();
    tex_Exit();
    d3_ShadeReset();
    d3io_StockDirectory = 0;
    d3d_Exit();
  }
}
/* tl:0x4325a0 (the exe's 0x43c4e0), applies the graphics options. The TL's form: the shadow maps of every
   scene are freed and the render targets rebuilt at the new shadow size (min(size, d3s_MaxTextureSz); size 0
   switches the object shadows off), the mip mode (a) is set, a changed texture shift (c) reloads the textures;
   the texture detail (b) is not used. Draft: the image walks the scenes by a byte offset (esi 0 .. 0xf700, jb),
   ours by a pointer; the order of the pops at the end. */

void d3s_ReleaseTargets(void); /* tl:0x44c3d0, d3s.c */
void d3s_FreeAll(void);        /* tl:0x44c420, d3s.c */
void d3s_CreateTargets(void);  /* tl:0x44c440, d3s.c */
extern unsigned int d3s_TextureSizeVar; /* tl:0xfe5a5c, d3s.c */
extern unsigned int d3s_MaxTextureSz;   /* tl:0xfe5a3c, d3s.c */
void d3_ApplyGraphicsOptions(unsigned char a, unsigned char b, unsigned char c, unsigned int size,
                             void (*progress)(int, int, int)) {
  int cur = d3_CurrentScene;
  int i;

  d3s_FreeAll();
  for (i = 0; i < D3_MAX_SCENES; i++) {
    if (i != cur && d3_Scenes_afa5[i].first) {
      d3if_SelectScene(i, 1);
      d3s_FreeAll();
    }
  }
  d3if_SelectScene(cur, 1);
  d3s_ReleaseTargets();
  d3s_TextureSizeVar = d3s_MaxTextureSz;
  d3d_Cfg.shadows = size > 0;
  if (size <= d3s_MaxTextureSz)
    d3s_TextureSizeVar = size;
  d3s_CreateTargets();
  d3fl_SetMips(a);
  if (d3_MipSkip != c) {
    d3_MipSkip = c;
    tex_ReloadAll(progress);
  }
}
/* 0x43c570, allocates an object; types >= 5 are lights, the kind taken from the name's first letter. d3_EditorMode
   (0x633438) is a reasoned guess: its only uses are editor-like (the ortho Oben/Vorne/Seite cameras, type-6 "r"
   objects as type 5 here, the on=0 relight of d3_LightInvalidate) and this build only ever stores 0. The other
   identifier unk194 is D3LIGHTINFO.time now (d3.h). */

D3OBJECT *d3_SpawnObject(int type, char *name) {
  D3OBJECT *obj = mem_Alloc(0x228, "d3:SpawnObject");

  if (type >= 5) {
    obj->light = mem_Alloc(0x1ac, "d3:SpawnObject(lightinfo)");
    obj->light->level = 1.0f;
  }
  d3_InitObject(obj);
  if (type >= 5) {
    switch (name[0]) {
    case 'p':
      obj->type = 7;
      break;
    case 'r':
      obj->type = 6;
      break;
    case 's':
      obj->type = 8;
      break;
    default:
      obj->type = 5;
      break;
    }
    if (d3_EditorMode && obj->type == 6)
      obj->type = 5;
  } else
    obj->type = type;
  switch (obj->type) {
  case 6:
    obj->light->time = 0;
    break;
  case 8:
    obj->objectFlags |= D3OF_SHADOWCASTER;
    break;
  }
  obj->type0 = obj->type;
  strncpy(obj->name, name, 0x40);
  obj->scene = d3_DefaultScene;
  return obj;
}
/* 0x43c670, frees the drawable data of an object (the mirror state when obj is the mirror, its mirror
   mesh, light records, shadows and mesh) before the object is reloaded. */

void d3_FreeObjectData(D3OBJECT *obj) { /* tl:0x432770: no mirror and no light records */
  D3SCENE *scene;

  if (obj) {
    scene = obj->scene;
    if (obj->type == 1 && obj->type0 != 1)
      obj->type = obj->type0;
    if (obj->type == 8)
      d3_ForEachObject(scene, 0, 0x40, (D3OBJECTCB)d3s_FreeLightCB, obj);
    if (obj->objectFlags & D3OF_SHADOWCASTER)
      d3s_FreeShadows(obj);
    d3_FreeMesh(obj);
  }
}
/* 0x43c7a0, deletes an object with its children and following siblings of its group. */

void d3_DisposeObject(D3OBJECT *obj) {
  int idx;
  int cur;
  char msg[0x400];
  D3SCENE *scene;
  D3PARTSYS *ps, *next;

  if (obj) {
    cur = d3_CurrentScene;
    scene = obj->scene;
    idx = -1;
    if (d3_DefaultScene != scene) {
      sprintf(msg, "d3_DisposeObject(): invalid universe by object %s", obj);
      idx = (unsigned int)((char *)scene - (char *)d3_Scenes_afa5) / sizeof(D3SCENE);
      d3if_SelectScene(idx, 1);
    }
    if (obj->material && obj->material->freeCallback)
      obj->material->freeCallback(obj);
    if (obj->events) {
      mem_Free(obj->events);
      obj->events = 0;
    }
    if (obj->type == 1 && obj->type0 != 1)
      obj->type = obj->type0;
    for (ps = scene->parHead; ps != &d3_ParEnd; ps = next) {
      next = ps->next;
      if (ps->obj.parent == obj)
        par_Delete(ps);
    }
    if (obj->path)
      d3anim_FreePath(obj);
    if (obj->state & 2)
      d3_UnlinkTop(obj);
    /* tl:0x4327e0: no mirror, no mirror copy of the mesh and no light records to free */
    if (obj->type == 8)
      d3_ForEachObject(scene, 0, 0xc0, (D3OBJECTCB)d3s_FreeLightCB, obj);
    if (obj->objectFlags & D3OF_SHADOWCASTER)
      d3s_FreeShadows(obj);
    if (obj->light) {
      mem_Free(obj->light);
      obj->light = 0;
    }
    if (obj->child)
      d3_DisposeObject(obj->child);
    if (obj->next && !(obj->next->state & 1))
      d3_DisposeObject(obj->next);
    d3snd_Free(obj->sound);
    d3_FreeMesh(obj);
    mem_Free(obj);
    if (idx != -1)
      d3if_SelectScene(cur, 1);
  }
}
/* 0x43ca20, appends obj to the top-level list of the default scene. */

void d3_LinkTop(D3OBJECT *obj) {
  if (obj->type == 3 && !d3_pCamera) {
    d3_SetCamera(obj);
    d3_SetObjectRot(obj, &obj->rotation);
  }
  if (obj->type) {
    obj->prev = d3_TopLast;
    obj->next = &d3engine_ObjEnd;
    d3_TopLast->next = obj;
    d3_TopLast = obj;
    obj->state |= 3;
  }
  obj->scene = d3_DefaultScene;
}
/* 0x43cab0, unlinks obj from its sibling list and clears its state bit 2 (linked); for the camera
   (type 3) d3_pCamera is cleared too. */

void d3_UnlinkTop(D3OBJECT *obj) {
  switch (obj->type) {
  case 3:
    if (d3_pCamera == obj)
      d3_pCamera = 0;
  case 1:
  case 2:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
    obj->next->prev = obj->prev;
    obj->prev->next = obj->next;
  }
  obj->state &= 0xfd;
}
/* 0x43cb20, appends obj after the last sibling of first. */

void d3_AppendSibling(D3OBJECT *first, D3OBJECT *obj) {
  D3OBJECT *last;

  obj->bits.top = !first->parent;
  obj->parent = first->parent;
  last = first;
  while (last->next)
    last = last->next;
  last->next = obj;
  obj->prev = last;
}
/* 0x43cb80, makes obj a child of parent (a top-level object when parent is NULL) */

void d3_AddChild(D3OBJECT *parent, D3OBJECT *obj) {
  D3_OBJBITS(obj).top = !parent;
  if (parent) {
    if (parent->child) {
      d3_AppendSibling(parent->child, obj);
      obj->parent = parent;
    } else {
      parent->child = obj;
      obj->parent = parent;
    }
  } else
    d3_LinkTop(obj);
}
/* 0x43cbe0, makes obj the active camera (d3_pCamera) when it is a camera object (type 3) and is not the
   current one; the default scene is then rebuilt through d3_UpdateAll(0) (not the full variant). */

void d3_SetCamera(D3OBJECT *obj) {
  if (obj != d3_pCamera && obj->type == 3) {
    d3_pCamera = obj;
    d3_UpdateAll(0);
  }
}
/* 0x43cc10, (re)allocates the mesh data of info from its counts: ntris D3TRIs and nkeys + 8 D3MESHKEYs
   (the last 8 are the bounding box corners that follow the keys); the previous blocks are freed. */

void d3_AllocObjectPolys(D3SURF *info) {
  if (info->nkeys && info->ntris) {
    if (info->tris) {
      mem_Free(info->tris);
      info->tris = 0;
    }
    info->tris = mem_Alloc(info->ntris * 0x28, "d3:AllocObjectPolys");
    if (info->keys) {
      mem_Free(info->keys);
      info->keys = 0;
    }
    info->keys = mem_Alloc((info->nkeys + 8) * 0x50, "d3:AllocObjectPoints");
  }
}
/* 0x43cc90, tl:0x432ba0, frees one surface of a mesh: fades the surface out through d3_SetObjectAlpha (alpha 0xff, not
   modulated) while it is still visible, then frees the keys, the triangles, the texture handles and the
   three texture names. */

void d3_FreeSurf(D3SURF *s) {
  union {
    int i;
    D3TEXFLAGS f;
  } flags;
  int i;
  D3ANIMSLOT *t;

  if (s->flags.f.b[0] < 0xff || (s->flags.f.b[2] & 1)) {
    flags.i = 0;
    flags.f.b[2] = 0;
    flags.f.b[0] = 0xff;
    d3_SetObjectAlpha(s->owner, s, flags.f);
  }
  s->nkeys = 0; /* tl: no point or triangle array to free (tl:0x432be3) */
  s->ntris = 0;
  if (s->texHandles) {
    if (s->mesh)
      for (i = 0; i < s->mesh->ntex; i++)
        if (((void **)s->texHandles)[i])
          tex_Release(((void **)s->texHandles)[i]);
    mem_Free((void *)s->texHandles);
    s->texHandles = 0;
  }
  if (s->mesh) {
    s->mesh->Release(s->mesh);
    s->mesh = 0;
  }
  for (i = 0, t = s->slots; i < 3; i++, t++)
    if (t->data) {
      d3anim_Release(t->data, 0);
      t->data = 0;
    }
}
/* 0x43cd80, frees the mesh of obj: the nsurf loaded surfaces, surf[3] (the stock surface d3io_AttachStock
   fills, which is not counted in nsurf) and the mesh block itself (D3MESH, obj->material); obj->info is
   cleared. */

void d3_FreeMesh(D3OBJECT *obj) {
  int i;

  if (obj->material) {
    for (i = 0; i < obj->material->nsurf; i++)
      d3_FreeSurf(&obj->material->surf[i]);
    d3_FreeSurf(&obj->material->surf[3]);
    obj->material->nsurf = 0;
    mem_Free(obj->material);
    obj->material = 0;
  }
  obj->info = 0;
}
/* 0x43ce10, tl:0x432d20, initializes one surface: flags (alpha 0xff, the modulation bit clear), empty geometry
   and the owner object; the three animation slots are reset (play flag off, no data, no frame). The TL clears
   color where the exe clears keys, and has no keys / tris to clear. */

void d3_InitSurf(D3SURF *s, D3OBJECT *owner) {
  int i;
  int *t;

  s->flags.i = 0;
  s->flags.f.b[0] = 0xff;
  s->color = 0;
  s->nkeys = 0;
  s->ntris = 0;
  s->mesh = 0;
  s->owner = owner;
  /* @original: the walk's pointer is at nextFrame (add eax,0x20; frame stored at [eax-4]); a D3ANIMSLOT *
     walk, its countdown / do-while / end-compare forms and an index loop all base at frame (draft) */
  for (i = 0, t = &s->slots[0].nextFrame; i < 3;
       i++, t += sizeof(D3ANIMSLOT) / sizeof(int)) {
    ((D3ANIMSLOT *)(t - 1))->flags.b[8] &= 0xfd;
    ((D3ANIMSLOT *)(t - 1))->data = 0;
    ((D3ANIMSLOT *)(t - 1))->nextFrame = 0;
    ((D3ANIMSLOT *)(t - 1))->subFrame = 0;
    ((D3ANIMSLOT *)(t - 1))->frame = 0;
    ((D3ANIMSLOT *)(t - 1))->flagWord = 0;
  }
}
/* 0x43ce60, initialises an object: clears the ten preset camera views and the pivot / posOffset, unlinks it
   (prev / next / parent / child / sound), gives it the type-1 defaults (objectFlags, state, stateFlags, flags,
   kind, mask, meshMode), clears its path, events and last-light time, and gives a light the flicker defaults 0.3
and every 15 (the light and its seven keys); finally the angles and position are zeroed. */
void d3_InitObject(D3OBJECT *obj) {
  unsigned int i;

  for (i = 0; i < 10; i++) {
    obj->views[i].pos.x = 0;
    obj->views[i].pos.y = 0;
    obj->views[i].pos.z = 0;
    obj->views[i].dir.x = 0;
    obj->views[i].dir.y = 0;
    obj->views[i].dir.z = 0;
  }
  obj->prev = 0;
  obj->next = 0;
  obj->child = 0;
  obj->parent = 0;
  obj->sound = 0;
  /* tl: d3_InitObject tl:0x432d80 keeps mirrored (objectFlags & 0x78) and sets no b5 (the TL has none); the
     objectFlags mask first gives the TL's load order (state, stateFlags, objectFlags) */
  obj->objectFlags &= D3OF_SHADOWFAKE | D3OF_MIRRORED | D3OF_ALPHAALIAS | D3OF_S0;
  obj->stateBits.vertexColors = 0;
  obj->stateBits.transient = 0;
  obj->stateBits.blocked = 0;
  obj->stateBits.s5 = 0;
  obj->state = obj->state & 8 | D3OF_SCENESAVED | D3OF_RECLIP | 5;
  obj->flags &= ~D3OF_LOD;
  obj->type = 1;
  obj->kind = 0;
  obj->mask = 0;
  obj->animTime = 0;
  obj->path = 0;
  obj->events = 0;
  obj->lightTime = 0;
  if (obj->light) {
    obj->light->interval = 15;
    obj->light->flicker = 0.3f;
    obj->light->phase = 0;
    for (i = 0; i < 7; i++) {
      obj->light->keys[i].interval = 15;
      obj->light->keys[i].flicker = 0.3f;
    }
  }
  obj->pivot.x = 0;
  obj->pivot.y = 0;
  obj->pivot.z = 0;
  obj->posOffset.x = 0;
  obj->posOffset.y = 0;
  obj->posOffset.z = 0;
  d3_SetObjectRotXYZ(obj, 0, 0, 0);
  d3_SetObjectPosXYZ(obj, 0, 0, 0);
}
/* 0x43cfb0, tl:0x432eb0, gives obj an empty mesh block (D3MESH, the TL's 0x1640 bytes, "d3:AddObjectDrawData")
   when it has none: the four surfaces and four shadow slots are initialized, the counters cleared, frameStamp is -1
   (never transformed) and flags gets 0x40 (no vertex animation). The TL's mesh has no mirror copy and no light
   generation to clear. */

void d3_AddObjectDrawData(D3OBJECT *obj) {
  int i;

  if (!obj->material) {
    obj->material = mem_Alloc(0x1640, "d3:AddObjectDrawData");
    for (i = 0; i <= 3; i++)
      d3_InitSurf(&obj->material->surf[i], obj);
    for (i = 0; i < 4; i++) {
      obj->material->sub[i].dir.x = 0;
      obj->material->sub[i].dir.y = 0;
      obj->material->sub[i].dir.z = 0;
      obj->material->sub[i].light = 0;
      obj->material->sub[i].tex = 0;
    }
    obj->material->nsurf = 0;
    obj->material->freeCallback = 0;
    obj->material->groundOffset = 0;
    obj->material->lightScale = 1.0f;
    obj->material->frameStamp = -1;
    obj->material->flags |= 0x40;
  }
}
/* 0x43d0e0, unlinks obj from its siblings and parent. */

void d3_Unlink(D3OBJECT *obj) {
  if (obj->next) {
    obj->next->prev = obj->prev;
    if (obj->prev)
      obj->prev->next = obj->next;
    else if (obj->parent->child == obj)
      obj->parent->child = obj->next;
  } else if (obj->prev)
    obj->prev->next = 0;
  else if (obj->parent->child == obj)
    obj->parent->child = 0;
  obj->parent = 0;
  obj->prev = 0;
  obj->next = 0;
  obj->state &= 0xfd;
}
/* 0x43d180, copies an object (name + "_"), without its children: position, the saved camera / light fields,
   angles, pivot, offset, the light keys, the views and the flags; a mesh object gets its draw data and its
   first surface's mesh again */

D3OBJECT *d3_CloneObject(D3OBJECT *src) {
  D3OBJECT *obj = 0;

  if (src) {
    obj = mem_Alloc(0x228, "d3:CloneObject");
    if (src->type >= 5)
      obj->light = mem_Alloc(0x1ac, "d3:CloneObject(lightinfo)");
    d3_InitObject(obj);
    strcpy(obj->name, src->name);
    strcat(obj->name, "_");
    obj->pos.x = src->pos.x;
    obj->pos.y = src->pos.y;
    obj->pos.z = src->pos.z;
    obj->flickerEnd = src->flickerEnd;
    obj->savedPos.x = src->savedPos.x;
    obj->savedPos.y = src->savedPos.y;
    obj->savedPos.z = src->savedPos.z;
    obj->radius = src->radius;
    obj->rotation.x = src->rotation.x;
    obj->rotation.y = src->rotation.y;
    obj->rotation.z = src->rotation.z;
    obj->savedRot.x = src->savedRot.x;
    obj->savedRot.y = src->savedRot.y;
    obj->savedRot.z = src->savedRot.z;
    obj->pivot.x = src->pivot.x;
    obj->pivot.y = src->pivot.y;
    obj->pivot.z = src->pivot.z;
    obj->posOffset.x = src->posOffset.x;
    obj->posOffset.y = src->posOffset.y;
    obj->posOffset.z = src->posOffset.z;
    obj->path = 0;
    obj->info = 0;
    if (src->light)
      D3E_COPY3(obj->light, src->light, 0x188);
    D3E_COPY3(obj->views, src->views, 0xf0);
    D3E_COPY3(&obj->state, &src->state, 0x14); /* tl:0x433214: the flags up to the views' end, no mirBits */
    if (src->material) {
      d3_AddObjectDrawData(obj);
      obj->material->groundOffset = src->material->groundOffset;
      obj->material->lightScale = src->material->lightScale;
      if (src->material->nsurf > 0)
        d3_AttachMesh(obj, 0, src->material->surf[0].mesh->name);
    }
    obj->objectFlags &= ~D3OF_MIRRORED; /* tl:0x4332d0: the shadow fake bit is copied */
    obj->state = obj->state & 0xfc | 4;
    d3_SetObjectPos(obj, &obj->pos);
    d3_SetObjectRot(obj, &obj->rotation);
  }
  return obj;
}
/* 0x43d430, sets the alpha of a surface: textures are swapped for alpha aliases (or back). */

void d3_SetObjectAlpha(D3OBJECT *obj, D3SURF *info, D3TEXFLAGS f) {
  /* tl:0x433300: the TL swaps the surf's texture set (texHandles, mesh->ntex of them, the second half keeping
     the same) instead of each triangle's texture, and sets no vertex colours. Open: register choice in the loops
     (the image keeps the texture in eax and the mesh in edx / ecx); tried a chained store in both orders and a
     temporary */
  D3SURF *s = info;
  int i;
  TSTEXTURE *t;

  if (obj && s && s->mesh->ntex >= 0) {
    if (f.b[0] >= 0xff && !(f.b[2] & 1)) {
      obj->objectFlags &= ~D3OF_ALPHAALIAS;
      s->flags.i = 0;
      s->flags.f.b[2] &= 0xfe;
      s->flags.f.b[0] = 0xff;
      for (i = 0; i < s->mesh->ntex; i++)
      {
        t = tex_ReleaseAlias(s->texHandles[i], 1);
        s->texHandles[s->mesh->ntex + i] = t;
        s->texHandles[i] = t;
      }
      return;
    }
    if (s->flags.f.b[0] == 0xff && !(s->flags.f.b[2] & 1)) {
      obj->objectFlags |= D3OF_ALPHAALIAS;
      for (i = 0; i < s->mesh->ntex; i++)
      {
        t = tex_AliasForFlags(s->texHandles[i], f, 1);
        s->texHandles[s->mesh->ntex + i] = t;
        s->texHandles[i] = t;
      }
    }
    s->flags.f = f;
  }
}
/* 0x43d630, d3_ForEachObject callback: sets the alpha of all surfaces. */

char d3_SetAlphaCB(D3OBJECT *obj, D3TEXFLAGS *f) {
  unsigned int i;

  if (obj->material)
    for (i = 0; i < obj->material->nsurf; i++)
      d3_SetObjectAlpha(obj, &obj->material->surf[i], *f);
  return 1;
}
/* 0x43d690, applies the alpha flags f to obj and its group in the default scene (object mask 0x240;
   d3_SetAlphaCB sets the alpha of every surface). */

void d3_SetAlpha(D3OBJECT *obj, D3TEXFLAGS *f) {
  if (obj)
    d3_ForEachObject(d3_DefaultScene, obj, 0x240, (D3OBJECTCB)d3_SetAlphaCB, f);
}
/* 0x43d6c0, attaches obj to the bone `name` of its parent's animated mesh: the driver's bone table
   (D3BGF.attach, nattach of them) is searched by name, the name is stored
   in the object's mesh at +0xb4 (the field d3anim_MapBones matches its children by) and the parent is
   re-mapped and posed. Returns 1 when the bone was found, 0 otherwise. */

char d3_AttachToBone(D3OBJECT *obj, char *name) {
  D3OBJECT *parent;
  D3BGF *t;
  int i;

  if (obj && name && obj->parent && obj->material) {
    strcpy(obj->material->boneName, "");
    parent = obj->parent;
    if (parent->material && (t = parent->material->surf[0].mesh)) {
      for (i = 0; i < t->nattach; i++)
        if (!strcmp(t->attach[i].name, name))
          break;
      if (i < t->nattach) {
        strcpy(obj->material->boneName, name);
        d3anim_MapBones(parent);
        d3anim_PoseBones(parent);
        return 1;
      }
    }
  }
  return 0;
}
/* 0x43d7c0, switches the object to the surface of its current level of detail, transforms it with the
   mesh driver and marks the object dirty. */

void d3_TransformSurf(D3OBJECT *obj) {
  D3SURF *info;
  D3MATRIX buf;

  info = d3_SelectSurf(obj);
  if (info) {
    if (info != obj->info)
      obj->info = info;
    d3_WorldMatrix(obj, (obj->state & D3OF_NOCAMERA) ? 0 : d3_pCamera, 0, &buf);
    d3_TransformVerts(obj, info, &buf); /* tl: no D3BGF Transform (include/d3.h); the TL's call here is open */
    obj->state |= 4;
  }
}
/* 0x43d840, transforms every mesh object (type 4, the 0x40 type mask) of the default scene through
   d3_TransformSurf. */

void d3_TransformMeshes(void) {
  d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3_TransformSurf);
}
/* 0x43d860, bounding sphere of an object relative to camera. */

char d3_GetBounds(D3OBJECT *obj, D3OBJECT *camera, D3VECTOR *center,
                  float *radius) {
  char ok = 0;
  D3VECTOR4 c;
  D3SURF *info;
  D3VERTEX *box, *v;
  float r, d, dx, dy, dz;
  int i;

  if (obj && (center || radius)) {
    if (!obj->type) {
      d3_PointToRef(obj, camera, &obj->pos, &c.v);
      r = obj->radius;
      ok = 1;
    } else {
      info = obj->info;
      if (info && info->mesh) {
        d3_UpdateWorldMatrix(obj, camera, 0);
        box = info->mesh->GetBox(obj, info, &obj->material->cameraMatrix);
        if (box) {
          c.x = box->x;
          c.y = box->y;
          c.z = box->z;
          for (i = 1, v = box + 1; i < 8; i++, v++) {
            c.x += v->x;
            c.y += v->y;
            c.z += v->z;
          }
          c.x *= 0.125f;
          c.y *= 0.125f;
          c.z *= 0.125f;
          r = 0.0f;
          for (i = 0, v = box; i < 8; i++, v++) {
            dx = c.x - v->x;
            dy = c.y - v->y;
            dz = c.z - v->z;
            d = dx * dx + dy * dy + dz * dz;
            r = max(r, d);
          }
          r = (float)sqrt(r);
          ok = 1;
        }
      }
    }
    if (ok) {
      if (radius)
        *radius = r;
      if (center) {
        center->x = c.x;
        center->y = c.y;
        center->z = c.z;
      }
    }
  }
  return ok;
}
/* 0x43da00, d3_ForEachObject2 callback: the inverse of d3_InflateObject, frees the geometry (keys and
   triangles) it built for every surface; a visible surface is faded out through d3_SetObjectAlpha first. */

void d3_DeflateObject(D3OBJECT *obj) {
  char any;
  D3TEXFLAGS f;
  int i;

  if (obj && obj->material) {
    any = 0;
    for (i = 0; i <= 3; i++) {
      if (obj->material->surf[i].nkeys > 0) {
        any = 1;
        if (obj->material->surf[i].flags.f.b[0] < 0xff ||
            (obj->material->surf[i].flags.f.b[2] & 1)) {
          memset(&f, 0, sizeof(f));
          f.b[2] &= 0xfe;
          f.b[0] = 0xff;
          d3_SetObjectAlpha(obj, &obj->material->surf[i], f);
        }
        obj->material->surf[i].ntris = 0;
        obj->material->surf[i].nkeys = 0;
        if (obj->material->surf[i].keys) {
          mem_Free(obj->material->surf[i].keys);
          obj->material->surf[i].keys = 0;
        }
        if (obj->material->surf[i].tris) {
          mem_Free(obj->material->surf[i].tris);
          obj->material->surf[i].tris = 0;
        }
      }
    }
    obj->info = 0;
    if (any)
      d3_ForEachObject(d3_DefaultScene, 0, 0x86,
                       (D3OBJECTCB)d3_LightRemoveRecords, obj);
  }
}
/* tl:0x433780, unloads the scene data and sets d3_SceneFlags to flags: the terrain's tiles are freed
   (d3fl_FreeTiles), with flag 2 after a call of the image's survivor of the empty functions (tl:0x413700, named
   d3t_InflateObjectTree in addrs/tl.txt; which empty function the source called is not known); the TL deflates no object
   (no d3_ForEachObject2 call, tl:0x4337b8..0x4337e0). The inverse of d3_InflateScene. The sprintf target is a debug trace left over from the original. */

char d3_DeflateScene(unsigned int flags) {
  char msg[0x100];

  sprintf(msg, "du %i %s (%i df: %i) -> %i", d3_FrameCount, d3_DefaultScene,
          d3_CurrentScene, d3_SceneFlags, flags);
  if (d3_Terrain) { /* tl:0x4337b8: the terrain only, the objects keep their geometry (Direct3D 8 buffers) */
    if (flags & 2)
      d3t_InflateObjectTree(d3_Terrain);
    d3fl_FreeTiles(d3_Terrain);
  }
  d3_SceneFlags = flags;
  return 1;
}
/* 0x43dbc0, d3_ForEachObject2 callback: builds the drawable points and triangles of all surfaces
   from the loaded mesh data.
   */

void d3_InflateObject(D3OBJECT *obj) {
  D3SURF *s;
  D3BGF *src;
  D3VERTEX *v;
  D3TRI *t;
  D3BGFPOLY *p;
  TSTEXTURE *tex;
  int *mat;
  int i, k, m, j;
  char made;
  union {
    unsigned long l;
    D3COLOR c;
  } col;

  if (obj && obj->material) {
    obj->state |= 4;
    d3s_ResetShadows(obj);
    for (i = 0; i <= 3; i++) {
      s = &obj->material->surf[i];
      if (src = s->mesh) {
        made = 0;
        if (!s->tris && src->npolys > 0) {
          s->tris = mem_Alloc((s->ntris = src->npolys) * 0x28,
                              "d3:InflateObject(allpolys)");
          made = 1;
        }
        if (!s->keys && src->nverts > 0) {
          s->keys = mem_Alloc(((s->nkeys = src->nverts) + 8) * 0x50,
                              "d3:InflateObject(allpoints)");
        } else if (!made)
          continue;
        col.l = 0xffffffff;
        if (src->nverts > 0)
          for (k = 0; k < s->nkeys + 8; k++) {
            (s->keys)[k].src = &src->vtx[k];
            (s->keys)[k].color = 0xffffffff;
            (s->keys)[k].specular = 0xffffffff;
          }
        mat = mem_Alloc(d3_TexCount * 4, "d3:!InflateObject(mat)");
        D3E_FILL(mat, -1, d3_TexCount * 4);
        for (k = 0, j = 0, t = s->tris; k < s->ntris; k++, t++) {
          t->vofs = 0.0f;
          t->bits.b0 = 0;
          t->uofs = 0.0f;
          t->zofs = 0.0f;
          t->src = p = &src->polys[k];
          for (m = 0; m < 3; m++) {
            t->v[m] = &(s->keys)[t->src->v[m]];
            t->v[m]->rawFlags |= 0x80;
          }
          t->flags = 0;
          if (t->src->tex >= 0) {
            m = mat[t->src->tex];
            if (m < 0)
              mat[t->src->tex] = m =
                  ((TSTEXTURE **)s->texHandles)[j++] - tst_Textures;
            tex = tst_Textures + m;
            t->tex = tst_Textures + m;
            if (tex->flags.b[0] < 0xff || (tex->flags.b[2] & 3)) {
              col.c.a = tex->flags.b[0];
              if (tex->flags.b[2] & 1) {
                col.c.b = tex->flags.b[0];
                col.c.g = tex->flags.b[0];
                col.c.r = tex->flags.b[0];
              } else {
                col.c.b = 0xff;
                col.c.g = 0xff;
                col.c.r = 0xff;
              }
              for (m = 0; m < 3; m++) {
                t->v[m]->color = col.l;
                t->v[m]->specular = col.l;
              }
            }
            t->bits.b3 = tex->wrap;
            for (m = 0; m < 3; m++)
              t->v[m]->wrap = tex->bits & 1;
          } else
            t->tex = 0;
        }
        mem_Free(mat);
      }
    }
  }
}
/* tl:0x4337f0, loads the scene data and sets d3_SceneFlags to ~flags & 3: the terrain's tiles are inflated
   (d3fl_Inflate), with flag 2 followed by d3t_InflateObjectTree; the TL inflates no object here. The inverse
   of d3_DeflateScene; when the load leaves no scene flag set and the default scene is not the terrain scene,
   the scene's map is released. */

char d3_InflateScene(unsigned int flags) {
  char msg[0x100];

  sprintf(msg, "iu %i %s (%i df: %i) -> %i", d3_FrameCount, d3_DefaultScene,
          d3_CurrentScene, d3_SceneFlags, flags);
  if (d3_Terrain) { /* tl:0x433828: the terrain only, as d3_DeflateScene */
    d3fl_Inflate(d3_Terrain);
    if (flags & 2)
      d3t_InflateObjectTree(d3_Terrain);
  }
  d3_SceneFlags = ~flags & 3;
  if (!d3_SceneFlags && d3sm_Shadow && !d3_Terrain)
    d3sm_Build(d3sm_Shadow, 0);
  return 1;
}
/* 0x43df60, d3_ForEachObject callback: reloads the mesh of an object. */

char d3_ReloadMeshCB(D3OBJECT *obj, D3RELOADCTX *ctx) {
  char name[0x100];
  int len;
  char *ext;

  if (obj->material && obj->material->surf[0].mesh && obj->kind == ctx->type) {
    if (ctx->count) {
      ctx->n++;
      return 1;
    }
    if (ctx->progress)
      ctx->progress(0, ctx->i++, ctx->n);
    strcpy(name, obj->material->surf[0].mesh->name);
    len = strlen(name);
    if (len > 2) {
      ext = &name[len - 2];
      if (!strcmp(ext, "_0") || !strcmp(ext, "_1") || !strcmpi(ext, "_S"))
        *ext = 0;
    }
    d3_FreeObjectData(obj);
    if (d3io_LoadObject(name, name))
      d3_AttachMesh(obj, 0, name);
    d3_UpdateObject(obj, 1);
  }
  return 1;
}
/* 0x43e090, reloads the meshes of all objects of the given type: counts them first (for the progress
   callback), then reloads. */

void d3_ReloadMeshes(unsigned int mask, int type,
                     void (*progress)(int a, int i, int n)) {
  D3RELOADCTX ctx;

  ctx.count = 1;
  ctx.i = 0;
  ctx.n = 0;
  ctx.progress = progress;
  ctx.type = type;
  d3_ForEachObject(d3_DefaultScene, 0, mask, (D3OBJECTCB)d3_ReloadMeshCB, &ctx);
  ctx.count = 0;
  d3_ForEachObject(d3_DefaultScene, 0, mask, (D3OBJECTCB)d3_ReloadMeshCB, &ctx);
  tex_ReloadAll(progress);
  d3_LightInvalidate(1);
}
/* 0x43e110, d3_ForEachObject callback (Ghidra missed it): switches the type 5 lights named "r..." to type 6
   (on) and the type 6 ones back to type 5; the light is updated either way and a switched-off one gets
   animTime = d3_Time, a switched-on one loses its light records. */

char d3_ToggleRLightCB(D3OBJECT *obj, char on) {
  if (on) {
    if (obj->type == 5 && obj->name[0] == 'r') {
      obj->type = 6;
      obj->animTime = d3_Time;
      d3_UpdateObject(obj, 0);
    }
  } else if (obj->type == 6) {
    obj->type = 5;
    d3_UpdateObject(obj, 0); /* tl: no light records to drop (tl:0x433a85) */
  }
  return 1;
}
/* 0x43e180, switches all "r" lights on (on != 0) or off (d3_ToggleRLightCB per object) and relights the
   scene. */

void d3_SetRLights(unsigned char on) {
  d3_ForEachObject(d3_DefaultScene, 0, 6, (D3OBJECTCB)d3_ToggleRLightCB,
                   (void *)on);
  d3_LightInvalidate(1);
}
/* tl:0x433ad0, end of a frame: counts it (the TL keeps no lights-changed flag and no shadow object buffers) */

void d3_EndFrame(char tick) {
  if (tick)
    d3_FrameCount++;
}
/* tl:0x433ae0 (0x43e200), draws the default scene through the Direct3D 8 device: clears the view, prepares the
   terrain's tiles, sorts the objects and lights for the frame (d3_LightCollect: clips the meshes), updates the
   lights' flicker and the shadows, sets the fog range by the terrain's far distance, then in one scene the sky, the
   terrain, the visible meshes with the device's lights (d3_DrawObject, then the mirror and the draw records they
   left), the shadows, the water and the particle systems; keeps the frame's counters in the d3_Stat... statistics
   (write-only). mask is unused in the TL. */

void d3_Render(unsigned int mask, char flag) {
  float d;
  DWORD cull;
  D3OBJECT *o;
  D3RENDERREC *g, *r;
  TSTEXTURE *tex;

  if (d3_Busy < 0)
    d3_Busy = 0;
  if (d3_EngineReady && !d3_Busy && d3_pCamera) {
    d3_Busy = 1;
    cull = D3DCULL_CCW;
    d8_Device->lpVtbl->Clear(d8_Device, 1, (D3DRECT *)&d3engine_ViewportInfo, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER,
                             d3_fog_color.col, 1.0f, 0);
    d3_fZMax = 0.0f;
    d3_MinZ_val = 1e10f;
    if (d3_Terrain)
      d3fl_Prepare(d3_Terrain);
    d3_MirrorObject = 0;
    d3_LightCollect(d3_pCamera, d3d_Cfg.shadows != 0);
    if (flag)
      d3_LightUpdate();
    if (d3d_Cfg.shadows)
      d3s_UpdateShadows();
    if (d3_Terrain) {
      if (d3_FogOn && d3_FogByDistance) {
        d = d3fl_FarDist(d3_Terrain, &d3_pCamera->pos, &d3_pCamera->matrix);
        if (d < d3_FogEnd2_ay6)
          d3_SetFogRange((1.0f - (d3_FogEnd2_ay6 - d) / d3_FogEnd2_ay6) * d3_FogBegin1, d);
        else
          d3_SetFogRange(d3_FogBegin1, d3_FogEnd2_ay6);
      }
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGSTART, *(DWORD *)&d3_FogBegin_val);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_FOGEND, *(DWORD *)&d3_flEndFog);
    }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_AMBIENT, 0xffffffff);
    d3_BeginScene(d3_FogOn, d3_fog_color.col, 1);
    if (d3_Sky)
      d3sky_Draw(d3_Sky);
    if (d3_Terrain)
      d3fl_DrawTiles(d3_Terrain);
    d3_ObjectsDrawn = 0;
    d3_ObjectsTested = 0;
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_LIGHTING, TRUE);
    for (o = d3l_Visible; o; o = o->nextLight)
      d3_DrawObject(o, 0);
    if (d3_MirrorObject)
      d3_MirRender((D3OBJECT *)d3_MirrorObject);
    for (g = d3_RenderList; g; g = g->nextGroup) {
      d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, (D3DMATRIX *)g->matrix);
      if (g->subset & 0x80000000)
        d3_LightSetup(g->radius, g->scale, g->obj->info->pts, &d3_MirPosMatrix, &d3_MirDirMatrix);
      else
        d3_LightSetup(g->radius, g->scale, g->obj->info->pts, 0, 0);
      for (r = g; r; r = r->next) {
        tex = r->tex;
        d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)tex->d3dtex);
        d3_SetBlendState(r->flags.b[0], (tex->bits & 1) * 2 | (r->flags.b[2] & 1), r->color,
                         (r->flags.b[2] >> 1) & 1, (tex->bits >> 3) & 1);
        if (!(tex->bits & 8) && ((r->subset >> 27) & 1) != (cull == D3DCULL_CW)) {
          cull = (~r->subset & 0x8000000 | 0x10000000) >> 27;
          d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CULLMODE, cull);
        }
        r->mesh->lpVtbl->DrawSubset(r->mesh, r->subset & 0x7ffffff);
      }
    }
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CULLMODE, d3d_TwoSided ? D3DCULL_NONE : D3DCULL_CCW);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_LIGHTING, FALSE);
    if (d3d_Cfg.shadows)
      d3s_DrawShadows(d3_pCamera);
    if (d3_Terrain)
      d3fl_DrawWaters(d3_Terrain, flag);
    pool_Clear(&d3_RenderPool);
    d3_RenderList = 0;
    par_DrawAll();
    d3_EndScene();
    if (d3_MinZ_val == 1e10f)
      d3_MinZ_val = 0.0f;
    d3_StatPolys = d3_SortCount_cnt;
    d3_StatDrawnVerts = d3_DrawnVerts_ari3;
    d3_StatTris = d3_TriCnt_val;
    d3_StatVerts = d3_VertexCount;
    d3_StatShadowTris = 0;
    d3_StatTexBytes = d3_TextureBytes_az7;
    d3_StatTexSwitches = d3_TexSwitches_val;
    d3_Busy--;
  }
}
/* 0x43e4d0, animates the objects of the default scene (and of all other scenes) */

void d3_Animate(unsigned int mask, char anim, char tick, char all) {
  unsigned long now;
  unsigned int flags, n, dt, fr = 0; /* @original: the unused 0 ranks fr before dt */
  int i;
  D3OBJECT *o;

  if (d3_Busy < 0)
    d3_Busy = 0;
  if (d3_EngineReady && !d3_Busy && d3_pCamera) {
    d3_Busy = 1;
    if (anim) {
      now = d3_Time;
      ts_UpdateScroll(now);
      flags = mask | 0x181;
      d3_ForEachObject(d3_DefaultScene, 0, flags, (D3OBJECTCB)d3anim_StepObject,
                       (void *)now);
      if (all) {
        for (i = 0; i < D3_MAX_SCENES; i++) {
          if (i != d3_CurrentScene && (o = d3_Scenes_afa5[i].first) &&
              o != &d3engine_ObjEnd) {
            do {
              d3_ForEachObject(d3_DefaultScene, o, flags,
                               (D3OBJECTCB)d3anim_StepObject,
                               (void *)(now | 0x80000000));
              o = o->next;
            } while (o != &d3engine_ObjEnd);
          }
        }
      }
      n = ++d3_Fps60Frames;
      dt = now - d3_Fps60Time;
      fr = tb_Delay;
      if (dt > 60 && dt > 0) {
        d3_Fps60Frames = 0;
        d3_Fps60Time = now;
        d3_Fps60 = n * 1000 / (dt * fr);
      }
      n = ++d3_Fps10Frames;
      dt = now - d3_Fps10Time;
      if (dt > 10 && dt > 0) {
        d3_Fps10Frames = 0;
        d3_Fps10Time = now;
        d3_Fps10 = n * 1000 / (dt * fr);
      }
    }
    d3_EndFrame(tick);
    d3_Busy--;
  }
}
/* tl:0x4340e0 (0x43e680), one frame: renders, then animates, the objects the mask selects; the TL clears the
   frame's drawing counters in between (tl:0x4340f5..) */

void d3_Frame(unsigned int mask, char flag, char tick) {
  d3_Render(mask, flag);
  d3_SortCount_cnt = 0;
  d3_TriCnt_val = 0;
  d3_VertexCount = 0;
  d3_DrawnVerts_ari3 = 0;
  d3_Animate(mask, flag, tick, 1);
}

void par_FreeBuffers(void);         /* tl:0x447bf0, d3_par.c */
void par_CreateBuffers(void);       /* tl:0x447c10, d3_par.c */
void d3s_ReleaseTargets(void);      /* tl:0x44c3d0, d3s.c */
void d3s_FreeAll(void);             /* tl:0x44c420, d3s.c */
void d3s_CreateTargets(void);       /* tl:0x44c440, d3s.c */
void d3sky_FreeBuffers(D3SKY *s);   /* tl:0x44f250, d3_sky.c */
void d3sky_CreateBuffers(D3SKY *s); /* tl:0x44f1d0, d3_sky.c */
/* tl:0x434120 (TL only), the device reset (main_WindowProc tl:0x51fc10, after the device was lost): releases what
   lives in D3DPOOL_DEFAULT (the particles' vertex buffer, the stock objects' animated meshes, every scene's
   terrain tiles, sky buffers and shadows, the shadow targets), resets the device (d8_Reset) and creates them again,
   relighting each scene's terrain; returns 0 when the device is still not usable. The name is ours
   Draft: the image keeps 0 in ebx (cmp eax, ebx for the pointer tests, mov [esi + 0x268], ebx, push ebx for
   d3d_SetConfig, mov al, bl for the 0 returned), ours tests with test eax, eax (tried: a local 0 for the store,
   a char result variable) */

char d3_ResetDevice(void) {
  D3BGF *m;
  int cur;
  int i;

  par_FreeBuffers();
  for (m = d3engine_ListStockStart.next; m != &d3_LstEndStock; m = m->next) {
    if (m->animMesh != 0) {
      d8_RefCount = m->animMesh->lpVtbl->Release(m->animMesh);
      m->animMesh = 0;
    }
  }
  if (d3_Terrain != 0)
    d3fl_FreeTiles(d3_Terrain);
  if (d3_Sky != 0)
    d3sky_FreeBuffers(d3_Sky);
  d3s_FreeAll();
  cur = d3_CurrentScene;
  for (i = 0; i < D3_MAX_SCENES; i++) {
    if (i != cur) {
      d3if_SelectScene(i, 1);
      if (d3_Terrain != 0)
        d3fl_FreeTiles(d3_Terrain);
      if (d3_Sky != 0)
        d3sky_FreeBuffers(d3_Sky);
      d3s_FreeAll();
    }
  }
  d3if_SelectScene(cur, 1);
  d3s_ReleaseTargets();
  d8_InvalidateObjects();
  d8_Reset();
  if (d8_TestCooperativeLevel() != 0)
    return 0;
  d8_RestoreObjects();
  d3d_SetConfig(0);
  par_CreateBuffers();
  if (d3_Terrain != 0)
    d3fl_Inflate(d3_Terrain);
  if (d3_Sky != 0)
    d3sky_CreateBuffers(d3_Sky);
  d3s_CreateTargets();
  for (i = 0; i < D3_MAX_SCENES; i++) {
    if (i != cur) {
      d3if_SelectScene(i, 1);
      if (d3_Terrain != 0) {
        d3fl_Inflate(d3_Terrain);
        d3_LightInvalidate(1);
      }
      if (d3_Sky != 0)
        d3sky_CreateBuffers(d3_Sky);
    }
  }
  d3if_SelectScene(cur, 1);
  d3_LightInvalidate(1);
  return 1;
}
/* 0x5eba80, per triangle vertex i: [i][0] the next vertex, [i][1] the previous one (the edge opposite i);
   d3s.c and d3_sm.c read it, its .rdata lies between vfs.c's and d3_fl.c's, among this unit's constants */
const int d3_TriEdge[3][2] = {{1, 2}, {2, 0}, {0, 1}};

D3SCENE *d3_DefaultScene = d3_Scenes_afa5; /* 0x5fb5b0, the current scene (d3.h) */
/* the initial render options (d3_Init hands them to d3d_SetConfig): filter, dither, perspective,
   subpixel and mirrors on, object shadows (main_OpenScreen sets them again), fill mode 3, mip filter 2 */
D3DCONFIG d3_DefaultD3DConfig = {1, 1, 1, 0, {0}, 3}; /* tl:0x624f54: 07 00 00 00 03 00 00 00 */
int d3if_SceneState0 =
    4; /* 0x5fb5c0, the scene pair's first dword: d3_interface's scene select saves and restores it */
int d3if_SceneState1 =
    15; /* 0x5fb5c4, the scene pair's second dword (d3_interface.c's write-only state) */
char d3_EditorMode =
    0; /* 0x633438, editor / tool mode (reasoned guess: the ortho view cameras, the type-6 lights
          and the on=0 relight; only ever set 0 in this build) */
int d3_FrameCount = 0; /* 0x63343c */
int d3_UnreadBss1 =
    0; /* 0x633440, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d3_CurrentScene = 0;  /* 0x633444 */
D3OBJECT *d3s_Object = 0; /* 0x633448, object the shadow polygons go to */
int d3_MirrorObject =
    0; /* 0x63344c, the object the frame's mirror was built for (0 none) */
unsigned char d3_Hardware = 0; /* 0x633450 */
unsigned char d3_EngineReady =
    0; /* 0x633451, engine up: set at the end of d3_Init, cleared in d3_Shutdown */
unsigned int d3_ClipOut = 0;    /* 0x633454, vertices in the clipped polygon */
unsigned int d3_ClipIn = 0;     /* 0x633458, vertices in the polygon to clip */
unsigned char d3_D3DActive = 0; /* 0x63345c, a Direct3D device was created */
unsigned char d3_NoTextures =
    0; /* 0x63345d, textures off (ecmd.c's ocmd_SetNoTextures; d3_DrawSortedD3D tests the byte) */
int d3_UnreadBss2[3] = {
    0}; /* 0x633460, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
int d3_ClipExtraTris = 0;       /* 0x63346c */
int d3_StatPolys = 0;           /* 0x633470, frame statistics */
int d3_StatTris = 0;            /* 0x633474 */
int d3_StatShadowTris = 0;      /* 0x633478 */
int d3_StatTexSwitches = 0;     /* 0x63347c */
int d3_StatTexBytes = 0;        /* 0x633480 */
int d3_StatVerts = 0;           /* 0x633484 */
int d3_StatDrawnVerts = 0;      /* 0x633488 */
unsigned int d3_Fps60 = 0;      /* 0x63348c, frames per second (two windows) */
unsigned int d3_Fps10 = 0;      /* 0x633490 */
int d3_ObjectsTested = 0;       /* 0x633494, objects tested / drawn */
int d3_ObjectsDrawn = 0;        /* 0x633498 */
unsigned int d3_SceneFlags = 0; /* 0x63349c */
D3COLORU d3_fog_color = {
    0}; /* 0x6334a0, the fog colour (the name: d3d_Clear's D3DCHECK string "d3_fog_color.col") */
char d3_FogOn = 0; /* 0x6334a4 */
unsigned char d3_FogByDistance =
    0; /* 0x6334a5, the byte right after d3_FogOn: when set, d3_Render clamps the fog end to the
          terrain's far distance (0x43e200); the scene setups of f3init.c / cm.c switch it off / on */
MPOOL *d3_RenderPool = 0; /* tl:0x661384, the frame's draw records (d3_Render, d3_Shutdown; ours) */
struct D3RENDERREC *d3_RenderList = 0; /* tl:0x661388, their first group (d3_Render; ours) */
unsigned int d3_Fps60Time = 0;   /* 0x6334a8 */
unsigned int d3_Fps60Frames = 0; /* 0x6334ac */
unsigned int d3_Fps10Time = 0;   /* 0x6334b0 */
unsigned int d3_Fps10Frames = 0; /* 0x6334b4 */
extern D3PARTSYS d3_ParEnd;
extern struct VFSDIR *d3io_StockDirectory;
float d3_flFarZ; /* 0xfc2564 */
D3ANIMDATA
d3engine_First; /* 0xfc2580, the head sentinel of the animation cache list (d3_anim.c): its next is the first animation */

float d3engine_VOfsVar;      /* 0xfc26ec */
D3OBJECT d3engine_ObjEnd; /* 0xfc2700, list end marker */
/* d3_TopLast is d3engine_ObjEnd.prev (0xfc28f4 = 0xfc2700 + 0x1f4): a macro in d3_engine.h */
float d3e_ScaleY;   /* 0xfc2944 */
float d3e_Aspect;   /* tl:0xfe7918, the screen's height / width against 3 / 4 (d3_SetViewport; ours) */
float d3_FogFactor; /* 0xfc2948 */
float d3_Dist2;    /* 0xfc294c */
D3VECTOR4
d3engine_Frustum[5]; /* 0xfc2960, corner directions of the view, then (0, 0, 1) */
float d3_FogBegin1;              /* 0xfc29bc */
unsigned int d3_RadixCnt[256]; /* 0xfc29c0 */
int d3_TextureBytes_az7;             /* 0xfc2dc0, texture bytes used this frame */
int d3_VertexCount;                /* 0xfc2dc4 */
D3SORTENT *d3_SortPtr;           /* 0xfc2dc8 */
unsigned int d3_SortCount_cnt;       /* 0xfc2dcc */
float d3_flInvFarZ;                /* 0xfc2dd4, 1 / d3_flFarZ */
float d3_flEndFog;                 /* 0xfc2dd8 */
float d3_flViewZScale;             /* 0xfc2ddc */
D3SORTENT *d3_SortBuffer;           /* 0xfc2de0 */
D3OBJECT *d3_pCamera;             /* 0xfc2dec, the camera object */
int d3engine_ScreenH_val;                  /* 0xfc2df0 */
int d3_ScreenW_ey6;                  /* 0xfc2df4 */
D3BGF
d3engine_ListStockStart; /* 0xfc2e00, the head sentinel of the stock object list (D3BGF, d3_io_t.h; 0x20c bytes up to
                            d3_FogBegin_val): its next at 0xfc2ffc is the list's first stock object, its prev at 0xfc3000 */
float d3_FogBegin_val; /* 0xfc300c */
D3CLIPINFO d3engine_ClipInfo_tbl[64]; /* 0xfc3020 */
float d3_FovX_apu7;              /* 0xfc4a20 */
D3BGF
d3_LstEndStock; /* 0xfc4a40, the end sentinel of the stock object list (D3BGF, d3_io_t.h): d3io_LoadObjectFile links new ones in before it */
float
    d3e_FovYVar; /* 0xfc4c4c, half the vertical view angle (d3_FovX_apu7 the horizontal one) */
D3VERTEX *d3_ClipLstArr[2][0x80]; /* 0xfc4c60, polygon vertex lists (ping-pong) */
D3CLIPSTATE
d3_stStateClip; /* 0xfc5060, d3_ClipNone, d3_ClipFlagA / B and the frustum planes d3_Planes (d3_engine.h) */
D3SORTENT *d3_lpDstRadix; /* 0xfc50c8 */
int d3e_EdgeXArray
    [4]; /* 0xfc50d0; d3s.c's edge table (d3s.c declares it extern), placed with d3_engine's commons */
int d3s_EdgeYTbl[4];    /* 0xfc50e0; with d3e_EdgeXArray */
D3OBJECT d3e_TopHead_rec; /* 0xfc5100, list start marker */
/* d3_TopFirst is d3e_TopHead_rec.next (0xfc52f0 = 0xfc5100 + 0x1f0): a macro in d3_engine.h */
float d3_ViewY_fz7;                   /* 0xfc5328 */
float d3_ZScale_jsu7;                  /* 0xfc532c */
float d3e_FogBegin2;               /* 0xfc5330, squared */
float d3_fZMax;                    /* 0xfc5338 */
float d3_FogEnd2_ay6;                 /* 0xfc5340 */
float d3_MinZ_val;                    /* 0xfc5344 */
float d3_ScaleXVal;                  /* 0xfc5348, projection */
D3VERTEX d3_aClipPool[128];        /* 0xfc5360, vertices made by the clipper */
int d3_TriCnt_val;                  /* 0xfc7b60 */
float d3_ZOffsetVal;                    /* 0xfc7b64 */
unsigned char d3_Noise_aho5[256][256]; /* 0xfc7b80 */
int d3_ViewBottomEffect_val;              /* 0xfe73a4 */
float d3_ViewX_py9;                   /* 0xfe73a8 */
float d3_UOfs_ati5;                    /* 0xfe73ac */
float d3_fZNear;                   /* 0xfe73b4 */
float d3e_ZSavedFar;               /* 0xfe73bc, d3_flFarZ while the fog is off */
D3SORTENT *d3_RadixSrc_tz8;           /* 0xfe73c0 */
float d3_ViewHeight;                   /* 0xfe73c4 */
float d3_ViewW_afi5;                   /* 0xfe73c8 */
D3INITCFG d3engine_CfgInfo;                 /* 0xfe73e0 */
D3ANIMDATA
d3anim_Last; /* 0xfe7440, the end sentinel of the animation cache list (d3_anim.c): new animations are linked in before it */
int d3_DrawnVerts_ari3; /* 0xfe75b0, vertices drawn this frame (d3_DrawSorted resets it) */
int d3_TexSwitches_val;   /* 0xfe75b4 */
float d3_HalfH_val;           /* 0xfe75b8 */
float d3_YAngHalf;      /* 0xfe75bc */
D3SORTENT *d3engine_SortTmpPtr;    /* 0xfe75c0 */
D3TRIFUNC d3_TriangleFuncs[6]; /* 0xfe75e0, software triangle fillers by mode */
float d3_WHalf;           /* 0xfe75f8 */
float d3_XCenter;         /* 0xfe75fc */
float d3engine_XAngleHalf;      /* 0xfe7600 */
float d3_flCentreY;         /* 0xfe7604 */
D3RECT d3engine_ViewportInfo;       /* 0xfc2930 */
unsigned char *d3s_Dst;   /* 0xfc2940 */
int d3s_CEdge[3];         /* 0xfc29b0 */
int d3engine_SlopeC_val; /* 0xfc2dd0, slope of the interpolated value along the left edge */
int d3e_SlopeL_val; /* 0xfc2de4 */
int d3s_CL_ps7;     /* 0xfc2de8, interpolated value at the left edge */
int d3e_SlopeR; /* 0xfc2df8 */
int d3s_nXL;     /* 0xfc5334 */
int d3s_XRVal;     /* 0xfc533c */
D3SCENE d3_Scenes_afa5[D3_MAX_SCENES]; /* 0xfd7ba0 */
int d3s_SpanLength;                  /* 0xfe73a0 */
unsigned short *d3s_Dst16_py7;        /* 0xfe73b0 */
int d3s_Area_kz7;                     /* 0xfe73b8 */
int d3s_Fill;                     /* 0xfe75ac */
