#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/projectile_trail_free.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_0051CC68 */
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void particle_free(void *);
extern void vec_set_length(void *, void *, f32);
extern struct Particle *particle_spawn_spark_mp(void *, void *, s32, s32, f32);
extern struct Particle *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, s32, s32);

/* Frees the projectile's 17 trail particles. When sparks is nonzero it also throws five sparks;
   it always adds three smoke puffs at the moby. */
void projectile_trail_free(struct Moby *moby, s32 sparks) {
    u8 **trail_slot;
    s32 i = 16, j, color, sign;
    TrailSparkVector tmp;
    s32 baseColor;
    struct Particle *puff;
    SmokeData *puff_data;

    trail_slot = (u8 **)((u8 *)moby->pvar + 0x1C);
    for (; i >= 0; i--, trail_slot++) {
        if (*trail_slot) particle_free(*trail_slot);
        *trail_slot = 0;
    }
    if (sparks) {
        TrailSparkVector random;
        f32 *velocity = random.velocity;
        for (i = 4; i >= 0; i--) {
            random.q = 0;
            random.velocity[0] = rand_range_mp(-1.0f, 1.0f);
            random.velocity[1] = rand_range_mp(-1.0f, 1.0f);
            random.velocity[2] = rand_range_mp(-1.0f, 1.0f);
            tmp.q = random.q;
            vec_set_length(velocity, &tmp, rand_range_mp(0.060000002f, 0.120000005f));
            particle_spawn_spark_mp(&moby->position, velocity, 0x7F2F4F6F, rand_int_mp(8, 12), 35000.0f);
        }
    }
    j = 2;
    baseColor = 0x606060;
    for (;  j >= 0; j--) {
        color = (rand_int_mp(32, 128) << 24) | baseColor;
        sign = rand_below_mp(2) ? -1 : 1;
        tmp.q = 0;
        tmp.velocity[2] = 1.0f;
        tmp.velocity[3] = 1.0f;
        tmp.velocity[2] = rand_range_mp(0.01f, 0.025f) * 1.2f;
        puff = particle_spawn_smoke(&moby->position, 0.2f, 1.0f, 1.02f, 140000.0f, sign, &tmp, color, 0);
        if (puff) {
            puff_data = &puff->data.smoke;
            puff->timer = (rand_int_mp(50, 80) * 5 + 2) / 6;
            puff_data->state = 2;
            puff_data->alpha = color >> 24;
            puff_data->fade_frames = puff->timer;
            if (rand_below_mp(2)) puff->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L39_0051CC68 */
