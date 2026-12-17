/* d3_sky.c -- sky dome drawn as a fan of screen-space quads (allocation tags "d3_sky:..."). Names are ours,
   except where the D3DCHECK texts of the original give them (s->buffer, s->num_buffer, s->indices,
   s->num_indices, l->t->surftext). */
#ifndef D3_SKY_H
#define D3_SKY_H
#include "d3.h" /* the D3 records and typedefs this header names */

#define D3SKY_ROWS 6
#define D3SKY_COLS 8

/* the six values d3sky_InitColors stores in d3sky_Colors, the sky colour (B, G, R) of the day-time light sets
   d3_SetLightSet blends: 0 dark blue, 1 .. 5 run rose, light gray, white and back */
#ifdef REGUILD_TARGET_tl /* tl: opaque (d3sky_InitColors tl:0x44f340) */
#define D3SKY_COLOR0 0xff000040
#define D3SKY_COLOR_EDGE 0xffe08080
#define D3SKY_COLOR_INNER 0xffe0e0e0
#define D3SKY_COLOR_CENTER 0xffffffff
#else
#define D3SKY_COLOR0 0x40
#define D3SKY_COLOR_EDGE 0xe08080
#define D3SKY_COLOR_INNER 0xe0e0e0
#define D3SKY_COLOR_CENTER 0xffffff
#endif

typedef struct
    D3SKYVERTEX { /* 0x20 bytes, a D3TLVERTEX whose specular colour holds flags */
  float sx, sy, sz, rhw;
  unsigned long color; /* 0x10 */
  unsigned char spec0, spec1;
  unsigned char visible; /* 0x16, above the horizon */
  unsigned char fog;     /* 0x17 */
  float tu, tv;          /* 0x18 */
} D3SKYVERTEX;

typedef struct D3SKYLAYER { /* 0x2c bytes */
  float scale;              /* 0x00, u repeats per turn */
  float offset;             /* 0x04, u scroll position 0..1 */
  float speed;              /* 0x08, u scroll per ms */
  float fade;               /* 0x0c, 0..1 from alpha0 to alpha1 */
  float fadespeed;          /* 0x10, per ms */
  float voffset;            /* 0x14 */
  float vscale;             /* 0x18 */
  struct TSTEXTURE *t;      /* 0x1c */
#ifdef REGUILD_TARGET_tl /* tl: next before flags (d3sky_DeleteLayer tl:0x44efb0 links through tl:0x20,
                        d3sky_SetLayerTex tl:0x44f190 reads the flags at tl:0x24, d3sky_FadeLayer tl:0x44f140 the
                        alpha bytes at tl:0x28..0x2a) */
  struct D3SKYLAYER *next; /* tl:0x20 */
#endif
  D3TEXFLAGS
  flags; /* 0x20, b[0] initial alpha, b[2] 1: modulate with the sky colour alpha, 2: ? */
  unsigned char alpha0; /* 0x24 */
  unsigned char alpha1; /* 0x25 */
  unsigned char alpha;  /* 0x26 */
  char pad27;
#ifndef REGUILD_TARGET_tl
  struct D3SKYLAYER *next; /* 0x28 */
#endif
} D3SKYLAYER;

#ifdef REGUILD_TARGET_tl
/* tl: 0x390 bytes (d3sky_Create tl:0x44f2a0). The vertices and indices live in a Direct3D 8 vertex / index buffer
   (d3sky_CreateBuffers tl:0x44f1d0: D3SKY_ROWS * D3SKY_COLS D3SKYVERTEX, 0x1a4 bytes of indices), so the visibility
   and fog bytes d3sky_Build computes are kept apart (tl:0x30 / 0x60, d3sky_DrawLayer tl:0x44e5c0) and the
   directions follow (d3sky_Init tl:0x44eed0 stores dir[].w from tl:0x9c) */
#define D3SKY_INDICES ((D3SKY_ROWS - 1) * (D3SKY_COLS - 1) * 6)
#define D3SKY_FVF 0x1c4 /* D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1 */
#endif
typedef struct D3SKY { /* 0xacc bytes */
#ifdef REGUILD_TARGET_tl
  struct IDirect3DVertexBuffer8 *vb; /* tl:0x00 */
  struct IDirect3DIndexBuffer8 *ib;  /* tl:0x04 */
#else
  D3SKYVERTEX buffer[D3SKY_ROWS * D3SKY_COLS]; /* 0x000 */
  D3VECTOR4
  dir[D3SKY_ROWS *
      D3SKY_COLS]; /* 0x600, view direction per vertex; w = its angle */
  unsigned short indices[(D3SKY_ROWS - 1) * (D3SKY_COLS - 1) * 6]; /* 0x900 */
#endif
  D3COLORU color;         /* 0xaa4, the sky tint (white when created) */
  int num_buffer;         /* 0xaa8, -1: to be rebuilt */
  int num_indices;        /* 0xaac */
  float rot;              /* 0xab0, camera heading */
  float horizon;          /* 0xab4 */
  float fogstart;         /* 0xab8 */
  float fogscale;         /* 0xabc */
  D3SKYLAYER *layers;     /* 0xac0 */
  unsigned long lasttime; /* 0xac4 */
  float dt;               /* 0xac8 */
#ifdef REGUILD_TARGET_tl
  unsigned char visible[D3SKY_ROWS * D3SKY_COLS]; /* tl:0x30, above the horizon */
  unsigned char fog[D3SKY_ROWS * D3SKY_COLS];     /* tl:0x60 */
  D3VECTOR4 dir[D3SKY_ROWS * D3SKY_COLS];          /* tl:0x90, view direction per vertex; w = its angle */
#endif
} D3SKY;

void d3sky_Init(struct D3SKY *s,
                char build); /* 0x45d690, places the vertices on the
                         screen; build also for a new sky */

/* declared in other units' headers before (moved to the owner) */
void d3sky_Destroy(D3SKY *s); /* 0x45daa0 */
void d3sky_FadeLayer(D3SKY *s, D3SKYLAYER *l, unsigned char alpha,
                     float time);                               /* 0x45d9a0 */
void d3sky_SetLayerSpeed(D3SKY *s, D3SKYLAYER *l, float speed); /* 0x45d960 */
extern D3SKY *d3_Sky;                                           /* 0x633dd4 */
extern D3COLORU
    d3sky_Colors[6];   /* 0xfb91c0, the sky colour of each day-time light set */
void d3sky_Free(void); /* 0x45db20 */
void d3sky_InitColors(void); /* 0x45dae0 */

#endif
