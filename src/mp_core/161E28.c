#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);
extern s32 func_001520D8(void *, unsigned long);
extern s32 func_00162628(DmeWriteCursor *);

/* localdecomp:start func_00161E28 */
s32 func_00161E28(DmeWriteCursor *ctx, u32 size) {
    u8 **data;

    if (!ctx) {
        return 2;
    }
    if (size <= 8) {
        return 2;
    }

    func_0011D534(ctx, 0, sizeof(*ctx));
    data = &ctx->data;
    if (func_001520D8(data, (unsigned long)size)) {
        return 3;
    }
    if (!*data) {
        return 3;
    }

    ctx->size = size;
    return func_00162628(ctx);
}
/* localdecomp:end func_00161E28 */
