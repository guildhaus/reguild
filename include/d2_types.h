/* The record types of d2.c's tables d2_WinsTbl, d2_Inputs_arr, d2_arRadios, d2_Views_jzo5, d2_Pics, d2_Objs_ptr (and the D2SURF
   they use), for the
   units that declare the tables without the rest of d2.h: types only. d2.h includes it. */
#ifndef D2_TYPES_H
#define D2_TYPES_H
#include "portable.h" /* intptr_t (D2WIN.args) */

struct IDirectDrawSurface4; /* <ddraw.h> */

struct
    TSTEXTURE; /* ts_texture.h: a texture slot, the sprites' handle (d3if_LoadSprite) */

typedef struct
    D2FADE { /* 100 bytes, d2_fadeinfo (d2_StartFade; the menu units test flags & 4) */
  unsigned int
      flags; /* 0x00, 1 = in, 2 = out, 4 = done, 8 = remove when done */
  int pad04[0x10];
  int x, y, w, h;           /* 0x44 */
  unsigned int dur;         /* 0x54 */
  unsigned int start;       /* 0x58 */
  unsigned int last;        /* 0x5c */
  struct TSTEXTURE *sprite; /* 0x60 */
} D2FADE;

#ifdef REGUILD_TARGET_tl
struct IDirect3DTexture8; /* <d3d8.h> */
struct IDirect3DSurface8;
typedef struct D2SURF { /* tl: 0x5c bytes (d2_MakeSurface tl:0x468e70 allocates 0x5c and copies 0x17 dwords), a
                           Direct3D 8 texture or image surface (src/tl/surface.c) */
  int makeFlags;     /* 0x00, d2_MakeSurface's flags (0x10: a render target, d2_BlitPartD3D tl:0x4684e0) */
  int w;             /* 0x04 */
  int h;             /* 0x08 */
  int rowbytes;      /* 0x0c, the pitch in bytes while locked (d2_LockSurface tl:0x4683ef) */
  int pitch;         /* 0x10, in pixels */
  unsigned char bpp; /* 0x14, 16 or 32 (d2_MakeSurface) */
  char pad15[3];
  int unk18;
  union {
    unsigned short *bits; /* 0x1c, the pixels while locked */
    unsigned char *bytes;
  };
  struct IDirect3DTexture8 *tex;  /* 0x20 */
  struct IDirect3DSurface8 *surf; /* 0x24, the texture's level 0, or an image surface */
  int format;                     /* 0x28, its D3DFORMAT */
  int left;                       /* 0x2c, clip rectangle */
  int top;                        /* 0x30 */
  int right;                      /* 0x34 */
  int bottom;                     /* 0x38 */
  int locked;                     /* 0x3c */
  int external;                   /* 0x40, 1: wraps a texture / surface made elsewhere */
  int manualBlit;                 /* 0x44, 1: copy by hand (d2_BlitPartMode tl:0x4688aa) */
  int refs;    /* 0x48, the TL shapes on this texture (shp: d2_BankAddShape / d2_FreeShape) */
  int memSize; /* 0x4c, the texture's bytes + 0x5c (d2_UpdateSurfaceMem tl:0x468490) */
  int valid;   /* 0x50, d2_LockSurface refuses a surface without (d2_MakeSurface: 0 for a wrapped surface) */
  int texW;    /* 0x54, the texture's size (a power of two where the card needs one) */
  int texH;    /* 0x58 */
} D2SURF;
#else
typedef struct
    D2SURF { /* 0x40 bytes, a GFX.C surface (made by d2_MakeSurface): system memory pixels or a
                DirectDraw surface; the widgets are drawn on one */
  int makeFlags; /* 0x00, the flags this surface was made with (d2_MakeSurface's, handed on
                    by d2_CopySurface so a copy is the same kind of surface) */
  int w;             /* 0x04 */
  int h;             /* 0x08 */
  int rowbytes;      /* 0x0c, pitch in bytes */
  int pitch;         /* 0x10, in pixels */
  unsigned char bpp; /* 0x14, bits per pixel */
  char pad15[3];
  int unk18;
  union {
    unsigned short *bits; /* 0x1c, pixels (system memory, or while locked) */
    unsigned char *
        bytes; /* the same pixels by byte (8 / 24-bit surfaces, row offsets in rowbytes) */
  };
  struct IDirectDrawSurface4 *DDSurface; /* 0x20 */
  int left;                              /* 0x24, clip rectangle */
  int top;                               /* 0x28 */
  int right;                             /* 0x2c */
  int bottom;                            /* 0x30 */
  int locked;                            /* 0x34 */
  int external;   /* 0x38, 1: wraps an existing DirectDraw surface (its bits are
                     DirectDraw's, nothing allocated or freed here) */
  int manualBlit; /* 0x3c, 1: blit by hand (hardware blit failed) */
} D2SURF;
#endif

