#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003B6370 (src/levels/shared/L03_003B6370.c): the random age is used as
 * it is and the fixed one is 36 frames; PAL scales the random age with (n * 5 + 2) / 6 and has 30 */
/* localdecomp:start func_L03_003B4788 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B6370;

typedef struct {
    u8 pad0[0x24];
    s32 kind;
    u8 pad28[0x18];
    f32 size;
} RingProjectileParticleVarsUs;

typedef struct {
    u8 pad0[0x10];
    V4_003B6370 pos;
    u8 state;
    u8 pad21[0x47];
    RingProjectileParticleVarsUs *vars;
} RingProjectileParticleMobyUs;

typedef struct {
    RingProjectileParticleMobyUs *m;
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
    V4_003B6370 pos;
} RingProjectileParticleUs;

extern f32 fe_func_003824E0(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern f32 fe_func_0038DB48(f32);
extern f32 fe_func_0038D098(f32);
extern f32 fe_func_0038D0B0(f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 fe_func_003C4088(f32, f32, f32);
extern u8 *ring_projectile_particle_texture_list_us[];
extern u32 D_L03_001DEA74_003B4788;
__asm__(".extern D_L03_001DEA74_003B4788, 4");
extern f32 D_L03_001DEA70_003B4788;
__asm__(".extern D_L03_001DEA70_003B4788, 4");

void ring_projectile_particle_update_us(RingProjectileParticleUs *d, RingProjectileParticleSourceUs *s) {
    RingProjectileParticleMobyUs *m;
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
    vars = m->vars;
    if (m == 0 || on == 0) {
        return;
    }
    if ((u8)(m->state + 3) < 3 || vars == 0) {
        d->age = 0;
        return;
    }
    if (s->flags & 1) {
        a = fe_func_0038DB48(fe_func_003824E0(0.0f, 6.2831855f));
        r = fe_func_003824E0(0.25f, 0.6f);
        d->pos = m->pos;
        d->pos.x += r * fe_func_0038D098(a);
        d->pos.y += r * fe_func_0038D098(a);
        d->pos.z += r * fe_func_0038D0B0(a);
        s->x = m->pos.x;
        s->y = m->pos.y;
        s->z = m->pos.z;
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
        d->shade = (s32)fe_func_003C4088(lo, hi, progress_ease_in(d->age, life, 0.0f)) % 256;
    }
    d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
    if (vars != 0) {
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->size += (210000.0f - vars->size) / (f32)s->life;
        }
    }
    d->pos.x += m->pos.x - s->x;
    s->x = m->pos.x;
    d->pos.y += m->pos.y - s->y;
    s->y = m->pos.y;
    d->pos.z += m->pos.z - s->z;
    s->z = m->pos.z;
}
/* localdecomp:end func_L03_003B4788 */
