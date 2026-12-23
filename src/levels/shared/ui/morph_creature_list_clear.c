#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/morph_creature_list_clear.h"

/* localdecomp:start func_L39_00528A88 */
extern s32 morph_creature_list_last_slot[];

/* from rac4-decomp's func_004F4E58 */
/* Empties the list of 16 morphed creatures. */
void morph_creature_list_clear(void) {
    s32 i;
    s32 *slot;
    i = 15;
    slot = morph_creature_list_last_slot;
    do {
        *slot = 0;
        i--;
        slot--;
    } while (i >= 0);
}
/* localdecomp:end func_L39_00528A88 */

/* localdecomp:start func_L39_00528AB8 */
extern s32 morph_creature_list[];

/* Returns 1 when all 16 slots of the creature list are in use, else 0. */
s32 morph_creature_list_is_full(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        if (morph_creature_list[i] == 0) {
            return 0;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_00528AB8 */

/* localdecomp:start func_L39_00528AF0 */
extern s32 morph_creature_count[];
extern s32 morph_creature_list[];
extern s32 morph_creature_count_b;
/* Removes the creature from the creature list, if it is there, and updates the creature count. */
void morph_creature_list_remove(s32 creature) {
    s32 count = morph_creature_count[0];
    s32 i = 0;
    s32 *slot = morph_creature_list;
    do {
        if (*slot == creature) {
            *slot = 0;
            count--;
            break;
        }
        i++;
        slot++;
    } while (i < 16);
    morph_creature_count_b = count;
}
/* localdecomp:end func_L39_00528AF0 */
