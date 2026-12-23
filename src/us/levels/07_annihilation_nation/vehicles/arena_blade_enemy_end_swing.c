#include "common.h"
#include "names/us/levels/level_07.h"

/* localdecomp:start func_L07_003BCE80 */
extern void arena_blade_enemy_set_state_us(void *, s32);

/* Sets a 0x3C timer in the object's vars, then calls `arena_blade_enemy_set_state_us` with 0xF when a flag byte is
 * set, else with 0xC. */
void arena_blade_enemy_end_swing_us(void *object) {
    u8 *vars = *(u8 **)((u8 *)object + 0x68);
    *(s16 *)(vars + 0x4F8) = 0x3C;
    if (vars[0x4FA] != 0) {
        arena_blade_enemy_set_state_us(object, 0xF);
        return;
    }
    arena_blade_enemy_set_state_us(object, 0xC);
}
/* localdecomp:end func_L07_003BCE80 */
