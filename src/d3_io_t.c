/* d3_io_t.c -- stock objects, BGF mesh loader and object / animation file loading of the d3 scene I/O ("d3_io_t:" /
   "d3_io:" allocation tags), 0x44c510..0x44e570; tag "d3_int_io:" (d3_int_io.c) is a separate TU. Its .data
   (d3io_Lod, d3_AnimDir) follows d3_int_io's literal run, and the stock-object functions' strings follow it.
   Open: the first function (0x44c510 by the .bss gap before d3io_StockPath; 0x44c530 .. 0x44c610 not excluded).
   Open: head: the prototypes of 0x44c510 .. 0x44cbb0 still sit in d3_int_io.h. Names are ours.
   unit of rea 8cef7d5b (src/game/d3_io_t.c); boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#ifndef DCP_TARGET_tl
#include <d3d.h>
#else
#include "d8_vesa.h" /* the TL's stock objects build D3DX meshes (d3iot_Finish) */
#endif
#include "d3.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_io_t.h"
#include "d3_io_fl.h"
#include "data_views.h"
#include "d3_int_io.h"
#include "d3_anim.h"
#include "bio.h"
#include "d3_io_b.h"
#include "d3_vec.h"
#include "err.h"
#include "mem.h"
#include "ts_texture.h"
#include "d3_vtx.h"
#include "vfs.h"

/* 0x44c510, sets the directory the stock objects are searched in */

void d3io_SetStockDir(char *path) {
  d3io_StockDirectory = vfs_FindDir(path, vfs_Root);
}
/* 0x44c530, finds the file of a stock object ("*" name ext) in the stock directory */

char *d3io_StockFile(char *name, char *ext) {
  char buf[0x100];

  strcpy(buf, "*");
  strcat(buf, name);
  strcat(buf, ext);
  return vfs_GetPath(buf, d3io_StockDirectory, vfs_Root, d3io_StockPath);
}
/* 0x44c5d0, the loaded stock object of that name */

D3BGF *d3io_FindStock(char *name) {
  D3BGF *s;

  for (s = d3engine_ListStockStart.next; s != &d3_LstEndStock; s = s->next)
    if (!strnicmp(name, s->name, 0x3f))
      return s;
  return 0;
}
/* 0x44c610, builds surf from the stock object `name`: vertices and triangles, vertex colours from the colour
   key, the texture set; counts the surface (unless it is the shadow surface 3) */

#ifdef DCP_TARGET_tl
/* the copy of d3io_AttachStock: size, src and dst through temps (d3_d3d.h's D3_COPY3) */
/* clang-format off */
#define D3IOT_COPY3(dst, src, size) {                           \
    int _cn = (size); void *_cs = (src); void *_cd = (dst);     \
    __asm mov edi, _cd                                          \
    __asm mov esi, _cs                                          \
    __asm mov ebx, _cn                                          \
    __asm lea ecx, [edi+edi*2]                                  \
    __asm and ecx, 3                                            \
    __asm sub ebx, ecx                                          \
    __asm jle D3_COPY_LABEL(__LINE__)                           \
    __asm rep movsb                                             \
    __asm mov ecx, ebx                                          \
    __asm and ebx, 3                                            \
    __asm shr ecx, 2                                            \
    __asm rep movsd                                             \
    __asm D3_COPY_LABEL(__LINE__): add ecx, ebx                 \
    __asm rep movsb                                             \
}
/* clang-format on */

/* tl:0x440280, the TL's: no points or triangles of its own (the stock object's D3DX mesh is drawn); the surf's
   texture set is the stock object's texture list (textures, d3iot_Finish), referenced, followed by a copy of it
   (texHandles holds 2 * ntex, "d3_io:CurTexSet") 
   Draft: 6 bytes, the copy's dst and src temps computed in the other order (registers): the image adds the
   texHandles pointer into the size register (`add edi, esi`, tl:0x44033e), ours the size into the pointer's. The d3
   polish pass tried: the macro's three temps in every declaration order (cs, cd, cn: 5 bytes, the stores in the
   image's order, the add still ours), dst as `p + n`, `&p[n]`, `n + p`, `(char *)p + size` (worse), the size as
   `* sizeof`, `* 4`, `<< 2`; 0..63 dummy externs (not declaration-set sensitive). */
