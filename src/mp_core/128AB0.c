#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00128AB0 */
s32 func_00128AB0(char **pp, s32 *cnt, s32 x) {
    char *p;
    if (*cnt == 0) {
        return 1;
    }
    if (x < 0x100) {
        if (*cnt == 1) {
            x = 0;
        }
        p = *pp;
        *p = x;
        p++;
        *pp = p;
        *cnt = *cnt - 1;
        return 1;
    }
    *(*pp) = 0;
    return 0;
}
/* localdecomp:end func_00128AB0 */
