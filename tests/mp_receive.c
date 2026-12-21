/* Host-side test of the PAL receive callbacks. No game data or network needed. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "src/mp_core/net/channels.c"

typedef s32 (*Handler)(void *, s32, s32, void *);
MpNetworkState mp_network_state;
Handler net_app_handlers[16];

static int connection, payload, calls;

static s32 receive(void *conn, s32 index, s32 client, void *data) {
    assert(conn == &connection && index == 27 && client == 3);
    assert(data == &payload);
    calls++;
    return 31;
}

int main(void) {
    Handler relay[16] = {
        net_channel_recv_0, net_channel_recv_1, net_channel_recv_2, net_channel_recv_3,
        net_channel_recv_4, net_channel_recv_5, net_channel_recv_6, net_channel_recv_7,
        net_channel_recv_8, net_channel_recv_9, net_channel_recv_10, net_channel_recv_11,
        net_channel_recv_12, net_channel_recv_13, net_channel_recv_14, net_channel_recv_15
    };
    MpNetworkState *net = &mp_network_state;
    int id;

    assert(offsetof(MpNetworkState, slotByClient) == 0x6AD);
    assert(offsetof(MpNetworkState, lastHost) == 0x7D0);
    for (id = 0; id < 16; ++id) {
        memset(net, 0, sizeof(*net));
        net->slotByClient[3] = 7;
        net->time = 42;
        assert(relay[id](&connection, 27, 3, &payload) == -1);
        assert(net->lastMessage[7] == 42);
        assert(net->lastState[7] == (id == 9 ? 42 : 0));
        assert(net->lastHost == (id == 9 ? 42 : 0));

        net_app_handlers[id] = receive;
        calls = 0;
        assert(relay[id](&connection, 27, 3, &payload) == 31);
        net->slotByClient[3] = 0xFF;
        net->time = 43;
        assert(relay[id](&connection, 27, 3, &payload) == 31);
        assert(net->lastMessage[7] == 42);
        assert(net->lastHost == (id == 9 ? 42 : 0));
        assert(calls == 2);
        net_app_handlers[id] = NULL;
    }
    return 0;
}
