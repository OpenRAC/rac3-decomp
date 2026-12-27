#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_ui_records.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003E0870 */
extern vu0_v4 camera_transform_us;
extern u8 particle_type_textures_us[];
extern f32 materialize_fx_color1_camera_pull_us, materialize_fx_color2_camera_pull_us;


__asm__(".extern D_L01_001DF610, 4");
__asm__(".extern D_L01_001DF614, 4");
/*
 * Spawns one sparkle particle on each of a moby's collision spheres or capsules, pushed toward the
 * camera, and updates the measured height and radius in vars. color1 sparkles are used at random
 * when both colors are set. Returns 1, or 0 if the moby has no shapes.
 */
s32 materialize_fx_sparkle_moby_us(struct DeathListRecord *self, struct MaterializeFxRecord *vars, vu0_q *velocity, s32 color1, s32 color2)
{
    extern s32 moby_shadow_shapes_build_to_us(u8 *, s32);
    extern u8 random_next_us(void);
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_set_length_us(vu0_q *, vu0_q *, f32);
    extern f32 rand_range_signed_us(f32, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_int_us(s32, s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 dist2_xy(void *, void *);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    vu0_v4 first, second, position, offset, delta, center;
    MaterializeShapeBound *bound;
    MaterializeFxSparkleMobyParticleTextures *pg;
    f32 max_radius, max_height, radius, pull, size, d, r;
    s32 count, left, special, spin, life;
    struct Particle *particle;
    count = moby_shadow_shapes_build_to_us(self, 0);
    if (count) {
    /* The collision query writes its bound records into the EE scratchpad. */
    bound = (MaterializeShapeBound *)0x70000000;
    center = self->bounds;
    max_radius = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    pg = particle_type_textures_us;
    left = count;
    do {
        if (color1 && (!color2 || (random_next_us() & 1))) {
            special = 1;
            radius = bound->radius * 1.25f;
            pull = materialize_fx_color1_camera_pull_us;
        } else {
            special = 0;
            radius = bound->radius;
            pull = materialize_fx_color2_camera_pull_us;
        }
        if (bound->kind == 0.0f) {
            position = *(vu0_v4 *)bound;
            position.w = 1.0f;
            rand_direction_us(&offset, 0.0f, radius);
            vec_add_ab(&position, &position, &offset);
            vec_sub_ab(&delta, &camera_transform_us, &position);
            vec_set_length_us((vu0_q *)&delta, (vu0_q *)&delta, pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(0.7f, 1.0f) * bound->radius;
            if (special) {
                particle = particle_spawn_sprite_us(&position, velocity, (rand_int_us(10, 15)), color1, spin, 0x30, 0x30, size * 6.0f * 210000.0f,
                    2100.0f, -0.000833333354f, 0);
                if (particle) {
                    particle->blend = 0x41;
                    particle->texture = *pg->unk_D4;
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite_us(&position, velocity, (rand_int_us(10, 15)), color2, spin, 0x30, 0x30, size * 5.0f * 210000.0f,
                    4200.0f, 0.000833333354f, 0);
                if (particle) particle->texture = *pg->unk_D4;
            }
            d = dist2_xy(bound, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z - center.z) + r;
            if (max_height < d) max_height = d;
        } else {
            first = *(vu0_v4 *)bound;
            second = *(vu0_v4 *)&bound->x2;
            first.w = 1.0f;
            second.w = 1.0f;
            vec3_lerp_us(&position, &first, &second, rand_range_us(0.0f, 1.0f));
            rand_direction_us(&delta, 0.0f, radius);
            vec_add_ab(&position, &position, &delta);
            vec_sub_ab(&delta, &camera_transform_us, &position);
            vec_set_length_us((vu0_q *)&delta, (vu0_q *)&delta, pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed_us(2.0f, 5.0f);
            size = rand_range_us(0.7f, 1.0f) * bound->radius;
            if (special) {
                particle = particle_spawn_sprite_us(&position, velocity, (rand_int_us(10, 15)), color1, spin, 0x30, 0x30, size * 6.0f * 210000.0f,
                    2100.0f, -0.000833333354f, 0);
                if (particle) {
                    particle->blend = 0x41;
                    particle->texture = *pg->unk_D4;
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite_us(&position, velocity, (rand_int_us(10, 15)), color2, spin, 0x30, 0x30, size * 5.0f * 210000.0f,
                    4200.0f, 0.000833333354f, 0);
                if (particle) particle->texture = *pg->unk_D4;
            }
            d = dist2_xy(bound, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z - center.z) + r;
            if (max_height < d) max_height = d;
            d = dist2_xy(&bound->x2, &center);
            r = bound->radius;
            d += r * r;
            if (max_radius < d) max_radius = d;
            d = fabs_asm(bound->z2 - center.z) + r;
            if (max_height < d) max_height = d;
        }
        ++bound;
    } while (--left);
    }
    vars->max_height = max_height;
    vars->unk_14 = sqrt_asm(max_radius);
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E0870 */
