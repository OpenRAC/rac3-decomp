#include "common.h"

/* localdecomp:start func_L39_004ECE38 */
extern void *func_L39_004DBA08(void);
extern s32 func_L39_004ECD80(u8 *);
extern s32 func_L39_004ECDC8(void *);
extern const s32 D_L39_0046D4B0[16];
extern const unsigned long D_L39_004778B0[8][64];

/* from OpenSSL's set_key.c des_set_key */
/* des_set_key: Build the 16-round DES schedule from key. Return zero on success or, when
 * checking is enabled, -1 for parity or -2 for a listed weak key. */
s32 func_L39_004ECE38(u8 *key, unsigned long *schedule) {
    unsigned long left, right, permuted, selected, pair;
    u8 *cursor;
    unsigned long *round_keys;
    s32 round;

    if (*(s32 *)((u8 *)func_L39_004DBA08() + 0x1C)) {
        if (!func_L39_004ECD80(key))
            return -1;
        if (func_L39_004ECDC8(key))
            return -2;
    }

    round_keys = schedule;
    cursor = key;

    left = (unsigned long)(*(cursor++));
    left |= ((unsigned long)(*(cursor++))) << 8;
    left |= ((unsigned long)(*(cursor++))) << 16;
    left |= ((unsigned long)(*(cursor++))) << 24;
    right = (unsigned long)(*(cursor++));
    right |= ((unsigned long)(*(cursor++))) << 8;
    right |= ((unsigned long)(*(cursor++))) << 16;
    right |= ((unsigned long)(*(cursor++))) << 24;

    permuted = ((right >> 4) ^ left) & 0x0f0f0f0fL; left ^= permuted; right ^= (permuted << 4);
    permuted = ((left << 18) ^ left) & 0xcccc0000L; left = left ^ permuted ^ (permuted >> 18);
    permuted = ((right << 18) ^ right) & 0xcccc0000L; right = right ^ permuted ^ (permuted >> 18);
    permuted = ((right >> 1) ^ left) & 0x55555555L; left ^= permuted; right ^= (permuted << 1);
    permuted = ((left >> 8) ^ right) & 0x00ff00ffL; right ^= permuted; left ^= (permuted << 8);
    permuted = ((right >> 1) ^ left) & 0x55555555L; left ^= permuted; right ^= (permuted << 1);
    right = (((right & 0x000000ffL) << 16) | (right & 0x0000ff00L) |
         ((right & 0x00ff0000L) >> 16) | ((left & 0xf0000000L) >> 4));
    left &= 0x0fffffffL;

    for (round = 0; round < 16; round++) {
        if (D_L39_0046D4B0[round]) {
            left = ((left >> 2) | (left << 26)); right = ((right >> 2) | (right << 26));
        } else {
            left = ((left >> 1) | (left << 27)); right = ((right >> 1) | (right << 27));
        }
        left &= 0x0fffffffL;
        right &= 0x0fffffffL;
        selected = D_L39_004778B0[0][(left) & 0x3f] |
            D_L39_004778B0[1][((left >> 6) & 0x03) | ((left >> 7) & 0x3c)] |
            D_L39_004778B0[2][((left >> 13) & 0x0f) | ((left >> 14) & 0x30)] |
            D_L39_004778B0[3][((left >> 20) & 0x01) | ((left >> 21) & 0x06) | ((left >> 22) & 0x38)];
        permuted = D_L39_004778B0[4][(right) & 0x3f] |
            D_L39_004778B0[5][((right >> 7) & 0x03) | ((right >> 8) & 0x3c)] |
            D_L39_004778B0[6][(right >> 15) & 0x3f] |
            D_L39_004778B0[7][((right >> 21) & 0x0f) | ((right >> 22) & 0x30)];

        pair = ((permuted << 16) | (selected & 0x0000ffffL)) & 0xffffffffL;
        *(round_keys++) = (((pair) >> (30)) + ((pair) << (32 - (30)))) & 0xffffffffL;

        pair = ((selected >> 16) | (permuted & 0xffff0000L));
        *(round_keys++) = (((pair) >> (26)) + ((pair) << (32 - (26)))) & 0xffffffffL;
    }
    return 0;
}
/* localdecomp:end func_L39_004ECE38 */

LINKER_REMNANT("asm/levels", func_L39_004ED220);

/* localdecomp:start func_L39_004ED228 */
/* OpenSSL 0.9.4's DSA_verify (dsa_vrf.c, public source) */
typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004ED228;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} AS_004ED228;

typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} AC_004ED228;

typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BN_004ED228 *p;
    BN_004ED228 *q;
    BN_004ED228 *g;
    BN_004ED228 *pub_key;
    BN_004ED228 *priv_key;
    BN_004ED228 *kinv;
    BN_004ED228 *r;
    s32 flags;
    void *method_mont_p;
} DSA_004ED228;

extern void *func_L39_004FC3C8(void);
extern void func_L39_004FC370_004ED228(BN_004ED228 *);
extern s32 func_L39_004FA2A8_004ED228(AC_004ED228 *, long *);
extern void *func_L39_004F94F0_004ED228(AS_004ED228 **, u8 **, long);
extern BN_004ED228 *func_L39_004FC780_004ED228(u8 *, s32, BN_004ED228 *);
extern s32 func_L39_004FA228_004ED228(AC_004ED228 *);
extern void *func_L39_004FCF40(void);
extern s32 func_L39_004FFBB0_004ED228(void *, BN_004ED228 *, void *);
extern BN_004ED228 *func_L39_004FBF10_004ED228(BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, void *);
extern s32 func_L39_004FFAF0_004ED228(BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, void *);
extern s32 func_L39_004FE728_004ED228(BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, void *, void *);
extern s32 func_L39_004FBED8_004ED228(BN_004ED228 *, BN_004ED228 *, BN_004ED228 *, void *);
extern s32 func_L39_004FC960_004ED228(BN_004ED228 *, BN_004ED228 *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004FC228_004ED228(BN_004ED228 *);
extern void func_L39_004FC448(void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* DSA_verify: Check siglen bytes of DER signature in sigbuf against dgst of dgst_len bytes using
 * dsa. Return 1 for a match or zero on failure. Type is unused. */
s32 func_L39_004ED228(s32 type, u8 *dgst, s32 dgst_len, u8 *sigbuf, s32 siglen, DSA_004ED228 *dsa) {
    long length = siglen;
    AC_004ED228 reader;
    void *ctx;
    BN_004ED228 u1, u2, sig_r, product;
    AS_004ED228 *integer = 0;
    void *mont;
    s32 valid = 0;

    ctx = func_L39_004FC3C8();
    if (ctx == 0) goto err;

    func_L39_004FC370_004ED228(&u1);
    func_L39_004FC370_004ED228(&u2);
    func_L39_004FC370_004ED228(&sig_r);
    func_L39_004FC370_004ED228(&product);

    reader.p = sigbuf;
    reader.max = (length == 0) ? 0 : (reader.p + length);
    if (!func_L39_004FA2A8_004ED228(&reader, &length)) { reader.line = 57; goto err; }
    reader.q = reader.p;
    if (func_L39_004F94F0_004ED228(&integer, &reader.p, reader.slen) == 0) { reader.line = 58; goto err; }
    reader.slen -= (reader.p - reader.q);
    if (func_L39_004FC780_004ED228(integer->data, integer->length, &sig_r) == 0) goto err_bn;
    reader.q = reader.p;
    if (func_L39_004F94F0_004ED228(&integer, &reader.p, reader.slen) == 0) { reader.line = 61; goto err; }
    reader.slen -= (reader.p - reader.q);
    if (func_L39_004FC780_004ED228(integer->data, integer->length, &u1) == 0) goto err_bn;
    if (!func_L39_004FA228_004ED228(&reader)) goto err;

    if (dsa->method_mont_p == 0 && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = func_L39_004FCF40()) != 0)
            if (!func_L39_004FFBB0_004ED228(dsa->method_mont_p, dsa->p, ctx)) goto err;
    }
    mont = dsa->method_mont_p;

    /* u1 holds the signature's s here, so u2 becomes its inverse mod q; u1 is then reused for
       the digest. */
    if (func_L39_004FBF10_004ED228(&u2, &u1, dsa->q, ctx) == 0) goto err_bn;
    if (func_L39_004FC780_004ED228(dgst, dgst_len, &u1) == 0) goto err_bn;
    if (!func_L39_004FFAF0_004ED228(&u1, &u1, &u2, dsa->q, ctx)) goto err_bn;
    if (!func_L39_004FFAF0_004ED228(&u2, &sig_r, &u2, dsa->q, ctx)) goto err_bn;
    if (!func_L39_004FE728_004ED228(&product, dsa->g, &u1, dsa->pub_key, &u2, dsa->p, ctx, mont)) goto err_bn;
    if (!func_L39_004FBED8_004ED228(&u1, &product, dsa->q, ctx)) goto err_bn;
    valid = func_L39_004FC960_004ED228(&u1, &sig_r) == 0;
    if (0) {
err:
        func_L39_004BC6C8(10, 0x6C, reader.error, 0, 0);
    }
    if (0) {
err_bn:
        func_L39_004BC6C8(10, 0x6C, 0x803, 0, 0);
    }
    if (integer != 0) func_L39_004FA4E8(integer);
    func_L39_004FC228_004ED228(&sig_r);
    func_L39_004FC228_004ED228(&u1);
    func_L39_004FC228_004ED228(&u2);
    func_L39_004FC228_004ED228(&product);
    if (ctx != 0) func_L39_004FC448(ctx);
    return valid;
}
/* localdecomp:end func_L39_004ED228 */

/* localdecomp:start func_L39_004ED578 */
/* OpenSSL's RSA_sign_ASN1_OCTET_STRING (rsa_saos.c, public source) */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} OS_004ED578;

extern s32 func_L39_004FAC48(OS_004ED578 *, u8 **);
extern s32 func_L39_004EA5A8(void *);
extern s32 func_L39_004EA938(s32, u8 *, u8 *, void *, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);

/* RSA_sign_ASN1_OCTET_STRING: Encode m_len bytes at m as an octet string and sign with rsa.
 * Write sigret and siglen and return 1 on success or zero on failure. Type is unused. */
s32 func_L39_004ED578(s32 type, u8 *m, u32 m_len, u8 *sigret, u32 *siglen, void *rsa) {
    OS_004ED578 octets;
    s32 length, width, ok = 0;
    u8 *cursor, *encoded;

    octets.type = 4;
    octets.length = m_len;
    octets.data = m;

    length = func_L39_004FAC48(&octets, 0);
    width = func_L39_004EA5A8(rsa);
    if ((length - 1) > width) {
        func_L39_004BC6C8(4, 0x80, 0x6F, 0, 0);
        return 0;
    }
    encoded = func_L39_004BEED8((u32)width + 1);
    if (encoded == 0) {
        func_L39_004BC6C8(4, 0x80, 0x21, 0, 0);
        return 0;
    }
    cursor = encoded;
    func_L39_004FAC48(&octets, &cursor);
    length = func_L39_004EA938(length, encoded, sigret, rsa, 1);
    if (length > 0) {
        *siglen = length;
        ok = 1;
    }
    func_0011D534(encoded, 0, (u32)width + 1);
    func_L39_004BEF28(encoded);
    return ok;
}
/* localdecomp:end func_L39_004ED578 */

/* localdecomp:start func_L39_004ED6A8 */
/* OpenSSL's RSA_verify_ASN1_OCTET_STRING */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} OS_004ED6A8;

