/* chwalk: the functions 0x00408ab0..0x0040b580 of the original, split from ch
   unit 0x00408ab0..0x0040b580, named by guess; boundaries in decl/text.dcl */
#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <d3d.h>
#include "d3.h"
#include "d3_anim.h"
#include "d3_sm.h"
#include "path.h"
#include "ch.h"
#include "chwalk.h"
#include "data_views.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_interface.h"
#include "d3_io_t.h"
#include "d3_light.h"
#include "d3_snd.h"
#include "d3_tools.h"
#include "d3_vec.h"
#include "err.h"
#include "f3gm.h"
#include "mem.h"
#include "sblib.h"
#include "tr.h"
#include "d3_pose.h"
#include "vfs.h"
#include "chc.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */

extern char ch_AnimPath[0x100];
extern int ch_Unk5f1220;
extern int ch_LastUpdate;
extern int ch_Unk5f1228;
extern char ch_ShadowEnabled;
extern char ch_StepSample[0x60];
extern float cm_SpeedFactor;
extern int ch_CurrentGroup;
extern int ch_CurrentScriptGroup;
extern int ch_MorphTimeout;
extern int ch_MotionTimeout;
extern int ch_Enabled;
extern int ch_DirtyX0;
extern int ch_DirtyZ0;

extern unsigned char ch_achPathnameBuf[1024];
extern int ch_arGround0[65536];
extern int ch_arGround1[65536];
extern CHFADE ch_Fades[16];
extern CHACTION *ch_Queue;
extern int ch_Time;
extern char ch_MarkWalkErrors;
extern struct SBBANK *ch_SndLib;
extern int ch_StepSounds;
extern int ch_LowPoly;
extern D3VECTOR ch_PathOffset;
extern int ch_UnreadBss;
extern int sv_PanelCartChar;
extern int ch_DirtyX1;
extern int ch_DirtyZ1;
extern struct D3SCENE *ch_Saved0;
extern D3SCENE *ch_Saved1;
extern D3SM *ch_PathMap;
int ch_UnreadBss2 = 0; /* 0x631094, after ch's pooled "" (0x631090); no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
extern unsigned char ch_achPathnameBuf[1024];
extern CHARACTER *ch_List[CH_MAX];
extern PATHOUT ch_Path;
extern CHACTDEF ch_ActDefinitionsTbl [64];
extern int ch_arGround0[65536];
extern int ch_arGround1[65536];
extern CHFADE ch_Fades[16];

/* dcp unit split: the declarations of ch before the moved functions */
int ch_CreateLowPolyBody(CHARACTER *ch); /* unlinked, below */

/* dcp unit split: the definitions of ch the functions of chwalk use */
int ch_CreateLowPolyBody(CHARACTER *ch);

/* 0x408ab0, plays a step sound for the ground type when the walk animation reaches a step frame */

void ch_WalkSound(CHACTION *a, int ground) {
  CHARACTER *ch = a->ch;
  void *snd;
  char name[0x80];

  if (ch->slot && ch_SndLib && d3_DefaultScene == ch->scene &&
      ch_CurrentGroup == ch->group && ch->slot->frame != a->u.walk.lastframe) {
    if (ch->slot->frame == 4 || ch->slot->frame == 12 ||
        ch->slot->frame == 18 || ch->slot->frame == 24) {
      if ((ch->kind & 1) && ch_StepSounds < 3 && d3t_SceneIndex(ch->scene)) {
        if (ch->scene->map) {
          strcpy(name, "Normal_s");
          if (ground == 6 || ground == 11)
            strcpy(name, "Stein_s");
          else if (ground == 3)
            strcpy(name, "Erde_s");
          else if (ground == 4)
            strcpy(name, "Wiese_s");
          else if (ground == 8)
            strcpy(name, "Stein_s");
          else if (ground == 10)
            strcpy(name, "Pfuetze_s");
          snd = sb_GetSample(ch_SndLib, name);
        } else
          snd = sb_GetSample(ch_SndLib, ch_StepSample);
        if (snd) {
          d3snd_PlayAt(snd, ch->obj, 40, 500.0f);
          ch_StepSounds++;
        }
      }
      a->u.walk.lastframe = ch->slot->frame;
    }
  }
}
/* 0x408cb0, starts the walk animation; its speed follows the cell size of the height map */

int ch_StartWalkAnim(CHACTION *a, D3SM *h) {
  CHARACTER *ch = a->ch;
  float f;
  D3ANIMSLOT *s;
  D3ANIMDATA *ad;
  char name[0x60];

  ch->next = 0;
  if (ch->morph) {
    sprintf(name, "morph_%i", ch);
    d3_ReleaseTexture(&ch->obj->material->surf[0], name);
    ad = d3_FindAnim(name);
    d3anim_Release(ad, 1);
    ch->morph = 0;
  }
  d3t_ReleaseObjectTextures(ch->obj);
  if (!ch->obj->info)
    ch_InflateModel(ch);
  if (ch->transport)
    s = ch_AttachAni(ch, "bewegung/karren_ziehen", 1);
  else
    s = ch_AttachAni(ch, "bewegung/gehen", 1);
  if (!(ch->slot = s)) {
    if (ch_MarkWalkErrors)
      a->ch->flags.bytes.lo |= 8;
    if (a->u.walk.path) {
      mem_Free(a->u.walk.path);
      a->u.walk.path = 0;
    }
    ch_RemoveAction(a);
    return 0;
  }
  s->unk6d_4 = 0;
  s = ch->slot;
  s->turnHi = 0;
  s->turnLo = 1;
  if (ch->kind & 8)
    ch->slot->stopRadius = 30.0f;
  else if (ch->kind & 0x10)
    ch->slot->stopRadius = 60.0f;
  else
    ch->slot->stopRadius = 15.0f;
  f = 50.0f / h->cell.x;
  f = min(2.0f, f);
  ch->slot->stopRadius *= f;
  ch->slot->play = 1;
  ch->slot->stopped = 0;
  ch->slot->stopAtPos = 1;
  ch->slot->finished = 0;
  a->u.walk.started = 1;
  return 1;
}
/* 0x408e60, walk actions: avoids other characters, then takes the next path cell; 0 when the walk ends */

