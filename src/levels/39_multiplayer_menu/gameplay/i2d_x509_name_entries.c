#include "common.h"

/* localdecomp:start func_L39_004FA638 */
typedef struct {
    s32 num;
    void **data;
} S_STACK_004FA638;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 set;
    s32 size;
} S_ENTRY_004FA638;

typedef struct {
    s32 length;
    u8 *data;
} S_BUF_004FA638;

typedef struct {
    s32 f0;
    S_STACK_004FA638 *entries;
    s32 modified;
    S_BUF_004FA638 *bytes;
} S_NAME_004FA638;

extern s32 func_L39_004FA1A0(s32 constructed, s32 length, s32 tag);
extern void func_L39_004F9FF8(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 func_L39_0050A648(S_ENTRY_004FA638 *, u8 **);
extern s32 func_L39_004DB1C0(S_BUF_004FA638 *, s32);

/* OpenSSL i2d_X509_NAME_entries */
/* i2d_X509_NAME_entries: Rebuilds the cached DER encoding of an X509_NAME: sums the RDN SET sizes (entries with the same set number share a SET), writes the outer SEQUENCE, each SET header and every entry into the name's byte buffer, and clears the modified flag.
 * Parameter a is the name. Returns the encoded length, or -1 when the buffer cannot grow. */
s32 func_L39_004FA638(S_NAME_004FA638 *name) {
    S_ENTRY_004FA638 *entry, *first_entry = 0;
    S_STACK_004FA638 *rdn_stack;
    S_BUF_004FA638 *buf;
    s32 set = 0, total, content_len = 0;
    s32 index;
    u8 *p;
    s32 size = 0;

    rdn_stack = name->entries;
    for (index = 0; index < rdn_stack->num; index++) {
        entry = rdn_stack->data[index];
        if (first_entry == 0) {
            first_entry = entry;
            size = 0;
        }
        if (entry->set != set) {
            content_len += func_L39_004FA1A0(1, size, 0x11);
            first_entry->size = size;
            first_entry = entry;
            size = 0;
            set = entry->set;
        }
        size += func_L39_0050A648(entry, 0);
    }
    content_len += func_L39_004FA1A0(1, size, 0x11);
    if (first_entry != 0) {
        first_entry->size = size;
    }
    total = func_L39_004FA1A0(1, content_len, 0x10);
    buf = name->bytes;
    if (!func_L39_004DB1C0(buf, total)) {
        goto err;
    }
    p = buf->data;
    func_L39_004F9FF8(&p, 1, content_len, 0x10, 0);
    set = -1;
    for (index = 0; index < rdn_stack->num; index++) {
        entry = rdn_stack->data[index];
        if (set != entry->set) {
            set = entry->set;
            func_L39_004F9FF8(&p, 1, entry->size, 0x11, 0);
        }
        func_L39_0050A648(entry, &p);
    }
    name->modified = 0;
    return total;
err:
    return -1;
}
/* localdecomp:end func_L39_004FA638 */

/* localdecomp:start func_L39_004FA7F8 */
/* OpenSSL d2i_X509_NAME, built from the M_ASN1_D2I_ macros (see func_L39_004F2DF8) */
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
} ASN1_CTX_004FA7F8;

extern S_NAME_004FA638 *func_L39_004FAAB0_004FA7F8(void);
extern void *func_L39_004CC408(S_STACK_004FA638 *);
extern void func_L39_004FAC00(void *);
extern s32 func_L39_004FA2A8(ASN1_CTX_004FA7F8 *, s64 *);
extern void *func_L39_004FADD8(void *, u8 **, s64, void *, void *, s32, s32);
extern s32 func_L39_0050A5A0(u8 **, long);
extern void *func_0011D380(void *, void *, s32);
extern s32 func_L39_004FA228(ASN1_CTX_004FA7F8 *);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004FA538(u8 *, s32);
extern void func_L39_004FAB48(S_NAME_004FA638 *);
extern u8 D_L39_0050A710[];

/* d2i_X509_NAME: from OpenSSL. Decodes a DER X509_NAME: a SEQUENCE of SETs of name entries. Each
   SET gets its own set number in its entries, and the original encoded bytes are kept in the
   name. name_ptr is an optional in/out name, pp the in/out read pointer and length the bytes
   available. Returns the name, or 0 on error (reason 0xA7). */
