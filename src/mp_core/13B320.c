#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013B320 */
extern s32 func_0013B1F8();
extern s32 D_001A1838[];
s32 func_0013B320(s32 a, s32 b, s32 c) {
    s32 r = func_0013B1F8(a, b, c, 0x40);
    if (r == 0) {
        D_001A1838[0] = 0xB;
    }
    return r;
}
/* localdecomp:end func_0013B320 */
