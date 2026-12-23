#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5110 */
typedef int u128_3A3890 __attribute__((mode(TI)));
extern f32 vec_distance(void *, void *);
/* Retargets the enemy to whichever of its two patrol end points is farther from its current
   target. */
void vidcomic_enemy_switch_patrol_end(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    f32 left_distance = vec_distance(vars + 384, vars + 400);
    if (left_distance < vec_distance(vars + 384, vars + 416)) {
        *(u128_3A3890 *)(vars + 384) = *(u128_3A3890 *)(vars + 416);
    } else {
        *(u128_3A3890 *)(vars + 384) = *(u128_3A3890 *)(vars + 400);
    }
}
/* localdecomp:end func_L31_003A5110 */

/* localdecomp:start func_L31_003A5178 */
/* `vidcomic_enemy_is_facing`: from the staged near miss. The fabs is include/vu0.h's fabs_asm: retail loads
   the gp float before abs.s, which __builtin_fabsf schedules first. */
extern f32 vidcomic_enemy_facing_tolerance_l31;
extern f32 side_heading_to(void *, f32 *);
extern f32 angle_sub(f32, f32);

/* Returns 1 if the moby's heading is within a tolerance of the side on which pos lies, that is,
   it is facing that way. */
int vidcomic_enemy_is_facing(void *moby, f32 *pos) {
    f32 heading = side_heading_to(moby, pos);
    f32 error = angle_sub(*(f32 *)((u8 *)moby + 0xF8), heading);

    if (fabs_asm(error) > vidcomic_enemy_facing_tolerance_l31) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L31_003A5178 */
