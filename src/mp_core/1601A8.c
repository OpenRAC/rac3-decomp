#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001601A8();
/* --- end of declarations from other files --- */

extern s32 func_00160CE8(DmeItem *);
extern s32 func_00161A98(s32, s32 *);

/* localdecomp:start func_001601A8 */
s32 func_001601A8(DmeItem *ctx, s32 *out) {
    if (!func_00160CE8(ctx)) {
        return 2;
    }
    if (ctx->options.flags != 0 && ctx->options.flags != 2) {
        return 12;
    }
    return func_00161A98(ctx->index, out);
}
/* localdecomp:end func_001601A8 */
