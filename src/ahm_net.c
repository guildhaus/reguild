/* ahm_net: the functions 0x004ec490..0x004ed170 of the original, split from ahm
   unit 0x004ec490..0x004ed170, named by guess; boundaries in decl/text.dcl */
#include "txt_views.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ahm.h"
#include "ahm_net.h"
#include "ai_char.h"
#include "f3gm.h"
#include "net.h"
#include "vfs.h"
#include "he.h"
#include "ls.h"
#include "main.h"
#include "mem.h"
#include "tr.h"

extern AICHAR ai_Chars[768]; /* 0x770b80, the characters (f3gmt.c) */

/* clang-format off */
unsigned short util_Random(unsigned short n);  /* 0x42ec00, @original: the function masks its argument to 16 bits (0x42ec00: test si,si; and esi,0xffff) and the shuffler passes the count through mov cx,WORD PTR ds:0x6f0e28 (0x4eadd8), so this TU's callers were compiled against the 16-bit parameter and result; every calling unit declares it so) */
/* clang-format on */

/* dcp unit split: the declarations of ahm before the moved functions */
#define ahm_min(a, b) (((a) < (b)) ? (a) : (b))
#define ahm_max(a, b) (((a) > (b)) ? (a) : (b))
static __inline int ahm_ClampAttr(char *s) {
  int v;
  v = atoi(s);
  v = v & ((v <= 0) - 1);
  if (v >= 0xfc)
    v = 0xfc;
  return v;
}
static __inline double ahm_ClampShare(char *s) {
  return ahm_min(ahm_max(atof(s) * 0.01, 0.0), 1.0);
}

#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ec490, posts the type 99 message (0x4c6170) that makes the alchemist building o (kind 0x1e) create its owner character from the walk step s: o's id, the
   step's prototype entry, the step's name indexes x / y and the +8 of the recipe entry whose id is the prototype's place id (ahm_FindRecipe); -1 when there is no
   such recipe entry. The prototype is copied with its union assignment: that is what makes VC6 hold the entry's address in a register (lea [s+4]). */

int ahm_SendCreateAlchemist(AIBLD *o, AHMSTEP *s) {
  AIBLD *obj = o;
  AHMGRID *g;
  AHMCREATEMSG m;

  g = ahm_FindRecipe(s->grid.plr.id);
  if (g == 0)
    return -1;
  m.building = obj->id;
  m.proto = s->grid;
  m.x = s->x;
  m.y = s->y;
  m.value = g->rcp.b;
  return cm_SendCreateAlchemist(&m);
}
#endif

#define AHM_ZERO6(m) memset(m, 0, 24)

/* 0x4ec500, server:0x1000b0d0, creates the alchemist character for the alchemist building m->building (kind 0x1e) from the creation message m: the first free slot
   of ai_Chars (or one of kind 0xf), its start values, the age and the four skills of the player prototype, the names m->x / m->y, the relations
   to all others random -0x20 .. 0x1f; the building's record ("ahm_AllocAhmInfo") gets the character, the shares and the first place with its
   value, and the building's place object (kind 6) is emptied and gets the place's good. Returns the character id or 0xffff. */
