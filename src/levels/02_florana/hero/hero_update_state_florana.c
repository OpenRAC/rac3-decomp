#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/pad.h"
#include "structs/florana_records.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/sound.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"
#include "pvars/shared_hero.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L02_004CAF58 */
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_state_movement_florana(void);
extern void hero_burn_particles(void);
extern struct Pad *hero_pad;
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
extern s32 level_frame_count;
extern s32 water_tiles;
extern s32 water_tile_count;
extern struct CameraTransform camera_transform_florana[];
extern u8 camera_yaw_florana[];
extern u8 collision_sphere_hits[];
extern struct HeroJointSpring hero_joint_springs[];
extern struct HeroAttackData hero_attack_data_florana[];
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
extern void hero_hands_point(s32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_spark(s32, s32, s32, f32, f32);
extern void spline_nearest(s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern void spline_advance(s32, s32, s32, s32, f32, s32);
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
extern void hero_change_state_florana(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);

extern void hero_strafe_walk(void);
extern s32 anim_frame_crossed(f32);
extern s32 pad_button_for(s32, s32);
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
extern void hero_air_steer(f32);
extern void hero_jump_vertical(void);
extern void hero_auto_aim(f32, f32, f32);
extern void hero_body_twist(void);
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
extern s32 hero_ledge_search(s32, s32, s32);
extern f32 D_L02_001DBCC4[] __attribute__((section(".sdata")));
extern s32 zero_vector[2];
extern f32 vec3_dot(s32, s32);

extern f32 D_L02_001DA480[];
extern s32 hero_l02_idle_sequence(s32);
extern void hero_wall_push_out(s32);

#include "vu0.h"


/*
 * Runs one frame of the hero's current state on Florana: depending on the state number it picks
 * animations, turns and accelerates him, applies gravity and slopes, and spawns effects. It zeroes
 * the timer when the sub-state changed during the frame, and the one when the animation changed.
 */
void hero_update_state_florana(void) {
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 vec_c[4] __attribute__((aligned(16)));
    f32 vec_d[4] __attribute__((aligned(16)));
    f32 work_mtx[16] __attribute__((aligned(16)));
    s32 scaled_time;
    s32 speed_cap;

    s32 entry_sub_state;
    s32 entry_sequence;
    f32 anim_rate;
    f32 decel_scale;
    f32 pitch_target;
    f32 ticks_to_stop;
    f32 decel;
    s32 turn_sequence;
    s32 velocity;
    u32 cur_state;
    u32 move_state;
    u8 sequence;
    struct Moby *body_moby;
    struct Moby *ratchet_moby;

    entry_sub_state = hero.substate;
    ratchet_moby = hero.body_moby;
    entry_sequence = (s32) (ratchet_moby->cur_seq);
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
        hero_stick_move(1.0f, 0);
        cur_state = hero.state;
        if ((cur_state == 1) || (cur_state == 0x1D)) {
            if (hero.look_cam_ready != 0) {
                (*(vu0_q*)vec_a) = 0;
                vec_a[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)((s8 *)&hero)) + 0x190), (s32)((vu0_q*)vec_a), (s32)&camera_yaw_florana[0x368]);
                hero.move_angle = ((struct Hero *)camera_yaw_florana)->facing_dir.x;
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((hero.hold_type != 0) && (hero.state_timer == 100)) {
                    if (usage_records[18].count < 0xFFFF) {
                        usage_records[18].count++;
                    }
                    scaled_time = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (usage_records[18].maximum < scaled_time) {
                        usage_records[18].maximum = scaled_time;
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
                    anim_rate = fabs_asm(hero.yaw_rate) * 5.0f / 6.0f / 0.06632252f;
                    hero.anim_rate = anim_rate;
                    if (anim_rate < 0.55f) {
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
            move_state = hero.state;
            hero.speed_target = 0.0f;
            if (move_state == 3) {
                decel_scale = hero.move_slope + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = hero.body_moby;
                decel = decel_scale * 0.0108f;
                hero.decel = decel;
                if ((body_moby->prev_seq) == (body_moby->cur_seq)) {
                    ticks_to_stop = hero.speed_own_b / decel;
                    if ((ticks_to_stop > 4.0f) && ((f32) (body_moby->cur_key) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, ticks_to_stop, 0.5f, -1.0f);
                        if (hero.anim_rate > 1.1f) {
                            hero.anim_rate = 1.1f;
                        }
                    } else if ((f32) hero.body_moby->cur_key > 6.5f) {
                        hero.anim_rate = 1.0f;
                    }
                }
            } else if (move_state == 4) {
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
                hero_wall_push_out(0);
                if (hero.air_frames == 0) {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)((s8 *)&hero)) + 0xF0, (s32) ((void*)((s8 *)&hero)) + 0x130, 0.010000001f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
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
    /* States 0x32 to 0x34 are probably underwater swimming: the face buttons pitch the hero up
       to about 78 degrees and particles rise off him. */
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 pitch_rate_cap;
        s32 swim_state;
        f32 drift_speed_now;
        f32 strongest_press;
        f32 glide_speed;
        f32 old_pitch;
        f32 pitch_change;
        f32 neg_pitch;
        f32 roll_target;
        s32 delay_min;
        s32 delay_max;
        s32 tA2;
        struct Moby *gear_moby;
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
                struct SoundSlot *sound_record = (struct SoundSlot *)((u8 *)sound_slots_base + (sound_slot << 7));
                if (sound_record->owner == hero.body_moby) {
                    if (sound_record->state != 0) {
                        sound_stop(sound_slot);
                    }
                }
            }
            }
            hero.sound_slot = -1;
        }
        if (hero.splash_effect_timer != 0) {
            s32 bubble_count;
            timer_tick_short((s32) (((void*)((s8 *)&hero)) + 0x9CA));
            bubble_count = (s32) ((u16) hero.splash_effect_timer << 0x10) >> 0x12;
            hero_spawn_motion_particles((bubble_count >= 9) ? 8 : bubble_count, 0, 0);
        }
        if ((hero.state == 0x32) && (hero.anim_changing == 0)) {
            f32 ground_clearance = hero.anim_frame;
            if (ground_clearance > 0.0f) {
                if (ground_clearance < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (hero.state == 0x33) {
            if (hero.prev_state == 0x34) {
                s32 ticks_in_state = hero.state_timer;
                if (ticks_in_state < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - ticks_in_state) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 sub_state = hero.substate;
        if (sub_state == 1) {
            s32 surface_ticks;
            if (hero.state_timer == sub_state) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, -0.3f);
                }
                hero.splash_effect_timer = 0x3A;
            }
            surface_ticks = hero.swim_dive_time + 1;
            hero.swim_dive_time = surface_ticks;
            if (surface_ticks >= 0x22) {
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
            strongest_press = hero_pad->analog[11];
        } else {
            strongest_press = hero_pad->analog[10];
        }
        pitch_rate_cap += strongest_press * 0.010471976f;
        if (((*(long *)&hero_pad->held & 0xC0) == 0x80) || (hero.substate == 1)) {
            pitch_target = hero_pad->analog[11] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->terminal_id != 0x79) {
                s32 positive_hold_ticks = hero.swim_hold_square + 1;
                hero.swim_hold_cross = 0;
                pitch_target = (f32) (s16) positive_hold_ticks * 0.5f / 17.0f + 0.5f;
                hero.swim_hold_square = positive_hold_ticks;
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
                s32 negative_hold_ticks = hero.swim_hold_cross + 1;
                hero.swim_hold_square = 0;
                hero.swim_hold_cross = negative_hold_ticks;
                pitch_target = (f32) (s16) negative_hold_ticks * 0.5f / 17.0f + 0.5f;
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
                s32 hard_press_ticks = hero.full_press_frames + 1;
                hero.full_press_frames = hard_press_ticks;
                if ((s16) hard_press_ticks >= 0x4C) {
                    if (usage_records[11].count < 0xFFFF) {
                        usage_records[11].count++;
                    }
                }
                scaled_time = ((s32)play_time_ticks * 5 + 2) / 6;
                if (usage_records[11].maximum < scaled_time) {
                    usage_records[11].maximum = scaled_time;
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
            if ((level_frame_count - hero.last_cross_press_frame) < 0x3A) {
                hero.swim_cross_tap_count++;
            }
            hero.last_cross_press_frame = level_frame_count;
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
            struct Hero *ratchet = (struct Hero *)((s8 *)&hero);
            moby_point_position((s32) hero.body_moby, 4, (s32)vec_a);
            (*(vu0_q*)vec_c) = 0;
            vec_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) hero.body_moby->matrix);
            vec_add_ba((vu0_v4 *)vec_a, (vu0_v4 *)vec_a, (vu0_v4 *)vec_c);
            *(vu0_q *)(vec_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((vu0_v4 *)vec_b, (vu0_v4 *)vec_b, (vu0_v4 *)vec_c);
            vec_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                delay_min = 3;
                delay_max = 9;
            } else {
                delay_min = 0x21;
                delay_max = 0x4B;
            }
            ratchet->puff_timer = rand_int(delay_min, delay_max);
        }
        if (hero.state == 0x34) {
            if (timer_tick_short((s32) (&hero.pack_particle_timer)) != 0) {
                gear_moby = hero.item_slots[3].moby;
                if (gear_moby != 0) {
                    if (gear_moby->oclass == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) gear_moby, i % 2, (s32)vec_a);
                            (*(vu0_q*)vec_c) = 0;
                            vec_c[0] = -0.15f;
                            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) hero.body_moby->matrix);
                            vec_add_ab((vu0_v4 *)vec_a, (vu0_v4 *)vec_a, (vu0_v4 *)vec_c);
                            vec_a[0] += rand_range(0.0f, 0.03f);
                            vec_a[1] += rand_range(0.0f, 0.03f);
                            vec_a[2] += rand_range(0.0f, 0.03f);
                            *(vu0_q *)(vec_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
                            vec_add_dir_from_angles((s32)vec_b, (s32)vec_b, -0.015000001f, hero.rot.z, hero.rot.y);
                            hero.pack_particle_timer = (0.14000002f - hero.speed) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)vec_a, (s32)vec_b, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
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
        neg_pitch = angle_add(-hero.rot.y, 0.0f);
        swim_state = hero.state;
        if (swim_state == 0x34) {
            dir_from_angles((s32)&hero.intended_vel, hero.speed, hero.rot.z, neg_pitch);
        } else if (swim_state == 0x32) {
            glide_speed = hero.speed * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.0f;
            if ((hero.prev_state == 0x34) && (hero.state_timer < 0xC) && (glide_speed < 0.09f)) {
                glide_speed = 0.09f;
            }
            dir_from_angles((s32)&hero.intended_vel, glide_speed, hero.rot.z, neg_pitch);
        } else if (swim_state == 0x33) {
            drift_speed_now = vec_length((s32) (&hero.momentum));
            if (hero.prev_state == 0x34) {
                approach_float((s32) &drift_speed_now, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &drift_speed_now, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, drift_speed_now);
            *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        }
        hero_wall_push_out(0);
        roll_target = hero.swim_saved_yaw_rate * fast_cos(neg_pitch) * -7.0f;
        angle_spring((s32) (&hero.rot), roll_target, (s32) (&hero.swim_bank_rate), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 bend_pitch = pitch_change * 47.0f;
        f32 bend_yaw;
        f32 bend_roll;
        hero_joint_springs[1].targets.y = bend_pitch;
        hero_joint_springs[1].targets.z = roll_target * 1.5f;
        hero_joint_springs[1].targets.x = roll_target * 1.4f;
        if (bend_pitch > 0.87266463f) {
            hero_joint_springs[1].targets.y = 0.87266463f;
        } else if (bend_pitch < -0.87266463f) {
            hero_joint_springs[1].targets.y = -0.87266463f;
        }
        bend_yaw = pitch_change * 40.0f;
        bend_roll = roll_target * 1.1f;
        hero_joint_springs[4].gain = 0.03f;
        hero_joint_springs[4].damping = 0.22f;
        hero_joint_springs[4].targets.y = bend_yaw;
        hero_joint_springs[4].targets.z = bend_roll;
        hero_joint_springs[5].gain = 0.03f;
        hero_joint_springs[5].damping = 0.22f;
        hero_joint_springs[5].targets.y = bend_yaw;
        hero_joint_springs[5].targets.z = bend_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 particle_count;
        particle_count = 0xA - (hero.state_timer / 3);
        hero_spawn_motion_particles((particle_count >= 9) ? 8 : particle_count, 0, 0);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_push_out(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        hero.intended_vel.z = 0.0f;
        func_L01_0040E728((s32)&hero.intended_vel, (s32)&hero.intended_vel, vec_length_xy((s32)&hero.intended_vel) * 0.90400004f);
        hero_wall_push_out(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 state_ticks;
        drift_speed = vec_length((s32)&hero.momentum);
        approach_float((s32)&drift_speed, 0.0f, 0.0016000001f);
        vec_set_length((s32)&hero.momentum, (s32)&hero.momentum, drift_speed);
        *(vu0_q *)(&*(vu0_q *)&hero.intended_vel) = *(vu0_q *)(&*(vu0_q *)&hero.momentum);
        if (timer_tick((s32)&hero.puff_timer) == 2) {
            moby_point_position((s32) hero.body_moby, 4, (s32)vec_a);
            (*(vu0_q*)vec_c) = 0;
            vec_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) hero.body_moby->matrix);
            vec_add_ba((vu0_v4 *)vec_a, (vu0_v4 *)vec_a, (vu0_v4 *)vec_c);
            *(vu0_q *)(vec_b) = *(vu0_q *)(&*(vu0_q *)&hero.vel);
            vec_set_length((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((vu0_v4 *)vec_b, (vu0_v4 *)vec_b, (vu0_v4 *)vec_c);
            vec_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            state_ticks = hero.state_timer;
            if (state_ticks < 0x21) {
                hero.puff_timer = rand_int(2, 4) + (hero.state_timer / 5);
            } else if (state_ticks >= 0x3B) {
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
        s32 spray_count;
        f32 swim_speed;
        f32 floor_distance;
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
            spray_count = hero.splash_effect_timer >> 3;
            hero_spawn_motion_particles((spray_count >= 7) ? 6 : spray_count, 0, 0);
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
            swim_speed = hero.speed * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.5f;
            hero.intended_vel.x = fast_cos(hero.rot.z) * swim_speed;
            {
            f32 swim_speed_y = fast_sin(hero.rot.z) * swim_speed;
            hero.intended_vel.z = 0.0f;
            hero.intended_vel.y = swim_speed_y;
            }
        } else {
            hero.speed = 0.0f;
            qzero((vu0_v4 *)&hero.intended_vel);
        }
        if ((hero.state == 0x35) && (hero.anim_changing == 0)) {
            floor_distance = hero.anim_frame;
            if ((floor_distance > 0.0f) && (floor_distance < 10.0f)) {
                hero_spawn_motion_particles(4, 1, 0);
            }
        }
        hero_decay_residual(0.00168f);
        hero_wall_push_out(0);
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
            hero_anim_set(hero_l02_idle_sequence(0), 0, 4.0f);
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
    case 0x24:
        {
        f32 target_distance;
        f32 target_yaw;
        f32 arrive_ticks;
        f32 other_root;
        s32 pull_phase;
        *(vu0_q *)vec_a = *(vu0_q *)&hero.grapple_target->position;
        target_distance = vec_distance((s32)&hero.pos, (s32)vec_a);
        hero.grapple_distance = target_distance;
        hero.target_arrival_frames = 50.0f;
        if (hero.grapple_pull_speed > 0.0f) {
            hero.target_arrival_frames = target_distance / hero.speed_own_a;
        }
        pull_phase = hero.substate;
        if (pull_phase == 0) {
            approach_float((s32)&hero.grapple_pull_speed, 0.54f, 0.032f);
            target_yaw = fast_atan2(hero.grapple_target->position.x - ratchet_moby->position.x, hero.grapple_target->position.y - ratchet_moby->position.y);
            if (hero.platform != 0) {
                if (angle_between(hero.rot.z, target_yaw) > 1.5707964f) {
                    target_yaw = angle_add(target_yaw, 3.1415927f);
                }
            }
            hero.move_angle = target_yaw;
            hero_turn_towards(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_phase == 1) {
            approach_float((s32)&hero.grapple_pull_speed, 0.0f, 0.016800001f);
        }
        if ((quadratic_solve(&arrive_ticks, &other_root, -0.008400001f, hero.grapple_pull_speed, -(hero.grapple_distance - 1.9f)) > 0) && (arrive_ticks > 0.0f)) {
            hero.target_arrival_frames = arrive_ticks;
            hero.substate = 1;
        }
        hero.unk_226 = 3;
        if (hero.target_arrival_frames < 17.0f) {
            hero.grapple_pull_ending = 1;
        }
        if (hero.grapple_pull_ending != 0) {
            StepAngleTowardTarget((s32)&hero.rot.y, 0, 0.0f, 0.07679449f);
        } else {
            f32 aim_pitch = angle_add(-fast_atan2(vec_distance_xy((s32)&hero.pos, (s32)vec_a), vec_a[2] - hero.pos.z), 1.5707964f);
            StepAngleTowardTarget((s32)&hero.rot.y, 0, aim_pitch, 0.12915437f);
        }
        vec_c[0] = fast_cos(angle_add(hero.rot.z, -1.5707964f)) * -0.57f;
        vec_c[1] = fast_sin(angle_add(hero.rot.z, -1.5707964f)) * -0.57f;
        *(s32 *)&vec_c[2] = 0;
        vec_add_ba((vu0_v4 *)vec_c, (vu0_v4 *)vec_c, (vu0_v4 *)&hero.pos);
        vec_sub_ab((vu0_v4 *)vec_b, (vu0_v4 *)((u8 *)((void *)hero.grapple_target) + 0x10), (vu0_v4 *)vec_c);
        vec_set_length((s32)&hero.intended_vel, (s32)vec_b, hero.grapple_pull_speed);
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
        *(vu0_q *)vec_a = *(vu0_q *)&hero.grapple_target->position;
        hero.grapple_distance = vec_distance((s32)&hero.pos, (s32)vec_a);
        vec_add_ba((vu0_v4 *)vec_b, (vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.intended_vel);
        vec_sub_ba((vu0_v4 *)vec_d, (vu0_v4 *)vec_b, (vu0_v4 *)vec_a);
        vec_set_length((s32)vec_d, (s32)vec_d, hero.tether_radius);
        vec_add_ba((vu0_v4 *)vec_c, (vu0_v4 *)vec_a, (vu0_v4 *)vec_d);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_c, (vu0_v4 *)&hero.pos);
        break;
    /* Swinging from an anchor moby, probably on the swingshot: a damped rope length, with a push
       timed to half a pendulum period. */
    case 0x2B:
        {
        f32 old_up_velocity;
        f32 yaw_or_ticks;
        f32 pull_rate;
        f32 length_change;
        f32 swing_speed;
        f32 planar_speed_now;
        s32 below_anchor;
        s32 swinging_forward;
        s32 swing_anim_phase;
        struct Moby *anchor_moby;
        struct SwingTargetVars *anchor_pvars;
        f32 min_planar_speed;
        f32 side_yaw;
        f32 inverse_rotation[16] __attribute__((aligned(16)));
        f32 rope[4] __attribute__((aligned(16)));
        f32 hand_offset[4] __attribute__((aligned(16)));
        if ((hero.anim_flags & 2) && ((ratchet_moby->cur_seq) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 10.0f);
            hero.anim_rate = 0.3f;
        }
        anchor_moby = hero.swing_target_moby;
        old_up_velocity = hero.intended_vel.z;
        if (anchor_moby != 0) {
            if (((void *)anchor_moby->pvar != 0) && (((HeroUpdateStateFloranaVarsView *)anchor_moby->pvar)->unk_34 != 0)) {
                yaw_or_ticks = anchor_moby->rotation.z;
                if (angle_between(yaw_or_ticks, hero.rot.z) > 90.0f) {
                    yaw_or_ticks = angle_add(yaw_or_ticks, 3.1415927f);
                }
                angle_spring((s32)&hero.swing_yaw, yaw_or_ticks, (s32)&hero.swing_yaw_vel, 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        hero.move_angle = hero.swing_yaw;
        hero_turn_towards(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((vu0_v4 *)vec_a, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10), (vu0_v4 *)&hero.pos);
        vec_set_length((s32)vec_a, (s32)vec_a, 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        qzero((vu0_v4 *)vec_c);
        vec_c[2] = hero.rot.z;
        matrix_from_angles((s32)work_mtx, (s32)vec_c);
        matrix_transpose_rotation((s32)inverse_rotation, (s32)work_mtx);
        vec4_transform((s32)vec_a, (s32)vec_a, (s32)inverse_rotation);
        vec_b[0] = -fast_atan2(sqrt_asm(vec_a[0] * vec_a[0] + vec_a[2] * vec_a[2]), vec_a[1]);
        vec_b[1] = fast_atan2(vec_a[2], vec_a[0]);
        angle_spring((s32)&hero.rot.y, vec_b[1], (s32)&hero.unk_A4, 0.057600003f, 0.28800002f, 0.19198623f, 0);
        angle_spring((s32)&hero.rot, vec_b[0], (s32)&hero.rot_spring_velocity, 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = hero.pos.z < hero.swing_target_moby->position.z;
        if (hero.swing_hooked != 0) {
            if ((below_anchor != 0) && (hero.state_timer >= 0x22) && (hero.stick_mag > 0.25f)) {
                hero_stick_move(1.0f, 0);
                pull_rate = hero.stick_mag * 0.0042000003f;
                if (pull_rate > 0.10000001f) {
                    pull_rate = 0.10000001f;
                }
                vec_d[0] = fast_cos(hero.move_angle) * pull_rate;
                vec_d[1] = fast_sin(hero.move_angle) * pull_rate;
                *(s32 *)&vec_d[2] = 0;
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_d);
            }
            if (hero.swing_hooked != 0) {
                if ((vec_distance_xy((s32)&hero.pos, (s32)((u8 *)((void *)hero.swing_target_moby) + 0x10)) < (hero.swing_rest_length * 1.57f)) || (hero.ground_clearance > 1.5f)) {
                    hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.016f);
                    if ((hero.swing_entry_push != 0) && (hero_up_component((s32)&hero.intended_vel) > 0.0f)) {
                        vec_sub_ab((vu0_v4 *)vec_d, (vu0_v4 *)&hero.pos, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10));
                        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0228f);
                    }
                }
                pull_rate = vec_length((s32)hero_intended_velocity) * 0.0003f;
                vec_scale((s32)vec_d, (s32)hero_intended_velocity, -1.0f);
                vec_set_length((s32)vec_d, (s32)vec_d, pull_rate);
                vec_add_ab((vu0_v4 *)hero_intended_velocity, (vu0_v4 *)hero_intended_velocity, (vu0_v4 *)vec_d);
            }
        }
        if (hero.swing_target_moby != 0) {
            anchor_pvars = hero.swing_target_moby->pvar;
            if (anchor_pvars != 0) {
                swing_speed = vec_length((s32)&hero.intended_vel);
                if (anchor_pvars->least_swing_speed < swing_speed) {
                    approach_float((s32)&swing_speed, anchor_pvars->least_swing_speed, 0.006f);
                    vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, swing_speed);
                }
            }
        }
        side_yaw = angle_add(hero.rot.z, -1.5707964f);
        hand_offset[0] = fast_cos(side_yaw) * 0.15f;
        hand_offset[1] = fast_sin(side_yaw) * 0.15f;
        *(s32 *)&hand_offset[2] = 0;
        vec_add_ba((vu0_v4 *)hand_offset, (vu0_v4 *)hand_offset, (vu0_v4 *)&hero.pos);
        vec_add_ba((vu0_v4 *)vec_d, (vu0_v4 *)hand_offset, (vu0_v4 *)&hero.intended_vel);
        vec_sub_ba((vu0_v4 *)rope, (vu0_v4 *)vec_d, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10));
        vec_set_length((s32)rope, (s32)rope, hero.swing_length);
        vec_add_ba((vu0_v4 *)vec_d, (vu0_v4 *)((u8 *)((void *)hero.swing_target_moby) + 0x10), (vu0_v4 *)rope);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_d, (vu0_v4 *)hand_offset);
        length_change = hero.swing_length;
        game_spring((s32)&hero.swing_length, (s32)&hero.swing_length_vel, hero.swing_rest_length, hero.swing_rope_spring_k, hero.swing_rope_damping, hero.swing_rope_max_speed);
        length_change = hero.swing_length - length_change;
        if (hero.swing_length < vec_length((s32)rope)) {
            vec_set_length((s32)rope, (s32)rope, length_change);
            vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)rope);
        }
        if ((hero.swing_entry_push != 0) && (below_anchor != 0)) {
            min_planar_speed = 0.28000003f;
            planar_speed_now = vec_length_xy((s32)&hero.intended_vel);
            if (planar_speed_now < min_planar_speed) {
                game_spring((s32)&planar_speed_now, (s32)&hero.swing_push_speed, min_planar_speed, 0.06768f, 0.43200004f, 0.0f);
                vec_d[0] = fast_cos(hero.swing_yaw) * hero.swing_push_speed;
                vec_d[1] = fast_sin(hero.swing_yaw) * hero.swing_push_speed;
                vec_d[2] = 0.0f;
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_d);
            }
        }
        if ((hero.swing_hooked != 0) && (hero.air_frames != 0) && (((old_up_velocity < 0.0f) && (hero.intended_vel.z > 0.0f)) || (hero.swing_anim_dir != 0))) {
            hero.swing_entry_push = 0;
            yaw_or_ticks = sqrt_asm(hero.swing_rest_length / hero.swing_gravity) * 3.1415927f;
            swing_anim_phase = hero.swing_anim_dir;
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                *(vu0_q *)vec_d = *(vu0_q *)&hero.vel;
                swinging_forward = hero_forward_dot((s32)vec_d) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((ratchet_moby->cur_seq) != 0x30) {
                    hero_anim_set(0x30, 6, 14.0f);
                    hero.swing_anim_dir = 1;
                } else if (hero.body_moby->prev_seq == hero.body_moby->cur_seq) {
                    hero_anim_rate_to_frame(42.0f, yaw_or_ticks, 0.5f, -1.0f);
                    hero.swing_anim_dir = 0;
                }
            } else if ((ratchet_moby->cur_seq) != 0x30) {
                hero_anim_set(0x30, 0x15, 7.0f);
                hero.swing_anim_dir = 2;
            } else if (hero.body_moby->prev_seq == hero.body_moby->cur_seq) {
                hero_anim_rate_to_frame(12.0f, yaw_or_ticks, 0.5f, -1.0f);
                hero.swing_anim_dir = 0;
            }
        }
        }
        break;
    case 0x14:
        {
        s32 hit;
        s32 contact;
        s32 rise_end_tick;
        s32 jump_ticks;
        f32 new_up_speed;
        f32 goal_distance;
        f32 rise;
        f32 up_speed;
        f32 cap;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_data_florana[hero.attack_record].unk_18)) {
            hero.item_slots[0].unk_39 = 2;
        }
        hero.speed_target = 0.0f;
        if (hero.strafe_flag_wade != 0) {
            if (hero.melee_target != 0) {
                f32 planar_distance = vec_distance_xy((s32)&hero.pos, hero.melee_target + 0x10);
                contact = 0;
                if ((hero.on_material_3 != 0) || (hero.on_material_11 != 0) || (hero.on_material_1 != 0)) {
                    contact = 1;
                }
                if (((planar_distance > 2.0f) && (planar_distance < 5.0f)) || (contact != 0)) {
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
            hit = 0;
            if ((hero.on_material_3 != 0) || (hero.on_material_1 != 0) || (hero.on_material_11 != 0) || (hero.ground_clearance > 4.0f)) {
                hit = 1;
            }
            if (hero.melee_target != 0) {
                vec_sub_ab((vu0_v4 *)vec_a, (vu0_v4 *)(hero.melee_target + 0x10), (vu0_v4 *)&hero.pos);
                goal_distance = hero_frame_length_xy((s32)vec_a);
                if (((goal_distance > 2.0f) && (goal_distance < 5.0f)) || (hit != 0)) {
                    hero.speed_target = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_set_length((s32)vec_b, (s32)((s8 *)&hero), hero.speed);
                hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0f);
                vec_add_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_b);
            } else {
                if ((hit != 0) && (hero.state_timer < 0x3A)) {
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
        rise = 0.15400001f;
        if (hero.ground_clearance > 2.25f) {
            rise = 0.07700001f;
        } else if (hero.ground_clearance > 1.8f) {
            rise = 0.10780001f;
        }
        if ((hero.anim_changing == 0) && (hero.anim_frame > 23.5f) && (hero.vel.z < 0.0f) && (hero.air_frames != 0)) {
            *(vu0_q *)(vec_a) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
            hero_raise_along_up((s32)vec_a, (s32)vec_a, -0.5f);
            vec_set_length((s32)work_mtx, (s32)((s8 *)&hero), 2.0f);
            damage_info_fill((s32)vec_b, (s32)*(void **)&hero.body_moby, 0x10000, 2.0f, (s32)work_mtx);
            vec_b[3] = 5627.925f;
            (((struct HeroUpdateStateFloranaVecC *)vec_c)->unk_09) = 1;
            (((struct HeroUpdateStateFloranaVecC *)vec_c)->oclass) = 0x47;
            (((struct HeroUpdateStateFloranaVecC *)vec_c)->unk_08) = 0;
            ball_damage((s32)vec_a, 0x10, 0.4f, (s32)*(void **)&hero.body_moby, (s32)vec_b);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            hero.rumble_timer = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                camera_transform_florana->timer_2C = 0;
                camera_transform_florana->unk_48 = 0x19;
                hero.unk_224 = 0x1D;
                camera_transform_florana->unk_40 = 0.1f;
            }
        }
        rise_end_tick = 0xC;
        jump_ticks = hero.state_timer;
        if (jump_ticks < 7) {
            up_speed = hero_up_component((s32)&hero.intended_vel);
            new_up_speed = up_speed;
            approach_float((s32)&new_up_speed, rise, 0.060000002f);
            hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, new_up_speed);
        } else if (jump_ticks > rise_end_tick) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.052f);
            if (hero_up_component((s32)&hero.intended_vel) < 0.0f) {
                hero.unk_BE0 = 1.0f;
            }
            cap = -0.74000007f;
            if (level_custom_gravity != 0) {
                cap = -1.4000001f;
            }
            if (hero_up_component((s32)&hero.intended_vel) < cap) {
                hero_set_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel, cap);
            }
        }
        }
        break;
    case 0x15:
    case 0x88:
        {
        s32 near;
        s32 go;
        f32 yaw_delta;
        f32 yaw_distance;
        s32 item_in_hand;
        hero.speed_target = 0.0f;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_data_florana[hero.attack_record].unk_18)) {
            hero.item_slots[0].unk_39 = 2;
        }
        go = (hero.prev_state == 1) && (hero.prev_state_timer >= 0x12);
        if (go == 0) {
            if ((hero.heading_locked != 0) || (hero.melee_target != 0)) {
                near = 0;
                if (hero.gravity_mode != 0) {
                    yaw_delta = hero_frame_yaw((s32)&hero.attack_dir, 0);
                    yaw_distance = hero_frame_yaw((s32)&hero.attack_dir, 1);
                } else {
                    yaw_delta = angle_sub(hero.attack_target_yaw, hero.rot.z);
                    yaw_distance = angle_sub_directed(1, hero.attack_target_yaw, hero.rot.z);
                }
                if (yaw_distance < 4.363323f) {
                    near = 1;
                }
                if (yaw_delta > 0.0f) {
                    hero.anim_rate = 1.0f / (yaw_distance + 1.0f);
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
        if ((hero.anim_changing == 0) && (hero.body_moby->cur_seq == 0x1A) && (anim_frame_crossed(33.0f) != 0)) {
            if ((hero.strafe_flag_wade != 0) && (hero.speed_own_a < 0.040000003f)) {
                f32 push = 0.026f;
                hero.intended_vel.x += fast_cos(hero.rot.z) * push;
                hero.intended_vel.y += fast_sin(hero.rot.z) * push;
                *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.intended_vel;
            }
            if (hero.state == 0x15) {
            item_in_hand = hero.item_slots[0].item;
            if ((item_in_hand == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((item_in_hand == 0x7F) && (hero.item_slots[0].item == item_in_hand) && (ammo_get(-1) == 0)) {
                hero_change_state_florana(0, 1);
            } else {
                wrench_throw();
            }
            }
        }
        if (hero.strafe_flag_wade != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 back_yaw = angle_add(hero.rot.z, 3.1415927f);
                f32 back_push = 0.050000004f;
                if (hero_pad->held & pad_button_for(8, 0)) {
                    back_push = 0.060000002f;
                }
                hero.intended_vel.x += fast_cos(back_yaw) * back_push;
                hero.intended_vel.y += fast_sin(back_yaw) * back_push;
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
        struct HeroAttackData *attack_record;
        s32 target_moby;
        f32 target_gap;
        f32 gap_window;
        f32 reach;
        f32 max_boost;
        f32 boost;
        f32 yaw_diff;
        f32 gap_error;
        s32 should_aim;
        if ((hero.anim_changing != 0) || (hero.anim_frame < (f32) hero_attack_data_florana[hero.attack_record].unk_20)) {
            hero.item_slots[0].unk_39 = 2;
        }
        if (hero.strafe_flag_wade != 0) {
            hero_ground_move();
            break;
        }
        target_moby = hero.melee_target;
        hero.speed_target = 0.0f;
        attack_record = &hero_attack_data_florana[hero.attack_record];
        if ((target_moby != 0) && (hero.state_timer < 3)) {
            target_gap = vec_distance_xy(target_moby + 0x10, (s32)&hero.pos);
            if (level_custom_gravity != 0) {
                target_gap = vec_distance(hero.melee_target + 0x10, (s32)&hero.pos);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (attack_record->state == 0) {
                reach = 0.75f;
                gap_window = 0.8f;
                max_boost = 4.0f;
            } else if (attack_record->state == 1) {
                reach = 0.6f;
                gap_window = 1.7f;
                max_boost = 4.0f;
            } else {
                reach = 1.3f;
                gap_window = 1.7f;
                max_boost = 1.9f;
            }
            if (hero.giant_clank != 0) {
                gap_window *= 3.0f;
            }
            gap_error = target_gap - reach;
            if (fabs_asm(gap_error) < gap_window + 3.0f) {
                boost = gap_error / 0.9f;
                if (boost > max_boost) {
                    boost = max_boost;
                }
                if (hero.giant_clank != 0) {
                    boost *= 2.5f;
                }
                if (boost > 1.0f) {
                    hero.attack_speed_scale = boost;
                }
            }
        }
        switch (attack_record->state) {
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
                yaw_diff = hero_frame_yaw((s32)&hero.attack_dir, 0);
            } else {
                yaw_diff = angle_sub(hero.attack_target_yaw, hero.rot.z);
            }
            boost = fabs_asm(yaw_diff);
            if ((attack_record->state == 1) && (yaw_diff > 0.0f)) {
                hero.anim_rate = 1.0f / (boost + 1.0f);
            }
            hero.move_angle = hero.attack_target_yaw;
            *(vu0_q *)(&*(vu0_q *)&hero.move_dir) = *(vu0_q *)(&*(vu0_q *)&hero.attack_dir);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            should_aim = 1;
            if ((attack_record->state == 1) && (hero.anim_changing == 0) && (hero.anim_frame > 7.0f)) {
                should_aim = 0;
            }
            if (should_aim != 0) {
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
    case 0x2:
    case 0x75:
        {
        s32 flag;
        f32 new_speed;
        f32 first_stick_angle;
        f32 scale;
        f32 speed_cap;
        f32 decel_rate;
        f32 abs_turn;
        f32 abs_turn_now;
        f32 turn_scale;
        f32 slow_turn_scale;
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
            first_stick_angle = pad_stick_angle_back(1, 0);
            if (angle_between(first_stick_angle, pad_stick_angle_back(7, 0)) > 1.9198622f) {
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
            (*(vu0_q*)vec_a) = *(vu0_q *)&hero.move_impulse;
            new_speed = hero.speed_target + hero_forward_dot((s32)vec_a);
            hero.speed_target = new_speed;
            if (new_speed < 0.014f) {
                hero.speed_target = 0.014f;
            }
            qzero((vu0_v4 *)&hero.move_impulse);
        }
        scale = 1.0f;
        if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            hero.lockon_strafe_heading = hero.rot.z;
            *(vu0_q *)(&*(vu0_q *)&hero.lockon_strafe_heading_vec) = *(vu0_q *)(&*(vu0_q *)&hero.facing_dir);
            if ((hero.substate == 1) && (hero.skid == 0) && (hero.firing_held == 0)) {
                hero_turn_towards(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                abs_turn = fabs_asm(hero.turn_left);
                if (((hero.stick_mag < 0.9f) || ((hero.firing_held != 0) && (hero.skid == 0))) && (abs_turn > 0.7853982f)) {
                    scale = 0.0f;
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
        accel = scale * 0.014800001f;
        decel_rate = 0.012f;
        if (hero.skid != 0) {
            turn_scale = 2.6179938f - hero.turn_left;
            if (turn_scale > 1.0f) {
                turn_scale = 1.0f;
            }
            if (turn_scale < 0.2f) {
                turn_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            hero.speed_target = hero.speed_target * turn_scale;
        }
        abs_turn_now = fabs_asm(hero.turn_left);
        if ((hero.stick_mag < 0.75f) && (abs_turn_now > 0.61086524f)) {
            slow_turn_scale = 1.0f - abs_turn_now * 0.4f;
            if (slow_turn_scale < 0.0f) {
                slow_turn_scale = 0.0f;
            }
            hero.speed_target = hero.speed_target * slow_turn_scale;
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
        hero_wall_push_out(0);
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
        s32 elapsed_state_ticks;
        s32 tilt_ramp_ticks;
        s32 hit_count;
        s32 hit_index;
        f32 lean;
        hero_loop_sound_start(4, (s32) hero.body_moby, 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move(1.0f, 0);
        hero.speed_target = 0.23000002f;
        hero_stick_ease((s32)vec_a, (s32) (hero.unk_970), 0.24480002f);
        tilt = hero.stick_mag * 0.024434611f * vec_a[0];
        if ((level_custom_gravity == 0) && (hero.state_timer < 0x32)) {
            hero.speed_target = 0.6f;
        }
        elapsed_state_ticks = hero.state_timer;
        tilt_ramp_ticks = 0x2A;
        if (elapsed_state_ticks < tilt_ramp_ticks) {
            tilt *= (f32)elapsed_state_ticks / (f32)tilt_ramp_ticks;
        }
        if ((elapsed_state_ticks >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            hero.unk_984 = 1;
        }
        if (hero.stick_mag > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(vu0_q *)(vec_b) = *(vu0_q *)(&*(vu0_q *)&hero.ground_point);
            hero_raise_along_up((s32)vec_b, (s32)vec_b, 0.17f);
            vec_spring((s32) (&hero.pos), (s32)vec_b, (s32) (hero.unk_980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (&hero.pos.z), (s32) (hero.unk_980), hero.ground_z + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)vec_b, (s32)&hero.vel, 3.0f);
        vec_add_ab((vu0_v4 *)vec_b, (vu0_v4 *)vec_b, (vu0_v4 *)&hero.pickup_point);
        hit_count = ball_damage((s32)vec_b, 0, 0.57f, (s32) hero.body_moby, 0);
        if (hit_count != 0) {
            vec_scale((s32)vec_c, (s32)&hero.vel, 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_class_500_to_540(((s32 *)collision_sphere_hits)[hit_index]) != 0) {
                    damage_queue_add(((s32 *)collision_sphere_hits)[hit_index], (s32) hero.body_moby, 0x10000, (s32) (&hero.pos), (s32)vec_c, 1.0f);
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
    case 0x2E:
        hero_ground_move();
        if (!((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            f32 damping;
            f32 gain;
            f32 turn_lean;
            f32 slope_yaw;
            f32 lean_amount;
            damping = 0.2f;
            gain = 0.04f;
            hero_root_spring_set_gains(gain, damping);
            hero_waist_spring_set_gains(gain, damping);
            hero_chest_spring_set_gains(gain, damping);
            hero_neck_spring_set_gains(0.02f, damping);
            if ((ratchet_moby->cur_seq) == 0x32) {
                turn_lean = hero.turn_left;
                if (turn_lean > 1.4f) {
                    turn_lean = 1.4f;
                } else if (turn_lean < -1.4f) {
                    turn_lean = -1.4f;
                }
                hero_joint_springs[0].targets.x = turn_lean * -0.14f;
                hero_joint_springs[1].targets.z = turn_lean * 0.3f;
                hero_joint_springs[2].targets.x = turn_lean * -0.22f;
                hero_joint_springs[3].targets.z = turn_lean * 0.4f;
                hero_joint_springs[3].targets.y = fabs_asm(turn_lean) * -0.09f;
                hero_joint_springs[3].targets.x = fabs_asm(turn_lean) * 0.08f;
            } else if ((ratchet_moby->cur_seq) == 0x54) {
                slope_yaw = angle_add(angle_sub(fast_atan2(hero.vel.x, hero.vel.y), hero.rot.z), 3.1415927f);
                lean_amount = hero.speed_own_b / 0.060000002f * 0.34906584f;
                if (lean_amount > 0.43633232f) {
                    lean_amount = 0.43633232f;
                }
                {
                f32 lean_pitch = fast_cos(slope_yaw) * lean_amount;
                f32 lean_roll = -fast_sin(slope_yaw) * lean_amount;
                hero_joint_springs[1].targets.y = lean_pitch;
                hero_joint_springs[1].targets.x = lean_roll;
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
    /* Riding a spline, probably a grind rail: the hero is steered to a point moving along it. */
    case 0x76:
        {
        s32 next_node;
        f32 spray_angle;
        f32 spray_radius;
        f32 offset_length;
        f32 offset_spring;
        hero_hands_point((s32)vec_a);
        if (hero.body_moby->cur_seq == 0x53) {
            if (level_current != 2) {
                hero_loop_sound_start(0, (s32)*(void **)&hero.body_moby, 0);
            } else {
                hero_loop_sound_start(0, (s32)*(void **)&hero.body_moby, 0x17);
            }
            if (level_frame_count & 1) {
                *(vu0_q *)vec_b = *(vu0_q *)vec_a;
                vec_scale((s32)vec_c, (s32)&hero.vel, 0.4f);
                spray_angle = angle_add(hero.zip_heading, rand_range_signed(0.0f, 0.5235988f));
                spray_radius = rand_range(0.0f, 0.080000006f);
                vec_c[0] += fast_cos(spray_angle) * spray_radius;
                vec_c[1] += fast_sin(spray_angle) * spray_radius;
                vec_c[2] = rand_range(0.060000002f, 0.10000001f);
                vec_c[3] = -0.014f;
                particle_spawn_spark((s32)vec_b, (s32)vec_c, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(hero.zip_spline, (s32)vec_a, (s32)&hero.zip_found_point, (s32)&hero.zip_segment, (s32)&hero.zip_position, hero.zip_rail_flags, 999.0f, 8.0f, 2.5f);
        if (hero.zipline_end_frames != 0) {
            hero.zipline_end_frames++;
            *(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity;
            hero.intended_vel.z = hero.intended_vel.z - 0.0088f;
            break;
        }
        spline_advance(hero.zip_spline, (s32)vec_b, (s32)&hero.zip_segment, (s32)&hero.zip_position, hero.zipline_speed, hero.zip_rail_flags);
        next_node = step_index(hero.zip_spline, hero.zip_segment, 1, hero.zip_rail_flags);
        vec_sub_ba((vu0_v4 *)vec_c, (vu0_v4 *)((u8 *)hero.zip_spline + next_node * 16 + 0x10), (vu0_v4 *)vec_b);
        if (vec_length((s32)vec_c) < 0.001f) {
            if (hero.zip_segment == next_node) {
                hero.zipline_end_frames = 1;
                break;
            }
        } else {
            hero.zip_heading = fast_atan2(vec_c[0], vec_c[1]);
            hero.zip_slope = fast_atan2(vec_length_xy((s32)vec_c), vec_c[2]);
        }
        *(vu0_q *)&hero.zip_last_step = *(vu0_q *)vec_c;
        ((HeroUpdateStateFloranaHero *)((struct Hero *)((s8 *)&hero)))->q[0x190/16] = *(vu0_q *)vec_c;
        hero.move_angle = hero.zip_heading;
        hero_turn_towards(0, 0.02592f, 0.28800002f, 0.12915437f);
        approach_float((s32)&hero.zipline_speed, 0.28000003f, 0.0036000002f);
        vec_sub_ab((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_b, (vu0_v4 *)&hero.zip_found_point);
        vec_sub_ba((vu0_v4 *)vec_c, (vu0_v4 *)&hero.zip_found_point, (vu0_v4 *)vec_a);
        offset_spring = -vec_length((s32)vec_c);
        game_spring((s32)&offset_spring, (s32)&hero.zip_hand_dist, 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        offset_length = vec_length((s32)vec_c);
        if (offset_length < hero.zip_hand_dist) {
            hero.zip_hand_dist = offset_length;
        }
        if (hero.zip_hand_dist < offset_length) {
            vec_set_length((s32)vec_c, (s32)vec_c, hero.zip_hand_dist);
        }
        vec_add_ab((vu0_v4 *)&hero.pos, (vu0_v4 *)&hero.pos, (vu0_v4 *)vec_c);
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
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((vu0_v4 *)&hero.move_dir, (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        hero.move_angle = fast_atan2(hero.move_dir.x, hero.move_dir.y);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((vu0_v4 *)&work_mtx[8], (vu0_v4 *)&hero.ledge_lip, (vu0_v4 *)&hero.ledge_hang);
        qzero((vu0_v4 *)&hero.intended_vel);
        if (hero.state == 0x19) {
            vec3_cross((s32)work_mtx, (s32)&hero.down, (s32)&work_mtx[8]);
        } else {
            vec3_cross((s32)work_mtx, (s32)&work_mtx[8], (s32)&hero.down);
        }
        vec_set_length((s32)work_mtx, (s32)work_mtx, 0.2f);
        vec_add_ba((vu0_v4 *)&work_mtx[4], (vu0_v4 *)&hero.pos, (vu0_v4 *)work_mtx);
        if (hero_ledge_search((s32)&hero.pos, (s32)&hero.rot, 0) == 0) {
            break;
        }
        if (hero_ledge_search((s32)&work_mtx[4], (s32)&hero.rot, (s32)vec_a) != 0) {
            vec_sub_ba((vu0_v4 *)&hero.intended_vel, (vu0_v4 *)vec_a, (vu0_v4 *)&hero.pos);
            vec_set_length((s32)&hero.intended_vel, (s32)&hero.intended_vel, D_L02_001DA480[(s32)hero.anim_frame] * 0.5f);
        }
        }
        break;
    case 0x7B:
        hero.move_angle = hero.downhill_yaw;
        hero.speed_target = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x6:
    case 0x2C:
        if (hero.state == 0x2C) {
            f32 tip_angle;
            tip_angle = 0.0f;
            if (hero.ground_clearance > 4.0f) {
                tip_angle = 0.43633232f;
            }
            *(vu0_q *)vec_a = *(vu0_q *)&hero.rot;
            angle_spring((s32)&vec_a[1], tip_angle, (s32)&hero.unk_A4, 0.028800001f, 0.43200004f, 0.05235988f, 0);
            angle_spring((s32)vec_a, 0.0f, (s32)&hero.rot_spring_velocity, 0.028800001f, 0.43200004f, 0.05235988f, 0);
            hero_rotate_about_centre(hero.rot_spring_velocity, hero.unk_A4, 0.0f);
            if (hero.ground_clearance > 1.0f) {
                hero.substate = 1;
            }
        }
        hero_walk_target();
        if (hero.land_lockout == 0) {
            hero_state_movement_florana();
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
        f32 body_lean;
        f32 stick_lean;
        f32 tB0;
        f32 yaw_offset;
        f32 spring_gain;
        f32 spring_damping;
        f32 saved_yaw;
        spring_damping = 0.25f;
        hero_stick_move(0.16000001f, 0);
        spring_gain = 0.015f;
        saved_yaw = hero.move_angle;
        hero.move_angle = ((struct Hero *)camera_yaw_florana)->facing_dir.x;
        hero_turn_towards(0, 0.011520001f, 0.43200004f, 0.08726647f);
        hero.move_angle = saved_yaw;
        hero_air_steer(0.006f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(spring_gain, spring_damping);
        hero_chest_spring_set_gains(spring_gain, spring_damping);
        hero_neck_spring_set_gains(0.008f, spring_damping);
        body_lean = hero.turn_left * 0.7f;
        if (body_lean > 1.2f) {
            body_lean = 1.2f;
        } else if (body_lean < -1.2f) {
            body_lean = -1.2f;
        }
        hero_joint_springs[0].targets.x = -body_lean * 0.52f;
        if (hero_joint_springs[0].targets.x > 0.28f) {
            hero_joint_springs[0].targets.x = 0.28f;
        } else if (hero_joint_springs[0].targets.x < -0.28f) {
            hero_joint_springs[0].targets.x = -0.28f;
        }
        hero_joint_springs[3].targets.z = body_lean * 1.2f;
        hero_joint_springs[1].targets.z = body_lean * 0.58f;
        hero_joint_springs[2].targets.x = body_lean * -0.28f;
        if (hero_joint_springs[3].targets.z > 0.6f) {
            hero_joint_springs[3].targets.z = 0.6f;
        } else if (hero_joint_springs[3].targets.z < -0.6f) {
            hero_joint_springs[3].targets.z = -0.6f;
        }
        hero_joint_springs[3].targets.x = fabs_asm(body_lean) * 0.16f;
        hero_joint_springs[0].targets.y = angle_add(hero_joint_springs[0].targets.y, -0.12217305f);
        if (hero.stick_mag > 0.1f) {
            yaw_offset = angle_sub(hero.move_angle, hero.rot.z);
            stick_lean = hero.stick_mag * 0.61086524f;
            hero_joint_springs[0].targets.x = -fast_sin(yaw_offset) * stick_lean;
            hero_joint_springs[0].targets.y = angle_add(hero_joint_springs[0].targets.y, fast_cos(yaw_offset) * stick_lean);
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
    case 0x8:
        {
        f32 base_speed;
        f32 fall_scale;
        f32 fall_override;
        f32 up_velocity;
        if (hero_item_in_slot(3) == 2) {
            s32 first_sound_slot = hero.effect;
            if (first_sound_slot != -1) {
                struct SoundSlot *sound_record = (struct SoundSlot *)((u8 *)sound_slots_base + (first_sound_slot << 7));
                if ((sound_record->owner == hero.body_moby) && (sound_record->state != 0)) {
                    sound_stop(first_sound_slot);
                }
            }
            hero.effect = -1;
            hero_loop_sound_start(3, (s32) *(void **)&hero.body_moby, 2);
        } else {
            s32 second_sound_slot = hero.pack_sound_slot;
            if (second_sound_slot != -1) {
                struct SoundSlot *sound_record = (struct SoundSlot *)((u8 *)sound_slots_base + (second_sound_slot << 7));
                if ((sound_record->owner == hero.body_moby) && (sound_record->state != 0)) {
                    sound_stop(second_sound_slot);
                }
            }
            hero.pack_sound_slot = -1;
            hero_loop_sound_start(4, (s32) *(void **)&hero.body_moby, 0xD);
        }
        base_speed = 0.060000002f;
        if (hero.item_slots[3].item == 3) {
            base_speed = 0.10000001f;
        }
        fall_override = hero.sink_override;
        fall_scale = 0.72f;
        if (fall_override != 0.0f) {
            fall_scale = fall_override;
        }
        up_velocity = hero_up_component((s32)&hero.intended_vel);
        hero_stick_move(base_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)&hero.intended_vel, (s32)&hero.intended_vel);
        game_spring((s32)&up_velocity, (s32)hero.unk_A18, -base_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, -up_velocity);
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
        s32 startup_ticks;
        s32 elapsed_ticks;
        s32 ground_state;
        f32 saved_target_speed;
        f32 ground_height;
        f32 max_planar_speed;
        s32 struck_count;
        s32 struck_index;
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
            ground_height = hero.anim_frame;
            if ((ground_height >= 4.0f) && (ground_height <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        startup_ticks = hero.jump_push_frames;
        elapsed_ticks = hero.state_timer;
        if (elapsed_ticks == startup_ticks) {
            *(vu0_q *)(&*(vu0_q *)&hero.takeoff_pos) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
        }
        if ((hero.landed_frames != 0) || ((elapsed_ticks < startup_ticks) && (ground_state = hero.state, (ground_state != 0xB)) && (ground_state != 0x10) && (ground_state != 0xC) && (ground_state != 0x11) && (ground_state != 0x1B) && (ground_state != 0x48))) {
            if (hero.strafe_flag_wade2 != 0) {
                hero_ground_move();
                if ((hero.state == 0xA) && (hero.state_timer < 8) && (hero.forward_speed < 0.14000001f)) {
                    f32 step_push = 0.014f;
                    hero.intended_vel.x += fast_cos(hero.rot.z) * step_push;
                    hero.intended_vel.y += fast_sin(hero.rot.z) * step_push;
                    *(vu0_q *)&hero.level_velocity = *(vu0_q *)&hero.intended_vel;
                }
            } else {
            if (hero.body_kind != 5) {
                hero_turn_towards(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_target_speed = hero.speed;
            if (hero.landed_frames >= 2) {
                hero.speed = saved_target_speed * 0.4f;
            }
            if ((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(hero.lockon_strafe_heading);
            } else {
                hero_velocity_along(99999.0f);
            }
            hero.speed = saved_target_speed;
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
                s32 early_ticks = hero.state_timer;
                if (early_ticks < (hero.jump_push_frames + 3)) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) early_ticks * 0.0064000003f);
                }
            }
            if (hero.state == 0xA) {
                s32 push_ticks = hero.state_timer;
                if (push_ticks < 0x1C) {
                    hero_offset_forward((s32)&hero.intended_vel, (s32)&hero.intended_vel, (f32) push_ticks * 0.021200001f);
                }
            }
            if ((hero.state_timer < 8) && (hero.stick_mag > 0.2f)) {
                *(vu0_q *)(vec_a) = *(vu0_q *)(&*(vu0_q *)&hero.pos);
                hero_offset_up((s32)vec_a, (s32)vec_a, 0.5f);
                hero_offset_forward((s32)vec_b, (s32)vec_a, 0.95f);
                if (coll_line((s32)vec_a, (s32)vec_b, 4, (s32) *(void **)&hero.body_moby, 0) != 0) {
                    hero.jump_blocked_ahead = 1;
                }
            }
            }
        } else {
            hero_state_movement_florana();
            if (hero.state == 0x12) {
                max_planar_speed = vec_length_xy((s32)&hero.intended_vel);
                if (max_planar_speed > 0.07400001f) {
                    max_planar_speed = 0.07400001f;
                }
                set_vector_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, max_planar_speed);
            }
        }
        {
        f32 floor_z = hero.ground_z;
        f32 tracked_z = hero.smoothed_ground_z;
        if (tracked_z < floor_z) {
            f32 raised_z = tracked_z + 0.120000005f;
            hero.smoothed_ground_z = raised_z;
            if (floor_z < raised_z) {
                hero.smoothed_ground_z = floor_z;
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
            f32 stored_speed = hero.jump_apex_gravity;
            hero.past_jump_apex = 1;
            if (stored_speed != 0.0f) {
                hero.air_gravity = stored_speed;
            }
        }
        if (hero.body_kind == 0) {
            hero_body_twist();
        }
        ground_state = hero.state;
        if ((ground_state == 0x10) || (ground_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xB) ? 0 : 2);
            }
        }
        if (hero.state == 0x86) {
            update_moby_transform_history((s32)(hero.unk_1B90), (hero.state_timer < 0xC) ? 0 : 2);
        }
        if ((hero.state == 0x10) && (hero.state_timer >= 8) && (hero.anim_frame < 28.0f)) {
            hero_point_local((s32)vec_a, 1, 0.8f, 0.0f, 0.3f);
            struck_count = ball_damage((s32)vec_a, 0, 0.9f, (s32) *(void **)&hero.body_moby, 0);
            if (struck_count != 0) {
                vec_scale((s32)vec_b, (s32)&hero.vel, 7.0f);
                for (struck_index = 0; struck_index < struck_count; struck_index++) {
                    if (moby_is_class_500_to_540(((s32 *)collision_sphere_hits)[struck_index]) != 0) {
                        damage_queue_add(((s32 *)collision_sphere_hits)[struck_index], (s32) hero.body_moby, 0x10000, (s32)&hero.pos, (s32)vec_b, 1.0f);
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
        f32 planar_speed;
        f32 slowdown;
        planar_speed = hero_frame_length_xy((s32)&hero.intended_vel);
        slowdown = 0.0016000001f;
        if ((hero.air_frames == 0) && (hero.state_timer >= 9)) {
            slowdown = 0.004f;
        }
        planar_speed = planar_speed - slowdown;
        if (planar_speed < 0.0f) {
            planar_speed = 0.0f;
        }
        if (hero.walk_slow_flag != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)&hero.intended_vel, (s32)&hero.intended_vel, planar_speed);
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
        f32 move_length;
        f32 accel_scale;
        s32 touched_count;
        s32 touched_index;
        struct Moby *touched_moby;
        vec_sub_ab((vu0_v4 *)vec_a, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        hero.move_angle = fast_atan2(vec_a[0], vec_a[1]);
        if (level_custom_gravity != 0) {
            move_length = vec_length((s32)vec_a);
        } else {
            move_length = vec_length_xy((s32)vec_a);
        }
        if (move_length > 0.3f) {
            if (level_custom_gravity != 0) {
                struct Hero *hero_tilted = (struct Hero *)((s8 *)&hero);
                hero_tilted->stick_mag = 1.0f;
                *(vu0_q *)(&*(vu0_q *)&hero_tilted->move_dir.x) = *(vu0_q *)(&*(vu0_q *)&hero_tilted->pose_target_dir);
                hero_tilted->speed_target = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_tilted->speed_target = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_tilted->speed_target = D_L02_001DBCC4[5] * 0.020000001f;
                }
            } else {
                struct Hero *hero_flat = (struct Hero *)((s8 *)&hero);
                hero_flat->stick_mag = 1.0f;
                hero_flat->move_angle = fast_atan2(vec_a[0], vec_a[1]);
                hero_flat->speed_target = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_flat->speed_target = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_flat->speed_target = D_L02_001DBCC4[5] * 0.020000001f;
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
        accel_scale = 1.0f;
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
        hero_approach_speed(accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)&hero.move_dir);
        } else {
            hero_velocity_along(99999.0f);
        }
        if (hero.body_kind == 0) {
            hero_wall_push_out(0);
        }
        if (hero.air_frames != 0) {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vel, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.intended_vel, 0.0216f);
        }
        *(vu0_q *)vec_b = *(vu0_q *)(&*(vu0_q *)&hero.pickup_point);
        touched_count = ball_damage((s32)vec_b, 0, hero.radius + 0.2f, (s32) *(void **)&hero.body_moby, 0);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            touched_moby = ((void **)collision_sphere_hits)[touched_index];
            if ((touched_moby != 0) && (touched_moby->oclass == 0xCB)) {
                damage_queue_add((s32)touched_moby, (s32) hero.body_moby, 0x10000, (s32)&hero.pickup_point, (s32)zero_vector, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((vu0_v4 *)vec_a, (vu0_v4 *)(hero.vidcomic_goal), (vu0_v4 *)&hero.pos);
        if (vec3_dot((s32)vec_a, (s32)&hero.momentum) < 0.0f) {
            qzero((vu0_v4 *)&hero.momentum);
        }
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.0108f);
        hero_wall_push_out(0);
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
            hero_wall_push_out(0);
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
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero.speed_target = 0.0f;
        hero_approach_speed(0.0f, 0.007080001f);
        qzero((vu0_v4 *)&hero.intended_vel);
        hero_decay_residual(0.007080001f);
        hero_wall_push_out(0);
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
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)&hero.intended_vel, (s32)&hero.vertical_velocity, 0.0072000003f);
        break;
    case 0x58:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    case 0x53:
        hero_stick_move(0.10000001f, 0);
        if (hero.land_lockout == 0) {
            hero_state_movement_florana();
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
        f32 turn_gap;
        f32 accel_factor;
        f32 turn_strength;
        turn_gap = angle_between(hero.rot.z, hero.move_angle);
        hero_stick_move(0.10000001f, 0);
        if (hero.speed_target < 0.055000007f) {
            hero.speed_target = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_gap * 0.3f;
        turn_strength = hero.stick_mag + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        hero_turn_towards(0, turn_strength * 0.050400004f, 0.14400001f, turn_strength * 0.16406097f);
        hero_approach_speed(accel_factor * 0.014800001f, 0.012f);
        if ((hero.run_turning != 0) && (hero.gravity_boots_on == 0)) {
            hero_velocity_along(hero.move_angle);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_push_out(0);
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
        f32 slide_speed;
        slide_speed = vec_length_xy((s32)&hero.intended_vel);
        if (hero.air_frames != 0) {
            slide_speed *= 0.98800004f;
        } else {
            slide_speed *= 0.90400004f;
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
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((vu0_v4 *)&hero.intended_vel);
        break;
    }
    /* Restart the sub-state and animation timers when the sub-state or animation changed this
       frame. */
    if (entry_sub_state != hero.substate) {
        hero.substate_frames = 0;
    }
    if (entry_sequence != (ratchet_moby->cur_seq)) {
        hero.anim_frames_played = 0;
    }
}

/* localdecomp:end func_L02_004CAF58 */
