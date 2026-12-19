#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016A9C0();
/* --- end of declarations from other files --- */

extern AddressState D_001D7E08;
extern AddressOps *D_001A1B6C;
extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern s32 func_0016E578(s32);
extern void *func_0011D534(void *, s32, u32);

/* localdecomp:start func_0016A9C0 */
s32 func_0016A9C0(void (*const *value)(void *, s32)) {
    SocketOptions params;
    AddressState *state;
    s32 result = 0;
    s32 error;

    error = func_0016A6F8();
    if (error) {
        return error;
    }

    state = &D_001D7E08;
    if (state->active) {
        result = 1;
        goto done;
    }

    func_0011D534(&params, 0, sizeof(params));
    params.flags = 3;
    error = D_001A1B6C->create(&state->handle, 0, 0, &params);
    if (!error) {
        state->callback = *value;
        state->active = 1;
        goto done;
    }
    result = func_0016E578(error);

done:
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016A9C0 */
