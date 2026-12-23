#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/math/rand_angle_mp.h"


/* localdecomp:start func_L39_005B44C8 */
/* m2c3 */
s32 mp_rand();                                  /* extern */

/* Returns a random angle in radians from -pi up to pi. */
f32 rand_angle_mp(void) {
    return (f32) (mp_rand() - 0x4000) * 3.1415927f * 0.000061035156f;
}
/* localdecomp:end func_L39_005B44C8 */
