/* d3_interface -- 0x446e10..0x44aa10, the old d3_obj.c joined (its .data, d3o_LightSet / d3o_FogSet 0x5fbcfc, heads
   the block of the d3_interface literals); ends before d3_int_io.c (codegen).
   unit of rea 8cef7d5b (src/game/d3_interface.c); boundaries in decl/text.dcl */
#line 1 "D:\\develop\\Units\\d3\\d3_interface.c"
/* d3_interface.c -- "D:\develop\Units\d3\d3_interface.c" (string at 0x5fbd94): the engine's object API
   (creating, deleting, showing objects) and the scene switch. Starts at 0x446e10 (after the d3_fl TU,
   whose last function is d3fl_SetShift at 0x446dc0) and ends before 0x44a2c0 (the scene writer after it is
   d3_wr_io.c).
   Functions are kept in their original order. Names are ours.
   @named_by leaked
   @boundary plausible */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <d3d.h>
#define d3_SetParent                                                           \
  d3_SetParent_void /* d3.h declares it void; it returns char */
#include "d3.h"
#undef d3_SetParent
#include "d3_vec.h"
#include "d3_engine.h"
/* d3_mir.h types d3_MirDrawObject / d3_MirBeginFrame with D3MIRROR *; d3_engine.h keeps the D3OBJECT * views. */
#define d3_MirDrawObject d3_Unk4550e0_mirview
#define d3_MirBeginFrame d3_Unk4554b0_mirview
#include "d3_mir.h"
#undef d3_MirDrawObject
#undef d3_MirBeginFrame
#ifdef DCP_TARGET_tl /* d3_d3d.h declares the exe's viewport object; the TL's d3d_Viewport is a D3DVIEWPORT8 (below) */
#define d3d_Viewport d3d_Viewport_exe
#endif
#include "d3_d3d.h"
#ifdef DCP_TARGET_tl
#undef d3d_Viewport
#endif
#include "d3_fl.h"
#include "d3_interface.h"
#include "bio.h"
#include "d3_light.h"
#include "data_views.h"
#include "f3init.h"
#include "ch.h"
#include "d3_int_io.h"
#include "d3_io_t.h"
#include "d3_par.h"
#include "d3_sky.h"
#include "d3_sm.h"
#include "d3_tools.h"
#include "d3s.h"
#include "dd_vesa_types.h"
#include "err.h"
#include "f3gm.h"
#include "mem.h"
#include "ts_texture.h"
#include "d3_pose.h"
#ifdef DCP_TARGET_tl
#include "d8_com.h" /* d3if_PrecacheCB's PreLoad */
/* what the TL's d3_ScreenToUV / d3_CornerCB use of <d3d8.h> and <d3dx8math.h>, which do not compile beside the
   exe's <d3d.h> (dd_vesa_types.h, ts_texture.h): d8_vesa.h's D3DDISPLAYMODE d8_DisplayMode (tl:0x1473760), the
   TL's viewport and projection (src/tl/d3_d3d.c), D3DX's projections and d3anim_WriteVerts (src/tl/d3_anim.c) */
extern struct { UINT Width, Height, RefreshRate; int Format; } d8_DisplayMode;
extern struct { DWORD X, Y, Width, Height; float MinZ, MaxZ; } d3d_Viewport; /* tl:0xff7ae0 */
extern D3MATRIX d3d_Projection;                                               /* tl:0xff7b00 */
D3VECTOR *__stdcall D3DXVec3Project(D3VECTOR *out, const D3VECTOR *v, const void *viewport, const D3MATRIX *proj,
                                    const D3MATRIX *view, const D3MATRIX *world);
D3VECTOR *__stdcall D3DXVec3TransformCoord(D3VECTOR *out, const D3VECTOR *v, const D3MATRIX *m);
typedef struct D3ANIMVERT { /* an animated mesh vertex (src/tl/d3_anim.c) */
  float x, y, z;
  float nx, ny, nz;
  float u, v;
} D3ANIMVERT;
void d3anim_WriteVerts(D3SURF *s, int *repeat, D3ANIMVERT *v, float *radius); /* tl:0x42ee30 */
#endif
/* clang-format off */
void dd_Clear(D3RECT *rect, unsigned char r, unsigned char g, unsigned char b);  /* 0x41e100, @original: dd_vesa.c defines it with (RECT *, int r, int g, int b) and this unit does not include dd_vesa.h; it passes the fog colour's bytes unwidened (mov cl,al / mov al,ah / mov dl,[..]; push) and its D3RECT viewport */
/* clang-format on */

void d3fl_FreeMap(
    D3FLMAP *
        map); /* 0x43ff90, d3_fl.c; declared here because a d3_fl.h prototype perturbs d3_tools.c's d3t_UpdateSunRays */
int d3fl_Prerender(
    D3FLMAP *
        map); /* 0x446180, d3_fl.c; declared here for the same reason (a d3_fl.h prototype perturbs d3_tools.c) */
/* 0x446e10, creates a mesh object named `name` (loading its mesh data), optionally as a child of `a`,
   at pos / rot; returns the object or 0 when the mesh could not be loaded */
D3OBJECT *d3_CreateObject(D3OBJECT *a, const D3VECTOR *pos, const D3VECTOR *rot,
                          char *name) {
  D3OBJECT *obj;
  unsigned int i, n;
  struct TSTEXTURE **tex;

  obj = d3_SpawnObject(4, name);
  if (obj) {
    if (a)
      d3_AddChild(a, obj);
    if (!d3io_FindStock(name))
      d3io_LoadObject(name, name);
    d3_AttachMesh(obj, 0, name);
    if (obj->material && obj->material->surf[0].mesh) {
      for (i = 0; i < obj->material->nsurf; i++) {
        if (obj->material->surf[i].mesh) {
          n = obj->material->surf[i].mesh->ntex;
          tex = (struct TSTEXTURE **)obj->material->surf[i].texHandles;
          for (; n > 0; n--, tex++)
            if (*tex)
#ifdef DCP_TARGET_tl
              tex_Reload(*tex);
#else
              tex_Reload(*tex, 0);
#endif
        }
      }
      d3_SetObjectPos(obj, pos);
      d3_SetObjectRot(obj, rot);
      if (!a)
        d3_LinkTop(obj);
      return obj;
    }
    d3_DisposeObject(obj);
  }
  return 0;
}
/* 0x446f30, switches the texture set of a mesh part: loads the textures named in the part's table for
   `set` in place of the current ones (reloading them when `reload`) */

