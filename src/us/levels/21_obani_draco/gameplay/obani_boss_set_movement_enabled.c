#include "common.h"
#include "names/us/levels/level_21.h"
#include "structs/obani_draco_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003A8808 */
/*
 * Turns a moby's variable fields on (0.25 and 1/60) when arg1 is nonzero, or clears them to 0 when
 * it is zero.
 */
void obani_boss_set_movement_enabled_us(struct Moby *moby, s32 arg1) {
    struct ObaniBossSetMovementEnabledVars *v = moby->pvar;
    if (arg1) {
        v->unk_EC = 0.25f;
        v->unk_F0 = 0.016666668f;
    } else {
        *(s32 *)&v->unk_EC = 0;
        *(s32 *)&v->unk_F0 = 0;
    }
}
/* localdecomp:end func_L21_003A8808 */
