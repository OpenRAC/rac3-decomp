#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00422608 */
extern u8 *mp_match_settings_l40;

/* moby_enabled_in_game_mode: Tells whether a map object is used in the current game mode. pVar +0x8C is its mode filter: 0 always, 1 to 3 only when the game mode word (`mp_match_settings_l40` +0x180) is 0 to 2.
 * @param a0 the moby.
 * @return 1 when enabled.
 */
s32 moby_enabled_in_game_mode(u8 *moby) {
    s32 filter = *(s32 *)(*(u8 **)(moby + 0x68) + 0x8C);
    s32 enabled = 0;

    if (filter == 0 || (filter == 1 && *(s32 *)(mp_match_settings_l40 + 0x180) == 0)
        || (filter == 2 && *(s32 *)(mp_match_settings_l40 + 0x180) == 1)
        || (filter == 3 && *(s32 *)(mp_match_settings_l40 + 0x180) == 2)) {
        enabled = 1;
    }
    return enabled;
}
/* localdecomp:end func_L40_00422608 */
