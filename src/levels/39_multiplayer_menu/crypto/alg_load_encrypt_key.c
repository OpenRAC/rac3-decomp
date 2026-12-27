#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005076E0.c, which this file was cut from */
extern u8 alg_default_methods[];

/* localdecomp:start func_L39_005076F8 */
s32 crypto_ctx_check_method(void *, void *, s32, s32);
s32 alg_register_matching_item(void *, s32, s32, s32, s32);
typedef struct AlgEncryptKeyParams {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} AlgEncryptKeyParams;
typedef struct AlgEncryptLoaderVTable {
    /* 0x00 */ u8 pad[0x8];
    /* 0x08 */ s32 (*fn)(void *, s32, s32, s32);
} AlgEncryptLoaderVTable;
typedef struct AlgEncryptLoader {
    /* 0x00 */ u8 pad[0x8];
    /* 0x08 */ AlgEncryptKeyParams *params;
    /* 0x0C */ AlgEncryptLoaderVTable *vt;
} AlgEncryptLoader;
typedef struct AlgEncryptRecord {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ AlgEncryptLoader *unk_28;
    /* 0x2C */ s32 flags;
} AlgEncryptRecord;

/*
 * Loads an algorithm and its parameters through the method of the record's +0x28 object, then sets
 * up the key for encryption from the parameter block that call leaves
 * (`alg_register_matching_item` with direction 1), and marks the record as loaded (flag 1).
 * Returns 0 or an error code. Parameters: rec the record, arg1, arg2, arg3 passed on.
 */
s32 alg_load_encrypt_key(AlgEncryptRecord *rec, s32 arg1, s32 items, s32 arg3) {
    s32 status;
    AlgEncryptKeyParams *params;

    status = crypto_ctx_check_method(rec, alg_default_methods, items, arg3);
    if (status != 0) {
        return status;
    }
    rec->unk_28->params = 0;
    status = rec->unk_28->vt->fn(rec->unk_28, arg1, items, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->unk_28->params;
    if (params != 0) {
        status = alg_register_matching_item(rec, params->unk_04, 1, params->unk_00, items);
        if (status != 0) {
            return status;
        }
    }
    rec->flags |= 1;
    return 0;
}
/* localdecomp:end func_L39_005076F8 */

/* localdecomp:start func_L39_005077B8 */
s32 crypto_ctx_check_method(void *, void *, s32, s32);
s32 alg_register_matching_item(void *, s32, s32, s32, s32);
typedef struct AlgDecryptLoaderVTable {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ s32 (*fn)(void *, s32, s32, s32);
} AlgDecryptLoaderVTable;
typedef struct AlgDecryptLoader {
    /* 0x00 */ u8 pad[0x8];
    /* 0x08 */ AlgEncryptKeyParams *params;
    /* 0x0C */ AlgDecryptLoaderVTable *vt;
} AlgDecryptLoader;
typedef struct AlgDecryptRecord {
    /* 0x00 */ u8 pad[0x28];
    /* 0x28 */ AlgDecryptLoader *unk_28;
    /* 0x2C */ s32 flags;
} AlgDecryptRecord;

/*
 * The same as alg_load_encrypt_key with the method at another offset (+0xC of the method table)
 * and direction 0 (decryption). Parameters: rec the record, arg1, arg2, arg3 passed on.
 */
s32 alg_load_decrypt_key(AlgDecryptRecord *rec, s32 arg1, s32 items, s32 arg3) {
    s32 status;
    AlgEncryptKeyParams *params;

    status = crypto_ctx_check_method(rec, alg_default_methods, items, arg3);
    if (status != 0) {
        return status;
    }
    rec->unk_28->params = 0;
    status = rec->unk_28->vt->fn(rec->unk_28, arg1, items, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->unk_28->params;
    if (params != 0) {
        status = alg_register_matching_item(rec, params->unk_04, 0, params->unk_00, items);
        if (status != 0) {
            return status;
        }
    }
    rec->flags |= 1;
    return 0;
}
/* localdecomp:end func_L39_005077B8 */
