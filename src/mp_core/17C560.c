#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0017C560(ChannelSet *set);
/* --- end of declarations from other files --- */


/* localdecomp:start func_0017C560 */
void func_0017C560(ChannelSet *set) {
    u32 i;

    set->state = 1;
    set->count = 0;
    set->cursor = 0;
    for (i = 0; i < 64; i++) {
        set->slots[i].active = 0;
        set->slots[i].size = 0;
    }
}
/* localdecomp:end func_0017C560 */
