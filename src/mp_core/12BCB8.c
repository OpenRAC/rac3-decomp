#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012BCB8 */
extern u8 D_001C6EE8[];
extern u8 D_0019DCF4[];
extern s32 D_0019DDB4;
extern s32 func_0011D2EC(void *, s32, s32);

s32 func_0012BCB8(void) {
    s32 r = 0;
    u8 *b = D_0019DCF4;

    if (func_0011D2EC(D_001C6EE8, (s32)b, 4) != 0) {
        if (func_0011D2EC(D_001C6EE8, D_0019DDB4, 4) != 0) {
            r = func_0011D2EC(b, D_0019DDB4, 4) != 0;
        }
    }
    return r;
}
/* localdecomp:end func_0012BCB8 */
