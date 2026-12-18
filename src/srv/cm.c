/* cm.c -- The parts of src/cm.c that server.dll uses. */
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
#include "d2.h"
#include "d3.h"


#include "d3_tools.h"
#include "d3_quad.h"
#include "d3_light.h"
#include "di_input.h"
#include "evt.h"
#include "data_views.h"
#include "menu_types.h"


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
#include "server_main.h" /* srv_Clients: the last ids per connection */
#define CM_KEEPER_FLAG                                                                               \
  0x800000 /* flags1c8 bit 23 (he.c HE_LOVER_FLAG: has a keeper; f3gm.c ORD_F1C8_ANEW): message 0x19 \
              may not set it on a character that has it */


/* server:0x1000b9d0, the size in bytes of the game message m by its type: fixed per type, the lists 0x16 / 0x17 a 0x15-byte
   head and data[4] records of w * h + 4 bytes, 0x18 a head and data[4] records of 5, 0x20 by its kind byte data[0];
   0x91 (the whole G17MSG body) for any other type. One return per type, as the original: its jump table has an
   entry per type (0x67 direct entries), which VC6 builds only when the cases are distinct statements */

int cm_MessageSize(G17MSG *m) {
  unsigned char *p;
  int n, k;
  int i;

  switch (m->type) {
  case CMMSG_HELLO:
    return 0x1c;
  case CMMSG_MOVE_OBJECT:
    return 0x1c;
  case CMMSG_FLOAT_DELTA:
    return 0x1c;
  case CMMSG_DROP_EVIDENCE:
    return 0x1c;
  case CMMSG_REMOVE_OWNED:
    return 0x1c;
  case CMMSG_PLACE_ON_STAGE:
    return 0x1c;
  case CMMSG_CHR_USE_GATES:
    return 0x1c;
  case CMMSG_OWNERSHIP:
    return 0x1c;
  case CMMSG_CHANGE_PLAYER_HE:
    return 0x1c;
  case CMMSG_DAMAGE:
    return 0x1c;
  case CMMSG_TABLE_REQUEST:
    return 0x1c;
  case CMMSG_HELD_ROUNDS:
    return 0x1c;
  case CMMSG_ADD_SKILL:
    return 0x1c;
  case CMMSG_NETFLAGS:
    return 0x11;
  case CMMSG_LOAD_SIZE:
    return 0x14;
  case CMMSG_LONG_MESSAGE:
    return 0x14;
  case CMMSG_ALLOC_CUTSCENE:
    return 0x14;
  case CMMSG_CHR_STOP:
    return 0x14;
  case CMMSG_BUILDING_DESTROYED:
    return 0x14;
  case CMMSG_UPDATE_SMOKE:
    return 0x14;
  case CMMSG_SKILLS_CHANGED:
    return 0x14;
  case CMMSG_FREE_OBJECT:
    return 0x14;
  case CMMSG_CHAR_HALT:
    return 0x14;
  case CMMSG_CHR_DELETE:
    return 0x14;
  case CMMSG_CANCEL_PARTY:
    return 0x14;
  case CMMSG_CLEAR_ROUTE:
    return 0x14;
  case CMMSG_CREATE_BUILDING:
    return 0x50;
  case CMMSG_CREATE_CHARACTER:
    return 0x2a;
  case CMMSG_CREATE_NAMED_CHARACTER:
    return 0x49;
  case CMMSG_MOVE_GOODS:
    return 0x21;
  case CMMSG_SET_PLANT:
    return 0x21;
  case CMMSG_SELL_OBJEKT:
    return 0x27;
  case CMMSG_HIRE:
    return 0x27;
  case CMMSG_MAKE_GOODS:
    return 0x1e;
  case CMMSG_TIME:
    return 0x1e;
  case CMMSG_REMOVE_GOODS:
    return 0x16;
  case CMMSG_CREATE_OBJECT:
    return 0x39;
  case CMMSG_FIELD_DELTAS:
  case CMMSG_FIELD_VALUES:
    /* @original 0x16 (deltas) and 0x17 (values) set up their head each on its own; the two arms compile
       alike and VC6 merged them, leaving a dead cmp dl,0x16 */
    if (m->type == CMMSG_FIELD_DELTAS) {
      n = 0x15;
      p = m->fields.buf;
    } else {
      n = 0x15;
      p = m->fields.buf;
    }
    for (i = m->fields.n; i > 0; i--) {
      k = p[1] * p[0] + 4;
      n += k;
      p += k;
    }
    return n;
  case CMMSG_MOOD_DELTAS:
    return m->data[4] * 5 + 0x15;
  case CMMSG_SET_FIELD:
    return 0x24;
  case CMMSG_DARK_CORNER:
    return 0x24;
  case CMMSG_SET_HE:
    return 0x5f;
  case CMMSG_SYS:
    return m->data[0] != CMSYS_SYNC ? 0x8d : 0x11;
  case CMMSG_ADD_STRAFTAT:
    return 0x3d;
  case CMMSG_TAKE_OVER_CHARACTER:
    return 0x18;
  case CMMSG_KILL_CHARACTER:
    return 0x18;
  case CMMSG_RETIRE_CRIME:
    return 0x18;
  case CMMSG_PROOF_EXECUTED:
    return 0x18;
  case CMMSG_CUT_INFO:
    return 0x18;
  case CMMSG_NEW_PARTY:
    return 0x18;
  case CMMSG_ADD_PARTY_MEMBER:
    return 0x18;
  case CMMSG_LEAVE_PARTY:
    return 0x18;
  case CMMSG_CART_STATE:
    return 0x18;
  case CMMSG_SET_HOME:
    return 0x18;
  case CMMSG_GEB_UPGRADE:
    return 0x18;
  case CMMSG_MONEY_DELTA:
    return 0x18;
  case CMMSG_EFFECT:
    return 0x18;
  case CMMSG_SET_ROUTE:
    return 0x18;
  case CMMSG_CREATE_SERMON:
    return 0x1f;
  case CMMSG_OFFICE_MESSAGE:
    return 0x1f;
  case CMMSG_CHR_WALK_TO:
    return 0x20;
  case CMMSG_HAND_OVER_CRIMES:
    return 0x20;
  case CMMSG_CHR_WALK_TO_DUMMY:
    return 0x3c;
  case CMMSG_CHR_MOVE_TO_UNIVERSE:
    return 0x3c;
  case CMMSG_CHR_SET_POS:
    return 0x34; /* the server's message 0x32 is 4 bytes longer */
  case CMMSG_CHR_GOTO_BUILDING:
    return 0x5d;
  case CMMSG_CHR_ANIM:
    return 0x45;
  case CMMSG_CHAR_MODEL:
    return 0x34;
  case CMMSG_WALK_PATH:
    return 0x34;
  case CMMSG_SPY_REPORT:
    return 0x34;
  case CMMSG_CREATE_ALCHEMIST:
    return 0x34;
  case CMMSG_GOODS_DELTA:
    return 0x2f;
  case CMMSG_GRAVE_ORDER:
    return 0x2f;
  case CMMSG_LOAD_STATISTICS:
    return 0x4a;
  case CMMSG_APPLICATION:
    return 0x17;
  case CMMSG_DECISION_VALUE:
    return 0x19;
  case CMMSG_SET_JOB:
    return 0x15;
  case CMMSG_SPAWN_CHARACTER:
    return 0x36;
  case CMMSG_CHAT:
    return 0x90;
  case CMMSG_SHOTS:
    return 0x90;
  case CMMSG_CREATE_GEB:
    return 0x35;
  case CMMSG_OBJ_CELL:
    return 0x40;
  case CMMSG_CUT_ENTRY:
    return 0x44;
  case CMMSG_CUT_ENTRY_UPDATE:
    return 0x44;
  case CMMSG_FIGHT_COMMAND:
    return 0x61;
  case CMMSG_MESSAGE_RECORD:
    return 0x38;
  case CMMSG_OFFICE_SWAP:
    return 0x1a;
  case CMMSG_GRAVE_MOVE:
    return 0x29;
  case CMMSG_RAISE_DEAD:
    return 0x29;
  case CMMSG_RELATIONS:
    return 0x28;
  case CMMSG_ALCHEMIST_ORDER:
    return 0x28;
  case CMMSG_LOBBY:
    return 0x80;
  }
  return 0x91;
}

/* removed by /OPT:REF, reinstated from src/cm.c (the exe's 0x4c3f80): returns the speed level cm_SpeedLevel (unsigned: he_MoveReaper converts it as one) */

unsigned int cm_GetSpeedLevel(void) { return cm_SpeedLevel; }


/* server:0x1000bcc0, checks the messages of the group grp (5 .. 6): all pass: 1 at both ends, else 2 for all */

int cm_CheckGroup(G17MSG *grp) {
  G17MSG *p;
  int ok;

  ok = 1;
  p = grp->next;
  while (ok && p->type != CMMSG_GROUP_END) {
    if (cm_Checks[p->type](p) != 0)
      ok = 0;
    p = p->next;
  }
  if (ok) {
    grp->type = CMMSG_GROUP_OK;
    for (p = grp; p->type != CMMSG_GROUP_END; p = p->next)
      ;
    p->type = CMMSG_GROUP_OK;
    return 1;
  }
  for (p = grp; p->type != CMMSG_GROUP_END; p = p->next)
    p->type = CMMSG_REFUSED;
  p->type = CMMSG_REFUSED;
  return 1;
}
/* server:0x1000bd50, resolves the ids -2 / -3 / -4 (the last character, building and object a message created) */

int cm_ResolveId(int a, int id) {
  /* the server keeps the last ids per connection: the one that sent the message a */
  if (id == -2)
    return srv_Conns[((G17MSG *)a)->sender].lastCharId;
  if (id == -3)
    return srv_Conns[((G17MSG *)a)->sender].lastBuildingId;
  if (id == -4)
    id = srv_Conns[((G17MSG *)a)->sender].lastObjectId;
  return id;
}


/* server:0x1000bde0, check of message 0xf: 1 when the holder of its to id has less money (the currency of player
   m->moveGoods.player) than the amount it moves */

int cm_CheckMoveGoods(G17MSG *m) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ **list;

  if (m->moveGoods.to != -1) {
    m->moveGoods.to = cm_ResolveId((int)m, m->moveGoods.to);
    if (gm_FindById(&b, &o, &c, m->moveGoods.to) == 0)
      return 1;
    if (b != 0)
      list = &b->objList;
    else if (o != 0)
      list = &o->list;
    else
      list = &c->inventory;
    if (gm_SumSlotAmounts(*list, m->moveGoods.player) - m->moveGoods.amount < 0)
      return 1;
  }
  return 0;
}
/* server:0x1000be70, check of message 0x11 (trade): 1 if the seller lacks the goods or the money, the buyer lacks room or
   cannot pay */

int cm_CheckSellObject(G17MSG *m) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  AIOBJ *p;
  AICHAR *r;
  AIOBJ **list;
  AIBLD
  *bb; /* the buyer's building: its own slot in the original, not b again */

  if (m->sell.seller != -1) {
    m->sell.seller = cm_ResolveId((int)m, m->sell.seller);
    if (gm_FindById(&b, &o, &c, m->sell.seller) == 0)
      return 1;
    if (b != 0)
      list = &b->objList;
    else if (o != 0)
      list = &o->list;
    else
      list = &c->inventory;
    p = gm_Query(*list, 1, 0, m->sell.item);
    if (p == 0)
      return 1;
    if (p->count < m->sell.count)
      return 1;
  }
  if (m->sell.buyer != -1) {
    m->sell.buyer = cm_ResolveId((int)m, m->sell.buyer);
    if (gm_FindById(&bb, &o, &c, m->sell.buyer) == 0)
      return 1;
    if (bb != 0) {
      if (bb->owner != 0xffff)
        r = &ai_Chars[bb->owner];
      else
        r = 0;
    } else if (o != 0) {
      if (o->id == ob_LAGERFLAECHE || o->id == ob_LAGERFLAECHE_ALLGEMEIN || o->id == ob_LAGERFLAECHE_TRANSPORT) {
        if (gm_FreeCapacity(o, m->sell.item, m->sell.count) < m->sell.count)
          return 1;
      }
      r = gm_ObjectBuildingOwner(o);
    } else {
      if (gm_TakeableCount(c, m->sell.item, m->sell.count) < m->sell.count)
        return 1;
      r = c;
    }
    if (m->sell.price != 0 && r != 0) {
      if (gm_SumSlotAmounts(r->inventory, m->sell.player) <
          m->sell.count * m->sell.price)
        return 1;
    }
  }
  return 0;
}
/* server:0x1000c040, check of message 0x16 (field deltas): 1 when a field of the object is its id or its partner (+0x5c) and
   that partner's own partner is another character */

