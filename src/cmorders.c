/* cmorders.c -- the fight orders and the fight loop (0x4d76a0..0x4d8b50): cm_RunCutOrders, cm_FightLoop,
   cm_FightMember, cm_ClearSceneChars. Split from cmfight: the original's cm_RunCutOrders does not know the leaf
   cm_CharObjDistXZ (it reloads x->scene->obj after every call) while cmfight's callers below 0x4d76a0 (cm_Attack,
   cm_NearestEnemy) keep their loads across it (bprobe at 0x4d76a0: only cm_RunCutOrders changes, 847 -> 273); the
   strings 0x60d300..0x60d35f are used only by these functions (cmfight's run ends with cm_PlantEscapeFlag's
   0x60d2f0), the .bss they read (cm_FightPaused 0x6f0ce4 ..) stays cmfight's.
   unit 0x004d76a0..0x004d8b50; boundaries in decl/text.dcl */
#include "d2_types.h"
#include "txt_views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "net.h"
#include "cm.h"
#include "cmfight.h"
#include "cmorders.h"
#include "d2.h"
#include "d3.h"
struct D3SKYLAYER;
struct D3SKY;
struct D3SKYLAYER *d3sky_CreateLayer(struct D3SKY *s, int first, char *tex,
                                     D3TEXFLAGS flags, float scale,
                                     float offset, float vscale,
                                     float voffset); /* 0x45d880 */
#include "d3_tools.h"
#include "d3_quad.h"
#include "d3_light.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#include "menu_types.h"
#define GAPDATA __declspec(align(1)) unsigned char

/* full rebuild: the symbols whose original addresses the code above spells literally */
extern GAPDATA full_data_602568[];

/* the block at 0x936420 is 0x24 bytes: the count then the eight player states at +4 (one object, so the
   0x24-byte memset / memcpy in 0x4cd580 and 0x4cdxx cannot run over a neighbour that LINK placed there) */

#include "f3init.h"
#include "sv.h"
#include "ahm.h"
#include "ai.h"
#include "ch.h"
#include "d3_anim.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_io_a.h"
#include "d3_io_t.h"
#include "d3_sky.h"
#include "d3_sm.h"
#include "d3_vec.h"
#include "err.h"
#include "f3snd.h"
#include "io_text.h"
#include "ls.h"
#include "main.h"
#include "mem.h"
#include "msx.h"
#include "rd.h"
#include "sblib.h"
#include "tb.h"
#include "tr.h"
#include "d3_pose.h"
#include "sv_t.h"
#include "lc.h"
#include "shp.h"
#include "f3gm_types.h"
#include "f3gm.h"
#include "he.h"
#include "amt.h"
#include "am_types.h"
#include "mission.h"
#include "gv.h"
#include "poker.h"
#include "gfx.h"
/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: tr.c defines it returning int; this unit's callers read the 16-bit result (mov si,ax / movzx): the original's units saw a 16-bit declaration */
/* clang-format on */
#define CM_KEEPER_FLAG                                                                               \
  0x800000 /* flags1c8 bit 23 (he.c HE_LOVER_FLAG: has a keeper; f3gm.c ORD_F1C8_ANEW): message 0x19 \
              may not set it on a character that has it */
typedef struct
    CMCUTTYPEMSG { /* 0x7c bytes, the data of the system message 0x11 cm_RunSceneParty sends (cm_SendExSysMessage) */
  int party;       /* 0x00, the party's id (G28REC.id) */
  char text[0x78]; /* 0x04, "cut_type:%i" with the scene kind */
} CMCUTTYPEMSG;
typedef struct
    CMFIELD { /* the head of one field of a field block (G17FIELDS.buf); its values follow at 0x04 */
  signed char size;      /* 0x00, a value's size: 1, 2 or 4 bytes */
  signed char n;         /* 0x01, the values */
  unsigned short offset; /* 0x02, the field's offset in the record */
  int values[1];         /* 0x04, the values */
} CMFIELD;
typedef struct
    CMGRENADE {  /* 0x10 bytes, one of the 32 thrown bombs of cm_GrenadesArr */
  D3OBJECT *obj; /* the object "ob_BOMBE", 0 = a free slot */
  D3PATH *anim;  /* 0x04, its flight path (d3anim_CreatePath) */
  int x, y;      /* 0x08, the target cell */
} CMGRENADE;

