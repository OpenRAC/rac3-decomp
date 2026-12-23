#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_004C4318 */
/* `hero_update_state_vidcomic`: the hero's per-frame state machine on the vidcomic levels (family A2 member,
   7 places, docs/contributing/large-function-families.md): `hero_update_state` plus this level's states 0x9A-0xAE
   (retail 004CC5C8-004CD224), from the staged near miss (Opus family A, 2026-11-08).
   Build needs: "-mvu0-use-vf0-vf2 -O2 -G8 -fopt-stack -mno-check-zero-division @ps2as" on this file,
   its config/levels/divs_nops.txt row (12th entry 0, as the root's), include/vu0.h (the vadd/vsub.xyz
   helpers, qzero(), fabs_asm() and sqrt_asm() at both sqrt.s of case 0x2B). The hero tunables are
   one small-data array (docs/build/globals.md).
   What made the last differences go away (both the order of the argument moves, which sched1
   keeps by insn order where its other ranks tie; EABI gives ints and floats their own registers,
   so only the order shows where a float sits among the ints of a prototype):
   - `hero_wall_probe` takes its pointer last, (f32, f32, f32 *): at 0x9C/0xA1's second call the
     $a0 move then comes after $f13's, into the jal's delay slot, and $f13's into the beqz's.
   - `spline_nearest` takes its first float before its sixth int, (s32 x5, f32, s32, f32, f32):
     at 0xAD's call the 999.0 load then comes before the lw of $t1. The three other sites build
     as before, because there the float is ready before the hero pointer the lw needs.
   Other details that mattered:
   - `hero_point_local`'s int flag last in the prototype (s32, f32, f32, f32, s32): retail loads it
     after the floats at 0xA6's calls;
   - 0xAB's last-point offset through a local, iAB = (count - 1) * 16, else fold distributes it;
   - 0x9E's decrement through a local preset to 0.002f, raised to 0.004f;
   - the 0x27 group's lean calls `hero_stick_move_vidcomic` (the root's `hero_stick_move` has no L30 place);
   - `vidcomic_climb_speed` is a $gp scalar: extern f32 plus `.extern `vidcomic_climb_speed`, 4`;
   - `ball_damage_pushed` returns s32 as its definition does. */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { u8 x0[0x18]; s32 x18; u8 x1C[0xD4]; } ItemDef;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern s32 ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_state_movement_vidcomic(void);
extern void hero_burn_particles(void);
extern Hero *hero_pad;
extern u8 item_weapon_rows[];
extern ItemDef weapon_table_vidcomic[];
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
extern s32 frame_counter;
extern s32 water_tiles;
extern s32 water_tile_count;
extern u8 camera_transform_vidcomic[];
extern u8 camera_yaw_vidcomic[];
extern u8 coll_hit_mobys_vidcomic[];
extern u8 hero_joint_springs[];
extern Rec2C hero_attack_rows[];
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
extern s32 func_L01_00507268(void);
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
extern void hero_body_twist(void);
extern void hero_body_twist_clank(void);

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


