#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { u32 reserved; u32 id; u32 field08; u32 field0C; u32 field10; u32 field14; u32 field18; } PeerConfig;
extern PeerSlot *func_001750C8(void *);
extern s32 func_00175AC0(s32, s32);
extern PeerRecipient *func_00175160(PeerSlot *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_0017C218(PeerState *, PeerParamsBlock *);

/* localdecomp:start func_00175298 */
s32 func_00175298(DmeConnection *index, const PeerConfig *request) {
    PeerParamsBlock params;
    PeerSlot *context;
    PeerRecipient *entry;
    s32 result;

    context = func_001750C8(index);
    if (!context) {
        return 0x17;
    }
    entry = func_00175160(context, request->id);
    if (!entry) {
        return 0x17;
    }

    func_0011D534(&params, 0, sizeof(params));
    params.field04 = request->field08;
    params.field0C = request->field0C;
    params.field00 = request->field10;
    params.field08 = request->field14;
    params.field10 = request->field18;
    params.id = request->id;
    params.flags = 0;

    result = func_00175AC0(func_0017C218(context->handle, &params), 0x2A);
    if (result != 0) {
        return result;
    }
    entry->configured = 1;
    return result;
}
/* localdecomp:end func_00175298 */
