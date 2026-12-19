#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127AF8 */
extern s32 func_00127A10(s32);
void func_00127AF8(s32 c) {
    if (c == '\n') {
        func_00127A10('\r');
        func_00127A10('\n');
    } else {
        func_00127A10(c);
    }
}
/* localdecomp:end func_00127AF8 */