int cm_CheckFieldDeltas(G17MSG *m) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  char *base, *a;
  union {
    unsigned char *b;
    unsigned short *w;
    short *s;
    int *i;
  } p;
  AICHAR *r;
  unsigned int i, j, n;
  int size, id;

  m->fields.id = cm_ResolveId((int)m, m->fields.id);
  if (gm_FindById(&b, &o, &c, m->fields.id) == 0)
    return 1;
  if (b != 0)
    base = (char *)b;
  else if (o != 0)
    base = (char *)o;
  else
    base = (char *)c;
  p.b = m->fields.buf;
  for (i = 0; i < m->fields.n; i++) {
    size = (signed char)*p.b++;
    n = (signed char)*p.b++;
    a = base + *p.w++;
    if (c != 0) {
      if (a == (char *)&c->netId)
        return 1;
      if (a == (char *)&c->relatives[0]) {
        id = *p.i + c->relatives[0];
        r = gm_FindChar(id);
        if (r == 0)
          return 1;
        if (r->relatives[0] != -1 && r->relatives[0] != c->netId)
          return 1;
      }
    }
    switch (size) {
    case 1:
      for (j = 0; j < n; j++)
        p.b++;
      break;
    case 2:
      for (j = 0; j < n; j++)
        p.s++;
      break;
    case 4:
      for (j = 0; j < n; j++)
        p.i++;
      break;
    }
  }
  return 0;
}
/* server:0x1000c150, check of message 0x19: 1 when it sets flag 0x800000 of field 0x1c8 of a character that has it */

int cm_CheckSetField(G17MSG *m) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;
  char *base;

  m->setField.objId = cm_ResolveId((int)m, m->setField.objId);
  if (gm_FindById(&b, &o, &c, m->setField.objId) == 0)
    return 1;
  if (b != 0)
    base = (char *)b;
  else if (o != 0)
    base = (char *)o;
  else
    base = (char *)c;
  if (c != 0 && base + m->setField.offset == (char *)&c->flags1c8 &&
      (m->setField.set & CM_KEEPER_FLAG) && (c->flags1c8 & CM_KEEPER_FLAG))
    return 1;
  return 0;
}
/* server:0x1000c1e0, check of message 0x38 (ownership): 1 (rejected) unless the building it hands over has the
   flags5a bit 2, the mark the sale sets around cm_SendOwnership (he.c 0x55af70's theft mark too) */

int cm_CheckOwnership(G17MSG *m) {
  AIBLD *b;

  b = gm_BuildQuery(1, 1, m->owner.bldId);
  if (b != 0 && (b->flags5a & 2))
    return 0;
  return 1;
}
/* server:0x1000c210, check of message 0x44 (office application): 1 when amt_CheckApplication accepts it */

int cm_CheckApplication(G17MSG *m) {
  return amt_CheckApplication(&m->app) == 0;
}
/* server:0x1000c230, check of message 0x45 (office record): 1 when amt_CheckOfficeMessage accepts it */

int cm_CheckOfficeMessage(G17MSG *m) {
  return amt_CheckOfficeMessage(&m->office) == 0;
}
/* server:0x1000c250, check of message 0x53 for a tavern's dark corner (the kind 0x12c object of building data[8]): 1
   (rejected) when 'cler' comes within a year of the corner's last reset, or when 'buy ' names none of its three
   offers; 0 when it may go through; 1 for any other sub-command */

int cm_CheckDarkCorner(G17MSG *m) {
  AIBLD *b;
  AIOBJ *o;
  int i;

  if (m->script.op == 'cler') {
    b = gm_BuildQuery(1, 1, m->script.bldId);
    if (b != 0) {
      o = gm_Query(b->objList, 2, 6, 0, ob_DUNKLE_ECKE);
      if (o != 0)
        return ai_Time_rec.year - o->corner.cornerYear <= 1;
    }
  } else if (m->script.op == 'buy ') {
    b = gm_BuildQuery(1, 1, m->script.bldId);
    if (b != 0) {
      o = gm_Query(b->objList, 2, 6, 0, ob_DUNKLE_ECKE);
      if (o != 0) {
        for (i = 0; i < 3; i++)
          if (o->corner.recs[i] == m->script.offer)
            return 0;
      }
    }
  }
  return 1;
}
/* server:0x1000c300, check of message 0x54 on the table (object kind 0x12d) of the building bldId: 0 when 'join' finds a free
   seat and the character not seated yet, when 'leav' finds the character seated, when 'cler' finds no table or the
   building's owner gone (dead, the player, or kind 0xf); else 1 */

int cm_CheckTableRequest(G17MSG *m) {
  AIBLD *b;
  AIOBJ *t;
  AICHAR *c;
  int i;
  unsigned short k;

  if (m->table.op == 'join') {
    b = gm_BuildQuery(1, 1, m->table.bldId);
    if (b != 0 && (t = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH)) != 0) {
      for (i = 0; i < 4; i++)
        if (t->seats[i] == m->table.charId)
          return 1;
      for (i = 0; i < 4; i++)
        if (t->seats[i] == -1)
          break;
      if (i < 4)
        return 0;
    }
  } else if (m->table.op == 'leav') {
    b = gm_BuildQuery(1, 1, m->table.bldId);
    if (b != 0 && (t = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH)) != 0) {
      for (i = 0; i < 4; i++)
        if (t->seats[i] == m->table.charId)
          break;
      if (i < 4)
        return 0;
    }
  } else if (m->table.op == 'cler' &&
             (b = gm_BuildQuery(1, 1, m->table.bldId)) != 0) {
    k = b->owner;
    if (k != 0xffff) {
      c = &ai_Chars[k];
      if (c != 0 && c != ai_PlayerChar && c->health != 0 && c->kind != AICHAR_DEAD)
        return 1;
    }
    return gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH) == 0;
  }
  return 1;
}
/* server:0x1000c450, check of message 0x59 (the party may start its cutscene): 1 (rejected) when one of its 16 members
   is a player character (kind 6 / 7) already in another scene party; 1 when the party id is -1, else 0 */

int cm_CheckCutsceneReady(G17MSG *m) {
  AICHAR *c;
  int i;

  if (m->ready.partyId == -1)
    return 1;
  for (i = 0; i < 0x10; i++) {
    c = gm_FindChar(m->ready.members[i]);
    if (c != 0 && AICHAR_IS_HUMAN(c->kind) && c->partyId != -1 &&
        c->partyId != m->ready.partyId)
      return 1;
  }
  return 0;
}
/* server:0x1000c4b0, the handler of the message types that carry no command (0 the empty slot, 3 hello, 5 group begin, 6
   group end, 7 a part of a split message): nothing to do, s->state = CM_SLOT_DONE; 1 for any other type */

