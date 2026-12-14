/* tex_alias: the functions 0x004614f0..0x004616d0 of the original, split from ts_texture
   unit 0x004614f0..0x004616d0, named by guess; boundaries in decl/text.dcl */
#line 1 "D:\\develop\\Units\\d3\\ts_texture.c"
/* ts_texture.c -- original path D:\develop\Units\d3\ts_texture.c
   Texture manager: the texture slot table, the hardware surface cache and the 16-bit colour tables
   of the software renderer. Extent in GildeGold.exe: 0x45f610..0x4616d0 (start inferred from .data
   and the D3DCHECK line number, end = start of zlib). Functions are kept in their original order.
   Names are ours.
   @named_by leaked
   @boundary proven */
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
#include "tex_alias.h"
#include "d3_d3d.h"
#include "data_views.h"
#include "bmp.h"
#include "d3_engine.h"
#include "dd_vesa.h"
#include "mem.h"
#include "vfs.h"

/* engine globals used here */
extern unsigned char d3_MipSkip;
/* 0xfe79c0 is one 0x50-byte D3DTEXFMTCTX (d3d_UsedTexFormat, d3_d3d.c).  The names below were
   separate definitions in this unit; they are its fields (pf at +0x08, bpp2 at +0x28, pf2 at
   +0x2c, same at +0x4d) and must not claim the block again. */
#define d3_TexFormat8 d3d_UsedTexFormat.pf       /* 0xfe79c8 */
#define d3_TexFormat16Bpp d3d_UsedTexFormat.bpp2 /* 0xfe79e8 */
#define d3_TexFormat16 d3d_UsedTexFormat.pf2     /* 0xfe79ec */
#define d3_TexFormatsSame d3d_UsedTexFormat.same /* 0xfe7a0d */
extern ULONG ddvesa_RefCount; /* 0x146356c, result of the last Release (dd_vesa.c) */
extern char ts_PathBuf[256];
extern const float d3_ScrollSpeed[15];
extern const unsigned int d3_AnimDiv[11];

void d3d_CreateTexture(DWORD size, DDPIXELFORMAT *pf,
                       LPDIRECTDRAWSURFACE4 *surf, LPDIRECT3DTEXTURE2 *surftext,
                       DWORD n, const BYTE *pal,
                       unsigned char mips); /* 0x4383d0 */
void d3d_SetSurfacePalette(DDSURFACEDESC2 *desc, LPDIRECTDRAWSURFACE4 surf,
                           DWORD n, const BYTE *pal); /* 0x438180 */
char file_Exists(char *path);                         /* 0x401090, bio.c */
unsigned int util_Hash(unsigned char *buf, unsigned int len); /* 0x401000 */

void d3d_LoadTexture(char *name, DDPIXELFORMAT *pf, LPDIRECTDRAWSURFACE4 *surf,
                     LPDIRECT3DTEXTURE2 *surftext, unsigned char mips, DWORD w,
                     DWORD h, int bpp);     /* 0x437390 */
void ts_SyncAliases(TSTEXTURE *tex);        /* 0x460de0 */
void tex_Reload(TSTEXTURE *tex, char keep); /* 0x460e50 */
TSTEXTURE *tex_CreateAlias(TSTEXTURE *src, TSFLAGS flags,
                           char group); /* 0x4614f0 */

struct TSTEXTURE *tex_Load(char *name, TSFLAGS flags, unsigned char opts,
                           unsigned char fmt); /* 0x4605c0 */

extern int ts_ReloadDone;
extern int ts_UnreadBss;
extern TSCACHE *ts_Cache;
extern TSTEXTURE *tst_Textures;
extern unsigned int ts_MaxHiCol_val;
extern unsigned int ts_CacheUsed_val;
extern unsigned int ts_CacheSize;
extern unsigned int d3_TexCount;
extern float ts_ScrollUTbl[0x20];
extern float ts_ScrollV[0x20];
extern int ts_NextGroup;
extern TSHICOL *ts_HighColour;
extern int ts_TexUsedVar;
extern unsigned long ts_LastClock;
extern unsigned int ts_HiColCount;
extern int ts_iCacheReset;
extern void *tst_Pal;
extern int ts_Mips;

/* dcp unit split: the definitions of ts_texture the functions of tex_alias use */
void tex_Release(TSTEXTURE *tex);
TSTEXTURE *ts_AllocSlot(TSFLAGS flags, int *index);

/* 0x4614f0, a new slot sharing the surfaces of src (group: also for the other frames) */

TSTEXTURE *tex_CreateAlias(TSTEXTURE *src, TSFLAGS flags, char group) {
  TSTEXTURE *a;
  unsigned int i;

  if (!src)
    return 0;
  a = ts_AllocSlot(flags, 0);
  if (a) {
    D3_COPY_AT(a, src, sizeof(TSTEXTURE));
    a->flags = flags;
    a->refs = 1;
    a->src = src;
#ifdef DCP_TARGET_tl /* tl:0x452190: the TL's slot carries the colour key of the flags (include/ts_texture.h) */
    a->colorkey = flags.b[1] << 16 | flags.b[1] << 8 | flags.b[1];
#endif
    a->alias = 1;
    if (src->alias)
      a->mask = src->mask;
    else
      a->mask = src - tst_Textures;
    ts_TexUsedVar++;
    if (a->group != -1 && a->frames > 0 && group) {
      a->group = ts_NextGroup;
      for (i = 0; i < d3_TexCount; i++) {
        if (tst_Textures[i].refs > 0 && tst_Textures[i].group == src->group)
          tex_CreateAlias(&tst_Textures[i], flags, 0);
      }
      ts_NextGroup++;
    }
  }
  return a;
}
/* 0x461610, releases an alias made by tex_CreateAlias; returns its source */

TSTEXTURE *tex_ReleaseAlias(TSTEXTURE *tex, char group) {
  TSTEXTURE *src;
  unsigned int i;

  if (!tex)
    return 0;
  if (!tex->src)
    src = tex;
  else {
    src = tex->src;
    tex->src = 0;
    if (tex->group != -1 && tex->frames > 0 && group) {
      for (i = 0; i < d3_TexCount; i++) {
        if (tst_Textures[i].refs > 0 && tst_Textures[i].group == tex->group)
          tex_ReleaseAlias(&tst_Textures[i], 0);
      }
    }
    tex_Release(tex);
  }
  return src;
}
/* 0x4616a0, the texture to use for a request with `flags`: a slot loaded without a fixed place (flags.b[0] 0xff,
   not from the back) gets its own alias when the request names a place, else tex itself */

TSTEXTURE *tex_AliasForFlags(TSTEXTURE *tex, TSFLAGS flags, char group) {
#ifdef DCP_TARGET_tl /* tl:0x452360: the TL also gives an alias to a request for the back of the table */
  if (tex->flags.b[0] >= 0xff && !(tex->flags.b[2] & 1) &&
      (flags.b[0] != 0xff || flags.b[2] & 1))
#else
  if (tex->flags.b[0] >= 0xff && !(tex->flags.b[2] & 1) && flags.b[0] != 0xff)
#endif
    return tex_CreateAlias(tex, flags, group);
  return tex;
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 36's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after tex_AliasForFlags, the unit's last
   function) are ours, the minimum that has the fitted key (192, 27):
   12 stores through p, 27 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_tex_alias_1(int *p, int a) {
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
#endif
