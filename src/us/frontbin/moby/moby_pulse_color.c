#include "common.h"
#include "names/us/frontbin.h"
#include "structs/moby.h"

/* NTSC-U version of `moby_pulse_color`: uses the period in 60 Hz frames. */
/* localdecomp:start func_U_003B82C0 */

extern s32 level_frame_counter_us;
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);

/*
 * Pulses a moby's color: each channel swings around its base value plus half its swing as a sine
 * of the frame counter, and the color moves 5% of the way there on each call.
 */
void front_moby_pulse_color_us(struct Moby *p, s32 b, s32 g, s32 r, s32 a, s32 db, s32 dg, s32 dr, s32 period) {
    f32 v = fast_sin(((f32)(level_frame_counter_us % period) / (f32)period) * 2.0f * 3.1415927f + -3.1415927f);
    r += (s32)(v * dr) + dr / 2;
    g += (s32)(v * dg) + dg / 2;
    b += (s32)(v * db) + db / 2;
    p->glow_color = colour_lerp(p->glow_color, (a << 24) | (r << 16) | (g << 8) | b, 0.05f);
}
/* localdecomp:end func_U_003B82C0 */
