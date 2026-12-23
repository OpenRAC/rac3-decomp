#include "common.h"

/* localdecomp:start func_L07_003BEAB0 */
/* Returns 1 when the moby's state is 1. */
s32 func_L07_003BEAB0(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 1;
}
/* localdecomp:end func_L07_003BEAB0 */
