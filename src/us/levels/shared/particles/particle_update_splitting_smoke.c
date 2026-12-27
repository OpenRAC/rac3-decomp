#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "structs/hero.h"
#include "structs/particles_types.h"

/* localdecomp:start func_L01_00465D80 */
#include "vu0.h"

extern u8 *particle_split_smoke_textures_us[];
extern vu0_v4 D_L01_001EAAA0_00465D80[];
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);
extern f32 func_L01_004408C0_00465D80(f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_reflect(void *, void *, void *);
extern u8 *func_L01_00465BB8_00465D80(vu0_q *, vu0_q *, u8, s32, u8, s32);
extern s32 coll_line_us(void *, void *, s32, s32, void *);

/* Updates a type-0x28 smoke puff: when its timer ends it breaks into two, and on hitting the
   world it settles on the surface. A settled puff shrinks until it is freed; until then it grows.
   */
void particle_update_splitting_smoke_us(Particle *particle)
{
    SplitSmokeData *data = &particle->data.split_smoke;
    vu0_v4 v, p;
    SmokeCollQuery c;
    vu0_v4 n;
    FadingSmokeParticle *child;
    f32 r, nr, a, s, lo, hi, sign;
    s32 hit;
    u8 fl;
    u8 *tab;

    if (particle->timer != 0 && timer_tick_short_us(&particle->timer)) {
        data->flags |= 0x88;
        r = particle->size / ((f32)data->scale * 0.03125f * 900000.0f);
        particle->size *= 0.8f;
        vec_scale_us(&v, &data->velocity, func_L01_004408C0_00465D80(0.5f, 0.7f));
        nr = -r;
        p.x = particle->position.x + func_L01_004408C0_00465D80(nr, r);
        p.y = particle->position.y + func_L01_004408C0_00465D80(nr, r);
        p.z = particle->position.z + func_L01_004408C0_00465D80(nr, r);
        v.x += func_L01_004408C0_00465D80(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        v.y += func_L01_004408C0_00465D80(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        v.z += func_L01_004408C0_00465D80(-data->velocity.z * 0.2f, 0.0f);
        child = (FadingSmokeParticle *)func_L01_00465BB8_00465D80((vu0_q *)&p, (vu0_q *)&v, (data->flags & 0x10) | 0x88, data->skip_moby, data->scale, 0x80);
        if (child) {
            child->unk_0A = 2;
            child->size = particle->size;
        }
        vec_scale_us(&data->velocity, &data->velocity, func_L01_004408C0_00465D80(0.5f, 0.7f));
        data->velocity.x += func_L01_004408C0_00465D80(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        data->velocity.y += func_L01_004408C0_00465D80(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        data->velocity.z += func_L01_004408C0_00465D80(-data->velocity.z * 0.2f, 0.0f);
        particle->position.x += func_L01_004408C0_00465D80(nr, r);
        particle->position.y += func_L01_004408C0_00465D80(nr, r);
        particle->position.z += func_L01_004408C0_00465D80(nr, r);
    }
    hit = 0;
    tab = particle_split_smoke_textures_us[0];
    { s32 index = particle->texture - tab[0];
    particle->texture = tab[(particle->timer + data->settled_frames + index) & 7]; }
    vec_add_ab(&v, &particle->position, &data->velocity);
    if (data->age > 3) {
        vec_sub_ab(&p, &particle->position, &data->velocity);
    } else {
        p = particle->position;
    }
    vec_scale_us(&c, &c, 0.01f);
    fl = data->flags;
    if (fl & 8) {
        if (!(particle->color & 0xFF000000)) goto kill;
        data->flags = fl | 8;
        if (!(data->flags & 0x10)) hit = coll_line_us(&p, &v, 4, data->skip_moby, 0) != 0;
    } else {
        c.skip_moby = data->skip_moby;
        c.unk_14 = 0x10001;
        c.unk_1C = 1.0f;
        c.velocity = data->velocity;
        if (fl & 0x40) qzero(&c.velocity);
        c.unk_20 = 1;
        if (!(fl & 0x10)) hit = coll_line_us(&p, &v, 0, data->skip_moby, &c) != 0;
    }
    if (hit) {
        vec_set_length_us(&n, &D_L01_001EAAA0_00465D80[2], 1.0f);
        vec_reflect(&data->velocity, &data->velocity, &D_L01_001EAAA0_00465D80[2]);
        vec_scale_us(&data->velocity, &data->velocity, 0.02f);
        vec_set_length_us(&n, &D_L01_001EAAA0_00465D80[2], 0.055f);
        vec_add_ab(&particle->position, &D_L01_001EAAA0_00465D80[0], &n);
        if (particle->size < 200000.0f && !(data->flags & 8)) particle->size += particle->size;
        data->flags |= 8;
    } else {
        particle->position = v;
    }
    if (data->flags & 8) {
        data->settled_frames++;
        particle->size -= ((f32)data->scale * 0.03125f * 270000.0f - (f32)data->scale * 0.03125f * 30000.0f) / 18.0f * 1.25f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free_us(particle);
            return;
        }
    } else {
        particle->size += ((f32)data->scale * 0.03125f * 270000.0f - (f32)data->scale * 0.03125f * 30000.0f) / 18.0f;
    }
    a = (f32)data->age / 18.0f * 0.00444444455f + 0.08f;
    if (a < 0.0f) a = 0.0f;
    if (0.08f < a) a = 0.08f;
    if (data->flags & 8) a /= (f32)data->settled_frames / 7.0f + 1.0f;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)(a * 256.0f) << 24);
    data->velocity.z += 0.008f;
    if (data->age > 25 || (data->flags & 8)) {
        data->velocity.x *= 0.95f;
        data->velocity.y *= 0.95f;
    }
    { u8 f2 = data->flags;
    sign = -1.0f;
    if (f2 & 1) sign = 1.0f;
    if (f2 & 8) {
        data->velocity.z += 0.008f;
        data->spin_phase += sign * -0.01f / (f32)data->settled_frames;
    } else {
        data->spin_phase += sign * -0.01f;
    } }
    if (1.0f < data->spin_phase) data->spin_phase -= 1.0f;
    if (data->spin_phase < 0.0f) data->spin_phase += 1.0f;
    particle->spin = (s32)(data->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_00465D80 */