void d3io_AttachStock(D3OBJECT *obj, D3SURF *surf, char *name) {
  D3BGF *stock;
  D3SURF *s;
  D3MESH *mesh;
  char buf[0x100];
  int i, k;

  stock = d3io_FindStock(name);
  if (stock) {
    s = surf;
    s->nkeys = stock->nverts;
    s->ntris = stock->npolys;
    s->mesh = stock;
    s->active = 0;
    s->texSet = 0;
    s->texHandles = mem_Alloc(stock->ntex * 2 * sizeof(*s->texHandles), "d3_io:CurTexSet");
    for (i = 0; i < stock->ntex; i++) {
      s->texHandles[i] = stock->textures[i];
      if (s->texHandles[i])
        tex_AddRef(s->texHandles[i], 1);
    }
    D3IOT_COPY3(s->texHandles + stock->ntex, s->texHandles, stock->ntex * sizeof(*s->texHandles));
    for (i = 0; i < stock->ntex; i++)
      if (!s->texHandles[i]) {
        strcpy(buf, "Error attaching Stock-Object \"");
        strcat(buf, stock->name);
        strcat(buf, "\": Not all Textures used/found!");
        break;
      }
    mesh = obj->material;
    if (surf != &mesh->surf[3]) {
      mesh->nsurf++;
      if (!obj->info) {
        obj->info = d3_SelectSurf(obj);
        if (!obj->info) {
          k = 0;
          do {
            if (k >= 3)
              break;
            if (obj->material->surf[k].ntris > 0 &&
                obj->material->surf[k].nkeys > 0 && obj->material->surf[k].mesh)
              obj->info = &obj->material->surf[k];
            k++;
          } while (!obj->info);
        }
      }
    }
    stock->refs++;
  }
}
#else
void d3io_AttachStock(D3OBJECT *obj, D3SURF *surf, char *name) {
  D3COLORU col;
  D3BGF *stock;
  D3SURF *s;
  D3TRI *tri;
  TSTEXTURE *tex;
  D3MESH *mesh;
  char buf[0x100];
  int i, k;

  stock = d3io_FindStock(name);
  if (stock) {
    s = surf;
    s->nkeys = stock->nverts;
    s->ntris = stock->npolys;
    s->mesh = stock;
    s->active = 0;
    d3_AllocObjectPolys(s);
    col.col = 0xffffffff;
    if (s->nkeys > 0)
      for (i = 0; i < s->nkeys + 8; i++) {
        s->keys[i].src = &stock->vtx[i];
        s->keys[i].rawFlags = 0;
        s->keys[i].color = 0xffffffff;
        s->keys[i].specular = 0xffffffff;
      }
    tri = s->tris;
    for (i = 0; i < s->ntris; i++, tri++) {
      tri->vofs = 0.0f;
      tri->bits.b0 = 0;
      tri->uofs = 0.0f;
      tri->zofs = 0.0f;
      tri->src = stock->polys + i;
      for (k = 0; k < 3; k++) {
        D3VERTEX *v = &s->keys[tri->src->v[k]];
        tri->v[k] = v;
        v->rawFlags |= 0x80;
      }
      tri->flags = 0;
      if (tri->src->tex >= 0) {
        tex = tst_Textures + tri->src->tex;
        tri->tex = tst_Textures + tri->src->tex;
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
          for (k = 0; k < 3; k++) {
            tri->v[k]->c = col.c;
            tri->v[k]->s = col.c;
          }
        }
        tri->bits.b3 = tex->bits;
        for (k = 0; k < 3; k++)
          tri->v[k]->wrap = tex->bits & 1;
      } else
        tri->tex = 0;
    }
    s->texSet = 0;
    s->texHandles =
        mem_Alloc(stock->ntex * sizeof(*s->texHandles), "d3_io:CurTexSet");
    for (i = 0; i < stock->ntex; i++)
      for (k = 0; k < s->ntris; k++)
        if (s->tris[k].src && s->tris[k].src->mat == i) {
          if (s->tris[k].tex) {
            s->texHandles[i] = s->tris[k].tex;
            tex_AddRef(s->texHandles[i], 1);
          } else
            sprintf(buf, "stock object %s, texture %s not found", stock->name,
                    stock->texnames + i * 0x40);
          break;
        }
    for (i = 0; i < stock->ntex; i++)
      if (!s->texHandles[i]) {
        strcpy(buf, "Error attaching Stock-Object \"");
        strcat(buf, stock->name);
        strcat(buf, "\": Not all Textures used/found!");
        break;
      }
    mesh = obj->material;
    if (surf != &mesh->surf[3]) {
      mesh->nsurf++;
#ifndef DCP_TARGET_tl /* the TL's D3OBJECT has no meshMode (include/d3.h) */
      obj->meshMode = 4;
#endif
      if (!obj->info) {
        obj->info = d3_SelectSurf(obj);
        if (!obj->info) {
          k = 0;
          do {
            if (k >= 3)
              break;
            if (obj->material->surf[k].ntris > 0 &&
                obj->material->surf[k].nkeys > 0 && obj->material->surf[k].mesh)
              obj->info = &obj->material->surf[k];
            k++;
          } while (!obj->info);
        }
      }
    }
    stock->refs++;
  }
}
#endif
/* 0x44c9d0, the file name(s) of a stock object's LOD: lod < 0 the "_s" variant, lod 0 the best one found
   (mode 2) or the base name, else "name_<lod - 1>" */

char d3io_LodName(char *name, char *name2, int lod, char *out, char *out2) {
  if (lod < 0) {
    if (d3io_Lod.shadow) {
      strcpy(out, name);
      strcat(out, "_s");
      if (name2 && out2) {
        strcpy(out2, name2);
        strcat(out2, "_s");
      }
      return 1;
    }
  } else if (lod == 0) {
    if (d3io_Lod.mode == 2) {
      for (lod = 2; lod >= 0; lod--) {
        if (lod > 0) {
          sprintf(out, "%s_%i", name, lod - 1);
          if (name2 && out2)
            sprintf(out2, "%s_%i", name2, lod - 1);
        } else {
          strcpy(out, name);
          if (name2 && out2)
            strcpy(out2, name2);
        }
        if (d3io_StockFile(out, ".bgf"))
          return 1;
      }
    } else {
      strcpy(out, name);
      if (name2 && out2)
        strcpy(out2, name2);
      return 1;
    }
  } else {
    int k = d3io_Lod.mode == 2 ? 2 - lod : lod;
    sprintf(out, "%s_%i", name, k - 1);
    if (name2 && out2)
      sprintf(out2, "%s_%i", name2, k - 1);
    return 1;
  }
  return 0;
}
/* 0x44cbb0, attaches the stock object `name` to obj: into surf, or (surf 0) its LODs into the mesh's
   surfaces 0..2 and the "_s" variant into surface 3 */

void d3_AttachMesh(D3OBJECT *obj, D3SURF *surf, char *name) {
  char buf[0x100];
  int i, n;

  if (surf) {
    if (d3io_FindStock(name)) {
      if (!obj->material)
        d3_AddObjectDrawData(obj);
      d3io_AttachStock(obj, surf, name);
    }
  } else {
    d3io_LodName(name, 0, 0, buf, 0);
    if (d3io_FindStock(buf)) {
      if (!obj->material)
        d3_AddObjectDrawData(obj);
      d3io_AttachStock(obj, &obj->material->surf[0], buf);
      if (d3io_LodName(name, 0, -1, buf, 0) && d3io_FindStock(buf))
        d3io_AttachStock(obj, &obj->material->surf[3], buf);
      if (d3io_Lod.mode == 1) {
        for (i = 1, n = 1; i < 3; i++) {
          if (n >= 3)
            break;
          if (d3io_LodName(name, 0, i, buf, 0) && d3io_FindStock(buf)) {
            d3io_AttachStock(obj, &obj->material->surf[n], buf);
            n++;
          }
        }
      }
    }
  }
}
/* 0x44cd40, drops a reference to a mesh and frees it with its textures when the last one is gone */
#ifdef DCP_TARGET_tl
/* tl:0x440800, the TL's: releases the textures by the stock object's texture list (textures, d3iot_Finish), its
   D3DX meshes and the arrays d3iot_Finish / d3iot_CreateMesh / d3iot_ExpandVerts made (the points and polys are
   already gone) */
void d3iot_DeleteStockObject(D3BGF *m) {
  int i;
  int z = 0;

  if (--m->refs <= z) {
    m->next->prev = m->prev;
    m->prev->next = m->next;
    for (i = z; i < m->ntex; i++)
      if (m->textures[i])
        tex_Release(m->textures[i]);
    mem_Free(m->texnames);
    m->texnames = 0;
    mem_Free(m->textures);
    m->textures = 0;
    if (m->dxMesh) {
      d8_RefCount = m->dxMesh->lpVtbl->Release(m->dxMesh);
      m->dxMesh = 0;
    }
    mem_Free(m->points);
    m->points = 0;
    mem_Free(m->indices);
    m->indices = 0;
    mem_Free(m->materials);
    m->materials = 0;
    mem_Free(m->uvs);
    m->uvs = 0;
    if (m->tlflags & 2) {
      if (m->animMesh) {
        d8_RefCount = m->animMesh->lpVtbl->Release(m->animMesh);
        m->animMesh = 0;
      }
      mem_Free(m->expUV);
      m->expUV = 0;
      mem_Free(m->expIndices);
      m->expIndices = 0;
      mem_Free(m->repeat);
      m->repeat = 0;
    }
    mem_Free(m);
  }
}
#else
void d3iot_DeleteStockObject(D3BGF *m) {
  int i, t, max;
  char *used;
  int z = 0;

  if (--m->refs <= z) {
    m->next->prev = m->prev;
    m->prev->next = m->next;
    max = -1;
    for (i = z; i < m->npolys; i++)
      if (m->polys[i].tex > max)
        max = m->polys[i].tex;
    used = mem_Alloc(max + 1, "d3_io_t:DeleteStockObject");
    for (i = z; i < m->npolys; i++) {
      t = m->polys[i].tex;
      if (t != -1 && !used[t]) {
        tex_Release(&tst_Textures[t]);
        used[m->polys[i].tex] = 1;
      }
    }
    mem_Free(used);
    mem_Free(m->verts);
    m->verts = 0;
    mem_Free(m->polys);
    m->polys = 0;
    mem_Free(m->texnames);
    m->texnames = 0;
    mem_Free(m);
  }
}
#endif
/* 0x44ce40, radius and bounding box (8 corners appended to the vertices) of a mesh */

