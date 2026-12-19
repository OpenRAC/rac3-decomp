#include "structs/mp_dme.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_001725C0);
/* localdecomp:start func_00172898 */
/* What 00172898 passes to SessionApi.onHostChange. Kept out of mp_dme.h: with it there, ee-gcc 2.96
 * compiles 14BDB0.c's func_0014E418 differently (fewer reloads of `connection`). */
typedef struct {
    DmeConnection *connection;
    s32 client;
    void *user;
} HostEvent;

extern SessionApi *D_001A1B70;
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern s32 func_00171D18(DmeConnection *connection, u32 client);

/* Elects the next host: of the clients in state 4 (other than `self`), the one that joined first
 * (smallest nonzero joinOrder) moves to state 5. */
s32 func_00172898(DmeConnection *connection, u32 self, s32 *host) {
    DmeClient *client;
    HostEvent event;
    u32 best = 0x0FFFFFFF;
    u32 order;
    s32 i;

    if (self >= 256) {
        return 23;
    }
    if (host == 0) {
        return 23;
    }
    *host = 256;
    if (connection == 0) {
        return 23;
    }
    for (i = 0; i < 256; i++) {
        if (self == i) {
            continue;
        }
        client = func_0014F8E8(connection, i);
        if (client == 0) {
            continue;
        }
        if (client->state != 4) {
            continue;
        }
        order = client->joinOrder;
        if (order == 0) {
            continue;
        }
        if (order < best) {
            *host = i;
            best = order;
        }
    }
    if (*host != 256) {
        client = func_0014F8E8(connection, *host);
        if (client == 0) {
            return 23;
        }
        client->state = 5;
        func_00171D18(connection, *host);
        if (D_001A1B70->onHostChange != 0) {
            event.connection = connection;
            event.client = *host;
            event.user = D_001A1B70->hostUser;
            D_001A1B70->onHostChange(&event);
        }
    }
    return 0;
}
/* localdecomp:end func_00172898 */
