#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start func_00137B88 */
s32 func_00137B88(char *dst, s32 size, const char *format, s32 flags, u8 *args) {
    return func_0011FFA8(dst, size, format, args + 12);
}
/* localdecomp:end func_00137B88 */
