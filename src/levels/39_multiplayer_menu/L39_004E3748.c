#include "common.h"

/* declared by functions of L39_004E2DD0.c, which this file was cut from */
extern s32 func_L39_004E3748(void *, s32, u8 *, u32 *, u32, s32, s32, s32);

/* localdecomp:start func_L39_004E3748 */
typedef struct BigNumber_004E3748 {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E3748;

typedef struct EncodingMethod_004E3748 {
    s32 (*encode)(s32, u8 *, s32, s32, s32, s32);
} EncodingMethod_004E3748;

typedef struct RsaKey_004E3748 {
    s32 _p0;
    BigNumber_004E3748 n;
    u8 _p18[0x30];
    s32 rng;
    u8 _p4C[0xC];
    EncodingMethod_004E3748 *meth;
} RsaKey_004E3748;

typedef struct RsaContext_004E3748 {
    s32 _p0[2];
    RsaKey_004E3748 *rsa;
} RsaContext_004E3748;

extern void func_L39_004FC370();
extern s32 func_L39_004FC158(BigNumber_004E3748 *);
extern void func_L39_004FC780(u8 *, s32, BigNumber_004E3748 *);
extern s32 func_L39_004E38F0();
extern s32 func_L39_004FC8C0(BigNumber_004E3748 *, u8 *);
extern void func_L39_004FC228(BigNumber_004E3748 *);

/* rsa_method_private_encrypt: Apply the selected encoding and private operation to length bytes
 * at input with options. For modes 1 and 10 write a full-width block within capacity to out and
 * out_len. Return method status. */
s32 func_L39_004E3748(void *ctx, s32 mode, u8 *out, u32 *out_len, u32 capacity, s32 input, s32 length, s32 options)
{
    BigNumber_004E3748 encoded;
    BigNumber_004E3748 result;
    RsaKey_004E3748 *key;
    s32 width;
    s32 padding;
    s32 result_len;
    s32 status = 1;

    if (mode != 1 && mode != 10) {
        return 2;
    }
    func_L39_004FC370(&encoded);
    func_L39_004FC370(&result);
    key = ((RsaContext_004E3748 *)ctx)->rsa;
    width = (func_L39_004FC158(&key->n) + 7) / 8;
    if (capacity < width) {
        status = 1;
        goto err;
    }
    if (key->meth->encode(key->rng, out, width, input, length, options) != 0) {
        goto err;
    }
    func_L39_004FC780(out, width, &encoded);
    if (func_L39_004E38F0(&result, &encoded, key) != 0) {
        goto err;
    }
    result_len = (func_L39_004FC158(&result) + 7) / 8;
    if (width < result_len) {
        goto err;
    }
    padding = width - func_L39_004FC8C0(&result, out + (width - result_len));
    for (result_len = 0; result_len < padding; result_len++) {
        out[result_len] = 0;
    }
    *out_len = width;
    status = 0;
err:
    func_L39_004FC228(&result);
    func_L39_004FC228(&encoded);
    return status;
}
/* localdecomp:end func_L39_004E3748 */

/* localdecomp:start func_L39_004E38F0 */
typedef struct BigNumber_004E38F0 {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BigNumber_004E38F0;

typedef struct ArithmeticContext_004E38F0 {
    u8 _p0[0x10C];
    s32 options;
} ArithmeticContext_004E38F0;

typedef struct RsaKey_004E38F0 {
    s32 _p0[16];
    s32 count;
    BigNumber_004E38F0 *components;
    s32 _p48;
    s32 options;
    void **prime_contexts;
} RsaKey_004E38F0;

extern ArithmeticContext_004E38F0 *func_L39_004FC3C8(void);
extern void func_L39_004FC448(ArithmeticContext_004E38F0 *);
extern void func_L39_004FC370(BigNumber_004E38F0 *);
extern void func_L39_004FC1A0(BigNumber_004E38F0 *);
extern BigNumber_004E38F0 *func_L39_004FC5C0(BigNumber_004E38F0 *, BigNumber_004E38F0 *);
extern s32 func_L39_004FCE30(void *, BigNumber_004E38F0 *, BigNumber_004E38F0 *, s32, s32, ArithmeticContext_004E38F0 *);
extern s32 func_L39_004FCFD0(BigNumber_004E38F0 *, BigNumber_004E38F0 *, BigNumber_004E38F0 *, ArithmeticContext_004E38F0 *);
extern s32 func_L39_004FBDA0(BigNumber_004E38F0 *, BigNumber_004E38F0 *, BigNumber_004E38F0 *);
extern s32 func_L39_004FB9A0(BigNumber_004E38F0 *, BigNumber_004E38F0 *, BigNumber_004E38F0 *);
extern s32 func_L39_004FBED8(BigNumber_004E38F0 *, BigNumber_004E38F0 *, BigNumber_004E38F0 *, ArithmeticContext_004E38F0 *);

/* rsa_private_transform: Combine the private operation results for key into result for the
 * supplied input. Return zero on success or 1 on failure. */
s32 func_L39_004E38F0(BigNumber_004E38F0 *result, BigNumber_004E38F0 *input, RsaKey_004E38F0 *key) {
    BigNumber_004E38F0 product;
    BigNumber_004E38F0 modulus;
    BigNumber_004E38F0 residue;
    ArithmeticContext_004E38F0 *ctx;
    s32 i;
    s32 status;

    status = 1;
    if ((ctx = func_L39_004FC3C8()) == 0) {
        goto err;
    }
    ctx->options = key->options;
    func_L39_004FC370(&residue);
    func_L39_004FC370(&product);
    func_L39_004FC370(&modulus);
    if (func_L39_004FCE30(key->prime_contexts[0], result, input, 0, 0, ctx) != 0) {
        goto err;
    }
    for (i = 1; i < key->count; i++) {
        if (i < 2) {
            func_L39_004FC5C0(&modulus, &key->components[0]);
        } else {
            func_L39_004FCFD0(&modulus, &modulus, &key->components[(i - 1) * 3], ctx);
        }
        if (func_L39_004FCE30(key->prime_contexts[i], &residue, input, 0, 0, ctx) != 0) {
            goto err;
        }
        if (!func_L39_004FBDA0(&residue, &residue, result)) {
            goto err;
        }
        if (residue.neg) {
            if (!func_L39_004FB9A0(&residue, &residue, &key->components[i * 3])) {
                goto err;
            }
            if (residue.neg) {
                if (!func_L39_004FBED8(&residue, &residue, &key->components[i * 3], ctx)) {
                    goto err;
                }
                if (!func_L39_004FB9A0(&residue, &residue, &key->components[i * 3])) {
                    goto err;
                }
            }
        }
        if (!func_L39_004FCFD0(&product, &residue, &key->components[i * 3 + 2], ctx)) {
            goto err;
        }
        if (!func_L39_004FBED8(&residue, &product, &key->components[i * 3], ctx)) {
            goto err;
        }
        if (!func_L39_004FCFD0(&product, &residue, &modulus, ctx)) {
            goto err;
        }
        if (!func_L39_004FB9A0(result, result, &product)) {
            goto err;
        }
    }
    status = 0;
err:
    if (ctx != 0) {
        func_L39_004FC448(ctx);
    }
    func_L39_004FC1A0(&residue);
    func_L39_004FC1A0(&product);
    func_L39_004FC1A0(&modulus);
    return status;
}
/* localdecomp:end func_L39_004E38F0 */
