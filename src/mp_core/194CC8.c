#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00194CC8 */
extern s32 func_00193F90(s32, s32, void *);
s32 func_00194CC8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    s32 buf[6];
    buf[0] = a;
    buf[1] = b;
    buf[2] = c;
    buf[3] = d;
    buf[4] = e;
    buf[5] = f;
    return func_00193F90(0x3B, 0x18, buf);
}
/* localdecomp:end func_00194CC8 */

/* localdecomp:start func_00194D08 */
extern s32 func_00193F90(s32, s32, void *);
s32 func_00194D08(void) {
    return func_00193F90(0x3D, 0, 0);
}
/* localdecomp:end func_00194D08 */
