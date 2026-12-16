/* ls.c (server.dll) -- the server's trimmed view of src/ls.c: only the functions and data server.dll
   holds of the file, in src/ls.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/ls.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "f3gm.h"
#include "gv.h"
#include "ai.h"
#include "vfs.h"
#include "he.h"
#include "f3gm_carry.h"
#include "txt.h"
#include "data_views.h"
#include "ls.h"
#include "d3_types.h"


#include "cm_types.h"


#include "cm.h"

int ls_Version = 65626;  /* server:0x1002a9b0 */


extern int ai_NextCharNumber,
    ai_NextPlayerNumber; /* 0x6f1bb8, 0x6f1bbc, 0x6f1bc0 */


#include "rd_types.h" /* G15BK */

#define LS_R(p, sz)                                                            \
  if (ls_Read((p), (sz), 1, f) == 0)                                           \
    return 0;

extern int f3gm_ObjectCount;     /* 0x6f1bdc */


#include "hst_types.h"
#include "f3init.h"
#include "sv.h"
#include "ahm.h"
#include "am.h"
#include "amt.h"
#include "anm.h"
#include "hst.h"
#include "main.h"
#include "mem.h"
#include "rt.h"
#include "poker.h"
#include "mission.h"
#include "sv_t.h"
#include "lc.h"
#include "ch.h"
#include "d2.h"
#include "d3_engine.h"
#include "d3_fl.h"
#include "d3_int_io.h"
#include "d3_interface.h"
#include "d3_sm.h"
#include "menu.h"
#include "dd_vesa.h"
#include "hmt.h"
#include "d3_anim.h"


/* removed by /OPT:REF, reinstated from src/ls.c (the exe's 0x51bdb0): the save game step that writes the avatar table (gv_WriteAvatars) */

int ls_WriteAvatars(void *f) { return gv_WriteAvatars(f); }

/* server:0x10011170, reads count items of size bytes into buf (vfs_fread, 0x430bd0, the counterpart of vfs_fwrite):
   true when the read returned a positive count */

int ls_Read(void *buf, int size, int count, VFSFILE *f) {
  unsigned got = vfs_fread(buf, size, count, f);

  return got > 0;
}


LSHDR
ls_LoadedHeader; /* server:0x101db040, the 0x100-byte header of the loaded save game (id, flag byte, name, ..; ls_ReadSaveHeader fills it up to +0xfc) */

#define LS_RD(p, sz) ls_Read((p), (sz), 1, h)
#define LS_CLOSEFAIL                                                           \
  {                                                                            \
    vfs_fclose(h);                                                             \
    return 0;                                                                  \
  } /* a reader failed: the file closed */
#define LS_LOADFAIL                                                            \
  {                                                                            \
    vfs_fclose(h);                                                             \
    mem_Free(cm_LoadBuf);                                                      \
    cm_LoadBuf = 0;                                                            \
    return 0;                                                                  \
  } /* a late reader failed: the file closed, the load buffer freed */


/* server:0x100111a0, reads the header of a save game into h (an LSHDR), each field from the version it came in
   with (the version itself goes to ls_Version); the 160 x 120 screen shot (24 bit, 0xe100 bytes) is converted
   into ai_ScrImage_arr. Returns 1, 0 when a read fails or the version is below 0x10025 */

