#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e10d0.h"

/* localdecomp:start func_L01_0037C6E8 */
extern s32 holo_shield_slots[];

/* Records a Holo Shield in the first free of the four shield slots; does nothing when all are
   taken. */
void holo_shield_slot_add(s32 shield) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (holo_shield_slots[i] == 0) {
            holo_shield_slots[i] = shield;
            return;
        }
    }
}
/* localdecomp:end func_L01_0037C6E8 */

/* localdecomp:start func_L01_0037C720 */
extern s32 holo_shield_slots[];
/* Returns 1 when all four Holo Shield slots are in use, else 0. */
s32 holo_shield_slots_full(void) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (holo_shield_slots[i] == 0) return 0;
    }
    return 1;
}
/* localdecomp:end func_L01_0037C720 */

/* localdecomp:start func_L01_0037C758 */
extern int holo_shield_slots[];
/* Removes a Holo Shield from the shield slots. Returns 1 if it was there, else 0. */
int holo_shield_slot_remove(int shield)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (holo_shield_slots[i] == shield) {
            holo_shield_slots[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0037C758 */
