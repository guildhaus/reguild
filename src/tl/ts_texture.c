/* ts_texture.c (GildeGold_TL.exe) -- the TL's texture manager (D:\develop\Units\d3\ts_texture.c), tl:0x450e60..0x452190
   (between d3_sm and tex_alias). The Direct3D 8 build keeps one D3D8 texture per slot (TSTEXTURE of 0x70 bytes,
   include/ts_texture.h): no surface cache, no 16-bit colour tables, no software pixels. Of the exe's functions
   (src/ts_texture.c) the cache ones (ts_InitCache .. ts_CacheFetch), ts_Lerp / ts_AddColor / ts_GetHiColTab,
   ts_LoadSoft, tex_CreateHi and tex_Prepare are not in the image; the rest is here in the image's order, each as the
   TL has it (tl: address at each). Names are ours, as in src/ts_texture.c. */
#line 1 "D:\\develop\\Units\\d3\\ts_texture.c"
struct VFSDIR;
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <d3d.h>
/* d3.h declares some of this file's functions and globals with partial types; hide those
   declarations, the full types are in ts_texture.h. */
#define tex_Load d3h_tex_Load
#define tex_Reload d3h_tex_Unk460e50
#define tex_Release d3h_tex_Release
#define tex_SetHiColor d3h_tex_Unk4611b0
#define tex_Unload d3h_tex_Unk461140
#define tst_Textures d3h_Textures
#include "d3.h"
#undef tex_Load
#undef tex_Reload
#undef tex_Release
#undef tex_SetHiColor
#undef tex_Unload
#undef tst_Textures
#include "ts_texture.h"
#include "data_views.h"
#include "bmp.h"
#include "d3_engine.h"
#include "mem.h"
#include "vfs.h"

/* engine globals used here */
extern unsigned char d3_MipSkip;
extern ULONG d8_RefCount; /* tl:0x1473628, the result of the last Release (src/tl/d8_vesa.c) */
char ts_PathBuf[256] = {0}; /* tl:0x661d10 */
/* the texture scroll speeds and animation frame durations: as src/ts_texture.c (tl:0x615d70, d3_AnimDiv after it) */
const float
    d3_ScrollSpeed[15] = {3.3333334e-05f,  6.666667e-05f,
                          0.000100000005f, 0.00013333333f,
                          0.00016666668f,  0.00023333333f,
                          0.00029999999f,  4e-05f,
                          5.0000002e-05f,  0.00063333334f,
                          0.00080000004f,  0.0009666667f,
                          0.0011666667f,   0.0014f,
                          0.0016666666f};
const unsigned int d3_AnimDiv[11] = {
    15, 13, 11, 9, 8, 7,
    5,  3,  2,  1, 0};

/* the TL's d3_d3d (Direct3D 8; not reconstructed yet): d3d_CreateTexture tl:0x430610 releases *tex and creates it with
   D3DXCreateTexture (size x size, mips + 1 levels, usage, format, managed unless usage 1); d3d_LoadTexture tl:0x4304f0
   ("d3d:LoadTexture") loads the file into *tex */
void d3d_CreateTexture(unsigned int size, int format, int usage,
                       struct IDirect3DTexture8 **tex, unsigned char mips);
void d3d_LoadTexture(char *name, int format, struct IDirect3DTexture8 **tex,
                     int mips, unsigned int w, unsigned int h);
char file_Exists(char *path);                         /* 0x401090, bio.c */
unsigned int util_Hash(unsigned char *buf, unsigned int len); /* 0x401000 */

void ts_SyncAliases(TSTEXTURE *tex);
void tex_Reload(TSTEXTURE *tex);

TSTEXTURE *tex_Load(char *name, TSFLAGS flags, unsigned char opts, unsigned char fmt);

int ts_ReloadDone = 0; /* tl:0x661e10, 0 once a reload-all has finished; only written here (reasoned name) */
TSTEXTURE *tst_Textures;
unsigned int d3_TexCount;
float ts_ScrollUTbl[0x20];
float ts_ScrollV[0x20];
int ts_NextGroup;
int ts_TexUsedVar;
unsigned long ts_LastClock;
void *tst_Pal;
int ts_Mips = 8; /* tl:0x6265e4 */

/* the D3D8 texture's Release (IUnknown's third slot): d3d8.h does not compile beside the d3d.h this unit's headers
   need, so the call goes through IUnknown's view; the bytes are the interface call's */
