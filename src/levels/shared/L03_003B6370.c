#include "common.h"

/* localdecomp:start func_L03_003B6370 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_003B6370;

typedef struct {
    u8 pad0[0x24];
    s32 kind;
    u8 pad28[0x18];
    f32 size;
} Vars_003B6370;

typedef struct {
    u8 pad0[0x10];
    V4_003B6370 pos;
    u8 state;
    u8 pad21[0x47];
    Vars_003B6370 *vars;
} Moby_003B6370;

typedef struct {
    Moby_003B6370 *m;
    s32 on;
    s16 life;
    u16 flags;
    u16 padC;
    u16 tint;
    f32 x, y, z;
} Src_003B6370;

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
} Dst_003B6370;

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern u8 *D_L03_0021F2D4[];
extern u32 D_L03_001DEA34_003B6370;
__asm__(".extern D_L03_001DEA34_003B6370, 4");
extern f32 D_L03_001DEA30_003B6370;
__asm__(".extern D_L03_001DEA30_003B6370, 4");

void func_L03_003B6370(Dst_003B6370 *d, Src_003B6370 *s) {
    Moby_003B6370 *m;
    Vars_003B6370 *vars;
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
        a = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        r = func_003824E0(0.25f, 0.6f);
        d->pos = m->pos;
        d->pos.x += r * func_0038D098(a);
        d->pos.y += r * func_0038D098(a);
        d->pos.z += r * func_0038D0B0(a);
        s->x = m->pos.x;
        s->y = m->pos.y;
        s->z = m->pos.z;
        k = vars->kind;
        if (k == 0 || k == 3 || k == 6) {
            d->color = D_L03_001DEA34_003B6370;
            d->sound = *D_L03_0021F2D4[0];
            d->size = 63000.004f;
            d->age = 30;
        } else {
            d->color = 0x88028820;
            d->sound = func_00382498(1, 2);
            d->size = D_L03_001DEA30_003B6370 * 210000.0f;
            d->age = (func_00382498(20, 120) * 5 + 2) / 6;
        }
        vars->size = d->size;
        d->color = (d->color & 0xFFFFFF) | ((s32)((f32)d->age * 128.0f / (f32)s->life) << 24);
        life = s->life;
        lo = s->tint & 0xFF;
        hi = lo + (f32)life * (f32)(s->tint >> 8) * 0.00390625f;
        d->shade = (s32)func_003C4088(lo, hi, func_L03_0034B148(d->age, life, 0.0f)) % 256;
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
/* localdecomp:end func_L03_003B6370 */

/* localdecomp:start func_L03_003B6740 */
#include "vu0.h"

extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_00443B88(void *, f32, f32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);

void func_L03_003B6740(vu0_v4 *position, s32 count, s32 color1, s32 color2) {
    vu0_v4 point;
    vu0_v4 velocity;
    vu0_v4 *pt = &point;
    f32 size;
    s32 spin;
    s32 i;
    u8 *particle;

    point = *position;
    for (i = 0; i < count; i++) {
        size = func_003824E0(1.0f, 2.0f);
        spin = func_00382468(2);
        if (spin == 0) spin--;
        func_L01_00443B88(&velocity, 0.05f, 0.25f);
        particle = func_L01_0046B458(pt, 0x11, size * 0.1f, size, color1, 0, spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(pt, 0x11, size * 0.07f, size * 0.7f, color2, 1, -spin, &velocity, 0.0028800003f, 0);
        if (particle) particle[9] = 0x74;
    }
}
/* localdecomp:end func_L03_003B6740 */
