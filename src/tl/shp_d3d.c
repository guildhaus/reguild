/* shp_d3d.c (GildeGold_TL.exe) -- the TL's Direct3D 8 shapes, tl:0x469560..0x46be40 (between shp and ai); the
   second of the TL's two shape objects (src/tl/shp.c holds the first, the exe's shp functions it keeps). The name is
   ours; the object takes shp_asm's place after shp in the link (the TL has no shp_asm), and with surf out of the
   link the Rich header's 154 game objects stay (notes/build-reasons.md, Target tl, units). The Direct3D 8 build
   keeps a shape as textures: d2_LoadBank turns a shape file's bank (D2FILEBANK, include/shp.h) into a bank of D2SHPs
   whose pixels lie in textures (several small shapes share an atlas, a big one is cut into tiles), and a shape is
   drawn as textured quads, queued in d2_Quads and drawn in batches of one texture from d2_ShapeVB (d2_FlushQuads).
   Why a second object (round 34): d2_LoadBank compiles to the image only with d2_GetFileShape (tl:0x469320, shp)
   unknown to it (its f->n reload after each call, tl:0x469de6, and no value in edx across the calls: 2042 -> 174
   differing bytes), while d2_PlanTiles above it must stay known; the boundary lies between tl:0x469320 and
   tl:0x469560, and the data say where: each of shp's data blocks holds the exe's shp data first and the Direct3D
   shape data behind it (.data from d2_ShapeFormat tl:0x628108 with the literals "shape_u_coords" .. "plyshpbank",
   zero-initialised data from d2_QuadCount tl:0x71b924), so this object starts after d2_FreeAnim, the last of the
   exe's shp functions in the exe's order. */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#include <d3d8.h>
#include <d3dx8.h>
#include "d2_types.h"
#include "d8_vesa.h"
#include "err.h"
#include "mem.h"
#include "tb.h"

/* the TL's textured quads (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1, 0x1c bytes a vertex) */
typedef struct D2VERTEX {
  float x, y, z, rhw;
  DWORD color;
  float u, v;
} D2VERTEX;

/* d3.h (through shp.h) declares it with the exe's parameters */
#define d3_SetBlendState d3_SetBlendState_exe
#include "shp.h"
#undef d3_SetBlendState
#include "shp_bank.h"
#include "d3.h"
#include "d3_interface.h"

typedef struct D2SHPCOORD { /* where a part of a shape lies in a texture (12 bytes, "shape_u_coords") */
  float u, v;               /* 0x00, the part's top left corner in the texture, 0..1 */
  D2SURF *surf;             /* 0x08 */
} D2SHPCOORD;

typedef struct D2QUAD { /* a queued quad: two triangles and their texture (0xac bytes) */
  D2VERTEX v[6];
  LPDIRECT3DTEXTURE8 tex; /* 0xa8 */
} D2QUAD;

/* surface.c's (src/tl/surface.c) and d3_scene's (src/tl/d3_scene.c) */
D2SURF *d2_MakeSurface(D2SURF *desc, int flags);
int d2_FreeSurface(D2SURF *s);
int d2_LockSurface(D2SURF *s);
int d2_UnlockSurface(D2SURF *s);
int d2_UpdateSurfaceMem(D2SURF *s);
void d2_BlitPart(int sx, int sy, int w, int h, D2SURF *src, int x, int y, D2SURF *dst);
void d2_GetPixelColour(int x, int y, D2SURF *surf, unsigned char *rgb);
int d2_PutPixelRGB(int x, int y, unsigned char r, unsigned char g, unsigned char b, D2SURF *surf);
int d2_NextPow2(int v);
void d3_SetBlendState(unsigned char alpha, unsigned char flags, DWORD col, unsigned char colorkey,
                      unsigned char twosided);

D2QUAD *d2_QueueQuad(int x, int y, int w, int h, LPDIRECT3DTEXTURE8 tex, RECT *src);
D2QUAD *d2_QueueAtlasQuad(float u, float v, int w, int h, D2SURF *surf, int x, int y);

/* .data tl:0x628108, after shp's */
int d2_ShapeFormat = D3DFMT_A1R5G5B5;      /* tl:0x628108, the format of the shapes' textures */
int d2_ShapeDXT5 = 1;                      /* tl:0x62810c, 1: compress them to DXT5 */
int d2_ShapeMaxTile = 0x400;               /* tl:0x628110, the largest texture of a shape */

/* zero-initialised data tl:0x71b924, after shp's */
int d2_QuadCount = 0;       /* tl:0x71b924, the quads in d2_Quads */
int d2_QuadZ = 0;           /* tl:0x71b928, the quads drawn this frame: each lies a little in front of the last */
int d2_NumSurfs = 0;        /* tl:0x71b92c, the shapes' textures */
int d2_TexMem = 0;          /* tl:0x71b930, their memory (D2SURF.memSize) */
LPDIRECT3DVERTEXBUFFER8 d2_ShapeVB = 0; /* tl:0x71b934 */
int d2_ShapesBegun = 0;     /* tl:0x71b938, 1 while d2_ShapeVB is the stream source */

/* common tl:0xfb62e0: the image has d2_Anims first in front of shp's commons (d2_wMaskBitHigh tl:0xfb66a0 ..), and
   the exe's shp group orders the two the other way round (0xf8a11c / 0xf8a520): in the TL it is this object's
   common (round 38, notes/tl-layout-deferred.md); d2_DrawAnim reads it */
D2ANIM d2_Anims[0x30];

/* shp's (src/tl/shp.c) */
D2FILESHP *d2_GetFileShape(D2FILEBANK *bank, int i);
extern D2QUAD d2_Quads[0x400];
extern D2COLKEY d2_Mode5Colour;

/* tl:0x469560, plans the textures for n parts of w x h: about sqrt(n) parts a row in a power of two (at most
   d2_ShapeMaxTile; halved while it would stay three quarters empty and split is set), as many such textures as
   the parts fill and, for the rest (split), the plan of a smaller texture behind them; sizes gets each texture's
   size, *count their number. Always 1 */
/* The smaller plan's copy (tl:0x4696cb): the image reads n once behind the recursive call (`mov eax, [n]`), copies
   it to the rep count (`mov ecx, eax`, tl:0x4696da) and adds it to k ABOVE the rep movsd (`add ebp, eax`,
   tl:0x4696e3), so the memcpy's store did not kill n although n's address went to the call. With the build's
   options the store kills it (`add ebp, [n]` behind the rep movsd; 14 bytes), and no form of the two statements
   gave the image (rounds 4, 12 and 70: a count local, a destination pointer taken first, k += n first, the
   copy in the condition: 3 to 19 instructions; with the destination pointer taken first the allocator probe
   `C2AVAILQ=8:2`, n without ecx, gave the image). OURS-FIT (round 70): `#pragma optimize("a", on)` for this one
   function (assume no aliasing; "w" gives the same code) is the only form found that gives the image; the image
   proves the missing kill, not the pragma. The functions behind it fall with "w" left on (d2_DecodeShape32 ..
   d2_DrawTexNow, 9 of them), so it is not the object's option. */
