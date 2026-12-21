#include "common.h"

/* localdecomp:start func_L39_004DD378 */
typedef struct DhParameter_004DD378 {
    s32 group;
    s32 id;
    s32 kind;
    u8 *data;
    s32 len;
    s32 flags;
    s32 f18;
    s32 f1C;
} DhParameter_004DD378;
typedef struct DhKey_004DD378 {
    s32 reserved;
    void *store;
    s32 method;
    void *src;
} DhKey_004DD378;
extern s32 func_L39_004E4AE8(void *container, u32 category, u32 key, s32 *cursor, DhParameter_004DD378 **output, u32 flags);
extern void func_L39_004E4568(DhParameter_004DD378 *);
extern s32 func_L39_004E3000(void *, DhParameter_004DD378 *, s32, s32);
extern void func_L39_004E4748(DhParameter_004DD378 *);
extern s32 func_L39_004E48A8(void *, s32, s32, s32, u8 *, s32, s32);

/* dh_get_param: Look up key in the DH store, caching it from the source if needed. Set optional
 * data and len outputs and return zero on success or 1 on failure. */
s32 func_L39_004DD378(void *dh, s32 key, u8 **data, s32 *len) {
    DhKey_004DD378 *owner = dh;
    DhParameter_004DD378 *found = 0;
    DhParameter_004DD378 record;
    s32 first = 1;

retry:
    if (func_L39_004E4AE8(owner->store, 0x12, key, 0, &found, 0) == 0) {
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
    func_L39_004E4568(&record);
    if (func_L39_004E3000(owner->src, &record, key, 0) != 0) {
        goto fail;
    }
    if (record.len == 0) {
        func_L39_004E4748(&record);
        goto fail;
    }
    if (func_L39_004E48A8(owner->store, 0x12, key, 2, record.data, record.len, 0x12) != 0) {
        func_L39_004E4748(&record);
        goto fail;
    }
    func_L39_004E4748(&record);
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
typedef struct DhGenerateKeyView_004DD4C0 {
    s32 f0;
    s32 params;
    void *method;
    void *ctx;
    s32 references;
    s32 flags;
} DhGenerateKeyView_004DD4C0;
extern s32 func_L39_004E2DD0(void *, void *, s32, s32, s32);
extern s32 func_L39_004E2F40(void *, s32);

/* dh_generate_key: Initialize the DH method on first use and return 1 if key generation
 * succeeds. */
s32 func_L39_004DD4C0(void *dh) {
    DhGenerateKeyView_004DD4C0 *state = dh;

    /* Bit 8 records that the method has already been bound. */
    if (!(state->flags & 0x100)) {
        state->flags |= 0x100;
        func_L39_004E2DD0(state->ctx, state->method, state->params, 0, 0);
    }
    return func_L39_004E2F40(state->ctx, 0) == 0;
}
/* localdecomp:end func_L39_004DD4C0 */
