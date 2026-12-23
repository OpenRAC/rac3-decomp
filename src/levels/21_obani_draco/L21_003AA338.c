#include "common.h"

/* localdecomp:start func_L21_003AA338 */
/* Returns 1 when the moby is in substate 0, or in both substate 1 and state 1. */
s32 func_L21_003AA338(void *moby) {
    s32 result;
    u8 substate;

    substate = *(u8 *)((u8 *)moby + 0x95);
    result = 0;
    if ((substate == 0) || ((substate == 1) && ((*(u8 *)((u8 *)moby + 0x20)) == substate))) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L21_003AA338 */
