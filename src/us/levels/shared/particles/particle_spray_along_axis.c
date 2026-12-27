#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

#include "vu0.h"

/* localdecomp:start func_L08_0039FB40 */
extern f32 D_L08_001DE29C_0039FB40;
__asm__(".extern D_L08_001DE29C_0039FB40, 4");
extern u8 *D_L08_0021EB18_0039FB40[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern void vec_scale_us(void *, void *, f32);
extern Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_spark_us(void *, void *, s32, f32, f32);

/* Sprays particles from pos, their velocities spread around the first of the three axis vectors
   at axes along the other two. */
void particle_spray_along_axis_us(void *unused, void *owner, void *c) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    s32 i;
    s32 n;
    Particle *particle;
    f32 speed;

    i = 0;
    do {
        vec_scale_us(&v50, (u8 *)c + 0x20, rand_range_us(0.0f, 0.75f));
        vec_add_ab(&v0, &v50, c);
        vec_scale_us(&v50, (u8 *)c + 0x10, rand_range_signed_us(0.0f, 0.5f));
        vec_add_ab(&v0, &v50, &v0);
        vec_scale_us(&v10, &v0, rand_range_us(D_L08_001DE29C_0039FB40 * 0.25f, D_L08_001DE29C_0039FB40) * 0.016666668f);
        particle = particle_spawn_sprite_us(owner, &v10, rand_int_us(50, 70), 0x5A182, rand_int_us(1, 4), 0x30, 0, 63000.004f,
                              42000.0f, 0.0013888889f, 0);
        n = 3;
        if (particle != 0) {
            particle->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
            particle->texture = D_L08_0021EB18_0039FB40[0x69][0];
        }
        speed = D_L08_001DE29C_0039FB40;
        if (i < n * 4) {
            vec_scale_us(&v20, &v0, rand_range_us(speed * 0.12f, speed * 0.5f) * 0.016666668f);
            /* BUG: the limits are the wrong way round, so this is always -1. */
            particle = particle_spawn_sprite_us(owner, &v20, rand_int_us(50, 70), 0x5A182, rand_int_us(-1, -3), 0x20, 0, 84000.0f,
                                  168000.0f, 0.0013888889f, 0);
            if (particle != 0) {
                particle->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
                particle->texture = D_L08_0021EB18_0039FB40[0x17][0];
            }
            vec_scale_us(&v30, &v0, rand_range_us(D_L08_001DE29C_0039FB40 * 0.3f, D_L08_001DE29C_0039FB40 * 0.55f) * 0.016666668f);
            particle = particle_spawn_sprite_us(owner, &v30, rand_int_us(50, 70), 0xFFC8, -1, 0x60, 0, 126000.01f,
                                  42000.0f, 0.0011111111f, 0);
            if (particle != 0) {
                particle->blend = rand_below_us(2) != 0 ? 0x48 : 0x44;
                particle->texture = D_L08_0021EB18_0039FB40[0x22][0];
            }
        }
        if (i < 9) {
            vec_scale_us(&v40, &v0, rand_range_us(D_L08_001DE29C_0039FB40 * 0.12f, D_L08_001DE29C_0039FB40 * 0.5f) * 0.016666668f);
            particle_spawn_spark_us(owner, &v40, 0x4000FFC8, -1.0f, -0.0055555557f);
        }
    } while (++i < n * 4 + 3);
}
/* localdecomp:end func_L08_0039FB40 */