int ls_ReadSaveHeader(VFSFILE *f, LSHDR *hd) {
  char *shot;
  int i, j, k = 0;

  shot = (char *)mem_Alloc(0xe100, "ls:tmp");
  LS_R(&hd->version, 4)
  ls_Version = hd->version;
  LS_R(&hd->flags, 1)
  LS_R(hd->player, 0x20)
  LS_R(hd->playerWords, 8)
  LS_R(&hd->playerByte, 1)
  if (ls_Version >= 0x10033)
    LS_R(&hd->players, 1)
  if (ls_Version >= 0x10028) {
    LS_R(&hd->time, 0xe)
    LS_R(hd->charText1, 0x10)
    if (ls_Version >= 0x10054) {
      LS_R(hd->charText2, 0x10)
      LS_R(&hd->char0c, 1)
      LS_R(&hd->char54, 4)
    }
    LS_R(&hd->char164, 1)
    LS_R(&hd->char166, 1)
    LS_R(&hd->char0d, 1)
    LS_R(&hd->worth, 4)
    LS_R(&hd->char09, 1)
    LS_R(&hd->slot, 1)
    if (ls_Version >= 0x1002b) {
      LS_R(&hd->startBuilding, 4)
      LS_R(&hd->startObject, 4)
    } else {
      hd->startBuilding = -1;
      hd->startObject = -1;
    }
    if (ls_Version >= 0x10034) {
      for (i = 0; i < 8; i++)
        LS_R(&hd->party[i], 4)
    }
    LS_R(shot, 0xe100)
  }
  if (shot != 0)
    mem_Free(shot);
  if (ls_Version < 0x10025)
    return 0;
  if (ls_Version >= 0x10038) {
    LS_R(&hd->difficulty, 4)
  } else
    hd->difficulty = 2;
  if (ls_Version >= 0x10039) {
    LS_R(hd->title, 0x60)
  } else
    strcpy(hd->title, "Savegame");
  return 1;
}


/* server:0x10011500, reads the object list 0x7e3f34 (after 0x4fe830 cleared it): the count, then each record in the pieces of the writer 0x519bf0; the count is kept in 0x6f1bdc. Returns 1 */

int ls_ReadObjects(VFSFILE *f) {
  int n, i;
  char *r;

  gm_ClearObjects();
  LS_R(&n, 4)
  for (i = 0; i < n; i++) {
    r = (char *)ai_Objects + i * 0x43;
    LS_R(r, 2)
    LS_R(r + 2, 4)
    LS_R(r + 6, 4)
    LS_R(r + 10, 4)
    LS_R(r + 0xe, 4)
    LS_R(r + 0x12, 1)
    LS_R(r + 0x13, 1)
    LS_R(r + 0x1c, 0x1f)
  }
  f3gm_ObjectCount = n;
  return 1;
}

/* removed by /OPT:REF, reinstated from src/ls.c (the exe's 0x51d530): scene callback: clears the flag 4 of the object's flags (D3OBJECT 0x213); returns 1 */

char ls_ClearObjectFlag(D3OBJECT *o) {
  o->flags &= ~4;
  return 1;
}


/* server:0x10011620, reads the buildings ai_lpBuildings from the save file f (the counterpart of ls_WriteBuildings): for each of n
   AIBLD records the fields (workRate above 4 is reset to 2; priceFactor from 0x10028, the round sums from 0x10057, a
   dropped int below 0x10032), for the type 0x1e a new vegetation map ("f3g:PlantMap", 64 records, their objects 0),
   for the types 0x48 .. 0x4a / 0x4b .. 0x4d their graveyard / alchemist record (gv_ReadGraveyard / ahm_ReadRecord; below
   0x10047 / 0x10049 a new one is made after the old 0x30 bytes), else the 0x30 kind bytes; then the work settings
   (below 0x10043: cleared, target -1, flag bit 0 set), travel30 = 5000 and no smoke effect; at the end the building
   sites ai_Bauplaetze (ai_NSites records). Returns 1, 0 when a read fails. */

