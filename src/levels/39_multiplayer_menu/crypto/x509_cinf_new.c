#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/crypto/x509_cinf_new.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L39_004F3390 */
typedef struct {
    s32 version;
    s32 serialNumber;
    s32 signature;
    s32 issuer;
    s32 validity;
    s32 subject;
    s32 key;
    s32 issuerUID;
    s32 subjectUID;
    s32 extensions;
} X509CertInfo;
extern X509CertInfo *CRYPTO_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ASN1_STRING_type_new(s32);
extern s32 X509_ALGOR_new(void);
extern s32 X509_NAME_new(void);
extern s32 X509_VAL_new(void);
extern s32 X509_PUBKEY_new(void);

/*
 * Allocates an empty X509_CINF (0x28 bytes) with its sub-objects: serial number, signature
 * algorithm, issuer, validity, subject and public key. Returns the new object, or 0 on failure.
 */
X509CertInfo *X509_CINF_new(void) {
    X509CertInfo *cinf = CRYPTO_malloc(0x28);
    if (cinf == 0) {
        s32 err[12];
        err[11] = 0x76;
        ERR_put_error(13, 204, 33, 0, 0);
        return 0;
    }
    cinf->version = 0;
    if (!(cinf->serialNumber = ASN1_STRING_type_new(2))) return 0;
    if (!(cinf->signature = X509_ALGOR_new())) return 0;
    if (!(cinf->issuer = X509_NAME_new())) return 0;
    if (!(cinf->validity = X509_VAL_new())) return 0;
    if (!(cinf->subject = X509_NAME_new())) return 0;
    if (!(cinf->key = X509_PUBKEY_new())) return 0;
    cinf->issuerUID = 0;
    cinf->subjectUID = 0;
    cinf->extensions = 0;
    return cinf;
}
/* localdecomp:end func_L39_004F3390 */

/* localdecomp:start func_L39_004F3458 */
/*
 * Callees defined later in the file with struct types not yet defined here are declared
 * unprototyped.
 */
typedef struct {
    void *version;
    void *serialNumber;
    void *signature;
    void *issuer;
    void *validity;
    void *subject;
    void *key;
    void *issuerUID;
    void *subjectUID;
    void *extensions;
} S_004F3458;
extern void ASN1_STRING_free(void *);
extern void X509_ALGOR_free(void *);
extern void X509_NAME_free(void *);
extern void X509_VAL_free();
extern void X509_PUBKEY_free();
extern void X509_EXTENSION_free();
extern void sk_pop_free(void *, void (*)());
extern void CRYPTO_free(void *);

/*
 * Frees an X509_CINF and everything it owns. A null pointer is ignored. Parameter a is the object.
 */
void X509_CINF_free(S_004F3458 *a) {
    if (a == 0) {
        return;
    }
    ASN1_STRING_free(a->version);
    ASN1_STRING_free(a->serialNumber);
    X509_ALGOR_free(a->signature);
    X509_NAME_free(a->issuer);
    X509_VAL_free(a->validity);
    X509_NAME_free(a->subject);
    X509_PUBKEY_free(a->key);
    ASN1_STRING_free(a->issuerUID);
    ASN1_STRING_free(a->subjectUID);
    sk_pop_free(a->extensions, X509_EXTENSION_free);
    CRYPTO_free(a);
}
/* localdecomp:end func_L39_004F3458 */

/* localdecomp:start func_L39_004F34E8 */
/* X509_EXTENSION, laid out as `X509_EXTENSION_new` (X509_EXTENSION_new) builds it: 0x20 bytes, a long at 0x10 */
typedef struct {
    void *object;
    s16 critical;
    s16 netscape_hack;
    s32 *value;
    s32 pad_c;
    long unk_10;
    s32 unk_18;
    s32 f1c;
} S_004F34E8;
extern s32 i2d_ASN1_OBJECT(void *, s32 *);
extern s32 i2d_ASN1_BOOLEAN(s32, s32 *);
extern s32 i2d_asn1_octet_string(s32 *, s32 *);
extern void *ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(s32 *, s32, s32, s32, s32);