typedef struct D2WIN { /* 0x3c4 bytes (tl: 0x3cc, d2_CreateWindow tl:0x461f70 steps by 0x3cc), d2_WinsTbl[0..0x60] */
  int id;              /* 0x00, own index */
#ifndef REGUILD_TARGET_tl
  short x, y, w, h;    /* 0x04 */
#else
  int x, y, w, h; /* tl:0x04, dwords (d2_CreateWindow tl:0x461f70 stores them as such); every later field is 8 bytes
                     further in the TL up to ml */
#endif
  unsigned int
      flags; /* 0x0c, 1: sprite background + 2nd surface, 2: white border, 4: framed,
                8: title bar, 0x10: text, 0x20: scroll marker, 0x40: text right,
                0x80: text spread, 0x100: text centred, 0x200: scrolls, 0x400,
                0x1000: saved background, 0x2000: grows with the text, 0x4000: fits
                the text, 0x8000, 0x10000: 3rd surface */
#ifndef REGUILD_TARGET_tl
  short ml;     /* 0x10, text margins left, */
  short mr;     /* 0x12, text margin right */
  short mt, mb; /* 0x14, top, bottom */
#else
  int ml, mr, mt, mb; /* tl:0x18, dwords (d2_CreateWindow tl:0x461f70); every later field is 0x10 bytes further in the
                         TL (objs tl:0x28, surf0 tl:0x30, text tl:0x3c, scrollY tl:0x258, parent tl:0x27c ..) */
#endif
  int *objs;    /* 0x18 */
#ifndef REGUILD_TARGET_tl
  short nobjs;  /* 0x1c, at most 0x180 */
  short pad1e;
#else
  int nobjs; /* tl:0x2c, a dword (the TL's 2D layer compares dword ptr [win + 0x2c] with 0x180, tl:0x459b09) */
#endif
  void *surf0;   /* 0x20, saved background */
  void *surf1;   /* 0x24 */
  D2SURF *surf2; /* 0x28, overlay image */
  char *text;    /* 0x2c */
  int textReset; /* 0x30, set 0 when the 'C' command clears the text (d2_DrawWindowText); no reader is
                    known, the name is a guess */
  int textPos; /* 0x34, text position of the first shown line: dragging the scroll marker sets it
                  from linePos (d2_MouseUpdate) */
  int lines[0x80]; /* 0x38, text position of each laid out line, one entry ahead: the layout (d2_DrawWindowText)
                      writes lines[firstline + n + 1], dragging the scroll marker reads lines[firstline]
                      (d2_MouseUpdate) */
  int firstline;     /* 0x238 */
  int nlines;        /* 0x23c */
  int keyidx;        /* 0x240 */
  int contentHeight; /* 0x244, height of the content */
  int scrollY;        /* 0x248, scroll offset y (the object placement reads it as a short) */
  int appliedScrollY; /* 0x24c, scroll offset y the objects are at */
  int scrollRemY;     /* 0x250, scroll y still to go */
  int scrollRemX;     /* 0x254, scroll x still to go */
  int scrollX;        /* 0x258, scroll offset x (the object placement reads it as a short) */
  int appliedScrollX; /* 0x25c, scroll offset x the objects are at */
  unsigned char
      scrollStep; /* 0x260, pixels per scroll step (d2_ScrollWindow) */
  char pad261[3];
  int visible; /* 0x264, also the scroll step of the buttons */
#ifndef REGUILD_TARGET_tl
  short
      drawFrames; /* 0x268, 2 after the window is created (d2_CreateWindow) or its text grew (io_PrintText); == 1 with flags 0x1000 also draws it to d2_BackSurf (a reasoned guess: the windows' D2OBJ.drawFrames) */
  short pad26a;
#else
  int drawFrames; /* tl:0x278, a dword (d2_CreateWindow tl:0x461f70 stores 2) */
#endif
  int parent; /* 0x26c, object of the window */
  int backgroundState; /* 0x270, the window background's save/restore state, decremented after every
                          draw: 2: this draw copies the window's area from the screen into surf0
                          (save), 1: the next draw copies it back (restore), 0: nothing pending.
                          d2_CreateWindow starts at 1; the writer of 2 is outside the drafted
                          sources */
  int spareObj; /* 0x274, -1 at creation like the window's object slots scrollBar / cornerObj /
                   extraObj (d2_CreateWindow); no reader is known, the role is a guess */
  int frame;  /* 0x278, frame picture */
#ifndef REGUILD_TARGET_tl
  short font; /* 0x27c */
  char pad27e[2];
#else
  int font; /* tl:0x28c, a dword (d2_CreateWindow tl:0x461f70) */
#endif
  int active; /* 0x280 */
  intptr_t args
      [0x40]; /* 0x284, parameters of the text commands ("%l" "%t" "%m" "%i" tokens of io_PrintText; "%t" a text id or a string) */
  int nargs;  /* 0x384, args used */
  int bgpic;  /* 0x388, tiled background picture, -1 = none */
  int tileBackground; /* 0x38c, 1: the background is the tiled d2_BackgroundTile */
  struct TSTEXTURE *spr;      /* 0x390, background texture (d3if_LoadSprite) */
  float alpha;                /* 0x394 */
  int padl, padt, padr, padb; /* 0x398 */
  int btnup;                  /* 0x3a8, scroll buttons / bar, -1: none */
  int btndown;                /* 0x3ac */
  int bar;                    /* 0x3b0 */
  int sizedObjCount; /* 0x3b4, number of objects when the buttons were sized (0: resize next draw) */
#ifndef REGUILD_TARGET_tl
  int scrollBar; /* 0x3b8, scroll bar (slider object), -1: none */
  int cornerObj; /* 0x3bc, child object outside objs; when set, the top-left corner piece is not drawn; -1: none */
  int extraObj; /* 0x3c0, second child object outside objs (like scrollBar); -1: none */
#else
  /* tl: btnup / btndown / bar tl:0x3b8..0x3c0 (d2_CreateWindow tl:0x461f70 sets the three to -1), sizedObjCount
     tl:0x3c4 (d2_RemoveObj tl:0x45e930 clears it), then one dword to the end (0x3cc): the TL's D2WIN has no room for
     scrollBar, cornerObj and extraObj, and no TL code of the 2D layer (tl:0x459000..0x46c000) reads tl:0x3c8:
     ai_OpenTownMap stores the town map picture rt_MapSurface there (tl:0x595826; the name is ours) */
  void *bgImage;
#endif
} D2WIN;

