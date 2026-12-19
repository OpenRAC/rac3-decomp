#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00163F78(DmeService *ctx, DmeRemote *item);
/* --- end of declarations from other files --- */

extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);

/* localdecomp:start func_00163F78 */
void func_00163F78(DmeService *ctx, DmeRemote *item) {
    s32 index = func_001646B0(ctx, item);

    if (index == -2) {
        func_00166490(ctx->context, item);
        return;
    }

    ctx->entries[index].active = 1;
}
/* localdecomp:end func_00163F78 */
