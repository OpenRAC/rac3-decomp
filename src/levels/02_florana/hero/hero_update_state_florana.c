#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001dfa10.h"
#include "names/levels/single/d_l02_001dfa18.h"

/* localdecomp:start func_L02_004CAF58 */
/* `hero_update_state_florana`: Florana's per-frame hero state machine (family A1 member, docs/prep/FAMILIES.md),
   a 178-way switch on the state at `hero`+0x25C4 (Opus family A, 2026-11-08): the Tyhrranosis
   member `hero_update_state_tyhrranosis` (this level is its twin to a few opcodes) plus Florana's 0x76 and 0x7E,
   written from retail.
   Build needs: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its config/levels/divs_nops.txt row
   and include/vu0.h (vadd/vsub.xyz, qzero(), fabs_asm() at every abs.s, sqrt_asm() at both sqrt.s
   of case 0x2B). The level's hero tunables are one small-data array (docs/GLOBALS.md).
   Beyond the L09 member's fixes (its header lists them):
   - 0x76 stores q[0x680] through the address `hero` + 0x680 first: retail anchors the rest of
     the state on that address (lui/addiu, then the hero base as its -0x680), which a q[] store
     through the hero base never gives; the register allocation of the whole function follows;
   - `spline_advance`'s float parameter fifth (the caller's argument loads come out in retail's
     order with it there);
   - the 0x7 group's 0x38 check (`hero_burn_particles`) before `hero_jump_vertical`. */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_state_movement_florana(void);
extern void hero_burn_particles(void);
extern Hero *hero_pad;
extern u8 sound_slots_base[];
extern char hero[];
extern char hero_intended_velocity[];
extern char usage_records[];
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
extern u8 camera_transform_florana[];
extern u8 camera_yaw_florana[];
extern u8 collision_sphere_hits[];
extern u8 hero_joint_springs[];
extern Rec2C hero_attack_data_florana[];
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
extern void hero_body_twist_clank(void);
extern void hero_back_clank_sway(void);
extern f32 hero_frame_yaw(s32, s32);
extern s32 hero_play_sound(s32, s32);
extern void hero_loop_sound_start(s32, s32, s32);
extern s32 hero_edge_stop(f32, f32, f32);
extern s32 ammo_get(s32);
extern void hero_surface_float(void);
extern s32 func_L01_00507268(void);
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
extern f32 D_L02_002ED580[];
extern f32 D_L02_001DBCC4[] __attribute__((section(".sdata")));
extern s32 zero_vector[2];
extern f32 vec3_dot(s32, s32);
extern void hero_body_twist(void);
extern void hero_body_twist_clank(void);

extern f32 D_L02_001DA480[];
extern s32 hero_l02_idle_sequence(s32);
extern void hero_wall_push_out(s32);

#include "vu0.h"


