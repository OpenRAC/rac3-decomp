#include "common.h"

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
} S_004F3390;
extern S_004F3390 *func_L39_004BEED8(s32);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004FA480(s32);
extern s32 func_L39_005065C8(void);
extern s32 func_L39_004FAAB0(void);
extern s32 func_L39_004F4390(void);
extern s32 func_L39_004F3BC0(void);

/* X509_CINF_new: Allocates an empty X509_CINF (0x28 bytes) with its sub-objects: serial number, signature algorithm, issuer, validity, subject and public key.
 * Returns the new object, or 0 on failure. */
S_004F3390 *func_L39_004F3390(void) {
    S_004F3390 *cinf = func_L39_004BEED8(0x28);
    if (cinf == 0) {
        s32 err[12];
        err[11] = 0x76;
        func_L39_004BC6C8(13, 204, 33, 0, 0);
        return 0;
    }
    cinf->version = 0;
    if (!(cinf->serialNumber = func_L39_004FA480(2))) return 0;
    if (!(cinf->signature = func_L39_005065C8())) return 0;
    if (!(cinf->issuer = func_L39_004FAAB0())) return 0;
    if (!(cinf->validity = func_L39_004F4390())) return 0;
    if (!(cinf->subject = func_L39_004FAAB0())) return 0;
    if (!(cinf->key = func_L39_004F3BC0())) return 0;
    cinf->issuerUID = 0;
    cinf->subjectUID = 0;
    cinf->extensions = 0;
    return cinf;
}
/* localdecomp:end func_L39_004F3390 */

/* localdecomp:start func_L39_004F3458 */
/* log: v1 natural C (the shape of the file's other _free functions), against the corrected 0x90-byte entry.
   Callees defined later in the file with struct types not yet defined here are declared unprototyped. */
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
extern void func_L39_004FA4E8(void *);
extern void func_L39_00506630(void *);
extern void func_L39_004FAB48(void *);
extern void func_L39_004F4410();
extern void func_L39_004F3C40();
extern void func_L39_004F38C0();
extern void func_L39_004CC510(void *, void (*)());
extern void func_L39_004BEF28(void *);

/* X509_CINF_free: Frees an X509_CINF and everything it owns. A null pointer is ignored.
 * Parameter a is the object. */
