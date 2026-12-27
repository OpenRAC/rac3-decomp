#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"


/* localdecomp:start func_L40_003F1958 */
extern f32 ranger_bot_height_spring_gain;
extern f32 ranger_bot_height_spring_max_speed;
__asm__(".extern D_L40_00246E70, 4");
__asm__(".extern D_L40_00246E74, 4");
extern void game_spring(f32 *, f32 *, f32, f32, f32, f32);
extern s32 unit_position_is_clear(u8 *a0, vu0_q *a1);

/*
 * struct HeroJointSpring the unit's height (pos.z) towards the target height at pVar +0x268 (rate +0x2E8); undoes
 * it when the new position is blocked (`unit_position_is_clear`).
 */
void ranger_bot_height_spring(struct Moby *moby) {
    struct SquadVars *vars = moby->pvar;
    f32 old_z = moby->position.z;
    f32 gain = ranger_bot_height_spring_gain * 0.00040000002f;
    vu0_q tmp;

    game_spring(&moby->position.z, (f32 *)vars->rate2, vars->target, gain, gain, ranger_bot_height_spring_max_speed * 0.020000001f);
    tmp = *(vu0_q *)&moby->position;
    if (unit_position_is_clear((u8 *)moby, &tmp) == 0) {
        moby->position.z = old_z;
    }
}
/* localdecomp:end func_L40_003F1958 */
