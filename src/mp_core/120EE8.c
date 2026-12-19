#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00120EE8 */
char *func_00120EE8(const char *searchee, const char *lookfor) {
    if (*searchee == 0) {
        if (*lookfor) {
            return 0;
        }
        return (char *)searchee;
    }
    while (*searchee) {
        s32 i = 0;
        while (1) {
            if (lookfor[i] == 0) {
                return (char *)searchee;
            }
            if (lookfor[i] != searchee[i]) {
                break;
            }
            i++;
        }
        searchee++;
    }
    return 0;
}
/* localdecomp:end func_00120EE8 */
TEXT_FILL(1);
