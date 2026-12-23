#include "common.h"


/* localdecomp:start func_L39_005B44C8 */
/* m2c3 */
s32 func_19D510();                                  /* extern */

/* Returns a random angle in radians from -pi up to pi. */
f32 func_L39_005B44C8(void) {
    return (f32) (func_19D510() - 0x4000) * 3.1415927f * 0.000061035156f;
}
/* localdecomp:end func_L39_005B44C8 */
