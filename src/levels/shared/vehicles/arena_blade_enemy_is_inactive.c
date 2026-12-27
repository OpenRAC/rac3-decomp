#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BEAB0 */
/* Returns 1 when the moby's state is 1. */
s32 arena_blade_enemy_is_inactive(struct Moby *moby) {
    return (moby->state) == 1;
}
/* localdecomp:end func_L07_003BEAB0 */
