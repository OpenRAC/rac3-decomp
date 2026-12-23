#include "common.h"

/* localdecomp:start func_L20_003D6AE0 */
extern s32 func_L01_0044E1B8(void *, f32);

/* Returns 1 if the moby's animation has just passed frame 112, 120, 128, 136 or 144 (the boss's
   first set of shot timings). */
s32 func_L20_003D6AE0(void *moby) {
    if (func_L01_0044E1B8(moby, 112.0f) || func_L01_0044E1B8(moby, 120.0f) ||
        func_L01_0044E1B8(moby, 128.0f) || func_L01_0044E1B8(moby, 136.0f) ||
        func_L01_0044E1B8(moby, 144.0f)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003D6AE0 */

/* localdecomp:start func_L20_003D6B78 */
extern s32 func_L01_0044E1B8(void *, f32);

/* Returns 1 if the moby's animation has just passed frame 116, 124, 132 or 140 (the boss's
   second set of shot timings, between the first set's). */
s32 func_L20_003D6B78(void *moby) {
    if (func_L01_0044E1B8(moby, 116.0f) || func_L01_0044E1B8(moby, 124.0f) ||
        func_L01_0044E1B8(moby, 132.0f) || func_L01_0044E1B8(moby, 140.0f)) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L20_003D6B78 */