int cm_ExNothing(G17MSG *m, G17STAT *s) {
  if (m->type != CMMSG_NONE && m->type != CMMSG_GROUP_BEGIN && m->type != CMMSG_GROUP_END && m->type != CMMSG_SPLIT) {
    printf("Invalid Commandtype in Execution");
    return 1;
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000c4f0, the handler of message type 2, which returns 1: the server's lies here, between cm_ExNothing
   and cm_ExGroupPassed (the exe's is defined at the end of the unit: its place there decides LINK's /OPT:ICF order) */
int cm_ExAccept(G17MSG *m, G17STAT *s) { return 1; }
/* server:0x1000c500, the handler of message type 1 (the mark cm_CheckGroup puts on a group whose checks all passed):
   nothing to do, s->state = 1 */

int cm_ExGroupPassed(G17MSG *m, G17STAT *s) {
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* unlinked: the handler of message type 4: ORs its first byte into cm_NetFlags (the flags of the session); in the server LINK folds it (/OPT:ICF) into cm_ExGroupPassed, server:0x1000c500, where the server's cm_Handlers[4] points */

int cm_ExNetFlags(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* unlinked: handler of type 8: allocates the load buffer; in the server LINK folds it (/OPT:ICF) into cm_ExGroupPassed, server:0x1000c500, where the server's cm_Handlers[8] points */

int cm_ExLoadSize(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* unlinked: handler of type 9: appends 0x80 bytes to the load buffer; in the server LINK folds it (/OPT:ICF) into cm_ExGroupPassed, server:0x1000c500, where the server's cm_Handlers[9] points */

int cm_ExLoadBlock(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000c510, handler of type 10: creates the building the message names (its kind, owner, flags and 0x30-byte
   block), the owner character resolved by id */

int cm_ExCreateBuilding(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  unsigned short k;
  int id;

  m->build.objectId = ai_NextObjectId; /* the server hands out the ids */
  if (m->build.owner == -1) {
    k = 0xffff;
  } else {
    id = cm_ResolveId((int)m, m->build.owner);
    m->build.owner = id;
    for (k = 0; k < 0x300; k++)
      if (ai_Chars[k].id != 0xffff && ai_Chars[k].netId == id)
        break;
    if (k >= 0x300)
      return 1;
  }
  b = gm_CreateBuilding(m->build.kind, k);
  if (b == 0)
    return 1;
  srv_Conns[m->sender].lastBuildingId = b->id;
  b->flags5a = m->build.flags;
  if (m->build.hasBlock != 0)
    memcpy(b->kindData, m->build.block, sizeof(b->kindData));
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 2;
    s->ref = b;
  }
  return 0;
}
/* server:0x1000c5f0, handler of type 0xb: creates the character of the message (gm_CreateCharacter) in the building bldId,
   the random generator seeded with its seed; the new character is cm_LastCharId and s's value */

int cm_ExCreateCharacter(G17MSG *m, G17STAT *s) {
  struct AIBLD *b;
  unsigned int k;

  m->chr.objectId = ai_NextObjectId; /* the server hands out the ids and the seeds */
  m->chr.seed = rand();
  util_Seed(m->chr.seed);
  if (m->chr.bldId == -1) {
    b = 0;
  } else {
    m->chr.bldId = cm_ResolveId((int)m, m->chr.bldId);
    b = gm_BuildQuery(1, 1, m->chr.bldId);
    if (b == 0)
      return 1;
  }
  k = gm_CreateCharacter(m->chr.type, m->chr.parent1, m->chr.parent2,
                         m->chr.age, b, m->chr.job, m->chr.title, m->chr.a8);
  if (k == 0xffff)
    return 1;
  srv_Conns[m->sender].lastCharId = ai_Chars[k].netId;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 1;
    s->ref = &ai_Chars[k];
  }
  return 0;
}
/* server:0x1000c6d0, handler of type 0xc: creates a named character (gm_CreateCharacter, type 6 with s, else 7) with its first
   and family name; a player character's record and its relatives[1] get the family name too. The generator is
   seeded with the message's dword at 0x12 (inside age / job / ref54), not with its seed: as the original does */

int cm_ExCreateNamedCharacter(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  AIFIN *t;
  AICHAR *r;
  unsigned int k;
  int type;

  m->named.objectId = ai_NextObjectId; /* the server hands out the ids and the seeds */
  m->named.seed = rand();
  util_Seed(*(int *)((char *)&m->named.ref54 + 3));
  if (s != 0)
    type = AICHAR_PLAYER;
  else
    type = AICHAR_NETPLAYER;
  k = gm_CreateCharacter(type, m->named.parent1, m->named.parent2, m->named.age,
                         0, m->named.job, 0, m->named.a8);
  if (k == 0xffff)
    return 1;
  srv_Conns[m->sender].lastCharId = ai_Chars[k].netId;
  strncpy(ai_Chars[k].first, m->named.first, sizeof(ai_Chars[k].first));
  c = &ai_Chars[k];
  t = gm_PlayerRecord(c);
  if (t != 0) {
    t->w00 = ai_Chars[k].w050;
    strncpy(t->family, m->named.family, sizeof(t->family));
    strncpy(ai_Chars[k].family, m->named.family, sizeof(ai_Chars[k].family));
    r = gm_FindChar(ai_Chars[k].relatives[1]);
    if (r != 0)
      strncpy(r->family, m->named.family, sizeof(r->family));
  }
  ai_Chars[k].ref54 = m->named.ref54;
  ai_Chars[k].faith = m->named.b00c;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 1;
    s->ref = c;
  }
  return 0;
}
/* server:0x1000c810, handler of type 0xd: the character taker takes over the character taken (gm_TakeOverCharacter); with s,
   a grave entry the taken one holds (gv_FindHeldEntry) is ordered buried, and s's value is the taker's record */

int cm_ExTakeOverCharacter(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  int k;

  k = gm_TakeOverCharacter(m->takeover.taker, m->takeover.taken);
  return 0;
}
/* server:0x1000c830, handler of type 0xe: removes what the message's object id names (its building freed, its character
   killed) */

int cm_ExDeleteObject(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIOBJ *o;
  AICHAR *c;

  m->del.objectId = (unsigned short)cm_ResolveId((int)m, m->del.objectId);
  if (gm_FindById(&b, &o, &c, m->del.objectId) == 0)
    return 1;
  if (b != 0) {
    if (gm_FreeBuilding(b) != 0)
      return 1;
  } else {
    if (o != 0)
      return 1;
    gm_KillSpieler(c->id, 1);
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000c8d0, handler of type 0xf: takes the amount of the player's money good from the to holder (the payer
   cm_CheckMoveGoods checks) and adds it to the from holder, -1: none */

int cm_ExMoveGoods(G17MSG *m, G17STAT *s) {
  m->moveGoods.objectId = ai_NextObjectId; /* the server hands out the ids */
  if (m->moveGoods.to != -1) {
    m->moveGoods.to = cm_ResolveId((int)m, m->moveGoods.to);
    if (gm_TakeObjekt(m->moveGoods.to,
                      ai_PlayerSlotsArr[m->moveGoods.player].moneyGood,
                      m->moveGoods.amount) == 0)
      return 1;
  }
  if (m->moveGoods.from != -1) {
    m->moveGoods.from = cm_ResolveId((int)m, m->moveGoods.from);
    if (gm_AddObjekt(m->moveGoods.from,
                     ai_PlayerSlotsArr[m->moveGoods.player].moneyGood,
                     m->moveGoods.amount) == 0)
      return 1;
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000c980, handler of type 0x10: as cm_ExMoveGoods (takes the player's money good from the to holder and adds
   it to the from holder) but unchecked: gm_AddNegative / gm_AddObjekt, no failure */

int cm_ExMoveGoodsUnchecked(G17MSG *m, G17STAT *s) {
  m->moveGoods.objectId = ai_NextObjectId; /* the server hands out the ids */
  if (m->moveGoods.to != -1) {
    m->moveGoods.to = cm_ResolveId((int)m, m->moveGoods.to);
    gm_AddNegative(m->moveGoods.to,
                   ai_PlayerSlotsArr[m->moveGoods.player].moneyGood,
                   m->moveGoods.amount);
  }
  if (m->moveGoods.from != -1) {
    m->moveGoods.from = cm_ResolveId((int)m, m->moveGoods.from);
    gm_AddObjekt(m->moveGoods.from,
                 ai_PlayerSlotsArr[m->moveGoods.player].moneyGood,
                 m->moveGoods.amount);
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000ca10, handler of type 0x11, "cm_ExSellObjekt": moves count of the goods item from the seller (a building's,
   an object's or a character's list, gm_FindById) to the buyer; with a price, the buyer pays count * price in the
   money good of the player slot to the seller (gm_TakeObjekt / gm_AddObjekt) and both book it. A store (an object of
   kind 0x2a / 0x116) of the own player character gives the status text of its building and a sound */

int cm_ExSellObjekt(G17MSG *m, G17STAT *s) {
  AICHAR *r1;
  AIOBJ *y;
  AIOBJ *o2;
  AIOBJ *ys;
  AIOBJ *y2;
  AIBLD *x2;
  AICHAR *z;
  AIBLD *x1;
  AIOBJ **p;
  AIOBJ *o;
  AICHAR *r2;
  AIOBJ **q;
  char buf[0x200];

  r2 = 0;
  r1 = 0;
  y = 0;
  o2 = 0;
  ys = 0;
  y2 = 0;
  p = 0;
  x1 = 0;
  x2 = 0;
  z = 0;
  o = 0;
  m->sell.objectId = ai_NextObjectId; /* the server hands out the ids */
  if (m->sell.seller != -1) {
    m->sell.seller = cm_ResolveId((int)m, m->sell.seller);
    if (gm_FindById(&x1, &y, &z, m->sell.seller) == 0)
      return 1;
    if (x1 != 0) {
      p = &x1->objList;
      if (x1->owner != 0xffff)
        r1 = &ai_Chars[x1->owner];
      else
        r1 = 0;
    } else if (y != 0) {
      if (y->id == ob_LAGERFLAECHE || y->id == ob_IMPORTLAGER || y->id == ob_EXPORTLAGER ||
          y->id == ob_LAGERFLAECHE_ALLGEMEIN || y->id == ob_LAGERFLAECHE_TRANSPORT)
        ys = y;
      p = &y->list;
      r1 = gm_ObjectBuildingOwner(y);
      if (r1 == 0)
        return 1;
    } else {
      r1 = z;
      p = &z->inventory;
    }
    o = gm_Query(*p, 1, 0, m->sell.item);
    if (o == 0) {
      sprintf(
          buf,
          "cm_ExSellObjekt(): Object not found: ObjProt:%i Menge:%i CmdCnt:",
          m->sell.item, m->sell.count, m->seq);
      return 1;
    }
    if (ys != 0 && gm_ListAmount(ys, o) < m->sell.count) {
      sprintf(buf,
              "cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i "
              "Menge:%i CmdCnt:%i",
              m->sell.item, m->sell.count, m->seq);
      return 1;
    }
    if (o->count < m->sell.count) {
      sprintf(buf,
              "cm_ExSellObjekt() Not enough Objekts at source: ObjProt:%i "
              "Menge:%i CmdCnt:%i",
              m->sell.item, m->sell.count, m->seq);
      return 1;
    }
    if (m->sell.price != 0 && r1 != 0)
      gm_SumSlotAmounts(r1->inventory, m->sell.player);
  }
  if (m->sell.buyer != -1) {
    m->sell.buyer = cm_ResolveId((int)m, m->sell.buyer);
    if (gm_FindById(&x2, &y, &z, m->sell.buyer) == 0)
      return 1;
    if (x2 != 0) {
      q = &x2->objList;
      if (x2->owner != 0xffff)
        r2 = &ai_Chars[x2->owner];
      else
        r2 = 0;
    } else if (y != 0) {
      if (y->id == ob_LAGERFLAECHE || y->id == ob_IMPORTLAGER || y->id == ob_EXPORTLAGER ||
          y->id == ob_LAGERFLAECHE_ALLGEMEIN)
        y2 = y;
      if ((y2 != 0 || y->id == ob_LAGERFLAECHE_TRANSPORT) &&
          gm_FreeCapacity(y, m->sell.item, m->sell.count) < m->sell.count)
        return 1;
      q = &y->list;
      r2 = gm_ObjectBuildingOwner(y);
    } else {
      q = &z->inventory;
      r2 = z;
    }
    if (ai_Goods[m->sell.item].type == 0x1d)
      o2 = 0;
    else
      o2 = gm_Query(*q, 1, 0, m->sell.item);
    if (m->sell.price != 0 && r2 != 0) {
      if (gm_SumSlotAmounts(r2->inventory, m->sell.player) <
          m->sell.count * m->sell.price)
        return 1;
    }
  }
  if (ys != 0 && r2 != 0) {
    if (gm_ObjectBuildingOwner(o) != r2 && o->reserve != 0) {
      if (gm_ListAmount(ys, o) -
              ((unsigned int)(gm_ListStock(ys, o->id) * o->reserve) >> 2) <
          (unsigned int)m->sell.count)
        return 1;
    }
  }
  if (r2 != 0 && x2 == 0 && y2 == 0 && y == 0) {
    m->sell.count = gm_TakeableCount(r2, m->sell.item, m->sell.count);
    if (m->sell.count == 0)
      return 1;
  }
  if (m->sell.price != 0) {
    GMSTOCK *g;

    if (y2 == 0 && y != 0 && y->id == ob_LAGERFLAECHE_TRANSPORT) {
      g = gm_FindGoods(ai_OwnPlayer, m->sell.item);
      if (g != 0)
        g->daily[2] += m->sell.count;
    }
    if (ys != 0 && ys->id == ob_LAGERFLAECHE_TRANSPORT) {
      g = gm_FindGoods(ai_OwnPlayer, m->sell.item);
      if (g != 0)
        g->daily[3] += m->sell.count;
    }
  }
  if (m->sell.seller != -1) {
    o->count -= m->sell.count;
    if (o->count <= 0) {
      if (ai_Goods[m->sell.item].type != 2 && ai_Goods[m->sell.item].type != 6)
        gm_RemoveObject(p, m->sell.item);
      else if (x1 != 0)
        gm_RemoveObjectFromBuilding(x1, m->sell.item);
      else
        return 1;
    }
    if (m->sell.price != 0) {
      gm_AddObjekt(r1->netId, ai_PlayerSlotsArr[m->sell.player].moneyGood,
                   m->sell.count * m->sell.price);
      if (ys != 0 && ys->id == ob_IMPORTLAGER)
        r1->v1a4 += m->sell.count * m->sell.price;
      else if (ys != 0 && ys->id == ob_EXPORTLAGER)
        r1->v1a0 += m->sell.count * m->sell.price;
      else
        r1->wage += m->sell.count * m->sell.price;
    }
  }
  if (m->sell.buyer != -1) {
    if (o2 != 0) {
      o2->count += m->sell.count;
    } else if (ai_Goods[m->sell.item].type == 2 ||
               ai_Goods[m->sell.item].type == 6) {
      if (x2 != 0) {
        o2 = gm_AllocRaum(x2, m->sell.item);
        if (o2 == 0)
          return 1;
      } else
        return 1;
    } else {
      AIGOOD *gd;

      o2 = gm_CreateObject(m->sell.buyer, m->sell.item, m->sell.count);
      if (o2 == 0)
        return 1;
      if (y2 != 0) {
        gd = &ai_Goods[m->sell.item];
        o2->count++;
        if ((gd->type == 0x17 || gd->type == 0x25) &&
            (y2->id == ob_LAGERFLAECHE || y2->id == ob_LAGERFLAECHE_ALLGEMEIN) && r2 != 0 &&
            AICHAR_IS_HUMAN(r2->kind))
          o2->reserve = 4;
      }
    }
    srv_Conns[m->sender].lastObjectId = o2->objId;
  price:
    if (m->sell.price != 0 && r2 != 0) {
      gm_TakeObjekt(r2->netId, ai_PlayerSlotsArr[m->sell.player].moneyGood,
                    m->sell.count * m->sell.price);
      if (y2 != 0 && y2->id == ob_IMPORTLAGER)
        r2->v1a0 += m->sell.count * m->sell.price;
      else if (y2 != 0 && y2->id == ob_EXPORTLAGER)
        r2->v1a4 += m->sell.count * m->sell.price;
      else
        r2->spent198 += m->sell.count * m->sell.price;
    }
  }
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    if (m->sell.buyer != -1) {
      s->kind = 3;
      s->ref = o2;
    }
  }
  return 0;
}
/* server:0x1000d1b0, handler of type 0x12: the workshop object y (kind 0x2a / 0x116, its building's owner r) makes up to
   m->make.runs runs of the item: as many as each input (AIGOOD.in, AIGOOD.need of it per run) in y's list and the
   room for the output allow (state kind 8: none); the inputs leave y's list (an emptied one is removed) and are
   booked as used (GMSTOCK.daily[1]), the output joins it (a new object: kind 6 of the state when that fails; one
   more in a store 0x2a; reserve 4 for the goods kinds 0x17 / 0x25 of an owner of kind 6 / 7) and is booked as
   made (GMSTOCK.daily[0]); its price value goes to the building's round sum and the owner's AIFIN.madeValue */

int cm_ExMakeGoods(G17MSG *m, G17STAT *s) {
  AIOBJ *y;
  AIGOOD *g;
  int n;
  AICHAR *r;
  unsigned short *pp;
  AIOBJ *o;
  GMSTOCK *st;
  AIBLD *b;
  AIFIN *f;
  int i, v;

  m->make.objectId = ai_NextObjectId; /* the server hands out the ids */
  m->make.objId = cm_ResolveId((int)m, m->make.objId);
  if (gm_FindById(0, &y, 0, m->make.objId) == 0)
    return 1;
  if (y->id != ob_LAGERFLAECHE && y->id != ob_LAGERFLAECHE_ALLGEMEIN)
    return 1;
  r = gm_ObjectBuildingOwner(y);
  if (r == 0)
    return 1;
  g = &ai_Goods[m->make.item];
  n = m->make.runs;
  pp = g->need;
  for (i = 4; i != 0; i--, pp++) {
    if (pp[4] != 0) {
      o = gm_Query(y->list, 1, 0, pp[4]);
      if (o != 0) {
        if (n >= gm_ListAmount(y, o) / *pp)
          n = gm_ListAmount(y, o) / *pp;
      } else {
        n = 0;
      }
    }
  }
  v = gm_FreeCapacity(y, m->make.item, g->batch * n) / g->batch;
  if (n >= v)
    n = v;
  if (n == 0) {
    if (s != 0)
      s->kind = 8;
    return 1;
  }
  for (i = 0; i < 4; i++) {
    if (g->in[i] != 0) {
      o = gm_Query(y->list, 1, 0, g->in[i]);
      if (o == 0) {
        if (s != 0)
          s->kind = 8;
        return 1;
      }
      o->count -= g->need[i] * n;
      st = gm_FindGoods(ai_OwnPlayer, g->in[i]);
      if (st != 0)
        st->daily[1] += g->batch * n;
      if (o->count == 0)
        gm_RemoveObject(&y->list, g->in[i]);
    }
  }
  o = gm_Query(y->list, 1, 0, m->make.item);
  if (o != 0) {
    o->count += g->batch * n;
  } else {
    o = gm_CreateObject(y->objId, m->make.item, g->batch * n);
    if (o == 0) {
      if (s != 0)
        s->kind = 6;
      return 1;
    }
    if (y->id == ob_LAGERFLAECHE)
      o->count++;
    if ((g->type == 0x17 || g->type == 0x25) &&
        (y->id == ob_LAGERFLAECHE || y->id == ob_LAGERFLAECHE_ALLGEMEIN) && AICHAR_IS_HUMAN(r->kind))
      o->reserve = 4;
  }
  v = (int)(gm_ItemPrice(m->make.item, 100) * n);
  b = gm_ObjectBuilding(y);
  if (b != 0)
    b->roundIncome += v;
  st = gm_FindGoods(ai_OwnPlayer, m->make.item);
  if (st != 0)
    st->daily[0] += g->batch * n;
  f = gm_PlayerRecord(r);
  if (f != 0)
    f->madeValue += v;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    if (m->make.objId != -1) {
      s->kind = 3;
      s->ref = o;
    }
  }
  return 0;
}
/* server:0x1000d520, handler of type 0x13: moves the object m->move.objId from the list of the holder m->move.from (a
   building's, an object's or a character's, gm_FindById) to the front of the list of m->move.to and makes that its
   owner; 1 when a holder or the object is not found */

int cm_ExMoveObject(G17MSG *m, G17STAT *s) {
  AIBLD *x;
  AIOBJ *y;
  AICHAR *z;
  AIOBJ **from;
  AIOBJ **to;
  AIOBJ *prev;

  m->move.from = cm_ResolveId((int)m, m->move.from);
  if (gm_FindById(&x, &y, &z, m->move.from) == 0)
    return 1;
  if (x != 0)
    from = &x->objList;
  else if (y != 0)
    from = &y->list;
  else
    from = &z->inventory;
  m->move.to = cm_ResolveId((int)m, m->move.to);
  if (gm_FindById(&x, &y, &z, m->move.to) == 0)
    return 1;
  if (x != 0)
    to = &x->objList;
  else if (y != 0)
    to = &y->list;
  else
    to = &z->inventory;
  m->move.objId = cm_ResolveId((int)m, m->move.objId);
  prev = 0;
  for (y = *from; y != 0; y = y->next) {
    if (y->objId == m->move.objId) {
      if (prev == 0)
        *from = y->next;
      else
        prev->next = y->next;
      break;
    }
    prev = y;
  }
  if (y == 0)
    return 1;
  y->ownerId = m->move.to;
  y->next = *to;
  *to = y;
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000d670, handler of type 0x14: removes the message's item from the workshop object's list when the list
   holds exactly one of it */

int cm_ExRemoveGoods(G17MSG *m, G17STAT *s) {
  AIOBJ *y;
  AIOBJ *o;

  m->removeGoods.objId = cm_ResolveId((int)m, m->removeGoods.objId);
  if (gm_FindById(0, &y, 0, m->removeGoods.objId) == 0)
    return 1;
  if (y->id != ob_LAGERFLAECHE && y->id != ob_LAGERFLAECHE_ALLGEMEIN)
    return 1;
  o = gm_Query(y->list, 1, 0, m->removeGoods.item);
  if (o == 0)
    return 1;
  if (o->count != 1)
    return 1;
  gm_RemoveObject(&y->list, m->removeGoods.item);
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000d710, handler of type 0x15: creates an object of the message's item in the holder and copies its 0x1f-byte
   kind data into it */

int cm_ExCreateObject(G17MSG *m, G17STAT *s) {
  AIOBJ *o;

  m->createObj.objectId = ai_NextObjectId; /* the server hands out the ids */
  m->createObj.holder = cm_ResolveId((int)m, m->createObj.holder);
  o = gm_CreateObject(m->createObj.holder, m->createObj.item, 1);
  if (o == 0)
    return 1;
  srv_Conns[m->sender].lastObjectId = o->objId;
  memcpy(&o->level.lvl1c, m->createObj.block, 0x1f);
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000d790, handler of type 0x16 (cm_SendFieldDeltas): adds the field block's deltas to the object m->fields.id (a
   building, an object or a character, gm_FindById): per field (its head: a signed size byte, a count byte, an unsigned short offset) its count of byte,
   short or int values onto the object's bytes at the offset (another size is skipped) */

int cm_ExFieldDeltas(G17MSG *m, G17STAT *s) {
  AIBLD *x;
  AIOBJ *y;
  AICHAR *z;
  char *base;
  union {
    char *b;
    short *s;
    int *i;
  } d;
  union {
    unsigned char *b;
    unsigned short *w;
    short *s;
    int *i;
  } p;
  unsigned int i, j, n;
  int size, id, off;

  id = cm_ResolveId((int)m, m->fields.id);
  if (gm_FindById(&x, &y, &z, id) == 0)
    return 1;
  m->fields.id = id;
  if (x != 0)
    base = (char *)x;
  else if (y != 0)
    base = (char *)y;
  else
    base = (char *)z;
  p.b = m->fields.buf;
  for (i = 0; i < m->fields.n; i++) {
    size = (signed char)*p.b++;
    n = (signed char)*p.b++;
    off = *p.w++;
    d.b = base + off;
    switch (size) {
    case 1:
      for (j = 0; j < n; j++)
        *d.b++ += *p.b++;
      break;
    case 2:
      for (j = 0; j < n; j++)
        *d.s++ += *p.s++;
      break;
    case 4:
      for (j = 0; j < n; j++)
        *d.i++ += *p.i++;
      break;
    }
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000d870, handler of type 0x17 (cm_SendFieldValues): writes the field block's values to the object m->fields.id (a
   building, an object or a character, gm_FindById): per field (its head: a signed size byte, a count byte, an unsigned
   short offset) its count of byte, short or int values over the object's bytes at the offset (another size is skipped) */

int cm_ExFieldValues(G17MSG *m, G17STAT *s) {
  AIBLD *x;
  AIOBJ *y;
  AICHAR *z;
  char *base;
  union {
    char *b;
    short *s;
    int *i;
  } d;
  union {
    unsigned char *b;
    unsigned short *w;
    short *s;
    int *i;
  } p;
  unsigned int i, j, n;
  int size;

  m->fields.id = cm_ResolveId((int)m, m->fields.id);
  if (gm_FindById(&x, &y, &z, m->fields.id) == 0)
    return 1;
  if (x != 0)
    base = (char *)x;
  else if (y != 0)
    base = (char *)y;
  else
    base = (char *)z;
  p.b = m->fields.buf;
  for (i = 0; i < m->fields.n; i++) {
    size = (signed char)*p.b++;
    n = (signed char)*p.b++;
    d.b = base + *p.w++;
    switch (size) {
    case 1:
      for (j = 0; j < n; j++)
        *d.b++ = *p.b++;
      break;
    case 2:
      for (j = 0; j < n; j++)
        *d.s++ = *p.s++;
      break;
    case 4:
      for (j = 0; j < n; j++)
        *d.i++ = *p.i++;
      break;
    }
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000d950, handler of type 0x18: adds the (k, value) pairs of the field block (a k byte, a float each) to the
   character m->fields.id's mood[k] values, each kept in 0..1000 */

int cm_ExMoodDeltas(G17MSG *m, G17STAT *s) {
  AICHAR *chr;
  union {
    unsigned char *b;
    float *f;
  } p;
  unsigned int i, k;

  m->fields.id = cm_ResolveId((int)m, m->fields.id);
  if (gm_FindById(0, 0, &chr, m->fields.id) == 0)
    return 1;
  p.b = m->fields.buf;
  for (i = 0; i < m->fields.n; i++) {
    k = *p.b++;
    chr->mood[k][2] = *p.f++ + chr->mood[k][2];
    chr->mood[k][2] = min(max(0.0, chr->mood[k][2]), 1000.0);
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000da10, handler of type 0x19: clears the bits clear of the field at offset (size bytes: 1, 2 or 4) of the object
   objId, then sets the bits set; the message's state goes 1 */

int cm_ExSetField(G17MSG *m, G17STAT *s) {
  AIBLD *x;
  AIOBJ *y;
  AICHAR *z;
  union {
    char *c;
    unsigned char *b;
    unsigned short *w;
    int *i;
  } a;

  m->setField.objId = cm_ResolveId((int)m, m->setField.objId);
  if (gm_FindById(&x, &y, &z, m->setField.objId) == 0)
    return 1;
  a.c = (char *)x;
  if (a.c == 0) {
    a.c = (char *)y;
    if (a.c == 0)
      a.c = (char *)z;
  }
  a.c += m->setField.offset;
  switch (m->setField.size) {
  case 1:
    *a.b &= ~(unsigned char)m->setField.clear;
    *a.b |= (unsigned char)m->setField.set;
    break;
  case 2:
    *a.w &= ~(unsigned short)m->setField.clear;
    *a.w |= (unsigned short)m->setField.set;
    break;
  case 4:
    *a.i &= ~m->setField.clear;
    *a.i |= m->setField.set;
    break;
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000dad0, handler of type 0x1a: adds the message's delta to the float field at offset of the object id (a
   building, an object or a character, gm_FindById); the message's state goes 1 */

int cm_ExFloatDelta(G17MSG *m, G17STAT *s) {
  AIBLD *x;
  AIOBJ *y;
  AICHAR *z;
  union {
    char *c;
    float *f;
  } a;

  m->floatDelta.id = cm_ResolveId((int)m, m->floatDelta.id);
  if (gm_FindById(&x, &y, &z, m->floatDelta.id) == 0)
    return 1;
  a.c = (char *)z;
  if (a.c == 0) {
    a.c = (char *)y;
    if (a.c == 0)
      a.c = (char *)x;
  }
  a.c += m->floatDelta.field;
  *a.f += m->floatDelta.delta;
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000db40, handler of type 0x1b (cm_SendRelations): changes the relations f3gmt_Relations_tbl / ai_RelationMem_arr between
   the characters m->rel.from and m->rel.to (netIds); kind 4 drifts every relation towards 0 by the level (the
   higher, the narrower the band left alone), 3 scales everyone's memory towards `to` (but its partner's) by scale,
   0..2 add delta to from's relation to `to` (1 half of it, a positive one, to the memory as well, 2 clears the
   memory); each kept in -0x7f..0x7f */

int cm_ExRelations(G17MSG *m, G17STAT *s) {
  int from, to, kind, i, j, v, hi, lo, dn, dp;
  unsigned int n, ci, cj;

  from = cm_ResolveId((int)m, m->rel.from);
  m->rel.from = from;
  to = cm_ResolveId((int)m, m->rel.to);
  kind = m->rel.kind;
  m->rel.to = to;
  if (kind == 4) {
    n = min(max(m->rel.level, 0), 4);
    if (n == 4) {
      hi = 0x28;
      lo = -0x73;
      dn = -0x14;
      dp = 3;
    } else if (n == 3) {
      hi = 0x37;
      lo = -0x69;
      dn = -0x10;
      dp = 5;
    } else if (n == 2) {
      hi = 0x46;
      lo = -0x5f;
      dn = -0xc;
      dp = 7;
    } else if (n == 1) {
      hi = 0x55;
      lo = -0x55;
      dn = -8;
      dp = 9;
    } else {
      hi = 100;
      lo = -0x4b;
      dn = -5;
      dp = 0xb;
    }
    for (i = 0; i < 0x300; i++) {
      for (j = 0; j < 0x300; j++) {
        v = f3gmt_Relations_tbl[i][j];
        if (i != j && ai_Chars[i].id != 0xffff && ai_Chars[j].id != 0xffff) {
          if (v > hi)
            v += dn;
          else if (v < lo)
            v += dp;
          v = min(max(v, -0x7f), 0x7f);
          f3gmt_Relations_tbl[i][j] = (signed char)v;
        }
      }
    }
  } else {
    for (ci = 0; ci < 0x300; ci++)
      if (ai_Chars[ci].netId == to)
        break;
    if (ci >= 0x300 || ai_Chars[ci].id == 0xffff)
      return 1;
    if (kind == 3) {
      v = ai_Chars[ci].partner;
      for (j = 0; j < 0x300; j++)
        if (ai_Chars[j].netId != v)
          ai_RelationMem_arr[j][ci] =
              (signed char)(int)(ai_RelationMem_arr[j][ci] * m->rel.scale);
    } else {
      for (cj = 0; cj < 0x300; cj++)
        if (ai_Chars[cj].netId == from)
          break;
      if (cj >= 0x300 || ai_Chars[cj].id == 0xffff)
        return 1;
      if (kind == 2) {
        v = f3gmt_Relations_tbl[cj][ci];
        ai_RelationMem_arr[cj][ci] = 0;
        v += m->rel.delta;
        v = min(max(-0x7f, v), 0x7f);
        f3gmt_Relations_tbl[cj][ci] = (signed char)v;
      } else if (kind == 1) {
        v = f3gmt_Relations_tbl[cj][ci] + m->rel.delta;
        v = min(max(-0x7f, v), 0x7f);
        f3gmt_Relations_tbl[cj][ci] = (signed char)v;
        if (m->rel.delta >= 0)
          v /= 2;
        v += ai_RelationMem_arr[cj][ci];
        ai_RelationMem_arr[cj][ci] = (signed char)min(max(-0x7f, v), 0x7f);
      } else if (kind == 0) {
        v = f3gmt_Relations_tbl[cj][ci] + m->rel.delta;
        v = min(max(-0x7f, v), 0x7f);
        f3gmt_Relations_tbl[cj][ci] = (signed char)v;
      }
    }
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000dec0, handler of type 0x1c: creates the job / message box of the long message (AIMSG, 0xf8 bytes copied
   from cm_LongMessage_arr) and its texts (after it in cm_LongMessage_arr), and adopts the message's next event id */

int cm_ExLongMessage(G17MSG *m, G17STAT *s) {
  /* the server hands out the event ids: the clients create the event */
  m->nextEventId = ai_EventId;
  ai_EventId++;
  return 0;
}
/* unlinked: handler of type 0x1d ("cm_ExSetHE"): sets the start, end and clock60 times, the stage and the argument
   block of the event whose id the message names; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[29] points */

int cm_ExSetHE(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of type 0x1e: the server's game time (an AITIME); when it is later than ours, the clock moves
   on and the world's steps run (events, the rating base, the characters, the goods reserves, the master carts); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[30] points */

int cm_ExTime(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of type 0x1f: the game is over, back to the main loop (reasoned: the server's end-of-game
   message, the same pop as ai_QuitGame and the closed connection); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[31] points */

int cm_ExGameOver(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000dee0, handler of type 0x20, the system message, on a copy of it by its kind: 0 seeds the random numbers and
   sets up the weather, 2 the day end request (and the net flags 8 / 0x10), 3 sets the game clock (with the clock
   update off), 4 shows a building's scene, 5 seeds, 6 the number of players, 7 the net player, 8 / 10 take / end
   the mission partner (2 in the state when it is not ours), 9 the mission mode, 12 rebuilds the default scene's
   height map, 13 colours the banners, 15 a save request, 16 a save acknowledgement, 17 counts a notice, 18 sets
   the game speed (0..4), 19 the player who left, 20 a pending election; the state 1 (2: refused) */

int cm_ExSysMessage(G17MSG *m, G17STAT *s) {
  int k;

  /* the server notes the lobby's ready (kind 1) and the sync (kind 0xe) of the sender and keeps the game speed
     (kind 18); the clients act on the rest */
  if (m->sys.kind == CMSYS_END_ROUND)
    srv_Conns[m->sender].flags |= SRV_LOBBY_READY;
  if (m->sys.kind == CMSYS_SYNC)
    srv_Conns[m->sender].flags |= SRV_SYNC;
  if (m->sys.kind == CMSYS_SPEED) {
    k = m->sys.arg[0];
    if (k >= 4)
      k = 4;
    cm_SpeedLevel = k;
    cm_SpeedTick = cm_SpeedTicks[k];
  }
  return 0;
}
/* server:0x1000df60, handler of type 0x21: kills the character the message names (its netId) with its mode
   (cm_SendKillCharacter), after stopping the event script it runs */

int cm_ExKillCharacter(G17MSG *m, G17STAT *s) {
  AICHAR *c;

  /* the server kills the character in its tables only (no scene, no script) and reports no state */
  c = gm_FindChar(m->kill.netId);
  if (c != 0)
    gm_KillSpieler(c->id, m->kill.mode);
  return 0;
}
/* server:0x1000df90, handler of type 0x22, "cm_ExAddStraftat": stores the crime m->crime in a free slot of ai_Crimes under a
   new id (the sender's when connected, else the next of ai_NextCrimeId); a culprit of kind 6 counts mission event
   0x17; without a place the victim's building (bld2, else bld) is it; the culprit's grid cells around the place get
   an amount (ord_AddGridAmount); every job 0x18 about the culprit gets the evidence, its character told (with a
   state); the state 1, kind 6, the record; -1 when ai_Crimes is full */

int cm_ExAddStraftat(G17MSG *m, G17STAT *s) {
  /* the server hands out the crime ids: the clients record the crime */
  m->crime.id = ai_NextCrimeId;
  ai_NextCrimeId++;
  return 0;
}
/* unlinked: handler of type 0x23: retires the crime the message names (cm_SendRetireCrime), force: even while it
   counts down; gv_RetireCrime's result 1 / 2 / 3 (it stays / is handed over / no such record) is returned as is; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[35] points */

int cm_ExRetireCrime(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x24: stores the proof pair (the crime id, the character's netId) in ai_Evidence; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[36] points */

int cm_ExProofExecuted(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x25: drops the proof pair (the crime id, the character's netId) from ai_Evidence; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[37] points */

int cm_ExDropEvidence(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of type 0x26, "cm_ExSendCutInfo": the joined long message (a CMCUTINFO) becomes the cutscene
   record of the player m->cut.playerId when it belongs to the current fight; 1 when the player has no record; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[38] points */

int cm_ExSendCutInfo(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000dfb0, message 0x27: adds the joined party record (cm_LongMessage_arr, 0x114 bytes) as a new scene party, with the
   party id and the random seed the message carries */

int cm_ExNewParty(G17MSG *m, G17STAT *s) {
  CMNEWPARTYMSG *d;

  /* the server hands out the party ids and the seeds: the clients make the party */
  d = &m->newParty;
  d->partyId = ai_NextPartyId;
  d->seed = timeGetTime();
  ai_NextPartyId++;
  return 0;
}
/* unlinked: handler of type 0x28: allocates a cutscene ("cm_ExAllocCutscene"); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[40] points */

int cm_ExAllocCutscene(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x29: adds the member netId (data[4]) to the scene party data[0]; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[41] points */

int cm_ExAddPartyMember(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x2a: removes the member netId (data[4]) from the scene party data[0]; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[42] points */

int cm_ExLeaveParty(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000dfe0, handler of type 0x2b: removes from the holder data[0] (gm_FindById: a building, a character or an
   object) the entry m->remove.entry (gm_RemoveOwned) - from a building's object list, or with an objId from the
   list of its object of that id; -2 when the building has no such object, -1 when the holder is unknown, else
   gm_RemoveOwned's non-0 result; 0 and the state 1 when removed (the state 2 before) */

int cm_ExRemoveOwned(G17MSG *m, G17STAT *s) {
  AIBLD *bld;
  AIOBJ *obj;
  AICHAR *chr;
  int r;

  if (s != 0)
    s->state = CM_SLOT_REFUSED;
  gm_FindById(&bld, &obj, &chr, m->remove.holder);
  if (bld != 0) {
    if (m->remove.objId == -1)
      r = gm_RemoveOwned(&bld->objList, m->remove.entry);
    else {
      obj = gm_Query(bld->objList, 2, 6, 1, m->remove.objId);
      if (obj != 0)
        r = gm_RemoveOwned(&obj->list, m->remove.entry);
      else
        return -2;
    }
    if (r != 0)
      return r;
  } else if (chr != 0) {
    r = gm_RemoveOwned(&chr->inventory, m->remove.entry);
    if (r != 0)
      return r;
  } else if (obj != 0) {
    r = gm_RemoveOwned(&obj->list, m->remove.entry);
    if (r != 0)
      return r;
  } else
    return -1;
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000e0b0, handler of type 0x2c: sets the plant m->plant at its cell of the building's vegetation map (in the
   building's scene, veg_SetPlant) when the type fits there (with fall always), stamping the building and the
   fallId; with fall a plant already felled by another (fallId != -1) refuses (1); without fall and with a fallId
   the plant felled with that id is put back (its object rebuilt, fallId -1). The state 1 (2: nothing set), kind
   5, the plant */

int cm_ExSetPlant(G17MSG *m, G17STAT *s) {
  char r = 2;
  G15PLANT *o = 0;
  int fits = 0;
  AIBLD *b;
  G15TREE *t;

  m->plant.id = veg_NextId; /* the server hands out the ids */
  b = gm_BuildQuery(1, 1, m->plant.bldId);
  if (b != 0) {
    t = veg_FindType(m->plant.type);
    if (t != 0 && m->plant.fall == 0) {
      if (veg_Fits(b->plants, m->plant.x, m->plant.z, t->size) != 0)
        fits = 1;
    } else
      fits = 1;
    if (m->plant.fall != 0) {
      o = veg_FindPlantAt(b->plants, m->plant.x, m->plant.z);
      if (o != 0 && o->fallId != -1)
        return 1;
    } else if (m->plant.fallId != -1) {
      o = veg_FindPlantAt(b->plants, m->plant.x, m->plant.z);
      if (s != 0) {
        s->ref = o;
        s->state = CM_SLOT_DONE;
        s->kind = 5;
      }
      return 0;
    }
    if (fits != 0)
      o = veg_SetPlant(b->plants, m->plant.x, m->plant.z, m->plant.type,
                       m->plant.fall);
    if (o != 0) {
      r = 1;
      o->bldId = b->id;
      if (m->plant.fall != 0)
        o->fallId = m->plant.fallId;
    }
  }
  if (s != 0) {
    s->state = r;
    s->kind = 5;
    s->ref = o;
  }
  return 0;
}
/* server:0x1000e200, message 0x2d: creates the church's sermon object (kind 0x1b5) in the building owner (data[4], resolved
   by cm_ResolveId), copies the sermon settings (data[8], AISERMON) into it and sets it 0x40 percent full */

int cm_ExCreateSermon(G17MSG *m, G17STAT *s) {
  AIOBJ *o;
  int k;

  m->obj.objectId = ai_NextObjectId; /* the server hands out the ids */
  k = cm_ResolveId((int)m, m->obj.owner);
  m->obj.owner = k;
  o = gm_CreateObject(k, ob_THEMA_PREDIGT, 1);
  if (o == 0)
    return 1;
  srv_Conns[m->sender].lastObjectId = o->objId;
  o->fill = 0x40;
  o->sermon = m->obj.value.sermon;
  o->sermon.enabled = 0;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 3;
    s->ref = o;
  }
  return 0;
}
/* unlinked: message 0x2e: the character sp_<netId> (data[0]) gets the action 0x2d to walk to the cell (x, z) in the
   scene (data[4], data[8], data[0xc]); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[46] points */

int cm_ExChrWalkTo(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x2f (cm_RequestChrMove): the character "sp_<netId>" walks to the object `name`
   (objId: the object instance, -1: none) of the building bldId and sits down, or gets the action 0x39; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[47] points */

int cm_ExChrWalkToDummy(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x30 (cm_RequestChrMoveToUniverse): the character "sp_<netId>" is sent to the
   building bldId / room objId with the action 0x33 (a move to the object `name`, or to the building's door); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[48] points */

int cm_ExChrMoveToUniverse(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x31 (cm_SendChrStop): stops the actions of the character "sp_<charId>"; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[49] points */

int cm_ExChrStop(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x32: puts the character "sp_<charId>" at the position pos; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[50] points */

int cm_ExChrSetPos(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x33 (cm_SendCartState): the cart "sp_<cartId>" gets the action 0x38 with state; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[51] points */

int cm_ExCartState(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x34 (cm_SendPlaceOnStage): places the character charId on the stage of the
   building bldId / room objId (gm_PlaceOnStage); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[52] points */

int cm_ExPlaceOnStage(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}

/* unlinked: handler of message 0x35 ("cm_ExChrGotoBuilding"): sends the character "sp_<charId>" from the building
   it is in (group) to the building bldId and its room objId, queueing the actions on the way: out of a home
   building through the gate of its room (ch_UseGate) and its transporter, out of another building through its
   door ("dummy_EINGANG"), a walk (0x2d) to the door ("dummy_TUER") of the target, the scene change 0x33 between
   two 0x38 actions, then the room's gate or the sit-down 0x39. Each action gets the message's reason.; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[53] points */
int cm_ExChrGotoBuilding(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x36 (cm_SendChrUseGates): the character "sp_<charId>" goes from the room it is in
   (scriptGroup, else the building's main room 0xfd) through the gates "dummy_gate_ob_<goods name>" to the room objId
   of building bldId, through "dummy_gate_ob_AUSSEN_RAUM" when that is the main room; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[54] points */
int cm_ExChrUseGates(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x37 (cm_SendChrAnim): queues the animation name on the character "sp_<charId>"
   count times; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[55] points */

int cm_ExChrAnim(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000e290, handler of message 0x38 (cm_SendOwnership): hands the building bldId to the owner ownerId with the
   master masterId (gm_AssignBuilding) */

int cm_ExOwnership(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AICHAR *c1, *c2;

  b = gm_BuildQuery(1, 1, m->owner.bldId);
  if (b == 0)
    return 1;
  c1 = gm_FindChar(m->owner.ownerId);
  if (c1 == 0 && m->owner.ownerId != -1)
    return 1;
  c2 = gm_FindChar(m->owner.masterId);
  if (c2 == 0 && m->owner.masterId != -1)
    return 2;
  gm_AssignBuilding(b, c2->id, c1->id);
  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000e330, handler of message 0x39 (cm_SendBoss): the building bldId becomes the home (bld2) of the character
   charId (-1: none); a home building (AIBTYPE.kind 1) counts its residents up to the capacity of its ord kind record
   (fails when full), the former home counts one down */
int cm_ExSetHome(G17MSG *m, G17STAT *s) {
  ORDKIND kind;
  AIBLD *b, *o;
  AICHAR *c;

  b = gm_BuildQuery(1, 1, m->home.bldId);
  if (b == 0)
    return 1;
  c = gm_FindChar(m->home.charId);
  if (c == 0 && m->home.charId != -1)
    return 1;
  if (ai_BTypesPtr[b->type].kind == gt_PERSONALWOHNUNG) {
    ord_GetKindRecord(b->type, &kind);
    if (b->residents >= kind.residents)
      return 1;
    b->residents++;
  }
  o = c->bld2;
  if (o != 0) {
    if (ai_BTypesPtr[o->type].kind == gt_PERSONALWOHNUNG && o->residents > 0)
      o->residents--;
  }
  c->bld2 = b;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000e430, handler of message 0x3a ("cm_ExGebUpgrade"): the building bldId goes one level up (its type is the next of
   its line, refused at the line's maxLevel) and half way to a level of 100; capacities and stock follow its new type,
   a graveyard grows. Its model "<data>gebaeude/*gb_<NAME>[_A.._C].ogr" (_A / _B by the owner's sex for type 0x21)
   is loaded in the town scene and replaces the old object at its place and heading, with the upgrade effect
   script, the hooks, banners, the season's textures, torches, lights and a restarted chimney smoke. */
int cm_ExGebUpgrade(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIBTYPE *t;

  m->upgrade.nextObjId = ai_NextObjectId; /* the server hands out the ids */
  b = gm_BuildQuery(1, 1, m->upgrade.bldId);
  if (b == 0)
    return 1;
  t = &ai_BTypesPtr[b->type];
  if (t->level >= t->maxLevel) {
    err_Message("cm_ExSetGebUpgrade(): already highest level");
    return 1;
  }
  b->type++;
  b->level = b->level + (100 - b->level) / 2;
  gm_SetCapacities(b);
  gm_StockBuildingObjects(b);
  if (t->kind == gt_FRIEDHOF)
    gv_GrowGraveyard(b);
  gm_RefreshGoodsLists(ai_OwnPlayer);
  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000e510, message 0x3b (cm_SendBuildingDestroyed): destroys the building m->destroy.bldId - frees its carts,
   drops it from every character whose bld it is, deletes its scene object, stops its chimney smoke effect, then
   frees the building record */

int cm_ExBuildingDestroyed(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIOBJ *o;
  AIBLD **bld;

  b = gm_BuildQuery(1, 1, m->destroy.bldId);
  if (b == 0)
    return 1;
  for (o = gm_Query(0, 2, 7, 4, 0x1d); o != 0; o = gm_QueryNext()) {
    if (o->cart.bldId == b->id)
      gm_FreeObject(o);
  }
  /* the bld of every character record (the end is the field of the record after the table) */
  for (bld = &ai_Chars[0].bld; (intptr_t)bld < (intptr_t)&ai_Chars[0x300].bld;
       bld = (AIBLD **)((char *)bld + sizeof(AICHAR))) {
    if (*bld == b)
      *bld = 0;
  }
  gm_FreeBuilding(b);
  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* unlinked: message 0x3c (cm_SendHandOverCrimes): hands the crimes over (or reopens them); the state is 2 unless
   gv_HandOverCrimes reports crimes, then 1; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[60] points */

int cm_ExHandOverCrimes(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000e5b0, handler of message 0x3d (cm_SendHire): hires a character for the building bldId: the applicant charId
   (a new one of the kind, title and job when it has none or already works), placed in its home's (homeId, else the
   applicant's own) or the building's main room; a worker of the titles 1 / 2 / 0xf / 0x10 / 0x13 / 0x14 gets the
   item 0x154 when it holds no weapon, the others drop the weapon they hold; it works in the building from now,
   moves into the home, gets the building's work settings (and its budget with a job) and a fresh job */
int cm_ExHire(G17MSG *m, G17STAT *s) {
  AIBLD *b, *home = 0;
  AICHAR *c;
  AIOBJ *t;
  AIWEAPON *w;
  unsigned char title;

  m->hire.objectId = ai_NextObjectId; /* the server hands out the ids and the seeds */
  m->hire.seed = rand();
  util_Seed(m->hire.seed);
  b = gm_BuildQuery(1, 1, m->hire.bldId);
  if (b == 0)
    return 1;
  c = gm_FindChar(m->hire.charId);
  if (m->hire.homeId != -1) {
    home = gm_BuildQuery(1, 1, m->hire.homeId);
    if (home == 0)
      return 1;
  } else if (c != 0)
    home = c->bld2;
  if (c == 0 || c->bld != 0)
    c = gm_SpawnCharacter(6, m->hire.kind, 0x12, m->hire.job, m->hire.title,
                          home);
  if (c == 0) {
    if (s != 0) {
      s->state = CM_SLOT_REFUSED;
      s->kind = 1;
      s->ref = 0;
    }
    return 2;
  }
  if (m->hire.title != 0)
    c->title = m->hire.title;
  if (m->hire.job != 0)
    c->jobId = m->hire.job;
  else
    c->jobId = 0;
  c->kind = m->hire.kind;
  /* the server puts nobody on a stage: only the home's object is looked up, its result unused */
  if (c->scene == 0 && home != 0)
    t = gm_HomeObject(home);
  title = m->hire.title;
  if (title != 2 && title != 1 && title != 0x10 && title != 0xf &&
      title != 0x14 && title != 0x13) {
    w = cm_CharWeapon(c);
    if (w->id != 0) {
      gm_TakeObjekt(c->netId, w->id, 1);
    }
  } else {
    w = cm_CharWeapon(c);
    if (w->id == 0) {
      gm_CreateObject(c->netId, ob_DOLCH, 1);
    }
  }
  c->bld = b;
  if (home != 0)
    gm_MoveIntoHome(c, home);
  c->jobDays = 0;
  c->flags1c8 &= ~AI_CHF_HIRED;
  ai_ResetJob(c);
  memcpy(&c->flags1b4, &b->workSet, sizeof(b->workSet));
  if (m->hire.job != 0)
    c->budget = b->budget;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 1;
    s->ref = c;
  }
  return 0;
}

/* unlinked: handler of message 0x3e (cm_SendCharModel): the character charId gets the model "<body>_<name>": a new
   scene object at the old one's place and angles (its name, owner and pick id kept), relit and marked as a
   character's body; the model's text after its last '_' goes to the body name, the text before it to the full
   name (an empty body name without a '_'; the second strrchr searches past the last '_' and finds none); in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[62] points */

int cm_ExCharModel(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x3f (cm_SendGoodsRecord): replaces the goods record of the message's player and item
   (gm_FindGoods) by the 0x80-byte record that follows the player byte; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[63] points */

int cm_ExGoodsRecord(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x40 (cm_SendGoodsDelta): adds the three daily counters and the four floats of the message to
   the goods record (gm_FindGoods) of its player and item; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[64] points */

int cm_ExGoodsDelta(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x41 (cm_SendLoadStatistics): restores the statistics record from the message's 0x3a-byte payload; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[65] points */

int cm_ExLoadStatistics(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x42 (cm_SendUpdateSmoke): restarts the chimney smoke of the building m->smoke.bldId when it
   is no home and has a scene object; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[66] points */

int cm_ExUpdateSmoke(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x43 (cm_SendSkillsChanged): shows the objects of the building (bld2) of the character whose
   skills were raised; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[67] points */

int cm_ExSkillsChanged(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000e7a0, message 0x44 (cm_SendApplication): accepts the office application (amt_AcceptApplication); the state
   is 2 when it failed, 1 when it was accepted, and the handler returns 1 on a failure */

int cm_ExApplication(G17MSG *m, G17STAT *s) {
  int r;

  r = amt_AcceptApplication(&m->app);
  return r == 0;
}
/* server:0x1000e7c0, message 0x45 (cm_SendOfficeRecord): executes the office message (amt_ExecuteOfficeMessage); the state is 2
   when it failed, 1 when it went through, and the handler returns 1 on a failure */

int cm_ExOfficeMessage(G17MSG *m, G17STAT *s) {
  int r;

  r = amt_ExecuteOfficeMessage(&m->office);
  return r == 0;
}
/* server:0x1000e7e0, message 0x46 (cm_SendDecisionValue): stores the decision record's new value (gv_OnDecisionValue); the
   state is 2 when the record was bad, 1 when it was stored, and the handler returns 0 */

int cm_ExDecisionValue(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x47 (cm_SendCharClear): moves the character out of its group (sv_MoveToGroup) to the
   message's room, unless its id is 0xffff; an id gm_FindChar does not find is an error; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[71] points */

int cm_ExChangePlayerHe(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: message 0x48 (cm_SendSetJob): gives the character the job (gm_SetJob) and chooses its head icon;
   an id gm_FindChar does not find returns 1; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[72] points */

int cm_ExSetJob(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000e7f0, handler of message 0x49 (sent by 0x4c59f0, he.c's spy "SPIONAGE"): creates a character of the kind with
   job and title (gm_CreateCharacter) at the building bldId (an id cm_ResolveId maps; -1: none), in its room objId
   (-1: none), without a workplace, as kind 0xd, holding the item; cm_LastCharId is its id */
int cm_ExSpawnCharacter(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIOBJ *t;
  int id, k;

  m->spawn.objectId = ai_NextObjectId; /* the server hands out the ids */
  m->spawn.seed = rand();
  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 1;
    s->ref = 0;
  }
  util_Seed(m->spawn.seed);
  if (m->spawn.bldId == -1)
    b = 0;
  else {
    k = cm_ResolveId((int)m, m->spawn.bldId);
    m->spawn.bldId = k;
    b = gm_BuildQuery(1, 1, k);
    if (b == 0)
      return 1;
  }
  id = gm_CreateCharacter(m->spawn.kind, -1, -1, 0x14, 0, m->spawn.job,
                          m->spawn.title, 0);
  if (id == 0xffff)
    return 1;
  if (m->spawn.objId != -1) /* no stage on the server */
    gm_FindObjectInst(m->spawn.objId);
  ai_Chars[id].bld = 0;
  ai_Chars[id].kind = AICHAR_SPAWNED;
  if (m->spawn.item != 0) {
    gm_CreateObject(ai_Chars[id].netId, m->spawn.item, 1);
  }
  srv_Conns[m->sender].lastCharId = ai_Chars[id].netId;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 1;
    s->ref = &ai_Chars[id];
  }
  return 0;
}
/* server:0x1000e930, message 0x4a (cm_SendFreeObject): frees the object gm_FindObjectInst finds; an object it does not
   find returns 1 */

int cm_ExFreeObject(G17MSG *m, G17STAT *s) {
  AIOBJ *t;

  t = gm_FindObjectInst(m->freeObject.objId);
  if (t == 0)
    return 1;
  gm_FreeObject(t);
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000e970, handler of message 0x4b (cm_SendChat): the chat text is appended to cm_ChatLogList (cleared first once it
   holds more than 5 "$A" line breaks) when the player's character is among the 8 receivers or the message is our
   own (s != 0); sv_ChatTime notes when */
int cm_ExChat(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000e990, handler of message 0x4c, "cm_ExCreateGeb": creates a building of kind m->geb.kind for the character
   m->geb.owner (gm_CreateBuilding), finds its model "<data>gebaeude/*<NAME>.ogr" or "*<NAME>_A .. _C.ogr" in the
   VFS, loads it into scene 0 at m->geb.pos / m->geb.rot, drops it onto the ground, hooks it to the building record
   and removes the "vg_" objects (d3_ForEachObject over the default scene with ai_VgFilter) under the building's
   construction site (lc_GetGebaeudeBauplatz); banners and the road follow. s (when given) gets the building
   (state 1, kind 2). Returns 1 when the character or the building is missing, else 0 */

int cm_ExCreateGeb(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AICHAR *c;

  c = gm_FindChar(m->geb.owner);
  if (c == 0)
    return 1;
  m->geb.objectId = ai_NextObjectId; /* the server hands out the ids */
  b = gm_CreateBuilding(m->geb.kind, c->id);
  if (b == 0)
    return 1;
  srv_Conns[m->sender].lastBuildingId = b->id;
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 2;
    s->ref = b;
  }
  return 0;
}
/* unlinked: message 0x4d (cm_SendCharHalt): stops the event script the character's model runs; an id
   gm_FindChar does not find returns 1; in the server LINK folds it (/OPT:ICF) into cm_ExChat, server:0x1000e970, where the server's cm_Handlers[77] points */

int cm_ExCharHalt(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* unlinked: message 0x4e (cm_SendObjCell): walks the character name (data[0]) to the cell x / z and, when the
   message names a second object, targets it by name; with a stat record the walk (0x2d) is queued, else the
   action 0x3a; in the server LINK folds it (/OPT:ICF) into cm_ExChat, server:0x1000e970, where the server's cm_Handlers[78] points */

int cm_ExObjCell(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* unlinked: message 0x4f (no sender in the sources; reasoned: the path cells of a walk): writes up to two cells
   of the named character's walk action 0x3a into its path, from the cell "from" up to "to"; 1 when the name is
   not found, 2 when the character runs no 0x3a action; in the server LINK folds it (/OPT:ICF) into cm_ExChat, server:0x1000e970, where the server's cm_Handlers[79] points */

int cm_ExWalkPath(G17MSG *m, G17STAT *s) {
  /* the server only passes it on */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 0;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000ea10, handler of message 0x50: when the message's fight is our player's party, the entry m->cutEntry.entry is
   stored into the cutscene record of player m->cutEntry.playerId, in the slot of its character (a fighter or any
   character; cm_CutEntrySlot finds or takes the slot); an entry of state 0 frees the slot again (charId -1). Returns 1
   for a message of another fight, else 0 */

int cm_ExCutEntry(G17MSG *m, G17STAT *s) {
  /* the server only passes it on (a fight message, kind 8) */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 8;
    s->ref = 0;
  }
  return 0;
}
/* unlinked: handler of message 0x51: as cm_ExCutEntry (0x50), but the entry of the character (a fighter) in the
   cutscene record of player m->cutEntry.playerId is overwritten only when it is in the message's state (and, in
   state 2, has its stateArg). Returns 1 for a message of another fight, else 0; in the server LINK folds it (/OPT:ICF) into cm_ExCutEntry, server:0x1000ea10, where the server's cm_Handlers[81] points */

int cm_ExCutEntryUpdate(G17MSG *m, G17STAT *s) {
  /* the server only passes it on (a fight message, kind 8) */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 8;
    s->ref = 0;
  }
  return 0;
}
/* unlinked: handler of message 0x52 (cm_SendDamage): shows the damage on the fighter and takes it from its v024
   (the decaying value sent as field 0x24), then sets its health to the message's; in the server LINK folds it (/OPT:ICF) into cm_ExCutEntry, server:0x1000ea10, where the server's cm_Handlers[82] points */

int cm_ExDamage(G17MSG *m, G17STAT *s) {
  /* the server only passes it on (a fight message, kind 8) */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 8;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000ea30, handler of message 0x53 for a tavern's dark corner (the execute side of cm_CheckDarkCorner): 'cler'
   resets the three evidence offers and the year of the corner's kind 0x12c object in building m->script.bldId,
   'buy ' clears the offer m->script.offer (and tells the owner, ai_ShowPurchaseNews); s->state is 1 when done,
   2 (refused) when the command is, and 1 is returned then */

int cm_ExDarkCorner(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIOBJ *q;
  AICHAR *c;
  int i, k;

  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  if (m->script.op == 'cler') {
    b = gm_BuildQuery(1, 1, m->script.bldId);
    if (b == 0)
      return 1;
    q = gm_Query(b->objList, 2, 6, 0, ob_DUNKLE_ECKE);
    if (q == 0)
      return 1;
    if (ai_Time_rec.year - q->corner.cornerYear > 1) {
      q->corner.recs[0] = -1;
      q->corner.recs[1] = -1;
      q->corner.recs[2] = -1;
      q->corner.cornerYear = ai_Time_rec.year - 1;
    } else
      return 1;
  } else if (m->script.op == 'buy ') {
    c = gm_FindChar(m->script.netId);
    if (c == 0)
      return 1;
    b = gm_BuildQuery(1, 1, m->script.bldId);
    if (b == 0)
      return 1;
    q = gm_Query(b->objList, 2, 6, 0, ob_DUNKLE_ECKE);
    if (q == 0)
      return 1;
    k = m->script.offer;
    for (i = 0; i < 3; i++) {
      if (q->corner.recs[i] == k)
        break;
    }
    if (i >= 3)
      return 1;
    q->corner.recs[i] = -1;
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000eb70, handler of message 0x54 (cm_SendTableRequest): the seats of the table (object kind 0x12d) in the
   building m->table.bldId: 'join' seats the character m->table.charId in the first free seat (not twice), 'leav'
   frees its seat, 'cler' frees it everywhere (refused while the building's owner is another living character not of
   kind 0xf); the inn meeting script he_StammtischCommand hears of it when s is given. s->state is 2 (refused) unless the
   request is carried out; returns 1 when refused, 0 when done */

int cm_ExTableRequest(G17MSG *m, G17STAT *s) {
  AIBLD *b;
  AIOBJ *q;
  AICHAR *ch;
  int i, j;

  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  if (m->table.op == 'join') {
    b = gm_BuildQuery(1, 1, m->table.bldId);
    if (b == 0)
      return 1;
    q = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH);
    if (q == 0)
      return 1;
    for (i = 0; i < 4; i++) {
      if (q->seats[i] == m->table.charId)
        return 1;
    }
    for (j = 0; j < 4; j++) {
      if (q->seats[j] == -1)
        break;
    }
    if (j >= 4)
      return 1;
    if (s != 0) /* no Stammtisch scenes on the server */
      s->state = CM_SLOT_DONE;
    q->seats[j] = m->table.charId;
    return 0;
  }
  if (m->table.op == 'leav') {
    b = gm_BuildQuery(1, 1, m->table.bldId);
    if (b == 0)
      return 1;
    q = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH);
    if (q == 0)
      return 1;
    for (j = 0; j < 4; j++) {
      if (q->seats[j] == m->table.charId)
        break;
    }
    if (j >= 4)
      return 1;
    if (s != 0) /* no Stammtisch scenes on the server */
      s->state = CM_SLOT_DONE;
    q->seats[j] = -1;
    return 0;
  }
  if (m->table.op == 'cler') {
    b = gm_BuildQuery(1, 1, m->table.bldId);
    if (b == 0)
      return 1;
    if (b->owner != 0xffff) {
      ch = &ai_Chars[b->owner];
      if (ch != 0 && (char *)ch != (char *)ai_PlayerChar && ch->health != 0 &&
          ch->kind != AICHAR_DEAD)
        return 1;
    }
    q = gm_Query(b->objList, 2, 6, 0, ob_STAMMTISCH);
    if (q == 0)
      return 1;
    if (s != 0) /* no Stammtisch scenes on the server */
      s->state = CM_SLOT_DONE;
    for (j = 0; j < 4; j++) {
      if (q->seats[j] == m->table.charId)
        q->seats[j] = -1;
    }
    return 0;
  }
  return 1;
}


/* unlinked: handler of message 0x55 (cm_SendFightCommand): runs the command m->fight.cmd of the fighter
   m->fight.slot.id in the current fight (only when the message is for our fight), at the position, rotation and
   health the message carries; in the server LINK folds it (/OPT:ICF) into cm_ExCutEntry, server:0x1000ea10, where the server's cm_Handlers[85] points */

int cm_ExFightCommand(G17MSG *m, G17STAT *s) {
  /* the server only passes it on (a fight message, kind 8) */
  if (s != 0) {
    s->state = CM_SLOT_DONE;
    s->kind = 8;
    s->ref = 0;
  }
  return 0;
}
/* server:0x1000ed30, handler of message 0x56 (cm_SendMessageRecord): hands the message record to ord_HandleMessageRecord
   ('init' / 'set ' copy it into ord_MessageRecord, 'dsbl' / 'enbl' toggle its enabled flag); 1 when refused */

int cm_ExMessageRecord(G17MSG *m, G17STAT *s) {
  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  if (s != 0)
    s->state = CM_SLOT_DONE;
  return 0;
}
/* server:0x1000ed50, handler of message 0x57 (cm_SendChrDelete): deletes the scene character of the character
   m->chrDelete.charId and clears its AICHAR.scene; s->state is 1 when deleted, 2 (refused) and 1 returned when
   the character or its scene character is missing */

int cm_ExChrDelete(G17MSG *m, G17STAT *s) {
  AICHAR *c;

  if (s != 0) {
    s->state = CM_SLOT_REFUSED;
    s->kind = 0;
    s->ref = 0;
  }
  c = gm_FindChar(m->chrDelete.charId);
  if (c != 0) /* the server has no scene characters */
    return 0;
  return 1;
}
/* unlinked: handler of message 0x58 (cm_SendCancelParty): ends the party m->cancelParty.partyId: clears the
   AICHAR.partyId of each of its members (the link back to the record's id) and clears the record; s->state is 1; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[88] points */

int cm_ExCancelParty(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* server:0x1000ed80, handler of message 0x59 (cm_SendCutsceneReady): marks the party m->ready.partyId ready (G28REC.state)
   and sets its 16 members' AICHAR.partyId to it; s->state is 2 (refused) when the check refuses, 1 when done */

int cm_ExCutsceneReady(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  int i;

  if (cm_CheckCutsceneReady(m) != 0) {
    if (s != 0)
      s->state = CM_SLOT_REFUSED;
    return 1;
  }
  for (i = 0; i < 16; i++) {
    c = gm_FindChar(m->ready.members[i]);
    if (c != 0)
      c->partyId = m->ready.partyId;
  }
  return 0;
}
/* server:0x1000ede0, handler of message 0x5a (cm_SendMoneyDelta): adds m->money.delta to the AICHAR.money of the character
   m->money.charId, kept in 0 .. 0x32; s->state is 1 when done, 2 (refused) and 1 returned when it is missing */

int cm_ExMoneyDelta(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  int v;

  c = gm_FindChar(m->money.charId);
  if (c == 0)
    return 1;
  v = m->money.delta + c->money;
  v = v < 0 ? 0 : v;
  if (v >= 0x32)
    v = 0x32;
  c->money = v;
  return 0;
}
/* server:0x1000ee30, handler of message 0x5b (cm_SendHeldRounds): adds m->heldRounds.delta to the AICHAR.heldRounds of the
   character m->heldRounds.charId, kept in 0 .. 0xff; for our own character in a running game it pops to the game
   frame, and m->heldRounds.all goes to amt_ClearOfficesIfAll */

int cm_ExHeldRounds(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  int v;

  c = gm_FindChar(m->heldRounds.charId);
  if (c == 0)
    return 1;
  v = c->heldRounds + m->heldRounds.delta;
  v = v < 0 ? 0 : v;
  c->heldRounds = v >= 0xff ? 0xff : v;
  c->heldRounds = c->heldRounds > 0 ? c->heldRounds : 0;
  amt_ClearOfficesIfAll(c, m->heldRounds.all);
  return 0;
}
/* server:0x1000eea0, handler of message 0x5c, the office-swap request m->trade (an AMTTRADE, sent by amt_SendOfficeSwap): sets
   s->state 2 and executes the swap with amt_ExecuteSwapMessage, s->state 1 when it went through; returns 1 when the
   swap was refused (no such character, office or money), else 0 */

int cm_ExOfficeSwap(G17MSG *m, G17STAT *s) {
  int r;

  r = amt_ExecuteSwapMessage(&m->trade);
  if (r != 0)
    return 0;
  return 1;
}
/* server:0x1000eec0, handler of message 0x5d: adds data[8] to the skill data[4] (0 .. 4, AICHAR.skills) of the character
   data[0], clamped to 0 .. 252. s->state is 2 (refused) for an unknown character or skill (returns 1), else 1 */

int cm_ExAddSkill(G17MSG *m, G17STAT *s) {
  AICHAR *c;
  int k;
  float f;

  c = gm_FindChar(m->skill.charId);
  if (c == 0)
    return 1;
  k = m->skill.skill;
  if (k < 0 || k > 4)
    return 1;
  k = c->skills[k] + m->skill.delta;
  f = (float)k;
  /* MAX(MIN(f, 252), 0) as macros expand it: the MIN is evaluated again for the result */
  f = (f < 252.0f ? f : 252.0f) > 0.0f ? (f < 252.0f ? f : 252.0f) : 0.0f;
  c->skills[m->skill.skill] = (unsigned char)f;
  return 0;
}

/* server:0x1000ef70, handler of message 0x5e, the spy report m->spy (a HESPYREPORT, sent by cm_SendSpyReport) on the building
   m->spy.bldId: stores it in the report object 0xca of that building (a new one when it has none yet, m->spy.objId
   being the server's ai_NextObjectId), the building it reports on being m->spy.rep.bld; s->state 2, then 1; returns 1
   when either building is missing, else 0 */

int cm_ExSpyReport(G17MSG *m, G17STAT *s) {
  AIBLD *a, *b;
  AIOBJ *q;
  AIOBJ *r;
  int v;

  m->spy.objId = ai_NextObjectId; /* the server hands out the ids */
  a = gm_FindBuildingById(m->spy.rep.bld);
  if (a == 0)
    return 1;
  b = gm_FindBuildingById(m->spy.bldId);
  if (b == 0)
    return 1;
  q = gm_Query(b->objList, 1, 0, ob_WEIHPLAKETTE_1);
  while (q != 0) {
    if (q->report.bld == a->id)
      goto found;
    q = gm_QueryNext();
  }
  q = gm_CreateObject(b->id, ob_WEIHPLAKETTE_1, 1);
  if (q == 0)
    return 1;
  srv_Conns[m->sender].lastObjectId = q->objId;
found:
  r = q;
  r->report.when = m->spy.rep.when;
  r->report.bld = m->spy.rep.bld;
  r->report.goods = m->spy.rep.goods;
  r->report.skill = m->spy.rep.skill;
  r->report.know = r->report.know + m->spy.rep.know;
  if (r->report.know > 0x64)
    v = 0x64;
  else
    v = r->report.know;
  r->report.know = v;
  return 0;
}
/* unlinked: the handler table's entry for message 0x5f, the network lobby: the body is cm_ExLobby (0x4cd870), which
   VC6 reaches with a tail jump; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[95] points */

int cm_ExLobbyMessage(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the lobby is lb_ExLobbyServerCommand's */
}
/* server:0x1000f090, handler of message 0x60, the grave order m->data (a GVORDER): in a net game its objId is the server's
   ai_NextObjectId, otherwise its seed is filled with rand(); the order's type 0 .. 6 picks gv_BuryCharacter ..
   gv_AddNewDead (gv.h); returns their result, -1 for an unknown type; s->state 2, then 1 when the order succeeded */

int cm_ExGraveOrder(G17MSG *m, G17STAT *s) {
  m->graveOrder.objId = ai_NextObjectId; /* the server hands out the ids */
  m->graveOrder.seed = rand();
  switch (m->graveOrder.type) {
  case 0:
    return gv_BuryCharacter((int *)m->data);
  case 1:
    return gv_ReserveGrave(&m->graveOrder);
  case 2:
    return gv_ExtendGrave(&m->graveOrder);
  case 3:
    return gv_SetGraveHolder(&m->graveOrder);
  case 4:
    return gv_OpenSize(&m->graveOrder);
  case 5:
    return gv_AdjustEntry(&m->graveOrder);
  case 6:
    return gv_AddNewDead(&m->graveOrder);
  default:
    return -1;
  }
}
/* server:0x1000f120, handler of message 0x61, the grave move m->data (a GVMOVE): moves the dead of one grave size to another
   with gv_MoveGrave; s->state 2, then 1 when the move went through; returns gv_MoveGrave's result */

int cm_ExGraveMove(G17MSG *m, G17STAT *s) {
  int r;

  r = gv_MoveGrave(&m->graveMove);
  return r;
}
/* server:0x1000f140, handler of message 0x62, the raising of a dead person m->data (a GVRAISE): in a net game its objId is the
   server's ai_NextObjectId, otherwise its seed is filled with rand() and seeds util_Random; gv_RaiseDead raises the
   character, whose AICHAR pointer goes to s->value (s->state 2, then 1; kind 1); returns -1 when gv_RaiseDead found
   no grave or free slot (0xffff), else 0 */

int cm_ExRaiseDead(G17MSG *m, G17STAT *s) {
  int id;

  m->raiseDead.objId = ai_NextObjectId; /* the server hands out the ids and the seeds */
  m->raiseDead.seed = rand();
  util_Seed(m->raiseDead.seed);
  id = gv_RaiseDead(&m->raiseDead);
  if (id == 0xffff)
    return -1;
  return 0;
}
/* server:0x1000f180, handler of message 99, the alchemist creation m->data (an AHMCREATEMSG): in a net game its charId is the
   server's ai_NextObjectId, otherwise its seed is filled with rand() and seeds util_Random; ahm_CreateAlchemist makes
   the alchemist, whose AICHAR pointer goes to s->value (s->state 2, then 1; kind 1); returns -1 when no character was
   made (0xffff), else 0 */

int cm_ExCreateAlchemist(G17MSG *m, G17STAT *s) {
  int id;

  m->ahmCreate.charId = ai_NextObjectId; /* the server hands out the ids and the seeds */
  m->ahmCreate.seed = rand();
  util_Seed(m->ahmCreate.seed);
  id = ahm_CreateAlchemist(&m->ahmCreate);
  if (id == 0xffff)
    return -1;
  return 0;
}
/* server:0x1000f1c0, handler of message 0x64 (the alchemist orders, AHMORDER): the command o->tag ('SmSa' add value,
   'ErFi' delete, 'SsCa' set share, 'cRSa' set a place's value, 'Rdaa' add a place, 'Rdsa' remove a place) is applied
   to the alchemist record of the character o->charId's building. Returns -1 for an unknown character, -2 when it has
   no alchemist record, -3 for an unknown command, else 0; s->state is 1 when the command succeeded, else 2 */

int cm_ExAlchemistOrder(G17MSG *m, G17STAT *s) {
  AHMORDER *o;
  AICHAR *c;
  AIBLD *g;

  c = gm_FindChar(m->ahmOrder.charId);
  if (c == 0)
    return -1;
  if (ahm_HasRecord(c) == 0)
    return -2;
  o = &m->ahmOrder;
  switch ((unsigned int)o->tag) {
  case AHM_CMD_ADD_VALUE:
    ahm_AddValue(o, c->bld->ahm);
    break;
  case AHM_CMD_DELETE:
    g = c->bld;
    ahm_DeleteAlchemist(o, g->ahm, g);
    break;
  case AHM_CMD_SET_SHARE:
    ahm_SetShare(o, c->bld->ahm);
    break;
  case AHM_CMD_SET_PLACE:
    ahm_SetPlaceValue(o, c->bld->ahm);
    break;
  case AHM_CMD_ADD_PLACE:
    g = c->bld;
    ahm_AddPlace(o, g->ahm, g);
    break;
  case AHM_CMD_REMOVE_PLACE:
    g = c->bld;
    ahm_RemovePlace(o, g->ahm, g);
    break;
  default:
    return -3;
  }
  return 0;
}
/* unlinked: handler of message 0x65, the master change m->master (a G17MASTERMSG): the party m->master.partyId gets
   the character m->master.masterId as its host (G28REC.host); s->state 2, then 1; returns 1 when the party is gone; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[101] points */

int cm_ExMasterChange(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x66: 'nCTa' reserves the effect m->effect.effectId, 'nCTd' stops it;
   s->state 2, then 1 when the effect call succeeds; returns -1 on a failed or unknown tag; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[102] points */

int cm_ExEffect(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x67: starts the received cannon ball (GVSHOTMSG, the message data) in its effect
   slot; s->state 2, then 1 when the shot started; returns -1 without a slot or a free part; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[103] points */

int cm_ExShots(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of type 0x68: the route points (RTPOINT, m->route.count of them) of the joined message become
   the route of the cart m->route.objId (its old route is freed): linked in a local copy, then rt_CopyPoints; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[104] points */

int cm_ExSetRoute(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}
/* unlinked: handler of message 0x69 (cm_SendClearRoute): frees the route of the cart m->route.objId (its
   route list, AIOBJ.cart.route); s->state 2, then 1; returns -1 when the object is gone; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Handlers[105] points */

int cm_ExClearRoute(G17MSG *m, G17STAT *s) {
  return 0; /* the server ignores it: the clients act on it */
}


const int cm_SpeedTicks[] = {1155, 937, 770, 577, 385}; /* server:0x10024738, the five speeds: grave's gv_SaleShares follows */
int cm_SpeedTick = 770;                                    /* server:0x1002a528 */
unsigned int cm_SpeedLevel = 2; /* server:0x1002a52c, = 2 (0..4) */


int cm_ExAccept(
    G17MSG *m,
    G17STAT *
        s); /* the unlinked handler of type 2 at the end (ai_AlwaysTrue in the exe; the server's follows cm_ExNothing) */
int cm_CheckNothing(
    G17MSG *m); /* the unlinked check at the end (sv_ReturnZero in the exe) */
int (*cm_Handlers[0x6a])(G17MSG *m, G17STAT *s) = {
    cm_ExNothing,
    cm_ExGroupPassed,
    cm_ExAccept,
    cm_ExNothing,
    cm_ExNetFlags,
    cm_ExNothing,
    cm_ExNothing,
    cm_ExNothing,
    cm_ExLoadSize,
    cm_ExLoadBlock,
    cm_ExCreateBuilding,
    cm_ExCreateCharacter,
    cm_ExCreateNamedCharacter,
    cm_ExTakeOverCharacter,
    cm_ExDeleteObject,
    cm_ExMoveGoods,
    cm_ExMoveGoodsUnchecked,
    cm_ExSellObjekt,
    cm_ExMakeGoods,
    cm_ExMoveObject,
    cm_ExRemoveGoods,
    cm_ExCreateObject,
    cm_ExFieldDeltas,
    cm_ExFieldValues,
    cm_ExMoodDeltas,
    cm_ExSetField,
    cm_ExFloatDelta,
    cm_ExRelations,
    cm_ExLongMessage,
    cm_ExSetHE,
    cm_ExTime,
    cm_ExGameOver,
    cm_ExSysMessage,
    cm_ExKillCharacter,
    cm_ExAddStraftat,
    cm_ExRetireCrime,
    cm_ExProofExecuted,
    cm_ExDropEvidence,
    cm_ExSendCutInfo,
    cm_ExNewParty,
    cm_ExAllocCutscene,
    cm_ExAddPartyMember,
    cm_ExLeaveParty,
    cm_ExRemoveOwned,
    cm_ExSetPlant,
    cm_ExCreateSermon,
    cm_ExChrWalkTo,
    cm_ExChrWalkToDummy,
    cm_ExChrMoveToUniverse,
    cm_ExChrStop,
    cm_ExChrSetPos,
    cm_ExCartState,
    cm_ExPlaceOnStage,
    cm_ExChrGotoBuilding,
    cm_ExChrUseGates,
    cm_ExChrAnim,
    cm_ExOwnership,
    cm_ExSetHome,
    cm_ExGebUpgrade,
    cm_ExBuildingDestroyed,
    cm_ExHandOverCrimes,
    cm_ExHire,
    cm_ExCharModel,
    cm_ExGoodsRecord,
    cm_ExGoodsDelta,
    cm_ExLoadStatistics,
    cm_ExUpdateSmoke,
    cm_ExSkillsChanged,
    cm_ExApplication,
    cm_ExOfficeMessage,
    cm_ExDecisionValue,
    cm_ExChangePlayerHe,
    cm_ExSetJob,
    cm_ExSpawnCharacter,
    cm_ExFreeObject,
    cm_ExChat,
    cm_ExCreateGeb,
    cm_ExCharHalt,
    cm_ExObjCell,
    cm_ExWalkPath,
    cm_ExCutEntry,
    cm_ExCutEntryUpdate,
    cm_ExDamage,
    cm_ExDarkCorner,
    cm_ExTableRequest,
    cm_ExFightCommand,
    cm_ExMessageRecord,
    cm_ExChrDelete,
    cm_ExCancelParty,
    cm_ExCutsceneReady,
    cm_ExMoneyDelta,
    cm_ExHeldRounds,
    cm_ExOfficeSwap,
    cm_ExAddSkill,
    cm_ExSpyReport,
    cm_ExLobbyMessage,
    cm_ExGraveOrder,
    cm_ExGraveMove,
    cm_ExRaiseDead,
    cm_ExCreateAlchemist,
    cm_ExAlchemistOrder,
    cm_ExMasterChange,
    cm_ExEffect,
    cm_ExShots,
    cm_ExSetRoute,
    cm_ExClearRoute}; /* server:0x1002a530, the handler of each message type */
int (*cm_Checks[0x6a])(G17MSG *m) = {
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckMoveGoods,     cm_CheckNothing,     cm_CheckSellObject,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckFieldDeltas, cm_CheckNothing,
    cm_CheckNothing,       cm_CheckSetField,    cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckOwnership,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckApplication,
    cm_CheckOfficeMessage, cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckDarkCorner,
    cm_CheckTableRequest,  cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckCutsceneReady,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing,       cm_CheckNothing,     cm_CheckNothing,
    cm_CheckNothing};      /* server:0x1002a6d8, the check of each type (groups 5..6) */


char *cm_LoadBuf;               /* server:0x101db140, the load buffer ("cm_LoadBuf") */
int cm_LastSyncCount; /* the last sync count (src/cm.c's common); no surviving instruction of server.dll reads it: only net.c's net_Recv, which /OPT:REF removed, refers to it, so LINK drops the common */


/* unlinked: the check of the message types without one, which returns 0; in the server LINK folds it (/OPT:ICF) into cm_ExDecisionValue, server:0x1000e7e0, where the server's cm_Checks entries of the types without a check point */
int cm_CheckNothing(G17MSG *m) { return 0; }

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 21). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (22 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int cm_GoodBldSum(void) {
  return gm_GoodBld[405] + gm_GoodBld[406] + gm_GoodBld[407] + gm_GoodBld[408] + gm_GoodBld[409] +
         gm_GoodBld[410] + gm_GoodBld[411] + gm_GoodBld[412] + gm_GoodBld[413] + gm_GoodBld[414] +
         gm_GoodBld[415] + gm_GoodBld[416] + gm_GoodBld[417] + gm_GoodBld[418] + gm_GoodBld[419] +
         gm_GoodBld[420] + gm_GoodBld[421] + gm_GoodBld[422] + gm_GoodBld[423] + gm_GoodBld[424] +
         gm_GoodBld[425] + gm_GoodBld[426];
}
