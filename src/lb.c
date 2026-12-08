/* lb.c -- original file name unknown.
   server.dll's side of the network lobby (message 0x5f, cm.c's G17LOBBYMSG; the client's side is cmlobby.c's
   cm_ExLobby): srv_Main passes a lobby message of a connection to lb_ExLobbyServerCommand, which answers it by its
   kind (0..6) and relays it to the connections in the lobby. A message the server rejects goes back to its sender
   as type 2. Extent in server.dll: 0x10013220..0x100139a0, after ls's save game loader; GildeGold.exe has none of it.
   Functions are kept in their original order. Names are ours, the lb_ prefix after the tags
   "lb_ExPlayerHasJoined" and "lb_ExLobbyServerCommand".
   boundaries in decl/text.dcl */
#include <stdio.h>
#include <string.h>
#include "server_main.h"

/* server:0x10013220, kind 0: the list of the connections in the lobby (the count, then their ids) goes back to c;
   rejected once the game started or before c joined (SRV_GAME / SRV_NEW) */
int lb_ExPlayerList(SRVCLIENT *c, G17MSG *m) {
  unsigned int list[9];
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  memset(list, 0, sizeof(list));
  list[0] = 0;
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      list[1 + list[0]++] = srv_Clients[i].id;
  memcpy(m->lobby.list, list, sizeof(list));
  return srv_PushSend(c, m) == -1 ? -1 : 0;
}
/* server:0x100132c0, kind 1: c's ready flag (0 / 1, its own id only) into its lobby record and SRV_JOINED, relayed
   to the lobby */
int lb_ExPlayerReady(SRVCLIENT *c, G17MSG *m) {
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  if (c->id != m->lobby.state.id) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  if ((unsigned int)m->lobby.state.value > 1) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  c->player.ready = m->lobby.state.value;
  if (c->player.ready)
    c->flags |= SRV_JOINED;
  else
    c->flags &= ~SRV_JOINED;
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      if (srv_PushSend(&srv_Clients[i], m) == -1)
        return -1;
  return 0;
}
/* server:0x10013370, kind 2: c (new, SRV_NEW) joins with the record of m: refused and closed when srv_MaxPlayers
   are in the lobby already; a coat of arms another lobby connection has gets the first index of a free connection
   slot; the record becomes c's, c is no longer new, the message goes to the lobby. The sprintf lines are debug
   output nothing prints */
int lb_ExPlayerHasJoined(SRVCLIENT *c, G17MSG *m) {
  int used[8];
  char buf[0x100];
  CMLOBBYPLAYER *p;
  int n, i;

  if (c->flags & SRV_GAME) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  if (!(c->flags & SRV_NEW)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  n = 0;
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY) && !(srv_Clients[i].flags & SRV_NEW))
      n++;
  if (n >= srv_MaxPlayers) {
    m->type = 2;
    if (srv_PushSend(c, m) == -1)
      return -1;
    srv_Close(c);
    return 0;
  }
  p = &m->lobby.player;
  p->ready = 0;
  for (i = 0; i < 8; i++) {
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY) && &srv_Clients[i] != c &&
        srv_Clients[i].player.coat == p->coat) {
      used[0] = 0;
      used[1] = 0;
      used[2] = 0;
      used[3] = 0;
      used[4] = 0;
      used[5] = 0;
      used[6] = 0;
      used[7] = 0;
      for (i = 0; i < 8; i++)
        if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY) && &srv_Clients[i] != c &&
            srv_Clients[i].player.coat >= 0 && srv_Clients[i].player.coat < 8)
          used[i] = 1;
      for (i = 0; i < 8; i++)
        if (used[i] == 0) {
          p->coat = i;
          break;
        }
      break;
    }
  }
  sprintf(buf, "lb_ExPlayerHasJoined: before <<memcpy>>: %i", c->flags);
  memcpy(&c->player, p, sizeof(CMLOBBYPLAYER));
  sprintf(buf, "lb_ExPlayerHasJoined: after <<memcpy>>: %i", c->flags);
  c->flags &= ~SRV_NEW;
  sprintf(buf, "lb_ExPlayerHasJoined: before <<srv_PutConnSCommand>>: %i", c->flags);
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      if (srv_PushSend(&srv_Clients[i], m) == -1)
        return -1;
  sprintf(buf, "lb_ExPlayerHasJoined: status on exit: %i", c->flags);
  return 0;
}
/* server:0x100135b0, kind 3: c leaves the lobby (SRV_CLOSING | SRV_NEW); the message, with c's id and 1 when c is
   the host (the lobby closes), goes to the lobby */
