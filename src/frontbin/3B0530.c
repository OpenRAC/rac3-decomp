#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B0530 */
extern s32 func_003B06A8();
/* Copies two source spans (r of b bytes and s of c bytes) into two destination spans (p of a
   bytes and q of d bytes), trimming the sources when they do not fit. Returns the number of
   bytes copied. */
s32 func_003B0530(void *ctx, s32 dest0, s32 dest0_size, s32 dest1, s32 dest1_size, s32 src0, s32 src0_size, s32 src1, s32 src1_size) {
    s32 excess;
    s32 room_left;
    if (dest0_size + dest1_size < src0_size + src1_size) {
        excess = src0_size + src1_size - (dest0_size + dest1_size);
        if (src1_size <= excess) {
            src0_size -= excess - src1_size;
            src1_size = 0;
        } else {
            src1_size -= excess;
        }
    }
    if (dest0_size <= src0_size) {
        func_003B06A8(ctx, dest0, src0, dest0_size);
        func_003B06A8(ctx, dest1, src0 + dest0_size, src0_size - dest0_size);
        func_003B06A8(ctx, dest1 + src0_size - dest0_size, src1, src1_size);
    } else if ((room_left = dest0_size - src0_size) <= src1_size) {
        func_003B06A8(ctx, dest0, src0, src0_size);
        func_003B06A8(ctx, dest0 + src0_size, src1, room_left);
        func_003B06A8(ctx, dest1, src1 + dest0_size - src0_size, src1_size - room_left);
    } else {
        func_003B06A8(ctx, dest0, src0, src0_size);
        func_003B06A8(ctx, dest0 + src0_size, src1, src1_size);
    }
    return src0_size + src1_size;
}
/* localdecomp:end func_003B0530 */
