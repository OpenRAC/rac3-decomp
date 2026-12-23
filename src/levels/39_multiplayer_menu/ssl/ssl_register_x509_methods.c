#include "common.h"

/* localdecomp:start func_L39_004DB660 */
extern void func_L39_004BB880(void);
extern s32 func_L39_004BB898(s32, s32);
extern void func_L39_004BB8C8(s32, void *);
extern void func_L39_004F4760(void);
extern void func_L39_004F4818(void);
extern void func_L39_004F20E0(void);
extern char D_L39_004F2178[];
extern char D_L39_004F4460[];
extern char D_L39_004F4540[];
extern char D_L39_004F47F8[];
extern char D_L39_004F1938[];
extern void func_L39_004F1678(void);
extern void func_L39_004F16A0(void);
extern void func_L39_004CC800(void);
extern void func_L39_004F18C0(void);
extern char D_L39_004DB298[];
extern char D_L39_004DB408[];
extern char D_L39_004DB470[];
extern void func_L39_004FAAB0(void);
extern void func_L39_004FAB48(void);
extern char D_L39_004F2148[];
extern void func_L39_004F1800(void);
extern void func_L39_004F16C0(void);
extern void func_L39_004FA7F8(void);
extern void func_L39_004FA5B0(void);
extern char D_L39_004DB4D8[];
extern char D_L39_004F2AD0[];
extern char D_L39_004F2AE8[];
extern char D_L39_004DB558[];
extern void func_L39_004F1BB8(void);
extern char D_L39_004DB300[];
extern char D_L39_004DB330[];
extern char D_L39_004F1F50[];
extern void func_L39_004E15D8(void);
extern void func_L39_004F2118(void);
extern char D_L39_004F19E8[];
extern char D_L39_004F1AD0[];
extern char D_L39_004F2240[];
extern char D_L39_004F21B0[];
extern char D_L39_004DB5C0[];
extern char D_L39_004F1DB8[];
extern void func_L39_004F1E08(void);
extern char D_L39_004F1E88[];
extern void func_L39_004F1EC0(void);
extern char D_L39_004F1CE0[];
extern char D_L39_004F1D30[];
extern void func_L39_004F1D78(void);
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
s32 func_L39_004DB660(void) {
    func_L39_004BB880();
    func_L39_004BB898(0, 1);
    func_L39_004BB898(1, 1);
    func_L39_004BB8C8(0x1, func_L39_004F4760);
    func_L39_004BB8C8(0x2, func_L39_004F4818);
    func_L39_004BB8C8(0x3, func_L39_004F20E0);
    func_L39_004BB8C8(0x4, D_L39_004F2178);
    func_L39_004BB8C8(0x5, D_L39_004F4460);
    func_L39_004BB8C8(0x6, D_L39_004F4540);
    func_L39_004BB8C8(0x7, D_L39_004F47F8);
    func_L39_004BB8C8(0x8, D_L39_004F1938);
    func_L39_004BB8C8(0x9, func_L39_004F1678);
    func_L39_004BB8C8(0xA, func_L39_004F16A0);
    func_L39_004BB8C8(0xB, func_L39_004CC800);
    func_L39_004BB8C8(0xC, func_L39_004F18C0);
    func_L39_004BB8C8(0xD, D_L39_004DB298);
    func_L39_004BB8C8(0xE, D_L39_004DB408);
    func_L39_004BB8C8(0xF, D_L39_004DB470);
    func_L39_004BB8C8(0x10, func_L39_004FAAB0);
    func_L39_004BB8C8(0x11, func_L39_004FAB48);
    func_L39_004BB8C8(0x12, D_L39_004F2148);
    func_L39_004BB8C8(0x13, func_L39_004F1800);
    func_L39_004BB8C8(0x15, func_L39_004F16C0);
    func_L39_004BB8C8(0x16, func_L39_004FA7F8);
    func_L39_004BB8C8(0x1F, func_L39_004FA5B0);
    func_L39_004BB8C8(0x17, D_L39_004DB4D8);
    func_L39_004BB8C8(0x18, D_L39_004F2AD0);
    func_L39_004BB8C8(0x19, D_L39_004F2AE8);
    func_L39_004BB8C8(0x1A, D_L39_004DB558);
    func_L39_004BB8C8(0x1B, func_L39_004F1BB8);
    func_L39_004BB8C8(0x1D, D_L39_004DB300);
    func_L39_004BB8C8(0x1E, D_L39_004DB330);
    func_L39_004BB8C8(0x20, D_L39_004F1F50);
    func_L39_004BB8C8(0x21, func_L39_004E15D8);
    func_L39_004BB8C8(0x22, func_L39_004F2118);
    func_L39_004BB8C8(0x23, D_L39_004F19E8);
    func_L39_004BB8C8(0x24, D_L39_004F1AD0);
    func_L39_004BB8C8(0x25, D_L39_004F2240);
    func_L39_004BB8C8(0x26, D_L39_004F21B0);
    func_L39_004BB8C8(0x27, D_L39_004DB5C0);
    func_L39_004BB8C8(0x28, D_L39_004F1DB8);
    func_L39_004BB8C8(0x29, func_L39_004F1E08);
    func_L39_004BB8C8(0x2A, D_L39_004F1E88);
    func_L39_004BB8C8(0x2B, func_L39_004F1EC0);
    func_L39_004BB8C8(0x2C, D_L39_004F1CE0);
    func_L39_004BB8C8(0x2D, D_L39_004F1D30);
    func_L39_004BB8C8(0x2E, func_L39_004F1D78);
    func_L39_004BB8C8(0x2F, D_L39_004F1D98);
    func_L39_004BB8C8(0x30, D_L39_004F1F30);
    func_L39_004BB8C8(0x31, D_L39_004F1F38);
    func_L39_004BB8C8(0x32, D_L39_004F1F40);
    func_L39_004BB8C8(0x3B, D_L39_004F1F48);
    func_L39_004BB8C8(0x33, D_L39_004DCD20);
    func_L39_004BB8C8(0x34, D_L39_004CC058);
    func_L39_004BB8C8(0x35, D_L39_004CC0A8);
    func_L39_004BB8C8(0x36, D_L39_004DB5D0);
    func_L39_004BB8C8(0x37, D_L39_004CC078);
    func_L39_004BB8C8(0x38, D_L39_004F18F8);
    return 1;
}
/* localdecomp:end func_L39_004DB660 */

