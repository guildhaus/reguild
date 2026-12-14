/* d3_light.c (GildeGold_TL.exe) -- the TL's d3_light (tl:0x4464c0..0x446f20, between d3_io_fl and d3_vec): the
   Direct3D 8 build lights through the device's lights. Each frame d3_LightCollect sorts the default scene's objects
   and lights into lists linked through D3OBJECT.nextLight (the visible and the culled meshes, the shadow, the
   directional and the point lights), d3_LightUpdate steps the flicker of the flickering lights, and d3_LightSetup
   ranks the lights by what they give a box (its eight corners and centre) and sets the strongest as the device's
   lights (d3_LightSet). None of the exe's software lighting (vertex records, relighting) is in the image. The exe
   splits d3_ShadeInit / d3_ShadeReset into src/d3_shade.c; here they stand in their place, followed by
   d3_SetMaterial. Names are ours. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <windows.h>
#include "d8_vesa.h"
#include "d3.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "mem.h"

typedef struct D3LSLOT { /* 12 bytes, a light ranked for the frame (d3l_Lights, d3l_Active) */
  float key;             /* 0x00, what it gives the box (d3_LightSetup; directional lights rank first) */
  D3OBJECT *obj;         /* 0x04 */
  int unk8;              /* 0x08, 0 */
} D3LSLOT;

void d3_DirToRef(struct D3OBJECT *obj, struct D3OBJECT *ref, const D3VECTOR4 *v, D3VECTOR *out); /* tl:0x44ab30 */
void d3_PointToRef(struct D3OBJECT *obj, struct D3OBJECT *ref, D3VECTOR *v, D3VECTOR *out);      /* tl:0x44ad00 */
extern const D3VECTOR4 d3_ZAxis; /* tl:0x615c40, (0, 0, 1) */

D3VECTOR4 d3_AmbientColor = {200.0f, 200.0f, 200.0f, 0.0f}; /* tl:0x626494, the ambient colour (r, g, b) */
D3VECTOR4 d3_DiffuseColor = {1.0f, 1.0f, 1.0f, 0.0f}; /* tl:0x6264a4, the material's diffuse colour (d3_SetMaterial;
                                                        init_ShowBuildingScene sets it) */
D3VECTOR4 d3l_AttenConst = {0.0f, 0.0f, 1.0f, 0.0f}; /* tl:0x6264b4, a point light's attenuation 0 .. 2 */
D3VECTOR4 d3l_AttenScale = {0.0f, 0.0f, 1.0f, 0.0f}; /* tl:0x6264c4, the same per unit of its atten */
float d3l_DirScale = 3.9215688e-06f;                  /* tl:0x6264d4, a directional light's power to diffuse */
float d3l_PointScale = 0.039215688f;                  /* tl:0x6264d8, a point light's */
char d3l_Enabled = 1;                                 /* tl:0x6264dc, d3_LightSetup sets lights */
D3VECTOR4 d3_SunColor = {0};             /* tl:0x6619e4, the sun colour, added to the ambient colour (d3if_Reset clears
                                            it, tl:0x43b335); 16 bytes up to d3_Busy, a D3VECTOR4 as d3_AmbientColor */
int d3_Busy = 0;                         /* tl:0x6619f4, nesting guard of d3_Render / d3_Animate */
unsigned int d3_LightKeyBudgetVisible = 0; /* tl:0x6619f8, set by init_LeaveTownScene, no reader in the image */
unsigned int d3_LightKeyBudgetCulled = 0;  /* tl:0x6619fc */
D3OBJECT *d3l_ShadowLights = 0;          /* tl:0x661a00, the shadow lights (type 8), at most 4 */
D3OBJECT *d3l_DirLights = 0;             /* tl:0x661a04, the directional lights (type 7) */
D3OBJECT *d3l_PointLights = 0;           /* tl:0x661a08, the other lights */
D3OBJECT *d3l_Visible = 0;               /* tl:0x661a0c, the meshes d3_DrawObjectCB found visible */
int d3l_NumDir = 0;                      /* tl:0x661a10 */
int d3l_NumPoint = 0;                    /* tl:0x661a14 */
int d3l_NumShadow = 0;                   /* tl:0x661a18 */
int d3l_MaxActive = 0;                   /* tl:0x661a1c, the device's lights d3_LightSetup sets at most */
int d3l_NumActive = 0;                   /* tl:0x661a20 */
int d3l_MaxLights = 0;                   /* tl:0x661a24, the lights d3_LightSetup ranks at most */
int d3l_NumLights = 0;                   /* tl:0x661a28 */
D3LSLOT *d3l_Active = 0;                 /* tl:0x661a2c, "d3l:ActiveLights" */
/* common tl:0xfe6140: the exe's d3_interface defines it (0xfb9940); the TL image has it in front of this object's
   two commons, after d3_mir's (d3_MirPosMatrix tl:0xfe6100), so in the TL it is this object's (round 38) */
