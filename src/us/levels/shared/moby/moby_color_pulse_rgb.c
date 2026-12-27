#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004D4108 */
extern s32 D_L01_001DFBC0_004D4108;
extern float fast_sin_us(float);
extern s32 colour_lerp_us(s32, s32, float);

/*
 * Pulses a moby's color: each channel swings around its base value plus half its swing as a sine
 * of the frame counter, and the color moves 5% of the way there on each call.
 */
void moby_color_pulse_rgb_us(struct Moby *m, s32 blue, s32 green, s32 red, s32 alpha, s32 ba, s32 ga, s32 ra, s32 period) {
    float phase;
    float wave;

    phase = (float)(D_L01_001DFBC0_004D4108 % period) / (float)period;
    wave = fast_sin_us((phase + phase) * 3.1415927f + (-3.1415927f));
    red += (s32)(wave * (float)ra) + ra / 2;
    green += (s32)(wave * (float)ga) + ga / 2;
    blue += (s32)(wave * (float)ba) + ba / 2;
    m->glow_color = colour_lerp_us(m->glow_color, (alpha << 24) | (red << 16) | (green << 8) | blue, 0.05f);
}
/* localdecomp:end func_L01_004D4108 */
