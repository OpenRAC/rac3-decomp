#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166FD8(DmeEndpointState *, u32);
extern s32 func_00167150(void *);
extern s32 func_00166FD8();
extern s32 func_00167150();
/* --- end of declarations from other files --- */

/* localdecomp:start func_00166FD8 */
/* SocketApi (structs/mp_socket.h) as far as the slot at 0x5C, which 0015F840 fills with
   0015FAA8. Adding that slot to SocketApi changes the code gcc 2.96 gives 0014E418. */
typedef struct {
    u8 pad00[0x20];
    s32 (*sendTo)(DmeItem *socket, u32 address, s32 port, const void *data, u32 length, u32 *sent);
    u8 pad24[0x5C - 0x24];
    s32 (*update)(void);
} SocketApi_166FD8;

extern SocketApi_166FD8 *D_001A1B6C;
extern s32 func_00167C58(DmeEndpointState *, DmeRemote *);
extern s32 func_001532E0(DmeTime *timer, u32 *elapsed);
extern s32 func_001532C8(DmeTime *timer);
extern s32 func_001532B0(DmeTime *timer);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00167FF8(DmeEndpointState *);
extern s32 func_001680B8(DmeEndpointState *);

/* Service pass of an endpoint: per remote, its own update, then a 12-byte keep-alive header
   every 5 s in state 12; the send queue at its interval; the socket layer; then receive. */
s32 func_00166FD8(DmeEndpointState *ctx, u32 time) {
    DmePacketHeader header;
    u32 elapsed;
    u32 sent = 0;
    DmeRemote *remote;
    u32 i = 0;
    s32 result;

    if (ctx == 0)
        return 2;
    remote = ctx->entries;
    for (i = 0; i < ctx->count; i++, remote++) {
        if (remote->state != 0) {
            result = func_00167C58(ctx, remote);
            if (result != 0)
                return result;
        }
        if (remote->state == 12) {
            func_001532E0(&remote->timer, &elapsed);
            if (elapsed > 5000) {
                func_0011D534(&header, 0, sizeof(header));
                header.id = remote->value;
                header.channel = ctx->slot.playerId;
                D_001A1B6C->sendTo(ctx->handle, remote->destination, remote->channel, &header,
                                   sizeof(header), &sent);
                func_001532C8(&remote->timer);
            }
        }
    }
    if (ctx->queue.data != 0) {
        func_001532E0(&ctx->timer, &elapsed);
        if (elapsed >= ctx->interval) {
            result = func_00167FF8(ctx);
            if (result != 0)
                return result;
            func_001532B0(&ctx->timer);
        }
    }
    D_001A1B6C->update();
    return func_001680B8(ctx);
}
/* localdecomp:end func_00166FD8 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00167150);
