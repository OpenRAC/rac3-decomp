#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001273C0 */
#include "cpu.h"
extern s32 func_00126690(s32, s32 *);
s32 func_001273C0(s32 a, s8 b) {
    s32 buf[4];
    buf[0] = a;
    buf[1] = b;
    return func_00126690(3, buf);
}
/* localdecomp:end func_001273C0 */

/* localdecomp:start func_001273F0 */
extern s32 func_00126690(s32, s32 *);
s32 func_001273F0(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_00126690(4, buf);
}
/* localdecomp:end func_001273F0 */
