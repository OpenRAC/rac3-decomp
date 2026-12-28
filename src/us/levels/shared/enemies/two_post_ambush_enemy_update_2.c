#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/enemies_types.h"
extern u8 D_L08_001D66B0_003A0288[8];
extern f32 D_L08_001DE280_003A0288;
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern void *thrown_explosive_spawn_us(void *, void *, void *, f32, f32);

/* localdecomp:start func_L08_003A0288 */


extern u8 *D_L08_001DF21C_003A0288;
extern TwoPostEnemyPath *D_L08_0021D140_003A0288[];
extern s32 level_current_us;
extern s32 D_L08_001DE270_003A0288;
__asm__(".extern D_L08_001DE270_003A0288, 4");
extern f32 D_L08_001DE274_003A0288;
__asm__(".extern D_L08_001DE274_003A0288, 4");
extern f32 D_L08_001DE278_003A0288;
__asm__(".extern D_L08_001DE278_003A0288, 4");
extern f32 D_L08_001DE27C_003A0288;
__asm__(".extern D_L08_001DE27C_003A0288, 4");
extern f32 D_L08_001DE284_003A0288;
__asm__(".extern D_L08_001DE284_003A0288, 4");
extern s32 D_L08_001DE288_003A0288;
__asm__(".extern D_L08_001DE288_003A0288, 4");
extern s32 D_L08_001DE28C_003A0288;
__asm__(".extern D_L08_001DE28C_003A0288, 4");
extern s32 D_L08_001DE290_003A0288;
__asm__(".extern D_L08_001DE290_003A0288, 4");
extern s32 two_post_enemy_strike_first_end_frame_us;
__asm__(".extern D_L08_001DE294, 4");
__asm__(".extern D_L08_001DE280_003A0288, 4");
extern f32 amoeboid_spit_speed;
__asm__(".extern D_L08_001DE298, 4");

