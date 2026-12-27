#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/particle.h"


/* localdecomp:start func_L01_0038E930 */
extern u8 *particle_type_textures_us[];
/* Emits the flying blob's trail for one frame: three sprite particles drifting off it and, one
   time in three, a falling spark. */
void infecto_bomb_particles_us(u8 *obj) {
    extern void rand_direction_us(void *, f32, f32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern s32 rand_int_us(s32, s32);
    extern s32 rand_below_us(s32);
    extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void gravity_up(void *, void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern void particle_spawn_spark_us(void *, void *, u32, f32, f32);
    vu0_v4 position, velocity, offset, normal;
    s32 i, j, k;
    struct Particle *particle;
    for (i = 0; i < 1; i++) {
        rand_direction_us(&velocity, 0.035f, 0.05f);
        vec_scale_us(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        /* BUG: the limits are the wrong way round, so this is always -1; 3 times in this
           function. */
        particle = particle_spawn_sprite_us(&position, &velocity, (rand_int_us(10, 30)), 0x5A182,
                     rand_int_us(-1, -3), 0x20, 0, 94500.0f, 199500.0f, 0.00666666683f, 0);
        if (particle) {
            particle->blend = rand_below_us(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures_us[0x5C / 4];
        }
    }
    for (j = 0; j < 1; j++) {
        rand_direction_us(&velocity, 0.01f, 0.04f);
        vec_scale_us(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        particle = particle_spawn_sprite_us(&position, &velocity, (rand_int_us(10, 30)), 0x5A182,
                     rand_int_us(-1, -3), 0x20, 0, 73500.0f, 52500.0f, 0.00666666683f, 0);
        if (particle) {
            particle->blend = rand_below_us(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures_us[0x1A4 / 4];
        }
    }
    for (k = 0; k < 1; k++) {
        rand_direction_us(&velocity, 0.01f, 0.03f);
        vec_scale_us(&offset.x, &velocity.x, 10.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        particle = particle_spawn_sprite_us(&position, &velocity, (rand_int_us(10, 30)), 0x5A182,
                     rand_int_us(-1, -3), 0x20, 0, 73500.0f, 31500.001953125f, 0.00666666683f, 0);
        if (particle) {
            particle->blend = rand_below_us(2) ? 0x48 : 0x44;
            particle->texture = *particle_type_textures_us[0x88 / 4];
        }
    }
    if (rand_below_us(3) == 0) {
        rand_direction_us(&velocity, 0.01f, 0.03f);
        vec_scale_us(&offset.x, &velocity.x, 20.0f);
        vec_add_ab(&position, &offset, obj + 0x10);
        gravity_up(obj + 0x10, &normal);
        vec_set_length_us(&normal, &normal, -rand_range_us(0.01f, 0.05f));
        particle_spawn_spark_us(&position, &normal, 0x4005A182, -1.0f, -0.00277777785f);
    }
}
/* localdecomp:end func_L01_0038E930 */
