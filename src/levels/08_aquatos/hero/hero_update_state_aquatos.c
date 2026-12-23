#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001e0290.h"
#include "names/levels/single/d_l08_001e0298.h"
#include "names/levels/single/d_l08_001e1d40.h"

/* localdecomp:start func_L08_004D6580 */
/* `hero_update_state_aquatos`: the hero's per-frame state machine, small variant (family A1 root, docs/prep/FAMILIES.md),
   a 178-way switch on the state at `hero`+0x25C4 (Opus family A, 2026-11-08; built from the
   rac2-derived draft and retail).
   Build needs: "-mvu0-use-vf0-vf2 ... @ps2as" on this file (the VU0 helpers' "j" operands; the
   inline float constants and $gp loads in delay slots), its config/levels/divs_nops.txt row, and
   include/vu0.h: the vadd/vsub.xyz helpers, qzero() for the 15 `sq $0` and fabs_asm() at every abs.s.
   The level's hero tunables are one small-data array, `hero_walk_tunables`[] (docs/GLOBALS.md).
   What made the last differences go away:
   - Callee prototypes with the float parameters where the original had them. The EABI gives ints
     and floats their own registers, so the order is invisible to the callee, but the caller loads its
     argument registers in prototype order, which is what the scheduler keeps on ties:
     `ball_damage_pushed` (ptr, f, ptr, int, f, f, int, int, int; as src/levels/shared/L01_004463D0.c
     declares it), `ball_damage` (ptr, int, f, ptr, int; as src/levels/01_veldin/L01_003B8190.c),
     `damage_info_fill` (ptr, ptr, int, f, ptr), `particle_spawn_bubble` (ptr, ptr, f, f, int) and
     `angle_spring` (ptr, f, ptr, f, f, f, int).
   - qzero() as a macro (include/vu0.h): two identical `qzero(p); break;` case tails stay apart.
   - Statement order where sched2 emits independent stores in reverse (0x14, 0x2, 0x32, 0x80),
     a fresh local where a reused variable pinned a register (0x13, 0x35, 0x40), and duplicated
     tail statements where retail cross-jumps them (0x66). */
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2600]; s8 c[0x2600]; s16 h[0x1300]; u16 uh[0x1300]; s32 i[0x980]; u32 u[0x980]; f32 f[0x980]; void *ptr[0x980]; long d[0x4C0]; u128_t q[0x260]; } Hero;
typedef struct { s32 x0[7]; s32 x1C; u8 x20[0xC0]; } LevelInfo;
typedef struct { s32 w[11]; } Rec2C;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
extern void ball_damage_pushed(s32, f32, s32, s32, f32, f32, s32, s32, s32);
extern void hero_l08_state_movement(void);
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
extern s32 frame_counter;
extern s32 water_tiles;
extern s32 water_tile_count;
extern u8 camera_position[];
extern u8 camera_yaw_aquatos[];
extern u8 ball_touched_mobys[];
extern u8 hero_joint_springs[];
extern Rec2C hero_attack_anim_table_aquatos[];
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
extern s32 hero_detect_ledge(s32, s32, s32);
extern f32 hero_shimmy_49_step_table_aquatos[];
extern f32 hero_walk_tunables[] __attribute__((section(".sdata")));
extern s32 spark_zero_velocity[2];
extern f32 vec3_dot(s32, s32);
extern void hero_body_twist(void);
extern void hero_body_twist_clank(void);

extern f32 hero_shimmy_19_step_table_aquatos[];
extern s32 hero_idle_anim(s32);
extern void hero_wall_slide(s32);

#include "vu0.h"

