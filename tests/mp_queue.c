/* The map receives the message pointer through channel 9. A lost pointer
 * used to leave every packet at sequence zero and the queue unplayable. */
#include <assert.h>
#include <stddef.h>
#include <string.h>
#include "src/mp_core/dme/api.c"
#include "src/mp_core/dme/connection.c"
#include "src/mp_core/dme/util.c"
#include "src/mp_core/dme/dispatch.c"
#include "src/mp_core/net/channels.c"
#include "src/mp_core/net/player_state.c"

struct MpNetworkState mp_network_state;
s32 (*net_app_handlers[16])(void *, s32, s32, void *);
s32 mp_frame_count;
s32 dme_dispatch_results[4];

static StatePlayer remote;
static union {
    PlayerState state;
    u8 bytes[sizeof(PlayerState) + 2];
} scratch;
static ReceiveHandler handlers[3 * 16];
static u32 counts[3 * 16];
static u32 channels[3];

DmeAllocate dme_allocate_hook;
DmeFree dme_release_hook;
u8 dme_dispatch_ready;
u8 *dme_dispatch_buffer;
ReceiveHandler *dme_receive_handlers;
u32 *dme_next_handler_ids;
u32 *dme_receive_counts;
ObserveMessage dme_receive_observer;
u32 dme_channels_per_class;
u32 dme_message_classes;
u32 dme_packet_capacity;

static int observed, processed, allocations, releases;

static int failAt = -1;

static void *allocate(s32 size) {
    void *result = NULL;
    int slot = allocations++;

    if (slot == failAt) {
        return NULL;
    }
    switch (slot) {
    case 0:
        assert(size == sizeof(channels));
        result = channels;
        break;
    case 1:
        assert(size == sizeof(handlers));
        result = handlers;
        break;
    case 2:
        assert(size == sizeof(scratch.bytes));
        result = &scratch;
        break;
    case 3:
        assert(size == sizeof(counts));
        result = counts;
        break;
    default:
        assert(0);
    }
    memset(result, 0xCD, size);
    return result;
}

static void release(void *ptr) {
    assert(ptr == channels || ptr == handlers || ptr == &scratch || ptr == counts);
    ++releases;
}

/* The test uses the application's heap callbacks, not newlib's fallback. */
void *func_0011C7B8(u32 size) {
    assert(0);
    return NULL;
}

void func_0011C810(void *ptr) {
    assert(0);
}

void *func_0011D534(void *dst, s32 fill, u32 size) {
    assert(fill == 0);
    return memset(dst, fill, size);
}

void *func_0011D380(void *dst, const void *src, u32 length) {
    assert(dst == &scratch && length == sizeof(scratch.state));
    return memcpy(dst, src, length);
}

static void observe(u32 kind, u32 id, void *conn, s32 index, s32 client, void *body) {
    assert(kind == 2 && id == 9 && conn == &remote);
    assert(index == 9 && client == 3 && body == &scratch);
    observed++;
}

static void next(void **conn, s32 *index, s32 *client) {
    assert(*conn == &remote && *index == 9 && *client == 3);
    processed++;
}

static s32 deliver(const PlayerState *body) {
    u8 packet[2 + sizeof(*body)];

    packet[0] = 2;
    packet[1] = 9;
    memcpy(packet + 2, body, sizeof(*body));
    return dme_dispatch(&remote, 9, 3, packet, sizeof(packet), next);
}

static s32 receive(void *conn, s32 index, s32 client, void *data) {
    assert(conn == &remote && index == 9 && client == 3 && data == &scratch);
    net_queue_player_state(conn, data);
    return sizeof(PlayerState);
}

static void check_state(int frame) {
    assert(remote.current != NULL);
    assert(remote.current->state.sequence == (u8)frame);
    assert(remote.current->state.position[0] == 6400 + frame);
    net_advance_player_state(&remote);
}

int main(void) {
    PlayerState body = {0};
    DmeConnection connection = {0};
    int frame;

    assert(sizeof(PlayerState) == 0x98);
    assert(offsetof(PlayerState, sequence) == 0x16);
    assert(deliver(&body) == 3);
    assert(dme_set_allocator(allocate, release) == 0);
    assert(dme_dispatch_init(sizeof(body) + 2, 257, 3, observe) == 2);
    assert(allocations == 0);
    for (failAt = 0; failAt < 4; ++failAt) {
        allocations = releases = 0;
        assert(dme_dispatch_init(sizeof(body) + 2, 16, 3, observe) == 6);
        assert(!dme_dispatch_ready && allocations == failAt + 1 && releases == 0);
        assert(deliver(&body) == 3);
        assert(dme_dispatch_destroy() == 0 && releases == failAt);
        assert(!dme_dispatch_buffer && !dme_receive_handlers && !dme_next_handler_ids && !dme_receive_counts);
    }
    failAt = -1;
    allocations = releases = 0;
    assert(dme_dispatch_init(sizeof(body) + 2, 16, 3, observe) == 0);
    assert(dme_dispatch_init(sizeof(body) + 2, 16, 3, observe) == 1);
    assert(allocations == 4);
    assert(deliver(&body) == 7);
    assert(dme_dispatch(&remote, 9, 3, (u8 *)&body, 1, next) == 2);
    /* The driver reports a separate dispatch result for each transport. */
    connection.transport = 2;
    dme_receive(9, &connection, 3, &body, 1);
    assert(dme_dispatch_results[2] == 2 && dme_dispatch_results[0] == 0);
    dme_receive(9, NULL, 3, &body, 1);
    assert(dme_dispatch_results[0] == 2 && dme_dispatch_results[1] == 0 && dme_dispatch_results[3] == 0);
    assert(dme_set_handler(9, 2, net_channel_recv_9) == 0);
    assert(dme_set_handler(9, 2, net_channel_recv_9) == 8);
    assert(channels[2] == 10 && processed == 0 && counts[2 * 16 + 9] == 0);
    net_app_handlers[9] = receive;
    mp_network_state.slot_by_client[3] = 1;
    remote.sequence = -1;
    for (frame = 0; frame < 1024; ++frame) {
        mp_frame_count = 1000 + frame;
        mp_network_state.time = 10000 + frame * 17;
        body.sequence = (u8)frame;
        body.position[0] = 6400 + frame;
        assert(deliver(&body) == 0);
        assert(mp_network_state.last_state[1] == mp_network_state.time);
        if (frame == 0) {
            assert(remote.count == 1 && remote.current == NULL);
        } else {
            /* Retransmitting a queued state must not enqueue it twice. */
            assert(deliver(&body) == 0);
            assert(remote.count == 2);
            check_state(frame - 1);
        }
    }
    assert(processed == 2047 && observed == 2047 && counts[2 * 16 + 9] == 2047);
    check_state(1023);
    assert(dme_dispatch_destroy() == 0 && releases == 4);
    assert(deliver(&body) == 3);
    assert(remote.count == 0 && remote.current == NULL && remote.newest == NULL);
    return 0;
}
