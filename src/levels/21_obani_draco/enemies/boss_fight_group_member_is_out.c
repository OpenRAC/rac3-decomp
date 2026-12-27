#include "common.h"
#include "names/levels/level_21.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003AB490 */
/* Returns 1 when the moby is in state 6; the group controller counts such members as out. */
s32 boss_fight_group_member_is_out(struct Moby *moby) {
    return (moby->state) == 6;
}
/* localdecomp:end func_L21_003AB490 */

/* localdecomp:start func_L21_003AB4A0 */
/* Clears the moby's word (its collision data). */
void obani_boss_collision_clear(struct Moby *moby) {
    moby->collision = 0;
}
/* localdecomp:end func_L21_003AB4A0 */
