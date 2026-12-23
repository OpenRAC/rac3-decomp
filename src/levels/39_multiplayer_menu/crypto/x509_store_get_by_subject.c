#include "common.h"

/* localdecomp:start func_L39_004F1BB8 */
/* OpenSSL 0.9.6 X509_STORE_get_by_subject (x509_lu.c), sk_num/sk_value inlined */
typedef struct { s32 num; void **data; } STACK_004F1BB8;
typedef struct { s32 cache; STACK_004F1BB8 *objs; STACK_004F1BB8 *get_cert_methods; } STORE_004F1BB8;
typedef struct { STORE_004F1BB8 *ctx; s32 current_method; } CTX_004F1BB8;
typedef struct { s32 type; void *ptr; } OBJ_004F1BB8;

extern OBJ_004F1BB8 *func_L39_004F1CA0(STACK_004F1BB8 *, s32, void *);
extern s32 func_L39_00505EA8(void *, s32, void *, OBJ_004F1BB8 *);
extern void func_L39_00505F88(OBJ_004F1BB8 *);

/* X509_STORE_get_by_subject: Looks a certificate or CRL up by its subject name: first in the objects already cached in the store, then by asking each lookup method in turn (from the context current_method on). A hit is copied into ret and its reference count is raised. Returns 1 when found, 0 when not, and a negative value when a method failed.
 * Parameters: vs the verify context, type the object type (1 certificate), name the subject, ret receives the object. */
s32 func_L39_004F1BB8(CTX_004F1BB8 *vs, s32 type, void *name, OBJ_004F1BB8 *ret) {
    STORE_004F1BB8 *store = vs->ctx;
    void *lookup;
    OBJ_004F1BB8 looked_up, *found;
    s32 i, status;

    found = func_L39_004F1CA0(store->objs, type, name);

    if (found == 0) {
        for (i = vs->current_method; i < store->get_cert_methods->num; i++) {
            lookup = store->get_cert_methods->data[i];
            status = func_L39_00505EA8(lookup, type, name, &looked_up);
            if (status < 0) {
                vs->current_method = status;
                return status;
            } else if (status) {
                found = &looked_up;
                break;
            }
        }
        vs->current_method = 0;
        if (found == 0)
            return 0;
    }

    ret->type = found->type;
    ret->ptr = found->ptr;

    func_L39_00505F88(ret);

    return 1;
}
/* localdecomp:end func_L39_004F1BB8 */

/* localdecomp:start func_L39_004F1CA0 */
/* OpenSSL 0.9.6 X509_OBJECT_retrieve_by_subject (x509_lu.c) */
typedef struct { s32 version; void *cert_info; s32 pad[6]; } X509_004F1CA0;
typedef struct { s32 pad[5]; void *subject; s32 pad2[6]; } CINF_004F1CA0;

extern OBJ_004F1BB8 *func_L39_004BCDE0(STACK_004F1BB8 *, OBJ_004F1BB8 *);

/* X509_OBJECT_retrieve_by_subject: Finds a cached object of the given type whose subject matches
   name, by searching the objects stack with a dummy key object (only certificates, type 1, are
   built). Returns the object or 0. */
OBJ_004F1BB8 *func_L39_004F1CA0(STACK_004F1BB8 *objects, s32 type, void *name) {
    OBJ_004F1BB8 key;
    X509_004F1CA0 key_cert;
    CINF_004F1CA0 key_info;

    key.type = type;
    switch (type) {
    case 1:
        key.ptr = &key_cert;
        key_cert.cert_info = &key_info;
        key_info.subject = name;
        break;
    }
    return func_L39_004BCDE0(objects, &key);
}
/* localdecomp:end func_L39_004F1CA0 */

/* localdecomp:start func_L39_004F1CE0 */
/* OpenSSL 0.9.6 X509_STORE_CTX_get_ex_new_index (x509_vfy.c) */
extern void *D_L39_0046D500 __attribute__((section(".data")));
extern s32 D_L39_0046D504 __attribute__((section(".data")));
extern s32 func_L39_004DEC08(s32, void **, s32, void *, void *, void *, void *);

/* X509_STORE_CTX_get_ex_new_index: Registers a new ex_data slot for verify contexts with the given callbacks and returns its index.
 * Parameters: argl, argp, new_func, dup_func, free_func the slot description. */
s32 func_L39_004F1CE0(s32 argl, void *argp, void *new_func, void *dup_func, void *free_func) {
    D_L39_0046D504++;
    return func_L39_004DEC08(D_L39_0046D504 - 1, &D_L39_0046D500, argl, argp, new_func, dup_func, free_func);
}
/* localdecomp:end func_L39_004F1CE0 */

/* localdecomp:start func_L39_004F1D30 */
/* OpenSSL 0.9.6: free the X509_STORE_CTX ex_data method stack */
extern void *D_L39_0046D500 __attribute__((section(".data")));
extern s32 D_L39_0046D504 __attribute__((section(".data")));
extern void func_L39_004DEBF0(void *);
extern void func_L39_004CC510(void *, void *);

