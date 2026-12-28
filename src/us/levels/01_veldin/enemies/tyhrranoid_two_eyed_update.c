#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/moby_types.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"
#include "pvars/veldin.h"

/* localdecomp:start func_L01_00353358 */
#include "vu0.h"

extern struct Hero hero_us;
extern s32 level_current_us;
extern u8 *moby_array_base_veldin_us;
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame_us;
__asm__(".extern D_L01_001DD5F4, 4");
extern f32 tyhrranoid_two_eyed_jump_apex_frame_us;
__asm__(".extern D_L01_001DD5F8, 4");
extern f32 tyhrranoid_two_eyed_jump_land_frame_us;
__asm__(".extern D_L01_001DD5FC, 4");
extern f32 tyhrranoid_two_eyed_grow_step_us;
__asm__(".extern D_L01_001DD614, 4");
extern f32 tyhrranoid_two_eyed_jump_drag_us;
__asm__(".extern D_L01_001DD61C, 4");
extern f32 tyhrranoid_two_eyed_shot_speed_us;
__asm__(".extern D_L01_001DD620, 4");
extern f32 tyhrranoid_two_eyed_ready_anim_rate_us;
__asm__(".extern D_L01_001DD624, 4");
extern s32 tyhrranoid_two_eyed_burst_shots_us;
__asm__(".extern D_L01_001DD628, 4");
extern void tyhrranoid_two_eyed_death_callback(void *);

extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_angle_us(void);
extern s32 timer_tick_us(void *);
extern s32 timer_tick_short_us(void *);
extern f32 vec_length_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void *moby_spawn_us(s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void approach_eased_us(void *, f32, f32, f32, f32, void *);
extern void death_list_add(struct Moby *, s32, void *);
extern s32 tyhrranoid_two_eyed_perceive(u8 *);
extern void tyhrranoid_two_eyed_die(void *);
extern void tyhrranoid_two_eyed_remove(u8 *, s32);
extern void tyhrranoid_two_eyed_post_update(struct Moby *);
extern void tyhrranoid_two_eyed_drop_in(struct Moby *, void *, f32);
extern s32 arc_shot_spawn_us(void *, void *, void *, s32, s32, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern f32 rand_range_signed_us(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(struct Moby *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached_us(struct Moby *, f32);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void moby_follow_parent(void *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update_us(struct Moby *, void *, s32, s32);
extern void nav_goal_set_moby(struct Moby *, void *, void *);
extern void nav_goal_set_point(struct Moby *, void *, void *);
extern u8 *path_node_nearest(struct Moby *, void *, s32, void *);
extern u8 *path_node_next(struct Moby *, void *, void *, void *, void *);
extern void walker_step_weaving(struct Moby *, void *, f32);
extern void walker_step(struct Moby *, void *, f32);
extern s32 walker_step_in_place(struct Moby *);
extern s32 walker_step_in_place_yaw(struct Moby *, f32);
extern s32 walker_move_by(struct Moby *, void *);
extern void walker_turn_towards(struct Moby *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(struct Moby *, s32);
extern s32 walker_jump_step_us(struct Moby *, f32, f32, f32);


/*
 * Update for the Two-Eyed Tyhrranoid. After perception it runs two switches: the sub-state decides
 * when to wake, drop in or change tactics, and the state carries out the current action, such as
 * wandering, chasing, path following, shooting and jumping.
 */
void tyhrranoid_two_eyed_update_us(struct Moby *m) {
    vu0_v4 s0, s10, s20, s30;
    struct TyhrranoidTwoEyedVars *pv;

    pv = m->pvar;
    if (tyhrranoid_two_eyed_perceive((u8 *)m) != 0) {
        tyhrranoid_two_eyed_remove((u8 *)m, 1);
        return;
    }
    *(vu0_q *)&s0 = *(vu0_q *)&m->position;
    switch (m->behavior) {
    case 0: {
        u8 *e = moby_array_base_veldin_us + (pv->linked_index << 8);
        if (pv->alerted != 0) {
            if ((level_current_us == 1 || level_current_us == 0x60) && *(s32 *)&pv->unk_360 == 0) {
                *(u8 **)&pv->unk_360 = moby_spawn_us(0x1AA2, 0x80);
                moby_follow_parent(*(u8 **)&pv->unk_360, m);
                *(s32 *)&pv->unk_240 = *(s32 *)&pv->unk_360;
            }
            m->collision = m->pclass->collision;
            tyhrranoid_two_eyed_drop_in(m, &*(vu0_q *)&m->position, *(f32 *)&pv->unk_35C);
        } else if (moby_is_triggered(e) != 0) {
            moby_set_state(m, 7, 1);
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, rand_int_us(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (moby_substate_entered(m) != 0 && pv->unk_350 == 0) {
            pv->react_delay = rand_int_us(0, 0x28);
        }
        if (pv->target_info.valid == 1 && timer_tick_short_us(&pv->react_delay) != 0) {
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0xB, 3);
            if (pv->path_index != -1) {
                moby_set_state(m, 0xA, -1);
            }
        } else if (pv->alerted != 0 && timer_tick_short_us(&pv->react_delay) != 0) {
            moby_set_state(m, m->state, 2);
            pv->alerted = 0;
            if (pv->timer_2F0 < 300) {
                pv->timer_2F0 = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 2:
        if (pv->target_info.valid == 1) {
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0xB, 3);
        } else if (pv->timer_2F0 == 0) {
            moby_set_state(m, m->state, 1);
        }
        break;
    case 3:
        if (pv->target_info.valid != 1 && moby_substate_entered(m) == 0 && m->state != 1) {
            moby_set_state(m, 7, 2);
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, rand_int_us(0, 0xA), 10);
            }
            pv->timer_2F0 = rand_int_us(0x30C, 0x384);
        }
        break;
    case 7: {
        s32 r = enemy_knockback_update(m, &pv->unk_160[0]);
        if ((r & 1) || (m->state_time >= 121 && pv->damage.health <= 0.0f)) {
            tyhrranoid_two_eyed_die(m);
            death_list_add(m, 0, tyhrranoid_two_eyed_death_callback);
            return;
        }
        if (r & 2) {
            if (pv->target_info.valid == 1) {
                if (m->cur_seq != 0x13) {
                    moby_anim_blend_us(m, 0x13, 0, 10);
                }
                moby_set_state(m, 0xB, 3);
            } else {
                moby_set_state(m, 9, 2);
                pv->timer_2F0 = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }
    }

    switch (m->state) {
    case 6:
        if (m->anim_flags & 2) {
            moby_set_state(m, 7, -1);
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, 0, 10);
            }
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(2.0f, 6.0f);
            qzero(&*(u8 *)&pv->unk_330);
            pv->unk_330 = fast_cos_us(a) * r;
            pv->unk_334 = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->unk_330, &*(u8 *)&pv->unk_330, &*(u8 *)&pv->ignore_hero_state);
            if (pv->area_index != -1 && point_in_shape_group(&*(u8 *)&pv->unk_330, pv->area_index) == 0) {
                *(vu0_q *)&pv->unk_330 = *(vu0_q *)&pv->ignore_hero_state;
            }
            pv->unk_340 = rand_int_us(0x12C, 0x212);
            walker_set_params(m, 0.00249999994f, 0.0250000022f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, &*(u8 *)&pv->unk_330, m->rotation.z);
        angle_approach(&m->rotation.z, fast_atan2_us(pv->unk_330 - m->position.x, pv->unk_334 - m->position.y),
                          (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, &pv->unk_31C[0], 0);
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->unk_330) < 0.75f) {
            f32 a = rand_angle_us();
            f32 r = rand_range_us(2.0f, 6.0f);
            qzero(&*(u8 *)&pv->unk_330);
            pv->unk_330 = fast_cos_us(a) * r;
            pv->unk_334 = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->unk_330, &*(u8 *)&pv->unk_330, &*(u8 *)&pv->ignore_hero_state);
            if (pv->area_index != -1 && point_in_shape_group(&*(u8 *)&pv->unk_330, pv->area_index) == 0) {
                *(vu0_q *)&pv->unk_330 = *(vu0_q *)&pv->ignore_hero_state;
            }
        }
        if (timer_tick_us(&*(u8 *)&pv->unk_340) != 0) {
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 0, 10);
            }
            moby_set_state(m, 6, -1);
        }
        break;
    case 4:
        if (moby_substate_entered(m) != 0) {
            pv->position.z = m->position.z;
        }
        if (m->prev_seq == 3) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, 0.0f);
                vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
            }
            if (t > 2.0f) {
                approach_eased_us(&s10.z, pv->position.z + 1.0f, 0.09375f, 0.15625f, 0.0625f, &*(u8 *)&pv->unk_310);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
                walker_move_by(m, &s20);
                walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y));
            }
        }
        if (m->anim_flags & 2) {
            pv->unk_310 = 0;
            moby_set_state(m, 5, -1);
            if (m->cur_seq != 8) {
                moby_anim_blend_us(m, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = moby_anim_frame_number(m);
        if (t < 22.0f) {
            vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, 0.0f);
            vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
        }
        if (t < 15.0f) {
            walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y));
            approach_eased_us(&s10.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &*(u8 *)&pv->unk_310);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
            walker_move_by(m, &s20);
        }
        if (m->anim_flags & 2) {
            pv->unk_310 = 0;
            moby_set_state(m, 0xB, -1);
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 8);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(m) != 0) {
            f32 a = angle_add_us(m->rotation.z, rand_range_signed_us(60.0f, 80.0f) * DEG_TO_RAD(1.0f));
            f32 r = rand_range_us(3.0f, 4.0f);
            qzero(&*(u8 *)&pv->position);
            pv->position.x = fast_cos_us(a) * r;
            pv->position.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->position, &*(vu0_q *)&m->position, &*(u8 *)&pv->position);
            walker_set_params(m, 0.00249999994f, 0.0250000022f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        walker_step(m, &*(u8 *)&pv->position, m->rotation.z);
        angle_approach(&m->rotation.z, fast_atan2_us(pv->position.x - m->position.x, pv->position.y - m->position.y),
                          (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME, &pv->unk_31C[0], 0);
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->position) < 0.75f) {
            f32 a = angle_add_us(m->rotation.z, rand_range_signed_us(60.0f, 80.0f) * DEG_TO_RAD(1.0f));
            f32 r = rand_range_us(3.0f, 4.0f);
            qzero(&*(u8 *)&pv->position);
            pv->position.x = fast_cos_us(a) * r;
            pv->position.y = fast_sin_us(a) * r;
            vec_add_ab(&*(u8 *)&pv->position, &*(vu0_q *)&m->position, &*(u8 *)&pv->position);
        }
        if (angle_between_us(m->rotation.z, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(110.0f)
            || hero_us.speed_own_b > 0.0250000022f) {
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 6);
            }
            moby_set_state(m, 0xB, -1);
        }
        break;
    case 11: {
        f32 d;
        if (moby_state_entered(m) != 0) {
            nav_goal_set_moby(m, pv->target_info.target, &pv->nav_goal.waypoint.x);
            walker_set_params(m, 0.00222222228f, 0.0833333358f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        d = fabs_asm(m->position.z - pv->target_info.position.z);
        if (pv->unk_368 != 0) {
            walker_turn_towards(m, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y));
        } else {
            nav_goal_update_us(m, &pv->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(m, &pv->nav_goal.waypoint.x, pv->weave_angle);
        }
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 2.5f) {
            if (angle_between_us(m->rotation.z, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(20.0f)) {
                moby_set_state(m, 0x10, -1);
                if (m->cur_seq != 3) {
                    moby_anim_blend_us(m, 3, 0, 10);
                }
            }
        }
        if (*(s32 *)&pv->unk_360 != 0) {
            if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 7.0f) {
                if (angle_between_us(m->rotation.z, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(20.0f)) {
                    pv->unk_364 = 0;
                    moby_set_state(m, 0xC, -1);
                    if (m->cur_seq != 0xF) {
                        moby_anim_blend_us(m, 0xF, 0, 10);
                    }
                }
            }
            if (pv->unk_368 != 0) {
                if (angle_between_us(m->rotation.z, fast_atan2_us(pv->target_info.position.x - m->position.x, pv->target_info.position.y - m->position.y)) < DEG_TO_RAD(20.0f)) {
                    pv->unk_364 = 0;
                    moby_set_state(m, 0xC, -1);
                    if (m->cur_seq != 0xF) {
                        moby_anim_blend_us(m, 0xF, 0, 10);
                    }
                }
            }
        }
        if (d > 5.0f) {
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 10);
            }
            moby_set_state(m, 0x17, -1);
        }
        break;
    }
    case 23:
        if (moby_state_entered(m) != 0) {
            TyhrranoidTwoEyedUpdateNode *n;
            pv->unk_458 = 0;
            pv->unk_454 = 0;
            n = path_node_nearest(m, &pv->unk_3F0[0], pv->unk_36C[0], &pv->unk_420);
            pv->unk_450 = n;
            *(vu0_q *)&s10 = n->unk_10;
            nav_goal_set_point(m, &s10, &pv->nav_goal.waypoint.x);
            walker_set_params(m, 0.00222222228f, 0.0833333358f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (pv->unk_458 == 0) {
            nav_goal_update_us(m, &pv->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(m, &pv->nav_goal.waypoint.x, pv->weave_angle);
        } else {
            walker_step_weaving(m, pv->unk_450 + 0x10, pv->weave_angle);
        }
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, pv->unk_450 + 0x10) <= 1.0f) {
            pv->unk_458 = 1;
            *(vu0_q *)&s10 = *(vu0_q *)&pv->target_info.position.x;
            pv->unk_450 = path_node_next(m, pv->unk_450, &pv->unk_420, &*(u8 *)&pv->unk_454, &s10);
            if (pv->unk_450 == 0) {
                moby_set_state(m, 0xB, -1);
                if (m->cur_seq != 0x13) {
                    moby_anim_blend_us(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.138888896f, 0.0250000022f, (DEG_TO_RAD(260.0f) * NTSC_FRAME_TIME_SQUARED), DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
            m->anim_speed = tyhrranoid_two_eyed_ready_anim_rate_us;
        }
        if (m->anim_flags & 2) {
            moby_set_state(m, 0xD, -1);
            if (m->cur_seq != 0x10) {
                moby_anim_blend_us(m, 0x10, 0, 4);
            }
        }
        walker_step_in_place_yaw(m, fast_atan2_us(((struct Moby *)pv->target_info.target)->position.x - m->position.x,
                                         ((struct Moby *)pv->target_info.target)->position.y - m->position.y));
        break;
    case 13:
        if ((m->anim_flags & 2) && tyhrranoid_two_eyed_burst_shots_us < pv->unk_364) {
            moby_set_state(m, 0xE, -1);
            if (m->cur_seq != 0x11) {
                moby_anim_blend_us(m, 0x11, 0, 10);
            }
        }
        if (anim_frame_reached_us(m, 1.0f) != 0 && m->prev_seq == 0x10) {
            m->anim_speed = 0.5f;
            pv->unk_364 = pv->unk_364 + 1;
            moby_point_position_us(*(u8 **)&pv->unk_360, 0, &s10);
            if (pv->target_info.target != (u8 *)hero_us.body_moby) {
                vec_sub_ab(&s20, &*(u8 *)&pv->target_info.position.x, &s10);
            } else {
                vec_sub_ab(&s20, &hero_us.body_center, &s10);
                vec_set_length_us(&s20, &s20, tyhrranoid_two_eyed_shot_speed_us);
            }
            moby_play_sound_us(8, 0, m);
            arc_shot_spawn_us(*(u8 **)&pv->unk_360, &s10, &s20, 0, -1, (f32)pv->damage.damage);
        }
        walker_step_in_place(m);
        break;
    case 14:
        if (m->anim_flags & 2) {
            moby_set_state(m, 0xB, -1);
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 10);
            }
        }
        break;
    case 10:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00222222228f, 0.0833333358f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 5.0f) {
            moby_set_state(m, 0xC, -1);
            if (m->cur_seq != 0xF) {
                moby_anim_blend_us(m, 0xF, 0, 10);
            }
        }
        if (walker_follow_path_by_index(m, pv->path_index) != 0) {
            if (vec_distance_xy_us(&*(vu0_q *)&m->position, &*(u8 *)&pv->target_info.position.x) < 5.0f) {
                moby_set_state(m, 0xC, -1);
                if (m->cur_seq != 0xF) {
                    moby_anim_blend_us(m, 0xF, 0, 10);
                }
            } else {
                moby_set_state(m, 0xB, -1);
                if (m->cur_seq != 0x13) {
                    moby_anim_blend_us(m, 0x13, 0, 10);
                }
            }
        }
        break;
    case 16:
        if (moby_substate_entered(m) != 0) {
            pv->position.z = m->position.z;
        }
        if (m->prev_seq == 3) {
            f32 t = moby_anim_frame_number(m);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, 0.125f);
                vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
            }
            if (t > 2.0f) {
                *(vu0_q *)&s30 = *(vu0_q *)&m->position;
                if (pv->damage.infected != 0) {
                    ball_damage_pushed_at_joint(m, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(m, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                approach_eased_us(&s10.z, pv->position.z + 0.5f, 0.09375f, 0.15625f, 0.0625f, &*(u8 *)&pv->unk_310);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->rotation.z);
            }
        } else {
            walker_step_in_place_yaw(m, m->rotation.z);
        }
        if (m->anim_flags & 2) {
            pv->unk_310 = 0;
            moby_set_state(m, 0x12, -1);
            if (m->cur_seq != 4) {
                moby_anim_blend_us(m, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (moby_state_entered(m) != 0) {
            pv->unk_314 = 0.083333336f;
        }
        t = moby_anim_frame_number(m);
        if (t > 15.0f) {
            pv->unk_314 = pv->unk_314 - 0.004f;
        }
        if (t < 22.0f) {
            vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, pv->unk_314);
            vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
        }
        if (t < 15.0f) {
            approach_eased_us(&s10.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &*(u8 *)&pv->unk_310);
        }
        if (t < 22.0f) {
            vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
            walker_move_by(m, &s20);
        } else {
            walker_step_in_place_yaw(m, m->rotation.z);
        }
        if (m->anim_flags & 2) {
            pv->unk_310 = 0;
            moby_set_state(m, 0x13, -1);
            if (m->cur_seq != 0xB) {
                moby_anim_blend_us(m, 0xB, 8, 8);
            }
        }
        break;
    }
    case 18: {
        f32 t = moby_anim_frame_number(m);
        if (t < 7.0f) {
            vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, -0.14285715f);
            vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
        }
        if (t < 7.0f) {
            approach_eased_us(&s10.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), (10.0f / 60.0f / 7.0f), 0.17857143f, (20.0f / 60.0f / 7.0f), &*(u8 *)&pv->unk_310);
        }
        if (t < 7.0f) {
            vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
            walker_move_by(m, &s20);
        } else {
            walker_step_in_place_yaw(m, m->rotation.z);
        }
        if (anim_frame_reached_us(m, 10.0f) != 0) {
            pv->unk_310 = 0;
            moby_set_state(m, 0x14, -1);
            if (m->cur_seq != 6) {
                moby_anim_blend_us(m, 6, 1, 4);
            }
        }
        break;
    }
    case 20:
        if (moby_state_entered(m) != 0) {
            pv->position.z = m->position.z;
        }
        if (m->prev_seq == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, -0.071428575f);
                vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased_us(&s10.z, pv->position.z + 0.75f, 0.09375f, 0.1875f, 0.09375f, &*(u8 *)&pv->unk_310);
            }
            if (t == 12.0f) {
                pv->unk_310 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased_us(&s10.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &*(u8 *)&pv->unk_310);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->rotation.z);
            }
            if (m->anim_flags & 2) {
                moby_set_state(m, 0xB, -1);
                if (m->cur_seq != 0x13) {
                    moby_anim_blend_us(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 1:
        if (moby_state_entered(m) != 0) {
            pv->position.z = m->position.z;
        }
        if (m->prev_seq == 6) {
            f32 t = moby_anim_frame_number(m);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length_us(&s30, &*(u8 *)&m->matrix[0].x, -0.071428575f);
                vec_add_ba(&s10, &*(vu0_q *)&m->position, &s30);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased_us(&s10.z, pv->position.z + 0.75f, 0.09375f, 0.1875f, 0.09375f, &*(u8 *)&pv->unk_310);
            }
            if (t == 12.0f) {
                pv->unk_310 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                m->anim_speed = 0.5f;
                approach_eased_us(&s10.z, raycast_down_height_us(&*(vu0_q *)&m->position, 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &*(u8 *)&pv->unk_310);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&s20, &s10, &*(vu0_q *)&m->position);
                walker_move_by(m, &s20);
            } else {
                walker_step_in_place_yaw(m, m->rotation.z);
            }
            if (m->anim_flags & 2) {
                m->anim_speed = 1.0f;
                moby_set_state(m, 0xB, -1);
                if (m->cur_seq != 0x13) {
                    moby_anim_blend_us(m, 0x13, 0, 6);
                }
            }
        }
        break;
    case 21:
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->anim_flags & 2) {
            moby_set_state(m, 0xB, -1);
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 6);
            }
        }
        break;
    case 19:
        if (moby_state_entered(m) != 0) {
            pv->react_delay = 0;
        }
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, 0, 6);
            }
            moby_set_state(m, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (moby_state_entered(m) != 0) {
            pv->react_delay = 0;
        }
        walker_step_in_place_yaw(m, m->rotation.z);
        if (m->anim_flags & 2) {
            if (m->cur_seq != 0x12) {
                moby_anim_blend_us(m, 0x12, 0, 4);
            }
            moby_set_state(m, 8, -1);
        }
        break;
    case 25: {
        struct Moby *o;
        f32 t;
        if (moby_state_entered(m) != 0) {
            pv->light_hit_share = 2.0f;
            pv->heavy_hit_share = 2.0f;
        }
        if (pv->unk_358 < 1.0f) {
            pv->unk_358 = pv->unk_358 + tyhrranoid_two_eyed_grow_step_us;
            if (pv->unk_358 > 1.0f) {
                pv->unk_358 = 1.0f;
            }
            m->scale = m->pclass->scale * pv->unk_358;
        }
        pv->walker_speed = pv->walker_speed * tyhrranoid_two_eyed_jump_drag_us;
        t = pv->unk_118;
        *(s32 *)&pv->unk_118 = 0;
        vec_set_length_us(&pv->unk_A4[108], &pv->unk_A4[108], pv->walker_speed);
        pv->unk_118 = t;
        pv->gravity = 0.00272222236f;
        if (0.0f < t) {
            pv->gravity = 0.00136111118f;
        }
        if (pv->unk_354 != 0) {
            ((struct Moby *)pv->unk_354)->collision = 0;
        }
        if (walker_jump_step_us(m, tyhrranoid_two_eyed_jump_takeoff_frame_us, tyhrranoid_two_eyed_jump_apex_frame_us, tyhrranoid_two_eyed_jump_land_frame_us) != 0) {
            m->anim_speed = 1.0f;
            walker_step_in_place(m);
            pv->gravity = 0.00272222236f;
            pv->heavy_hit_share = 0.75f;
            pv->light_hit_share = 0.2f;
            moby_set_state(m, 0xB, 3);
            if (m->cur_seq != 0x13) {
                moby_anim_blend_us(m, 0x13, rand_int_us(0, 0x14), 0);
            }
        }
        if ((o = (struct Moby *)pv->unk_354) != 0) {
            o->collision = o->pclass->collision;
        }
        break;
    }
    }
    vec_sub_ab(&s10, &s0, &*(vu0_q *)&m->position);
    if (vec_length_us(&s10) < pv->max_speed * 0.5f) {
        pv->nav_goal.stuck_frames++;
    }
    tyhrranoid_two_eyed_post_update(m);
}
/* localdecomp:end func_L01_00353358 */