#pragma optimize("a", on)
int d2_PlanTiles(int n, int w, int h, int *count, int *sizes, int split) {
  int big, k, area, i, p, nx, ny, per, rest;
  unsigned int t;
  int more[8];

  if (w > h)
    big = w;
  else
    big = h;
  if (n > 1)
    k = (int)(sqrt((double)n) + 1.0);
  else
    k = n;
  area = k * big;
  t = area;
  for (i = 0; i < 0x18 && t > 0; i++)
    t >>= 1;
  i--;
  if (i < 1)
    i = 1;
  p = 1 << i;
  if (p < area)
    p += p;
  if (d2_ShapeMaxTile < p)
    p = d2_ShapeMaxTile;
  if ((float)area / p < 0.9f && p > 0x40 && split != 0 && p / 2 > w && p / 2 > h)
    p >>= 1;
  nx = p / w;
  nx = (int)(1.0f > nx + 0.5f ? 1.0f : nx + 0.5f);
  ny = p / h;
  ny = (int)(1.0f > ny + 0.5f ? 1.0f : ny + 0.5f);
  per = ny * nx;
  rest = n % per;
  k = n / per < 1 ? 1 : n / per;
  for (i = 0; i < k; i++)
    sizes[i] = p;
  if (k >= 1 && rest != 0 && n > per && split != 0) {
    d2_PlanTiles(rest, w, h, &n, more, 0);
    if (n > 0) {
      memcpy(&sizes[k], more, n * 4);
      k += n;
    }
  }
  *count = k;
  return 1;
}
#pragma optimize("", on)

/* tl:0x469700, writes a 24 bit run-length shape of a shape file into a locked 32 bit (A8R8G8B8) surface at
   (x, y): the gaps transparent, the pixels opaque (the last pixel of a run half, and the first of a run of four or
   more: tl:0x4697ca jb), each colour channel scaled by 1.25 and clamped to 16..255. The gap loop compares signed
   (tl:0x46977d jle, the count an int), the four-or-more test unsigned (r->n) */
int d2_DecodeShape32(int x, int y, D2FILESHP *s, D2SURF *surf) {
  unsigned char line[0x1200];
  int *runs;
  D2RUN *r;
  int row, run, i, n;
  unsigned char *p, *q;
  DWORD *dst;

  if (s->nruns != -1) {
    runs = (int *)((char *)s + 0x32);
    r = (D2RUN *)((char *)s + 0x36);
    for (row = 0; row < s->h; row++) {
      dst = (DWORD *)surf->bits + (row + y) * surf->pitch + x;
      for (run = 0; run < *runs; run++) {
        for (i = 0; i < (int)(r->skip / 3); i++) {
          ((unsigned char *)dst)[i * 4 + 3] = 0;
          line[i * 4 + 2] = 0;
          line[i * 4 + 1] = 0;
          line[i * 4] = 0;
        }
        dst += r->skip / 3;
        n = r->n;
        p = (unsigned char *)(r + 1);
        for (i = 0; i < n; i++) {
          if (r->n >= 4 && i == 0 || i == n - 1)
            line[i * 4 + 3] = 0xc0;
          else
            line[i * 4 + 3] = 0xff;
          q = p + i * 3;
          line[i * 4 + 2] = (unsigned char)max(min(255.0, q[0] * 1.25), 16.0);
          line[i * 4 + 1] = (unsigned char)max(min(255.0, q[1] * 1.25), 16.0);
          line[i * 4] = (unsigned char)max(min(255.0, q[2] * 1.25), 16.0);
        }
        memcpy(dst, line, n * 4);
        dst += r->n;
        r = (D2RUN *)((char *)r + r->n * 3 + 8);
      }
      runs = (int *)r;
      r = (D2RUN *)((char *)r + 4);
    }
  }
  return 1;
}

/* tl:0x469980, writes a 24 bit shape of a shape file into a locked 16 bit (A1R5G5B5) surface at (x, y): the gaps
   transparent, every pixel opaque (black as 0x0421); a shape of plain rows (nruns -1) keeps its black pixels
   transparent. Both run loops compare signed (tl:0x4699f8 jle / tl:0x469a26 jle: the counts as ints); the pixel
   pointer is computed from i per pixel (tl:0x469a28 lea eax, [ebp + 0xa]) */
int d2_DecodeShape16(int x, int y, D2FILESHP *s, D2SURF *surf) {
  unsigned short line[0x480];
  int *runs;
  D2RUN *r;
  int row, run, i, rows, w;
  unsigned char *p;
  unsigned short *dst;

  if (s->nruns != -1) {
    r = (D2RUN *)((char *)s + 0x36);
    runs = (int *)((char *)s + 0x32);
    for (row = 0; row < s->h; row++) {
      dst = surf->bits + (row + y) * surf->pitch + x;
      for (run = 0; run < *runs; run++) {
        for (i = 0; i < (int)(r->skip / 3); i++)
          *dst = 0;
        dst += r->skip / 3;
        for (i = 0; i < (int)r->n; i++) {
          p = (unsigned char *)(r + 1) + i * 3;
          p[0] >>= 3;
          p[1] >>= 3;
          p[2] >>= 3;
          line[i] = (p[0] << 5 | p[1]) << 5 | p[2];
          if (line[i] == 0)
            line[i] = 0x421;
          line[i] |= 0x8000;
        }
        memcpy(dst, line, r->n * 2);
        dst += r->n;
        r = (D2RUN *)((char *)r + r->n * 3 + 8);
      }
      runs = (int *)r;
      r = (D2RUN *)((char *)r + 4);
    }
    return 1;
  }
  rows = s->h;
  w = s->w;
  dst = surf->bits + y * surf->pitch + x;
  p = (unsigned char *)s + 0x32;
  for (; rows > 0; rows--) {
    for (i = w; i > 0; i--) {
      if (p[0] != 0 || p[1] != 0) {
        p[0] >>= 3;
        p[1] >>= 3;
        p[2] >>= 3;
        *dst = (p[0] << 5 | p[1]) << 5 | p[2];
        if (*dst == 0)
          *dst = 0x421;
        *dst |= 0x8000;
      }
      dst++;
      p += 3;
    }
    dst += surf->pitch - w;
  }
  return 1;
}

/* tl:0x469bc0, a new shape of ntex textures and ncoords parts */
D2SHP *d2_NewShape(int ntex, int ncoords) {
  D2SHP *s;

  s = mem_Alloc(sizeof(D2SHP), "shape");
  s->ntex = ntex;
  s->tex = mem_Alloc(ntex * 4, "shape_surf");
  s->ncoords = ncoords;
  s->coords = mem_Alloc(ncoords * sizeof(D2SHPCOORD), "shape_u_coords");
  return s;
}

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d2_NewShape and d2_BankAddShape) are ours, the
   minimum that has the fitted key (384, 27): 54 stores through p, 27 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_shp_d3d_1(int *p, int a) {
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
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  p[30] = a;
  p[31] = a;
  p[32] = a;
  p[33] = a;
  p[34] = a;
  p[35] = a;
  p[36] = a;
  p[37] = a;
  p[38] = a;
  p[39] = a;
  p[40] = a;
  p[41] = a;
  p[42] = a;
  p[43] = a;
  p[44] = a;
  p[45] = a;
  p[46] = a;
  p[47] = a;
  p[48] = a;
  p[49] = a;
  p[50] = a;
  p[51] = a;
  p[52] = a;
  p[53] = a;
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
  gm_GoodBld[12] = a;
  gm_GoodBld[13] = a;
  gm_GoodBld[14] = a;
  gm_GoodBld[15] = a;
  gm_GoodBld[16] = a;
  gm_GoodBld[17] = a;
  gm_GoodBld[18] = a;
  gm_GoodBld[19] = a;
  gm_GoodBld[20] = a;
  gm_GoodBld[21] = a;
  gm_GoodBld[22] = a;
  gm_GoodBld[23] = a;
  gm_GoodBld[24] = a;
  gm_GoodBld[25] = a;
  gm_GoodBld[26] = a;
}
/* tl:0x469c10, appends a shape to a bank; its textures count one more shape */
void d2_BankAddShape(D2SHP *s, D2BANK *bank) {
  int i;

  bank->frames[bank->n] = s;
  for (i = 0; i < s->ntex; i++)
    s->tex[i]->refs++;
  bank->n++;
}

