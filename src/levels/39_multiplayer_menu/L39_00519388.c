#include "common.h"

/* localdecomp:start func_L39_00519388 */
/*
 * net_socket_find: Returns the socket record with descriptor arg0 from the socket list (head
 * D_0046F550), or 0 if there is none.
 */
typedef struct S_00519388 S_00519388;
struct S_00519388 {
    S_00519388 *next;
    s32 _p4;
    s32 fd_id;
};
extern S_00519388 *D_0046F550 __attribute__((section(".data")));

/* Returns the socket record with descriptor fd from the socket list (head D_0046F550), or 0 if
   there is none. */
S_00519388 *func_L39_00519388(s32 fd) {
    S_00519388 *sock;
    for (sock = D_0046F550; sock != 0; sock = sock->next) {
        if (fd == sock->fd_id) {
            return sock;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00519388 */
