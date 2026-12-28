#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

LINKER_REMNANT("asm/levels", func_L18_00457C00);

/* localdecomp:start func_L18_00457C10 */
#include "vu0.h"
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);

/* Eases an angle toward a target: updates the turn speed in the first argument from the angle
   still to go (accelerating, damped, capped at the maximum when that is not zero) so that it
   never overshoots, then adds it to the angle, leaving the sum as the result. */
void angle_spring_step(f32 *turn_speed, f32 angle, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 remaining;
    f32 ratio;
    f32 limit;

    remaining = angle_sub(target, angle);
    ratio = remaining / DEG_TO_RAD(9.0f);
    if (ratio > 1.0f) {
        ratio = 1.0f;
    } else if (ratio < -1.0f) {
        ratio = -1.0f;
    }
    turn_speed[0] = turn_speed[0] + (accel * ratio - damping * turn_speed[0]);
    if (max_speed != 0.0f) {
        if (max_speed < turn_speed[0]) {
            turn_speed[0] = max_speed;
        } else if (turn_speed[0] < -max_speed) {
            turn_speed[0] = -max_speed;
        }
    }
    limit = fabs_asm(remaining);
    if (limit < turn_speed[0]) {
        turn_speed[0] = limit;
    } else if (turn_speed[0] < -limit) {
        turn_speed[0] = -limit;
    }
    angle_add(angle, turn_speed[0]);
}
/* localdecomp:end func_L18_00457C10 */
