#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00455C40 */
extern void func_0012FEF0(f32 *, void *, void *);

/* Tests whether segment a-b crosses segment c-d in the XY plane, ignoring endpoints. Stores in
   out the fraction along a-b where the lines meet and returns 1 if they cross; returns 0 without
   writing out when nearly parallel. */
s32 segment_intersect_xy(void *a, void *b, void *c, void *d, f32 *t_out) {
    f32 ab[4];
    f32 dc[4];
    f32 ac[4];
    f32 cross;
    f32 inv_cross;
    f32 t;
    f32 s;
    func_0012FEF0(ab, b, a);
    func_0012FEF0(dc, c, d);
    func_0012FEF0(ac, a, c);
    cross = ab[1] * dc[0] - ab[0] * dc[1];
    if (fabs_asm(cross) < 0.0001f) {
        return 0;
    }
    inv_cross = 1.0f / cross;
    t = dc[1] * ac[0] - dc[0] * ac[1];
    s = ab[0] * ac[1] - ab[1] * ac[0];
    t *= inv_cross;
    s *= inv_cross;
    *t_out = t;
    if (t <= 0.0f) {
        return 0;
    }
    if (1.0f <= t) {
        return 0;
    }
    if (s <= 0.0f) {
        return 0;
    }
    if (1.0f <= s) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L04_00455C40 */
