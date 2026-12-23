#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005B4398 */
s32 mp_rand();

/* Returns a random integer from 0 to n - 1. */
s32 rand_below_mp(s32 n) {
    return mp_rand() % n;
}
/* localdecomp:end func_L39_005B4398 */

/* localdecomp:start func_L39_005B43C8 */
s32 mp_rand();

/* Returns a random integer from min to max, both included. */
s32 rand_int_mp(s32 min, s32 max) {
    return (mp_rand() % (s32) ((max - min) + 1)) + min;
}
/* localdecomp:end func_L39_005B43C8 */

/* localdecomp:start func_L39_005B4410 */
s32 mp_rand();

/* Returns a random float from min up to max. */
f32 rand_range_mp(f32 min, f32 max) {
    return min + ((f32) mp_rand() * (max - min) * 0.000030517578f);
}
/* localdecomp:end func_L39_005B4410 */

/* localdecomp:start func_L39_005B4468 */
s32 mp_rand();

/* Returns a random float from min up to max, negated when the random draw is odd. */
f32 rand_range_signed_mp(f32 min, f32 max) {
    f32 result;
    s32 draw;

    draw = mp_rand();
    result = min + ((f32) draw * (max - min) * 0.000030517578f);
    if (draw & 1) {
        result = -result;
    }
    return result;
}
/* localdecomp:end func_L39_005B4468 */
