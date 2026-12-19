#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_00184BE8 */
void func_00184BE8(f32 *data, s32 count, s32 *index, f32 *value) {
    f32 best = *data++;
    s32 position = 0;
    s32 i;

    for (i = 1; i < count; i++) {
        f32 current = *data++;

        if (best < current) {
            best = current;
            position = i;
        }
    }
    *index = position;
    *value = best;
}
/* localdecomp:end func_00184BE8 */
