#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"

/*
 * NTSC-U version of `particle_spawn_warm_spark` in
 * src/levels/shared/particles/particle_update_fire_puff.c: life 252 ticks (60 Hz) for PAL's 210.
 */
/* localdecomp:start func_L01_00464068 */
#include "vu0.h"
extern u8 *particle_warm_spark_textures_us[];
extern Particle *particle_alloc(s32);
extern f32 rand_range_us(f32, f32);
extern u8 random_next_us(void);
extern void mat4_from_mat3_us(void *, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);

/* Spawns a type-0x1C particle near a position with a small random offset and a random warm tint.
   With an orientation it is thrown along that frame's x axis at speed spread, otherwise in a
   random horizontal direction. */
void particle_spawn_warm_spark_us(void *position, void *orientation, f32 spread) {
    vu0_v4 transformed, delta, velocity;
    vu0_v4 matrix[4];
    Particle *particle = particle_alloc(0x1C);
    WarmSparkData *data;
    s32 r, g, b;
    if (particle) {
        f32 low = -0.03f;
        data = &particle->data.warm_spark;
        delta.x = rand_range_us(low, 0.03f);
        delta.y = rand_range_us(low, 0.03f);
        delta.z = 0;
        if (orientation) {
            mat4_from_mat3_us(matrix, orientation);
            vec4_transform_us(&transformed, &delta, matrix);
            vec_add_ba(&particle->position, &transformed, position);
        } else {
            vec_add_ba(&particle->position, &delta, position);
        }
        particle->position.z -= 0.05f;
        /* The divisor sign does not change the remainder. */
        r = random_next_us() % -96;
        if (!r) r = 1;
        g = (random_next_us() % r) % 64;
        if (!g) g = 1;
        b = (random_next_us() % g) % 48;
        particle->color = (r + 143) | ((g + 143) << 8) | ((b + 111) << 16);
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *particle_warm_spark_textures_us[0];
        data->alpha = rand_range_us(0.0f, 0.0223456006f) + 0.00001f;
        particle->size = rand_range_us(10080.0f, 19950.0f);
        data->spin_phase = 0;
        particle->timer = 252;
        data->alpha_step = 1.0f;
        qzero(&velocity);
        if (orientation) {
            velocity.x = spread;
            velocity.z = -0.0025f;
            vec_rotate_by_matrix_us(&data->velocity, &velocity, orientation);
        } else {
            data->velocity.x = rand_range_us(-spread, spread);
            data->velocity.y = rand_range_us(-spread, spread);
            data->velocity.z = -0.0025f;
        }
    }
}
/* localdecomp:end func_L01_00464068 */
