#include "common.h"

/* localdecomp:start func_L39_0051A098 */
/*
 * net_close: close(fd): closes a socket. Closes its endpoint handle with the RPC
 * (func_001488A8), unlinks the record from the socket list (D_L39_0046F550, tail
 * D_L39_0046F554), closes and frees every child on the +0x54 list, and frees the record. Fails
 * with errno 9 for an unknown descriptor; an RPC error is mapped by net_error_to_errno. Returns
 * 0 or -1.
 */
typedef struct N_0051A098 N_0051A098;
struct N_0051A098 {
    N_0051A098 *next_sock;
    N_0051A098 *prev_sock;
    s32 id;
    s32 fC;
    char p10[0x44];
    N_0051A098 *children;
    char p58[0x14];
    s32 close_arg;
};
typedef struct C_0051A098 { char p0[0x14]; char f14[0x40]; s32 children; } C_0051A098;
extern N_0051A098 *D_L39_0046F550 __attribute__((section(".data")));
extern N_0051A098 *D_L39_0046F554 __attribute__((section(".data")));
extern C_0051A098 *func_L39_005190E8(s32);
extern N_0051A098 *func_L39_00519388(s32);
extern void func_L39_005190C8(void);
extern s32 func_1488A8(void *, s32, s32, s32);
extern s32 func_L39_00519058(void);
extern void func_L39_00519018(void *);
extern s32 func_L39_00519468(s32);
extern s32 func_L39_005192A8(C_0051A098 *, s32);

s32 func_L39_0051A098(s32 fd) {
    C_0051A098 *ctx;
    N_0051A098 *sock;
    N_0051A098 *child;
    N_0051A098 *next_sock;
    N_0051A098 *prev_sock;
    s32 rpc_err;

    ctx = func_L39_005190E8(0);
    if (ctx == 0) {
        return -1;
    }
    sock = func_L39_00519388(fd);
    if (sock == 0) {
        return func_L39_005192A8(ctx, 9);
    }
    rpc_err = 0;
    if (sock->fC != 0) {
        func_L39_005190C8();
        rpc_err = func_1488A8(ctx->f14, ctx->children, sock->fC, sock->close_arg);
        if (func_L39_00519058() < 0) {
            return func_L39_005192A8(ctx, -1);
        }
    }
    prev_sock = sock->prev_sock;
    next_sock = sock->next_sock;
    if (next_sock != 0) {
        next_sock->prev_sock = prev_sock;
        prev_sock = sock->prev_sock;
        next_sock = sock->next_sock;
    } else {
        D_L39_0046F554 = prev_sock;
    }
    if (prev_sock != 0) {
        prev_sock->next_sock = next_sock;
    } else {
        D_L39_0046F550 = next_sock;
    }
    while ((child = sock->children) != 0) {
        s32 child_handle = child->fC;
        sock->children = child->next_sock;
        if (child_handle != 0) {
            func_L39_005190C8();
            func_1488A8(ctx->f14, ctx->children, child->fC, 0);
            if (func_L39_00519058() < 0) {
                return func_L39_005192A8(ctx, -1);
            }
        }
        func_L39_00519018(child);
    }
    func_L39_00519018(sock);
    if (rpc_err < 0) {
        return func_L39_005192A8(ctx, func_L39_00519468(rpc_err));
    }
    return func_L39_005192A8(ctx, 0);
}
/* localdecomp:end func_L39_0051A098 */

LINKER_REMNANT("asm/levels", func_L39_0051A210);
