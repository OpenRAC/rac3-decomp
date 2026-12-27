#include "common.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"
#include "structs/particle.h"

/* localdecomp:start func_L08_00406AB0 */
#include "vu0.h"

typedef struct {
    /* 0x00 */ vu0_v4 start;
    /* 0x10 */ vu0_v4 end;
} MobyShape;
extern struct ParticleTypeTextures particle_type_textures;
extern u8 spark_zero_velocity;
extern s32 moby_shadow_shapes_build_to(void *, s32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void vec3_lerp(void *, void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);

/* Scatters two sprites of the two colors, count times in each of the moby's shapes (spheres, or
   segments when the second point's w is set; probably its collision volume). low and high bound
   the random size, scale stretches their lifetime. Returns 0 if the moby has no shapes. */
s32 moby_shapes_spark_burst(struct Moby *moby, s32 inner_color, s32 outer_color, s32 count, f32 size_min, f32 size_max, f32 scale) {
    vu0_v4 a, b, c;
    s32 shape_count = moby_shadow_shapes_build_to(moby, 0);
    s32 life_min, life_max, i, j;
    f32 inv_scale;
    struct Particle *particle;
    MobyShape *shape;

    if (shape_count != 0) {
        life_min = (s32)(scale * 10.0f);
        life_max = (s32)(scale * 15.0f);
        inv_scale = 1.0f / scale;
        shape = (MobyShape *)0x70000000;
        for (i = 0; i < shape_count; i++, shape++) {
            for (j = 0; j < count; j++) {
                if (shape->end.w == 0.0f) {
                    s32 spin, life;
                    f32 size;
                    a = shape->start;
                    a.w = 1.0f;
                    rand_direction(&b, 0.0f, shape->start.w);
                    vec_add_ab(&a, &a, &b);
                    spin = (s32)rand_range_signed(2.0f, 5.0f);
                    size = rand_range(size_min, size_max) * shape->start.w;
                    life = (rand_int(life_min, life_max) * 5 + 2) / 6;
                    particle_spawn_sprite(&a, &spark_zero_velocity, life, inner_color, spin, 127, 127, size * 210000.0f, 2100.0f, inv_scale * -3.0f * 0.00040000002f, 1);
                    spin = -(spin * 2);
                    life = (rand_int(life_min, life_max) * 5 + 2) / 6;
                    particle = particle_spawn_sprite(&a, &spark_zero_velocity, life, outer_color, spin, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv_scale * -3.0f * 0.00040000002f, 0);
                    if (particle) {
                        particle->texture = particle_type_textures.texture[0];
                    }
                } else {
                    s32 spin, life;
                    f32 size;
                    a = shape->start;
                    b = shape->end;
                    a.w = 1.0f;
                    b.w = 1.0f;
                    vec3_lerp(&c, &a, &b, rand_range(0.0f, 1.0f));
                    c.x += rand_range(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    c.y += rand_range(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    c.z += rand_range(-shape->start.w * 0.4f, shape->start.w * 0.4f);
                    spin = (s32)rand_range_signed(2.0f, 5.0f);
                    size = inv_scale * (rand_range(size_min, size_max) * shape->start.w);
                    life = (rand_int(life_min, life_max) * 5 + 2) / 6;
                    particle_spawn_sprite(&c, &spark_zero_velocity, life, inner_color, spin, 127, 127, size * 210000.0f, 2100.0f, inv_scale * -3.0f * 0.00040000002f, 1);
                    spin = -(spin * 2);
                    life = (rand_int(life_min, life_max) * 5 + 2) / 6;
                    particle = particle_spawn_sprite(&c, &spark_zero_velocity, life, outer_color, spin, 48, 48, size * 6.0f * 210000.0f, 4200.0f, inv_scale * -3.0f * 0.00040000002f, 0);
                    if (particle) {
                        particle->texture = particle_type_textures.texture[0];
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L08_00406AB0 */
