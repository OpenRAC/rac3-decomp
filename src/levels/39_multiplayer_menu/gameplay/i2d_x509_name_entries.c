#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/i2d_x509_name_entries.h"

/* localdecomp:start func_L39_004FA638 */
typedef struct {
    s32 num;
    void **data;
} X509NameStack;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 set;
    s32 size;
} X509NameEntry;

typedef struct {
    s32 length;
    u8 *data;
} BufMem;

typedef struct {
    s32 f0;
    X509NameStack *entries;
    s32 modified;
    BufMem *bytes;
} X509Name;

extern s32 ASN1_object_size(s32 constructed, s32 length, s32 tag);
extern void ASN1_put_object(u8 **pp, s32 constructed, s32 length, s32 tag, s32 xclass);
extern s32 i2d_X509_NAME_ENTRY(X509NameEntry *, u8 **);
extern s32 buf_mem_grow(BufMem *, s32);

/* OpenSSL i2d_X509_NAME_entries */
/* i2d_X509_NAME_entries: Rebuilds the cached DER encoding of an X509_NAME: sums the RDN SET sizes (entries with the same set number share a SET), writes the outer SEQUENCE, each SET header and every entry into the name's byte buffer, and clears the modified flag.
 * Parameter a is the name. Returns the encoded length, or -1 when the buffer cannot grow. */
s32 i2d_X509_NAME_entries(X509Name *name) {
    X509NameEntry *entry, *first_entry = 0;
    X509NameStack *rdn_stack;
    BufMem *buf;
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
            content_len += ASN1_object_size(1, size, 0x11);
            first_entry->size = size;
            first_entry = entry;
            size = 0;
            set = entry->set;
        }
        size += i2d_X509_NAME_ENTRY(entry, 0);
    }
    content_len += ASN1_object_size(1, size, 0x11);
    if (first_entry != 0) {
        first_entry->size = size;
    }
    total = ASN1_object_size(1, content_len, 0x10);
    buf = name->bytes;
    if (!buf_mem_grow(buf, total)) {
        goto err;
    }
    p = buf->data;
    ASN1_put_object(&p, 1, content_len, 0x10, 0);
    set = -1;
    for (index = 0; index < rdn_stack->num; index++) {
        entry = rdn_stack->data[index];
        if (set != entry->set) {
            set = entry->set;
            ASN1_put_object(&p, 1, entry->size, 0x11, 0);
        }
        i2d_X509_NAME_ENTRY(entry, &p);
    }
    name->modified = 0;
    return total;
err:
    return -1;
}
/* localdecomp:end func_L39_004FA638 */

/* localdecomp:start func_L39_004FA7F8 */
/* OpenSSL d2i_X509_NAME, built from the M_ASN1_D2I_ macros (see `d2i_X509_CINF`) */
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
} Asn1Ctx;

