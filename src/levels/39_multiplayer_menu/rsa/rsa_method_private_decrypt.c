#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/rsa/rsa_method_private_decrypt.h"

/* declared by functions of L39_004DF158.c, which this file was cut from */
extern void *CRYPTO_malloc(s32);

/* localdecomp:start func_L39_004E3B68 */
typedef struct BigNum {
    s32 words[8];
} BigNum;

typedef struct RsaPaddingMethod {
    s32 _p0[3];
    s32 (*decode)(s32, s32 *, s32, s32, s32, s32);
} RsaPaddingMethod;

typedef struct RsaKey_004E3B68 {
    s32 f0;
    s32 modulus[21];
    RsaPaddingMethod *padding;
} RsaKey_004E3B68;

typedef struct RsaContext {
    s32 _p0[2];
    RsaKey_004E3B68 *key;
} RsaContext;

extern void BN_init(BigNum *);
extern void BN_free(BigNum *);
extern s32 BN_num_bits(s32 *);
extern void BN_bin2bn(s32, u32, BigNum *);
extern s32 rsa_private_transform(BigNum *, BigNum *, RsaKey_004E3B68 *);
extern s32 BN_bn2bin(BigNum *, s32);

/* rsa_method_private_decrypt: Handle mode 2 on length input bytes. Decode into out within
 * capacity with options, set out_len and return method status. */
s32 rsa_method_private_decrypt(RsaContext *ctx, s32 mode, s32 out, u32 *out_len, u32 capacity, s32 input, u32 length, s32 options) {
    BigNum encoded;
    BigNum decoded;
    u32 width;
    RsaKey_004E3B68 *key;
    s32 status;
    s32 written;

    status = 1;
    if (mode != 2) {
        return 2;
    }
    BN_init(&encoded);
    BN_init(&decoded);
    key = ctx->key;
    width = (BN_num_bits(key->modulus) + 7) / 8;
    if (capacity >= width) {
        if (width < length) {
            status = 3;
        } else {
            BN_bin2bn(input, length, &encoded);
            if (rsa_private_transform(&decoded, &encoded, key) == 0) {
                written = BN_bn2bin(&decoded, out);
                if (key->padding->decode(out, (s32 *)&width, out, written, width, options) == 0) {
                    status = 0;
                    *out_len = width;
                }
            }
        }
    }
    BN_free(&decoded);
    BN_free(&encoded);
    return status;
}
/* localdecomp:end func_L39_004E3B68 */

/* localdecomp:start func_L39_004E3CB8 */
typedef struct BnCtx {
    u8 _p0[0x10C];
    s32 options;
} BnCtx;

typedef struct PaddingMethod_004E3CB8 {
    s32 _p0[2];
    s32 (*encode)(s32, u8 *, s32, s32, u32, s32);
} PaddingMethod_004E3CB8;

typedef struct RsaKey {
    s32 f0;
    s32 modulus[17];
    s32 rng;
    s32 options;
    s32 _p50;
    s32 public_context;
    PaddingMethod_004E3CB8 *padding;
} RsaKey;

typedef struct RsaContext_004E3CB8 {
    s32 _p0[2];
    RsaKey *key;
} RsaContext_004E3CB8;

extern BnCtx *BN_CTX_new(void);
extern void BN_CTX_free(BnCtx *);
extern s32 bn_mod_exp_dispatch(s32, BigNum *, BigNum *, s32, s32, BnCtx *);

/* rsa_method_public_encrypt: Handle mode 3 by encoding length bytes of input with options and
 * writing a full-width result to out within capacity. Set out_len and return method status. */
