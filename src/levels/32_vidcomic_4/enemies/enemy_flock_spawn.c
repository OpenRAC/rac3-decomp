#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L32_003B8390 */

extern u8 *moby_spawn(s32, s32);
extern void moby_sounds_stop(u8 *, s32);
extern f32 enemy_flock_default_pull_strength;
__asm__(".extern D_L32_001DEF90, 4");
extern f32 enemy_flock_default_pull_radius;
__asm__(".extern D_L32_001DEF8C, 4");

/* Spawns an empty enemy flock controller (class 0x1C96) at pos with the given pull strength and
   pull radius (defaults are used for values of 0 or less), and returns it. */
u8 *enemy_flock_spawn(u8 *pos, f32 strength, f32 radius) {
    u8 *moby;
    u8 *pvars;
    s32 *slot;
    s32 i;

    moby = moby_spawn(0x1C96, 0x90);
    if (moby == 0) {
        return 0;
    }
    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
    *(s32 *)(moby + 0x98) = 0;
    *(u8 *)(moby + 0x30) = 0xFF;
    moby_sounds_stop(moby, 1);
    *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
    pvars = *(u8 **)(moby + 0x68);
    slot = (s32 *)(pvars + 0x7C);
    i = 31;
    do {
        *slot = 0;
        slot--;
        i--;
    } while (i >= 0);
    *(f32 *)(pvars + 0x80) = (0.0f < strength) ? strength : enemy_flock_default_pull_strength;
    *(f32 *)(pvars + 0x84) = (0.0f < radius) ? radius : enemy_flock_default_pull_radius;
    *(s32 *)(pvars + 0x88) = 1;
    return moby;
}
/* localdecomp:end func_L32_003B8390 */
