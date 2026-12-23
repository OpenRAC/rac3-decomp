#include "common.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L32_00348578 */
#include "vu0.h"

extern void vec_cubic(void *, void *, void *, void *, void *, f32);

/* a curve: the point count, then the points from offset 0x10 (row 0 is the header) */
typedef struct {
    s32 count;
} SplinePathHeader;

/* Writes the point at t (0 to 1) along a smooth curve through a path's points to out, making up
   the missing neighbors at either end. Writes zero for no path. */
void path_l32_point_at(SplinePathHeader *path, vu0_v4 *out, f32 t) {
    vu0_v4 *points = (vu0_v4 *)path;
    vu0_v4 before;
    vu0_v4 after;
    s32 n;
    s32 segment;
    f32 position;
    f32 frac;

    qzero(out);
    if (path == 0) {
        return;
    }
    n = path->count;
    if (n <= 0) {
        return;
    }
    if (n == 1) {
        *out = points[1];
        return;
    }
    if (1.0f < t) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    segment = (s32)(t * (f32)(n - 1));
    if (n - 2 < segment) {
        *out = points[n];
        return;
    }
    if (segment == 0) {
        vec_sub_ba(&before, &points[1], &points[2]);
        vec_add_ba(&before, &before, &points[1]);
    } else {
        before = points[segment];
    }
    if (segment == path->count - 2) {
        vec_sub_ba(&after, &points[path->count], &points[path->count - 1]);
        vec_add_ab(&after, &after, &points[path->count]);
    } else {
        after = points[segment + 3];
    }
    position = t * (f32)(path->count - 1);
    frac = position - cvtsw_asm(cvtws_asm(position));
    vec_cubic(out, &points[segment + 1], &points[segment + 2], &before, &after, frac);
}
/* localdecomp:end func_L32_00348578 */