int ch_NextWaypoint(CHACTION *a, D3SM *h) {
  CHARACTER *ch = a->ch;
  int n, r;
  float speed, f, dx, dy, dz;
  D3OBJECT *o;
  CHARACTER *others[16];

  if (ch->contactSteps < 1 && (ch->kind & 1) &&
      (!ch->slot || !ch->slot->stopped) &&
      (d3_DefaultScene == ch->scene || ch->scene == d3_Scenes_afa5)) {
    if (n = ch_FindNear300(ch, others)) {
      r = ch_GetNewPath(ch, n, others);
      if (r > 0) {
        if (ch->slot) {
          if (ch->kind & 8)
            speed = 30.0f;
          else if (ch->kind & 0x10)
            speed = 30.0f;
          else
            speed = 15.0f;
          if (ch->scene->map)
            speed *= 3.0;
          f = 50.0f / h->cell.x;
          ch->slot->stopRadius = speed * min(2.0f, f);
          ch->slot->play = 1;
          ch->slot->stopped = 0;
          ch->slot->stopAtPos = 1;
          ch->slot->finished = 0;
          o = a->ch->obj;
          dx = o->pos.x - a->u.walk.end.x;
          dy = o->pos.y - a->u.walk.end.y;
          dz = o->pos.z - a->u.walk.end.z;
          f = (float)sqrt(dx * dx + dy * dy + dz * dz);
          a->u.walk.dist = f;
        }
      } else if (r == -1) {
        if (ch->slot)
          ch->slot->speed = 0.01f;
        a->u.walk.retryAt = ch_Time;
        return 0;
      } else if (r == -2) {
        ch_StopAnim(ch);
        if (ch_MarkWalkErrors)
          a->ch->flags.bytes.lo |= 8;
        if (a->u.walk.path) {
          mem_Free(a->u.walk.path);
          a->u.walk.path = 0;
        }
        ch_RemoveAction(a);
        return 0;
      }
    }
  }
  if (!a->u.walk.cur || (ch->slot && ch->slot->stopped)) {
    if ((a->u.walk.flags & CH_WALK_TARGET) && a->u.walk.cur % 4 == 0 &&
        !d3_VecEqual(&a->u.walk.tpos, &a->u.walk.target->obj->pos, 70.0f))
      ch_PathToTarget(a);
    a->u.walk.cur++;
    if (ch->contactSteps > 0 && !--ch->contactSteps)
      memset(ch->contacts, 0, sizeof ch->contacts);
    if (a->u.walk.cur >= a->u.walk.pathLen) {
      if (a->u.walk.path) {
        mem_Free(a->u.walk.path);
        a->u.walk.path = 0;
      }
      if (a->u.walk.flags & CH_WALK_DEST) {
        if (ch->scene == d3_Scenes_afa5 && a->u.walk.retries > 4)
          a->u.walk.flags &= ~CH_WALK_DEST;
        if (!d3_VecEqual(&ch->obj->pos, &a->u.walk.dest, 5.0f)) {
          a->u.walk.end.x = a->u.walk.dest.x;
          a->u.walk.end.y = a->u.walk.dest.y;
          a->u.walk.end.z = a->u.walk.dest.z;
          ch->slot->stopPos.x = a->u.walk.end.x;
          ch->slot->stopPos.y = a->u.walk.end.y;
          ch->slot->stopPos.z = a->u.walk.end.z;
          o = a->ch->obj;
          dx = o->pos.x - a->u.walk.end.x;
          dy = o->pos.y - a->u.walk.end.y;
          dz = o->pos.z - a->u.walk.end.z;
          a->u.walk.angle = -1.0f;
          f = (float)sqrt(dx * dx + dy * dy + dz * dz);
          a->u.walk.dist = f;
          ch->slot->stopRadius = 5.0f;
          ch->slot->play = 1;
          ch->slot->stopped = 0;
          ch->slot->finished = 0;
          a->u.walk.retries++;
          return 0;
        }
        d3_SetObjectPos(ch->obj, &a->u.walk.dest);
        ch_PlaceOnGround(ch, 1);
      }
      ch_StopAnim(ch);
      if (ch_MarkWalkErrors)
        a->ch->flags.bytes.lo |= 8;
      ch_RemoveAction(a);
      return 0;
    }
    d3sm_GetVertex(h, a->u.walk.path[a->u.walk.cur].x,
                   a->u.walk.path[a->u.walk.cur].z, &a->u.walk.end);
    a->u.walk.end.x += ch_PathOffset.x;
    a->u.walk.end.y += ch_PathOffset.y;
    a->u.walk.end.z += ch_PathOffset.z;
    a->u.walk.angle = d3_YawTo(ch->obj, &a->u.walk.end);
    o = a->ch->obj;
    dx = o->pos.x - a->u.walk.end.x;
    dy = o->pos.y - a->u.walk.end.y;
    dz = o->pos.z - a->u.walk.end.z;
    f = (float)sqrt(dx * dx + dy * dy + dz * dz);
    a->u.walk.dist = f;
    if (ch->slot) {
      if (a->u.walk.cur >= a->u.walk.pathLen - 1 && a->u.walk.pathLen > 1) {
        if (ch->kind & 8)
          speed = 24.0f;
        else if (ch->kind & 0x10)
          speed = 64.0f;
        else
          speed = 8.0f;
      } else {
        if (ch->kind & 8)
          speed = 45.0f;
        else if (ch->kind & 0x10)
          speed = 75.0f;
        else
          speed = 15.0f;
      }
      if (ch->scene->map)
        speed *= 3.0;
      ch->slot->stopPos.x = a->u.walk.end.x;
      ch->slot->stopPos.y = a->u.walk.end.y;
      ch->slot->stopPos.z = a->u.walk.end.z;
      ch->slot->stopRadius = speed;
      ch->slot->play = 1;
      ch->slot->stopped = 0;
      ch->slot->finished = 0;
    }
  }
  return 1;
}
/* 0x4093d0, walk actions: turns the character towards the next path cell; a->u.walk.angle < 0 left,
   > 0 right; 0: checks that the character did not walk past the cell */

