#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_00519388 */
/*
 * net_socket_find: Returns the socket record with descriptor arg0 from the socket list (head
 * D_0046F550), or 0 if there is none.
 */
typedef struct NetSocket NetSocket;
struct NetSocket {
    NetSocket *next;
    s32 _p4;
    s32 fd_id;
};
extern NetSocket *D_0046F550 __attribute__((section(".data")));

/* Returns the socket record with descriptor fd from the socket list (head D_0046F550), or 0 if
   there is none. */
NetSocket *net_socket_find(s32 fd) {
    NetSocket *sock;
    for (sock = D_0046F550; sock != 0; sock = sock->next) {
        if (fd == sock->fd_id) {
            return sock;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00519388 */
