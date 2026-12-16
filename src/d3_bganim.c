/* d3_bganim: the functions 0x0044f8c0..0x00450860 of the original, split from d3_io_b
   unit 0x0044f8c0..0x00450860, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_engine.h"
#include "d3_io_t.h"
#include "d3_io_a.h"
#include "d3_io_b.h"
#include "d3_bganim.h"
#include "d3_anim.h" /* D3ANIMDATA, D3ANIMFRAME: the stream the reader fills */
#include "bio.h"
#include "err.h"
#include "mem.h"
#include "vfs.h"

#define BGI_M(c) ((c)->mats[(c)->cur])
#define BGI_P(c) ((c)->polys[(c)->polyidx])

/* 0x44f8c0, reads an animation stream (chunk 0x30): per frame the vertices, uv faces, position / angles and link
   points; then makes everything relative to frame 0 and packs the points into bytes */
D3ANIMDATA *d3_LoadBinaryAnimStream(char *path, char *name, char relative) {
  D3ANIMDATA *stream = 0; /* result, created at the frame count chunk (0x23) */
  int first = -1;
  int last = -1;
  int nvfix = -1;
  int nuvfix = -1;
  int nframes = 0;
  int nsub = 1;
  int nlinks = 0;
  char readuv = 0;
  char readverts = 1;
  VFSFILE *f;
  int hdr, tag, i, j, frame,
      pt; /* frame: index of the frame being read, pt: point index */
  int time, nv, nuv, ofs;
  D3VECTOR4 v, w, mn, mx;

  f = vfs_Tfopen(path, "rb", vfs_Root);
  if (f) {
    vfs_fread(&hdr, sizeof(hdr), 1, f);
    tag = bgi_ReadId(f);
    if (tag == 0x30) {
      bio_rd_i(f, &frame);
      tag = bgi_ReadId(f);
      if (tag == 1) {
        bio_rd_i(f, &frame);
        if ((unsigned)frame > 0xabcd0001) {
          vfs_fclose(f);
          return 0;
        }
      }
      tag = bgi_ReadId(f);
      if (tag == 0x23) {
        bio_rd_i(f, &nframes);
        if (nframes > 0) {
          stream =
              mem_Alloc(sizeof(D3ANIMDATA),
                        "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream)");
          strncpy(stream->name, name, 0x3f);
          stream->nframes = nframes;
          stream->first = 0;
          stream->normals = 0;
          stream->last = stream->nframes - 1;
          stream->relative = relative;
          stream->frames = mem_Alloc(
              stream->nframes * sizeof(D3ANIMFRAME),
              "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream->framedata)");
        }
        tag = bgi_ReadId(f);
      }
      if (tag == 0x33) {
        bio_rd_c(f, &readverts);
        tag = bgi_ReadId(f);
      }
      if (tag == 0x24) {
        bio_rd_c(f, &readuv);
        tag = bgi_ReadId(f);
      }
      if (tag == 0x37) {
        bio_rd_i(f, &nlinks);
        if (stream)
          stream->nbones = nlinks;
        tag = bgi_ReadId(f);
      }
      if (tag == 0x36) {
        bio_rd_i(f, &nsub);
        tag = bgi_ReadId(f);
      }
      if (tag == 0x34) {
        bio_rd_i(f, &nvfix);
        tag = bgi_ReadId(f);
      }
      if (tag == 0x35) {
        bio_rd_i(f, &nuvfix);
        tag = bgi_ReadId(f);
      }
      if (tag == 0x29) {
        bio_rd_i(f, &first);
        if (stream)
          stream->first = first;
        tag = bgi_ReadId(f);
      }
      if (tag == 0x2a) {
        bio_rd_i(f, &last);
        if (stream)
          stream->last = last;
        tag = bgi_ReadId(f);
      }
      if (stream && stream->first > stream->last) {
        frame = stream->last;
        stream->last = stream->first;
        stream->first = frame;
      }
      for (frame = 0; frame < nframes; frame++) {
        time = -1;
        ofs = 0;
        for (j = 0; j < nsub; j++) {
          if (tag == 0x18) {
            bio_rd_i(f, &time);
            if (stream)
              stream->frames[frame].time = time;
            tag = bgi_ReadId(f);
          }
          nv = 0;
          if (readverts && tag == 0x19) {
            bio_rd_i(f, &nv);
            if (stream) {
              if (stream->nverts == 0) {
                if (nvfix >= 0)
                  stream->nverts = nvfix;
                else
                  stream->nverts = nv;
              } else if (nvfix == -1 && stream->nverts != nv)
                err_Message("Inconsistent number of vertices in "
                            "d3_LoadBinaryAnimStream()");
            }
            tag = bgi_ReadId(f);
          }
          if (tag == 0x21) {
            if (stream && ofs == 0) {
              if (nvfix > 0)
                stream->frames[frame].pos =
                    mem_Alloc(nvfix * sizeof(D3VECTOR),
                              "d3_io_b:d3_LoadBinaryAnimation(tp_veranimstream-"
                              ">framedata->points)");
              else
                stream->frames[frame].pos = mem_Alloc(
                    nv * sizeof(D3VECTOR), "d3_io_b:d3_LoadBinaryAnimation(tp_"
                                           "veranimstream->framedata->points)");
            }
            for (i = 0; i < nv; i++) {
              bio_rd_v3(f, &v);
              if (stream) {
                if (frame == 0) {
                  stream->frames[frame].pos[ofs + i].x = v.x;
                  stream->frames[frame].pos[ofs + i].y = v.y;
                  stream->frames[frame].pos[ofs + i].z = v.z;
                } else {
                  stream->frames[frame].pos[ofs + i].x =
                      v.x - stream->frames[0].pos[ofs + i].x;
                  stream->frames[frame].pos[ofs + i].y =
                      v.y - stream->frames[0].pos[ofs + i].y;
                  stream->frames[frame].pos[ofs + i].z =
                      v.z - stream->frames[0].pos[ofs + i].z;
                }
              }
            }
            ofs += nv;
            tag = bgi_ReadId(f);
            if (tag != 0x28)
              err_Message("Expected EXP_DONE in d3_LoadBinaryAnimStream(): "
                          "ReadVertices");
            else
              tag = bgi_ReadId(f);
          }
          if (readuv && tag == 0x1a) {
            bio_rd_i(f, &nuv);
            tag = bgi_ReadId(f);
            if (tag == 0x22) {
              for (i = 0; i < nuv; i++) {
                bio_rd_v3(f, &v);
                bio_rd_v3(f, &w);
              }
              tag = bgi_ReadId(f);
            }
            if (tag != 0x28)
              err_Message("Expected EXP_DONE in d3_LoadBinaryAnimStream(): "
                          "ReadUVFaces");
            else
              tag = bgi_ReadId(f);
          }
        }
        if (tag == 0x31) {
          bio_rd_v3(f, &v);
          bio_rd_v3(f, &w);
          if (stream) {
            stream->frames[frame].move.x = v.x;
            stream->frames[frame].move.y = v.y;
            stream->frames[frame].move.z = v.z;
            stream->frames[frame].turn.x = w.x;
            stream->frames[frame].turn.y = w.y;
            stream->frames[frame].turn.z = w.z;
          }
          tag = bgi_ReadId(f);
        }
        for (i = 0; i < nlinks; i++) {
          if (tag == 0x38) {
            bio_rd_s(f, stream->boneNames[i]);
            tag = bgi_ReadId(f);
          }
          if (tag == 0x39) {
            bio_rd_v3(f, &stream->frames[frame].bone[i].pos);
            tag = bgi_ReadId(f);
          }
          if (tag == 0x3a) {
            bio_rd_v3(f, &stream->frames[frame].bone[i].rot);
            tag = bgi_ReadId(f);
          }
        }
      }
      if (tag == 0x32) {
        bio_rd_v3(f, &v);
        bio_rd_v3(f, &w);
        tag = bgi_ReadId(f);
      }
      if (tag != 0x2f)
        err_Message("Expected EXP_EOCHUNK in d3_LoadBinaryAnimStream(): "
                    "EndOfFrameLoop");
      if (stream) {
        if (nvfix >= 0)
          nv = nvfix;
        if (nuvfix >= 0)
          nuv = nuvfix;
        if (stream->first < 0)
          stream->first = 0;
        if (stream->first >= stream->nframes)
          stream->first = stream->nframes - 1;
        if (stream->last < 0)
          stream->last = 0;
        if (stream->last >= stream->nframes)
          stream->last = stream->nframes - 1;
        for (frame = 0; frame < nframes - 1; frame++)
          stream->frames[frame].count =
              stream->frames[frame + 1].time - stream->frames[frame].time;
        stream->frames[nframes - 1].count = stream->frames[nframes - 2].count;
        for (frame = 1; frame < nframes; frame++) {
          stream->frames[frame].move.x -= stream->frames[0].move.x;
          stream->frames[frame].move.y -= stream->frames[0].move.y;
          stream->frames[frame].move.z -= stream->frames[0].move.z;
          stream->frames[frame].turn.x -= stream->frames[0].turn.x;
          stream->frames[frame].turn.y -= stream->frames[0].turn.y;
          stream->frames[frame].turn.z -= stream->frames[0].turn.z;
        }
        stream->frames[0].move.x = 0.0f;
        stream->frames[0].move.y = 0.0f;
        stream->frames[0].move.z = 0.0f;
        stream->frames[0].turn.x = 0.0f;
        stream->frames[0].turn.y = 0.0f;
        stream->frames[0].turn.z = 0.0f;
        for (frame = 0; frame < stream->nverts; frame++) {
          stream->frames[0].pos[frame].x = 0.0f;
          stream->frames[0].pos[frame].y = 0.0f;
          stream->frames[0].pos[frame].z = 0.0f;
        }
        for (frame = 0; frame < nframes; frame++) {
          if (stream->relative) {
            for (i = 0; i < stream->nverts; i++) {
              stream->frames[frame].pos[i].x -= stream->frames[frame].move.x;
              stream->frames[frame].pos[i].y -= stream->frames[frame].move.y;
              stream->frames[frame].pos[i].z -= stream->frames[frame].move.z;
            }
            for (i = 0; i < nlinks; i++) {
              stream->frames[frame].bone[i].pos.x -=
                  stream->frames[frame].move.x;
              stream->frames[frame].bone[i].pos.y -=
                  stream->frames[frame].move.y;
              stream->frames[frame].bone[i].pos.z -=
                  stream->frames[frame].move.z;
            }
          }
          mn.x = 1e10f;
          mn.y = 1e10f;
          mn.z = 1e10f;
          mx.x = -1e10f;
          mx.y = -1e10f;
          mx.z = -1e10f;
          if (nv > 0) {
            D3VECTOR *p = stream->frames[frame].pos;
            for (i = nv; i; i--, p++) {
              mn.x = (((p->x) > (mn.x)) ? (mn.x) : (p->x * 1.0f));
              mn.y = (((p->y) > (mn.y)) ? (mn.y) : (p->y));
              mn.z = (((p->z) > (mn.z)) ? (mn.z) : (p->z));
              mx.x = (((p->x) < (mx.x)) ? (mx.x) : (p->x * 1.0f));
              mx.y = (((p->y) < (mx.y)) ? (mx.y) : (p->y));
              mx.z = (!((mx.z) > (p->z)) ? (p->z) : (mx.z));
            }
          }
          stream->frames[frame].base.x = mn.x;
          stream->frames[frame].base.y = mn.y;
          stream->frames[frame].base.z = mn.z;
          v.x = mx.x - mn.x;
          v.y = mx.y - mn.y;
          v.z = mx.z - mn.z;
          stream->frames[frame].scale.x = v.x / 255.0f;
          stream->frames[frame].scale.y = v.y / 255.0f;
          stream->frames[frame].scale.z = v.z / 255.0f;
          stream->frames[frame].count *= 3;
          stream->frames[frame].packed =
              mem_Alloc(nv * 3, "d3_io_b:d3_LoadBinaryAnimation(tp_"
                                "veranimstream->framedata->wpoints)");
          for (pt = 0; pt < nv; pt++) {
            w.x = stream->frames[frame].pos[pt].x - mn.x;
            w.y = stream->frames[frame].pos[pt].y - mn.y;
            w.z = stream->frames[frame].pos[pt].z - mn.z;
            stream->frames[frame].packed[pt * 3] =
                (unsigned char)((w.x * 255.0f) / v.x);
            stream->frames[frame].packed[pt * 3 + 1] =
                (unsigned char)((w.y * 255.0f) / v.y);
            stream->frames[frame].packed[pt * 3 + 2] =
                (unsigned char)((w.z * 255.0f) / v.z);
          }
          mem_Free(stream->frames[frame].pos);
          stream->frames[frame].pos = 0;
        }
      }
    }
    vfs_fclose(f);
  }
  return stream;
}
/* 0x4506f0, 0 when the file's header flags have bit 1 set (format 2 only), else 1 */

