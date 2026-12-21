#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011AF90 */
extern s32 func_00123540_0011AF90();
/* fprintf: Write format and its trailing arguments to stream with floating point support.
 * Return the character count or a negative error. */
s32 func_0011AF90(void *stream, char *format, ...) {
    return func_00123540_0011AF90(stream, format, (char *)__builtin_next_arg(format) - 0x30);
}
/* localdecomp:end func_0011AF90 */
TEXT_FILL(1);
