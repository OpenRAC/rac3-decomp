#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L08_004D6580 */
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_l08_state_movement(void);
extern struct Pad *hero_pad;
extern u8 sound_slots_base[];
extern struct Hero hero;
extern struct UsageRecords usage_records[];
extern u8 usage_record_95_count[];
extern u32 play_time_ticks;
extern s32 level_current;
extern u8 gravity_boots_owned[];
extern u8 camera_setting[];
extern u8 wrench_pickup_long_range[];
extern s32 level_custom_gravity;
extern s32 frame_counter;
extern s32 water_tiles;
extern s32 water_tile_count;
extern struct CameraTransform camera_position[];
extern u8 camera_yaw_aquatos[];
extern u8 ball_touched_mobys[];
extern struct HeroJointSpring hero_joint_springs[];
extern struct HeroAttackAnimTable hero_attack_anim_table_aquatos[];
extern u8 swim_stroke_speed_table[];
extern s32 coll_line(s32, s32, s32, s32, s32);
extern s32 ball_damage(s32, s32, f32, s32, s32);
extern s32 timer_tick(s32);
extern s32 timer_tick_short(s32);
extern void hero_decay_residual(f32);
extern void vec_rotate_by_matrix(s32, s32, s32);
extern void vec_scale(s32, s32, f32);
extern void vec3_cross(s32, s32, s32);
extern f32 vec_length(s32);
extern f32 vec_length_xy(s32);
extern f32 vec_distance_xy(s32, s32);
extern f32 vec_distance(s32, s32);
extern void vec_set_length(s32, s32, f32);
extern void set_vector_length_xy(s32, s32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_point_position(s32, s32, s32);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void damage_info_fill(s32, s32, s32, f32, s32);
extern void damage_queue_add(s32, s32, s32, s32, s32, f32);
extern f32 approach_float(s32, f32, f32);
extern f32 game_spring(s32, s32, f32, f32, f32, f32);
extern f32 vec_spring(s32, s32, s32, f32, f32, f32);
extern f32 angle_sub_directed(s32, f32, f32);
extern void StepAngleTowardTarget(s32, s32, f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern s32 moby_is_class_500_to_540(s32);
extern void vec_clamp_length(s32, f32);
extern void dir_from_angles(s32, f32, f32, f32);
extern s32 particle_spawn_bubble(s32, s32, f32, f32, s32);
extern void sound_stop(s32);
extern void water_grid_disturb(s32, s32, void *, f32, f32, f32, f32);
extern void hero_stick_ease(s32, s32, f32);
extern void hero_anim_rate_to_frame(f32, f32, f32, f32);
extern f32 anim_table_over_step(s32, s32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void hero_wading_ripples(s32, s32);
extern void hero_water_wake(s32, s32);
extern void hero_water_drops(s32, s32);
extern void hero_spawn_motion_particles(s32, s32, s32);
extern void hero_water_splash(s32, s32, s32);
extern void hero_root_spring_set_gains(f32, f32);
extern void hero_waist_spring_set_gains(f32, f32);
extern void hero_chest_spring_set_gains(f32, f32);
extern void hero_neck_spring_set_gains(f32, f32);
extern void hero_detect_wall(void);
extern s32 hero_item_in_slot(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void hero_change_state_aquatos(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);

extern void hero_strafe_walk(void);
extern s32 anim_frame_crossed(f32);
extern void hero_stick_move(f32, s32);
extern void hero_walk_target(void);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_walk_turn(void);
extern void hero_approach_speed(f32, f32);
extern void hero_velocity_along(f32);
extern void hero_velocity_set_direction(s32);
extern void hero_slide_off_steep_surface(void);
extern void hero_push_decay(f32, f32);
extern f32 hero_forward_dot(s32);
extern void hero_velocity_steer(f32);
extern void hero_jump_vertical(void);
extern void hero_auto_aim(f32, f32, f32);
extern void hero_body_twist(void);
extern void hero_body_twist_clank(void);
extern void hero_back_clank_sway(void);
extern f32 hero_frame_yaw(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_loop_sound_start(s32, s32, s32);
extern s32 hero_edge_stop(f32, f32, f32);
extern s32 ammo_get(s32);
extern void hero_surface_float(void);
extern s32 hero_skid_exit(void);
extern void hero_anim_set(s32, s32, f32);
extern void hero_lower_along_up(s32, s32, f32);
extern void hero_point_local(s32, s32, f32, f32, f32);
extern void hero_raise_along_up(s32, s32, f32);
extern void hero_offset_forward(s32, s32, f32);
extern void hero_offset_up(s32, s32, f32);
extern void hero_remove_up_component(s32, s32);
extern f32 hero_frame_length_xy(s32);
extern f32 hero_up_component(s32);
extern void hero_set_up_component(s32, s32, f32);
extern void hero_frame_set_length_xy(s32, s32, f32);
extern s32 rumble_start_id(s32, s32);
extern s32 func_L01_0040E728(s32, s32, f32);
extern void update_moby_transform_history(s32, s32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern f32 pad_stick_angle_back(s32, s32);
extern s32 hero_detect_ledge(s32, s32, s32);
extern f32 hero_shimmy_49_step_table_aquatos[];
extern f32 hero_walk_tunables[] __attribute__((section(".sdata")));
extern s32 spark_zero_velocity[2];
extern f32 vec3_dot(s32, s32);

extern f32 hero_shimmy_19_step_table_aquatos[];
extern s32 hero_idle_anim(s32);
extern void hero_wall_slide(s32);

#include "vu0.h"

/*
 * Aquatos' copy of hero_update_state: a switch on the hero's state that runs that state's movement
 * for this frame (target speed, turning, intended velocity, gravity, effects and hits). Clears the
 * word at hero +0x1C0 if the substate changed during the call, and +0x1C4 if the body moby's byte
 * (probably its animation sequence) did. What made the last differences go away: - Callee
 * prototypes with the float parameters where the original had them.
 */
void hero_update_state_aquatos(void) {
    f32 point[4] __attribute__((aligned(16)));
    f32 work_vec[4] __attribute__((aligned(16)));
    f32 offset_vec[4] __attribute__((aligned(16)));
    f32 damage_record[4] __attribute__((aligned(16)));
    f32 side_vec[4] __attribute__((aligned(16)));
    f32 side_point[4] __attribute__((aligned(16)));
    f32 hang_to_lip[4] __attribute__((aligned(16)));
    s32 stat_time;
    s32 speed_cap;

    s32 substate_before;
    s32 sequence_before;
    f32 turn_anim_rate;
    f32 decel_scale;
    f32 pitch_target;
    f32 stop_frames;
    f32 decel;
    s32 turn_sequence;
    s32 intended_vel;
    u32 state_now;
    u32 state_after;
    u8 sequence;
    struct Moby *body_moby;
    struct Moby* body_moby_before;

    substate_before = hero.substate;
    body_moby_before = hero.body_moby;
    sequence_before = (s32) (body_moby_before->cur_seq);
    switch (hero.state) {                              /* switch 1 */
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
        if (hero.wading != 0) {
            hero_wading_ripples(0xF, 0x1E);
        }
        hero_push_decay(0.5f, 0.040000003f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        state_now = hero.state;
        if ((state_now == 1) || (state_now == 0x1D)) {
            if (hero.look_cam_ready != 0) {
                (*(vu0_q*)point) = 0;
                point[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)((s8 *)&hero)) + 0x190), (s32)((vu0_q*)point), (s32)&camera_yaw_aquatos[0x368]);
                hero.move_angle = ((struct Hero *)camera_yaw_aquatos)->facing_dir.x;
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((hero.hold_type != 0) && (hero.state_timer == 100)) {
                    if (usage_records[18].count < 0xFFFF) {
                        usage_records[18].count++;
                    }
                    stat_time = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (usage_records[18].maximum < stat_time) {
                        usage_records[18].maximum = stat_time;
                    }
                    usage_records[18].levels = usage_records[18].levels | (1 << level_current) | 0x80000000;
                }
            }
        }
        if (hero.state == 3) {
            if (hero_skid_exit() != 0) {
                break;
            }
        }
        if (hero.state == 4) {
            if ((hero.stick_mag > 0.2f) || (sequence = (hero.body_moby->cur_seq), (sequence == 0xE)) || (sequence == 0xF)) {
                if (hero.state == 4) {
                    hero_turn_towards(0, 0.0028800003f, 0.10080001f, 0.19896755f);
                }
                if (fabs_asm(hero.yaw_rate) > 0.0069813174f) {
                    turn_sequence = hero.yaw_rate < 0.0f;
                    turn_sequence += 0xE;
                    if (hero.body_moby->cur_seq != turn_sequence) {
                        hero_anim_set(turn_sequence, 0, 4.0f);
                    }
                    turn_anim_rate = fabs_asm(hero.yaw_rate) * 5.0f / 6.0f / 0.06632252f;
                    hero.anim_rate = turn_anim_rate;
                    if (turn_anim_rate < 0.55f) {
                        hero.anim_rate = 0.55f;
                    }
                    if (hero.anim_rate > 2.5f) {
                        hero.anim_rate = 2.5f;
                    }
                } else if (hero.yaw_rate == 0.0f) {
                    if (hero.body_moby->cur_seq != 0xD) {
                        hero_anim_set(0xD, 0, 6.0f);
                    }
                }
            }
        }
            state_after = hero.state;
            hero.speed_target = 0.0f;
            if (state_after == 3) {
                decel_scale = hero.move_slope + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = hero.body_moby;
                decel = decel_scale * 0.0108f;
                hero.decel = decel;
                if ((body_moby->prev_seq) == (body_moby->cur_seq)) {
                    stop_frames = hero.speed_own_b / decel;
                    if ((stop_frames > 4.0f) && ((f32) (body_moby->cur_key) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (hero.anim_rate > 1.1f) {
                            hero.anim_rate = 1.1f;
                        }
                    } else if ((f32) hero.body_moby->cur_key > 6.5f) {
                        hero.anim_rate = 1.0f;
                    }
                }
            } else {
                decel = (state_after == 4) ? 0.0108f : 0.007080001f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((vu0_v4 *)&hero.intended_vel);
            hero_decay_residual(decel);
            if ((hero.walk_slow_flag != 0) && (gravity_boots_owned[0] != 0)) {
                intended_vel = (s32)&hero.intended_vel;
                if (hero.ground_clearance > 0.2f) {
                    hero_lower_along_up(intended_vel, intended_vel + 0x30, 0.0088f);
                } else {
                    hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
                    if (hero.ground_moby != 0) {
                        *(vu0_q *)(&*(vu0_q *)&hero.pos) = *(vu0_q *)(&*(vu0_q *)&hero.ground_point);
                        hero.ground_clearance = 0.0f;
                        hero.air_frames = 0;
                    }
                }
            } else {
                hero_wall_slide(0);
                if (hero.air_frames == 0) {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0x130, 0.010000001f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
    /* States 0x32 to 0x34 are the underwater ones: Square and Cross set the pitch, and bubbles
       come off the hero on a random timer. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 swim_speed;
        f32 max_pressure;
        f32 stroke_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 move_pitch;
        f32 roll_target;
        s32 bubble_wait_min;
        s32 bubble_wait_max;
        s32 tA2;
        struct Moby *back_moby;
        s32 i;
        if (hero.state == 0x34) {
            if (hero.state_timer >= 0x3B) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) *(void **)&hero.body_moby, 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 sound_slot = hero.sound_slot;
            if (sound_slot != -1) {
                struct SoundSlot *sound_entry = (struct SoundSlot *)((u8 *)sound_slots_base + (sound_slot << 7));
                if (sound_entry->owner == hero.body_moby) {
                    if (sound_entry->state != 0) {
                        sound_stop(sound_slot);
                    }
                }
            }
            }
            hero.sound_slot = -1;
        }
        if (hero.splash_effect_timer != 0) {
            s32 effect_level;
            timer_tick_short((s32) (((void*)((s8 *)&hero)) + 0x9CA));
            effect_level = (s32) ((u16) hero.splash_effect_timer << 0x10) >> 0x12;
            hero_spawn_motion_particles((effect_level >= 9) ? 8 : effect_level, 0, 0);
        }
        if ((hero.state == 0x32) && (hero.anim_changing == 0)) {
            f32 anim_frame = hero.anim_frame;
            if (anim_frame > 0.0f) {
                if (anim_frame < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (hero.state == 0x33) {
            if (hero.prev_state == 0x34) {
                s32 state_frames = hero.state_timer;
                if (state_frames < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - state_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate_now = hero.substate;
        if (substate_now == 1) {
            s32 dash_frames;
            if (hero.state_timer == substate_now) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, -0.3f);
                }
                hero.splash_effect_timer = 0x3A;
            }
            dash_frames = hero.swim_dive_time + 1;
            hero.swim_dive_time = dash_frames;
            if (dash_frames >= 0x22) {
                hero.substate = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        pitch_target = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (hero_pad->analog[10] < hero_pad->analog[11]) {
            max_pressure = hero_pad->analog[11];
        } else {
            max_pressure = hero_pad->analog[10];
        }
        pitch_rate_cap += max_pressure * 0.010471976f;
        if (((*(long *)&hero_pad->held & 0xC0) == 0x80) || (hero.substate == 1)) {
            pitch_target = hero_pad->analog[11] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->terminal_id != 0x79) {
                s32 square_frames = hero.swim_hold_square + 1;
                hero.swim_hold_cross = 0;
                pitch_target = (f32) (s16) square_frames * 0.5f / 17.0f + 0.5f;
                hero.swim_hold_square = square_frames;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            if ((hero.substate == 1) && (pitch_target < 0.35f)) {
                pitch_target = 0.35f;
            }
            pitch_target = pitch_target * 1.3613569f;
        } else if (hero_pad->held & 0x40) {
            pitch_target = hero_pad->analog[10] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->terminal_id != 0x79) {
                s32 cross_frames = hero.swim_hold_cross + 1;
                hero.swim_hold_square = 0;
                hero.swim_hold_cross = cross_frames;
                pitch_target = (f32) (s16) cross_frames * 0.5f / 17.0f + 0.5f;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            pitch_target = pitch_target * -1.3613569f;
        } else {
            hero.swim_hold_cross = 0;
            hero.swim_hold_square = 0;
        }
        }
        if (hero_pad->held & 0x40) {
            (u16)hero.jump_button_frames++;
            if (hero_pad->analog[10] > 0.75f) {
                s32 hard_press_frames = hero.full_press_frames + 1;
                hero.full_press_frames = hard_press_frames;
                if ((s16) hard_press_frames >= 0x4C) {
                    if (usage_records[11].count < 0xFFFF) {
                        usage_records[11].count++;
                    }
                }
                stat_time = ((s32)play_time_ticks * 5 + 2) / 6;
                if (usage_records[11].maximum < stat_time) {
                    usage_records[11].maximum = stat_time;
                }
                usage_records[11].levels = usage_records[11].levels | (1 << level_current) | 0x80000000;
            } else {
                hero.full_press_frames = 0;
            }
        } else {
            hero.jump_button_frames = 0;
            hero.full_press_frames = 0;
        }
        if (hero_pad->pressed & 0x40) {
            if ((frame_counter - hero.last_cross_press_frame) < 0x3A) {
                hero.swim_cross_tap_count++;
            }
            hero.last_cross_press_frame = frame_counter;
        }
        if (hero.jump_button_frames >= 0x3B) {
            hero.swim_cross_tap_count = 0;
        }
        if (hero_pad->held & 0x80) {
            hero.swim_cross_tap_count = 0;
        }
        if (hero.state == 0x33) {
            pitch_target = 0.0f;
        }
        old_pitch = hero.rot.y;
        angle_spring((s32) (&hero.rot.y), pitch_target, (s32) (&hero.swim_pitch_rate), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = angle_sub(hero.rot.y, old_pitch);
        hero_stick_move(1.0f, 0);
        hero_turn_towards(0, 0.01008f, 0.115200005f, 0.10471976f);
        hero.swim_saved_yaw_rate = hero.yaw_rate;
        timer_tick((s32) (&hero.swim_min_timer));
        if (hero.substate == 1) {
            hero.speed_target = 0.120000005f;
        } else if (hero.state == 0x34) {
            if (hero_pad->held & 0xA) {
                hero.speed_target = 0.14000002f;
            } else {
                hero.speed_target = 0.056000005f;
            }
        } else {
            hero.speed_target = 0.060000002f;
        }
        {
        f32 input_scale;
        f32 min_scale;
        input_scale = hero.stick_mag;
        if ((hero_pad->held & 0xC0) || (hero.substate == 1)) {
            if (input_scale < 1.0f) {
                input_scale = 1.0f;
            }
        }
        if (hero.stick_mag > 0.15f) {
            min_scale = 0.35f;
            if (hero.state == 0x34) {
                min_scale = 0.4f;
            }
            if (input_scale < min_scale) {
                input_scale = min_scale;
            }
        }
        if ((hero.state != 0x34) || !(hero_pad->held & 0xA)) {
            hero.speed_target = hero.speed_target * input_scale;
        }
        }
        if (timer_tick((s32)&hero.puff_timer) != 0) {
            struct Hero *ratchet = (struct Hero *)((s8 *)&hero);
            moby_point_position((s32) hero.body_moby, 4, (s32)point);
            (*(vu0_q*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((void *)hero.body_moby) + 0xC0));
            vec_add_ba((vu0_v4 *)point, (vu0_v4 *)point, (vu0_v4 *)offset_vec);
            *(vu0_q *)(work_vec) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((vu0_v4 *)work_vec, (vu0_v4 *)work_vec, (vu0_v4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            particle_spawn_bubble((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                bubble_wait_min = 3;
                bubble_wait_max = 9;
            } else {
                bubble_wait_min = 0x21;
                bubble_wait_max = 0x4B;
            }
            ratchet->puff_timer = rand_int(bubble_wait_min, bubble_wait_max);
        }
        if (hero.state == 0x34) {
            if (timer_tick_short((s32) (&hero.pack_particle_timer)) != 0) {
                back_moby = hero.item_slots[3].moby;
                if (back_moby != 0) {
                    if (back_moby->oclass == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) back_moby, i % 2, (s32)point);
                            (*(vu0_q*)offset_vec) = 0;
                            offset_vec[0] = -0.15f;
                            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((void *)hero.body_moby) + 0xC0));
                            vec_add_ab((vu0_v4 *)point, (vu0_v4 *)point, (vu0_v4 *)offset_vec);
                            point[0] += rand_range(0.0f, 0.03f);
                            point[1] += rand_range(0.0f, 0.03f);
                            point[2] += rand_range(0.0f, 0.03f);
                            *(vu0_q *)(work_vec) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
                            vec_add_dir_from_angles((s32)work_vec, (s32)work_vec, -0.015000001f, hero.rot.z, hero.rot.y);
                            hero.pack_particle_timer = (0.14000002f - hero.speed) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)point, (s32)work_vec, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (hero.state == 0x34) {
            hero_approach_speed(0.0052000005f, 0.0032000002f);
        } else {
            hero_approach_speed(0.0028000001f, 0.0016000001f);
        }
        move_pitch = angle_add(-hero.rot.y, 0.0f);
        swim_state = hero.state;
        if (swim_state == 0x34) {
            dir_from_angles((s32)&hero.intended_vel, hero.speed, hero.rot.z, move_pitch);
        } else if (swim_state == 0x32) {
            stroke_speed = hero.speed * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.0f;
            if ((hero.prev_state == 0x34) && (hero.state_timer < 0xC) && (stroke_speed < 0.09f)) {
                stroke_speed = 0.09f;
            }
            dir_from_angles((s32)&hero.intended_vel, stroke_speed, hero.rot.z, move_pitch);
        } else if (swim_state == 0x33) {
            swim_speed = vec_length((s32) (&hero.momentum));
            if (hero.prev_state == 0x34) {
                approach_float((s32) &swim_speed, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &swim_speed, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, swim_speed);
            *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        }
        hero_wall_slide(0);
        roll_target = hero.swim_saved_yaw_rate * fast_cos(move_pitch) * -7.0f;
        angle_spring((s32) (&hero.rot), roll_target, (s32) (&hero.swim_bank_rate), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 joint_pitch = pitch_change * 47.0f;
        f32 joint_pitch_2;
        f32 joint_roll;
        hero_joint_springs[1].targets.y = joint_pitch;
        hero_joint_springs[1].targets.z = roll_target * 1.5f;
        hero_joint_springs[1].targets.x = roll_target * 1.4f;
        if (joint_pitch > 0.87266463f) {
            hero_joint_springs[1].targets.y = 0.87266463f;
        } else if (joint_pitch < -0.87266463f) {
            hero_joint_springs[1].targets.y = -0.87266463f;
        }
        joint_pitch_2 = pitch_change * 40.0f;
        joint_roll = roll_target * 1.1f;
        hero_joint_springs[4].gain = 0.03f;
        hero_joint_springs[4].damping = 0.22f;
        hero_joint_springs[4].targets.y = joint_pitch_2;
        hero_joint_springs[4].targets.z = joint_roll;
        hero_joint_springs[5].gain = 0.03f;
        hero_joint_springs[5].damping = 0.22f;
        hero_joint_springs[5].targets.y = joint_pitch_2;
        hero_joint_springs[5].targets.z = joint_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 effect_strength;
        effect_strength = 0xA - (hero.state_timer / 3);
        hero_spawn_motion_particles((effect_strength >= 9) ? 8 : effect_strength, 0, 0);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_slide(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_slide(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 swim_speed_now;
        s32 hit_frames;
        swim_speed_now = vec_length((s32)&hero.momentum);
        approach_float((s32)&swim_speed_now, 0.0f, 0.0016000001f);
        vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, swim_speed_now);
        *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        if (timer_tick((s32)&hero.puff_timer) == 2) {
            moby_point_position((s32) hero.body_moby, 4, (s32)point);
            (*(vu0_q*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((void *)hero.body_moby) + 0xC0));
            vec_add_ba((vu0_v4 *)point, (vu0_v4 *)point, (vu0_v4 *)offset_vec);
            *(vu0_q *)(work_vec) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((vu0_v4 *)work_vec, (vu0_v4 *)work_vec, (vu0_v4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            particle_spawn_bubble((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            hit_frames = hero.state_timer;
            if (hit_frames < 0x21) {
                hero.puff_timer = rand_int(2, 4) + (hero.state_timer / 5);
            } else if (hit_frames >= 0x3B) {
                hero.puff_timer = rand_int(8, 0x11);
            }
        }
        if (hero.swim_bob_rate > 0.0f) {
            hero.swim_bob_rate = 0.0f;
        }
        approach_float((s32)&hero.swim_bob_rate, -0.030000001f, 0.0006f);
        hero.intended_vel.z = hero.swim_bob_rate;
        }
        break;
    case 0x35:
    case 0x36:
        {
        s32 splash_level;
        f32 surface_speed;
        f32 surface_frame;
        if (hero.state == 0x36) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (hero.speed_own_b > 0.030000001f) {
            hero_water_drops(4, 0xC);
        }
        if ((hero.state == 0x35) && (hero.speed_own_b > 0.020000001f)) {
            hero_water_wake(0, 1);
        }
        if (hero.splash_effect_timer != 0) {
            hero.splash_effect_timer -= 1;
            splash_level = hero.splash_effect_timer >> 3;
            hero_spawn_motion_particles((splash_level >= 7) ? 6 : splash_level, 0, 0);
        }
        hero.anim_rate = 0.6f;
        hero_stick_move(0.060000002f, 0);
        if ((hero_pad->hands_off_stick == 0) && (hero.speed_target < 0.030000001f)) {
            hero.speed_target = 0.030000001f;
        }
        hero_turn_towards(0, 0.01008f, 0.115200005f, 0.10471976f);
        timer_tick((s32)&hero.surface_still_timer);
        if (hero.state == 0x35) {
            if ((hero_pad->hands_off_stick != 0) && (hero.surface_still_timer != 0)) {
                hero.speed_target = 0.060000002f;
            }
            if (fabs_asm(hero.turn_left) > 0.7853982f) {
                hero.speed_target = 0.0f;
            }
            hero_approach_speed(0.0016000001f, 0.002f);
            surface_speed = hero.speed * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.5f;
            hero.intended_vel.x = fast_cos(hero.rot.z) * surface_speed;
            {
            f32 velocity_y = fast_sin(hero.rot.z) * surface_speed;
            hero.intended_vel.z = 0.0f;
            hero.intended_vel.y = velocity_y;
            }
        } else {
            hero.speed = 0.0f;
            qzero((vu0_v4 *)&hero.intended_vel);
        }
        if ((hero.state == 0x35) && (hero.anim_changing == 0)) {
            surface_frame = hero.anim_frame;
            if ((surface_frame > 0.0f) && (surface_frame < 10.0f)) {
                hero_spawn_motion_particles(4, 1, 0);
            }
        }
        hero_decay_residual(0.00168f);
        hero_wall_slide(0);
        hero_surface_float();
        }
        break;
    case 0x2F:
        {
        s32 anim;
        s32 blend;
        anim = -1;
        blend = 0;
        if (hero.strafe_flag_wade != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.040000003f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel + 0x20, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        if ((anim != -1) && (hero.body_moby->prev_seq != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((hero.body_moby->anim_flags & 2) && (hero.body_moby->prev_seq == 0x31)) {
            hero_anim_set(hero_idle_anim(0), 0, 4.0f);
        }
        }
        break;
    /* Jump attack. */
    case 0x14:
        {
        s32 hit;
        s32 push_frames;
        s32 attack_frames;
        f32 up_speed;
        f32 target_distance;
        f32 rise_speed;
        f32 up_speed_now;
        f32 max_fall_speed;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_anim_table_aquatos[hero.attack_record].unk_18)) {
            hero.item_slots[0].unk_39 = 2;
        }
        hit = 0;
        hero.speed_target = 0.0f;
        if ((hero.on_material_3 != 0) || (hero.on_material_1 != 0) || (hero.on_material_11 != 0) || (hero.ground_clearance > 4.0f)) {
            hit = 1;
        }
        if (hero.melee_target != 0) {
            vec_sub_ab((vu0_v4 *)point, (vu0_v4 *)(hero.melee_target + 0x10), (vu0_v4 *)&hero.pos);
            target_distance = hero_frame_length_xy((s32)point);
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (hit != 0)) {
                hero.speed_target = 0.09f;
            }
            hero_approach_speed(0.010000001f, 0.010000001f);
            vec_set_length((s32)work_vec, (s32)((s8 *)&hero), hero.speed);
            hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0f);
            vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)work_vec);
        } else {
            if ((hit != 0) && (hero.state_timer < 0x3A)) {
                hero.speed_target = 0.09f;
            }
            hero_approach_speed(0.006f, 0.006f);
            hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero.speed);
        }
        if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
            hero.move_angle = hero.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else if (hero.anim_frame < 25.0f) {
            hero_auto_aim(8.0f, 1.0471976f, 1.0471976f);
        }
        rise_speed = 0.15400001f;
        if (hero.ground_clearance > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (hero.ground_clearance > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((hero.anim_changing == 0) && (hero.anim_frame > 23.5f) && (hero.vel.z < 0.0f) && (hero.air_frames != 0)) {
            *(vu0_q *)(point) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
            hero_raise_along_up((s32)point, (s32)point, -0.5f);
            vec_set_length((s32)work_vec, (s32)((s8 *)&hero), 2.0f);
            damage_info_fill((s32)damage_record, (s32)*(void **)&hero.body_moby, 0x10000, 2.0f, (s32)work_vec);
            damage_record[3] = 5627.925f;
            (((struct HeroUpdateStateAquatosSideVec *)side_vec)->unk_09) = 1;
            (((struct HeroUpdateStateAquatosSideVec *)side_vec)->unk_0A) = 0x47;
            (((struct HeroUpdateStateAquatosSideVec *)side_vec)->unk_08) = 0;
            ball_damage((s32)point, 0x10, 0.4f, (s32)*(void **)&hero.body_moby, (s32)damage_record);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            hero.rumble_timer = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                camera_position->timer_2C = 0;
                camera_position->unk_48 = 0x19;
                hero.unk_224 = 0x1D;
                camera_position->unk_40 = 0.1f;
            }
        }
        push_frames = 0xC;
        attack_frames = hero.state_timer;
        if (attack_frames < 7) {
            up_speed_now = hero_up_component((s32)&hero.intended_vel);
            up_speed = up_speed_now;
            approach_float((s32)&up_speed, rise_speed, 0.060000002f);
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, up_speed);
        } else if (attack_frames > push_frames) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.052f);
            if (hero_up_component((s32)&hero.intended_vel) < 0.0f) {
                hero.unk_BE0 = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (level_custom_gravity != 0) {
                max_fall_speed = -1.4000001f;
            }
            if (hero_up_component((s32)&hero.intended_vel) < max_fall_speed) {
                hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, max_fall_speed);
            }
        }
        }
        break;
    /* Thrown wrench (with state 0x88); hand item 0x7F is the Plasma Whip. */
    case 0x15:
    case 0x88:
        {
        s32 near;
        s32 go;
        f32 yaw_diff;
        f32 turn_angle;
        s32 hand_item;
        hero.speed_target = 0.0f;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_anim_table_aquatos[hero.attack_record].unk_18)) {
            hero.item_slots[0].unk_39 = 2;
        }
        go = (hero.prev_state == 1) && (hero.prev_state_timer >= 0x12);
        if (go == 0) {
            if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
                near = 0;
                if (hero.gravity_mode != 0) {
                    yaw_diff = hero_frame_yaw((s32)&hero.attack_dir, 0);
                    turn_angle = hero_frame_yaw((s32)&hero.attack_dir, 1);
                } else {
                    yaw_diff = angle_sub(hero.attack_target_yaw, hero.rot.z);
                    turn_angle = angle_sub_directed(1, hero.attack_target_yaw, hero.rot.z);
                }
                if (turn_angle < 4.363323f) {
                    near = 1;
                }
                if (yaw_diff > 0.0f) {
                    hero.anim_rate = 1.0f / (turn_angle + 1.0f);
                }
                hero.move_angle = hero.attack_target_yaw;
                *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
                if (near != 0) {
                    hero_turn_towards(1, 0.08208001f, 0.28800002f, 0.3385939f);
                } else {
                    hero_turn_towards(0, 0.08208001f, 0.28800002f, 0.3385939f);
                }
            } else {
                go = 1;
                if ((hero.state == 0x88) && (hero.state_timer >= 0xA)) {
                    go = 0;
                } else if ((hero.anim_changing == 0) && (hero.anim_frame > 6.0f)) {
                    go = 0;
                }
                if (go != 0) {
                    if (hero.state == 0x15) {
                        hero_auto_aim(14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((hero.anim_changing == 0) && (hero.body_moby->cur_seq == 0x1A) && (anim_frame_crossed(33.0f) != 0) && (hero.state == 0x15)) {
            hand_item = hero.item_slots[0].item;
            if ((hand_item == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((hand_item == 0x7F) && (hero.item_slots[0].item == hand_item) && (ammo_get(-1) == 0)) {
                hero_change_state_aquatos(0, 1);
            } else {
                wrench_throw();
            }
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        hero_velocity_along(99999.0f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        break;
    /* Wrench combo: the attack table row sets how far and when each swing lunges. */
    case 0x13:
        {
        struct HeroAttackAnimTable *strike_row;
        s32 target_moby;
        f32 target_gap;
        f32 lunge_window;
        f32 reach;
        f32 max_lunge;
        f32 lunge_scale;
        f32 aim_yaw_diff;
        f32 reach_error;
        s32 auto_aim;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_anim_table_aquatos[hero.attack_record].unk_20)) {
            hero.item_slots[0].unk_39 = 2;
        }
        target_moby = hero.melee_target;
        hero.speed_target = 0.0f;
        strike_row = &hero_attack_anim_table_aquatos[hero.attack_record];
        if ((target_moby != 0) && (hero.state_timer < 3)) {
            target_gap = vec_distance_xy(target_moby + 0x10, (s32)&hero.pos);
            if (level_custom_gravity != 0) {
                target_gap = vec_distance(hero.melee_target + 0x10, (s32)&hero.pos);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (strike_row->state == 0) {
                reach = 0.75f;
                lunge_window = 0.8f;
                max_lunge = 4.0f;
            } else if (strike_row->state == 1) {
                reach = 0.6f;
                lunge_window = 1.7f;
                max_lunge = 4.0f;
            } else {
                reach = 1.3f;
                lunge_window = 1.7f;
                max_lunge = 1.9f;
            }
            if (hero.giant_clank != 0) {
                lunge_window *= 3.0f;
            }
            reach_error = target_gap - reach;
            if (fabs_asm(reach_error) < lunge_window + 3.0f) {
                lunge_scale = reach_error / 0.9f;
                if (lunge_scale > max_lunge) {
                    lunge_scale = max_lunge;
                }
                if (hero.giant_clank != 0) {
                    lunge_scale *= 2.5f;
                }
                if (lunge_scale > 1.0f) {
                    hero.attack_speed_scale = lunge_scale;
                }
            }
        }
        switch (strike_row->state) {
        case 0:
            if (hero.anim_frame < 18.0f) {
                hero.speed_target = hero.attack_speed_scale * 0.08800001f;
            }
            break;
        case 1:
            if ((hero.anim_changing != 0) || (hero.anim_frame < 9.0f)) {
                if (hero.anim_frame > 8.0f) {
                    hero.speed_target = hero.attack_speed_scale * 0.060000002f;
                } else if (hero.anim_frame > 7.0f) {
                    hero.speed_target = hero.attack_speed_scale * 0.09f;
                } else {
                    hero.speed_target = hero.attack_speed_scale * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((hero.anim_changing != 0) || (hero.anim_frame < 12.0f)) {
                hero.speed_target = hero.attack_speed_scale * 0.07400001f;
            }
            break;
        }
        approach_float((s32)&hero.anim_rate, 1.0f, 0.2f);
        if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
            if (hero.gravity_mode != 0) {
                aim_yaw_diff = hero_frame_yaw((s32)&hero.attack_dir, 0);
            } else {
                aim_yaw_diff = angle_sub(hero.attack_target_yaw, hero.rot.z);
            }
            lunge_scale = fabs_asm(aim_yaw_diff);
            if ((strike_row->state == 1) && (aim_yaw_diff > 0.0f)) {
                hero.anim_rate = 1.0f / (lunge_scale + 1.0f);
            }
            hero.move_angle = hero.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            auto_aim = 1;
            if ((strike_row->state == 1) && (hero.anim_changing == 0) && (hero.anim_frame > 7.0f)) {
                auto_aim = 0;
            }
            if (auto_aim != 0) {
                hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (hero.heading_locked != 0) {
            if (hero.gravity_mode != 0) {
                hero_velocity_set_direction((s32)&hero.attack_dir);
            } else {
                hero_velocity_along(hero.attack_target_yaw);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        approach_float((s32)&hero.speed, 0.0f, 0.0096f);
        if (level_custom_gravity != 0) {
            vec_set_length((s32)&hero.intended_vel, (s32)(hero.unk_BB0), hero.speed);
            if (hero.ground_clearance > 0.0f) {
                hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            } else {
                hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0f);
            }
            vec_scale((s32)&hero.move_dir, (s32)&hero.move_dir + 0xA20, -1.0f);
        } else {
            hero.intended_vel.x = fast_cos(hero.pushback_yaw) * hero.speed;
            hero.intended_vel.y = fast_sin(hero.pushback_yaw) * hero.speed;
            if (hero.ground_clearance > 0.0f) {
                hero.intended_vel.z = hero.resolved_velocity.z - 0.010000001f;
            } else {
                hero.intended_vel.z = 0.0f;
            }
            hero.move_angle = angle_add(hero.pushback_yaw, 3.1415927f);
        }
        hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        break;
    case 0x22:
        hero.speed_target = 0.0f;
        if (hero.heading_locked != 0) {
            hero.move_angle = hero.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.3385939f);
        } else {
            hero_auto_aim(11.0f, 0.87266463f, -1.0f);
        }
        hero_approach_speed(0.012f, 0.014f);
        hero_velocity_along(99999.0f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.0216f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    /* Walk, and wading (0x75). */
    case 0x2:
    case 0x75:
        {
        s32 splashing;
        f32 slope_speed_target;
        f32 stick_angle;
        f32 accel_scale;
        f32 speed_cap;
        f32 walk_brake;
        f32 turn_left_abs;
        f32 turn_left_size;
        f32 skid_factor;
        f32 turn_factor;
        f32 walk_accel;
        splashing = 0;
        if ((hero.in_puddle != 0) && (hero.water_depth < 0.25f)) {
            splashing = 1;
        }
        if ((hero.wading != 0) || (splashing != 0)) {
            if (hero.speed_own_b > 0.020000001f) {
                hero_water_wake(0, 2);
            }
            if (hero.speed_own_b > 0.010000001f) {
                hero_water_drops(2, 4);
            }
            hero_spawn_motion_particles(5, 2, 0);
        }
        if (!((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (hero.speed_own_b < 0.034f) {
                hero.run_turning = 1;
                if (fabs_asm(hero.turn_left) > 2.0943952f) {
                    if (hero.stick_mag == 1.0f) {
                        hero.skid = 1;
                    }
                }
            }
            stick_angle = pad_stick_angle_back(1, 0);
            if (angle_between(stick_angle, pad_stick_angle_back(7, 0)) > 1.9198622f) {
                if (fabs_asm(hero.turn_left) > 1.2217305f) {
                    if (hero.stick_mag == 1.0f) {
                        hero.skid = 1;
                        hero.run_turning = 1;
                    }
                }
            }
            if (fabs_asm(hero.turn_left) < 0.08726646f) {
                hero.run_turning = 0;
            }
        }
        if ((hero.idle_time < 2) && (fabs_asm(hero.turn_left) > 1.5707964f) && (hero.lockon_strafe_back != 0)) {
            hero.skid = 1;
            hero.run_turning = 1;
        }
        if ((hero.skid != 0) && (fabs_asm(hero.turn_left) < 0.06981317f)) {
            hero.skid = 0;
        }
        if (hero.stick_mag < 0.2f) {
            if (hero.release_flag != 0) {
                hero.skid = 1;
            }
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.run_dir);
            hero.move_angle = hero.run_yaw;
            hero.speed_target = 0.0f;
        } else {
            hero_walk_target();
            if ((hero_item_in_slot(0) == 9) && ((hero.stick_length == 1.0f) || (hero.release_flag != 0)) && (hero.firing_held == 0)) {
                *(vu0_q *)(&*(vu0_q *)&hero.run_dir) = *(vu0_q *)(&*(vu0_q *)&hero.move_dir);
                hero.run_yaw = hero.move_angle;
                hero.release_flag = 1;
            } else {
                *(vu0_q *)(&*(vu0_q *)&hero.run_dir) = *(vu0_q *)(&*(vu0_q *)&hero.facing_dir);
                hero.run_yaw = hero.rot.z;
            }
        }
        if (hero.impulse_speed > 0.0f) {
            hero_push_decay(0.7f, 0.0f);
            (*(vu0_q*)point) = *(vu0_q *)&hero.move_impulse;
            slope_speed_target = hero.speed_target + hero_forward_dot((s32)point);
            hero.speed_target = slope_speed_target;
            if (slope_speed_target < 0.014f) {
                hero.speed_target = 0.014f;
            }
            qzero((vu0_v4 *)&hero.move_impulse);
        }
        accel_scale = 1.0f;
        if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            hero.lockon_strafe_heading = hero.rot.z;
            *(vu0_q *)(&*(vu0_q *)&hero.lockon_strafe_heading_vec) = *(vu0_q *)(&*(vu0_q *)&hero.facing_dir);
            if ((hero.substate == 1) && (hero.skid == 0) && (hero.firing_held == 0)) {
                hero_turn_towards(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                turn_left_abs = fabs_asm(hero.turn_left);
                if (((hero.stick_mag < 0.9f) || ((hero.firing_held != 0) && (hero.skid == 0))) && (turn_left_abs > 0.7853982f)) {
                    accel_scale = 0.0f;
                }
                hero_walk_turn();
            }
        }
        hero_body_twist();
        hero_back_clank_sway();
        if (hero.skid != 0) {
            speed_cap = 0.12340001f - fabs_asm(hero.turn_left) * 0.11000001f / 3.1415927f;
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < hero.speed_target) {
                hero.speed_target = speed_cap;
            }
        }
        walk_accel = accel_scale * 0.014800001f;
        walk_brake = 0.012f;
        if (hero.skid != 0) {
            skid_factor = 2.6179938f - hero.turn_left;
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            walk_brake = 0.0068000006f;
            hero.speed_target = hero.speed_target * skid_factor;
        }
        turn_left_size = fabs_asm(hero.turn_left);
        if ((hero.stick_mag < 0.75f) && (turn_left_size > 0.61086524f)) {
            turn_factor = 1.0f - turn_left_size * 0.4f;
            if (turn_factor < 0.0f) {
                turn_factor = 0.0f;
            }
            hero.speed_target = hero.speed_target * turn_factor;
        }
        hero_approach_speed(walk_accel, walk_brake);
        if ((hero.run_turning != 0) || (hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            if (hero.gravity_mode == 0) {
                if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                    hero_velocity_along(hero.lockon_strafe_heading);
                } else {
                    hero_velocity_along(hero.move_angle);
                }
            } else if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_set_direction((s32) (&hero.lockon_strafe_heading_vec));
            } else {
                hero_velocity_set_direction((s32) (&hero.move_dir));
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide(0);
        if (hero.unk_214 != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        break;
    case 0x80:
        {
        f32 tilt;
        s32 state_time;
        s32 ramp_frames;
        s32 touched_count;
        s32 i80;
        f32 lean;
        hero_loop_sound_start(4, (s32) hero.body_moby, 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move(1.0f, 0);
        hero.speed_target = 0.23000002f;
        hero_stick_ease((s32)point, (s32) (hero.unk_970), 0.24480002f);
        tilt = hero.stick_mag * 0.024434611f * point[0];
        if ((level_custom_gravity == 0) && (hero.state_timer < 0x32)) {
            hero.speed_target = 0.6f;
        }
        state_time = hero.state_timer;
        ramp_frames = 0x2A;
        if (state_time < ramp_frames) {
            tilt *= (f32)state_time / (f32)ramp_frames;
        }
        if ((state_time >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            hero.unk_984 = 1;
        }
        if (hero.stick_mag > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(vu0_q *)(work_vec) = *(vu0_q *)(&*(vu0_q *)&hero.ground_point);
            hero_raise_along_up((s32)work_vec, (s32)work_vec, 0.17f);
            vec_spring((s32) (&hero.pos), (s32)work_vec, (s32) (hero.unk_980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (&hero.pos.z), (s32) (hero.unk_980), hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)work_vec, (s32)&hero.vel, 3.0f);
        vec_add_ab((vu0_v4 *)work_vec, (vu0_v4 *)work_vec, (vu0_v4 *)&hero.pickup_point);
        touched_count = ball_damage((s32)work_vec, 0, 0.57f, (s32) hero.body_moby, 0);
        if (touched_count != 0) {
            vec_scale((s32)offset_vec, (s32)&hero.vel, 7.0f);
            for (i80 = 0; i80 < touched_count; i80++) {
                if (moby_is_class_500_to_540(((s32 *)ball_touched_mobys)[i80]) != 0) {
                    damage_queue_add(((s32 *)ball_touched_mobys)[i80], (s32) hero.body_moby, 0x10000, (s32) (&hero.pos), (s32)offset_vec, 1.0f);
                }
            }
        }
        hero_root_spring_set_gains(0.024480002f, 0.43200004f);
        hero_chest_spring_set_gains(0.036000002f, 0.43200004f);
        hero_neck_spring_set_gains(0.0432f, 0.38880002f);
        lean = tilt * 27.0f;
        if (lean > 1.7f) {
            lean = 1.7f;
        } else if (lean < -1.7f) {
            lean = -1.7f;
        }
        hero_joint_springs[0].targets.x = -lean;
        hero_joint_springs[3].targets.z = lean * 0.5f;
        hero_joint_springs[2].targets.z = lean * 0.5f;
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (hero.gravity_mode != 2) {
            StepAngleTowardTarget((s32)&hero.rot.y, 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.ledge_hang, (vu0_v4 *)&hero.pos);
        vec_clamp_length((s32)&hero.intended_vel, 0.080000006f);
        approach_float((s32)&hero.ledge_smoothed_z, hero.pos.z, 0.060000002f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.ledge_hang, (vu0_v4 *)&hero.pos);
        vec_clamp_length((s32)&hero.intended_vel, 0.034f);
        approach_float((s32)&hero.ledge_smoothed_z, hero.pos.z, 0.060000002f);
        }
        break;
    /* Probably the ledge shimmy left and right: the step is taken sideways along the ledge, and
       only if a ledge is found there too. */
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((vu0_v4 *)hang_to_lip, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.state == 0x19) {
            vec3_cross((s32)side_vec, (s32)&hero.down, (s32)hang_to_lip);
        } else {
            vec3_cross((s32)side_vec, (s32)hang_to_lip, (s32)&hero.down);
        }
        vec_set_length((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((vu0_v4 *)side_point, (vu0_v4 *)&hero.pos, (vu0_v4 *)side_vec);
        if (hero_detect_ledge((s32)&hero.pos, (s32)&hero.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)side_point, (s32)&hero.rot, (s32)point) != 0) {
            vec_sub_ba((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)point, (vu0_v4 *)&hero.pos);
            vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero_shimmy_19_step_table_aquatos[(s32)hero.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        hero_walk_target();
        if (hero.land_lockout == 0) {
            hero_l08_state_movement();
        }
        hero_body_twist();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero.fall_gravity);
        if (hero_up_component((s32)&hero.intended_vel) < -1.0000001f) {
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, -1.0000001f);
        }
        break;
    case 0x79:
        hero.no_firing = 1;
        approach_float((s32)&hero.fatal_fall_roll_rate, hero.fatal_fall_roll_target, 0.0034906587f);
        approach_float((s32)&hero.fatal_fall_pitch_rate, hero.fatal_fall_pitch_target, 0.0034906587f);
        hero_rotate_about_centre(hero.fatal_fall_roll_rate, hero.fatal_fall_pitch_rate, 0.0f);
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.88f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero.fall_gravity);
        if (hero_up_component((s32)&hero.intended_vel) < -1.0000001f) {
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, -1.0000001f);
        }
        break;
    /* Glide: a spring pulls the up speed towards a steady sink rate. */
    case 0x8:
        {
        f32 glide_speed;
        f32 sink_ratio;
        f32 sink_override;
        f32 glide_up_speed;
        if (hero_item_in_slot(3) == 2) {
            s32 heli_sound_slot = hero.effect;
            if (heli_sound_slot != -1) {
                struct SoundSlot *sound_entry = (struct SoundSlot *)((u8 *)sound_slots_base + (heli_sound_slot << 7));
                if ((sound_entry->owner == hero.body_moby) && (sound_entry->state != 0)) {
                    sound_stop(heli_sound_slot);
                }
            }
            hero.effect = -1;
            hero_loop_sound_start(3, (s32) *(void **)&hero.body_moby, 2);
        } else {
            s32 pack_sound_slot = hero.pack_sound_slot;
            if (pack_sound_slot != -1) {
                struct SoundSlot *sound_entry = (struct SoundSlot *)((u8 *)sound_slots_base + (pack_sound_slot << 7));
                if ((sound_entry->owner == hero.body_moby) && (sound_entry->state != 0)) {
                    sound_stop(pack_sound_slot);
                }
            }
            hero.pack_sound_slot = -1;
            hero_loop_sound_start(4, (s32) *(void **)&hero.body_moby, 0xD);
        }
        glide_speed = 0.060000002f;
        if (hero.item_slots[3].item == 3) {
            glide_speed = 0.10000001f;
        }
        sink_override = hero.sink_override;
        sink_ratio = 0.72f;
        if (sink_override != 0.0f) {
            sink_ratio = sink_override;
        }
        glide_up_speed = hero_up_component((s32)&hero.intended_vel);
        hero_stick_move(glide_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel);
        game_spring((s32)&glide_up_speed, (s32)hero.unk_A18, -glide_speed * sink_ratio, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, -glide_up_speed);
        if (hero.pos.z < hero.smoothed_ground_z) {
            approach_float((s32)&hero.smoothed_ground_z, hero.pos.z, 0.080000006f);
        }
        hero_detect_wall();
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
        s32 jump_push_frames;
        s32 jump_frames;
        s32 jump_state;
        f32 saved_speed;
        f32 water_jump_frame;
        f32 horizontal_speed;
        s32 hit_count;
        s32 i7;
        if ((hero.state == 0x1B) && (hero.pack_moves_locked == 0) && (hero.item_slots[3].item == 3)) {
            if (anim_frame_crossed(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((hero.strafe_flag_wade2 != 0) && (hero.strafe_flag_wade != 0)) {
            hero.speed_target = hero.speed;
        } else if (hero.state == 0x69) {
            hero.speed_target = hero.speed;
            if ((hero.landed_frames != 0) && (hero.speed > 0.12340001f)) {
                hero.speed_target = 0.12340001f;
            }
        } else {
            if (hero.landed_frames != 0) {
                hero_stick_move(0.12340001f, 0);
            }
            hero_stick_move(hero.jump_air_max, 0);
        }
        if (hero.state == 0x12) {
            if (hero.state_timer == 0x11) {
                hero_water_splash(3, 0x10, 1);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, 0.35f);
                }
            }
            water_jump_frame = hero.anim_frame;
            if ((water_jump_frame >= 4.0f) && (water_jump_frame <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        jump_push_frames = hero.jump_push_frames;
        jump_frames = hero.state_timer;
        if (jump_frames == jump_push_frames) {
            *(vu0_q *)(&*(vu0_q *)&hero.takeoff_pos) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
        }
        if ((hero.landed_frames != 0) || ((jump_frames < jump_push_frames) && (jump_state = hero.state, (jump_state != 0xB)) && (jump_state != 0x10) && (jump_state != 0xC) && (jump_state != 0x11) && (jump_state != 0x1B) && (jump_state != 0x48))) {
            if (hero.body_kind != 5) {
                hero_turn_towards(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_speed = hero.speed;
            if (hero.landed_frames >= 2) {
                hero.speed = saved_speed * 0.4f;
            }
            if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(hero.lockon_strafe_heading);
            } else {
                hero_velocity_along(99999.0f);
            }
            hero.speed = saved_speed;
            if (hero.landed_frames != 1) {
                hero_approach_speed(hero.jump_air_accel, hero.jump_air_decel);
            }
            if (hero.landed_frames != 0) {
                if (hero_pad->hands_off_stick != 0) {
                    if (hero.on_no_walk_moby != 0) {
                        hero.speed = 0.0f;
                    }
                }
                if (hero.landed_frames != 0) {
                    hero_decay_residual(hero.jump_air_decel);
                }
            }
            hero_push_decay(0.5f, 0.040000003f);
            if (hero.state == 9) {
                s32 run_jump_frames = hero.state_timer;
                if (run_jump_frames < (hero.jump_push_frames + 3)) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) run_jump_frames * 0.0064000003f);
                }
            }
            if (hero.state == 0xA) {
                s32 long_jump_frames = hero.state_timer;
                if (long_jump_frames < 0x1C) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) long_jump_frames * 0.021200001f);
                }
            }
            if ((hero.state_timer < 8) && (hero.stick_mag > 0.2f)) {
                *(vu0_q *)(point) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
                hero_offset_up((s32)point, (s32)point, 0.5f);
                hero_offset_forward((s32)work_vec, (s32)point, 0.95f);
                if (coll_line((s32)point, (s32)work_vec, 4, (s32) *(void **)&hero.body_moby, 0) != 0) {
                    hero.jump_blocked_ahead = 1;
                }
            }
        } else {
            hero_l08_state_movement();
            if (hero.state == 0x12) {
                horizontal_speed = vec_length_xy((s32)&hero.intended_vel);
                if (horizontal_speed > 0.07400001f) {
                    horizontal_speed = 0.07400001f;
                }
                set_vector_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, horizontal_speed);
            }
        }
        {
        f32 a338 = hero.ground_z;
        f32 a460 = hero.smoothed_ground_z;
        if (a460 < a338) {
            f32 n460 = a460 + 0.120000005f;
            hero.smoothed_ground_z = n460;
            if (a338 < n460) {
                hero.smoothed_ground_z = a338;
            }
        }
        }
        {
        f32 pos_z = hero.pos.z;
        if (pos_z < hero.smoothed_ground_z) {
            hero.smoothed_ground_z = pos_z;
        }
        }
        if ((hero.jump_push_frames < hero.state_timer) && (hero_up_component((s32)&hero.intended_vel) < 0.001f) && ((hero.velocity_keys_active == 0) || (hero.state_timer > hero.velocity_keys_end_frame)) && ((hero.state != 0xE) || (hero.state_timer >= 0xF))) {
            f32 apex_gravity = hero.jump_apex_gravity;
            hero.past_jump_apex = 1;
            if (apex_gravity != 0.0f) {
                hero.air_gravity = apex_gravity;
            }
        }
        if (hero.body_kind == 0) {
            hero_body_twist();
        }
        if (hero.body_kind == 1) {
            hero_body_twist_clank();
        }
        jump_state = hero.state;
        if ((jump_state == 0x10) || (jump_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xB) ? 0 : 2);
            }
        }
        if (hero.state == 0x86) {
            update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xC) ? 0 : 2);
        }
        if ((hero.state == 0x10) && (hero.state_timer >= 8) && (hero.anim_frame < 28.0f)) {
            hero_point_local((s32)point, 1, 0.8f, 0.0f, 0.3f);
            hit_count = ball_damage((s32)point, 0, 0.9f, (s32) *(void **)&hero.body_moby, 0);
            if (hit_count != 0) {
                vec_scale((s32)work_vec, (s32)&hero.vel, 7.0f);
                for (i7 = 0; i7 < hit_count; i7++) {
                    if (moby_is_class_500_to_540(((s32 *)ball_touched_mobys)[i7]) != 0) {
                        damage_queue_add(((s32 *)ball_touched_mobys)[i7], (s32) hero.body_moby, 0x10000, (s32)&hero.pos, (s32)work_vec, 1.0f);
                    }
                }
            }
        }
        hero_jump_vertical();
        hero_detect_wall();
        }
        break;
    case 0x16:
    case 0xB1:
        {
        f32 knockback_speed;
        f32 knockback_decel;
        knockback_speed = hero_frame_length_xy((s32)&hero.intended_vel);
        knockback_decel = 0.0016000001f;
        if ((hero.air_frames == 0) && (hero.state_timer >= 9)) {
            knockback_decel = 0.004f;
        }
        knockback_speed = knockback_speed - knockback_decel;
        if (knockback_speed < 0.0f) {
            knockback_speed = 0.0f;
        }
        if (hero.walk_slow_flag != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, knockback_speed);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.004f);
        }
        break;
    case 0x91:
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.air_frames != 0) {
            hero.intended_vel.z = -0.46000004f;
        }
        break;
    case 0x66:
        {
        f32 goal_distance;
        f32 goal_accel_scale;
        s32 near_count;
        s32 i66;
        struct Moby *near_moby;
        vec_sub_ab((vu0_v4 *)point, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        hero.move_angle = fast_atan2(point[0], point[1]);
        if (level_custom_gravity != 0) {
            goal_distance = vec_length((s32)point);
        } else {
            goal_distance = vec_length_xy((s32)point);
        }
        if (goal_distance > 0.3f) {
            if (level_custom_gravity != 0) {
                struct Hero *hero_gravity = (struct Hero *)((s8 *)&hero);
                hero_gravity->stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&hero_gravity->move_dir.x) = *(vu0_q *)(&*(vu0_q *)&hero_gravity->pose_target_dir);
                hero_gravity->speed_target = goal_distance;
                if (goal_distance < hero_walk_tunables[2]) {
                    hero_gravity->speed_target = hero_walk_tunables[1] * 0.020000001f;
                } else {
                    hero_gravity->speed_target = hero_walk_tunables[5] * 0.020000001f;
                }
            } else {
                struct Hero *hero_flat = (struct Hero *)((s8 *)&hero);
                hero_flat->stick_mag = 1.0f;
                hero_flat->move_angle = fast_atan2(point[0], point[1]);
                hero_flat->speed_target = goal_distance;
                if (goal_distance < hero_walk_tunables[2]) {
                    hero_flat->speed_target = hero_walk_tunables[1] * 0.020000001f;
                } else {
                    hero_flat->speed_target = hero_walk_tunables[5] * 0.020000001f;
                }
            }
            if (hero.body_kind == 1) {
                hero.speed_target = 0.018000001f;
            }
        } else {
            if (level_custom_gravity != 0) {
                hero.stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.pose_target_dir);
                hero.speed_target = 0.0f;
            } else {
                hero.stick_mag = 1.0f;
                hero.move_angle = hero.pose_target_yaw;
                hero.speed_target = 0.0f;
            }
        }
        goal_accel_scale = 1.0f;
        if (hero.body_kind == 3) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.16406097f);
        } else if (hero.body_kind == 1) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.15707964f);
        } else if (hero.body_kind == 0) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.15707964f);
        }
        if (hero.body_kind == 0) {
            hero_body_twist();
        }
        hero_approach_speed(goal_accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)&hero.move_dir);
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero.body_kind == 0) {
            hero_wall_slide(0);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        *(vu0_q *)work_vec = *(vu0_q *)(&*(vu0_q *)&hero.pickup_point);
        near_count = ball_damage((s32)work_vec, 0, hero.radius + 0.2f, (s32) *(void **)&hero.body_moby, 0);
        for (i66 = 0; i66 < near_count; i66++) {
            near_moby = ((void **)ball_touched_mobys)[i66];
            if ((near_moby != 0) && (near_moby->oclass == 0xCB)) {
                damage_queue_add((s32)near_moby, (s32) hero.body_moby, 0x10000, (s32)&hero.pickup_point, (s32)spark_zero_velocity, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((vu0_v4 *)point, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        if (vec3_dot((s32)point, (s32)&hero.momentum) < 0.0f) {
            qzero((vu0_v4 *)&hero.momentum);
        }
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.0108f);
        hero_wall_slide(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x68:
        qzero((vu0_v4 *)&hero.intended_vel);
        hero.speed = 0;
        hero_velocity_along(99999.0f);
        if (hero.body_kind == 0) {
            hero_wall_slide(0);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_wall_slide(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x4D:
        {
        struct HeroAttackAnimTable *move_row;
        s32 lunge_target;
        f32 lunge_distance;
        s32 hand_point;
        f32 lunge_speed;
        lunge_target = hero.melee_target;
        move_row = &hero_attack_anim_table_aquatos[hero.attack_record];
        hero.speed_target = 0.0f;
        lunge_speed = 0.09f;
        if (lunge_target != 0) {
            lunge_distance = vec_distance_xy((s32)&hero.pos, lunge_target + 0x10);
            if (lunge_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (lunge_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (move_row->state == 0) {
            if (hero.anim_frame < 7.5f) {
                hero.speed_target = lunge_speed;
            }
        } else if (move_row->state == 1) {
            if (hero.anim_frame < 7.5f) {
                hero.speed_target = lunge_speed;
            }
        }
        if ((hero.anim_changing == 0) && ((f32)move_row->unk_1C <= hero.anim_frame) && (hero.anim_frame <= (f32)move_row->unk_20)) {
            hand_point = 2;
            if (move_row->state == 1) {
                hand_point = 0;
            }
            moby_point_position((s32)*(void **)&hero.body_moby, hand_point, (s32)work_vec);
            moby_point_position((s32)*(void **)&hero.body_moby, hand_point | 1, (s32)offset_vec);
            vec_add_ab((vu0_v4 *)point, (vu0_v4 *)work_vec, (vu0_v4 *)offset_vec);
            vec_scale((s32)point, (s32)point, 0.5f);
            ball_damage_pushed((s32)*(void **)&hero.body_moby, 0.25f, (s32)point, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        approach_float((s32)&hero.anim_rate, 1.0f, 0.2f);
        if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
            hero.move_angle = hero.attack_target_yaw;
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            hero_auto_aim(3.0f, 0.7853982f, 0.7853982f);
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (hero.heading_locked != 0) {
            if (hero.gravity_mode == 2) {
                hero_velocity_set_direction((s32)&hero.attack_dir);
            } else {
                hero_velocity_along(hero.attack_target_yaw);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero.air_frames != 0) {
            hero.intended_vel.z = hero.vel.z - 0.010000001f;
            hero_slide_off_steep_surface();
        } else {
            hero.intended_vel.z = hero.intended_vel.z - 0.0216f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move(0.040000003f, 0);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.19896755f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.028800003f);
        break;
    case 0x4E:
    case 0x7B:
        hero.move_angle = hero.downhill_yaw;
        hero.speed_target = 0.11000001f;
        hero_velocity_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x4F:
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0048f);
        break;
    case 0x41:
        hero_stick_move(0.06600001f, 0);
        if (hero.land_lockout == 0) {
            hero_l08_state_movement();
        }
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0048f);
        if (hero.intended_vel.z < -0.20000002f) {
            hero.intended_vel.z = -0.20000002f;
        }
        break;
    case 0x44:
        if (hero.intended_vel.z > 0.0f) {
            hero_rotate_about_centre(0.0f, 0.25132743f, 0.0f);
        }
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.008f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 turn_gain;
        f32 turn_cap;
        f32 stick_angle_now;
        f32 skid_speed_cap;
        hero_stick_move(0.06600001f, 0);
        turn_cap = 0.19896755f;
        turn_gain = 0.04752f;
        if (hero.skid != 0) {
            turn_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        hero_turn_towards(0, turn_gain, 0.21600002f, turn_cap);
        hero_approach_speed(0.014800001f, 0.012f);
        if (hero.speed_own_b < 0.014f) {
            hero.run_turning = 1;
            if ((fabs_asm(hero.turn_left) > 1.7453293f) && (hero.stick_mag > 0.8f)) {
                hero.skid = 1;
            }
        }
        stick_angle_now = pad_stick_angle_back(0, 0);
        if (angle_between(stick_angle_now, pad_stick_angle_back(2, 0)) > 2.6179938f) {
            if ((fabs_asm(hero.turn_left) > 1.2217305f) && (hero.stick_mag > 0.8f)) {
                hero.skid = 1;
                hero.run_turning = 1;
            }
        }
        if (fabs_asm(hero.turn_left) < 0.08726646f) {
            hero.run_turning = 0;
        }
        if (hero.skid != 0) {
            if (fabs_asm(hero.turn_left) < 0.06981317f) {
                hero.skid = 0;
            }
            if (hero.skid != 0) {
                skid_speed_cap = 0.06600001f - fabs_asm(hero.turn_left) * 0.080000006f / 3.1415927f;
                if (skid_speed_cap < 0.0f) {
                    skid_speed_cap = 0.0f;
                }
                if (skid_speed_cap < hero.speed_target) {
                    hero.speed_target = skid_speed_cap;
                }
            }
        }
        if (hero.run_turning != 0) {
            hero_velocity_along(hero.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        break;
    case 0x42:
        {
        f32 slide_speed;
        slide_speed = vec_length_xy((s32)&hero.intended_vel);
        if (hero.air_frames != 0) {
            slide_speed *= 0.94f;
        } else {
            slide_speed *= 0.76f;
        }
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, slide_speed);
        hero.intended_vel.z = 0;
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        hero.anim_rate = 1.3f;
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((vu0_v4 *)hang_to_lip, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.state == 0x49) {
            vec3_cross((s32)side_vec, (s32)&hero.down, (s32)hang_to_lip);
        } else {
            vec3_cross((s32)side_vec, (s32)hang_to_lip, (s32)&hero.down);
        }
        vec_set_length((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((vu0_v4 *)side_point, (vu0_v4 *)&hero.pos, (vu0_v4 *)side_vec);
        if (hero_detect_ledge((s32)&hero.pos, (s32)&hero.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)side_point, (s32)&hero.rot, (s32)point) != 0) {
            vec_sub_ba((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)point, (vu0_v4 *)&hero.pos);
            vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero_shimmy_49_step_table_aquatos[(s32)hero.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        hero_wall_slide(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x57:
        hero.move_angle = hero.downhill_yaw;
        hero.speed_target = 0.11000001f;
        hero_velocity_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x58:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    case 0x53:
        hero_stick_move(0.10000001f, 0);
        if (hero.land_lockout == 0) {
            hero_l08_state_movement();
        }
        if (hero.stuck_frames >= 0x12) {
            ball_damage_pushed((s32)*(void **)&hero.body_moby, 1.0f, (s32)&hero.pos, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.008400001f);
        if (hero.intended_vel.z < -0.3f) {
            hero.intended_vel.z = -0.3f;
        }
        break;
    case 0x52:
        {
        f32 turn_amount;
        f32 accel_factor;
        f32 stick_factor;
        turn_amount = angle_between(hero.rot.z, hero.move_angle);
        hero_stick_move(0.10000001f, 0);
        if (hero.speed_target < 0.055000007f) {
            hero.speed_target = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_amount * 0.3f;
        stick_factor = hero.stick_mag + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        hero_turn_towards(0, stick_factor * 0.050400004f, 0.14400001f, stick_factor * 0.16406097f);
        hero_approach_speed(accel_factor * 0.014800001f, 0.012f);
        if ((hero.run_turning != 0) && (hero.gravity_boots_on == 0)) {
            hero_velocity_along(hero.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        break;
    case 0x55:
        {
        f32 coast_speed;
        coast_speed = vec_length_xy((s32)&hero.intended_vel);
        if (hero.air_frames != 0) {
            coast_speed *= 0.98800004f;
        } else {
            coast_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, coast_speed);
        hero.intended_vel.z = 0;
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.004f);
        }
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    }
    if (substate_before != hero.substate) {
        hero.substate_frames = 0;
    }
    if (sequence_before != (body_moby_before->cur_seq)) {
        hero.anim_frames_played = 0;
    }
}
/* localdecomp:end func_L08_004D6580 */
