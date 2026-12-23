#include "common.h"

/* localdecomp:start func_L39_006205B0 */
#include "vu0.h"
extern f32 D_L39_0024118C;
extern void func_0038CE20(void *, void *, f32);

/* Writes the velocity that takes point `b` to point `a` in the time between `*start` and `*now`,
   in units per second. */
void func_L39_006205B0(void *velocity, void *b, void *a, s32 *start, s32 *now) {
    f32 per_second;

    per_second = 1.0f / ((f32)(*now - *start) / (D_L39_0024118C * 1000.0f));
    vec_sub_ab(velocity, a, b);
    func_0038CE20(velocity, velocity, per_second);
}
/* localdecomp:end func_L39_006205B0 */
