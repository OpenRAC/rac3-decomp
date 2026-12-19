#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00175060(DmeConnection *);
/* --- end of declarations from other files --- */

extern PeerSlot *D_001E7DF8[4];
extern s32 func_001521C0(void *);

/* localdecomp:start func_00175060 */
s32 func_00175060(DmeConnection *ctx) {
    PeerSlot **slot;
    PeerSlot *entry;

    if (ctx == 0) {
        return 0x17;
    }
    slot = &D_001E7DF8[ctx->transport];
    entry = *slot;
    if (entry == 0) {
        return 0x17;
    }
    if (entry->items != 0) {
        func_001521C0(&entry->items);
    }
    func_001521C0(slot);
    *slot = 0;
    return 0;
}
/* localdecomp:end func_00175060 */