float d3fl_Shade[1024];
D3OBJECT *d3l_FirstCull;                    /* tl:0xfe7140, the meshes d3_DrawObjectCB culled */
D3LSLOT *d3l_Lights;                     /* tl:0xfe7144, "d3l:LightList" */

/* tl:0x4464c0, steps the flicker of a flickering light: a new random target every interval ms, the current factor
   (light->level) between the last and the next */

void d3_LightFlicker(D3OBJECT *obj) {
  unsigned long now = d3_Time;
  unsigned long t = now - obj->light->time;
  unsigned int iv = obj->light->interval;
  int j;
  float s, f, m;

  if (t >= iv) {
    m = obj->lightColor.y;
    for (j = 0; j < 7; j++)
      m = max(m, obj->light->keys[j].intensity);
    s = (obj->light->flicker * obj->lightColor.y) / m;
    if (!obj->light->time)
      obj->flickerStart = (float)((float)rand() / RAND_MAX) * s * 2 - s + 1.0f;
    else
      obj->flickerStart = obj->flickerEnd;
    obj->flickerEnd = (float)((float)rand() / RAND_MAX) * s * 2 - s + 1.0f;
    obj->light->time = now;
    t = 0;
  }
  f = (float)t / (float)iv;
  obj->light->level = (1.0f - f) * obj->flickerStart + f * obj->flickerEnd;
}
/* tl:0x4465e0, the per-frame light step: the flicker of the flickering lights (type 6) among the point lights */

void d3_LightUpdate(void) {
  D3OBJECT *o;

  for (o = d3l_PointLights; o && d3l_NumLights < d3l_MaxLights; o = o->nextLight)
    if (o->type == 6)
      d3_LightFlicker(o);
}
/* tl:0x446620, rebuilds the terrain light map (on: the exe's, unread) */

void d3_LightInvalidate(unsigned char on) {
  d3_Busy++;
  if (d3_Terrain)
    d3fl_MakeLight(d3_Terrain);
  d3_Busy--;
}
/* tl:0x446650, fills d3fl_Shade with 1 - 2/pi * acos(i / 1024) and allocates the active lights (maxActive) and the
   frame's light list (maxLights) */

void d3_ShadeInit(unsigned int maxLights, unsigned int maxActive) {
  int i;

  d3_Busy = 0;
  for (i = 0; i < 0x400; i++)
    d3fl_Shade[i] = 1.0f - (float)acos(i * 0.0009765625f) * 0.63661975f;
  d3l_MaxActive = maxActive;
  d3l_NumActive = 0;
  d3l_Active = mem_Alloc(maxActive * sizeof(D3LSLOT), "d3l:ActiveLights");
  d3l_MaxLights = maxLights;
  d3l_NumLights = 0;
  d3l_Lights = mem_Alloc(maxLights * sizeof(D3LSLOT), "d3l:LightList");
}
/* tl:0x4466f0, frees the light lists */

void d3_ShadeReset(void) {
  d3l_NumLights = 0;
  d3l_MaxLights = 0;
  mem_Free(d3l_Lights);
  d3l_Lights = 0;
  d3l_NumActive = 0;
  d3l_MaxActive = 0;
  mem_Free(d3l_Active);
  d3l_Active = 0;
  d3_Busy = 0;
}
/* tl:0x446740, sets the Direct3D 8 material of what is drawn next: diffuse d3_DiffuseColor (times alpha for additive
   drawing) with alpha, ambient amb and emissive col (0xrrggbb), both 0..255 scaled by alpha; called by
   d3_BeginScene / d3_SetBlendState */

void d3_SetMaterial(float alpha, D3VECTOR4 *amb, DWORD col, unsigned char glow) {
  D3DMATERIAL8 m;

  m.Diffuse.r = d3_DiffuseColor.x;
  m.Diffuse.g = d3_DiffuseColor.y;
  m.Diffuse.b = d3_DiffuseColor.z;
  m.Diffuse.a = alpha;
  m.Ambient.r = alpha * amb->x * (1.0f / 255.0f);
  m.Ambient.g = alpha * amb->y * (1.0f / 255.0f);
  m.Ambient.b = alpha * amb->z * (1.0f / 255.0f);
  if (glow) {
    m.Diffuse.r *= alpha;
    m.Diffuse.g *= alpha;
    m.Diffuse.b *= alpha;
  }
  m.Ambient.a = 1.0f;
  m.Emissive.a = 0.0f;
  m.Specular.r = m.Specular.g = m.Specular.b = m.Specular.a = 0.0f;
  m.Emissive.r = ((col >> 16) & 0xff) * alpha * (1.0f / 255.0f);
  m.Emissive.g = ((col >> 8) & 0xff) * alpha * (1.0f / 255.0f);
  m.Emissive.b = (col & 0xff) * alpha * (1.0f / 255.0f);
  m.Power = 0.0f;
  d8_Device->lpVtbl->SetMaterial(d8_Device, &m);
}

