#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004DB660 */
extern void ssl_clear_cert_methods(void);
extern s32 ssl_set_cert_option(s32, s32);
extern void ssl_set_cert_method(s32, void *);
extern void X509_new(void);
extern void X509_free(void);
extern void func_L39_004F20E0(void);
extern char D_L39_004F2178[];
extern char D_L39_004F4460[];
extern char d2i_x509_decoder[];
extern char D_L39_004F47F8[];
extern char D_L39_004F1938[];
extern void x509_subject_name_cmp(void);
extern void x509_get_issuer_name(void);
extern void x509_subject_name(void);
extern void x509_get_pubkey(void);
extern char D_L39_004DB298[];
extern char D_L39_004DB408[];
extern char D_L39_004DB470[];
extern void X509_NAME_new(void);
extern void X509_NAME_free(void);
extern char D_L39_004F2148[];
extern void X509_NAME_hash(void);
extern void x509_name_cmp(void);
extern void d2i_X509_NAME(void);
extern void i2d_X509_NAME(void);
extern char D_L39_004DB4D8[];
extern char D_L39_004F2AD0[];
extern char D_L39_004F2AE8[];
extern char D_L39_004DB558[];
extern void X509_STORE_get_by_subject(void);
extern char D_L39_004DB300[];
extern char D_L39_004DB330[];
extern char D_L39_004F1F50[];
extern void pem_read_bio_x509(void);
extern void d2i_X509_bio(void);
extern char D_L39_004F19E8[];
extern char D_L39_004F1AD0[];
extern char D_L39_004F2240[];
extern char D_L39_004F21B0[];
extern char D_L39_004DB5C0[];
extern char D_L39_004F1DB8[];
extern void X509_STORE_CTX_init(void);
extern char D_L39_004F1E88[];
extern void X509_STORE_CTX_cleanup(void);
extern char D_L39_004F1CE0[];
extern char D_L39_004F1D30[];
extern void X509_STORE_CTX_set_ex_data(void);
extern char D_L39_004F1D98[];
extern char D_L39_004F1F30[];
extern char D_L39_004F1F38[];
extern char D_L39_004F1F40[];
extern char D_L39_004F1F48[];
extern char D_L39_004DCD20[];
extern char D_L39_004CC058[];
extern char D_L39_004CC0A8[];
extern char D_L39_004DB5D0[];
extern char D_L39_004CC078[];
extern char D_L39_004F18F8[];

/* ssl_register_x509_methods: Enable certificate support and install the numbered X.509 and key
 * callbacks. Return 1. */
s32 ssl_register_x509_methods(void) {
    ssl_clear_cert_methods();
    ssl_set_cert_option(0, 1);
    ssl_set_cert_option(1, 1);
    ssl_set_cert_method(0x1, X509_new);
    ssl_set_cert_method(0x2, X509_free);
    ssl_set_cert_method(0x3, func_L39_004F20E0);
    ssl_set_cert_method(0x4, D_L39_004F2178);
    ssl_set_cert_method(0x5, D_L39_004F4460);
    ssl_set_cert_method(0x6, d2i_x509_decoder);
    ssl_set_cert_method(0x7, D_L39_004F47F8);
    ssl_set_cert_method(0x8, D_L39_004F1938);
    ssl_set_cert_method(0x9, x509_subject_name_cmp);
    ssl_set_cert_method(0xA, x509_get_issuer_name);
    ssl_set_cert_method(0xB, x509_subject_name);
    ssl_set_cert_method(0xC, x509_get_pubkey);
    ssl_set_cert_method(0xD, D_L39_004DB298);
    ssl_set_cert_method(0xE, D_L39_004DB408);
    ssl_set_cert_method(0xF, D_L39_004DB470);
    ssl_set_cert_method(0x10, X509_NAME_new);
    ssl_set_cert_method(0x11, X509_NAME_free);
    ssl_set_cert_method(0x12, D_L39_004F2148);
    ssl_set_cert_method(0x13, X509_NAME_hash);
    ssl_set_cert_method(0x15, x509_name_cmp);
    ssl_set_cert_method(0x16, d2i_X509_NAME);
    ssl_set_cert_method(0x1F, i2d_X509_NAME);
    ssl_set_cert_method(0x17, D_L39_004DB4D8);
    ssl_set_cert_method(0x18, D_L39_004F2AD0);
    ssl_set_cert_method(0x19, D_L39_004F2AE8);
    ssl_set_cert_method(0x1A, D_L39_004DB558);
    ssl_set_cert_method(0x1B, X509_STORE_get_by_subject);
    ssl_set_cert_method(0x1D, D_L39_004DB300);
    ssl_set_cert_method(0x1E, D_L39_004DB330);
    ssl_set_cert_method(0x20, D_L39_004F1F50);
    ssl_set_cert_method(0x21, pem_read_bio_x509);
    ssl_set_cert_method(0x22, d2i_X509_bio);
    ssl_set_cert_method(0x23, D_L39_004F19E8);
    ssl_set_cert_method(0x24, D_L39_004F1AD0);
    ssl_set_cert_method(0x25, D_L39_004F2240);
    ssl_set_cert_method(0x26, D_L39_004F21B0);
    ssl_set_cert_method(0x27, D_L39_004DB5C0);
    ssl_set_cert_method(0x28, D_L39_004F1DB8);
    ssl_set_cert_method(0x29, X509_STORE_CTX_init);
    ssl_set_cert_method(0x2A, D_L39_004F1E88);
    ssl_set_cert_method(0x2B, X509_STORE_CTX_cleanup);
    ssl_set_cert_method(0x2C, D_L39_004F1CE0);
    ssl_set_cert_method(0x2D, D_L39_004F1D30);
    ssl_set_cert_method(0x2E, X509_STORE_CTX_set_ex_data);
    ssl_set_cert_method(0x2F, D_L39_004F1D98);
    ssl_set_cert_method(0x30, D_L39_004F1F30);
    ssl_set_cert_method(0x31, D_L39_004F1F38);
    ssl_set_cert_method(0x32, D_L39_004F1F40);
    ssl_set_cert_method(0x3B, D_L39_004F1F48);
    ssl_set_cert_method(0x33, D_L39_004DCD20);
    ssl_set_cert_method(0x34, D_L39_004CC058);
    ssl_set_cert_method(0x35, D_L39_004CC0A8);
    ssl_set_cert_method(0x36, D_L39_004DB5D0);
    ssl_set_cert_method(0x37, D_L39_004CC078);
    ssl_set_cert_method(0x38, D_L39_004F18F8);
    return 1;
}
/* localdecomp:end func_L39_004DB660 */