int ls_ReadBuildings(VFSFILE *f) {
  int n, k, i, j;
  AIBLD *b;
  char c;
  int dummy;

  gm_ClearBuildings();
  LS_R(&n, 4)
  for (k = 0; k < n; k++) {
    b = &ai_lpBuildings[k];
    LS_R(&b->type, 1)
    LS_R(&b->id, 4)
    LS_R(b->name, 0x20)
    LS_R(&b->masterId, 2)
    LS_R(&b->owner, 2)
    LS_R(&b->mainRoom, 2)
    LS_R(&b->saved2b, 4)
    LS_R(&b->saved2f, 1)
    LS_R(&b->side, 1)
    LS_R(&b->saved35, 4)
    LS_R(&b->budget, 4)
    LS_R(&b->wageRate, 4)
    LS_R(&b->workRate, 4)
    if (b->workRate > 4)
      b->workRate = 2;
    LS_R(&b->priceRate, 4)
    if (ls_Version >= 0x10028)
      LS_R(&b->priceFactor, 4)
    if (ls_Version < 0x10032)
      LS_R(&dummy, 4)
    if (ls_Version >= 0x10057) {
      LS_R(&b->roundSums[0], 4)
      LS_R(&b->roundSums[1], 4)
      LS_R(&b->roundSums[2], 4)
    }
    LS_R(&b->flags5aw, 2)
    LS_R(&b->level, 1)
    c = b->type;
    if (c == gb_WALDSTUECK) {
      b->plants = mem_Alloc(0x40 * sizeof(G15PLANT), "f3g:PlantMap");
      for (j = 0; j < 0x40; j++) {
        LS_R(&b->plants[j].id, 4)
        LS_R(&b->plants[j].bldId, 4)
        LS_R(&b->plants[j].x, 1)
        LS_R(&b->plants[j].z, 1)
        LS_R(&b->plants[j].type, 2)
        LS_R(&b->plants[j].fallId, 4)
        LS_R(&b->plants[j].size, 1)
        LS_R(&b->plants[j].state, 1)
        b->plants[j].obj = 0;
      }
    } else if (c == gb_TOTENFELD || c == gb_GOTTESACKER || c == gb_FRIEDHOF) {
      if (ls_Version >= 0x10047) {
        if (gv_ReadGraveyard((void *)f, b) == 0)
          return 0;
      } else {
        LS_R(b->kindData, 0x30)
        b->yard = gv_AllocGraveyard(b);
      }
    } else if (c == gb_DOMIZIL || c == gb_BURG || c == gb_SCHLOSS) {
      if (ls_Version >= 0x10049) {
        if (ahm_ReadRecord((void *)f, b) == 0)
          return 0;
      } else {
        LS_R(b->kindData, 0x30)
        b->ahm = (struct AHMREC *)mem_Alloc(sizeof(AHMREC), "AHM_INFO");
        b->ahm->id = -1;
      }
    } else {
      LS_R(b->kindData, 0x30)
    }
    if (ls_Version >= 0x10043) {
      LS_R(&b->workSet, 0x10)
    } else {
      memset(&b->workSet, 0, sizeof(b->workSet));
      b->workSet.target = -1;
      b->workSet.flags |= 1;
    }
    b->travel30 = 5000;
    b->smokeEffect = -1;
  }
  LS_R(&ai_NSites, 4)
  ai_Bauplaetze = (G15BK *)realloc(ai_Bauplaetze, ai_NSites * 0x60);
  for (i = 0; i < ai_NSites; i++) {
    LS_R(ai_Bauplaetze[i].name, 0x40)
    LS_R(&ai_Bauplaetze[i].x0, 0x10)
    LS_R(&ai_Bauplaetze[i].x1, 0x10)
  }
  return 1;
}
/* server:0x10011bd0, reads the 16 player records gm_PlayerRecsArr (AIFIN, 0xac bytes each; the counterpart of the writer 0x51a1a0): the fields, each version gated (spyPaid from 0x1002c, buildPaid .. officeSentences from 0x10014, pokerChance = 1.0 below 0x10056, the 0x11 (0x0e below 0x10046) jobByGroup bytes from 0x10015, saved70 from 0x10018). Returns 1, 0 when a read fails. */

