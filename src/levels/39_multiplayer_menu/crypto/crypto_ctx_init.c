#include "common.h"
#include "names/levels/level_39.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ u32 unk_28;
} CryptoCtxInitCtx;


/* localdecomp:start func_L39_004F5CB0 */
void entry_list_init(void *);
void crypto_handle_reset_sub(void *);
void *mem_set_checked(void *, s32, u32);

/*
 * Clears a crypto context: its entry list (`entry_list_init`, +0xC), the sub-object
 * (`crypto_handle_reset_sub`) and the 8 bytes. Parameter p is the context.
 */
void crypto_ctx_init(u8 *ctx) {
    entry_list_init(ctx);
    crypto_handle_reset_sub(ctx + 0x14);
    mem_set_checked(ctx + 0x28, 0, 8);
}
/* localdecomp:end func_L39_004F5CB0 */

/* localdecomp:start func_L39_004F5CE8 */
typedef struct CryptoCtxMethodObject {
    /* 0x00 */ void (*fn)(struct CryptoCtxMethodObject *);
} CryptoCtxMethodObject;
typedef struct CryptoCtx {
    /* 0x00 */ u8 pad[0x14];
    /* 0x14 */ u8 state[0x14];
    /* 0x28 */ CryptoCtxMethodObject *method_obj;
} CryptoCtx;

void crypto_handle_release_sub(void *);
void lib_free(void *);
void pool_destroy(void *);

/*
 * Tears down a crypto context: releases the state-object, runs the destroy method of the object
 * and frees it, then frees every tracked allocation of the pool (`pool_destroy`). Parameter p is
 * the context.
 */
void crypto_ctx_destroy(CryptoCtx *ctx) {
    crypto_handle_release_sub(ctx->state);
    if (ctx->method_obj != 0) {
        ctx->method_obj->fn(ctx->method_obj);
        lib_free(ctx->method_obj);
    }
    pool_destroy(ctx);
}
/* localdecomp:end func_L39_004F5CE8 */

/* localdecomp:start func_L39_004F5D38 */
/*
 * Checks the context's method pointer against an expected value. Returns 0x203 when no method is
 * set, 0x205 when the first word of the method differs from expected, otherwise 0. Parameters:
 * arg0 is the context, arg1 the expected value.
 */
s32 crypto_ctx_check_method(CryptoCtxInitCtx *ctx, s32 expected)
{
    u32 method;
    s32 err;

    method = ctx->unk_28;
    err = 0x203;
    if (method != 0) {
        method = *(u32 *)method;
        err = 0x205;
        method ^= expected;
        err = (method == 0) ? 0 : 0x205;
    }
    return err;
}
/* localdecomp:end func_L39_004F5D38 */
