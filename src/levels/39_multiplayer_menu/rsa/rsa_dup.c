#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004EAB38 */
/* log: v1 natural OpenSSL-like dup */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
} RsaExtraData;

typedef struct {
    s32 f0;
    s32 attrs;
    void *method;
    s32 ctx;
    s32 references;
    s32 flags;
    RsaExtraData *extra;
} RsaWrapper;

extern void *rsa_new_from_method(void *);
s32 crypto_attrs_copy(s32, s32, s32);
extern void *CRYPTO_malloc(s32);
extern void rsa_free(void *);

/* rsa_dup: Copy the method, attributes and optional extra data of rsa. Return a new wrapper or
 * null. */
RsaWrapper *rsa_dup(RsaWrapper *rsa) {
    RsaWrapper *copy;

    if ((copy = rsa_new_from_method(rsa->method)) == 0) {
        return 0;
    }
    if (!crypto_attrs_copy(copy->attrs, rsa->attrs, 0x12)) {
        goto err;
    }
    if (rsa->extra != 0) {
        copy->extra = CRYPTO_malloc(sizeof(RsaExtraData));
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
        rsa_free(copy);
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
s32 rsa_get_flags(RsaGetFlagsView_004EABF0 *rsa) {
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

extern s32 crypto_lock(s32, s32, char *, s32);
extern void *crypto_method_ctx_new(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);
extern void crypto_method_ctx_free(void *);
extern char rsa_context_lock_source[];

/* rsa_get_method_ctx: Return the cached context of rsa, initializing it under the RSA lock if
 * needed. Return null on failure. */
void *rsa_get_method_ctx(RsaGetMethodCtxView_004EAC08 *rsa) {
    void *ctx;

    if (rsa->ctx == 0) {
        crypto_lock(9, 9, rsa_context_lock_source, 0x352);
        if (rsa->ctx == 0) {
            ctx = crypto_method_ctx_new();
            if (ctx != 0) {
                if (crypto_method_init(ctx, rsa->method, rsa->attrs, 0, 0) != 0) {
                    crypto_method_ctx_free(ctx);
                    ctx = 0;
                } else {
                    rsa->ctx = ctx;
                }
            }
        } else {
            ctx = rsa->ctx;
        }
        crypto_lock(10, 9, rsa_context_lock_source, 0x367);
    } else {
        ctx = rsa->ctx;
    }
    return ctx;
}
/* localdecomp:end func_L39_004EAC08 */