char d3if_SelectTextureSet(D3OBJECT *obj, D3SURF *surf, unsigned char set,
                           char reload) {
  char ok = 1;
  int i;
  TSTEXTURE *old;
  struct TSTEXTURE *tex;
  char *name;
  unsigned char opts, fmt;
#ifdef DCP_TARGET_tl
  char buf1[256];
#else
  char buf1[256], buf2[256];
  int j, replaced;
#endif
  D3BGF *ops;

  if (!obj || !obj->material || !surf)
    return 0;
  if (set == surf->texSet)
    return 1;
  obj->state |= 4;
#ifndef DCP_TARGET_tl /* the TL's D3MESH has no mirror copy (d3.h; d3if_SelectTextureSet tl:0x43ae80) */
  obj->material->mirrorSource = 0;
  if (obj->material->mirrorPoints) {
    mem_Free(obj->material->mirrorPoints);
    obj->material->mirrorPoints = 0;
  }
  if (obj->material->mirrorPolys) {
    mem_Free(obj->material->mirrorPolys);
    obj->material->mirrorPolys = 0;
  }
#endif
  ops = surf->mesh;
  if (set < ops->nsets) {
    for (i = 0; i < ops->ntex; i++) {
      surf->texSet = set;
      name = ops->texnames + (ops->ntex * set + i) * 0x40;
      if (*name && (old = ((TSTEXTURE **)surf->texHandles)[i]) != 0) {
        tex_GetParams(old, &opts, &fmt);
        tex = tex_Load(name, old->flags, opts, fmt);
        if (tex) {
#ifdef DCP_TARGET_tl /* tl:0x43ae80: the texture goes into both halves of the part's handle table, no triangle
                        is touched (the TL draws the part's mesh with its handles) */
          if (reload)
            tex_Reload(tex);
          ((struct TSTEXTURE **)surf->texHandles)[i] = tex;
          ((struct TSTEXTURE **)surf->texHandles)[ops->ntex + i] = tex;
#else
          D3TRI *t;

          replaced = 0;
          if (reload)
            tex_Reload(tex, 0);
          ((struct TSTEXTURE **)surf->texHandles)[i] = tex;
          t = surf->tris;
          for (j = 0; j < surf->ntris; j++, t++)
            if (t->src->mat == i) {
              t->tex = tex;
              replaced++;
            }
          if (!replaced)
            sprintf(
                buf2,
                "SelectTextureSet: no polys w/ %s found to replace w/ %s in %s",
                old->name, name, obj->name);
#endif
          tex_Release(old);
        } else {
          sprintf(buf1,
                  "SelectTextureSet: cannot replace %s with %s (new not found) "
                  "in %s",
                  old->name, name, obj->name);
          ok = 0;
        }
      }
    }
  } else
    ok = 0;
  return ok;
}
/* 0x447190, unlinks and disposes an object */

char d3if_Delete(D3OBJECT *obj) {
  if (obj) {
    d3_Unlink(obj);
    d3_DisposeObject(obj);
    return 1;
  }
  return 0;
}
/* 0x4471b0, hides (show = 0: type saved in +0x21c and set to 1) or shows an object again */

char d3if_Show(D3OBJECT *obj, char show) {
  char buf[64];
  char *p, *q;

  if (obj) {
    if (show) {
      if (obj->type == 1) {
        if (obj->name[0] == '!') {
          p = obj->name + 1;
          q = buf;
          while ((*q++ = *p++))
            ;
          p = buf;
          q = obj->name;
          while ((*q++ = *p++))
            ;
        }
        if (obj->type0 == 5 || obj->type0 == 6)
          d3_LightInvalidate(0);
        obj->type = obj->type0;
        return 1;
      }
    } else if (obj->type != 1) {
      obj->type0 = obj->type;
      obj->type = 1;
    }
    return 1;
  }
  return 0;
}
/* 0x447260, d3_ForEachObject callback of d3if_ShowTree (the same as d3if_Show, without the type 6 test) */

char d3if_ShowCB(D3OBJECT *obj, char show) {
  char buf[64];
  char *p, *q;

  if (show) {
    if (obj->type == 1) {
      if (obj->name[0] == '!') {
        p = obj->name + 1;
        q = buf;
        while ((*q++ = *p++))
          ;
        p = buf;
        q = obj->name;
        while ((*q++ = *p++))
          ;
      }
      if (obj->type0 == 5)
        d3_LightInvalidate(0);
      obj->type = obj->type0;
      return 1;
    }
  } else if (obj->type != 1) {
    obj->type0 = obj->type;
    obj->type = 1;
  }
  return 1;
}
/* 0x447300, d3if_Show for an object and everything below it */

char d3if_ShowTree(D3OBJECT *obj, char show) {
  if (obj) {
    d3_ForEachObject(d3_DefaultScene, obj, 0x3ff, (D3OBJECTCB)d3if_ShowCB,
                     (void *)(unsigned char)show);
    return 1;
  }
  return 0;
}
/* 0x447340, reloads the mesh data of an object from the file `name` */

char d3if_Reload(D3OBJECT *obj, char *name) {
  D3OBJECT *next, *g;

  if (obj) {
    if (obj->child) {
      d3_DisposeObject(obj->child);
      obj->child = 0;
    }
    next = obj->next;
    if (next && !(next->state & 1)) {
      g = d3_NextGroup(obj);
      d3_DisposeObject(next);
      obj->next = g;
    }
    d3_FreeMesh(obj);
    d3io_LoadObject(name, name);
    d3_AttachMesh(obj, 0, name);
#ifdef DCP_TARGET_tl
    tex_ReloadAll(0);
#else
    tex_ReloadAll(0, 0);
#endif
    if (obj->material && obj->material->surf[0].mesh) {
      d3_RelightObject(obj);
      return 1;
    }
  }
  return 0;
}
/* 0x4473f0, empties the current scene: all objects, particle systems, the map, the sky, and resets
   the lighting globals */

void d3if_Reset(void) {
  int i;
  D3LIGHTSET *l;

  while (d3_TopFirst != &d3engine_ObjEnd)
    d3_DisposeObject(d3_TopFirst);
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
  d3_TopFirst = &d3engine_ObjEnd;
  d3_TopLast = &d3e_TopHead_rec;
  d3_SunColor.x = 0;
  d3_SunColor.y = 0;
  d3_SunColor.z = 0;
#ifndef DCP_TARGET_tl /* the TL keeps no grey of the ambient colour (the software lighting's) */
  d3if_Gray = 200.0f;
#endif
  d3_AmbientColor.x = 200.0f;
  d3_AmbientColor.y = 200.0f;
  d3_AmbientColor.z = 200.0f;
  for (i = 0; i < 6; i++) {
    d3if_Fog[i].col.col = 0;
    d3if_Fog[i].end = 0;
    d3if_Fog[i].start = 0;
  }
  for (i = 0; i < 7; i++) {
    d3i_Levels_arr[i].amb.x = d3_AmbientColor.x;
    d3i_Levels_arr[i].amb.y = d3_AmbientColor.y;
    d3i_Levels_arr[i].amb.z = d3_AmbientColor.z;
    d3i_Levels_arr[i].sun.x = d3_SunColor.x;
    d3i_Levels_arr[i].sun.y = d3_SunColor.y;
    d3i_Levels_arr[i].sun.z = d3_SunColor.z;
    D3_COPY(d3i_Levels_arr[i].fog, offset d3if_Fog, sizeof(d3i_Levels_arr[i].fog));
  }
  d3if_MegaCam = 0;
  d3if_CamSeite = 0;
  d3if_CamVorne = 0;
  d3if_CamOben = 0;
  d3if_CreateCameras();
  d3_SceneFlags = 0;
  d3if_SceneState0 = 4;
  d3if_SceneState1 = 0xf;
  d3_Scenes_afa5[d3_CurrentScene].last = 0;
  d3_Scenes_afa5[d3_CurrentScene].first = 0;
  d3_Scenes_afa5[d3_CurrentScene].dirty = 0;
  d3_Scenes_afa5[d3_CurrentScene].loaded = 0;
  d3_Scenes_afa5[d3_CurrentScene].name[0] = 0;
}
/* 0x4475f0, initializes an empty scene: its first object is a camera ("MegaCam") */

char d3if_InitScene(D3SCENE *s) {
  D3OBJECT *cam;
  int i;

  if (s && !s->first && !s->parHead) {
    cam = d3_SpawnObject(3, "MegaCam");
    s->campos.x = 0;
    s->campos.y = 0;
    s->campos.z = -256.0f;
    d3_SetObjectPos(cam, &s->campos);
    s->camrot.y = 0;
    s->camrot.x = 0;
    s->camrot.z = 0;
    d3_SetObjectRot(cam, &s->camrot);
    cam->scene = s;
    cam->next = &d3engine_ObjEnd;
    cam->prev = &d3e_TopHead_rec;
    cam->state |= 3;
    s->first = s->last = s->cam = cam;
    s->parHead = &d3_ParEnd;
    s->parTail = &d3if_ParLst;
#ifndef DCP_TARGET_tl /* no hardware in the TL's D3SCENE (include/d3_types.h) */
    s->hardware = d3_Hardware;
#endif
    s->sceneFlags = 0;
    s->amb.x = 200.0f;
    s->amb.y = 200.0f;
    s->amb.z = 200.0f;
    s->map = 0;
    s->sky = 0;
    s->mapSize = 0;
    s->hmap = 0;
    s->sun.x = 0;
    s->sun.y = 0;
    s->sun.z = 0;
    s->fog.col.col = 0;
    s->fog.end = 0;
    s->fog.start = 0;
    for (i = 0; i < 6; i++) {
      s->fogs[i].col.col = s->fog.col.col;
      s->fogs[i].start = s->fog.start;
      s->fogs[i].end = s->fog.end;
    }
    for (i = 0; i < 7; i++) {
      s->levels[i].amb.x = s->amb.x;
      s->levels[i].amb.y = s->amb.y;
      s->levels[i].amb.z = s->amb.z;
      s->levels[i].sun.x = s->sun.x;
      s->levels[i].sun.y = s->sun.y;
      s->levels[i].sun.z = s->sun.z;
      D3_COPY3(s->levels[i].fog, s->fogs, sizeof(s->levels[i].fog));
    }
    s->state0 = 4;
    s->state1 = 0xf;
    return 1;
  }
  return 0;
}

#ifdef DCP_TARGET_tl
void d3if_PrecacheCB(D3OBJECT *obj);

/* tl:0x43b680, the TL's d3if_Prerender: clears the slots' precached bit (0x40) and precaches; no scene, no map
   prerender. The TL has it before d3if_PrecacheCB (tl:0x43b6c0), the exe after (0x447800 / 0x447860) */
void d3if_Prerender(char map) {
  unsigned int i;

  for (i = 0; i < d3_TexCount; i++)
    tst_Textures[i].bits &= 0xbf;
  d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3if_PrecacheCB);
}
#endif

/* 0x447800, d3_ForEachObject2 callback: precaches the textures of the object's mesh */
void d3if_PrecacheCB(D3OBJECT *obj) {
  D3SURF *info;
  TSTEXTURE **tex;
  int i, n;

  info = obj->info;
  if (info && info->mesh) {
    n = info->mesh->ntex;
    tex = info->texHandles;
#ifdef DCP_TARGET_tl /* tl:0x43b6c0, the TL's: preloads each texture not yet precached (the slot's bit 0x40, cleared by
                        d3if_Prerender) through IDirect3DResource8::PreLoad (include/d8_com.h) */
    for (i = 0; i < n; i++)
      if (tex[i] && tex[i]->d3dtex && !(tex[i]->bits & 0x40)) {
        ((D8RES *)tex[i]->d3dtex)->lpVtbl->PreLoad((D8RES *)tex[i]->d3dtex);
        tex[i]->bits |= 0x40;
      }
#else
    for (i = 0; i < n; i++)
      if (tex[i] && tex[i]->d3dtex && !tex[i]->precached) {
        d3d_PrecacheTexture(tex[i]->d3dtex);
        tex[i]->precached = 1;
      }
#endif
  }
}
#ifndef DCP_TARGET_tl
/* 0x447860, precaches the textures of all objects (inside Begin/EndScene) and prerenders the map */

void d3if_Prerender(char map) {
  unsigned int i;

  for (i = 0; i < d3_TexCount; i++)
    tst_Textures[i].bits &= 0x7f;
  d3d_Device->lpVtbl->BeginScene(d3d_Device);
  d3_ForEachObject2(d3_DefaultScene, 0, 0x40, d3if_PrecacheCB);
  if (d3_Terrain && map)
    d3fl_Prerender(d3_Terrain);
  d3d_Device->lpVtbl->EndScene(d3d_Device);
}
#endif
/* 0x4478e0, makes scene `index` the current one: saves the engine's global state into the old scene and
   loads the new scene's; with `keep` the objects, sky and map of the old state stay as they are */

