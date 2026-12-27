#include "common.h"
#include "names/frontbin.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */

/* localdecomp:start func_003BD7A0 */
extern s32 level_frame_counter;
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
/*
 * Pulses a moby's color: each channel oscillates around its base value plus half its swing as a
 * sine of the frame counter, and the color moves 6% of the way there on each call. The period is
 * given in 60 Hz frames and scaled by 5/6 for PAL.
 */
void moby_pulse_color(struct Moby *moby, s32 red, s32 green, s32 blue, s32 alpha, s32 red_swing, s32 green_swing, s32 blue_swing, s32 period) {
    s32 pal_period = (period * 5 + 2) / 6;
    f32 wave = fast_sin(((f32)(level_frame_counter % pal_period) / (f32)pal_period) * 2.0f * 3.1415927f + -3.1415927f);
    blue += (s32)(wave * blue_swing) + blue_swing / 2;
    green += (s32)(wave * green_swing) + green_swing / 2;
    red += (s32)(wave * red_swing) + red_swing / 2;
    moby->glow_color = colour_lerp(moby->glow_color, (alpha << 24) | (blue << 16) | (green << 8) | red, 0.06000000238418579f);
}
/* localdecomp:end func_003BD7A0 */
