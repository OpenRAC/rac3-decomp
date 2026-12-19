/* Near miss of func_00167738 (src/mp_core/167608.c, flags @ee296 @newas -O2 -G0): 1 diff
   (tools/check.py --target mp_core).
   What differs: the test of the queued record against 0x50020 is a `bne` with the length load
   in its slot where retail has `bnel` (the slot annulled). Everything else is equal: the copy
   of the record to `old` is a __builtin_memcpy (a struct assignment gives ldl/ldr, retail ld),
   and the merged arm stores the length before the flags so both arms end in the same sh/sb.
   Tried without change: `+=`/`|=` in the other arm, renumbered set before the copy or after
   the header, the arms swapped with `!=`; -g and the scheduling flags do not give `bnel`
   either. The same bne/bnel difference against 0x50020 is in func_00166530, its caller. */
#include "structs/mp_dme_item.h"

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D534(void *dst, s32 value, u32 size);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_167738;

extern s32 func_00167A40(u8 *, PacketAddress *);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern u8 *func_00162610(u8 *);
extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern s32 func_0011D2EC(const void *, const void *, u32);

s32 func_00167738(DmeEndpointState *ctx, DmeRemote *remote, u8 flags, DmeBlock *node, s32 data,
                  s32 length) {
    Entry_167738 entry;
    Entry_167738 old;
    u8 *buffer = ctx->buffer;
    s32 renumbered = 0;
    u32 size;

    if (!node) {
        return 1;
    }
    if (!data) {
        return 1;
    }
    if (!length) {
        return 1;
    }
    func_00167A40((u8 *)node, &entry.address);
    if ((entry.word & 0xFFFF00FF) == 0x50020) {
        __builtin_memcpy(&old, &entry, sizeof(old));
        renumbered = 1;
        func_00167530(ctx, remote, flags, &entry.header);
        entry.header.length = old.header.length + length;
        entry.header.flags = (entry.header.flags | old.header.flags) | 0x40;
    } else {
        entry.header.length = entry.header.length + length;
        entry.header.flags = entry.header.flags | (flags & 7);
    }
    func_00167A40((u8 *)node, &old.address);
    func_0011D380(buffer, func_00162610((u8 *)node), node ? node->size : 0);
    size = node ? node->size - 4 : -4;
    func_0011D380(buffer + size, (void *)data, length);
    size += length;
    func_0011D534(buffer + size, 0, 4);
    __builtin_memcpy(buffer + 0xC, &entry, sizeof(PacketAddress));
    if (func_00161F78(&remote->first, node, buffer, size + 4) != 0) {
        if (renumbered) {
            remote->sequence--;
        }
        return 10;
    }
    node = func_00162300(&remote->first);
    while (node) {
        func_00167A40((u8 *)node, &entry.address);
        if (func_0011D2EC(&entry, &old, sizeof(PacketAddress)) == 0) {
            func_001621E8(&remote->first, node);
            return 0;
        }
        node = node ? node->next : 0;
    }
    return 0;
}
