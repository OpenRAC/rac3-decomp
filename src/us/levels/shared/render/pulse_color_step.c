#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

/* NTSC-U version of `pulse_color_step`. Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667. */
/* localdecomp:start func_L39_005FD580 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(f32, s32, s32);

/* Advances a pulsing highlight: increments a counter capped at 20, steps an angle with angle_add,
 * and returns a colour from colour_lerp between two blues using the sine of the angle (fixed
 * 0x600000FF when flag is set). */
s32 pulse_color_step_us(f32 dt, f32 *a, s32 *cnt, s32 flag) {
    s32 r;
    u32 c, c0, c1;
    *cnt += 1;
    if (*cnt > 20) {
        *cnt = 20;
    }
    *a = angle_add_us(*a, dt * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    c = (*cnt * 5) << 24;
    c0 = c | 0xFF0F;
    c1 = c | 0xFFFFFF;
    r = colour_lerp_us(fast_sin_us(*a) * 0.5f + 0.5f, c0, c1);
    if (flag) {
        r = 0x600000FF;
    }
    return r;
}
/* localdecomp:end func_L39_005FD580 */