void func_L39_004F3458(S_004F3458 *a) {
    if (a == 0) {
        return;
    }
    func_L39_004FA4E8(a->version);
    func_L39_004FA4E8(a->serialNumber);
    func_L39_00506630(a->signature);
    func_L39_004FAB48(a->issuer);
    func_L39_004F4410(a->validity);
    func_L39_004FAB48(a->subject);
    func_L39_004F3C40(a->key);
    func_L39_004FA4E8(a->issuerUID);
    func_L39_004FA4E8(a->subjectUID);
    func_L39_004CC510(a->extensions, func_L39_004F38C0);
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004F3458 */

/* localdecomp:start func_L39_004F34E8 */
/* X509_EXTENSION, laid out as func_L39_004F3830 (X509_EXTENSION_new) builds it: 0x20 bytes, a long at 0x10 */
typedef struct {
    void *object;
    s16 critical;
    s16 netscape_hack;
    s32 *value;
    s32 pad_c;
    long f10;
    s32 f18;
    s32 f1c;
} S_004F34E8;
extern s32 func_L39_004F97C0(void *, s32 *);
extern s32 func_L39_004F8D78(s32, s32 *);
extern s32 func_L39_004FAC48(s32 *, s32 *);
extern void *func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(s32 *, s32, s32, s32, s32);

/* OpenSSL i2d_X509_EXTENSION (a is the X509_EXTENSION that func_L39_004F3830 allocates) */
/* i2d_X509_EXTENSION: Encodes an X509_EXTENSION as DER (extnID, optional critical flag, extnValue).
 * Parameters: a is the extension, pp the in/out write pointer (0 asks only for the size).
 * Returns the encoded length. */
s32 func_L39_004F34E8(S_004F34E8 *a, s32 *pp) {
    s32 pass = 0;
    s32 size = 0, content_len = 0;
    s32 *p = 0;

    if (a == 0) return 0;

    p = 0;
    for (;;) {
        if (pass) {
            size = (s32)func_L39_004FA1A0(1, content_len, 16);
            if (pp == 0) return size;
            p = pp;
            func_L39_004F9FF8(p, 1, content_len, 16, 0);
        }
        content_len += func_L39_004F97C0(a->object, p);
        if (a->critical || a->netscape_hack)
            content_len += func_L39_004F8D78(a->critical, p);
        content_len += func_L39_004FAC48(a->value, p);
        if (++pass != 1) return size;
    }
}
/* localdecomp:end func_L39_004F34E8 */

/* localdecomp:start func_L39_004F35E0 */
/* log: v1 OpenSSL d2i_X509_EXTENSION, shaped as func_L39_004F39F0 */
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
} ASN1_CTX_004F35E0;
typedef struct {
    void *object;
    s16 critical;
    s16 netscape_hack;
    void *value;
    s32 pad_c;
    long argl;
    void *argp;
    void (*ex_free)(void *);
} S_004F35E0;
struct ASN1_CTX_004F3E90;
extern S_004F35E0 *func_L39_004F3830_004F35E0(void);
extern s32 func_L39_004FA2A8(struct ASN1_CTX_004F3E90 *, s64 *);
extern void *func_L39_004F9870(void **, u8 **, s64);
extern s32 func_L39_004F8E00(s32 *, u8 **, s64);
extern void *func_L39_004FAC68(void **, u8 **, s64);
extern s32 func_L39_004FA228(struct ASN1_CTX_004F3E90 *);
extern void func_L39_004FA538(u8 *, s32);

