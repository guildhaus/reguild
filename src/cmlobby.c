/* cmlobby: the functions 0x004cd350..0x004cd9d0 of the original, split from cm
   unit 0x004cd350..0x004cd9d0, named by guess; boundaries in decl/text.dcl */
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
#include "cmlobby.h"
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

int cm_LobbyChatCount = 0; /* 0x6f0cd8, the lines in the ring (at most 15) */
int cm_LobbyChatPos =
    0; /* 0x6f0cdc, the index of the line the chat window reads next (cm_LobbyChatFirst / 0x4cd4c0) */
/* ai_Unk770d8c (0x770d8c): inside ai_Chars[0] (+0x20c), no reader left (data_views.h has no view of it) */
G18LOG cm_LobbyChat[15]; /* 0x935da0 */
int cm_ChatNxtLobby;    /* 0x9363f4 */
CMLOBBYSTATE
cm_LobbyStateFlags; /* 0x936400, the lobby state cm_LobbyState hands out (open, changed, closed): one object of
                      17..32 bytes, LINK's common pad puts it at 0x936400 after cm_LobbyChatNext's end 0x9363f8
                      (tools/exe/commongaps.py); 20 taken */
unsigned int cm_LobbyLst
    [9]; /* 0x936420, the count then the eight player states (0x24 bytes) */
UDPSERVER
cm_GameNet; /* 0x936460, the network game (info.game.players 0x936496, flags 0x9364dc) */
CMLOBBYPLAYER cm_LobbyPlayersArr[8]; /* 0x9364e0, the eight lobby player records */
CMJOIN cm_JoinChar;          /* 0x9367a0, the joined character (main_JoinNetworkGame) */
int cm_LobbyPlayerId;       /* 0x9367d0, this player's lobby id */
int cm_LobbyHelloValue;     /* 0x9367d4, the hello answer's second value */

/* 0x4cd350, a free slot of the eight CMLOBBYPLAYER records of cm_LobbyPlayersArr (id 0), 0: none */

CMLOBBYPLAYER *cm_LobbyFreeRecord() {
  int i = 0;
  CMLOBBYPLAYER *p;

  for (p = cm_LobbyPlayersArr; (int)p < (int)(cm_LobbyPlayersArr + 8); p++) {
    if (p->id == 0)
      return &cm_LobbyPlayersArr[i];
    i++;
  }
  return 0;
}
/* 0x4cd380, the lobby record (CMLOBBYPLAYER) with the id, else a free one (cm_LobbyFreeRecord); 0 for id 0 */

CMLOBBYPLAYER *cm_LobbyRecord(int id) {
  int i;
  CMLOBBYPLAYER *p;

  if (id == 0)
    return 0;
  i = 0;
  for (p = cm_LobbyPlayersArr; (int)p < (int)(cm_LobbyPlayersArr + 8); p++) {
    if (p->id == id)
      return &cm_LobbyPlayersArr[i];
    i++;
  }
  return cm_LobbyFreeRecord();
}
/* 0x4cd3c0, appends the chat line text of the player id sent to the player to (0: everybody) to the lobby chat ring cm_LobbyChat[15]; an unknown sender is named "???????" */

void cm_LobbyAddChat(int id, int to, char *text) {
  CMLOBBYPLAYER *p;

  p = cm_LobbyFindPlayer(id);
  if (p != 0)
    sprintf(cm_LobbyChat[cm_ChatNxtLobby].name, "%s %s", p->firstName,
            p->familyName);
  else
    strcpy(cm_LobbyChat[cm_ChatNxtLobby].name, "???????");
  cm_LobbyChat[cm_ChatNxtLobby].id = id;
  cm_LobbyChat[cm_ChatNxtLobby].to = to;
  strcpy(cm_LobbyChat[cm_ChatNxtLobby].text, text);
  if (++cm_ChatNxtLobby >= 15)
    cm_ChatNxtLobby = 0;
  if (cm_LobbyChatCount < 15)
    cm_LobbyChatCount++;
}
/* 0x4cd480, the first line the lobby chat window reads: sets the read index cm_LobbyChatPos to
   cm_ChatNxtLobby - cm_LobbyChatCount (to cm_ChatNxtLobby + 1 when that is negative) and returns that
   line of the ring cm_LobbyChat; 0 when the ring is empty */

G18LOG *cm_LobbyChatFirst(void) {
  int i;

  if (cm_LobbyChatCount != 0) {
    i = cm_ChatNxtLobby - cm_LobbyChatCount;
    cm_LobbyChatPos = i;
    if (i < 0) {
      i = cm_ChatNxtLobby + 1;
      cm_LobbyChatPos = i;
    }
    return &cm_LobbyChat[i];
  }
  return 0;
}
/* 0x4cd4c0, the next line the lobby chat window reads after cm_LobbyChatFirst: advances the read index
   cm_LobbyChatPos (15 wraps to 0) and returns that line; 0 when the cursor reaches the write index
   cm_ChatNxtLobby */

