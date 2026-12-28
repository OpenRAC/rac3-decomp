#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L03_00432550 */
/* Steps a spring-damper: scales the velocity *y by c, adds a pull toward the target a with
 * stiffness (b * 0.10471976) squared, adds velocity to *x, and returns the new velocity. */
f32 spring_step_scalar_us(f32 *x, f32 *y, f32 a, f32 b, f32 c) {
    b = b * DEG_TO_RAD(6.0f);
    b = b * b;
    *y = *y * c;
    *y = *y + b * (a - *x);
    *x = *x + *y;
    return *y;
}
/* localdecomp:end func_L03_00432550 */
