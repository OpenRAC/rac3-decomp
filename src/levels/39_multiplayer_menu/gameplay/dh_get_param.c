#include "common.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_004DD378 */
typedef struct DhParameterRecord {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
    s32 flags;
    s32 unk_18;
    s32 unk_1C;
} DhParameterRecord;
typedef struct DhParamCache {
    s32 reserved;
    void *store;
    s32 method;
    void *src;
} DhParamCache;
extern s32 crypto_attrs_find(void *container, u32 category, u32 key, s32 *cursor, DhParameterRecord **output, u32 flags);
extern void crypto_attr_init(DhParameterRecord *);
extern s32 crypto_method_get_param(void *, DhParameterRecord *, s32, s32);
extern void crypto_attr_free(DhParameterRecord *);
extern s32 crypto_attrs_set(void *, s32, s32, s32, u8 *, s32, s32);

/*
 * Look up key in the DH store, caching it from the source if needed. Set optional data and len
 * outputs and return zero on success or 1 on failure.
 */
s32 dh_get_param(struct DhRecord *dh, s32 key, u8 **data, s32 *len) {
    DhParamCache *owner = dh;
    DhParameterRecord *found = 0;
    DhParameterRecord record;
    s32 first = 1;

retry:
    if (crypto_attrs_find(owner->store, 0x12, key, 0, &found, 0) == 0) {
        if (data != 0) {
            *data = found->data;
        }
        if (len != 0) {
            *len = found->len;
        }
        return 0;
    }
    if (owner->src == 0 || !first) {
        goto fail;
    }
    first = 0;
    crypto_attr_init(&record);
    if (crypto_method_get_param(owner->src, &record, key, 0) != 0) {
        goto fail;
    }
    if (record.len == 0) {
        crypto_attr_free(&record);
        goto fail;
    }
    if (crypto_attrs_set(owner->store, 0x12, key, 2, record.data, record.len, 0x12) != 0) {
        crypto_attr_free(&record);
        goto fail;
    }
    crypto_attr_free(&record);
    goto retry;
fail:
    if (data != 0) {
        *data = 0;
    }
    if (len != 0) {
        *len = 0;
    }
    return 1;
}
/* localdecomp:end func_L39_004DD378 */

/* localdecomp:start func_L39_004DD4C0 */
typedef struct DhKeyState {
    s32 unk_00;
    s32 params;
    void *method;
    void *ctx;
    s32 references;
    s32 flags;
} DhKeyState;
extern s32 crypto_method_init(void *, void *, s32, s32, s32);
extern s32 crypto_method_generate_key(void *, s32);

/* Initialize the DH method on first use and return 1 if key generation succeeds. */
s32 dh_generate_key(struct DhRecord *dh) {
    DhKeyState *state = dh;

    /* Bit 8 records that the method has already been bound. */
    if (!(state->flags & 0x100)) {
        state->flags |= 0x100;
        crypto_method_init(state->ctx, state->method, state->params, 0, 0);
    }
    return crypto_method_generate_key(state->ctx, 0) == 0;
}
/* localdecomp:end func_L39_004DD4C0 */
