#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_0053F498 */
typedef struct { u8 pad[49]; u8 b31; u8 pad2[18]; } GuberUnitSlot;
extern GuberUnitSlot unit_table[];

/* guber_unit_find_free_slot: finds the first free entry of the 50-entry unit table `unit_table` (the byte +0x31 is 0).
 * @return the index, or -1 */
s32 guber_unit_find_free_slot(void) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (unit_table[i].b31 == 0) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053F498 */