/* dcp unit split: the declarations of cm before the moved functions */

extern struct D3OBJECT *cm_PointList[32];
extern AICHAR cm_FightersTbl[32];
extern int cm_CharInfoWindows[32];
extern int cm_UnreadBss;

/* declarations of cmfight between its functions that the moved functions read */

/* 0x4d76a0, runs the orders of the fighters of the cutscene record rec (its 16 entries; until the fight has a winner):
   an entry whose last order message went out (orderSlot 1 or no longer pending) takes its next step by its state:
   5 stop (command 7), 1 / 7 walk to a cell ("cmb_<netId>" placed near it, command 6 on arrival), 2 attack the fighter
   stateArg (in range the hit is rolled as in cm_Attack, with cm_DefenseFactor for the defender's side; the pot 0x174
   and the bomb 0x176 have their own ranges; ranged weapons first walk to a free cell in reach; the stunning weapons
   0x16e / 0x172 step back after a landing blow), 3 walk to a cell and stand (command 1), 6 carry goods: to the
   dummy (step 0, command 4), to the goods store "dummy_sp_OFF_WARENSAVE" / "dummy_sp_DEF_WARENSAVE" of the side (step
   1) and back (step 2, command 5), 4 follow the owner of a dummy (command 3, or cm_Attack on an enemy in reach),
   8 hold (command 6). A finished order sends the entry back to state 0 (cm_SendCutEntry). A dead fighter with a
   weapon frees its entry and ends the run. */