/* localdecomp:start func_L39_004DBA08 */
extern char crypto_library_globals[];

/* crypto_get_globals: Return the common library state used for error tables and extension
 * indices. */
void *crypto_get_globals(void) {
    return crypto_library_globals;
}
/* localdecomp:end func_L39_004DBA08 */

/* localdecomp:start func_L39_004DBA18 */
typedef struct {
    s32 method;
    void *digest;
} CryptoDigestContext;
typedef struct {
    char _p0[0x14];
    s32 mode;
    char _p18[0x4];
    CryptoDigestContext *ctx;
} CryptoDigestOperation;
typedef struct {
    u32 len;
    u8 *data;
} CryptoKeyBytes;
extern s32 evp_digest_init(void *, s32);
extern s32 HMAC_Init(void *, u8 *, s32, s32);

/* crypto_digest_begin: Start a digest or HMAC with the optional key. Return zero on success or a
 * library error for setup or key length. */
s32 crypto_digest_begin(CryptoDigestOperation *operation, CryptoKeyBytes *key) {
    s32 status = 0;
    u8 *key_data;
    u32 key_len;

    if (!evp_digest_init(operation->ctx->digest, operation->ctx->method)) {
        status = 0x2711;
    } else if (operation->mode == 3) {
        key_data = 0;
        key_len = 0;
        /* Mode 3 is HMAC. The key must fit in a 64-byte block. */
        if (key != 0) {
            key_len = key->len;
            if (key_len > 0x40) {
                status = 0x2726;
                goto out;
            }
            key_data = key->data;
        }
        status = 0;
        if (!HMAC_Init(operation->ctx, key_data, key_len, operation->ctx->method)) {
            status = 0x2711;
        }
    }
out:
    return status;
}
/* localdecomp:end func_L39_004DBA18 */

/* localdecomp:start func_L39_004DBAC0 */
typedef struct {
    s32 pad0[5];
    s32 mode;
    s32 pad18;
    void **ctx;
} CryptoDigestAppendView_004DBAC0;

extern void HMAC_Update(void *, void *, s32);
extern void evp_digest_update(void *, void *, u32);

/* crypto_digest_append: Feed length bytes of data to the selected digest or HMAC and return
 * zero. */
s32 crypto_digest_append(CryptoDigestAppendView_004DBAC0 *operation, void *data, s32 length) {
    if (operation->mode == 3) {
        HMAC_Update(operation->ctx, data, length);
    } else {
        evp_digest_update(operation->ctx[1], data, length);
    }
    return 0;
}
/* localdecomp:end func_L39_004DBAC0 */

/* localdecomp:start func_L39_004DBB00 */
typedef struct {
    u8 pad[4];
    void *digest;
} DigestContext_004DBB00;

typedef struct {
    u8 pad[0x14];
    s32 mode;
    u8 pad2[4];
    DigestContext_004DBB00 *ctx;
} DigestOperation_004DBB00;

extern s32 HMAC_Final(void *, void *, s32 *);
extern void evp_digest_final(void *, void *, s32 *);

/* crypto_digest_finish: Write the digest and its length. Return zero on success or a library
 * error if HMAC finalization fails. */
s32 crypto_digest_finish(DigestOperation_004DBB00 *operation, void *digest, s32 *length) {
    s32 status = 0;
    if (operation->mode == 3) {
        if (HMAC_Final(operation->ctx, digest, length) == 0) {
            status = 0x2711;
        }
    } else {
        evp_digest_final(operation->ctx->digest, digest, length);
    }
    return status;
}
/* localdecomp:end func_L39_004DBB00 */

/* localdecomp:start func_L39_004DBB50 */
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern void *dh_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* crypto_dh_begin: Bind the random generator and DH method to params. Return zero or an error
 * for missing parameters or context. */
s32 crypto_dh_begin(void *operation, s32 params) {
    s32 status = 0;

    if (params == 0) {
        status = 0x2721;
    } else if (*(void **)((char *)operation + 0x1C) == 0) {
        status = 0x2722;
    } else {
        crypto_attrs_set(params, 1, 2, 0, crypto_get_random_method(), 0, 0);
        crypto_method_init(*(void **)((char *)operation + 0x1C), (s32)dh_builtin_method(), params, 0, 0);
    }
    return status;
}
/* localdecomp:end func_L39_004DBB50 */

/* localdecomp:start func_L39_004DBBF8 */
extern s32 crypto_method_generate_key(void *, s32);
extern s32 crypto_method_query(void *, s32, s32, s32);
extern s32 crypto_method_export_public(void *, u8 *, u32 *, u32, s32);

/* crypto_dh_public_value: Generate the public value in out and report its full width in length.
 * Return zero or the library error. */