extern X509Name *X509_NAME_new_004FA7F8(void);
extern void *sk_pop(X509NameStack *);
extern void X509_NAME_ENTRY_free(void *);
extern s32 asn1_GetSequence(Asn1Ctx *, s64 *);
extern void *d2i_ASN1_SET(void *, u8 **, s64, void *, void *, s32, s32);
extern s32 asn1_check_infinite_end(u8 **, long);
extern void *mp_memcpy(void *, void *, s32);
extern s32 asn1_Finish(Asn1Ctx *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void asn1_add_error(u8 *, s32);
extern void X509_NAME_free(X509Name *);
extern u8 D_L39_0050A710[];

/* d2i_X509_NAME: from OpenSSL. Decodes a DER X509_NAME: a SEQUENCE of SETs of name entries. Each
   SET gets its own set number in its entries, and the original encoded bytes are kept in the
   name. name_ptr is an optional in/out name, pp the in/out read pointer and length the bytes
   available. Returns the name, or 0 on error (reason 0xA7). */
void *d2i_X509_NAME(void *name_ptr, u8 **pp, s64 length) {
    X509Name **name_out = name_ptr;
    s32 set = 0, encoded_len;
    s32 idx = 0;
    u8 *encoded_start;
    Asn1Ctx ctx;
    X509Name *ret = 0;

    ctx.pp = pp;
    ctx.q = *pp;
    ctx.error = 4;
    if (name_out == 0 || *name_out == 0) {
        if ((ret = X509_NAME_new_004FA7F8()) == 0) {
            ctx.line = 0xB0;
            goto err;
        }
    } else {
        ret = *name_out;
    }
    encoded_start = *pp;
    if (ret->entries->num > 0) {
        while (ret->entries->num > 0) {
            X509_NAME_ENTRY_free(sk_pop(ret->entries));
        }
    }
    ctx.p = *pp;
    ctx.max = (length == 0) ? 0 : ctx.p + (s32)length;
    if (!asn1_GetSequence(&ctx, &length)) {
        ctx.line = 0xBB;
        goto err;
    }
    for (;;) {
        if (((ctx.inf & 1) == 0) ? (ctx.slen <= 0) : (ctx.eos = asn1_check_infinite_end(&ctx.p, ctx.slen))) {
            break;
        }
        ctx.q = ctx.p;
        if (d2i_ASN1_SET(&ret->entries, &ctx.p, ctx.slen, D_L39_0050A710, X509_NAME_ENTRY_free, 0x11, 0) == 0) {
            ctx.line = 0xC0;
            goto err;
        }
        ctx.slen -= (ctx.p - ctx.q);
        for (; idx < ret->entries->num; idx++) {
            ((X509NameEntry *)ret->entries->data[idx])->set = set;
        }
        set++;
    }
    encoded_len = (s32)(ctx.p - encoded_start);
    if (!buf_mem_grow(ret->bytes, encoded_len)) {
        goto err;
    }
    mp_memcpy(ret->bytes->data, encoded_start, encoded_len);
    ret->bytes->length = encoded_len;
    ret->modified = 0;
    if (!asn1_Finish(&ctx)) {
        ctx.line = 0xCF;
        goto err;
    }
    *pp = ctx.p;
    if (name_out != 0) {
        *name_out = ret;
    }
    return ret;
err:
    ERR_put_error(0xD, 0xA7, ctx.error, 0, 0);
    asn1_add_error(*pp, (s32)(ctx.q - *pp));
    if (ret != 0 && (name_out == 0 || *name_out != ret)) {
        X509_NAME_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004FA7F8 */

/* localdecomp:start func_L39_004FAAB0 */
typedef struct { s32 a; s32 b; s32 ok; s32 c; } S_004FAAB0;
extern void *CRYPTO_malloc(s32);
extern s32 sk_new(s32);
extern s32 buf_mem_new(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
/* same error-record shape as `ASN1_TYPE_new` */
/* X509_NAME_new: Allocates an empty X509_NAME (0x18 bytes): its entry stack and its encoded bytes buffer. Returns 0 when out of memory. */
S_004FAAB0 *X509_NAME_new(void) {
    S_004FAAB0 *p;
    s32 err[12];

    p = CRYPTO_malloc(0x18);
    if (p == 0) {
        err[11] = 0xDB;
        goto fail;
    }
    p->a = 0;
    p->b = sk_new(0);
    if (p->b == 0) {
        err[11] = 0xDE;
        goto fail;
    }
    p->c = buf_mem_new();
    if (p->c == 0) {
        return 0;
    }
    p->ok = 1;
    return p;
fail:
    ERR_put_error(0xD, 0xD4, 0x21, 0, 0);
    return 0;
}
/* localdecomp:end func_L39_004FAAB0 */

/* localdecomp:start func_L39_004FAB48 */
/* OpenSSL X509_NAME_free: sibling call j func_004BEF28 = ee-gcc 2.9 library code */
extern void buf_mem_free(BufMem *);
extern void sk_pop_free(X509NameStack *, void (*)(void *));
extern void CRYPTO_free(void *);

/* X509_NAME_free: Frees an X509_NAME: its encoded bytes, its entries (each one with X509_NAME_ENTRY_free) and the name.
 * Parameter a is the name. */
void X509_NAME_free(X509Name *a) {
    buf_mem_free(a->bytes);
    sk_pop_free(a->entries, X509_NAME_ENTRY_free);
    CRYPTO_free(a);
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
extern void *CRYPTO_malloc(s32);
extern s32 ASN1_OCTET_STRING_new(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* X509_NAME_ENTRY_new: Allocates an empty X509_NAME_ENTRY (0x14 bytes) with a new value string. Returns 0 when out of memory. */
S_004FAB88 *X509_NAME_ENTRY_new(void)
{
    S_004FAB88 *ret = 0;
    ASN1_CTX_004FAB88 c;

    ret = CRYPTO_malloc(0x14);
    if (ret != 0) {
        ret->f0 = 0;
        ret->f4 = 0;
        ret->fC = 0;
        ret->f8 = ASN1_OCTET_STRING_new();
        return ret->f8 ? ret : 0;
    }
    c.line = 0xEE;
    ERR_put_error(0xD, 0xD3, 0x21, 0, 0);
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
extern void ASN1_OBJECT_free(void *);
extern void ASN1_STRING_free(void *);
extern void CRYPTO_free(void *);

/* X509_NAME_ENTRY_free: Frees a name entry: its attribute object, its value string and the entry. A null pointer is ignored.
 * Parameter arg0 is the entry. */
void X509_NAME_ENTRY_free(void *entry_ptr) {
    S_004FAC00 *a = entry_ptr;

    if (a != 0) {
        ASN1_OBJECT_free(a->object);
        ASN1_STRING_free(a->value);
        CRYPTO_free(a);
    }
}
/* localdecomp:end func_L39_004FAC00 */
