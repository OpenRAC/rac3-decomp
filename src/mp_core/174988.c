#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern PeerSlot *func_001750C8(void *);
extern s32 func_00175AC0(s32, s32);
extern s32 func_00175360(s32);
extern s32 func_0017C2D0(PeerState *, s32, s32, s32);

/* localdecomp:start func_00174988 */
s32 func_00174988(DmeConnection *id, s32 value) {
    PeerSlot *ctx;
    s32 index;
    s32 result;

    ctx = func_001750C8(id);
    if (ctx == 0) {
        return 0x17;
    }

    index = func_00175360(value);
    result = func_0017C2D0(ctx->handle, index, 0, 0);
    return func_00175AC0(result, 0x2A);
}
/* localdecomp:end func_00174988 */
