#include "common.h"

/* localdecomp:start func_L39_004EAB38 */
/* log: v1 natural OpenSSL-like dup */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} RsaExtraData_004EAB38;

typedef struct {
    s32 f0;
    s32 attrs;
    void *method;
    s32 ctx;
    s32 references;
    s32 flags;
    RsaExtraData_004EAB38 *extra;
} RsaKey_004EAB38;

extern void *func_L39_005059C0(void *);
s32 func_L39_004E4688(s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004EA410(void *);

/* rsa_dup: Copy the method, attributes and optional extra data of rsa. Return a new wrapper or
 * null. */
RsaKey_004EAB38 *func_L39_004EAB38(RsaKey_004EAB38 *rsa) {
    RsaKey_004EAB38 *copy;

    if ((copy = func_L39_005059C0(rsa->method)) == 0) {
        return 0;
    }
    if (!func_L39_004E4688(copy->attrs, rsa->attrs, 0x12)) {
        goto err;
    }
    if (rsa->extra != 0) {
        copy->extra = func_L39_004BEED8(sizeof(RsaExtraData_004EAB38));
        if (copy->extra == 0) {
            goto err;
        }
        copy->extra->a = rsa->extra->a;
        copy->extra->b = rsa->extra->b;
        copy->extra->c = rsa->extra->c;
    }
    return copy;
err:
    if (copy != 0) {
        func_L39_004EA410(copy);
    }
    return 0;
}
/* localdecomp:end func_L39_004EAB38 */

/* localdecomp:start func_L39_004EABF0 */
typedef struct RsaGetFlagsView_004EABF0 {
    u8 pad0[0x14];
    s32 flags;
} RsaGetFlagsView_004EABF0;

/* rsa_get_flags: Return the flags of rsa or zero if absent. */
s32 func_L39_004EABF0(RsaGetFlagsView_004EABF0 *rsa) {
    s32 flags = 0;
    if (rsa != 0) {
        flags = rsa->flags;
    }
    return flags;
}
/* localdecomp:end func_L39_004EABF0 */

/* localdecomp:start func_L39_004EAC08 */
typedef struct RsaGetMethodCtxView_004EAC08 {
    /* 0x00 */ s32 f0;
    /* 0x04 */ s32 attrs;
    /* 0x08 */ s32 method;
    /* 0x0C */ void *ctx;
} RsaGetMethodCtxView_004EAC08;

extern s32 func_L39_004BECC0(s32, s32, char *, s32);
extern void *func_L39_004E2D20(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);
extern void func_L39_004E2D68(void *);
extern char D_L39_00477598[];

/* rsa_get_method_ctx: Return the cached context of rsa, initializing it under the RSA lock if
 * needed. Return null on failure. */
void *func_L39_004EAC08(RsaGetMethodCtxView_004EAC08 *rsa) {
    void *ctx;

    if (rsa->ctx == 0) {
        func_L39_004BECC0(9, 9, D_L39_00477598, 0x352);
        if (rsa->ctx == 0) {
            ctx = func_L39_004E2D20();
            if (ctx != 0) {
                if (func_L39_004E2DD0(ctx, rsa->method, rsa->attrs, 0, 0) != 0) {
                    func_L39_004E2D68(ctx);
                    ctx = 0;
                } else {
                    rsa->ctx = ctx;
                }
            }
        } else {
            ctx = rsa->ctx;
        }
        func_L39_004BECC0(10, 9, D_L39_00477598, 0x367);
    } else {
        ctx = rsa->ctx;
    }
    return ctx;
}
/* localdecomp:end func_L39_004EAC08 */