int ahm_CreateAlchemist(AHMCREATEMSG *m) {
  AIBLD *o;
  AICHAR *c;
  AIOBJ *g;
  AIOBJ *place;
  int n, i, j;
  float v;

  gm_FindById(&o, 0, 0, m->building);
  if (o == 0)
    return 0xffff;
  if (ai_BTypesPtr[o->type].kind != gt_DOMIZIL)
    return 0xffff;
  for (n = 0; n < 0x300; n++)
    if (ai_Chars[n].id == 0xffff)
      break;
  if (n == 0x300) {
    for (n = 0; n < 0x300; n++)
      if (ai_Chars[n].kind == 0x0f)
        break;
    if (n == 0x300)
      return 0xffff;
  }
  if (ai_Chars[n].kind == 0x0f)
    ai_CharCount--;
  c = &ai_Chars[n];
  memset(c, 0, sizeof(AICHAR));
  ai_Chars[n].netId = -1;
  ai_Chars[n].id = 0xffff;
  for (i = 0; i < 8; i++)
    ai_Chars[n].relatives[i] = -1;
#ifdef REGUILD_TARGET_server
  ai_CharCount++;
  c->id = (unsigned short)n;
  c->bld2 = o;
  c->bld = o;
#else
  c->bld2 = o;
  c->bld = o;
  ai_CharCount++;
  c->id = (unsigned short)n;
#endif
  c->netId = ai_NextObjectId;
  c->kind = 0;
  c->v1f0 = 0;
  c->partner = -1;
  c->b215 = 0;
  c->b216 = 0;
  c->b217 = 0;
  c->mask = 1;
  ai_NextObjectId++;
  c->mood3Rate = 1.0f;
  c->health = 100;
  c->age = m->proto.plr.attr[4];
  c->jobId = 0x52;
  c->officeKind = 0;
  c->title = 0;
  c->ownName[0] = 0;
  c->v190 = 4;
  c->money = 0;
  c->level = 1;
  c->picture = -1;
  c->partyId = -1;
  c->w050 = 0x7fff;
  for (i = 0; i < 5; i++)
    c->skills[i] = (unsigned char)(util_Random(0x40) + 0x54);
  c->sex = 0;
#ifndef REGUILD_TARGET_server /* the server keeps no names */
  strcpy(c->first, txt_Ptrs[TXT_AHM_VN_BEGIN + m->x]);
  strcpy(c->family, txt_Ptrs[TXT_AHM_NN_BEGIN + m->y]);
#endif
  c->f01c = 1000.0f;
  v = util_RandomSq();
  c->f020 = 12.0f;
  c->f014 = v * 7.0f + 30.0f - 2.0f;
  c->f010 = c->f01c * 0.33f + (float)util_Random((int)(c->f01c * 0.2f)) -
            c->f01c * 0.1f;
  c->f018 = c->f01c;
  for (j = 0; j < 0x300; j++) {
    f3gmt_Relations_tbl[j][c->id] = (signed char)util_Random(0x40) - 0x20;
    ai_RelationMem_arr[j][c->id] = 0;
    f3gmt_Relations_tbl[c->id][j] = (signed char)util_Random(0x40) - 0x20;
    ai_RelationMem_arr[c->id][j] = 0;
  }
#ifndef REGUILD_TARGET_server /* no stage or head on the server */
  g = gm_Query(o->objList, 1, 0, ob_ALCHIMISTENKAMMER);
  gm_PlaceOnStage(c->netId, o->id, g != 0 ? g->objId : -1, 0, 0);
  gm_ChooseHeadIcon(c);
#endif
  if (o->ahm == 0)
    o->ahm = mem_Alloc(sizeof(AHMREC), "ahm_AllocAhmInfo");
  memset(o->ahm, 0, sizeof(AHMREC));
  o->ahm->id = c->netId;
  o->ahm->value = ((float)m->proto.plr.attr[3] * 0.003968254f + 1.0f) * 0.5f;
  o->ahm->share[0] = m->proto.plr.attr[0];
  o->ahm->share[1] = m->proto.plr.attr[1];
  o->ahm->share[2] = m->proto.plr.attr[2];
  o->ahm->share[3] = m->proto.plr.attr[3];
  o->ahm->slots[0].id = m->proto.plr.id;
  place = gm_Query(o->objList, 2, 6, 0, ob_POTENTIAL);
  if (place != 0) {
    while (place->items != 0)
      gm_RemoveObject(&place->list, *place->items);
  }
  o->ahm->slots[0].v = m->value;
  if (place != 0)
    gm_AddObjekt(place->objId, m->proto.plr.id, 2);
  gm_RefreshGoodsLists(ai_OwnPlayer);
  c->flags1cc |= 4;
  return c->id;
}
#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ec940, the message 'SsCa' (cm_SendCommand) of the character c with the id and the value v clamped to 0 .. 1; -1 when c has no object (0x4eaad0) */

int ahm_SendSetShare(AICHAR *c, int id, float v) {
  AHMORDER m;

  if (ahm_HasRecord(c) == 0)
    return -1;
  AHM_ZERO6(&m);
  m.charId = c->netId;
  m.tag = AHM_CMD_SET_SHARE;
  m.id = id;
  m.value.f = min(max(v, 0.0f), 1.0f);
  return cm_SendCommand(&m);
}
#endif
/* 0x4eca00, server:0x1000b4a0, the 'SsCa' handler: sets the share m->id (0 .. 3) of the record rec (+8 .. +0xb) to the value m->value.f times 252 (the inverse of 0x4eab20); 0 for
   another number */

int ahm_SetShare(AHMORDER *m, AHMREC *rec) {
  AHMREC *r = rec;

  switch (m->id) {
  case 0:
    r->share[0] = (char)(int)(m->value.f * 252.0f);
    return 1;
  case 1:
    r->share[1] = (char)(int)(m->value.f * 252.0f);
    return 1;
  case 2:
    r->share[2] = (char)(int)(m->value.f * 252.0f);
    return 1;
  case 3:
    r->share[3] = (char)(int)(m->value.f * 252.0f);
    return 1;
  default:
    return 0;
  }
}
#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ecaa0, the message 'Rdaa' (cm_SendCommand) of the character c with the table entry of id: its id and +8; -1 when c has no object or no free place (0x4eac20) or the entry does not exist */

