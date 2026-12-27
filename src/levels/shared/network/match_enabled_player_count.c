#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_00545BF0 */
extern struct MpMatchSettings *mp_match_settings_l40[];

/*
 * Counts the set bits of the match settings byte `mp_match_settings_l40` +0x199 (one bit per
 * player slot).
 * @return the number of enabled players.
 */
s32 match_enabled_player_count(void) {
    s32 count = 0;
    s32 i;
    u8 enabled_bits = mp_match_settings_l40[0]->options.weapon_mask;
    for (i = 0; i < 8; i++) {
        count += (enabled_bits >> i) & 1;
    }
    return count;
}
/* localdecomp:end func_L40_00545BF0 */