void ch_WalkRotate(CHACTION *a) {
  CHARACTER *ch = a->ch;
  D3OBJECT *o;
  float ang, r, step;
  double rot;
  D3VECTOR4 d, p;
  char buf[0x100];

  if (a->u.walk.angle < 0.0f) {
    o = ch->obj;
    ang = d3_YawTo(o, &a->u.walk.end);
    rot = o->rotation.y;
    a->u.walk.angle = ang;
    if (!(ang <= 0.04 && ang >= -0.04)) {
      step = (ch_Time - ch_LastUpdate) / 1.1f;
      if (ch->kind & 8)
        step *= 0.4f;
      else if (ch->kind & 0x10)
        step *= 1.4f;
      if (fabs(ang) > 2.0943952f && !(ch->kind & 8))
        ch->speedScale = 0.4f;
      if (fabs(ang) > 1.5707964f)
        step *= 0.19999999f;
      else if (fabs(ang) > 1.0471976f)
        step *= 0.14f;
      else if (fabs(ang) > 0.5235988f)
        step *= 0.06f;
      else
        step *= 0.04f;
      r = rot - step;
      r = (float)fmod(r, 6.2831855f);
      if (r < 0.0)
        r += 6.2831855f;
      if (r < ang + o->rotation.y) {
        r = ang + o->rotation.y;
        a->u.walk.angle = 0.0f;
      }
    } else {
      r = ang + o->rotation.y;
      a->u.walk.angle = 0.0f;
    }
    d3_SetObjectRotXYZ(o, o->rotation.x, r, o->rotation.z);
  } else if (a->u.walk.angle > 0.0f) {
    o = ch->obj;
    ang = d3_YawTo(o, &a->u.walk.end);
    rot = o->rotation.y;
    a->u.walk.angle = ang;
    if (!(ang <= 0.04 && ang >= -0.04)) {
      step = (ch_Time - ch_LastUpdate) / 1.1f;
      if (ch->kind & 8)
        step *= 0.4f;
      else if (ch->kind & 0x10)
        step *= 0.8f;
      if (fabs(ang) > 2.0943952f && !(ch->kind & 8))
        ch->speedScale = 0.4f;
      if (fabs(ang) > 1.5707964f)
        step *= 0.19999999f;
      else if (fabs(ang) > 1.0471976f)
        step *= 0.14f;
      else if (fabs(ang) > 0.5235988f)
        step *= 0.06f;
      else
        step *= 0.04f;
      r = rot + step;
      r = (float)fmod(r, 6.2831855f);
      if (r < 0.0)
        r += 6.2831855f;
      if (r > ang + o->rotation.y) {
        r = ang + o->rotation.y;
        a->u.walk.angle = 0.0f;
      }
    } else {
      r = ang + o->rotation.y;
      a->u.walk.angle = 0.0f;
    }
    d3_SetObjectRotXYZ(o, o->rotation.x, r, o->rotation.z);
  } else {
    o = ch->obj;
    p.x = o->pos.x;
    p.y = o->pos.y;
    p.z = o->pos.z;
    d.x = p.x - a->u.walk.end.x;
    d.y = p.y - a->u.walk.end.y;
    d.z = p.z - a->u.walk.end.z;
    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > a->u.walk.dist * 1.4) {
      if (a->u.walk.cur >= a->u.walk.pathLen - 1)
        ch_SetPos(ch, &a->u.walk.end, 0);
      if (ch->slot)
        ch->slot->stopped = 1;
      sprintf(buf,
              "ch_WalkOnPathRotation(): Have missed my treshhold... %s [%f %f]",
              a->ch->obj, a->u.walk.end.x, a->u.walk.end.z);
    }
  }
}
/* 0x4097d0, action callback 0x2d: walks along the path to the cell args[0], args[1] in scene args[2] */

void ch_ActWalk(CHACTION *a) {
  D3SM *h = ch_GetHMap(a->ch);
  CHARACTER *ch = a->ch;
  int ground;
  float f;
  char name[0x100];

  if (a->u.walk.flags & CH_WALK_ARRIVED) {
    if (!ch->morph || ch->morph->finished)
      ch_RemoveAction(a);
    return;
  }
  if (a->stop) {
    sprintf(name, "%s_%s", "bewegung/gehen", ch->body);
    vfs_ToSlashes(name);
    if (ch->slot)
      d3_ReleaseTexture(&a->ch->obj->material->surf[0], (char *)ch->slot->data);
    ch->slot = 0;
    ch_FollowGround(a);
    if (ch_MarkWalkErrors)
      a->ch->flags.bytes.lo |= 8;
    if (a->u.walk.path) {
      mem_Free(a->u.walk.path);
      a->u.walk.path = 0;
    }
    ch_RemoveAction(a);
    return;
  }
  if (a->u.walk.retryAt != -1) {
    if (ch_Time < a->u.walk.retryAt + 225)
      return;
    if (ch->slot)
      ch->slot->speed = 1.0f;
    a->u.walk.retryAt = -1;
  }
  if (a->u.walk.flags & CH_WALK_RESTART) {
    a->u.walk.flags &= ~CH_WALK_RESTART;
    a->count = 0;
  }
  if (!a->count) {
    if (ch->scene->dirty) {
      ch_RemoveAction(a);
      return;
    }
    if (!ch_InitWalk(a, h))
      return;
  }
  if (a->u.walk.flags & CH_WALK_STOPANIM) {
    if (ch->slot && ch->slot->finished) {
      d3_ReleaseTexture(&ch->obj->material->surf[0], (char *)ch->slot->data);
      d3anim_FreePath(ch->obj);
      ch->turnAnim = 0;
      a->u.walk.flags &= ~CH_WALK_STOPANIM;
    } else if (ch->slot)
      return;
    else
      a->u.walk.flags &= ~CH_WALK_STOPANIM;
  }
  if (!a->u.walk.started) {
    if (ch->slot && ch->slot->finished) {
      if (!ch_StartWalkAnim(a, h))
        return;
    } else if (!ch->slot) {
      if (!ch_StartWalkAnim(a, h))
        return;
    }
  }
  if (!a->u.walk.started && !ch->slot) {
    if (ch_MarkWalkErrors)
      a->ch->flags.bytes.lo |= 8;
    if (a->u.walk.path) {
      mem_Free(a->u.walk.path);
      a->u.walk.path = 0;
    }
    ch_RemoveAction(a);
    return;
  }
  if (!a->u.walk.started && ch->slot)
    return;
  ground = ch_FollowGround(a);
  ch_WalkSound(a, ground);
  if (ch->speedScale < 1.0)
    ch->speedScale += 0.01f;
  if (a->u.walk.path && !ch_NextWaypoint(a, h))
    return;
  if (!a->u.walk.path && (a->u.walk.flags & CH_WALK_DEST) && ch->slot &&
      ch->slot->stopped) {
    ch_StopAnim(ch);
    if (ch_MarkWalkErrors)
      a->ch->flags.all |= 8;
    a->u.walk.flags |= CH_WALK_ARRIVED;
    d3_SetObjectPos(ch->obj, &a->u.walk.dest);
    ch_PlaceOnGround(ch, d3_CurrentScene != 0);
    return;
  }
  ch_WalkRotate(a);
  if (ground && ground != 13 && ch->slot) {
    f = 0.7f;
    if (ch->group == -1 && ch->obj->owner)
      f = cm_SpeedFactor;
    if (ch->kind & 8) {
      if (ground == 11 || ground == 6)
        ch->slot->speed = ch->walkSpeed * ch->speedScale * f * 1.9f;
      else
        ch->slot->speed = ch->walkSpeed * ch->speedScale * f * 1.7f;
    } else {
      if (ground == 11 || ground == 6)
        ch->slot->speed = ch->walkSpeed * ch->speedScale * f * 2.5f;
      else
        ch->slot->speed = ch->walkSpeed * ch->speedScale * f * 2.2f;
    }
  }
}
/* 0x409bd0, action callback 0x3a: walks along the cells of a->u.walk.path (0x100 cells, filled by the caller;
   empty cells are skipped) to the cell args[0], args[1] in scene args[2]; both turn branches scale by
   0.19999999f (the original's constant is 0x3e4ccccc, not 0.2f) */

