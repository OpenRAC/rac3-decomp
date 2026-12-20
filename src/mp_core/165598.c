#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00165598(DmeService *, s32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00165598 */
s32 func_00165598(DmeService *ctx, s32 *out) {
    DmePeerRef *entry;
    u32 index;

    if (!out) {
        return 2;
    }

    entry = ctx->entries;
    *out = -2;
    index = 0;
    while (index < ctx->count) {
        if (entry->type == 3) {
            *out = index;
            entry->type = 4;
            break;
        }
        if (entry->type == 6) {
            *out = index;
            entry->type = 7;
            break;
        }
        index++;
        entry++;
    }
    return 0;
}
/* localdecomp:end func_00165598 */
