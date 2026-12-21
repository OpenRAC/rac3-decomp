#include "common.h"

/* localdecomp:start func_L39_00519A60 */
/*
 * net_bind: bind(fd, addr, len): sets a socket's local address and port. Fails with errno 9 (no
 * such socket), 0x16 (len is not 0x10), 0x6A (address family is not 2) or 0x70 (the socket is
 * already connected: its +0x14 state is 1). It stores the address (func_L39_005193C0) and the
 * port (func_L39_00519438), closes an old endpoint handle if the state is 2 or 3
 * (func_001488A8), opens a new endpoint (func_001487E8) and starts it (func_00148860). Returns
 * 0, or -1 with errno set.
 */
typedef struct S_00519A60 { char pad[0x14]; char state[0x40]; s32 f54; } S_00519A60;
typedef struct T_00519A60 {
    char pad[0xC]; s32 handle; s32 closed_flag; s32 state; s32 timeout; char local_addr[0x10]; s32 local_port;
    char pad2[0x38]; s32 start_arg; s32 close_arg;
} T_00519A60;
typedef struct A_00519A60 { u8 f0; u8 family; u16 port; char addr_bytes[0xC]; } A_00519A60;
extern S_00519A60 *func_L39_005190E8(s32);
extern T_00519A60 *func_L39_00519388(s32);
extern void func_L39_005193C0(void *, void *);
extern s32 func_L39_00519438(u16);
extern void func_L39_005190C8(void);
extern void func_1488A8(void *, s32, s32, s32);
extern s32 func_1487E8(void *, s32, void *);
extern s32 func_148860(void *, s32, s32, s32);
extern s32 func_L39_00519058(void);
extern s32 func_L39_005192A8(S_00519A60 *, s32);
extern s32 func_L39_00519468(s32);
s32 func_L39_00519A60(s32 fd, A_00519A60 *sa, s32 sa_len) {
    S_00519A60 *ctx;
    T_00519A60 *sock;
    s32 rpc_result;

    ctx = func_L39_005190E8(0);
    if (ctx == 0) return -1;
    sock = func_L39_00519388(fd);
    if (sock == 0) return func_L39_005192A8(ctx, 9);
    if (sa_len != 0x10) return func_L39_005192A8(ctx, 0x16);
    if (sa->family != 2) return func_L39_005192A8(ctx, 0x6A);
    func_L39_005193C0(sock->local_addr, sa->addr_bytes);
    sock->local_port = func_L39_00519438(sa->port);
    if (sock->timeout == 0) sock->timeout = -1;
    if (sock->handle != 0) {
        if (sock->state == 1) return func_L39_005192A8(ctx, 0x70);
        if (sock->state > 0) {
            if (sock->state < 4) {
                func_L39_005190C8();
                func_1488A8(ctx->state, ctx->f54, sock->handle, sock->close_arg);
                sock->handle = 0;
                if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
            }
        }
    }
    func_L39_005190C8();
    rpc_result = func_1487E8(ctx->state, ctx->f54, &sock->state);
    if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
    if (rpc_result <= 0) return func_L39_005192A8(ctx, func_L39_00519468(rpc_result));
    if (sock->closed_flag != 0) return func_L39_005192A8(ctx, 0x71);
    sock->handle = rpc_result;
    func_L39_005190C8();
    rpc_result = func_148860(ctx->state, ctx->f54, sock->handle, sock->start_arg);
    if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
    if (rpc_result < 0) return func_L39_005192A8(ctx, func_L39_00519468(rpc_result));
    return func_L39_005192A8(ctx, 0);
}
/* localdecomp:end func_L39_00519A60 */
