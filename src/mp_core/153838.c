#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00153838 */
s8 func_00153838(s8 ch) {
    if (ch >= 'A' && ch <= 'Z') {
        ch += 'a' - 'A';
    }
    return ch;
}
/* localdecomp:end func_00153838 */

/* localdecomp:start func_00153860 */
s32 func_00153860(s8 ch) {
    s32 space = 0;

    if (ch == ' ' || (ch >= '\t' && ch <= '\r')) {
        space = 1;
    }
    return space;
}
/* localdecomp:end func_00153860 */
