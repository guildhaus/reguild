/* rt_cargo: the functions 0x004bfa40..0x004c01b0 of the original, split from rt
   unit 0x004bfa40..0x004c01b0, named by guess; boundaries in decl/text.dcl */
#include "d2_types.h"
#include "txt_views.h"
#include <stdio.h>
#include <string.h>
#include "rt.h"
#include "rt_cargo.h"
#include "di_input.h"
#include "data_views.h"
#include "d3_types.h"
#include "ahm.h"
#include "cm.h"
#include "f3gm.h"
#include "he.h"
#include "hst.h"
#include "io_text.h"
#include "ls.h"
#include "mem.h"
#include "sv.h"
#include "lc.h"
#include "vfs.h"
#include "ch.h"
#include "d2.h"
#include "d3_sm.h"
#include "gfx.h"
#include "d3_pose.h"
#include "d3.h"

extern int rt_MarkGroup;
extern struct D2SURF *rt_MapSaved;
extern int rt_MarkCount;
extern AIBLD *rt_PickedBuilding;
extern RTPOINT *rt_EditRoute;
extern RTMARK rt_Marks[8];

/* 0x4bfa40, cart c unloads at its current route point (c->unk2d): the goods of the point's unloadSlots slots go from the
   cart into the building's stock (market 0x1c: its stock 0x1db, warehouse 10: 0x500ec0), bought by player pl at
   the building's price when it is not the cart owner's */

void rt_UnloadAtPoint(AIOBJ *c, char pl) {
  RTPOINT *q;
  AIBLD *b;
  char *t;
  AICHAR *o;
  AIOBJ *st;
  AIOBJ *g;
  int *s;
  int k;
  int n;
  int price;
  AIRECIPE ci;
  AIRECIPE bi;

  if (c->route == 0)
    return;
  q = rt_PointAt(c->route, c->routeIdx);
  b = gm_FindBuildingById(q->buildingId);
  if (b == 0)
    return;
  t = (char *)ai_BTypesPtr + b->type * 0x24d;
  if (*t != 10 && *t != 0x1c && !gm_BuildingGoodsList(b, &bi, 0))
    return;
  o = gm_ObjectBuildingOwner(c);
  if (!gm_StallGoodsList(c, &ci))
    return;
  s = q->unloadSlots;
  for (k = 3; k != 0; k--) {
    if (s[0] != 0) {
      if (*t == 10)
        st = gm_FindMarketObject(s[0]);
      else if (*t == 0x1c)
        st = gm_Query(b->objList, 2, 0, ob_IMPORTLAGER, 6);
      else
        st = bi.stall;
      g = gm_Query(ci.stall->list, 1, 0, s[0]);
      if (g != 0) {
        n = s[1];
        if (n >= gm_ListAmount(ci.stall, g))
          n = gm_ListAmount(ci.stall, g);
        n = gm_FreeCapacity(st, s[0], n);
        if (n > 0) {
          price = 0;
          if ((short)b->owner != (short)o->id) {
            if (*t == 10)
              price = (int)(gm_GoodsPrice(g->id, ai_OwnPlayer) * 1.1f);
            else
              price =
                  (int)(gm_GoodsPrice(g->id, ai_OwnPlayer) * b->priceFactor);
          }
          if (gm_CharCurrency(o, pl) >= price * n)
            cm_SendExSellObject(st->objId, ci.stall->objId, s[0], n, pl, price);
        }
      }
    }
    s += 2;
  }
}
/* 0x4bfc60, cart c loads at its current route point: the goods of the point's loadSlots slots go from the building's
   stock (warehouse kind 10: gm_FindMarketObject, market 0x1c: its stock 0x1dc, else gm_BuildingGoodsList's) into the
   cart, as much as the building holds and the cart takes; bought by player pl at the building's price (1.1 times the
   goods price at a warehouse or market) when the building is not the cart owner's, with a news to the owner when pl
   cannot afford it */

