#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L01_003D7100 */
#include "vu0.h"
extern f32 fire_smoke_puff_size_scale_us;
__asm__(".extern D_L01_001DF508, 4");
/* Spawns one fire-and-smoke puff at a point, drifting outward in a random direction. */
void fire_smoke_puff_spawn_us(vu0_v4 *pos) {
    extern void rand_direction_us(void *, f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 colour_swap_channels(s32, s32);
    extern s32 rand_int_us(s32, s32);
    extern void particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
    vu0_v4 p, velocity;
    f32 scale;
    s32 first, second, life;
    rand_direction_us(&p, 0.25f, 0.75f);
    vec_add_ab(&p, &p, pos);
    vec_sub_ba(&velocity, &p, pos);
    vec_scale_us(&velocity, &velocity, rand_range_us(1.0f, 3.0f) * 0.0166666675f);
    scale = fire_smoke_puff_size_scale_us;
    first = colour_swap_channels(0x4F007FFF, 0);
    second = colour_swap_channels(0x1F00007F, 0);
    life = rand_int_us(20, 35);
    particle_spawn_fire_puff_us(pos, &velocity, first, second, life, 1, -1, -1, 0, scale * 40000.0f);
}
/* localdecomp:end func_L01_003D7100 */
