#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00176300(PeerState *);
/* --- end of declarations from other files --- */

extern PeerTransportApi *D_001A1B78;
extern PeerResourceApi *D_001A1B88;
extern PeerLink *func_00179080(void *);
extern PeerLink *func_00177348(PeerState *, PeerLink *);
extern void func_00179028(PeerLink *);
extern void func_00177F18(PeerState *, u32);
extern void func_0017B898(void *);
extern s32 func_001521C0(void *);

/* localdecomp:start func_00176300 */
void func_00176300(PeerState *ctx) {
    if (!ctx) {
        return;
    }

    while (ctx->channels) {
        func_00179028(func_00177348(ctx, func_00179080(ctx->channels)));
    }
    while (ctx->entries) {
        func_00177F18(ctx, ctx->entries->payload.params.id);
    }
    if (ctx->resource) {
        func_0017B898(ctx->resource);
        ctx->resource = 0;
    }
    if (ctx->handle) {
        D_001A1B78->release(ctx->handle);
        ctx->handle = 0;
    }
    if (ctx->buffers[0]) {
        D_001A1B88->releaseBuffer(ctx->buffers[0]);
        ctx->buffers[0] = 0;
    }
    if (ctx->buffers[1]) {
        D_001A1B88->releaseBuffer(ctx->buffers[1]);
        ctx->buffers[1] = 0;
    }
    if (ctx->buffers[2]) {
        D_001A1B88->releaseBuffer(ctx->buffers[2]);
        ctx->buffers[2] = 0;
    }
    if (ctx->buffers[3]) {
        D_001A1B88->releaseBuffer(ctx->buffers[3]);
        ctx->buffers[3] = 0;
    }
    if (ctx->buffers[4]) {
        D_001A1B88->releaseBuffer(ctx->buffers[4]);
        ctx->buffers[4] = 0;
    }
    if (ctx->buffers[5]) {
        D_001A1B88->releaseBuffer(ctx->buffers[5]);
        ctx->buffers[5] = 0;
    }
    ctx->flags = 0;
    func_001521C0(&ctx);
}
/* localdecomp:end func_00176300 */
