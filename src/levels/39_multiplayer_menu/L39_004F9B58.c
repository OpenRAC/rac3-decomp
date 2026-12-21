#include "common.h"

/* localdecomp:start func_L39_004F9B58 */
extern int func_L39_0050A178(int, int, int, int, int);
extern void func_L39_004BC6C8(int, int, int, int, int);
extern s32 func_L39_004F9C00(s32);
extern void func_L39_004FA4E8(s32);
/* d2i_ASN1_UTCTIME: Decodes a DER UTCTime: reads the string with tag 0x17, then checks it with ASN1_UTCTIME_check. A bad string is freed and gives 0 (reason 0x7B).
 * Parameters: a0 the optional in/out value, a1 the in/out read pointer, a2 the bytes available. */
s32 func_L39_004F9B58(s32 *a, s32 pp, s32 length) {
    s32 p;

    p = func_L39_0050A178((s32)a, pp, length, 0x17, 0);
    if (p == 0) {
        func_L39_004BC6C8(0xD, 0x87, 4, 0, 0);
        return 0;
    }
    if (func_L39_004F9C00(p) != 0) {
        return p;
    }
    func_L39_004BC6C8(0xD, 0x87, 0x7B, 0, 0);
    if (a != 0 && *a == p) {
        return 0;
    }
    func_L39_004FA4E8(p);
    return 0;
}
/* localdecomp:end func_L39_004F9B58 */

/* localdecomp:start func_L39_004F9C00 */
typedef struct {
    s32 length;
    s32 type;
    char *data;
} S_004F9C00;

extern s32 D_L39_0046EA10[8]; /* min */
extern s32 D_L39_0046EA30[8]; /* max */

/* OpenSSL ASN1_UTCTIME_check */
/* ASN1_UTCTIME_check: Checks the text of a UTCTime: type 0x17, at least 11 characters, two digit year, month, day, hour and minute within their ranges (tables D_L39_0046EA10 and D_L39_0046EA30), optional seconds, and a Z or a +/-HHMM zone. Returns 1 when valid, otherwise 0.
 * Parameter arg0 is the UTCTime string. */
s32 func_L39_004F9C00(s32 tm) {
    S_004F9C00 *d = (S_004F9C00 *)tm;
    char *a;
    s32 n, i, l, o;

    if (d->type != 0x17) {
        return 0;
    }
    l = d->length;
    a = d->data;
    o = 0;
    if (l < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && ((a[o] == 'Z') || (a[o] == '+') || (a[o] == '-'))) {
            i++;
            break;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = a[o] - '0';
        if (++o > l) {
            goto err;
        }
        if ((a[o] < '0') || (a[o] > '9')) {
            goto err;
        }
        n = (n * 10) + a[o] - '0';
        if (++o > l) {
            goto err;
        }
        if ((n < D_L39_0046EA10[i]) || (n > D_L39_0046EA30[i])) {
            goto err;
        }
    }
    if (a[o] == 'Z') {
        o++;
    } else if ((a[o] == '+') || (a[o] == '-')) {
        o++;
        if (o + 4 > l) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = a[o] - '0';
            o++;
            if ((a[o] < '0') || (a[o] > '9')) {
                goto err;
            }
            n = (n * 10) + a[o] - '0';
            if ((n < D_L39_0046EA10[i]) || (n > D_L39_0046EA30[i])) {
                goto err;
            }
            o++;
        }
    }
    return (o == l);
err:
    return 0;
}
/* localdecomp:end func_L39_004F9C00 */

/* localdecomp:start func_L39_004F9E08 */
extern s32 func_L39_004F9F38(u8 **pp, s32 *outp, long *out, s32 n);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* OpenSSL ASN1_get_object */
/* ASN1_get_object: Reads a DER header: the class and constructed bits, the tag (including the long form), and the length with asn1_get_length. It returns the constructed bit ored with the indefinite length flag, or 0x80 on error (reason 0x78, too long).
 * Parameters: pp the in/out read pointer, plength receives the content length, ptag the tag, pclass the class, omax the bytes available. */
s32 func_L39_004F9E08(u8 **pp, long *plength, s32 *ptag, s32 *pclass, long omax) {
    s32 i, ret;
    long l;
    u8 *p = *pp;
    s32 tag, xclass, inf;
    long max = omax;

    if (!max) {
        goto err;
    }
    ret = (*p & 0x20);
    xclass = (*p & 0xC0);
    i = *p & 0x1F;
    if (i == 0x1F) {
        p++;
        if (--max == 0) {
            goto err;
        }
        l = 0;
        while (*p & 0x80) {
            l <<= 7L;
            l |= *(p++) & 0x7F;
            if (--max == 0) {
                goto err;
            }
        }
        l <<= 7L;
        l |= *(p++) & 0x7F;
        tag = (s32)l;
    } else {
        tag = i;
        p++;
        if (--max == 0) {
            goto err;
        }
    }
    *ptag = tag;
    *pclass = xclass;
    if (!func_L39_004F9F38(&p, &inf, plength, (s32)max)) {
        goto err;
    }
    *pp = p;
    return ret | inf;
err:
    func_L39_004BC6C8(0xD, 0x6B, 0x78, 0, 0);
    return 0x80;
}
/* localdecomp:end func_L39_004F9E08 */
