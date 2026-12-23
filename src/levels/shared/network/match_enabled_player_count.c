#include "common.h"

/* localdecomp:start func_L40_00545BF0 */
extern u8 *D_L40_00241640[];

/* match_enabled_player_count: counts the set bits of the match settings byte D_L40_00241640 +0x199 (one bit per player slot).
 * @return the number of enabled players */
s32 func_L40_00545BF0(void) {
    s32 count = 0;
    s32 i;
    u8 enabled_bits = D_L40_00241640[0][409];
    for (i = 0; i < 8; i++) {
        count += (enabled_bits >> i) & 1;
    }
    return count;
}
/* localdecomp:end func_L40_00545BF0 */
