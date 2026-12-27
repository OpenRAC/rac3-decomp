#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"



/* localdecomp:start func_L01_003113E8 */
/* Rounds `value` up to the next multiple of 16. */
s32 align_up_16(s32 value) {
    s32 alignment = 16;
    if (value % alignment) {
        value = ((s32)((f32)value / (f32)alignment) + 1) << 4;
    }
    return value;
}
/* localdecomp:end func_L01_003113E8 */
