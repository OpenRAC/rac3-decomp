#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5110 */
extern f32 vec_distance(void *, void *);
/* Retargets the enemy to whichever of its two patrol end points is farther from its current
   target. */
void vidcomic_enemy_switch_patrol_end(struct Moby *moby) {
    struct VidcomicEnemySwitchPatrolEndVars *vars = moby->pvar;
    f32 left_distance = vec_distance(&vars->unk_180, &vars->unk_190);
    if (left_distance < vec_distance(&vars->unk_180, &vars->unk_1A0)) {
        vars->unk_180 = vars->unk_1A0;
    } else {
        vars->unk_180 = vars->unk_190;
    }
}
/* localdecomp:end func_L31_003A5110 */

/* localdecomp:start func_L31_003A5178 */
/*
 * The fabs is include/vu0.h's fabs_asm: retail loads the gp float before abs.s, which
 * __builtin_fabsf schedules first.
 */
extern f32 vidcomic_enemy_facing_tolerance_l31;
extern f32 side_heading_to(void *, f32 *);
extern f32 angle_sub(f32, f32);

/* Returns 1 if the moby's heading is within a tolerance of the side on which pos lies, that is,
   it is facing that way. */
int vidcomic_enemy_is_facing(struct Moby *moby, f32 *pos) {
    f32 heading = side_heading_to(moby, pos);
    f32 error = angle_sub(moby->rotation.z, heading);

    if (fabs_asm(error) > vidcomic_enemy_facing_tolerance_l31) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_003A5178 */
