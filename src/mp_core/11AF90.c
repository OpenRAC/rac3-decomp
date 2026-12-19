#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011AF90 */
extern s32 func_00123540_0011AF90();
s32 func_0011AF90(void *fp, char *fmt, ...) {
    return func_00123540_0011AF90(fp, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
}
/* localdecomp:end func_0011AF90 */
TEXT_FILL(1);
