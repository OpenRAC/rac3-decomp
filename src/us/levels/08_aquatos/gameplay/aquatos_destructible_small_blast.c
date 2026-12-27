#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_003BB948 */
#include "vu0.h"

typedef vu0_v4 SmokeVectorAquatos;
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ SmokeVectorAquatos pos;
    /* 0x20 */ char unk_20[4];
    /* 0x24 */ char *classdata;
    /* 0x28 */ float unk_28;
    /* 0x2C */ float scale;
} SmokeSourceMobyAquatos;
extern s32 rand_below_us(s32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_range_us(f32, f32);
extern void *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);


/* Throws 35 large smoke puffs around a broken object, sized by its scale. */
void breakable_large_smoke_puffs_aquatos_us(SmokeSourceMobyAquatos *m, f32 spread, f32 height) {
    SmokeVectorAquatos point, velocity, center;
    f32 scale;
    s32 i = 0;
    s32 random;

    scale = m->scale / ((DestructibleBurstMobyClassdata *)m->classdata)->unk_24;
    qzero(&center);
    center.z += scale * height;
    vec_add_ab(&center, &m->pos, &center);
    do {
        random = rand_below_us(50);
        qzero(&point);
        vec_jitter_us(&point, scale * spread);
        vec_add_ab(&point, &center, &point);
        qzero(&velocity);
        vec_jitter_us(&velocity, 0.0033333336f);
        velocity.z += rand_range_us(0.0f, 0.008333334f);
        particle_spawn_smoke_puff(&point, &velocity, 0x70507080, 0, rand_below_us(150) + 150,
                          (s32)(scale * (random + 100)), (s32)(scale * (random + 220)), i < 21);
        i++;
    } while (i < 35);
}
/* localdecomp:end func_L08_003BB948 */
