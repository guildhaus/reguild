/* net.c (D:\develop\units\net\net.c): TCP connection to the game server over WinSock.
   Extent in GildeGold.exe: 0x424510..0x424f30. Names are ours. */
#ifndef NET_H
#define NET_H

#pragma pack(push, 1)
typedef struct NETPKT { /* packet header; len is unaligned */
  unsigned char type;   /* 0x00, < NET_TYPES */
  unsigned short len;   /* 0x01, whole packet in bytes */
  unsigned char pad03;
  int idx; /* 0x04, its slot in the send ring (cm.h's G17MSG.idx), -1: not sequenced */
  int seq; /* 0x08 */
  int pad0c;
  unsigned char cmd; /* 0x10 */
} NETPKT;
#pragma pack(pop)

typedef struct NETCONN { /* 0x1460ae0 */
  unsigned int s; /* SOCKET (winsock: u_int); INVALID_SOCKET (~0) when closed */
  NETPKT *rx;     /* 0x04, packet being received */
  NETPKT *tx;     /* 0x08, packet being sent */
  unsigned short rxlen; /* 0x0c, bytes received so far */
  unsigned short txlen; /* 0x0e, bytes sent so far */
  int closed;           /* 0x10 */
} NETCONN;

#define NET_TYPES 0x6a  /* cm_types.h's CMMSG_COUNT */
#define NET_HEADLEN 3
#define NET_DEFAULT_PORT 7531 /* 0x1d6b, game.ini's Network/Port (the server's Config/Port) when unset */   /* NETPKT.type and .len: read first, they give the rest's length */

typedef struct NETSTAT { /* per packet type */
  union {
    struct {
      unsigned int recvpk, recvbytes, sentpk, sentbytes;
    };
    unsigned int count
        [4]; /* the same four by index: net_Count adds to [0] / [1] or [2] / [3] */
  };
} NETSTAT;

extern NETCONN net_Conn_rec;   /* 0x1460ae0 */
/* a network game is running: the connection's socket is open (a plain -1 as the original: (unsigned int)-1 changes VC6's
   register choices in ai.c and main.c) */
#define NET_ONLINE() (net_Conn_rec.s != -1)
#define NET_OFFLINE() (net_Conn_rec.s == -1)
extern int net_SequenceVar;        /* 0x1460ac4, last received sequence number */
extern int net_WSAStarted; /* 0x633160 */
extern unsigned int net_RecvPackets; /* 0x633178 */
extern unsigned int net_RecvBytes;   /* 0x633174 */
extern unsigned int net_SentPackets; /* 0x633180 */
extern unsigned int net_SentBytes;   /* 0x63317c */
extern NETSTAT net_Stats[NET_TYPES]; /* 0x1460b00 */

void net_Error(int err);                                   /* 0x424510 */
void net_ClearStats(void);                                 /* 0x4247e0 */
void net_Count(NETPKT *pkt, unsigned int size, char recv); /* 0x424810 */
void net_PrintStats(void);                                 /* 0x424860 */
unsigned int net_Connect(char *host, int port); /* 0x424990, the SOCKET */
void net_Close(void);                           /* 0x424c30 */
int net_Recv(void); /* 0x424c80, 1 = connection lost */
int net_Send(void); /* 0x424e70, 1 = connection lost */

#endif
