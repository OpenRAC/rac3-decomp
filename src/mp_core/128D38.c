#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001C3A00[];

/* localdecomp:start func_00128D38 */
s32 func_00128D38(s32 index, s32 value) {
    D_001C3A00[index] = value;
    return value;
}
/* localdecomp:end func_00128D38 */
