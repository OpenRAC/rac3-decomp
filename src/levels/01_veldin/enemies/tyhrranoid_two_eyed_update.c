#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/01_veldin/enemies/tyhrranoid_two_eyed_update.h"
#include "pvars/veldin.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/veldin_records.h"
#include "structs/moby_types.h"
#include "structs/enemies_types.h"

/* localdecomp:start func_L01_00353EA0 */
#include "vu0.h"

extern struct Hero hero;
extern s32 level_current;
extern u8 *moby_array;
extern f32 tyhrranoid_two_eyed_jump_takeoff_frame;
__asm__(".extern D_L01_001DD5B4, 4");
extern f32 tyhrranoid_two_eyed_jump_apex_frame;
__asm__(".extern D_L01_001DD5B8, 4");
extern f32 tyhrranoid_two_eyed_jump_land_frame;
__asm__(".extern D_L01_001DD5BC, 4");
extern f32 tyhrranoid_two_eyed_grow_step;
__asm__(".extern D_L01_001DD5D4, 4");
extern f32 tyhrranoid_two_eyed_jump_drag;
__asm__(".extern D_L01_001DD5DC, 4");
extern f32 tyhrranoid_two_eyed_shot_speed;
__asm__(".extern D_L01_001DD5E0, 4");
extern f32 tyhrranoid_two_eyed_ready_anim_rate;
__asm__(".extern D_L01_001DD5E4, 4");
extern s32 tyhrranoid_two_eyed_burst_shots;
__asm__(".extern D_L01_001DD5E8, 4");
extern void tyhrranoid_two_eyed_death_callback(void *);

extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern f32 vec_length(void *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void death_list_add(struct Moby *, s32, void *);
extern s32 tyhrranoid_two_eyed_perceive(struct Moby *);
extern void tyhrranoid_two_eyed_die(void *);
extern void tyhrranoid_two_eyed_remove(struct Moby *, s32);
extern void tyhrranoid_two_eyed_post_update(struct Moby *);
extern void tyhrranoid_two_eyed_drop_in(struct Moby *, void *, f32);
extern s32 arc_shot_spawn(void *, void *, void *, s32, s32, f32);
extern f32 moby_anim_frame_number(struct Moby *);
extern f32 rand_range_signed(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 ball_damage_pushed_at_joint(struct Moby *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void angle_approach(void *, f32, f32, f32, f32, void *, s32);
extern s32 anim_frame_reached(struct Moby *, f32);
extern s32 enemy_knockback_update(struct Moby *, void *);
extern void moby_follow_parent(void *, void *);
extern s32 moby_state_entered(struct Moby *);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_is_triggered(void *);
extern s32 point_in_shape_group(void *, s32);
extern void nav_goal_update(struct Moby *, void *, s32, s32);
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
extern s32 walker_jump_step(struct Moby *, f32, f32, f32);


/*
 * Update for the Two-Eyed Tyhrranoid. After perception it runs two switches: the sub-state decides
 * when to wake, drop in or change tactics, and the state carries out the current action, such as
 * wandering, chasing, path following, shooting and jumping.
 */
void tyhrranoid_two_eyed_update(struct Moby *moby) {
    vu0_v4 previous_pos, point, delta, step;
    struct TyhrranoidTwoEyedVars *pvars;

    pvars = moby->pvar;
    if (tyhrranoid_two_eyed_perceive((u8 *)moby) != 0) {
        tyhrranoid_two_eyed_remove((u8 *)moby, 1);
        return;
    }
    *(vu0_q *)&previous_pos = *(vu0_q *)&moby->position;
    switch (moby->behavior) {
    case 0: {
        u8 *linked_moby = moby_array + (pvars->linked_index << 8);
        if (pvars->alerted != 0) {
            if ((level_current == 1 || level_current == 0x60) && *(s32 *)&pvars->unk_360 == 0) {
                *(u8 **)&pvars->unk_360 = moby_spawn(0x1AA2, 0x80);
                moby_follow_parent(*(u8 **)&pvars->unk_360, moby);
                *(s32 *)&pvars->unk_240 = *(s32 *)&pvars->unk_360;
            }
            moby->collision = moby->pclass->collision;
            tyhrranoid_two_eyed_drop_in(moby, &*(vu0_q *)&moby->position, *(f32 *)&pvars->unk_35C);
        } else if (moby_is_triggered(linked_moby) != 0) {
            moby_set_state(moby, 7, 1);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, rand_int(0, 0xA), 0);
            }
        }
        break;
    }
    case 1:
        if (moby_substate_entered(moby) != 0 && pvars->unk_350 == 0) {
            pvars->react_delay = (rand_int(0, 0x28) * 5 + 2) / 6;
        }
        if (pvars->target_info.valid == 1 && timer_tick_short(&pvars->react_delay) != 0) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0xB, 3);
            if (pvars->path_index != -1) {
                moby_set_state(moby, 0xA, -1);
            }
        } else if (pvars->alerted != 0 && timer_tick_short(&pvars->react_delay) != 0) {
            moby_set_state(moby, moby->state, 2);
            pvars->alerted = 0;
            if (pvars->timer_2F0 < 0xFA) {
                pvars->timer_2F0 = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 2:
        if (pvars->target_info.valid == 1) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0xB, 3);
        } else if (pvars->timer_2F0 == 0) {
            moby_set_state(moby, moby->state, 1);
        }
        break;
    case 3:
        if (pvars->target_info.valid != 1 && moby_substate_entered(moby) == 0 && moby->state != 1) {
            moby_set_state(moby, 7, 2);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, rand_int(0, 0xA), 8);
            }
            pvars->timer_2F0 = (rand_int(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 7: {
        s32 r = enemy_knockback_update(moby, &pvars->unk_160[0]);
        if ((r & 1) || (moby->state_time >= 0x65 && pvars->damage.health <= 0.0f)) {
            tyhrranoid_two_eyed_die(moby);
            death_list_add(moby, 0, tyhrranoid_two_eyed_death_callback);
            return;
        }
        if (r & 2) {
            if (pvars->target_info.valid == 1) {
                if (moby->cur_seq != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
                moby_set_state(moby, 0xB, 3);
            } else {
                moby_set_state(moby, 9, 2);
                pvars->timer_2F0 = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    }

    /* The action for the current state. */
    switch (moby->state) {
    case 6:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 7, -1);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 8);
            }
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            f32 angle = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&*(u8 *)&pvars->unk_330);
            pvars->unk_330 = fast_cos(angle) * r;
            pvars->unk_334 = fast_sin(angle) * r;
            vec_add_ab(&*(u8 *)&pvars->unk_330, &*(u8 *)&pvars->unk_330, &*(u8 *)&pvars->ignore_hero_state);
            if (pvars->area_index != -1 && point_in_shape_group(&*(u8 *)&pvars->unk_330, pvars->area_index) == 0) {
                *(vu0_q *)&pvars->unk_330 = *(vu0_q *)&pvars->ignore_hero_state;
            }
            pvars->unk_340 = rand_int(0x12C, 0x212);
            walker_set_params(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        walker_step(moby, &*(u8 *)&pvars->unk_330, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->unk_330 - moby->position.x, pvars->unk_334 - moby->position.y),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->unk_31C[0], 0);
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->unk_330) < 0.75f) {
            f32 angle = rand_angle();
            f32 r = rand_range(2.0f, 6.0f);
            qzero(&*(u8 *)&pvars->unk_330);
            pvars->unk_330 = fast_cos(angle) * r;
            pvars->unk_334 = fast_sin(angle) * r;
            vec_add_ab(&*(u8 *)&pvars->unk_330, &*(u8 *)&pvars->unk_330, &*(u8 *)&pvars->ignore_hero_state);
            if (pvars->area_index != -1 && point_in_shape_group(&*(u8 *)&pvars->unk_330, pvars->area_index) == 0) {
                *(vu0_q *)&pvars->unk_330 = *(vu0_q *)&pvars->ignore_hero_state;
            }
        }
        if (timer_tick(&*(u8 *)&pvars->unk_340) != 0) {
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 0, 8);
            }
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (moby_substate_entered(moby) != 0) {
            pvars->position.z = moby->position.z;
        }
        if (moby->prev_seq == 3) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, 0.0f);
                vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
            }
            if (t > 2.0f) {
                approach_eased(&point.z, pvars->position.z + 1.0f, 0.09375f, 0.15625f, 0.0625f, &*(u8 *)&pvars->unk_310);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
                walker_move_by(moby, &delta);
                walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            }
        }
        if (moby->anim_flags & 2) {
            pvars->unk_310 = 0;
            moby_set_state(moby, 5, -1);
            if (moby->cur_seq != 8) {
                moby_anim_blend(moby, 8, 0, 0);
            }
        }
        break;
    case 5: {
        f32 t = moby_anim_frame_number(moby);
        if (t < 22.0f) {
            vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, 0.0f);
            vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
        }
        if (t < 15.0f) {
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
            approach_eased(&point.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &*(u8 *)&pvars->unk_310);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
            walker_move_by(moby, &delta);
        }
        if (moby->anim_flags & 2) {
            pvars->unk_310 = 0;
            moby_set_state(moby, 0xB, -1);
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 7);
            }
        }
        break;
    }
    case 8:
        if (moby_state_entered(moby) != 0) {
            f32 angle = angle_add(moby->rotation.z, rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&*(u8 *)&pvars->position);
            pvars->position.x = fast_cos(angle) * r;
            pvars->position.y = fast_sin(angle) * r;
            vec_add_ab(&*(u8 *)&pvars->position, &*(vu0_q *)&moby->position, &*(u8 *)&pvars->position);
            walker_set_params(moby, 0.0036000002f, 0.030000001f, 0.0018151426f, 0.12566371f);
        }
        walker_step(moby, &*(u8 *)&pvars->position, moby->rotation.z);
        angle_approach(&moby->rotation.z, fast_atan2(pvars->position.x - moby->position.x, pvars->position.y - moby->position.y),
                          0.0018151426f, 0.0018151426f, 0.03490659f, &pvars->unk_31C[0], 0);
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->position) < 0.75f) {
            f32 angle = angle_add(moby->rotation.z, rand_range_signed(60.0f, 80.0f) * 0.017453292f);
            f32 r = rand_range(3.0f, 4.0f);
            qzero(&*(u8 *)&pvars->position);
            pvars->position.x = fast_cos(angle) * r;
            pvars->position.y = fast_sin(angle) * r;
            vec_add_ab(&*(u8 *)&pvars->position, &*(vu0_q *)&moby->position, &*(u8 *)&pvars->position);
        }
        if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 1.9198622f
            || hero.speed_own_b > 0.030000001f) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
            moby_set_state(moby, 0xB, -1);
        }
        break;
    /* Close on the target; switch to aiming once near enough and facing it. */
    case 11: {
        f32 height_gap;
        if (moby_state_entered(moby) != 0) {
            nav_goal_set_moby(moby, pvars->target_info.target, &pvars->nav_goal.waypoint.x);
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        height_gap = fabs_asm(moby->position.z - pvars->target_info.position.z);
        if (pvars->unk_368 != 0) {
            walker_turn_towards(moby, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y));
        } else {
            nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(moby, &pvars->nav_goal.waypoint.x, pvars->weave_angle);
        }
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 2.5f) {
            if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.34906584f) {
                moby_set_state(moby, 0x10, -1);
                if (moby->cur_seq != 3) {
                    moby_anim_blend(moby, 3, 0, 8);
                }
            }
        }
        if (*(s32 *)&pvars->unk_360 != 0) {
            if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 7.0f) {
                if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.34906584f) {
                    pvars->unk_364 = 0;
                    moby_set_state(moby, 0xC, -1);
                    if (moby->cur_seq != 0xF) {
                        moby_anim_blend(moby, 0xF, 0, 8);
                    }
                }
            }
            if (pvars->unk_368 != 0) {
                if (angle_between(moby->rotation.z, fast_atan2(pvars->target_info.position.x - moby->position.x, pvars->target_info.position.y - moby->position.y)) < 0.34906584f) {
                    pvars->unk_364 = 0;
                    moby_set_state(moby, 0xC, -1);
                    if (moby->cur_seq != 0xF) {
                        moby_anim_blend(moby, 0xF, 0, 8);
                    }
                }
            }
        }
        if (height_gap > 5.0f) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
            moby_set_state(moby, 0x17, -1);
        }
        break;
    }
    /* Follow path nodes towards the target. */
    case 23:
        if (moby_state_entered(moby) != 0) {
            TyhrranoidTwoEyedUpdateNode *node;
            pvars->unk_458 = 0;
            pvars->unk_454 = 0;
            node = path_node_nearest(moby, &pvars->unk_3F0[0], pvars->unk_36C[0], &pvars->unk_420);
            pvars->unk_450 = node;
            *(vu0_q *)&point = node->unk_10;
            nav_goal_set_point(moby, &point, &pvars->nav_goal.waypoint.x);
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (pvars->unk_458 == 0) {
            nav_goal_update(moby, &pvars->nav_goal.waypoint.x, 0, 0);
            walker_step_weaving(moby, &pvars->nav_goal.waypoint.x, pvars->weave_angle);
        } else {
            walker_step_weaving(moby, pvars->unk_450 + 0x10, pvars->weave_angle);
        }
        if (vec_distance_xy(&*(vu0_q *)&moby->position, pvars->unk_450 + 0x10) <= 1.0f) {
            pvars->unk_458 = 1;
            *(vu0_q *)&point = *(vu0_q *)&pvars->target_info.position.x;
            pvars->unk_450 = path_node_next(moby, pvars->unk_450, &pvars->unk_420, &*(u8 *)&pvars->unk_454, &point);
            if (pvars->unk_450 == 0) {
                moby_set_state(moby, 0xB, -1);
                if (moby->cur_seq != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.2f, 0.030000001f, 0.0018151426f, 0.12566371f);
            moby->anim_speed = tyhrranoid_two_eyed_ready_anim_rate;
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xD, -1);
            if (moby->cur_seq != 0x10) {
                moby_anim_blend(moby, 0x10, 0, 3);
            }
        }
        walker_step_in_place_yaw(moby, fast_atan2(((struct Moby *)pvars->target_info.target)->position.x - moby->position.x,
                                         ((struct Moby *)pvars->target_info.target)->position.y - moby->position.y));
        break;
    case 13:
        if ((moby->anim_flags & 2) && tyhrranoid_two_eyed_burst_shots < pvars->unk_364) {
            moby_set_state(moby, 0xE, -1);
            if (moby->cur_seq != 0x11) {
                moby_anim_blend(moby, 0x11, 0, 8);
            }
        }
        if (anim_frame_reached(moby, 1.0f) != 0 && moby->prev_seq == 0x10) {
            moby->anim_speed = 0.5f;
            pvars->unk_364 = pvars->unk_364 + 1;
            moby_point_position(*(u8 **)&pvars->unk_360, 0, &point);
            if (pvars->target_info.target != (u8 *)hero.body_moby) {
                vec_sub_ab(&delta, &*(u8 *)&pvars->target_info.position.x, &point);
            } else {
                vec_sub_ab(&delta, &hero.body_center, &point);
                vec_set_length(&delta, &delta, tyhrranoid_two_eyed_shot_speed);
            }
            moby_play_sound(8, 0, moby);
            arc_shot_spawn(*(u8 **)&pvars->unk_360, &point, &delta, 0, -1, (f32)pvars->damage.damage);
        }
        walker_step_in_place(moby);
        break;
    case 14:
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xB, -1);
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 8);
            }
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0032000002f, 0.10000001f, 0.010053097f, 0.25132743f);
        }
        if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 5.0f) {
            moby_set_state(moby, 0xC, -1);
            if (moby->cur_seq != 0xF) {
                moby_anim_blend(moby, 0xF, 0, 8);
            }
        }
        if (walker_follow_path_by_index(moby, pvars->path_index) != 0) {
            if (vec_distance_xy(&*(vu0_q *)&moby->position, &*(u8 *)&pvars->target_info.position.x) < 5.0f) {
                moby_set_state(moby, 0xC, -1);
                if (moby->cur_seq != 0xF) {
                    moby_anim_blend(moby, 0xF, 0, 8);
                }
            } else {
                moby_set_state(moby, 0xB, -1);
                if (moby->cur_seq != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 8);
                }
            }
        }
        break;
    case 16:
        if (moby_substate_entered(moby) != 0) {
            pvars->position.z = moby->position.z;
        }
        if (moby->prev_seq == 3) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 2.0f && t < 10.0f) {
                vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, 0.125f);
                vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
            }
            if (t > 2.0f) {
                *(vu0_q *)&step = *(vu0_q *)&moby->position;
                if (pvars->damage.infected != 0) {
                    ball_damage_pushed_at_joint(moby, 0.75f, 1.0f, 0.75f, 0, 0x10000, 0, 1, 0);
                } else {
                    ball_damage_pushed_at_joint(moby, 0.75f, 1.0f, 0.75f, 0, 1, 0, 1, 0);
                }
                approach_eased(&point.z, pvars->position.z + 0.5f, 0.09375f, 0.15625f, 0.0625f, &*(u8 *)&pvars->unk_310);
            }
            if (t > 2.0f && t < 10.0f) {
                vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->rotation.z);
            }
        } else {
            walker_step_in_place_yaw(moby, moby->rotation.z);
        }
        if (moby->anim_flags & 2) {
            pvars->unk_310 = 0;
            moby_set_state(moby, 0x12, -1);
            if (moby->cur_seq != 4) {
                moby_anim_blend(moby, 4, 0, 0);
            }
        }
        break;
    case 17: {
        f32 t;
        if (moby_state_entered(moby) != 0) {
            pvars->unk_314 = 0.083333336f;
        }
        t = moby_anim_frame_number(moby);
        if (t > 15.0f) {
            pvars->unk_314 = pvars->unk_314 - 0.004f;
        }
        if (t < 22.0f) {
            vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, pvars->unk_314);
            vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
        }
        if (t < 15.0f) {
            approach_eased(&point.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.050000004f, 0.4166667f, 0.050000004f, &*(u8 *)&pvars->unk_310);
        }
        if (t < 22.0f) {
            vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
            walker_move_by(moby, &delta);
        } else {
            walker_step_in_place_yaw(moby, moby->rotation.z);
        }
        if (moby->anim_flags & 2) {
            pvars->unk_310 = 0;
            moby_set_state(moby, 0x13, -1);
            if (moby->cur_seq != 0xB) {
                moby_anim_blend(moby, 0xB, 8, 7);
            }
        }
        break;
    }
    case 18: {
        f32 t = moby_anim_frame_number(moby);
        if (t < 7.0f) {
            vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, -0.14285715f);
            vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
        }
        if (t < 7.0f) {
            approach_eased(&point.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.023809524f, 0.17857143f, 0.04761905f, &*(u8 *)&pvars->unk_310);
        }
        if (t < 7.0f) {
            vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
            walker_move_by(moby, &delta);
        } else {
            walker_step_in_place_yaw(moby, moby->rotation.z);
        }
        if (anim_frame_reached(moby, 10.0f) != 0) {
            pvars->unk_310 = 0;
            moby_set_state(moby, 0x14, -1);
            if (moby->cur_seq != 6) {
                moby_anim_blend(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 20:
        if (moby_state_entered(moby) != 0) {
            pvars->position.z = moby->position.z;
        }
        if (moby->prev_seq == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, -0.071428575f);
                vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased(&point.z, pvars->position.z + 0.75f, 0.09375f, 0.1875f, 0.09375f, &*(u8 *)&pvars->unk_310);
            }
            if (t == 12.0f) {
                pvars->unk_310 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                approach_eased(&point.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.020833334f, 0.25f, 0.1875f, &*(u8 *)&pvars->unk_310);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->rotation.z);
            }
            if (moby->anim_flags & 2) {
                moby_set_state(moby, 0xB, -1);
                if (moby->cur_seq != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 1:
        if (moby_state_entered(moby) != 0) {
            pvars->position.z = moby->position.z;
        }
        if (moby->prev_seq == 6) {
            f32 t = moby_anim_frame_number(moby);
            if (t > 4.0f && t < 18.0f) {
                vec_set_length(&step, &*(u8 *)&moby->matrix[0].x, -0.071428575f);
                vec_add_ba(&point, &*(vu0_q *)&moby->position, &step);
            }
            if (t > 4.0f && t < 12.0f) {
                approach_eased(&point.z, pvars->position.z + 0.75f, 0.09375f, 0.1875f, 0.09375f, &*(u8 *)&pvars->unk_310);
            }
            if (t == 12.0f) {
                pvars->unk_310 = 0;
            }
            if (t > 12.0f && t < 18.0f) {
                moby->anim_speed = 0.5f;
                approach_eased(&point.z, raycast_down_height_front(&*(vu0_q *)&moby->position, 0, 0, 0.5f), 0.0625f, 0.625f, 0.5625f, &*(u8 *)&pvars->unk_310);
            }
            if (t > 4.0f && t < 18.0f) {
                vec_sub_ab(&delta, &point, &*(vu0_q *)&moby->position);
                walker_move_by(moby, &delta);
            } else {
                walker_step_in_place_yaw(moby, moby->rotation.z);
            }
            if (moby->anim_flags & 2) {
                moby->anim_speed = 1.0f;
                moby_set_state(moby, 0xB, -1);
                if (moby->cur_seq != 0x13) {
                    moby_anim_blend(moby, 0x13, 0, 5);
                }
            }
        }
        break;
    case 21:
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 0xB, -1);
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            pvars->react_delay = 0;
        }
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, 0, 5);
            }
            moby_set_state(moby, 0xB, -1);
        }
        /* falls through */
    case 22:
        if (moby_state_entered(moby) != 0) {
            pvars->react_delay = 0;
        }
        walker_step_in_place_yaw(moby, moby->rotation.z);
        if (moby->anim_flags & 2) {
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, 0, 3);
            }
            moby_set_state(moby, 8, -1);
        }
        break;
    /* In the air after jumping in; restores the collision of what it jumped from. */
    case 25: {
        struct Moby *launched_from;
        f32 t;
        if (moby_state_entered(moby) != 0) {
            pvars->light_hit_share = 2.0f;
            pvars->heavy_hit_share = 2.0f;
        }
        if (pvars->unk_358 < 1.0f) {
            pvars->unk_358 = pvars->unk_358 + tyhrranoid_two_eyed_grow_step;
            if (pvars->unk_358 > 1.0f) {
                pvars->unk_358 = 1.0f;
            }
            moby->scale = moby->pclass->scale * pvars->unk_358;
        }
        pvars->walker_speed = pvars->walker_speed * tyhrranoid_two_eyed_jump_drag;
        t = pvars->unk_118;
        *(s32 *)&pvars->unk_118 = 0;
        vec_set_length(&pvars->unk_A4[108], &pvars->unk_A4[108], pvars->walker_speed);
        pvars->unk_118 = t;
        pvars->gravity = 0.00392f;
        if (0.0f < t) {
            pvars->gravity = 0.00196f;
        }
        if (pvars->unk_354 != 0) {
            ((struct Moby *)pvars->unk_354)->collision = 0;
        }
        if (walker_jump_step(moby, tyhrranoid_two_eyed_jump_takeoff_frame, tyhrranoid_two_eyed_jump_apex_frame, tyhrranoid_two_eyed_jump_land_frame) != 0) {
            moby->anim_speed = 1.0f;
            walker_step_in_place(moby);
            pvars->gravity = 0.00392f;
            pvars->heavy_hit_share = 0.75f;
            pvars->light_hit_share = 0.2f;
            moby_set_state(moby, 0xB, 3);
            if (moby->cur_seq != 0x13) {
                moby_anim_blend(moby, 0x13, rand_int(0, 0x14), 0);
            }
        }
        if ((launched_from = (struct Moby *)pvars->unk_354) != 0) {
            launched_from->collision = launched_from->pclass->collision;
        }
        break;
    }
    }
    /* Count frames in which the moby barely moved. */
    vec_sub_ab(&point, &previous_pos, &*(vu0_q *)&moby->position);
    if (vec_length(&point) < pvars->max_speed * 0.5f) {
        pvars->nav_goal.stuck_frames++;
    }
    tyhrranoid_two_eyed_post_update(moby);
}
/* localdecomp:end func_L01_00353EA0 */

