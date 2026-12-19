#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163AB8();
/* --- end of declarations from other files --- */

extern s32 func_00167150(void *);
extern s32 func_00164970(DmeService *);
extern s32 func_001650A8(DmeService *);
extern s32 func_00165260(DmeService *);

/* localdecomp:start func_00163AB8 */
s32 func_00163AB8(DmeService *ctx) {
    s32 result;

    if (!ctx) {
        return 2;
    }
    if (func_00167150(ctx->context)) {
        return 7;
    }

    result = func_00164970(ctx);
    if (result) {
        return result;
    }

    result = func_001650A8(ctx);
    if (result) {
        return result;
    }

    return func_00165260(ctx);
}
/* localdecomp:end func_00163AB8 */