/* OpenSSL i2d_X509_EXTENSION (a is the X509_EXTENSION that `X509_EXTENSION_new` allocates) */
/*
 * Encodes an X509_EXTENSION as DER (extnID, optional critical flag, extnValue). Parameters: a is
 * the extension, pp the in/out write pointer (0 asks only for the size). Returns the encoded
 * length.
 */
s32 i2d_X509_EXTENSION(S_004F34E8 *a, s32 *pp) {
    s32 pass = 0;
    s32 size = 0, content_len = 0;
    s32 *p = 0;

    if (a == 0) return 0;

    p = 0;
    for (;;) {
        if (pass) {
            size = (s32)ASN1_object_size(1, content_len, 16);
            if (pp == 0) return size;
            p = pp;
            ASN1_put_object(p, 1, content_len, 16, 0);
        }
        content_len += i2d_ASN1_OBJECT(a->object, p);
        if (a->critical || a->netscape_hack)
            content_len += i2d_ASN1_BOOLEAN(a->critical, p);
        content_len += i2d_asn1_octet_string(a->value, p);
        if (++pass != 1) return size;
    }
}
/* localdecomp:end func_L39_004F34E8 */

/* localdecomp:start func_L39_004F35E0 */
typedef struct {
    void *object;
    s16 critical;
    s16 netscape_hack;
    void *value;
    s32 pad_c;
    long argl;
    void *argp;
    void (*ex_free)(void *);
} X509Extension;
extern X509Extension *X509_EXTENSION_new_004F35E0(void);
extern s32 asn1_GetSequence(Asn1Ctx *, s64 *);
extern void *d2i_ASN1_OBJECT(void **, u8 **, s64);
extern s32 d2i_ASN1_BOOLEAN(s32 *, u8 **, s64);
extern void *d2i_asn1_octet_string(void **, u8 **, s64);
extern s32 asn1_Finish(Asn1Ctx *);
extern void asn1_add_error(u8 *, s32);

/* OpenSSL d2i_X509_EXTENSION */
/*
 * Decodes a DER X509_EXTENSION: object id, optional BOOLEAN critical flag, OCTET STRING value.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes
 * available. Returns the extension, or 0 on error.
 */
