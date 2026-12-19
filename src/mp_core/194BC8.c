#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194BC8 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194BC8(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 buf[5];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    buf[4] = e;
    return func_001941C0(0x50, 0x14, buf, 0, 0);
}
/* localdecomp:end func_00194BC8 */

/* localdecomp:start func_00194C08 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194C08(s32 a, s32 b) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    return func_001941C0(0x51, 8, buf, 0, 0);
}
/* localdecomp:end func_00194C08 */

/* localdecomp:start func_00194C40 */
extern s32 func_001941C0(s32, s32, void *, s32, long);
s32 func_00194C40(s32 a, s32 b, s32 c, s32 d) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    return func_001941C0(0x10, 0x10, buf, 0, 0);
}
/* localdecomp:end func_00194C40 */
