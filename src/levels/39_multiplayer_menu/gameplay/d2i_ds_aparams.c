#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"

typedef struct S_00504410 {
    u8 pad[0x20];
    u8 *f20;
    void (*f24)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} S_00504410;

/* localdecomp:start func_L39_005013E0 */
typedef struct Asn1DecodeContext {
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
} Asn1DecodeContext;

typedef struct Asn1String {
    s32 length;
    s32 type;
    u8 *data;
} Asn1String;

typedef struct DSA_005013E0 {
    s32 pad0;
    s32 version;
    s32 write_params;
    void *p;
    void *q;
    void *g;
} DSA_005013E0;

extern DSA_005013E0 *dsa_new(void);
extern s32 asn1_GetSequence(Asn1DecodeContext *, s64 *);
extern void *d2i_ASN1_INTEGER(Asn1String **, u8 **, s64);
extern void *BN_bin2bn(u8 *, s32, void *);
extern void ASN1_STRING_free(Asn1String *);
extern s32 asn1_Finish(Asn1DecodeContext *);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void dsa_free(DSA_005013E0 *);

/* OpenSSL's d2i_DSAparams */
/* d2i_DSAparams: Decodes DER DSA parameters: a SEQUENCE of the three INTEGERs p, q and g, into a DSA object.
 * Parameters: a is an optional in/out object, pp the in/out read pointer, length the bytes available.
 * Returns the DSA object, or 0 on error. */