void cm_RunCutOrders(CMCUTINFO *rec) {
  AICHAR *tgt = 0;
  D3SM *h = d3_DefaultScene->hmap;
  CMCUTENTRY m;
  CMCUTENTRY *p;
  AICHAR *c, *x;
  AIWEAPON *k;
  AIOBJ *item;
  CMCUTINFO *other;
  CMCUTENTRY *e;
  D3OBJECT *o;
  D3VECTOR4 q;
  char name2[0x30];
  char name3[0x30];
  char name1[0x30];
  char name7[0x30];
  int slot, i, n, b, hit, ix, iz, st, cx, cz, r;
  float py;

  for (slot = 0; slot < 16; slot++) {
    if (cm_FightWinner != 0)
      return;
    p = &rec->entries[slot];
    if (p != 0)
      m = *p;
    if (p->state == 0 || p->charId == -1)
      continue;
    if (p->state == 5)
      c = gm_FindChar(p->charId);
    else
      c = cm_FindFighter(p->charId);
    k = cm_CharWeapon(c);
    if ((c == 0 || c->health == 0) && k != 0) {
      p->charId = -1;
      p->state = 0;
      return;
    }
    switch (p->state) {
    case 5:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      m.charId = c->netId;
      m.state = 0;
      cm_SendFightCommand(c, 7, &m);
      p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      break;
    case 1:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      if (p->b0c == 0) {
        if (cm_FindNearCell(p->stateArg, p->x, &ix, &iz) == 0)
          break;
        sprintf(name1, "cmb_%i", c->netId);
        p->b0c = 1;
        cm_SendFightCommand(c, 6, &m);
        p->orderSlot = cm_SendObjCell(name1, ix, iz, 0);
        break;
      }
      d3sm_GetVertex(h, p->stateArg, p->x, &q.v);
      if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 30.0f))
        break;
      m.charId = c->netId;
      m.state = 0;
      cm_SendFightCommand(c, 6, &m);
      p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      break;
    case 2:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      x = cm_FindFighter(p->stateArg);
      if (x != 0 && (x->health == 0 || x->scene->obj->type == 1 || c == 0 ||
                     c->health == 0)) {
        m.charId = c->netId;
        m.state = 0;
        cm_SendFightCommand(c, 6, &m);
        p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
        break;
      }
      if (k->kind == 1 || k->kind == 2) {
        item = cm_CharWeaponItem(c);
        if (item != 0 && item->usesLeft <= 0) {
          m.charId = c->netId;
          m.state = 0;
          p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
          break;
        }
      }
      b = 1;
      if (k->id != OBJ_BOMBE) {
        if (k->id == OBJ_TOPFGRANATE) {
          if (x != 0) {
            D3OBJECT *xo = x->scene->obj;
            if (cm_CharObjDistXZ(c, xo) > k->range)
              b = 0;
            if (p->b0c == 0 &&
                cm_CharObjDistXZ(c, xo) < k->range * 0.1)
              b = 0;
          } else {
            if (cm_CharCellDistXZ(c, p->x, p->z) > k->range)
              b = 0;
            if (p->b0c == 0 &&
                cm_CharCellDistXZ(c, p->x, p->z) < k->range * 0.1)
              b = 0;
          }
        } else if (x != 0) {
          if (cm_CharObjDistXZ(c, x->scene->obj) > k->range)
            b = 0;
        } else if (cm_CharCellDistXZ(c, p->x, p->z) > k->range)
          b = 0;
      } else {
        b = 0;
        if (p->turn == 0 && p->b0c == 0) {
          if (cm_FindNearCell(p->x, p->z, &ix, &iz) != 0) {
            p->x = ix;
            p->z = iz;
            cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
          }
          p->b0c = 1;
        } else if (c->scene->actions == 0 && p->b0c != 0) {
          d3sm_GetVertex(h, p->x, p->z, &q.v);
          if (d3_VecEqual(&q.v, &c->scene->obj->pos, 120.0f) != 0)
            b = 1;
          else
            b = 0;
        }
      }
      if (b != p->turn || c->scene->actions == 0) {
        p->turn = b;
        if (b != 0) {
          if (k->kind == 2)
            hit = 1;
          else {
            AICHAR *side = c->side;
            r = util_Random(0xff);
            if (side == cm_FightDefender)
              st = (int)((k->accuracy * 0.01) * c->sk83 * cm_DefenseFactor);
            else
              st = (int)((k->accuracy * 0.01) * c->sk83);
            if (r > 0xff - st)
              hit = 1;
            else
              hit = 0;
          }
          if (hit != 0) {
            if (x != 0) {
              n = cm_Random(k->dmgMax - k->dmgMin) + k->dmgMin;
              p->damage = (int)((unsigned int)n * x->f01c * 0.01);
            } else {
              n = cm_Random(k->dmgMax - k->dmgMin) + k->dmgMin;
              p->damage = (int)((double)(unsigned int)n * 9.0);
            }
          } else
            p->damage = 0;
          p->kill = hit;
          if (hit != 0 && c->side != 0 && ai_InventoryHas(c->side, OBJ_WAFFENGIFT) != 0)
            p->damage = (int)(p->damage * 1.25f);
          if (cm_CutChar->netId == cm_FightOwner && k->kind == 0 && x != 0) {
            other = 0;
            n = cm_FightRecord->used;
            for (i = 0; i < n; i++) {
              if (cm_FightRecord->members[i] != -1 && rec != &cm_CutInfos[i]) {
                other = &cm_CutInfos[i];
                break;
              }
            }
            e = cm_CutEntrySlot(other, x);
            if (e->orderSlot == -1 || cm_GetSlotState(e->orderSlot) != 0) {
              st = e->state;
              e->orderSlot = -1;
              if (st == 0) {
                item = cm_CharWeaponItem(x);
                if (item != 0 && item->usesLeft > 0) {
                  cm_SendSetField(c->netId, 0x1c8, 4, 0x20000000, 0);
                  e->orderSlot = cm_OrderAttack(other, x, c, 0, 0);
                }
              }
            }
          }
        }
      }
      if (k->kind == 0) {
        if (p->turn != 0)
          goto strike;
        if (c->scene->actions == 0 && p->held == 0) {
          if (!d3_GetHeightAt(h, &x->scene->obj->pos, &ix, &iz, &py))
            break;
          p->x = ix;
          p->z = iz;
          sprintf(name2, "cmb_%i", c->netId);
          p->orderSlot = cm_SendObjCell(name2, ix, iz, x->scene->obj->name);
        }
      } else if (k->kind == 1 || k->id == OBJ_TOPFGRANATE) {
        if (p->turn != 0)
          goto strike;
        if (c->scene->actions == 0 && p->held == 0) {
          if (!d3_GetHeightAt(h, &c->scene->obj->pos, &cx, &cz, &py))
            break;
          if (x != 0 &&
              !d3_GetHeightAt(h, &x->scene->obj->pos, &p->x, &p->z, &py))
            break;
          if (cm_BestCellNear(c, p->x, p->z, (int)(k->range / h->cell.x * 0.9),
                              &ix, &iz) != 0)
            p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
        }
      }
      if (p->turn != 0) {
      strike:
        if (c->scene->actions == 0) {
          if (k->kind == 2 && p->kill != 0) {
            cm_SendSetField(c->netId, 0x1c8, 4, 0x20000000, 0);
            cm_SendFightCommand(c, 2, p);
            m.charId = c->netId;
            m.state = 0;
            if (!d3_GetHeightAt(h, &c->scene->obj->pos, &d2_HelpX,
                                &d2_HelpY, &py))
              break;
            if (cm_BestCellNear(c, d2_HelpX, d2_HelpY, 0xc, &ix, &iz) !=
                0)
              p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
            p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
          } else {
            cm_SendSetField(c->netId, 0x1c8, 4, 0x20000000, 0);
            p->orderSlot = cm_SendFightCommand(c, 2, p);
          }
        }
      }
      if ((k->id == OBJ_GIFTDOLCH || k->id == OBJ_SCHATTENDOLCH) && p->kill != 0) {
        if (!d3_GetHeightAt(h, &c->scene->obj->pos, &d2_HelpX,
                            &d2_HelpY, &py))
          break;
        if (cm_BestCellNear(c, d2_HelpX, d2_HelpY, 0xc, &ix, &iz) != 0)
          p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
        m.charId = c->netId;
        m.state = 0;
        p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
        break;
      }
      break;
    case 3:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      if (p->b0c == 0 && !d3_VecEqual(&q.v, &c->scene->obj->pos, 50.0f) &&
          cm_FindNearCell(p->stateArg, p->x, &ix, &iz) != 0) {
        sprintf(name3, "cmb_%i", c->netId);
        p->b0c = 1;
        p->orderSlot = cm_SendFightCommand(c, 6, &m);
        p->orderSlot = cm_SendObjCell(name3, ix, iz, 0);
      }
      d3sm_GetVertex(h, p->stateArg, p->x, &q.v);
      if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 50.0f))
        break;
      cm_SendFightCommand(c, 1, &m);
      m.charId = c->netId;
      m.state = 0;
      p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      break;
    case 6:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      if (d3_FindObject(0, 0x40, 0, p->dummy) == 0) {
        cm_SendFightCommand(c, 6, &m);
        m.charId = c->netId;
        m.state = 0;
        p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      }
      {
      struct CHACTION *act = c->scene->actions;
      if (p->storeStep == 0) {
        if (act == 0) {
          p->b0c = 1;
          cm_SendFightCommand(c, 6, &m);
          if (cm_FindNearCell(p->storeX, p->storeZ, &ix, &iz) == 0)
            break;
          p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
          break;
        }
        d3sm_GetVertex(h, p->storeX, p->storeZ, &q.v);
        if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 50.0f))
          break;
        cm_SendFightCommand(c, 4, &m);
        m.storeStep = 1;
        p->orderSlot = cm_SendCutEntryUpdate(rec->playerId, &m);
        break;
      } else if (p->storeStep == 1) {
        if (act != 0)
          break;
        if (c->side == cm_FightAttacker)
          o = d3_FindObject(0, 0x100, 0, "dummy_sp_OFF_WARENSAVE");
        else
          o = d3_FindObject(0, 0x100, 0, "dummy_sp_DEF_WARENSAVE");
        d3_PointToWorld(o, &o->pos, &q.v);
        if (!d3_GetHeightAt(h, &q.v, &ix, &iz, &py))
          break;
        if (cm_FindNearCell(ix, iz, &ix, &iz) == 0)
          break;
        m.storeX = ix;
        m.storeZ = iz;
        m.storeStep = 2;
        cm_SendCutEntryUpdate(rec->playerId, &m);
        p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
        break;
      } else if (p->storeStep == 2) {
        d3sm_GetVertex(h, p->storeX, p->storeZ, &q.v);
        if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 50.0f))
          break;
        cm_SendFightCommand(c, 5, &m);
        m.charId = c->netId;
        m.state = 0;
        p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
        break;
      }
      }
      break;
    case 4:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      o = d3_FindObject(0, 0x40, 0, p->dummy);
      if (o != 0) {
        tgt = o->owner;
        d3_PointToWorld(o, &o->pos, &q.v);
        if (tgt == 0 || (cm_OtherBuilding(c, tgt) != 0 &&
                         (tgt->health == 0 ||
                          !d3_VecEqual(&q.v, &tgt->scene->obj->pos, 49.5f)))) {
          if (p->b0c == 0 && !d3_VecEqual(&q.v, &c->scene->obj->pos, 49.5f) &&
              cm_FindNearCell(p->cellX, p->cellZ, &ix, &iz) != 0) {
            p->b0c = 1;
            p->cellX = ix;
            p->cellZ = iz;
            cm_SendFightCommand(c, 6, &m);
            p->orderSlot = cm_SendObjCell(c->scene->obj->name, ix, iz, 0);
            break;
          }
          if (p->b0c == 1 && c->scene->actions == 0 &&
              !d3_VecEqual(&q.v, &c->scene->obj->pos, 49.5f)) {
            p->b0c = 0;
            break;
          }
          if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 49.5f))
            break;
          cm_SendFightCommand(c, 3, &m);
          m.charId = c->netId;
          m.state = 0;
          p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
          break;
        }
      }
      d3_PointToWorld(o, &o->pos, &q.v);
      if (cm_OtherBuilding(c, o->owner) != 0 && tgt->health > 0 &&
          d3_VecEqual(&q.v, &tgt->scene->obj->pos, 49.5f)) {
        p->orderSlot = cm_Attack(rec, c, o->owner);
        break;
      }
      if (tgt->health > 0)
        break;
      m.charId = c->netId;
      m.state = 0;
      p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      break;
    case 7:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      if (p->b0c == 0) {
        if (cm_FindNearCell(p->stateArg, p->x, &ix, &iz) == 0)
          break;
        sprintf(name7, "cmb_%i", c->netId);
        p->b0c = 1;
        cm_SendFightCommand(c, 6, &m);
        p->orderSlot = cm_SendObjCell(name7, ix, iz, 0);
        break;
      }
      d3sm_GetVertex(h, p->stateArg, p->x, &q.v);
      if (!d3_VecEqual(&q.v, &c->scene->obj->pos, 30.0f))
        break;
      m.charId = c->netId;
      m.state = 0;
      cm_SendFightCommand(c, 6, &m);
      p->orderSlot = cm_SendCutEntry(rec->playerId, &m);
      break;
    case 8:
      if (p->orderSlot != 1 && cm_GetSlotState(p->orderSlot) == 0)
        break;
      p->orderSlot = -1;
      if (p->b0c != 0)
        break;
      p->b0c = 1;
      p->orderSlot = cm_SendFightCommand(c, 6, &m);
      break;
    }
    cm_OrderTicksVal += 0x1f;
  }
}


