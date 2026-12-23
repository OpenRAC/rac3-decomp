#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001dfb40.h"

/* localdecomp:start func_L01_004D7DC8 */
extern s32 frame_counter;
extern float fast_sin(float);
extern s32 colour_lerp(s32, s32, float);

/* Pulses a moby's color: a sine over `period` (given in 60 Hz frames, scaled to 50 Hz) swings
   each channel around the base value plus half the swing, and the moby's color at +0x78 eases 6%
   of the way there. */
void moby_color_pulse_rgb(u8 *moby, s32 red_base, s32 green_base, s32 blue_base, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) {
    float phase;
    float wave;

    period = (period * 5 + 2) / 6;
    phase = (float)(frame_counter % period) / (float)period;
    wave = fast_sin((phase + phase) * 3.1415927f + (-3.1415927f));
    blue_base += (s32)(wave * (float)blue_swing) + blue_swing / 2;
    green_base += (s32)(wave * (float)green_swing) + green_swing / 2;
    red_base += (s32)(wave * (float)red_swing) + red_swing / 2;
    *(s32 *)(moby + 0x78) = colour_lerp(*(s32 *)(moby + 0x78), (alpha << 24) | (blue_base << 16) | (green_base << 8) | red_base, 0.060000002f);
}
/* localdecomp:end func_L01_004D7DC8 */
