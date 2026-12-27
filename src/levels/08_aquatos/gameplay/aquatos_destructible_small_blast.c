#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L08_003BD8A0 */
#include "vu0.h"

typedef struct DestructibleClassView {
    u8 pad0[0x24];
    f32 unk_24;
} DestructibleClassView;


extern void vec_jitter(void *, f32);
extern void vec_scale(void *, void *, f32);
extern void moby_play_sound(s32, s32, u8 *);
extern f32 rand_range(f32, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Spawns one small explosion at a random spot below the moby, lower for a larger frame number,
   and plays the moby's first sound. */
void aquatos_destructible_small_blast(struct Moby *moby, s32 frame) {
    vu0_v4 position;
    vu0_v4 offset;
    f32 scale;

    scale = moby->scale / ((struct DestructibleClassView *)moby->pclass)->unk_24;
    qzero(&offset);
    vec_jitter(&offset, 0.3f);
    offset.z = (f32)frame * -0.035f + -0.9f;
    vec_scale(&offset, &offset, scale);
    vec_add_ba(&position, &moby->position, &offset);
    moby_play_sound(0, 0, (u8 *)moby);
    explosion_spawn(&position, 0, 0, 0, 0, 2, 5, 0, scale * 0.2f + rand_range(0.0f, 0.3f), 0.0f, 0.0f, 0.0f,
        0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x40707F, 0x3070, 0, 0, 0, 0, 0x7F60A0FF, 0x28403000, 0, 0);
}
/* localdecomp:end func_L08_003BD8A0 */

/* localdecomp:start func_L08_003BDA50 */
#include "vu0.h"

typedef vu0_v4 V_003BDA50;
typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ V_003BDA50 pos;
    /* 0x20 */ char unk_20[4];
    /* 0x24 */ char *classdata;
    /* 0x28 */ float unk_28;
    /* 0x2C */ float scale;
} DestructibleBurstMoby;
extern s32 rand_below(s32);
extern void *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);


/* Throws 35 particles from random points around a spot above the moby; spread and height are
   scaled by the moby's size. */
void aquatos_destructible_debris_burst(DestructibleBurstMoby *moby, f32 spread, f32 height) {
    V_003BDA50 position, velocity, center;
    f32 scale;
    s32 i = 0;
    s32 size_jitter;

    scale = moby->scale / ((DestructibleBurstMobyClassdata *)moby->classdata)->unk_24;
    qzero(&center);
    center.z += scale * height;
    vec_add_ab(&center, &moby->pos, &center);
    do {
        size_jitter = rand_below(50);
        qzero(&position);
        vec_jitter(&position, scale * spread);
        vec_add_ab(&position, &center, &position);
        qzero(&velocity);
        vec_jitter(&velocity, 0.004f);
        velocity.z += rand_range(0.0f, 0.010000001f);
        particle_spawn_smoke_puff(&position, &velocity, 0x70507080, 0, rand_below(125) + 125,
                          (s32)(scale * (size_jitter + 100)), (s32)(scale * (size_jitter + 220)), i < 21);
        i++;
    } while (i < 35);
}
/* localdecomp:end func_L08_003BDA50 */
