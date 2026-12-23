#include "common.h"

/* localdecomp:start func_L31_00346B10 */
extern f32 D_L31_001DCFF4;
extern void func_003C4360(s32, f32, f32, f32, f32);

/* Steers a velocity along x towards a point short of target x by a standoff scaled by y, on the
   moby's side of the target. */
void func_L31_00346B10(u8 *moby, s32 velocity, f32 target_x, f32 standoff, f32 max_speed, f32 w, f32 u) {
    f32 goal_x = target_x + (*(f32 *)(moby + 16) < target_x ? -D_L31_001DCFF4 : D_L31_001DCFF4) * standoff;

    func_003C4360(velocity, goal_x - *(f32 *)(moby + 16), w, u, max_speed);
}
/* localdecomp:end func_L31_00346B10 */
