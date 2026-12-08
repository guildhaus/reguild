/* amt.c (server.dll) -- the server's trimmed view of src/amt.c: only the functions and data server.dll
   holds of the file, in src/amt.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/amt.c, which describes the file; the address comments here carry the server's addresses only. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "amt.h"
#include "data_views.h"


#include "ahm.h"
#include "ai.h"
#include "cm.h"
#include "f3gm.h"
#include "gv.h"
#include "he.h"
#include "io_text.h"
#include "txt_views.h"
#include "ls.h"
#include "sv.h"
#include "tr.h"
#include "poker.h"
#include "lc.h"
#include "vfs.h"
#include "ch.h"
#include "d3_interface.h"
#include "err.h"
#include "d3_pose.h"
#pragma pack(push, 1)


#pragma pack(pop)

/* server:0x1000a470, clears the office table (42 records of 0x18 bytes at 0x925120) and numbers them: +0 the index, +4 and +0x14 -1, +8 the kind of the office
   (0 .. 1 the first two, then 2, 3, 4, 4, 5, 6, 7, 7, and i - 2 for the records 10 .. 41); the table loader 0x4ea7a0 calls it first */

void amt_InitTable(void) {
  int i;

  AI_ZERO_AT(offset amt_Table_tbl, 0x3f0);
  for (i = 0; i < 42; i++) {
    amt_Table_tbl[i].idx = i;
    amt_Table_tbl[i].owner = -1;
    amt_Table_tbl[i].x14 = -1;
  }
  amt_Table_tbl[2].kind = 2;
  amt_Table_tbl[0].kind = 1;
  amt_Table_tbl[1].kind = 1;
  amt_Table_tbl[3].kind = 3;
  amt_Table_tbl[4].kind = 4;
  amt_Table_tbl[5].kind = 4;
  amt_Table_tbl[6].kind = 5;
  amt_Table_tbl[7].kind = 6;
  amt_Table_tbl[8].kind = 7;
  amt_Table_tbl[9].kind = 7;
  amt_Table_tbl[10].kind = 8;
  amt_Table_tbl[11].kind = 9;
  amt_Table_tbl[12].kind = 10;
  amt_Table_tbl[13].kind = 11;
  amt_Table_tbl[14].kind = 12;
  amt_Table_tbl[15].kind = 13;
  amt_Table_tbl[16].kind = 14;
  amt_Table_tbl[17].kind = 15;
  amt_Table_tbl[18].kind = 16;
  amt_Table_tbl[19].kind = 17;
  amt_Table_tbl[20].kind = 18;
  amt_Table_tbl[21].kind = 19;
  amt_Table_tbl[22].kind = 20;
  amt_Table_tbl[23].kind = 21;
  amt_Table_tbl[24].kind = 22;
  amt_Table_tbl[25].kind = 23;
  amt_Table_tbl[26].kind = 24;
  amt_Table_tbl[27].kind = 25;
  amt_Table_tbl[28].kind = 26;
  amt_Table_tbl[29].kind = 27;
  amt_Table_tbl[30].kind = 28;
  amt_Table_tbl[31].kind = 29;
  amt_Table_tbl[32].kind = 30;
  amt_Table_tbl[33].kind = 31;
  amt_Table_tbl[34].kind = 32;
  amt_Table_tbl[35].kind = 33;
  amt_Table_tbl[36].kind = 34;
  amt_Table_tbl[37].kind = 35;
  amt_Table_tbl[38].kind = 36;
  amt_Table_tbl[39].kind = 37;
  amt_Table_tbl[40].kind = 38;
  amt_Table_tbl[41].kind = 39;
}


/* server:0x1000a5f0, checks the application m (AMTAPP: +0 the character, +4 the first office, +5 the second or 0xff, +6 the kind): the character exists
   and has not applied yet, the office m.o1 (and m.o2, when not 0xff) is one of the first 30 records, open (owner -1, state 3, fewer than 4
   applicants) and of that kind; 1 when it may be executed (amt_AcceptApplication) */

