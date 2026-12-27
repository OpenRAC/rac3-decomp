#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "pvars/daxx.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B19E8 */
extern f32 angle_add(f32, f32);

/* Puts the orbiting boss's radius, height and angle straight at their goals and faces it at the
   arena center. */
void orbit_boss_snap_to_goal(struct Moby *moby) {
    struct OrbitBossVars *pvars = moby->pvar;
    f32 goal_angle = pvars->goal_angle_27C;

    pvars->pos_x = pvars->target;
    pvars->radius = pvars->radius2;
    pvars->goal_angle_278 = goal_angle;
    moby->rotation.z = angle_add(goal_angle, 3.14159274f);
}
/* localdecomp:end func_L05_003B19E8 */
