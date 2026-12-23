#include "common.h"

/* localdecomp:start func_L39_004E3060 */
extern void func_L39_004FC228(void *);
extern void func_L39_004FCD30(void *);
extern void func_L39_004BEF28(void *);

typedef struct KeyComponent_004E3060 {
    char a[0x14];
} KeyComponent_004E3060;

typedef struct RsaKey_004E3060 {
    char _p0[0x4];
    char modulus[0x14];
    char public_exponent[0x14];
    char private_exponent[0x14];
    s32 count;
    KeyComponent_004E3060 *components;
    char _p48[0x8];
    void **prime_contexts;
    void *public_context;
} RsaKey_004E3060;

typedef struct RsaContext_004E3060 {
    char _p0[0x8];
    RsaKey_004E3060 *key;
} RsaContext_004E3060;

/* rsa_method_cleanup: Release the integers and per-prime arithmetic contexts held by ctx and
 * return zero. */
s32 func_L39_004E3060(RsaContext_004E3060 *ctx) {
    RsaKey_004E3060 *key = ctx->key;
    s32 count;
    s32 i;

    if (key == 0) {
        return 0;
    }
    count = key->count;
    func_L39_004FC228(key->modulus);
    func_L39_004FC228(key->public_exponent);
    func_L39_004FC228(key->private_exponent);
    for (i = 0; i < count; i++) {
        func_L39_004FC228(&key->components[i * 3]);
        func_L39_004FC228(&key->components[i * 3 + 1]);
        func_L39_004FC228(&key->components[i * 3 + 2]);
        if (key->prime_contexts[i] != 0) {
            func_L39_004FCD30(key->prime_contexts[i]);
        }
    }
    if (key->components != 0) {
        func_L39_004BEF28(key->components);
    }
    if (key->prime_contexts != 0) {
        func_L39_004BEF28(key->prime_contexts);
    }
    if (key->public_context != 0) {
        func_L39_004FCD30(key->public_context);
    }
    func_L39_004BEF28(key);
    return 0;
}
/* localdecomp:end func_L39_004E3060 */

/* localdecomp:start func_L39_004E3178 */
typedef struct BigNumber_004E3178 {
    s32 f[5];
} BigNumber_004E3178;

typedef struct RsaKey_004E3178 {
    s32 reserved;
    BigNumber_004E3178 n;
    BigNumber_004E3178 e;
    BigNumber_004E3178 d;
    s32 count;
    BigNumber_004E3178 *primes;
    s32 rng;
    s32 options;
    void **monts;
    void *mont;
    s32 padding;
} RsaKey_004E3178;

typedef struct RsaMethod_004E3178 {
    s32 _p0[7];
    s32 padding;
} RsaMethod_004E3178;

typedef struct RsaContext_004E3178 {
    RsaMethod_004E3178 *method;
    s32 attributes;
    RsaKey_004E3178 *key;
    s32 flags;
} RsaContext_004E3178;

typedef struct KeyAttribute_004E3178 {
    s32 _p0[3];
    s32 data;
    s32 len;
} KeyAttribute_004E3178;

extern void *func_L39_004BEED8(s32);
extern void *func_0011D534(void *, s32, s32);
extern s32 func_L39_004E4BE0(void *, s32, void *);
extern s32 func_L39_004E4AE8(void *, s32, s32, s32 *, KeyAttribute_004E3178 **, s32);
extern void *func_L39_004FC3C8(void);
extern void func_L39_004FC448(void *);
extern void func_L39_004FC370(BigNumber_004E3178 *);
extern s32 func_L39_004FCCC8(s32, void **);
extern void *func_L39_004FC780(s32, s32, BigNumber_004E3178 *);
extern s32 func_L39_004FCD58(void *, BigNumber_004E3178 *, s32, s32, void *);
extern u8 D_L39_0046D300[];
extern u8 D_L39_0046D320[];

/* rsa_method_init: Load RSA key records from attrs into ctx and prepare the public and private
 * method state as available. Return zero or a setup error. */
