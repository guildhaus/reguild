/* inflate.c -- zlib interface to inflate modules
 * Copyright (C) 1995-1998 Mark Adler
 * For conditions of distribution and use, see copyright notice in zlib.h
   unit of rea 8cef7d5b (src/zlib/inflate.c); boundaries in decl/text.dcl */

#include "zutil.h"
#include "infblock.h"

struct inflate_blocks_state {
  int dummy;
}; /* for buggy compilers */

typedef enum {
  METHOD, /* waiting for method byte */
  FLAG,   /* waiting for flag byte */
  DICT4,  /* four dictionary check bytes to go */
  DICT3,  /* three dictionary check bytes to go */
  DICT2,  /* two dictionary check bytes to go */
  DICT1,  /* one dictionary check byte to go */
  DICT0,  /* waiting for inflateSetDictionary */
  BLOCKS, /* decompressing blocks */
  CHECK4, /* four check bytes to go */
  CHECK3, /* three check bytes to go */
  CHECK2, /* two check bytes to go */
  CHECK1, /* one check byte to go */
  DONE,   /* finished check, done */
  BAD
} /* got an error--stay here */
inflate_mode;

/* inflate private state */
struct internal_state {

  /* mode */
  inflate_mode mode; /* current inflate mode */

  /* mode dependent information */
  union {
    uInt method; /* if FLAGS, method byte */
    struct {
      uLong was;  /* computed check value */
      uLong need; /* stream check value */
    } check;      /* if CHECK, check values to compare */
    uInt marker;  /* if BAD, inflateSync's marker bytes count */
  } sub;          /* submode */

  /* mode independent information */
  int nowrap; /* flag for no wrapper */
  uInt wbits; /* log2(window size)  (8..15, defaults to 15) */
  inflate_blocks_statef *blocks; /* current inflate_blocks state */
};

/* 0x464fc0, server:0x10005350, resets the decompressor to the head of a new stream (counters, message, block state)
   without freeing the state; Z_OK, or Z_STREAM_ERROR for a NULL stream. */
int ZEXPORT inflateReset(z)
z_streamp z;
{
  if (z == Z_NULL || z->state == Z_NULL)
    return Z_STREAM_ERROR;
  z->total_in = z->total_out = 0;
  z->msg = Z_NULL;
  z->state->mode = z->state->nowrap ? BLOCKS : METHOD;
  inflate_blocks_reset(z->state->blocks, z, Z_NULL);
  Tracev((stderr, "inflate: reset\n"));
  return Z_OK;
}
/* 0x465010, server:0x100053a0, frees the block state and the internal_state of the stream; Z_OK, or
   Z_STREAM_ERROR when z, its state or zfree is missing. */

int ZEXPORT inflateEnd(z)
z_streamp z;
{
  if (z == Z_NULL || z->state == Z_NULL || z->zfree == Z_NULL)
    return Z_STREAM_ERROR;
  if (z->state->blocks != Z_NULL)
    inflate_blocks_free(z->state->blocks, z);
  ZFREE(z, z->state);
  z->state = Z_NULL;
  Tracev((stderr, "inflate: end\n"));
  return Z_OK;
}
/* 0x465060, server:0x100053f0, allocates internal_state and the block state of a stream for a window of w bits;
   w < 0 selects the raw (headerless) mode. Z_OK, Z_VERSION_ERROR on a zlib version mismatch,
   Z_MEM_ERROR, or Z_STREAM_ERROR for a window outside 8..15. */

