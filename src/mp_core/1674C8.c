#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern PoolEntry *func_001674C8(DmePool *);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_001674C8 */
PoolEntry *func_001674C8(DmePool *pool) {
    PoolEntry *entry = pool->entries;
    u32 i;

    for (i = 0; i < pool->count; i++, entry++) {
        if (entry->active == 0) {
            func_0011D534(entry, 0, sizeof(PoolEntry));
            return entry;
        }
    }
    return 0;
}
/* localdecomp:end func_001674C8 */
