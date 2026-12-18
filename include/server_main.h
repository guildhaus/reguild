/* server_main.c -- server.dll's own code (original file name unknown): DllMain, the exports Init / Exit, the
   server thread and its connections. Every address is server.dll's (server:0x...); GildeGold.exe has none of
   it. Names are ours, the srv_ prefix after the tag "srv_LoadBuf". */
#ifndef SERVER_MAIN_H
#define SERVER_MAIN_H

#include "cm_types.h" /* G17MSG, CMLOBBYPLAYER */
#include "ls_types.h" /* NETHDR */

/* flags of a connection (SRVCLIENT.flags) */
#define SRV_USED 0x1     /* the slot holds a connection */
#define SRV_HELLO 0x2    /* waits for the hello (message 3) */
#define SRV_SENDGAME 0x4 /* the save game goes to it (messages 8 / 9) */
#define SRV_LOADER 0x8   /* the host: it uploads the save game (messages 8 / 9) */
#define SRV_LOADING 0x10 /* loads the game; the server waits until it sends a message */
#define SRV_LOBBY_READY 0x20 /* reasoned guess: the lobby says it is ready to start the clock */
#define SRV_SYNC 0x40        /* sent the sync (message 0x20 kind 0xe), SRVCLIENT.sync holds it */
#define SRV_RXDONE 0x80      /* SRVCLIENT.rx holds a whole message */
#define SRV_TXFREE 0x100     /* SRVCLIENT.tx is sent: the next one can go */
#define SRV_LOBBY 0x200      /* in the lobby (message 0x5f) */
#define SRV_HOST 0x400       /* the first connection */
#define SRV_JOINED 0x800     /* reasoned guess: in the lobby and done with it (set by the lobby command) */
#define SRV_CLOSING 0x1000   /* reasoned guess: to be closed by the waiting loop */
#define SRV_NEW 0x2000       /* set when it connects; no reader seen in this unit */
#define SRV_GAME 0x4000      /* the game started */

#define SRV_CONNS 8 /* the connections of srv_Conns */
#define SRV_ANNOUNCE_MS 3000  /* srv_Main announces the game on UDP_PORT this often while it waits */
#define SRV_TIMEOUT_MS 300000 /* a connection that neither sends nor receives this long is closed */

typedef struct SRVCLIENT { /* 0x264264 bytes, a connection of the server (srv_Conns) */
  unsigned int flags;    /* 0x00, SRV_* */
  int id;                /* 0x04, srv_NextId when it connected */
  int pad08[3];          /* 0x08 */
  unsigned int s;        /* 0x14, its SOCKET, ~0 when closed */
  G17MSG rx;             /* 0x18, the message being received */
  G17MSG tx;             /* 0xb1, the message being sent */
  unsigned short rxlen;  /* 0x14a, bytes of rx received */
  unsigned short txlen;  /* 0x14c, bytes of tx sent */
  unsigned short u14e;   /* 0x14e, 0x19 when it connects; no reader seen */
  unsigned long timeout; /* 0x150, GetTickCount() after which a silent connection is closed */
  G17MSG rxPool[CM_RX_RECORDS]; /* 0x154, the receive records */
  G17MSG txPool[CM_RX_RECORDS]; /* 0x132154, the send records */
  G17MSG sync;           /* 0x264154, its last sync message (0x20 kind 0xe) */
  G17MSG *rxq;           /* 0x2641f0, the received messages */
  G17MSG *txq;           /* 0x2641f4, the messages to send */
  G17MSG *rxFree;        /* 0x2641f8, the free receive records */
  G17MSG *txFree;        /* 0x2641fc, the free send records */
  int lastCharId;        /* 0x264200, the game's cm_LastCharId per connection: the character its last message created */
  int lastBuildingId;    /* 0x264204, cm_LastBuildingId per connection */
  int lastObjectId;      /* 0x264208, cm_LastObjectId per connection */
  CMLOBBYPLAYER player;  /* 0x26420c, its lobby record */
} SRVCLIENT;
typedef char srv_AssertSRVCLIENT[sizeof(SRVCLIENT) == 0x264264 ? 1 : -1];

extern SRVCLIENT srv_Conns[SRV_CONNS]; /* server:0x101db6e0 */
extern SRVCLIENT srv_Surplus;    /* server:0x114fca00, a connection beyond the eight, refused */
extern unsigned int srv_Listener;  /* server:0x101db6cc, the listening SOCKET */
extern int srv_Quit;             /* server:0x10031270, 1: Exit asks the thread to end, it sets 0 when it has */
extern int srv_MaxConns;       /* server:0x11760c64 */

int srv_Close(SRVCLIENT *c);                 /* server:0x10009a70 */
int srv_PushSend(SRVCLIENT *c, G17MSG *src); /* server:0x1000a0a0 */
void srv_NetError(int err);                  /* server:0x1000a3c0, src/srv/srv_net.c */

/* lb.c, the lobby */
int lb_ExLobbyServerCommand(SRVCLIENT *c, G17MSG *m); /* server:0x10013880, the lobby message 0x5f of c */

#endif