char d3if_SelectScene(int index, char keep) {
  D3OBJECT *cam;

  if (index >= 0x40)
    return 0;
  if (index != d3_CurrentScene) {
#ifndef DCP_TARGET_tl /* tl:0x43b720: the TL has no mirror planes */
    if (!keep && d3_Mirror.obj && d3_Mirror.planes) {
      mem_Free(d3_Mirror.planes);
      d3_Mirror.planes = 0;
      d3_Mirror.obj = 0;
      d3_Mirror.info = 0;
    }
#endif
    d3_Scenes_afa5[d3_CurrentScene].first = d3_TopFirst;
    d3_Scenes_afa5[d3_CurrentScene].last = d3_TopLast;
    if (d3_Scenes_afa5[d3_CurrentScene].first == &d3engine_ObjEnd &&
        d3_Scenes_afa5[d3_CurrentScene].last == &d3engine_ObjEnd) {
      d3_Scenes_afa5[d3_CurrentScene].last = 0;
      d3_Scenes_afa5[d3_CurrentScene].first = 0;
    }
    d3_Scenes_afa5[d3_CurrentScene].parHead = d3_ParHead;
    d3_Scenes_afa5[d3_CurrentScene].parTail = d3_ParTail;
    if (d3_Scenes_afa5[d3_CurrentScene].parHead == &d3_ParEnd &&
        d3_Scenes_afa5[d3_CurrentScene].parTail == &d3_ParEnd) {
      d3_Scenes_afa5[d3_CurrentScene].parTail = 0;
      d3_Scenes_afa5[d3_CurrentScene].parHead = 0;
    }
    d3_Scenes_afa5[d3_CurrentScene].map = d3_Terrain;
    d3_Scenes_afa5[d3_CurrentScene].sky = d3_Sky;
    d3_Scenes_afa5[d3_CurrentScene].sceneFlags = d3_SceneFlags;
    d3_Scenes_afa5[d3_CurrentScene].amb.x = d3_AmbientColor.x;
    d3_Scenes_afa5[d3_CurrentScene].amb.y = d3_AmbientColor.y;
    d3_Scenes_afa5[d3_CurrentScene].amb.z = d3_AmbientColor.z;
    d3_Scenes_afa5[d3_CurrentScene].sun.x = d3_SunColor.x;
    d3_Scenes_afa5[d3_CurrentScene].sun.y = d3_SunColor.y;
    d3_Scenes_afa5[d3_CurrentScene].sun.z = d3_SunColor.z;
    D3_COPY(d3_Scenes_afa5[d3_CurrentScene].levels, offset d3i_Levels_arr,
            sizeof(d3_Scenes_afa5[d3_CurrentScene].levels));
    d3_Scenes_afa5[d3_CurrentScene].fog.col.col = d3_fog_color.col;
    d3_Scenes_afa5[d3_CurrentScene].fog.start = d3_FogBegin1;
    d3_Scenes_afa5[d3_CurrentScene].fog.end = d3_FogEnd2_ay6;
    D3_COPY(d3_Scenes_afa5[d3_CurrentScene].fogs, offset d3if_Fog,
            sizeof(d3_Scenes_afa5[d3_CurrentScene].fogs));
    d3_Scenes_afa5[d3_CurrentScene].state0 = d3if_SceneState0;
    d3_Scenes_afa5[d3_CurrentScene].state1 = d3if_SceneState1;
#ifndef DCP_TARGET_tl
    d3_Scenes_afa5[d3_CurrentScene].hardware = d3_Hardware;
#endif
    cam = d3if_MegaCam;
    d3_Scenes_afa5[d3_CurrentScene].cam = cam;
    if (cam) {
      d3_Scenes_afa5[d3_CurrentScene].campos.x = cam->pos.x;
      d3_Scenes_afa5[d3_CurrentScene].campos.y = cam->pos.y;
      d3_Scenes_afa5[d3_CurrentScene].campos.z = cam->pos.z;
      d3_Scenes_afa5[d3_CurrentScene].camrot.x = cam->rotation.x;
      d3_Scenes_afa5[d3_CurrentScene].camrot.y = cam->rotation.y;
      d3_Scenes_afa5[d3_CurrentScene].camrot.z = cam->rotation.z;
    }
    if (!d3_Scenes_afa5[index].first)
      d3if_InitScene(&d3_Scenes_afa5[index]);
    d3_TopFirst = d3_Scenes_afa5[index].first;
    d3_pCamera = 0;
    d3_TopLast = d3_Scenes_afa5[index].last;
    d3_ParHead = d3_Scenes_afa5[index].parHead;
    d3_ParTail = d3_Scenes_afa5[index].parTail;
    d3_Terrain = d3_Scenes_afa5[index].map;
    d3_Sky = d3_Scenes_afa5[index].sky;
    d3if_SceneState0 = d3_Scenes_afa5[index].state0;
    d3if_SceneState1 = d3_Scenes_afa5[index].state1;
    d3_SceneFlags = d3_Scenes_afa5[index].sceneFlags;
    d3_AmbientColor.x = d3_Scenes_afa5[index].amb.x;
    d3_AmbientColor.y = d3_Scenes_afa5[index].amb.y;
    d3_AmbientColor.z = d3_Scenes_afa5[index].amb.z;
    d3_SunColor.x = d3_Scenes_afa5[index].sun.x;
    d3_SunColor.y = d3_Scenes_afa5[index].sun.y;
    d3_SunColor.z = d3_Scenes_afa5[index].sun.z;
#ifndef DCP_TARGET_tl
    d3if_Gray = d3_AmbientColor.x * 0.3f + d3_AmbientColor.y * 0.59f +
                d3_AmbientColor.z * 0.11f;
#endif
    D3_COPY_TO(offset d3if_Fog, d3_Scenes_afa5[index].fogs,
               sizeof(d3_Scenes_afa5[index].fogs));
    D3_COPY_TO(offset d3i_Levels_arr, d3_Scenes_afa5[index].levels,
               sizeof(d3_Scenes_afa5[index].levels));
    d3_CurrentScene = index;
    d3_DefaultScene = &d3_Scenes_afa5[index];
    if (d3if_LastMegaCamPtr == d3if_MegaCam)
      d3if_LastMegaCamPtr = d3_Scenes_afa5[index].cam;
    d3if_MegaCam = d3_Scenes_afa5[index].cam;
    if (d3if_MegaCam) {
      d3_SetObjectPos(d3if_MegaCam, &d3_Scenes_afa5[index].campos);
      d3_SetObjectRot(d3if_MegaCam, &d3_Scenes_afa5[index].camrot);
      d3_SetCamera(d3if_MegaCam);
    }
    if (!keep) {
      if (!d3_Terrain) {
        if (d3sm_Shadow)
          d3sm_Build(d3sm_Shadow, 0);
        else {
          d3sm_Shadow = d3sm_Create(0, -d3s_ShadowMapSize, 1);
          d3_ForEachObject2(d3_DefaultScene, 0, 0xc0, d3s_ResetShadows);
        }
      } else if (d3sm_Shadow) {
        d3sm_Destroy(d3sm_Shadow);
        d3sm_Shadow = 0;
      }
#ifndef DCP_TARGET_tl /* the TL has no sort buffer (tl:0x43bbb4 resets the count only) */
      d3_SortPtr = d3_SortBuffer;
#endif
      d3_SortCount_cnt = 0;
      d3_SetFog(d3_Scenes_afa5[index].fog.start, d3_Scenes_afa5[index].fog.end,
                d3_Scenes_afa5[index].fog.col.c);
    }
  }
  if (!keep) {
#ifndef DCP_TARGET_tl /* tl:0x43bbc6 / 0x43bbda: the TL evicts no textures here (Direct3D 8 manages them) and
                         only sets the flag */
    d3if_TexturesEvicted = 0;
    if (d3_Hardware && d3d_D3D && d3_Busy <= 0 &&
        (d3if_SceneSwitches++ & 0xf) == 0 &&
        (d3d_hr_ayu7 = d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)) != 0)
      d3d_Error(__FILE__, 682,
                "d3d_D3D->lpVtbl->EvictManagedTextures(d3d_D3D)");
#endif
    d3if_TexturesEvicted = 1;
  }
  return 1;
}
/* 0x447e60, empties scene `index`: the current one with d3if_Reset, any other by switching to it (keeping the
   engine state) and freeing its objects, particle systems, map and sky */

char d3if_ClearScene(int index) {
  int cur;

  char ret = 0;
  if (index >= 0 && index < 0x40) {
    if (index != d3_CurrentScene) {
      if (d3_Scenes_afa5[index].first) {
        cur = d3_CurrentScene;
        d3if_SelectScene(index, 1);
        while (d3_TopFirst != &d3engine_ObjEnd)
          d3_DisposeObject(d3_TopFirst);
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
        if (d3_Scenes_afa5[index].events) {
          mem_Free(d3_Scenes_afa5[index].events);
          d3_Scenes_afa5[index].events = 0;
        }
        d3_SceneFlags = 0;
        d3if_MegaCam = 0;
        if (cur != d3_CurrentScene)
          d3if_SelectScene(cur, 1);
      }
    } else
      d3if_Reset();
    ret = 1;
  }
  return ret;
}
/* 0x447f70, d3_ForEachObject callback of d3if_MoveObject: moves one object of the tree to the new scene and
   deletes the particle systems attached to it */

char d3if_MoveCB(D3OBJECT *obj, D3IFMOVE *m) {
  D3PARTSYS *p, *next;

#ifndef DCP_TARGET_tl /* the TL's (tl:0x43bd00) keeps no light records (the hardware lights) */
  d3_ForEachObject(m->from, 0, 7, (D3OBJECTCB)d3_LightRemoveRecords, obj);
#endif
  obj->scene = m->to;
  for (p = m->from->parHead; p != &d3_ParEnd; p = next) {
    next = p->next;
    if (p->obj.parent == obj)
      par_Delete(p);
  }
  return 1;
}
/* 0x447fd0, moves the top-level object `obj` (with its children) from scene `from` to the end of scene `to` */

