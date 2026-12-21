#include "common.h"

/* localdecomp:start func_L39_0051A3B8 */
/*
 * net_rpc_send_rslv: Sends the RPC command 0 with the argument 0x52534C56 (the ASCII letters
 * 'RSLV' reversed) through the context's RPC client (func_00148A68) and returns 0, or -1 if the
 * lock could not be retaken. The argument arg is unused. It looks like a resolver reset or
 * release request; this is not confirmed.
 */
typedef struct S_0051A3B8 { char pad[0x14]; char f14[0x40]; s32 f54; } S_0051A3B8;
extern S_0051A3B8 *func_L39_005190E8(s32);
extern void func_L39_005190C8(void);
extern void func_148A68(void *, s32, s32, s32);
extern s32 func_L39_00519058(void);
extern s32 func_L39_005192A8(S_0051A3B8 *, s32);
s32 func_L39_0051A3B8(s32 unused) {
    S_0051A3B8 *ctx = func_L39_005190E8(0);
    if (ctx == 0) return -1;
    func_L39_005190C8();
    func_148A68(ctx->f14, ctx->f54, 0, 0x52534C56);
    if (func_L39_00519058() < 0) {
        return func_L39_005192A8(ctx, -1);
    }
    return func_L39_005192A8(ctx, 0);
}
/* localdecomp:end func_L39_0051A3B8 */
