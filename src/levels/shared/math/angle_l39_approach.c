#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00537908 */
extern f32 angle_sub(f32, f32);
extern void angle_add(f32, f32);

/* Turns the angle toward target by at most max_step radians and returns the new angle. */
void angle_l39_approach(f32 angle, f32 target, f32 max_step) {
    f32 diff;
    f32 step;
    f32 c;

    diff = angle_sub(target, angle);
    step = max_step;
    if (!(0.0f < diff)) {
        step = -step;
    }
    c = __builtin_fabsf(diff);
    if (c < step) {
        step = c;
    } else if (step < -c) {
        step = -c;
    }
    angle_add(angle, step);
}
/* localdecomp:end func_L39_00537908 */
