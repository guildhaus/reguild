/* amt.c (server.dll) -- the server's trimmed view of src/amt.c: only the functions and data server.dll
   holds of the file, in src/amt.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/amt.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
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

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6030): the office of the character c (the table 0x925120, first 30 records, found by the id +4): copies the record to *office and the record of its kind
   (0x60ed58, 0x18 bytes) to *kind; 1 when found (c exists, +0x166 non-zero) */

int amt_FindOffice(AICHAR *c, AMTKIND *kind, AMTREC *office) {
  int i, r;

  r = 0;
  if (c == 0 || c->id == 0xffff || c->officeKind == 0)
    return 0;
  for (i = 0; i < 30; i++) {
    if (c->netId == amt_Table_tbl[i].owner) {
      r = 1;
      break;
    }
  }
  if (r) {
    *office = amt_Table_tbl[i];
    *kind = amt_Kinds[amt_Table_tbl[i].kind];
  }
  return r;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e60b0): the rate (the float table 0x60ec90, 7 per row) of the office x for the character c (+0x166 his rank, +0x167 the next one): 1 and *out when the
   level of x is within one above the level of +0x167 and above that of +0x166 */

int amt_GetOfficeRate(AICHAR *c, int x, float *out) {
  if (c != 0 && c->id != 0xffff && x != 0 && x < 0x1e && c->officeKind < 0x1e &&
      c->prevOffice < 0x1e) {
    if (amt_Kinds[c->prevOffice].level + 1 >= amt_Kinds[x].level &&
        amt_Kinds[c->officeKind].level < amt_Kinds[x].level) {
      *out = amt_Rates[amt_Kinds[c->officeKind].col * 7 + amt_Kinds[x].col];
      return 1;
    }
  }
  return 0;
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

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6ec0): copies the first office of the kind k to *out; 1 when there is one */

int amt_GetFirstOffice(unsigned int k, AMTREC *out) {
  int i;

  for (i = 0; i < 42; i++) {
    if (amt_Table_tbl[i].kind == k)
      break;
  }
  if (i >= 42)
    return 0;
  *out = amt_Table_tbl[i];
  return 1;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6f10): the column (rank class) of the kind k (0 for k > 39) */

int amt_KindColumn(int k) {
  if (k >= 40)
    return 0;
  return amt_Kinds[k].col;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6f30): copies the office with the index i to *out; 1 when there is one */

int amt_GetOffice(unsigned char i, AMTREC *out) {
  int n;

  for (n = 0; n < 42; n++) {
    if (amt_Table_tbl[n].idx == i)
      break;
  }
  if (n >= 42)
    return 0;
  *out = amt_Table_tbl[n];
  return 1;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6f80): copies the kind record k to *out (the first one for k > 39); 1 when k is valid */

int amt_GetKind(int k, AMTKIND *out) {
  if (k >= 40) {
    *out = amt_Kinds[0];
    return 0;
  }
  *out = amt_Kinds[k];
  return 1;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e6fc0): collects up to max offices of the column col (1 .. 6: the first 30 records, 8: all 42), from the last backwards, into out; returns their number */

