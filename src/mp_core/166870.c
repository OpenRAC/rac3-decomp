#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00166870(DmeEndpointState *ctx, u8 flags, const void *data, u32 size);
/* --- end of declarations from other files --- */

extern s32 func_001658B8(void);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern u8 *func_00162610(u8 *);
extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);
extern s32 func_001621E8(DmeWriteCursor *, DmeBlock *);
extern void func_00167530(DmeEndpointState *, DmeRemote *, u8, DmePacketHeader *);

/* localdecomp:start func_00166870 */
s32 func_00166870(DmeEndpointState *ctx, u8 flags, const void *data, u32 size) {
    DmeBlock *entry;
    DmePacketHeader *header;
    DmePacketHeader *previous;

    if (!ctx) {
        return 2;
    }
    if (!data || !size || size > ctx->capacity) {
        return 1;
    }
    if (flags & 4) {
        return 1;
    }
    if (func_001658B8() != 2) {
        return 0;
    }
    if (!ctx->queue.data) {
        return 0;
    }

    entry = func_00162338(&ctx->queue);
    if (!entry) {
        return 10;
    }

    header = (DmePacketHeader *)ctx->buffer;
    previous = (DmePacketHeader *)func_00162610((u8 *)entry);
    if (entry->size > 12 && previous->length + size <= ctx->capacity) {
        func_0011D380(header, previous, entry->size);
        func_0011D380(ctx->buffer + entry->size, data, size);
        header->length += size;
        header->flags |= flags | 0x40;
        if (func_00161F78(&ctx->queue, entry, ctx->buffer, header->length + 12)) {
            return 10;
        }
        if (func_001621E8(&ctx->queue, entry)) {
            return 10;
        }
    } else {
        func_00167530(ctx, 0, flags, header);
        func_0011D380(ctx->buffer + 12, data, size);
        header->length = size;
        header->flags = flags | 0x40;
        if (func_00161F78(&ctx->queue, entry, ctx->buffer, header->length + 12)) {
            return 10;
        }
    }
    return 0;
}
/* localdecomp:end func_00166870 */