int amt_CheckApplication(AMTAPP *m) {
  AICHAR *c;
  AMTREC *p;
  int i, j;

  c = gm_FindChar(m->id);
  if (c != 0 && c->appliedOffice == 0) {
    i = 0;
    p = amt_Table_tbl;
    do {
      if (p->idx == m->o1)
        break;
      p++;
      i++;
      if ((intptr_t)p >= (intptr_t)&amt_Table_tbl[30])
        return 0;
    } while (1);
    if (i >= 30)
      return 0;
    if (amt_Table_tbl[i].owner != -1)
      return 0;
    if (amt_Table_tbl[i].state != 3)
      return 0;
    if (amt_Table_tbl[i].cnt >= 4)
      return 0;
    if (m->kind != amt_Table_tbl[i].kind)
      return 0;
    if (m->o2 != 0xff) {
      j = 0;
      p = amt_Table_tbl;
      do {
        if (p->idx == m->o2)
          break;
        p++;
        j++;
        if ((intptr_t)p >= (intptr_t)&amt_Table_tbl[30])
          return 0;
      } while (1);
      if (j >= 30)
        return 0;
      if (amt_Table_tbl[i].kind != amt_Table_tbl[j].kind)
        return 0;
      if (amt_Table_tbl[j].owner != -1)
        return 0;
      if (amt_Table_tbl[j].state != 3)
        return 0;
      if (amt_Table_tbl[j].cnt >= 4)
        return 0;
    }
    return 1;
  }
  return 0;
}
/* server:0x1000a6c0, executes the application m (AMTAPP, see amt_CheckApplication): the character takes the kind in its +0x168 and the office
   (the two offices of a two-person kind) counts one applicant more; 0 when the character is unknown / 0xffff / has already applied, the
   office record or its kind record contradicts the message (kind id, two-person flag) or an office is not open */

int amt_AcceptApplication(AMTAPP *m) {
  AICHAR *c;
  AMTKIND k;
  int i, j;
  unsigned char kind;

  c = gm_FindChar(m->id);
  if (c != 0 && c->id != 0xffff && c->appliedOffice == 0) {
    for (i = 0; i < 30; i++) {
      if (amt_Table_tbl[i].idx == m->o1)
        break;
    }
    if (i >= 30)
      return 0;
    kind = m->kind;
    if (kind != amt_Table_tbl[i].kind)
      return 0;
    if (m->o2 != 0xff) {
      for (j = 0; j < 30; j++) {
        if (amt_Table_tbl[j].idx == m->o2)
          break;
      }
      if (j >= 30)
        return 0;
      if (amt_Table_tbl[i].kind != amt_Table_tbl[j].kind)
        return 0;
      k = amt_Kinds[amt_Table_tbl[i].kind];
      if (k.id != m->kind)
        return 0;
      if (k.two == 0)
        return 0;
      if (amt_Table_tbl[i].owner != -1)
        return 0;
      if (amt_Table_tbl[i].state != 3)
        return 0;
      if (amt_Table_tbl[i].cnt >= 4)
        return 0;
      if (amt_Table_tbl[j].owner != -1)
        return 0;
      if (amt_Table_tbl[j].cnt >= 4)
        return 0;
      c->appliedOffice = kind;
      amt_Table_tbl[i].cnt++;
      amt_Table_tbl[j].cnt++;
      return 1;
    }
    if (amt_Table_tbl[i].owner != -1)
      return 0;
    if (amt_Table_tbl[i].state != 3)
      return 0;
    if (amt_Table_tbl[i].cnt >= 4)
      return 0;
    c->appliedOffice = kind;
    amt_Table_tbl[i].cnt++;
    return 1;
  }
  return 0;
}


