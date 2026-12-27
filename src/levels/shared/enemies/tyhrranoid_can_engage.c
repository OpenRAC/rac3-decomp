#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"


/* localdecomp:start func_L13_003AF260 */
extern u8 *moby_array;
extern s32 moby_group_count(s32, s32, s32);

/*
 * Returns whether the Tyhrranoid may go after its target. An alert from its group (pvars +0x3E4,
 * used up here) is enough; otherwise it needs a target, the moby at pvars +0x39C gone and the
 * group wiped out.
 */
s32 tyhrranoid_can_engage(struct Moby *moby) {
    struct TyhrranoidCanEngageVars *pvars = moby->pvar;
    struct Moby *gate_moby;

    if (pvars->unk_3E4 != 0) {
        pvars->unk_3E4 = 0;
        return 1;
    }
    if (pvars->target_info.valid != 1) {
        return 0;
    }
    if (pvars->moby_index != -1) {
        gate_moby = moby_array + (pvars->moby_index << 8);
        if (gate_moby != 0 && gate_moby->state != 254 && gate_moby->state != 253) {
            return 0;
        }
    }
    if (pvars->group != -1 && moby_group_count(pvars->group, -1, 0) != 0) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L13_003AF260 */