#ifdef DCP_TARGET_tl
/* tl:0x440970, the TL's: the radius from the largest squared length (one sqrt), and at the end the radius around
   the box's centre (radiusAdd tl:0x1dc) 
   Draft: the sum of squares' x87 order in the first loop (the image accumulates in place) and a register after it.
   mn.y cleared before the diagonal: a move-one-statement round (845 -> 756). */
void d3iot_CalcBounds(D3BGF *m) {
  float r, d, dz, z1;
  float *v, *v0;
  int i, n;
  D3VECTOR4 mn, mx;

  r = 0.0f;
  n = m->nverts;
  if (n > 0) {
    v = m->verts;
    for (i = n; i; i--) {
      d = v[2] * v[2] + v[0] * v[0] + v[1] * v[1];
      if (d > r)
        r = d;
      v += 6;
    }
  }
  m->radius = m->diagonal = (float)sqrt(r);
  m->cx = 0.0f;
  m->cy = 0.0f;
  m->cz = 0.0f;
  if (n > 0) {
    mx.x = -1e10f;
    z1 = -1e10f;
    mx.y = -1e10f;
    mn.x = 1e10f;
    mn.y = 1e10f;
    mn.z = 1e10f;
    v0 = m->verts;
    v = m->verts;
    for (i = n; i; i--) {
      if (!(mn.x < v[0]))
        mn.x = v[0];
      mn.y = min(mn.y, v[1]);
      mn.z = min(mn.z, v[2]);
      if (!(mx.x > v[0]))
        mx.x = v[0];
      mx.y = max(mx.y, v[1]);
      z1 = max(z1, v[2]);
      v += 6;
    }
    v0[n * 6] = mn.x;
    D3BGF_CORNER(m, 0)->y = mn.y;
    D3BGF_CORNER(m, 0)->z = mn.z;
    m->verts[(m->nverts + 1) * 6] = mx.x;
    D3BGF_CORNER(m, 1)->y = mn.y;
    D3BGF_CORNER(m, 1)->z = mn.z;
    m->verts[(m->nverts + 2) * 6] = mn.x;
    D3BGF_CORNER(m, 2)->y = mx.y;
    D3BGF_CORNER(m, 2)->z = mn.z;
    m->verts[(m->nverts + 3) * 6] = mx.x;
    D3BGF_CORNER(m, 3)->y = mx.y;
    D3BGF_CORNER(m, 3)->z = mn.z;
    m->verts[(m->nverts + 4) * 6] = mn.x;
    D3BGF_CORNER(m, 4)->y = mn.y;
    D3BGF_CORNER(m, 4)->z = z1;
    m->verts[(m->nverts + 5) * 6] = mx.x;
    D3BGF_CORNER(m, 5)->y = mn.y;
    D3BGF_CORNER(m, 5)->z = z1;
    m->verts[(m->nverts + 6) * 6] = mn.x;
    D3BGF_CORNER(m, 6)->y = mx.y;
    D3BGF_CORNER(m, 6)->z = z1;
    m->verts[(m->nverts + 7) * 6] = mx.x;
    D3BGF_CORNER(m, 7)->y = mx.y;
    D3BGF_CORNER(m, 7)->z = z1;
    v = m->verts + m->nverts * 6;
    mx.x -= mn.x;
    mx.y -= mn.y;
    dz = z1 - mn.z;
    mn.y = 0.0f;
    d = (float)sqrt(dz * dz + mx.y * mx.y + mx.x * mx.x);
    m->diagonal = d;
    mn.x = 0.0f;
    mn.z = 0.0f;
    for (i = 8; i; i--) {
      mn.x += v[0];
      mn.y += v[1];
      mn.z += v[2];
      v += 6;
    }
    m->cx = mn.x * 0.125f;
    m->cy = mn.y * 0.125f;
    m->cz = mn.z * 0.125f;
  }
  r = 0.0f;
  for (i = n, v = m->verts; i; i--, v += 6) {
    mx.x = v[0] - m->cx;
    mx.y = v[1] - m->cy;
    dz = v[2] - m->cz;
    d = dz * dz + mx.y * mx.y + mx.x * mx.x;
    if (d > r)
      r = d;
  }
  m->radiusAdd = (float)sqrt(r);
}
#else
void d3iot_CalcBounds(D3BGF *m) {
  float r, d, dz, z1;
  float *v, *v0;
  int i, n;
  D3VECTOR4 mn, mx;

  r = 0.0f;
  n = m->nverts;
  if (n > 0) {
    v = m->verts;
    for (i = n; i; i--) {
      d = (float)sqrt(v[1] * v[1] + v[0] * v[0] + v[2] * v[2]);
      if (d > r)
        r = d;
      v += 6;
    }
  }
  m->radius = m->diagonal = r;
  m->cx = 0.0f;
  m->cy = 0.0f;
  m->cz = 0.0f;
  if (n > 0) {
    mx.x = -1e10f;
    z1 = -1e10f;
    mx.y = -1e10f;
    mn.x = 1e10f;
    mn.y = 1e10f;
    mn.z = 1e10f;
    v0 = m->verts;
    v = m->verts;
    for (i = n; i; i--) {
      if (!(mn.x < v[0]))
        mn.x = v[0];
      mn.y = min(mn.y, v[1]);
      mn.z = min(mn.z, v[2]);
      if (!(mx.x > v[0]))
        mx.x = v[0];
      mx.y = max(mx.y, v[1]);
      z1 = max(z1, v[2]);
      v += 6;
    }
    v0[n * 6] = mn.x;
    D3BGF_CORNER(m, 0)->y = mn.y;
    D3BGF_CORNER(m, 0)->z = mn.z;
    m->verts[(m->nverts + 1) * 6] = mx.x;
    D3BGF_CORNER(m, 1)->y = mn.y;
    D3BGF_CORNER(m, 1)->z = mn.z;
    m->verts[(m->nverts + 2) * 6] = mn.x;
    D3BGF_CORNER(m, 2)->y = mx.y;
    D3BGF_CORNER(m, 2)->z = mn.z;
    m->verts[(m->nverts + 3) * 6] = mx.x;
    D3BGF_CORNER(m, 3)->y = mx.y;
    D3BGF_CORNER(m, 3)->z = mn.z;
    m->verts[(m->nverts + 4) * 6] = mn.x;
    D3BGF_CORNER(m, 4)->y = mn.y;
    D3BGF_CORNER(m, 4)->z = z1;
    m->verts[(m->nverts + 5) * 6] = mx.x;
    D3BGF_CORNER(m, 5)->y = mn.y;
    D3BGF_CORNER(m, 5)->z = z1;
    m->verts[(m->nverts + 6) * 6] = mn.x;
    D3BGF_CORNER(m, 6)->y = mx.y;
    D3BGF_CORNER(m, 6)->z = z1;
    m->verts[(m->nverts + 7) * 6] = mx.x;
    D3BGF_CORNER(m, 7)->y = mx.y;
    D3BGF_CORNER(m, 7)->z = z1;
    v = m->verts + m->nverts * 6;
    mx.x -= mn.x;
    mx.y -= mn.y;
    dz = z1 - mn.z;
    d = (float)sqrt(dz * dz + mx.y * mx.y + mx.x * mx.x);
    m->diagonal = d;
    mn.x = 0.0f;
    mn.y = 0.0f;
    mn.z = 0.0f;
    for (i = 8; i; i--) {
      mn.x += v[0];
      mn.y += v[1];
      mn.z += v[2];
      v += 6;
    }
    m->cx = mn.x * 0.125f;
    m->cy = mn.y * 0.125f;
    m->cz = mn.z * 0.125f;
  }
}
#endif
/* 0x44d1c0, finishes a loaded mesh: always computes its bounds (radius, diagonal, centre, box corners),
   and its normals when bounds is set; returns nothing */

