#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L31_00424440 */
#include "vu0.h"
extern void vec_to_moby_space(void *, void *, void *, void *);
extern f32 fast_atan2(f32, f32);

/* from rac2-decomp's func_002B04E0 */
/* Returns the angle of a point in the moby's own space, taken from the x and y of the offset to
   it. */
f32 moby_bearing_to_point(struct Moby *moby, vu0_v4 *point, void *matrix) {
    vu0_v4 local;

    vec_sub_ba(&local, point, &moby->position);
    vec_to_moby_space(moby, &local, &local, matrix);
    return fast_atan2(local.x, local.y);
}
/* localdecomp:end func_L31_00424440 */
