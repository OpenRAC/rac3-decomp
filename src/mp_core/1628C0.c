#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001628C0(DmeWriteCursor *);
extern s32 func_00162930(DmeWriteCursor *);
/* --- end of declarations from other files --- */

extern DmeBlock *func_00162300(DmeWriteCursor *);

/* localdecomp:start func_001628C0 */
s32 func_001628C0(DmeWriteCursor *ctx) {
    u32 minimum = ctx->size;
    DmeBlock *node = func_00162300(ctx);
    while (node != 0) {
        u32 offset = (u32)((u8 *)node - ctx->data);
        DmeBlock *next = 0;
        if (offset < minimum)
            minimum = offset;
        if (node != 0)
            next = node->next;
        node = next;
    }
    ctx->minimum = minimum;
    return 0;
}
/* localdecomp:end func_001628C0 */

/* localdecomp:start func_00162930 */
s32 func_00162930(DmeWriteCursor *arena) {
    DmeBlock *block;
    u32 maximum;
    u32 end;

    block = func_00162300(arena);
    maximum = 0;
    while (block != 0) {
        end = (u32)((u8 *)block + ((block->size + 3) & ~3U) - arena->data) + 8;
        block = block->next;
        if (maximum < end)
            maximum = end;
    }
    arena->offset = (maximum + 3) & ~3U;
    if (arena->offset == arena->size)
        arena->offset = 0;
    return 0;
}
/* localdecomp:end func_00162930 */
