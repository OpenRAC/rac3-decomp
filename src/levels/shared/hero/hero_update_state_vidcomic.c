#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/pad.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/florana_records.h"
#include "structs/sound.h"
#include "structs/hero_types.h"
#include "pvars/shared_hero.h"
#include "structs/globals_camera.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L30_004C4318 */
extern s32 ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_state_movement_vidcomic(void);
extern void hero_burn_particles(void);
extern struct Pad *hero_pad;
extern u8 item_weapon_rows[];
extern ItemDef weapon_table_vidcomic[];
extern u8 sound_slots_base[];
extern struct Hero hero;
extern char hero_intended_velocity[];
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
extern struct CameraTransform camera_transform_vidcomic[];
extern u8 camera_yaw_vidcomic[];
extern u8 coll_hit_mobys_vidcomic[];
extern struct HeroJointSpring hero_joint_springs[];
extern struct HeroAttackRow hero_attack_rows[];
extern u8 hero_swim_stroke_curve[];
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
extern void particle_spawn_fading_puff(s32, s32, f32);
extern void hero_hands_point(s32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_spark(s32, s32, s32, f32, f32);
extern s32 spline_nearest(s32, s32, s32, s32, s32, f32, s32, f32, f32);
extern s32 spline_advance(s32, s32, s32, s32, f32, s32);
extern s32 step_index(s32, s32, s32, s32);
extern void hero_sink_smoke(void);
extern void hero_ground_move(void);
extern void *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void matrix_from_angles(s32, s32);
extern void matrix_transpose_rotation(s32, s32);
extern void vec4_transform(s32, s32, s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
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
extern void hero_change_state_vidcomic(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);

extern void hero_strafe_walk(void);
extern s32 anim_frame_crossed(f32);
extern s32 pad_button_for(s32, s32);
extern void hero_stick_move_vidcomic(f32, s32);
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
extern void hero_air_steer(f32);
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
extern void hero_point_local(s32, f32, f32, f32, s32);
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
extern f32 hero_state49_sidestep_frame_speeds_vidcomic[];
extern f32 hero_state66_pull_params_vidcomic[] __attribute__((section(".sdata")));
extern s32 zero_vector[2];
extern f32 vec3_dot(s32, s32);

extern f32 hero_ledge_shimmy_frame_speeds[];
extern s32 hero_l30_idle_sequence(s32);
extern void hero_wall_slide_vidcomic(s32);

extern f32 vidcomic_climb_speed;
__asm__(".extern D_L30_001DBC4C, 4");
extern void vidcomic_melee_lunge(void);
extern void vidcomic_melee_hit(void);
extern void vidcomic_hero_overhead_point(s32);
extern void vidcomic_start_swing(void);
extern s32 hero_wall_probe(f32, f32, f32 *);
#include "vu0.h"


/*
 * The vidcomic levels' copy of hero_update_state (`hero_update_state`): one frame of the hero's
 * movement, switched on his state (hero +0x25C4), setting his turn, speed, velocity, animation and
 * effects, with extra states 0x9A-0xAE for these levels. At the end it clears the timers if the
 * value or his animation sequence changed. The three other sites build as before, because there
 * the float is ready before the hero pointer the lw needs.
 */
void hero_update_state_vidcomic(void) {
    f32 scratch_a[4] __attribute__((aligned(16)));
    f32 scratch_b[4] __attribute__((aligned(16)));
    f32 scratch_c[4] __attribute__((aligned(16)));
    f32 scratch_d[4] __attribute__((aligned(16)));
    f32 scratch_block[16] __attribute__((aligned(16)));
    s32 min_value;
    s32 speed_limit;

    s32 start_substate;
    s32 start_sequence;
    f32 turn_anim_rate;
    f32 decel_factor;
    f32 target_pitch;
    f32 stop_frames;
    f32 decel;
    s32 turn_sequence;
    s32 velocity;
    u32 state;
    u32 state_now;
    u8 sequence;
    struct Moby *anim_moby;
    struct Moby *ratchet_moby;

    start_substate = hero.substate;
    ratchet_moby = hero.body_moby;
    start_sequence = (s32) (ratchet_moby->cur_seq);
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
        if (hero.strafe_flag_wade != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.040000003f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        state = hero.state;
        if ((state == 1) || (state == 0x1D)) {
            if (hero.look_cam_ready != 0) {
                (*(vu0_q*)scratch_a) = 0;
                scratch_a[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)((s8 *)&hero)) + 0x190), (s32)((vu0_q*)scratch_a), (s32)&camera_yaw_vidcomic[0x368]);
                hero.move_angle = ((struct Hero *)camera_yaw_vidcomic)->facing_dir.x;
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((hero.hold_type != 0) && (hero.state_timer == 100)) {
                    if (usage_records[18].count < 0xFFFF) {
                        usage_records[18].count++;
                    }
                    min_value = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (usage_records[18].maximum < min_value) {
                        usage_records[18].maximum = min_value;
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
            state_now = hero.state;
            hero.speed_target = 0.0f;
            if (state_now == 3) {
                decel_factor = hero.move_slope + 1.0f;
                if (decel_factor > 1.0f) {
                    decel_factor = 1.0f;
                }
                anim_moby = hero.body_moby;
                decel = decel_factor * 0.0108f;
                hero.decel = decel;
                if ((anim_moby->prev_seq) == (anim_moby->cur_seq)) {
                    stop_frames = hero.speed_own_b / decel;
                    if ((stop_frames > 4.0f) && ((f32) (anim_moby->cur_key) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (hero.anim_rate > 1.1f) {
                            hero.anim_rate = 1.1f;
                        }
                    } else if ((f32) hero.body_moby->cur_key > 6.5f) {
                        hero.anim_rate = 1.0f;
                    }
                }
            } else if (state_now == 4) {
                decel = 0.0108f;
                if (hero.strafe_flag_wade != 0) {
                    decel = 0.00068000006f;
                }
            } else {
                decel = 0.007080001f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((vu0_v4 *)&hero.intended_vel);
            hero_decay_residual(decel);
            if ((hero.walk_slow_flag != 0) && (gravity_boots_owned[0] != 0)) {
                velocity = (s32)&hero.intended_vel;
                if (hero.ground_clearance > 0.2f) {
                    hero_lower_along_up(velocity, velocity + 0x30, 0.0088f);
                } else {
                    hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
                    if (hero.ground_moby != 0) {
                        *(vu0_q *)(&*(vu0_q *)&hero.pos) = *(vu0_q *)(&*(vu0_q *)&hero.ground_point);
                        hero.ground_clearance = 0.0f;
                        hero.air_frames = 0;
                    }
                }
            } else {
                hero_wall_slide_vidcomic(0);
                if (hero.air_frames == 0) {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0x130, 0.010000001f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
    /* States 0x81 and 0x50: fade in an extra moby of class 0x52A that follows the hero's model,
       while he floats at the surface. */
    case 0x81:
        if (hero.float_moby == 0) {
            hero.float_moby = moby_spawn(0x52A, 0x80);
            if (hero.float_moby == 0) {
                goto end81;
            }
            *(vu0_q *)&hero.float_moby->position = *(vu0_q *)&hero.pos;
            *(vu0_q *)&hero.float_moby->rotation = *(vu0_q *)&hero.rot;
            hero.float_moby->draw_dist = 0x40;
            hero.float_moby->in_view = 1;
            hero.float_moby->update_dist = 0;
            hero.float_moby->opacity = 0;
            hero.float_moby->mode_flags |= 0x800;
            moby_update_bounds(hero.float_moby);
            moby_play_sound(0, 0, hero.float_moby);
            if (hero.float_moby == 0) {
                goto end81;
            }
        }
        hero.float_moby->opacity += 6;
        if (hero.float_moby->opacity > 0x80) {
            hero.float_moby->opacity = 0x80;
        }
        *(vu0_q *)&hero.float_moby->position = *(vu0_q *)&hero.body_moby->position;
        *(vu0_q *)&hero.float_moby->rotation = *(vu0_q *)&hero.body_moby->rotation;
        moby_update_bounds(hero.float_moby);
    end81:
        hero.intended_vel.z = 0;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_surface_float();
        break;
    case 0x50:
        if (hero.float_moby == 0) {
            hero.float_moby = moby_spawn(0x52A, 0x80);
            if (hero.float_moby == 0) {
                goto end50;
            }
            hero.float_moby->scale *= 0.5f;
            *(vu0_q *)&hero.float_moby->position = *(vu0_q *)&hero.pos;
            *(vu0_q *)&hero.float_moby->rotation = *(vu0_q *)&hero.rot;
            hero.float_moby->draw_dist = 0x40;
            hero.float_moby->in_view = 1;
            hero.float_moby->update_dist = 0;
            hero.float_moby->opacity = 0;
            hero.float_moby->mode_flags |= 0x800;
            moby_update_bounds(hero.float_moby);
            moby_play_sound(0, 0, hero.float_moby);
            if (hero.float_moby == 0) {
                goto end50;
            }
        }
        hero.float_moby->opacity += 6;
        if (hero.float_moby->opacity > 0x80) {
            hero.float_moby->opacity = 0x80;
        }
        *(vu0_q *)&hero.float_moby->position = *(vu0_q *)&hero.body_moby->position;
        *(vu0_q *)&hero.float_moby->rotation = *(vu0_q *)&hero.body_moby->rotation;
        moby_update_bounds(hero.float_moby);
    end50:
        hero.intended_vel.z = 0;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_surface_float();
        break;
    /* States 0x32-0x34, probably swimming under water: two buttons pitch him up and down, and he
       gives off bubbles. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 velocity_length;
        f32 button_pressure;
        f32 swim_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 dir_pitch;
        f32 target_roll;
        s32 min_frames;
        s32 max_frames;
        s32 tA2;
        struct Moby *attachment;
        s32 i;
        if (hero.state == 0x34) {
            if (hero.state_timer >= 0x3B) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) *(void **)&hero.body_moby, 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 swim_sound_slot = hero.sound_slot;
            if (swim_sound_slot != -1) {
                struct SoundSlot *voice = (struct SoundSlot *)((u8 *)sound_slots_base + (swim_sound_slot << 7));
                if (voice->owner == hero.body_moby) {
                    if (voice->state != 0) {
                        sound_stop(swim_sound_slot);
                    }
                }
            }
            }
            hero.sound_slot = -1;
        }
        if (hero.splash_effect_timer != 0) {
            s32 effect_count;
            timer_tick_short((s32) (((void*)((s8 *)&hero)) + 0x9CA));
            effect_count = (s32) ((u16) hero.splash_effect_timer << 0x10) >> 0x12;
            hero_spawn_motion_particles((effect_count >= 9) ? 8 : effect_count, 0, 0);
        }
        if ((hero.state == 0x32) && (hero.anim_changing == 0)) {
            f32 swim_frame = hero.anim_frame;
            if (swim_frame > 0.0f) {
                if (swim_frame < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (hero.state == 0x33) {
            if (hero.prev_state == 0x34) {
                s32 surface_frames = hero.state_timer;
                if (surface_frames < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - surface_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate = hero.substate;
        if (substate == 1) {
            s32 kick_frames;
            if (hero.state_timer == substate) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, -0.3f);
                }
                hero.splash_effect_timer = 0x3A;
            }
            kick_frames = hero.swim_dive_time + 1;
            hero.swim_dive_time = kick_frames;
            if (kick_frames >= 0x22) {
                hero.substate = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        target_pitch = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (hero_pad->analog[10] < hero_pad->analog[11]) {
            button_pressure = hero_pad->analog[11];
        } else {
            button_pressure = hero_pad->analog[10];
        }
        pitch_rate_cap += button_pressure * 0.010471976f;
        if (((*(long *)&hero_pad->held & 0xC0) == 0x80) || (hero.substate == 1)) {
            target_pitch = hero_pad->analog[11] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (hero_pad->terminal_id != 0x79) {
                s32 hold_frames_b = hero.swim_hold_square + 1;
                hero.swim_hold_cross = 0;
                target_pitch = (f32) (s16) hold_frames_b * 0.5f / 17.0f + 0.5f;
                hero.swim_hold_square = hold_frames_b;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            if ((hero.substate == 1) && (target_pitch < 0.35f)) {
                target_pitch = 0.35f;
            }
            target_pitch = target_pitch * 1.3613569f;
        } else if (hero_pad->held & 0x40) {
            target_pitch = hero_pad->analog[10] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (hero_pad->terminal_id != 0x79) {
                s32 hold_frames_a = hero.swim_hold_cross + 1;
                hero.swim_hold_square = 0;
                hero.swim_hold_cross = hold_frames_a;
                target_pitch = (f32) (s16) hold_frames_a * 0.5f / 17.0f + 0.5f;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            target_pitch = target_pitch * -1.3613569f;
        } else {
            hero.swim_hold_cross = 0;
            hero.swim_hold_square = 0;
        }
        }
        if (hero_pad->held & 0x40) {
            (u16)hero.jump_button_frames++;
            if (hero_pad->analog[10] > 0.75f) {
                s32 full_press_frames = hero.full_press_frames + 1;
                hero.full_press_frames = full_press_frames;
                if ((s16) full_press_frames >= 0x4C) {
                    if (usage_records[11].count < 0xFFFF) {
                        usage_records[11].count++;
                    }
                }
                min_value = ((s32)play_time_ticks * 5 + 2) / 6;
                if (usage_records[11].maximum < min_value) {
                    usage_records[11].maximum = min_value;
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
            target_pitch = 0.0f;
        }
        old_pitch = hero.rot.y;
        angle_spring((s32) (&hero.rot.y), target_pitch, (s32) (&hero.swim_pitch_rate), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = angle_sub(hero.rot.y, old_pitch);
        hero_stick_move_vidcomic(1.0f, 0);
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
        f32 speed_scale;
        f32 min_scale;
        speed_scale = hero.stick_mag;
        if ((hero_pad->held & 0xC0) || (hero.substate == 1)) {
            if (speed_scale < 1.0f) {
                speed_scale = 1.0f;
            }
        }
        if (hero.stick_mag > 0.15f) {
            min_scale = 0.35f;
            if (hero.state == 0x34) {
                min_scale = 0.4f;
            }
            if (speed_scale < min_scale) {
                speed_scale = min_scale;
            }
        }
        if ((hero.state != 0x34) || !(hero_pad->held & 0xA)) {
            hero.speed_target = hero.speed_target * speed_scale;
        }
        }
        if (timer_tick((s32)&hero.puff_timer) != 0) {
            struct Hero *hero_data = (struct Hero *)((s8 *)&hero);
            moby_point_position((s32) hero.body_moby, 4, (s32)scratch_a);
            (*(vu0_q*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) hero.body_moby->matrix);
            vec_add_ba((vu0_v4 *)scratch_a, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_c);
            *(vu0_q *)(scratch_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((vu0_v4 *)scratch_b, (vu0_v4 *)scratch_b, (vu0_v4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                min_frames = 3;
                max_frames = 9;
            } else {
                min_frames = 0x21;
                max_frames = 0x4B;
            }
            hero_data->puff_timer = rand_int(min_frames, max_frames);
        }
        if (hero.state == 0x34) {
            if (timer_tick_short((s32) (&hero.pack_particle_timer)) != 0) {
                attachment = hero.item_slots[3].moby;
                if (attachment != 0) {
                    if (attachment->oclass == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) attachment, i % 2, (s32)scratch_a);
                            (*(vu0_q*)scratch_c) = 0;
                            scratch_c[0] = -0.15f;
                            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) hero.body_moby->matrix);
                            vec_add_ab((vu0_v4 *)scratch_a, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_c);
                            scratch_a[0] += rand_range(0.0f, 0.03f);
                            scratch_a[1] += rand_range(0.0f, 0.03f);
                            scratch_a[2] += rand_range(0.0f, 0.03f);
                            *(vu0_q *)(scratch_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
                            vec_add_dir_from_angles((s32)scratch_b, (s32)scratch_b, -0.015000001f, hero.rot.z, hero.rot.y);
                            hero.pack_particle_timer = (0.14000002f - hero.speed) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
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
        dir_pitch = angle_add(-hero.rot.y, 0.0f);
        swim_state = hero.state;
        if (swim_state == 0x34) {
            dir_from_angles((s32)&hero.intended_vel, hero.speed, hero.rot.z, dir_pitch);
        } else if (swim_state == 0x32) {
            swim_speed = hero.speed * anim_table_over_step((s32)hero_swim_stroke_curve, 0x1E) * 5.0f;
            if ((hero.prev_state == 0x34) && (hero.state_timer < 0xC) && (swim_speed < 0.09f)) {
                swim_speed = 0.09f;
            }
            dir_from_angles((s32)&hero.intended_vel, swim_speed, hero.rot.z, dir_pitch);
        } else if (swim_state == 0x33) {
            velocity_length = vec_length((s32) (&hero.momentum));
            if (hero.prev_state == 0x34) {
                approach_float((s32) &velocity_length, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &velocity_length, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, velocity_length);
            *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        }
        hero_wall_slide_vidcomic(0);
        target_roll = hero.swim_saved_yaw_rate * fast_cos(dir_pitch) * -7.0f;
        angle_spring((s32) (&hero.rot), target_roll, (s32) (&hero.swim_bank_rate), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 spring_pitch = pitch_change * 47.0f;
        f32 spring_yaw;
        f32 spring_roll;
        hero_joint_springs[1].targets.y = spring_pitch;
        hero_joint_springs[1].targets.z = target_roll * 1.5f;
        hero_joint_springs[1].targets.x = target_roll * 1.4f;
        if (spring_pitch > 0.87266463f) {
            hero_joint_springs[1].targets.y = 0.87266463f;
        } else if (spring_pitch < -0.87266463f) {
            hero_joint_springs[1].targets.y = -0.87266463f;
        }
        spring_yaw = pitch_change * 40.0f;
        spring_roll = target_roll * 1.1f;
        hero_joint_springs[4].gain = 0.03f;
        hero_joint_springs[4].damping = 0.22f;
        hero_joint_springs[4].targets.y = spring_yaw;
        hero_joint_springs[4].targets.z = spring_roll;
        hero_joint_springs[5].gain = 0.03f;
        hero_joint_springs[5].damping = 0.22f;
        hero_joint_springs[5].targets.y = spring_yaw;
        hero_joint_springs[5].targets.z = spring_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 surface_effect_count;
        surface_effect_count = 0xA - (hero.state_timer / 3);
        hero_spawn_motion_particles((surface_effect_count >= 9) ? 8 : surface_effect_count, 0, 0);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_slide_vidcomic(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_slide_vidcomic(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 bubble_frames;
        drift_speed = vec_length((s32)&hero.momentum);
        approach_float((s32)&drift_speed, 0.0f, 0.0016000001f);
        vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, drift_speed);
        *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        if (timer_tick((s32)&hero.puff_timer) == 2) {
            moby_point_position((s32) hero.body_moby, 4, (s32)scratch_a);
            (*(vu0_q*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) hero.body_moby->matrix);
            vec_add_ba((vu0_v4 *)scratch_a, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_c);
            *(vu0_q *)(scratch_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((vu0_v4 *)scratch_b, (vu0_v4 *)scratch_b, (vu0_v4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            bubble_frames = hero.state_timer;
            if (bubble_frames < 0x21) {
                hero.puff_timer = rand_int(2, 4) + (hero.state_timer / 5);
            } else if (bubble_frames >= 0x3B) {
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
        s32 slide_effect_count;
        f32 slide_speed;
        f32 slide_frame;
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
            slide_effect_count = hero.splash_effect_timer >> 3;
            hero_spawn_motion_particles((slide_effect_count >= 7) ? 6 : slide_effect_count, 0, 0);
        }
        hero.anim_rate = 0.6f;
        hero_stick_move_vidcomic(0.060000002f, 0);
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
            slide_speed = hero.speed * anim_table_over_step((s32)hero_swim_stroke_curve, 0x1E) * 5.5f;
            hero.intended_vel.x = fast_cos(hero.rot.z) * slide_speed;
            {
            f32 slide_velocity_y = fast_sin(hero.rot.z) * slide_speed;
            hero.intended_vel.z = 0.0f;
            hero.intended_vel.y = slide_velocity_y;
            }
        } else {
            hero.speed = 0.0f;
            qzero((vu0_v4 *)&hero.intended_vel);
        }
        if ((hero.state == 0x35) && (hero.anim_changing == 0)) {
            slide_frame = hero.anim_frame;
            if ((slide_frame > 0.0f) && (slide_frame < 10.0f)) {
                hero_spawn_motion_particles(4, 1, 0);
            }
        }
        hero_decay_residual(0.00168f);
        hero_wall_slide_vidcomic(0);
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
        hero_stick_move_vidcomic(1.0f, 0);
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
            hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f);
        }
        }
        break;
    case 0x8F:
    case 0x90:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.resolved_velocity, 0.0088f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        if (hero.second_target != 0) {
            hero.move_angle = fast_atan2(hero.second_target->position.x - ratchet_moby->position.x, hero.second_target->position.y - ratchet_moby->position.y);
            hero_turn_towards(0, 0.028800001f, 0.21600002f, 0.12566371f);
        }
        break;
    case 0x23:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.resolved_velocity, 0.0088f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        if (hero.grapple_target != 0) {
            hero.move_angle = fast_atan2(hero.grapple_target->position.x - ratchet_moby->position.x, hero.grapple_target->position.y - ratchet_moby->position.y);
            hero_turn_towards(0, 0.028800001f, 0.21600002f, 0.12566371f);
        }
        break;
    /* States 0x24 and 0x25 move him relative to the moby at hero +0xA24, probably a swingshot
       target. */
    case 0x24:
        {
        f32 target_distance;
        f32 target_yaw;
        f32 hit_time;
        f32 hit_time2;
        s32 pull_stage;
        *(vu0_q *)scratch_a = *(vu0_q *)&hero.grapple_target->position;
        target_distance = vec_distance((s32)&hero.pos, (s32)scratch_a);
        hero.grapple_distance = target_distance;
        hero.target_arrival_frames = 50.0f;
        if (hero.grapple_pull_speed > 0.0f) {
            hero.target_arrival_frames = target_distance / hero.speed_own_a;
        }
        pull_stage = hero.substate;
        if (pull_stage == 0) {
            approach_float((s32)&hero.grapple_pull_speed, 0.54f, 0.032f);
            target_yaw = fast_atan2(hero.grapple_target->position.x - ratchet_moby->position.x, hero.grapple_target->position.y - ratchet_moby->position.y);
            if (hero.platform != 0) {
                if (angle_between(hero.rot.z, target_yaw) > 1.5707964f) {
                    target_yaw = angle_add(target_yaw, 3.1415927f);
                }
            }
            hero.move_angle = target_yaw;
            hero_turn_towards(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_stage == 1) {
            approach_float((s32)&hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((quadratic_solve(&hit_time, &hit_time2, -0.008400001f, hero.grapple_pull_speed, -(hero.grapple_distance - 1.9f)) > 0) && (hit_time > 0.0f)) {
            hero.target_arrival_frames = hit_time;
            hero.substate = 1;
        }
        hero.unk_226 = 3;
        if (hero.target_arrival_frames < 17.0f) {
            hero.grapple_pull_ending = 1;
        }
        if (hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32)&hero.rot.y, 0, 0.0f, 0.07679449f);
        } else {
            f32 pull_pitch = angle_add(-fast_atan2(vec_distance_xy((s32)&hero.pos, (s32)scratch_a), scratch_a[2] - hero.pos.z), 1.5707964f);
            StepAngleTowardTarget((s32)&hero.rot.y, 0, pull_pitch, 0.12915437f);
        }
        scratch_c[0] = fast_cos(angle_add(hero.rot.z, -1.5707964f)) * -0.57f;
        scratch_c[1] = fast_sin(angle_add(hero.rot.z, -1.5707964f)) * -0.57f;
        *(s32 *)&scratch_c[2] = 0;
        vec_add_ba((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_c, (vu0_v4 *)&hero.pos);
        vec_sub_ab((vu0_v4 *)scratch_b, (vu0_v4 *)((u8 *)((void *)hero.grapple_target) + 0x10), (vu0_v4 *)scratch_c);
        vec_set_length((s32)&hero.intended_vel, (s32)scratch_b, hero.grapple_pull_speed);
        if (hero.target_arrival_frames < 25.0f) {
            hero.intended_vel.z = hero.intended_vel.z - (25.0f - hero.target_arrival_frames) * 0.011600001f;
        }
        }
        break;
    case 0x25:
        approach_float((s32)&hero.tether_radius, hero.grapple_target_radius, 0.20000002f);
        *(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel;
        vec_scale((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.9f);
        hero.intended_vel.z = hero.intended_vel.z - 0.006f;
        *(vu0_q *)scratch_a = *(vu0_q *)&hero.grapple_target->position;
        hero.grapple_distance = vec_distance((s32)&hero.pos, (s32)scratch_a);
        vec_add_ba((vu0_v4 *)scratch_b, (vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.intended_vel);
        vec_sub_ba((vu0_v4 *)scratch_d, (vu0_v4 *)scratch_b, (vu0_v4 *)scratch_a);
        vec_set_length((s32)scratch_d, (s32)scratch_d, hero.tether_radius);
        vec_add_ba((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_d);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_c, (vu0_v4 *)&hero.pos);
        break;
    /* Swinging on a rope from the moby at hero +0xA54. */
    case 0x2B:
        {
        f32 old_z_velocity;
        f32 swing_angle;
        f32 push_speed;
        f32 old_rope_length;
        f32 swing_velocity_length;
        f32 swing_speed_xy;
        s32 below_anchor;
        s32 forward_swing;
        s32 swing_dir;
        struct Moby *anchor_moby;
        struct SwingTargetVars *anchor_pvars;
        f32 min_speed;
        f32 side_yaw;
        f32 inverse_matrix[16] __attribute__((aligned(16)));
        f32 rope_offset[4] __attribute__((aligned(16)));
        f32 hand_pos[4] __attribute__((aligned(16)));
        if ((hero.anim_flags & 2) && ((ratchet_moby->cur_seq) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 10.0f);
            hero.anim_rate = 0.3f;
        }
        anchor_moby = hero.swing_target_moby;
        old_z_velocity = hero.intended_vel.z;
        if (anchor_moby != 0) {
            if (((void *)anchor_moby->pvar != 0) && (((HeroUpdateStateVidcomicVarsView *)anchor_moby->pvar)->unk_34 != 0)) {
                swing_angle = anchor_moby->rotation.z;
                if (angle_between(swing_angle, hero.rot.z) > 90.0f) {
                    swing_angle = angle_add(swing_angle, 3.1415927f);
                }
                angle_spring((s32)&hero.swing_yaw, swing_angle, (s32)&hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        hero.move_angle = hero.swing_yaw;
        hero_turn_towards(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((vu0_v4 *)scratch_a, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10), (vu0_v4 *)&hero.pos);
        vec_set_length((s32)scratch_a, (s32)scratch_a, 1.0f);
        if (scratch_a[2] < 0.23f) {
            scratch_a[2] = 0.23f;
        }
        qzero((vu0_v4 *)scratch_c);
        scratch_c[2] = hero.rot.z;
        matrix_from_angles((s32)scratch_block, (s32)scratch_c);
        matrix_transpose_rotation((s32)inverse_matrix, (s32)scratch_block);
        vec4_transform((s32)scratch_a, (s32)scratch_a, (s32)inverse_matrix);
        scratch_b[0] = -fast_atan2(sqrt_asm(scratch_a[0] * scratch_a[0] + scratch_a[2] * scratch_a[2]), scratch_a[1]);
        scratch_b[1] = fast_atan2(scratch_a[2], scratch_a[0]);
        angle_spring((s32)&hero.rot.y, scratch_b[1], (s32)&hero.unk_A4, 0.057600003f, 0.28800002f, 0.19198623f, 0);
        angle_spring((s32)&hero.rot, scratch_b[0], (s32)&hero.rot_spring_velocity, 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = hero.pos.z < hero.swing_target_moby->position.z;
        if (hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (hero.state_timer >= 0x22) && (hero.stick_mag > 0.25f)) {
                hero_stick_move_vidcomic(1.0f, 0);
                push_speed = hero.stick_mag * 0.0042000003f;
                if (push_speed > 0.10000001f) {
                    push_speed = 0.10000001f;
                }
                scratch_d[0] = fast_cos(hero.move_angle) * push_speed;
                scratch_d[1] = fast_sin(hero.move_angle) * push_speed;
                *(s32 *)&scratch_d[2] = 0;
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_d);
            }
            if (hero.swing_hooked != 0) {
                if ((vec_distance_xy((s32)&hero.pos, (s32)((u8 *)((void *)hero.swing_target_moby) + 0x10)) < (hero.swing_rest_length * 1.57f)) || (hero.ground_clearance > 1.5f)) {
                    hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.016f);
                    if ((hero.swing_entry_push != 0) && (hero_up_component((s32)&hero.intended_vel) > 0.0f)) {
                        vec_sub_ab((vu0_v4 *)scratch_d, (vu0_v4 *)&hero.pos, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10));
                        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0228f);
                    }
                }
                push_speed = vec_length((s32)hero_intended_velocity) * 0.0003f;
                vec_scale((s32)scratch_d, (s32)hero_intended_velocity, -1.0f);
                vec_set_length((s32)scratch_d, (s32)scratch_d, push_speed);
                vec_add_ab((vu0_v4 *)hero_intended_velocity, (vu0_v4 *)hero_intended_velocity, (vu0_v4 *)scratch_d);
            }
        }
        if (hero.swing_target_moby != 0) {
            anchor_pvars = hero.swing_target_moby->pvar;
            if (anchor_pvars != 0) {
                swing_velocity_length = vec_length((s32)&hero.intended_vel);
                if (anchor_pvars->least_swing_speed < swing_velocity_length) {
                    approach_float((s32)&swing_velocity_length, anchor_pvars->least_swing_speed, 0.006f);
                    vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, swing_velocity_length);
                }
            }
        }
        side_yaw = angle_add(hero.rot.z, -1.5707964f);
        hand_pos[0] = fast_cos(side_yaw) * 0.15f;
        hand_pos[1] = fast_sin(side_yaw) * 0.15f;
        *(s32 *)&hand_pos[2] = 0;
        vec_add_ba((vu0_v4 *)hand_pos, (vu0_v4 *)hand_pos, (vu0_v4 *)&hero.pos);
        vec_add_ba((vu0_v4 *)scratch_d, (vu0_v4 *)hand_pos, (vu0_v4 *)&hero.intended_vel);
        vec_sub_ba((vu0_v4 *)rope_offset, (vu0_v4 *)scratch_d, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10));
        vec_set_length((s32)rope_offset, (s32)rope_offset, hero.swing_length);
        vec_add_ba((vu0_v4 *)scratch_d, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10), (vu0_v4 *)rope_offset);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_d, (vu0_v4 *)hand_pos);
        old_rope_length = hero.swing_length;
        game_spring((s32)&hero.swing_length, (s32)&hero.swing_length_vel, hero.swing_rest_length, hero.swing_rope_spring_k, hero.swing_rope_damping, hero.swing_rope_max_speed);
        old_rope_length = hero.swing_length - old_rope_length;
        if (hero.swing_length < vec_length((s32)rope_offset)) {
            vec_set_length((s32)rope_offset, (s32)rope_offset, old_rope_length);
            vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)rope_offset);
        }
        if ((hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_speed = 0.28000003f;
            swing_speed_xy = vec_length_xy((s32)&hero.intended_vel);
            if (swing_speed_xy < min_speed) {
                game_spring((s32)&swing_speed_xy, (s32)&hero.swing_push_speed, min_speed, 0.06768f, 0.43200004f, 0.0f);
                scratch_d[0] = fast_cos(hero.swing_yaw) * hero.swing_push_speed;
                scratch_d[1] = fast_sin(hero.swing_yaw) * hero.swing_push_speed;
                scratch_d[2] = 0.0f;
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_d);
            }
        }
        if ((hero.swing_hooked != 0) && (hero.air_frames != 0) && (((old_z_velocity < 0.0f) && (hero.intended_vel.z > 0.0f)) || (hero.swing_anim_dir != 0))) {
            hero.swing_entry_push = 0;
            swing_angle = sqrt_asm(hero.swing_rest_length / hero.swing_gravity) * 3.1415927f;
            swing_dir = hero.swing_anim_dir;
            if (swing_dir != 0) {
                forward_swing = swing_dir == 1;
            } else {
                *(vu0_q *)scratch_d = *(vu0_q *)&hero.vel;
                forward_swing = hero_forward_dot((s32)scratch_d) > 0.0f;
            }
            if (forward_swing != 0) {
                if ((ratchet_moby->cur_seq) != 0x30) {
                    hero_anim_set(0x30, 6, 14.0f);
                    hero.swing_anim_dir = 1;
                } else if (hero.body_moby->prev_seq == hero.body_moby->cur_seq) {
                    hero_anim_rate_to_frame(42.0f, swing_angle, 0.5f, -1.0f);
                    hero.swing_anim_dir = 0;
                }
            } else if ((ratchet_moby->cur_seq) != 0x30) {
                hero_anim_set(0x30, 0x15, 7.0f);
                hero.swing_anim_dir = 2;
            } else if (hero.body_moby->prev_seq == hero.body_moby->cur_seq) {
                hero_anim_rate_to_frame(12.0f, swing_angle, 0.5f, -1.0f);
                hero.swing_anim_dir = 0;
            }
        }
        }
        break;
    /* States 0x13-0x15 and 0x88 are probably melee attacks: they home on the target at hero
       +0xBC4. */
    case 0x14:
        {
        s32 keep_advancing;
        s32 force_advance;
        s32 rise_frames;
        s32 jump_frames;
        f32 rise_up_speed;
        f32 attack_distance;
        f32 rise_speed;
        f32 up_speed_now;
        f32 fall_cap;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_rows[hero.attack_record].end)) {
            hero.item_slots[0].unk_39 = 2;
        }
        hero.speed_target = 0.0f;
        if (hero.strafe_flag_wade != 0) {
            if (hero.melee_target != 0) {
                f32 flat_target_distance = vec_distance_xy((s32)&hero.pos, hero.melee_target + 0x10);
                force_advance = 0;
                if ((hero.on_material_3 != 0) || (hero.on_material_11 != 0) || (hero.on_material_1 != 0)) {
                    force_advance = 1;
                }
                if (((flat_target_distance > 2.0f) && (flat_target_distance < 5.0f)) || (force_advance != 0)) {
                    hero.speed_target = 0.09f;
                }
                hero_approach_speed(0.0016000001f, 0.0016000001f);
                hero.intended_vel.x = fast_cos(hero.rot.z) * hero.speed;
                hero.intended_vel.y = fast_sin(hero.rot.z) * hero.speed;
            } else {
                hero_approach_speed(0.00080000004f, 0.00080000004f);
                hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero.speed);
            }
        } else {
            keep_advancing = 0;
            if ((hero.on_material_3 != 0) || (hero.on_material_1 != 0) || (hero.on_material_11 != 0) || (hero.ground_clearance > 4.0f)) {
                keep_advancing = 1;
            }
            if (hero.melee_target != 0) {
                vec_sub_ab((vu0_v4 *)scratch_a, (vu0_v4 *)(hero.melee_target + 0x10), (vu0_v4 *)&hero.pos);
                attack_distance = hero_frame_length_xy((s32)scratch_a);
                if (((attack_distance > 2.0f) && (attack_distance < 5.0f)) || (keep_advancing != 0)) {
                    hero.speed_target = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_set_length((s32)scratch_b, (s32)((s8 *)&hero), hero.speed);
                hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0f);
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_b);
            } else {
                if ((keep_advancing != 0) && (hero.state_timer < 0x3A)) {
                    hero.speed_target = 0.09f;
                }
                hero_approach_speed(0.006f, 0.006f);
                hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero.speed);
            }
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
            *(vu0_q *)(scratch_a) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
            hero_raise_along_up((s32)scratch_a, (s32)scratch_a, -0.5f);
            vec_set_length((s32)scratch_block, (s32)((s8 *)&hero), 2.0f);
            damage_info_fill((s32)scratch_b, (s32)*(void **)&hero.body_moby, 0x10000, 2.0f, (s32)scratch_block);
            scratch_b[3] = 5627.925f;
            (((struct HeroUpdateStateFloranaVecC *)scratch_c)->unk_09) = 1;
            (((struct HeroUpdateStateFloranaVecC *)scratch_c)->oclass) = 0x47;
            (((struct HeroUpdateStateFloranaVecC *)scratch_c)->unk_08) = 0;
            ball_damage((s32)scratch_a, 0x10, 0.4f, (s32)*(void **)&hero.body_moby, (s32)scratch_b);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            hero.rumble_timer = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                camera_transform_vidcomic->timer_2C = 0;
                camera_transform_vidcomic->unk_48 = 0x19;
                hero.unk_224 = 0x1D;
                camera_transform_vidcomic->unk_40 = 0.1f;
            }
        }
        rise_frames = 0xC;
        jump_frames = hero.state_timer;
        if (jump_frames < 7) {
            up_speed_now = hero_up_component((s32)&hero.intended_vel);
            rise_up_speed = up_speed_now;
            approach_float((s32)&rise_up_speed, rise_speed, 0.060000002f);
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, rise_up_speed);
        } else if (jump_frames > rise_frames) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.052f);
            if (hero_up_component((s32)&hero.intended_vel) < 0.0f) {
                hero.unk_BE0 = 1.0f;
            }
            fall_cap = -0.74000007f;
            if (level_custom_gravity != 0) {
                fall_cap = -1.4000001f;
            }
            if (hero_up_component((s32)&hero.intended_vel) < fall_cap) {
                hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, fall_cap);
            }
        }
        }
        break;
    case 0x15:
    case 0x88:
        {
        s32 short_turn;
        s32 go;
        f32 aim_yaw_error;
        f32 turn_distance;
        s32 item_in_hand;
        hero.speed_target = 0.0f;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_rows[hero.attack_record].end)) {
            hero.item_slots[0].unk_39 = 2;
        }
        go = (hero.prev_state == 1) && (hero.prev_state_timer >= 0x12);
        if (go == 0) {
            if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
                short_turn = 0;
                if (hero.gravity_mode != 0) {
                    aim_yaw_error = hero_frame_yaw((s32)&hero.attack_dir, 0);
                    turn_distance = hero_frame_yaw((s32)&hero.attack_dir, 1);
                } else {
                    aim_yaw_error = angle_sub(hero.attack_target_yaw, hero.rot.z);
                    turn_distance = angle_sub_directed(1, hero.attack_target_yaw, hero.rot.z);
                }
                if (turn_distance < 4.363323f) {
                    short_turn = 1;
                }
                if (aim_yaw_error > 0.0f) {
                    hero.anim_rate = 1.0f / (turn_distance + 1.0f);
                }
                hero.move_angle = hero.attack_target_yaw;
                *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
                if (short_turn != 0) {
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
        if ((hero.anim_changing == 0) && (hero.body_moby->cur_seq == 0x1A) && (anim_frame_crossed(33.0f) != 0)) {
            if ((hero.strafe_flag_wade != 0) && (hero.speed_own_a < 0.040000003f)) {
                f32 forward_push = 0.026f;
                hero.intended_vel.x += fast_cos(hero.rot.z) * forward_push;
                hero.intended_vel.y += fast_sin(hero.rot.z) * forward_push;
                *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.intended_vel;
            }
            if (hero.state == 0x15) {
            item_in_hand = hero.item_slots[0].item;
            if ((item_in_hand == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((item_in_hand == 0x7F) && (hero.item_slots[0].item == item_in_hand) && (ammo_get(-1) == 0)) {
                hero_change_state_vidcomic(0, 1);
            } else {
                wrench_throw();
            }
            }
        }
        if (hero.strafe_flag_wade != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 back_yaw = angle_add(hero.rot.z, 3.1415927f);
                f32 back_speed = 0.050000004f;
                if (hero_pad->held & pad_button_for(8, 0)) {
                    back_speed = 0.060000002f;
                }
                hero.intended_vel.x += fast_cos(back_yaw) * back_speed;
                hero.intended_vel.y += fast_sin(back_yaw) * back_speed;
                *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.intended_vel;
            }
            hero_ground_move();
        } else {
        hero_approach_speed(0.014800001f, 0.0112000005f);
        hero_velocity_along(99999.0f);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        }
        break;
    case 0x13:
        {
        struct HeroAttackRow *attack_info;
        s32 melee_target;
        f32 melee_distance;
        f32 lunge_range;
        f32 reach;
        f32 max_lunge_ratio;
        f32 lunge_ratio;
        f32 melee_yaw_error;
        f32 reach_gap;
        s32 do_aim;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_rows[hero.attack_record].hit_to)) {
            hero.item_slots[0].unk_39 = 2;
        }
        if (hero.strafe_flag_wade != 0) {
            hero_ground_move();
            break;
        }
        melee_target = hero.melee_target;
        hero.speed_target = 0.0f;
        attack_info = &hero_attack_rows[hero.attack_record];
        if ((melee_target != 0) && (hero.state_timer < 3)) {
            melee_distance = vec_distance_xy(melee_target + 0x10, (s32)&hero.pos);
            if (level_custom_gravity != 0) {
                melee_distance = vec_distance(hero.melee_target + 0x10, (s32)&hero.pos);
            }
            melee_distance = melee_distance - 0.5f;
            if (melee_distance < 0.0f) {
                melee_distance = 0.0f;
            }
            if (attack_info->step == 0) {
                reach = 0.75f;
                lunge_range = 0.8f;
                max_lunge_ratio = 4.0f;
            } else if (attack_info->step == 1) {
                reach = 0.6f;
                lunge_range = 1.7f;
                max_lunge_ratio = 4.0f;
            } else {
                reach = 1.3f;
                lunge_range = 1.7f;
                max_lunge_ratio = 1.9f;
            }
            if (hero.giant_clank != 0) {
                lunge_range *= 3.0f;
            }
            reach_gap = melee_distance - reach;
            if (fabs_asm(reach_gap) < lunge_range + 3.0f) {
                lunge_ratio = reach_gap / 0.9f;
                if (lunge_ratio > max_lunge_ratio) {
                    lunge_ratio = max_lunge_ratio;
                }
                if (hero.giant_clank != 0) {
                    lunge_ratio *= 2.5f;
                }
                if (lunge_ratio > 1.0f) {
                    hero.attack_speed_scale = lunge_ratio;
                }
            }
        }
        switch (attack_info->step) {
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
                melee_yaw_error = hero_frame_yaw((s32)&hero.attack_dir, 0);
            } else {
                melee_yaw_error = angle_sub(hero.attack_target_yaw, hero.rot.z);
            }
            lunge_ratio = fabs_asm(melee_yaw_error);
            if ((attack_info->step == 1) && (melee_yaw_error > 0.0f)) {
                hero.anim_rate = 1.0f / (lunge_ratio + 1.0f);
            }
            hero.move_angle = hero.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            do_aim = 1;
            if ((attack_info->step == 1) && (hero.anim_changing == 0) && (hero.anim_frame > 7.0f)) {
                do_aim = 0;
            }
            if (do_aim != 0) {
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
    /* States 2 and 0x75: ordinary walking and running. */
    case 0x2:
    case 0x75:
        {
        s32 flag;
        f32 total_speed;
        f32 stick_angle;
        f32 accel_scale;
        f32 speed_limit;
        f32 decel_rate;
        f32 turn_left_abs;
        f32 turn_amount;
        f32 reverse_scale;
        f32 sharp_turn_scale;
        f32 accel;
        flag = 0;
        if ((hero.in_puddle != 0) && (hero.water_depth < 0.25f)) {
            flag = 1;
        }
        if ((hero.wading != 0) || (flag != 0)) {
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
            (*(vu0_q*)scratch_a) = *(vu0_q *)&hero.move_impulse;
            total_speed = hero.speed_target + hero_forward_dot((s32)scratch_a);
            hero.speed_target = total_speed;
            if (total_speed < 0.014f) {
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
            speed_limit = 0.12340001f - fabs_asm(hero.turn_left) * 0.11000001f / 3.1415927f;
            if (speed_limit < 0.0f) {
                speed_limit = 0.0f;
            }
            if (speed_limit < hero.speed_target) {
                hero.speed_target = speed_limit;
            }
        }
        accel = accel_scale * 0.014800001f;
        decel_rate = 0.012f;
        if (hero.skid != 0) {
            reverse_scale = 2.6179938f - hero.turn_left;
            if (reverse_scale > 1.0f) {
                reverse_scale = 1.0f;
            }
            if (reverse_scale < 0.2f) {
                reverse_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            hero.speed_target = hero.speed_target * reverse_scale;
        }
        turn_amount = fabs_asm(hero.turn_left);
        if ((hero.stick_mag < 0.75f) && (turn_amount > 0.61086524f)) {
            sharp_turn_scale = 1.0f - turn_amount * 0.4f;
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            hero.speed_target = hero.speed_target * sharp_turn_scale;
        }
        hero_approach_speed(accel, decel_rate);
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
        hero_wall_slide_vidcomic(0);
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
        s32 launch_frames;
        s32 ramp_frames;
        s32 hit_count;
        s32 hit_index;
        f32 clamped_tilt;
        hero_loop_sound_start(4, (s32) hero.body_moby, 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move_vidcomic(1.0f, 0);
        hero.speed_target = 0.23000002f;
        hero_stick_ease((s32)scratch_a, (s32) (hero.unk_970), 0.24480002f);
        tilt = hero.stick_mag * 0.024434611f * scratch_a[0];
        if ((level_custom_gravity == 0) && (hero.state_timer < 0x32)) {
            hero.speed_target = 0.6f;
        }
        launch_frames = hero.state_timer;
        ramp_frames = 0x2A;
        if (launch_frames < ramp_frames) {
            tilt *= (f32)launch_frames / (f32)ramp_frames;
        }
        if ((launch_frames >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            hero.unk_984 = 1;
        }
        if (hero.stick_mag > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(vu0_q *)(scratch_b) = *(vu0_q *)(&*(vu0_q *)&hero.ground_point);
            hero_raise_along_up((s32)scratch_b, (s32)scratch_b, 0.17f);
            vec_spring((s32) (&hero.pos), (s32)scratch_b, (s32) (hero.unk_980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (&hero.pos.z), (s32) (hero.unk_980), hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)scratch_b, (s32)&hero.vel, 3.0f);
        vec_add_ab((vu0_v4 *)scratch_b, (vu0_v4 *)scratch_b, (vu0_v4 *)&hero.pickup_point);
        hit_count = ball_damage((s32)scratch_b, 0, 0.57f, (s32) hero.body_moby, 0);
        if (hit_count != 0) {
            vec_scale((s32)scratch_c, (s32)&hero.vel, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_class_500_to_540(((s32 *)coll_hit_mobys_vidcomic)[hit_index]) != 0) {
                    damage_queue_add(((s32 *)coll_hit_mobys_vidcomic)[hit_index], (s32) hero.body_moby, 0x10000, (s32) (&hero.pos), (s32)scratch_c, 1.0f);
                }
            }
        }
        hero_root_spring_set_gains(0.024480002f, 0.43200004f);
        hero_chest_spring_set_gains(0.036000002f, 0.43200004f);
        hero_neck_spring_set_gains(0.0432f, 0.38880002f);
        clamped_tilt = tilt * 27.0f;
        if (clamped_tilt > 1.7f) {
            clamped_tilt = 1.7f;
        } else if (clamped_tilt < -1.7f) {
            clamped_tilt = -1.7f;
        }
        hero_joint_springs[0].targets.x = -clamped_tilt;
        hero_joint_springs[3].targets.z = clamped_tilt * 0.5f;
        hero_joint_springs[2].targets.z = clamped_tilt * 0.5f;
        }
        break;
    case 0x2E:
        hero_ground_move();
        if (!((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            f32 spring_damping;
            f32 spring_gain;
            f32 lean_turn;
            f32 slope_yaw;
            f32 slope_lean;
            spring_damping = 0.2f;
            spring_gain = 0.04f;
            hero_root_spring_set_gains(spring_gain, spring_damping);
            hero_waist_spring_set_gains(spring_gain, spring_damping);
            hero_chest_spring_set_gains(spring_gain, spring_damping);
            hero_neck_spring_set_gains(0.02f, spring_damping);
            if ((ratchet_moby->cur_seq) == 0x32) {
                lean_turn = hero.turn_left;
                if (lean_turn > 1.4f) {
                    lean_turn = 1.4f;
                } else if (lean_turn < -1.4f) {
                    lean_turn = -1.4f;
                }
                hero_joint_springs[0].targets.x = lean_turn * -0.14f;
                hero_joint_springs[1].targets.z = lean_turn * 0.3f;
                hero_joint_springs[2].targets.x = lean_turn * -0.22f;
                hero_joint_springs[3].targets.z = lean_turn * 0.4f;
                hero_joint_springs[3].targets.y = fabs_asm(lean_turn) * -0.09f;
                hero_joint_springs[3].targets.x = fabs_asm(lean_turn) * 0.08f;
            } else if ((ratchet_moby->cur_seq) == 0x54) {
                slope_yaw = angle_add(angle_sub(fast_atan2(hero.vel.x, hero.vel.y), hero.rot.z), 3.1415927f);
                slope_lean = hero.speed_own_b / 0.060000002f * 0.34906584f;
                if (slope_lean > 0.43633232f) {
                    slope_lean = 0.43633232f;
                }
                {
                f32 lean_side = fast_cos(slope_yaw) * slope_lean;
                f32 lean_forward = -fast_sin(slope_yaw) * slope_lean;
                hero_joint_springs[1].targets.y = lean_side;
                hero_joint_springs[1].targets.x = lean_forward;
                }
            }
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
        } else {
            *(s32 *)&hero.intended_vel.z = 0;
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.060000002f);
        }
        break;
    case 0x30:
        {
        f32 old_yaw;
        f32 yaw_change;
        f32 bank;
        f32 fall_speed;
        hero_loop_sound_start(2, (s32)hero.body_moby, 6);
        hero_spawn_motion_particles(4, 2, 0);
        scratch_a[0] = hero.pos.x + rand_range(-0.25f, 0.25f);
        scratch_a[1] = hero.pos.y + rand_range(-0.25f, 0.25f);
        scratch_a[2] = hero.pos.z + rand_range(-0.1f, 0.4f);
        vec_scale((s32)scratch_b, (s32)&hero.vel, 0.9f);
        scratch_b[0] += rand_range(-0.014f, 0.014f);
        scratch_b[1] += rand_range(-0.014f, 0.014f);
        scratch_b[2] += rand_range(0.020000001f, 0.040000003f);
        particle_spawn_fading_puff((s32)scratch_a, (s32)scratch_b, rand_range(37800.0f, 75600.0f));
        hero.move_angle = hero.move_angle2;
        old_yaw = hero.rot.z;
        hero_turn_towards(0, 0.04752f, 0.43200004f, 0.08377581f);
        yaw_change = angle_between(hero.rot.z, old_yaw);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.0028000001f);
        fall_speed = hero.vel.z - 0.020000001f;
        hero.intended_vel.z = fall_speed;
        if (fall_speed > -0.016f) {
            hero.intended_vel.z = -0.016f;
        }
        if (yaw_change > 0.02792527f) {
            yaw_change = 0.02792527f;
        }
        bank = yaw_change * 9.0f;
        angle_spring((s32)&hero.rot, bank * 0.5f, (s32)(hero.unk_B34), 0.007f, 0.17f, 0.024434611f, 0);
        angle_spring((s32)&hero.rot.y, -hero.unk_B24, (s32)(hero.unk_B38), 0.050400004f, 0.43200004f, 0.038397245f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        hero_joint_springs[1].targets.z = bank * 2.1f;
        hero_joint_springs[1].targets.x = bank * 3.5f;
        }
        break;
    /* States 0x27-0x2A and 0x3E follow splines, probably rail grinding; hero +0x600 is set while
       he changes rails. */
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
        {
        u32 rail_state;
        s32 rail_sound_slot;
        s32 rail_item;
        s32 item_flag;
        s32 can_lean;
        s32 leave_rail;
        s32 rail_end_frames;
        s32 probe_result;
        s32 n27;
        s32 rail_sequence;
        f32 a27;
        f32 r27;
        f32 rail_spring_damping;
        f32 x27;
        f32 advance_distance;
        f32 lean_target;
        f32 rail_pitch;
        f32 speed_adjust;
        f32 lL;
        s32 next_point;
        f32 rail_direction;
        f32 c578;
        s32 spFC;
        f32 probe_t;
        s32 ahead_segment;
        f32 ahead_t;
        f32 neg_offset_length;
        rail_state = hero.state;
        if (((u32)(rail_state - 0x28) >= 2U) && (rail_state != 0x3E)) {
            hero_loop_sound_start(0, (s32)*(void **)&hero.body_moby, 0);
        } else {
            rail_sound_slot = hero.unk_278C;
            if (rail_sound_slot != -1) {
                struct SoundSlot *voice = (struct SoundSlot *)((u8 *)sound_slots_base + (rail_sound_slot << 7));
                if ((voice->owner == hero.body_moby) && (voice->state != 0)) {
                    sound_stop(rail_sound_slot);
                }
            }
            hero.unk_278C = -1;
        }
        rail_state = hero.state;
        if ((rail_state == 0x27) || (rail_state == 0x2A)) {
            f32 spark_yaw;
            f32 spark_speed;
            *(vu0_q *)scratch_a = *(vu0_q *)&hero.pos;
            spark_yaw = angle_add(hero.rail_dir_yaw, rand_range_signed(0.0f, 0.5235988f));
            spark_speed = rand_range(0.080000006f, 0.14000002f);
            scratch_b[0] = fast_cos(spark_yaw) * spark_speed;
            scratch_b[1] = fast_sin(spark_yaw) * spark_speed;
            scratch_b[2] = 0.0f;
            scratch_b[2] = rand_range(0.060000002f, 0.10000001f);
            scratch_b[3] = -0.012f;
            particle_spawn_spark((s32)scratch_a, (s32)scratch_b, 0, -1.0f, 0.0f);
        }
        rail_item = hero.item_slots[0].item;
        item_flag = (((ItemDef *)weapon_table_vidcomic)[item_weapon_rows[rail_item]].unk_18 != 0);
        if (rail_item == 0xB) {
            item_flag = 0;
        }
        can_lean = 0;
        if (item_flag != 0) {
            can_lean = hero.firing_held != 0;
        }
        spline_nearest(hero.rail_spline, (s32)&hero.pos, (s32)&hero.rail_point, (s32)&hero.rail_segment, (s32)&hero.rail_segment_distance, 999.0f, hero.rail_spline_loops, 2.0f, 2.5f);
        if (hero.rail_switching != 0) {
            spline_nearest(hero.transfer_from_spline, (s32)&hero.pos, (s32)&hero.prev_rail_point, (s32)&hero.prev_rail_segment, (s32)&hero.prev_rail_segment_distance, 999.0f, hero.transfer_from_loops, 2.0f, 2.5f);
        }
        leave_rail = 0;
        if (hero.ground_clearance > 1.0699999f) {
            rail_state = hero.state;
            if ((rail_state != 0x28) && (rail_state != 0x3E) && (hero.rail_switching == 0)) {
                leave_rail = hero.state_type_frames >= 0x1A;
            }
        }
        if (leave_rail != 0) {
            hero.grind_high_frames++;
        } else {
            hero.grind_high_frames = 0;
        }
        rail_end_frames = hero.rail_off_frames;
        if (((rail_end_frames != 0) && ((hero.rail_off_frames = rail_end_frames + 1) != 0)) || (leave_rail != 0)) {
            *(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity;
            if ((u32)(hero.state - 0x28) < 2U) {
                hero_jump_vertical();
                break;
            }
            if (vec_length_xy((s32)&hero.intended_vel) < 0.050000004f) {
                approach_float((s32)&hero.speed, 0.080000006f, 0.016f);
                hero.intended_vel.x = fast_cos(hero.rail_dir_yaw) * hero.speed;
                hero.intended_vel.y = fast_sin(hero.rail_dir_yaw) * hero.speed;
            }
            hero.intended_vel.z = hero.intended_vel.z - 0.0088f;
            break;
        }
        rail_direction = (f32)hero.delta;
        advance_distance = hero.grind_rail_speed * rail_direction;
        if (hero.state == 0x3E) {
            advance_distance = hero.grind_recoil_speed * rail_direction;
        }
        spline_advance(hero.rail_spline, (s32)scratch_a, (s32)&hero.rail_segment, (s32)&hero.rail_segment_distance, advance_distance, hero.rail_spline_loops);
        if (hero.rail_switching != 0) {
            spline_advance(hero.transfer_from_spline, (s32)scratch_b, (s32)&hero.prev_rail_segment, (s32)&hero.prev_rail_segment_distance, advance_distance, hero.transfer_from_loops);
        }
        if (hero.state_type_frames >= 0x4C) {
            f32 probe_distance = hero.speed_own_a * 25.333334f;
            f32 bend;
            *(vu0_q *)scratch_c = *(vu0_q *)&hero.pos;
            spFC = hero.rail_segment;
            probe_t = hero.rail_segment_distance;
            probe_result = spline_advance(hero.rail_spline, (s32)scratch_c, (s32)&spFC, (s32)&probe_t, probe_distance, hero.rail_spline_loops);
            *(vu0_q *)scratch_d = *(vu0_q *)&hero.pos;
            spFC = hero.rail_segment;
            probe_t = hero.rail_segment_distance;
            probe_result |= spline_advance(hero.rail_spline, (s32)scratch_d, (s32)&spFC, (s32)&probe_t, probe_distance + 0.1f, hero.rail_spline_loops);
            if (((probe_result == 0) || (hero.rail_spline_loops != 0)) && (hero.state == 0x27)) {
                bend = angle_sub(hero.rail_dir_yaw, fast_atan2(scratch_d[0] - scratch_c[0], scratch_d[1] - scratch_c[1])) * 0.47f;
                if (bend > 0.7853982f) {
                    bend = 0.7853982f;
                }
                if (bend < -0.7853982f) {
                    bend = -0.7853982f;
                }
                hero_root_spring_set_gains(0.03f, 0.2f);
                if (hero.grind_anim_variant != 0) {
                    hero_joint_springs[0].targets.y = -bend;
                } else {
                    hero_joint_springs[0].targets.y = bend;
                }
            }
        }
        rail_state = hero.state;
        if ((rail_state != 0x28) && (rail_state != 0x3E) && (rail_state != 0x29)) {
            hero_joint_springs[0].targets.x = fast_atan2(vec_length_xy((s32)&hero.vel), hero.vel.z);
        }
        if (item_flag != 0) {
            rail_spring_damping = 0.43200004f;
            hero_neck_spring_set_gains(0.024480002f, rail_spring_damping);
            hero_waist_spring_set_gains(0.03888f, rail_spring_damping);
            hero_chest_spring_set_gains(0.03888f, rail_spring_damping);
            if (hero.grind_look_moby != 0) {
                f32 aim_angle;
                vec_sub_ab((vu0_v4 *)scratch_c, (vu0_v4 *)(hero.grind_look_moby + 0x10), (vu0_v4 *)&hero.pos);
                vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32)&hero.unk_40);
                aim_angle = fast_atan2(scratch_c[0], scratch_c[1]);
                if (hero.body_moby->prev_seq == 0x2C) {
                    aim_angle = angle_sub(aim_angle, 1.5707964f);
                    hero_joint_springs[3].targets.z = aim_angle * 0.3f;
                    hero_joint_springs[2].targets.z = aim_angle * 0.2f;
                } else {
                    aim_angle = angle_sub(aim_angle, -1.5707964f);
                    hero_joint_springs[3].targets.z = aim_angle * 0.3f;
                    hero_joint_springs[2].targets.z = aim_angle * 0.5f;
                }
            } else {
                f32 twist_factor;
                f32 base_angle;
                rail_sequence = hero.body_moby->cur_seq;
                if (rail_sequence == 0x2C) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    hero_joint_springs[3].targets.z = angle_add(-0.82030475f, hero.target_yaw);
                    hero_joint_springs[1].targets.z = angle_add(base_angle, hero.target_yaw / twist_factor);
                    hero_joint_springs[2].targets.z = angle_add(base_angle, hero.target_yaw / twist_factor);
                } else if (rail_sequence == 0x43) {
                    twist_factor = 0.5f;
                    base_angle = -0.06981317f;
                    hero_joint_springs[3].targets.z = angle_add(0.13962634f, hero.target_yaw);
                    hero_joint_springs[1].targets.z = angle_add(base_angle, hero.target_yaw * twist_factor);
                    hero_joint_springs[2].targets.z = angle_add(base_angle, hero.target_yaw * twist_factor);
                } else if (rail_sequence == 0x42) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    hero_joint_springs[3].targets.z = angle_add(-0.82030475f, hero.target_yaw);
                    hero_joint_springs[1].targets.z = angle_add(base_angle, hero.target_yaw / twist_factor);
                    hero_joint_springs[2].targets.z = angle_add(base_angle, hero.target_yaw / twist_factor);
                }
            }
        }
        next_point = step_index(hero.rail_spline, hero.rail_segment, hero.delta, hero.rail_spline_loops);
        vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)((u8 *)hero.rail_spline + next_point * 16 + 0x10), (vu0_v4 *)scratch_a);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (hero.rail_segment == next_point) {
                hero.rail_off_frames = 1;
                break;
            }
        } else {
            hero.rail_dir_yaw = fast_atan2(scratch_c[0], scratch_c[1]);
            hero.rail_pitch = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        hero.move_angle = angle_add(hero.rail_dir_yaw, hero.grind_yaw_offset);
        hero_turn_towards(0, 0.0216f, 0.21600002f, 0.12566371f);
        rail_state = hero.state;
        if ((((u32)(rail_state - 0x28) < 2U) && (hero.landed_frames == 0)) || (rail_state == 0x3E)) {
            if (hero.grind_search_flag != 0) {
                f32 switch_yaw;
                switch_yaw = fast_atan2(hero.jump_target_x - hero.pos.x, hero.jump_target_y - hero.pos.y);
                if (angle_between(hero.rot.z, switch_yaw) < 1.5707964f) {
                    hero.move_angle = switch_yaw;
                    hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
                }
            }
            if ((hero.rail_switching != 0) && (hero.rail_transfer_frames < 0x29)) {
                f32 rail_z;
                f32 hero_z;
                s32 switch_frames;
                switch_frames = hero.rail_transfer_frames + 1;
                vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_b);
                hero.rail_transfer_frames = switch_frames;
                vec_scale((s32)scratch_c, (s32)scratch_c, (f32)switch_frames / 40.0f);
                vec_sub_ba((vu0_v4 *)scratch_d, (vu0_v4 *)scratch_a, (vu0_v4 *)scratch_b);
                vec_scale((s32)scratch_d, (s32)scratch_d, (f32)(hero.rail_transfer_frames - 1) / 40.0f);
                hero.pos.z = hero.pos.z + (scratch_c[2] - scratch_d[2]);
                vec_add_ba((vu0_v4 *)scratch_d, (vu0_v4 *)scratch_b, (vu0_v4 *)scratch_c);
                vec_sub_ab((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_d, (vu0_v4 *)&hero.pos);
                hero.intended_vel.x = scratch_c[0];
                hero.intended_vel.y = scratch_c[1];
                vec_sub_ab((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_a, (vu0_v4 *)&hero.rail_point);
                rail_z = hero.rail_point.z;
                hero_z = hero.pos.z + scratch_c[2];
                hero.pos.z = hero_z;
                if (hero_z < rail_z) {
                    if (hero.rail_transfer_frames < 0x29) {
                        if (hero_z < rail_z) {
                            hero.pos.z = rail_z;
                        }
                    }
                }
            } else {
                vec_sub_ab((vu0_v4 *)scratch_c, (vu0_v4 *)scratch_a, (vu0_v4 *)&hero.rail_point);
                hero.intended_vel.x = scratch_c[0];
                hero.intended_vel.y = scratch_c[1];
                hero.pos.z = hero.pos.z + scratch_c[2];
                vec_sub_ba((vu0_v4 *)scratch_d, (vu0_v4 *)&hero.rail_point, (vu0_v4 *)&hero.pos);
                scratch_d[2] = 0.0f;
                if (vec_length((s32)scratch_d) > 0.020000001f) {
                    vec_set_length((s32)scratch_d, (s32)scratch_d, 0.020000001f);
                }
                hero.pos.x = hero.pos.x + scratch_d[0];
                hero.pos.y = hero.pos.y + scratch_d[1];
            }
            if (hero.state == 0x3E) {
                hero.intended_vel.z = hero.intended_vel.z - 0.0092f;
            } else {
                hero_jump_vertical();
            }
        } else {
            hero.rail_switching = 0;
            lean_target = 0.0f;
            if ((hero.stick_mag > 0.2f) && (can_lean != 0)) {
                hero_stick_move_vidcomic(1.0f, 0);
                lean_target = angle_sub(hero.move_angle, hero.rail_dir_yaw);
                if (lean_target > 0.7853982f) {
                    lean_target = 0.7853982f;
                } else if (lean_target < -0.7853982f) {
                    lean_target = -0.7853982f;
                }
            }
            angle_spring((s32)&hero.target_yaw, lean_target, (s32)(hero.unk_644), 0.0216f, 0.43200004f, 0.0f, 0);
            approach_float((s32)&hero.grind_base_speed, 0.24000001f, 0.006f);
            ahead_segment = hero.rail_segment;
            ahead_t = hero.rail_segment_distance;
            *(vu0_q *)scratch_c = *(vu0_q *)&hero.pos;
            spline_advance(hero.rail_spline, (s32)scratch_c, (s32)&ahead_segment, (s32)&ahead_t, 0.3f, hero.rail_spline_loops);
            rail_pitch = fast_atan2(vec_distance_xy((s32)&hero.rail_point, (s32)scratch_c), scratch_c[2] - hero.rail_point.z);
            if (rail_pitch > 0.0f) {
                speed_adjust = rail_pitch * 1.9098593f * -0.050000004f;
                if (rail_pitch > 0.2617994f) {
                    hero.grind_pose = 0;
                } else if ((rail_pitch < 0.13962634f) && (hero.grind_pose == 0)) {
                    hero.grind_pose = -1;
                }
            } else {
                speed_adjust = -rail_pitch * 2.864789f * 0.16000001f;
                if (rail_pitch < -0.19198622f) {
                    hero.grind_pose = 1;
                } else if ((rail_pitch > -0.12217305f) && (hero.grind_pose == 1)) {
                    hero.grind_pose = -1;
                }
            }
            if (hero.grind_slope_term < speed_adjust) {
                approach_float((s32)&hero.grind_slope_term, speed_adjust, 0.0032000002f);
            } else {
                approach_float((s32)&hero.grind_slope_term, speed_adjust, 0.00080000004f);
            }
            if (hero.grind_slope_term > 0.24000001f) {
                hero.grind_slope_term = 0.24000001f;
            }
            if (hero.grind_slope_term < -0.050000004f) {
                hero.grind_slope_term = -0.050000004f;
            }
            hero.grind_rail_speed = hero.grind_base_speed + hero.grind_slope_term;
            if (hero.grind_rail_speed < 0.0f) {
                hero.grind_rail_speed = 0.0f;
            }
            do {
            vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_a, (vu0_v4 *)&hero.rail_point);
            vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)&hero.rail_point, (vu0_v4 *)&hero.pos);
            neg_offset_length = -vec_length((s32)scratch_c);
            game_spring((s32)&neg_offset_length, (s32)&hero.offset_length, 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
            {
            f32 offset_length = vec_length((s32)scratch_c);
            if (offset_length < hero.offset_length) {
                hero.offset_length = offset_length;
            }
            if (hero.offset_length < offset_length) {
                vec_set_length((s32)scratch_c, (s32)scratch_c, hero.offset_length);
            }
            }
            vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)scratch_c);
            } while (0);
            {
            f32 hero_z = hero.pos.z;
            f32 rail_z = hero.rail_point.z;
            if (hero_z < rail_z) {
                if (hero.ground_clearance < 1.0f) {
                    if (hero_z < rail_z) {
                        hero.pos.z = rail_z;
                    }
                }
            }
            }
        }
        if (hero.state == 0x2A) {
            if (hero.state_timer < 0x11) {
                f32 throw_angle;
                throw_angle = angle_add(hero.rail_dir_yaw, rand_range_signed(0.34906584f, 0.61086524f));
                scratch_block[4] = fast_cos(throw_angle);
                scratch_block[5] = fast_sin(throw_angle);
                scratch_block[6] = 0.0f;
                damage_info_fill((s32)scratch_c, (s32)*(void **)&hero.body_moby, 0x10000, 1.0f, (s32)&scratch_block[4]);
                *(vu0_q *)&scratch_block[8] = *(vu0_q *)&hero.pos;
                scratch_block[10] += 0.6f;
                ball_damage((s32)&scratch_block[8], 0x10, 1.0f, (s32)*(void **)&hero.body_moby, (s32)scratch_c);
            }
        }
        }
        break;
    /* States 0x76 and 0xAD also follow a spline, held to it by a spring. */
    case 0x76:
        {
        s32 path_next_point;
        f32 trail_yaw;
        f32 trail_speed;
        f32 path_offset_length;
        f32 spFC;
        hero_hands_point((s32)scratch_a);
        if (hero.body_moby->cur_seq == 0x53) {
            if (level_current != 2) {
                hero_loop_sound_start(0, (s32)*(void **)&hero.body_moby, 0);
            } else {
                hero_loop_sound_start(0, (s32)*(void **)&hero.body_moby, 0x17);
            }
            if (frame_counter & 1) {
                *(vu0_q *)scratch_b = *(vu0_q *)scratch_a;
                vec_scale((s32)scratch_c, (s32)&hero.vel, 0.4f);
                trail_yaw = angle_add(hero.zip_heading, rand_range_signed(0.0f, 0.5235988f));
                trail_speed = rand_range(0.0f, 0.080000006f);
                scratch_c[0] += fast_cos(trail_yaw) * trail_speed;
                scratch_c[1] += fast_sin(trail_yaw) * trail_speed;
                scratch_c[2] = rand_range(0.060000002f, 0.10000001f);
                scratch_c[3] = -0.014f;
                particle_spawn_spark((s32)scratch_b, (s32)scratch_c, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(hero.zip_spline, (s32)scratch_a, (s32)&hero.zip_found_point, (s32)&hero.zip_segment, (s32)&hero.zip_position, 999.0f, hero.zip_rail_flags, 8.0f, 2.5f);
        if (hero.zipline_end_frames != 0) {
            hero.zipline_end_frames++;
            *(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity;
            hero.intended_vel.z = hero.intended_vel.z - 0.0088f;
            break;
        }
        spline_advance(hero.zip_spline, (s32)scratch_b, (s32)&hero.zip_segment, (s32)&hero.zip_position, hero.zipline_speed, hero.zip_rail_flags);
        path_next_point = step_index(hero.zip_spline, hero.zip_segment, 1, hero.zip_rail_flags);
        vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)((u8 *)hero.zip_spline + path_next_point * 16 + 0x10), (vu0_v4 *)scratch_b);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (hero.zip_segment == path_next_point) {
                hero.zipline_end_frames = 1;
                break;
            }
        } else {
            hero.zip_heading = fast_atan2(scratch_c[0], scratch_c[1]);
            hero.zip_slope = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        *(vu0_q *)&hero.zip_last_step = *(vu0_q *)scratch_c;
        ((HeroUpdateStateFloranaHero *)((struct Hero *)((s8 *)&hero)))->q[0x190/16] = *(vu0_q *)scratch_c;
        hero.move_angle = hero.zip_heading;
        hero_turn_towards(0, 0.02592f, 0.28800002f, 0.12915437f);
        approach_float((s32)&hero.zipline_speed, 0.28000003f, 0.0036000002f);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_b, (vu0_v4 *)&hero.zip_found_point);
        vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)&hero.zip_found_point, (vu0_v4 *)scratch_a);
        spFC = -vec_length((s32)scratch_c);
        game_spring((s32)&spFC, (s32)&hero.zip_hand_dist, 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        path_offset_length = vec_length((s32)scratch_c);
        if (path_offset_length < hero.zip_hand_dist) {
            hero.zip_hand_dist = path_offset_length;
        }
        if (hero.zip_hand_dist < path_offset_length) {
            vec_set_length((s32)scratch_c, (s32)scratch_c, hero.zip_hand_dist);
        }
        vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)scratch_c);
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
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((vu0_v4 *)&scratch_block[8], (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.state == 0x19) {
            vec3_cross((s32)scratch_block, (s32)&hero.down, (s32)&scratch_block[8]);
        } else {
            vec3_cross((s32)scratch_block, (s32)&scratch_block[8], (s32)&hero.down);
        }
        vec_set_length((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((vu0_v4 *)&scratch_block[4], (vu0_v4 *)&hero.pos, (vu0_v4 *)scratch_block);
        if (hero_detect_ledge((s32)&hero.pos, (s32)&hero.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)&scratch_block[4], (s32)&hero.rot, (s32)scratch_a) != 0) {
            vec_sub_ba((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_a, (vu0_v4 *)&hero.pos);
            vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero_ledge_shimmy_frame_speeds[(s32)hero.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        if (hero.state == 0x2C) {
            f32 p2C;
            p2C = 0.0f;
            if (hero.ground_clearance > 4.0f) {
                p2C = 0.43633232f;
            }
            *(vu0_q *)scratch_a = *(vu0_q *)&hero.rot;
            angle_spring((s32)&scratch_a[1], p2C, (s32)&hero.unk_A4, 0.028800001f, 0.43200004f, 0.05235988f, 0);
            angle_spring((s32)scratch_a, 0.0f, (s32)&hero.rot_spring_velocity, 0.028800001f, 0.43200004f, 0.05235988f, 0);
            hero_rotate_about_centre(hero.rot_spring_velocity, hero.unk_A4, 0.0f);
            if (hero.ground_clearance > 1.0f) {
                hero.substate = 1;
            }
        }
        hero_walk_target();
        if (hero.land_lockout == 0) {
            hero_state_movement_vidcomic();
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
    case 0xB0:
        {
        f32 lean;
        f32 stick_lean;
        f32 tB0;
        f32 stick_yaw_error;
        f32 joint_gain;
        f32 joint_damping;
        f32 old_target_yaw;
        joint_damping = 0.25f;
        hero_stick_move_vidcomic(0.16000001f, 0);
        joint_gain = 0.015f;
        old_target_yaw = hero.move_angle;
        hero.move_angle = ((struct Hero *)camera_yaw_vidcomic)->facing_dir.x;
        hero_turn_towards(0, 0.011520001f, 0.43200004f, 0.08726647f);
        hero.move_angle = old_target_yaw;
        hero_air_steer(0.006f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(joint_gain, joint_damping);
        hero_chest_spring_set_gains(joint_gain, joint_damping);
        hero_neck_spring_set_gains(0.008f, joint_damping);
        lean = hero.turn_left * 0.7f;
        if (lean > 1.2f) {
            lean = 1.2f;
        } else if (lean < -1.2f) {
            lean = -1.2f;
        }
        hero_joint_springs[0].targets.x = -lean * 0.52f;
        if (hero_joint_springs[0].targets.x > 0.28f) {
            hero_joint_springs[0].targets.x = 0.28f;
        } else if (hero_joint_springs[0].targets.x < -0.28f) {
            hero_joint_springs[0].targets.x = -0.28f;
        }
        hero_joint_springs[3].targets.z = lean * 1.2f;
        hero_joint_springs[1].targets.z = lean * 0.58f;
        hero_joint_springs[2].targets.x = lean * -0.28f;
        if (hero_joint_springs[3].targets.z > 0.6f) {
            hero_joint_springs[3].targets.z = 0.6f;
        } else if (hero_joint_springs[3].targets.z < -0.6f) {
            hero_joint_springs[3].targets.z = -0.6f;
        }
        hero_joint_springs[3].targets.x = fabs_asm(lean) * 0.16f;
        hero_joint_springs[0].targets.y = angle_add(hero_joint_springs[0].targets.y, -0.12217305f);
        if (hero.stick_mag > 0.1f) {
            stick_yaw_error = angle_sub(hero.move_angle, hero.rot.z);
            stick_lean = hero.stick_mag * 0.61086524f;
            hero_joint_springs[0].targets.x = -fast_sin(stick_yaw_error) * stick_lean;
            hero_joint_springs[0].targets.y = angle_add(hero_joint_springs[0].targets.y, fast_cos(stick_yaw_error) * stick_lean);
            if (hero_joint_springs[0].targets.x > 0.47123888f) {
                hero_joint_springs[0].targets.x = 0.47123888f;
            } else if (hero_joint_springs[0].targets.x < -0.47123888f) {
                hero_joint_springs[0].targets.x = -0.47123888f;
            }
            if (hero_joint_springs[0].targets.y > 0.47123888f) {
                hero_joint_springs[0].targets.y = 0.47123888f;
            } else if (hero_joint_springs[0].targets.y < -0.47123888f) {
                hero_joint_springs[0].targets.y = -0.47123888f;
            }
        }
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.028f);
        if (hero_up_component((s32)&hero.intended_vel) < -0.22000001f) {
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, -0.22000001f);
        }
        }
        break;
    /* State 8 falls slowly while steering, probably gliding. */
    case 0x8:
        {
        f32 glide_speed;
        f32 fall_scale;
        f32 fall_scale_override;
        f32 glide_up_speed;
        if (hero_item_in_slot(3) == 2) {
            s32 glide_sound_slot = hero.effect;
            if (glide_sound_slot != -1) {
                struct SoundSlot *voice = (struct SoundSlot *)((u8 *)sound_slots_base + (glide_sound_slot << 7));
                if ((voice->owner == hero.body_moby) && (voice->state != 0)) {
                    sound_stop(glide_sound_slot);
                }
            }
            hero.effect = -1;
            hero_loop_sound_start(3, (s32) *(void **)&hero.body_moby, 2);
        } else {
            s32 other_sound_slot = hero.pack_sound_slot;
            if (other_sound_slot != -1) {
                struct SoundSlot *voice = (struct SoundSlot *)((u8 *)sound_slots_base + (other_sound_slot << 7));
                if ((voice->owner == hero.body_moby) && (voice->state != 0)) {
                    sound_stop(other_sound_slot);
                }
            }
            hero.pack_sound_slot = -1;
            hero_loop_sound_start(4, (s32) *(void **)&hero.body_moby, 0xD);
        }
        glide_speed = 0.060000002f;
        if (hero.item_slots[3].item == 3) {
            glide_speed = 0.10000001f;
        }
        fall_scale_override = hero.sink_override;
        fall_scale = 0.72f;
        if (fall_scale_override != 0.0f) {
            fall_scale = fall_scale_override;
        }
        glide_up_speed = hero_up_component((s32)&hero.intended_vel);
        hero_stick_move_vidcomic(glide_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel);
        game_spring((s32)&glide_up_speed, (s32)hero.unk_A18, -glide_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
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
        s32 attack_end_frame;
        s32 attack_frames;
        s32 attack_state;
        f32 saved_speed;
        f32 swing_frame;
        f32 speed_cap;
        s32 swing_hit_count;
        s32 swing_hit_index;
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
                hero_stick_move_vidcomic(0.12340001f, 0);
            }
            hero_stick_move_vidcomic(hero.jump_air_max, 0);
        }
        if (hero.state == 0x12) {
            if (hero.state_timer == 0x11) {
                hero_water_splash(3, 0x10, 1);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, 0.35f);
                }
            }
            swing_frame = hero.anim_frame;
            if ((swing_frame >= 4.0f) && (swing_frame <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        attack_end_frame = hero.jump_push_frames;
        attack_frames = hero.state_timer;
        if (attack_frames == attack_end_frame) {
            *(vu0_q *)(&*(vu0_q *)&hero.takeoff_pos) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
        }
        if ((hero.landed_frames != 0) || ((attack_frames < attack_end_frame) && (attack_state = hero.state, (attack_state != 0xB)) && (attack_state != 0x10) && (attack_state != 0xC) && (attack_state != 0x11) && (attack_state != 0x1B) && (attack_state != 0x48))) {
            if (hero.strafe_flag_wade2 != 0) {
                hero_ground_move();
                if ((hero.state == 0xA) && (hero.state_timer < 8) && (hero.forward_speed < 0.14000001f)) {
                    f32 push7 = 0.014f;
                    hero.intended_vel.x += fast_cos(hero.rot.z) * push7;
                    hero.intended_vel.y += fast_sin(hero.rot.z) * push7;
                    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.intended_vel;
                }
            } else {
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
                s32 frames_9 = hero.state_timer;
                if (frames_9 < (hero.jump_push_frames + 3)) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) frames_9 * 0.0064000003f);
                }
            }
            if (hero.state == 0xA) {
                s32 frames_a = hero.state_timer;
                if (frames_a < 0x1C) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) frames_a * 0.021200001f);
                }
            }
            if ((hero.state_timer < 8) && (hero.stick_mag > 0.2f)) {
                *(vu0_q *)(scratch_a) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
                hero_offset_up((s32)scratch_a, (s32)scratch_a, 0.5f);
                hero_offset_forward((s32)scratch_b, (s32)scratch_a, 0.95f);
                if (coll_line((s32)scratch_a, (s32)scratch_b, 4, (s32) *(void **)&hero.body_moby, 0) != 0) {
                    hero.jump_blocked_ahead = 1;
                }
            }
            }
        } else {
            hero_state_movement_vidcomic();
            if (hero.state == 0x12) {
                speed_cap = vec_length_xy((s32)&hero.intended_vel);
                if (speed_cap > 0.07400001f) {
                    speed_cap = 0.07400001f;
                }
                set_vector_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, speed_cap);
            }
        }
        {
        f32 ground_height = hero.ground_z;
        f32 stored_height = hero.smoothed_ground_z;
        if (stored_height < ground_height) {
            f32 raised_height = stored_height + 0.120000005f;
            hero.smoothed_ground_z = raised_height;
            if (ground_height < raised_height) {
                hero.smoothed_ground_z = ground_height;
            }
        }
        }
        {
        f32 hero_z = hero.pos.z;
        if (hero_z < hero.smoothed_ground_z) {
            hero.smoothed_ground_z = hero_z;
        }
        }
        if ((hero.jump_push_frames < hero.state_timer) && (hero_up_component((s32)&hero.intended_vel) < 0.001f) && ((hero.velocity_keys_active == 0) || (hero.state_timer > hero.velocity_keys_end_frame)) && ((hero.state != 0xE) || (hero.state_timer >= 0xF))) {
            f32 a428 = hero.jump_apex_gravity;
            hero.past_jump_apex = 1;
            if (a428 != 0.0f) {
                hero.air_gravity = a428;
            }
        }
        if (hero.body_kind == 0) {
            hero_body_twist();
        }
        if (hero.body_kind == 1) {
            hero_body_twist_clank();
        }
        attack_state = hero.state;
        if ((attack_state == 0x10) || (attack_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xB) ? 0 : 2);
            }
        }
        if (hero.state == 0x86) {
            update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xC) ? 0 : 2);
        }
        if ((hero.state == 0x10) && (hero.state_timer >= 8) && (hero.anim_frame < 28.0f)) {
            hero_point_local((s32)scratch_a, 0.8f, 0.0f, 0.3f, 1);
            swing_hit_count = ball_damage((s32)scratch_a, 0, 0.9f, (s32) *(void **)&hero.body_moby, 0);
            if (swing_hit_count != 0) {
                vec_scale((s32)scratch_b, (s32)&hero.vel, 7.0f);
                for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                    if (moby_is_class_500_to_540(((s32 *)coll_hit_mobys_vidcomic)[swing_hit_index]) != 0) {
                        damage_queue_add(((s32 *)coll_hit_mobys_vidcomic)[swing_hit_index], (s32) hero.body_moby, 0x10000, (s32)&hero.pos, (s32)scratch_b, 1.0f);
                    }
                }
            }
        }
        if ((hero.state == 0x38) && (hero.past_jump_apex == 0) && (hero.intended_vel.z > 0.030000001f)) {
            hero_burn_particles();
        }
        hero_jump_vertical();
        hero_detect_wall();
        }
        break;
    case 0x16:
    case 0xB1:
        {
        f32 brake_speed;
        f32 brake_step;
        brake_speed = hero_frame_length_xy((s32)&hero.intended_vel);
        brake_step = 0.0016000001f;
        if ((hero.air_frames == 0) && (hero.state_timer >= 9)) {
            brake_step = 0.004f;
        }
        brake_speed = brake_speed - brake_step;
        if (brake_speed < 0.0f) {
            brake_speed = 0.0f;
        }
        if (hero.walk_slow_flag != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, brake_speed);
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
        f32 pull_distance;
        f32 pull_accel_scale;
        s32 nearby_count;
        s32 nearby_index;
        struct Moby *nearby_moby;
        vec_sub_ab((vu0_v4 *)scratch_a, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        hero.move_angle = fast_atan2(scratch_a[0], scratch_a[1]);
        if (level_custom_gravity != 0) {
            pull_distance = vec_length((s32)scratch_a);
        } else {
            pull_distance = vec_length_xy((s32)scratch_a);
        }
        if (pull_distance > 0.3f) {
            if (level_custom_gravity != 0) {
                struct Hero *gravity_hero = (struct Hero *)((s8 *)&hero);
                gravity_hero->stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&gravity_hero->move_dir.x) = *(vu0_q *)(&*(vu0_q *)&gravity_hero->pose_target_dir);
                gravity_hero->speed_target = pull_distance;
                if (pull_distance < hero_state66_pull_params_vidcomic[2]) {
                    gravity_hero->speed_target = hero_state66_pull_params_vidcomic[1] * 0.020000001f;
                } else {
                    gravity_hero->speed_target = hero_state66_pull_params_vidcomic[5] * 0.020000001f;
                }
            } else {
                struct Hero *flat_hero = (struct Hero *)((s8 *)&hero);
                flat_hero->stick_mag = 1.0f;
                flat_hero->move_angle = fast_atan2(scratch_a[0], scratch_a[1]);
                flat_hero->speed_target = pull_distance;
                if (pull_distance < hero_state66_pull_params_vidcomic[2]) {
                    flat_hero->speed_target = hero_state66_pull_params_vidcomic[1] * 0.020000001f;
                } else {
                    flat_hero->speed_target = hero_state66_pull_params_vidcomic[5] * 0.020000001f;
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
        pull_accel_scale = 1.0f;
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
        hero_approach_speed(pull_accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)&hero.move_dir);
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero.body_kind == 0) {
            hero_wall_slide_vidcomic(0);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        *(vu0_q *)scratch_b = *(vu0_q *)(&*(vu0_q *)&hero.pickup_point);
        nearby_count = ball_damage((s32)scratch_b, 0, hero.radius + 0.2f, (s32) *(void **)&hero.body_moby, 0);
        for (nearby_index = 0; nearby_index < nearby_count; nearby_index++) {
            nearby_moby = ((void **)coll_hit_mobys_vidcomic)[nearby_index];
            if ((nearby_moby != 0) && (nearby_moby->oclass == 0xCB)) {
                damage_queue_add((s32)nearby_moby, (s32) hero.body_moby, 0x10000, (s32)&hero.pickup_point, (s32)zero_vector, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((vu0_v4 *)scratch_a, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        if (vec3_dot((s32)scratch_a, (s32)&hero.momentum) < 0.0f) {
            qzero((vu0_v4 *)&hero.momentum);
        }
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.0108f);
        hero_wall_slide_vidcomic(0);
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
            hero_wall_slide_vidcomic(0);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x6A:
        qzero((vu0_v4 *)hero_intended_velocity);
        if (((struct Hero *)(hero_intended_velocity - 0xF0))->quicksand_height - ((struct Hero *)(hero_intended_velocity - 0xF0))->pos.z > (f32)((struct Hero *)(hero_intended_velocity - 0xF0))->sink_jump_count * 0.5f) {
            hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
            hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.0050000004f);
        } else {
            hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
            hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        }
        break;
    case 0x7D:
        qzero((vu0_v4 *)hero_intended_velocity);
        hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
        hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        break;
    case 0x7E:
        hero_sink_smoke();
        qzero((vu0_v4 *)hero_intended_velocity);
        hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
        hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        break;
    case 0x7F:
        qzero((vu0_v4 *)hero_intended_velocity);
        ((f32 *)hero_intended_velocity)[2] = -0.007f;
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_wall_slide_vidcomic(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x4D:
        {
        struct HeroAttackRow *combo_info;
        s32 combo_target;
        f32 combo_distance;
        s32 hand_point;
        f32 lunge_speed;
        combo_target = hero.melee_target;
        combo_info = &hero_attack_rows[hero.attack_record];
        hero.speed_target = 0.0f;
        lunge_speed = 0.09f;
        if (combo_target != 0) {
            combo_distance = vec_distance_xy((s32)&hero.pos, combo_target + 0x10);
            if (combo_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (combo_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (combo_info->step == 0) {
            if (hero.anim_frame < 7.5f) {
                hero.speed_target = lunge_speed;
            }
        } else if (combo_info->step == 1) {
            if (hero.anim_frame < 7.5f) {
                hero.speed_target = lunge_speed;
            }
        }
        if ((hero.anim_changing == 0) && ((f32)combo_info->hit_from <= hero.anim_frame) && (hero.anim_frame <= (f32)combo_info->hit_to)) {
            hand_point = 2;
            if (combo_info->step == 1) {
                hand_point = 0;
            }
            moby_point_position((s32)*(void **)&hero.body_moby, hand_point, (s32)scratch_b);
            moby_point_position((s32)*(void **)&hero.body_moby, hand_point | 1, (s32)scratch_c);
            vec_add_ab((vu0_v4 *)scratch_a, (vu0_v4 *)scratch_b, (vu0_v4 *)scratch_c);
            vec_scale((s32)scratch_a, (s32)scratch_a, 0.5f);
            ball_damage_pushed((s32)*(void **)&hero.body_moby, 0.25f, (s32)scratch_a, 0x10000, 1.0f, 1.0f, 0, 1, 0);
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
        hero_stick_move_vidcomic(0.040000003f, 0);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.19896755f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.028800003f);
        break;
    case 0x4E:
        hero.move_angle = hero.downhill_yaw;
        hero.speed_target = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x4F:
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0048f);
        break;
    case 0x41:
        hero_stick_move_vidcomic(0.06600001f, 0);
        if (hero.land_lockout == 0) {
            hero_state_movement_vidcomic();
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
        f32 turn_rate_cap;
        f32 air_stick_angle;
        f32 reverse_speed_cap;
        hero_stick_move_vidcomic(0.06600001f, 0);
        turn_rate_cap = 0.19896755f;
        turn_gain = 0.04752f;
        if (hero.skid != 0) {
            turn_rate_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        hero_turn_towards(0, turn_gain, 0.21600002f, turn_rate_cap);
        hero_approach_speed(0.014800001f, 0.012f);
        if (hero.speed_own_b < 0.014f) {
            hero.run_turning = 1;
            if ((fabs_asm(hero.turn_left) > 1.7453293f) && (hero.stick_mag > 0.8f)) {
                hero.skid = 1;
            }
        }
        air_stick_angle = pad_stick_angle_back(0, 0);
        if (angle_between(air_stick_angle, pad_stick_angle_back(2, 0)) > 2.6179938f) {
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
                reverse_speed_cap = 0.06600001f - fabs_asm(hero.turn_left) * 0.080000006f / 3.1415927f;
                if (reverse_speed_cap < 0.0f) {
                    reverse_speed_cap = 0.0f;
                }
                if (reverse_speed_cap < hero.speed_target) {
                    hero.speed_target = reverse_speed_cap;
                }
            }
        }
        if (hero.run_turning != 0) {
            hero_velocity_along(hero.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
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
        f32 slowed_speed;
        slowed_speed = vec_length_xy((s32)&hero.intended_vel);
        if (hero.air_frames != 0) {
            slowed_speed *= 0.94f;
        } else {
            slowed_speed *= 0.76f;
        }
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, slowed_speed);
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
        vec_sub_ab((vu0_v4 *)&scratch_block[8], (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.state == 0x49) {
            vec3_cross((s32)scratch_block, (s32)&hero.down, (s32)&scratch_block[8]);
        } else {
            vec3_cross((s32)scratch_block, (s32)&scratch_block[8], (s32)&hero.down);
        }
        vec_set_length((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((vu0_v4 *)&scratch_block[4], (vu0_v4 *)&hero.pos, (vu0_v4 *)scratch_block);
        if (hero_detect_ledge((s32)&hero.pos, (s32)&hero.rot, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)&scratch_block[4], (s32)&hero.rot, (s32)scratch_a) != 0) {
            vec_sub_ba((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_a, (vu0_v4 *)&hero.pos);
            vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, hero_state49_sidestep_frame_speeds_vidcomic[(s32)hero.anim_frame] * 0.5f);
        }
        }
        break;
    /* States 0x9A-0xAE belong to the vidcomic levels; several hold him facing along one axis
       (yaw 0 or pi). */
    case 0x9D:
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_wall_slide_vidcomic(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        vidcomic_melee_lunge();
        vidcomic_melee_hit();
        hero_edge_stop(2.0f, 0.0f, 1.4f);
        break;
    case 0x9A:
    case 0x9F:
    case 0xA0:
    case 0xA3:
    case 0xAE:
        if (angle_between(hero.rot.z, 0.0f) < 1.5707964f) {
            hero.move_angle = 0.0f;
        } else {
            hero.move_angle = 3.1415927f;
        }
        hero_turn_towards(0, 0.08208001f, 0.38880002f, 0.47822025f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_wall_slide_vidcomic(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0xAB:
        {
        f32 climb_speed;
        f32 climb_stick;
        s32 climb_dir;
        approach_float((s32)&hero.pos, ((HeroUnk1B30 *)hero.unk_1B30)->target, 0.22000001f);
        climb_stick = hero.stick_y;
        qzero((vu0_v4 *)&hero.intended_vel);
        climb_speed = vidcomic_climb_speed * 0.020000001f;
        climb_dir = 0;
        if (fabs_asm(climb_stick) > 0.3f) {
            if (climb_stick > 0.0f) {
                s32 *path_points;
                s32 iAB;
                hero.intended_vel.z = climb_speed;
                path_points = (s32 *)hero.unk_1B30;
                climb_dir = 1;
                iAB = (path_points[0] - 1) * 16;
                if (((HeroUpdateStateVidcomicIAB *)((u8 *)path_points + iAB))->unk_18 - 0.1f < hero.pos.z) {
                    hero.intended_vel.z = 0.0f;
                }
            } else {
                climb_dir = -1;
                hero.intended_vel.z = -climb_speed * 2.0f;
            }
        }
        if (climb_dir == 0) {
            u8 climb_sequence = hero.body_moby->cur_seq;
            if ((climb_sequence != 0x36) && (climb_sequence != 0x3D)) {
                hero_anim_set(0x36, 0, 7.0f);
            }
            if (hero.anim_flags & 2) {
                if (hero.body_moby->cur_seq == 0x36) {
                    if (rand_int(0, 100) > 0x46) {
                        hero_anim_set(0x3D, 0, 9.0f);
                    }
                } else {
                    if (rand_int(0, 100) > 0x46) {
                        hero_anim_set(0x36, 0, 9.0f);
                    }
                }
            }
        } else if (climb_dir == 1) {
            if (hero.body_moby->cur_seq != 0x37) {
                hero_anim_set(0x37, 7, 4.0f);
            }
        } else if (climb_dir == -1) {
            if (hero.body_moby->cur_seq != 0x37) {
                hero_anim_set(0x39, 7, 4.0f);
            }
        }
        }
        break;
    case 0xAD:
        {
        s32 ad_next_point;
        f32 path_length;
        f32 path_neg_length;
        vidcomic_hero_overhead_point((s32)scratch_a);
        spline_nearest(hero.zip_spline, (s32)scratch_a, (s32)&hero.zip_found_point, (s32)&hero.zip_segment, (s32)&hero.zip_position, 999.0f, hero.zip_rail_flags, 8.0f, 2.5f);
        if (hero.zipline_end_frames != 0) {
            hero.zipline_end_frames++;
            *(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity;
            hero.intended_vel.z = hero.intended_vel.z - 0.0088f;
            break;
        }
        spline_advance(hero.zip_spline, (s32)scratch_b, (s32)&hero.zip_segment, (s32)&hero.zip_position, hero.zipline_speed, hero.zip_rail_flags);
        ad_next_point = step_index(hero.zip_spline, hero.zip_segment, 1, hero.zip_rail_flags);
        vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)((u8 *)hero.zip_spline + ad_next_point * 16 + 0x10), (vu0_v4 *)scratch_b);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (hero.zip_segment == ad_next_point) {
                hero.zipline_end_frames = 1;
                break;
            }
        } else {
            hero.zip_heading = fast_atan2(scratch_c[0], scratch_c[1]);
            hero.zip_slope = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        hero.move_angle = hero.zip_heading;
        hero_turn_towards(0, 0.053280003f, 0.28800002f, 0.19896755f);
        approach_float((s32)&hero.zipline_speed, 0.36f, 0.0036000002f);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)scratch_b, (vu0_v4 *)&hero.zip_found_point);
        vec_sub_ba((vu0_v4 *)scratch_c, (vu0_v4 *)&hero.zip_found_point, (vu0_v4 *)scratch_a);
        path_neg_length = -vec_length((s32)scratch_c);
        game_spring((s32)&path_neg_length, (s32)&hero.zip_hand_dist, 0.0f, 0.08208001f, 0.28800002f, 0.40000004f);
        path_length = vec_length((s32)scratch_c);
        if (path_length < hero.zip_hand_dist) {
            hero.zip_hand_dist = path_length;
        }
        if (hero.zip_hand_dist < path_length) {
            vec_set_length((s32)scratch_c, (s32)scratch_c, hero.zip_hand_dist);
        }
        vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)scratch_c);
        }
        break;
    case 0xA8:
    case 0xA9:
        hero.vidcomic_turn_timer = 2;
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (hero.gravity_mode != 2) {
            StepAngleTowardTarget((s32)&hero.rot.y, 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.ledge_hang, (vu0_v4 *)&hero.pos);
        vec_clamp_length((s32)&hero.intended_vel, 0.080000006f);
        approach_float((s32)&hero.ledge_smoothed_z, hero.pos.z, 0.060000002f);
        break;
    case 0x9C:
    case 0xA1:
        {
        f32 wall_distance;
        f32 max_fall_speed;
        hero_stick_move_vidcomic(0.18f, 0);
        if (hero.land_lockout == 0) {
            hero_stick_move_vidcomic(0.18f, 0);
            hero_air_steer(0.028f);
        }
        if (hero.unk_1B3E != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0044f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0228f);
        }
        if ((hero.ground_clearance > 0.4f) || (hero.intended_vel.z > 0.0f)) {
            if ((hero.body_moby->cur_seq != 0x3A) || ((hero.anim_changing == 0) && (hero.anim_frame > 27.0f))) {
                if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
                    vidcomic_start_swing();
                }
            }
        }
        if (hero.body_moby->cur_seq != 0x3A) {
            if ((hero_wall_probe(2.5f, 2.0f, &wall_distance) != 0) && (hero_wall_probe(0.5f, 2.0f, &wall_distance) != 0) && (wall_distance < 0.1f) && (hero.wall_hit != 0) && (hero.stick_mag > 0.8f)) {
                hero.unk_1B3E = 1;
            } else {
                hero.unk_1B3E = 0;
            }
            if (hero.unk_1B3E != 0) {
                if (hero.body_moby->cur_seq != 0x2A) {
                    hero_anim_set(0x2A, 0, 6.0f);
                }
            } else {
                if (hero.body_moby->cur_seq != 0x2D) {
                    hero_anim_set(0x2D, 0, 7.0f);
                }
            }
        }
        max_fall_speed = -0.6f;
        if (hero.unk_1B3E != 0) {
            max_fall_speed = -0.20000002f;
        }
        if (hero.intended_vel.z < max_fall_speed) {
            hero.intended_vel.z = max_fall_speed;
        }
        }
        break;
    case 0x9B:
        hero_stick_move_vidcomic(0.18f, 0);
        hero_turn_towards(0, 0.08208001f, 0.38880002f, 0.47822025f);
        hero_approach_speed(0.040000003f, 0.040000003f);
        hero_velocity_along(hero.move_angle);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0xA6:
        {
        f32 charge_decel;
        hero.speed_target = 0.54f;
        hero.unk_1B20 = 0;
        hero_point_local((s32)scratch_b, 2.7f, 0.0f, 0.5f, 1);
        hero_point_local((s32)scratch_a, 2.7f, 0.0f, 2.2f, 1);
        if (coll_line((s32)scratch_b, (s32)scratch_a, 2, 0, 0) != 0) {
            hero.unk_1B20 = 1;
        }
        charge_decel = 0.028f;
        if (hero.state_timer >= 5) {
            hero_point_local((s32)scratch_a, 2.7f, 0.0f, 0.5f, 1);
            hero_point_local((s32)scratch_b, 2.7f, 0.0f, -1.0f, 1);
            if (coll_line((s32)scratch_a, (s32)scratch_b, 2, 0, 0) == 0) {
                hero.speed_target = 0.0f;
                charge_decel = 0.068f;
            }
        }
        if (hero_edge_stop(1.5f, 0.0f, 1.0f) != 0) {
            hero.unk_1B22 = 1;
        }
        if ((hero.state_timer >= 7) && (hero.wall_hit != 0) && (hero.speed_own_a < 0.010000001f)) {
            hero.unk_1B22 = 1;
        }
        if ((hero.unk_1B20 == 0) && (hero.state_timer >= 7)) {
            hero.speed_target = 0.0f;
        }
        hero_approach_speed(0.22800002f, charge_decel);
        hero_velocity_along(hero.rot.z);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        }
        break;
    case 0x9E:
        {
        f32 skid_speed;
        f32 skid_step;
        skid_speed = hero_frame_length_xy((s32)&hero.intended_vel);
        skid_step = 0.002f;
        if ((hero.air_frames == 0) && (hero.state_timer >= 9)) {
            skid_step = 0.004f;
        }
        skid_speed -= skid_step;
        if (skid_speed < 0.0f) {
            skid_speed = 0.0f;
        }
        hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, skid_speed);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.016f);
            hero_slide_off_steep_surface();
        } else {
            hero.intended_vel.z = -0.012f;
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        hero_wall_slide_vidcomic(0);
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        break;
    case 0x57:
    case 0x7B:
        hero.move_angle = hero.downhill_yaw;
        hero.speed_target = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x58:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    case 0x53:
        hero_stick_move_vidcomic(0.10000001f, 0);
        if (hero.land_lockout == 0) {
            hero_state_movement_vidcomic();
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
        f32 yaw_error_abs;
        f32 air_accel_scale;
        f32 stick_amount;
        yaw_error_abs = angle_between(hero.rot.z, hero.move_angle);
        hero_stick_move_vidcomic(0.10000001f, 0);
        if (hero.speed_target < 0.055000007f) {
            hero.speed_target = 0.055000007f;
        }
        air_accel_scale = 1.0f;
        air_accel_scale -= yaw_error_abs * 0.3f;
        stick_amount = hero.stick_mag + 0.35f;
        if (air_accel_scale < 0.0f) {
            air_accel_scale = 0.0f;
        }
        hero_turn_towards(0, stick_amount * 0.050400004f, 0.14400001f, stick_amount * 0.16406097f);
        hero_approach_speed(air_accel_scale * 0.014800001f, 0.012f);
        if ((hero.run_turning != 0) && (hero.gravity_boots_on == 0)) {
            hero_velocity_along(hero.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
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
        f32 damped_speed;
        damped_speed = vec_length_xy((s32)&hero.intended_vel);
        if (hero.air_frames != 0) {
            damped_speed *= 0.98800004f;
        } else {
            damped_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, damped_speed);
        hero.intended_vel.z = 0;
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.004f);
        }
        }
        break;
    case 0x37:
        if (hero.body_moby->cur_seq == 0x3F) {
            hero_turn_towards(0, 0.19728f, 0.36f, 0.2443461f);
        } else {
            hero_turn_towards(0, 1.44f, 0.14400001f, 0.4886922f);
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    }
    if (start_substate != hero.substate) {
        hero.substate_frames = 0;
    }
    if (start_sequence != (ratchet_moby->cur_seq)) {
        hero.anim_frames_played = 0;
    }
}


/* localdecomp:end func_L30_004C4318 */
