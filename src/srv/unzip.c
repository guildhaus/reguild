/* unzip.c (server.dll) -- the server's trimmed view of src/unzip.c: only the functions and data server.dll
   holds of the file, in src/unzip.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/unzip.c, which describes the file; the address comments here carry the server's addresses only. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zlib.h"
#include "unzip.h"

#ifdef STDC
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#endif
#ifdef NO_ERRNO_H

#else
#include <errno.h>
#endif

/* compile with -Dlocal if your debugger can't find static symbols */

#if !defined(unix) && !defined(CASESENSITIVITYDEFAULT_YES) &&                  \
    !defined(CASESENSITIVITYDEFAULT_NO)
#define CASESENSITIVITYDEFAULT_NO
#endif

#ifndef UNZ_BUFSIZE
#define UNZ_BUFSIZE (16384)
#endif


#ifndef TRYFREE
#define TRYFREE(p)                                                             \
  {                                                                            \
    if (p)                                                                     \
      free(p);                                                                 \
  }
#endif


/* I've found an old Unix (a SunOS 4.1.3_U1) without all SEEK_* defined.... */


#ifndef SEEK_SET
#define SEEK_SET 0
#endif


/* unz_file_info_interntal contain internal info about a file in zipfile*/
typedef struct unz_file_info_internal_s {
  uLong offset_curfile; /* relative offset of local header 4 bytes */
} unz_file_info_internal;

/* file_in_zip_read_info_s contain internal information about a file in zipfile,
    when reading and decompress it */
typedef struct {
  char *read_buffer; /* internal buffer for compressed data */
  z_stream stream;   /* zLib stream structure for inflate */

  uLong pos_in_zipfile;     /* position in byte on the zipfile, for fseek*/
  uLong stream_initialised; /* flag set if stream structure is initialised*/

  uLong offset_local_extrafield; /* offset of the local extra field */
  uInt size_local_extrafield;    /* size of the local extra field */
  uLong pos_local_extrafield;    /* position in the local extra field in read*/

  uLong crc32;                   /* crc32 of all data uncompressed */
  uLong crc32_wait;              /* crc32 we must obtain after decompress all */
  uLong rest_read_compressed;    /* number of byte to be decompressed */
  uLong rest_read_uncompressed;  /*number of byte to be obtained after decomp*/
  FILE *file;                    /* io structore of the zipfile */
  uLong compression_method;      /* compression method (0==store) */
  uLong byte_before_the_zipfile; /* byte before the zipfile, (>0 for sfx)*/
} file_in_zip_read_info_s;

/* unz_s contain internal information about the zipfile
 */
typedef struct {
  FILE *file;                    /* io structore of the zipfile */
  unz_global_info gi;            /* public global information */
  uLong byte_before_the_zipfile; /* byte before the zipfile, (>0 for sfx)*/
  uLong num_file;                /* number of the current file in the zipfile*/
  uLong pos_in_central_dir;      /* pos of the current file in the central dir*/
  uLong current_file_ok; /* flag about the usability of the current file*/
  uLong central_pos;     /* position of the beginning of the central dir*/

  uLong size_central_dir; /* size of the central directory  */
  uLong
      offset_central_dir; /* offset of start of central directory with
                                                         respect to the starting disk number */

  unz_file_info cur_file_info; /* public info about the current file in zip*/
  unz_file_info_internal cur_file_info_internal; /* private info about it*/
  file_in_zip_read_info_s *pfile_in_zip_read;    /* structure about the current
                                             file if we are decompressing it */
} unz_s;


#ifdef CASESENSITIVITYDEFAULT_NO

#else

#endif


/*
  Close a ZipFile opened with unzipOpen.
  If there is files inside the .Zip opened with unzipOpenCurrentFile (see later),
    these files MUST be closed with unzipCloseCurrentFile before call unzipClose.
  return UNZ_OK if there is no problem. */
/* server:0x10008380, closes the open entry of the archive and frees the archive handle (UNZ_PARAMERROR for NULL) */
extern int ZEXPORT unzClose(file)
unzFile file;
{
  unz_s *s;
  if (file == NULL)
    return UNZ_PARAMERROR;
  s = (unz_s *)file;

  if (s->pfile_in_zip_read != NULL)
    unzCloseCurrentFile(file);

  fclose(s->file);
  TRYFREE(s);
  return UNZ_OK;
}


