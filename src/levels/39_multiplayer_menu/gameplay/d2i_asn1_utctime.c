#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F9B58 */
extern int d2i_ASN1_bytes(int, int, int, int, int);
extern void ERR_put_error(int, int, int, int, int);
extern s32 ASN1_UTCTIME_check(s32);
extern void ASN1_STRING_free(s32);
/* d2i_ASN1_UTCTIME: Decodes a DER UTCTime: reads the string with tag 0x17, then checks it with ASN1_UTCTIME_check. A bad string is freed and gives 0 (reason 0x7B).
 * Parameters: a0 the optional in/out value, a1 the in/out read pointer, a2 the bytes available. */
s32 func_L39_004F9B58(s32 *a, s32 pp, s32 length) {
    s32 p;

    p = d2i_ASN1_bytes((s32)a, pp, length, 0x17, 0);
    if (p == 0) {
        ERR_put_error(0xD, 0x87, 4, 0, 0);
        return 0;
    }
    if (ASN1_UTCTIME_check(p) != 0) {
        return p;
    }
    ERR_put_error(0xD, 0x87, 0x7B, 0, 0);
    if (a != 0 && *a == p) {
        return 0;
    }
    ASN1_STRING_free(p);
    return 0;
}
/* localdecomp:end func_L39_004F9B58 */

/* localdecomp:start func_L39_004F9C00 */
typedef struct {
    s32 length;
    s32 type;
    char *data;
} Asn1String;

extern s32 asn1_utctime_field_min[8]; /* min */
extern s32 asn1_utctime_field_max[8]; /* max */

/* ASN1_UTCTIME_check: from OpenSSL. Checks the text of a UTCTime: type 0x17, at least 11
   characters, two digit year, month, day, hour and minute within their ranges (tables
   `asn1_utctime_field_min` and `asn1_utctime_field_max`), optional seconds, and a Z or a +/-HHMM zone. utc_time is
   the address of the string object. Returns 1 when valid, otherwise 0. */
s32 ASN1_UTCTIME_check(s32 utc_time) {
    Asn1String *utc_string = (Asn1String *)utc_time;
    char *chars;
    s32 value, i, length, pos;

    if (utc_string->type != 0x17) {
        return 0;
    }
    length = utc_string->length;
    chars = utc_string->data;
    pos = 0;
    if (length < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && ((chars[pos] == 'Z') || (chars[pos] == '+') || (chars[pos] == '-'))) {
            i++;
            break;
        }
        if ((chars[pos] < '0') || (chars[pos] > '9')) {
            goto err;
        }
        value = chars[pos] - '0';
        if (++pos > length) {
            goto err;
        }
        if ((chars[pos] < '0') || (chars[pos] > '9')) {
            goto err;
        }
        value = (value * 10) + chars[pos] - '0';
        if (++pos > length) {
            goto err;
        }
        if ((value < asn1_utctime_field_min[i]) || (value > asn1_utctime_field_max[i])) {
            goto err;
        }
    }
    if (chars[pos] == 'Z') {
        pos++;
    } else if ((chars[pos] == '+') || (chars[pos] == '-')) {
        pos++;
        if (pos + 4 > length) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((chars[pos] < '0') || (chars[pos] > '9')) {
                goto err;
            }
            value = chars[pos] - '0';
            pos++;
            if ((chars[pos] < '0') || (chars[pos] > '9')) {
                goto err;
            }
            value = (value * 10) + chars[pos] - '0';
            if ((value < asn1_utctime_field_min[i]) || (value > asn1_utctime_field_max[i])) {
                goto err;
            }
            pos++;
        }
    }
    return (pos == length);
err:
    return 0;
}
/* localdecomp:end func_L39_004F9C00 */

/* localdecomp:start func_L39_004F9E08 */
extern s32 asn1_get_length(u8 **pp, s32 *outp, long *out, s32 n);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* OpenSSL ASN1_get_object */
/* ASN1_get_object: Reads a DER header: the class and constructed bits, the tag (including the long form), and the length with asn1_get_length. It returns the constructed bit ored with the indefinite length flag, or 0x80 on error (reason 0x78, too long).
 * Parameters: pp the in/out read pointer, plength receives the content length, ptag the tag, pclass the class, omax the bytes available. */
s32 ASN1_get_object(u8 **pp, long *plength, s32 *ptag, s32 *pclass, long omax) {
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
    if (!asn1_get_length(&p, &inf, plength, (s32)max)) {
        goto err;
    }
    *pp = p;
    return ret | inf;
err:
    ERR_put_error(0xD, 0x6B, 0x78, 0, 0);
    return 0x80;
}
/* localdecomp:end func_L39_004F9E08 */
