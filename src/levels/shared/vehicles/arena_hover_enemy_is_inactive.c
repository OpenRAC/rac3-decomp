#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_003BCDC0 */
/* Returns 1 when the moby's state is 1. */
s32 arena_hover_enemy_is_inactive(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 1;
}
/* localdecomp:end func_L07_003BCDC0 */
