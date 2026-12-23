#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/network/net_error_to_errno.h"

/* localdecomp:start func_L39_00519468 */
/*
 * net_error_to_errno: Maps a negative error code from the network RPC library (-0x1F4 to
 * -0x202) to an errno value (for example -0x1F4 gives 0x74, -0x1FE gives 0x68). 0 stays 0 and
 * an unknown code gives -1.
 */
s32 net_error_to_errno(s32 code) {
    switch (code) {
    case 0: return 0;
    case -0x1F4: return 0x74;
    case -0x1F5: return 0x71;
    case -0x1F6: return 0x10;
    case -0x1F7: return 0x73;
    case -0x1F8: return 0xC;
    case -0x1FA ... -0x1F9: return 0x7D;
    case -0x1FB: return 0x7F;
    case -0x1FC: return 0x80;
    case -0x1FD: return 0x6E;
    case -0x1FE: return 0x68;
    case -0x1FF: return 0x6F;
    case -0x201 ... -0x200: return 0x16;
    case -0x202: return 0x76;
    }
    return -1;
}
/* localdecomp:end func_L39_00519468 */

/* localdecomp:start func_L39_00519568 */
/*
 * net_fd_alloc: Finds the smallest descriptor number not used by any socket in the list
 * (D_0046F550) or by the two child lists hanging off each socket (+0x54 and +0x5C). The result
 * is the descriptor the next socket gets.
 */
typedef struct N_00519568 N_00519568;
struct N_00519568 { N_00519568 *next; char p4[4]; s32 id; char pad[0x48]; N_00519568 *children_a; char p58[4]; N_00519568 *children_b; };
typedef struct NetSocketList { N_00519568 *head; s32 pad[3]; } NetSocketList;
extern NetSocketList D_0046F550;
s32 net_fd_alloc(void) {
    s32 fd;
    N_00519568 *sock;
    N_00519568 *child;
    for (fd = 0; ; fd++) {
    for (sock = D_0046F550.head; sock != 0; sock = sock->next) {
        if (fd == sock->id) break;
        for (child = sock->children_a; child != 0; child = child->next) {
            if (fd == child->id) break;
        }
        if (child != 0) break;
        for (child = sock->children_b; child != 0; child = child->next) {
            if (fd == child->id) break;
        }
        if (child != 0) break;
    }
    if (sock == 0) break;
    }
    return fd;
}
/* localdecomp:end func_L39_00519568 */

LINKER_REMNANT("asm/levels", func_L39_005195E0);

/* localdecomp:start func_L39_00519600 */
/*
 * net_socket_shutdown: Shuts a socket down. Finds the socket fd (EBADF 9 if none). If it has an
 * endpoint handle (+0xC) it sends a close RPC (`net_rpc_command_fifteen`) with arg1; otherwise it only sets
 * the socket's +0x10 flag. The same RPC is sent for every handle in the two child lists (+0x54
 * and +0x5C). The lock is released around each RPC. Returns 0, or -1 with errno set.
 */
typedef struct N_00519600 N_00519600;
struct N_00519600 { N_00519600 *next; s32 p4[2]; s32 handle; s32 f10; s32 pad[0x10]; N_00519600 *f54; s32 p58; N_00519600 *f5C; };
typedef struct NetContextRpcView { s32 p0[5]; s32 f14[0x10]; s32 f54; } NetContextRpcView;
extern NetContextRpcView *net_context_get(s32);
extern N_00519600 *net_socket_find(s32);
extern s32 net_return(NetContextRpcView *, s32);
extern void net_unlock(void);
extern s32 net_lock(void);
extern s32 net_rpc_command_fifteen(void *, s32, s32, s32);
/* Shuts a socket down. Finds the socket for fd (errno 9, EBADF, if none). If it has an endpoint
   handle (+0xC) it sends a shutdown RPC (`net_rpc_command_fifteen`) with how; otherwise it only sets the
   socket's +0x10 flag. The same RPC is sent for every handle in the two child lists (+0x54 and
   +0x5C). The lock is released around each RPC. Returns 0, or -1 with errno set. */
s32 net_socket_shutdown(s32 fd, s32 how) {
    NetContextRpcView *ctx;
    N_00519600 *sock;
    N_00519600 *child;
    s32 rpc_result;

    ctx = net_context_get(0);
    if (ctx == 0) return -1;
    sock = net_socket_find(fd);
    if (sock == 0) return net_return(ctx, 9);
    if (sock->handle != 0) {
        net_unlock();
        rpc_result = net_rpc_command_fifteen(ctx->f14, ctx->f54, sock->handle, how);
        if (net_lock() < 0) return net_return(ctx, -1);
        if (rpc_result < 0) return net_return(ctx, net_error_to_errno(rpc_result));
    } else {
        sock->f10 = 1;
    }
    for (child = sock->f54; child != 0; child = child->next) {
        if (child->handle != 0) {
            net_unlock();
            net_rpc_command_fifteen(ctx->f14, ctx->f54, child->handle, how);
            if (net_lock() < 0) return net_return(ctx, -1);
        }
    }
    for (child = sock->f5C; child != 0; child = child->next) {
        if (child->handle != 0) {
            net_unlock();
            net_rpc_command_fifteen(ctx->f14, ctx->f54, child->handle, how);
            if (net_lock() < 0) return net_return(ctx, -1);
        }
    }
    net_return(ctx, 0);
    return 0;
}
/* localdecomp:end func_L39_00519600 */

