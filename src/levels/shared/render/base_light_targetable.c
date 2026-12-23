#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_003F6028 */
extern u8 *mp_match_settings_l40[];
/* base_light_targetable: Tells whether a unit may target a moby. Base Lights (class 0xCBE) are excluded once they are disabled (pVar +0x40 set, or +0xB8 at 3 or more); everything else is allowed.
 * @param a0 the candidate target.
 * @return 1 when allowed.
 */
s32 base_light_targetable(u8 *target) {
    s32 allowed = 1;
    if (*(s16 *)(target + 0xAA) == 0xCBE && *(s32 *)(mp_match_settings_l40[0] + 0x180) != 1) {
        target = *(u8 **)(target + 0x68);
        if (*(s32 *)(target + 0x40) != 0 || *(s32 *)(target + 0xB8) >= 3) {
            allowed = 0;
        }
    }
    return allowed;
}
/* localdecomp:end func_L40_003F6028 */