char d3if_MoveObject(D3OBJECT *obj, D3SCENE *from, D3SCENE *to) {
  D3IFMOVE m;
  D3OBJECT *o;

  if (!obj || !from || !to || obj->parent)
    return 0;
  if (from == to)
    return 1;
  if (from == d3_DefaultScene) {
    from->first = d3_TopFirst;
    from->last = d3_TopLast;
    from->parHead = d3_ParHead;
    from->parTail = d3_ParTail;
  }
  for (o = from->first; o != &d3engine_ObjEnd; o = o->next)
    if (o == obj)
      break;
  if (o != obj)
    return 0;
  if (obj->prev == &d3e_TopHead_rec)
    from->first = obj->next;
  else
    obj->prev->next = obj->next;
  if (obj->next == &d3engine_ObjEnd)
    from->last = obj->prev;
  else
    obj->next->prev = obj->prev;
  if (from == d3_DefaultScene) {
    d3_TopFirst = from->first;
    d3_TopLast = from->last;
    d3_ParHead = from->parHead;
    d3_ParTail = from->parTail;
  }
  m.from = from;
  m.to = to;
  d3_ForEachObject(from, obj, 0x3ff, (D3OBJECTCB)d3if_MoveCB, &m);
  if (to == d3_DefaultScene) {
    to->first = d3_TopFirst;
    to->last = d3_TopLast;
    to->parHead = d3_ParHead;
    to->parTail = d3_ParTail;
  } else if (!to->first)
    d3if_InitScene(to);
  obj->next = &d3engine_ObjEnd;
  o = to->last;
  o->next = obj;
  obj->prev = o;
  to->last = obj;
#ifndef DCP_TARGET_tl /* the TL's (tl:0x43bd50) builds no geometry (the stock object's D3DX mesh is drawn) */
  d3_InflateObject(obj);
#endif
  if (to == d3_DefaultScene) {
    d3_TopFirst = to->first;
    d3_TopLast = to->last;
    d3_ParHead = to->parHead;
    d3_ParTail = to->parTail;
  }
  return 1;
}
#ifndef DCP_TARGET_tl /* the TL defines both in shp.c (tl:0x46bdd0 / 0x46be20) */
/* 0x4481e0, releases a sprite texture */

void d3if_FreeSprite(struct TSTEXTURE *t) {
  if (t)
    tex_Release(t);
}
/* 0x448200, loads a sprite texture (alpha 0x7f) */

struct TSTEXTURE *d3if_LoadSprite(char *name, char glow) {
  D3IFTEXFLAGS f;
  struct TSTEXTURE *t;

  memset(&f, 0, sizeof f);
  f.bits.alpha = 0x7f;
  f.bits.glow = glow;
  if (d3d_Device && (d3d_UsedCard.info.alphablend)) {
    t = tex_Load(name, f.raw, 0, 0);
    if (t)
      tex_Reload(t, 0);
    return t;
  }
  return 0;
}
#endif

#define D3D_VERTEX_STRUCT D3DFVF_TLVERTEX

#ifndef DCP_TARGET_tl /* the TL has no d3if_DrawSprite: its d3_interface holds neither its 255.0 nor its D3DCHECK
                         texts, and the TL's d2 does not call it */
/* 0x448270, draws sprite `t` centred at screen position x, y, rotated by `angle`, scaled by sx, sy, with
   alpha 0..1, over the whole screen */
char d3if_DrawSprite(TSTEXTURE *t, int x, int y, float angle, float sx,
                     float sy, float alpha) {
  unsigned char a;
  float w, h, vx, vy;
  float size, s, c;
  D3DTLVERTEX TurboBuffer[4];
  float corner[4][4];
  unsigned long color;
  int i;

  a = alpha * 255.0;
  if (!t || t->refs <= 0 || !d3d_Device || !d3_Hardware || d3_Busy > 0)
    return 0;
  d3_Busy++;
  w = d3d_ViewW;
  h = d3d_ViewH;
  vx = d3d_ViewX;
  vy = d3d_ViewY;
  d3d_SetViewport((float)dd_WVar, (float)dd_HVal, 0, 0, d3d_Near, d3d_Far);
  d3_BeginScene(0, 0, 0);
  D3_ZERO(TurboBuffer, sizeof TurboBuffer);
  /* clang-format off */
#ifdef DCP_TARGET_tl /* the TL's TSTEXTURE has no surftext (include/ts_texture.h); this function's TL form is not placed yet */
#line 973
  D3DCHECK(d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, (void *)t->d3dtex));
#else
#line 973
  D3DCHECK(d3d_Device->lpVtbl->SetTexture(d3d_Device, 0, t->surftext));
#endif
  /* clang-format on */
  d3_SetBlendState(t->flags.b[0] < 0xff, t->flags.b[2] & 1,
                   (t->flags.b[2] >> 1) & 1);
  sx *= 0.5f;
  sy *= 0.5f;
  size = (float)t->size;
  corner[0][0] = size * sx;
  corner[0][1] = size * sy;
  corner[0][2] = 1.0f;
  corner[0][3] = 1.0f;
  corner[1][0] = -(size * sx);
  corner[1][1] = size * sy;
  corner[1][2] = 0.0f;
  corner[1][3] = 1.0f;
  corner[2][0] = -(size * sx);
  corner[2][1] = -(size * sy);
  corner[2][2] = 0.0f;
  corner[2][3] = 0.0f;
  corner[3][0] = size * sx;
  corner[3][1] = -(size * sy);
  corner[3][2] = 1.0f;
  corner[3][3] = 0.0f;
  color = (a << 24) | D3IF_RGB_MASK;
  s = (float)sin(angle);
  c = (float)cos(angle);
  for (i = 0; i < 4; i++) {
    TurboBuffer[i].sx = c * corner[i][0] - s * corner[i][1] + x;
    TurboBuffer[i].sy = s * corner[i][0] + c * corner[i][1] + y;
    TurboBuffer[i].sz = 0;
    TurboBuffer[i].rhw = 1.0f;
    TurboBuffer[i].color = color;
    TurboBuffer[i].tu = corner[i][2];
    TurboBuffer[i].tv = corner[i][3];
  }
  /* clang-format off */
#line 1008
  D3DCHECK(d3d_Device->lpVtbl->DrawPrimitive(d3d_Device, D3DPT_TRIANGLEFAN, D3D_VERTEX_STRUCT, (void*) &TurboBuffer, 4, D3DDP_WAIT));
  /* clang-format on */
  d3_EndScene();
  d3d_SetViewport(w, h, vx, vy, d3d_Near, d3d_Far);
  d3_Busy--;
  return 1;
}
#endif
/* 0x448540, d3_ForEachObject callback of d3if_Pick: keeps, per object type, the object whose projected
   bounding sphere contains the point and whose centre is nearest to it */

char d3if_PickCB(D3OBJECT *obj, D3IFPICK *p) {
  D3VECTOR4 pos;
  float r, f, x, y, d;
  D3IFHIT *hit;

  if (p->mask && !(obj->mask & p->mask))
    return 1;
  if (obj->material && (obj->material->flags & 0x40) &&
      obj->material->camera == p->cam)
    return 1;
  if (obj->type == 4 && !obj->material)
    return 1;
  if (!d3_GetBounds(obj, p->cam, &pos.v, &r))
    return 1;
  f = 1.0f / pos.z;
  r = d3_ScaleXVal * f * r;
  x = d3_ScaleXVal * pos.x * f + p->dx;
  y = d3e_ScaleY * pos.y * f + p->dy;
  hit = &p->hits[obj->type];
  d = x * x + y * y;
  if (d < hit->dist && (float)sqrt(d) < r) {
    hit->dist = d;
    hit->obj = obj;
  }
  return 1;
}
/* 0x448630, returns the object under screen position x, y (objects of a lower type win), 0 if none */

D3OBJECT *d3if_Pick(float x, float y, int flags, int mask) {
  D3IFPICK p;
  D3OBJECT *obj;
  float best;
  unsigned int i;

  obj = 0;
  best = 1e10f;
  for (i = 0; i < 9; i++) {
    p.hits[i].dist = 1e10f;
    p.hits[i].obj = 0;
  }
  p.dx = d3_XCenter - x;
  p.cam = d3_pCamera;
  p.mask = mask;
  p.dy = d3_flCentreY - y;
  d3_ForEachObject(d3_DefaultScene, 0, flags, (D3OBJECTCB)d3if_PickCB, &p);
  for (i = 0; i < 9; i++)
    if (p.hits[i].obj && p.hits[i].dist < best) {
      obj = p.hits[i].obj;
      best = p.hits[i].dist;
    }
  return obj;
}
/* 0x4486e0, the screen rectangle covered by an object: a square around the centre for type 0, the projected
   bounding box (clipped to the viewport) for meshes */

char d3if_ScreenBox(D3OBJECT *obj, D3RECT *r) {
  D3VECTOR4 v;
  D3VERTEX *b;
  D3SURF *info;
  float f, x, y, s;
  int i;

  if (r && obj) {
    if (obj->type == 0) {
      d3_PointToRef(obj, d3_pCamera, &obj->pos, &v.v);
      f = 1.0f / v.z;
      x = d3_ScaleXVal * v.x * f + d3_XCenter;
      y = d3e_ScaleY * v.y * f + d3_flCentreY;
      s = d3_ScaleXVal * obj->radius * f * 0.5f;
      r->left = (int)(x - s);
      r->right = (int)(x + s);
      r->top = (int)(y - s);
      r->bottom = (int)(y + s);
      return 1;
    }
    if (obj->material && !(obj->material->flags & 0x40) && (info = obj->info) &&
        info->mesh) {
      d3_UpdateWorldMatrix(obj, (obj->state & D3OF_NOCAMERA) ? 0 : d3_pCamera, 0);
      b = info->mesh->GetBox(obj, info, &obj->material->cameraMatrix);
      r->top = 0x10000;
      r->left = 0x10000;
      r->bottom = -0x10000;
      r->right = -0x10000;
      for (i = 0; i < 8; i++) {
        f = 1.0f / b[i].z;
        x = d3_ScaleXVal * b[i].x * f + d3_XCenter;
        r->left = min(r->left, (int)x);
        r->right = max(r->right, (int)x);
        y = d3e_ScaleY * b[i].y * f + d3_flCentreY;
        r->top = min(r->top, (int)y);
        r->bottom = max(r->bottom, (int)y);
      }
      r->left = max(r->left, d3engine_ViewportInfo.left);
      r->right = min(r->right, d3engine_ViewportInfo.right - 1);
      r->top = max(r->top, d3engine_ViewportInfo.top);
      r->bottom = min(r->bottom, d3engine_ViewportInfo.bottom - 1);
      return 1;
    }
  }
  return 0;
}
/* 0x448910, creates the cameras of a new scene: "MegaCam" at (0, 0, -256) and, when d3_EditorMode is set, the
   three orthographic view cameras "Oben" (above), "Vorne" (front) and "Seite" (side) */

