#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00156AE8(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
extern s32 func_00156BA8(DmeRequest *, u32, void (*)(DmeRequest *, s32, u32, u32));
/* --- end of declarations from other files --- */

extern const char D_001B77E8[];
extern const char D_001B78B0[];
extern const char D_001B7A40[];
extern s32 func_00154418(DmeRequest *, u32, const char *);
extern s32 func_001532C8(DmeTime *);
extern s32 func_00154608(DmeRequest *, const char *, const char *);

/* localdecomp:start func_00156AE8 */
s32 func_00156AE8(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32, u32)) {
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
    status = func_00154608(session, D_001B78B0, D_001B77E8);
    if (!status) {
        session->pending = 5;
        func_001532C8(&session->transfer->timer);
        session->transfer->onAddress = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end func_00156AE8 */
/* localdecomp:start func_00156BA8 */
s32 func_00156BA8(DmeRequest *session, u32 service, void (*callback)(DmeRequest *, s32, u32, u32)) {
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
    status = func_00154418(session, service, D_001B7A40);
    if (!status) {
        session->pending = 6;
        func_001532C8(&session->transfer->timer);
        session->transfer->onPort = callback;
        session->transfer->id = service;
    }
    return status;
}
/* localdecomp:end func_00156BA8 */