/* tl:0x469c50, frees a shape and the textures no other shape uses (bank: unused) */
void d2_FreeShape(D2SHP *s, D2BANK *bank) {
  int i;

  for (i = 0; i < s->ntex; i++) {
    s->tex[i]->refs--;
    if (s->tex[i]->refs <= 0) {
      d2_TexMem -= s->tex[i]->memSize;
      d2_FreeSurface(s->tex[i]);
      d2_NumSurfs--;
    }
  }
  mem_Free(s->coords);
  s->coords = 0;
  mem_Free(s->tex);
  s->tex = 0;
  mem_Free(s);
}

/* tl:0x469ce0, the bank of a shape file's bank (f): shapes of about one size that fit share atlases (each
   texture holds a grid of bank-sized cells, compressed to DXT5 when the bank has alpha); a bank of big or mixed
   shapes gets each shape its own tiles (a texture of a power of two per tile, several tiles a texture when they
   are small). The size tests set the flag too, and the tile branch runs under `if (j != 0)`: the image lays the
   tile branch first and jumps to the atlas branch (tl:0x469e4a je); a tile copy runs under `if (n != cnt)`, the
   whole-tile copy in the else (tl:0x46a098 je to tl:0x46a192). Draft (at the image's size; round 34, with
   d2_GetFileShape in another object: 2042 -> 174 differing bytes, f / b / the 0 in the image's esi / ebp / edi;
   maxw = -1 among the other three min / max inits: 174 -> 95, maxw in ebx through the loop and stored behind it,
   tl:0x469dee, VC6 still hoists the -1 above the size test, tl:0x469d65 `or ebx, -1`). b->n = 0 after b->kind (the
   field order; tl:0x469d0f stores it behind f->pad09's load): 95 -> 88. sizes holds 32 tile sizes
   (round 47): the image's frame is 0x238 with desc and sizes at our offsets (tl:0x469fc8 lea [esp + 0x6c],
   tl:0x469f19 lea [esp + 0xc8]) and name directly behind 32 dwords (tl:0x46a49e lea [esp + 0x14c]; sizes[33]
   gave 0x150 and the frame 0x23c): 88 -> 78.
   The variables (round 74, 78 -> byte), read from the image's frame map (which of ours went to which of its
   slots, by esp depth; offsets below at the body's depth) and replayed with VC6's packer and density sort:
   - j is the flag (the shapes differ too much in size, or the bank is too big for atlases) AND the inner loops'
     counter of both branches (the tiles, the coords check, the atlas cells): one symbol in the image, whose slot
     [esp + 0x18] holds the flag (tl:0x469cf3, tl:0x469e20) and the counter (tl:0x46a009, tl:0x46a357);
   - i counts the min / max loop and both branches' outer loops (shapes; atlases): the image's [esp + 0x1c]
     shares it with maxh (tl:0x469d9d, tl:0x469e55, tl:0x46a2d2); the min / max loop on i is also what numbers
     the temporary s + 0x30 as the image's (its load key orders tl:0x46a1c6 [edx + eax + 4]);
   - the decoded shape (tile branch) and the atlas (atlas branch) are one pointer, atlas ([esp + 0x20]);
   - per, cells, x and y are declared in each branch: the image keeps the branches' copies apart (per / cells /
     y of the tile branch at [esp + 0x44] / [esp + 0x34] / [esp + 0x30], of the atlas branch at [esp + 0x34] /
     [esp + 0x48] / [esp + 0x44]);
   - the ratio test as if / else if: its two flag stores are counted before the late merge leaves one
     (tl:0x469e20), which puts j's slot ahead of i's and atlas' at equal density, as in the image;
   - `j = 0;` in front of `first = k;`: the image stores the counter first (tl:0x46a357; `for (j = 0; ..)` behind
     first stores it after). The image proves the order; the spelling is ours.
   The min / max loop's f->n reload: d2_GetFileShape's note (src/tl/shp.c). */
