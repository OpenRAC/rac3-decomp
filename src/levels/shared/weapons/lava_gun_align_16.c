#include "common.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128 __attribute__((mode(TI)));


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
