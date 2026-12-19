#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194B88 */
extern s32 D_00240B8C;
extern s32 D_00240B90;
extern s32 func_00137E40(s32);
s32 func_00194B88(s32 a) {
    s32 old;
    if (D_00240B8C == 0) {
        return func_00137E40(a);
    }
    old = D_00240B90;
    D_00240B90 = a;
    return old;
}
/* localdecomp:end func_00194B88 */
