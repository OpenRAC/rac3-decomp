#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_network.h"
#include "structs/moby.h"
#include "structs/shared_system_records.h"

/* localdecomp:start func_L40_00420B50 */
/*
 * Finds a free droid slot of a spawner: the slot arrays at pVar +0x310 (droid) and +0x328 (unit)
 * hold up to pVar +0x468 entries; a slot is free when its unit is gone, inactive, no longer a
 * Shock Droid (class 0x1A1B) or not the recorded moby.
 * @return the slot index, or -1 when all are used.
 */
s32 droid_spawner_find_free_slot(struct Moby *moby) {
    struct DroidSpawnerNetThinkVars *vars = moby->pvar;
    u8 **p;
    struct DroidSpawnerFindRecord *q;
    s32 slot;

    for (slot = 0; slot < vars->unk_468; slot++) {
        p = (u8 **)&vars->unk_2F0[32] + slot;
        q = p[6];
        if (q == 0 || q->in_view == 0 || (q = q->unk_1C) == 0 || q->oclass != 6683 || q != p[0]) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_00420B50 */