/* server:0x1000a870, checks the office message m (AMTMSG: +0 the office, +1 / +7 two character ids or -1, +6 the code): with a code (not 0xff) the
   office is one of the 42 records, in the state 1 and without a second candidate (+0x14), and both characters exist; 1 when it may be
   executed (amt_ExecuteOfficeMessage) */

int amt_CheckOfficeMessage(AMTMSG *m) {
  AMTREC *q;
  int i;

  if (m->code != 0xff) {
    i = 0;
    q = amt_Table_tbl;
    do {
      if (q->idx == m->office)
        break;
      q++;
      i++;
      if ((intptr_t)q >= (intptr_t)&amt_Table_tbl[42])
        return 0;
    } while (1);
    if (i >= 42)
      return 0;
    if (amt_Table_tbl[i].state != 1)
      return 0;
    if (amt_Table_tbl[i].x14 != -1)
      return 0;
    if (m->second != -1) {
      if (gm_FindChar(m->second) == 0)
        return 0;
    }
    if (m->owner != -1) {
      if (gm_FindChar(m->owner) == 0)
        return 0;
    }
  }
  return 1;
}
/* server:0x1000a900, executes the office message p (AMTMSG: +0 the office, +1 the new owner or -1, +5 the new state, +7 the second
   character; message 0x45, the only caller is cm.c's handler of the type 0x45): the old owner loses the rank / the status
   bit of the office, the new owner takes it (officeKind +0x166, prevOffice +0x167, secondOffice +0x169, status bits
   +0x1cc), the applicants' counts are settled; 0 when a character does not exist
   ai_ShowOfficeNews (the text 0x20bb with the x14 character's id to the new owner, event 0x5fd, only for a player
   character kind 6/7): its name is a reasoned guess from this call (see its address comment). */

