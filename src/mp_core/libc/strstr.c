#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00120EE8 */
/* strstr: Return the first match of pattern in text or null. An empty pattern matches at the
 * start. */
char *func_00120EE8(const char *text, const char *pattern) {
    if (*text == 0) {
        if (*pattern) {
            return 0;
        }
        return (char *)text;
    }
    while (*text) {
        s32 index = 0;
        while (1) {
            if (pattern[index] == 0) {
                return (char *)text;
            }
            if (pattern[index] != text[index]) {
                break;
            }
            index++;
        }
        text++;
    }
    return 0;
}
/* localdecomp:end func_00120EE8 */
TEXT_FILL(1);