void d3if_CreateCameras(void) {
  d3if_MegaCam = d3_SpawnObject(3, "MegaCam");
  d3_SetObjectPosXYZ(d3if_MegaCam, 0, 0, -256.0f);
  d3_SetObjectRotXYZ(d3if_MegaCam, 0, 0, 0);
  d3_LinkTop(d3if_MegaCam);
  if (d3_EditorMode) {
    d3if_CamOben = d3_SpawnObject(3, "Oben");
    d3_SetObjectPosXYZ(d3if_CamOben, 0, 256.0f, 0);
    d3_SetObjectRotXYZ(d3if_CamOben, -1.57079637f, 0, 0);
    d3_LinkTop(d3if_CamOben);
    d3if_CamOben->D3OF_SCENESAVED_B &= ~D3OF_SCENESAVED;
    d3if_CamVorne = d3_SpawnObject(3, "Vorne");
    d3_SetObjectPosXYZ(d3if_CamVorne, 0, 0, -256.0f);
    d3_SetObjectRotXYZ(d3if_CamVorne, 0, 0, 0);
    d3_LinkTop(d3if_CamVorne);
    d3if_CamVorne->D3OF_SCENESAVED_B &= ~D3OF_SCENESAVED;
    d3if_CamSeite = d3_SpawnObject(3, "Seite");
    d3_SetObjectPosXYZ(d3if_CamSeite, 256.0f, 0, 0);
    d3_SetObjectRotXYZ(d3if_CamSeite, 0, 1.57079637f, 0);
    d3_LinkTop(d3if_CamSeite);
    d3if_CamSeite->D3OF_SCENESAVED_B &= ~D3OF_SCENESAVED;
  }
}
/* 0x448a50, clears the viewport (and refreshes the screen) when the scene wants it: with the fog colour
   unless the back buffer was just cleared */

void d3if_ClearView(void) {
  if (d3_EngineReady && d3_Busy <= 0) {
#ifndef DCP_TARGET_tl /* the TL's (tl:0x43c460) only draws the frame (the device clears) */
    if (d3_Hardware) {
      d3d_Clear(&d3engine_ViewportInfo);
    } else {
      if (!dd_Cleared)
        dd_Clear(&d3engine_ViewportInfo, GetBValue(d3_fog_color.col),
                 GetGValue(d3_fog_color.col), GetRValue(d3_fog_color.col));
    }
#endif
    d3_Frame(0x40, 1, 1);
  }
}

/* 0x448ac0..0x44aa10: d3_obj.c until layout 2026-10-22 (object helpers, hierarchy, light / fog sets, scene
   writer wr_object); joined: its .data (d3o_LightSet / d3o_FogSet = -1 at 0x5fbcfc, then "Unknown Object-Type in
   wr_object()!" 0x5fbe8c) frames d3_interface.c's literals 0x5fbd08..0x5fbe80, one block. */

/* 0x448ac0, the signed horizontal angle between the facing of `obj` (its z axis) and the direction to the
   point `p`, around the vertical axis */
float d3_YawTo(D3OBJECT *obj, const D3VECTOR *p) {
  D3VECTOR4 a, b, pos, c;
  float d, e, ang;
  float sn, cs;

  d3_LocalToWorld(obj, &d3_ZAxis.v, &a.v);
  d3_PointToWorld(obj, &obj->pos, &pos.v);
  a.x = a.x - pos.x;
  a.y = 0;
  b.y = 0;
  a.z = a.z - pos.z;
  b.x = p->x - pos.x;
  b.z = p->z - pos.z;
  d3_Normalize(&b.v);
  d3_Normalize(&a.v);
  d = a.x * b.x + a.y * b.y + a.z * b.z;
  e = min(max(-1.0f, d), 1.0f);
  ang = (float)acos(e);
  sn = sin(1.5707964f);
  cs = cos(1.5707964f);
  c.x = cs * a.x + sn * a.z;
  c.y = a.y;
  c.z = cs * a.z - sn * a.x;
  if (c.x * b.x + c.y * b.y + c.z * b.z > 0.0f)
    ang = -ang;
  return ang;
}
#ifndef DCP_TARGET_tl /* the TL's d3_CornerCB follows d3_ScreenToUV (tl:0x43cd80) */
/* 0x448c20, callback of d3_Unk448e60: of all polygons textured with ctx->tex it remembers the vertex nearest
   to each of the four screen corners (by the sum / difference of x and y), with its uv
   */

char d3_CornerCB(D3OBJECT *obj, D3CORNERCTX *c) {
  D3SURF *s = obj->info;
  D3TRI *t;
  void **tex;
  void *want;
  char fl;
  int i, n, np, x, y;
  D3CORNERPT *p;

  if (s) {
    n = s->mesh->ntex;
    tex = (void **)s->texHandles;
    want = c->tex;
    for (i = 0; i < n; i++)
      if (tex[i] == want)
        break;
    if (i < n) {
      np = s->ntris;
      t = s->tris;
      if (np > 0) {
        for (; np > 0; np--, t++) {
          if ((t->flags & 0x80) && !(t->drawFlags & 2) && t->tex == want) {
            c->found = 1;
            for (i = 0; i < 3; i++) {
              x = (int)t->v[i]->sx;
              y = (int)t->v[i]->sy;
              p = &c->pt[0];
              if (y + x < p->y + p->x) {
                p->x = x;
                p->y = y;
                c->uv[0][0] = t->src->uv[i][0];
                c->uv[0][1] = t->src->uv[i][1];
                c->v[0].x = t->v[i]->x;
                c->v[0].y = t->v[i]->y;
                c->v[0].z = t->v[i]->z;
              }
              if (dd_WVar - x + y - 1 <
                  c->pt[1].y - c->pt[1].x + dd_WVar - 1) {
                c->pt[1].y = y;
                c->pt[1].x = x;
                c->uv[1][0] = t->src->uv[i][0];
                c->uv[1][1] = t->src->uv[i][1];
                c->v[1].x = t->v[i]->x;
                c->v[1].y = t->v[i]->y;
                c->v[1].z = t->v[i]->z;
              }
              if (dd_HVal - y + x - 1 <
                  c->pt[2].x - c->pt[2].y + dd_HVal - 1) {
                c->pt[2].x = x;
                c->pt[2].y = y;
                c->uv[2][0] = t->src->uv[i][0];
                c->uv[2][1] = t->src->uv[i][1];
                c->v[2].x = t->v[i]->x;
                c->v[2].y = t->v[i]->y;
                c->v[2].z = t->v[i]->z;
              }
              p = &c->pt[3];
              if (dd_HVal - y - x + dd_WVar - 2 <
                  dd_HVal - p->y - p->x + dd_WVar - 2) {
                p->x = x;
                p->y = y;
                c->uv[3][0] = t->src->uv[i][0];
                c->uv[3][1] = t->src->uv[i][1];
                c->v[3].x = t->v[i]->x;
                c->v[3].y = t->v[i]->y;
                c->v[3].z = t->v[i]->z;
              }
            }
          }
        }
      }
    }
  }
  return 1;
}
#else
char d3_CornerCB(D3OBJECT *obj, D3CORNERCTX *c); /* tl:0x43cd80, below */
#endif
/* 0x448e60, the texture coordinates at a screen point: of the polygons of `obj` textured with `tex` it takes the
   four vertices nearest to the screen corners (d3_CornerCB), picks three of them by their (normalized) uv and
   intersects the view ray through (sx, sy) with the plane of the triangle, once for each of the two triangles
   of the quad; returns 1 and the uv when the ray hits one
   */

