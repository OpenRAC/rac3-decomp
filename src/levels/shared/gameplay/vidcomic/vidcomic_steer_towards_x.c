#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L31_00346B10 */
extern f32 vidcomic_standoff_scale;
extern void approach_eased_speed(s32, f32, f32, f32, f32);

/* Steers a velocity along x towards a point short of target x by a standoff scaled by y, on the
   moby's side of the target. */
void vidcomic_steer_towards_x(u8 *moby, s32 velocity, f32 target_x, f32 standoff, f32 max_speed, f32 w, f32 u) {
    f32 goal_x = target_x + (*(f32 *)(moby + 16) < target_x ? -vidcomic_standoff_scale : vidcomic_standoff_scale) * standoff;

    approach_eased_speed(velocity, goal_x - *(f32 *)(moby + 16), w, u, max_speed);
}
/* localdecomp:end func_L31_00346B10 */
