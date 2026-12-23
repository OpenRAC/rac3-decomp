#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004C4318 (src/levels/shared/L30_004C4318.c) */
/* localdecomp:start func_L30_004C05F8 */
/* `hero_update_state_vidcomic_us`: the hero's per-frame state machine on the vidcomic levels (family A2 member,
   7 places, docs/contributing/large-function-families.md): func_L01_004F5E98 plus this level's states 0x9A-0xAE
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
   - the 0x27 group's lean calls `hero_stick_move_vidcomic` (the root's func_L01_004EE850 has no L30 place);
   - `vidcomic_climb_speed_us` is a $gp scalar: extern f32 plus `.extern `vidcomic_climb_speed_us`, 4`;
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
extern Hero *hero_pad_us;
extern u8 item_weapon_rows_us[];
extern ItemDef weapon_table_vidcomic_us[];
extern u8 sound_slots_base_us[];
extern char hero_us[];
extern char hero_intended_velocity_us[];
extern char usage_records_us[];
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
extern u8 D_L30_001E22C0_004C05F8[];
extern u8 D_L30_001E22D8_004C05F8[];
extern u8 D_L30_001ED080_004C05F8[];
extern u8 hero_joint_springs_vidcomic_us[];
extern Rec2C hero_attack_rows_vidcomic_us[];
extern u8 hero_swim_stroke_curve_vidcomic_us[];
extern s32 func_003CE740(s32, s32, s32, s32, s32);
extern s32 func_003CF790(s32, s32, f32, s32, s32);
extern s32 func_00388398(s32);
extern s32 func_003883C8(s32);
extern void hero_decay_residual(f32);
extern void func_003888C8(s32, s32, s32);
extern void func_003886E8(s32, s32, f32);
extern void func_00388758(s32, s32, s32);
extern f32 func_00388770(s32);
extern f32 func_003887A0(s32);
extern f32 func_00388800(s32, s32);
extern f32 func_003887C8(s32, s32);
extern void func_00388830(s32, s32, f32);
extern void func_00388880(s32, s32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern void particle_spawn_fading_puff(s32, s32, f32);
extern void hero_hands_point(s32);
extern f32 rand_range_signed(f32, f32);
extern void particle_spawn_spark_us(s32, s32, s32, f32, f32);
extern s32 spline_nearest(s32, s32, s32, s32, s32, f32, s32, f32, f32);
extern s32 spline_advance(s32, s32, s32, s32, f32, s32);
extern s32 step_index(s32, s32, s32, s32);
extern void hero_sink_smoke(void);
extern void hero_ground_move(void);
extern void *func_003BCFB0(s32, s32);
extern void func_003C26C8(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_00388BF0(s32, s32);
extern void func_00388E78(s32, s32);
extern void func_003888F0(s32, s32, s32);
extern s32 quadratic_solve(f32 *, f32 *, f32, f32, f32);
extern f32 func_00389380(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BDA38(s32, s32, s32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern void damage_info_fill(s32, s32, s32, f32, s32);
extern void damage_queue_add(s32, s32, s32, s32, s32, f32);
extern f32 func_003BEBF8(s32, f32, f32);
extern f32 game_spring(s32, s32, f32, f32, f32, f32);
extern f32 func_L01_00445208_004C05F8(s32, s32, s32, f32, f32, f32);
extern f32 angle_sub_directed(s32, f32, f32);
extern void StepAngleTowardTarget(s32, s32, f32, f32);
extern f32 angle_spring(s32, f32, s32, f32, f32, f32, s32);
extern s32 func_003BF5E0(s32);
extern void func_003BF640(s32, f32);
extern void func_0037E4B8(s32, f32, f32, f32);
extern s32 particle_spawn_bubble_us(s32, s32, f32, f32, s32);
extern void func_0039FB08(s32);
extern void water_grid_disturb(s32, s32, void *, f32, f32, f32, f32);
extern void hero_stick_ease(s32, s32, f32);
extern void hero_anim_rate_to_frame(f32, f32, f32, f32);
extern f32 anim_table_over_step(s32, s32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void hero_wading_ripples(s32, s32);
extern void hero_water_wake(s32, s32);
extern void hero_water_drops(s32, s32);
extern void hero_spawn_motion_particles(s32, s32, s32);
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
extern s32 func_0039E928(s32, s32);
extern void hero_stick_move_vidcomic(f32, s32);
extern void hero_walk_target_us(void);
extern void hero_rotate_by_angles(f32, f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_walk_turn_us(void);
extern void hero_approach_speed(f32, f32);
extern void hero_velocity_along(f32);
extern void hero_velocity_set_direction(s32);
extern void hero_slide_off_steep_surface(void);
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
extern s32 func_L01_00503310(void);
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
extern s32 func_L01_0040C1F8(s32, s32, f32);
extern void update_moby_transform_history(s32, s32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern f32 pad_stick_angle_back(s32, s32);
extern s32 hero_detect_ledge_us(s32, s32, s32);
extern f32 hero_state49_sidestep_frame_speeds_vidcomic_us[];
extern f32 hero_state66_pull_params_vidcomic_us[] __attribute__((section(".sdata")));
extern s32 D_L30_001D66B0_004C05F8[2];
extern f32 func_00388730(s32, s32);
extern void hero_body_twist_us(void);
extern void hero_body_twist_clank_us(void);

extern f32 hero_ledge_shimmy_frame_speeds_vidcomic_us[];
extern s32 hero_l30_idle_sequence(s32);
extern void hero_wall_slide_vidcomic(s32);

extern f32 vidcomic_climb_speed_us;
__asm__(".extern D_L30_001DBC8C, 4");
extern void vidcomic_melee_lunge(void);
extern void vidcomic_melee_hit(void);
extern void vidcomic_hero_overhead_point(s32);
extern void vidcomic_start_swing(void);
extern s32 hero_wall_probe(f32, f32, f32 *);
#include "vu0.h"


/* Runs the hero's per-frame state machine for this level: the shared hero states plus this level's
 * extra states 0x9A-0xAE (movement, jumps, wall and ledge checks, throws, animation). */