#ifndef DCP_TARGET_tl
void d3iot_Finish(D3BGF *m, char bounds) {
  d3iot_CalcBounds(m);
  if (bounds)
    d3_CalcNormals(m);
}
#else
void d3iot_ExpandVerts(D3BGF *m);         /* tl:0x440fd0 */
ID3DXMesh *d3iot_CreateMesh(D3BGF *m);    /* tl:0x4414a0 */

/* tl:0x440d50, the TL's: after the bounds (and normals) it keeps the box's corners (box), builds the D3DX mesh
   (dxMesh, d3iot_CreateMesh) and for an animated mesh (flag 2) the points repeated per uv (d3iot_ExpandVerts); the
   first poly with a mirror texture gives the mirror's plane (flag 4); then per texture the first poly's texture
   (textures), the polys' materials and uv, and the points and polys are freed */
void d3iot_Finish(D3BGF *m, char bounds) {
  D3VECTOR p[3];
  int i, k;

  d3iot_CalcBounds(m);
  if (bounds)
    d3_CalcNormals(m);
  for (i = 0; i < 8; i++) {
    m->box[i].x = m->vtx[m->nverts + i].x;
    m->box[i].y = m->vtx[m->nverts + i].y;
    m->box[i].z = m->vtx[m->nverts + i].z;
  }
  m->dxMesh = d3iot_CreateMesh(m);
  m->animMesh = 0;
  if (m->tlflags & 2)
    d3iot_ExpandVerts(m);
  m->tlflags &= ~4;
  for (i = 0; i < m->npolys; i++) {
    if (m->polys[i].tex >= 0 && tst_Textures[m->polys[i].tex].mirror) {
      for (k = 0; k < 3; k++) {
        p[k].x = m->vtx[m->polys[i].v[k]].x;
        p[k].y = m->vtx[m->polys[i].v[k]].y;
        p[k].z = m->vtx[m->polys[i].v[k]].z;
      }
      D3DXPlaneFromPoints((D3DXPLANE *)m->plane, (D3DXVECTOR3 *)&p[0], (D3DXVECTOR3 *)&p[1],
                          (D3DXVECTOR3 *)&p[2]);
      D3DXPlaneNormalize((D3DXPLANE *)m->plane, (D3DXPLANE *)m->plane);
      m->tlflags |= 4;
      break;
    }
  }
  m->textures = mem_Alloc(m->ntex * 4, "d3io:StockObjectTextures");
  for (i = 0; i < m->ntex; i++)
    for (k = 0; k < m->npolys; k++)
      if (m->polys[k].mat == i && m->polys[k].tex >= 0) {
        m->textures[i] = &tst_Textures[m->polys[k].tex];
        break;
      }
  m->materials = mem_Alloc(m->npolys * 4, "d3io:StockObjectMaterials");
  m->uvs = mem_Alloc(m->npolys * 0x18, "d3io:StockObjectUVs");
  for (i = 0; i < m->npolys; i++) {
    m->materials[i] = m->polys[i].mat;
    for (k = 0; k < 6; k++)
      m->uvs[i * 6 + k] = m->polys[i].uv[0][k];
  }
  mem_Free(m->verts);
  m->verts = 0;
  mem_Free(m->polys);
  m->polys = 0;
}
/* tl:0x440fd0, an animated mesh's points repeated per distinct uv ("d3io:GenerateVertexExpandedMesh(PointRef)"):
   per point the poly corners that use it (corner | 0x40000000; a corner whose uv equals an earlier one's within
   0.0001 loses the bit), then per point one copy per kept corner: its uv (expUV), the copies (repeat) and the polys'
   indices moved to them (expIndices); nexpVerts the copies in all (at least nverts) 
   Draft: 0x10 longer, stack slots and registers in the corner loops. */
