#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005B2568 */
extern s32 func_0019D650(void);

/* Returns a random float between minimum and maximum (scaled by a 16-bit random value), with its
 * sign flipped when the low bit of the random value is set. */
f32 rand_range_signed_mp_us(f32 minimum, f32 maximum) {
    f32 result;
    s32 random = func_0019D650();
    result = minimum + ((f32)random * (maximum - minimum) * 0.000030517578f);
    if (random & 1) {
        result = -result;
    }
    return result;
}
/* localdecomp:end func_L39_005B2568 */
