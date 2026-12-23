#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00420B50 */
/* droid_spawner_find_free_slot: finds a free droid slot of a spawner: the slot arrays at pVar +0x310 (droid) and +0x328 (unit) hold up to pVar +0x468 entries; a slot is free when its unit is gone, inactive, no longer a Shock Droid (class 0x1A1B) or not the recorded moby.
 * @return the slot index, or -1 when all are used */
s32 droid_spawner_find_free_slot(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 **p;
    u8 *q;
    s32 slot;

    for (slot = 0; slot < *(s32 *)(vars + 1128); slot++) {
        p = (u8 **)(vars + 784) + slot;
        q = p[6];
        if (q == 0 || q[49] == 0 || (q = *(u8 **)(q + 28)) == 0 || *(s16 *)(q + 170) != 6683 || q != p[0]) {
            return slot;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_00420B50 */