extern s32 func_L39_004EA5A8(void *);
extern s32 func_L39_004EA9D0(s32, u8 *, u8 *, void *, s32);
extern void *func_L39_004FAC68(void *, u8 **, s32);
extern void func_L39_004FA4E8(void *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_0011D2EC(void *, void *, s32);

/* RSA_verify_ASN1_OCTET_STRING: Check siglen bytes in sigbuf with rsa and compare the decoded
 * octets with m_len bytes of m. Return 1 for a match or zero otherwise. Dtype is unused. */
s32 func_L39_004ED6A8(s32 dtype, u8 *m, u32 m_len, u8 *sigbuf, u32 siglen, void *rsa) {
    s32 length;
    s32 valid = 0;
    u8 *cursor;
    u8 *decoded;
    OS_004ED6A8 *octets = 0;

    if (siglen != func_L39_004EA5A8(rsa)) {
        func_L39_004BC6C8(4, 0x81, 0x75, 0, 0);
        return 0;
    }

    decoded = func_L39_004BEED8(siglen);
    if (decoded == 0) {
        func_L39_004BC6C8(4, 0x81, 0x21, 0, 0);
        goto err;
    }
    length = func_L39_004EA9D0(siglen, sigbuf, decoded, rsa, 1);

    if (length <= 0) {
        goto err;
    }

    cursor = decoded;
    octets = func_L39_004FAC68(0, &cursor, length);
    if (octets == 0) {
        goto err;
    }

    if ((u32)octets->length != m_len || func_0011D2EC(m, octets->data, m_len) != 0) {
        func_L39_004BC6C8(4, 0x81, 0x67, 0, 0);
    } else {
        valid = 1;
    }
err:
    if (octets != 0) {
        func_L39_004FA4E8(octets);
    }
    func_0011D534(decoded, 0, siglen);
    func_L39_004BEF28(decoded);
    return valid;
}
/* localdecomp:end func_L39_004ED6A8 */

/* localdecomp:start func_L39_004ED810 */
/* sha1_set_block_callback: Store callback in the context slot at 0xBC used by the block routine.
 * Return zero. */
s32 func_L39_004ED810(u8 *ctx, s32 callback) {
    *(s32 *)(ctx + 0xBC) = callback;
    return 0;
}
/* localdecomp:end func_L39_004ED810 */

/* localdecomp:start func_L39_004ED820 */
extern s32 func_L39_004EDE58();

typedef struct {
    u64 h[5];
    u64 count_low;
    u64 count_high;
    u8 pad[0xB8 - 0x38];
    s32 num;
    s32 (*block)();
} Sha1InitView_004ED820;

/* sha1_init: Initialize the five SHA-1 chaining words in ctx, reset the length counters and
 * select the block routine. */
void func_L39_004ED820(Sha1InitView_004ED820 *ctx) {
    ctx->h[0] = 0x67452301;
    ctx->h[1] = 0xEFCDAB89;
    ctx->h[2] = 0x98BADCFE;
    ctx->h[3] = 0x10325476;
    ctx->h[4] = 0xC3D2E1F0;
    ctx->count_low = 0;
    ctx->count_high = 0;
    ctx->num = 0;
    ctx->block = func_L39_004EDE58;
}
/* localdecomp:end func_L39_004ED820 */

/* localdecomp:start func_L39_004ED888 */
/* OpenSSL 0.9.x SHA1_Update (sha_dgst.c, public source); ULONG is u64.
   The main block loop's pointer choice comes from a read past the end of reg_single_usage in the
   2.9-ee cc1 (loop.c combine_givs), which tools/ee29.py gives its result on Windows on every host
   (fixed_cc1). Where that array ends depends on the function's pseudo count: `p[sw] = l; sw++;`
   (two fewer temporaries than `p[sw++] = l;`) puts it where retail's was. */
typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} Sha1UpdateView_004ED888;

#define c2nl_004ED888(c, l) (l = (((u64)(*((c)++))) << 24), \
                             l |= (((u64)(*((c)++))) << 16), \
                             l |= (((u64)(*((c)++))) << 8), \
                             l |= (((u64)(*((c)++)))))

/* SHA1_Update: Add len bytes from data to the SHA-1 count of ctx. Process complete blocks and
 * keep any partial word for the next call. */
void func_L39_004ED888(Sha1UpdateView_004ED888 *ctx, u8 *data, u64 len) {
    u64 *words;
    s32 end_word, end_byte, start_word, start_byte;
    u64 word;

    if (len == 0)
        return;

    word = (ctx->Nl + (len << 3)) & 0xffffffff;
    if (word < ctx->Nl)
        ctx->Nh++;
    ctx->Nh += (len >> 29);
    ctx->Nl = word;

    if (ctx->num != 0) {
        words = ctx->data;
        start_word = ctx->num >> 2;
        start_byte = ctx->num & 0x03;

        if ((ctx->num + len) >= 64) {
            word = words[start_word];
            switch (start_byte) {
            case 0: word = ((u64)(*(data++))) << 24;
            case 1: word |= ((u64)(*(data++))) << 16;
            case 2: word |= ((u64)(*(data++))) << 8;
            case 3: word |= ((u64)(*(data++)));
            }
            words[start_word] = word;
            start_word++;
            for (; start_word < 16; start_word++) {
                c2nl_004ED888(data, word);
                words[start_word] = word;
            }
            len -= (64 - ctx->num);

            ctx->block(ctx, words, 64);
            ctx->num = 0;
        } else {
            ctx->num += (s32)len;
            if ((start_byte + len) < 4) {
                word = words[start_word];
                switch (start_byte) {
                case 0: word = ((u64)(*(data++))) << 24;
                    if (--len == 0) break;
                case 1: word |= ((u64)(*(data++))) << 16;
                    if (--len == 0) break;
                case 2: word |= ((u64)(*(data++))) << 8;
                }
                words[start_word] = word;
            } else {
                end_word = (ctx->num >> 2);
                end_byte = (ctx->num & 0x03);
                word = words[start_word];
                switch (start_byte) {
                case 0: word = ((u64)(*(data++))) << 24;
                case 1: word |= ((u64)(*(data++))) << 16;
                case 2: word |= ((u64)(*(data++))) << 8;
                case 3: word |= ((u64)(*(data++)));
                }
                words[start_word] = word;
                start_word++;
                for (; start_word < end_word; start_word++) {
                    c2nl_004ED888(data, word);
                    words[start_word] = word;
                }
                if (end_byte) {
                    word = 0;
                    data += end_byte;
                    switch (end_byte) {
                    case 3: word = ((u64)(*(--data))) << 8;
                    case 2: word |= ((u64)(*(--data))) << 16;
                    case 1: word |= ((u64)(*(--data))) << 24;
                    }
                    words[start_word] = word;
                }
            }
            return;
        }
    }

    words = ctx->data;
    while (len >= 64) {
        for (start_word = 16 / 4; start_word; start_word--) {
            c2nl_004ED888(data, word); *(words++) = word;
            c2nl_004ED888(data, word); *(words++) = word;
            c2nl_004ED888(data, word); *(words++) = word;
            c2nl_004ED888(data, word); *(words++) = word;
        }
        words = ctx->data;
        ctx->block(ctx, words, 64);
        len -= 64;
    }
    end_byte = (s32)len;
    ctx->num = end_byte;
    end_word = (end_byte >> 2);
    end_byte &= 0x03;

    for (start_word = 0; start_word < end_word; start_word++) {
        c2nl_004ED888(data, word);
        words[start_word] = word;
    }
    word = 0;
    data += end_byte;
    switch (end_byte) {
    case 3: word = ((u64)(*(--data))) << 8;
    case 2: word |= ((u64)(*(--data))) << 16;
    case 1: word |= ((u64)(*(--data))) << 24;
    }
    words[start_word] = word;
}
/* localdecomp:end func_L39_004ED888 */

LINKER_REMNANT("asm/levels", func_L39_004EDE50);

/* localdecomp:start func_L39_004EDE58 */
/* OpenSSL 0.9.x sha1_block (sha1dgst.c), rolled into loops; ULONG is u64,
 * ROTATE(a, n) written out as ((a << n) | ((a & 0xffffffff) >> (32 - n))) */
typedef struct {
    u64 h0, h1, h2, h3, h4;
} SHA_004EDE58;

/* sha1_block: Process the full SHA-1 blocks in words for the supplied byte count and update the
 * five chaining words of ctx. */
s32 func_L39_004EDE58(SHA_004EDE58 *ctx, u64 *words, s32 bytes) {
    u64 start_a, start_b, start_c, start_d, start_e, mixed;
    u64 a, b, c, d, e;
    u64 schedule[16];
    u64 *word0_source, *word2_source, *word8_source;
    s32 round;

    start_a = a = ctx->h0;
    start_b = b = ctx->h1;
    start_c = c = ctx->h2;
    start_d = d = ctx->h3;
    start_e = e = ctx->h4;

    for (;;) {
        for (round = 0; round < 16; round++) {
            mixed = words[round] + e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = mixed;
        }
        word0_source = words;
        for (round = 16; round < 20; round++) {
            if (round == 19) word0_source = schedule;
            mixed = words[round & 15] ^ words[(round + 2) & 15] ^ words[(round + 8) & 15] ^ word0_source[(round + 13) & 15];
            schedule[round & 15] = mixed = ((mixed << 1) | ((mixed & 0xffffffff) >> 31));
            mixed += e + 0x5A827999 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (((c ^ d) & b) ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = mixed;
        }
        /* The message schedule is built in place: each term is read from the input block until
           that slot has been rewritten, then from schedule. */
        word0_source = word2_source = word8_source = words;
        for (round = 20; round < 40; round++) {
            if (round == 24) word8_source = schedule;
            if (round == 30) word2_source = schedule;
            if (round == 32) word0_source = schedule;
            mixed = word0_source[round & 15] ^ word2_source[(round + 2) & 15] ^ word8_source[(round + 8) & 15] ^ schedule[(round + 13) & 15];
            schedule[round & 15] = mixed = ((mixed << 1) | ((mixed & 0xffffffff) >> 31));
            mixed += e + 0x6ED9EBA1 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (b ^ c ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = mixed;
        }
        for (round = 40; round < 60; round++) {
            mixed = schedule[round & 15] ^ schedule[(round + 2) & 15] ^ schedule[(round + 8) & 15] ^ schedule[(round + 13) & 15];
            schedule[round & 15] = mixed = ((mixed << 1) | ((mixed & 0xffffffff) >> 31));
            mixed += e + 0x8F1BBCDC + ((a << 5) | ((a & 0xffffffff) >> 27)) + ((b & c) | ((b | c) & d));
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = mixed;
        }
        for (round = 60; round < 80; round++) {
            mixed = schedule[round & 15] ^ schedule[(round + 2) & 15] ^ schedule[(round + 8) & 15] ^ schedule[(round + 13) & 15];
            schedule[round & 15] = mixed = ((mixed << 1) | ((mixed & 0xffffffff) >> 31));
            mixed = schedule[round & 15] + e + 0xCA62C1D6 + ((a << 5) | ((a & 0xffffffff) >> 27)) + (b ^ c ^ d);
            b = ((b << 30) | ((b & 0xffffffff) >> 2)); e = d; d = c; c = b; b = a; a = mixed;
        }

        ctx->h0 = (start_a + a) & 0xffffffff;
        ctx->h1 = (start_b + b) & 0xffffffff;
        ctx->h2 = (start_c + c) & 0xffffffff;
        ctx->h3 = (start_d + d) & 0xffffffff;
        ctx->h4 = (start_e + e) & 0xffffffff;
        bytes -= 64;
        if (bytes <= 0) break;
        start_a = a = ctx->h0;
        start_b = b = ctx->h1;
        start_c = c = ctx->h2;
        start_d = d = ctx->h3;
        start_e = e = ctx->h4;
        words += 16;
    }
}
/* localdecomp:end func_L39_004EDE58 */

/* localdecomp:start func_L39_004EE378 */
/* OpenSSL 0.9.x SHA1_Final (sha_dgst.c, public source) */
typedef struct {
    u64 h0, h1, h2, h3, h4;
    u64 Nl, Nh;
    u64 data[16];
    s32 num;
    void (*block)();
} Sha1FinalView_004EE378;

extern u8 D_L39_0046D4F8[];

/* SHA1_Final: Pad the remaining data of ctx, append its bit count and serialize the 20-byte
 * SHA-1 digest into md. */
void func_L39_004EE378(u8 *md, Sha1FinalView_004EE378 *ctx) {
    s32 index, used;
    u64 word;
    u64 *words;
    u8 *cursor = D_L39_0046D4F8;

    words = ctx->data;
    used = ctx->num;
    index = used >> 2;
    word = words[index];
    switch (used & 3) {
    case 0: word = ((u64)(*(cursor++))) << 24;
    case 1: word |= ((u64)(*(cursor++))) << 16;
    case 2: word |= ((u64)(*(cursor++))) << 8;
    case 3: word |= ((u64)(*(cursor++)));
    }
    words[index] = word;
    index++;
    if (ctx->num >= 56) {
        for (; index < 16; index++)
            words[index] = 0;
        ctx->block(ctx, words, 64);
        index = 0;
    }
    for (; index < 14; index++)
        words[index] = 0;
    words[14] = ctx->Nh;
    words[15] = ctx->Nl;
    ctx->block(ctx, words, 64);
    cursor = md;
    word = ctx->h0; *(cursor++) = (u8)((word >> 24) & 0xff); *(cursor++) = (u8)((word >> 16) & 0xff); *(cursor++) = (u8)((word >> 8) & 0xff); *(cursor++) = (u8)(word & 0xff);
    word = ctx->h1; *(cursor++) = (u8)((word >> 24) & 0xff); *(cursor++) = (u8)((word >> 16) & 0xff); *(cursor++) = (u8)((word >> 8) & 0xff); *(cursor++) = (u8)(word & 0xff);
    word = ctx->h2; *(cursor++) = (u8)((word >> 24) & 0xff); *(cursor++) = (u8)((word >> 16) & 0xff); *(cursor++) = (u8)((word >> 8) & 0xff); *(cursor++) = (u8)(word & 0xff);
    word = ctx->h3; *(cursor++) = (u8)((word >> 24) & 0xff); *(cursor++) = (u8)((word >> 16) & 0xff); *(cursor++) = (u8)((word >> 8) & 0xff); *(cursor++) = (u8)(word & 0xff);
    word = ctx->h4; *(cursor++) = (u8)((word >> 24) & 0xff); *(cursor++) = (u8)((word >> 16) & 0xff); *(cursor++) = (u8)((word >> 8) & 0xff); *(cursor++) = (u8)(word & 0xff);
    ctx->num = 0;
}
/* localdecomp:end func_L39_004EE378 */

/* localdecomp:start func_L39_004EE670 */
/* SSLeay's DSA_sign (dsa_sign.c, public source), with the BIGNUMs and the BN_CTX on the stack */
typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004EE670;

typedef struct {
    u8 pad[0x110];
} CTX_004EE670;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} AI_004EE670;

typedef struct {
    u8 pad0[0x10];
    BN_004EE670 *q;
    u8 pad14[0x1C - 0x14];
    BN_004EE670 *priv_key;
    BN_004EE670 *kinv;
    BN_004EE670 *r;
} DSA_004EE670;

extern void func_L39_004FC410(CTX_004EE670 *);
extern void func_L39_004FC370_004EE670(BN_004EE670 *);
extern s32 func_L39_004FC158_004EE670(BN_004EE670 *);
extern s32 func_L39_004DD8B0(DSA_004EE670 *, CTX_004EE670 *, BN_004EE670 **, BN_004EE670 **);
extern BN_004EE670 *func_L39_004FC780(u8 *, s32, BN_004EE670 *);
extern s32 func_L39_004FFAF0(BN_004EE670 *, BN_004EE670 *, BN_004EE670 *, BN_004EE670 *, CTX_004EE670 *);
extern s32 func_L39_004FB9A0_004EE670(BN_004EE670 *, BN_004EE670 *, BN_004EE670 *);
extern s32 func_L39_004FC9D0(void *, void *);
extern s32 func_L39_004FBDA0_004EE670(BN_004EE670 *, BN_004EE670 *, BN_004EE670 *);
extern s32 func_L39_004FC8C0_004EE670(BN_004EE670 *, u8 *);
extern s32 func_L39_004F9340(AI_004EE670 *, u8 **);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);
extern void func_L39_004FC448(void *);
extern void func_L39_004FC1A0(void *);

