#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_005076E0.c, which this file was cut from */
extern u8 alg_default_methods[];

/* localdecomp:start func_L39_005076F8 */
s32 crypto_ctx_check_method(void *, void *, s32, s32);
s32 alg_register_matching_item(void *, s32, s32, s32, s32);
typedef struct AlgEncryptKeyParams { s32 f0; s32 f4; } AlgEncryptKeyParams;
typedef struct AlgEncryptLoaderVTable { u8 pad[0x8]; s32 (*fn)(void *, s32, s32, s32); } AlgEncryptLoaderVTable;
typedef struct AlgEncryptLoader { u8 pad[0x8]; AlgEncryptKeyParams *params; AlgEncryptLoaderVTable *vt; } AlgEncryptLoader;
typedef struct AlgEncryptRecord { u8 pad[0x28]; AlgEncryptLoader *f28; s32 flags; } AlgEncryptRecord;

/* alg_load_encrypt_key: loads an algorithm and its parameters through the method of the record's
   +0x28 object, then sets up the key for encryption from the parameter block that call leaves
   (`alg_register_matching_item` with direction 1), and marks the record as loaded (flag 1 at +0x2C).
   Returns 0 or an error code. Parameters: rec the record, arg1, arg2, arg3 passed on. */
s32 alg_load_encrypt_key(AlgEncryptRecord *rec, s32 arg1, s32 arg2, s32 arg3) {
    s32 status;
    AlgEncryptKeyParams *params;

    status = crypto_ctx_check_method(rec, alg_default_methods, arg2, arg3);
    if (status != 0) {
        return status;
    }
    rec->f28->params = 0;
    status = rec->f28->vt->fn(rec->f28, arg1, arg2, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->f28->params;
    if (params != 0) {
        status = alg_register_matching_item(rec, params->f4, 1, params->f0, arg2);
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
typedef struct AlgDecryptKeyParams { s32 f0; s32 f4; } AlgDecryptKeyParams;
typedef struct AlgDecryptLoaderVTable { u8 pad[0xC]; s32 (*fn)(void *, s32, s32, s32); } AlgDecryptLoaderVTable;
typedef struct AlgDecryptLoader { u8 pad[0x8]; AlgDecryptKeyParams *params; AlgDecryptLoaderVTable *vt; } AlgDecryptLoader;
typedef struct AlgDecryptRecord { u8 pad[0x28]; AlgDecryptLoader *f28; s32 flags; } AlgDecryptRecord;

/* alg_load_decrypt_key: the same as alg_load_encrypt_key with the method at another offset (+0xC
   of the method table) and direction 0 (decryption). Parameters: rec the record, arg1, arg2,
   arg3 passed on. */
s32 alg_load_decrypt_key(AlgDecryptRecord *rec, s32 arg1, s32 arg2, s32 arg3) {
    s32 status;
    AlgDecryptKeyParams *params;

    status = crypto_ctx_check_method(rec, alg_default_methods, arg2, arg3);
    if (status != 0) {
        return status;
    }
    rec->f28->params = 0;
    status = rec->f28->vt->fn(rec->f28, arg1, arg2, arg3);
    if (status != 0) {
        return status;
    }
    params = rec->f28->params;
    if (params != 0) {
        status = alg_register_matching_item(rec, params->f4, 0, params->f0, arg2);
        if (status != 0) {
            return status;
        }
    }
    rec->flags |= 1;
    return 0;
}
/* localdecomp:end func_L39_005077B8 */
