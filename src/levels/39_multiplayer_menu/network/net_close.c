#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/net_close.h"

/* localdecomp:start func_L39_0051A098 */
/*
 * net_close: close(fd): closes a socket. Closes its endpoint handle with the RPC
 * (`net_rpc_command_three`), unlinks the record from the socket list (`net_socket_list_head`, tail
 * `net_socket_list_tail`), closes and frees every child on the +0x54 list, and frees the record. Fails
 * with errno 9 for an unknown descriptor; an RPC error is mapped by net_error_to_errno. Returns
 * 0 or -1.
 */
typedef struct NetSocket NetSocket;
struct NetSocket {
    NetSocket *next_sock;
    NetSocket *prev_sock;
    s32 id;
    s32 fC;
    char p10[0x44];
    NetSocket *children;
    char p58[0x14];
    s32 close_arg;
};
typedef struct NetContext { char p0[0x14]; char f14[0x40]; s32 children; } NetContext;
extern NetSocket *net_socket_list_head __attribute__((section(".data")));
extern NetSocket *net_socket_list_tail __attribute__((section(".data")));
extern NetContext *net_context_get(s32);
extern NetSocket *net_socket_find(s32);
extern void net_unlock(void);
extern s32 net_rpc_command_three(void *, s32, s32, s32);
extern s32 net_lock(void);
extern void net_free(void *);
extern s32 net_error_to_errno(s32);
extern s32 net_return(NetContext *, s32);

s32 net_close(s32 fd) {
    NetContext *ctx;
    NetSocket *sock;
    NetSocket *child;
    NetSocket *next_sock;
    NetSocket *prev_sock;
    s32 rpc_err;

    ctx = net_context_get(0);
    if (ctx == 0) {
        return -1;
    }
    sock = net_socket_find(fd);
    if (sock == 0) {
        return net_return(ctx, 9);
    }
    rpc_err = 0;
    if (sock->fC != 0) {
        net_unlock();
        rpc_err = net_rpc_command_three(ctx->f14, ctx->children, sock->fC, sock->close_arg);
        if (net_lock() < 0) {
            return net_return(ctx, -1);
        }
    }
    prev_sock = sock->prev_sock;
    next_sock = sock->next_sock;
    if (next_sock != 0) {
        next_sock->prev_sock = prev_sock;
        prev_sock = sock->prev_sock;
        next_sock = sock->next_sock;
    } else {
        net_socket_list_tail = prev_sock;
    }
    if (prev_sock != 0) {
        prev_sock->next_sock = next_sock;
    } else {
        net_socket_list_head = next_sock;
    }
    while ((child = sock->children) != 0) {
        s32 child_handle = child->fC;
        sock->children = child->next_sock;
        if (child_handle != 0) {
            net_unlock();
            net_rpc_command_three(ctx->f14, ctx->children, child->fC, 0);
            if (net_lock() < 0) {
                return net_return(ctx, -1);
            }
        }
        net_free(child);
    }
    net_free(sock);
    if (rpc_err < 0) {
        return net_return(ctx, net_error_to_errno(rpc_err));
    }
    return net_return(ctx, 0);
}
/* localdecomp:end func_L39_0051A098 */

LINKER_REMNANT("asm/levels", func_L39_0051A210);