/* DSA_sign: Sign dlen bytes at dgst using dsa and encode both signature integers in sig. Set
 * siglen and return 1 on success or zero on failure. Type is unused. */
s32 func_L39_004EE670(s32 type, u8 *dgst, s32 dlen, u8 *sig, u32 *siglen, DSA_004EE670 *dsa) {
    CTX_004EE670 ctx;
    BN_004EE670 message;
    BN_004EE670 product;
    BN_004EE670 sig_s;
    u8 rbuf[64];
    u8 sbuf[64];
    AI_004EE670 r_integer;
    AI_004EE670 s_integer;
    BN_004EE670 *kinv;
    BN_004EE670 *sig_r;
    u8 *cursor;
    s32 size, ok = 0, reason = 0x803;
    long length;

    sig_r = 0;
    kinv = 0;
    func_L39_004FC410(&ctx);
    func_L39_004FC370_004EE670(&message);
    func_L39_004FC370_004EE670(&product);
    func_L39_004FC370_004EE670(&sig_s);

    size = (func_L39_004FC158_004EE670(dsa->q) + 7) / 8;
    if (dlen > size || dlen > 52) {
        reason = 100;
        goto err;
    }

    if (dsa->kinv == 0 || dsa->r == 0) {
        if (!func_L39_004DD8B0(dsa, &ctx, &kinv, &sig_r)) {
            goto err;
        }
    } else {
        kinv = dsa->kinv;
        dsa->kinv = 0;
        sig_r = dsa->r;
        dsa->r = 0;
    }

    if (func_L39_004FC780(dgst, dlen, &message) == 0) goto err;
    if (!func_L39_004FFAF0(&product, dsa->priv_key, sig_r, dsa->q, &ctx)) goto err;
    if (!func_L39_004FB9A0_004EE670(&sig_s, &product, &message)) goto err;
    if (func_L39_004FC9D0(&sig_s, dsa->q) > 0) {
        func_L39_004FBDA0_004EE670(&sig_s, &sig_s, dsa->q);
    }
    if (!func_L39_004FFAF0(&sig_s, &sig_s, kinv, dsa->q, &ctx)) goto err;

    r_integer.data = rbuf;
    r_integer.type = 2;
    r_integer.length = func_L39_004FC8C0_004EE670(sig_r, r_integer.data);
    s_integer.data = sbuf;
    s_integer.type = 2;
    s_integer.length = func_L39_004FC8C0_004EE670(&sig_s, s_integer.data);

    length = func_L39_004F9340(&r_integer, 0);
    length += func_L39_004F9340(&s_integer, 0);

    cursor = sig;
    func_L39_004F9FF8(&cursor, 1, length, 16, 0);
    func_L39_004F9340(&r_integer, &cursor);
    func_L39_004F9340(&s_integer, &cursor);
    *siglen = cursor - sig;
    ok = 1;
    goto done;
err:
    func_L39_004BC6C8(10, 0x69, reason, 0, 0);
done:
    func_L39_004FC448(&ctx);
    if (kinv != 0) func_L39_004FC1A0(kinv);
    if (sig_r != 0) func_L39_004FC1A0(sig_r);
    func_L39_004FC1A0(&message);
    func_L39_004FC1A0(&product);
    func_L39_004FC1A0(&sig_s);
    return ok;
}
/* localdecomp:end func_L39_004EE670 */

/* localdecomp:start func_L39_004EE958 */
typedef struct {
    u64 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004EE958;

typedef struct {
    u8 _p0[0xC];
    BN_004EE958 *p;
    BN_004EE958 *q;
    BN_004EE958 *g;
    u8 _p18[0x28 - 0x18];
    s32 flags;
    void *method_mont_p;
} DSA_004EE958;

extern void *func_L39_004FC3C8(void);
extern void *func_L39_004FCF40(void);
extern s32 func_L39_004FFBB0(void *, BN_004EE958 *, void *);
extern void func_L39_004FC370_004EE958(BN_004EE958 *);
extern BN_004EE958 *func_L39_004FC380_004EE958(void);
extern void *func_L39_004E5090(void);
extern s32 func_L39_004FC158_004EE958(BN_004EE958 *);
extern s32 func_L39_004FFD58(void *, void *, s32, s32, s32);
extern s32 func_L39_004FC9D0(void *, void *);
extern s32 func_L39_004FBDA0_004EE958(BN_004EE958 *, BN_004EE958 *, BN_004EE958 *);
extern s32 func_L39_004FECA0(BN_004EE958 *, BN_004EE958 *, BN_004EE958 *, BN_004EE958 *, void *, void *);
extern s32 func_L39_004FBED8(void *, void *, s32, void *);
extern BN_004EE958 *func_L39_004FBF10(BN_004EE958 *, BN_004EE958 *, BN_004EE958 *, void *);
extern void func_L39_004FC1A0(void *);
extern void func_L39_004FC448(void *);

/* dsa_sign_setup: Prepare the DSA per-signature values in kinvp and rp, using ctx_in if
 * available. Return 1 on success or zero on failure. */
s32 func_L39_004EE958(DSA_004EE958 *dsa, void *ctx_in, BN_004EE958 **kinvp, BN_004EE958 **rp) {
    void *ctx;
    BN_004EE958 nonce, *kinv = 0, *sig_r = 0;
    s32 ok = 0;

    if (ctx_in == 0) {
        if ((ctx = func_L39_004FC3C8()) == 0) {
            goto err;
        }
    } else {
        ctx = ctx_in;
    }

    if (dsa->method_mont_p == 0 && (dsa->flags & 1)) {
        if ((dsa->method_mont_p = func_L39_004FCF40()) != 0) {
            if (!func_L39_004FFBB0(dsa->method_mont_p, dsa->p, ctx)) {
                goto err;
            }
        }
    }

    func_L39_004FC370_004EE958(&nonce);
    kinv = 0;
    if ((sig_r = func_L39_004FC380_004EE958()) == 0) {
        goto err;
    }

    for (;;) {
        if (!func_L39_004FFD58(&nonce, func_L39_004E5090(), func_L39_004FC158_004EE958(dsa->q), 1, 0)) {
            goto err;
        }
        if (func_L39_004FC9D0(&nonce, dsa->q) >= 0) {
            func_L39_004FBDA0_004EE958(&nonce, &nonce, dsa->q);
        }
        if (!(nonce.top == 0 || (nonce.top == 1 && nonce.d[0] == 0))) {
            break;
        }
    }

    if (!func_L39_004FECA0(sig_r, dsa->g, &nonce, dsa->p, ctx, dsa->method_mont_p)) {
        goto err;
    }
    if (!func_L39_004FBED8(sig_r, sig_r, (s32)dsa->q, ctx)) {
        goto err;
    }
    if ((kinv = func_L39_004FBF10(0, &nonce, dsa->q, ctx)) == 0) {
        goto err;
    }

    if (*rp != 0) {
        func_L39_004FC1A0(*rp);
    }
    if (*kinvp != 0) {
        func_L39_004FC1A0(*kinvp);
    }
    *rp = sig_r;
    sig_r = 0;
    ok = 1;
    *kinvp = kinv;
    kinv = 0;
    goto done;
err:
    func_L39_004BC6C8(10, 106, 0x803, 0, 0);
done:
    if (ctx_in == 0) {
        func_L39_004FC448(ctx);
    }
    if (kinv != 0) {
        func_L39_004FC1A0(kinv);
    }
    if (sig_r != 0) {
        func_L39_004FC1A0(sig_r);
    }
    func_L39_004FC1A0(&nonce);
    return ok;
}
/* localdecomp:end func_L39_004EE958 */

/* localdecomp:start func_L39_004EEBC0 */
/* OpenSSL's RSA_sign */
typedef struct {
    u8 *sn;
    u8 *ln;
    s32 nid;
    s32 length;
} OBJ_004EEBC0;

typedef struct {
    s32 type;
    void *ptr;
} TYPE_004EEBC0;

typedef struct {
    OBJ_004EEBC0 *algorithm;
    TYPE_004EEBC0 *parameter;
} ALGOR_004EEBC0;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} OS_004EEBC0;

typedef struct {
    ALGOR_004EEBC0 *algor;
    OS_004EEBC0 *digest;
} SIG_004EEBC0;

