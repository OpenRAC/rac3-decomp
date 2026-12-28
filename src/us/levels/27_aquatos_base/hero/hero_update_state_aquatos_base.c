#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
#include "structs/aquatos_base_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/hero_types.h"
#include "structs/globals_hero.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L27_004C6E30 */
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_l08_state_movement_us(void);
extern struct Pad *hero_pad_us;
extern u8 sound_slots_base_us[];
extern struct Hero hero_us;
extern struct UsageRecords usage_records_us[];
extern u8 usage_record_95_count[];
extern u32 play_time_ticks_us;
extern s32 level_current_us;
extern u8 gravity_boots_owned_us[];
extern u8 camera_setting_us[];
extern u8 wrench_pickup_long_range_us[];
extern s32 D_L27_001D673C_004C6E30;
extern s32 D_L27_001DE8C0_004C6E30;
extern s32 D_L27_001DFD90_004C6E30;
extern s32 D_L27_001DFD98_004C6E30;
extern struct CameraTransform D_L27_001E1680_004C6E30[];
extern u8 D_L27_001E1698[];
extern u8 D_L27_001EC440[];
extern struct HeroJointSpring D_L27_002F6C80[];
extern Rec2C D_L27_002F8A10[];
extern u8 D_L27_002F8D30[];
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
extern f32 func_L01_00445208_004C6E30(s32, s32, s32, f32, f32, f32);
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
extern void hero_change_state_aquatos_base_us(s32, s32);
extern void whip_throw_us(void);
extern void wrench_throw_us(void);

extern void hero_strafe_walk(void);
extern s32 anim_frame_crossed(f32);
extern void hero_stick_move(f32, s32);
extern void hero_stick_move_tilt_scaled_us(void);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_walk_turn_us(void);
extern void hero_approach_speed(f32, f32);
extern void hero_velocity_along(f32);
extern void hero_velocity_set_direction(s32);
extern void hero_slide_off_steep_surface_us(void);
extern void hero_push_decay(f32, f32);
extern f32 hero_forward_dot(s32);
extern void hero_velocity_steer_us(f32);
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
extern void hero_point_local_us(s32, s32, f32, f32, f32);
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
extern f32 D_L27_002F2340[];
extern f32 D_L27_001DBDC4[] __attribute__((section(".sdata")));
extern s32 zero_vector_phoenix_attack_us[2];
extern f32 vec3_dot_us(s32, s32);

extern f32 D_L27_001DA580[];
extern s32 hero_idle_anim(s32);
extern void hero_wall_slide_us(s32);

#include "vu0.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x43];
    /* 0x43 */ u8 unk_43;
} HeroUpdateStateAquatosBaseData;

/*
 * This level's copy of the per-state update of the hero: moves and animates the hero for the
 * current state.
 */
