#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x34]; s32 frame; } S_Game;
typedef struct { u8 pad[0xB0]; } S_Rec;

/* declared by functions of L10_00407268.c, which this file was cut from */
extern s32 scene_arc_curve_params_zeldrin;

/* declared by functions of L10_00407750.c, which this file was cut from */
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);

/* localdecomp:start func_L10_004077E0 */
#include "vu0.h"
typedef struct { u8 pad[0x168]; u8 *f168; } SparkTextureLists;
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0xD];
    vu0_v4 pos;
    vu0_v4 org;
} SparkRayParticle;
extern f32 rand_range(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void vec_jitter(void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern s32 rand_below(s32);
extern SparkRayParticle *particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern SparkTextureLists particle_texture_lists_zeldrin;
typedef struct {
    s16 lifeMax;
    s16 lifeMin;
    f32 size;
    f32 alpha;
    f32 speedMax;
    f32 speedMin;
    s32 color0;
    s32 color1;
} SparkSpraySettings;
extern SparkSpraySettings spark_spray_settings_zeldrin __attribute__((section(".sdata")));

/* Sprays 30 moving-ray particles from point 0 of the moby in one random direction with random
   jitter, using the settings at `spark_spray_settings_zeldrin`. */
void moby_spark_spray(void *moby) {
    vu0_v4 origin;
    vu0_v4 start;
    vu0_v4 velocity;
    vu0_v4 direction;
    SparkRayParticle *particle;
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
            particle->b2 = particle_texture_lists_zeldrin.f168[rand_below(2)];
            particle->org = start;
            vec_set_length(&velocity, &velocity, spark_spray_settings_zeldrin.size);
            vec_add_ab(&particle->pos, &start, &velocity);
            particle->pos.w = spark_spray_settings_zeldrin.alpha;
            particle->org.w = 1.0f;
        }
    }
}
/* localdecomp:end func_L10_004077E0 */
