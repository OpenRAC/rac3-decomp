#include "common.h"

/* localdecomp:start func_L08_003C3BD8 */
/* Returns 1 if the moby is in state 3. */
s32 func_L08_003C3BD8(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 3;
}
/* localdecomp:end func_L08_003C3BD8 */