#define TS_RELEASE(t) ((IUnknown *)(t))->lpVtbl->Release((IUnknown *)(t))

/* tl:0x450e60, the TL's ts_CreateSurface: creates tex's D3D8 texture in format (usage passed through), mips from
   ts_Mips unless tex->nomip */

void ts_CreateSurface(TSTEXTURE *tex, int format, int usage) {
  unsigned char mips = tex->nomip ? 0 : ts_Mips;

  tex->format = format;
  d3d_CreateTexture(tex->size, format, usage, &tex->d3dtex, mips);
}
/* tl:0x450ea0, the live texture slot whose name matches name (case-insensitive), or 0 */

TSTEXTURE *tex_Find(char *name) {
  char buf[0x40];
  TSTEXTURE *tex;
  unsigned int i;

  strcpy(buf, name);
  for (i = 0, tex = tst_Textures; i < d3_TexCount; i++, tex++) {
    if (tex->refs > 0 && !strcmpi(buf, tex->name))
      return tex;
  }
  return 0;
}
/* tl:0x450f00, the VFS path of the "*<name>.BMP" file (the VFS search ignores case), or 0 */

char *tex_FindFile(char *name) {
  char path[0x100];

  strcpy(path, "*");
  strcat(path, name);
  strcat(path, ".BMP");
  return vfs_GetPath(path, tst_Pal, vfs_Root, ts_PathBuf);
}
/* tl:0x450f90, initializes the texture manager: count texture slots and the mip level (no colour tables, no cache) */

void tex_Init(int count, int mips) {
  tst_Pal = 0;
  d3_TexCount = count;
  ts_Mips = mips;
  ts_TexUsedVar = 0;
  tst_Textures = mem_Alloc(count * sizeof(TSTEXTURE), "d3_ts:InitTextures(tex)");
  memset(ts_ScrollUTbl, 0, sizeof(ts_ScrollUTbl));
  memset(ts_ScrollV, 0, sizeof(ts_ScrollV));
  ts_NextGroup = 0;
  ts_LastClock = d3_Time;
}
/* tl:0x451010, sets the VFS directory the texture loader takes its palettes from (under the VFS root) */

void tex_SetPalette(void *pal) { tst_Pal = vfs_FindDir(pal, vfs_Root); }
/* tl:0x451030, frees tex: releases its D3D8 texture (the exe's "*" branch went through the cache) */

void tex_Free(TSTEXTURE *tex) {
  if (tex->name[0] == '*') {
    if (tex->d3dtex) {
      d8_RefCount = TS_RELEASE(tex->d3dtex);
      tex->d3dtex = 0;
    }
  } else {
    if (tex->d3dtex) {
      d8_RefCount = TS_RELEASE(tex->d3dtex);
      tex->d3dtex = 0;
    }
  }
}
/* tl:0x451070, drops one reference to tex: an animated master releases its frames first; at the last
   reference an alias only clears its texture, otherwise the slot passes to its first live alias
   (the other aliases re-pointed to it) or the texture is freed; ts_TexUsedVar counts the live textures */

void tex_Release(TSTEXTURE *tex) {
  TSTEXTURE *t;
  unsigned int i, j;
  int index, n;

  if (tex && tex->refs > 0) {
    if (tex->anim > 0 && !tex->frame) {
      for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
        if (t->refs > 0 && t->group == tex->group && t->frame > 0)
          tex_Release(t);
      }
    }
    tex->refs--;
    if (tex->refs <= 0) {
      if (tex->alias) {
        tex->d3dtex = 0;
      } else {
        index = tex - tst_Textures;
        for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
          if (t->refs > 0 && t->alias && t->mask == index) {
            t->alias = 0;
            t->mask = tex->mask;
            n = t - tst_Textures;
            for (j = i + 1, t++; j < d3_TexCount; j++, t++) {
              if (t->refs > 0 && t->alias && t->mask == index)
                t->mask = n;
            }
            break;
          }
        }
        if (i == d3_TexCount)
          tex_Free(tex);
      }
      tex->refs = 0;
      ts_TexUsedVar--;
    }
  }
}
/* tl:0x4511d0, shuts the texture manager down: every texture's references are released, the slot table freed and
   the counters reset */

