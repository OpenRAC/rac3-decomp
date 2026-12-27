#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/crypto_types.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_0050A5E8 */
typedef struct Asn1StringCmpAsn1String {
    s32 len;
    s32 type;
    void *data;
} Asn1StringCmpAsn1String;

extern s32 mp_memcmp(void *, void *, s32);

/*
 * Compares two ASN1 strings: first by length, then by content, then by type. Returns the
 * difference, or 0 when equal. Parameters: left and right are the strings.
 */
s32 ASN1_STRING_cmp(Asn1StringCmpAsn1String *left, Asn1StringCmpAsn1String *right) {
    s32 diff;

    diff = left->len - right->len;
    if (diff == 0) {
        diff = mp_memcmp(left->data, right->data, left->len);
        if (diff == 0) {
            diff = left->type - right->type;
        }
    }
    return diff;
}
/* localdecomp:end func_L39_0050A5E8 */

/* localdecomp:start func_L39_0050A648 */
extern s32 i2d_ASN1_OBJECT(void *, u8 **);
extern s32 i2d_ASN1_bytes_default(void *, u8 **);
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);

typedef struct {
    void *unk_00;
    void *unk_04;
    void *string;
} S_0050A648;

/*
 * Encodes a name entry as a DER SEQUENCE of its OBJECT (attribute type) and its value. Parameters:
 * entry the name entry, pp the in/out write pointer (0 to only measure). Returns the encoded
 * length.
 */
s32 i2d_X509_NAME_ENTRY(S_0050A648 *entry, u8 **pp) {
    s32 content_len;
    s32 total_len;
    u8 *write_pos;

    if (entry == 0) {
        return 0;
    }
    content_len = i2d_ASN1_OBJECT(entry->unk_04, 0);
    content_len += i2d_ASN1_bytes_default(entry->string, 0);
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    write_pos = *pp;
    ASN1_put_object(&write_pos, 1, content_len, 16, 0);
    i2d_ASN1_OBJECT(entry->unk_04, &write_pos);
    i2d_ASN1_bytes_default(entry->string, &write_pos);
    *pp = write_pos;
    return total_len;
}
/* localdecomp:end func_L39_0050A648 */

/* localdecomp:start func_L39_0050A710 */
/* OpenSSL 0.9.6 d2i_X509_NAME_ENTRY (x_name.c), built from the M_ASN1_D2I_ macros */
typedef struct {
    s32 unk_00;
    void *object;
    void *value;
    s32 set;
} X509NameEntry;

