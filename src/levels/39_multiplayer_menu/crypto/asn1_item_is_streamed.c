#include "common.h"

/* declared by functions of L39_0050F5B8.c, which this file was cut from */
typedef struct {
    u8 *a;
    u32 b;
} P_0050F5B8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    P_0050F5B8 pr;
    s32 f14;
    s32 f18;
    s32 f1C;
} A_0050F5B8;
typedef struct {
    s32 flags;
    s32 (*handler)(A_0050F5B8 *, void *);
    s32 f8;
    s32 tag;
    char *name;
} I_0050F5B8;
extern s32 func_L39_00510220(I_0050F5B8 *);

/* localdecomp:start func_L39_00510220 */
/* asn1_item_is_streamed: Scans a template item array from the given item to the end of its group
   and returns 1 when any item in it has a streaming flag (0x8800), otherwise 0. Parameter item
   is the item array. */
s32 func_L39_00510220(I_0050F5B8 *item)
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
extern void func_L39_004F74E8(void *, int, int);
extern int func_L39_00515BD8(void *);

/* asn1_encode_ctx_init: Initializes an encoder context: clears 0x18 bytes after the first word,
   runs func_L39_00515BD8 on it and, when that succeeds, stores sink at +0x1C. Parameters: ctx
   the context, sink the value stored. */
void func_L39_00510298(char *ctx, int sink)
{
    func_L39_004F74E8(ctx + 4, 0, 0x18);
    if (func_L39_00515BD8(ctx) == 0)
        *(int *)(ctx + 0x1C) = sink;
}
/* localdecomp:end func_L39_00510298 */

/* localdecomp:start func_L39_005102E8 */
typedef struct {
    s32 f0;
    s32 f4;
    u32 count;
    void **items;
    s32 size;
    void *buf;
} S_005102E8;

extern void func_L39_004F74E8(void *, s32, s32);
extern void func_L39_004F7620(void *);
extern void func_L39_00515C28(void *);

/* asn1_encode_ctx_free: Frees an encoder context: its scratch buffer (cleared first), each collected item, the item array, and the nested state at +0.
 * Parameter a0 is the context. */
void func_L39_005102E8(S_005102E8 *ctx) {
    u32 i;

    if (ctx->buf != 0) {
        func_L39_004F74E8(ctx->buf, 0, ctx->size);
        func_L39_004F7620(ctx->buf);
    }
    for (i = 0; i < ctx->count; i++) {
        func_L39_004F7620(ctx->items[i]);
    }
    func_L39_004F7620(ctx->items);
    if (ctx->f0 != 0) {
        func_L39_00515C28(ctx);
    }
}
/* localdecomp:end func_L39_005102E8 */
