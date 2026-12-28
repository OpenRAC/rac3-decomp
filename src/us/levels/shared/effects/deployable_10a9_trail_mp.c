#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/shared_weapons_records.h"
#include "structs/effects_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L39_00554120 */
#include "vu0.h"
extern u8 particle_texture_table_mp_us[];
extern u8 *sparkle_textures_mp_us __attribute__((section(".data")));
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 mp_rand_us(void);
extern f32 rand_range_signed_mp_us(f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern s32 rand_below_mp_us(s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct Particle *particle_spawn_fire_smoke_us(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);


/*
 * Spawns the deployable's exhaust: a line of ember particles from the previous position to the
 * current one, thrown along the hero's vector, and early in its life sometimes one extra falling
 * particle.
 */
void deployable_10a9_trail_mp_us(struct Moby *self, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 p;
    struct Deployable10a9Vars *m;
    struct Deployable10a9Owner *h;
    f32 len;
    f32 spd;
    s32 n;
    s32 i;
    s32 life;
    s32 r;
    s32 size;
    s32 col;
    u32 c;
    struct ProjectileSparkTrailRecord *e;
    vu0_q qa, qb;

    from = *a1;
    m = self->pvar;
    to = *a2;
    h = m->ratchet;
    len = vec_length_us(m);
    n = len / 0.1f;
    pos = to;
    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(from));
    __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(to));
    __asm__("vsub.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
    __asm__("sqc2 %1, %0" : "=m"(step) : "j"(qa));
    vec_set_length_us(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        Deployable10a9TrailMpData *g = particle_texture_table_mp_us;
        struct Particle *ee;

        life = rand_range_signed_mp_us(1.0f, 3.0f);
        spd = rand_range_mp_us(0.1f, 0.2f) * NTSC_FRAME_TIME;
        vec_scale_us(&off, h->unk_250, -spd);
        r = rand_int_mp_us(3, 6);
        if (mp_rand_us() & 2) {
            size = 0x40;
            col = 0xFF7F40;
        } else {
            size = 0x60;
            col = 0xFF4040;
        }
        ee = particle_spawn_ember_us(&pos, &off, r, size, col, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(step));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
        if (ee != 0) {
            ee->texture = *g->unk_5C;
            ee->blend = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (m->counter >= 0x3C) {
        return;
    }
    if (rand_below_mp_us(2) != 0) {
        vec_scale_us(&p, m, -0.033333335f);
        vec_jitter_us(&p, 0.10000001f);
        p.z += 0.0500000063f;
        c = 0x7F80DFFF;
        if (rand_below_mp_us(2) != 0) {
            c = 0x7F407FFF;
        }
        e = (struct ProjectileSparkTrailRecord *)particle_spawn_fire_smoke_us(&self->position, &p, c, 0xFF, rand_int_mp_us(10, 20), 0, -1, -1, 0, 94500.0f);
        if (e != 0) {
            *(f32 *)&e->unk_2C = 0.0016666667f;
            e->unk_02 = *sparkle_textures_mp_us;
        }
    }
}
/* localdecomp:end func_L39_00554120 */