/* The vidcomic levels' copy of hero_update_state (`hero_update_state`): one frame of the hero's
   movement, switched on his state (hero +0x25C4), setting his turn, speed, velocity, animation
   and effects, with extra states 0x9A-0xAE for these levels. At the end it clears the timers at
   +0x1C0 and +0x1C4 if the value at +0x25C8 or his animation sequence changed. */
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
    void* anim_moby;
    void* ratchet_moby;

    start_substate = ((Hero *)hero)->i[0x25C8/4];
    ratchet_moby = ((Hero *)hero)->ptr[0x25C0/4];
    start_sequence = (s32) (*(u8 *)((u8 *)(ratchet_moby) + 0x43));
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
        hero_stick_move_vidcomic(1.0f, 0);
        state = ((Hero *)hero)->u[0x25C4/4];
        if ((state == 1) || (state == 0x1D)) {
            if (((Hero *)hero)->b[0x25E5] != 0) {
                (*(u128_t*)scratch_a) = 0;
                scratch_a[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)hero) + 0x190), (s32)((u128_t*)scratch_a), (s32)&camera_yaw_vidcomic[0x368]);
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)camera_yaw_vidcomic)->f[0];
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)hero)->b[0x25EC] != 0) && (((Hero *)hero)->i[0x1B8/4] == 100)) {
                    if (((Hero *)usage_records)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0xD8/2]++;
                    }
                    min_value = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (((Hero *)usage_records)->u[0xDC/4] < min_value) {
                        ((Hero *)usage_records)->u[0xDC/4] = min_value;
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
                    turn_anim_rate = fabs_asm(((Hero *)hero)->f[0x1A4/4]) * 5.0f / 6.0f / 0.06632252f;
                    ((Hero *)hero)->f[0xC00/4] = turn_anim_rate;
                    if (turn_anim_rate < 0.55f) {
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
            state_now = ((Hero *)hero)->u[0x25C4/4];
            ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            if (state_now == 3) {
                decel_factor = ((Hero *)hero)->f[0x17C/4] + 1.0f;
                if (decel_factor > 1.0f) {
                    decel_factor = 1.0f;
                }
                anim_moby = ((Hero *)hero)->ptr[0x25C0/4];
                decel = decel_factor * 0.0108f;
                ((Hero *)hero)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(anim_moby) + 0x42)) == (*(u8 *)((u8 *)(anim_moby) + 0x43))) {
                    stop_frames = ((Hero *)hero)->f[0x174/4] / decel;
                    if ((stop_frames > 4.0f) && ((f32) (*(u8 *)((u8 *)(anim_moby) + 0x41)) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (((Hero *)hero)->f[0xC00/4] > 1.1f) {
                            ((Hero *)hero)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)hero)->f[0xC00/4] = 1.0f;
                    }
                }
            } else if (state_now == 4) {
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
                hero_wall_slide_vidcomic(0);
                if (((Hero *)hero)->h[0x36E/2] == 0) {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0x130, 0.010000001f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
    /* States 0x81 and 0x50: fade in an extra moby of class 0x52A that follows the hero's model,
       while he floats at the surface. */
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
        void *attachment;
        s32 i;
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (((Hero *)hero)->i[0x1B8/4] >= 0x3B) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 swim_sound_slot = ((Hero *)hero)->i[0x27A0/4];
            if (swim_sound_slot != -1) {
                u8 *voice = (u8 *)sound_slots_base + (swim_sound_slot << 7);
                if (*(void **)(voice + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) {
                    if (*(u8 *)(voice + 0xD0) != 0) {
                        sound_stop(swim_sound_slot);
                    }
                }
            }
            }
            ((Hero *)hero)->i[0x27A0/4] = -1;
        }
        if (((Hero *)hero)->h[0x9CA/2] != 0) {
            s32 effect_count;
            timer_tick_short((s32) (((void*)hero) + 0x9CA));
            effect_count = (s32) ((u16) ((Hero *)hero)->h[0x9CA/2] << 0x10) >> 0x12;
            hero_spawn_motion_particles((effect_count >= 9) ? 8 : effect_count, 0, 0);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x32) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            f32 swim_frame = ((Hero *)hero)->f[0xC18/4];
            if (swim_frame > 0.0f) {
                if (swim_frame < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x33) {
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                s32 surface_frames = ((Hero *)hero)->i[0x1B8/4];
                if (surface_frames < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - surface_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate = ((Hero *)hero)->i[0x25C8/4];
        if (substate == 1) {
            s32 kick_frames;
            if (((Hero *)hero)->i[0x1B8/4] == substate) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)hero)->h[0x9CA/2] = 0x3A;
            }
            kick_frames = ((Hero *)hero)->i[0x9A0/4] + 1;
            ((Hero *)hero)->i[0x9A0/4] = kick_frames;
            if (kick_frames >= 0x22) {
                ((Hero *)hero)->i[0x25C8/4] = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        target_pitch = 0.0f;
        pitch_rate_cap = 0.013962635f;
        if (hero_pad->f[0x128/4] < hero_pad->f[0x12C/4]) {
            button_pressure = hero_pad->f[0x12C/4];
        } else {
            button_pressure = hero_pad->f[0x128/4];
        }
        pitch_rate_cap += button_pressure * 0.010471976f;
        if (((hero_pad->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)hero)->i[0x25C8/4] == 1)) {
            target_pitch = hero_pad->f[0x12C/4] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (hero_pad->i[0x1DC/4] != 0x79) {
                s32 hold_frames_b = ((Hero *)hero)->uh[0x9C2/2] + 1;
                ((Hero *)hero)->uh[0x9C0/2] = 0;
                target_pitch = (f32) (s16) hold_frames_b * 0.5f / 17.0f + 0.5f;
                ((Hero *)hero)->uh[0x9C2/2] = hold_frames_b;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            if ((((Hero *)hero)->i[0x25C8/4] == 1) && (target_pitch < 0.35f)) {
                target_pitch = 0.35f;
            }
            target_pitch = target_pitch * 1.3613569f;
        } else if (hero_pad->i[0x1A0/4] & 0x40) {
            target_pitch = hero_pad->f[0x128/4] * 1.5f;
            if (target_pitch > 1.0f) {
                target_pitch = 1.0f;
            }
            if (target_pitch < 0.2f) {
                target_pitch = 0.2f;
            }
            if (hero_pad->i[0x1DC/4] != 0x79) {
                s32 hold_frames_a = ((Hero *)hero)->uh[0x9C0/2] + 1;
                ((Hero *)hero)->uh[0x9C2/2] = 0;
                ((Hero *)hero)->uh[0x9C0/2] = hold_frames_a;
                target_pitch = (f32) (s16) hold_frames_a * 0.5f / 17.0f + 0.5f;
                if (target_pitch > 1.0f) {
                    target_pitch = 1.0f;
                }
            }
            target_pitch = target_pitch * -1.3613569f;
        } else {
            ((Hero *)hero)->uh[0x9C0/2] = 0;
            ((Hero *)hero)->uh[0x9C2/2] = 0;
        }
        }
        if (hero_pad->i[0x1A0/4] & 0x40) {
            ((Hero *)hero)->uh[0x9CE/2]++;
            if (hero_pad->f[0x128/4] > 0.75f) {
                s32 full_press_frames = ((Hero *)hero)->uh[0x9CC/2] + 1;
                ((Hero *)hero)->uh[0x9CC/2] = full_press_frames;
                if ((s16) full_press_frames >= 0x4C) {
                    if (((Hero *)usage_records)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0x84/2]++;
                    }
                }
                min_value = ((s32)play_time_ticks * 5 + 2) / 6;
                if (((Hero *)usage_records)->u[0x88/4] < min_value) {
                    ((Hero *)usage_records)->u[0x88/4] = min_value;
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
            if ((frame_counter - ((Hero *)hero)->i[0x9D4/4]) < 0x3A) {
                ((Hero *)hero)->i[0x9D0/4]++;
            }
            ((Hero *)hero)->i[0x9D4/4] = frame_counter;
        }
        if (((Hero *)hero)->h[0x9CE/2] >= 0x3B) {
            ((Hero *)hero)->i[0x9D0/4] = 0;
        }
        if (hero_pad->i[0x1A0/4] & 0x80) {
            ((Hero *)hero)->i[0x9D0/4] = 0;
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x33) {
            target_pitch = 0.0f;
        }
        old_pitch = ((Hero *)hero)->f[0x94/4];
        angle_spring((s32) (hero + 0x94), target_pitch, (s32) (hero + 0x9A8), 0.0216f, 0.28800002f, pitch_rate_cap, 0);
        pitch_change = angle_sub(((Hero *)hero)->f[0x94/4], old_pitch);
        hero_stick_move_vidcomic(1.0f, 0);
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
            Hero *hero_data = (Hero *)hero;
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)scratch_a);
            (*(u128_t*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                min_frames = 3;
                max_frames = 9;
            } else {
                min_frames = 0x21;
                max_frames = 0x4B;
            }
            hero_data->i[0x9B0/4] = rand_int(min_frames, max_frames);
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (timer_tick_short((s32) (hero + 0x9B8)) != 0) {
                attachment = ((Hero *)hero)->ptr[0x12F0/4];
                if (attachment != 0) {
                    if (*(s16 *)((u8 *)attachment + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) attachment, i % 2, (s32)scratch_a);
                            (*(u128_t*)scratch_c) = 0;
                            scratch_c[0] = -0.15f;
                            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
                            scratch_a[0] += rand_range(0.0f, 0.03f);
                            scratch_a[1] += rand_range(0.0f, 0.03f);
                            scratch_a[2] += rand_range(0.0f, 0.03f);
                            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
                            vec_add_dir_from_angles((s32)scratch_b, (s32)scratch_b, -0.015000001f, ((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x94/4]);
                            ((Hero *)hero)->h[0x9B8/2] = (0.14000002f - ((Hero *)hero)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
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
        dir_pitch = angle_add(-((Hero *)hero)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)hero)->u[0x25C4/4];
        if (swim_state == 0x34) {
            dir_from_angles((s32)hero + 0xF0, ((Hero *)hero)->f[0x1B4/4], ((Hero *)hero)->f[0x98/4], dir_pitch);
        } else if (swim_state == 0x32) {
            swim_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)hero_swim_stroke_curve, 0x1E) * 5.0f;
            if ((((Hero *)hero)->i[0x25D0/4] == 0x34) && (((Hero *)hero)->i[0x1B8/4] < 0xC) && (swim_speed < 0.09f)) {
                swim_speed = 0.09f;
            }
            dir_from_angles((s32)(hero + 0xF0), swim_speed, ((Hero *)hero)->f[0x98/4], dir_pitch);
        } else if (swim_state == 0x33) {
            velocity_length = vec_length((s32) (hero + 0x160));
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                approach_float((s32) &velocity_length, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &velocity_length, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), velocity_length);
            *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        }
        hero_wall_slide_vidcomic(0);
        target_roll = ((Hero *)hero)->f[0x9AC/4] * fast_cos(dir_pitch) * -7.0f;
        angle_spring((s32) (hero + 0x90), target_roll, (s32) (hero + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 spring_pitch = pitch_change * 47.0f;
        f32 spring_yaw;
        f32 spring_roll;
        ((Hero *)hero_joint_springs)->f[0x114/4] = spring_pitch;
        ((Hero *)hero_joint_springs)->f[0x118/4] = target_roll * 1.5f;
        ((Hero *)hero_joint_springs)->f[0x110/4] = target_roll * 1.4f;
        if (spring_pitch > 0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = 0.87266463f;
        } else if (spring_pitch < -0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = -0.87266463f;
        }
        spring_yaw = pitch_change * 40.0f;
        spring_roll = target_roll * 1.1f;
        ((Hero *)hero_joint_springs)->f[0x364/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x368/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x324/4] = spring_yaw;
        ((Hero *)hero_joint_springs)->f[0x328/4] = spring_roll;
        ((Hero *)hero_joint_springs)->f[0x414/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x418/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x3D4/4] = spring_yaw;
        ((Hero *)hero_joint_springs)->f[0x3D8/4] = spring_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 surface_effect_count;
        surface_effect_count = 0xA - (((Hero *)hero)->i[0x1B8/4] / 3);
        hero_spawn_motion_particles((surface_effect_count >= 9) ? 8 : surface_effect_count, 0, 0);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_slide_vidcomic(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_slide_vidcomic(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 drift_speed;
        s32 bubble_frames;
        drift_speed = vec_length((s32)(hero + 0x160));
        approach_float((s32)&drift_speed, 0.0f, 0.0016000001f);
        vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), drift_speed);
        *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        if (timer_tick((s32)(hero + 0x9B0)) == 2) {
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)scratch_a);
            (*(u128_t*)scratch_c) = 0;
            scratch_c[0] = 0.4f;
            vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)scratch_a, (V4 *)scratch_a, (V4 *)scratch_c);
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)scratch_c, (s32)scratch_c, 0.030000001f);
            vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)scratch_c);
            scratch_b[2] += 0.040000003f;
            particle_spawn_bubble((s32)scratch_a, (s32)scratch_b, 25200.0f, -1.0f, 0x88A0A0A0);
            bubble_frames = ((Hero *)hero)->i[0x1B8/4];
            if (bubble_frames < 0x21) {
                ((Hero *)hero)->i[0x9B0/4] = rand_int(2, 4) + (((Hero *)hero)->i[0x1B8/4] / 5);
            } else if (bubble_frames >= 0x3B) {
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
        s32 slide_effect_count;
        f32 slide_speed;
        f32 slide_frame;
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
            slide_effect_count = ((Hero *)hero)->h[0x9CA/2] >> 3;
            hero_spawn_motion_particles((slide_effect_count >= 7) ? 6 : slide_effect_count, 0, 0);
        }
        ((Hero *)hero)->f[0xC00/4] = 0.6f;
        hero_stick_move_vidcomic(0.060000002f, 0);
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
            slide_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)hero_swim_stroke_curve, 0x1E) * 5.5f;
            ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0x98/4]) * slide_speed;
            {
            f32 slide_velocity_y = fast_sin(((Hero *)hero)->f[0x98/4]) * slide_speed;
            ((Hero *)hero)->f[0xF8/4] = 0.0f;
            ((Hero *)hero)->f[0xF4/4] = slide_velocity_y;
            }
        } else {
            ((Hero *)hero)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(hero + 0xF0));
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x35) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            slide_frame = ((Hero *)hero)->f[0xC18/4];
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
        if (((Hero *)hero)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.040000003f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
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
            hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f);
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
    /* States 0x24 and 0x25 move him relative to the moby at hero +0xA24, probably a swingshot
       target. */
    case 0x24:
        {
        f32 target_distance;
        f32 target_yaw;
        f32 hit_time;
        f32 hit_time2;
        s32 pull_stage;
        *(u128_t *)scratch_a = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10);
        target_distance = vec_distance((s32)(hero + 0x80), (s32)scratch_a);
        ((Hero *)hero)->f[0xA30/4] = target_distance;
        ((Hero *)hero)->f[0xA2C/4] = 50.0f;
        if (((Hero *)hero)->f[0xA20/4] > 0.0f) {
            ((Hero *)hero)->f[0xA2C/4] = target_distance / ((Hero *)hero)->f[0x170/4];
        }
        pull_stage = ((Hero *)hero)->i[0x25C8/4];
        if (pull_stage == 0) {
            approach_float((s32)(hero + 0xA20), 0.54f, 0.032f);
            target_yaw = fast_atan2(*(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)ratchet_moby + 0x10), *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)ratchet_moby + 0x14));
            if (((Hero *)hero)->i[0x3C0/4] != 0) {
                if (angle_between(((Hero *)hero)->f[0x98/4], target_yaw) > 1.5707964f) {
                    target_yaw = angle_add(target_yaw, 3.1415927f);
                }
            }
            ((Hero *)hero)->f[0x1A0/4] = target_yaw;
            hero_turn_towards(0, 0.0432f, 0.21600002f, 0.14660767f);
        } else if (pull_stage == 1) {
            approach_float((s32)(hero + 0xA20), 0.0f, 0.016800001f);
        }
        if ((quadratic_solve(&hit_time, &hit_time2, -0.008400001f, ((Hero *)hero)->f[0xA20/4], -(((Hero *)hero)->f[0xA30/4] - 1.9f)) > 0) && (hit_time > 0.0f)) {
            ((Hero *)hero)->f[0xA2C/4] = hit_time;
            ((Hero *)hero)->i[0x25C8/4] = 1;
        }
        ((Hero *)hero)->h[0x226/2] = 3;
        if (((Hero *)hero)->f[0xA2C/4] < 17.0f) {
            ((Hero *)hero)->i[0xA34/4] = 1;
        }
        if (((Hero *)hero)->i[0xA34/4] != 0) {
            StepAngleTowardTarget((s32)(hero + 0x94), 0, 0.0f, 0.07679449f);
        } else {
            f32 pull_pitch = angle_add(-fast_atan2(vec_distance_xy((s32)(hero + 0x80), (s32)scratch_a), scratch_a[2] - ((Hero *)hero)->f[0x88/4]), 1.5707964f);
            StepAngleTowardTarget((s32)(hero + 0x94), 0, pull_pitch, 0.12915437f);
        }
        scratch_c[0] = fast_cos(angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f)) * -0.57f;
        scratch_c[1] = fast_sin(angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f)) * -0.57f;
        *(s32 *)&scratch_c[2] = 0;
        vec_add_ba((V4 *)scratch_c, (V4 *)scratch_c, (V4 *)(hero + 0x80));
        vec_sub_ab((V4 *)scratch_b, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10), (V4 *)scratch_c);
        vec_set_length((s32)(hero + 0xF0), (s32)scratch_b, ((Hero *)hero)->f[0xA20/4]);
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
        *(u128_t *)scratch_a = *(u128_t *)((u8 *)((Hero *)hero)->ptr[0xA24/4] + 0x10);
        ((Hero *)hero)->f[0xA30/4] = vec_distance((s32)(hero + 0x80), (s32)scratch_a);
        vec_add_ba((V4 *)scratch_b, (V4 *)(hero + 0x80), (V4 *)(hero + 0xF0));
        vec_sub_ba((V4 *)scratch_d, (V4 *)scratch_b, (V4 *)scratch_a);
        vec_set_length((s32)scratch_d, (s32)scratch_d, ((Hero *)hero)->f[0xA3C/4]);
        vec_add_ba((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)scratch_d);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)scratch_c, (V4 *)(hero + 0x80));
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
        void *anchor_moby;
        void *anchor_pvars;
        f32 min_speed;
        f32 side_yaw;
        f32 inverse_matrix[16] __attribute__((aligned(16)));
        f32 rope_offset[4] __attribute__((aligned(16)));
        f32 hand_pos[4] __attribute__((aligned(16)));
        if ((((Hero *)hero)->i[0xC08/4] & 2) && ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 10.0f);
            ((Hero *)hero)->f[0xC00/4] = 0.3f;
        }
        anchor_moby = ((Hero *)hero)->ptr[0xA54/4];
        old_z_velocity = ((Hero *)hero)->f[0xF8/4];
        if (anchor_moby != 0) {
            if ((*(void **)((u8 *)anchor_moby + 0x68) != 0) && (*(s32 *)((u8 *)*(void **)((u8 *)anchor_moby + 0x68) + 0x34) != 0)) {
                swing_angle = *(f32 *)((u8 *)anchor_moby + 0xF8);
                if (angle_between(swing_angle, ((Hero *)hero)->f[0x98/4]) > 90.0f) {
                    swing_angle = angle_add(swing_angle, 3.1415927f);
                }
                angle_spring((s32)(hero + 0xA6C), swing_angle, (s32)(hero + 0xA78), 0.028800001f, 0.43200004f, 0.0f, 0);
            }
        }
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xA6C/4];
        hero_turn_towards(0, 0.028800001f, 0.43200004f, 0.09424779f);
        vec_sub_ba((V4 *)scratch_a, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10), (V4 *)(hero + 0x80));
        vec_set_length((s32)scratch_a, (s32)scratch_a, 1.0f);
        if (scratch_a[2] < 0.23f) {
            scratch_a[2] = 0.23f;
        }
        qzero((V4 *)scratch_c);
        scratch_c[2] = ((Hero *)hero)->f[0x98/4];
        matrix_from_angles((s32)scratch_block, (s32)scratch_c);
        matrix_transpose_rotation((s32)inverse_matrix, (s32)scratch_block);
        vec4_transform((s32)scratch_a, (s32)scratch_a, (s32)inverse_matrix);
        scratch_b[0] = -fast_atan2(sqrt_asm(scratch_a[0] * scratch_a[0] + scratch_a[2] * scratch_a[2]), scratch_a[1]);
        scratch_b[1] = fast_atan2(scratch_a[2], scratch_a[0]);
        angle_spring((s32)(hero + 0x94), scratch_b[1], (s32)(hero + 0xA4), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        angle_spring((s32)(hero + 0x90), scratch_b[0], (s32)(hero + 0xA0), 0.057600003f, 0.28800002f, 0.19198623f, 0);
        below_anchor = ((Hero *)hero)->f[0x88/4] < *(f32 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x18);
        if (((Hero *)hero)->h[0xA5C/2] != 0) {
            if ((below_anchor != 0) && (((Hero *)hero)->i[0x1B8/4] >= 0x22) && (((Hero *)hero)->f[0x2838/4] > 0.25f)) {
                hero_stick_move_vidcomic(1.0f, 0);
                push_speed = ((Hero *)hero)->f[0x2838/4] * 0.0042000003f;
                if (push_speed > 0.10000001f) {
                    push_speed = 0.10000001f;
                }
                scratch_d[0] = fast_cos(((Hero *)hero)->f[0x1A0/4]) * push_speed;
                scratch_d[1] = fast_sin(((Hero *)hero)->f[0x1A0/4]) * push_speed;
                *(s32 *)&scratch_d[2] = 0;
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)scratch_d);
            }
            if (((Hero *)hero)->h[0xA5C/2] != 0) {
                if ((vec_distance_xy((s32)(hero + 0x80), (s32)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10)) < (((Hero *)hero)->f[0xA60/4] * 1.57f)) || (((Hero *)hero)->f[0x33C/4] > 1.5f)) {
                    hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0x110), 0.016f);
                    if ((((Hero *)hero)->h[0xA7E/2] != 0) && (hero_up_component((s32)(hero + 0xF0)) > 0.0f)) {
                        vec_sub_ab((V4 *)scratch_d, (V4 *)(hero + 0x80), (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10));
                        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0228f);
                    }
                }
                push_speed = vec_length((s32)hero_intended_velocity) * 0.0003f;
                vec_scale((s32)scratch_d, (s32)hero_intended_velocity, -1.0f);
                vec_set_length((s32)scratch_d, (s32)scratch_d, push_speed);
                vec_add_ab((V4 *)hero_intended_velocity, (V4 *)hero_intended_velocity, (V4 *)scratch_d);
            }
        }
        if (((Hero *)hero)->ptr[0xA54/4] != 0) {
            anchor_pvars = *(void **)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x68);
            if (anchor_pvars != 0) {
                swing_velocity_length = vec_length((s32)(hero + 0xF0));
                if (((Hero *)anchor_pvars)->f[0xC/4] < swing_velocity_length) {
                    approach_float((s32)&swing_velocity_length, ((Hero *)anchor_pvars)->f[0xC/4], 0.006f);
                    vec_set_length((s32)(hero + 0xF0), (s32)(hero + 0xF0), swing_velocity_length);
                }
            }
        }
        side_yaw = angle_add(((Hero *)hero)->f[0x98/4], -1.5707964f);
        hand_pos[0] = fast_cos(side_yaw) * 0.15f;
        hand_pos[1] = fast_sin(side_yaw) * 0.15f;
        *(s32 *)&hand_pos[2] = 0;
        vec_add_ba((V4 *)hand_pos, (V4 *)hand_pos, (V4 *)(hero + 0x80));
        vec_add_ba((V4 *)scratch_d, (V4 *)hand_pos, (V4 *)(hero + 0xF0));
        vec_sub_ba((V4 *)rope_offset, (V4 *)scratch_d, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10));
        vec_set_length((s32)rope_offset, (s32)rope_offset, ((Hero *)hero)->f[0xA64/4]);
        vec_add_ba((V4 *)scratch_d, (V4 *)((u8 *)((Hero *)hero)->ptr[0xA54/4] + 0x10), (V4 *)rope_offset);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)scratch_d, (V4 *)hand_pos);
        old_rope_length = ((Hero *)hero)->f[0xA64/4];
        game_spring((s32)(hero + 0xA64), (s32)(hero + 0xA68), ((Hero *)hero)->f[0xA60/4], ((Hero *)hero)->f[0xA84/4], ((Hero *)hero)->f[0xA88/4], ((Hero *)hero)->f[0xA8C/4]);
        old_rope_length = ((Hero *)hero)->f[0xA64/4] - old_rope_length;
        if (((Hero *)hero)->f[0xA64/4] < vec_length((s32)rope_offset)) {
            vec_set_length((s32)rope_offset, (s32)rope_offset, old_rope_length);
            vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)rope_offset);
        }
        if ((((Hero *)hero)->h[0xA7E/2] != 0) && (below_anchor != 0)) {
            min_speed = 0.28000003f;
            swing_speed_xy = vec_length_xy((s32)(hero + 0xF0));
            if (swing_speed_xy < min_speed) {
                game_spring((s32)&swing_speed_xy, (s32)(hero + 0xA74), min_speed, 0.06768f, 0.43200004f, 0.0f);
                scratch_d[0] = fast_cos(((Hero *)hero)->f[0xA6C/4]) * ((Hero *)hero)->f[0xA74/4];
                scratch_d[1] = fast_sin(((Hero *)hero)->f[0xA6C/4]) * ((Hero *)hero)->f[0xA74/4];
                scratch_d[2] = 0.0f;
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)scratch_d);
            }
        }
        if ((((Hero *)hero)->h[0xA5C/2] != 0) && (((Hero *)hero)->h[0x36E/2] != 0) && (((old_z_velocity < 0.0f) && (((Hero *)hero)->f[0xF8/4] > 0.0f)) || (((Hero *)hero)->h[0xA7C/2] != 0))) {
            ((Hero *)hero)->h[0xA7E/2] = 0;
            swing_angle = sqrt_asm(((Hero *)hero)->f[0xA60/4] / ((Hero *)hero)->f[0xA70/4]) * 3.1415927f;
            swing_dir = ((Hero *)hero)->h[0xA7C/2];
            if (swing_dir != 0) {
                forward_swing = swing_dir == 1;
            } else {
                *(u128_t *)scratch_d = ((Hero *)hero)->q[0x110/16];
                forward_swing = hero_forward_dot((s32)scratch_d) > 0.0f;
            }
            if (forward_swing != 0) {
                if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) != 0x30) {
                    hero_anim_set(0x30, 6, 14.0f);
                    ((Hero *)hero)->h[0xA7C/2] = 1;
                } else if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) {
                    hero_anim_rate_to_frame(42.0f, swing_angle, 0.5f, -1.0f);
                    ((Hero *)hero)->h[0xA7C/2] = 0;
                }
            } else if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) != 0x30) {
                hero_anim_set(0x30, 0x15, 7.0f);
                ((Hero *)hero)->h[0xA7C/2] = 2;
            } else if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) {
                hero_anim_rate_to_frame(12.0f, swing_angle, 0.5f, -1.0f);
                ((Hero *)hero)->h[0xA7C/2] = 0;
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
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_rows[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero)->b[0x1474] != 0) {
            if (((Hero *)hero)->i[0xBC4/4] != 0) {
                f32 flat_target_distance = vec_distance_xy((s32)(hero + 0x80), ((Hero *)hero)->i[0xBC4/4] + 0x10);
                force_advance = 0;
                if ((((Hero *)hero)->b[0x1478] != 0) || (((Hero *)hero)->b[0x147D] != 0) || (((Hero *)hero)->b[0x1477] != 0)) {
                    force_advance = 1;
                }
                if (((flat_target_distance > 2.0f) && (flat_target_distance < 5.0f)) || (force_advance != 0)) {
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
            keep_advancing = 0;
            if ((((Hero *)hero)->b[0x1478] != 0) || (((Hero *)hero)->b[0x1477] != 0) || (((Hero *)hero)->b[0x147D] != 0) || (((Hero *)hero)->f[0x33C/4] > 4.0f)) {
                keep_advancing = 1;
            }
            if (((Hero *)hero)->i[0xBC4/4] != 0) {
                vec_sub_ab((V4 *)scratch_a, (V4 *)(((Hero *)hero)->i[0xBC4/4] + 0x10), (V4 *)(hero + 0x80));
                attack_distance = hero_frame_length_xy((s32)scratch_a);
                if (((attack_distance > 2.0f) && (attack_distance < 5.0f)) || (keep_advancing != 0)) {
                    ((Hero *)hero)->f[0x1B0/4] = 0.09f;
                }
                hero_approach_speed(0.010000001f, 0.010000001f);
                vec_set_length((s32)scratch_b, (s32)hero, ((Hero *)hero)->f[0x1B4/4]);
                hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0f);
                vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)scratch_b);
            } else {
                if ((keep_advancing != 0) && (((Hero *)hero)->i[0x1B8/4] < 0x3A)) {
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
        rise_speed = 0.15400001f;
        if (((Hero *)hero)->f[0x33C/4] > 2.25f) {
            rise_speed = 0.07700001f;
        } else if (((Hero *)hero)->f[0x33C/4] > 1.8f) {
            rise_speed = 0.10780001f;
        }
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 23.5f) && (((Hero *)hero)->f[0x118/4] < 0.0f) && (((Hero *)hero)->h[0x36E/2] != 0)) {
            *(u128_t *)(scratch_a) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
            hero_raise_along_up((s32)scratch_a, (s32)scratch_a, -0.5f);
            vec_set_length((s32)scratch_block, (s32)hero, 2.0f);
            damage_info_fill((s32)scratch_b, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)scratch_block);
            scratch_b[3] = 5627.925f;
            (*(u8*)((u8*)scratch_c+9)) = 1;
            (*(u16*)((u8*)scratch_c+10)) = 0x47;
            (*(u8*)((u8*)scratch_c+8)) = 0;
            ball_damage((s32)scratch_a, 0x10, 0.4f, (s32)((Hero *)hero)->ptr[0x25C0/4], (s32)scratch_b);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            ((Hero *)hero)->h[0x1FA/2] = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                ((Hero *)camera_transform_vidcomic)->i[0x2C/4] = 0;
                ((Hero *)camera_transform_vidcomic)->i[0x48/4] = 0x19;
                ((Hero *)hero)->h[0x224/2] = 0x1D;
                ((Hero *)camera_transform_vidcomic)->f[0x40/4] = 0.1f;
            }
        }
        rise_frames = 0xC;
        jump_frames = ((Hero *)hero)->i[0x1B8/4];
        if (jump_frames < 7) {
            up_speed_now = hero_up_component((s32)(hero + 0xF0));
            rise_up_speed = up_speed_now;
            approach_float((s32)&rise_up_speed, rise_speed, 0.060000002f);
            hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), rise_up_speed);
        } else if (jump_frames > rise_frames) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.052f);
            if (hero_up_component((s32)(hero + 0xF0)) < 0.0f) {
                ((Hero *)hero)->f[0xBE0/4] = 1.0f;
            }
            fall_cap = -0.74000007f;
            if (level_custom_gravity != 0) {
                fall_cap = -1.4000001f;
            }
            if (hero_up_component((s32)(hero + 0xF0)) < fall_cap) {
                hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), fall_cap);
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
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_rows[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        go = (((Hero *)hero)->i[0x25D0/4] == 1) && (((Hero *)hero)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
                short_turn = 0;
                if (((Hero *)hero)->b[0x25F4] != 0) {
                    aim_yaw_error = hero_frame_yaw((s32)(hero + 0xBA0), 0);
                    turn_distance = hero_frame_yaw((s32)(hero + 0xBA0), 1);
                } else {
                    aim_yaw_error = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                    turn_distance = angle_sub_directed(1, ((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                }
                if (turn_distance < 4.363323f) {
                    short_turn = 1;
                }
                if (aim_yaw_error > 0.0f) {
                    ((Hero *)hero)->f[0xC00/4] = 1.0f / (turn_distance + 1.0f);
                }
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
                if (short_turn != 0) {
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
                f32 forward_push = 0.026f;
                ((Hero *)hero)->f[0xF0/4] += fast_cos(((Hero *)hero)->f[0x98/4]) * forward_push;
                ((Hero *)hero)->f[0xF4/4] += fast_sin(((Hero *)hero)->f[0x98/4]) * forward_push;
                ((Hero *)hero)->q[0x140/16] = ((Hero *)hero)->q[0xF0/16];
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0x15) {
            item_in_hand = ((Hero *)hero)->i[0x1228/4];
            if ((item_in_hand == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((item_in_hand == 0x7F) && (((Hero *)hero)->i[0x1228/4] == item_in_hand) && (ammo_get(-1) == 0)) {
                hero_change_state_vidcomic(0, 1);
            } else {
                wrench_throw();
            }
            }
        }
        if (((Hero *)hero)->b[0x1474] != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 back_yaw = angle_add(((Hero *)hero)->f[0x98/4], 3.1415927f);
                f32 back_speed = 0.050000004f;
                if (hero_pad->i[0x1A0/4] & pad_button_for(8, 0)) {
                    back_speed = 0.060000002f;
                }
                ((Hero *)hero)->f[0xF0/4] += fast_cos(back_yaw) * back_speed;
                ((Hero *)hero)->f[0xF4/4] += fast_sin(back_yaw) * back_speed;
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
        Rec2C *attack_info;
        s32 melee_target;
        f32 melee_distance;
        f32 lunge_range;
        f32 reach;
        f32 max_lunge_ratio;
        f32 lunge_ratio;
        f32 melee_yaw_error;
        f32 reach_gap;
        s32 do_aim;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_rows[((Hero *)hero)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        if (((Hero *)hero)->b[0x1474] != 0) {
            hero_ground_move();
            break;
        }
        melee_target = ((Hero *)hero)->i[0xBC4/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        attack_info = &hero_attack_rows[((Hero *)hero)->h[0xBDC/2]];
        if ((melee_target != 0) && (((Hero *)hero)->i[0x1B8/4] < 3)) {
            melee_distance = vec_distance_xy(melee_target + 0x10, (s32)hero + 0x80);
            if (level_custom_gravity != 0) {
                melee_distance = vec_distance(((Hero *)hero)->i[0xBC4/4] + 0x10, (s32)hero + 0x80);
            }
            melee_distance = melee_distance - 0.5f;
            if (melee_distance < 0.0f) {
                melee_distance = 0.0f;
            }
            if (attack_info->w[1] == 0) {
                reach = 0.75f;
                lunge_range = 0.8f;
                max_lunge_ratio = 4.0f;
            } else if (attack_info->w[1] == 1) {
                reach = 0.6f;
                lunge_range = 1.7f;
                max_lunge_ratio = 4.0f;
            } else {
                reach = 1.3f;
                lunge_range = 1.7f;
                max_lunge_ratio = 1.9f;
            }
            if (((Hero *)hero)->i[0x234/4] != 0) {
                lunge_range *= 3.0f;
            }
            reach_gap = melee_distance - reach;
            if (fabs_asm(reach_gap) < lunge_range + 3.0f) {
                lunge_ratio = reach_gap / 0.9f;
                if (lunge_ratio > max_lunge_ratio) {
                    lunge_ratio = max_lunge_ratio;
                }
                if (((Hero *)hero)->i[0x234/4] != 0) {
                    lunge_ratio *= 2.5f;
                }
                if (lunge_ratio > 1.0f) {
                    ((Hero *)hero)->f[0xBD4/4] = lunge_ratio;
                }
            }
        }
        switch (attack_info->w[1]) {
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
                melee_yaw_error = hero_frame_yaw((s32)hero + 0xBA0, 0);
            } else {
                melee_yaw_error = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
            }
            lunge_ratio = fabs_asm(melee_yaw_error);
            if ((attack_info->w[1] == 1) && (melee_yaw_error > 0.0f)) {
                ((Hero *)hero)->f[0xC00/4] = 1.0f / (lunge_ratio + 1.0f);
            }
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            do_aim = 1;
            if ((attack_info->w[1] == 1) && (((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 7.0f)) {
                do_aim = 0;
            }
            if (do_aim != 0) {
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
            stick_angle = pad_stick_angle_back(1, 0);
            if (angle_between(stick_angle, pad_stick_angle_back(7, 0)) > 1.9198622f) {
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
            (*(u128_t*)scratch_a) = ((Hero *)hero)->q[0x9E0/16];
            total_speed = ((Hero *)hero)->f[0x1B0/4] + hero_forward_dot((s32)scratch_a);
            ((Hero *)hero)->f[0x1B0/4] = total_speed;
            if (total_speed < 0.014f) {
                ((Hero *)hero)->f[0x1B0/4] = 0.014f;
            }
            qzero((V4 *)(hero + 0x9E0));
        }
        accel_scale = 1.0f;
        if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            ((Hero *)hero)->f[0x1438/4] = ((Hero *)hero)->f[0x98/4];
            *(u128_t *)(&((Hero *)hero)->q[0x1420/16]) = *(u128_t *)(&((Hero *)hero)->q[0x0/16]);
            if ((((Hero *)hero)->i[0x25C8/4] == 1) && (((Hero *)hero)->b[0x3EF] == 0) && (((Hero *)hero)->b[0x25EB] == 0)) {
                hero_turn_towards(0, 0.053280003f, 0.1872f, 0.2443461f);
            } else {
                turn_left_abs = fabs_asm(((Hero *)hero)->f[0x1A8/4]);
                if (((((Hero *)hero)->f[0x2838/4] < 0.9f) || ((((Hero *)hero)->b[0x25EB] != 0) && (((Hero *)hero)->b[0x3EF] == 0))) && (turn_left_abs > 0.7853982f)) {
                    accel_scale = 0.0f;
                }
                hero_walk_turn();
            }
        }
        hero_body_twist();
        hero_back_clank_sway();
        if (((Hero *)hero)->b[0x3EF] != 0) {
            speed_limit = 0.12340001f - fabs_asm(((Hero *)hero)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_limit < 0.0f) {
                speed_limit = 0.0f;
            }
            if (speed_limit < ((Hero *)hero)->f[0x1B0/4]) {
                ((Hero *)hero)->f[0x1B0/4] = speed_limit;
            }
        }
        accel = accel_scale * 0.014800001f;
        decel_rate = 0.012f;
        if (((Hero *)hero)->b[0x3EF] != 0) {
            reverse_scale = 2.6179938f - ((Hero *)hero)->f[0x1A8/4];
            if (reverse_scale > 1.0f) {
                reverse_scale = 1.0f;
            }
            if (reverse_scale < 0.2f) {
                reverse_scale = 0.2f;
            }
            decel_rate = 0.0068000006f;
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * reverse_scale;
        }
        turn_amount = fabs_asm(((Hero *)hero)->f[0x1A8/4]);
        if ((((Hero *)hero)->f[0x2838/4] < 0.75f) && (turn_amount > 0.61086524f)) {
            sharp_turn_scale = 1.0f - turn_amount * 0.4f;
            if (sharp_turn_scale < 0.0f) {
                sharp_turn_scale = 0.0f;
            }
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * sharp_turn_scale;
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
        hero_wall_slide_vidcomic(0);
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
        s32 launch_frames;
        s32 ramp_frames;
        s32 hit_count;
        s32 hit_index;
        f32 clamped_tilt;
        hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.23000002f;
        hero_stick_ease((s32)scratch_a, (s32) (hero + 0x970), 0.24480002f);
        tilt = ((Hero *)hero)->f[0x2838/4] * 0.024434611f * scratch_a[0];
        if ((level_custom_gravity == 0) && (((Hero *)hero)->i[0x1B8/4] < 0x32)) {
            ((Hero *)hero)->f[0x1B0/4] = 0.6f;
        }
        launch_frames = ((Hero *)hero)->i[0x1B8/4];
        ramp_frames = 0x2A;
        if (launch_frames < ramp_frames) {
            tilt *= (f32)launch_frames / (f32)ramp_frames;
        }
        if ((launch_frames >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)hero)->i[0x984/4] = 1;
        }
        if (((Hero *)hero)->f[0x2838/4] > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(u128_t *)(scratch_b) = *(u128_t *)(&((Hero *)hero)->q[0x2F0/16]);
            hero_raise_along_up((s32)scratch_b, (s32)scratch_b, 0.17f);
            vec_spring((s32) (hero + 0x80), (s32)scratch_b, (s32) (hero + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (hero + 0x88), (s32) (hero + 0x980), ((Hero *)hero)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)scratch_b, (s32)(hero + 0x110), 3.0f);
        vec_add_ab((V4 *)scratch_b, (V4 *)scratch_b, (V4 *)(hero + 0xE0));
        hit_count = ball_damage((s32)scratch_b, 0, 0.57f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        if (hit_count != 0) {
            vec_scale((s32)scratch_c, (s32)(hero + 0x110), 7.0f);
            for (hit_index = 0; hit_index < hit_count; hit_index++) {
                if (moby_is_class_500_to_540(((s32 *)coll_hit_mobys_vidcomic)[hit_index]) != 0) {
                    damage_queue_add(((s32 *)coll_hit_mobys_vidcomic)[hit_index], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32) (hero + 0x80), (s32)scratch_c, 1.0f);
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
        ((Hero *)hero_joint_springs)->f[0x60/4] = -clamped_tilt;
        ((Hero *)hero_joint_springs)->f[0x278/4] = clamped_tilt * 0.5f;
        ((Hero *)hero_joint_springs)->f[0x1C8/4] = clamped_tilt * 0.5f;
        }
        break;
    case 0x2E:
        hero_ground_move();
        if (!((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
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
            if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x32) {
                lean_turn = ((Hero *)hero)->f[0x1A8/4];
                if (lean_turn > 1.4f) {
                    lean_turn = 1.4f;
                } else if (lean_turn < -1.4f) {
                    lean_turn = -1.4f;
                }
                ((Hero *)hero_joint_springs)->f[0x60/4] = lean_turn * -0.14f;
                ((Hero *)hero_joint_springs)->f[0x118/4] = lean_turn * 0.3f;
                ((Hero *)hero_joint_springs)->f[0x1C0/4] = lean_turn * -0.22f;
                ((Hero *)hero_joint_springs)->f[0x278/4] = lean_turn * 0.4f;
                ((Hero *)hero_joint_springs)->f[0x274/4] = fabs_asm(lean_turn) * -0.09f;
                ((Hero *)hero_joint_springs)->f[0x270/4] = fabs_asm(lean_turn) * 0.08f;
            } else if ((*(u8 *)((u8 *)ratchet_moby + 0x43)) == 0x54) {
                slope_yaw = angle_add(angle_sub(fast_atan2(((Hero *)hero)->f[0x110/4], ((Hero *)hero)->f[0x114/4]), ((Hero *)hero)->f[0x98/4]), 3.1415927f);
                slope_lean = ((Hero *)hero)->f[0x174/4] / 0.060000002f * 0.34906584f;
                if (slope_lean > 0.43633232f) {
                    slope_lean = 0.43633232f;
                }
                {
                f32 lean_side = fast_cos(slope_yaw) * slope_lean;
                f32 lean_forward = -fast_sin(slope_yaw) * slope_lean;
                ((Hero *)hero_joint_springs)->f[0x114/4] = lean_side;
                ((Hero *)hero_joint_springs)->f[0x110/4] = lean_forward;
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
    case 0x30:
        {
        f32 old_yaw;
        f32 yaw_change;
        f32 bank;
        f32 fall_speed;
        hero_loop_sound_start(2, (s32)((Hero *)hero)->ptr[0x25C0/4], 6);
        hero_spawn_motion_particles(4, 2, 0);
        scratch_a[0] = ((Hero *)hero)->f[0x80/4] + rand_range(-0.25f, 0.25f);
        scratch_a[1] = ((Hero *)hero)->f[0x84/4] + rand_range(-0.25f, 0.25f);
        scratch_a[2] = ((Hero *)hero)->f[0x88/4] + rand_range(-0.1f, 0.4f);
        vec_scale((s32)scratch_b, (s32)(hero + 0x110), 0.9f);
        scratch_b[0] += rand_range(-0.014f, 0.014f);
        scratch_b[1] += rand_range(-0.014f, 0.014f);
        scratch_b[2] += rand_range(0.020000001f, 0.040000003f);
        particle_spawn_fading_puff((s32)scratch_a, (s32)scratch_b, rand_range(37800.0f, 75600.0f));
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xB20/4];
        old_yaw = ((Hero *)hero)->f[0x98/4];
        hero_turn_towards(0, 0.04752f, 0.43200004f, 0.08377581f);
        yaw_change = angle_between(((Hero *)hero)->f[0x98/4], old_yaw);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.0028000001f);
        fall_speed = ((Hero *)hero)->f[0x118/4] - 0.020000001f;
        ((Hero *)hero)->f[0xF8/4] = fall_speed;
        if (fall_speed > -0.016f) {
            ((Hero *)hero)->f[0xF8/4] = -0.016f;
        }
        if (yaw_change > 0.02792527f) {
            yaw_change = 0.02792527f;
        }
        bank = yaw_change * 9.0f;
        angle_spring((s32)(hero + 0x90), bank * 0.5f, (s32)(hero + 0xB34), 0.007f, 0.17f, 0.024434611f, 0);
        angle_spring((s32)(hero + 0x94), -((Hero *)hero)->f[0xB24/4], (s32)(hero + 0xB38), 0.050400004f, 0.43200004f, 0.038397245f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        ((Hero *)hero_joint_springs)->f[0x118/4] = bank * 2.1f;
        ((Hero *)hero_joint_springs)->f[0x110/4] = bank * 3.5f;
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
        rail_state = ((Hero *)hero)->u[0x25C4/4];
        if (((u32)(rail_state - 0x28) >= 2U) && (rail_state != 0x3E)) {
            hero_loop_sound_start(0, (s32)((Hero *)hero)->ptr[0x25C0/4], 0);
        } else {
            rail_sound_slot = ((Hero *)hero)->i[0x278C/4];
            if (rail_sound_slot != -1) {
                u8 *voice = (u8 *)sound_slots_base + (rail_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    sound_stop(rail_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x278C/4] = -1;
        }
        rail_state = ((Hero *)hero)->u[0x25C4/4];
        if ((rail_state == 0x27) || (rail_state == 0x2A)) {
            f32 spark_yaw;
            f32 spark_speed;
            *(u128_t *)scratch_a = ((Hero *)hero)->q[0x80/16];
            spark_yaw = angle_add(((Hero *)hero)->f[0x5EC/4], rand_range_signed(0.0f, 0.5235988f));
            spark_speed = rand_range(0.080000006f, 0.14000002f);
            scratch_b[0] = fast_cos(spark_yaw) * spark_speed;
            scratch_b[1] = fast_sin(spark_yaw) * spark_speed;
            scratch_b[2] = 0.0f;
            scratch_b[2] = rand_range(0.060000002f, 0.10000001f);
            scratch_b[3] = -0.012f;
            particle_spawn_spark((s32)scratch_a, (s32)scratch_b, 0, -1.0f, 0.0f);
        }
        rail_item = ((Hero *)hero)->i[0x1228/4];
        item_flag = (((ItemDef *)weapon_table_vidcomic)[item_weapon_rows[rail_item]].x18 != 0);
        if (rail_item == 0xB) {
            item_flag = 0;
        }
        can_lean = 0;
        if (item_flag != 0) {
            can_lean = ((Hero *)hero)->b[0x25EB] != 0;
        }
        spline_nearest(((Hero *)hero)->i[0x5D0/4], (s32)(hero + 0x80), (s32)(hero + 0x570), (s32)(hero + 0x5D4), (s32)(hero + 0x5D8), 999.0f, ((Hero *)hero)->i[0x5F4/4], 2.0f, 2.5f);
        if (((Hero *)hero)->i[0x600/4] != 0) {
            spline_nearest(((Hero *)hero)->i[0x604/4], (s32)(hero + 0x80), (s32)(hero + 0x5B0), (s32)(hero + 0x608), (s32)(hero + 0x60C), 999.0f, ((Hero *)hero)->i[0x610/4], 2.0f, 2.5f);
        }
        leave_rail = 0;
        if (((Hero *)hero)->f[0x33C/4] > 1.0699999f) {
            rail_state = ((Hero *)hero)->u[0x25C4/4];
            if ((rail_state != 0x28) && (rail_state != 0x3E) && (((Hero *)hero)->i[0x600/4] == 0)) {
                leave_rail = ((Hero *)hero)->i[0x1BC/4] >= 0x1A;
            }
        }
        if (leave_rail != 0) {
            ((Hero *)hero)->i[0x668/4]++;
        } else {
            ((Hero *)hero)->i[0x668/4] = 0;
        }
        rail_end_frames = ((Hero *)hero)->i[0x5E0/4];
        if (((rail_end_frames != 0) && ((((Hero *)hero)->i[0x5E0/4] = rail_end_frames + 1) != 0)) || (leave_rail != 0)) {
            *(u128_t *)(hero + 0xF0) = *(u128_t *)(hero + 0x120);
            if ((u32)(((Hero *)hero)->u[0x25C4/4] - 0x28) < 2U) {
                hero_jump_vertical();
                break;
            }
            if (vec_length_xy((s32)(hero + 0xF0)) < 0.050000004f) {
                approach_float((s32)(hero + 0x1B4), 0.080000006f, 0.016f);
                ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0x5EC/4]) * ((Hero *)hero)->f[0x1B4/4];
                ((Hero *)hero)->f[0xF4/4] = fast_sin(((Hero *)hero)->f[0x5EC/4]) * ((Hero *)hero)->f[0x1B4/4];
            }
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0088f;
            break;
        }
        rail_direction = (f32)((Hero *)hero)->i[0x5E8/4];
        advance_distance = ((Hero *)hero)->f[0x5E4/4] * rail_direction;
        if (((Hero *)hero)->u[0x25C4/4] == 0x3E) {
            advance_distance = ((Hero *)hero)->f[0x63C/4] * rail_direction;
        }
        spline_advance(((Hero *)hero)->i[0x5D0/4], (s32)scratch_a, (s32)(hero + 0x5D4), (s32)(hero + 0x5D8), advance_distance, ((Hero *)hero)->i[0x5F4/4]);
        if (((Hero *)hero)->i[0x600/4] != 0) {
            spline_advance(((Hero *)hero)->i[0x604/4], (s32)scratch_b, (s32)(hero + 0x608), (s32)(hero + 0x60C), advance_distance, ((Hero *)hero)->i[0x610/4]);
        }
        if (((Hero *)hero)->i[0x1BC/4] >= 0x4C) {
            f32 probe_distance = ((Hero *)hero)->f[0x170/4] * 25.333334f;
            f32 bend;
            *(u128_t *)scratch_c = ((Hero *)hero)->q[0x80/16];
            spFC = ((Hero *)hero)->i[0x5D4/4];
            probe_t = ((Hero *)hero)->f[0x5D8/4];
            probe_result = spline_advance(((Hero *)hero)->i[0x5D0/4], (s32)scratch_c, (s32)&spFC, (s32)&probe_t, probe_distance, ((Hero *)hero)->i[0x5F4/4]);
            *(u128_t *)scratch_d = ((Hero *)hero)->q[0x80/16];
            spFC = ((Hero *)hero)->i[0x5D4/4];
            probe_t = ((Hero *)hero)->f[0x5D8/4];
            probe_result |= spline_advance(((Hero *)hero)->i[0x5D0/4], (s32)scratch_d, (s32)&spFC, (s32)&probe_t, probe_distance + 0.1f, ((Hero *)hero)->i[0x5F4/4]);
            if (((probe_result == 0) || (((Hero *)hero)->i[0x5F4/4] != 0)) && (((Hero *)hero)->u[0x25C4/4] == 0x27)) {
                bend = angle_sub(((Hero *)hero)->f[0x5EC/4], fast_atan2(scratch_d[0] - scratch_c[0], scratch_d[1] - scratch_c[1])) * 0.47f;
                if (bend > 0.7853982f) {
                    bend = 0.7853982f;
                }
                if (bend < -0.7853982f) {
                    bend = -0.7853982f;
                }
                hero_root_spring_set_gains(0.03f, 0.2f);
                if (((Hero *)hero)->i[0x5FC/4] != 0) {
                    ((Hero *)hero_joint_springs)->f[0x64/4] = -bend;
                } else {
                    ((Hero *)hero_joint_springs)->f[0x64/4] = bend;
                }
            }
        }
        rail_state = ((Hero *)hero)->u[0x25C4/4];
        if ((rail_state != 0x28) && (rail_state != 0x3E) && (rail_state != 0x29)) {
            ((Hero *)hero_joint_springs)->f[0x60/4] = fast_atan2(vec_length_xy((s32)(hero + 0x110)), ((Hero *)hero)->f[0x118/4]);
        }
        if (item_flag != 0) {
            rail_spring_damping = 0.43200004f;
            hero_neck_spring_set_gains(0.024480002f, rail_spring_damping);
            hero_waist_spring_set_gains(0.03888f, rail_spring_damping);
            hero_chest_spring_set_gains(0.03888f, rail_spring_damping);
            if (((Hero *)hero)->i[0x648/4] != 0) {
                f32 aim_angle;
                vec_sub_ab((V4 *)scratch_c, (V4 *)(((Hero *)hero)->i[0x648/4] + 0x10), (V4 *)(hero + 0x80));
                vec_rotate_by_matrix((s32)scratch_c, (s32)scratch_c, (s32)(hero + 0x40));
                aim_angle = fast_atan2(scratch_c[0], scratch_c[1]);
                if ((*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x42)) == 0x2C) {
                    aim_angle = angle_sub(aim_angle, 1.5707964f);
                    ((Hero *)hero_joint_springs)->f[0x278/4] = aim_angle * 0.3f;
                    ((Hero *)hero_joint_springs)->f[0x1C8/4] = aim_angle * 0.2f;
                } else {
                    aim_angle = angle_sub(aim_angle, -1.5707964f);
                    ((Hero *)hero_joint_springs)->f[0x278/4] = aim_angle * 0.3f;
                    ((Hero *)hero_joint_springs)->f[0x1C8/4] = aim_angle * 0.5f;
                }
            } else {
                f32 twist_factor;
                f32 base_angle;
                rail_sequence = *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43);
                if (rail_sequence == 0x2C) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    ((Hero *)hero_joint_springs)->f[0x278/4] = angle_add(-0.82030475f, ((Hero *)hero)->f[0x640/4]);
                    ((Hero *)hero_joint_springs)->f[0x118/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] / twist_factor);
                    ((Hero *)hero_joint_springs)->f[0x1C8/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] / twist_factor);
                } else if (rail_sequence == 0x43) {
                    twist_factor = 0.5f;
                    base_angle = -0.06981317f;
                    ((Hero *)hero_joint_springs)->f[0x278/4] = angle_add(0.13962634f, ((Hero *)hero)->f[0x640/4]);
                    ((Hero *)hero_joint_springs)->f[0x118/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] * twist_factor);
                    ((Hero *)hero_joint_springs)->f[0x1C8/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] * twist_factor);
                } else if (rail_sequence == 0x42) {
                    twist_factor = 1.7f;
                    base_angle = 0.7330383f;
                    ((Hero *)hero_joint_springs)->f[0x278/4] = angle_add(-0.82030475f, ((Hero *)hero)->f[0x640/4]);
                    ((Hero *)hero_joint_springs)->f[0x118/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] / twist_factor);
                    ((Hero *)hero_joint_springs)->f[0x1C8/4] = angle_add(base_angle, ((Hero *)hero)->f[0x640/4] / twist_factor);
                }
            }
        }
        next_point = step_index(((Hero *)hero)->i[0x5D0/4], ((Hero *)hero)->i[0x5D4/4], ((Hero *)hero)->i[0x5E8/4], ((Hero *)hero)->i[0x5F4/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)hero)->i[0x5D0/4] + next_point * 16 + 0x10), (V4 *)scratch_a);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (((Hero *)hero)->i[0x5D4/4] == next_point) {
                ((Hero *)hero)->i[0x5E0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero)->f[0x5EC/4] = fast_atan2(scratch_c[0], scratch_c[1]);
            ((Hero *)hero)->f[0x5F0/4] = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        ((Hero *)hero)->f[0x1A0/4] = angle_add(((Hero *)hero)->f[0x5EC/4], ((Hero *)hero)->f[0x5F8/4]);
        hero_turn_towards(0, 0.0216f, 0.21600002f, 0.12566371f);
        rail_state = ((Hero *)hero)->u[0x25C4/4];
        if ((((u32)(rail_state - 0x28) < 2U) && (((Hero *)hero)->b[0x46C] == 0)) || (rail_state == 0x3E)) {
            if (((Hero *)hero)->i[0x634/4] != 0) {
                f32 switch_yaw;
                switch_yaw = fast_atan2(((Hero *)hero)->f[0x5C0/4] - ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x5C4/4] - ((Hero *)hero)->f[0x84/4]);
                if (angle_between(((Hero *)hero)->f[0x98/4], switch_yaw) < 1.5707964f) {
                    ((Hero *)hero)->f[0x1A0/4] = switch_yaw;
                    hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
                }
            }
            if ((((Hero *)hero)->i[0x600/4] != 0) && (((Hero *)hero)->i[0x618/4] < 0x29)) {
                f32 rail_z;
                f32 hero_z;
                s32 switch_frames;
                switch_frames = ((Hero *)hero)->i[0x618/4] + 1;
                vec_sub_ba((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)scratch_b);
                ((Hero *)hero)->i[0x618/4] = switch_frames;
                vec_scale((s32)scratch_c, (s32)scratch_c, (f32)switch_frames / 40.0f);
                vec_sub_ba((V4 *)scratch_d, (V4 *)scratch_a, (V4 *)scratch_b);
                vec_scale((s32)scratch_d, (s32)scratch_d, (f32)(((Hero *)hero)->i[0x618/4] - 1) / 40.0f);
                ((Hero *)hero)->f[0x88/4] = ((Hero *)hero)->f[0x88/4] + (scratch_c[2] - scratch_d[2]);
                vec_add_ba((V4 *)scratch_d, (V4 *)scratch_b, (V4 *)scratch_c);
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_d, (V4 *)(hero + 0x80));
                ((Hero *)hero)->f[0xF0/4] = scratch_c[0];
                ((Hero *)hero)->f[0xF4/4] = scratch_c[1];
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)(hero + 0x570));
                rail_z = ((Hero *)hero)->f[0x578/4];
                hero_z = ((Hero *)hero)->f[0x88/4] + scratch_c[2];
                ((Hero *)hero)->f[0x88/4] = hero_z;
                if (hero_z < rail_z) {
                    if (((Hero *)hero)->i[0x618/4] < 0x29) {
                        if (hero_z < rail_z) {
                            ((Hero *)hero)->f[0x88/4] = rail_z;
                        }
                    }
                }
            } else {
                vec_sub_ab((V4 *)scratch_c, (V4 *)scratch_a, (V4 *)(hero + 0x570));
                ((Hero *)hero)->f[0xF0/4] = scratch_c[0];
                ((Hero *)hero)->f[0xF4/4] = scratch_c[1];
                ((Hero *)hero)->f[0x88/4] = ((Hero *)hero)->f[0x88/4] + scratch_c[2];
                vec_sub_ba((V4 *)scratch_d, (V4 *)(hero + 0x570), (V4 *)(hero + 0x80));
                scratch_d[2] = 0.0f;
                if (vec_length((s32)scratch_d) > 0.020000001f) {
                    vec_set_length((s32)scratch_d, (s32)scratch_d, 0.020000001f);
                }
                ((Hero *)hero)->f[0x80/4] = ((Hero *)hero)->f[0x80/4] + scratch_d[0];
                ((Hero *)hero)->f[0x84/4] = ((Hero *)hero)->f[0x84/4] + scratch_d[1];
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0x3E) {
                ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0092f;
            } else {
                hero_jump_vertical();
            }
        } else {
            ((Hero *)hero)->i[0x600/4] = 0;
            lean_target = 0.0f;
            if ((((Hero *)hero)->f[0x2838/4] > 0.2f) && (can_lean != 0)) {
                hero_stick_move_vidcomic(1.0f, 0);
                lean_target = angle_sub(((Hero *)hero)->f[0x1A0/4], ((Hero *)hero)->f[0x5EC/4]);
                if (lean_target > 0.7853982f) {
                    lean_target = 0.7853982f;
                } else if (lean_target < -0.7853982f) {
                    lean_target = -0.7853982f;
                }
            }
            angle_spring((s32)(hero + 0x640), lean_target, (s32)(hero + 0x644), 0.0216f, 0.43200004f, 0.0f, 0);
            approach_float((s32)(hero + 0x620), 0.24000001f, 0.006f);
            ahead_segment = ((Hero *)hero)->i[0x5D4/4];
            ahead_t = ((Hero *)hero)->f[0x5D8/4];
            *(u128_t *)scratch_c = ((Hero *)hero)->q[0x80/16];
            spline_advance(((Hero *)hero)->i[0x5D0/4], (s32)scratch_c, (s32)&ahead_segment, (s32)&ahead_t, 0.3f, ((Hero *)hero)->i[0x5F4/4]);
            rail_pitch = fast_atan2(vec_distance_xy((s32)(hero + 0x570), (s32)scratch_c), scratch_c[2] - ((Hero *)hero)->f[0x578/4]);
            if (rail_pitch > 0.0f) {
                speed_adjust = rail_pitch * 1.9098593f * -0.050000004f;
                if (rail_pitch > 0.2617994f) {
                    ((Hero *)hero)->i[0x61C/4] = 0;
                } else if ((rail_pitch < 0.13962634f) && (((Hero *)hero)->i[0x61C/4] == 0)) {
                    ((Hero *)hero)->i[0x61C/4] = -1;
                }
            } else {
                speed_adjust = -rail_pitch * 2.864789f * 0.16000001f;
                if (rail_pitch < -0.19198622f) {
                    ((Hero *)hero)->i[0x61C/4] = 1;
                } else if ((rail_pitch > -0.12217305f) && (((Hero *)hero)->i[0x61C/4] == 1)) {
                    ((Hero *)hero)->i[0x61C/4] = -1;
                }
            }
            if (((Hero *)hero)->f[0x614/4] < speed_adjust) {
                approach_float((s32)(hero + 0x614), speed_adjust, 0.0032000002f);
            } else {
                approach_float((s32)(hero + 0x614), speed_adjust, 0.00080000004f);
            }
            if (((Hero *)hero)->f[0x614/4] > 0.24000001f) {
                ((Hero *)hero)->f[0x614/4] = 0.24000001f;
            }
            if (((Hero *)hero)->f[0x614/4] < -0.050000004f) {
                ((Hero *)hero)->f[0x614/4] = -0.050000004f;
            }
            ((Hero *)hero)->f[0x5E4/4] = ((Hero *)hero)->f[0x620/4] + ((Hero *)hero)->f[0x614/4];
            if (((Hero *)hero)->f[0x5E4/4] < 0.0f) {
                ((Hero *)hero)->f[0x5E4/4] = 0.0f;
            }
            do {
            vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)scratch_a, (V4 *)(hero + 0x570));
            vec_sub_ba((V4 *)scratch_c, (V4 *)(hero + 0x570), (V4 *)(hero + 0x80));
            neg_offset_length = -vec_length((s32)scratch_c);
            game_spring((s32)&neg_offset_length, (s32)(hero + 0x64C), 0.0f, 0.0432f, 0.43200004f, 0.14000002f);
            {
            f32 offset_length = vec_length((s32)scratch_c);
            if (offset_length < ((Hero *)hero)->f[0x64C/4]) {
                ((Hero *)hero)->f[0x64C/4] = offset_length;
            }
            if (((Hero *)hero)->f[0x64C/4] < offset_length) {
                vec_set_length((s32)scratch_c, (s32)scratch_c, ((Hero *)hero)->f[0x64C/4]);
            }
            }
            vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)scratch_c);
            } while (0);
            {
            f32 hero_z = ((Hero *)hero)->f[0x88/4];
            f32 rail_z = ((Hero *)hero)->f[0x578/4];
            if (hero_z < rail_z) {
                if (((Hero *)hero)->f[0x33C/4] < 1.0f) {
                    if (hero_z < rail_z) {
                        ((Hero *)hero)->f[0x88/4] = rail_z;
                    }
                }
            }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x2A) {
            if (((Hero *)hero)->i[0x1B8/4] < 0x11) {
                f32 throw_angle;
                throw_angle = angle_add(((Hero *)hero)->f[0x5EC/4], rand_range_signed(0.34906584f, 0.61086524f));
                scratch_block[4] = fast_cos(throw_angle);
                scratch_block[5] = fast_sin(throw_angle);
                scratch_block[6] = 0.0f;
                damage_info_fill((s32)scratch_c, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x10000, 1.0f, (s32)&scratch_block[4]);
                *(u128_t *)&scratch_block[8] = ((Hero *)hero)->q[0x80/16];
                scratch_block[10] += 0.6f;
                ball_damage((s32)&scratch_block[8], 0x10, 1.0f, (s32)((Hero *)hero)->ptr[0x25C0/4], (s32)scratch_c);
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
        if ((*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43)) == 0x53) {
            if (level_current != 2) {
                hero_loop_sound_start(0, (s32)((Hero *)hero)->ptr[0x25C0/4], 0);
            } else {
                hero_loop_sound_start(0, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x17);
            }
            if (frame_counter & 1) {
                *(u128_t *)scratch_b = *(u128_t *)scratch_a;
                vec_scale((s32)scratch_c, (s32)(hero + 0x110), 0.4f);
                trail_yaw = angle_add(((Hero *)hero)->f[0x6B0/4], rand_range_signed(0.0f, 0.5235988f));
                trail_speed = rand_range(0.0f, 0.080000006f);
                scratch_c[0] += fast_cos(trail_yaw) * trail_speed;
                scratch_c[1] += fast_sin(trail_yaw) * trail_speed;
                scratch_c[2] = rand_range(0.060000002f, 0.10000001f);
                scratch_c[3] = -0.014f;
                particle_spawn_spark((s32)scratch_b, (s32)scratch_c, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(((Hero *)hero)->i[0x690/4], (s32)scratch_a, (s32)(hero + 0x670), (s32)(hero + 0x694), (s32)(hero + 0x698), 999.0f, ((Hero *)hero)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)hero)->i[0x6A0/4] != 0) {
            ((Hero *)hero)->i[0x6A0/4]++;
            *(u128_t *)(hero + 0xF0) = *(u128_t *)(hero + 0x120);
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0088f;
            break;
        }
        spline_advance(((Hero *)hero)->i[0x690/4], (s32)scratch_b, (s32)(hero + 0x694), (s32)(hero + 0x698), ((Hero *)hero)->f[0x6A4/4], ((Hero *)hero)->i[0x6AC/4]);
        path_next_point = step_index(((Hero *)hero)->i[0x690/4], ((Hero *)hero)->i[0x694/4], 1, ((Hero *)hero)->i[0x6AC/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)hero)->i[0x690/4] + path_next_point * 16 + 0x10), (V4 *)scratch_b);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (((Hero *)hero)->i[0x694/4] == path_next_point) {
                ((Hero *)hero)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero)->f[0x6B0/4] = fast_atan2(scratch_c[0], scratch_c[1]);
            ((Hero *)hero)->f[0x6B4/4] = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        *(u128_t *)(hero + 0x680) = *(u128_t *)scratch_c;
        ((Hero *)hero)->q[0x190/16] = *(u128_t *)scratch_c;
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x6B0/4];
        hero_turn_towards(0, 0.02592f, 0.28800002f, 0.12915437f);
        approach_float((s32)(hero + 0x6A4), 0.28000003f, 0.0036000002f);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)scratch_b, (V4 *)(hero + 0x670));
        vec_sub_ba((V4 *)scratch_c, (V4 *)(hero + 0x670), (V4 *)scratch_a);
        spFC = -vec_length((s32)scratch_c);
        game_spring((s32)&spFC, (s32)(hero + 0x6B8), 0.0f, 0.072000004f, 0.43200004f, 0.20000002f);
        path_offset_length = vec_length((s32)scratch_c);
        if (path_offset_length < ((Hero *)hero)->f[0x6B8/4]) {
            ((Hero *)hero)->f[0x6B8/4] = path_offset_length;
        }
        if (((Hero *)hero)->f[0x6B8/4] < path_offset_length) {
            vec_set_length((s32)scratch_c, (s32)scratch_c, ((Hero *)hero)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)scratch_c);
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
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0x500), (V4 *)(hero + 0x80));
        vec_clamp_length((s32)(hero + 0xF0), 0.034f);
        approach_float((s32)(hero + 0x530), ((Hero *)hero)->f[0x88/4], 0.060000002f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&scratch_block[8]), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->u[0x25C4/4] == 0x19) {
            vec3_cross((s32)scratch_block, (s32)hero + 0x2E0, (s32)(&scratch_block[8]));
        } else {
            vec3_cross((s32)scratch_block, (s32)(&scratch_block[8]), (s32)hero + 0x2E0);
        }
        vec_set_length((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((V4 *)(&scratch_block[4]), (V4 *)(hero + 0x80), (V4 *)scratch_block);
        if (hero_detect_ledge((s32)hero + 0x80, (s32)hero + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)(&scratch_block[4]), (s32)hero + 0x90, (s32)scratch_a) != 0) {
            vec_sub_ba((V4 *)(hero + 0xF0), (V4 *)scratch_a, (V4 *)(hero + 0x80));
            vec_set_length((s32)hero + 0xF0, (s32)hero + 0xF0, hero_ledge_shimmy_frame_speeds[(s32)((Hero *)hero)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        if (((Hero *)hero)->u[0x25C4/4] == 0x2C) {
            f32 p2C;
            p2C = 0.0f;
            if (((Hero *)hero)->f[0x33C/4] > 4.0f) {
                p2C = 0.43633232f;
            }
            *(u128_t *)scratch_a = ((Hero *)hero)->q[0x90/16];
            angle_spring((s32)&scratch_a[1], p2C, (s32)(hero + 0xA4), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            angle_spring((s32)scratch_a, 0.0f, (s32)(hero + 0xA0), 0.028800001f, 0.43200004f, 0.05235988f, 0);
            hero_rotate_about_centre(((Hero *)hero)->f[0xA0/4], ((Hero *)hero)->f[0xA4/4], 0.0f);
            if (((Hero *)hero)->f[0x33C/4] > 1.0f) {
                ((Hero *)hero)->i[0x25C8/4] = 1;
            }
        }
        hero_walk_target();
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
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
        old_target_yaw = ((Hero *)hero)->f[0x1A0/4];
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)camera_yaw_vidcomic)->f[0];
        hero_turn_towards(0, 0.011520001f, 0.43200004f, 0.08726647f);
        ((Hero *)hero)->f[0x1A0/4] = old_target_yaw;
        hero_air_steer(0.006f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(joint_gain, joint_damping);
        hero_chest_spring_set_gains(joint_gain, joint_damping);
        hero_neck_spring_set_gains(0.008f, joint_damping);
        lean = ((Hero *)hero)->f[0x1A8/4] * 0.7f;
        if (lean > 1.2f) {
            lean = 1.2f;
        } else if (lean < -1.2f) {
            lean = -1.2f;
        }
        ((Hero *)hero_joint_springs)->f[0x60/4] = -lean * 0.52f;
        if (((Hero *)hero_joint_springs)->f[0x60/4] > 0.28f) {
            ((Hero *)hero_joint_springs)->f[0x60/4] = 0.28f;
        } else if (((Hero *)hero_joint_springs)->f[0x60/4] < -0.28f) {
            ((Hero *)hero_joint_springs)->f[0x60/4] = -0.28f;
        }
        ((Hero *)hero_joint_springs)->f[0x278/4] = lean * 1.2f;
        ((Hero *)hero_joint_springs)->f[0x118/4] = lean * 0.58f;
        ((Hero *)hero_joint_springs)->f[0x1C0/4] = lean * -0.28f;
        if (((Hero *)hero_joint_springs)->f[0x278/4] > 0.6f) {
            ((Hero *)hero_joint_springs)->f[0x278/4] = 0.6f;
        } else if (((Hero *)hero_joint_springs)->f[0x278/4] < -0.6f) {
            ((Hero *)hero_joint_springs)->f[0x278/4] = -0.6f;
        }
        ((Hero *)hero_joint_springs)->f[0x270/4] = fabs_asm(lean) * 0.16f;
        ((Hero *)hero_joint_springs)->f[0x64/4] = angle_add(((Hero *)hero_joint_springs)->f[0x64/4], -0.12217305f);
        if (((Hero *)hero)->f[0x2838/4] > 0.1f) {
            stick_yaw_error = angle_sub(((Hero *)hero)->f[0x1A0/4], ((Hero *)hero)->f[0x98/4]);
            stick_lean = ((Hero *)hero)->f[0x2838/4] * 0.61086524f;
            ((Hero *)hero_joint_springs)->f[0x60/4] = -fast_sin(stick_yaw_error) * stick_lean;
            ((Hero *)hero_joint_springs)->f[0x64/4] = angle_add(((Hero *)hero_joint_springs)->f[0x64/4], fast_cos(stick_yaw_error) * stick_lean);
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
    /* State 8 falls slowly while steering, probably gliding. */
    case 0x8:
        {
        f32 glide_speed;
        f32 fall_scale;
        f32 fall_scale_override;
        f32 glide_up_speed;
        if (hero_item_in_slot(3) == 2) {
            s32 glide_sound_slot = ((Hero *)hero)->i[0x279C/4];
            if (glide_sound_slot != -1) {
                u8 *voice = (u8 *)sound_slots_base + (glide_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    sound_stop(glide_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x279C/4] = -1;
            hero_loop_sound_start(3, (s32) ((Hero *)hero)->ptr[0x25C0/4], 2);
        } else {
            s32 other_sound_slot = ((Hero *)hero)->i[0x2798/4];
            if (other_sound_slot != -1) {
                u8 *voice = (u8 *)sound_slots_base + (other_sound_slot << 7);
                if ((*(void **)(voice + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(voice + 0xD0) != 0)) {
                    sound_stop(other_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x2798/4] = -1;
            hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        }
        glide_speed = 0.060000002f;
        if (((Hero *)hero)->i[0x1318/4] == 3) {
            glide_speed = 0.10000001f;
        }
        fall_scale_override = ((Hero *)hero)->f[0x284C/4];
        fall_scale = 0.72f;
        if (fall_scale_override != 0.0f) {
            fall_scale = fall_scale_override;
        }
        glide_up_speed = hero_up_component((s32)hero + 0xF0);
        hero_stick_move_vidcomic(glide_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)hero + 0xF0, (s32)hero + 0xF0);
        game_spring((s32)&glide_up_speed, (s32)hero + 0xA18, -glide_speed * fall_scale, 0.036000002f, 0.43200004f, 0.34000003f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, -glide_up_speed);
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
        s32 attack_end_frame;
        s32 attack_frames;
        s32 attack_state;
        f32 saved_speed;
        f32 swing_frame;
        f32 speed_cap;
        s32 swing_hit_count;
        s32 swing_hit_index;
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
                hero_stick_move_vidcomic(0.12340001f, 0);
            }
            hero_stick_move_vidcomic(((Hero *)hero)->f[0x474/4], 0);
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x12) {
            if (((Hero *)hero)->i[0x1B8/4] == 0x11) {
                hero_water_splash(3, 0x10, 1);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            swing_frame = ((Hero *)hero)->f[0xC18/4];
            if ((swing_frame >= 4.0f) && (swing_frame <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        attack_end_frame = ((Hero *)hero)->h[0x47C/2];
        attack_frames = ((Hero *)hero)->i[0x1B8/4];
        if (attack_frames == attack_end_frame) {
            *(u128_t *)(&((Hero *)hero)->q[0x430/16]) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
        }
        if ((((Hero *)hero)->b[0x46C] != 0) || ((attack_frames < attack_end_frame) && (attack_state = ((Hero *)hero)->u[0x25C4/4], (attack_state != 0xB)) && (attack_state != 0x10) && (attack_state != 0xC) && (attack_state != 0x11) && (attack_state != 0x1B) && (attack_state != 0x48))) {
            if (((Hero *)hero)->h[0x4F8/2] != 0) {
                hero_ground_move();
                if ((((Hero *)hero)->u[0x25C4/4] == 0xA) && (((Hero *)hero)->i[0x1B8/4] < 8) && (((Hero *)hero)->f[0x178/4] < 0.14000001f)) {
                    f32 push7 = 0.014f;
                    ((Hero *)hero)->f[0xF0/4] += fast_cos(((Hero *)hero)->f[0x98/4]) * push7;
                    ((Hero *)hero)->f[0xF4/4] += fast_sin(((Hero *)hero)->f[0x98/4]) * push7;
                    ((Hero *)hero)->q[0x140/16] = ((Hero *)hero)->q[0xF0/16];
                }
            } else {
            if (((Hero *)hero)->b[0x25E4] != 5) {
                hero_turn_towards(0, 0.0216f, 0.28800002f, 0.30019665f);
            }
            saved_speed = ((Hero *)hero)->f[0x1B4/4];
            if (((Hero *)hero)->b[0x46C] >= 2) {
                ((Hero *)hero)->f[0x1B4/4] = saved_speed * 0.4f;
            }
            if ((((Hero *)hero)->h[0x1434/2] != 0) || ((((Hero *)hero)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(((Hero *)hero)->f[0x1438/4]);
            } else {
                hero_velocity_along(99999.0f);
            }
            ((Hero *)hero)->f[0x1B4/4] = saved_speed;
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
                s32 frames_9 = ((Hero *)hero)->i[0x1B8/4];
                if (frames_9 < (((Hero *)hero)->h[0x47C/2] + 3)) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) frames_9 * 0.0064000003f);
                }
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0xA) {
                s32 frames_a = ((Hero *)hero)->i[0x1B8/4];
                if (frames_a < 0x1C) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) frames_a * 0.021200001f);
                }
            }
            if ((((Hero *)hero)->i[0x1B8/4] < 8) && (((Hero *)hero)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(scratch_a) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
                hero_offset_up((s32)scratch_a, (s32)scratch_a, 0.5f);
                hero_offset_forward((s32)scratch_b, (s32)scratch_a, 0.95f);
                if (coll_line((s32)scratch_a, (s32)scratch_b, 4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)hero)->h[0x4F4/2] = 1;
                }
            }
            }
        } else {
            hero_state_movement_vidcomic();
            if (((Hero *)hero)->u[0x25C4/4] == 0x12) {
                speed_cap = vec_length_xy((s32)(hero + 0xF0));
                if (speed_cap > 0.07400001f) {
                    speed_cap = 0.07400001f;
                }
                set_vector_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), speed_cap);
            }
        }
        {
        f32 ground_height = ((Hero *)hero)->f[0x338/4];
        f32 stored_height = ((Hero *)hero)->f[0x460/4];
        if (stored_height < ground_height) {
            f32 raised_height = stored_height + 0.120000005f;
            ((Hero *)hero)->f[0x460/4] = raised_height;
            if (ground_height < raised_height) {
                ((Hero *)hero)->f[0x460/4] = ground_height;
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
            f32 a428 = ((Hero *)hero)->f[0x428/4];
            ((Hero *)hero)->b[0x46E] = 1;
            if (a428 != 0.0f) {
                ((Hero *)hero)->f[0x4F0/4] = a428;
            }
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_body_twist();
        }
        if (((Hero *)hero)->b[0x25E4] == 1) {
            hero_body_twist_clank();
        }
        attack_state = ((Hero *)hero)->u[0x25C4/4];
        if ((attack_state == 0x10) || (attack_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x86) {
            update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x10) && (((Hero *)hero)->i[0x1B8/4] >= 8) && (((Hero *)hero)->f[0xC18/4] < 28.0f)) {
            hero_point_local((s32)scratch_a, 0.8f, 0.0f, 0.3f, 1);
            swing_hit_count = ball_damage((s32)scratch_a, 0, 0.9f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
            if (swing_hit_count != 0) {
                vec_scale((s32)scratch_b, (s32)hero + 0x110, 7.0f);
                for (swing_hit_index = 0; swing_hit_index < swing_hit_count; swing_hit_index++) {
                    if (moby_is_class_500_to_540(((s32 *)coll_hit_mobys_vidcomic)[swing_hit_index]) != 0) {
                        damage_queue_add(((s32 *)coll_hit_mobys_vidcomic)[swing_hit_index], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0x80, (s32)scratch_b, 1.0f);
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
        f32 brake_speed;
        f32 brake_step;
        brake_speed = hero_frame_length_xy((s32)(hero + 0xF0));
        brake_step = 0.0016000001f;
        if ((((Hero *)hero)->h[0x36E/2] == 0) && (((Hero *)hero)->i[0x1B8/4] >= 9)) {
            brake_step = 0.004f;
        }
        brake_speed = brake_speed - brake_step;
        if (brake_speed < 0.0f) {
            brake_speed = 0.0f;
        }
        if (((Hero *)hero)->b[0x1479] != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)hero + 0xF0, (s32)hero + 0xF0, brake_speed);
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
        f32 pull_distance;
        f32 pull_accel_scale;
        s32 nearby_count;
        s32 nearby_index;
        void *nearby_moby;
        vec_sub_ab((V4 *)scratch_a, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(scratch_a[0], scratch_a[1]);
        if (level_custom_gravity != 0) {
            pull_distance = vec_length((s32)scratch_a);
        } else {
            pull_distance = vec_length_xy((s32)scratch_a);
        }
        if (pull_distance > 0.3f) {
            if (level_custom_gravity != 0) {
                Hero *gravity_hero = (Hero *)hero;
                gravity_hero->f[0x2838/4] = 1.0f;
                *(u128_t *)(&gravity_hero->q[0x190/16]) = *(u128_t *)(&gravity_hero->q[0x1B60/16]);
                gravity_hero->f[0x1B0/4] = pull_distance;
                if (pull_distance < hero_state66_pull_params_vidcomic[2]) {
                    gravity_hero->f[0x1B0/4] = hero_state66_pull_params_vidcomic[1] * 0.020000001f;
                } else {
                    gravity_hero->f[0x1B0/4] = hero_state66_pull_params_vidcomic[5] * 0.020000001f;
                }
            } else {
                Hero *flat_hero = (Hero *)hero;
                flat_hero->f[0x2838/4] = 1.0f;
                flat_hero->f[0x1A0/4] = fast_atan2(scratch_a[0], scratch_a[1]);
                flat_hero->f[0x1B0/4] = pull_distance;
                if (pull_distance < hero_state66_pull_params_vidcomic[2]) {
                    flat_hero->f[0x1B0/4] = hero_state66_pull_params_vidcomic[1] * 0.020000001f;
                } else {
                    flat_hero->f[0x1B0/4] = hero_state66_pull_params_vidcomic[5] * 0.020000001f;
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
        pull_accel_scale = 1.0f;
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
        hero_approach_speed(pull_accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)(hero + 0x190));
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_wall_slide_vidcomic(0);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        *(u128_t *)scratch_b = *(u128_t *)(&((Hero *)hero)->q[0xE0/16]);
        nearby_count = ball_damage((s32)scratch_b, 0, ((Hero *)hero)->f[0x284/4] + 0.2f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        for (nearby_index = 0; nearby_index < nearby_count; nearby_index++) {
            nearby_moby = ((void **)coll_hit_mobys_vidcomic)[nearby_index];
            if ((nearby_moby != 0) && (*(s16 *)((u8 *)nearby_moby + 0xAA) == 0xCB)) {
                damage_queue_add((s32)nearby_moby, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0xE0, (s32)zero_vector, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)scratch_a, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        if (vec3_dot((s32)scratch_a, (s32)(hero + 0x160)) < 0.0f) {
            qzero((V4 *)(hero + 0x160));
        }
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.0108f);
        hero_wall_slide_vidcomic(0);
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
            hero_wall_slide_vidcomic(0);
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
    case 0x7F:
        qzero((V4 *)hero_intended_velocity);
        ((f32 *)hero_intended_velocity)[2] = -0.007f;
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((V4 *)(hero + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x4D:
        {
        Rec2C *combo_info;
        s32 combo_target;
        f32 combo_distance;
        s32 hand_point;
        f32 lunge_speed;
        combo_target = ((Hero *)hero)->i[0xBC4/4];
        combo_info = &hero_attack_rows[((Hero *)hero)->h[0xBDC/2]];
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        lunge_speed = 0.09f;
        if (combo_target != 0) {
            combo_distance = vec_distance_xy((s32)hero + 0x80, combo_target + 0x10);
            if (combo_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (combo_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (combo_info->w[1] == 0) {
            if (((Hero *)hero)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero)->f[0x1B0/4] = lunge_speed;
            }
        } else if (combo_info->w[1] == 1) {
            if (((Hero *)hero)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero)->f[0x1B0/4] = lunge_speed;
            }
        }
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && ((f32)combo_info->w[7] <= ((Hero *)hero)->f[0xC18/4]) && (((Hero *)hero)->f[0xC18/4] <= (f32)combo_info->w[8])) {
            hand_point = 2;
            if (combo_info->w[1] == 1) {
                hand_point = 0;
            }
            moby_point_position((s32)((Hero *)hero)->ptr[0x25C0/4], hand_point, (s32)scratch_b);
            moby_point_position((s32)((Hero *)hero)->ptr[0x25C0/4], hand_point | 1, (s32)scratch_c);
            vec_add_ab((V4 *)scratch_a, (V4 *)scratch_b, (V4 *)scratch_c);
            vec_scale((s32)scratch_a, (s32)scratch_a, 0.5f);
            ball_damage_pushed((s32)((Hero *)hero)->ptr[0x25C0/4], 0.25f, (s32)scratch_a, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        approach_float((s32)hero + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            hero_auto_aim(3.0f, 0.7853982f, 0.7853982f);
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        if (((Hero *)hero)->i[0xBC8/4] != 0) {
            if (((Hero *)hero)->b[0x25F4] == 2) {
                hero_velocity_set_direction((s32)hero + 0xBA0);
            } else {
                hero_velocity_along(((Hero *)hero)->f[0xBCC/4]);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0x118/4] - 0.010000001f;
            hero_slide_off_steep_surface();
        } else {
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0216f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move_vidcomic(0.040000003f, 0);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.19896755f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0));
        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.028800003f);
        break;
    case 0x4E:
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x34C/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x4F:
        qzero((V4 *)(hero + 0xF0));
        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0048f);
        break;
    case 0x41:
        hero_stick_move_vidcomic(0.06600001f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
        }
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0048f);
        if (((Hero *)hero)->f[0xF8/4] < -0.20000002f) {
            ((Hero *)hero)->f[0xF8/4] = -0.20000002f;
        }
        break;
    case 0x44:
        if (((Hero *)hero)->f[0xF8/4] > 0.0f) {
            hero_rotate_about_centre(0.0f, 0.25132743f, 0.0f);
        }
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.008f);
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
        if (((Hero *)hero)->b[0x3EF] != 0) {
            turn_rate_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        hero_turn_towards(0, turn_gain, 0.21600002f, turn_rate_cap);
        hero_approach_speed(0.014800001f, 0.012f);
        if (((Hero *)hero)->f[0x174/4] < 0.014f) {
            ((Hero *)hero)->b[0x3EC] = 1;
            if ((fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 1.7453293f) && (((Hero *)hero)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero)->b[0x3EF] = 1;
            }
        }
        air_stick_angle = pad_stick_angle_back(0, 0);
        if (angle_between(air_stick_angle, pad_stick_angle_back(2, 0)) > 2.6179938f) {
            if ((fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 1.2217305f) && (((Hero *)hero)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero)->b[0x3EF] = 1;
                ((Hero *)hero)->b[0x3EC] = 1;
            }
        }
        if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) < 0.08726646f) {
            ((Hero *)hero)->b[0x3EC] = 0;
        }
        if (((Hero *)hero)->b[0x3EF] != 0) {
            if (fabs_asm(((Hero *)hero)->f[0x1A8/4]) < 0.06981317f) {
                ((Hero *)hero)->b[0x3EF] = 0;
            }
            if (((Hero *)hero)->b[0x3EF] != 0) {
                reverse_speed_cap = 0.06600001f - fabs_asm(((Hero *)hero)->f[0x1A8/4]) * 0.080000006f / 3.1415927f;
                if (reverse_speed_cap < 0.0f) {
                    reverse_speed_cap = 0.0f;
                }
                if (reverse_speed_cap < ((Hero *)hero)->f[0x1B0/4]) {
                    ((Hero *)hero)->f[0x1B0/4] = reverse_speed_cap;
                }
            }
        }
        if (((Hero *)hero)->b[0x3EC] != 0) {
            hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x42:
        {
        f32 slowed_speed;
        slowed_speed = vec_length_xy((s32)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            slowed_speed *= 0.94f;
        } else {
            slowed_speed *= 0.76f;
        }
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), slowed_speed);
        ((Hero *)hero)->i[0xF8/4] = 0;
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0) + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        ((Hero *)hero)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)(&scratch_block[8]), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->u[0x25C4/4] == 0x49) {
            vec3_cross((s32)scratch_block, (s32)hero + 0x2E0, (s32)(&scratch_block[8]));
        } else {
            vec3_cross((s32)scratch_block, (s32)(&scratch_block[8]), (s32)hero + 0x2E0);
        }
        vec_set_length((s32)scratch_block, (s32)scratch_block, 0.2f);
        vec_add_ba((V4 *)(&scratch_block[4]), (V4 *)(hero + 0x80), (V4 *)scratch_block);
        if (hero_detect_ledge((s32)hero + 0x80, (s32)hero + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)(&scratch_block[4]), (s32)hero + 0x90, (s32)scratch_a) != 0) {
            vec_sub_ba((V4 *)(hero + 0xF0), (V4 *)scratch_a, (V4 *)(hero + 0x80));
            vec_set_length((s32)hero + 0xF0, (s32)hero + 0xF0, hero_state49_sidestep_frame_speeds_vidcomic[(s32)((Hero *)hero)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    /* States 0x9A-0xAE belong to the vidcomic levels; several hold him facing along one axis
       (yaw 0 or pi). */
    case 0x9D:
        qzero((V4 *)(hero + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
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
        if (angle_between(((Hero *)hero)->f[0x98/4], 0.0f) < 1.5707964f) {
            ((Hero *)hero)->f[0x1A0/4] = 0.0f;
        } else {
            ((Hero *)hero)->f[0x1A0/4] = 3.1415927f;
        }
        hero_turn_towards(0, 0.08208001f, 0.38880002f, 0.47822025f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((V4 *)(hero + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0xAB:
        {
        f32 climb_speed;
        f32 climb_stick;
        s32 climb_dir;
        approach_float((s32)(hero + 0x80), *(f32 *)((u8 *)((Hero *)hero)->ptr[0x1B30/4] + 0x10), 0.22000001f);
        climb_stick = ((Hero *)hero)->f[0x2264/4];
        qzero((V4 *)(hero + 0xF0));
        climb_speed = vidcomic_climb_speed * 0.020000001f;
        climb_dir = 0;
        if (fabs_asm(climb_stick) > 0.3f) {
            if (climb_stick > 0.0f) {
                s32 *path_points;
                s32 iAB;
                ((Hero *)hero)->f[0xF8/4] = climb_speed;
                path_points = (s32 *)((Hero *)hero)->ptr[0x1B30/4];
                climb_dir = 1;
                iAB = (path_points[0] - 1) * 16;
                if (*(f32 *)((u8 *)path_points + iAB + 0x18) - 0.1f < ((Hero *)hero)->f[0x88/4]) {
                    ((Hero *)hero)->f[0xF8/4] = 0.0f;
                }
            } else {
                climb_dir = -1;
                ((Hero *)hero)->f[0xF8/4] = -climb_speed * 2.0f;
            }
        }
        if (climb_dir == 0) {
            u8 climb_sequence = *(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43);
            if ((climb_sequence != 0x36) && (climb_sequence != 0x3D)) {
                hero_anim_set(0x36, 0, 7.0f);
            }
            if (((Hero *)hero)->i[0xC08/4] & 2) {
                if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) == 0x36) {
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
            if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x37) {
                hero_anim_set(0x37, 7, 4.0f);
            }
        } else if (climb_dir == -1) {
            if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x37) {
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
        spline_nearest(((Hero *)hero)->i[0x690/4], (s32)scratch_a, (s32)(hero + 0x670), (s32)(hero + 0x694), (s32)(hero + 0x698), 999.0f, ((Hero *)hero)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)hero)->i[0x6A0/4] != 0) {
            ((Hero *)hero)->i[0x6A0/4]++;
            *(u128_t *)(hero + 0xF0) = *(u128_t *)(hero + 0x120);
            ((Hero *)hero)->f[0xF8/4] = ((Hero *)hero)->f[0xF8/4] - 0.0088f;
            break;
        }
        spline_advance(((Hero *)hero)->i[0x690/4], (s32)scratch_b, (s32)(hero + 0x694), (s32)(hero + 0x698), ((Hero *)hero)->f[0x6A4/4], ((Hero *)hero)->i[0x6AC/4]);
        ad_next_point = step_index(((Hero *)hero)->i[0x690/4], ((Hero *)hero)->i[0x694/4], 1, ((Hero *)hero)->i[0x6AC/4]);
        vec_sub_ba((V4 *)scratch_c, (V4 *)((u8 *)((Hero *)hero)->i[0x690/4] + ad_next_point * 16 + 0x10), (V4 *)scratch_b);
        if (vec_length((s32)scratch_c) < 0.001f) {
            if (((Hero *)hero)->i[0x694/4] == ad_next_point) {
                ((Hero *)hero)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero)->f[0x6B0/4] = fast_atan2(scratch_c[0], scratch_c[1]);
            ((Hero *)hero)->f[0x6B4/4] = fast_atan2(vec_length_xy((s32)scratch_c), scratch_c[2]);
        }
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x6B0/4];
        hero_turn_towards(0, 0.053280003f, 0.28800002f, 0.19896755f);
        approach_float((s32)(hero + 0x6A4), 0.36f, 0.0036000002f);
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)scratch_b, (V4 *)(hero + 0x670));
        vec_sub_ba((V4 *)scratch_c, (V4 *)(hero + 0x670), (V4 *)scratch_a);
        path_neg_length = -vec_length((s32)scratch_c);
        game_spring((s32)&path_neg_length, (s32)(hero + 0x6B8), 0.0f, 0.08208001f, 0.28800002f, 0.40000004f);
        path_length = vec_length((s32)scratch_c);
        if (path_length < ((Hero *)hero)->f[0x6B8/4]) {
            ((Hero *)hero)->f[0x6B8/4] = path_length;
        }
        if (((Hero *)hero)->f[0x6B8/4] < path_length) {
            vec_set_length((s32)scratch_c, (s32)scratch_c, ((Hero *)hero)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(hero + 0x80), (V4 *)(hero + 0x80), (V4 *)scratch_c);
        }
        break;
    case 0xA8:
    case 0xA9:
        ((Hero *)hero)->h[0x1B2A/2] = 2;
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.12566371f);
        if (((Hero *)hero)->b[0x25F4] != 2) {
            StepAngleTowardTarget((s32)(hero + 0x94), 0, 0.0f, 0.09424779f);
        }
        vec_sub_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0x500), (V4 *)(hero + 0x80));
        vec_clamp_length((s32)(hero + 0xF0), 0.080000006f);
        approach_float((s32)(hero + 0x530), ((Hero *)hero)->f[0x88/4], 0.060000002f);
        break;
    case 0x9C:
    case 0xA1:
        {
        f32 wall_distance;
        f32 max_fall_speed;
        hero_stick_move_vidcomic(0.18f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_stick_move_vidcomic(0.18f, 0);
            hero_air_steer(0.028f);
        }
        if (((Hero *)hero)->h[0x1B3E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0044f);
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0228f);
        }
        if ((((Hero *)hero)->f[0x33C/4] > 0.4f) || (((Hero *)hero)->f[0xF8/4] > 0.0f)) {
            if ((*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x3A) || ((((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 27.0f))) {
                if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
                    vidcomic_start_swing();
                }
            }
        }
        if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x3A) {
            if ((hero_wall_probe(2.5f, 2.0f, &wall_distance) != 0) && (hero_wall_probe(0.5f, 2.0f, &wall_distance) != 0) && (wall_distance < 0.1f) && (((Hero *)hero)->b[0x2A7] != 0) && (((Hero *)hero)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero)->h[0x1B3E/2] = 1;
            } else {
                ((Hero *)hero)->h[0x1B3E/2] = 0;
            }
            if (((Hero *)hero)->h[0x1B3E/2] != 0) {
                if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x2A) {
                    hero_anim_set(0x2A, 0, 6.0f);
                }
            } else {
                if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) != 0x2D) {
                    hero_anim_set(0x2D, 0, 7.0f);
                }
            }
        }
        max_fall_speed = -0.6f;
        if (((Hero *)hero)->h[0x1B3E/2] != 0) {
            max_fall_speed = -0.20000002f;
        }
        if (((Hero *)hero)->f[0xF8/4] < max_fall_speed) {
            ((Hero *)hero)->f[0xF8/4] = max_fall_speed;
        }
        }
        break;
    case 0x9B:
        hero_stick_move_vidcomic(0.18f, 0);
        hero_turn_towards(0, 0.08208001f, 0.38880002f, 0.47822025f);
        hero_approach_speed(0.040000003f, 0.040000003f);
        hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0xA6:
        {
        f32 charge_decel;
        ((Hero *)hero)->f[0x1B0/4] = 0.54f;
        ((Hero *)hero)->h[0x1B20/2] = 0;
        hero_point_local((s32)scratch_b, 2.7f, 0.0f, 0.5f, 1);
        hero_point_local((s32)scratch_a, 2.7f, 0.0f, 2.2f, 1);
        if (coll_line((s32)scratch_b, (s32)scratch_a, 2, 0, 0) != 0) {
            ((Hero *)hero)->h[0x1B20/2] = 1;
        }
        charge_decel = 0.028f;
        if (((Hero *)hero)->i[0x1B8/4] >= 5) {
            hero_point_local((s32)scratch_a, 2.7f, 0.0f, 0.5f, 1);
            hero_point_local((s32)scratch_b, 2.7f, 0.0f, -1.0f, 1);
            if (coll_line((s32)scratch_a, (s32)scratch_b, 2, 0, 0) == 0) {
                ((Hero *)hero)->f[0x1B0/4] = 0.0f;
                charge_decel = 0.068f;
            }
        }
        if (hero_edge_stop(1.5f, 0.0f, 1.0f) != 0) {
            ((Hero *)hero)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)hero)->i[0x1B8/4] >= 7) && (((Hero *)hero)->b[0x2A7] != 0) && (((Hero *)hero)->f[0x170/4] < 0.010000001f)) {
            ((Hero *)hero)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)hero)->h[0x1B20/2] == 0) && (((Hero *)hero)->i[0x1B8/4] >= 7)) {
            ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        }
        hero_approach_speed(0.22800002f, charge_decel);
        hero_velocity_along(((Hero *)hero)->f[0x98/4]);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        }
        break;
    case 0x9E:
        {
        f32 skid_speed;
        f32 skid_step;
        skid_speed = hero_frame_length_xy((s32)(hero + 0xF0));
        skid_step = 0.002f;
        if ((((Hero *)hero)->h[0x36E/2] == 0) && (((Hero *)hero)->i[0x1B8/4] >= 9)) {
            skid_step = 0.004f;
        }
        skid_speed -= skid_step;
        if (skid_speed < 0.0f) {
            skid_speed = 0.0f;
        }
        hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), skid_speed);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.016f);
            hero_slide_off_steep_surface();
        } else {
            ((Hero *)hero)->f[0xF8/4] = -0.012f;
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.007080001f);
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.007080001f);
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x57:
    case 0x7B:
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x34C/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.11000001f;
        hero_air_steer(0.010000001f);
        hero_lower_along_up((s32)(hero + 0xF0), (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(hero + 0xF0));
        break;
    case 0x53:
        hero_stick_move_vidcomic(0.10000001f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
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
        f32 yaw_error_abs;
        f32 air_accel_scale;
        f32 stick_amount;
        yaw_error_abs = angle_between(((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x1A0/4]);
        hero_stick_move_vidcomic(0.10000001f, 0);
        if (((Hero *)hero)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)hero)->f[0x1B0/4] = 0.055000007f;
        }
        air_accel_scale = 1.0f;
        air_accel_scale -= yaw_error_abs * 0.3f;
        stick_amount = ((Hero *)hero)->f[0x2838/4] + 0.35f;
        if (air_accel_scale < 0.0f) {
            air_accel_scale = 0.0f;
        }
        hero_turn_towards(0, stick_amount * 0.050400004f, 0.14400001f, stick_amount * 0.16406097f);
        hero_approach_speed(air_accel_scale * 0.014800001f, 0.012f);
        if ((((Hero *)hero)->b[0x3EC] != 0) && (((Hero *)hero)->h[0x368/2] == 0)) {
            hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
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
        f32 damped_speed;
        damped_speed = vec_length_xy((s32)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            damped_speed *= 0.98800004f;
        } else {
            damped_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), damped_speed);
        ((Hero *)hero)->i[0xF8/4] = 0;
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0) + 0x30, 0.0088f);
        } else {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.004f);
        }
        }
        break;
    case 0x37:
        if (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) == 0x3F) {
            hero_turn_towards(0, 0.19728f, 0.36f, 0.2443461f);
        } else {
            hero_turn_towards(0, 1.44f, 0.14400001f, 0.4886922f);
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(hero + 0xF0));
        break;
    }
    if (start_substate != ((Hero *)hero)->i[0x25C8/4]) {
        ((Hero *)hero)->i[0x1C0/4] = 0;
    }
    if (start_sequence != (*(u8 *)((u8 *)(ratchet_moby) + 0x43))) {
        ((Hero *)hero)->i[0x1C4/4] = 0;
    }
}


/* localdecomp:end func_L30_004C4318 */
