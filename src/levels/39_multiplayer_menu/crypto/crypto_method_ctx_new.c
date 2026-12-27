#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004E2D20 */
extern struct CryptoMethodCtxRecord *CRYPTO_malloc(s32);
extern u8 crypto_default_ctx_method[];

/*
 * Allocate an owned method context with empty attribute and algorithm slots. Return null on
 * failure.
 */
struct CryptoMethodCtxRecord *crypto_method_ctx_new(void) {
    struct CryptoMethodCtxRecord *ctx = CRYPTO_malloc(0x10);
    if (ctx != 0) {
        ctx->unk_0C = 1;
        ctx->unk_00 = (s32)crypto_default_ctx_method;
        ctx->unk_04 = 0;
        ctx->unk_08 = 0;
        return ctx;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2D20 */