/* Aquatos' copy of hero_update_state: a switch on the hero's state that runs that state's
   movement for this frame (target speed, turning, intended velocity, gravity, effects and hits).
   Clears the word at hero +0x1C0 if the substate changed during the call, and +0x1C4 if the body
   moby's byte at +0x43 (probably its animation sequence) did. */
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
    void* body_moby;
    void* body_moby_before;

    substate_before = ((Hero *)hero)->i[0x25C8/4];
    body_moby_before = ((Hero *)hero)->ptr[0x25C0/4];
    sequence_before = (s32) (*(u8 *)((u8 *)(body_moby_before) + 0x43));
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
        hero_push_decay(0.5f, 0.040000003f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        state_now = ((Hero *)hero)->u[0x25C4/4];
        if ((state_now == 1) || (state_now == 0x1D)) {
            if (((Hero *)hero)->b[0x25E5] != 0) {
                (*(u128_t*)point) = 0;
                point[0] = 1.0f;
                vec_rotate_by_matrix((s32) (((void*)hero) + 0x190), (s32)((u128_t*)point), (s32)&camera_yaw_aquatos[0x368]);
                ((Hero *)hero)->f[0x1A0/4] = ((Hero *)camera_yaw_aquatos)->f[0];
                hero_turn_towards(0, 1.44f, 0.0f, 3.4906588f);
                if ((((Hero *)hero)->b[0x25EC] != 0) && (((Hero *)hero)->i[0x1B8/4] == 100)) {
                    if (((Hero *)usage_records)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0xD8/2]++;
                    }
                    stat_time = ((s32)play_time_ticks * 5 + 2) / 6;
                    if (((Hero *)usage_records)->u[0xDC/4] < stat_time) {
                        ((Hero *)usage_records)->u[0xDC/4] = stat_time;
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
            state_after = ((Hero *)hero)->u[0x25C4/4];
            ((Hero *)hero)->f[0x1B0/4] = 0.0f;
            if (state_after == 3) {
                decel_scale = ((Hero *)hero)->f[0x17C/4] + 1.0f;
                if (decel_scale > 1.0f) {
                    decel_scale = 1.0f;
                }
                body_moby = ((Hero *)hero)->ptr[0x25C0/4];
                decel = decel_scale * 0.0108f;
                ((Hero *)hero)->f[0x282C/4] = decel;
                if ((*(u8 *)((u8 *)(body_moby) + 0x42)) == (*(u8 *)((u8 *)(body_moby) + 0x43))) {
                    stop_frames = ((Hero *)hero)->f[0x174/4] / decel;
                    if ((stop_frames > 4.0f) && ((f32) (*(u8 *)((u8 *)(body_moby) + 0x41)) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, stop_frames, 0.5f, -1.0f);
                        if (((Hero *)hero)->f[0xC00/4] > 1.1f) {
                            ((Hero *)hero)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)hero)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)hero)->f[0xC00/4] = 1.0f;
                    }
                }
            } else {
                decel = (state_after == 4) ? 0.0108f : 0.007080001f;
            }
            hero_approach_speed(0.0f, decel);
            qzero((V4 *)(hero + 0xF0));
            hero_decay_residual(decel);
            if ((((Hero *)hero)->b[0x1479] != 0) && (gravity_boots_owned[0] != 0)) {
                intended_vel = (s32)(hero + 0xF0);
                if (((Hero *)hero)->f[0x33C/4] > 0.2f) {
                    hero_lower_along_up(intended_vel, intended_vel + 0x30, 0.0088f);
                } else {
                    hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0216f);
                    if (((Hero *)hero)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)hero)->q[0x80/16]) = *(u128_t *)(&((Hero *)hero)->q[0x2F0/16]);
                        ((Hero *)hero)->f[0x33C/4] = 0.0f;
                        ((Hero *)hero)->h[0x36E/2] = 0;
                    }
                }
            } else {
                hero_wall_slide(0);
                if (((Hero *)hero)->h[0x36E/2] == 0) {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0xF0, 0.0216f);
                } else {
                    hero_lower_along_up((s32) ((void*)hero) + 0xF0, (s32) ((void*)hero) + 0x130, 0.010000001f);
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
        void *back_moby;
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
                u8 *sound_entry = (u8 *)sound_slots_base + (sound_slot << 7);
                if (*(void **)(sound_entry + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) {
                    if (*(u8 *)(sound_entry + 0xD0) != 0) {
                        sound_stop(sound_slot);
                    }
                }
            }
            }
            ((Hero *)hero)->i[0x27A0/4] = -1;
        }
        if (((Hero *)hero)->h[0x9CA/2] != 0) {
            s32 effect_level;
            timer_tick_short((s32) (((void*)hero) + 0x9CA));
            effect_level = (s32) ((u16) ((Hero *)hero)->h[0x9CA/2] << 0x10) >> 0x12;
            hero_spawn_motion_particles((effect_level >= 9) ? 8 : effect_level, 0, 0);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x32) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            f32 anim_frame = ((Hero *)hero)->f[0xC18/4];
            if (anim_frame > 0.0f) {
                if (anim_frame < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x33) {
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                s32 state_frames = ((Hero *)hero)->i[0x1B8/4];
                if (state_frames < 0xC) {
                    hero_spawn_motion_particles(((s32) (0x11 - state_frames) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 substate_now = ((Hero *)hero)->i[0x25C8/4];
        if (substate_now == 1) {
            s32 dash_frames;
            if (((Hero *)hero)->i[0x1B8/4] == substate_now) {
                hero_water_splash(3, 0x10, 0);
                if (water_tiles != 0) {
                    water_grid_disturb(water_tiles, water_tile_count, 0, ((Hero *)hero)->f[0x80/4], ((Hero *)hero)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)hero)->h[0x9CA/2] = 0x3A;
            }
            dash_frames = ((Hero *)hero)->i[0x9A0/4] + 1;
            ((Hero *)hero)->i[0x9A0/4] = dash_frames;
            if (dash_frames >= 0x22) {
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
            max_pressure = hero_pad->f[0x12C/4];
        } else {
            max_pressure = hero_pad->f[0x128/4];
        }
        pitch_rate_cap += max_pressure * 0.010471976f;
        if (((hero_pad->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)hero)->i[0x25C8/4] == 1)) {
            pitch_target = hero_pad->f[0x12C/4] * 1.5f;
            if (pitch_target > 1.0f) {
                pitch_target = 1.0f;
            }
            if (pitch_target < 0.2f) {
                pitch_target = 0.2f;
            }
            if (hero_pad->i[0x1DC/4] != 0x79) {
                s32 square_frames = ((Hero *)hero)->uh[0x9C2/2] + 1;
                ((Hero *)hero)->uh[0x9C0/2] = 0;
                pitch_target = (f32) (s16) square_frames * 0.5f / 17.0f + 0.5f;
                ((Hero *)hero)->uh[0x9C2/2] = square_frames;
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
                s32 cross_frames = ((Hero *)hero)->uh[0x9C0/2] + 1;
                ((Hero *)hero)->uh[0x9C2/2] = 0;
                ((Hero *)hero)->uh[0x9C0/2] = cross_frames;
                pitch_target = (f32) (s16) cross_frames * 0.5f / 17.0f + 0.5f;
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
                s32 hard_press_frames = ((Hero *)hero)->uh[0x9CC/2] + 1;
                ((Hero *)hero)->uh[0x9CC/2] = hard_press_frames;
                if ((s16) hard_press_frames >= 0x4C) {
                    if (((Hero *)usage_records)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)usage_records)->uh[0x84/2]++;
                    }
                }
                stat_time = ((s32)play_time_ticks * 5 + 2) / 6;
                if (((Hero *)usage_records)->u[0x88/4] < stat_time) {
                    ((Hero *)usage_records)->u[0x88/4] = stat_time;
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
        f32 input_scale;
        f32 min_scale;
        input_scale = ((Hero *)hero)->f[0x2838/4];
        if ((hero_pad->i[0x1A0/4] & 0xC0) || (((Hero *)hero)->i[0x25C8/4] == 1)) {
            if (input_scale < 1.0f) {
                input_scale = 1.0f;
            }
        }
        if (((Hero *)hero)->f[0x2838/4] > 0.15f) {
            min_scale = 0.35f;
            if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
                min_scale = 0.4f;
            }
            if (input_scale < min_scale) {
                input_scale = min_scale;
            }
        }
        if ((((Hero *)hero)->u[0x25C4/4] != 0x34) || !(hero_pad->i[0x1A0/4] & 0xA)) {
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * input_scale;
        }
        }
        if (timer_tick((s32)(hero + 0x9B0)) != 0) {
            Hero *ratchet = (Hero *)hero;
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)point);
            (*(u128_t*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)point, (V4 *)point, (V4 *)offset_vec);
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            particle_spawn_bubble((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) rand_below(100) < 40.0f) {
                bubble_wait_min = 3;
                bubble_wait_max = 9;
            } else {
                bubble_wait_min = 0x21;
                bubble_wait_max = 0x4B;
            }
            ratchet->i[0x9B0/4] = rand_int(bubble_wait_min, bubble_wait_max);
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x34) {
            if (timer_tick_short((s32) (hero + 0x9B8)) != 0) {
                back_moby = ((Hero *)hero)->ptr[0x12F0/4];
                if (back_moby != 0) {
                    if (*(s16 *)((u8 *)back_moby + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            moby_point_position((s32) back_moby, i % 2, (s32)point);
                            (*(u128_t*)offset_vec) = 0;
                            offset_vec[0] = -0.15f;
                            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)point, (V4 *)point, (V4 *)offset_vec);
                            point[0] += rand_range(0.0f, 0.03f);
                            point[1] += rand_range(0.0f, 0.03f);
                            point[2] += rand_range(0.0f, 0.03f);
                            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
                            vec_add_dir_from_angles((s32)work_vec, (s32)work_vec, -0.015000001f, ((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x94/4]);
                            ((Hero *)hero)->h[0x9B8/2] = (0.14000002f - ((Hero *)hero)->f[0x1B4/4]) / 0.14000002f * 4.0f;
                            particle_spawn_bubble((s32)point, (s32)work_vec, rand_range(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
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
        move_pitch = angle_add(-((Hero *)hero)->f[0x94/4], 0.0f);
        swim_state = ((Hero *)hero)->u[0x25C4/4];
        if (swim_state == 0x34) {
            dir_from_angles((s32)hero + 0xF0, ((Hero *)hero)->f[0x1B4/4], ((Hero *)hero)->f[0x98/4], move_pitch);
        } else if (swim_state == 0x32) {
            stroke_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.0f;
            if ((((Hero *)hero)->i[0x25D0/4] == 0x34) && (((Hero *)hero)->i[0x1B8/4] < 0xC) && (stroke_speed < 0.09f)) {
                stroke_speed = 0.09f;
            }
            dir_from_angles((s32)(hero + 0xF0), stroke_speed, ((Hero *)hero)->f[0x98/4], move_pitch);
        } else if (swim_state == 0x33) {
            swim_speed = vec_length((s32) (hero + 0x160));
            if (((Hero *)hero)->i[0x25D0/4] == 0x34) {
                approach_float((s32) &swim_speed, 0.0f, 0.0032000002f);
            } else {
                approach_float((s32) &swim_speed, 0.0f, 0.0016000001f);
            }
            vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), swim_speed);
            *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        }
        hero_wall_slide(0);
        roll_target = ((Hero *)hero)->f[0x9AC/4] * fast_cos(move_pitch) * -7.0f;
        angle_spring((s32) (hero + 0x90), roll_target, (s32) (hero + 0x9A4), 0.007f, 0.17f, 0.024434611f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 joint_pitch = pitch_change * 47.0f;
        f32 joint_pitch_2;
        f32 joint_roll;
        ((Hero *)hero_joint_springs)->f[0x114/4] = joint_pitch;
        ((Hero *)hero_joint_springs)->f[0x118/4] = roll_target * 1.5f;
        ((Hero *)hero_joint_springs)->f[0x110/4] = roll_target * 1.4f;
        if (joint_pitch > 0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = 0.87266463f;
        } else if (joint_pitch < -0.87266463f) {
            ((Hero *)hero_joint_springs)->f[0x114/4] = -0.87266463f;
        }
        joint_pitch_2 = pitch_change * 40.0f;
        joint_roll = roll_target * 1.1f;
        ((Hero *)hero_joint_springs)->f[0x364/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x368/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x324/4] = joint_pitch_2;
        ((Hero *)hero_joint_springs)->f[0x328/4] = joint_roll;
        ((Hero *)hero_joint_springs)->f[0x414/4] = 0.03f;
        ((Hero *)hero_joint_springs)->f[0x418/4] = 0.22f;
        ((Hero *)hero_joint_springs)->f[0x3D4/4] = joint_pitch_2;
        ((Hero *)hero_joint_springs)->f[0x3D8/4] = joint_roll;
        }
        }
        break;
    case 0x78:
        {
        s32 effect_strength;
        effect_strength = 0xA - (((Hero *)hero)->i[0x1B8/4] / 3);
        hero_spawn_motion_particles((effect_strength >= 9) ? 8 : effect_strength, 0, 0);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_slide(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        ((Hero *)hero)->f[0xF8/4] = 0.0f;
        func_L01_0040E728((s32)hero + 0xF0, (s32)hero + 0xF0, vec_length_xy((s32)hero + 0xF0) * 0.90400004f);
        hero_wall_slide(0);
        hero_surface_float();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 swim_speed_now;
        s32 hit_frames;
        swim_speed_now = vec_length((s32)(hero + 0x160));
        approach_float((s32)&swim_speed_now, 0.0f, 0.0016000001f);
        vec_set_length((s32)(hero + 0x160), (s32)(hero + 0x160), swim_speed_now);
        *(u128_t *)(&((Hero *)hero)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero)->q[0x160/16]);
        if (timer_tick((s32)(hero + 0x9B0)) == 2) {
            moby_point_position((s32) ((Hero *)hero)->ptr[0x25C0/4], 4, (s32)point);
            (*(u128_t*)offset_vec) = 0;
            offset_vec[0] = 0.4f;
            vec_rotate_by_matrix((s32)offset_vec, (s32)offset_vec, (s32) (((Hero *)hero)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)point, (V4 *)point, (V4 *)offset_vec);
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)hero)->q[0x110/16]);
            vec_set_length((s32)offset_vec, (s32)offset_vec, 0.030000001f);
            vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)offset_vec);
            work_vec[2] += 0.040000003f;
            particle_spawn_bubble((s32)point, (s32)work_vec, 25200.0f, -1.0f, 0x88A0A0A0);
            hit_frames = ((Hero *)hero)->i[0x1B8/4];
            if (hit_frames < 0x21) {
                ((Hero *)hero)->i[0x9B0/4] = rand_int(2, 4) + (((Hero *)hero)->i[0x1B8/4] / 5);
            } else if (hit_frames >= 0x3B) {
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
        s32 splash_level;
        f32 surface_speed;
        f32 surface_frame;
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
            splash_level = ((Hero *)hero)->h[0x9CA/2] >> 3;
            hero_spawn_motion_particles((splash_level >= 7) ? 6 : splash_level, 0, 0);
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
            surface_speed = ((Hero *)hero)->f[0x1B4/4] * anim_table_over_step((s32)swim_stroke_speed_table, 0x1E) * 5.5f;
            ((Hero *)hero)->f[0xF0/4] = fast_cos(((Hero *)hero)->f[0x98/4]) * surface_speed;
            {
            f32 velocity_y = fast_sin(((Hero *)hero)->f[0x98/4]) * surface_speed;
            ((Hero *)hero)->f[0xF8/4] = 0.0f;
            ((Hero *)hero)->f[0xF4/4] = velocity_y;
            }
        } else {
            ((Hero *)hero)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(hero + 0xF0));
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x35) && (((Hero *)hero)->i[0xC0C/4] == 0)) {
            surface_frame = ((Hero *)hero)->f[0xC18/4];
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
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_anim_table_aquatos[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        hit = 0;
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero)->b[0x1478] != 0) || (((Hero *)hero)->b[0x1477] != 0) || (((Hero *)hero)->b[0x147D] != 0) || (((Hero *)hero)->f[0x33C/4] > 4.0f)) {
            hit = 1;
        }
        if (((Hero *)hero)->i[0xBC4/4] != 0) {
            vec_sub_ab((V4 *)point, (V4 *)(((Hero *)hero)->i[0xBC4/4] + 0x10), (V4 *)(hero + 0x80));
            target_distance = hero_frame_length_xy((s32)point);
            if (((target_distance > 2.0f) && (target_distance < 5.0f)) || (hit != 0)) {
                ((Hero *)hero)->f[0x1B0/4] = 0.09f;
            }
            hero_approach_speed(0.010000001f, 0.010000001f);
            vec_set_length((s32)work_vec, (s32)hero, ((Hero *)hero)->f[0x1B4/4]);
            hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0f);
            vec_add_ab((V4 *)(hero + 0xF0), (V4 *)(hero + 0xF0), (V4 *)work_vec);
        } else {
            if ((hit != 0) && (((Hero *)hero)->i[0x1B8/4] < 0x3A)) {
                ((Hero *)hero)->f[0x1B0/4] = 0.09f;
            }
            hero_approach_speed(0.006f, 0.006f);
            hero_frame_set_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), ((Hero *)hero)->f[0x1B4/4]);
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
            *(u128_t *)(point) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
            hero_raise_along_up((s32)point, (s32)point, -0.5f);
            vec_set_length((s32)work_vec, (s32)hero, 2.0f);
            damage_info_fill((s32)damage_record, (s32)((Hero *)hero)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)work_vec);
            damage_record[3] = 5627.925f;
            (*(u8*)((u8*)side_vec+9)) = 1;
            (*(u16*)((u8*)side_vec+10)) = 0x47;
            (*(u8*)((u8*)side_vec+8)) = 0;
            ball_damage((s32)point, 0x10, 0.4f, (s32)((Hero *)hero)->ptr[0x25C0/4], (s32)damage_record);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            ((Hero *)hero)->h[0x1FA/2] = 0x2A;
            if (wrench_pickup_long_range[0] != 0) {
                ((Hero *)camera_position)->i[0x2C/4] = 0;
                ((Hero *)camera_position)->i[0x48/4] = 0x19;
                ((Hero *)hero)->h[0x224/2] = 0x1D;
                ((Hero *)camera_position)->f[0x40/4] = 0.1f;
            }
        }
        push_frames = 0xC;
        attack_frames = ((Hero *)hero)->i[0x1B8/4];
        if (attack_frames < 7) {
            up_speed_now = hero_up_component((s32)(hero + 0xF0));
            up_speed = up_speed_now;
            approach_float((s32)&up_speed, rise_speed, 0.060000002f);
            hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), up_speed);
        } else if (attack_frames > push_frames) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.052f);
            if (hero_up_component((s32)(hero + 0xF0)) < 0.0f) {
                ((Hero *)hero)->f[0xBE0/4] = 1.0f;
            }
            max_fall_speed = -0.74000007f;
            if (level_custom_gravity != 0) {
                max_fall_speed = -1.4000001f;
            }
            if (hero_up_component((s32)(hero + 0xF0)) < max_fall_speed) {
                hero_set_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0), max_fall_speed);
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
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_anim_table_aquatos[((Hero *)hero)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        go = (((Hero *)hero)->i[0x25D0/4] == 1) && (((Hero *)hero)->i[0x25D8/4] >= 0x12);
        if (go == 0) {
            if ((((Hero *)hero)->i[0xBC8/4] != 0) || (((Hero *)hero)->i[0xBC4/4] != 0)) {
                near = 0;
                if (((Hero *)hero)->b[0x25F4] != 0) {
                    yaw_diff = hero_frame_yaw((s32)(hero + 0xBA0), 0);
                    turn_angle = hero_frame_yaw((s32)(hero + 0xBA0), 1);
                } else {
                    yaw_diff = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                    turn_angle = angle_sub_directed(1, ((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
                }
                if (turn_angle < 4.363323f) {
                    near = 1;
                }
                if (yaw_diff > 0.0f) {
                    ((Hero *)hero)->f[0xC00/4] = 1.0f / (turn_angle + 1.0f);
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
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)hero)->ptr[0x25C0/4] + 0x43) == 0x1A) && (anim_frame_crossed(33.0f) != 0) && (((Hero *)hero)->u[0x25C4/4] == 0x15)) {
            hand_item = ((Hero *)hero)->i[0x1228/4];
            if ((hand_item == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw();
            } else if ((hand_item == 0x7F) && (((Hero *)hero)->i[0x1228/4] == hand_item) && (ammo_get(-1) == 0)) {
                hero_change_state_aquatos(0, 1);
            } else {
                wrench_throw();
            }
        }
        hero_approach_speed(0.014800001f, 0.0112000005f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero + 0xF0), (s32)hero + 0x130, 0.010000001f);
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        }
        break;
    /* Wrench combo: the attack table row sets how far and when each swing lunges. */
    case 0x13:
        {
        Rec2C *strike_row;
        s32 target_moby;
        f32 target_gap;
        f32 lunge_window;
        f32 reach;
        f32 max_lunge;
        f32 lunge_scale;
        f32 aim_yaw_diff;
        f32 reach_error;
        s32 auto_aim;
        if ((((Hero *)hero)->i[0xC0C/4] != 0) || (((Hero *)hero)->f[0xC18/4] < (f32) hero_attack_anim_table_aquatos[((Hero *)hero)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)hero)->c[0x1219] = 2;
        }
        target_moby = ((Hero *)hero)->i[0xBC4/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        strike_row = &hero_attack_anim_table_aquatos[((Hero *)hero)->h[0xBDC/2]];
        if ((target_moby != 0) && (((Hero *)hero)->i[0x1B8/4] < 3)) {
            target_gap = vec_distance_xy(target_moby + 0x10, (s32)hero + 0x80);
            if (level_custom_gravity != 0) {
                target_gap = vec_distance(((Hero *)hero)->i[0xBC4/4] + 0x10, (s32)hero + 0x80);
            }
            target_gap = target_gap - 0.5f;
            if (target_gap < 0.0f) {
                target_gap = 0.0f;
            }
            if (strike_row->w[1] == 0) {
                reach = 0.75f;
                lunge_window = 0.8f;
                max_lunge = 4.0f;
            } else if (strike_row->w[1] == 1) {
                reach = 0.6f;
                lunge_window = 1.7f;
                max_lunge = 4.0f;
            } else {
                reach = 1.3f;
                lunge_window = 1.7f;
                max_lunge = 1.9f;
            }
            if (((Hero *)hero)->i[0x234/4] != 0) {
                lunge_window *= 3.0f;
            }
            reach_error = target_gap - reach;
            if (fabs_asm(reach_error) < lunge_window + 3.0f) {
                lunge_scale = reach_error / 0.9f;
                if (lunge_scale > max_lunge) {
                    lunge_scale = max_lunge;
                }
                if (((Hero *)hero)->i[0x234/4] != 0) {
                    lunge_scale *= 2.5f;
                }
                if (lunge_scale > 1.0f) {
                    ((Hero *)hero)->f[0xBD4/4] = lunge_scale;
                }
            }
        }
        switch (strike_row->w[1]) {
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
                aim_yaw_diff = hero_frame_yaw((s32)hero + 0xBA0, 0);
            } else {
                aim_yaw_diff = angle_sub(((Hero *)hero)->f[0xBCC/4], ((Hero *)hero)->f[0x98/4]);
            }
            lunge_scale = fabs_asm(aim_yaw_diff);
            if ((strike_row->w[1] == 1) && (aim_yaw_diff > 0.0f)) {
                ((Hero *)hero)->f[0xC00/4] = 1.0f / (lunge_scale + 1.0f);
            }
            ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero)->q[0xBA0/16]);
            hero_turn_towards(0, 0.072000004f, 0.28800002f, 0.3385939f);
        } else {
            auto_aim = 1;
            if ((strike_row->w[1] == 1) && (((Hero *)hero)->i[0xC0C/4] == 0) && (((Hero *)hero)->f[0xC18/4] > 7.0f)) {
                auto_aim = 0;
            }
            if (auto_aim != 0) {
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
        if ((((Hero *)hero)->b[0x1476] != 0) && (((Hero *)hero)->f[0x2848/4] < 0.25f)) {
            splashing = 1;
        }
        if ((((Hero *)hero)->b[0x25EA] != 0) || (splashing != 0)) {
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
            (*(u128_t*)point) = ((Hero *)hero)->q[0x9E0/16];
            slope_speed_target = ((Hero *)hero)->f[0x1B0/4] + hero_forward_dot((s32)point);
            ((Hero *)hero)->f[0x1B0/4] = slope_speed_target;
            if (slope_speed_target < 0.014f) {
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
            speed_cap = 0.12340001f - fabs_asm(((Hero *)hero)->f[0x1A8/4]) * 0.11000001f / 3.1415927f;
            if (speed_cap < 0.0f) {
                speed_cap = 0.0f;
            }
            if (speed_cap < ((Hero *)hero)->f[0x1B0/4]) {
                ((Hero *)hero)->f[0x1B0/4] = speed_cap;
            }
        }
        walk_accel = accel_scale * 0.014800001f;
        walk_brake = 0.012f;
        if (((Hero *)hero)->b[0x3EF] != 0) {
            skid_factor = 2.6179938f - ((Hero *)hero)->f[0x1A8/4];
            if (skid_factor > 1.0f) {
                skid_factor = 1.0f;
            }
            if (skid_factor < 0.2f) {
                skid_factor = 0.2f;
            }
            walk_brake = 0.0068000006f;
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * skid_factor;
        }
        turn_left_size = fabs_asm(((Hero *)hero)->f[0x1A8/4]);
        if ((((Hero *)hero)->f[0x2838/4] < 0.75f) && (turn_left_size > 0.61086524f)) {
            turn_factor = 1.0f - turn_left_size * 0.4f;
            if (turn_factor < 0.0f) {
                turn_factor = 0.0f;
            }
            ((Hero *)hero)->f[0x1B0/4] = ((Hero *)hero)->f[0x1B0/4] * turn_factor;
        }
        hero_approach_speed(walk_accel, walk_brake);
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
        hero_wall_slide(0);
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
        s32 state_time;
        s32 ramp_frames;
        s32 touched_count;
        s32 i80;
        f32 lean;
        hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.23000002f;
        hero_stick_ease((s32)point, (s32) (hero + 0x970), 0.24480002f);
        tilt = ((Hero *)hero)->f[0x2838/4] * 0.024434611f * point[0];
        if ((level_custom_gravity == 0) && (((Hero *)hero)->i[0x1B8/4] < 0x32)) {
            ((Hero *)hero)->f[0x1B0/4] = 0.6f;
        }
        state_time = ((Hero *)hero)->i[0x1B8/4];
        ramp_frames = 0x2A;
        if (state_time < ramp_frames) {
            tilt *= (f32)state_time / (f32)ramp_frames;
        }
        if ((state_time >= 0x12) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)hero)->i[0x984/4] = 1;
        }
        if (((Hero *)hero)->f[0x2838/4] > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.040000003f, 0.006f);
        hero_velocity_along(99999.0f);
        if (level_custom_gravity != 0) {
            *(u128_t *)(work_vec) = *(u128_t *)(&((Hero *)hero)->q[0x2F0/16]);
            hero_raise_along_up((s32)work_vec, (s32)work_vec, 0.17f);
            vec_spring((s32) (hero + 0x80), (s32)work_vec, (s32) (hero + 0x980), 0.057600003f, 0.43200004f, 0.15f);
        } else {
            game_spring((s32) (hero + 0x88), (s32) (hero + 0x980), ((Hero *)hero)->f[0x338/4] + 0.17f, 0.057600003f, 0.43200004f, 0.15f);
        }
        vec_scale((s32)work_vec, (s32)(hero + 0x110), 3.0f);
        vec_add_ab((V4 *)work_vec, (V4 *)work_vec, (V4 *)(hero + 0xE0));
        touched_count = ball_damage((s32)work_vec, 0, 0.57f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        if (touched_count != 0) {
            vec_scale((s32)offset_vec, (s32)(hero + 0x110), 7.0f);
            for (i80 = 0; i80 < touched_count; i80++) {
                if (moby_is_class_500_to_540(((s32 *)ball_touched_mobys)[i80]) != 0) {
                    damage_queue_add(((s32 *)ball_touched_mobys)[i80], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32) (hero + 0x80), (s32)offset_vec, 1.0f);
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
    /* Probably the ledge shimmy left and right: the step is taken sideways along the ledge, and
       only if a ledge is found there too. */
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)hang_to_lip, (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->u[0x25C4/4] == 0x19) {
            vec3_cross((s32)side_vec, (s32)hero + 0x2E0, (s32)hang_to_lip);
        } else {
            vec3_cross((s32)side_vec, (s32)hang_to_lip, (s32)hero + 0x2E0);
        }
        vec_set_length((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((V4 *)side_point, (V4 *)(hero + 0x80), (V4 *)side_vec);
        if (hero_detect_ledge((s32)hero + 0x80, (s32)hero + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)side_point, (s32)hero + 0x90, (s32)point) != 0) {
            vec_sub_ba((V4 *)(hero + 0xF0), (V4 *)point, (V4 *)(hero + 0x80));
            vec_set_length((s32)hero + 0xF0, (s32)hero + 0xF0, hero_shimmy_19_step_table_aquatos[(s32)((Hero *)hero)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        hero_walk_target();
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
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
    /* Glide: a spring pulls the up speed towards a steady sink rate. */
    case 0x8:
        {
        f32 glide_speed;
        f32 sink_ratio;
        f32 sink_override;
        f32 glide_up_speed;
        if (hero_item_in_slot(3) == 2) {
            s32 heli_sound_slot = ((Hero *)hero)->i[0x279C/4];
            if (heli_sound_slot != -1) {
                u8 *sound_entry = (u8 *)sound_slots_base + (heli_sound_slot << 7);
                if ((*(void **)(sound_entry + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(sound_entry + 0xD0) != 0)) {
                    sound_stop(heli_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x279C/4] = -1;
            hero_loop_sound_start(3, (s32) ((Hero *)hero)->ptr[0x25C0/4], 2);
        } else {
            s32 pack_sound_slot = ((Hero *)hero)->i[0x2798/4];
            if (pack_sound_slot != -1) {
                u8 *sound_entry = (u8 *)sound_slots_base + (pack_sound_slot << 7);
                if ((*(void **)(sound_entry + 0xDC) == ((Hero *)hero)->ptr[0x25C0/4]) && (*(u8 *)(sound_entry + 0xD0) != 0)) {
                    sound_stop(pack_sound_slot);
                }
            }
            ((Hero *)hero)->i[0x2798/4] = -1;
            hero_loop_sound_start(4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0xD);
        }
        glide_speed = 0.060000002f;
        if (((Hero *)hero)->i[0x1318/4] == 3) {
            glide_speed = 0.10000001f;
        }
        sink_override = ((Hero *)hero)->f[0x284C/4];
        sink_ratio = 0.72f;
        if (sink_override != 0.0f) {
            sink_ratio = sink_override;
        }
        glide_up_speed = hero_up_component((s32)hero + 0xF0);
        hero_stick_move(glide_speed, 0);
        hero_turn_towards(0, 0.036000002f, 0.43200004f, 0.25132743f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_body_twist();
        hero_remove_up_component((s32)hero + 0xF0, (s32)hero + 0xF0);
        game_spring((s32)&glide_up_speed, (s32)hero + 0xA18, -glide_speed * sink_ratio, 0.036000002f, 0.43200004f, 0.34000003f);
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
        s32 jump_push_frames;
        s32 jump_frames;
        s32 jump_state;
        f32 saved_speed;
        f32 water_jump_frame;
        f32 horizontal_speed;
        s32 hit_count;
        s32 i7;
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
            water_jump_frame = ((Hero *)hero)->f[0xC18/4];
            if ((water_jump_frame >= 4.0f) && (water_jump_frame <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        jump_push_frames = ((Hero *)hero)->h[0x47C/2];
        jump_frames = ((Hero *)hero)->i[0x1B8/4];
        if (jump_frames == jump_push_frames) {
            *(u128_t *)(&((Hero *)hero)->q[0x430/16]) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
        }
        if ((((Hero *)hero)->b[0x46C] != 0) || ((jump_frames < jump_push_frames) && (jump_state = ((Hero *)hero)->u[0x25C4/4], (jump_state != 0xB)) && (jump_state != 0x10) && (jump_state != 0xC) && (jump_state != 0x11) && (jump_state != 0x1B) && (jump_state != 0x48))) {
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
                s32 run_jump_frames = ((Hero *)hero)->i[0x1B8/4];
                if (run_jump_frames < (((Hero *)hero)->h[0x47C/2] + 3)) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) run_jump_frames * 0.0064000003f);
                }
            }
            if (((Hero *)hero)->u[0x25C4/4] == 0xA) {
                s32 long_jump_frames = ((Hero *)hero)->i[0x1B8/4];
                if (long_jump_frames < 0x1C) {
                    hero_offset_forward((s32)(hero + 0xF0), (s32)(hero + 0xF0), (f32) long_jump_frames * 0.021200001f);
                }
            }
            if ((((Hero *)hero)->i[0x1B8/4] < 8) && (((Hero *)hero)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(point) = *(u128_t *)(&((Hero *)hero)->q[0x80/16]);
                hero_offset_up((s32)point, (s32)point, 0.5f);
                hero_offset_forward((s32)work_vec, (s32)point, 0.95f);
                if (coll_line((s32)point, (s32)work_vec, 4, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)hero)->h[0x4F4/2] = 1;
                }
            }
        } else {
            hero_l08_state_movement();
            if (((Hero *)hero)->u[0x25C4/4] == 0x12) {
                horizontal_speed = vec_length_xy((s32)(hero + 0xF0));
                if (horizontal_speed > 0.07400001f) {
                    horizontal_speed = 0.07400001f;
                }
                set_vector_length_xy((s32)(hero + 0xF0), (s32)(hero + 0xF0), horizontal_speed);
            }
        }
        {
        f32 a338 = ((Hero *)hero)->f[0x338/4];
        f32 a460 = ((Hero *)hero)->f[0x460/4];
        if (a460 < a338) {
            f32 n460 = a460 + 0.120000005f;
            ((Hero *)hero)->f[0x460/4] = n460;
            if (a338 < n460) {
                ((Hero *)hero)->f[0x460/4] = a338;
            }
        }
        }
        {
        f32 pos_z = ((Hero *)hero)->f[0x88/4];
        if (pos_z < ((Hero *)hero)->f[0x460/4]) {
            ((Hero *)hero)->f[0x460/4] = pos_z;
        }
        }
        if ((((Hero *)hero)->h[0x47C/2] < ((Hero *)hero)->i[0x1B8/4]) && (hero_up_component((s32)(hero + 0xF0)) < 0.001f) && ((((Hero *)hero)->b[0x46D] == 0) || (((Hero *)hero)->i[0x1B8/4] > ((Hero *)hero)->i[0x404/4])) && ((((Hero *)hero)->u[0x25C4/4] != 0xE) || (((Hero *)hero)->i[0x1B8/4] >= 0xF))) {
            f32 apex_gravity = ((Hero *)hero)->f[0x428/4];
            ((Hero *)hero)->b[0x46E] = 1;
            if (apex_gravity != 0.0f) {
                ((Hero *)hero)->f[0x4F0/4] = apex_gravity;
            }
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_body_twist();
        }
        if (((Hero *)hero)->b[0x25E4] == 1) {
            hero_body_twist_clank();
        }
        jump_state = ((Hero *)hero)->u[0x25C4/4];
        if ((jump_state == 0x10) || (jump_state == 0xD)) {
            if (camera_setting[0] != 2) {
                update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xB) ? 0 : 2);
            }
        }
        if (((Hero *)hero)->u[0x25C4/4] == 0x86) {
            update_moby_transform_history((s32)(hero + 0x1B90), (((Hero *)hero)->i[0x1B8/4] < 0xC) ? 0 : 2);
        }
        if ((((Hero *)hero)->u[0x25C4/4] == 0x10) && (((Hero *)hero)->i[0x1B8/4] >= 8) && (((Hero *)hero)->f[0xC18/4] < 28.0f)) {
            hero_point_local((s32)point, 1, 0.8f, 0.0f, 0.3f);
            hit_count = ball_damage((s32)point, 0, 0.9f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
            if (hit_count != 0) {
                vec_scale((s32)work_vec, (s32)hero + 0x110, 7.0f);
                for (i7 = 0; i7 < hit_count; i7++) {
                    if (moby_is_class_500_to_540(((s32 *)ball_touched_mobys)[i7]) != 0) {
                        damage_queue_add(((s32 *)ball_touched_mobys)[i7], (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0x80, (s32)work_vec, 1.0f);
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
        knockback_speed = hero_frame_length_xy((s32)(hero + 0xF0));
        knockback_decel = 0.0016000001f;
        if ((((Hero *)hero)->h[0x36E/2] == 0) && (((Hero *)hero)->i[0x1B8/4] >= 9)) {
            knockback_decel = 0.004f;
        }
        knockback_speed = knockback_speed - knockback_decel;
        if (knockback_speed < 0.0f) {
            knockback_speed = 0.0f;
        }
        if (((Hero *)hero)->b[0x1479] != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)hero + 0xF0, (s32)hero + 0xF0, knockback_speed);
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
        f32 goal_distance;
        f32 goal_accel_scale;
        s32 near_count;
        s32 i66;
        void *near_moby;
        vec_sub_ab((V4 *)point, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(point[0], point[1]);
        if (level_custom_gravity != 0) {
            goal_distance = vec_length((s32)point);
        } else {
            goal_distance = vec_length_xy((s32)point);
        }
        if (goal_distance > 0.3f) {
            if (level_custom_gravity != 0) {
                Hero *hero_gravity = (Hero *)hero;
                hero_gravity->f[0x2838/4] = 1.0f;
                *(u128_t *)(&hero_gravity->q[0x190/16]) = *(u128_t *)(&hero_gravity->q[0x1B60/16]);
                hero_gravity->f[0x1B0/4] = goal_distance;
                if (goal_distance < hero_walk_tunables[2]) {
                    hero_gravity->f[0x1B0/4] = hero_walk_tunables[1] * 0.020000001f;
                } else {
                    hero_gravity->f[0x1B0/4] = hero_walk_tunables[5] * 0.020000001f;
                }
            } else {
                Hero *hero_flat = (Hero *)hero;
                hero_flat->f[0x2838/4] = 1.0f;
                hero_flat->f[0x1A0/4] = fast_atan2(point[0], point[1]);
                hero_flat->f[0x1B0/4] = goal_distance;
                if (goal_distance < hero_walk_tunables[2]) {
                    hero_flat->f[0x1B0/4] = hero_walk_tunables[1] * 0.020000001f;
                } else {
                    hero_flat->f[0x1B0/4] = hero_walk_tunables[5] * 0.020000001f;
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
        goal_accel_scale = 1.0f;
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
        hero_approach_speed(goal_accel_scale * 0.014800001f, 0.012f);
        if (level_custom_gravity != 0) {
            hero_velocity_set_direction((s32)(hero + 0x190));
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero)->b[0x25E4] == 0) {
            hero_wall_slide(0);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        *(u128_t *)work_vec = *(u128_t *)(&((Hero *)hero)->q[0xE0/16]);
        near_count = ball_damage((s32)work_vec, 0, ((Hero *)hero)->f[0x284/4] + 0.2f, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0);
        for (i66 = 0; i66 < near_count; i66++) {
            near_moby = ((void **)ball_touched_mobys)[i66];
            if ((near_moby != 0) && (*(s16 *)((u8 *)near_moby + 0xAA) == 0xCB)) {
                damage_queue_add((s32)near_moby, (s32) ((Hero *)hero)->ptr[0x25C0/4], 0x10000, (s32)hero + 0xE0, (s32)spark_zero_velocity, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)point, (V4 *)(hero + 0x1B40), (V4 *)(hero + 0x80));
        if (vec3_dot((s32)point, (s32)(hero + 0x160)) < 0.0f) {
            qzero((V4 *)(hero + 0x160));
        }
        qzero((V4 *)(hero + 0xF0));
        hero_decay_residual(0.0108f);
        hero_wall_slide(0);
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
            hero_wall_slide(0);
        }
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x110, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.00504f);
        qzero((V4 *)(hero + 0xF0));
        hero_wall_slide(0);
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.010000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0xF0, 0.0216f);
        }
        break;
    case 0x4D:
        {
        Rec2C *move_row;
        s32 lunge_target;
        f32 lunge_distance;
        s32 hand_point;
        f32 lunge_speed;
        lunge_target = ((Hero *)hero)->i[0xBC4/4];
        move_row = &hero_attack_anim_table_aquatos[((Hero *)hero)->h[0xBDC/2]];
        ((Hero *)hero)->f[0x1B0/4] = 0.0f;
        lunge_speed = 0.09f;
        if (lunge_target != 0) {
            lunge_distance = vec_distance_xy((s32)hero + 0x80, lunge_target + 0x10);
            if (lunge_distance > 1.1f) {
                lunge_speed = 0.15f;
            }
            if (lunge_distance > 0.7f) {
                lunge_speed = 0.11400001f;
            }
        }
        if (move_row->w[1] == 0) {
            if (((Hero *)hero)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero)->f[0x1B0/4] = lunge_speed;
            }
        } else if (move_row->w[1] == 1) {
            if (((Hero *)hero)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero)->f[0x1B0/4] = lunge_speed;
            }
        }
        if ((((Hero *)hero)->i[0xC0C/4] == 0) && ((f32)move_row->w[7] <= ((Hero *)hero)->f[0xC18/4]) && (((Hero *)hero)->f[0xC18/4] <= (f32)move_row->w[8])) {
            hand_point = 2;
            if (move_row->w[1] == 1) {
                hand_point = 0;
            }
            moby_point_position((s32)((Hero *)hero)->ptr[0x25C0/4], hand_point, (s32)work_vec);
            moby_point_position((s32)((Hero *)hero)->ptr[0x25C0/4], hand_point | 1, (s32)offset_vec);
            vec_add_ab((V4 *)point, (V4 *)work_vec, (V4 *)offset_vec);
            vec_scale((s32)point, (s32)point, 0.5f);
            ball_damage_pushed((s32)((Hero *)hero)->ptr[0x25C0/4], 0.25f, (s32)point, 0x10000, 1.0f, 1.0f, 0, 1, 0);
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
        hero_stick_move(0.040000003f, 0);
        hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.19896755f);
        hero_approach_speed(0.006f, 0.0028000001f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)(hero + 0xF0), (s32)(hero + 0xF0));
        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.028800003f);
        break;
    case 0x4E:
    case 0x7B:
        ((Hero *)hero)->f[0x1A0/4] = ((Hero *)hero)->f[0x34C/4];
        ((Hero *)hero)->f[0x1B0/4] = 0.11000001f;
        hero_velocity_steer(0.010000001f);
        hero_lower_along_up((s32)hero + 0xF0, (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x4F:
        qzero((V4 *)(hero + 0xF0));
        hero_lower_along_up((s32)(hero + 0xF0), (s32)(hero + 0xF0), 0.0048f);
        break;
    case 0x41:
        hero_stick_move(0.06600001f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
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
        f32 turn_cap;
        f32 stick_angle_now;
        f32 skid_speed_cap;
        hero_stick_move(0.06600001f, 0);
        turn_cap = 0.19896755f;
        turn_gain = 0.04752f;
        if (((Hero *)hero)->b[0x3EF] != 0) {
            turn_cap = 0.23387413f;
            turn_gain = 0.053280003f;
        }
        hero_turn_towards(0, turn_gain, 0.21600002f, turn_cap);
        hero_approach_speed(0.014800001f, 0.012f);
        if (((Hero *)hero)->f[0x174/4] < 0.014f) {
            ((Hero *)hero)->b[0x3EC] = 1;
            if ((fabs_asm(((Hero *)hero)->f[0x1A8/4]) > 1.7453293f) && (((Hero *)hero)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero)->b[0x3EF] = 1;
            }
        }
        stick_angle_now = pad_stick_angle_back(0, 0);
        if (angle_between(stick_angle_now, pad_stick_angle_back(2, 0)) > 2.6179938f) {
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
                skid_speed_cap = 0.06600001f - fabs_asm(((Hero *)hero)->f[0x1A8/4]) * 0.080000006f / 3.1415927f;
                if (skid_speed_cap < 0.0f) {
                    skid_speed_cap = 0.0f;
                }
                if (skid_speed_cap < ((Hero *)hero)->f[0x1B0/4]) {
                    ((Hero *)hero)->f[0x1B0/4] = skid_speed_cap;
                }
            }
        }
        if (((Hero *)hero)->b[0x3EC] != 0) {
            hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide(0);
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
        f32 slide_speed;
        slide_speed = vec_length_xy((s32)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            slide_speed *= 0.94f;
        } else {
            slide_speed *= 0.76f;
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
    case 0x49:
    case 0x4A:
        {
        ((Hero *)hero)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(hero + 0x190), (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        ((Hero *)hero)->f[0x1A0/4] = fast_atan2(((Hero *)hero)->f[0x190/4], ((Hero *)hero)->f[0x194/4]);
        hero_turn_towards(0, 0.028800001f, 0.28800002f, 0.09424779f);
        vec_sub_ab((V4 *)hang_to_lip, (V4 *)(hero + 0x510), (V4 *)(hero + 0x500));
        qzero((V4 *)(hero + 0xF0));
        if (((Hero *)hero)->u[0x25C4/4] == 0x49) {
            vec3_cross((s32)side_vec, (s32)hero + 0x2E0, (s32)hang_to_lip);
        } else {
            vec3_cross((s32)side_vec, (s32)hang_to_lip, (s32)hero + 0x2E0);
        }
        vec_set_length((s32)side_vec, (s32)side_vec, 0.2f);
        vec_add_ba((V4 *)side_point, (V4 *)(hero + 0x80), (V4 *)side_vec);
        if (hero_detect_ledge((s32)hero + 0x80, (s32)hero + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge((s32)side_point, (s32)hero + 0x90, (s32)point) != 0) {
            vec_sub_ba((V4 *)(hero + 0xF0), (V4 *)point, (V4 *)(hero + 0x80));
            vec_set_length((s32)hero + 0xF0, (s32)hero + 0xF0, hero_shimmy_49_step_table_aquatos[(s32)((Hero *)hero)->f[0xC18/4]] * 0.5f);
        }
        }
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
        hero_wall_slide(0);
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
        hero_velocity_steer(0.010000001f);
        hero_lower_along_up((s32)(hero + 0xF0), (s32)hero + 0x130, 0.0072000003f);
        break;
    case 0x58:
        qzero((V4 *)(hero + 0xF0));
        break;
    case 0x53:
        hero_stick_move(0.10000001f, 0);
        if (((Hero *)hero)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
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
        f32 turn_amount;
        f32 accel_factor;
        f32 stick_factor;
        turn_amount = angle_between(((Hero *)hero)->f[0x98/4], ((Hero *)hero)->f[0x1A0/4]);
        hero_stick_move(0.10000001f, 0);
        if (((Hero *)hero)->f[0x1B0/4] < 0.055000007f) {
            ((Hero *)hero)->f[0x1B0/4] = 0.055000007f;
        }
        accel_factor = 1.0f;
        accel_factor -= turn_amount * 0.3f;
        stick_factor = ((Hero *)hero)->f[0x2838/4] + 0.35f;
        if (accel_factor < 0.0f) {
            accel_factor = 0.0f;
        }
        hero_turn_towards(0, stick_factor * 0.050400004f, 0.14400001f, stick_factor * 0.16406097f);
        hero_approach_speed(accel_factor * 0.014800001f, 0.012f);
        if ((((Hero *)hero)->b[0x3EC] != 0) && (((Hero *)hero)->h[0x368/2] == 0)) {
            hero_velocity_along(((Hero *)hero)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide(0);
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
        f32 coast_speed;
        coast_speed = vec_length_xy((s32)(hero + 0xF0));
        if (((Hero *)hero)->h[0x36E/2] != 0) {
            coast_speed *= 0.98800004f;
        } else {
            coast_speed *= 0.90400004f;
        }
        func_L01_0040E728((s32)(hero + 0xF0), (s32)(hero + 0xF0), coast_speed);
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
    if (substate_before != ((Hero *)hero)->i[0x25C8/4]) {
        ((Hero *)hero)->i[0x1C0/4] = 0;
    }
    if (sequence_before != (*(u8 *)((u8 *)(body_moby_before) + 0x43))) {
        ((Hero *)hero)->i[0x1C4/4] = 0;
    }
}
/* localdecomp:end func_L08_004D6580 */