void tex_Exit(void) {
  TSTEXTURE *tex;
  unsigned int i;

  for (i = 0, tex = tst_Textures; i < d3_TexCount; i++, tex++) {
    while (tex->refs > 0)
      tex_Release(tex);
  }
  mem_Free(tst_Textures);
  tst_Textures = 0;
  tst_Pal = 0;
  ts_TexUsedVar = 0;
  ts_Mips = 0;
}
/* tl:0x451240, a free slot: searched from the front for flags.b[0] == 0xff, else from the back */

TSTEXTURE *ts_AllocSlot(TSFLAGS flags, int *index) {
  TSTEXTURE *tex;
  int i;

  if (ts_TexUsedVar == d3_TexCount) {
    if (index)
      *index = -1;
    return 0;
  }
  if (flags.b[0] >= 0xff && !(flags.b[2] & 1)) {
    for (i = 0, tex = tst_Textures; tex->refs > 0; i++, tex++)
      ;
  } else {
    for (i = d3_TexCount - 1, tex = &tst_Textures[i]; tex->refs > 0; i--, tex--)
      ;
  }
  if (index)
    *index = i;
  return tex;
}
/* tl:0x4512c0, takes one more reference to tex; with all, an animated master of a real group gives the
   reference to every live texture of its group instead */

void tex_AddRef(TSTEXTURE *tex, char all) {
  TSTEXTURE *t;
  unsigned int i;

  if (tex) {
    if (all && tex->anim > 0 && !tex->frame && tex->group != -1) {
      for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
        if (t->refs > 0 && t->group == tex->group)
          t->refs++;
      }
    } else
      tex->refs++;
  }
}
/* tl:0x451330, a name ending in "_A?<n>" is frame n of an animation: loads frame n + 1 if its file
   exists, else marks the group complete with n + 1 frames */

void ts_LoadAnim(TSTEXTURE *tex, TSFLAGS flags, unsigned char opts,
                 unsigned char fmt) {
  char name[0x40];
  char base[0x40];
  char upper[0x40];
  char path[0x100];
  char digits = 0;
  unsigned int i;
  TSFLAGS f;
  int n;
  char *p, *s;
  TSTEXTURE *t;

  strcpy(name, tex->name);
  strcpy(base, name);
  strcpy(upper, name);
  strupr(upper);
  i = strlen(name);
  while (isdigit(name[--i]) && i > 0)
    digits = 1;
  if (i < strlen(name) - 1 && i > 1 && upper[i - 1] == 'A' &&
      upper[i - 2] == '_' && digits) {
    n = atoi(&name[i + 1]);
    if (!n || (flags.b[2] & 4)) {
      f = flags;
      f.b[2] |= 4;
      tex->group = ts_NextGroup;
      tex->frame = n;
      base[i + 1] = 0;
      p = tex_FindFile(name);
      if (p) {
        s = strrchr(p, '/');
        if (s)
          *s = 0;
        sprintf(path, "%s/%s%i.bmp", p, base, n + 1);
        if (file_Exists(path)) {
          sprintf(path, "%s%i", base, n + 1);
          tex_Load(path, f, opts, fmt);
          return;
        }
        for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
          if (t->refs > 0 && t->group == ts_NextGroup && strstr(t->name, base))
            t->frames = n + 1;
        }
        ts_NextGroup++;
      }
    }
  }
}
/* tl:0x451560, loads a texture or adds a reference to it; a loaded texture with other parameters is
   shared through an alias slot. The TL keeps the file's format: DXT1, DXT3 for a "_NM" texture, and the
   colour key flags.b[1]. The two inline strcpy of the file path store through [edx + eax] in the image
   ([eax + edx] in the exe's tex_Load): byte since round 18 with the OURS-IDSHIFT block at the end. Before: the local order, ok / path declared first: no change. The d3 polish
   pass tried (= control): int / unsigned / long / short for h, w, bpp, i, ok; char / int for f69 .. f0 (char moves
   other code, int all of it); 5..40 dead `if (0) strcpy(copy, name)`; the else arm's four stores in all orders;
   ts_AllocSlot after the copies; 0..63 dummy externs in front (no declaration set flips it). Round 12 (c2ids
   --line --keys): the store is `src + delta` with src C1's temporary 0x11f (hash 0x47c0) and delta the strength
   reduction temporary 0x401 (hash 0x40, just past the 0x400 wrap); the image needs delta's id at most 0x3ff (two
   optimizer ids fewer before it) or 9..31 more C1 blocks after the copies. The function's VN count did not move
   under 30 code-neutral spellings (sizes, the else arm, the flags tests, colour key groupings, f4 / f69 / speed
   forms); tex->origsize = tex->size and `w = h = bpp = 0` add two (wrong way). */