int ahm_SendAddPlace(AICHAR *c, int id) {
  AHMGRID *g;
  AHMORDER m;

  if (ahm_HasRecord(c) == 0)
    return -1;
  if (ahm_HasFreeSlot(c) == 0)
    return -1;
  g = ahm_FindRecipe(id);
  if (g == 0)
    return -1;
  AHM_ZERO6(&m);
  m.charId = c->netId;
  m.tag = AHM_CMD_ADD_PLACE;
  m.id = g->rcp.id;
  m.value.i = g->w[2];
  return cm_SendCommand(&m);
}
#endif
/* 0x4ecb30, server:0x1000b540, puts the order m (+8 the id, +0x10 the value) into the first free place of the record rec (6 pairs at +0xc) of the object o (+0x5d the list); 0 when all are in use */

int ahm_AddPlace(AHMORDER *m, AHMREC *rec, AIBLD *o) {
  AIBLD *obj = o;
  AHMREC *r = rec;
  int i;
  AIOBJ *sp;
  AHMSLOT *q;

  q = r->slots;
  i = 0;
  do {
    if (q->id == 0) {
      sp = gm_Query(obj->objList, 2, 6, 0, ob_POTENTIAL);
#ifdef REGUILD_TARGET_server
      m->nextObjectId = ai_NextObjectId; /* the server hands out the ids */
#else
      if (net_Conn_rec.s !=
          INVALID_SOCKET) /* a network game: the server's id counter wins */
        ai_NextObjectId = m->nextObjectId;
#endif
      r->slots[i].id = m->id;
      r->slots[i].v = m->value.f;
      if (sp != 0)
        gm_AddObjekt(sp->objId, m->id, 2);
      gm_RefreshGoodsLists(ai_OwnPlayer);
      return 1;
    }
    i++;
    q++;
  } while (i < 6);
  return 0;
}
/* 0x4ecbc0, server:0x1000b5d0, removes the place of the id m->id from the record rec and from the list of the object o; 0 when there is none */

int ahm_RemovePlace(AHMORDER *m, AHMREC *rec, AIBLD *o) {
  AIBLD *obj = o;
  AHMREC *r = rec;
  int i;
  AIOBJ *sp;
  AHMSLOT *q;

  q = r->slots;
  i = 0;
  do {
    if (q->id == m->id) {
      sp = gm_Query(obj->objList, 2, 6, 0, ob_POTENTIAL);
      if (sp != 0)
        gm_RemoveObject(&sp->list, m->id);
      r->slots[i].id = 0;
      r->slots[i].v = 0.0f;
      return 1;
    }
    i++;
    q++;
  } while (i < 6);
  return 0;
}
#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ecc30, the message 'cRSa' (0x4c61b0) of the character c for the place id with the value v clamped to 0 .. 1; -1 when c has no object or no such place (0x4eabe0) */

int ahm_SendSetPlaceValue(AICHAR *c, int id, float v) {
  AHMORDER m;

  if (ahm_HasRecord(c) == 0)
    return -1;
  if (ahm_SlotOf(c, id) == 0)
    return -1;
  AHM_ZERO6(&m);
  m.charId = c->netId;
  m.tag = AHM_CMD_SET_PLACE;
  m.id = id;
  m.value.f = min(max(v, 0.0f), 1.0f);
  return cm_SendCommand(&m);
}
#endif
/* 0x4ecd10, server:0x1000b640, the 'cRSa' handler: sets the value of the place m->id in the record rec to m->value.f; 0 when there is none */

int ahm_SetPlaceValue(AHMORDER *m, AHMREC *rec) {
  AHMREC *r = rec;
  int i;

  for (i = 0; i < 6; i++) {
    if (r->slots[i].id == m->id) {
      r->slots[i].v = m->value.f;
      return 1;
    }
  }
  return 0;
}
#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ecd50, the message 'SmSa' (0x4c61b0) of the character c with the value v; -1 when c has no object */

int ahm_SendAddValue(AICHAR *c, float v) {
  AHMORDER m;

  if (ahm_HasRecord(c) == 0)
    return -1;
  AHM_ZERO6(&m);
  m.tag = AHM_CMD_ADD_VALUE;
  m.charId = c->netId;
  m.value.f = v;
  return cm_SendCommand(&m);
}
#endif
/* 0x4ecdb0, server:0x1000b680, the 'SmSa' handler: adds m->value.f to the value at +4 of the record rec, clamped to 0 .. 1 (the windows.h min / max macros on the sum in a local; the 0.0f / 1.0f are the pooled literals ai_FloatZero / ai_FloatOne) */

