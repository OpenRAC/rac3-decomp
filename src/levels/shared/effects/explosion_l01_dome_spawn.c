#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

/* localdecomp:start func_L01_00304018 */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_colour(u8 *, s32, s32, s32);
extern void moby_update_bounds(u8 *);
/* Spawns a tinted effect moby of class 0x4A8 at p with a random rotation, starting at size 0,
   carrying the vector q, a lifetime in frames, a target size and the owner in its pvars. Returns
   it, or 0. */
u8 *explosion_l01_dome_spawn(s32 owner, u128_t *position, u128_t *direction, s32 frames, u8 red, u8 green, u8 blue, u8 alpha, f32 scale) {
    u8 *moby;
    u8 *pvars;
    Vec4 rotation;
    Vec4 angles;
    moby = moby_spawn(1192, 128);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 104);
        angles.q = 0;
        angles.f[0] = rand_range(-3.1415927f, 3.1415927f);
        angles.f[1] = rand_range(-3.1415927f, 3.1415927f);
        angles.f[2] = rand_range(-3.1415927f, 3.1415927f);
        rotation = angles;
        moby[32] = 0;
        moby[35] = alpha;
        moby[48] = 255;
        *(s16 *)(moby + 50) = 255;
        moby[49] = 1;
        moby_set_colour(moby, red, green, blue);
        *(f32 *)(pvars + 24) = *(f32 *)(moby + 44) * scale;
        *(s32 *)(moby + 44) = 0;
        *(s32 *)(pvars + 16) = owner;
        *(u128_t *)(moby + 16) = *position;
        *(u128_t *)pvars = *direction;
        *(Vec4 *)(moby + 240) = rotation;
        *(s16 *)(pvars + 30) = alpha;
        *(s32 *)(pvars + 20) = frames;
        *(u16 *)(pvars + 28) = *(u16 *)(pvars + 20);
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_00304018 */

