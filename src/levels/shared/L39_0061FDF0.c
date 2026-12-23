#include "common.h"

/* localdecomp:start func_L39_0061FDF0 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0C8(f32);
/* Returns the angle in radians at point `b` between the directions to `a` and to `c`. */
f32 func_L39_0061FDF0(vu0_v4 *a, vu0_v4 *b, vu0_v4 *c) {
    vu0_v4 to_a, to_c;
    vec_sub_ab(&to_a, a, b);
    vec_sub_ab(&to_c, c, b);
    func_0038CF68(&to_a, &to_a, 1.0f);
    func_0038CF68(&to_c, &to_c, 1.0f);
    return 1.5707964f - func_0038D0C8(func_0038CE68(&to_a, &to_c));
}
/* localdecomp:end func_L39_0061FDF0 */

/* localdecomp:start func_L39_0061FEA8 */
#include "vu0.h"
extern f32 D_L39_0024118C_0061FEA8;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_L01_0040E548_0061FEA8(void *, void *);

/* Fits a parabola through three timed points and writes the velocity and acceleration at the
   last one. Both are zero when the last step is nearly still; with only the last step moving,
   the velocity is that step's and the acceleration zero. */
void func_L39_0061FEA8(vu0_v4 *velocity, vu0_v4 *acceleration, vu0_v4 *p0, vu0_v4 *p1, vu0_v4 *p2, s32 *t0, s32 *t1, s32 *t2) {
    f32 dt_new = (f32)(*t2 - *t1) / (D_L39_0024118C_0061FEA8 * 1000.0f);
    f32 dt_old = (f32)(*t1 - *t0) / (D_L39_0024118C_0061FEA8 * 1000.0f);
    f32 dt_total;
    f32 c0, c1, c2, d0, d1, d2;

    if (dt_new == 0.0f || func_L01_0040E548_0061FEA8(p1, p2) < 0.02f) {
        qzero(velocity);
        qzero(acceleration);
        return;
    }
    if (dt_old == 0.0f || func_L01_0040E548_0061FEA8(p0, p1) < 0.02f) {
        vec_sub_ab(velocity, p2, p1);
        func_0038CE20(velocity, velocity, 1.0f / dt_new);
        qzero(acceleration);
        return;
    }
    dt_total = dt_old + dt_new;
    c0 = dt_new / (dt_old * dt_total);
    c1 = 1.0f / dt_old + 1.0f / dt_new;
    c2 = 1.0f / dt_new + 1.0f / dt_total;
    d0 = 2.0f / (dt_old * dt_total);
    d1 = 2.0f / (dt_old * dt_new);
    d2 = 2.0f / (dt_new * dt_total);
    velocity->x = c0 * p0->x - c1 * p1->x + c2 * p2->x;
    velocity->y = c0 * p0->y - c1 * p1->y + c2 * p2->y;
    velocity->z = c0 * p0->z - c1 * p1->z + c2 * p2->z;
    acceleration->x = d0 * p0->x - d1 * p1->x + d2 * p2->x;
    acceleration->y = d0 * p0->y - d1 * p1->y + d2 * p2->y;
    acceleration->z = d0 * p0->z - d1 * p1->z + d2 * p2->z;
}
/* localdecomp:end func_L39_0061FEA8 */

/* localdecomp:start func_L39_00620168 */
#include "vu0.h"
extern f32 D_L39_0024118C;
extern void func_0038CE20(void *, void *, f32);

/* Predicts the position at time `base + max(t1 - t0, min_ticks)` from a sample taken at `t1`
   with the given velocity and acceleration, and stores that time. */
void func_L39_00620168(vu0_v4 *position_out, s32 *time_out, s32 base, vu0_v4 *velocity, vu0_v4 acceleration, vu0_v4 *sample, s32 t0, s32 t1, f32 min_ticks) {
    s32 min_time = (s32)min_ticks;
    s32 span = t1 - t0;
    vu0_v4 linear_term, quadratic_term;
    f32 seconds;

    if (span < min_time) {
        span = min_time;
    }
    *time_out = base + span;
    *position_out = *sample;
    seconds = (f32)(*time_out - t1) / (D_L39_0024118C * 1000.0f);
    func_0038CE20(&linear_term, velocity, seconds);
    func_0038CE20(&quadratic_term, &acceleration, seconds * 0.5f * seconds);
    vec_add_ab(position_out, position_out, &linear_term);
    vec_add_ab(position_out, position_out, &quadratic_term);
}
/* localdecomp:end func_L39_00620168 */
