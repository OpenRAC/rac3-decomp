#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00127370 */
extern s32 func_00126690(s32, s32 *);
extern u8 D_001C3310[];
s32 func_00127370(u16 a, s32 b, s32 c) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = (s32)D_001C3310 | 0x20000000;
    return func_00126690(1, buf);
}
/* localdecomp:end func_00127370 */
