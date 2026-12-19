#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001274A0 */
#include "cpu.h"
extern s32 func_00126690(s32, s32 *);
s32 func_001274A0(s32 a) {
    s32 buf[4];
    buf[0] = a;
    return func_00126690(0x10, buf);
}
/* localdecomp:end func_001274A0 */
TEXT_FILL(1);
