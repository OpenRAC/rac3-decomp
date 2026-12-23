#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004F2DF8 */
/* an OpenSSL d2i_X509_CINF built from the M_ASN1_D2I_ macros (see `d2i_X509_SIG`) */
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

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
} Asn1Integer;

typedef struct {
    s32 num;
} X509ExtensionStack;

typedef struct {
    Asn1Integer *version;
    void *serialNumber;
    void *signature;
    void *issuer;
    void *validity;
    void *subject;
    void *key;
    void *issuerUID;
    void *subjectUID;
    X509ExtensionStack *extensions;
} X509CertInfo;

extern X509CertInfo *X509_CINF_new(void);
extern s32 asn1_GetSequence(Asn1Ctx *, s64 *);
extern s32 ASN1_get_object(u8 **, s64 *, s32 *, s32 *, s64);
extern void *d2i_ASN1_INTEGER(void *, u8 **, s64);
extern void ASN1_STRING_free(void *);
extern void *d2i_X509_ALGOR(void *, u8 **, s64);
extern void *d2i_X509_NAME(void *, u8 **, s64);
extern void *d2i_X509_VAL(void *, u8 **, s64);
extern void *d2i_X509_PUBKEY(void *, u8 **, s64);
extern void *d2i_ASN1_BIT_STRING(void *, u8 **, s64);
extern void *sk_pop(X509ExtensionStack *);
extern void X509_EXTENSION_free(void *);
extern u8 D_L39_004F35E0[];
extern void *d2i_ASN1_SET(void *, u8 **, s64, void *, void *, s32, s32);
extern s32 asn1_Finish(Asn1Ctx *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void asn1_add_error(u8 *, s32);
extern void X509_CINF_free(X509CertInfo *);

/* d2i_X509_CINF: Decodes a DER X509_CINF (the signed part of a certificate) in OpenSSL's M_ASN1_D2I style.
 * Parameters: a is an optional in/out pointer to reuse an existing object, pp is the in/out read pointer, length the bytes available.
 * Returns the object, or 0 after ERR_put_error and asn1_add_error. Version, serial, signature, issuer, validity, subject, key, then UIDs and extensions for v2 and v3. */
X509CertInfo *d2i_X509_CINF(X509CertInfo **a, u8 **pp, s64 length) {
    X509CertInfo *ret = 0;
    Asn1Ctx c;
    s32 ver = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = X509_CINF_new()) == 0) {
            c.line = 0x3B;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + (s32)length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x3E;
        goto err;
    }
    if (*c.p == 0xA0) {
        if (c.slen != 0) {
            s32 Tinf, Ttag, Tclass;
            s64 Tlen;

            c.q = c.p;
            Tinf = ASN1_get_object(&c.p, &Tlen, &Ttag, &Tclass, c.slen);
            if ((Tinf & 0x80) || Tlen > c.slen - (c.p - c.q)) {
                c.error = 5;
                c.line = 0x42;
                goto err;
            }
            if (d2i_ASN1_INTEGER(&ret->version, &c.p, Tlen) == 0) {
                c.line = 0x42;
                goto err;
            }
            c.slen -= (c.p - c.q);
        }
        if (ret->version->data != 0) {
            ver = ret->version->data[0];
        }
    } else {
        if (ret->version != 0) {
            ASN1_STRING_free(ret->version);
            ret->version = 0;
        }
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&ret->serialNumber, &c.p, c.slen) == 0) {
        c.line = 0x4E;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_ALGOR(&ret->signature, &c.p, c.slen) == 0) {
        c.line = 0x4F;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_NAME(&ret->issuer, &c.p, c.slen) == 0) {
        c.line = 0x50;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_VAL(&ret->validity, &c.p, c.slen) == 0) {
        c.line = 0x51;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_NAME(&ret->subject, &c.p, c.slen) == 0) {
        c.line = 0x52;
        goto err;
    }
    c.slen -= (c.p - c.q);
    c.q = c.p;
    if (d2i_X509_PUBKEY(&ret->key, &c.p, c.slen) == 0) {
        c.line = 0x53;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (ver > 0) {
        s32 _tmp;

        if (ret->issuerUID != 0) {
            ASN1_STRING_free(ret->issuerUID);
            ret->issuerUID = 0;
        }
        if (ret->subjectUID != 0) {
            ASN1_STRING_free(ret->subjectUID);
            ret->subjectUID = 0;
        }
        if (c.slen != 0) {
            _tmp = *c.p;
            if ((_tmp & 0xDF) == 0x81) {
                *c.p = (_tmp & 0xE0) | 3;
                c.q = c.p;
                if (d2i_ASN1_BIT_STRING(&ret->issuerUID, &c.p, c.slen) == 0) {
                    c.line = 0x61;
                    goto err;
                }
                c.slen -= (c.p - c.q);
                *c.q = _tmp;
            }
        }
        if (c.slen != 0) {
            _tmp = *c.p;
            if ((_tmp & 0xDF) == 0x82) {
                *c.p = (_tmp & 0xE0) | 3;
                c.q = c.p;
                if (d2i_ASN1_BIT_STRING(&ret->subjectUID, &c.p, c.slen) == 0) {
                    c.line = 0x63;
                    goto err;
                }
                c.slen -= (c.p - c.q);
                *c.q = _tmp;
            }
        }
    }
    if (ver >= 2) {
        if (ret->extensions != 0 && ret->extensions->num != 0) {
            do {
                X509_EXTENSION_free(sk_pop(ret->extensions));
            } while (ret->extensions->num != 0);
        }
        if (c.slen != 0 && *c.p == 0xA3) {
            s32 Tinf, Ttag, Tclass;
            s64 Tlen;

            c.q = c.p;
            Tinf = ASN1_get_object(&c.p, &Tlen, &Ttag, &Tclass, c.slen);
            if ((Tinf & 0x80) || Tlen > c.slen - (c.p - c.q)) {
                c.error = 5;
                c.line = 0x6C;
                goto err;
            }
            if (d2i_ASN1_SET(&ret->extensions, &c.p, Tlen, D_L39_004F35E0, X509_EXTENSION_free, 0x10, 0) == 0) {
                c.line = 0x6C;
                goto err;
            }
            c.slen -= (c.p - c.q);
        }
    }
    if (!asn1_Finish(&c)) {
        c.line = 0x6E;
        goto err;
    }
    *pp = c.p;
    if (a != 0) *a = ret;
    return ret;
err:
    ERR_put_error(0xD, 0xA2, c.error, 0, 0);
    asn1_add_error(*pp, c.q - *pp);
    if (ret != 0 && (a == 0 || *a != ret)) X509_CINF_free(ret);
    return 0;
}
/* localdecomp:end func_L39_004F2DF8 */
