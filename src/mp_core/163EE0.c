#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00163EE0(DmeService *ctx, DmeRemote *peer);
/* --- end of declarations from other files --- */

extern s32 func_001646B0(DmeService *, DmeRemote *);
extern void func_00166490(DmeEndpointState *, DmeRemote *);

/* localdecomp:start func_00163EE0 */
void func_00163EE0(DmeService *ctx, DmeRemote *peer) {
    s32 index;

    if (peer == 0) {
        ctx->active = 1;
        return;
    }

    index = func_001646B0(ctx, peer);
    if (index == -2) {
        func_00166490(ctx->context, peer);
        return;
    }

    ctx->entries[index].ready = 1;
}
/* localdecomp:end func_00163EE0 */
