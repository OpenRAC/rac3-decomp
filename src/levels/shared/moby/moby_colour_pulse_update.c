#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_0044ABD0 */
extern s32 timer_tick_short(struct MobyColourPulseVars *);
extern void moby_set_colour(void *, s32, s32, s32);
/* Steps a moby's color pulse: fades from the first color to the second, then back, then stops
   with the first color. A second-color channel of 0 leaves that channel unchanged. */
void moby_colour_pulse_update(struct Moby *moby, struct MobyColourPulseVars *pulse) {
    s32 r, g, b;
    f32 duration, progress;
    if (pulse->pulse.timer == 0) return;
    if (timer_tick_short(pulse) != 0) {
        if (pulse->pulse.fading_back != 0) {
            moby_set_colour(moby, pulse->pulse.from[0], pulse->pulse.from[1], pulse->pulse.from[2]);
            return;
        }
        pulse->pulse.fading_back = 1;
        pulse->pulse.timer = (pulse->pulse.fade_out_frames * 5 + 2) / 6;
    }
    if (pulse->pulse.fading_back == 0) {
        duration = (f32)((pulse->pulse.fade_in_frames * 5 + 2) / 6);
        progress = (duration - (f32)pulse->pulse.timer) / duration;
        r = pulse->pulse.to[0] ? (s32)((f32)pulse->pulse.from[0] + (f32)(pulse->pulse.to[0] - pulse->pulse.from[0]) * progress) : pulse->pulse.from[0];
        g = pulse->pulse.to[1] ? (s32)((f32)pulse->pulse.from[1] + (f32)(pulse->pulse.to[1] - pulse->pulse.from[1]) * progress) : pulse->pulse.from[1];
        b = pulse->pulse.to[2] ? (s32)((f32)pulse->pulse.from[2] + (f32)(pulse->pulse.to[2] - pulse->pulse.from[2]) * progress) : pulse->pulse.from[2];
    } else {
        duration = (f32)((pulse->pulse.fade_out_frames * 5 + 2) / 6);
        progress = (duration - (f32)pulse->pulse.timer) / duration;
        r = pulse->pulse.to[0] ? (s32)((f32)pulse->pulse.to[0] + (f32)(pulse->pulse.from[0] - pulse->pulse.to[0]) * progress) : pulse->pulse.from[0];
        g = pulse->pulse.to[1] ? (s32)((f32)pulse->pulse.to[1] + (f32)(pulse->pulse.from[1] - pulse->pulse.to[1]) * progress) : pulse->pulse.from[1];
        b = pulse->pulse.to[2] ? (s32)((f32)pulse->pulse.to[2] + (f32)(pulse->pulse.from[2] - pulse->pulse.to[2]) * progress) : pulse->pulse.from[2];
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
extern s32 moby_is_class_500_to_540(struct Moby *a0);
/* Returns 0 for no moby and 1 if `moby_is_class_500_to_540` rejects it; otherwise whether its class is 0x1F6. */
s32 moby_is_class_1f6(struct Moby *moby) {
    if (moby == 0) return 0;
    if (moby_is_class_500_to_540(moby) != 0) return moby->oclass == 0x1F6;
    return 1;
}
/* localdecomp:end func_L01_0044AEB8 */
