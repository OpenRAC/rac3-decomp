#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_00519058 */
/*
 * net_lock: Takes the socket layer's lock. On first use it creates the semaphore (kernel
 * CreateSema, `mp_create_sema`, with initial and maximum count 1 and the name at `net_lock_sema_name`),
 * stores its id in `net_lock_sema_id`, then waits on it (`mp_wait_sema`). Returns 0 when the lock is
 * held, -1 if the semaphore could not be created or waited on.
 */
typedef struct {
    s32 w0;
    s32 init_count;
    s32 max_count;
    s32 pC[2];
    void *name_ptr;
    s32 w18;
    s32 w1C;
} NetSemaParam;

extern s32 net_lock_sema_id[];
extern u8 net_lock_sema_name[];
extern s32 mp_create_sema(void *);
extern s32 mp_wait_sema(s32);

s32 net_lock(void) {
    NetSemaParam sema_param;
    if (net_lock_sema_id[0] < 0) {
        sema_param.max_count = 1;
        sema_param.name_ptr = net_lock_sema_name;
        sema_param.init_count = 1;
        net_lock_sema_id[0] = mp_create_sema(&sema_param);
        if (net_lock_sema_id[0] < 0) {
            return -1;
        }
    }
    return mp_wait_sema(net_lock_sema_id[0]) >= 0 ? 0 : -1;
}
/* localdecomp:end func_L39_00519058 */

/* localdecomp:start func_L39_005190C8 */
/*
 * net_unlock: Releases the socket layer's lock: signals the semaphore in `net_lock_sema_id`
 * (`mp_signal_sema`) if it exists. The socket calls release it around each blocking RPC and take
 * it again with net_lock (`net_lock`).
 */
extern void mp_signal_sema(s32);

void net_unlock(void) {
    if (net_lock_sema_id[0] > 0) {
        mp_signal_sema(net_lock_sema_id[0]);
    }
}
/* localdecomp:end func_L39_005190C8 */

/* localdecomp:start func_L39_005190E8 */
/*
 * net_context_get: Returns the calling thread's RPC context, creating it if it has none. A
 * context holds the thread id (key), a flag word (0xC: the thread's errno), the RPC client
 * record (sub, bound by `net_rpc_bind`) and a 0x800-byte reply buffer aligned to 64 bytes.
 * Contexts sit in a list (head `net_context_list_head`, tail `net_context_list_tail`); at most 0x100 are kept,
 * and a new one beyond that evicts the tail. arg0 == 0 clears the flag word. Takes the lock
 * first (net_lock); on success the lock is still held, and on failure it returns 0 and releases
 * it.
 */
typedef struct NetContext NetContext;
struct NetContext {
    NetContext *next;
    NetContext *prev;
    s32 thread_id;
    s32 flag;
    s32 _p10;
    u8 sub[0x3C];
    void *buf;
    s32 aligned;
    s32 size;
    s32 a5C;
    s32 a60;
};

extern NetContext *net_context_list_head __attribute__((section(".data")));
extern NetContext *net_context_list_tail __attribute__((section(".data")));
extern s32 net_context_count __attribute__((section(".data")));
extern void net_malloc(void);
extern s32 mp_get_thread_id(void);
extern s32 net_lock(void);
extern void net_free(void *);
extern void net_unlock(void);
extern void net_rpc_unbind(void *);
extern s32 net_rpc_bind(void *, s32, s32, s32);

/* Returns the calling thread's RPC context, creating it if it has none. A context holds the
   thread id (the key), the thread's errno word (+0xC), the RPC client record (sub, bound by
   `net_rpc_bind`) and a 0x800-byte reply buffer aligned to 64 bytes. Contexts sit in a list (head
   `net_context_list_head`, tail `net_context_list_tail`); at most 0x100 are kept, and a new one beyond that evicts
   the tail. With keep_errno 0 the errno word is cleared. It takes the lock first (net_lock); on
   success the lock is still held, and on failure it returns 0 and releases it. */
NetContext *net_context_get(s32 keep_errno) {
    NetContext *ctx;
    NetContext *old_head;
    NetContext *next_ctx;
    NetContext *prev_ctx;
    u32 align_mask;
    s32 thread_id = mp_get_thread_id();

    if (net_lock() < 0) {
        return 0;
    }
    for (ctx = net_context_list_head; ctx != 0; ctx = ctx->next) {
        if (thread_id == ctx->thread_id) {
            goto found;
        }
    }
    if (++net_context_count >= 0x100) {
        ctx = net_context_list_tail;
        next_ctx = ctx->next;
        prev_ctx = ctx->prev;
        if (prev_ctx != 0) {
            prev_ctx->next = ctx->next;
            next_ctx = ctx->next;
            prev_ctx = ctx->prev;
        } else {
            net_context_list_head = next_ctx;
        }
        if (next_ctx != 0) {
            next_ctx->prev = prev_ctx;
        } else {
            net_context_list_tail = prev_ctx;
        }
        net_rpc_unbind(ctx->sub);
        net_free(ctx->buf);
        net_free(ctx);
        net_context_count--;
    }
    ctx = ((NetContext *(*)(s32))net_malloc)(100);
    if (ctx == 0) {
        goto found;
    }
    align_mask = 0xFFFFFFC0;
    ctx->thread_id = thread_id;
    ctx->size = 0x800;
    ctx->a5C = 0x2000;
    ctx->a60 = 0x20;
    ctx->buf = ((void *(*)(s32))net_malloc)(0x87F);
    if (ctx->buf != 0) {
        ctx->aligned = ((s32)ctx->buf + 0x3F) & ~0x3F;
        if (net_rpc_bind(ctx->sub, (ctx->size + 0x63) & align_mask, ctx->a5C, ctx->a60) >= 0) {
            goto link;
        }
        net_free(ctx->buf);
    }
    net_free(ctx);
    net_context_count--;
    net_unlock();
    return 0;
link:
    old_head = net_context_list_head;
    ctx->next = old_head;
    if (old_head != 0) {
        old_head->prev = ctx;
    } else {
        net_context_list_tail = ctx;
    }
    net_context_list_head = ctx;
    ctx->prev = 0;
found:
    if (keep_errno == 0) {
        ctx->flag = 0;
    }
    return ctx;
}
/* localdecomp:end func_L39_005190E8 */

/* localdecomp:start func_L39_005192A8 */
/*
 * net_return: Common exit of the socket calls. Stores val in the context's errno word (+0xC),
 * copies it to the global errno when `net_set_global_errno` is set, releases the lock (net_unlock) and
 * returns -1 if val is not 0, else 0.
 */
extern s32 net_set_global_errno[];
extern s32 *libc_context_slot(void);
extern void net_unlock(void);

/* Common exit of the socket calls. Stores error in the context's errno word (+0xC), copies it to
   the global errno when `net_set_global_errno` is set, releases the lock (net_unlock) and returns -1 if
   error is not 0, else 0. */
s32 net_return(u8 *ctx, s32 error) {
    s32 set_global = net_set_global_errno[0];
    *(s32 *)(ctx + 0xC) = error;
    if (set_global != 0) {
        *libc_context_slot() = error;
    }
    net_unlock();
    return error != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_005192A8 */
