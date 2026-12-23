#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004F4E58.c, which this file was cut from */
typedef struct S_004F4FD8 { u8 pad[0x30]; s32 *a; struct S_004F4FD8 *b; } S_004F4FD8;

/* localdecomp:start func_L39_004F5EA0 */
typedef struct EntryListPair { s32 key; s32 value; } EntryListPair;
typedef struct EntryListContext { u8 pad[0xC]; s32 n; EntryListPair *data; } EntryListContext;
s32 pool_realloc(void *, void *, s32);

/* entry_list_append: Appends key (key, value) pair to the entry list of key crypto context, growing the array by one 8-byte slot with `pool_realloc`.
 * Parameters: p is the context (count at +0xC, array at +0x10), key the key, value the value. Returns 0, or the allocator's error code. */
s32 entry_list_append(EntryListContext *ctx, s32 key, s32 value) {
    s32 err;

    err = pool_realloc(ctx, &ctx->data, ctx->n * 8 + 8);
    if (err != 0) {
        return err;
    }
    ctx->data[ctx->n].key = key;
    ctx->data[ctx->n].value = value;
    ctx->n++;
    return 0;
}
/* localdecomp:end func_L39_004F5EA0 */
