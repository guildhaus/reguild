struct D2SHP;
struct D2SURF;
/* Declarations of unk_47ab30.c (0x47ab30..0x47c5e0, the shape ("shp") part of D2.C): grabbing a rectangle of a
   surface into a run-length coded shape, clipped drawing of shapes, shape conversion between 8 / 16 / 24 bit.
   d2.h lacks these. Names are ours. */
#ifndef UNK_47AB30_H
#define UNK_47AB30_H
#include "d2_types.h" /* D2SURF */
#include "d3.h"       /* the D3 records and typedefs this header names */
struct D2RGB;

#pragma pack(push, 1)
typedef struct
    D2SHP { /* a shape: this 0x32 byte header, then the lines (s + 1): plain rows of pixels
               (nruns == -1), or per line an unsigned int run count followed by its runs,
               each two unsigned ints (skip in bytes, n) and n pixels */
  unsigned int size; /* 0x00, bytes used */
  unsigned short x0, w, y0,
      h;              /* 0x04, bounding box (w, h = right / bottom + 1) */
  unsigned char type; /* 0x0c, 0 = 8 bit, 1 = 16 bit, 2 = 24 bit */
  unsigned char
      mode; /* 0x0d, 0 = copy, 1 = half dark (d2_ShpBlit16HalfDark / 47bec0), 2, 3 */
  unsigned short ax0, ay0, ax1, ay1; /* 0x0e */
  union {
    struct {
      unsigned short bx0, by0, bx1, by1;
    }; /* 0x16, marker points (colours at 0x5fed74 / 0x5fed78) */
    struct { /* a glyph of a font (a bank of glyphs, d2_GetFrame) */
      unsigned short kern; /* 0x16, overlap with the previous glyph */
      unsigned short pad18;
      unsigned short adv; /* 0x1a, advance */
    };
  };
  char pad1e[8];
  int nruns;   /* 0x26, number of runs, -1 = plain rows */
  int lineoff; /* 0x2a, offset of the table of line offsets */
  int npix;    /* 0x2e, number of pixels in the runs */
} D2SHP;       /* 0x32 */

typedef struct
    D2RUN { /* a run of a shape line (D2SHP): this header, then its n pixels */
  unsigned int
      skip; /* 0x00, the gap before the pixels, in bytes of the shape's depth */
  unsigned int n; /* 0x04, number of pixels */
} D2RUN;

typedef struct
    D2BANK {   /* a bank of shapes: this 0x845 byte header, then the shapes */
  char tag[8]; /* 0x00, "SHAPBANK" (d2_BankAppendShape) */
  signed char
      version; /* 0x08, 1 (d2_BankAppendShape writes it; the name is a reasoned guess) */
  char pad09;
  char name
      [0x20]; /* 0x0a, the bank's name (the "Bank:%s" of the invalid shape number message);
                 the length is the room to n */
  unsigned short n;    /* 0x2a, number of shapes */
  unsigned short w, h; /* 0x2c, widest / highest shape added */
  int size;            /* 0x30 */
  unsigned char
      kind; /* 0x34, the depth of the shapes: 0 = 8 bit, 1 = 16 bit, 2 = 24 bit (D2SHP.type; a
               loaded bank of another depth than d2_PalDepth is converted) */
  char pad35[9];
  int pal; /* 0x3e */
  char pad42;
  unsigned short npal; /* 0x43 */
  int offs
      [0x100]; /* 0x45, offsets of the shapes (at most 0xff, d2_BankAppendShape) */
  unsigned char palette
      [0x100]
      [4]; /* 0x445, the colours of an 8 bit bank (d2_BankSetPalette: d2_PaletteBuf) */
} D2BANK;

typedef struct
    D2COLKEY { /* a colour key: the 3 compared bytes r, g, b (3 bytes, no padding: the shape
                  grabbers load gb as one word, mov ax, word [key+1], which VC6 does only
                  when the object is no 4-byte container; with a pad byte it loads r + g as
                  one dword and b as a byte) */
  unsigned char r;
  union {
    unsigned short gb; /* 0x01, g in the low byte, b in the high one */
    struct {
      unsigned char g; /* 0x01 */
      unsigned char b; /* 0x02 */
    };
  };
} D2COLKEY; /* 0x03 */
#pragma pack(pop)

extern D2COLKEY d2_TransparentColour;    /* 0x6f0454 */
extern D2COLKEY d2_EndMarkerColour;      /* 0x5fed74 */
extern D2COLKEY d2_StartMarkerColour;    /* 0x5fed78 */
extern unsigned char d2_PaletteBuf[256][4]; /* 0xf8a120, palette */
extern unsigned short *d2_ShpLightTable; /* 0x6f0460, colour table */
extern int d2_SurfPitch;                 /* 0x5fed84 */
extern int d2_LightTableExt;        /* 0xf8a630 */

void d2_SetLineTable(int *lines, D2SHP *s); /* 0x479f10 */
struct D2SHP *d2_GrabShape24Runs(int x, int y, int w, int h, unsigned char *pix,
                                 unsigned char flag,
                                 unsigned short pitch); /* 0x479f40 */
struct D2SHP *d2_GrabShape24NoRuns(int x, int y, int w, int h,
                                   unsigned char *pix, unsigned char flag,
                                   unsigned short pitch); /* 0x47a460 */
