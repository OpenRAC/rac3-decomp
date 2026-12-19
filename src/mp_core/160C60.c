#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00160C60(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00160C60 */
s32 func_00160C60(s32 c) {
    if (c < 0x3A) {
        if (c >= 0x30) return 1;
    }
    return 0;
}
/* localdecomp:end func_00160C60 */