typedef struct D2INPUT { /* 0x160 bytes, d2_Inputs_arr[1..0x7f] */
  int id;                /* 0x00 */
  int x;                 /* 0x04 */
  int y;                 /* 0x08 */
  int unk0c;
  int w;                 /* 0x10 */
  int h;                 /* 0x14 */
  int maxval;            /* 0x18 */
  int minval;            /* 0x1c, lower bound of the value */
  int frameY;            /* 0x20, y of the frame drawn by d2_DrawFrame */
  unsigned char ndigits; /* 0x24 */
  char pad25[3];
  unsigned int flags; /* 0x28 */
  char text[0x100];   /* 0x2c */
  int value;          /* 0x12c */
  int used;           /* 0x130 */
  int obj;            /* 0x134, index into d2_Objs_ptr */
  int font;           /* 0x138 */
  int icon;           /* 0x13c, -1: none */
  int mult;           /* 0x140 */
  int step; /* 0x144, reasoned guess: the step of a value change, beside mult (only d2_OpenInput
               sets it, to 1; no reader in the original's code) */
  int firstTextId;   /* 0x148 */
  int currentTextId; /* 0x14c */
  int textCount;     /* 0x150 */
  char *buf;         /* 0x154 */
  int buflen;        /* 0x158 */
  int maxw;          /* 0x15c */
} D2INPUT;

typedef struct D2RADIO { /* 0x8c bytes, a radio button group, d2_arRadios[8] */
  int flags; /* 0x00, bit 0: the pointer selects only on a mouse release (dm_L.lup) */
  int n;          /* 0x04, number of objects, 0 = free */
  int sel;        /* 0x08, selected one, -1 = none */
  int objs[0x20]; /* 0x0c */
} D2RADIO;