/* Runs one frame of the hero's current state on Florana: depending on the state number (+0x25C4)
   it picks animations, turns and accelerates him, applies gravity and slopes, and spawns
   effects. It zeroes the timer at +0x1C0 when the sub-state changed during the frame, and the
   one at +0x1C4 when the animation changed. */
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
    void* body_moby;
    void* ratchet_moby;

    entry_sub_state = ((Hero *)hero)->i[0x25C8/4];
    ratchet_moby = ((Hero *)hero)->ptr[0x25C0/4];
    entry_sequence = (s32) (*(u8 *)((u8 *)(ratchet_moby) + 0x43));
    switch (((Hero *)hero)->u[0x25C4/4]) {                              /* switch 1 */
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
        if (((Hero *)hero)->b[0x25EA] != 0) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (((Hero *)hero)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.040000003f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        cur_state = ((Hero *)hero)->u[0x25C4/4];
        if ((cur_state == 1) || (cur_state == 0x1D)) {
            if (((Hero *)hero)->b[0x25E5] != 0) {
                (*(u128_t*)vec_a) = 0;
                vec_a[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)hero) + 0x190), (s32)((u128_t*)vec_a), (s32)&camera_yaw_florana[0x368]);
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)camera_yaw_florana)->f[0];
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)hero)->b[0x25EC] != 0) && (((Hero *)hero)->i[0x1B8/4] == 100)) {
                    if (((Hero *)usage_records)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0xD8/2]++;
                    }
                    scaled_time = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (((Hero *)usage_records)->u[0xDC/4] < scaled_time) {
                        ((Hero *)usage_records)->u[0xDC/4] = scaled_time;
                    }
                    ((Hero *)usage_records)->u[0xE0/4] = ((Hero *)usage_records)->u[0xE0/4] | (1 << level_current) | 0x80000000;
                }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 3) {
            if (func_L01_00507268() != 0) {
                break;
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 4) {
            if ((((Hero *)hero)->f[0x2838/4] > 0.2f) || (sequence = (*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x43)), (sequence == 0xE)) || (sequence == 0xF)) {
                if (((Hero *)hero)->u[0x25C4/4] == 4) {
                    hero_turn_towards(0, 0.0028800003f, 0.10080001f, 0.19896755f);
                }
                if (fabs_asm(((Hero *)hero)->f[0x1A4/4]) > 0.0069813174f) {
                    turn_sequence = ((Hero *)hero)->f[0x1A4/4] < 0.0f;
                    turn_sequence += 0xE;
                    if ((*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x43)) != turn_sequence) {
                        hero_anim_set(turn_sequence, 0, 4.0f);
                    }
                    anim_rate = fabs_asm(((Hero *)hero)->f[0x1A4/4]) * 5.0f / 6.0f / 0.06632252f;
                    ((Hero *)hero)->f[0xC00/4] = anim_rate;
                    if (anim_rate < 0.55f) {
                        ((Hero *)hero)->f[0xC00/4] = 0.55f;
                    }
                    if (((Hero *)hero)->f[0xC00/4] > 2.5f) {
                        ((Hero *)hero)->f[0xC00/4] = 2.5f;
                    }
                } else if (((Hero *)hero)->f[0x1A4/4] == 0.0f) {
                    if ((*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x43)) != 0xD) {
                        hero_anim_set(0xD, 0, 6.0f);
                    }
                }
            }
        }
            move_state = ((Hero *)hero)->u[0x25C4/4];
            ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            if (move_state == 3) {
                decel_scale = ((Hero *)hero)->f[0x17C/4] + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = ((Hero *)hero)->ptr[0x25C0/4];
                decel = decel_scale * 0.0108f;
                ((Hero *)hero)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(body_moby) + 0x42)) == (*(u8 *)((u8 *)(body_moby) + 0x43))) {
                    ticks_to_stop = ((Hero *)hero)->f[0x174/4] / decel;
                    if ((ticks_to_stop > 4.0f) && ((f32) (*(u8 *)((u8 *)(body_moby) + 0x41)) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, ticks_to_stop, 0.5f, -1.0f);
                        if (((Hero *)hero)->f[0xC00/4] > 1.1f) {
                            ((Hero *)hero)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)hero)->f[0xC00/4] = 1.0f;
                    }
                }
            } else if (move_state == 4) {
                decel = 0.0108f;
                if (((Hero *)hero)->b[0x1474] != 0) {
                    decel = 0.00068000006f;
                }
            } else {
                decel = 0.007080001f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((V4 *)(hero + 0xF0));
            hero_decay_residual(decel);
            if ((((Hero *)hero)->b[0x1479] != 0) && (gravity_boots_owned[0] != 0)) {
                velocity = (s32)(hero + 0xF0);
                if (((Hero *)hero)->f[0x33C/4] > 0.2f) {
                    hero_lower_along_up(velocity, velocity + 0x30, 0.0088f);
                } else {
                    hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0216f);
                    if (((Hero *)hero)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)hero)->q[0x80/16]) = *(u128_t *)(&((Hero *)hero)->q[0x2F0/16]);
                        ((Hero *)hero)->f[0x33C/4] = 0.0f;
                        ((Hero *)hero)->h[0x36E/2] = 0;
                    }
                }
            } else {
                hero_wall_push_out(0);
                if (((Hero *)hero)->h[0x36E/2] == 0) {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0x130, 0.010000001f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
    case 0x81:
        if (((Hero *)hero)->ptr[0x734/4] == 0) {
            ((Hero *)hero)->ptr[0x734/4] = moby_spawn(0x52A, 0x80);
            if (((Hero *)hero)->ptr[0x734/4] == 0) {
                goto end81;
            }
            *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x10) = ((Hero *)hero)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0xF0) = ((Hero *)hero)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x34) |= 0x800;
            moby_update_bounds(((Hero *)hero)->ptr[0x734/4]);
            moby_play_sound(0, 0, ((Hero *)hero)->ptr[0x734/4]);
            if (((Hero *)hero)->ptr[0x734/4] == 0) {
                goto end81;
            }
        }
        *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) += 6;
        if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0xF0);
        moby_update_bounds(((Hero *)hero)->ptr[0x734/4]);
    end81:
        ((Hero *)hero)->i[0xF8/4] = 0;
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), vec_length_xy((s32)(hero + 0xF0)) * 0.90400004f);
        hero_surface_float();
        break;
    case 0x50:
        if (((Hero *)hero)->ptr[0x734/4] == 0) {
            ((Hero *)hero)->ptr[0x734/4] = moby_spawn(0x52A, 0x80);
            if (((Hero *)hero)->ptr[0x734/4] == 0) {
                goto end50;
            }
            *(f32 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x2C) *= 0.5f;
            *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x10) = ((Hero *)hero)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0xF0) = ((Hero *)hero)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x34) |= 0x800;
            moby_update_bounds(((Hero *)hero)->ptr[0x734/4]);
            moby_play_sound(0, 0, ((Hero *)hero)->ptr[0x734/4]);
            if (((Hero *)hero)->ptr[0x734/4] == 0) {
                goto end50;
            }
        }
        *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) += 6;
        if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0xF0);
        moby_update_bounds(((Hero *)hero)->ptr[0x734/4]);
    end50:
        ((Hero *)hero)->i[0xF8/4] = 0;
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), vec_length_xy((s32)(hero + 0xF0)) * 0.90400004f);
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
        void *gear_moby;
        s32 i;
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (((Hero *)hero)->i[0x1B8/4] >= 0x3B) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 sound_slot = ((Hero *)hero)->i[0x27A0/4];
            if (sound_slot != -1) {
                u8 *sound_record = (u8 *)sound_slots_base + (sound_slot << 7);
                if (*(void **)(sound_record + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) {
                    if (*(u8 *)(sound_record + 0xD0) != 0) {
                        sound_stop(sound_slot);
                    }
                }
            }
            }
            ((Hero *)hero)->i[0x27A0/4] = -1;
        }
        if (((Hero *)hero)->h[0x9CA/2] != 0) {
            s32 bubble_count;
            timer_tick_short((s32) (((void*)hero) + 0x9CA));
            bubble_count = (s32) ((u16) ((Hero *)hero)->h[0x9CA/2] << 0x10) >> 0x12;
            hero_spawn_motion_particles((bubble_count >= 9) ? 8 : bubble_count, 0, 0);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x32) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            f32 ground_clearance = ((Hero *)hero)->f[0xC18/4];
            if (ground_clearance > 0.0f) {
                if (ground_clearance < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x33) {
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                s32 ticks_in_state = ((Hero *)hero)->i[0x1B8/4];
                if (ticks_in_state < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - ticks_in_state) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 sub_state = ((Hero *)hero)->i[0x25C8/4];
        if (sub_state == 1) {
            s32 surface_ticks;
            if (((Hero *)hero)->i[0x1B8/4] == sub_state) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)hero)->h[0x9CA/2] = 0x3A;
            }
            surface_ticks = ((Hero *)hero)->i[0x9A0/4] + 1;
            ((Hero *)hero)->i[0x9A0/4] = surface_ticks;
            if (surface_ticks >= 0x22) {
                ((Hero *)hero)->i[0x25C8/4] = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        pitch_target = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (hero_pad->f[0x128/4] < hero_pad->f[0x12C/4]) {
            strongest_press = hero_pad->f[0x12C/4];
        } else {
            strongest_press = hero_pad->f[0x128/4];
        }
        pitch_rate_cap += strongest_press * 0.010471976f;
        if (((hero_pad->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)hero)->i[0x25C8/4] == 1)) {
            pitch_target = hero_pad->f[0x12C/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->i[0x1DC/4] != 0x79) {
                s32 positive_hold_ticks = ((Hero *)hero)->uh[0x9C2/2] + 1;
                ((Hero *)hero)->uh[0x9C0/2] = 0;
                pitch_target = (f32) (s16) positive_hold_ticks * 0.5f / 17.0f + 0.5f;
                ((Hero *)hero)->uh[0x9C2/2] = positive_hold_ticks;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            if ((((Hero *)hero)->i[0x25C8/4] == 1) && (pitch_target < 0.35f)) {
                pitch_target = 0.35f;
            }
            pitch_target = pitch_target * 1.3613569f;
        } else if (hero_pad->i[0x1A0/4] & 0x40) {
            pitch_target = hero_pad->f[0x128/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->i[0x1DC/4] != 0x79) {
                s32 negative_hold_ticks = ((Hero *)hero)->uh[0x9C0/2] + 1;
                ((Hero *)hero)->uh[0x9C2/2] = 0;
                ((Hero *)hero)->uh[0x9C0/2] = negative_hold_ticks;
                pitch_target = (f32) (s16) negative_hold_ticks * 0.5f / 17.0f + 0.5f;
                if (pitch_target > 1.0f) {
                    pitch_target = 1.0f;
                }
            }
            pitch_target = pitch_target * -1.3613569f;
        } else {
            ((Hero *)hero)->uh[0x9C0/2] = 0;
            ((Hero *)hero)->uh[0x9C2/2] = 0;
        }
        }
        if (hero_pad->i[0x1A0/4] & 0x40) {
            ((Hero *)hero)->uh[0x9CE/2]++;
            if (hero_pad->f[0x128/4] > 0.75f) {
                s32 hard_press_ticks = ((Hero *)hero)->uh[0x9CC/2] + 1;
                ((Hero *)hero)->uh[0x9CC/2] = hard_press_ticks;
                if ((s16) hard_press_ticks >= 0x4C) {
                    if (((Hero *)usage_records)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0x84/2]++;
                    }
                }
                scaled_time = ((s32)play_time_ticks * 5 + 2) / 6;
                if (((Hero *)usage_records)->u[0x88/4] < scaled_time) {
                    ((Hero *)usage_records)->u[0x88/4] = scaled_time;
                }
                ((Hero *)usage_records)->u[0x8C/4] = ((Hero *)usage_records)->u[0x8C/4] | (1 << level_current) | 0x80000000;
            } else {
                ((Hero *)hero)->uh[0x9CC/2] = 0;
            }
        } else {
            ((Hero *)hero)->uh[0x9CE/2] = 0;
            ((Hero *)hero)->uh[0x9CC/2] = 0;
        }
        if (hero_pad->i[0x1A4/4] & 0x40) {
            if ((level_frame_count - ((Hero *)hero)->i[0x9D4/4]) < 0x3A) {
                ((Hero *)hero)->i[0x9D0/4]++;
            }
            ((Hero *)hero)->i[0x9D4/4] = level_frame_count;
        }
        if (((Hero *)hero)->h[0x9CE/2] >= 0x3B) {
            ((Hero *)hero)->i[0x9D0/4] = 0;
        }
        if (hero_pad->i[0x1A0/4] & 0x80) {
            ((Hero *)hero)->i[0x9D0/4] = 0;
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x33) {
            pitch_target = 0.0f;
        }
        old_pitch = ((Hero *)hero)->f[0x94/4];
        angle_spring((s32) (hero + 0x94), pitch_target, (s32) (hero + 0x9A8), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = angle_sub(((Hero *)hero)->f[0x94/4], old_pitch);
        hero_stick_move(1.0f, 0);
        hero_turn_towards(0, 0.01008f, 0.115200005f, 0.10471976f);
        ((Hero *)hero)->f[0x9AC/4] = ((Hero *)hero)->f[0x1A4/4];
        timer_tick((s32) (hero + 0x9B4));
        if (((Hero *)hero)->i[0x25C8/4] == 1) {
            ((Hero *)hero)->f[0x1B0/4] = 0.120000005f;
        } else if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (hero_pad->i[0x1A0/4] & 0xA) {
                ((Hero *)hero)->f[0x1B0/4] = 0.14000002f;
            } else {
                ((Hero *)hero)->f[0x1B0/4] = 0.056000005f;
            }
        } else {
            ((Hero *)hero)->f[0x1B0/4] = 0.060000002f;
        }
        {
        f32 speed_scale;
        f32 min_scale;
        speed_scale = ((Hero *)hero)->f[0x2838/4];
        if ((hero_pad->i[0x1A0/4] & 0xC0) || (((Hero *)hero)->i[0x25C8/4] == 1)) {
            if (speed_scale < 1.0f) {
                speed_scale = 1.0f;
            }
        }
        if (((Hero *)hero)->f[0x2838/4] > 0.15f) {
            min_scale = 0.35f;
            if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
                min_scale = 0.4f;
            }
            if (speed_scale < min_scale) {
                speed_scale = min_scale;
            }
        }
        if ((((Hero *)hero)->u[0x25C4/4] != 0x34) || !(hero_pad->i[0x1A0/4] & 0xA)) {
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * speed_scale;
        }
        }
        if (timer_tick((s32)(hero + 0x9B0)) != 0) {
            Hero *ratchet = (Hero *)hero;
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)vec_a);
            (*(u128_t*)vec_c) = 0;
            vec_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)vec_c);
            vec_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                delay_min = 3;
                delay_max = 9;
            } else {
                delay_min = 0x21;
                delay_max = 0x4B;
            }
            ratchet->i[0x9B0/4] = rand_int(delay_min, delay_max);
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (timer_tick_short((s32) (hero + 0x9B8)) != 0) {
                gear_moby = ((Hero *)hero)->ptr[0x12F0/4];
                if (gear_moby != 0) {
                    if (*(s16 *)((u8 *)gear_moby + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) gear_moby, i % 2, (s32)vec_a);
                            (*(u128_t*)vec_c) = 0;
                            vec_c[0] = -0.15f;
                            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
                            vec_a[0] += rand_range(0.0f, 0.03f);
                            vec_a[1] += rand_range(0.0f, 0.03f);
                            vec_a[2] += rand_range(0.0f, 0.03f);
                            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
                            vec_add_dir_from_angles((s32)vec_b, (s32)vec_b, -0.015000001f, ((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x94/4]);
                            ((Hero *)hero)->h[0x9B8/2] = (0.14000002f - ((Hero *)hero)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)vec_a, (s32)vec_b, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            hero_approach_speed(0.0052000005f, 0.0032000002f);
        } else {
            hero_approach_speed(0.0028000001f, 0.0016000001f);
        }
        neg_pitch = angle_add(-((Hero *)hero)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)hero)->u[0x25C4/4];
        if (swim_state == 0x34) {
            dir_from_angles((s32)hero + 0xF0, ((Hero *)hero)->f[0x1B4/4], ((Hero *)hero)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x32) {
            glide_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.0f;
            if ((((Hero *)hero)->i[0x25D0/4] == 0x34) && (((Hero *)hero)->i[0x1B8/4] < 0xC) && (glide_speed < 0.09f)) {
                glide_speed = 0.09f;
            }
            dir_from_angles((s32)(hero + 0xF0), glide_speed, ((Hero *)hero)->f[0x98/4], neg_pitch);
        } else if (swim_state == 0x33) {
            drift_speed_now = vec_length((s32) (hero + 0x160));
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                approach_float((s32) &drift_speed_now, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &drift_speed_now, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), drift_speed_now);
            *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        }
        hero_wall_push_out(0);
        roll_target = ((Hero *)hero)->f[0x9AC/4] * fast_cos(neg_pitch) * -7.0f;
        angle_spring((s32) (hero + 0x90), roll_target, (s32) (hero + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 bend_pitch = pitch_change * 47.0f;
        f32 bend_yaw;
        f32 bend_roll;
        ((Hero *)hero_joint_springs)->f[0x114/4] = bend_pitch;
        ((Hero *)hero_joint_springs)->f[0x118/4] = roll_target * 1.5f;
        ((Hero *)hero_joint_springs)->f[0x110/4] = roll_target * 1.4f;
        if (bend_pitch > 0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = 0.87266463f;
        } else if (bend_pitch < -0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = -0.87266463f;
        }
        bend_yaw = pitch_change * 40.0f;
        bend_roll = roll_target * 1.1f;
        ((Hero *)hero_joint_springs)->f[0x364/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x368/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x324/4] = bend_yaw;
        ((Hero *)hero_joint_springs)->f[0x328/4] = bend_roll;
        ((Hero *)hero_joint_springs)->f[0x414/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x418/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x3D4/4] = bend_yaw;
        ((Hero *)hero_joint_springs)->f[0x3D8/4] = bend_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 particle_count;
        particle_count = 0xA - (((Hero *)hero)->i[0x1B8/4] / 3);
        hero_spawn_motion_particles((particle_count >= 9) ? 8 : particle_count, 0, 0);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_push_out(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_push_out(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 state_ticks;
        drift_speed = vec_length((s32)(hero + 0x160));
        approach_float((s32)&drift_speed, 0.0f, 0.0016000001f);
        vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), drift_speed);
        *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        if (timer_tick((s32)(hero + 0x9B0)) == 2) {
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)vec_a);
            (*(u128_t*)vec_c) = 0;
            vec_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)vec_c, (s32)vec_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)vec_a, (V4 *)vec_a, (V4 *)vec_c);
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)vec_c, (s32)vec_c, 0.030000001f);
            vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)vec_c);
            vec_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)vec_a, (s32)vec_b, 25200.0f, -1.0f, 0x88A0A0A0);
            state_ticks = ((Hero *)hero)->i[0x1B8/4];
            if (state_ticks < 0x21) {
                ((Hero *)hero)->i[0x9B0/4] = rand_int(2, 4) + (((Hero *)hero)->i[0x1B8/4] / 5);
            } else if (state_ticks >= 0x3B) {
                ((Hero *)hero)->i[0x9B0/4] = rand_int(8, 0x11);
            }
        }
        if (((Hero *)hero)->f[0x9BC/4] > 0.0f) {
            ((Hero *)hero)->f[0x9BC/4] = 0.0f;
        }
        approach_float((s32)hero + 0x9BC, -0.030000001f, 0.0006f);
        ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0x9BC/4];
        }
        break;
    case 0x35:
    case 0x36:
        {
        s32 spray_count;
        f32 swim_speed;
        f32 floor_distance;
        if (((Hero *)hero)->u[0x25C4/4] == 0x36) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (((Hero *)hero)->f[0x174/4] > 0.030000001f) {
            hero_water_drops(4, 0xC);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x35) && (((Hero *)hero)->f[0x174/4] > 0.020000001f)) {
            hero_water_wake(0, 1);
        }
        if (((Hero *)hero)->h[0x9CA/2] != 0) {
            ((Hero *)hero)->h[0x9CA/2] -= 1;
            spray_count = ((Hero *)hero)->h[0x9CA/2] >> 3;
            hero_spawn_motion_particles((spray_count >= 7) ? 6 : spray_count, 0, 0);
        }
        ((Hero *)hero)->f[0xC00/4] = 0.6f;
        hero_stick_move(0.060000002f, 0);
        if ((hero_pad->i[0x1D4/4] == 0) && (((Hero *)hero)->f[0x1B0/4] < 0.030000001f)) {
            ((Hero *)hero)->f[0x1B0/4] = 0.030000001f;
        }
        hero_turn_towards(0, 0.01008f, 0.115200005f, 0.10471976f);
        timer_tick((s32)(hero + 0x728));
        if (((Hero *)hero)->u[0x25C4/4] == 0x35) {
            if ((hero_pad->i[0x1D4/4] != 0) && (((Hero *)hero)->i[0x728/4] != 0)) {
                ((Hero *)hero)->f[0x1B0/4] = 0.060000002f;
            }
            if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 0.7853982f) {
                ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            }
            hero_approach_speed(0.0016000001f, 0.002f);
            swim_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.5f;
            ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0x98/4]) * swim_speed;
            {
            f32 swim_speed_y = fast_sin(((Hero *)hero)->f[0x98/4]) * swim_speed;
            ((Hero *)hero)->f[0xF8/4] = 0.0f;
            ((Hero *)hero)->f[0xF4/4] = swim_speed_y;
            }
        } else {
            ((Hero *)hero)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(hero + 0xF0));
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x35) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            floor_distance = ((Hero *)hero)->f[0xC18/4];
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
        if (((Hero *)hero)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.040000003f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.007080001f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0) + 0x20, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0216f);
        }
        if ((anim != -1) && (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x60) & 2) && (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) == 0x31)) {
            hero_anim_set(hero_l02_idle_sequence(0), 0, 4.0f);
        }
        }
        break;
    case 0x8F:
    case 0x90:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.007080001f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0x120), 0.0088f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0216f);
        }
        if (((Hero *)hero)->ptr[0xA90/4] != 0) {
            ((Hero *)hero)->f[0x1A0/4] = fast_atan2(*(f32 *)((u8 *)((Hero *)hero)->ptr[0xA90/4] + 0x10) - *(f32 *)((u8 *)ratchet_moby + 0x10), *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA90/4] + 0x14) - *(f32 *)((u8 *)ratchet_moby + 0x14));
            hero_turn_towards(0, 0.028800001f, 0.21600002f, 0.12566371f);
        }
        break;
    case 0x23:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.007080001f, 0.007080001f);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.007080001f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0x120), 0.0088f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0216f);
        }
        if (((Hero *)hero)->ptr[0xA24/4] != 0) {
            ((Hero *)hero)->f[0x1A0/4] = fast_atan2(*(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)ratchet_moby + 0x10), *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)ratchet_moby + 0x14));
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
        *(u128_t *)vec_a = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10);
        target_distance = vec_distance((s32)(hero + 0x80), (s32)vec_a);
        ((Hero *)hero)->f[0xA30/4] = target_distance;
        ((Hero *)hero)->f[0xA2C/4] = 50.0f;
        if (((Hero *)hero)->f[0xA20/4] > 0.0f) {
            ((Hero *)hero)->f[0xA2C/4] = target_distance / ((Hero *)hero)->f[0x170/4];
        }
        pull_phase = ((Hero *)hero)->i[0x25C8/4];
        if (pull_phase == 0) {
            approach_float((s32)(hero + 0xA20), 0.54f, 0.032f);
            target_yaw = fast_atan2(*(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)ratchet_moby + 0x10), *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)ratchet_moby + 0x14));
            if (((Hero *)hero)->i[0x3C0/4] != 0) {
                if (angle_between(((Hero *)hero)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = angle_add(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)hero)->f[0x1A0/4] = target_yaw;
            hero_turn_towards(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_phase == 1) {
            approach_float((s32)(hero + 0xA20), 0.0f, 0.016800001f);
        }
        if ((quadratic_solve(&arrive_ticks, &other_root, -0.008400001f, ((Hero *)hero)->f[0xA20/4], -(((Hero *)hero)->f[0xA30/4] - 1.9f)) > 0) && (arrive_ticks > 0.0f)) {
            ((Hero *)hero)->f[0xA2C/4] = arrive_ticks;
            ((Hero *)hero)->i[0x25C8/4] = 1;
        }
        ((Hero *)hero)->h[0x226/2] = 3;
        if (((Hero *)hero)->f[0xA2C/4] < 17.0f) {
            ((Hero *)hero)->i[0xA34/4] = 1;
        }
        if (((Hero *)hero)->i[0xA34/4] != 0) {
            StepAngleTowardTarget((s32)(hero + 0x94), 0, 0.0f, 0.07679449f);
        } else {
            f32 aim_pitch = angle_add(-fast_atan2(vec_distance_xy((s32)(hero + 0x80), (s32)vec_a), vec_a[2] - ((Hero *)hero)->f[0x88/4]), 1.5707964f);
            StepAngleTowardTarget((s32)(hero + 0x94), 0, aim_pitch, 0.12915437f);
        }
        vec_c[0] = fast_cos(angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f)) * -0.57f;
        vec_c[1] = fast_sin(angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f)) * -0.57f;
        *(s32 *)&vec_c[2] = 0;
        vec_add_ba((V4 *)vec_c, (V4 *)vec_c, (V4 *)(hero + 0x80));
        vec_sub_ab((V4 *)vec_b, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10), (V4 *)vec_c);
        vec_set_length((s32)(hero + 0xF0), (s32)vec_b, ((Hero *)hero)->f[0xA20/4]);
        if (((Hero *)hero)->f[0xA2C/4] < 25.0f) {
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - (25.0f - ((Hero *)hero)->f[0xA2C/4]) * 0.011600001f;
        }
        }
        break;
    case 0x25:
        approach_float((s32)(hero + 0xA3C), ((Hero *)hero)->f[0xA40/4], 0.20000002f);
        *(u128_t *)(hero + 0xF0) = *(u128_t *)(hero + 0x110);
        vec_scale((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.9f);
        ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.006f;
        *(u128_t *)vec_a = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10);
        ((Hero *)hero)->f[0xA30/4] = vec_distance((s32)(hero + 0x80), (s32)vec_a);
        vec_add_ba((V4 *)vec_b, (V4 *)(hero + 0x80), (V4 *)(hero + 0xF0));
        vec_sub_ba((V4 *)vec_d, (V4 *)vec_b, (V4 *)vec_a);
        vec_set_length((s32)vec_d, (s32)vec_d, ((Hero *)hero)->f[0xA3C/4]);
        vec_add_ba((V4 *)vec_c, (V4 *)vec_a, (V4 *)vec_d);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)vec_c, (V4 *)(hero + 0x80));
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
        void *anchor_moby;
        void *anchor_pvars;
        f32 min_planar_speed;
        f32 side_yaw;
        f32 inverse_rotation[16] __attribute__((aligned(16)));
        f32 rope[4] __attribute__((aligned(16)));
        f32 hand_offset[4] __attribute__((aligned(16)));
        if ((((Hero *)hero)->i[0xC08/4] & 2) && ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 10.0f);
            ((Hero *)hero)->f[0xC00/4] = 0.3f;
        }
        anchor_moby = ((Hero *)hero)->ptr[0xA54/4];
        old_up_velocity = ((Hero *)hero)->f[0xF8/4];
        if (anchor_moby != 0) {
            if ((*(void **)((u8 *)anchor_moby + 0x68) != 0) && (*(s32 *)((u8 *)*(void **)((u8 *)anchor_moby + 0x68) + 0x34) != 0)) {
                yaw_or_ticks = *(f32 *)((u8 *)anchor_moby + 0xF8);
                if (angle_between(yaw_or_ticks, ((Hero *)hero)->f[0x98/4]) > 90.0f) {
                    yaw_or_ticks = angle_add(yaw_or_ticks, 3.1415927f);
                }
                angle_spring((s32)(hero + 0xA6C), yaw_or_ticks, (s32)(hero + 0xA78), 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xA6C/4];
        hero_turn_towards(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((V4 *)vec_a, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10), (V4 *)(hero + 0x80));
        vec_set_length((s32)vec_a, (s32)vec_a, 1.0f);
        if (vec_a[2] < 0.23f) {
            vec_a[2] = 0.23f;
        }
        qzero((V4 *)vec_c);
        vec_c[2] = ((Hero *)hero)->f[0x98/4];
        matrix_from_angles((s32)work_mtx, (s32)vec_c);
        matrix_transpose_rotation((s32)inverse_rotation, (s32)work_mtx);
        vec4_transform((s32)vec_a, (s32)vec_a, (s32)inverse_rotation);
        vec_b[0] = -fast_atan2(sqrt_asm(vec_a[0] * vec_a[0] + vec_a[2] * vec_a[2]), vec_a[1]);
        vec_b[1] = fast_atan2(vec_a[2], vec_a[0]);
        angle_spring((s32)(hero + 0x94), vec_b[1], (s32)(hero + 0xA4), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        angle_spring((s32)(hero + 0x90), vec_b[0], (s32)(hero + 0xA0), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = ((Hero *)hero)->f[0x88/4] < *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x18);
        if (((Hero *)hero)->h[0xA5C/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)hero)->i[0x1B8/4] >= 0x22) && (((Hero *)hero)->f[0x2838/4] > 0.25f)) {
                hero_stick_move(1.0f, 0);
                pull_rate = ((Hero *)hero)->f[0x2838/4] * 0.0042000003f;
                if (pull_rate > 0.10000001f) {
                    pull_rate = 0.10000001f;
                }
                vec_d[0] = fast_cos(((Hero *)hero)->f[0x1A0/4]) * pull_rate;
                vec_d[1] = fast_sin(((Hero *)hero)->f[0x1A0/4]) * pull_rate;
                *(s32 *)&vec_d[2] = 0;
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)vec_d);
            }
            if (((Hero *)hero)->h[0xA5C/2] != 0) {
                if ((vec_distance_xy((s32)(hero + 0x80), (s32)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10)) < (((Hero *)hero)->f[0xA60/4] * 1.57f)) || (((Hero *)hero)->f[0x33C/4] > 1.5f)) {
                    hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0x110), 0.016f);
                    if ((((Hero *)hero)->h[0xA7E/2] != 0) && (hero_up_component((s32)(hero + 0xF0)) > 0.0f)) {
                        vec_sub_ab((V4 *)vec_d, (V4 *)(hero + 0x80), (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10));
                        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0228f);
                    }
                }
                pull_rate = vec_length((s32)hero_intended_velocity) * 0.0003f;
                vec_scale((s32)vec_d, (s32)hero_intended_velocity, -1.0f);
                vec_set_length((s32)vec_d, (s32)vec_d, pull_rate);
                vec_add_ab((V4 *)hero_intended_velocity, (V4 *)hero_intended_velocity, (V4 *)vec_d);
            }
        }
        if (((Hero *)hero)->ptr[0xA54/4] != 0) {
            anchor_pvars = *(void **)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x68);
            if (anchor_pvars != 0) {
                swing_speed = vec_length((s32)(hero + 0xF0));
                if (((Hero *)anchor_pvars)->f[0xC/4] < swing_speed) {
                    approach_float((s32)&swing_speed, ((Hero *)anchor_pvars)->f[0xC/4], 0.006f);
                    vec_set_length((s32)(hero + 0xF0), (s32)(hero + 0xF0), swing_speed);
                }
            }
        }
        side_yaw = angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f);
        hand_offset[0] = fast_cos(side_yaw) * 0.15f;
        hand_offset[1] = fast_sin(side_yaw) * 0.15f;
        *(s32 *)&hand_offset[2] = 0;
        vec_add_ba((V4 *)hand_offset, (V4 *)hand_offset, (V4 *)(hero + 0x80));
        vec_add_ba((V4 *)vec_d, (V4 *)hand_offset, (V4 *)(hero + 0xF0));
        vec_sub_ba((V4 *)rope, (V4 *)vec_d, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10));
        vec_set_length((s32)rope, (s32)rope, ((Hero *)hero)->f[0xA64/4]);
        vec_add_ba((V4 *)vec_d, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10), (V4 *)rope);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)vec_d, (V4 *)hand_offset);
        length_change = ((Hero *)hero)->f[0xA64/4];
        game_spring((s32)(hero + 0xA64), (s32)(hero + 0xA68), ((Hero *)hero)->f[0xA60/4], ((Hero *)hero)->f[0xA84/4], ((Hero *)hero)->f[0xA88/4], ((Hero *)hero)->f[0xA8C/4]);
        length_change = ((Hero *)hero)->f[0xA64/4] - length_change;
        if (((Hero *)hero)->f[0xA64/4] < vec_length((s32)rope)) {
            vec_set_length((s32)rope, (s32)rope, length_change);
            vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)rope);
        }
        if ((((Hero *)hero)->h[0xA7E/2] != 0) && (below_anchor != 0)) {
            min_planar_speed = 0.28000003f;
            planar_speed_now = vec_length_xy((s32)(hero + 0xF0));
            if (planar_speed_now < min_planar_speed) {
                game_spring((s32)&planar_speed_now, (s32)(hero + 0xA74), min_planar_speed, 0.06768f, 0.43200004f, 0.0f);
                vec_d[0] = fast_cos(((Hero *)hero)->f[0xA6C/4]) * ((Hero *)hero)->f[0xA74/4];
                vec_d[1] = fast_sin(((Hero *)hero)->f[0xA6C/4]) * ((Hero *)hero)->f[0xA74/4];
                vec_d[2] = 0.0f;
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)vec_d);
            }
        }
        if ((((Hero *)hero)->h[0xA5C/2] != 0) && (((Hero *)hero)->h[0x36E/2] != 0) && (((old_up_velocity < 0.0f) && (((Hero *)hero)->f[0xF8/4] > 0.0f)) || (((Hero *)hero)->h[0xA7C/2] != 0))) {
            ((Hero *)hero)->h[0xA7E/2] = 0;
            yaw_or_ticks = sqrt_asm(((Hero *)hero)->f[0xA60/4] / ((Hero *)hero)->f[0xA70/4]) * 3.1415927f;
            swing_anim_phase = ((Hero *)hero)->h[0xA7C/2];
            if (swing_anim_phase != 0) {
                swinging_forward = swing_anim_phase == 1;
            } else {
                *(u128_t *)vec_d = ((Hero *)hero)->q[0x110/16];
                swinging_forward = hero_forward_dot((s32)vec_d) > 0.0f;
            }
            if (swinging_forward != 0) {
                if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) != 0x30) {
                    hero_anim_set(0x30, 6, 14.0f);
                    ((Hero *)hero)->h[0xA7C/2] = 1;
                } else if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) {
                    hero_anim_rate_to_frame(42.0f, yaw_or_ticks, 0.5f, -1.0f);
                    ((Hero *)hero)->h[0xA7C/2] = 0;
                }
            } else if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) != 0x30) {
                hero_anim_set(0x30, 0x15, 7.0f);
                ((Hero *)hero)->h[0xA7C/2] = 2;
            } else if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) {
                hero_anim_rate_to_frame(12.0f, yaw_or_ticks, 0.5f, -1.0f);
                ((Hero *)hero)->h[0xA7C/2] = 0;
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
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_data_florana[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero)->b[0x1474] != 0) {
            if (((Hero *)hero)->i[0xBC4/4] != 0) {
                f32 planar_distance = vec_distance_xy((s32)(hero + 0x80), ((Hero *)hero)->i[0xBC4/4] + 0x10);
                contact = 0;
                if ((((Hero *)hero)->b[0x1478] != 0) || (((Hero *)hero)->b[0x147D] != 0) || (((Hero *)hero)->b[0x1477] != 0)) {
                    contact = 1;
                }
                if (((planar_distance > 2.0f) && (planar_distance < 5.0f)) || (contact != 0)) {
                    ((Hero *)hero)->f[0x1B0/4] = 0.09f;
                }
                hero_approach_speed(0.0016000001f, 0.0016000001f);
                ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0x98/4]) * ((Hero *)hero)->f[0x1B4/4];
                ((Hero *)hero)->f[0xF4/4] = fast_sin(((Hero *)hero)->f[0x98/4]) * ((Hero *)hero)->f[0x1B4/4];
            } else {
                hero_approach_speed(0.00080000004f, 0.00080000004f);
                hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), ((Hero *)hero)->f[0x1B4/4]);
            }
        } else {
            hit = 0;
            if ((((Hero *)hero)->b[0x1478] != 0) || (((Hero *)hero)->b[0x1477] != 0) || (((Hero *)hero)->b[0x147D] != 0) || (((Hero *)hero)->f[0x33C/4] > 4.0f)) {
                hit = 1;
            }
            if (((Hero *)hero)->i[0xBC4/4] != 0) {
                vec_sub_ab((V4 *)vec_a, (V4 *)(((Hero *)hero)->i[0xBC4/4] + 0x10), (V4 *)(hero + 0x80));
                goal_distance = hero_frame_length_xy((s32)vec_a);
                if (((goal_distance > 2.0f) && (goal_distance < 5.0f)) || (hit != 0)) {
                    ((Hero *)hero)->f[0x1B0/4] = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_set_length((s32)vec_b, (s32)hero, ((Hero *)hero)->f[0x1B4/4]);
                hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0f);
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)vec_b);
            } else {
                if ((hit != 0) && (((Hero *)hero)->i[0x1B8/4] < 0x3A)) {
                    ((Hero *)hero)->f[0x1B0/4] = 0.09f;
                }
                hero_approach_speed(0.006f, 0.006f);
                hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), ((Hero *)hero)->f[0x1B4/4]);
            }
        }
        if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else if (((Hero *)hero)->f[0xC18/4] < 25.0f) {
            hero_auto_aim(8.0f, 1.0471976f, 1.0471976f);
        }
        rise = 0.15400001f;
        if (((Hero *)hero)->f[0x33C/4] > 2.25f) {
            rise = 0.07700001f;
        } else if (((Hero *)hero)->f[0x33C/4] > 1.8f) {
            rise = 0.10780001f;
        }
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 23.5f) && (((Hero *)hero)->f[0x118/4] < 0.0f) && (((Hero *)hero)->h[0x36E/2] != 0)) {
            *(u128_t *)(vec_a) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
            hero_raise_along_up((s32)vec_a, (s32)vec_a, -0.5f);
            vec_set_length((s32)work_mtx, (s32)hero, 2.0f);
            damage_info_fill((s32)vec_b, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)work_mtx);
            vec_b[3] = 5627.925f;
            (*(u8*)((u8*)vec_c+9)) = 1;
            (*(u16*)((u8*)vec_c+10)) = 0x47;
            (*(u8*)((u8*)vec_c+8)) = 0;
            ball_damage((s32)vec_a, 0x10, 0.4f, (s32)((Hero *)hero)->ptr[0x25C0/4], (s32)vec_b);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            ((Hero *)hero)->h[0x1FA/2] = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                ((Hero *)camera_transform_florana)->i[0x2C/4] = 0;
                ((Hero *)camera_transform_florana)->i[0x48/4] = 0x19;
                ((Hero *)hero)->h[0x224/2] = 0x1D;
                ((Hero *)camera_transform_florana)->f[0x40/4] = 0.1f;
            }
        }
        rise_end_tick = 0xC;
        jump_ticks = ((Hero *)hero)->i[0x1B8/4];
        if (jump_ticks < 7) {
            up_speed = hero_up_component((s32)(hero + 0xF0));
            new_up_speed = up_speed;
            approach_float((s32)&new_up_speed, rise, 0.060000002f);
            hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), new_up_speed);
        } else if (jump_ticks > rise_end_tick) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.052f);
            if (hero_up_component((s32)(hero + 0xF0)) < 0.0f) {
                ((Hero *)hero)->f[0xBE0/4] = 1.0f;
            }
            cap = -0.74000007f;
            if (level_custom_gravity != 0) {
                cap = -1.4000001f;
            }
            if (hero_up_component((s32)(hero + 0xF0)) < cap) {
                hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), cap);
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
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_data_florana[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        go = (((Hero *)hero)->i[0x25D0/4] == 1) && (((Hero *)hero)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
                near = 0;
                if (((Hero *)hero)->b[0x25F4] != 0) {
                    yaw_delta = hero_frame_yaw((s32)(hero + 0xBA0), 0);
                    yaw_distance = hero_frame_yaw((s32)(hero + 0xBA0), 1);
                } else {
                    yaw_delta = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                    yaw_distance = angle_sub_directed(1, ((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                }
                if (yaw_distance < 4.363323f) {
                    near = 1;
                }
                if (yaw_delta > 0.0f) {
                    ((Hero *)hero)->f[0xC00/4] = 1.0f / (yaw_distance + 1.0f);
                }
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
                if (near != 0) {
                    hero_turn_towards(1, 0.08208001f, 0.28800002f, 0.3385939f);
                } else {
                    hero_turn_towards(0, 0.08208001f, 0.28800002f, 0.3385939f);
                }
            } else {
                go = 1;
                if ((((Hero *)hero)->u[0x25C4/4] == 0x88) && (((Hero *)hero)->i[0x1B8/4] >= 0xA)) {
                    go = 0;
                } else if ((((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 6.0f)) {
                    go = 0;
                }
                if (go != 0) {
                    if (((Hero *)hero)->u[0x25C4/4] == 0x15) {
                        hero_auto_aim(14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) == 0x1A) && (anim_frame_crossed(33.0f) != 0)) {
            if ((((Hero *)hero)->b[0x1474] != 0) && (((Hero *)hero)->f[0x170/4] < 0.040000003f)) {
                f32 push = 0.026f;
                ((Hero *)hero)->f[0xF0/4] += fast_cos(((Hero *)hero)->f[0x98/4]) * push;
                ((Hero *)hero)->f[0xF4/4] += fast_sin(((Hero *)hero)->f[0x98/4]) * push;
                ((Hero *)hero)->q[0x140/16] = ((Hero *)hero)->q[0xF0/16];
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0x15) {
            item_in_hand = ((Hero *)hero)->i[0x1228/4];
            if ((item_in_hand == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((item_in_hand == 0x7F) && (((Hero *)hero)->i[0x1228/4] == item_in_hand) && (ammo_get(-1) == 0)) {
                hero_change_state_florana(0, 1);
            } else {
                wrench_throw();
            }
            }
        }
        if (((Hero *)hero)->b[0x1474] != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 back_yaw = angle_add(((Hero *)hero)->f[0x98/4], 3.1415927f);
                f32 back_push = 0.050000004f;
                if (hero_pad->i[0x1A0/4] & pad_button_for(8, 0)) {
                    back_push = 0.060000002f;
                }
                ((Hero *)hero)->f[0xF0/4] += fast_cos(back_yaw) * back_push;
                ((Hero *)hero)->f[0xF4/4] += fast_sin(back_yaw) * back_push;
                ((Hero *)hero)->q[0x140/16] = ((Hero *)hero)->q[0xF0/16];
            }
            hero_ground_move();
        } else {
        hero_approach_speed(0.014800001f, 0.0112000005f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)hero + 0x130, 0.010000001f);
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        }
        }
        break;
    case 0x13:
        {
        Rec2C *attack_record;
        s32 target_moby;
        f32 target_gap;
        f32 gap_window;
        f32 reach;
        f32 max_boost;
        f32 boost;
        f32 yaw_diff;
        f32 gap_error;
        s32 should_aim;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_data_florana[((Hero *)hero)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        if (((Hero *)hero)->b[0x1474] != 0) {
            hero_ground_move();
            break;
        }
        target_moby = ((Hero *)hero)->i[0xBC4/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        attack_record = &hero_attack_data_florana[((Hero *)hero)->h[0xBDC/2]];
        if ((target_moby != 0) && (((Hero *)hero)->i[0x1B8/4] < 3)) {
            target_gap = vec_distance_xy(target_moby + 0x10, (s32)hero + 0x80);
            if (level_custom_gravity != 0) {
                target_gap = vec_distance(((Hero *)hero)->i[0xBC4/4] + 0x10, (s32)hero + 0x80);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (attack_record->w[1] == 0) {
                reach = 0.75f;
                gap_window = 0.8f;
                max_boost = 4.0f;
            } else if (attack_record->w[1] == 1) {
                reach = 0.6f;
                gap_window = 1.7f;
                max_boost = 4.0f;
            } else {
                reach = 1.3f;
                gap_window = 1.7f;
                max_boost = 1.9f;
            }
            if (((Hero *)hero)->i[0x234/4] != 0) {
                gap_window *= 3.0f;
            }
            gap_error = target_gap - reach;
            if (fabs_asm(gap_error) < gap_window + 3.0f) {
                boost = gap_error / 0.9f;
                if (boost > max_boost) {
                    boost = max_boost;
                }
                if (((Hero *)hero)->i[0x234/4] != 0) {
                    boost *= 2.5f;
                }
                if (boost > 1.0f) {
                    ((Hero *)hero)->f[0xBD4/4] = boost;
                }
            }
        }
        switch (attack_record->w[1]) {
        case 0:
            if (((Hero *)hero)->f[0xC18/4] < 18.0f) {
                ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0xBD4/4] * 0.08800001f;
            }
            break;
        case 1:
            if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < 9.0f)) {
                if (((Hero *)hero)->f[0xC18/4] > 8.0f) {
                    ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0xBD4/4] * 0.060000002f;
                } else if (((Hero *)hero)->f[0xC18/4] > 7.0f) {
                    ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0xBD4/4] * 0.09f;
                } else {
                    ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0xBD4/4] * 0.11400001f;
                }
            }
            break;
        case 2:
            if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < 12.0f)) {
                ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0xBD4/4] * 0.07400001f;
            }
            break;
        }
        approach_float((s32)hero + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
            if (((Hero *)hero)->b[0x25F4] != 0) {
                yaw_diff = hero_frame_yaw((s32)hero + 0xBA0, 0);
            } else {
                yaw_diff = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
            }
            boost = fabs_asm(yaw_diff);
            if ((attack_record->w[1] == 1) && (yaw_diff > 0.0f)) {
                ((Hero *)hero)->f[0xC00/4] = 1.0f / (boost + 1.0f);
            }
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            should_aim = 1;
            if ((attack_record->w[1] == 1) && (((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 7.0f)) {
                should_aim = 0;
            }
            if (should_aim != 0) {
                hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (((Hero *)hero)->i[0xBC8/4] != 0) {
            if (((Hero *)hero)->b[0x25F4] != 0) {
                hero_velocity_set_direction((s32)hero + 0xBA0);
            } else {
                hero_velocity_along(((Hero *)hero)->f[0xBCC/4]);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        approach_float((s32)(hero + 0x1B4), 0.0f, 0.0096f);
        if (level_custom_gravity != 0) {
            vec_set_length((s32)(hero + 0xF0), (s32)(hero + 0xBB0), ((Hero *)hero)->f[0x1B4/4]);
            if (((Hero *)hero)->f[0x33C/4] > 0.0f) {
                hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0x130), 0.010000001f);
            } else {
                hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0f);
            }
            vec_scale((s32)(hero + 0x190), (s32)(hero + 0x190) + 0xA20, -1.0f);
        } else {
            ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0xBD0/4]) * ((Hero *)hero)->f[0x1B4/4];
            ((Hero *)hero)->f[0xF4/4] = fast_sin(((Hero *)hero)->f[0xBD0/4]) * ((Hero *)hero)->f[0x1B4/4];
            if (((Hero *)hero)->f[0x33C/4] > 0.0f) {
                ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0x128/4] - 0.010000001f;
            } else {
                ((Hero *)hero)->f[0xF8/4] = 0.0f;
            }
            ((Hero *)hero)->f[0x1A0/4] = angle_add(((Hero *)hero)->f[0xBD0/4], 3.1415927f);
        }
        hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        break;
    case 0x22:
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero)->i[0xBC8/4] != 0) {
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.3385939f);
        } else {
            hero_auto_aim(11.0f, 0.87266463f, -1.0f);
        }
        hero_approach_speed(0.012f, 0.014f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.0216f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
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
        if ((((Hero *)hero)->b[0x1476] != 0) && (((Hero *)hero)->f[0x2848/4] < 0.25f)) {
            flag = 1;
        }
        if ((((Hero *)hero)->b[0x25EA] != 0) || (flag != 0)) {
            if (((Hero *)hero)->f[0x174/4] > 0.020000001f) {
                hero_water_wake(0, 2);
            }
            if (((Hero *)hero)->f[0x174/4] > 0.010000001f) {
                hero_water_drops(2, 4);
            }
            hero_spawn_motion_particles(5, 2, 0);
        }
        if (!((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (((Hero *)hero)->f[0x174/4] < 0.034f) {
                ((Hero *)hero)->b[0x3EC] = 1;
                if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 2.0943952f) {
                    if (((Hero *)hero)->f[0x2838/4] == 1.0f) {
                        ((Hero *)hero)->b[0x3EF] = 1;
                    }
                }
            }
            first_stick_angle = pad_stick_angle_back(1, 0);
            if (angle_between(first_stick_angle, pad_stick_angle_back(7, 0)) > 1.9198622f) {
                if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 1.2217305f) {
                    if (((Hero *)hero)->f[0x2838/4] == 1.0f) {
                        ((Hero *)hero)->b[0x3EF] = 1;
                        ((Hero *)hero)->b[0x3EC] = 1;
                    }
                }
            }
            if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) < 0.08726646f) {
                ((Hero *)hero)->b[0x3EC] = 0;
            }
        }
        if ((((Hero *)hero)->i[0x1E8/4] < 2) && (fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 1.5707964f) && (((Hero *)hero)->b[0x1436] != 0)) {
            ((Hero *)hero)->b[0x3EF] = 1;
            ((Hero *)hero)->b[0x3EC] = 1;
        }
        if ((((Hero *)hero)->b[0x3EF] != 0) && (fabs_asm(((Hero *)hero)->f[0x1A8/4]) < 0.06981317f)) {
            ((Hero *)hero)->b[0x3EF] = 0;
        }
        if (((Hero *)hero)->f[0x2838/4] < 0.2f) {
            if (((Hero *)hero)->i[0x3F0/4] != 0) {
                ((Hero *)hero)->b[0x3EF] = 1;
            }
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0x3D0/16]);
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x3E8/4];
            ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        } else {
            hero_walk_target();
            if ((hero_item_in_slot(0) == 9) && ((((Hero *)hero)->f[0x283C/4] == 1.0f) || (((Hero *)hero)->i[0x3F0/4] != 0)) && (((Hero *)hero)->b[0x25EB] == 0)) {
                *(u128_t *)(&((Hero *)hero)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x190/16]);
                ((Hero *)hero)->f[0x3E8/4] = ((Hero *)hero)->f[0x1A0/4];
                ((Hero *)hero)->i[0x3F0/4] = 1;
            } else {
                *(u128_t *)(&((Hero *)hero)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x0/16]);
                ((Hero *)hero)->f[0x3E8/4] = ((Hero *)hero)->f[0x98/4];
            }
        }
        if (((Hero *)hero)->f[0x9F0/4] > 0.0f) {
            hero_push_decay(0.7f, 0.0f);
            (*(u128_t*)vec_a) = ((Hero *)hero)->q[0x9E0/16];
            new_speed = ((Hero *)hero)->f[0x1B0/4] + hero_forward_dot((s32)vec_a);
            ((Hero *)hero)->f[0x1B0/4] = new_speed;
            if (new_speed < 0.014f) {
                ((Hero *)hero)->f[0x1B0/4] = 0.014f;
            }
            qzero((V4 *)(hero + 0x9E0));
        }
        scale = 1.0f;
        if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            ((Hero *)hero)->f[0x1438/4] = ((Hero *)hero)->f[0x98/4];
            *(u128_t *)(&((Hero *)hero)->q[0x1420/16]) = *(u128_t *)(&((Hero *)hero)->q[0x0/16]);
            if ((((Hero *)hero)->i[0x25C8/4] == 1) && (((Hero *)hero)->b[0x3EF] == 0) && (((Hero *)hero)->b[0x25EB] == 0)) {
                hero_turn_towards(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                abs_turn = fabs_asm(((Hero *)hero)->f[0x1A8/4]);
                if (((((Hero *)hero)->f[0x2838/4] < 0.9f) || ((((Hero *)hero)->b[0x25EB] != 0) && (((Hero *)hero)->b[0x3EF] == 0))) && (abs_turn > 0.7853982f)) {
                    scale = 0.0f;
                }
                hero_walk_turn();
            }
        }
        hero_body_twist();
        hero_back_clank_sway();
        if (((Hero *)hero)->b[0x3EF] != 0) {
            speed_cap = 0.12340001f - fabs_asm(((Hero *)hero)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < ((Hero *)hero)->f[0x1B0/4]) {
                ((Hero *)hero)->f[0x1B0/4] = speed_cap;
            }
        }
        accel = scale * 0.014800001f;
        decel_rate = 0.012f;
        if (((Hero *)hero)->b[0x3EF] != 0) {
            turn_scale = 2.6179938f - ((Hero *)hero)->f[0x1A8/4];
            if (turn_scale > 1.0f) {
                turn_scale = 1.0f;
            }
            if (turn_scale < 0.2f) {
                turn_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * turn_scale;
        }
        abs_turn_now = fabs_asm(((Hero *)hero)->f[0x1A8/4]);
        if ((((Hero *)hero)->f[0x2838/4] < 0.75f) && (abs_turn_now > 0.61086524f)) {
            slow_turn_scale = 1.0f - abs_turn_now * 0.4f;
            if (slow_turn_scale < 0.0f) {
                slow_turn_scale = 0.0f;
            }
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * slow_turn_scale;
        }
        hero_approach_speed(accel, decel_rate);
        if ((((Hero *)hero)->b[0x3EC] != 0) || (((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            if (((Hero *)hero)->b[0x25F4] == 0) {
                if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                    hero_velocity_along(((Hero *)hero)->f[0x1438/4]);
                } else {
                    hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
                }
            } else if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_set_direction((s32) (hero + 0x1420));
            } else {
                hero_velocity_set_direction((s32) (hero + 0x190));
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_push_out(0);
        if (((Hero *)hero)->h[0x214/2] != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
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
        hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.23000002f;
        hero_stick_ease((s32)vec_a, (s32) (hero + 0x970), 0.24480002f);
        tilt = ((Hero *)hero)->f[0x2838/4] * 0.024434611f * vec_a[0];
        if ((level_custom_gravity == 0) && (((Hero *)hero)->i[0x1B8/4] < 0x32)) {
            ((Hero *)hero)->f[0x1B0/4] = 0.6f;
        }
        elapsed_state_ticks = ((Hero *)hero)->i[0x1B8/4];
        tilt_ramp_ticks = 0x2A;
        if (elapsed_state_ticks < tilt_ramp_ticks) {
            tilt *= (f32)elapsed_state_ticks / (f32)tilt_ramp_ticks;
        }
        if ((elapsed_state_ticks >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)hero)->i[0x984/4] = 1;
        }
        if (((Hero *)hero)->f[0x2838/4] > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(u128_t *)(vec_b) = *(u128_t *)(&((Hero *)hero)->q[0x2F0/16]);
            hero_raise_along_up((s32)vec_b, (s32)vec_b, 0.17f);
            vec_spring((s32) (hero + 0x80), (s32)vec_b, (s32) (hero + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (hero + 0x88), (s32) (hero + 0x980), ((Hero *)hero)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)vec_b, (s32)(hero + 0x110), 3.0f);
        vec_add_ab((V4 *)vec_b, (V4 *)vec_b, (V4 *)(hero + 0xE0));
        hit_count = ball_damage((s32)vec_b, 0, 0.57f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        if (hit_count != 0) {
            vec_scale((s32)vec_c, (s32)(hero + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_class_500_to_540(((s32 *)collision_sphere_hits)[hit_index]) != 0) {
                    damage_queue_add(((s32 *)collision_sphere_hits)[hit_index], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32) (hero + 0x80), (s32)vec_c, 1.0f);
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
        ((Hero *)hero_joint_springs)->f[0x60/4] = -lean;
        ((Hero *)hero_joint_springs)->f[0x278/4] = lean * 0.5f;
        ((Hero *)hero_joint_springs)->f[0x1C8/4] = lean * 0.5f;
        }
        break;
    case 0x2E:
        hero_ground_move();
        if (!((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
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
            if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x32) {
                turn_lean = ((Hero *)hero)->f[0x1A8/4];
                if (turn_lean > 1.4f) {
                    turn_lean = 1.4f;
                } else if (turn_lean < -1.4f) {
                    turn_lean = -1.4f;
                }
                ((Hero *)hero_joint_springs)->f[0x60/4] = turn_lean * -0.14f;
                ((Hero *)hero_joint_springs)->f[0x118/4] = turn_lean * 0.3f;
                ((Hero *)hero_joint_springs)->f[0x1C0/4] = turn_lean * -0.22f;
                ((Hero *)hero_joint_springs)->f[0x278/4] = turn_lean * 0.4f;
                ((Hero *)hero_joint_springs)->f[0x274/4] = fabs_asm(turn_lean) * -0.09f;
                ((Hero *)hero_joint_springs)->f[0x270/4] = fabs_asm(turn_lean) * 0.08f;
            } else if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x54) {
                slope_yaw = angle_add(angle_sub(fast_atan2(((Hero *)hero)->f[0x110/4], ((Hero *)hero)->f[0x114/4]), ((Hero *)hero)->f[0x98/4]), 3.1415927f);
                lean_amount = ((Hero *)hero)->f[0x174/4] / 0.060000002f * 0.34906584f;
                if (lean_amount > 0.43633232f) {
                    lean_amount = 0.43633232f;
                }
                {
                f32 lean_pitch = fast_cos(slope_yaw) * lean_amount;
                f32 lean_roll = -fast_sin(slope_yaw) * lean_amount;
                ((Hero *)hero_joint_springs)->f[0x114/4] = lean_pitch;
                ((Hero *)hero_joint_springs)->f[0x110/4] = lean_roll;
                }
            }
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
        } else {
            ((Hero *)hero)->i[0xF8/4] = 0;
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.060000002f);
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
        if ((*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) == 0x53) {
            if (level_current != 2) {
                hero_loop_sound_start(0, (s32)((Hero *)hero)->ptr[0x25C0/4], 0);
            } else {
                hero_loop_sound_start(0, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x17);
            }
            if (level_frame_count & 1) {
                *(u128_t *)vec_b = *(u128_t *)vec_a;
                vec_scale((s32)vec_c, (s32)(hero + 0x110), 0.4f);
                spray_angle = angle_add(((Hero *)hero)->f[0x6B0/4], rand_range_signed(0.0f, 0.5235988f));
                spray_radius = rand_range(0.0f, 0.080000006f);
                vec_c[0] += fast_cos(spray_angle) * spray_radius;
                vec_c[1] += fast_sin(spray_angle) * spray_radius;
                vec_c[2] = rand_range(0.060000002f, 0.10000001f);
                vec_c[3] = -0.014f;
                particle_spawn_spark((s32)vec_b, (s32)vec_c, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(((Hero *)hero)->i[0x690/4], (s32)vec_a, (s32)(hero + 0x670), (s32)(hero + 0x694), (s32)(hero + 0x698), ((Hero *)hero)->i[0x6AC/4], 999.0f, 8.0f, 2.5f);
        if (((Hero *)hero)->i[0x6A0/4] != 0) {
            ((Hero *)hero)->i[0x6A0/4]++;
            *(u128_t *)(hero + 0xF0) = *(u128_t *)(hero + 0x120);
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0088f;
            break;
        }
        spline_advance(((Hero *)hero)->i[0x690/4], (s32)vec_b, (s32)(hero + 0x694), (s32)(hero + 0x698), ((Hero *)hero)->f[0x6A4/4], ((Hero *)hero)->i[0x6AC/4]);
        next_node = step_index(((Hero *)hero)->i[0x690/4], ((Hero *)hero)->i[0x694/4], 1, ((Hero *)hero)->i[0x6AC/4]);
        vec_sub_ba((V4 *)vec_c, (V4 *)((u8 *)((Hero *)hero)->i[0x690/4] + next_node * 16 + 0x10), (V4 *)vec_b);
        if (vec_length((s32)vec_c) < 0.001f) {
            if (((Hero *)hero)->i[0x694/4] == next_node) {
                ((Hero *)hero)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero)->f[0x6B0/4] = fast_atan2(vec_c[0], vec_c[1]);
            ((Hero *)hero)->f[0x6B4/4] = fast_atan2(vec_length_xy((s32)vec_c), vec_c[2]);
        }
        *(u128_t *)(hero + 0x680) = *(u128_t *)vec_c;
        ((Hero *)hero)->q[0x190/16] = *(u128_t *)vec_c;
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x6B0/4];
        hero_turn_towards(0, 0.02592f, 0.28800002f, 0.12915437f);
        approach_float((s32)(hero + 0x6A4), 0.28000003f, 0.0036000002f);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)vec_b, (V4 *)(hero + 0x670));
        vec_sub_ba((V4 *)vec_c, (V4 *)(hero + 0x670), (V4 *)vec_a);
        offset_spring = -vec_length((s32)vec_c);
        game_spring((s32)&offset_spring, (s32)(hero + 0x6B8), 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        offset_length = vec_length((s32)vec_c);
        if (offset_length < ((Hero *)hero)->f[0x6B8/4]) {
            ((Hero *)hero)->f[0x6B8/4] = offset_length;
        }
        if (((Hero *)hero)->f[0x6B8/4] < offset_length) {
            vec_set_length((s32)vec_c, (s32)vec_c, ((Hero *)hero)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)vec_c);
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (((Hero *)hero)->b[0x25F4] != 2) {
            StepAngleTowardTarget((s32)(hero + 0x94), 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0x500), (V4 *)(hero + 0x80));
        vec_clamp_length((s32)(hero + 0xF0), 0.080000006f);
        approach_float((s32)(hero + 0x530), ((Hero *)hero)->f[0x88/4], 0.060000002f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&work_mtx[8]), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->u[0x25C4/4] == 0x19) {
            vec3_cross((s32)work_mtx, (s32)hero + 0x2E0, (s32)(&work_mtx[8]));
        } else {
            vec3_cross((s32)work_mtx, (s32)(&work_mtx[8]), (s32)hero + 0x2E0);
        }
        vec_set_length((s32)work_mtx, (s32)work_mtx, 0.2f);
        vec_add_ba((V4 *)(&work_mtx[4]), (V4 *)(hero + 0x80), (V4 *)work_mtx);
        if (hero_ledge_search((s32)hero + 0x80, (s32)hero + 0x90, 0) == 0) {
            break;
        }
        if (hero_ledge_search((s32)(&work_mtx[4]), (s32)hero + 0x90, (s32)vec_a) != 0) {
            vec_sub_ba((V4 *)(hero + 0xF0), (V4 *)vec_a, (V4 *)(hero + 0x80));
            vec_set_length((s32)hero + 0xF0, (s32)hero + 0xF0, D_L02_001DA480[(s32)((Hero *)hero)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x7B:
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x34C/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x6:
    case 0x2C:
        if (((Hero *)hero)->u[0x25C4/4] == 0x2C) {
            f32 tip_angle;
            tip_angle = 0.0f;
            if (((Hero *)hero)->f[0x33C/4] > 4.0f) {
                tip_angle = 0.43633232f;
            }
            *(u128_t *)vec_a = ((Hero *)hero)->q[0x90/16];
            angle_spring((s32)&vec_a[1], tip_angle, (s32)(hero + 0xA4), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            angle_spring((s32)vec_a, 0.0f, (s32)(hero + 0xA0), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            hero_rotate_about_centre(((Hero *)hero)->f[0xA0/4], ((Hero *)hero)->f[0xA4/4], 0.0f);
            if (((Hero *)hero)->f[0x33C/4] > 1.0f) {
                ((Hero *)hero)->i[0x25C8/4] = 1;
            }
        }
        hero_walk_target();
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_state_movement_florana();
        }
        hero_body_twist();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, ((Hero *)hero)->f[0xA00/4]);
        if (hero_up_component((s32)hero + 0xF0) < -1.0000001f) {
            hero_set_up_component((s32)hero + 0xF0, (s32)hero + 0xF0, -1.0000001f);
        }
        break;
    case 0x79:
        ((Hero *)hero)->c[0x25ED] = 1;
        approach_float((s32)hero + 0xA08, ((Hero *)hero)->f[0xA10/4], 0.0034906587f);
        approach_float((s32)hero + 0xA0C, ((Hero *)hero)->f[0xA14/4], 0.0034906587f);
        hero_rotate_about_centre(((Hero *)hero)->f[0xA08/4], ((Hero *)hero)->f[0xA0C/4], 0.0f);
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.88f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, ((Hero *)hero)->f[0xA00/4]);
        if (hero_up_component((s32)hero + 0xF0) < -1.0000001f) {
            hero_set_up_component((s32)hero + 0xF0, (s32)hero + 0xF0, -1.0000001f);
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
        saved_yaw = ((Hero *)hero)->f[0x1A0/4];
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)camera_yaw_florana)->f[0];
        hero_turn_towards(0, 0.011520001f, 0.43200004f, 0.08726647f);
        ((Hero *)hero)->f[0x1A0/4] = saved_yaw;
        hero_air_steer(0.006f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(spring_gain, spring_damping);
        hero_chest_spring_set_gains(spring_gain, spring_damping);
        hero_neck_spring_set_gains(0.008f, spring_damping);
        body_lean = ((Hero *)hero)->f[0x1A8/4] * 0.7f;
        if (body_lean > 1.2f) {
            body_lean = 1.2f;
        } else if (body_lean < -1.2f) {
            body_lean = -1.2f;
        }
        ((Hero *)hero_joint_springs)->f[0x60/4] = -body_lean * 0.52f;
        if (((Hero *)hero_joint_springs)->f[0x60/4] > 0.28f) {
            ((Hero *)hero_joint_springs)->f[0x60/4] = 0.28f;
        } else if (((Hero *)hero_joint_springs)->f[0x60/4] < -0.28f) {
            ((Hero *)hero_joint_springs)->f[0x60/4] = -0.28f;
        }
        ((Hero *)hero_joint_springs)->f[0x278/4] = body_lean * 1.2f;
        ((Hero *)hero_joint_springs)->f[0x118/4] = body_lean * 0.58f;
        ((Hero *)hero_joint_springs)->f[0x1C0/4] = body_lean * -0.28f;
        if (((Hero *)hero_joint_springs)->f[0x278/4] > 0.6f) {
            ((Hero *)hero_joint_springs)->f[0x278/4] = 0.6f;
        } else if (((Hero *)hero_joint_springs)->f[0x278/4] < -0.6f) {
            ((Hero *)hero_joint_springs)->f[0x278/4] = -0.6f;
        }
        ((Hero *)hero_joint_springs)->f[0x270/4] = fabs_asm(body_lean) * 0.16f;
        ((Hero *)hero_joint_springs)->f[0x64/4] = angle_add(((Hero *)hero_joint_springs)->f[0x64/4], -0.12217305f);
        if (((Hero *)hero)->f[0x2838/4] > 0.1f) {
            yaw_offset = angle_sub(((Hero *)hero)->f[0x1A0/4], ((Hero *)hero)->f[0x98/4]);
            stick_lean = ((Hero *)hero)->f[0x2838/4] * 0.61086524f;
            ((Hero *)hero_joint_springs)->f[0x60/4] = -fast_sin(yaw_offset) * stick_lean;
            ((Hero *)hero_joint_springs)->f[0x64/4] = angle_add(((Hero *)hero_joint_springs)->f[0x64/4], fast_cos(yaw_offset) * stick_lean);
            if (((Hero *)hero_joint_springs)->f[0x60/4] > 0.47123888f) {
                ((Hero *)hero_joint_springs)->f[0x60/4] = 0.47123888f;
            } else if (((Hero *)hero_joint_springs)->f[0x60/4] < -0.47123888f) {
                ((Hero *)hero_joint_springs)->f[0x60/4] = -0.47123888f;
            }
            if (((Hero *)hero_joint_springs)->f[0x64/4] > 0.47123888f) {
                ((Hero *)hero_joint_springs)->f[0x64/4] = 0.47123888f;
            } else if (((Hero *)hero_joint_springs)->f[0x64/4] < -0.47123888f) {
                ((Hero *)hero_joint_springs)->f[0x64/4] = -0.47123888f;
            }
        }
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.028f);
        if (hero_up_component((s32)hero + 0xF0) < -0.22000001f) {
            hero_set_up_component((s32)hero + 0xF0, (s32)hero + 0xF0, -0.22000001f);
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
            s32 first_sound_slot = ((Hero *)hero)->i[0x279C/4];
            if (first_sound_slot != -1) {
                u8 *sound_record = (u8 *)sound_slots_base + (first_sound_slot << 7);
                if ((*(void **)(sound_record + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(sound_record + 0xD0) != 0)) {
                    sound_stop(first_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x279C/4] = -1;
            hero_loop_sound_start(3, (s32) ((Hero *)hero)->ptr[0x25C0/4], 2);
        } else {
            s32 second_sound_slot = ((Hero *)hero)->i[0x2798/4];
            if (second_sound_slot != -1) {
                u8 *sound_record = (u8 *)sound_slots_base + (second_sound_slot << 7);
                if ((*(void **)(sound_record + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(sound_record + 0xD0) != 0)) {
                    sound_stop(second_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x2798/4] = -1;
            hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        }
        base_speed = 0.060000002f;
        if (((Hero *)hero)->i[0x1318/4] == 3) {
            base_speed = 0.10000001f;
        }
        fall_override = ((Hero *)hero)->f[0x284C/4];
        fall_scale = 0.72f;
        if (fall_override != 0.0f) {
            fall_scale = fall_override;
        }
        up_velocity = hero_up_component((s32)hero + 0xF0);
        hero_stick_move(base_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)hero + 0xF0, (s32)hero + 0xF0);
        game_spring((s32)&up_velocity, (s32)hero + 0xA18, -base_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, -up_velocity);
        if (((Hero *)hero)->f[0x88/4] < ((Hero *)hero)->f[0x460/4]) {
            approach_float((s32)hero + 0x460, ((Hero *)hero)->f[0x88/4], 0.080000006f);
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
        if ((((Hero *)hero)->u[0x25C4/4] == 0x1B) && (((Hero *)hero)->h[0x2884/2] == 0) && (((Hero *)hero)->i[0x1318/4] == 3)) {
            if (anim_frame_crossed(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((((Hero *)hero)->h[0x4F8/2] != 0) && (((Hero *)hero)->b[0x1474] != 0)) {
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B4/4];
        } else if (((Hero *)hero)->u[0x25C4/4] == 0x69) {
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B4/4];
            if ((((Hero *)hero)->b[0x46C] != 0) && (((Hero *)hero)->f[0x1B4/4] > 0.12340001f)) {
                ((Hero *)hero)->f[0x1B0/4] = 0.12340001f;
            }
        } else {
            if (((Hero *)hero)->b[0x46C] != 0) {
                hero_stick_move(0.12340001f, 0);
            }
            hero_stick_move(((Hero *)hero)->f[0x474/4], 0);
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x12) {
            if (((Hero *)hero)->i[0x1B8/4] == 0x11) {
                hero_water_splash(3, 0x10, 1);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            ground_height = ((Hero *)hero)->f[0xC18/4];
            if ((ground_height >= 4.0f) && (ground_height <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        startup_ticks = ((Hero *)hero)->h[0x47C/2];
        elapsed_ticks = ((Hero *)hero)->i[0x1B8/4];
        if (elapsed_ticks == startup_ticks) {
            *(u128_t *)(&((Hero *)hero)->q[0x430/16]) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
        }
        if ((((Hero *)hero)->b[0x46C] != 0) || ((elapsed_ticks < startup_ticks) && (ground_state = ((Hero *)hero)->u[0x25C4/4], (ground_state != 0xB)) && (ground_state != 0x10) && (ground_state != 0xC) && (ground_state != 0x11) && (ground_state != 0x1B) && (ground_state != 0x48))) {
            if (((Hero *)hero)->h[0x4F8/2] != 0) {
                hero_ground_move();
                if ((((Hero *)hero)->u[0x25C4/4] == 0xA) && (((Hero *)hero)->i[0x1B8/4] < 8) && (((Hero *)hero)->f[0x178/4] < 0.14000001f)) {
                    f32 step_push = 0.014f;
                    ((Hero *)hero)->f[0xF0/4] += fast_cos(((Hero *)hero)->f[0x98/4]) * step_push;
                    ((Hero *)hero)->f[0xF4/4] += fast_sin(((Hero *)hero)->f[0x98/4]) * step_push;
                    ((Hero *)hero)->q[0x140/16] = ((Hero *)hero)->q[0xF0/16];
                }
            } else {
            if (((Hero *)hero)->b[0x25E4] != 5) {
                hero_turn_towards(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_target_speed = ((Hero *)hero)->f[0x1B4/4];
            if (((Hero *)hero)->b[0x46C] >= 2) {
                ((Hero *)hero)->f[0x1B4/4] = saved_target_speed * 0.4f;
            }
            if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(((Hero *)hero)->f[0x1438/4]);
            } else {
                hero_velocity_along(99999.0f);
            }
            ((Hero *)hero)->f[0x1B4/4] = saved_target_speed;
            if (((Hero *)hero)->b[0x46C] != 1) {
                hero_approach_speed(((Hero *)hero)->f[0x4D0/4], ((Hero *)hero)->f[0x4D4/4]);
            }
            if (((Hero *)hero)->b[0x46C] != 0) {
                if (hero_pad->i[0x1D4/4] != 0) {
                    if (((Hero *)hero)->h[0x36A/2] != 0) {
                        ((Hero *)hero)->f[0x1B4/4] = 0.0f;
                    }
                }
                if (((Hero *)hero)->b[0x46C] != 0) {
                    hero_decay_residual(((Hero *)hero)->f[0x4D4/4]);
                }
            }
            hero_push_decay(0.5f, 0.040000003f);
            if (((Hero *)hero)->u[0x25C4/4] == 9) {
                s32 early_ticks = ((Hero *)hero)->i[0x1B8/4];
                if (early_ticks < (((Hero *)hero)->h[0x47C/2] + 3)) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) early_ticks * 0.0064000003f);
                }
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0xA) {
                s32 push_ticks = ((Hero *)hero)->i[0x1B8/4];
                if (push_ticks < 0x1C) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) push_ticks * 0.021200001f);
                }
            }
            if ((((Hero *)hero)->i[0x1B8/4] < 8) && (((Hero *)hero)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(vec_a) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
                hero_offset_up((s32)vec_a, (s32)vec_a, 0.5f);
                hero_offset_forward((s32)vec_b, (s32)vec_a, 0.95f);
                if (coll_line((s32)vec_a, (s32)vec_b, 4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)hero)->h[0x4F4/2] = 1;
                }
            }
            }
        } else {
            hero_state_movement_florana();
            if (((Hero *)hero)->u[0x25C4/4] == 0x12) {
                max_planar_speed = vec_length_xy((s32)(hero + 0xF0));
                if (max_planar_speed > 0.07400001f) {
                    max_planar_speed = 0.07400001f;
                }
                set_vector_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), max_planar_speed);
            }
        }
        {
        f32 floor_z = ((Hero *)hero)->f[0x338/4];
        f32 tracked_z = ((Hero *)hero)->f[0x460/4];
        if (tracked_z < floor_z) {
            f32 raised_z = tracked_z + 0.120000005f;
            ((Hero *)hero)->f[0x460/4] = raised_z;
            if (floor_z < raised_z) {
                ((Hero *)hero)->f[0x460/4] = floor_z;
            }
        }
        }
        {
        f32 hero_z = ((Hero *)hero)->f[0x88/4];
        if (hero_z < ((Hero *)hero)->f[0x460/4]) {
            ((Hero *)hero)->f[0x460/4] = hero_z;
        }
        }
        if ((((Hero *)hero)->h[0x47C/2] < ((Hero *)hero)->i[0x1B8/4]) && (hero_up_component((s32)(hero + 0xF0)) < 0.001f) && ((((Hero *)hero)->b[0x46D] == 0) || (((Hero *)hero)->i[0x1B8/4] > ((Hero *)hero)->i[0x404/4])) && ((((Hero *)hero)->u[0x25C4/4] != 0xE) || (((Hero *)hero)->i[0x1B8/4] >= 0xF))) {
            f32 stored_speed = ((Hero *)hero)->f[0x428/4];
            ((Hero *)hero)->b[0x46E] = 1;
            if (stored_speed != 0.0f) {
                ((Hero *)hero)->f[0x4F0/4] = stored_speed;
            }
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_body_twist();
        }
        ground_state = ((Hero *)hero)->u[0x25C4/4];
        if ((ground_state == 0x10) || (ground_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x86) {
            update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x10) && (((Hero *)hero)->i[0x1B8/4] >= 8) && (((Hero *)hero)->f[0xC18/4] < 28.0f)) {
            hero_point_local((s32)vec_a, 1, 0.8f, 0.0f, 0.3f);
            struck_count = ball_damage((s32)vec_a, 0, 0.9f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
            if (struck_count != 0) {
                vec_scale((s32)vec_b, (s32)hero + 0x110, 7.0f);
                for (struck_index = 0; struck_index < struck_count; struck_index++) {
                    if (moby_is_class_500_to_540(((s32 *)collision_sphere_hits)[struck_index]) != 0) {
                        damage_queue_add(((s32 *)collision_sphere_hits)[struck_index], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0x80, (s32)vec_b, 1.0f);
                    }
                }
            }
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x38) && (((Hero *)hero)->b[0x46E] == 0) && (((Hero *)hero)->f[0xF8/4] > 0.030000001f)) {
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
        planar_speed = hero_frame_length_xy((s32)(hero + 0xF0));
        slowdown = 0.0016000001f;
        if ((((Hero *)hero)->h[0x36E/2] == 0) && (((Hero *)hero)->i[0x1B8/4] >= 9)) {
            slowdown = 0.004f;
        }
        planar_speed = planar_speed - slowdown;
        if (planar_speed < 0.0f) {
            planar_speed = 0.0f;
        }
        if (((Hero *)hero)->b[0x1479] != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)hero + 0xF0, (s32)hero + 0xF0, planar_speed);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.004f);
        }
        break;
    case 0x91:
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            ((Hero *)hero)->f[0xF8/4] = -0.46000004f;
        }
        break;
    case 0x66:
        {
        f32 move_length;
        f32 accel_scale;
        s32 touched_count;
        s32 touched_index;
        void *touched_moby;
        vec_sub_ab((V4 *)vec_a, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(vec_a[0], vec_a[1]);
        if (level_custom_gravity != 0) {
            move_length = vec_length((s32)vec_a);
        } else {
            move_length = vec_length_xy((s32)vec_a);
        }
        if (move_length > 0.3f) {
            if (level_custom_gravity != 0) {
                Hero *hero_tilted = (Hero *)hero;
                hero_tilted->f[0x2838/4] = 1.0f;
                *(u128_t *)(&hero_tilted->q[0x190/16]) = *(u128_t *)(&hero_tilted->q[0x1B60/16]);
                hero_tilted->f[0x1B0/4] = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_tilted->f[0x1B0/4] = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_tilted->f[0x1B0/4] = D_L02_001DBCC4[5] * 0.020000001f;
                }
            } else {
                Hero *hero_flat = (Hero *)hero;
                hero_flat->f[0x2838/4] = 1.0f;
                hero_flat->f[0x1A0/4] = fast_atan2(vec_a[0], vec_a[1]);
                hero_flat->f[0x1B0/4] = move_length;
                if (move_length < D_L02_001DBCC4[2]) {
                    hero_flat->f[0x1B0/4] = D_L02_001DBCC4[1] * 0.020000001f;
                } else {
                    hero_flat->f[0x1B0/4] = D_L02_001DBCC4[5] * 0.020000001f;
                }
            }
            if (((Hero *)hero)->b[0x25E4] == 1) {
                ((Hero *)hero)->f[0x1B0/4] = 0.018000001f;
            }
        } else {
            if (level_custom_gravity != 0) {
                ((Hero *)hero)->f[0x2838/4] = 1.0f;
                *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0x1B60/16]);
                ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            } else {
                ((Hero *)hero)->f[0x2838/4] = 1.0f;
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x1B4C/4];
                ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            }
        }
        accel_scale = 1.0f;
        if (((Hero *)hero)->b[0x25E4] == 3) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.16406097f);
        } else if (((Hero *)hero)->b[0x25E4] == 1) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.15707964f);
        } else if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_turn_towards(0, 0.0432f, 0.43200004f, 0.15707964f);
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_body_twist();
        }
        hero_approach_speed(accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)(hero + 0x190));
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_wall_push_out(0);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        *(u128_t *)vec_b = *(u128_t *)(&((Hero *)hero)->q[0xE0/16]);
        touched_count = ball_damage((s32)vec_b, 0, ((Hero *)hero)->f[0x284/4] + 0.2f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        for (touched_index = 0; touched_index < touched_count; touched_index++) {
            touched_moby = ((void **)collision_sphere_hits)[touched_index];
            if ((touched_moby != 0) && (*(s16 *)((u8 *)touched_moby + 0xAA) == 0xCB)) {
                damage_queue_add((s32)touched_moby, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0xE0, (s32)zero_vector, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)vec_a, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        if (vec3_dot((s32)vec_a, (s32)(hero + 0x160)) < 0.0f) {
            qzero((V4 *)(hero + 0x160));
        }
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.0108f);
        hero_wall_push_out(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x68:
        qzero((V4 *)(hero + 0xF0));
        ((Hero *)hero)->i[0x1B4/4] = 0;
        hero_velocity_along(99999.0f);
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_wall_push_out(0);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x6A:
        qzero((V4 *)hero_intended_velocity);
        if (((Hero *)(hero_intended_velocity - 0xF0))->f[0x354/4] - ((Hero *)(hero_intended_velocity - 0xF0))->f[0x88/4] > (f32)((Hero *)(hero_intended_velocity - 0xF0))->i[0x1B70/4] * 0.5f) {
            hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
            hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.0050000004f);
        } else {
            hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
            hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        }
        break;
    case 0x7D:
        qzero((V4 *)hero_intended_velocity);
        hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
        hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        break;
    case 0x7E:
        hero_sink_smoke();
        qzero((V4 *)hero_intended_velocity);
        hero_remove_up_component((s32)hero_intended_velocity, (s32)hero_intended_velocity);
        hero_lower_along_up((s32)hero_intended_velocity, (s32)hero_intended_velocity, 0.020000001f);
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.007080001f);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.007080001f);
        hero_wall_push_out(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x57:
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x34C/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)(hero + 0xF0), (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(hero + 0xF0));
        break;
    case 0x53:
        hero_stick_move(0.10000001f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_state_movement_florana();
        }
        if (((Hero *)hero)->h[0x202/2] >= 0x12) {
            ball_damage_pushed((s32)((Hero *)hero)->ptr[0x25C0/4], 1.0f, (s32)hero + 0x80, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.008400001f);
        if (((Hero *)hero)->f[0xF8/4] < -0.3f) {
            ((Hero *)hero)->f[0xF8/4] = -0.3f;
        }
        break;
    case 0x52:
        {
        f32 turn_gap;
        f32 accel_factor;
        f32 turn_strength;
        turn_gap = angle_between(((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x1A0/4]);
        hero_stick_move(0.10000001f, 0);
        if (((Hero *)hero)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)hero)->f[0x1B0/4] = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_gap * 0.3f;
        turn_strength = ((Hero *)hero)->f[0x2838/4] + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        hero_turn_towards(0, turn_strength * 0.050400004f, 0.14400001f, turn_strength * 0.16406097f);
        hero_approach_speed(accel_factor * 0.014800001f, 0.012f);
        if ((((Hero *)hero)->b[0x3EC] != 0) && (((Hero *)hero)->h[0x368/2] == 0)) {
            hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_push_out(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x55:
        {
        f32 slide_speed;
        slide_speed = vec_length_xy((s32)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            slide_speed *= 0.98800004f;
        } else {
            slide_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), slide_speed);
        ((Hero *)hero)->i[0xF8/4] = 0;
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0) + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.004f);
        }
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(hero + 0xF0));
        break;
    }
    /* Restart the sub-state and animation timers when the sub-state or animation changed this
       frame. */
    if (entry_sub_state != ((Hero *)hero)->i[0x25C8/4]) {
        ((Hero *)hero)->i[0x1C0/4] = 0;
    }
    if (entry_sequence != (*(u8 *)((u8 *)(ratchet_moby) + 0x43))) {
        ((Hero *)hero)->i[0x1C4/4] = 0;
    }
}

/* localdecomp:end func_L02_004CAF58 */
