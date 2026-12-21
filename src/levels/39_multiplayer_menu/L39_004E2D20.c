#include "common.h"

/* localdecomp:start func_L39_004E2D20 */
extern void *func_L39_004BEED8(s32);
extern u8 D_0046D2B0[];

/* crypto_method_ctx_new: Allocate an owned method context with empty attribute and algorithm
 * slots. Return null on failure. */
void *func_L39_004E2D20(void) {
    u8 *ctx = func_L39_004BEED8(0x10);
    if (ctx != 0) {
        *(s32 *)(ctx + 0xC) = 1;
        *(s32 *)ctx = (s32)D_0046D2B0;
        *(s32 *)(ctx + 4) = 0;
        *(s32 *)(ctx + 8) = 0;
        return ctx;
    }
    return 0;
}
/* localdecomp:end func_L39_004E2D20 */