/* localdecomp:start func_L39_005197A8 */
/*
 * net_context_free: Unlinks an RPC context from the context list (head `net_context_list_head`, tail
 * `net_context_list_tail`), releases its RPC client record (`net_rpc_unbind`), frees its reply buffer and
 * the context itself with net_free, and decrements the context count `net_context_count`.
 */
typedef struct NetContext {
    struct NetContext *next_ctx;
    struct NetContext *prev_ctx;
    s32 pad[0x12];
    void *buf;
} NetContext;
extern NetContext *net_context_list_head __attribute__((section(".data")));
extern NetContext *net_context_list_tail __attribute__((section(".data")));
extern s32 net_context_count __attribute__((section(".data")));
void net_rpc_unbind(void *);
void net_free(void *);
void net_context_free(NetContext *ctx) {
    NetContext *prev_ctx = ctx->prev_ctx;
    NetContext *next_ctx = ctx->next_ctx;
    if (prev_ctx != 0) {
        prev_ctx->next_ctx = ctx->next_ctx;
        next_ctx = ctx->next_ctx;
        prev_ctx = ctx->prev_ctx;
    } else {
        net_context_list_head = next_ctx;
    }
    if (next_ctx != 0) {
        next_ctx->prev_ctx = prev_ctx;
    } else {
        net_context_list_tail = prev_ctx;
    }
    net_rpc_unbind((char *)ctx + 0x14);
    net_free(ctx->buf);
    net_free(ctx);
    net_context_count = net_context_count - 1;
}
/* localdecomp:end func_L39_005197A8 */

/* localdecomp:start func_L39_00519828 */
/*
 * net_contexts_release: Frees the RPC contexts of one thread (arg0 is the thread id; 0 means
 * the calling thread) or of every thread (arg0 == -1). When no context is left it deletes the
 * lock semaphore (`mp_delete_sema`) and resets `net_lock_sema_id` to -1; otherwise it unlocks. Returns
 * 0, or -1 if the lock could not be taken.
 */
typedef struct N_00519828 {
    struct N_00519828 *next;
    struct N_00519828 *prev;
    struct N_00519828 *thread_key;
} N_00519828;
extern s32 net_lock_sema_id __attribute__((section(".data")));
N_00519828 *mp_get_thread_id(void);
void mp_delete_sema(s32);
/* Frees the RPC contexts of one thread (thread is its id; 0 means the calling thread) or of
   every thread (-1). When no context is left it deletes the lock semaphore (`mp_delete_sema`) and
   resets `net_lock_sema_id` to -1; otherwise it unlocks. Returns 0, or -1 if the lock could not be
   taken. */
s32 net_contexts_release(N_00519828 *thread) {
    NetContext *ctx;
    if (thread == 0) {
        thread = mp_get_thread_id();
    }
    if (net_lock() < 0) {
        return -1;
    }
    if ((s32)thread == -1) {
        while ((ctx = net_context_list_head) != 0) {
            net_context_free(ctx);
        }
    } else {
        for (ctx = net_context_list_head; ctx != 0; ctx = ctx->next_ctx) {
            if (thread == ((N_00519828 *)ctx)->thread_key) {
                net_context_free(ctx);
                break;
            }
        }
    }
    if (net_context_count <= 0) {
        mp_delete_sema(net_lock_sema_id);
        net_lock_sema_id = -1;
        return 0;
    }
    net_unlock();
    return 0;
}
/* localdecomp:end func_L39_00519828 */

/* localdecomp:start func_L39_00519910 */
/*
 * net_socket_create: socket(domain, type): creates a socket record. Only domain 2 (AF_INET) is
 * supported (errno 0x60 otherwise) and the type must be 1, 2 or 3 (errno 0x6B otherwise; type 2
 * is stored as 0). It takes the smallest free descriptor (`net_fd_alloc`), allocates and
 * zeroes a 0x70-byte record, stores the type at +0x14 and descriptor at +8, sets +0x64, +0x68
 * and +0x6C to -1, links it at the head of the socket list (`net_socket_list_head`) and returns the
 * descriptor. errno 0xC (ENOMEM) if the allocation fails.
 */
typedef struct NetSocket {
    struct NetSocket *next;
    struct NetSocket *prev;
    s32 fd_field;
    s32 pC[2];
    s32 type_field;
    s32 p18[0x13];
    s32 f64;
    s32 f68;
    s32 f6C;
} NetSocket;
extern NetSocket *net_socket_list_head __attribute__((section(".data")));
extern NetSocket *net_socket_list_tail __attribute__((section(".data")));
extern NetSocket *net_malloc(s32);
extern void mp_memset(void *, s32, s32);
s32 net_socket_create(s32 domain, s32 type) {
    NetContextRpcView *ctx;
    NetSocket *sock;
    NetSocket *old_head;
    s32 fd;

    ctx = net_context_get(0);
    if (ctx == 0) return -1;
    if (domain != 2) return net_return(ctx, 0x60);
    fd = net_fd_alloc();
    switch (type) {
    case 2:
        type = 0;
        break;
    case 1:
    case 3:
        break;
    default:
        return net_return(ctx, 0x6B);
    }
    sock = net_malloc(0x70);
    if (sock == 0) return net_return(ctx, 0xC);
    mp_memset(sock, 0, 0x70);
    sock->type_field = type;
    sock->fd_field = fd;
    sock->f64 = -1;
    sock->f68 = -1;
    sock->f6C = -1;
    old_head = net_socket_list_head;
    sock->next = old_head;
    if (old_head != 0) {
        old_head->prev = sock;
    } else {
        net_socket_list_tail = sock;
    }
    sock->prev = 0;
    net_socket_list_head = sock;
    net_return(ctx, 0);
    return fd;
}
/* localdecomp:end func_L39_00519910 */
