#include "common.h"
#include "names/levels/level_21.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_00338D60 */
/* Returns one of the four bytes after the start of counts, chosen by the moby's byte +0xBC. */
s32 boss_fight_count_for_substate(struct Moby *moby, u8 *counts) {
    switch (moby->class_byte) {
    case 1:
        return counts[1];
    case 2:
        return counts[2];
    case 0:
        return counts[3];
    case 3:
        return counts[4];
    default:
        return 0;
    }
}
/* localdecomp:end func_L21_00338D60 */
