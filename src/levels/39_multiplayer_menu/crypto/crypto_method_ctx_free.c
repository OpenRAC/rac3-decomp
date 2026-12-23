#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E2D68 */
typedef struct {
    void *init;
    void (*cleanup)(void *);
} CryptoCtxMethod;
typedef struct {
    CryptoCtxMethod *method;
    void *attributes;
    s32 state;
    s32 flags;
} CryptoMethodContext;
extern void crypto_attrs_free(void *);
extern void CRYPTO_free(void *);

/* crypto_method_ctx_free: Run method cleanup on ctx, free its attributes and release the wrapper
 * if owned. */
void crypto_method_ctx_free(CryptoMethodContext *ctx) {
    if (ctx->method != 0) {
        ctx->method->cleanup(ctx);
    }
    if (ctx->attributes != 0) {
        crypto_attrs_free(ctx->attributes);
    }
    if (ctx->flags & 1) {
        CRYPTO_free(ctx);
    }
}
/* localdecomp:end func_L39_004E2D68 */
