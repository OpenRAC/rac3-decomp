#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_001771D0(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort);
/* --- end of declarations from other files --- */

extern PeerTransportApi *D_001A1B78;
extern u32 D_0023FFF8;
extern u32 func_00151FA8(const char *);

/* localdecomp:start func_001771D0 */
s32 func_001771D0(PeerState *ctx, void *buffer, s32 capacity, u32 *outAddress, u32 *outPort) {
    PeerReceiveInfo info;

    *outAddress = 0;
    *outPort = 0;
    info.size = 0;
    D_001A1B78->refresh(ctx->handle);
    D_001A1B78->getAddress(ctx->handle, 0, &info.address, &info.port);
    if (D_001A1B78->receive(ctx->handle, 0, buffer, capacity, &info.size)) {
        return -1;
    }
    if (info.size != 0) {
        if (ctx->port == *outPort) {
            if (info.address == func_00151FA8(ctx->address)) {
                return 0;
            }
        }
        D_0023FFF8 += info.size;
        *outAddress = info.address;
        *outPort = info.port;
    }
    return info.size;
}
/* localdecomp:end func_001771D0 */
