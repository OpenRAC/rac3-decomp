#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193CA8 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193CA8(s32 a, s32 b, s32 c) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    return func_001941C0(0x4E, 0xC, buf, 0, 0);
}
/* localdecomp:end func_00193CA8 */

/* localdecomp:start func_00193CE8 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193CE8(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_001941C0(0x64, 4, buf, 0, 0);
}
/* localdecomp:end func_00193CE8 */
