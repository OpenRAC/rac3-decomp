#include "common.h"

typedef int u128_3B7390 __attribute__((mode(TI)));

/* localdecomp:start func_L30_003B92B0 */
extern s32 D_L30_001DED98;
extern u8 *func_003C24B0(s32, s32);
/* Spawns the projectile moby (class 0x1F01) at a position with a velocity and a life of
   D_L30_001DED98 frames. Returns it, or 0. */
u8 *func_L30_003B92B0(u128_3B7390 *position, u128_3B7390 *velocity) {
    u8 *moby = func_003C24B0(7937, 128);
    if (moby != 0) {
        u8 *pvars = *(u8 **)(moby + 104);
        moby[48] = 255;
        *(u128_3B7390 *)pvars = *velocity;
        *(u128_3B7390 *)(moby + 16) = *position;
        *(s32 *)(pvars + 16) = D_L30_001DED98;
    }
    return moby;
}
/* localdecomp:end func_L30_003B92B0 */
