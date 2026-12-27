#include "common.h"
#include "names/levels/level_39.h"
#include "structs/globals_enemies.h"

/* localdecomp:start func_L39_004DD250 */
typedef struct DhReleaseView {
    char _p0[0x4];
    void *params;
    char _p8[0x4];
    void *ctx;
    char references[1];
} DhReleaseView;
extern char dh_reference_source[];
extern s32 crypto_add_lock(void *, s32, s32, char *, s32);
extern void CRYPTO_free(void *);
extern void crypto_method_ctx_free(void *);
extern void crypto_attrs_free(void *);

/*
 * struct CheckpointLiveRecord one DH reference and release the context, parameter store and object on the last reference.
 */
void dh_free(DhReleaseView *dh) {
    if (dh == 0) {
        return;
    }
    if (crypto_add_lock(dh->references, -1, 0x17, dh_reference_source, 0x70) > 0) {
        return;
    }
    if (dh->ctx != 0) {
        crypto_method_ctx_free(dh->ctx);
    }
    if (dh->params != 0) {
        crypto_attrs_free(dh->params);
    }
    CRYPTO_free(dh);
}
/* localdecomp:end func_L39_004DD250 */

/* localdecomp:start func_L39_004DD2D8 */
typedef struct DhModulusRecord {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
} DhModulusRecord;
typedef struct DhKey_004DD2D8 {
    s32 reserved;
    void *store;
} DhKey_004DD2D8;
extern s32 crypto_attrs_find(void *container, u32 category, u32 key, s32 *cursor, DhModulusRecord **output, u32 flags);

/* Return the byte width of the DH modulus excluding a leading sign byte, or zero if unavailable. */
u32 dh_size(DhKey_004DD2D8 *dh) {
    DhModulusRecord *modulus;
    s32 length = 0;

    if (crypto_attrs_find(dh->store, 0x12, 1, 0, &modulus, 0) == 0) {
        length = modulus->len;
        if (length > 0 && modulus->data[0] == 0) {
            length--;
        }
    }
    return length;
}
/* localdecomp:end func_L39_004DD2D8 */
