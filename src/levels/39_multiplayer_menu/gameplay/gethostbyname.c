#include "common.h"
/* localdecomp:start func_L39_0051A230 */
/*
 * gethostbyname: gethostbyname-style lookup: resolves the name arg through the resolver RPC
 * (func_001486F8, command 0x41) and, on success, fills the static host record D_L39_00453EF8
 * (alias list D_L39_0046F568, family 2, length 4, one address in D_L39_00453DF0 listed in
 * D_L39_0046F570) and returns it. On failure it returns 0 and sets the thread's resolver error
 * word (+0x10, h_errno): 1 for -0x1F4 or -0x203 (host not found), 2 for -0x204, 3 for -0x205, 4
 * for -0x206, -1 otherwise (with errno from net_error_to_errno).
 */
typedef struct C_0051A098 { char p0[0x14]; char f14[0x40]; s32 f54; } C_0051A098;
typedef struct { void *h_name; void *h_aliases; s32 h_addrtype; s32 h_length; void *h_addr_list; } R_0051A230;
typedef struct { u8 pad0[0x10]; s32 h_addr_list; } C_0051A230;
extern R_0051A230 D_L39_00453EF8;
extern u8 D_L39_00453DF0[];
extern u8 D_L39_0046F568[];
extern void *D_L39_0046F570[];
extern C_0051A098 *func_L39_005190E8(s32);
extern s32 func_L39_005192A8(C_0051A098 *, s32);
extern void func_L39_005190C8(void);
extern s32 func_L39_00519058(void);
extern s32 func_L39_00519468(s32);
extern void func_L39_00519408(void *, void *);
extern s32 func_001486F8(void *, s32, s32, void *, s32, s32, s32);

R_0051A230 *func_L39_0051A230(s32 name) {
    u8 addr_bytes[16];
    C_0051A098 *ctx;
    R_0051A230 *host = &D_L39_00453EF8;
    s32 rpc_result;
    s32 code;

    ctx = func_L39_005190E8(0);
    if (ctx == 0) {
        return 0;
    }
    ((C_0051A230 *)ctx)->h_addr_list = 0;
    func_L39_005190C8();
    rpc_result = func_001486F8(ctx->f14, ctx->f54, 0x41, addr_bytes, name, 0, 0);
    if (func_L39_00519058() < 0) {
        ((C_0051A230 *)ctx)->h_addr_list = -1;
        func_L39_005192A8(ctx, -1);
        goto fail;
    }
    if (rpc_result < 0) {
        if (rpc_result == -0x1F4 || rpc_result == -0x203) {
            ((C_0051A230 *)ctx)->h_addr_list = 1;
            func_L39_005192A8(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x204) {
            ((C_0051A230 *)ctx)->h_addr_list = 2;
            func_L39_005192A8(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x205) {
            ((C_0051A230 *)ctx)->h_addr_list = 3;
            func_L39_005192A8(ctx, 0);
            goto fail;
        } else if (rpc_result == -0x206) {
            ((C_0051A230 *)ctx)->h_addr_list = 4;
            func_L39_005192A8(ctx, 0);
            goto fail;
        }
def:
        ((C_0051A230 *)ctx)->h_addr_list = -1;
        func_L39_005192A8(ctx, func_L39_00519468(rpc_result));
        goto fail;
    }
    host->h_name = 0;
    host->h_aliases = D_L39_0046F568;
    host->h_addrtype = 2;
    host->h_length = 4;
    func_L39_00519408(D_L39_00453DF0, addr_bytes);
    ((C_0051A230 *)ctx)->h_addr_list = 0;
    D_L39_0046F570[0] = D_L39_00453DF0;
    host->h_addr_list = D_L39_0046F570;
    func_L39_005192A8(ctx, 0);
    return host;
fail:
    return 0;
}
/* localdecomp:end func_L39_0051A230 */
