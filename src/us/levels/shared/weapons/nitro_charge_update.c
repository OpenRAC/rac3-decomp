#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"


#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad;
    /* 0x01 */ u8 kind;
    /* 0x02 */ u8 rest[238];
} Row;
#include "vu0.h"
#include "vu0.h"
extern f32 fast_cos_us(f32);
extern void vec_scale_us(vu0_q *, vu0_q *, f32);
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0;
    /* 0x01 */ u8 active;
    /* 0x02 */ u8 pad2[238];
} Row_00361690;
#include "vu0.h"
extern s32 agent_bullet_glow_color, agent_bullet_spin_degrees, agent_bullet_spark_size, agent_bullet_glow_size, agent_bullet_tracer_distance, D_L01_001DD744;
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/globals_gameplay.h"


/* localdecomp:start func_L01_00361218 */
extern struct Hero hero_us;
extern u8 *coll_hit_moby_us[];
extern s32 level_current_us;
extern u8 D_L01_001DB030;
extern u8 coll_result_us[];
extern u8 coll_hit_point_us_l01[];
extern u8 coll_hit_normal_us[];
extern u8 D_L01_001DD790_00361218[8];
__asm__(".extern D_L01_001DD790_00361218, 8");
extern s32 D_L01_001E1178;
__asm__(".extern D_L01_001E1178, 4");
extern void blob_shadow_add(void *, f32);
extern f32 angle_add_us(f32, f32);
extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_sin_us(f32);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern void projectile_curve_update(s32, void *, s32);
extern void projectile_gravity(void *, void *, f32);
extern s32 hero_ground_carry_check(void);
extern void vec_copy_unless_flag(void *, void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 moby_is_class_500_to_540_us();
extern void moby_set_state(void *, s32, s32);
extern void vec_reflect(void *, void *, void *);
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern f32 dist2_xy(void *, void *);
extern s32 timer_tick_us(void *);
extern f32 rand_range_us(f32, f32);
extern void *nitro_blast_spawn_us(s32, void *, void *, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void *eruptor_blast_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
extern void moby_play_sound_us(s32, s32, s32);
extern void moby_remove_us(void *);

/* Updates a Nitro charge. It flies and tumbles, bounces off the world and goes off a few frames
   later, or goes off at once on an enemy; going off spawns the blast (the Eruptor's for a charged
   shot) and removes the charge. */
void nitro_charge_update_us(struct Moby *o) {
    struct NitroChargeVars *s;
    vu0_v4 v20;
    vu0_v4 *p20;
    vu0_v4 v30;
    vu0_v4 v40;
    vu0_v4 v50;
    vu0_v4 v60;
    vu0_v4 m70[4];
    vu0_v4 vb0;
    struct Moby *hero;
    struct Moby *t;
    struct CollResult *gq;
    f32 f;
    f32 g;
    s32 h;
    s32 idx;

    s = o->pvar;
    blob_shadow_add(o, 0.75f);
    switch (o->state) {
    case 0:
        o->rotation.x = angle_add_us(o->rotation.x, 0.069813177f);
        o->rotation.y = angle_add_us(o->rotation.y, 0.189077333f);
        gravity_up(&o->position, &v30);
        vec_set_length_us(&v40, &o->matrix[2], 1.0f);
        vec3_cross_us(&v60, &v40, &v30);
        f = vec3_dot_us(&v40, &v30) * 0.5f;
        vec_scale_us(&v50, &v60, fast_sin_us(f));
        v50.w = fast_cos_us(f);
        front_mat3_from_quat_us(&v50, m70);
        matrix_multiply_us(o->matrix, m70, o->matrix);
        p20 = &v20;
        *p20 = o->position;
        vec_add_ab(&o->position, &o->position, s);
        projectile_curve_update(s->curve_slot, s, 0);
        projectile_gravity(&o->position, s, 0.00333333341f);
        if (hero_ground_carry_check() != 0) {
            vec_copy_unless_flag(&o->position, &o->position);
        }
        hero_us.body_moby->collision = 0;
        if (coll_line_us(p20, &o->position, 0, o, 0) != 0) {
            t = coll_hit_moby_us[0];
            if (t == 0) {
                goto l23c;
            }
            h = t->oclass;
            if (h == 0x1865 || h == 0 || h == 0x1885) {
                moby_set_state(o, 0, -1);
            } else {
                if (moby_is_class_500_to_540_us(t) != 0) {
                    goto l23c;
                }
                moby_set_state(o, 1, -1);
            }
            goto l274;
l23c:
            moby_set_state(o, 2, -1);
            s->fuse = 10;
            s->surface_normal = *(vu0_v4 *)coll_hit_normal_us;
            vec_reflect(s, s, &s->surface_normal);
        }
l274:
        hero = hero_us.body_moby;
        hero->collision = hero->pclass->collision;
        if (coll_sphere_push(&o->position, 0, hero_us.body_moby, 1.5f) != 0) {
            gq = coll_result_us;
            t = gq->moby;
            if (t != 0 && moby_is_class_500_to_540_us(t) == 0) {
                t = gq->moby;
                if (t != 0 && t->pclass != 0 && t->pclass->kind == 5) {
                    if (t->oclass != 0x1AE6) {
                        moby_set_state(o, 1, -1);
                    }
                }
            }
        }
        if (D_L01_001DB030 != 0) {
            if (level_current_us == 5) {
                if (o->position.z <= 32.5f) {
                    moby_set_state(o, 1, -1);
                } else {
                    g = dist2_xy(D_L01_001DD790_00361218, &o->position);
                    if (400.0f < g) {
                        moby_set_state(o, 1, -1);
                    }
                }
            }
        }
        gravity_up(&o->position, &m70[3]);
        vec_set_length_us(&m70[3], &m70[3], -1.0f);
        vec_add_ab(&m70[3], &o->position, &m70[3]);
        timer_tick_us(&s->timer);
        if (s->timer < 10) {
            if (coll_line_us(&o->position, &m70[3], 0, o, 0) != 0) {
                moby_set_state(o, 1, -1);
            }
        }
        break;
    case 2:
        if (timer_tick_us(&s->fuse) == 0) {
            vec_add_ab(&o->position, &o->position, s);
            projectile_curve_update(s->curve_slot, s, 0);
            projectile_gravity(&o->position, s, 0.00333333341f);
            vec_copy_unless_flag(&o->position, &o->position);
        } else {
            moby_set_state(o, 1, -1);
        }
        break;
    case 1:
        gravity_up(&o->position, &vb0);
        vec_set_length_us(&vb0, &vb0, -20.0f);
        vec_add_ba(&vb0, &vb0, &o->position);
        if (coll_line_us(&o->position, &vb0, 2, o, 0) != 0) {
            vb0 = *(vu0_v4 *)coll_hit_point_us_l01;
        }
        if (s->eruptor == 0) {
            nitro_blast_spawn_us(s->owner, &o->position, &vb0, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120, s->unk_58,
                                       rand_range_us(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f);
        } else {
            eruptor_blast_spawn_us(&o->position, &vb0, s, 0x18, 0x41, 0x1AFF2020, 0x1AFF2020, 0xFF2020, 0xFF2020, 120,
                                       rand_range_us(0.0145444116f, 0.0290888231f), 0.09f, 5.0f, 1.5f);
        }
        moby_play_sound_us(0, 0, o);
        D_L01_001E1178 = 0;
        moby_remove_us(o);
        break;
    case 3:
        D_L01_001E1178 = 0;
        moby_remove_us(o);
        break;
    }
}
/* localdecomp:end func_L01_00361218 */
