#include "common.h"
#include "names/levels/level_39.h"


/* localdecomp:start func_L39_004F5EA0 */
typedef struct EntryListPair {
    /* 0x00 */ s32 key;
    /* 0x04 */ s32 value;
} EntryListPair;
typedef struct EntryListContext {
    /* 0x00 */ u8 pad[0xC];
    /* 0x0C */ s32 data_index;
    /* 0x10 */ EntryListPair *data;
} EntryListContext;
s32 pool_realloc(void *, void *, s32);

/*
 * Appends key (key, value) pair to the entry list of key crypto context, growing the array by one
 * 8-byte slot with `pool_realloc`. Parameters: p is the context (count, array), key the key, value
 * the value. Returns 0, or the allocator's error code.
 */
s32 entry_list_append(EntryListContext *ctx, s32 key, s32 value) {
    s32 err;

    err = pool_realloc(ctx, &ctx->data, ctx->data_index * 8 + 8);
    if (err != 0) {
        return err;
    }
    ctx->data[ctx->data_index].key = key;
    ctx->data[ctx->data_index].value = value;
    ctx->data_index++;
    return 0;
}
/* localdecomp:end func_L39_004F5EA0 */
