/* Near miss of func_001694D8 (src/mp_core/1694D8.c, flags @ee296 @newas -O2 -G0): 4 diff
   (tools/check.py --target mp_core).
   What differs: the order of the first header stores. Retail loads peer->type, remote->value,
   the player id, then stores id, flags, channel, length; this C stores length first and loads
   the player id before peer->type. All 120 orders of the five header/reply assignments were
   compiled (best 4 diff, this one), and about 170 orders with the sequence store among them
   (no better). The rest matches: the five-byte reply with its unaligned value, the copies into
   ctx->buffer, and the result (12 on a short send, 16 on an error) with one return. */
#include "structs/mp_dme_item.h"

extern void *func_0011D380(void *dst, const void *src, u32 size);

/* The five-byte connect reply: the peer's type and its value, unaligned. */
typedef struct {
    u8 type;
    u8 value[4];
} Reply_1694D8;

/* DmeHandshakeApi (structs/mp_dme_item.h) with the cipher entry at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    u32 (*encrypt)(s32, s32, u8 *, u32);
} CipherApi_1694D8;

extern CipherApi_1694D8 *D_001A1DE0;
extern SocketApi *D_001A1B6C;
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
extern s32 func_001658B8(void);

s32 func_001694D8(DmeEndpointState *ctx, DmeRemote *remote, DmePeerInfo *peer) {
    DmePacketHeader header;
    Reply_1694D8 reply;
    u32 key = 0;
    u32 sent = 0;
    s32 result;
    s32 length;
    s32 error;

    header.flags = 0x20;
    header.channel = ctx->slot.playerId;
    header.id = remote->value;
    header.length = 5;
    reply.type = peer->type;
    header.sequence = 0;
    __builtin_memcpy(reply.value, &peer->value, 4);
    result = func_00167608(ctx, remote, &header, (s32)&reply, 5);
    if (result != 0) {
        __builtin_memcpy(ctx->buffer, &header, sizeof(header));
        if (func_001658B8() == 1) {
            length = 0x15;
            key = D_001A1DE0->encrypt(-1, remote->handle, (u8 *)&reply, 5);
            __builtin_memcpy(ctx->buffer + 0xC, &reply, 5);
            __builtin_memcpy(ctx->buffer + 0x11, &key, 4);
        } else {
            length = 0x11;
            __builtin_memcpy(ctx->buffer + 0xC, &reply, 5);
        }
        error = D_001A1B6C->sendTo(ctx->handle, remote->destination, remote->channel, ctx->buffer,
                                   length, &sent);
        if (sent != length) {
            result = 12;
        }
        if (error) {
            result = 16;
        }
    }
    return result;
}