void *func_L39_004FA7F8(void *name_ptr, u8 **pp, s64 length) {
    S_NAME_004FA638 **name_out = name_ptr;
    s32 set = 0, encoded_len;
    s32 idx = 0;
    u8 *encoded_start;
    ASN1_CTX_004FA7F8 ctx;
    S_NAME_004FA638 *ret = 0;

    ctx.pp = pp;
    ctx.q = *pp;
    ctx.error = 4;
    if (name_out == 0 || *name_out == 0) {
        if ((ret = func_L39_004FAAB0_004FA7F8()) == 0) {
            ctx.line = 0xB0;
            goto err;
        }
    } else {
        ret = *name_out;
    }
    encoded_start = *pp;
    if (ret->entries->num > 0) {
        while (ret->entries->num > 0) {
            func_L39_004FAC00(func_L39_004CC408(ret->entries));
        }
    }
    ctx.p = *pp;
    ctx.max = (length == 0) ? 0 : ctx.p + (s32)length;
    if (!func_L39_004FA2A8(&ctx, &length)) {
        ctx.line = 0xBB;
        goto err;
    }
    for (;;) {
        if (((ctx.inf & 1) == 0) ? (ctx.slen <= 0) : (ctx.eos = func_L39_0050A5A0(&ctx.p, ctx.slen))) {
            break;
        }
        ctx.q = ctx.p;
        if (func_L39_004FADD8(&ret->entries, &ctx.p, ctx.slen, D_L39_0050A710, func_L39_004FAC00, 0x11, 0) == 0) {
            ctx.line = 0xC0;
            goto err;
        }
        ctx.slen -= (ctx.p - ctx.q);
        for (; idx < ret->entries->num; idx++) {
            ((S_ENTRY_004FA638 *)ret->entries->data[idx])->set = set;
        }
        set++;
    }
    encoded_len = (s32)(ctx.p - encoded_start);
    if (!func_L39_004DB1C0(ret->bytes, encoded_len)) {
        goto err;
    }
    func_0011D380(ret->bytes->data, encoded_start, encoded_len);
    ret->bytes->length = encoded_len;
    ret->modified = 0;
    if (!func_L39_004FA228(&ctx)) {
        ctx.line = 0xCF;
        goto err;
    }
    *pp = ctx.p;
    if (name_out != 0) {
        *name_out = ret;
    }
    return ret;
err:
    func_L39_004BC6C8(0xD, 0xA7, ctx.error, 0, 0);
    func_L39_004FA538(*pp, (s32)(ctx.q - *pp));
    if (ret != 0 && (name_out == 0 || *name_out != ret)) {
        func_L39_004FAB48(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004FA7F8 */

/* localdecomp:start func_L39_004FAAB0 */
typedef struct { s32 a; s32 b; s32 ok; s32 c; } S_004FAAB0;
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004CC228(s32);
extern s32 func_L39_004DB110(void);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
/* same error-record shape as func_L39_004FB5C8 */
/* X509_NAME_new: Allocates an empty X509_NAME (0x18 bytes): its entry stack and its encoded bytes buffer. Returns 0 when out of memory. */
S_004FAAB0 *func_L39_004FAAB0(void) {
    S_004FAAB0 *p;
    s32 err[12];

    p = func_L39_004BEED8(0x18);
    if (p == 0) {
        err[11] = 0xDB;
        goto fail;
    }
    p->a = 0;
    p->b = func_L39_004CC228(0);
    if (p->b == 0) {
        err[11] = 0xDE;
        goto fail;
    }
    p->c = func_L39_004DB110();
    if (p->c == 0) {
        return 0;
    }
    p->ok = 1;
    return p;
fail:
    func_L39_004BC6C8(0xD, 0xD4, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004FAAB0 */

/* localdecomp:start func_L39_004FAB48 */
/* OpenSSL X509_NAME_free: sibling call j func_004BEF28 = ee-gcc 2.9 library code */
extern void func_L39_004DB168(S_BUF_004FA638 *);
extern void func_L39_004CC510(S_STACK_004FA638 *, void (*)(void *));
extern void func_L39_004BEF28(void *);

/* X509_NAME_free: Frees an X509_NAME: its encoded bytes, its entries (each one with X509_NAME_ENTRY_free) and the name.
 * Parameter a is the name. */
void func_L39_004FAB48(S_NAME_004FA638 *a) {
    func_L39_004DB168(a->bytes);
    func_L39_004CC510(a->entries, func_L39_004FAC00);
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004FAB48 */

/* localdecomp:start func_L39_004FAB88 */
typedef struct ASN1_CTX_004FAB88 {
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
} ASN1_CTX_004FAB88;

typedef struct S_004FAB88 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_004FAB88;
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004FA460(void);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* X509_NAME_ENTRY_new: Allocates an empty X509_NAME_ENTRY (0x14 bytes) with a new value string. Returns 0 when out of memory. */
S_004FAB88 *func_L39_004FAB88(void)
{
    S_004FAB88 *ret = 0;
    ASN1_CTX_004FAB88 c;

    ret = func_L39_004BEED8(0x14);
    if (ret != 0) {
        ret->f0 = 0;
        ret->f4 = 0;
        ret->fC = 0;
        ret->f8 = func_L39_004FA460();
        return ret->f8 ? ret : 0;
    }
    c.line = 0xEE;
    func_L39_004BC6C8(0xD, 0xD3, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004FAB88 */

/* localdecomp:start func_L39_004FAC00 */
/* OpenSSL X509_NAME_ENTRY_free: sibling call j func_004BEF28 = ee-gcc 2.9 library code */
typedef struct {
    s32 f0;
    void *object;
    void *value;
} S_004FAC00;
extern void func_L39_004F9A88(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BEF28(void *);

/* X509_NAME_ENTRY_free: Frees a name entry: its attribute object, its value string and the entry. A null pointer is ignored.
 * Parameter arg0 is the entry. */
void func_L39_004FAC00(void *entry_ptr) {
    S_004FAC00 *a = entry_ptr;

    if (a != 0) {
        func_L39_004F9A88(a->object);
        func_L39_004FA4E8(a->value);
        func_L39_004BEF28(a);
    }
}
/* localdecomp:end func_L39_004FAC00 */