/* OpenSSL d2i_X509_EXTENSION */
/* d2i_X509_EXTENSION: Decodes a DER X509_EXTENSION: object id, optional BOOLEAN critical flag, OCTET STRING value.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the extension, or 0 on error. */
S_004F35E0 *func_L39_004F35E0(S_004F35E0 **a, u8 **pp, s64 length) {
    s32 i;
    ASN1_CTX_004F35E0 c;
    S_004F35E0 *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = func_L39_004F3830_004F35E0()) == 0) {
            c.line = 0x38;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L39_004FA2A8((struct ASN1_CTX_004F3E90 *)&c, &length)) {
        c.line = 0x3B;
        goto err;
    }
    c.q = c.p;
    if (func_L39_004F9870(&ret->object, &c.p, c.slen) == 0) {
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
        if (func_L39_004F8E00(&i, &c.p, c.slen) < 0) goto err;
        ret->critical = i;
        c.slen -= (c.p - c.q);
        if (ret->critical == 0) ret->netscape_hack = 1;
    }
    c.q = c.p;
    if (func_L39_004FAC68(&ret->value, &c.p, c.slen) == 0) {
        c.line = 0x4C;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!func_L39_004FA228((struct ASN1_CTX_004F3E90 *)&c)) {
        c.line = 0x4E;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    func_L39_004BC6C8(13, 0xA5, c.error, 0, 0);
    func_L39_004FA538(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L39_004F38C0(ret);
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

extern s32 func_L39_004E0A58(s32);

/* X509_EXTENSION_new: Allocates an empty X509_EXTENSION (0x20 bytes): a new ASN1_OBJECT and an empty OCTET STRING value.
 * Returns the object, or 0 on failure. */
S_004F3830 *func_L39_004F3830(void) {
    S_004F3830 *p = (S_004F3830 *)func_L39_004BEED8(32);
    if (p == 0) {
        s32 err[12];
        err[11] = 0x56;
        func_L39_004BC6C8(13, 208, 33, 0, 0);
        return 0;
    }
    p->object = func_L39_004E0A58(0);
    p->value = func_L39_004FA480(4);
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
    s32 f4;
    void *value;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 argp;
    void (*ex_free)(void *);
} S_004F38C0;
extern void func_L39_004F9A88(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BEF28(void *);

/* X509_EXTENSION_free: Frees an X509_EXTENSION: runs its ex_free callback if one is set, then frees the object id, the value and the struct.
 * Parameter a is the extension. A null pointer is ignored. */
void func_L39_004F38C0(S_004F38C0 *a) {
    if (a == 0) {
        return;
    }
    if (a->argp != 0 && a->ex_free != 0) {
        a->ex_free(a);
    }
    func_L39_004F9A88(a->object);
    func_L39_004FA4E8(a->value);
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004F38C0 */

/* localdecomp:start func_L39_004F3928 */
typedef struct { s32 *algor; s32 *public_key; } S_004F3928;
extern s32 func_L39_00506300(s32 *, s32 *);
extern s32 func_L39_004F8A78(s32 *, s32 *);
extern void *func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(s32 *, s32, s32, s32, s32);

/* i2d_X509_PUBKEY: Encodes an X509_PUBKEY as DER: SEQUENCE of the algorithm and the public key BIT STRING.
 * Parameters: arg0 is the key, arg1 the in/out write pointer (0 asks only for the size).
 * Returns the encoded length. */
void *func_L39_004F3928(S_004F3928 *key, s32 *pp) {
    s32 p;
    s32 content_len;
    void *total_len;

    if (key == 0) {
        return 0;
    }
    content_len = func_L39_00506300(key->algor, 0);
    content_len += func_L39_004F8A78(key->public_key, 0);
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    func_L39_004F9FF8(&p, 1, content_len, 16, 0);
    func_L39_00506300(key->algor, &p);
    func_L39_004F8A78(key->public_key, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F3928 */

/* localdecomp:start func_L39_004F39F0 */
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
} ASN1_CTX_004F39F0;
typedef struct {
    void *f0;
    void *f4;
    void *f8;
} S_004F39F0;
struct ASN1_CTX_004F3E90;
extern s32 func_L39_004FA2A8(struct ASN1_CTX_004F3E90 *, s64 *);
extern void *func_L39_005063D0(void **, u8 **, s64);
extern void *func_L39_004F8B88(void **, u8 **, s64);
extern void func_L39_004E1200(); /* prototyped later in the file (func_L39_004F3CA8's block) with its own struct type */
extern s32 func_L39_004FA228(struct ASN1_CTX_004F3E90 *);
extern void func_L39_004FA538(u8 *, s32);
extern void func_L39_004F3C40(S_004F39F0 *);

/* OpenSSL M_ASN1_D2I_* d2i function */
/* d2i_X509_PUBKEY: Decodes a DER X509_PUBKEY: the algorithm (d2i_X509_ALGOR) followed by the public key BIT STRING; any cached EVP_PKEY is dropped.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the object, or 0 on error. */
S_004F39F0 *func_L39_004F39F0(S_004F39F0 **a, u8 **pp, s64 length) {
    ASN1_CTX_004F39F0 c;
    S_004F39F0 *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (S_004F39F0 *)func_L39_004F3BC0()) == 0) {
            c.line = 0x2F;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L39_004FA2A8((struct ASN1_CTX_004F3E90 *)&c, &length)) {
        c.line = 0x32;
        goto err;
    }
    c.q = c.p;
    if (func_L39_005063D0(&ret->f0, &c.p, c.slen) == 0) {
        c.line = 0x33;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (func_L39_004F8B88(&ret->f4, &c.p, c.slen) == 0) {
        c.line = 0x34;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ret->f8 != 0) {
        func_L39_004E1200(ret->f8);
        ret->f8 = 0;
    }
    if (!func_L39_004FA228((struct ASN1_CTX_004F3E90 *)&c)) {
        c.line = 0x3A;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    func_L39_004BC6C8(13, 0xAA, c.error, 0, 0);
    func_L39_004FA538(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L39_004F3C40(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F39F0 */

/* localdecomp:start func_L39_004F3BC0 */
typedef struct ASN1_CTX_004F3BC0 {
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
} ASN1_CTX_004F3BC0;

typedef struct S_004F3BC0 {
    s32 algor;
    s32 public_key;
    s32 pkey;
} S_004F3BC0;

/* X509_PUBKEY_new: Allocates an empty X509_PUBKEY (12 bytes): a new X509_ALGOR and an empty BIT STRING, with no cached key.
 * Returns the object as an integer, or 0 on failure. */
s32 func_L39_004F3BC0(void) {
    S_004F3BC0 *ret = 0;
    ASN1_CTX_004F3BC0 c;

    ret = (S_004F3BC0 *)func_L39_004BEED8(12);
    if (ret == 0) {
        c.line = 0x42;
        func_L39_004BC6C8(13, 215, 33, 0, 0);
        return 0;
    }
    if (!(ret->algor = func_L39_005065C8())) {
        return 0;
    }
    if (!(ret->public_key = func_L39_004FA480(3))) {
        return 0;
    }
    ret->pkey = 0;
    return (s32)ret;
}
/* localdecomp:end func_L39_004F3BC0 */

/* localdecomp:start func_L39_004F3C40 */
extern void func_L39_00506630(void *);

/* X509_PUBKEY_free: Frees an X509_PUBKEY: algorithm, key BIT STRING, cached EVP_PKEY and the struct.
 * Parameter a is the object; null is ignored. */
void func_L39_004F3C40(S_004F39F0 *a) {
    if (a == 0) {
        return;
    }
    func_L39_00506630(a->f0);
    func_L39_004FA4E8(a->f4);
    if (a->f8 != 0) {
        func_L39_004E1200(a->f8);
    }
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004F3C40 */

LINKER_REMNANT("asm/levels", func_L39_004F3CA0);

/* localdecomp:start func_L39_004F3CA8 */
typedef struct N_004F3CA8 { u32 f0; struct N_004F3CA8 *f4; struct N_004F3CA8 *f8; } N_004F3CA8;
typedef struct { s32 f0; s32 f4; s32 f8; N_004F3CA8 *fC; s32 f10; } S3_004F3CA8;
typedef struct { N_004F3CA8 *f0; N_004F3CA8 *f4; S3_004F3CA8 *f8; } S4_004F3CA8;
extern s32 func_L39_004E0C88(u32);
extern S3_004F3CA8 *func_L39_00501658(s32, s32, N_004F3CA8 **, u64);
extern s32 func_L39_005013E0(N_004F3CA8 **, N_004F3CA8 **, u64);
extern void func_L39_004E1200(S3_004F3CA8 *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);

/* X509_PUBKEY_get: Returns the public key of an X509_PUBKEY as an EVP_PKEY, decoding and caching it on first use.
 * Parameter key is the X509_PUBKEY. Returns the cached or newly decoded key, or 0 on error (ERR code 0x98).
 * Type 0x74 is NID_dsa: a DSA key also gets its parameters from the algorithm. */
S3_004F3CA8 *func_L39_004F3CA8(S4_004F3CA8 *key) {
    S3_004F3CA8 *pkey = 0;
    N_004F3CA8 *algor;
    N_004F3CA8 *tmp;
    s32 nid;

    if (key == 0) {
        goto fail;
    }
    if (key->f8 != 0) {
        return key->f8;
    }
    if (key->f4 == 0) {
        goto fail;
    }
    nid = func_L39_004E0C88(key->f0->f0);
    tmp = key->f4->f8;
    pkey = func_L39_00501658(nid, 0, &tmp, key->f4->f0);
    if (pkey == 0) {
        func_L39_004BC6C8(11, 0xD1, 0x98, 0, 0);
        goto fail;
    }
    pkey->f10 = 0;
    algor = key->f0;
    if (pkey->f0 == 0x74) {
        if (algor->f4->f0 == 0x10) {
            pkey->fC->f8 = 0;
            tmp = algor->f4->f4->f8;
            if (!func_L39_005013E0(&pkey->fC, &tmp, algor->f4->f4->f0)) {
                goto fail;
            }
        }
        pkey->f10 = 1;
    }
    key->f8 = pkey;
    return pkey;
fail:
    if (pkey != 0) {
        func_L39_004E1200(pkey);
    }
    return 0;
}
/* localdecomp:end func_L39_004F3CA8 */

/* localdecomp:start func_L39_004F3DC8 */
typedef struct { s32 *algor; s32 *digest; } S_004F3DC8;
extern s32 func_L39_00506300(s32 *, s32 *);
extern s32 func_L39_004FAC48(s32 *, s32 *);
extern void *func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(s32 *, s32, s32, s32, s32);

/* i2d_X509_SIG: Encodes an X509_SIG (digest algorithm plus digest OCTET STRING) as DER.
 * Parameters: arg0 is the object, arg1 the in/out write pointer (0 asks only for the size).
 * Returns the encoded length. */
void *func_L39_004F3DC8(S_004F3DC8 *sig, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (sig == 0) {
        return 0;
    }
    content_len = func_L39_00506300(sig->algor, 0);
    content_len += func_L39_004FAC48(sig->digest, 0);
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    func_L39_004F9FF8(&p, 1, content_len, 16, 0);
    func_L39_00506300(sig->algor, &p);
    func_L39_004FAC48(sig->digest, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F3DC8 */

/* localdecomp:start func_L39_004F3E90 */
typedef struct ASN1_CTX_004F3E90 {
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
} ASN1_CTX_004F3E90;

typedef struct S_004F3E90 {
    void *f0;
    void *f4;
} S_004F3E90;

extern S_004F3E90 *func_L39_004F4048(void);
extern s32 func_L39_004FA2A8(ASN1_CTX_004F3E90 *, s64 *);
extern void *func_L39_005063D0(void **, u8 **, s64);
extern void *func_L39_004FAC68(void **, u8 **, s64);
extern s32 func_L39_004FA228(ASN1_CTX_004F3E90 *);
extern s32 func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_L39_004FA538(u8 *, s32);
extern void func_L39_004F40C8(S_004F3E90 *);

/* an OpenSSL d2i_ function built from the M_ASN1_D2I_ macros */
/* d2i_X509_SIG: Decodes a DER X509_SIG: the digest algorithm followed by the digest OCTET STRING.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the object, or 0 on error. */
S_004F3E90 *func_L39_004F3E90(S_004F3E90 **a, u8 **pp, s64 length) {
    S_004F3E90 *ret = 0;
    ASN1_CTX_004F3E90 c;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = func_L39_004F4048()) == 0) {
            c.line = 0x29;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!func_L39_004FA2A8(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (func_L39_005063D0(&ret->f0, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (func_L39_004FAC68(&ret->f4, &c.p, c.slen) == 0) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!func_L39_004FA228(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != 0) *a = ret;
    return ret;
err:
    func_L39_004BC6C8(0xD, 0xAE, c.error, 0, 0);
    func_L39_004FA538(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) func_L39_004F40C8(ret);
    return 0;
}
/* localdecomp:end func_L39_004F3E90 */

/* localdecomp:start func_L39_004F4048 */
/* X509_SIG_new: Allocates an empty X509_SIG (8 bytes) with a new X509_ALGOR and an empty OCTET STRING.
 * Returns the object, or 0 on failure. */
S_004F3E90 *func_L39_004F4048(void) {
    S_004F3E90 *p = (S_004F3E90 *)func_L39_004BEED8(8);
    if (p == 0) {
        ASN1_CTX_004F3E90 c;
        c.line = 0x37;
        func_L39_004BC6C8(13, 219, 33, 0, 0);
        return 0;
    }
    if (!(p->f0 = (void *)func_L39_005065C8())) return 0;
    p->f4 = (void *)func_L39_004FA480(4);
    if (p->f4 == 0) {
        p = 0;
    }
    return p;
}
/* localdecomp:end func_L39_004F4048 */

/* localdecomp:start func_L39_004F40C8 */
extern void func_L39_00506630(void *);
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BEF28(void *);

/* X509_SIG_free: Frees an X509_SIG: the algorithm, the digest and the struct. A null pointer is ignored.
 * Parameter a is the object. */
void func_L39_004F40C8(S_004F3E90 *a) {
    if (a == 0) return;
    func_L39_00506630(a->f0);
    func_L39_004FA4E8(a->f4);
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004F40C8 */

/* localdecomp:start func_L39_004F4110 */
typedef struct { s32 *notBefore; s32 *notAfter; } S_004F4110;
extern s32 func_L39_004F9B38(s32 *, s32 *);
extern void *func_L39_004FA1A0(s32, s32, s32);
extern void func_L39_004F9FF8(s32 *, s32, s32, s32, s32);

/* i2d_X509_VAL: Encodes an X509_VAL (notBefore and notAfter times) as DER.
 * Parameters: arg0 is the object, arg1 the in/out write pointer (0 asks only for the size).
 * Returns the encoded length. */
void *func_L39_004F4110(S_004F4110 *val, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (val == 0) {
        return 0;
    }
    content_len = func_L39_004F9B38(val->notBefore, 0);
    content_len += func_L39_004F9B38(val->notAfter, 0);
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    func_L39_004F9FF8(&p, 1, content_len, 16, 0);
    func_L39_004F9B38(val->notBefore, &p);
    func_L39_004F9B38(val->notAfter, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F4110 */

/* localdecomp:start func_L39_004F41D8 */
typedef struct {
    void *f0;
    void *f4;
} S_004F41D8;
extern void *func_L39_004F9B58(void **, u8 **, s64);
extern void func_L39_004F4410(S_004F41D8 *);

/* OpenSSL M_ASN1_D2I_* d2i function */
/* d2i_X509_VAL: Decodes a DER X509_VAL: the notBefore and notAfter times.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the object, or 0 on error. */
S_004F41D8 *func_L39_004F41D8(S_004F41D8 **a, u8 **pp, s64 length) {
    ASN1_CTX_004F3E90 c;
    S_004F41D8 *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (S_004F41D8 *)func_L39_004F4390()) == 0) {
            c.line = 0x29;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L39_004FA2A8(&c, &length)) {
        c.line = 0x2C;
        goto err;
    }
    c.q = c.p;
    if (func_L39_004F9B58(&ret->f0, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (func_L39_004F9B58(&ret->f4, &c.p, c.slen) == 0) {
        c.line = 0x2E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!func_L39_004FA228(&c)) {
        c.line = 0x2F;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    func_L39_004BC6C8(13, 0xAF, c.error, 0, 0);
    func_L39_004FA538(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L39_004F4410(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F41D8 */

/* localdecomp:start func_L39_004F4390 */
typedef struct {
    s32 notBefore;
    s32 notAfter;
} S_004F4390;

/* X509_VAL_new: Allocates an empty X509_VAL (8 bytes): two UTCTIME strings (string type 23).
 * Returns the object as an integer, or 0 on failure. */
s32 func_L39_004F4390(void) {
    S_004F4390 *p = (S_004F4390 *)func_L39_004BEED8(8);
    if (p == 0) {
        ASN1_CTX_004F3E90 c;
        c.line = 0x37;
        func_L39_004BC6C8(13, 221, 33, 0, 0);
        return 0;
    }
    if (!(p->notBefore = func_L39_004FA480(23))) return 0;
    p->notAfter = func_L39_004FA480(23);
    if (p->notAfter == 0) {
        p = 0;
    }
    return (s32)p;
}
/* localdecomp:end func_L39_004F4390 */

/* localdecomp:start func_L39_004F4410 */
/* log: v1 natural C (the file's S_004F41D8, shape of the file's other _free functions), against the corrected
   0x48-byte entry. */
extern void func_L39_004FA4E8(void *);
extern void func_L39_004BEF28(void *);

/* X509_VAL_free: Frees an X509_VAL: both times and the struct. A null pointer is ignored.
 * Parameter a is the object. */
void func_L39_004F4410(S_004F41D8 *a) {
    if (a == 0) {
        return;
    }
    func_L39_004FA4E8(a->f0);
    func_L39_004FA4E8(a->f4);
    func_L39_004BEF28(a);
}
/* localdecomp:end func_L39_004F4410 */

LINKER_REMNANT("asm/levels", func_L39_004F4458);

/* localdecomp:start func_L39_004F4460 */
typedef struct { s32 f0; s32 *cert_info; s32 *sig_alg; s32 *signature; } S_004F4460;
extern s32 func_L39_004F2B50(s32 *, s32 *);

/* i2d_X509: Encodes an X509 certificate as DER: the X509_CINF, the signature algorithm and the signature BIT STRING.
 * Parameters: arg0 is the certificate, arg1 the in/out write pointer (0 asks only for the size).
 * Returns the encoded length. */
void *func_L39_004F4460(S_004F4460 *x, s32 *pp) {
    void *total_len;
    s32 content_len;
    s32 p;

    if (x == 0) {
        return 0;
    }
    content_len = func_L39_004F2B50(x->cert_info, 0);
    content_len += func_L39_00506300(x->sig_alg, 0);
    content_len += func_L39_004F8A78(x->signature, 0);
    total_len = func_L39_004FA1A0(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    func_L39_004F9FF8(&p, 1, content_len, 16, 0);
    func_L39_004F2B50(x->cert_info, &p);
    func_L39_00506300(x->sig_alg, &p);
    func_L39_004F8A78(x->signature, &p);
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_004F4460 */

/* localdecomp:start func_L39_004F4540 */
typedef struct {
    void *f14_pad[5];
    void *subject;
} S_CINF_004F4540;
typedef struct {
    s32 f0;
    S_CINF_004F4540 *cert_info;
    void *sig_alg;
    void *signature;
    s32 f10;
    s32 f14;
    char *name;
} S_004F4540;
/* X509_new; an alias, as func_L39_004F4760 is defined later in the file under a type not yet declared here */
extern void *func_L39_004F4760_004F4540(void);
extern void *func_L39_004F2DF8(void *, u8 **, s64);
extern char *func_L39_004CC810(void *, char *, s32);
extern void func_L39_004F4818(void *);

/* OpenSSL d2i_X509, built from the M_ASN1_D2I_ macros */
/* d2i_X509: Decodes a DER X509 certificate: the X509_CINF, signature algorithm and signature, and caches the subject name string.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the certificate, or 0 on error. */
S_004F4540 *func_L39_004F4540(S_004F4540 **a, u8 **pp, s64 length) {
    ASN1_CTX_004F3E90 c;
    S_004F4540 *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = (S_004F4540 *)func_L39_004F4760_004F4540()) == 0) {
            c.line = 0x3D;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : (c.p + length);
    if (!func_L39_004FA2A8(&c, &length)) {
        c.line = 0x40;
        goto err;
    }
    c.q = c.p;
    if (func_L39_004F2DF8(&ret->cert_info, &c.p, c.slen) == 0) {
        c.line = 0x41;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (func_L39_005063D0(&ret->sig_alg, &c.p, c.slen) == 0) {
        c.line = 0x42;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (func_L39_004F8B88(&ret->signature, &c.p, c.slen) == 0) {
        c.line = 0x43;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ret->name != 0) {
        func_L39_004BEF28(ret->name);
    }
    ret->name = func_L39_004CC810(ret->cert_info->subject, 0, 0);
    if (!func_L39_004FA228(&c)) {
        c.line = 0x48;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    func_L39_004BC6C8(13, 0x9F, c.error, 0, 0);
    func_L39_004FA538(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) {
        func_L39_004F4818(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_004F4540 */

/* localdecomp:start func_L39_004F4760 */
typedef struct {
    s32 f0;
    s32 cert_info;
    s32 sig_alg;
    s32 signature;
    s32 valid;
    s32 references;
    s32 name;
} S_004F4760;

/* X509_new: Allocates an empty X509 certificate (0x1C bytes) with one reference, a new X509_CINF, X509_ALGOR and BIT STRING.
 * Returns the certificate, or 0 on failure. */
S_004F4760 *func_L39_004F4760(void) {
    S_004F4760 *x = (S_004F4760 *)func_L39_004BEED8(0x1C);
    if (x == 0) {
        ASN1_CTX_004F3E90 c;
        c.line = 0x52;
        func_L39_004BC6C8(13, 213, 33, 0, 0);
        return 0;
    }
    x->f0 = 0;
    x->valid = 0;
    x->name = 0;
    x->references = 1;
    if (!(x->cert_info = (s32)func_L39_004F3390())) return 0;
    if (!(x->sig_alg = func_L39_005065C8())) return 0;
    x->signature = func_L39_004FA480(3);
    if (x->signature == 0) {
        x = 0;
    }
    return x;
}
/* localdecomp:end func_L39_004F4760 */

/* localdecomp:start func_L39_004F47F8 */
extern char D_L39_00478D68[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);

/* x509_add_reference: Adds one reference to an X509 certificate (CRYPTO_add_lock on its reference count at +0x14, lock 3 = X509).
 * Parameter p is the certificate. */
void func_L39_004F47F8(u8 *p) {
    func_L39_004BECF0(p + 0x14, 1, 3, D_L39_00478D68, 0x61);
}
/* localdecomp:end func_L39_004F47F8 */

/* localdecomp:start func_L39_004F4818 */
/* log: bundle64 candidate; D_L39_00478D68 aliased as D_L39_00478D68_004F4818 for NTSC-U (0x00478E68 there); declarations made to agree with the file:
   func_L39_004F3458 is defined earlier in the file (not redeclared), parameter void * as the file declares */
typedef struct {
    s32 f0;
    void *cert_info;
    void *sig_alg;
    void *signature;
    s32 valid;
    s32 references;
    char *name;
} S_004F4818;
extern char D_L39_00478D68_004F4818[];
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);

/* OpenSSL X509_free */
/* X509_free: Drops one reference to an X509 certificate and frees it, with its X509_CINF, signature algorithm, signature and cached name, when the count reaches zero.
 * Parameter a is the certificate; null is ignored. */
void func_L39_004F4818(void *a) {
    S_004F4818 *x = (S_004F4818 *)a;

    if (x == 0) return;
    if (func_L39_004BECF0(&x->references, -1, 3, D_L39_00478D68_004F4818, 0x6B) > 0) return;
    func_L39_004F3458(x->cert_info);
    func_L39_00506630(x->sig_alg);
    func_L39_004FA4E8(x->signature);
    if (x->name != 0) func_L39_004BEF28(x->name);
    func_L39_004BEF28(x);
}
/* localdecomp:end func_L39_004F4818 */

/* localdecomp:start func_L39_004F48A0 */
extern s32 D_L39_0046D6B8[];

/* x509_get_method_table: Stores the address of a constant table (D_L39_0046D6B8) in *out and returns 0.
 * Parameter out receives the table pointer. */
s32 func_L39_004F48A0(s32 *out) {
    *out = (s32)D_L39_0046D6B8;
    return 0;
}
/* localdecomp:end func_L39_004F48A0 */
