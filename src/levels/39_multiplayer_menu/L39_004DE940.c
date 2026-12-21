#include "common.h"

/* localdecomp:start func_L39_004DE940 */
typedef struct EvpMdCtxNewView_004DE940 {
    s32 method;
    s32 f4;
    s32 state_size;
    s32 state;
} EvpMdCtxNewView_004DE940;

extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_00505068(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* evp_md_ctx_new: Allocate a digest context with no method or state and return it or zero. */
s32 func_L39_004DE940(void) {
    void *storage;
    EvpMdCtxNewView_004DE940 *ctx;

    storage = func_L39_004BEED8(0x10);
    ctx = storage;
    if (ctx != 0) {
        ctx->method = 0;
        ctx->state = 0;
        ctx->state_size = 0;
        if (func_L39_00505068(ctx) != 0) {
            return (s32)ctx;
        }
    }
    if (storage != 0) {
        func_L39_004BEF28(storage);
    }
    func_L39_004BC6C8(6, 0x75, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DE940 */

/* localdecomp:start func_L39_004DE9B8 */
extern void func_11D534(void *, s32, s32);
extern void func_L39_004BEF28(void *);

typedef struct EvpMdCtxFreeView_004DE9B8 {
    s32 method;
    s32 f4;
    s32 len;
    void *buf;
} EvpMdCtxFreeView_004DE9B8;

/* evp_md_ctx_free: Wipe the private digest buffer if allocated and free it and ctx. */
void func_L39_004DE9B8(EvpMdCtxFreeView_004DE9B8 *ctx) {
    if (ctx->buf != 0) {
        func_11D534(ctx->buf, 0, ctx->len);
        func_L39_004BEF28(ctx->buf);
    }
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_004DE9B8 */
