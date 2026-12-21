#include "common.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;

/* localdecomp:start func_L39_004F5DA0 */
extern s32 D_L39_0046EE90[];
extern s32 D_L39_0046EEE0[];
extern s32 D_L39_0046EF30[];
struct S_004F5DA0;
typedef struct V_004F5DA0 V_004F5DA0;
typedef struct {
    s32 (*init)(V_004F5DA0 *, struct S_004F5DA0 *);
    s32 (*finish)(V_004F5DA0 *, struct S_004F5DA0 *);
} VT_004F5DA0;
struct V_004F5DA0 { VT_004F5DA0 *vt; };
typedef struct S_004F5DA0 { u8 pad0[0xC]; s32 count; u8 pad10[0x18]; s32 r; s32 flags; } S_004F5DA0;

/* crypto_ctx_set_method: Installs the method object a1 on the context a0: calls its first vtable method, then its second one if present, and keeps the second one's result in a0->r. Returns 0x200 when a context that already has a count refuses an object other than the one its flags (bits 2, 4, 8) allow (D_L39_0046EE90, D_L39_0046EEE0, D_L39_0046EF30). Returns 0x206 when the second method returns 0.
 * Returns the first method's error code otherwise, or 0. */
s32 func_L39_004F5DA0(S_004F5DA0 *ctx, V_004F5DA0 *method) {
    s32 r;

    if (ctx->count != 0
        && (!(ctx->flags & 2) || method != (V_004F5DA0 *)D_L39_0046EE90)
        && (!(ctx->flags & 4) || method != (V_004F5DA0 *)D_L39_0046EEE0)
        && (!(ctx->flags & 8) || method != (V_004F5DA0 *)D_L39_0046EF30)) {
        return 0x200;
    }
    r = method->vt->init(method, ctx);
    if (r != 0) {
        return r;
    }
    if (method->vt->finish != 0) {
        r = method->vt->finish(method, ctx);
        ctx->r = r;
        if (r == 0) {
            return 0x206;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004F5DA0 */

/* localdecomp:start func_L39_004F5E70 */
extern void func_L39_004F5F80(void *);
extern void func_L39_004F74E8(void *, s32, s32);

/* entry_list_init: Clears a crypto context's entry list: func_L39_004F5F80 on the first 0xC bytes and 8 bytes at +0xC (count and array).
 * Parameter p is the context. */
void func_L39_004F5E70(u8 *ctx) {
    func_L39_004F5F80(ctx);
    func_L39_004F74E8(ctx + 0xC, 0, 8);
}
/* localdecomp:end func_L39_004F5E70 */
