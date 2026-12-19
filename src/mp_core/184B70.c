#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00184B70 */
void func_00184B70(const f32 *left, const f32 *right, s32 count, f32 *energy) {
    while (count > 0) {
        *energy++ = *left * *left + *right * *right;
        ++left;
        ++right;
        --count;
    }
}
/* localdecomp:end func_00184B70 */
