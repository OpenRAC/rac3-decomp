#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);
extern s32 dme_heap_alloc(void *, unsigned long);
extern s32 dme_block_init_head(DmeWriteCursor *);

/* localdecomp:start dme_block_pool_create */
/* dme_block_pool_create: Allocate a packet pool of the requested size and install an empty
 * block. Return zero or an argument or allocation error. */
s32 dme_block_pool_create(DmeWriteCursor *pool, u32 size) {
    u8 **storage;

    if (!pool) {
        return 2;
    }
    if (size <= 8) {
        return 2;
    }

    func_0011D534(pool, 0, sizeof(*pool));
    storage = &pool->data;
    if (dme_heap_alloc(storage, (unsigned long)size)) {
        return 3;
    }
    if (!*storage) {
        return 3;
    }

    pool->size = size;
    return dme_block_init_head(pool);
}
/* localdecomp:end dme_block_pool_create */
