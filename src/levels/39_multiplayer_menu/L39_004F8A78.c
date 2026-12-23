#include "common.h"

/* localdecomp:start func_L39_004F8A78 */
typedef struct S_004F8A78 { s32 length; s32 type; u8 *data; long flags; } S_004F8A78;
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);
extern void *func_0011D380(void *, const void *, unsigned int);

/* i2d_ASN1_BIT_STRING: Encodes an ASN1_BIT_STRING as DER: tag 3, one byte with the number of unused bits (from the flags when bit 3 is set), the data, and the last byte masked to the used bits.
 * Parameters: a is the string, pp the in/out write pointer (0 asks only for the size). Returns the encoded length. */
s32 func_L39_004F8A78(S_004F8A78 *bs, u8 **pp) {
    s32 content_len, size, bits, len;
    u8 *out, *src;

    if (bs == 0) {
        return 0;
    }
    len = bs->length;
    if (len > 0) {
        if (bs->flags & 8) {
            bits = (s32)bs->flags & 7;
        } else {
            bits = 0;
        }
    } else {
        bits = 0;
    }
    content_len = 1 + len;
    size = func_L39_004FA1A0(0, content_len, 3);
    if (pp == 0) {
        return size;
    }
    out = *pp;
    func_L39_004F9FF8(&out, 0, content_len, 3, 0);
    *(out++) = (u8)bits;
    src = bs->data;
    func_0011D380(out, src, len);
    out += len;
    if (len > 0) {
        out[-1] &= (0xFF << bits);
    }
    *pp = out;
    return size;
}
/* localdecomp:end func_L39_004F8A78 */

/* localdecomp:start func_L39_004F8B88 */
typedef struct S_004F8B88 { s32 length; s32 type; u8 *data; s32 pad; s64 flags; } S_004F8B88;

