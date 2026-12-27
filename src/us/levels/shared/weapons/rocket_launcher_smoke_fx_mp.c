#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

/*
 * NTSC-U version of `rocket_launcher_smoke_fx_mp`. Constants changed from PAL to NTSC-U: 7 -> 8;
 * 0.12 -> 0.1.
 */
/* localdecomp:start func_L39_00548548 */
#include "vu0.h"
extern void fast_subtract_rotations_cf(void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 rand_below_mp_us(s32);
extern struct RocketLauncherSmokeParticle *particle_spawn_smoke_us(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* When the moby's byte at 0xBC is set, spawns four short-lived smoke particles with
 * particle_spawn_smoke and three more of decreasing size at a point ahead of it along its direction
 * vectors. */
void rocket_launcher_smoke_fx_mp_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 vel;
    s32 i;
    s32 j;
    s32 k;
    s32 life;
    f32 size;

    if (self->class_byte == 0) {
        return;
    }
    fast_subtract_rotations_cf(&self->class_byte);
    vec_scale_us(&pos, &self->matrix[1], 0.1f);
    vec_add_ba(&pos, &pos, &self->position);
    vec_scale_us(&off, self->matrix, 0.275f);
    vec_add_ab(&pos, &pos, &off);
    vec_scale_us(&vel, &self->matrix[1], 0.100000009f);
    for (i = 0; i < 4; i++) {
        struct RocketLauncherSmokeParticle *p;
        k = rand_below_mp_us(0x10);
        if (rand_below_mp_us(2) != 0) {
            k = -k;
        }
        p = particle_spawn_smoke_us(&pos, 0.04f, 1.0f, 0.9f, k, &vel, 52500.0f, 0x7F204080, 0);
        if (p != 0) {
            struct RocketLauncherSmokeParticleData *t = (u8 *)p + 0x20;
            p->life = 8;
            p->unk_09 = ((self->draw_dist >> 5) << 4) + 4;
            t->unk_04 = 2;
            t->unk_0A = 0x7F;
            t->life = p->life;
        }
    }
    k = 0x10;
    size = 15750.001f;
    life = 2;
    for (j = 0; j < 3; j++) {
        struct RocketLauncherSmokeParticle *p;
        p = particle_spawn_smoke_us(&pos, 0.02f, 1.0f, 1.0f, k, &vel, size, 0x7FFFFFFF, 0);
        if (p != 0) {
            struct RocketLauncherSmokeParticleData *t = (u8 *)p + 0x20;
            p->unk_09 = ((self->draw_dist >> 5) << 4) + 4;
            p->life = life;
            p->unk_08 = rand_below_mp_us(0xFF);
            t->unk_04 = 2;
            t->unk_0A = 0x7F;
            t->life = p->life;
        }
        k = -k;
        life <<= 1;
        size -= 3150.0f;
    }
}
/* localdecomp:end func_L39_00548548 */
