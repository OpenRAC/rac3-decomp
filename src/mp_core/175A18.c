#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_00175108(void *);
extern PeerRecipient *func_00175160(PeerSlot *, u32);
extern s32 func_001754B0(PeerSlot *, PeerRecipient *);

/* localdecomp:start func_00175A18 */
s32 func_00175A18(void *handle) {
    PeerSlot *ctx = func_00175108(handle);
    s32 i;
    PeerRecipient *entry;
    s32 result;

    if (!ctx) {
        return -1;
    }

    ctx->ready = ctx->enabled = 1;
    i = 0;
    while (i < ctx->capacity) {
        entry = func_00175160(ctx, i++);
        if (!entry) {
            return 0x17;
        }
        if (!entry->active)
            continue;
        if (entry->complete)
            continue;
        result = func_001754B0(ctx, entry);
        if (result) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_00175A18 */
