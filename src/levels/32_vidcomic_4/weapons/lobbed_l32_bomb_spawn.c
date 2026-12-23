#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B47A0 */
extern f32 D_L32_001DED14;
extern u8 *func_003C24B0(s32, s32);
void func_L01_004450F0(s32, s32, s32);

/* Spawns a lobbed projectile (class 0x1C1C) that flies from start to end with the given arc
   height, and returns it, or 0 if there is no free moby. */
u8 *func_L32_003B47A0(u128_t *start, u128_t *end, f32 arc_height) {
    u8 *moby = func_003C24B0(0x1C1C, 0x50);
    u8 *pvars;
    if (moby == 0)
        return 0;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    *(f32 *)(moby + 0x2C) = D_L32_001DED14 * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)pvars = *start;
    *(u128_t *)(pvars + 0x10) = *end;
    *(f32 *)(pvars + 0x30) = arc_height;
    func_L01_004450F0((s32)moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L32_003B47A0 */
