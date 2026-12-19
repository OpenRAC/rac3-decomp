/* Exercise the PAL DME message bridge and the game's own message copy.
 * Only the lower transport and memcpy are replaced on the host. */
#include <assert.h>
#include <string.h>
#include "src/mp_core/150440.c"
#include "src/mp_core/197598.c"

static DmeRuntime runtime;
static DmeConnection peer;
static SessionApi session;
static u8 bytes[1100];
static s32 dispatches, activated;
static u32 copied;

DmeRuntime *D_001A1B38 = &runtime;
SessionApi *D_001A1B70;
MessageCallback D_001A1BA4;
void *D_001A1BA8;
MessageSession D_001A5CD0;

void *func_0011D380(void *dst, const void *src, u32 size)
{
    assert(dst == D_001A5CD0.buffer);
    assert(src == bytes);
    assert(size <= sizeof(D_001A5CD0.buffer));
    copied = size;
    return memcpy(dst, src, size);
}

s32 func_00150410(void) { return 9; }

void func_0014CE48(s32 index, DmeConnection *connection, s32 client, void *data, s32 size)
{
    assert(index == 9 && !connection && client == 256);
    assert(runtime.address == 0x01020304 && runtime.peerPort == 6100);
    assert(data == bytes && size == 23);
    dispatches++;
}

DmeConnection *func_0014F738(u32 slot)
{
    assert(slot == 0);
    return &peer;
}

s32 func_0014A668(DmeConnection *connection, s32 target)
{
    assert(connection == &peer && target == 3);
    activated++;
    return 0;
}

static void check_copy(s32 length)
{
    IncomingMessage *saved = &D_001A5CD0.message;
    u32 expected = length > 1024 ? 1024 : length;
    u32 used = expected == 1024 ? 1023 : expected;
    u32 i;

    memset(&D_001A5CD0, 0, sizeof(D_001A5CD0));
    memset(D_001A5CD0.buffer, 0xA5, sizeof(D_001A5CD0.buffer));
    for (i = 0; i < sizeof(bytes); i++) {
        bytes[i] = (u8)(1 + i % 251);
    }
    copied = ~0u;
    func_001504F8(&peer, 9, -7, 43, 0x123, length, bytes);
    assert(D_001A5CD0.ready == 1);
    assert(saved->source == &peer && saved->kind == 9);
    assert(saved->first == -7 && saved->second == 43 && saved->flags == 0x23);
    assert(saved->user == &session && saved->size == length);
    assert(saved->data == D_001A5CD0.buffer && copied == expected);
    assert(!memcmp(saved->data, bytes, used));
    if (expected < 1023) {
        assert(D_001A5CD0.buffer[expected] == 0xA5);
    }
    assert(D_001A5CD0.buffer[1023] == 0);
    bytes[0] = 0;
    if (used) {
        assert(D_001A5CD0.buffer[0] == 1);
    }
}

int main(void)
{
    func_00150440(0x01020304, 6100, bytes, 23);
    assert(dispatches == 1);

    func_00150498(3, 1);
    D_001A1B70 = &session;
    func_00150498(3, 1);
    session.running = 1;
    func_00150498(3, 0);
    assert(activated == 0);
    func_00150498(3, 1);
    assert(activated == 1);

    func_001504F8(&peer, 9, 0, 0, 0, 23, bytes);
    assert(!D_001A5CD0.ready);
    D_001A1BA4 = func_00197598;
    D_001A1BA8 = &session;
    check_copy(0);
    check_copy(1);
    check_copy(23);
    check_copy(1023);
    check_copy(1024);
    check_copy(1100);
    return 0;
}
