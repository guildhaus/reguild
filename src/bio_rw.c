/* bio_rw: the functions 0x00401180..0x00401410 of the original, split from bio
   unit 0x00401180..0x00401410, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bio.h"
#include "bio_rw.h"
#include "mem.h"
#include "err.h"

extern const unsigned int bio_CrcTable[256];

/* 0x401180, reads one byte */

void bio_rd_c(VFSFILE *f, char *c) { vfs_fread(c, 1, 1, f); }
/* 0x4011a0, reads a zero-terminated string byte by byte (including the terminator) into s */

void bio_rd_s(VFSFILE *f, char *s) {
  int i = 0;

  do {
    bio_rd_c(f, s + i);
    i++;
  } while (s[i - 1] != 0);
}
/* 0x4011d0, reads a 4-byte value */

void bio_rd_i(VFSFILE *f, void *i) { vfs_fread(i, 4, 1, f); }
/* 0x4011f0, writes one byte */

void bio_wr_c(VFSFILE *f, unsigned char c) { vfs_fwrite(&c, 1, 1, f); }
/* 0x401210, writes a string with its terminator */

void bio_wr_s(VFSFILE *f, char *s) { vfs_fwrite(s, strlen(s) + 1, 1, f); }
/* 0x401240, writes a 4-byte value */

void bio_wr_i(VFSFILE *f, int i) { vfs_fwrite(&i, sizeof(i), 1, f); }
/* unlinked, removed by /OPT:REF: the first float to int conversion of the game (LIBC's fpinit.obj and ftol.obj,
   loaded right after bio's strrchr, before udp's fprintf): reads a 4-byte float and returns it times scale as an
   int (a fixed-point value) */
int bio_rd_fi(VFSFILE *f, float scale) {
  float x;

  vfs_fread(&x, sizeof(x), 1, f);
  return (int)(x * scale);
}
/* 0x401260, reads three 4-byte values (a vector, as raw bits) */

void bio_rd_v3(VFSFILE *f, void *v) {
  int *w = v;
  bio_rd_i(f, w);
  bio_rd_i(f, w + 1);
  bio_rd_i(f, w + 2);
}
/* 0x401290, reads four 4-byte values */

void bio_rd_v4(VFSFILE *f, void *v) {
  int *w = v;
  bio_rd_i(f, w);
  bio_rd_i(f, w + 1);
  bio_rd_i(f, w + 2);
  bio_rd_i(f, w + 3);
}
/* 0x4012d0, writes three 4-byte values */

void bio_wr_v3(VFSFILE *f, const void *v) {
  const int *w = v;
  bio_wr_i(f, w[0]);
  bio_wr_i(f, w[1]);
  bio_wr_i(f, w[2]);
}
/* 0x401300, writes four 4-byte values */

void bio_wr_v4(VFSFILE *f, const void *v) {
  const int *w = v;
  bio_wr_i(f, w[0]);
  bio_wr_i(f, w[1]);
  bio_wr_i(f, w[2]);
  bio_wr_i(f, w[3]);
}
/* tl:0x401320, writes a float's 4 bytes; the same code as bio_wr_i, so LINK folds the two (/OPT:ICF). Its place is
   the TL's image's: there the pair's survivor lies here, between bio_wr_v4 and bio_wr_array (tl:0x4012e0 / 0x401340),
   and nothing between bio_wr_s and bio_rd_v3; the exe keeps bio_wr_i (0x401240) and folds this one, so the original's
   calls of it point there (d3_SaveScene pushes the float globals with integer moves) */
void bio_wr_f(VFSFILE *f, float x) { vfs_fwrite(&x, sizeof(x), 1, f); }
/* 0x401340, writes an array: element count, element size, then the data */

void bio_wr_array(VFSFILE *f, int size, int n, void *data) {
  bio_wr_i(f, n);
  bio_wr_i(f, size);
  vfs_fwrite(data, size, n, f);
}
/* 0x401380, reads an array written by bio_wr_array into a new buffer; returns the element count.
   A stored element size different from `size` skips the data, sets *out = 0 and reports an error (returns 0). */

int bio_rd_array_quick(VFSFILE *f, int size, void **out) {
  int n, sz;

  bio_rd_i(f, &n);
  bio_rd_i(f, &sz);
  if (sz != size) {
    vfs_fseek(f, sz * n, SEEK_CUR);
    *out = 0;
    err_Message("bio_rd_array_quick: Tried to load invalid array-sizes...");
    return 0;
  }
  *out = mem_Alloc(n * size, "bio:bio_rd_array_quick");
  vfs_fread(*out, size, n, f);
  return n;
}
