#include "common.h"

/* localdecomp:start func_L39_004EA5A8 */
typedef struct RsaKey_004EA5A8 {
    char _p0[0x4];
    s32 attrs;
} RsaKey_004EA5A8;
typedef struct KeyAttribute_004EA5A8 {
    char _p0[0xC];
    u8 *data;
    s32 length;
} KeyAttribute_004EA5A8;
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, void *, s32);

/* rsa_size: Return the modulus width of rsa excluding a leading sign byte, or zero if absent. */
s32 func_L39_004EA5A8(RsaKey_004EA5A8 *rsa) {
    s32 width = 0;
    KeyAttribute_004EA5A8 *modulus = 0;
    s32 cursor = 0;

    func_L39_004E4AE8(rsa->attrs, 0x10, 0x10, &cursor, &modulus, 0);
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
extern void *func_L39_004EAC08(void *);
extern s32 func_L39_004E4AE8(s32, s32, s32, s32 *, void *, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004E2E50(void *, s32, s32, u32, s32, s32, s32);
extern s32 func_0011D2EC(void *, void *, s32);

/* rsa_verify_digest_suffix: Apply the RSA public operation to signature of sig_len bytes. Return
 * 1 if the decoded suffix matches digest of digest_len bytes, or zero. */
s32 func_L39_004EA610(s32 unused, u8 *digest, u32 digest_len, s32 signature, s32 sig_len, RsaKey_004EA610 *rsa) {
    s32 match = 0;
    u8 *decoded = 0;
    void *ctx;
    KeyAttribute_004EA610 *modulus = 0;
    s32 cursor = 0;
    u32 length;

    ctx = func_L39_004EAC08(rsa);
    if (ctx != 0 && func_L39_004E4AE8(rsa->attrs, 0x10, 0x10, &cursor, &modulus, 0) == 0 && modulus != 0) {
        length = modulus->length;
        decoded = func_L39_004BEED8(length);
        if (decoded != 0 && func_L39_004E2E50(ctx, (s32)decoded, (s32)&length, length, signature, sig_len, 0) == 0) {
            if (digest_len != 0 && digest_len < length && func_0011D2EC(digest, decoded + (length - digest_len), digest_len) == 0) {
                match = 1;
            } else {
                match = 0;
            }
        }
    }
    if (decoded != 0) {
        func_L39_004BEF28(decoded);
    }
    return match;
}
/* localdecomp:end func_L39_004EA610 */

/* localdecomp:start func_L39_004EA748 */
extern void *func_L39_004EAC08(void *);
extern s32 func_L39_004E3028(void *, s32, s32, s32 *);
extern s32 func_L39_00505620(u8 *, s32 *, s32, u8 *, void *, s32);
extern s32 func_L39_00505360(void *, s32, s32, s32, s32, s32, s32);
extern u8 D_L39_00477560[];
extern u8 D_L39_00477570[];
extern u8 D_L39_00477578[];
extern u8 D_L39_00477580[];
extern u8 D_L39_00477590[];

/* rsa_sign_digest_info: Encode len bytes of digest data with the name for type and sign with rsa
 * into buf and out_len. Return the method width or -1. */
s32 func_L39_004EA748(s32 type, void *data, s32 len, u8 *buf, s32 out_len, void *rsa) {
    s32 result = -1;
    void *method;
    u8 *algorithm;
    s32 capacity;
    s32 encoded_len;

    method = func_L39_004EAC08(rsa);
    if (method != 0 && func_L39_004E3028(method, 0x103, 0, &capacity) == 0) {
        switch (type) {
        case 4:
            algorithm = D_L39_00477560;
            break;
        case 0x29:
            algorithm = D_L39_00477570;
            break;
        case 0x40:
            algorithm = D_L39_00477578;
            break;
        case 3:
            algorithm = D_L39_00477580;
            break;
        case 0x75:
            algorithm = D_L39_00477590;
            break;
        default:
            goto end;
        }
        func_L39_00505620(buf, &encoded_len, 10000, algorithm, data, len);
        if (func_L39_00505360(method, (s32)buf, out_len, capacity, (s32)buf, encoded_len, 0) == 0) {
            result = capacity;
        }
    }
end:
    return result;
}
/* localdecomp:end func_L39_004EA748 */

/* localdecomp:start func_L39_004EA8A0 */
extern void *func_L39_004EAC08(void *);
extern s32 func_L39_004E2EA0(void *, s32, s32, u32, s32, s32, s32);

/* rsa_public_encrypt: Encrypt length bytes of input into out with rsa and padding. Return the
 * output length or zero on error. */
s32 func_L39_004EA8A0(s32 length, s32 input, s32 out, void *rsa, s32 padding) {
    s32 flags = 0x800;
    s32 written = 0;
    void *ctx;
    s32 out_len[1];

    /* Only padding mode 2 passes flag 0x800 to the method. */
    if (padding != 2) {
        flags = 0;
    }
    ctx = func_L39_004EAC08(rsa);
    if (ctx != 0) {
        if (func_L39_004E2EA0(ctx, out, (s32)out_len, 0xFFFFFFFF, input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA8A0 */

/* localdecomp:start func_L39_004EA938 */
extern void *func_L39_004EAC08(void *);
extern s32 func_L39_004E2E00(void *, s32, s32, u32, s32, s32, s32);

/* rsa_private_encrypt: Apply the private operation of rsa with padding to length bytes of input
 * and write the result to out. Return bytes written or zero on error. */
s32 func_L39_004EA938(s32 length, u8 *input, u8 *out, s32 *rsa, s32 padding) {
    s32 out_len[2];
    s32 flags;
    void *ctx;
    s32 written;

    flags = 0x800;
    if (padding != 2) {
        flags = 0;
    }
    written = 0;
    ctx = func_L39_004EAC08(rsa);
    if (ctx != 0) {
        if (func_L39_004E2E00(ctx, (s32)out, (s32)out_len, 0xFFFFFFFF, (s32)input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA938 */

/* localdecomp:start func_L39_004EA9D0 */
extern void *func_L39_004EAC08(void *);
extern s32 func_L39_004E2E50(void *, s32, s32, u32, s32, s32, s32);

/* rsa_public_decrypt: Apply the public operation of rsa with padding to length bytes of input.
 * Return bytes written to out or zero on error. */
s32 func_L39_004EA9D0(s32 length, s32 input, s32 out, void *rsa, s32 padding) {
    s32 flags = 0x800;
    s32 written = 0;
    void *ctx;
    s32 out_len[1];

    if (padding != 2) {
        flags = 0;
    }
    ctx = func_L39_004EAC08(rsa);
    if (ctx != 0) {
        if (func_L39_004E2E50(ctx, out, (s32)out_len, 0xFFFFFFFF, input, length, flags) == 0) {
            written = out_len[0];
        }
    }
    return written;
}
/* localdecomp:end func_L39_004EA9D0 */

/* localdecomp:start func_L39_004EAA68 */
typedef struct D2iRsaPrivateKeyView_004EAA68 {
    char _p0[0x4];
    void *attrs;
} D2iRsaPrivateKeyView_004EAA68;
extern void *func_L39_004EA4A8(void);
extern void func_L39_004EA410(void *);
extern s32 func_L39_00505718(void *, s32, s32, s32 *);
extern s32 func_L39_00505838(void *, s32);

/* d2i_rsa_private_key: Decode length bytes at cursor into the RSA attribute store. Reuse out if
 * present and return the key or null on error. */
D2iRsaPrivateKeyView_004EAA68 *func_L39_004EAA68(D2iRsaPrivateKeyView_004EAA68 **out, s32 *cursor, s32 length) {
    D2iRsaPrivateKeyView_004EAA68 *rsa = 0;
    s32 consumed[1];

    if (out != 0) {
        rsa = *out;
    }
    if (rsa == 0) {
        rsa = func_L39_004EA4A8();
    }
    if (rsa != 0) {
        if (func_L39_00505718(rsa->attrs, *cursor, length, consumed) != 0 || func_L39_00505838(rsa->attrs, 0) != 0) {
            if (out == 0 || *out != rsa) {
                func_L39_004EA410(rsa);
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