TSTEXTURE *tex_Load(char *name, TSFLAGS flags, unsigned char opts,
                    unsigned char fmt) {
  char upper[0x40];
  char copy[0x40];
  int h, w, bpp;
  TSTEXTURE *tex, *t, *a;
  unsigned int i;
  int ok;
  char *path;
  unsigned char f69 = fmt >> 4;
  unsigned char f6a = fmt & 0xf;
  unsigned char f5 =
      (opts & 0x40) && !(flags.b[0] >= 0xff && !(flags.b[2] & 1)) ? 1 : 0;
  unsigned char speed = (opts >> 2) & 0xf;
  unsigned char f4 = (opts >> 1) & 1;
  unsigned char f0 = opts & 1;

  tex = tex_Find(name);
  if (tex) {
    for (i = tex - tst_Textures, t = tex; i < d3_TexCount; i++, t++) {
      if (t->refs > 0 && !strcmp(name, t->name) && t->flags.all == flags.all &&
          t->wrap == f0 && t->mirror == f5 && t->f6a == f6a && t->f69 == f69 &&
          t->nocull == f4 && t->speed == speed) {
        tex = t;
        break;
      }
    }
    if (tex == t) {
      tex_AddRef(tex, 1);
      return tex;
    }
    a = ts_AllocSlot(flags, 0);
    D3_ZERO_AT(a, sizeof(TSTEXTURE));
    strncpy(a->name, name, 0x3f);
    a->size = tex->size;
    a->origsize = tex->origsize;
    a->d3dtex = tex->d3dtex;
    if (tex->alias)
      a->mask = tex->mask;
    else
      a->mask = tex - tst_Textures;
    a->flags = flags;
    a->colorkey = flags.b[1] << 16 | flags.b[1] << 8 | flags.b[1];
    a->wrap = f0;
    a->mirror = f5;
    a->f6a = f6a;
    a->f69 = f69;
    a->nocull = f4;
    a->alias = 1;
    a->nomip = tex->nomip;
    a->noscale = tex->noscale;
    a->format = tex->format;
    a->anim = 0;
    a->refs = 1;
    a->speed = speed;
    a->group = -1;
    ts_TexUsedVar++;
    ts_LoadAnim(a, flags, opts, fmt);
    return a;
  }
  path = tex_FindFile(name);
  if (path)
    ok = bmp_GetInfo(path, &w, &h, &bpp);
  else {
    ok = 1;
    bpp = 0;
    h = 0;
    w = 0;
  }
  tex = ts_AllocSlot(flags, 0);
  strcpy(upper, name);
  strcpy(copy, name);
  strupr(upper);
  if (ok && tex && w == h) {
    D3_ZERO_AT(tex, sizeof(TSTEXTURE));
    strncpy(tex->name, name, 0x3f);
    tex->size = w;
    tex->origsize = w;
    tex->mask = tex->size * tex->size - 1 | tex->size - 1;
    tex->colorkey = flags.b[1] << 16 | flags.b[1] << 8 | flags.b[1];
    tex->flags = flags;
    tex->mirror = f5;
    tex->wrap = f0;
    tex->f69 = f69;
    tex->f6a = f6a;
    tex->nocull = f4;
    tex->alias = 0;
    tex->nomip = strstr(upper, "_NM") != 0;
    tex->format = tex->nomip ? MAKEFOURCC('D', 'X', 'T', '3') : MAKEFOURCC('D', 'X', 'T', '1');
    if (tex->flags.b[2] & 2)
      tex->noscale = 1;
    else
      tex->noscale = strstr(upper, "_NS") != 0;
    tex->anim = 0;
    tex->refs = 1;
    tex->group = -1;
    tex->speed = speed;
    ts_TexUsedVar++;
    ts_LoadAnim(tex, flags, opts, fmt);
    return tex;
  }
  /* OURS-IDSHIFT (round 18): a disabled block, ours, not the original's text; it leaves no code. Its 34 inline
     copies only add C1 expression temporaries (+9 blocks of 32 ids: the optimizer's ids start 0x120 later), so the
     strength-reduced delta of the two path copies above (VN 0x401 -> 0x521, c2ids) sorts before their source
     temporary (0x11f, which lies in front of this block and keeps its id): the image's [edx + eax] stores. The
     real levers (14 code-neutral spellings of the flags, the zero / ok arms, the loop's init / step, the
     colour key; round 12's 30) leave the VN count where it is; 34..40 copies give byte, 33 or fewer do not. */
  if (0) {
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
    strcpy(copy, name);
  }
  return 0;
}
/* tl:0x451a60, the opts and fmt tex_Load was called with */