int amt_ExecuteOfficeMessage(AMTMSG *p) {
  int i, j, owner;
  AICHAR *c, *o, *x;
  unsigned int m, f;
  unsigned char k;
  AMTREC *q;

  owner = -1;
  x = 0;
  if (p->second != -1) {
    x = gm_FindChar(p->second);
    if (x == 0)
      return 0;
  }
  c = 0;
  if (p->owner != -1) {
    c = gm_FindChar(p->owner);
    if (c == 0)
      return 0;
    owner = c->netId;
  }
  i = 0;
  q = amt_Table_tbl;
  do {
    if (q->idx == p->office)
      break;
    q++;
    i++;
    if ((intptr_t)q >= (intptr_t)&amt_Table_tbl[42])
      return 0;
  } while (1);
  if (i >= 42)
    return 0;
  o = gm_FindChar(amt_Table_tbl[i].owner);
  if (o != 0 && o->netId != p->owner) {
    if (o->officeKind == amt_Table_tbl[i].kind)
      o->officeKind = 0;
    else if (o->secondOffice == amt_Table_tbl[i].kind)
      o->secondOffice = 0;
    else {
      if (amt_Table_tbl[i].kind == 0x23)
        f = o->flags1cc & 0xfffffdff;
      else if (amt_Table_tbl[i].kind == 0x24)
        f = o->flags1cc & 0xfffffbff;
      else if (amt_Table_tbl[i].kind == 0x25)
        f = o->flags1cc & 0xfffff7ff;
      else
        goto next;
      o->flags1cc = f;
    }
  }
next:
  if (c == 0)
    goto done;
  k = amt_Table_tbl[i].kind;
  if (k <= 0x1b) {
    if (c->officeKind != 0) {
      for (j = 0; j < 30; j++) {
        if (amt_Table_tbl[j].owner == owner) {
          amt_Table_tbl[j].owner = -1;
          amt_Table_tbl[j].x14 = -1;
          amt_Table_tbl[j].state = 4;
          amt_Table_tbl[j].cnt = 0;
          break;
        }
      }
    }
    if (amt_Kinds[amt_Table_tbl[i].kind].level >= amt_Kinds[c->officeKind].level)
      c->prevOffice = amt_Table_tbl[i].kind;
    c->officeKind = amt_Table_tbl[i].kind;
    if (c->appliedOffice == c->officeKind)
      c->appliedOffice = 0;
    if (amt_Table_tbl[i].kind == 0x0f)
      c->flags1cc |= 0x40;
    else if (amt_Table_tbl[i].kind == 0x15)
      c->flags1cc |= 0x80;
    else if (amt_Table_tbl[i].kind == 0x1b)
      c->flags1cc |= 0x100;
    if (amt_Kinds[amt_Table_tbl[i].kind].two != 0) {
      for (j = 0; j < 30; j++) {
        if (amt_Table_tbl[j].kind == amt_Table_tbl[i].kind && j != i) {
          if (amt_Table_tbl[j].state == 3 && amt_Table_tbl[j].cnt != 0) {
            amt_Table_tbl[j].cnt--;
            if (amt_Table_tbl[j].cnt == 0)
              amt_Table_tbl[j].state = 4;
          }
          break;
        }
      }
    }
  } else if (k >= 0x1c && k <= 0x22) {
    if (c->secondOffice != 0) {
      for (j = 30; j < 37; j++) {
        if (amt_Table_tbl[j].kind == c->secondOffice &&
            amt_Table_tbl[j].owner == c->netId)
          amt_Table_tbl[j].owner = -1;
      }
    }
    c->secondOffice = amt_Table_tbl[i].kind;
  } else {
    m = 0;
    c->flags1cc &= 0xfffff1ff;
    if (amt_Table_tbl[i].kind == 0x23) {
      c->flags1cc |= 0x200;
      m = 0x4000;
    } else if (amt_Table_tbl[i].kind == 0x24) {
      c->flags1cc |= 0x400;
      m = 0x8000;
    } else if (amt_Table_tbl[i].kind == 0x25) {
      c->flags1cc |= 0x800;
      m = 0x10000;
    }
    for (j = 0; j < 768; j++) /* the 0x300 character records */
      ai_Chars[j].flags1cc &= ~m;
  }
done:
  amt_Table_tbl[i].owner = owner;
  amt_Table_tbl[i].x14 = p->second;
  amt_Table_tbl[i].state = p->state;
  if (p->state == 3)
    amt_Table_tbl[i].cnt = 0;
  return 1;
}
/* server:0x1000ac40, the office of the kind 0x26 (the historical event's office) gets the owner id */

void amt_SetEventOwner(int id) {
  int i;

  i = 41;
  do {
    if (amt_Table_tbl[i].kind == 0x26) {
      amt_Table_tbl[i].owner = id;
      return;
    }
    i--;
  } while (i != 0);
}
/* server:0x1000ac70, the same for the kind 0x27 (the person's office) */

void amt_SetPersonOwner(int id) {
  int i;

  i = 41;
  do {
    if (amt_Table_tbl[i].kind == 0x27) {
      amt_Table_tbl[i].owner = id;
      return;
    }
    i--;
  } while (i != 0);
}


/* server:0x1000aca0, executes the swap message m (AMTTRADE: +0 the requester, +4 the first / +5 the second office index, +6 the
   price; message 0x5c, the only caller is cm.c's handler of the type 0x5c): the owners of the two offices exchange their
   office kinds and the office owners, the price is taken off the requester's money (+0x194); 0 when anything is missing */