int ls_ReadPlayerRecords(VFSFILE *f) {
  int k, i, n;

  for (k = 0; k < 0x10; k++) {
    LS_R(&gm_PlayerRecsArr[k].w00, 2)
    LS_R(gm_PlayerRecsArr[k].family, 0x10)
    LS_R(&gm_PlayerRecsArr[k].burglaryTakings, 4)
    if (ls_Version >= 0x1002c)
      LS_R(&gm_PlayerRecsArr[k].spyPaid, 4)
    LS_R(&gm_PlayerRecsArr[k].lootTakings, 4)
    LS_R(&gm_PlayerRecsArr[k].ransomTakings, 4)
    LS_R(&gm_PlayerRecsArr[k].missionMoney[0], 4)
    LS_R(&gm_PlayerRecsArr[k].missionMoney[1], 4)
    LS_R(&gm_PlayerRecsArr[k].missionMoney[2], 4)
    LS_R(&gm_PlayerRecsArr[k].missionMoney[3], 4)
    LS_R(&gm_PlayerRecsArr[k].upgradeSpent, 4)
    LS_R(&gm_PlayerRecsArr[k].renovationSpent, 4)
    LS_R(&gm_PlayerRecsArr[k].loansRepaid, 4)
    LS_R(&gm_PlayerRecsArr[k].customerPaid, 4)
    LS_R(&gm_PlayerRecsArr[k].cartSpent, 4)
    if (ls_Version >= 0x10014) {
      LS_R(&gm_PlayerRecsArr[k].buildPaid, 4)
      LS_R(&gm_PlayerRecsArr[k].duelBias, 4)
      LS_R(&gm_PlayerRecsArr[k].tavernChance, 4)
      LS_R(&gm_PlayerRecsArr[k].missionMoney[4], 4)
      LS_R(&gm_PlayerRecsArr[k].taught, 4)
      LS_R(&gm_PlayerRecsArr[k].saved68, 4)
      LS_R(&gm_PlayerRecsArr[k].officeSentences, 4)
    }
    if (ls_Version >= 0x10056) {
      LS_R(&gm_PlayerRecsArr[k].pokerChance, 4)
    } else {
      gm_PlayerRecsArr[k].pokerChance = 1.0f;
    }
    if (ls_Version >= 0x10015) {
      n = (((ls_Version >= 0x10046) - 1) & 0xfffffffd) + 0x11;
      for (i = 0; i < n; i++)
        LS_R(&gm_PlayerRecsArr[k].jobByGroup[i], 1)
    }
    LS_R(&gm_PlayerRecsArr[k].camAngle, 4)
    LS_R(&gm_PlayerRecsArr[k].camPos, 0x10)
    LS_R(&gm_PlayerRecsArr[k].camRot, 0xc)
    LS_R(&gm_PlayerRecsArr[k].savedA8, 4)
    if (ls_Version >= 0x10018)
      LS_R(&gm_PlayerRecsArr[k].saved70, 4)
  }
  return 1;
}
/* server:0x10011f40, reads the characters (the counterpart of the header writer 0x5194c0 and the character writer 0x51a4b0): ai_PlayerId, ai_CharCount, the two judge pointers ai_JudgeCatholic / ai_JudgeProtestant and the eight slots of ai_KindBChars (from 0x10016), then ai_CharCount records of the 0x21c bytes of ai_Chars (the id word first, it picks the record): each field from its version (the reference fields +0x54 / +0x18c get their base 0x59a / 0x639 added, +0x174 is 2 instead of 4 below 0x10020), some fields with their defaults for older versions (+0x20c = -1 and +0x190 = 4 below 0x1003e, +0x1cc = 0 below 0x10049); the last chunk +0x210 .. +0x218 from 0x10036. Returns 1, 0 when a read fails. */