/*
  Read bytes from the current file.
  buf contain buffer where data must be copied
  len the size of buf.

  return the number of byte copied if somes bytes are copied
  return 0 if the end of file was reached
  return <0 with error code if there is an error
    (UNZ_ERRNO for IO error, or zLib error for uncompress error)
*/
/* server:0x100083c0, reads up to len uncompressed bytes of the current file into buf */
extern int ZEXPORT unzReadCurrentFile(file, buf, len)
unzFile file;
voidp buf;
unsigned len;
{
  int err = UNZ_OK;
  uInt iRead = 0;
  unz_s *s;
  file_in_zip_read_info_s *pfile_in_zip_read_info;
  if (file == NULL)
    return UNZ_PARAMERROR;
  s = (unz_s *)file;
  pfile_in_zip_read_info = s->pfile_in_zip_read;

  if (pfile_in_zip_read_info == NULL)
    return UNZ_PARAMERROR;

  if ((pfile_in_zip_read_info->read_buffer == NULL))
    return UNZ_END_OF_LIST_OF_FILE;
  if (len == 0)
    return 0;

  pfile_in_zip_read_info->stream.next_out = (Bytef *)buf;

  pfile_in_zip_read_info->stream.avail_out = (uInt)len;

  if (len > pfile_in_zip_read_info->rest_read_uncompressed)
    pfile_in_zip_read_info->stream.avail_out =
        (uInt)pfile_in_zip_read_info->rest_read_uncompressed;

  while (pfile_in_zip_read_info->stream.avail_out > 0) {
    if ((pfile_in_zip_read_info->stream.avail_in == 0) &&
        (pfile_in_zip_read_info->rest_read_compressed > 0)) {
      uInt uReadThis = UNZ_BUFSIZE;
      if (pfile_in_zip_read_info->rest_read_compressed < uReadThis)
        uReadThis = (uInt)pfile_in_zip_read_info->rest_read_compressed;
      if (uReadThis == 0)
        return UNZ_EOF;
      if (fseek(pfile_in_zip_read_info->file,
                pfile_in_zip_read_info->pos_in_zipfile +
                    pfile_in_zip_read_info->byte_before_the_zipfile,
                SEEK_SET) != 0)
        return UNZ_ERRNO;
      if (fread(pfile_in_zip_read_info->read_buffer, uReadThis, 1,
                pfile_in_zip_read_info->file) != 1)
        return UNZ_ERRNO;
      pfile_in_zip_read_info->pos_in_zipfile += uReadThis;

      pfile_in_zip_read_info->rest_read_compressed -= uReadThis;

      pfile_in_zip_read_info->stream.next_in =
          (Bytef *)pfile_in_zip_read_info->read_buffer;
      pfile_in_zip_read_info->stream.avail_in = (uInt)uReadThis;
    }

    if (pfile_in_zip_read_info->compression_method == 0) {
      uInt uDoCopy, i;
      if (pfile_in_zip_read_info->stream.avail_out <
          pfile_in_zip_read_info->stream.avail_in)
        uDoCopy = pfile_in_zip_read_info->stream.avail_out;
      else
        uDoCopy = pfile_in_zip_read_info->stream.avail_in;

      for (i = 0; i < uDoCopy; i++)
        *(pfile_in_zip_read_info->stream.next_out + i) =
            *(pfile_in_zip_read_info->stream.next_in + i);

      pfile_in_zip_read_info->crc32 =
          crc32(pfile_in_zip_read_info->crc32,
                pfile_in_zip_read_info->stream.next_out, uDoCopy);
      pfile_in_zip_read_info->rest_read_uncompressed -= uDoCopy;
      pfile_in_zip_read_info->stream.avail_in -= uDoCopy;
      pfile_in_zip_read_info->stream.avail_out -= uDoCopy;
      pfile_in_zip_read_info->stream.next_out += uDoCopy;
      pfile_in_zip_read_info->stream.next_in += uDoCopy;
      pfile_in_zip_read_info->stream.total_out += uDoCopy;
      iRead += uDoCopy;
    } else {
      uLong uTotalOutBefore, uTotalOutAfter;
      const Bytef *bufBefore;
      uLong uOutThis;
      int flush = Z_SYNC_FLUSH;

      uTotalOutBefore = pfile_in_zip_read_info->stream.total_out;
      bufBefore = pfile_in_zip_read_info->stream.next_out;

      /*
      if ((pfile_in_zip_read_info->rest_read_uncompressed ==
               pfile_in_zip_read_info->stream.avail_out) &&
              (pfile_in_zip_read_info->rest_read_compressed == 0))
              flush = Z_FINISH;
      */
      err = inflate(&pfile_in_zip_read_info->stream, flush);

      uTotalOutAfter = pfile_in_zip_read_info->stream.total_out;
      uOutThis = uTotalOutAfter - uTotalOutBefore;

      pfile_in_zip_read_info->crc32 =
          crc32(pfile_in_zip_read_info->crc32, bufBefore, (uInt)(uOutThis));

      pfile_in_zip_read_info->rest_read_uncompressed -= uOutThis;

      iRead += (uInt)(uTotalOutAfter - uTotalOutBefore);

      if (err == Z_STREAM_END)
        return (iRead == 0) ? UNZ_EOF : iRead;
      if (err != Z_OK)
        break;
    }
  }

  if (err == Z_OK)
    return iRead;
  return err;
}


/*
  Close the file in zip opened with unzipOpenCurrentFile
  Return UNZ_CRCERROR if all the file was read but the CRC is not good
*/
/* server:0x100085b0, ends reading of the current file: checks the CRC, frees the read state */
extern int ZEXPORT unzCloseCurrentFile(file)
unzFile file;
{
  int err = UNZ_OK;

  unz_s *s;
  file_in_zip_read_info_s *pfile_in_zip_read_info;
  if (file == NULL)
    return UNZ_PARAMERROR;
  s = (unz_s *)file;
  pfile_in_zip_read_info = s->pfile_in_zip_read;

  if (pfile_in_zip_read_info == NULL)
    return UNZ_PARAMERROR;

  if (pfile_in_zip_read_info->rest_read_uncompressed == 0) {
    if (pfile_in_zip_read_info->crc32 != pfile_in_zip_read_info->crc32_wait)
      err = UNZ_CRCERROR;
  }

  TRYFREE(pfile_in_zip_read_info->read_buffer);
  pfile_in_zip_read_info->read_buffer = NULL;
  if (pfile_in_zip_read_info->stream_initialised)
    inflateEnd(&pfile_in_zip_read_info->stream);

  pfile_in_zip_read_info->stream_initialised = 0;
  TRYFREE(pfile_in_zip_read_info);

  s->pfile_in_zip_read = NULL;

  return err;
}


