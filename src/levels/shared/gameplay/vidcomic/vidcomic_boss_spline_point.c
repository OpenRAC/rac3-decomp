#include "common.h"
#include "names/levels/data_31.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

extern f32 vidcomic_target_height_margin;
extern float vidcomic_hazard_damage;
extern float vidcomic_hazard_radius;
extern u8 zero_vector_vidcomic_boss[8];
extern void vidcomic_ball_damage(s32, u8 *, s32, s32, s32, s32, float, float);

/* declared by functions of L31_0034B688.c, which this file was cut from */
extern float vidcomic_boss_path_length;

/* localdecomp:start func_L31_0034B850 */
#include "vu0.h"
typedef int u128_0034B850 __attribute__((mode(TI)));
typedef struct {
    s32 count;
} VidcomicSpline;
typedef struct {
    u8 pad0[0x80];
    s32 x80[18];
    s32 xC8;
} VidcomicSplineVars;
typedef struct {
    u8 pad0[0x68];
    VidcomicSplineVars *vars;
} VidcomicSplineMoby;

extern void *vidcomic_spline_table[];
extern void vec_cubic(void *, void *, void *, void *, void *, f32);

/* Writes to out the point at fraction t (0 to 1) along the moby's current spline, using a cubic
   through the four surrounding points. The two missing neighbors at the ends of the spline are
   extrapolated. Writes zero if there is no spline. */
void vidcomic_boss_spline_point(void *moby_ptr, void *out_ptr, f32 t) {
    VidcomicSplineMoby *moby = moby_ptr;
    u128_0034B850 *out = out_ptr;
    VidcomicSplineVars *vars = moby->vars;
    VidcomicSpline *spline = vidcomic_spline_table[vars->x80[vars->xC8]];
    u128_0034B850 *points;
    u128_0034B850 previous_point __attribute__((aligned(16)));
    u128_0034B850 following_point __attribute__((aligned(16)));
    s32 point_count;
    s32 segment;
    f32 scaled_t;

    qzero(out);
    if (spline == 0) {
        return;
    }
    points = (u128_0034B850 *)spline;
    point_count = spline->count;
    if (point_count <= 0) {
        return;
    }
    if (point_count == 1) {
        *out = points[1];
        return;
    }
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    segment = t * (f32)(point_count - 1);
    if (segment > point_count - 2) {
        *out = points[point_count];
        return;
    }
    if (segment == 0) {
        vu0_q a, b, x;
        __asm__("lqc2 %0, %1" : "=j"(b) : "m"(*(vu0_v4 *)&points[2]));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)&points[1]));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(a) : "j"(a), "j"(b));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&previous_point) : "j"(a));
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(vu0_v4 *)&previous_point));
        __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)&points[1]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(a));
        __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)&previous_point) : "j"(x));
    } else {
        previous_point = points[segment];
    }
    if (segment == spline->count - 2) {
        vec_sub_ba(&following_point, &points[spline->count], &points[spline->count - 1]);
        vec_add_ab(&following_point, &following_point, &points[spline->count]);
    } else {
        following_point = points[segment + 3];
    }
    scaled_t = t * (f32)(spline->count - 1);
    vec_cubic(out, &points[segment + 1], &points[segment + 2], &previous_point, &following_point, scaled_t - cvtsw_asm(cvtws_asm(scaled_t)));
}
/* localdecomp:end func_L31_0034B850 */

/* localdecomp:start func_L31_0034BA10 */
extern float vidcomic_boss_path_length;
extern float vidcomic_boss_path_lengths[];
extern void vidcomic_boss_spline_point(void *, void *, float);

/* Writes to out the path point at fraction t of the path's length, so equal steps of t cover
   equal distances. It binary searches the 512-entry table of cumulative lengths and evaluates
   the spline at the interpolated position. */
void vidcomic_boss_path_point_by_length(void *moby, void *out, float t) {
    s32 i = 0;
    s32 found = 0;
    s32 lo, hi, mid;
    float distance;

    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    distance = t * vidcomic_boss_path_length;
    lo = 0;
    mid = 0xFF;
    hi = 0x1FE;
    for (; !found && i < 12; i++) {
        if (vidcomic_boss_path_lengths[mid + 1] < distance) {
            lo = mid + 1;
            mid = (lo + hi) / 2;
        } else if (distance < vidcomic_boss_path_lengths[mid]) {
            hi = mid - 1;
            mid = (lo + hi) / 2;
        } else {
            found = 1;
        }
    }
    if (found) {
        vidcomic_boss_spline_point(moby, out, ((float)mid + (distance - vidcomic_boss_path_lengths[mid]) / (vidcomic_boss_path_lengths[mid + 1] - vidcomic_boss_path_lengths[mid])) / 511.0f);
    }
}
/* localdecomp:end func_L31_0034BA10 */
