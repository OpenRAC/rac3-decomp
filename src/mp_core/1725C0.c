#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* What 001725C0 passes to SessionApi.onClientLeave. */
typedef struct {
    s32 type;
    DmeConnection *connection;
    s32 client;
    void *user;
} ClientLeaveEvent;

extern SessionApi D_001D86A0;
extern SessionApi *D_001A1B70;
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 index);
extern s32 func_0016F1E0(s32 *out, DmeConnection *connection);
extern s32 func_00172898(DmeConnection *connection, u32 self, s32 *host);
extern NetObject *func_0016F020(u32 index);
extern void func_0016F278(s32 creator, s32 id, s32 index);
extern s32 func_0016F378(s32 index);
extern ObjectSlot *func_0016F110(u32 index);
extern void func_0014C228(void *address);
extern void func_0014A540(DmeConnection *connection, s32 index);

/* localdecomp:start func_001725C0 */
/* A client left: tell the session hook, hand over or drop the objects it created or owned, and free its object and stream slots. */
void func_001725C0(DmeConnection *connection, s32 client) {
    ClientLeaveEvent event;
    s32 host;
    s32 next = 0x100;
    DmeClient *peer;
    ClientInfo *info;
    NetObject *entry;
    ObjectSlot *slot;
    s32 i;

    if (connection == 0) {
        return;
    }
    if (connection != D_001D86A0.connection) {
        return;
    }
    peer = func_0014F8E8(connection, client);
    if (peer == 0) {
        return;
    }
    peer->field0c = 0;
    peer->state = 2;
    peer->field10 = 0;
    info = func_0014A490(connection, client);
    if (info == 0) {
        return;
    }
    func_0016F1E0(&host, connection);
    next = host;
    if (client == host) {
        if (func_00172898(connection, client, &next) != 0) {
            return;
        }
        if (next == 0x100) {
            return;
        }
    }
    if (D_001A1B70->onClientLeave != 0) {
        event.type = 1;
        event.user = D_001A1B70->clientLeaveUser;
        event.connection = connection;
        event.client = client;
        D_001A1B70->onClientLeave(&event);
    }
    for (i = 0; i < D_001D86A0.fielddc; i++) {
        if (D_001D86A0.objectState.states[i] != 2) {
            continue;
        }
        entry = func_0016F020(i);
        if (entry == 0) {
            continue;
        }
        ((s32 *)entry->resource38)[client] = 0;
        if (entry->creator == client) {
            s32 *creator = &entry->creator;
            if ((u8)(entry->state - 3) < 2) {
                func_0016F1E0(creator, connection);
                if (entry->owner == client) {
                    entry->owner = -1;
                    func_0016F278(-1, i, -2);
                }
            } else {
                func_0016F378(i);
                D_001D86A0.objectState.states[i] = 0;
            }
        } else if (entry->owner == client) {
            entry->owner = -1;
            func_0016F278(-1, i, -2);
        }
    }
    for (i = info->objectBase; i < (s32)(info->objectBase + info->objectCount); i++) {
        if (D_001D86A0.objectState.states[i] == 1) {
            D_001D86A0.objectState.states[i] = 0;
        }
    }
    if (info->streamBase < 0x800) {
        for (i = 0; i < info->streamCount; i++) {
            slot = func_0016F110(i + info->streamBase);
            if (slot != 0) {
                if (slot->state == 2 && slot->allocated != 0) {
                    func_0014C228(&slot->destination);
                }
                slot->state = 0;
            }
        }
    }
    func_0014A540(connection, client);
}
/* localdecomp:end func_001725C0 */
/* localdecomp:start func_00172898 */
/* What 00172898 passes to SessionApi.onHostChange. Kept out of mp_dme.h: with it there, ee-gcc 2.96
 * compiles 14BDB0.c's func_0014E418 differently (fewer reloads of `connection`). */
typedef struct {
    DmeConnection *connection;
    s32 client;
    void *user;
} HostEvent;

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
