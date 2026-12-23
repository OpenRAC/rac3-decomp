#include "common.h"

/* localdecomp:start func_L39_004E1320 */
typedef struct DigestMethod_004E1320 {
    s32 type;
    s32 _p4[5];
    s32 (*sign)(s32, u8 *, s32, s32, s32 *, s32);
    s32 _p1C;
    s32 key_types[4];
} DigestMethod_004E1320;

typedef struct SigningKey_004E1320 {
    s32 type;
    s32 _p4[2];
    s32 data;
} SigningKey_004E1320;

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void *func_L39_004DE940(void);
extern void func_L39_00505120(void *, DigestMethod_004E1320 **);
extern void func_L39_004DD7A8(void *, u8 *, s32 *);
extern void func_L39_004DE9B8(void *);

/* EVP_SignFinal: Finalize a copy of digest and sign with a supported key. Write signature and
 * sig_len and return the method result or zero on failure. */
s32 func_L39_004E1320(DigestMethod_004E1320 **digest, s32 signature, s32 *sig_len, SigningKey_004E1320 *key) {
    u8 hash[32];
    s32 hash_len;
    void *copy;
    DigestMethod_004E1320 *method;
    s32 supported;
    s32 i;

    supported = 0;
    *sig_len = 0;
    copy = func_L39_004DE940();
    if (copy == 0) {
        return 0;
    }
    func_L39_00505120(copy, digest);
    func_L39_004DD7A8(copy, hash, &hash_len);
    method = *digest;
    for (i = 0; i < 4 && method->key_types[i] != 0; i++) {
        if (key->type == method->key_types[i]) {
            supported = 1;
            break;
        }
    }
    if (!supported) {
        func_L39_004BC6C8(6, 0x7A, 0x7A, 0, 0);
    } else if (method->sign == 0) {
        func_L39_004BC6C8(6, 0x7A, 0x76, 0, 0);
    } else {
        func_L39_004DE9B8(copy);
        return (*digest)->sign((*digest)->type, hash, hash_len, signature, sig_len, key->data);
    }
    if (copy != 0) {
        func_L39_004DE9B8(copy);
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

/* OpenSSL's EVP_VerifyFinal; the counterpart of func_L39_004E1320 (EVP_SignFinal) */
/* EVP_VerifyFinal: Finalize a copy of digest and verify sig of siglen bytes with pkey. Return
 * the method result or -1 on setup failure. */
s32 func_L39_004E1478(DigestMethod_004E1478 **digest, u8 *sig, s32 siglen, SigningKey_004E1320 *pkey) {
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
        func_L39_004BC6C8(6, 0x7B, 0x7A, 0, 0);
        goto err;
    }
    copy = func_L39_004DE940();
    if (copy == 0) {
        return -1;
    }
    if (!((s32 (*)(void *, DigestMethod_004E1320 **))func_L39_00505120)(copy, (DigestMethod_004E1320 **)digest)) {
        goto err;
    }
    func_L39_004DD7A8(copy, hash, &hash_len);
    if ((*digest)->verify == 0) {
        func_L39_004BC6C8(6, 0x7B, 0x77, 0, 0);
        goto err;
    }
    func_L39_004DE9B8(copy);
    return (*digest)->verify((*digest)->type, hash, hash_len, sig, siglen, pkey->data);
err:
    if (copy != 0) {
        func_L39_004DE9B8(copy);
    }
    return -1;
}
/* localdecomp:end func_L39_004E1478 */
