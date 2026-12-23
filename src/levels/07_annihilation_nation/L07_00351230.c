#include "common.h"

/* localdecomp:start func_L07_00351230 */
/* Returns whether the moby is in state 7. */
s32 func_L07_00351230(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 7;
}
/* localdecomp:end func_L07_00351230 */
