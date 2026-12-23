#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5818 */
extern void approach_eased_speed(void *, f32, f32, f32, f32);

/* Eases the enemy's x velocity towards its target x, aiming a little past the target (0.9 times
   overshoot, on the far side) so that it does not slow down before reaching it. */
void vidcomic_enemy_run_to_target(u8 *moby, f32 overshoot, f32 max_speed, f32 accel, f32 decel)
{
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 goal_x = *(f32 *)(vars + 0x180);

    if (*(f32 *)(moby + 0x10) < goal_x) {
        goal_x += overshoot * 0.9f;
    } else {
        goal_x += overshoot * -0.9f;
    }
    approach_eased_speed(vars + 0x160, goal_x - *(f32 *)(moby + 0x10), accel, decel, max_speed);
}
/* localdecomp:end func_L31_003A5818 */