void d3iot_ExpandVerts(D3BGF *m) {
  int *cnt, *refs, *r;
  int max, nexp, n, i, j, b, k, e, p, c, p2, c2;
  unsigned short *idx;

  cnt = mem_Alloc(m->nverts * 4, "d3io:GenerateVertexExpandedMesh(PointRef)");
  m->expIndices = mem_Alloc(m->npolys * 6, "d3io:StockObjectIndices");
  for (i = 0; i < m->npolys; i++)
    for (k = 0; k < 3; k++)
      m->expIndices[i * 3 + k] = m->polys[i].v[k];
  for (i = 0; i < m->npolys; i++)
    for (k = 0; k < 3; k++)
      cnt[m->polys[i].v[k]]++;
  max = 0;
  for (i = 0; i < m->nverts; i++)
    if (max <= cnt[i])
      max = cnt[i];
  max++;
  mem_Free(cnt);
  refs = mem_Alloc(m->nverts * max * 4, "d3io:GenerateVertexExpandedMesh(PointRef)");
  for (i = 0, n = 0; i < m->npolys; i++)
    for (k = 0; k < 3; k++, n++) {
      refs[m->polys[i].v[k] * max + refs[m->polys[i].v[k] * max] + 1] = n | 0x40000000;
      refs[m->polys[i].v[k] * max]++;
    }
  nexp = 0;
  for (i = 0, r = refs; i < m->nverts; i++, r += max) {
    nexp += r[0];
    for (j = 0; j < r[0]; j++) {
      p = (r[j + 1] & 0x3ffffff) / 3;
      c = (r[j + 1] & 0x3ffffff) % 3;
      if (r[j + 1] & 0x40000000)
        for (b = j + 1; b < r[0]; b++) {
          e = r[b + 1];
          if (e & 0x40000000) {
            p2 = (e & 0x3ffffff) / 3;
            c2 = (e & 0x3ffffff) % 3;
            if (fabs(m->polys[p].uv[c][0] - m->polys[p2].uv[c2][0]) <= 0.0001f &&
                fabs(m->polys[p].uv[c][1] - m->polys[p2].uv[c2][1]) <= 0.0001f) {
              r[b + 1] = e & 0x3fffffff;
              nexp--;
            }
          }
        }
    }
  }
  if (nexp <= m->nverts)
    nexp = m->nverts;
  m->expUV = mem_Alloc(nexp * 8, "d3io:StockObjectUV");
  m->repeat = mem_Alloc(m->nverts * 4, "d3io:StockObjectVertexRepeat");
  n = 0;
  for (i = 0, r = refs; i < m->nverts; i++, r += max)
    for (j = 0; j < r[0]; j++) {
      p = (r[j + 1] & 0x3ffffff) / 3;
      c = (r[j + 1] & 0x3ffffff) % 3;
      if (r[j + 1] & 0x40000000) {
        ((int *)m->expUV)[n * 2] = *(int *)&m->polys[p].uv[c][0];
        ((int *)m->expUV)[n * 2 + 1] = *(int *)&m->polys[p].uv[c][1];
        if (m->repeat[i] > 0)
          for (k = 0; k < m->npolys * 3; k++) {
            idx = &m->expIndices[k];
            if (*idx >= n)
              (*idx)++;
            else if (*idx == n - m->repeat[i] &&
                     fabs(m->polys[k / 3].uv[k % 3][0] - m->expUV[n * 2]) <= 0.0001f &&
                     fabs(m->polys[k / 3].uv[k % 3][1] - m->expUV[n * 2 + 1]) <= 0.0001f)
              *idx = n;
          }
        m->repeat[i]++;
        n++;
      }
    }
  m->nexpVerts = nexp;
  mem_Free(refs);
}

/* a stock object's mesh vertex (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1) */
typedef struct D3IOVERT {
  float x, y, z;
  float nx, ny, nz;
  float u, v;
} D3IOVERT;

/* tl:0x4414a0, the stock object's D3DX mesh: the points' positions (points) and indices (indices) kept, a system
   memory mesh of three vertices per poly (position, normal, the poly's uv) with the materials as attributes,
   welded, optimized in place by attribute and vertex cache (D3DXMESHOPT_ATTRSORT | D3DXMESHOPT_VERTEXCACHE) and
   cloned into a managed write-only mesh 
   Draft: esi / edi swapped and one stack slot fewer than the image (0x48 against 0x4c). */
ID3DXMesh *d3iot_CreateMesh(D3BGF *m) {
  ID3DXMesh *mesh, *out;
  DWORD *attr;
  D3IOVERT *v;
  WORD *ib;
  DWORD *adj;
  D3DXWELDEPSILONS eps;
  int i, k;

  out = 0;
  if (D3DXCreateMeshFVF(m->npolys, m->npolys * 3, D3DXMESH_SYSTEMMEM,
                        D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1, d8_Device, &mesh) < 0)
    return out;
  m->points = mem_Alloc(m->nverts * 12, "d3io:StockObjectVertices");
  for (i = 0; i < m->nverts; i++) {
    m->points[i].x = m->vtx[i].x;
    m->points[i].y = m->vtx[i].y;
    m->points[i].z = m->vtx[i].z;
  }
  m->indices = mem_Alloc(m->npolys * 6, "d3io:Indices");
  if (mesh->lpVtbl->LockAttributeBuffer(mesh, 0, &attr) >= 0) {
    for (i = 0; i < m->npolys; i++) {
      attr[i] = m->polys[i].mat;
      for (k = 0; k < 3; k++)
        m->indices[i * 3 + k] = m->polys[i].v[k];
    }
    mesh->lpVtbl->UnlockAttributeBuffer(mesh);
  }
  if (mesh->lpVtbl->LockVertexBuffer(mesh, 0, (BYTE **)&v) >= 0) {
    for (i = 0; i < m->npolys; i++)
      for (k = 0; k < 3; k++) {
        v[i * 3 + k].x = m->vtx[m->polys[i].v[k]].x;
        v[i * 3 + k].y = m->vtx[m->polys[i].v[k]].y;
        v[i * 3 + k].z = m->vtx[m->polys[i].v[k]].z;
        v[i * 3 + k].nx = m->vtx[m->polys[i].v[k]].nx;
        v[i * 3 + k].ny = m->vtx[m->polys[i].v[k]].ny;
        v[i * 3 + k].nz = m->vtx[m->polys[i].v[k]].nz;
        v[i * 3 + k].u = m->polys[i].uv[k][0];
        v[i * 3 + k].v = m->polys[i].uv[k][1];
      }
    mesh->lpVtbl->UnlockVertexBuffer(mesh);
  }
  if (mesh->lpVtbl->LockIndexBuffer(mesh, 0, (BYTE **)&ib) >= 0) {
    for (i = 0; i < m->npolys; i++)
      for (k = 0; k < 3; k++)
        ib[i * 3 + k] = i * 3 + k;
    mesh->lpVtbl->UnlockIndexBuffer(mesh);
  }
  adj = mem_Alloc(m->npolys * 12, "d3io:Adjacency");
  D3_ZERO(&eps, sizeof(eps));
  D3DXWeldVertices(mesh, &eps, 0, adj, 0, 0);
  mesh->lpVtbl->OptimizeInplace(mesh, D3DXMESHOPT_ATTRSORT | D3DXMESHOPT_VERTEXCACHE, adj, 0, 0, 0);
  mem_Free(adj);
  adj = 0;
  mesh->lpVtbl->CloneMeshFVF(mesh, D3DXMESH_MANAGED | D3DXMESH_WRITEONLY, D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1,
                             d8_Device, &out);
  d8_RefCount = mesh->lpVtbl->Release(mesh);
  return out;
}
#endif
/* unlinked, removed by /OPT:REF: the first user of ".TXS" and ".BGF" (d3_io_t's strings after
   d3iot_DeleteStockObject's tag, before d3iot_LoadTexSet's; d3iot_LoadTexSet / d3iot_LoadBGF alone put them behind
   their own tags) and the game's perror call (LIBC's perror.obj, whose text /OPT:REF drops: it loads syserr.obj,
   the error texts _sys_errlist / _sys_nerr the original holds with no reader, after acos's common.obj): 1 when the
   mesh name.BGF and its texture set name.TXS both exist, a missing file reported on stderr */

