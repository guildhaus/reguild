/* vfs.c (server.dll) -- the server's trimmed view of src/vfs.c: only the functions and data server.dll
   holds of the file, in src/vfs.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/vfs.c, which describes the file; the address comments here carry the server's addresses only. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
#include <io.h>
#include "vfs.h"
#include "mem.h"
#include "err.h"

static int gz_magic[2] = {
    0x1f, 0x8b};      /* server:0x100279ac, the first data of this file (as in gzio.c) */


/* vfs_Root and vfs_EntryPool (src/vfs.c's directory tree) open vfs's .bss as in the exe (0x6333fc / 0x633400); no
   surviving instruction of server.dll reads them, but the image keeps their 8 bytes before vfs_FilePool */
VFSDIR *vfs_Root = 0;            /* server:0x10031258 */
struct MPOOL *vfs_EntryPool = 0; /* server:0x1003125c */
struct MPOOL *vfs_FilePool = 0;  /* server:0x10031260 */
char vfs_IgnoreCase = 0;         /* server:0x10031264 */
int vfs_OpenCount = 0;           /* server:0x10031268 */


/* server:0x100086d0, returns the size of a written memory file. */

int vfs_fclose(VFSFILE *f) {
  int ret = 0;
  unsigned char *p;
  uLong x;
  int i;

  if (f) {
    if (f->flags.memory) {
      if (f->flags.compressed) {
        if (f->flags.read)
          inflateEnd(&f->zs);
        else {
          deflate(&f->zs, Z_FINISH);
          deflateEnd(&f->zs);
          if (f->zs.avail_out >= 8) {
            p = f->zs.next_out;
            x = f->crc;
            for (i = 0; i < 4; i++) {
              *p = (unsigned char)x;
              x >>= 8;
              p++;
            }
            x = f->zs.total_in;
            for (i = 0; i < 4; i++) {
              *p = (unsigned char)x;
              x >>= 8;
              p++;
            }
            f->zs.total_out += 8;
            f->zs.next_out += 8;
            f->zs.avail_out -= 8;
          }
        }
      }
      if (!f->flags.read)
        ret = f->zs.total_out;
    } else if (f->fp) {
      if (f->flags.read && f->flags.inzip) {
        unzCloseCurrentFile(f->zip);
        unzClose(f->zip);
      } else if (f->flags.compressed)
        gzclose(f->gz);
      else
        fclose(f->fp);
    }
    vfs_OpenCount--;
    pool_Free(&vfs_FilePool, f);
  }
  return ret;
}
/* server:0x10008800, reads size * n bytes of an open VFS file into buf: from the memory image, from inside a zip
   archive (unzReadCurrentFile), inflated (gzread) or plain (fread); returns the number of bytes read (0 at
   the end of a memory image), (unsigned)-1 for a closed or write-only file */

unsigned int vfs_fread(void *buf, int size, int n, VFSFILE *f) {
  char msg[0x100];
  unsigned int ret = -1;
  unsigned int len;
  z_stream *zs;
  void *fp;
  char mem;

  if (f && f->flags.read) {
    fp = f->fp;
    zs = &f->zs;
    if (fp || f->flags.memory) {
      len = size * n;
      mem = f->flags.memory;
      if (mem && !f->flags.compressed && f->zs.avail_in < len)
        len = f->zs.avail_in;
      if (len == 0)
        ret = len;
      else if (buf) {
        if (mem) {
          if (f->flags.compressed) {
            f->zs.next_out = buf;
            f->zs.avail_out = len;
            inflate(zs, Z_SYNC_FLUSH);
            ret = len - f->zs.avail_out;
          } else {
            n = (int)fp;
            VFS_COPY(buf, n, len);
            ret = len;
            zs->next_in += len;
            f->zs.avail_in -= len;
            f->zs.total_in += len;
          }
        } else if (f->flags.inzip) {
          ret = unzReadCurrentFile(fp, buf, len);
          if (f->flags.checkgz && ret >= 2) {
            f->flags.checkgz = 0;
            if (((unsigned char *)buf)[0] == gz_magic[0] &&
                ((unsigned char *)buf)[1] == gz_magic[1]) {
              sprintf(msg, "vfs: gz-compressed file (\"%s\") in zip found!", f);
            }
          }
        } else if (f->flags.compressed)
          ret = gzread(fp, buf, len);
        else
          ret = fread(buf, size, n, fp);
      }
    }
  }
  return ret;
}


/* server:0x100089c0, opens a memory buffer as a file. mode: R read (default), W write, Z deflated, N not deflated;
   without Z or N a read buffer is deflated if it starts with the gzip magic. */

VFSFILE *vfs_MemOpen(unsigned char *buf, unsigned int size, char *mode) {
  VFSFILE *f = 0;
  unsigned char z;
  unsigned char read;
  char detect;
  char *p;

  read = 1;
  z = 1;
  detect = 1;
  if (buf && size > 0) {
    for (p = mode; *p; p++) {
      switch (toupper(*p)) {
      case 'N':
        z = 0;
        detect = 0;
        break;
      case 'R':
        read = 1;
        break;
      case 'W':
        read = 0;
        break;
      case 'Z':
        z = 1;
        detect = 0;
        break;
      }
    }
    f = pool_Alloc(&vfs_FilePool, sizeof(VFSFILE), 16);
    f->flags.checkgz = 0;
    f->flags.inzip = 0;
    f->flags.binary = 1;
    f->flags.memory = 1;
    if (read) {
      if (detect) {
        if (size <= 10)
          z = 0;
        else if (buf[0] != gz_magic[0] || buf[1] != gz_magic[1])
          z = 0;
        else
          z = 1;
      }
      if (z) {
        f->zs.next_in = buf + 10;
        f->zs.avail_in = size - 10;
        f->zs.next_out = 0;
        f->zs.avail_out = 0;
        f->zs.zalloc = 0;
        f->zs.zfree = 0;
        if (inflateInit2(&f->zs, -MAX_WBITS) != Z_OK) {
          pool_Free(&vfs_FilePool, f);
          f = 0;
        }
      } else {
        f->zs.next_in = buf;
        f->zs.avail_in = size;
        f->zs.total_in = 0;
      }
    } else if (z) {
      if (size < 18) {
        pool_Free(&vfs_FilePool, f);
        f = 0;
      } else {
        buf[0] = gz_magic[0];
        buf[1] = gz_magic[1];
        buf[2] = Z_DEFLATED;
        buf[3] = buf[4] = buf[5] = buf[6] = buf[7] = buf[8] = 0;
        buf[9] = 0x0b;
        f->zs.next_in = 0;
        f->zs.avail_in = 0;
        f->zs.next_out = buf + 10;
        f->zs.avail_out = size - 10;
        f->zs.zalloc = 0;
        f->zs.zfree = 0;
        f->crc = crc32(0, 0, 0);
        if (deflateInit2(&f->zs, Z_DEFAULT_COMPRESSION, Z_DEFLATED, -MAX_WBITS,
                         8, Z_DEFAULT_STRATEGY) != Z_OK) {
          pool_Free(&vfs_FilePool, f);
          f = 0;
        } else
          f->zs.total_out = 10;
      }
    } else {
      f->zs.next_out = buf;
      f->zs.avail_out = size;
      f->zs.total_out = 0;
    }
    if (f) {
      vfs_OpenCount++;
      f->flags.read = read;
      f->flags.compressed = z;
      sprintf(f->name, "0x%08X -> length: %u, read: %u compressed: %u", buf,
              size, read, z);
    }
  }
  return f;
}