G18LOG *cm_LobbyChatNextLine(void) {
  int i = cm_LobbyChatPos;

  if (i == cm_ChatNxtLobby)
    return 0;
  i++;
  cm_LobbyChatPos = i;
  if (i == cm_ChatNxtLobby)
    return 0;
  if (i == 15) {
    i = 0;
    cm_LobbyChatPos = 0;
  }
  return &cm_LobbyChat[i];
}
/* 0x4cd500, empties the lobby chat ring: the write index cm_ChatNxtLobby and the line count
   cm_LobbyChatCount go to 0 */

void cm_LobbyClearChat(void) {
  cm_ChatNxtLobby = 0;
  cm_LobbyChatCount = 0;
}
/* 0x4cd510, all players of the list (cm_LobbyLst[1 .. 8]) have state 1 and their number is the one asked for */

int cm_LobbyAllReady(void) {
  unsigned int n;
  int cnt, i;
  CMLOBBYPLAYER *q;

  if (cm_GameNet.flags == 0x3f)
    n = cm_GameNet.info.game.players;
  else
    n = cm_GameNet.info.game.players;
  if (cm_LobbyLst[0] < n)
    return 0;
  cnt = 0;
  for (i = 0; i < 8; i++) {
    if (cm_LobbyLst[1 + i] != 0) {
      q = cm_LobbyFindPlayer(cm_LobbyLst[1 + i]);
      if (q == 0)
        return 0;
      if (q->ready == 1)
        cnt++;
    }
  }
  return cnt == n;
}
/* 0x4cd580, starts the lobby on the server's hello answer: clears the list and the records, marks it open and
   takes this player's lobby id and the hello's second value */

void cm_LobbyStart(int lobbyId, int value) {
  memset(cm_LobbyLst, 0, 0x24);
  memset(cm_LobbyPlayersArr, 0, sizeof(cm_LobbyPlayersArr));
  cm_LobbyStateFlags.open = 1;
  cm_LobbyPlayerId = lobbyId;
  cm_LobbyHelloValue = value;
  cm_LobbyStateFlags.closed = 0;
}
/* 0x4cd5d0, the lobby's player list cm_LobbyLst (the count, then the eight player ids) */

unsigned int *cm_LobbyPlayerList(void) { return cm_LobbyLst; }
/* 0x4cd5e0, the lobby record (CMLOBBYPLAYER) of the player id, else a free one; 0 for id 0 */

CMLOBBYPLAYER *cm_LobbyFindPlayer(int id) { return cm_LobbyRecord(id); }
/* 0x4cd5f0, this player's lobby record (the one of the id cm_LobbyPlayerId) */

CMLOBBYPLAYER *cm_LobbyMyPlayer(void) {
  return cm_LobbyRecord(cm_LobbyPlayerId);
}
/* 0x4cd600, the lobby state: [0] the lobby is open (cm_LobbyStart), [1] a lobby message came in (cm_ExLobby) */

int *cm_LobbyState(void) { return &cm_LobbyStateFlags.open; }
/* 0x4cd610, sends the lobby message 0x5f kind 0 (asks for the player list); returns the send slot (cm_GetSlotState) */

int cm_LobbyRequestList(void) {
  G17MSG m;

  memset(m.data, 0, 0x80);
  m.lobby.kind = 0;
  m.type = 0x5f;
  return cm_QueueSend(&m);
}
/* 0x4cd650, kind 1: this player's ready flag v; returns the send slot */

int cm_LobbySetReady(int v) {
  G17MSG m;
  struct G17LOBBYSTATE s;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  s.id = cm_LobbyPlayerId;
  s.value = v;
  m.lobby.kind = 1;
  m.lobby.state = s;
  return cm_QueueSend(&m);
}
/* 0x4cd6a0, kind 3: this player leaves the lobby; returns the send slot */

int cm_LobbyLeave(void) {
  G17MSG m;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  m.lobby.kind = 3;
  m.lobby.state.id = cm_LobbyPlayerId;
  return cm_QueueSend(&m);
}
/* 0x4cd6e0, kind 6: a chat line (0x3f characters) of this player to the player id to (0: everybody); returns the
   send slot */

int cm_LobbySendChat(int to, char *text) {
  G17MSG m;
  G17LOBBYCHAT t;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  t.from = cm_LobbyPlayerId;
  t.to = to;
  strncpy(t.text, text, 0x3f);
  t.text[0x3f] = 0;
  m.lobby.kind = 6;
  m.lobby.chat = t;
  return cm_QueueSend(&m);
}
/* 0x4cd760, kind 2: this player joins with the record p (its id is set here); returns the send slot */

