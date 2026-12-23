#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/math/vec_angle_at.h"

/* localdecomp:start func_L39_0061FDF0 */
#include "vu0.h"
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 fast_asin(f32);
/* Returns the angle in radians at point `b` between the directions to `a` and to `c`. */
f32 vec_angle_at(vu0_v4 *a, vu0_v4 *b, vu0_v4 *c) {
    vu0_v4 to_a, to_c;
    vec_sub_ab(&to_a, a, b);
    vec_sub_ab(&to_c, c, b);
    vec_set_length(&to_a, &to_a, 1.0f);
    vec_set_length(&to_c, &to_c, 1.0f);
    return 1.5707964f - fast_asin(vec3_dot(&to_a, &to_c));
}
/* localdecomp:end func_L39_0061FDF0 */

/* localdecomp:start func_L39_0061FEA8 */
#include "vu0.h"
extern f32 video_frame_seconds_0061FEA8;
extern void vec_scale(void *, void *, f32);
extern f32 vec_distance_squared(void *, void *);

/* Fits a parabola through three timed points and writes the velocity and acceleration at the
   last one. Both are zero when the last step is nearly still; with only the last step moving,
   the velocity is that step's and the acceleration zero. */
void quadratic_fit_derivatives(vu0_v4 *velocity, vu0_v4 *acceleration, vu0_v4 *p0, vu0_v4 *p1, vu0_v4 *p2, s32 *t0, s32 *t1, s32 *t2) {
    f32 dt_new = (f32)(*t2 - *t1) / (video_frame_seconds_0061FEA8 * 1000.0f);
    f32 dt_old = (f32)(*t1 - *t0) / (video_frame_seconds_0061FEA8 * 1000.0f);
    f32 dt_total;
    f32 c0, c1, c2, d0, d1, d2;

    if (dt_new == 0.0f || vec_distance_squared(p1, p2) < 0.02f) {
        qzero(velocity);
        qzero(acceleration);
        return;
    }
    if (dt_old == 0.0f || vec_distance_squared(p0, p1) < 0.02f) {
        vec_sub_ab(velocity, p2, p1);
        vec_scale(velocity, velocity, 1.0f / dt_new);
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
extern f32 video_frame_seconds;
extern void vec_scale(void *, void *, f32);

/* Predicts the position at time `base + max(t1 - t0, min_ticks)` from a sample taken at `t1`
   with the given velocity and acceleration, and stores that time. */
void net_smooth_predict_quadratic(vu0_v4 *position_out, s32 *time_out, s32 base, vu0_v4 *velocity, vu0_v4 acceleration, vu0_v4 *sample, s32 t0, s32 t1, f32 min_ticks) {
    s32 min_time = (s32)min_ticks;
    s32 span = t1 - t0;
    vu0_v4 linear_term, quadratic_term;
    f32 seconds;

    if (span < min_time) {
        span = min_time;
    }
    *time_out = base + span;
    *position_out = *sample;
    seconds = (f32)(*time_out - t1) / (video_frame_seconds * 1000.0f);
    vec_scale(&linear_term, velocity, seconds);
    vec_scale(&quadratic_term, &acceleration, seconds * 0.5f * seconds);
    vec_add_ab(position_out, position_out, &linear_term);
    vec_add_ab(position_out, position_out, &quadratic_term);
}
/* localdecomp:end func_L39_00620168 */