void ch_ActWalkCells(CHACTION *a) {
  /* clang-format off */
    D3SM *h = ch_GetHMap(a->ch);
    CHARACTER *ch = a->ch;
    int x, z, i, n, ground, restart;
    CHPATHPT *pts, *pt;
    D3ANIMSLOT *s;
    D3OBJECT *o;
    float speed, f, ang, r, step, dx, dy, dz;
    double rot;
    D3VECTOR4 d, p;
    void *snd;
    D3ANIMDATA *ad;
    char name[0x100];
    char name2[0x80];

    if (a->u.walk.retryAt != -1) {
        if (ch_Time < a->u.walk.retryAt + 200)
            return;
        if (ch->slot)
            ch->slot->speed = 1.0f;
        a->u.walk.retryAt = -1;
    }
    if (!a->count) {
        if (ch->morph) {
            sprintf(name, "morph_%i", ch);
            d3_ReleaseTexture(&ch->obj->material->surf[0], name);
            ad = d3_FindAnim(name);
            d3anim_Release(ad, 1);
            ch->morph = 0;
        }
        d3t_ReleaseObjectTextures(ch->obj);
        ch->speedScale = 1.0f;
        ch->next = 0;
        ch->morph = 0;
        ch->slot = 0;
        a->ch->flags.all &= ~8;
        a->u.walk.path = 0;
        memset(ch->contacts, 0, sizeof ch->contacts);
        x = a->args[0];
        z = a->args[1];
        if (d3t_SceneIndex(ch->scene) != a->args[2]) {
            ch_RemoveAction(a);
            return;
        }
        a->u.walk.path = mem_Alloc(0x100 * sizeof(CHPATHPT), "ch_t:waypoints");
        if (!a->u.walk.path)
            __asm int 3
        a->u.walk.pathLen = 0x100;
        a->u.walk.cur = 0;
        a->u.walk.prevCell = -1;
        for (i = 0; i < 0x100; i++) {
            a->u.walk.path[i].x = 0;
            a->u.walk.path[i].z = 0;
        }
        d3sm_GetVertex(h, a->u.walk.path[0].x, a->u.walk.path[0].z, &a->u.walk.end);
        d3sm_GetVertex(h, x, z, &a->u.walk.end);
        a->u.walk.started = 0;
        return;
    }
    if (!a->u.walk.started) {
        /* @original tests ch->slot again after the finished test (`slot && finished`, else `!slot`): the
           single `!slot || finished` is other code */
        restart = 0;
        if (ch->slot && ch->slot->finished)
            restart = 1;
        else if (!ch->slot)
            restart = 1;
        if (restart) {
            ch->next = 0;
            if (ch->morph) {
                sprintf(name, "morph_%i", ch);
                d3_ReleaseTexture(&ch->obj->material->surf[0], name);
                ad = d3_FindAnim(name);
                d3anim_Release(ad, 1);
                ch->morph = 0;
            }
            d3t_ReleaseObjectTextures(ch->obj);
            if (!ch->obj->info)
                ch_InflateModel(ch);
            if (ch->transport)
                s = ch_AttachAni(ch, "bewegung/karren_ziehen", 1);
            else
                s = ch_AttachAni(ch, "bewegung/gehen", 1);
            if (!(ch->slot = s)) {
                if (ch_MarkWalkErrors)
                    a->ch->flags.bytes.lo |= 8;
                if (a->u.walk.path) {
                    mem_Free(a->u.walk.path);
                    a->u.walk.path = 0;
                }
                ch_RemoveAction(a);
                return;
            }
            s->unk6d_4 = 0;
            s = ch->slot;
            s->turnHi = 0;
            s->turnLo = 1;
            ch->slot->stopPos.x = a->u.walk.end.x;
            ch->slot->stopPos.y = a->u.walk.end.y;
            ch->slot->stopPos.z = a->u.walk.end.z;
            if (ch->kind & 8)
                ch->slot->stopRadius = 30.0f;
            else if (ch->kind & 0x10)
                ch->slot->stopRadius = 60.0f;
            else
                ch->slot->stopRadius = 15.0f;
            ch->slot->play = 1;
            ch->slot->stopped = 0;
            ch->slot->stopAtPos = 1;
            ch->slot->finished = 0;
            a->u.walk.started = 1;
        }
    }
    if (a->stop) {
        sprintf(name2, "%s_%s", "bewegung/gehen", a->ch->body);
        vfs_ToSlashes(name2);
        if (ch->slot)
            d3_ReleaseTexture(&a->ch->obj->material->surf[0], (char *)ch->slot->data);
        ch->slot = 0;
        ch_FollowGround(a);
        if (ch_MarkWalkErrors)
            a->ch->flags.all |= 8;
        if (a->u.walk.path) {
            mem_Free(a->u.walk.path);
            a->u.walk.path = 0;
        }
        ch_RemoveAction(a);
        return;
    }
    if (!a->u.walk.started && !ch->slot) {
        if (ch_MarkWalkErrors)
            a->ch->flags.all |= 8;
        if (a->u.walk.path) {
            mem_Free(a->u.walk.path);
            a->u.walk.path = 0;
        }
        ch_RemoveAction(a);
        return;
    }
    if (!a->u.walk.started && ch->slot)
        return;
    ground = ch_FollowGround(a);
    if (ch->slot && ch_SndLib && d3_DefaultScene == ch->scene && ch_CurrentGroup == ch->group
        && ch->slot->frame != a->u.walk.lastframe) {
        if (ch->slot->frame == 4 || ch->slot->frame == 12 || ch->slot->frame == 18
            || ch->slot->frame == 24) {
            if ((ch->kind & 1) && ch_StepSounds < 3 && d3t_SceneIndex(ch->scene)) {
                if (ch->scene->map) {
                    strcpy(name, "Normal_s");
                    if (ground == 6 || ground == 11)
                        strcpy(name, "Stein_s");
                    else if (ground == 3)
                        strcpy(name, "Erde_s");
                    else if (ground == 4)
                        strcpy(name, "Wiese_s");
                    else if (ground == 8)
                        strcpy(name, "Stein_s");
                    else if (ground == 10)
                        strcpy(name, "Pfuetze_s");
                    snd = sb_GetSample(ch_SndLib, name);
                } else
                    snd = sb_GetSample(ch_SndLib, ch_StepSample);
                if (snd) {
                    d3snd_PlayAt(snd, ch->obj, 40, 500.0f);
                    ch_StepSounds++;
                }
            }
            a->u.walk.lastframe = ch->slot->frame;
        }
    }
    if (ch->speedScale < 1.0)
        ch->speedScale += 0.01f;
    if (!a->u.walk.cur || (ch->slot && ch->slot->stopped)) {
        pts = a->u.walk.path;
        n = a->u.walk.cur + 1;
        if (!pts[n].x && !pts[n].z && n < a->u.walk.pathLen) {
            for (i = n, pt = &pts[n]; i < min(0x100, n + 32); i++, pt++) {
                if (pt->x || pt->z) {
                    a->u.walk.cur = i - 1;
                    goto next;
                }
            }
            if (i != n) {
                ch->slot->play = 0;
                ch->slot->stopped = 1;
                ch->slot->finished = 1;
                return;
            }
        }
next:
        a->u.walk.cur++;
        if (a->u.walk.cur >= a->u.walk.pathLen) {
            ch_StopAnim(ch);
            if (ch_MarkWalkErrors)
                a->ch->flags.bytes.lo |= 8;
            if (a->u.walk.path) {
                mem_Free(a->u.walk.path);
                a->u.walk.path = 0;
            }
            ch_RemoveAction(a);
            return;
        }
        d3sm_GetVertex(h, pts[a->u.walk.cur].x, pts[a->u.walk.cur].z, &a->u.walk.end);
        a->u.walk.angle = d3_YawTo(ch->obj, &a->u.walk.end);
        o = a->ch->obj;
        dx = o->pos.x - a->u.walk.end.x;
        dy = o->pos.y - a->u.walk.end.y;
        dz = o->pos.z - a->u.walk.end.z;
        f = (float)sqrt(dx * dx + dy * dy + dz * dz);
        a->u.walk.dist = f;
        if (ch->slot) {
            if (a->u.walk.cur >= a->u.walk.pathLen - 1 && a->u.walk.pathLen > 1) {
                if (ch->kind & 8)
                    speed = 24.0f;
                else if (ch->kind & 0x10)
                    speed = 45.0f;
                else
                    speed = 8.0f;
            } else {
                if (ch->kind & 8)
                    speed = 45.0f;
                else if (ch->kind & 0x10)
                    speed = 60.0f;
                else
                    speed = 15.0f;
            }
            if (ch->scene->map)
                speed *= 3.0;
            ch->slot->stopPos.x = a->u.walk.end.x;
            ch->slot->stopPos.y = a->u.walk.end.y;
            ch->slot->stopPos.z = a->u.walk.end.z;
            ch->slot->stopRadius = speed;
            ch->slot->play = 1;
            ch->slot->stopped = 0;
            ch->slot->finished = 0;
        }
    }
    if (a->u.walk.angle < 0.0f) {
        o = a->ch->obj;
        ang = d3_YawTo(o, &a->u.walk.end);
        rot = o->rotation.y;
        a->u.walk.angle = ang;
        if (!(ang <= 0.04 && ang >= -0.04)) {
            step = (ch_Time - ch_LastUpdate) / 1.1f;
            if (ch->kind & 8)
                step *= 0.4f;
            else if (ch->kind & 0x10)
                step *= 1.4f;
            if (fabs(ang) > 2.0943952f && !(ch->kind & 8))
                r = rot - step * 0.32f;
            else if (fabs(ang) > 1.5707964f)
                r = rot - step * 0.19999999f;
            else if (fabs(ang) > 1.0471976f)
                r = rot - step * 0.14f;
            else if (fabs(ang) > 0.5235988f)
                r = rot - step * 0.08f;
            else
                r = rot - step * 0.04f;
            r = (float)fmod(r, 6.2831855f);
            if (r < 0.0)
                r += 6.2831855f;
            if (r < ang + o->rotation.y)
                r = ang + o->rotation.y;
        } else {
            r = ang + o->rotation.y;
            a->u.walk.angle = 0.0f;
        }
        d3_SetObjectRotXYZ(o, o->rotation.x, r, o->rotation.z);
    } else if (a->u.walk.angle > 0.0f) {
        o = a->ch->obj;
        ang = d3_YawTo(o, &a->u.walk.end);
        rot = o->rotation.y;
        a->u.walk.angle = ang;
        if (ang <= 0.04 && ang >= -0.04) {
            r = ang + o->rotation.y;
            a->u.walk.angle = 0.0f;
        } else {
            step = (ch_Time - ch_LastUpdate) / 1.1f;
            if (ch->kind & 8)
                step *= 0.4f;
            else if (ch->kind & 0x10)
                step *= 1.4f;
            if (fabs(ang) > 2.0943952f && !(ch->kind & 8))
                r = rot - step * 0.32f;
            else if (fabs(ang) > 1.5707964f)
                r = rot + step * 0.19999999f;
            else if (fabs(ang) > 1.0471976f)
                r = rot + step * 0.14f;
            else if (fabs(ang) > 0.5235988f)
                r = rot + step * 0.08f;
            else
                r = rot + step * 0.04f;
            r = (float)fmod(r, 6.2831855f);
            if (r < 0.0)
                r += 6.2831855f;
            if (r > ang + o->rotation.y)
                r = ang + o->rotation.y;
        }
        d3_SetObjectRotXYZ(o, o->rotation.x, r, o->rotation.z);
    } else {
        o = a->ch->obj;
        p.x = o->pos.x;
        p.y = o->pos.y;
        p.z = o->pos.z;
        d.x = p.x - a->u.walk.end.x;
        d.y = p.y - a->u.walk.end.y;
        d.z = p.z - a->u.walk.end.z;
        if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) > a->u.walk.dist * 1.2) {
            if (a->u.walk.cur >= a->u.walk.pathLen - 1)
                ch_SetPos(a->ch, &a->u.walk.end, 0);
            if (ch->slot)
                ch->slot->stopped = 1;
            sprintf(name, "ch_WalkOnPath(): Have missed my treshhold... %s [%f %f]", a->ch->obj,
                    a->u.walk.end.x, a->u.walk.end.z);
        }
    }
    if (ground && ground != 13 && ch->slot) {
        f = 0.7f;
        if (ch->group == -1 && ch->obj->owner) {
            f = cm_SpeedFactor;
            if (!ch->transport)
                f += 0.2f;
        }
        if (ch->kind & 8) {
            if (ground == 11 || ground == 6)
                ch->slot->speed = (f * ch->walkSpeed) * ch->speedScale * 1.9f;
            else
                ch->slot->speed = (f * ch->walkSpeed) * ch->speedScale * 1.7f;
        } else {
            if (ground == 11 || ground == 6)
                ch->slot->speed = (f * ch->walkSpeed) * ch->speedScale * 2.5f;
            else
                ch->slot->speed = (f * ch->walkSpeed) * ch->speedScale * 2.2f;
        }
    }
  /* clang-format on */
}

