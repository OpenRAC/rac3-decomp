#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001EB760[];
extern s32 func_001261F0(s32);

/* localdecomp:start func_001915F0 */
s32 func_001915F0(void) {
    if (!D_001EB760[12]) {
        return 0x80000000;
    }
    if (func_001261F0(D_001EB760[12]) != D_001EB760[12]) {
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end func_001915F0 */
