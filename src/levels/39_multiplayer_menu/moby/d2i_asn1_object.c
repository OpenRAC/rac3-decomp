#include "common.h"
#include "names/levels/level_39.h"
#include "names/variants/levels/39_multiplayer_menu/moby/d2i_asn1_object.h"

/* localdecomp:start func_L39_004F9870 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 len;
    void *unk_10;
    s32 unk_14;
} Asn1Object;

extern void *ASN1_OBJECT_new(void);
extern void ASN1_OBJECT_free(Asn1Object *);
extern s32 ASN1_get_object(u8 **, long *, s32 *, s32 *, long);
extern void CRYPTO_free(void *);
extern void *CRYPTO_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *mp_memcpy(void *, void *, s32);

/* OpenSSL's d2i_ASN1_OBJECT */
/*
 * Decodes a DER OBJECT IDENTIFIER: checks the header and the tag 6, then copies the content into
 * the object (a new one when a is empty or not heap allocated). Parameters: a an optional in/out
 * object, pp the in/out read pointer, length the bytes available. Returns the object, or 0 on
 * error (reasons 0x65, 0x72 wrong tag, 0x21 out of memory).
 */
Asn1Object *d2i_ASN1_OBJECT(Asn1Object **a, u8 **pp, long length) {
    Asn1Object *ret = 0;
    u8 *p;
    u8 *data;
    u8 *buf;
    long len;
    s32 inf, tag, xclass;
    s32 i = 0;

    if (a == 0 || *a == 0 || !((*a)->unk_14 & 1)) {
        if ((ret = ASN1_OBJECT_new()) == 0)
            return 0;
    } else {
        ret = *a;
    }
    p = *pp;
    inf = ASN1_get_object(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 0x65;
        goto err;
    }
    if (len > length - (p - *pp)) {
        i = 0x65;
        goto err;
    }
    if (tag != 6) {
        i = 0x72;
        goto err;
    }
    data = ret->unk_10;
    if (data == 0 || ret->len < len) {
        if (data != 0)
            CRYPTO_free(data);
        buf = CRYPTO_malloc(len);
        ret->unk_10 = buf;
        ret->unk_14 |= 8;
        if (buf == 0) {
            i = 0x21;
            goto err;
        }
        data = buf;
    }
    mp_memcpy(data, p, len);
    ret->len = len;
    ret->unk_00 = 0;
    ret->unk_04 = 0;
    p += len;
    if (a != 0)
        *a = ret;
    *pp = p;
    return ret;
err:
    ERR_put_error(0xD, 0x81, i, 0, 0);
    if (ret != 0 && (a == 0 || *a != ret))
        ASN1_OBJECT_free(ret);
    return 0;
}
/* localdecomp:end func_L39_004F9870 */
