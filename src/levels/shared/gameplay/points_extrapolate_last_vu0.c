#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003A9348 */
/* Sets the last of n points by continuing the step between the two before it. */
void points_extrapolate_last_vu0(vu0_v4 *points, s32 count) {
    vu0_v4 step;
    vec_sub_ab(&step, &points[count - 2], &points[count - 3]);
    vec_add_ab(&points[count - 1], &points[count - 2], &step);
}
/* localdecomp:end func_L05_003A9348 */
