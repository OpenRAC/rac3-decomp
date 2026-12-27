#include "common.h"
#include "names/levels/level_39.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_00519388 */
extern struct Hero *D_0046F550 __attribute__((section(".data")));

/* Returns the socket record with descriptor fd from the socket list (head D_0046F550), or 0 if
   there is none. */
struct Hero *net_socket_find(s32 fd) {
    struct Hero *sock;
    for (sock = D_0046F550; sock != 0; sock = *(struct Hero **)&sock->facing_dir.x) {
        if (fd == *(s32 *)&sock->facing_dir.z) {
            return sock;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_00519388 */
