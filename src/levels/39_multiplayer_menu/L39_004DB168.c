#include "common.h"

/* localdecomp:start func_L39_004DB168 */
typedef struct {
    s32 length;
    void *data;
    s32 size;
} BufMemFreeView_004DB168;

extern void func_0011D534(void *, s32, s32);
extern void func_L39_004BEF28(void *);

/* clear and free a buffer holder (memset then Free) */
/* buf_mem_free: Wipe the entire allocated area of buffer and free both allocations if present. */
void func_L39_004DB168(BufMemFreeView_004DB168 *buffer) {
    if (buffer != 0) {
        if (buffer->data != 0) {
            func_0011D534(buffer->data, 0, buffer->size);
            func_L39_004BEF28(buffer->data);
        }
        func_L39_004BEF28(buffer);
    }
}
/* localdecomp:end func_L39_004DB168 */

/* localdecomp:start func_L39_004DB1C0 */
extern void *func_L39_004BEED8(s32);
extern void *func_L39_004BEF00(void *, s32, s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* grow a buffer holder to n bytes (zeroing the new bytes when they fit); 0 on failure */
/* buf_mem_grow: Resize buffer to length bytes. Return length on success or zero on allocation
 * failure. */
s32 func_L39_004DB1C0(BufMemFreeView_004DB168 *buffer, s32 length) {
    void *storage;
    if (buffer->length < length) {
        if (length <= buffer->size) {
            func_0011D534((u8 *)buffer->data + buffer->length, 0, length - buffer->length);
        } else {
            /* Reserve 16 additional bytes when replacing storage. */
            if (buffer->data == 0) {
                storage = func_L39_004BEED8(length + 0x10);
            } else {
                storage = func_L39_004BEF00(buffer->data, length + 0x10, buffer->size);
            }
            if (storage == 0) {
                func_L39_004BC6C8(7, 0x64, 0x21, 0, 0);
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
} Asn1Integer_004DB298;

typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertificateValue_004DB298;

extern Asn1Integer_004DB298 *func_L39_004F16B0(void *);

/* ssl_get_serial_number: Expose the certificate serial number in out as a borrowed ASN.1 value.
 * Return 1 if available. */
s32 func_L39_004DB298(void *certificate, CertificateValue_004DB298 *out) {
    Asn1Integer_004DB298 *serial;
    s32 ok = 0;

    serial = func_L39_004F16B0(certificate);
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
s32 func_L39_004DB300(void *context, s32 *args, F_004DB300 verify) {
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
} VerificationContext_004DB330;

typedef struct {
    s32 count;
    s32 *items;
} CertificateChain_004DB330;

typedef s32 (*F_004DB330)(VerificationContext_004DB330 *, s32);

extern void func_L39_004F1E08(VerificationContext_004DB330 *, s32, s32, CertificateChain_004DB330 *);
extern s32 func_L39_004EC7C8(void *);
extern void func_L39_004F1F28(VerificationContext_004DB330 *, s32);
extern s32 func_L39_004EC768(void);
extern void func_L39_004F1D78(VerificationContext_004DB330 *, s32, void *);
extern s32 func_L39_004F23A0(VerificationContext_004DB330 *, s32);
extern void func_L39_004F1EC0(VerificationContext_004DB330 *);

/* ssl_verify_chain_with_store: Check the leaf and chain against store at the SSL depth limit.
 * Pass user_data to the selected verifier and return its result. Optionally report the store
 * error. */
s32 func_L39_004DB330(void *ssl, CertificateChain_004DB330 *chain, s32 store, F_004DB330 verify, s32 user_data, s64 *error) {
    VerificationContext_004DB330 ctx;
    s32 result;

    func_L39_004F1E08(&ctx, store, *chain->items, chain);
    if (func_L39_004EC7C8(ssl) >= 0) {
        func_L39_004F1F28(&ctx, func_L39_004EC7C8(ssl));
    }
    func_L39_004F1D78(&ctx, func_L39_004EC768(), ssl);
    if (verify != 0) {
        result = verify(&ctx, user_data);
    } else {
        result = func_L39_004F23A0(&ctx, user_data);
    }
    if (error != 0) {
        *error = ctx.error;
    }
    func_L39_004F1EC0(&ctx);
    return result;
}
/* localdecomp:end func_L39_004DB330 */

/* localdecomp:start func_L39_004DB408 */
typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1Time_004DB408;

typedef struct {
    s32 type;
    s32 reserved;
    u64 length;
    s32 data;
} CertificateValue_004DB408;

extern Asn1Time_004DB408 *func_L39_004F1928(void *);

/* ssl_get_not_after: Expose the certificate expiry time in out as a borrowed ASN.1 value. Return
 * 1 if available. */
s32 func_L39_004DB408(void *certificate, CertificateValue_004DB408 *out) {
    Asn1Time_004DB408 *expiry;
    s32 ok = 0;

    expiry = func_L39_004F1928(certificate);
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

extern Asn1Time_004DB470 *func_L39_004F1918(void *);

/* ssl_get_not_before: Expose the certificate validity start in out as a borrowed ASN.1 value.
 * Return 1 if available. */
s32 func_L39_004DB470(void *certificate, CertificateValue_004DB470 *out) {
    Asn1Time_004DB470 *start;
    s32 ok = 0;

    start = func_L39_004F1918(certificate);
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
} EncodedBytes_004DB4D8;

typedef struct {
    u8 pad0[0xC];
    EncodedBytes_004DB4D8 *encoding;
} DistinguishedName_004DB4D8;

typedef struct {
    s32 type;
    s32 reserved;
    s64 length;
    s32 data;
} CertificateValue_004DB4D8;

extern s32 func_L39_004FA5B0(void *, void *);

/* ssl_get_encoded_name: Refresh the encoded X.509 name and point out at its bytes with tag 0x2D.
 * Return 1 if available. */
s32 func_L39_004DB4D8(DistinguishedName_004DB4D8 *name, CertificateValue_004DB4D8 *out) {
    s32 ok = 0;

    if (func_L39_004FA5B0(name, 0) > 0 && out != 0 && name->encoding != 0) {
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
} ObjectIdentifier_004DB558;

typedef struct {
    u32 length;
    s32 type;
    s32 data;
} Asn1String_004DB558;

typedef struct {
    s32 set_index;
    ObjectIdentifier_004DB558 *object;
    Asn1String_004DB558 *value;
} NameEntry_004DB558;

typedef struct {
    s32 type;
    s32 reserved;
    s64 length;
    s32 data;
} CertificateValue_004DB558;

/* ssl_get_name_entry_parts: Return 1 if either output was requested. Expose the object
 * identifier as ASN.1 tag 6 and the value with its original string type. */
s32 func_L39_004DB558(NameEntry_004DB558 *entry, CertificateValue_004DB558 *oid, CertificateValue_004DB558 *value) {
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
} X509StoreSetVerifyCallbackView_004DB5C0;

/* x509_store_set_verify_callback: Install callback in store and return 1. */
s32 func_L39_004DB5C0(X509StoreSetVerifyCallbackView_004DB5C0 *store, s32 callback) {
    store->verify_callback = callback;
    return 1;
}
/* localdecomp:end func_L39_004DB5C0 */

/* localdecomp:start func_L39_004DB5D0 */
extern void *func_L39_004F39F0(void *, u8 **, s32);
extern void *func_L39_004F3CA8(void *);
extern void func_L39_004BC420(void *);
extern void func_L39_004BC4B0(void *);
extern void func_L39_004F3C40(void *);

/* d2i_pubkey: Decode up to length bytes at cursor and return the public key or null. Replace the
 * optional out reference on success. */
void *func_L39_004DB5D0(void *unused, void **out, u8 **cursor, s32 length) {
    void *encoded;
    void *key;

    encoded = func_L39_004F39F0(0, cursor, length);
    if (encoded == 0) {
        return 0;
    }
    key = func_L39_004F3CA8(encoded);
    if (out != 0 && key != 0) {
        if (*out != 0) {
            func_L39_004BC420(*out);
        }
        *out = key;
        func_L39_004BC4B0(key);
    }
    func_L39_004F3C40(encoded);
    return key;
}
/* localdecomp:end func_L39_004DB5D0 */