void hero_update_state_aquatos_base_us(void) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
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
    HeroUpdateStateAquatosBaseData* temp_fp;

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
        hero_push_decay(0.5f, 0.03333333507f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        state = hero_us.state;
        if ((state == 1) || (state == 0x1D)) {
            if (hero_us.look_cam_ready != 0) {
                (*(vu0_q*)v0) = 0;
                v0[0] = 1.0f;
                vec_rotate_by_matrix_us((s32) (((void*)((s8 *)&hero_us)) + 0x190), (s32)((vu0_q*)v0), (s32)&D_L27_001E1698[0x368]);
                hero_us.move_angle = ((struct Hero *)D_L27_001E1698)->facing_dir.x;
                hero_turn_towards(0, 1.0f, 0.0f, (DEG_TO_RAD(10000.0f) * NTSC_FRAME_TIME));
                if ((hero_us.hold_type != 0) && (hero_us.state_timer == 120)) {
                    if (usage_records_us[18].count < 0xFFFF) {
                        usage_records_us[18].count++;
                    }
                    lim = play_time_ticks_us;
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
                    hero_turn_towards(0, 0.002000000095f, 0.0700000003f, DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME);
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
                decel = var_f12 * 0.007500000298f;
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
            } else {
                decel = (temp_v1_3 == 4) ? 0.007500000298f : 0.004916667007f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((vu0_v4 *)&hero_us.intended_vel);
            hero_decay_residual(decel);
            if ((hero_us.walk_slow_flag != 0) && (gravity_boots_owned_us[0] != 0)) {
                var_a0_2 = (s32)&hero_us.intended_vel;
                if (hero_us.ground_clearance > 0.2f) {
                    hero_lower_along_up(var_a0_2, var_a0_2 + 0x30, 0.006111111492f);
                } else {
                    hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
                    if (hero_us.ground_moby != 0) {
                        *(vu0_q *)(&*(vu0_q *)&hero_us.pos) = *(vu0_q *)(&*(vu0_q *)&hero_us.ground_point);
                        hero_us.ground_clearance = 0.0f;
                        hero_us.air_frames = 0;
                    }
                }
            } else {
                hero_wall_slide_us(0);
                if (hero_us.air_frames == 0) {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero_us)) + 0xF0, (s32) ((void*)((s8 *)&hero_us)) + 0xF0, 0.0150000006f);
                } else {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero_us)) + 0xF0, (s32) ((void*)((s8 *)&hero_us)) + 0x130, 0.006944444496f);
                    hero_slide_off_steep_surface_us();
                }
            }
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
                if (D_L27_001DFD90_004C6E30 != 0) {
                    water_grid_disturb(D_L27_001DFD90_004C6E30, D_L27_001DFD98_004C6E30, 0, hero_us.pos.x, hero_us.pos.y, 0.4f, -0.3f);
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
        f32 minimum;
        rate = 0.0f;
        turn = DEG_TO_RAD(40.0f) * NTSC_FRAME_TIME;
        m = hero_pad_us->analog[10] < hero_pad_us->analog[11] ? hero_pad_us->analog[11] : hero_pad_us->analog[10];
        turn += m * (30.0f * 0.0174532924f * NTSC_FRAME_TIME);
        minimum = 0.2f;
        if (((*(long *)&hero_pad_us->held & 0xC0) == 0x80) || (hero_us.substate == 1)) {
            rate = hero_pad_us->analog[11] * 1.5f;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            if (rate < minimum) {
                rate = minimum;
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
            if (rate < minimum) {
                rate = minimum;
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
                lim = play_time_ticks_us;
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
            if ((D_L27_001DE8C0_004C6E30 - hero_us.last_cross_press_frame) < 0x46) {
                hero_us.swim_cross_tap_count++;
            }
            hero_us.last_cross_press_frame = D_L27_001DE8C0_004C6E30;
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
        angle_spring((s32) (&hero_us.rot.y), rate, (s32) (&hero_us.swim_pitch_rate), 0.015f, 0.200000003f, turn, 0);
        dh = angle_sub_us(hero_us.rot.y, h94);
        hero_stick_move(1.0f, 0);
        hero_turn_towards(0, 0.007000000216f, 0.07999999821f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        hero_us.swim_saved_yaw_rate = hero_us.yaw_rate;
        timer_tick_us((s32) (&hero_us.swim_min_timer));
        if (hero_us.substate == 1) {
            hero_us.speed_target = 0.1000000089f;
        } else if (hero_us.state == 0x34) {
            if (hero_pad_us->held & 0xA) {
                hero_us.speed_target = 0.1166666746f;
            } else {
                hero_us.speed_target = 0.04666667059f;
            }
        } else {
            hero_us.speed_target = 0.05000000447f;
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
            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) (((void *)hero_us.body_moby) + 0xC0));
            vec_add_ba((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
            vec_set_length_us((s32)v20, (s32)v20, 0.02500000224f);
            vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)v20);
            v10[2] += 0.03333333507f;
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
                            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) (((void *)hero_us.body_moby) + 0xC0));
                            vec_add_ab((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
                            v0[0] += rand_range_us(0.0f, 0.03f);
                            v0[1] += rand_range_us(0.0f, 0.03f);
                            v0[2] += rand_range_us(0.0f, 0.03f);
                            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
                            vec_add_dir_from_angles((s32)v10, (s32)v10, -0.01250000112f, hero_us.rot.z, hero_us.rot.y);
                            hero_us.pack_particle_timer = (0.1166666746f - hero_us.speed) / 0.1166666746f * 5.0f;
                            particle_spawn_bubble_us((s32)v0, (s32)v10, rand_range_us(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (hero_us.state == 0x34) {
            hero_approach_speed(0.003611111082f, 0.002222222276f);
        } else {
            hero_approach_speed(0.001944444492f, 0.001111111138f);
        }
        yaw = angle_add_us(-hero_us.rot.y, 0.0f);
        st32 = hero_us.state;
        if (st32 == 0x34) {
            dir_from_angles_us((s32)&hero_us.intended_vel, hero_us.speed, hero_us.rot.z, yaw);
        } else if (st32 == 0x32) {
            sp = hero_us.speed * anim_table_over_step((s32)D_L27_002F8D30, 0x1E) * 5.0f;
            if ((hero_us.prev_state == 0x34) && (hero_us.state_timer < 0xF) && (sp < 0.07500000298f)) {
                sp = 0.07500000298f;
            }
            dir_from_angles_us((s32)&hero_us.intended_vel, sp, hero_us.rot.z, yaw);
        } else if (st32 == 0x33) {
            length = vec_length_us((s32) (&hero_us.momentum));
            if (hero_us.prev_state == 0x34) {
                approach_float_us((s32) &length, 0.0f, 0.002222222276f);
            } else {
                approach_float_us((s32) &length, 0.0f, 0.001111111138f);
            }
            vec_set_length_us((s32)&hero_us.momentum, (s32)&hero_us.momentum, length);
            *(vu0_q *)(&*(vu0_q *)&hero_us.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero_us.momentum);
        }
        hero_wall_slide_us(0);
        roll = hero_us.swim_saved_yaw_rate * fast_cos_us(yaw) * -7.0f;
        angle_spring((s32) (&hero_us.rot), roll, (s32) (&hero_us.swim_bank_rate), 0.007f, 0.17f, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 pit = dh * 47.0f;
        f32 yw;
        f32 rl;
        D_L27_002F6C80[1].targets.y = pit;
        D_L27_002F6C80[1].targets.z = roll * 1.5f;
        D_L27_002F6C80[1].targets.x = roll * 1.4f;
        if (pit > DEG_TO_RAD(50.0f)) {
            D_L27_002F6C80[1].targets.y = DEG_TO_RAD(50.0f);
        } else if (pit < -DEG_TO_RAD(50.0f)) {
            D_L27_002F6C80[1].targets.y = -DEG_TO_RAD(50.0f);
        }
        yw = dh * 40.0f;
        rl = roll * 1.1f;
        D_L27_002F6C80[4].gain = 0.03f;
        D_L27_002F6C80[4].damping = 0.22f;
        D_L27_002F6C80[4].targets.y = yw;
        D_L27_002F6C80[4].targets.z = rl;
        D_L27_002F6C80[5].gain = 0.03f;
        *(f32 *)&D_L27_002F6C80[5].damping = 0.22f;
        D_L27_002F6C80[5].targets.y = yw;
        D_L27_002F6C80[5].targets.z = rl;
        }
        }
        break;
    case 0x78:
        {
        s32 t78;
        t78 = 0xA - (hero_us.state_timer / 3);
        hero_spawn_motion_particles_us((t78 >= 9) ? 8 : t78, 0, 0);
        hero_us.intended_vel.z = 0.0f;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.9200000167f);
        hero_wall_slide_us(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        hero_us.intended_vel.z = 0.0f;
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.9200000167f);
        hero_wall_slide_us(0);
        hero_surface_float_us();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 sp6C;
        s32 t6C;
        sp6C = vec_length_us((s32)&hero_us.momentum);
        approach_float_us((s32)&sp6C, 0.0f, 0.001111111138f);
        vec_set_length_us((s32)&hero_us.momentum, (s32)&hero_us.momentum, sp6C);
        *(vu0_q *)(&*(vu0_q *)&hero_us.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero_us.momentum);
        if (timer_tick_us((s32)&hero_us.puff_timer) == 2) {
            moby_point_position_us((s32) hero_us.body_moby, 4, (s32)v0);
            (*(vu0_q*)v20) = 0;
            v20[0] = 0.4f;
            vec_rotate_by_matrix_us((s32)v20, (s32)v20, (s32) (((void *)hero_us.body_moby) + 0xC0));
            vec_add_ba((vu0_v4 *)v0, (vu0_v4 *)v0, (vu0_v4 *)v20);
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.vel);
            vec_set_length_us((s32)v20, (s32)v20, 0.02500000224f);
            vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)v20);
            v10[2] += 0.03333333507f;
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
        approach_float_us((s32)&hero_us.swim_bob_rate, -0.02500000224f, 0.0004166666768f);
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
        if (hero_us.speed_own_b > 0.02500000224f) {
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
        hero_stick_move(0.05000000447f, 0);
        if ((hero_pad_us->hands_off_stick == 0) && (hero_us.speed_target < 0.02500000224f)) {
            hero_us.speed_target = 0.02500000224f;
        }
        hero_turn_towards(0, 0.007000000216f, 0.07999999821f, DEG_TO_RAD(300.0f) * NTSC_FRAME_TIME);
        timer_tick_us((s32)&hero_us.surface_still_timer);
        if (hero_us.state == 0x35) {
            if ((hero_pad_us->hands_off_stick != 0) && (hero_us.surface_still_timer != 0)) {
                hero_us.speed_target = 0.05000000447f;
            }
            if (fabs_asm(hero_us.turn_left) > DEG_TO_RAD(45.0f)) {
                hero_us.speed_target = 0.0f;
            }
            hero_approach_speed(0.001111111138f, 0.001388888923f);
            sp35 = hero_us.speed * anim_table_over_step((s32)D_L27_002F8D30, 0x1E) * 5.5f;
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
        hero_decay_residual(0.001166666625f);
        hero_wall_slide_us(0);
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
            hero_push_decay(0.5f, 0.03333333507f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_approach_speed(0.004916667007f, 0.004916667007f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667007f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x20, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        if ((anim != -1) && (hero_us.body_moby->prev_seq != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((hero_us.body_moby->anim_flags & 2) && (hero_us.body_moby->prev_seq == 0x31)) {
            hero_anim_set(hero_idle_anim(0), 0, 5.0f);
        }
        }
        break;
    case 0x14:
        {
        s32 hit;
        s32 lim14;
        s32 t14;
        f32 height;
        f32 d14;
        f32 rise;
        f32 vy;
        f32 cap;
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) D_L27_002F8A10[hero_us.attack_record].w[0x18/4])) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        hit = 0;
        hero_us.speed_target = 0.0f;
        if ((hero_us.on_material_3 != 0) || (hero_us.on_material_1 != 0) || (hero_us.on_material_11 != 0) || (hero_us.ground_clearance > 4.0f)) {
            hit = 1;
        }
        if (hero_us.melee_target != 0) {
            vec_sub_ab((vu0_v4 *)v0, (vu0_v4 *)(hero_us.melee_target + 0x10), (vu0_v4 *)&hero_us.pos);
            d14 = hero_frame_length_xy((s32)v0);
            if (((d14 > 2.0f) && (d14 < 5.0f)) || (hit != 0)) {
                hero_us.speed_target = 0.07500000298f;
            }
            hero_approach_speed(0.006944444496f, 0.006944444496f);
            vec_set_length_us((s32)v10, (s32)((s8 *)&hero_us), hero_us.speed);
            hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0f);
            vec_add_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v10);
        } else {
            if ((hit != 0) && (hero_us.state_timer < 0x46)) {
                hero_us.speed_target = 0.07500000298f;
            }
            hero_approach_speed(0.004166666884f, 0.004166666884f);
            hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.speed);
        }
        if ((hero_us.heading_locked != 0) || (hero_us.melee_target != 0)) {
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else if (hero_us.anim_frame < 25.0f) {
            hero_auto_aim(8.0f, DEG_TO_RAD(60.0f), DEG_TO_RAD(60.0f));
        }
        rise = 0.1283333302f;
        if (hero_us.ground_clearance > 2.25f) {
            rise = 0.06416666508f;
        } else if (hero_us.ground_clearance > 1.8f) {
            rise = 0.08983332664f;
        }
        if ((hero_us.anim_changing == 0) && (hero_us.anim_frame > 23.5f) && (hero_us.vel.z < 0.0f) && (hero_us.air_frames != 0)) {
            *(vu0_q *)(v0) = *(vu0_q *)(&*(vu0_q *)&hero_us.pos);
            hero_raise_along_up((s32)v0, (s32)v0, -0.5f);
            vec_set_length_us((s32)v10, (s32)((s8 *)&hero_us), 2.0f);
            damage_info_fill((s32)v30, (s32)*(void **)&hero_us.body_moby, 0x10000, 2.0f, (s32)v10);
            v30[3] = 5627.925f;
            (((struct HeroUpdateStateAquatosBaseRecord *)v40)->unk_09) = 1;
            (((struct HeroUpdateStateAquatosBaseRecord *)v40)->unk_0A) = 0x47;
            (((struct HeroUpdateStateAquatosBaseRecord *)v40)->unk_08) = 0;
            ball_damage_us((s32)v0, 0x10, 0.4f, (s32)*(void **)&hero_us.body_moby, (s32)v30);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            hero_us.rumble_timer = 0x32;
            if (wrench_pickup_long_range_us[0] != 0) {
                D_L27_001E1680_004C6E30->timer_2C = 0;
                D_L27_001E1680_004C6E30->unk_48 = 0x1E;
                hero_us.unk_224 = 0x23;
                D_L27_001E1680_004C6E30->unk_40 = 0.1f;
            }
        }
        lim14 = 0xE;
        t14 = hero_us.state_timer;
        if (t14 < 9) {
            vy = hero_up_component((s32)&hero_us.intended_vel);
            height = vy;
            approach_float_us((s32)&height, rise, 0.04166666791f);
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, height);
        } else if (t14 > lim14) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.03611111268f);
            if (hero_up_component((s32)&hero_us.intended_vel) < 0.0f) {
                hero_us.unk_BE0 = 1.0f;
            }
            cap = -0.6166666746f;
            if (D_L27_001D673C_004C6E30 != 0) {
                cap = -1.166666746f;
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
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) D_L27_002F8A10[hero_us.attack_record].w[0x18/4])) {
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
                    hero_turn_towards(1, 0.05700000003f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
                } else {
                    hero_turn_towards(0, 0.05700000003f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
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
        if ((hero_us.anim_changing == 0) && (hero_us.body_moby->cur_seq == 0x1A) && (anim_frame_crossed(33.0f) != 0) && (hero_us.state == 0x15)) {
            lane = hero_us.item_slots[0].item;
            if ((lane == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw_us();
            } else if ((lane == 0x7F) && (hero_us.item_slots[0].item == lane) && (ammo_get(-1) == 0)) {
                hero_change_state_aquatos_base_us(0, 1);
            } else {
                wrench_throw_us();
            }
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
        hero_velocity_along(99999.0f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        }
        break;
    case 0x13:
        {
        Rec2C *rec13;
        s32 tgt13;
        f32 d13;
        f32 lo13;
        f32 off13;
        f32 hi13;
        f32 r13;
        f32 dy13;
        f32 e13;
        s32 go13;
        if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < (f32) D_L27_002F8A10[hero_us.attack_record].w[0x20/4])) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        tgt13 = hero_us.melee_target;
        hero_us.speed_target = 0.0f;
        rec13 = &D_L27_002F8A10[hero_us.attack_record];
        if ((tgt13 != 0) && (hero_us.state_timer < 4)) {
            d13 = vec_distance_xy_us(tgt13 + 0x10, (s32)&hero_us.pos);
            if (D_L27_001D673C_004C6E30 != 0) {
                d13 = vec_distance_us(hero_us.melee_target + 0x10, (s32)&hero_us.pos);
            }
            d13 = d13 - 0.5f;
            if (d13 < 0.0f) {
                d13 = 0.0f;
            }
            if (rec13->w[1] == 0) {
                off13 = 0.75f;
                lo13 = 0.8f;
                hi13 = 4.0f;
            } else if (rec13->w[1] == 1) {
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
        switch (rec13->w[1]) {
        case 0:
            if (hero_us.anim_frame < 18.0f) {
                hero_us.speed_target = hero_us.attack_speed_scale * 0.0733333379f;
            }
            break;
        case 1:
            if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < 9.0f)) {
                if (hero_us.anim_frame > 8.0f) {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.05000000447f;
                } else if (hero_us.anim_frame > 7.0f) {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.07500000298f;
                } else {
                    hero_us.speed_target = hero_us.attack_speed_scale * 0.09499999881f;
                }
            }
            break;
        case 2:
            if ((hero_us.anim_changing != 0) || (hero_us.anim_frame < 12.0f)) {
                hero_us.speed_target = hero_us.attack_speed_scale * 0.06166667119f;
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
            if ((rec13->w[1] == 1) && (dy13 > 0.0f)) {
                hero_us.anim_rate = 1.0f / (r13 + 1.0f);
            }
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            go13 = 1;
            if ((rec13->w[1] == 1) && (hero_us.anim_changing == 0) && (hero_us.anim_frame > 7.0f)) {
                go13 = 0;
            }
            if (go13 != 0) {
                hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
            }
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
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
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        approach_float_us((s32)&hero_us.speed, 0.0f, 0.006666666828f);
        if (D_L27_001D673C_004C6E30 != 0) {
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)(hero_us.unk_BB0), hero_us.speed);
            if (hero_us.ground_clearance > 0.0f) {
                hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            } else {
                hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0f);
            }
            vec_scale_us((s32)&hero_us.move_dir, (s32)&hero_us.move_dir + 0xA20, -1.0f);
        } else {
            hero_us.intended_vel.x = fast_cos_us(hero_us.pushback_yaw) * hero_us.speed;
            hero_us.intended_vel.y = fast_sin_us(hero_us.pushback_yaw) * hero_us.speed;
            if (hero_us.ground_clearance > 0.0f) {
                hero_us.intended_vel.z = hero_us.resolved_velocity.z - 0.006944444496f;
            } else {
                hero_us.intended_vel.z = 0.0f;
            }
            hero_us.move_angle = angle_add_us(hero_us.pushback_yaw, 3.1415927f);
        }
        hero_turn_towards(0, 0.05000000075f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        break;
    case 0x22:
        hero_us.speed_target = 0.0f;
        if (hero_us.heading_locked != 0) {
            hero_us.move_angle = hero_us.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero_us.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero_us.attack_dir);
            hero_turn_towards(0, 0.03999999911f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            hero_auto_aim(11.0f, DEG_TO_RAD(50.0f), -1.0f);
        }
        hero_approach_speed(0.008333333768f, 0.009722222574f);
        hero_velocity_along(99999.0f);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.0150000006f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        break;
    case 0x2:
    case 0x75:
        {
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
        if (!((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (hero_us.speed_own_b < 0.02833333611f) {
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
            hero_stick_move_tilt_scaled_us();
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
            if (f1a < 0.01166666672f) {
                hero_us.speed_target = 0.01166666672f;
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
                hero_turn_towards(0, 0.03700000048f, 0.1299999952f, DEG_TO_RAD(700.0f) * NTSC_FRAME_TIME);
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
            lim2 = 0.1028333381f - fabs_asm(hero_us.turn_left) * 0.09166666865f / 3.1415927f;
            if (lim2 < 0.0f) {
                lim2 = 0.0f;
            }
            if (lim2 < hero_us.speed_target) {
                hero_us.speed_target = lim2;
            }
        }
        spd = scale * 0.01027777791f;
        k13 = 0.008333333768f;
        if (hero_us.skid != 0) {
            lim2b = DEG_TO_RAD(150.0f) - hero_us.turn_left;
            if (lim2b > 1.0f) {
                lim2b = 1.0f;
            }
            if (lim2b < 0.2f) {
                lim2b = 0.2f;
            }
            k13 = 0.00472222222f;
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
        hero_wall_slide_us(0);
        if (hero_us.unk_214 != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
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
        hero_stick_move(1.0f, 0);
        hero_us.speed_target = 0.1916666776f;
        hero_stick_ease((s32)v0, (s32) (hero_us.unk_970), 0.1700000018f);
        tilt = hero_us.stick_mag * (DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME) * v0[0];
        if ((D_L27_001D673C_004C6E30 == 0) && (hero_us.state_timer < 0x3C)) {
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
        hero_approach_speed(0.02777777798f, 0.004166666884f);
        hero_velocity_along(99999.0f);
        if (D_L27_001D673C_004C6E30 != 0) {
            *(vu0_q *)(v10) = *(vu0_q *)(&*(vu0_q *)&hero_us.ground_point);
            hero_raise_along_up((s32)v10, (s32)v10, 0.17f);
            func_L01_00445208_004C6E30((s32) (&hero_us.pos), (s32)v10, (s32) (hero_us.unk_980), 0.03999999911f, 0.3000000119f, 0.125f);
        } else {
            game_spring((s32) (&hero_us.pos.z), (s32) (hero_us.unk_980), hero_us.ground_z + 0.17f, 0.03999999911f, 0.3000000119f, 0.125f);
        }
        vec_scale_us((s32)v10, (s32)&hero_us.vel, 3.0f);
        vec_add_ab((vu0_v4 *)v10, (vu0_v4 *)v10, (vu0_v4 *)&hero_us.pickup_point);
        cnt80 = ball_damage_us((s32)v10, 0, 0.57f, (s32) hero_us.body_moby, 0);
        if (cnt80 != 0) {
            vec_scale_us((s32)v20, (s32)&hero_us.vel, 7.0f);
            for (i80 = 0; i80 < cnt80; i80++) {
                if (moby_is_class_500_to_540_us(((s32 *)D_L27_001EC440)[i80]) != 0) {
                    damage_queue_add(((s32 *)D_L27_001EC440)[i80], (s32) hero_us.body_moby, 0x10000, (s32) (&hero_us.pos), (s32)v20, 1.0f);
                }
            }
        }
        hero_root_spring_set_gains(0.01700000092f, 0.3000000119f);
        hero_chest_spring_set_gains(0.02500000037f, 0.3000000119f);
        hero_neck_spring_set_gains(0.02999999933f, 0.2700000107f);
        cl80 = tilt * 27.0f;
        if (cl80 > 1.7f) {
            cl80 = 1.7f;
        } else if (cl80 < -1.7f) {
            cl80 = -1.7f;
        }
        D_L27_002F6C80[0].targets.x = -cl80;
        D_L27_002F6C80[3].targets.z = cl80 * 0.5f;
        D_L27_002F6C80[2].targets.z = cl80 * 0.5f;
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.03999999911f, 0.200000003f, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
        if (hero_us.gravity_mode != 2) {
            StepAngleTowardTarget((s32)&hero_us.rot.y, 0, 0.0f, DEG_TO_RAD(4.5f));
        }
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.ledge_hang, (vu0_v4 *)&hero_us.pos);
        vec_clamp_length_us((s32)&hero_us.intended_vel, 0.06666667014f);
        approach_float_us((s32)&hero_us.ledge_smoothed_z, hero_us.pos.z, 0.05000000447f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)&hero_us.ledge_hang, (vu0_v4 *)&hero_us.pos);
        vec_clamp_length_us((s32)&hero_us.intended_vel, 0.02833333611f);
        approach_float_us((s32)&hero_us.ledge_smoothed_z, hero_us.pos.z, 0.05000000447f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)v60, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.state == 0x19) {
            vec3_cross_us((s32)v40, (s32)&hero_us.down, (s32)v60);
        } else {
            vec3_cross_us((s32)v40, (s32)v60, (s32)&hero_us.down);
        }
        vec_set_length_us((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((vu0_v4 *)v50, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v40);
        if (hero_detect_ledge_us((s32)&hero_us.pos, (s32)&hero_us.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)v50, (s32)&hero_us.rot, (s32)v0) != 0) {
            vec_sub_ba((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.pos);
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, D_L27_001DA580[(s32)hero_us.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        hero_stick_move_tilt_scaled_us();
        if (hero_us.land_lockout == 0) {
            hero_l08_state_movement_us();
        }
        hero_body_twist_us();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.fall_gravity);
        if (hero_up_component((s32)&hero_us.intended_vel) < -0.8333333731f) {
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -0.8333333731f);
        }
        break;
    case 0x79:
        hero_us.no_firing = 1;
        approach_float_us((s32)&hero_us.fatal_fall_roll_rate, hero_us.fatal_fall_roll_target, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
        approach_float_us((s32)&hero_us.fatal_fall_pitch_rate, hero_us.fatal_fall_pitch_target, (DEG_TO_RAD(500.0f) * NTSC_FRAME_TIME_SQUARED));
        hero_rotate_about_centre(hero_us.fatal_fall_roll_rate, hero_us.fatal_fall_pitch_rate, 0.0f);
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, vec_length_xy_us((s32)&hero_us.intended_vel) * 0.8999999762f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, hero_us.fall_gravity);
        if (hero_up_component((s32)&hero_us.intended_vel) < -0.8333333731f) {
            hero_set_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -0.8333333731f);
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
        g8 = 0.05000000447f;
        if (hero_us.item_slots[3].item == 3) {
            g8 = 0.08333333582f;
        }
        h8 = hero_us.sink_override;
        m8 = 0.72f;
        if (h8 != 0.0f) {
            m8 = h8;
        }
        sp8 = hero_up_component((s32)&hero_us.intended_vel);
        hero_stick_move(g8, 0);
        hero_turn_towards(0, 0.02500000037f, 0.3000000119f, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        hero_approach_speed(0.004166666884f, 0.001944444492f);
        hero_velocity_along(99999.0f);
        hero_body_twist_us();
        hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
        game_spring((s32)&sp8, (s32)hero_us.unk_A18, -g8 * m8, 0.02500000037f, 0.3000000119f, 0.2833333611f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, -sp8);
        if (hero_us.pos.z < hero_us.smoothed_ground_z) {
            approach_float_us((s32)&hero_us.smoothed_ground_z, hero_us.pos.z, 0.06666667014f);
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
            if ((hero_us.landed_frames != 0) && (hero_us.speed > 0.1028333381f)) {
                hero_us.speed_target = 0.1028333381f;
            }
        } else {
            if (hero_us.landed_frames != 0) {
                hero_stick_move(0.1028333381f, 0);
            }
            hero_stick_move(hero_us.jump_air_max, 0);
        }
        if (hero_us.state == 0x12) {
            if (hero_us.state_timer == 0x14) {
                hero_water_splash_us(3, 0x10, 1);
                if (D_L27_001DFD90_004C6E30 != 0) {
                    water_grid_disturb(D_L27_001DFD90_004C6E30, D_L27_001DFD98_004C6E30, 0, hero_us.pos.x, hero_us.pos.y, 0.4f, 0.35f);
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
            if (hero_us.body_kind != 5) {
                hero_turn_towards(0, 0.015f, 0.200000003f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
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
            hero_push_decay(0.5f, 0.03333333507f);
            if (hero_us.state == 9) {
                s32 c9 = hero_us.state_timer;
                if (c9 < (hero_us.jump_push_frames + 4)) {
                    hero_offset_forward((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, (f32) c9 * 0.004444444552f);
                }
            }
            if (hero_us.state == 0xA) {
                s32 cA = hero_us.state_timer;
                if (cA < 0x22) {
                    hero_offset_forward((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, (f32) cA * 0.01472222246f);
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
        } else {
            hero_l08_state_movement_us();
            if (hero_us.state == 0x12) {
                cap7 = vec_length_xy_us((s32)&hero_us.intended_vel);
                if (cap7 > 0.06166667119f) {
                    cap7 = 0.06166667119f;
                }
                set_vector_length_xy_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, cap7);
            }
        }
        {
        f32 a338 = hero_us.ground_z;
        f32 a460 = hero_us.smoothed_ground_z;
        if (a460 < a338) {
            f32 n460 = a460 + 0.1000000089f;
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
            hero_point_local_us((s32)v0, 1, 0.8f, 0.0f, 0.3f);
            n7 = ball_damage_us((s32)v0, 0, 0.9f, (s32) *(void **)&hero_us.body_moby, 0);
            if (n7 != 0) {
                vec_scale_us((s32)v10, (s32)&hero_us.vel, 7.0f);
                for (i7 = 0; i7 < n7; i7++) {
                    if (moby_is_class_500_to_540_us(((s32 *)D_L27_001EC440)[i7]) != 0) {
                        damage_queue_add(((s32 *)D_L27_001EC440)[i7], (s32) hero_us.body_moby, 0x10000, (s32)&hero_us.pos, (s32)v10, 1.0f);
                    }
                }
            }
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
        dec16 = 0.001111111138f;
        if ((hero_us.air_frames == 0) && (hero_us.state_timer >= 11)) {
            dec16 = 0.002777777845f;
        }
        sp16 = sp16 - dec16;
        if (sp16 < 0.0f) {
            sp16 = 0.0f;
        }
        if (hero_us.walk_slow_flag != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, sp16);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.00400000019f);
        }
        break;
    case 0x91:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            hero_us.intended_vel.z = -0.3833333552f;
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
        if (D_L27_001D673C_004C6E30 != 0) {
            len66 = vec_length_us((s32)v0);
        } else {
            len66 = vec_length_xy_us((s32)v0);
        }
        if (len66 > 0.3f) {
            if (D_L27_001D673C_004C6E30 != 0) {
                struct Hero *g66 = (struct Hero *)((s8 *)&hero_us);
                g66->stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&g66->move_dir.x) = *(vu0_q *)(&*(vu0_q *)&g66->pose_target_dir);
                g66->speed_target = len66;
                if (len66 < D_L27_001DBDC4[2]) {
                    g66->speed_target = D_L27_001DBDC4[1] * NTSC_FRAME_TIME;
                } else {
                    g66->speed_target = D_L27_001DBDC4[5] * NTSC_FRAME_TIME;
                }
            } else {
                struct Hero *h66 = (struct Hero *)((s8 *)&hero_us);
                h66->stick_mag = 1.0f;
                h66->move_angle = fast_atan2_us(v0[0], v0[1]);
                h66->speed_target = len66;
                if (len66 < D_L27_001DBDC4[2]) {
                    h66->speed_target = D_L27_001DBDC4[1] * NTSC_FRAME_TIME;
                } else {
                    h66->speed_target = D_L27_001DBDC4[5] * NTSC_FRAME_TIME;
                }
            }
            if (hero_us.body_kind == 1) {
                hero_us.speed_target = 0.0150000006f;
            }
        } else {
            if (D_L27_001D673C_004C6E30 != 0) {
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
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, (DEG_TO_RAD(470.0f) * NTSC_FRAME_TIME));
        } else if (hero_us.body_kind == 1) {
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, DEG_TO_RAD(7.5f));
        } else if (hero_us.body_kind == 0) {
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, DEG_TO_RAD(7.5f));
        }
        if (hero_us.body_kind == 0) {
            hero_body_twist_us();
        }
        hero_approach_speed(sc66 * 0.01027777791f, 0.008333333768f);
        if (D_L27_001D673C_004C6E30 != 0) {
            hero_velocity_set_direction((s32)&hero_us.move_dir);
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero_us.body_kind == 0) {
            hero_wall_slide_us(0);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        *(vu0_q *)v10 = *(vu0_q *)(&*(vu0_q *)&hero_us.pickup_point);
        n66 = ball_damage_us((s32)v10, 0, hero_us.radius + 0.2f, (s32) *(void **)&hero_us.body_moby, 0);
        for (i66 = 0; i66 < n66; i66++) {
            o66 = ((void **)D_L27_001EC440)[i66];
            if ((o66 != 0) && (o66->oclass == 0xCB)) {
                damage_queue_add((s32)o66, (s32) hero_us.body_moby, 0x10000, (s32)&hero_us.pickup_point, (s32)zero_vector_phoenix_attack_us, 100.0f);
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
        hero_decay_residual(0.007500000298f);
        hero_wall_slide_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        break;
    case 0x68:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_us.speed = 0;
        hero_velocity_along(99999.0f);
        if (hero_us.body_kind == 0) {
            hero_wall_slide_us(0);
        }
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vel, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        break;
    case 0x6A:
        {
        f32 a;
        f32 b;
        qzero((vu0_v4 *)&hero_us.intended_vel);
        a = hero_us.quicksand_height;
        b = hero_us.pos.z;
        if ((0.5f * (f32)hero_us.sink_jump_count) < (a - b)) {
            hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.004166666884f);
        } else {
            hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, NTSC_FRAME_TIME);
        }
        }
        break;
    case 0x7D:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, NTSC_FRAME_TIME);
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.003500000108f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_wall_slide_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        break;
    case 0x4D:
        {
        Rec2C *rec;
        s32 tgt;
        f32 d;
        s32 side;
        f32 speed_target;
        tgt = hero_us.melee_target;
        rec = &D_L27_002F8A10[hero_us.attack_record];
        hero_us.speed_target = 0.0f;
        speed_target = 0.07500000298f;
        if (tgt != 0) {
            d = vec_distance_xy_us((s32)&hero_us.pos, tgt + 0x10);
            if (d > 1.1f) {
                speed_target = 0.125f;
            }
            if (d > 0.7f) {
                speed_target = 0.09499999881f;
            }
        }
        if (rec->w[1] == 0) {
            if (hero_us.anim_frame < 7.5f) {
                hero_us.speed_target = speed_target;
            }
        } else if (rec->w[1] == 1) {
            if (hero_us.anim_frame < 7.5f) {
                hero_us.speed_target = speed_target;
            }
        }
        if ((hero_us.anim_changing == 0) && ((f32)rec->w[7] <= hero_us.anim_frame) && (hero_us.anim_frame <= (f32)rec->w[8])) {
            side = 2;
            if (rec->w[1] == 1) {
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
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, DEG_TO_RAD(970.0f) * NTSC_FRAME_TIME);
        } else {
            hero_auto_aim(3.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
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
            hero_us.intended_vel.z = hero_us.vel.z - 0.006944444496f;
            hero_slide_off_steep_surface_us();
        } else {
            hero_us.intended_vel.z = hero_us.intended_vel.z - 0.0150000006f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move(0.03333333507f, 0);
        hero_turn_towards(0, 0.03999999911f, 0.200000003f, DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME);
        hero_approach_speed(0.004166666884f, 0.001944444492f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.02400000207f);
        break;
    case 0x4E:
    case 0x7B:
        hero_us.move_angle = hero_us.downhill_yaw;
        hero_us.speed_target = 0.09166666865f;
        hero_velocity_steer_us(0.006944444496f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.004999999888f);
        break;
    case 0x4F:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.003333333414f);
        break;
    case 0x41:
        hero_stick_move(0.05500000343f, 0);
        if (hero_us.land_lockout == 0) {
            hero_l08_state_movement_us();
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.003333333414f);
        if (hero_us.intended_vel.z < -0.1666666716f) {
            hero_us.intended_vel.z = -0.1666666716f;
        }
        break;
    case 0x44:
        if (hero_us.intended_vel.z > 0.0f) {
            hero_rotate_about_centre(0.0f, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME, 0.0f);
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.00555555569f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 a40;
        f32 c40;
        f32 m40;
        f32 b40;
        hero_stick_move(0.05500000343f, 0);
        c40 = DEG_TO_RAD(570.0f) * NTSC_FRAME_TIME;
        a40 = 0.03299999982f;
        if (hero_us.skid != 0) {
            c40 = DEG_TO_RAD(670.0f) * NTSC_FRAME_TIME;
            a40 = 0.03700000048f;
        }
        hero_turn_towards(0, a40, 0.150000006f, c40);
        hero_approach_speed(0.01027777791f, 0.008333333768f);
        if (hero_us.speed_own_b < 0.01166666672f) {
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
                b40 = 0.05500000343f - fabs_asm(hero_us.turn_left) * 0.06666667014f / 3.1415927f;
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
        hero_wall_slide_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        }
        break;
    case 0x42:
        {
        f32 var_f12_r4;
        var_f12_r4 = vec_length_xy_us((s32)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            var_f12_r4 *= 0.9499999881f;
        } else {
            var_f12_r4 *= 0.8000000119f;
        }
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, var_f12_r4);
        hero_us.intended_vel.z = 0;
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x30, 0.006111111492f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.00400000019f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        hero_us.anim_rate = 1.3f;
        vec_sub_ba((vu0_v4 *)&hero_us.move_dir, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        hero_us.move_angle = fast_atan2_us(hero_us.move_dir.x, hero_us.move_dir.y);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, DEG_TO_RAD(4.5f));
        vec_sub_ab((vu0_v4 *)v60, (vu0_v4 *)&hero_us.ledge_lip, (vu0_v4 *)&hero_us.ledge_hang);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        if (hero_us.state == 0x49) {
            vec3_cross_us((s32)v40, (s32)&hero_us.down, (s32)v60);
        } else {
            vec3_cross_us((s32)v40, (s32)v60, (s32)&hero_us.down);
        }
        vec_set_length_us((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((vu0_v4 *)v50, (vu0_v4 *)&hero_us.pos, (vu0_v4 *)v40);
        if (hero_detect_ledge_us((s32)&hero_us.pos, (s32)&hero_us.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)v50, (s32)&hero_us.rot, (s32)v0) != 0) {
            vec_sub_ba((vu0_v4 *)&hero_us.intended_vel, (vu0_v4 *)v0, (vu0_v4 *)&hero_us.pos);
            vec_set_length_us((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, D_L27_002F2340[(s32)hero_us.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_us.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.004916667007f);
        qzero((vu0_v4 *)&hero_us.intended_vel);
        hero_decay_residual(0.004916667007f);
        hero_wall_slide_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        break;
    case 0x57:
        hero_us.move_angle = hero_us.downhill_yaw;
        hero_us.speed_target = 0.09166666865f;
        hero_velocity_steer_us(0.006944444496f);
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.004999999888f);
        break;
    case 0x58:
        qzero((vu0_v4 *)&hero_us.intended_vel);
        break;
    case 0x53:
        hero_stick_move(0.08333333582f, 0);
        if (hero_us.land_lockout == 0) {
            hero_l08_state_movement_us();
        }
        if (hero_us.stuck_frames >= 0x15) {
            ball_damage_pushed((s32)*(void **)&hero_us.body_moby, 1.0f, (s32)&hero_us.pos, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.005833333358f);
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
        hero_stick_move(0.08333333582f, 0);
        if (hero_us.speed_target < 0.04583333433f) {
            hero_us.speed_target = 0.04583333433f;
        }
        var_f20_r3 = 1.0f;
        var_f20_r3 -= angle * 0.3f;
        var_f2_r3 = hero_us.stick_mag + 0.35f;
        if (var_f20_r3 < 0.0f) {
            var_f20_r3 = 0.0f;
        }
        hero_turn_towards(0, var_f2_r3 * 0.03500000015f, 0.1000000015f, var_f2_r3 * (DEG_TO_RAD(470.0f) * NTSC_FRAME_TIME));
        hero_approach_speed(var_f20_r3 * 0.01027777791f, 0.008333333768f);
        if ((hero_us.run_turning != 0) && (hero_us.gravity_boots_on == 0)) {
            hero_velocity_along(hero_us.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_us(0);
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.vertical_velocity, 0.006944444496f);
            hero_slide_off_steep_surface_us();
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.0150000006f);
        }
        }
        break;
    case 0x55:
        {
        f32 var_f12_r3;
        var_f12_r3 = vec_length_xy_us((s32)&hero_us.intended_vel);
        if (hero_us.air_frames != 0) {
            var_f12_r3 *= 0.9900000095f;
        } else {
            var_f12_r3 *= 0.9200000167f;
        }
        func_L01_0040C1F8((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, var_f12_r3);
        hero_us.intended_vel.z = 0;
        if (hero_us.air_frames != 0) {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel + 0x30, 0.006111111492f);
        } else {
            hero_lower_along_up((s32)&hero_us.intended_vel, (s32)&hero_us.intended_vel, 0.00400000019f);
        }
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
/* localdecomp:end func_L27_004C6E30 */