int cm_LobbyJoin(CMLOBBYPLAYER *p) {
  G17MSG m;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  p->id = cm_LobbyPlayerId;
  m.lobby.kind = 2;
  m.lobby.player = *p;
  return cm_QueueSend(&m);
}
/* 0x4cd7c0, kind 4: this player's changed record p (its id is set here); returns the send slot */

int cm_LobbyUpdatePlayer(CMLOBBYPLAYER *p) {
  G17MSG m;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  p->id = cm_LobbyPlayerId;
  m.lobby.kind = 4;
  m.lobby.player = *p;
  return cm_QueueSend(&m);
}
/* 0x4cd820, kind 5: asks for the lobby record of the player id (lobby_FetchPlayers sends one per listed
   player and waits on the send slot it returns) */

int cm_LobbyRequestPlayer(int id) {
  G17MSG m;

  memset(m.data, 0, 0x80);
  m.type = 0x5f;
  m.lobby.kind = 5;
  m.lobby.player.id = id;
  return cm_QueueSend(&m);
}
/* 0x4cd870, the handler of type 0x5f (also 0x4cce00), the network lobby by m->lobby.kind (0..6): the player list,
   a player's ready flag or record, a player leaving, a chat line; sets cm_LobbyChanged */

int cm_ExLobby(G17MSG *m, G17STAT *s) {
  CMLOBBYPLAYER *p;
  G17LOBBYCHAT t;

  if (s != 0)
    s->state = 2;
  switch (m->lobby.kind) {
  case 0:
    memcpy(cm_LobbyLst, m->lobby.list, sizeof(m->lobby.list));
    break;
  case 1:
    p = cm_LobbyRecord(m->lobby.state.id);
    if (p == 0)
      return -2;
    memcpy(p, &m->lobby.state, sizeof(m->lobby.state));
    break;
  case 2:
    p = cm_LobbyFreeRecord();
    if (p == 0)
      return -1;
    memcpy(p, &m->lobby.player, sizeof(CMLOBBYPLAYER));
    break;
  case 3:
    p = cm_LobbyRecord(m->lobby.state.id);
    if (p == 0)
      return -2;
    if (m->lobby.state.value == 1)
      cm_LobbyStateFlags.closed = 1;
    memset(p, 0, sizeof(CMLOBBYPLAYER));
    break;
  case 4:
    p = cm_LobbyRecord(m->lobby.player.id);
    if (p == 0)
      return -2;
    memcpy(p, &m->lobby.player, sizeof(CMLOBBYPLAYER));
    break;
  case 5:
    p = cm_LobbyRecord(m->lobby.player.id);
    if (p == 0)
      return -2;
    memcpy(p, &m->lobby.player, sizeof(CMLOBBYPLAYER));
    break;
  case 6:
    memcpy(&t, &m->lobby.chat, sizeof(t));
    cm_LobbyAddChat(t.from, t.to, t.text);
    break;
  default:
    return 1;
  }
  if (s != 0)
    s->state = 1;
  cm_LobbyStateFlags.changed = 1;
  return 0;
}
#ifdef DCP_TARGET_tl /* the TL's version of this unit */
extern int gm_GoodBld[732]; /* f3gm's */
/* removed by /OPT:REF, not in the image: one of round 28's minimal functions for the /OPT:ICF survivors
   (notes/tl-layout-deferred.md). LINK sorts every loaded code COMDAT, the removed ones included, by (raw size,
   relocations) and keeps the first copy of each fold group, so what the TL's units lost decides which copies the
   image keeps. What this unit lost there is unknown: name, body and place (after cm_ExLobby, the unit's last
   function) are ours, the minimum that has the fitted key (176, 13):
   30 stores through p, 13 into f3gm's gm_GoodBld (a DIR32 each) */
void icf_cmlobby_1(int *p, int a) {
  p[0] = a;
  p[1] = a;
  p[2] = a;
  p[3] = a;
  p[4] = a;
  p[5] = a;
  p[6] = a;
  p[7] = a;
  p[8] = a;
  p[9] = a;
  p[10] = a;
  p[11] = a;
  p[12] = a;
  p[13] = a;
  p[14] = a;
  p[15] = a;
  p[16] = a;
  p[17] = a;
  p[18] = a;
  p[19] = a;
  p[20] = a;
  p[21] = a;
  p[22] = a;
  p[23] = a;
  p[24] = a;
  p[25] = a;
  p[26] = a;
  p[27] = a;
  p[28] = a;
  p[29] = a;
  gm_GoodBld[0] = a;
  gm_GoodBld[1] = a;
  gm_GoodBld[2] = a;
  gm_GoodBld[3] = a;
  gm_GoodBld[4] = a;
  gm_GoodBld[5] = a;
  gm_GoodBld[6] = a;
  gm_GoodBld[7] = a;
  gm_GoodBld[8] = a;
  gm_GoodBld[9] = a;
  gm_GoodBld[10] = a;
  gm_GoodBld[11] = a;
  gm_GoodBld[12] = a;
}
#endif
