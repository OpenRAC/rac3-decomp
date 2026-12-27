#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "structs/moby.h"

/* localdecomp:start func_L16_004E9558 */
extern s32 D_001DFC40;
__asm__(".extern D_001DFC40, 16");
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);

/*
 * Pulses a moby's color: a sine with the given period (in 60 Hz frames, scaled to 50 Hz) swings
 * each of red, green and blue from its base value by up to its swing, and the color eases 6% of
 * the way there.
 */
void moby_l16_color_pulse_rgb(struct Moby *moby, s32 r, s32 g, s32 b, s32 a, s32 dr, s32 dg, s32 db, s32 period)
{
    s32 period_ticks = (period * 5 + 2) / 6;
    f32 wave = fast_sin((f32)(D_001DFC40 % period_ticks) / (f32)period_ticks * 2.0f * 3.1415927f + -3.1415927f);

    b += (s32)(wave * db) + db / 2;
    g += (s32)(wave * dg) + dg / 2;
    r += (s32)(wave * dr) + dr / 2;
    moby->glow_color = colour_lerp(moby->glow_color, (a << 24) | (b << 16) | (g << 8) | r, 0.060000002f);
}
/* localdecomp:end func_L16_004E9558 */
