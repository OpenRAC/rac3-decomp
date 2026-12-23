#include "common.h"

/* localdecomp:start func_L39_0050A5E8 */
typedef struct S_0050A5E8 {
    s32 len;
    s32 type;
    void *data;
} S_0050A5E8;

extern s32 func_0011D2EC(void *, void *, s32);

/* ASN1_STRING_cmp: Compares two ASN1 strings: first by length, then by content, then by type.
   Returns the difference, or 0 when equal. Parameters: left and right are the strings. */
s32 func_L39_0050A5E8(S_0050A5E8 *left, S_0050A5E8 *right) {
    s32 diff;

    diff = left->len - right->len;
    if (diff == 0) {
        diff = func_0011D2EC(left->data, right->data, left->len);
        if (diff == 0) {
            diff = left->type - right->type;
        }
    }
    return diff;
}
/* localdecomp:end func_L39_0050A5E8 */

/* localdecomp:start func_L39_0050A648 */
/* log: i2d of a two-field SEQUENCE (OpenSSL ASN1 style) */
extern s32 func_L39_004F97C0(void *, u8 **);
extern s32 func_L39_00515FC0(void *, u8 **);
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);

typedef struct {
    void *f0;
    void *f4;
    void *f8;
} S_0050A648;

/* i2d_X509_NAME_ENTRY: Encodes a name entry as a DER SEQUENCE of its OBJECT (attribute type) and
   its value. Parameters: entry the name entry, pp the in/out write pointer (0 to only measure).
   Returns the encoded length. */
s32 func_L39_0050A648(S_0050A648 *entry, u8 **pp) {
    s32 content_len;
    s32 total_len;
    u8 *write_pos;

    if (entry == 0) {
        return 0;
    }
    content_len = func_L39_004F97C0(entry->f4, 0);
    content_len += func_L39_00515FC0(entry->f8, 0);
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    write_pos = *pp;
    func_L39_004F9FF8(&write_pos, 1, content_len, 16, 0);
    func_L39_004F97C0(entry->f4, &write_pos);
    func_L39_00515FC0(entry->f8, &write_pos);
    *pp = write_pos;
    return total_len;
}
/* localdecomp:end func_L39_0050A648 */

/* localdecomp:start func_L39_0050A710 */
/* OpenSSL 0.9.6 d2i_X509_NAME_ENTRY (x_name.c), built from the M_ASN1_D2I_ macros */
typedef struct {
    s32 f0;
    void *object;
    void *value;
    s32 set;
} S_0050A710;
typedef struct {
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
} ASN1_CTX_0050A710;

