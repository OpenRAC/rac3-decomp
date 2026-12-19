#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_0012BD48 */
extern s32 func_0011D534(s32, s32, s32);
extern s32 D_0019DDB0[];
extern u8 D_001C6EE8[];
s32 func_0012BD48(void) {
    D_0019DDB0[0] = -1;
    ((void (*)(void *, s32, s32))func_0011D534)(D_001C6EE8, 0, 4);
    return 0;
}
/* localdecomp:end func_0012BD48 */
