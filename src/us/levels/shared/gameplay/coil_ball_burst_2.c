#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"


/*
 * NTSC-U version of `lobbed_item11_shot_update` in src/levels/shared/gameplay/coil_ball_burst.c:
 * the per-frame floats are 5/6 of PAL's and the one per frame squared 25/36 (a 60 Hz frame against
 * a 50 Hz one); the counts 12, 25..42 and 4 are 15, 30..50 and 5.
 */
/* localdecomp:start func_L01_0030F3D0 */
extern s32 hero_moby[];
__asm__(".extern D_L01_001DC6D4_0030F3D0, 4");
extern f32 D_L01_001DC6D4_0030F3D0;
extern u8 D_L01_001EAA80_0030F3D0[];
extern u8 coll_hit_point_us_l01[];
extern u8 coll_hit_normal_us[];
extern u8 zero_vector_us_l01;
extern u8 lava_gun_weapon_row_us[];
typedef struct {
    /* 0x00 */ u8 pad[0x6C];
    /* 0x6C */ f32 damage;
    /* 0x70 */ u8 rest[0x80];
} LobbedShotWeaponRow;
extern LobbedShotWeaponRow D_L01_002C5640_0030F3D0[];
extern f32 rand_range_us(f32, f32);
extern s32 fe_func_00382498(s32, s32);
extern s32 fe_func_00382468(s32);
extern f32 rand_angle_us(void);
extern s32 random_next_us(void);
extern void vec_copy_unless_flag(void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern void projectile_curve_release(s32);
extern void fe_func_0038CDF8(void *, void *, void *, f32);
extern f32 angle_add_us(f32, f32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void fe_func_0038CE20(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fe_func_0038CE90(void *, void *, void *);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern struct Particle *particle_spawn_spark_us(void *, void *, s32, f32, f32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern s32 fe_func_0038CAD0(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void weapon_acid_mod_us(void *, s32, void *);
extern void projectile_impact_burst_us(void *, s32, void *, void *, f32);
extern void fx_sprite_draw_on_surface(void *, f32, s32, s32, f32, s32, s32, void *);
extern void effect_clear_finished_entry(void *);
extern s32 entity_slot_is_held(s32, s32);
extern void draw_callback_add(void *, void *);
extern void moby_remove_us(void *);
extern void lobbed_item11_shot_draw(void);
extern struct Particle *particle_spawn_packed_frames_us(void *, void *, void *, s32, s32, u8, u8, u8, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1A];
    /* 0x1A */ s16 oclass;
} CoilBallBurst2V60;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} CollHitPointL01DataView;




/* Update of item 0x11's projectile. It flies under gravity with a four-point trail, and on
   hitting the world or a moby bursts, damaging a moby that can be targeted. State 2 then shows
   the impact glow for 12 frames before the projectile is removed. */
void lobbed_item11_shot_update_us(struct Moby *self)
{
    u8 *pos;
    u8 *pt;
    u8 *q0;
    s32 *kp;
    u8 *pp;
    SmokeData *q2;
    u8 *c0;
    struct CollResult *d;
    u8 *la;
    u8 *lb;
    u8 *t;
    vu0_v4 *w;
    struct LobbedItem11ShotVars *p;
    u8 *q;
    struct LobbedItem11ShotHit *m;
    struct Particle *r;
    s32 i;
    s32 j;
    s32 n;
    s32 k;
    s32 sgn;
    f32 a;
    f32 s1;
    f32 s2;
    f32 s3;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60[3];
    vu0_v4 v90;

    p = self->pvar;
    if (self->state != 0) {
        vec_copy_unless_flag(&self->position, &self->position);
        q = &p->phase;
        for (i = 0; i < 4; i++) {
            vec_copy_unless_flag(q, q);
            q += 0x10;
        }
    }
    switch (self->state) {
    case 0:
        q0 = &p->phase;
        for (i = 0; i < 4; i++) {
            *(vu0_q *)q0 = *(vu0_q *)&self->position;
            q0 += 0x10;
        }
        self->state = 1;
    case 1:
        v10 = self->position;
        t = &self->position;
        i = 3;
        c0 = self->matrix;
        projectile_curve_update(p->unk_78, p, 0);
        pt = &p->unk_60;
        la = &p->unk_20[16];
        lb = &p->unk_20[32];
        vec_add_ab(t, t, p);
        projectile_gravity(t, p, D_L01_001DC6D4_0030F3D0 * 0.000277777785f);
        pos = t;
        for (; i > 0; i--) {
            fe_func_0038CDF8(lb, lb, la, 0.2f);
            la -= 0x10;
            lb -= 0x10;
        }
        p->phase = self->position;
        p->angle = angle_add_us(p->angle, p->angle2);
        qzero(&v20);
        v20.y = p->angle * 0.5f;
        v20.x = p->angle * 0.25f;
        v20.z = p->angle * 0.375f;
        t = (u8 *)&v20;
        mat3_from_euler_vu0_us(c0, t);
        self->matrix[0].x *= (fast_sin_us(p->angle) + 2.0f) * 0.4f;
        self->matrix[1].y *= (fast_cos_us(p->angle) + 2.0f) * 0.5f;
        self->matrix[2].z *= (fast_sin_us(p->angle) + 2.0f) * 0.75f;
        {
            s32 c = fe_func_00382498(0x7F, 0xFF);
            self->glow_color = (c << 16) + (c << 8) + c | 0x7F000000;
        }
        fe_func_0038CE20(&v30, p, -0.125f);
        if (random_next_us() % 10 == 0) {
            qzero(&v50);
            v40.x = self->position.x + rand_range_us(-0.15f, 0.15f);
            v40.y = self->position.y + rand_range_us(-0.15f, 0.15f);
            v40.z = self->position.z + rand_range_us(-0.15f, 0.15f);
            v50.x = rand_range_us(-0.025f, 0.025f);
            v50.y = rand_range_us(-0.025f, 0.025f);
            v50.z = rand_range_us(0.0f, 0.025f);
            t = (u8 *)&v50;
            vec_set_length_us(t, t, 0.05f);
            particle_spawn_spark_us(&v40, t, 0, -1.0f, 0.0f);
        }
        if (fe_func_0038CAD0(pt) != 0) {
            goto kill;
        }
        if (coll_line_us(&v10, pos, 0, self, 0) != 0) {
            k = 1;
        } else {
            k = coll_sphere_push(pos, 0, self, 0.05f) != 0;
        }
        if (k != 0) {
            d = D_L01_001EAA80_0030F3D0;
            m = d->moby;
            if (m != 0) {
                if ((m->unk_30 & ((unsigned long)0xA000 << 31)) != 0 && m != hero_moby[0] && (s16)m->unk_AA != 0x5C9) {
                    vec_sub_ab(&v40, &m->unk_10, (u8 *)hero_moby[0] + 0x10);
                    vec_set_length_us(&v40, &v40, 1.0f);
                    vec_set_length_us(v60, v60, 0.116666675f);
                    damage_info_fill(v60, self, 0x1110000,
                                      (D_L01_002C5640_0030F3D0 + lava_gun_weapon_row_us[0])->damage, &v40);
                    *(vu0_q *)v60 = *(vu0_q *)&v40;
                    ((struct FireballDamage *)v60)->unk_0C = 5627.925f;
                    ((struct FireballDamage *) v60)->unk_18[0] = 5;
                    ((struct FireballDamage *)v60)->unk_20 = 1;
                    ((struct FireballDamage *) v60)->unk_18[1] = 1;
                    ((CoilBallBurst2V60 *)v60)->oclass = d->moby->oclass;
                    damage_queue((u8 *)d->moby, v60);
                    weapon_acid_mod_us((u8 *)d->moby, 0xA1, (void *)self->parent);
                    m = (u8 *)d->moby;
                    v50 = m->unk_10;
                    v50.z += 5.0f;
                    self->position = d->pos;
                    self->state = 2;
                    self->mode_flags |= 0x41;
                    v40 = v50;
                    v40.z -= 10.0f;
                    p->roll2 = d->normal;
                    p->unk_7C = 1;
                    for (i = 0; i < 3; i++) {
                        vec_set_length_us(&v90, coll_hit_normal_us, rand_range_us(0.166666672f, 0.333333343f));
                        v90.x += rand_range_us(-0.15f, 0.15f);
                        v90.y += rand_range_us(-0.15f, 0.15f);
                        v90.z += rand_range_us(-0.15f, 0.15f);
                        vec_set_length_us(&v90, &v90, rand_range_us(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(pos, &v90, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->position = *(vu0_q *)coll_hit_point_us_l01;
                    self->state = 2;
                    self->mode_flags |= 0x41;
                    *(vu0_q *)&p->roll2 = ((CollHitPointL01DataView *)coll_hit_point_us_l01)->unk_20;
                    for (i = 0; i < 6; i++) {
                        vec_set_length_us(&v40, coll_hit_normal_us, rand_range_us(0.166666672f, 0.333333343f));
                        v40.x += rand_range_us(-0.15f, 0.15f);
                        v40.y += rand_range_us(-0.15f, 0.15f);
                        v40.z += rand_range_us(-0.15f, 0.15f);
                        vec_set_length_us(&v40, &v40, rand_range_us(0.0333333351f, 0.100000009f));
                        particle_spawn_spark_us(pos, &v40, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                self->position = d->pos;
                self->mode_flags |= 0x41;
                self->state = 2;
                p->roll2 = d->normal;
                for (i = 0; i < 6; i++) {
                    vec_set_length_us(&v40, coll_hit_normal_us, rand_range_us(0.166666672f, 0.333333343f));
                    v40.x += rand_range_us(-0.15f, 0.15f);
                    v40.y += rand_range_us(-0.15f, 0.15f);
                    v40.z += rand_range_us(-0.15f, 0.15f);
                    vec_set_length_us(&v40, &v40, rand_range_us(0.0333333351f, 0.100000009f));
                    particle_spawn_spark_us(pos, &v40, 0, -1.0f, 0.0f);
                }
            }
            p->unk_60 = 0xF;
            projectile_impact_burst_us(self, 0xF, pos, coll_hit_normal_us, 0.0833333358f);
        }
        break;
    case 2:
        w = &v50;
        ((s32 *)&v40)[0] = 0x44;
        ((s32 *)&v40)[1] = 0x48;
        vec_set_length_us(w, p, 2.0f);
        la = &self->position;
        vec_add_ab(&v50, &v50, la);
        fe_func_0038CE90(v60, la, &v50);
        vec_set_length_us(v60, v60, 1.0f);
        vec_rotate_axis_us(v60, v60, p, rand_angle_us());
        a = rand_range_us(0.00833333377f, 0.0500000045f);
        kp = (s32 *)&v40 + random_next_us() % 2;
        n = fe_func_00382498(0x1E, 0x32);
        particle_spawn_packed_frames_us(la, p, v60, *kp, n, 0, 0, 0, a, 0, 0);
        s1 = rand_range_us(0.75f, 1.2f);
        n = fe_func_00382498(0x3F, 0x5F);
        fx_sprite_draw_on_surface(la, s1, 0x103080, n, rand_angle_us(), 0xB, 2, p);
        s2 = rand_range_us(0.75f, 1.2f) * 0.75f;
        n = fe_func_00382498(0x4F, 0x6F);
        fx_sprite_draw_on_surface(la, s2, 0x103080, n, rand_angle_us(), 0xB, 2, p);
        s3 = rand_range_us(0.75f, 1.2f) * 0.5f;
        n = fe_func_00382498(0x5F, 0x7F);
        fx_sprite_draw_on_surface(la, s3, 0x103080, n, rand_angle_us(), 0xB, 2, p);
        if (fe_func_0038CAD0(&p->unk_60) != 0) {
            goto kill;
        }
        if (p->unk_7C == 0) {
            for (i = 3, lb = &p->unk_20[16], t = &p->unk_20[32]; i > 0; i--) {
                fe_func_0038CDF8(t, t, lb, 0.2f);
                lb -= 0x10;
                t -= 0x10;
            }
        } else {
            for (i = 3, lb = &p->unk_20[16], t = &p->unk_20[32]; i > 0; i--) {
                fe_func_0038CDF8(t, t, lb, 0.5f);
                lb -= 0x10;
                t -= 0x10;
            }
        }
        p->phase = self->position;
        self->scale += 0.0005f;
        break;
    }
    if (self->state == 1) {
        /* do { } while (0) group, as rac2 src/pal/game/0034F068-menu-g8.c: its loop notes make flow count the
         * D_L01_001EAA80_0030F3D0 base's refs at a deeper loop level, so global allocates it before the pos copy (retail $s6/$s7). */
        do {
        pos = &self->position;
        for (j = 0; j < 4; j++) {
            n = fe_func_00382468(5);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.2f, 1.0f, 0.9f, 210000.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7F204080, 1);
            if (r != 0) {
                r->timer = 5;
                r->draw_range = 0x44;
                q2 = &r->data.smoke;
                q2->state = 2;
                q2->alpha = 0x30;
                q2->fade_frames = (u8)r->timer;
            }
        }
        for (j = 0; j < 3; j++) {
            n = fe_func_00382468(3);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.05f, 1.0f, 0.9f, 157500.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7F4080FF, 1);
            if (r != 0) {
                r->timer = 2;
                r->draw_range = 0x44;
                q2 = &r->data.smoke;
                q2->state = 2;
                q2->alpha = 0x40;
                q2->fade_frames = (u8)r->timer;
            }
        }
        } while (0);
        for (j = 0; j < 2; j++) {
            n = fe_func_00382468(3);
            sgn = fe_func_00382468(2);
            r = particle_spawn_smoke_us(pos, 0.05f, 1.0f, 0.9f, 105000.0f, sgn ? -n : n, &zero_vector_us_l01, 0x7FFFFFFF, 1);
            if (r != 0) {
                r->timer = 2;
                r->draw_range = 0x44;
                q2 = &r->data.smoke;
                q2->state = 2;
                q2->alpha = 0x60;
                q2->fade_frames = (u8)r->timer;
            }
        }
    }
    effect_clear_finished_entry(self);
    if (entity_slot_is_held(p->class_id, p->slot) == 0) {
    kill:
        projectile_curve_release(p->unk_78);
        moby_remove_us(self);
    } else {
        draw_callback_add(lobbed_item11_shot_draw, self);
    }
}
/* localdecomp:end func_L01_0030F3D0 */
