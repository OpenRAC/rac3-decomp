#include "common.h"
#include "names/levels/level_21.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003AA338 */
/* Returns 1 when the moby is in substate 0, or in both substate 1 and state 1. */
s32 obani_boss_is_waiting(struct Moby *moby) {
    s32 result;
    u8 substate;

    substate = moby->behavior;
    result = 0;
    if ((substate == 0) || ((substate == 1) && ((moby->state) == substate))) {
        result = 1;
    }
    return result;
}
/* localdecomp:end func_L21_003AA338 */
