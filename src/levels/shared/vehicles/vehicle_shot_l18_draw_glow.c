#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L18_00323B20 */
extern void fx_glow_random_roll(u8 *, s32, s32);

/* Draw callback: draws a glow at the moby's position unless it is being removed. */
void vehicle_shot_l18_draw_glow(u8 *moby) {
    if (moby != 0 && moby[32] != 254 && moby[32] != 253) {
        fx_glow_random_roll(moby + 16, 0x305080, 1);
    }
}
/* localdecomp:end func_L18_00323B20 */