extern void *func_L39_004E0A58(s32);
extern s32 func_L39_004F3DC8(SIG_004EEBC0 *, u8 **);
extern s32 func_L39_004EA5A8(void *);
extern s32 func_L39_004EA938(s32, u8 *, u8 *, void *, s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

/* RSA_sign: Encode m_len bytes from m with digest type and sign the result using rsa. Write
 * sigret and siglen and return 1 on success or zero on failure. */
s32 func_L39_004EEBC0(s32 type, u8 *m, u32 m_len, u8 *sigret, u32 *siglen, void *rsa) {
    SIG_004EEBC0 info;
    TYPE_004EEBC0 parameter;
    s32 length, width, ok = 1;
    u8 *cursor, *encoded;
    ALGOR_004EEBC0 algor;
    OS_004EEBC0 digest;

    info.algor = &algor;
    info.algor->algorithm = func_L39_004E0A58(type);
    if (info.algor->algorithm == 0) {
        func_L39_004BC6C8(4, 0x7E, 0x78, 0, 0);
        return 0;
    }
    if (info.algor->algorithm->length == 0) {
        func_L39_004BC6C8(4, 0x7E, 0x77, 0, 0);
        return 0;
    }
    parameter.type = 5;
    parameter.ptr = 0;
    info.algor->parameter = &parameter;

    info.digest = &digest;
    info.digest->data = m;
    info.digest->length = m_len;

    length = func_L39_004F3DC8(&info, 0);
    width = func_L39_004EA5A8(rsa);
    if (length - 1 > width) {
        func_L39_004BC6C8(4, 0x7E, 0x6F, 0, 0);
        return 0;
    }
    encoded = func_L39_004BEED8(width + 1);
    if (encoded == 0) {
        func_L39_004BC6C8(4, 0x7E, 0x21, 0, 0);
        return 0;
    }
    cursor = encoded;
    func_L39_004F3DC8(&info, &cursor);
    length = func_L39_004EA938(length, encoded, sigret, rsa, 1);
    if (length <= 0) {
        ok = 0;
    } else {
        *siglen = length;
    }

    func_0011D534(encoded, 0, width + 1);
    func_L39_004BEF28(encoded);
    return ok;
}
/* localdecomp:end func_L39_004EEBC0 */

/* localdecomp:start func_L39_004EED58 */
/* OpenSSL's RSA_verify */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} OS_004EED58;

typedef struct {
    void *algorithm;
    void *parameter;
} ALGOR_004EED58;

typedef struct {
    ALGOR_004EED58 *algor;
    OS_004EED58 *digest;
} SIG_004EED58;

extern s32 func_L39_004EA5A8(void *);
extern s32 func_L39_004EA9D0(s32, u8 *, u8 *, void *, s32);
extern SIG_004EED58 *func_L39_004F3E90(SIG_004EED58 **, u8 **, s32);
extern s32 func_L39_004E0C88(void *);
extern void func_L39_004F40C8(SIG_004EED58 *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_0011D2EC(void *, void *, s32);

/* RSA_verify: Check siglen bytes in sigbuf with rsa. Return 1 if the decoded digest type and
 * bytes match dtype and m of m_len bytes, otherwise zero. */
s32 func_L39_004EED58(s32 dtype, u8 *m, u32 m_len, u8 *sigbuf, u32 siglen, void *rsa) {
    s32 length;
    s32 valid = 0;
    s32 algorithm;
    u8 *cursor;
    u8 *decoded;
    SIG_004EED58 *info = 0;

    if (siglen != func_L39_004EA5A8(rsa)) {
        func_L39_004BC6C8(4, 0x7F, 0x75, 0, 0);
        return 0;
    }

    decoded = func_L39_004BEED8(siglen);
    if (decoded == 0) {
        func_L39_004BC6C8(4, 0x7F, 0x21, 0, 0);
        goto err;
    }
    length = func_L39_004EA9D0(siglen, sigbuf, decoded, rsa, 1);

    if (length <= 0) {
        goto err;
    }

    cursor = decoded;
    info = func_L39_004F3E90(0, &cursor, length);
    if (info == 0) {
        goto err;
    }
    algorithm = func_L39_004E0C88(info->algor->algorithm);
    if (algorithm != dtype) {
        func_L39_004BC6C8(4, 0x7F, 0x76, 0, 0);
        goto err;
    }

    if ((u32)info->digest->length != m_len || func_0011D2EC(m, info->digest->data, m_len) != 0) {
        func_L39_004BC6C8(4, 0x7F, 0x67, 0, 0);
    } else {
        valid = 1;
    }
err:
    if (info != 0) {
        func_L39_004F40C8(info);
    }
    func_0011D534(decoded, 0, siglen);
    func_L39_004BEF28(decoded);
    return valid;
}
/* localdecomp:end func_L39_004EED58 */

/* localdecomp:start func_L39_004EEEF0 */
extern void *func_L39_004BEF00(void *, s32, s32);
typedef struct {
    s32 num;
    char **data;
    s32 sorted;
    s32 num_alloc;
} SkInsertView_004EEEF0;

/* OpenSSL's sk_insert */
/* sk_insert: Insert data at index in stack, appending for an out-of-range index. Return the new
 * size or zero on allocation failure. */
s32 func_L39_004EEEF0(SkInsertView_004EEEF0 *stack, char *data, s32 index)
{
    char **grown;
    s32 i;
    char **source, **destination;

    if (stack->num_alloc <= stack->num + 1) {
        grown = func_L39_004BEF00(stack->data, sizeof(char *) * stack->num_alloc * 2, sizeof(char *) * stack->num_alloc);
        if (grown == 0) {
            return 0;
        }
        stack->data = grown;
        stack->num_alloc *= 2;
    }
    if (index >= stack->num || index < 0) {
        stack->data[stack->num] = data;
    } else {
        source = &stack->data[-1];
        destination = stack->data;
        for (i = stack->num; i > index; i--) {
            destination[i] = source[i];
        }
        stack->data[index] = data;
    }
    stack->num++;
    stack->sorted = 0;
    return stack->num;
}
/* localdecomp:end func_L39_004EEEF0 */

/* localdecomp:start func_L39_004EEFF0 */
/* OpenSSL's sk_delete */
typedef struct {
    s32 num;
    s32 *data;
} SkDeleteView_004EEFF0;

/* sk_delete: Remove the entry at index from stack and close the gap. Return the removed pointer
 * or zero for an invalid index. */
s32 func_L39_004EEFF0(SkDeleteView_004EEFF0 *stack, s32 index) {
    s32 removed;
    s32 i, last;

    if (stack->num == 0 || index < 0 || index >= stack->num) {
        return 0;
    }
    removed = stack->data[index];
    if (index != stack->num - 1) {
        last = stack->num - 1;
        for (i = index; i < last; i++) {
            stack->data[i] = stack->data[i + 1];
        }
    }
    stack->num--;
    return removed;
}
/* localdecomp:end func_L39_004EEFF0 */

/* localdecomp:start func_L39_004EF078 */
extern s32 func_L01_00494120(s32);
extern void *func_L39_004DF010(void);
extern void func_L39_004DF0E0(void *);
extern s32 func_L39_004DF158(void *, void *);
extern s32 func_L39_004DF260(void *, u8 *, s32, s32);
extern void func_L39_004DF408(void *, void *, s32);
extern s32 func_L39_004DF410(void *, u8 *, s32 *);
extern void func_0011D380(void *, void *, s32);
extern void func_0011D534(void *, s32, s32);

/* tls1_p_hash: Expand secret of secret_len bytes and seed of seed_len bytes with repeated HMAC
 * using md. Return 1 after writing length bytes to out or zero on error. */
s32 func_L39_004EF078(s32 md, u8 *secret, s32 secret_len, s32 seed, s32 seed_len, u8 *out, s32 length) {
    s32 chunk;
    s32 written;
    void *ctx;
    void *next_ctx;
    u8 chain[0x40];
    s32 chain_len;
    s32 ok = 0;

    chunk = func_L01_00494120(md);
    ctx = func_L39_004DF010();
    next_ctx = func_L39_004DF010();
    if (ctx == 0 || next_ctx == 0) {
        goto err;
    }
    if (!func_L39_004DF260(ctx, secret, secret_len, md)) {
        goto err;
    }
    func_L39_004DF408(ctx, (void *)seed, seed_len);
    if (!func_L39_004DF410(ctx, chain, &chain_len)) {
        goto err;
    }
    for (;;) {
        if (!func_L39_004DF260(ctx, 0, 0, 0)) {
            goto err;
        }
        func_L39_004DF408(ctx, chain, chain_len);
        if (!func_L39_004DF158(next_ctx, ctx)) {
            goto err;
        }
        func_L39_004DF408(ctx, (void *)seed, seed_len);
        if (length > chunk) {
            if (!func_L39_004DF410(ctx, out, &written)) {
                goto err;
            }
            out += written;
            length -= written;
            if (!func_L39_004DF410(next_ctx, chain, &chain_len)) {
                goto err;
            }
        } else {
            if (!func_L39_004DF410(ctx, chain, &chain_len)) {
                goto err;
            }
            func_0011D380(out, chain, length);
            break;
        }
    }
    ok = 1;
err:
    if (ctx != 0) {
        func_L39_004DF0E0(ctx);
    }
    if (next_ctx != 0) {
        func_L39_004DF0E0(next_ctx);
    }
    func_0011D534(chain, 0, 0x40);
    return ok;
}
/* localdecomp:end func_L39_004EF078 */

/* localdecomp:start func_L39_004EF240 */
extern s32 func_L39_004EF078(s32, u8 *, s32, s32, s32, u8 *, s32);

/* tls1_prf: Combine the MD5 and SHA-1 streams for the supplied secret and seed lengths using
 * scratch. Return 1 after writing length bytes to out or zero on failure. */
s32 func_L39_004EF240(s32 md5, s32 sha1, s32 seed, s32 seed_len, u8 *secret, s32 secret_len, u8 *out, u8 *scratch, s32 length) {
    s32 half = secret_len / 2;
    u8 *second = secret + half;
    s32 i;

    /* An odd-length secret shares the middle byte between both halves. */
    half += secret_len & 1;

    if (!func_L39_004EF078(md5, secret, half, seed, seed_len, out, length)) {
        return 0;
    }
    if (!func_L39_004EF078(sha1, second, half, seed, seed_len, scratch, length)) {
        return 0;
    }
    for (i = 0; i < length; i++) {
        out[i] ^= scratch[i];
    }
    return 1;
}
/* localdecomp:end func_L39_004EF240 */

/* localdecomp:start func_L39_004EF350 */
extern char D_L39_004789E0[];
typedef struct Tls1GenerateKeyBlockView_004EF350 { u8 pad[0x44]; u8 server_random[32]; u8 client_random[32]; } Tls1GenerateKeyBlockView_004EF350;
typedef struct Tls1GenerateKeyBlockView2_004EF350 { u8 pad[0x104]; s32 md5; s32 sha1; } Tls1GenerateKeyBlockView2_004EF350;
typedef struct Sess_004EF350 { u8 pad[0x10]; s32 master_key_length; u8 master_key[48]; } Sess_004EF350;
typedef struct Tls1GenerateKeyBlockView3_004EF350 {
    u8 pad[0x54];
    Tls1GenerateKeyBlockView_004EF350 *s3;
    u8 pad58[0xB0 - 0x58];
    Sess_004EF350 *session;
    u8 padB4[0xDC - 0xB4];
    Tls1GenerateKeyBlockView2_004EF350 *ctx;
} Tls1GenerateKeyBlockView3_004EF350;

/* tls1_generate_key_block: Expand the master secret of ssl with the server and client randoms
 * using scratch. Return 1 for length bytes written to out or zero on failure. */
s32 func_L39_004EF350(Tls1GenerateKeyBlockView3_004EF350 *ssl, u8 *out, u8 *scratch, s32 length) {
    u8 seed[32 * 2 + 20];

    /* The key expansion label is followed by the server random first. */
    __builtin_memcpy(seed, D_L39_004789E0, 13);
    __builtin_memcpy(&seed[13], ssl->s3->server_random, 32);
    __builtin_memcpy(&seed[13 + 32], ssl->s3->client_random, 32);
    return func_L39_004EF240(ssl->ctx->md5, ssl->ctx->sha1, (s32)seed, 13 + 32 * 2,
                             ssl->session->master_key, ssl->session->master_key_length,
                             out, scratch, length);
}
/* localdecomp:end func_L39_004EF350 */

/* localdecomp:start func_L39_004EF448 */
/* OpenSSL tls1_change_cipher_state (t1_enc.c), DNAS variant with an HMAC context per direction */
typedef struct {
    u8 pad0[0x10];
    unsigned long algorithms;
    unsigned long algo_strength;
} CIPH_004EF448;

typedef struct {
    u8 pad0[0xC];
    u8 read_sequence[8];
    u8 read_mac_secret[0x14];
    u8 write_sequence[8];
    u8 write_mac_secret[0x14];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x15C - 0x84];
    CIPH_004EF448 *new_cipher;
    u8 pad160[0x184 - 0x160];
    s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} Tls1ChangeCipherStateView_004EF448;

