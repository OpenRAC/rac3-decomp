#include "common.h"

/* localdecomp:start func_L39_00509EA0 */
/* OpenSSL's d2i_ASN1_type_bytes (crypto/asn1/a_bytes.c) */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} ASN1_STRING_00509EA0;

extern s32 func_L39_004F9E08(u8 **, long *, s32 *, s32 *, long);
extern void *func_L39_004F8B88(void *, u8 **, long);
extern void *func_L39_004FA460(void);
extern void *func_L39_004BEED8(s32);
extern void *func_0011D380(void *, const void *, unsigned int);
extern void func_L39_004BEF28(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern unsigned long D_L39_0046F218[];

/* d2i_ASN1_type_bytes: Decodes a DER string of any type allowed by the mask type (the table
   D_L39_0046F218 maps each tag to the allowed types): reads the header, checks the tag and the
   length, and copies the content into an ASN1_STRING with a terminating zero. A BIT STRING (tag
   3) is handed to the BIT STRING decoder. Parameters: out_string_addr an optional in/out string,
   cursor_addr the in/out read pointer, avail the bytes available, type the allowed type mask.
   Returns the string, or 0 on error (reasons 0x65 bad header, 0x87 bad tag, 0x96 wrong type,
   0x21 out of memory). */
s32 func_L39_00509EA0(s32 out_string_addr, s32 cursor_addr, s32 avail, s32 type) {
    ASN1_STRING_00509EA0 **out_string = (ASN1_STRING_00509EA0 **)out_string_addr;
    u8 **cursor = (u8 **)cursor_addr;
    long length = avail;
    ASN1_STRING_00509EA0 *string = 0;
    u8 *read_pos, *content;
    long len;
    s32 inf, tag, xclass;
    s32 reason = 0;

    read_pos = *cursor;
    inf = func_L39_004F9E08(&read_pos, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        reason = 0x65;
        goto err;
    }
    if (len > length - (read_pos - *cursor)) {
        reason = 0x65;
        goto err;
    }

    if (tag >= 32) {
        reason = 0x87;
        goto err;
    }
    if (!(D_L39_0046F218[tag] & type)) {
        reason = 0x96;
        goto err;
    }

    if (tag == 3) {
        return (s32)func_L39_004F8B88(out_string, cursor, length);
    }

    if (out_string == 0 || *out_string == 0) {
        if ((string = func_L39_004FA460()) == 0) {
            return 0;
        }
    } else {
        string = *out_string;
    }

    if (len != 0) {
        content = func_L39_004BEED8((s32)len + 1);
        if (content == 0) {
            reason = 0x21;
            goto err;
        }
        func_0011D380(content, read_pos, (s32)len);
        content[len] = '\0';
        read_pos += len;
    } else {
        content = 0;
    }

    if (string->data != 0) {
        func_L39_004BEF28(string->data);
    }
    string->length = (s32)len;
    string->data = content;
    string->type = tag;
    if (out_string != 0) {
        *out_string = string;
    }
    *cursor = read_pos;
    return (s32)string;
err:
    func_L39_004BC6C8(13, 0x86, reason, 0, 0);
    if (string != 0 && (out_string == 0 || *out_string != string)) {
        func_L39_004FA4E8(string);
    }
    return 0;
}
/* localdecomp:end func_L39_00509EA0 */

/* localdecomp:start func_L39_0050A098 */
/* log: i2d_ASN1_bytes shape */
extern s32 func_L39_004F8A78(void *, u8 **);
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(u8 **, s32, s32, s32, s32);

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} S_0050A098;

/* i2d_ASN1_bytes: Encodes an ASN1_STRING as DER with the given tag and class: header, then the
   raw bytes (a BIT STRING goes through its own encoder). Parameters: str the string, pp the
   in/out write pointer (0 to only measure), tag, xclass. Returns the encoded length. */
s32 func_L39_0050A098(S_0050A098 *str, u8 **pp, s32 tag, s32 xclass) {
    s32 content_len, total_len, constructed;
    u8 *write_pos;

    if (str == 0) {
        return 0;
    }
    if (tag == 3) {
        return func_L39_004F8A78(str, pp);
    }
    content_len = str->length;
    total_len = func_L39_004FA1A0(0, content_len, tag);
    if (pp == 0) {
        return total_len;
    }
    write_pos = *pp;
    if (tag == 16 || tag == 17) {
        constructed = 1;
    } else {
        constructed = 0;
    }
    func_L39_004F9FF8(&write_pos, constructed, content_len, tag, xclass);
    func_0011D380(write_pos, str->data, str->length);
    write_pos += str->length;
    *pp = write_pos;
    return total_len;
}
/* localdecomp:end func_L39_0050A098 */

/* localdecomp:start func_L39_0050A178 */
/* OpenSSL's d2i_ASN1_bytes (crypto/asn1/a_bytes.c) */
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
} ASN1_CTX_0050A178;

typedef struct {
    u32 length;
    s32 type;
    u8 *data;
} ASN1_STRING_0050A178;

