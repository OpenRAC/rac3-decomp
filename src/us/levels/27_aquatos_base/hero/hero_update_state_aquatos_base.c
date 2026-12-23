#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L27_004CA9C8 (src/levels/27_aquatos_base/L27_004CA9C8.c) */
/* localdecomp:start func_L27_004C6E30 */
/* `hero_update_state_aquatos_base_us`: the hero's per-frame state machine, small variant (family A1 root,
   docs/contributing/large-function-families.md), a 178-way switch on the state at
   `hero_us`+0x25C4.  21992 bytes, one function, one prologue/epilogue.

   PROVENANCE.  Ported from the matched A1 root src/levels/08_aquatos/L08_004D6580.c (which
   matches retail byte for byte) by aligning the two level-27/level-08 retail bodies: they are
   0.991 the same instruction stream (retail-to-retail: L27 has 44 instructions L08 lacks and
   lacks 50 L08 has).  tools/align.py + tools/relmap.py in the scratch directory produced the
   name map; tools/port.py + tools/port2.py applied it.  What had to change beyond the names:

   - Group 0x00/0x01/... (0x4CAA48): L08 starts it with an `if (b[0x25EA]) `hero_wading_ripples`(0xF,0x1E);`
     that level 27 does not have.
   - Case 0x02/0x75 (0x4CD378): L08 starts it with the `flag`/`b[0x1476]`/`b[0x25EA]` lead-in
     (0xB0 bytes) that level 27 does not have; level 27 starts at the `h[0x1434]` test.
   - Cases 0x6A (0x4CF108) and 0x7D (0x4CF180) exist only in level 27; both were written from
     the level-27 asm in the surrounding style `(s32)`hero_us` + 0xF0`.
   - Two data symbols resolve to another base than the address splat prints at the use site:
     the hero tunables array is D_L27_001DBDC4[] (the `%hi` at the reference is 8 higher), and the
     level-27 object that L08 names D_L08_001E1D58 is D_L27_001E1698 (its uses are +0x368 / -0x368
     around it, i.e. 0x001E1A00 and 0x001E1688).

   BUILD NEEDS (repo files, not edited here):
   - config/levels/text_parts.txt:1632 needs "@ps2as -mvu0-use-vf0-vf2" added (whole file):
     @ps2as because retail builds every float constant inline lui/ori/mtc1 and leaves the $gp
     loads in delay slots (the default assembler gives 4959 diff, the GNU as 4960); the VU0 flag
     because include/vu0.h's helpers use "j" (without it cc1 fails: vf17 spilled for VU_REGS).
   - config/levels/divs_nops.txt:38 currently reads "2 0 2 0 0 2 0 1 0 2 0 2" and must read
     "2 0 2 0 0 2 0 0 0 2 0 2": the 8th div.s follows an mtc1 directly, and Ps2EeAs adds that
     mtc1-hazard nop itself (Matching-Patterns, "div.s right after mtc1 under @ps2as"), so the
     table entry is retail's count (1) minus one.  With the wrong entry the check reports 3210
     diff through a one-word shift from 0x4CB390 on.
   - include/vu0.h: qzero() 19 times (the `sq $0` stores), fabs_asm() 19 times (every abs.s),
     vec_sub_ab/ba and vec_add_ab/ba (28 VU0 triples).  No other asm, no volatile, no #define.
   - The level's hero tunables are one small-data array, D_L27_001DBDC4[] (docs/build/globals.md).
   Notes carried from the L08 file (still true here):
   - Callee prototypes with the float parameters where the original had them.  The EABI gives
     ints and floats their own registers, so the order is invisible to the callee, but the caller
     loads its argument registers in prototype order, which is what the scheduler keeps on ties:
     `ball_damage_pushed` (ptr, f, ptr, int, f, f, int, int, int; as src/levels/shared/L01_004463D0.c
     declares it), func_003CF790 (ptr, int, f, ptr, int; as src/levels/01_veldin/L01_003B8190.c),
     `damage_info_fill` (ptr, ptr, int, f, ptr), `particle_spawn_bubble_us` (ptr, ptr, f, f, int) and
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
extern Hero *hero_pad_us;
extern u8 sound_slots_base_us[];
extern char hero_us[];
extern char usage_records_us[];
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
extern u8 D_L27_001E1680_004C6E30[];
extern u8 D_L27_001E1698[];
extern u8 D_L27_001EC440[];
extern u8 D_L27_002F6C80[];
extern Rec2C D_L27_002F8A10[];
extern u8 D_L27_002F8D30[];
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
extern f32 func_L01_00445208_004C6E30(s32, s32, s32, f32, f32, f32);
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
extern void hero_slide_off_steep_surface(void);
extern void hero_push_decay(f32, f32);
extern f32 hero_forward_dot(s32);
extern void hero_velocity_steer(f32);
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
extern s32 func_L01_0040C1F8(s32, s32, f32);
extern void update_moby_transform_history(s32, s32);
extern void vec_add_dir_from_angles(s32, s32, f32, f32, f32);
extern f32 pad_stick_angle_back(s32, s32);
extern s32 hero_detect_ledge_us(s32, s32, s32);
extern f32 D_L27_002F2340[];
extern f32 D_L27_001DBDC4[] __attribute__((section(".sdata")));
extern s32 zero_vector_phoenix_attack_us[2];
extern f32 func_00388730(s32, s32);
extern void hero_body_twist_us(void);
extern void hero_body_twist_clank_us(void);

extern f32 D_L27_001DA580[];
extern s32 hero_idle_anim(s32);
extern void hero_wall_slide_us(s32);

#include "vu0.h"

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
        hero_push_decay(0.5f, 0.03333333507f);
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        temp_v1 = ((Hero *)hero_us)->u[0x25C4/4];
        if ((temp_v1 == 1) || (temp_v1 == 0x1D)) {
            if (((Hero *)hero_us)->b[0x25E5] != 0) {
                (*(u128_t*)v0) = 0;
                v0[0] = 1.0f;
                func_003888C8((s32) (((void*)hero_us) + 0x190), (s32)((u128_t*)v0), (s32)&D_L27_001E1698[0x368]);
                ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)D_L27_001E1698)->f[0];
                hero_turn_towards(0, 1.0f, 0.0f, 2.90888238f);
                if ((((Hero *)hero_us)->b[0x25EC] != 0) && (((Hero *)hero_us)->i[0x1B8/4] == 120)) {
                    if (((Hero *)usage_records_us)->uh[0xD8/2] < 0xFFFF) {
                        ((Hero *)usage_records_us)->uh[0xD8/2]++;
                    }
                    lim = play_time_ticks_us;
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
                    hero_turn_towards(0, 0.002000000095f, 0.0700000003f, 0.1658062935f);
                }
                if (fabs_asm(((Hero *)hero_us)->f[0x1A4/4]) > 0.005817764439f) {
                    temp_a0_3 = ((Hero *)hero_us)->f[0x1A4/4] < 0.0f;
                    temp_a0_3 += 0xE;
                    if ((*(u8 *)((u8 *)(((Hero *)hero_us)->ptr[0x25C0/4]) + 0x43)) != temp_a0_3) {
                        hero_anim_set(temp_a0_3, 0, 5.0f);
                    }
                    temp_f0 = fabs_asm(((Hero *)hero_us)->f[0x1A4/4]) / 0.0552687645f;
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
                var_f20 = var_f12 * 0.007500000298f;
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
            } else {
                var_f20 = (temp_v1_3 == 4) ? 0.007500000298f : 0.004916667007f;
            }
            hero_approach_speed(0.0f, var_f20);
            qzero((V4 *)(hero_us + 0xF0));
            hero_decay_residual(var_f20);
            if ((((Hero *)hero_us)->b[0x1479] != 0) && (gravity_boots_owned_us[0] != 0)) {
                var_a0_2 = (s32)(hero_us + 0xF0);
                if (((Hero *)hero_us)->f[0x33C/4] > 0.2f) {
                    hero_lower_along_up(var_a0_2, var_a0_2 + 0x30, 0.006111111492f);
                } else {
                    hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0150000006f);
                    if (((Hero *)hero_us)->i[0x35C/4] != 0) {
                        *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x2F0/16]);
                        ((Hero *)hero_us)->f[0x33C/4] = 0.0f;
                        ((Hero *)hero_us)->h[0x36E/2] = 0;
                    }
                }
            } else {
                hero_wall_slide_us(0);
                if (((Hero *)hero_us)->h[0x36E/2] == 0) {
                    hero_lower_along_up((s32) ((void*)hero_us) + 0xF0, (s32) ((void*)hero_us) + 0xF0, 0.0150000006f);
                } else {
                    hero_lower_along_up((s32) ((void*)hero_us) + 0xF0, (s32) ((void*)hero_us) + 0x130, 0.006944444496f);
                    hero_slide_off_steep_surface();
                }
            }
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
                if (D_L27_001DFD90_004C6E30 != 0) {
                    water_grid_disturb(D_L27_001DFD90_004C6E30, D_L27_001DFD98_004C6E30, 0, ((Hero *)hero_us)->f[0x80/4], ((Hero *)hero_us)->f[0x84/4], 0.4f, -0.3f);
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
        f32 minimum;
        var_f12_4 = 0.0f;
        turn = 0.01163552888f;
        if (hero_pad_us->f[0x128/4] < hero_pad_us->f[0x12C/4]) {
            m = hero_pad_us->f[0x12C/4];
        } else {
            m = hero_pad_us->f[0x128/4];
        }
        turn += m * 0.008726647124f;
        minimum = 0.2f;
        if (((hero_pad_us->d[0x1A0/8] & 0xC0) == 0x80) || (((Hero *)hero_us)->i[0x25C8/4] == 1)) {
            var_f12_4 = hero_pad_us->f[0x12C/4] * 1.5f;
            if (var_f12_4 > 1.0f) {
                var_f12_4 = 1.0f;
            }
            if (var_f12_4 < minimum) {
                var_f12_4 = minimum;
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
            if (var_f12_4 < minimum) {
                var_f12_4 = minimum;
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
                lim = play_time_ticks_us;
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
            if ((D_L27_001DE8C0_004C6E30 - ((Hero *)hero_us)->i[0x9D4/4]) < 0x46) {
                ((Hero *)hero_us)->i[0x9D0/4]++;
            }
            ((Hero *)hero_us)->i[0x9D4/4] = D_L27_001DE8C0_004C6E30;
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
        angle_spring((s32) (hero_us + 0x94), var_f12_4, (s32) (hero_us + 0x9A8), 0.015f, 0.200000003f, turn, 0);
        dh = func_003893C8(((Hero *)hero_us)->f[0x94/4], h94);
        hero_stick_move(1.0f, 0);
        hero_turn_towards(0, 0.007000000216f, 0.07999999821f, 0.08726646751f);
        ((Hero *)hero_us)->f[0x9AC/4] = ((Hero *)hero_us)->f[0x1A4/4];
        func_00388398((s32) (hero_us + 0x9B4));
        if (((Hero *)hero_us)->i[0x25C8/4] == 1) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.1000000089f;
        } else if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            if (hero_pad_us->i[0x1A0/4] & 0xA) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.1166666746f;
            } else {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.04666667059f;
            }
        } else {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.05000000447f;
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
            func_00388830((s32)v20, (s32)v20, 0.02500000224f);
            vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)v20);
            v10[2] += 0.03333333507f;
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
                            vec_add_dir_from_angles((s32)v10, (s32)v10, -0.01250000112f, ((Hero *)hero_us)->f[0x98/4], ((Hero *)hero_us)->f[0x94/4]);
                            ((Hero *)hero_us)->h[0x9B8/2] = (0.1166666746f - ((Hero *)hero_us)->f[0x1B4/4]) / 0.1166666746f * 5.0f;
                            particle_spawn_bubble_us((s32)v0, (s32)v10, func_0037E250(6300.0f, 9450.0f), -1.0f, 0x88A0A0A0);
                        }
                    }
                }
            }
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x34) {
            hero_approach_speed(0.003611111082f, 0.002222222276f);
        } else {
            hero_approach_speed(0.001944444492f, 0.001111111138f);
        }
        yaw = func_00389380(-((Hero *)hero_us)->f[0x94/4], 0.0f);
        st32 = ((Hero *)hero_us)->u[0x25C4/4];
        if (st32 == 0x34) {
            func_0037E4B8((s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0x1B4/4], ((Hero *)hero_us)->f[0x98/4], yaw);
        } else if (st32 == 0x32) {
            sp = ((Hero *)hero_us)->f[0x1B4/4] * anim_table_over_step((s32)D_L27_002F8D30, 0x1E) * 5.0f;
            if ((((Hero *)hero_us)->i[0x25D0/4] == 0x34) && (((Hero *)hero_us)->i[0x1B8/4] < 0xF) && (sp < 0.07500000298f)) {
                sp = 0.07500000298f;
            }
            func_0037E4B8((s32)(hero_us + 0xF0), sp, ((Hero *)hero_us)->f[0x98/4], yaw);
        } else if (st32 == 0x33) {
            spE0 = func_00388770((s32) (hero_us + 0x160));
            if (((Hero *)hero_us)->i[0x25D0/4] == 0x34) {
                func_003BEBF8((s32) &spE0, 0.0f, 0.002222222276f);
            } else {
                func_003BEBF8((s32) &spE0, 0.0f, 0.001111111138f);
            }
            func_00388830((s32)(hero_us + 0x160), (s32)(hero_us + 0x160), spE0);
            *(u128_t *)(&((Hero *)hero_us)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x160/16]);
        }
        hero_wall_slide_us(0);
        roll = ((Hero *)hero_us)->f[0x9AC/4] * func_00388960(yaw) * -7.0f;
        angle_spring((s32) (hero_us + 0x90), roll, (s32) (hero_us + 0x9A4), 0.007f, 0.17f, 0.020362176f, 0);
        hero_waist_spring_set_gains(0.009f, 0.22f);
        hero_chest_spring_set_gains(0.04f, 0.2f);
        hero_neck_spring_set_gains(0.02f, 0.2f);
        {
        f32 pit = dh * 47.0f;
        f32 yw;
        f32 rl;
        ((Hero *)D_L27_002F6C80)->f[0x114/4] = pit;
        ((Hero *)D_L27_002F6C80)->f[0x118/4] = roll * 1.5f;
        ((Hero *)D_L27_002F6C80)->f[0x110/4] = roll * 1.4f;
        if (pit > 0.87266463f) {
            ((Hero *)D_L27_002F6C80)->f[0x114/4] = 0.87266463f;
        } else if (pit < -0.87266463f) {
            ((Hero *)D_L27_002F6C80)->f[0x114/4] = -0.87266463f;
        }
        yw = dh * 40.0f;
        rl = roll * 1.1f;
        ((Hero *)D_L27_002F6C80)->f[0x364/4] = 0.03f;
        ((Hero *)D_L27_002F6C80)->f[0x368/4] = 0.22f;
        ((Hero *)D_L27_002F6C80)->f[0x324/4] = yw;
        ((Hero *)D_L27_002F6C80)->f[0x328/4] = rl;
        ((Hero *)D_L27_002F6C80)->f[0x414/4] = 0.03f;
        ((Hero *)D_L27_002F6C80)->f[0x418/4] = 0.22f;
        ((Hero *)D_L27_002F6C80)->f[0x3D4/4] = yw;
        ((Hero *)D_L27_002F6C80)->f[0x3D8/4] = rl;
        }
        }
        break;
    case 0x78:
        {
        s32 t78;
        t78 = 0xA - (((Hero *)hero_us)->i[0x1B8/4] / 3);
        hero_spawn_motion_particles((t78 >= 9) ? 8 : t78, 0, 0);
        ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.9200000167f);
        hero_wall_slide_us(0);
        }
        break;
    case 0x77:
        hero_wading_ripples(0xF, 0x1E);
        ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.9200000167f);
        hero_wall_slide_us(0);
        hero_surface_float_us();
        break;
    case 0x6C:
    case 0x84:
        {
        f32 sp6C;
        s32 t6C;
        sp6C = func_00388770((s32)(hero_us + 0x160));
        func_003BEBF8((s32)&sp6C, 0.0f, 0.001111111138f);
        func_00388830((s32)(hero_us + 0x160), (s32)(hero_us + 0x160), sp6C);
        *(u128_t *)(&((Hero *)hero_us)->q[0xF0/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0x160/16]);
        if (func_00388398((s32)(hero_us + 0x9B0)) == 2) {
            func_003BDA38((s32) ((Hero *)hero_us)->ptr[0x25C0/4], 4, (s32)v0);
            (*(u128_t*)v20) = 0;
            v20[0] = 0.4f;
            func_003888C8((s32)v20, (s32)v20, (s32) (((Hero *)hero_us)->ptr[0x25C0/4] + 0xC0));
            vec_add_ba((V4 *)v0, (V4 *)v0, (V4 *)v20);
            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x110/16]);
            func_00388830((s32)v20, (s32)v20, 0.02500000224f);
            vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)v20);
            v10[2] += 0.03333333507f;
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
        func_003BEBF8((s32)hero_us + 0x9BC, -0.02500000224f, 0.0004166666768f);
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
        if (((Hero *)hero_us)->f[0x174/4] > 0.02500000224f) {
            hero_water_drops(4, 0xC);
        }
        if ((((Hero *)hero_us)->u[0x25C4/4] == 0x35) && (((Hero *)hero_us)->f[0x174/4] > 0.01666666754f)) {
            hero_water_wake(0, 1);
        }
        if (((Hero *)hero_us)->h[0x9CA/2] != 0) {
            ((Hero *)hero_us)->h[0x9CA/2] -= 1;
            t35 = ((Hero *)hero_us)->h[0x9CA/2] >> 3;
            hero_spawn_motion_particles((t35 >= 7) ? 6 : t35, 0, 0);
        }
        ((Hero *)hero_us)->f[0xC00/4] = 0.6f;
        hero_stick_move(0.05000000447f, 0);
        if ((hero_pad_us->i[0x1D4/4] == 0) && (((Hero *)hero_us)->f[0x1B0/4] < 0.02500000224f)) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.02500000224f;
        }
        hero_turn_towards(0, 0.007000000216f, 0.07999999821f, 0.08726646751f);
        func_00388398((s32)(hero_us + 0x728));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x35) {
            if ((hero_pad_us->i[0x1D4/4] != 0) && (((Hero *)hero_us)->i[0x728/4] != 0)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.05000000447f;
            }
            if (fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) > 0.7853982f) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
            }
            hero_approach_speed(0.001111111138f, 0.001388888923f);
            sp35 = ((Hero *)hero_us)->f[0x1B4/4] * anim_table_over_step((s32)D_L27_002F8D30, 0x1E) * 5.5f;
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
        if (((Hero *)hero_us)->b[0x1474] != 0) {
            hero_push_decay(0.7f, 0.0f);
        } else {
            hero_push_decay(0.5f, 0.03333333507f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        hero_approach_speed(0.004916667007f, 0.004916667007f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667007f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x20, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0150000006f);
        }
        if ((anim != -1) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) != 0x31)) {
            hero_anim_set(anim, 0, (f32) blend);
        } else if ((*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x60) & 2) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x42) == 0x31)) {
            hero_anim_set(hero_idle_anim(0), 0, 5.0f);
        }
        }
        break;
    case 0x14:
        {
        s32 hit;
        s32 lim14;
        s32 t14;
        f32 spF8;
        f32 d14;
        f32 rise;
        f32 vy;
        f32 cap;
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) D_L27_002F8A10[((Hero *)hero_us)->h[0xBDC/2]].w[0x18/4])) {
            ((Hero *)hero_us)->c[0x1219] = 2;
        }
        hit = 0;
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        if ((((Hero *)hero_us)->b[0x1478] != 0) || (((Hero *)hero_us)->b[0x1477] != 0) || (((Hero *)hero_us)->b[0x147D] != 0) || (((Hero *)hero_us)->f[0x33C/4] > 4.0f)) {
            hit = 1;
        }
        if (((Hero *)hero_us)->i[0xBC4/4] != 0) {
            vec_sub_ab((V4 *)v0, (V4 *)(((Hero *)hero_us)->i[0xBC4/4] + 0x10), (V4 *)(hero_us + 0x80));
            d14 = hero_frame_length_xy((s32)v0);
            if (((d14 > 2.0f) && (d14 < 5.0f)) || (hit != 0)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.07500000298f;
            }
            hero_approach_speed(0.006944444496f, 0.006944444496f);
            func_00388830((s32)v10, (s32)hero_us, ((Hero *)hero_us)->f[0x1B4/4]);
            hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0f);
            vec_add_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0xF0), (V4 *)v10);
        } else {
            if ((hit != 0) && (((Hero *)hero_us)->i[0x1B8/4] < 0x46)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.07500000298f;
            }
            hero_approach_speed(0.004166666884f, 0.004166666884f);
            hero_frame_set_length_xy((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), ((Hero *)hero_us)->f[0x1B4/4]);
        }
        if ((((Hero *)hero_us)->i[0xBC8/4] != 0) || (((Hero *)hero_us)->i[0xBC4/4] != 0)) {
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, 0.2821615636f);
        } else if (((Hero *)hero_us)->f[0xC18/4] < 25.0f) {
            hero_auto_aim(8.0f, 1.0471976f, 1.0471976f);
        }
        rise = 0.1283333302f;
        if (((Hero *)hero_us)->f[0x33C/4] > 2.25f) {
            rise = 0.06416666508f;
        } else if (((Hero *)hero_us)->f[0x33C/4] > 1.8f) {
            rise = 0.08983332664f;
        }
        if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 23.5f) && (((Hero *)hero_us)->f[0x118/4] < 0.0f) && (((Hero *)hero_us)->h[0x36E/2] != 0)) {
            *(u128_t *)(v0) = *(u128_t *)(&((Hero *)hero_us)->q[0x80/16]);
            hero_raise_along_up((s32)v0, (s32)v0, -0.5f);
            func_00388830((s32)v10, (s32)hero_us, 2.0f);
            damage_info_fill((s32)v30, (s32)((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, 2.0f, (s32)v10);
            v30[3] = 5627.925f;
            (*(u8*)((u8*)v40+9)) = 1;
            (*(u16*)((u8*)v40+10)) = 0x47;
            (*(u8*)((u8*)v40+8)) = 0;
            func_003CF790((s32)v0, 0x10, 0.4f, (s32)((Hero *)hero_us)->ptr[0x25C0/4], (s32)v30);
        }
        if (anim_frame_crossed(25.7f) != 0) {
            rumble_start_id(0x19, 0);
            ((Hero *)hero_us)->h[0x1FA/2] = 0x32;
            if (wrench_pickup_long_range_us[0] != 0) {
                ((Hero *)D_L27_001E1680_004C6E30)->i[0x2C/4] = 0;
                ((Hero *)D_L27_001E1680_004C6E30)->i[0x48/4] = 0x1E;
                ((Hero *)hero_us)->h[0x224/2] = 0x23;
                ((Hero *)D_L27_001E1680_004C6E30)->f[0x40/4] = 0.1f;
            }
        }
        lim14 = 0xE;
        t14 = ((Hero *)hero_us)->i[0x1B8/4];
        if (t14 < 9) {
            vy = hero_up_component((s32)(hero_us + 0xF0));
            spF8 = vy;
            func_003BEBF8((s32)&spF8, rise, 0.04166666791f);
            hero_set_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), spF8);
        } else if (t14 > lim14) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.03611111268f);
            if (hero_up_component((s32)(hero_us + 0xF0)) < 0.0f) {
                ((Hero *)hero_us)->f[0xBE0/4] = 1.0f;
            }
            cap = -0.6166666746f;
            if (D_L27_001D673C_004C6E30 != 0) {
                cap = -1.166666746f;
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
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) D_L27_002F8A10[((Hero *)hero_us)->h[0xBDC/2]].w[0x18/4])) {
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
                    hero_turn_towards(1, 0.05700000003f, 0.200000003f, 0.2821615636f);
                } else {
                    hero_turn_towards(0, 0.05700000003f, 0.200000003f, 0.2821615636f);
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
        if ((((Hero *)hero_us)->i[0xC0C/4] == 0) && (*(u8 *)((u8 *)((Hero *)hero_us)->ptr[0x25C0/4] + 0x43) == 0x1A) && (anim_frame_crossed(33.0f) != 0) && (((Hero *)hero_us)->u[0x25C4/4] == 0x15)) {
            lane = ((Hero *)hero_us)->i[0x1228/4];
            if ((lane == 0x7F) && (ammo_get(-1) != 0)) {
                whip_throw_us();
            } else if ((lane == 0x7F) && (((Hero *)hero_us)->i[0x1228/4] == lane) && (ammo_get(-1) == 0)) {
                hero_change_state_aquatos_base_us(0, 1);
            } else {
                wrench_throw_us();
            }
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)hero_us + 0x130, 0.006944444496f);
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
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
        if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < (f32) D_L27_002F8A10[((Hero *)hero_us)->h[0xBDC/2]].w[0x20/4])) {
            ((Hero *)hero_us)->c[0x1219] = 2;
        }
        tgt13 = ((Hero *)hero_us)->i[0xBC4/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        rec13 = &D_L27_002F8A10[((Hero *)hero_us)->h[0xBDC/2]];
        if ((tgt13 != 0) && (((Hero *)hero_us)->i[0x1B8/4] < 4)) {
            d13 = func_00388800(tgt13 + 0x10, (s32)hero_us + 0x80);
            if (D_L27_001D673C_004C6E30 != 0) {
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
                ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.0733333379f;
            }
            break;
        case 1:
            if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < 9.0f)) {
                if (((Hero *)hero_us)->f[0xC18/4] > 8.0f) {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.05000000447f;
                } else if (((Hero *)hero_us)->f[0xC18/4] > 7.0f) {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.07500000298f;
                } else {
                    ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.09499999881f;
                }
            }
            break;
        case 2:
            if ((((Hero *)hero_us)->i[0xC0C/4] != 0) || (((Hero *)hero_us)->f[0xC18/4] < 12.0f)) {
                ((Hero *)hero_us)->f[0x1B0/4] = ((Hero *)hero_us)->f[0xBD4/4] * 0.06166667119f;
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
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, 0.2821615636f);
        } else {
            go13 = 1;
            if ((rec13->w[1] == 1) && (((Hero *)hero_us)->i[0xC0C/4] == 0) && (((Hero *)hero_us)->f[0xC18/4] > 7.0f)) {
                go13 = 0;
            }
            if (go13 != 0) {
                hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            }
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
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
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        break;
    case 0x7C:
        func_003BEBF8((s32)(hero_us + 0x1B4), 0.0f, 0.006666666828f);
        if (D_L27_001D673C_004C6E30 != 0) {
            func_00388830((s32)(hero_us + 0xF0), (s32)(hero_us + 0xBB0), ((Hero *)hero_us)->f[0x1B4/4]);
            if (((Hero *)hero_us)->f[0x33C/4] > 0.0f) {
                hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0x130), 0.006944444496f);
            } else {
                hero_set_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.0f);
            }
            func_003886E8((s32)(hero_us + 0x190), (s32)(hero_us + 0x190) + 0xA20, -1.0f);
        } else {
            ((Hero *)hero_us)->f[0xF0/4] = func_00388960(((Hero *)hero_us)->f[0xBD0/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            ((Hero *)hero_us)->f[0xF4/4] = func_00388978(((Hero *)hero_us)->f[0xBD0/4]) * ((Hero *)hero_us)->f[0x1B4/4];
            if (((Hero *)hero_us)->f[0x33C/4] > 0.0f) {
                ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0x128/4] - 0.006944444496f;
            } else {
                ((Hero *)hero_us)->f[0xF8/4] = 0.0f;
            }
            ((Hero *)hero_us)->f[0x1A0/4] = func_00389380(((Hero *)hero_us)->f[0xBD0/4], 3.1415927f);
        }
        hero_turn_towards(0, 0.05000000075f, 0.200000003f, 0.2821615636f);
        break;
    case 0x22:
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        if (((Hero *)hero_us)->i[0xBC8/4] != 0) {
            ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0xBCC/4];
            *(u128_t *)(&((Hero *)hero_us)->q[0x190/16]) = *(u128_t *)(&((Hero *)hero_us)->q[0xBA0/16]);
            hero_turn_towards(0, 0.03999999911f, 0.200000003f, 0.2821615636f);
        } else {
            hero_auto_aim(11.0f, 0.87266463f, -1.0f);
        }
        hero_approach_speed(0.008333333768f, 0.009722222574f);
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.0150000006f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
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
        if (!((((Hero *)hero_us)->h[0x1434/2] != 0) || ((((Hero *)hero_us)->i[0x16B0/4] == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0)))) {
            if (((Hero *)hero_us)->f[0x174/4] < 0.02833333611f) {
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
            hero_stick_move_tilt_scaled_us();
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
            if (f1a < 0.01166666672f) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.01166666672f;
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
                hero_turn_towards(0, 0.03700000048f, 0.1299999952f, 0.2036217451f);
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
            lim2 = 0.1028333381f - fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) * 0.09166666865f / 3.1415927f;
            if (lim2 < 0.0f) {
                lim2 = 0.0f;
            }
            if (lim2 < ((Hero *)hero_us)->f[0x1B0/4]) {
                ((Hero *)hero_us)->f[0x1B0/4] = lim2;
            }
        }
        spd = scale * 0.01027777791f;
        k13 = 0.008333333768f;
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            lim2b = 2.6179938f - ((Hero *)hero_us)->f[0x1A8/4];
            if (lim2b > 1.0f) {
                lim2b = 1.0f;
            }
            if (lim2b < 0.2f) {
                lim2b = 0.2f;
            }
            k13 = 0.00472222222f;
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
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x214/2] != 0) {
            hero_edge_stop(5.0f, 0.2f, 0.35f);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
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
        hero_stick_move(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.1916666776f;
        hero_stick_ease((s32)v0, (s32) (hero_us + 0x970), 0.1700000018f);
        tilt = ((Hero *)hero_us)->f[0x2838/4] * 0.020362176f * v0[0];
        if ((D_L27_001D673C_004C6E30 == 0) && (((Hero *)hero_us)->i[0x1B8/4] < 0x3C)) {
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
        hero_approach_speed(0.02777777798f, 0.004166666884f);
        hero_velocity_along(99999.0f);
        if (D_L27_001D673C_004C6E30 != 0) {
            *(u128_t *)(v10) = *(u128_t *)(&((Hero *)hero_us)->q[0x2F0/16]);
            hero_raise_along_up((s32)v10, (s32)v10, 0.17f);
            func_L01_00445208_004C6E30((s32) (hero_us + 0x80), (s32)v10, (s32) (hero_us + 0x980), 0.03999999911f, 0.3000000119f, 0.125f);
        } else {
            game_spring((s32) (hero_us + 0x88), (s32) (hero_us + 0x980), ((Hero *)hero_us)->f[0x338/4] + 0.17f, 0.03999999911f, 0.3000000119f, 0.125f);
        }
        func_003886E8((s32)v10, (s32)(hero_us + 0x110), 3.0f);
        vec_add_ab((V4 *)v10, (V4 *)v10, (V4 *)(hero_us + 0xE0));
        cnt80 = func_003CF790((s32)v10, 0, 0.57f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
        if (cnt80 != 0) {
            func_003886E8((s32)v20, (s32)(hero_us + 0x110), 7.0f);
            for (i80 = 0; i80 < cnt80; i80++) {
                if (func_003BF5E0(((s32 *)D_L27_001EC440)[i80]) != 0) {
                    damage_queue_add(((s32 *)D_L27_001EC440)[i80], (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32) (hero_us + 0x80), (s32)v20, 1.0f);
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
        ((Hero *)D_L27_002F6C80)->f[0x60/4] = -cl80;
        ((Hero *)D_L27_002F6C80)->f[0x278/4] = cl80 * 0.5f;
        ((Hero *)D_L27_002F6C80)->f[0x1C8/4] = cl80 * 0.5f;
        }
        break;
    case 0x17:
    case 0x18:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.03999999911f, 0.200000003f, 0.1047197655f);
        if (((Hero *)hero_us)->b[0x25F4] != 2) {
            StepAngleTowardTarget((s32)(hero_us + 0x94), 0, 0.0f, 0.07853981853f);
        }
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0x500), (V4 *)(hero_us + 0x80));
        func_003BF640((s32)(hero_us + 0xF0), 0.06666667014f);
        func_003BEBF8((s32)(hero_us + 0x530), ((Hero *)hero_us)->f[0x88/4], 0.05000000447f);
        }
        break;
    case 0x46:
    case 0x47:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, 0.07853981853f);
        vec_sub_ab((V4 *)(hero_us + 0xF0), (V4 *)(hero_us + 0x500), (V4 *)(hero_us + 0x80));
        func_003BF640((s32)(hero_us + 0xF0), 0.02833333611f);
        func_003BEBF8((s32)(hero_us + 0x530), ((Hero *)hero_us)->f[0x88/4], 0.05000000447f);
        }
        break;
    case 0x19:
    case 0x1A:
        {
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, 0.07853981853f);
        vec_sub_ab((V4 *)v60, (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x19) {
            func_00388758((s32)v40, (s32)hero_us + 0x2E0, (s32)v60);
        } else {
            func_00388758((s32)v40, (s32)v60, (s32)hero_us + 0x2E0);
        }
        func_00388830((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((V4 *)v50, (V4 *)(hero_us + 0x80), (V4 *)v40);
        if (hero_detect_ledge_us((s32)hero_us + 0x80, (s32)hero_us + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)v50, (s32)hero_us + 0x90, (s32)v0) != 0) {
            vec_sub_ba((V4 *)(hero_us + 0xF0), (V4 *)v0, (V4 *)(hero_us + 0x80));
            func_00388830((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, D_L27_001DA580[(s32)((Hero *)hero_us)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x6:
    case 0x2C:
        hero_stick_move_tilt_scaled_us();
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
        }
        hero_body_twist_us();
        hero_push_decay(0.7f, 0.0f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0xA00/4]);
        if (hero_up_component((s32)hero_us + 0xF0) < -0.8333333731f) {
            hero_set_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -0.8333333731f);
        }
        break;
    case 0x79:
        ((Hero *)hero_us)->c[0x25ED] = 1;
        func_003BEBF8((s32)hero_us + 0xA08, ((Hero *)hero_us)->f[0xA10/4], 0.002424068516f);
        func_003BEBF8((s32)hero_us + 0xA0C, ((Hero *)hero_us)->f[0xA14/4], 0.002424068516f);
        hero_rotate_about_centre(((Hero *)hero_us)->f[0xA08/4], ((Hero *)hero_us)->f[0xA0C/4], 0.0f);
        func_L01_0040C1F8((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, func_003887A0((s32)hero_us + 0xF0) * 0.8999999762f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, ((Hero *)hero_us)->f[0xA00/4]);
        if (hero_up_component((s32)hero_us + 0xF0) < -0.8333333731f) {
            hero_set_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -0.8333333731f);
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
        g8 = 0.05000000447f;
        if (((Hero *)hero_us)->i[0x1318/4] == 3) {
            g8 = 0.08333333582f;
        }
        h8 = ((Hero *)hero_us)->f[0x284C/4];
        m8 = 0.72f;
        if (h8 != 0.0f) {
            m8 = h8;
        }
        sp8 = hero_up_component((s32)hero_us + 0xF0);
        hero_stick_move(g8, 0);
        hero_turn_towards(0, 0.02500000037f, 0.3000000119f, 0.209439531f);
        hero_approach_speed(0.004166666884f, 0.001944444492f);
        hero_velocity_along(99999.0f);
        hero_body_twist_us();
        hero_remove_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0);
        game_spring((s32)&sp8, (s32)hero_us + 0xA18, -g8 * m8, 0.02500000037f, 0.3000000119f, 0.2833333611f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, -sp8);
        if (((Hero *)hero_us)->f[0x88/4] < ((Hero *)hero_us)->f[0x460/4]) {
            func_003BEBF8((s32)hero_us + 0x460, ((Hero *)hero_us)->f[0x88/4], 0.06666667014f);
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
            if ((((Hero *)hero_us)->b[0x46C] != 0) && (((Hero *)hero_us)->f[0x1B4/4] > 0.1028333381f)) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.1028333381f;
            }
        } else {
            if (((Hero *)hero_us)->b[0x46C] != 0) {
                hero_stick_move(0.1028333381f, 0);
            }
            hero_stick_move(((Hero *)hero_us)->f[0x474/4], 0);
        }
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x12) {
            if (((Hero *)hero_us)->i[0x1B8/4] == 0x14) {
                hero_water_splash_us(3, 0x10, 1);
                if (D_L27_001DFD90_004C6E30 != 0) {
                    water_grid_disturb(D_L27_001DFD90_004C6E30, D_L27_001DFD98_004C6E30, 0, ((Hero *)hero_us)->f[0x80/4], ((Hero *)hero_us)->f[0x84/4], 0.4f, 0.35f);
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
            if (((Hero *)hero_us)->b[0x25E4] != 5) {
                hero_turn_towards(0, 0.015f, 0.200000003f, 0.250163883f);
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
            hero_push_decay(0.5f, 0.03333333507f);
            if (((Hero *)hero_us)->u[0x25C4/4] == 9) {
                s32 c9 = ((Hero *)hero_us)->i[0x1B8/4];
                if (c9 < (((Hero *)hero_us)->h[0x47C/2] + 4)) {
                    hero_offset_forward((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), (f32) c9 * 0.004444444552f);
                }
            }
            if (((Hero *)hero_us)->u[0x25C4/4] == 0xA) {
                s32 cA = ((Hero *)hero_us)->i[0x1B8/4];
                if (cA < 0x22) {
                    hero_offset_forward((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), (f32) cA * 0.01472222246f);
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
        } else {
            hero_l08_state_movement();
            if (((Hero *)hero_us)->u[0x25C4/4] == 0x12) {
                cap7 = func_003887A0((s32)(hero_us + 0xF0));
                if (cap7 > 0.06166667119f) {
                    cap7 = 0.06166667119f;
                }
                func_00388880((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), cap7);
            }
        }
        {
        f32 a338 = ((Hero *)hero_us)->f[0x338/4];
        f32 a460 = ((Hero *)hero_us)->f[0x460/4];
        if (a460 < a338) {
            f32 n460 = a460 + 0.1000000089f;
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
            hero_point_local((s32)v0, 1, 0.8f, 0.0f, 0.3f);
            n7 = func_003CF790((s32)v0, 0, 0.9f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
            if (n7 != 0) {
                func_003886E8((s32)v10, (s32)hero_us + 0x110, 7.0f);
                for (i7 = 0; i7 < n7; i7++) {
                    if (func_003BF5E0(((s32 *)D_L27_001EC440)[i7]) != 0) {
                        damage_queue_add(((s32 *)D_L27_001EC440)[i7], (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32)hero_us + 0x80, (s32)v10, 1.0f);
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
        sp16 = hero_frame_length_xy((s32)(hero_us + 0xF0));
        dec16 = 0.001111111138f;
        if ((((Hero *)hero_us)->h[0x36E/2] == 0) && (((Hero *)hero_us)->i[0x1B8/4] >= 11)) {
            dec16 = 0.002777777845f;
        }
        sp16 = sp16 - dec16;
        if (sp16 < 0.0f) {
            sp16 = 0.0f;
        }
        if (((Hero *)hero_us)->b[0x1479] != 0) {
            hero_edge_stop(3.7f, 0.0f, 0.35f);
        }
        hero_frame_set_length_xy((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, sp16);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.00400000019f);
        }
        break;
    case 0x91:
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.3833333552f;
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
        if (D_L27_001D673C_004C6E30 != 0) {
            len66 = func_00388770((s32)v0);
        } else {
            len66 = func_003887A0((s32)v0);
        }
        if (len66 > 0.3f) {
            if (D_L27_001D673C_004C6E30 != 0) {
                Hero *g66 = (Hero *)hero_us;
                g66->f[0x2838/4] = 1.0f;
                *(u128_t *)(&g66->q[0x190/16]) = *(u128_t *)(&g66->q[0x1B60/16]);
                g66->f[0x1B0/4] = len66;
                if (len66 < D_L27_001DBDC4[2]) {
                    g66->f[0x1B0/4] = D_L27_001DBDC4[1] * 0.01666666754f;
                } else {
                    g66->f[0x1B0/4] = D_L27_001DBDC4[5] * 0.01666666754f;
                }
            } else {
                Hero *h66 = (Hero *)hero_us;
                h66->f[0x2838/4] = 1.0f;
                h66->f[0x1A0/4] = func_00388A28(v0[0], v0[1]);
                h66->f[0x1B0/4] = len66;
                if (len66 < D_L27_001DBDC4[2]) {
                    h66->f[0x1B0/4] = D_L27_001DBDC4[1] * 0.01666666754f;
                } else {
                    h66->f[0x1B0/4] = D_L27_001DBDC4[5] * 0.01666666754f;
                }
            }
            if (((Hero *)hero_us)->b[0x25E4] == 1) {
                ((Hero *)hero_us)->f[0x1B0/4] = 0.0150000006f;
            }
        } else {
            if (D_L27_001D673C_004C6E30 != 0) {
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
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, 0.1367174685f);
        } else if (((Hero *)hero_us)->b[0x25E4] == 1) {
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, 0.1308996975f);
        } else if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_turn_towards(0, 0.02999999933f, 0.3000000119f, 0.1308996975f);
        }
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_body_twist_us();
        }
        hero_approach_speed(sc66 * 0.01027777791f, 0.008333333768f);
        if (D_L27_001D673C_004C6E30 != 0) {
            hero_velocity_set_direction((s32)(hero_us + 0x190));
        } else {
            hero_velocity_along(99999.0f);
        }
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_wall_slide_us(0);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        *(u128_t *)v10 = *(u128_t *)(&((Hero *)hero_us)->q[0xE0/16]);
        n66 = func_003CF790((s32)v10, 0, ((Hero *)hero_us)->f[0x284/4] + 0.2f, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0);
        for (i66 = 0; i66 < n66; i66++) {
            o66 = ((void **)D_L27_001EC440)[i66];
            if ((o66 != 0) && (*(s16 *)((u8 *)o66 + 0xAA) == 0xCB)) {
                damage_queue_add((s32)o66, (s32) ((Hero *)hero_us)->ptr[0x25C0/4], 0x10000, (s32)hero_us + 0xE0, (s32)zero_vector_phoenix_attack_us, 100.0f);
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
        hero_decay_residual(0.007500000298f);
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        break;
    case 0x68:
        qzero((V4 *)(hero_us + 0xF0));
        ((Hero *)hero_us)->i[0x1B4/4] = 0;
        hero_velocity_along(99999.0f);
        if (((Hero *)hero_us)->b[0x25E4] == 0) {
            hero_wall_slide_us(0);
        }
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x110, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        break;
    case 0x6A:
        {
        f32 a;
        f32 b;
        qzero((V4 *)(hero_us + 0xF0));
        a = ((Hero *)hero_us)->f[0x354/4];
        b = ((Hero *)hero_us)->f[0x88/4];
        if ((0.5f * (f32)((Hero *)hero_us)->i[0x1B70/4]) < (a - b)) {
            hero_remove_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0);
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.004166666884f);
        } else {
            hero_remove_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0);
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.01666666754f);
        }
        }
        break;
    case 0x7D:
        qzero((V4 *)(hero_us + 0xF0));
        hero_remove_up_component((s32)hero_us + 0xF0, (s32)hero_us + 0xF0);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.01666666754f);
        break;
    case 0x3F:
    case 0x43:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.003500000108f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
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
        rec = &D_L27_002F8A10[((Hero *)hero_us)->h[0xBDC/2]];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        sp4D = 0.07500000298f;
        if (tgt != 0) {
            d = func_00388800((s32)hero_us + 0x80, tgt + 0x10);
            if (d > 1.1f) {
                sp4D = 0.125f;
            }
            if (d > 0.7f) {
                sp4D = 0.09499999881f;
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
            hero_turn_towards(0, 0.05000000075f, 0.200000003f, 0.2821615636f);
        } else {
            hero_auto_aim(3.0f, 0.7853982f, 0.7853982f);
        }
        hero_approach_speed(0.01027777791f, 0.007777777966f);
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
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0x118/4] - 0.006944444496f;
            hero_slide_off_steep_surface();
        } else {
            ((Hero *)hero_us)->f[0xF8/4] = ((Hero *)hero_us)->f[0xF8/4] - 0.0150000006f;
        }
        hero_edge_stop(0.7f, 0.0f, 0.3f);
        }
        break;
    case 0x4B:
        hero_stick_move(0.03333333507f, 0);
        hero_turn_towards(0, 0.03999999911f, 0.200000003f, 0.1658062935f);
        hero_approach_speed(0.004166666884f, 0.001944444492f);
        hero_velocity_along(99999.0f);
        hero_remove_up_component((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0));
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.02400000207f);
        break;
    case 0x4E:
    case 0x7B:
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x34C/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.09166666865f;
        hero_velocity_steer(0.006944444496f);
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.004999999888f);
        break;
    case 0x4F:
        qzero((V4 *)(hero_us + 0xF0));
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.003333333414f);
        break;
    case 0x41:
        hero_stick_move(0.05500000343f, 0);
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.003333333414f);
        if (((Hero *)hero_us)->f[0xF8/4] < -0.1666666716f) {
            ((Hero *)hero_us)->f[0xF8/4] = -0.1666666716f;
        }
        break;
    case 0x44:
        if (((Hero *)hero_us)->f[0xF8/4] > 0.0f) {
            hero_rotate_about_centre(0.0f, 0.209439531f, 0.0f);
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.00555555569f);
        break;
    case 0x40:
    case 0x4C:
        {
        f32 a40;
        f32 c40;
        f32 m40;
        f32 b40;
        hero_stick_move(0.05500000343f, 0);
        c40 = 0.1658062935f;
        a40 = 0.03299999982f;
        if (((Hero *)hero_us)->b[0x3EF] != 0) {
            c40 = 0.1948951036f;
            a40 = 0.03700000048f;
        }
        hero_turn_towards(0, a40, 0.150000006f, c40);
        hero_approach_speed(0.01027777791f, 0.008333333768f);
        if (((Hero *)hero_us)->f[0x174/4] < 0.01166666672f) {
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
                b40 = 0.05500000343f - fabs_asm(((Hero *)hero_us)->f[0x1A8/4]) * 0.06666667014f / 3.1415927f;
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
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        }
        break;
    case 0x42:
        {
        f32 var_f12_r4;
        var_f12_r4 = func_003887A0((s32)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            var_f12_r4 *= 0.9499999881f;
        } else {
            var_f12_r4 *= 0.8000000119f;
        }
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), var_f12_r4);
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x30, 0.006111111492f);
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.00400000019f);
        }
        }
        break;
    case 0x49:
    case 0x4A:
        {
        ((Hero *)hero_us)->f[0xC00/4] = 1.3f;
        vec_sub_ba((V4 *)(hero_us + 0x190), (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        ((Hero *)hero_us)->f[0x1A0/4] = func_00388A28(((Hero *)hero_us)->f[0x190/4], ((Hero *)hero_us)->f[0x194/4]);
        hero_turn_towards(0, 0.01999999955f, 0.200000003f, 0.07853981853f);
        vec_sub_ab((V4 *)v60, (V4 *)(hero_us + 0x510), (V4 *)(hero_us + 0x500));
        qzero((V4 *)(hero_us + 0xF0));
        if (((Hero *)hero_us)->u[0x25C4/4] == 0x49) {
            func_00388758((s32)v40, (s32)hero_us + 0x2E0, (s32)v60);
        } else {
            func_00388758((s32)v40, (s32)v60, (s32)hero_us + 0x2E0);
        }
        func_00388830((s32)v40, (s32)v40, 0.2f);
        vec_add_ba((V4 *)v50, (V4 *)(hero_us + 0x80), (V4 *)v40);
        if (hero_detect_ledge_us((s32)hero_us + 0x80, (s32)hero_us + 0x90, 0) == 0) {
            break;
        }
        if (hero_detect_ledge_us((s32)v50, (s32)hero_us + 0x90, (s32)v0) != 0) {
            vec_sub_ba((V4 *)(hero_us + 0xF0), (V4 *)v0, (V4 *)(hero_us + 0x80));
            func_00388830((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, D_L27_002F2340[(s32)((Hero *)hero_us)->f[0xC18/4]] * 0.5f);
        }
        }
        break;
    case 0x51:
    case 0x56:
    case 0x59:
        hero_edge_stop(3.7f, 0.0f, 0.35f);
        hero_stick_move(1.0f, 0);
        ((Hero *)hero_us)->f[0x1B0/4] = 0.0f;
        hero_approach_speed(0.0f, 0.004916667007f);
        qzero((V4 *)(hero_us + 0xF0));
        hero_decay_residual(0.004916667007f);
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        break;
    case 0x57:
        ((Hero *)hero_us)->f[0x1A0/4] = ((Hero *)hero_us)->f[0x34C/4];
        ((Hero *)hero_us)->f[0x1B0/4] = 0.09166666865f;
        hero_velocity_steer(0.006944444496f);
        hero_lower_along_up((s32)(hero_us + 0xF0), (s32)hero_us + 0x130, 0.004999999888f);
        break;
    case 0x58:
        qzero((V4 *)(hero_us + 0xF0));
        break;
    case 0x53:
        hero_stick_move(0.08333333582f, 0);
        if (((Hero *)hero_us)->h[0x1E0/2] == 0) {
            hero_l08_state_movement();
        }
        if (((Hero *)hero_us)->h[0x202/2] >= 0x15) {
            ball_damage_pushed((s32)((Hero *)hero_us)->ptr[0x25C0/4], 1.0f, (s32)hero_us + 0x80, 0xA, 1.0f, 1.0f, 0, 1, 0);
        }
        hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.005833333358f);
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
        hero_stick_move(0.08333333582f, 0);
        if (((Hero *)hero_us)->f[0x1B0/4] < 0.04583333433f) {
            ((Hero *)hero_us)->f[0x1B0/4] = 0.04583333433f;
        }
        var_f20_r3 = 1.0f;
        var_f20_r3 -= var_f21_r3 * 0.3f;
        var_f2_r3 = ((Hero *)hero_us)->f[0x2838/4] + 0.35f;
        if (var_f20_r3 < 0.0f) {
            var_f20_r3 = 0.0f;
        }
        hero_turn_towards(0, var_f2_r3 * 0.03500000015f, 0.1000000015f, var_f2_r3 * 0.1367174685f);
        hero_approach_speed(var_f20_r3 * 0.01027777791f, 0.008333333768f);
        if ((((Hero *)hero_us)->b[0x3EC] != 0) && (((Hero *)hero_us)->h[0x368/2] == 0)) {
            hero_velocity_along(((Hero *)hero_us)->f[0x1A0/4]);
        } else {
            hero_velocity_along(99999.0f);
        }
        hero_wall_slide_us(0);
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0x130, 0.006944444496f);
            hero_slide_off_steep_surface();
        } else {
            hero_lower_along_up((s32)hero_us + 0xF0, (s32)hero_us + 0xF0, 0.0150000006f);
        }
        }
        break;
    case 0x55:
        {
        f32 var_f12_r3;
        var_f12_r3 = func_003887A0((s32)(hero_us + 0xF0));
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            var_f12_r3 *= 0.9900000095f;
        } else {
            var_f12_r3 *= 0.9200000167f;
        }
        func_L01_0040C1F8((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), var_f12_r3);
        ((Hero *)hero_us)->i[0xF8/4] = 0;
        if (((Hero *)hero_us)->h[0x36E/2] != 0) {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0) + 0x30, 0.006111111492f);
        } else {
            hero_lower_along_up((s32)(hero_us + 0xF0), (s32)(hero_us + 0xF0), 0.00400000019f);
        }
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
/* localdecomp:end func_L27_004C6E30 */
