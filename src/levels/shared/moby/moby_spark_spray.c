#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/particle.h"


/* declared by functions of L10_00407268.c, which this file was cut from */

/* declared by functions of L10_00407750.c, which this file was cut from */
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);

/* localdecomp:start func_L10_004077E0 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern struct Particle *particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern struct ParticleTextureLists particle_texture_lists_zeldrin;
extern SparkSpraySettings spark_spray_settings_zeldrin __attribute__((section(".sdata")));

/* Sprays 30 moving-ray particles from point 0 of the moby in one random direction with random
   jitter, using the settings at `spark_spray_settings_zeldrin`. */
void moby_spark_spray(struct Moby *moby) {
    vu0_v4 origin;
    vu0_v4 start;
    vu0_v4 velocity;
    vu0_v4 direction;
    struct Particle *particle;
    s32 i;
    s32 life;
    f32 speed;

    speed = rand_range(spark_spray_settings_zeldrin.speedMin, spark_spray_settings_zeldrin.speedMax) * 0.020000001f;
    if (moby == 0) {
        return;
    }
    moby_point_position(moby, 0, &origin);
    qzero(&start);
    vec_jitter(&start, 0.2f);
    start.z *= 0.25f;
    direction = start;
    vec_add_ab(&start, &origin, &start);
    for (i = 29; i >= 0; i--) {
        qzero(&velocity);
        vec_set_length(&velocity, &direction, speed);
        vec_jitter(&velocity, 0.004f);
        life = (rand_int(spark_spray_settings_zeldrin.lifeMin, spark_spray_settings_zeldrin.lifeMax) * 5 + 2) / 6;
        particle = particle_spawn_moving_ray(&start, &velocity, life, spark_spray_settings_zeldrin.alpha, 1.0f, spark_spray_settings_zeldrin.size, 1.0f,
                              spark_spray_settings_zeldrin.color0, spark_spray_settings_zeldrin.color1, life, 0);
        if (particle != 0) {
            particle->texture = particle_texture_lists_zeldrin.unk_168[rand_below(2)];
            particle->data.moving_ray.tail = start;
            vec_set_length(&velocity, &velocity, spark_spray_settings_zeldrin.size);
            vec_add_ab(&particle->position, &start, &velocity);
            particle->position.w = spark_spray_settings_zeldrin.alpha;
            particle->data.moving_ray.tail.w = 1.0f;
        }
    }
}
/* localdecomp:end func_L10_004077E0 */