extern s32 func_L39_004F9E08(u8 **, long *, s32 *, s32 *, long);
extern void *func_L39_004FA460(void);
extern void *func_L39_004BEED8(s32);
extern void *func_0011D380(void *, const void *, unsigned int);
extern void func_L39_004BEF28(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_0050A3C8(void *, void *);

/* d2i_ASN1_bytes: Decodes a DER string with an explicit tag, either as one primitive piece or as
   a constructed (or indefinite length) string whose pieces are joined by asn1_collate_primitive.
   Parameters: out_string_addr an optional in/out string, cursor_addr the in/out read pointer,
   avail the bytes available, expected_tag the tag, expected_class the class. Returns the string,
   or 0 on error. */
s32 func_L39_0050A178(s32 out_string_addr, s32 cursor_addr, s32 avail, s32 expected_tag, s32 expected_class) {
    ASN1_STRING_0050A178 **out_string = (ASN1_STRING_0050A178 **)out_string_addr;
    u8 **cursor = (u8 **)cursor_addr;
    long length = avail;
    ASN1_STRING_0050A178 *string = 0;
    u8 *read_pos, *content;
    long len;
    s32 inf, tag, xclass;
    s32 reason = 0;

    if (out_string == 0 || *out_string == 0) {
        if ((string = func_L39_004FA460()) == 0) {
            return 0;
        }
    } else {
        string = *out_string;
    }

    read_pos = *cursor;
    inf = func_L39_004F9E08(&read_pos, &len, &tag, &xclass, length);
    if ((inf & 0x80) || len > length - (read_pos - *cursor)) {
        reason = 0x65;
        goto err;
    }

    if (tag != expected_tag) {
        reason = 0x95;
        goto err;
    }

    if (inf & 0x20) {
        ASN1_CTX_0050A178 collate;

        collate.pp = cursor;
        collate.p = read_pos;
        collate.inf = inf;
        collate.slen = len;
        collate.tag = expected_tag;
        collate.xclass = expected_class;
        collate.max = (length == 0) ? 0 : (read_pos + length);
        if (!func_L39_0050A3C8(string, &collate)) {
            goto err;
        } else {
            read_pos = collate.p;
        }
    } else {
        if (len != 0) {
            if (string->length < len + 1 || string->data == 0) {
                if (string->data != 0) {
                    func_L39_004BEF28(string->data);
                }
                content = func_L39_004BEED8((s32)len + 1);
                if (content == 0) {
                    reason = 0x21;
                    goto err;
                }
            } else {
                content = string->data;
            }
            func_0011D380(content, read_pos, (s32)len);
            content[len] = '\0';
            read_pos += len;
        } else {
            content = 0;
            if (string->data != 0) {
                func_L39_004BEF28(string->data);
            }
        }

        string->length = (s32)len;
        string->data = content;
        string->type = expected_tag;
    }

    if (out_string != 0) {
        *out_string = string;
    }
    *cursor = read_pos;
    return (s32)string;
err:
    if (string != 0 && (out_string == 0 || *out_string != string)) {
        func_L39_004FA4E8(string);
    }
    func_L39_004BC6C8(13, 0x7E, reason, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_0050A178 */

/* localdecomp:start func_L39_0050A3C8 */
/* OpenSSL's asn1_collate_primitive (crypto/asn1/asn1_lib.c) */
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
} ASN1_CTX_0050A3C8;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} ASN1_STRING_0050A3C8;

typedef struct {
    s32 length;
    u8 *data;
    s32 max;
} BUF_MEM_0050A3C8;

extern s32 func_L39_0050A178(s32, s32, s32, s32, s32);
extern s32 func_L39_0050A5A0(void **, s32);
extern s32 func_L39_004DB1C0(void *, s32);
extern void *func_0011D380(void *, const void *, unsigned int);
extern s32 func_L39_004FA228(void *);
extern void func_L39_004BEF28(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* asn1_collate_primitive: Joins the pieces of a constructed string into one buffer: it reads
   each primitive piece, checks its tag, and appends its content, growing the buffer as needed;
   the nested and indefinite length forms are followed. Parameters: string_arg the in/out string,
   collate_arg the decoding state (read pointer, end, piece tag and class). Returns 1 on success,
   0 on error. */
s32 func_L39_0050A3C8(void *string_arg, void *collate_arg) {
    ASN1_STRING_0050A3C8 *string = string_arg;
    ASN1_CTX_0050A3C8 *collate = collate_arg;
    ASN1_STRING_0050A3C8 *piece = 0;
    BUF_MEM_0050A3C8 joined;
    s32 total_len;

    joined.length = 0;
    joined.max = 0;
    joined.data = 0;

    if (string == 0) {
        collate->error = 0x23;
        goto err;
    }

    total_len = 0;
    for (;;) {
        if (collate->inf & 1) {
            collate->eos = func_L39_0050A5A0((void **)&collate->p, collate->max - collate->p);
            if (collate->eos) {
                break;
            }
        } else {
            if (collate->slen <= 0) {
                break;
            }
        }

        collate->q = collate->p;
        if (func_L39_0050A178((s32)&piece, (s32)&collate->p, collate->max - collate->p, collate->tag, collate->xclass) == 0) {
            collate->error = 0x80D;
            goto err;
        }

        if (!func_L39_004DB1C0(&joined, total_len + piece->length)) {
            collate->error = 0x807;
            goto err;
        }
        func_0011D380(&joined.data[total_len], piece->data, piece->length);
        if (!(collate->inf & 1)) {
            collate->slen -= collate->p - collate->q;
        }
        total_len += piece->length;
    }

    if (!func_L39_004FA228(collate)) {
        goto err;
    }

    string->length = total_len;
    if (string->data != 0) {
        func_L39_004BEF28(string->data);
    }
    string->data = joined.data;
    if (piece != 0) {
        func_L39_004FA4E8(piece);
    }
    return 1;
err:
    func_L39_004BC6C8(13, 0x67, collate->error, 0, 0);
    if (piece != 0) {
        func_L39_004FA4E8(piece);
    }
    if (joined.data != 0) {
        func_L39_004BEF28(joined.data);
    }
    return 0;
}
/* localdecomp:end func_L39_0050A3C8 */
