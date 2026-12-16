/* udp.c (server.dll) -- the server's trimmed view of src/udp.c: only the functions and data server.dll
   holds of the file, in src/udp.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/udp.c, which describes the file; the address comments here carry the server's addresses only.
   Besides, the file's functions /OPT:REF removed that the server's sources still hold ("removed by /OPT:REF,
   reinstated from src/<file>.c"): every exe function of the file whose externals, data and literals server.dll
   has. LINK's .reloc estimate (the image's 0xef34) counts the DIR32 relocations of all loaded code, the removed
   included: the surviving code leaves it short, and these are the plausible originals of the missing ones. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* server.dll's udp_Announce calls the Winsock functions directly (call to the import thunks, not through the IAT):
   the server build's udp.c declares them without dllimport, as WinSock 1.1's winsock.h does */
#include <winsock.h>
#include "udp.h"

/* the server's first game .data, 0xffffffff, and nothing of the server reads it (udp_Announce opens a socket of its
   own): the data of src/udp.c's udp_Init / udp_Exit / udp_Send, which the server's link removed by /OPT:REF */
static SOCKET udp_Socket = INVALID_SOCKET; /* server:0x10026030 */

/* server:0x10001130, broadcasts len 0x6a bytes of hdr (the server's NETHDR announcement) once on port: a datagram
   socket of its own with SO_BROADCAST, bound to the local address (port 0), closed again; udp_Init's setup without
   udp_Socket. Only server.dll has it (srv_Main calls it with port 12345); its udp_Socket (0x10026030, the first
   game .data, 0xffffffff and unused) shows the whole unit went into the DLL */
void udp_Announce(u_short port, void *hdr) {
  struct sockaddr_in local;
  struct sockaddr_in to;
  int on = 1;
  SOCKET s;

  s = socket(AF_INET, SOCK_DGRAM, 0);
  setsockopt(s, SOL_SOCKET, SO_BROADCAST, (char *)&on, sizeof(on));
  local.sin_family = AF_INET;
  local.sin_addr.s_addr = htonl(INADDR_ANY);
  local.sin_port = htons(0);
  bind(s, (struct sockaddr *)&local, sizeof(local));
  to.sin_family = AF_INET;
  to.sin_addr.s_addr = htonl(INADDR_BROADCAST);
  to.sin_port = htons(port);
  sendto(s, hdr, 0x6a, 0, (struct sockaddr *)&to, sizeof(to));
  closesocket(s);
}

/* removed by /OPT:REF, reinstated from src/udp.c (the exe's 0x401e50): closes udp_Socket if it is open and marks it closed again (INVALID_SOCKET) */

void udp_Exit(void) {
  if (udp_Socket != INVALID_SOCKET) {
    closesocket(udp_Socket);
    udp_Socket = INVALID_SOCKET;
  }
}

/* removed by /OPT:REF: the LAN server scan of src/udp.c (the exe's udp_FindServers, 0x401ea0), in the server's
   build: the image proves a function of udp.obj after udp_Announce that references WSAStartup before WSACleanup and
   two WS2_32 imports no surviving code calls. Evidence: the IAT order (LINK sorts the loaded import thunks with
   VC6's unstable qsort and drops the removed ones afterwards): KERNEL32 and WS2_32 come out in the image's order
   only with WSACleanup, WSAStartup (in that order of udp.obj's externals, i.e. used first WSAStartup, then
   WSACleanup) after udp_Announce's thunks and before net's, and two more WS2_32 thunks; the Rich header's Import0
   x127 counts those two (125 without). udp_FindServers has exactly that shape (recvfrom and inet_ntoa the two).
   Reconstruction: the exe's body without its "WSAStartup failed" fprintf (the server's .data holds no literal of
   udp.obj: udp_Socket is followed by compress's "1.1.3") and without WSAGetLastError (pulled here it would put
   WSAGetLastError before net's and break WS2_32's order), and without its ioctlsocket(FIONBIO) (the same: an
   ioctlsocket of udp.obj comes before net's WSAGetLastError and the IAT is not the image's), so this scan blocks in
   recvfrom: what the server's udp.c did instead is unknown */
int udp_FindServers(u_short port, DWORD timeout, UDPSERVER *list, int max) {
  WSADATA wsa;
  UDPPACKET pkt;
  struct sockaddr_in from;
  struct sockaddr_in addr;
  DWORD start;
  int fromlen;
  SOCKET s;
  int n, i;

  start = timeGetTime();
  n = 0;
  if (max <= 0)
    return -2;
  memset(list, 0, max * sizeof(UDPSERVER));
  if (WSAStartup(MAKEWORD(2, 0), &wsa) == SOCKET_ERROR) {
    WSACleanup();
    return -1;
  }
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = 0;
  addr.sin_port = htons(port);
  s = socket(AF_INET, SOCK_DGRAM, 0);
  if (s == INVALID_SOCKET) {
    WSACleanup();
    return -1;
  }
  if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR) {
    WSACleanup();
    return -1;
  }
  while (timeGetTime() - start < timeout && n < max) {
    fromlen = sizeof(from);
    if ((unsigned)recvfrom(s, (char *)&pkt, sizeof(pkt), 0, (struct sockaddr *)&from, &fromlen) >= 6 &&
        pkt.magic == 0x6a && (pkt.version == 1 || pkt.version == 4) && pkt.type == 1) {
      int found = 0;
      for (i = 0; i < n; i++) {
        if (!strcmp(list[i].ip, inet_ntoa(from.sin_addr))) {
          found = 1;
          break;
        }
      }
      if (!found) {
        strcpy(list[n].ip, inet_ntoa(from.sin_addr));
        if (pkt.version == 1) {
          list[n].info.v1 = pkt.v1;
          list[n].flags = 0x3f;
        } else {
          list[n].info.v4 = pkt.v4;
          list[n].flags = 0x7f;
        }
        n++;
      }
    }
  }
  closesocket(s);
  WSACleanup();
  return n;
}
