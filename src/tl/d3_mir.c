/* d3_mir.c (GildeGold_TL.exe) -- the TL's d3_mir (tl:0x4476a0..0x447b30, between d3_mat and d3_par): the Direct3D 8
   build mirrors by drawing the objects a second time with a reflected world transform, culled the other way, and has
   none of the exe's outline planes, mirrored point copies or "d3_mir:" allocations. A mesh whose stock object is a
   mirror (D3BGF flag 4) marks itself while it is drawn (d3_DrawObject); d3_Render then calls d3_MirRender for it.
   Names are ours. */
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
/* d3_engine.h declares the exe's d3_MirDrawObject / d3_MirBeginFrame */
#define d3_MirBeginFrame d3_MirBeginFrame_exe
#define d3_MirDrawObject d3_MirDrawObject_exe
#include "d3_engine.h"
#undef d3_MirBeginFrame
#undef d3_MirDrawObject
#include "mem.h"
#include "ts_texture.h"

/* the frame's draw records: src/tl/d3_engine.c's (the image's places, names ours) */
typedef struct D3RENDERREC {
  D3OBJECT *obj;
  D3MATRIX *matrix;
  ID3DXMesh *mesh;
  TSTEXTURE *tex;
  float radius;
  float scale;
  int subset; /* bit 31: a mirror image */
  D3TEXFLAGS flags;
  DWORD color;
  struct D3RENDERREC *next;
  struct D3RENDERREC *nextGroup;
} D3RENDERREC;

void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided); /* tl:0x4307d0, d3_scene */
void d3_LightSetup(float r, float scale, D3VECTOR4 *pts, D3MATRIX *posm, D3MATRIX *dirm); /* tl:0x446a70 */
unsigned char d3_ClipObject(D3OBJECT *obj, D3SURF *info, D3MATRIX *m);                  /* tl:0x4314c0 */
ID3DXMesh *d3anim_GetMesh(D3SURF *s, float *radius);                                   /* tl:0x42fe50, d3_anim */
extern MPOOL *d3_RenderPool;          /* tl:0x661384, d3_engine */
extern D3RENDERREC *d3_RenderList;    /* tl:0x661388, d3_engine */
extern unsigned char d3d_Mirrored;    /* tl:0x661320, d3_d3d */
extern int d3_DrawnVerts_ari3;        /* tl:0xff7aac, d3_engine */
extern unsigned int d3_SortCount_cnt; /* tl:0xfe7908, d3_engine */

/* common tl:0xfe5da0: the exe's d3_interface defines it (0xfb95e0). The TL image has it right after d3_par's group
   (d3_ParVB tl:0xfe5d9c) and in front of this object's matrices, in C1's bucket order with them; d3_interface's
   group starts only at d3io_StockDirectory (tl:0xfe7148). So the TL's first tentative definition lies in an object
   after d3_interface and before d3_par in link order: this one, the only one there with commons (round 38) */
D3PARTSYS d3if_ParLst;
D3MATRIX d3_MirDirMatrix; /* tl:0xfe60c0, the reflection for directions: the inverse transpose of d3_MirPosMatrix */
D3MATRIX d3_MirPosMatrix; /* tl:0xfe6100, the reflection at the mirror's plane in camera space: the mirror's lights
                             (d3_Render, d3_LightSetup) */

char d3_MirDrawObject(D3OBJECT *obj, D3MATRIX *reflect);

/* tl:0x4476a0, draws the mirror image of the default scene's meshes in the mirror obj: reflects the stock object's
   plane into world space (the reflection the objects' world matrices get) and into camera space (the lights'),
   then draws every mesh again (d3_MirDrawObject) with the cull mode turned. */

