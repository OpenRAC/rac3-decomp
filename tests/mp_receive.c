/* Host-side test of the PAL receive callbacks. No game data or network needed. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "src/mp_core/198A38.c"

typedef s32 (*Handler)(void *, s32, s32, void *);
NetworkState D_001A5CD0;
Handler D_002405E8[16];

static int connection, payload, calls;

static s32 receive(void *conn, s32 index, s32 client, void *data) {
    assert(conn == &connection && index == 27 && client == 3);
    assert(data == &payload);
    calls++;
    return 31;
}

int main(void) {
    Handler relay[16] = {
        NULL, func_00198A98, func_00198AF8, func_00198B58,
        func_00198BB8, NULL, func_00198C78, func_00198CD8,
        func_00198D38, func_00198D98, func_00198E10, func_00198E70,
        func_00198ED0, func_00198F30, func_00198F90, func_00198FF0
    };
    NetworkState *net = &D_001A5CD0;
    int id;

    assert(offsetof(NetworkState, slotByClient) == 0x6AD);
    assert(offsetof(NetworkState, lastHost) == 0x7D0);
    for (id = 0; id < 16; ++id) {
        if (!relay[id]) {
            continue;
        }
        memset(net, 0, sizeof(*net));
        net->slotByClient[3] = 7;
        net->time = 42;
        assert(relay[id](&connection, 27, 3, &payload) == -1);
        assert(net->lastMessage[7] == 42);
        assert(net->lastState[7] == (id == 9 ? 42 : 0));
        assert(net->lastHost == (id == 9 ? 42 : 0));

        D_002405E8[id] = receive;
        calls = 0;
        assert(relay[id](&connection, 27, 3, &payload) == 31);
        net->slotByClient[3] = 0xFF;
        net->time = 43;
        assert(relay[id](&connection, 27, 3, &payload) == 31);
        assert(net->lastMessage[7] == 42);
        assert(net->lastHost == (id == 9 ? 42 : 0));
        assert(calls == 2);
        D_002405E8[id] = NULL;
    }
    return 0;
}