/* x509_store_ctx_ex_data_cleanup: Frees the stack of ex_data methods of verify contexts and resets its counters. Returns 1. */
s32 func_L39_004F1D30(void) {
    if (D_L39_0046D500 != 0) {
        func_L39_004CC510(D_L39_0046D500, func_L39_004DEBF0);
        D_L39_0046D500 = 0;
        D_L39_0046D504 = 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004F1D30 */

/* localdecomp:start func_L39_004F1D78 */
/* OpenSSL 0.9.6 X509_STORE_CTX_set_ex_data (x509_vfy.c) */
typedef struct {
    s32 pad0[11];
    struct { void *sk; s32 dummy; } ex_data;
} CTX_004F1D78;

extern s32 func_L39_004DED48(void *, s32, void *);

/* X509_STORE_CTX_set_ex_data: Stores a value in an ex_data slot of a verify context.
 * Parameters: ctx the context, idx the slot, data the value. Returns the result of CRYPTO_set_ex_data. */
s32 func_L39_004F1D78(CTX_004F1D78 *ctx, s32 idx, void *data) {
    return func_L39_004DED48(&ctx->ex_data, idx, data);
}
/* localdecomp:end func_L39_004F1D78 */

/* localdecomp:start func_L39_004F1D98 */
typedef struct { s32 n; s32 *items; } L_004F1D98;
typedef struct { u8 pad[0x2C]; L_004F1D98 *f2C; } S_004F1D98;

extern int func_L39_004DEE38(L_004F1D98 **, int);

/* X509_STORE_CTX_get_ex_data: Reads the value of ex_data slot idx of a verify context. */
int func_L39_004F1D98(S_004F1D98 *ctx, int idx) {
    return func_L39_004DEE38(&ctx->f2C, idx);
}
/* localdecomp:end func_L39_004F1D98 */

/* localdecomp:start func_L39_004F1DB8 */
/* OpenSSL 0.9.6 X509_STORE_CTX_new (x509_vfy.c) */
extern void *func_L39_004BEED8(s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* X509_STORE_CTX_new: Allocates a verify context (0x34 bytes). Returns 0 and records the error 0x21 when out of memory. */
void *func_L39_004F1DB8(void) {
    void *ctx;

    ctx = func_L39_004BEED8(0x34);
    if (ctx == 0) {
        func_L39_004BC6C8(0xB, 0xEA, 0x21, 0, 0);
    }
    return ctx;
}
/* localdecomp:end func_L39_004F1DB8 */

/* localdecomp:start func_L39_004F1E08 */
/* OpenSSL 0.9.6 X509_STORE_CTX_init (x509_vfy.c) */
typedef struct {
    void *ctx;
    s32 current_method;
    void *cert;
    void *untrusted;
    s32 depth;
    s32 valid;
    s32 last_untrusted;
    void *chain;
    s32 error;
    s32 error_depth;
    void *current_cert;
    struct { void *sk; s32 dummy; } ex_data;
} CTX_004F1E08;

extern void func_L39_004DEF48(void *, void *, void *);
extern void *D_L39_0046D500 __attribute__((section(".data")));
extern void *func_0011D534(void *, s32, u32);

/* X509_STORE_CTX_init: Initialises a verify context for a store, a certificate and the untrusted chain: it clears the working fields, sets the depth limit to 10 and registers the ex_data of the context.
 * Parameters: ctx the context, store the store, x509 the certificate to verify, chain the untrusted certificates. */
void func_L39_004F1E08(CTX_004F1E08 *ctx, void *store, void *x509, void *chain) {
    ctx->ctx = store;
    ctx->current_method = 0;
    ctx->cert = x509;
    ctx->untrusted = chain;
    ctx->valid = 0;
    ctx->last_untrusted = 0;
    ctx->chain = 0;
    ctx->depth = 10;
    ctx->error = 0;
    ctx->error_depth = 0;
    ctx->current_cert = 0;
    func_0011D534(&ctx->ex_data, 0, 8);
    func_L39_004DEF48(D_L39_0046D500, ctx, &ctx->ex_data);
}
/* localdecomp:end func_L39_004F1E08 */

/* localdecomp:start func_L39_004F1E88 */
typedef struct {
    void *ctx;
    s32 current_method;
    void *cert;
    void *untrusted;
    s32 purpose;
    s32 trust;
    s32 check_time;
    void *chain;
    s32 pad20[3];
    struct { void *sk; s32 dummy; } ex_data;
} CTX_004F1E88;
void func_L39_004F1EC0();
void func_L39_004BEF28(void *);
/* X509_STORE_CTX_free: Frees a verify context, cleaning it up first when it still holds a chain. */
void func_L39_004F1E88(CTX_004F1E88 *ctx) {
    if (ctx->chain != 0) {
        func_L39_004F1EC0(ctx);
    }
    func_L39_004BEF28(ctx);
}
/* localdecomp:end func_L39_004F1E88 */

/* localdecomp:start func_L39_004F1EC0 */
/* OpenSSL 0.9.6 X509_STORE_CTX_cleanup (x509_vfy.c) */
typedef struct {
    void *ctx;
    s32 current_method;
    void *cert;
    void *untrusted;
    s32 purpose;
    s32 trust;
    s32 check_time;
    void *chain;
    s32 pad20[3];
    struct { void *sk; s32 dummy; } ex_data;
} CTX_004F1EC0;

extern void func_L39_004CC510(void *, void *);
extern void func_L39_004F4818(void *);
extern void func_L39_004DEE70(void *, void *, void *);
extern void *D_L39_0046D500 __attribute__((section(".data")));
extern void *func_0011D534(void *, s32, u32);

/* X509_STORE_CTX_cleanup: Releases what a verify context holds: its built chain (each certificate released) and its ex_data.
 * Parameter ctx is the context. */
void func_L39_004F1EC0(CTX_004F1EC0 *ctx) {
    if (ctx->chain != 0) {
        func_L39_004CC510(ctx->chain, func_L39_004F4818);
        ctx->chain = 0;
    }
    func_L39_004DEE70(D_L39_0046D500, ctx, &ctx->ex_data);
    func_0011D534(&ctx->ex_data, 0, 8);
}
/* localdecomp:end func_L39_004F1EC0 */

/* localdecomp:start func_L39_004F1F28 */
/* OpenSSL 0.9.6 X509_STORE_CTX setter of the field at 0x10 (depth) */
typedef struct { u8 pad[0x10]; s32 depth; } S_004F1F28;

/* X509_STORE_CTX_set_depth: Sets the depth limit (field at +0x10) of a verify context. */
void func_L39_004F1F28(S_004F1F28 *ctx, s32 depth) {
    ctx->depth = depth;
}
/* localdecomp:end func_L39_004F1F28 */

/* localdecomp:start func_L39_004F1F30 */
typedef struct { u8 pad[0x24]; s32 error; } S_004F1F30;

/* X509_STORE_CTX_get_error: Returns the error code (field at +0x24) of a verify context. */
s32 func_L39_004F1F30(S_004F1F30 *ctx) {
    return ctx->error;
}
/* localdecomp:end func_L39_004F1F30 */

/* localdecomp:start func_L39_004F1F38 */
typedef struct { u8 pad[0x24]; s32 error; } S_004F1F38;

/* X509_STORE_CTX_set_error: Sets the error code (field at +0x24) of a verify context. */
void func_L39_004F1F38(S_004F1F38 *ctx, s32 error) {
    ctx->error = error;
}
/* localdecomp:end func_L39_004F1F38 */

/* localdecomp:start func_L39_004F1F40 */
typedef struct { u8 pad[0x20]; s32 error_depth; } S_004F1F40;

/* X509_STORE_CTX_get_error_depth: Returns the chain depth at which the last error happened
   (field at +0x20) of a verify context. */
s32 func_L39_004F1F40(S_004F1F40 *ctx) {
    return ctx->error_depth;
}
/* localdecomp:end func_L39_004F1F40 */

/* localdecomp:start func_L39_004F1F50 */
/* OpenSSL 0.9.6 X509_check_private_key (x509_cmp.c), a variant comparing key parameters as byte strings */
typedef struct { s32 pad[6]; void *pub_key; } DSA_004F1F50;
typedef struct { s32 type; s32 save_type; s32 references; void *pkey; } PKEY_004F1F50;

extern PKEY_004F1F50 *func_L39_004F18C0(void *);
extern s32 func_L39_004E1138(PKEY_004F1F50 *);
extern s32 func_L39_004EA4E0(void *, s32, void **, s32 *);
extern s32 func_0011D2EC(void *, void *, s32);
extern s32 func_L39_004FC9D0(void *, void *);

/* X509_check_private_key: Checks that private_key matches the public key of cert. Both must be
   of the same type: RSA (type 6) compares its two components as byte strings, DSA (type 0x74)
   compares the public keys. Returns 1 when they match, otherwise 0. */
s32 func_L39_004F1F50(void *cert, PKEY_004F1F50 *private_key) {
    PKEY_004F1F50 *public_key;
    void *public_value;
    s32 public_len;
    void *private_value;
    s32 private_len;
    s32 ok = 0;
    s32 type;

    public_key = func_L39_004F18C0(cert);
    type = func_L39_004E1138(public_key);
    if (type != func_L39_004E1138(private_key)) goto err;
    switch (type) {
    case 6:
        if (func_L39_004EA4E0(public_key->pkey, 0x10, &public_value, &public_len) != 0) goto err;
        if (func_L39_004EA4E0(private_key->pkey, 0x10, &private_value, &private_len) != 0) goto err;
        if (public_len != private_len) goto err;
        if (func_0011D2EC(public_value, private_value, public_len) != 0) goto err;
        if (func_L39_004EA4E0(public_key->pkey, 0x11, &public_value, &public_len) != 0) goto err;
        if (func_L39_004EA4E0(private_key->pkey, 0x11, &private_value, &private_len) != 0) goto err;
        if (public_len != private_len) goto err;
        if (func_0011D2EC(public_value, private_value, public_len) != 0) goto err;
        break;
    case 0x74:
        if (func_L39_004FC9D0(((DSA_004F1F50 *)public_key->pkey)->pub_key, ((DSA_004F1F50 *)private_key->pkey)->pub_key) != 0) goto err;
        break;
    case 0x1C:
    default:
        goto err;
    }
    ok = 1;
err:
    return ok;
}
/* localdecomp:end func_L39_004F1F50 */

/* localdecomp:start func_L39_004F20E0 */
/* OpenSSL 0.9.6 X509_*_verify (x_all.c): ASN1_verify(i2d, a->sig_alg, a->signature, a->info, r) */
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    void *fC;
} S_004F20E0;

extern s32 func_L39_004F2B50();
extern s32 func_L39_004FB710(s32 (*)(void *, unsigned char **), void *, void *, void *, void *);

/* X509_verify: Verifies the signature of cert against public_key: ASN1_verify over the encoded
   certificate info (i2d_X509_CINF), the signature algorithm and the signature. */
s32 func_L39_004F20E0(S_004F20E0 *cert, void *public_key) {
    return func_L39_004FB710(func_L39_004F2B50, cert->f8, cert->fC, cert->f4, public_key);
}
/* localdecomp:end func_L39_004F20E0 */

/* localdecomp:start func_L39_004F2118 */
/* OpenSSL 0.9.6 d2i_X509_bio (x_all.c): ASN1_d2i_bio(X509_new, d2i_X509, bp, x509) */
extern void *func_L39_004F8EB8(void *(*)(void), void *, void *, void *);
extern void *func_L39_004F4760(void);
extern void *func_L39_004F4540();

/* d2i_X509_bio: Reads a certificate from a BIO: ASN1_d2i_bio with the certificate constructor and decoder.
 * Parameters: bp the BIO, x509 an optional existing certificate. */
void *func_L39_004F2118(void *bp, void *x509) {
    return func_L39_004F8EB8(func_L39_004F4760, func_L39_004F4540, bp, x509);
}
/* localdecomp:end func_L39_004F2118 */

/* localdecomp:start func_L39_004F2148 */
/* OpenSSL X509_dup: ASN1_dup(i2d_X509, d2i_X509, x) */
extern char *func_L39_004F9278(s32 (*i2d)(), char *(*d2i)(), char *x);
extern s32 func_L39_004FA5B0(void *, void *);
extern void *func_L39_004FA7F8(void *, u8 **, s64);

/* X509_dup: Duplicates a certificate by encoding cert and decoding the copy. */
void *func_L39_004F2148(void *cert) {
    return func_L39_004F9278(func_L39_004FA5B0, (char *(*)())func_L39_004FA7F8, cert);
}
/* localdecomp:end func_L39_004F2148 */

/* localdecomp:start func_L39_004F2178 */
/* OpenSSL 0.9.6 X509_digest (x_all.c): ASN1_digest(i2d_X509, type, data, md, len) */
extern s32 func_L39_004F4460(s32, void **);
extern s32 func_L39_004F9158(s32 (*)(s32, void **), s32, s32, s32, s32);

/* X509_digest: Computes the digest of the encoded certificate cert with the given digest type,
   writing it to md and its length to len. */
s32 func_L39_004F2178(s32 cert, s32 type, s32 md, s32 len) {
    return func_L39_004F9158(func_L39_004F4460, type, cert, md, len);
}
/* localdecomp:end func_L39_004F2178 */

/* localdecomp:start func_L39_004F21B0 */
/* OpenSSL 0.9.6 X509_STORE_set_default_paths (x509_d2.c), X509_LOOKUP_load_file/add_dir inlined as macros */
extern void *func_L39_00501130_004F21B0(void);
extern void *func_L39_00500A80(void);
extern void *func_L39_00505EE8(void *, void *);
extern s32 func_L39_00505E68(void *, s32, char *, s32, char **);
extern void func_L39_004DE0C8(void);

/* X509_STORE_set_default_paths: Adds the default certificate file and the default certificate directory to a store as lookup methods, then loads the built in data. Returns 1, or 0 when a lookup cannot be created.
 * Parameter ctx is the store. */
s32 func_L39_004F21B0(void *ctx) {
    void *lookup;

    lookup = func_L39_00505EE8(ctx, func_L39_00501130_004F21B0());
    if (lookup == 0) return 0;
    func_L39_00505E68(lookup, 1, 0, 3, 0);

    lookup = func_L39_00505EE8(ctx, func_L39_00500A80());
    if (lookup == 0) return 0;
    func_L39_00505E68(lookup, 2, 0, 3, 0);

    func_L39_004DE0C8();
    return 1;
}
/* localdecomp:end func_L39_004F21B0 */

/* localdecomp:start func_L39_004F2240 */
/* OpenSSL X509_STORE_load_locations (x509_d2.c), a variant that combines both results */
extern void *func_L39_00501130_004F2240(void);
extern void *func_L39_00500A80(void);
extern void *func_L39_00505EE8(void *, void *);
extern s32 func_L39_00505E68(void *, s32, char *, s32, char **);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* X509_STORE_load_locations: Adds a certificate file and a certificate directory to a store as lookups and loads them. With neither given or both failing it records the error 0x9E and returns 0.
 * Parameters: ctx the store, file the file or 0, path the directory or 0. */
s32 func_L39_004F2240(void *ctx, char *file, char *path) {
    void *lookup;
    s32 file_result = -1;
    s32 dir_result = -1;

    if (file != 0) {
        lookup = func_L39_00505EE8(ctx, func_L39_00501130_004F2240());
        if (lookup == 0) return 0;
        file_result = func_L39_00505E68(lookup, 1, file, 1, 0);
    }
    if (path != 0) {
        lookup = func_L39_00505EE8(ctx, func_L39_00500A80());
        if (lookup == 0) return 0;
        dir_result = func_L39_00505E68(lookup, 2, path, 1, 0);
    }
    if (file_result == -1 && dir_result == -1) {
        func_L39_004BC6C8(0xB, 0xE2, 0x9E, 0, 0);
        return 0;
    }
    if (file_result == 0) {
        if (dir_result == 0) return 0;
        if (dir_result == -1) return 0;
    }
    if (file_result == -1 && dir_result == 0) return 0;
    if ((file_result > 0 && dir_result == -1) || (file_result == -1 && dir_result > 0)) return dir_result < file_result ? file_result : dir_result;
    return 1;
}
/* localdecomp:end func_L39_004F2240 */

/* localdecomp:start func_L39_004F23A0 */
typedef struct { s32 n; u8 **items; } L_004F23A0;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    s32 (*verify)(void *);
    s32 (*verify_cb)(s32, void *);
} VT_004F23A0;
typedef struct {
    VT_004F23A0 *vt;
    void *f4;
    u8 *cert;
    s32 untrusted;
    s32 depth;
    s32 pad14;
    s32 last_untrusted;
    L_004F23A0 *list;
    s32 error_depth;
    s32 error;
    void *current_cert;
} S_004F23A0;
typedef struct {
    s32 f0;
    u8 *item;
    s32 pad[2];
} Loc_004F23A0;

extern s32 func_L39_004F16C0(void *, void *);

extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern L_004F23A0 *func_L39_004CC228(s32);
extern s32 func_L39_004CC3E0(L_004F23A0 *, void *);
extern s32 func_L39_004BECF0(void *, s32, s32, void *, s32);
extern void *func_L39_004CC190(s32);
extern void func_L39_004CC538(void *);
extern void *func_L39_004CC800(void *);
extern void *func_L39_004CC408(L_004F23A0 *);
extern u8 *func_L39_00505CC0(void *, u8 *);
extern void *func_L39_00505C60(void *, u8 *);
extern void func_L39_00505FA8(void *);
extern s32 func_L39_005061D8(s32, L_004F23A0 *);
extern u8 *func_L39_004F16A0(void *);
extern s32 func_L39_004F2868(void *);
extern void func_L39_004F4818(void *);
extern s32 D_L39_004F2398(s32, void *);
extern u8 D_L39_00478D08[];

/* X509_verify_cert: Builds and checks the certificate chain of a verify context: starting from
   its certificate it follows the issuers, taking them from the untrusted list first and then
   from the store, until a self signed certificate or the depth limit; it then runs the chain
   checks (internal_verify, or the store's own) and calls the verify callback for each problem. A
   missing certificate gives -1 (reason 0x9F). Returns 1 when the chain is valid, 0 when not. */
s32 func_L39_004F23A0(S_004F23A0 *vctx) {
    u8 *cert;
    u8 *found_issuer;
    void *untrusted_copy;
    void *root_cert;
    u8 *issuer_name;
    Loc_004F23A0 lookup_result;
    s32 max_depth;
    s32 i;
    s32 ok;
    s32 chain_len;
    s32 (*verify_cb)(s32, void *);

    root_cert = 0;
    ok = 0;
    untrusted_copy = 0;
    if (vctx->cert == 0) {
        func_L39_004BC6C8(0xB, 0xEC, 0x9F, 0, 0);
        return -1;
    }
    verify_cb = vctx->vt->verify_cb;
    if (verify_cb == 0) {
        verify_cb = D_L39_004F2398;
    }
    if (vctx->list == 0) {
        vctx->list = func_L39_004CC228(0);
        if (vctx->list == 0 || func_L39_004CC3E0(vctx->list, vctx->cert) == 0) {
            func_L39_004BC6C8(0xB, 0xEC, 0x21, 0, 0);
            goto end;
        }
        func_L39_004BECF0(vctx->cert + 0x14, 1, 3, D_L39_00478D08, 0x5C);
        vctx->last_untrusted = 1;
    }
    if (vctx->untrusted != 0 && (untrusted_copy = func_L39_004CC190(vctx->untrusted)) == 0) {
        func_L39_004BC6C8(0xB, 0xEC, 0x21, 0, 0);
        goto end;
    }
    max_depth = vctx->depth;
    chain_len = vctx->list->n;
    cert = vctx->list->items[chain_len - 1];
    for (;;) {
        if (max_depth <= chain_len) {
            break;
        }
        issuer_name = func_L39_004F16A0(cert);
        if (func_L39_004F16C0(func_L39_004CC800(cert), issuer_name) == 0) {
            break;
        }
        if (vctx->untrusted != 0) {
            found_issuer = func_L39_00505CC0(untrusted_copy, issuer_name);
            if (found_issuer != 0) {
                if (func_L39_004CC3E0(vctx->list, found_issuer) == 0) {
                    func_L39_004BC6C8(0xB, 0xEC, 0x21, 0, 0);
                    goto end;
                }
                func_L39_004BECF0(found_issuer + 0x14, 1, 3, D_L39_00478D08, 0x81);
                func_L39_00505C60(untrusted_copy, found_issuer);
                cert = found_issuer;
                chain_len++;
                vctx->last_untrusted++;
                continue;
            }
        }
        break;
    }
    i = vctx->list->n;
    cert = vctx->list->items[i - 1];
    if (func_L39_004F16C0(func_L39_004CC800(cert), func_L39_004F16A0(cert)) == 0) {
        if (vctx->list->n == 1) {
            vctx->current_cert = cert;
            vctx->error = 0x12;
            vctx->error_depth = i - 1;
            ok = verify_cb(0, vctx);
            if (ok == 0) {
                goto end;
            }
        } else {
            root_cert = func_L39_004CC408(vctx->list);
            chain_len--;
            vctx->last_untrusted--;
            cert = vctx->list->items[chain_len - 1];
        }
    }
    for (;;) {
        if (max_depth <= chain_len) {
            break;
        }
        issuer_name = func_L39_004F16A0(cert);
        if (func_L39_004F16C0(func_L39_004CC800(cert), issuer_name) == 0) {
            break;
        }
        ok = func_L39_004F1BB8((CTX_004F1BB8 *)vctx, 1, issuer_name, (OBJ_004F1BB8 *)&lookup_result);
        if (ok != 1) {
            if (ok == -1) {
                func_L39_00505FA8(&lookup_result);
                func_L39_004BC6C8(0xB, 0xEC, 0xA0, 0, 0);
                return ok;
            } else if (ok != 0) {
                func_L39_00505FA8(&lookup_result);
                return ok;
            }
            break;
        }
        cert = lookup_result.item;
        if (func_L39_004CC3E0(vctx->list, lookup_result.item) == 0) {
            func_L39_00505FA8(&lookup_result);
            func_L39_004BC6C8(0xB, 0xEC, 0x21, 0, 0);
            return 0;
        }
        chain_len++;
    }
    issuer_name = func_L39_004F16A0(cert);
    if (func_L39_004F16C0(func_L39_004CC800(cert), issuer_name) != 0) {
        if (root_cert == 0 || func_L39_004F16C0(func_L39_004CC800(root_cert), issuer_name) != 0) {
            if (vctx->last_untrusted < chain_len) {
                vctx->error = 2;
            } else {
                vctx->error = 0x14;
            }
            vctx->current_cert = cert;
        } else {
            func_L39_004CC3E0(vctx->list, root_cert);
            chain_len++;
            vctx->last_untrusted = chain_len;
            vctx->current_cert = root_cert;
            vctx->error = 0x13;
            root_cert = 0;
        }
        vctx->error_depth = chain_len - 1;
        ok = verify_cb(0, vctx);
        if (ok == 0) {
            goto end;
        }
    }
    func_L39_005061D8(0, vctx->list);
    if (vctx->vt->verify != 0) {
        ok = vctx->vt->verify(vctx);
    } else {
        ok = func_L39_004F2868(vctx);
    }
    goto cleanup;
end:
    func_L39_005061D8(0, vctx->list);
cleanup:
    if (untrusted_copy != 0) {
        func_L39_004CC538(untrusted_copy);
    }
    if (root_cert != 0) {
        func_L39_004F4818(root_cert);
    }
    return ok;
}
/* localdecomp:end func_L39_004F23A0 */

/* localdecomp:start func_L39_004F2868 */
/* OpenSSL 0.9.6 internal_verify (x509_vfy.c), without the EVP_PKEY_free calls */
typedef struct { s32 n; void **data; } STACK_004F2868;
typedef struct { s32 pad[4]; s32 (*verify_cb)(s32, void *); } STORE_004F2868;
typedef struct { s32 pad[4]; s32 valid; } X509_004F2868;
typedef struct {
    STORE_004F2868 *ctx;
    s32 pad4[6];
    STACK_004F2868 *chain;
    s32 error_depth;
    s32 error;
    X509_004F2868 *current_cert;
} CTX_004F2868;

/* func_L39_004CC800, func_L39_004F16A0, func_L39_004F16C0, func_L39_004F18C0, func_L39_004F20E0
   and D_L39_004F2398 (the null callback) are declared earlier in the file */
extern void *func_L39_004F1918(void *);
extern void *func_L39_004F1928(void *);
extern s32 func_L39_005060F8(void *);

/* Checks the signatures and the validity times along the built certificate chain of vctx, from
   the top certificate down: each certificate is verified with the public key of its issuer (a
   self signed top one with its own key), its not before and not after times are compared with
   the current time, and every problem is passed to the verify callback with the error code and
   the depth. Returns 1 when the whole chain passes, or 0 when the callback refuses an error. */
s32 func_L39_004F2868(void *vctx) {
    CTX_004F2868 *ctx = vctx;
    s32 i, ok, depth;
    X509_004F2868 *subject_cert, *issuer_cert;
    void *pkey;
    s32 (*verify_cb)(s32, void *);

    verify_cb = ctx->ctx->verify_cb;
    if (verify_cb == 0) verify_cb = D_L39_004F2398;

    depth = ctx->chain->n;
    ctx->error_depth = depth - 1;
    depth--;
    issuer_cert = ctx->chain->data[depth];
    if (func_L39_004F16C0(func_L39_004CC800(issuer_cert), func_L39_004F16A0(issuer_cert)) == 0) {
        subject_cert = issuer_cert;
    } else {
        if (depth <= 0) {
            ctx->error = 0x15;
            ctx->current_cert = issuer_cert;
            ok = verify_cb(0, ctx);
            goto end;
        } else {
            depth--;
            ctx->error_depth = depth;
            subject_cert = ctx->chain->data[depth];
        }
    }

    while (depth >= 0) {
        ctx->error_depth = depth;
        if (!subject_cert->valid) {
            if ((pkey = func_L39_004F18C0(issuer_cert)) == 0) {
                ctx->error = 6;
                ctx->current_cert = issuer_cert;
                ok = verify_cb(0, ctx);
                if (!ok) goto end;
            }
            if (func_L39_004F20E0((S_004F20E0 *)subject_cert, pkey) <= 0) {
                ctx->error = 7;
                ctx->current_cert = subject_cert;
                ok = verify_cb(0, ctx);
                if (!ok) goto end;
            }

            i = func_L39_005060F8(func_L39_004F1918(subject_cert));
            if (i == 0) {
                ctx->error = 0xD;
                ctx->current_cert = subject_cert;
                ok = verify_cb(0, ctx);
                if (!ok) goto end;
            }
            if (i > 0) {
                ctx->error = 9;
                ctx->current_cert = subject_cert;
                ok = verify_cb(0, ctx);
                if (!ok) goto end;
            }
            subject_cert->valid = 1;
        }

        i = func_L39_005060F8(func_L39_004F1928(subject_cert));
        if (i == 0) {
            ctx->error = 0xE;
            ctx->current_cert = subject_cert;
            ok = verify_cb(0, ctx);
            if (!ok) goto end;
        }
        if (i < 0) {
            ctx->error = 0xA;
            ctx->current_cert = subject_cert;
            ok = verify_cb(0, ctx);
            if (!ok) goto end;
        }

        ctx->current_cert = subject_cert;
        ok = verify_cb(1, ctx);
        if (!ok) goto end;

        depth--;
        if (depth >= 0) {
            issuer_cert = subject_cert;
            subject_cert = ctx->chain->data[depth];
        }
    }
    ok = 1;
end:
    return ok;
}
/* localdecomp:end func_L39_004F2868 */

LINKER_REMNANT("asm/levels", func_L39_004F2AC8);

/* localdecomp:start func_L39_004F2AD0 */
typedef struct { int f0; } T0;
typedef struct { int f0; T0 *f4; } T1;
/* x509_get_first_info_field: Returns the first field of the certificate info record of cert (its
   version value), or 0 for a null certificate. */
int func_L39_004F2AD0(T1 *cert){ if (cert == 0) return 0; return cert->f4->f0; }
/* localdecomp:end func_L39_004F2AD0 */

/* localdecomp:start func_L39_004F2AE8 */
/* OpenSSL 0.9.6 style sk_value bounds check (X509v3_get_ext shape) */
typedef struct {
    s32 f0;
    STACK_004F1BB8 *sk;
} S_004F2AE8;

/* X509v3_get_ext: Returns the extension at index loc of the extension stack in cert_info, or 0
   when the index is out of range or cert_info is null. */
void *func_L39_004F2AE8(S_004F2AE8 *cert_info, s32 loc) {
    if (cert_info == 0 || loc >= cert_info->sk->num || loc < 0) {
        return 0;
    }
    return cert_info->sk->data[loc];
}
/* localdecomp:end func_L39_004F2AE8 */

LINKER_REMNANT("asm/levels", func_L39_004F2B28);

/* localdecomp:start func_L39_004F2B50 */
extern s32 func_L39_004F9340(void *, void *);
extern s32 func_L39_004FA1A0(s32, s32, s32);
extern s32 func_L39_00506300(void *, void *);
extern s32 func_L39_004FA5B0(void *, void *);
extern s32 func_L39_004F4110(void *, void *);
extern s32 func_L39_004F3928(void *, void *);
extern s32 func_L39_004F8A78(void *, void *);
extern s32 func_L39_004FACB0(void *, void *, void *, s32, s32);
extern void func_L39_004F9FF8(void *, s32, s32, s32, s32);
extern u8 D_L39_004F34E8[];

typedef struct {
    s32 *version;
    void *serial_number;
    void *signature_alg;
    void *issuer;
    void *validity;
    void *subject;
    void *public_key;
    u8 **issuer_uid;
    u8 **subject_uid;
    s32 **extensions;
} S_004F2B50;

/* i2d_X509_CINF: Encodes the certificate info (the to-be-signed part) as one DER SEQUENCE: an
   optional explicit version, serial number, signature algorithm, issuer, validity, subject,
   public key, optional issuer and subject unique ids (tags 1 and 2) and optional extensions
   (explicit tag 3). Writes through pp and advances it, or only measures when pp is 0. Returns
   the encoded length. */
s32 func_L39_004F2B50(S_004F2B50 *cinf, u8 **pp) {
    s32 extensions_len = 0;
    s32 version_len = 0;
    s32 total_len;
    u8 *tag_byte;
    u8 *out;
    s32 content_len = 0;

    if (cinf == 0) {
        return 0;
    }
    if (cinf->version != 0) {
        version_len = func_L39_004F9340(cinf->version, 0);
        content_len += func_L39_004FA1A0(1, version_len, 0);
    }
    content_len += func_L39_004F9340(cinf->serial_number, 0);
    content_len += func_L39_00506300(cinf->signature_alg, 0);
    content_len += func_L39_004FA5B0(cinf->issuer, 0);
    content_len += func_L39_004F4110(cinf->validity, 0);
    content_len += func_L39_004FA5B0(cinf->subject, 0);
    content_len += func_L39_004F3928(cinf->public_key, 0);
    if (cinf->issuer_uid != 0) {
        content_len += func_L39_004F8A78(cinf->issuer_uid, 0);
    }
    if (cinf->subject_uid != 0) {
        content_len += func_L39_004F8A78(cinf->subject_uid, 0);
    }
    if (cinf->extensions != 0) {
        if (*cinf->extensions != 0) {
            extensions_len = func_L39_004FACB0(cinf->extensions, 0, D_L39_004F34E8, 16, 0);
            content_len += func_L39_004FA1A0(1, extensions_len, 3);
        }
    }
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    out = *pp;
    func_L39_004F9FF8(&out, 1, content_len, 16, 0);
    if (cinf->version != 0) {
        func_L39_004F9FF8(&out, 1, version_len, 0, 0x80);
        func_L39_004F9340(cinf->version, &out);
    }
    func_L39_004F9340(cinf->serial_number, &out);
    func_L39_00506300(cinf->signature_alg, &out);
    func_L39_004FA5B0(cinf->issuer, &out);
    func_L39_004F4110(cinf->validity, &out);
    func_L39_004FA5B0(cinf->subject, &out);
    func_L39_004F3928(cinf->public_key, &out);
    if (cinf->issuer_uid != 0) {
        tag_byte = out;
        func_L39_004F8A78(cinf->issuer_uid, &out);
        /* Rewrites the tag just written to the implicit context tag 1, keeping the constructed
           bit. */
        *tag_byte = (*tag_byte & 0x20) | 0x81;
    }
    if (cinf->subject_uid != 0) {
        tag_byte = out;
        func_L39_004F8A78(cinf->subject_uid, &out);
        *tag_byte = (*tag_byte & 0x20) | 0x82;
    }
    if (cinf->extensions != 0) {
        if (*cinf->extensions != 0) {
            func_L39_004F9FF8(&out, 1, extensions_len, 3, 0x80);
            func_L39_004FACB0(cinf->extensions, &out, D_L39_004F34E8, 16, 0);
        }
    }
    *pp = out;
    return total_len;
}
/* localdecomp:end func_L39_004F2B50 */