int lb_ExPlayerHasLeft(SRVCLIENT *c, G17MSG *m) {
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  c->flags |= SRV_CLOSING | SRV_NEW;
  m->lobby.state.id = c->id;
  if (c->flags & SRV_HOST)
    m->lobby.state.value = 1;
  else
    m->lobby.state.value = 0;
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      if (srv_PushSend(&srv_Clients[i], m) == -1)
        return -1;
  return 0;
}
/* server:0x10013640, kind 4: c's changed record (its own id only; a coat of arms another lobby connection has
   stays c's old one, the ready flag stays c's) becomes c's and goes to the lobby */
int lb_ExPlayerChanged(SRVCLIENT *c, G17MSG *m) {
  CMLOBBYPLAYER *p;
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  p = &m->lobby.player;
  if (c->id != p->id) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY) && &srv_Clients[i] != c &&
        srv_Clients[i].player.coat == p->coat) {
      p->coat = c->player.coat;
      break;
    }
  p->ready = c->player.ready;
  memcpy(&c->player, p, sizeof(CMLOBBYPLAYER));
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      if (srv_PushSend(&srv_Clients[i], m) == -1)
        return -1;
  return 0;
}
/* server:0x10013720, kind 5: the lobby record of the connection with the id of m goes back to c (type 2 when no
   connection has it) */
int lb_ExPlayerRequest(SRVCLIENT *c, G17MSG *m) {
  CMLOBBYPLAYER *p;
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  p = &m->lobby.player;
  for (i = 0; i < 8; i++)
    if (srv_Clients[i].id == p->id) {
      memcpy(p, &srv_Clients[i].player, sizeof(CMLOBBYPLAYER));
      return srv_PushSend(c, m) == -1 ? -1 : 0;
    }
  m->type = 2;
  return srv_PushSend(c, m) == -1 ? -1 : 0;
}
/* server:0x100137a0, kind 6: a chat line to the connection of the id chat.to (and back to c when that is another
   one; type 2 to c when no connection has the id), to the whole lobby for 0 */
int lb_ExChat(SRVCLIENT *c, G17MSG *m) {
  int i;

  if (c->flags & (SRV_NEW | SRV_GAME)) {
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  if (m->lobby.chat.to != 0) {
    for (i = 0; i < 8; i++)
      if (srv_Clients[i].id == m->lobby.chat.to) {
        if (srv_PushSend(&srv_Clients[i], m) == -1)
          return -1;
        if (srv_Clients[i].id != c->id)
          if (srv_PushSend(c, m) == -1)
            return -1;
        return 0;
      }
    m->type = 2;
    return srv_PushSend(c, m) == -1 ? -1 : 0;
  }
  for (i = 0; i < 8; i++)
    if ((srv_Clients[i].flags & SRV_USED) && (srv_Clients[i].flags & SRV_LOBBY))
      if (srv_PushSend(&srv_Clients[i], m) == -1)
        return -1;
  return 0;
}
/* server:0x10013880, the lobby message 0x5f of c (srv_Main's lobby branch): its handler by m->lobby.kind (0..6),
   1 for another kind. The sprintf line is debug output nothing prints */
int lb_ExLobbyServerCommand(SRVCLIENT *c, G17MSG *m) {
  char buf[0x80];

  sprintf(buf, "lb_ExLobbyServerCommand: %i", m->data[0]);
  switch (m->lobby.kind) {
  case 0:
    return lb_ExPlayerList(c, m);
  case 1:
    return lb_ExPlayerReady(c, m);
  case 2:
    return lb_ExPlayerHasJoined(c, m);
  case 3:
    return lb_ExPlayerHasLeft(c, m);
  case 4:
    return lb_ExPlayerChanged(c, m);
  case 5:
    return lb_ExPlayerRequest(c, m);
  case 6:
    return lb_ExChat(c, m);
  }
  return 1;
}