char d3_LightCollectCB(D3OBJECT *obj, D3OBJECT *camera);

/* tl:0x446890, starts the frame's lights: clears the active lights and the lists and sorts the default scene's
   objects of the types (types << 4 | 0x4e) into them (d3_LightCollectCB) */

void d3_LightCollect(D3OBJECT *camera, unsigned char types) {
  int i;

  for (i = 0; i < d3l_MaxActive; i++)
    d3l_Active[i].obj = 0;
  d3l_NumActive = 0;
  d3l_FirstCull = 0;
  d3l_Visible = 0;
  d3l_PointLights = 0;
  d3l_DirLights = 0;
  d3l_ShadowLights = 0;
  d3l_NumShadow = 0;
  d3l_NumPoint = 0;
  d3l_NumDir = 0;
  d3_ForEachObject(d3_DefaultScene, 0, types << 4 | 0x4e, (D3OBJECTCB)d3_LightCollectCB, camera);
}
/* tl:0x446920, d3_ForEachObject callback of d3_LightCollect: a mesh (type 4) goes to the visible or the culled list
   (d3_DrawObjectCB's clip flags, 0x40 culled), a shadow light (type 8, a shadow caster with power) to the shadow
   lights (4 at most), a directional light (type 7) with power to the directional lights (its direction in camera
   space unless it keeps it), any other light with power to the point lights (its position in camera space) */

char d3_LightCollectCB(D3OBJECT *obj, D3OBJECT *camera) {
  if (obj->type == 4) {
    if (!(d3_DrawObjectCB(obj) & 0x40)) {
      obj->nextLight = d3l_Visible;
      d3l_Visible = obj;
      return 1;
    }
    obj->nextLight = d3l_FirstCull;
    d3l_FirstCull = obj;
    return 1;
  }
  if (obj->type == 8) {
    if (obj->bits.shadowCaster && obj->power > 0 && d3l_NumShadow < 4) {
      obj->nextLight = d3l_ShadowLights;
      d3l_ShadowLights = obj;
      d3l_NumShadow++;
    }
    return 1;
  }
  if (obj->type == 7) {
    if (obj->power > 0 && !obj->bits.keepDir) {
      d3_DirToRef(obj, camera, &d3_ZAxis, &obj->cam);
      obj->nextLight = d3l_DirLights;
      d3l_DirLights = obj;
      d3l_NumDir++;
      return 1;
    }
  } else if (obj->power > 0) {
    d3_PointToRef(obj, camera, &obj->pos, &obj->cam);
    obj->nextLight = d3l_PointLights;
    d3l_PointLights = obj;
    d3l_NumPoint++;
  }
  return 1;
}

int __cdecl d3l_CompareKeys(const void *a, const void *b);
char d3_LightSet(int index, D3OBJECT *obj, float scale, D3MATRIX *dirm, D3MATRIX *posm);

/* tl:0x446a70, the device's lights for a box of radius r (pts: its eight corners and its centre, in camera space):
   every directional light first, then each point light by what it gives the nine points, the strongest
   d3l_MaxActive set (d3_LightSet, scale: their power; negative: the directional lights partly ambient) and the
   rest switched off. The image divides 1 by d * atten and multiplies by the power (tl:0x446bd1 fdivr 1.0 / fmul
   [power]), then the scales before the colour sum: the reciprocal stands in its own parentheses (without them VC6
   folds 1 / x * power into power / x) and the light's factor is parenthesized before the colour sum (without that
   VC6 multiplies the colour sum in first). */

