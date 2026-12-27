#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004F5D60 */
s32 crypto_ctx_check_method(void);

/* from rac4-decomp's func_003FE5B0, renamed */
/*
 * Runs crypto_ctx_check_method (which returns its error if it fails), then requires bit 0 of the
 * flags; returns 0x202 when it is clear, otherwise 0. Parameter arg0 is the context.
 */
s32 crypto_ctx_check_ready(struct AlgObjCallMethod14Rec *ctx) {
    s32 err;
    err = crypto_ctx_check_method();
    if (err != 0) {
        return err;
    }
    err = (ctx->unk_2C & 1) ? 0 : 0x202;
    return err;
}
/* localdecomp:end func_L39_004F5D60 */
