#include "common.h"

/* localdecomp:start func_L39_004F5CB0 */
void func_L39_004F5E70(void *);
void func_L39_004F4EE8(void *);
void *func_L39_004F74E8(void *, s32, u32);

/* crypto_ctx_init: Clears a crypto context: its entry list (func_L39_004F5E70, +0xC), the sub-object at +0x14 (func_L39_004F4EE8) and the 8 bytes at +0x28.
 * Parameter p is the context. */
void func_L39_004F5CB0(u8 *ctx) {
    func_L39_004F5E70(ctx);
    func_L39_004F4EE8(ctx + 0x14);
    func_L39_004F74E8(ctx + 0x28, 0, 8);
}
/* localdecomp:end func_L39_004F5CB0 */

/* localdecomp:start func_L39_004F5CE8 */
typedef struct O_004F5CE8 { void (*fn)(struct O_004F5CE8 *); } O_004F5CE8;
typedef struct S_004F5CE8 { u8 pad[0x14]; u8 state[0x14]; O_004F5CE8 *method_obj; } S_004F5CE8;

void func_L39_004F4EB8(void *);
void func_L39_004F7620(void *);
void func_L39_004F5FA0(void *);

/* crypto_ctx_destroy: Tears down a crypto context: releases the state-object at +0x14, runs the destroy method of the object at +0x28 and frees it, then frees every tracked allocation of the pool (func_L39_004F5FA0).
 * Parameter p is the context. */
void func_L39_004F5CE8(S_004F5CE8 *ctx) {
    func_L39_004F4EB8(ctx->state);
    if (ctx->method_obj != 0) {
        ctx->method_obj->fn(ctx->method_obj);
        func_L39_004F7620(ctx->method_obj);
    }
    func_L39_004F5FA0(ctx);
}
/* localdecomp:end func_L39_004F5CE8 */

/* localdecomp:start func_L39_004F5D38 */
/* crypto_ctx_check_method: Checks the context's method pointer at +0x28 against an expected value. Returns 0x203 when no method is set, 0x205 when the first word of the method differs from expected, otherwise 0.
 * Parameters: arg0 is the context, arg1 the expected value. */
s32 func_L39_004F5D38(void *ctx, s32 expected)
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
