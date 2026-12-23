#include "common.h"

/* localdecomp:start func_L39_004FACB0 */
typedef struct {
    s32 num;
    u8 **data;
} S_004FACB0;

extern s32 func_L39_004FA1A0(s32 constructed, s32 length, s32 tag);
extern void func_L39_004F9FF8(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);

/* OpenSSL i2d_ASN1_SET */
/* i2d_ASN1_SET: Encodes a STACK as a DER SET or SEQUENCE: sums the element sizes (walking from the last element), writes the header, then each element in order.
 * Parameters: a the stack, pp the in/out write pointer (0 to only measure), func the element encoder, ex_tag and ex_class the outer tag and class.
 * Returns the total encoded length, or 0 for a null stack. */
s32 func_L39_004FACB0(S_004FACB0 *stack, u8 **pp, s32 (*encode_elem)(u8 *, u8 **), s32 ex_tag, s32 ex_class) {
    s32 content_len = 0, total_len;
    s32 i;
    u8 *p;

    if (stack == 0) {
        return 0;
    }
    for (i = stack->num - 1; i >= 0; i--) {
        content_len += encode_elem(stack->data[i], 0);
    }
    total_len = func_L39_004FA1A0(1, content_len, ex_tag);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    func_L39_004F9FF8(&p, 1, content_len, ex_tag, ex_class);
    for (i = 0; i < stack->num; i++) {
        encode_elem(stack->data[i], &p);
    }
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004FACB0 */

/* localdecomp:start func_L39_004FADD8 */
/* OpenSSL d2i_ASN1_SET */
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
} ASN1_CTX_004FADD8;

extern void *func_L39_004CC228(void *);
extern s32 func_L39_004F9E08(u8 **, long *, s32 *, s32 *, long);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_0050A5A0(u8 **, long);
extern void func_L39_004FA538(u8 *, s32);
extern s32 func_L39_004CC3E0(void *, void *);
extern void func_L39_004CC510(void *, void *);
extern void func_L39_004CC538(void *);

/* d2i_ASN1_SET: Decodes a DER SET or SEQUENCE of elements into a STACK: checks the outer tag and class, then calls the element decoder until the content is used up. On an element error the already decoded ones are freed.
 * Parameters: a is an optional in/out stack, pp the in/out read pointer, length the bytes available, func the element decoder, free_func its destructor (or 0), ex_tag and ex_class the expected outer tag and class.
 * Returns the stack, or 0 on error (ERR reasons 0x64 bad class, 0x69 bad tag, 0x7D too long, 0x70 element failed). */
void *func_L39_004FADD8(void **out_stack, u8 **pp, long length, void *(*decode_elem)(), void (*free_elem)(void *), s32 ex_tag, s32 ex_class) {
    ASN1_CTX_004FADD8 c;
    void *stack = 0;
    void *elem;

    if (out_stack == 0 || *out_stack == 0) {
        stack = func_L39_004CC228(0);
        if (stack == 0) {
            goto err;
        }
    } else {
        stack = *out_stack;
    }

    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);

    c.inf = func_L39_004F9E08(&c.p, &c.slen, &c.tag, &c.xclass, c.max - c.p);
    if (c.inf & 0x80) {
        goto err;
    }
    if (ex_class != c.xclass) {
        func_L39_004BC6C8(0xD, 0x84, 0x64, 0, 0);
        goto err;
    }
    if (ex_tag != c.tag) {
        func_L39_004BC6C8(0xD, 0x84, 0x69, 0, 0);
        goto err;
    }
    if (c.slen + c.p > c.max) {
        func_L39_004BC6C8(0xD, 0x84, 0x7D, 0, 0);
        goto err;
    }
    if (c.inf == 0x21) {
        c.slen = length + (*pp - c.p);
    }
    c.max = c.p + c.slen;

    while (c.p < c.max) {
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_L39_0050A5A0(&c.p, c.slen))) {
            break;
        }
        elem = decode_elem(0, &c.p, c.slen, c.max - c.p);
        if (elem == 0) {
            func_L39_004BC6C8(0xD, 0x84, 0x70, 0, 0);
            func_L39_004FA538(*pp, c.q - *pp);
            goto err;
        }
        if (!func_L39_004CC3E0(stack, elem)) {
            goto err;
        }
    }
    if (out_stack != 0) {
        *out_stack = stack;
    }
    *pp = c.p;
    return stack;
