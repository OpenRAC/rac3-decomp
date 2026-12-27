#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/*
 * NTSC-U version of `thran_breakable_burst_particles` in
 * src/levels/19_thran_asteroid_belt/gameplay/thran_skill_point_breakable_update.c. Constants
 * changed from PAL to NTSC-U: 0.1 -> 0.0833333; 0.02 -> 0.0166667; 0.28 -> 0.233333; 400 -> 480.
 */
extern f32 D_L19_001E1010_00336220;
extern f32 D_L19_001D7EC4_00336220;
extern void thran_blast_particle_burst_us(u8 *);

/* localdecomp:start func_L19_00336220 */
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern void particle_spawn_type_60_thran_us(f32 *, f32 *, s32);

/* Saves a global and sets it to 0.99, then spawns 200 particles of 480 ticks, each from a random
 * point from a helper with a small random velocity biased upward. */
void thran_blast_particle_burst_us(u8 *a0)
{
    f32 v[4];
    f32 buf[4];
    s32 i;
    f32 f14;
    f32 f20;
    f32 f21;

    D_L19_001E1010_00336220 = D_L19_001D7EC4_00336220;
    D_L19_001D7EC4_00336220 = 0.99f;
    for (i = 0xC7; i >= 0; i--) {
        vec_random_direction_length(buf, 0.0166666675f, 0.233333349f);
        f14 = fabs_asm(buf[2]);
        buf[2] = f14 + 0.0833333358f;
        f21 = rand_range_us(-5.0f, 5.0f);
        f20 = rand_range_us(-5.0f, 5.0f);
        f14 = rand_range_us(10.0f, 25.0f);
        moby_scaled_point_world(a0, v, f21, f20, f14);
        particle_spawn_type_60_thran_us(v, buf, 0x1E0);
    }
}
/* localdecomp:end func_L19_00336220 */