D2BANK *d2_LoadBank(D2FILEBANK *f) {
  D2BANK *b;
  D2FILESHP *fs;
  D2SHP *s;
  D2SURF desc;
  D2SURF *t, *atlas;
  RECT src, dst;
  int minw, minh, maxw, maxh;
  int i, j, k, m, n, nt, tile, nx, ny, cnt, pos, first, size;
  int sizes[32];
  char name[256];

  j = 0;
  b = mem_Alloc(sizeof(D2BANK), "plyshpbank");
  b->kind = (unsigned char)f->pad09;
  b->n = 0;
  b->w = f->w;
  b->h = f->h;
  b->loop = f->pad42;
  b->npal = f->npal;
  b->frames = mem_Alloc(f->n * 4, "plyshpshapes");
  if (b->kind == 2)
    b->alpha = 0;
  else
    b->alpha = 1;
  if (f->n > 1 && (f->w >= 0x80 || f->h >= 0x80)) {
    minw = 0x800;
    maxw = -1;
    minh = 0x800;
    maxh = -1;
    for (i = 0; i < f->n; i++) {
      fs = d2_GetFileShape(f, i);
      if (fs->w > maxw)
        maxw = fs->w;
      else if (fs->w < minw)
        minw = fs->w;
      if (fs->h > maxh)
        maxh = fs->h;
      else if (fs->h < minh)
        minh = fs->h;
    }
    if ((float)maxw / minw > 2.0f)
      j = 1;
    else if ((float)maxh / minh > 2.0f)
      j = 1;
  }
  if ((int)b->w > d2_ShapeMaxTile || b->w > 0x200)
    j = 1;
  if (j != 0) {
    int per, cells, x, y;

    for (i = 0; i < f->n; i++) {
      fs = d2_GetFileShape(f, i);
      tile = d2_NextPow2(fs->w < fs->h ? fs->w : fs->h);
      if (tile >= d2_ShapeMaxTile)
        tile = d2_ShapeMaxTile;
      if (tile < 0x40)
        tile = 0x40;
      nx = (int)(fs->w / (float)tile + 0.99f);
      ny = (int)(fs->h / (float)tile + 0.99f);
      cnt = ny * nx;
      n = cnt;
      for (j = 0; j < cnt; j++)
        sizes[j] = tile;
      if (cnt >= 4) {
        m = d2_ShapeMaxTile;
        if (m > 0x200)
          m = 0x200;
        if (tile < m && d2_PlanTiles(cnt, tile, tile, &nt, sizes, 1) != 0)
          cnt = nt;
      }
      s = d2_NewShape(cnt, n);
      s->w = fs->w;
      s->h = fs->h;
      s->x0 = 0;
      s->y0 = 0;
      s->coords[0].u = 0;
      s->coords[0].v = 0;
      s->tile = tile;
      memset(&desc, 0, sizeof(desc));
      desc.w = tile > fs->w ? tile : fs->w;
      desc.h = tile > fs->h ? tile : fs->h;
      desc.format = D3DFMT_A8R8G8B8;
      atlas = d2_MakeSurface(&desc, 0x20);
      d2_LockSurface(atlas);
      d2_DecodeShape32(0, 0, fs, atlas);
      d2_UnlockSurface(atlas);
      pos = 0;
      for (j = 0; j < cnt; j++) {
        memset(&desc, 0, sizeof(desc));
        size = sizes[j];
        desc.w = size;
        desc.h = size;
        desc.format = d2_ShapeDXT5 ? D3DFMT_DXT5 : d2_ShapeFormat;
        t = d2_MakeSurface(&desc, 0);
        src.left = j % nx * tile;
        src.top = j / nx * tile;
        src.right = src.left + tile;
        src.bottom = src.top + tile;
        if (n != cnt) {
          per = size / tile;
          cells = per * per;
          for (m = 0; m < cells && pos < n; m++) {
            y = m / per * tile;
            x = m % per * tile;
            dst.left = x;
            dst.top = y;
            dst.right = x + tile;
            dst.bottom = y + tile;
            src.left = pos % nx * tile;
            src.top = pos / nx * tile;
            src.right = src.left + tile;
            src.bottom = src.top + tile;
            D3DXLoadSurfaceFromSurface(t->surf, 0, &dst, atlas->surf, 0, &src, D3DX_DEFAULT, 0xff000000);
            s->coords[pos].u = (float)x / t->texW;
            s->coords[pos].v = (float)y / t->texH;
            s->coords[pos].surf = t;
            pos++;
          }
        } else {
          D3DXLoadSurfaceFromSurface(t->surf, 0, 0, atlas->surf, 0, &src, D3DX_DEFAULT, 0xff000000);
          s->coords[j].u = 0;
          s->coords[j].v = 0;
          s->coords[j].surf = t;
        }
        s->tex[j] = t;
        d2_UpdateSurfaceMem(t);
        d2_TexMem += t->memSize;
        d2_NumSurfs++;
      }
      d2_BankAddShape(s, b);
      for (j = 0; j < s->ncoords; j++)
        if (s->coords[j].surf == 0) {
          __asm int 3
        }
      d2_FreeSurface(atlas);
    }
  } else {
    int per, cells, x, y;

    if (d2_PlanTiles(f->n, b->w, b->h, &cnt, sizes, 1) == 0) {
      mem_Free(b);
      return 0;
    }
    k = 0;
    for (i = 0; i < cnt; i++) {
      memset(&desc, 0, sizeof(desc));
      size = sizes[i];
      desc.format = d2_ShapeFormat;
      desc.w = size;
      desc.h = size;
      atlas = d2_MakeSurface(&desc, 0);
      d2_NumSurfs++;
      if (atlas == 0) {
        mem_Free(b);
        return 0;
      }
      if (d2_LockSurface(atlas) != 0) {
        per = size / b->w;
        j = 0;
        first = k;
        cells = size / b->h * per;
        for (; j < cells && k < f->n; j++) {
          x = j % per * b->w;
          y = j / per * b->h;
          fs = d2_GetFileShape(f, k);
          if (d2_ShapeFormat == D3DFMT_A8R8G8B8)
            d2_DecodeShape32(x, y, fs, atlas);
          else if (d2_ShapeFormat == D3DFMT_A1R5G5B5)
            d2_DecodeShape16(x, y, fs, atlas);
          s = d2_NewShape(1, 1);
          s->x0 = fs->x0;
          s->w = fs->w;
          s->y0 = fs->y0;
          s->h = fs->h;
          memcpy(&s->ax0, &fs->ax0, 0x18);
          s->tex[0] = atlas;
          s->coords[0].u = (float)x / size;
          s->coords[0].v = (float)y / size;
          s->coords[0].surf = atlas;
          s->tile = fs->w;
          d2_BankAddShape(s, b);
          k++;
        }
        d2_UnlockSurface(atlas);
        sprintf(name, "d:\\develop\\d2_test\\textures\\surf%02i.bmp", d2_NumSurfs);
        if (d2_ShapeDXT5 != 0 && b->alpha != 0) {
          memset(&desc, 0, sizeof(desc));
          desc.w = atlas->w;
          desc.h = atlas->h;
          desc.format = D3DFMT_DXT5;
          t = d2_MakeSurface(&desc, 0);
          D3DXLoadSurfaceFromSurface(t->surf, 0, 0, atlas->surf, 0, 0, D3DX_DEFAULT, 0xff000000);
          for (j = first; j < k; j++) {
            s = d2_GetFrame(b, j);
            s->tex[0] = t;
            s->tex[0]->refs++;
          }
          d2_FreeSurface(atlas);
          d2_UpdateSurfaceMem(t);
          d2_TexMem += t->memSize;
        } else {
          d2_TexMem += atlas->memSize;
        }
      }
    }
  }
  if (b->n != f->n) {
    __asm int 3
    err_Message("Invalid shapebank created...");
  }
  return b;
}

/* tl:0x46a5c0, frees a bank and its shapes */
void d2_FreeBank(D2BANK *bank) {
  int i;

  for (i = 0; i < bank->n; i++)
    d2_FreeShape(bank->frames[i], bank);
  mem_Free(bank->frames);
  bank->frames = 0;
  mem_Free(bank);
}

/* tl:0x46a610, shape i of a bank */
D2SHP *d2_GetFrame(D2BANK *bank, int i) {
  if (i >= bank->n)
    return 0;
  return bank->frames[i];
}

/* tl:0x46a630, grabs a rectangle of a surface into a shape: tiles of the smaller side (or tile; at most
   d2_ShapeMaxTile), each a texture of its own; the pixels of d2_TransparentCol become transparent */