int ahm_AddValue(AHMORDER *m, AHMREC *rec) {
  AHMREC *r = rec;
  float f;

  f = m->value.f + r->value;
  f = min(max(f, 0.0f), 1.0f);
  r->value = f;
  return 1;
}
#ifndef REGUILD_TARGET_server /* server.dll sends no alchemist message: the clients do (the server has the handlers) */
/* 0x4ece10, the message 'ErFi' (cm_SendCommand) of the character c; -1 when c has no object */

int ahm_SendDelete(AICHAR *c) {
  AHMORDER m;

  if (ahm_HasRecord(c) == 0)
    return -1;
  AHM_ZERO6(&m);
  m.tag = AHM_CMD_DELETE;
  m.charId = c->netId;
  return cm_SendCommand(&m);
}
#endif
/* 0x4ece60, server:0x1000b6e0, the 'ErFi' handler (the order m unread): deletes the alchemist of the record rec (+0 the character id): clears its object pointers, removes the places from the list of the object o, zeroes the record; 0 when the character is gone */

int ahm_DeleteAlchemist(AHMORDER *m, AHMREC *rec, AIBLD *o) {
  AICHAR *c;
  AIOBJ *sp;
  AHMSLOT *q;
  int i;

  c = gm_FindChar(rec->id);
  if (c != 0) {
    sp = gm_Query(o->objList, 2, 6, 0, ob_POTENTIAL);
    c->bld2 = 0;
    c->bld = 0;
    q = rec->slots;
    for (i = 6; i != 0; i--) {
      if (q->id != 0) {
        if (sp != 0)
          gm_RemoveObject(&sp->list, q->id);
        q->id = 0;
        q->v = 0.0f;
      }
      q++;
    }
    memset(rec, 0, sizeof(AHMREC));
    gm_KillSpieler(c->id, 1);
    return 1;
  }
  return 0;
}
#ifndef REGUILD_TARGET_server /* server.dll writes no alchemist record */
/* 0x4ecf10, writes the record of the object o (+0x65; a blank one with id -1 when it has none) to the file f: id (4), float (4), 4 shares (1 each), 6 places (2 x 4); 1 when all was written */

int ahm_WriteRecord(void *f, AIBLD *o) {
  AIBLD *obj = o;
  AHMREC *r;
  AHMREC blank;
  int i;

  r = obj->ahm;
  memset(&blank, 0, sizeof(blank));
  blank.id = -1;
  if (r == 0)
    r = &blank;
  if (vfs_fwrite(&r->id, sizeof(r->id), 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&r->value, sizeof(r->value), 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&r->share[0], 1, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&r->share[1], 1, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&r->share[2], 1, 1, f) <= 0)
    return 0;
  if (vfs_fwrite(&r->share[3], 1, 1, f) <= 0)
    return 0;
  for (i = 0; i < 6; i++) {
    if (vfs_fwrite(&r->slots[i].id, sizeof(r->slots[i].id), 1, f) <= 0)
      return 0;
    if (vfs_fwrite(&r->slots[i].v, sizeof(r->slots[i].v), 1, f) <= 0)
      return 0;
  }
  return 1;
}
#endif
/* 0x4ed040, server:0x1000b790, reads the record of 0x4ecf10 from the file f into the object o (+0x65, allocated when missing); 1 when all was read */

int ahm_ReadRecord(void *f, AIBLD *o) {
  AIBLD *obj = o;
  AHMREC rec;
  int i;

  if (ls_Read(&rec.id, sizeof(rec.id), 1, f) == 0)
    return 0;
  if (ls_Read(&rec.value, sizeof(rec.value), 1, f) == 0)
    return 0;
  if (ls_Read(&rec.share[0], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&rec.share[1], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&rec.share[2], 1, 1, f) == 0)
    return 0;
  if (ls_Read(&rec.share[3], 1, 1, f) == 0)
    return 0;
  for (i = 0; i < 6; i++) {
    if (ls_Read(&rec.slots[i].id, sizeof(rec.slots[i].id), 1, f) == 0)
      return 0;
    if (ls_Read(&rec.slots[i].v, sizeof(rec.slots[i].v), 1, f) == 0)
      return 0;
  }
  if (obj->ahm == 0)
    obj->ahm = mem_Alloc(sizeof(AHMREC), "ahm_AllocAhmInfo");
  *obj->ahm = rec;
  return 1;
}

#ifdef REGUILD_TARGET_server
/* removed by /OPT:REF: the image defines the double 0.001 at server:0x100246f0, after ahm_net's literals (7.0f at
   0x100246e8) and before gv's ai_CannonBalls (0x100246f8): gv's own use (gv_AllocAvatar) comes after gv's const
   .rdata, so an object before gv defined it, after ahm_net's pool: removed code of ahm_net (no function of the exe's
   ahm_net.c, nor of amt / ai / ahm, uses 0.001). Name and body are ours, the minimum the evidence asks for */

double ahm_PerMille(double v) { return v * 0.001; }
#endif
