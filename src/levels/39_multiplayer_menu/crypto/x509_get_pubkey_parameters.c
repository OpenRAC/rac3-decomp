#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_005061D8 */
/* OpenSSL's X509_get_pubkey_parameters (old STACK with num/data fields read directly) */
typedef struct {
    s32 num;
    void **data;
} X509CertChain;
s32 EVP_PKEY_missing_parameters(void *);
void *x509_get_pubkey(void *);
s32 evp_pkey_copy_parameters(void *, void *);
void ERR_put_error(s32, s32, s32, s32, s32);
/* X509_get_pubkey_parameters: Gives a key without parameters the DSA parameters of the first certificate in the chain that has them, and copies them to the earlier certificates and to the key itself.
 * Parameters: pkey the key, chain the certificate stack. Returns 1 on success, 0 when no certificate has the parameters (reasons 0xA1, 0xA2). */
s32 X509_get_pubkey_parameters(void *pkey, X509CertChain *chain) {
    void *ktmp = 0;
    void *ktmp2;
    s32 i, j;

    if (pkey != 0 && !EVP_PKEY_missing_parameters(pkey)) {
        return 1;
    }
    for (i = 0; i < chain->num; i++) {
        ktmp = x509_get_pubkey(chain->data[i]);
        if (ktmp == 0) {
            ERR_put_error(0xB, 0xDF, 0xA2, 0, 0);
            return 0;
        }
        if (!EVP_PKEY_missing_parameters(ktmp)) {
            break;
        } else {
            ktmp = 0;
        }
    }
    if (ktmp == 0) {
        ERR_put_error(0xB, 0xDF, 0xA1, 0, 0);
        return 0;
    }
    for (j = i - 1; j >= 0; j--) {
        ktmp2 = x509_get_pubkey(chain->data[j]);
        evp_pkey_copy_parameters(ktmp2, ktmp);
    }
    if (pkey != 0) {
        evp_pkey_copy_parameters(pkey, ktmp);
    }
    return 1;
}
/* localdecomp:end func_L39_005061D8 */

/* localdecomp:start func_L39_00506300 */
typedef struct S_00506300 { void *f0; void *f4; } S_00506300;
s32 i2d_ASN1_OBJECT(void *, u8 **);
s32 i2d_ASN1_TYPE(void *, u8 **);
s32 ASN1_object_size(s32, s32, s32);
void ASN1_put_object(u8 **, s32, s32, s32, s32);

/* i2d_X509_ALGOR: Encodes an X509_ALGOR as DER: a SEQUENCE of the algorithm OBJECT and the optional parameter.
 * Parameters: a the value, pp the in/out write pointer (0 to only measure). Returns the encoded length. */
s32 i2d_X509_ALGOR(S_00506300 *algor, u8 **pp) {
    s32 content_len;
    s32 total_len;
    u8 *p;

    if (algor == 0) {
        return 0;
    }
    content_len = i2d_ASN1_OBJECT(algor->f0, 0);
    if (algor->f4 != 0) {
        content_len += i2d_ASN1_TYPE(algor->f4, 0);
    }
    total_len = ASN1_object_size(1, content_len, 16);
    if (pp == 0) {
        return total_len;
    }
    p = *pp;
    ASN1_put_object(&p, 1, content_len, 16, 0);
    i2d_ASN1_OBJECT(algor->f0, &p);
    if (algor->f4 != 0) {
        i2d_ASN1_TYPE(algor->f4, &p);
    }
    *pp = p;
    return total_len;
}
/* localdecomp:end func_L39_00506300 */

/* localdecomp:start func_L39_005063D0 */
/* an OpenSSL d2i_X509_ALGOR built from the M_ASN1_D2I_ macros (see `d2i_X509_NAME`) */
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
} X509AlgorDecodeContext;

typedef struct {
    void *algorithm;
    void *parameter;
} X509AlgorRecord;

extern X509AlgorRecord *X509_ALGOR_new(void);
extern s32 asn1_GetSequence(X509AlgorDecodeContext *, s64 *);
extern void *d2i_ASN1_OBJECT(void *, u8 **, s64);
extern s32 asn1_check_infinite_end(u8 **, long);
extern void *d2i_ASN1_TYPE(void *, u8 **, s64);
extern void ASN1_TYPE_free(void *);
extern s32 asn1_Finish(X509AlgorDecodeContext *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void asn1_add_error(u8 *, s32);
extern void X509_ALGOR_free(X509AlgorRecord *);

/* d2i_X509_ALGOR: Decodes a DER X509_ALGOR: a SEQUENCE of the algorithm OBJECT and an optional parameter (an ASN1_TYPE).
 * Parameters: arg0 an optional in/out object, pp the in/out read pointer, length the bytes available. Returns the object, or 0 on error. */
void *d2i_X509_ALGOR(void *out_algor, u8 **pp, s64 length) {
    X509AlgorRecord **a = out_algor;
    X509AlgorDecodeContext c;
    X509AlgorRecord *ret = 0;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = X509_ALGOR_new()) == 0) {
            c.line = 0x2C;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + (s32)length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x2F;
        goto err;
    }
    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->algorithm, &c.p, c.slen) == 0) {
        c.line = 0x30;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if (!(((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = asn1_check_infinite_end(&c.p, c.slen)))) {
        c.q = c.p;
        if (d2i_ASN1_TYPE(&ret->parameter, &c.p, c.slen) == 0) {
            c.line = 0x32;
            goto err;
        }
        c.slen -= (c.p - c.q);
    } else {
        ASN1_TYPE_free(ret->parameter);
        ret->parameter = 0;
    }
    if (!asn1_Finish(&c)) {
        c.line = 0x38;
        goto err;
    }
    *pp = c.p;
    if (a != 0) {
        *a = ret;
    }
    return ret;
err:
    ERR_put_error(0xD, 0xA0, c.error, 0, 0);
    asn1_add_error(*pp, (s32)(c.q - *pp));
    if (ret != 0 && (a == 0 || *a != ret)) {
        X509_ALGOR_free(ret);
    }
    return 0;
}
/* localdecomp:end func_L39_005063D0 */

/* localdecomp:start func_L39_005065C8 */
/* OpenSSL's X509_ALGOR_new: the error line kept in a local as the ASN1 macros do */
extern void *CRYPTO_malloc(s32);
extern void *obj_nid2obj(s32);

/* X509_ALGOR_new: Allocates an X509_ALGOR with a new empty OBJECT and no parameter. Returns it, or 0 when out of memory. */
X509AlgorRecord *X509_ALGOR_new(void) {
    X509AlgorRecord *p = CRYPTO_malloc(sizeof(X509AlgorRecord));

    if (p != 0) {
        p->algorithm = obj_nid2obj(0);
        p->parameter = 0;
        return p;
    } else {
        s32 err[12];
        err[11] = 0x40;
        ERR_put_error(13, 202, 33, 0, 0);
        return 0;
    }
}
/* localdecomp:end func_L39_005065C8 */

/* localdecomp:start func_L39_00506630 */
extern void ASN1_OBJECT_free(void *);
extern void CRYPTO_free(void *);

/* X509_ALGOR_free: Frees an X509_ALGOR: the algorithm OBJECT, the parameter and the structure. A null pointer is ignored.
 * Parameter a is the object. */
void X509_ALGOR_free(X509AlgorRecord *algor) {
    if (algor == 0) return;
    ASN1_OBJECT_free(algor->algorithm);
    ASN1_TYPE_free(algor->parameter);
    CRYPTO_free(algor);
}
/* localdecomp:end func_L39_00506630 */

LINKER_REMNANT("asm/levels", func_L39_00506678);