typedef struct
    D2VIEW { /* 0x2ac bytes, a 3D view whose textures show windows, d2_Views_jzo5[0x30] */
  int id;         /* 0x00, own view index (set in d2_Open) */
  int wins[0x60]; /* 0x004 */
  int nwins;      /* 0x184 */
  int viewX,
      viewY; /* 0x188 / 0x18c, the view's drawing origin: subtracted from a window's /
                object's screen coordinates to place its shape in the view's image
                (d2_RedrawView); no writer is drafted in d2.c */
  int active;   /* 0x190 */
  int firstObj; /* 0x194, d2_HighestObj - 1 when the view was opened */
  int loaded;   /* 0x198, its two surfaces exist (D2VIEW.loaded) */
  int shown; /* 0x19c, the view is displayed (d2_OpenForm / d2_EnableViewObjects) */
  int enabled; /* 0x1a0, its objects are enabled (d2_SetViewEnabled) */
  D2SURF *
      viewSurf; /* 0x1a4, the composed view surface (blitted to the DD surface); d2_RestoreShapes
                   restores the saved background into it */
  D2SURF *
      texSurf; /* 0x1a8, the two view textures stacked on one surface, the surface the shapes
                  were drawn on */
#ifdef REGUILD_TARGET_tl
  /* tl:0x1ac / 0x1b0, 0x2bc bytes in all (d2_GetViewWin tl:0x4659f0 steps 0x2bc from tl:0xfdd5a0): the TL
     keeps a texture surface for each of the two view surfaces; d2_ClearViewTextures tl:0x464840 copies
     each one's Direct3D texture (D2SURF tl:0x20) into viewSurf / texSurf, d2_FillViewTextures tl:0x4648b0
     copies the named textures into them (names ours) */
  D2SURF *viewTex;
  D2SURF *texTex;
#endif
  char tex1[0x40]; /* 0x1ac (tl: 0x1b4) */
  char tex2[0x40]; /* 0x1ec (tl: 0x1f4) */
#ifdef REGUILD_TARGET_tl
  char pad22c[0x80]; /* tl:0x234 (d2_OpenForm's strcpy, tl:0x4645e4) */
  /* tl:0x2b4 / 0x2b8, the Direct3D textures of the top and bottom page sv_OpenBook (tl:0x51d6e6 /
     0x51d749) gives the view (names ours) */
  struct IDirect3DTexture8 *pageTex[2];
#else
  char pad22c[0x80];
#endif
} D2VIEW;

typedef struct
    D2PIC { /* 0x54 bytes, one picture of the archive; d2_Pics has 0x800 */
  char name[0x30];
  int offset;           /* 0x30, file offset of the data */
  void *data;           /* 0x34, NULL = not loaded */
  int size;             /* 0x38 */
  int type;             /* 0x3c, 5 and 8 = frame of another picture */
  int refs;             /* 0x40, reference count (0 = may be dropped) */
  unsigned int flags;   /* 0x44, 1 = locked, 2 = relative to d2_PicBase */
  unsigned int lastuse; /* 0x48 */
  int base;             /* 0x4c, picture holding the data of a frame */
  short w;              /* 0x50 */
  short h;              /* 0x52 */
} D2PIC;