int d3iot_MeshFilesExist(char *name) {
  char path[0x100];

  strcpy(path, name);
  strcat(path, ".BGF");
  if (!file_Exists(path)) {
    perror(path);
    return 0;
  }
  strcpy(path, name);
  strcat(path, ".TXS");
  if (!file_Exists(path)) {
    perror(path);
    return 0;
  }
  return 1;
}
/* 0x44d1f0, reads the texture set (.TXS) of a mesh: w x h names of 0x40 bytes */

void d3iot_LoadTexSet(char *name, char **out, int *w, int *h) {
  char *path;
  void *f;
  int i, j;

  if (name) {
    path = d3io_StockFile(name, ".TXS");
    if (path) {
      f = vfs_Tfopen(path, "rb", vfs_Root);
      if (f) {
        bio_rd_i(f, &i);
        if (i == 0x23f209ae) {
          bio_rd_i(f, &i);
          bio_rd_i(f, &j);
          if (i > 0 && j > 0) {
            if (*out) {
              mem_Free(*out);
              *out = 0;
            }
            *out = mem_Alloc(j * i * 0x40, "d3_io:LoadtextureSet");
            *w = i;
            *h = j;
            for (i = 0; i < *w; i++)
              for (j = 0; j < *h; j++)
                bio_rd_s(f, *out + (*h * i + j) * 0x40);
          }
        }
        vfs_fclose(f);
      }
    }
  }
}

/* 0x44d330, loads a BGF mesh (or finds it among the loaded ones).
   tl:0x441920: the TL's sets the animated flag (D3BGF.tlflags 2) from the weld test or the file's flag01. Draft
   (tl): the same size and calls; registers differ from +0x84 (the weld byte in the parameter slot, ebx / edi). */