char d3_ScreenToUV(float sx, float sy, D3OBJECT *obj, void *tex, float *outu,
                   float *outv) {
  D3CORNERCTX c;
  float mn[2];
  float lo, hi, diag; /* the smallest |u| + |v| (ic), the largest |u| + |v| (ib), the largest |v| - |u| (ia) */
  D3VECTOR4 a, b, d, h, o, p, td;
  float nx, ny, nz, den, t, s, m, r;
  double f;
  int i, j, ia, ib, ic, id;

  if (tex) {
    c.tex = tex;
    c.pt[3].x = 0;
#ifdef DCP_TARGET_tl /* tl:0x43c608, the display mode's size */
    c.pt[2].x = d8_DisplayMode.Width - 1;
    c.pt[1].x = 0;
    c.pt[0].x = d8_DisplayMode.Width - 1;
    c.pt[3].y = 0;
    c.pt[2].y = 0;
    c.pt[1].y = d8_DisplayMode.Height - 1;
    c.pt[0].y = d8_DisplayMode.Height - 1;
#else
    c.pt[2].x = dd_WVar - 1;
    c.pt[1].x = 0;
    c.pt[0].x = dd_WVar - 1;
    c.pt[3].y = 0;
    c.pt[2].y = 0;
    c.pt[1].y = dd_HVal - 1;
    c.pt[0].y = dd_HVal - 1;
#endif
    c.found = 0;
    d3_ForEachObject(d3_DefaultScene, obj, 0x40, (D3OBJECTCB)d3_CornerCB, &c);
    if (c.found) {
      mn[0] = 1e10f;
      mn[1] = 1e10f;
      for (i = 0; i < 4; i++) {
        mn[0] = min(mn[0], c.uv[i][0]);
        mn[1] = min(mn[1], c.uv[i][1]);
      }
      for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++)
          c.uv[i][j] = c.uv[i][j] - mn[j];
        c.uv[i][1] = 1.0f - c.uv[i][1];
      }
      lo = 1e10f;
      hi = -1e10f;
      diag = -1e10f;
      ia = ib = ic = -1;
      for (i = 0; i < 4; i++) {
        f = fabs(c.uv[i][1]) - fabs(c.uv[i][0]);
        if (f > diag) {
          ia = i;
          diag = f;
        }
        f = fabs(c.uv[i][0]) + fabs(c.uv[i][1]);
        if (f > hi) {
          ib = i;
          hi = f;
        }
        if (f < lo) {
          ic = i;
          lo = f;
        }
      }
      if (ia != -1 && ib != -1 && ic != -1 && ia != ib && ia != ic &&
          ib != ic) {
        for (id = 0; id == ib || id == ia || id == ic; id++)
          ;
        p.x = c.v[ia].x;
        p.y = c.v[ia].y;
        p.z = c.v[ia].z;
        a.x = p.x - c.v[ib].x;
        a.y = p.y - c.v[ib].y;
        a.z = p.z - c.v[ib].z;
        b.x = p.x - c.v[ic].x;
        b.y = p.y - c.v[ic].y;
        b.z = p.z - c.v[ic].z;
        nx = b.z * a.y - b.y * a.z;
        ny = b.x * a.z - b.z * a.x;
        nz = b.y * a.x - b.x * a.y;
        o.x = 0.0f; /* the eye: the view ray starts at the origin */
        o.y = 0.0f;
        o.z = 0.0f;
        d.x = sx - d3_XCenter;
        d.y = -(sy - d3_flCentreY);
        d.z = d3_ScaleXVal;
        den = d.z * nz + d.y * ny + d.x * nx;
        if (1e-07f < fabs(den)) {
          t = ((nz * p.z + ny * p.y + nx * p.x) + (nz * o.z + ny * o.y + nx * o.x)) / den;
          td.x = t * d.x;
          td.y = t * d.y;
          td.z = t * d.z;
          /* the hit point o + t * d (o is zero: VC6 folds each sum to a float copy, which shapes the x87 code) */
          td.x = td.x + o.x;
          td.y = td.y + o.y;
          td.z = td.z + o.z;
          h.x = p.x - td.x;
          h.y = p.y - td.y;
          h.z = p.z - td.z;
          s = (h.x * a.y - h.y * a.x) / (b.x * a.y - b.y * a.x);
          m = -s;
          h.x = b.x * m + h.x;
          h.y = b.y * m + h.y;
          h.z = m * b.z + h.z;
          r = (h.z / a.z + h.y / a.y + h.x / a.x) * 0.33333334f;
          if (r + s > 1.0) {
            /* the other triangle of the quad: from the fourth corner, the roles of ib and ic swapped */
            p.x = c.v[id].x;
            p.y = c.v[id].y;
            p.z = c.v[id].z;
            b.x = p.x - c.v[ib].x;
            b.y = p.y - c.v[ib].y;
            b.z = p.z - c.v[ib].z;
            a.x = p.x - c.v[ic].x;
            a.y = p.y - c.v[ic].y;
            a.z = p.z - c.v[ic].z;
            nx = b.z * a.y - b.y * a.z;
            ny = b.x * a.z - b.z * a.x;
            nz = b.y * a.x - b.x * a.y;
            den = d.z * nz + d.y * ny + d.x * nx;
            if (1e-07f < fabs(den)) {
              t = ((nz * p.z + ny * p.y + nx * p.x) + (nz * o.z + ny * o.y + nx * o.x)) /
                  den;
              td.x = t * d.x;
              td.y = t * d.y;
              td.z = t * d.z;
              td.x = td.x + o.x;
              td.y = td.y + o.y;
              td.z = td.z + o.z;
              h.x = p.x - td.x;
              h.y = p.y - td.y;
              h.z = p.z - td.z;
              s = (h.x * a.y - h.y * a.x) / (b.x * a.y - b.y * a.x);
              m = -s;
              h.x = b.x * m + h.x;
              h.y = b.y * m + h.y;
              h.z = m * b.z + h.z;
              r = (h.z / a.z + h.y / a.y + h.x / a.x) * 0.33333334f;
              if (r >= 0.0f && r <= 1.0f && s >= 0.0f && s <= 1.0f) {
                *outu = (1.0f - r) * ((float)fabs(c.uv[ib][0]) -
                                      (float)fabs(c.uv[ia][0])) +
                        (float)fabs(c.uv[ia][0]);
                *outv = 1.0 - ((1.0f - s) * ((float)fabs(c.uv[ic][1]) -
                                             (float)fabs(c.uv[ia][1])) +
                               (float)fabs(c.uv[ia][1]));
                return 1;
              }
            }
          } else {
            if (r >= 0.0f && r <= 1.0f && s >= 0.0f && s <= 1.0f) {
              *outu = (float)((fabs(c.uv[ib][0]) - fabs(c.uv[ia][0])) * r + fabs(c.uv[ia][0]));
              *outv = 1.0 - ((fabs(c.uv[ic][1]) - fabs(c.uv[ia][1])) * s + fabs(c.uv[ia][1]));
              return 1;
            }
          }
        }
      }
    }
  }
  return 0;
}
#ifdef DCP_TARGET_tl
/* tl:0x43cd80, the TL's d3_CornerCB (pushed by d3_ScreenToUV tl:0x43c64f; it follows d3_ScreenToUV in the image): the
   TL keeps no transformed points of its own, so the callback makes them: with the world matrix current
   (d3_UpdateWorldMatrix) each point of the stock object goes through the camera matrix (D3DXVec3TransformCoord) and
   to the screen (D3DXVec3Project with the TL's viewport and projection), an animated surf's points as
   d3anim_WriteVerts writes them, projected by d3_ScaleXVal / d3e_ScaleY; then of all polys of the texture's
   material it keeps the points nearest to the screen's corners as the exe's (the display mode's size, compared
   unsigned), their uv from the stock object's uvs and their camera space position. The image indexes the points by
   the poly's index doubled (add edi, edi at tl:0x43d0c3; the camera point at 2k + 1, tl:0x43d119), hence k.
   Draft (56 bytes, at the image's size 1379 and relocation set; round 9 from 1356 / +32): the image's frame 0x78
   holds x and y in slots of their own (tl:0x43d0d6 / 0x43d0eb); with `x = y = 0` at the top (dead, no code) they
   no longer share the dead parameter slots of obj and c. The projection's parentheses give the image's products
   (ScaleXVal * w first, w popped last, tl:0x43cfbd); the stock points' copy reads x through the indexed
   point and y, z through its address (tl:0x43cfec mov ecx, [edx + ebx]; lea eax, [edx + ebx]): a matching
   trick, the plain struct copy and the three indexed fields give other code. The fourth corner's test goes
   through p = &c->pt[3] as in the exe's d3_CornerCB (round 29): the image reads the display width twice there
   (tl:0x43d20d / 0x43d223, one relocation more than c->pt[3] written out gives) and loads each operand before
   the sub, as the exe's at 0x448dbb; that also gives the slots of t, x, y (0x24 / 0x1c / 0x20) and the image's
   size. Open: the anim loop's load order (tl:0x43cf4d), the first test's loads, the base / index order of the
   uv reads (ids). */
char d3_CornerCB(D3OBJECT *obj, D3CORNERCTX *c) {
  D3BGF *m;
  D3MATRIX ident;
  D3VECTOR v;
  D3VECTOR *pts; /* two per point ("!d3:TransformedPoints"): on the screen (z unused) and in camera space */
  D3ANIMVERT *verts;
  int *repeat;
  int i, j, k, t, x, y;
  D3CORNERPT *p;
  float w;

  x = y = 0;
  if (obj->material && obj->info && (m = obj->info->mesh) != 0) {
    for (t = 0; t < m->ntex; t++)
      if (m->textures[t] == c->tex)
        break;
    if (t < m->ntex) {
      ident._12 = ident._13 = ident._14 = ident._21 = ident._23 = ident._24 = ident._31 = ident._32 = ident._34 =
          ident._41 = ident._42 = ident._43 = 0.0f;
      ident._11 = ident._22 = ident._33 = ident._44 = 1.0f;
      d3_UpdateWorldMatrix(obj, d3_pCamera, 0);
      pts = mem_Alloc(m->nverts * 2 * sizeof(D3VECTOR), "!d3:TransformedPoints");
      if (obj->info->active && (m->tlflags & 2)) {
        verts = mem_Alloc(m->nverts * sizeof(D3ANIMVERT), "!d3int:GetTextureBBoxVertices");
        repeat = mem_Alloc(m->nverts * sizeof(int), "!d3int:GetTextureBBoxRepeat");
        for (i = 0; i < m->nverts; i++)
          repeat[i] = 1;
        d3anim_WriteVerts(obj->info, repeat, verts, 0);
        mem_Free(repeat);
        for (i = 0; i < m->nverts; i++) {
          v.x = verts[i].x;
          v.y = verts[i].y;
          v.z = verts[i].z;
          D3DXVec3TransformCoord(&pts[i * 2 + 1], &v, &obj->material->cameraMatrix);
          w = 1.0f / pts[i * 2 + 1].z;
          pts[i * 2].x = (d3_ScaleXVal * w) * pts[i * 2 + 1].x + d3_XCenter;
          pts[i * 2].y = (d3e_ScaleY * pts[i * 2 + 1].y) * w + d3_flCentreY;
        }
        mem_Free(verts);
      } else {
        for (i = 0; i < m->nverts; i++) {
          D3VECTOR *p = &m->points[i];

          v.x = m->points[i].x;
          v.y = p->y;
          v.z = p->z;
          D3DXVec3Project(&pts[i * 2], &v, &d3d_Viewport, &d3d_Projection, &ident,
                          &obj->material->cameraMatrix);
          D3DXVec3TransformCoord(&pts[i * 2 + 1], &v, &obj->material->cameraMatrix);
        }
      }
      for (i = 0; i < m->npolys; i++) {
        if (m->materials[i] == t) {
          c->found = 1;
          for (j = 0; j < 3; j++) {
            k = m->indices[i * 3 + j] * 2;
            x = (int)pts[k].x;
            y = (int)pts[k].y;
            if (y + x < c->pt[0].y + c->pt[0].x) {
              c->pt[0].x = x;
              c->pt[0].y = y;
              c->uv[0][0] = m->uvs[i * 6 + j * 2];
              c->uv[0][1] = m->uvs[i * 6 + j * 2 + 1];
              c->v[0].x = pts[k + 1].x;
              c->v[0].y = pts[k + 1].y;
              c->v[0].z = pts[k + 1].z;
            }
            if (d8_DisplayMode.Width - x + y - 1 < c->pt[1].y - c->pt[1].x + d8_DisplayMode.Width - 1) {
              c->pt[1].x = x;
              c->pt[1].y = y;
              c->uv[1][0] = m->uvs[i * 6 + j * 2];
              c->uv[1][1] = m->uvs[i * 6 + j * 2 + 1];
              c->v[1].x = pts[k + 1].x;
              c->v[1].y = pts[k + 1].y;
              c->v[1].z = pts[k + 1].z;
            }
            if (d8_DisplayMode.Height - y + x - 1 < c->pt[2].x - c->pt[2].y + d8_DisplayMode.Height - 1) {
              c->pt[2].x = x;
              c->pt[2].y = y;
              c->uv[2][0] = m->uvs[i * 6 + j * 2];
              c->uv[2][1] = m->uvs[i * 6 + j * 2 + 1];
              c->v[2].x = pts[k + 1].x;
              c->v[2].y = pts[k + 1].y;
              c->v[2].z = pts[k + 1].z;
            }
            p = &c->pt[3];
            if (d8_DisplayMode.Height - y - x + d8_DisplayMode.Width - 2 <
                d8_DisplayMode.Height - p->y - p->x + d8_DisplayMode.Width - 2) {
              p->x = x;
              p->y = y;
              c->uv[3][0] = m->uvs[i * 6 + j * 2];
              c->uv[3][1] = m->uvs[i * 6 + j * 2 + 1];
              c->v[3].x = pts[k + 1].x;
              c->v[3].y = pts[k + 1].y;
              c->v[3].z = pts[k + 1].z;
            }
          }
        }
      }
      mem_Free(pts);
    }
  }
  return 1;
}
#endif
/* 0x4495f0, callback of d3_FindObject: sets ctx->found to the first object that matches */

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d3_CornerCB and d3_FindObjectCB) are ours, the
   minimum that has the fitted key (32, 0): 3 stores through p */