/* ---- 0x40a900..0x40b8a0 (worker ch6) ---- */
/* The TU ends at 0x40b580; the script builtins after it are in evtc.c. */

/* 0x40a900, queues a walk to the object's position */
CHACTION *ch_WalkToObject(CHARACTER *ch, D3OBJECT *obj) {
  CHACTION *a = 0;
  struct D3SM *h;
  int x, z;
  float y;
  D3VECTOR4 pos;

  d3_PointToWorld(obj, &obj->pos, &pos.v);
  h = obj->scene->hmap;
  if (!h)
    h = ch_GetSceneHMap(obj->scene);
  if (d3_GetHeightAt(h, &pos.v, &x, &z, &y)) {
    a = ch_AddAction(ch, 0x2d, x, z, d3t_SceneIndex(obj->scene));
    if (a) {
      a->u.walk.flags |= CH_WALK_DEST;
      a->u.walk.dest.x = pos.x;
      a->u.walk.dest.y = pos.y;
      a->u.walk.dest.z = pos.z;
    }
  }
  return a;
}
/* 0x40a9c0, action callback 0x39: walks to a random dummy object if the character is in scene args[0] */

void ch_ActWalk2RndDummy(CHACTION *a) {
  struct D3SM *h;
  int cur, scene;
  D3OBJECT *obj;
  CHACTION *w;
  int x, z;
  float y;
  D3VECTOR4 pos;

  if (!a->count) {
    h = ch_GetHMap(a->ch);
    cur = d3_CurrentScene;
    scene = d3t_SceneIndex(a->ch->scene);
    if (scene != a->args[0]) {
      ch_RemoveAction(a);
      return;
    }
    d3if_SelectScene(scene, 1);
    obj = ch_FindDummy();
    if (obj && h) {
      d3_PointToWorld(obj, &obj->pos, &pos.v);
      if (d3_GetHeightAt(h, &pos.v, &x, &z, &y)) {
        w = ch_InsertAction(a->ch, a, 0x2d, x, z, scene);
        w->u.walk.flags |= CH_WALK_DEST;
        w->u.walk.dest.x = pos.x;
        w->u.walk.dest.y = pos.y;
        w->u.walk.dest.z = pos.z;
        strcpy(w->why, "Walk2RndDummy");
      }
    }
    ch_RemoveAction(a);
    d3if_SelectScene(cur, 1);
  }
}
/* 0x40aaf0, queues a walk to the object, then a turn to the object's direction */

