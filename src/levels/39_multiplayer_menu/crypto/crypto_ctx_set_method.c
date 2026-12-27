#include "common.h"
#include "names/levels/level_39.h"
#include "structs/gameplay_types.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */

/* localdecomp:start func_L39_004F5DA0 */
extern s32 crypto_method_for_flag_2[];
extern s32 crypto_method_for_flag_4[];
extern s32 crypto_method_for_flag_8[];
struct CryptoMethodTarget;
typedef struct CryptoMethod CryptoMethod;
typedef struct {
    s32 (*init)(CryptoMethod *, struct CryptoMethodTarget *);
    s32 (*finish)(CryptoMethod *, struct CryptoMethodTarget *);
} CryptoMethodVTable;
struct CryptoMethod {
    /* 0x00 */ CryptoMethodVTable *vt;
};
typedef struct CryptoMethodTarget {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 count;
    /* 0x10 */ u8 pad10[0x18];
    /* 0x28 */ s32 r;
    /* 0x2C */ s32 flags;
} CryptoMethodTarget;

/*
 * Installs the method object a1 on the context a0: calls its first vtable method, then its second
 * one if present, and keeps the second one's result in a0->r. Returns 0x200 when a context that
 * already has a count refuses an object other than the one its flags (bits 2, 4, 8) allow
 * (`crypto_method_for_flag_2`, `crypto_method_for_flag_4`, `crypto_method_for_flag_8`). Returns
 * 0x206 when the second method returns 0. Returns the first method's error code otherwise, or 0.
 */
s32 crypto_ctx_set_method(CryptoMethodTarget *ctx, CryptoMethod *method) {
    s32 r;

    if (ctx->count != 0
        && (!(ctx->flags & 2) || method != (CryptoMethod *)crypto_method_for_flag_2)
        && (!(ctx->flags & 4) || method != (CryptoMethod *)crypto_method_for_flag_4)
        && (!(ctx->flags & 8) || method != (CryptoMethod *)crypto_method_for_flag_8)) {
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
extern void mem_clear_12(void *);
extern void mem_set_checked(void *, s32, s32);

/*
 * Clears a crypto context's entry list: `mem_clear_12` on the first 0xC bytes and 8 bytes (count
 * and array). Parameter p is the context.
 */
void entry_list_init(u8 *ctx) {
    mem_clear_12(ctx);
    mem_set_checked(ctx + 0xC, 0, 8);
}
/* localdecomp:end func_L39_004F5E70 */
