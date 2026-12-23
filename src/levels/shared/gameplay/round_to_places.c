#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_0041FE40 */
/* Rounds x to the given number of decimal places, halves going away from zero. */
f32 round_to_places(s32 places, f32 x) {
    s32 scale = 1;
    s32 i;
    f32 factor;
    f32 half_step;

    for (i = 0; i < places; i++) {
        scale *= 10;
    }
    factor = (f32)scale;
    half_step = 1.0f / (factor + factor);
    if (x < 0.0f) {
        half_step = -half_step;
    }
    x += half_step;
    x *= factor;
    x = (f32)(s32)x;
    return x / factor;
}
/* localdecomp:end func_L30_0041FE40 */
