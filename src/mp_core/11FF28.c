#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011FF28(s32 *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011FF28 */
extern s32 func_00126A30(s32, s32);
extern s32 D_0023FFD0[];
s32 func_0011FF28(s32 *p, s32 a, s32 b) {
    s32 ret;
    D_0023FFD0[0] = 0;
    ret = func_00126A30(a, b);
    if (ret == -1 && D_0023FFD0[0] != 0) {
        *p = D_0023FFD0[0];
    }
    return ret;
}
/* localdecomp:end func_0011FF28 */