void d3_LightSetup(float r, float scale, D3VECTOR4 *pts, D3MATRIX *posm, D3MATRIX *dirm) {
  int sign;
  int i, n;
  D3OBJECT *o;
  float sum, d, dx, dy, dz;

  sign = scale < 0 ? 0x80000000 : 0;
  if (!(scale > -scale))
    scale = -scale;
  if (d3l_Enabled) {
    d3l_NumLights = 0;
    for (o = d3l_DirLights; o && d3l_NumLights < d3l_MaxLights; o = o->nextLight) {
      d3l_Lights[d3l_NumLights].obj = o;
      d3l_Lights[d3l_NumLights].key = d3l_DirScale * o->power * scale + FLT_MAX;
      d3l_Lights[d3l_NumLights].unk8 = 0;
      d3l_NumLights++;
    }
    for (o = d3l_PointLights; o && d3l_NumLights < d3l_MaxLights; o = o->nextLight) {
      sum = 0;
      for (i = 0; i < 9; i++) {
        dx = pts[i].x - o->cam.x;
        dy = pts[i].y - o->cam.y;
        dz = pts[i].z - o->cam.z;
        d = (float)sqrt(dz * dz + dy * dy + dx * dx);
        if (i == 8)
          d -= r * 0.5f;
        if (1.0f > d)
          d = 1.0f;
        if (d <= o->range)
          sum += ((1.0f / (d * o->atten)) * o->power * d3l_PointScale * scale) *
                 (o->lightColor.z + o->lightColor.y + o->lightColor.x) * 0.0013071896f;
      }
      if (sum > 0) {
        d3l_Lights[d3l_NumLights].obj = o;
        d3l_Lights[d3l_NumLights].key = sum;
        d3l_Lights[d3l_NumLights].unk8 = 0;
        d3l_NumLights++;
      }
    }
    qsort(d3l_Lights, d3l_NumLights, sizeof(D3LSLOT), d3l_CompareKeys);
    n = d3l_NumLights;
    if (n >= d3l_MaxActive)
      n = d3l_MaxActive;
    for (i = n; i < d3l_MaxActive; i++)
      d8_Device->lpVtbl->LightEnable(d8_Device, i, FALSE);
    for (i = 0; i < n; i++) {
      d3_LightSet(i + sign, d3l_Lights[i].obj, scale, posm, dirm);
      d8_Device->lpVtbl->LightEnable(d8_Device, i, TRUE);
    }
  }
}
/* tl:0x446d00, qsort order of d3l_Lights: the greater key first */

int __cdecl d3l_CompareKeys(const void *a, const void *b) {
  if (((D3LSLOT *)b)->key > ((D3LSLOT *)a)->key)
    return 1;
  if (((D3LSLOT *)a)->key > ((D3LSLOT *)b)->key)
    return -1;
  return 0;
}
/* tl:0x446d30, sets the device's light index (bit 31: a directional light gives 0.6 of its colour as ambient and
   0.4 as diffuse) from the light obj: a directional light along its camera-space direction (dirm applied), a point
   light at its camera-space position (posm applied) with its range and attenuation, the flicker level scaling a
   flickering one */

char d3_LightSet(int index, D3OBJECT *obj, float scale, D3MATRIX *posm, D3MATRIX *dirm) {
  D3DLIGHT8 l;
  float f;

  l.Ambient.b = 0;
  l.Ambient.g = 0;
  l.Ambient.r = 0;
  l.Ambient.a = 1.0f;
  if (obj->type == 7) {
    l.Type = D3DLIGHT_DIRECTIONAL;
    l.Direction.x = obj->cam.x;
    l.Direction.y = obj->cam.y;
    l.Direction.z = obj->cam.z;
    if (dirm)
      D3DXVec3TransformNormal((D3DXVECTOR3 *)&l.Direction, (D3DXVECTOR3 *)&l.Direction, (D3DXMATRIX *)dirm);
    l.Range = (float)sqrt(FLT_MAX);
    f = d3l_DirScale * obj->power * scale;
    if (index & 0x80000000) {
      l.Ambient.r = f * obj->lightColor.x * 0.6f;
      l.Ambient.g = f * obj->lightColor.y * 0.6f;
      l.Ambient.b = f * obj->lightColor.z * 0.6f;
      f *= 0.4f;
    }
  } else {
    l.Type = D3DLIGHT_POINT;
    l.Position.x = obj->cam.x;
    l.Position.y = obj->cam.y;
    l.Position.z = obj->cam.z;
    if (posm)
      D3DXVec3TransformCoord((D3DXVECTOR3 *)&l.Position, (D3DXVECTOR3 *)&l.Position, (D3DXMATRIX *)posm);
    l.Range = obj->range;
    f = (obj->light ? obj->light->level * obj->power * d3l_PointScale : d3l_PointScale * obj->power) * scale;
    l.Attenuation0 = d3l_AttenScale.x * obj->atten + d3l_AttenConst.x + FLT_EPSILON;
    l.Attenuation1 = d3l_AttenScale.y * obj->atten + d3l_AttenConst.y + FLT_EPSILON;
    l.Attenuation2 = d3l_AttenScale.z * obj->atten + d3l_AttenConst.z + FLT_EPSILON;
  }
  l.Diffuse.r = f * obj->lightColor.x;
  l.Diffuse.g = f * obj->lightColor.y;
  l.Diffuse.b = f * obj->lightColor.z;
  l.Diffuse.a = 1.0f;
  d8_Device->lpVtbl->SetLight(d8_Device, index & 0x7fffffff, &l);
  return 1;
}
