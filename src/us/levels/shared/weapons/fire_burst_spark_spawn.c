#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003D7220 */
extern void rand_direction_us(vu0_v4 *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern void vec_scale_us(vu0_v4 *, vu0_v4 *, f32);
extern s32 rand_int_us(s32, s32);
extern void particle_spawn_ash_flake_us(vu0_v4 *, vu0_v4 *, s32);
extern f32 D_001DF518_sda;
extern s32 D_001DF514_sda;
extern s32 D_001DF510_sda;
__asm__(".extern D_001DF518_sda, 4");
__asm__(".extern D_001DF514_sda, 4");
__asm__(".extern D_001DF510_sda, 4");

/* Spawns one particle (through `particle_spawn_ash_flake`) near a point, moving outward with an
   extra vertical kick and a random life. */
void fire_burst_spark_spawn_us(vu0_v4 *obj) {
    vu0_v4 pos;
    vu0_v4 vel;

    rand_direction_us(&pos, 0.25f, 0.75f);
    vec_add_ab(&pos, &pos, obj);
    vec_sub_ba(&vel, &pos, obj);
    vec_scale_us(&vel, &vel, rand_range_us(2.0f, 3.0f) * 0.0166666675f);
    vel.z += D_001DF518_sda;
    particle_spawn_ash_flake_us(&pos, &vel, rand_int_us(D_001DF514_sda, D_001DF510_sda));
}
/* localdecomp:end func_L01_003D7220 */
