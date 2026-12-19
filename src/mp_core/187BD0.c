#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00187BD0(const f32 *, f32 *, s32, f32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00187BD0 */
void func_00187BD0(const f32 *src, f32 *dst, s32 order, f32 scale) {
    s32 i;
    f32 weight = 1.0f;

    for (i = 0; i <= order; ++i) {
        *dst++ = *src++ * weight;
        weight *= scale;
    }
}
/* localdecomp:end func_00187BD0 */
