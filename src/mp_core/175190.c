#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern PeerRecipient *func_00175160(PeerSlot *, u32);
extern s32 func_001754B0(PeerSlot *, PeerRecipient *);

/* localdecomp:start func_00175190 */
s32 func_00175190(DmeConnection *id, s32 key) {
    PeerSlot *ctx;
    PeerRecipient *entry;
    s32 result;

    ctx = func_001750C8(id);
    if (ctx == 0) {
        return 0x17;
    }
    entry = func_00175160(ctx, key);
    if (entry == 0) {
        return 0x17;
    }
    entry->active = 1;
    if (ctx->enabled) {
        result = func_001754B0(ctx, entry);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
/* localdecomp:end func_00175190 */
