#include "common.h"

/* localdecomp:start func_L24_003FA970 */
extern s32 func_0038E548(u8 *str, s32 len, f32 scale);

/* Calls func_0038E548 on a string and length with a scale of 1.0, and returns its result. */
s32 func_L24_003FA970(u8 *str, s32 len) {
    return func_0038E548(str, len, 1.0f);
}
/* localdecomp:end func_L24_003FA970 */
