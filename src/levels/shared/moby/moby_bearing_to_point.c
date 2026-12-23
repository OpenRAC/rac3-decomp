#include "common.h"

/* localdecomp:start func_L31_00424440 */
#include "vu0.h"
extern void func_003C5060(void *, void *, void *, void *);
extern f32 func_0038D160(f32, f32);

/* from rac2-decomp's func_002B04E0 */
/* Returns the angle of a point in the moby's own space, taken from the x and y of the offset to
   it. */
f32 func_L31_00424440(u8 *moby, vu0_v4 *point, void *matrix) {
    vu0_v4 local;

    vec_sub_ba(&local, point, moby + 0x10);
    func_003C5060(moby, &local, &local, matrix);
    return func_0038D160(local.x, local.y);
}
/* localdecomp:end func_L31_00424440 */
