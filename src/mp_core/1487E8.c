#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_001485B8(void *, void *, s32, const void *, s32);
extern s32 func_00148508(void *, s32, void *, s32, s32);

/* localdecomp:start func_001487E8 */
s32 func_001487E8(void *arg0, s32 *arg1, void *arg2) {
    s32 ret;

    ret = func_001485B8(arg0, arg1, 1, arg2, 0x40);
    if (ret < 0) {
        return ret;
    }
    if (func_00148508(arg0, 1, arg1, 0x44, 4) < 0) {
        return -0x21E;
    }
    if (*arg1 == 0) {
        return -0x21C;
    }
    return *arg1;
}
/* localdecomp:end func_001487E8 */
