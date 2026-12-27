#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L39_0067A748 */
extern struct MpMatchSettings *mp_match_settings_ptr[];
extern s32 weapon_mask_bit_mp(void);

/*
 * Returns 1 if the weapon is enabled in the match settings (mask byte), or if there are no
 * settings. The weapon id passed in goes straight to `weapon_mask_bit_mp`.
 */
s32 weapon_enabled_mp(void) {
    u8 *settings = mp_match_settings_ptr[0];
    s32 enabled = 1;
    if (settings != 0) {
        s32 mask = settings[409];
        enabled = (mask >> weapon_mask_bit_mp()) & 1;
    }
    return enabled;
}
/* localdecomp:end func_L39_0067A748 */
