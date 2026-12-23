#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00557C80 */
extern s32 morphed_critter_list_last_slot[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the 16-slot list of morphed animals that were not players, from the last slot down. */
void morphed_critter_list_clear(void) {
    s32 i;
    s32 *slot;
    i = 15;
    slot = morphed_critter_list_last_slot;
    do {
        *slot = 0;
        i--;
        slot--;
    } while (i >= 0);
}
/* localdecomp:end func_L39_00557C80 */

/* localdecomp:start func_L39_00557CB0 */
extern s32 morphed_critter_list[];

/* Returns 1 when all 16 slots of the critter list are taken, else 0. */
s32 morphed_critter_list_full(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (morphed_critter_list[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00557CB0 */

/* localdecomp:start func_L39_00557CE8 */
extern int morphed_critter_list[16];
/* Removes a moby from the critter list, if it is there. */
void morphed_critter_list_remove(int moby) {
    int i;
    for (i = 0; i < 16; i++) {
        if (morphed_critter_list[i] == moby) {
            morphed_critter_list[i] = 0;
            return;
        }
    }
}
/* localdecomp:end func_L39_00557CE8 */
