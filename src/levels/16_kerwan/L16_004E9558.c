#include "common.h"

/* localdecomp:start func_L16_004E9558 */
extern s32 D_001DFC40;
__asm__(".extern D_001DFC40, 16");
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);

/* Pulses a moby's color (+0x78): a sine with the given period (in 60 Hz frames, scaled to 50 Hz)
   swings each of red, green and blue from its base value by up to its swing, and the color eases
   6% of the way there. */
void func_L16_004E9558(u8 *moby, s32 r, s32 g, s32 b, s32 a, s32 dr, s32 dg, s32 db, s32 period)
{
    s32 period_ticks = (period * 5 + 2) / 6;
    f32 wave = func_0038D0B0((f32)(D_001DFC40 % period_ticks) / (f32)period_ticks * 2.0f * 3.1415927f + -3.1415927f);

    b += (s32)(wave * db) + db / 2;
    g += (s32)(wave * dg) + dg / 2;
    r += (s32)(wave * dr) + dr / 2;
    *(s32 *)(moby + 0x78) = func_0038DBD8(*(s32 *)(moby + 0x78), (a << 24) | (b << 16) | (g << 8) | r, 0.060000002f);
}
/* localdecomp:end func_L16_004E9558 */
