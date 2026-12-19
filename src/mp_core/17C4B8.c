#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern ChannelSet *func_0017C4B8(void);
/* --- end of declarations from other files --- */

extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_0017C4B8 */
ChannelSet *func_0017C4B8(void) {
    ChannelSet *table = 0;
    u32 i;

    func_00152150(&table, 0x4010);
    if (table != 0) {
        table->field04 = 0;
        table->state = 1;
        table->count = 0;
        table->cursor = 0;
        for (i = 0; i < 64; i++) {
            table->slots[i].active = 0;
            table->slots[i].size = 0;
        }
    }
    return table;
}
/* localdecomp:end func_0017C4B8 */
