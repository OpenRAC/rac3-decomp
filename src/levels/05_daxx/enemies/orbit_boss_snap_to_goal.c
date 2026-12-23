#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B19E8 */
extern f32 angle_add(f32, f32);

/* Puts the orbiting boss's radius, height and angle straight at their goals and faces it at the
   arena center. */
void orbit_boss_snap_to_goal(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 goal_angle = *(f32 *)(pvars + 0x27C);

    *(f32 *)(pvars + 0x280) = *(f32 *)(pvars + 0x284);
    *(f32 *)(pvars + 0x28C) = *(f32 *)(pvars + 0x290);
    *(f32 *)(pvars + 0x278) = goal_angle;
    *(f32 *)(moby + 0xF8) = angle_add(goal_angle, 3.14159274f);
}
/* localdecomp:end func_L05_003B19E8 */
