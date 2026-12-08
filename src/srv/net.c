/* net.c (server.dll) -- the server's trimmed view of src/net.c: only the functions and data server.dll
   holds of the file, in src/net.c's order, with what they need of it (statics, types, macros). The exe
   compiles src/net.c, which describes the file; the address comments here carry the server's addresses only. The
   exe's #line directives (its __FILE__ / __LINE__ in err_Log) are left out: err_Log expands to nothing here. */
#include <stdio.h>
#include <winsock2.h>
#include "err.h"
#include "net.h"
#include "cm.h"


/* the server's net_Error logs nothing: its switch stays (the 16 codes jump to the return), but no explanation
   string and no call is left of the err_Log lines, only the default's sprintf into buf; so err_Log expands to
   nothing here (server.dll has no err_Log) */
#define err_Log(file, line, msg, level)
/* server:0x1000a3c0, logs the Winsock error err as a fatal error (err_Log level 1) with the error's English explanation, or "Unknown winsock error <n>" for a code the switch does not know */
void net_Error(int err) {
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