int amt_ExecuteSwapMessage(AMTTRADE *m) {
  AICHAR *c, *o1, *o2;
  AMTREC *p, *p1, *p2;
  int i, j, t;

  c = gm_FindChar(m->id);
  if (c == 0)
    return 0;
  if (c->money < m->v)
    return 0;
  i = 0;
  p = amt_Table_tbl;
  do {
    if (p->idx == m->a)
      break;
    p++;
    i++;
    if ((intptr_t)p >= (intptr_t)&amt_Table_tbl[30])
      return 0;
  } while (1);
  p1 = &amt_Table_tbl[i];
  if (p1 == 0)
    return 0;
  o1 = gm_FindChar(p1->owner);
  if (o1 == 0)
    return 0;
  j = 0;
  p = amt_Table_tbl;
  do {
    if (p->idx == m->b)
      break;
    p++;
    j++;
    if ((intptr_t)p >= (intptr_t)&amt_Table_tbl[30])
      return 0;
  } while (1);
  p2 = &amt_Table_tbl[j];
  if (p2 == 0)
    return 0;
  o2 = gm_FindChar(p2->owner);
  if (o2 == 0)
    return 0;
  o1->officeKind = p2->kind;
  o2->officeKind = p1->kind;
  t = p1->owner;
  p1->owner = p2->owner;
  p2->owner = t;
  c->money -= m->v;
  return 1;
}
/* server:0x1000adb0, takes the character c out of the offices (owner or second character of any of the 42: the owner's office
   becomes free (state 3, or 4 after the 12th hour of the game clock), a second office returns to state 1), takes back its
   application (the applicant counts of its kind) and clears its ranks (officeKind / secondOffice / appliedOffice);
   1 when it held an office or an application */

int amt_ClearOffices(AICHAR *c) {
  int r, i;

  r = 0;
  for (i = 0; i < 42; i++) {
    if (amt_Table_tbl[i].owner == c->netId) {
      amt_Table_tbl[i].x14 = -1;
      amt_Table_tbl[i].owner = -1;
      amt_Table_tbl[i].cnt = 0;
      amt_Table_tbl[i].state = (ai_Time_rec.hour > 11) + 3;
      r |= 1;
    } else if (amt_Table_tbl[i].x14 == c->netId) {
      amt_Table_tbl[i].x14 = -1;
      amt_Table_tbl[i].state = 1;
    }
  }
  if (c->appliedOffice != 0) {
    for (i = 0; i < 42; i++) {
      if (amt_Table_tbl[i].kind == c->appliedOffice && amt_Table_tbl[i].cnt > 0) {
        amt_Table_tbl[i].cnt--;
        r |= 1;
      }
    }
  }
  c->officeKind = 0;
  c->secondOffice = 0;
  c->appliedOffice = 0;
  return r;
}
/* server:0x1000ae50, amt_ClearOffices without the result: the owner's office is released only when `all` is set (the second
   office always returns to state 1), the application is always taken back, the ranks (officeKind / secondOffice) are
   cleared only when `all` is set */

void amt_ClearOfficesIfAll(AICHAR *c, int all) {
  int i;

  for (i = 0; i < 42; i++) {
    if (amt_Table_tbl[i].owner == c->netId && all != 0) {
      amt_Table_tbl[i].x14 = -1;
      amt_Table_tbl[i].owner = -1;
      amt_Table_tbl[i].cnt = 0;
      amt_Table_tbl[i].state = (ai_Time_rec.hour > 11) + 3;
    } else if (amt_Table_tbl[i].x14 == c->netId) {
      amt_Table_tbl[i].x14 = -1;
      amt_Table_tbl[i].state = 1;
    }
  }
  if (c->appliedOffice != 0) {
    for (i = 0; i < 42; i++) {
      if (amt_Table_tbl[i].kind == c->appliedOffice && amt_Table_tbl[i].cnt > 0)
        amt_Table_tbl[i].cnt--;
    }
  }
  c->appliedOffice = 0;
  if (all != 0) {
    c->officeKind = 0;
    c->secondOffice = 0;
  }
}


