#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004E2DD0.c, which this file was cut from */
extern s32 rsa_method_private_encrypt(void *, s32, u8 *, u32 *, u32, s32, s32, s32);

/* localdecomp:start func_L39_004E3748 */
typedef struct BigNumber_004E3748 {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E3748;

typedef struct RsaEncodeMethod {
    s32 (*encode)(s32, u8 *, s32, s32, s32, s32);
} RsaEncodeMethod;

typedef struct RsaKey {
    s32 _p0;
    BigNumber_004E3748 n;
    u8 _p18[0x30];
    s32 rng;
    u8 _p4C[0xC];
    RsaEncodeMethod *meth;
} RsaKey;

typedef struct RsaContext {
    s32 _p0[2];
    RsaKey *rsa;
} RsaContext;

extern void BN_init();
extern s32 BN_num_bits(BigNumber_004E3748 *);
extern void BN_bin2bn(u8 *, s32, BigNumber_004E3748 *);
extern s32 rsa_private_transform();
extern s32 BN_bn2bin(BigNumber_004E3748 *, u8 *);
extern void BN_free(BigNumber_004E3748 *);

/* rsa_method_private_encrypt: Apply the selected encoding and private operation to length bytes
 * at input with options. For modes 1 and 10 write a full-width block within capacity to out and
 * out_len. Return method status. */
s32 rsa_method_private_encrypt(void *ctx, s32 mode, u8 *out, u32 *out_len, u32 capacity, s32 input, s32 length, s32 options)
{
    BigNumber_004E3748 encoded;
    BigNumber_004E3748 result;
    RsaKey *key;
    s32 width;
    s32 padding;
    s32 result_len;
    s32 status = 1;

    if (mode != 1 && mode != 10) {
        return 2;
    }
    BN_init(&encoded);
    BN_init(&result);
    key = ((RsaContext *)ctx)->rsa;
    width = (BN_num_bits(&key->n) + 7) / 8;
    if (capacity < width) {
        status = 1;
        goto err;
    }
    if (key->meth->encode(key->rng, out, width, input, length, options) != 0) {
        goto err;
    }
    BN_bin2bn(out, width, &encoded);
    if (rsa_private_transform(&result, &encoded, key) != 0) {
        goto err;
    }
    result_len = (BN_num_bits(&result) + 7) / 8;
    if (width < result_len) {
        goto err;
    }
    padding = width - BN_bn2bin(&result, out + (width - result_len));
    for (result_len = 0; result_len < padding; result_len++) {
        out[result_len] = 0;
    }
    *out_len = width;
    status = 0;
err:
    BN_free(&result);
    BN_free(&encoded);
    return status;
}
/* localdecomp:end func_L39_004E3748 */

/* localdecomp:start func_L39_004E38F0 */
typedef struct BigNum {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNum;

typedef struct BnCtx {
    u8 _p0[0x10C];
    s32 options;
} BnCtx;

typedef struct RsaKey_004E38F0 {
    s32 _p0[16];
    s32 count;
    BigNum *components;
    s32 _p48;
    s32 options;
    void **prime_contexts;
} RsaKey_004E38F0;

extern BnCtx *BN_CTX_new(void);
extern void BN_CTX_free(BnCtx *);
extern void BN_init(BigNum *);
extern void BN_clear_free(BigNum *);
extern BigNum *BN_copy(BigNum *, BigNum *);
extern s32 bn_mod_exp_dispatch(void *, BigNum *, BigNum *, s32, s32, BnCtx *);
extern s32 BN_mul(BigNum *, BigNum *, BigNum *, BnCtx *);
extern s32 BN_sub(BigNum *, BigNum *, BigNum *);
extern s32 BN_add(BigNum *, BigNum *, BigNum *);
extern s32 BN_mod(BigNum *, BigNum *, BigNum *, BnCtx *);

/* rsa_private_transform: Combine the private operation results for key into result for the
 * supplied input. Return zero on success or 1 on failure. */
s32 rsa_private_transform(BigNum *result, BigNum *input, RsaKey_004E38F0 *key) {
    BigNum product;
    BigNum modulus;
    BigNum residue;
    BnCtx *ctx;
    s32 i;
    s32 status;

    status = 1;
    if ((ctx = BN_CTX_new()) == 0) {
        goto err;
    }
    ctx->options = key->options;
    BN_init(&residue);
    BN_init(&product);
    BN_init(&modulus);
    if (bn_mod_exp_dispatch(key->prime_contexts[0], result, input, 0, 0, ctx) != 0) {
        goto err;
    }
    for (i = 1; i < key->count; i++) {
        if (i < 2) {
            BN_copy(&modulus, &key->components[0]);
        } else {
            BN_mul(&modulus, &modulus, &key->components[(i - 1) * 3], ctx);
        }
        if (bn_mod_exp_dispatch(key->prime_contexts[i], &residue, input, 0, 0, ctx) != 0) {
            goto err;
        }
        if (!BN_sub(&residue, &residue, result)) {
            goto err;
        }
        if (residue.neg) {
            if (!BN_add(&residue, &residue, &key->components[i * 3])) {
                goto err;
            }
            if (residue.neg) {
                if (!BN_mod(&residue, &residue, &key->components[i * 3], ctx)) {
                    goto err;
                }
                if (!BN_add(&residue, &residue, &key->components[i * 3])) {
                    goto err;
                }
            }
        }
        if (!BN_mul(&product, &residue, &key->components[i * 3 + 2], ctx)) {
            goto err;
        }
        if (!BN_mod(&residue, &product, &key->components[i * 3], ctx)) {
            goto err;
        }
        if (!BN_mul(&product, &residue, &modulus, ctx)) {
            goto err;
        }
        if (!BN_add(result, result, &product)) {
            goto err;
        }
    }
    status = 0;
err:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }
    BN_clear_free(&residue);
    BN_clear_free(&product);
    BN_clear_free(&modulus);
    return status;
}
/* localdecomp:end func_L39_004E38F0 */