X509Extension *d2i_X509_EXTENSION(X509Extension **a, u8 **pp, s64 length) {
    s32 i;
    Asn1Ctx c;
    X509Extension *ret = 0;

    c.cursor = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = X509_EXTENSION_new_004F35E0()) == 0) {
            c.line = 0x38;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x3B;
        goto err;
    }
    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->object, &c.p, c.slen) == 0) {
        c.line = 0x3C;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ret->argp != 0 && ret->ex_free != 0) {
        ret->ex_free(ret);
    }
    ret->argl = 0;
    ret->argp = 0;
    ret->netscape_hack = 0;
    if (c.slen != 0 && *c.p == 1) {
        c.q = c.p;
        if (d2i_ASN1_BOOLEAN(&i, &c.p, c.slen) < 0) goto err;
        ret->critical = i;
        c.slen -= (c.p - c.q);
        if (ret->critical == 0) ret->netscape_hack = 1;
    }
    c.q = c.p;
    if (d2i_asn1_octet_string(&ret->value, &c.p, c.slen) == 0) {
        c.line = 0x4C;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!asn1_Finish(&c)) {
        c.line = 0x4E;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(13, 0xA5, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_EXTENSION_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F35E0 */

/* localdecomp:start func_L39_004F3830 */
typedef struct {
    s32 object;
    s16 critical;
    s16 netscape_hack;
    s32 value;
    s32 pad_c;
    long argl;
    s32 argp;
    s32 ex_free;
} S_004F3830;

extern s32 obj_nid2obj(s32);

/*
 * Allocates an empty X509_EXTENSION (0x20 bytes): a new ASN1_OBJECT and an empty OCTET STRING
 * value. Returns the object, or 0 on failure.
 */
S_004F3830 *X509_EXTENSION_new(void) {
    S_004F3830 *p = (S_004F3830 *)CRYPTO_malloc(32);
    if (p == 0) {
        s32 err[12];
        err[11] = 0x56;
        ERR_put_error(13, 208, 33, 0, 0);
        return 0;
    }
    p->object = obj_nid2obj(0);
    p->value = ASN1_STRING_type_new(4);
    if (p->value == 0) {
        return 0;
    }
    p->critical = 0;
    p->netscape_hack = 0;
    p->argl = 0;
    p->argp = 0;
    p->ex_free = 0;
    return p;
}
/* localdecomp:end func_L39_004F3830 */

/* localdecomp:start func_L39_004F38C0 */
typedef struct {
    void *object;
    s32 unk_04;
    void *value;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 argp;
    void (*ex_free)(void *);
} S_004F38C0;
extern void ASN1_OBJECT_free(void *);

/*
 * Frees an X509_EXTENSION: runs its ex_free callback if one is set, then frees the object id, the
 * value and the struct. Parameter a is the extension. A null pointer is ignored.
 */
void X509_EXTENSION_free(S_004F38C0 *a) {
    if (a == 0) {
        return;
    }
    if (a->argp != 0 && a->ex_free != 0) {
        a->ex_free(a);
    }
    ASN1_OBJECT_free(a->object);
    ASN1_STRING_free(a->value);
    CRYPTO_free(a);
}
/* localdecomp:end func_L39_004F38C0 */

/* localdecomp:start func_L39_004F3928 */
typedef struct {
    /* 0x00 */ s32 *algor;
    /* 0x04 */ s32 *public_key;
} S_004F3928;
extern s32 i2d_X509_ALGOR(s32 *, s32 *);
extern s32 i2d_ASN1_BIT_STRING(s32 *, s32 *);

/*
 * Encodes an X509_PUBKEY as DER: SEQUENCE of the algorithm and the public key BIT STRING.
 * Parameters: arg0 is the key, arg1 the in/out write pointer (0 asks only for the size). Returns
 * the encoded length.
 */
void *i2d_X509_PUBKEY(S_004F3928 *key, s32 *pp) {
    s32 p;
    s32 content_len;
    void *total_len;

    if (key == 0) {
        return 0;
    }
    content_len = i2d_X509_ALGOR(key->algor, 0);
    content_len += i2d_ASN1_BIT_STRING(key->public_key, 0);
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    ASN1_put_object(&p, 1, content_len, 16, 0);
    i2d_X509_ALGOR(key->algor, &p);
    i2d_ASN1_BIT_STRING(key->public_key, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F3928 */

/* localdecomp:start func_L39_004F39F0 */
typedef struct {
    void *unk_00;
    void *unk_04;
    void *unk_08;
} S_004F39F0;
extern void *d2i_X509_ALGOR(void **, u8 **, s64);
extern void *d2i_ASN1_BIT_STRING(void **, u8 **, s64);
extern void evp_pkey_free(); /* prototyped later in the file (`X509_PUBKEY_get`'s block) with its own struct type */
extern void X509_PUBKEY_free(S_004F39F0 *);

/* OpenSSL M_ASN1_D2I_* d2i function */
/*
 * Decodes a DER X509_PUBKEY: the algorithm (d2i_X509_ALGOR) followed by the public key BIT STRING;
 * any cached EVP_PKEY is dropped. Parameters: a is an optional in/out object, pp the in/out read
 * pointer, length the bytes available. Returns the object, or 0 on error.
 */
S_004F39F0 *d2i_X509_PUBKEY(S_004F39F0 **a, u8 **pp, s64 length) {
    Asn1Ctx c;
    S_004F39F0 *ret = 0;

    c.cursor = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (S_004F39F0 *)X509_PUBKEY_new()) == 0) {
            c.line = 0x2F;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x32;
        goto err;
    }
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->unk_00, &c.p, c.slen) == 0) {
        c.line = 0x33;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->unk_04, &c.p, c.slen) == 0) {
        c.line = 0x34;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ret->unk_08 != 0) {
        evp_pkey_free(ret->unk_08);
        ret->unk_08 = 0;
    }
    if (!asn1_Finish(&c)) {
        c.line = 0x3A;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(13, 0xAA, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_PUBKEY_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F39F0 */

/* localdecomp:start func_L39_004F3BC0 */

typedef struct X509Pubkey {
    s32 algor;
    s32 public_key;
    s32 pkey;
} X509Pubkey;

/*
 * Allocates an empty X509_PUBKEY (12 bytes): a new X509_ALGOR and an empty BIT STRING, with no
 * cached key. Returns the object as an integer, or 0 on failure.
 */
s32 X509_PUBKEY_new(void) {
    X509Pubkey *ret = 0;
    Asn1Ctx c;

    ret = (X509Pubkey *)CRYPTO_malloc(12);
    if (ret == 0) {
        c.line = 0x42;
        ERR_put_error(13, 215, 33, 0, 0);
        return 0;
    }
    if (!(ret->algor = X509_ALGOR_new())) {
        return 0;
    }
    if (!(ret->public_key = ASN1_STRING_type_new(3))) {
        return 0;
    }
    ret->pkey = 0;
    return (s32)ret;
}
/* localdecomp:end func_L39_004F3BC0 */

/* localdecomp:start func_L39_004F3C40 */

/*
 * Frees an X509_PUBKEY: algorithm, key BIT STRING, cached EVP_PKEY and the struct. Parameter a is
 * the object; null is ignored.
 */
void X509_PUBKEY_free(S_004F39F0 *a) {
    if (a == 0) {
        return;
    }
    X509_ALGOR_free(a->unk_00);
    ASN1_STRING_free(a->unk_04);
    if (a->unk_08 != 0) {
        evp_pkey_free(a->unk_08);
    }
    CRYPTO_free(a);
}
/* localdecomp:end func_L39_004F3C40 */

LINKER_REMNANT("asm/levels", func_L39_004F3CA0);

/* localdecomp:start func_L39_004F3CA8 */
typedef struct N_004F3CA8 {
    /* 0x00 */ u32 length;
    /* 0x04 */ struct N_004F3CA8 *unk_04;
    /* 0x08 */ struct N_004F3CA8 *unk_08;
} N_004F3CA8;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ N_004F3CA8 *unk_0C;
    /* 0x10 */ s32 unk_10;
} X509DecodedPkey;
typedef struct {
    /* 0x00 */ N_004F3CA8 *algor;
    /* 0x04 */ N_004F3CA8 *unk_04;
    /* 0x08 */ X509DecodedPkey *pkey;
} S4_004F3CA8;
extern s32 OBJ_obj2nid(u32);
extern X509DecodedPkey *d2i_PublicKey(s32, s32, N_004F3CA8 **, u64);
extern s32 d2i_DSAparams(N_004F3CA8 **, N_004F3CA8 **, u64);
extern void evp_pkey_free(X509DecodedPkey *);

/*
 * Returns the public key of an X509_PUBKEY as an EVP_PKEY, decoding and caching it on first use.
 * Parameter key is the X509_PUBKEY. Returns the cached or newly decoded key, or 0 on error (ERR
 * code 0x98). Type 0x74 is NID_dsa: a DSA key also gets its parameters from the algorithm.
 */
X509DecodedPkey *X509_PUBKEY_get(S4_004F3CA8 *key) {
    X509DecodedPkey *pkey = 0;
    N_004F3CA8 *algor;
    N_004F3CA8 *tmp;
    s32 nid;

    if (key == 0) {
        goto fail;
    }
    if (key->pkey != 0) {
        return key->pkey;
    }
    if (key->unk_04 == 0) {
        goto fail;
    }
    nid = OBJ_obj2nid(key->algor->length);
    tmp = key->unk_04->unk_08;
    pkey = d2i_PublicKey(nid, 0, &tmp, key->unk_04->length);
    if (pkey == 0) {
        ERR_put_error(11, 0xD1, 0x98, 0, 0);
        goto fail;
    }
    pkey->unk_10 = 0;
    algor = key->algor;
    if (pkey->unk_00 == 0x74) {
        if (algor->unk_04->length == 0x10) {
            pkey->unk_0C->unk_08 = 0;
            tmp = algor->unk_04->unk_04->unk_08;
            if (!d2i_DSAparams(&pkey->unk_0C, &tmp, algor->unk_04->unk_04->length)) {
                goto fail;
            }
        }
        pkey->unk_10 = 1;
    }
    key->pkey = pkey;
    return pkey;
fail:
    if (pkey != 0) {
        evp_pkey_free(pkey);
    }
    return 0;
}
/* localdecomp:end func_L39_004F3CA8 */

/* localdecomp:start func_L39_004F3DC8 */
typedef struct {
    /* 0x00 */ s32 *algor;
    /* 0x04 */ s32 *digest;
} X509Sig;

/*
 * Encodes an X509_SIG (digest algorithm plus digest OCTET STRING) as DER. Parameters: arg0 is the
 * object, arg1 the in/out write pointer (0 asks only for the size). Returns the encoded length.
 */
void *i2d_X509_SIG(X509Sig *sig, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (sig == 0) {
        return 0;
    }
    content_len = i2d_X509_ALGOR(sig->algor, 0);
    content_len += i2d_asn1_octet_string(sig->digest, 0);
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    ASN1_put_object(&p, 1, content_len, 16, 0);
    i2d_X509_ALGOR(sig->algor, &p);
    i2d_asn1_octet_string(sig->digest, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F3DC8 */

/* localdecomp:start func_L39_004F3E90 */

typedef struct S_004F3E90 {
    void *unk_00;
    void *unk_04;
} S_004F3E90;

extern S_004F3E90 *X509_SIG_new(void);
extern void X509_SIG_free(S_004F3E90 *);

/* an OpenSSL d2i_ function built from the M_ASN1_D2I_ macros */
/*
 * Decodes a DER X509_SIG: the digest algorithm followed by the digest OCTET STRING. Parameters: a
 * is an optional in/out object, pp the in/out read pointer, length the bytes available. Returns
 * the object, or 0 on error.
 */
S_004F3E90 *d2i_X509_SIG(S_004F3E90 **a, u8 **pp, s64 length) {
    S_004F3E90 *ret = 0;
    Asn1Ctx c;

    c.cursor = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = X509_SIG_new()) == 0) {
            c.line = 0x29;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->unk_00, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_asn1_octet_string(&ret->unk_04, &c.p, c.slen) == 0) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!asn1_Finish(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != 0) *a = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xAE, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) X509_SIG_free(ret);
    return 0;
}
/* localdecomp:end func_L39_004F3E90 */

