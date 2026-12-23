#include "common.h"
#include "names/levels/level_21.h"

/* localdecomp:start func_L21_003AB490 */
/* Returns 1 when the moby is in state 6; the group controller counts such members as out. */
s32 boss_fight_group_member_is_out(void *moby) {
    return (*(u8 *)((u8 *)moby + 0x20)) == 6;
}
/* localdecomp:end func_L21_003AB490 */

/* localdecomp:start func_L21_003AB4A0 */
/* Clears the moby's word at +0x98 (its collision data). */
void func_L21_003AB4A0(void *moby) {
    *(s32 *)((u8 *)moby + 0x98) = 0;
}
/* localdecomp:end func_L21_003AB4A0 */
