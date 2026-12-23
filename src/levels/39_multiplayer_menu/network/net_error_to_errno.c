#include "common.h"

/* localdecomp:start func_L39_00519468 */
/*
 * net_error_to_errno: Maps a negative error code from the network RPC library (-0x1F4 to
 * -0x202) to an errno value (for example -0x1F4 gives 0x74, -0x1FE gives 0x68). 0 stays 0 and
 * an unknown code gives -1.
 */
s32 func_L39_00519468(s32 code) {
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
typedef struct L_00519568 { N_00519568 *head; s32 pad[3]; } L_00519568;
extern L_00519568 D_0046F550;
s32 func_L39_00519568(void) {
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
 * endpoint handle (+0xC) it sends a close RPC (func_00148A68) with arg1; otherwise it only sets
 * the socket's +0x10 flag. The same RPC is sent for every handle in the two child lists (+0x54
 * and +0x5C). The lock is released around each RPC. Returns 0, or -1 with errno set.
 */
typedef struct N_00519600 N_00519600;
struct N_00519600 { N_00519600 *next; s32 p4[2]; s32 handle; s32 f10; s32 pad[0x10]; N_00519600 *f54; s32 p58; N_00519600 *f5C; };
typedef struct P_00519600 { s32 p0[5]; s32 f14[0x10]; s32 f54; } P_00519600;
extern P_00519600 *func_L39_005190E8(s32);
extern N_00519600 *func_L39_00519388(s32);
extern s32 func_L39_005192A8(P_00519600 *, s32);
extern void func_L39_005190C8(void);
extern s32 func_L39_00519058(void);
extern s32 func_148A68(void *, s32, s32, s32);
/* Shuts a socket down. Finds the socket for fd (errno 9, EBADF, if none). If it has an endpoint
   handle (+0xC) it sends a shutdown RPC (func_00148A68) with how; otherwise it only sets the
   socket's +0x10 flag. The same RPC is sent for every handle in the two child lists (+0x54 and
   +0x5C). The lock is released around each RPC. Returns 0, or -1 with errno set. */
s32 func_L39_00519600(s32 fd, s32 how) {
    P_00519600 *ctx;
    N_00519600 *sock;
    N_00519600 *child;
    s32 rpc_result;

    ctx = func_L39_005190E8(0);
    if (ctx == 0) return -1;
    sock = func_L39_00519388(fd);
    if (sock == 0) return func_L39_005192A8(ctx, 9);
    if (sock->handle != 0) {
        func_L39_005190C8();
        rpc_result = func_148A68(ctx->f14, ctx->f54, sock->handle, how);
        if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
        if (rpc_result < 0) return func_L39_005192A8(ctx, func_L39_00519468(rpc_result));
    } else {
        sock->f10 = 1;
    }
    for (child = sock->f54; child != 0; child = child->next) {
        if (child->handle != 0) {
            func_L39_005190C8();
            func_148A68(ctx->f14, ctx->f54, child->handle, how);
            if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
        }
    }
    for (child = sock->f5C; child != 0; child = child->next) {
        if (child->handle != 0) {
            func_L39_005190C8();
            func_148A68(ctx->f14, ctx->f54, child->handle, how);
            if (func_L39_00519058() < 0) return func_L39_005192A8(ctx, -1);
        }
    }
    func_L39_005192A8(ctx, 0);
    return 0;
}
/* localdecomp:end func_L39_00519600 */

/* localdecomp:start func_L39_005197A8 */
/*
 * net_context_free: Unlinks an RPC context from the context list (head D_L39_0046F548, tail
 * D_L39_0046F54C), releases its RPC client record (func_00148CF0), frees its reply buffer and
 * the context itself with net_free, and decrements the context count D_L39_0046F544.
 */
typedef struct N_005197A8 {
    struct N_005197A8 *next_ctx;
    struct N_005197A8 *prev_ctx;
    s32 pad[0x12];
    void *buf;
} N_005197A8;
extern N_005197A8 *D_L39_0046F548 __attribute__((section(".data")));
extern N_005197A8 *D_L39_0046F54C __attribute__((section(".data")));
extern s32 D_L39_0046F544 __attribute__((section(".data")));
void func_00148CF0(void *);
void func_L39_00519018(void *);
void func_L39_005197A8(N_005197A8 *ctx) {
    N_005197A8 *prev_ctx = ctx->prev_ctx;
    N_005197A8 *next_ctx = ctx->next_ctx;
    if (prev_ctx != 0) {
        prev_ctx->next_ctx = ctx->next_ctx;
        next_ctx = ctx->next_ctx;
        prev_ctx = ctx->prev_ctx;
    } else {
        D_L39_0046F548 = next_ctx;
    }
    if (next_ctx != 0) {
        next_ctx->prev_ctx = prev_ctx;
    } else {
        D_L39_0046F54C = prev_ctx;
    }
    func_00148CF0((char *)ctx + 0x14);
    func_L39_00519018(ctx->buf);
    func_L39_00519018(ctx);
    D_L39_0046F544 = D_L39_0046F544 - 1;
}
/* localdecomp:end func_L39_005197A8 */

/* localdecomp:start func_L39_00519828 */
/*
 * net_contexts_release: Frees the RPC contexts of one thread (arg0 is the thread id; 0 means
 * the calling thread) or of every thread (arg0 == -1). When no context is left it deletes the
 * lock semaphore (func_00126270) and resets D_L39_0046F540 to -1; otherwise it unlocks. Returns
 * 0, or -1 if the lock could not be taken.
 */
typedef struct N_00519828 {
    struct N_00519828 *next;
    struct N_00519828 *prev;
    struct N_00519828 *thread_key;
} N_00519828;
extern s32 D_L39_0046F540 __attribute__((section(".data")));
N_00519828 *func_00126150(void);
void func_00126270(s32);
/* Frees the RPC contexts of one thread (thread is its id; 0 means the calling thread) or of
   every thread (-1). When no context is left it deletes the lock semaphore (func_00126270) and
   resets D_L39_0046F540 to -1; otherwise it unlocks. Returns 0, or -1 if the lock could not be
   taken. */
s32 func_L39_00519828(N_00519828 *thread) {
    N_005197A8 *ctx;
    if (thread == 0) {
        thread = func_00126150();
    }
    if (func_L39_00519058() < 0) {
        return -1;
    }
    if ((s32)thread == -1) {
        while ((ctx = D_L39_0046F548) != 0) {
            func_L39_005197A8(ctx);
        }
    } else {
        for (ctx = D_L39_0046F548; ctx != 0; ctx = ctx->next_ctx) {
            if (thread == ((N_00519828 *)ctx)->thread_key) {
                func_L39_005197A8(ctx);
                break;
            }
        }
    }
    if (D_L39_0046F544 <= 0) {
        func_00126270(D_L39_0046F540);
        D_L39_0046F540 = -1;
        return 0;
    }
    func_L39_005190C8();
    return 0;
}
/* localdecomp:end func_L39_00519828 */

/* localdecomp:start func_L39_00519910 */
/*
 * net_socket_create: socket(domain, type): creates a socket record. Only domain 2 (AF_INET) is
 * supported (errno 0x60 otherwise) and the type must be 1, 2 or 3 (errno 0x6B otherwise; type 2
 * is stored as 0). It takes the smallest free descriptor (func_L39_00519568), allocates and
 * zeroes a 0x70-byte record, stores the type at +0x14 and descriptor at +8, sets +0x64, +0x68
 * and +0x6C to -1, links it at the head of the socket list (D_L39_0046F550) and returns the
 * descriptor. errno 0xC (ENOMEM) if the allocation fails.
 */
typedef struct N_00519910 {
    struct N_00519910 *next;
    struct N_00519910 *prev;
    s32 fd_field;
    s32 pC[2];
    s32 type_field;
    s32 p18[0x13];
    s32 f64;
    s32 f68;
    s32 f6C;
} N_00519910;
extern N_00519910 *D_L39_0046F550 __attribute__((section(".data")));
extern N_00519910 *D_L39_0046F554 __attribute__((section(".data")));
extern N_00519910 *func_L39_00518FE0(s32);
extern void func_0011D534(void *, s32, s32);
s32 func_L39_00519910(s32 domain, s32 type) {
    P_00519600 *ctx;
    N_00519910 *sock;
    N_00519910 *old_head;
    s32 fd;

    ctx = func_L39_005190E8(0);
    if (ctx == 0) return -1;
    if (domain != 2) return func_L39_005192A8(ctx, 0x60);
    fd = func_L39_00519568();
    switch (type) {
    case 2:
        type = 0;
        break;
    case 1:
    case 3:
        break;
    default:
        return func_L39_005192A8(ctx, 0x6B);
    }
    sock = func_L39_00518FE0(0x70);
    if (sock == 0) return func_L39_005192A8(ctx, 0xC);
    func_0011D534(sock, 0, 0x70);
    sock->type_field = type;
    sock->fd_field = fd;
    sock->f64 = -1;
    sock->f68 = -1;
    sock->f6C = -1;
    old_head = D_L39_0046F550;
    sock->next = old_head;
    if (old_head != 0) {
        old_head->prev = sock;
    } else {
        D_L39_0046F554 = sock;
    }
    sock->prev = 0;
    D_L39_0046F550 = sock;
    func_L39_005192A8(ctx, 0);
    return fd;
}
/* localdecomp:end func_L39_00519910 */
