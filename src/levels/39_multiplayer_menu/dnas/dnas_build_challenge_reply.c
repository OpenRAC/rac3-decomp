#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004D2AF8 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_read_challenge_data(s32, u8 *, u8 *, u8 *);
extern s32 dnas_digest_report(u8 *, u8 *);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_read_challenge_record(u8 *, u8 *, u8 *, u32 *);
extern s32 crypto_process_buffer_128(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_random(void);

/* dnas_build_challenge_reply: Build the reply from input, report and challenge. Write the
 * response and its tag. Return zero or -1. */
s32 dnas_build_challenge_reply(u8 *input, u8 *report, u8 *challenge, u8 *response, u8 *tag) {
    u8 challenge_data[16];
    u8 reply_block[128];
    u8 record[1024];
    u8 report_digest[32];
    u8 record_key[32];
    u32 record_size;
    u32 reply_size;
    s32 ret = -1;
    u32 i;
    u32 j;
    u32 k;
    u8 *challenge_block;
    u8 *wrapped_key;

    DNAS_BEGIN(func_L39_004D2AF8, 0, func_L39_004F7890);
    challenge_block = challenge + 0x20;
    wrapped_key = challenge + 0xA0;
    if (dnas_read_challenge_data(0x10000, input, challenge, challenge_data) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_digest_report(report, report_digest) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_triple_cbc_decrypt((s32)wrapped_key, (s32)report_digest, (s32)(report_digest + 8), (s32)(report_digest + 16), (s32)record_key, (s32)(report_digest + 24), 4) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_read_challenge_record(input, record_key, record, &record_size) < 0) {
        ret = -1;
        goto wipe;
    }
    if (crypto_process_buffer_128(challenge_block, 0x80, record, record_size, reply_block, 0x80, &reply_size) < 0) {
        ret = -1;
        goto wipe;
    }
    for (k = 0; k < 0x90; k++) {
        response[k] = 0;
    }
    {
        u8 *src = challenge_data;
        for (j = 0; j < 16; j++) {
            response[j] = src[j];
        }
    }
    {
        u8 *dst = response + 16;
        u8 *src = reply_block;
        for (j = 0; j < reply_size; j++) {
            dst[j] = src[j];
        }
    }
    {
        u8 *src = challenge_data;
        for (j = 0; j < 16; j++) {
            tag[j] = src[j];
        }
    }
    ret = 0;
wipe:
    {
        u8 *scrub = challenge_data;
        for (i = 0; i < 16; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = reply_block;
        for (i = 0; i < 128; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = record;
        for (i = 0; i < 1024; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = report_digest;
        for (i = 0; i < 32; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = record_key;
        for (i = 0; i < 32; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D2AF8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D2AF8 */

/* localdecomp:start func_L39_004D3010 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_des_decrypt(u8 *, u8 *, u8 *, s32);
extern u8 dnas_public_key_record_key[];
extern u8 dnas_public_key_record[];

/* copy_004D3010: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D3010(void *dst, void *src, u32 n) { u32 i; u8 *d = dst; u8 *s = src; for (i = 0; i < n; i++) d[i] = s[i]; }

/* dnas_prepare_public_key: Prepare the public key record in output for the input verification
 * routines. Return zero or -1. */
s32 dnas_prepare_public_key(u8 *output) {
    s32 ret;

    DNAS_BEGIN(func_L39_004D3010, 0, func_L39_004F7890);
    copy_004D3010(output, dnas_public_key_record, 0xA2);
    if (dnas_des_decrypt(output, dnas_public_key_record_key, output, 6) < 0) {
        ret = -1;
    } else if (dnas_des_decrypt(output + 0x8A, dnas_public_key_record_key, output + 0x8A, 3) < 0) {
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

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern void dnas_sha1(u8 *, s32, u8 *);

/* dnas_digest_regions: Digest the indicated input regions and fold the partial results into out.
 * Return zero. */
s32 dnas_digest_regions(s32 size, u8 *input, s32 selector, u32 lengths, u32 offsets, u8 *out) {
    u8 combined[0x14];
    u8 digest[0x14];
    u32 i;
    u32 offset;
    s32 divisor = 3;
    s32 quotient;

    DNAS_BEGIN(func_L39_004D3160, 0, func_L39_004F7890);
    {
        u8 *zero = combined;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            zero[j] = 0;
        }
    }
    {
        u8 *zero = digest;
        u32 j;
        for (j = 0; j < 0x14; j++) {
            zero[j] = 0;
        }
    }
    quotient = selector / divisor;
    offset = offsets & 0xFF;
    dnas_sha1(input + offset, lengths & 0xFF, digest);
    offset = (offsets >> 8) & 0xFF;
    dnas_sha1(input + offset, (lengths >> 8) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = (offsets >> 16) & 0xFF;
    dnas_sha1(input + offset, (lengths >> 16) & 0xFF, digest);
    for (i = 0; i < 0x14; i++) {
        combined[i] ^= digest[i];
    }
    offset = offsets >> 24;
    dnas_sha1(input + offset, lengths >> 24, digest);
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

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern void dnas_sha1(u8 *, s32, u8 *);
extern s32 dnas_random(void);

/* dnas_digest_report: Combine the report and suffix digests in output for challenge processing.
 * Return zero. */
s32 dnas_digest_report(u8 *report, u8 *output) {
    u8 full_digest[0x14];
    u8 suffix_digest[0x14];
    u8 *cursor;

    DNAS_BEGIN(func_L39_004D3408, 0, func_L39_004F7890);
    dnas_sha1(report, 0x100, full_digest);
    cursor = suffix_digest;
    dnas_sha1(report + 0x14, 0xEC, cursor);
    {
        s32 i;
        for (i = 0; i < 0x14; i++) {
            output[i] = cursor[i];
        }
    }
    {
        u8 *dst = output + 0x14;
        u8 *src = full_digest;
        s32 i;
        for (i = 0; i < 0xC; i++) {
            dst[i] = src[i];
        }
    }
    {
        u8 *dst = full_digest;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            dst[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *dst = cursor;
        s32 i;
        for (i = 0; i < 0x14; i++) {
            dst[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3408, 0, func_L39_004F7890);
    return 0;
}
/* localdecomp:end func_L39_004D3408 */

/* localdecomp:start func_L39_004D3678 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_prepare_public_key(u8 *);
extern s32 crypto_process_buffer_128(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_unpack_record(u8 *, u32, u32 *, s32, u32, s32, s32);
extern s32 dnas_random(void);
extern u8 dnas_input_scratch[];
extern u8 dnas_challenge_signature_block[];
extern u8 dnas_challenge_record_key[];

/* dnas_read_challenge_record: Read the protected record from input using the supplied material.
 * Set output and output_size and return zero or -1. */
s32 dnas_read_challenge_record(u8 *input, u8 *material, u8 *output, u32 *output_size) {
    u8 msg[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L39_004D3678, 0, func_L39_004F7890);
    {
        u8 *dst = dnas_input_scratch;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            dst[i] = input[i];
        }
    }
    if (dnas_prepare_public_key(key) < 0) {
        ret = -1;
        goto wipe;
    }
    if (crypto_process_buffer_128(dnas_challenge_signature_block, 0x80, key, 0xA2, msg, 0x80, &len) < 0) {
        ret = -1;
        goto wipe;
    }
    if (len != 0x70) {
        ret = -1;
        goto wipe;
    }
    {
        u8 *dst = dnas_input_scratch;
        u8 *src = msg + 0x20;
        s32 i;
        for (i = 0; i < 0x50; i++) {
            dst[i] = src[i];
        }
    }
    if (dnas_triple_cbc_decrypt((s32)dnas_input_scratch, (s32)msg, (s32)(msg + 8), (s32)(msg + 16), (s32)dnas_input_scratch, (s32)(msg + 24), 0x1F80) < 0) {
        ret = -1;
        goto wipe;
    }
    if (dnas_unpack_record(output, 0x400, output_size, (s32)(dnas_input_scratch + 0xF800), 0x400, (s32)material, (s32)dnas_challenge_record_key) < 0) {
        ret = -1;
        goto wipe;
    }
    ret = 0;
wipe:
    {
        u8 *scrub = dnas_input_scratch;
        s32 i;
        for (i = 0; i < 0x10000; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = msg;
        s32 i;
        for (i = 0; i < 0x80; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u8 *scrub = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3678, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3678 */

LINKER_REMNANT("asm/levels", func_L39_004D3A18);

/* localdecomp:start func_L39_004D3A20 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);

/* dnas_compare_record: Compare length bytes of left and right for the record checks. Return -1,
 * zero or 1. */
s32 dnas_compare_record(u8 *left, u8 *right, u32 length) {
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

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_des_decrypt(u8 *, u8 *, u8 *, s32);
extern void dnas_sha1(u8 *, s32, u8 *);
extern s32 crypto_process_buffer_128(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_compare_record(u8 *, u8 *, u32);
extern s32 dnas_random(void);
extern u8 dnas_verification_record_key[];
extern u8 dnas_verification_key_record[];

/* dnas_verify_input_signature: Check the signed digest of input. Return 1 for a match, zero for
 * a mismatch or -1 for a processing error. */
s32 dnas_verify_input_signature(u8 *input) {
    u8 hash[0x14];
    u8 recovered_buffer[0x80];
    u8 key[0xA2];
    u32 len;
    s32 ret;
    u8 *key_ptr;
    u8 *recovered;
    u8 *hash_ptr;

    DNAS_BEGIN(func_L39_004D3B58, 0, func_L39_004F7890);
    key_ptr = key;
    hash_ptr = hash;
    {
        u8 *src = dnas_verification_key_record;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            key_ptr[i] = src[i];
        }
    }
    if (dnas_des_decrypt(key_ptr, dnas_verification_record_key, key_ptr, 6) < 0) {
        ret = -1;
        recovered = recovered_buffer;
        goto wipe;
    }
    /* The 128-byte signature follows the 0xFCC0 bytes it covers. */
    dnas_sha1(input, 0xFCC0, hash_ptr);
    ret = -1;
    recovered = recovered_buffer;
    if (crypto_process_buffer_128(input + 0xFCC0, 0x80, key_ptr, 0xA2, recovered, 0x80, &len) < 0) {
        goto wipe;
    }
    if (len == 0x14) {
        ret = dnas_compare_record(hash, recovered, 0x14) == 0;
    }
wipe:
    {
        u8 *scrub = hash;
        s32 j;
        for (j = 0; j < 0x14; j++) {
            scrub[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        s32 j;
        for (j = 0; j < 0x80; j++) {
            recovered[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    {
        u32 j;
        for (j = 0; j < 0xA2; j++) {
            key_ptr[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D3B58, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3B58 */

/* localdecomp:start func_L39_004D3E90 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern u8 dnas_input_marker[];
extern s32 dnas_compare_record(u8 *, u8 *, u32);
extern s32 dnas_verify_input_signature(u8 *);

/* dnas_validate_input: Check the input identification field and signature before device startup.
 * Return 1 for valid data, zero or a negative status otherwise. */
s32 dnas_validate_input(s32 input) {
    s32 ret;

    DNAS_BEGIN(func_L39_004D3E90, 0, func_L39_004F7890);
    ret = 0;
    if (dnas_compare_record((u8 *)input + 0xFC80, dnas_input_marker, 0x20) == 0) {
        ret = dnas_verify_input_signature((u8 *)input);
    }
    DNAS_END(func_L39_004D3E90, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D3E90 */

/* localdecomp:start func_L39_004D3FA0 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);

/* dnas_input_type: Extract the format bits of input into out. Return zero for a supported type
 * or -1. */
s32 dnas_input_type(u8 *input, u8 *out) {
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

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_prepare_public_key(u8 *);
extern s32 crypto_process_buffer_128(u8 *, s32, u8 *, u32, u8 *, s32, u32 *);
extern s32 dnas_triple_cbc_decrypt(s32, s32, s32, s32, s32, s32, s32);
extern s32 dnas_random(void);

/* dnas_extract_report_fields: Recover the 32-byte and 40-byte report fields from input into
 * short_field and long_field. Return zero or -1. */
s32 dnas_extract_report_fields(u8 *input, u8 *short_field, u8 *long_field) {
    u8 message[0x80];
    u8 data[0x400];
    u8 key[0xA2];
    u32 len;
    s32 ret;

    DNAS_BEGIN(func_L39_004D40A8, 0, func_L39_004F7890);
    {
        u8 *dst = data;
        u8 *src = input;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            dst[i] = src[i];
        }
    }
    ret = -1;
    if (dnas_prepare_public_key(key) >= 0
        && crypto_process_buffer_128(input + 0xFC00, 0x80, key, 0xA2, message, 0x80, &len) >= 0
        && len == 0x70) {
        {
            u8 *dst = data;
            u8 *src = message + 0x20;
            s32 i;
            for (i = 0; i < 0x50; i++) {
                dst[i] = src[i];
            }
        }
        ret = -1;
        if (dnas_triple_cbc_decrypt((s32)data, (s32)message, (s32)(message + 8), (s32)(message + 0x10), (s32)data, (s32)(message + 0x18), 0x80) >= 0) {
            {
                u8 *dst = long_field;
                u8 *src = data + 0x80;
                u32 i;
                for (i = 0; i < 0x28; i++) {
                    dst[i] = src[i];
                }
            }
            {
                u8 *dst = short_field;
                u8 *src = data + 0xA8;
                u32 i;
                for (i = 0; i < 0x20; i++) {
                    dst[i] = src[i];
                }
            }
            ret = 0;
        }
    }
    {
        u8 *dst = message;
        u32 i;
        for (i = 0; i < 0x80; i++) {
            dst[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *dst = data;
        u32 i;
        for (i = 0; i < 0x400; i++) {
            dst[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    {
        u8 *dst = key;
        u32 i;
        for (i = 0; i < 0xA2; i++) {
            dst[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
    }
    DNAS_END(func_L39_004D40A8, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D40A8 */

LINKER_REMNANT("asm/levels", func_L39_004D4440);
