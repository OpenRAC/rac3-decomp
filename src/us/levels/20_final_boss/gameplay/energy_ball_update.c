#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "structs/gameplay_types.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_003F7350 */
#include "vu0.h"
extern u8 D_L20_001E2E80_003F7350[];
extern u8 D_L20_001E9BE0_003F7350[];
extern u8 D_L20_001D66B0_003F7350;
extern u8 D_L20_00220258_003F7350[];
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_below_us(s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern struct Particle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void shockwave_ring_spawn_us(void *, void *, void *);
extern void moby_remove_us(void *);
extern void moby_sounds_stop(struct Moby *, s32);


/* Update for a lobbed energy ball. In state 0 it grows while flying under gravity, throwing glows
   and sparks; when it hits something, state 1 shakes the camera, bursts into particles, spawns a
   shockwave ring and removes the moby. */
void energy_ball_update_us(struct Moby *self) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 v3;
    struct EnergyBallVars *d;
    struct Particle *e;
    struct Particle *q;
    s32 n;
    s32 i;
    f32 sc;
    struct EnergyBallCamera *p;

    d = self->pvar;
    self->collision = 0;
    self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop(self, 1);
    self->state_time += 1;
    switch (self->state) {
    case 0:
        pos = self->position;
        vec_add_ab(&self->position, &self->position, &d->unk_10);
        d->unk_10.z -= d->gravity;
        if (coll_line_us(&pos, &self->position, 2, self->parent, 0) != 0) {
            self->position = *(vu0_v4 *)D_L20_001E9BE0_003F7350;
            self->position.z += 0.5f;
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
        p = D_L20_001E2E80_003F7350;
        p->unk_40 = 0.1f;
        p->unk_48 = 0x5A;
        p->unk_20 = 0.2f;
        p->unk_28 = 0x3C;
        p->unk_2C = 0;
        for (i = 0; i < 300; i++) {
            u8 *g = D_L20_00220258_003F7350;
            pos = self->position;
            rand_direction_us(&vel, 0.5f, 0.5833333730697632f);
            q = particle_spawn_sprite_us(&pos, &vel, 0x3C, 0, rand_range_signed_us(2.0f, 3.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * d->unk_00,
                                  d->unk_00 * 2100.0f, 0.0f, 6);
            if (q != 0) {
                q->blend = 0x44;
                q->texture = (((EnergyBallUpdateEffects *)g)->unk_D4)[0];
            }
            q = particle_spawn_sprite_us(&pos, &vel, 0x3C, 0x7C0030, rand_range_signed_us(2.0f, 3.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 1.25f * d->unk_00,
                                  d->unk_00 * 4200.0f, 0.0f, 0);
            if (q != 0) {
                q->blend = 0x44;
                q->texture = (((EnergyBallUpdateEffects *)g)->unk_D4)[0];
            }
        }
        shockwave_ring_spawn_us(self->parent, &D_L20_001D66B0_003F7350, &self->position);
        moby_remove_us(self);
        return;
    }
    d->unk_00 += 0.014166668057441711f;
    if (d->unk_00 > 1.0f) {
        d->unk_00 = 1.0f;
    }
    sc = d->unk_00 * 262500.0f;
    pos = self->position;
    if (rand_below_us(2)) {
        n = rand_range_signed_us(1.0f, -1.0f);
        e = particle_spawn_ember_us(&pos, &D_L20_001D66B0_003F7350, 0xF, 6, 0x7C0030, n, sc * 6.0f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (e != 0) {
            e->texture = (((DataView2View2View2 *)D_L20_00220258_003F7350)->unk_170)[1];
        }
    }
    vel.x = pos.x + rand_range_signed_us(0.0f, 0.04f);
    vel.y = pos.y + rand_range_signed_us(0.0f, 0.04f);
    vel.z = pos.z + rand_range_signed_us(0.0f, 0.04f);
    if (rand_below_us(2)) {
        vu0_v4 *pv = &vel;
        n = rand_range_signed_us(1.0f, -1.0f);
        e = particle_spawn_ember_us(pv, &D_L20_001D66B0_003F7350, 0xF, 0x7F, 0x7C0030, n, sc * 2.4f, 500.0f, 1.0f, 0.0f, 0.0f);
        if (e != 0) {
            e->blend = rand_below_us(2) ? 0x48 : 0x44;
            e->texture = (*(u8 **)&((DataView2View2View2 *)D_L20_00220258_003F7350)->unk_170)[0];
        }
    }
    for (i = 0; i < 6; i++) {
        u8 *g = D_L20_00220258_003F7350;
        rand_direction_us(&v3, d->unk_00 * 0.0833333358168602f, d->unk_00 * 0.11666667461395264f);
        q = particle_spawn_sprite_us(&pos, &v3, 0xF, 0, rand_range_signed_us(2.0f, 5.0f), 0x7F, 0x7F, rand_range_us(0.8f, 1.25f) * 210000.0f * d->unk_00,
                              d->unk_00 * 2100.0f, 0.004055555909872055f, 6);
        if (q != 0) {
            q->blend = 0x44;
            q->texture = (((EnergyBallUpdateEffects *)g)->unk_D4)[0];
        }
        q = particle_spawn_sprite_us(&pos, &v3, 0xF, 0, rand_range_signed_us(2.0f, 5.0f), 0x30, 0x30, rand_range_us(0.8f, 1.25f) * 210000.0f * 3.0f * d->unk_00,
                              d->unk_00 * 4200.0f, 0.004055555909872055f, 0);
        if (q != 0) {
            q->blend = 0x44;
            q->texture = (((EnergyBallUpdateEffects *)g)->unk_D4)[0];
        }
    }
}
/* localdecomp:end func_L20_003F7350 */
