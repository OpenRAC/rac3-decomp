#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E1320 */
typedef struct EvpDigest {
    s32 type;
    s32 _p4[5];
    s32 (*sign)(s32, u8 *, s32, s32, s32 *, s32);
    s32 _p1C;
    s32 key_types[4];
} EvpDigest;

typedef struct EvpPkey {
    s32 type;
    s32 _p4[2];
    s32 data;
} EvpPkey;

extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void *evp_md_ctx_new(void);
extern void EVP_MD_CTX_copy(void *, EvpDigest **);
extern void evp_digest_final(void *, u8 *, s32 *);
extern void evp_md_ctx_free(void *);

/* EVP_SignFinal: Finalize a copy of digest and sign with a supported key. Write signature and
 * sig_len and return the method result or zero on failure. */
s32 EVP_SignFinal(EvpDigest **digest, s32 signature, s32 *sig_len, EvpPkey *key) {
    u8 hash[32];
    s32 hash_len;
    void *copy;
    EvpDigest *method;
    s32 supported;
    s32 i;

    supported = 0;
    *sig_len = 0;
    copy = evp_md_ctx_new();
    if (copy == 0) {
        return 0;
    }
    EVP_MD_CTX_copy(copy, digest);
    evp_digest_final(copy, hash, &hash_len);
    method = *digest;
    for (i = 0; i < 4 && method->key_types[i] != 0; i++) {
        if (key->type == method->key_types[i]) {
            supported = 1;
            break;
        }
    }
    if (!supported) {
        ERR_put_error(6, 0x7A, 0x7A, 0, 0);
    } else if (method->sign == 0) {
        ERR_put_error(6, 0x7A, 0x76, 0, 0);
    } else {
        evp_md_ctx_free(copy);
        return (*digest)->sign((*digest)->type, hash, hash_len, signature, sig_len, key->data);
    }
    if (copy != 0) {
        evp_md_ctx_free(copy);
    }
    return 0;
}
/* localdecomp:end func_L39_004E1320 */

/* localdecomp:start func_L39_004E1478 */
typedef struct DigestMethod_004E1478 {
    s32 type;
    s32 _p4[6];
    s32 (*verify)(s32, u8 *, s32, u8 *, s32, s32);
    s32 key_types[4];
} DigestMethod_004E1478;

/* OpenSSL's EVP_VerifyFinal; the counterpart of `EVP_SignFinal` (EVP_SignFinal) */
/* EVP_VerifyFinal: Finalize a copy of digest and verify sig of siglen bytes with pkey. Return
 * the method result or -1 on setup failure. */
s32 EVP_VerifyFinal(DigestMethod_004E1478 **digest, u8 *sig, s32 siglen, EvpPkey *pkey) {
    u8 hash[32];
    s32 hash_len;
    void *copy;
    s32 supported;
    s32 i;

    supported = 0;
    copy = 0;
    for (i = 0; i < 4 && (*digest)->key_types[i] != 0; i++) {
        if (pkey->type == (*digest)->key_types[i]) {
            supported = 1;
            break;
        }
    }
    if (!supported) {
        ERR_put_error(6, 0x7B, 0x7A, 0, 0);
        goto err;
    }
    copy = evp_md_ctx_new();
    if (copy == 0) {
        return -1;
    }
    if (!((s32 (*)(void *, EvpDigest **))EVP_MD_CTX_copy)(copy, (EvpDigest **)digest)) {
        goto err;
    }
    evp_digest_final(copy, hash, &hash_len);
    if ((*digest)->verify == 0) {
        ERR_put_error(6, 0x7B, 0x77, 0, 0);
        goto err;
    }
    evp_md_ctx_free(copy);
    return (*digest)->verify((*digest)->type, hash, hash_len, sig, siglen, pkey->data);
err:
    if (copy != 0) {
        evp_md_ctx_free(copy);
    }
    return -1;
}
/* localdecomp:end func_L39_004E1478 */
