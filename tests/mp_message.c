/* Exercise the PAL DME message bridge and the game's own message copy.
 * Only the lower transport and memcpy are replaced on the host. */
#include <assert.h>
#include <string.h>
#include "src/mp_core/dme/session_slot.c"
#include "src/mp_core/net/events.c"

static DmeRuntime runtime;
static DmeConnection peer;
static SessionApi session;
static u8 bytes[1100];
static s32 dispatches, activated;
static u32 copied;

DmeRuntime *dme_runtime = &runtime;
SessionApi *dme_session_api;
MessageCallback dme_message_callback;
void *dme_message_user;
MessageSession mp_network_state;

void *func_0011D380(void *dst, const void *src, u32 size)
{
    assert(dst == mp_network_state.buffer);
    assert(src == bytes);
    assert(size <= sizeof(mp_network_state.buffer));
    copied = size;
    return memcpy(dst, src, size);
}

void dme_receive(s32 index, DmeConnection *connection, s32 client, void *data, s32 size)
{
    assert(index == 9 && !connection && client == 256);
    assert(runtime.address == 0x01020304 && runtime.peerPort == 6100);
    assert(data == bytes && size == 23);
    dispatches++;
}

DmeConnection *dme_connection_at(u32 slot)
{
    assert(slot == 0);
    return &peer;
}

s32 dme_send_client_info(DmeConnection *connection, s32 target)
{
    assert(connection == &peer && target == 3);
    activated++;
    return 0;
}

static void check_copy(s32 length)
{
    IncomingMessage *saved = &mp_network_state.message;
    u32 expected = length > 1024 ? 1024 : length;
    u32 used = expected == 1024 ? 1023 : expected;
    u32 i;

    memset(&mp_network_state, 0, sizeof(mp_network_state));
    memset(mp_network_state.buffer, 0xA5, sizeof(mp_network_state.buffer));
    for (i = 0; i < sizeof(bytes); i++) {
        bytes[i] = (u8)(1 + i % 251);
    }
    copied = ~0u;
    dme_on_transport_event(&peer, 9, -7, 43, 0x123, length, bytes);
    assert(mp_network_state.ready == 1);
    assert(saved->source == &peer && saved->kind == 9);
    assert(saved->first == -7 && saved->second == 43 && saved->flags == 0x23);
    assert(saved->user == &session && saved->size == length);
    assert(saved->data == mp_network_state.buffer && copied == expected);
    assert(!memcmp(saved->data, bytes, used));
    if (expected < 1023) {
        assert(mp_network_state.buffer[expected] == 0xA5);
    }
    assert(mp_network_state.buffer[1023] == 0);
    bytes[0] = 0;
    if (used) {
        assert(mp_network_state.buffer[0] == 1);
    }
}

int main(void)
{
    peer.slot = 9;
    session.connection = &peer;
    dme_session_api = &session;
    dme_inject_packet(0x01020304, 6100, bytes, 23);
    assert(dispatches == 1);
    dme_session_api = 0;

    dme_on_peer_update(3, 1);
    dme_session_api = &session;
    dme_on_peer_update(3, 1);
    session.running = 1;
    dme_on_peer_update(3, 0);
    assert(activated == 0);
    dme_on_peer_update(3, 1);
    assert(activated == 1);

    dme_on_transport_event(&peer, 9, 0, 0, 0, 23, bytes);
    assert(!mp_network_state.ready);
    dme_message_callback = net_save_incoming_message;
    dme_message_user = &session;
    check_copy(0);
    check_copy(1);
    check_copy(23);
    check_copy(1023);
    check_copy(1024);
    check_copy(1100);
    return 0;
}
