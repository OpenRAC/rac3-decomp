#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

#include "vu0.h"

/* localdecomp:start func_L04_0050F5C8 */
/* `hero_transitions_marcadia_us`: the hero's state decider (Marcadia), a 178-way switch on the state at `hero_us`+0x25C4
   (Opus family B, 2026-11-08; built from retail and the rac2 decider twins, case bodies in retail's order).
   The file needs @ps2as and its div.s padding row (config/levels/divs_nops.txt). The tuning floats at
   0x1DBxxx are read as a small-data array (docs/GLOBALS.md); abs.s is fabs_asm() at every site (vu0.h). */
typedef int u128_t __attribute__((mode(TI)));
typedef u128_t s128;
#define NULL ((void *)0)
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern u8 *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern u8 item_weapon_rows_us[];
extern char hero_us[];
extern u8 quick_select_pause_us[];
extern u8 heli_pack_owned_us[];
extern f32 hero_disguise_anim_rate_scale_marcadia_us;
__asm__(".extern D_L04_001DBC10, 4");
extern f32 hero_walk_speed_tunables_marcadia_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L04_001DBCCC, 16");
extern s32 hero_walk_seq4_start_keyframe_marcadia_us;
__asm__(".extern D_L04_001DBCF4, 16");
extern s32 gravity_cylinder_mode_marcadia_us;
__asm__(".extern D_L04_001D6740, 16");
extern s32 level_custom_gravity_marcadia_us;
__asm__(".extern D_L04_001D673C, 16");
extern u8 camera_setting_us[];
extern f32 level_death_height_marcadia_us;
__asm__(".extern D_L04_001DFAB0, 16");
extern s32 message_slots_marcadia_us[];
extern s32 game_mode_frames_marcadia_us;
extern u8 D_L04_001D60F8;
extern s32 hero_jet_particle_config_marcadia_us[2];
__asm__(".extern D_L04_001DBB90, 8");
extern s32 hero_jet_second_particle_config_marcadia_us[2];
__asm__(".extern D_L04_001DBBA0, 8");
extern s32 hero_walk_start_keyframes_marcadia_us[2];
__asm__(".extern D_L04_001DBCF0, 8");
extern char hero_fidget_table_marcadia_us[];
extern char hero_joint_springs_marcadia_us[];
typedef struct { s32 w[11]; } Rec2C;
extern Rec2C hero_melee_attacks_marcadia_us[];
extern char weapon_table_marcadia_us[];
extern char camera_transform_marcadia_us[];
s32 func_002761F8(void *, void *, s32, void *, s32);
s32 func_00277258(void *, s32, void *, f32);
s32 func_00388398(void *);
s32 func_003883C8(s16 *);
void func_00282CC0(void *, void *, void *);
void func_003886E8(void *, void *, f32);
f32 func_00388770(void *);
f32 func_00282E20(void *);
f32 func_0038CED8(void *);
f32 func_003887C8(void *, void *);
f32 func_00388800(void *, void *);
void func_00282F20(void *, void *, f32);
f32 func_00388960(f32);
f32 func_00388978(f32);
f32 func_00389380(f32 a0, f32 a1);
f32 func_00389468(f32 a0, f32 a1);
void func_0038EB10(s32, s32, void *, void *, void *, s32, s32);
void func_0038F3A0(u8 *object);
void func_0038F3F8(s8 *);
s32 func_0038FDC0(s8 *);
void func_003906E8(void *a0);
void func_00390730(u8 *object);
void func_00390C18();
void func_003BDA38(s8 *a0, s32 a1, s8 *a2);
void func_003BE4F0(u8 *object, s32 animation, s32 frame, s32 rate);
s32 func_0037E208(s32 a0, s32 a1);
f32 func_0037E250(f32 a0, f32 a1);
f32 func_003BEBF8(f32 *value, f32 target, f32 step);
void func_003BF640(f32 *, f32);
s32 func_0039E928(s32 a0, s32 a1);
s32 hero_pad_button_for(s32 a0);
s32 hero_idle_anim(s32 arg);
u32 hero_sequence_passthrough(u32 param_1);
void hero_footstep_with_delayed_entry_us(void);
void hero_footstep_sound(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_sounds_stop(void);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void hero_water_splash_us(s32 dust, s32 debris, s32 model);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
s32 hero_detect_ledge_us(s8 *, s8 *, s8 *);
s32 hero_item_in_slot(s32 index);
void hero_fire_stop(void);
void hero_death_done_us(void);
s32 moby_is_wrench(u8 *object);
s32 hero_camera_allowed(void);
s32 hero_strafe_off_camera(f32 x);
s32 func_L00_002B3998(f32 value);
void hero_stick_move(s32, f32);
void func_L01_004EEBA8(void);
void hero_stick_move_tilt_scaled_us(void);
s32 hero_play_sound(s32 index, s32 flags);
s32 hero_flip_window_us(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_item_switch_us(s32);
s32 hero_change_state_marcadia_us(s32, s32);
void hero_change_to_idle(s32 a0);
s32 hero_glove_throw_check_us(void);
s32 hero_leave_water(void);
s32 hero_enter_water_us(void);
s32 hero_attack_start_us(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_walk_anim_us(void);
void hero_show_back_mobys(void);
s32 hero_fidget_pick_us(s32 *selected);
void hero_stand_transitions(void);
s32 hero_crouch_jump_us(void);
s32 hero_ground_ahead_us(void);
s32 func_L01_00503310(void);
void hero_lock_on_us(void);
void hero_quick_switch_button_us(void);
void hero_quick_switch_us(void);
void clank_fidget_us(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
void hero_anim_jump_next_step_us(s32 value);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void func_L00_002D36E0(f32 *p, s32 flag, f32 x, f32 y, f32 z);
f32 hero_up_component(s8 *in);
void hero_set_up_component(void *dst, void *src, f32 k);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
void func_003DFF90(s32 argument);
void func_003DF7C0(s32 argument);
f32 func_L00_0031B9F8(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 func_L00_0031CDD0(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
void moby_set_triggered(u8 *entity, s32 enabled);
s32 pad_pressed_within(s32 mask, s32 arg1, s32 a2, s32 a3);
void func_002E59F8(s32 a0);
void *particle_spawn_jet(s8 *object,void *position,f32 *velocity,s32 *config,s32 flag);
s32 func_L00_00341820(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
s32 func_L00_00341FA8(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
void func_L00_0038B888(void *position,s32 count);
s32 camera_look_blocked(s32);
s32 hero_hit_check(s32);
s32 func_L00_002AD868(s8 *, void **, s128 *, void *, void *, s32 *, void *, s32, s32);

void func_L18_002C4000(void);

/* Hero state decider for Marcadia: a large switch on the hero's current state that checks pad
 * input, items and surroundings and calls hero_change_state-style helpers to pick the next state. */
void hero_transitions_marcadia_us(void) {
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    s32 sp30;
    s32 sp34;
    s32 sp38;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    u8 *hero;
    s32 mode;
    s32 sub;
    s32 anim;
    s32 sel;

    hero = FLD(hero_us, u8 *, 0x25C0);
    mode = FLD(hero_us, s32, 0x25CC);
    sub = FLD(hero_us, s32, 0x25C8);
    anim = FLD(hero, u8, 0x43);
    if (FLD(hero_us, s32, 0x234) != 0) {
        hero_hit_check(0);
    } else if (hero_hit_check(1) != 0) {
        goto end;
    }
    hero_lock_on_us();
    if ((FLD(hero_us, s32, 0x2850) <= 0) && ((FLD(hero_us, s32, 0x25C4) == 0) || (FLD(hero_us, s32, 0x25C4) == 2))) {
        hero_change_state_marcadia_us(0x39, 1);
        goto end;
    }
    if (hero_attack_start_us() != 0) {
        goto end;
    }
    if ((hero_enter_water_us() != 0) || (hero_leave_water() != 0) || (hero_glove_throw_check_us() != 0)) {
        goto end;
    }
    if (((FLD(hero_pad_us, s32, 0x1A4) & 0x10) || (FLD(hero_pad_us, s32, 0x1C4) & 0x10)) && (FLD(hero_us, u8, 0x121C) != 2)
        && (message_slots_marcadia_us[0] == 0) && (quick_select_pause_us[0] == 0) && (game_mode_frames_marcadia_us >= 8) && (FLD(hero_us, s32, 0x25C4) != 0x58)) {
        if (((FLD(hero_us, u8, 0x25ED) == 0) || (FLD(hero_us, u8, 0x25E4) == 1) || (FLD(hero_us, s16, 0x1D2) != 0))
            && ((FLD(hero_us, u8, 0x25E8) == 0) || (FLD(hero_us, u8, 0x25E4) == 1) || (FLD(hero_us, s16, 0x1D2) != 0))
            ) {
            switch (FLD(hero_us, u8, 0x25E4)) {
            case 0:
            case 3:
                if (FLD(hero_us, s16, 0x2882) != 0) {
                    FLD(hero_us, s16, 0x287E) = 0x1B;
                } else {
                    FLD(hero_us, s16, 0x287E) = 0xF;
                }
                func_0038EB10(0x23, 0, func_0038F3A0, func_0038F3F8, func_0038FDC0, 0, 0);
                func_003DF7C0(0x168);
                func_003DFF90(0xB4);
                break;
            case 1:
                func_0038EB10(0x23, 0, func_003906E8, func_00390730, func_00390C18, 0, 0);
                break;
            }
        }
    }
    hero_quick_switch_button_us();
    hero_quick_switch_us();
    if ((FLD(hero_us, f32, 0x88) < level_death_height_marcadia_us) && (FLD(hero_us, f32, 0x33C) > 2.0f) && (FLD(hero_us, u8, 0x25E4) != 2)
        && (FLD(hero_us, s32, 0x25C4) != 0x79)) {
        hero_change_state_marcadia_us(0x79, 1);
        goto end;
    }
    switch (FLD(hero_us, u32, 0x25C4)) {
    case 0x0:
    {
        s32 cur;
        u8 *obj;
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0)))
            && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            goto end;
        }
        hero_clear_queued_sequence();
        if (FLD(hero_us, u8, 0x2877) != 0) {
            hero_change_state_marcadia_us(0x87, 1);
            goto end;
        }
        {
        s32 one = 1;
        FLD(hero_us, s8, 0x1436) = 0;
        if (FLD(hero_us, s32, 0x1314) == 2) {
            obj = FLD(hero_us, u8 *, 0x12F0);
            if ((obj != NULL) && (FLD(obj, u8, 0x60) & 2) && (FLD(obj, u8, 0x43) != one)) {
                func_003BE4F0(obj, one, 0, 7);
            }
            obj = FLD(hero_us, u8 *, 0x12F4);
            if ((obj != NULL) && (FLD(obj, u8, 0x60) & 2) && (FLD(obj, u8, 0x43) != 1)) {
                func_003BE4F0(obj, 1, 0, 7);
            }
        }
        }
        if ((FLD(hero_joint_springs_marcadia_us, f32, 0x258) > 0.61086524f) || (FLD(hero_joint_springs_marcadia_us, f32, 0x254) > 0.43633232f)) {
            obj = FLD(hero_us, u8 *, 0x12F0);
            if ((obj != NULL) && (FLD(obj, u8, 0x43) != 1)) {
                func_003BE4F0(obj, 1, 0, 0xC);
            }
            obj = FLD(hero_us, u8 *, 0x12F4);
            if ((obj != NULL) && (FLD(obj, u8, 0x43) != 1)) {
                func_003BE4F0(obj, 1, 0, 0xC);
            }
        }
        cur = hero_sequence_passthrough(FLD(hero, u8, 0x43));
        if ((cur == hero_idle_anim(0)) && (FLD(hero_us, s32, 0x1228) != 0x12)) {
            if (hero_fidget_pick_us(&sp30) != 0) {
                u8 *rec;
                FLD(hero_us, s16, 0x208) = 0x78;
                FLD(hero_us, s32, 0x27F8) = sp30;
                rec = hero_fidget_table_marcadia_us + sp30 * 0x70;
                FLD(rec, s32, 0x60) = FLD(rec, f32, 0x5C) * 60.0f;
                if (FLD(rec, s32, 0x44) != 0) {
                    hero_change_state_marcadia_us(0x3C, 1);
                } else {
                    hero_anim_set(FLD(rec, s32, 0x48), 0, 12.0f);
                }
            }
        } else if (FLD(hero_us, s32, 0xC08) & 2) {
            s32 keep = 0;
            if ((FLD(hero_us, u8, 0x25E9) != 0) && (FLD(hero_us, u8, 0x25EB) != 0) && ((FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == FLD(hero_us, s32, 0x2830)) || (FLD(hero_us, s32, 0xE78) != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                FLD(hero_us, s8, 0x25E9) = 0;
                if (hero_idle_anim(0) == 0x4A) {
                    hero_anim_set(hero_idle_anim(0), 0, 18.0f);
                } else {
                    hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                }
            }
        }
        if (FLD(hero_us, s32, 0x1B8) >= 11) {
            u8 *o2 = FLD(hero_us, u8 *, 0x12F4);
            if ((o2 != NULL) && (FLD(o2, u8, 0x43) == 1) && (func_00388398(hero_us + 0x2870) != 0) && (FLD(hero_joint_springs_marcadia_us, f32, 0x258) < 0.55850536f) && (FLD(hero_joint_springs_marcadia_us, f32, 0x254) < 0.34906584f) && (FLD(hero_us, s32, 0x1314) == 2)) {
                FLD(hero_us, s32, 0x2870) = func_0037E208(0x6E, 0x10E);
                clank_fidget_us();
            }
        }
        if ((FLD(hero_us, u8, 0x25E9) != 0) && (FLD(hero_us, s32, 0xC0C) == 0) && (FLD(hero_us, u8, 0x25EB) != 0) && (FLD(hero_us, s16, 0x2874) == 0)
            && ((camera_setting_us[0] != 1) || (fabs_asm(FLD(hero_us, f32, 0x15A0)) < 0.17453292f))) {
            s32 idx = hero_item_in_slot(0);
            if (idx != FLD(hero_us, s32, 0x2834)) {
                hero_fire_stop();
            } else {
                s32 a = FLD(weapon_table_marcadia_us + item_weapon_rows_us[idx] * 0xF0, s32, 0x24);
                if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != a) {
                    if (FLD(hero_us, s32, 0xE78) != 0) {
                        FLD(hero_us, s32, 0xE84) = 1;
                    }
                    FLD(hero_us, s32, 0x2830) = a;
                    hero_anim_set(a, 0, -4.0f);
                }
            }
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, u8, 0x147C) != 0) && (FLD(hero_us, s16, 0x36C) == 0)) {
            hero_change_state_marcadia_us(0x7B, 1);
            goto end;
        }
        if ((FLD(hero_us, s16, 0x36E) >= 5) && (FLD(hero_us, f32, 0x33C) > 0.4f)) {
            if ((FLD(hero_us, s32, 0x25D0) != 8) || (FLD(hero_us, s32, 0x1B8) >= 0xF)) {
                hero_change_state_marcadia_us(6, 1);
                goto end;
            }
            break;
        }
        if (FLD(hero_us, s16, 0x1E0) != 0) {
            break;
        }
        {
            s32 ok = 1;
            if ((FLD(hero_us, s32, 0x25D0) == 1) || (FLD(hero_us, s32, 0x25D0) == 0x1D)) {
                if (FLD(hero_us, s32, 0x1B8) <= 4) {
                    ok = 0;
                }
            }
            if (ok && (FLD(hero_us, s16, 0x368) != 1)) {
                if (hero_walk_jump((FLD(hero_us, s16, 0x1EE) != 0) ? 1 : 7, 0) != 0) {
                    break;
                }
            }
        }
        if ((FLD(hero_us, s16, 0x368) == 1) && (gravity_cylinder_mode_marcadia_us == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x73, 1);
            goto end;
        }
        if ((FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) && (FLD(hero_us, s32, 0x360) != 0)) {
            if ((FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != 0x1A) || !(FLD(hero_us, f32, 0xC18) < 108.0f)) {
                hero_change_state_marcadia_us(4, 1);
                goto end;
            }
        }
        {
            s32 go = 1;
            s32 turned;
            if (((FLD(hero_us, s32, 0x25D0) == 1) || (FLD(hero_us, s32, 0x25D0) == 0x1D)) && (FLD(hero_us, s32, 0x1B8) < 0x18) && (FLD(hero_us, s16, 0x368) != 1)) {
                hero_stick_move(0, 1.0f);
                if ((func_00389468(FLD(hero_us, f32, 0x1A0), FLD(camera_transform_marcadia_us, f32, 0x18)) > 1.2217305f) && (func_003887C8(hero_us + 0x80, camera_transform_marcadia_us) < 2.5f)) {
                    go = 0;
                }
            }
            turned = hero_strafe_off_camera(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((turned != 0) || (FLD(hero_us, f32, 0x2838) > 0.22f)) {
                s32 side = FLD(hero_us, u8, 0x147F);
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_marcadia_us(2, 1);
                goto end;
            }
        }
        break;
    }
    case 0x3C:
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) != 0) || (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(0x40, 0)) || (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
            hero_change_state_marcadia_us(0x3D, 1);
            break;
        }
        hero_stick_move_tilt_scaled_us();
        if (FLD(hero_us, f32, 0x1B0) > 0.0f) {
            hero_change_state_marcadia_us(0x3D, 1);
            break;
        }
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_show_back_mobys();
            hero_change_state_marcadia_us(0, 1);
        }
        break;

    case 0x3D:
        if (FLD(hero_us, s32, 0x1B8) < 9) {
            break;
        }
        hero_show_back_mobys();
        if (FLD(hero_us, s16, 0x36E) != 0) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (hero_walk_jump(7, 0) != 0) {
            break;
        }
        if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        hero_stick_move_tilt_scaled_us();
        if (FLD(hero_us, f32, 0x1B0) > 0.0f) {
            hero_change_state_marcadia_us(2, 1);
            break;
        }
        hero_change_state_marcadia_us(0, 1);
        break;

    case 0x39:
    case 0x43:
    case 0x56:
    case 0x63:
    case 0x6C:
    case 0x82:
    case 0x84:
    case 0x9F:
    case 0xA0:
        if ((FLD(hero_us, s32, 0xC08) & 2) || (FLD(hero_us, u8, 0x25F1) != 0)) {
            if (FLD(hero_us, s16, 0x21E) != 0) {
                FLD(hero_us, u8, 0x25F1) = 1;
                FLD(hero_us, s32, 0xC00) = 0;
                func_003883C8(hero_us + 0x21E);
                return;
            }
            if ((FLD(hero_us, s32, 0x25C4) == 0xA0) && (FLD(hero_us, s32, 0x1B8) < 0x51)) {
                return;
            }
            hero_death_done_us();
            return;
        }
        if (func_00388398(hero_us + 0x23C) == 2) {
            hero_death_done_us();
        }
        break;
    case 0x32:
    case 0x34:
    {
        u32 st = FLD(hero_us, u32, 0x25C4);
        if (st == 0x32) {
            f32 h;
            FLD(hero_us, f32, 0xC00) = FLD(hero_us, f32, 0x1B4) * 15.0f;
            if (FLD(hero_us, f32, 0xC00) < 0.25f) {
                FLD(hero_us, f32, 0xC00) = 0.25f;
            }
            if (FLD(hero_us, f32, 0xC00) > 0.75f) {
                FLD(hero_us, f32, 0xC00) = 0.75f;
            }
            if ((FLD(hero_us, u32, 0x25C4) == st) && !(FLD(hero_pad_us, s32, 0x1A0) & 0xC0) && ((h = FLD(hero_us, f32, 0xC18)) > 9.0f) && (h < 19.0f) && (FLD(hero_us, s32, 0x25C8) != 1) && (FLD(hero_us, f32, 0x2838) < 0.1f) && (FLD(hero_us, f32, 0x1B4) < 0.0333333351f)) {
                hero_change_state_marcadia_us(0x33, 1);
                break;
            }
        }
        if ((FLD(hero_us, s16, 0x2884) == 0) && (FLD(hero_pad_us, s32, 0x1A0) & 0xA)) {
            if ((FLD(hero_us, u32, 0x25C4) == 0x32) && (FLD(hero_us, s32, 0x1B8) >= 0x15)) {
                hero_change_state_marcadia_us(0x34, 1);
                break;
            }
        } else if (FLD(hero_us, u32, 0x25C4) == 0x34) {
            if (FLD(hero_us, f32, 0x2838) > 0.5f) {
                hero_change_state_marcadia_us(0x32, 1);
                break;
            }
        }
        if (FLD(hero_us, u32, 0x25C4) == 0x34) {
            s32 pad = FLD(hero_pad_us, s32, 0x1A0);
            if (!(pad & 0xC0) && (FLD(hero_us, s32, 0x25C8) != 1) && (FLD(hero_us, f32, 0x2838) < 0.7f) && !(pad & 0xA)) {
                hero_change_state_marcadia_us(0x33, 1);
            }
        }
        break;
    }

    case 0x33:
    {
        s32 pad;
        if ((FLD(hero_us, s32, 0xC08) & 2) && (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != 0x37)) {
            hero_anim_set(0x37, 0, 11.0f);
        }
        if ((FLD(hero_us, f32, 0x2838) > 0.2f) || ((pad = FLD(hero_pad_us, s32, 0x1A0)) & 0xC0) || ((FLD(hero_us, s16, 0x2884) == 0) && (pad & 0xA))) {
            if (FLD(hero_us, s16, 0x2884) != 0) {
                hero_change_state_marcadia_us(0x32, 1);
            } else if (FLD(hero_pad_us, s32, 0x1A0) & 0xA) {
                hero_change_state_marcadia_us(0x34, 1);
            } else {
                hero_change_state_marcadia_us(0x32, 1);
            }
        }
        break;
    }

    case 0x36:
        if ((FLD(hero_us, s16, 0x1F8) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) && (FLD(hero_us, s32, 0x1B8) >= 11)) {
            hero_change_state_marcadia_us(0x12, 1);
            break;
        }
        FLD(hero_us, u8, 0x25E8) = 1;
        if ((FLD(hero_us, s16, 0x1FE) == 0) && (FLD(FLD(FLD(hero_us, u8 *, 0x25C0), u8 *, 0x24), s32, 0x120) != 0)) {
            if ((pad_pressed_within(0x80, 7, 0, 0) != 0) || ((FLD(hero_us, s16, 0x2884) == 0) && (pad_pressed_within(0xA, 7, 0, 0) != 0))) {
                if (FLD(hero_us, s16, 0x2884) != 0) {
                    hero_change_state_marcadia_us(0x32, 1);
                } else if (FLD(hero_pad_us, s32, 0x1A0) & 0xA) {
                    hero_change_state_marcadia_us(0x34, 1);
                } else {
                    hero_change_state_marcadia_us(0x32, 1);
                }
                break;
            }
        }
        if ((FLD(hero_us, u8, 0x25EA) != 0) && (FLD(hero_us, f32, 0x2848) < 0.4f) && (hero_change_state_marcadia_us(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 18.0f);
        }
        if ((FLD(hero_us, f32, 0x2838) > 0.2f) && (FLD(hero_us, s32, 0x1B8) >= 11)) {
            hero_change_state_marcadia_us(0x35, 1);
        }
        break;

    case 0x35:
        if ((FLD(hero_us, s16, 0x1F8) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x12, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x1FE) == 0) && (FLD(FLD(FLD(hero_us, u8 *, 0x25C0), u8 *, 0x24), s32, 0x120) != 0) && (pad_pressed_within(0x80, 7, 0, 0) != 0)) {
            if (FLD(hero_us, s16, 0x2884) != 0) {
                hero_change_state_marcadia_us(0x32, 1);
            } else if (FLD(hero_pad_us, s32, 0x1A0) & 0xA) {
                hero_change_state_marcadia_us(0x34, 1);
            } else {
                hero_change_state_marcadia_us(0x32, 1);
            }
            break;
        }
        if ((FLD(hero_us, f32, 0x2838) < 0.1f) && (FLD(hero_us, f32, 0x1B4) == 0.0f) && (FLD(hero_us, s32, 0x728) == 0)) {
            hero_change_state_marcadia_us(0x36, 1);
        }
        break;

    case 0x78:
        if (FLD(hero_us, s32, 0x2850) <= 0) {
            hero_change_state_marcadia_us(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 18.0f);
        } else if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0x33, 1);
        } else if (FLD(hero_us, s32, 0x1B8) >= 0x33) {
            hero_change_state_marcadia_us(0x33, 0);
        }
        break;
    case 0x77:
        if (FLD(hero_us, s32, 0x2850) <= 0) {
            hero_change_state_marcadia_us(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 18.0f);
        } else if (FLD(hero_us, s32, 0x1B8) >= 0x33) {
            hero_change_state_marcadia_us(0x36, 0);
        }
        break;
    case 0x1:
    {
        u8 *p;
        s32 ok;
        s32 late;
        s32 anim;
        if ((FLD(hero_us, u8, 0x25E4) == 0) && ((FLD(hero_us, u8, 0x25EB) == 0) || (FLD(hero_us, u8, 0x25E5) != 0))) {
            if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
                hero_anim_set(0xD, 0, 8.0f);
            } else {
                s32 a = hero_idle_anim(1);
                if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != a) {
                    hero_anim_set(a, 0, 8.0f);
                }
            }
        }
        p = FLD(hero_us, u8 *, 0x1200);
        ok = 1;
        if ((p != NULL) && (moby_is_wrench(p) != 0)) {
            if ((FLD(p, u8, 0x20) != 0) && (hero_camera_allowed() == 0)) {
                ok = 0;
            }
        }
        late = 0;
        if (FLD(hero_us, u8, 0x25E5) == 0) {
            late = FLD(hero_us, s32, 0x1B8) >= 0x1F;
        }
        if ((!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(4, 0)) && ok) || late) {
            if (FLD(hero_us, u8, 0x25E4) != 0) {
                hero_change_to_idle(0);
            } else if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
                hero_change_state_marcadia_us(4, 1);
            } else {
                hero_change_state_marcadia_us(0, 0);
                anim = hero_idle_anim(1);
                if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != anim) {
                    hero_anim_set(anim, 0, 8.0f);
                }
            }
        }
        break;
    }

    case 0x2F:
        if (!(FLD(hero_pad_us, s32, 0x1A0) & FLD(hero_us, s32, 0x1210)) && (FLD(hero_us, s16, 0x1EC) == 0)) {
            if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0x31) {
                hero_change_state_marcadia_us(0, 0);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;

    case 0x14:
    {
        u8 *rec;
        s32 frames;
        if (FLD(hero_us, u32, 0x25C4) == 0x14) {
            s32 n = (s32)(hero_ticks_to_land(60.0f, 0.0361111127f, -1.0f));
            f32 c00 = FLD(hero_us, f32, 0xBE0);
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                FLD(hero_us, f32, 0xC00) = 0.33f;
            } else if ((c00 != 0.0f) && (FLD(hero_us, s16, 0x36E) != 0) && (n != 0) && (((f32)top - FLD(hero_us, f32, 0xC18)) > 1.0f)) {
                hero_anim_rate_to_frame((f32)top, (f32)n, 0.5f, -1.0f);
                if ((FLD(hero_us, f32, 0x33C) < 0.7f) && (FLD(hero_us, f32, 0xC00) < 0.75f)) {
                    FLD(hero_us, f32, 0xC00) = 0.75f;
                }
            } else if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, f32, 0xC18) < (f32)top)) {
                FLD(hero_us, f32, 0xC00) = 2.0f;
            } else {
                FLD(hero_us, f32, 0xC00) = 1.0f;
            }
        }
        rec = (u8 *)&hero_melee_attacks_marcadia_us[FLD(hero_us, s16, 0xBDC)];
        frames = ((s32)(FLD(hero_us, f32, 0xC18)) - FLD(rec, s32, 0xC)) * 2;
        if ((f32)FLD(rec, s32, 0x14) < FLD(hero_us, f32, 0xC18)) {
            if (FLD(hero_us, s32, 0xC0C) != 0) {
                break;
            }
            if (pad_pressed_within(func_0039E928(0x40, 0), frames, 0, 0) != 0) {
                if (!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
                    hero_change_state_marcadia_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if ((FLD(hero_us, s32, 0xC0C) == 0) && ((f32)FLD(rec, s32, 0x18) < FLD(hero_us, f32, 0xC18))) {
            hero_change_state_marcadia_us(0, 0);
        }
        break;
    }

    case 0x13:
    case 0x15:
    {
        u8 *rec = (u8 *)&hero_melee_attacks_marcadia_us[FLD(hero_us, s16, 0xBDC)];
        s32 frames = ((s32)(FLD(hero_us, f32, 0xC18)) - FLD(rec, s32, 0xC)) * 2;
        u32 st = FLD(hero_us, u32, 0x25C4);
        s32 lim;
        f32 h;
        if (st == 0x15) {
            frames = 8;
        }
        if ((f32)FLD(rec, s32, 0x14) < FLD(hero_us, f32, 0xC18)) {
            if (FLD(hero_us, s32, 0xC0C) != 0) {
                goto tail13;
            }
            if ((st != 0x15) || (FLD(hero_us, s16, 0x368) != 1)) {
                if (pad_pressed_within(func_0039E928(0x40, 0), frames, 0, 0) != 0) {
                    if (!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
                        hero_change_state_marcadia_us(7, 1);
                        break;
                    }
                    if (hero_crouch_jump_us() != 0) {
                        break;
                    }
                }
            }
        }
        if (FLD(hero_us, s32, 0xC0C) != 0) {
            goto tail13;
        }
        if (FLD(hero_us, f32, 0xC18) > 34.0f) {
            if (FLD(hero_us, f32, 0x2838) > 0.9f) {
                hero_change_state_marcadia_us(2, 0);
                if (FLD(hero_us, u32, 0x25C4) == 2) {
                    hero_anim_set(3, hero_walk_start_keyframes_marcadia_us[FLD(hero_us, s32, 0x25C8)], 13.0f);
                }
                break;
            }
        }
        if (FLD(hero_us, s32, 0xC0C) != 0) {
            goto tail13;
        }
        lim = FLD(rec, s32, 0x18);
        h = FLD(hero_us, f32, 0xC18);
        if ((f32)lim < h) {
            if (FLD(hero_us, f32, 0x2838) > 0.8f) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            if (((f32)(lim + 5) < h) || (FLD(hero_us, s32, 0xC08) & 2)) {
                hero_change_state_marcadia_us(0, 0);
            }
            break;
        }
    tail13:
        if (FLD(hero_us, u32, 0x25C4) == 0x15) {
            if ((FLD(hero_us, s32, 0x1228) != 9) && (FLD(hero_us, s32, 0x1228) != 0x7F)) {
                hero_change_state_marcadia_us(0, 1);
                break;
            }
            if ((FLD(hero_us, u32, 0x25C4) == 0x15) && (FLD(hero_us, s32, 0x1B8) >= 0x65) && (FLD(hero_us, s32, 0xC24) < 0x1A)) {
                hero_anim_jump_next_step_us(2);
                FLD(hero_us, s32, 0xC24) = 0x1A;
            }
        }
        break;
    }

    case 0x88:
        if (FLD(hero_us, f32, 0xC18) > 37.0f) {
            if (FLD(hero_us, s32, 0xC0C) != 0) {
                goto tail88;
            }
            if (pad_pressed_within(func_0039E928(0x40, 0), 7, 0, 0) != 0) {
                if (!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
                    hero_change_state_marcadia_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if (FLD(hero_us, s32, 0xC0C) != 0) {
            goto tail88;
        }
        if (FLD(hero_us, f32, 0xC18) > 37.0f) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, 15.0f);
            break;
        }
    tail88:
        if ((FLD(hero_us, u32, 0x25C4) == 0x15) && (FLD(hero_us, s32, 0x1B8) >= 0x65) && (FLD(hero_us, s32, 0xC24) < 0x1A)) {
            hero_anim_jump_next_step_us(2);
            FLD(hero_us, s32, 0xC24) = 0x1A;
        }
        break;
    case 0x7C:
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 turned;
        u32 st;
        if ((FLD(hero_us, u8, 0x3EE) != 0) && ((FLD(hero, f32, 0x44) > 0.9f) || (FLD(hero, u8, 0x42) != 0xFF))) {
            FLD(hero_us, u8, 0x3EE) = 0;
        }
        if ((FLD(hero_us, u8, 0x147C) != 0) && (FLD(hero_us, s16, 0x36C) == 0)) {
            hero_change_state_marcadia_us(0x7B, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) >= 7) && ((FLD(hero_us, s32, 0x25D4) != 0x12) || (FLD(hero_us, u8, 0x25EA) == 0)) && (FLD(hero_us, f32, 0x33C) > 1.35f) && (hero_ground_ahead_us() == 0)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        n = 9;
        if (FLD(hero_us, s16, 0x1EE) != 0) {
            n = 1;
        }
        if ((pad_pressed_within(func_0039E928(0x40, 0), n, 0, 0) != 0) && ((FLD(hero_us, s16, 0x36E) < 8) || (FLD(hero_us, f32, 0x33C) < 0.5f) || (FLD(hero_us, s16, 0x202) != 0))) {
            hero_stick_move(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if ((FLD(hero_us, f32, 0x2838) > 0.85f) && (FLD(hero_us, s16, 0x1434) == 0) && ((FLD(hero_us, s32, 0x16B0) != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                hero_change_state_marcadia_us(9, 1);
            } else {
                hero_change_state_marcadia_us(7, 1);
            }
            break;
        }
        if (FLD(hero_us, s16, 0x36E) != 0) {
            break;
        }
        if (((FLD(hero_us, u8, 0x1474) == 0) || ((FLD(hero_us, f32, 0x174) < 0.0333333351f) && (FLD(hero_us, f32, 0x340) < 0.08726646f))) && (FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        turned = hero_strafe_off_camera(0.034906585f);
        st = FLD(hero_us, u32, 0x25C4);
        if (st == 2) {
            if (((FLD(hero_us, f32, 0x2838) < 0.17f) || (FLD(hero_us, s16, 0x1E0) != 0)) && (turned == 0) && ((FLD(hero_us, s32, 0x3F0) == 0) || (fabs_asm(FLD(hero_us, f32, 0x1A8)) < 0.017453292f))) {
                s32 anim;
                if (func_L01_00503310() != 0) {
                    break;
                }
                if (hero_change_state_marcadia_us(0, 0) != 0) {
                    func_003BF640(hero_us + 0x160, 0.0250000022f);
                    if (FLD(hero_us, f32, 0x1B4) > 0.0250000022f) {
                        FLD(hero_us, f32, 0x1B4) = 0.0250000022f;
                    }
                    anim = hero_idle_anim(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 15.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim_us();
            }
        }
        if ((FLD(hero_us, s16, 0x368) == 0) && (FLD(hero_us, s32, 0x1278) == 0xD) && (FLD(hero_us, s32, 0x2634) != 0)) {
            FLD(hero_us, s32, 0x2650) = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if (FLD(hero_us, s16, 0x368) != 0) {
            flag = 1;
        }
        if (!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
            if (FLD(hero_us, s32, 0x1B8) >= 0x3D) {
                flag = one;
            }
        }
        if (FLD(hero_us, u8, 0x25E9) != 0) {
            flag = one;
        }
        if (flag != 0) {
            if (FLD(hero_us, s32, 0x2634) != 0) {
                FLD(hero_us, s32, 0x2650) = one;
            }
            hero_play_sound(9, 0);
            FLD(hero_us, s16, 0x1E0) = 0x1E;
            hero_change_state_marcadia_us(3, 0);
            hero_anim_set(6, 4, 11.0f);
        } else if (FLD(hero_us, s32, 0x984) != 0) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
        } else {
            if (FLD(hero_us, u8, 0x2A7) != 0) {
                f32 a = func_00388770(hero_us + 0x110);
                if (a < func_00388770(hero_us + 0xF0) * 0.75f) {
                    hero_change_state_marcadia_us(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(NULL, 1.0f, 1.25f) != 0) {
                    hero_change_state_marcadia_us(0x7C, 1);
                    break;
                }
            }
            *(s128 *)v30 = 0;
            v30[0] = -0.0833333358f;
            func_003BDA38(FLD(hero_us, s8 *, 0x25C0), 0x16, (s8 *)v10);
            func_003BDA38(FLD(hero_us, s8 *, 0x25C0), 0x17, (s8 *)v20);
            particle_spawn_jet(FLD(hero_us, s8 *, 0x25C0), v10, v30, (s32 *)hero_jet_particle_config_marcadia_us, 1);
            particle_spawn_jet(FLD(hero_us, s8 *, 0x25C0), v10, v30, (s32 *)hero_jet_second_particle_config_marcadia_us, 1);
            particle_spawn_jet(FLD(hero_us, s8 *, 0x25C0), v20, v30, (s32 *)hero_jet_particle_config_marcadia_us, 1);
            particle_spawn_jet(FLD(hero_us, s8 *, 0x25C0), v20, v30, (s32 *)hero_jet_second_particle_config_marcadia_us, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity_marcadia_us != 0) {
            if (func_003887C8(hero_us + 0x80, hero_us + 0x80 + 0x1AC0) < 0.4f) {
                if (FLD(hero_us, f32, 0x170) < 0.0450000018f) {
                    hero_change_state_marcadia_us(0x68, 1);
                } else if ((FLD(hero_us, u8, 0x25E4) != 0) && (FLD(hero_us, f32, 0x170) >= 0.0450000018f)) {
                    hero_change_state_marcadia_us(0x67, 1);
                }
                break;
            }
        } else if (func_00388800(hero_us + 0x80, hero_us + 0x80 + 0x1AC0) < 0.3f) {
            if ((FLD(hero_us, f32, 0x170) < 0.0450000018f) && (func_00389468(FLD(hero_us, f32, 0x98), FLD(hero_us, f32, 0x1B4C)) < 0.034906585f)) {
                hero_change_state_marcadia_us(0x68, 1);
            } else if ((FLD(hero_us, u8, 0x25E4) != 0) && (FLD(hero_us, f32, 0x170) >= 0.0450000018f)) {
                hero_change_state_marcadia_us(0x67, 1);
            }
            break;
        }
        hero_walk_anim_us();
        break;
    case 0x67:
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0x66, 1);
        }
        break;
    case 0x68:
    {
        if ((FLD(hero_us, s32, 0xC08) & 2) || (FLD(hero_us, s32, 0x1B50) != 0)) {
            hero_change_state_marcadia_us(0, 1);
        }
        if (level_custom_gravity_marcadia_us != 0) {
            if (func_003887C8(hero_us + 0x80, hero_us + 0x80 + 0x1AC0) > 0.4f) {
                hero_change_state_marcadia_us(0x66, 1);
            }
        } else if (func_00388800(hero_us + 0x80, hero_us + 0x80 + 0x1AC0) > 0.3f) {
            hero_change_state_marcadia_us(0x66, 1);
        }
        break;
    }
    case 0x6A:
        if ((FLD(hero_us, s32, 0x1B70) < 3) && ((FLD(hero_us, s32, 0x1B70) * 7 + 10) < FLD(hero_us, s32, 0x1B8)) && (pad_pressed_within(func_0039E928(0x40, 0), 7, &sp34, 0) != 0)) {
            hero_change_state_marcadia_us(0x6B, 1);
        }
        if (!(FLD(hero_us, f32, 0x88) < (FLD(hero_us, f32, 0x354) - 1.2f)) && (FLD(hero_us, s32, 0x1B8) < 0xAB)) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x7D:
        if (!(FLD(hero_us, f32, 0x88) < (FLD(hero_us, f32, 0x354) - 1.2f)) && (FLD(hero_us, s32, 0x1B8) < 0x97)) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x72:
        if ((f32)hero_melee_attacks_marcadia_us[FLD(hero_us, s16, 0xBDC)].w[6] < FLD(hero_us, f32, 0xC18)) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x3:
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x1E0) == 0) && (FLD(hero_pad_us, s32, 0x1A4) & func_0039E928(0x40, 0))) {
            hero_change_state_marcadia_us(7, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x1E0) == 0) && (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) >= 9) && (FLD(hero_us, f32, 0x33C) > 0.3f)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0, 1);
            break;
        }
        if (!(FLD(hero_us, f32, 0x2838) > 0.2f) || (FLD(hero_us, s16, 0x1E0) != 0)) {
            break;
        }
        if (hero_idle_anim(0) != 0x4A) {
            if (FLD(hero_us, f32, 0x1B4) == 0.0f) {
                hero_change_state_marcadia_us(0, 0);
                break;
            }
        } else if ((FLD(hero_us, f32, 0xC18) > 10.0f) && (hero_change_state_marcadia_us(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 17.0f);
        }
        if (FLD(hero_us, f32, 0x2838) > 0.5f) {
            hero_change_state_marcadia_us(2, 1);
        }
        break;

    case 0x4:
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((FLD(hero_us, s32, 0x1B8) >= 0xC) && !(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
            break;
        }
        if (FLD(hero_us, u8, 0x147C) != 0) {
            if (FLD(hero_us, s16, 0x36C) == 0) {
                hero_change_state_marcadia_us(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump_us() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xF, 0, 0) != 0) && (FLD(hero_us, u8, 0x121A) == 0) && (FLD(hero_us, s32, 0x1228) == 9)) {
            hero_change_state_marcadia_us(0x15, 1);
        }
        if (FLD(hero_us, s16, 0x36E) >= 9) {
            if ((FLD(hero_us, s32, 0x25D0) != 8) || (FLD(hero_us, s32, 0x1B8) >= 0xF)) {
                hero_change_state_marcadia_us(6, 1);
            }
        }
        break;

    case 0x8F:
        if (FLD(hero_us, s32, 0x1228) != 0xB) {
            hero_change_state_marcadia_us(0, 1);
            break;
        }
        if (FLD(hero_us, s32, 0xA9C) != 0) {
            if (FLD(hero_us, u8 *, 0xA90) != NULL) {
                moby_set_triggered(FLD(hero_us, u8 *, 0xA90), 1);
            }
            hero_change_state_marcadia_us(0x90, 1);
        }
        break;
    case 0x90:
        if (FLD(hero_us, s32, 0x1B8) >= 0x5B) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x23:
        if (FLD(hero_us, s32, 0x1228) != 0xB) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        hero_anim_rate_to_frame(10.0f, FLD(hero_us, f32, 0xA2C), 0.5f, -1.0f);
        if ((FLD(hero_us, f32, 0xA2C) < 22.0f) && (FLD(hero_us, f32, 0xA2C) < 30.0f)) {
            hero_anim_set(0xA, 0, 16.0f);
        }
        go = 0;
        if (!(FLD(hero_pad_us, s32, 0x1A0) & FLD(hero_us, s32, 0x1210))) {
            if (FLD(hero_us, f32, 0xA2C) > 25.0f) {
                FLD(hero_us, s32, 0xA48) = 1;
            }
            go = 1;
        }
        if ((FLD(hero_us, s32, 0x25C8) == 1) && (FLD(hero_us, f32, 0xA20) < 0.0666666701f)) {
            go = 1;
        }
        if (go != 0) {
            FLD(hero_us, f32, 0x1B4) = FLD(hero_us, f32, 0xA20);
            if (FLD(hero_us, f32, 0x1B4) > 0.116666675f) {
                FLD(hero_us, f32, 0x1B4) = 0.116666675f;
            }
            if (FLD(hero_us, f32, 0x33C) < 0.3f) {
                hero_change_state_marcadia_us(0, 0);
                hero_anim_set(hero_idle_anim(0), 0, 30.0f);
                break;
            }
            if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0xA) {
                hero_change_state_marcadia_us(6, 0);
            } else {
                hero_change_state_marcadia_us(6, 0);
                hero_anim_set(0xA, 0, 17.0f);
            }
            FLD(hero_us, f32, 0xA04) = 0.0116666667f;
            FLD(hero_us, f32, 0xA00) = 0.00805555563f;
            FLD(hero_us, s32, 0x280C) = 0;
        }
        break;
    }

    case 0x25:
        if (!(FLD(hero_pad_us, s32, 0x1A0) & FLD(hero_us, s32, 0x1210))) {
            FLD(hero_us, f32, 0x1B4) = FLD(hero_us, f32, 0xA20);
            if (FLD(hero_us, f32, 0x1B4) > 0.116666675f) {
                FLD(hero_us, f32, 0x1B4) = 0.116666675f;
            }
            if (FLD(hero_us, f32, 0x33C) < 0.4f) {
                hero_change_state_marcadia_us(0, 1);
            } else {
                hero_change_state_marcadia_us(6, 1);
                FLD(hero_us, s32, 0x280C) = 0;
            }
        }
        break;

    case 0x2B:
        if (!(FLD(hero_pad_us, s32, 0x1A0) & FLD(hero_us, s32, 0x1210))) {
            s32 t = FLD(hero_us, s32, 0x1B8);
            if (t >= 11) {
                if (t < 0x28) {
                    FLD(hero_us, s32, 0xA48) = 1;
                }
                hero_change_state_marcadia_us(0x2C, 1);
                FLD(hero_us, f32, 0xA04) = 0.00194444449f;
                FLD(hero_us, f32, 0xA00) = 0.0075000003f;
            }
        }
        break;

    case 0x17:
        if (FLD(hero_us, f32, 0xC18) > 12.0f) {
            hero_change_state_marcadia_us(0x18, 0);
        }
        break;

    case 0x18:
        if ((FLD(hero_us, s32, 0xC08) & 2) && (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0x20)) {
            hero_anim_set(0x21, 0, 5.0f);
        }
        hero_stick_move(0, 1.0f);
        if (hero_detect_ledge_us((s8 *)(hero_us + 0x80), (s8 *)(hero_us + 0x90), NULL) == 0) {
            hero_change_state_marcadia_us(6, 1);
            FLD(hero_us, s16, 0x1D0) = 10;
            break;
        }
        if (((FLD(hero_us, f32, 0x2838) > 0.5f) && (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) > 2.3561945f)) || (FLD(hero_pad_us, s32, 0x1A4) & func_0039E928(8, 0))) {
            hero_change_state_marcadia_us(6, 1);
            FLD(hero_us, s8, 0x25F0) = 1;
            FLD(hero_us, s16, 0x1D0) = 10;
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 0x11, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x1B, 1);
            break;
        }
        if (FLD(hero_us, f32, 0x2838) > 0.5f) {
            if (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) < 0.785398185f) {
                *(s128 *)v10 = *(s128 *)(hero_us + 0x80);
                v10[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) * 0.3f;
                v10[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)(hero_us + 0x90), NULL) != 0) {
                    hero_change_state_marcadia_us(0x19, 1);
                }
                break;
            }
        }
        if (FLD(hero_us, f32, 0x2838) > 0.5f) {
            if (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) < 0.785398185f) {
                *(s128 *)v10 = *(s128 *)(hero_us + 0x80);
                v10[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) * 0.3f;
                v10[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)(hero_us + 0x90), NULL) != 0) {
                    hero_change_state_marcadia_us(0x1A, 1);
                }
            }
        }
        break;

    case 0x19:
    case 0x1A:
    {
        f32 side;
        *(s128 *)v10 = FLD(hero_us + 0x80, s128, 0);
        side = 1.57079637f;
        if (FLD(hero_us, u32, 0x25C4) == 0x1A) {
            side = -1.57079637f;
        }
        v10[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), side)) * 0.3f;
        v10[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, f32, 0x2838) < 0.5f) || (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), side)) > 0.785398185f) || (hero_detect_ledge_us((s8 *)v10, (s8 *)(hero_us + 0x90), NULL) == 0)) {
            if (FLD(hero_us, s32, 0xC08) & 2) {
                hero_change_state_marcadia_us(0x18, 1);
                break;
            }
        }
        if ((FLD(hero_us, f32, 0x2838) > 0.5f) && (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) > 2.3561945f)) {
            hero_change_state_marcadia_us(6, 1);
            FLD(hero_us, s8, 0x25F0) = 1;
            FLD(hero_us, s16, 0x1D0) = 0x28;
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x1B, 1);
        }
        break;
    }

    case 0x7B:
        if (FLD(hero_us, s32, 0x1B8) >= 0x12D) {
            hero_death_done_us();
        }
        if (FLD(hero_us, u8, 0x147C) == 0) {
            if (FLD(hero_us, s16, 0x36E) != 0) {
                hero_change_state_marcadia_us(6, 1);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if ((FLD(hero_us, s32, 0x25C8) == 0) && ((FLD(hero_us, s32, 0x1B8) >= 0x12) || (FLD(hero_us, f32, 0x33C) > 1.75f))) {
            hero_anim_set(0xB, 0, 16.0f);
            FLD(hero_us, s32, 0x25C8) = 1;
            if (FLD(hero_us, u32, 0x25C4) == 0x2C) {
                FLD(hero_us, s32, 0x280C) = 7;
            } else {
                FLD(hero_us, s32, 0x280C) = 0;
            }
        }
        if (FLD(hero_us, s16, 0x36E) == 0) {
            hero_footstep_with_delayed_entry_us();
            if (FLD(hero_us, f32, 0x118) < -0.150000006f) {
                FLD(hero_us, f32, 0x118) = -0.150000006f;
            }
            if (FLD(hero_us, f32, 0xF8) < -0.150000006f) {
                FLD(hero_us, f32, 0xF8) = -0.150000006f;
            }
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = FLD(hero_us, s32, 0x35C) == 0;
                if (FLD(hero_us, s32, 0x1B8) >= 0x5A) {
                    if (hero_change_state_marcadia_us(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 6.0f);
                    }
                    if (low != 0) {
                        FLD(hero_us, s16, 0x1E0) = 0x16;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (FLD(hero_us, s32, 0x25C8) == one) {
                    if (hero_change_state_marcadia_us(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(hero_us + 0x160, hero_us + 0x160, 0.0f);
                    func_003BF640((f32 *)(hero_us + 0x160), 0.116666675f);
                    FLD(hero_us, s16, 0x1E0) = 7;
                    if (FLD(hero_us, s32, 0x25D0) == 0x2C) {
                        FLD(hero_us, s16, 0x1E0) = 10;
                    }
                    if ((low != 0) && (FLD(hero_us, s32, 0x1B8) >= 0x33)) {
                        FLD(hero_us, s16, 0x1E0) = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((FLD(hero_us, f32, 0x2838) > 0.5f) && (FLD(hero_us, s16, 0x1E0) == 0)) {
                    hero_change_state_marcadia_us(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (FLD(hero_us, f32, 0x174) > 0.0500000045f) {
                    if (hero_change_state_marcadia_us(3, 0) != 0) {
                        hero_anim_set(6, 0, 12.0f);
                        func_003BF640((f32 *)(hero_us + 0x160), 0.12833333f);
                    }
                } else {
                    hero_change_state_marcadia_us(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (FLD(hero_us, s32, 0x2850) > 0) {
            if ((FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(0x40, 0)) && (heli_pack_owned_us[0] != 0) && (hero_item_in_slot(3) != 4) && (FLD(hero_us, s16, 0x2884) == 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (FLD(hero_us, f32, 0x33C) > 0.6f)) {
                hero_change_state_marcadia_us(8, 1);
                break;
            }
            if ((FLD(hero_us, s16, 0x202) >= 0x29) && (hero_walk_jump((FLD(hero_us, s16, 0x1EE) != 0) ? 1 : 6, 0) != 0)) {
                break;
            }
            if (FLD(hero_us, s32, 0x528) != 0) {
                hero_change_state_marcadia_us(0x17, 1);
                break;
            }
        }
        break;

    case 0x79:
        if (FLD(hero_us, s32, 0x1B8) < 0x79) {
            break;
        }
        hero_death_done_us();
        return;
    case 0xB0:
        if (FLD(hero_us, f32, 0x33C) < 3.0f) {
            hero_change_state_marcadia_us(8, 1);
            goto end;
        }
        break;
    case 0x8:
        if ((FLD(hero_us, s32, 0x1D4) != 0) && (FLD(hero_us, s32, 0x1B8) < 9)) {
            s32 prev = FLD(hero_us, s32, 0x25D0);
            s32 ok = 0;
            if ((prev == 7) || (prev == 9) || (prev == 0xE) || (prev == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_marcadia_us(0x11, 1);
            }
            break;
        }
        if ((FLD(hero_us, s32, 0x1B8) >= 0x1F) && (FLD(hero_us, s16, 0x22C) == 0) && !(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(0x40, 0)) && !(FLD(hero_pad_us, s32, 0x1C0) & func_0039E928(0x40, 0))) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (FLD(hero_us, s32, 0x528) != 0) {
            hero_change_state_marcadia_us(0x17, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) != 0) && !(FLD(hero_us, f32, 0x33C) < 0.4f)) {
            break;
        }
        if (FLD(hero_us, s32, 0x1B8) < 10) {
            FLD(hero_us, s16, 0x1EE) = 0xC - FLD(hero_us, u16, 0x1B8);
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, s32, 0x25D0) == 0x10) && (FLD(hero_us, s32, 0x1B8) < 4)) {
            if (hero_change_state_marcadia_us(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                FLD(hero_us, s16, 0x1E0) = 0x22;
            }
            break;
        }
        if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_tunables_marcadia_us[0] < FLD(hero_us, f32, 0x1B0)) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) < 1.5707964f)) {
            if ((FLD(hero_us, u8, 0x1474) != 0) || (FLD(hero_us, u8, 0x25EA) != 0)) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            hero_change_state_marcadia_us(2, 0);
            if (FLD(hero_us, u32, 0x25C4) == 2) {
                FLD(hero_us, s32, 0x25C8) = 1;
                hero_anim_set(4, 2, 8.0f);
                FLD(hero_us, s8, 0x3EE) = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_tunables_marcadia_us[0] < FLD(hero_us, f32, 0x1B0)) {
            if ((FLD(hero_us, u8, 0x1474) != 0) || (FLD(hero_us, u8, 0x25EA) != 0)) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            hero_change_state_marcadia_us(2, 0);
            if (FLD(hero_us, u32, 0x25C4) == 2) {
                FLD(hero_us, s32, 0x25C8) = 1;
                hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia_us, 12.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (FLD(hero_us, s16, 0x36E) == 0) {
            if (hero_change_state_marcadia_us(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_marcadia_us(0, 0) != 0) {
            hero_anim_set(7, 0x17, 9.0f);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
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
    case 0x6B:
    case 0x73:
    case 0x86:
    {
        s32 near;
        s16 lo;
        s32 now;
        u32 sa;
        u32 sc;
        s32 lim;
        s32 frames;
        if (FLD(hero_us, u8, 0x4FE) != 0) {
            s32 n = hero_flip_window_us();
            if ((n > 0) && ((FLD(hero_us, s32, 0x1B8) < n) || (FLD(hero_us, u8, 0x46C) != 0)) && (FLD(hero_us, s32, 0x360) != 0)) {
                if ((FLD(hero_us, u32, 0x25C4) != 0xB) || (pad_pressed_within(func_0039E928(0x40, 0), 7, 0, 0) != 0)) {
                    s32 go = 1;
                    if ((FLD(hero_us, u32, 0x25C4) == 0x1B) || (FLD(hero_us, u8, 0x46C) != 0)) {
                        if (pad_pressed_within(func_0039E928(0x40, 0), 7, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if (FLD(hero_us, u32, 0x25C4) == 0xB) {
                        if (FLD(hero_us, u8, 0x46C) == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (pad_pressed_within(0x1F000, 5, 0, 0) != 0) && (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
                        hero_change_state_marcadia_us(0xB, 1);
                        break;
                    }
                }
            }
        }
        if ((FLD(hero_us, u32, 0x25C4) == 0x1B) && (FLD(hero_us, s32, 0x1B8) >= 0xE) && (FLD(hero_us, f32, 0x298) > 1.3f)) {
            FLD(hero_us, s8, 0x25F0) = 0;
            FLD(hero_us, s8, 0x25ED) = 0;
        }
        if ((FLD(hero_us, s32, 0x1B8) < 3) && (pad_pressed_within(func_0039E928(8, 0), 2, 0, 0) != 0) && ((sa = FLD(hero_us, u32, 0x25C4)) != 0x10) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x6B)) {
            if ((hero_item_in_slot(3) == 2) && (heli_pack_owned_us[0] != 0) && (FLD(hero_us, s16, 0x2884) == 0) && (FLD(hero_us, f32, 0x178) > 0.0150000006f)) {
                hero_change_state_marcadia_us(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (FLD(hero_us, s16, 0x2884) == 0) && (FLD(hero_us, f32, 0x178) > 0.0150000006f) && (FLD(hero_us, s16, 0x1E4) == 0)) {
                hero_change_state_marcadia_us(0x10, 1);
            }
        }
        if (FLD(hero_us, s16, 0x4EA) < FLD(hero_us, s32, 0x1B8)) {
            if (FLD(hero_us, u8, 0x46C) == 0) {
                hero_change_state_marcadia_us(6, 1);
                break;
            }
        } else if ((FLD(hero_us, u8, 0x46C) == 0) && ((FLD(hero_us, u32, 0x25C4) == 0xA) || (FLD(hero_us, u32, 0x25C4) == 0x10)) && (FLD(hero_us, f32, 0x298) < 0.9f) && (FLD(hero_us, u8, 0x2A7) != 0) && (func_00388770(hero_us + 0xF0) > 0.116666675f)) {
            f32 a = func_00388770(hero_us + 0x110);
            if ((a < func_00388770(hero_us + 0xF0) * 0.5f) && (FLD(hero_us, s32, 0x528) == 0) && (FLD(hero_us, f32, 0x33C) < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_marcadia_us(0x7C, 1);
                break;
            }
        }
        near = 0;
        if ((FLD(hero_us, u32, 0x25C4) == 0xE) && (FLD(hero_us, f32, 0xC18) < 35.0f)) {
            near = 1;
        }
        lo = FLD(hero_us, s16, 0x47C);
        now = FLD(hero_us, s32, 0x1B8);
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            if (FLD(hero_us, u8, 0x46D) != 0) {
                f32 left = (f32)(FLD(hero_us, s32, 0x400) - now);
                if (left > 0.0f) {
                    hero_anim_rate_to_frame(FLD(hero_us, f32, 0x408), left, FLD(hero_us, f32, 0x4E4), -1.0f);
                }
            } else if (FLD(hero_us, u32, 0x25C4) != 0xE) {
                hero_ticks_to_apex((f32 *)(hero_us + 0x80), (f32 *)(hero_us + 0xF0), &sp38, FLD(hero_us, f32, 0x4F0));
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), (f32)sp38, FLD(hero_us, f32, 0x4E4), -1.0f);
                if (FLD(hero_us, f32, 0xC00) > 1.5f) {
                    FLD(hero_us, f32, 0xC00) = 1.5f;
                }
            }
            break;
        }
        if ((FLD(hero_us, u8, 0x46D) != 0) && (now >= FLD(hero_us, s32, 0x400)) && (now < FLD(hero_us, s32, 0x404))) {
            f32 left = (f32)(FLD(hero_us, s32, 0x410) - FLD(hero_us, s32, 0x400));
            if (left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), left, FLD(hero_us, f32, 0x4E4), -1.0f);
            }
            break;
        }
        if (FLD(hero_us, s32, 0x358) == 1) {
            hero_play_sound(0xC, 0);
            hero_water_splash_us(3, 0x18, 1);
        }
        {
            u8 c = FLD(hero_us, u8, 0x46C);
            if (c != 0) {
                FLD(hero_us, u8, 0x46C) = c + 1;
            } else if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, u8, 0x46E) != 0) && (near == 0)) {
                hero_footstep_with_delayed_entry_us();
                FLD(hero_us, u8, 0x46C) = 1;
                FLD(hero_us, s8, 0x285F) = 0;
                if ((FLD(hero_us, f32, 0x2838) < 0.2f) && (FLD(hero_us, f32, 0x1B4) > 0.0416666679f)) {
                    FLD(hero_us, f32, 0x1B4) = 0.0416666679f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = (s32)(FLD(hero_us, f32, 0x4A0)) + 2;
                    if (FLD(hero_us, f32, 0xC18) < FLD(hero_us, f32, 0x49C) - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough(FLD(hero, u8, 0x43)), k, 7.0f);
                    }
                }
            }
        }
        if (FLD(hero_us, u8, 0x46C) != 0) {
            FLD(hero_us, f32, 0xC00) = 1.0f;
        } else if (FLD(hero_us, u8, 0x46E) != 0) {
            s32 cur;
            if ((s32)FLD(hero, u8, 0x41) < (s32)(FLD(hero_us, f32, 0x4A0))) {
                if ((FLD(hero_us, u32, 0x25C4) == 0xE) && (FLD(hero_us, f32, 0xC18) < 37.0f)) {
                    func_003BEBF8((f32 *)(hero_us + 0xC00), 1.0f, 0.150000006f);
                } else {
                    FLD(hero_us, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero_us, f32, 0x4F0), -1.0f));
                    hero_anim_rate_to_frame(FLD(hero_us, f32, 0x49C), (f32)FLD(hero_us, s16, 0x47E), FLD(hero_us, f32, 0x4E4), 0.200000003f);
                }
                if (near == 0) {
                    s32 k = (s32)(FLD(hero_us, f32, 0x4A0)) + 2;
                    if (FLD(hero_us, f32, 0xC00) > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough(FLD(hero, u8, 0x43)), k, (f32)(FLD(hero_us, s16, 0x47E) + 3));
                    }
                }
                if (FLD(hero_us, f32, 0xC00) < 0.2f) {
                    FLD(hero_us, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero_us, f32, 0xC00) > 2.7f) {
                    FLD(hero_us, f32, 0xC00) = 2.7f;
                }
            }
            cur = FLD(hero_us, u32, 0x25C4);
            if ((cur == 9) && ((FLD(hero_us, f32, 0x49C) - FLD(hero_us, f32, 0xC18)) > 6.0f) && ((hero_sequence_passthrough(FLD(hero, u8, 0x42)) == 8) || (hero_sequence_passthrough(FLD(hero, u8, 0x42)) == cur)) && (FLD(hero, u8, 0x42) == FLD(hero, u8, 0x43)) && (FLD(hero_us, f32, 0x1B0) < hero_walk_speed_tunables_marcadia_us[3] * 0.0166666675f * 0.1f) && (FLD(hero_us, f32, 0x174) < 0.0416666679f)) {
                f32 rate = 9.0f / FLD(hero_us, f32, 0xC00);
                s32 at;
                if (rate > 10.0f) {
                    rate = 10.0f;
                }
                at = (s32)(FLD(hero_us, f32, 0xC18)) + 4;
                hero_anim_set(7, at / 2, rate);
                FLD(hero_us, s32, 0x25C4) = 7;
            }
            {
                s32 a = (s32)(FLD(hero_us, f32, 0xC18));
                if (a == (s32)(FLD(hero_us, f32, 0x49C))) {
                    FLD(hero_us, s32, 0xC00) = 0;
                }
            }
        }
        if (FLD(hero_us, u8, 0x46C) != 0) {
            if (FLD(hero_us, u32, 0x25C4) == 0xA) {
                if (hero_change_state_marcadia_us(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    func_003886E8(hero_us + 0x160, hero_us + 0x160, 0.8f);
                }
                break;
            }
            if ((FLD(hero_us, u8, 0x147C) == 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) && (FLD(hero_us, s16, 0x36E) < 8)) {
                if (((FLD(hero_us, s16, 0x1434) != 0) || ((FLD(hero_us, s32, 0x16B0) == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (FLD(hero_us, f32, 0x2838) > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_marcadia_us(0xB, 1);
                } else if (!(FLD(hero_us, f32, 0x1B0) > hero_walk_speed_tunables_marcadia_us[0])) {
                    hero_change_state_marcadia_us(7, 1);
                } else if (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) < 1.04719758f) {
                    if (hero_walk_speed_tunables_marcadia_us[3] * 0.0166666675f * 0.85f < FLD(hero_us, f32, 0x174)) {
                        hero_change_state_marcadia_us(9, 1);
                    } else {
                        hero_change_state_marcadia_us(7, 1);
                    }
                } else {
                    hero_change_state_marcadia_us(7, 1);
                }
                break;
            }
        }
        if ((FLD(hero_us, u8, 0x46C) >= 2) && (FLD(hero_us, u32, 0x25C4) != 0xA)) {
            hero_stand_transitions();
        } else if ((FLD(hero_us, u8, 0x46E) != 0) && (FLD(hero_us, s32, 0x1B8) >= FLD(hero_us, s16, 0x4FA)) && (FLD(hero_us, f32, 0x33C) > FLD(hero_us, f32, 0x4E0))) {
            hero_change_state_marcadia_us(6, 1);
        }
        if ((FLD(hero_us, u32, 0x25C4) == 0x10) && (FLD(hero_us, s32, 0x1B8) >= 0x3D) && (FLD(hero_us, f32, 0x33C) > 1.5f)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        {
            u32 s = FLD(hero_us, u32, 0x25C4);
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((FLD(hero_us, s32, 0x1D4) != 0) && (FLD(hero_us, u8, 0x46C) == 0) && (ok != 0) && ((FLD(hero_us, u32, 0x25C4) != 0x11) || (FLD(hero_us, s32, 0x1B8) >= 0x1A)) && (pad_pressed_within(func_0039E928(0x40, 0), 7, &sp3C, 0) != 0) && (sp3C < FLD(hero_us, s32, 0x1B8))) {
                hero_change_state_marcadia_us(0x11, 1);
                break;
            }
        }
        if (((FLD(hero_us, u32, 0x25C4) == 0xA) || (FLD(hero_us, u32, 0x25C4) == 0x10)) && (FLD(hero_us, s32, 0x1B8) >= 0x1A) && (FLD(hero_us, s16, 0x36A) != 0)) {
            FLD(hero_us, s16, 0x4F6) = 0x14;
        }
        sc = FLD(hero_us, u32, 0x25C4);
        lim = 0x14;
        if (sc == 0x10) {
            lim = 8;
        }
        if ((sc == 0xE) && (FLD(hero_us, f32, 0x33C) > 4.0f)) {
            if ((FLD(hero_us, u8, 0x46E) == 0) && (FLD(hero_us, f32, 0xC00) < 1.3f)) {
                func_003BEBF8((f32 *)(hero_us + 0xC00), 1.3f, 0.100000001f);
            }
            lim = 0x11;
            FLD(hero_us, s16, 0x4F6) = lim;
        }
        frames = FLD(hero_us, s32, 0x1B8) - 4;
        if (frames <= 1) {
            frames = 2;
        }
        if (frames >= 0x1F) {
            frames = 0x1E;
        }
        if (!(FLD(hero_us, long, 0x468) & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(func_0039E928(0x40, 0), frames, 0, 0) != 0) || (FLD(hero_us, u32, 0x25C4) == 0xE) || (FLD(hero_us, u32, 0x25C4) == 0xF) || (FLD(hero_us, u32, 0x25C4) == 0xD)) {
                if ((FLD(hero_us, u32, 0x25C4) != 0xE) && (FLD(hero_us, u8, 0x25E9) == 0) && ((FLD(hero_us, u8, 0x147C) == 0) || !(FLD(hero_us, f32, 0x33C) < 0.4f)) && (FLD(hero_us, u8, 0x4FF) != 0) && (FLD(hero_us, s32, 0x1B8) >= 0xF) && ((FLD(hero_us, u8, 0x46E) == 0) || ((FLD(hero_us, f32, 0x33C) > 0.7f) && (fabs_asm(hero_up_component((s8 *)(hero_us + 0xF0))) < 0.0966666713f)))) {
                    hero_change_state_marcadia_us(0xE, 1);
                } else if ((heli_pack_owned_us[0] != 0) && (hero_item_in_slot(3) != 4) && (FLD(hero_us, s16, 0x2884) == 0) && (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(0x40, 0)) && (lim < FLD(hero_us, s32, 0x1B8)) && (FLD(hero_us, s16, 0x4F6) < FLD(hero_us, s32, 0x1B8))) {
                    f32 need = 0.6f;
                    if ((FLD(hero_us, u32, 0x25C4) == 9) || (FLD(hero_us, u32, 0x25C4) == 7)) {
                        need = 1.0f;
                    }
                    if (FLD(hero_us, u32, 0x25C4) == 0xE) {
                        need = 1.5f;
                    }
                    if (need < FLD(hero_us, f32, 0x33C)) {
                        hero_change_state_marcadia_us(8, 1);
                    }
                }
            }
        }
        if ((FLD(hero_us, s32, 0x528) != 0) && (FLD(hero_us, u32, 0x25C4) != 0xB)) {
            hero_change_state_marcadia_us(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (FLD(hero_us, s32, 0x1B8) >= 0x29) {
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;
    case 0x16:
        if ((FLD(hero_us, f32, 0xC18) > 12.5f) && (FLD(hero_us, u8, 0x2877) == 0) && (FLD(hero_us, s16, 0x36E) != 0) && (FLD(hero_us, f32, 0x33C) > 1.0f)) {
            if (FLD(hero_us, s32, 0x25D0) == 0xB0) {
                if (FLD(hero_us, s32, 0x2850) <= 0) {
                    hero_change_state_marcadia_us(0x79, 1);
                } else {
                    hero_change_state_marcadia_us(0xB0, 0);
                    hero_anim_set(0x7A, 0, 11.0f);
                }
            } else {
                hero_change_state_marcadia_us(6, 1);
            }
            break;
        }
        if (FLD(hero_us, s32, 0x1B8) >= 0x1C) {
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                if (FLD(hero_us, s32, 0x25D0) == 0xB0) {
                    hero_change_state_marcadia_us(0x79, 1);
                } else {
                    hero_change_state_marcadia_us(0x39, 1);
                }
            } else if (FLD(hero_us, u8, 0x2877) != 0) {
                hero_change_state_marcadia_us(0x87, 1);
            } else if (FLD(hero_us, s32, 0x25D0) == 0xB0) {
                hero_change_state_marcadia_us(0xB0, 1);
            } else {
                hero_change_state_marcadia_us(0, 0);
            }
        }
        break;
    case 0x91:
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((FLD(hero_us, s32, 0x1B8) >= 0x33) && (FLD(hero_us, s16, 0x1E0) == 0)) {
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else if (hero_change_state_marcadia_us(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, 13.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 s = FLD(hero_us, s16, 0x28A8);
        if (s >= 0x2B) {
            hero_anim_set(0x12, 0, 10.0f);
            break;
        }
        if ((s == 0) && (FLD(hero_us, s32, 0xC08) & 2)) {
            if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != hero_idle_anim(0)) {
                hero_anim_set(hero_idle_anim(0), 0, 12.0f);
            } else if (func_0037E250(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 8.0f);
            }
        }
        if (FLD(hero_us, u8, 0x147C) != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (FLD(hero_us, s16, 0x36E) != 0) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, f32, 0x2838) > 0.2f) && (FLD(hero_us, f32, 0x1B0) > 0.0f)) {
            hero_change_state_marcadia_us(0x40, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x28A8) == 0) && (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0x12)) {
            hero_anim_set(hero_idle_anim(0), 0, 12.0f);
        }
        break;
    }
    case 0x4D:
    {
        u8 *rec;
        s32 frames;
        if (FLD(hero_us, u8, 0x147C) != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        rec = (u8 *)&hero_melee_attacks_marcadia_us[FLD(hero_us, s16, 0xBDC)];
        if (FLD(hero_us, s32, 0xC0C) == 0) {
            if ((f32)FLD(rec, s32, 0x18) < FLD(hero_us, f32, 0xC18)) {
                hero_change_state_marcadia_us(0x3F, 0);
            }
            if ((FLD(hero_us, s32, 0xC0C) == 0) && ((f32)FLD(rec, s32, 0x10) <= FLD(hero_us, f32, 0xC18))) {
                s32 n = (s32)FLD(hero_us, f32, 0xC18) - FLD(rec, s32, 0xC);
                if (n <= 0) {
                    n = 1;
                }
                if (n >= 0x10) {
                    n = 0xF;
                }
                if (pad_pressed_within(0x80, n, 0, 0) != 0) {
                    hero_change_state_marcadia_us(0x4D, 1);
                }
            }
        }
        frames = ((s32)FLD(hero_us, f32, 0xC18) - FLD(rec, s32, 0xC)) * 2;
        if (((f32)FLD(rec, s32, 0x14) < FLD(hero_us, f32, 0xC18)) && (FLD(hero_us, s32, 0xC0C) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), frames, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 lo = FLD(hero_us, s16, 0x47C);
        s32 now = FLD(hero_us, s32, 0x1B8);
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)(hero_us + 0x80), (f32 *)(hero_us + 0xF0), &sp40, FLD(hero_us, f32, 0x4F0));
            hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), (f32)sp40, FLD(hero_us, f32, 0x4E4), 0.25f);
            break;
        }
        if ((FLD(hero_us, u8, 0x46D) != 0) && (now >= FLD(hero_us, s32, 0x400)) && (now < FLD(hero_us, s32, 0x404))) {
            f32 left = (f32)(FLD(hero_us, s32, 0x410) - FLD(hero_us, s32, 0x400));
            if (left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), left, FLD(hero_us, f32, 0x4E4), -1.0f);
            }
            break;
        }
        {
            u8 c = FLD(hero_us, u8, 0x46C);
            if (c != 0) {
                FLD(hero_us, u8, 0x46C) = c + 1;
            } else if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, u8, 0x46E) != 0)) {
                s32 k = (s32)(FLD(hero_us, f32, 0x4A0)) + 3;
                FLD(hero_us, u8, 0x46C) = 1;
                if (FLD(hero_us, f32, 0xC18) < FLD(hero_us, f32, 0x49C)) {
                    hero_anim_set(FLD(hero, u8, 0x43), k, 6.0f);
                }
            }
        }
        if (FLD(hero_us, u8, 0x46C) != 0) {
            FLD(hero_us, f32, 0xC00) = 1.0f;
        } else if (FLD(hero_us, u8, 0x46E) != 0) {
            if ((s32)FLD(hero, u8, 0x41) < (s32)(FLD(hero_us, f32, 0x4A0))) {
                s32 k;
                FLD(hero_us, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero_us, f32, 0x4F0), -1.0f));
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x49C), (f32)FLD(hero_us, s16, 0x47E), FLD(hero_us, f32, 0x4E4), -1.0f);
                k = (s32)(FLD(hero_us, f32, 0x4A0)) + 1;
                if (FLD(hero_us, f32, 0xC00) > 1.8f) {
                    hero_anim_set(FLD(hero, u8, 0x43), k, (f32)(FLD(hero_us, s16, 0x47E) + 2));
                }
                if (FLD(hero_us, f32, 0xC00) < 0.2f) {
                    FLD(hero_us, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero_us, f32, 0xC00) > 2.7f) {
                    FLD(hero_us, f32, 0xC00) = 2.7f;
                }
            }
            {
                s32 a = (s32)(FLD(hero_us, f32, 0xC18));
                if (a == (s32)(FLD(hero_us, f32, 0x49C))) {
                    FLD(hero_us, s32, 0xC00) = 0;
                }
            }
        }
        if ((FLD(hero_us, u8, 0x46C) != 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (FLD(hero_us, u8, 0x147C) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 4, 0, 0) != 0) && (FLD(hero_us, s16, 0x36E) < 4)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (FLD(hero_us, u8, 0x46C) >= 2) {
            FLD(hero_us, s32, 0x280C) = 0;
            hero_stick_move(0, 1.0f);
            if ((FLD(hero_us, f32, 0x1B0) > hero_walk_speed_tunables_marcadia_us[0]) && (FLD(hero_us, f32, 0x2838) > 0.5f) && (FLD(hero_us, u8, 0x147C) == 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) < 1.57079637f)) {
                hero_change_state_marcadia_us(0x40, 1);
            } else if (FLD(hero_us, u8, 0x46C) >= 0xD) {
                hero_change_state_marcadia_us(0x3F, 1);
            }
        }
        if ((FLD(hero_us, f32, 0x33C) > 2.0f) && (FLD(hero_us, u8, 0x46E) != 0) && (FLD(hero_us, s32, 0x1B8) >= 0x29)) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if ((FLD(hero_us, u8, 0x46E) != 0) && (FLD(hero_us, f32, 0x33C) < 0.2f) && (pad_pressed_within(0x80, 5, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        if (FLD(hero_us, s32, 0x528) != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if (FLD(hero_us, u32, 0x25C4) == 0x48) {
            break;
        }
        if ((pad_pressed_within(func_0039E928(0x40, 0), 5, 0, 0) != 0) && (FLD(hero_us, f32, 0x33C) > 0.55f)) {
            hero_change_state_marcadia_us(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((FLD(hero_us, s32, 0x1B8) >= 0x1F) && !(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(0x40, 0))) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (FLD(hero_us, s32, 0x528) != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) != 0) && !((FLD(hero_us, f32, 0x88) - FLD(hero_us, f32, 0x338)) < 0.0f)) {
            break;
        }
        if (FLD(hero_us, s32, 0x1B8) < 10) {
            FLD(hero_us, s16, 0x1EE) = 0xC - FLD(hero_us, u16, 0x1B8);
        }
        if (FLD(hero_us, f32, 0x2838) > 0.3f) {
            hero_change_state_marcadia_us(0x40, 1);
            break;
        }
        if (FLD(hero_us, s16, 0x36E) == 0) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    case 0x4F:
        if (FLD(hero_us, f32, 0xC18) > 23.0f) {
            hero_change_state_marcadia_us(0x3F, 0);
            hero_anim_set(0x21, 7, 5.0f);
        }
        break;
    case 0x41:
        if (FLD(hero_us, s16, 0x36E) == 0) {
            if (FLD(hero_us, f32, 0x118) < -0.150000006f) {
                FLD(hero_us, f32, 0x118) = -0.150000006f;
            }
            if (FLD(hero_us, f32, 0xF8) < -0.150000006f) {
                FLD(hero_us, f32, 0xF8) = -0.150000006f;
            }
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x43, 1);
            } else if ((FLD(hero_us, f32, 0x2838) > 0.5f) && (FLD(hero_us, s16, 0x1E0) == 0)) {
                hero_change_state_marcadia_us(0x40, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 1);
            }
            break;
        }
        if (FLD(hero_us, s32, 0x2850) <= 0) {
            break;
        }
        if (FLD(hero_us, s32, 0x528) != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if ((pad_pressed_within(func_0039E928(0x40, 0), 5, 0, 0) != 0) && (FLD(hero_us, f32, 0x33C) > 0.6f)) {
            hero_change_state_marcadia_us(0x4B, 1);
        }
        break;
    case 0x44:
        if ((FLD(hero_us, f32, 0xF8) < 0.0f) && (FLD(hero_us, s32, 0x360) != 0)) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    case 0x4E:
        if (FLD(hero_us, s32, 0x1B8) >= 0x12D) {
            hero_death_done_us();
        }
        if (FLD(hero_us, u8, 0x147C) == 0) {
            if (FLD(hero_us, s16, 0x36E) != 0) {
                hero_change_state_marcadia_us(0x41, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 spd;
        if (FLD(hero_us, u8, 0x147C) != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        if ((FLD(hero_us, s32, 0xC0C) == 0) && (FLD(hero_us, f32, 0x170) < 0.0275000017f) && (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != 0x19)) {
            u8 *h = FLD(hero_us, u8 *, 0x25C0);
            u8 *t = FLD(h, u8 *, 0x24);
            s32 n = FLD(FLD(t, u8 *, 0xAC), u8, 0x10);
            hero_anim_set(0x19, (FLD(h, u8, 0x41) * n / FLD(FLD(t, u8 *, 0xB0), u8, 0x10) + 1) % n, 8.0f);
        } else if ((FLD(hero_us, s32, 0xC0C) == 0) && (FLD(hero_us, f32, 0x170) > 0.0330000035f) && (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != 0x1A)) {
            u8 *h = FLD(hero_us, u8 *, 0x25C0);
            u8 *t = FLD(h, u8 *, 0x24);
            s32 n = FLD(FLD(t, u8 *, 0xB0), u8, 0x10);
            hero_anim_set(0x1A, (FLD(h, u8, 0x41) * n / FLD(FLD(t, u8 *, 0xAC), u8, 0x10) + 7) % n, 8.0f);
        }
        spd = FLD(hero_us, f32, 0x170);
        if (FLD(hero_us, u8, 0x3EF) != 0) {
            spd = 0.0550000034f;
        }
        if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0x19) {
            FLD(hero_us, f32, 0xC00) = spd * 90.0f;
        } else if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) == 0x1A) {
            FLD(hero_us, f32, 0xC00) = spd * 20.0f;
        }
        if (FLD(hero_us, f32, 0xC00) < 0.569999993f) {
            FLD(hero_us, f32, 0xC00) = 0.569999993f;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) >= 5) && ((FLD(hero_us, f32, 0x33C) > 0.8f) || (FLD(hero_us, f32, 0x340) > 0.87266463f))) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, f32, 0x2838) < 0.17f)) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((FLD(hero_us, s32, 0x1B8) >= 0x20) && (FLD(hero_us, s16, 0x36E) != 0) && (FLD(hero_us, f32, 0x33C) > 1.0f)) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (FLD(hero_us, s32, 0x1B8) >= 0x1A) {
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x43, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move(0, 1.0f);
        *(s128 *)v10 = *(s128 *)(hero_us + 0x80);
        if (hero_detect_ledge_us((s8 *)v10, (s8 *)(hero_us + 0x90), NULL) == 0) {
            hero_change_state_marcadia_us(0x41, 1);
            FLD(hero_us, s16, 0x1D0) = 10;
            break;
        }
        if (((FLD(hero_us, f32, 0x2838) > 0.5f) && (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) > 2.3561945f)) || (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0))) {
            hero_change_state_marcadia_us(0x41, 1);
            FLD(hero_us, s16, 0x1D0) = 10;
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x48, 1);
            break;
        }
        if (FLD(hero_us, f32, 0x2838) > 0.5f) {
            if (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) < 0.785398185f) {
                *(s128 *)v20 = *(s128 *)(hero_us + 0x80);
                v20[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) * 0.3f;
                v20[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), 1.57079637f)) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)(hero_us + 0x90), NULL) != 0) {
                    hero_change_state_marcadia_us(0x49, 1);
                }
                break;
            }
        }
        if (FLD(hero_us, f32, 0x2838) > 0.5f) {
            if (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) < 0.785398185f) {
                *(s128 *)v20 = *(s128 *)(hero_us + 0x80);
                v20[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) * 0.3f;
                v20[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), -1.57079637f)) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)(hero_us + 0x90), NULL) != 0) {
                    hero_change_state_marcadia_us(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        *(s128 *)v10 = FLD(hero_us + 0x80, s128, 0);
        side = 1.57079637f;
        if (FLD(hero_us, u32, 0x25C4) == 0x4A) {
            side = -1.57079637f;
        }
        v10[0] += func_00388960(func_00389380(FLD(hero_us, f32, 0x98), side)) * 0.3f;
        v10[1] += func_00388978(func_00389380(FLD(hero_us, f32, 0x98), side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, f32, 0x2838) < 0.5f) || (func_00389468(FLD(hero_us, f32, 0x1A0), func_00389380(FLD(hero_us, f32, 0x98), side)) > 0.785398185f) || (hero_detect_ledge_us((s8 *)v10, (s8 *)(hero_us + 0x90), NULL) == 0)) {
            if (FLD(hero_us, s32, 0xC08) & 2) {
                hero_change_state_marcadia_us(0x47, 1);
                break;
            }
        }
        if ((FLD(hero_us, f32, 0x2838) > 0.5f) && (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) > 2.3561945f)) {
            hero_change_state_marcadia_us(0x41, 1);
            FLD(hero_us, s16, 0x1D0) = 0x28;
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x48, 1);
        }
        break;
    }
    case 0x51:
        if (FLD(hero_us, s32, 0xC08) & 2) {
            if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != 1) {
                hero_anim_set(1, 0, 12.0f);
            } else if (func_0037E250(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 8.0f);
            }
        }
        if ((FLD(hero_pad_us, s32, 0x1A0) & hero_pad_button_for(func_0039E928(4, 0))) && ((FLD(hero_us, u8, 0x25E4) != 0) || (camera_setting_us[0] != 2) || (FLD(hero_us, s32, 0x1228) == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (FLD(hero_us, s16, 0x36E) != 0) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (FLD(hero_us, s16, 0x1E0) != 0) {
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (FLD(hero_pad_us, s32, 0x1A4) & 0x20) {
            hero_change_state_marcadia_us(0x59, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            if (FLD(hero_us, s16, 0x288C) == 0) {
                FLD(hero_us, s16, 0x2888) = 1;
                FLD(hero_us, s16, 0x288C) = 0x12;
                FLD(hero_us, s16, 0x288A) = 1;
            }
            hero_item_switch_us(0);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((FLD(hero_us, f32, 0x2838) > 0.22f) && (FLD(hero_us, f32, 0x1B0) > 0.0f)) {
            hero_change_state_marcadia_us(0x52, 1);
        }
        break;
    case 0x57:
        if (FLD(hero_us, s32, 0x1B8) >= 0x12D) {
            hero_death_done_us();
        }
        if (FLD(hero_us, u8, 0x147C) == 0) {
            if (FLD(hero_us, s16, 0x36E) != 0) {
                hero_change_state_marcadia_us(0x53, 1);
            } else {
                hero_change_state_marcadia_us(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((FLD(hero_us, s32, 0x1B8) >= 0x2E) && !(FLD(hero_pad_us, s32, 0x1A0) & 0x20)) {
            hero_change_state_marcadia_us(0x51, 0);
            hero_anim_set(1, 0, 20.0f);
            break;
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
        }
        break;
    case 0x58:
        FLD(hero_us, s8, 0x25ED) = 1;
        break;
    case 0x54:
    {
        s16 lo = FLD(hero_us, s16, 0x47C);
        s32 now = FLD(hero_us, s32, 0x1B8);
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)(hero_us + 0x80), (f32 *)(hero_us + 0xF0), &sp44, FLD(hero_us, f32, 0x4F0));
            hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), (f32)sp44, FLD(hero_us, f32, 0x4E4), 0.25f);
            break;
        }
        if ((FLD(hero_us, u8, 0x46D) != 0) && (now >= FLD(hero_us, s32, 0x400)) && (now < FLD(hero_us, s32, 0x404))) {
            f32 left = (f32)(FLD(hero_us, s32, 0x410) - FLD(hero_us, s32, 0x400));
            if (left > 0.0f) {
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x498), left, FLD(hero_us, f32, 0x4E4), -1.0f);
            }
            break;
        }
        {
            u8 c = FLD(hero_us, u8, 0x46C);
            if (c != 0) {
                FLD(hero_us, u8, 0x46C) = c + 1;
            } else if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, u8, 0x46E) != 0)) {
                s32 k = (s32)(FLD(hero_us, f32, 0x4A0)) + 3;
                FLD(hero_us, u8, 0x46C) = 1;
                if (FLD(hero_us, f32, 0xC18) < FLD(hero_us, f32, 0x49C)) {
                    hero_anim_set(FLD(hero, u8, 0x43), k, 6.0f);
                }
            }
        }
        if (FLD(hero_us, u8, 0x46C) != 0) {
            FLD(hero_us, f32, 0xC00) = 1.0f;
        } else if (FLD(hero_us, u8, 0x46E) != 0) {
            if ((s32)FLD(hero, u8, 0x41) < (s32)(FLD(hero_us, f32, 0x4A0))) {
                s32 k;
                FLD(hero_us, s16, 0x47E) = (s32)(hero_ticks_to_land(60.0f, FLD(hero_us, f32, 0x4F0), -1.0f));
                hero_anim_rate_to_frame(FLD(hero_us, f32, 0x49C), (f32)FLD(hero_us, s16, 0x47E), FLD(hero_us, f32, 0x4E4), -1.0f);
                k = (s32)(FLD(hero_us, f32, 0x4A0)) + 1;
                if (FLD(hero_us, f32, 0xC00) > 1.8f) {
                    hero_anim_set(FLD(hero, u8, 0x43), k, (f32)(FLD(hero_us, s16, 0x47E) + 2));
                }
                if (FLD(hero_us, f32, 0xC00) < 0.2f) {
                    FLD(hero_us, f32, 0xC00) = 0.2f;
                }
                if (FLD(hero_us, f32, 0xC00) > 2.7f) {
                    FLD(hero_us, f32, 0xC00) = 2.7f;
                }
            }
            {
                s32 a = (s32)(FLD(hero_us, f32, 0xC18));
                if (a == (s32)(FLD(hero_us, f32, 0x49C))) {
                    FLD(hero_us, s32, 0xC00) = 0;
                }
            }
        }
        if ((FLD(hero_us, u8, 0x46C) != 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (FLD(hero_us, u8, 0x147C) == 0) && (pad_pressed_within(func_0039E928(0x40, 0), 4, 0, 0) != 0) && (FLD(hero_us, s16, 0x36E) < 4)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (FLD(hero_us, u8, 0x46C) >= 2) {
            FLD(hero_us, s32, 0x280C) = 0;
            hero_stick_move(0, 1.0f);
            if ((FLD(hero_us, f32, 0x1B0) > hero_walk_speed_tunables_marcadia_us[0]) && (FLD(hero_us, f32, 0x2838) > 0.5f) && (FLD(hero_us, u8, 0x147C) == 0) && (FLD(hero_us, s16, 0x1E0) == 0) && (func_00389468(FLD(hero_us, f32, 0x1A0), FLD(hero_us, f32, 0x98)) < 1.57079637f)) {
                hero_change_state_marcadia_us(0x52, 1);
            } else if (FLD(hero_us, u8, 0x46C) >= 0xD) {
                hero_change_state_marcadia_us(0x51, 1);
            }
        }
        if ((FLD(hero_us, f32, 0x33C) > 2.0f) && (FLD(hero_us, u8, 0x46E) != 0) && (FLD(hero_us, s32, 0x1B8) >= 0x29)) {
            hero_change_state_marcadia_us(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (FLD(hero_us, s16, 0x36E) == 0) {
            if (FLD(hero_us, f32, 0x118) < -0.150000006f) {
                FLD(hero_us, f32, 0x118) = -0.150000006f;
            }
            if (FLD(hero_us, f32, 0xF8) < -0.150000006f) {
                FLD(hero_us, f32, 0xF8) = -0.150000006f;
            }
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x56, 1);
                break;
            }
            if ((FLD(hero_us, f32, 0x2838) > 0.5f) && (FLD(hero_us, s32, 0x1B8) < 0x28) && (FLD(hero_us, s16, 0x1E0) == 0)) {
                hero_change_state_marcadia_us(0x52, 1);
                break;
            }
            hero_change_state_marcadia_us(0x51, 0);
            hero_anim_set(0x16, 0, -1.0f);
            FLD(hero_us, f32, 0xC00) = 0.35f;
            FLD(hero_us, s16, 0x1E0) = 0x14;
        }
        break;
    case 0x52:
        FLD(hero_us, f32, 0xC00) = FLD(hero_us, f32, 0x170) * hero_disguise_anim_rate_scale_marcadia_us;
        if (FLD(hero_us, f32, 0xC00) < 1.0f) {
            FLD(hero_us, f32, 0xC00) = 1.0f;
        }
        if ((FLD(hero_us, s16, 0x36E) >= 5) && ((FLD(hero_us, f32, 0x33C) > 0.8f) || (FLD(hero_us, f32, 0x340) > 0.87266463f))) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (FLD(hero_us, s16, 0x1E0) != 0) {
            hero_change_state_marcadia_us(0x51, 1);
        }
        if (pad_pressed_within(func_0039E928(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            if (FLD(hero_us, s16, 0x288C) == 0) {
                FLD(hero_us, s16, 0x2888) = 1;
                FLD(hero_us, s16, 0x288C) = 0x12;
                FLD(hero_us, s16, 0x288A) = 1;
            }
            hero_item_switch_us(0);
            break;
        }
        if (FLD(hero_pad_us, s32, 0x1A4) & 0x20) {
            hero_change_state_marcadia_us(0x59, 1);
            break;
        }
        if ((FLD(hero_us, s16, 0x36E) == 0) && (FLD(hero_us, f32, 0x2838) < 0.17f)) {
            hero_change_state_marcadia_us(0x51, 1);
        }
        break;
    case 0x55:
        if ((FLD(hero_us, s32, 0x1B8) >= 0x20) && (FLD(hero_us, s16, 0x36E) != 0) && (FLD(hero_us, f32, 0x33C) > 1.0f)) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (FLD(hero_us, s32, 0xC08) & 2) {
            hero_change_state_marcadia_us(0x51, 1);
            break;
        }
        if (FLD(hero_us, s32, 0x1B8) >= 0x2E) {
            if (FLD(hero_us, s32, 0x2850) <= 0) {
                hero_change_state_marcadia_us(0x56, 1);
            } else {
                hero_change_state_marcadia_us(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((FLD(hero_us, u8, 0x25E4) == 0) && ((FLD(hero_us, u8, 0x25EB) == 0) || (FLD(hero_us, u8, 0x25E5) != 0))) {
            if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
                hero_anim_set(0xD, 0, 8.0f);
            } else {
                hero_anim_set(hero_idle_anim(1), 0, 8.0f);
            }
        }
        if (!(FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(4, 0))) {
            if (FLD(hero_us, u32, 0x25C4) == 0x1D) {
                s32 anim;
                hero_change_state_marcadia_us(0, 0);
                anim = hero_idle_anim(1);
                if (FLD(FLD(hero_us, u8 *, 0x25C0), u8, 0x43) != anim) {
                    hero_anim_set(anim, 0, 8.0f);
                }
            }
            D_L04_001D60F8 = 0;
        }
        break;

    case 0x22:
        if (FLD(hero_us, f32, 0xC18) > 19.0f) {
            if (pad_pressed_within(func_0039E928(0x40, 0), 11, 0, 0) != 0) {
                if (FLD(hero_pad_us, s32, 0x1A0) & func_0039E928(8, 0)) {
                    hero_crouch_jump_us();
                    break;
                }
                hero_change_state_marcadia_us(7, 1);
                break;
            }
        }
        if (FLD(hero_us, f32, 0xC18) >= 21.0f) {
            hero_change_state_marcadia_us(0, 0);
        }
        break;

    default:
        break;
    }
end:
    if (mode != FLD(hero_us, s32, 0x25CC)) {
        hero_sounds_stop();
    }
    sel = FLD(hero_us, s32, 0x25D0);
    if (((sel == 0x3C) && (FLD(hero_us, s32, 0x25C4) != 0x3D)) || ((sel == 0x3D) && (FLD(hero_us, s32, 0x1A04) != 0))) {
        hero_show_back_mobys();
    }
    if (sub != FLD(hero_us, s32, 0x25C8)) {
        FLD(hero_us, s32, 0x1C0) = 0;
    }
    if (anim != FLD(hero, u8, 0x43)) {
        FLD(hero_us, s32, 0x1C4) = 0;
    }
}
/* localdecomp:end func_L04_0050F5C8 */
