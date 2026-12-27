#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `water_splash_spawn`. Constants changed from PAL to NTSC-U: 0.06 -> 0.05; 0.04
 * -> 0.0333333; 0.1 -> 0.0833333.
 */
/* localdecomp:start func_L02_00306A00 */
#include "vu0.h"

extern f32 water_splash_height_us;
__asm__(".extern D_L02_001E0120, 4");
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void particle_spawn_ripple(void *, void *, s32, f32, f32);
extern f32 rand_angle_us(void);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_falling_us(void *, void *, s32, s32);

/* Spawns a water splash below a moby at ground height: a ring, five ripples and forty falling
   drops. */
void water_splash_spawn_us(struct Moby *o) {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 v20;
    s32 n = 2;
    s32 i;
    s32 c;
    s32 j;
    f32 a;
    f32 k;
    f32 t;

    pos = o->position;
    water_splash_height_us = raycast_down_height_us(&o->position, 0, 0, 0.5f);
    pos.z = water_splash_height_us;
    fx_ring_spawn_level(&pos, 3, 4.5f, 1.025f);
    for (i = 4; i >= 0; i--) {
        v10.x = o->position.x + (f32)n * rand_range_us(-0.3f, 0.3f);
        v10.y = o->position.y + (f32)n * rand_range_us(-0.3f, 0.3f);
        v10.z = water_splash_height_us;
        particle_spawn_ripple(&v10, &water_splash_height_us, -1, (f32)n * rand_range_us(0.3f, 0.6f), 5250.0f);
    }
    for (j = 39; j >= 0; j--) {
        a = rand_angle_us();
        k = (f32)n * rand_range_us(0.0f, 0.0500000045f);
        v10.x = fast_cos_us(a) * k;
        v10.y = fast_sin_us(a) * k;
        v10.z = (f32)n * rand_range_us(0.0333333351f, 0.0833333358f);
        t = v10.x * 8.0f;
        v20.x = o->position.x + t;
        v20.y = o->position.y + t;
        v20.z = water_splash_height_us - rand_range_us(0.0f, 0.2f);
        c = rand_below_us(2);
        particle_spawn_falling_us(&v20, &v10, c, n * rand_int_us(0x5A, 0x78));
    }
}
/* localdecomp:end func_L02_00306A00 */
