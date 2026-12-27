#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_10.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/moby_types.h"
#include "structs/particle.h"

extern void moby_point_position_us(void *, s32, void *);
extern void vec_jitter_us(void *, f32);

/* localdecomp:start func_L10_00404488 */
#include "vu0.h"
extern f32 rand_range_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_moving_ray(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern struct ParticleTextureLists particle_texture_lists_zeldrin_us;
extern SparkSpraySettings D_L10_001D6CE8_00404488 __attribute__((section(".sdata")));

/* Sprays 30 moving-ray particles from point 0 of the moby in one random direction with random
   jitter, using the settings at `spark_spray_settings_zeldrin`. */
void moby_spark_spray_us(void *obj) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    vu0_v4 v3;
    struct Particle *r;
    s32 i;
    s32 n;
    f32 sp;

    sp = rand_range_us(D_L10_001D6CE8_00404488.speedMin, D_L10_001D6CE8_00404488.speedMax) * 0.016666668f;
    if (obj == 0) {
        return;
    }
    moby_point_position_us(obj, 0, &v0);
    qzero(&v1);
    vec_jitter_us(&v1, 0.2f);
    v1.z *= 0.25f;
    v3 = v1;
    vec_add_ab(&v1, &v0, &v1);
    for (i = 29; i >= 0; i--) {
        qzero(&v2);
        vec_set_length_us(&v2, &v3, sp);
        vec_jitter_us(&v2, 0.0033333337f);
        n = rand_int_us(D_L10_001D6CE8_00404488.lifeMin, D_L10_001D6CE8_00404488.lifeMax);
        r = particle_spawn_moving_ray(&v1, &v2, n, D_L10_001D6CE8_00404488.alpha, 1.0f, D_L10_001D6CE8_00404488.size, 1.0f,
                              D_L10_001D6CE8_00404488.color0, D_L10_001D6CE8_00404488.color1, n, 0);
        if (r != 0) {
            r->texture = particle_texture_lists_zeldrin_us.unk_168[rand_below_us(2)];
            r->data.moving_ray.tail = v1;
            vec_set_length_us(&v2, &v2, D_L10_001D6CE8_00404488.size);
            vec_add_ab(&r->position, &v1, &v2);
            r->position.w = D_L10_001D6CE8_00404488.alpha;
            r->data.moving_ray.tail.w = 1.0f;
        }
    }
}
/* localdecomp:end func_L10_00404488 */