void hero_update_state_vidcomic_us(void) {
    f32 v0[4] __attribute__((aligned(16)));
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[16] __attribute__((aligned(16)));
    s32 lim;
    s32 lim2;

    s32 sp114;
    s32 sp118;
    f32 temp_f0;
    f32 var_f12;
    f32 var_f12_4;
    f32 var_f1;
    f32 var_f20;
    s32 temp_a0_3;
    s32 var_a0_2;
    u32 temp_v1;
    u32 temp_v1_3;
    u8 temp_a0_2;
    void* temp_a0_4;
    void* temp_fp;

    sp114 = ((Hero *)hero_us)->i[0x25C8/4];
    temp_fp = ((Hero *)hero_us)->ptr[0x25C0/4];
    sp118 = (s32) (*(u8 *)((u8 *)(temp_fp) + 0x43));
    switch (((Hero *)hero_us)->u[0x25C4/4]) {                              /* switch 1 */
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
        if (((Hero *)hero_us)->b[0x25EA] != 0) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.033333335f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        temp_v1 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((temp_v1 == 1) || (temp_v1 == 0x1D)) {
            if (((Hero *)hero_us)->b[0x25E5] != 0) {
                (*(u128_t*)v0) = 0;
                v0[0] = 1.0f;
                func_003888C8((s32) (((void*)hero_us) + 0x190), (s32)((u128_t*)v0), (s32)&D_L30_001E22D8_004C05F8[0x368]);
                ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)D_L30_001E22D8_004C05F8)->f[0];
                hero_turn_towards(0, 1.0f, 0.0f, 2.9088824f);
                if ((((Hero *)hero_us)->b[0x25EC] != 0) && (((Hero *)hero_us)->i[0x1B8/4] == 120)) {
                    if (((Hero *)usage_records_us)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)usage_records_us)->uh[0xD8/2]++;
                    }
                    lim = (s32)play_time_ticks_us;
                    if (((Hero *)usage_records_us)->u[0xDC/4] < lim) {
                        ((Hero *)usage_records_us)->u[0xDC/4] = lim;
                    }
                    ((Hero *)usage_records_us)->u[0xE0/4] = ((Hero *)usage_records_us)->u[0xE0/4] | (1 << level_current_us) | 0x80000000;
                }
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 3) {
            if (func_L01_00503310() != 0) {
                break;
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 4) {
            if ((((Hero *)hero_us)->f[0x2838/4] > 0.2f) || (temp_a0_2 = (*(u8 *)((u8 *)(((Hero *)hero_us)->ptr[0x25C0/4]) + 0x43)), (temp_a0_2 == 0xE)) || (temp_a0_2 == 0xF)) {
                if (((Hero *)hero_us)->u[0x25C4/4] == 4) {
                    hero_turn_towards(0, 0.002f, 0.07f, 0.1658063f);
                }
                if (fabs_asm(((Hero *)hero_us)->f[0x1A4/4]) > 0.0058177644f) {
                    temp_a0_3 = ((Hero *)hero_us)->f[0x1A4/4] < 0.0f;
                    temp_a0_3 += 0xE;
                    if ((*(u8 *)((u8 *)(((Hero *)hero_us)->ptr[0x25C0/4]) + 0x43)) != temp_a0_3) {
                        hero_anim_set(temp_a0_3, 0, 5.0f);
                    }
                    temp_f0 = fabs_asm(((Hero *)hero_us)->f[0x1A4/4]) / 0.055268764f;
                    ((Hero *)hero_us)->f[0xC00/4] = temp_f0;
                    if (temp_f0 < 0.55f) {
                        ((Hero *)hero_us)->f[0xC00/4] = 0.55f;
                    }
                    if (((Hero *)hero_us)->f[0xC00/4] > 2.5f) {
                        ((Hero *)hero_us)->f[0xC00/4] = 2.5f;
                    }
                } else if (((Hero *)hero_us)->f[0x1A4/4] == 0.0f) {
                    if ((*(u8 *)((u8 *)(((Hero *)hero_us)->ptr[0x25C0/4]) + 0x43)) != 0xD) {
                        hero_anim_set(0xD, 0, 7.0f);
                    }
                }
            }
        }
            temp_v1_3 = ((Hero *)hero_us)->u[0x25C4/4];
            ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
            if (temp_v1_3 == 3) {
                var_f12 = ((Hero *)hero_us)->f[0x17C/4] + 1.0f;
                if (var_f12 > 1.0f) {
                    var_f12 = 1.0f;
                }
                temp_a0_4 = ((Hero *)hero_us)->ptr[0x25C0/4];
                var_f20 = var_f12 * 0.0075000003f;
                ((Hero *)hero_us)->f[0x282C/4] = var_f20;
                if ((*(u8 *)((u8 *)(temp_a0_4) + 0x42)) == (*(u8 *)((u8 *)(temp_a0_4) + 0x43))) {
                    var_f1 = ((Hero *)hero_us)->f[0x174/4] / var_f20;
                    if ((var_f1 > 5.0f) && ((f32) (*(u8 *)((u8 *)(temp_a0_4) + 0x41)) < 5.5f)) {
                        hero_anim_rate_to_frame(13.0f, var_f1, 0.5f, -1.0f);
                        if (((Hero *)hero_us)->f[0xC00/4] > 1.1f) {
                            ((Hero *)hero_us)->f[0xC00/4] = 1.1f;
                        }
                    } else if ((f32) (*(u8 *)((u8 *)(((Hero *)hero_us)->ptr[0x25C0/4]) + 0x41)) > 6.5f) {
                        ((Hero *)hero_us)->f[0xC00/4] = 1.0f;
                    }
                }
            } else if (temp_v1_3 == 4) {
                var_f20 = 0.0075000003f;
                if (((Hero *)hero_us)->b[0x1474] != 0) {
                    var_f20 = 0.00047222225f;
                }
            } else {
                var_f20 = 0.004916667f;
            }
            hero_approach_speed(0.0f, var_f20);
            qzero((V4 *)(hero_us + 0xF0));
            hero_decay_residual(var_f20);
            if ((((Hero *)hero_us)->b[0x1479] != 0) && (gravity_boots_owned_us[0] != 0)) {
                var_a0_2 = (s32)(hero_us + 0xF0);
                if (((Hero *)hero_us)->f[0x33C/4] > 0.2f) {
                    hero_lower_along_up(var_a0_2, var_a0_2 + 0x30, 0.0061111115f);
                } else {
                    hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.015000001f);
                    if (((Hero *)hero_us)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x2F0/16]);
                        ((Hero *)hero_us)->f[0x33C/4] = 0.0f;
                        ((Hero *)hero_us)->h[0x36E/2] = 0;
                    }
                }
            } else {
                hero_wall_slide_vidcomic(0);
                if (((Hero *)hero_us)->h[0x36E/2] == 0) {
                    hero_lower_along_up((s32) ((void*)hero_us) + 0xF0, (s32) ((void*)hero_us) + 0xF0, 0.015000001f);
                } else {
                    hero_lower_along_up((s32) ((void*)hero_us) + 0xF0, (s32) ((void*)hero_us) + 0x130, 0.0069444445f);
                    hero_slide_off_steep_surface();
                }
            }
        break;
    case 0x81:
        if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
            ((Hero *)hero_us)->ptr[0x734/4] = func_003BCFB0(0x52A, 0x80);
            if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
                goto end81;
            }
            *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x10) = ((Hero *)hero_us)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0xF0) = ((Hero *)hero_us)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x34) |= 0x800;
            func_003C26C8(((Hero *)hero_us)->ptr[0x734/4]);
            func_0039FE80(0, 0, ((Hero *)hero_us)->ptr[0x734/4]);
            if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
                goto end81;
            }
        }
        *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) += 5;
        if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0xF0);
        func_003C26C8(((Hero *)hero_us)->ptr[0x734/4]);
    end81:
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), func_003887A0((s32)(hero_us + 0xF0)) * 0.92f);
        hero_surface_float_us();
        break;
    case 0x50:
        if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
            ((Hero *)hero_us)->ptr[0x734/4] = func_003BCFB0(0x52A, 0x80);
            if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
                goto end50;
            }
            *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x2C) *= 0.5f;
            *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x10) = ((Hero *)hero_us)->q[0x80/16];
            *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0xF0) = ((Hero *)hero_us)->q[0x90/16];
            *(s16 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x32) = 0x40;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x31) = 1;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x30) = 0;
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) = 0;
            *(u16 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x34) |= 0x800;
            func_003C26C8(((Hero *)hero_us)->ptr[0x734/4]);
            func_0039FE80(0, 0, ((Hero *)hero_us)->ptr[0x734/4]);
            if (((Hero *)hero_us)->ptr[0x734/4] == 0) {
                goto end50;
            }
        }
        *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) += 5;
        if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) > 0x80) {
            *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x23) = 0x80;
        }
        *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0x10) = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x10);
        *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x734/4] + 0xF0) = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0xF0);
        func_003C26C8(((Hero *)hero_us)->ptr[0x734/4]);
    end50:
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), func_003887A0((s32)(hero_us + 0xF0)) * 0.92f);
        hero_surface_float_us();
        break;
    case 0x32:
    case 0x33:
    case 0x34:
        {
        f32 turn;
        s32 st32;
        f32 spE0;
        f32 m;
        f32 sp;
        f32 h94;
        f32 dh;
        f32 yaw;
        f32 roll;
        s32 a;
        s32 b;
        s32 tA2;
        void *obj;
        s32 i;
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            if (((Hero *)hero_us)->i[0x1B8/4] >= 0x47) {
                (*(u16*)&usage_record_95_count) = 0xFFFF;
            }
            hero_loop_sound_start(5, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0xF);
            rumble_start_id(0x16, 0);
        } else {
            {
            s32 t27A0 = ((Hero *)hero_us)->i[0x27A0/4];
            if (t27A0 != -1) {
                u8 *o = (u8 *)sound_slots_base_us + (t27A0 << 7);
                if (*(void **)(o + 0xDC) == ((Hero *)hero_us)->ptr[0x25C0/4]) {
                    if (*(u8 *)(o + 0xD0) != 0) {
                        func_0039FB08(t27A0);
                    }
                }
            }
            }
            ((Hero *)hero_us)->i[0x27A0/4] = -1;
        }
        if (((Hero *)hero_us)->h[0x9CA/2] != 0) {
            s32 t9CA;
            func_003883C8((s32) (((void*)hero_us) + 0x9CA));
            t9CA = (s32) ((u16) ((Hero *)hero_us)->h[0x9CA/2] << 0x10) >> 0x12;
            hero_spawn_motion_particles((t9CA >= 9) ? 8 : t9CA, 0, 0);
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x32) && (((Hero *)hero_us)->i[0xC0C/4] == 0)) {
            f32 tC18 = ((Hero *)hero_us)->f[0xC18/4];
            if (tC18 > 0.0f) {
                if (tC18 < 10.0f) {
                    hero_spawn_motion_particles(4, 1, 0);
                }
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x33) {
            if (((Hero *)hero_us)->i[0x25D0/4] == 0x34) {
                s32 t1B8 = ((Hero *)hero_us)->i[0x1B8/4];
                if (t1B8 < 0xF) {
                    hero_spawn_motion_particles(((s32) (0x14 - t1B8) / 3) + 1, 1, 0);
                }
            }
        }
        {
        s32 t25C8 = ((Hero *)hero_us)->i[0x25C8/4];
        if (t25C8 == 1) {
            s32 t9A0;
            if (((Hero *)hero_us)->i[0x1B8/4] == t25C8) {
                hero_water_splash_us(3, 0x10, 0);
                if (D_L30_001E0790_004C05F8 != 0) {
                    water_grid_disturb(D_L30_001E0790_004C05F8, D_L30_001E0798_004C05F8, 0, ((Hero *)hero_us)->f[0x80/4], ((Hero *)hero_us)->f[0x84/4], 0.4f, -0.3f);
                }
                ((Hero *)hero_us)->h[0x9CA/2] = 0x46;
            }
            t9A0 = ((Hero *)hero_us)->i[0x9A0/4] + 1;
            ((Hero *)hero_us)->i[0x9A0/4] = t9A0;
            if (t9A0 >= 0x29) {
                ((Hero *)hero_us)->i[0x25C8/4] = 0;
            }
        }
        }
        {
        f32 x128;
        f32 x12C;
        f32 lo9;
        var_f12_4 = 0.0f;
        turn = 0.011635529f;
        if (hero_pad_us->f[0x128/4] < hero_pad_us->f[0x12C/4]) {
            m = hero_pad_us->f[0x12C/4];
        } else {
            m = hero_pad_us->f[0x128/4];
        }
        turn += m * 0.008726647f;
        lo9 = 0.2f;
        if (((hero_pad_us->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)hero_us)->i[0x25C8/4] == 1)) {
            var_f12_4 = hero_pad_us->f[0x12C/4] * 1.5f;
            if (var_f12_4 > 1.0f) {
                var_f12_4 = 1.0f;
            }
            if (var_f12_4 < lo9) {
                var_f12_4 = lo9;
            }
            if (hero_pad_us->i[0x1DC/4] != 0x79) {
                s32 c9C2 = ((Hero *)hero_us)->uh[0x9C2/2] + 1;
                ((Hero *)hero_us)->uh[0x9C0/2] = 0;
                var_f12_4 = (f32) (s16) c9C2 * 0.5f / 20.0f + 0.5f;
                ((Hero *)hero_us)->uh[0x9C2/2] = c9C2;
                if (var_f12_4 > 1.0f) {
                    var_f12_4 = 1.0f;
                }
            }
            if ((((Hero *)hero_us)->i[0x25C8/4] == 1) && (var_f12_4 < 0.35f)) {
                var_f12_4 = 0.35f;
            }
            var_f12_4 = var_f12_4 * 1.3613569f;
        } else if (hero_pad_us->i[0x1A0/4] & 0x40) {
            var_f12_4 = hero_pad_us->f[0x128/4] * 1.5f;
            if (var_f12_4 > 1.0f) {
                var_f12_4 = 1.0f;
            }
            if (var_f12_4 < lo9) {
                var_f12_4 = lo9;
            }
            if (hero_pad_us->i[0x1DC/4] != 0x79) {
                s32 c9C0 = ((Hero *)hero_us)->uh[0x9C0/2] + 1;
                ((Hero *)hero_us)->uh[0x9C2/2] = 0;
                ((Hero *)hero_us)->uh[0x9C0/2] = c9C0;
                var_f12_4 = (f32) (s16) c9C0 * 0.5f / 20.0f + 0.5f;
                if (var_f12_4 > 1.0f) {
                    var_f12_4 = 1.0f;
                }
            }
            var_f12_4 = var_f12_4 * -1.3613569f;
        } else {
            ((Hero *)hero_us)->uh[0x9C0/2] = 0;
            ((Hero *)hero_us)->uh[0x9C2/2] = 0;
        }
        }
        if (hero_pad_us->i[0x1A0/4] & 0x40) {
            ((Hero *)hero_us)->uh[0x9CE/2]++;
            if (hero_pad_us->f[0x128/4] > 0.75f) {
                s32 c9CC = ((Hero *)hero_us)->uh[0x9CC/2] + 1;
                ((Hero *)hero_us)->uh[0x9CC/2] = c9CC;
                if ((s16) c9CC >= 0x5B) {
                    if (((Hero *)usage_records_us)->uh[0x84/2] < 0xFFFF) {
                        ((Hero *)usage_records_us)->uh[0x84/2]++;
                    }
                }
                lim = (s32)play_time_ticks_us;
                if (((Hero *)usage_records_us)->u[0x88/4] < lim) {
                    ((Hero *)usage_records_us)->u[0x88/4] = lim;
                }
                ((Hero *)usage_records_us)->u[0x8C/4] = ((Hero *)usage_records_us)->u[0x8C/4] | (1 << level_current_us) | 0x80000000;
            } else {
                ((Hero *)hero_us)->uh[0x9CC/2] = 0;
            }
        } else {
            ((Hero *)hero_us)->uh[0x9CE/2] = 0;
            ((Hero *)hero_us)->uh[0x9CC/2] = 0;
        }
        if (hero_pad_us->i[0x1A4/4] & 0x40) {
            if ((D_L30_001DF2C0_004C05F8 - ((Hero *)hero_us)->i[0x9D4/4]) < 0x46) {
                ((Hero *)hero_us)->i[0x9D0/4]++;
            }
            ((Hero *)hero_us)->i[0x9D4/4] = D_L30_001DF2C0_004C05F8;
        }
        if (((Hero *)hero_us)->h[0x9CE/2] >= 0x47) {
            ((Hero *)hero_us)->i[0x9D0/4] = 0;
        }
        if (hero_pad_us->i[0x1A0/4] & 0x80) {
            ((Hero *)hero_us)->i[0x9D0/4] = 0;
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x33) {
            var_f12_4 = 0.0f;
        }
        h94 = ((Hero *)hero_us)->f[0x94/4];
        angle_spring((s32) (hero_us + 0x94), var_f12_4, (s32) (hero_us + 0x9A8), 0.015f, 0.2f, turn, 0);
        dh = func_003893C8(((Hero *)hero_us)->f[0x94/4], h94);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_turn_towards(0, 0.007f, 0.08f, 0.08726647f);
        ((Hero *)hero_us)->f[0x9AC/4] = ((Hero *)hero_us)->f[0x1A4/4];
        func_00388398((s32) (hero_us + 0x9B4));
        if (((Hero *)hero_us)->i[0x25C8/4] == 1) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.10000001f;
        } else if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            if (hero_pad_us->i[0x1A0/4] & 0xA) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.116666675f;
            } else {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.04666667f;
            }
        } else {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.050000004f;
        }
        {
        f32 sc;
        f32 lo;
        sc = ((Hero *)hero_us)->f[0x2838/4];
        if ((hero_pad_us->i[0x1A0/4] & 0xC0) || (((Hero *)hero_us)->i[0x25C8/4] == 1)) {
            if (sc < 1.0f) {
                sc = 1.0f;
            }
        }
        if (((Hero *)hero_us)->f[0x2838/4] > 0.15f) {
            lo = 0.35f;
            if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
                lo = 0.4f;
            }
            if (sc < lo) {
                sc = lo;
            }
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] != 0x34) || !(hero_pad_us->i[0x1A0/4] & 0xA)) {
            ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0x1B0/4] * sc;
        }
        }
        if (func_00388398((s32)(hero_us + 0x9B0)) != 0) {
            Hero *h9 = (Hero *)hero_us;
            func_003BDA38((s32) ((Hero *)hero_us)->ptr[0x25C0/4], 4, (s32)v0);
            (*(u128_t*)v20) = 0;
            v20[0] = 0.4f;
            func_003888C8((s32)v20, (s32)v20, (s32) (((Hero *)hero_us)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)v0, (V4 *)v0, (V4 *)v20);
            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x110/16]);
            func_00388830((s32)v20, (s32)v20, 0.025000002f);
            vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)v20);
            v10[2] += 0.033333335f;
            particle_spawn_bubble_us((s32)v0, (s32)v10, 25200.0f, -1.0f, 0x88A0A0A0);
            if ((f32) func_0037E1D8(100) < 40.0f) {
                a = 4;
                b = 11;
            } else {
                a = 0x28;
                b = 0x5A;
            }
            h9->i[0x9B0/4] = func_0037E208(a, b);
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            if (func_003883C8((s32) (hero_us + 0x9B8)) != 0) {
                obj = ((Hero *)hero_us)->ptr[0x12F0/4];
                if (obj != 0) {
                    if (*(s16 *)((u8 *)obj + 0xAA) == 0x261) {
                        for (i = 0; i < 4; i++) {
                            func_003BDA38((s32) obj, i % 2, (s32)v0);
                            (*(u128_t*)v20) = 0;
                            v20[0] = -0.15f;
                            func_003888C8((s32)v20, (s32)v20, (s32) (((Hero *)hero_us)->ptr[0x25C0/4] + 0xC0));
                            vec_add_ab((V4 *)v0, (V4 *)v0, (V4 *)v20);
                            v0[0] += func_0037E250(0.0f, 0.03f);
                            v0[1] += func_0037E250(0.0f, 0.03f);
                            v0[2] += func_0037E250(0.0f, 0.03f);
                            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x110/16]);
                            vec_add_dir_from_angles((s32)v10, (s32)v10, -0.012500001f, ((Hero *)hero_us)->f[0x98/4], ((Hero *)hero_us)->f[0x94/4]);
                            ((Hero *)hero_us)->h[0x9B8/2] = (0.116666675f - ((Hero *)hero_us)->f[0x1B4/4]) / 0.116666675f * 5.0f;
                            particle_spawn_bubble_us((s32)v0, (s32)v10, func_0037E250(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            hero_approach_speed(0.003611111f, 0.0022222223f);
        } else {
            hero_approach_speed(0.0019444445f, 0.0011111111f);
        }
        yaw = func_00389380(-((Hero *)hero_us)->f[0x94/4], 0.0f);
        st32 = ((Hero *)hero_us)->u[0x25C4/4];
        if (st32 == 0x34) {
            func_0037E4B8((s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0x1B4/4], ((Hero *)hero_us)->f[0x98/4], yaw);
        } else if (st32 == 0x32) {
            sp = ((Hero *)hero_us)->f[0x1B4/4] * anim_table_over_step((s32)hero_swim_stroke_curve_vidcomic_us, 0x1E) * 5.0f;
            if ((((Hero *)hero_us)->i[0x25D0/4] == 0x34) && (((Hero *)hero_us)->i[0x1B8/4] < 0xF) && (sp < 0.075f)) {
                sp = 0.075f;
            }
            func_0037E4B8((s32)(hero_us + 0xF0), sp, ((Hero *)hero_us)->f[0x98/4], yaw);
        } else if (st32 == 0x33) {
            spE0 = func_00388770((s32) (hero_us + 0x160));
            if (((Hero *)hero_us)->i[0x25D0/4] == 0x34) {
                func_003BEBF8((s32) &spE0, 0.0f, 0.0022222223f);
            } else {
                func_003BEBF8((s32) &spE0, 0.0f, 0.0011111111f);
            }
            func_00388830((s32)(hero_us + 0x160), (s32)(hero_us + 0x160), spE0);
            *(u128_t *)(&((Hero *)hero_us)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x160/16]);
        }
        hero_wall_slide_vidcomic(0);
        roll = ((Hero *)hero_us)->f[0x9AC/4] * func_00388960(yaw) * -7.0f;
        angle_spring((s32) (hero_us + 0x90), roll, (s32) (hero_us + 0x9A4), 0.007f, 0.17f, 0.020362176f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 pit = dh * 47.0f;
        f32 yw;
        f32 rl;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x114/4] = pit;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = roll * 1.5f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x110/4] = roll * 1.4f;
        if (pit > 0.87266463f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x114/4] = 0.87266463f;
        } else if (pit < -0.87266463f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x114/4] = -0.87266463f;
        }
        yw = dh * 40.0f;
        rl = roll * 1.1f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x364/4] = 0.03f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x368/4] = 0.22f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x324/4] = yw;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x328/4] = rl;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x414/4] = 0.03f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x418/4] = 0.22f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x3D4/4] = yw;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x3D8/4] = rl;
        }
        }
        break;
    case 0x78:
        {
        s32 t78;
        t78 = 0xA - (((Hero *)hero_us)->i[0x1B8/4] / 3);
        hero_spawn_motion_particles((t78 >= 9) ? 8 : t78, 0, 0);
        ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.92f);
        hero_wall_slide_vidcomic(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.92f);
        hero_wall_slide_vidcomic(0);
        hero_surface_float_us();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 sp6C;
        s32 t6C;
        sp6C = func_00388770((s32)(hero_us + 0x160));
        func_003BEBF8((s32)&sp6C, 0.0f, 0.0011111111f);
        func_00388830((s32)(hero_us + 0x160), (s32)(hero_us + 0x160), sp6C);
        *(u128_t *)(&((Hero *)hero_us)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x160/16]);
        if (func_00388398((s32)(hero_us + 0x9B0)) == 2) {
            func_003BDA38((s32) ((Hero *)hero_us)->ptr[0x25C0/4], 4, (s32)v0);
            (*(u128_t*)v20) = 0;
            v20[0] = 0.4f;
            func_003888C8((s32)v20, (s32)v20, (s32) (((Hero *)hero_us)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)v0, (V4 *)v0, (V4 *)v20);
            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x110/16]);
            func_00388830((s32)v20, (s32)v20, 0.025000002f);
            vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)v20);
            v10[2] += 0.033333335f;
            particle_spawn_bubble_us((s32)v0, (s32)v10, 25200.0f, -1.0f, 0x88A0A0A0);
            t6C = ((Hero *)hero_us)->i[0x1B8/4];
            if (t6C < 0x28) {
                ((Hero *)hero_us)->i[0x9B0/4] = func_0037E208(2, 5) + (((Hero *)hero_us)->i[0x1B8/4] / 5);
            } else if (t6C >= 0x47) {
                ((Hero *)hero_us)->i[0x9B0/4] = func_0037E208(10, 0x14);
            }
        }
        if (((Hero *)hero_us)->f[0x9BC/4] > 0.0f) {
            ((Hero *)hero_us)->f[0x9BC/4] = 0.0f;
        }
        func_003BEBF8((s32)hero_us + 0x9BC, -0.025000002f, 0.00041666668f);
        ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0x9BC/4];
        }
        break;
    case 0x35:
    case 0x36:
        {
        s32 t35;
        f32 sp35;
        f32 v35;
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x36) {
            hero_wading_ripples(0xF, 0x1E);
        }
        if (((Hero *)hero_us)->f[0x174/4] > 0.025000002f) {
            hero_water_drops(4, 0xC);
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x35) && (((Hero *)hero_us)->f[0x174/4] > 0.016666668f)) {
            hero_water_wake(0, 1);
        }
        if (((Hero *)hero_us)->h[0x9CA/2] != 0) {
            ((Hero *)hero_us)->h[0x9CA/2] -= 1;
            t35 = ((Hero *)hero_us)->h[0x9CA/2] >> 3;
            hero_spawn_motion_particles((t35 >= 7) ? 6 : t35, 0, 0);
        }
        ((Hero *)hero_us)->f[0xC00/4] = 0.6f;
        hero_stick_move_vidcomic(0.050000004f, 0);
        if ((hero_pad_us->i[0x1D4/4] == 0) && (((Hero *)hero_us)->f[0x1B0/4] < 0.025000002f)) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.025000002f;
        }
        hero_turn_towards(0, 0.007f, 0.08f, 0.08726647f);
        func_00388398((s32)(hero_us + 0x728));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x35) {
            if ((hero_pad_us->i[0x1D4/4] != 0) && (((Hero *)hero_us)->i[0x728/4] != 0)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.050000004f;
            }
            if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 0.7853982f) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
            }
            hero_approach_speed(0.0011111111f, 0.0013888889f);
            sp35 = ((Hero *)hero_us)->f[0x1B4/4] * anim_table_over_step((s32)hero_swim_stroke_curve_vidcomic_us, 0x1E) * 5.5f;
            ((Hero *)hero_us)->f[0xF0/4] = func_00388960(((Hero *)hero_us)->f[0x98/4]) * sp35;
            {
            f32 w35 = func_00388978(((Hero *)hero_us)->f[0x98/4]) * sp35;
            ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
            ((Hero *)hero_us)->f[0xF4/4] = w35;
            }
        } else {
            ((Hero *)hero_us)->f[0x1B4/4] = 0.0f;
            qzero((V4 *)(hero_us + 0xF0));
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x35) && (((Hero *)hero_us)->i[0xC0C/4] == 0)) {
            v35 = ((Hero *)hero_us)->f[0xC18/4];
            if ((v35 > 0.0f) && (v35 < 10.0f)) {
                hero_spawn_motion_particles(4, 1, 0);
            }
        }
        hero_decay_residual(0.0011666666f);
        hero_wall_slide_vidcomic(0);
        hero_surface_float_us();
        }
        break;
    case 0x2F:
        {
        s32 anim;
        s32 blend;
        anim = -1;
        blend = 0;
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.033333335f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x20, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.015000001f);
        }
        if ((anim != -1) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x60) & 2) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) == 0x31)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f);
        }
        }
        break;
    case 0x8F:
    case 0x90:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0x120), 0.0061111115f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.015000001f);
        }
        if (((Hero *)hero_us)->ptr[0xA90/4] != 0) {
            ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(*(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA90/4] + 0x10) - *(f32 *)((u8 *)temp_fp + 0x10), *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA90/4] + 0x14) - *(f32 *)((u8 *)temp_fp + 0x14));
            hero_turn_towards(0, 0.02f, 0.15f, 0.104719765f);
        }
        break;
    case 0x23:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.004916667f, 0.004916667f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0x120), 0.0061111115f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.015000001f);
        }
        if (((Hero *)hero_us)->ptr[0xA24/4] != 0) {
            ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(*(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)temp_fp + 0x10), *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)temp_fp + 0x14));
            hero_turn_towards(0, 0.02f, 0.15f, 0.104719765f);
        }
        break;
    case 0x24:
        {
        f32 dist24;
        f32 yaw24;
        f32 hitE8;
        f32 hitEC;
        s32 st24;
        *(u128_t *)v0 = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x10);
        dist24 = func_003887C8((s32)(hero_us + 0x80), (s32)v0);
        ((Hero *)hero_us)->f[0xA30/4] = dist24;
        ((Hero *)hero_us)->f[0xA2C/4] = 60.0f;
        if (((Hero *)hero_us)->f[0xA20/4] > 0.0f) {
            ((Hero *)hero_us)->f[0xA2C/4] = dist24 / ((Hero *)hero_us)->f[0x170/4];
        }
        st24 = ((Hero *)hero_us)->i[0x25C8/4];
        if (st24 == 0) {
            func_003BEBF8((s32)(hero_us + 0xA20), 0.45000002f, 0.022222223f);
            yaw24 = func_00388A28(*(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x10) - *(f32 *)((u8 *)temp_fp + 0x10), *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x14) - *(f32 *)((u8 *)temp_fp + 0x14));
            if (((Hero *)hero_us)->i[0x3C0/4] != 0) {
                if (func_00389468(((Hero *)hero_us)->f[0x98/4], yaw24) > 1.5707964f) {
                    yaw24 = func_00389380(yaw24, 3.1415927f);
                }
            }
            ((Hero *)hero_us)->f[0x1A0/4] = yaw24;
            hero_turn_towards(0, 0.03f, 0.15f, 0.122173056f);
        } else if (st24 == 1) {
            func_003BEBF8((s32)(hero_us + 0xA20), 0.0f, 0.011666667f);
        }
        if ((quadratic_solve(&hitE8, &hitEC, -0.0058333334f, ((Hero *)hero_us)->f[0xA20/4], -(((Hero *)hero_us)->f[0xA30/4] - 1.9f)) > 0) && (hitE8 > 0.0f)) {
            ((Hero *)hero_us)->f[0xA2C/4] = hitE8;
            ((Hero *)hero_us)->i[0x25C8/4] = 1;
        }
        ((Hero *)hero_us)->h[0x226/2] = 3;
        if (((Hero *)hero_us)->f[0xA2C/4] < 20.0f) {
            ((Hero *)hero_us)->i[0xA34/4] = 1;
        }
        if (((Hero *)hero_us)->i[0xA34/4] != 0) {
            StepAngleTowardTarget((s32)(hero_us + 0x94), 0, 0.0f, 0.063995406f);
        } else {
            f32 a24 = func_00389380(-func_00388A28(func_00388800((s32)(hero_us + 0x80), (s32)v0), v0[2] - ((Hero *)hero_us)->f[0x88/4]), 1.5707964f);
            StepAngleTowardTarget((s32)(hero_us + 0x94), 0, a24, 0.10762864f);
        }
        v20[0] = func_00388960(func_00389380(((Hero *)hero_us)->f[0x98/4], -1.5707964f)) * -0.57f;
        v20[1] = func_00388978(func_00389380(((Hero *)hero_us)->f[0x98/4], -1.5707964f)) * -0.57f;
        *(s32 *)&v20[2] = 0;
        vec_add_ba((V4 *)v20, (V4 *)v20, (V4 *)(hero_us + 0x80));
        vec_sub_ab((V4 *)v10, (V4 *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x10), (V4 *)v20);
        func_00388830((s32)(hero_us + 0xF0), (s32)v10, ((Hero *)hero_us)->f[0xA20/4]);
        if (((Hero *)hero_us)->f[0xA2C/4] < 30.0f) {
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - (30.0f - ((Hero *)hero_us)->f[0xA2C/4]) * 0.008055556f;
        }
        }
        break;
    case 0x25:
        func_003BEBF8((s32)(hero_us + 0xA3C), ((Hero *)hero_us)->f[0xA40/4], 0.16666667f);
        *(u128_t *)(hero_us + 0xF0) = *(u128_t *)(hero_us + 0x110);
        func_003886E8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.9f);
        ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.004166667f;
        *(u128_t *)v0 = *(u128_t *)((u8 *)((Hero *)hero_us)->ptr[0xA24/4] + 0x10);
        ((Hero *)hero_us)->f[0xA30/4] = func_003887C8((s32)(hero_us + 0x80), (s32)v0);
        vec_add_ba((V4 *)v10, (V4 *)(hero_us + 0x80), (V4 *)(hero_us + 0xF0));
        vec_sub_ba((V4 *)v30, (V4 *)v10, (V4 *)v0);
        func_00388830((s32)v30, (s32)v30, ((Hero *)hero_us)->f[0xA3C/4]);
        vec_add_ba((V4 *)v20, (V4 *)v0, (V4 *)v30);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)v20, (V4 *)(hero_us + 0x80));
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
        void *obj2B;
        void *lim2B;
        f32 min2B;
        f32 side2B;
        f32 m80[16] __attribute__((aligned(16)));
        f32 vC0[4] __attribute__((aligned(16)));
        f32 vD0[4] __attribute__((aligned(16)));
        if ((((Hero *)hero_us)->i[0xC08/4] & 2) && ((*(u8 *)((u8 *)temp_fp + 0x43)) == 0x2F)) {
            hero_anim_set(0x30, 0xA, 12.0f);
            ((Hero *)hero_us)->f[0xC00/4] = 0.3f;
        }
        obj2B = ((Hero *)hero_us)->ptr[0xA54/4];
        vz2B = ((Hero *)hero_us)->f[0xF8/4];
        if (obj2B != 0) {
            if ((*(void **)((u8 *)obj2B + 0x68) != 0) && (*(s32 *)((u8 *)*(void **)((u8 *)obj2B + 0x68) + 0x34) != 0)) {
                ang2B = *(f32 *)((u8 *)obj2B + 0xF8);
                if (func_00389468(ang2B, ((Hero *)hero_us)->f[0x98/4]) > 90.0f) {
                    ang2B = func_00389380(ang2B, 3.1415927f);
                }
                angle_spring((s32)(hero_us + 0xA6C), ang2B, (s32)(hero_us + 0xA78), 0.02f, 0.3f, 0.0f, 0);
            }
        }
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xA6C/4];
        hero_turn_towards(0, 0.02f, 0.3f, 0.07853982f);
        vec_sub_ba((V4 *)v0, (V4 *)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x10), (V4 *)(hero_us + 0x80));
        func_00388830((s32)v0, (s32)v0, 1.0f);
        if (v0[2] < 0.23f) {
            v0[2] = 0.23f;
        }
        qzero((V4 *)v20);
        v20[2] = ((Hero *)hero_us)->f[0x98/4];
        func_00388BF0((s32)v40, (s32)v20);
        func_00388E78((s32)m80, (s32)v40);
        func_003888F0((s32)v0, (s32)v0, (s32)m80);
        v10[0] = -func_00388A28(sqrt_asm(v0[0] * v0[0] + v0[2] * v0[2]), v0[1]);
        v10[1] = func_00388A28(v0[2], v0[0]);
        angle_spring((s32)(hero_us + 0x94), v10[1], (s32)(hero_us + 0xA4), 0.04f, 0.2f, 0.15998852f, 0);
        angle_spring((s32)(hero_us + 0x90), v10[0], (s32)(hero_us + 0xA0), 0.04f, 0.2f, 0.15998852f, 0);
        below2B = ((Hero *)hero_us)->f[0x88/4] < *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x18);
        if (((Hero *)hero_us)->h[0xA5C/2] != 0) {
            if ((below2B != 0) && (((Hero *)hero_us)->i[0x1B8/4] >= 0x29) && (((Hero *)hero_us)->f[0x2838/4] > 0.25f)) {
                hero_stick_move_vidcomic(1.0f, 0);
                rate2B = ((Hero *)hero_us)->f[0x2838/4] * 0.0035f;
                if (rate2B > 0.083333336f) {
                    rate2B = 0.083333336f;
                }
                v30[0] = func_00388960(((Hero *)hero_us)->f[0x1A0/4]) * rate2B;
                v30[1] = func_00388978(((Hero *)hero_us)->f[0x1A0/4]) * rate2B;
                *(s32 *)&v30[2] = 0;
                vec_add_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0xF0), (V4 *)v30);
            }
            if (((Hero *)hero_us)->h[0xA5C/2] != 0) {
                if ((func_00388800((s32)(hero_us + 0x80), (s32)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x10)) < (((Hero *)hero_us)->f[0xA60/4] * 1.57f)) || (((Hero *)hero_us)->f[0x33C/4] > 1.5f)) {
                    hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0x110), 0.011111111f);
                    if ((((Hero *)hero_us)->h[0xA7E/2] != 0) && (hero_up_component((s32)(hero_us + 0xF0)) > 0.0f)) {
                        vec_sub_ab((V4 *)v30, (V4 *)(hero_us + 0x80), (V4 *)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x10));
                        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.015833333f);
                    }
                }
                rate2B = func_00388770((s32)hero_intended_velocity_us) * 0.00025f;
                func_003886E8((s32)v30, (s32)hero_intended_velocity_us, -1.0f);
                func_00388830((s32)v30, (s32)v30, rate2B);
                vec_add_ab((V4 *)hero_intended_velocity_us, (V4 *)hero_intended_velocity_us, (V4 *)v30);
            }
        }
        if (((Hero *)hero_us)->ptr[0xA54/4] != 0) {
            lim2B = *(void **)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x68);
            if (lim2B != 0) {
                lenF0 = func_00388770((s32)(hero_us + 0xF0));
                if (((Hero *)lim2B)->f[0xC/4] < lenF0) {
                    func_003BEBF8((s32)&lenF0, ((Hero *)lim2B)->f[0xC/4], 0.004166667f);
                    func_00388830((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), lenF0);
                }
            }
        }
        side2B = func_00389380(((Hero *)hero_us)->f[0x98/4], -1.5707964f);
        vD0[0] = func_00388960(side2B) * 0.15f;
        vD0[1] = func_00388978(side2B) * 0.15f;
        *(s32 *)&vD0[2] = 0;
        vec_add_ba((V4 *)vD0, (V4 *)vD0, (V4 *)(hero_us + 0x80));
        vec_add_ba((V4 *)v30, (V4 *)vD0, (V4 *)(hero_us + 0xF0));
        vec_sub_ba((V4 *)vC0, (V4 *)v30, (V4 *)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x10));
        func_00388830((s32)vC0, (s32)vC0, ((Hero *)hero_us)->f[0xA64/4]);
        vec_add_ba((V4 *)v30, (V4 *)((u8 *)((Hero *)hero_us)->ptr[0xA54/4] + 0x10), (V4 *)vC0);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)v30, (V4 *)vD0);
        old2B = ((Hero *)hero_us)->f[0xA64/4];
        game_spring((s32)(hero_us + 0xA64), (s32)(hero_us + 0xA68), ((Hero *)hero_us)->f[0xA60/4], ((Hero *)hero_us)->f[0xA84/4], ((Hero *)hero_us)->f[0xA88/4], ((Hero *)hero_us)->f[0xA8C/4]);
        old2B = ((Hero *)hero_us)->f[0xA64/4] - old2B;
        if (((Hero *)hero_us)->f[0xA64/4] < func_00388770((s32)vC0)) {
            func_00388830((s32)vC0, (s32)vC0, old2B);
            vec_add_ab((V4 *)(hero_us + 0x80), (V4 *)(hero_us + 0x80), (V4 *)vC0);
        }
        if ((((Hero *)hero_us)->h[0xA7E/2] != 0) && (below2B != 0)) {
            min2B = 0.23333335f;
            lenF4 = func_003887A0((s32)(hero_us + 0xF0));
            if (lenF4 < min2B) {
                game_spring((s32)&lenF4, (s32)(hero_us + 0xA74), min2B, 0.047f, 0.3f, 0.0f);
                v30[0] = func_00388960(((Hero *)hero_us)->f[0xA6C/4]) * ((Hero *)hero_us)->f[0xA74/4];
                v30[1] = func_00388978(((Hero *)hero_us)->f[0xA6C/4]) * ((Hero *)hero_us)->f[0xA74/4];
                v30[2] = 0.0f;
                vec_add_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0xF0), (V4 *)v30);
            }
        }
        if ((((Hero *)hero_us)->h[0xA5C/2] != 0) && (((Hero *)hero_us)->h[0x36E/2] != 0) && (((vz2B < 0.0f) && (((Hero *)hero_us)->f[0xF8/4] > 0.0f)) || (((Hero *)hero_us)->h[0xA7C/2] != 0))) {
            ((Hero *)hero_us)->h[0xA7E/2] = 0;
            ang2B = sqrt_asm(((Hero *)hero_us)->f[0xA60/4] / ((Hero *)hero_us)->f[0xA70/4]) * 3.1415927f;
            a7c = ((Hero *)hero_us)->h[0xA7C/2];
            if (a7c != 0) {
                up2B = a7c == 1;
            } else {
                *(u128_t *)v30 = ((Hero *)hero_us)->q[0x110/16];
                up2B = hero_forward_dot((s32)v30) > 0.0f;
            }
            if (up2B != 0) {
                if ((*(u8 *)((u8 *)temp_fp + 0x43)) != 0x30) {
                    hero_anim_set(0x30, 6, 17.0f);
                    ((Hero *)hero_us)->h[0xA7C/2] = 1;
                } else if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43)) {
                    hero_anim_rate_to_frame(42.0f, ang2B, 0.5f, -1.0f);
                    ((Hero *)hero_us)->h[0xA7C/2] = 0;
                }
            } else if ((*(u8 *)((u8 *)temp_fp + 0x43)) != 0x30) {
                hero_anim_set(0x30, 0x15, 9.0f);
                ((Hero *)hero_us)->h[0xA7C/2] = 2;
            } else if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) == *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43)) {
                hero_anim_rate_to_frame(12.0f, ang2B, 0.5f, -1.0f);
                ((Hero *)hero_us)->h[0xA7C/2] = 0;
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
        f32 spF8;
        f32 d14;
        f32 rise;
        f32 vy;
        f32 cap;
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) hero_attack_rows_vidcomic_us[((Hero *)hero_us)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero_us)->c[0x1219] = 2;
        }
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            if (((Hero *)hero_us)->i[0xBC4/4] != 0) {
                f32 dw14 = func_00388800((s32)(hero_us + 0x80), ((Hero *)hero_us)->i[0xBC4/4] + 0x10);
                hitw = 0;
                if ((((Hero *)hero_us)->b[0x1478] != 0) || (((Hero *)hero_us)->b[0x147D] != 0) || (((Hero *)hero_us)->b[0x1477] != 0)) {
                    hitw = 1;
                }
                if (((dw14 > 2.0f) && (dw14 < 5.0f)) || (hitw != 0)) {
                    ((Hero *)hero_us)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0011111111f, 0.0011111111f);
                ((Hero *)hero_us)->f[0xF0/4] = func_00388960(((Hero *)hero_us)->f[0x98/4]) * ((Hero *)hero_us)->f[0x1B4/4];
                ((Hero *)hero_us)->f[0xF4/4] = func_00388978(((Hero *)hero_us)->f[0x98/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            } else {
                hero_approach_speed(0.00055555557f, 0.00055555557f);
                hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), ((Hero *)hero_us)->f[0x1B4/4]);
            }
        } else {
            hit = 0;
            if ((((Hero *)hero_us)->b[0x1478] != 0) || (((Hero *)hero_us)->b[0x1477] != 0) || (((Hero *)hero_us)->b[0x147D] != 0) || (((Hero *)hero_us)->f[0x33C/4] > 4.0f)) {
                hit = 1;
            }
            if (((Hero *)hero_us)->i[0xBC4/4] != 0) {
                vec_sub_ab((V4 *)v0, (V4 *)(((Hero *)hero_us)->i[0xBC4/4] + 0x10), (V4 *)(hero_us + 0x80));
                d14 = hero_frame_length_xy((s32)v0);
                if (((d14 > 2.0f) && (d14 < 5.0f)) || (hit != 0)) {
                    ((Hero *)hero_us)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.0069444445f, 0.0069444445f);
                func_00388830((s32)v10, (s32)hero_us, ((Hero *)hero_us)->f[0x1B4/4]);
                hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0f);
                vec_add_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0xF0), (V4 *)v10);
            } else {
                if ((hit != 0) && (((Hero *)hero_us)->i[0x1B8/4] < 0x46)) {
                    ((Hero *)hero_us)->f[0x1B0/4] = 0.075f;
                }
                hero_approach_speed(0.004166667f, 0.004166667f);
                hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), ((Hero *)hero_us)->f[0x1B4/4]);
            }
        }
        if ((((Hero *)hero_us)->i[0xBC8/4] != 0) || (((Hero *)hero_us)->i[0xBC4/4] != 0)) {
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
            hero_turn_towards(0, 0.05f, 0.2f, 0.28216156f);
        } else if (((Hero *)hero_us)->f[0xC18/4] < 25.0f) {
            hero_auto_aim(8.0f, 1.0471976f, 1.0471976f);
        }
        rise = 0.12833333f;
        if (((Hero *)hero_us)->f[0x33C/4] > 2.25f) {
            rise = 0.064166665f;
        } else if (((Hero *)hero_us)->f[0x33C/4] > 1.8f) {
            rise = 0.08983333f;
        }
        if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 23.5f) && (((Hero *)hero_us)->f[0x118/4] < 0.0f) && (((Hero *)hero_us)->h[0x36E/2] != 0)) {
            *(u128_t *)(v0) = *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]);
            hero_raise_along_up((s32)v0, (s32)v0, -0.5f);
            func_00388830((s32)v40, (s32)hero_us, 2.0f);
            damage_info_fill((s32)v10, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)v40);
            v10[3] = 5627.925f;
            (*(u8*)((u8*)v20+9)) = 1;
            (*(u16*)((u8*)v20+10)) = 0x47;
            (*(u8*)((u8*)v20+8)) = 0;
            func_003CF790((s32)v0, 0x10, 0.4f, (s32)((Hero *)hero_us)->ptr[0x25C0/4], (s32)v10);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            ((Hero *)hero_us)->h[0x1FA/2] = 0x32;
            if (wrench_pickup_long_range_us[0] != 0) {
                ((Hero *)D_L30_001E22C0_004C05F8)->i[0x2C/4] = 0;
                ((Hero *)D_L30_001E22C0_004C05F8)->i[0x48/4] = 0x1E;
                ((Hero *)hero_us)->h[0x224/2] = 0x23;
                ((Hero *)D_L30_001E22C0_004C05F8)->f[0x40/4] = 0.1f;
            }
        }
        lim14 = 0xE;
        t14 = ((Hero *)hero_us)->i[0x1B8/4];
        if (t14 < 9) {
            vy = hero_up_component((s32)(hero_us + 0xF0));
            spF8 = vy;
            func_003BEBF8((s32)&spF8, rise, 0.041666668f);
            hero_set_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), spF8);
        } else if (t14 > lim14) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.036111113f);
            if (hero_up_component((s32)(hero_us + 0xF0)) < 0.0f) {
                ((Hero *)hero_us)->f[0xBE0/4] = 1.0f;
            }
            cap = -0.6166667f;
            if (D_L30_001D673C_004C05F8 != 0) {
                cap = -1.1666667f;
            }
            if (hero_up_component((s32)(hero_us + 0xF0)) < cap) {
                hero_set_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), cap);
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
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) hero_attack_rows_vidcomic_us[((Hero *)hero_us)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero_us)->c[0x1219] = 2;
        }
        go = (((Hero *)hero_us)->i[0x25D0/4] == 1) && (((Hero *)hero_us)->i[0x25D8/4] >= 0x15);
        if (go == 0) {
            if ((((Hero *)hero_us)->i[0xBC8/4] != 0) || (((Hero *)hero_us)->i[0xBC4/4] != 0)) {
                near = 0;
                if (((Hero *)hero_us)->b[0x25F4] != 0) {
                    dyaw = hero_frame_yaw((s32)(hero_us + 0xBA0), 0);
                    dist = hero_frame_yaw((s32)(hero_us + 0xBA0), 1);
                } else {
                    dyaw = func_003893C8(((Hero *)hero_us)->f[0xBCC/4], ((Hero *)hero_us)->f[0x98/4]);
                    dist = angle_sub_directed(1, ((Hero *)hero_us)->f[0xBCC/4], ((Hero *)hero_us)->f[0x98/4]);
                }
                if (dist < 4.363323f) {
                    near = 1;
                }
                if (dyaw > 0.0f) {
                    ((Hero *)hero_us)->f[0xC00/4] = 1.0f / (dist + 1.0f);
                }
                ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
                *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
                if (near != 0) {
                    hero_turn_towards(1, 0.057f, 0.2f, 0.28216156f);
                } else {
                    hero_turn_towards(0, 0.057f, 0.2f, 0.28216156f);
                }
            } else {
                go = 1;
                if ((((Hero *)hero_us)->u[0x25C4/4] == 0x88) && (((Hero *)hero_us)->i[0x1B8/4] >= 0xC)) {
                    go = 0;
                } else if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 6.0f)) {
                    go = 0;
                }
                if (go != 0) {
                    if (((Hero *)hero_us)->u[0x25C4/4] == 0x15) {
                        hero_auto_aim(14.0f, 0.5235988f, 0.7853982f);
                    }
                }
            }
        }
        if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) == 0x1A) && (anim_frame_crossed(33.0f) != 0)) {
            if ((((Hero *)hero_us)->b[0x1474] != 0) && (((Hero *)hero_us)->f[0x170/4] < 0.033333335f)) {
                f32 push = 0.021666666f;
                ((Hero *)hero_us)->f[0xF0/4] += func_00388960(((Hero *)hero_us)->f[0x98/4]) * push;
                ((Hero *)hero_us)->f[0xF4/4] += func_00388978(((Hero *)hero_us)->f[0x98/4]) * push;
                ((Hero *)hero_us)->q[0x140/16] = ((Hero *)hero_us)->q[0xF0/16];
            }
            if (((Hero *)hero_us)->u[0x25C4/4] == 0x15) {
            lane = ((Hero *)hero_us)->i[0x1228/4];
            if ((lane == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw_us();
            } else if ((lane == 0x7F) && (((Hero *)hero_us)->i[0x1228/4] == lane) && (ammo_get(-1) == 0)) {
                hero_change_state_vidcomic_us(0, 1);
            } else {
                wrench_throw_us();
            }
            }
        }
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            if (anim_frame_crossed(84.0f) != 0) {
                f32 a15 = func_00389380(((Hero *)hero_us)->f[0x98/4], 3.1415927f);
                f32 k15 = 0.041666668f;
                if (hero_pad_us->i[0x1A0/4] & func_0039E928(8, 0)) {
                    k15 = 0.050000004f;
                }
                ((Hero *)hero_us)->f[0xF0/4] += func_00388960(a15) * k15;
                ((Hero *)hero_us)->f[0xF4/4] += func_00388978(a15) * k15;
                ((Hero *)hero_us)->q[0x140/16] = ((Hero *)hero_us)->q[0xF0/16];
            }
            hero_ground_move();
        } else {
        hero_approach_speed(0.010277778f, 0.007777778f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)hero_us + 0x130, 0.0069444445f);
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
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
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) hero_attack_rows_vidcomic_us[((Hero *)hero_us)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)hero_us)->c[0x1219] = 2;
        }
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            hero_ground_move();
            break;
        }
        tgt13 = ((Hero *)hero_us)->i[0xBC4/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        rec13 = &hero_attack_rows_vidcomic_us[((Hero *)hero_us)->h[0xBDC/2]];
        if ((tgt13 != 0) && (((Hero *)hero_us)->i[0x1B8/4] < 4)) {
            d13 = func_00388800(tgt13 + 0x10, (s32)hero_us + 0x80);
            if (D_L30_001D673C_004C05F8 != 0) {
                d13 = func_003887C8(((Hero *)hero_us)->i[0xBC4/4] + 0x10, (s32)hero_us + 0x80);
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
            if (((Hero *)hero_us)->i[0x234/4] != 0) {
                lo13 *= 3.0f;
            }
            e13 = d13 - off13;
            if (fabs_asm(e13) < lo13 + 3.0f) {
                r13 = e13 / 0.9f;
                if (r13 > hi13) {
                    r13 = hi13;
                }
                if (((Hero *)hero_us)->i[0x234/4] != 0) {
                    r13 *= 2.5f;
                }
                if (r13 > 1.0f) {
                    ((Hero *)hero_us)->f[0xBD4/4] = r13;
                }
            }
        }
        switch (rec13->w[1]) {
        case 0:
            if (((Hero *)hero_us)->f[0xC18/4] < 18.0f) {
                ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.07333334f;
            }
            break;
        case 1:
            if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < 9.0f)) {
                if (((Hero *)hero_us)->f[0xC18/4] > 8.0f) {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.050000004f;
                } else if (((Hero *)hero_us)->f[0xC18/4] > 7.0f) {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.075f;
                } else {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.095f;
                }
            }
            break;
        case 2:
            if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < 12.0f)) {
                ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.06166667f;
            }
            break;
        }
        func_003BEBF8((s32)hero_us + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)hero_us)->i[0xBC8/4] != 0) || (((Hero *)hero_us)->i[0xBC4/4] != 0)) {
            if (((Hero *)hero_us)->b[0x25F4] != 0) {
                dy13 = hero_frame_yaw((s32)hero_us + 0xBA0, 0);
            } else {
                dy13 = func_003893C8(((Hero *)hero_us)->f[0xBCC/4], ((Hero *)hero_us)->f[0x98/4]);
            }
            r13 = fabs_asm(dy13);
            if ((rec13->w[1] == 1) && (dy13 > 0.0f)) {
                ((Hero *)hero_us)->f[0xC00/4] = 1.0f / (r13 + 1.0f);
            }
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
            hero_turn_towards(0, 0.05f, 0.2f, 0.28216156f);
        } else {
            go13 = 1;
            if ((rec13->w[1] == 1) && (((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 7.0f)) {
                go13 = 0;
            }
            if (go13 != 0) {
                hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (((Hero *)hero_us)->i[0xBC8/4] != 0) {
            if (((Hero *)hero_us)->b[0x25F4] != 0) {
                hero_velocity_set_direction((s32)hero_us + 0xBA0);
            } else {
                hero_velocity_along(((Hero *)hero_us)->f[0xBCC/4]);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        func_003BEBF8((s32)(hero_us + 0x1B4), 0.0f, 0.006666667f);
        if (D_L30_001D673C_004C05F8 != 0) {
            func_00388830((s32)(hero_us + 0xF0), (s32)(hero_us + 0xBB0), ((Hero *)hero_us)->f[0x1B4/4]);
            if (((Hero *)hero_us)->f[0x33C/4] > 0.0f) {
                hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0x130), 0.0069444445f);
            } else {
                hero_set_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0f);
            }
            func_003886E8((s32)(hero_us + 0x190), (s32)(hero_us + 0x190) + 0xA20, -1.0f);
        } else {
            ((Hero *)hero_us)->f[0xF0/4] = func_00388960(((Hero *)hero_us)->f[0xBD0/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            ((Hero *)hero_us)->f[0xF4/4] = func_00388978(((Hero *)hero_us)->f[0xBD0/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            if (((Hero *)hero_us)->f[0x33C/4] > 0.0f) {
                ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0x128/4] - 0.0069444445f;
            } else {
                ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
            }
            ((Hero *)hero_us)->f[0x1A0/4] = func_00389380(((Hero *)hero_us)->f[0xBD0/4], 3.1415927f);
        }
        hero_turn_towards(0, 0.05f, 0.2f, 0.28216156f);
        break;
    case 0x22:
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero_us)->i[0xBC8/4] != 0) {
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
            hero_turn_towards(0, 0.04f, 0.2f, 0.28216156f);
        } else {
            hero_auto_aim(11.0f, 0.87266463f, -1.0f);
        }
        hero_approach_speed(0.008333334f, 0.009722223f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.015000001f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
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
        if ((((Hero *)hero_us)->b[0x1476] != 0) && (((Hero *)hero_us)->f[0x2848/4] < 0.25f)) {
            flag = 1;
        }
        if ((((Hero *)hero_us)->b[0x25EA] != 0) || (flag != 0)) {
            if (((Hero *)hero_us)->f[0x174/4] > 0.016666668f) {
                hero_water_wake(0, 2);
            }
            if (((Hero *)hero_us)->f[0x174/4] > 0.008333334f) {
                hero_water_drops(2, 4);
            }
            hero_spawn_motion_particles(5, 2, 0);
        }
        if (!((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (((Hero *)hero_us)->f[0x174/4] < 0.028333336f) {
                ((Hero *)hero_us)->b[0x3EC] = 1;
                if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 2.0943952f) {
                    if (((Hero *)hero_us)->f[0x2838/4] == 1.0f) {
                        ((Hero *)hero_us)->b[0x3EF] = 1;
                    }
                }
            }
            f1b = pad_stick_angle_back(1, 0);
            if (func_00389468(f1b, pad_stick_angle_back(7, 0)) > 1.9198622f) {
                if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 1.2217305f) {
                    if (((Hero *)hero_us)->f[0x2838/4] == 1.0f) {
                        ((Hero *)hero_us)->b[0x3EF] = 1;
                        ((Hero *)hero_us)->b[0x3EC] = 1;
                    }
                }
            }
            if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) < 0.08726646f) {
                ((Hero *)hero_us)->b[0x3EC] = 0;
            }
        }
        if ((((Hero *)hero_us)->i[0x1E8/4] < 3) && (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 1.5707964f) && (((Hero *)hero_us)->b[0x1436] != 0)) {
            ((Hero *)hero_us)->b[0x3EF] = 1;
            ((Hero *)hero_us)->b[0x3EC] = 1;
        }
        if ((((Hero *)hero_us)->b[0x3EF] != 0) && (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) < 0.06981317f)) {
            ((Hero *)hero_us)->b[0x3EF] = 0;
        }
        if (((Hero *)hero_us)->f[0x2838/4] < 0.2f) {
            if (((Hero *)hero_us)->i[0x3F0/4] != 0) {
                ((Hero *)hero_us)->b[0x3EF] = 1;
            }
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x3D0/16]);
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x3E8/4];
            ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        } else {
            hero_walk_target_us();
            if ((hero_item_in_slot(0) == 9) && ((((Hero *)hero_us)->f[0x283C/4] == 1.0f) || (((Hero *)hero_us)->i[0x3F0/4] != 0)) && (((Hero *)hero_us)->b[0x25EB] == 0)) {
                *(u128_t *)(&((Hero *)hero_us)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]);
                ((Hero *)hero_us)->f[0x3E8/4] = ((Hero *)hero_us)->f[0x1A0/4];
                ((Hero *)hero_us)->i[0x3F0/4] = 1;
            } else {
                *(u128_t *)(&((Hero *)hero_us)->q[0x3D0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x0/16]);
                ((Hero *)hero_us)->f[0x3E8/4] = ((Hero *)hero_us)->f[0x98/4];
            }
        }
        if (((Hero *)hero_us)->f[0x9F0/4] > 0.0f) {
            hero_push_decay(0.7f, 0.0f);
            (*(u128_t*)v0) = ((Hero *)hero_us)->q[0x9E0/16];
            f1a = ((Hero *)hero_us)->f[0x1B0/4] + hero_forward_dot((s32)v0);
            ((Hero *)hero_us)->f[0x1B0/4] = f1a;
            if (f1a < 0.011666667f) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.011666667f;
            }
            qzero((V4 *)(hero_us + 0x9E0));
        }
        scale = 1.0f;
        if ((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            hero_strafe_walk();
        } else {
            ((Hero *)hero_us)->f[0x1438/4] = ((Hero *)hero_us)->f[0x98/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x1420/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x0/16]);
            if ((((Hero *)hero_us)->i[0x25C8/4] == 1) && (((Hero *)hero_us)->b[0x3EF] == 0) && (((Hero *)hero_us)->b[0x25EB] == 0)) {
                hero_turn_towards(0, 0.037f, 0.13f, 0.20362175f);
            } else {
                ab = fabs_asm(((Hero *)hero_us)->f[0x1A8/4]);
                if (((((Hero *)hero_us)->f[0x2838/4] < 0.9f) || ((((Hero *)hero_us)->b[0x25EB] != 0) && (((Hero *)hero_us)->b[0x3EF] == 0))) && (ab > 0.7853982f)) {
                    scale = 0.0f;
                }
                hero_walk_turn_us();
            }
        }
        hero_body_twist_us();
        hero_back_clank_sway();
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            lim2 = 0.10283334f - fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) * 0.09166667f / 3.1415927f;
            if (lim2 < 0.0f) {
                lim2 = 0.0f;
            }
            if (lim2 < ((Hero *)hero_us)->f[0x1B0/4]) {
                ((Hero *)hero_us)->f[0x1B0/4] = lim2;
            }
        }
        spd = scale * 0.010277778f;
        k13 = 0.008333334f;
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            lim2b = 2.6179938f - ((Hero *)hero_us)->f[0x1A8/4];
            if (lim2b > 1.0f) {
                lim2b = 1.0f;
            }
            if (lim2b < 0.2f) {
                lim2b = 0.2f;
            }
            k13 = 0.004722222f;
            ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0x1B0/4] * lim2b;
        }
        ab2 = fabs_asm(((Hero *)hero_us)->f[0x1A8/4]);
        if ((((Hero *)hero_us)->f[0x2838/4] < 0.75f) && (ab2 > 0.61086524f)) {
            lim2c = 1.0f - ab2 * 0.4f;
            if (lim2c < 0.0f) {
                lim2c = 0.0f;
            }
            ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0x1B0/4] * lim2c;
        }
        hero_approach_speed(spd, k13);
        if ((((Hero *)hero_us)->b[0x3EC] != 0) || (((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
            if (((Hero *)hero_us)->b[0x25F4] == 0) {
                if ((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                    hero_velocity_along(((Hero *)hero_us)->f[0x1438/4]);
                } else {
                    hero_velocity_along(((Hero *)hero_us)->f[0x1A0/4]);
                }
            } else if ((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_set_direction((s32) (hero_us + 0x1420));
            } else {
                hero_velocity_set_direction((s32) (hero_us + 0x190));
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x214/2] != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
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
        hero_loop_sound_start(4, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0xD);
        rumble_start_id(0x16, 0);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.19166668f;
        hero_stick_ease((s32)v0, (s32) (hero_us + 0x970), 0.17f);
        tilt = ((Hero *)hero_us)->f[0x2838/4] * 0.020362176f * v0[0];
        if ((D_L30_001D673C_004C05F8 == 0) && (((Hero *)hero_us)->i[0x1B8/4] < 0x3C)) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.5f;
        }
        n80 = ((Hero *)hero_us)->i[0x1B8/4];
        lim80 = 0x32;
        if (n80 < lim80) {
            tilt *= (f32)n80 / (f32)lim80;
        }
        if ((n80 >= 0x15) && (hero_edge_stop(2.5f, 0.0f, 1.5f) != 0)) {
            ((Hero *)hero_us)->i[0x984/4] = 1;
        }
        if (((Hero *)hero_us)->f[0x2838/4] > 0.2f) {
            hero_rotate_by_angles(0.0f, 0.0f, tilt);
        }
        hero_approach_speed(0.027777778f, 0.004166667f);
        hero_velocity_along(99999.0f);
        if (D_L30_001D673C_004C05F8 != 0) {
            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x2F0/16]);
            hero_raise_along_up((s32)v10, (s32)v10, 0.17f);
            func_L01_00445208_004C05F8((s32) (hero_us + 0x80), (s32)v10, (s32) (hero_us + 0x980), 0.04f, 0.3f, 0.125f);
        } else {
            game_spring((s32) (hero_us + 0x88), (s32) (hero_us + 0x980), ((Hero *)hero_us)->f[0x338/4] + 0.17f, 0.04f, 0.3f, 0.125f);
        }
        func_003886E8((s32)v10, (s32)(hero_us + 0x110), 3.0f);
        vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)(hero_us + 0xE0));
        cnt80 = func_003CF790((s32)v10, 0, 0.57f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
        if (cnt80 != 0) {
            func_003886E8((s32)v20, (s32)(hero_us + 0x110), 7.0f);
            for (i80 = 0; i80 < cnt80; i80++) {
                if (func_003BF5E0(((s32 *)D_L30_001ED080_004C05F8)[i80]) != 0) {
                    damage_queue_add(((s32 *)D_L30_001ED080_004C05F8)[i80], (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32) (hero_us + 0x80), (s32)v20, 1.0f);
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
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = -cl80;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = cl80 * 0.5f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = cl80 * 0.5f;
        }
        break;
    case 0x2E:
        hero_ground_move();
        if (!((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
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
            if ((*(u8 *)((u8 *)temp_fp + 0x43)) == 0x32) {
                r2E = ((Hero *)hero_us)->f[0x1A8/4];
                if (r2E > 1.4f) {
                    r2E = 1.4f;
                } else if (r2E < -1.4f) {
                    r2E = -1.4f;
                }
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = r2E * -0.14f;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = r2E * 0.3f;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C0/4] = r2E * -0.22f;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = r2E * 0.4f;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x274/4] = fabs_asm(r2E) * -0.09f;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x270/4] = fabs_asm(r2E) * 0.08f;
            } else if ((*(u8 *)((u8 *)temp_fp + 0x43)) == 0x54) {
                y2E = func_00389380(func_003893C8(func_00388A28(((Hero *)hero_us)->f[0x110/4], ((Hero *)hero_us)->f[0x114/4]), ((Hero *)hero_us)->f[0x98/4]), 3.1415927f);
                s2E = ((Hero *)hero_us)->f[0x174/4] / 0.050000004f * 0.34906584f;
                if (s2E > 0.43633232f) {
                    s2E = 0.43633232f;
                }
                {
                f32 sn2E = func_00388960(y2E) * s2E;
                f32 cn2E = -func_00388978(y2E) * s2E;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x114/4] = sn2E;
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x110/4] = cn2E;
                }
            }
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.0069444445f);
        } else {
            ((Hero *)hero_us)->i[0xF8/4] = 0;
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.041666668f);
        }
        break;
    case 0x30:
        {
        f32 yaw30;
        f32 d30;
        f32 t30;
        f32 vz30;
        hero_loop_sound_start(2, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 6);
        hero_spawn_motion_particles(4, 2, 0);
        v0[0] = ((Hero *)hero_us)->f[0x80/4] + func_0037E250(-0.25f, 0.25f);
        v0[1] = ((Hero *)hero_us)->f[0x84/4] + func_0037E250(-0.25f, 0.25f);
        v0[2] = ((Hero *)hero_us)->f[0x88/4] + func_0037E250(-0.1f, 0.4f);
        func_003886E8((s32)v10, (s32)(hero_us + 0x110), 0.9f);
        v10[0] += func_0037E250(-0.011666667f, 0.011666667f);
        v10[1] += func_0037E250(-0.011666667f, 0.011666667f);
        v10[2] += func_0037E250(0.016666668f, 0.033333335f);
        particle_spawn_fading_puff((s32)v0, (s32)v10, func_0037E250(37800.0f, 75600.0f));
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xB20/4];
        yaw30 = ((Hero *)hero_us)->f[0x98/4];
        hero_turn_towards(0, 0.033f, 0.3f, 0.06981318f);
        d30 = func_00389468(((Hero *)hero_us)->f[0x98/4], yaw30);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.0019444445f);
        vz30 = ((Hero *)hero_us)->f[0x118/4] - 0.013888889f;
        ((Hero *)hero_us)->f[0xF8/4] = vz30;
        if (vz30 > -0.011111111f) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.011111111f;
        }
        if (d30 > 0.023271058f) {
            d30 = 0.023271058f;
        }
        t30 = d30 * 9.0f;
        angle_spring((s32)(hero_us + 0x90), t30 * 0.5f, (s32)(hero_us + 0xB34), 0.007f, 0.17f, 0.020362176f, 0);
        angle_spring((s32)(hero_us + 0x94), -((Hero *)hero_us)->f[0xB24/4], (s32)(hero_us + 0xB38), 0.035f, 0.3f, 0.031997703f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = t30 * 2.1f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x110/4] = t30 * 3.5f;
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
        st27 = ((Hero *)hero_us)->u[0x25C4/4];
        if (((u32)(st27 - 0x28) >= 2U) && (st27 != 0x3E)) {
            hero_loop_sound_start(0, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0);
        } else {
            t278C = ((Hero *)hero_us)->i[0x278C/4];
            if (t278C != -1) {
                u8 *o = (u8 *)sound_slots_base_us + (t278C << 7);
                if ((*(void **)(o + 0xDC) == ((Hero *)hero_us)->ptr[0x25C0/4]) && (*(u8 *)(o + 0xD0) != 0)) {
                    func_0039FB08(t278C);
                }
            }
            ((Hero *)hero_us)->i[0x278C/4] = -1;
        }
        st27 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((st27 == 0x27) || (st27 == 0x2A)) {
            f32 aB;
            f32 rB;
            *(u128_t *)v0 = ((Hero *)hero_us)->q[0x80/16];
            aB = func_00389380(((Hero *)hero_us)->f[0x5EC/4], rand_range_signed(0.0f, 0.5235988f));
            rB = func_0037E250(0.06666667f, 0.116666675f);
            v10[0] = func_00388960(aB) * rB;
            v10[1] = func_00388978(aB) * rB;
            v10[2] = 0.0f;
            v10[2] = func_0037E250(0.050000004f, 0.083333336f);
            v10[3] = -0.008333334f;
            particle_spawn_spark_us((s32)v0, (s32)v10, 0, -1.0f, 0.0f);
        }
        lane27 = ((Hero *)hero_us)->i[0x1228/4];
        def27 = (((ItemDef *)weapon_table_vidcomic_us)[item_weapon_rows_us[lane27]].x18 != 0);
        if (lane27 == 0xB) {
            def27 = 0;
        }
        sel27 = 0;
        if (def27 != 0) {
            sel27 = ((Hero *)hero_us)->b[0x25EB] != 0;
        }
        spline_nearest(((Hero *)hero_us)->i[0x5D0/4], (s32)(hero_us + 0x80), (s32)(hero_us + 0x570), (s32)(hero_us + 0x5D4), (s32)(hero_us + 0x5D8), 999.0f, ((Hero *)hero_us)->i[0x5F4/4], 2.0f, 2.5f);
        if (((Hero *)hero_us)->i[0x600/4] != 0) {
            spline_nearest(((Hero *)hero_us)->i[0x604/4], (s32)(hero_us + 0x80), (s32)(hero_us + 0x5B0), (s32)(hero_us + 0x608), (s32)(hero_us + 0x60C), 999.0f, ((Hero *)hero_us)->i[0x610/4], 2.0f, 2.5f);
        }
        go27 = 0;
        if (((Hero *)hero_us)->f[0x33C/4] > 1.0699999f) {
            st27 = ((Hero *)hero_us)->u[0x25C4/4];
            if ((st27 != 0x28) && (st27 != 0x3E) && (((Hero *)hero_us)->i[0x600/4] == 0)) {
                go27 = ((Hero *)hero_us)->i[0x1BC/4] >= 0x1F;
            }
        }
        if (go27 != 0) {
            ((Hero *)hero_us)->i[0x668/4]++;
        } else {
            ((Hero *)hero_us)->i[0x668/4] = 0;
        }
        t5E0 = ((Hero *)hero_us)->i[0x5E0/4];
        if (((t5E0 != 0) && ((((Hero *)hero_us)->i[0x5E0/4] = t5E0 + 1) != 0)) || (go27 != 0)) {
            *(u128_t *)(hero_us + 0xF0) = *(u128_t *)(hero_us + 0x120);
            if ((u32)(((Hero *)hero_us)->u[0x25C4/4] - 0x28) < 2U) {
                hero_jump_vertical_us();
                break;
            }
            if (func_003887A0((s32)(hero_us + 0xF0)) < 0.041666668f) {
                func_003BEBF8((s32)(hero_us + 0x1B4), 0.06666667f, 0.011111111f);
                ((Hero *)hero_us)->f[0xF0/4] = func_00388960(((Hero *)hero_us)->f[0x5EC/4]) * ((Hero *)hero_us)->f[0x1B4/4];
                ((Hero *)hero_us)->f[0xF4/4] = func_00388978(((Hero *)hero_us)->f[0x5EC/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            }
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.0061111115f;
            break;
        }
        b27 = (f32)((Hero *)hero_us)->i[0x5E8/4];
        spd27 = ((Hero *)hero_us)->f[0x5E4/4] * b27;
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x3E) {
            spd27 = ((Hero *)hero_us)->f[0x63C/4] * b27;
        }
        spline_advance(((Hero *)hero_us)->i[0x5D0/4], (s32)v0, (s32)(hero_us + 0x5D4), (s32)(hero_us + 0x5D8), spd27, ((Hero *)hero_us)->i[0x5F4/4]);
        if (((Hero *)hero_us)->i[0x600/4] != 0) {
            spline_advance(((Hero *)hero_us)->i[0x604/4], (s32)v10, (s32)(hero_us + 0x608), (s32)(hero_us + 0x60C), spd27, ((Hero *)hero_us)->i[0x610/4]);
        }
        if (((Hero *)hero_us)->i[0x1BC/4] >= 0x5B) {
            f32 rS = ((Hero *)hero_us)->f[0x170/4] * 30.0f;
            f32 aS;
            *(u128_t *)v20 = ((Hero *)hero_us)->q[0x80/16];
            spFC = ((Hero *)hero_us)->i[0x5D4/4];
            sp100 = ((Hero *)hero_us)->f[0x5D8/4];
            k27 = spline_advance(((Hero *)hero_us)->i[0x5D0/4], (s32)v20, (s32)&spFC, (s32)&sp100, rS, ((Hero *)hero_us)->i[0x5F4/4]);
            *(u128_t *)v30 = ((Hero *)hero_us)->q[0x80/16];
            spFC = ((Hero *)hero_us)->i[0x5D4/4];
            sp100 = ((Hero *)hero_us)->f[0x5D8/4];
            k27 |= spline_advance(((Hero *)hero_us)->i[0x5D0/4], (s32)v30, (s32)&spFC, (s32)&sp100, rS + 0.1f, ((Hero *)hero_us)->i[0x5F4/4]);
            if (((k27 == 0) || (((Hero *)hero_us)->i[0x5F4/4] != 0)) && (((Hero *)hero_us)->u[0x25C4/4] == 0x27)) {
                aS = func_003893C8(((Hero *)hero_us)->f[0x5EC/4], func_00388A28(v30[0] - v20[0], v30[1] - v20[1])) * 0.47f;
                if (aS > 0.7853982f) {
                    aS = 0.7853982f;
                }
                if (aS < -0.7853982f) {
                    aS = -0.7853982f;
                }
                hero_root_spring_set_gains(0.03f, 0.2f);
                if (((Hero *)hero_us)->i[0x5FC/4] != 0) {
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = -aS;
                } else {
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = aS;
                }
            }
        }
        st27 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((st27 != 0x28) && (st27 != 0x3E) && (st27 != 0x29)) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = func_00388A28(func_003887A0((s32)(hero_us + 0x110)), ((Hero *)hero_us)->f[0x118/4]);
        }
        if (def27 != 0) {
            m27 = 0.3f;
            hero_neck_spring_set_gains(0.017f, m27);
            hero_waist_spring_set_gains(0.027f, m27);
            hero_chest_spring_set_gains(0.027f, m27);
            if (((Hero *)hero_us)->i[0x648/4] != 0) {
                f32 aH;
                vec_sub_ab((V4 *)v20, (V4 *)(((Hero *)hero_us)->i[0x648/4] + 0x10), (V4 *)(hero_us + 0x80));
                func_003888C8((s32)v20, (s32)v20, (s32)(hero_us + 0x40));
                aH = func_00388A28(v20[0], v20[1]);
                if ((*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42)) == 0x2C) {
                    aH = func_003893C8(aH, 1.5707964f);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = aH * 0.3f;
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = aH * 0.2f;
                } else {
                    aH = func_003893C8(aH, -1.5707964f);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = aH * 0.3f;
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = aH * 0.5f;
                }
            } else {
                f32 rH;
                f32 xH;
                c27 = *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43);
                if (c27 == 0x2C) {
                    rH = 1.7f;
                    xH = 0.7330383f;
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = func_00389380(-0.82030475f, ((Hero *)hero_us)->f[0x640/4]);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] / rH);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] / rH);
                } else if (c27 == 0x43) {
                    rH = 0.5f;
                    xH = -0.06981317f;
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = func_00389380(0.13962634f, ((Hero *)hero_us)->f[0x640/4]);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] * rH);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] * rH);
                } else if (c27 == 0x42) {
                    rH = 1.7f;
                    xH = 0.7330383f;
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = func_00389380(-0.82030475f, ((Hero *)hero_us)->f[0x640/4]);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] / rH);
                    ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C8/4] = func_00389380(xH, ((Hero *)hero_us)->f[0x640/4] / rH);
                }
            }
        }
        nI = step_index(((Hero *)hero_us)->i[0x5D0/4], ((Hero *)hero_us)->i[0x5D4/4], ((Hero *)hero_us)->i[0x5E8/4], ((Hero *)hero_us)->i[0x5F4/4]);
        vec_sub_ba((V4 *)v20, (V4 *)((u8 *)((Hero *)hero_us)->i[0x5D0/4] + nI * 16 + 0x10), (V4 *)v0);
        if (func_00388770((s32)v20) < 0.001f) {
            if (((Hero *)hero_us)->i[0x5D4/4] == nI) {
                ((Hero *)hero_us)->i[0x5E0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero_us)->f[0x5EC/4] = func_00388A28(v20[0], v20[1]);
            ((Hero *)hero_us)->f[0x5F0/4] = func_00388A28(func_003887A0((s32)v20), v20[2]);
        }
        ((Hero *)hero_us)->f[0x1A0/4] = func_00389380(((Hero *)hero_us)->f[0x5EC/4], ((Hero *)hero_us)->f[0x5F8/4]);
        hero_turn_towards(0, 0.015f, 0.15f, 0.104719765f);
        st27 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((((u32)(st27 - 0x28) < 2U) && (((Hero *)hero_us)->b[0x46C] == 0)) || (st27 == 0x3E)) {
            if (((Hero *)hero_us)->i[0x634/4] != 0) {
                f32 aJ;
                aJ = func_00388A28(((Hero *)hero_us)->f[0x5C0/4] - ((Hero *)hero_us)->f[0x80/4], ((Hero *)hero_us)->f[0x5C4/4] - ((Hero *)hero_us)->f[0x84/4]);
                if (func_00389468(((Hero *)hero_us)->f[0x98/4], aJ) < 1.5707964f) {
                    ((Hero *)hero_us)->f[0x1A0/4] = aJ;
                    hero_turn_towards(0, 0.04f, 0.2f, 0.104719765f);
                }
            }
            if ((((Hero *)hero_us)->i[0x600/4] != 0) && (((Hero *)hero_us)->i[0x618/4] < 0x31)) {
                f32 a578;
                f32 a88;
                s32 n618;
                n618 = ((Hero *)hero_us)->i[0x618/4] + 1;
                vec_sub_ba((V4 *)v20, (V4 *)v0, (V4 *)v10);
                ((Hero *)hero_us)->i[0x618/4] = n618;
                func_003886E8((s32)v20, (s32)v20, (f32)n618 / 48.0f);
                vec_sub_ba((V4 *)v30, (V4 *)v0, (V4 *)v10);
                func_003886E8((s32)v30, (s32)v30, (f32)(((Hero *)hero_us)->i[0x618/4] - 1) / 48.0f);
                ((Hero *)hero_us)->f[0x88/4] = ((Hero *)hero_us)->f[0x88/4] + (v20[2] - v30[2]);
                vec_add_ba((V4 *)v30, (V4 *)v10, (V4 *)v20);
                vec_sub_ab((V4 *)v20, (V4 *)v30, (V4 *)(hero_us + 0x80));
                ((Hero *)hero_us)->f[0xF0/4] = v20[0];
                ((Hero *)hero_us)->f[0xF4/4] = v20[1];
                vec_sub_ab((V4 *)v20, (V4 *)v0, (V4 *)(hero_us + 0x570));
                a578 = ((Hero *)hero_us)->f[0x578/4];
                a88 = ((Hero *)hero_us)->f[0x88/4] + v20[2];
                ((Hero *)hero_us)->f[0x88/4] = a88;
                if (a88 < a578) {
                    if (((Hero *)hero_us)->i[0x618/4] < 0x31) {
                        if (a88 < a578) {
                            ((Hero *)hero_us)->f[0x88/4] = a578;
                        }
                    }
                }
            } else {
                vec_sub_ab((V4 *)v20, (V4 *)v0, (V4 *)(hero_us + 0x570));
                ((Hero *)hero_us)->f[0xF0/4] = v20[0];
                ((Hero *)hero_us)->f[0xF4/4] = v20[1];
                ((Hero *)hero_us)->f[0x88/4] = ((Hero *)hero_us)->f[0x88/4] + v20[2];
                vec_sub_ba((V4 *)v30, (V4 *)(hero_us + 0x570), (V4 *)(hero_us + 0x80));
                v30[2] = 0.0f;
                if (func_00388770((s32)v30) > 0.016666668f) {
                    func_00388830((s32)v30, (s32)v30, 0.016666668f);
                }
                ((Hero *)hero_us)->f[0x80/4] = ((Hero *)hero_us)->f[0x80/4] + v30[0];
                ((Hero *)hero_us)->f[0x84/4] = ((Hero *)hero_us)->f[0x84/4] + v30[1];
            }
            if (((Hero *)hero_us)->u[0x25C4/4] == 0x3E) {
                ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.006388889f;
            } else {
                hero_jump_vertical_us();
            }
        } else {
            ((Hero *)hero_us)->i[0x600/4] = 0;
            aK = 0.0f;
            if ((((Hero *)hero_us)->f[0x2838/4] > 0.2f) && (sel27 != 0)) {
                hero_stick_move_vidcomic(1.0f, 0);
                aK = func_003893C8(((Hero *)hero_us)->f[0x1A0/4], ((Hero *)hero_us)->f[0x5EC/4]);
                if (aK > 0.7853982f) {
                    aK = 0.7853982f;
                } else if (aK < -0.7853982f) {
                    aK = -0.7853982f;
                }
            }
            angle_spring((s32)(hero_us + 0x640), aK, (s32)(hero_us + 0x644), 0.015f, 0.3f, 0.0f, 0);
            func_003BEBF8((s32)(hero_us + 0x620), 0.20000002f, 0.004166667f);
            sp104 = ((Hero *)hero_us)->i[0x5D4/4];
            sp108 = ((Hero *)hero_us)->f[0x5D8/4];
            *(u128_t *)v20 = ((Hero *)hero_us)->q[0x80/16];
            spline_advance(((Hero *)hero_us)->i[0x5D0/4], (s32)v20, (s32)&sp104, (s32)&sp108, 0.3f, ((Hero *)hero_us)->i[0x5F4/4]);
            aL = func_00388A28(func_00388800((s32)(hero_us + 0x570), (s32)v20), v20[2] - ((Hero *)hero_us)->f[0x578/4]);
            if (aL > 0.0f) {
                rL = aL * 1.9098593f * -0.041666668f;
                if (aL > 0.2617994f) {
                    ((Hero *)hero_us)->i[0x61C/4] = 0;
                } else if ((aL < 0.13962634f) && (((Hero *)hero_us)->i[0x61C/4] == 0)) {
                    ((Hero *)hero_us)->i[0x61C/4] = -1;
                }
            } else {
                rL = -aL * 2.864789f * 0.13333334f;
                if (aL < -0.19198622f) {
                    ((Hero *)hero_us)->i[0x61C/4] = 1;
                } else if ((aL > -0.12217305f) && (((Hero *)hero_us)->i[0x61C/4] == 1)) {
                    ((Hero *)hero_us)->i[0x61C/4] = -1;
                }
            }
            if (((Hero *)hero_us)->f[0x614/4] < rL) {
                func_003BEBF8((s32)(hero_us + 0x614), rL, 0.0022222223f);
            } else {
                func_003BEBF8((s32)(hero_us + 0x614), rL, 0.00055555557f);
            }
            if (((Hero *)hero_us)->f[0x614/4] > 0.20000002f) {
                ((Hero *)hero_us)->f[0x614/4] = 0.20000002f;
            }
            do {
            if (((Hero *)hero_us)->f[0x614/4] < -0.041666668f) {
                ((Hero *)hero_us)->f[0x614/4] = -0.041666668f;
            }
            ((Hero *)hero_us)->f[0x5E4/4] = ((Hero *)hero_us)->f[0x620/4] + ((Hero *)hero_us)->f[0x614/4];
            if (((Hero *)hero_us)->f[0x5E4/4] < 0.0f) {
                ((Hero *)hero_us)->f[0x5E4/4] = 0.0f;
            }
            vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)v0, (V4 *)(hero_us + 0x570));
            vec_sub_ba((V4 *)v20, (V4 *)(hero_us + 0x570), (V4 *)(hero_us + 0x80));
            sp10C = -func_00388770((s32)v20);
            game_spring((s32)&sp10C, (s32)(hero_us + 0x64C), 0.0f, 0.03f, 0.3f, 0.116666675f);
            {
            f32 l2 = func_00388770((s32)v20);
            if (l2 < ((Hero *)hero_us)->f[0x64C/4]) {
                ((Hero *)hero_us)->f[0x64C/4] = l2;
            }
            if (((Hero *)hero_us)->f[0x64C/4] < l2) {
                func_00388830((s32)v20, (s32)v20, ((Hero *)hero_us)->f[0x64C/4]);
            }
            }
            vec_add_ab((V4 *)(hero_us + 0x80), (V4 *)(hero_us + 0x80), (V4 *)v20);
            } while (0);
            {
            f32 a88 = ((Hero *)hero_us)->f[0x88/4];
            f32 a578 = ((Hero *)hero_us)->f[0x578/4];
            if (a88 < a578) {
                if (((Hero *)hero_us)->f[0x33C/4] < 1.0f) {
                    if (a88 < a578) {
                        ((Hero *)hero_us)->f[0x88/4] = a578;
                    }
                }
            }
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x2A) {
            if (((Hero *)hero_us)->i[0x1B8/4] < 0x14) {
                f32 aM;
                aM = func_00389380(((Hero *)hero_us)->f[0x5EC/4], rand_range_signed(0.34906584f, 0.61086524f));
                v40[4] = func_00388960(aM);
                v40[5] = func_00388978(aM);
                v40[6] = 0.0f;
                damage_info_fill((s32)v20, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, 1.0f, (s32)&v40[4]);
                *(u128_t *)&v40[8] = ((Hero *)hero_us)->q[0x80/16];
                v40[10] += 0.6f;
                func_003CF790((s32)&v40[8], 0x10, 1.0f, (s32)((Hero *)hero_us)->ptr[0x25C0/4], (s32)v20);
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
        if ((*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43)) == 0x53) {
            if (level_current_us != 2) {
                hero_loop_sound_start(0, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0);
            } else {
                hero_loop_sound_start(0, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0x17);
            }
            if (D_L30_001DF2C0_004C05F8 & 1) {
                *(u128_t *)v10 = *(u128_t *)v0;
                func_003886E8((s32)v20, (s32)(hero_us + 0x110), 0.4f);
                a76 = func_00389380(((Hero *)hero_us)->f[0x6B0/4], rand_range_signed(0.0f, 0.5235988f));
                r76 = func_0037E250(0.0f, 0.06666667f);
                v20[0] += func_00388960(a76) * r76;
                v20[1] += func_00388978(a76) * r76;
                v20[2] = func_0037E250(0.050000004f, 0.083333336f);
                v20[3] = -0.009722223f;
                particle_spawn_spark_us((s32)v10, (s32)v20, 0, -1.0f, 0.0f);
            }
        }
        spline_nearest(((Hero *)hero_us)->i[0x690/4], (s32)v0, (s32)(hero_us + 0x670), (s32)(hero_us + 0x694), (s32)(hero_us + 0x698), 999.0f, ((Hero *)hero_us)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)hero_us)->i[0x6A0/4] != 0) {
            ((Hero *)hero_us)->i[0x6A0/4]++;
            *(u128_t *)(hero_us + 0xF0) = *(u128_t *)(hero_us + 0x120);
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.0061111115f;
            break;
        }
        spline_advance(((Hero *)hero_us)->i[0x690/4], (s32)v10, (s32)(hero_us + 0x694), (s32)(hero_us + 0x698), ((Hero *)hero_us)->f[0x6A4/4], ((Hero *)hero_us)->i[0x6AC/4]);
        n76 = step_index(((Hero *)hero_us)->i[0x690/4], ((Hero *)hero_us)->i[0x694/4], 1, ((Hero *)hero_us)->i[0x6AC/4]);
        vec_sub_ba((V4 *)v20, (V4 *)((u8 *)((Hero *)hero_us)->i[0x690/4] + n76 * 16 + 0x10), (V4 *)v10);
        if (func_00388770((s32)v20) < 0.001f) {
            if (((Hero *)hero_us)->i[0x694/4] == n76) {
                ((Hero *)hero_us)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero_us)->f[0x6B0/4] = func_00388A28(v20[0], v20[1]);
            ((Hero *)hero_us)->f[0x6B4/4] = func_00388A28(func_003887A0((s32)v20), v20[2]);
        }
        *(u128_t *)(hero_us + 0x680) = *(u128_t *)v20;
        ((Hero *)hero_us)->q[0x190/16] = *(u128_t *)v20;
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x6B0/4];
        hero_turn_towards(0, 0.018f, 0.2f, 0.10762864f);
        func_003BEBF8((s32)(hero_us + 0x6A4), 0.23333335f, 0.0025f);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)v10, (V4 *)(hero_us + 0x670));
        vec_sub_ba((V4 *)v20, (V4 *)(hero_us + 0x670), (V4 *)v0);
        spFC = -func_00388770((s32)v20);
        game_spring((s32)&spFC, (s32)(hero_us + 0x6B8), 0.0f, 0.05f, 0.3f, 0.16666667f);
        l76 = func_00388770((s32)v20);
        if (l76 < ((Hero *)hero_us)->f[0x6B8/4]) {
            ((Hero *)hero_us)->f[0x6B8/4] = l76;
        }
        if (((Hero *)hero_us)->f[0x6B8/4] < l76) {
            func_00388830((s32)v20, (s32)v20, ((Hero *)hero_us)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(hero_us + 0x80), (V4 *)(hero_us + 0x80), (V4 *)v20);
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.04f, 0.2f, 0.104719765f);
        if (((Hero *)hero_us)->b[0x25F4] != 2) {
            StepAngleTowardTarget((s32)(hero_us + 0x94), 0, 0.0f, 0.07853982f);
        }
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0x500), (V4 *)(hero_us + 0x80));
        func_003BF640((s32)(hero_us + 0xF0), 0.06666667f);
        func_003BEBF8((s32)(hero_us + 0x530), ((Hero *)hero_us)->f[0x88/4], 0.050000004f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.02f, 0.2f, 0.07853982f);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0x500), (V4 *)(hero_us + 0x80));
        func_003BF640((s32)(hero_us + 0xF0), 0.028333336f);
        func_003BEBF8((s32)(hero_us + 0x530), ((Hero *)hero_us)->f[0x88/4], 0.050000004f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.02f, 0.2f, 0.07853982f);
        vec_sub_ab((V4 *)(&v40[8]), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x19) {
            func_00388758((s32)v40, (s32)hero_us + 0x2E0, (s32)(&v40[8]));
        } else {
            func_00388758((s32)v40, (s32)(&v40[8]), (s32)hero_us + 0x2E0);
        }
        func_00388830((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((V4 *)(&v40[4]), (V4 *)(hero_us + 0x80), (V4 *)v40);
        if (hero_detect_ledge_us((s32)hero_us + 0x80, (s32)hero_us + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)(&v40[4]), (s32)hero_us + 0x90, (s32)v0) != 0) {
            vec_sub_ba((V4 *)(hero_us + 0xF0), (V4 *)v0, (V4 *)(hero_us + 0x80));
            func_00388830((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, hero_ledge_shimmy_frame_speeds_vidcomic_us[(s32)((Hero *)hero_us)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x2C) {
            f32 p2C;
            p2C = 0.0f;
            if (((Hero *)hero_us)->f[0x33C/4] > 4.0f) {
                p2C = 0.43633232f;
            }
            *(u128_t *)v0 = ((Hero *)hero_us)->q[0x90/16];
            angle_spring((s32)&v0[1], p2C, (s32)(hero_us + 0xA4), 0.02f, 0.3f, 0.043633234f, 0);
            angle_spring((s32)v0, 0.0f, (s32)(hero_us + 0xA0), 0.02f, 0.3f, 0.043633234f, 0);
            hero_rotate_about_centre(((Hero *)hero_us)->f[0xA0/4], ((Hero *)hero_us)->f[0xA4/4], 0.0f);
            if (((Hero *)hero_us)->f[0x33C/4] > 1.0f) {
                ((Hero *)hero_us)->i[0x25C8/4] = 1;
            }
        }
        hero_walk_target_us();
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
        }
        hero_body_twist_us();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0xA00/4]);
        if (hero_up_component((s32)hero_us + 0xF0) < -0.8333334f) {
            hero_set_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -0.8333334f);
        }
        break;
    case 0x79:
        ((Hero *)hero_us)->c[0x25ED] = 1;
        func_003BEBF8((s32)hero_us + 0xA08, ((Hero *)hero_us)->f[0xA10/4], 0.0024240685f);
        func_003BEBF8((s32)hero_us + 0xA0C, ((Hero *)hero_us)->f[0xA14/4], 0.0024240685f);
        hero_rotate_about_centre(((Hero *)hero_us)->f[0xA08/4], ((Hero *)hero_us)->f[0xA0C/4], 0.0f);
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.9f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0xA00/4]);
        if (hero_up_component((s32)hero_us + 0xF0) < -0.8333334f) {
            hero_set_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -0.8333334f);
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
        oB0 = ((Hero *)hero_us)->f[0x1A0/4];
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)D_L30_001E22D8_004C05F8)->f[0];
        hero_turn_towards(0, 0.008f, 0.3f, 0.072722055f);
        ((Hero *)hero_us)->f[0x1A0/4] = oB0;
        hero_air_steer_us(0.004166667f);
        hero_root_spring_set_gains(0.017f, 0.33f);
        hero_waist_spring_set_gains(kB0, qB0);
        hero_chest_spring_set_gains(kB0, qB0);
        hero_neck_spring_set_gains(0.008f, qB0);
        dB0 = ((Hero *)hero_us)->f[0x1A8/4] * 0.7f;
        if (dB0 > 1.2f) {
            dB0 = 1.2f;
        } else if (dB0 < -1.2f) {
            dB0 = -1.2f;
        }
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = -dB0 * 0.52f;
        if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] > 0.28f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = 0.28f;
        } else if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] < -0.28f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = -0.28f;
        }
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = dB0 * 1.2f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x118/4] = dB0 * 0.58f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x1C0/4] = dB0 * -0.28f;
        if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] > 0.6f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = 0.6f;
        } else if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] < -0.6f) {
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x278/4] = -0.6f;
        }
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x270/4] = fabs_asm(dB0) * 0.16f;
        ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = func_00389380(((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4], -0.12217305f);
        if (((Hero *)hero_us)->f[0x2838/4] > 0.1f) {
            yB0 = func_003893C8(((Hero *)hero_us)->f[0x1A0/4], ((Hero *)hero_us)->f[0x98/4]);
            sB0 = ((Hero *)hero_us)->f[0x2838/4] * 0.61086524f;
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = -func_00388978(yB0) * sB0;
            ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = func_00389380(((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4], func_00388960(yB0) * sB0);
            if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] > 0.47123888f) {
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = 0.47123888f;
            } else if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] < -0.47123888f) {
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x60/4] = -0.47123888f;
            }
            if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] > 0.47123888f) {
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = 0.47123888f;
            } else if (((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] < -0.47123888f) {
                ((Hero *)hero_joint_springs_vidcomic_us)->f[0x64/4] = -0.47123888f;
            }
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.019444445f);
        if (hero_up_component((s32)hero_us + 0xF0) < -0.18333334f) {
            hero_set_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -0.18333334f);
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
            s32 t279C = ((Hero *)hero_us)->i[0x279C/4];
            if (t279C != -1) {
                u8 *o = (u8 *)sound_slots_base_us + (t279C << 7);
                if ((*(void **)(o + 0xDC) == ((Hero *)hero_us)->ptr[0x25C0/4]) && (*(u8 *)(o + 0xD0) != 0)) {
                    func_0039FB08(t279C);
                }
            }
            ((Hero *)hero_us)->i[0x279C/4] = -1;
            hero_loop_sound_start(3, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 2);
        } else {
            s32 t2798 = ((Hero *)hero_us)->i[0x2798/4];
            if (t2798 != -1) {
                u8 *o = (u8 *)sound_slots_base_us + (t2798 << 7);
                if ((*(void **)(o + 0xDC) == ((Hero *)hero_us)->ptr[0x25C0/4]) && (*(u8 *)(o + 0xD0) != 0)) {
                    func_0039FB08(t2798);
                }
            }
            ((Hero *)hero_us)->i[0x2798/4] = -1;
            hero_loop_sound_start(4, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0xD);
        }
        g8 = 0.050000004f;
        if (((Hero *)hero_us)->i[0x1318/4] == 3) {
            g8 = 0.083333336f;
        }
        h8 = ((Hero *)hero_us)->f[0x284C/4];
        m8 = 0.72f;
        if (h8 != 0.0f) {
            m8 = h8;
        }
        sp8 = hero_up_component((s32)hero_us + 0xF0);
        hero_stick_move_vidcomic(g8, 0);
        hero_turn_towards(0, 0.025f, 0.3f, 0.20943953f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_velocity_along(99999.0f);
        hero_body_twist_us();
        hero_remove_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0);
        game_spring((s32)&sp8, (s32)hero_us + 0xA18, -g8 * m8, 0.025f, 0.3f, 0.28333336f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -sp8);
        if (((Hero *)hero_us)->f[0x88/4] < ((Hero *)hero_us)->f[0x460/4]) {
            func_003BEBF8((s32)hero_us + 0x460, ((Hero *)hero_us)->f[0x88/4], 0.06666667f);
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
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x1B) && (((Hero *)hero_us)->h[0x2884/2] == 0) && (((Hero *)hero_us)->i[0x1318/4] == 3)) {
            if (anim_frame_crossed(10.0f) != 0) {
                hero_play_sound(4, 0);
            }
        }
        if ((((Hero *)hero_us)->h[0x4F8/2] != 0) && (((Hero *)hero_us)->b[0x1474] != 0)) {
            ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0x1B4/4];
        } else if (((Hero *)hero_us)->u[0x25C4/4] == 0x69) {
            ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0x1B4/4];
            if ((((Hero *)hero_us)->b[0x46C] != 0) && (((Hero *)hero_us)->f[0x1B4/4] > 0.10283334f)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.10283334f;
            }
        } else {
            if (((Hero *)hero_us)->b[0x46C] != 0) {
                hero_stick_move_vidcomic(0.10283334f, 0);
            }
            hero_stick_move_vidcomic(((Hero *)hero_us)->f[0x474/4], 0);
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x12) {
            if (((Hero *)hero_us)->i[0x1B8/4] == 0x14) {
                hero_water_splash_us(3, 0x10, 1);
                if (D_L30_001E0790_004C05F8 != 0) {
                    water_grid_disturb(D_L30_001E0790_004C05F8, D_L30_001E0798_004C05F8, 0, ((Hero *)hero_us)->f[0x80/4], ((Hero *)hero_us)->f[0x84/4], 0.4f, 0.35f);
                }
            }
            v7 = ((Hero *)hero_us)->f[0xC18/4];
            if ((v7 >= 4.0f) && (v7 <= 7.0f)) {
                hero_spawn_motion_particles(7, 0, 0);
            }
        }
        end7 = ((Hero *)hero_us)->h[0x47C/2];
        t7 = ((Hero *)hero_us)->i[0x1B8/4];
        if (t7 == end7) {
            *(u128_t *)(&((Hero *)hero_us)->q[0x430/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]);
        }
        if ((((Hero *)hero_us)->b[0x46C] != 0) || ((t7 < end7) && (st7 = ((Hero *)hero_us)->u[0x25C4/4], (st7 != 0xB)) && (st7 != 0x10) && (st7 != 0xC) && (st7 != 0x11) && (st7 != 0x1B) && (st7 != 0x48))) {
            if (((Hero *)hero_us)->h[0x4F8/2] != 0) {
                hero_ground_move();
                if ((((Hero *)hero_us)->u[0x25C4/4] == 0xA) && (((Hero *)hero_us)->i[0x1B8/4] < 10) && (((Hero *)hero_us)->f[0x178/4] < 0.116666675f)) {
                    f32 push7 = 0.011666667f;
                    ((Hero *)hero_us)->f[0xF0/4] += func_00388960(((Hero *)hero_us)->f[0x98/4]) * push7;
                    ((Hero *)hero_us)->f[0xF4/4] += func_00388978(((Hero *)hero_us)->f[0x98/4]) * push7;
                    ((Hero *)hero_us)->q[0x140/16] = ((Hero *)hero_us)->q[0xF0/16];
                }
            } else {
            if (((Hero *)hero_us)->b[0x25E4] != 5) {
                hero_turn_towards(0, 0.015f, 0.2f, 0.25016388f);
            }
            keep7 = ((Hero *)hero_us)->f[0x1B4/4];
            if (((Hero *)hero_us)->b[0x46C] >= 2) {
                ((Hero *)hero_us)->f[0x1B4/4] = keep7 * 0.4f;
            }
            if ((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) {
                hero_velocity_along(((Hero *)hero_us)->f[0x1438/4]);
            } else {
                hero_velocity_along(99999.0f);
            }
            ((Hero *)hero_us)->f[0x1B4/4] = keep7;
            if (((Hero *)hero_us)->b[0x46C] != 1) {
                hero_approach_speed(((Hero *)hero_us)->f[0x4D0/4], ((Hero *)hero_us)->f[0x4D4/4]);
            }
            if (((Hero *)hero_us)->b[0x46C] != 0) {
                if (hero_pad_us->i[0x1D4/4] != 0) {
                    if (((Hero *)hero_us)->h[0x36A/2] != 0) {
                        ((Hero *)hero_us)->f[0x1B4/4] = 0.0f;
                    }
                }
                if (((Hero *)hero_us)->b[0x46C] != 0) {
                    hero_decay_residual(((Hero *)hero_us)->f[0x4D4/4]);
                }
            }
            hero_push_decay(0.5f, 0.033333335f);
            if (((Hero *)hero_us)->u[0x25C4/4] == 9) {
                s32 c9 = ((Hero *)hero_us)->i[0x1B8/4];
                if (c9 < (((Hero *)hero_us)->h[0x47C/2] + 4)) {
                    hero_offset_forward((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), (f32) c9 * 0.0044444446f);
                }
            }
            if (((Hero *)hero_us)->u[0x25C4/4] == 0xA) {
                s32 cA = ((Hero *)hero_us)->i[0x1B8/4];
                if (cA < 0x22) {
                    hero_offset_forward((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), (f32) cA * 0.014722222f);
                }
            }
            if ((((Hero *)hero_us)->i[0x1B8/4] < 10) && (((Hero *)hero_us)->f[0x2838/4] > 0.2f)) {
                *(u128_t *)(v0) = *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]);
                hero_offset_up((s32)v0, (s32)v0, 0.5f);
                hero_offset_forward((s32)v10, (s32)v0, 0.95f);
                if (func_003CE740((s32)v0, (s32)v10, 4, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0) != 0) {
                    ((Hero *)hero_us)->h[0x4F4/2] = 1;
                }
            }
            }
        } else {
            hero_state_movement_vidcomic();
            if (((Hero *)hero_us)->u[0x25C4/4] == 0x12) {
                cap7 = func_003887A0((s32)(hero_us + 0xF0));
                if (cap7 > 0.06166667f) {
                    cap7 = 0.06166667f;
                }
                func_00388880((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), cap7);
            }
        }
        {
        f32 a338 = ((Hero *)hero_us)->f[0x338/4];
        f32 a460 = ((Hero *)hero_us)->f[0x460/4];
        if (a460 < a338) {
            f32 n460 = a460 + 0.10000001f;
            ((Hero *)hero_us)->f[0x460/4] = n460;
            if (a338 < n460) {
                ((Hero *)hero_us)->f[0x460/4] = a338;
            }
        }
        }
        {
        f32 a88 = ((Hero *)hero_us)->f[0x88/4];
        if (a88 < ((Hero *)hero_us)->f[0x460/4]) {
            ((Hero *)hero_us)->f[0x460/4] = a88;
        }
        }
        if ((((Hero *)hero_us)->h[0x47C/2] < ((Hero *)hero_us)->i[0x1B8/4]) && (hero_up_component((s32)(hero_us + 0xF0)) < 0.001f) && ((((Hero *)hero_us)->b[0x46D] == 0) || (((Hero *)hero_us)->i[0x1B8/4] > ((Hero *)hero_us)->i[0x404/4])) && ((((Hero *)hero_us)->u[0x25C4/4] != 0xE) || (((Hero *)hero_us)->i[0x1B8/4] >= 0x12))) {
            f32 a428 = ((Hero *)hero_us)->f[0x428/4];
            ((Hero *)hero_us)->b[0x46E] = 1;
            if (a428 != 0.0f) {
                ((Hero *)hero_us)->f[0x4F0/4] = a428;
            }
        }
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_body_twist_us();
        }
        if (((Hero *)hero_us)->b[0x25E4] == 1) {
            hero_body_twist_clank_us();
        }
        st7 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((st7 == 0x10) || (st7 == 0xD)) {
            if (camera_setting_us[0] != 2) {
                update_moby_transform_history((s32)(hero_us + 0x1B90), (((Hero *)hero_us)->i[0x1B8/4] < 0xD) ? 0 : 2);
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x86) {
            update_moby_transform_history((s32)(hero_us + 0x1B90), (((Hero *)hero_us)->i[0x1B8/4] < 0xE) ? 0 : 2);
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x10) && (((Hero *)hero_us)->i[0x1B8/4] >= 9) && (((Hero *)hero_us)->f[0xC18/4] < 28.0f)) {
            hero_point_local((s32)v0, 0.8f, 0.0f, 0.3f, 1);
            n7 = func_003CF790((s32)v0, 0, 0.9f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
            if (n7 != 0) {
                func_003886E8((s32)v10, (s32)hero_us + 0x110, 7.0f);
                for (i7 = 0; i7 < n7; i7++) {
                    if (func_003BF5E0(((s32 *)D_L30_001ED080_004C05F8)[i7]) != 0) {
                        damage_queue_add(((s32 *)D_L30_001ED080_004C05F8)[i7], (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32)hero_us + 0x80, (s32)v10, 1.0f);
                    }
                }
            }
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x38) && (((Hero *)hero_us)->b[0x46E] == 0) && (((Hero *)hero_us)->f[0xF8/4] > 0.025000002f)) {
            hero_burn_particles();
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
        sp16 = hero_frame_length_xy((s32)(hero_us + 0xF0));
        dec16 = 0.0011111111f;
        if ((((Hero *)hero_us)->h[0x36E/2] == 0) && (((Hero *)hero_us)->i[0x1B8/4] >= 11)) {
            dec16 = 0.0027777778f;
        }
        sp16 = sp16 - dec16;
        if (sp16 < 0.0f) {
            sp16 = 0.0f;
        }
        if (((Hero *)hero_us)->b[0x1479] != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, sp16);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.004f);
        }
        break;
    case 0x91:
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.38333336f;
        }
        break;
    case 0x66:
        {
        f32 len66;
        f32 sc66;
        s32 n66;
        s32 i66;
        void *o66;
        vec_sub_ab((V4 *)v0, (V4 *)(hero_us + 0x1B40), (V4 *)(hero_us + 0x80));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(v0[0], v0[1]);
        if (D_L30_001D673C_004C05F8 != 0) {
            len66 = func_00388770((s32)v0);
        } else {
            len66 = func_003887A0((s32)v0);
        }
        if (len66 > 0.3f) {
            if (D_L30_001D673C_004C05F8 != 0) {
                Hero *g66 = (Hero *)hero_us;
                g66->f[0x2838/4] = 1.0f;
                *(u128_t *)(&g66->q[0x190/16]) = *(u128_t *)(&g66->q[0x1B60/16]);
                g66->f[0x1B0/4] = len66;
                if (len66 < hero_state66_pull_params_vidcomic_us[2]) {
                    g66->f[0x1B0/4] = hero_state66_pull_params_vidcomic_us[1] * 0.016666668f;
                } else {
                    g66->f[0x1B0/4] = hero_state66_pull_params_vidcomic_us[5] * 0.016666668f;
                }
            } else {
                Hero *h66 = (Hero *)hero_us;
                h66->f[0x2838/4] = 1.0f;
                h66->f[0x1A0/4] = func_00388A28(v0[0], v0[1]);
                h66->f[0x1B0/4] = len66;
                if (len66 < hero_state66_pull_params_vidcomic_us[2]) {
                    h66->f[0x1B0/4] = hero_state66_pull_params_vidcomic_us[1] * 0.016666668f;
                } else {
                    h66->f[0x1B0/4] = hero_state66_pull_params_vidcomic_us[5] * 0.016666668f;
                }
            }
            if (((Hero *)hero_us)->b[0x25E4] == 1) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.015000001f;
            }
        } else {
            if (D_L30_001D673C_004C05F8 != 0) {
                ((Hero *)hero_us)->f[0x2838/4] = 1.0f;
                *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x1B60/16]);
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
            } else {
                ((Hero *)hero_us)->f[0x2838/4] = 1.0f;
                ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x1B4C/4];
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
            }
        }
        sc66 = 1.0f;
        if (((Hero *)hero_us)->b[0x25E4] == 3) {
            hero_turn_towards(0, 0.03f, 0.3f, 0.13671747f);
        } else if (((Hero *)hero_us)->b[0x25E4] == 1) {
            hero_turn_towards(0, 0.03f, 0.3f, 0.1308997f);
        } else if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_turn_towards(0, 0.03f, 0.3f, 0.1308997f);
        }
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_body_twist_us();
        }
        hero_approach_speed(sc66 * 0.010277778f, 0.008333334f);
        if (D_L30_001D673C_004C05F8 != 0) {
            hero_velocity_set_direction((s32)(hero_us + 0x190));
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_wall_slide_vidcomic(0);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        *(u128_t *)v10 = *(u128_t *)(&((Hero *)hero_us)->q[0xE0/16]);
        n66 = func_003CF790((s32)v10, 0, ((Hero *)hero_us)->f[0x284/4] + 0.2f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
        for (i66 = 0; i66 < n66; i66++) {
            o66 = ((void **)D_L30_001ED080_004C05F8)[i66];
            if ((o66 != 0) && (*(s16 *)((u8 *)o66 + 0xAA) == 0xCB)) {
                damage_queue_add((s32)o66, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32)hero_us + 0xE0, (s32)D_L30_001D66B0_004C05F8, 100.0f);
            }
        }
        }
        break;
    case 0x67:
        vec_sub_ab((V4 *)v0, (V4 *)(hero_us + 0x1B40), (V4 *)(hero_us + 0x80));
        if (func_00388730((s32)v0, (s32)(hero_us + 0x160)) < 0.0f) {
            qzero((V4 *)(hero_us + 0x160));
        }
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.0075000003f);
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0x68:
        qzero((V4 *)(hero_us + 0xF0));
        ((Hero *)hero_us)->i[0x1B4/4] = 0;
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_wall_slide_vidcomic(0);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0x6A:
        qzero((V4 *)hero_intended_velocity_us);
        if (((Hero *)(hero_intended_velocity_us - 0xF0))->f[0x354/4] - ((Hero *)(hero_intended_velocity_us - 0xF0))->f[0x88/4] > (f32)((Hero *)(hero_intended_velocity_us - 0xF0))->i[0x1B70/4] * 0.5f) {
            hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
            hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, 0.004166667f);
        } else {
            hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
            hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, 0.016666668f);
        }
        break;
    case 0x7D:
        qzero((V4 *)hero_intended_velocity_us);
        hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
        hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, 0.016666668f);
        break;
    case 0x7E:
        hero_sink_smoke();
        qzero((V4 *)hero_intended_velocity_us);
        hero_remove_up_component((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us);
        hero_lower_along_up((s32)hero_intended_velocity_us, (s32)hero_intended_velocity_us, 0.016666668f);
        break;
    case 0x7F:
        qzero((V4 *)hero_intended_velocity_us);
        ((f32 *)hero_intended_velocity_us)[2] = -0.0058333334f;
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0x4D:
        {
        Rec2C *rec;
        s32 tgt;
        f32 d;
        s32 side;
        f32 sp4D;
        tgt = ((Hero *)hero_us)->i[0xBC4/4];
        rec = &hero_attack_rows_vidcomic_us[((Hero *)hero_us)->h[0xBDC/2]];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        sp4D = 0.075f;
        if (tgt != 0) {
            d = func_00388800((s32)hero_us + 0x80, tgt + 0x10);
            if (d > 1.1f) {
                sp4D = 0.125f;
            }
            if (d > 0.7f) {
                sp4D = 0.095f;
            }
        }
        if (rec->w[1] == 0) {
            if (((Hero *)hero_us)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero_us)->f[0x1B0/4] = sp4D;
            }
        } else if (rec->w[1] == 1) {
            if (((Hero *)hero_us)->f[0xC18/4] < 7.5f) {
                ((Hero *)hero_us)->f[0x1B0/4] = sp4D;
            }
        }
        if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && ((f32)rec->w[7] <= ((Hero *)hero_us)->f[0xC18/4]) && (((Hero *)hero_us)->f[0xC18/4] <= (f32)rec->w[8])) {
            side = 2;
            if (rec->w[1] == 1) {
                side = 0;
            }
            func_003BDA38((s32)((Hero *)hero_us)->ptr[0x25C0/4], side, (s32)v10);
            func_003BDA38((s32)((Hero *)hero_us)->ptr[0x25C0/4], side | 1, (s32)v20);
            vec_add_ab((V4 *)v0, (V4 *)v10, (V4 *)v20);
            func_003886E8((s32)v0, (s32)v0, 0.5f);
            ball_damage_pushed((s32)((Hero *)hero_us)->ptr[0x25C0/4], 0.25f, (s32)v0, 0x10000, 1.0f, 1.0f, 0, 1, 0);
        }
        func_003BEBF8((s32)hero_us + 0xC00, 1.0f, 0.2f);
        if ((((Hero *)hero_us)->i[0xBC8/4] != 0) || (((Hero *)hero_us)->i[0xBC4/4] != 0)) {
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            hero_turn_towards(0, 0.05f, 0.2f, 0.28216156f);
        } else {
            hero_auto_aim(3.0f, 0.7853982f, 0.7853982f);
        }
        hero_approach_speed(0.010277778f, 0.007777778f);
        if (((Hero *)hero_us)->i[0xBC8/4] != 0) {
            if (((Hero *)hero_us)->b[0x25F4] == 2) {
                hero_velocity_set_direction((s32)hero_us + 0xBA0);
            } else {
                hero_velocity_along(((Hero *)hero_us)->f[0xBCC/4]);
            }
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0x118/4] - 0.0069444445f;
            hero_slide_off_steep_surface();
        } else {
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.015000001f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move_vidcomic(0.033333335f, 0);
        hero_turn_towards(0, 0.04f, 0.2f, 0.1658063f);
        hero_approach_speed(0.004166667f, 0.0019444445f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0));
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.024000002f);
        break;
    case 0x4E:
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x34C/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.09166667f;
        hero_air_steer_us(0.0069444445f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.005f);
        break;
    case 0x4F:
        qzero((V4 *)(hero_us + 0xF0));
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0033333334f);
        break;
    case 0x41:
        hero_stick_move_vidcomic(0.055000003f, 0);
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0033333334f);
        if (((Hero *)hero_us)->f[0xF8/4] < -0.16666667f) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.16666667f;
        }
        break;
    case 0x44:
        if (((Hero *)hero_us)->f[0xF8/4] > 0.0f) {
            hero_rotate_about_centre(0.0f, 0.20943953f, 0.0f);
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0055555557f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 a40;
        f32 c40;
        f32 m40;
        f32 b40;
        hero_stick_move_vidcomic(0.055000003f, 0);
        c40 = 0.1658063f;
        a40 = 0.033f;
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            c40 = 0.1948951f;
            a40 = 0.037f;
        }
        hero_turn_towards(0, a40, 0.15f, c40);
        hero_approach_speed(0.010277778f, 0.008333334f);
        if (((Hero *)hero_us)->f[0x174/4] < 0.011666667f) {
            ((Hero *)hero_us)->b[0x3EC] = 1;
            if ((fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 1.7453293f) && (((Hero *)hero_us)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero_us)->b[0x3EF] = 1;
            }
        }
        m40 = pad_stick_angle_back(0, 0);
        if (func_00389468(m40, pad_stick_angle_back(2, 0)) > 2.6179938f) {
            if ((fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 1.2217305f) && (((Hero *)hero_us)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero_us)->b[0x3EF] = 1;
                ((Hero *)hero_us)->b[0x3EC] = 1;
            }
        }
        if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) < 0.08726646f) {
            ((Hero *)hero_us)->b[0x3EC] = 0;
        }
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) < 0.06981317f) {
                ((Hero *)hero_us)->b[0x3EF] = 0;
            }
            if (((Hero *)hero_us)->b[0x3EF] != 0) {
                b40 = 0.055000003f - fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) * 0.06666667f / 3.1415927f;
                if (b40 < 0.0f) {
                    b40 = 0.0f;
                }
                if (b40 < ((Hero *)hero_us)->f[0x1B0/4]) {
                    ((Hero *)hero_us)->f[0x1B0/4] = b40;
                }
            }
        }
        if (((Hero *)hero_us)->b[0x3EC] != 0) {
            hero_velocity_along(((Hero *)hero_us)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        }
        break;
    case 0x42:
        {
        f32 var_f12_r4;
        var_f12_r4 = func_003887A0((s32)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            var_f12_r4 *= 0.95f;
        } else {
            var_f12_r4 *= 0.8f;
        }
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), var_f12_r4);
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x30, 0.0061111115f);
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.004f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        ((Hero *)hero_us)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.02f, 0.2f, 0.07853982f);
        vec_sub_ab((V4 *)(&v40[8]), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x49) {
            func_00388758((s32)v40, (s32)hero_us + 0x2E0, (s32)(&v40[8]));
        } else {
            func_00388758((s32)v40, (s32)(&v40[8]), (s32)hero_us + 0x2E0);
        }
        func_00388830((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((V4 *)(&v40[4]), (V4 *)(hero_us + 0x80), (V4 *)v40);
        if (hero_detect_ledge_us((s32)hero_us + 0x80, (s32)hero_us + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)(&v40[4]), (s32)hero_us + 0x90, (s32)v0) != 0) {
            vec_sub_ba((V4 *)(hero_us + 0xF0), (V4 *)v0, (V4 *)(hero_us + 0x80));
            func_00388830((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, hero_state49_sidestep_frame_speeds_vidcomic_us[(s32)((Hero *)hero_us)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x9D:
        qzero((V4 *)(hero_us + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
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
        if (func_00389468(((Hero *)hero_us)->f[0x98/4], 0.0f) < 1.5707964f) {
            ((Hero *)hero_us)->f[0x1A0/4] = 0.0f;
        } else {
            ((Hero *)hero_us)->f[0x1A0/4] = 3.1415927f;
        }
        hero_turn_towards(0, 0.057f, 0.27f, 0.39851686f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.0035f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0xAB:
        {
        f32 vAB;
        f32 sAB;
        s32 rAB;
        func_003BEBF8((s32)(hero_us + 0x80), *(f32 *)((u8 *)((Hero *)hero_us)->ptr[0x1B30/4] + 0x10), 0.18333334f);
        sAB = ((Hero *)hero_us)->f[0x2264/4];
        qzero((V4 *)(hero_us + 0xF0));
        vAB = vidcomic_climb_speed_us * 0.016666668f;
        rAB = 0;
        if (fabs_asm(sAB) > 0.3f) {
            if (sAB > 0.0f) {
                s32 *pAB;
                s32 iAB;
                ((Hero *)hero_us)->f[0xF8/4] = vAB;
                pAB = (s32 *)((Hero *)hero_us)->ptr[0x1B30/4];
                rAB = 1;
                iAB = (pAB[0] - 1) * 16;
                if (*(f32 *)((u8 *)pAB + iAB + 0x18) - 0.1f < ((Hero *)hero_us)->f[0x88/4]) {
                    ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
                }
            } else {
                rAB = -1;
                ((Hero *)hero_us)->f[0xF8/4] = -vAB * 2.0f;
            }
        }
        if (rAB == 0) {
            u8 cAB = *(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43);
            if ((cAB != 0x36) && (cAB != 0x3D)) {
                hero_anim_set(0x36, 0, 9.0f);
            }
            if (((Hero *)hero_us)->i[0xC08/4] & 2) {
                if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) == 0x36) {
                    if (func_0037E208(0, 100) > 0x46) {
                        hero_anim_set(0x3D, 0, 11.0f);
                    }
                } else {
                    if (func_0037E208(0, 100) > 0x46) {
                        hero_anim_set(0x36, 0, 11.0f);
                    }
                }
            }
        } else if (rAB == 1) {
            if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x37) {
                hero_anim_set(0x37, 7, 5.0f);
            }
        } else if (rAB == -1) {
            if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x37) {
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
        spline_nearest(((Hero *)hero_us)->i[0x690/4], (s32)v0, (s32)(hero_us + 0x670), (s32)(hero_us + 0x694), (s32)(hero_us + 0x698), 999.0f, ((Hero *)hero_us)->i[0x6AC/4], 8.0f, 2.5f);
        if (((Hero *)hero_us)->i[0x6A0/4] != 0) {
            ((Hero *)hero_us)->i[0x6A0/4]++;
            *(u128_t *)(hero_us + 0xF0) = *(u128_t *)(hero_us + 0x120);
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.0061111115f;
            break;
        }
        spline_advance(((Hero *)hero_us)->i[0x690/4], (s32)v10, (s32)(hero_us + 0x694), (s32)(hero_us + 0x698), ((Hero *)hero_us)->f[0x6A4/4], ((Hero *)hero_us)->i[0x6AC/4]);
        nAD = step_index(((Hero *)hero_us)->i[0x690/4], ((Hero *)hero_us)->i[0x694/4], 1, ((Hero *)hero_us)->i[0x6AC/4]);
        vec_sub_ba((V4 *)v20, (V4 *)((u8 *)((Hero *)hero_us)->i[0x690/4] + nAD * 16 + 0x10), (V4 *)v10);
        if (func_00388770((s32)v20) < 0.001f) {
            if (((Hero *)hero_us)->i[0x694/4] == nAD) {
                ((Hero *)hero_us)->i[0x6A0/4] = 1;
                break;
            }
        } else {
            ((Hero *)hero_us)->f[0x6B0/4] = func_00388A28(v20[0], v20[1]);
            ((Hero *)hero_us)->f[0x6B4/4] = func_00388A28(func_003887A0((s32)v20), v20[2]);
        }
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x6B0/4];
        hero_turn_towards(0, 0.037f, 0.2f, 0.1658063f);
        func_003BEBF8((s32)(hero_us + 0x6A4), 0.3f, 0.0025f);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)v10, (V4 *)(hero_us + 0x670));
        vec_sub_ba((V4 *)v20, (V4 *)(hero_us + 0x670), (V4 *)v0);
        spAD = -func_00388770((s32)v20);
        game_spring((s32)&spAD, (s32)(hero_us + 0x6B8), 0.0f, 0.057f, 0.2f, 0.33333334f);
        lAD = func_00388770((s32)v20);
        if (lAD < ((Hero *)hero_us)->f[0x6B8/4]) {
            ((Hero *)hero_us)->f[0x6B8/4] = lAD;
        }
        if (((Hero *)hero_us)->f[0x6B8/4] < lAD) {
            func_00388830((s32)v20, (s32)v20, ((Hero *)hero_us)->f[0x6B8/4]);
        }
        vec_add_ab((V4 *)(hero_us + 0x80), (V4 *)(hero_us + 0x80), (V4 *)v20);
        }
        break;
    case 0xA8:
    case 0xA9:
        ((Hero *)hero_us)->h[0x1B2A/2] = 2;
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.04f, 0.2f, 0.104719765f);
        if (((Hero *)hero_us)->b[0x25F4] != 2) {
            StepAngleTowardTarget((s32)(hero_us + 0x94), 0, 0.0f, 0.07853982f);
        }
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0x500), (V4 *)(hero_us + 0x80));
        func_003BF640((s32)(hero_us + 0xF0), 0.06666667f);
        func_003BEBF8((s32)(hero_us + 0x530), ((Hero *)hero_us)->f[0x88/4], 0.050000004f);
        break;
    case 0x9C:
    case 0xA1:
        {
        f32 sp9C;
        f32 lim9C;
        hero_stick_move_vidcomic(0.15f, 0);
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_stick_move_vidcomic(0.15f, 0);
            hero_air_steer_us(0.019444445f);
        }
        if (((Hero *)hero_us)->h[0x1B3E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0030555557f);
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015833333f);
        }
        if ((((Hero *)hero_us)->f[0x33C/4] > 0.4f) || (((Hero *)hero_us)->f[0xF8/4] > 0.0f)) {
            if ((*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x3A) || ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 27.0f))) {
                if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
                    vidcomic_start_swing();
                }
            }
        }
        if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x3A) {
            if ((hero_wall_probe(2.5f, 2.0f, &sp9C) != 0) && (hero_wall_probe(0.5f, 2.0f, &sp9C) != 0) && (sp9C < 0.1f) && (((Hero *)hero_us)->b[0x2A7] != 0) && (((Hero *)hero_us)->f[0x2838/4] > 0.8f)) {
                ((Hero *)hero_us)->h[0x1B3E/2] = 1;
            } else {
                ((Hero *)hero_us)->h[0x1B3E/2] = 0;
            }
            if (((Hero *)hero_us)->h[0x1B3E/2] != 0) {
                if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x2A) {
                    hero_anim_set(0x2A, 0, 7.0f);
                }
            } else {
                if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) != 0x2D) {
                    hero_anim_set(0x2D, 0, 8.0f);
                }
            }
        }
        lim9C = -0.5f;
        if (((Hero *)hero_us)->h[0x1B3E/2] != 0) {
            lim9C = -0.16666667f;
        }
        if (((Hero *)hero_us)->f[0xF8/4] < lim9C) {
            ((Hero *)hero_us)->f[0xF8/4] = lim9C;
        }
        }
        break;
    case 0x9B:
        hero_stick_move_vidcomic(0.15f, 0);
        hero_turn_towards(0, 0.057f, 0.27f, 0.39851686f);
        hero_approach_speed(0.027777778f, 0.027777778f);
        hero_velocity_along(((Hero *)hero_us)->f[0x1A0/4]);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0xA6:
        {
        f32 rA6;
        ((Hero *)hero_us)->f[0x1B0/4] = 0.45000002f;
        ((Hero *)hero_us)->h[0x1B20/2] = 0;
        hero_point_local((s32)v10, 2.7f, 0.0f, 0.5f, 1);
        hero_point_local((s32)v0, 2.7f, 0.0f, 2.2f, 1);
        if (func_003CE740((s32)v10, (s32)v0, 2, 0, 0) != 0) {
            ((Hero *)hero_us)->h[0x1B20/2] = 1;
        }
        rA6 = 0.019444445f;
        if (((Hero *)hero_us)->i[0x1B8/4] >= 6) {
            hero_point_local((s32)v0, 2.7f, 0.0f, 0.5f, 1);
            hero_point_local((s32)v10, 2.7f, 0.0f, -1.0f, 1);
            if (func_003CE740((s32)v0, (s32)v10, 2, 0, 0) == 0) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
                rA6 = 0.047222223f;
            }
        }
        if (hero_edge_stop(1.5f, 0.0f, 1.0f) != 0) {
            ((Hero *)hero_us)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)hero_us)->i[0x1B8/4] >= 8) && (((Hero *)hero_us)->b[0x2A7] != 0) && (((Hero *)hero_us)->f[0x170/4] < 0.008333334f)) {
            ((Hero *)hero_us)->h[0x1B22/2] = 1;
        }
        if ((((Hero *)hero_us)->h[0x1B20/2] == 0) && (((Hero *)hero_us)->i[0x1B8/4] >= 8)) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        }
        hero_approach_speed(0.15833333f, rA6);
        hero_velocity_along(((Hero *)hero_us)->f[0x98/4]);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        }
        break;
    case 0x9E:
        {
        f32 s9E;
        f32 d9E;
        s9E = hero_frame_length_xy((s32)(hero_us + 0xF0));
        d9E = 0.0013888889f;
        if ((((Hero *)hero_us)->h[0x36E/2] == 0) && (((Hero *)hero_us)->i[0x1B8/4] >= 11)) {
            d9E = 0.0027777778f;
        }
        s9E -= d9E;
        if (s9E < 0.0f) {
            s9E = 0.0f;
        }
        hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), s9E);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.011111111f);
            hero_slide_off_steep_surface();
        } else {
            ((Hero *)hero_us)->f[0xF8/4] = -0.008333334f;
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move_vidcomic(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.004916667f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667f);
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        break;
    case 0x57:
    case 0x7B:
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x34C/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.09166667f;
        hero_air_steer_us(0.0069444445f);
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)hero_us + 0x130, 0.005f);
        break;
    case 0x58:
        qzero((V4 *)(hero_us + 0xF0));
        break;
    case 0x53:
        hero_stick_move_vidcomic(0.083333336f, 0);
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_state_movement_vidcomic();
        }
        if (((Hero *)hero_us)->h[0x202/2] >= 0x15) {
            ball_damage_pushed((s32)((Hero *)hero_us)->ptr[0x25C0/4], 1.0f, (s32)hero_us + 0x80, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0058333334f);
        if (((Hero *)hero_us)->f[0xF8/4] < -0.25f) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.25f;
        }
        break;
    case 0x52:
        {
        f32 var_f21_r3;
        f32 var_f20_r3;
        f32 var_f2_r3;
        var_f21_r3 = func_00389468(((Hero *)hero_us)->f[0x98/4], ((Hero *)hero_us)->f[0x1A0/4]);
        hero_stick_move_vidcomic(0.083333336f, 0);
        if (((Hero *)hero_us)->f[0x1B0/4] < 0.045833334f) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.045833334f;
        }
        var_f20_r3 = 1.0f;
        var_f20_r3 -= var_f21_r3 * 0.3f;
        var_f2_r3 = ((Hero *)hero_us)->f[0x2838/4] + 0.35f;
        if (var_f20_r3 < 0.0f) {
            var_f20_r3 = 0.0f;
        }
        hero_turn_towards(0, var_f2_r3 * 0.035f, 0.1f, var_f2_r3 * 0.13671747f);
        hero_approach_speed(var_f20_r3 * 0.010277778f, 0.008333334f);
        if ((((Hero *)hero_us)->b[0x3EC] != 0) && (((Hero *)hero_us)->h[0x368/2] == 0)) {
            hero_velocity_along(((Hero *)hero_us)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_vidcomic(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.0069444445f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.015000001f);
        }
        }
        break;
    case 0x55:
        {
        f32 var_f12_r3;
        var_f12_r3 = func_003887A0((s32)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            var_f12_r3 *= 0.99f;
        } else {
            var_f12_r3 *= 0.92f;
        }
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), var_f12_r3);
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x30, 0.0061111115f);
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.004f);
        }
        }
        break;
    case 0x37:
        if (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) == 0x3F) {
            hero_turn_towards(0, 0.137f, 0.25f, 0.20362175f);
        } else {
            hero_turn_towards(0, 1.0f, 0.1f, 0.4072435f);
        }
        break;
    case 0x3C:
    case 0x64:
    case 0x65:
        qzero((V4 *)(hero_us + 0xF0));
        break;
    }
    if (sp114 != ((Hero *)hero_us)->i[0x25C8/4]) {
        ((Hero *)hero_us)->i[0x1C0/4] = 0;
    }
    if (sp118 != (*(u8 *)((u8 *)(temp_fp) + 0x43))) {
        ((Hero *)hero_us)->i[0x1C4/4] = 0;
    }
}


/* localdecomp:end func_L30_004C05F8 */
