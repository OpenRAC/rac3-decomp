#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_16.h"

/* localdecomp:start func_L16_004E5618 */
extern s32 D_L16_001DFC40_004E5618;
__asm__(".extern D_L16_001DFC40_004E5618, 16");
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x78];
    /* 0x78 */ s32 color;
} MobyL16ColorPulseRgbObj;


/*
 * Pulses a moby's color: each channel swings around its base value plus half its swing as a sine
 * of the frame counter, and the color moves 5% of the way there on each call.
 */
void moby_l16_color_pulse_rgb_us(MobyL16ColorPulseRgbObj *obj, s32 r, s32 g, s32 b, s32 a, s32 dr, s32 dg, s32 db, s32 period)
{
    s32 n = period;
    f32 s = fast_sin_us((f32)(D_L16_001DFC40_004E5618 % n) / (f32)n * 2.0f * 3.1415927f + -3.1415927f);

    b += (s32)(s * db) + db / 2;
    g += (s32)(s * dg) + dg / 2;
    r += (s32)(s * dr) + dr / 2;
    obj->color = colour_lerp_us(obj->color, (a << 24) | (b << 16) | (g << 8) | r, 0.05f);
}
/* localdecomp:end func_L16_004E5618 */