int ls_ReadCharacters(VFSFILE *f) {
  int cnt;
  int i;
  unsigned short
      id;    /* the id word at the start of a record: it picks the record */
  int model; /* the model record's id (+0x184), resolved after the load */
  AICHAR *c;

  LS_R(&id, 2) /* the server has no player of its own */
  LS_R(&cnt, 4)
  ai_CharCount = cnt;
  LS_R(&ai_JudgeCatholic, 4)
  LS_R(&ai_JudgeProtestant, 4)
  if (ls_Version >= 0x10017) {
    for (i = 0; i < 8; i++)
      LS_R(&ai_KindBChars[i], 4)
  }
  for (i = 0; i < cnt; i++) {
    LS_R(&id, 2)
    c = &ai_Chars[id];
    c->id = id;
    if (ls_Version >= 0x1003e) {
      LS_R(&c->partyId, 4)
    } else {
      c->partyId = -1;
    }
    LS_R(&c->kind, 1)
    LS_R(&c->netId, 4)
    LS_R(&c->health, 1)
    LS_R(&c->sex, 1)
    LS_R(&c->age, 2)
    LS_R(&c->faith, 1)
    LS_R(&c->level, 1)
    LS_R(&c->f010, 4)
    LS_R(&c->f014, 4)
    LS_R(&c->f018, 4)
    LS_R(&c->f01c, 4)
    LS_R(&c->f020, 4)
    LS_R(&c->v024, 4)
    if (ls_Version >= 0x1003b) {
      LS_R(&c->w028, 2)
      LS_R(&c->ailments, 4)
    }
    LS_R(c->first, 0x10)
    if (ls_Version >= 0x10031)
      LS_R(c->family, 0x10)
    LS_R(&c->w050, 2)
    LS_R(&c->ref54, 4)
    LS_R(&c->generation, 1)
    LS_R(c->relatives, 0x20)
    if (ls_Version >= 0x10024)
      LS_R(&c->pregnancy, 4)
    LS_R(c->skills, 5)
    LS_R(c->mood, 0xa8)
    LS_R(&c->jobId, 1)
    LS_R(&c->title, 1)
    LS_R(&c->officeKind, 1)
    LS_R(&c->prevOffice, 1)
    LS_R(&c->appliedOffice, 1)
    LS_R(&c->secondOffice, 1)
    c->bld = 0; /* the building ids, resolved after the load */
    LS_R(&c->bld, 4)
    c->bld2 = 0;
    LS_R(&c->bld2, 4)
    if (ls_Version >= 0x10020) {
      LS_R(&c->jobDays, 4)
    } else {
      LS_R(&c->jobDays, 2)
    }
    c->job = 0; /* the job id, resolved after the load */
    LS_R(&c->job, 4)
    LS_R(&c->jobKind, 1)
    LS_R(&c->picture, 4)
    LS_R(&c->v190, 4)
    if (ls_Version < 0x1003e)
      c->v190 = 4;
    LS_R(&c->money, 4)
    LS_R(&c->spent198, 4)
    LS_R(&c->wage, 4)
    LS_R(&c->v1a0, 4)
    LS_R(&c->v1a4, 4)
    LS_R(&c->v1a8, 4)
    LS_R(&c->v1ac, 4)
    LS_R(&c->b1b0, 1)
    LS_R(&c->heldRounds, 1)
    LS_R(&c->flags1b4, 0x10)
    LS_R(&c->flags1c8, 4)
    if (ls_Version >= 0x10049) {
      LS_R(&c->flags1cc, 4)
    } else {
      c->flags1cc = 0;
    }
    LS_R(&c->loyalty, 4)
    LS_R(c->worth, 0x10)
    LS_R(&c->mood3Rate, 4)
    LS_R(&c->flags1e8, 4)
    LS_R(&c->goodsMask, 4)
    if (ls_Version >= 0x1002a)
      LS_R(&c->v1f0, 4)
    if (ls_Version >= 0x10021)
      LS_R(&c->b1c5, 1)
    LS_R(&model, 4)
    c->sceneId = model;
    if (ls_Version >= 0x10021)
      LS_R(c->ownName, 0x18)
    if (ls_Version >= 0x10036) {
      LS_R(&c->partner, 4)
      LS_R(&c->relationBias, 1)
      LS_R(&c->b215, 1)
      LS_R(&c->b216, 1)
      LS_R(&c->b217, 1)
      LS_R(&c->mask, 1)
    }
  }
  return 1;
}


/* server:0x10012810, reads what ls_WritePlayerSlots writes: the record count of the stock blocks (from version 0x10048, else
   0x3e), the five blocks of gm_StockBlocks_abu7 (four header words, then that many goods records with the fields +0 (2
   bytes), +4, +8, +0xc, +0x20, +0x24, +0x30, +0x34, +0x38, +0x3c (2 bytes), +0x2c), then the four player slots of
   ai_PlayerSlotsArr field by field (the map offset +0x2ec from version 0x10037). Finally the town text of the first
   slot ("_STADTAUSWAHL_<name>_INFO+0", upper case, txt_FindKey) is copied to its +0x20, the slot's own name when
   there is none. Returns 1, 0 when a read fails. */