void icf_d3_interface_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
}
#endif
char d3_FindObjectCB(D3OBJECT *obj, void *arg) {
  D3FINDCTX *ctx = arg;
  char *s = obj->name;
  char *t;
  if (ctx->name) {
    t = (*s == '!') ? s + 1 : s;
    if (ctx->obj) {
      if (!strcmp(t, ctx->name) && ctx->obj == obj)
        ctx->found = obj;
    } else if (!strcmp(t, ctx->name))
      ctx->found = obj;
  } else if (ctx->obj == obj)
    ctx->found = obj;
  return ctx->found != obj;
}
/* 0x449690, finds an object by name (and/or address `c`), case-sensitive, among the objects of the default scene
   selected by `flags`; the siblings after `a` are cut off during the search */
D3OBJECT *d3_FindObject(D3OBJECT *a, int flags, D3OBJECT *c, char *name) {
  D3FINDCTX ctx;
  D3OBJECT *next;

  if (!c && !name)
    return 0;
  ctx.obj = c;
  ctx.name = name;
  ctx.found = 0;
  if (a) {
    next = a->next;
    a->next = 0;
  }
  d3_ForEachObject(d3_DefaultScene, a, flags | 0x200, d3_FindObjectCB, &ctx);
  if (a)
    a->next = next;
  return ctx.found;
}
/* 0x449710, like d3_FindObjectCB but case-insensitive */

char d3_FindObjectNoCaseCB(D3OBJECT *obj, void *arg) {
  D3FINDCTX *ctx = arg;
  char *s = obj->name;
  char *t;
  if (ctx->name) {
    t = (*s == '!') ? s + 1 : s;
    if (ctx->obj) {
      if (!strcmpi(t, ctx->name) && ctx->obj == obj)
        ctx->found = obj;
    } else if (!strcmpi(t, ctx->name))
      ctx->found = obj;
  } else if (ctx->obj == obj)
    ctx->found = obj;
  return ctx->found != obj;
}
/* 0x449770, d3_FindObject with a case-insensitive name compare */

D3OBJECT *d3_FindObjectNoCase(D3OBJECT *a, int flags, D3OBJECT *c, char *name) {
  D3FINDCTX ctx;
  D3OBJECT *next;

  if (!c && !name)
    return 0;
  ctx.obj = c;
  ctx.name = name;
  ctx.found = 0;
  if (a) {
    next = a->next;
    a->next = 0;
  }
  d3_ForEachObject(d3_DefaultScene, a, flags | 0x200, d3_FindObjectNoCaseCB,
                   &ctx);
  if (a)
    a->next = next;
  return ctx.found;
}
/* 0x4497f0, converts a world-space position and rotation into the coordinate system of the object's parent
   (the parent's inverse world matrix applied to `pos`, `rot` multiplied by the transposed parent matrix); an
   object without parent copies the position and takes the angles of `rot` */

void d3_WorldToParent(D3OBJECT *obj, const D3VECTOR *pos, D3MATRIX *rot,
                      D3VECTOR *outpos, D3VECTOR *outrot) {
  D3OBJECT *parent;
  D3MATRIX m, w;

  parent = obj->parent;
  if (!parent) {
    outpos->x = pos->x;
    outpos->y = pos->y;
    outpos->z = pos->z;
    d3_MatToAngles(rot, outrot);
    return;
  }
  d3_WorldMatrix(parent, 0, 0, &m);
  d3_MatInverse(&m, &w);
  outpos->x = w._31 * pos->z + w._11 * pos->x + w._21 * pos->y + w._41;
  outpos->y = w._32 * pos->z + w._12 * pos->x + w._22 * pos->y + w._42;
  outpos->z = w._33 * pos->z + w._13 * pos->x + w._23 * pos->y + w._43;
  d3_WorldMatrix(parent, 0, 1, &m);
  d3_MatTranspose(&m, &w);
  d3_MatMul43(rot, &w, &m);
  d3_MatToAngles(&m, outrot);
}
/* 0x449920, sets an object's local position and rotation from a world-space position and rotation (converted
   into the space of the object's parent) */

void d3_SetWorldPosRot(D3OBJECT *obj, const D3VECTOR *pos, D3MATRIX *rot) {
  D3VECTOR4 v;
  D3VECTOR a;

  d3_WorldToParent(obj, pos, rot, &v.v, &a);
  d3_SetObjectPos(obj, &v.v);
  d3_SetObjectRot(obj, &a);
}

void err_Message(char *msg); /* 0x4222b0 */

/* 0x449960, makes obj a child of parent (0: top level) keeping its world position; light keys too */
char d3_SetParent(D3OBJECT *obj, D3OBJECT *parent) {
  D3VECTOR rot;
  D3VECTOR4 pos;
  D3MATRIX m;
  D3VECTOR4 kpos[7];
  D3MATRIX km[7];
  D3OBJECT *c;
  int i;

  if (obj == parent || !obj)
    return 0;
  if (parent) {
    for (c = parent->child; c; c = c->next)
      if (c == obj)
        return 1;
    if (d3_FindObject(obj, 0x1ff, parent, 0))
      return 0;
  }
  if (obj->type >= 5 && obj->light) {
    rot.x = obj->rotation.x;
    rot.y = obj->rotation.y;
    rot.z = obj->rotation.z;
    for (i = 0; i < 7; i++) {
      d3_PointToWorld(obj, &obj->light->keys[i].pos, &kpos[i].v);
      d3_SetObjectRot(obj, &obj->light->keys[i].rot);
      d3_WorldMatrix(obj, 0, 1, &km[i]);
    }
    d3_SetObjectRot(obj, &rot);
  }
  d3_PointToWorld(obj, &obj->pos, &pos.v);
  d3_WorldMatrix(obj, 0, 1, &m);
  d3_Unlink(obj);
  if (!parent)
    d3_LinkTop(obj);
  else
    d3_AddChild(parent, obj);
  d3_SetWorldPosRot(obj, &pos.v, &m);
  if (obj->type >= 5 && obj->light) {
    for (i = 0; i < 7; i++)
      d3_WorldToParent(obj, &kpos[i].v, &km[i], &obj->light->keys[i].pos,
                       &obj->light->keys[i].rot);
  }
  return 1;
}
/* 0x449b20, sets a light to its day-time keys: key (0..6) blended towards the next key by t (0..1),
   shifted by the light's phase; the intensity is only blended between two lit keys (type 8: always) */

char d3_SetLightKey(D3OBJECT *obj, unsigned int key, float t) {
  D3VECTOR4 pos, rot;
  D3LIGHTINFO *l;
  D3LIGHTKEY *c, *nk;
  unsigned int i, n, p;
  int pon, con, non;

  if (obj && key < 7 && t >= 0.0f && t <= 1.0f && obj->type >= 5 &&
      (l = obj->light)) {
    t += l->phase;
    if (t > 1.0f) {
      t -= 1.0f;
      key = (key + 1) % 7;
    } else if (t < -1.0f) {
      t += 1.0f;
      key = (key - 1) % 7;
    }
    n = (key + 1) % 7;
    p = (key - 1) % 7;
    pon = l->keys[p].intensity != 0.0f || obj->type == 8;
    c = &l->keys[key];
    con = c->intensity != 0.0f || obj->type == 8;
    nk = &l->keys[n];
    non = nk->intensity != 0.0f || obj->type == 8;
    if (pon && con && non)
      obj->power = (nk->intensity - c->intensity) * t + c->intensity;
    else if (con && t < 0.5f)
      obj->power = c->intensity;
    else if (non && t >= 0.5f)
      obj->power = nk->intensity;
    else
      obj->power = 0.0f;
    obj->range = (nk->range - c->range) * t + c->range;
    obj->atten = (nk->atten - c->atten) * t + c->atten;
    for (i = 0; i < 3; i++) {
      pos.v.e[i] = (l->keys[n].pos.e[i] - l->keys[key].pos.e[i]) * t +
                   l->keys[key].pos.e[i];
      obj->lightColor.e[i] =
          (l->keys[n].color.e[i] - l->keys[key].color.e[i]) * t +
          l->keys[key].color.e[i];
      rot.v.e[i] = (l->keys[n].rot.e[i] - l->keys[key].rot.e[i]) * t +
                   l->keys[key].rot.e[i];
    }
    d3_SetObjectPos(obj, &pos.v);
    d3_SetObjectRot(obj, &rot.v);
    return 1;
  }
  return 0;
}
/* 0x449d80, d3_ForEachObject callback: scales the intensity of a light */