s32 crypto_dh_public_value(void *operation, u8 *out, u32 *length) {
    u32 width;
    s32 status;
    s32 dst;
    s32 src;
    s32 padding;

    if (*(void **)((char *)operation + 0x1C) == 0) {
        status = 0x2722;
    } else {
        status = crypto_method_generate_key(*(void **)((char *)operation + 0x1C), 0);
        if (status == 0) {
            status = crypto_method_query(*(void **)((char *)operation + 0x1C), 0x103, 0, (s32)&width);
            if (status == 0) {
                status = crypto_method_export_public(*(void **)((char *)operation + 0x1C), out, length, width, 0);
                if (status == 0) {
                    if (*length < width) {
                        padding = width - *length;
                        src = *length - 1;
                        for (dst = width - 1; dst >= padding; dst--, src--) {
                            out[dst] = out[src];
                        }
                        for (; dst >= 0; dst--) {
                            out[dst] = 0;
                        }
                        *length = width;
                    } else if (width < *length) {
                        status = 0x2711;
                    }
                }
            }
        }
    }
    return status;
}
/* localdecomp:end func_L39_004DBBF8 */

/* localdecomp:start func_L39_004DBD20 */
typedef struct {
    u8 pad[0x1C];
    void *ctx;
} CryptoDhOperation;
extern s32 crypto_method_query(void *, s32, s32, s32);
extern s32 crypto_method_agree(void *, u8 *, u32 *, u32, s32, u32, s32);

/* crypto_dh_agree: Write the shared value and out_len for a full-width peer value. Return zero
 * on success or a library error. */
s32 crypto_dh_agree(CryptoDhOperation *operation, s32 peer, u32 peer_len, u8 *out, u32 *out_len) {
    u32 width;
    s32 status;
    s32 dst, src, padding;

    if (operation->ctx == 0) {
        status = 0x2722;
    } else {
        status = crypto_method_query(operation->ctx, 0x103, 0, (s32)&width);
        if (status == 0) {
            if (width != peer_len) {
                status = 0x2711;
            } else {
                status = crypto_method_agree(operation->ctx, out, out_len, peer_len, peer, peer_len, 0);
                if (status != 0) {
                    status = 0x2711;
                } else if (*out_len < width) {
                    padding = peer_len - *out_len;
                    src = *out_len - 1;
                    for (dst = peer_len - 1; dst >= padding; dst--, src--) {
                        out[dst] = out[src];
                    }
                    for (; dst >= 0; dst--) {
                        out[dst] = 0;
                    }
                    *out_len = peer_len;
                } else if (width < *out_len) {
                    status = 0x2711;
                }
            }
        }
    }
    return status;
}
/* localdecomp:end func_L39_004DBD20 */

/* localdecomp:start func_L39_004DBE60 */
/* crypto_null_dh_begin: Stub for a method without initialization. Return zero. */
s32 crypto_null_dh_begin(void) {
    return 0;
}
/* localdecomp:end func_L39_004DBE60 */

/* localdecomp:start func_L39_004DBE68 */
extern void *mp_memset(void *, s32, s32);

/* crypto_null_dh_public: Fill out with 128 zero bytes and set length. Return zero or a buffer
 * error. */
