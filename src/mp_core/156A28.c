#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00156A28(DmeRequest *, u32, void (*)(DmeRequest *, s32, s32, s32));
/* --- end of declarations from other files --- */

extern const char D_001B77E8[];
extern const char D_001B7870[];
extern s32 func_001532C8(DmeTime *);
extern s32 func_00154608(DmeRequest *, const char *, const char *);

/* localdecomp:start func_00156A28 */
s32 func_00156A28(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, s32, s32)) {
    s32 status;

    if (!session) {
        return 2;
    }
    if (session->pending) {
        return 7;
    }
    if (!callback) {
        return 2;
    }
    if (func_00156F98(session)) {
        return 3;
    }
    status = func_00154608(session, D_001B7870, D_001B77E8);
    if (!status) {
        session->pending = 4;
        func_001532C8(&session->transfer->timer);
        session->transfer->onStatus = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end func_00156A28 */