typedef struct {
    s32 mac_size;
    void *hmac;
    void *cipher;
} DIR_004EF448;

typedef struct {
    u8 pad0[4];
    s32 key_arg_length;
} SESS_004EF448;

typedef struct {
    u8 pad0[0x104];
    s32 md5;
    s32 sha1;
} CTX_004EF448;

typedef struct {
    u8 pad0[0x54];
    Tls1ChangeCipherStateView_004EF448 *s3;
    u8 pad58[0x68 - 0x58];
    DIR_004EF448 rd;
    DIR_004EF448 wr;
    void (*hmac_free)(void *);
    u8 pad84[0xB0 - 0x84];
    SESS_004EF448 *session;
    u8 padB4[0xDC - 0xB4];
    CTX_004EF448 *ctx;
} SSL_004EF448;

/* memcpy and memset under their real return type (the file declares them void) */
extern void *func_0011D380_004EF448(void *, const void *, u32);
extern void *func_0011D534_004EF448(void *, s32, u32);
extern char D_L39_004789F0[];
extern char D_L39_00478A08[];
extern char D_L39_00478A20[];
extern char D_L39_00478A30[];
extern void *func_L39_004DE550(void);
extern s32 func_L39_004DE458(void *);
extern s32 func_L39_004DE8F8(void *);
extern s32 func_L01_004CC758(void *);
extern s32 func_L39_00504B50(void *, void *, u8 *, u8 *, s32);

/* tls1_change_cipher_state: Install cipher and HMAC state for the direction selected by which on
 * ssl and reset its sequence. Return 1 on success or zero on failure. */
s32 func_L39_004EF448(SSL_004EF448 *ssl, s32 which) {
    u8 *cursor, *key_block, *mac_secret;
    u8 *exp_label;
    u8 seed[20 + 32 * 2];
    u8 expanded_key[0x20];
    u8 key_tmp[0x20];
    u8 iv_block[0x40];
    u8 iv_tmp[0x40];
    u8 *mac_key, *key, *iv;
    s32 client_write;
    DIR_004EF448 *direction;
    void *cipher_ctx;
    void *cipher;
    void *digest;
    s32 export_cipher, offset, mac_len, key_len, iv_len, exp_label_len;

    export_cipher = (ssl->s3->new_cipher->algorithms & 0x100000) != 0;
    cipher = ssl->s3->new_sym_enc;
    digest = ssl->s3->new_hash;

    if (which & 1) {
        direction = &ssl->rd;
        func_0011D534_004EF448(ssl->s3->read_sequence, 0, 8);
        mac_secret = ssl->s3->read_mac_secret;
    } else {
        direction = &ssl->wr;
        func_0011D534_004EF448(ssl->s3->write_sequence, 0, 8);
        mac_secret = ssl->s3->write_mac_secret;
    }

    if (direction->cipher == 0 && (direction->cipher = func_L39_004DE550()) == 0) {
        goto err;
    }
    if (direction->hmac == 0 && (direction->hmac = func_L39_004DF010()) == 0) {
        goto err;
    }
    ssl->hmac_free = func_L39_004DF0E0;
    if (!func_L39_004DF260(direction->hmac, 0, 0, (s32)digest)) {
        goto err;
    }
    direction->mac_size = func_L01_00494120((s32)digest);
    cipher_ctx = direction->cipher;
    if (!func_L39_004DE458(cipher_ctx)) {
        goto err;
    }

    cursor = ssl->s3->key_block;
    mac_len = func_L01_00494120((s32)digest);
    key_len = (s32)(ssl->s3->new_cipher->algo_strength & 0xFF);
    if (key_len == 0) {
        key_len = func_L39_004DE8F8(cipher);
    }
    iv_len = func_L01_004CC758(cipher);
    /* Client write and server read share the same MAC, key and IV offsets. */
    if (which == 0x12 || which == 0x21) {
        mac_key = &cursor[0];
        offset = mac_len + mac_len;
        key = &cursor[offset];
        offset += key_len + key_len;
        iv = &cursor[offset];
        offset += iv_len + iv_len;
        exp_label = (u8 *)D_L39_004789F0;
        exp_label_len = 16;
        client_write = 1;
    } else {
        offset = mac_len;
        mac_key = &cursor[offset];
        offset += mac_len + key_len;
        key = &cursor[offset];
        offset += key_len + iv_len;
        iv = &cursor[offset];
        offset += iv_len;
        exp_label = (u8 *)D_L39_00478A08;
        exp_label_len = 16;
        client_write = 0;
    }

    if (offset > ssl->s3->key_block_length) {
        func_L39_004BC6C8(20, 0xD2, 0x9D, 0, 0);
        goto err2;
    }

    func_0011D380_004EF448(mac_secret, mac_key, mac_len);
    if (export_cipher) {
        cursor = seed;
        func_0011D380_004EF448(cursor, exp_label, exp_label_len);
        cursor += exp_label_len;
        __builtin_memcpy(cursor, ssl->s3->client_random, 32);
        cursor += 32;
        __builtin_memcpy(cursor, ssl->s3->server_random, 32);
        cursor += 32;
        if (!func_L39_004EF240(ssl->ctx->md5, ssl->ctx->sha1, (s32)seed, cursor - seed, key, key_len,
                               expanded_key, key_tmp, func_L39_004DE8F8(cipher))) {
            return 0;
        }
        key = expanded_key;

        if (iv_len > 0) {
            cursor = seed;
            __builtin_memcpy(cursor, D_L39_00478A20, 8);
            cursor += 8;
            __builtin_memcpy(cursor, ssl->s3->client_random, 32);
            cursor += 32;
            __builtin_memcpy(cursor, ssl->s3->server_random, 32);
            cursor += 32;
            if (!func_L39_004EF240(ssl->ctx->md5, ssl->ctx->sha1, (s32)seed, cursor - seed,
                                   (u8 *)D_L39_00478A30, 0, iv_block, iv_tmp, iv_len * 2)) {
                return 0;
            }
            if (client_write) {
                iv = iv_block;
            } else {
                iv = &iv_block[iv_len];
            }
        }
    }

    ssl->session->key_arg_length = 0;

    if (!func_L39_00504B50(cipher_ctx, cipher, key, iv, which & 2)) {
        return 0;
    }
    func_0011D534_004EF448(expanded_key, 0, sizeof(expanded_key));
    func_0011D534_004EF448(key_tmp, 0, sizeof(key_tmp));
    func_0011D534_004EF448(iv_block, 0, sizeof(iv_block));
    func_0011D534_004EF448(iv_tmp, 0, sizeof(iv_tmp));
    return 1;
err:
    func_L39_004BC6C8(20, 0xD2, 0x21, 0, 0);
err2:
    return 0;
}
/* localdecomp:end func_L39_004EF448 */

/* localdecomp:start func_L39_004EF8F8 */
/* OpenSSL's tls1_setup_key_block */
typedef struct {
    u8 pad[0x184];
    s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} Tls1SetupKeyBlockView_004EF8F8;

typedef struct {
    u8 pad[0xAC];
    s32 cipher;
} SESS_004EF8F8;

typedef struct {
    u8 pad[0x54];
    Tls1SetupKeyBlockView_004EF8F8 *s3;
    u8 pad2[0xB0 - 0x58];
    SESS_004EF8F8 *session;
} SSL_004EF8F8;

extern s32 func_L39_004CA3D0(s32, void **, void **);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004DE8F8(void *);
extern s32 func_L01_004CC758(void *);
extern void func_L39_004EBF88(SSL_004EF8F8 *);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern s32 func_L39_004EF350();

/* tls1_setup_key_block: Resolve the cipher and digest of ssl and prepare key material for both
 * directions once. Return 1 on success or zero on failure. */
s32 func_L39_004EF8F8(SSL_004EF8F8 *ssl) {
    u8 *block;
    u8 *scratch;
    void *cipher;
    void *hash;
    s32 length;

    if (ssl->s3->key_block_length != 0) {
        return 1;
    }

    if (!func_L39_004CA3D0(ssl->session->cipher, &cipher, &hash)) {
        func_L39_004BC6C8(0x14, 0xD4, 0x8A, 0, 0);
        return 0;
    }

    ssl->s3->new_sym_enc = cipher;
    ssl->s3->new_hash = hash;

    length = func_L39_004DE8F8(cipher) + func_L01_00494120((s32)hash) + func_L01_004CC758(cipher);
    length = length * 2 + 1;

    func_L39_004EBF88(ssl);

    if ((block = func_L39_004BEED8(length)) == 0) {
        goto err;
    }
    if ((scratch = func_L39_004BEED8(length)) == 0) {
        goto err;
    }

    ssl->s3->key_block_length = length;
    ssl->s3->key_block = block;

    if (!func_L39_004EF350(ssl, block, scratch, length)) {
        goto end;
    }
    func_0011D534(scratch, 0, length);
    func_L39_004BEF28(scratch);
    return 1;
err:
    func_L39_004BC6C8(0x14, 0xD4, 0x21, 0, 0);
end:
    return 0;
}
/* localdecomp:end func_L39_004EF8F8 */

/* localdecomp:start func_L39_004EFA50 */
/* OpenSSL's tls1_enc (t1_enc.c, public source) */
typedef struct {
    s32 type;
    u32 length;
    u32 off;
    u8 *data;
    u8 *input;
} Rec_004EFA50;

typedef struct {
    unsigned long flags;
    u8 pad8[4];
    u8 read_sequence[8];
} Tls1EncView_004EFA50;

typedef struct {
    void *pad0;
    void *pad4;
    void *enc_ctx;
} Dir_004EFA50;

typedef struct {
    u8 pad0[0x54];
    Tls1EncView_004EFA50 *s3;
    u8 pad58[0x68 - 0x58];
    Dir_004EFA50 rd;
    Dir_004EFA50 wr;
    u8 pad80[0xB0 - 0x80];
    void *session;
    u8 padB4[0x100 - 0xB4];
    unsigned long options;
} SSL_004EFA50;

extern void *func_L39_00505060(void *);
extern s32 func_L39_004DE908(void *);
extern void func_L39_00504A30(void *, u8 *, u8 *, u32);
extern s32 func_11D2EC(void *, void *, s32);
extern s32 func_L39_004C9F50(void *, s32, s32);
extern char D_L39_00478A38[];

/* tls1_enc: Encrypt the outgoing TLS record for send or decrypt the incoming record on ssl.
 * Return 1 on success or zero after a padding alert. */
