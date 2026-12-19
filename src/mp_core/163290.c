#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00163290();
/* --- end of declarations from other files --- */

extern s32 func_00165ED0(void *, DmeRemote *, s32, u32 *, u32 *, u32 *);

/* localdecomp:start func_00163290 */
s32 func_00163290(DmeService *ctx, u32 index, u32 *y0, u32 *x0, u32 *y1, u32 *x1) {
    u32 x = 0;
    u32 y = 0;
    u32 extra = 0;

    if (!ctx) {
        return 2;
    }
    if (index >= ctx->count) {
        return 2;
    }
    if (!y0) {
        return 2;
    }
    if (!y1) {
        return 2;
    }
    if (!x0) {
        return 2;
    }
    if (!x1) {
        return 2;
    }

    *x0 = 0;
    *y0 = 0;
    *x1 = 0;
    *y1 = 0;

    if (ctx->entries[index].first != 0) {
        if (func_00165ED0(ctx->context, ctx->entries[index].first, 0, &x, &y, &extra) != 0) {
            return 0;
        }
        *x0 += x;
        *y0 += y;
        if (func_00165ED0(ctx->context, ctx->entries[index].first, 1, &x, &y, &extra) != 0) {
            return 0;
        }
        *x1 += x;
        *y1 += y;
    }

    if (ctx->entries[index].second != 0) {
        if (func_00165ED0(ctx->context, ctx->entries[index].second, 0, &x, &y, &extra) != 0) {
            return 0;
        }
        *x0 += x;
        *y0 += y;
        if (func_00165ED0(ctx->context, ctx->entries[index].second, 1, &x, &y, &extra) != 0) {
            return 0;
        }
        *x1 += x;
        *y1 += y;
    }
    return 0;
}
/* localdecomp:end func_00163290 */