extern s32 two_post_enemy_common_update(void *);
extern void aquatos_scaled_prop_update(void *);
extern s32 trigger_set_conditions_met(struct Moby *, s32);
extern s32 trigger_set_second_group_entered(struct Moby *, s32);
extern void enemy_death_8c4(void *);
extern void help_show_throttled_us(s32, u32);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(void *);
extern void moby_remove_us(void *);
extern void moby_killed_us(void *, s32, s32);
extern void crate_debris_spawn_us(u8 *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void walker_step_facing_point(void *, void *);
extern void ball_damage_pushed_at_joint(struct Moby *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern s32 walker_follow_path_by_index(void *, s32);
extern s32 sphere_in_view(void *, s32, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 anim_frame_reached_us(void *, f32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void death_list_add(void *, s32, s32);
extern void vec_jitter_us(void *, f32);
extern void moby_point_position_us(void *, s32, void *);

#define kill_3A1FA0(obj) { \
    u8 *o_ = (obj); \
    f32 a_ = 3.0f; \
    f32 b_ = 6.0f; \
    f32 c_ = -1.0f; \
    f32 d_ = 1.0f; \
    crate_debris_spawn_us(o_, 0x4FFF, D_L08_001D66B0_003A0288, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    crate_debris_spawn_us(o_, 0x4FFF, D_L08_001D66B0_003A0288, a_, b_, a_, b_, 0xFF, c_, c_, 0xB4, 0, 0, 0x23, d_, d_, 0, 3); \
    moby_killed_us(o_, 0, 3); \
    moby_remove_us(o_); \
}

#define kill_cur_3A1FA0(st) { \
    s32 idx_ = (st)->post_index ? (st)->moby_index2 : (st)->moby_index; \
    if (idx_ != -1) { \
        kill_3A1FA0(D_L08_001DF21C_003A0288 + (idx_ << 8)) \
        if ((st)->post_index == 0) { \
            (st)->moby_index = -1; \
        } else { \
            (st)->moby_index2 = -1; \
        } \
    } \
}

/* Update of a level 8 enemy that works from two posts, each with its own path, area and linked
   object: it moves to a free post, walks toward its target, lobs shots, strikes up close, returns
   home, and breaks the linked objects when it uses them or dies. */
void two_post_ambush_enemy_update_us(struct Moby *m) {
    struct TwoPostAmbushEnemyVars *st = m->pvar;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    s32 i;
    s32 t;
    s32 fl;
    s32 k;
    s32 r;
    TwoPostEnemyPath *p;
    f32 d0;
    f32 dz;
    f32 f;

    if (two_post_enemy_common_update(m) != 0) {
        moby_remove_us(m);
        return;
    }
    switch (m->behavior) {
    case 3:
        fl = 0;
        if (trigger_set_conditions_met(m, 0)) {
            fl = 1;
            st->post_index = 0;
        } else if (trigger_set_conditions_met(m, 1)) {
            st->post_index = 1;
            fl = 1;
        }
        if (st->unk_320 != 0) {
            if (point_in_shape_group(&st->target_info.position, st->shape_group_2D8)) {
                moby_set_state(m, 1, 0);
            }
        }
        if (st->unk_324 != 0) {
            if (point_in_shape_group(&st->target_info.position, st->shape_group_2F0)) {
                moby_set_state(m, 1, 0);
            }
        }
        if (fl) {
            s32 cur;
            ((struct { u8 _p[0x320]; s32 v[2]; } *)st)->v[st->post_index] = 1;
            m->mode_flags &= 0xFFBE;
            m->mode_flags |= m->pclass->mode_flags & 0x1000;
            m->collision = m->pclass->collision;
            moby_set_state(m, 4, 1);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
            cur = st->post_index ? st->moby_index2 : st->moby_index;
            if (cur != -1) {
                moby_set_state(m, 2, 1);
            }
        }
        break;
    case 0:
        if (st->target_info.valid == 1) {
            if (trigger_set_second_group_entered(m, 0)) {
                st->post_index = 0;
                if (st->unk_320 == 0) {
                    moby_set_state(m, 0xB, 3);
                } else {
                    moby_set_state(m, 4, 1);
                    if (m->cur_seq != 2) {
                        moby_anim_blend_us(m, 2, 0, 10);
                    }
                }
            } else if (trigger_set_second_group_entered(m, 1)) {
                st->post_index = 1;
                if (st->unk_324 == 0) {
                    moby_set_state(m, 0xB, 3);
                } else {
                    moby_set_state(m, 4, 1);
                    if (m->cur_seq != 2) {
                        moby_anim_blend_us(m, 2, 0, 10);
                    }
                }
            }
        }
        break;
    case 1:
        if (st->target_info.valid != 1 && moby_substate_entered(m) == 0) {
            moby_set_state(m, 6, 0);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
            st->give_up_timer = rand_int_us(0x244, 0x258);
        }
        ball_damage_pushed(m, &m->position, 0x10000, 0, 1, 0, amoeboid_spit_speed, 8.0f, 1.0f);
        break;
    case 2:
        t = enemy_knockback_update(m, &st->reaction);
        if (moby_state_entered(m) && m->prev_state == 2) {
            kill_cur_3A1FA0(st)
        }
        if (t & 1) {
            enemy_death_8c4(m);
            death_list_add(m, 7, 0);
            { vu0_v4 *p20 = &v20;
            vu0_v4 *p10 = &v10;
            for (i = 4; i < 8; i++) {
                moby_point_position_us(m, i, p20);
                v10 = v20;
                v10.w = 5.0f;
                if (sphere_in_view(p10, 0, 255.0f) >= 0) {
                    ambush_enemy_burst_effect_us(m, p20);
                }
            } }
            if (st->moby_index != -1) {
                kill_3A1FA0(D_L08_001DF21C_003A0288 + (st->moby_index << 8))
            }
            if (st->moby_index2 != -1) {
                kill_3A1FA0(D_L08_001DF21C_003A0288 + (st->moby_index2 << 8))
            }
            return;
        }
        if (t & 2) {
            if (st->target_info.valid == 1) {
                moby_set_state(m, 4, 1);
                if (m->cur_seq != 2) {
                    moby_anim_blend_us(m, 2, 0, 10);
                }
            } else {
                moby_set_state(m, 1, 0);
                st->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }

    switch (m->state) {
    case 1:
        if (moby_state_entered(m) && m->cur_seq != 1) {
            moby_anim_blend_us(m, 1, 0, 10);
        }
        break;
    case 2:
        if (st->post_index != 0 && st->unk_2E8 == -1) {
            st->post_index = 0;
        }
        { s32 n2 = st->post_index ? st->unk_2E8 : st->unk_2D0;
        p = D_L08_0021D140_003A0288[n2]; }
        if (moby_state_entered(m)) {
            if (level_current_us == 8) {
                help_show_throttled_us(0xB76, 0x4650);
            }
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 10);
            }
            d0 = dist2_xy(&p->pt[0], &st->point2);
            if (dist2_xy((u8 *)p + (p->n << 4), &st->point2) < d0) {
                m->position.x = p->pt[p->n - 1].x;
                m->position.y = p->pt[p->n - 1].y;
            } else {
                m->position.x = p->pt[0].x;
                m->position.y = p->pt[0].y;
            }
            m->rotation.z = fast_atan2_us(st->target_info.position.x - m->position.x, st->target_info.position.y - m->position.y);
        }
        if (anim_frame_reached_us(m, 20.0f) && m->prev_seq == 0) {
            u8 *o;
            if (st->post_index != 0) {
                o = D_L08_001DF21C_003A0288 + (st->moby_index2 << 8);
            } else {
                o = D_L08_001DF21C_003A0288 + (st->moby_index << 8);
            }
            if (st->moby_index == -1 && st->post_index == 0 && st->moby_index2 != -1) {
                o = D_L08_001DF21C_003A0288 + (st->moby_index2 << 8);
            }
            kill_3A1FA0(o)
            if (st->post_index == 0) {
                st->moby_index = -1;
            } else {
                st->moby_index2 = -1;
            }
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        }
        break;
    case 4:
        if (st->post_index != 0 && st->unk_2E8 == -1) {
            st->post_index = 0;
        }
        if (st->post_index == 0 && st->moby_index != -1) {
            kill_3A1FA0(D_L08_001DF21C_003A0288 + (st->moby_index << 8))
            if (st->post_index == 0) {
                st->moby_index = -1;
            }
        } else if (st->post_index != 0 && st->moby_index2 != -1) {
            kill_3A1FA0(D_L08_001DF21C_003A0288 + (st->moby_index2 << 8))
            if (st->post_index != 0) {
                st->moby_index2 = -1;
            }
        }
        k = st->post_index ? st->unk_2E8 : st->unk_2D0;
        if (moby_state_entered(m)) {
            st->walker.flags &= ~4;
            st->walker.flags &= ~0x10;
            st->walker.step_up = 0.7f;
            st->walker.step_down = 0.7f;
            m->mode_flags &= 0xFEFF;
            st->walker.max_slope = DEG_TO_RAD(720.0f);
            st->walker.flags |= 3;
            if (k != -1) {
                p = D_L08_0021D140_003A0288[k];
                d0 = dist2_xy(&p->pt[0], &st->point2);
                if (dist2_xy((u8 *)p + (p->n << 4), &st->point2) < d0) {
                    walker_set_path(m, p, 0, 0);
                } else {
                    walker_set_path(m, p, p->n - 1, p->n - 1);
                }
            }
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        }
        if (k == -1) {
            walker_step_facing_point(m, &st->target_info.position);
            if (vec_distance_xy_us(&m->position, &st->target_info.position) < D_L08_001DE284_003A0288) {
                moby_set_state(m, 9, -1);
                if (m->cur_seq != 6) {
                    moby_anim_blend_us(m, 6, 0, 10);
                }
            }
        } else {
            dz = fabs_asm(m->position.z - st->target_info.position.z);
            r = walker_follow_path_by_index(m, k);
            if (vec_distance_xy_us(&m->position, &st->target_info.position) < D_L08_001DE284_003A0288) {
                moby_set_state(m, 9, -1);
                if (m->cur_seq != 6) {
                    moby_anim_blend_us(m, 6, 0, 10);
                }
            } else if (r != 0 || m->state_time >= 0x3D || dz > 3.0f) {
                moby_set_state(m, 7, -1);
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 10);
                }
            }
            if (vec_distance_xy_us(&m->position, &st->target_info.position) < 6.0f) {
                moby_set_state(m, 7, -1);
                if (m->cur_seq != 4) {
                    moby_anim_blend_us(m, 4, 0, 10);
                }
            }
        }
        if (!point_in_shape_group(&st->target_info.position, st->post_index ? st->shape_group_2F0 : st->shape_group_2D8)) {
            moby_set_state(m, 6, -1);
            if (m->cur_seq != 3) {
                moby_anim_blend_us(m, 3, 0, 10);
            }
        }
        ball_damage_pushed(m, &m->position, 0x10000, 0, 1, 0, amoeboid_spit_speed, 8.0f, 1.0f);
        break;
    case 6:
        if (moby_state_entered(m) && m->cur_seq != 3) {
            moby_anim_blend_us(m, 3, 0, 10);
        }
        walker_step_facing_point(m, &st->point2);
        if (vec_distance_xy_us(&m->position, &st->point2) < st->walker.stop_distance) {
            moby_set_state(m, 1, 0);
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 10);
            }
        }
        break;
    case 7:
        walker_turn_towards(m, fast_atan2_us(st->target_info.position.x - m->position.x, st->target_info.position.y - m->position.y));
        if (moby_state_entered(m) && m->cur_seq != 4) {
            moby_anim_blend_us(m, 4, 0, 10);
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 8, -1);
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 3);
            }
        }
        break;
    case 8:
        walker_turn_towards(m, fast_atan2_us(st->target_info.position.x - m->position.x, st->target_info.position.y - m->position.y));
        if (moby_state_entered(m)) {
            st->counter = 0;
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        }
        if (D_L08_001DE278_003A0288 < moby_anim_frame_number(m) && st->counter < D_L08_001DE270_003A0288) {
            f32 dist = vec_distance_xy_us(&m->position, &st->target_info.position);
            f32 sp;
            vu0_v4 *pv = &v10;
            v10 = *(vu0_v4 *)&st->target_info.position;
            if (st->counter != 0) {
                vec_jitter_us(pv, D_L08_001DE274_003A0288 * dist);
            }
            sp = D_L08_001DE27C_003A0288 * dist;
            moby_point_position_us(m, 2, &v20);
            sp = sp * NTSC_FRAME_TIME;
            vec_sub_ab(&v30, &v10, &v20);
            vec_set_length_us(&v30, &v30, sp);
            v30.z = ballistic_launch_vz(&v20, pv, 0, sp, -(D_L08_001DE280_003A0288 * 0.00027777778f));
            thrown_explosive_spawn_us(&v20, &v30, m, (f32)st->damage_record.damage, D_L08_001DE280_003A0288);
            (st->counter)++;
        }
        break;
    case 9:
        if (moby_state_entered(m) && m->cur_seq != 6) {
            moby_anim_blend_us(m, 6, 0, 10);
        }
        walker_turn_towards(m, fast_atan2_us(st->target_info.position.x - m->position.x, st->target_info.position.y - m->position.y));
        f = moby_anim_frame_number(m);
        if (f < (f32)two_post_enemy_strike_first_end_frame_us && (f32)D_L08_001DE290_003A0288 < f) {
            ball_damage_pushed_at_joint(m, 0, 1, 0, 1, 0, 1.0f, 5.0f, 1.5f);
        }
        if (f < (f32)D_L08_001DE28C_003A0288 && (f32)D_L08_001DE288_003A0288 < f) {
            ball_damage_pushed_at_joint(m, 1, 1, 0, 1, 0, 1.0f, 5.0f, 1.5f);
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 4, -1);
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 10);
            }
        }
        break;
    }
    aquatos_scaled_prop_update(m);
}
/* localdecomp:end func_L08_003A0288 */
