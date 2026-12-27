#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_004C0ED0 */
typedef struct {
    s32 key;
    s32 val;
} VendorLevelSlot;

extern VendorLevelSlot vendor_level_slot_table[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DAE00, 8");

/* Looks a0 up in a key/value table ended by a negative key; -1 when absent. */
s32 vendor_level_slot_find(s32 a0) {
    s32 i;

    for (i = 0; (vendor_level_slot_table[i].key >= 0) & (i < 60); i++) {
        if (a0 == vendor_level_slot_table[i].key) {
            return vendor_level_slot_table[i].val;
        }
    }
    return -1;
}
/* localdecomp:end func_L01_004C0ED0 */
