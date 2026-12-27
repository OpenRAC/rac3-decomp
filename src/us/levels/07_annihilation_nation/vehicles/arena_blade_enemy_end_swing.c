#include "common.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BCE80 */
extern void arena_blade_enemy_set_state_us(void *, s32);

/* Sets a 0x3C timer in the object's vars, then calls `arena_blade_enemy_set_state_us` with 0xF when a flag byte is
 * set, else with 0xC. */
void arena_blade_enemy_end_swing_us(struct Moby *object) {
    struct ArenaBladeEnemyVars *vars = object->pvar;
    vars->timer_4F8 = 0x3C;
    if (vars->unk_4FA != 0) {
        arena_blade_enemy_set_state_us(object, 0xF);
        return;
    }
    arena_blade_enemy_set_state_us(object, 0xC);
}
/* localdecomp:end func_L07_003BCE80 */