s32 func_L39_004EFA50(SSL_004EFA50 *ssl, s32 send) {
    Rec_004EFA50 *record;
    void *ctx;
    unsigned long length;
    s32 block_size, padding, last_byte, value, index;
    void *cipher;
    Dir_004EFA50 *direction;

    if (send) {
        record = (Rec_004EFA50 *)((u8 *)ssl->s3 + 0xCC);
        direction = &ssl->wr;
    } else {
        record = (Rec_004EFA50 *)((u8 *)ssl->s3 + 0xB4);
        direction = &ssl->rd;
    }
    ctx = direction->enc_ctx;
    if (ctx == 0) {
        cipher = 0;
    } else {
        cipher = func_L39_00505060(ctx);
    }

    if (ssl->session == 0 || ctx == 0 || cipher == 0) {
        ((void *(*)(void *, void *, s32))func_0011D380)(record->data, record->input, record->length);
        record->input = record->data;
    } else {
        length = record->length;
        block_size = func_L39_004DE908(ctx);

        if (block_size != 1 && send) {
            padding = block_size - ((s32)length % block_size);
            value = padding - 1;
            /* The compatibility flag allows the alternate padding count used by some peers. */
            if (ssl->options & 0x200) {
                if (ssl->s3->flags & 8) {
                    value++;
                }
            }
            for (index = (s32)length; index < (s32)(length + padding); index++) {
                record->input[index] = value;
            }
            length += padding;
            record->length += padding;
        }

        func_L39_00504A30(ctx, record->data, record->input, length);

        if (block_size != 1 && !send) {
            last_byte = padding = record->data[length - 1];
            padding++;
            if (ssl->options & 0x200) {
                if (func_11D2EC(ssl->s3->read_sequence, D_L39_00478A38, 8) == 0 && !(last_byte & 1)) {
                    ssl->s3->flags |= 8;
                }
                if (ssl->s3->flags & 8) {
                    padding--;
                }
            }
            if (padding > (s32)record->length) {
                func_L39_004BC6C8(20, 0xD3, 0x81, 0, 0);
                func_L39_004C9F50(ssl, 2, 21);
                return 0;
            }
            for (value = (s32)(length - padding); value < (s32)length; value++) {
                if (record->data[value] != last_byte) {
                    func_L39_004BC6C8(20, 0xD3, 0x93, 0, 0);
                    func_L39_004C9F50(ssl, 2, 21);
                    return 0;
                }
            }
            record->length -= padding;
        }
    }
    return 1;
}
/* localdecomp:end func_L39_004EFA50 */

/* localdecomp:start func_L39_004EFD20 */
extern s32 func_L39_00505120(void *, void *);
extern void func_L39_004DD7A8(void *, void *, s32 *);

/* tls1_cert_verify_mac: Finish a copy of digest using the scratch context of ssl. Return bytes
 * written to out for CertificateVerify or zero on failure. */
s32 func_L39_004EFD20(u8 *ssl, void *digest, void *out) {
    s32 length;

    if (!func_L39_00505120(*(void **)(ssl + 0x128), digest)) {
        return 0;
    }
    func_L39_004DD7A8(*(void **)(ssl + 0x128), out, &length);
    return length;
}
/* localdecomp:end func_L39_004EFD20 */

/* localdecomp:start func_L39_004EFD78 */
/* tls1_final_finish_mac: Use the label of label_len bytes and both handshake digests of ssl for
 * Finished. Return 12 bytes in out or zero on failure. */
s32 func_L39_004EFD78(u8 *ssl, void *md5, void *sha1, void *label, s32 label_len, u8 *out)
{
    u8 seed[0x40];
    u8 scratch[12];
    s32 digest_len;
    u8 *cursor;

    cursor = seed;
    func_0011D380(cursor, label, label_len);
    cursor += label_len;

    if (!func_L39_00505120(*(void **)(ssl + 0x128), md5)) {
        return 0;
    }
    func_L39_004DD7A8(*(void **)(ssl + 0x128), cursor, &digest_len);
    cursor += digest_len;
    if (!func_L39_00505120(*(void **)(ssl + 0x128), sha1)) {
        return 0;
    }
    func_L39_004DD7A8(*(void **)(ssl + 0x128), cursor, &digest_len);
    cursor += digest_len;

    if (!func_L39_004EF240(*(s32 *)(*(u8 **)(ssl + 0xDC) + 0x104), *(s32 *)(*(u8 **)(ssl + 0xDC) + 0x108),
                           (s32)seed, cursor - seed,
                           *(u8 **)(ssl + 0xB0) + 0x14, *(s32 *)(*(u8 **)(ssl + 0xB0) + 0x10),
                           out, scratch, 12)) {
        return 0;
    }
    return 12;
}
/* localdecomp:end func_L39_004EFD78 */

/* localdecomp:start func_L39_004EFE90 */
/* OpenSSL's tls1_mac */
typedef struct {
    s32 type;
    u32 length;
    s32 off;
    s32 data;
    u8 *input;
} Tls1MacView_004EFE90;

extern s32 func_L01_004CC748(void *);

/* tls1_mac: Compute the MAC in md over the sequence, TLS header and payload of ssl. Use the
 * write side for send and advance its sequence. Return the digest size or zero. */
s32 func_L39_004EFE90(u8 *ssl, u8 *md, s32 send) {
    Tls1MacView_004EFE90 *record;
    u8 *secret;
    u8 *sequence;
    void *hmac;
    s32 md_size;
    s32 i;
    u8 header[5];

    if (send) {
        record = (Tls1MacView_004EFE90 *)(*(u8 **)(ssl + 0x54) + 0xCC);
        secret = *(u8 **)(ssl + 0x54) + 0x30;
        sequence = *(u8 **)(ssl + 0x54) + 0x28;
        hmac = *(void **)(ssl + 0x78);
    } else {
        record = (Tls1MacView_004EFE90 *)(*(u8 **)(ssl + 0x54) + 0xB4);
        secret = *(u8 **)(ssl + 0x54) + 0x14;
        sequence = *(u8 **)(ssl + 0x54) + 0xC;
        hmac = *(void **)(ssl + 0x6C);
    }

    md_size = func_L01_00494120(func_L01_004CC748(hmac));

    header[0] = record->type;
    /* TLS 1.0 uses wire version 3,1. */
    header[1] = 3;
    header[2] = 1;
    header[3] = record->length >> 8;
    header[4] = record->length;

    if (!func_L39_004DF260(hmac, secret, md_size, 0)) {
        return 0;
    }
    func_L39_004DF408(hmac, sequence, 8);
    func_L39_004DF408(hmac, header, 5);
    func_L39_004DF408(hmac, record->input, record->length);
    if (!func_L39_004DF410(hmac, md, &md_size)) {
        return 0;
    }

    for (i = 7; i >= 0; i--) {
        if (++sequence[i] != 0) {
            break;
        }
    }
    return md_size;
}
/* localdecomp:end func_L39_004EFE90 */

/* localdecomp:start func_L39_004EFFE8 */
extern char D_L39_00478A48[] __attribute__((aligned(8)));
typedef struct Tls1GenerateMasterSecretView_004EFFE8 { u8 pad[0x44]; u8 server_random[32]; u8 client_random[32]; } Tls1GenerateMasterSecretView_004EFFE8;
typedef struct Tls1GenerateMasterSecretView2_004EFFE8 { u8 pad[0x104]; s32 md5; s32 sha1; } Tls1GenerateMasterSecretView2_004EFFE8;
typedef struct Sess_004EFFE8 { u8 pad[0x14]; u8 master_key[48]; } Sess_004EFFE8;
typedef struct Tls1GenerateMasterSecretView3_004EFFE8 {
    u8 pad[0x54];
    Tls1GenerateMasterSecretView_004EFFE8 *s3;
    u8 pad58[0xB0 - 0x58];
    Sess_004EFFE8 *session;
    u8 padB4[0xDC - 0xB4];
    Tls1GenerateMasterSecretView2_004EFFE8 *ctx;
} Tls1GenerateMasterSecretView3_004EFFE8;

/* OpenSSL's tls1_generate_master_secret */
/* tls1_generate_master_secret: Derive the TLS master secret from len bytes of premaster and the
 * handshake randoms. Store it in the session of ssl. Return 48 or zero on failure. */
s32 func_L39_004EFFE8(Tls1GenerateMasterSecretView3_004EFFE8 *ssl, u8 *unused, u8 *premaster, s32 len)
{
    u8 buf[13 + 32 * 2] __attribute__((aligned(8)));
    u8 scratch[48];

    /* The master secret label is followed by the client random first. */
    __builtin_memcpy(buf, D_L39_00478A48, 13);
    __builtin_memcpy(&buf[13], ssl->s3->client_random, 32);
    __builtin_memcpy(&buf[13 + 32], ssl->s3->server_random, 32);
    if (!func_L39_004EF240(ssl->ctx->md5, ssl->ctx->sha1, (s32)buf, 13 + 32 * 2, premaster, len,
                           ssl->session->master_key, scratch, 48)) {
        return 0;
    }
    return 48;
}
/* localdecomp:end func_L39_004EFFE8 */

/* localdecomp:start func_L39_004F00E8 */
/* tls1_alert_code: Return code for an alert supported by TLS 1.0 or -1 otherwise. */
s32 func_L39_004F00E8(u32 code) {
    switch (code) {
    case 0: return 0;
    case 10: return 10;
    case 20: return 20;
    case 21: return 21;
    case 22: return 22;
    case 30: return 30;
    case 40: return 40;
    case 41: return -1;
    case 42: return 42;
    case 43: return 43;
    case 44: return 44;
    case 45: return 45;
    case 46: return 46;
    case 47: return 47;
    case 48: return 48;
    case 49: return 49;
    case 50: return 50;
    case 51: return 51;
    case 60: return 60;
    case 70: return 70;
    case 71: return 71;
    case 80: return 80;
    case 90: return 90;
    case 100: return 100;
    default: return -1;
    }
}
/* localdecomp:end func_L39_004F00E8 */

/* localdecomp:start func_L39_004F01D8 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} CryptoTimeCompareView_004F01D8;

typedef struct {
    s32 f0;
    s32 f4;
    CryptoTimeCompareView_004F01D8 t;
} CryptoTimeCompareView2_004F01D8;

/* crypto_time_compare: Compare the two timestamps, substituting zero for null. Write -1, 0 or 1
 * to out and return zero. */
s32 func_L39_004F01D8(CryptoTimeCompareView2_004F01D8 *left, CryptoTimeCompareView2_004F01D8 *right, s32 *out) {
    CryptoTimeCompareView_004F01D8 zero;
    CryptoTimeCompareView_004F01D8 *first;
    CryptoTimeCompareView_004F01D8 *second;
    s32 order;

    func_0011D534(&zero, 0, sizeof(zero));
    first = (left == 0) ? &zero : &left->t;
    second = (right == 0) ? &zero : &right->t;
    if (first->hi > second->hi) {
        order = 1;
    } else if (first->hi < second->hi) {
        order = -1;
    } else if (first->lo > second->lo) {
        order = 1;
    } else if (first->lo < second->lo) {
        order = -1;
    } else if (first->ns > second->ns) {
        order = 1;
    } else if (first->ns < second->ns) {
        order = -1;
    } else {
        order = 0;
    }
    *out = order;
    return 0;
}
/* localdecomp:end func_L39_004F01D8 */

/* localdecomp:start func_L39_004F02A0 */
/* LOG
 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} CryptoTimeFormatView_004F02A0;

typedef struct {
    s32 f0;
    s32 f4;
    CryptoTimeFormatView_004F02A0 value;
} CryptoTimeFormatView2_004F02A0;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004F02A0;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} CryptoTimeFormatView3_004F02A0;

extern u8 D_L39_00478BF8[];
extern u8 D_L39_00478C18[];
extern u8 D_L39_00478C40[];

extern void *func_L39_004DBA08(void);
extern BN_004F02A0 *func_L39_004FC380_004F02A0(void);
extern s32 func_L39_004FC6F8_004F02A0(BN_004F02A0 *, unsigned long);
extern unsigned long func_L39_004FD228_004F02A0(BN_004F02A0 *, unsigned long);
extern BN_004F02A0 *func_L39_004FC580_004F02A0(BN_004F02A0 *);
extern s32 func_L39_004FD500_004F02A0(BN_004F02A0 *, unsigned long);
extern s32 func_L39_004FD678_004F02A0(BN_004F02A0 *, unsigned long);
extern unsigned long func_L39_004FD2D0_004F02A0(BN_004F02A0 *, unsigned long);
extern s32 func_L39_004FB9A0_004F02A0(BN_004F02A0 *, BN_004F02A0 *, BN_004F02A0 *);
extern s32 func_L39_004FBDA0_004F02A0(BN_004F02A0 *, BN_004F02A0 *, BN_004F02A0 *);
extern s32 func_L39_004FD3B0_004F02A0(BN_004F02A0 *, unsigned long);
extern void func_L39_004FC228_004F02A0(BN_004F02A0 *);
extern s32 func_L39_004FCB28_004F02A0(BN_004F02A0 *, BN_004F02A0 *, s32);
extern unsigned long func_L39_004FC668_004F02A0(BN_004F02A0 *);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120048(u8 *, u8 *, ...);

/* crypto_time_format: Format timestamp as calendar text or binary seconds according to format.
 * Report size in plen for buf of capacity buflen. Return zero or a conversion error. */