s32 rsa_method_public_encrypt(RsaContext_004E3CB8 *ctx, s32 mode, u8 *out, s32 *out_len, u32 capacity, s32 input, u32 length, s32 options) {
    BigNum encoded;
    BigNum result;
    RsaKey *key;
    BnCtx *bnctx;
    s32 width;
    s32 result_len;
    s32 offset;
    s32 i;
    s32 status;

    status = 1;
    bnctx = 0;
    if (mode != 3) {
        return 2;
    }
    BN_init(&encoded);
    BN_init(&result);
    key = ctx->key;
    width = (BN_num_bits(key->modulus) + 7) / 8;
    if (capacity >= width && width >= length) {
        status = key->padding->encode(key->rng, out, width, input, length, options);
        if (status == 0 && ((void *(*)(s32, u32, BigNum *))BN_bin2bn)((s32)out, width, &encoded) != 0) {
            bnctx = BN_CTX_new();
            if (bnctx == 0) {
                status = 1;
            } else {
                bnctx->options = key->options;
                status = bn_mod_exp_dispatch(key->public_context, &result, &encoded, 0, 0, bnctx);
                if (status == 0) {
                    result_len = (BN_num_bits(result.words) + 7) / 8;
                    offset = width - result_len;
                    BN_bn2bin(&result, (s32)(out + offset));
                    if (width >= result_len) {
                        for (i = 0; i < width - result_len; i++) {
                            out[i] = 0;
                        }
                        *out_len = width;
                        status = 0;
                    }
                }
            }
        }
    }
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    BN_free(&result);
    BN_free(&encoded);
    return status;
}
/* localdecomp:end func_L39_004E3CB8 */

/* localdecomp:start func_L39_004E3EB8 */
extern void CRYPTO_free(void *);
extern s32 rsa_method_public_decrypt(void *, s32, u8 *, u32 *, s32, void *, s32, s32);
extern s32 mp_memcmp(void *, void *, s32);

/* rsa_method_compare_signature: Apply the public method to len bytes of signature with options
 * and compare the final expected_len bytes with expected. Store the comparison in matches and
 * return method status. */
s32 rsa_method_compare_signature(void *ctx, s32 unused, void *signature, s32 *matches, s32 len, void *expected, u32 expected_len, s32 options) {
    u32 outlen;
    s32 ok;
    s32 status;
    u8 *decoded;

    status = 1;
    ok = 0;
    decoded = CRYPTO_malloc(len);
    if (decoded != 0) {
        status = rsa_method_public_decrypt(ctx, 4, decoded, &outlen, len, signature, len, options);
        if (status == 0 && outlen >= expected_len) {
            ok = mp_memcmp(expected, decoded + (outlen - expected_len), expected_len) == 0;
        }
    }
    if (matches != 0) {
        *matches = ok;
    }
    if (decoded != 0) {
        CRYPTO_free(decoded);
    }
    return status;
}
/* localdecomp:end func_L39_004E3EB8 */

/* localdecomp:start func_L39_004E3FC0 */
typedef struct PaddingMethod_004E3FC0 {
    s32 _p0;
    s32 (*decode)(u8 *, u32 *, u8 *, s32, s32, s32);
} PaddingMethod_004E3FC0;

typedef struct RsaKey_004E3FC0 {
    s32 f0;
    s32 modulus[17];
    s32 rng;
    s32 options;
    s32 _p50;
    s32 public_context;
    PaddingMethod_004E3FC0 *padding;
} RsaKey_004E3FC0;

typedef struct RsaContext_004E3FC0 {
    s32 _p0[2];
    RsaKey_004E3FC0 *key;
} RsaContext_004E3FC0;

/* rsa_method_public_decrypt: Handle modes 4 and 9 on length bytes of input. Decode into out
 * within capacity with options, set out_len and return method status. */
