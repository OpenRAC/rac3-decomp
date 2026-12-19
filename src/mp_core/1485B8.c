#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001485B8 */
extern void *func_0011D380(void *, const void *, u32);

s32 func_001485B8(s32 *buffer, s32 data, s32 index, const void *src, s32 size) {
    s32 room = buffer[12] - index * 4;

    if (src == 0) {
        return 0;
    }
    if (size < 0 || room < size) {
        return -0x21F;
    }
    func_0011D380((void *)(index * 4 + data), src, size);
    return 0;
}
/* localdecomp:end func_001485B8 */
/* localdecomp:start func_00148610 */
s32 func_00148610(s32 *buffer, void *dst, s32 data, s32 index, s32 size) {
    s32 room = buffer[12] - index * 4;

    if (dst == 0) {
        return 0;
    }
    if (size < 0 || room < size) {
        return -0x21F;
    }
    func_0011D380(dst, (void *)(index * 4 + data), size);
    return 0;
}
/* localdecomp:end func_00148610 */
