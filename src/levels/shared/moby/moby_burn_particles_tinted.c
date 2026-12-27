#include "common.h"
#include "structs/enemy.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/moby.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_004495F0 */
#include "vu0.h"
extern u8 zero_vector;
__asm__(".extern D_L01_001D66B0, 16");
extern u8 *particle_type_textures[];
extern s32 moby_shadow_shapes_build_to(void *, s32);
extern struct DamageRecord *moby_damage_record(void *);
extern s32 moby_random_volume_points(void *, s32, void *, void *, f32);
extern void rand_direction(void *, f32, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern f32 rand_range(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Like `moby_volume_flames`, spawning particles over a moby's volumes, but the ones on volume
   records are tinted 0xAF8080, rise more slowly and use a random one of three textures. */
void moby_burn_particles_tinted(struct Moby *moby, s32 unused, void *mask) {
    vu0_v4 position;
    vu0_v4 offset;
    vu0_v4 point;
    vu0_v4 points[8];
    s32 volume_count;
    s32 point_count;

    volume_count = moby_shadow_shapes_build_to(moby, 0);
    if (volume_count != 0) {
        volatile FlameVolume *scratch = (volatile FlameVolume *)0x70000000;
        FlameVolume *volume = (FlameVolume *)scratch;
        s32 i;
        for (i = 0; i < volume_count; i++, volume++) {
            struct Particle *particle;
            s32 pick;
            if (volume->b.w == 0.0f) {
                position = volume->a;
                position.w = 1.0f;
                rand_direction(&offset, 0.0f, volume->a.w);
                vec_add_ab(&position, &position, &offset);
                {
                s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                s32 spin = rand_int(-10, 10);
                particle = particle_spawn_flame(&position, &zero_vector, life, 0xAF8080, spin, 0x40, 0, 0,
                                      volume->a.w * 189000.0f, volume->a.w * 420000.0f,
                                      rand_range(-1.0f, -2.0f) * 0.0004000000189f);
                }
                if (particle != 0) {
                    pick = rand_int(0, 3);
                    if (pick == 0) {
                        particle->texture = *particle_type_textures[0x198 / 4];
                    } else if (pick == 1) {
                        particle->texture = *particle_type_textures[0x5C / 4];
                    } else if (pick > 1) {
                        particle->texture = particle_type_textures[0x184 / 4][0xA];
                    }
                }
            } else {
                position = volume->a;
                offset = volume->b;
                position.w = 1.0f;
                offset.w = 1.0f;
                vec3_lerp(&point, &position, &offset, rand_range(0.0f, 1.0f));
                point.x += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                point.y += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                point.z += rand_range(-volume->a.w * 0.4f, volume->a.w * 0.4f);
                {
                s32 life = (rand_int(10, 20) * 5 + 2) / 6;
                s32 spin = rand_int(-10, 10);
                particle = particle_spawn_flame(&point, &zero_vector, life, 0xAF8080, spin, 0x40, 0, 0,
                                      volume->a.w * 189000.0f, volume->a.w * 420000.0f,
                                      rand_range(-1.0f, -2.0f) * 0.0004000000189f);
                }
                if (particle != 0) {
                    pick = rand_int(0, 3);
                    if (pick == 0) {
                        particle->texture = *particle_type_textures[0x198 / 4];
                    } else if (pick == 1) {
                        particle->texture = *particle_type_textures[0x5C / 4];
                    } else if (pick > 1) {
                        particle->texture = particle_type_textures[0x184 / 4][0xA];
                    }
                }
            }
        }
    } else {
        struct DamageRecord *record = moby_damage_record(moby);
        if (record != 0 && record->aim_height > 5.0f) {
            return;
        }
        point_count = moby_random_volume_points(moby, 8, points, mask, 6.0f);
        if (point_count != 0) {
            s32 i;
            for (i = 0; i < point_count; i++) {
                s32 extra_life;
                s32 j;
                vec_sub_ba(&position, &points[i], &moby->position);
                vec_length(&position);
                vec_scale(&position, &position, 0.8f);
                vec_add_ab(&points[i], &position, &moby->position);
                vec_set_length(&offset, &position, 1.0f);
                {
                    f32 d = vec3_dot(&offset, &moby->matrix[2]);
                    extra_life = (s32)(d * d * d * d * d * d * 20.0f);
                }
                for (j = 0; j >= 0; j--) {
                    struct Particle *particle;
                    {
                s32 life = ((rand_int(10, 20) + extra_life) * 5 + 2) / 6;
                    s32 spin = rand_int(-10, 10);
                    particle = particle_spawn_flame(&points[i], &zero_vector, life, 0x808080, spin, 0x40, 0, 0,
                                          63000.004f, 210000.0f,
                                          rand_range(-4.0f, -10.0f) * 0.0004000000189f);
                }
                    if (particle != 0) {
                        if (rand_below(3) != 0) {
                            particle->texture = particle_type_textures[0x16C / 4][4];
                            particle->blend = rand_below(4) != 0 ? 0x44 : 0x48;
                        } else {
                            particle->texture = *particle_type_textures[0x16C / 4];
                            particle->blend = 0x48;
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_004495F0 */
