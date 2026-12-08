/* srv_net.c (server.dll) -- the server object after server_main whose one surviving function, srv_NetError, is
   src/net.c's net_Error with err_Log defined away (the file and the function name are ours). The game's net.c is
   linked as well (between mem and trees, all its code removed by /OPT:REF): its literal "Unknown winsock error
   %u!!!" lies between mem's and trees' .data and its .bss (0x10031234 ..) between mem's and vfs's, while this code
   follows server_main in .text. Two objects need two names (LNK2005 otherwise): server_main calls this copy. */
#include <stdio.h>
#include <winsock2.h>
#include "err.h"
#include "net.h"
#include "cm.h"


/* the server's copy of net_Error logs nothing: its switch stays (the 16 codes jump to the return), but no explanation
   string and no call is left of the err_Log lines, only the default's sprintf into buf; so err_Log expands to
   nothing here (the server's err_Log, compiled in err.c, is called only by net.obj's removed functions) */
#define err_Log(file, line, msg, level)
/* server:0x1000a3c0, logs the Winsock error err as a fatal error (err_Log level 1) with the error's English explanation, or "Unknown winsock error <n>" for a code the switch does not know */
void srv_NetError(int err) {
  char buf[256];

  switch (err) {
  case WSANOTINITIALISED:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSANOTINITIALISED", 1);
    /* clang-format on */
    break;
  case WSAENETDOWN:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAENETDOWN: The network subsystem has failed!", 1);
    /* clang-format on */
    break;
  case WSAEFAULT:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEFAULT: The buf parameter is not completely contained in a valid part of the user address space", 1);
    /* clang-format on */
    break;
  case WSAENOTCONN:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAENOTCONN: The socket is not connected.", 1);
    /* clang-format on */
    break;
  case WSAEINTR:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEINTR: The (blocking) call was canceled through WSACancelBlockingCall.", 1);
    /* clang-format on */
    break;
  case WSAEINPROGRESS:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEINPROGRESS: A blocking Windows Sockets 1.1 call is in progress, or the service provider is still processing a callback function.", 1);
    /* clang-format on */
    break;
  case WSAENETRESET:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAENETRESET: The connection has been broken due to the keep-alive activity detecting a failure while the operation was in progress.", 1);
    /* clang-format on */
    break;
  case WSAENOTSOCK:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAENOTSOCK: The descriptor is not a socket.", 1);
    /* clang-format on */
    break;
  case WSAEOPNOTSUPP:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEOPNOTSUPP: MSG_OOB was specified, but the socket is not stream-style such as type SOCK_STREAM, OOB data is not supported in the communication domain associated with this socket, or the socket is unidirectional and supports only send operations.", 1);
    /* clang-format on */
    break;
  case WSAESHUTDOWN:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAESHUTDOWN: The socket has been shut down; it is not possible to receive on a socket after shutdown has been invoked with how set to SD_RECEIVE or SD_BOTH.", 1);
    /* clang-format on */
    break;
  case WSAEWOULDBLOCK:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEWOULDBLOCK: The socket is marked as nonblocking and the receive operation would block.", 1);
    /* clang-format on */
    break;
  case WSAEMSGSIZE:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEMSGSIZE: The message was too large to fit into the specified buffer and was truncated.", 1);
    /* clang-format on */
    break;
  case WSAEINVAL:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAEINVAL: The socket has not been bound with bind, or an unknown flag was specified, or MSG_OOB was specified for a socket with SO_OOBINLINE enabled or (for byte stream sockets only) len was zero or negative.", 1);
    /* clang-format on */
    break;
  case WSAECONNABORTED:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAECONNABORTED: The virtual circuit was terminated due to a time-out or other failure. The application should close the socket as it is no longer usable.", 1);
    /* clang-format on */
    break;
  case WSAETIMEDOUT:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAETIMEDOUT: The connection has been dropped because of a network failure or because the peer system failed to respond.", 1);
    /* clang-format on */
    break;
  case WSAECONNRESET:
    /* clang-format off */
    err_Log(__FILE__, __LINE__, "WSAECONNRESET: The virtual circuit was reset by the remote side executing a hard or abortive close. The application should close the socket as it is no longer usable. On a UPD-datagram socket this error would indicate that a previous send operation resulted in an ICMP >Port Unreachable< message.", 1);
    /* clang-format on */
    break;
  default:
    sprintf(buf, "Unknown winsock error %u!!!", err);
    /* clang-format off */
    err_Log(__FILE__, __LINE__, buf, 1);
    /* clang-format on */
    break;
  }
}
#undef err_Log



extern int srv_NetUnreadBss[12];

/* removed by /OPT:REF: a reader of srv_NetUnreadBss (0x30 unread .bss bytes, see below: data of functions the link
   removed). What it did is not in the image: the name and body (the shares of three packet kinds' received / sent
   packets and bytes, as the exe's net_Stats) are ours, the minimum the evidence asks for. Its size is evidence too: see
   gm_SrvCountKinds (src/srv/f3gm.c) */

void srv_NetShares(unsigned int *out, int clear) {
  unsigned int tot[4];
  int i, k;

  for (k = 0; k < 4; k++)
    tot[k] = 0;
  for (i = 0; i < 3; i++)
    for (k = 0; k < 4; k++)
      tot[k] += srv_NetUnreadBss[i * 4 + k];
  for (i = 0; i < 3; i++)
    for (k = 0; k < 4; k++)
      out[i * 4 + k] = tot[k] ? srv_NetUnreadBss[i * 4 + k] * 100 / tot[k] : 0;
  out[12] = tot[0] + tot[2];
  out[13] = tot[1] + tot[3];
  out[14] = tot[0] > tot[2] ? tot[0] - tot[2] : tot[2] - tot[0];
  if (clear)
    for (k = 0; k < 12; k++)
      srv_NetUnreadBss[k] = 0;
}

/* the image's .bss holds 0x30 unread bytes between server_main's srv_Quit (0x10031270) and gv's 8-aligned block
   (0x100312a8, 4 bytes of it its alignment): no instruction or pointer refers to them, so they are .bss of
   functions /OPT:REF removed in one of the objects between (this one, amt, ai, ahm, ahm_net; none of their exe
   counterparts has a .bss block of this size); declared here, in the object after server_main, as one unread block */
int srv_NetUnreadBss[12] = {0}; /* server:0x10031274, no surviving instruction or pointer refers to it: data of functions /OPT:REF removed; size from the neighbours' addresses */