void ch_WalkToObjectTurn(CHARACTER *ch, D3OBJECT *obj) {
  struct D3SM *h;
  CHACTION *a;
  int x, z;
  float y, ang;
  D3VECTOR4 pos, dir;

  h = ch_GetHMap(ch);
  d3_PointToWorld(obj, &obj->pos, &pos.v);
  d3_DirToWorld(obj, &d3_ZAxis.v, &dir.v);
  ang = d3_VecAngle(&d3_ZAxis.v, &dir.v);
  if (d3_GetHeightAt(h, &pos.v, &x, &z, &y)) {
    a = ch_AddAction(ch, 0x2d, x, z, d3t_SceneIndex(obj->scene));
    a->u.walk.flags |= CH_WALK_DEST;
    a->u.walk.dest.x = pos.x;
    a->u.walk.dest.y = pos.y;
    a->u.walk.dest.z = pos.z;
    ch_AddAction(ch, 7, (int)(-ang * 180.0 / 3.1415927f), 1);
  }
}
/* 0x40abd0, action callback 0x37: shows (args[0] != 0) or hides the character */

void ch_ActSetVisible(CHACTION *a) {
  if (!a->count) {
    ch_SetVisible(a->ch, a->args[0]);
    ch_RemoveAction(a);
  }
}
/* 0x40ac00, action callback 0x38: fades the character in (args[0] != 0) or out over 50 time units */

