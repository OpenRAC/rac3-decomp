#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0011BA20(s32 *, s32, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0011BA20 */
extern s32 func_00126A10();
extern s32 D_0023FFD0[];
s32 func_0011BA20(s32 *p, s32 a, void *b) {
    s32 ret;
    D_0023FFD0[0] = 0;
    ret = func_00126A10(a, b);
    if (ret == -1 && D_0023FFD0[0] != 0) {
        *p = D_0023FFD0[0];
    }
    return ret;
}
/* localdecomp:end func_0011BA20 */
TEXT_FILL(1);
