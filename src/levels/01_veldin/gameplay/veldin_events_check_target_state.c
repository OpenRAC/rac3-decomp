#include "common.h"
#include "names/levels/level_01.h"

/* localdecomp:start func_L01_003C8DC0 */
/* Classifies a moby's state byte (+0x20): returns 1 for state 8 or 9, -1 for state 11 and 0 for
   any other. */
s32 veldin_events_check_target_state(void *moby) {
    u8 state;

    state = *(u8 *)((u8 *)moby + 0x20);
    if ((u32) (state - 8) >= 2U) {
        return ((state ^ 0xB) != 0) ? 0 : -1;
    }
    return 1;
}
/* localdecomp:end func_L01_003C8DC0 */
