#include "common.h"
#include "names/levels/level_39.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L39_004EA410 */
typedef struct RsaReleaseView {
    char _p0[0x4];
    void *attrs;
    char _p8[0x4];
    void *ctx;
    char references[0x8];
    void *extra;
} RsaReleaseView;
extern char rsa_free_reference_source[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void CRYPTO_free(void *);
extern void crypto_method_ctx_free(void *);
extern void crypto_attrs_free(void *);

/*
 * struct CheckpointLiveRecord a reference to rsa and release its method context, attributes and extra data on final
 * release.
 */
void rsa_free(RsaReleaseView *rsa) {
    if (rsa == 0) {
        return;
    }
    if (crypto_add_lock(rsa->references, -1, 9, rsa_free_reference_source, 0xDB) > 0) {
        return;
    }
    if (rsa->ctx != 0) {
        crypto_method_ctx_free(rsa->ctx);
    }
    if (rsa->attrs != 0) {
        crypto_attrs_free(rsa->attrs);
    }
    if (rsa->extra != 0) {
        CRYPTO_free(rsa->extra);
    }
    CRYPTO_free(rsa);
}
/* localdecomp:end func_L39_004EA410 */

/* localdecomp:start func_L39_004EA4A8 */
extern void *(*rsa_method_factory[])(void);
extern void *rsa_new_from_method(void *);

/* Return a new RSA wrapper using the registered method factory or null on failure. */
void *rsa_new(void) {
    return rsa_new_from_method(rsa_method_factory[0]());
}
/* localdecomp:end func_L39_004EA4A8 */

LINKER_REMNANT("asm/levels", func_L39_004EA4D8);

/* localdecomp:start func_L39_004EA4E0 */
typedef struct {
    char _p0[0xC];
    s32 data;
    s32 length;
} RsaParamRecord;
typedef struct {
    char _p0[4];
    void *attrs;
} RsaKey;
extern s32 crypto_attrs_find(void *container, u32 category, u32 key, s32 *cursor, RsaParamRecord **output, u32 flags);

/*
 * Read parameter id from rsa. Fill optional data and length outputs or clear them if absent.
 * Return zero in either case.
 */
s32 rsa_get_param(RsaKey *rsa, u32 id, s32 *data, s32 *length) {
    RsaParamRecord *record;

    crypto_attrs_find(rsa->attrs, 0x10, id, 0, &record, 0);
    if (record != 0) {
        if (data != 0) {
            *data = record->data;
        }
        if (length != 0) {
            *length = record->length;
        }
        return 0;
    }
    if (data != 0) {
        *data = 0;
    }
    if (length != 0) {
        *length = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004EA4E0 */
