#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "vu0.h"
#include "structs/particles_types.h"

/* localdecomp:start func_L01_0046BBE8 */
typedef struct {
    f32 x, y, z, w;
    f32 spin_phase;
    s16 age;
    s16 counter;
    u8 flags;
    s32 skip_moby;
} WispData;

typedef struct {
    u8 unk_00, unk_01, unk_02, unk_03;
    s32 color;
    u8 unk_08, unk_09;
    s16 timer;
    f32 size;
    vu0_v4 pos;
    WispData q;
} WispParticle;


extern u8 *D_L01_00221260_0046BBE8[];

/* Update of the wisp (particle type 0x52): moves it, rising and spinning, until it hits the
   world, then spreads out, fades and shrinks. When its first timer runs out it also leaves a
   second wisp with a jittered velocity. */
void particle_wisp_update_us(WispParticle *o) {
    extern s32 timer_tick_short_us(s16 *);
    extern void particle_free_us(void *);
    extern f32 rand_range_us(f32, f32);
    extern void vec_scale_us(void *, void *, f32);
    extern s32 rand_below_us(s32);
    extern s32 coll_line_us(void *, void *, s32, void *, void *);
    extern WispParticle *func_L01_0046BA78_0046BBE8(vu0_q *, vu0_q *, u8, s32);
    WispData *q = &o->q;
    vu0_v4 a;
    vu0_v4 b;
    WispHitInfo ex;
    WispParticle *ch;
    u8 *d;
    f32 spread;
    f32 f;
    f32 sign;
    f32 phase;
    s32 hit;
    s32 n;
    u8 flags;
    s32 fl;

    if (o->timer != 0 && timer_tick_short_us(&o->timer)) {
        q->flags |= 0x88;
        spread = o->size / 900000.0f;
        o->size *= 0.8f;
        vec_scale_us(&a, q, rand_range_us(0.5f, 0.7f));
        b.x = o->pos.x + rand_range_us(-spread, spread);
        b.y = o->pos.y + rand_range_us(-spread, spread);
        b.z = o->pos.z + rand_range_us(-spread, spread);
        a.x += rand_range_us(-q->x * 0.2f, q->x * 0.2f);
        a.y += rand_range_us(-q->y * 0.2f, q->y * 0.2f);
        a.z += rand_range_us(-q->z * 0.2f, 0.0f);
        ch = func_L01_0046BA78_0046BBE8((vu0_q *)&b, (vu0_q *)&a, 0x88, q->skip_moby);
        if (ch != 0) {
            ch->timer = 2;
            ch->size = o->size;
        }
        vec_scale_us(q, q, rand_range_us(0.5f, 0.7f));
        q->x += rand_range_us(-q->x * 0.2f, q->x * 0.2f);
        q->y += rand_range_us(-q->y * 0.2f, q->y * 0.2f);
        q->z += rand_range_us(-q->z * 0.2f, 0.0f);
        o->pos.x += rand_range_us(-spread, spread);
        o->pos.y += rand_range_us(-spread, spread);
        o->pos.z += rand_range_us(-spread, spread);
    }
    d = D_L01_00221260_0046BBE8[0];
    n = o->unk_02 - d[0];
    o->unk_02 = d[(o->timer + q->counter + n) & 7];
    hit = 0;
    vec_add_ab(&a, &o->pos, q);
    if (q->age >= 4) {
        vec_sub_ab(&b, &o->pos, q);
    } else {
        b = o->pos;
    }
    vec_scale_us(&ex, &ex, 0.01f);
    flags = q->flags;
    if (flags & 8) {
        if ((o->color & 0xFF000000) == 0) {
            particle_free_us(o);
            return;
        }
        q->flags = flags | 8;
        if (rand_below_us(3) == 0) {
            hit = coll_line_us(&b, &a, 0, (void *)q->skip_moby, 0) != 0;
        }
    } else {
        ex.skip_moby = q->skip_moby;
        ex.f3C = 1.0f;
        ex.v = *(vu0_q *)q;
        ex.w34 = 1;
        ex.w40 = 1;
        if (rand_below_us(3) == 0) {
            hit = coll_line_us(&b, &a, 0, (void *)q->skip_moby, &ex) != 0;
        }
    }
    if (hit) {
        q->flags |= 8;
    } else {
        o->pos = a;
    }
    if (q->flags & 8) {
        q->counter++;
        o->size -= 18055.5546875f;
        if (o->size <= 0.0f) {
            particle_free_us(o);
            return;
        }
    } else {
        o->size += 14444.4443359375f;
    }
    f = (f32)q->age / 18.0f * 0.00444444455f + 0.08f;
    if (f < 0.0f) {
        f = 0.0f;
    }
    if (0.08f < f) {
        f = 0.08f;
    }
    if (q->flags & 8) {
        f = f / ((f32)q->counter / 7.0f + 1.0f);
    }
    o->color = (o->color & 0xFFFFFF) | ((s32)(f * 256.0f) << 24);
    q->z += 0.0002f;
    if (q->age >= 26 || (q->flags & 8)) {
        q->x *= 0.95f;
        q->y *= 0.95f;
    }
    fl = q->flags;
    sign = -1.0f;
    if (fl & 1) {
        sign = 1.0f;
    }
    if (fl & 8) {
        q->z += 0.0002f;
        q->spin_phase += sign * -0.01f / (f32)q->counter;
    } else {
        q->spin_phase += sign * -0.01f;
    }
    if (1.0f < q->spin_phase) {
        q->spin_phase -= 1.0f;
    }
    if (q->spin_phase < 0.0f) {
        q->spin_phase += 1.0f;
    }
    o->unk_08 = (s32)(q->spin_phase * 256.0f);
}
/* localdecomp:end func_L01_0046BBE8 */
