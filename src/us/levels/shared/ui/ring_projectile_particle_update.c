#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/ui_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `ring_projectile_particle_update`: the random age is used as it is and the
 * fixed one is 36 frames; PAL scales the random age with (n * 5 + 2) / 6 and has 30.
 */
/* localdecomp:start func_L03_003B4788 */


typedef struct {
    struct Moby *m;
    s32 on;
    s16 life;
    u16 flags;
    u16 padC;
    u16 tint;
    f32 x, y, z;
} RingProjectileParticleSourceUs;

typedef struct {
    u8 pad0[2];
    u8 sound;
    u8 pad3;
    u32 color;
    u8 shade;
    u8 pad9;
    s16 age;
    f32 size;
    vu0_v4 pos;
} RingProjectileParticleUs;

extern f32 rand_range_us(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern f32 angle_wrap_us(f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 lerp_us(f32, f32, f32);
extern u8 *ring_projectile_particle_texture_list_us[];
extern u32 D_L03_001DEA74_003B4788;
__asm__(".extern D_L03_001DEA74_003B4788, 4");
extern f32 D_L03_001DEA70_003B4788;
__asm__(".extern D_L03_001DEA70_003B4788, 4");

/* Particle update for a ring projectile's sparks: places a new particle near the projectile, then
   each frame fades it, grows it for kinds 0, 3 and 6, and moves it along with the projectile. */
void ring_projectile_particle_update_us(RingProjectileParticleUs *d, RingProjectileParticleSourceUs *s) {
    struct Moby *m;
    RingProjectileParticleVarsUs *vars;
    s32 on;
    f32 a;
    f32 r;
    f32 lo;
    f32 hi;
    s32 life;
    s32 k;

    if (s == 0) {
        return;
    }
    m = s->m;
    on = s->on;
    vars = *(RingProjectileParticleVarsUs **)&m->pvar;
    if (m == 0 || on == 0) {
        return;
    }
    if ((u8)(m->state + 3) < 3 || vars == 0) {
        d->age = 0;
        return;
    }
    if (s->flags & 1) {
        a = angle_wrap_us(rand_range_us(0.0f, 6.2831855f));
        r = rand_range_us(0.25f, 0.6f);
        d->pos = m->position;
        d->pos.x += r * fast_cos_us(a);
        d->pos.y += r * fast_cos_us(a);
        d->pos.z += r * fast_sin_us(a);
        s->x = m->position.x;
        s->y = m->position.y;
        s->z = m->position.z;
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->color = D_L03_001DEA74_003B4788;
            d->sound = *ring_projectile_particle_texture_list_us[0];
            d->size = 63000.004f;
            d->age = 36;
        } else {
            d->color = 0x88028820;
            d->sound = fe_func_00382498(1, 2);
            d->size = D_L03_001DEA70_003B4788 * 210000.0f;
            d->age = fe_func_00382498(20, 120);
        }
        vars->size = d->size;
        d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
        life = s->life;
        lo = s->tint & 0xFF;
        hi = lo + (f32)life * (f32)(s->tint >> 8) * 0.00390625f;
        d->shade = (s32)lerp_us(lo, hi, progress_ease_in(d->age, life, 0.0f)) % 256;
    }
    d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
    if (vars != 0) {
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->size += (210000.0f - vars->size) / (f32)s->life;
        }
    }
    d->pos.x += m->position.x - s->x;
    s->x = m->position.x;
    d->pos.y += m->position.y - s->y;
    s->y = m->position.y;
    d->pos.z += m->position.z - s->z;
    s->z = m->position.z;
}
/* localdecomp:end func_L03_003B4788 */