D2SHP *d2_GrabShape(int x, int y, int w, int h, D2SURF *surf, int tile) {
  D2SHP *s;
  D2SURF desc;
  D2SURF *tmp, *t;
  int k, nx, ny, n, i, j, m;

  k = w < h ? w : h;
  if (tile != 0)
    k = tile;
  if (k >= d2_ShapeMaxTile)
    k = d2_ShapeMaxTile;
  nx = (int)(w / (float)k + 0.99f);
  ny = (int)(h / (float)k + 0.99f);
  n = ny * nx;
  s = d2_NewShape(n, n);
  s->w = w;
  s->h = h;
  s->x0 = 0;
  s->y0 = 0;
  s->coords[0].u = 0;
  s->coords[0].v = 0;
  s->tile = k;
  for (i = 0; i < n; i++) {
    memset(&desc, 0, sizeof(desc));
    desc.w = k;
    desc.h = k;
    desc.format = surf->format;
    tmp = d2_MakeSurface(&desc, 0);
    d2_NumSurfs++;
    d2_BlitPart(i % nx * k + x, i / nx * k + y, k, k, surf, 0, 0, tmp);
    if (d2_TransparentCol.r != 0 || d2_TransparentCol.g != 0 || d2_TransparentCol.b != 0) {
      D2COLKEY c;

      d2_LockSurface(tmp);
      for (j = 0; j < k; j++)
        for (m = 0; m < k; m++) {
          d2_GetPixelColour(m, j, tmp, &c.r);
          if (c.r == d2_TransparentCol.r && c.g == d2_TransparentCol.g && c.b == d2_TransparentCol.b)
            d2_PutPixelRGB(m, j, 0, 0, 0, tmp);
        }
      d2_UnlockSurface(tmp);
    }
    memset(&desc, 0, sizeof(desc));
    desc.w = k;
    desc.h = k;
    if (d2_ShapeDXT5 != 0)
      desc.format = D3DFMT_DXT5;
    else
      desc.format = d2_ShapeFormat;
    t = d2_MakeSurface(&desc, 0);
    D3DXLoadSurfaceFromSurface(t->surf, 0, 0, tmp->surf, 0, 0, D3DX_DEFAULT, 0xff000000);
    d2_FreeSurface(tmp);
    d2_UpdateSurfaceMem(t);
    d2_TexMem += t->memSize;
    s->tex[i] = t;
  }
  return s;
}

/* tl:0x46a8a0, the two triangles of the w x h rectangle at (x, y) (pixel centres: - 0.5), the whole texture on it */
int d2_SetQuad(int x, int y, int w, int h, D2VERTEX *v) {
  float x0, y0, x1, y1;

  x0 = (float)x - 0.5f;
  v[0].x = x0;
  y0 = (float)y - 0.5f;
  v[0].y = y0;
  v[0].z = 0.0f;
  v[0].rhw = 1.0f;
  v[0].color = 0xffffffff;
  v[0].u = 0.0f;
  v[0].v = 0.0f;
  x1 = w + x0;
  v[1].x = x1;
  v[1].y = y0;
  v[1].z = 0.0f;
  v[1].rhw = 1.0f;
  v[1].color = 0xffffffff;
  v[1].u = 1.0f;
  v[1].v = 0.0f;
  v[2].x = x0;
  y1 = h + y0;
  v[2].y = y1;
  v[2].z = 0.0f;
  v[2].rhw = 1.0f;
  v[2].color = 0xffffffff;
  v[2].u = 0.0f;
  v[2].v = 1.0f;
  v[3].x = x1;
  v[3].y = y0;
  v[3].z = 0.0f;
  v[3].rhw = 1.0f;
  v[3].color = 0xffffffff;
  v[3].u = 1.0f;
  v[3].v = 0.0f;
  v[4].x = x1;
  v[4].y = y1;
  v[4].z = 0.0f;
  v[4].rhw = 1.0f;
  v[4].color = 0xffffffff;
  v[4].u = 1.0f;
  v[4].v = 1.0f;
  v[5].x = x0;
  v[5].y = y1;
  v[5].z = 0.0f;
  v[5].rhw = 1.0f;
  v[5].color = 0xffffffff;
  v[5].u = 0.0f;
  v[5].v = 1.0f;
  return 1;
}

/* tl:0x46a990, gives a quad's six vertices the colour (r, g, b), opaque */
void d2_SetQuadColour(D2QUAD *q, unsigned char r, unsigned char g, unsigned char b) {
  int i;
  DWORD c = D3DCOLOR_XRGB(r, g, b);

  for (i = 0; i < 6; i++)
    q->v[i].color = c;
}

/* tl:0x46a9e0, sets the alpha of a quad's six vertices */
void d2_SetQuadAlpha(D2VERTEX *v, unsigned char a) {
  int i;

  for (i = 0; i < 6; i++) {
    v[i].color &= 0x00ffffff;
    v[i].color |= a << 24;
  }
}

/* tl:0x46aa10, queues a shape of one texture at (x, y), scaled, clipped (the texture's part at coords[0]); the
   quad or 0. One final return of q (0 for a null shape: tl:0x46aa27 jumps to tl:0x46adb6 mov eax, esi), the
   texture width an int (tl:0x46ac48, through a frame slot to fild), coords[0] read anew per vertex.
   Every failure after the flush jumps to the flush's `return 0` (tl:0x46aa66): the clip tests, w / h and the
   SetQuad test (`je` at tl:0x46ac2c). The quad is filled inside `if (d2_SetQuad(..) != 0)` with the `return 0` in
   its else: that return is a jump target VC6 merges into the first one (`if (!d2_SetQuad(..)) return 0;` keeps
   it inline as a second copy; round 41).
   The width is converted once into a float slot (tl:0x46ac4c fild / fstp), 1 / tw is computed once for du and dv
   (tl:0x46ac54 fld 1.0; fdiv) and wf, hf are divided by the slot (tl:0x46acb9 / 0x46acf0 fdiv). A float
   division by (float)tw becomes a multiply by that reciprocal (VC6 does so for every float division by one
   value); only a double division keeps the fdiv, so the casts are ours (round 41).
   uw is assigned inside the first u sum (round 46, found by climb's inexpr operator): the image's block holds one
   IL tuple more before the load at tl:0x46ad34 (the 81-tuple scheduler region is cut one tuple earlier, so
   d2_SetQuadColour's pushes stand before `fadd [edx]`); a separate statement, self assignments and dead stores
   did not add it. */
D2QUAD *d2_QueueShape(int x, int y, D2SHP *s, float scale) {
  D2QUAD *q;
  float du, dv, uw, vh, wf, hf, z, rhw;
  int w, h, tw;

  q = 0;
  du = 0;
  dv = 0;
  if (s != 0) {
    w = s->w;
    h = s->h;
    if (d2_QuadCount >= 0x400) {
      d2_FlushQuads(0, 0, 0);
      if (d2_QuadCount >= 0x400)
        return 0;
    }
    q = &d2_Quads[d2_QuadCount];
    if (w * scale + x < d2_ClipLeft || x > d2_ClipRight || h * scale + y < d2_ClipTop || y > d2_ClipBottom)
      return 0;
    if (x < d2_ClipLeft) {
      du = d2_ClipLeft - x;
      x = d2_ClipLeft;
      w = (int)(s->w - du);
    }
    if (y < d2_ClipTop) {
      dv = d2_ClipTop - y;
      y = d2_ClipTop;
      h = (int)(s->h - dv);
    }
    if (w * scale + x > d2_ClipRight)
      w = d2_ClipRight - x;
    if (h * scale + y > d2_ClipBottom)
      h = (int)((d2_ClipBottom - y) / scale);
    if (w <= 0 || h <= 0)
      return 0;
    hf = (float)h;
    wf = (float)w;
    if (d2_SetQuad(x, y, (int)(wf * scale + 0.5f), (int)(hf * scale + 0.5f), q->v) != 0) {
      q->tex = s->tex[0]->tex;
      tw = s->tex[0]->w;
      du *= 1.0f / tw;
      dv *= 1.0f / tw;
      z = d2_QuadZ * 0.001f;
      q->v[0].z = 1.0f - z;
      q->v[0].rhw = z + 0.01f;
      q->v[0].u = du + s->coords->u;
      q->v[0].v = dv + s->coords->v;
      q->v[1].z = 1.0f - z;
      q->v[1].rhw = z + 0.01f;
      q->v[1].u = (uw = (double)wf / (float)tw) + s->coords->u + du;
      q->v[1].v = s->coords->v + dv;
      q->v[2].z = 1.0f - z;
      q->v[2].rhw = z + 0.01f;
      q->v[2].u = du + s->coords->u;
      vh = (double)hf / (float)tw;
      q->v[2].v = vh + s->coords->v + dv;
      q->v[3].z = 1.0f - z;
      q->v[3].rhw = z + 0.01f;
      q->v[3].u = uw + s->coords->u + du;
      q->v[3].v = s->coords->v + dv;
      q->v[4].z = 1.0f - z;
      q->v[4].rhw = z + 0.01f;
      q->v[4].u = uw + s->coords->u + du;
      q->v[4].v = vh + s->coords->v + dv;
      q->v[5].z = 1.0f - z;
      q->v[5].rhw = z + 0.01f;
      q->v[5].u = du + s->coords->u;
      q->v[5].v = vh + s->coords->v + dv;
      d2_SetQuadColour(q, 200, 200, 200);
      d2_QuadCount++;
      d2_QuadZ++;
    } else
      return 0;
  }
  return q;
}