extern X509NameEntry *X509_NAME_ENTRY_new(void);
extern s32 asn1_GetSequence(Asn1Ctx *, s64 *);
extern void *d2i_ASN1_OBJECT(void **, u8 **, s64);
extern void *d2i_ASN1_text_string(void **, u8 **, s64);
extern s32 asn1_Finish(Asn1Ctx *);
extern void asn1_add_error(u8 *, s32);
extern void X509_NAME_ENTRY_free(X509NameEntry *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/*
 * Decodes a DER X509_NAME_ENTRY: a SEQUENCE of an OBJECT and a value string. Parameters: out_entry
 * an optional in/out entry, cursor the in/out read pointer, length the bytes available. Returns
 * the entry, or 0 on error.
 */
X509NameEntry *d2i_X509_NAME_ENTRY(X509NameEntry **out_entry, u8 **cursor, s64 length) {
    Asn1Ctx ctx;
    X509NameEntry *entry = 0;

    ctx.cursor = cursor;
    ctx.q = *cursor;
    ctx.error = 4;
    if (out_entry == 0 || *out_entry == 0) {
        if ((entry = X509_NAME_ENTRY_new()) == 0) {
            ctx.line = 0x3E;
            goto err;
        }
    } else {
        entry = *out_entry;
    }
    ctx.p = *cursor;
    ctx.max = (length == 0) ? 0 : (ctx.p + length);
    if (!asn1_GetSequence(&ctx, &length)) {
        ctx.line = 0x41;
        goto err;
    }
    ctx.q = ctx.p;
    if (d2i_ASN1_OBJECT(&entry->object, &ctx.p, ctx.slen) == 0) {
        ctx.line = 0x42;
        goto err;
    }
    ctx.slen -= (ctx.p - ctx.q);
    ctx.q = ctx.p;
    if (d2i_ASN1_text_string(&entry->value, &ctx.p, ctx.slen) == 0) {
        ctx.line = 0x43;
        goto err;
    }
    ctx.slen -= (ctx.p - ctx.q);
    entry->set = 0;
    if (!asn1_Finish(&ctx)) {
        ctx.line = 0x45;
        goto err;
    }
    *cursor = ctx.p;
    if (out_entry != 0) {
        *out_entry = entry;
    }
    return entry;
err:
    ERR_put_error(13, 0xA8, ctx.error, 0, 0);
    asn1_add_error(*cursor, ctx.q - *cursor);
    if (entry != 0 && (out_entry == 0 || *out_entry != entry)) {
        X509_NAME_ENTRY_free(entry);
    }
    return 0;
}
/* localdecomp:end func_L39_0050A710 */

LINKER_REMNANT("asm/levels", func_L39_0050A8D0);

/* localdecomp:start func_L39_0050A8D8 */


extern s32 BN_ucmp(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern Asn1TypeClearBigNum *BN_copy(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern s32 BN_set_word(Asn1TypeClearBigNum *, unsigned long);
extern s32 BN_num_bits(Asn1TypeClearBigNum *);
extern void *BN_lshift(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, s32);
extern void BN_init(Asn1TypeClearBigNum *);
extern Asn1TypeClearBigNum *bn_expand(Asn1TypeClearBigNum *, s32);
extern s32 BN_usub(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern unsigned long bn_div_words(unsigned long, unsigned long, unsigned long);
extern unsigned long bn_mul_words(unsigned long *, unsigned long *, s32, unsigned long);
extern s32 BN_sub(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern s32 BN_add(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, Asn1TypeClearBigNum *);
extern void bn_fix_top(Asn1TypeClearBigNum *);
extern s32 BN_rshift(Asn1TypeClearBigNum *, Asn1TypeClearBigNum *, s32);

/* OpenSSL BN_div (0.9.x, 64-bit BN_ULONG without BN_LLONG) */
/*
 * Big number division: dv = num / divisor and rm = num mod divisor (either may be 0). The divisor
 * is shifted so its top bit is set, then the quotient is built one word at a time, estimating each
 * digit from the top words and correcting it. Returns 1 on success, 0 on failure or a zero
 * divisor. Parameters: dv the quotient, rm the remainder, num, divisor, ctx the temporaries.
 */
s32 BN_div(Asn1TypeClearBigNum *quotient, Asn1TypeClearBigNum *remainder, Asn1TypeClearBigNum *num, Asn1TypeClearBigNum *divisor,
                      BigNumCtx *ctx) {
    s32 norm_shift = 0, i = 0, j = 0, loop = 0;
    Asn1TypeClearBigNum *tmp, wnum, *snum, *sdiv, *res;
    unsigned long *resp, *wnump;
    unsigned long d0 = 0, d1 = 0;
    s32 num_n = 0, div_n = 0;

    if (divisor->top == 0 || (divisor->top == 1 && divisor->d[0] == 0)) {
        return 0;
    }

    if (BN_ucmp(num, divisor) < 0) {
        if (remainder != 0) {
            if (BN_copy(remainder, num) == 0) return 0;
        }
        if (quotient != 0) BN_set_word(quotient, 0);
        return 1;
    }

    tmp = &ctx->bn[ctx->tos];
    tmp->neg = 0;
    snum = &ctx->bn[ctx->tos + 1];
    sdiv = &ctx->bn[ctx->tos + 2];
    if (quotient == 0)
        res = &ctx->bn[ctx->tos + 3];
    else
        res = quotient;

    norm_shift = 64 - (BN_num_bits(divisor) % 64);
    BN_lshift(sdiv, divisor, norm_shift);
    sdiv->neg = 0;
    norm_shift += 64;
    BN_lshift(snum, num, norm_shift);
    snum->neg = 0;
    div_n = sdiv->top;
    num_n = snum->top;
    loop = num_n - div_n;

    BN_init(&wnum);
    wnum.d = &snum->d[loop];
    wnum.top = div_n;
    wnum.dmax = snum->dmax + 1;

    d0 = sdiv->d[div_n - 1];
    d1 = (div_n == 1) ? 0 : sdiv->d[div_n - 2];

    wnump = &snum->d[num_n - 1];

    if (!(((loop + 1) <= res->dmax) ? res : bn_expand(res, loop + 1))) goto err;
    res->neg = num->neg ^ divisor->neg;
    res->top = loop;
    resp = &res->d[loop - 1];

    if (!(((div_n + 1) <= tmp->dmax) ? tmp : bn_expand(tmp, div_n + 1))) goto err;

    if (BN_ucmp(&wnum, sdiv) >= 0) {
        if (!BN_usub(&wnum, &wnum, sdiv)) goto err;
        *resp = 1;
        res->d[res->top - 1] = 1;
    } else
        res->top--;
    resp--;

    for (i = 0; i < loop - 1; i++) {
        unsigned long q = 0, n0 = 0, n1 = 0;
        unsigned long l0 = 0;

        wnum.d--;
        wnum.top++;
        n0 = wnump[0];
        n1 = wnump[-1];
        if (n0 == d0)
            q = 0xFFFFFFFFFFFFFFFFUL;
        else
            q = bn_div_words(n0, n1, d0);
        {
            unsigned long t1l = 0, t1h = 0, t2l = 0, t2h = 0, t3l = 0, t3h = 0, t3t = 0, ql = 0, qh = 0;

            t1h = n0;
            t1l = n1;
            for (;;) {
                t2l = d1 & 0xffffffffUL;
                t2h = (d1 >> 32) & 0xffffffffUL;
                ql = q & 0xffffffffUL;
                qh = (q >> 32) & 0xffffffffUL;
                {
                    unsigned long m, m1, lt, ht;
                    lt = t2l;
                    ht = t2h;
                    m = qh * lt;
                    lt = ql * lt;
                    m1 = ql * ht;
                    ht = qh * ht;
                    m = m + m1;
                    if (m < m1) ht += (unsigned long)1 << 32;
                    ht += (m >> 32) & 0xffffffffUL;
                    m1 = (m & 0xffffffffUL) << 32;
                    lt = lt + m1;
                    if (lt < m1) ht++;
                    t2l = lt;
                    t2h = ht;
                }

                t3t = d0 & 0xffffffffUL;
                t3h = (d0 >> 32) & 0xffffffffUL;
                {
                    unsigned long m, m1, lt, ht;
                    lt = t3t;
                    ht = t3h;
                    m = qh * lt;
                    lt = ql * lt;
                    m1 = ql * ht;
                    ht = qh * ht;
                    m = m + m1;
                    if (m < m1) ht += (unsigned long)1 << 32;
                    ht += (m >> 32) & 0xffffffffUL;
                    m1 = (m & 0xffffffffUL) << 32;
                    lt = lt + m1;
                    if (lt < m1) ht++;
                    t3t = lt;
                    t3h = ht;
                }
                t3l = t1l - t3t;
                if (t3l > t1l) t3h++;
                t3h = t1h - t3h;

                if (t3h) break;
                if (t2h < t3l) break;
                if ((t2h == t3l) && (t2l <= wnump[-2])) break;

                q--;
            }
        }
        l0 = bn_mul_words(tmp->d, sdiv->d, div_n, q);
        tmp->d[div_n] = l0;
        for (j = div_n + 1; j > 0; j--)
            if (tmp->d[j - 1]) break;
        tmp->top = j;

        j = wnum.top;
        BN_sub(&wnum, &wnum, tmp);

        snum->top = snum->top + wnum.top - j;

        if (wnum.neg) {
            q--;
            j = wnum.top;
            BN_add(&wnum, &wnum, sdiv);
            snum->top += wnum.top - j;
        }
        *(resp--) = q;
        wnump--;
    }
    bn_fix_top(snum);
    if (remainder != 0) {
        s32 neg = num->neg;
        BN_rshift(remainder, snum, norm_shift);
        remainder->neg = neg;
    }
    return 1;
err:
    return 0;
}
/* localdecomp:end func_L39_0050A8D8 */

/* localdecomp:start func_L39_0050AF60 */
/* Computes the inverse of 2^64 modulo a word with the extended Euclid algorithm (used for the
   Montgomery constant). Returns the inverse, or 0 when there is none. Parameter modulus is the
   word. */
u64 word_mod_inverse(u64 modulus) {
    u64 dividend, divisor, coeff, prev_coeff, quotient, remainder, next_coeff;
    s32 sign;

    prev_coeff = 0;
    dividend = modulus;
    coeff = 1;
    divisor = (0 - modulus) % modulus;
    sign = -1;
    while (divisor != 0) {
        sign = -sign;
        quotient = dividend / divisor;
        remainder = dividend % divisor;
        dividend = divisor;
        next_coeff = quotient * coeff + prev_coeff;
        divisor = remainder;
        prev_coeff = coeff;
        coeff = next_coeff;
    }
    if (sign < 0) {
        prev_coeff = modulus - prev_coeff;
    }
    if (dividend == 1) {
        return prev_coeff % modulus;
    }
    return 0;
}
/* localdecomp:end func_L39_0050AF60 */
