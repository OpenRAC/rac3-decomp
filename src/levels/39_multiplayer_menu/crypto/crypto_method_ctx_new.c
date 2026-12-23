#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004E2D20 */
extern void *CRYPTO_malloc(s32);
extern u8 crypto_default_ctx_method[];

/* crypto_method_ctx_new: Allocate an owned method context with empty attribute and algorithm
 * slots. Return null on failure. */
void *crypto_method_ctx_new(void) {
    u8 *ctx = CRYPTO_malloc(0x10);
    if (ctx != 0) {
        *(s32 *)(ctx + 0xC) = 1;
        *(s32 *)ctx = (s32)crypto_default_ctx_method;
        *(s32 *)(ctx + 4) = 0;
        *(s32 *)(ctx + 8) = 0;
        return ctx;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2D20 */