/* localdecomp:start func_L01_00355D88 */
extern s32 tyhrranoid_two_eyed_init(void *);
extern void tyhrranoid_group_alert(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void moby_attach_to_joint(void *, s32, s32, s32);
extern void enemy_infection_update(void *, void *, s32);
extern s32 enemy_take_hit(void *, void *, s32, s32, s32);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, f32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
extern u8 camera_transform[];
extern s32 D_001DD61C_sda;
__asm__(".extern D_001DD61C_sda, 4");
/* Perception and damage for the Two-Eyed Tyhrranoid, run first in its update: initializes it in
   state 0, takes hits, alerts its group, joins the team roster and searches for a target (team
   depends on whether it is infected). Returns 1 when the update should stop, on initialisation
   failure or death. */
s32 tyhrranoid_two_eyed_perceive(struct Moby *moby) {
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;
    if (moby->state == 0) {
        if (tyhrranoid_two_eyed_init(moby) != 0) return 1;
    }
    if (pvars->damage.life_state == 2) goto L68;
    if (moby->in_view != 0) {
        if (vec_distance_squared(camera_transform, &moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    if ((s32)(void *)pvars->unk_360 != 0) moby_attach_to_joint(moby, (s32)(void *)pvars->unk_360, 1, D_001DD61C_sda);
    enemy_infection_update(moby, &pvars->damage, 0);
    if (enemy_take_hit(moby, pvars->unk_160, 0, 0, 0) != 0) tyhrranoid_group_alert(moby);
    if (pvars->damage.swallowed != 0) {
L68:
        tyhrranoid_two_eyed_die(moby);
        return 1;
    }
    if (pvars->damage.infected != 0) {
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) != 0x4100000000ul || moby->collision != 0) {
            if (0.0f < pvars->damage.health) enemy_roster_add(moby, 5);
        }
        if (moby->behavior == 1) {
            enemy_find_target(moby, pvars->zone_2E0, pvars->position_2E4, &pvars->ignore_hero_state, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2E8, pvars->position_2EC, &pvars->ignore_hero_state, 0, 0, 0, 3, 0, 10.0f, 1.0f, 0, 0);
        }
    } else {
        if ((*(unsigned long *)&moby->update_dist & 0x104100000000ul) != 0x4100000000ul || moby->collision != 0) {
            if (0.0f < pvars->damage.health) enemy_roster_add(moby, 3);
        }
        if (moby->behavior == 1 || moby->behavior == 4) {
            enemy_find_target(moby, pvars->zone_2E0, pvars->position_2E4, &pvars->ignore_hero_state, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, pvars->zone_2E8, pvars->position_2EC, &pvars->ignore_hero_state, 0, 0, 0, 1, 0, 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00355D88 */

/* localdecomp:start func_L01_00356050 */
typedef struct {
    /* 0x00 */ void (*fn0)(void *);
} Vt_356050;
extern s32 func_00443948(s32);
extern s32 func_00443978(s32, s32);
extern void path_node_collect(void *, void *, s32, void *);
extern void *class_vtable_get_kind0(s32, s32);
extern void moby_sounds_stop(void *, s32);

extern u8 *moby_array_sda;


__asm__(".extern D_001E001C_sda, 4");

/* Initializes a Two-Eyed Tyhrranoid: walker, hit reaction and health settings, then its starting
   state (dropped by a class interface, hidden, tied to a linked moby or idle), and on levels 1
   and 0x60 spawns its gun. Returns 0. */
s32 tyhrranoid_two_eyed_init(void *arg) {
    struct Moby *moby = arg;
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;
    s32 one;
    s32 skip_gun;
    s32 level;
    f32 full, half;
    Vt_356050 *iface;
    if (func_00443948(2)) moby->mode_flags |= 0x8000;
    one = 1;
    moby->scale = moby->pclass->scale;
    *(vu0_v4 *)&pvars->position = *(vu0_v4 *)&moby->position;
    *(vu0_v4 *)&pvars->ignore_hero_state = *(vu0_v4 *)&moby->position;
    pvars->weave_angle = rand_range_signed(0.0f, 20.0f) * 0.01745329238474369f;
    path_node_collect(moby, pvars->unk_3F0, 12, pvars->unk_36C);
    pvars->no_flinch = one;
    pvars->state = 0x1B;
    pvars->behavior = 7;
    pvars->probe_range = 0.5f;
    pvars->probe_offset = 0.5f;
    pvars->repel = 0.15000000596046448f;
    if (func_00443948(2)) {
        pvars->death_end_frame = 0x11;
        pvars->death_stop_frame = 0xB;
        pvars->death_sequence = 0;
    } else {
        pvars->death_sequence = one;
        pvars->death_end_frame = 0x13;
        pvars->death_stop_frame = 0xA;
    }
    pvars->hit_speed = 0.30000001192092896f;
    pvars->hit_up_speed = 0.020000001415610313f;
    pvars->hit_acceleration = 0.010000000707805157f;
    pvars->hit_fall_acceleration = 0.014000000432133675f;
    pvars->damping = 0.000800000037997961f;
    pvars->finish_frame = 0xFF;
    pvars->light_hit_key = 0;
    pvars->heavy_hit_key = 0;
    pvars->death_key = 0;
    full = 1.0f;
    half = 0.5f;
    pvars->minimum_height = moby->position.z - 10.0f;
    pvars->walker_radius = 0.44999998807907104f;
    pvars->clearance = 0.25f;
    pvars->max_slope = 1.3089969158172607f;
    pvars->turn_limit = 0.3490658402442932f;
    pvars->gravity = 0.0020000000949949026f;
    pvars->step_up = half;
    pvars->full_7C = full;
    pvars->full_210 = full;
    walker_set_params(moby, 0.003200000151991844f, 0.10000000894069672f, 0.005026548635214567f, 0.12566371262073517f);
    pvars->damage.look_distance = 0x14;
    pvars->damage.look_height = 0xE;
    if (pvars->damage.max_health == 0) {
        pvars->damage.health = full;
        pvars->damage.max_health = 1;
    }
    pvars->damage.aim_height = half;
    skip_gun = 0;
    pvars->damage.team = 0;
    pvars->damage.hit_sound = 1;
    pvars->damage.life_state = 1;
    pvars->damage.swallowed = 0;
    pvars->damage.infected = 0;
    pvars->timer_2F0 = 0;
    pvars->timer_2F4 = 0;
    pvars->alerted = 0;
    pvars->unk_340 = 0;
    pvars->unk_35C = 0;
    if (pvars->unk_250 > 0) {
        iface = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_250 = -1;
        skip_gun = 1;
        if (moby->cur_seq != 5) moby_anim_blend(moby, 5, 0, 0);
        pvars->unk_25E = 0x1A;
        pvars->unk_25F = 6;
        iface->fn0(moby);
    } else if (pvars->unk_350 != 0) {
        moby_set_state(moby, 0x18, 5);
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        if ((u8 *)(void *)pvars->unk_360 != 0) {
            ((struct TyhrranoidTwoEyedRecord *)pvars->unk_360)->unk_34 |= 0x41;
            ((struct TyhrranoidTwoEyedRecord *)pvars->unk_360)->unk_34 &= 0xEFFF;
            ((struct TyhrranoidTwoEyedRecord *)pvars->unk_360)->unk_98 = 0;
            moby_sounds_stop(pvars->unk_360, 1);
        } else {
        }
    } else {
        s32 linked_index = pvars->linked_index;
        if (linked_index != -1) {
            s32 linked_class = ((struct Moby *)(moby_array_sda + (linked_index << 8)))->oclass;
            if (linked_class == 0x19B1 || linked_class == 0x1AB4) skip_gun = 1;
            moby_set_state(moby, 3, 0);
            if (moby->cur_seq != 5) {
                moby_anim_blend(moby, 5, func_00443978(0, 5), 0);
            } else {
            }
        } else {
            moby_set_state(moby, 7, 1);
            if (moby->cur_seq != 0x12) {
                moby_anim_blend(moby, 0x12, func_00443978(0, 10), 0);
            }
        }
    }
    level = level_current;
    if ((level == 1 || level == 0x60) && skip_gun == 0) {
        struct Moby *gun = moby_spawn(0x1AA2, 0x80);
        pvars->unk_360 = gun;
        moby_follow_parent(gun, moby);
        pvars->unk_240 = pvars->unk_360;
    }
    return 0;
}
/* localdecomp:end func_L01_00356050 */

/* localdecomp:start func_L01_003564D0 */
typedef struct {
    void (*fn0)(void *);
    void (*fn1)(void *);
} Vt_003564D0;

extern void moby_remove(void *);

/* Removes the Tyhrranoid and its gun. When pvars +0x250 is set it goes through the class 0x19E1
   interface instead of removing the moby directly, and a non-zero second argument calls that
   interface's second hook too. */
void tyhrranoid_two_eyed_remove(struct Moby *moby, s32 a1) {
    struct TyhrranoidTwoEyedVars *pvars = moby->pvar;

    if ((void *)(void *)pvars->unk_360 != 0) {
        moby_remove(pvars->unk_360);
        pvars->unk_360 = 0;
        pvars->unk_240 = 0;
    }
    if (pvars->unk_250 != 0) {
        Vt_003564D0 *iface = class_vtable_get_kind0(6625, 108);
        iface->fn0(moby);
        if (a1 != 0) {
            iface->fn1(moby);
        }
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003564D0 */
