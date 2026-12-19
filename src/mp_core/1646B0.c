#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001646B0(DmeService *, DmeRemote *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_001646B0 */
s32 func_001646B0(DmeService *ctx, DmeRemote *peer)
{
    u32 i;
    DmePeerRef *ref;

    for (i = 0; i < ctx->count; i++) {
        ref = &ctx->entries[i];
        if (peer == ref->first) {
            return i;
        }
        if (peer == ref->second) {
            return i;
        }
    }
    return -2;
}
/* localdecomp:end func_001646B0 */