int ZEXPORT inflateInit2_(z, w, version, stream_size)
z_streamp z;
int w;
const char *version;
int stream_size;
{
  if (version == Z_NULL || version[0] != ZLIB_VERSION[0] ||
      stream_size != sizeof(z_stream))
    return Z_VERSION_ERROR;

  /* initialize state */
  if (z == Z_NULL)
    return Z_STREAM_ERROR;
  z->msg = Z_NULL;
  if (z->zalloc == Z_NULL) {
    z->zalloc = zcalloc;
    z->opaque = (voidpf)0;
  }
  if (z->zfree == Z_NULL)
    z->zfree = zcfree;
  if ((z->state = (struct internal_state FAR *)ZALLOC(
           z, 1, sizeof(struct internal_state))) == Z_NULL)
    return Z_MEM_ERROR;
  z->state->blocks = Z_NULL;

  /* handle undocumented nowrap option (no zlib header or check) */
  z->state->nowrap = 0;
  if (w < 0) {
    w = -w;
    z->state->nowrap = 1;
  }

  /* set window size */
  if (w < 8 || w > 15) {
    inflateEnd(z);
    return Z_STREAM_ERROR;
  }
  z->state->wbits = (uInt)w;

  /* create inflate_blocks state */
  if ((z->state->blocks = inflate_blocks_new(
           z, z->state->nowrap ? Z_NULL : adler32, (uInt)1 << w)) == Z_NULL) {
    inflateEnd(z);
    return Z_MEM_ERROR;
  }
  Tracev((stderr, "inflate: allocated\n"));

  /* reset state */
  inflateReset(z);
  return Z_OK;
}
/* unlinked */

int ZEXPORT inflateInit_(z, version, stream_size)
z_streamp z;
const char *version;
int stream_size;
{
  return inflateInit2_(z, DEF_WBITS, version, stream_size);
}

#define NEEDBYTE                                                               \
  {                                                                            \
    if (z->avail_in == 0)                                                      \
      return r;                                                                \
    r = f;                                                                     \
  }
#define NEXTBYTE (z->avail_in--, z->total_in++, *z->next_in++)

/* 0x465170, server:0x10005500, decompresses input into z->next_out until the output buffer is full or the input ends;
   returns Z_OK, Z_STREAM_END at the end of the stream, or an error code (also sets z->msg). */
int ZEXPORT inflate(z, f)
z_streamp z;
int f;
{
  int r;
  uInt b;

  if (z == Z_NULL || z->state == Z_NULL || z->next_in == Z_NULL)
    return Z_STREAM_ERROR;
  f = f == Z_FINISH ? Z_BUF_ERROR : Z_OK;
  r = Z_BUF_ERROR;
  while (1)
    switch (z->state->mode) {
    case METHOD:
      NEEDBYTE
      if (((z->state->sub.method = NEXTBYTE) & 0xf) != Z_DEFLATED) {
        z->state->mode = BAD;
        z->msg = (char *)"unknown compression method";
        z->state->sub.marker = 5; /* can't try inflateSync */
        break;
      }
      if ((z->state->sub.method >> 4) + 8 > z->state->wbits) {
        z->state->mode = BAD;
        z->msg = (char *)"invalid window size";
        z->state->sub.marker = 5; /* can't try inflateSync */
        break;
      }
      z->state->mode = FLAG;
    case FLAG:
      NEEDBYTE
      b = NEXTBYTE;
      if (((z->state->sub.method << 8) + b) % 31) {
        z->state->mode = BAD;
        z->msg = (char *)"incorrect header check";
        z->state->sub.marker = 5; /* can't try inflateSync */
        break;
      }
      Tracev((stderr, "inflate: zlib header ok\n"));
      if (!(b & PRESET_DICT)) {
        z->state->mode = BLOCKS;
        break;
      }
      z->state->mode = DICT4;
    case DICT4:
      NEEDBYTE
      z->state->sub.check.need = (uLong)NEXTBYTE << 24;
      z->state->mode = DICT3;
    case DICT3:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 16;
      z->state->mode = DICT2;
    case DICT2:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 8;
      z->state->mode = DICT1;
    case DICT1:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE;
      z->adler = z->state->sub.check.need;
      z->state->mode = DICT0;
      return Z_NEED_DICT;
    case DICT0:
      z->state->mode = BAD;
      z->msg = (char *)"need dictionary";
      z->state->sub.marker = 0; /* can try inflateSync */
      return Z_STREAM_ERROR;
    case BLOCKS:
      r = inflate_blocks(z->state->blocks, z, r);
      if (r == Z_DATA_ERROR) {
        z->state->mode = BAD;
        z->state->sub.marker = 0; /* can try inflateSync */
        break;
      }
      if (r == Z_OK)
        r = f;
      if (r != Z_STREAM_END)
        return r;
      r = f;
      inflate_blocks_reset(z->state->blocks, z, &z->state->sub.check.was);
      if (z->state->nowrap) {
        z->state->mode = DONE;
        break;
      }
      z->state->mode = CHECK4;
    case CHECK4:
      NEEDBYTE
      z->state->sub.check.need = (uLong)NEXTBYTE << 24;
      z->state->mode = CHECK3;
    case CHECK3:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 16;
      z->state->mode = CHECK2;
    case CHECK2:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE << 8;
      z->state->mode = CHECK1;
    case CHECK1:
      NEEDBYTE
      z->state->sub.check.need += (uLong)NEXTBYTE;

      if (z->state->sub.check.was != z->state->sub.check.need) {
        z->state->mode = BAD;
        z->msg = (char *)"incorrect data check";
        z->state->sub.marker = 5; /* can't try inflateSync */
        break;
      }
      Tracev((stderr, "inflate: zlib check ok\n"));
      z->state->mode = DONE;
    case DONE:
      return Z_STREAM_END;
    case BAD:
      return Z_DATA_ERROR;
    default:
      return Z_STREAM_ERROR;
    }
#ifdef NEED_DUMMY_RETURN
  return Z_STREAM_ERROR; /* Some dumb compilers complain without this */
#endif
}
/* unlinked */