s32 rsa_method_public_decrypt(void *ctx, s32 mode, u8 *out, u32 *out_len, s32 capacity, void *input, s32 length, s32 options) {
    BigNum encoded;
    BigNum result;
    RsaKey_004E3FC0 *key;
    BnCtx *bnctx;
    s32 width;
    s32 written;
    s32 status;

    status = 1;
    bnctx = 0;
    if (mode != 4 && mode != 9) {
        return 2;
    }
    BN_init(&encoded);
    BN_init(&result);
    key = ((RsaContext_004E3FC0 *)ctx)->key;
    width = (BN_num_bits(key->modulus) + 7) / 8;
    if ((u32)capacity < (u32)width) {
        status = 1;
        goto done;
    }
    if ((u32)width < (u32)length) {
        status = 1;
        goto done;
    }
    bnctx = BN_CTX_new();
    if (bnctx == 0) goto done;
    bnctx->options = key->options;
    if (((void *(*)(s32, u32, BigNum *))BN_bin2bn)((s32)input, length, &encoded) == 0) {
        goto done;
    }
    status = bn_mod_exp_dispatch(key->public_context, &result, &encoded, 0, 0, bnctx);
    if (status != 0) {
        goto done;
    }
    written = BN_bn2bin(&result, (s32)out);
    if (width < written) {
        goto done;
    }
    status = key->padding->decode(out, out_len, out, written, width, options);
    if (status != 0) {
        goto done;
    }
    status = 0;
done:
    if (bnctx != 0) {
        BN_CTX_free(bnctx);
    }
    BN_free(&result);
    BN_free(&encoded);
    return status;
}
/* localdecomp:end func_L39_004E3FC0 */

/* localdecomp:start func_L39_004E4160 */
extern void mp_memset(void *, s32, s32);

/* rsa_pad_type_one: Place length bytes from src in a type 1 signature block of capacity bytes at
 * dst. Return zero or 1 if space is insufficient. */
s32 rsa_pad_type_one(void *unused, u8 *dst, s32 capacity, u8 *src, s32 length) {
    s32 i;
    s32 padding;
    u8 *cursor;

    if (capacity < length + 11) {
        return 1;
    }
    cursor = dst + capacity - length;
    for (i = length - 1; i >= 0; i--) {
        cursor[i] = src[i];
    }
    cursor = dst;
    padding = capacity - 3 - length;
    *cursor++ = 0;
    *cursor++ = 1;
    mp_memset(cursor, 0xFF, padding);
    cursor[padding] = 0;
    return 0;
}
/* localdecomp:end func_L39_004E4160 */

/* localdecomp:start func_L39_004E4218 */
/* rsa_unpad_type_one: Check the type 1 signature block of length bytes at src against width.
 * Return zero with payload in dst and out_len or 2 on format error. */
s32 rsa_unpad_type_one(u8 *dst, s32 *out_len, u8 *src, s32 length, s32 width) {
    s32 i;
    u8 *cursor;
    u8 *end;

    if (length >= width || length < 10) {
        goto err;
    }
    cursor = src;
    end = src + length;
    if (*cursor != 1) {
        goto err;
    }
    cursor++;
    for (i = 0; i < 8; i++) {
        if (*cursor++ != 0xFF) {
            goto err;
        }
    }
    while (cursor != end && *cursor == 0xFF) {
        cursor++;
    }
    if (cursor == end || *cursor++ != 0) {
        goto err;
    }
    *out_len = end - cursor;
    while (cursor != end) {
        *dst++ = *cursor++;
    }
    return 0;
err:
    return 2;
}
/* localdecomp:end func_L39_004E4218 */

/* localdecomp:start func_L39_004E42D8 */
extern s32 crypto_random_bytes(void *, void *, s32);

/* rsa_pad_type_two: Use rng to prepare a type 2 block of capacity bytes in dst from length bytes
 * at src. Return zero or an error for missing space or generator. */
s32 rsa_pad_type_two(void *rng, u8 *dst, s32 capacity, u8 *src, s32 length) {
    s32 i;
    s32 padding;
    u8 *cursor;

    if (rng == 0) {
        return 2;
    }
    if (capacity < length + 11) {
        return 1;
    }
    cursor = dst + capacity - length;
    for (i = length - 1; i >= 0; i--) {
        cursor[i] = src[i];
    }
    cursor = dst;
    padding = capacity - 3 - length;
    *cursor++ = 0;
    *cursor++ = 2;
    crypto_random_bytes(rng, cursor, padding);
    for (i = 0; i < padding; i++) {
        if (cursor[i] == 0) {
            crypto_random_bytes(rng, cursor + i, 1);
            i--;
        }
    }
    cursor[padding] = 0;
    return 0;
}
/* localdecomp:end func_L39_004E42D8 */

