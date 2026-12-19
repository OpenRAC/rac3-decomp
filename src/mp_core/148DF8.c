#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 func_00148508(void *, s32, void *, s32, s32);

/* localdecomp:start func_00148DF8 */
s32 func_00148DF8(void *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    s32 i;

    if (func_00148508(arg0, arg4, arg1, 0, arg3 * 4 + 4) < 0) {
        return -0x21E;
    }
    for (i = 0; i < arg3; i++) {
        arg2[i] = arg1[i + 1];
    }
    return arg1[0];
}
/* localdecomp:end func_00148DF8 */
