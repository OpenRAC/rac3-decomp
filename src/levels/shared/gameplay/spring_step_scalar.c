#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_00435A08 */
/* Advances a damped spring one frame: damps the velocity, accelerates it towards the target and
   moves the value. c scales the damping around 1 and b is a frequency in units of 6 degrees.
   Returns the new velocity. */
f32 spring_step_scalar(f32 *value, f32 *velocity, f32 target, f32 stiffness, f32 damping) {
    damping = (damping - 1.0f) * 1.2f + 1.0f;
    stiffness = stiffness * 0.10471976f;
    stiffness = stiffness * stiffness;
    *velocity = *velocity * damping;
    *velocity = *velocity + stiffness * (target - *value);
    *value = *value + *velocity;
    return *velocity;
}
/* localdecomp:end func_L03_00435A08 */
