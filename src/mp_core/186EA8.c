#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern f32 func_00186EA8(f32 *, s32, s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00186EA8 */
f32 func_00186EA8(f32 *values, s32 count, s32 index) {
    if (index >= count) {
        index = 0;
    }
    return values[index];
}
/* localdecomp:end func_00186EA8 */
