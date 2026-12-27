#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "common.h"
#include "vu0.h"
extern s32 func_L01_00440848_00466710(s32);
extern s32 timer_tick_short_us(s16 *);
extern void particle_free_us(Particle *);
extern f32 func_L01_004408C0_00466710(f32, f32);
extern f32 func_L01_004408C0_00466710(f32 low, f32 high);
#include "structs/hero.h"
#include "structs/particles_types.h"
extern u8 *particle_split_smoke_textures_us[];
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, s32, void *);

/* localdecomp:start func_L01_00466710 */
typedef struct {
    /* 0x00 */ vu0_v4 velocity;
    /* 0x10 */ s32 skip_moby;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ s32 unk_20;
} Coll;

extern u8 *func_L01_004665A0_00466710(vu0_q *, vu0_q *, u8, s32);

/* The scratch c is read by `vec_scale_us` before any field is set (retail's own uninitialised
 * read): the same as rac2 src/pal/game/002C19C0-flags.c part_update_fading_split_spark_pal,
 * whose FastVecScale(&c, &c, 0.01f) is the precedent. */
void particle_update_fading_split_smoke_us(Particle *particle)
{
    SplitSmokeData *data = &particle->data.split_smoke;
    vu0_v4 v, p;
    Coll c;
    FadingSmokeParticle *child;
    f32 r, nr, a, s, lo, hi, sign;
    s32 hit;
    u8 fl;
    u8 *tab;

    if (particle->timer != 0 && timer_tick_short_us(&particle->timer)) {
        data->flags |= 0x88;
        r = particle->size / 900000.0f;
        particle->size *= 0.8f;
        vec_scale_us(&v, &data->velocity, func_L01_004408C0_00466710(0.5f, 0.7f));
        nr = -r;
        p.x = particle->position.x + func_L01_004408C0_00466710(nr, r);
        p.y = particle->position.y + func_L01_004408C0_00466710(nr, r);
        p.z = particle->position.z + func_L01_004408C0_00466710(nr, r);
        v.x += func_L01_004408C0_00466710(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        v.y += func_L01_004408C0_00466710(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        v.z += func_L01_004408C0_00466710(-data->velocity.z * 0.2f, 0.0f);
        child = (FadingSmokeParticle *)func_L01_004665A0_00466710((vu0_q *)&p, (vu0_q *)&v, (data->flags & 0x10) | 0x88, data->skip_moby);
        if (child) {
            child->unk_0A = 2;
            child->size = particle->size;
        }
        vec_scale_us(&data->velocity, &data->velocity, func_L01_004408C0_00466710(0.5f, 0.7f));
        data->velocity.x += func_L01_004408C0_00466710(-data->velocity.x * 0.2f, data->velocity.x * 0.2f);
        data->velocity.y += func_L01_004408C0_00466710(-data->velocity.y * 0.2f, data->velocity.y * 0.2f);
        data->velocity.z += func_L01_004408C0_00466710(-data->velocity.z * 0.2f, 0.0f);
        particle->position.x += func_L01_004408C0_00466710(nr, r);
        particle->position.y += func_L01_004408C0_00466710(nr, r);
        particle->position.z += func_L01_004408C0_00466710(nr, r);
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
        if (!func_L01_00440848_00466710(3) && !(data->flags & 0x10)) hit = coll_line_us(&p, &v, 0, data->skip_moby, 0) != 0;
    } else {
        c.skip_moby = data->skip_moby;
        c.unk_1C = 1.0f;
        c.velocity = data->velocity;
        c.unk_14 = 1;
        c.unk_20 = 1;
        if (!func_L01_00440848_00466710(3) && !(data->flags & 0x10)) hit = coll_line_us(&p, &v, 0, data->skip_moby, &c) != 0;
    }
    if (hit) data->flags |= 8;
    else particle->position = v;
    if (data->flags & 8) {
        data->settled_frames++;
        particle->size -= 18055.5547f;
        if (particle->size <= 0.0f) {
        kill:
            particle_free_us(particle);
            return;
        }
    } else {
        particle->size += 14444.4443f;
    }
    a = (f32)data->age / 18.0f * 0.00444444455f + 0.08f;
    if (a < 0.0f) a = 0.0f;
    if (0.08f < a) a = 0.08f;
    if (data->flags & 8) a /= (f32)data->settled_frames / 7.0f + 1.0f;
    particle->color = (particle->color & 0xFFFFFF) | ((s32)(a * 256.0f) << 24);
    data->velocity.z += 0.00800000038f;
    if (data->age > 25 || (data->flags & 8)) {
        data->velocity.x *= 0.95f;
        data->velocity.y *= 0.95f;
    }
    { u8 f2 = data->flags;
    sign = -1.0f;
    if (f2 & 1) sign = 1.0f;
    if (f2 & 8) {
        data->velocity.z += 0.00800000038f;
        data->spin_phase += sign * -0.00999999978f / (f32)data->settled_frames;
    } else {
        data->spin_phase += sign * -0.00999999978f;
    } }
    if (1.0f < data->spin_phase) data->spin_phase -= 1.0f;
    if (data->spin_phase < 0.0f) data->spin_phase += 1.0f;
    particle->spin = (s32)(data->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_00466710 */
