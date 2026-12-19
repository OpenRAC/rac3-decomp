#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern DmeBlock *func_00162300(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

extern s32 func_00162808(DmeWriteCursor *, DmeBlock *, DmeBlock **);
extern s32 func_00162628(DmeWriteCursor *);
extern s32 func_001628C0(DmeWriteCursor *);
extern s32 func_00162930(DmeWriteCursor *);

/* localdecomp:start func_00162100 */
s32 func_00162100(DmeWriteCursor *ctx, void *data, u32 size) {
    DmeBlock *entry;
    DmeBlock *successor;
    s32 status;

    if (ctx == 0 || ctx->data == 0 || ctx->field == 0 || ctx->size == 0) {
        return 2;
    }
    if (data == 0) {
        return 2;
    }
    if (size == 0) {
        return 2;
    }

    entry = func_00162300(ctx);
    if (entry == 0) {
        return 1;
    }
    status = func_00161F78(ctx, entry, data, size);
    if (status == 0) {
        entry = func_00162300(ctx);
        if (entry == 0) {
            return 1;
        }
        if (entry->next != 0) {
            successor = entry->next;
            ctx->field = successor;
            entry->next = successor->next;
            successor->next = entry;
        }
        if (ctx->offset == ctx->size)
            ctx->offset = 0;
        return 0;
    }
    return status;
}
/* localdecomp:end func_00162100 */

/* localdecomp:start func_001621E8 */
s32 func_001621E8(DmeWriteCursor *pool, DmeBlock *block) {
    DmeBlock *prev = 0;
    s32 result;

    if (!pool || !pool->data || !pool->field || !pool->size) {
        return 2;
    }
    if (!block) {
        return 2;
    }

    if (block != pool->field) {
        result = func_00162808(pool, block, &prev);
        if (result) {
            return result;
        }
        prev->next = block->next;
        pool->used -= ((block->size + 3) & ~3U) + 8;
    } else {
        if (!block->next) {
            pool->minimum = 0;
            pool->offset = 0;
            pool->used = 0;
            result = func_00162628(pool);
            if (result) {
                return result;
            }
        } else {
            pool->field = block->next;
            pool->used -= ((block->size + 3) & ~3U) + 8;
        }
    }

    result = func_001628C0(pool);
    if (result) {
        return result;
    }
    return func_00162930(pool);
}
/* localdecomp:end func_001621E8 */
