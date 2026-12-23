#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_004485E0 */
extern f32 func_0038DB00(f32, f32);

/* Returns the angle from pos to target. With a non-zero direction the result must turn that way,
   going the long way round if need be, but differences within 0.1 degree count as 0. */
f32 func_L01_004485E0(f32 target, f32 angle, u8 *direction) {
    f32 difference = func_0038DB00(target, angle);

    if (direction == 0 || difference * (f32)(s32)direction > 0.0f) {
        return difference;
    }
    if (fabs_asm(difference) <= 0.0017453292f) {
        return 0.0f;
    }
    if (difference > 0.0f) {
        return difference - 6.2831855f;
    }
    return difference + 6.2831855f;
}
/* localdecomp:end func_L01_004485E0 */

/* localdecomp:start func_L01_00448690 */
extern f32 func_L01_004485E0(f32, f32, u8 *);
extern f32 func_0038DAB8(f32, f32);

/* Turns an angle towards a target by at most lim, in the given direction (0 for the shortest
   way). */
void func_L01_00448690(f32 *angle, u8 *direction, f32 target, f32 max_step)
{
    f32 step = func_L01_004485E0(target, *angle, direction);

    if (max_step < step) {
        step = max_step;
    } else if (step < -max_step) {
        step = -max_step;
    }
    *angle = func_0038DAB8(*angle, step);
    func_L01_004485E0(target, *angle, direction);
}
/* localdecomp:end func_L01_00448690 */

/* localdecomp:start func_L01_00448728 */
extern f32 func_L01_004485E0(f32, f32, u8 *);
extern void func_L01_00448148(f32 *vel, f32 d, f32 a, f32 b, f32 c);
extern f32 func_0038DAB8(f32 a, f32 b);
/* Springs an angle towards target with a turn rate and returns the angle left, snapping within
   1% of the cap. Mode 2 picks the direction that passes through zero when target and angle have
   opposite signs. */
f32 func_L01_00448728(f32 *angle, f32 *rate, s32 direction, f32 target, f32 gain, f32 damping, f32 cap) {
    f32 left;

    if (direction == 2) {
        if ((target > 0.0f && *angle < 0.0f) || (target < 0.0f && *angle > 0.0f)) {
            if (target < 0.0f) {
                direction = -1;
            } else {
                direction = 1;
            }
        } else {
            direction = 0;
        }
    }
    func_L01_00448148(rate, ((f32 (*)(f32 target, f32 angle, s32 direction))func_L01_004485E0)(target, *angle, direction), gain, damping, cap);
    *angle = func_0038DAB8(*angle, *rate);
    left = ((f32 (*)(f32 target, f32 angle, s32 direction))func_L01_004485E0)(target, *angle, direction);
    if (fabs_asm(left) < cap * 0.01f) {
        *angle = target;
        *rate = 0.0f;
        return *rate;
    }
    return left;
}
/* localdecomp:end func_L01_00448728 */

LINKER_REMNANT("asm/levels", func_L01_00448888);

/* localdecomp:start func_L01_00448890 */
#include "vu0.h"
extern f32 func_L01_004485E0(f32, f32, u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_003C4138(f32 *, f32, f32);
extern void func_L01_00448690(f32 *, u8 *, f32, f32);

/* angle_approach: turns *angle towards goal, speeding *rate up and easing it to a stop. */
f32 func_L01_00448890(f32 *angle, f32 *rate, f32 goal, f32 slew, f32 accel, f32 top, s32 mode) {
    f32 d;
    f32 stop_dist;
    f32 limit;
    f32 vel;

    if (mode == 2) {
        if ((goal > 0.0f && *angle < 0.0f) || (goal < 0.0f && *angle > 0.0f)) {
            if (goal < 0.0f) {
                mode = -1;
            } else {
                mode = 1;
            }
        } else {
            mode = 0;
        }
    }
    d = ((f32 (*)(f32, f32, s32))func_L01_004485E0)(goal, *angle, mode);
    if (*rate == 0.0f && d == 0.0f) {
        return 0.0f;
    }
    vel = *rate;
    if (vel * d >= 0.0f) {
        stop_dist = vel * vel / accel * 0.5f;
        if (__builtin_fabsf(d) < stop_dist) {
            if (stop_dist < __builtin_fabsf(d) + __builtin_fabsf(vel)) {
                func_003C4138(rate, 0.0f, accel);
            } else {
                func_003C4138(rate, 0.0f, accel * 1.1f);
            }
        } else {
            limit = sqrt_asm((accel + accel) * d);
            if (top < limit) {
                limit = top;
            }
            if (d < 0.0f) {
                func_L01_00448690(rate, 0, -limit, slew);
            } else {
                func_L01_00448690(rate, 0, limit, slew);
            }
        }
        vel = *rate;
        if (!(__builtin_fabsf(vel) < __builtin_fabsf(d))) {
            *angle = goal;
            return d;
        }
    } else {
        if (vel < 0.0f) {
            vel += accel;
        } else {
            vel -= accel;
        }
        *rate = vel;
    }
    *angle = func_0038DAB8(vel, *angle);
    return *rate;
}
/* localdecomp:end func_L01_00448890 */
