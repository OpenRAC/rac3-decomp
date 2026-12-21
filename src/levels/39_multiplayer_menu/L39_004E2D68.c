#include "common.h"

/* localdecomp:start func_L39_004E2D68 */
typedef struct {
    void *init;
    void (*cleanup)(void *);
} KeyMethod_004E2D68;
typedef struct {
    KeyMethod_004E2D68 *method;
    void *attributes;
    s32 state;
    s32 flags;
} MethodContext_004E2D68;
extern void func_L39_004E47F8(void *);
extern void func_L39_004BEF28(void *);

/* crypto_method_ctx_free: Run method cleanup on ctx, free its attributes and release the wrapper
 * if owned. */
void func_L39_004E2D68(MethodContext_004E2D68 *ctx) {
    if (ctx->method != 0) {
        ctx->method->cleanup(ctx);
    }
    if (ctx->attributes != 0) {
        func_L39_004E47F8(ctx->attributes);
    }
    if (ctx->flags & 1) {
        func_L39_004BEF28(ctx);
    }
}
/* localdecomp:end func_L39_004E2D68 */
