/* inffast.c -- process literals and length/distance pairs fast
 * Copyright (C) 1995-1998 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
   unit of rea 8cef7d5b (src/zlib/inffast.c); boundaries in decl/text.dcl */

#include "zutil.h"
#include "inftrees.h"
#include "infblock.h"
#include "infcodes.h"
#include "infutil.h"
#include "inffast.h"

struct inflate_codes_state {
  int dummy;
}; /* for buggy compilers */

/* simplify the use of the inflate_huft type with some defines */
#define exop word.what.Exop
#define bits word.what.Bits

/* macros for bit input with no checking and for returning unused bytes */
#define GRABBITS(j)                                                            \
  {                                                                            \
    while (k < (j)) {                                                          \
      b |= ((uLong)NEXTBYTE) << k;                                             \
      k += 8;                                                                  \
    }                                                                          \
  }
#define UNGRAB                                                                 \
  {                                                                            \
    c = z->avail_in - n;                                                       \
    c = (k >> 3) < c ? k >> 3 : c;                                             \
    n += c;                                                                    \
    p -= c;                                                                    \
    k -= c << 3;                                                               \
  }

/* Called with number of bytes left to write in window at least 258
   (the maximum string length) and number of input bytes available
   at least ten.  The ten bytes are six bytes for the longest length/
   distance pair plus four bytes for overloading the bit buffer. */

/* 0x464c60, server:0x10004ff0, decodes literals and copies while input and window space allow */
int inflate_fast(bl, bd, tl, td, s, z)
uInt bl, bd;
inflate_huft *tl;
inflate_huft *td; /* need separate declaration for Borland C++ */
inflate_blocks_statef *s;
z_streamp z;
{
  inflate_huft *t; /* temporary pointer */
  uInt e;          /* extra bits or operation */
  uLong b;         /* bit buffer */
  uInt k;          /* bits in bit buffer */
  Bytef *p;        /* input data pointer */
  uInt n;          /* bytes available there */
  Bytef *q;        /* output window write pointer */
  uInt m;          /* bytes to end of window or read pointer */
  uInt ml;         /* mask for literal/length tree */
  uInt md;         /* mask for distance tree */
  uInt c;          /* bytes to copy */
  uInt d;          /* distance back to copy from */
  Bytef *r;        /* copy source pointer */

  /* load input, output, bit values */
  LOAD

      /* initialize masks */
      ml = inflate_mask[bl];
  md = inflate_mask[bd];

  /* do until not enough input or output space for fast loop */
  do { /* assume called with m >= 258 && n >= 10 */
    /* get literal/length code */
    GRABBITS(20) /* max bits for literal/length code */
    if ((e = (t = tl + ((uInt)b & ml))->exop) == 0) {
      DUMPBITS(t->bits)
      Tracevv((stderr,
               t->base >= 0x20 && t->base < 0x7f
                   ? "inflate:         * literal '%c'\n"
                   : "inflate:         * literal 0x%02x\n",
               t->base));
      *q++ = (Byte)t->base;
      m--;
      continue;
    }
    do {
      DUMPBITS(t->bits)
      if (e & 16) {
        /* get extra bits for length */
        e &= 15;
        c = t->base + ((uInt)b & inflate_mask[e]);
        DUMPBITS(e)
        Tracevv((stderr, "inflate:         * length %u\n", c));

        /* decode distance base of block to copy */
        GRABBITS(15); /* max bits for distance code */
        e = (t = td + ((uInt)b & md))->exop;
        do {
          DUMPBITS(t->bits)
          if (e & 16) {
            /* get extra bits to add to distance base */
            e &= 15;
            GRABBITS(e) /* get extra bits (up to 13) */
            d = t->base + ((uInt)b & inflate_mask[e]);
            DUMPBITS(e)
            Tracevv((stderr, "inflate:         * distance %u\n", d));

            /* do the copy */
            m -= c;
            if ((uInt)(q - s->window) >= d) /* offset before dest */
            {                               /*  just copy */
              r = q - d;
              *q++ = *r++;
              c--; /* minimum count is three, */
              *q++ = *r++;
              c--; /*  so unroll loop a little */
            } else /* else offset after destination */
            {
              e = d - (uInt)(q - s->window); /* bytes from offset to end */
              r = s->end - e;                /* pointer to offset */
              if (c > e)                     /* if source crosses, */
              {
                c -= e; /* copy to end of window */
                do {
                  *q++ = *r++;
                } while (--e);
                r = s->window; /* copy rest from start of window */
              }
            }
            do { /* copy all or what's left */
              *q++ = *r++;
            } while (--c);
            break;
          } else if ((e & 64) == 0) {
            t += t->base;
            e = (t += ((uInt)b & inflate_mask[e]))->exop;
          } else {
            z->msg = (char *)"invalid distance code";
            UNGRAB
            UPDATE
            return Z_DATA_ERROR;
          }
        } while (1);
        break;
      }
      if ((e & 64) == 0) {
        t += t->base;
        if ((e = (t += ((uInt)b & inflate_mask[e]))->exop) == 0) {
          DUMPBITS(t->bits)
          Tracevv((stderr,
                   t->base >= 0x20 && t->base < 0x7f
                       ? "inflate:         * literal '%c'\n"
                       : "inflate:         * literal 0x%02x\n",
                   t->base));
          *q++ = (Byte)t->base;
          m--;
          break;
        }
      } else if (e & 32) {
        Tracevv((stderr, "inflate:         * end of block\n"));
        UNGRAB
        UPDATE
        return Z_STREAM_END;
      } else {
        z->msg = (char *)"invalid literal/length code";
        UNGRAB
        UPDATE
        return Z_DATA_ERROR;
      }
    } while (1);
  } while (m >= 258 && n >= 10);

  /* not enough input or output--restore pointers and return */
  UNGRAB
  UPDATE
  return Z_OK;
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 37's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after inflate_fast, the unit's last
   function) are ours, the minimum that has the fitted key (48, 6):
   6 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_inffast_1(int *p, int a) {
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
}
/* removed by /OPT:REF, not in the image: one of round 37's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after inflate_fast, the unit's last
   function) are ours, the minimum that has the fitted key (272, 25):
   37 stores through p, 25 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_inffast_2(int *p, int a) {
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
}
#endif
