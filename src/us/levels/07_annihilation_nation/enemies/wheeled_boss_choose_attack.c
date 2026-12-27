#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003B2A80 */
extern void wheeled_boss_set_state_us(void *, s32);
extern s32 rand_below_us(s32);

/* Chooses the next action from the moby's mode byte (0x95): calls `wheeled_boss_set_state_us` with 6, 7 or 9
 * and sets a randomized timer or repeat count, resetting a counter when it passes a limit. */
void wheeled_boss_choose_attack_us(struct Moby *a0)
{
    struct WheeledBossVars *p = a0->pvar;

    switch (a0->behavior) {
    case 1:
        if (p->unk_668 >= 6) {
            p->unk_668 = 0;
            wheeled_boss_set_state_us(a0, 6);
            p->timer_660 = rand_below_us(0x64) + 0xFA;
            break;
        }
        /* fall through */
    case 0:
        wheeled_boss_set_state_us(a0, 9);
        p->unk_666 = 3;
        break;
    case 2:
        if (p->unk_668 >= 3) {
            p->unk_668 = 0;
            wheeled_boss_set_state_us(a0, 6);
            p->timer_660 = rand_below_us(0xC8) + 0x1F4;
        } else {
            wheeled_boss_set_state_us(a0, 9);
            p->unk_666 = rand_below_us(2) + 3;
        }
        break;
    case 3:
        wheeled_boss_set_state_us(a0, 7);
        p->timer_660 = rand_below_us(0x190) + 0x3E8;
        break;
    }
}
/* localdecomp:end func_L07_003B2A80 */
