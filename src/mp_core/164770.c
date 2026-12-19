#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00164770(DmeService *ctx);
/* --- end of declarations from other files --- */

extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_00164770 */
s32 func_00164770(DmeService *ctx) {
    DmePeerRef *entry;
    u32 i;

    if (ctx == 0) {
        return -2;
    }

    entry = ctx->entries;
    for (i = 0; i < ctx->count; i++, entry++) {
        if (entry->type == 0) {
            func_0011D534(entry, 0, sizeof(DmePeerRef));
            entry->first = 0;
            entry->second = 0;
            return i;
        }
    }
    return -2;
}
/* localdecomp:end func_00164770 */
