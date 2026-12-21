#include "common.h"

/* localdecomp:start func_L39_004D2AF8 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D2828(s32, u8 *, u8 *, u8 *);
extern s32 func_L39_004D3408(u8 *, u8 *);
extern s32 func_L39_004D1FB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004D3678(u8 *, u8 *, u8 *, u32 *);
extern s32 func_L39_004F88C8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L39_004D0C78(void);

/* dnas_build_challenge_reply: Build the reply from input, report and challenge. Write the
 * response and its tag. Return zero or -1. */
s32 func_L39_004D2AF8(u8 *input, u8 *report, u8 *challenge, u8 *response, u8 *tag) {
    u8 iv[16];
    u8 msg[128];
    u8 data[1024];
    u8 key[32];
    u8 key2[32];
    u32 len;
    u32 len2;
    s32 ret = -1;
    u32 i;
    u32 j;
    u32 k;
    u8 *enc;
    u8 *kp;

    DNAS_BEGIN(func_L39_004D2AF8, 0, func_L39_004F7890);
    enc = challenge + 0x20;
    kp = challenge + 0xA0;
    if (func_L39_004D2828(0x10000, input, challenge, iv) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004D3408(report, key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004D1FB8((s32)kp, (s32)key, (s32)(key + 8), (s32)(key + 16), (s32)key2, (s32)(key + 24), 4) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004D3678(input, key2, data, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004F88C8(enc, 0x80, data, len, msg, 0x80, &len2) < 0) {
        ret = -1;
        goto wipe;
    }
    for (k = 0; k < 0x90; k++) {
        response[k] = 0;
    }
    {
        u8 *s = iv;
        for (j = 0; j < 16; j++) {
            response[j] = s[j];
        }
    }
    {
        u8 *d = response + 16;
        u8 *s = msg;
        for (j = 0; j < len2; j++) {
            d[j] = s[j];
        }
    }
    {
        u8 *s = iv;
        for (j = 0; j < 16; j++) {
            tag[j] = s[j];
        }
    }
    ret = 0;
wipe:
    {
        u8 *q = iv;
        for (i = 0; i < 16; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = msg;
        for (i = 0; i < 128; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = data;
        for (i = 0; i < 1024; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key2;
        for (i = 0; i < 32; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D2AF8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D2AF8 */

/* localdecomp:start func_L39_004D3010 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D1CA0(u8 *, u8 *, u8 *, s32);
extern u8 D_L39_0046A0C0[];
extern u8 D_L39_0046A0C8[];

/* copy_004D3010: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D3010(void *dst, void *src, u32 n) { u32 i; u8 *d = dst; u8 *s = src; for (i = 0; i < n; i++) d[i] = s[i]; }

/* dnas_prepare_public_key: Prepare the public key record in output for the input verification
 * routines. Return zero or -1. */
s32 func_L39_004D3010(u8 *output) {
    s32 ret;

    DNAS_BEGIN(func_L39_004D3010, 0, func_L39_004F7890);
    copy_004D3010(output, D_L39_0046A0C8, 0xA2);
    if (func_L39_004D1CA0(output, D_L39_0046A0C0, output, 6) < 0) {
        ret = -1;
    } else if (func_L39_004D1CA0(output + 0x8A, D_L39_0046A0C0, output + 0x8A, 3) < 0) {
        ret = -1;
    } else {
        ret = 0;
    }
    DNAS_END(func_L39_004D3010, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3010 */

/* localdecomp:start func_L39_004D3160 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern void func_L39_004D2468(u8 *, s32, u8 *);

/* dnas_digest_regions: Digest the indicated input regions and fold the partial results into out.
 * Return zero. */
s32 func_L39_004D3160(s32 size, u8 *input, s32 selector, u32 lengths, u32 offsets, u8 *out) {
    u8 combined[0x14];
    u8 digest[0x14];
    u32 i;
    u32 offset;
    s32 divisor = 3;
    s32 quotient;

    DNAS_BEGIN(func_L39_004D3160, 0, func_L39_004F7890);
    {
        u8 *d = combined;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            d[j] = 0;
        }
    }
    {
        u8 *d = digest;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            d[j] = 0;
        }
    }
    quotient = selector / divisor;
    offset = offsets & 0xFF;
    func_L39_004D2468(input + offset, lengths & 0xFF, digest);
    offset = (offsets >> 8) & 0xFF;
    func_L39_004D2468(input + offset, (lengths >> 8) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = (offsets >> 16) & 0xFF;
    func_L39_004D2468(input + offset, (lengths >> 16) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = offsets >> 24;
    func_L39_004D2468(input + offset, lengths >> 24, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    for (i = 0; i < 8; i++) {
        out[i] = combined[i] ^ combined[i + 8];
    }
    for (i = 0; i < 4; i++) {
        out[i] ^= combined[i + 0x10];
    }
    DNAS_END(func_L39_004D3160, 0, func_L39_004F7890);
    return 0;
}
/* localdecomp:end func_L39_004D3160 */

/* localdecomp:start func_L39_004D3408 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern void func_L39_004D2468(u8 *, s32, u8 *);
extern s32 func_L39_004D0C78(void);

/* dnas_digest_report: Combine the report and suffix digests in output for challenge processing.
 * Return zero. */
s32 func_L39_004D3408(u8 *report, u8 *output) {
    u8 full_digest[0x14];
    u8 suffix_digest[0x14];
    u8 *cursor;

    DNAS_BEGIN(func_L39_004D3408, 0, func_L39_004F7890);
    func_L39_004D2468(report, 0x100, full_digest);
    cursor = suffix_digest;
    func_L39_004D2468(report + 0x14, 0xEC, cursor);
    {
        s32 i;
        for (i = 0; i < 0x14; i++) {
            output[i] = cursor[i];
        }
    }
    {
        u8 *d = output + 0x14;
        u8 *p = full_digest;
        s32 i;
        for (i = 0; i < 0xC; i++) {
            d[i] = p[i];
        }
    }
    {
        u8 *d = full_digest;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = cursor;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3408, 0, func_L39_004F7890);
    return 0;
}
/* localdecomp:end func_L39_004D3408 */

/* localdecomp:start func_L39_004D3678 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D3010(u8 *);
extern s32 func_L39_004F88C8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L39_004D1FB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004D4478(u8 *, u32, u32 *, s32, u32, s32, s32);
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_00443B28[];
extern u8 D_L39_00453728[];
extern u8 D_L39_0046A098[];

/* dnas_read_challenge_record: Read the protected record from input using the supplied material.
 * Set output and output_size and return zero or -1. */
s32 func_L39_004D3678(u8 *input, u8 *material, u8 *output, u32 *output_size) {
    u8 msg[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L39_004D3678, 0, func_L39_004F7890);
    {
        u8 *d = D_L39_00443B28;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            d[i] = input[i];
        }
    }
    if (func_L39_004D3010(key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004F88C8(D_L39_00453728, 0x80, key, 0xA2, msg, 0x80, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (len != 0x70) {
        ret = -1;
        goto wipe;
    }
    {
        u8 *d = D_L39_00443B28;
        u8 *src = msg + 0x20;
        s32 i;
        for (i = 0; i < 0x50; i++) {
            d[i] = src[i];
        }
    }
    if (func_L39_004D1FB8((s32)D_L39_00443B28, (s32)msg, (s32)(msg + 8), (s32)(msg + 16), (s32)D_L39_00443B28, (s32)(msg + 24), 0x1F80) < 0) {
        ret = -1;
        goto wipe;
    }
    if (func_L39_004D4478(output, 0x400, output_size, (s32)(D_L39_00443B28 + 0xF800), 0x400, (s32)material, (s32)D_L39_0046A098) < 0) {
        ret = -1;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *q = D_L39_00443B28;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = msg;
        s32 i;
        for (i = 0; i < 0x80; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *q = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            q[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3678, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3678 */

LINKER_REMNANT("asm/levels", func_L39_004D3A18);

/* localdecomp:start func_L39_004D3A20 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);

/* dnas_compare_record: Compare length bytes of left and right for the record checks. Return -1,
 * zero or 1. */
s32 func_L39_004D3A20(u8 *left, u8 *right, u32 length) {
    s32 ret;
    u32 i;

    DNAS_BEGIN(func_L39_004D3A20, 0, func_L39_004F7890);
    for (i = 0; i < length; i++) {
        if (left[i] < right[i]) {
            ret = -1;
            goto end;
        }
        if (left[i] > right[i]) {
            ret = 1;
            goto end;
        }
    }
    ret = 0;
end:
    DNAS_END(func_L39_004D3A20, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3A20 */

/* localdecomp:start func_L39_004D3B58 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D1CA0(u8 *, u8 *, u8 *, s32);
extern void func_L39_004D2468(u8 *, s32, u8 *);
extern s32 func_L39_004F88C8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L39_004D3A20(u8 *, u8 *, u32);
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_0046A190[];
extern u8 D_L39_0046A198[];

/* dnas_verify_input_signature: Check the signed digest of input. Return 1 for a match, zero for
 * a mismatch or -1 for a processing error. */
s32 func_L39_004D3B58(u8 *input) {
    u8 hash[0x14];
    u8 sig[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;
    u8 *k;
    u8 *s;
    u8 *h;

    DNAS_BEGIN(func_L39_004D3B58, 0, func_L39_004F7890);
    k = key;
    h = hash;
    {
        u8 *src = D_L39_0046A198;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            k[i] = src[i];
        }
    }
    if (func_L39_004D1CA0(k, D_L39_0046A190, k, 6) < 0) {
        ret = -1;
        s = sig;
        goto wipe;
    }
    func_L39_004D2468(input, 0xFCC0, h);
    ret = -1;
    s = sig;
    if (func_L39_004F88C8(input + 0xFCC0, 0x80, k, 0xA2, s, 0x80, &len) < 0) {
        goto wipe;
    }
    if (len == 0x14) {
        ret = func_L39_004D3A20(hash, s, 0x14) == 0;
    }
wipe:
    {
        u8 *q = hash;
        s32 j;
        for (j = 0; j < 0x14; j++) {
            q[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        s32 j;
        for (j = 0; j < 0x80; j++) {
            s[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    {
        u32 j;
        for (j = 0; j < 0xA2; j++) {
            k[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3B58, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3B58 */

/* localdecomp:start func_L39_004D3E90 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern u8 D_L39_0046A170[];
extern s32 func_L39_004D3A20(u8 *, u8 *, u32);
extern s32 func_L39_004D3B58(u8 *);

/* dnas_validate_input: Check the input identification field and signature before device startup.
 * Return 1 for valid data, zero or a negative status otherwise. */
s32 func_L39_004D3E90(s32 input) {
    s32 ret;

    DNAS_BEGIN(func_L39_004D3E90, 0, func_L39_004F7890);
    ret = 0;
    if (func_L39_004D3A20((u8 *)input + 0xFC80, D_L39_0046A170, 0x20) == 0) {
        ret = func_L39_004D3B58((u8 *)input);
    }
    DNAS_END(func_L39_004D3E90, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3E90 */

/* localdecomp:start func_L39_004D3FA0 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);

/* dnas_input_type: Extract the format bits of input into out. Return zero for a supported type
 * or -1. */
s32 func_L39_004D3FA0(u8 *input, u8 *out) {
    s32 ret = -1;
    u8 type;

    DNAS_BEGIN(func_L39_004D3FA0, 0, func_L39_004F7890);
    type = input[0xFCA0] & 3;
    *out = type;
    if (type < 2) {
        ret = 0;
    }
    DNAS_END(func_L39_004D3FA0, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3FA0 */

/* localdecomp:start func_L39_004D40A8 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D3010(u8 *);
extern s32 func_L39_004F88C8(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 func_L39_004D1FB8(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L39_004D0C78(void);

/* dnas_extract_report_fields: Recover the 32-byte and 40-byte report fields from input into
 * short_field and long_field. Return zero or -1. */
s32 func_L39_004D40A8(u8 *input, u8 *short_field, u8 *long_field) {
    u8 message[0x80];
    u8 data[0x400];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L39_004D40A8, 0, func_L39_004F7890);
    {
        u8 *d = data;
        u8 *p = input;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            d[i] = p[i];
        }
    }
    ret = -1;
    if (func_L39_004D3010(key) >= 0
        && func_L39_004F88C8(input + 0xFC00, 0x80, key, 0xA2, message, 0x80, &len) >= 0
        && len == 0x70) {
        {
            u8 *d = data;
            u8 *p = message + 0x20;
            s32 i;
            for (i = 0; i < 0x50; i++) {
                d[i] = p[i];
            }
        }
        ret = -1;
        if (func_L39_004D1FB8((s32)data, (s32)message, (s32)(message + 8), (s32)(message + 0x10), (s32)data, (s32)(message + 0x18), 0x80) >= 0) {
            {
                u8 *d = long_field;
                u8 *p = data + 0x80;
                u32 i;
                for (i = 0; i < 0x28; i++) {
                    d[i] = p[i];
                }
            }
            {
                u8 *d = short_field;
                u8 *p = data + 0xA8;
                u32 i;
                for (i = 0; i < 0x20; i++) {
                    d[i] = p[i];
                }
            }
            ret = 0;
        }
    }
    {
        u8 *d = message;
        u32 i;
        for (i = 0; i < 0x80; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = data;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *d = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            d[i] = (u32)((f32)func_L39_004D0C78() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D40A8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D40A8 */

LINKER_REMNANT("asm/levels", func_L39_004D4440);
