#include "common.h"
#include "names/us/levels/level_21.h"
#include "structs/obani_draco_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003AE518 */
/* Sets two floats in the object's state to 0.25 and 1/60 when arg1 is nonzero, and clears both to 0
 * otherwise. */
void obani_teleporter_set_movement_us(struct Moby *moby, s32 arg1) {
    struct ObaniTeleporterSetMovementRecord *p = moby->pvar;
    if (arg1 != 0) {
        p->unk_EC = 0.25f;
        p->unk_F0 = 0.016666668f;
    } else {
        *(s32 *)&p->unk_EC = 0;
        *(s32 *)&p->unk_F0 = 0;
    }
}
/* localdecomp:end func_L21_003AE518 */