/* localdecomp:start func_L39_004E43F0 */
/* rsa_unpad_type_two: Check the type 2 block of length bytes at src against width. Return zero
 * with payload in dst and out_len or 2 on format error. */
s32 rsa_unpad_type_two(u8 *dst, s32 *out_len, u8 *src, s32 length, s32 width) {
    s32 i;
    u8 *cursor;
    u8 *end;

    if (length >= width || length < 10) {
        goto err;
    }
    cursor = src;
    end = src + length;
    if (*cursor != 2) {
        goto err;
    }
    for (i = 1; i < length; i++) {
        if (cursor[i] == 0) {
            break;
        }
    }
    if (i < 9 || i == length) {
        goto err;
    }
    cursor = &src[i + 1];
    *out_len = end - cursor;
    while (cursor != end) {
        *dst++ = *cursor++;
    }
    return 0;
err:
    return 2;
}
/* localdecomp:end func_L39_004E43F0 */

/* localdecomp:start func_L39_004E44A8 */
extern char rsa_engine_fallback_name[];

typedef struct ModExpMethod {
    s32 id;
    char *name;
} ModExpMethod;

typedef struct ModExpEngine {
    ModExpMethod *method;
} ModExpEngine;

typedef struct RsaKey_004E44A8 {
    s32 reserved;
    s32 modulus[15];
    s32 count;
    s32 _p44[3];
    ModExpEngine **prime_contexts;
    ModExpEngine *public_context;
} RsaKey_004E44A8;

typedef struct RsaContext_004E44A8 {
    s32 _p0[2];
    RsaKey_004E44A8 *key;
} RsaContext_004E44A8;

/* rsa_method_query: Write the indexed method name or RSA modulus width to out for commands 0x102
 * and 0x103. Return zero or 2 for an unknown command. */
s32 rsa_method_query(RsaContext_004E44A8 *ctx, s32 cmd, s32 index, void *out) {
    RsaKey_004E44A8 *key = ctx->key;
    ModExpEngine *engine;
    char *name;

    if (cmd == 0x102) {
        if (index == 0) {
            engine = key->public_context;
        } else {
            if (key->count < index) {
                index = key->count;
            }
            if (key->prime_contexts == 0) {
                engine = 0;
            } else {
                engine = key->prime_contexts[index - 1];
            }
        }
        if (engine == 0 || engine->method == 0) {
            name = rsa_engine_fallback_name;
        } else {
            name = engine->method->name;
        }
        *(char **)out = name;
        return 0;
    }
    if (cmd == 0x103) {
        *(s32 *)out = (BN_num_bits(key->modulus) + 7) / 8;
        return 0;
    }
    return 2;
}
/* localdecomp:end func_L39_004E44A8 */

/* localdecomp:start func_L39_004E4568 */
typedef struct CryptoAttrInitView_004E4568 {
    s32 words[6];
} CryptoAttrInitView_004E4568;
extern void mp_memset(void *, s32, s32);

/* crypto_attr_init: Clear all six words of the attribute record before use. */
void crypto_attr_init(CryptoAttrInitView_004E4568 *record) {
    mp_memset(record, 0, sizeof(CryptoAttrInitView_004E4568));
}
/* localdecomp:end func_L39_004E4568 */

/* localdecomp:start func_L39_004E4578 */
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern void mp_memcpy(void *, void *, s32);

typedef struct CryptoAttr {
    s32 group;
    s32 id;
    s32 kind;
    void *data;
    s32 length;
    s32 flags;
} CryptoAttr;

/* crypto_attr_set: Set group, id and length in record. Flag 2 requests a copy of data. Return
 * zero on success or 1 on allocation failure. */