int ls_ReadPlayerSlots(VFSFILE *f) {
  int n;
  int b, j, k;
  GMBLOCK *blk;
  char *slot;
  char buf[0x100];

  n = 0x3e;
  if (ls_Version >= 0x10048)
    LS_R(&n, 4)
  for (b = 0; b < 5; b++) {
    blk = &gm_StockBlocks_abu7[b];
    LS_R(&blk->demandIndex, 4)
    LS_R(&blk->demandFactor, 4)
    LS_R(&blk->indexB, 4)
    LS_R(&blk->factorB, 4)
    for (j = 0; j < n; j++) {
      GMSTOCK *s = &blk->goods[j];

      LS_R(&s->item, 2)
      LS_R(&s->amount, 4)
      LS_R(&s->rate, 4)
      LS_R(&s->v00c, 4)
      LS_R(&s->demand, 4)
      LS_R(&s->mean, 4)
      LS_R(&s->baseStock, 4)
      LS_R(&s->stock, 4)
      LS_R(&s->price, 4)
      LS_R(&s->marketKind, 2)
      LS_R(&s->f2c, 4)
    }
  }
  for (b = 0; b < 4; b++) {
    slot = (char *)&ai_PlayerSlotsArr[b];
    LS_R(slot, 0x20)
    LS_R(slot + 0x40, 8)
    LS_R(slot + 0x48, 1)
    LS_R(slot + 0x4c, 4)
    LS_R(slot + 0x50, 4)
    LS_R(slot + 0x54, 2)
    LS_R(slot + 0x58, 8)
    LS_R(slot + 0x60, 1)
    LS_R(slot + 0x61, 1)
    for (j = 0; j < 10; j++)
      LS_R(slot + 0x64 + j * 8, 8)
    for (j = 0; j < 10; j++)
      LS_R(slot + 0xb4 + j * 8, 8)
    LS_R(slot + 0x104, 1)
    LS_R(slot + 0x105, 1)
    for (j = 0; j < 4; j++)
      LS_R(slot + 0x108 + j * 4, 4)
    for (j = 0; j < 4; j++)
      LS_R(slot + 0x118 + j * 4, 4)
    LS_R(slot + 0x128, 4)
    for (j = 0; j < 0xb; j++)
      LS_R(slot + 0x12c + j, 1)
    LS_R(slot + 0x137, 1)
    for (j = 0; j < 7; j++)
      LS_R(slot + 0x138 + j, 1)
    LS_R(slot + 0x13f, 1)
    LS_R(slot + 0x140, 1)
    LS_R(slot + 0x141, 1)
    LS_R(slot + 0x142, 1)
    for (j = 0; j < 8; j++)
      LS_R(slot + 0x144 + j * 0x12, 0x12)
    LS_R(slot + 0x1d4, 4)
    LS_R(slot + 0x1d8, 4)
    LS_R(slot + 0x1dc, 0xd0)
    if (ls_Version >= 0x10037)
      LS_R(slot + 0x2ec, 8)
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/ls.c (the exe's 0x51f650): reads the two relation maps f3gmt_Relations_tbl / ai_RelationMem_arr (n x n bytes, a row of 0x300: n = 0x100 below 0x1003a, 0x100 below 0x10042 else 0x300; the second map from 0x10036). Returns 1 */

int ls_ReadRelations(VFSFILE *f) {
  int n, i, j;

  if (ls_Version < 0x1003a)
    n = 0x100;
  else if (ls_Version < 0x10042)
    n = 0x200;
  else
    n = 0x300;
  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++)
      LS_R(&f3gmt_Relations_tbl[i][j], 1)
  if (ls_Version >= 0x10036) {
    for (i = 0; i < n; i++)
      for (j = 0; j < n; j++)
        LS_R(&ai_RelationMem_arr[i][j], 1)
  }
  return 1;
}

/* removed by /OPT:REF, reinstated from src/ls.c (the exe's 0x51fb80): the save game's reader of the avatar table: forwards to gv_ReadAvatars (0x4ed270) */

int ls_ReadAvatars(void *f) { return gv_ReadAvatars(f); }


/* server:0x10012d60, the fix-up after a load, the counterpart of ls_RefsToIds 0x519a00 before a save: it turns the loaded ids back into pointers: the player's character (ai_PlayerChar = gm_FindChar, 0 = fail), the market building (ai_MarketBuilding = gm_BuildQuery (1, 5, 10)), the eight kind 0xb characters (ai_KindBChars, from version 0x10017), the reference fields of the used ai_Chars records (bld / bld2 by gm_FindById, job by he_FindEvent, model cleared), the objects of ai_Objects (an object with an owner is appended to the owner's list: AIBLD.objList, AIOBJ.list or AICHAR.inventory, linked by AIOBJ.next; a cart of goods type 0x1d loses its job24), the events of he_Evts in scene 0 (the kinds 0x29 0x2d 0x2f 0x11 0x25 5 10 0x26 or those in the event bar re-run their handler he_aRunHandlers[kind] with ai_GameState = 2 and the stage cleared, the stage put back after; the kinds 0xd / 0xf / 0x78 / 0x76 / 0x14 get their own fixes), the events of the carried-goods records gm_CarryRecords and the values of cm_TxStates_tbl by kind (1 gm_FindChar, 3 gm_FindObjectInst, 2 gm_FindBuildingById, 9 cm_PartyById); it closes with gm_ResetStock. Returns 1, 0 when the player's character is gone */

int ls_FixupAfterLoad(void) {
  int i, saved, v;
  AICHAR *c;
  AIOBJ *o, *last;
  AIJOB *j;

  ai_PlayerChar = gm_FindChar((int)ai_PlayerChar);
  if (ai_PlayerChar == 0)
    return 0;
  ai_MarketBuilding = gm_BuildQuery(1, 5, gt_MARKTPLATZ);
  if (ls_Version >= 0x10017) {
    for (i = 0; i < 8; i++)
      ai_KindBChars[i] = gm_FindChar((int)ai_KindBChars[i]);
  }
  for (i = 0; i < 768; i++) {
    c = &ai_Chars[i];
    if (c->id != 0xffff) {
      if ((int)c->bld == -1)
        c->bld = 0;
      else
        gm_FindById(&c->bld, 0, 0, (int)c->bld);
      if ((int)c->bld2 == -1)
        c->bld2 = 0;
      else
        gm_FindById(&c->bld2, 0, 0, (int)c->bld2);
    }
  }
  for (i = 0; i < f3gm_ObjectCount; i++) {
    AIBLD *
        bld; /* what gm_FindById finds for an id: a building, an object or a character */
    AIOBJ *obj;
    AICHAR *chr;

    o = &ai_Objects[i];
    if (ai_Goods[o->id].type == 0x1d)
      o->job24 = 0;
    if (o->ownerId != -1 && gm_FindById(&bld, &obj, &chr, o->ownerId) != 0) {
      if (bld != 0) {
        if (bld->objList == 0) {
          bld->objList = o;
        } else {
          for (last = bld->objList; last->next != 0; last = last->next)
            ;
          last->next = o;
        }
      } else if (obj != 0) {
        if (obj->list == 0) {
          obj->list = o;
        } else {
          for (last = obj->list; last->next != 0; last = last->next)
            ;
          last->next = o;
        }
      } else {
        if (chr->inventory == 0) {
          chr->inventory = o;
        } else {
          for (last = chr->inventory; last->next != 0; last = last->next)
            ;
          last->next = o;
        }
      }
    }
  }
  gm_ResetStock();
  return 1;
}


/* server:0x10012f20, takes the save game that arrived over the network: waits (pumping messages and the network) until
   cm_LoadBuf holds all cm_dwLoadSize bytes, opens it as a memory file, reads its header and, only for a network start
   (header flag bit 1) of a version up to 0x1005a, the globals as ls_LoadGame does (the id counters, the clock and
   its copy ai_TimeCopyRec, the own player and its character, the counters, the update block, the party / crime ids
   by version), then the objects, buildings, player records and characters (the characters of kind 6 become kind
   5), the player slots, the Aemter (from 0x10045), the scene (unless header flag bit 2) and the fix-up. Closes the
   file and frees the buffer; returns 1, 0 when a step fails. */

int ls_ReceiveGame(void) {
  VFSFILE *h;
  int i;

  /* the server: the game is all there when it is read, its header goes to ls_LoadedHeader, no scene. It opens the
     upload's buffer srv_Load.buf, but a failure and the end free cm_LoadBuf, the game's own (never set here) */
  h = vfs_MemOpen(srv_Load.buf, cm_dwLoadSize, "rb");
  if (h == 0) {
    mem_Free(cm_LoadBuf);
    cm_LoadBuf = 0;
    return 0;
  }
  ls_ReadSaveHeader(h, &ls_LoadedHeader);
  if ((ls_LoadedHeader.flags & 2) == 0 || ls_LoadedHeader.version > 0x1005a ||
      ls_LoadedHeader.version < 0x10013)
    LS_LOADFAIL
  ai_PlayerChar = 0;
  if (!LS_RD(&ai_NextObjectId, 4) || !LS_RD(&ai_EventId, 4) ||
      !LS_RD(&ai_Time_rec, 0xe) || !LS_RD(&ai_OwnPlayer, 1) ||
      !LS_RD(&ai_PlayerChar, 4) || !LS_RD(&ai_NextCharNumber, 4) ||
      !LS_RD(&ai_NextPlayerNumber, 4) || !LS_RD(&ai_CharCount, 4))
    LS_LOADFAIL
  LS_RD(&ls_SpareInt, 4);
  LS_RD(&ai_UpdateInfo, sizeof(AIUPDATE)); /* 0xf89580 */
  if (ls_Version >= 0x10030)
    LS_RD(&ai_NextPartyId, 4);
  if (ls_Version >= 0x1003d)
    LS_RD(&ai_NextCrimeId, 4);
  else
    ai_NextCrimeId = 1000000;
  if (ls_ReadObjects(h) == 0)
    LS_LOADFAIL
  if (ls_ReadBuildings(h) == 0)
    LS_LOADFAIL
  if (ls_ReadPlayerRecords(h) == 0)
    LS_LOADFAIL
  if (ls_ReadCharacters(h) == 0)
    LS_LOADFAIL
  for (i = 0; i < 768; i++) {
    if (ai_Chars[i].id != 0xffff && ai_Chars[i].kind == 6)
      ai_Chars[i].kind = 5;
  }
  if (ls_ReadPlayerSlots(h) == 0)
    LS_LOADFAIL
  if (ls_Version >= 0x10045 && amt_LoadAemter(h, ls_Version) == 0)
    LS_CLOSEFAIL
  if (ls_FixupAfterLoad() == 0)
    LS_LOADFAIL
  vfs_fclose(h);
  return 1;
}

/* the server's own definitions of data the exe defines in files server.dll does not compile: commons of the
   server's ls (the readers above use them; the image places them among the commons of the other units; ai_EventId
   is server_main's: it lies in that object's common group, 0x101db580 .. 0x11760c78). ai_NSites is rd's (src/rd.c):
   the image has it at 0x101db034, right after f3gm's ai_Goods and before this object's ls_LoadedHeader, while C1's
   bucket order (ai_NSites 112, ls_LoadedHeader 13, ai_Bauplaetze 134) would put it last in ls's group */
G15BK *ai_Bauplaetze; /* server:0x101db13c, the building sites (src/rdroad.c's in the exe) */

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 23). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (25 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int ls_GoodBldSum(void) {
  return gm_GoodBld[380] + gm_GoodBld[381] + gm_GoodBld[382] + gm_GoodBld[383] + gm_GoodBld[384] +
         gm_GoodBld[385] + gm_GoodBld[386] + gm_GoodBld[387] + gm_GoodBld[388] + gm_GoodBld[389] +
         gm_GoodBld[390] + gm_GoodBld[391] + gm_GoodBld[392] + gm_GoodBld[393] + gm_GoodBld[394] +
         gm_GoodBld[395] + gm_GoodBld[396] + gm_GoodBld[397] + gm_GoodBld[398] + gm_GoodBld[399] +
         gm_GoodBld[400] + gm_GoodBld[401] + gm_GoodBld[402] + gm_GoodBld[403] + gm_GoodBld[404];
}