char d3_ScaleLightCB(D3OBJECT *obj, float *scale) {
  obj->power *= *scale;
  return 1;
}
/* 0x449da0, d3_ForEachObject callback: sets a light to the day time *time (key + fraction) */

char d3_SetLightKeyCB(D3OBJECT *obj, float *time) {
  float t = *time;
  unsigned int key = (unsigned int)t;

  d3_SetLightKey(obj, key, t - key);
  return 1;
}
/* 0x449de0, sets the day-time light set `set` blended towards the next one by t (0..1): the lights,
   the ambient colour (times scale), the sun colour, the fog sets and the sky colour.
   tl:0x43daf0: no grey of the ambient colour. Byte (tl) since round 20 with n assigned inside the first index
   (before: the sky colour's n / set took the other registers, esi / edi, and the two factors the other slots; the
   terms' order in the source, set * u first or u * set, changes no code). */

char d3_SetLightSet(unsigned int set, float t, float scale, char calc) {
  float time, u;
  D3VECTOR4 d;
  unsigned int n;
  int j;

  u = 0;
  if (set < 7 && t >= 0.0f && t <= 1.0f) {
    time = set + t;
    d3_ForEachObject(d3_DefaultScene, 0, 0x1e, (D3OBJECTCB)d3_SetLightKeyCB,
                     &time);
    if (scale != 1.0f)
      d3_ForEachObject(d3_DefaultScene, 0, 8, (D3OBJECTCB)d3_ScaleLightCB,
                       &scale);
#ifdef DCP_TARGET_tl /* the TL's original differs here (exetldiff b 17, no grey); its n is assigned inside the
                        first index (climb.py, round 20: the sky colour's n / set registers) */
    d.x = d3i_Levels_arr[n = (set + 1) % 7].amb.x - d3i_Levels_arr[set].amb.x;
#else
    n = (set + 1) % 7;
    d.x = d3i_Levels_arr[n].amb.x - d3i_Levels_arr[set].amb.x;
#endif
    d.y = d3i_Levels_arr[n].amb.y - d3i_Levels_arr[set].amb.y;
    d.z = d3i_Levels_arr[n].amb.z - d3i_Levels_arr[set].amb.z;
    d3_AmbientColor.x = d.x * t + d3i_Levels_arr[set].amb.x;
    d3_AmbientColor.y = d.y * t + d3i_Levels_arr[set].amb.y;
    d3_AmbientColor.z = d.z * t + d3i_Levels_arr[set].amb.z;
    d3_AmbientColor.x *= scale;
    d3_AmbientColor.y *= scale;
    d3_AmbientColor.z *= scale;
#ifndef DCP_TARGET_tl
    d3if_Gray = d3_AmbientColor.x * 0.3f + d3_AmbientColor.y * 0.59f +
                d3_AmbientColor.z * 0.11f;
#endif
    d.x = d3i_Levels_arr[n].sun.x - d3i_Levels_arr[set].sun.x;
    d.y = d3i_Levels_arr[n].sun.y - d3i_Levels_arr[set].sun.y;
    d.z = d3i_Levels_arr[n].sun.z - d3i_Levels_arr[set].sun.z;
    d3_SunColor.x = d.x * t + d3i_Levels_arr[set].sun.x;
    d3_SunColor.y = d.y * t + d3i_Levels_arr[set].sun.y;
    d3_SunColor.z = d.z * t + d3i_Levels_arr[set].sun.z;
    u = 1.0f - t;
    for (j = 0; j < 6; j++) {
      D3FOGSET *a = &d3i_Levels_arr[set].fog[j], *b = &d3i_Levels_arr[n].fog[j];
      d3if_Fog[j].col.c.r = (int)(a->col.c.r * u + b->col.c.r * t);
      d3if_Fog[j].col.c.g = (int)(a->col.c.g * u + b->col.c.g * t);
      d3if_Fog[j].col.c.b = (int)(a->col.c.b * u + b->col.c.b * t);
      d3if_Fog[j].start = u * a->start + t * b->start;
      d3if_Fog[j].end = u * a->end + t * b->end;
    }
    d3_LightInvalidate(calc);
    d3o_LightSet = set;
    if (d3_Sky) {
      d3_Sky->color.c.r =
          (int)(d3sky_Colors[n].c.r * t + d3sky_Colors[set].c.r * u);
      d3_Sky->color.c.g =
          (int)(d3sky_Colors[n].c.g * t + d3sky_Colors[set].c.g * u);
      d3_Sky->color.c.b =
          (int)(d3sky_Colors[n].c.b * t + d3sky_Colors[set].c.b * u);
    }
    return 1;
  }
  return 0;
}
/* 0x44a170, sets the fog between fog sets a and b (t = 0..1, 0 = a) */

char d3_SetFogSet(unsigned int a, unsigned int b, float t) {
  D3COLOR col;

  if (a < 6 && b < 6 && t >= 0.0f && t <= 1.0f) {
    col.r = (int)((d3if_Fog[b].col.c.r - d3if_Fog[a].col.c.r) * t +
                  d3if_Fog[a].col.c.r);
    col.g = (int)((d3if_Fog[b].col.c.g - d3if_Fog[a].col.c.g) * t +
                  d3if_Fog[a].col.c.g);
    col.b = (int)((d3if_Fog[b].col.c.b - d3if_Fog[a].col.c.b) * t +
                  d3if_Fog[a].col.c.b);
    d3_SetFog(
        ((d3if_Fog[b].start - d3if_Fog[a].start) * t + d3if_Fog[a].start) *
            d3o_FogScale,
        ((d3if_Fog[b].end - d3if_Fog[a].end) * t + d3if_Fog[a].end) *
            d3o_FogScale,
        col);
    d3o_FogSet = a;
    return 1;
  }
  return 0;
}
/* unlinked, removed by /OPT:REF: the first user of 256.0f and 100.0f (d3_interface's literals after
   d3_ScreenToUV's 1e-7, before d3_io_t's -pi/2; their first surviving users are he and d2): the end of the
   current fog in percent of the 256 units the fog sets reach at most */

int d3_FogEndPercent(void) {
  float end;

  if (d3o_FogSet < 0)
    return 100;
  end = d3if_Fog[d3o_FogSet].end * d3o_FogScale;
  if (end > 256.0f)
    end = 256.0f;
  return (int)(end * 100.0f) / 256;
}

/* d3if_SceneState0 / d3if_SceneState1 are defined in d3_engine.c, after d3_DefaultD3DConfig (0x5fb5c0 /
   0x5fb5c4, that unit's data) */
int d3o_LightSet = -1; /* 0x5fbcfc, the current light set */
int d3o_FogSet = -1;   /* 0x5fbd00, the current fog set */
float d3o_FogScale =
    1.0f; /* 0x5fbd04, the factor d3_SetFogSet scales the fog distances by (1 - the fog option %; f3init, cm, menu set it) */
#ifdef DCP_TARGET_tl /* tl:0x661630 (8-aligned after d3_fl's d3fl_LightMargin, tl:0x661628) up to d3if_CamOben
                        tl:0x661798: 8 bytes more than the exe's */
unsigned char d3if_UnreadHead[360] = {0};
#else
unsigned char d3if_UnreadHead[352] = {
    0}; /* 0x633758, the start of d3_interface's .bss (8-aligned after d3_fl's last byte
           0x633751) up to d3if_CamOben: no surviving instruction or pointer reads it,
           so it is data of d3_interface functions the linker removed (a unit's .bss
           outlives /OPT:REF; layout, extent and type unknown: one unread byte block) */
#endif
D3OBJECT *d3if_CamOben = 0;  /* 0x6338b8 */
D3OBJECT *d3if_CamVorne = 0; /* 0x6338bc */
D3OBJECT *d3if_CamSeite = 0; /* 0x6338c0 */
D3OBJECT *d3if_MegaCam = 0;  /* 0x6338c4 */
unsigned char d3if_UnreadMid[275] = {
    0}; /* 0x6338c8, the unread bytes between d3if_MegaCam and d3if_TexturesEvicted (same
            reasoning as d3if_UnreadHead; 8-aligned, the byte after it ends it) */
unsigned char d3if_TexturesEvicted = 0; /* 0x6339db */
unsigned int d3if_SceneSwitches =
    0; /* 0x6339dc, counts the scene switches (an object of its own: 4-aligned after the byte d3if_TexturesEvicted) */
int d3if_UnreadTail =
    0; /* 0x6339e0, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
#ifndef DCP_TARGET_tl /* the TL's is d3_mir's common (src/tl/d3_mir.c, round 38) */
D3PARTSYS
d3if_ParLst; /* 0xfb95e0, the default scene's particle list head node (d3_ParHead is its next field) */
#endif
D3OBJECT *
    d3if_LastMegaCamPtr; /* 0xfba944 (own object: d3io_StockDirectory is a 4-byte pointer) */
D3FOGSET d3if_Fog[6];         /* 0xfba960 */
D3LIGHTSET d3i_Levels_arr[7];    /* 0xfba9c0 */
D3MIRROR d3_Mirror;           /* 0xfb9900 (d3_Unkfb9900.. in d3_engine.h) */
#ifndef DCP_TARGET_tl /* the TL's is d3_light's common (src/tl/d3_light.c, round 38) */
float d3fl_Shade[1024];       /* 0xfb9940, sun shade by -cos(angle) * 1023 */
#endif
struct VFSDIR *d3io_StockDirectory; /* 0xfba940, the stock object directory */
