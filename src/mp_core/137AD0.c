#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B3330[];
extern s32 func_00120884(const char *);
extern s32 func_0011FFA8(char *, s32, const char *, void *);

/* localdecomp:start func_00137AD0 */
s32 func_00137AD0(char *dst, s32 size, const char *format, void *record, u8 *data) {
    char *text = (char *)data + 0x15C;
    s32 n = func_00120884(text);

    while (n != 0 && ((D_001B3330 + 1)[(s32)text[n - 1]] & 8))
        text[--n] = 0;
    return func_0011FFA8(dst, size, format, text);
}
/* localdecomp:end func_00137AD0 */