void ch_ActFade(CHACTION *a) {
  CHARACTER *ch = a->ch;
  D3TEXFLAGS f;
  float t;
  CHARACTER *others[32];
  D3TEXFLAGS g;

  if (!a->count) {
    if (!ch->obj->info)
      goto done;
    if (ch_CurrentGroup != ch->group ||
        ch_CurrentScriptGroup != ch->scriptGroup) {
      if (ch->group != -1)
        ch_SetVisible(ch, 0);
      else
        ch_SetVisible(ch, a->args[0]);
      goto done;
    }
    ch_SetVisible(ch, 1);
    memset(&g, 0, sizeof(g));
    g.b[2] &= 0xfe;
    g.b[0] = 0xff;
    d3_SetObjectAlpha(ch->obj, ch->obj->info, g);
    if (ch->transport)
      d3_SetObjectAlpha(ch->transport->obj, ch->transport->obj->info, g);
    if (ch->lowPolyBody)
      d3_SetObjectAlpha(ch->lowPolyBody, ch->lowPolyBody->info, g);
    CHACT_FSTART(a) = (float)(ch_Time - 1);
    ch->flags.all = ch->flags.all & ~CH_NOFADE | 0x40;
  }
  t = a->args[0] ? ((float)ch_Time - CHACT_FSTART(a)) * 0.02f
                 : 1.0f - ((float)ch_Time - CHACT_FSTART(a)) * 0.02f;
  if (!(t > 0.0f))
    t = 0.0f;
  else if (!(t < 1.0f))
    t = 1.0f;
  if (ch->scene == d3_DefaultScene && a->args[0] &&
      !(ch->flags.all & CH_NOFADE) && t < 0.1 &&
      ch_FindNear(ch, others, 30.0f)) {
    CHACT_FSTART(a) = (float)(ch_Time - 1);
    others[0]->flags.all |= CH_NOFADE;
    ch_InsertAction(ch, a, 0x3b, 75);
    return;
  }
  t *= 255.0f;
  memset(&f, 0, sizeof(f));
  f.b[2] &= 0xfe;
  f.b[0] = (unsigned char)t;
  if (t != 255.0f && t != 0.0f) {
    d3_SetObjectAlpha(ch->obj, ch->obj->info, f);
    if (ch->transport)
      d3_SetObjectAlpha(ch->transport->obj, ch->transport->obj->info, f);
    if (ch->lowPolyBody)
      d3_SetObjectAlpha(ch->lowPolyBody, ch->lowPolyBody->info, f);
  }
  if (t == 0.0f || t == 255.0f) {
    ch->flags.fading = 0;
    f.b[2] &= 0xfe;
    f.b[0] = 0xff;
    d3_SetObjectAlpha(ch->obj, ch->obj->info, f);
    if (ch->transport)
      d3_SetObjectAlpha(ch->transport->obj, ch->transport->obj->info, f);
    if (ch->lowPolyBody)
      d3_SetObjectAlpha(ch->lowPolyBody, ch->lowPolyBody->info, f);
    if (t == 0.0f)
      ch_SetVisible(ch, 0);
    else if (t == 255.0f)
      ch_SetVisible(ch, 1);
  done:
    ch_RemoveAction(a);
  }
}
/* 0x40af50, action callback 0x3b: waits args[0] milliseconds */

void ch_ActWait(CHACTION *a) {
  if (!a->count)
    a->args[1] = d3_Time;
  if (d3_Time > (unsigned long)(a->args[1] + a->args[0]) || a->stop)
    ch_RemoveAction(a);
}
/* 0x40af90, drops the character's current group and its script group (-1: none) and the two saved
   scenes; main_StartGame calls it when it starts a game */

void ch_Reset(void) {
  ch_CurrentScriptGroup = ch_CurrentGroup = -1;
  ch_Saved1 = ch_Saved0 = 0;
}
/* 0x40afb0, allocates the action queue and declares the actions */

int ch_Open(void) {
  ch_Queue = mem_Alloc(CH_QUEUE * sizeof(CHACTION), "ch:Open:ActionQueue");
  if (!ch_Queue)
    return 0;
  memset(ch_ActDefinitionsTbl, 0, sizeof(ch_ActDefinitionsTbl));
  memset(ch_List, 0, sizeof(ch_List));
  ch_DeclareAction(7, (CHACTFUNC)ch_ActTurn, 1, "bewegung/dreh_90_rechts", 2);
  ch_DeclareAction(0, (CHACTFUNC)ch_ActAnimOnce, 1, "", 0);
  ch_DeclareAction(0x17, (CHACTFUNC)ch_ActPlay, 1, "", 0);
  ch_DeclareAction(0x2d, (CHACTFUNC)ch_ActWalk, 1, "bewegung/gehen", 3);
  ch_DeclareAction(0x3a, (CHACTFUNC)ch_ActWalkCells, 1, "bewegung/gehen", 3);
  ch_DeclareAction(0x39, (CHACTFUNC)ch_ActWalk2RndDummy, 1, "", 1);
  ch_DeclareAction(0x2e, (CHACTFUNC)ch_ActPlay, 1, "", 1);
  ch_DeclareAction(0x2f, (CHACTFUNC)ch_ActSitDown, 1, "", 0);
  ch_DeclareAction(0x30, (CHACTFUNC)ch_ActStandUp, 1, "", 0);
  ch_DeclareAction(0x31, (CHACTFUNC)ch_ActTakingObject, 1, "", 0);
  ch_DeclareAction(0x32, (CHACTFUNC)ch_ActDroppingObject, 1, "", 0);
  ch_DeclareAction(0x33, (CHACTFUNC)ch_ActMove2Universe, 1, "", 3);
  ch_DeclareAction(0x35, (CHACTFUNC)ch_ActTurnTo, 1, "", 1);
  ch_DeclareAction(0x36, (CHACTFUNC)ch_ActPlayOnce, 1, "", 0);
  ch_DeclareAction(0x37, (CHACTFUNC)ch_ActSetVisible, 1, "", 1);
  ch_DeclareAction(0x38, (CHACTFUNC)ch_ActFade, 1, "", 1);
  ch_DeclareAction(0x3b, (CHACTFUNC)ch_ActWait, 1, "", 1);
  ch_DeclareAction(0x34, (CHACTFUNC)ch_ActUsingGate, 1, "", 5);
  memset(ch_Fades, 0, sizeof(ch_Fades));
  ch_PathMap = ch_MapAlloc(60.0f);
  return 1;
}
/* 0x40b1a0, frees the walk paths, the characters and the action queue */