/* tl:0x46adc0, draws a shape at (x, y) in the colour (r, g, b): one quad, or a quad per tile; the last quad (q is
   unset when a loop runs no pass: the image then returns y's slot, tl:0x46af5e). The atlas loop reads
   s->coords[i] and s->tile anew per quad (tl:0x46aeea / 0x46aef6). One final return for all three cases (both
   empty loops reach the same y-return block), and the texture-tile arm counts with its own w (s->tex[0]->w):
   tile keeps scale's dead slot, the s->w conversion and nx s's (tl:0x46ae1c / 0x46ae37). */
D2QUAD *d2_DrawShp(int x, int y, D2SHP *s, float scale, unsigned char r, unsigned char g, unsigned char b) {
  D2QUAD *q;
  int i, nx, tile, w;

  if (s->ntex == 1 && s->ncoords == 1) {
    q = d2_QueueShape(x, y, s, scale);
    if (q != 0)
      d2_SetQuadColour(q, r, g, b);
  } else {
    tile = s->tile;
    if (tile >= s->tex[0]->w) {
      w = s->tex[0]->w;
      nx = (int)(s->w / (float)w + 0.99f);
      for (i = 0; i < s->ntex; i++) {
        q = d2_QueueQuad(i % nx * w + x, i / nx * w + y, w, w, s->tex[i]->tex, 0);
        if (q != 0)
          d2_SetQuadColour(q, r, g, b);
      }
    } else {
      nx = (int)(s->w / (float)tile + 0.99f);
      for (i = 0; i < s->ncoords; i++) {
        q = d2_QueueAtlasQuad(s->coords[i].u, s->coords[i].v, s->tile, s->tile, s->coords[i].surf, i % nx * s->tile + x,
                              i / nx * s->tile + y);
        if (q != 0)
          d2_SetQuadColour(q, r, g, b);
      }
    }
  }
  return q;
}

/* tl:0x46af70, queues the w x h quad at (x, y) of a texture (src: the part of it, 0: all of it), clipped; the quad
   or 0 */
D2QUAD *d2_QueueQuad(int x, int y, int w, int h, LPDIRECT3DTEXTURE8 tex, RECT *src) {
  D2QUAD *q;
  float du, dv, u1, v1, z, rhw;
  int cw, ch, tw, th;

  du = 0;
  dv = 0;
  cw = w;
  ch = h;
  if (src == 0) {
    tw = w;
    th = h;
  } else {
    tw = src->right - src->left;
    th = src->bottom - src->top;
  }
  if (d2_QuadCount >= 0x400) {
    d2_FlushQuads(0, 0, 0);
    if (d2_QuadCount >= 0x400)
      return 0;
  }
  if (x + cw < d2_ClipLeft || x > d2_ClipRight || y + ch < d2_ClipTop || y > d2_ClipBottom)
    return 0;
  if (x < d2_ClipLeft) {
    du = d2_ClipLeft - x;
    x = d2_ClipLeft;
    cw = (int)(w - du);
  }
  if (y < d2_ClipTop) {
    dv = d2_ClipTop - y;
    y = d2_ClipTop;
    ch = (int)(h - dv);
  }
  if (cw + x > d2_ClipRight)
    cw = d2_ClipRight - x;
  if (ch + y > d2_ClipBottom)
    ch = d2_ClipBottom - y;
  q = &d2_Quads[d2_QuadCount];
  if (d2_SetQuad(x, y, cw, ch, q->v) == 0)
    return 0;
  q->tex = tex;
  du = du / w;
  dv = dv / h;
  q->v[0].u = du;
  q->v[0].v = dv;
  u1 = (float)cw / tw + du;
  q->v[1].u = u1;
  q->v[1].v = dv;
  q->v[2].u = du;
  v1 = (float)ch / th + dv;
  q->v[2].v = v1;
  q->v[3].u = u1;
  q->v[3].v = dv;
  q->v[4].u = u1;
  q->v[4].v = v1;
  q->v[5].u = du;
  q->v[5].v = v1;
  z = d2_QuadZ * 0.001f;
  rhw = 1.0f - z;
  for (cw = 0; cw < 6; cw++) {
    q->v[cw].z = rhw;
    q->v[cw].rhw = z + 0.01f;
  }
  d2_QuadCount++;
  d2_QuadZ++;
  d2_SetQuadColour(q, 200, 200, 200);
  return q;
}

/* tl:0x46b1e0, queues the w x h part at (u, v) of a (square) atlas texture at (x, y), clipped; the quad or 0 */
D2QUAD *d2_QueueAtlasQuad(float u, float v, int w, int h, D2SURF *surf, int x, int y) {
  D2QUAD *q;
  float du, dv, u1, v1, z, rhw;
  int cw, ch, tw, th, i;

  du = 0;
  dv = 0;
  cw = w;
  ch = h;
  tw = surf->texW;
  th = surf->texW;
  if (d2_QuadCount >= 0x400)
    return 0;
  if (x + cw < d2_ClipLeft || x > d2_ClipRight || y + ch < d2_ClipTop || y > d2_ClipBottom)
    return 0;
  if (x < d2_ClipLeft) {
    du = d2_ClipLeft - x;
    x = d2_ClipLeft;
    cw = (int)(w - du);
  }
  if (y < d2_ClipTop) {
    dv = d2_ClipTop - y;
    y = d2_ClipTop;
    ch = (int)(h - dv);
  }
  if (cw + x > d2_ClipRight)
    cw = d2_ClipRight - x;
  if (ch + y > d2_ClipBottom)
    ch = d2_ClipBottom - y;
  q = &d2_Quads[d2_QuadCount];
  if (d2_SetQuad(x, y, cw, ch, q->v) == 0)
    return 0;
  q->tex = surf->tex;
  du = du / w;
  dv = dv / h;
  q->v[0].u = du + u;
  q->v[0].v = dv + v;
  u1 = (float)cw / tw + du + u;
  q->v[1].u = u1;
  q->v[1].v = dv + v;
  q->v[2].u = du + u;
  v1 = (float)ch / th + dv + v;
  q->v[2].v = v1;
  q->v[3].u = u1;
  q->v[3].v = dv + v;
  q->v[4].u = u1;
  q->v[4].v = v1;
  q->v[5].u = du + u;
  q->v[5].v = v1;
  z = d2_QuadZ * 0.001f;
  rhw = 1.0f - z;
  for (i = 0; i < 6; i++) {
    q->v[i].z = rhw;
    q->v[i].rhw = z + 0.01f;
  }
  d2_QuadCount++;
  d2_QuadZ++;
  d2_SetQuadColour(q, 200, 200, 200);
  return q;
}

