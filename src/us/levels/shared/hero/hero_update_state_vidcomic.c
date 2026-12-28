#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/hero_types.h"
#include "pvars/shared_hero.h"
#include "structs/globals_hero.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L30_004C05F8 */
extern s32 ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_state_movement_vidcomic_us(void);
extern void hero_burn_particles_us(void);
extern struct Pad *hero_pad_us;
extern u8 item_weapon_rows_us[];
extern ItemDef weapon_table_vidcomic_us[];
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern char hero_intended_velocity_us[];
extern struct UsageRecords usage_records_us[];
extern u8 usage_record_95_count[];
extern u32 play_time_ticks_us;
extern s32 level_current_us;
extern u8 gravity_boots_owned_us[];
extern u8 camera_setting_us[];
extern u8 wrench_pickup_long_range_us[];
extern s32 D_L30_001D673C_004C05F8;
extern s32 D_L30_001DF2C0_004C05F8;
extern s32 D_L30_001E0790_004C05F8;
extern s32 D_L30_001E0798_004C05F8;
extern struct CameraTransform D_L30_001E22C0_004C05F8[];
extern u8 D_L30_001E22D8_004C05F8[];
extern u8 D_L30_001ED080_004C05F8[];
extern struct HeroJointSpring hero_joint_springs_vidcomic_us[];
extern struct HeroAttackRow hero_attack_rows_vidcomic_us[];
extern u8 hero_swim_stroke_curve_vidcomic_us[];
extern s32 coll_line_us(s32, s32, s32, s32, s32);
extern s32 ball_damage_us(s32, s32, f32, s32, s32);
extern s32 timer_tick_us(s32);
extern s32 timer_tick_short_us(s32);
extern void hero_decay_residual(f32);
extern void vec_rotate_by_matrix_us(s32, s32, s32);
extern void vec_scale_us(s32, s32, f32);
extern void vec3_cross_us(s32, s32, s32);
extern f32 vec_length_us(s32);
extern f32 vec_length_xy_us(s32);
extern f32 vec_distance_xy_us(s32, s32);
extern f32 vec_distance_us(s32, s32);
extern void vec_set_length_us(s32, s32, f32);
extern void set_vector_length_xy_us(s32, s32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern void particle_spawn_fading_puff(s32, s32, f32);
extern void hero_hands_point(s32);
extern f32 rand_range_signed_us(f32, f32);
extern void particle_spawn_spark_us(s32, s32, s32, f32, f32);
extern s32 spline_nearest(s32, s32, s32, s32, s32, f32, s32, f32, f32);
extern s32 spline_advance(s32, s32, s32, s32, f32, s32);
extern s32 step_index(s32, s32, s32, s32);
extern void hero_sink_smoke_us(void);
extern void hero_ground_move_us(void);
extern void *moby_spawn_us(s32, s32);
extern void moby_update_bounds_us(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void matrix_from_angles_us(s32, s32);
extern void matrix_transpose_rotation_us(s32, s32);
extern void vec4_transform_us(s32, s32, s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_point_position_us(s32, s32, s32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void damage_info_fill(s32, s32, s32, f32, s32);
extern void damage_queue_add(s32, s32, s32, s32, s32, f32);
extern f32 approach_float_us(s32, f32, f32);
extern f32 game_spring(s32, s32, f32, f32, f32, f32);
extern f32 func_L01_00445208_004C05F8(s32, s32, s32, f32, f32, f32);
extern f32 angle_sub_directed(s32, f32, f32);
extern void StepAngleTowardTarget(s32, s32, f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern s32 moby_is_class_500_to_540_us(s32);
extern void vec_clamp_length_us(s32, f32);
extern void dir_from_angles_us(s32, f32, f32, f32);
extern s32 particle_spawn_bubble_us(s32, s32, f32, f32, s32);
extern void sound_stop_us(s32);
extern void water_grid_disturb(s32, s32, void *, f32, f32, f32, f32);
extern void hero_stick_ease(s32, s32, f32);
extern void hero_anim_rate_to_frame(f32, f32, f32, f32);
extern f32 anim_table_over_step(s32, s32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void hero_wading_ripples(s32, s32);
extern void hero_water_wake_us(s32, s32);
extern void hero_water_drops_us(s32, s32);
extern void hero_spawn_motion_particles_us(s32, s32, s32);
extern void hero_water_splash_us(s32, s32, s32);
extern void hero_root_spring_set_gains(f32, f32);
extern void hero_waist_spring_set_gains(f32, f32);
extern void hero_chest_spring_set_gains(f32, f32);
extern void hero_neck_spring_set_gains(f32, f32);
extern void hero_detect_wall_us(void);
extern s32 hero_item_in_slot(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_change_state_vidcomic_us(s32, s32);
extern void whip_throw_us(void);
extern void wrench_throw_us(void);

extern void hero_strafe_walk(void);
extern s32 anim_frame_crossed(f32);
extern s32 pad_button_for_us(s32, s32);
extern void hero_stick_move_vidcomic(f32, s32);
extern void hero_walk_target_us(void);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_walk_turn_us(void);
extern void hero_approach_speed(f32, f32);
extern void hero_velocity_along(f32);
extern void hero_velocity_set_direction(s32);
extern void hero_slide_off_steep_surface_us(void);
extern void hero_push_decay(f32, f32);
extern f32 hero_forward_dot(s32);
extern void hero_air_steer_us(f32);
extern void hero_jump_vertical_us(void);
extern void hero_auto_aim(f32, f32, f32);
extern void hero_body_twist_us(void);
extern void hero_body_twist_clank_us(void);
extern void hero_back_clank_sway(void);
extern f32 hero_frame_yaw(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_loop_sound_start(s32, s32, s32);
extern s32 hero_edge_stop(f32, f32, f32);
extern s32 ammo_get(s32);
extern void hero_surface_float_us(void);
extern s32 hero_skid_exit_us(void);
extern void hero_anim_set(s32, s32, f32);
extern void hero_lower_along_up(s32, s32, f32);
extern void hero_point_local_us(s32, f32, f32, f32, s32);
extern void hero_raise_along_up(s32, s32, f32);
extern void hero_offset_forward(s32, s32, f32);
extern void hero_offset_up(s32, s32, f32);
extern void hero_remove_up_component(s32, s32);
extern f32 hero_frame_length_xy(s32);
extern f32 hero_up_component(s32);
extern void hero_set_up_component(s32, s32, f32);
extern void hero_frame_set_length_xy(s32, s32, f32);
extern s32 rumble_start_id(s32, s32);
extern s32 func_L01_0040C1F8(s32, s32, f32);
extern void update_moby_transform_history(s32, s32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern f32 pad_stick_angle_back(s32, s32);
extern s32 hero_detect_ledge_us(s32, s32, s32);
extern f32 hero_state49_sidestep_frame_speeds_vidcomic_us[];
extern f32 hero_state66_pull_params_vidcomic_us[] __attribute__((section(".sdata")));
extern s32 D_L30_001D66B0_004C05F8[2];
extern f32 vec3_dot_us(s32, s32);

extern f32 hero_ledge_shimmy_frame_speeds_vidcomic_us[];
extern s32 hero_l30_idle_sequence(s32);
extern void hero_wall_slide_vidcomic_us(s32);

extern f32 vidcomic_climb_speed_us;
__asm__(".extern D_L30_001DBC8C, 4");
extern void vidcomic_melee_lunge_us(void);
extern void vidcomic_melee_hit(void);
extern void vidcomic_hero_overhead_point(s32);
extern void vidcomic_start_swing_us(void);
extern s32 hero_wall_probe(f32, f32, f32 *);
#include "vu0.h"


/*
 * Runs the hero's per-frame state machine for this level: the shared hero states plus this level's
 * extra states 0x9A-0xAE (movement, jumps, wall and ledge checks, throws, animation). The three
 * other sites build as before, because there the float is ready before the hero pointer the lw
 * needs.
 */
void hero_update_state_vidcomic_us(void) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[16] __attribute__((aligned(16)));
    s32 lim;
    s32 lim2;

    s32 substate;
    s32 sp118;
    f32 anim_rate;
    f32 var_f12;
    f32 rate;
    f32 ticks;
    f32 decel;
    s32 sequence;
    s32 var_a0_2;
    u32 state;
    u32 temp_v1_3;
    u8 temp_a0_2;
    struct Moby *body_moby;
    struct HeroUpdateStateRecord5 *temp_fp;

    substate = hero_us.substate;
    temp_fp = hero_us.body_moby;
    sp118 = (s32) (temp_fp->unk_43);
    switch (hero_us.state) {                              /* switch 1 */
    case 0x0:
    case 0x1:
    case 0x3:
    case 0x4:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x39:
    case 0x72:
    case 0x74:
    case 0x82:
        if (hero_us.wading != 0) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (hero_us.strafe_flag_wade != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.033333335f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        state = hero_us.state;
        if ((state == 1) || (state == 0x1D)) {
            if (hero_us.look_cam_ready != 0) {
                (*(vu0_q*)v0) = 0;
                v0[0] = 1.0f;
                vec_rotate_by_matrix_us((s32) (((void*)((s8 *)&hero_us)) + 0x190), (s32)((vu0_q*)v0), (s32)&D_L30_001E22D8_004C05F8[0x368]);
                hero_us.move_angle = ((struct Hero *)D_L30_001E22D8_004C05F8)->facing_dir.x;
                hero_turn_towards(0, 1.0f, 0.0f, (DEG_TO_RAD(10000.0f) * NTSC_FRAME_TIME));
                if ((hero_us.hold_type != 0) && (hero_us.state_timer == 120)) {
                    if (usage_records_us[18].count < 0xFFFF) {
                        usage_records_us[18].count++;
                    }
                    lim = (s32)play_time_ticks_us;
                    if (usage_records_us[18].maximum < lim) {
                        usage_records_us[18].maximum = lim;
                    }
                    usage_records_us[18].levels = usage_records_us[18].levels | (1 << level_current_us) | 0x80000000;
                }
            }
        }
        if (hero_us.state == 3) {
            if (hero_skid_exit_us() != 0) {
                break;
            }
        }
        if (hero_us.state == 4) {
            if ((hero_us.stick_mag > 0.2f) || (temp_a0_2 = (hero_us.body_moby->cur_seq), (temp_a0_2 == 0xE)) || (temp_a0_2 == 0xF)) {
                if (hero_us.state == 4) {
                    hero_turn_towards(0, 0.002f, 0.07f, DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME);
                }
                if (fabs_asm(hero_us.yaw_rate) > (DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME)) {
                    sequence = hero_us.yaw_rate < 0.0f;
                    sequence += 0xE;
                    if (hero_us.body_moby->cur_seq != sequence) {
                        hero_anim_set(sequence, 0, 5.0f);
                    }
                    anim_rate = fabs_asm(hero_us.yaw_rate) / (DEG_TO_RAD(190.0f) * NTSC_FRAME_TIME);
                    hero_us.anim_rate = anim_rate;
                    if (anim_rate < 0.55f) {
                        hero_us.anim_rate = 0.55f;
                    }
                    if (hero_us.anim_rate > 2.5f) {
                        hero_us.anim_rate = 2.5f;
                    }
                } else if (hero_us.yaw_rate == 0.0f) {
                    if (hero_us.body_moby->cur_seq != 0xD) {
                        hero_anim_set(0xD, 0, 7.0f);
                    }
                }
            }
        }
            temp_v1_3 = hero_us.state;
            hero_us.speed_target = 0.0f;
            if (temp_v1_3 == 3) {
                var_f12 = hero_us.move_slope + 1.0f;
                if (var_f12 > 1.0f) {
                    var_f12 = 1.0f;
                }
                body_moby = hero_us.body_moby;
                decel = var_f12 * 0.0075000003f;
                hero_us.decel = decel;
                if ((body_moby->prev_seq) == (body_moby->cur_seq)) {
                    ticks = hero_us.speed_own_b / decel;
                    if ((ticks > 5.0f) && ((f32) (body_moby->cur_key) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, ticks, 0.5f, -1.0f);
                        if (hero_us.anim_rate > 1.1f) {
                            hero_us.anim_rate = 1.1f;
                        }
                    } else if ((f32) hero_us.body_moby->cur_key > 6.5f) {
                        hero_us.anim_rate = 1.0f;
                    }
                }
            } else if (temp_v1_3 == 4) {
                decel = 0.0075000003f;
                if (hero_us.strafe_flag_wade != 0) {
                    decel = 0.00047222225f;
                }
            } else {
                decel = 0.004916667f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((vu0_v4 *)&hero_us.intended_vel);
            hero_decay_residual(decel);
            if ((hero_us.walk_slow_flag != 0) && (gravity_boots_owned_us[0] != 0)) {
                var_a0_2 = (s32)&hero_us.intended_vel;
                if (hero_us.ground_clearance > 0.2f) {
                    hero_lower_along_up(var_a0_2, var_a0_2 + 0x30, 0.0061111115f);
                } else {
                    hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
                    if (hero_us.ground_moby != 0) {
                        *(vu0_q *)(&*(vu0_q *)&hero_us.pos) = *(vu0_q *)(&*(vu0_q *)&hero_us.ground_point);
                        hero_us.ground_clearance = 0.0f;
                        hero_us.air_frames = 0;
                    }
                }
            } else {
                hero_wall_slide_vidcomic_us(0);
                if (hero_us.air_frames == 0) {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero_us)) + 0xF0, (s32) ((void*)((s8 *)&hero_us)) + 0xF0, 0.015000001f);
                } else {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero_us)) + 0xF0, (s32) ((void*)((s8 *)&hero_us)) + 0x130, 0.0069444445f);
                    hero_slide_off_steep_surface_us();
                }
            }
        break;
    case 0x81:
        if (hero_us.float_moby == 0) {
            hero_us.float_moby = moby_spawn_us(0x52A, 0x80);
            if (hero_us.float_moby == 0) {
                goto end81;
            }
            *(vu0_q *)&hero_us.float_moby->position = *(vu0_q *)&hero_us.pos;
            *(vu0_q *)&hero_us.float_moby->rotation = *(vu0_q *)&hero_us.rot;
            hero_us.float_moby->draw_dist = 0x40;
            hero_us.float_moby->in_view = 1;
            hero_us.float_moby->update_dist = 0;
            hero_us.float_moby->opacity = 0;
            hero_us.float_moby->mode_flags |= 0x800;
            moby_update_bounds_us(hero_us.float_moby);
            moby_play_sound_us(0, 0, hero_us.float_moby);
            if (hero_us.float_moby == 0) {
                goto end81;
            }
        }
        hero_us.float_moby->opacity += 5;
        if (hero_us.float_moby->opacity > 0x80) {
            hero_us.float_moby->opacity = 0x80;
        }
        *(vu0_q *)&hero_us.float_moby->position = *(vu0_q *)&hero_us.body_moby->position;
        *(vu0_q *)&hero_us.float_moby->rotation = *(vu0_q *)&hero_us.body_moby->rotation;
        moby_update_bounds_us(hero_us.float_moby);
    end81:
        hero_us.intended_vel.z = 0;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.92f);
        hero_surface_float_us();
        break;
    case 0x50:
        if (hero_us.float_moby == 0) {
            hero_us.float_moby = moby_spawn_us(0x52A, 0x80);
            if (hero_us.float_moby == 0) {
                goto end50;
            }
            hero_us.float_moby->scale *= 0.5f;
            *(vu0_q *)&hero_us.float_moby->position = *(vu0_q *)&hero_us.pos;
            *(vu0_q *)&hero_us.float_moby->rotation = *(vu0_q *)&hero_us.rot;
            hero_us.float_moby->draw_dist = 0x40;
            hero_us.float_moby->in_view = 1;
            hero_us.float_moby->update_dist = 0;
            hero_us.float_moby->opacity = 0;
            hero_us.float_moby->mode_flags |= 0x800;
            moby_update_bounds_us(hero_us.float_moby);
            moby_play_sound_us(0, 0, hero_us.float_moby);
            if (hero_us.float_moby == 0) {
                goto end50;
            }
        }
        hero_us.float_moby->opacity += 5;
        if (hero_us.float_moby->opacity > 0x80) {
            hero_us.float_moby->opacity = 0x80;
        }
        *(vu0_q *)&hero_us.float_moby->position = *(vu0_q *)&hero_us.body_moby->position;
        *(vu0_q *)&hero_us.float_moby->rotation = *(vu0_q *)&hero_us.body_moby->rotation;
        moby_update_bounds_us(hero_us.float_moby);
    end50:
        hero_us.intended_vel.z = 0;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.92f);
        hero_surface_float_us();
        break;
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 turn;
        s32 st32;
        f32 length;
        f32 m;
        f32 sp;
        f32 h94;
        f32 dh;
        f32 yaw;
        f32 roll;
        s32 a;
        s32 b;
        s32 tA2;
        struct Moby *obj;
        s32 i;
        if (hero_us.state == 0x34) {
            if (hero_us.state_timer >= 0x47) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) *(void **)&hero_us.body_moby, 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 t27A0 = hero_us.sound_slot;
            if (t27A0 != -1) {
                struct SoundSlot *o = (struct SoundSlot *)((u8 *)sound_slots_base_us + (t27A0 << 7));
                if (o->owner == hero_us.body_moby) {
                    if (o->state != 0) {
                        sound_stop_us(t27A0);
                    }
                }
            }
            }
            hero_us.sound_slot = -1;
        }
        if (hero_us.splash_effect_timer != 0) {
            s32 t9CA;
            timer_tick_short_us((s32) (((void*)((s8 *)&hero_us)) + 0x9CA));
            t9CA = (s32) ((u16) hero_us.splash_effect_timer << 0x10) >> 0x12;
            hero_spawn_motion_particles_us((t9CA >= 9) ? 8 : t9CA, 0, 0);
        }
        if ((hero_us.state == 0x32) && (hero_us.anim_changing == 0)) {
            f32 tC18 = hero_us.anim_frame;
            if (tC18 > 0.0f) {
                if (tC18 < 10.0f) {
                    hero_spawn_motion_particles_us(4, 1, 0);
                }
            }
        }
        if (hero_us.state == 0x33) {
            if (hero_us.prev_state == 0x34) {
                s32 t1B8 = hero_us.state_timer;
                if (t1B8 < 0xF) {
                    hero_spawn_motion_particles_us(((s32) (0x14 - t1B8) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 t25C8 = hero_us.substate;
        if (t25C8 == 1) {
            s32 t9A0;
            if (hero_us.state_timer == t25C8) {
                hero_water_splash_us(3, 0x10, 0);
                if (D_L30_001E0790_004C05F8 != 0) {
                    water_grid_disturb(D_L30_001E0790_004C05F8, D_L30_001E0798_004C05F8, 0, hero_us.pos.x, hero_us.pos.y, 0.4f, -0.3f);
                }
                hero_us.splash_effect_timer = 0x46;
            }
            t9A0 = hero_us.swim_dive_time + 1;
            hero_us.swim_dive_time = t9A0;
            if (t9A0 >= 0x29) {
                hero_us.substate = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        f32 lo9;
        rate = 0.0f;
        turn = DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME;
        m = hero_pad_us->analog[10] < hero_pad_us->analog[11] ? hero_pad_us->analog[11] : hero_pad_us->analog[10];
        turn += m * (30.0f * 0.0174532924f * NTSC_FRAME_TIME);
        lo9 = 0.2f;
        if (((*(long *)&hero_pad_us->held & 0xC0) == 0x80) || (hero_us.substate == 1)) {
            rate = hero_pad_us->analog[11] * 1.5f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < lo9) {
                rate = lo9;
            }
            if (hero_pad_us->terminal_id != 0x79) {
                s32 c9C2 = hero_us.swim_hold_square + 1;
                hero_us.swim_hold_cross = 0;
                rate = (f32) (s16) c9C2 * 0.5f / 20.0f + 0.5f;
                hero_us.swim_hold_square = c9C2;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
            }
            if ((hero_us.substate == 1) && (rate < 0.35f)) {
                rate = 0.35f;
            }
            rate = rate * DEG_TO_RAD(78.0f);
        } else if (hero_pad_us->held & 0x40) {
            rate = hero_pad_us->analog[10] * 1.5f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < lo9) {
                rate = lo9;
            }
            if (hero_pad_us->terminal_id != 0x79) {
                s32 c9C0 = hero_us.swim_hold_cross + 1;
                hero_us.swim_hold_square = 0;
                hero_us.swim_hold_cross = c9C0;
                rate = (f32) (s16) c9C0 * 0.5f / 20.0f + 0.5f;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
            }
            rate = rate * -DEG_TO_RAD(78.0f);
        } else {
            hero_us.swim_hold_cross = 0;
            hero_us.swim_hold_square = 0;
        }
        }
        if (hero_pad_us->held & 0x40) {
            (u16)hero_us.jump_button_frames++;
            if (hero_pad_us->analog[10] > 0.75f) {
                s32 c9CC = hero_us.full_press_frames + 1;
                hero_us.full_press_frames = c9CC;
                if ((s16) c9CC >= 0x5B) {
                    if (usage_records_us[11].count < 0xFFFF) {
                        usage_records_us[11].count++;
                    }
                }
                lim = (s32)play_time_ticks_us;
                if (usage_records_us[11].maximum < lim) {
                    usage_records_us[11].maximum = lim;
                }
                usage_records_us[11].levels = usage_records_us[11].levels | (1 << level_current_us) | 0x80000000;
            } else {
                hero_us.full_press_frames = 0;
            }
        } else {
            hero_us.jump_button_frames = 0;
            hero_us.full_press_frames = 0;
        }
        if (hero_pad_us->pressed & 0x40) {
            if ((D_L30_001DF2C0_004C05F8 - hero_us.last_cross_press_frame) < 0x46) {
                hero_us.swim_cross_tap_count++;
            }
            hero_us.last_cross_press_frame = D_L30_001DF2C0_004C05F8;
        }
        if (hero_us.jump_button_frames >= 0x47) {
            hero_us.swim_cross_tap_count = 0;
        }
        if (hero_pad_us->held & 0x80) {
            hero_us.swim_cross_tap_count = 0;
        }
        if (hero_us.state == 0x33) {
            rate = 0.0f;
        }
        h94 = hero_us.rot.y;
        angle_spring((s32) (&hero_us.rot.y), rate, (s32) (&hero_us.swim_pitch_rate), 0.015f, 0.2f, turn, 0);
        dh = angle_sub_us(hero_us.rot.y, h94);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_turn_towards(0, 0.007f, 0.08f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        hero_us.swim_saved_yaw_rate = hero_us.yaw_rate;
        timer_tick_us((s32) (&hero_us.swim_min_timer));
        if (hero_us.substate == 1) {
            hero_us.speed_target = 0.10000001f;
        } else if (hero_us.state == 0x34) {
            if (hero_pad_us->held & 0xA) {
                hero_us.speed_target = 0.116666675f;
            } else {
                hero_us.speed_target = 0.04666667f;
            }
        } else {
            hero_us.speed_target = 0.050000004f;
        }
        {
        f32 sc;
        f32 lo;
        sc = hero_us.stick_mag;
        if ((hero_pad_us->held & 0xC0) || (hero_us.substate == 1)) {
            if (sc < 1.0f) {
                sc = 1.0f;
            }
        }
        if (hero_us.stick_mag > 0.15f) {
            lo = 0.35f;
            if (hero_us.state == 0x34) {
                lo = 0.4f;
            }
            if (sc < lo) {
                sc = lo;
            }
        }
        if ((hero_us.state != 0x34) || !(hero_pad_us->held & 0xA)) {
            hero_us.speed_target = hero_us.speed_target * sc;
        }
        }
        if (timer_tick_us((s32)&hero_us.puff_timer) != 0) {
            struct Hero *h9 = (struct Hero *)((s8 *)&hero_us);
            moby_point_position_us((s32) hero_us.body_moby, 4, (s32)v0);
            (*(vu0_q*)v20) = 0;
            v20[0] = 0.4f;
            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) hero_us.body_moby->matrix);
            vec_add_ba((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
            vec_set_length_us((s32)v20, (s32)v20, 0.025000002f);
            vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)v20);
            v10[2] += 0.033333335f;
            particle_spawn_bubble_us((s32)v0, (s32)v10, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below_us(100) < 40.0f) {
                a = 4;
                b = 11;
            } else {
                a = 0x28;
                b = 0x5A;
            }
            h9->puff_timer = rand_int_us(a, b);
        }
        if (hero_us.state == 0x34) {
            if (timer_tick_short_us((s32) (&hero_us.pack_particle_timer)) != 0) {
                obj = hero_us.item_slots[3].moby;
                if (obj != 0) {
                    if (obj->oclass == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position_us((s32) obj, i % 2, (s32)v0);
                            (*(vu0_q*)v20) = 0;
                            v20[0] = -0.15f;
                            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) hero_us.body_moby->matrix);
                            vec_add_ab((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
                            v0[0] += rand_range_us(0.0f, 0.03f);
                            v0[1] += rand_range_us(0.0f, 0.03f);
                            v0[2] += rand_range_us(0.0f, 0.03f);
                            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
                            vec_add_dir_from_angles((s32)v10, (s32)v10, -0.012500001f, hero_us.rot.z, hero_us.rot.y);
                            hero_us.pack_particle_timer = (0.116666675f - hero_us.speed) / 0.116666675f * 5.0f;
                            particle_spawn_bubble_us((s32)v0, (s32)v10, rand_range_us(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (hero_us.state == 0x34) {
            hero_approach_speed(0.003611111f, 0.0022222223f);
        } else {
            hero_approach_speed(0.0019444445f, 0.0011111111f);
        }
        yaw = angle_add_us(-hero_us.rot.y, 0.0f);
        st32 = hero_us.state;
        if (st32 == 0x34) {
            dir_from_angles_us((s32)&hero_us.intended_vel, hero_us.speed, hero_us.rot.z, yaw);
        } else if (st32 == 0x32) {
            sp = hero_us.speed * anim_table_over_step((s32)hero_swim_stroke_curve_vidcomic_us, 0x1E) * 5.0f;
            if ((hero_us.prev_state == 0x34) && (hero_us.state_timer < 0xF) && (sp < 0.075f)) {
                sp = 0.075f;
            }
            dir_from_angles_us((s32)&hero_us.intended_vel, sp, hero_us.rot.z, yaw);
        } else if (st32 == 0x33) {
            length = vec_length_us((s32) (&hero_us.momentum));
            if (hero_us.prev_state == 0x34) {
                approach_float_us((s32) &length, 0.0f, 0.0022222223f);
            } else {
                approach_float_us((s32) &length, 0.0f, 0.0011111111f);
            }
            vec_set_length_us((s32)&hero_us.momentum, (s32)&hero_us.momentum, length);
            *(vu0_q *)(&*(vu0_q *)&hero_us.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero_us.momentum);
        }
        hero_wall_slide_vidcomic_us(0);
        roll = hero_us.swim_saved_yaw_rate * fast_cos_us(yaw) * -7.0f;
        angle_spring((s32) (&hero_us.rot), roll, (s32) (&hero_us.swim_bank_rate), 0.007f, 0.17f, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 pit = dh * 47.0f;
        f32 yw;
        f32 rl;
        hero_joint_springs_vidcomic_us[1].targets.y = pit;
        hero_joint_springs_vidcomic_us[1].targets.z = roll * 1.5f;
        hero_joint_springs_vidcomic_us[1].targets.x = roll * 1.4f;
        if (pit > DEG_TO_RAD(50.0f)) {
            hero_joint_springs_vidcomic_us[1].targets.y = DEG_TO_RAD(50.0f);
        } else if (pit < -DEG_TO_RAD(50.0f)) {
            hero_joint_springs_vidcomic_us[1].targets.y = -DEG_TO_RAD(50.0f);
        }
        yw = dh * 40.0f;
        rl = roll * 1.1f;
        hero_joint_springs_vidcomic_us[4].gain = 0.03f;
        hero_joint_springs_vidcomic_us[4].damping = 0.22f;
        hero_joint_springs_vidcomic_us[4].targets.y = yw;
        hero_joint_springs_vidcomic_us[4].targets.z = rl;
        hero_joint_springs_vidcomic_us[5].gain = 0.03f;
        hero_joint_springs_vidcomic_us[5].damping = 0.22f;
        hero_joint_springs_vidcomic_us[5].targets.y = yw;
        hero_joint_springs_vidcomic_us[5].targets.z = rl;
        }
        }
        break;
    case 0x78:
        {
        s32 t78;
        t78 = 0xA - (hero_us.state_timer / 3);
        hero_spawn_motion_particles_us((t78 >= 9) ? 8 : t78, 0, 0);
        hero_us.intended_vel.z = 0.0f;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.92f);
        hero_wall_slide_vidcomic_us(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        hero_us.intended_vel.z = 0.0f;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.92f);
        hero_wall_slide_vidcomic_us(0);
        hero_surface_float_us();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 sp6C;
        s32 t6C;
        sp6C = vec_length_us((s32)&hero_us.momentum);
        approach_float_us((s32)&sp6C, 0.0f, 0.0011111111f);
        vec_set_length_us((s32)&hero_us.momentum, (s32)&hero_us.momentum, sp6C);
        *(vu0_q *)(&*(vu0_q *)&hero_us.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero_us.momentum);
        if (timer_tick_us((s32)&hero_us.puff_timer) == 2) {
            moby_point_position_us((s32) hero_us.body_moby, 4, (s32)v0);
            (*(vu0_q*)v20) = 0;
            v20[0] = 0.4f;
            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) hero_us.body_moby->matrix);
            vec_add_ba((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
            vec_set_length_us((s32)v20, (s32)v20, 0.025000002f);
            vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)v20);
            v10[2] += 0.033333335f;
            particle_spawn_bubble_us((s32)v0, (s32)v10, 25200.0f, -1.0f, 0x88A0A0A0);
            t6C = hero_us.state_timer;
            if (t6C < 0x28) {
                hero_us.puff_timer = rand_int_us(2, 5) + (hero_us.state_timer / 5);
            } else if (t6C >= 0x47) {
                hero_us.puff_timer = rand_int_us(10, 0x14);
            }
        }
        if (hero_us.swim_bob_rate > 0.0f) {
            hero_us.swim_bob_rate = 0.0f;
        }
        approach_float_us((s32)&hero_us.swim_bob_rate, -0.025000002f, 0.00041666668f);
        hero_us.intended_vel.z = hero_us.swim_bob_rate;
        }
        break;
    case 0x35:
    case 0x36:
        {
        s32 t35;
        f32 sp35;
        f32 v35;
        if (hero_us.state == 0x36) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (hero_us.speed_own_b > 0.025000002f) {
            hero_water_drops_us(4, 0xC);
        }
        if ((hero_us.state == 0x35) && (hero_us.speed_own_b > NTSC_FRAME_TIME)) {
            hero_water_wake_us(0, 1);
        }
        if (hero_us.splash_effect_timer != 0) {
            hero_us.splash_effect_timer -= 1;
            t35 = hero_us.splash_effect_timer >> 3;
            hero_spawn_motion_particles_us((t35 >= 7) ? 6 : t35, 0, 0);
        }
        hero_us.anim_rate = 0.6f;
        hero_stick_move_vidcomic(0.050000004f, 0);
        if ((hero_pad_us->hands_off_stick == 0) && (hero_us.speed_target < 0.025000002f)) {
            hero_us.speed_target = 0.025000002f;
        }
        hero_turn_towards(0, 0.007f, 0.08f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        timer_tick_us((s32)&hero_us.surface_still_timer);
        if (hero_us.state == 0x35) {
            if ((hero_pad_us->hands_off_stick != 0) && (hero_us.surface_still_timer != 0)) {
                hero_us.speed_target = 0.050000004f;
            }
            if (fabs_asm(hero_us.turn_left) > DEG_TO_RAD(45.0f)) {
                hero_us.speed_target = 0.0f;
            }
            hero_approach_speed(0.0011111111f, 0.0013888889f);
            sp35 = hero_us.speed * anim_table_over_step((s32)hero_swim_stroke_curve_vidcomic_us, 0x1E) * 5.5f;
            hero_us.intended_vel.x = fast_cos_us(hero_us.rot.z) * sp35;
            {
            f32 w35 = fast_sin_us(hero_us.rot.z) * sp35;
            hero_us.intended_vel.z = 0.0f;
            hero_us.intended_vel.y = w35;
            }
        } else {
            hero_us.speed = 0.0f;
            qzero((vu0_v4 *)&hero_us.intended_vel);
        }
        if ((hero_us.state == 0x35) && (hero_us.anim_changing == 0)) {
            v35 = hero_us.anim_frame;
            if ((v35 > 0.0f) && (v35 < 10.0f)) {
                hero_spawn_motion_particles_us(4, 1, 0);
            }
        }
        hero_decay_residual(0.0011666666f);
        hero_wall_slide_vidcomic_us(0);
        hero_surface_float_us();
        }
        break;
    case 0x2F:
        {
        s32 anim;
        s32 blend;
        anim = -1;
        blend = 0;
        if (hero_us.strafe_flag_wade != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.033333335f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x20, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        if ((anim != -1) && (hero_us.body_moby->prev_seq != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((hero_us.body_moby->anim_flags & 2) && (hero_us.body_moby->prev_seq == 0x31)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f);
        }
        }
        break;
    case 0x8F:
    case 0x90:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.resolved_velocity, 0.0061111115f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        if (hero_us.second_target != 0) {
            hero_us.move_angle = fast_atan2_us(hero_us.second_target->position.x - temp_fp->unk_10, hero_us.second_target->position.y - temp_fp->unk_14);
            hero_turn_towards(0, 0.02f, 0.15f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 0x23:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.resolved_velocity, 0.0061111115f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        if (hero_us.grapple_target != 0) {
            hero_us.move_angle = fast_atan2_us(hero_us.grapple_target->position.x - temp_fp->unk_10, hero_us.grapple_target->position.y - temp_fp->unk_14);
            hero_turn_towards(0, 0.02f, 0.15f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 0x24:
        {
        f32 dist24;
        f32 yaw24;
        f32 hitE8;
        f32 hitEC;
        s32 st24;
        *(vu0_q *)v0 = *(vu0_q *)&hero_us.grapple_target->position;
        dist24 = vec_distance_us((s32)&hero_us.pos, (s32)v0);
        hero_us.grapple_distance = dist24;
        hero_us.target_arrival_frames = 60.0f;
        if (hero_us.grapple_pull_speed > 0.0f) {
            hero_us.target_arrival_frames = dist24 / hero_us.speed_own_a;
        }
        st24 = hero_us.substate;
        if (st24 == 0) {
            approach_float_us((s32)&hero_us.grapple_pull_speed, 0.45000002f, 0.022222223f);
            yaw24 = fast_atan2_us(hero_us.grapple_target->position.x - temp_fp->unk_10, hero_us.grapple_target->position.y - temp_fp->unk_14);
            if (hero_us.platform != 0) {
                if (angle_between_us(hero_us.rot.z, yaw24) > 1.5707964f) {
                    yaw24 = angle_add_us(yaw24, 3.1415927f);
                }
            }
            hero_us.move_angle = yaw24;
            hero_turn_towards(0, 0.03f, 0.15f, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME);
        } else if (st24 == 1) {
            approach_float_us((s32)&hero_us.grapple_pull_speed, 0.0f, 0.011666667f);
        }
        if ((quadratic_solve(&hitE8, &hitEC, -0.0058333334f, hero_us.grapple_pull_speed, -(hero_us.grapple_distance - 1.9f)) > 0) && (hitE8 > 0.0f)) {
            hero_us.target_arrival_frames = hitE8;
            hero_us.substate = 1;
        }
        hero_us.unk_226 = 3;
        if (hero_us.target_arrival_frames < 20.0f) {
            hero_us.grapple_pull_ending = 1;
        }
        if (hero_us.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32)&hero_us.rot.y, 0, 0.0f, DEG_TO_RAD(220.0f) * NTSC_FRAME_TIME);
        } else {
            f32 a24 = angle_add_us(-fast_atan2_us(vec_distance_xy_us((s32)&hero_us.pos, (s32)v0), v0[2] - hero_us.pos.z), DEG_TO_RAD(90.0f));
            StepAngleTowardTarget((s32)&hero_us.rot.y, 0, a24, DEG_TO_RAD(370.0f) * NTSC_FRAME_TIME);
        }
        v20[0] = fast_cos_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * -0.57f;
        v20[1] = fast_sin_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * -0.57f;
        *(s32 *)&v20[2] = 0;
        vec_add_ba((vu0_v4 *)v20, (vu0_v4 *)v20, (vu0_v4 *)&hero_us.pos);
        vec_sub_ab((vu0_v4 *)v10, (vu0_v4 *)&hero_us.grapple_target->position, (vu0_v4 *)v20);
        vec_set_length_us((s32)&hero_us.intended_vel, (s32)v10, hero_us.grapple_pull_speed);
        if (hero_us.target_arrival_frames < 30.0f) {
            hero_us.intended_vel.z = hero_us.intended_vel.z - (30.0f - hero_us.target_arrival_frames) * 0.008055556f;
        }
        }
        break;
    case 0x25:
        approach_float_us((s32)&hero_us.tether_radius, hero_us.grapple_target_radius, 0.16666667f);
        *(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.vel;
        vec_scale_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.9f);
        hero_us.intended_vel.z = hero_us.intended_vel.z - 0.004166667f;
        *(vu0_q *)v0 = *(vu0_q *)&hero_us.grapple_target->position;
        hero_us.grapple_distance = vec_distance_us((s32)&hero_us.pos, (s32)v0);
        vec_add_ba((vu0_v4 *)v10, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.intended_vel);
        vec_sub_ba((vu0_v4 *)v30, (vu0_v4 *)v10, (vu0_v4 *)v0);
        vec_set_length_us((s32)v30, (s32)v30, hero_us.tether_radius);
        vec_add_ba((vu0_v4 *)v20, (vu0_v4 *)v0, (vu0_v4 *)v30);
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v20, (vu0_v4 *)&hero_us.pos);
        break;
    case 0x2B:
        {
        f32 vz2B;
        f32 ang2B;
        f32 rate2B;
        f32 old2B;
        f32 lenF0;
        f32 lenF4;
        s32 below2B;
        s32 up2B;
        s32 a7c;
        struct Moby *obj2B;
        struct SwingTargetVars *lim2B;
        f32 min2B;
        f32 side2B;
        f32 m80[16] __attribute__((aligned(16)));
        f32 vC0[4] __attribute__((aligned(16)));
        f32 vD0[4] __attribute__((aligned(16)));
        if ((hero_us.anim_flags & 2) && ((temp_fp->unk_43) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 12.0f);
            hero_us.anim_rate = 0.3f;
        }
        obj2B = hero_us.swing_target_moby;
        vz2B = hero_us.intended_vel.z;
        if (obj2B != 0) {
            if (((void *)obj2B->pvar != 0) && (((HeroUpdateStateVidcomicVarsView *)obj2B->pvar)->unk_34 != 0)) {
                ang2B = obj2B->rotation.z;
                if (angle_between_us(ang2B, hero_us.rot.z) > 90.0f) {
                    ang2B = angle_add_us(ang2B, 3.1415927f);
                }
                angle_spring((s32)&hero_us.swing_yaw, ang2B, (s32)&hero_us.swing_yaw_vel, 0.02f, 0.3f, 0.0f, 0);
            }
        }
        hero_us.move_angle = hero_us.swing_yaw;
        hero_turn_towards(0, 0.02f, 0.3f, DEG_TO_RAD(4.5f));
        vec_sub_ba((vu0_v4 *)v0, (vu0_v4 *)&hero_us.swing_target_moby->position, (vu0_v4 *)&hero_us.pos);
        vec_set_length_us((s32)v0, (s32)v0, 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        qzero((vu0_v4 *)v20);
        v20[2] = hero_us.rot.z;
        matrix_from_angles_us((s32)v40, (s32)v20);
        matrix_transpose_rotation_us((s32)m80, (s32)v40);
        vec4_transform_us((s32)v0, (s32)v0, (s32)m80);
        v10[0] = -fast_atan2_us(sqrt_asm(v0[0] * v0[0] + v0[2] * v0[2]), v0[1]);
        v10[1] = fast_atan2_us(v0[2], v0[0]);
        angle_spring((s32)&hero_us.rot.y, v10[1], (s32)&hero_us.unk_A4, 0.04f, 0.2f, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME, 0);
        angle_spring((s32)&hero_us.rot, v10[0], (s32)&hero_us.rot_spring_velocity, 0.04f, 0.2f, DEG_TO_RAD(550.0f) * NTSC_FRAME_TIME, 0);
        below2B = hero_us.pos.z < hero_us.swing_target_moby->position.z;
        if (hero_us.swing_hooked != 0) {
            if ((below2B != 0) && (hero_us.state_timer >= 0x29) && (hero_us.stick_mag > 0.25f)) {
                hero_stick_move_vidcomic(1.0f, 0);
                rate2B = hero_us.stick_mag * 0.0035f;
                if (rate2B > 0.083333336f) {
                    rate2B = 0.083333336f;
                }
                v30[0] = fast_cos_us(hero_us.move_angle) * rate2B;
                v30[1] = fast_sin_us(hero_us.move_angle) * rate2B;
                *(s32 *)&v30[2] = 0;
                vec_add_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v30);
            }
            if (hero_us.swing_hooked != 0) {
                if ((vec_distance_xy_us((s32)&hero_us.pos, (s32)&hero_us.swing_target_moby->position) < (hero_us.swing_rest_length * 1.57f)) || (hero_us.ground_clearance > 1.5f)) {
                    hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.011111111f);
                    if ((hero_us.swing_entry_push != 0) && (hero_up_component((s32)&hero_us.intended_vel) > 0.0f)) {
                        vec_sub_ab((vu0_v4 *)v30, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.swing_target_moby->position);
                        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015833333f);
                    }
                }
                rate2B = vec_length_us((s32)hero_intended_velocity_us) * 0.00025f;
                vec_scale_us((s32)v30, (s32)hero_intended_velocity_us, -1.0f);
                vec_set_length_us((s32)v30, (s32)v30, rate2B);
                vec_add_ab((vu0_v4 *)hero_intended_velocity_us, (vu0_v4 *)hero_intended_velocity_us, (vu0_v4 *)v30);
            }
        }
        if (hero_us.swing_target_moby != 0) {
            lim2B = hero_us.swing_target_moby->pvar;
            if (lim2B != 0) {
                lenF0 = vec_length_us((s32)&hero_us.intended_vel);
                if (lim2B->least_swing_speed < lenF0) {
                    approach_float_us((s32)&lenF0, lim2B->least_swing_speed, 0.004166667f);
                    vec_set_length_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, lenF0);
                }
            }
        }
        side2B = angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f));
        vD0[0] = fast_cos_us(side2B) * 0.15f;
        vD0[1] = fast_sin_us(side2B) * 0.15f;
        *(s32 *)&vD0[2] = 0;
        vec_add_ba((vu0_v4 *)vD0, (vu0_v4 *)vD0, (vu0_v4 *)&hero_us.pos);
        vec_add_ba((vu0_v4 *)v30, (vu0_v4 *)vD0, (vu0_v4 *)&hero_us.intended_vel);
        vec_sub_ba((vu0_v4 *)vC0, (vu0_v4 *)v30, (vu0_v4 *)&hero_us.swing_target_moby->position);
        vec_set_length_us((s32)vC0, (s32)vC0, hero_us.swing_length);
        vec_add_ba((vu0_v4 *)v30, (vu0_v4 *)&hero_us.swing_target_moby->position, (vu0_v4 *)vC0);
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v30, (vu0_v4 *)vD0);
        old2B = hero_us.swing_length;
        game_spring((s32)&hero_us.swing_length, (s32)&hero_us.swing_length_vel, hero_us.swing_rest_length, hero_us.swing_rope_spring_k, hero_us.swing_rope_damping, hero_us.swing_rope_max_speed);
        old2B = hero_us.swing_length - old2B;
        if (hero_us.swing_length < vec_length_us((s32)vC0)) {
            vec_set_length_us((s32)vC0, (s32)vC0, old2B);
            vec_add_ab((vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)vC0);
        }
        if ((hero_us.swing_entry_push != 0) && (below2B != 0)) {
            min2B = 0.23333335f;
            lenF4 = vec_length_xy_us((s32)&hero_us.intended_vel);
            if (lenF4 < min2B) {
                game_spring((s32)&lenF4, (s32)&hero_us.swing_push_speed, min2B, 0.047f, 0.3f, 0.0f);
                v30[0] = fast_cos_us(hero_us.swing_yaw) * hero_us.swing_push_speed;
                v30[1] = fast_sin_us(hero_us.swing_yaw) * hero_us.swing_push_speed;
                v30[2] = 0.0f;
                vec_add_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v30);
            }
        }
        if ((hero_us.swing_hooked != 0) && (hero_us.air_frames != 0) && (((vz2B < 0.0f) && (hero_us.intended_vel.z > 0.0f)) || (hero_us.swing_anim_dir != 0))) {
            hero_us.swing_entry_push = 0;
            ang2B = sqrt_asm(hero_us.swing_rest_length / hero_us.swing_gravity) * 3.1415927f;
            a7c = hero_us.swing_anim_dir;
            if (a7c != 0) {
                up2B = a7c == 1;
            } else {
                *(vu0_q *)v30 = *(vu0_q *)&hero_us.vel;
                up2B = hero_forward_dot((s32)v30) > 0.0f;
            }
            if (up2B != 0) {
                if ((temp_fp->unk_43) != 0x30) {
                    hero_anim_set(0x30, 6, 17.0f);
                    hero_us.swing_anim_dir = 1;
                } else if (hero_us.body_moby->prev_seq == hero_us.body_moby->cur_seq) {
                    hero_anim_rate_to_frame(42.0f, ang2B, 0.5f, -1.0f);
                    hero_us.swing_anim_dir = 0;
                }
            } else if ((temp_fp->unk_43) != 0x30) {
                hero_anim_set(0x30, 0x15, 9.0f);
                hero_us.swing_anim_dir = 2;
            } else if (hero_us.body_moby->prev_seq == hero_us.body_moby->cur_seq) {
                hero_anim_rate_to_frame(12.0f, ang2B, 0.5f, -1.0f);
                hero_us.swing_anim_dir = 0;
            }
        }
        }
        break;
    case 0x14:
        {
        s32 hit;
        s32 hitw;
        s32 lim14;
        s32 t14;
        f32 height;
        f32 d14;
        f32 rise;
        f32 vy;
        f32 cap;
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) hero_attack_rows_vidcomic_us[hero_us.attack_record].end)) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        hero_us.speed_target = 0.0f;
        if (hero_us.strafe_flag_wade != 0) {
            if (hero_us.melee_target != 0) {
                f32 dw14 = vec_distance_xy_us((s32)&hero_us.pos, hero_us.melee_target + 0x10);
                hitw = 0;
                if ((hero_us.on_material_3 != 0) || (hero_us.on_material_11 != 0) || (hero_us.on_material_1 != 0)) {
                    hitw = 1;
                }
                if (((dw14 > 2.0f) && (dw14 < 5.0f)) || (hitw != 0)) {
                    hero_us.speed_target = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                hero_us.intended_vel.x = fast_cos_us(hero_us.rot.z) * hero_us.speed;
                hero_us.intended_vel.y = fast_sin_us(hero_us.rot.z) * hero_us.speed;
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.speed);
            }
        } else {
            hit = 0;
            if ((hero_us.on_material_3 != 0) || (hero_us.on_material_1 != 0) || (hero_us.on_material_11 != 0) || (hero_us.ground_clearance > 4.0f)) {
                hit = 1;
            }
            if (hero_us.melee_target != 0) {
                vec_sub_ab((vu0_v4 *)v0, (vu0_v4 *)(hero_us.melee_target + 0x10), (vu0_v4 *)&hero_us.pos);
                d14 = hero_frame_length_xy((s32)v0);
                if (((d14 > 2.0f) && (d14 < 5.0f)) || (hit != 0)) {
                    hero_us.speed_target = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                vec_set_length_us((s32)v10, (s32)((s8 *)&hero_us), hero_us.speed);
                hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0f);
                vec_add_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v10);
            } else {
                if ((hit != 0) && (hero_us.state_timer < 0x46)) {
                    hero_us.speed_target = 0.075f;
                }
                hero_approach_speed(0.004166667f, 0.004166667f);
                hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.speed);
            }
        }
        if ((hero_us.heading_locked != 0) || (hero_us.melee_target != 0)) {
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.05f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else if (hero_us.anim_frame < 25.0f) {
            hero_auto_aim(8.0f, DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        }
        rise = 0.12833333f;
        if (hero_us.ground_clearance > 2.25f) {
            rise = 0.064166665f;
        } else if (hero_us.ground_clearance > 1.8f) {
            rise = 0.08983333f;
        }
        if ((hero_us.anim_changing == 0) && (hero_us.anim_frame > 23.5f) && (hero_us.vel.z < 0.0f) && (hero_us.air_frames != 0)) {
            *(vu0_q *)(v0) = *(vu0_q *)(&*(vu0_q *)&hero_us.pos);
            hero_raise_along_up((s32)v0, (s32)v0, -0.5f);
            vec_set_length_us((s32)v40, (s32)((s8 *)&hero_us), 2.0f);
            damage_info_fill((s32)v10, (s32)*(void **)&hero_us.body_moby, 0x10000, 2.0f, (s32)v40);
            v10[3] = 5627.925f;
            (((struct HeroUpdateStateFloranaVecC *)v20)->unk_09) = 1;
            (((struct HeroUpdateStateFloranaVecC *)v20)->oclass) = 0x47;
            (((struct HeroUpdateStateFloranaVecC *)v20)->unk_08) = 0;
            ball_damage_us((s32)v0, 0x10, 0.4f, (s32)*(void **)&hero_us.body_moby, (s32)v10);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            hero_us.rumble_timer = 0x32;
            if (wrench_pickup_long_range_us[0] != 0) {
                D_L30_001E22C0_004C05F8->timer_2C = 0;
                D_L30_001E22C0_004C05F8->unk_48 = 0x1E;
                hero_us.unk_224 = 0x23;
                D_L30_001E22C0_004C05F8->unk_40 = 0.1f;
            }
        }
        lim14 = 0xE;
        t14 = hero_us.state_timer;
        if (t14 < 9) {
            vy = hero_up_component((s32)&hero_us.intended_vel);
            height = vy;
            approach_float_us((s32)&height, rise, 0.041666668f);
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, height);
        } else if (t14 > lim14) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.036111113f);
            if (hero_up_component((s32)&hero_us.intended_vel) < 0.0f) {
                hero_us.unk_BE0 = 1.0f;
            }
            cap = -0.6166667f;
            if (D_L30_001D673C_004C05F8 != 0) {
                cap = -1.1666667f;
            }
            if (hero_up_component((s32)&hero_us.intended_vel) < cap) {
                hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, cap);
            }
        }
        }
        break;
    case 0x15:
    case 0x88:
        {
        s32 near;
        s32 go;
        f32 dyaw;
        f32 dist;
        s32 lane;
        hero_us.speed_target = 0.0f;
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) hero_attack_rows_vidcomic_us[hero_us.attack_record].end)) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        go = (hero_us.prev_state == 1) && (hero_us.prev_state_timer >= 0x15);
        if (go == 0) {
            if ((hero_us.heading_locked != 0) || (hero_us.melee_target != 0)) {
                near = 0;
                if (hero_us.gravity_mode != 0) {
                    dyaw = hero_frame_yaw((s32)&hero_us.attack_dir, 0);
                    dist = hero_frame_yaw((s32)&hero_us.attack_dir, 1);
                } else {
                    dyaw = angle_sub_us(hero_us.attack_target_yaw, hero_us.rot.z);
                    dist = angle_sub_directed(1, hero_us.attack_target_yaw, hero_us.rot.z);
                }
                if (dist < DEG_TO_RAD(250.0f)) {
                    near = 1;
                }
                if (dyaw > 0.0f) {
                    hero_us.anim_rate = 1.0f / (dist + 1.0f);
                }
                hero_us.move_angle = hero_us.attack_target_yaw;
                *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
                if (near != 0) {
                    hero_turn_towards(1, 0.057f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
                } else {
                    hero_turn_towards(0, 0.057f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
                }
            } else {
                go = 1;
                if ((hero_us.state == 0x88) && (hero_us.state_timer >= 0xC)) {
                    go = 0;
                } else if ((hero_us.anim_changing == 0) && (hero_us.anim_frame > 6.0f)) {
                    go = 0;
                }
                if (go != 0) {
                    if (hero_us.state == 0x15) {
                        hero_auto_aim(14.0f, DEG_TO_RAD(30.0f), DEG_TO_RAD(45.0f));
                    }
                }
            }
        }
        if ((hero_us.anim_changing == 0) && (hero_us.body_moby->cur_seq == 0x1A) && (anim_frame_crossed(33.0f) != 0)) {
            if ((hero_us.strafe_flag_wade != 0) && (hero_us.speed_own_a < 0.033333335f)) {
                f32 push = 0.021666666f;
                hero_us.intended_vel.x += fast_cos_us(hero_us.rot.z) * push;
                hero_us.intended_vel.y += fast_sin_us(hero_us.rot.z) * push;
                *(vu0_q *)&hero_us.level_velocity = *(vu0_q *)&hero_us.intended_vel;
            }
            if (hero_us.state == 0x15) {
            lane = hero_us.item_slots[0].item;
            if ((lane == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw_us();
            } else if ((lane == 0x7F) && (hero_us.item_slots[0].item == lane) && (ammo_get(-1) == 0)) {
                hero_change_state_vidcomic_us(0, 1);
            } else {
                wrench_throw_us();
            }
            }
        }
        if (hero_us.strafe_flag_wade != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 a15 = angle_add_us(hero_us.rot.z, 3.1415927f);
                f32 k15 = 0.041666668f;
                if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                    k15 = 0.050000004f;
                }
                hero_us.intended_vel.x += fast_cos_us(a15) * k15;
                hero_us.intended_vel.y += fast_sin_us(a15) * k15;
                *(vu0_q *)&hero_us.level_velocity = *(vu0_q *)&hero_us.intended_vel;
            }
            hero_ground_move_us();
        } else {
        hero_approach_speed(0.010277778f, 0.007777778f);
        hero_velocity_along(99999.0f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        }
        }
        break;
    case 0x13:
        {
        struct HeroAttackRow *rec13;
        s32 tgt13;
        f32 d13;
        f32 lo13;
        f32 off13;
        f32 hi13;
        f32 r13;
        f32 dy13;
        f32 e13;
        s32 go13;
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) hero_attack_rows_vidcomic_us[hero_us.attack_record].hit_to)) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        if (hero_us.strafe_flag_wade != 0) {
            hero_ground_move_us();
            break;
        }
        tgt13 = hero_us.melee_target;
        hero_us.speed_target = 0.0f;
        rec13 = &hero_attack_rows_vidcomic_us[hero_us.attack_record];
        if ((tgt13 != 0) && (hero_us.state_timer < 4)) {
            d13 = vec_distance_xy_us(tgt13 + 0x10, (s32)&hero_us.pos);
            if (D_L30_001D673C_004C05F8 != 0) {
                d13 = vec_distance_us(hero_us.melee_target + 0x10, (s32)&hero_us.pos);
            }
            d13 = d13 - 0.5f;
            if (d13 < 0.0f) {
                d13 = 0.0f;
            }
            if (rec13->step == 0) {
                off13 = 0.75f;
                lo13 = 0.8f;
                hi13 = 4.0f;
            } else if (rec13->step == 1) {
                off13 = 0.6f;
                lo13 = 1.7f;
                hi13 = 4.0f;
            } else {
                off13 = 1.3f;
                lo13 = 1.7f;
                hi13 = 1.9f;
            }
            if (hero_us.giant_clank != 0) {
                lo13 *= 3.0f;
            }
            e13 = d13 - off13;
            if (fabs_asm(e13) < lo13 + 3.0f) {
                r13 = e13 / 0.9f;
                if (r13 > hi13) {
                    r13 = hi13;
                }
                if (hero_us.giant_clank != 0) {
                    r13 *= 2.5f;
                }
                if (r13 > 1.0f) {
                    hero_us.attack_speed_scale = r13;
                }
            }
        }
        switch (rec13->step) {
        case 0:
            if (hero_us.anim_frame < 18.0f) {
                hero_us.speed_target = hero_us.attack_speed_scale * 0.07333334f;
            }
            break;
        case 1:
            if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < 9.0f)) {
                if (hero_us.anim_frame > 8.0f) {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.050000004f;
                } else if (hero_us.anim_frame > 7.0f) {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.075f;
                } else {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.095f;
                }
            }
            break;
        case 2:
            if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < 12.0f)) {
                hero_us.speed_target = hero_us.attack_speed_scale * 0.06166667f;
            }
            break;
        }
        approach_float_us((s32)&hero_us.anim_rate, 1.0f, 0.2f);
        if ((hero_us.heading_locked != 0) || (hero_us.melee_target != 0)) {
            if (hero_us.gravity_mode != 0) {
                dy13 = hero_frame_yaw((s32)&hero_us.attack_dir, 0);
            } else {
                dy13 = angle_sub_us(hero_us.attack_target_yaw, hero_us.rot.z);
            }
            r13 = fabs_asm(dy13);
            if ((rec13->step == 1) && (dy13 > 0.0f)) {
                hero_us.anim_rate = 1.0f / (r13 + 1.0f);
            }
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.05f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            go13 = 1;
            if ((rec13->step == 1) && (hero_us.anim_changing == 0) && (hero_us.anim_frame > 7.0f)) {
                go13 = 0;
            }
            if (go13 != 0) {
                hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
            }
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (hero_us.heading_locked != 0) {
            if (hero_us.gravity_mode != 0) {
                hero_velocity_set_direction((s32)&hero_us.attack_dir);
            } else {
                hero_velocity_along(hero_us.attack_target_yaw);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        approach_float_us((s32)&hero_us.speed, 0.0f, 0.006666667f);
        if (D_L30_001D673C_004C05F8 != 0) {
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)(hero_us.unk_BB0), hero_us.speed);
            if (hero_us.ground_clearance > 0.0f) {
                hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            } else {
                hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0f);
            }
            vec_scale_us((s32)&hero_us.move_dir, (s32)&hero_us.move_dir + 0xA20, -1.0f);
        } else {
            hero_us.intended_vel.x = fast_cos_us(hero_us.pushback_yaw) * hero_us.speed;
            hero_us.intended_vel.y = fast_sin_us(hero_us.pushback_yaw) * hero_us.speed;
            if (hero_us.ground_clearance > 0.0f) {
                hero_us.intended_vel.z = hero_us.resolved_velocity.z - 0.0069444445f;
            } else {
                hero_us.intended_vel.z = 0.0f;
            }
            hero_us.move_angle = angle_add_us(hero_us.pushback_yaw, 3.1415927f);
        }
        hero_turn_towards(0, 0.05f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        break;
    case 0x22:
        hero_us.speed_target = 0.0f;
        if (hero_us.heading_locked != 0) {
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            hero_auto_aim(11.0f, DEG_TO_RAD(50.0f), -1.0f);
        }
        hero_approach_speed(0.008333334f, 0.009722223f);
        hero_velocity_along(99999.0f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.015000001f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0x2:
    case 0x75:
        {
        s32 flag;
        f32 f1a;
        f32 f1b;
        f32 scale;
        f32 lim2;
        f32 k13;
        f32 ab;
        f32 ab2;
        f32 lim2b;
        f32 lim2c;
        f32 spd;
        flag = 0;
        if ((hero_us.in_puddle != 0) && (hero_us.water_depth < 0.25f)) {
            flag = 1;
        }
        if ((hero_us.wading != 0) || (flag != 0)) {
            if (hero_us.speed_own_b > NTSC_FRAME_TIME) {
                hero_water_wake_us(0, 2);
            }
            if (hero_us.speed_own_b > 0.008333334f) {
                hero_water_drops_us(2, 4);
            }
            hero_spawn_motion_particles_us(5, 2, 0);
        }
        if (!((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (hero_us.speed_own_b < 0.028333336f) {
                hero_us.run_turning = 1;
                if (fabs_asm(hero_us.turn_left) > DEG_TO_RAD(120.0f)) {
                    if (hero_us.stick_mag == 1.0f) {
                        hero_us.skid = 1;
                    }
                }
            }
            f1b = pad_stick_angle_back(1, 0);
            if (angle_between_us(f1b, pad_stick_angle_back(7, 0)) > DEG_TO_RAD(110.0f)) {
                if (fabs_asm(hero_us.turn_left) > DEG_TO_RAD(70.0f)) {
                    if (hero_us.stick_mag == 1.0f) {
                        hero_us.skid = 1;
                        hero_us.run_turning = 1;
                    }
                }
            }
            if (fabs_asm(hero_us.turn_left) < DEG_TO_RAD(5.0f)) {
                hero_us.run_turning = 0;
            }
        }
        if ((hero_us.idle_time < 3) && (fabs_asm(hero_us.turn_left) > DEG_TO_RAD(90.0f)) && (hero_us.lockon_strafe_back != 0)) {
            hero_us.skid = 1;
            hero_us.run_turning = 1;
        }
        if ((hero_us.skid != 0) && (fabs_asm(hero_us.turn_left) < DEG_TO_RAD(4.0f))) {
            hero_us.skid = 0;
        }
        if (hero_us.stick_mag < 0.2f) {
            if (hero_us.release_flag != 0) {
                hero_us.skid = 1;
            }
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.run_dir);
            hero_us.move_angle = hero_us.run_yaw;
            hero_us.speed_target = 0.0f;
        } else {
            hero_walk_target_us();
            if ((hero_item_in_slot(0) == 9) && ((hero_us.stick_length == 1.0f) || (hero_us.release_flag != 0)) && (hero_us.firing_held == 0)) {
                *(vu0_q *)(&*(vu0_q *)&hero_us.run_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir);
                hero_us.run_yaw = hero_us.move_angle;
                hero_us.release_flag = 1;
            } else {
                *(vu0_q *)(&*(vu0_q *)&hero_us.run_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.facing_dir);
                hero_us.run_yaw = hero_us.rot.z;
            }
        }
        if (hero_us.impulse_speed > 0.0f) {
            hero_push_decay(0.7f, 0.0f);
            (*(vu0_q*)v0) = *(vu0_q *)&hero_us.move_impulse;
            f1a = hero_us.speed_target + hero_forward_dot((s32)v0);
            hero_us.speed_target = f1a;
            if (f1a < 0.011666667f) {
                hero_us.speed_target = 0.011666667f;
            }
            qzero((vu0_v4 *)&hero_us.move_impulse);
        }
        scale = 1.0f;
        if ((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            hero_us.lockon_strafe_heading = hero_us.rot.z;
            *(vu0_q *)(&*(vu0_q *)&hero_us.lockon_strafe_heading_vec) = *(vu0_q *)(&*(vu0_q *)&hero_us.facing_dir);
            if ((hero_us.substate == 1) && (hero_us.skid == 0) && (hero_us.firing_held == 0)) {
                hero_turn_towards(0, 0.037f, 0.13f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
            } else {
                ab = fabs_asm(hero_us.turn_left);
                if (((hero_us.stick_mag < 0.9f) || ((hero_us.firing_held != 0) && (hero_us.skid == 0))) && (ab > DEG_TO_RAD(45.0f))) {
                    scale = 0.0f;
                }
                hero_walk_turn_us();
            }
        }
        hero_body_twist_us();
        hero_back_clank_sway();
        if (hero_us.skid != 0) {
            lim2 = 0.10283334f - fabs_asm(hero_us.turn_left) * 0.09166667f / 3.1415927f;
            if (lim2 < 0.0f) {
                lim2 = 0.0f;
            }
            if (lim2 < hero_us.speed_target) {
                hero_us.speed_target = lim2;
            }
        }
        spd = scale * 0.010277778f;
        k13 = 0.008333334f;
        if (hero_us.skid != 0) {
            lim2b = DEG_TO_RAD(150.0f) - hero_us.turn_left;
            if (lim2b > 1.0f) {
                lim2b = 1.0f;
            }
            if (lim2b < 0.2f) {
                lim2b = 0.2f;
            }
            k13 = 0.004722222f;
            hero_us.speed_target = hero_us.speed_target * lim2b;
        }
        ab2 = fabs_asm(hero_us.turn_left);
        if ((hero_us.stick_mag < 0.75f) && (ab2 > DEG_TO_RAD(35.0f))) {
            lim2c = 1.0f - ab2 * 0.4f;
            if (lim2c < 0.0f) {
                lim2c = 0.0f;
            }
            hero_us.speed_target = hero_us.speed_target * lim2c;
        }
        hero_approach_speed(spd, k13);
        if ((hero_us.run_turning != 0) || (hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            if (hero_us.gravity_mode == 0) {
                if ((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                    hero_velocity_along(hero_us.lockon_strafe_heading);
                } else {
                    hero_velocity_along(hero_us.move_angle);
                }
            } else if ((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_set_direction((s32) (&hero_us.lockon_strafe_heading_vec));
            } else {
                hero_velocity_set_direction((s32) (&hero_us.move_dir));
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.unk_214 != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        }
        break;
    case 0x80:
        {
        f32 tilt;
        s32 n80;
        s32 lim80;
        s32 cnt80;
        s32 i80;
        f32 cl80;
        hero_loop_sound_start(4, (s32) hero_us.body_moby, 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_us.speed_target = 0.19166668f;
        hero_stick_ease((s32)v0, (s32) (hero_us.unk_970), 0.17f);
        tilt = hero_us.stick_mag * (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME) * v0[0];
        if ((D_L30_001D673C_004C05F8 == 0) && (hero_us.state_timer < 0x3C)) {
            hero_us.speed_target = 0.5f;
        }
        n80 = hero_us.state_timer;
        lim80 = 0x32;
        if (n80 < lim80) {
            tilt *= (f32)n80 / (f32)lim80;
        }
        if ((n80 >= 0x15) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            hero_us.unk_984 = 1;
        }
        if (hero_us.stick_mag > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_velocity_along(99999.0f);
        if (D_L30_001D673C_004C05F8 != 0) {
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.ground_point);
            hero_raise_along_up((s32)v10, (s32)v10, 0.17f);
            func_L01_00445208_004C05F8((s32) (&hero_us.pos), (s32)v10, (s32) (hero_us.unk_980), 0.04f, 0.3f, 0.125f);
        } else {
            game_spring((s32) (&hero_us.pos.z), (s32) (hero_us.unk_980), hero_us.ground_z + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        vec_scale_us((s32)v10, (s32)&hero_us.vel, 3.0f);
        vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)&hero_us.pickup_point);
        cnt80 = ball_damage_us((s32)v10, 0, 0.57f, (s32) hero_us.body_moby, 0);
        if (cnt80 != 0) {
            vec_scale_us((s32)v20, (s32)&hero_us.vel, 7.0f);
            for (i80 = 0; i80 < cnt80; i80++) {
                if (moby_is_class_500_to_540_us(((s32 *)D_L30_001ED080_004C05F8)[i80]) != 0) {
                    damage_queue_add(((s32 *)D_L30_001ED080_004C05F8)[i80], (s32) hero_us.body_moby, 0x10000, (s32) (&hero_us.pos), (s32)v20, 1.0f);
                }
            }
        }
        hero_root_spring_set_gains(0.017f, 0.3f);
        hero_chest_spring_set_gains(0.025f, 0.3f);
        hero_neck_spring_set_gains(0.03f, 0.27f);
        cl80 = tilt * 27.0f;
        if (cl80 > 1.7f) {
            cl80 = 1.7f;
        } else if (cl80 < -1.7f) {
            cl80 = -1.7f;
        }
        hero_joint_springs_vidcomic_us[0].targets.x = -cl80;
        hero_joint_springs_vidcomic_us[3].targets.z = cl80 * 0.5f;
        hero_joint_springs_vidcomic_us[2].targets.z = cl80 * 0.5f;
        }
        break;
    case 0x2E:
        hero_ground_move_us();
        if (!((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            f32 a2E;
            f32 b2E;
            f32 r2E;
            f32 y2E;
            f32 s2E;
            a2E = 0.2f;
            b2E = 0.04f;
            hero_root_spring_set_gains(b2E, a2E);
            hero_waist_spring_set_gains(b2E, a2E);
            hero_chest_spring_set_gains(b2E, a2E);
            hero_neck_spring_set_gains(0.02f, a2E);
            if ((temp_fp->unk_43) == 0x32) {
                r2E = hero_us.turn_left;
                if (r2E > 1.4f) {
                    r2E = 1.4f;
                } else if (r2E < -1.4f) {
                    r2E = -1.4f;
                }
                hero_joint_springs_vidcomic_us[0].targets.x = r2E * -0.14f;
                hero_joint_springs_vidcomic_us[1].targets.z = r2E * 0.3f;
                hero_joint_springs_vidcomic_us[2].targets.x = r2E * -0.22f;
                hero_joint_springs_vidcomic_us[3].targets.z = r2E * 0.4f;
                hero_joint_springs_vidcomic_us[3].targets.y = fabs_asm(r2E) * -0.09f;
                hero_joint_springs_vidcomic_us[3].targets.x = fabs_asm(r2E) * 0.08f;
            } else if ((temp_fp->unk_43) == 0x54) {
                y2E = angle_add_us(angle_sub_us(fast_atan2_us(hero_us.vel.x, hero_us.vel.y), hero_us.rot.z), 3.1415927f);
                s2E = hero_us.speed_own_b / 0.050000004f * DEG_TO_RAD(20.0f);
                if (s2E > DEG_TO_RAD(25.0f)) {
                    s2E = DEG_TO_RAD(25.0f);
                }
                {
                f32 sn2E = fast_cos_us(y2E) * s2E;
                f32 cn2E = -fast_sin_us(y2E) * s2E;
                hero_joint_springs_vidcomic_us[1].targets.y = sn2E;
                hero_joint_springs_vidcomic_us[1].targets.x = cn2E;
                }
            }
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.0069444445f);
        } else {
            *(s32 *)&hero_us.intended_vel.z = 0;
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.041666668f);
        }
        break;
    case 0x30:
        {
        f32 yaw30;
        f32 d30;
        f32 t30;
        f32 vz30;
        hero_loop_sound_start(2, (s32)hero_us.body_moby, 6);
        hero_spawn_motion_particles_us(4, 2, 0);
        v0[0] = hero_us.pos.x + rand_range_us(-0.25f, 0.25f);
        v0[1] = hero_us.pos.y + rand_range_us(-0.25f, 0.25f);
        v0[2] = hero_us.pos.z + rand_range_us(-0.1f, 0.4f);
        vec_scale_us((s32)v10, (s32)&hero_us.vel, 0.9f);
        v10[0] += rand_range_us(-0.011666667f, 0.011666667f);
        v10[1] += rand_range_us(-0.011666667f, 0.011666667f);
        v10[2] += rand_range_us(NTSC_FRAME_TIME, 0.033333335f);
        particle_spawn_fading_puff((s32)v0, (s32)v10, rand_range_us(37800.0f, 75600.0f));
        hero_us.move_angle = hero_us.move_angle2;
        yaw30 = hero_us.rot.z;
        hero_turn_towards(0, 0.033f, 0.3f, DEG_TO_RAD(240.0f) * NTSC_FRAME_TIME);
        d30 = angle_between_us(hero_us.rot.z, yaw30);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.0019444445f);
        vz30 = hero_us.vel.z - 0.013888889f;
        hero_us.intended_vel.z = vz30;
        if (vz30 > -0.011111111f) {
            hero_us.intended_vel.z = -0.011111111f;
        }
        if (d30 > (DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME)) {
            d30 = DEG_TO_RAD(80.0f) * NTSC_FRAME_TIME;
        }
        t30 = d30 * 9.0f;
        angle_spring((s32)&hero_us.rot, t30 * 0.5f, (s32)(hero_us.unk_B34), 0.007f, 0.17f, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME, 0);
        angle_spring((s32)&hero_us.rot.y, -hero_us.unk_B24, (s32)(hero_us.unk_B38), 0.035f, 0.3f, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        hero_joint_springs_vidcomic_us[1].targets.z = t30 * 2.1f;
        hero_joint_springs_vidcomic_us[1].targets.x = t30 * 3.5f;
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
        {
        u32 st27;
        s32 t278C;
        s32 lane27;
        s32 def27;
        s32 sel27;
        s32 go27;
        s32 t5E0;
        s32 k27;
        s32 n27;
        s32 c27;
        f32 a27;
        f32 r27;
        f32 m27;
        f32 x27;
        f32 spd27;
        f32 aK;
        f32 aL;
        f32 rL;
        f32 lL;
        s32 nI;
        f32 b27;
        f32 c578;
        s32 spFC;
        f32 sp100;
        s32 sp104;
        f32 sp108;
        f32 sp10C;
        st27 = hero_us.state;
        if (((u32)(st27 - 0x28) >= 2U) && (st27 != 0x3E)) {
            hero_loop_sound_start(0, (s32)*(void **)&hero_us.body_moby, 0);
        } else {
            t278C = hero_us.unk_278C;
            if (t278C != -1) {
                struct SoundSlot *o = (struct SoundSlot *)((u8 *)sound_slots_base_us + (t278C << 7));
                if ((o->owner == hero_us.body_moby) && (o->state != 0)) {
                    sound_stop_us(t278C);
                }
            }
            hero_us.unk_278C = -1;
        }
        st27 = hero_us.state;
        if ((st27 == 0x27) || (st27 == 0x2A)) {
            f32 aB;
            f32 rB;
            *(vu0_q *)v0 = *(vu0_q *)&hero_us.pos;
            aB = angle_add_us(hero_us.rail_dir_yaw, rand_range_signed_us(0.0f, DEG_TO_RAD(30.0f)));
            rB = rand_range_us(0.06666667f, 0.116666675f);
            v10[0] = fast_cos_us(aB) * rB;
            v10[1] = fast_sin_us(aB) * rB;
            v10[2] = 0.0f;
            v10[2] = rand_range_us(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            particle_spawn_spark_us((s32)v0, (s32)v10, 0, -1.0f, 0.0f);
        }
        lane27 = hero_us.item_slots[0].item;
        def27 = (((ItemDef *)weapon_table_vidcomic_us)[item_weapon_rows_us[lane27]].unk_18 != 0);
        if (lane27 == 0xB) {
            def27 = 0;
        }
        sel27 = 0;
        if (def27 != 0) {
            sel27 = hero_us.firing_held != 0;
        }
        spline_nearest(hero_us.rail_spline, (s32)&hero_us.pos, (s32)&hero_us.rail_point, (s32)&hero_us.rail_segment, (s32)&hero_us.rail_segment_distance, 999.0f, hero_us.rail_spline_loops, 2.0f, 2.5f);
        if (hero_us.rail_switching != 0) {
            spline_nearest(hero_us.transfer_from_spline, (s32)&hero_us.pos, (s32)&hero_us.prev_rail_point, (s32)&hero_us.prev_rail_segment, (s32)&hero_us.prev_rail_segment_distance, 999.0f, hero_us.transfer_from_loops, 2.0f, 2.5f);
        }
        go27 = 0;
        if (hero_us.ground_clearance > 1.0699999f) {
            st27 = hero_us.state;
            if ((st27 != 0x28) && (st27 != 0x3E) && (hero_us.rail_switching == 0)) {
                go27 = hero_us.state_type_frames >= 0x1F;
            }
        }
        if (go27 != 0) {
            hero_us.grind_high_frames++;
        } else {
            hero_us.grind_high_frames = 0;
        }
        t5E0 = hero_us.rail_off_frames;
        if (((t5E0 != 0) && ((hero_us.rail_off_frames = t5E0 + 1) != 0)) || (go27 != 0)) {
            *(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity;
            if ((u32)(hero_us.state - 0x28) < 2U) {
                hero_jump_vertical_us();
                break;
            }
            if (vec_length_xy_us((s32)&hero_us.intended_vel) < 0.041666668f) {
                approach_float_us((s32)&hero_us.speed, 0.06666667f, 0.011111111f);
                hero_us.intended_vel.x = fast_cos_us(hero_us.rail_dir_yaw) * hero_us.speed;
                hero_us.intended_vel.y = fast_sin_us(hero_us.rail_dir_yaw) * hero_us.speed;
            }
            hero_us.intended_vel.z = hero_us.intended_vel.z - 0.0061111115f;
            break;
        }
        b27 = (f32)hero_us.delta;
        spd27 = hero_us.grind_rail_speed * b27;
        if (hero_us.state == 0x3E) {
            spd27 = hero_us.grind_recoil_speed * b27;
        }
        spline_advance(hero_us.rail_spline, (s32)v0, (s32)&hero_us.rail_segment, (s32)&hero_us.rail_segment_distance, spd27, hero_us.rail_spline_loops);
        if (hero_us.rail_switching != 0) {
            spline_advance(hero_us.transfer_from_spline, (s32)v10, (s32)&hero_us.prev_rail_segment, (s32)&hero_us.prev_rail_segment_distance, spd27, hero_us.transfer_from_loops);
        }
        if (hero_us.state_type_frames >= 0x5B) {
            f32 rS = hero_us.speed_own_a * 30.0f;
            f32 aS;
            *(vu0_q *)v20 = *(vu0_q *)&hero_us.pos;
            spFC = hero_us.rail_segment;
            sp100 = hero_us.rail_segment_distance;
            k27 = spline_advance(hero_us.rail_spline, (s32)v20, (s32)&spFC, (s32)&sp100, rS, hero_us.rail_spline_loops);
            *(vu0_q *)v30 = *(vu0_q *)&hero_us.pos;
            spFC = hero_us.rail_segment;
            sp100 = hero_us.rail_segment_distance;
            k27 |= spline_advance(hero_us.rail_spline, (s32)v30, (s32)&spFC, (s32)&sp100, rS + 0.1f, hero_us.rail_spline_loops);
            if (((k27 == 0) || (hero_us.rail_spline_loops != 0)) && (hero_us.state == 0x27)) {
                aS = angle_sub_us(hero_us.rail_dir_yaw, fast_atan2_us(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                if (aS > DEG_TO_RAD(45.0f)) {
                    aS = DEG_TO_RAD(45.0f);
                }
                if (aS < -DEG_TO_RAD(45.0f)) {
                    aS = -DEG_TO_RAD(45.0f);
                }
                hero_root_spring_set_gains(0.03f, 0.2f);
                if (hero_us.grind_anim_variant != 0) {
                    hero_joint_springs_vidcomic_us[0].targets.y = -aS;
                } else {
                    hero_joint_springs_vidcomic_us[0].targets.y = aS;
                }
            }
        }
        st27 = hero_us.state;
        if ((st27 != 0x28) && (st27 != 0x3E) && (st27 != 0x29)) {
            hero_joint_springs_vidcomic_us[0].targets.x = fast_atan2_us(vec_length_xy_us((s32)&hero_us.vel), hero_us.vel.z);
        }
        if (def27 != 0) {
            m27 = 0.3f;
            hero_neck_spring_set_gains(0.017f, m27);
            hero_waist_spring_set_gains(0.027f, m27);
            hero_chest_spring_set_gains(0.027f, m27);
            if (hero_us.grind_look_moby != 0) {
                f32 aH;
                vec_sub_ab((vu0_v4 *)v20, (vu0_v4 *)(hero_us.grind_look_moby + 0x10), (vu0_v4 *)&hero_us.pos);
                vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32)&hero_us.unk_40);
                aH = fast_atan2_us(v20[0], v20[1]);
                if (hero_us.body_moby->prev_seq == 0x2C) {
                    aH = angle_sub_us(aH, DEG_TO_RAD(90.0f));
                    hero_joint_springs_vidcomic_us[3].targets.z = aH * 0.3f;
                    hero_joint_springs_vidcomic_us[2].targets.z = aH * 0.2f;
                } else {
                    aH = angle_sub_us(aH, -DEG_TO_RAD(90.0f));
                    hero_joint_springs_vidcomic_us[3].targets.z = aH * 0.3f;
                    hero_joint_springs_vidcomic_us[2].targets.z = aH * 0.5f;
                }
            } else {
                c27 = hero_us.body_moby->cur_seq;
                if (c27 == 0x2C) {
                    hero_joint_springs_vidcomic_us[3].targets.z = angle_add_us(-DEG_TO_RAD(47.0f), hero_us.target_yaw);
                    hero_joint_springs_vidcomic_us[1].targets.z = angle_add_us(DEG_TO_RAD(42.0f), hero_us.target_yaw / 1.7f);
                    hero_joint_springs_vidcomic_us[2].targets.z = angle_add_us(DEG_TO_RAD(42.0f), hero_us.target_yaw / 1.7f);
                } else if (c27 == 0x43) {
                    hero_joint_springs_vidcomic_us[3].targets.z = angle_add_us(DEG_TO_RAD(8.0f), hero_us.target_yaw);
                    hero_joint_springs_vidcomic_us[1].targets.z = angle_add_us(-DEG_TO_RAD(4.0f), hero_us.target_yaw * 0.5f);
                    hero_joint_springs_vidcomic_us[2].targets.z = angle_add_us(-DEG_TO_RAD(4.0f), hero_us.target_yaw * 0.5f);
                } else if (c27 == 0x42) {
                    hero_joint_springs_vidcomic_us[3].targets.z = angle_add_us(-DEG_TO_RAD(47.0f), hero_us.target_yaw);
                    hero_joint_springs_vidcomic_us[1].targets.z = angle_add_us(DEG_TO_RAD(42.0f), hero_us.target_yaw / 1.7f);
                    hero_joint_springs_vidcomic_us[2].targets.z = angle_add_us(DEG_TO_RAD(42.0f), hero_us.target_yaw / 1.7f);
                }
            }
        }
        nI = step_index(hero_us.rail_spline, hero_us.rail_segment, hero_us.delta, hero_us.rail_spline_loops);
        vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)((u8 *)hero_us.rail_spline + nI * 16 + 0x10), (vu0_v4 *)v0);
        if (vec_length_us((s32)v20) < 0.001f) {
            if (hero_us.rail_segment == nI) {
                hero_us.rail_off_frames = 1;
                break;
            }
        } else {
            hero_us.rail_dir_yaw = fast_atan2_us(v20[0], v20[1]);
            hero_us.rail_pitch = fast_atan2_us(vec_length_xy_us((s32)v20), v20[2]);
        }
        hero_us.move_angle = angle_add_us(hero_us.rail_dir_yaw, hero_us.grind_yaw_offset);
        hero_turn_towards(0, 0.015f, 0.15f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        st27 = hero_us.state;
        if ((((u32)(st27 - 0x28) < 2U) && (hero_us.landed_frames == 0)) || (st27 == 0x3E)) {
            if (hero_us.grind_search_flag != 0) {
                f32 aJ;
                aJ = fast_atan2_us(hero_us.jump_target_x - hero_us.pos.x, hero_us.jump_target_y - hero_us.pos.y);
                if (angle_between_us(hero_us.rot.z, aJ) < DEG_TO_RAD(90.0f)) {
                    hero_us.move_angle = aJ;
                    hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
                }
            }
            if ((hero_us.rail_switching != 0) && (hero_us.rail_transfer_frames < 0x31)) {
                f32 a578;
                f32 a88;
                s32 n618;
                n618 = hero_us.rail_transfer_frames + 1;
                vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)v0, (vu0_v4 *)v10);
                hero_us.rail_transfer_frames = n618;
                vec_scale_us((s32)v20, (s32)v20, (f32)n618 / 48.0f);
                vec_sub_ba((vu0_v4 *)v30, (vu0_v4 *)v0, (vu0_v4 *)v10);
                vec_scale_us((s32)v30, (s32)v30, (f32)(hero_us.rail_transfer_frames - 1) / 48.0f);
                hero_us.pos.z = hero_us.pos.z + (v20[2] - v30[2]);
                vec_add_ba((vu0_v4 *)v30, (vu0_v4 *)v10, (vu0_v4 *)v20);
                vec_sub_ab((vu0_v4 *)v20, (vu0_v4 *)v30, (vu0_v4 *)&hero_us.pos);
                hero_us.intended_vel.x = v20[0];
                hero_us.intended_vel.y = v20[1];
                vec_sub_ab((vu0_v4 *)v20, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.rail_point);
                a578 = hero_us.rail_point.z;
                a88 = hero_us.pos.z + v20[2];
                hero_us.pos.z = a88;
                if (a88 < a578) {
                    if (hero_us.rail_transfer_frames < 0x31) {
                        if (a88 < a578) {
                            hero_us.pos.z = a578;
                        }
                    }
                }
            } else {
                vec_sub_ab((vu0_v4 *)v20, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.rail_point);
                hero_us.intended_vel.x = v20[0];
                hero_us.intended_vel.y = v20[1];
                hero_us.pos.z = hero_us.pos.z + v20[2];
                vec_sub_ba((vu0_v4 *)v30, (vu0_v4 *)&hero_us.rail_point, (vu0_v4 *)&hero_us.pos);
                v30[2] = 0.0f;
                if (vec_length_us((s32)v30) > NTSC_FRAME_TIME) {
                    vec_set_length_us((s32)v30, (s32)v30, NTSC_FRAME_TIME);
                }
                hero_us.pos.x = hero_us.pos.x + v30[0];
                hero_us.pos.y = hero_us.pos.y + v30[1];
            }
            if (hero_us.state == 0x3E) {
                hero_us.intended_vel.z = hero_us.intended_vel.z - 0.006388889f;
            } else {
                hero_jump_vertical_us();
            }
        } else {
            hero_us.rail_switching = 0;
            aK = 0.0f;
            if ((hero_us.stick_mag > 0.2f) && (sel27 != 0)) {
                hero_stick_move_vidcomic(1.0f, 0);
                aK = angle_sub_us(hero_us.move_angle, hero_us.rail_dir_yaw);
                if (aK > DEG_TO_RAD(45.0f)) {
                    aK = DEG_TO_RAD(45.0f);
                } else if (aK < -DEG_TO_RAD(45.0f)) {
                    aK = -DEG_TO_RAD(45.0f);
                }
            }
            angle_spring((s32)&hero_us.target_yaw, aK, (s32)(hero_us.unk_644), 0.015f, 0.3f, 0.0f, 0);
            approach_float_us((s32)&hero_us.grind_base_speed, 0.20000002f, 0.004166667f);
            sp104 = hero_us.rail_segment;
            sp108 = hero_us.rail_segment_distance;
            *(vu0_q *)v20 = *(vu0_q *)&hero_us.pos;
            spline_advance(hero_us.rail_spline, (s32)v20, (s32)&sp104, (s32)&sp108, 0.3f, hero_us.rail_spline_loops);
            aL = fast_atan2_us(vec_distance_xy_us((s32)&hero_us.rail_point, (s32)v20), v20[2] - hero_us.rail_point.z);
            if (aL > 0.0f) {
                rL = aL * (1.0f / DEG_TO_RAD(30.0f)) * -0.041666668f;
                if (aL > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
                    hero_us.grind_pose = 0;
                } else if ((aL < DEG_TO_RAD(8.0f)) && (hero_us.grind_pose == 0)) {
                    hero_us.grind_pose = -1;
                }
            } else {
                rL = -aL * (1.0f / DEG_TO_RAD(20.0f)) * 0.13333334f;
                if (aL < -DEG_TO_RAD(11.0f)) {
                    hero_us.grind_pose = 1;
                } else if ((aL > -DEG_TO_RAD(7.0f)) && (hero_us.grind_pose == 1)) {
                    hero_us.grind_pose = -1;
                }
            }
            if (hero_us.grind_slope_term < rL) {
                approach_float_us((s32)&hero_us.grind_slope_term, rL, 0.0022222223f);
            } else {
                approach_float_us((s32)&hero_us.grind_slope_term, rL, 0.00055555557f);
            }
            if (hero_us.grind_slope_term > 0.20000002f) {
                hero_us.grind_slope_term = 0.20000002f;
            }
            do {
            if (hero_us.grind_slope_term < -0.041666668f) {
                hero_us.grind_slope_term = -0.041666668f;
            }
            hero_us.grind_rail_speed = hero_us.grind_base_speed + hero_us.grind_slope_term;
            if (hero_us.grind_rail_speed < 0.0f) {
                hero_us.grind_rail_speed = 0.0f;
            }
            vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.rail_point);
            vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)&hero_us.rail_point, (vu0_v4 *)&hero_us.pos);
            sp10C = -vec_length_us((s32)v20);
            game_spring((s32)&sp10C, (s32)&hero_us.offset_length, 0.0f, 0.03f, 0.3f, 0.116666675f);
            {
            f32 l2 = vec_length_us((s32)v20);
            if (l2 < hero_us.offset_length) {
                hero_us.offset_length = l2;
            }
            if (hero_us.offset_length < l2) {
                vec_set_length_us((s32)v20, (s32)v20, hero_us.offset_length);
            }
            }
            vec_add_ab((vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v20);
            } while (0);
            {
            f32 a88 = hero_us.pos.z;
            f32 a578 = hero_us.rail_point.z;
            if (a88 < a578) {
                if (hero_us.ground_clearance < 1.0f) {
                    if (a88 < a578) {
                        hero_us.pos.z = a578;
                    }
                }
            }
            }
        }
        if (hero_us.state == 0x2A) {
            if (hero_us.state_timer < 0x14) {
                f32 aM;
                aM = angle_add_us(hero_us.rail_dir_yaw, rand_range_signed_us(DEG_TO_RAD(20.0f), DEG_TO_RAD(35.0f)));
                v40[4] = fast_cos_us(aM);
                v40[5] = fast_sin_us(aM);
                v40[6] = 0.0f;
                damage_info_fill((s32)v20, (s32)*(void **)&hero_us.body_moby, 0x10000, 1.0f, (s32)&v40[4]);
                *(vu0_q *)&v40[8] = *(vu0_q *)&hero_us.pos;
                v40[10] += 0.6f;
                ball_damage_us((s32)&v40[8], 0x10, 1.0f, (s32)*(void **)&hero_us.body_moby, (s32)v20);
            }
        }
        }
        break;
    case 0x76:
        {
        s32 n76;
        f32 a76;
        f32 r76;
        f32 l76;
        f32 spFC;
        hero_hands_point((s32)v0);
        if (hero_us.body_moby->cur_seq == 0x53) {
            if (level_current_us != 2) {
                hero_loop_sound_start(0, (s32)*(void **)&hero_us.body_moby, 0);
            } else {
                hero_loop_sound_start(0, (s32)*(void **)&hero_us.body_moby, 0x17);
            }
            if (D_L30_001DF2C0_004C05F8 & 1) {
                *(vu0_q *)v10 = *(vu0_q *)v0;
                vec_scale_us((s32)v20, (s32)&hero_us.vel, 0.4f);
                a76 = angle_add_us(hero_us.zip_heading, rand_range_signed_us(0.0f, DEG_TO_RAD(30.0f)));
                r76 = rand_range_us(0.0f, 0.06666667f);
                v20[0] += fast_cos_us(a76) * r76;
                v20[1] += fast_sin_us(a76) * r76;
                v20[2] = rand_range_us(0.050000004f, 0.083333336f);
                v20[3] = -0.009722223f;
                particle_spawn_spark_us((s32)v10, (s32)v20, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(hero_us.zip_spline, (s32)v0, (s32)&hero_us.zip_found_point, (s32)&hero_us.zip_segment, (s32)&hero_us.zip_position, 999.0f, hero_us.zip_rail_flags, 8.0f, 2.5f);
        if (hero_us.zipline_end_frames != 0) {
            hero_us.zipline_end_frames++;
            *(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity;
            hero_us.intended_vel.z = hero_us.intended_vel.z - 0.0061111115f;
            break;
        }
        spline_advance(hero_us.zip_spline, (s32)v10, (s32)&hero_us.zip_segment, (s32)&hero_us.zip_position, hero_us.zipline_speed, hero_us.zip_rail_flags);
        n76 = step_index(hero_us.zip_spline, hero_us.zip_segment, 1, hero_us.zip_rail_flags);
        vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)((u8 *)hero_us.zip_spline + n76 * 16 + 0x10), (vu0_v4 *)v10);
        if (vec_length_us((s32)v20) < 0.001f) {
            if (hero_us.zip_segment == n76) {
                hero_us.zipline_end_frames = 1;
                break;
            }
        } else {
            hero_us.zip_heading = fast_atan2_us(v20[0], v20[1]);
            hero_us.zip_slope = fast_atan2_us(vec_length_xy_us((s32)v20), v20[2]);
        }
        *(vu0_q *)&hero_us.zip_last_step = *(vu0_q *)v20;
        ((HeroUpdateStateFloranaHero *)((struct Hero *)((s8 *)&hero_us)))->q[0x190/16] = *(vu0_q *)v20;
        hero_us.move_angle = hero_us.zip_heading;
        hero_turn_towards(0, 0.018f, 0.2f, DEG_TO_RAD(370.0f) * NTSC_FRAME_TIME);
        approach_float_us((s32)&hero_us.zipline_speed, 0.23333335f, 0.0025f);
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v10, (vu0_v4 *)&hero_us.zip_found_point);
        vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)&hero_us.zip_found_point, (vu0_v4 *)v0);
        spFC = -vec_length_us((s32)v20);
        game_spring((s32)&spFC, (s32)&hero_us.zip_hand_dist, 0.0f, 0.05f, 0.3f, 0.16666667f);
        l76 = vec_length_us((s32)v20);
        if (l76 < hero_us.zip_hand_dist) {
            hero_us.zip_hand_dist = l76;
        }
        if (hero_us.zip_hand_dist < l76) {
            vec_set_length_us((s32)v20, (s32)v20, hero_us.zip_hand_dist);
        }
        vec_add_ab((vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v20);
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        if (hero_us.gravity_mode != 2) {
            StepAngleTowardTarget((s32)&hero_us.rot.y, 0, 0.0f, DEG_TO_RAD(4.5f));
        }
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.ledge_hang, (vu0_v4 *)&hero_us.pos);
        vec_clamp_length_us((s32)&hero_us.intended_vel, 0.06666667f);
        approach_float_us((s32)&hero_us.ledge_smoothed_z, hero_us.pos.z, 0.050000004f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.02f, 0.2f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.ledge_hang, (vu0_v4 *)&hero_us.pos);
        vec_clamp_length_us((s32)&hero_us.intended_vel, 0.028333336f);
        approach_float_us((s32)&hero_us.ledge_smoothed_z, hero_us.pos.z, 0.050000004f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.02f, 0.2f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)&v40[8], (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.state == 0x19) {
            vec3_cross_us((s32)v40, (s32)&hero_us.down, (s32)&v40[8]);
        } else {
            vec3_cross_us((s32)v40, (s32)&v40[8], (s32)&hero_us.down);
        }
        vec_set_length_us((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((vu0_v4 *)&v40[4], (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v40);
        if (hero_detect_ledge_us((s32)&hero_us.pos, (s32)&hero_us.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)&v40[4], (s32)&hero_us.rot, (s32)v0) != 0) {
            vec_sub_ba((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.pos);
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_ledge_shimmy_frame_speeds_vidcomic_us[(s32)hero_us.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        if (hero_us.state == 0x2C) {
            f32 p2C;
            p2C = 0.0f;
            if (hero_us.ground_clearance > 4.0f) {
                p2C = DEG_TO_RAD(25.0f);
            }
            *(vu0_q *)v0 = *(vu0_q *)&hero_us.rot;
            angle_spring((s32)&v0[1], p2C, (s32)&hero_us.unk_A4, 0.02f, 0.3f, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, 0);
            angle_spring((s32)v0, 0.0f, (s32)&hero_us.rot_spring_velocity, 0.02f, 0.3f, DEG_TO_RAD(150.0f) * NTSC_FRAME_TIME, 0);
            hero_rotate_about_centre(hero_us.rot_spring_velocity, hero_us.unk_A4, 0.0f);
            if (hero_us.ground_clearance > 1.0f) {
                hero_us.substate = 1;
            }
        }
        hero_walk_target_us();
        if (hero_us.land_lockout == 0) {
            hero_state_movement_vidcomic_us();
        }
        hero_body_twist_us();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.fall_gravity);
        if (hero_up_component((s32)&hero_us.intended_vel) < -0.8333334f) {
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -0.8333334f);
        }
        break;
    case 0x79:
        hero_us.no_firing = 1;
        approach_float_us((s32)&hero_us.fatal_fall_roll_rate, hero_us.fatal_fall_roll_target, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
        approach_float_us((s32)&hero_us.fatal_fall_pitch_rate, hero_us.fatal_fall_pitch_target, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
        hero_rotate_about_centre(hero_us.fatal_fall_roll_rate, hero_us.fatal_fall_pitch_rate, 0.0f);
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.9f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.fall_gravity);
        if (hero_up_component((s32)&hero_us.intended_vel) < -0.8333334f) {
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -0.8333334f);
        }
        break;
    case 0xB0:
        {
        f32 dB0;
        f32 sB0;
        f32 tB0;
        f32 yB0;
        f32 kB0;
        f32 qB0;
        f32 oB0;
        qB0 = 0.25f;
        hero_stick_move_vidcomic(0.13333334f, 0);
        kB0 = 0.015f;
        oB0 = hero_us.move_angle;
        hero_us.move_angle = ((struct Hero *)D_L30_001E22D8_004C05F8)->facing_dir.x;
        hero_turn_towards(0, 0.008f, 0.3f, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
        hero_us.move_angle = oB0;
        hero_air_steer_us(0.004166667f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(kB0, qB0);
        hero_chest_spring_set_gains(kB0, qB0);
        hero_neck_spring_set_gains(0.008f, qB0);
        dB0 = hero_us.turn_left * 0.7f;
        if (dB0 > 1.2f) {
            dB0 = 1.2f;
        } else if (dB0 < -1.2f) {
            dB0 = -1.2f;
        }
        hero_joint_springs_vidcomic_us[0].targets.x = -dB0 * 0.52f;
        if (hero_joint_springs_vidcomic_us[0].targets.x > 0.28f) {
            hero_joint_springs_vidcomic_us[0].targets.x = 0.28f;
        } else if (hero_joint_springs_vidcomic_us[0].targets.x < -0.28f) {
            hero_joint_springs_vidcomic_us[0].targets.x = -0.28f;
        }
        hero_joint_springs_vidcomic_us[3].targets.z = dB0 * 1.2f;
        hero_joint_springs_vidcomic_us[1].targets.z = dB0 * 0.58f;
        hero_joint_springs_vidcomic_us[2].targets.x = dB0 * -0.28f;
        if (hero_joint_springs_vidcomic_us[3].targets.z > 0.6f) {
            hero_joint_springs_vidcomic_us[3].targets.z = 0.6f;
        } else if (hero_joint_springs_vidcomic_us[3].targets.z < -0.6f) {
            hero_joint_springs_vidcomic_us[3].targets.z = -0.6f;
        }
        hero_joint_springs_vidcomic_us[3].targets.x = fabs_asm(dB0) * 0.16f;
        hero_joint_springs_vidcomic_us[0].targets.y = angle_add_us(hero_joint_springs_vidcomic_us[0].targets.y, -DEG_TO_RAD(7.0f));
        if (hero_us.stick_mag > 0.1f) {
            yB0 = angle_sub_us(hero_us.move_angle, hero_us.rot.z);
            sB0 = hero_us.stick_mag * DEG_TO_RAD(35.0f);
            hero_joint_springs_vidcomic_us[0].targets.x = -fast_sin_us(yB0) * sB0;
            hero_joint_springs_vidcomic_us[0].targets.y = angle_add_us(hero_joint_springs_vidcomic_us[0].targets.y, fast_cos_us(yB0) * sB0);
            if (hero_joint_springs_vidcomic_us[0].targets.x > DEG_TO_RAD(27.0f)) {
                hero_joint_springs_vidcomic_us[0].targets.x = DEG_TO_RAD(27.0f);
            } else if (hero_joint_springs_vidcomic_us[0].targets.x < -DEG_TO_RAD(27.0f)) {
                hero_joint_springs_vidcomic_us[0].targets.x = -DEG_TO_RAD(27.0f);
            }
            if (hero_joint_springs_vidcomic_us[0].targets.y > DEG_TO_RAD(27.0f)) {
                hero_joint_springs_vidcomic_us[0].targets.y = DEG_TO_RAD(27.0f);
            } else if (hero_joint_springs_vidcomic_us[0].targets.y < -DEG_TO_RAD(27.0f)) {
                hero_joint_springs_vidcomic_us[0].targets.y = -DEG_TO_RAD(27.0f);
            }
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.019444445f);
        if (hero_up_component((s32)&hero_us.intended_vel) < -0.18333334f) {
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -0.18333334f);
        }
        }
        break;
    case 0x8:
        {
        f32 g8;
        f32 m8;
        f32 h8;
        f32 sp8;
        if (hero_item_in_slot(3) == 2) {
            s32 t279C = hero_us.effect;
            if (t279C != -1) {
                struct SoundSlot *o = (struct SoundSlot *)((u8 *)sound_slots_base_us + (t279C << 7));
                if ((o->owner == hero_us.body_moby) && (o->state != 0)) {
                    sound_stop_us(t279C);
                }
            }
            hero_us.effect = -1;
            hero_loop_sound_start(3, (s32) *(void **)&hero_us.body_moby, 2);
        } else {
            s32 t2798 = hero_us.pack_sound_slot;
            if (t2798 != -1) {
                struct SoundSlot *o = (struct SoundSlot *)((u8 *)sound_slots_base_us + (t2798 << 7));
                if ((o->owner == hero_us.body_moby) && (o->state != 0)) {
                    sound_stop_us(t2798);
                }
            }
            hero_us.pack_sound_slot = -1;
            hero_loop_sound_start(4, (s32) *(void **)&hero_us.body_moby, 0xD);
        }
        g8 = 0.050000004f;
        if (hero_us.item_slots[3].item == 3) {
            g8 = 0.083333336f;
        }
        h8 = hero_us.sink_override;
        m8 = 0.72f;
        if (h8 != 0.0f) {
            m8 = h8;
        }
        sp8 = hero_up_component((s32)&hero_us.intended_vel);
        hero_stick_move_vidcomic(g8, 0);
        hero_turn_towards(0, 0.025f, 0.3f, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_velocity_along(99999.0f);
        hero_body_twist_us();
        hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
        game_spring((s32)&sp8, (s32)hero_us.unk_A18, -g8 * m8, 0.025f, 0.3f, 0.28333336f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -sp8);
        if (hero_us.pos.z < hero_us.smoothed_ground_z) {
            approach_float_us((s32)&hero_us.smoothed_ground_z, hero_us.pos.z, 0.06666667f);
        }
        hero_detect_wall_us();
        }
        break;
    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x45:
    case 0x48:
    case 0x54:
    case 0x5F:
    case 0x69:
    case 0x6B:
    case 0x73:
    case 0x86:
    case 0xA2:
    case 0xA7:
    case 0xAC:
        {
        s32 end7;
        s32 t7;
        s32 st7;
        f32 keep7;
        f32 v7;
        f32 cap7;
        s32 n7;
        s32 i7;
        if ((hero_us.state == 0x1B) && (hero_us.pack_moves_locked == 0) && (hero_us.item_slots[3].item == 3)) {
            if (anim_frame_crossed(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((hero_us.strafe_flag_wade2 != 0) && (hero_us.strafe_flag_wade != 0)) {
            hero_us.speed_target = hero_us.speed;
        } else if (hero_us.state == 0x69) {
            hero_us.speed_target = hero_us.speed;
            if ((hero_us.landed_frames != 0) && (hero_us.speed > 0.10283334f)) {
                hero_us.speed_target = 0.10283334f;
            }
        } else {
            if (hero_us.landed_frames != 0) {
                hero_stick_move_vidcomic(0.10283334f, 0);
            }
            hero_stick_move_vidcomic(hero_us.jump_air_max, 0);
        }
        if (hero_us.state == 0x12) {
            if (hero_us.state_timer == 0x14) {
                hero_water_splash_us(3, 0x10, 1);
                if (D_L30_001E0790_004C05F8 != 0) {
                    water_grid_disturb(D_L30_001E0790_004C05F8, D_L30_001E0798_004C05F8, 0, hero_us.pos.x, hero_us.pos.y, 0.4f, 0.35f);
                }
            }
            v7 = hero_us.anim_frame;
            if ((v7 >= 4.0f) && (v7 <= 7.0f)) {
                hero_spawn_motion_particles_us(7, 0, 0);
            }
        }
        end7 = hero_us.jump_push_frames;
        t7 = hero_us.state_timer;
        if (t7 == end7) {
            *(vu0_q *)(&*(vu0_q *)&hero_us.takeoff_pos) = *(vu0_q *)(&*(vu0_q *)&hero_us.pos);
        }
        if ((hero_us.landed_frames != 0) || ((t7 < end7) && (st7 = hero_us.state, (st7 != 0xB)) && (st7 != 0x10) && (st7 != 0xC) && (st7 != 0x11) && (st7 != 0x1B) && (st7 != 0x48))) {
            if (hero_us.strafe_flag_wade2 != 0) {
                hero_ground_move_us();
                if ((hero_us.state == 0xA) && (hero_us.state_timer < 10) && (hero_us.forward_speed < 0.116666675f)) {
                    f32 push7 = 0.011666667f;
                    hero_us.intended_vel.x += fast_cos_us(hero_us.rot.z) * push7;
                    hero_us.intended_vel.y += fast_sin_us(hero_us.rot.z) * push7;
                    *(vu0_q *)&hero_us.level_velocity = *(vu0_q *)&hero_us.intended_vel;
                }
            } else {
            if (hero_us.body_kind != 5) {
                hero_turn_towards(0, 0.015f, 0.2f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
            }
            keep7 = hero_us.speed;
            if (hero_us.landed_frames >= 2) {
                hero_us.speed = keep7 * 0.4f;
            }
            if ((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(hero_us.lockon_strafe_heading);
            } else {
                hero_velocity_along(99999.0f);
            }
            hero_us.speed = keep7;
            if (hero_us.landed_frames != 1) {
                hero_approach_speed(hero_us.jump_air_accel, hero_us.jump_air_decel);
            }
            if (hero_us.landed_frames != 0) {
                if (hero_pad_us->hands_off_stick != 0) {
                    if (hero_us.on_no_walk_moby != 0) {
                        hero_us.speed = 0.0f;
                    }
                }
                if (hero_us.landed_frames != 0) {
                    hero_decay_residual(hero_us.jump_air_decel);
                }
            }
            hero_push_decay(0.5f, 0.033333335f);
            if (hero_us.state == 9) {
                s32 c9 = hero_us.state_timer;
                if (c9 < (hero_us.jump_push_frames + 4)) {
                    hero_offset_forward((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, (f32) c9 * 0.0044444446f);
                }
            }
            if (hero_us.state == 0xA) {
                s32 cA = hero_us.state_timer;
                if (cA < 0x22) {
                    hero_offset_forward((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, (f32) cA * 0.014722222f);
                }
            }
            if ((hero_us.state_timer < 10) && (hero_us.stick_mag > 0.2f)) {
                *(vu0_q *)(v0) = *(vu0_q *)(&*(vu0_q *)&hero_us.pos);
                hero_offset_up((s32)v0, (s32)v0, 0.5f);
                hero_offset_forward((s32)v10, (s32)v0, 0.95f);
                if (coll_line_us((s32)v0, (s32)v10, 4, (s32) *(void **)&hero_us.body_moby, 0) != 0) {
                    hero_us.jump_blocked_ahead = 1;
                }
            }
            }
        } else {
            hero_state_movement_vidcomic_us();
            if (hero_us.state == 0x12) {
                cap7 = vec_length_xy_us((s32)&hero_us.intended_vel);
                if (cap7 > 0.06166667f) {
                    cap7 = 0.06166667f;
                }
                set_vector_length_xy_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, cap7);
            }
        }
        {
        f32 a338 = hero_us.ground_z;
        f32 a460 = hero_us.smoothed_ground_z;
        if (a460 < a338) {
            f32 n460 = a460 + 0.10000001f;
            hero_us.smoothed_ground_z = n460;
            if (a338 < n460) {
                hero_us.smoothed_ground_z = a338;
            }
        }
        }
        {
        f32 a88 = hero_us.pos.z;
        if (a88 < hero_us.smoothed_ground_z) {
            hero_us.smoothed_ground_z = a88;
        }
        }
        if ((hero_us.jump_push_frames < hero_us.state_timer) && (hero_up_component((s32)&hero_us.intended_vel) < 0.001f) && ((hero_us.velocity_keys_active == 0) || (hero_us.state_timer > hero_us.velocity_keys_end_frame)) && ((hero_us.state != 0xE) || (hero_us.state_timer >= 0x12))) {
            f32 a428 = hero_us.jump_apex_gravity;
            hero_us.past_jump_apex = 1;
            if (a428 != 0.0f) {
                hero_us.air_gravity = a428;
            }
        }
        if (hero_us.body_kind == 0) {
            hero_body_twist_us();
        }
        if (hero_us.body_kind == 1) {
            hero_body_twist_clank_us();
        }
        st7 = hero_us.state;
        if ((st7 == 0x10) || (st7 == 0xD)) {
            if (camera_setting_us[0] != 2) {
                update_moby_transform_history((s32)(hero_us.unk_1B90), (hero_us.state_timer < 0xD) ? 0 : 2);
            }
        }
        if (hero_us.state == 0x86) {
            update_moby_transform_history((s32)(hero_us.unk_1B90), (hero_us.state_timer < 0xE) ? 0 : 2);
        }
        if ((hero_us.state == 0x10) && (hero_us.state_timer >= 9) && (hero_us.anim_frame < 28.0f)) {
            hero_point_local_us((s32)v0, 0.8f, 0.0f, 0.3f, 1);
            n7 = ball_damage_us((s32)v0, 0, 0.9f, (s32) *(void **)&hero_us.body_moby, 0);
            if (n7 != 0) {
                vec_scale_us((s32)v10, (s32)&hero_us.vel, 7.0f);
                for (i7 = 0; i7 < n7; i7++) {
                    if (moby_is_class_500_to_540_us(((s32 *)D_L30_001ED080_004C05F8)[i7]) != 0) {
                        damage_queue_add(((s32 *)D_L30_001ED080_004C05F8)[i7], (s32) hero_us.body_moby, 0x10000, (s32)&hero_us.pos, (s32)v10, 1.0f);
                    }
                }
            }
        }
        if ((hero_us.state == 0x38) && (hero_us.past_jump_apex == 0) && (hero_us.intended_vel.z > 0.025000002f)) {
            hero_burn_particles_us();
        }
        hero_jump_vertical_us();
        hero_detect_wall_us();
        }
        break;
    case 0x16:
    case 0xB1:
        {
        f32 sp16;
        f32 dec16;
        sp16 = hero_frame_length_xy((s32)&hero_us.intended_vel);
        dec16 = 0.0011111111f;
        if ((hero_us.air_frames == 0) && (hero_us.state_timer >= 11)) {
            dec16 = 0.0027777778f;
        }
        sp16 = sp16 - dec16;
        if (sp16 < 0.0f) {
            sp16 = 0.0f;
        }
        if (hero_us.walk_slow_flag != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, sp16);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.004f);
        }
        break;
    case 0x91:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            hero_us.intended_vel.z = -0.38333336f;
        }
        break;
    case 0x66:
        {
        f32 len66;
        f32 sc66;
        s32 n66;
        s32 i66;
        struct Moby *o66;
        vec_sub_ab((vu0_v4 *)v0, (vu0_v4 *)(hero_us.vidcomic_goal), (vu0_v4 *)&hero_us.pos);
        hero_us.move_angle = fast_atan2_us(v0[0], v0[1]);
        if (D_L30_001D673C_004C05F8 != 0) {
            len66 = vec_length_us((s32)v0);
        } else {
            len66 = vec_length_xy_us((s32)v0);
        }
        if (len66 > 0.3f) {
            if (D_L30_001D673C_004C05F8 != 0) {
                struct Hero *g66 = (struct Hero *)((s8 *)&hero_us);
                g66->stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&g66->move_dir.x) = *(vu0_q *)(&*(vu0_q *)&g66->pose_target_dir);
                g66->speed_target = len66;
                if (len66 < hero_state66_pull_params_vidcomic_us[2]) {
                    g66->speed_target = hero_state66_pull_params_vidcomic_us[1] * NTSC_FRAME_TIME;
                } else {
                    g66->speed_target = hero_state66_pull_params_vidcomic_us[5] * NTSC_FRAME_TIME;
                }
            } else {
                struct Hero *h66 = (struct Hero *)((s8 *)&hero_us);
                h66->stick_mag = 1.0f;
                h66->move_angle = fast_atan2_us(v0[0], v0[1]);
                h66->speed_target = len66;
                if (len66 < hero_state66_pull_params_vidcomic_us[2]) {
                    h66->speed_target = hero_state66_pull_params_vidcomic_us[1] * NTSC_FRAME_TIME;
                } else {
                    h66->speed_target = hero_state66_pull_params_vidcomic_us[5] * NTSC_FRAME_TIME;
                }
            }
            if (hero_us.body_kind == 1) {
                hero_us.speed_target = 0.015000001f;
            }
        } else {
            if (D_L30_001D673C_004C05F8 != 0) {
                hero_us.stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.pose_target_dir);
                hero_us.speed_target = 0.0f;
            } else {
                hero_us.stick_mag = 1.0f;
                hero_us.move_angle = hero_us.pose_target_yaw;
                hero_us.speed_target = 0.0f;
            }
        }
        sc66 = 1.0f;
        if (hero_us.body_kind == 3) {
            hero_turn_towards(0, 0.03f, 0.3f, (DEG_TO_RAD(470.0f) * NTSC_FRAME_TIME));
        } else if (hero_us.body_kind == 1) {
            hero_turn_towards(0, 0.03f, 0.3f, DEG_TO_RAD(7.5f));
        } else if (hero_us.body_kind == 0) {
            hero_turn_towards(0, 0.03f, 0.3f, DEG_TO_RAD(7.5f));
        }
        if (hero_us.body_kind == 0) {
            hero_body_twist_us();
        }
        hero_approach_speed(sc66 * 0.010277778f, 0.008333334f);
        if (D_L30_001D673C_004C05F8 != 0) {
            hero_velocity_set_direction((s32)&hero_us.move_dir);
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero_us.body_kind == 0) {
            hero_wall_slide_vidcomic_us(0);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        *(vu0_q *)v10 = *(vu0_q *)(&*(vu0_q *)&hero_us.pickup_point);
        n66 = ball_damage_us((s32)v10, 0, hero_us.radius + 0.2f, (s32) *(void **)&hero_us.body_moby, 0);
        for (i66 = 0; i66 < n66; i66++) {
            o66 = ((void **)D_L30_001ED080_004C05F8)[i66];
            if ((o66 != 0) && (o66->oclass == 0xCB)) {
                damage_queue_add((s32)o66, (s32) hero_us.body_moby, 0x10000, (s32)&hero_us.pickup_point, (s32)D_L30_001D66B0_004C05F8, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((vu0_v4 *)v0, (vu0_v4 *)(hero_us.vidcomic_goal), (vu0_v4 *)&hero_us.pos);
        if (vec3_dot_us((s32)v0, (s32)&hero_us.momentum) < 0.0f) {
            qzero((vu0_v4 *)&hero_us.momentum);
        }
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.0075000003f);
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0x68:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_us.speed = 0;
        hero_velocity_along(99999.0f);
        if (hero_us.body_kind == 0) {
            hero_wall_slide_vidcomic_us(0);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0x6A:
        qzero((vu0_v4 *)hero_intended_velocity_us);
        if (((struct Hero *)(hero_intended_velocity_us - 0xF0))->quicksand_height - ((struct Hero *)(hero_intended_velocity_us - 0xF0))->pos.z > (f32)((struct Hero *)(hero_intended_velocity_us - 0xF0))->sink_jump_count * 0.5f) {
            hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
            hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, 0.004166667f);
        } else {
            hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
            hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, NTSC_FRAME_TIME);
        }
        break;
    case 0x7D:
        qzero((vu0_v4 *)hero_intended_velocity_us);
        hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
        hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, NTSC_FRAME_TIME);
        break;
    case 0x7E:
        hero_sink_smoke_us();
        qzero((vu0_v4 *)hero_intended_velocity_us);
        hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
        hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, NTSC_FRAME_TIME);
        break;
    case 0x7F:
        qzero((vu0_v4 *)hero_intended_velocity_us);
        ((vu0_v4 *) hero_intended_velocity_us)->z = -0.0058333334f;
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0x4D:
        {
        struct HeroAttackRow *rec;
        s32 tgt;
        f32 d;
        s32 side;
        f32 speed_target;
        tgt = hero_us.melee_target;
        rec = &hero_attack_rows_vidcomic_us[hero_us.attack_record];
        hero_us.speed_target = 0.0f;
        speed_target = 0.075f;
        if (tgt != 0) {
            d = vec_distance_xy_us((s32)&hero_us.pos, tgt + 0x10);
            if (d > 1.1f) {
                speed_target = 0.125f;
            }
            if (d > 0.7f) {
                speed_target = 0.095f;
            }
        }
        if (rec->step == 0) {
            if (hero_us.anim_frame < 7.5f) {
                hero_us.speed_target = speed_target;
            }
        } else if (rec->step == 1) {
            if (hero_us.anim_frame < 7.5f) {
                hero_us.speed_target = speed_target;
            }
        }
        if ((hero_us.anim_changing == 0) && ((f32)rec->hit_from <= hero_us.anim_frame) && (hero_us.anim_frame <= (f32)rec->hit_to)) {
            side = 2;
            if (rec->step == 1) {
                side = 0;
            }
            moby_point_position_us((s32)*(void **)&hero_us.body_moby, side, (s32)v10);
            moby_point_position_us((s32)*(void **)&hero_us.body_moby, side | 1, (s32)v20);
            vec_add_ab((vu0_v4 *)v0, (vu0_v4 *)v10, (vu0_v4 *)v20);
            vec_scale_us((s32)v0, (s32)v0, 0.5f);
            ball_damage_pushed((s32)*(void **)&hero_us.body_moby, 0.25f, (s32)v0, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        approach_float_us((s32)&hero_us.anim_rate, 1.0f, 0.2f);
        if ((hero_us.heading_locked != 0) || (hero_us.melee_target != 0)) {
            hero_us.move_angle = hero_us.attack_target_yaw;
            hero_turn_towards(0, 0.05f, 0.2f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            hero_auto_aim(3.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (hero_us.heading_locked != 0) {
            if (hero_us.gravity_mode == 2) {
                hero_velocity_set_direction((s32)&hero_us.attack_dir);
            } else {
                hero_velocity_along(hero_us.attack_target_yaw);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero_us.air_frames != 0) {
            hero_us.intended_vel.z = hero_us.vel.z - 0.0069444445f;
            hero_slide_off_steep_surface_us();
        } else {
            hero_us.intended_vel.z = hero_us.intended_vel.z - 0.015000001f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move_vidcomic(0.033333335f, 0);
        hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.024000002f);
        break;
    case 0x4E:
        hero_us.move_angle = hero_us.downhill_yaw;
        hero_us.speed_target = 0.09166667f;
        hero_air_steer_us(0.0069444445f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.005f);
        break;
    case 0x4F:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0033333334f);
        break;
    case 0x41:
        hero_stick_move_vidcomic(0.055000003f, 0);
        if (hero_us.land_lockout == 0) {
            hero_state_movement_vidcomic_us();
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0033333334f);
        if (hero_us.intended_vel.z < -0.16666667f) {
            hero_us.intended_vel.z = -0.16666667f;
        }
        break;
    case 0x44:
        if (hero_us.intended_vel.z > 0.0f) {
            hero_rotate_about_centre(0.0f, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0.0f);
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0055555557f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 a40;
        f32 c40;
        f32 m40;
        f32 b40;
        hero_stick_move_vidcomic(0.055000003f, 0);
        c40 = DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME;
        a40 = 0.033f;
        if (hero_us.skid != 0) {
            c40 = DEG_TO_RAD(670.0f) * NTSC_FRAME_TIME;
            a40 = 0.037f;
        }
        hero_turn_towards(0, a40, 0.15f, c40);
        hero_approach_speed(0.010277778f, 0.008333334f);
        if (hero_us.speed_own_b < 0.011666667f) {
            hero_us.run_turning = 1;
            if ((fabs_asm(hero_us.turn_left) > DEG_TO_RAD(100.0f)) && (hero_us.stick_mag > 0.8f)) {
                hero_us.skid = 1;
            }
        }
        m40 = pad_stick_angle_back(0, 0);
        if (angle_between_us(m40, pad_stick_angle_back(2, 0)) > DEG_TO_RAD(150.0f)) {
            if ((fabs_asm(hero_us.turn_left) > DEG_TO_RAD(70.0f)) && (hero_us.stick_mag > 0.8f)) {
                hero_us.skid = 1;
                hero_us.run_turning = 1;
            }
        }
        if (fabs_asm(hero_us.turn_left) < DEG_TO_RAD(5.0f)) {
            hero_us.run_turning = 0;
        }
        if (hero_us.skid != 0) {
            if (fabs_asm(hero_us.turn_left) < DEG_TO_RAD(4.0f)) {
                hero_us.skid = 0;
            }
            if (hero_us.skid != 0) {
                b40 = 0.055000003f - fabs_asm(hero_us.turn_left) * 0.06666667f / 3.1415927f;
                if (b40 < 0.0f) {
                    b40 = 0.0f;
                }
                if (b40 < hero_us.speed_target) {
                    hero_us.speed_target = b40;
                }
            }
        }
        if (hero_us.run_turning != 0) {
            hero_velocity_along(hero_us.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        }
        break;
    case 0x42:
        {
        f32 var_f12_r4;
        var_f12_r4 = vec_length_xy_us((s32)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            var_f12_r4 *= 0.95f;
        } else {
            var_f12_r4 *= 0.8f;
        }
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, var_f12_r4);
        hero_us.intended_vel.z = 0;
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x30, 0.0061111115f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        hero_us.anim_rate = 1.3f;
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.02f, 0.2f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)&v40[8], (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.state == 0x49) {
            vec3_cross_us((s32)v40, (s32)&hero_us.down, (s32)&v40[8]);
        } else {
            vec3_cross_us((s32)v40, (s32)&v40[8], (s32)&hero_us.down);
        }
        vec_set_length_us((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((vu0_v4 *)&v40[4], (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v40);
        if (hero_detect_ledge_us((s32)&hero_us.pos, (s32)&hero_us.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)&v40[4], (s32)&hero_us.rot, (s32)v0) != 0) {
            vec_sub_ba((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.pos);
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_state49_sidestep_frame_speeds_vidcomic_us[(s32)hero_us.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x9D:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        vidcomic_melee_lunge_us();
        vidcomic_melee_hit();
        hero_edge_stop(2.0f, 0.0f, 1.4f);
        break;
    case 0x9A:
    case 0x9F:
    case 0xA0:
    case 0xA3:
    case 0xAE:
        if (angle_between_us(hero_us.rot.z, 0.0f) < DEG_TO_RAD(90.0f)) {
            hero_us.move_angle = 0.0f;
        } else {
            hero_us.move_angle = 3.1415927f;
        }
        hero_turn_towards(0, 0.057f, 0.27f, (DEG_TO_RAD(1370.0f) * NTSC_FRAME_TIME));
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0xAB:
        {
        f32 vAB;
        f32 sAB;
        s32 rAB;
        approach_float_us((s32)&hero_us.pos, ((HeroUnk1B30 *)hero_us.unk_1B30)->target, 0.18333334f);
        sAB = hero_us.stick_y;
        qzero((vu0_v4 *)&hero_us.intended_vel);
        vAB = vidcomic_climb_speed_us * NTSC_FRAME_TIME;
        rAB = 0;
        if (fabs_asm(sAB) > 0.3f) {
            if (sAB > 0.0f) {
                s32 *pAB;
                s32 iAB;
                hero_us.intended_vel.z = vAB;
                pAB = (s32 *)hero_us.unk_1B30;
                rAB = 1;
                iAB = (pAB[0] - 1) * 16;
                if (((HeroUpdateStateVidcomicIAB *)((u8 *)pAB + iAB))->unk_18 - 0.1f < hero_us.pos.z) {
                    hero_us.intended_vel.z = 0.0f;
                }
            } else {
                rAB = -1;
                hero_us.intended_vel.z = -vAB * 2.0f;
            }
        }
        if (rAB == 0) {
            u8 cAB = hero_us.body_moby->cur_seq;
            if ((cAB != 0x36) && (cAB != 0x3D)) {
                hero_anim_set(0x36, 0, 9.0f);
            }
            if (hero_us.anim_flags & 2) {
                if (hero_us.body_moby->cur_seq == 0x36) {
                    if (rand_int_us(0, 100) > 0x46) {
                        hero_anim_set(0x3D, 0, 11.0f);
                    }
                } else {
                    if (rand_int_us(0, 100) > 0x46) {
                        hero_anim_set(0x36, 0, 11.0f);
                    }
                }
            }
        } else if (rAB == 1) {
            if (hero_us.body_moby->cur_seq != 0x37) {
                hero_anim_set(0x37, 7, 5.0f);
            }
        } else if (rAB == -1) {
            if (hero_us.body_moby->cur_seq != 0x37) {
                hero_anim_set(0x39, 7, 5.0f);
            }
        }
        }
        break;
    case 0xAD:
        {
        s32 nAD;
        f32 lAD;
        f32 spAD;
        vidcomic_hero_overhead_point((s32)v0);
        spline_nearest(hero_us.zip_spline, (s32)v0, (s32)&hero_us.zip_found_point, (s32)&hero_us.zip_segment, (s32)&hero_us.zip_position, 999.0f, hero_us.zip_rail_flags, 8.0f, 2.5f);
        if (hero_us.zipline_end_frames != 0) {
            hero_us.zipline_end_frames++;
            *(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity;
            hero_us.intended_vel.z = hero_us.intended_vel.z - 0.0061111115f;
            break;
        }
        spline_advance(hero_us.zip_spline, (s32)v10, (s32)&hero_us.zip_segment, (s32)&hero_us.zip_position, hero_us.zipline_speed, hero_us.zip_rail_flags);
        nAD = step_index(hero_us.zip_spline, hero_us.zip_segment, 1, hero_us.zip_rail_flags);
        vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)((u8 *)hero_us.zip_spline + nAD * 16 + 0x10), (vu0_v4 *)v10);
        if (vec_length_us((s32)v20) < 0.001f) {
            if (hero_us.zip_segment == nAD) {
                hero_us.zipline_end_frames = 1;
                break;
            }
        } else {
            hero_us.zip_heading = fast_atan2_us(v20[0], v20[1]);
            hero_us.zip_slope = fast_atan2_us(vec_length_xy_us((s32)v20), v20[2]);
        }
        hero_us.move_angle = hero_us.zip_heading;
        hero_turn_towards(0, 0.037f, 0.2f, DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME);
        approach_float_us((s32)&hero_us.zipline_speed, 0.3f, 0.0025f);
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v10, (vu0_v4 *)&hero_us.zip_found_point);
        vec_sub_ba((vu0_v4 *)v20, (vu0_v4 *)&hero_us.zip_found_point, (vu0_v4 *)v0);
        spAD = -vec_length_us((s32)v20);
        game_spring((s32)&spAD, (s32)&hero_us.zip_hand_dist, 0.0f, 0.057f, 0.2f, 0.33333334f);
        lAD = vec_length_us((s32)v20);
        if (lAD < hero_us.zip_hand_dist) {
            hero_us.zip_hand_dist = lAD;
        }
        if (hero_us.zip_hand_dist < lAD) {
            vec_set_length_us((s32)v20, (s32)v20, hero_us.zip_hand_dist);
        }
        vec_add_ab((vu0_v4 *)&hero_us.pos, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v20);
        }
        break;
    case 0xA8:
    case 0xA9:
        hero_us.vidcomic_turn_timer = 2;
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        if (hero_us.gravity_mode != 2) {
            StepAngleTowardTarget((s32)&hero_us.rot.y, 0, 0.0f, DEG_TO_RAD(4.5f));
        }
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.ledge_hang, (vu0_v4 *)&hero_us.pos);
        vec_clamp_length_us((s32)&hero_us.intended_vel, 0.06666667f);
        approach_float_us((s32)&hero_us.ledge_smoothed_z, hero_us.pos.z, 0.050000004f);
        break;
    case 0x9C:
    case 0xA1:
        {
        f32 sp9C;
        f32 lim9C;
        hero_stick_move_vidcomic(0.15f, 0);
        if (hero_us.land_lockout == 0) {
            hero_stick_move_vidcomic(0.15f, 0);
            hero_air_steer_us(0.019444445f);
        }
        if (hero_us.unk_1B3E != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0030555557f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015833333f);
        }
        if ((hero_us.ground_clearance > 0.4f) || (hero_us.intended_vel.z > 0.0f)) {
            if ((hero_us.body_moby->cur_seq != 0x3A) || ((hero_us.anim_changing == 0) && (hero_us.anim_frame > 27.0f))) {
                if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
                    vidcomic_start_swing_us();
                }
            }
        }
        if (hero_us.body_moby->cur_seq != 0x3A) {
            if ((hero_wall_probe(2.5f, 2.0f, &sp9C) != 0) && (hero_wall_probe(0.5f, 2.0f, &sp9C) != 0) && (sp9C < 0.1f) && (hero_us.wall_hit != 0) && (hero_us.stick_mag > 0.8f)) {
                hero_us.unk_1B3E = 1;
            } else {
                hero_us.unk_1B3E = 0;
            }
            if (hero_us.unk_1B3E != 0) {
                if (hero_us.body_moby->cur_seq != 0x2A) {
                    hero_anim_set(0x2A, 0, 7.0f);
                }
            } else {
                if (hero_us.body_moby->cur_seq != 0x2D) {
                    hero_anim_set(0x2D, 0, 8.0f);
                }
            }
        }
        lim9C = -0.5f;
        if (hero_us.unk_1B3E != 0) {
            lim9C = -0.16666667f;
        }
        if (hero_us.intended_vel.z < lim9C) {
            hero_us.intended_vel.z = lim9C;
        }
        }
        break;
    case 0x9B:
        hero_stick_move_vidcomic(0.15f, 0);
        hero_turn_towards(0, 0.057f, 0.27f, (DEG_TO_RAD(1370.0f) * NTSC_FRAME_TIME));
        hero_approach_speed(0.027777778f, 0.027777778f);
        hero_velocity_along(hero_us.move_angle);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0xA6:
        {
        f32 rA6;
        hero_us.speed_target = 0.45000002f;
        hero_us.unk_1B20 = 0;
        hero_point_local_us((s32)v10, 2.7f, 0.0f, 0.5f, 1);
        hero_point_local_us((s32)v0, 2.7f, 0.0f, 2.2f, 1);
        if (coll_line_us((s32)v10, (s32)v0, 2, 0, 0) != 0) {
            hero_us.unk_1B20 = 1;
        }
        rA6 = 0.019444445f;
        if (hero_us.state_timer >= 6) {
            hero_point_local_us((s32)v0, 2.7f, 0.0f, 0.5f, 1);
            hero_point_local_us((s32)v10, 2.7f, 0.0f, -1.0f, 1);
            if (coll_line_us((s32)v0, (s32)v10, 2, 0, 0) == 0) {
                hero_us.speed_target = 0.0f;
                rA6 = 0.047222223f;
            }
        }
        if (hero_edge_stop(1.5f, 0.0f, 1.0f) != 0) {
            hero_us.unk_1B22 = 1;
        }
        if ((hero_us.state_timer >= 8) && (hero_us.wall_hit != 0) && (hero_us.speed_own_a < 0.008333334f)) {
            hero_us.unk_1B22 = 1;
        }
        if ((hero_us.unk_1B20 == 0) && (hero_us.state_timer >= 8)) {
            hero_us.speed_target = 0.0f;
        }
        hero_approach_speed(0.15833333f, rA6);
        hero_velocity_along(hero_us.rot.z);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        }
        break;
    case 0x9E:
        {
        f32 s9E;
        f32 d9E;
        s9E = hero_frame_length_xy((s32)&hero_us.intended_vel);
        d9E = 0.0013888889f;
        if ((hero_us.air_frames == 0) && (hero_us.state_timer >= 11)) {
            d9E = 0.0027777778f;
        }
        s9E -= d9E;
        if (s9E < 0.0f) {
            s9E = 0.0f;
        }
        hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, s9E);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.011111111f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_us.intended_vel.z = -0.008333334f;
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.004916667f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667f);
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        break;
    case 0x57:
    case 0x7B:
        hero_us.move_angle = hero_us.downhill_yaw;
        hero_us.speed_target = 0.09166667f;
        hero_air_steer_us(0.0069444445f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.005f);
        break;
    case 0x58:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        break;
    case 0x53:
        hero_stick_move_vidcomic(0.083333336f, 0);
        if (hero_us.land_lockout == 0) {
            hero_state_movement_vidcomic_us();
        }
        if (hero_us.stuck_frames >= 0x15) {
            ball_damage_pushed((s32)*(void **)&hero_us.body_moby, 1.0f, (s32)&hero_us.pos, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0058333334f);
        if (hero_us.intended_vel.z < -0.25f) {
            hero_us.intended_vel.z = -0.25f;
        }
        break;
    case 0x52:
        {
        f32 angle;
        f32 var_f20_r3;
        f32 var_f2_r3;
        angle = angle_between_us(hero_us.rot.z, hero_us.move_angle);
        hero_stick_move_vidcomic(0.083333336f, 0);
        if (hero_us.speed_target < 0.045833334f) {
            hero_us.speed_target = 0.045833334f;
        }
        var_f20_r3 = 1.0f;
        var_f20_r3 -= angle * 0.3f;
        var_f2_r3 = hero_us.stick_mag + 0.35f;
        if (var_f20_r3 < 0.0f) {
            var_f20_r3 = 0.0f;
        }
        hero_turn_towards(0, var_f2_r3 * 0.035f, 0.1f, var_f2_r3 * (DEG_TO_RAD(470.0f) * NTSC_FRAME_TIME));
        hero_approach_speed(var_f20_r3 * 0.010277778f, 0.008333334f);
        if ((hero_us.run_turning != 0) && (hero_us.gravity_boots_on == 0)) {
            hero_velocity_along(hero_us.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.0069444445f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.015000001f);
        }
        }
        break;
    case 0x55:
        {
        f32 var_f12_r3;
        var_f12_r3 = vec_length_xy_us((s32)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            var_f12_r3 *= 0.99f;
        } else {
            var_f12_r3 *= 0.92f;
        }
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, var_f12_r3);
        hero_us.intended_vel.z = 0;
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x30, 0.0061111115f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.004f);
        }
        }
        break;
    case 0x37:
        if (hero_us.body_moby->cur_seq == 0x3F) {
            hero_turn_towards(0, 0.137f, 0.25f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
        } else {
            hero_turn_towards(0, 1.0f, 0.1f, DEG_TO_RAD(1400.0f) * NTSC_FRAME_TIME);
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        break;
    }
    if (substate != hero_us.substate) {
        hero_us.substate_frames = 0;
    }
    if (sp118 != (temp_fp->unk_43)) {
        hero_us.anim_frames_played = 0;
    }
}


/* localdecomp:end func_L30_004C05F8 */
