#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011AD78(void *, char *, ...);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011AD78 */
extern s32 func_001227D0_0011AD78();
s32 func_0011AD78(void *fp, char *fmt, ...) {
    return func_001227D0_0011AD78(fp, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
}
/* localdecomp:end func_0011AD78 */
TEXT_FILL(1);