s32 func_L39_004F02A0(CryptoTimeFormatView2_004F02A0 *timestamp, s32 format, u8 *buf, s32 *plen, s32 buflen) {
    CryptoTimeFormatView3_004F02A0 *globals;
    s32 status;
    CryptoTimeFormatView_004F02A0 *value;

    globals = func_L39_004DBA08();
    status = 0;

    if (buf == 0 || timestamp == 0) {
        status = 0x2721;
        goto end;
    }
    value = &timestamp->value;
    if (format == 1 || format == 2 || format == 6) {
        s32 day = -1;
        s32 year, yday, month, leap;

        s32 hour, min, sec;
        CryptoTimeFormatView_004F02A0 magnitude;
        BN_004F02A0 *days_before;
        s32 negative = 0;
        BN_004F02A0 *leap_count;
        BN_004F02A0 *days;
        BN_004F02A0 *calendar_year;
        days = func_L39_004FC380_004F02A0();
        if (days == 0) {
            status = 0x2715;
            goto end;
        }
        if (timestamp->value.hi < 0) {
            magnitude.hi = ~timestamp->value.hi;
            magnitude.lo = ~value->lo;
            magnitude.ns = value->ns;
            value = &magnitude;
            value->lo++;
            if (value->lo == 0) {
                value->hi++;
            }
            negative = 1;
        }
        func_L39_004FC6F8_004F02A0(days, value->hi);
        func_L39_004FCB28_004F02A0(days, days, 32);
        func_L39_004FD3B0_004F02A0(days, value->lo);
        if (negative) {
            days->neg = 1;
        }
        sec = (s32)func_L39_004FD2D0_004F02A0(days, 60);
        min = (s32)func_L39_004FD2D0_004F02A0(days, 60);
        hour = (s32)func_L39_004FD2D0_004F02A0(days, 24);
        calendar_year = func_L39_004FC580_004F02A0(days);
        if (calendar_year == 0) {
            status = 0x2715;
            goto end;
        }
        func_L39_004FD678_004F02A0(calendar_year, 400);
        func_L39_004FD2D0_004F02A0(calendar_year, 146097);
        days_before = func_L39_004FC580_004F02A0(calendar_year);
        if (days_before == 0) {
            status = 0x2715;
            goto end;
        }
        func_L39_004FD3B0_004F02A0(calendar_year, 1970);
        leap_count = func_L39_004FC580_004F02A0(calendar_year);
        if (leap_count == 0) {
            status = 0x2715;
            goto end;
        }
        if (days->neg == 0) {
            func_L39_004FD500_004F02A0(leap_count, 1);
        }
        func_L39_004FD678_004F02A0(days_before, 365);
        func_L39_004FD2D0_004F02A0(leap_count, 4);
        func_L39_004FB9A0_004F02A0(days_before, days_before, leap_count);
        func_L39_004FD2D0_004F02A0(leap_count, 25);
        func_L39_004FBDA0_004F02A0(days_before, days_before, leap_count);
        func_L39_004FD2D0_004F02A0(leap_count, 4);
        func_L39_004FB9A0_004F02A0(days_before, days_before, leap_count);
        func_L39_004FD500_004F02A0(days_before, 477);
        if (days->neg != 0 && calendar_year->neg == 0 &&
            !(func_L39_004FD228_004F02A0(calendar_year, 400) == 0 || (func_L39_004FD228_004F02A0(calendar_year, 4) == 0 && func_L39_004FD228_004F02A0(calendar_year, 100) != 0))) {
            func_L39_004FD3B0_004F02A0(days_before, 1);
        }
        func_L39_004FBDA0_004F02A0(days, days, days_before);
        if (days->neg != 0) {
            func_L39_004FD500_004F02A0(calendar_year, 1);
            func_L39_004FD3B0_004F02A0(days, (func_L39_004FD228_004F02A0(calendar_year, 400) == 0 || (func_L39_004FD228_004F02A0(calendar_year, 4) == 0 && func_L39_004FD228_004F02A0(calendar_year, 100) != 0)) ? 366 : 365);
        }
        leap = 0;
        yday = (s32)func_L39_004FC668_004F02A0(days);
        if (func_L39_004FD228_004F02A0(calendar_year, 400) == 0 || (func_L39_004FD228_004F02A0(calendar_year, 4) == 0 && func_L39_004FD228_004F02A0(calendar_year, 100) != 0)) {
            if (yday < 366) {
                leap = 1;
            } else {
                func_L39_004FD3B0_004F02A0(calendar_year, 1);
                yday -= 366;
            }
        } else if (yday >= 365) {
            func_L39_004FD3B0_004F02A0(calendar_year, 1);
            yday -= 365;
            if (func_L39_004FD228_004F02A0(calendar_year, 400) == 0 || (func_L39_004FD228_004F02A0(calendar_year, 4) == 0 && func_L39_004FD228_004F02A0(calendar_year, 100) != 0)) {
                leap = 1;
            }
        }
        for (month = 1; month < 13; month++) {
            if (yday < globals->days[leap][month]) {
                day = yday - globals->days[leap][month - 1];
                break;
            }
        }
        day++;
        if (format == 1) {
            year = (s32)func_L39_004FC668_004F02A0(calendar_year);
            if (calendar_year->neg != 0 || year > 0x801 || year < 0x79E) {
                status = 0x2723;
                goto end;
            }
            *plen = 14;
            if (buflen < 14) {
                status = 0x2720;
                goto end;
            }
            func_00120048(buf, D_L39_00478BF8, year % 100, month, day, hour, min, sec);
        } else if (format == 2) {
            year = (s32)func_L39_004FC668_004F02A0(calendar_year);
            if (calendar_year->neg != 0 || year > 9999) {
                status = 0x2723;
                goto end;
            }
            *plen = 17;
            if (buflen < 17) {
                status = 0x2720;
                goto end;
            }
            func_00120048(buf, D_L39_00478C18, year, month, day, hour, min, sec, value->ns / 100000000);
        } else if (format == 6) {
            year = (s32)func_L39_004FC668_004F02A0(calendar_year);
            if (calendar_year->neg != 0 || year > 9999) {
                status = 0x2723;
                goto end;
            }
            *plen = 20;
            if (buflen < 20) {
                status = 0x2720;
                goto end;
            }
            func_00120048(buf, D_L39_00478C40, year, month, day, hour, min, sec);
        }
        func_L39_004FC228_004F02A0(days);
        func_L39_004FC228_004F02A0(calendar_year);
        func_L39_004FC228_004F02A0(days_before);
        func_L39_004FC228_004F02A0(leap_count);
    } else if (format == 3) {
        s32 needed = 8;
        s32 fill = 0;
        s32 sign = 1;
        s32 found = 0;
        u32 i;
        s32 word;
        u8 *dst;
        u8 *src;

        if (value->hi < 0) {
            sign = -1;
            fill = -1;
        }
        word = sign * value->hi;
        for (i = 3; (s32)i >= 0; i--) {
            if (((word >> (i * 8)) & 0xFF) != 0) {
                found = 1;
                break;
            }
            needed--;
        }
        if (!found) {
            word = sign * value->lo;
            for (i = 3; (s32)i >= 0; i--) {
                if (((word >> (i * 8)) & 0xFF) != 0) {
                    break;
                }
                needed--;
            }
        }
        if (buflen < needed) {
            *plen = needed;
            status = 0x2720;
            goto end;
        }
        func_0011D534(buf, fill, buflen - needed);
        *plen = buflen;
        dst = buf + buflen - 1;
        src = (u8 *)&value->lo;
        i = 0;
        *dst-- = *src++;
        if (needed != 0) {
            do {
                if (++i >= 4) {
                    break;
                }
                *dst-- = *src++;
            } while (i != needed);
            if (i != needed) {
                src = (u8 *)&value->hi;
                *dst-- = *src++;
                i = 0;
                if (needed != 4) {
                    do {
                        if (++i >= 4) {
                            break;
                        }
                        *dst-- = *src++;
                    } while (i + 4 != needed);
                }
            }
        }
    } else {
        goto err;
    }
    goto end;
    do {
err:
        status = 0x2724;
    } while (0);
end:
    return status;
}
/* localdecomp:end func_L39_004F02A0 */

/* localdecomp:start func_L39_004F0A78 */
typedef struct {
    s32 val;
    s32 width;
    s8 sep;
} F_004F0A78;

