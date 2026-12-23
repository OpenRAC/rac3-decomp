#include "common.h"

/* localdecomp:start func_L32_00349958 */
extern f32 func_L32_00348900(u8 *);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 D_L32_001DD000;
__asm__(".extern D_L32_001DD000, 4");

/* Eases the moby's animation speed towards the rate that would reach animation frame f in a1
   ticks, limited to 0 to 2. Always returns 0. */
s32 func_L32_00349958(u8 *moby, s32 ticks, f32 frame) {
    f32 remaining = frame - func_L32_00348900(moby);
    f32 speed;

    remaining = remaining + remaining;
    speed = remaining / (f32)ticks;
    if (speed > 2.0f) {
        speed = 2.0f;
    } else if (speed < 0.0f) {
        speed = 0.0f;
    }
    func_003C4138((f32 *)(moby + 0x48), speed, D_L32_001DD000);
    return 0;
}
/* localdecomp:end func_L32_00349958 */
