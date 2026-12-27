#include "common.h"
#include "names/levels/level_07.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00351230 */
/* Returns whether the moby is in state 7. */
s32 arena_enemy_161e_is_inactive(struct Moby *moby) {
    return (moby->state) == 7;
}
/* localdecomp:end func_L07_00351230 */