typedef struct {
    u32 *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_004F0A78;

typedef struct {
    u8 pad[0x1C8];
    s32 days[2][13];
} C_004F0A78;

typedef struct {
    s32 f0;
    s32 f4;
    u32 hi;
    u32 lo;
    s32 ns;
} T_004F0A78;

typedef struct {
    F_004F0A78 f[10];
} FA_004F0A78;

extern FA_004F0A78 D_L39_00478C68;
extern u8 D_001B3331[];

extern void *func_L39_004DBA08(void);
extern BN_004F0A78 *func_L39_004FC380(void);
extern s32 func_L39_004F1230(u8 *, u32, F_004F0A78 *, s32);
extern s32 func_L39_004FC6F8(BN_004F0A78 *, unsigned long);
extern unsigned long func_L39_004FD228(BN_004F0A78 *, unsigned long);
extern BN_004F0A78 *func_L39_004FC580(BN_004F0A78 *);
extern s32 func_L39_004FD500(BN_004F0A78 *, unsigned long);
extern s32 func_L39_004FD678(BN_004F0A78 *, unsigned long);
extern unsigned long func_L39_004FD2D0(BN_004F0A78 *, unsigned long);
extern s32 func_L39_004FB9A0(BN_004F0A78 *, BN_004F0A78 *, BN_004F0A78 *);
extern s32 func_L39_004FBDA0(BN_004F0A78 *, BN_004F0A78 *, BN_004F0A78 *);
extern s32 func_L39_004FD3B0(BN_004F0A78 *, unsigned long);
extern void func_L39_004FC370(BN_004F0A78 *);
extern BN_004F0A78 *func_L39_004FC5C0(BN_004F0A78 *, BN_004F0A78 *);
extern s32 func_L39_004FCA98(BN_004F0A78 *, s32);
extern s32 func_L39_004FC158(BN_004F0A78 *);
extern s32 func_L39_004FC8C0(BN_004F0A78 *, u8 *);
extern void func_L39_004FC228(BN_004F0A78 *);
extern s32 func_L39_004F1498(T_004F0A78 *, T_004F0A78 *, long);

/* crypto_time_parse: Decode len bytes at data in the requested calendar or binary format into
 * out. Apply the zone offset and return zero or a conversion error. */
s32 func_L39_004F0A78(T_004F0A78 *out, s32 format, u8 *data, u32 len) {
    s32 status;
    s32 fraction;
    s32 zone_hour;
    s32 zone_minute;
    s32 zone_sign;
    C_004F0A78 *globals;
    u32 *words;

    fraction = 0;
    globals = func_L39_004DBA08();
    status = 0;
    zone_hour = 0;
    zone_minute = 0;
    zone_sign = 0;

    if (data == 0 || out == 0) {
        status = 0x2721;
        goto end;
    }
    words = &out->hi;
    if (format == 1 || format == 2 || format == 6) {
        s32 common_year = 0;
        FA_004F0A78 fields = D_L39_00478C68;
        BN_004F0A78 *total;
        BN_004F0A78 *year_count;
        BN_004F0A78 scratch;
        u8 bytes[8];
        s32 count;
        s32 year, month, day, hour, min, sec;
        s32 suffix;
        s32 leap;

        total = func_L39_004FC380();
        if (total == 0) {
            status = 0x2715;
            goto end;
        }
        if (format == 2) {
            fields.f[0].width = 4;
            fields.f[6].width = 1;
        } else if (format == 6) {
            fields.f[0].width = 4;
            fields.f[1].sep = fields.f[2].sep = fields.f[3].sep = fields.f[4].sep = fields.f[5].sep = ':';
        }
        count = func_L39_004F1230(data, len, fields.f, 10);
        year = fields.f[0].val;
        month = fields.f[1].val;
        day = fields.f[2].val;
        hour = fields.f[3].val;
        min = fields.f[4].val;
        sec = fields.f[5].val;
        suffix = fields.f[6].sep;
        if (format == 1) {
            if (count < 5) {
                status = 0x2726;
                goto end;
            }
            /* Map two-digit UTC years to 1950 through 2049. */
            if (year < 50) {
                year += 100;
            }
            year += 1900;
            if (count == 5) {
                sec = 0;
                suffix = fields.f[5].sep;
            } else if (count == 7) {
                zone_sign = fields.f[5].sep;
                zone_hour = sec;
                zone_minute = fields.f[6].val;
            } else if (count == 8) {
                zone_hour = fields.f[6].val;
                zone_sign = suffix;
                zone_minute = fields.f[7].val;
            }
            func_L39_004FC6F8(total, year);
        } else if (format == 6) {
            if (count != 6) {
                status = 0x2724;
                goto end;
            }
            suffix = 'Z';
            func_L39_004FC6F8(total, year);
        } else {
            if (count < 7) {
                status = 0x2724;
                goto end;
            }
            fraction = fields.f[6].val;
            suffix = fields.f[7].sep;
            if (count == 9) {
                zone_hour = fields.f[7].val;
                zone_sign = suffix;
                zone_minute = fields.f[8].val;
            }
            func_L39_004FC6F8(total, year);
        }
        leap = 0;
        if (func_L39_004FD228(total, 400) == 0 || (func_L39_004FD228(total, 4) == 0 && func_L39_004FD228(total, 100) != 0)) {
            leap = 1;
        } else {
            common_year = total->neg == 0;
        }
        if (month > 12) {
            status = 0x2726;
            goto end;
        }
        if (globals->days[leap][month] < globals->days[leap][month - 1] + day) {
            status = 0x2726;
            goto end;
        }
        if (hour > 23 || min > 59 || sec > 60 || zone_hour > 12 || zone_minute > 59) {
            status = 0x2726;
            goto end;
        }
        if (zone_sign != '+' && zone_sign != '-') {
            s32 uppercase = (D_001B3331[suffix] & 2) ? suffix - 0x20 : suffix;
            if (uppercase != 'Z') {
                status = 0x2726;
                goto end;
            }
        }
        if (sec == 60) {
            sec = 59;
        }
        year_count = func_L39_004FC580(total);
        if (year_count == 0) {
            status = 0x2715;
            goto end;
        }
        func_L39_004FD500(total, 1970);
        if (total->neg == 0) {
            func_L39_004FD500(year_count, 1);
        }
        func_L39_004FD678(total, 365);
        func_L39_004FD2D0(year_count, 4);
        func_L39_004FB9A0(total, total, year_count);
        func_L39_004FD2D0(year_count, 25);
        func_L39_004FBDA0(total, total, year_count);
        func_L39_004FD2D0(year_count, 4);
        func_L39_004FB9A0(total, total, year_count);
        func_L39_004FD500(total, 477);
        if (common_year && total->neg != 0) {
            func_L39_004FD3B0(total, 1);
        }
        func_L39_004FD3B0(total, globals->days[leap][month - 1]);
        func_L39_004FD3B0(total, day - 1);
        func_L39_004FD678(total, 24);
        func_L39_004FD3B0(total, hour);
        func_L39_004FD678(total, 60);
        func_L39_004FD3B0(total, min);
        func_L39_004FD678(total, 60);
        func_L39_004FD3B0(total, sec);
        func_L39_004FC370(&scratch);
        func_L39_004FC5C0(&scratch, total);
        func_L39_004FCA98(&scratch, 0x40);
        bytes[0] = bytes[1] = bytes[2] = bytes[3] = 0;
        bytes[4] = bytes[5] = bytes[6] = bytes[7] = 0;
        func_L39_004FC8C0(&scratch, &bytes[8 - (func_L39_004FC158(&scratch) + 7) / 8]);
        func_L39_004FC228(&scratch);
        words[1] = (unsigned long)bytes[7] | ((unsigned long)bytes[6] << 8) | ((unsigned long)bytes[5] << 16) | ((unsigned long)bytes[4] << 24);
        words[0] = (unsigned long)bytes[3] | ((unsigned long)bytes[2] << 8) | ((unsigned long)bytes[1] << 16) | ((unsigned long)bytes[0] << 24);
        if (total->neg != 0) {
            words[0] = ~words[0];
            words[1] = ~words[1] + 1;
            if (words[1] == 0) {
                words[0]++;
            }
        }
        words[2] = fraction * 100000000;
        func_L39_004FC228(total);
        func_L39_004FC228(year_count);
        {
            s32 offset = (zone_hour * 60 + zone_minute) * 60;
            if (zone_sign == '+') {
                offset = -offset;
            }
            func_L39_004F1498(out, out, offset * 1000);
        }
    } else if (format == 3) {
        u8 *src;
        u8 *dst;
        u32 i;

        if (len > 8) {
            status = 0x2726;
            goto end;
        }
        words[2] = 0;
        words[1] = 0;
        words[0] = 0;
        src = data + len - 1;
        dst = (u8 *)&words[1];
        *dst++ = *src--;
        i = 0;
        if (src >= data) {
            do {
                if (++i >= 4) {
                    break;
                }
                *dst++ = *src--;
            } while (src >= data);
        }
        if (src >= data) {
            dst = (u8 *)&words[0];
            *dst++ = *src--;
            i = 0;
            if (src >= data) {
                do {
                    if (++i >= 4) {
                        break;
                    }
                    *dst++ = *src--;
                } while (src >= data);
            }
        }
    } else {
        status = 0x2724;
        goto end;
    }
end:
    return status;
}
/* localdecomp:end func_L39_004F0A78 */

/* localdecomp:start func_L39_004F1230 */
/* crypto_time_parse_fields: Read up to count decimal fields from len bytes of data using the
 * specified separators and widths. Return the number completed. */
s32 func_L39_004F1230(u8 *data, u32 len, F_004F0A78 *fields, s32 count) {
    s32 i;
    s32 pos;
    s32 ch;
    s32 digits;

    pos = 0;
    for (i = 0; i < count && pos < (s32)len && (ch = (s8)data[pos++]) != 0; i++) {
        if (!(D_001B3331[ch] & 4)) {
            if (fields[i].sep != 0 && fields[i].sep != ch) {
                goto end;
            }
            fields[i].sep = ch;
            digits = 0;
            fields[i].val = 0;
        } else {
            fields[i].val = ch - '0';
            digits = 1;
        }
        while (digits < fields[i].width) {
            if (pos >= (s32)len) {
                goto end;
            }
            ch = (s8)data[pos++];
            if (ch == 0) {
                goto end;
            }
            if (!(D_001B3331[ch] & 4)) {
                goto end;
            }
            digits++;
            fields[i].val = fields[i].val * 10 + (ch - '0');
        }
    }
end:
    return i;
}
/* localdecomp:end func_L39_004F1230 */

/* localdecomp:start func_L39_004F1358 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} CryptoTimeAddView_004F1358;

extern void *func_L39_004DBA08(void);

/* crypto_time_add: Add secs and nsec to src or the default time and write normalized seconds and
 * nanoseconds to dst. Return zero or a missing output error. */
s32 func_L39_004F1358(T_004F0A78 *dst, T_004F0A78 *src, s32 nsec, s32 secs) {
    s32 status = 0;
    s32 carry = 0;
    void *globals = func_L39_004DBA08();
    CryptoTimeAddView_004F1358 *base;
    CryptoTimeAddView_004F1358 *result;
    s32 nanos;
    s32 seconds;
    u32 sum;
    u32 old_low;
    s32 adjusted;

    if (dst == 0) {
        status = 0x2721;
    } else {
        base = (src == 0) ? (CryptoTimeAddView_004F1358 *)((u8 *)globals + 0x230) : (CryptoTimeAddView_004F1358 *)&src->hi;
        result = (CryptoTimeAddView_004F1358 *)&dst->hi;
        nanos = nsec;
        seconds = secs;
        if (base->hi < 0) {
            nanos = -nanos;
        }
        if (nanos < 0 && base->ns < (u32)-nanos) {
            seconds--;
            adjusted = nanos + 1000000000;
            result->ns = base->ns + adjusted;
        } else {
            sum = base->ns + nanos;
            result->ns = sum;
            if (sum > 999999999) {
                seconds++;
                result->ns = sum - 1000000000;
            }
        }
        old_low = base->lo;
        result->lo = old_low + seconds;
        if (seconds > 0 && result->lo < old_low) {
            carry = 1;
        } else if (seconds < 0) {
            carry = (old_low < result->lo) ? -1 : 0;
        }
        result->hi = base->hi + carry;
    }
    return status;
}
/* localdecomp:end func_L39_004F1358 */

/* localdecomp:start func_L39_004F1498 */
typedef struct {
    s32 hi;
    u32 lo;
    u32 ns;
} CryptoTimeAddMsView_004F1498;

extern void *func_L39_004DBA08(void);
extern long func_00130090(long, long);
extern long func_0012E840(long, long);

/* crypto_time_add_ms: Add ms milliseconds to src or the default time, normalizing carries into
 * dst. Return zero or a missing output error. */
s32 func_L39_004F1498(T_004F0A78 *dst, T_004F0A78 *src, long ms) {
    s32 status = 0;
    s32 carry = 0;
    void *globals = func_L39_004DBA08();
    CryptoTimeAddMsView_004F1498 *base;
    CryptoTimeAddMsView_004F1498 *result;
    s32 nanos, seconds;
    u32 sum;
    u32 old_low;
    s32 adjusted;

    if (dst == 0) {
        status = 0x2721;
    } else {
        base = (src == 0) ? (CryptoTimeAddMsView_004F1498 *)((u8 *)globals + 0x230) : (CryptoTimeAddMsView_004F1498 *)&src->hi;
        result = (CryptoTimeAddMsView_004F1498 *)&dst->hi;
        nanos = func_00130090(ms, 1000) * 1000000;
        seconds = func_0012E840(ms, 1000);
        if (base->hi < 0) {
            nanos = -nanos;
        }
        if (nanos < 0 && base->ns < (u32)-nanos) {
            seconds--;
            adjusted = nanos + 1000000000;
            result->ns = base->ns + adjusted;
        } else {
            sum = base->ns + nanos;
            result->ns = sum;
            if (sum > 999999999) {
                seconds++;
                result->ns = sum - 1000000000;
            }
        }
        old_low = base->lo;
        result->lo = old_low + seconds;
        if (seconds > 0 && result->lo < old_low) {
            carry = 1;
        } else if (seconds < 0) {
            carry = (old_low < result->lo) ? -1 : 0;
        }
        result->hi = base->hi + carry;
    }
    return status;
}
/* localdecomp:end func_L39_004F1498 */

/* localdecomp:start func_L39_004F1608 */
extern s32 func_L39_004ECA10(void);

/* crypto_time_now: Read the clock in whole seconds into timestamp. Return zero or an argument or
 * clock error. */
s32 func_L39_004F1608(T_004F0A78 *timestamp) {
    s32 status = 0;
    long now;

    if (timestamp == 0) {
        status = 0x2721;
    } else {
        now = func_L39_004ECA10();
        if (now == -1) {
            status = 0x2723;
        } else {
            timestamp->lo = now;
            timestamp->ns = 0;
            timestamp->hi = 0;
        }
    }
    return status;
}
/* localdecomp:end func_L39_004F1608 */
