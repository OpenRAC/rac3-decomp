#include "common.h"
#include "names/levels/shared.h"
#include "vu0.h"


/* localdecomp:start func_L01_00304A58 */
/* Returns x rounded up to a multiple of 16. */
s32 lava_gun_align_16(s32 size) {
    s32 d = 16;
    if (size % d) {
        size = ((s32)((f32)size / (f32)d) + 1) << 4;
    }
    return size;
}
/* localdecomp:end func_L01_00304A58 */
