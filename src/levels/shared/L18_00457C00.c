#include "common.h"

LINKER_REMNANT("asm/levels", func_L18_00457C00);

/* localdecomp:start func_L18_00457C10 */
#include "vu0.h"
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);

/* Eases an angle toward a target: updates the turn speed in the first argument from the angle
   still to go (accelerating, damped, capped at the maximum when that is not zero) so that it
   never overshoots, then adds it to the angle, leaving the sum as the result. */
void func_L18_00457C10(f32 *turn_speed, f32 angle, f32 target, f32 accel, f32 damping, f32 max_speed) {
    f32 remaining;
    f32 ratio;
    f32 limit;

    remaining = func_0038DB00(target, angle);
    ratio = remaining / 0.157079637f;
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
    func_0038DAB8(angle, turn_speed[0]);
}
/* localdecomp:end func_L18_00457C10 */
