#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_0044ABD0 */
extern s32 timer_tick_short(u8 *);
extern void moby_set_colour(void *, s32, s32, s32);
/* Steps a moby's color pulse: fades from the first color to the second, then back, then stops
   with the first color. A second-color channel of 0 leaves that channel unchanged. */
void moby_colour_pulse_update(void *moby, u8 *pulse) {
    s32 r, g, b;
    f32 duration, progress;
    if (*(s16 *)pulse == 0) return;
    if (timer_tick_short(pulse) != 0) {
        if (*(s16 *)(pulse + 2) != 0) {
            moby_set_colour(moby, pulse[4], pulse[5], pulse[6]);
            return;
        }
        *(s16 *)(pulse + 2) = 1;
        *(s16 *)pulse = (*(s16 *)(pulse + 0xE) * 5 + 2) / 6;
    }
    if (*(s16 *)(pulse + 2) == 0) {
        duration = (f32)((*(s16 *)(pulse + 0xC) * 5 + 2) / 6);
        progress = (duration - (f32)*(s16 *)pulse) / duration;
        r = pulse[7] ? (s32)((f32)pulse[4] + (f32)(pulse[7] - pulse[4]) * progress) : pulse[4];
        g = pulse[8] ? (s32)((f32)pulse[5] + (f32)(pulse[8] - pulse[5]) * progress) : pulse[5];
        b = pulse[9] ? (s32)((f32)pulse[6] + (f32)(pulse[9] - pulse[6]) * progress) : pulse[6];
    } else {
        duration = (f32)((*(s16 *)(pulse + 0xE) * 5 + 2) / 6);
        progress = (duration - (f32)*(s16 *)pulse) / duration;
        r = pulse[7] ? (s32)((f32)pulse[7] + (f32)(pulse[4] - pulse[7]) * progress) : pulse[4];
        g = pulse[8] ? (s32)((f32)pulse[8] + (f32)(pulse[5] - pulse[8]) * progress) : pulse[5];
        b = pulse[9] ? (s32)((f32)pulse[9] + (f32)(pulse[6] - pulse[9]) * progress) : pulse[6];
    }
    moby_set_colour(moby, r, g, b);
}
/* localdecomp:end func_L01_0044ABD0 */

/* localdecomp:start func_L01_0044AE78 */
#include "vu0.h"
/* Wraps an angle into [-pi, pi). The whole turns are removed by truncating towards zero, so an
   angle below -pi stays below it. */
f32 angle_wrap(f32 angle) {
    f32 whole;
    angle = (angle + 3.1415927f) / 6.2831855f;
    whole = cvtsw_asm(cvtws_asm(angle));
    whole = angle - whole;
    angle = whole * 6.2831855f;
    return angle - 3.1415927f;
}
/* localdecomp:end func_L01_0044AE78 */

/* localdecomp:start func_L01_0044AEB8 */
extern s32 moby_is_class_500_to_540(u8 *a0);
/* Returns 0 for no moby and 1 if `moby_is_class_500_to_540` rejects it; otherwise whether its class is 0x1F6. */
s32 func_L01_0044AEB8(u8 *moby) {
    if (moby == 0) return 0;
    if (moby_is_class_500_to_540(moby) != 0) return *(s16 *)(moby + 0xAA) == 0x1F6;
    return 1;
}
/* localdecomp:end func_L01_0044AEB8 */