extern S_004F8B88 *func_L39_004FA480(s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004FA4E8(S_004F8B88 *);

/* follows OpenSSL's d2i_ASN1_BIT_STRING */
/* d2i_ASN1_BIT_STRING: Decodes a DER BIT STRING: checks the tag (3) and a non-empty body, reads the unused-bits byte into the low flag bits and copies the data (masking the last byte).
 * Parameters: a is an optional in/out string to reuse, pp the in/out read pointer, length the bytes available.
 * Returns the string, or 0 after ERR_put_error with the reason code (0x65 bad header, 0x74 wrong tag, 0x86 too short, 0x21 out of memory). */
S_004F8B88 *func_L39_004F8B88(S_004F8B88 **a, u8 **pp, s64 length) {
    S_004F8B88 *ret;
    u8 *p;
    u8 *data_copy;
    s64 content_len;
    s32 inf;
    s32 tag;
    s32 xclass;
    s32 code;

    if (a == 0 || *a == 0) {
        if ((ret = func_L39_004FA480(3)) == 0) {
            return 0;
        }
    } else {
        ret = *a;
    }

    p = *pp;
    inf = func_L39_004F9E08(&p, (long *)&content_len, &tag, &xclass, length);
    if (inf & 0x80) {
        code = 0x65;
        goto err;
    }
    if (content_len > length - (p - *pp)) {
        code = 0x65;
        goto err;
    }
    if (tag != 3) {
        code = 0x74;
        goto err;
    }
    if (content_len < 1) {
        code = 0x86;
        goto err;
    }

    code = *p++;
    ret->flags &= ~0xF;
    ret->flags |= 8 | (code & 7);

    if (content_len-- > 1) {
        data_copy = func_L39_004BEED8(content_len);
        if (data_copy == 0) {
            code = 0x21;
            goto err;
        }
        func_0011D380(data_copy, p, content_len);
        data_copy[content_len - 1] &= 0xFF << code;
        p += content_len;
    } else {
        data_copy = 0;
    }

    ret->length = content_len;
    if (ret->data != 0) {
        func_L39_004BEF28(ret->data);
    }
    ret->data = data_copy;
    ret->type = 3;
    if (a != 0) {
        *a = ret;
    }
    *pp = p;
    return ret;
err:
    func_L39_004BC6C8(0xD, 0x7B, code, 0, 0);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L39_004FA4E8(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F8B88 */

/* localdecomp:start func_L39_004F8D78 */
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);

/* i2d_ASN1_BOOLEAN: Encodes a BOOLEAN as DER (tag 1, one content byte).
 * Parameters: a is the value, pp the in/out write pointer (0 asks only for the size). Returns the encoded length (3). */
s32 func_L39_004F8D78(s32 value, u8 **pp) {
    s32 size;
    u8 *out;

    size = func_L39_004FA1A0(0, 1, 1);
    if (pp == 0) {
        return size;
    }
    out = *pp;
    func_L39_004F9FF8(&out, 0, 1, 1, 0);
    *(out++) = (u8)value;
    *pp = out;
    return size;
}
/* localdecomp:end func_L39_004F8D78 */

/* localdecomp:start func_L39_004F8E00 */
extern s32 func_L39_004F9E08(u8 **, long *, s32 *, s32 *, long);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* d2i_ASN1_BOOLEAN: Decodes a DER BOOLEAN. Parameters: a receives the value (optional), pp the in/out read pointer, length the bytes available.
 * Returns the value, or -1 on error (ERR code 0x65 for bad header, 0x75 wrong tag, 0x6C wrong length). */
s32 func_L39_004F8E00(s32 *out, u8 **pp, long length) {
    s32 ret = -1;
    u8 *p;
    long len;
    s32 inf, tag, xclass;
    s32 code = 0;

    p = *pp;
    inf = func_L39_004F9E08(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        code = 0x65;
        goto err;
    }
    if (tag != 1) {
        code = 0x75;
        goto err;
    }
    if (len != 1) {
        code = 0x6C;
        goto err;
    }
    ret = (s32)*(p++);
    if (out != 0) {
        *out = ret;
    }
    *pp = p;
    return ret;
err:
    func_L39_004BC6C8(13, 0x7D, code, 0, 0);
    return ret;
}
/* localdecomp:end func_L39_004F8E00 */

/* localdecomp:start func_L39_004F8EB8 */
typedef struct S_004F8EB8_buf { s32 length; char *data; s32 max; } S_004F8EB8_buf;
typedef struct S_004F8EB8_ctx {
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
} S_004F8EB8_ctx;

extern S_004F8EB8_buf *func_L39_004DB110(void);
extern void func_L39_004DE0C8(void);
extern s32 func_L39_004DB1C0(S_004F8EB8_buf *, s32);
extern s32 func_L39_004DAB90(void *, char *, s32);
extern long func_L39_004DE120(void);
extern long func_L39_004DE0F0(void);
extern void func_L39_004DB168(S_004F8EB8_buf *);

/* ASN1_d2i_bio: follows SSLeay's ASN1_d2i_bio. Reads one DER object from a BIO-like source and
   decodes it: the buffer grows as the header, then the content, are read, eos_depth tracks
   indefinite-length nesting, and the result is passed to decode. new_fn is unused, source is the
   input and out_obj the in/out object. Returns the decoded object, or 0 on a read error (ERR
   codes 0x21 out of memory, 0x80 read failure). */
char *func_L39_004F8EB8(char *(*new_fn)(), char *(*decode)(), void *source, u8 **out_obj) {
    S_004F8EB8_buf *buf;
    u8 *cursor;
    s32 nread;
    char *ret = 0;
    S_004F8EB8_ctx ctx;
    s32 need = 8;
    s32 eos_depth = 0;
    s32 offset = 0;
    s32 filled = 0;

    buf = func_L39_004DB110();
    if (buf == 0) {
        func_L39_004BC6C8(13, 0x68, 0x21, 0, 0);
        return 0;
    }

    func_L39_004DE0C8();
    for (;;) {
        if (need >= (filled - offset)) {
            need -= (filled - offset);
            if (!func_L39_004DB1C0(buf, filled + need)) {
                func_L39_004BC6C8(13, 0x68, 0x21, 0, 0);
                goto err;
            }
            nread = func_L39_004DAB90(source, &buf->data[filled], need);
            if ((nread < 0) && ((filled - offset) == 0)) {
                func_L39_004BC6C8(13, 0x68, 0x80, 0, 0);
                goto err;
            }
            if (nread > 0) {
                filled += nread;
            }
        }

        cursor = (u8 *)&buf->data[offset];
        ctx.p = cursor;
        ctx.inf = func_L39_004F9E08(&ctx.p, &ctx.slen, &ctx.tag, &ctx.xclass, filled - offset);
        if (ctx.inf & 0x80) {
            unsigned long reason;

            reason = (int)(func_L39_004DE120() & 0xFFF);
            if (reason != 0x89) {
                goto err;
            } else {
                func_L39_004DE0F0();
            }
        }
        nread = ctx.p - cursor;
        offset += nread;

        if (ctx.inf & 1) {
            eos_depth++;
            need = 8;
        } else if (eos_depth && (ctx.slen == 0) && (ctx.tag == 0)) {
            eos_depth--;
            if (eos_depth <= 0) {
                break;
            } else {
                need = 8;
            }
        } else {
            need = (s32)ctx.slen;
            if (need > (filled - offset)) {
                need -= (filled - offset);
                if (!func_L39_004DB1C0(buf, filled + need)) {
                    func_L39_004BC6C8(13, 0x68, 0x21, 0, 0);
                    goto err;
                }
                while (need > 0) {
                    nread = func_L39_004DAB90(source, &buf->data[filled], need);
                    if (nread <= 0) {
                        func_L39_004BC6C8(13, 0x68, 0x80, 0, 0);
                        goto err;
                    }
                    filled += nread;
                    need -= nread;
                }
            }
            offset += (s32)ctx.slen;
            if (eos_depth <= 0) {
                break;
            } else {
                need = 8;
            }
        }
    }

    cursor = (u8 *)buf->data;
    ret = decode(out_obj, &cursor, offset);
err:
    if (buf != 0) {
        func_L39_004DB168(buf);
    }
    return ret;
}
/* localdecomp:end func_L39_004F8EB8 */

/* localdecomp:start func_L39_004F9158 */
extern void *func_L39_004DE940(void);
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004DD690(void *, s32);
extern void func_L39_004DD778(void *, void *, s32);
extern void func_L39_004DD7A8(void *, s32, s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_004DE9B8(void *);

/* asn1_i2d_to_stream: Encodes an object to DER in a temporary buffer (fn is its i2d function, arg2 the object) and writes it to a stream opened by func_L39_004DD690(h, arg1), then finishes the write with func_L39_004DD7A8(h, arg3, arg4). The temporary buffer is freed.
 * Returns 1 when the write was started, otherwise 0. */
s32 func_L39_004F9158(s32 (*i2d)(s32, void **), s32 target, s32 obj, s32 extra_a, s32 extra_b) {
    void *stream;
    void *der;
    s32 der_len;
    s32 ok;
    void *cursor;

    ok = 0;
    der = 0;
    stream = func_L39_004DE940();
    if (stream != 0) {
        der_len = i2d(obj, 0);
        if (der_len > 0) {
            der = func_L39_004BEED8(der_len);
            if (der == 0) {
                goto close;
            }
        }
        cursor = der;
        i2d(obj, &cursor);
        if (func_L39_004DD690(stream, target) != 0) {
            ok = 1;
            func_L39_004DD778(stream, der, der_len);
            func_L39_004DD7A8(stream, extra_a, extra_b);
        }
    }
    if (der != 0) {
        func_L39_004BEF28(der);
    }
close:
    if (stream != 0) {
        func_L39_004DE9B8(stream);
    }
    return ok;
}
/* localdecomp:end func_L39_004F9158 */

/* localdecomp:start func_L39_004F9278 */
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);

/* ASN1_dup: Duplicates an ASN.1 object by encoding it with i2d and decoding the bytes again with d2i.
 * Parameters: i2d, d2i the two converters, x the object. Returns the copy, or 0 when x is null or the buffer allocation fails. */
char *func_L39_004F9278(s32 (*i2d)(), char *(*d2i)(), char *x) {
    u8 *der, *cursor;
    long der_len;
    char *copy;

    if (x == 0) {
        return 0;
    }
    der_len = (long)i2d(x, 0);
    der = (u8 *)func_L39_004BEED8((u32)der_len + 10);
    if (der == 0) {
        func_L39_004BC6C8(13, 106, 33, 0, 0);
        return 0;
    }
    cursor = der;
    der_len = i2d(x, &cursor);
    cursor = der;
    copy = d2i(0, &cursor, der_len);
    func_L39_004BEF28(der);
    return copy;
}
/* localdecomp:end func_L39_004F9278 */

/* localdecomp:start func_L39_004F9340 */
typedef struct S_004F9340 { s32 len; s32 type; u8 *data; } S_004F9340;


/* i2d_ASN1_INTEGER: Encodes an ASN1_INTEGER as DER. A positive integer whose first byte is 0x80
   or more gets a zero pad byte; a negative one (type 0x102, stored as a magnitude) with first
   byte above 0x80 gets an 0xFF pad. A null integer or null data returns 0. pp is the in/out
   write pointer (0 asks only for the size). Returns the encoded length. */
s32 func_L39_004F9340(S_004F9340 *integer, u8 **pp) {
    s32 first;
    s32 pad;
    s32 padbyte;
    s32 total;
    s32 type;
    s32 ret;
    u8 *out;
    u8 *src;
    u8 *start;

    pad = 0;
    padbyte = 0;
    if (integer == 0 || integer->data == 0) {
        return 0;
    }
    type = integer->type;
    total = 1;
    if (integer->len != 0) {
        first = integer->data[0];
        if (type == 2 && first >= 0x80) {
            pad = 1;
        } else if (type == 0x102 && first > 0x80) {
            pad = 1;
            padbyte = 0xFF;
        }
        total = integer->len + pad;
    }
    ret = func_L39_004FA1A0(0, total, 2);
    if (pp == 0) {
        return ret;
    }
    out = *pp;
    func_L39_004F9FF8(&out, 0, total, 2, 0);
    if (pad) {
        *out++ = padbyte;
    }
    if (integer->len == 0) {
        *out++ = 0;
    } else if (type == 2) {
        func_0011D380(out, integer->data, integer->len);
        out += integer->len;
    } else {
        start = out;
        src = integer->data;
        for (first = integer->len; first > 0; first--) {
            *out++ = ~*src++ + 1;
        }
        if (!pad) {
            *start |= 0x80;
        }
    }
    *pp = out;
    return ret;
}
/* localdecomp:end func_L39_004F9340 */

/* localdecomp:start func_L39_004F94F0 */
extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* follows OpenSSL's d2i_ASN1_INTEGER */
/* d2i_ASN1_INTEGER: Decodes a DER INTEGER into an ASN1_INTEGER: reads the header, checks the tag is 2, copies the content, and stores a negative number (top bit set) as its magnitude with the type 0x102 (the bytes are negated), dropping a leading 0xFF or 00 byte.
 * Parameters: a an optional in/out value, pp the in/out read pointer, length the bytes available.
 * Returns the value, or 0 on error (reasons 0x65 bad header, 0x71 wrong tag, 0x21 out of memory). */
S_004F8B88 *func_L39_004F94F0(S_004F8B88 **out_int, u8 **pp, long length) {
    S_004F8B88 *ret;
    u8 *p;
    u8 *to;
    u8 *s;
    long len;
    s32 inf;
    s32 tag;
    s32 xclass;
    s32 i;

    if (out_int == 0 || *out_int == 0) {
        if ((ret = func_L39_004FA480(2)) == 0) {
            return 0;
        }
        ret->type = 2;
    } else {
        ret = *out_int;
    }

    p = *pp;
    inf = func_L39_004F9E08(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 0x65;
        goto err;
    }
    if (len > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }
    if (tag != 2) {
        i = 0x71;
        goto err;
    }

    s = func_L39_004BEED8((s32)len + 1);
    if (s == 0) {
        i = 0x21;
        goto err;
    }
    to = s;
    if (*p & 0x80) {
        ret->type = 0x102;
        if (*p == 0xFF) {
            p++;
            len--;
        }
        for (i = len; i > 0; i--) {
            *to++ = ~*p++ + 1;
        }
    } else {
        ret->type = 2;
        if (*p == 0 && len != 1) {
            p++;
            len--;
        }
        func_0011D380(s, p, len);
        p += len;
    }
    if (ret->data != 0) {
        func_L39_004BEF28(ret->data);
    }
    ret->data = s;
    ret->length = len;
    if (out_int != 0) {
        *out_int = ret;
    }
    *pp = p;
    return ret;
err:
    func_L39_004BC6C8(0xD, 0x80, i, 0, 0);
    if (ret != 0 && (out_int == 0 || *out_int != ret)) {
        func_L39_004FA4E8(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F94F0 */

/* localdecomp:start func_L39_004F9728 */
typedef struct S_004F9728 { u32 len; s32 type; u8 *data; } S_004F9728;

/* ASN1_INTEGER_get: Returns the value of an ASN1_INTEGER as a long (negated for the negative type 0x102). A null pointer or a non INTEGER gives 0, and more than 8 bytes gives 0xFFFFFFFF.
 * Parameter p is the integer. */
unsigned long func_L39_004F9728(S_004F9728 *p) {
    s32 neg = 0;
    unsigned long v = 0;
    u32 i;

    if (p == 0) {
        return 0;
    }
    i = p->type;
    if (i == 0x102) {
        neg = 1;
    } else if (i != 2) {
        return 0;
    }
    if (p->len > 8) {
        return 0xFFFFFFFFUL;
    }
    if (p->data == 0) {
        return 0;
    }
    for (i = 0; i < p->len; i++) {
        v <<= 8;
        v |= p->data[i];
    }
    return neg ? -v : v;
}
/* localdecomp:end func_L39_004F9728 */

/* localdecomp:start func_L39_004F97C0 */
typedef struct S_004F97C0 { const char *sn; const char *ln; s32 nid; s32 length; u8 *data; } S_004F97C0;
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);
extern void *func_0011D380(void *, const void *, unsigned int);

/* i2d_ASN1_OBJECT: Encodes an object identifier as DER: the header (tag 6) and the content bytes.
 * Parameters: a the object, pp the in/out write pointer (0 to only measure). Returns the encoded length, or 0 for an empty object. */
s32 func_L39_004F97C0(S_004F97C0 *a, s32 *pp) {
    u8 *p;

    if (a == 0 || a->data == 0) {
        return 0;
    }
    if (pp == 0) {
        return func_L39_004FA1A0(0, a->length, 6);
    }
    p = (u8 *)*pp;
    func_L39_004F9FF8(&p, 0, a->length, 6, 0);
    func_0011D380(p, a->data, a->length);
    p += a->length;
    *pp = (s32)p;
    return a->length;
}
/* localdecomp:end func_L39_004F97C0 */