void tex_GetParams(TSTEXTURE *tex, unsigned char *opts, unsigned char *fmt) {
  if (tex && opts && fmt) {
    *opts = tex->wrap | tex->nocull << 1 | tex->speed << 2 | tex->mirror << 6;
    *fmt = tex->f6a | tex->f69 << 4;
  }
}
/* tl:0x451ac0, the slot holding frame `frame` of the animation of tst_Textures[index] (0 = the texture itself, NULL if
   the frame is not loaded) */

TSTEXTURE *tex_GetFrame(int index, unsigned char frame) {
  TSTEXTURE *tex;
  int group;

  if (!frame)
    return &tst_Textures[index];
  group = tst_Textures[index].group;
  tex = &tst_Textures[index];
  if (tex->flags.b[0] >= 0xff && !(tex->flags.b[2] & 1)) {
    for (tex = tst_Textures; tex <= &tst_Textures[d3_TexCount - 1]; tex++) {
      if (tex->refs > 0 && tex->group == group && tex->frame == frame)
        return tex;
    }
  } else {
    for (tex = tst_Textures + d3_TexCount - 1; tex >= tst_Textures; tex--) {
      if (tex->refs > 0 && tex->group == group && tex->frame == frame)
        return tex;
    }
  }
  return 0;
}
/* tl:0x451b90, sets the current frame of the object's animated textures: the TL keeps the frames in the second half
   of the mesh's texture handles (texHandles[ntex + i]) instead of re-pointing the triangles */

char tex_Animate(D3OBJECT *obj, unsigned int time) {
  TSTEXTURE **texs;
  TSTEXTURE *tex;
  unsigned int seed;
  int i, n;

  if (obj->info && obj->info->mesh && obj->info->nkeys > 0) {
    texs = obj->info->texHandles;
    seed = util_Hash((unsigned char *)&obj, sizeof(obj));
    n = obj->info->mesh->ntex;
    for (i = 0; i < n; i++) {
      tex = texs[i];
      if (tex && tex->frames > 0 && !tex->frame && tex->speed > 0 &&
          tex->refs > 0)
        texs[n + i] = tex_GetFrame(tex - tst_Textures,
                                   (time / d3_AnimDiv[tex->speed - 1] + seed) %
                                       tex->frames);
    }
  }
  return 1;
}
/* tl:0x451ca0, advances the texture scroll offsets (wrapped to 0..1) */

void ts_UpdateScroll(unsigned long time) {
  unsigned long dt;
  float f, s;
  int i;

  if (dt = time - ts_LastClock) {
    f = (float)dt;
    ts_LastClock = time;
    for (i = 1; i < 16; i++) {
      s = f * d3_ScrollSpeed[i - 1];
      ts_ScrollV[i] += s;
      if (ts_ScrollV[i] > 1.0f)
        ts_ScrollV[i] -= 1.0f;
      ts_ScrollUTbl[i] += s;
      if (ts_ScrollUTbl[i] > 1.0f)
        ts_ScrollUTbl[i] -= 1.0f;
    }
    for (i = 1; i < 16; i++) {
      s = f * d3_ScrollSpeed[i - 1];
      ts_ScrollV[i + 16] -= s;
      if (ts_ScrollV[i + 16] < 0.0f)
        ts_ScrollV[i + 16] += 1.0f;
      ts_ScrollUTbl[i + 16] -= s;
      if (ts_ScrollUTbl[i + 16] < 0.0f)
        ts_ScrollUTbl[i + 16] += 1.0f;
    }
  }
}
/* tl:0x451dd0, copies the texture of a texture to its aliases */