struct D2SHP *d2_GrabShape16Runs(int x, int y, int w, int h,
                                 unsigned short *pix, unsigned char flag,
                                 unsigned short pitch); /* 0x47a7d0 */
void d2_ShpBlit16ClipY(
    int x, int y, void *bits,
    D2SHP *s); /* 0x47cf00, 16 bit shape, clipped top / bottom */
void d2_ShpBlit16ClipXY(
    int x, int y, void *bits,
    D2SHP *s); /* 0x47d210, 16 bit shape, clipped left / right too */
void d2_ShpBlit8(int x, int y, void *bits, D2SHP *s);     /* 0x47d600 */
void d2_ShpBlit8To16(int x, int y, void *bits, D2SHP *s); /* 0x47d710 */
int d2_BankAppendShape(D2SHP *s, D2BANK *bank);           /* 0x47c610 */

D2SHP *d2_GrabShape16NoRuns(int x, int y, int w, int h, unsigned short *src,
                            unsigned char mode, unsigned short pitch);
D2SHP *d2_GrabShape8Runs(int x, int y, int w, int h, unsigned char *src,
                         unsigned char mode, unsigned short pitch);
struct D2SHP *d2_GrabShape(int x, int y, int w, int h, struct D2SURF *surf,
                           unsigned char mode, char grab8);
int d2_ShpBlit16Scaled(int x, int y, struct D2SURF *surf, struct D2SHP *s,
                       unsigned char n);
int d2_ShpBlit16ScaledLit(int x, int y, struct D2SURF *surf, struct D2SHP *s,
                          unsigned char n);
void d2_ShpBlit16HalfDark(unsigned int x, unsigned int y, D2SURF *surf,
                          D2SHP *s);
void d2_ShpBlit16Rows(int x, int y, D2SURF *surf, D2SHP *s);
int d2_ShpBlit(int x, int y, D2SURF *surf,
               D2SHP *s); /* 0x47bd70, draws a shape by its type */
D2SHP *d2_ShpConvert8To16(D2SHP *s);
D2SHP *d2_ShpConvert24To16(D2SHP *s);
void *d2_ShpConvertTo16(D2SHP *s, int p);

/* views of gfx.c functions (unk_479610.h until layout 2026-10-22; gfx.h declares 0x478930 / 0x478960 with
   char * / D2RGB * parameters) */
struct D2SURF *d2_CopySurface(struct D2SURF *surf); /* 0x479780 */
int d2_MakeLightTable(signed char add);             /* 0x479d00 */

/* declared in other units' headers before (moved to the owner) */
extern unsigned char shp_NBlit;                          /* 0xf8a648 */
extern unsigned int d2_dwHighBitMask32;                   /* 0xf8a640 */
extern unsigned int d2_LastAnimTick;                    /* 0x6f0464 */
extern unsigned int d2_Mode5Color;                     /* 0xf8a638 */
extern int d2_ShpRowGap;                                /* 0xf8a114 */
extern int d2_ShpRowX;                                  /* 0xf8a110 */
extern int d2_ShpXVal;                                     /* 0xf8a108 */
extern int d2_ShpYVal;                                     /* 0xf8a10c */
int d2_BankSetPalette(D2BANK *bank, void *pal);         /* 0x47c5e0 */
extern unsigned int d2_BlitHeight;                           /* 0xf8a63c */
void d2_StepAnims(void);                                /* 0x47cb90 */
int d2_SetColourFormat(int external, int paletteDepth); /* 0x479df0 */
void d2_SetMode5Colour(unsigned char r, unsigned char g,
                       unsigned char b); /* 0x47ca10 */
int d2_StartAnim(short x, short y, D2BANK *data,
                 unsigned char z); /* 0x47cd20 */
int d2_DrawShape(int x, int y, D2SURF *surf, D2BANK *pic,
                 unsigned char i);                   /* 0x47c6f0 */
void d2_SetClipRect(int x0, int y0, int x1, int y1); /* 0x47cb40 */
void *d2_BankConvertTo16(D2BANK *pic, int a, int b); /* 0x47c410 */
void d2_DrawAnim(int n, D2SURF *surf);               /* 0x47cdb0 */
int d2_DrawShapeHalfDark(int x, int y, D2SURF *surf, D2BANK *pic,
                         char i); /* 0x47c770 */
int d2_DrawShapeMode2(int x, int y, D2SURF *surf, D2BANK *pic,
                      unsigned char i); /* 0x47c970 */
int d2_DrawShapeMode3(int x, int y, D2SURF *surf, D2BANK *pic,
                      char i); /* 0x47cae0 */
int d2_DrawShapeMode5(int x, int y, D2SURF *surf, D2BANK *pic,
                      unsigned char i); /* 0x47ca40 */
int d2_DrawShapeScaled(int x, int y, D2SURF *surf, D2BANK *pic, char i,
                       signed char mode, int on);           /* 0x47c830 */
void d2_FillRect(int x, int y, int w, int h, D2SURF *surf); /* 0x47ce60 */
void d2_FreeAnim(int n);                                    /* 0x47ce30 */
void d2_FreeLightTable(void);                               /* 0x479ee0 */
D2SHP *d2_GetFrame(D2BANK *pic, short i);                   /* 0x47cb70 */
void d2_SetBlitParams(void *dst, void *src, void *mask, short w, short h,
                      short n); /* 0x47ced0 */

#endif
