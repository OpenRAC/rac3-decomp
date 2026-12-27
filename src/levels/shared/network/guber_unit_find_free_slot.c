#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/guber.h"

/* localdecomp:start func_L40_0053F498 */
extern struct GuberUnit unit_table[];

/*
 * Finds the first free entry of the 50-entry unit table `unit_table` (the byte +0x31 is 0).
 * @return the index, or -1.
 */
s32 guber_unit_find_free_slot(void) {
    s32 i;
    for (i = 0; i < 50; i++) {
        if (unit_table[i].active == 0) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L40_0053F498 */
