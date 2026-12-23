#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/net_socket_ensure_open.h"

/* localdecomp:start func_L39_00519C48 */
/*
 * net_socket_ensure_open: Opens a socket's endpoint if it has none (handle at +0xC is 0). Only
 * types 0 and 3 (the state at +0x14) are accepted; others return 0x80. It clears the local
 * address, creates the endpoint (`net_rpc_create`) and starts it (`mp_net_rpc_open`); returns 0 or an
 * errno mapped by net_error_to_errno. This is the implicit bind that send and recv do first.
 */
extern s32 mp_memset(void *, s32, s32);
extern s32 net_rpc_create(void *, s32, void *);
extern s32 mp_net_rpc_open(void *, s32, s32, s32);
extern s32 net_error_to_errno(s32);

typedef struct {
    u8 pad0[0x14];
    u8 f14[0x40];
    s32 f54;
} A_00519C48;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[4];
    s32 f14;
    s32 f18;
    u8 f1C[0x10];
    s32 f2C;
} NetSocket;

s32 net_socket_ensure_open(A_00519C48 *ctx, NetSocket *sock) {
    s32 rpc_result;
    s32 reply_buf;

    if (sock->fC != 0) {
        return 0;
    }
    if (sock->f14 != 0 && sock->f14 != 3) {
        return 0x80;
    }
    mp_memset(sock->f1C, 0, 0x10);
    sock->f2C = 0;
    if (sock->f18 == 0) {
        sock->f18 = -1;
    }
    rpc_result = net_rpc_create(ctx->f14, ctx->f54, &sock->f14);
    if (rpc_result <= 0) {
        return net_error_to_errno(rpc_result);
    }
    reply_buf = ctx->f54;
    sock->fC = rpc_result;
    rpc_result = mp_net_rpc_open(ctx->f14, reply_buf, rpc_result, -1);
    if (rpc_result < 0) {
        return net_error_to_errno(rpc_result);
    }
    return 0;
}
/* localdecomp:end func_L39_00519C48 */

/* localdecomp:start func_L39_00519D08 */
/*
 * net_send: send(fd, buf, len, flags): sends len bytes at buf on a socket, in chunks no larger
 * than the context's limit (+0x58) through the send RPC (`net_rpc_send`). flags bit 0 sets the
 * RPC's flag word to 2. Fails with errno 9 (no such socket), 0x16 (a datagram bigger than the
 * limit), or the error of the implicit open (`net_socket_ensure_open`). Returns the byte count sent,
 * or -1 with errno set; a send of nothing on a socket with a timeout gives 0xB (EAGAIN).
 */
/* log: callee s32 + s32 return: 89 diff (ee29). Key: retail's `move v0,v0` after the error calls = sign extension
   s32 -> long, so `net_send` returns long; that also lets crossjump merge the error tails. */
typedef struct N_00519D08 { s32 p0[3]; s32 c; s32 p10; s32 state; s32 pad[0x14]; s32 send_timeout; } N_00519D08;
typedef struct NetContext { s32 p0[5]; s32 state[0x10]; s32 f54; s32 max_chunk; } NetContext;
extern NetContext *net_context_get(s32);
extern N_00519D08 *net_socket_find(s32);
extern s32 net_return(NetContext *, s32);
extern void net_unlock(void);
extern s32 net_lock(void);
extern s32 net_error_to_errno(s32);
extern s32 net_rpc_send(void *, s32, s32, s32, s32, s32 *, s32);
long net_send(s32 fd, s32 buf, s32 len, s32 flags) {
    NetContext *ctx;
    N_00519D08 *sock;
    s32 rpc_result;
    s32 chunk_len;
    s32 sent;
    s32 rpc_flags;

    sent = 0;
    ctx = net_context_get(0);
    if (ctx == 0) return -1;
    sock = net_socket_find(fd);
    if (sock == 0) return net_return(ctx, 9);
    if ((sock->state == 0 || sock->state == 3) && (u32)ctx->max_chunk < (u32)len) return net_return(ctx, 0x16);
    rpc_result = net_socket_ensure_open((A_00519C48 *)ctx, (NetSocket *)sock);
    if (rpc_result != 0) return net_return(ctx, rpc_result);
    if (flags & 1) rpc_flags = 2; else rpc_flags = 0;
    while (len != 0) {
        chunk_len = (ctx->max_chunk < len) ? ctx->max_chunk : len;
        net_unlock();
        rpc_result = net_rpc_send(ctx->state, ctx->f54, sock->c, buf, chunk_len, &rpc_flags, sock->send_timeout);
        if (net_lock() < 0) return net_return(ctx, -1);
        if (rpc_result < 0) return net_return(ctx, net_error_to_errno(rpc_result));
        buf += rpc_result;
        len -= rpc_result;
        sent += rpc_result;
        if (rpc_result < chunk_len) break;
    }
    if (sent == 0 && sock->send_timeout >= 0) return net_return(ctx, 0xB);
    net_return(ctx, 0);
    return sent;
}
/* localdecomp:end func_L39_00519D08 */

/* localdecomp:start func_L39_00519EB8 */
/*
 * net_recv: recv(fd, buf, len, flags): reads up to len bytes into buf from a socket, in chunks
 * through the receive RPC (`net_rpc_receive`). Fails with errno 9, 0x16 or the implicit open's
 * error (`net_socket_ensure_open`). The loop stops when the RPC reports status bits 2 or 4 (end or
 * error), when a chunk is short, or when len is reached; flag 0x40 (MSG_WAITALL) on stream
 * sockets keeps reading. Returns the byte count, or -1 with errno set; 0xB (EAGAIN) when
 * nothing arrived and the socket has a timeout and no end status.
 */
typedef struct T_00519EB8 { char pad[0xC]; s32 fC; char pad2[4]; s32 state; char pad3[0x4C]; s32 recv_timeout; } T_00519EB8;
extern s32 net_rpc_receive(void *, s32, s32, char *, s32, s32 *, s32);
long net_recv(s32 fd, char *buf, u32 len, s32 flags) {
    NetContext *ctx;
    T_00519EB8 *sock;
    s32 rpc_result;
    s32 chunk_len;
    s32 received = 0;
    s32 rpc_status;

    ctx = net_context_get(0);
    if (ctx == 0) return -1;
    sock = (T_00519EB8 *)net_socket_find(fd);
    if (sock == 0) return net_return(ctx, 9);
    if ((sock->state == 0 || sock->state == 3) && ctx->max_chunk < len) return net_return(ctx, 0x16);
    rpc_result = net_socket_ensure_open((A_00519C48 *)ctx, (NetSocket *)sock);
    if (rpc_result != 0) return net_return(ctx, rpc_result);
    rpc_status = 0;
    while (len != 0) {
        chunk_len = len;
        if (ctx->max_chunk < chunk_len) chunk_len = ctx->max_chunk;
        net_unlock();
        rpc_result = net_rpc_receive(ctx->state, ctx->f54, sock->fC, buf, chunk_len, &rpc_status, sock->recv_timeout);
        if (net_lock() < 0) return net_return(ctx, -1);
        if (rpc_result < 0) return net_return(ctx, net_error_to_errno(rpc_result));
        buf += rpc_result;
        len -= rpc_result;
        received += rpc_result;
        if (rpc_status & 6) break;
        if ((flags & 0x40) && (u32)(sock->state - 1) < 2) continue;
        if (rpc_result < chunk_len) break;
    }
    if (received == 0 && sock->recv_timeout >= 0 && !(rpc_status & 4)) return net_return(ctx, 0xB);
    net_return(ctx, 0);
    return received;
}
/* localdecomp:end func_L39_00519EB8 */
