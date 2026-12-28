#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/hero.h"
#include "structs/moby.h"

#include "vu0.h"
extern s32 D_L11_001D6694_003AC568;

/* localdecomp:start func_L11_003AC568 */
extern u8 cheat_big_clank_us;

extern u8 D_001D5545;
extern struct Hero hero_us;
extern vu0_v4 D_L11_001E84E0_003AC568;
extern u8 *D_L11_001DEE1C_003AC568;
extern u8 D_L11_001E1780_003AC568[];
extern s32 game_mode_in_cutscene(void);
extern void cutscene_joint_scale_by_class_obani(struct Moby *);
extern void gravity_direction_us(void *, void *, s32);
extern void matrix_align_to_down(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_set_triggered(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 timer_tick_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 rand_range_us(f32, f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_ground_probe(void *);

/*
 * Update of a standing character that watches Ratchet: it snaps to the ground, then turns two
 * joints towards him while he is close and in front, or towards a random nearby point otherwise,
 * and plays its second sequence every so often. When Ratchet is within 100 units and the hero word
 * is set, it triggers the moby named at pvar +0x120. Hidden during cutscenes.
 */
void obani_look_at_hero_npc_update_us(struct Moby *a0)
{
    struct ObaniLookAtHeroNpcVars *v = a0->pvar;
    vu0_v4 tgt;
    vu0_v4 pos;
    vu0_v4 d;
    vu0_v4 u0;
    vu0_v4 p0;
    vu0_v4 p1;
    vu0_v4 p2;
    vu0_v4 p3;
    vu0_v4 u1[2];
    s32 flag;
    f32 s0, s1, e, t;

    if (D_L11_001D6694_003AC568 == 2) {
        a0->in_view = 0;
        a0->mode_flags |= 1;
        return;
    }
    if (game_mode_in_cutscene() == 0) {
        a0->in_view = 1;
        a0->mode_flags &= 0xFFFE;
    }
    cutscene_joint_scale_by_class_obani(a0);
    switch (a0->state) {
    case 0: {
        vu0_q qa, qb, qp;
        gravity_direction_us(&a0->position, &tgt, 0);
        matrix_align_to_down(a0->matrix, &tgt, &pos);
        vec_set_length_us(&p0, &a0->matrix[2], 0.5f);
        vec_set_length_us(&p1, &a0->matrix[2], -4.0f);
        __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(a0->position));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(p0));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(p0) : "j"(qa));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(p1));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qb) : "j"(qb), "j"(qp));
        __asm__("sqc2 %1, %0" : "=m"(p1) : "j"(qb));
        if (coll_line_us(&p0, &p1, 2, (s32)a0, 0) != 0) {
            a0->position = D_L11_001E84E0_003AC568;
            gravity_direction_us(&a0->position, &p2, 0);
            matrix_align_to_down(a0->matrix, &p2, &p3);
        }
        moby_set_state(a0, 1, -1);
        if (D_001D5545 != 0) {
            moby_remove_us(a0);
            return;
        }
        break;
    }
    case 1:
        if (vec_distance_squared(&a0->position, &hero_us.pos) < 100.0f) {
            if (hero_us.ground_frames != 0) {
                moby_set_triggered(D_L11_001DEE1C_003AC568 + (v->moby_index << 8), 1);
                moby_set_state(a0, 2, -1);
            }
        }
        break;
    }
    if (a0->state != 0) {
        if (a0->cur_seq == 0 && timer_tick_us(&v->timer_11C) != 0) {
            v->timer_11C = (s32)rand_range_us(1200.0f, 2400.0f);
            if (a0->cur_seq != 2) {
                moby_anim_blend_us(a0, 2, 0, 10);
            }
        } else if (a0->anim_flags & 2) {
            if (a0->cur_seq != 0) {
                moby_anim_blend_us(a0, 0, 0, 10);
            }
        }
    }
    s0 = 0.02f;
    s1 = 0.3f;
    flag = 0;
    if (a0->cur_seq == 0) {
        f32 ang;
        flag = 1;
        if (vec_distance_xy_us(&a0->position, &hero_us.pos) < 8.0f) {
            ang = fast_atan2_us(hero_us.pickup_point.x - a0->position.x, hero_us.pickup_point.y - a0->position.y);
            ang = angle_between_us(a0->rotation.z, ang);
            if (ang < DEG_TO_RAD(90.0f)) {
                if (0.01f < vec_length_us(&hero_us.vel)) {
                    v->timer_114 = 120;
                } else {
                    timer_tick_us(&v->timer_114);
                }
            } else {
                goto z;
            }
        } else {
z:
            if (v->timer_114 != 0) {
                v->timer_114 = 0;
                *(vu0_q *)&v->target = *(vu0_q *)&hero_us.pickup_point;
            }
        }
        if (timer_tick_us(&v->timer_118) != 0) {
            v->timer_118 = (s32)rand_range_us(180.0f, 300.0f);
            ang = angle_add_us(a0->rotation.z, rand_range_us(-90.0f, 90.0f) * DEG_TO_RAD(1.0f));
            t = rand_range_us(0.0f, 30.0f) * DEG_TO_RAD(1.0f);
            dir_from_angles_us(&v->target, 6.0f, ang, t);
            {
                vu0_q qa, qb, qr;
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(v->target));
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(a0->position));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(v->target) : "j"(qr));
            }
        }
        if (v->timer_114 != 0) {
            s0 = 0.04f;
            s1 = 0.3f;
            *(vu0_q *)&tgt = *(vu0_q *)&hero_us.pickup_point;
        } else {
            tgt = v->target;
        }
    }
    if (flag != 0) {
        f32 ang, ang2;
        pos = a0->position;
        pos.z += 2.0f;
        vec_sub_ab(&d, &tgt, &pos);
        ang = angle_sub_us(fast_atan2_us(d.x, d.y), a0->rotation.z);
        ang2 = -fast_atan2_us(vec_length_xy_us(&d), d.z);
        if (DEG_TO_RAD(90.0f) < ang) {
            ang = DEG_TO_RAD(90.0f);
        } else if (ang < -DEG_TO_RAD(90.0f)) {
            ang = -DEG_TO_RAD(90.0f);
        }
        if (DEG_TO_RAD(30.0f) < ang2) {
            ang2 = DEG_TO_RAD(30.0f);
        } else if (ang2 < -DEG_TO_RAD(30.0f)) {
            ang2 = -DEG_TO_RAD(30.0f);
        }
        v->layer_0.target.y = ang2;
        v->layer_0.target.z = ang * 0.6f;
        v->layer_80.target.z = ang * 0.4f;
    }
    if ((&cheat_big_clank_us)[1] != 0) {
        v->layer_0.factor = 2.75f;
    }
    joint_layer_drive(a0, v, 0, s0, s1);
    joint_layer_drive(a0, &v->layer_80, 1, s0, s1);
    if (a0->in_view != 0) {
        if (vec_distance_squared(D_L11_001E1780_003AC568, &a0->position) < 1024.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 30;
        }
    }
}
/* localdecomp:end func_L11_003AC568 */
