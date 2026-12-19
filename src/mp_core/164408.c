#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00164408(DmeService *ctx, s32 unused, s32 status);
/* --- end of declarations from other files --- */

extern s32 func_00166100(DmeEndpointState *, u32 *, s32 *);

/* localdecomp:start func_00164408 */
void func_00164408(DmeService *ctx, s32 unused, s32 status) {
    u32 data = 0;
    s32 size = 0;

    if (status == 0) {
        if (func_00166100(ctx->context, &data, &size) == 0) {
            ctx->callback((void *)data, size, 0);
        }
    } else {
        ctx->callback(0, 0, 5);
    }
}
/* localdecomp:end func_00164408 */
