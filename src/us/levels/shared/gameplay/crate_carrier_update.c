#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_00381B98 */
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
typedef struct {
    V_00382CF8 v;
    s32 moby;
    u8 pad_14[4];
    u8 unk_18;
    u8 unk_19;
    s16 oclass;
    u8 pad_1C[0x30 - 0x1C];
} SuckShotDamage;
extern struct CollResult coll_result_us;
extern V_00382CF8 coll_hit_point_us_l01;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern s32 ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_rotate_about_point(void *, void *, f32, f32, f32);
extern void projectile_curve_update(s32, void *, s32);
extern void target_mark_draw(void *, void *, s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec_length_us(void *);
extern void vec_copy_unless_flag(void *, void *);
extern void suck_shot_trail_us(void *, void *, void *);
extern void damage_info_fill(void *, s32, s32, f32, void *);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void suck_shot_ricochet_us(f32 *);
extern void vec_reflect(void *, void *, void *);
extern s32 rand_below_us(s32);
extern void bolts_drop_level(void *, s32, f32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 ammo_crate_pick(void *, s32 *);
extern void ammo_pickup_spawn_us(void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void *explosion_spawn_us(void *, s32, s32, s32, s32, s32, s16, s16, f32, f32, f32, f32, s16, s16, s16, s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s16);
extern void blast_pieces_spawn_us(void *, void *, s32, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern void vec_jitter_us(void *, f32);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_three_phase_us(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void projectile_curve_release(s32);
extern void moby_remove_us(void *);

/* Copies one quadword. NTSC-U projectile update with native motion and particle timing. */
static __inline__ void qcopy_00382CF8(void *d, void *s) {
    *(vu0_q *)d = *(vu0_q *)s;
}

/* Returns the current weapon table row of item 0x87, the Suck Cannon. */
static __inline__ struct WeaponRow *row_00382CF8(void) {
    return weapon_table_l01_us + item_weapon_rows_us[0x87];
}

/* Update for the Suck Cannon's shot: grows it to full size, flies it (bending towards its homing
   target) and damages what it hits, ricocheting off walls in some cases. Once in state 1 it
   bursts according to the class it carries and removes itself. */
void suck_cannon_shot_update_us(struct Moby *m) {
    extern s32 ball_damage_us(void *, s32, void *, void *, f32);
    extern void vec_scale_us(void *, void *, f32);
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
        ball_damage_pushed(m, 0.6f, &m->position, w->flags, w->damage, 0.0f, 0, 1, 0);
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
        moby_rotate_about_point(m, &a, DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        qcopy_00382CF8(&b, &m->position);
        projectile_curve_update(w->shadow, w, 0);
        vec_add_ab(&c, &m->position, &w->vel);
        if (w->homing != 0) {
            target_mark_draw(&u.h.aim, w->homing, 0);
            vec_sub_ab(&u.h.dir, &u.h.aim, &c);
            vec_set_length_us(&u.h.step, &u.h.dir, 0.3f);
            vec_add_ab(&c, &c, &u.h.step);
            vec_set_length_us(w, w, vec_length_us(w));
        }
        vec_copy_unless_flag(&m->position, &m->position);
        suck_shot_trail_us(m, &c, &b);
        {
            u.dmg.moby = w->owner;
            damage_info_fill(&u.dmg, w->owner, w->flags, w->damage, w);
            u.dmg.oclass = 0x1872;
            if (coll_line_us(&m->position, &c, 0, m, &u.dmg) != 0 || coll_sphere_push(&m->position, 0, m, 0.2f) != 0) {
                struct CollResult *h = &coll_result_us;
                struct Moby *hit = h->moby;
                if (hit != 0) {
                    if ((s32)hit != w->owner && hit->oclass != 0) {
                        qcopy_00382CF8(&v, &w->vel);
                        vec_scale_us(&v, &v, 2.0f);
                        v.w = 5627.925f;
                        d2.moby = w->owner;
                        damage_info_fill(&d2, w->owner, w->flags, w->damage, &v);
                        d2.unk_19 = 1;
                        d2.oclass = 0x1872;
                        d2.unk_18 = 0;
                        ball_damage_us(&h->pos, 0, m, &d2, 1.0f);
                        moby_set_state(m, 1, -1);
                        return;
                    }
                } else if (row_00382CF8()->level == 0 || w->kind == 500 || w->kind == 0x1FF) {
                    qcopy_00382CF8(&v, &w->vel);
                    vec_scale_us(&v, &v, 3.0f);
                    v.w = 5627.925f;
                    d2.moby = w->owner;
                    damage_info_fill(&d2, w->owner, w->flags, w->damage, &v);
                    d2.unk_19 = 1;
                    d2.oclass = 0x1872;
                    d2.unk_18 = 0;
                    ball_damage_us(&coll_hit_point_us_l01, 0, m, &d2, 1.0f);
                    moby_set_state(m, 1, -1);
                    return;
                } else {
                    suck_shot_ricochet_us((f32 *)&m->position);
                    vec_reflect(w, w, &h->normal);
                }
            }
        }
        qcopy_00382CF8(&m->position, &c);
        break;
    }
    case 1:
        if (w->kind == 500 || w->kind == 0x1872) {
            vec_set_length_us(&a, w, -0.1666666716f);
            bolts_drop_level(m, rand_below_us(3), 0.0f);
            crate_debris_spawn_us(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            vec_set_length_us(&a, w, 0.1666666716f);
            crate_debris_spawn_us(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_us(0, 0, m);
        } else if (w->kind == 0x1FF) {
            vec_set_length_us(&a, w, -0.1666666716f);
            ammo_crate_pick(m, &list);
            n = ammo_crate_pick(m, &list);
            for (i = 0; i < n; i++) {
                ammo_pickup_spawn_us(&m->position, list, -1, 0);
            }
            crate_debris_spawn_us(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            vec_set_length_us(&a, w, 0.1666666716f);
            crate_debris_spawn_us(m, 0x25, &a, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            moby_play_sound_us(0, 0, m);
        } else {
            if (row_00382CF8()->level >= 2) {
                explosion_spawn_us(&m->position, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            } else if (rand_below_us(2)) {
                blast_pieces_spawn_us(m, w, 0, 0.0f, 0.0f, 4, 0, 0, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f, -1, 0, 0, -1, 1, 0x1010001);
                for (i = 0; i < 20; i++) {
                    qcopy_00382CF8(&a, &m->position);
                    vec_jitter_us(&a, 0.25f);
                    a.z += 0.25f;
                    ang = rand_angle_us();
                    r = rand_range_us(1.0f, 8.0f);
                    h = rand_range_us(2.0f, 6.0f);
                    /* BUG: both limits are the same, so this is always 0.0. */
                    vec_scale_us(&b, w, rand_range_us(0.0f, 0.0f) * NTSC_FRAME_TIME);
                    b.x += fast_cos_us(ang) * (r * NTSC_FRAME_TIME);
                    b.y += fast_sin_us(ang) * (r * NTSC_FRAME_TIME);
                    b.z += h * NTSC_FRAME_TIME;
                    qcopy_00382CF8(&c, &b);
                    c.z -= 0.1666666716f;
                    for (j = 9; j >= 0; j--) {
                        rnd = rand_range_us(0.5f, 1.5f);
                        b.w = rnd * 0.125f;
                        c.w = rnd * 0.065f;
                        vec_jitter_us(&a, 0.125f);
                        vec_jitter_us(&c, 0.008333333768f);
                        c1 = colour_lerp_us(0x8000EEEE, 0x8000FF90, rand_range_us(0.0f, 1.0f));
                        c2 = colour_lerp_us(0xFFEE, 0xFFEE, rand_range_us(0.0f, 1.0f));
                        q = rand_range_us(5.0f, 25.0f);
                        particle_spawn_three_phase_us(&a, &b, &c, c1, c2, 10, 30, (s32)q, -1);
                    }
                }
            } else {
                explosion_spawn_us(&m->position, 0, 10, 10, 10, 10, 10, 1, 0.7f, 0.0f, 0.0f, 0.0f, 1, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0xFF6340, 0xFF7F40, 0xFF2040, 0xFF8F40, 0x7F6440, 0x7FFFA060, 0x28FF0000, 0xFF6430, 0);
            }
        }
        projectile_curve_release(w->shadow);
        moby_remove_us(m);
        break;
    }
}
/* localdecomp:end func_L01_00381B98 */
