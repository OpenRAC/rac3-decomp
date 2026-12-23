#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F5CB0 */
void entry_list_init(void *);
void crypto_handle_reset_sub(void *);
void *mem_set_checked(void *, s32, u32);

/* crypto_ctx_init: Clears a crypto context: its entry list (`entry_list_init`, +0xC), the sub-object at +0x14 (`crypto_handle_reset_sub`) and the 8 bytes at +0x28.
 * Parameter p is the context. */
void crypto_ctx_init(u8 *ctx) {
    entry_list_init(ctx);
    crypto_handle_reset_sub(ctx + 0x14);
    mem_set_checked(ctx + 0x28, 0, 8);
}
/* localdecomp:end func_L39_004F5CB0 */

/* localdecomp:start func_L39_004F5CE8 */
typedef struct CryptoCtxMethodObject { void (*fn)(struct CryptoCtxMethodObject *); } CryptoCtxMethodObject;
typedef struct CryptoCtx { u8 pad[0x14]; u8 state[0x14]; CryptoCtxMethodObject *method_obj; } CryptoCtx;

void crypto_handle_release_sub(void *);
void lib_free(void *);
void pool_destroy(void *);

/* crypto_ctx_destroy: Tears down a crypto context: releases the state-object at +0x14, runs the destroy method of the object at +0x28 and frees it, then frees every tracked allocation of the pool (`pool_destroy`).
 * Parameter p is the context. */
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
/* crypto_ctx_check_method: Checks the context's method pointer at +0x28 against an expected value. Returns 0x203 when no method is set, 0x205 when the first word of the method differs from expected, otherwise 0.
 * Parameters: arg0 is the context, arg1 the expected value. */
s32 crypto_ctx_check_method(void *ctx, s32 expected)
{
    u32 method;
    s32 err;

    method = *(u32 *)((u8 *)ctx + 0x28);
    err = 0x203;
    if (method != 0) {
        method = *(u32 *)method;
        err = 0x205;
        method ^= (u32)expected;
        err = (method == 0) ? 0 : 0x205;
    }
    return err;
}
/* localdecomp:end func_L39_004F5D38 */