void rt_LoadAtPoint(AIOBJ *c, signed char pl) {
  RTPOINT *q;
  AICHAR *o;
  AIBLD *b;
  AIBTYPE *t;
  AIOBJ *st;
  AIOBJ *g;
  int *s;
  int k;
  int n;
  int price;
  AIRECIPE bi = {0};
  char name[0x80];
  AIRECIPE ci = {0};
  char buf[0x400];

  if (c->route == 0)
    return;
  q = rt_PointAt(c->route, c->routeIdx);
  o = gm_ObjectBuildingOwner(c);
  b = gm_FindBuildingById(q->buildingId);
  if (b == 0)
    return;
  t = &ai_BTypesPtr[b->type];
  if (t->kind != gt_MARKTPLATZ && t->kind != gt_KONTOR && !gm_BuildingGoodsList(b, &bi, 0) ||
      !gm_StallGoodsList(c, &ci))
    return;
  s = q->loadSlots;
  for (k = 3; k != 0; k--) {
    if (s[0] != 0) {
      price = 0;
      if (t->kind == gt_MARKTPLATZ)
        st = gm_FindMarketObject(s[0]);
      else if (t->kind == gt_KONTOR)
        st = gm_Query(b->objList, 2, 0, ob_EXPORTLAGER, 6);
      else
        st = bi.stall;
      g = gm_Query(st->list, 1, 0, s[0]);
      if (g != 0) {
        n = s[1];
        if (n >= gm_ListAmount(st, g))
          n = gm_ListAmount(st, g);
        n = gm_FreeCapacity(ci.stall, s[0], n);
        if (b->owner != o->id) {
          if (t->kind == gt_MARKTPLATZ)
            price = (int)(gm_GoodsPrice(g->id, ai_OwnPlayer) * 1.1f);
          else if (t->kind == gt_KONTOR)
            price = (int)(gm_GoodsPrice(g->id, b->playerSlot) * 1.1f);
          else
            price = (int)(gm_GoodsPrice(g->id, ai_OwnPlayer) * b->priceFactor);
        }
        if (n > 0) {
          if (gm_CharCurrency(o, pl) < n * price) {
            io_TownDisplayName(ai_PlayerSlotsArr[pl].name, name);
            txt_Format(buf, TXT_ROUTE_CITY_NO_MONEY, name, TXT_OBJ_KARREN_GROSS_NAME, name, pl);
            he_ShowNews(o->netId, -1, buf, 0, 0x5ef, "");
          }
          cm_SendExSellObject(ci.stall->objId, st->objId, s[0], n, pl, price);
        }
      }
    }
    s += 2;
  }
}
/* 0x4bff40, saves the routes of all carts (0x4ffe90(0, 2, 7, 4, 0x1d)): the number of points, then each point */

int rt_SaveRoutes(void *f) {
  AIOBJ *c;
  RTPOINT *q;
  int n;

  n = 0;
  for (c = gm_Query(0, 2, 7, 4, 0x1d); c != 0; c = gm_QueryNext()) {
    if (c->route != 0)
      n += rt_PointCount(c->route);
  }
  if (vfs_fwrite(&n, sizeof(n), 1, f) <= 0)
    return 0;
  for (c = gm_Query(0, 2, 7, 4, 0x1d); c != 0; c = gm_QueryNext()) {
    if (c->route != 0) {
      for (q = c->route; q != 0; q = q->next) {
        if (vfs_fwrite(&q->cartId, sizeof(q->cartId), 1, f) <= 0)
          return 0;
        if (vfs_fwrite(&q->buildingId, sizeof(q->buildingId), 1, f) <= 0)
          return 0;
        if (vfs_fwrite(q->loadSlots, sizeof(q->loadSlots), 1, f) <= 0)
          return 0;
        if (vfs_fwrite(q->unloadSlots, sizeof(q->unloadSlots), 1, f) <= 0)
          return 0;
      }
    }
  }
  return 1;
}
/* 0x4c0040, "rt_load": reads the route points of a saved game from f (a count, then per point its cartId,
   buildingId, loadSlots, unloadSlots) and rebuilds each cart's route from the consecutive points with its id;
   returns 0 on a read error */

int rt_LoadRoutes(void *f) {
  RTPOINT *buf;
  RTPOINT *r;
  RTPOINT *q;
  AIOBJ *c;
  int i;
  int n;

  if (!ls_Read(&n, sizeof(n), 1, f))
    return 0;
  buf = mem_Alloc(n << 6, "rt_load");
  for (i = 0; i < n; i++) {
    if (!ls_Read(&buf[i].cartId, sizeof(buf[i].cartId), 1, f))
      return 0;
    if (!ls_Read(&buf[i].buildingId, sizeof(buf[i].buildingId), 1, f))
      return 0;
    if (!ls_Read(buf[i].loadSlots, sizeof(buf[i].loadSlots), 1, f))
      return 0;
    if (!ls_Read(buf[i].unloadSlots, sizeof(buf[i].unloadSlots), 1, f))
      return 0;
  }
  for (i = 0; i < n;) {
    r = &buf[i];
    c = gm_FindObjectInst(r->cartId);
    c->route = 0;
    do {
      q = rt_AddPoint(c->route);
      if (c->route == 0)
        c->route = q;
      q->buildingId = r->buildingId;
      q->cartId = r->cartId;
      memcpy(q->loadSlots, r->loadSlots, sizeof(q->loadSlots));
      memcpy(q->unloadSlots, r->unloadSlots, sizeof(q->unloadSlots));
      i++;
      r = i < n ? &buf[i] : 0;
    } while (r != 0 && c->objId == r->cartId);
  }
  mem_Free(buf);
  return 1;
}