int amt_GetColumnOffices(int col, int max, AMTREC *out) {
  int n, i, top;

  if (col == 0)
    return 0;
  if (col <= 6)
    top = 30;
  else {
    if (col == 8)
      top = 42;
    else
      return 0;
  }
  n = 0;
  for (i = top - 1; i >= 0; i--) {
    if (n >= max)
      break;
    if (amt_Kinds[amt_Table_tbl[i].kind].col == col) {
      n++;
      *out = amt_Table_tbl[i];
      out++;
    }
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7040): collects up to max offices of the column col (1 .. 6: the first 30 records, 5: all 42) that have an owner who exists, from the last backwards, into out;
   returns their number */

int amt_GetColumnOfficesOwned(int col, int max, AMTREC *out) {
  int n, i, top;

  if (col == 0)
    return 0;
  if (col <= 6)
    top = 30;
  else {
    if (col == 5)
      top = 42;
    else
      return 0;
  }
  n = 0;
  for (i = top - 1; i >= 0; i--) {
    if (n >= max)
      break;
    if (amt_Kinds[amt_Table_tbl[i].kind].col == col &&
        gm_FindChar(amt_Table_tbl[i].owner) != 0) {
      out[n] = amt_Table_tbl[i];
      n++;
    }
  }
  return n;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e70f0): collects up to max of the column-7 offices (the table records 30 .. 36: the deputies 0x1c / 0x1d, the town mayors 0x1e .. 0x21 and 0x22) into out,
   forward; a record is taken when its kind's column is 7 and, with `all` 0, when it has an owner (-1 = free; the yearly check 0x4e9260 passes all 1). Writes the
   records and returns their number (0 .. max); the scan stops at max */

int amt_GetColumn7Offices(int all, int max, AMTREC *out) {
  int n, i;

  n = 0;
  i = 30;
  do {
    if (n >= max)
      return n;
    if (amt_Kinds[amt_Table_tbl[i].kind].col == 7 &&
        (all != 0 || amt_Table_tbl[i].owner != -1)) {
      n++;
      *out = amt_Table_tbl[i];
      out++;
    }
    i++;
  } while (i < 37);
  return n;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7150): the offices the character c may apply for, best first: the open ones (state 3, fewer than 4 applicants) among the first 30 table records (the offices of the
   guild columns) whose kind has a rate for c (amt_GetOfficeRate); one entry per kind, sorted by level and, at the same level, by rate (an empty place is -100.0 / kind 0 /
   level 0). Writes up to n entries to out (n * 4 bytes of it are cleared first), returns their number capped at n; the callers are the application list 0x4ea8e0 and the
   AI decision 0x497490 (am.c), which applies for a random candidate */

int amt_GetOfficeCandidates(AICHAR *c, int n, AMTCAND *out) {
  int cnt, i, j, k, kind, found, stop;
  float rate;

  cnt = 0;
  if (n <= 0)
    return 0;
  AI_ZERO_AT(out, n * 4);
  for (i = n - 1; i >= 0; i--) {
    out[i].rate = -100.0f;
    out[i].kind = 0;
    out[i].level = 0;
  }
  for (j = 0; j < 30; j++) {
    if (amt_Table_tbl[j].state != 3 || amt_Table_tbl[j].cnt >= 4)
      continue;
    kind = amt_Table_tbl[j].kind;
    if (amt_GetOfficeRate(c, kind, &rate) == 0)
      continue;
    found = 0;
    for (i = n - 1; i >= 0 && !found; i--) {
      if (out[i].kind == kind)
        found = 1;
    }
    if (found)
      continue;
    /* the place: below the last entry of a higher level or of the same level with a better rate */
    stop = 0;
    for (i = n - 1; i >= 0; i--) {
      if (out[i].level < amt_Kinds[kind].level)
        continue;
      if (out[i].level != amt_Kinds[kind].level || !(out[i].rate <= rate)) {
        stop = 1;
        break;
      }
    }
    if (i == -1) {
      i = 0;
      if (out[0].level < amt_Kinds[kind].level ||
          (out[0].level == amt_Kinds[kind].level && out[0].rate <= rate))
        stop = 1;
    }
    if (!stop)
      continue;
    cnt++;
    for (k = n - 1; k > i; k--) {
      out[k].level = out[k - 1].level;
      out[k].rate = out[k - 1].rate;
      out[k].kind = out[k - 1].kind;
    }
    out[i].level = amt_Kinds[amt_Table_tbl[j].kind].level;
    out[i].rate = rate;
    out[i].kind = amt_Table_tbl[j].kind;
  }
  if (cnt >= n)
    return n;
  return cnt;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7320): the same candidate list as amt_GetOfficeCandidates, with the full offices counted: a rated office with 4 applicants is skipped for the list and sets
   *full to 1 (when full is not 0). Returns the number of candidates, capped at n; the town hall window 0x5a0590 uses *full to tell "all offices full" from "no
   office open" */

int amt_GetOfficeCandidatesFull(AICHAR *c, int n, AMTCAND *out, int *full) {
  int cnt, i, j, k, kind, f, found, stop;
  float rate;

  cnt = 0;
  f = 0;
  if (n <= 0)
    return 0;
  AI_ZERO_AT(out, n * 4);
  for (i = n - 1; i >= 0; i--) {
    out[i].rate = -100.0f;
    out[i].kind = 0;
    out[i].level = 0;
  }
  for (j = 0; j < 30; j++) {
    if (amt_Table_tbl[j].state != 3)
      continue;
    kind = amt_Table_tbl[j].kind;
    if (amt_GetOfficeRate(c, kind, &rate) == 0)
      continue;
    if (amt_Table_tbl[j].cnt >= 4) {
      f = 1;
      continue;
    }
    found = 0;
    for (i = n - 1; i >= 0 && !found; i--) {
      if (out[i].kind == kind)
        found = 1;
    }
    if (found)
      continue;
    stop = 0;
    for (i = n - 1; i >= 0; i--) {
      if (out[i].level < amt_Kinds[kind].level)
        continue;
      if (out[i].level != amt_Kinds[kind].level || !(out[i].rate <= rate)) {
        stop = 1;
        break;
      }
    }
    if (i == -1) {
      i = 0;
      if (out[0].level < amt_Kinds[kind].level ||
          (out[0].level == amt_Kinds[kind].level && out[0].rate <= rate))
        stop = 1;
    }
    if (!stop)
      continue;
    cnt++;
    for (k = n - 1; k > i; k--) {
      out[k].level = out[k - 1].level;
      out[k].rate = out[k - 1].rate;
      out[k].kind = out[k - 1].kind;
    }
    out[i].level = amt_Kinds[amt_Table_tbl[j].kind].level;
    out[i].rate = rate;
    out[i].kind = amt_Table_tbl[j].kind;
  }
  if (full != 0)
    *full = f;
  if (cnt >= n)
    return n;
  return cnt;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7510): the character who holds the first office of the kind k (the AI decision 0x490e00 asks for the kind 0x11 holder); 0 when no record has the kind or the
   owner does not exist (gm_FindChar) */

AICHAR *amt_GetOfficeHolder(int k) {
  int i;

  for (i = 0; i < 42; i++)
    if (amt_Table_tbl[i].kind == k)
      return gm_FindChar(amt_Table_tbl[i].owner);
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7550): the character who holds the office the kind k is the deputy of (0x24 -> kind 0x27, the person's office; 0x23 / 0x25 -> kind 0x26, the historical
   event's office); 0 when there is none. The election hmt_Election uses it as the reference object (hmt_Score) of the year's office type */

AICHAR *amt_GetSuperiorOfficeHolder(int k) {
  AMTREC o;

  if (k == 0x24) {
    if (amt_GetFirstOffice(0x27, &o) != 0)
      return gm_FindChar(o.owner);
  } else if (k == 0x25 || k == 0x23) {
    if (amt_GetFirstOffice(0x26, &o) != 0)
      return gm_FindChar(o.owner);
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e75c0): 1 when the character c may take the office of the kind k (1 .. 27): the kind must exist, its column must be the column of c's current office rank
   (+0x166) and the levels must follow the cycle of three - level % 3 of k vs of c's rank, (0 / not 0, 2 / 0, 1 / 2); 0 otherwise. The office-application checks
   (cm.c 0x4dada0 / 0x4dae90) and the candidate scan 0x4e76b0 use it */

int amt_CanTakeOffice(AICHAR *c, int k) {
  AMTKIND a, b;

  if (k != 0 && k <= 0x1b) {
    if (amt_GetKind(k, &a) != 0) {
      if (amt_GetKind(c->officeKind, &b) != 0 && a.col == b.col) {
        if (a.level % 3 == 0 && b.level % 3 != 0)
          return 1;
        if (a.level % 3 == 2 && b.level % 3 == 0)
          return 1;
        if (a.level % 3 == 1 && b.level % 3 == 2)
          return 1;
      }
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e76b0): the applicants for the office of the kind k: the characters (up to n, at most 6 offices looked at) holding an office of the column of the kind k whom
   amt_CanTakeOffice accepts for k, into out[]; returns their number. The AI partner choice (0x4a0240, 0x4a3af0) and the vote dialog (cm.c 0x4dab50) use it */

int amt_GetOfficeApplicants(int k, int n, AICHAR **out) {
  AMTKIND a;
  AMTREC list[6];
  int cnt, m, i;
  AICHAR *c;

  if (amt_GetKind(k, &a) == 0)
    return 0;
  m = n;
  if (n >= 6)
    m = 6;
  m = amt_GetColumnOffices(a.col, m, list);
  if (m == 0)
    return 0;
  if (m >= n)
    m = n;
  cnt = 0;
  for (i = 0; i < m; i++) {
    c = gm_FindChar(list[i].owner);
    if (c != 0 && amt_CanTakeOffice(c, k) != 0)
      out[cnt++] = c;
  }
  return cnt;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7770): the open offices (state 3) of the column of the office kind c holds (+0x166) that c is eligible for by level: a level
   divisible by 3 or one below the level of c's office (none when that level is 1 mod 3), into out[] at most n; the
   scan stops after an office that takes two persons; returns their number. Only reached through the page fill 0x5bfd90
   (the special-amount window), which counts the characters who applied for these offices */

int amt_GetEligibleOffices(AICHAR *c, int n, int *out) {
  AMTKIND a;
  AMTREC list[6];
  int m, i, cnt, want, id, level;

  if (c->officeKind == 0)
    return 0;
  if (amt_GetKind(c->officeKind, &a) == 0)
    return 0;
  m = amt_GetColumnOffices(a.col, 6, list);
  if (m == 0)
    return 0;
  level = a.level;
  if (level % 3 == 1)
    want = 0;
  else
    want = level - 1;
  cnt = 0;
  for (i = 0; i < m && cnt < n; i++) {
    if (list[i].state == 3) {
      id = list[i].kind;
      amt_GetKind(id, &a);
      level = a.level;
      if (level % 3 == 0)
        out[cnt++] = id;
      else if (want == level) {
        out[cnt++] = id;
        if (a.two != 0)
          break;
      }
    }
  }
  return cnt;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e78a0): the highest office kind <= k (at most 0x1b) that is open for applications (state 3) and has at most one
   applicant, so that another one can still apply; 0 when there is none. The two-person event 0x552920 asks it for the office
   whose two new characters it creates and applies for */
int amt_GetOpenOffice(int k) {
  AMTREC o;

  if (k == 0)
    return 0;
  if (k >= 0x1b)
    k = 0x1b;
  else if (k <= 0)
    return k;
  do {
    if (amt_GetFirstOffice(k, &o) != 0 && o.state == 3 && o.cnt <= 1)
      return k;
    k--;
  } while (k > 0);
  return k;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e7c40): the level of the office kind k (0 when the kind has no record); the callers use it as the rank of a character's
   office: the nearest partner 0x4a0240, ai_FillNearRing 0x4a3af0, the election score hmt_Score, f3init.c and poker.c */

int amt_GetKindLevel(int k) {
  AMTKIND a;

  amt_GetKind(k, &a);
  return a.level;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e83b0): the column check of 0x4e8160 (amt_CheckOfficeColumns) for one column: bit 1 (occupied) is set when an office with two candidates has two
   living ones (health +8 > 0, +0x1b1 clear) whose x14 holds an office of the column, or when an application's applicant (appliedOffice +0x166 of the kind
   byte ai_Chars + 2) exists; bit 2 (decided) is set when that applicant is a character of the kinds 6 / 7 with +0x1af clear, or when an office of the
   column is held by one. Returns 1 when the column is decided (the council session 0x4d8e20 runs amt_ElectOffices when it is 0). The tail keeps the
   original's `if ((char)f & 2) return 1;` spelling: VC6 compiles it to movsx / and 2 / shr 1, `(f & 2) != 0` to shr / and (notes/vc6-matching.md) */

int amt_IsColumnDecided(int col) {
  unsigned int f;
  AMTREC list[6];
  int n, j, k;
  AICHAR *a, *b;

  f = 0;
  n = amt_GetColumnOffices(col, 6, list);
  for (j = 0; j < n; j++) {
    if (list[j].state == 2) {
      a = gm_FindChar(list[j].x14);
      b = gm_FindChar(list[j].owner);
      if (a != 0 && a->health > 0 && a->heldRounds == 0 && b != 0 &&
          b->health > 0) {
        for (k = 0; k < n; k++) {
          if (list[k].owner == list[j].x14) {
            f |= 1;
            break;
          }
        }
      }
    } else if (list[j].state == 3 && list[j].cnt > 0) {
      for (k = 0; k < 768; k++) {
        if (ai_Chars[k].appliedOffice == (unsigned char)list[j].kind) {
          f |= 1;
          if ((ai_Chars[k].kind == 6 || ai_Chars[k].kind == 7) &&
              ai_Chars[k].heldRounds == 0) {
            f |= 2;
            break;
          }
        }
      }
    }
  }
  if ((f & 1) != 0) {
    for (j = 0; j < n; j++) {
      a = gm_FindChar(list[j].owner);
      if (a != 0 && (a->kind == 6 || a->kind == 7) && a->heldRounds == 0) {
        f |= 2;
        break;
      }
    }
  }
  if ((signed char)f & 2)
    return 1;
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e8530): 1 when the office r (state 2) of the column col has two valid candidates and its x14 character is in the list of the column */

int amt_HasDeposalVote(int col, AMTREC *r) {
  AMTREC list[6];
  int n, j;
  AICHAR *a, *b;

  if (r->state == 2) {
    n = amt_GetColumnOffices(col, 6, list);
    a = gm_FindChar(r->x14);
    b = gm_FindChar(r->owner);
    if (a != 0 && a->health > 0 && a->heldRounds == 0 && b != 0 &&
        b->health > 0) {
      for (j = 0; j < n; j++) {
        if (list[j].owner == r->x14)
          return 1;
      }
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e86e0): 1 when one of the offices of the column 7 (the records 36 .. 1, at most 7 free ones skipped) has an owner who exists (the special-amount
   menu 0x5c1130 enables its list button with it) */

int amt_HasColumn7Holder(void) {
  int i, n;

  n = 7;
  for (i = 36; i != 0; i--) {
    if (n == 0)
      break;
    if (amt_Kinds[amt_Table_tbl[i].kind].col == 7) {
      if (amt_Table_tbl[i].owner != -1) {
        if (gm_FindChar(amt_Table_tbl[i].owner) != 0)
          return 1;
      } else
        n--;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e94a0): a mayor's (+0x169 = 0x1e .. 0x21) bonus step: -1 when the bit 0x4000000 of +0x1c8 is set, else 1 or -2 by the money +0x194 > 2 */

int amt_MayorBonusStep(AICHAR *c) {
  AICHAR *v = c;

  if (v->secondOffice >= 0x1e && v->secondOffice <= 0x21) {
    if ((v->flags1c8 & 0x4000000) != 0)
      return -1;
    return (((v->money >= 3) - 1) & -3) + 1;
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e94e0): whether the town mayor c (secondOffice 0x1e .. 0x21) may use the second step of the town's guild-house power: the town's
   building (0x17 .. 0x1a by the office) must exist, be unflagged and of a type whose level (+0x247) is 2 or more, and c must have 5+
   money; returns 1 when it may, -1 when the power is used already (bit 0x8000000 of +0x1c8), 0 when the building does not qualify
   (the AI decide callback 0x4a0090, the office window 0x5a0f10 / 0x5a1000). No side effects */

int amt_CanUseMayorPower2(AICHAR *c) {
  AICHAR *cv;
  int v;
  AIBLD *it;

  cv = c;
  if (cv->secondOffice >= 0x1e && cv->secondOffice <= 0x21) {
    switch (cv->secondOffice) {
    case 0x1f:
      v = 0x18;
      break;
    case 0x20:
      v = 0x19;
      break;
    case 0x21:
      v = 0x1a;
      break;
    case 0x1e:
      v = 0x17;
      break;
    default:
      return 0;
    }
    it = gm_BuildQuery(1, 5, v);
    if (it != 0 && (it->flags5a & 1) == 0 && ai_BTypesPtr[it->type].level >= 2) {
      if ((cv->flags1c8 & 0x8000000) != 0)
        return -1;
      return (((cv->money >= 5) - 1) & -3) + 1;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4e95a0): the third step of the same power (a type level of 3+, bit 0x10000000, money 8+); see amt_CanUseMayorPower2 */

int amt_CanUseMayorPower3(AICHAR *c) {
  AICHAR *cv;
  int v;
  AIBLD *it;

  cv = c;
  if (cv->secondOffice >= 0x1e && cv->secondOffice <= 0x21) {
    switch (cv->secondOffice) {
    case 0x1f:
      v = 0x18;
      break;
    case 0x20:
      v = 0x19;
      break;
    case 0x21:
      v = 0x1a;
      break;
    case 0x1e:
      v = 0x17;
      break;
    default:
      return 0;
    }
    it = gm_BuildQuery(1, 5, v);
    if (it != 0 && (it->flags5a & 1) == 0 && ai_BTypesPtr[it->type].level >= 3) {
      if ((cv->flags1c8 & 0x10000000) != 0)
        return -1;
      return (((cv->money >= 8) - 1) & -3) + 1;
    }
  }
  return 0;
}

/* removed by /OPT:REF, reinstated from src/amt.c (the exe's 0x4ea690): saves the office table to the file f: the count 0x2a, then per record idx (1), owner (4), kind (1), cnt (4),
   state (1), x14 (4); 1 when all was written (the original's "amt_fio_SaveAemter") */

int amt_SaveAemter(void *f) {
  int i;
  int count;
  char buf[256];

  count = 0x2a;
  if (f == 0)
    return 0;
  if (vfs_fwrite(&count, sizeof(count), 1, f) == 0)
    return 0;
  sprintf(buf, "amt_fio_SaveAemter(): count is %i", count);
  for (i = 0; i < 42; i++) {
    if (vfs_fwrite(&amt_Table_tbl[i].idx, 1, 1, f) == 0)
      return 0;
    if (vfs_fwrite(&amt_Table_tbl[i].owner, sizeof(amt_Table_tbl[i].owner), 1, f) == 0)
      return 0;
    if (vfs_fwrite(&amt_Table_tbl[i].kind, 1, 1, f) == 0)
      return 0;
    if (vfs_fwrite(&amt_Table_tbl[i].cnt, sizeof(amt_Table_tbl[i].cnt), 1, f) == 0)
      return 0;
    if (vfs_fwrite(&amt_Table_tbl[i].state, 1, 1, f) == 0)
      return 0;
    if (vfs_fwrite(&amt_Table_tbl[i].x14, sizeof(amt_Table_tbl[i].x14), 1, f) == 0)
      return 0;
  }
  return 1;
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
  if (ls_Read(&count, sizeof(count), 1, f) == 0)
    return 0;
  if (count != expect) {
    sprintf(buf, "amt_fio_LoadAemter(): count read is %i, expected %i", count,
            0x2a);
    return 0;
  }
  for (i = 0; i < expect; i++) {
    if (ls_Read(&amt_Table_tbl[i].idx, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].owner, sizeof(amt_Table_tbl[i].owner), 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].kind, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].cnt, sizeof(amt_Table_tbl[i].cnt), 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].state, 1, 1, f) == 0)
      return 0;
    if (ls_Read(&amt_Table_tbl[i].x14, sizeof(amt_Table_tbl[i].x14), 1, f) == 0)
      return 0;
  }
  return 1;
}

extern int gm_GoodBld[732]; /* f3gm's */

/* removed by /OPT:REF: this file's share of the .reloc gap. LINK's .reloc estimate counts 12 bytes per DIR32 relocation of
   every loaded function, the removed included; the image's 0xef34 leaves 474 of them that no surviving or reinstated
   code holds, spread over the files about in proportion to the DIR32 relocations of the exe functions the
   server's copies lack (this file: 19). The count and the place are the /OPT:ICF fit's: keys and places that keep
   the image's fold survivors (tools/icf/minfn.py, icfs anneal). What the code did is unknown: name, body and
   place are ours, the minimum the evidence asks for (19 reads of f3gm's gm_GoodBld, one DIR32 relocation each) */
int amt_GoodBldSum(void) {
  return gm_GoodBld[427] + gm_GoodBld[428] + gm_GoodBld[429] + gm_GoodBld[430] + gm_GoodBld[431] +
         gm_GoodBld[432] + gm_GoodBld[433] + gm_GoodBld[434] + gm_GoodBld[435] + gm_GoodBld[436] +
         gm_GoodBld[437] + gm_GoodBld[438] + gm_GoodBld[439] + gm_GoodBld[440] + gm_GoodBld[441] +
         gm_GoodBld[442] + gm_GoodBld[443] + gm_GoodBld[444] + gm_GoodBld[445];
}