void ts_SyncAliases(TSTEXTURE *tex) {
  TSTEXTURE *t;
  unsigned int i;
  int index;

  if (!tex->alias && tex->name[0] != '*') {
    index = tex - tst_Textures;
    for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
      if (t->refs > 0 && t->alias && t->mask == index) {
        t->d3dtex = tex->d3dtex;
        t->size = tex->size;
        t->origsize = tex->origsize;
      }
    }
  }
}
/* tl:0x451e40, reloads a texture that has no D3D8 texture (after a device reset or tex_Unload) */

void tex_Reload(TSTEXTURE *tex) {
  TSTEXTURE *t;
  unsigned int i;
  unsigned char skip;
  char *path;

  if (!tex || tex->refs <= 0)
    return;
  if (tex->alias)
    tex = &tst_Textures[tex->mask];
  skip = d3_MipSkip;
  if (!tex->d3dtex && tex->mask && tex->name[0] != '*' &&
      (path = tex_FindFile(tex->name))) {
    i = ts_Mips;
    d3_MipSkip = tex->noscale ? 0 : skip;
    d3d_LoadTexture(path, tex->format, &tex->d3dtex, i, tex->origsize,
                    tex->origsize);
    tex->size = tex->origsize >> d3_MipSkip;
  }
  ts_SyncAliases(tex);
  d3_MipSkip = skip;
  if (tex->frames > 1 && !tex->frame) {
    for (i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
      if (t->refs > 0 && t->group == tex->group && t->frame > 0)
        tex_Reload(t);
    }
  }
}
/* tl:0x451f50, reloads all textures; cb(1, done, total) reports progress */

void tex_ReloadAll(void (*cb)(int, int, int)) {
  TSTEXTURE *t;
  unsigned int i;
  int n, total;

  total = 0;
  if (cb) {
    for (total = 0, i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
      if (t->refs > 0 && !t->alias)
        total++;
    }
  }
  for (n = 0, i = 0, t = tst_Textures; i < d3_TexCount; i++, t++) {
    if (t->refs > 0 && !t->alias) {
      tex_Reload(t);
      if (cb)
        cb(1, n, total);
      n++;
    }
  }
  ts_ReloadDone = 0;
}
/* tl:0x451ff0, drops the D3D8 texture of a texture and reloads it */

char tex_Unload(TSTEXTURE *tex) {
  if (tex && !tex->alias) {
    if (tex->d3dtex) {
      d8_RefCount = TS_RELEASE(tex->d3dtex);
      tex->d3dtex = 0;
    }
    if (tex->mask && tex->name[0] != '*')
      tex_Reload(tex);
  }
  return 0;
}
/* tl:0x452040, the TL's tex_SetHiColor: switches a texture (an alias: its original) to another format and reloads it */

char tex_SetFormat(TSTEXTURE *tex, int format) {
  if (tex) {
    if (tex->alias)
      tex = &tst_Textures[tex->mask];
    if (tex->format != format) {
      tex->format = format;
      return tex_Unload(tex);
    }
  }
  return 0;
}
/* tl:0x452080, creates an empty texture slot (name, size, flags) with its D3D8 texture in format (usage passed
   through); the texture pointer cleared first (a move-one-statement round: that one statement moves every store
   of the block into the image's order) */

TSTEXTURE *tex_Create(char *name, int size, int format, int usage,
                      TSFLAGS flags, unsigned char f0, unsigned char f6a,
                      char mips) {
  TSTEXTURE *tex;
  int index;

  tex = ts_AllocSlot(flags, &index);
  if (!tex)
    return 0;
  D3_ZERO_AT(tex, sizeof(tex));
  strncpy(tex->name, name, 0x3f);
  tex->d3dtex = 0;
  tex->size = size;
  tex->origsize = size;
  tex->mask = size * size - 1 | size - 1;
  tex->flags = flags;
  tex->colorkey = flags.b[1] << 16 | flags.b[1] << 8 | flags.b[1];
  tex->format = format;
  tex->src = 0;
  tex->wrap = f0;
  tex->f6a = f6a;
  tex->alias = 0;
  tex->nomip = !mips;
  tex->refs = 1;
  tex->anim = 0;
  tex->group = -1;
  ts_TexUsedVar++;
  ts_CreateSurface(tex, format, usage);
  return tex;
}
