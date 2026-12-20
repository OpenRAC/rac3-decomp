#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 func_00167738(DmeEndpointState *, DmeRemote *, u8, DmeBlock *, s32, s32);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00167530 */
void func_00167530(DmeEndpointState *session, DmeRemote *peer, u8 flags, DmePacketHeader *header) {
    func_0011D534(header, 0, 12);
    header->channel = session->slot.playerId;
    if (peer)
        header->id = peer->value;
    else
        header->id = session->id;
    header->flags = flags;
    if (flags & 4) {
        if (peer) {
            header->sequence = peer->sequence;
            peer->sequence++;
            if (!peer->sequence)
                peer->sequence++;
        }
        return;
    }
    if (flags & 2) {
        header->sequence = session->sequence;
        session->sequence++;
        if (!session->sequence)
            session->sequence++;
    }
}
/* localdecomp:end func_00167530 */

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* localdecomp:start func_00167608 */
s32 func_00167608(DmeEndpointState *ctx, DmeRemote *remote, DmePacketHeader *header, s32 data,
                  s32 length)
{
    u8 *buffer;
    u32 size = 0x18;
    DmeBlock *block;
    s32 result;

    header->length = length;
    buffer = ctx->buffer;
    func_0011D534(buffer, 0, 0xC);
    __builtin_memcpy(buffer + 0xC, (u8 *)header, sizeof(DmePacketHeader));
    if (data != 0 && length != 0) {
        func_0011D380(buffer + 0x18, (void *)data, length);
        size = length + 0x18;
        func_0011D534(buffer + size, 0, 4);
        size = length + 0x1C;
    }
    block = func_00162338(&remote->first);
    result = 0;
    if (block == 0) {
        result = 10;
    }
    if (func_00161F78(&remote->first, block, ctx->buffer, size) != 0) {
        result = 10;
    }
    if (result != 0 && (header->flags & 4)) {
        remote->sequence--;
    }
    return result;
}
/* localdecomp:end func_00167608 */
/* localdecomp:start func_00167738 */
/* A queued record's address, also read as a packet header (as in 00168768). */
typedef union {
    PacketAddress address;
    DmePacketHeader header;
    u32 word;
} Entry_167738;

extern s32 func_00167A40(u8 *, PacketAddress *);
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
/* localdecomp:end func_00167738 */