/* 0x4d88c0, the fight loop: starts one of two fight tracks, then runs until the fight ends (cm_FightWinner / cm_FightSettled): the pause
   toggle (DIK_SPACE) with the character animations and the "pause" text, the frame of the UI, and every 0x15e timer calls
   the characters' fight-AI (0x4d2f80) and the fighters' commands (0x4d76a0). Ends with the end-of-fight code 0x4d6b70. */

void cm_FightLoop(CMCUTINFO *a, int ctx) {
  unsigned int t;
  int i, r;
  AICHAR *o;

  t = tb_Calls - 0x15e;
  r = util_Random(100);
  cm_CollectSceneChars();
  cm_BuildFightUI(a);
  cm_FightAmbient = 0;
  if (r < 0x32)
    cm_FightAmbient = msx_PlayAmbient("Athmos\\Kampfathmo_1.mp3", 0xb);
  else
    cm_FightAmbient = msx_PlayAmbient("Athmos\\Kampfathmo_2.mp3", 0xb);
  cm_FightPaused = 0;
  while (sv_RunFrame(cm_FightLoop, 0xfd6c6) != 0 && cm_FightSettled == 0) {
    if ((ai_GameFlags & 4) == 0 && dii_Last == DIK_SPACE) {
      cm_FightPaused = cm_FightPaused == 0;
      for (i = 0; i < 32; i++) {
        o = ai_SceneCharsEntries[i];
        if (o != 0 && o->scene->scene == d3_DefaultScene)
          ch_PauseAnim(o->scene, cm_FightPaused);
      }
      sv_SetStatusText("");
    }
    if (cm_FightPaused != 0)
      sv_SetStatusText(txt_Ptrs[TXT_K_ALLGEMEIN_PAUSE]);
    else
      cm_FightFrame(a);
    if (cm_FightWinner == 0 && cm_FightSettled == 0 && cm_FightPaused == 0) {
      if (tb_Calls > t + 0x1a4) {
        for (i = 0; i < cm_FightRecord->used; i++) {
          if (cm_FightRecord->members[i] != -1) {
            o = gm_FindChar(cm_FightRecord->members[i]);
            if (o != 0 && o->kind != 6 && o->kind != 7)
              cm_GiveFightOrders(o);
          }
        }
        t = tb_Calls;
      }
      if (cm_CutChar->netId == cm_FightOwner) {
        cm_CheckFightWinner(cm_FightRecord);
        for (i = 0; i < cm_FightRecord->used; i++) {
          if (cm_FightRecord->members[i] != -1)
            cm_RunCutOrders(&cm_CutInfos[i]);
        }
      }
    }
    if (cm_FightWinner != 0 || cm_FightSettled != 0)
      sv_PopRequest = 1;
  }
  cm_CloseFightUI();
}
/* 0x4d8b10, the fight member callback (kind 3, cm_KindsArr[].askPlayer: a the member record, ctx the party's
   context): on the first run of the scene party only the fight result (cm_FightResult), on the later runs the
   fight loop, which gets the callback's two arguments (VC6 tail-jumps to it; the one-argument cm_FightResult
   call is not a tail call because the callee's argument count differs from the caller's) */

void cm_FightMember(CMCUTINFO *a, int ctx) {
  if (cm_ScenePartyRuns == 0) {
    cm_FightResult(a);
    return;
  }
  cm_FightLoop(a, ctx);
}
/* 0x4d8b30, clears the 16 ints at 0x92ca80 */

void cm_ClearSceneChars(void) {
  memset(cm_SceneChars, 0, sizeof(cm_SceneChars));
}
