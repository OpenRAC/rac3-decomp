#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_effects_records.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L39_00554A70 */
#include "vu0.h"
extern u8 particle_texture_table[];
extern u8 *sparkle_textures __attribute__((section(".data")));
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern void vec_jitter(void *, f32);
extern s32 mp_rand(void);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_int_mp(s32, s32);
extern s32 rand_below_mp(s32);
extern struct Deployable10a9TrailParticle *particle_spawn_ember(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct Deployable10a9TrailParticle *particle_spawn_with_velocity_mp(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);


/*
 * Spawns the deployable's exhaust: a line of ember particles from the previous position to the
 * current one, thrown along the hero's vector, and early in its life sometimes one extra falling
 * particle.
 */
void deployable_10a9_trail_mp(struct Moby *moby, vu0_v4 *current_pos, vu0_v4 *previous_pos) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 velocity;
    vu0_v4 pos;
    vu0_v4 spacing;
    vu0_v4 p;
    struct Deployable10a9Vars *pvars;
    struct MpHero *ratchet;
    f32 speed;
    f32 drift;
    s32 count;
    s32 i;
    s32 life;
    s32 r;
    s32 size;
    s32 color;
    u32 c;
    struct Deployable10a9TrailParticle *particle;
    vu0_q qa, qb;

    from = *current_pos;
    pvars = moby->pvar;
    to = *previous_pos;
    ratchet = pvars->ratchet;
    speed = vec_length(pvars);
    count = speed / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(spacing) : "j"(qa));
    vec_set_length(&spacing, &spacing, speed / (f32)count);
    for (i = 0; i < count; i++) {
        Deployable10a9TrailMpData *g = particle_texture_table;

        life = rand_range_signed_mp(1.0f, 3.0f);
        drift = rand_range_mp(0.1f, 0.2f) * 0.020000001f;
        vec_scale(&velocity, &ratchet->gravity_dir, -drift);
        r = rand_int_mp(3, 6);
        if (mp_rand() & 2) {
            size = 0x40;
            color = 0xFF7F40;
        } else {
            size = 0x60;
            color = 0xFF4040;
        }
        particle = particle_spawn_ember(&pos, &velocity, (r * 5 + 2) / 6, size, color, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(spacing));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (particle != 0) {
            particle->texture = *g->unk_5C;
            particle->blend = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (pvars->counter >= 0x32) {
        return;
    }
    if (rand_below_mp(2) != 0) {
        vec_scale(&p, pvars, -0.040000003f);
        vec_jitter(&p, 0.120000005f);
        p.z += 0.060000002f;
        c = 0x7F80DFFF;
        if (rand_below_mp(2) != 0) {
            c = 0x7F407FFF;
        }
        particle = particle_spawn_with_velocity_mp(&moby->position, &p, c, 0xFF, rand_int_mp(8, 0x11), 0, -1, -1, 0, 94500.0f);
        if (particle != 0) {
            *(f32 *)&particle->unk_2C = 0.0024f;
            particle->texture = *sparkle_textures;
        }
    }
}
/* localdecomp:end func_L39_00554A70 */
