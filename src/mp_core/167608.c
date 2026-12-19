#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00167608(DmeEndpointState *, DmeRemote *, DmePacketHeader *, s32, s32);
/* --- end of declarations from other files --- */

extern void *func_0011D380(void *dst, const void *src, u32 size);
extern void *func_0011D534(void *dst, s32 value, u32 size);
extern DmeBlock *func_00162338(DmeWriteCursor *);
extern s32 func_00161F78(DmeWriteCursor *, DmeBlock *, const void *, u32);

/* localdecomp:start func_00167608 */
s32 func_00167608(DmeEndpointState *ctx, DmeRemote *remote, DmePacketHeader *header, s32 data,
                  s32 length)
{
    u8 *buffer;
    u32 size = 0x18;
    DmeBlock *block;
    s32 result;

    header->length = length;
    buffer = ctx->buffer;
    func_0011D534(buffer, 0, 0xC);
    __builtin_memcpy(buffer + 0xC, (u8 *)header, sizeof(DmePacketHeader));
    if (data != 0 && length != 0) {
        func_0011D380(buffer + 0x18, (void *)data, length);
        size = length + 0x18;
        func_0011D534(buffer + size, 0, 4);
        size = length + 0x1C;
    }
    block = func_00162338(&remote->first);
    result = 0;
    if (block == 0) {
        result = 10;
    }
    if (func_00161F78(&remote->first, block, ctx->buffer, size) != 0) {
        result = 10;
    }
    if (result != 0 && (header->flags & 4)) {
        remote->sequence--;
    }
    return result;
}
/* localdecomp:end func_00167608 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00167738);
