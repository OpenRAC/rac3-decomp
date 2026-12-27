#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/net_rpc_send_rslv.h"

/* localdecomp:start func_L39_0051A3B8 */
typedef struct NetContext {
    /* 0x00 */ char pad[0x14];
    /* 0x14 */ char unk_14[0x40];
    /* 0x54 */ s32 unk_54;
} NetContext;
extern NetContext *net_context_get(s32);
extern void net_unlock(void);
extern void net_rpc_command_fifteen(void *, s32, s32, s32);
extern s32 net_lock(void);
extern s32 net_return(NetContext *, s32);
/*
 * Stops the host lookup that is going on. The argument arg is unused. It looks like a resolver
 * reset or release request; this is not confirmed.
 */
s32 net_rpc_send_rslv(s32 unused) {
    NetContext *ctx = net_context_get(0);
    if (ctx == 0) return -1;
    net_unlock();
    net_rpc_command_fifteen(ctx->unk_14, ctx->unk_54, 0, 0x52534C56);
    if (net_lock() < 0) {
        return net_return(ctx, -1);
    }
    return net_return(ctx, 0);
}
/* localdecomp:end func_L39_0051A3B8 */
