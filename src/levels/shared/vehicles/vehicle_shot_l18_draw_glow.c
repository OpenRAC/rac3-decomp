#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L18_00323B20 */
extern void fx_glow_random_roll(u8 *, s32, s32);

/* Draw callback: draws a glow at the moby's position unless it is being removed. */
void vehicle_shot_l18_draw_glow(struct Moby *moby) {
    if (moby != 0 && moby->state != 254 && moby->state != 253) {
        fx_glow_random_roll(&moby->position, 0x305080, 1);
    }
}
/* localdecomp:end func_L18_00323B20 */
