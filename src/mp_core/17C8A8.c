#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern struct ReplyTable *func_0017C8A8(void);
/* --- end of declarations from other files --- */

typedef struct ReplySlot {
    u32 state;
    u32 count;
    u8 padding[0x1F8];
} ReplySlot;
typedef struct ReplyTable {
    u32 count;
    u32 capacity;
    u32 flags;
    ReplySlot entries[64];
} ReplyTable;
extern s32 func_00152150(void *, unsigned long);

/* localdecomp:start func_0017C8A8 */
ReplyTable *func_0017C8A8(void) {
    ReplyTable *table = 0;
    u32 i;

    func_00152150(&table, sizeof(ReplyTable));
    if (table != 0) {
        table->count = 0;
        table->capacity = 0;
        table->flags = 0;
        for (i = 0; i < 64; i++) {
            table->entries[i].state = 0;
            table->entries[i].count = 0;
        }
    }
    return table;
}
/* localdecomp:end func_0017C8A8 */
