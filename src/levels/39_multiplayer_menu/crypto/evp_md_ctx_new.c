#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/evp_md_ctx_new.h"

/* localdecomp:start func_L39_004DE940 */
typedef struct EvpMdCtx {
    s32 method;
    s32 f4;
    s32 state_size;
    s32 state;
} EvpMdCtx;

extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 evp_md_ctx_set_data_size(void *);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* evp_md_ctx_new: Allocate a digest context with no method or state and return it or zero. */
s32 evp_md_ctx_new(void) {
    void *storage;
    EvpMdCtx *ctx;

    storage = CRYPTO_malloc(0x10);
    ctx = storage;
    if (ctx != 0) {
        ctx->method = 0;
        ctx->state = 0;
        ctx->state_size = 0;
        if (evp_md_ctx_set_data_size(ctx) != 0) {
            return (s32)ctx;
        }
    }
    if (storage != 0) {
        CRYPTO_free(storage);
    }
    ERR_put_error(6, 0x75, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004DE940 */

/* localdecomp:start func_L39_004DE9B8 */
extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *);

typedef struct EvpMdCtxFreeView_004DE9B8 {
    s32 method;
    s32 f4;
    s32 len;
    void *buf;
} EvpMdCtxFreeView_004DE9B8;

/* evp_md_ctx_free: Wipe the private digest buffer if allocated and free it and ctx. */
void evp_md_ctx_free(EvpMdCtxFreeView_004DE9B8 *ctx) {
    if (ctx->buf != 0) {
        mp_memset(ctx->buf, 0, ctx->len);
        CRYPTO_free(ctx->buf);
    }
    CRYPTO_free(ctx);
}
/* localdecomp:end func_L39_004DE9B8 */
