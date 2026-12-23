#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

/* localdecomp:start func_L39_004DB168 */
typedef struct {
    s32 length;
    void *data;
    s32 size;
} BufMem;

extern void mp_memset(void *, s32, s32);
extern void CRYPTO_free(void *);

/* clear and free a buffer holder (memset then Free) */
/* buf_mem_free: Wipe the entire allocated area of buffer and free both allocations if present. */
void buf_mem_free(BufMem *buffer) {
    if (buffer != 0) {
        if (buffer->data != 0) {
            mp_memset(buffer->data, 0, buffer->size);
            CRYPTO_free(buffer->data);
        }
        CRYPTO_free(buffer);
    }
}
/* localdecomp:end func_L39_004DB168 */

/* localdecomp:start func_L39_004DB1C0 */
extern void *CRYPTO_malloc(s32);
extern void *crypto_realloc(void *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);

/* grow a buffer holder to n bytes (zeroing the new bytes when they fit); 0 on failure */
/* buf_mem_grow: Resize buffer to length bytes. Return length on success or zero on allocation
 * failure. */
s32 buf_mem_grow(BufMem *buffer, s32 length) {
    void *storage;
    if (buffer->length < length) {
        if (length <= buffer->size) {
            mp_memset((u8 *)buffer->data + buffer->length, 0, length - buffer->length);
        } else {
            /* Reserve 16 additional bytes when replacing storage. */
            if (buffer->data == 0) {
                storage = CRYPTO_malloc(length + 0x10);
            } else {
                storage = crypto_realloc(buffer->data, length + 0x10, buffer->size);
            }
            if (storage == 0) {
                ERR_put_error(7, 0x64, 0x21, 0, 0);
                length = 0;
                goto end;
            }
            buffer->size = length + 0x10;
            buffer->data = storage;
        }
    }
    buffer->length = length;
end:
    return length;
}
/* localdecomp:end func_L39_004DB1C0 */

LINKER_REMNANT("asm/levels", func_L39_004DB288);

/* localdecomp:start func_L39_004DB298 */
typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1Integer;

typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertAsn1Value;

extern Asn1Integer *x509_get_serial_number(void *);

/* ssl_get_serial_number: Expose the certificate serial number in out as a borrowed ASN.1 value.
 * Return 1 if available. */
