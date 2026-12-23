#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/level_36.h"
#include "names/levels/qualified.h"

/* localdecomp:start func_L36_00382150 */
extern u32 holo_shield_slots_vidcomic_1_special_edition[4];

/* Records a value (probably a moby) in the first empty one of the four slots at `holo_shield_slots_vidcomic_1_special_edition`;
   does nothing when all are taken. */
void holo_shield_slot_add_vidcomic(u32 moby)
{
    u32 *slot;
    s32 i;

    i = 0;
    slot = holo_shield_slots_vidcomic_1_special_edition;
    for (; i < 4; i++, slot++) {
        if (*slot == 0) {
            *slot = moby;
            return;
        }
    }
}
/* localdecomp:end func_L36_00382150 */

/* localdecomp:start func_L36_00382188 */
extern u32 holo_shield_slots_vidcomic_1_special_edition[4];

/* Returns 1 when all four slots at `holo_shield_slots_vidcomic_1_special_edition` are in use, else 0. */
s32 holo_shield_slots_full_vidcomic(void)
{
    u32 *slot;
    s32 i;

    i = 0;
    slot = holo_shield_slots_vidcomic_1_special_edition;
    for (; i < 4; i++, slot++) {
        if (*slot == 0)
            return 0;
    }
    return 1;
}
/* localdecomp:end func_L36_00382188 */

/* localdecomp:start func_L36_003821C0 */
extern int holo_shield_slots_veldin[];
/* Removes a Holo Shield from the four shield slots. Returns 1 if it was there, else 0. */
int holo_shield_slot_remove_vidcomic(int shield)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (holo_shield_slots_veldin[i] == shield) {
            holo_shield_slots_veldin[i] = 0;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L36_003821C0 */
