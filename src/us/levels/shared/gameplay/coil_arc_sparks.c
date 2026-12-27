#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"

/* localdecomp:start func_L01_0030BC80 */
/*
 * The sparks where a Plasma Storm arc strikes its target, count pairs of a coloured spark and a
 * white one flying out of direction in a cone of +-90 degrees.
 */
void coil_arc_sparks_us(f32 *position, f32 *direction, s32 count, u32 colour) {
    extern f32 rand_range_us(f32,f32);
    extern s32 rand_below_us(s32);
    extern void mat3_from_euler_vu0_us(void *,void *);
    extern void vec_rotate_by_matrix_us(void *,void *,void *);
    extern void vec_set_length_us(f32 *,f32 *,f32);
    extern f32 rand_range_signed_us(f32,f32);
    extern s32 random_next_us(void);
    extern struct Particle *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    vu0_v4 velocity;
    vu0_v4 original;
    vu0_v4 angles;
    vu0_v4 matrix[3];
    f32 size;
    s32 sign;
    s32 i;
    struct Particle *particle;

    for (i = 0; i < count; i++) {
        size = rand_range_us(1.75f, 2.0f);
        sign = rand_below_us(2);
        if (!sign) sign--;
        angles.w = 0.0f;
        angles.y = rand_range_us(-1.5707964f, 1.5707964f);
        angles.x = rand_range_us(-1.5707964f, 1.5707964f);
        angles.z = rand_range_us(-1.5707964f, 1.5707964f);
        mat3_from_euler_vu0_us(matrix, &angles);
        vec_rotate_by_matrix_us(&velocity, direction, matrix);
        vec_set_length_us((f32 *)&velocity, (f32 *)&velocity, 0.05f);
        velocity.z += 0.05f;
        *(vu0_q *)&original = *(vu0_q *)position;
        position[0] += rand_range_signed_us(0.0f, 0.15f);
        position[1] += rand_range_signed_us(0.0f, 0.15f);
        position[2] += rand_range_signed_us(0.0f, 0.15f);
        /* both halves of this coin toss spawn the same pair (retail keeps only the andi) */
        if (random_next_us() % 2) {
            particle = particle_spawn_sparkle(position, 60, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.00200000009f, 1);
            if (particle) particle->draw_range = 116;
            particle = particle_spawn_sparkle(position, 60, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.00200000009f, 1);
            if (particle) particle->draw_range = 116;
        } else {
            particle = particle_spawn_sparkle(position, 60, size * 0.1f, size, colour | 0x4F000000, 0, sign, &velocity, 0.00200000009f, 1);
            if (particle) particle->draw_range = 116;
            particle = particle_spawn_sparkle(position, 60, size * 0.07f, size * 0.7f, 0x7FFFFFFF, 1, -sign, &velocity, 0.00200000009f, 1);
            if (particle) particle->draw_range = 116;
        }
    }
}
/* localdecomp:end func_L01_0030BC80 */