s32 crypto_null_dh_public(void *unused, void *out, s32 *length) {
    if (mp_memset(out, 0, 0x80) == 0) {
        return 0x2711;
    }
    *length = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004DBE68 */

/* localdecomp:start func_L39_004DBEB0 */
extern void *mp_memset(void *, s32, s32);

/* crypto_null_dh_agree: Ignore the input and supply 256 zero bytes in out with length. Return
 * zero or a buffer error. */
s32 crypto_null_dh_agree(void *unused, void *input, void *input_len, void *out, s32 *length) {
    if (mp_memset(out, 0, 0x100) == 0) {
        return 0x2711;
    }
    *length = 0x100;
    return 0;
}
/* localdecomp:end func_L39_004DBEB0 */

/* localdecomp:start func_L39_004DBEF8 */
extern s32 EVP_EncryptInit(void *, s32, s32, s32);

typedef struct {
    s32 pad[32];
    s32 key_len;
} CryptoEncryptBeginView_004DBEF8;

/* crypto_encrypt_begin: Start encryption using the key and IV records. Return zero on success or
 * an error for mismatched length or initialization failure. */
s32 crypto_encrypt_begin(void *operation, s32 *key, s32 *iv) {
    s32 key_data = 0;
    if (key != 0) {
        key_data = key[1];
        if (key_data != 0 && key[0] != (*(CryptoEncryptBeginView_004DBEF8 **)((char *)operation + 0x1C))->key_len) {
            return 0x2727;
        }
    }
    if (EVP_EncryptInit(*(void **)((char *)operation + 0x1C), 0, key_data, iv[1]) != 0) {
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DBEF8 */

/* localdecomp:start func_L39_004DBF58 */
void evp_cipher_update(void *, s32, s32, s32, s32);

/* crypto_encrypt_update: Encrypt complete blocks from length input bytes, set out_len and return
 * zero. */
s32 crypto_encrypt_update(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    evp_cipher_update(*(void **)((u8 *)operation + 0x1C), out, out_len, input, length);
    return 0;
}
/* localdecomp:end func_L39_004DBF58 */

/* localdecomp:start func_L39_004DBF90 */
extern s32 EVP_DecryptInit(void *, s32, s32, s32);

typedef struct {
    s32 pad[32];
    s32 key_len;
} CryptoDecryptBeginView_004DBF90;

/* crypto_decrypt_begin: Start decryption using the key and IV records. Return zero on success or
 * an error for mismatched length or initialization failure. */
s32 crypto_decrypt_begin(void *operation, s32 *key, s32 *iv) {
    s32 key_data = 0;
    if (key != 0) {
        key_data = key[1];
        if (key_data != 0 && key[0] != (*(CryptoDecryptBeginView_004DBF90 **)((char *)operation + 0x1C))->key_len) {
            return 0x2727;
        }
    }
    if (EVP_DecryptInit(*(void **)((char *)operation + 0x1C), 0, key_data, iv[1]) != 0) {
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DBF90 */

/* localdecomp:start func_L39_004DBFF0 */
void evp_cipher_update(void *, s32, s32, s32, s32);

/* crypto_decrypt_update: Decrypt complete blocks from length input bytes, set out_len and return
 * zero. */
s32 crypto_decrypt_update(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    evp_cipher_update(*(void **)((u8 *)operation + 0x1C), out, out_len, input, length);
    return 0;
}
/* localdecomp:end func_L39_004DBFF0 */

/* localdecomp:start func_L39_004DC028 */
/* crypto_null_encrypt_begin: Return success without preparing any cipher state. */
s32 crypto_null_encrypt_begin(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC028 */

/* localdecomp:start func_L39_004DC030 */
extern void *mp_memcpy(void *, void *, s32);

/* crypto_null_encrypt_update: Copy len bytes from src to dst unchanged and set out_len. Return
 * zero or a buffer error. */
s32 crypto_null_encrypt_update(void *unused, void *src, s32 len, void *dst, s32 *out_len) {
    if (mp_memcpy(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DC030 */

/* localdecomp:start func_L39_004DC078 */
/* crypto_null_decrypt_begin: Return success without preparing any decryption state. */
s32 crypto_null_decrypt_begin(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC078 */

/* localdecomp:start func_L39_004DC080 */
extern void *mp_memcpy(void *, void *, s32);

/* crypto_null_decrypt_update: Copy len bytes from src to dst unchanged and set out_len. Return
 * zero or a buffer error. */
s32 crypto_null_decrypt_update(void *unused, void *src, s32 len, void *dst, s32 *out_len) {
    if (mp_memcpy(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DC080 */

/* localdecomp:start func_L39_004DC0C8 */
/* crypto_zero_result_begin: Return zero for the initializer paired with the fixed-size zero
 * outputs. */
s32 crypto_zero_result_begin(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC0C8 */

/* localdecomp:start func_L39_004DC0D0 */
extern void *mp_memset(void *, s32, s32);

/* crypto_zero_result_128: Write 128 zero bytes to buf and set length. Return zero or a buffer
 * error. */
s32 crypto_zero_result_128(void *unused, void *buf, s32 *length) {
    if (mp_memset(buf, 0, 0x80) == 0) {
        return 0x2711;
    }
    *length = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004DC0D0 */

/* localdecomp:start func_L39_004DC118 */
extern void *mp_memset(void *, s32, s32);

/* crypto_zero_result_256: Ignore the input and write 256 zero bytes to buf with length. Return
 * zero or a buffer error. */
s32 crypto_zero_result_256(void *unused, void *input, void *input_len, void *buf, s32 *length) {
    if (mp_memset(buf, 0, 0x100) == 0) {
        return 0x2711;
    }
    *length = 0x100;
    return 0;
}
/* localdecomp:end func_L39_004DC118 */

/* localdecomp:start func_L39_004DC160 */
s32 crypto_get_random_method(void);
void crypto_random_mix(s32, s32, s32);

/* crypto_random_seed: Pass the length and bytes in seed to the shared random generator and
 * return zero. */
s32 crypto_random_seed(void *unused, s32 *seed) {
    crypto_random_mix(crypto_get_random_method(), seed[1], seed[0]);
    return 0;
}
/* localdecomp:end func_L39_004DC160 */

/* localdecomp:start func_L39_004DC198 */
extern s32 crypto_random_bytes(s32, s32, s32);

/* crypto_random_fill: Request length bytes in out from the shared generator. Store its result
 * separately and return zero. */
s32 crypto_random_fill(void *unused, s32 length, s32 out, s32 *result) {
    *result = crypto_random_bytes(crypto_get_random_method(), out, length);
    return 0;
}
/* localdecomp:end func_L39_004DC198 */

/* localdecomp:start func_L39_004DC1F0 */
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, s32 **, s32);
extern s32 rsa_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* crypto_rsa_public_encrypt_init: Prepare the RSA public encrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 crypto_rsa_public_encrypt_init(void *operation, s32 params) {
    s32 kind;
    s32 *info;
    s32 status;

    kind = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, crypto_get_random_method(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), rsa_builtin_method(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC1F0 */

/* localdecomp:start func_L39_004DC2D0 */
extern s32 crypto_method_public_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_public_encrypt: Pass length bytes of input to RSA mode 3 for public encrypt. Return
 * method status with the result in out and out_len. */
s32 crypto_rsa_public_encrypt(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return crypto_method_public_encrypt(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC2D0 */

/* localdecomp:start func_L39_004DC310 */
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, s32 **, s32);
extern s32 rsa_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* crypto_rsa_public_decrypt_init: Prepare the RSA public decrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 crypto_rsa_public_decrypt_init(void *operation, s32 params) {
    s32 kind;
    s32 *info;
    s32 status;

    kind = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, crypto_get_random_method(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), rsa_builtin_method(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC310 */

/* localdecomp:start func_L39_004DC3F0 */
extern s32 crypto_method_public_decrypt(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_public_decrypt: Pass length bytes of input to RSA mode 4 for public decrypt. Return
 * method status with the result in out and out_len. */
s32 crypto_rsa_public_decrypt(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return crypto_method_public_decrypt(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC3F0 */

/* localdecomp:start func_L39_004DC430 */
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, s32 **, s32);
extern s32 rsa_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* crypto_rsa_private_encrypt_init: Prepare the RSA private encrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 crypto_rsa_private_encrypt_init(void *operation, s32 params) {
    s32 kind;
    s32 *info;
    s32 status;

    kind = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, crypto_get_random_method(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), rsa_builtin_method(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC430 */

/* localdecomp:start func_L39_004DC510 */
extern s32 crypto_method_private_encrypt(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_private_encrypt: Pass length bytes of input to RSA mode 1 for private encrypt.
 * Return method status with the result in out and out_len. */
s32 crypto_rsa_private_encrypt(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return crypto_method_private_encrypt(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC510 */

/* localdecomp:start func_L39_004DC550 */
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 crypto_attrs_find(s32, s32, s32, s32 *, s32 **, s32);
extern s32 rsa_builtin_method(void);
extern s32 crypto_method_init(void *, s32, s32, s32, s32);

/* crypto_rsa_private_decrypt_init: Prepare the RSA private decrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 crypto_rsa_private_decrypt_init(void *operation, s32 params) {
    s32 kind;
    s32 *info;
    s32 status;

    kind = 0;
    if (params == 0) {
        return 0x2721;
    }
    if (*(void **)((char *)operation + 0x1C) == 0) {
        return 0x2722;
    }
    status = crypto_attrs_set(params, 1, 2, 0, crypto_get_random_method(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return crypto_method_init(*(void **)((char *)operation + 0x1C), rsa_builtin_method(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC550 */

/* localdecomp:start func_L39_004DC630 */
extern s32 crypto_method_private_decrypt(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_private_decrypt: Pass length bytes of input to RSA mode 2 for private decrypt.
 * Return method status with the result in out and out_len. */
s32 crypto_rsa_private_decrypt(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return crypto_method_private_decrypt(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC630 */

/* localdecomp:start func_L39_004DC670 */
extern s32 crypto_create_cipher(void *);

typedef struct {
    s32 pad0[2];
    s32 key_len;
    s32 iv_len;
} CipherMethod_004DC670;

typedef struct {
    CipherMethod_004DC670 *method;
    s32 pad4[31];
    s32 key_override;
} CipherContext_004DC670;

/* crypto_create_triple_des: Allocate cipher state for operation, set a 24-byte key and an 8-byte
 * IV and return setup status. */
s32 crypto_create_triple_des(void *operation) {
    s32 status = crypto_create_cipher(operation);
    if (status == 0) {
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->method->key_len = 0x18;
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->key_override = 0x18;
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->method->iv_len = 8;
    }
    return status;
}
/* localdecomp:end func_L39_004DC670 */

/* localdecomp:start func_L39_004DC6C8 */
extern void evp_cipher_ctx_free(void *);
extern void *evp_cipher_ctx_new(void);
extern s32 evp_cipher_ctx_reset(void *);

typedef struct {
    char _p0[0x20];
    void *(*get_cipher)(void);
} CryptoCipherMethods;

typedef struct {
    char _p0[0x4];
    CryptoCipherMethods *methods;
    char _p8[0x1C - 0x8];
    void **ctx;
} CryptoCipherOperation;

/* crypto_create_cipher: Replace the cipher context of operation and bind its method. Return zero
 * or an allocation or setup error. */
s32 crypto_create_cipher(void *operation) {
    CryptoCipherOperation *owner = (CryptoCipherOperation *)operation;
    void *method;

    if (owner->ctx != 0) {
        evp_cipher_ctx_free(owner->ctx);
        owner->ctx = 0;
    }
    owner->ctx = evp_cipher_ctx_new();
    if (owner->ctx == 0) {
        return 0x2715;
    }
    method = owner->methods->get_cipher();
    *owner->ctx = method;
    if (method == 0) {
        return 0x2711;
    }
    if (evp_cipher_ctx_reset(owner->ctx) == 0) {
        return 0x2711;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC6C8 */

/* localdecomp:start func_L39_004DC750 */
extern void evp_cipher_ctx_free(void *);

/* crypto_release_cipher: Free the cipher context held by operation and clear its slot. Return
 * zero. */
s32 crypto_release_cipher(void *operation) {
    void **slot = (void **)((char *)operation + 0x1C);
    if (*slot != 0) {
        evp_cipher_ctx_free(*slot);
        *slot = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC750 */

/* localdecomp:start func_L39_004DC790 */
typedef struct {
    s32 low;
    s32 high;
} EvpEffectiveBits;
typedef struct {
    s32 _p0;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
} EvpCipherSizes;
typedef struct {
    EvpCipherSizes *method;
    char _p4[0x80 - 0x4];
    s32 key_override;
    char _p84[0x4];
    EvpEffectiveBits effective_bits;
} EvpCipherCtxSizes;
typedef struct {
    char _p0[0x1C];
    EvpCipherCtxSizes *ctx;
} CipherOperation_004DC790;

/* crypto_get_cipher_attribute: Write the selected key, IV or block size or effective bit count
 * to out. Return zero or an unknown attribute error. */
s32 crypto_get_cipher_attribute(CipherOperation_004DC790 *operation, s32 which, void *out) {
    s32 status = 0;

    if (which == 1) {
        *(s32 *)out = operation->ctx->method->key_len;
    } else if (which == 5) {
        *(s32 *)out = operation->ctx->key_override;
    } else if (which == 6) {
        *(s32 *)out = operation->ctx->method->iv_len;
    } else if (which == 10) {
        *(s32 *)out = operation->ctx->method->block_size;
    } else if (which == 8) {
        *(EvpEffectiveBits *)out = operation->ctx->effective_bits;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DC790 */

/* localdecomp:start func_L39_004DC838 */
typedef struct {
    u8 b[8];
} CryptoSetCipherAttributeView_004DC838;

/* crypto_set_cipher_attribute: Set the key, IV or block size or effective bit count from value.
 * Return zero or an unknown attribute error. */
s32 crypto_set_cipher_attribute(void *operation, s32 which, s32 *value) {
    s32 status = 0;
    if (which == 1) {
        (**(s32 ***)((char *)operation + 0x1C))[2] = *value;
    } else if (which == 5) {
        *(s32 *)(*(char **)((char *)operation + 0x1C) + 0x80) = *value;
    } else if (which == 6) {
        (**(s32 ***)((char *)operation + 0x1C))[3] = *value;
    } else if (which == 10) {
        (**(s32 ***)((char *)operation + 0x1C))[1] = *value;
    } else if (which == 8) {
        *(CryptoSetCipherAttributeView_004DC838 *)(*(char **)((char *)operation + 0x1C) + 0x88) = *(CryptoSetCipherAttributeView_004DC838 *)value;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DC838 */

/* localdecomp:start func_L39_004DC8E0 */
extern s32 crypto_create_cipher(void *);

typedef struct {
    s32 pad0[2];
    s32 key_len;
    s32 iv_len;
} CipherMethod_004DC8E0;

typedef struct {
    CipherMethod_004DC8E0 *method;
    s32 pad4[31];
    s32 key_override;
} CipherContext_004DC8E0;

/* crypto_create_des: Allocate cipher state for operation with 8-byte key and IV lengths and
 * return setup status. */
s32 crypto_create_des(void *operation) {
    s32 status = crypto_create_cipher(operation);
    if (status == 0) {
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->method->key_len = 8;
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->key_override = 8;
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->method->iv_len = 8;
    }
    return status;
}
/* localdecomp:end func_L39_004DC8E0 */

/* localdecomp:start func_L39_004DC938 */
extern void *hmac_ctx_new(void);
extern void hmac_ctx_free(void *);

typedef struct {
    s32 pad[8];
    s32 (*get_digest)(void);
} CryptoDigestMethods;

typedef struct {
    s32 pad0;
    CryptoDigestMethods *methods;
    s32 pad8[5];
    s32 *ctx;
} DigestOperation_004DC938;

/* crypto_create_digest: Replace the digest context of operation and select its method. Return
 * zero or an allocation or method error. */
s32 crypto_create_digest(void *operation) {
    DigestOperation_004DC938 *owner = (DigestOperation_004DC938 *)operation;
    s32 status;
    s32 method;
    if (owner->ctx != 0) {
        hmac_ctx_free(owner->ctx);
        owner->ctx = 0;
    }
    owner->ctx = hmac_ctx_new();
    if (owner->ctx == 0) {
        status = 0x2715;
    } else {
        method = owner->methods->get_digest();
        *owner->ctx = method;
        status = 0x2711;
        if (method != 0) {
            status = 0;
        }
    }
    return status;
}
/* localdecomp:end func_L39_004DC938 */

/* localdecomp:start func_L39_004DC9B0 */
typedef struct {
    u8 pad[0x1C];
    s32 *ctx;
} CryptoReleaseDigestView_004DC9B0;

extern void hmac_ctx_free(void *);

/* crypto_release_digest: Clear the method and release the digest context of operation. Return
 * zero. */
s32 crypto_release_digest(CryptoReleaseDigestView_004DC9B0 *operation) {
    if (operation->ctx != 0) {
        if (*operation->ctx != 0) {
            *operation->ctx = 0;
        }
        hmac_ctx_free(operation->ctx);
        operation->ctx = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC9B0 */

/* localdecomp:start func_L39_004DC9F8 */
/* crypto_get_digest_attribute: Write the selected context value or digest size to out. Return
 * zero or an unknown attribute error. */
s32 crypto_get_digest_attribute(s32 *operation, s32 which, s32 *out) {
    s32 status = 0;
    if (which == 1) {
        *out = ((s32 *)operation[7])[5];
    } else if (which == 11) {
        *out = ((s32 *)((s32 **)operation[7])[0])[2];
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DC9F8 */

/* localdecomp:start func_L39_004DCA38 */
/* crypto_set_digest_attribute: Set the selected context value or digest size from value. Return
 * zero or an unknown attribute error. */
s32 crypto_set_digest_attribute(s32 *operation, s32 which, s32 *value) {
    s32 status = 0;
    if (which == 1) {
        ((s32 *)operation[7])[5] = *value;
    } else if (which == 11) {
        ((s32 *)((s32 **)operation[7])[0])[2] = *value;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCA38 */

/* localdecomp:start func_L39_004DCA78 */
extern void *crypto_method_ctx_new(void);

/* crypto_create_key_operation: Allocate the public key context for operation. Return zero or the
 * allocation error. */
s32 crypto_create_key_operation(void *operation) {
    void *ctx = crypto_method_ctx_new();
    *(void **)((char *)operation + 0x1C) = ctx;
    if (ctx == 0) {
        return 0x2715;
    }
    return 0;
}
/* localdecomp:end func_L39_004DCA78 */

/* localdecomp:start func_L39_004DCAB0 */
extern void crypto_method_ctx_free(void *);

/* crypto_release_key_operation: Release the public key context of operation if allocated and
 * return zero. */
s32 crypto_release_key_operation(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        crypto_method_ctx_free(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCAB0 */

/* localdecomp:start func_L39_004DCAE0 */
typedef struct CryptoKeyOperation {
    char _p0[0x1C];
    void *ctx;
} CryptoKeyOperation;
extern s32 crypto_method_query(void *, s32, s32, s32);

/* crypto_get_key_size: Query the method size into out for attribute 1. Return its status or an
 * unknown attribute error. */
s32 crypto_get_key_size(CryptoKeyOperation *operation, s32 which, s32 out) {
    if (which == 1) {
        return crypto_method_query(operation->ctx, 0x103, 0, out);
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCAE0 */

/* localdecomp:start func_L39_004DCB20 */
/* crypto_accept_key_size: Accept attribute 1 without storing it. Return zero for this selector
 * or an error. */
s32 crypto_accept_key_size(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB20 */

/* localdecomp:start func_L39_004DCB30 */
/* crypto_no_state_create: Return zero for a method requiring no context allocation. */
s32 crypto_no_state_create(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB30 */

/* localdecomp:start func_L39_004DCB38 */
/* crypto_no_state_release: Return zero for a method requiring no context cleanup. */
s32 crypto_no_state_release(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB38 */

/* localdecomp:start func_L39_004DCB40 */
/* crypto_no_state_get: Report an unsupported attribute with code 0x2722. */
s32 crypto_no_state_get(void) {
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB40 */

/* localdecomp:start func_L39_004DCB48 */
/* crypto_no_state_set: Reject attribute changes with code 0x2722. */
s32 crypto_no_state_set(void) {
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB48 */

/* localdecomp:start func_L39_004DCB50 */
/* crypto_null_cipher_create: Return zero without allocating state for the zero-size cipher. */
s32 crypto_null_cipher_create(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB50 */

/* localdecomp:start func_L39_004DCB58 */
/* crypto_null_cipher_release: Return zero without releasing cipher state. */
s32 crypto_null_cipher_release(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB58 */

/* localdecomp:start func_L39_004DCB60 */
/* crypto_null_cipher_get: Set out to zero for the supported size selectors. Return zero or an
 * unknown attribute error. */
s32 crypto_null_cipher_get(void *unused, s32 which, s32 *out) {
    s32 status = 0;
    if (which == 1 || which == 5 || which == 6 || which == 8 || which == 7) {
        *out = 0;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCB60 */

/* localdecomp:start func_L39_004DCBA0 */
/* crypto_null_cipher_set: Check the size selector without storing a value. Return zero or an
 * unknown attribute error. */
s32 crypto_null_cipher_set(void *unused, s32 which) {
    s32 status = 0;
    if (which != 1 && which != 5 && which != 6 && which != 8 && which != 7) {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCBA0 */

/* localdecomp:start func_L39_004DCBD8 */
/* crypto_null_key_create: Return zero without allocating state for the zero-size key method. */
s32 crypto_null_key_create(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCBD8 */

/* localdecomp:start func_L39_004DCBE0 */
/* crypto_null_key_release: Return zero without releasing key state. */
s32 crypto_null_key_release(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCBE0 */

/* localdecomp:start func_L39_004DCBE8 */
/* crypto_null_key_get: Report zero in out for size selector 1. Return zero or an unknown
 * attribute error. */
s32 crypto_null_key_get(void *unused, s32 which, s32 *out) {
    s32 status = 0;
    if (which == 1) {
        *out = 0;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCBE8 */

/* localdecomp:start func_L39_004DCC08 */
/* crypto_null_key_set: Accept size selector 1 and return zero. Reject all others. */
s32 crypto_null_key_set(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCC08 */

/* localdecomp:start func_L39_004DCC18 */
/* crypto_random_create: Return zero without allocating a separate random generator. */
s32 crypto_random_create(void) { return 0; }
/* localdecomp:end func_L39_004DCC18 */

/* localdecomp:start func_L39_004DCC20 */
extern s32 crypto_get_random_method(void);
extern void crypto_random_cleanup(s32);

/* crypto_random_release: Run cleanup on the shared random generator and return zero. */
s32 crypto_random_release(void) {
    crypto_random_cleanup(crypto_get_random_method());
    return 0;
}
/* localdecomp:end func_L39_004DCC20 */

/* localdecomp:start func_L39_004DCC48 */
/* crypto_random_get_attribute: Read generator attribute 12 into out. Return zero or an unknown
 * attribute error. */
s32 crypto_random_get_attribute(s32 **generator, s32 which, s32 *out) {
    s32 status = 0;
    if (which == 12) {
        *out = (*generator)[5];
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCC48 */

/* localdecomp:start func_L39_004DCC70 */
/* crypto_random_set_attribute: Set generator attribute 12 from value. Return zero or an unknown
 * attribute error. */
s32 crypto_random_set_attribute(s32 **generator, s32 which, s32 *value) {
    s32 status = 0;
    if (which == 12) {
        (*generator)[5] = *value;
    } else {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCC70 */

/* localdecomp:start func_L39_004DCC98 */
typedef struct CryptoAllocateMethodContextView_004DCC98 {
    char pad[0x1C];
    s32 ctx;
} CryptoAllocateMethodContextView_004DCC98;

/* crypto_allocate_method_context: Attach a new method context to operation. Return zero or an
 * allocation error. */
s32 crypto_allocate_method_context(CryptoAllocateMethodContextView_004DCC98 *operation) {
    s32 ctx;

    ctx = (s32)crypto_method_ctx_new();
    operation->ctx = ctx;
    return (ctx != 0) ? 0 : 0x2715;
}
/* localdecomp:end func_L39_004DCC98 */

/* localdecomp:start func_L39_004DCCD0 */
extern void crypto_method_ctx_free(void *);

/* crypto_free_method_context: Release the method context of operation if present and return
 * zero. */
s32 crypto_free_method_context(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        crypto_method_ctx_free(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCCD0 */

/* localdecomp:start func_L39_004DCD00 */
/* crypto_method_size_query: Return zero only for selector 1 and an unsupported attribute code
 * otherwise. */
s32 crypto_method_size_query(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCD00 */

/* localdecomp:start func_L39_004DCD10 */
/* crypto_method_size_update: Accept selector 1 without changing state. Return zero or an unknown
 * attribute error. */
s32 crypto_method_size_update(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCD10 */

/* localdecomp:start func_L39_004DCD20 */
typedef struct {
    s32 type;
    s32 original_type;
    s32 references;
    void *data;
} EvpPkey;

extern EvpPkey *evp_pkey_new(void);
extern s32 evp_pkey_type(s32);
extern void *d2i_rsa_private_key(void *, void *, s32);
extern void *d2i_DSAPrivateKey(void *, void *, s32);
extern void evp_pkey_free(EvpPkey *);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* d2i_private_key: Decode the requested RSA or DSA private key from cursor within length bytes.
 * Reuse out if supplied and return the key or null on error. */
EvpPkey *d2i_private_key(s32 type, EvpPkey **out, void *cursor, s32 length) {
    EvpPkey *key;
    s32 base_type;
    void *decoded;

    if (out == 0 || *out == 0) {
        key = evp_pkey_new();
        if (key == 0) {
            ERR_put_error(13, 155, 0x806, 0, 0);
            return 0;
        }
    } else {
        key = *out;
    }
    key->original_type = type;
    base_type = evp_pkey_type(type);
    key->type = base_type;
    switch (base_type) {
    case 6:
        decoded = d2i_rsa_private_key(0, cursor, length);
        key->data = decoded;
        break;
    case 0x74:
        decoded = d2i_DSAPrivateKey(0, cursor, length);
        key->data = decoded;
        break;
    default:
        ERR_put_error(13, 155, 0x8F, 0, 0);
        goto err;
    }
    if (decoded == 0) {
        ERR_put_error(13, 155, 0x80D, 0, 0);
        goto err;
    }
    if (out != 0) {
        *out = key;
    }
    return key;
err:
    if (out == 0 || *out != key) {
        evp_pkey_free(key);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCD20 */

/* localdecomp:start func_L39_004DCE68 */
typedef struct Asn1Ctx {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} Asn1Ctx;

typedef struct Asn1String {
    s32 length;
    s32 type;
    u8 *data;
} Asn1String;

typedef struct DsaKey {
    s32 pad0;
    s32 version;
    s32 write_params;
    void *p;
    void *q;
    void *g;
    void *pub_key;
    void *priv_key;
} DsaKey;

extern DsaKey *dsa_new(void);
extern s32 asn1_GetSequence(Asn1Ctx *, s64 *);
extern void *d2i_ASN1_INTEGER(Asn1String **, u8 **, s64);
extern void *BN_bin2bn(u8 *, s32, void *);
extern void ASN1_STRING_free(Asn1String *);
extern s32 asn1_Finish(Asn1Ctx *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void dsa_free(DsaKey *);

/* OpenSSL's d2i_DSAPrivateKey; follows `d2i_DSAparams` (d2i_DSAparams) */
/* d2i_DSAPrivateKey: Decode a DSA private key sequence from up to len bytes at cursor. Update
 * out if present and return the key or null. */
void *d2i_DSAPrivateKey(void *out, void *cursor, s32 len) {
    s64 length = len;
    s32 i = 0x82;
    Asn1String *integer = 0;
    DsaKey *key = 0;
    Asn1Ctx reader;

    reader.pp = (u8 **)cursor;
    reader.q = *(u8 **)cursor;
    reader.error = 4;
    if (out == 0 || *(DsaKey **)out == 0) {
        if ((key = dsa_new()) == 0) {
            reader.line = 0x26;
            goto err;
        }
    } else {
        key = *(DsaKey **)out;
    }
    reader.p = *(u8 **)cursor;
    reader.max = (length == 0) ? 0 : reader.p + length;
    if (!asn1_GetSequence(&reader, &length)) {
        reader.line = 0x29;
        goto err;
    }
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x2A;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if (integer->length == 0) {
        key->version = 0;
    } else {
        key->version = integer->data[0];
    }
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x2E;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->p = BN_bin2bn(integer->data, integer->length, key->p)) == 0) goto err_bn;
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x30;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->q = BN_bin2bn(integer->data, integer->length, key->q)) == 0) goto err_bn;
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x32;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->g = BN_bin2bn(integer->data, integer->length, key->g)) == 0) goto err_bn;
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x34;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->pub_key = BN_bin2bn(integer->data, integer->length, key->pub_key)) == 0) goto err_bn;
    reader.q = reader.p;
    if (d2i_ASN1_INTEGER(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x37;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->priv_key = BN_bin2bn(integer->data, integer->length, key->priv_key)) == 0) goto err_bn;
    ASN1_STRING_free(integer);
    integer = 0;
    if (!asn1_Finish(&reader)) {
        reader.line = 0x3D;
        goto err;
    }
    *(u8 **)cursor = reader.p;
    if (out != 0) *(DsaKey **)out = key;
    return key;
err_bn:
    i = 0x803;
err:
    ERR_put_error(0xD, 0x8A, i, 0, 0);
    if (key != 0 && (out == 0 || *(DsaKey **)out != key)) dsa_free(key);
    if (integer != 0) ASN1_STRING_free(integer);
    return 0;
}
/* localdecomp:end func_L39_004DCE68 */