void ch_Close(void) {
  int i;

  if (ch_PathMap)
    ch_MapFree(ch_PathMap);
  if (ch_Queue) {
    for (i = 0; i < CH_QUEUE; i++) {
      if (ch_Queue[i].type == '-' && ch_Queue[i].u.walk.path) {
        CHPATHPT **p = &ch_Queue[i].u.walk.path;

        mem_Free(*p);
        *p = 0;
      }
    }
  }
  for (i = 0; i < CH_MAX; i++)
    if (ch_List[i])
      ch_Delete(ch_List[i]);
  if (ch_Queue) {
    mem_Free(ch_Queue);
    ch_Queue = 0;
  }
}
/* 0x40b240, deletes every live character and empties ch_List (ls_LoadGame clears the old game with it) */

void ch_DeleteAll(void) {
  int i;

  for (i = 0; i < CH_MAX; i++) {
    if (ch_List[i]) {
      ch_Delete(ch_List[i]);
      ch_List[i] = 0;
    }
  }
}
/* 0x40b270, a cleared queue entry appended to the character's queue */

CHACTION *ch_NewAction(CHARACTER *ch) {
  CHACTION *a, *p;

  a = ch_GetFreeQueueEntry();
  if (!a) {
    err_Message("ch_InsertAction(): Could not ch_GetFreeQueueEntry()");
    return 0;
  }
  memset(a, 0, sizeof(*a));
  if (!CH_ACTIONS(ch))
    CH_ACTIONS(ch) = a;
  else {
    for (p = CH_ACTIONS(ch); p->next; p = p->next)
      ;
    p->next = a;
    a->prev = p;
  }
  a->ch = ch;
  a->count = 0;
  a->func = 0;
  a->next = 0;
  a->started = 0;
  ch_CheckQueue(ch, a);
  return a;
}
/* 0x40b2f0, appends action type to the character's queue; the action's arguments follow */

CHACTION *ch_AddAction(CHARACTER *ch, unsigned int type, ...) {
  /* clang-format off */
    CHACTION *a;
    int i;
    va_list args;

    if (!ch)
        return 0;
    if (!ch_ActDefinitionsTbl[type].func)
        type = 0;
    a = ch_NewAction(ch);
    if (!a)
        return 0;
    a->func = ch_ActDefinitionsTbl[type].func;
    a->type = type;
    a->ch = ch;
    a->count = 0;
    va_start(args, type);
    for (i = 0; i < ch_ActDefinitionsTbl[a->type].nargs; i++)
        a->args[i] = va_arg(args, int);
    a->next = 0;
    a->started = 0;
    if (type == 0x33) {
        if (a->args[1] != -1 && a->args[2] == -1)
            __asm int 3
        if (!a->args[0] && a->args[1] != -1 || a->args[0] && a->args[1] == -1) {
            ch_RemoveAction(a);
            return 0;
        }
    }
    ch_CheckQueue(ch, a);
    if (a->func == (CHACTFUNC)ch_ActAnimOnce)
        a->args[0] = a->type;
    return a;
  /* clang-format on */
}
/* 0x40b400, like ch_AddAction, with func2 called at the animation frame "frame"; no queue check */

CHACTION *ch_AddActionCB(CHARACTER *ch, CHACTCB func2, unsigned char frame,
                         unsigned int type, ...) {
  CHACTION *a;
  int i;
  va_list args;

  if (!ch)
    return 0;
  if (!ch_ActDefinitionsTbl[type].func)
    type = 0;
  a = ch_NewAction(ch);
  if (!a)
    return 0;
  a->func = ch_ActDefinitionsTbl[type].func;
  a->type = type;
  a->ch = ch;
  a->count = 0;
  va_start(args, type);
  for (i = 0; i < ch_ActDefinitionsTbl[a->type].nargs; i++)
    a->args[i] = va_arg(args, int);
  a->next = 0;
  a->started = 0;
  a->func2 = func2;
  a->func2Frame = frame;
  if (a->func == (CHACTFUNC)ch_ActAnimOnce)
    a->args[0] = a->type;
  return a;
}
/* 0x40b4d0, drops the frame callbacks of all actions of characters in the scene */

void ch_ClearSceneCallbacks(D3SCENE *scene) {
  int i;

  for (i = 0; i < CH_QUEUE; i++) {
    if (ch_Queue[i].type && ch_Queue[i].func && ch_Queue[i].ch &&
        ch_Queue[i].ch->scene == scene && ch_Queue[i].func2)
      ch_Queue[i].func2 = 0;
  }
}
/* 0x40b530, attaches the sitting animation at its last frame */

void ch_SetSitAnim(CHARACTER *ch, char *name) {
  D3ANIMSLOT *s;

  ch->sitSlot = s = ch_AttachAni(ch, name, 1);
  ch->slot = 0;
  if (s) {
    d3anim_SetFrame(ch->obj, s, -1);
    ch->sitSlot->flags.b[0] = 1;
    ch->sitSlot->rootFlags &=
        ~3; /* the sit animation must not move the character */
    ch->sitSlot->flags.b[1] |= 0x10;
  }
}
