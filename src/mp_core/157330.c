#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start func_00157330 */
s32 func_00157330(char *buffer, u32 *length, const char *text) {
    const char *tail = func_001573C8(buffer, *length);
    u32 size = func_00120884(text);
    u32 newLength;

    if (func_00120B70(text, tail, size) == 0) {
        newLength = *length - size - 1;
        *length = newLength;
        buffer[newLength] = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_00157330 */

/* localdecomp:start func_001573C8 */
char *func_001573C8(char *str, u32 len) {
    if (str == 0) {
        return 0;
    }
    if (len != 0) {
        len--;
    }
    while (len != 0 && str[len - 1] != 0) {
        len--;
    }
    return str + len;
}
/* localdecomp:end func_001573C8 */
