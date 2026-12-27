#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_003F6028 */
extern struct MpMatchSettings *mp_match_settings_l40[];
/*
 * Tells whether a unit may target a moby. Base Lights (class 0xCBE) are excluded once they are
 * disabled (pVar +0x40 set, or +0xB8 at 3 or more); everything else is allowed.
 * @param a0 the candidate target.
 * @return 1 when allowed.
 */
s32 base_light_targetable(struct Moby *target) {
    s32 allowed = 1;
    if (target->oclass == 0xCBE && mp_match_settings_l40[0]->mode != 1) {
        target = target->pvar;
        if (*(s32 *)&target->prev_key != 0 || (s32)target->parent >= 3) {
            allowed = 0;
        }
    }
    return allowed;
}
/* localdecomp:end func_L40_003F6028 */
