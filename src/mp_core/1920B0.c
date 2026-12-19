#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001920B0 */
/* from rac4-decomp's func_00155730 */
s32 func_001920B0(u32 arg0) {
    u32 v = arg0 & 0xFF;
    return (v / 10 * 6 + v) & 0xFF;
}
/* localdecomp:end func_001920B0 */

/* localdecomp:start func_001920E0 */
u8 func_001920E0(u8 x) {
    u32 q = x >> 4;
    u8 r = (u8)(q * 6);
    return x - r;
}
/* localdecomp:end func_001920E0 */
