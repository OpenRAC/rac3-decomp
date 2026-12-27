#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_hero.h"


/* localdecomp:start func_L02_003A3878 */
/*
 * Returns 1 when bit 7 of byte 3 of the block is set and the word is zero, else 0.
 * `layered_water_update_l02` uses the result to choose which routine it calls for its draw
 * callback.
 */
s32 layered_water_uses_third_draw_list(struct LayeredWaterVars *block) {
    s32 result = 0;
    if (block->unk_03 & 0x80) {
        result = block->unk_5C == 0;
    }
    return result;
}
/* localdecomp:end func_L02_003A3878 */