typedef struct
    D2OBJ { /* 0x2ec bytes (tl: 0x2f4, d2_CreateSlider tl:0x45c670 indexes by 63 * 12), d2_Objs_ptr has 0x2ff:
               pictures, inputs, sliders, buttons */
  int id;           /* 0x00, own index */
  int used;         /* 0x04 */
  int pic;          /* 0x08, index into d2_Pics */
  void *data;       /* 0x0c, picture data / sprite set / input */
#ifndef REGUILD_TARGET_tl
  short x, y, w, h; /* 0x10 */
#else
  int x, y, w, h; /* tl:0x10, dwords (d2_CreateSlider tl:0x45c670 stores them as such) */
#endif
  int type;         /* 0x18 (tl: 0x20) */
#ifndef REGUILD_TARGET_tl
  short
      drawFrames; /* 0x1c, frames left to draw: 2 right after creation (the first draw
                     also goes to the back buffer), 1 normal, 0 stops */
  short clipx0, clipx1; /* 0x1e */
  short clipy0, clipy1; /* 0x22 */
  short pad26;
#else
  int drawFrames;       /* tl:0x24, a dword (d2_CreateWindow tl:0x461f70 stores 2 into its frame objects) */
  int clipx0, clipx1;   /* tl:0x28, dwords (d2_CreateSlider tl:0x45c670): every later field is 0x10 bytes further in
                           the TL (checked tl:0x38, checkable tl:0x58, centred tl:0x6c, style tl:0x1d0, icon tl:0x1e4) */
  int clipy0, clipy1;   /* tl:0x30 */
#endif
  int checked; /* 0x28, the checkbox / radio state (d2_SetObjValue / d2_GetObjValue), a click toggles it */
  int highlighted; /* 0x2c, 1: drawn in the highlight colour */
  D2WIN *win;      /* 0x30 */
  int unk34;
  int disabled; /* 0x38, 1: the object does not take the mouse */
  int clickDisabled; /* 0x3c, 1: not clickable right now (set with greyed by d2_SetObjEnabled /
                        d2_EnableViewObjects: the view or scroll button is inactive) */
  D2VIEW *
      buf; /* 0x40, the view the object is drawn into (its shapes and the loaded / shown
              state, d2_AddShape); 0: none */
  int textShadow; /* 0x44, 1: the object's text is drawn with a shadow (d2_DrawTextBox flag 4) */
  int checkable; /* 0x48, nonzero: a checkbox / radio button, its state is in checked and a
                    click toggles it (d2_SetObjValue); not 'interactive' */
  int interactive; /* 0x4c, nonzero: takes mouse clicks and highlighting (sliders,
                      type 9 dialogs, text 'b' buttons, type 8 pictures) */
  int greyed; /* 0x50, 1: drawn in the inactive colour 9 / flags 9 (set with
                 clickDisabled) */
  int hitTestable; /* 0x54, nonzero: takes part in the hit test even when not
                      interactive / checkable (only reader known, writer in the original) */
  int darkened; /* 0x58, nonzero: the picture is drawn half dark (d2_DrawShapeHalfDark) instead of
                   plainly, unless highlighted (d2_DrawObjects) */
  int centred;  /* 0x5c, centred (d2_CenterObj) */
  int rightAligned; /* 0x60, 1: the object's text is right aligned (d2_DrawTextBox flag 0x10) */
  int dirty;  /* 0x64 */
  int hidden; /* 0x68, nonzero: skipped by the window's text layout and not
                 drawn by the text-case (an input / link object in the text draws itself) */
  unsigned char shadowX,
      shadowY; /* 0x6c, shadow offset x / y (drawn at x + shadowX) */
  signed char
      noFrameInset; /* 0x6e, nonzero: the frame borders of the object's windows (flag 4) are not taken off
                       its clip rectangle (d2_DrawObjects) */
  char pad6f;
  int picScale; /* 0x70, picture scale: 0 / 1 / -1 draw unscaled, > 1 larger, < -1 smaller (d2_ScaleObject) */
#ifndef REGUILD_TARGET_tl
  short font;   /* 0x74 */
  short pad76;
#else
  int font; /* tl:0x84, a dword (d2_CreateSlider tl:0x45c670, the dialogs' `.font = 0x54` store dwords) */
#endif
  union {
    int input; /* 0x78, input index / picture shift / animation / window */
    char *
        text; /* 0x78, of a text object (type 0x43): its 0x101-byte text (mem_Alloc, "d2:ShowTxt") */
  };
  /* 0x7c (tl: 0x8c), 0x144 bytes up to style: the per-kind data, one full record per object kind */
  union {
    struct {
      char text[0x40];      /* 0x7c, a picture / button / text box's text (d2_SetCaption: 0x3f bytes) */
      char caption[0x100];  /* 0xbc (tl: 0xcc), caption of a picture / button object */
      int capfont;          /* 0x1bc (tl: 0x1cc), its font (0: default) */
    };
    unsigned short *raw; /* 0x7c, 16-bit pixels of a raw object (d2_OpenRaw; tl: its D2SURF) */
    struct {
      int value;    /* 0x7c */
      int min;      /* 0x80 */
      int max;      /* 0x84 */
      int flags;    /* 0x88 */
      int len;      /* 0x8c, track length in pixels */
      int value2;   /* 0x90 */
      int firstPic; /* 0x94, first picture of the slider (its end cap) */
#ifndef REGUILD_TARGET_tl
      void *img;    /* 0x98, track image (surface); the TL's slider keeps none (d2_OpenSlider stores value ..
                       firstPic at tl:0x8c..0xa4 and nothing at tl:0xa8) */
#endif
      char label[0x40]; /* 0x9c (tl: 0xa8, d2_SetLabel tl:0x45c500) */
#ifndef REGUILD_TARGET_tl
      char list[0xe4];  /* 0xdc, "a|b|c|" */
#else
      char list[0xe8];  /* tl:0xe8 (d2_SetList tl:0x45c530) */
#endif
    } s; /* a slider */
    struct {
      char *pos;        /* 0x7c, where its text is in the window's text (d2_DrawWindowText 'l') */
      char text[0x40];  /* 0x80 (tl: 0x90), its text (d2_CreateWinCaption) */
      int insertedLen;  /* 0xc0 (tl: 0xd0), length of the text this object last inserted into the window
                           text (d2_ReplaceInputText removes it again before the next) */
    } wcap; /* a caption in a window's text (d2_CreateWinCaption) */
  } u;
  int style;    /* 0x1c0 */
  int picW;     /* 0x1c4, whole picture width (o->w / h are the frame's) */
  int picH;     /* 0x1c8, whole picture height */
  int captionX; /* 0x1cc, caption / text x offset, -1: default */
  int captionY; /* 0x1d0, caption / text y offset, -1: default */
  int icon;     /* 0x1d4, -1: none */
  int iconx;    /* 0x1d8 */
  int icony;    /* 0x1dc */
  int winIndex; /* 0x1e0, index of the window that owns the object */
  float
      fillFraction; /* 0x1e4, 0: not a fill object; else the fill factor of the picture: the
                       part below (1 - fillFraction) * h is clipped away (so 1.0 leaves only the
                       top edge) and the value drawn under the picture is fillFraction * 100
                       percent */
#ifndef REGUILD_TARGET_tl
  char pad1e8[0xf8];
#else
  char pad1e8[0xf4]; /* tl:0x1f8..0x2ec */
#endif
  signed char hilo; /* 0x2e0 (tl: 0x2ec, read by tl:0x466f7c) */
  signed char hihi; /* 0x2e1 */
  short pad2e2;
#ifndef REGUILD_TARGET_tl
  int scale; /* 0x2e4 */
#endif
  /* tl: no scale between hihi and user (user tl:0x2f0: ai_BuildTownMap, the dialogs); where the TL keeps the
     slider's value scale, if anywhere, is open */
  void *
      user; /* 0x2e8, unused by d2: a dialog keeps its own record of the object here
               (mission's mission type, menu's gypsy row) */
} D2OBJ;

