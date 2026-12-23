#include "common.h"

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
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

extern f32 D_L31_001DD018;
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[8];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);

/* declared by functions of L31_0034B688.c, which this file was cut from */
extern float D_L31_001E12B4;

/* localdecomp:start func_L31_0034B850 */
#include "vu0.h"
typedef int u128_0034B850 __attribute__((mode(TI)));
typedef struct {
    s32 count;
} Curve_0034B850;
typedef struct {
    u8 pad0[0x80];
    s32 x80[18];
    s32 xC8;
} Vars_0034B850;
typedef struct {
    u8 pad0[0x68];
    Vars_0034B850 *vars;
} Moby_0034B850;

extern void *D_L31_0021D740[];
extern void func_L01_00445208(void *, void *, void *, void *, void *, f32);

/* Writes to out the point at fraction t (0 to 1) along the moby's current spline, using a cubic
   through the four surrounding points. The two missing neighbors at the ends of the spline are
   extrapolated. Writes zero if there is no spline. */
void func_L31_0034B850(void *moby_ptr, void *out_ptr, f32 t) {
    Moby_0034B850 *moby = moby_ptr;
    u128_0034B850 *out = out_ptr;
    Vars_0034B850 *vars = moby->vars;
    Curve_0034B850 *spline = D_L31_0021D740[vars->x80[vars->xC8]];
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
    func_L01_00445208(out, &points[segment + 1], &points[segment + 2], &previous_point, &following_point, scaled_t - cvtsw_asm(cvtws_asm(scaled_t)));
}
/* localdecomp:end func_L31_0034B850 */

/* localdecomp:start func_L31_0034BA10 */
extern float D_L31_001E12B4;
extern float D_L31_00284A10[];
extern void func_L31_0034B850(void *, void *, float);

/* Writes to out the path point at fraction t of the path's length, so equal steps of t cover
   equal distances. It binary searches the 512-entry table of cumulative lengths and evaluates
   the spline at the interpolated position. */
void func_L31_0034BA10(void *moby, void *out, float t) {
    s32 i = 0;
    s32 found = 0;
    s32 lo, hi, mid;
    float distance;

    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    distance = t * D_L31_001E12B4;
    lo = 0;
    mid = 0xFF;
    hi = 0x1FE;
    for (; !found && i < 12; i++) {
        if (D_L31_00284A10[mid + 1] < distance) {
            lo = mid + 1;
            mid = (lo + hi) / 2;
        } else if (distance < D_L31_00284A10[mid]) {
            hi = mid - 1;
            mid = (lo + hi) / 2;
        } else {
            found = 1;
        }
    }
    if (found) {
        func_L31_0034B850(moby, out, ((float)mid + (distance - D_L31_00284A10[mid]) / (D_L31_00284A10[mid + 1] - D_L31_00284A10[mid])) / 511.0f);
    }
}
/* localdecomp:end func_L31_0034BA10 */