s32 func_L39_004E3178(RsaContext_004E3178 *ctx, void *attrs) {
    s32 i;
    KeyAttribute_004E3178 *attr;
    s32 cursor;
    s32 status;
    RsaKey_004E3178 *key;
    void *bnctx;
    s32 count;
    BigNumber_004E3178 *primes;
    void **monts;

    status = 1;
    cursor = 0;
    key = ctx->key;
    if (key != 0) {
        func_L39_004E3060((RsaContext_004E3060 *)ctx);
    }
    key = func_L39_004BEED8(0x5C);
    if (key == 0) {
        return 1;
    }
    func_0011D534(key, 0, 0x5C);
    ctx->key = key;
    ctx->flags &= ~5;
    i = 0;
    if (func_L39_004E4BE0(attrs, 0x10, D_L39_0046D300) == 0) {
        ctx->flags |= 4;
        i = 1;
    }
    if (func_L39_004E4BE0(attrs, 0x10, D_L39_0046D320) == 0) {
        ctx->flags |= 1;
        i = 1;
    }
    if (i == 0) {
        return 4;
    }
    key->padding = ctx->method->padding;
    i = 0;
    func_L39_004E4AE8(attrs, 1, 2, &i, &attr, 4);
    key->rng = attr != 0 ? attr->data : 0;
    func_L39_004E4AE8(attrs, 1, 3, &i, &attr, 4);
    key->options = attr != 0 ? attr->data : 0;
    bnctx = func_L39_004FC3C8();
    if (bnctx == 0) {
        goto out;
    }
    *(s32 *)((u8 *)bnctx + 0x10C) = key->options;
    /* The private attribute set supplies three integer slots per prime. */
    if (ctx->flags & 4) {
        i = 0;
        func_L39_004E4AE8(attrs, 0x10, 1, &i, &attr, 4);
        if (attr == 0) {
            status = 2;
            goto out;
        }
        count = attr->len;
        key->count = count;
        primes = func_L39_004BEED8(count * 0x3C);
        if (primes == 0) {
            goto out;
        }
        for (i = 0; i < count * 3; i++) {
            func_L39_004FC370(&primes[i]);
        }
        monts = func_L39_004BEED8(count * 4);
        if (monts == 0) {
            goto out;
        }
        key->monts = monts;
        for (i = 0; i < count; i++) {
            func_L39_004FCCC8(0, &monts[i]);
        }
        key->primes = primes;
        func_L39_004E4AE8(attrs, 0x10, 0x12, &i, &attr, 4);
        func_L39_004FC780(attr->data, attr->len, &key->d);
        for (i = 0; i < count; i++) {
            func_L39_004E4AE8(attrs, 0x10, i * 3 + 0x13, &cursor, &attr, 4);
            func_L39_004FC780(attr->data, attr->len, &primes[i * 3]);
            func_L39_004E4AE8(attrs, 0x10, i * 3 + 0x14, &cursor, &attr, 4);
            if (attr == 0) {
                goto out;
            }
            func_L39_004FC780(attr->data, attr->len, &primes[i * 3 + 1]);
            if (i != 0) {
                func_L39_004E4AE8(attrs, 0x10, i * 3 + 0x15, &cursor, &attr, 4);
                if (attr == 0) {
                    goto out;
                }
                func_L39_004FC780(attr->data, attr->len, &primes[i * 3 + 2]);
            }
            if (func_L39_004FCD58(monts[i], &primes[i * 3], 1, 0, bnctx) != 0) {
                goto out;
            }
            if (func_L39_004FCD58(monts[i], &primes[i * 3 + 1], 3, 0, bnctx) != 0) {
                goto out;
            }
        }
    }
    i = 0;
    func_L39_004E4AE8(attrs, 0x10, 0x10, &i, &attr, 4);
    func_L39_004FC780(attr->data, attr->len, &key->n);
    if (ctx->flags & 1) {
        func_L39_004E4AE8(attrs, 0x10, 0x11, &i, &attr, 4);
        if (attr == 0) {
            goto out;
        }
        func_L39_004FC780(attr->data, attr->len, &key->e);
        func_L39_004FCCC8(0, &key->mont);
        if (func_L39_004FCD58(key->mont, &key->n, 1, 0, bnctx) != 0) {
            goto out;
        }
        if (func_L39_004FCD58(key->mont, &key->e, 3, 0, bnctx) != 0) {
            goto out;
        }
    }
    status = 0;
out:
    if (bnctx != 0) {
        func_L39_004FC448(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E3178 */