char d3_BGFCanWeld(char *path) {
  VFSFILE *f;
  int hdr, n;
  char c;
  char ret = 1;

  f = vfs_Tfopen(path, "rb", vfs_Root);
  if (f) {
    vfs_fread(&hdr, sizeof(hdr), 1, f);
    bio_rd_c(f, &c);
    bio_rd_i(f, &n);
    bio_rd_c(f, &c);
    bio_rd_i(f, &n);
    bio_rd_c(f, &c);
    ret = 1;
    if (c == 2) {
      bio_rd_c(f, &c);
      if ((c & 2) == 2)
        ret = 0;
    }
    vfs_fclose(f);
  }
  return ret;
}
/* 0x4507a0, opens a chunk file and skips to the chunk with id 0xfab50005; 0 if there is none */

VFSFILE *d3_OpenFastChunk(char *path) {
  VFSFILE *f;
  int hdr, len, id, tag;

  f = vfs_Tfopen(path, "rb", vfs_Root);
  if (f) {
    vfs_fread(&hdr, sizeof(hdr), 1, f);
    while (1) {
      tag = bgi_ReadId(f);
      if (tag == 0x2d) {
        bio_rd_i(f, &len);
        bio_rd_i(f, &id);
        if (id == 0xfab50005)
          return f;
        vfs_fseek(f, len - 4, 1);
      } else if (tag == 0x2b)
        break;
      else {
        bio_rd_i(f, &len);
        vfs_fseek(f, len, 1);
      }
    }
    vfs_fclose(f);
  }
  return 0;
}
