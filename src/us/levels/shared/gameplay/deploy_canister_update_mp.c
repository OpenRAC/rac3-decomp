#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));

/* NTSC-U counterpart of func_L39_0054D078 (src/levels/shared/L39_0054D078.c). */
/* localdecomp:start func_L39_0054C760 */
#include "vu0.h"

typedef struct CanisterMoby CanisterMoby;
typedef struct { u8 pad0[0x46]; u8 f46; } CanisterHitClass;
typedef struct { u8 pad0[0x2544]; s32 f2544; } CanisterOwner;
typedef struct {
    u128_t vel;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    u128_t f20;
    s32 f30;
    s32 f34;
    s32 f38;
    CanisterMoby *f3C;
    CanisterOwner *f40;
} CanisterVars;
struct CanisterMoby {
    u8 pad0[0x10];
    u128_t pos;
    u8 state;
    u8 pad21[3];
    CanisterHitClass *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x68 - 0x36];
    CanisterVars *f68;
    u8 pad6C[0xB8 - 0x6C];
    s32 fB8;
    u8 padBC[0xF0 - 0xBC];
    f32 fF0;
    f32 fF4;
};
typedef struct { s32 a; s32 b; s32 pad[2]; } CanisterSweepFilter;
typedef struct {
    u128_t q0;
    u128_t q1;
    u128_t q2;
    CanisterMoby *hit;
    CanisterSweepFilter *filter;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    s32 pad50[2];
    s32 f58;
    s32 pad5C;
} CanisterSweep;
typedef struct { u128_t q0; u128_t q1; u128_t q2; } CanisterHitPoint;
typedef struct { u8 pad0[0x28]; CanisterMoby *f28; } CanisterShotEvent;

extern f32 D_L39_0024B198;
__asm__(".extern D_L39_0024B198, 4");
extern f32 D_L39_0024B19C;
__asm__(".extern D_L39_0024B19C, 4");
extern CanisterHitPoint coll_hit_point_mp_us;
extern void gravity_up_at_mp(void *, void *, s32);
extern void func_L19_003AFE00(s32, void *, s32);
extern void gravity_apply_mp(void *, void *, f32 *, f32);
extern s32 projectile_collide_step_mp(CanisterSweep *, s32);
extern s32 func_0037E0B8(void *);
extern void gravity_up_mp(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern CanisterMoby *mp_dome_blast_spawn(void *, void *, s32, void *);
extern s32 func_L39_00576AD8(void);
extern CanisterShotEvent *shot_event_find(s32);
extern void projectile_curve_release(s32);
extern void func_003BD360(s32);
extern f32 func_00389380(f32, f32);
extern void blob_shadow_add(void *, f32);

void func_L39_0054C760(CanisterMoby *obj) {
    CanisterVars *st = obj->f68;
    vu0_v4 start;
    CanisterSweepFilter filter;
    vu0_v4 out;
    CanisterSweep c;
    vu0_v4 d;
    vu0_v4 a;
    vu0_v4 b;
    s32 r;
    void *t;
    CanisterMoby *m;

    switch (obj->state) {
    case 0:
        obj->state = 1;
    case 1:
        *(u128_t *)&start = obj->pos;
        gravity_up_at_mp(&start, &out, 1);
        vec_add_ba(&obj->pos, &obj->pos, st);
        func_L19_003AFE00(st->f34, st, 0);
        gravity_apply_mp(st->f40, &obj->pos, (f32 *)st, 0.0055555557f);
        filter.b = 0x107F;
        c.q0 = *(u128_t *)&start;
        c.q1 = obj->pos;
        filter.a = 0;
        c.q2 = st->vel;
        c.f40 = D_L39_0024B198;
        c.f44 = D_L39_0024B19C;
        c.hit = obj;
        c.filter = &filter;
        c.f38 = 2;
        c.f3C = 0.25f;
        c.f48 = 0;
        c.f4C = 0;
        c.f58 = 0;
        r = projectile_collide_step_mp(&c, st->f40->f2544);
        if (c.hit != 0 && c.hit == st->f3C) {
            c.q0 = *(u128_t *)&start;
            c.q1 = obj->pos;
            c.q2 = st->vel;
            c.filter = &filter;
            c.f38 = 2;
            c.f3C = 0.25f;
            c.f40 = D_L39_0024B198;
            c.f44 = D_L39_0024B19C;
            c.hit = 0;
            c.f48 = 0;
            c.f4C = 0;
            c.f58 = 0;
        } else if (r == 2) {
            obj->state = r;
        }
        obj->pos = c.q1;
        st->vel = c.q2;
        st->f20 = c.q0;
        if (c.hit != 0 && c.hit != st->f3C) {
            if (c.hit->f24->f46 == 5 || c.hit->f24->f46 == 9 || (c.hit->f34 & 0x4000)) {
                t = (void *)func_0037E0B8(c.hit);
                gravity_up_mp(st->f40, &c.hit->pos, &a);
                *(u128_t *)&d = obj->pos;
                if (t != 0) {
                    func_003886E8(&b, &a, *(f32 *)((u8 *)t + 0x10));
                    vec_add_ab(&d, &d, &b);
                }
                func_003886E8(&a, &a, -3.0f);
                obj->state = 2;
                vec_add_ab(&a, &a, &d);
                obj->pos = coll_hit_point_mp_us.q0;
                st->f20 = coll_hit_point_mp_us.q2;
                func_00388830(&st->f20, &st->f20, 1.0f);
                if (func_003CE740(&d, &a, 6, c.hit, 0) != 0) {
                    obj->pos = coll_hit_point_mp_us.q0;
                    st->f20 = coll_hit_point_mp_us.q2;
                    func_00388830(&st->f20, &st->f20, 1.0f);
                }
            }
        }
        break;
    case 2:
        moby_play_sound_mp(0, 0, obj);
        m = mp_dome_blast_spawn(&obj->pos, &st->f20, st->f38, st->f40);
        if (func_L39_00576AD8() != 0 && m != 0) {
            CanisterShotEvent *p = shot_event_find(st->f38);
            if (p != 0) {
                p->f28 = m;
            }
        }
        m->fB8 = st->f30;
        projectile_curve_release(st->f34);
        func_003BD360((s32)obj);
        return;
    }
    obj->fF0 = func_00389380(obj->fF0, st->f10);
    obj->fF4 = func_00389380(obj->fF4, st->f14);
    blob_shadow_add(obj, 0.2f);
    if (((f32 *)&obj->pos)[0] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[0] ||
        ((f32 *)&obj->pos)[1] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[1] ||
        ((f32 *)&obj->pos)[2] < 2.0f || 1021.0f < ((f32 *)&obj->pos)[2]) {
        projectile_curve_release(st->f34);
        func_003BD360((s32)obj);
    }
}
/* localdecomp:end func_L39_0054C760 */
