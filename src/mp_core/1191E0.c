#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001191E0 */
extern s32 D_0023FFD0;
s32 func_001191E0(s32 *ptr, s32 a) {
    extern s32 func_00126948(s32);
    s32 r;
    D_0023FFD0 = 0;
    r = func_00126948(a);
    if (r == -1 && D_0023FFD0 != 0) {
        *ptr = D_0023FFD0;
    }
    return r;
}
/* localdecomp:end func_001191E0 */
