#include "common.h"

/* localdecomp:start func_L39_004E0F28 */
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern s32 func_L39_004E1060(s32 *);
extern s32 func_L39_004FC580(s32);
extern void func_L39_004FC228(s32);

typedef struct EvpPkeyCopyParametersView_004E0F28 {
    s32 type;
    s32 _p4[2];
    s32 *dsa;
} EvpPkeyCopyParametersView_004E0F28;

/* evp_pkey_copy_parameters: Check matching types and copy the DSA parameters from src to dst if
 * needed. Return 1 on success or zero on error. */
s32 func_L39_004E0F28(EvpPkeyCopyParametersView_004E0F28 *dst, EvpPkeyCopyParametersView_004E0F28 *src) {
    s32 copy;

    if (dst->type != src->type) {
        func_L39_004BC6C8(6, 0x68, 0x66, 0, 0);
        goto err;
    }
    if (func_L39_004E1060((s32 *)src) != 0) {
        func_L39_004BC6C8(6, 0x68, 0x73, 0, 0);
        goto err;
    }
    /* DSA slots 3 through 5 hold p, q and g. */
    if (dst->type == 0x74) {
        copy = func_L39_004FC580(src->dsa[3]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[3] != 0) {
            func_L39_004FC228(dst->dsa[3]);
        }
        dst->dsa[3] = copy;
        copy = func_L39_004FC580(src->dsa[4]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[4] != 0) {
            func_L39_004FC228(dst->dsa[4]);
        }
        dst->dsa[4] = copy;
        copy = func_L39_004FC580(src->dsa[5]);
        if (copy == 0) {
            goto err;
        }
        if (dst->dsa[5] != 0) {
            func_L39_004FC228(dst->dsa[5]);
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
} DSA_004E1060;

typedef struct {
    s32 type;
    s32 save_type;
    s32 references;
    union {
        char *ptr;
        DSA_004E1060 *dsa;
    } pkey;
} PKEY_004E1060;

/* EVP_PKEY_missing_parameters: Return 1 if a DSA key lacks p, q or g and zero otherwise. */
s32 func_L39_004E1060(s32 *key) {
    PKEY_004E1060 *pkey = (PKEY_004E1060 *)key;

    if (pkey->type == 0x74) {
        DSA_004E1060 *dsa;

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
extern void *func_L39_004BEED8(s32);

typedef struct EvpPkeyNewView_004E10B0 {
    s32 type;
    s32 original_type;
    s32 references;
    s32 data;
    s32 save_parameters;
    s32 attributes;
} EvpPkeyNewView_004E10B0;

/* evp_pkey_new: Return a new empty key wrapper with one reference or null on allocation failure. */
EvpPkeyNewView_004E10B0 *func_L39_004E10B0(void) {
    EvpPkeyNewView_004E10B0 *key = func_L39_004BEED8(sizeof(EvpPkeyNewView_004E10B0));

    if (key == 0) {
        func_L39_004BC6C8(6, 0x6B, 0x21, 0, 0);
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
extern s32 func_L39_004BECF0(void *, s32, s32, char *, s32);
extern char D_L39_00477278[];
/* evp_pkey_up_ref: Add a reference to key under the key reference lock. */
void func_L39_004E1110(s32 *key) {
    func_L39_004BECF0(key + 2, 1, 10, D_L39_00477278, 0xAE);
}
/* localdecomp:end func_L39_004E1110 */

LINKER_REMNANT("asm/levels", func_L39_004E1130);

/* localdecomp:start func_L39_004E1138 */
extern s32 func_L39_004E1160(s32);

/* evp_pkey_base_id: Return the base algorithm ID corresponding to the stored type of key. */
s32 func_L39_004E1138(s32 *key) {
    return func_L39_004E1160(*key);
}
/* localdecomp:end func_L39_004E1138 */

LINKER_REMNANT("asm/levels", func_L39_004E1158);
