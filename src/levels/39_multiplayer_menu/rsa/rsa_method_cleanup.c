#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004E3060 */
extern void BN_free(void *);
extern void method_call_finish(void *);
extern void CRYPTO_free(void *);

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

/* Release the integers and per-prime arithmetic contexts held by ctx and return zero. */
s32 rsa_method_cleanup(RsaContext_004E3060 *ctx) {
    RsaKey_004E3060 *key = ctx->key;
    s32 count;
    s32 i;

    if (key == 0) {
        return 0;
    }
    count = key->count;
    BN_free(key->modulus);
    BN_free(key->public_exponent);
    BN_free(key->private_exponent);
    for (i = 0; i < count; i++) {
        BN_free(&key->components[i * 3]);
        BN_free(&key->components[i * 3 + 1]);
        BN_free(&key->components[i * 3 + 2]);
        if (key->prime_contexts[i] != 0) {
            method_call_finish(key->prime_contexts[i]);
        }
    }
    if (key->components != 0) {
        CRYPTO_free(key->components);
    }
    if (key->prime_contexts != 0) {
        CRYPTO_free(key->prime_contexts);
    }
    if (key->public_context != 0) {
        method_call_finish(key->public_context);
    }
    CRYPTO_free(key);
    return 0;
}
/* localdecomp:end func_L39_004E3060 */

/* localdecomp:start func_L39_004E3178 */
typedef struct RsaBigNum {
    s32 f[5];
} RsaBigNum;

typedef struct RsaKeyState {
    s32 reserved;
    RsaBigNum n;
    RsaBigNum e;
    RsaBigNum d;
    s32 count;
    RsaBigNum *primes;
    s32 rng;
    s32 options;
    void **monts;
    void *mont;
    s32 padding;
} RsaKeyState;

typedef struct RsaMethodDescriptor {
    s32 _p0[7];
    s32 padding;
} RsaMethodDescriptor;

typedef struct RsaMethodContext {
    RsaMethodDescriptor *method;
    s32 attributes;
    RsaKeyState *key;
    s32 flags;
} RsaMethodContext;

typedef struct RsaInitAttribute {
    s32 _p0[3];
    s32 data;
    s32 len;
} RsaInitAttribute;

extern void *CRYPTO_malloc(s32);
extern void *mp_memset(void *, s32, s32);
extern s32 crypto_attrs_require(void *, s32, void *);
extern s32 crypto_attrs_find(void *, s32, s32, s32 *, RsaInitAttribute **, s32);
extern void *BN_CTX_new(void);
extern void BN_CTX_free(void *);
extern void BN_init(RsaBigNum *);
extern s32 bn_method_call_default(s32, void **);
extern void *BN_bin2bn(s32, s32, RsaBigNum *);
extern s32 method_select_and_call(void *, RsaBigNum *, s32, s32, void *);
extern u8 rsa_private_attr_ids[];
extern u8 rsa_public_attr_ids[];

typedef struct {
    /* 0x000 */ u8 pad_00[0x10C];
    /* 0x10C */ s32 options;
} RsaMethodCleanupBnctx;


/*
 * Load RSA key records from attrs into ctx and prepare the public and private method state as
 * available. Return zero or a setup error.
 */
s32 rsa_method_init(RsaMethodContext *ctx, void *attrs) {
    s32 i;
    RsaInitAttribute *attr;
    s32 cursor;
    s32 status;
    RsaKeyState *key;
    RsaMethodCleanupBnctx *bnctx;
    s32 count;
    RsaBigNum *primes;
    void **monts;

    status = 1;
    cursor = 0;
    key = ctx->key;
    if (key != 0) {
        rsa_method_cleanup((RsaContext_004E3060 *)ctx);
    }
    key = CRYPTO_malloc(0x5C);
    if (key == 0) {
        return 1;
    }
    mp_memset(key, 0, 0x5C);
    ctx->key = key;
    ctx->flags &= ~5;
    i = 0;
    if (crypto_attrs_require(attrs, 0x10, rsa_private_attr_ids) == 0) {
        ctx->flags |= 4;
        i = 1;
    }
    if (crypto_attrs_require(attrs, 0x10, rsa_public_attr_ids) == 0) {
        ctx->flags |= 1;
        i = 1;
    }
    if (i == 0) {
        return 4;
    }
    key->padding = ctx->method->padding;
    i = 0;
    crypto_attrs_find(attrs, 1, 2, &i, &attr, 4);
    key->rng = attr != 0 ? attr->data : 0;
    crypto_attrs_find(attrs, 1, 3, &i, &attr, 4);
    key->options = attr != 0 ? attr->data : 0;
    bnctx = BN_CTX_new();
    if (bnctx == 0) {
        goto out;
    }
    bnctx->options = key->options;
    /* The private attribute set supplies three integer slots per prime. */
    if (ctx->flags & 4) {
        i = 0;
        crypto_attrs_find(attrs, 0x10, 1, &i, &attr, 4);
        if (attr == 0) {
            status = 2;
            goto out;
        }
        count = attr->len;
        key->count = count;
        primes = CRYPTO_malloc(count * 0x3C);
        if (primes == 0) {
            goto out;
        }
        for (i = 0; i < count * 3; i++) {
            BN_init(&primes[i]);
        }
        monts = CRYPTO_malloc(count * 4);
        if (monts == 0) {
            goto out;
        }
        key->monts = monts;
        for (i = 0; i < count; i++) {
            bn_method_call_default(0, &monts[i]);
        }
        key->primes = primes;
        crypto_attrs_find(attrs, 0x10, 0x12, &i, &attr, 4);
        BN_bin2bn(attr->data, attr->len, &key->d);
        for (i = 0; i < count; i++) {
            crypto_attrs_find(attrs, 0x10, i * 3 + 0x13, &cursor, &attr, 4);
            BN_bin2bn(attr->data, attr->len, &primes[i * 3]);
            crypto_attrs_find(attrs, 0x10, i * 3 + 0x14, &cursor, &attr, 4);
            if (attr == 0) {
                goto out;
            }
            BN_bin2bn(attr->data, attr->len, &primes[i * 3 + 1]);
            if (i != 0) {
                crypto_attrs_find(attrs, 0x10, i * 3 + 0x15, &cursor, &attr, 4);
                if (attr == 0) {
                    goto out;
                }
                BN_bin2bn(attr->data, attr->len, &primes[i * 3 + 2]);
            }
            if (method_select_and_call(monts[i], &primes[i * 3], 1, 0, bnctx) != 0) {
                goto out;
            }
            if (method_select_and_call(monts[i], &primes[i * 3 + 1], 3, 0, bnctx) != 0) {
                goto out;
            }
        }
    }
    i = 0;
    crypto_attrs_find(attrs, 0x10, 0x10, &i, &attr, 4);
    BN_bin2bn(attr->data, attr->len, &key->n);
    if (ctx->flags & 1) {
        crypto_attrs_find(attrs, 0x10, 0x11, &i, &attr, 4);
        if (attr == 0) {
            goto out;
        }
        BN_bin2bn(attr->data, attr->len, &key->e);
        bn_method_call_default(0, &key->mont);
        if (method_select_and_call(key->mont, &key->n, 1, 0, bnctx) != 0) {
            goto out;
        }
        if (method_select_and_call(key->mont, &key->e, 3, 0, bnctx) != 0) {
            goto out;
        }
    }
    status = 0;
out:
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    return status;
}
/* localdecomp:end func_L39_004E3178 */
