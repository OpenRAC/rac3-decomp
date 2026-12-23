#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_3B7390 __attribute__((mode(TI)));

/* localdecomp:start func_L30_003B92B0 */
extern s32 vidcomic_projectile_life;
extern u8 *moby_spawn(s32, s32);
/* Spawns the projectile moby (class 0x1F01) at a position with a velocity and a life of
   `vidcomic_projectile_life` frames. Returns it, or 0. */
u8 *vidcomic_projectile_spawn(u128_3B7390 *position, u128_3B7390 *velocity) {
    u8 *moby = moby_spawn(7937, 128);
    if (moby != 0) {
        u8 *pvars = *(u8 **)(moby + 104);
        moby[48] = 255;
        *(u128_3B7390 *)pvars = *velocity;
        *(u128_3B7390 *)(moby + 16) = *position;
        *(s32 *)(pvars + 16) = vidcomic_projectile_life;
    }
    return moby;
}
/* localdecomp:end func_L30_003B92B0 */