s32 crypto_attr_set(CryptoAttr *record, s32 group, s32 id, void *data, s32 length, s32 flags) {
    void *copy;

    /* Bit 1 controls ownership of the payload independently of the record. */
    if ((flags & 2) && data != 0 && length != 0) {
        copy = CRYPTO_malloc(length);
        if (copy == 0) {
            return 1;
        }
        mp_memcpy(copy, data, length);
        if (record->data != 0 && (record->flags & 2)) {
            CRYPTO_free(record->data);
        }
        record->data = copy;
        record->flags |= 2;
    } else {
        if (record->data != 0 && (record->flags & 2)) {
            CRYPTO_free(record->data);
        }
        record->data = data;
        record->flags &= ~2;
    }
    record->group = group;
    record->id = id;
    record->length = length;
    record->kind = 0;
    return 0;
}
/* localdecomp:end func_L39_004E4578 */

/* localdecomp:start func_L39_004E4688 */
typedef struct CryptoAttrsCopyView_004E4688 {
    u8 f0[4];
    int count;
    u8 capacity_bytes[4];
    void **items;
} CryptoAttrsCopyView_004E4688;
extern void *crypto_attrs_new(void);
extern void crypto_attrs_free(void *);
extern int crypto_attrs_insert(void *, void *, int);

/* crypto_attrs_copy: Copy each attribute from src to dst with flags. Allocate dst if absent and
 * return the collection or null on error. */
void *crypto_attrs_copy(void *dst, CryptoAttrsCopyView_004E4688 *src, int flags)
{
    void *result;
    int count;
    int index;
    void *entry;
    if (!dst) {
        result = crypto_attrs_new();
        if (!result)
            return 0;
    } else {
        result = dst;
    }
    index = 0;
    count = src->count;
    if (count > 0) {
        do {
            entry = src->items[index];
            if (entry) {
                if (crypto_attrs_insert(result, entry, flags))
                    goto fail;
                count = src->count;
            }
            index++;
        } while (index < count);
    }
    return result;
fail:
    crypto_attrs_free(result);
    return 0;
}
/* localdecomp:end func_L39_004E4688 */

/* localdecomp:start func_L39_004E4748 */
/* crypto_attr_free: Free owned data in record and release the record itself if its ownership bit
 * is set. */
void crypto_attr_free(CryptoAttr *record) {
    if ((record->flags & 2) && record->data != 0) {
        CRYPTO_free(record->data);
    }
    if (record->flags & 1) {
        CRYPTO_free(record);
    }
}
/* localdecomp:end func_L39_004E4748 */

/* localdecomp:start func_L39_004E47A8 */
extern void *CRYPTO_malloc(s32);
extern void mp_memset(void *, s32, s32);

/* from rac4-decomp's func_L00_005205A8 (by way of the nonmatching/levels draft) */
/* crypto_attrs_new: Return a zeroed, heap-owned attribute collection for DH or RSA parameters,
 * or null on allocation failure. */
void *crypto_attrs_new(void) {
    void *attrs = CRYPTO_malloc(0x18);
    if (attrs == 0) {
        return 0;
    }
    mp_memset(attrs, 0, 0x18);
    *(s32 *)((u8 *)attrs + 0x14) = 1;
    return attrs;
}
/* localdecomp:end func_L39_004E47A8 */

/* localdecomp:start func_L39_004E47F8 */
typedef struct CryptoAttrs {
    s32 f0;
    s32 count;
    s32 capacity;
    CryptoAttr **items;
    void *auxiliary;
    s32 flags;
} CryptoAttrs;
extern void crypto_attr_free(CryptoAttr *);

/* crypto_attrs_free: Release each attribute in collection, its backing arrays and the collection
 * itself if owned. */
void crypto_attrs_free(void *collection) {
    CryptoAttrs *attrs = collection;
    s32 i;

    for (i = 0; i < attrs->count; i++) {
        crypto_attr_free(attrs->items[i]);
    }
    if (attrs->items != 0) {
        CRYPTO_free(attrs->items);
        attrs->items = 0;
    }
    if (attrs->auxiliary != 0) {
        CRYPTO_free(attrs->auxiliary);
    }
    if (attrs->flags & 1) {
        CRYPTO_free(attrs);
    }
}
/* localdecomp:end func_L39_004E47F8 */
