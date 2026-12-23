#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004EA5A8 */
typedef struct RsaKey_004EA5A8 {
    char _p0[0x4];
    s32 attrs;
} RsaKey_004EA5A8;
typedef struct RsaModulusRecord {
    char _p0[0xC];
    u8 *data;
    s32 length;
} RsaModulusRecord;
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, void *, s32);

/* rsa_size: Return the modulus width of rsa excluding a leading sign byte, or zero if absent. */
s32 rsa_size(RsaKey_004EA5A8 *rsa) {
    s32 width = 0;
    RsaModulusRecord *modulus = 0;
    s32 cursor = 0;

    crypto_attrs_find(rsa->attrs, 0x10, 0x10, &cursor, &modulus, 0);
    if (modulus != 0) {
        width = modulus->length;
        if (modulus->data[0] == 0) {
            width--;
        }
    }
    return width;
}
/* localdecomp:end func_L39_004EA5A8 */

/* localdecomp:start func_L39_004EA610 */
typedef struct RsaKey_004EA610 {
    char _p0[0x4];
    s32 attrs;
} RsaKey_004EA610;
typedef struct KeyAttribute_004EA610 {
    char _p0[0x10];
    u32 length;
} KeyAttribute_004EA610;
extern void *rsa_get_method_ctx(void *);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, void *, s32);
extern void *CRYPTO_malloc(s32);
extern void CRYPTO_free(void *);
extern s32 crypto_method_public_decrypt(void *, s32, s32, u32, s32, s32, s32);
extern s32 mp_memcmp(void *, void *, s32);

/* rsa_verify_digest_suffix: Apply the RSA public operation to signature of sig_len bytes. Return
 * 1 if the decoded suffix matches digest of digest_len bytes, or zero. */
s32 rsa_verify_digest_suffix(s32 unused, u8 *digest, u32 digest_len, s32 signature, s32 sig_len, RsaKey_004EA610 *rsa) {
    s32 match = 0;
    u8 *decoded = 0;
    void *ctx;
    KeyAttribute_004EA610 *modulus = 0;
    s32 cursor = 0;
    u32 length;

    ctx = rsa_get_method_ctx(rsa);
    if (ctx != 0 && crypto_attrs_find(rsa->attrs, 0x10, 0x10, &cursor, &modulus, 0) == 0 && modulus != 0) {
        length = modulus->length;
        decoded = CRYPTO_malloc(length);
        if (decoded != 0 && crypto_method_public_decrypt(ctx, (s32)decoded, (s32)&length, length, signature, sig_len, 0) == 0) {
            if (digest_len != 0 && digest_len < length && mp_memcmp(digest, decoded + (length - digest_len), digest_len) == 0) {
                match = 1;
            } else {
                match = 0;
            }
        }
    }
    if (decoded != 0) {
        CRYPTO_free(decoded);
    }
    return match;
}
/* localdecomp:end func_L39_004EA610 */

/* localdecomp:start func_L39_004EA748 */
extern void *rsa_get_method_ctx(void *);
extern s32 crypto_method_query(void *, s32, s32, s32 *);
extern s32 asn1_encode_digest_info(u8 *, s32 *, s32, u8 *, void *, s32);
extern s32 method_ctrl_10(void *, s32, s32, s32, s32, s32, s32);
extern u8 rsa_md5_digest_label[];
extern u8 rsa_sha_digest_label[];
extern u8 rsa_sha1_digest_label[];
extern u8 rsa_md2_digest_label[];
extern u8 rsa_ripemd160_digest_label[];

/* rsa_sign_digest_info: Encode len bytes of digest data with the name for type and sign with rsa
 * into buf and out_len. Return the method width or -1. */
s32 rsa_sign_digest_info(s32 type, void *data, s32 len, u8 *buf, s32 out_len, void *rsa) {
    s32 result = -1;
    void *method;
    u8 *algorithm;
    s32 capacity;
    s32 encoded_len;

    method = rsa_get_method_ctx(rsa);
    if (method != 0 && crypto_method_query(method, 0x103, 0, &capacity) == 0) {
        switch (type) {
        case 4:
            algorithm = rsa_md5_digest_label;
            break;
        case 0x29:
            algorithm = rsa_sha_digest_label;
            break;
        case 0x40:
            algorithm = rsa_sha1_digest_label;
            break;
        case 3:
            algorithm = rsa_md2_digest_label;
            break;
        case 0x75:
            algorithm = rsa_ripemd160_digest_label;
            break;
        default:
            goto end;
        }
        asn1_encode_digest_info(buf, &encoded_len, 10000, algorithm, data, len);
        if (method_ctrl_10(method, (s32)buf, out_len, capacity, (s32)buf, encoded_len, 0) == 0) {
            result = capacity;
        }
    }
end:
    return result;
}
/* localdecomp:end func_L39_004EA748 */

