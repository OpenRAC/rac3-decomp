#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011AD78(void *, char *, ...);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011AD78 */
extern s32 func_001227D0_0011AD78();
/* fiprintf: Format the trailing arguments on stream with the integer formatter. Return its
 * character count or a negative error. */
s32 func_0011AD78(void *stream, char *format, ...) {
    return func_001227D0_0011AD78(stream, format, (char *)__builtin_next_arg(format) - 0x30);
}
/* localdecomp:end func_0011AD78 */
TEXT_FILL(1);
