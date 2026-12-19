#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00184BB0 */
void func_00184BB0(const f32 *src, s32 count, f32 scale, f32 *dst) {
    while (count-- > 0) {
        *dst++ = *src++ * scale;
    }
}
/* localdecomp:end func_00184BB0 */
