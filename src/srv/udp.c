/* udp.c (server.dll) -- the server's trimmed view of src/udp.c: only the functions and data server.dll
   holds of the file, in src/udp.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/udp.c, which describes the file; the address comments here carry the server's addresses only. */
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
