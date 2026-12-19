#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001602F8();
extern s32 func_001602F8(DmeItem *, s32 *);
/* --- end of declarations from other files --- */

extern s32 func_00160CE8(DmeItem *);
extern s32 func_00161B50(s32, s32 *);

/* localdecomp:start func_001602F8 */
s32 func_001602F8(DmeItem *ctx, s32 *out) {
    s32 result;

    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags) {
        return 12;
    }
    if (!ctx->cached) {
        result = func_00161B50(ctx->index, &ctx->cached);
        if (result) {
            return result;
        }
    }
    *out = ctx->cached;
    return 0;
}
/* localdecomp:end func_001602F8 */
