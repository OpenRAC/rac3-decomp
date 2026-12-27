#include "common.h"
#include "names/levels/level_01.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_003C8DC0 */
/*
 * Classifies a moby's state byte: returns 1 for state 8 or 9, -1 for state 11 and 0 for any other.
 */
s32 veldin_events_check_target_state(struct Moby *moby) {
    u8 state;

    state = moby->state;
    if ((u32) (state - 8) >= 2U) {
        return ((state ^ 0xB) != 0) ? 0 : -1;
    }
    return 1;
}
/* localdecomp:end func_L01_003C8DC0 */