void d3_MirRender(D3OBJECT *obj) {
  D3DXPLANE p;
  D3DXMATRIX m;
  D3DXMATRIX r;

  if (obj && obj->info && obj->info->mesh && obj->info->mesh->tlflags & 4) {
    if (!(obj->stateFlags & D3OF_WORLDCURRENT) || !(obj->stateFlags & D3OF_CAMCURRENT))
      d3_UpdateWorldMatrix(obj, d3_pCamera, 0);
    D3DXMatrixInverse(&m, 0, (D3DXMATRIX *)&obj->material->worldMatrix);
    D3DXMatrixTranspose(&m, &m);
    D3DXPlaneTransform(&p, (D3DXPLANE *)obj->info->mesh->plane, &m);
    D3DXMatrixReflect(&r, &p);
    D3DXMatrixInverse(&m, 0, (D3DXMATRIX *)&obj->material->cameraMatrix);
    D3DXMatrixTranspose(&m, &m);
    D3DXPlaneTransform(&p, (D3DXPLANE *)obj->info->mesh->plane, &m);
    D3DXMatrixReflect((D3DXMATRIX *)&d3_MirPosMatrix, &p);
    D3DXMatrixInverse((D3DXMATRIX *)&d3_MirDirMatrix, 0, (D3DXMATRIX *)&d3_MirPosMatrix);
    D3DXMatrixTranspose((D3DXMATRIX *)&d3_MirDirMatrix, (D3DXMATRIX *)&d3_MirDirMatrix);
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CULLMODE, D3DCULL_CW);
    d3d_Mirrored = 1;
    d3_ForEachObject(d3_DefaultScene, 0, 0x40, (D3OBJECTCB)d3_MirDrawObject, &r);
    d3d_Mirrored = 0;
    d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CULLMODE, D3DCULL_CCW);
  }
}
/* tl:0x447830, d3_ForEachObject callback of d3_MirRender: d3_DrawObject for the mirror image. The mesh's mirror
   matrix (tl:0x15fc) is its world matrix reflected, then moved and turned into camera space; a mesh it leaves
   outside the view is skipped. The subsets' draw records carry bit 31 (the mirror's lights); a subset drawn at once
   takes the texture's colour key alone. Returns 1. Open (draft): as d3_DrawObject, the image keeps s->mesh and
   obj->material in other registers at tl:0x447938 (and stores the scale after the kind's compare). Round 17: the image
   keeps s->mesh in eax from the radius add to the loop guard (tl:0x447971) across the store to r; ours reloads
   because that store kills the CSE (r's address went to d3anim_GetMesh). A separate non-escaping radius local gives
   the image's instructions (437 -> 100) with one slot more (frame 0x50, the image's 0x4c holds r and the radius in
   one slot, which an escaped r never shares); not kept. Byte since round 20 (climb.py): r declared in the drawing
   block, as in d3_DrawObject. */

char d3_MirDrawObject(D3OBJECT *obj, D3MATRIX *reflect) {
  D3SURF *s = obj->info;
  ID3DXMesh *mesh;
  float scale;
  D3RENDERREC *rec, *prev;
  TSTEXTURE *tex;
  D3DXMATRIX t;
  char lit;
  int i;

  if (s->mesh && s->mesh->dxMesh && obj->material) {
    float r;
    mesh = d3anim_GetMesh(s, &r);
    prev = 0;
    lit = 0;
    if (!(obj->stateFlags & D3OF_WORLDCURRENT))
      d3_UpdateWorldMatrix(obj, d3_pCamera, 0);
    D3DXMatrixMultiply((D3DXMATRIX *)&obj->material->unk15fc, (D3DXMATRIX *)&obj->material->worldMatrix,
                       (D3DXMATRIX *)reflect);
    D3DXMatrixTranslation(&t, -d3_pCamera->pos.x, -d3_pCamera->pos.y, -d3_pCamera->pos.z);
    D3DXMatrixMultiply((D3DXMATRIX *)&obj->material->unk15fc, (D3DXMATRIX *)&obj->material->unk15fc, &t);
    D3DXMatrixMultiply((D3DXMATRIX *)&obj->material->unk15fc, (D3DXMATRIX *)&obj->material->unk15fc,
                       (D3DXMATRIX *)&d3_pCamera->matrix);
    if (!(d3_ClipObject(obj, s, &obj->material->unk15fc) & 0x40)) {
      r += s->mesh->radiusAdd;
      scale = obj->material->lightScale;
      if (obj->kind == 1)
        scale = -scale;
      for (i = 0; i < s->mesh->ntex; i++) {
        tex = s->texHandles[s->mesh->ntex + i];
        if (mesh != s->mesh->animMesh && (tex->flags.b[0] < 0xff || tex->flags.b[2] & 1)) {
          rec = pool_Alloc(&d3_RenderPool, sizeof(D3RENDERREC), 0x10);
          rec->obj = obj;
          rec->matrix = &obj->material->unk15fc;
          rec->mesh = mesh;
          rec->tex = tex;
          rec->radius = r;
          rec->scale = scale;
          rec->subset = i | 0x80000000;
          rec->flags = obj->objectFlags & D3OF_ALPHAALIAS ? s->flags.f : tex->flags;
          rec->color = s->color | tex->colorkey;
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
            d3_LightSetup(r, scale, s->pts, &d3_MirPosMatrix, &d3_MirDirMatrix);
            d8_Device->lpVtbl->SetTransform(d8_Device, D3DTS_WORLD, (D3DMATRIX *)&obj->material->unk15fc);
            lit = 1;
          }
          d8_Device->lpVtbl->SetTexture(d8_Device, 0, (IDirect3DBaseTexture8 *)tex->d3dtex);
          d3_SetBlendState(tex->flags.b[0], (tex->bits & 1) * 2 | (tex->flags.b[2] & 1), tex->colorkey,
                           (tex->flags.b[2] >> 1) & 1, (tex->bits >> 3) & 1);
          mesh->lpVtbl->DrawSubset(mesh, i);
        }
      }
    }
  }
  d3_DrawnVerts_ari3 += s->nkeys;
  d3_SortCount_cnt += s->ntris;
  return 1;
}