int ZEXPORT inflateSetDictionary(z, dictionary, dictLength)
z_streamp z;
const Bytef *dictionary;
uInt dictLength;
{
  uInt length = dictLength;

  if (z == Z_NULL || z->state == Z_NULL || z->state->mode != DICT0)
    return Z_STREAM_ERROR;

  if (adler32(1L, dictionary, dictLength) != z->adler)
    return Z_DATA_ERROR;
  z->adler = 1L;

  if (length >= ((uInt)1 << z->state->wbits)) {
    length = (1 << z->state->wbits) - 1;
    dictionary += dictLength - length;
  }
  inflate_set_dictionary(z->state->blocks, dictionary, length);
  z->state->mode = BLOCKS;
  return Z_OK;
}
/* unlinked */

int ZEXPORT inflateSync(z)
z_streamp z;
{
  uInt n;     /* number of bytes to look at */
  Bytef *p;   /* pointer to bytes */
  uInt m;     /* number of marker bytes found in a row */
  uLong r, w; /* temporaries to save total_in and total_out */

  /* set up */
  if (z == Z_NULL || z->state == Z_NULL)
    return Z_STREAM_ERROR;
  if (z->state->mode != BAD) {
    z->state->mode = BAD;
    z->state->sub.marker = 0;
  }
  if ((n = z->avail_in) == 0)
    return Z_BUF_ERROR;
  p = z->next_in;
  m = z->state->sub.marker;

  /* search */
  while (n && m < 4) {
    static const Byte mark[4] = {0, 0, 0xff, 0xff};
    if (*p == mark[m])
      m++;
    else if (*p)
      m = 0;
    else
      m = 4 - m;
    p++, n--;
  }

  /* restore */
  z->total_in += p - z->next_in;
  z->next_in = p;
  z->avail_in = n;
  z->state->sub.marker = m;

  /* return no joy or set up to restart on a new block */
  if (m != 4)
    return Z_DATA_ERROR;
  r = z->total_in;
  w = z->total_out;
  inflateReset(z);
  z->total_in = r;
  z->total_out = w;
  z->state->mode = BLOCKS;
  return Z_OK;
}

#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 38's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (between inflateSync and inflateSyncPoint) are ours, the
   minimum that has the fitted key (224, 1): 49 stores through p, 1 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_inflate_1(int *p, int a) {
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
  gm_GoodBld[0] = a;
}
#endif
/* Returns true if inflate is currently at the end of a block generated
 * by Z_SYNC_FLUSH or Z_FULL_FLUSH. This function is used by one PPP
 * implementation to provide an additional safety check. PPP uses Z_SYNC_FLUSH
 * but removes the length bytes of the resulting empty stored block. When
 * decompressing, PPP checks that at the end of input packet, inflate is
 * waiting for these length bytes.
 */
/* unlinked */
int ZEXPORT inflateSyncPoint(z)
z_streamp z;
{
  if (z == Z_NULL || z->state == Z_NULL || z->state->blocks == Z_NULL)
    return Z_STREAM_ERROR;
  return inflate_blocks_sync_point(z->state->blocks);
}