err:
    if (stack != 0 && (out_stack == 0 || *out_stack != stack)) {
        if (free_elem != 0) {
            func_L39_004CC510(stack, free_elem);
        } else {
            func_L39_004CC538(stack);
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004FADD8 */

/* localdecomp:start func_L39_004FB050 */
/* OpenSSL i2d_ASN1_TYPE */
typedef struct {
    s32 type;
    void *value;
} S_004FB050;

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} SetStr_004FB050;

extern s32 func_L39_004F9340(void *, u8 **);
extern s32 func_L39_004F8A78(void *, u8 **);
extern s32 func_L39_004FAC48(void *, u8 **);
extern s32 func_L39_004F97C0(void *, u8 **);
extern s32 func_L39_0050A098(void *, u8 **, s32, s32);
extern s32 func_L39_004F9B38(void *, u8 **);
extern void *func_0011D380(void *, void *, s32);

/* i2d_ASN1_TYPE: Encodes an ASN1_TYPE (a tagged union) as DER by dispatching on its type: NULL, INTEGER, BIT STRING, OCTET STRING, OBJECT, the string types, UTCTIME, and SET/SEQUENCE, which are copied as already encoded bytes.
 * Parameters: a is the value, pp the in/out write pointer (0 to only measure). Returns the encoded length. */
s32 func_L39_004FB050(S_004FB050 *atype, u8 **pp) {
    s32 len = 0;

    if (atype == 0) {
        return 0;
    }
    switch (atype->type) {
    case 5:
        if (pp != 0) {
            func_L39_004F9FF8(pp, 0, 0, 5, 0);
        }
        len = 2;
        break;
    case 2:
    case 0x102:
        len = func_L39_004F9340(atype->value, pp);
        break;
    case 3:
        len = func_L39_004F8A78(atype->value, pp);
        break;
    case 4:
        len = func_L39_004FAC48(atype->value, pp);
        break;
    case 6:
        len = func_L39_004F97C0(atype->value, pp);
        break;
    case 0x13:
        len = func_L39_0050A098(atype->value, pp, 0x13, 0);
        break;
    case 0x14:
        len = func_L39_0050A098(atype->value, pp, 0x14, 0);
        break;
    case 0x16:
        len = func_L39_0050A098(atype->value, pp, 0x16, 0);
        break;
    case 0x1b:
        len = func_L39_0050A098(atype->value, pp, 0x1b, 0);
        break;
    case 0x1c:
        len = func_L39_0050A098(atype->value, pp, 0x1c, 0);
        break;
    case 0x1e:
        len = func_L39_0050A098(atype->value, pp, 0x1e, 0);
        break;
    case 0x17:
        len = func_L39_004F9B38(atype->value, pp);
        break;
    case 0x10:
    case 0x11:
        if (atype->value == 0) {
            len = 0;
        } else {
            SetStr_004FB050 *raw = atype->value;
            len = raw->length;
            if (pp != 0) {
                func_0011D380(*pp, raw->data, len);
                *pp += len;
            }
        }
        break;
    }
    return len;
}
/* localdecomp:end func_L39_004FB050 */

/* localdecomp:start func_L39_004FB2A0 */
/* LOG func_L39_004FB2A0 (matched):
 * 1. OpenSSL d2i_ASN1_TYPE shape with switch(tag), p/q/max locals: 37 diff -> 11 diff after
 *    ASN1_get_object's last param as long, ASN1_TYPE.value as a union (ptr/boolean/set), p = q before value = 0.
 * 2. Remaining 11 diff were the scheduling of ret->value.set->type = tag (retail keeps it before the stack loads).
 * 3. Wrapping ASN1_STRING in a union (typedef union { struct {...} s; s32 any; }) made the store alias everything: MATCH.
 *    Tried without effect: struct c for the locals, declaration order, types of len/tag/p, temp for the string pointer,
 *    reordering the statements, int/long for flags. */
/* OpenSSL d2i_ASN1_TYPE */
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    long flags;
} STR_004FB2A0;

typedef struct {
    s32 type;
    union {
        void *ptr;
        s32 boolean;
        STR_004FB2A0 *set;
    } value;
} T_004FB2A0;


