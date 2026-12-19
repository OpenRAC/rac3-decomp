#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00193EE8 */
extern s32 func_00193F08(s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_00193EE8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    return func_00193F08(a, b, c, d, e, f, 0, 0);
}
/* localdecomp:end func_00193EE8 */

/* localdecomp:start func_00193F08 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00193F08(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    s32 buf[6];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    buf[4] = e;
    buf[5] = f;
    return func_001941C0(0x21, 0x18, buf, g, h);
}
/* localdecomp:end func_00193F08 */
