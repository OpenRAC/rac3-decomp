#include "common.h"

/* localdecomp:start func_L39_00537908 */
extern f32 func_0038DB00(f32, f32);
extern void func_0038DAB8(f32, f32);

/* Turns the angle toward target by at most max_step radians and returns the new angle. */
void func_L39_00537908(f32 angle, f32 target, f32 max_step) {
    f32 diff;
    f32 step;
    f32 c;

    diff = func_0038DB00(target, angle);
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
    func_0038DAB8(angle, step);
}
/* localdecomp:end func_L39_00537908 */
