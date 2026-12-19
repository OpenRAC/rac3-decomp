#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012A970 */
extern u8 D_001C6A28[];
extern u8 D_0019DCF4[];
extern s32 D_0019DDA8[];
extern s32 func_0011D2EC();
s32 func_0012A970(void) {
    u8 *pb = D_0019DCF4;
    u8 *pa = D_001C6A28;
    s32 r = 0;
    if (func_0011D2EC(pa, pb, 4) != 0) {
        if (func_0011D2EC(pa, D_0019DDA8[0], 4) != 0) {
            r = func_0011D2EC(pb, D_0019DDA8[0], 4) != 0;
        }
    }
    return r;
}
/* localdecomp:end func_0012A970 */
