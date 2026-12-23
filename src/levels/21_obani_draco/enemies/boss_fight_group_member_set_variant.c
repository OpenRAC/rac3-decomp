#include "common.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003AB440 */
void moby_set_state(s32, s32, s32);
/* Unless the moby is in state 6, moves it to state variant + 1, keeping its substate. */
void boss_fight_group_member_set_variant(void *moby, s32 variant) {
    if ((*(u8 *)((u8 *)moby + 0x20)) != 6) {
        moby_set_state((s32) moby, variant + 1, -1);
    }
}
/* localdecomp:end func_L21_003AB440 */
