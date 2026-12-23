#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 D_001D9E98;
extern s32 D_001D9E9C;
/* --- end of declarations from other files --- */

/* localdecomp:start func_003936A0 */
__asm__(".extern D_001D9E98, 16");
__asm__(".extern D_001D9E9C, 16");
/* Takes size bytes, rounded up to 16, from the HUD memory pool, setting the pool up first if
   needed. Returns the block, or 0 if it does not fit. */
s32 func_003936A0(s32 size) {
    register s32 bytes __asm__("$16") = size;
    register s32 cursor __asm__("$4");
    register s32 result __asm__("$2");
    if (D_001D9E98 == 0) {
        func_00393670();
    }
    result = D_001D9E9C;
    cursor = D_001D9E98;
    if (bytes > result - cursor) {
        goto failure;
    }
    {
        register u32 mask __asm__("$3") = 0xfffffff0U;
        register s32 rounded __asm__("$5") = bytes + 0xF;
        result = cursor;
        bytes = rounded & mask;
        cursor += bytes;
        D_001D9E98 = cursor;
        __asm__ volatile("" : : : "memory");
    }
    goto done;
failure:
    result = 0;
    __asm__ volatile("");
done:
    return result;
}
/* localdecomp:end func_003936A0 */
TEXT_PADDING(2);
