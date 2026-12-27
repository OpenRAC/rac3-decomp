#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_00221098.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_003E25B8 */
extern vu0_v4 camera_transform;
extern u8 particle_type_textures[];
extern f32 materialize_fx_color1_camera_pull, materialize_fx_color2_camera_pull;


__asm__(".extern D_L01_001DF5D0, 4");
__asm__(".extern D_L01_001DF5D4, 4");
/*
 * Spawns one sparkle particle on each of a moby's collision spheres or capsules, pushed toward the
 * camera, and updates the measured height and radius in vars. color1 sparkles are used at random
 * when both colors are set. Returns 1, or 0 if the moby has no shapes.
 */
s32 materialize_fx_sparkle_moby(struct Moby *moby, struct MaterializeFxRecord *vars, vu0_q *velocity, s32 color1, s32 color2)
{
    extern s32 moby_shadow_shapes_build_to(struct Moby *, s32);
    extern u8 random_next(void);
    extern void rand_direction(void *, f32, f32);
    extern void vec_set_length(vu0_q *, vu0_q *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern f32 rand_range(f32, f32);
    extern s32 rand_int(s32, s32);
    extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
    extern f32 dist2_xy(void *, void *);
    extern void vec3_lerp(void *, void *, void *, f32);
    vu0_v4 first, second, position, offset, delta, center;
    MaterializeShapeBound *shape;
    MaterializeFxSparkleMobyParticleTextures *particle_textures;
    f32 max_radius_sq, max_height, radius, camera_pull, particle_size, extent, shape_radius;
    s32 count, left, use_color1, spin, unused_life;
    struct Particle *particle;
    count = moby_shadow_shapes_build_to(moby, 0);
    if (count) {
    /* The collision query writes its bound records into the EE scratchpad. */
    shape = (MaterializeShapeBound *)0x70000000;
    center = moby->position;
    max_radius_sq = 0.010000000707805f;
    max_height = 0.1f;
    if (count > 0) {
    particle_textures = particle_type_textures;
    left = count;
    do {
        if (color1 && (!color2 || (random_next() & 1))) {
            use_color1 = 1;
            radius = shape->radius * 1.25f;
            camera_pull = materialize_fx_color1_camera_pull;
        } else {
            use_color1 = 0;
            radius = shape->radius;
            camera_pull = materialize_fx_color2_camera_pull;
        }
        if (shape->kind == 0.0f) {
            position = *(vu0_v4 *)shape;
            position.w = 1.0f;
            rand_direction(&offset, 0.0f, radius);
            vec_add_ab(&position, &position, &offset);
            vec_sub_ab(&delta, &camera_transform, &position);
            vec_set_length((vu0_q *)&delta, (vu0_q *)&delta, camera_pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed(2.0f, 5.0f);
            particle_size = rand_range(0.7f, 1.0f) * shape->radius;
            if (use_color1) {
                particle = particle_spawn_sprite(&position, velocity, (rand_int(10, 15) * 5 + 2) / 6, color1, spin, 0x30, 0x30, particle_size * 6.0f * 210000.0f,
                    2100.0f, -0.0012000000569969416f, 0);
                if (particle) {
                    particle->blend = 0x41;
                    particle->texture = *particle_textures->unk_D4;
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite(&position, velocity, (rand_int(10, 15) * 5 + 2) / 6, color2, spin, 0x30, 0x30, particle_size * 5.0f * 210000.0f,
                    4200.0f, 0.0012000000569969416f, 0);
                if (particle) particle->texture = *particle_textures->unk_D4;
            }
            extent = dist2_xy(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        } else {
            first = *(vu0_v4 *)shape;
            second = *(vu0_v4 *)&shape->x2;
            first.w = 1.0f;
            second.w = 1.0f;
            vec3_lerp(&position, &first, &second, rand_range(0.0f, 1.0f));
            rand_direction(&delta, 0.0f, radius);
            vec_add_ab(&position, &position, &delta);
            vec_sub_ab(&delta, &camera_transform, &position);
            vec_set_length((vu0_q *)&delta, (vu0_q *)&delta, camera_pull);
            vec_add_ab(&position, &position, &delta);
            spin = (s32)rand_range_signed(2.0f, 5.0f);
            particle_size = rand_range(0.7f, 1.0f) * shape->radius;
            if (use_color1) {
                particle = particle_spawn_sprite(&position, velocity, (rand_int(10, 15) * 5 + 2) / 6, color1, spin, 0x30, 0x30, particle_size * 6.0f * 210000.0f,
                    2100.0f, -0.0012000000569969416f, 0);
                if (particle) {
                    particle->blend = 0x41;
                    particle->texture = *particle_textures->unk_D4;
                }
            } else {
                spin *= -2;
                particle = particle_spawn_sprite(&position, velocity, (rand_int(10, 15) * 5 + 2) / 6, color2, spin, 0x30, 0x30, particle_size * 5.0f * 210000.0f,
                    4200.0f, 0.0012000000569969416f, 0);
                if (particle) particle->texture = *particle_textures->unk_D4;
            }
            extent = dist2_xy(shape, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
            extent = dist2_xy(&shape->x2, &center);
            shape_radius = shape->radius;
            extent += shape_radius * shape_radius;
            if (max_radius_sq < extent) max_radius_sq = extent;
            extent = fabs_asm(shape->z2 - center.z) + shape_radius;
            if (max_height < extent) max_height = extent;
        }
        ++shape;
    } while (--left);
    }
    vars->max_height = max_height;
    vars->unk_14 = sqrt_asm(max_radius_sq);
    return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003E25B8 */
