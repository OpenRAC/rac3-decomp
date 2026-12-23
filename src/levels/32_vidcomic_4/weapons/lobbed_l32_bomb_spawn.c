#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B47A0 */
extern f32 lobbed_l32_bomb_scale;
extern u8 *moby_spawn(s32, s32);
void moby_set_state(s32, s32, s32);

/* Spawns a lobbed projectile (class 0x1C1C) that flies from start to end with the given arc
   height, and returns it, or 0 if there is no free moby. */
u8 *lobbed_l32_bomb_spawn(u128_t *start, u128_t *end, f32 arc_height) {
    u8 *moby = moby_spawn(0x1C1C, 0x50);
    u8 *pvars;
    if (moby == 0)
        return 0;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0x40;
    *(f32 *)(moby + 0x2C) = lobbed_l32_bomb_scale * *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars = *(u8 **)(moby + 0x68);
    *(u128_t *)pvars = *start;
    *(u128_t *)(pvars + 0x10) = *end;
    *(f32 *)(pvars + 0x30) = arc_height;
    moby_set_state((s32)moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L32_003B47A0 */
