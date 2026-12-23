#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004F9FF8 */
extern void asn1_put_length(u8 **pp, s32 length);

/* OpenSSL ASN1_put_object */
/* ASN1_put_object: Writes an ASN.1 identifier and length: constructed bit, class, tag (long form above 30), then the length (indefinite 0x80 when constructed == 2 and length == 0).
 * Parameters: pp the in/out write pointer, constructed, length, tag, xclass. */
void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass) {
    u8 *p = *pp;
    s32 i;

    i = (constructed) ? 0x20 : 0;
    i |= (xclass & 0xC0);
    if (tag < 31) {
        *(p++) = i | (tag & 0x1F);
    } else {
        *(p++) = i | 0x1F;
        while (tag > 0x7F) {
            *(p++) = (tag & 0x7F) | 0x80;
            tag >>= 7;
        }
        *(p++) = (tag & 0x7F);
    }
    if (constructed == 2 && length == 0) {
        *(p++) = 0x80;
    } else {
        asn1_put_length(&p, length);
    }
    *pp = p;
}
/* localdecomp:end func_L39_004F9FF8 */

/* localdecomp:start func_L39_004FA100 */
/* OpenSSL asn1_put_length */
/* asn1_put_length: Writes a DER length: one byte up to 127, otherwise 0x80 | byte count followed by the big-endian bytes.
 * Parameters: pp the in/out write pointer, length the value. */
void asn1_put_length(u8 **pp, s32 length) {
    u8 *p = *pp;
    s32 i, l;

    if (length <= 127) {
        *(p++) = (u8)length;
    } else {
        l = length;
        for (i = 0; l > 0; i++) {
            l >>= 8;
        }
        *(p++) = i | 0x80;
        l = i;
        while (i-- > 0) {
            p[i] = length & 0xff;
            length >>= 8;
        }
        p += l;
    }
    *pp = p;
}
/* localdecomp:end func_L39_004FA100 */

/* localdecomp:start func_L39_004FA1A0 */
/* from OpenSSL's ASN1_object_size (public library code) */
/* ASN1_object_size: Returns the size of an encoded object: identifier (more bytes for tags of 31 or more), the length field and the content length. An indefinite constructed empty object adds 2.
 * Parameters: constructed, length (content bytes), tag. */
s32 ASN1_object_size(s32 constructed, s32 length, s32 tag) {
    s32 ret;

    ret = length;
    ret++;
    if (tag >= 31) {
        while (tag > 0) {
            tag >>= 7;
            ret++;
        }
    }
    if (length == 0 && constructed == 2) {
        ret += 2;
    }
    ret++;
    if (length > 127) {
        while (length > 0) {
            length >>= 8;
            ret++;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004FA1A0 */

/* localdecomp:start func_L39_004FA228 */
/* OpenSSL asn1_Finish, ee29 library code */
typedef struct {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
} Asn1FinishContext;

extern s32 asn1_check_infinite_end(u8 **, long);

/* asn1_Finish: Checks that a decode finished cleanly. Error 9 when an indefinite-length sequence has no end of contents, error 8 when content bytes are left over or a length is negative.
 * Parameter c is the decode context. Returns 1 when fine, 0 after setting c->error. */
s32 asn1_Finish(Asn1FinishContext *c) {
    if ((c->inf == 0x21) && (!c->eos)) {
        if (!asn1_check_infinite_end(&c->p, c->slen)) {
            c->error = 9;
            return 0;
        }
    }
    if (((c->slen != 0) && !(c->inf & 1)) || ((c->slen < 0) && (c->inf & 1))) {
        c->error = 8;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004FA228 */

/* localdecomp:start func_L39_004FA2A8 */
typedef struct {
    u8 *p;      /* 0x00 */
    s32 eos;   /* 0x04 */
    s32 error;    /* 0x08 */
    s32 tag;    /* 0x0C */
    s32 xclass;    /* 0x10 */
    s32 tag_hdr;   /* 0x14 */
    s64 len;    /* 0x18 */
    s32 f20;    /* 0x20 */
    s32 f24;    /* 0x24 */
    s32 *base;  /* 0x28 */
} Asn1SequenceContext;

extern s32 ASN1_get_object(Asn1SequenceContext *, s64 *, s32 *, s32 *, s64);

/* asn1_GetSequence: Reads a SEQUENCE header at the context's read pointer (`ASN1_get_object`) and prepares to decode its members.
 * Parameters: s is the decode context, left the in/out count of bytes available. Errors in s->error: 6 bad header, 7 not a SEQUENCE (class must be 0x10), 8 length overrun. Returns 1, or 0 on error. */
s32 asn1_GetSequence(Asn1SequenceContext *c, s64 *left) {
    u8 *begin;

    begin = c->p;
    c->tag = ASN1_get_object(c, &c->len, &c->xclass, &c->tag_hdr, *left);
    if (c->tag & 0x80) {
        c->error = 6;
        return 0;
    }
    if (c->xclass != 0x10) {
        c->error = 7;
        return 0;
    }
    *left -= c->p - begin;
    if (c->f20 != 0 && *left < 0) {
        c->error = 8;
        return 0;
    }
    if (c->tag == 0x21) {
        c->len = *c->base + (s32)*left - (s32)c->p;
    }
    c->eos = 0;
    return 1;
}
/* localdecomp:end func_L39_004FA2A8 */

/* localdecomp:start func_L39_004FA380 */
typedef struct {
    s32 len;    /* 0x00 */
    s32 type;   /* 0x04 */
    char *buf;  /* 0x08 */
    s32 fC;     /* 0x0C */
    s64 flags;  /* 0x10 */
} Asn1StringBuffer;

extern void *CRYPTO_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern s32 mp_strlen(const char *);
extern void *mp_memcpy(void *, const void *, s32);

/* ASN1_STRING_set: from OpenSSL. Sets the contents of an ASN1_STRING: copies n bytes of src into
   its buffer, growing it when needed and adding a terminating 0. n < 0 means strlen(src). With a
   null src only the size is set. Returns 1, or 0 on failure. */
s32 ASN1_STRING_set(Asn1StringBuffer *string, const char *src, s32 n) {
    char *dest;
    s32 old_len;
    char *old_buf;
    s32 len;

    if (n < 0) {
        if (src == 0) {
            return 0;
        }
        n = mp_strlen(src);
    }
    len = n;
    old_len = string->len;
    if (old_len < len || string->buf == 0) {
        old_buf = string->buf;
        if (old_buf == 0) {
            string->buf = CRYPTO_malloc(len + 1);
        } else {
            string->buf = crypto_realloc(old_buf, len + 1, 0);
        }
        if (string->buf == 0) {
            string->buf = old_buf;
            return 0;
        }
    }
    string->len = len;
    if (src != 0) {
        dest = string->buf;
        mp_memcpy(dest, src, len);
        string->buf[len] = 0;
    }
    string->flags = 0;
    return 1;
}
/* localdecomp:end func_L39_004FA380 */