D3BGF *d3iot_LoadBGF(char *path, char *name, char *texnames, int ntexsets,
                     int ntex) {
  D3BGF *m = 0;
  char buf[256];
  D3BGFDESC desc;
  void *f;
  int i, j, k, n, mi;
  float s1, c1, s2, c2, t1, t2, a, b;
  char *used;
  char *tmp;
#ifdef DCP_TARGET_tl
  char weld;
#endif

  strcpy(buf, path);
  strupr(buf);
  if (strstr(buf, ".BGF")) {
#ifndef DCP_TARGET_tl
    m = d3_FindBGF(buf, name, texnames, ntexsets, ntex);
    if (m) {
      d3iot_Finish(m, 0);
      return m;
    }
    d3_AddFLChunk(buf, d3_BGFCanWeld(buf));
    m = d3_FindBGF(buf, name, texnames, ntexsets, ntex);
    if (m) {
      d3iot_Finish(m, 0);
      return m;
    }
#else
    /* the TL's (tl:0x441970): a mesh whose points are not welded is animated (D3BGF.tlflags 2, d3iot_Finish) */
    weld = d3_BGFCanWeld(buf);
    m = d3_FindBGF(buf, name, texnames, ntexsets, ntex);
    if (!m) {
      d3_AddFLChunk(buf, weld);
      m = d3_FindBGF(buf, name, texnames, ntexsets, ntex);
    }
    if (m) {
      m->tlflags ^= ((!weld << 1) ^ m->tlflags) & 2;
      d3iot_Finish(m, 0);
      return m;
    }
#endif
    D3_ZERO(&desc, sizeof desc);
    f = vfs_Tfopen(buf, "rb", vfs_Root);
    if (f) {
      D3VECTOR4 v;

      d3_ReadBGF(f, &desc);
      vfs_fclose(f);
      if (desc.npoly > 0 && desc.npts > 0) {
        m = mem_Alloc(sizeof(D3BGF), "d3_io:LoadAGI(obj)");
        strncpy(m->name, name, 0x3f);
        m->name[0x3f] = 0;
#ifdef DCP_TARGET_tl
        m->tlflags ^= ((desc.flag01 << 1) ^ m->tlflags) & 2;
#endif
        if (desc.flag01 == 0) {
          for (i = 0; i < desc.npts; i++) {
            for (j = 0; j < desc.npts;) {
              if (i == j ||
                  !d3_VecEqual((D3VECTOR *)(desc.pts + i * 6),
                               (D3VECTOR *)(desc.pts + j * 6), 0.001f)) {
                j++;
              } else {
                for (k = 0; k < desc.npoly; k++) {
                  for (n = 0; n < 3; n++) {
                    if (desc.polys[k].v[n] == j)
                      desc.polys[k].v[n] = i;
                    else if (desc.polys[k].v[n] > j)
                      desc.polys[k].v[n]--;
                  }
                }
                desc.npts--;
                memmove(desc.pts + j * 6, desc.pts + (j + 1) * 6,
                        (desc.npts - j) * 0x18);
              }
            }
          }
        }
        m->nverts = desc.npts;
        m->verts = mem_Alloc((desc.npts * 3 + 0x18) * 8, "d3_io:LoadAGF(poi)");
        s1 = (float)sin(-1.5707963705062866);
        c1 = (float)cos(-1.5707963705062866);
        s2 = (float)sin(3.1415927410125732);
        c2 = (float)cos(3.1415927410125732);
        for (k = 0; k < m->nverts; k++) {
          D3VECTOR4 bv;

          v.x = desc.pts[k * 6];
          t1 = (c1 * desc.pts[k * 6 + 1]) - (s1 * desc.pts[k * 6 + 2]);
          t2 = c1 * desc.pts[k * 6 + 2];
          t2 += s1 * desc.pts[k * 6 + 1];
          bv.x = v.x * c2 + s2 * t2;
          bv.z = (t2 * c2) - (v.x * s2);
          bv.x = bv.x * -1.0f;
          m->verts[k * 6] = c2 * bv.x + bv.z * s2;
          m->verts[k * 6 + 1] = t1;
          m->verts[k * 6 + 2] = bv.z * c2 - bv.x * s2;
        }
        if (desc.nmat > 0) {
          used = mem_Alloc(desc.nmat, "d3_io:RemoveDoubleMaterials");
          for (j = 0; j < desc.nmat; j++) {
            if (!used[j]) {
              used[j] = 1;
              for (k = j + 1; k < desc.nmat; k++) {
                if (!memcmp(&desc.mats[j], &desc.mats[k], sizeof(D3BGFMAT))) {
                  for (i = 0; i < desc.npoly; i++)
                    if (desc.polys[i].mat == k)
                      desc.polys[i].mat = j;
                  used[k] = 1;
                }
              }
            }
          }
          mem_Free(used);
          used = mem_Alloc(desc.nmat, "d3_io:RemoveUnusedMaterials");
          k = desc.nmat;
          for (n = 0; n < desc.npoly; n++)
            if (desc.polys[n].mat >= 0)
              used[desc.polys[n].mat] = 1;
          for (i = 0; i < k;) {
            if (!used[i]) {
              for (n = 0; n < desc.npoly; n++)
                if (desc.polys[n].mat > i)
                  desc.polys[n].mat--;
              k--;
              memmove(&desc.mats[i], &desc.mats[i + 1], (k - i) * 0xe0);
              memmove(used + i, used + i + 1, k - i);
            } else {
              i++;
            }
          }
          desc.nmat = k;
          mem_Free(used);
        }
        m->npolys = desc.npoly;
        m->polys = mem_Alloc(desc.npoly * 0x38, "d3_io:LoadAGF(pol)");
        D3_COPY(m->polys, desc.polys, m->npolys * 0x38);
        used = mem_Alloc(desc.nmat, "d3_io:Materials(bool)");
        tmp = mem_Alloc(desc.nmat * 0xe0, "d3_io:TempMat[ReOrder]");
        D3_COPY_AT(tmp, desc.mats, desc.nmat * 0xe0);
        k = 0;
        for (i = 0; i < m->npolys; i++) {
          n = desc.polys[i].mat;
          if (n > -1 && !used[n]) {
            used[n] = 1;
            for (j = 0; j < m->npolys; j++)
              if (desc.polys[j].mat == n)
                m->polys[j].mat = k;
            D3FL_COPY3((char *)desc.mats + k * 0xe0, tmp + n * 0xe0, 0xe0);
            k++;
          }
        }
        mem_Free(tmp);
        mem_Free(used);
        for (i = 0; i < m->npolys; i++) {
          n = m->polys[i].mat;
          if (n >= 0) {
            for (j = 0; j < 3; j++) {
              a = ((m->polys[i].uv[j][0]) * desc.mats[n].su + 0.5f) -
                  (desc.mats[n].su * 0.5f);
              b = ((m->polys[i].uv[j][1]) * desc.mats[n].sv + 0.5f) -
                  (desc.mats[n].sv * 0.5f);
              m->polys[i].uv[j][0] = (float)cos(desc.mats[n].rot) * a -
                                     (float)sin(desc.mats[n].rot) * b +
                                     desc.mats[n].ou;
              m->polys[i].uv[j][1] =
                  (float)sin(desc.mats[n].rot + 3.14159274f) * a +
                  (float)cos(desc.mats[n].rot + 3.14159274f) * b +
                  desc.mats[n].ov;
            }
          }
        }
        if (!texnames || ntexsets <= 0 || ntex != desc.nmat) {
          m->ntex = desc.nmat;
          m->nsets = 1;
          m->texnames = mem_Alloc(m->ntex << 6, "d3_io:LoadAGF(texset)");
          for (i = 0; i < desc.nmat; i++) {
            if (desc.mats[i].name[2][0])
              strcpy(m->texnames + i * 0x40, desc.mats[i].name[2]);
            else if (desc.mats[i].name[0][0])
              strcpy(m->texnames + i * 0x40, desc.mats[i].name[0]);
            else if (desc.mats[i].name[1][0])
              strcpy(m->texnames + i * 0x40, desc.mats[i].name[1]);
          }
        } else {
          m->ntex = ntex;
          m->nsets = ntexsets;
          m->texnames = texnames;
        }
        used = mem_Alloc(m->npolys, "d3_io:LoadAGF(texref)");
        for (i = 0; i < m->ntex; i++) {
          D3BGFFLAGS fl;
          struct TSTEXTURE *tex;
          fl.all = 0;
          fl.s.b0 = 0xff;
          if (desc.mats[i].kind > 0) {
            fl.s.b0 = desc.mats[i].c1;
            if (desc.mats[i].kind == 2)
              fl.s.c0 |= 1;
          }
          fl.s.b1 = desc.mats[i].c7;
          fl.s.c1 = desc.mats[i].c2;
          if (desc.mats[i].name[2][0] == 0)
            tex = tex_Load(m->texnames + i * 0x40, fl.f,
                           ((desc.mats[i].c3 << 4 | desc.mats[i].c6) * 2 | desc.mats[i].c5) * 2,
                           desc.mats[i].c8 << 4 | desc.mats[i].c9);
          else
            tex = tex_Load(m->texnames + i * 0x40, fl.f,
                           (((desc.mats[i].c3 << 4 | desc.mats[i].c6) * 2 | desc.mats[i].c5) * 2) | 1,
                           desc.mats[i].c8 << 4 | desc.mats[i].c9);
          mi = tex ? tex - tst_Textures : -1;
          for (j = 0; j < m->npolys; j++) {
            if (!used[j] && m->polys[j].mat == i) {
              m->polys[j].tex = mi;
              used[j] = 1;
            }
          }
        }
        mem_Free(used);
        for (i = 0; i < desc.nattach; i++) {
          strncpy(m->attach[i].name, desc.attach[i].name, 0x3f);
          m->attach[i].name[0x3f] = 0;
          m->attach[i].f[0] = desc.attach[i].f[0];
          m->attach[i].f[1] = desc.attach[i].f[1];
          m->attach[i].f[2] = desc.attach[i].f[2];
          m->attach[i].f[3] = desc.attach[i].f[3];
          m->attach[i].f[4] = desc.attach[i].f[4];
          m->attach[i].f[5] = desc.attach[i].f[5];
        }
        d3iot_Finish(m, 1);
      }
      if (desc.nmat > 0 && desc.mats) {
        mem_Free(desc.mats);
        desc.mats = 0;
      }
      if (desc.npoly > 0 && desc.polys) {
        mem_Free(desc.polys);
        desc.polys = 0;
      }
      if (desc.npts > 0 && desc.pts)
        mem_Free(desc.pts);
    }
  }
  return m;
}
/* 0x44df20, radius of the mesh behind an object info (the first argument is not used) */

float d3iot_GetRadius(D3OBJECT *obj, D3SURF *info) {
  if (info && info->mesh)
    return info->mesh->radius;
  return 0.0f;
}
/* unlinked, removed by /OPT:REF: the first user of 512.0f and 0.0015625f (d3_io_t's literals after d3iot_LoadBGF's
   -pi/2, before d3_io_a's data; their first surviving users are f3gmt and he): the part of a 640-pixel wide
   screen the mesh behind info covers at dist (512: the projection's focal length). Its size class (raw 64..144)
   belongs to the /OPT:ICF survivor fit (notes/vc6-data.md, s29) */

float d3iot_ScreenSize(D3SURF *info, float dist) {
  if (!info || dist <= 0)
    return 0;
  return d3iot_GetRadius(0, info) * 512.0f / dist * 0.0015625f;
}
/* 0x44df40, loads an object file (name + ".bgf") and links it into the stock list */