/* localdecomp:start func_L39_004F4048 */
/*
 * Allocates an empty X509_SIG (8 bytes) with a new X509_ALGOR and an empty OCTET STRING. Returns
 * the object, or 0 on failure.
 */
S_004F3E90 *X509_SIG_new(void) {
    S_004F3E90 *p = (S_004F3E90 *)CRYPTO_malloc(8);
    if (p == 0) {
        Asn1Ctx c;
        c.line = 0x37;
        ERR_put_error(13, 219, 33, 0, 0);
        return 0;
    }
    if (!(p->unk_00 = (void *)X509_ALGOR_new())) return 0;
    p->unk_04 = (void *)ASN1_STRING_type_new(4);
    if (p->unk_04 == 0) {
        p = 0;
    }
    return p;
}
/* localdecomp:end func_L39_004F4048 */

/* localdecomp:start func_L39_004F40C8 */

/*
 * Frees an X509_SIG: the algorithm, the digest and the struct. A null pointer is ignored.
 * Parameter a is the object.
 */
void X509_SIG_free(S_004F3E90 *a) {
    if (a == 0) return;
    X509_ALGOR_free(a->unk_00);
    ASN1_STRING_free(a->unk_04);
    CRYPTO_free(a);
}
/* localdecomp:end func_L39_004F40C8 */

