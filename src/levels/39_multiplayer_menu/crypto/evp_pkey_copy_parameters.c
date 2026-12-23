#include "common.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_004E0F28 */
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 EVP_PKEY_missing_parameters(s32 *);
extern s32 BN_dup(s32);
extern void BN_free(s32);

typedef struct EvpPkeyCopyParametersView_004E0F28 {
    s32 type;
    s32 _p4[2];
    s32 *dsa;
} EvpPkeyCopyParametersView_004E0F28;

/* evp_pkey_copy_parameters: Check matching types and copy the DSA parameters from src to dst if
 * needed. Return 1 on success or zero on error. */
s32 evp_pkey_copy_parameters(EvpPkeyCopyParametersView_004E0F28 *dst, EvpPkeyCopyParametersView_004E0F28 *src) {
    s32 copy;

    if (dst->type != src->type) {
        ERR_put_error(6, 0x68, 0x66, 0, 0);
        goto err;
    }
    if (EVP_PKEY_missing_parameters((s32 *)src) != 0) {
        ERR_put_error(6, 0x68, 0x73, 0, 0);
        goto err;
    }
    /* DSA slots 3 through 5 hold p, q and g. */
    if (dst->type == 0x74) {
        copy = BN_dup(src->dsa[3]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[3] != 0) {
            BN_free(dst->dsa[3]);
        }
        dst->dsa[3] = copy;
        copy = BN_dup(src->dsa[4]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[4] != 0) {
            BN_free(dst->dsa[4]);
        }
        dst->dsa[4] = copy;
        copy = BN_dup(src->dsa[5]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[5] != 0) {
            BN_free(dst->dsa[5]);
        }
        dst->dsa[5] = copy;
    }
    return 1;
err:
    return 0;
}
/* localdecomp:end func_L39_004E0F28 */

/* localdecomp:start func_L39_004E1060 */
/* OpenSSL 0.9.6 EVP_PKEY_missing_parameters (p_lib.c) */
typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    void *p;
    void *q;
    void *g;
} DsaParameterSet;

typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    union {
        char *ptr;
        DsaParameterSet *dsa;
    } pkey;
} PKEY_004E1060;

/* EVP_PKEY_missing_parameters: Return 1 if a DSA key lacks p, q or g and zero otherwise. */
s32 EVP_PKEY_missing_parameters(s32 *key) {
    PKEY_004E1060 *pkey = (PKEY_004E1060 *)key;

    if (pkey->type == 0x74) {
        DsaParameterSet *dsa;

        dsa = pkey->pkey.dsa;
        if ((dsa->p == 0) || (dsa->q == 0) || (dsa->g == 0)) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_004E1060 */

LINKER_REMNANT("asm/levels", func_L39_004E10A8);

/* localdecomp:start func_L39_004E10B0 */
extern void *CRYPTO_malloc(s32);

typedef struct EvpPkeyRecord {
    s32 type;
    s32 original_type;
    s32 references;
    s32 data;
    s32 save_parameters;
    s32 attributes;
} EvpPkeyRecord;

/* evp_pkey_new: Return a new empty key wrapper with one reference or null on allocation failure. */
EvpPkeyRecord *evp_pkey_new(void) {
    EvpPkeyRecord *key = CRYPTO_malloc(sizeof(EvpPkeyRecord));

    if (key == 0) {
        ERR_put_error(6, 0x6B, 0x21, 0, 0);
        return 0;
    }
    key->type = 0;
    key->references = 1;
    key->data = 0;
    key->save_parameters = 1;
    key->attributes = 0;
    return key;
}
/* localdecomp:end func_L39_004E10B0 */

/* localdecomp:start func_L39_004E1110 */
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern char evp_key_reference_source[];
/* evp_pkey_up_ref: Add a reference to key under the key reference lock. */
void evp_pkey_up_ref(s32 *key) {
    crypto_add_lock(key + 2, 1, 10, evp_key_reference_source, 0xAE);
}
/* localdecomp:end func_L39_004E1110 */

LINKER_REMNANT("asm/levels", func_L39_004E1130);

/* localdecomp:start func_L39_004E1138 */
extern s32 evp_pkey_type(s32);

/* evp_pkey_base_id: Return the base algorithm ID corresponding to the stored type of key. */
s32 evp_pkey_base_id(s32 *key) {
    return evp_pkey_type(*key);
}
/* localdecomp:end func_L39_004E1138 */

LINKER_REMNANT("asm/levels", func_L39_004E1158);
