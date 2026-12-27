#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005B2610 */
extern s32 mp_rand_us(void);

/* Returns the scale times one minus the square of a random fraction in [0,1) taken from bits 16-27
 * of `mp_rand_us`. */
f32 scale_by_one_minus_random_squared_us(f32 scale) {
    f32 ratio = ((f32)(0xFFF & (mp_rand_us() >> 16))) * (1.0f / 4096.0f);
    f32 result;
    result = ratio * ratio;
    result = 1.0f - result;
    return result * scale;
}
/* localdecomp:end func_L39_005B2610 */