/* tl:0x46b440, creates the shapes' vertex buffer: 0x2a000 bytes of D2VERTEX (write only, dynamic, unclipped, the
   default pool); 1 when it was made */
int d2_CreateShapeVB(void) {
  return d8_Device->lpVtbl->CreateVertexBuffer(d8_Device, 0x2a000, 0x228, 0x144, 0, &d2_ShapeVB) >= 0;
}
/* tl:0x46b470, releases it; 1 when it is gone */
int d2_ReleaseShapeVB(void) { return d2_ShapeVB->lpVtbl->Release(d2_ShapeVB) == 0; }
/* tl:0x46b490, d2_Open tl:0x4636d3 */
int d2_InitShapes(void) {
  d2_CreateShapeVB();
  return 1;
}
/* tl:0x46b4a0, d2_Exit tl:0x459a77 and before a device reset (main_WindowProc tl:0x51fc0b) */
int d2_ExitShapes(void) { return d2_ReleaseShapeVB(); }

/* tl:0x46b4b0, makes d2_ShapeVB the stream source of textured quads */
void d2_BeginShapes(void) {
  if (d2_ShapesBegun == 0) {
    d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, d2_ShapeVB, sizeof(D2VERTEX));
    d8_Device->lpVtbl->SetVertexShader(d8_Device, D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    d2_ShapesBegun = 1;
  }
}

/* tl:0x46b4f0, ends it: no stream source, no texture */
void d2_EndShapes(void) {
  if (d2_ShapesBegun != 0) {
    d8_Device->lpVtbl->SetStreamSource(d8_Device, 0, 0, 0);
    d8_Device->lpVtbl->SetTexture(d8_Device, 0, 0);
    d2_ShapesBegun = 0;
  }
}

/* tl:0x46b530, draws the queued quads from first on, a DrawPrimitive per run of one texture, into the back buffer
   or (rts) into target's texture; leaves first queued. The second render state is D3DRS_CLIPPING (tl:0x46b5ef /
   0x46b756 push 0x88; a meaning fix, it read LIGHTING). The copy goes through its own pointer d (frame 0x1c, the
   vb pointer in edx), and the run count tests the end at the top and the texture at the bottom (tl:0x46b6ac /
   0x46b6bd: a do / while).
   The image keeps q in edi from the copy loop to the draw loop and has 0 in a register only in the rts block
   (tl:0x46b623 xor ebx): the draw loop sets p = q before i = first (q dies where i is born, both take edi,
   tl:0x46b694 mov ebx, edi / mov edi, ebp). The copy loop steps p before d (tl:0x46b5aa), the viewport stores
   MaxZ before MinZ (MinZ sinks to the call, tl:0x46b657), and p is its own &d2_Quads[first] (the CSE temp's
   rover pick puts Unlock's vtable load in edx, tl:0x46b5cc). */
int d2_FlushQuads(int first, LPD3DXRENDERTOSURFACE rts, D2SURF *target) {
  BYTE *vb, *d;
  D2QUAD *q, *p;
  D3DVIEWPORT8 vp;
  LPDIRECT3DTEXTURE8 tex;
  int i, j, n;

  if (d2_ShapeVB->lpVtbl->Lock(d2_ShapeVB, 0, d2_QuadCount * 0x18 - first * 0x18, &vb, D3DLOCK_DISCARD) < 0)
    return 0;
  d = vb;
  q = &d2_Quads[first];
  p = &d2_Quads[first];
  for (i = first; i < d2_QuadCount; i++) {
    memcpy(d, p->v, sizeof(p->v));
    p++;
    d += sizeof(p->v);
  }
  d2_ShapeVB->lpVtbl->Unlock(d2_ShapeVB);
  d2_BeginShapes();
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 0);
  d3_SetBlendState(0xff, 0, 0, 1, 1);
  if (d2_QuadCount != 0) {
    if (rts != 0) {
      vp.X = 0;
      vp.Y = 0;
      vp.Width = target->texW;
      vp.Height = target->texH;
      vp.MaxZ = 1.0f;
      vp.MinZ = 0.0f;
      if (rts->lpVtbl->BeginScene(rts, target->surf, &vp) < 0)
        goto out;
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
    } else if (d8_Device->lpVtbl->BeginScene(d8_Device) < 0) {
      goto out;
    }
    for (p = q, i = first; i < d2_QuadCount; i += n, p += n) {
      tex = p->tex;
      n = 0;
      j = i;
      do {
        if (j >= d2_QuadCount)
          break;
        n++;
        j++;
      } while (tex == p[n].tex);
      d8_Device->lpVtbl->SetTexture(d8_Device, 0, (LPDIRECT3DBASETEXTURE8)tex);
      d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_TRIANGLELIST, i * 6, n * 2);
    }
    if (rts != 0) {
      rts->lpVtbl->EndScene(rts);
      d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 1);
    } else {
      d8_Device->lpVtbl->EndScene(d8_Device);
    }
  }
out:
  d2_QuadCount = first;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 1);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 1);
  d2_EndShapes();
  return 1;
}

/* tl:0x46b780, draws the w x h quad at (x, y) of a texture at once (alpha 0..1), the texture's part of w x h */
void d2_DrawQuadNow(int x, int y, int w, int h, LPDIRECT3DTEXTURE8 tex, float alpha) {
  D3DSURFACE_DESC desc;
  D2QUAD q;
  BYTE *vb;
  float z, rhw, u, vv;
  int i;

  tex->lpVtbl->GetLevelDesc(tex, 0, &desc);
  if (d2_SetQuad(x, y, w, h, q.v) == 0)
    return;
  d2_SetQuadAlpha(q.v, (unsigned char)(int)(alpha * 255.0f));
  z = d2_QuadZ * 0.001f;
  rhw = 1.0f - z;
  for (i = 0; i < 6; i++) {
    q.v[i].z = rhw;
    q.v[i].rhw = z + 0.01f;
  }
  u = (float)w / (int)desc.Width;
  q.v[0].u = 0;
  q.v[0].v = 0;
  q.v[1].u = u;
  vv = (float)h / (int)desc.Height;
  q.v[1].v = 0;
  q.v[2].u = 0;
  q.v[2].v = vv;
  q.v[3].u = u;
  q.v[3].v = 0;
  q.v[4].u = u;
  q.v[4].v = vv;
  q.v[5].u = 0;
  q.v[5].v = vv;
  if (d2_ShapeVB->lpVtbl->Lock(d2_ShapeVB, 0, 0x18, &vb, D3DLOCK_DISCARD) < 0)
    return;
  memcpy(vb, q.v, sizeof(q.v));
  d2_ShapeVB->lpVtbl->Unlock(d2_ShapeVB);
  d2_BeginShapes();
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 0);
  d3_SetBlendState(0xfe, 0, 0, 1, 1);
  if (d8_Device->lpVtbl->BeginScene(d8_Device) >= 0) {
    d8_Device->lpVtbl->SetTexture(d8_Device, 0, (LPDIRECT3DBASETEXTURE8)tex);
    d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_TRIANGLELIST, 0, 2);
    d8_Device->lpVtbl->EndScene(d8_Device);
  }
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 1);
  d2_QuadZ++;
}