/* localdecomp:start func_L39_004DBA08 */
extern char D_L39_0046A3E0[];

/* crypto_get_globals: Return the common library state used for error tables and extension
 * indices. */
void *func_L39_004DBA08(void) {
    return D_L39_0046A3E0;
}
/* localdecomp:end func_L39_004DBA08 */

/* localdecomp:start func_L39_004DBA18 */
typedef struct {
    s32 method;
    void *digest;
} DigestContext_004DBA18;
typedef struct {
    char _p0[0x14];
    s32 mode;
    char _p18[0x4];
    DigestContext_004DBA18 *ctx;
} DigestOperation_004DBA18;
typedef struct {
    u32 len;
    u8 *data;
} KeyBytes_004DBA18;
extern s32 func_L39_004DD690(void *, s32);
extern s32 func_L39_004DF260(void *, u8 *, s32, s32);

/* crypto_digest_begin: Start a digest or HMAC with the optional key. Return zero on success or a
 * library error for setup or key length. */
s32 func_L39_004DBA18(DigestOperation_004DBA18 *operation, KeyBytes_004DBA18 *key) {
    s32 status = 0;
    u8 *key_data;
    u32 key_len;

    if (!func_L39_004DD690(operation->ctx->digest, operation->ctx->method)) {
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
        if (!func_L39_004DF260(operation->ctx, key_data, key_len, operation->ctx->method)) {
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

extern void func_L39_004DF408(void *, void *, s32);
extern void func_L39_004DD778(void *, void *, u32);

/* crypto_digest_append: Feed length bytes of data to the selected digest or HMAC and return
 * zero. */
s32 func_L39_004DBAC0(CryptoDigestAppendView_004DBAC0 *operation, void *data, s32 length) {
    if (operation->mode == 3) {
        func_L39_004DF408(operation->ctx, data, length);
    } else {
        func_L39_004DD778(operation->ctx[1], data, length);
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

extern s32 func_L39_004DF410(void *, void *, s32 *);
extern void func_L39_004DD7A8(void *, void *, s32 *);

/* crypto_digest_finish: Write the digest and its length. Return zero on success or a library
 * error if HMAC finalization fails. */
s32 func_L39_004DBB00(DigestOperation_004DBB00 *operation, void *digest, s32 *length) {
    s32 status = 0;
    if (operation->mode == 3) {
        if (func_L39_004DF410(operation->ctx, digest, length) == 0) {
            status = 0x2711;
        }
    } else {
        func_L39_004DD7A8(operation->ctx->digest, digest, length);
    }
    return status;
}
/* localdecomp:end func_L39_004DBB00 */

/* localdecomp:start func_L39_004DBB50 */
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
extern void *func_L39_004E2440(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);

/* crypto_dh_begin: Bind the random generator and DH method to params. Return zero or an error
 * for missing parameters or context. */
s32 func_L39_004DBB50(void *operation, s32 params) {
    s32 status = 0;

    if (params == 0) {
        status = 0x2721;
    } else if (*(void **)((char *)operation + 0x1C) == 0) {
        status = 0x2722;
    } else {
        func_L39_004E48A8(params, 1, 2, 0, func_L39_004E5090(), 0, 0);
        func_L39_004E2DD0(*(void **)((char *)operation + 0x1C), (s32)func_L39_004E2440(), params, 0, 0);
    }
    return status;
}
/* localdecomp:end func_L39_004DBB50 */

/* localdecomp:start func_L39_004DBBF8 */
extern s32 func_L39_004E2F40(void *, s32);
extern s32 func_L39_004E3028(void *, s32, s32, s32);
extern s32 func_L39_004E2FC0(void *, u8 *, u32 *, u32, s32);

/* crypto_dh_public_value: Generate the public value in out and report its full width in length.
 * Return zero or the library error. */
s32 func_L39_004DBBF8(void *operation, u8 *out, u32 *length) {
    u32 width;
    s32 status;
    s32 dst;
    s32 src;
    s32 padding;

    if (*(void **)((char *)operation + 0x1C) == 0) {
        status = 0x2722;
    } else {
        status = func_L39_004E2F40(*(void **)((char *)operation + 0x1C), 0);
        if (status == 0) {
            status = func_L39_004E3028(*(void **)((char *)operation + 0x1C), 0x103, 0, (s32)&width);
            if (status == 0) {
                status = func_L39_004E2FC0(*(void **)((char *)operation + 0x1C), out, length, width, 0);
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
} CryptoDhAgreeView_004DBD20;
extern s32 func_L39_004E3028(void *, s32, s32, s32);
extern s32 func_L39_004E2F70(void *, u8 *, u32 *, u32, s32, u32, s32);

/* crypto_dh_agree: Write the shared value and out_len for a full-width peer value. Return zero
 * on success or a library error. */
s32 func_L39_004DBD20(CryptoDhAgreeView_004DBD20 *operation, s32 peer, u32 peer_len, u8 *out, u32 *out_len) {
    u32 width;
    s32 status;
    s32 dst, src, padding;

    if (operation->ctx == 0) {
        status = 0x2722;
    } else {
        status = func_L39_004E3028(operation->ctx, 0x103, 0, (s32)&width);
        if (status == 0) {
            if (width != peer_len) {
                status = 0x2711;
            } else {
                status = func_L39_004E2F70(operation->ctx, out, out_len, peer_len, peer, peer_len, 0);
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
s32 func_L39_004DBE60(void) {
    return 0;
}
/* localdecomp:end func_L39_004DBE60 */

/* localdecomp:start func_L39_004DBE68 */
extern void *func_0011D534(void *, s32, s32);

/* crypto_null_dh_public: Fill out with 128 zero bytes and set length. Return zero or a buffer
 * error. */
s32 func_L39_004DBE68(void *unused, void *out, s32 *length) {
    if (func_0011D534(out, 0, 0x80) == 0) {
        return 0x2711;
    }
    *length = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004DBE68 */

/* localdecomp:start func_L39_004DBEB0 */
extern void *func_0011D534(void *, s32, s32);

/* crypto_null_dh_agree: Ignore the input and supply 256 zero bytes in out with length. Return
 * zero or a buffer error. */
s32 func_L39_004DBEB0(void *unused, void *input, void *input_len, void *out, s32 *length) {
    if (func_0011D534(out, 0, 0x100) == 0) {
        return 0x2711;
    }
    *length = 0x100;
    return 0;
}
/* localdecomp:end func_L39_004DBEB0 */

/* localdecomp:start func_L39_004DBEF8 */
extern s32 func_L39_004DE5D0(void *, s32, s32, s32);

typedef struct {
    s32 pad[32];
    s32 key_len;
} CryptoEncryptBeginView_004DBEF8;

/* crypto_encrypt_begin: Start encryption using the key and IV records. Return zero on success or
 * an error for mismatched length or initialization failure. */
s32 func_L39_004DBEF8(void *operation, s32 *key, s32 *iv) {
    s32 key_data = 0;
    if (key != 0) {
        key_data = key[1];
        if (key_data != 0 && key[0] != (*(CryptoEncryptBeginView_004DBEF8 **)((char *)operation + 0x1C))->key_len) {
            return 0x2727;
        }
    }
    if (func_L39_004DE5D0(*(void **)((char *)operation + 0x1C), 0, key_data, iv[1]) != 0) {
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DBEF8 */

/* localdecomp:start func_L39_004DBF58 */
void func_L39_004DE6D0(void *, s32, s32, s32, s32);

/* crypto_encrypt_update: Encrypt complete blocks from length input bytes, set out_len and return
 * zero. */
s32 func_L39_004DBF58(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    func_L39_004DE6D0(*(void **)((u8 *)operation + 0x1C), out, out_len, input, length);
    return 0;
}
/* localdecomp:end func_L39_004DBF58 */

/* localdecomp:start func_L39_004DBF90 */
extern s32 func_L39_004DE650(void *, s32, s32, s32);

typedef struct {
    s32 pad[32];
    s32 key_len;
} CryptoDecryptBeginView_004DBF90;

/* crypto_decrypt_begin: Start decryption using the key and IV records. Return zero on success or
 * an error for mismatched length or initialization failure. */
s32 func_L39_004DBF90(void *operation, s32 *key, s32 *iv) {
    s32 key_data = 0;
    if (key != 0) {
        key_data = key[1];
        if (key_data != 0 && key[0] != (*(CryptoDecryptBeginView_004DBF90 **)((char *)operation + 0x1C))->key_len) {
            return 0x2727;
        }
    }
    if (func_L39_004DE650(*(void **)((char *)operation + 0x1C), 0, key_data, iv[1]) != 0) {
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DBF90 */

/* localdecomp:start func_L39_004DBFF0 */
void func_L39_004DE6D0(void *, s32, s32, s32, s32);

/* crypto_decrypt_update: Decrypt complete blocks from length input bytes, set out_len and return
 * zero. */
s32 func_L39_004DBFF0(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    func_L39_004DE6D0(*(void **)((u8 *)operation + 0x1C), out, out_len, input, length);
    return 0;
}
/* localdecomp:end func_L39_004DBFF0 */

/* localdecomp:start func_L39_004DC028 */
/* crypto_null_encrypt_begin: Return success without preparing any cipher state. */
s32 func_L39_004DC028(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC028 */

/* localdecomp:start func_L39_004DC030 */
extern void *func_0011D380(void *, void *, s32);

/* crypto_null_encrypt_update: Copy len bytes from src to dst unchanged and set out_len. Return
 * zero or a buffer error. */
s32 func_L39_004DC030(void *unused, void *src, s32 len, void *dst, s32 *out_len) {
    if (func_0011D380(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DC030 */

/* localdecomp:start func_L39_004DC078 */
/* crypto_null_decrypt_begin: Return success without preparing any decryption state. */
s32 func_L39_004DC078(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC078 */

/* localdecomp:start func_L39_004DC080 */
extern void *func_0011D380(void *, void *, s32);

/* crypto_null_decrypt_update: Copy len bytes from src to dst unchanged and set out_len. Return
 * zero or a buffer error. */
s32 func_L39_004DC080(void *unused, void *src, s32 len, void *dst, s32 *out_len) {
    if (func_0011D380(dst, src, len) != 0) {
        *out_len = len;
        return 0;
    }
    return 0x2711;
}
/* localdecomp:end func_L39_004DC080 */

/* localdecomp:start func_L39_004DC0C8 */
/* crypto_zero_result_begin: Return zero for the initializer paired with the fixed-size zero
 * outputs. */
s32 func_L39_004DC0C8(void) {
    return 0;
}
/* localdecomp:end func_L39_004DC0C8 */

/* localdecomp:start func_L39_004DC0D0 */
extern void *func_0011D534(void *, s32, s32);

/* crypto_zero_result_128: Write 128 zero bytes to buf and set length. Return zero or a buffer
 * error. */
s32 func_L39_004DC0D0(void *unused, void *buf, s32 *length) {
    if (func_0011D534(buf, 0, 0x80) == 0) {
        return 0x2711;
    }
    *length = 0x80;
    return 0;
}
/* localdecomp:end func_L39_004DC0D0 */

/* localdecomp:start func_L39_004DC118 */
extern void *func_0011D534(void *, s32, s32);

/* crypto_zero_result_256: Ignore the input and write 256 zero bytes to buf with length. Return
 * zero or a buffer error. */
s32 func_L39_004DC118(void *unused, void *input, void *input_len, void *buf, s32 *length) {
    if (func_0011D534(buf, 0, 0x100) == 0) {
        return 0x2711;
    }
    *length = 0x100;
    return 0;
}
/* localdecomp:end func_L39_004DC118 */

/* localdecomp:start func_L39_004DC160 */
s32 func_L39_004E5090(void);
void func_L39_004E4F90(s32, s32, s32);

/* crypto_random_seed: Pass the length and bytes in seed to the shared random generator and
 * return zero. */
s32 func_L39_004DC160(void *unused, s32 *seed) {
    func_L39_004E4F90(func_L39_004E5090(), seed[1], seed[0]);
    return 0;
}
/* localdecomp:end func_L39_004DC160 */

/* localdecomp:start func_L39_004DC198 */
extern s32 func_L39_004E4FC8(s32, s32, s32);

/* crypto_random_fill: Request length bytes in out from the shared generator. Store its result
 * separately and return zero. */
s32 func_L39_004DC198(void *unused, s32 length, s32 out, s32 *result) {
    *result = func_L39_004E4FC8(func_L39_004E5090(), out, length);
    return 0;
}
/* localdecomp:end func_L39_004DC198 */

/* localdecomp:start func_L39_004DC1F0 */
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, s32 **, s32);
extern s32 func_L39_004E3050(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);

/* crypto_rsa_public_encrypt_init: Prepare the RSA public encrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 func_L39_004DC1F0(void *operation, s32 params) {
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
    status = func_L39_004E48A8(params, 1, 2, 0, func_L39_004E5090(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L39_004E4AE8(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return func_L39_004E2DD0(*(void **)((char *)operation + 0x1C), func_L39_004E3050(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC1F0 */

/* localdecomp:start func_L39_004DC2D0 */
extern s32 func_L39_004E2EA0(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_public_encrypt: Pass length bytes of input to RSA mode 3 for public encrypt. Return
 * method status with the result in out and out_len. */
s32 func_L39_004DC2D0(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return func_L39_004E2EA0(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC2D0 */

/* localdecomp:start func_L39_004DC310 */
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, s32 **, s32);
extern s32 func_L39_004E3050(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);

/* crypto_rsa_public_decrypt_init: Prepare the RSA public decrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 func_L39_004DC310(void *operation, s32 params) {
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
    status = func_L39_004E48A8(params, 1, 2, 0, func_L39_004E5090(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L39_004E4AE8(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return func_L39_004E2DD0(*(void **)((char *)operation + 0x1C), func_L39_004E3050(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC310 */

/* localdecomp:start func_L39_004DC3F0 */
extern s32 func_L39_004E2E50(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_public_decrypt: Pass length bytes of input to RSA mode 4 for public decrypt. Return
 * method status with the result in out and out_len. */
s32 func_L39_004DC3F0(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return func_L39_004E2E50(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC3F0 */

/* localdecomp:start func_L39_004DC430 */
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, s32 **, s32);
extern s32 func_L39_004E3050(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);

/* crypto_rsa_private_encrypt_init: Prepare the RSA private encrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 func_L39_004DC430(void *operation, s32 params) {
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
    status = func_L39_004E48A8(params, 1, 2, 0, func_L39_004E5090(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L39_004E4AE8(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return func_L39_004E2DD0(*(void **)((char *)operation + 0x1C), func_L39_004E3050(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC430 */

/* localdecomp:start func_L39_004DC510 */
extern s32 func_L39_004E2E00(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_private_encrypt: Pass length bytes of input to RSA mode 1 for private encrypt.
 * Return method status with the result in out and out_len. */
s32 func_L39_004DC510(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return func_L39_004E2E00(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC510 */

/* localdecomp:start func_L39_004DC550 */
extern s32 func_L39_004E5090(void);
extern s32 func_L39_004E48A8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, s32 **, s32);
extern s32 func_L39_004E3050(void);
extern s32 func_L39_004E2DD0(void *, s32, s32, s32, s32);

/* crypto_rsa_private_decrypt_init: Prepare the RSA private decrypt operation with params and the
 * shared random generator. Return setup status or an error for missing or unsupported key data. */
s32 func_L39_004DC550(void *operation, s32 params) {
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
    status = func_L39_004E48A8(params, 1, 2, 0, func_L39_004E5090(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L39_004E4AE8(params, 0x10, 0x1001, &kind, &info, 0);
    if (status != 0) {
        return status;
    }
    if (info == 0) {
        return 0x2718;
    }
    if (info[4] == 1) {
        return func_L39_004E2DD0(*(void **)((char *)operation + 0x1C), func_L39_004E3050(), params, 0, 0);
    }
    return 0x271B;
}
/* localdecomp:end func_L39_004DC550 */

/* localdecomp:start func_L39_004DC630 */
extern s32 func_L39_004E2EF0(void *, s32, s32, u32, s32, s32, s32);

/* crypto_rsa_private_decrypt: Pass length bytes of input to RSA mode 2 for private decrypt.
 * Return method status with the result in out and out_len. */
s32 func_L39_004DC630(void *operation, s32 input, s32 length, s32 out, s32 out_len) {
    return func_L39_004E2EF0(*(void **)((char *)operation + 0x1C), out, out_len, 0xFFFFFFFF, input, length, 0);
}
/* localdecomp:end func_L39_004DC630 */

/* localdecomp:start func_L39_004DC670 */
extern s32 func_L39_004DC6C8(void *);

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
s32 func_L39_004DC670(void *operation) {
    s32 status = func_L39_004DC6C8(operation);
    if (status == 0) {
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->method->key_len = 0x18;
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->key_override = 0x18;
        (*(CipherContext_004DC670 **)((char *)operation + 0x1C))->method->iv_len = 8;
    }
    return status;
}
/* localdecomp:end func_L39_004DC670 */

/* localdecomp:start func_L39_004DC6C8 */
extern void func_L39_004DE828(void *);
extern void *func_L39_004DE550(void);
extern s32 func_L39_004DE458(void *);

typedef struct {
    char _p0[0x20];
    void *(*get_cipher)(void);
} CipherMethods_004DC6C8;

typedef struct {
    char _p0[0x4];
    CipherMethods_004DC6C8 *methods;
    char _p8[0x1C - 0x8];
    void **ctx;
} CipherOperation_004DC6C8;

/* crypto_create_cipher: Replace the cipher context of operation and bind its method. Return zero
 * or an allocation or setup error. */
s32 func_L39_004DC6C8(void *operation) {
    CipherOperation_004DC6C8 *owner = (CipherOperation_004DC6C8 *)operation;
    void *method;

    if (owner->ctx != 0) {
        func_L39_004DE828(owner->ctx);
        owner->ctx = 0;
    }
    owner->ctx = func_L39_004DE550();
    if (owner->ctx == 0) {
        return 0x2715;
    }
    method = owner->methods->get_cipher();
    *owner->ctx = method;
    if (method == 0) {
        return 0x2711;
    }
    if (func_L39_004DE458(owner->ctx) == 0) {
        return 0x2711;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC6C8 */

/* localdecomp:start func_L39_004DC750 */
extern void func_L39_004DE828(void *);

/* crypto_release_cipher: Free the cipher context held by operation and clear its slot. Return
 * zero. */
s32 func_L39_004DC750(void *operation) {
    void **slot = (void **)((char *)operation + 0x1C);
    if (*slot != 0) {
        func_L39_004DE828(*slot);
        *slot = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC750 */

/* localdecomp:start func_L39_004DC790 */
typedef struct {
    s32 low;
    s32 high;
} EffectiveBits_004DC790;
typedef struct {
    s32 _p0;
    s32 block_size;
    s32 key_len;
    s32 iv_len;
} CipherMethod_004DC790;
typedef struct {
    CipherMethod_004DC790 *method;
    char _p4[0x80 - 0x4];
    s32 key_override;
    char _p84[0x4];
    EffectiveBits_004DC790 effective_bits;
} CipherContext_004DC790;
typedef struct {
    char _p0[0x1C];
    CipherContext_004DC790 *ctx;
} CipherOperation_004DC790;

/* crypto_get_cipher_attribute: Write the selected key, IV or block size or effective bit count
 * to out. Return zero or an unknown attribute error. */
s32 func_L39_004DC790(CipherOperation_004DC790 *operation, s32 which, void *out) {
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
        *(EffectiveBits_004DC790 *)out = operation->ctx->effective_bits;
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
s32 func_L39_004DC838(void *operation, s32 which, s32 *value) {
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
extern s32 func_L39_004DC6C8(void *);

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
s32 func_L39_004DC8E0(void *operation) {
    s32 status = func_L39_004DC6C8(operation);
    if (status == 0) {
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->method->key_len = 8;
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->key_override = 8;
        (*(CipherContext_004DC8E0 **)((char *)operation + 0x1C))->method->iv_len = 8;
    }
    return status;
}
/* localdecomp:end func_L39_004DC8E0 */

/* localdecomp:start func_L39_004DC938 */
extern void *func_L39_004DF010(void);
extern void func_L39_004DF0E0(void *);

typedef struct {
    s32 pad[8];
    s32 (*get_digest)(void);
} DigestMethods_004DC938;

typedef struct {
    s32 pad0;
    DigestMethods_004DC938 *methods;
    s32 pad8[5];
    s32 *ctx;
} DigestOperation_004DC938;

/* crypto_create_digest: Replace the digest context of operation and select its method. Return
 * zero or an allocation or method error. */
s32 func_L39_004DC938(void *operation) {
    DigestOperation_004DC938 *owner = (DigestOperation_004DC938 *)operation;
    s32 status;
    s32 method;
    if (owner->ctx != 0) {
        func_L39_004DF0E0(owner->ctx);
        owner->ctx = 0;
    }
    owner->ctx = func_L39_004DF010();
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

extern void func_L39_004DF0E0(void *);

/* crypto_release_digest: Clear the method and release the digest context of operation. Return
 * zero. */
s32 func_L39_004DC9B0(CryptoReleaseDigestView_004DC9B0 *operation) {
    if (operation->ctx != 0) {
        if (*operation->ctx != 0) {
            *operation->ctx = 0;
        }
        func_L39_004DF0E0(operation->ctx);
        operation->ctx = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004DC9B0 */

/* localdecomp:start func_L39_004DC9F8 */
/* crypto_get_digest_attribute: Write the selected context value or digest size to out. Return
 * zero or an unknown attribute error. */
s32 func_L39_004DC9F8(s32 *operation, s32 which, s32 *out) {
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
s32 func_L39_004DCA38(s32 *operation, s32 which, s32 *value) {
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
extern void *func_L39_004E2D20(void);

/* crypto_create_key_operation: Allocate the public key context for operation. Return zero or the
 * allocation error. */
s32 func_L39_004DCA78(void *operation) {
    void *ctx = func_L39_004E2D20();
    *(void **)((char *)operation + 0x1C) = ctx;
    if (ctx == 0) {
        return 0x2715;
    }
    return 0;
}
/* localdecomp:end func_L39_004DCA78 */

/* localdecomp:start func_L39_004DCAB0 */
extern void func_L39_004E2D68(void *);

/* crypto_release_key_operation: Release the public key context of operation if allocated and
 * return zero. */
s32 func_L39_004DCAB0(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        func_L39_004E2D68(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCAB0 */

/* localdecomp:start func_L39_004DCAE0 */
typedef struct CryptoGetKeySizeView_004DCAE0 {
    char _p0[0x1C];
    void *ctx;
} CryptoGetKeySizeView_004DCAE0;
extern s32 func_L39_004E3028(void *, s32, s32, s32);

/* crypto_get_key_size: Query the method size into out for attribute 1. Return its status or an
 * unknown attribute error. */
s32 func_L39_004DCAE0(CryptoGetKeySizeView_004DCAE0 *operation, s32 which, s32 out) {
    if (which == 1) {
        return func_L39_004E3028(operation->ctx, 0x103, 0, out);
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCAE0 */

/* localdecomp:start func_L39_004DCB20 */
/* crypto_accept_key_size: Accept attribute 1 without storing it. Return zero for this selector
 * or an error. */
s32 func_L39_004DCB20(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB20 */

/* localdecomp:start func_L39_004DCB30 */
/* crypto_no_state_create: Return zero for a method requiring no context allocation. */
s32 func_L39_004DCB30(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB30 */

/* localdecomp:start func_L39_004DCB38 */
/* crypto_no_state_release: Return zero for a method requiring no context cleanup. */
s32 func_L39_004DCB38(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB38 */

/* localdecomp:start func_L39_004DCB40 */
/* crypto_no_state_get: Report an unsupported attribute with code 0x2722. */
s32 func_L39_004DCB40(void) {
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB40 */

/* localdecomp:start func_L39_004DCB48 */
/* crypto_no_state_set: Reject attribute changes with code 0x2722. */
s32 func_L39_004DCB48(void) {
    return 0x2722;
}
/* localdecomp:end func_L39_004DCB48 */

/* localdecomp:start func_L39_004DCB50 */
/* crypto_null_cipher_create: Return zero without allocating state for the zero-size cipher. */
s32 func_L39_004DCB50(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB50 */

/* localdecomp:start func_L39_004DCB58 */
/* crypto_null_cipher_release: Return zero without releasing cipher state. */
s32 func_L39_004DCB58(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCB58 */

/* localdecomp:start func_L39_004DCB60 */
/* crypto_null_cipher_get: Set out to zero for the supported size selectors. Return zero or an
 * unknown attribute error. */
s32 func_L39_004DCB60(void *unused, s32 which, s32 *out) {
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
s32 func_L39_004DCBA0(void *unused, s32 which) {
    s32 status = 0;
    if (which != 1 && which != 5 && which != 6 && which != 8 && which != 7) {
        status = 0x2722;
    }
    return status;
}
/* localdecomp:end func_L39_004DCBA0 */

/* localdecomp:start func_L39_004DCBD8 */
/* crypto_null_key_create: Return zero without allocating state for the zero-size key method. */
s32 func_L39_004DCBD8(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCBD8 */

/* localdecomp:start func_L39_004DCBE0 */
/* crypto_null_key_release: Return zero without releasing key state. */
s32 func_L39_004DCBE0(void) {
    return 0;
}
/* localdecomp:end func_L39_004DCBE0 */

/* localdecomp:start func_L39_004DCBE8 */
/* crypto_null_key_get: Report zero in out for size selector 1. Return zero or an unknown
 * attribute error. */
s32 func_L39_004DCBE8(void *unused, s32 which, s32 *out) {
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
s32 func_L39_004DCC08(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCC08 */

/* localdecomp:start func_L39_004DCC18 */
/* crypto_random_create: Return zero without allocating a separate random generator. */
s32 func_L39_004DCC18(void) { return 0; }
/* localdecomp:end func_L39_004DCC18 */

/* localdecomp:start func_L39_004DCC20 */
extern s32 func_L39_004E5090(void);
extern void func_L39_004E5008(s32);

/* crypto_random_release: Run cleanup on the shared random generator and return zero. */
s32 func_L39_004DCC20(void) {
    func_L39_004E5008(func_L39_004E5090());
    return 0;
}
/* localdecomp:end func_L39_004DCC20 */

/* localdecomp:start func_L39_004DCC48 */
/* crypto_random_get_attribute: Read generator attribute 12 into out. Return zero or an unknown
 * attribute error. */
s32 func_L39_004DCC48(s32 **generator, s32 which, s32 *out) {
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
s32 func_L39_004DCC70(s32 **generator, s32 which, s32 *value) {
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
s32 func_L39_004DCC98(CryptoAllocateMethodContextView_004DCC98 *operation) {
    s32 ctx;

    ctx = (s32)func_L39_004E2D20();
    operation->ctx = ctx;
    return (ctx != 0) ? 0 : 0x2715;
}
/* localdecomp:end func_L39_004DCC98 */

/* localdecomp:start func_L39_004DCCD0 */
extern void func_L39_004E2D68(void *);

/* crypto_free_method_context: Release the method context of operation if present and return
 * zero. */
s32 func_L39_004DCCD0(void *operation) {
    void *ctx = *(void **)((char *)operation + 0x1C);
    if (ctx != 0) {
        func_L39_004E2D68(ctx);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCCD0 */

/* localdecomp:start func_L39_004DCD00 */
/* crypto_method_size_query: Return zero only for selector 1 and an unsupported attribute code
 * otherwise. */
s32 func_L39_004DCD00(void *unused, s32 which) {
    if (which == 1) {
        return 0;
    }
    return 0x2722;
}
/* localdecomp:end func_L39_004DCD00 */

/* localdecomp:start func_L39_004DCD10 */
/* crypto_method_size_update: Accept selector 1 without changing state. Return zero or an unknown
 * attribute error. */
s32 func_L39_004DCD10(void *unused, s32 which) {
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
} D2iPrivateKeyView_004DCD20;

extern D2iPrivateKeyView_004DCD20 *func_L39_004E10B0(void);
extern s32 func_L39_004E1160(s32);
extern void *func_L39_004EAA68(void *, void *, s32);
extern void *func_L39_004DCE68(void *, void *, s32);
extern void func_L39_004E1200(D2iPrivateKeyView_004DCD20 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* d2i_private_key: Decode the requested RSA or DSA private key from cursor within length bytes.
 * Reuse out if supplied and return the key or null on error. */
D2iPrivateKeyView_004DCD20 *func_L39_004DCD20(s32 type, D2iPrivateKeyView_004DCD20 **out, void *cursor, s32 length) {
    D2iPrivateKeyView_004DCD20 *key;
    s32 base_type;
    void *decoded;

    if (out == 0 || *out == 0) {
        key = func_L39_004E10B0();
        if (key == 0) {
            func_L39_004BC6C8(13, 155, 0x806, 0, 0);
            return 0;
        }
    } else {
        key = *out;
    }
    key->original_type = type;
    base_type = func_L39_004E1160(type);
    key->type = base_type;
    switch (base_type) {
    case 6:
        decoded = func_L39_004EAA68(0, cursor, length);
        key->data = decoded;
        break;
    case 0x74:
        decoded = func_L39_004DCE68(0, cursor, length);
        key->data = decoded;
        break;
    default:
        func_L39_004BC6C8(13, 155, 0x8F, 0, 0);
        goto err;
    }
    if (decoded == 0) {
        func_L39_004BC6C8(13, 155, 0x80D, 0, 0);
        goto err;
    }
    if (out != 0) {
        *out = key;
    }
    return key;
err:
    if (out == 0 || *out != key) {
        func_L39_004E1200(key);
    }
    return 0;
}
/* localdecomp:end func_L39_004DCD20 */

/* localdecomp:start func_L39_004DCE68 */
typedef struct ASN1_CTX_004DCE68 {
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
} ASN1_CTX_004DCE68;

typedef struct ASN1_STRING_004DCE68 {
    s32 length;
    s32 type;
    u8 *data;
} ASN1_STRING_004DCE68;

typedef struct DSA_004DCE68 {
    s32 pad0;
    s32 version;
    s32 write_params;
    void *p;
    void *q;
    void *g;
    void *pub_key;
    void *priv_key;
} DSA_004DCE68;

extern DSA_004DCE68 *func_L39_004DD808(void);
extern s32 func_L39_004FA2A8(ASN1_CTX_004DCE68 *, s64 *);
extern void *func_L39_004F94F0(ASN1_STRING_004DCE68 **, u8 **, s64);
extern void *func_L39_004FC780(u8 *, s32, void *);
extern void func_L39_004FA4E8(ASN1_STRING_004DCE68 *);
extern s32 func_L39_004FA228(ASN1_CTX_004DCE68 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004DDA88(DSA_004DCE68 *);

/* OpenSSL's d2i_DSAPrivateKey; follows func_L39_005013E0 (d2i_DSAparams) */
/* d2i_DSAPrivateKey: Decode a DSA private key sequence from up to len bytes at cursor. Update
 * out if present and return the key or null. */
void *func_L39_004DCE68(void *out, void *cursor, s32 len) {
    s64 length = len;
    s32 i = 0x82;
    ASN1_STRING_004DCE68 *integer = 0;
    DSA_004DCE68 *key = 0;
    ASN1_CTX_004DCE68 reader;

    reader.pp = (u8 **)cursor;
    reader.q = *(u8 **)cursor;
    reader.error = 4;
    if (out == 0 || *(DSA_004DCE68 **)out == 0) {
        if ((key = func_L39_004DD808()) == 0) {
            reader.line = 0x26;
            goto err;
        }
    } else {
        key = *(DSA_004DCE68 **)out;
    }
    reader.p = *(u8 **)cursor;
    reader.max = (length == 0) ? 0 : reader.p + length;
    if (!func_L39_004FA2A8(&reader, &length)) {
        reader.line = 0x29;
        goto err;
    }
    reader.q = reader.p;
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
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
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x2E;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->p = func_L39_004FC780(integer->data, integer->length, key->p)) == 0) goto err_bn;
    reader.q = reader.p;
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x30;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->q = func_L39_004FC780(integer->data, integer->length, key->q)) == 0) goto err_bn;
    reader.q = reader.p;
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x32;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->g = func_L39_004FC780(integer->data, integer->length, key->g)) == 0) goto err_bn;
    reader.q = reader.p;
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x34;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->pub_key = func_L39_004FC780(integer->data, integer->length, key->pub_key)) == 0) goto err_bn;
    reader.q = reader.p;
    if (func_L39_004F94F0(&integer, &reader.p, reader.slen) == 0) {
        reader.line = 0x37;
        goto err;
    }
    reader.slen -= (reader.p - reader.q);
    if ((key->priv_key = func_L39_004FC780(integer->data, integer->length, key->priv_key)) == 0) goto err_bn;
    func_L39_004FA4E8(integer);
    integer = 0;
    if (!func_L39_004FA228(&reader)) {
        reader.line = 0x3D;
        goto err;
    }
    *(u8 **)cursor = reader.p;
    if (out != 0) *(DSA_004DCE68 **)out = key;
    return key;
err_bn:
    i = 0x803;
err:
    func_L39_004BC6C8(0xD, 0x8A, i, 0, 0);
    if (key != 0 && (out == 0 || *(DSA_004DCE68 **)out != key)) func_L39_004DDA88(key);
    if (integer != 0) func_L39_004FA4E8(integer);
    return 0;
}
/* localdecomp:end func_L39_004DCE68 */
