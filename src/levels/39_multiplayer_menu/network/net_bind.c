#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/network/net_bind.h"

/* localdecomp:start func_L39_00519A60 */
typedef struct NetContext {
    /* 0x00 */ char pad[0x14];
    /* 0x14 */ char state[0x40];
    /* 0x54 */ s32 packet;
} NetContext;
typedef struct NetSocket {
    /* 0x00 */ char pad[0xC];
    /* 0x0C */ s32 handle;
    /* 0x10 */ s32 closed_flag;
    /* 0x14 */ s32 state;
    /* 0x18 */ s32 timeout;
    /* 0x1C */ char local_addr[0x10];
    /* 0x2C */ s32 local_port;
    /* 0x30 */ char pad2[0x38];
    /* 0x68 */ s32 start_arg;
    /* 0x6C */ s32 close_arg;
} NetSocket;
typedef struct NetSockAddrIn {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 family;
    /* 0x02 */ u16 port;
    /* 0x04 */ char addr_bytes[0xC];
} NetSockAddrIn;
extern NetContext *net_context_get(s32);
extern NetSocket *net_socket_find(s32);
extern void net_sockaddr_to_ip(void *, void *);
extern s32 net_port_to_wire(u16);
extern void net_unlock(void);
extern void net_rpc_command_three(void *, s32, s32, s32);
extern s32 net_rpc_create(void *, s32, void *);
extern s32 mp_net_rpc_open(void *, s32, s32, s32);
extern s32 net_lock(void);
extern s32 net_return(NetContext *, s32);
extern s32 net_error_to_errno(s32);
/*
 * Gives a socket its own address and port. Bind(fd, addr, len): sets a socket's local address and
 * port. Returns 0, or -1 with errno set.
 */
s32 net_bind(s32 fd, NetSockAddrIn *addr, s32 addr_len) {
    NetContext *ctx;
    NetSocket *sock;
    s32 rpc_result;

    ctx = net_context_get(0);
    if (ctx == 0) return -1;
    sock = net_socket_find(fd);
    if (sock == 0) return net_return(ctx, 9);
    if (addr_len != 0x10) return net_return(ctx, 0x16);
    if (addr->family != 2) return net_return(ctx, 0x6A);
    net_sockaddr_to_ip(sock->local_addr, addr->addr_bytes);
    sock->local_port = net_port_to_wire(addr->port);
    if (sock->timeout == 0) sock->timeout = -1;
    if (sock->handle != 0) {
        if (sock->state == 1) return net_return(ctx, 0x70);
        if (sock->state > 0) {
            if (sock->state < 4) {
                net_unlock();
                net_rpc_command_three(ctx->state, ctx->packet, sock->handle, sock->close_arg);
                sock->handle = 0;
                if (net_lock() < 0) return net_return(ctx, -1);
            }
        }
    }
    net_unlock();
    rpc_result = net_rpc_create(ctx->state, ctx->packet, &sock->state);
    if (net_lock() < 0) return net_return(ctx, -1);
    if (rpc_result <= 0) return net_return(ctx, net_error_to_errno(rpc_result));
    if (sock->closed_flag != 0) return net_return(ctx, 0x71);
    sock->handle = rpc_result;
    net_unlock();
    rpc_result = mp_net_rpc_open(ctx->state, ctx->packet, sock->handle, sock->start_arg);
    if (net_lock() < 0) return net_return(ctx, -1);
    if (rpc_result < 0) return net_return(ctx, net_error_to_errno(rpc_result));
    return net_return(ctx, 0);
}
/* localdecomp:end func_L39_00519A60 */