extern S_0050A710 *func_L39_004FAB88(void);
extern s32 func_L39_004FA2A8(ASN1_CTX_0050A710 *, s64 *);
extern void *func_L39_004F9870(void **, u8 **, s64);
extern void *func_L39_00515FE0(void **, u8 **, s64);
extern s32 func_L39_004FA228(ASN1_CTX_0050A710 *);
extern void func_L39_004FA538(u8 *, s32);
extern void func_L39_004FAC00(S_0050A710 *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* d2i_X509_NAME_ENTRY: Decodes a DER X509_NAME_ENTRY: a SEQUENCE of an OBJECT and a value
   string. Parameters: out_entry an optional in/out entry, cursor the in/out read pointer, length
   the bytes available. Returns the entry, or 0 on error. */
S_0050A710 *func_L39_0050A710(S_0050A710 **out_entry, u8 **cursor, s64 length) {
    ASN1_CTX_0050A710 ctx;
    S_0050A710 *entry = 0;

    ctx.pp = cursor;
    ctx.q = *cursor;
    ctx.error = 4;
    if (out_entry == 0 || *out_entry == 0) {
        if ((entry = func_L39_004FAB88()) == 0) {
            ctx.line = 0x3E;
            goto err;
        }
    } else {
        entry = *out_entry;
    }
    ctx.p = *cursor;
    ctx.max = (length == 0) ? 0 : (ctx.p + length);
    if (!func_L39_004FA2A8(&ctx, &length)) {
        ctx.line = 0x41;
        goto err;
    }
    ctx.q = ctx.p;
    if (func_L39_004F9870(&entry->object, &ctx.p, ctx.slen) == 0) {
        ctx.line = 0x42;
        goto err;
    }
    ctx.slen -= (ctx.p - ctx.q);
    ctx.q = ctx.p;
    if (func_L39_00515FE0(&entry->value, &ctx.p, ctx.slen) == 0) {
        ctx.line = 0x43;
        goto err;
    }
    ctx.slen -= (ctx.p - ctx.q);
    entry->set = 0;
    if (!func_L39_004FA228(&ctx)) {
        ctx.line = 0x45;
        goto err;
    }
    *cursor = ctx.p;
    if (out_entry != 0) {
        *out_entry = entry;
    }
    return entry;
err:
    func_L39_004BC6C8(13, 0xA8, ctx.error, 0, 0);
    func_L39_004FA538(*cursor, ctx.q - *cursor);
    if (entry != 0 && (out_entry == 0 || *out_entry != entry)) {
        func_L39_004FAC00(entry);
    }
    return 0;
}
/* localdecomp:end func_L39_0050A710 */

LINKER_REMNANT("asm/levels", func_L39_0050A8D0);

/* localdecomp:start func_L39_0050A8D8 */
typedef struct BN_0050A8D8 {
    unsigned long *d;
    s32 top;
    s32 dmax;
    s32 neg;
    s32 flags;
} BN_0050A8D8;

typedef struct {
    s32 tos;
    BN_0050A8D8 bn[16];
} CTX_0050A8D8;

extern s32 func_L39_004FC960(BN_0050A8D8 *, BN_0050A8D8 *);
extern BN_0050A8D8 *func_L39_004FC5C0(BN_0050A8D8 *, BN_0050A8D8 *);
extern s32 func_L39_004FC6F8(BN_0050A8D8 *, unsigned long);
extern s32 func_L39_004FC158(BN_0050A8D8 *);
extern void *func_L39_004FCB28(BN_0050A8D8 *, BN_0050A8D8 *, s32);
extern void func_L39_004FC370(BN_0050A8D8 *);
extern BN_0050A8D8 *func_L39_004FC4B8(BN_0050A8D8 *, s32);
extern s32 func_L39_004FBBE8(BN_0050A8D8 *, BN_0050A8D8 *, BN_0050A8D8 *);
extern unsigned long func_L39_004FFEE0(unsigned long, unsigned long, unsigned long);
extern unsigned long func_L39_004FDA88(unsigned long *, unsigned long *, s32, unsigned long);
extern s32 func_L39_004FBDA0(BN_0050A8D8 *, BN_0050A8D8 *, BN_0050A8D8 *);
extern s32 func_L39_004FB9A0(BN_0050A8D8 *, BN_0050A8D8 *, BN_0050A8D8 *);
extern void func_L39_004FC318(BN_0050A8D8 *);
extern s32 func_L39_0050B748(BN_0050A8D8 *, BN_0050A8D8 *, s32);

/* OpenSSL BN_div (0.9.x, 64-bit BN_ULONG without BN_LLONG) */
/* BN_div: Big number division: dv = num / divisor and rm = num mod divisor (either may be 0). The divisor is shifted so its top bit is set, then the quotient is built one word at a time, estimating each digit from the top words and correcting it. Returns 1 on success, 0 on failure or a zero divisor.
 * Parameters: dv the quotient, rm the remainder, num, divisor, ctx the temporaries. */
s32 func_L39_0050A8D8(BN_0050A8D8 *quotient, BN_0050A8D8 *remainder, BN_0050A8D8 *num, BN_0050A8D8 *divisor,
                      CTX_0050A8D8 *ctx) {
    s32 norm_shift = 0, i = 0, j = 0, loop = 0;
    BN_0050A8D8 *tmp, wnum, *snum, *sdiv, *res;
    unsigned long *resp, *wnump;
    unsigned long d0 = 0, d1 = 0;
    s32 num_n = 0, div_n = 0;

    if (divisor->top == 0 || (divisor->top == 1 && divisor->d[0] == 0)) {
        return 0;
    }

    if (func_L39_004FC960(num, divisor) < 0) {
        if (remainder != 0) {
            if (func_L39_004FC5C0(remainder, num) == 0) return 0;
        }
        if (quotient != 0) func_L39_004FC6F8(quotient, 0);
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

    norm_shift = 64 - (func_L39_004FC158(divisor) % 64);
    func_L39_004FCB28(sdiv, divisor, norm_shift);
    sdiv->neg = 0;
    norm_shift += 64;
    func_L39_004FCB28(snum, num, norm_shift);
    snum->neg = 0;
    div_n = sdiv->top;
    num_n = snum->top;
    loop = num_n - div_n;

    func_L39_004FC370(&wnum);
    wnum.d = &snum->d[loop];
    wnum.top = div_n;
    wnum.dmax = snum->dmax + 1;

    d0 = sdiv->d[div_n - 1];
    d1 = (div_n == 1) ? 0 : sdiv->d[div_n - 2];

    wnump = &snum->d[num_n - 1];

    if (!(((loop + 1) <= res->dmax) ? res : func_L39_004FC4B8(res, loop + 1))) goto err;
    res->neg = num->neg ^ divisor->neg;
    res->top = loop;
    resp = &res->d[loop - 1];

    if (!(((div_n + 1) <= tmp->dmax) ? tmp : func_L39_004FC4B8(tmp, div_n + 1))) goto err;

    if (func_L39_004FC960(&wnum, sdiv) >= 0) {
        if (!func_L39_004FBBE8(&wnum, &wnum, sdiv)) goto err;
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
            q = func_L39_004FFEE0(n0, n1, d0);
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
        l0 = func_L39_004FDA88(tmp->d, sdiv->d, div_n, q);
        tmp->d[div_n] = l0;
        for (j = div_n + 1; j > 0; j--)
            if (tmp->d[j - 1]) break;
        tmp->top = j;

        j = wnum.top;
        func_L39_004FBDA0(&wnum, &wnum, tmp);

        snum->top = snum->top + wnum.top - j;

        if (wnum.neg) {
            q--;
            j = wnum.top;
            func_L39_004FB9A0(&wnum, &wnum, sdiv);
            snum->top += wnum.top - j;
        }
        *(resp--) = q;
        wnump--;
    }
    func_L39_004FC318(snum);
    if (remainder != 0) {
        s32 neg = num->neg;
        func_L39_0050B748(remainder, snum, norm_shift);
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
u64 func_L39_0050AF60(u64 modulus) {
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