extern T_004FB2A0 *func_L39_004FB5C8(void);
extern void func_L39_004FB620(T_004FB2A0 *);
extern void func_L39_004FB668(T_004FB2A0 *);
extern s32 func_L39_004F9E08(u8 **, long *, s32 *, s32 *, long);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004F94F0(void *, u8 **, s32);
extern void *func_L39_004F8B88(void *, u8 **, s32);
extern void *func_L39_004FAC68(void *, u8 **, s32);
extern void *func_L39_004F9870(void *, u8 **, s32);
extern void *func_L39_0050A580(void *, u8 **, s32);
extern void *func_L39_00509EA0(void *, u8 **, s32, s32);
extern void *func_L39_004F9B58(void *, u8 **, s32);
extern STR_004FB2A0 *func_L39_004FA460(void);
extern s32 func_L39_004FA380(STR_004FB2A0 *, u8 *, s32);

/* d2i_ASN1_TYPE: Decodes a DER ASN1_TYPE: reads the tag and dispatches to the matching primitive decoder (NULL, INTEGER, BIT STRING, OCTET STRING, OBJECT, strings, UTCTIME, SET/SEQUENCE kept as raw bytes). Any previous content is cleared first.
 * Parameters: a is an optional in/out value, pp the in/out read pointer, length the bytes available.
 * Returns the value, or 0 on error (0x89 too long, 0x6A bad type). */
T_004FB2A0 *func_L39_004FB2A0(T_004FB2A0 **out_type, u8 **pp, long length) {
    T_004FB2A0 *atype = 0;
    u8 *p, *q, *max;
    long len;
    s32 tag, xclass;

    if (out_type == 0 || *out_type == 0) {
        atype = func_L39_004FB5C8();
        if (atype == 0) {
            goto err;
        }
    } else {
        atype = *out_type;
    }
    q = p = *pp;
    max = p + length;
    if (func_L39_004F9E08(&q, &len, &tag, &xclass, length) & 0x80) {
        goto err;
    }
    func_L39_004FB668(atype);
    switch (tag) {
    case 5:
        p = q;
        atype->value.ptr = 0;
        break;
    case 2:
        if ((atype->value.ptr = func_L39_004F94F0(0, &p, max - p)) == 0) goto err;
        break;
    case 3:
        if ((atype->value.ptr = func_L39_004F8B88(0, &p, max - p)) == 0) goto err;
        break;
    case 4:
        if ((atype->value.ptr = func_L39_004FAC68(0, &p, max - p)) == 0) goto err;
        break;
    case 6:
        if ((atype->value.ptr = func_L39_004F9870(0, &p, max - p)) == 0) goto err;
        break;
    case 0x13:
        if ((atype->value.ptr = func_L39_0050A580(0, &p, max - p)) == 0) goto err;
        break;
    case 0x14:
        if ((atype->value.ptr = func_L39_00509EA0(0, &p, max - p, 4)) == 0) goto err;
        break;
    case 0x16:
        if ((atype->value.ptr = func_L39_00509EA0(0, &p, max - p, 0x10)) == 0) goto err;
        break;
    case 0x1b:
        if ((atype->value.ptr = func_L39_00509EA0(0, &p, max - p, 0x80)) == 0) goto err;
        break;
    case 0x1c:
        if ((atype->value.ptr = func_L39_00509EA0(0, &p, max - p, 0x100)) == 0) goto err;
        break;
    case 0x1e:
        if ((atype->value.ptr = func_L39_00509EA0(0, &p, max - p, 0x800)) == 0) goto err;
        break;
    case 0x17:
        if ((atype->value.ptr = func_L39_004F9B58(0, &p, max - p)) == 0) goto err;
        break;
    case 0x10:
    case 0x11:
        if (max - p < len) {
            func_L39_004BC6C8(0xD, 0x85, 0x89, 0, 0);
            goto err;
        }
        if ((atype->value.ptr = func_L39_004FA460()) == 0) goto err;
        atype->value.set->type = tag;
        len += q - p;
        if (!func_L39_004FA380(atype->value.set, p, len)) goto err;
        p += len;
        break;
    default:
        func_L39_004BC6C8(0xD, 0x85, 0x6A, 0, 0);
        goto err;
    }
    atype->type = tag;
    if (out_type != 0) {
        *out_type = atype;
    }
    *pp = p;
    return atype;
err:
    if (atype != 0 && (out_type == 0 || *out_type != atype)) {
        func_L39_004FB620(atype);
    }
    return 0;
}
/* localdecomp:end func_L39_004FB2A0 */
