#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_00381B98 */
/* NTSC-U projectile update with native motion and particle timing. */
typedef int Q_00382CF8 __attribute__((mode(TI)));
typedef vu0_v4 V_00382CF8;
typedef struct {
    V_00382CF8 vel;         /* 0x00 */
    s32 owner;              /* 0x10 */
    f32 damage;             /* 0x14 */
    u8 pad_18[0x24 - 0x18];
    s32 age;                /* 0x24 */
    s32 unk_28;
    s32 flags;              /* 0x2C */
    u8 pad_30[4];
    void *homing;           /* 0x34 */
    s32 shadow;             /* 0x38 */
    s32 kind;               /* 0x3C */
} SuckShotVars;
typedef struct SuckShotMoby {
    u8 pad_0[0x10];
    V_00382CF8 pos;
    u8 state;
    u8 pad_21[3];
    struct MobyClass *pclass;
    u8 pad_28[4];
    f32 scale;
    u8 pad_30[0x68 - 0x30];
    SuckShotVars *pvar;
    u8 pad_6C[0xAA - 0x6C];
    s16 oclass;
} SuckShotMoby;
typedef struct {
    V_00382CF8 v;
    s32 moby;
    u8 pad_14[4];
    u8 b18;
    u8 b19;
    s16 oclass;
    u8 pad_1C[0x30 - 0x1C];
} SuckShotDamage;
typedef struct {
    u8 pad_0[0x18];
    SuckShotMoby *moby;
    u8 pad_1C[4];
    V_00382CF8 pos;
    u8 pad_30[0x10];
    V_00382CF8 normal;
} Hit_00382CF8;
extern Hit_00382CF8 coll_result_us;
extern V_00382CF8 coll_hit_point_us_l01;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_rotate_about_point(void *, void *, f32, f32, f32);
extern void projectile_curve_update(s32, void *, s32);
extern void target_mark_draw(void *, void *, s32);
extern void func_00388830(void *, void *, f32);
extern f32 func_00388770(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void func_L01_00382A08(void *, void *, void *);
extern void damage_info_fill(void *, s32, s32, f32, void *);
extern s32 func_003CE740(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void suck_shot_ricochet_us(f32 *);
extern void vec_reflect(void *, void *, void *);
extern s32 func_0037E1D8(s32);
extern void func_L01_0044EBF8(void *, s32, f32);
extern void func_L01_0044ED60(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn_us(void *, s32, s32, s32);
extern s32 func_0039FE80(s32, s32, void *);
extern void *func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s16, s16, f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void func_003BF6A8(void *, f32);
extern f32 func_0037E2A8(void);
extern f32 func_0037E250(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void func_003BD360(void *);

static __inline__ void qcopy_00382CF8(void *d, void *s) {
    *(Q_00382CF8 *)d = *(Q_00382CF8 *)s;
}

static __inline__ struct WeaponRow *row_00382CF8(void) {
    return weapon_table_l01_us + item_weapon_rows_us[0x87];
}

void func_L01_00381B98(SuckShotMoby *m) {
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern void func_003886E8(void *, void *, f32);
    V_00382CF8 a, b, c;
    union {
        struct {
            V_00382CF8 dir, step, aim;
        } h;
        SuckShotDamage dmg;
    } u;
    V_00382CF8 v;
    SuckShotDamage d2;
    SuckShotVars *w;
    s32 list;
    s32 n;
    s32 i;
    s32 j;
    s32 c1, c2;
    f32 ang, r, h, z, rnd, q;

    w = m->pvar;
    if (++w->age >= 0x97) {
        ball_damage_pushed(m, 0.6f, &m->pos, w->flags, w->damage, 0.0f, 0, 1, 0);
        moby_set_state(m, 1, -1);
    }
    m->scale += m->pclass->scale * 0.025f;
    if (m->pclass->scale < m->scale) {
        m->scale = m->pclass->scale;
    }
    switch (m->state) {
    case 0: {
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = 0.5f;
        moby_rotate_about_point(m, &a, 0.14544411f, 0.174532935f, 0.209439531f);
        qcopy_00382CF8(&b, &m->pos);
        projectile_curve_update(w->shadow, w, 0);
        vec_add_ab(&c, &m->pos, &w->vel);
        if (w->homing != 0) {
            target_mark_draw(&u.h.aim, w->homing, 0);
            vec_sub_ab(&u.h.dir, &u.h.aim, &c);
            func_00388830(&u.h.step, &u.h.dir, 0.3f);
            vec_add_ab(&c, &c, &u.h.step);
            func_00388830(w, w, func_00388770(w));
        }
        vec_copy_unless_flag(&m->pos, &m->pos);
        func_L01_00382A08(m, &c, &b);
        {
            u.dmg.moby = w->owner;
            damage_info_fill(&u.dmg, w->owner, w->flags, w->damage, w);
            u.dmg.oclass = 0x1872;
            if (func_003CE740(&m->pos, &c, 0, m, &u.dmg) != 0 || coll_sphere_push(&m->pos, 0, m, 0.2f) != 0) {
                Hit_00382CF8 *h = &coll_result_us;
                SuckShotMoby *hit = h->moby;
                if (hit != 0) {
                    if ((s32)hit != w->owner && hit->oclass != 0) {
                        qcopy_00382CF8(&v, &w->vel);
                        func_003886E8(&v, &v, 2.0f);
                        v.w = 5627.925f;
                        d2.moby = w->owner;
                        damage_info_fill(&d2, w->owner, w->flags, w->damage, &v);
                        d2.b19 = 1;
                        d2.oclass = 0x1872;
                        d2.b18 = 0;
                        func_003CF790(&h->pos, 0, m, &d2, 1.0f);
                        moby_set_state(m, 1, -1);
                        return;
                    }
                } else if (row_00382CF8()->level == 0 || w->kind == 500 || w->kind == 0x1FF) {
                    qcopy_00382CF8(&v, &w->vel);
                    func_003886E8(&v, &v, 3.0f);
                    v.w = 5627.925f;
                    d2.moby = w->owner;
                    damage_info_fill(&d2, w->owner, w->flags, w->damage, &v);
                    d2.b19 = 1;
                    d2.oclass = 0x1872;
                    d2.b18 = 0;
                    func_003CF790(&coll_hit_point_us_l01, 0, m, &d2, 1.0f);
                    moby_set_state(m, 1, -1);
                    return;
                } else {
                    suck_shot_ricochet_us((f32 *)&m->pos);
                    vec_reflect(w, w, &h->normal);
                }
            }
        }
        qcopy_00382CF8(&m->pos, &c);
        break;
    }
    case 1:
        if (w->kind == 500 || w->kind == 0x1872) {
            func_00388830(&a, w, -0.1666666716f);
            func_L01_0044EBF8(m, func_0037E1D8(3), 0.0f);
            func_L01_0044ED60(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_00388830(&a, w, 0.1666666716f);
            func_L01_0044ED60(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_0039FE80(0, 0, m);
        } else if (w->kind == 0x1FF) {
            func_00388830(&a, w, -0.1666666716f);
            ammo_crate_pick(m, &list);
            n = ammo_crate_pick(m, &list);
            for (i = 0; i < n; i++) {
                ammo_pickup_spawn_us(&m->pos, list, -1, 0);
            }
            func_L01_0044ED60(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_00388830(&a, w, 0.1666666716f);
            func_L01_0044ED60(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_0039FE80(0, 0, m);
        } else {
            if (row_00382CF8()->level >= 2) {
                func_L01_0032FE90(&m->pos, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            } else if (func_0037E1D8(2)) {
                blast_pieces_spawn_us(m, w, 0, 0.0f, 0.0f, 4, 0, 0, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 0, -1, 1, 0x1010001);
                for (i = 0; i < 20; i++) {
                    qcopy_00382CF8(&a, &m->pos);
                    func_003BF6A8(&a, 0.25f);
                    a.z += 0.25f;
                    ang = func_0037E2A8();
                    r = func_0037E250(1.0f, 8.0f);
                    h = func_0037E250(2.0f, 6.0f);
                    func_003886E8(&b, w, func_0037E250(0.0f, 0.0f) * 0.0166666675f);
                    b.x += func_00388960(ang) * (r * 0.0166666675f);
                    b.y += func_00388978(ang) * (r * 0.0166666675f);
                    b.z += h * 0.0166666675f;
                    qcopy_00382CF8(&c, &b);
                    c.z -= 0.1666666716f;
                    for (j = 9; j >= 0; j--) {
                        rnd = func_0037E250(0.5f, 1.5f);
                        b.w = rnd * 0.125f;
                        c.w = rnd * 0.065f;
                        func_003BF6A8(&a, 0.125f);
                        func_003BF6A8(&c, 0.008333333768f);
                        c1 = func_003894A0(0x8000EEEE, 0x8000FF90, func_0037E250(0.0f, 1.0f));
                        c2 = func_003894A0(0xFFEE, 0xFFEE, func_0037E250(0.0f, 1.0f));
                        q = func_0037E250(5.0f, 25.0f);
                        particle_spawn_three_phase(&a, &b, &c, c1, c2, 10, 30, (s32)q, -1);
                    }
                }
            } else {
                func_L01_0032FE90(&m->pos, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0xFF6340, 0xFF7F40, 0xFF2040, 0xFF8F40, 0x7F6440, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
            }
        }
        projectile_curve_release(w->shadow);
        func_003BD360(m);
        break;
    }
}
/* localdecomp:end func_L01_00381B98 */
