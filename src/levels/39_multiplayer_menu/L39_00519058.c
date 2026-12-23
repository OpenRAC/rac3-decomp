#include "common.h"

/* localdecomp:start func_L39_00519058 */
/*
 * net_lock: Takes the socket layer's lock. On first use it creates the semaphore (kernel
 * CreateSema, func_00126260, with initial and maximum count 1 and the name at D_L39_00479AC8),
 * stores its id in D_L39_0046F540, then waits on it (func_001262A0). Returns 0 when the lock is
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
} S_00519058;

extern s32 D_L39_0046F540[];
extern u8 D_L39_00479AC8[];
extern s32 func_00126260(void *);
extern s32 func_001262A0(s32);

s32 func_L39_00519058(void) {
    S_00519058 sema_param;
    if (D_L39_0046F540[0] < 0) {
        sema_param.max_count = 1;
        sema_param.name_ptr = D_L39_00479AC8;
        sema_param.init_count = 1;
        D_L39_0046F540[0] = func_00126260(&sema_param);
        if (D_L39_0046F540[0] < 0) {
            return -1;
        }
    }
    return func_001262A0(D_L39_0046F540[0]) >= 0 ? 0 : -1;
}
/* localdecomp:end func_L39_00519058 */

/* localdecomp:start func_L39_005190C8 */
/*
 * net_unlock: Releases the socket layer's lock: signals the semaphore in D_L39_0046F540
 * (func_00126280) if it exists. The socket calls release it around each blocking RPC and take
 * it again with net_lock (func_L39_00519058).
 */
extern void func_00126280(s32);

void func_L39_005190C8(void) {
    if (D_L39_0046F540[0] > 0) {
        func_00126280(D_L39_0046F540[0]);
    }
}
/* localdecomp:end func_L39_005190C8 */

/* localdecomp:start func_L39_005190E8 */
/*
 * net_context_get: Returns the calling thread's RPC context, creating it if it has none. A
 * context holds the thread id (key), a flag word (0xC: the thread's errno), the RPC client
 * record (sub, bound by func_00148C20) and a 0x800-byte reply buffer aligned to 64 bytes.
 * Contexts sit in a list (head D_L39_0046F548, tail D_L39_0046F54C); at most 0x100 are kept,
 * and a new one beyond that evicts the tail. arg0 == 0 clears the flag word. Takes the lock
 * first (net_lock); on success the lock is still held, and on failure it returns 0 and releases
 * it.
 */
typedef struct S_005190E8 S_005190E8;
struct S_005190E8 {
    S_005190E8 *next;
    S_005190E8 *prev;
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

extern S_005190E8 *D_L39_0046F548 __attribute__((section(".data")));
extern S_005190E8 *D_L39_0046F54C __attribute__((section(".data")));
extern s32 D_L39_0046F544 __attribute__((section(".data")));
extern void func_L39_00518FE0(void);
extern s32 func_00126150(void);
extern s32 func_L39_00519058(void);
extern void func_L39_00519018(void *);
extern void func_L39_005190C8(void);
extern void func_00148CF0(void *);
extern s32 func_00148C20(void *, s32, s32, s32);

/* Returns the calling thread's RPC context, creating it if it has none. A context holds the
   thread id (the key), the thread's errno word (+0xC), the RPC client record (sub, bound by
   func_00148C20) and a 0x800-byte reply buffer aligned to 64 bytes. Contexts sit in a list (head
   D_L39_0046F548, tail D_L39_0046F54C); at most 0x100 are kept, and a new one beyond that evicts
   the tail. With keep_errno 0 the errno word is cleared. It takes the lock first (net_lock); on
   success the lock is still held, and on failure it returns 0 and releases it. */
S_005190E8 *func_L39_005190E8(s32 keep_errno) {
    S_005190E8 *ctx;
    S_005190E8 *old_head;
    S_005190E8 *next_ctx;
    S_005190E8 *prev_ctx;
    u32 align_mask;
    s32 thread_id = func_00126150();

    if (func_L39_00519058() < 0) {
        return 0;
    }
    for (ctx = D_L39_0046F548; ctx != 0; ctx = ctx->next) {
        if (thread_id == ctx->thread_id) {
            goto found;
        }
    }
    if (++D_L39_0046F544 >= 0x100) {
        ctx = D_L39_0046F54C;
        next_ctx = ctx->next;
        prev_ctx = ctx->prev;
        if (prev_ctx != 0) {
            prev_ctx->next = ctx->next;
            next_ctx = ctx->next;
            prev_ctx = ctx->prev;
        } else {
            D_L39_0046F548 = next_ctx;
        }
        if (next_ctx != 0) {
            next_ctx->prev = prev_ctx;
        } else {
            D_L39_0046F54C = prev_ctx;
        }
        func_00148CF0(ctx->sub);
        func_L39_00519018(ctx->buf);
        func_L39_00519018(ctx);
        D_L39_0046F544--;
    }
    ctx = ((S_005190E8 *(*)(s32))func_L39_00518FE0)(100);
    if (ctx == 0) {
        goto found;
    }
    align_mask = 0xFFFFFFC0;
    ctx->thread_id = thread_id;
    ctx->size = 0x800;
    ctx->a5C = 0x2000;
    ctx->a60 = 0x20;
    ctx->buf = ((void *(*)(s32))func_L39_00518FE0)(0x87F);
    if (ctx->buf != 0) {
        ctx->aligned = ((s32)ctx->buf + 0x3F) & ~0x3F;
        if (func_00148C20(ctx->sub, (ctx->size + 0x63) & align_mask, ctx->a5C, ctx->a60) >= 0) {
            goto link;
        }
        func_L39_00519018(ctx->buf);
    }
    func_L39_00519018(ctx);
    D_L39_0046F544--;
    func_L39_005190C8();
    return 0;
link:
    old_head = D_L39_0046F548;
    ctx->next = old_head;
    if (old_head != 0) {
        old_head->prev = ctx;
    } else {
        D_L39_0046F54C = ctx;
    }
    D_L39_0046F548 = ctx;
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
 * copies it to the global errno when D_L39_0046F558 is set, releases the lock (net_unlock) and
 * returns -1 if val is not 0, else 0.
 */
extern s32 D_L39_0046F558[];
extern s32 *func_0011A6E0(void);
extern void func_L39_005190C8(void);

/* Common exit of the socket calls. Stores error in the context's errno word (+0xC), copies it to
   the global errno when D_L39_0046F558 is set, releases the lock (net_unlock) and returns -1 if
   error is not 0, else 0. */
s32 func_L39_005192A8(u8 *ctx, s32 error) {
    s32 set_global = D_L39_0046F558[0];
    *(s32 *)(ctx + 0xC) = error;
    if (set_global != 0) {
        *func_0011A6E0() = error;
    }
    func_L39_005190C8();
    return error != 0 ? -1 : 0;
}
/* localdecomp:end func_L39_005192A8 */