/* declpad_*: not from the original, the prefix marks them. They keep the declaration count (notes/vc6/declarations.md,
   period 64) of every unit that includes this header as before: D2OBJ's per-kind records at 0x7c (u: the text /
   caption one, raw, the slider s with label and list, the window caption wcap) are one declaration fewer than the
   former u and the overlay union at 0x9c (label / list, pad9c + caption + capfont, pad9c2 + insertedLen) were;
   declpad_d2win_*: D2WIN's plain lines[0x80], scrollY and scrollX are 8 declarations fewer than the line0 / lines /
   linePos and int / short overlay unions were. Never defined nor used. */
extern int declpad_d2obj_00;
extern int declpad_d2win_00;
extern int declpad_d2win_01;
extern int declpad_d2win_02;
extern int declpad_d2win_03;
extern int declpad_d2win_04;
extern int declpad_d2win_05;
extern int declpad_d2win_06;
extern int declpad_d2win_07;

#pragma pack(push, 1)
typedef struct
    D2KEY { /* unused: the colour keys are 3-byte D2COLKEYs (shp.h; with this pad byte VC6
               reads r + g as one dword instead of the original's gb word). Kept because
               sv_t's ai_TutorialInitChapter2 / 3 are tie-break sensitive to this header's
               type set (removing it, a forward typedef or the 3-byte body here each move
               them off byte) */
  unsigned char r;
  unsigned short gb; /* 0x01 */
  unsigned char pad;
} D2KEY;
#pragma pack(pop)

#endif
