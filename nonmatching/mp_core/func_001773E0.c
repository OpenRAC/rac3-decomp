/* PAL mp_core near miss for src/mp_core/1773E0.c, flags `@ee296 @newas -O2 -G0` (the file's),
 * with the callees' real prototypes. 1 differing word (tools/check.py): at 00177504
 * retail has `beqz $v0` with `move $v0, $s6` in its delay slot (the slot executes on
 * both paths; the fall-through overwrites $v0 with a call), ours `beql`. Four
 * wordings of that test (nested if, merged &&, goto, a flags local) give the same
 * word. */
#include "common.h"

typedef struct Peer_1773E0 {
    u8 pad00[0x4C];
    void (*deliver)(struct Peer_1773E0 *peer, s32 id, s32 tag, void *data, s32 size);
} Peer_1773E0;

typedef struct {
    u8 pad00[0x34];
    s32 tag;
    u8 pad38[0x84C - 0x38];
    void *binding;
} Packet_1773E0;

extern u32 func_00175F58(const u32 *state);
extern s32 func_001785D0(void *p);
extern void func_0017BDD8(u32 address, void *item);
extern void *func_0017BBA8(void *cache, s32 type);
extern s32 func_00178960(void *binding, void *data, s32 length, void *buffer, s32 capacity);
extern u32 func_0017B4D8(const u32 *session);
extern void func_0017B4F0(u32 *session, u32 mask);

s32 func_001773E0(void *ctx, void *packet, s32 id, void *data, s32 length) {
    u8 buffer[0x800];
    Peer_1773E0 *peer = ctx;
    Packet_1773E0 *entry = packet;
    s32 received = 0;
    s32 result = 0;
    void *binding;

    binding = entry->binding;
    if (binding != 0) {
        if (length != 0) {
            if (func_001785D0(binding) != id) {
                func_0017BDD8(func_00175F58((u32 *)ctx), entry->binding);
                entry->binding = 0;
            }
        } else {
            id = func_001785D0(binding);
        }
        binding = entry->binding;
    }
    if (binding == 0 && length != 0) {
        binding = func_0017BBA8((void *)func_00175F58((u32 *)ctx), id);
        entry->binding = binding;
    }
    if (binding != 0) {
        received = func_00178960(binding, data, length, buffer, sizeof(buffer));
    }
    if (received != 0) {
        result = received;
        if (peer->deliver != 0) {
            peer->deliver(peer, id, entry->tag, buffer, result);
        }
    } else if (length == 0) {
        if (func_0017B4D8((u32 *)packet) & 0x1000) {
            func_0017BDD8(func_00175F58((u32 *)ctx), entry->binding);
            entry->binding = 0;
            func_0017B4F0((u32 *)packet, 0x1000);
            if (peer->deliver != 0) {
                peer->deliver(peer, id, entry->tag, buffer, 0);
            }
        }
    }
    return result;
}