s32 ssl_get_serial_number(void *certificate, CertAsn1Value *out) {
    Asn1Integer *serial;
    s32 ok = 0;

    serial = x509_get_serial_number(certificate);
    if (serial != 0 && out != 0) {
        out->length = serial->length;
        out->data = serial->data;
        out->type = serial->type;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_L39_004DB298 */

/* localdecomp:start func_L39_004DB300 */
typedef s32 (*F_004DB300)(void *, s32, s32);

/* ssl_call_verify_callback: Call verify with context and the two callback arguments in reverse
 * order. Return its result or zero if absent. */
s32 ssl_call_verify_callback(void *context, s32 *args, F_004DB300 verify) {
    s32 result = 0;
    if (verify != 0) {
        result = verify(context, args[1], args[0]);
    }
    return result;
}
/* localdecomp:end func_L39_004DB300 */

/* localdecomp:start func_L39_004DB330 */
typedef struct {
    u8 pad0[0x24];
    s32 error;
    u8 pad28[0x18];
} X509StoreCtx;

typedef struct {
    s32 count;
    s32 *items;
} X509Stack;

typedef s32 (*F_004DB330)(X509StoreCtx *, s32);

extern void X509_STORE_CTX_init(X509StoreCtx *, s32, s32, X509Stack *);
extern s32 ssl_get_verify_depth(void *);
extern void func_L39_004F1F28(X509StoreCtx *, s32);
extern s32 ssl_get_ex_data_x509_store_ctx_idx(void);
extern void X509_STORE_CTX_set_ex_data(X509StoreCtx *, s32, void *);
extern s32 X509_verify_cert(X509StoreCtx *, s32);
extern void X509_STORE_CTX_cleanup(X509StoreCtx *);

/* ssl_verify_chain_with_store: Check the leaf and chain against store at the SSL depth limit.
 * Pass user_data to the selected verifier and return its result. Optionally report the store
 * error. */
s32 ssl_verify_chain_with_store(void *ssl, X509Stack *chain, s32 store, F_004DB330 verify, s32 user_data, s64 *error) {
    X509StoreCtx ctx;
    s32 result;

    X509_STORE_CTX_init(&ctx, store, *chain->items, chain);
    if (ssl_get_verify_depth(ssl) >= 0) {
        func_L39_004F1F28(&ctx, ssl_get_verify_depth(ssl));
    }
    X509_STORE_CTX_set_ex_data(&ctx, ssl_get_ex_data_x509_store_ctx_idx(), ssl);
    if (verify != 0) {
        result = verify(&ctx, user_data);
    } else {
        result = X509_verify_cert(&ctx, user_data);
    }
    if (error != 0) {
        *error = ctx.error;
    }
    X509_STORE_CTX_cleanup(&ctx);
    return result;
}
/* localdecomp:end func_L39_004DB330 */

/* localdecomp:start func_L39_004DB408 */
typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1Time;

typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertificateValue_004DB408;

extern Asn1Time *x509_get_not_after(void *);

/* ssl_get_not_after: Expose the certificate expiry time in out as a borrowed ASN.1 value. Return
 * 1 if available. */
s32 ssl_get_not_after(void *certificate, CertificateValue_004DB408 *out) {
    Asn1Time *expiry;
    s32 ok = 0;

    expiry = x509_get_not_after(certificate);
    if (expiry != 0 && out != 0) {
        out->length = expiry->length;
        out->data = expiry->data;
        out->type = expiry->type;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_L39_004DB408 */

/* localdecomp:start func_L39_004DB470 */
typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1Time_004DB470;

typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertificateValue_004DB470;

extern Asn1Time_004DB470 *x509_get_not_before(void *);

/* ssl_get_not_before: Expose the certificate validity start in out as a borrowed ASN.1 value.
 * Return 1 if available. */
s32 ssl_get_not_before(void *certificate, CertificateValue_004DB470 *out) {
    Asn1Time_004DB470 *start;
    s32 ok = 0;

    start = x509_get_not_before(certificate);
    if (start != 0 && out != 0) {
        out->length = start->length;
        out->data = start->data;
        out->type = start->type;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_L39_004DB470 */

/* localdecomp:start func_L39_004DB4D8 */
typedef struct {
    s32 length;
    s32 data;
} X509NameBytes;

typedef struct {
    u8 pad0[0xC];
    X509NameBytes *encoding;
} X509Name;

typedef struct {
    s32 type;
    s32 reserved;
    s64 length;
    s32 data;
} CertificateValue_004DB4D8;

extern s32 i2d_X509_NAME(void *, void *);

/* ssl_get_encoded_name: Refresh the encoded X.509 name and point out at its bytes with tag 0x2D.
 * Return 1 if available. */
s32 ssl_get_encoded_name(X509Name *name, CertificateValue_004DB4D8 *out) {
    s32 ok = 0;

    if (i2d_X509_NAME(name, 0) > 0 && out != 0 && name->encoding != 0) {
        ok = 1;
        out->length = name->encoding->length;
        out->data = name->encoding->data;
        out->type = 0x2D;
    }
    return ok;
}
/* localdecomp:end func_L39_004DB4D8 */

/* localdecomp:start func_L39_004DB558 */
typedef struct {
    s32 short_name;
    s32 long_name;
    s32 nid;
    s32 length;
    s32 data;
} Asn1Object;

typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1String;

typedef struct {
    s32 set_index;
    Asn1Object *object;
    Asn1String *value;
} X509NameEntry;

typedef struct {
    s32 type;
    s32 reserved;
    s64 length;
    s32 data;
} CertificateValue_004DB558;

/* ssl_get_name_entry_parts: Return 1 if either output was requested. Expose the object
 * identifier as ASN.1 tag 6 and the value with its original string type. */
s32 ssl_get_name_entry_parts(X509NameEntry *entry, CertificateValue_004DB558 *oid, CertificateValue_004DB558 *value) {
    s32 ok = 0;
    if (oid != 0) {
        oid->type = 6;
        ok = 1;
        oid->data = entry->object->data;
        oid->length = entry->object->length;
    }
    if (value != 0) {
        ok = 1;
        value->type = entry->value->type;
        value->data = entry->value->data;
        value->length = entry->value->length;
    }
    return ok;
}
/* localdecomp:end func_L39_004DB558 */

/* localdecomp:start func_L39_004DB5C0 */
typedef struct {
    s32 cache;
    s32 certs;
    s32 get_cert_methods;
    s32 verify;
    s32 verify_callback;
} X509Store;

/* x509_store_set_verify_callback: Install callback in store and return 1. */
s32 x509_store_set_verify_callback(X509Store *store, s32 callback) {
    store->verify_callback = callback;
    return 1;
}
/* localdecomp:end func_L39_004DB5C0 */

/* localdecomp:start func_L39_004DB5D0 */
extern void *d2i_X509_PUBKEY(void *, u8 **, s32);
extern void *X509_PUBKEY_get(void *);
extern void ssl_dispatch_key_free(void *);
extern void ssl_dispatch_key_retain(void *);
extern void X509_PUBKEY_free(void *);

/* d2i_pubkey: Decode up to length bytes at cursor and return the public key or null. Replace the
 * optional out reference on success. */
void *d2i_pubkey(void *unused, void **out, u8 **cursor, s32 length) {
    void *encoded;
    void *key;

    encoded = d2i_X509_PUBKEY(0, cursor, length);
    if (encoded == 0) {
        return 0;
    }
    key = X509_PUBKEY_get(encoded);
    if (out != 0 && key != 0) {
        if (*out != 0) {
            ssl_dispatch_key_free(*out);
        }
        *out = key;
        ssl_dispatch_key_retain(key);
    }
    X509_PUBKEY_free(encoded);
    return key;
}
/* localdecomp:end func_L39_004DB5D0 */
