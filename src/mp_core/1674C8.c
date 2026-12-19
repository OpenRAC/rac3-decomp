#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 active;
    u8 data[0x80];
} PoolEntry;
typedef struct {
    u8 pad0[4];
    PoolEntry *entries;
    u8 pad8[0x44];
    u32 count;
} DmePool;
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
