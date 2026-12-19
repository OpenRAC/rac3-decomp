#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00161F78 */
extern s32 func_00162690();
extern s32 func_00162738(DmeWriteCursor *buffer, DmeBlock **selected, u32 size);
extern void *func_0011D380(void *, const void *, u32);

s32 func_00161F78(DmeWriteCursor *ctx, DmeBlock *entry, const void *data, u32 size) {
    u32 avail = 0;
    DmeBlock *block;
    s32 ret;

    if (ctx == 0 || ctx->data == 0 || ctx->field == 0 || ctx->size == 0) {
        return 2;
    }
    if (entry == 0) {
        return 2;
    }
    if (size == 0) {
        return 2;
    }
    if (entry->size == 0) {
        ret = func_00162690(ctx, &avail);
        if (ret != 0) {
            return ret;
        }
        if (avail < size) {
            ret = 3;
            goto end;
        }
        entry->size = size;
        entry->next = 0;
        if (data != 0) {
            func_0011D380((u8 *)entry + 8, data, size);
        }
        ctx->offset += (size + 3) & ~3;
        ctx->used += (size + 3) & ~3;
    } else {
        ret = func_00162738(ctx, &entry, size + 8);
        if (ret != 0) {
            return ret;
        }
        block = (DmeBlock *)(ctx->data + ctx->offset);
        block->next = entry->next;
        block->size = size;
        if (data != 0) {
            func_0011D380((u8 *)block + 8, data, size);
        }
        ctx->offset += ((size + 3) & ~3) + 8;
        ctx->used += ((size + 3) & ~3) + 8;
        entry->next = block;
    }
    if (ctx->offset == ctx->size) {
        ctx->offset = 0;
    }
    return 0;
end:
    return ret;
}
/* localdecomp:end func_00161F78 */
