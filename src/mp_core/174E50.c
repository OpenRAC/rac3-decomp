#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *D_001E7DF8[4];
extern PeerSlot *func_001750C8(void *);
extern s32 func_0017C1B0(void *);
extern void func_0017C2E8(void *);
extern s32 func_00175060(DmeConnection *);

/* localdecomp:start func_00174E50 */
s32 func_00174E50(DmeConnection *connection) {
    PeerSlot *slot = func_001750C8(connection);

    if (!slot) {
        return 23;
    }
    func_0017C1B0(slot->handle);
    func_0017C2E8(slot->handle);
    slot->active = 0;
    slot->handle = 0;
    slot->status = 0;
    func_00175060(connection);
    return 0;
}
/* localdecomp:end func_00174E50 */