float amt_Rates[] = {
    1.0f,   -2.5f, -2.5f,  -2.5f, -5.0f,  -5.0f,  -10.0f, 1.0f,   0.0f,
    -2.5f,  -5.0f, -2.5f,  -7.0f, -10.0f, 1.0f,   -2.5f,  0.0f,   -2.5f,
    -5.0f,  -5.0f, -10.0f, 1.0f,  -5.0f,  -2.5f,  0.0f,   -7.5f,  -2.5f,
    -10.0f, 1.0f,  1.0f,   1.0f,  1.0f,   0.0f,   -5.0f,  -10.0f, 1.0f,
    1.0f,   1.0f,  1.0f,   -5.0f, 0.0f,   -10.0f, 1.0f,   1.0f,   1.0f,
    1.0f,   1.0f,  1.0f,   0.0f,  0.0f}; /* server:0x10027e30, 7 floats per row */
AMTKIND amt_Kinds[40] = {{0, 0, 0, "", 0, 0, 5.0f},
                         {1, 1, 1, "", 500, 1, 5.0f},
                         {2, 1, 2, "", 700, 0, 5.0f},
                         {3, 1, 3, "", 1000, 0, 5.0f},
                         {4, 2, 1, "", 500, 1, 5.0f},
                         {5, 2, 2, "", 700, 0, 5.0f},
                         {6, 2, 3, "", 1000, 0, 5.0f},
                         {7, 3, 1, "", 500, 1, 5.0f},
                         {8, 3, 2, "", 700, 0, 5.0f},
                         {9, 3, 3, "", 1000, 0, 5.0f},
                         {10, 4, 4, "", 2000, 0, 5.0f},
                         {11, 4, 4, "", 2000, 0, 5.0f},
                         {12, 4, 4, "", 2000, 0, 5.0f},
                         {13, 4, 5, "", 2500, 0, 5.0f},
                         {14, 4, 5, "", 2500, 0, 5.0f},
                         {15, 4, 6, "", 3000, 0, 5.0f},
                         {16, 5, 4, "", 2000, 0, 6.0f},
                         {17, 5, 4, "", 2000, 0, 6.0f},
                         {18, 5, 4, "", 2000, 0, 6.0f},
                         {19, 5, 5, "", 2500, 0, 6.0f},
                         {20, 5, 5, "", 2500, 0, 8.0f},
                         {21, 5, 6, "", 3000, 0, 8.0f},
                         {22, 6, 7, "", 5000, 0, 7.0f},
                         {23, 6, 7, "", 5000, 0, 7.0f},
                         {24, 6, 7, "", 5000, 0, 10.0f},
                         {25, 6, 8, "", 7000, 0, 7.0f},
                         {26, 6, 8, "", 7000, 0, 12.0f},
                         {27, 6, 9, "", 10000, 0, 7.0f},
                         {28, 7, 4, "", 3000, 0, 5.0f},
                         {29, 7, 4, "", 3000, 0, 5.0f},
                         {30, 7, 4, "", 3000, 0, 5.0f},
                         {31, 7, 4, "", 3000, 0, 5.0f},
                         {32, 7, 4, "", 3000, 0, 5.0f},
                         {33, 7, 4, "", 3000, 0, 5.0f},
                         {34, 7, 4, "", 3000, 0, 8.0f},
                         {35, 8, 10, "", 20000, 0, 5.0f},
                         {36, 8, 10, "", 20000, 0, 5.0f},
                         {37, 8, 11, "", 30000, 0, 5.0f},
                         {38, 8, 12, "", 50000, 0, 5.0f},
                         {39, 8, 12, "", 50000, 0, 5.0f}}; /* server:0x10027ef8 */
/* amt's named constants: the image's .rdata holds them (0x10024368 .. 0x100246a8, the exe's bytes) before amt's
   literals; no surviving instruction of server.dll reads them (amt_Rating is not in the DLL) */
