#include "common.h"
#include "names/levels/level_39.h"
#include "structs/crypto_types.h"

/* declared by functions of L39_0050F5B8.c, which this file was cut from */
extern s32 asn1_item_is_streamed(Asn1DecodeItem *);

/* localdecomp:start func_L39_00510220 */
/*
 * Scans a template item array from the given item to the end of its group and returns 1 when any
 * item in it has a streaming flag (0x8800), otherwise 0. Parameter item is the item array.
 */
s32 asn1_item_is_streamed(Asn1DecodeItem *item)
{
    s32 depth = 0;
    s32 flags;
    s32 type;

    for (;;) {
        flags = item->flags;
        item++;
        type = flags & ~0x200;
        if (flags & 0x8800) {
            return 1;
        }
        if (flags & 0x20) {
            if ((u32)(type - 0x30) < 2 || (flags & 0x1400) == 0x1000) {
                depth++;
            } else {
                continue;
            }
        } else if (type == 0x103) {
            depth--;
        }
        if (depth <= 0) {
            return 0;
        }
    }
}
/* localdecomp:end func_L39_00510220 */

/* localdecomp:start func_L39_00510298 */
extern void mem_set_checked(void *, int, int);
extern int item_list_create(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ int sink;
} Asn1ItemIsStreamedCtx;


/*
 * Initializes an encoder context: clears 0x18 bytes after the first word, runs `item_list_create`
 * on it and, when that succeeds, stores sink. Parameters: ctx the context, sink the value stored.
 */
void asn1_encode_ctx_init(char *ctx, int sink)
{
    mem_set_checked(ctx + 4, 0, 0x18);
    if (item_list_create(ctx) == 0)
        ((Asn1ItemIsStreamedCtx *)ctx)->sink = sink;
}
/* localdecomp:end func_L39_00510298 */

/* localdecomp:start func_L39_005102E8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    u32 count;
    void **items;
    s32 size;
    void *buf;
} Asn1EncodeContext;

extern void mem_set_checked(void *, s32, s32);
extern void lib_free(void *);
extern void item_list_destroy(void *);

/*
 * Frees an encoder context: its scratch buffer (cleared first), each collected item, the item
 * array, and the nested state at +0. Parameter a0 is the context.
 */
void asn1_encode_ctx_free(Asn1EncodeContext *ctx) {
    u32 i;

    if (ctx->buf != 0) {
        mem_set_checked(ctx->buf, 0, ctx->size);
        lib_free(ctx->buf);
    }
    for (i = 0; i < ctx->count; i++) {
        lib_free(ctx->items[i]);
    }
    lib_free(ctx->items);
    if (ctx->unk_00 != 0) {
        item_list_destroy(ctx);
    }
}
/* localdecomp:end func_L39_005102E8 */