/* localdecomp:start func_L39_004EA8A0 */
extern void *rsa_get_method_ctx(void *);
extern s32 crypto_method_public_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* rsa_public_encrypt: Encrypt length bytes of input into out with rsa and padding. Return the
 * output length or zero on error. */
s32 rsa_public_encrypt(s32 length, s32 input, s32 out, void *rsa, s32 padding) {
    s32 flags = 0x800;
    s32 written = 0;
    void *ctx;
    s32 out_len[1];

    /* Only padding mode 2 passes flag 0x800 to the method. */
    if (padding != 2) {
        flags = 0;
    }
    ctx = rsa_get_method_ctx(rsa);
    if (ctx != 0) {
        if (crypto_method_public_encrypt(ctx, out, (s32)out_len, 0xFFFFFFFF, input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA8A0 */

/* localdecomp:start func_L39_004EA938 */
extern void *rsa_get_method_ctx(void *);
extern s32 crypto_method_private_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* rsa_private_encrypt: Apply the private operation of rsa with padding to length bytes of input
 * and write the result to out. Return bytes written or zero on error. */
s32 rsa_private_encrypt(s32 length, u8 *input, u8 *out, s32 *rsa, s32 padding) {
    s32 out_len[2];
    s32 flags;
    void *ctx;
    s32 written;

    flags = 0x800;
    if (padding != 2) {
        flags = 0;
    }
    written = 0;
    ctx = rsa_get_method_ctx(rsa);
    if (ctx != 0) {
        if (crypto_method_private_encrypt(ctx, (s32)out, (s32)out_len, 0xFFFFFFFF, (s32)input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA938 */

/* localdecomp:start func_L39_004EA9D0 */
extern void *rsa_get_method_ctx(void *);
extern s32 crypto_method_public_decrypt(void *, s32, s32, u32, s32, s32, s32);

/* rsa_public_decrypt: Apply the public operation of rsa with padding to length bytes of input.
 * Return bytes written to out or zero on error. */
s32 rsa_public_decrypt(s32 length, s32 input, s32 out, void *rsa, s32 padding) {
    s32 flags = 0x800;
    s32 written = 0;
    void *ctx;
    s32 out_len[1];

    if (padding != 2) {
        flags = 0;
    }
    ctx = rsa_get_method_ctx(rsa);
    if (ctx != 0) {
        if (crypto_method_public_decrypt(ctx, out, (s32)out_len, 0xFFFFFFFF, input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA9D0 */

/* localdecomp:start func_L39_004EAA68 */
typedef struct RsaDecodeHandle {
    char _p0[0x4];
    void *attrs;
} RsaDecodeHandle;
extern void *rsa_new(void);
extern void rsa_free(void *);
extern s32 call_with_default_method(void *, s32, s32, s32 *);
extern s32 items_data_compact(void *, s32);

/* d2i_rsa_private_key: Decode length bytes at cursor into the RSA attribute store. Reuse out if
 * present and return the key or null on error. */
RsaDecodeHandle *d2i_rsa_private_key(RsaDecodeHandle **out, s32 *cursor, s32 length) {
    RsaDecodeHandle *rsa = 0;
    s32 consumed[1];

    if (out != 0) {
        rsa = *out;
    }
    if (rsa == 0) {
        rsa = rsa_new();
    }
    if (rsa != 0) {
        if (call_with_default_method(rsa->attrs, *cursor, length, consumed) != 0 || items_data_compact(rsa->attrs, 0) != 0) {
            if (out == 0 || *out != rsa) {
                rsa_free(rsa);
            }
            rsa = 0;
        }
        if (rsa != 0 && out != 0) {
            *out = rsa;
        }
    }
    return rsa;
}
/* localdecomp:end func_L39_004EAA68 */