const AMTRATEROW amt_TabA[15] = {
    {11, {0.0f, -3.0f, -5.0f, -3.0f, -8.0f, -8.0f, -12.0f, 0.0f, -15.0f}},
    {12, {0.0f, -3.0f, -5.0f, -3.0f, -8.0f, -8.0f, -12.0f, 0.0f, -15.0f}},
    {13, {0.0f, -3.0f, -3.0f, -3.0f, -5.0f, -10.0f, -10.0f, 0.0f, -15.0f}},
    {14, {0.0f, -5.0f, -5.0f, -5.0f, -8.0f, -12.0f, -12.0f, 0.0f, -15.0f}},
    {1, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
    {2, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
    {3, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
    {15, {0.0f, 5.0f, 5.0f, 5.0f, 5.0f, 3.0f, 0.0f, 0.0f, -15.0f}},
    {7, {0.0f, 3.0f, 3.0f, -5.0f, -8.0f, 10.0f, 0.0f, 0.0f, -15.0f}},
    {4, {0.0f, 3.0f, 5.0f, 5.0f, 0.0f, -5.0f, -5.0f, 0.0f, -15.0f}},
    {8, {0.0f, 5.0f, -5.0f, 5.0f, 5.0f, -5.0f, -5.0f, 0.0f, -15.0f}},
    {6, {0.0f, 5.0f, 0.0f, -5.0f, 0.0f, -12.0f, -5.0f, 0.0f, -15.0f}},
    {5, {0.0f, 5.0f, 0.0f, 0.0f, 0.0f, -10.0f, -5.0f, 0.0f, -15.0f}},
    {9, {0.0f, 5.0f, 5.0f, 5.0f, 0.0f, -10.0f, -10.0f, 0.0f, -15.0f}},
    {10,
     {0.0f, 5.0f, 10.0f, 5.0f, 5.0f, 5.0f, 5.0f, 0.0f,
      -15.0f}}}; /* server:0x10024368, the 15 rows of amt_Rating's rank columns by job title group */
const int amt_TabARows =
    15; /* server:0x100245c0, the row count; no reader (the loops count to 15 themselves) */
const AMTRATEROW amt_TabB[5] = {
    {35, {-15.0f, -10.0f, -10.0f, -10.0f, 0.0f, -5.0f, 0.0f, 0.0f, 0.0f}},
    {36, {-15.0f, -10.0f, -10.0f, -10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
    {37, {-15.0f, -10.0f, -10.0f, -10.0f, -5.0f, -5.0f, 0.0f, 0.0f, 0.0f}},
    {39, {-20.0f, -15.0f, -15.0f, -15.0f, -10.0f, -5.0f, -5.0f, 0.0f, 0.0f}},
    {38,
     {-20.0f, -15.0f, -15.0f, -15.0f, -5.0f, -10.0f, -5.0f, 0.0f,
      0.0f}}}; /* server:0x100245c8, the 5 rows of amt_Rating's status keys 0x23 .. 0x27 */
const int amt_TabBRows =
    5; /* server:0x10024690, the row count; no reader (the loops count to 5 themselves) */
const float amt_Pay[5] = {1.10000002f, 1.04999995f, 1.0f, 0.949999988f,
                          0.899999976f}; /* server:0x10024694 */


AMTREC amt_Table_tbl[42]; /* server:0x101db180 */


/* server:0x1000aef0, reads the office table from the file f (amt_InitTable first); the saves up to the version 0x10050 hold 0x25
   records, later ones 0x2a ("amt_fio_LoadAemter(): count read is %i, expected %i" when the count does not fit); 1 when
   all was read */

int amt_LoadAemter(void *f, int version) {
  unsigned int expect, i, count;
  char buf[256];

  expect = (((version < 0x10051) - 1) & 5) + 0x25;
  amt_InitTable();
  if (f == 0)
    return 0;
  if (ls_Read(&count, 4, 1, f) == 0)
    return 0;
  if (count != expect) {
    sprintf(buf, "amt_fio_LoadAemter(): count read is %i, expected %i", count,
            0x2a);
    return 0;
  }
  for (i = 0; i < expect; i++) {
    if (ls_Read(&amt_Table_tbl[i].idx, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].owner, 4, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].kind, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].cnt, 4, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].state, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].x14, 4, 1, f) == 0)
      return 0;
  }
  return 1;
}


