#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/int_approach.h"

/* localdecomp:start func_L01_00448248 */
/* Steps *p toward target by at most step and returns the distance left, through the game's integer
   abs (abs_asm, include/vu0.h). */
#include "vu0.h"

f32 int_approach(s32 *p, s32 target, s32 step) {
    s32 d = target - *p;

    if (step < d) {
        d = step;
    } else if (d < -step) {
        d = -step;
    }
    *p += d;
    return abs_asm(target - *p);
}
/* localdecomp:end func_L01_00448248 */

LINKER_REMNANT("asm/levels", func_L01_00448298);

/* localdecomp:start func_L01_004482A0 */
extern void angle_rate_step(f32 *, f32);

/* Springs a value towards a target through its rate and returns the distance left. Within 1% of
   the cap it snaps to the target and returns 0. */
f32 game_spring(f32 *value, f32 *rate, f32 target, f32 gain, f32 damping, f32 cap)
{
    f32 s = target;
    f32 u = cap;
    f32 left;
    f32 abs_left;

    f32 sum;

    angle_rate_step(rate, s - value[0]);
    sum = value[0] + rate[0];
    value[0] = sum;
    left = s - sum;
    abs_left = fabs_asm(left);
    if (abs_left < u * 0.01f) {
        value[0] = s;
        rate[0] = 0.0f;
        return rate[0];
    }
    return left;
}
/* localdecomp:end func_L01_004482A0 */

/* localdecomp:start func_L01_00448340 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_00448340;
/* Springs a position towards a target point, moving it along the line between them by a sprung
   rate, and returns the distance left. Within 1% of the cap it snaps to the target and returns
   0. */
f32 vec_spring(Vec_00448340 *position, Vec_00448340 *target, f32 *rate, f32 gain, f32 damping, f32 cap) {
    extern f32 vec_length(void *);
    extern void angle_rate_step_00448340(f32 *, f32, f32, f32, f32);
    extern void vec_set_length(void *, void *, f32);
    Vec_00448340 to_target;
    f32 distance, left;
    vec_sub_ab(&to_target, target, position);
    distance = vec_length(&to_target);
    /* The owning file's callee declaration accepts only these two arguments.
       Retail additionally passes gain, damping and cap in f13-f15. */
    angle_rate_step_00448340(rate, distance, gain, damping, cap);
    vec_set_length(&to_target, &to_target, *rate);
    vec_add_ab(position, position, &to_target);
    left = distance - *rate;
    if (fabs_asm(left) < cap * 0.01f) {
        *(vu0_q *)position = *(vu0_q *)target;
        *rate = 0.0f;
        return *rate;
    }
    return left;
}
/* localdecomp:end func_L01_00448340 */