/* localdecomp:start func_L39_004F4110 */
typedef struct {
    /* 0x00 */ s32 *notBefore;
    /* 0x04 */ s32 *notAfter;
} S_004F4110;
extern s32 i2d_asn1_utctime(s32 *, s32 *);

/*
 * Encodes an X509_VAL (notBefore and notAfter times) as DER. Parameters: arg0 is the object, arg1
 * the in/out write pointer (0 asks only for the size). Returns the encoded length.
 */
void *i2d_X509_VAL(S_004F4110 *val, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (val == 0) {
        return 0;
    }
    content_len = i2d_asn1_utctime(val->notBefore, 0);
    content_len += i2d_asn1_utctime(val->notAfter, 0);
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    ASN1_put_object(&p, 1, content_len, 16, 0);
    i2d_asn1_utctime(val->notBefore, &p);
    i2d_asn1_utctime(val->notAfter, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F4110 */

/* localdecomp:start func_L39_004F41D8 */
typedef struct {
    void *unk_00;
    void *unk_04;
} S_004F41D8;
extern void *d2i_asn1_utctime(void **, u8 **, s64);
extern void X509_VAL_free(S_004F41D8 *);

/* OpenSSL M_ASN1_D2I_* d2i function */
/*
 * Decodes a DER X509_VAL: the notBefore and notAfter times. Parameters: a is an optional in/out
 * object, pp the in/out read pointer, length the bytes available. Returns the object, or 0 on
 * error.
 */
S_004F41D8 *d2i_X509_VAL(S_004F41D8 **a, u8 **pp, s64 length) {
    Asn1Ctx c;
    S_004F41D8 *ret = 0;

    c.cursor = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (S_004F41D8 *)X509_VAL_new()) == 0) {
            c.line = 0x29;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (d2i_asn1_utctime(&ret->unk_00, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_asn1_utctime(&ret->unk_04, &c.p, c.slen) == 0) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!asn1_Finish(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(13, 0xAF, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_VAL_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F41D8 */

/* localdecomp:start func_L39_004F4390 */
typedef struct {
    s32 notBefore;
    s32 notAfter;
} X509Validity;

/*
 * Allocates an empty X509_VAL (8 bytes): two UTCTIME strings (string type 23). Returns the object
 * as an integer, or 0 on failure.
 */
s32 X509_VAL_new(void) {
    X509Validity *p = (X509Validity *)CRYPTO_malloc(8);
    if (p == 0) {
        Asn1Ctx c;
        c.line = 0x37;
        ERR_put_error(13, 221, 33, 0, 0);
        return 0;
    }
    if (!(p->notBefore = ASN1_STRING_type_new(23))) return 0;
    p->notAfter = ASN1_STRING_type_new(23);
    if (p->notAfter == 0) {
        p = 0;
    }
    return (s32)p;
}
/* localdecomp:end func_L39_004F4390 */

/* localdecomp:start func_L39_004F4410 */

/*
 * Frees an X509_VAL: both times and the struct. A null pointer is ignored. Parameter a is the
 * object.
 */
void X509_VAL_free(S_004F41D8 *a) {
    if (a == 0) {
        return;
    }
    ASN1_STRING_free(a->unk_00);
    ASN1_STRING_free(a->unk_04);
    CRYPTO_free(a);
}
/* localdecomp:end func_L39_004F4410 */

LINKER_REMNANT("asm/levels", func_L39_004F4458);

/* localdecomp:start func_L39_004F4460 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 *cert_info;
    /* 0x08 */ s32 *sig_alg;
    /* 0x0C */ s32 *signature;
} S_004F4460;
extern s32 i2d_X509_CINF(s32 *, s32 *);

/*
 * Encodes an X509 certificate as DER: the X509_CINF, the signature algorithm and the signature BIT
 * STRING. Parameters: arg0 is the certificate, arg1 the in/out write pointer (0 asks only for the
 * size). Returns the encoded length.
 */
void *i2d_X509(S_004F4460 *x, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (x == 0) {
        return 0;
    }
    content_len = i2d_X509_CINF(x->cert_info, 0);
    content_len += i2d_X509_ALGOR(x->sig_alg, 0);
    content_len += i2d_ASN1_BIT_STRING(x->signature, 0);
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    ASN1_put_object(&p, 1, content_len, 16, 0);
    i2d_X509_CINF(x->cert_info, &p);
    i2d_X509_ALGOR(x->sig_alg, &p);
    i2d_ASN1_BIT_STRING(x->signature, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F4460 */

/* localdecomp:start func_L39_004F4540 */
typedef struct {
    void *f14_pad[5];
    void *subject;
} X509CertInfoSubjectView;
typedef struct {
    s32 unk_00;
    X509CertInfoSubjectView *cert_info;
    void *sig_alg;
    void *signature;
    s32 unk_10;
    s32 unk_14;
    char *name;
} S_004F4540;
/* X509_new; an alias, as `X509_new` is defined later in the file under a type not yet declared here */
extern void *X509_new_004F4540(void);
extern void *d2i_X509_CINF(void *, u8 **, s64);
extern char *X509_NAME_oneline(void *, char *, s32);
extern void X509_free(void *);

/* OpenSSL d2i_X509, built from the M_ASN1_D2I_ macros */
/*
 * Decodes a DER X509 certificate: the X509_CINF, signature algorithm and signature, and caches the
 * subject name string. Parameters: a is an optional in/out object, pp the in/out read pointer,
 * length the bytes available. Returns the certificate, or 0 on error.
 */
S_004F4540 *d2i_X509(S_004F4540 **a, u8 **pp, s64 length) {
    Asn1Ctx c;
    S_004F4540 *ret = 0;

    c.cursor = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = X509_new_004F4540()) == 0) {
            c.line = 0x3D;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x40;
        goto err;
    }
    c.q = c.p;
    if (d2i_X509_CINF(&ret->cert_info, &c.p, c.slen) == 0) {
        c.line = 0x41;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->sig_alg, &c.p, c.slen) == 0) {
        c.line = 0x42;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_ASN1_BIT_STRING(&ret->signature, &c.p, c.slen) == 0) {
        c.line = 0x43;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ret->name != 0) {
        CRYPTO_free(ret->name);
    }
    ret->name = X509_NAME_oneline(ret->cert_info->subject, 0, 0);
    if (!asn1_Finish(&c)) {
        c.line = 0x48;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(13, 0x9F, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F4540 */

/* localdecomp:start func_L39_004F4760 */
typedef struct {
    s32 unk_00;
    s32 cert_info;
    s32 sig_alg;
    s32 signature;
    s32 valid;
    s32 references;
    s32 name;
} X509Certificate;

/*
 * Allocates an empty X509 certificate (0x1C bytes) with one reference, a new X509_CINF, X509_ALGOR
 * and BIT STRING. Returns the certificate, or 0 on failure.
 */
X509Certificate *X509_new(void) {
    X509Certificate *x = (X509Certificate *)CRYPTO_malloc(0x1C);
    if (x == 0) {
        Asn1Ctx c;
        c.line = 0x52;
        ERR_put_error(13, 213, 33, 0, 0);
        return 0;
    }
    x->unk_00 = 0;
    x->valid = 0;
    x->name = 0;
    x->references = 1;
    if (!(x->cert_info = (s32)X509_CINF_new())) return 0;
    if (!(x->sig_alg = X509_ALGOR_new())) return 0;
    x->signature = ASN1_STRING_type_new(3);
    if (x->signature == 0) {
        x = 0;
    }
    return x;
}
/* localdecomp:end func_L39_004F4760 */

/* localdecomp:start func_L39_004F47F8 */
extern char x509_asn1_source_file[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);

/*
 * Adds one reference to an X509 certificate (CRYPTO_add_lock on its reference count, lock 3 =
 * X509). Parameter p is the certificate.
 */
void x509_add_reference(u8 *p) {
    crypto_add_lock(p + 0x14, 1, 3, x509_asn1_source_file, 0x61);
}
/* localdecomp:end func_L39_004F47F8 */

/* localdecomp:start func_L39_004F4818 */
typedef struct {
    s32 unk_00;
    void *cert_info;
    void *sig_alg;
    void *signature;
    s32 valid;
    s32 references;
    char *name;
} S_004F4818;
extern char x509_asn1_source_file_004F4818[];

/* OpenSSL X509_free */
/*
 * Drops one reference to an X509 certificate and frees it, with its X509_CINF, signature
 * algorithm, signature and cached name, when the count reaches zero. Parameter a is the
 * certificate; null is ignored.
 */
void X509_free(void *a) {
    S_004F4818 *x = a;

    if (x == 0) return;
    if (crypto_add_lock(&x->references, -1, 3, x509_asn1_source_file_004F4818, 0x6B) > 0) return;
    X509_CINF_free(x->cert_info);
    X509_ALGOR_free(x->sig_alg);
    ASN1_STRING_free(x->signature);
    if (x->name != 0) CRYPTO_free(x->name);
    CRYPTO_free(x);
}
/* localdecomp:end func_L39_004F4818 */

/* localdecomp:start func_L39_004F48A0 */
extern s32 D_L39_0046D6B8[];

/*
 * Stores the address of a constant table (D_L39_0046D6B8) in *out and returns 0. Parameter out
 * receives the table pointer.
 */
s32 x509_get_method_table(s32 *out) {
    *out = (s32)D_L39_0046D6B8;
    return 0;
}
/* localdecomp:end func_L39_004F48A0 */
