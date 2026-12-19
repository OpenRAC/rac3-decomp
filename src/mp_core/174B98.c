#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern s32 func_0017C2B8(void *);
extern s32 func_00175AC0(s32, s32);

/* localdecomp:start func_00174B98 */
s32 func_00174B98(void *connection, s32 status) {
    PeerSlot *slot = func_001750C8(connection);

    if (!slot) {
        return 23;
    }
    slot->status = status;
    return func_00175AC0(func_0017C2B8(slot->handle), 42);
}
/* localdecomp:end func_00174B98 */
