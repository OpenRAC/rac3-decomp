#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/particle.h"
#include "structs/shared_weapons_records.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L01_0037B2C8 */
extern u8 D_L01_00221118_0037B2C8[];
extern vu0_v4 hero_gravity_down_us;
extern u8 *D_L01_002211EC_0037B2C8 __attribute__((section(".data")));
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_jitter_us(void *, f32);
extern s32 random_next_us(void);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern s32 rand_below_us(s32);
extern Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *particle_spawn_fire_puff_us(void *, void *, u32, s32, s32, s32, s32, s32, s32, f32);


/* Sparks from an unfolding Holo Shield. Emission timing uses native 60 Hz frame counts. */
void holo_unfold_sparks_us(struct Moby *self, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 off;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 p;
    struct HoloVars *m;
    f32 len;
    f32 spd;
    s32 n;
    s32 i;
    s32 life;
    s32 r;
    s32 size;
    s32 col;
    u32 c;
    struct DiscBladeSmokeParticle *e;

    from = *a1;
    m = self->pvar;
    to = *a2;
    len = vec_length_us(m);
    n = len / 0.1f;
    pos = to;
    vec_sub_ab(&step, &from, &to);
    vec_set_length_us(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        Particle *spark;
        HoloUnfoldSparksTextures *g = D_L01_00221118_0037B2C8;

        life = rand_range_signed_us(1.0f, 3.0f);
        spd = rand_range_us(0.1f, 0.2f);
        vec_scale_us(&off, &hero_gravity_down_us, -(spd * NTSC_FRAME_TIME));
        r = rand_int_us(3, 6);
        if (random_next_us() & 2) {
            size = 0x40;
            col = 0xFF7F40;
        } else {
            size = 0x60;
            col = 0xFF4040;
        }
        spark = particle_spawn_ember_us(&pos, &off, r, size, col, life, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (spark != 0) {
            spark->texture = *g->unk_5C;
            spark->blend = size == 0x40 ? 0x48 : 0x44;
        }
    }
    if (m->n_c >= 0x3C) {
        return;
    }
    if (rand_below_us(2) != 0) {
        vec_scale_us(&p, m, -0.0333333351f);
        vec_jitter_us(&p, 0.100000009f);
        p.z += 0.0500000045f;
        c = 0x7F80DFFF;
        if (rand_below_us(2) != 0) {
            c = 0x7F407FFF;
        }
        e = (struct DiscBladeSmokeParticle *)particle_spawn_fire_puff_us(&self->position, &p, c, 0xFF, rand_int_us(10, 20), 0, -1, -1, 0, 94500.0f);
        if (e != 0) {
            *(f32 *)&e->unk_2C = 0.00166666671f;
            e->texture = *D_L01_002211EC_0037B2C8;
        }
    }
}
/* localdecomp:end func_L01_0037B2C8 */
