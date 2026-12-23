#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/quadratic_fit_derivatives_mid.h"

/* localdecomp:start func_L39_00620240 */
/* Predicts a point by linear interpolation: the time `base + max(*p2 - *p1, min_ticks)` goes to
   `time_out`, and the point is `a` + (`b` - `a`) scaled by that span over `*p2 - *p1`. `unused`
   is not read. */
void net_smooth_predict_linear(f32 *position_out, s32 *time_out, s32 base, f32 *a, f32 *b, s32 *t_a, s32 *t_b, f32 unused, f32 min_ticks) {
    f32 span = *t_b - *t_a;
    f32 ahead = (span < min_ticks) ? min_ticks : span;
    f32 blend;
    f32 rest;

    blend = ahead / span;
    *time_out = base + (s32)ahead;
    rest = 1.0f - blend;
    position_out[0] = rest * a[0] + blend * b[0];
    position_out[1] = rest * a[1] + blend * b[1];
    position_out[2] = rest * a[2] + blend * b[2];
}
/* localdecomp:end func_L39_00620240 */

/* localdecomp:start func_L39_006202E0 */
#include "vu0.h"

extern f32 video_frame_seconds;
extern f32 func_L39_00590690_006202E0(f32 *a, f32 *b);
extern void func_L39_00590508_006202E0(f32 *out, f32 *in, f32 s);

/* Fits a parabola through three timed points and writes the velocity and acceleration at the
   middle one, with the same special cases as `quadratic_fit_derivatives` for a still or missing step. */
void quadratic_fit_derivatives_mid(f32 *velocity, f32 *acceleration, f32 *p0, f32 *p1, f32 *p2, s32 *t0, s32 *t1, s32 *t2) {
    f32 ticks_per_second = video_frame_seconds * 1000.0f;
    f32 dt_new = (f32)(*t2 - *t1) / ticks_per_second;
    f32 dt_old = (f32)(*t1 - *t0) / ticks_per_second;
    f32 sum = dt_old + dt_new;
    f32 a, b, c, d, e, f, g;

    if (dt_new == 0.0f || func_L39_00590690_006202E0(p1, p2) < 0.02f) {
        qzero(velocity);
        qzero(acceleration);
        return;
    }
    if (dt_old == 0.0f || func_L39_00590690_006202E0(p0, p1) < 0.02f) {
        vec_sub_ab(velocity, p2, p1);
        func_L39_00590508_006202E0(velocity, velocity, 1.0f / dt_new);
        qzero(acceleration);
        return;
    }
    a = dt_new / (dt_old * sum);
    b = 1.0f / dt_old - 1.0f / dt_new;
    c = dt_old / (sum * dt_new);
    velocity[0] = a * -p0[0] + b * p1[0] + c * p2[0];
    velocity[1] = a * -p0[1] + b * p1[1] + c * p2[1];
    velocity[2] = a * -p0[2] + b * p1[2] + c * p2[2];
    d = 2.0f / (dt_old * sum);
    e = 2.0f / (dt_old * dt_new);
    f = 2.0f / (sum * dt_new);
    acceleration[0] = d * p0[0] - e * p1[0] + f * p2[0];
    acceleration[1] = d * p0[1] - e * p1[1] + f * p2[1];
    acceleration[2] = d * p0[2] - e * p1[2] + f * p2[2];
}
/* localdecomp:end func_L39_006202E0 */
