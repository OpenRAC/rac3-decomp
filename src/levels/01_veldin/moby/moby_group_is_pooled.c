#include "common.h"
#include "names/levels/level_01.h"

/* localdecomp:start func_L01_0043B960 */
extern s32 moby_group_pool_start;
/* Returns 1 if the group index is not 0xFF (none) and is at least the value at `moby_group_pool_start`,
   else 0. */
s32 moby_group_is_pooled(s32 group) {
    if (group == 0xFF) return 0;
    return group >= moby_group_pool_start;
}
/* localdecomp:end func_L01_0043B960 */