DSA_005013E0 *d2i_DSAparams(DSA_005013E0 **a, u8 **pp, s64 length) {
    s32 i = 4;
    Asn1String *bs = 0;
    DSA_005013E0 *ret = 0;
    Asn1DecodeContext c;

    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if (a == 0 || *a == 0) {
        if ((ret = dsa_new()) == 0) {
            c.line = 0x25;
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? 0 : c.p + length;
    if (!asn1_GetSequence(&c, &length)) {
        c.line = 0x28;
        goto err;
    }
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == 0) {
        c.line = 0x29;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if ((ret->p = BN_bin2bn(bs->data, bs->length, ret->p)) == 0) goto err_bn;
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == 0) {
        c.line = 0x2B;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if ((ret->q = BN_bin2bn(bs->data, bs->length, ret->q)) == 0) goto err_bn;
    c.q = c.p;
    if (d2i_ASN1_INTEGER(&bs, &c.p, c.slen) == 0) {
        c.line = 0x2D;
        goto err;
    }
    c.slen -= (c.p - c.q);
    if ((ret->g = BN_bin2bn(bs->data, bs->length, ret->g)) == 0) goto err_bn;
    ASN1_STRING_free(bs);
    if (!asn1_Finish(&c)) {
        c.line = 0x32;
        goto err;
    }
    *pp = c.p;
    if (a != 0) *a = ret;
    return ret;
err_bn:
    i = 0x803;
err:
    ERR_put_error(0xD, 0x89, i, 0, 0);
    if (ret != 0 && (a == 0 || *a != ret)) dsa_free(ret);
    if (bs != 0) ASN1_STRING_free(bs);
    return 0;
}
/* localdecomp:end func_L39_005013E0 */

/* localdecomp:start func_L39_00501658 */
typedef struct EvpPkey {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} EvpPkey;

extern EvpPkey *evp_pkey_new(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 evp_pkey_type(s32);
extern s32 d2i_RSAPublicKey(s32, s32, s32);
extern s32 d2i_DSAPublicKey(s32, s32, s32);
extern void evp_pkey_free(EvpPkey *);

/* d2i_PublicKey: Decodes a DER public key of the given type into an EVP_PKEY: RSA (type 6) through d2i_RSAPublicKey, DSA (type 0x74) through d2i_DSAPublicKey; other types fail.
 * Parameters: arg0 the key type, arg1 an optional in/out key, arg2 the in/out read pointer, arg3 the bytes available.
 * Returns the key, or 0 on error (reasons 0x8F unknown type, 0x80D decode failed). */
EvpPkey *d2i_PublicKey(s32 type, EvpPkey **out_key, s32 pp, s32 length) {
    EvpPkey *pkey;
    s32 key_data;

    if (out_key != 0 && *out_key != 0) {
        pkey = *out_key;
    } else {
        pkey = evp_pkey_new();
        if (pkey == 0) {
            ERR_put_error(0xD, 0x9C, 0x806, 0, 0);
            return 0;
        }
    }
    pkey->f4 = type;
    pkey->f0 = evp_pkey_type(type);
    switch (pkey->f0) {
    case 6:
        key_data = d2i_RSAPublicKey(0, pp, length);
        pkey->fC = key_data;
        break;
    case 0x74:
        key_data = d2i_DSAPublicKey(0, pp, length);
        pkey->fC = key_data;
        break;
    default:
        ERR_put_error(0xD, 0x9C, 0x8F, 0, 0);
        goto fail;
    }
    if (key_data == 0) {
        ERR_put_error(0xD, 0x9C, 0x80D, 0, 0);
        goto fail;
    }
    if (out_key != 0) {
        *out_key = pkey;
    }
    return pkey;
fail:
    if (out_key == 0 || *out_key != pkey) {
        evp_pkey_free(pkey);
    }
    return 0;
}
/* localdecomp:end func_L39_00501658 */

/* localdecomp:start func_L39_005017A0 */
/* DSA with the public key too; the callees (declared by `d2i_DSAparams` in this file) take its DSA_005013E0, so casts at the calls */
typedef struct DsaKey {
    s32 pad0;
    s32 version;
    s32 write_params;
    void *p;
    void *q;
    void *g;
    void *pub_key;
} DsaKey;

/* d2i_DSAPublicKey: decodes a DER DSA public key into a DSA object. Input starting with an
   INTEGER tag holds only the public value; otherwise it is a SEQUENCE of the INTEGERs public
   value, p, q and g (with OpenSSL's own mix-up of p and the public value kept). Parameters:
   key_addr an optional in/out DSA object, read_ptr_addr the in/out read pointer, available the
   bytes left. Returns the DSA object, or 0 on error. */
s32 d2i_DSAPublicKey(s32 key_addr, s32 read_ptr_addr, s32 available) {
    DsaKey **key_ref = (DsaKey **)key_addr;
    s64 length = available;
    s32 reason = 0x82;
    Asn1String *integer;
    DsaKey *dsa = 0;
    Asn1DecodeContext asn1;

    asn1.error = 4;
    integer = 0;
    asn1.pp = (u8 **)read_ptr_addr;
    asn1.q = *(u8 **)read_ptr_addr;
    if (key_ref == 0 || *key_ref == 0) {
        if ((dsa = (DsaKey *)dsa_new()) == 0) {
            asn1.line = 0x24;
            goto err;
        }
    } else {
        dsa = *key_ref;
    }
    asn1.p = *(u8 **)read_ptr_addr;
    asn1.max = (length == 0) ? 0 : asn1.p + length;
    if (length != 0 && (*asn1.p & ~0x20) == 2) {
        asn1.slen = length;
        asn1.q = asn1.p;
        if (d2i_ASN1_INTEGER(&integer, &asn1.p, asn1.slen) == 0) {
            asn1.line = 0x2B;
            goto err;
        }
        asn1.slen -= (asn1.p - asn1.q);
        if ((dsa->pub_key = BN_bin2bn(integer->data, integer->length, dsa->pub_key)) == 0) goto err_bn;
        dsa->write_params = 0;
    } else {
        if (!asn1_GetSequence(&asn1, &length)) {
            asn1.line = 0x32;
            goto err;
        }
        asn1.q = asn1.p;
        if (d2i_ASN1_INTEGER(&integer, &asn1.p, asn1.slen) == 0) {
            asn1.line = 0x33;
            goto err;
        }
        asn1.slen -= (asn1.p - asn1.q);
        if ((dsa->pub_key = BN_bin2bn(integer->data, integer->length, dsa->p)) == 0) goto err_bn;
        asn1.q = asn1.p;
        if (d2i_ASN1_INTEGER(&integer, &asn1.p, asn1.slen) == 0) {
            asn1.line = 0x38;
            goto err;
        }
        asn1.slen -= (asn1.p - asn1.q);
        if ((dsa->p = BN_bin2bn(integer->data, integer->length, dsa->p)) == 0) goto err_bn;
        asn1.q = asn1.p;
        if (d2i_ASN1_INTEGER(&integer, &asn1.p, asn1.slen) == 0) {
            asn1.line = 0x3B;
            goto err;
        }
        asn1.slen -= (asn1.p - asn1.q);
        if ((dsa->q = BN_bin2bn(integer->data, integer->length, dsa->q)) == 0) goto err_bn;
        asn1.q = asn1.p;
        if (d2i_ASN1_INTEGER(&integer, &asn1.p, asn1.slen) == 0) {
            asn1.line = 0x3E;
            goto err;
        }
        asn1.slen -= (asn1.p - asn1.q);
        if ((dsa->g = BN_bin2bn(integer->data, integer->length, dsa->g)) == 0) goto err_bn;
        dsa->write_params = 1;
    }
    ASN1_STRING_free(integer);
    integer = 0;
    if (!asn1_Finish(&asn1)) {
        asn1.line = 0x46;
        goto err;
    }
    *(u8 **)read_ptr_addr = asn1.p;
    if (key_ref != 0) *key_ref = dsa;
    return (s32)dsa;
err_bn:
    reason = 0x803;
err:
    ERR_put_error(0xD, 0x8B, reason, 0, 0);
    if (dsa != 0 && (key_ref == 0 || *key_ref != dsa)) dsa_free((DSA_005013E0 *)dsa);
    if (integer != 0) ASN1_STRING_free(integer);
    return 0;
}
/* localdecomp:end func_L39_005017A0 */

/* localdecomp:start func_L39_00501B08 */
typedef struct DesSpTables {
    u8 pad[0x240];
    u64 sp[8][64];
} DesSpTables;

extern DesSpTables *crypto_get_globals(void);

/* des_encrypt: encrypts or decrypts one 64-bit DES block in place with the key schedule, using
   the eight SP tables; enc only chooses the order of the subkeys. Parameters: data the block, ks
   the key schedule, enc 1 to encrypt, 0 to decrypt. */
/* OpenSSL's DES_encrypt1 (DES_LONG is 64-bit here) */
/* des_encrypt: One DES block pass over a 64-bit block with the key schedule, in place. enc selects encryption or decryption (the subkey order). Uses the eight SP tables.
 * Parameters: data the block, ks the key schedule, enc 1 to encrypt, 0 to decrypt. */
void des_encrypt(u64 *data, u64 *ks, s32 enc) {
    u64 left, right, swap, even_word, odd_word;
    u64 *subkeys;
    s32 i;

    left = data[0];
    right = data[1];
    /* Initial permutation as five bit-group swaps; the mirror image at the end undoes it. */
    swap = ((right >> 4) ^ left) & 0x0F0F0F0F; left ^= swap; right ^= swap << 4;
    swap = ((left >> 16) ^ right) & 0x0000FFFF; right ^= swap; left ^= swap << 16;
    swap = ((right >> 2) ^ left) & 0x33333333; left ^= swap; right ^= swap << 2;
    swap = ((left >> 8) ^ right) & 0x00FF00FF; right ^= swap; left ^= swap << 8;
    swap = ((right >> 1) ^ left) & 0x55555555; left ^= swap; right ^= swap << 1;
    left = ((left >> 29) + (left << 3)) & 0xFFFFFFFF;
    right = ((right >> 29) + (right << 3)) & 0xFFFFFFFF;
    if (enc) {
        subkeys = ks;
        for (i = 0; i < 32; i += 8) {
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = left ^ subkeys[0];
        odd_word = left ^ subkeys[1];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        right ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = right ^ subkeys[2];
        odd_word = right ^ subkeys[3];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        left ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = left ^ subkeys[4];
        odd_word = left ^ subkeys[5];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        right ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = right ^ subkeys[6];
        odd_word = right ^ subkeys[7];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        left ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
            subkeys += 8;
        }
    } else {
        subkeys = ks + 30;
        for (i = 30; i > 0; i -= 8) {
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = left ^ subkeys[0];
        odd_word = left ^ subkeys[1];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        right ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = right ^ subkeys[-2];
        odd_word = right ^ subkeys[-1];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        left ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = left ^ subkeys[-4];
        odd_word = left ^ subkeys[-3];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        right ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
        {
        DesSpTables *sp = crypto_get_globals();
        even_word = right ^ subkeys[-6];
        odd_word = right ^ subkeys[-5];
        odd_word = (odd_word >> 4) + (odd_word << 28);
        left ^= sp->sp[0][(s32)((even_word >> 2) & 0x3F)] ^ sp->sp[2][(s32)((even_word >> 10) & 0x3F)] ^ sp->sp[4][(s32)((even_word >> 18) & 0x3F)] ^ sp->sp[6][(s32)((even_word >> 26) & 0x3F)]
            ^ sp->sp[1][(s32)((odd_word >> 2) & 0x3F)] ^ sp->sp[3][(s32)((odd_word >> 10) & 0x3F)] ^ sp->sp[5][(s32)((odd_word >> 18) & 0x3F)] ^ sp->sp[7][(s32)((odd_word >> 26) & 0x3F)];
        }
            subkeys -= 8;
        }
    }
    right = ((right >> 3) + (right << 29)) & 0xFFFFFFFF;
    left = ((left >> 3) + (left << 29)) & 0xFFFFFFFF;
    swap = ((left >> 1) ^ right) & 0x55555555; right ^= swap; left ^= swap << 1;
    swap = ((right >> 8) ^ left) & 0x00FF00FF; left ^= swap; right ^= swap << 8;
    swap = ((left >> 2) ^ right) & 0x33333333; right ^= swap; left ^= swap << 2;
    swap = ((right >> 16) ^ left) & 0x0000FFFF; left ^= swap; right ^= swap << 16;
    swap = ((left >> 4) ^ right) & 0x0F0F0F0F; right ^= swap; left ^= swap << 4;
    data[0] = right;
    data[1] = left;
}
/* localdecomp:end func_L39_00501B08 */

/* localdecomp:start func_L39_00502618 */
/* OpenSSL's DES_encrypt1 (DES_LONG is 64-bit here, SP tables via a global accessor) */
/* uses the file's S_00501B08 (same layout) and its `crypto_get_globals` declaration */
/* des_encrypt2: The variant of des_encrypt used inside triple DES: the same rounds without the initial and final permutations.
 * Parameters: data the block, ks the key schedule, enc 1 to encrypt, 0 to decrypt. */
void des_encrypt2(u64 *data, void *ks, s32 enc) {
    u64 left, right, even_word, odd_word;
    s32 i;
    u64 *subkeys = ks;

    right = data[0];
    left = data[1];
    right = ((right >> 29) + (right << 3)) & 0xffffffffL;
    left = ((left >> 29) + (left << 3)) & 0xffffffffL;
    if (enc) {
        for (i = 0; i < 32; i += 8) {
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = right ^ subkeys[i + 0];
                odd_word = right ^ subkeys[i + 0 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                left ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = left ^ subkeys[i + 2];
                odd_word = left ^ subkeys[i + 2 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                right ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = right ^ subkeys[i + 4];
                odd_word = right ^ subkeys[i + 4 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                left ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = left ^ subkeys[i + 6];
                odd_word = left ^ subkeys[i + 6 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                right ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
        }
    } else {
        for (i = 30; i > 0; i -= 8) {
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = right ^ subkeys[i - 0];
                odd_word = right ^ subkeys[i - 0 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                left ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = left ^ subkeys[i - 2];
                odd_word = left ^ subkeys[i - 2 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                right ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = right ^ subkeys[i - 4];
                odd_word = right ^ subkeys[i - 4 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                left ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
            {
                DesSpTables *tables = crypto_get_globals();
                even_word = left ^ subkeys[i - 6];
                odd_word = left ^ subkeys[i - 6 + 1];
                odd_word = (odd_word >> 4) + (odd_word << 28);
                right ^= tables->sp[0][(even_word >> 2) & 0x3f] ^ tables->sp[2][(even_word >> 10) & 0x3f] ^ tables->sp[4][(even_word >> 18) & 0x3f] ^ tables->sp[6][(even_word >> 26) & 0x3f]
                    ^ tables->sp[1][(odd_word >> 2) & 0x3f] ^ tables->sp[3][(odd_word >> 10) & 0x3f] ^ tables->sp[5][(odd_word >> 18) & 0x3f] ^ tables->sp[7][(odd_word >> 26) & 0x3f];
            }
        }
    }
    data[0] = ((left >> 3) + (left << 29)) & 0xffffffffL;
    data[1] = ((right >> 3) + (right << 29)) & 0xffffffffL;
}
/* localdecomp:end func_L39_00502618 */

/* localdecomp:start func_L39_00502FF8 */
extern void des_encrypt2(u64 *, void *, s32);

/* OpenSSL's DES_encrypt3 (DES_LONG is 64-bit here) */
/* des_encrypt3: Triple DES encryption of one block in place: encrypt with ks1, decrypt with ks2, encrypt with ks3 (EDE).
 * Parameters: data the block, ks1, ks2, ks3 the key schedules. */
void des_encrypt3(u64 *data, void *ks1, void *ks2, void *ks3) {
    u64 l, r, tt;

    l = data[0];
    r = data[1];
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    data[0] = l;
    data[1] = r;
    des_encrypt2(data, ks1, 1);
    des_encrypt2(data, ks2, 0);
    des_encrypt2(data, ks3, 1);
    l = data[0];
    r = data[1];
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    data[0] = l;
    data[1] = r;
}
/* localdecomp:end func_L39_00502FF8 */

/* localdecomp:start func_L39_005031A8 */
extern void des_encrypt2(u64 *, void *, s32);

/* OpenSSL's DES_decrypt3 (DES_LONG is 64-bit here) */
/* des_decrypt3: Triple DES decryption of one block in place: decrypt with ks3, encrypt with ks2, decrypt with ks1.
 * Parameters: data the block, ks1, ks2, ks3 the key schedules. */
void des_decrypt3(u64 *data, void *ks1, void *ks2, void *ks3) {
    u64 l, r, tt;

    l = data[0];
    r = data[1];
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    data[0] = l;
    data[1] = r;
    des_encrypt2(data, ks3, 0);
    des_encrypt2(data, ks2, 1);
    des_encrypt2(data, ks1, 0);
    l = data[0];
    r = data[1];
    tt = ((r >> 1) ^ l) & 0x55555555; l ^= tt; r ^= tt << 1;
    tt = ((l >> 8) ^ r) & 0x00FF00FF; r ^= tt; l ^= tt << 8;
    tt = ((r >> 2) ^ l) & 0x33333333; l ^= tt; r ^= tt << 2;
    tt = ((l >> 16) ^ r) & 0x0000FFFF; r ^= tt; l ^= tt << 16;
    tt = ((r >> 4) ^ l) & 0x0F0F0F0F; l ^= tt; r ^= tt << 4;
    data[0] = l;
    data[1] = r;
}
/* localdecomp:end func_L39_005031A8 */

/* localdecomp:start func_L39_00503360 */
/* Log: DES_ncbc_encrypt, from OpenSSL/libdes (DES_LONG is u64 here).
 * First draft (in/out as params): 119 diff. Local in/out copied from input/output
 * params (libdes style) -> 12 diff (only $t5/$t6 temp swap). Declaration order of the
 * locals (in,out first, then tin, xor, tout) -> MATCH. ee29 file: permuter unavailable. */
extern void des_encrypt(u64 *, u64 *, s32);

/* OpenSSL's DES_ncbc_encrypt (DES_LONG is 64-bit here) */
/* des_ncbc_encrypt: DES in CBC mode over a buffer, updating the initialisation vector. enc selects encryption or decryption; the last partial block is padded with the data already there.
 * Parameters: input and output the buffers, length the byte count, schedule the key schedule, ivec the 8-byte IV (updated), enc 1 to encrypt, 0 to decrypt. */
void des_ncbc_encrypt(u8 *input, u8 *output, long length, void *schedule, u8 *ivec, s32 enc) {
    u8 *in, *out;
    u64 tin0, tin1;
    u64 xor0, xor1;
    u64 tout0, tout1;
    long l = length;
    u64 tin[2];
    u8 *iv;

    in = input;
    out = output;
    iv = ivec;
    if (enc) {
        tout0 = *iv++;
        tout0 |= (u64)*iv++ << 8;
        tout0 |= (u64)*iv++ << 16;
        tout0 |= (u64)*iv++ << 24;
        tout1 = *iv++;
        tout1 |= (u64)*iv++ << 8;
        tout1 |= (u64)*iv++ << 16;
        tout1 |= (u64)*iv++ << 24;
        for (l -= 8; l >= 0; l -= 8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin0 ^= tout0;
            tin[0] = tin0;
            tin1 ^= tout1;
            tin[1] = tin1;
            des_encrypt(tin, schedule, 1);
            tout0 = tin[0];
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            tout1 = tin[1];
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
        }
        if (l != -8) {
            in += l + 8;
            tin0 = tin1 = 0;
            switch (l + 8) {
            case 8: tin1 = (u64)*(--in) << 24;
            case 7: tin1 |= (u64)*(--in) << 16;
            case 6: tin1 |= (u64)*(--in) << 8;
            case 5: tin1 |= (u64)*(--in);
            case 4: tin0 = (u64)*(--in) << 24;
            case 3: tin0 |= (u64)*(--in) << 16;
            case 2: tin0 |= (u64)*(--in) << 8;
            case 1: tin0 |= (u64)*(--in);
            }
            tin0 ^= tout0;
            tin[0] = tin0;
            tin1 ^= tout1;
            tin[1] = tin1;
            des_encrypt(tin, schedule, 1);
            tout0 = tin[0];
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            tout1 = tin[1];
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
        }
        iv = ivec;
        *iv++ = (u8)(tout0 & 0xff);
        *iv++ = (u8)((tout0 >> 8) & 0xff);
        *iv++ = (u8)((tout0 >> 16) & 0xff);
        *iv++ = (u8)((tout0 >> 24) & 0xff);
        *iv++ = (u8)(tout1 & 0xff);
        *iv++ = (u8)((tout1 >> 8) & 0xff);
        *iv++ = (u8)((tout1 >> 16) & 0xff);
        *iv++ = (u8)((tout1 >> 24) & 0xff);
    } else {
        xor0 = *iv++;
        xor0 |= (u64)*iv++ << 8;
        xor0 |= (u64)*iv++ << 16;
        xor0 |= (u64)*iv++ << 24;
        xor1 = *iv++;
        xor1 |= (u64)*iv++ << 8;
        xor1 |= (u64)*iv++ << 16;
        xor1 |= (u64)*iv++ << 24;
        for (l -= 8; l >= 0; l -= 8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin[0] = tin0;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin[1] = tin1;
            des_encrypt(tin, schedule, 0);
            tout0 = tin[0] ^ xor0;
            tout1 = tin[1] ^ xor1;
            *out++ = (u8)(tout0 & 0xff);
            *out++ = (u8)((tout0 >> 8) & 0xff);
            *out++ = (u8)((tout0 >> 16) & 0xff);
            *out++ = (u8)((tout0 >> 24) & 0xff);
            *out++ = (u8)(tout1 & 0xff);
            *out++ = (u8)((tout1 >> 8) & 0xff);
            *out++ = (u8)((tout1 >> 16) & 0xff);
            *out++ = (u8)((tout1 >> 24) & 0xff);
            xor0 = tin0;
            xor1 = tin1;
        }
        if (l != -8) {
            tin0 = *in++;
            tin0 |= (u64)*in++ << 8;
            tin0 |= (u64)*in++ << 16;
            tin0 |= (u64)*in++ << 24;
            tin[0] = tin0;
            tin1 = *in++;
            tin1 |= (u64)*in++ << 8;
            tin1 |= (u64)*in++ << 16;
            tin1 |= (u64)*in++ << 24;
            tin[1] = tin1;
            des_encrypt(tin, schedule, 0);
            tout0 = tin[0] ^ xor0;
            tout1 = tin[1] ^ xor1;
            out += l + 8;
            switch (l + 8) {
            case 8: *(--out) = (u8)((tout1 >> 24) & 0xff);
            case 7: *(--out) = (u8)((tout1 >> 16) & 0xff);
            case 6: *(--out) = (u8)((tout1 >> 8) & 0xff);
            case 5: *(--out) = (u8)(tout1 & 0xff);
            case 4: *(--out) = (u8)((tout0 >> 24) & 0xff);
            case 3: *(--out) = (u8)((tout0 >> 16) & 0xff);
            case 2: *(--out) = (u8)((tout0 >> 8) & 0xff);
            case 1: *(--out) = (u8)(tout0 & 0xff);
            }
            xor0 = tin0;
            xor1 = tin1;
        }
        iv = ivec;
        *iv++ = (u8)(xor0 & 0xff);
        *iv++ = (u8)((xor0 >> 8) & 0xff);
        *iv++ = (u8)((xor0 >> 16) & 0xff);
        *iv++ = (u8)((xor0 >> 24) & 0xff);
        *iv++ = (u8)(xor1 & 0xff);
        *iv++ = (u8)((xor1 >> 8) & 0xff);
        *iv++ = (u8)((xor1 >> 16) & 0xff);
        *iv++ = (u8)((xor1 >> 24) & 0xff);
    }
    tin0 = tin1 = tout0 = tout1 = xor0 = xor1 = 0;
    tin[0] = tin[1] = 0;
}
/* localdecomp:end func_L39_00503360 */

/* localdecomp:start func_L39_00503B20 */
extern void des_encrypt3(u64 *data, void *ks1, void *ks2, void *ks3);
extern void des_decrypt3(u64 *data, void *ks1, void *ks2, void *ks3);

/* OpenSSL's DES_ede3_cbc_encrypt (DES_LONG is 64-bit here) */
/* des_ede3_cbc_encrypt: Triple DES (EDE) in CBC mode over a buffer, updating the initialisation vector.
 * Parameters: input and output the buffers, length the byte count, ks1, ks2, ks3 the key schedules, ivec the 8-byte IV (updated), enc 1 to encrypt, 0 to decrypt. */
void des_ede3_cbc_encrypt(u8 *input, u8 *output, long length, void *ks1, void *ks2, void *ks3, u8 *ivec, s32 enc) {
    u64 tin0, tin1, tout0, tout1, xor0, xor1;
    u8 *in;
    u8 *out;
    u64 tin[2];
    u8 *iv;

    in = input;
    out = output;
    iv = ivec;

    if (enc) {
        tout0 = *(iv++);
        tout0 |= (u64)*(iv++) << 8;
        tout0 |= (u64)*(iv++) << 16;
        tout0 |= (u64)*(iv++) << 24;
        tout1 = *(iv++);
        tout1 |= (u64)*(iv++) << 8;
        tout1 |= (u64)*(iv++) << 16;
        tout1 |= (u64)*(iv++) << 24;
        for (length -= 8; length >= 0; length -= 8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            tin0 ^= tout0;
            tin1 ^= tout1;
            tin[0] = tin0;
            tin[1] = tin1;
            des_encrypt3(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
        }
        if (length != -8) {
            in += length + 8;
            tin0 = tin1 = 0;
            switch (length + 8) {
            case 8: tin1 = (u64)*(--in) << 24;
            case 7: tin1 |= (u64)*(--in) << 16;
            case 6: tin1 |= (u64)*(--in) << 8;
            case 5: tin1 |= *(--in);
            case 4: tin0 = (u64)*(--in) << 24;
            case 3: tin0 |= (u64)*(--in) << 16;
            case 2: tin0 |= (u64)*(--in) << 8;
            case 1: tin0 |= *(--in);
            }
            tin0 ^= tout0;
            tin1 ^= tout1;
            tin[0] = tin0;
            tin[1] = tin1;
            des_encrypt3(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
        }
        iv = ivec;
        *(iv++) = (u8)(tout0 & 0xff);
        *(iv++) = (u8)((tout0 >> 8) & 0xff);
        *(iv++) = (u8)((tout0 >> 16) & 0xff);
        *(iv++) = (u8)((tout0 >> 24) & 0xff);
        *(iv++) = (u8)(tout1 & 0xff);
        *(iv++) = (u8)((tout1 >> 8) & 0xff);
        *(iv++) = (u8)((tout1 >> 16) & 0xff);
        *(iv++) = (u8)((tout1 >> 24) & 0xff);
    } else {
        u64 t0, t1;

        xor0 = *(iv++);
        xor0 |= (u64)*(iv++) << 8;
        xor0 |= (u64)*(iv++) << 16;
        xor0 |= (u64)*(iv++) << 24;
        xor1 = *(iv++);
        xor1 |= (u64)*(iv++) << 8;
        xor1 |= (u64)*(iv++) << 16;
        xor1 |= (u64)*(iv++) << 24;
        for (length -= 8; length >= 0; length -= 8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            t0 = tin0;
            t1 = tin1;
            tin[0] = tin0;
            tin[1] = tin1;
            des_decrypt3(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            tout0 ^= xor0;
            tout1 ^= xor1;
            *(out++) = (u8)(tout0 & 0xff);
            *(out++) = (u8)((tout0 >> 8) & 0xff);
            *(out++) = (u8)((tout0 >> 16) & 0xff);
            *(out++) = (u8)((tout0 >> 24) & 0xff);
            *(out++) = (u8)(tout1 & 0xff);
            *(out++) = (u8)((tout1 >> 8) & 0xff);
            *(out++) = (u8)((tout1 >> 16) & 0xff);
            *(out++) = (u8)((tout1 >> 24) & 0xff);
            xor0 = t0;
            xor1 = t1;
        }
        if (length != -8) {
            tin0 = *(in++);
            tin0 |= (u64)*(in++) << 8;
            tin0 |= (u64)*(in++) << 16;
            tin0 |= (u64)*(in++) << 24;
            tin1 = *(in++);
            tin1 |= (u64)*(in++) << 8;
            tin1 |= (u64)*(in++) << 16;
            tin1 |= (u64)*(in++) << 24;
            t0 = tin0;
            t1 = tin1;
            tin[0] = tin0;
            tin[1] = tin1;
            des_decrypt3(tin, ks1, ks2, ks3);
            tout0 = tin[0];
            tout1 = tin[1];
            tout0 ^= xor0;
            tout1 ^= xor1;
            out += length + 8;
            switch (length + 8) {
            case 8: *(--out) = (u8)((tout1 >> 24) & 0xff);
            case 7: *(--out) = (u8)((tout1 >> 16) & 0xff);
            case 6: *(--out) = (u8)((tout1 >> 8) & 0xff);
            case 5: *(--out) = (u8)(tout1 & 0xff);
            case 4: *(--out) = (u8)((tout0 >> 24) & 0xff);
            case 3: *(--out) = (u8)((tout0 >> 16) & 0xff);
            case 2: *(--out) = (u8)((tout0 >> 8) & 0xff);
            case 1: *(--out) = (u8)(tout0 & 0xff);
            }
            xor0 = t0;
            xor1 = t1;
        }
        iv = ivec;
        *(iv++) = (u8)(xor0 & 0xff);
        *(iv++) = (u8)((xor0 >> 8) & 0xff);
        *(iv++) = (u8)((xor0 >> 16) & 0xff);
        *(iv++) = (u8)((xor0 >> 24) & 0xff);
        *(iv++) = (u8)(xor1 & 0xff);
        *(iv++) = (u8)((xor1 >> 8) & 0xff);
        *(iv++) = (u8)((xor1 >> 16) & 0xff);
        *(iv++) = (u8)((xor1 >> 24) & 0xff);
    }
    tin[0] = tin[1] = 0;
}
/* localdecomp:end func_L39_00503B20 */

/* localdecomp:start func_L39_005042F8 */
typedef struct S_005042F8 {
    s32 f0;
    s32 f4;
    s32 f8;
    void *fC;
    s32 f10;
    s32 f14;
} S_005042F8;

extern void *CRYPTO_malloc(s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void mp_memset(void *, s32, s32);
extern void *crypto_method_ctx_new(void);
extern s32 crypto_attrs_new(void);
extern s32 crypto_get_random_method(void);
extern s32 crypto_attrs_set(s32, s32, s32, s32, s32, s32, s32);
extern void crypto_method_ctx_free(void *);
extern void crypto_attrs_free(s32);
extern void CRYPTO_free(void *);

/* object_with_state_new: Allocates a 0x18-byte record for a non-null owner arg0 and fills it with two sub-objects, one from `crypto_method_ctx_new` and one from `crypto_attrs_new` (the latter configured with `crypto_attrs_set`). On any failure the parts made so far are freed.
 * Parameter arg0 the owner. Returns the record, or 0 on failure (reasons 0xE null argument, 0x21 out of memory). */
S_005042F8 *object_with_state_new(s32 owner) {
    S_005042F8 *result = 0;
    S_005042F8 *rec;

    if (owner == 0) {
        ERR_put_error(5, 0x69, 0xE, 0, 0);
        return 0;
    }
    rec = CRYPTO_malloc(0x18);
    if (rec == 0) {
        ERR_put_error(5, 0x69, 0x21, 0, 0);
        return 0;
    }
    mp_memset(rec, 0, 0x18);
    rec->f8 = owner;
    if ((rec->fC = crypto_method_ctx_new()) != 0) {
        if ((rec->f4 = crypto_attrs_new()) != 0) {
            rec->f10 = 1;
            crypto_attrs_set(rec->f4, 1, 2, 0, crypto_get_random_method(), 0, 0);
            result = rec;
            rec = 0;
        }
    }
    if (rec != 0) {
        if (rec->fC != 0) {
            crypto_method_ctx_free(rec->fC);
        }
        if (rec->f4 != 0) {
            crypto_attrs_free(rec->f4);
        }
        CRYPTO_free(rec);
    }
    return result;
}
/* localdecomp:end func_L39_005042F8 */
