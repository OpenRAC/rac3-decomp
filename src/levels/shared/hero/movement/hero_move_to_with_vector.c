#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L02_004E2118 */
#include "vu0.h"
extern struct Hero hero;
extern s32 hero_change_state_florana(s32, s32);

/* Stores a goal position, a second vector and a flag in the hero's move-to block, and puts him
   into state 0x66 unless he is already in one of the states 0x66 to 0x69. */
void hero_move_to_with_vector(vu0_v4 *position, vu0_v4 *angles, s32 flag) {
    vu0_v4 angles_copy = *angles;
    vu0_v4 *goal = (vu0_v4 *)hero.vidcomic_goal;

    goal[0] = *position;
    goal[2] = angles_copy;
    hero.pose_target_quick = flag;
    if ((u32)(hero.state - 0x66) >= 4) {
        hero_change_state_florana(0x66, 2);
    }
}
/* localdecomp:end func_L02_004E2118 */