D3BGF *d3io_LoadObjectFile(char *name, char *file) {
  D3BGF *obj = 0;
  char *p;
  void *data;
  int y, z;
  void *keep;
  char path[256];

  p = d3io_StockFile(name, ".bgf");
  if (p) {
    y = 0;
    z = 0;
    data = 0;
    strcpy(path, p);
    d3iot_LoadTexSet(file, (char **)&data, &y, &z);
    if (data == 0)
      d3iot_LoadTexSet(name, (char **)&data, &y, &z);
    keep = data;
    obj = d3iot_LoadBGF(path, file, (char *)data, y, z);
    if (obj != 0) {
      if (keep != 0 && obj->texnames != keep)
        mem_Free(keep);
      obj->Release = d3iot_DeleteStockObject;
#ifndef DCP_TARGET_tl /* the TL's D3BGF has no TransformNormals / Transform (include/d3.h) */
      obj->TransformNormals = d3_TransformNormals;
      obj->Transform = d3_TransformVerts;
#endif
      obj->GetBox = d3_GetBoxVerts;
      obj->GetRadius = d3iot_GetRadius;
    } else {
      if (keep != 0)
        mem_Free(keep);
    }
    if (obj != 0) {
      obj->prev = d3_LstEndStock.prev;
      d3_LstEndStock.prev = obj;
      obj->next = &d3_LstEndStock;
      obj->prev->next = obj;
    }
  }
  return obj;
}
/* 0x44e080, loads an object file and its variants (the name pair for lod -1, 1, 2) */

D3BGF *d3io_LoadObject(char *a, char *b) {
  char x[256];
  char y[256];
  D3BGF *ret;
  D3BGF *t;
  int i;

  d3io_LodName(a, b, 0, y, x);
  t = d3io_FindStock(x);
  if (t == 0 && (t = d3io_FindStock(y), t == 0)) {
    ret = d3io_LoadObjectFile(y, x);
    if (d3io_LodName(a, b, -1, y, x))
      d3io_LoadObjectFile(y, x);
    if (d3io_Lod.mode == 1) {
      for (i = 1; i < 3; i++) {
        if (d3io_LodName(a, b, i, y, x))
          d3io_LoadObjectFile(y, x);
      }
      return ret;
    }
    return ret;
  }
  return t;
}
/* 0x44e190, the same, counting a reference on every object loaded */

D3BGF *d3io_LoadObjectRef(char *a, char *b) {
  char x[256];
  char y[256];
  D3BGF *ret;
  D3BGF *o;
  D3BGF *t;
  int i;

  d3io_LodName(a, b, 0, y, x);
  t = d3io_FindStock(x);
  if (t == 0 && (t = d3io_FindStock(y), t == 0)) {
    ret = d3io_LoadObjectFile(y, x);
    if (ret != 0)
      ret->refs++;
    if (d3io_LodName(a, b, -1, y, x) && (o = d3io_LoadObjectFile(y, x), o != 0))
      o->refs++;
    if (d3io_Lod.mode == 1) {
      for (i = 1; i < 3; i++) {
        if (d3io_LodName(a, b, i, y, x) &&
            (o = d3io_LoadObjectFile(y, x), o != 0))
          o->refs++;
      }
      return ret;
    }
    return ret;
  }
  return t;
}
/* 0x44e2c0, frees a stock object that still has references */

void d3io_ReleaseObject(D3BGF *obj) {
  if (obj != 0 && obj->refs > 0)
    d3iot_DeleteStockObject(obj);
}
/* 0x44e2e0, loads the animation file (name + ".oam") of an object: keys of a path */

D3PATH *d3_LoadObjectAnim(char *file, D3OBJECT *obj, char reload) {
  D3PATH *p = 0;
  char *path;
  void *f;
  int magic;
  D3PATHKEY **keys;
  int i;
  int n;

  if (obj->path != 0)
    d3anim_FreePath(obj);
  path = d3io_StockFile(file, ".oam");
  if ((path != 0 && obj->type == 4) || obj->type == 3) {
    f = vfs_Tfopen(path, "rb", vfs_Root);
    bio_rd_i(f, &magic);
    if (magic == 0x3a610001) {
      p = mem_Alloc(0x44, "d3_io:ObjAnim");
      bio_rd_i(f, &p->nkeys);
      bio_rd_i(f, &p->flags);
      p->flags.c5 = 0;
      keys = &p->keys;
      p->flags.d1 = reload;
      n = bio_rd_array_quick(f, 0x58, (void **)keys);
      if (n != p->nkeys)
        err_Message(
            "d3_LoadObjectAnim: Wrong number of KeyFrames in saved array!");
      (*keys)[p->nkeys - 1].time = (*keys)[p->nkeys - 2].time;
      p->pos.x = obj->pos.x;
      p->pos.y = obj->pos.y;
      p->pos.z = obj->pos.z;
      p->rot.x = obj->rotation.x;
      p->rot.y = obj->rotation.y;
      p->rot.z = obj->rotation.z;
      for (i = 0; i < p->nkeys; i++)
        (*keys)[i].time *= 3;
      if (p->flags.rev) {
        n = p->nkeys - 1;
        p->key = n;
        p->time = p->keys[n].time - 1;
        p->next = d3anim_NextFrame(p->flags, n, 0, n, p->nkeys);
      } else {
        p->next = 1;
        p->key = 0;
        p->time = 0;
      }
    }
    vfs_fclose(f);
  }
  obj->path = p;
  obj->animTime = d3_Time;
  return p;
}
/* 0x44e4a0, loads an animation stream "animations/" + name and links it into the animation list, before its
   end sentinel d3anim_Last */

D3ANIMDATA *d3_LoadAnimStream(char *name, char *file, char unk) {
  char buf[256];
  D3ANIMDATA *a;

  strcpy(buf, d3_AnimDir);
  strcat(buf, name);
  a = d3_FindAnim(file);
  if (a != 0) {
    sprintf(buf, "d3_LoadAnimStream(): animation already in stock: %s", name);
    return a;
  }
  a = d3_LoadBinaryAnimStream(buf, file, unk);
  if (a != 0) {
    a->prev = d3anim_Last.prev;
    d3anim_Last.prev = a;
    a->next = &d3anim_Last;
    a->prev->next = a;
  }
  return a;
}
/* unlinked, removed by /OPT:REF: the first user of "FULLSCREEN" and "DIRECTWINDOW" (the last strings of d3_io_t's
   run; their first surviving user is WinMain): the display mode a text names, 1 a window, 3 full screen, 0 none */

int d3io_ScreenMode(char *s) {
  if (strstr(s, "DIRECTWINDOW") != 0)
    return 1;
  if (strstr(s, "FULLSCREEN") != 0)
    return 3;
  return 0;
}

D3IOLOD d3io_Lod = {2}; /* 0x5fbf78, which stock object LODs are loaded */
char d3_AnimDir[256] = {
    97, 110, 105, 109, 97, 116, 105, 111, 110, 115, 47, 0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0,   0,   0,  0, 0, 0, 0, 0, 0, 0, 0,
    0,  0,   0,   0,   0,  0,   0,   0,   0}; /* 0x5fbf80, "animations/" */
char d3io_StockPath[256] = {0};               /* 0x633a00 */