/* tl:0x46b990, draws a texture whole on the w x h quad at (x, y) at once (alpha 0..1) */
void d2_DrawTexNow(int x, int y, int w, int h, LPDIRECT3DTEXTURE8 tex, float alpha) {
  D2QUAD q;
  BYTE *vb;
  float z, rhw;
  int i;

  if (d2_SetQuad(x, y, w, h, q.v) == 0)
    return;
  d2_SetQuadAlpha(q.v, (unsigned char)(int)(alpha * 255.0f));
  z = d2_QuadZ * 0.001f;
  rhw = 1.0f - z;
  for (i = 0; i < 6; i++) {
    q.v[i].z = rhw;
    q.v[i].rhw = z + 0.01f;
  }
  if (d2_ShapeVB->lpVtbl->Lock(d2_ShapeVB, 0, 0x18, &vb, D3DLOCK_DISCARD) < 0)
    return;
  memcpy(vb, q.v, sizeof(q.v));
  d2_ShapeVB->lpVtbl->Unlock(d2_ShapeVB);
  d2_BeginShapes();
  d3_SetBlendState(0xfe, 0, 0, 1, 1);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 0);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 0);
  if (d8_Device->lpVtbl->BeginScene(d8_Device) >= 0) {
    d8_Device->lpVtbl->SetTexture(d8_Device, 0, (LPDIRECT3DBASETEXTURE8)tex);
    d8_Device->lpVtbl->DrawPrimitive(d8_Device, D3DPT_TRIANGLELIST, 0, 2);
    d8_Device->lpVtbl->EndScene(d8_Device);
  }
  d2_QuadZ++;
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_ZENABLE, 1);
  d8_Device->lpVtbl->SetRenderState(d8_Device, D3DRS_CLIPPING, 1);
}

/* tl:0x46bb30, draws a shape (surf: unused, the shape is queued) */
int d2_ShpBlit(int x, int y, D2SURF *surf, D2SHP *s) { return d2_DrawShp(x, y, s, 1.0f, 200, 200, 200) != 0; }

/* tl:0x46bb70, draws shape i of a bank; 1 if drawn */
int d2_DrawShape(int x, int y, D2SURF *surf, D2BANK *bank, int i) {
  if (bank == 0)
    return 0;
  return d2_DrawShp(x, y, bank->frames[i], 1.0f, 200, 200, 200) != 0;
}

/* tl:0x46bbc0, draws shape i of a bank dark (the shadows) */
int d2_DrawShapeMode2(int x, int y, D2SURF *surf, D2BANK *bank, int i) {
  if (bank == 0)
    return 0;
  return d2_DrawShp(x, y, bank->frames[i], 1.0f, 0x80, 0x80, 0x80) != 0;
}

/* tl:0x46bc10, draws shape i of a bank scaled; its (last) quad */
D2QUAD *d2_DrawShapeScaled(int x, int y, D2SURF *surf, D2BANK *bank, int i, float scale) {
  if (bank == 0)
    return 0;
  return d2_DrawShp(x, y, bank->frames[i], scale, 200, 200, 200);
}

extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 39's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between d2_DrawShapeScaled and d2_DrawShapeScaledLit) are ours, the
   minimum that has the fitted key (16, 1): 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_shp_d3d_2(int *p, int a) {
  gm_GoodBld[0] = a;
}
/* tl:0x46bc50, draws shape i of a bank scaled, at full brightness when lit */
int d2_DrawShapeScaledLit(int x, int y, D2SURF *surf, D2BANK *bank, int i, float scale, int lit) {
  D2QUAD *q;

  q = d2_DrawShapeScaled(x, y, surf, bank, i, scale);
  if (lit != 0)
    d2_SetQuadColour(q, 0xff, 0xff, 0xff);
  return 1;
}

/* tl:0x46bca0, draws shape i of a bank at full brightness */
int d2_DrawShapeMode3(int x, int y, D2SURF *surf, D2BANK *bank, int i) {
  if (bank == 0)
    return 0;
  return d2_DrawShp(x, y, bank->frames[i], 1.0f, 0xff, 0xff, 0xff) != 0;
}

/* tl:0x46bcf0, draws shape i of a bank in the mode 5 colour */
int d2_DrawShapeMode5(int x, int y, D2SURF *surf, D2BANK *bank, int i) {
  if (bank == 0)
    return 0;
  return d2_DrawShp(x, y, bank->frames[i], 1.0f, d2_Mode5Colour.r, d2_Mode5Colour.g, d2_Mode5Colour.b) != 0;
}

/* tl:0x46bd40, draws animation n (its shadow first) */
void d2_DrawAnim(int n, D2SURF *surf) {
  short x, y;

  if (d2_Anims[n].bank != 0) {
    x = d2_Anims[n].x;
    y = d2_Anims[n].y;
    if (d2_Anims[n].shadow != 0)
      d2_DrawShapeMode2(x + 6, y + 6, surf, d2_Anims[n].bank, d2_Anims[n].shape);
    d2_DrawShape(x, y, surf, d2_Anims[n].bank, d2_Anims[n].shape);
  }
}

/* tl:0x46bdc0, the end of a frame's 2D drawing (sv_RunFrame tl:0x51f3c9): the quads start at the back again */
void d2_EndFrame(void) {
  d2_QuadZ = 0;
  d2_EndShapes();
}

/* tl:0x46bdd0, loads a sprite texture (alpha 0x7f, glow as asked). The TL keeps the two sprite functions here, after
   d2_EndFrame (tl:0x46bdc0), the exe in d3_interface (0x448200 / 0x4481e0); the TL's asks no device or card */
struct TSTEXTURE *d3if_LoadSprite(char *name, char glow) {
  D3IFTEXFLAGS f;
  struct TSTEXTURE *t;

  memset(&f, 0, sizeof f);
  f.bits.alpha = 0x7f;
  f.bits.glow = glow;
  t = tex_Load(name, f.raw, 0, 0);
  if (t)
    tex_Reload(t);
  return t;
}
/* tl:0x46be20, releases a sprite texture */
void d3if_FreeSprite(struct TSTEXTURE *t) {
  if (t)
    tex_Release(t);
}

/* tl:0x46be40, after a device reset (main_WindowProc tl:0x51fc15) */
int d2_ResetShapes(void) { return d2_CreateShapeVB(); }
