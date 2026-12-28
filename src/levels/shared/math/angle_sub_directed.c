#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_004485E0 */
extern f32 angle_sub(f32, f32);

/* Returns the angle from pos to target. With a non-zero direction the result must turn that way,
   going the long way round if need be, but differences within 0.1 degree count as 0. */
f32 angle_sub_directed(f32 target, f32 angle, u8 *direction) {
    f32 difference = angle_sub(target, angle);

    if (direction == 0 || difference * (f32)(s32)direction > 0.0f) {
        return difference;
    }
    if (fabs_asm(difference) <= DEG_TO_RAD(0.1f)) {
        return 0.0f;
    }
    if (difference > 0.0f) {
        return difference - DEG_TO_RAD(360.0f);
    }
    return difference + DEG_TO_RAD(360.0f);
}
/* localdecomp:end func_L01_004485E0 */

/* localdecomp:start func_L01_00448690 */
extern f32 angle_sub_directed(f32, f32, u8 *);
extern f32 angle_add(f32, f32);

/* Turns an angle towards a target by at most lim, in the given direction (0 for the shortest
   way). */
void StepAngleTowardTarget(f32 *angle, u8 *direction, f32 target, f32 max_step)
{
    f32 step = angle_sub_directed(target, *angle, direction);

    if (max_step < step) {
        step = max_step;
    } else if (step < -max_step) {
        step = -max_step;
    }
    *angle = angle_add(*angle, step);
    angle_sub_directed(target, *angle, direction);
}
/* localdecomp:end func_L01_00448690 */

/* localdecomp:start func_L01_00448728 */
extern void angle_rate_step(f32 *vel, f32 d, f32 a, f32 b, f32 c);
extern f32 angle_add(f32 a, f32 b);
/* Springs an angle towards target with a turn rate and returns the angle left, snapping within
   1% of the cap. Mode 2 picks the direction that passes through zero when target and angle have
   opposite signs. */
f32 angle_spring(f32 *angle, f32 *rate, s32 direction, f32 target, f32 gain, f32 damping, f32 cap) {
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
    angle_rate_step(rate, ((f32 (*)(f32 target, f32 angle, s32 direction))angle_sub_directed)(target, *angle, direction), gain, damping, cap);
    *angle = angle_add(*angle, *rate);
    left = ((f32 (*)(f32 target, f32 angle, s32 direction))angle_sub_directed)(target, *angle, direction);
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
extern void approach_float(f32 *, f32, f32);
extern void StepAngleTowardTarget(f32 *, u8 *, f32, f32);

/* Turns *angle towards goal, speeding *rate up and easing it to a stop. */
f32 angle_approach(f32 *angle, f32 *rate, f32 goal, f32 slew, f32 accel, f32 top, s32 mode) {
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
    d = ((f32 (*)(f32, f32, s32))angle_sub_directed)(goal, *angle, mode);
    if (*rate == 0.0f && d == 0.0f) {
        return 0.0f;
    }
    vel = *rate;
    if (vel * d >= 0.0f) {
        stop_dist = vel * vel / accel * 0.5f;
        if (__builtin_fabsf(d) < stop_dist) {
            if (stop_dist < __builtin_fabsf(d) + __builtin_fabsf(vel)) {
                approach_float(rate, 0.0f, accel);
            } else {
                approach_float(rate, 0.0f, accel * 1.1f);
            }
        } else {
            limit = sqrt_asm((accel + accel) * d);
            if (top < limit) {
                limit = top;
            }
            if (d < 0.0f) {
                StepAngleTowardTarget(rate, 0, -limit, slew);
            } else {
                StepAngleTowardTarget(rate, 0, limit, slew);
            }
        }
        vel = *rate;
#ifdef VERSION_KR
        if ((__builtin_fabsf(vel) < __builtin_fabsf(d)) == 0) {
#else
        if (!(__builtin_fabsf(vel) < __builtin_fabsf(d))) {
#endif
            *angle = goal;
            return d;
        }
    } else {
#ifdef VERSION_KR
        if (0.0f <= vel) {
            vel -= accel;
        } else {
            vel += accel;
        }
#else
        if (vel < 0.0f) {
            vel += accel;
        } else {
            vel -= accel;
        }
#endif
        *rate = vel;
    }
    *angle = angle_add(vel, *angle);
    return *rate;
}
/* localdecomp:end func_L01_00448890 */
