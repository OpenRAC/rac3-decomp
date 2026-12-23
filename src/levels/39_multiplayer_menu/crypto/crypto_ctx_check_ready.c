#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5D60 */
s32 crypto_ctx_check_method(void);

/* from rac4-decomp's func_003FE5B0, renamed */
/* crypto_ctx_check_ready: Runs crypto_ctx_check_method (which returns its error if it fails), then requires bit 0 of the flags at +0x2C; returns 0x202 when it is clear, otherwise 0.
 * Parameter arg0 is the context. */
s32 crypto_ctx_check_ready(void *ctx) {
    s32 err;
    err = crypto_ctx_check_method();
    if (err != 0) {
        return err;
    }
    err = (*(s32 *)((u8 *)ctx + 0x2C) & 1) ? 0 : 0x202;
    return err;
}
/* localdecomp:end func_L39_004F5D60 */
