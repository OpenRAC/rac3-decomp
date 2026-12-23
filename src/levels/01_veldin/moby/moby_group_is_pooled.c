#include "common.h"

/* localdecomp:start func_L01_0043B960 */
extern s32 D_L01_001E005C;
/* Returns 1 if the group index is not 0xFF (none) and is at least the value at D_L01_001E005C,
   else 0. */
s32 func_L01_0043B960(s32 group) {
    if (group == 0xFF) return 0;
    return group >= D_L01_001E005C;
}
/* localdecomp:end func_L01_0043B960 */
