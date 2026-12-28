#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L04_0050F5C8 */
/*
 * The file needs @ps2as and its div.s padding row (config/levels/divs_nops.txt). The tuning floats
 * at 0x1DBxxx are read as a small-data array (docs/GLOBALS.md); abs.s is fabs_asm() at every site
 * (vu0.h).
 */
typedef vu0_q s128;
#define NULL ((void *)0)
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us;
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
extern struct HeroJointSpring hero_joint_springs_marcadia_us[];
extern struct HeroMeleeAttacks hero_melee_attacks_marcadia_us[];
extern char weapon_table_marcadia_us[];
extern struct CameraTransform camera_transform_marcadia_us[];
s32 func_002761F8(void *, void *, s32, void *, s32);
s32 func_00277258(void *, s32, void *, f32);
s32 timer_tick_us(void *);
s32 timer_tick_short_us(s16 *);
void func_00282CC0(void *, void *, void *);
void vec_scale_us(void *, void *, f32);
f32 vec_length_us(void *);
f32 func_00282E20(void *);
f32 vec_length_xy_us(void *);
f32 vec_distance_us(void *, void *);
f32 vec_distance_xy_us(void *, void *);
void mp_draw_text_box_us(void *, void *, f32);
f32 fast_cos_us(f32);
f32 fast_sin_us(f32);
f32 angle_add_us(f32 a0, f32 a1);
f32 angle_between_us(f32 a0, f32 a1);
void front_hud_widget_set_us(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init_us(u8 *object);
void quick_select_ring_update_us(s8 *);
s32 quick_select_ring_draw_us(s8 *);
void func_003906E8(void *a0);
void func_00390730(u8 *object);
void clank_ring_draw_us();
void moby_point_position_us(s8 *a0, s32 a1, s8 *a2);
void moby_anim_blend_us(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int_us(s32 a0, s32 a1);
f32 rand_range_us(f32 a0, f32 a1);
f32 approach_float_us(f32 *value, f32 target, f32 step);
void vec_clamp_length_us(f32 *, f32);
s32 pad_button_for_us(s32 a0, s32 a1);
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
void hero_stand_transitions_us(void);
s32 hero_crouch_jump_us(void);
s32 hero_ground_ahead_us(void);
s32 hero_skid_exit_us(void);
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
void hud_bolts_show_us(s32 argument);
void hud_health_show_us(s32 argument);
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
s32 hero_hit_check_us(s32);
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
    s32 ticks;
    s32 sp3C;
    s32 sp40;
    s32 sp44;
    struct Moby *hero;
    s32 mode;
    s32 sub;
    s32 anim;
    s32 sel;

    hero = hero_us.body_moby;
    mode = hero_us.state_type;
    sub = hero_us.substate;
    anim = hero->cur_seq;
    if (hero_us.giant_clank != 0) {
        hero_hit_check_us(0);
    } else if (hero_hit_check_us(1) != 0) {
        goto end;
    }
    hero_lock_on_us();
    if ((hero_us.health <= 0) && ((hero_us.state == 0) || (hero_us.state == 2))) {
        hero_change_state_marcadia_us(0x39, 1);
        goto end;
    }
    if (hero_attack_start_us() != 0) {
        goto end;
    }
    if ((hero_enter_water_us() != 0) || (hero_leave_water() != 0) || (hero_glove_throw_check_us() != 0)) {
        goto end;
    }
    if (((hero_pad_us->pressed & 0x10) || (hero_pad_us->menu_pressed & 0x10)) && (hero_us.item_slots[0].unk_3C != 2)
        && (message_slots_marcadia_us[0] == 0) && (quick_select_pause_us[0] == 0) && (game_mode_frames_marcadia_us >= 8) && (hero_us.state != 0x58)) {
        if (((hero_us.no_firing == 0) || (hero_us.body_kind == 1) || (hero_us.item_unlock_timer != 0))
            && ((hero_us.item_select_blocked == 0) || (hero_us.body_kind == 1) || (*(s16 *)&hero_us.item_unlock_timer != 0))
            ) {
            switch (hero_us.body_kind) {
            case 0:
            case 3:
                if (hero_us.quick_switch_tapped != 0) {
                    hero_us.quick_select_delay = 0x1B;
                } else {
                    hero_us.quick_select_delay = 0xF;
                }
                front_hud_widget_set_us(0x23, 0, quick_select_ring_init_us, quick_select_ring_update_us, quick_select_ring_draw_us, 0, 0);
                hud_health_show_us(0x168);
                hud_bolts_show_us(0xB4);
                break;
            case 1:
                front_hud_widget_set_us(0x23, 0, func_003906E8, func_00390730, clank_ring_draw_us, 0, 0);
                break;
            }
        }
    }
    hero_quick_switch_button_us();
    hero_quick_switch_us();
    if ((hero_us.pos.z < level_death_height_marcadia_us) && (hero_us.ground_clearance > 2.0f) && (hero_us.body_kind != 2)
        && (hero_us.state != 0x79)) {
        hero_change_state_marcadia_us(0x79, 1);
        goto end;
    }
    switch (hero_us.state) {
    case 0x0:
    {
        s32 cur;
        struct Moby *obj;
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            goto end;
        }
        hero_clear_queued_sequence();
        if (hero_us.unk_2877 != 0) {
            hero_change_state_marcadia_us(0x87, 1);
            goto end;
        }
        {
        s32 one = 1;
        hero_us.lockon_strafe_back = 0;
        if (hero_us.item_slots[3].state == 2) {
            obj = hero_us.item_slots[3].moby;
            if ((obj != NULL) && (obj->anim_flags & 2) && (obj->cur_seq != one)) {
                moby_anim_blend_us((u8 *)obj, one, 0, 7);
            }
            obj = hero_us.item_slots[3].moby2;
            if ((obj != NULL) && (obj->anim_flags & 2) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 7);
            }
        }
        }
        if ((hero_joint_springs_marcadia_us[3].angles.z > DEG_TO_RAD(35.0f)) || (hero_joint_springs_marcadia_us[3].angles.y > DEG_TO_RAD(25.0f))) {
            obj = hero_us.item_slots[3].moby;
            if ((obj != NULL) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 0xC);
            }
            obj = hero_us.item_slots[3].moby2;
            if ((obj != NULL) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 0xC);
            }
        }
        cur = hero_sequence_passthrough(hero->cur_seq);
        if ((cur == hero_idle_anim(0)) && (hero_us.item_slots[0].item != 0x12)) {
            if (hero_fidget_pick_us(&sp30) != 0) {
                struct HeroTransitionsAquatosRec *rec;
                hero_us.fidget_cooldown = 0x78;
                hero_us.unk_27F8 = sp30;
                rec = (struct HeroTransitionsAquatosRec *)(hero_fidget_table_marcadia_us + sp30 * 0x70);
                rec->unk_60 = rec->unk_5C * 60.0f;
                if (rec->unk_44 != 0) {
                    hero_change_state_marcadia_us(0x3C, 1);
                } else {
                    hero_anim_set(rec->sequence, 0, 12.0f);
                }
            }
        } else if (hero_us.anim_flags & 2) {
            s32 keep = 0;
            if ((hero_us.firing != 0) && (hero_us.firing_held != 0) && ((hero_us.body_moby->cur_seq == hero_us.rest_sequence) || (hero_us.fire_layers != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                hero_us.firing = 0;
                if (hero_idle_anim(0) == 0x4A) {
                    hero_anim_set(hero_idle_anim(0), 0, 18.0f);
                } else {
                    hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                }
            }
        }
        if (hero_us.state_timer >= 11) {
            struct Hero *o2 = (struct Hero *)hero_us.item_slots[3].moby2;
            if ((o2 != NULL) && (o2->unk_10[51] == 1) && (timer_tick_us(&hero_us.clank_fidget_delay) != 0) && (hero_joint_springs_marcadia_us[3].angles.z < DEG_TO_RAD(32.0f)) && (hero_joint_springs_marcadia_us[3].angles.y < DEG_TO_RAD(20.0f)) && (hero_us.item_slots[3].state == 2)) {
                hero_us.clank_fidget_delay = rand_int_us(0x6E, 0x10E);
                clank_fidget_us();
            }
        }
        if ((hero_us.firing != 0) && (hero_us.anim_changing == 0) && (hero_us.firing_held != 0) && (hero_us.gun_points_up == 0)
            && ((camera_setting_us[0] != 1) || (fabs_asm(hero_us.look_cam_pitch) < DEG_TO_RAD(10.0f)))) {
            s32 idx = hero_item_in_slot(0);
            if (idx != hero_us.unk_2834) {
                hero_fire_stop();
            } else {
                s32 a = ((struct WeaponRow *)weapon_table_marcadia_us)[item_weapon_rows_us[idx]].fire_anim;
                if (hero_us.body_moby->cur_seq != a) {
                    if (hero_us.fire_layers != 0) {
                        hero_us.fire_layers_fade = 1;
                    }
                    hero_us.rest_sequence = a;
                    hero_anim_set(a, 0, -4.0f);
                }
            }
        }
        hero_stick_move(0, 1.0f);
        if ((hero_us.on_no_jump_ground != 0) && (hero_us.frames_off_any == 0)) {
            hero_change_state_marcadia_us(0x7B, 1);
            goto end;
        }
        if ((hero_us.air_frames >= 5) && (hero_us.ground_clearance > 0.4f)) {
            if ((hero_us.prev_state != 8) || (hero_us.state_timer >= 0xF)) {
                hero_change_state_marcadia_us(6, 1);
                goto end;
            }
            break;
        }
        if (hero_us.land_lockout != 0) {
            break;
        }
        {
            s32 ok = 1;
            if ((hero_us.prev_state == 1) || (hero_us.prev_state == 0x1D)) {
                if (hero_us.state_timer <= 4) {
                    ok = 0;
                }
            }
            if (ok && (hero_us.gravity_boots_on != 1)) {
                if (hero_walk_jump((hero_us.walk_jump_window != 0) ? 1 : 7, 0) != 0) {
                    break;
                }
            }
        }
        if ((hero_us.gravity_boots_on == 1) && (gravity_cylinder_mode_marcadia_us == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x73, 1);
            goto end;
        }
        if ((hero_pad_us->held & pad_button_for_us(8, 0)) && (hero_us.ground_frames != 0)) {
            if ((hero_us.body_moby->cur_seq != 0x1A) || !(hero_us.anim_frame < 108.0f)) {
                hero_change_state_marcadia_us(4, 1);
                goto end;
            }
        }
        {
            s32 go = 1;
            s32 turned;
            if (((hero_us.prev_state == 1) || (hero_us.prev_state == 0x1D)) && (hero_us.state_timer < 0x18) && (hero_us.gravity_boots_on != 1)) {
                hero_stick_move(0, 1.0f);
                if ((angle_between_us(hero_us.move_angle, camera_transform_marcadia_us->yaw) > DEG_TO_RAD(70.0f)) && (vec_distance_us(&hero_us.pos, camera_transform_marcadia_us) < 2.5f)) {
                    go = 0;
                }
            }
            turned = hero_strafe_off_camera(DEG_TO_RAD(10.0f));
            if (go == 0) {
                break;
            }
            if ((turned != 0) || (hero_us.stick_mag > 0.22f)) {
                s32 side = hero_us.ground_sound_class;
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_marcadia_us(2, 1);
                goto end;
            }
        }
        break;
    }
    case 0x3C:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((hero_us.air_frames != 0) || (hero_pad_us->held & pad_button_for_us(0x40, 0)) || (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_marcadia_us(0x3D, 1);
            break;
        }
        hero_stick_move_tilt_scaled_us();
        if (hero_us.speed_target > 0.0f) {
            hero_change_state_marcadia_us(0x3D, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_show_back_mobys();
            hero_change_state_marcadia_us(0, 1);
        }
        break;

    case 0x3D:
        if (hero_us.state_timer < 9) {
            break;
        }
        hero_show_back_mobys();
        if (hero_us.air_frames != 0) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (hero_walk_jump(7, 0) != 0) {
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        hero_stick_move_tilt_scaled_us();
        if (hero_us.speed_target > 0.0f) {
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
        if ((hero_us.anim_flags & 2) || (hero_us.anim_done != 0)) {
            if (hero_us.death_timer != 0) {
                hero_us.anim_done = 1;
                *(s32 *)&hero_us.anim_rate = 0;
                timer_tick_short_us(&hero_us.death_timer);
                return;
            }
            if ((hero_us.state == 0xA0) && (hero_us.state_timer < 0x51)) {
                return;
            }
            hero_death_done_us();
            return;
        }
        if (timer_tick_us(hero_us.unk_23C) == 2) {
            hero_death_done_us();
        }
        break;
    case 0x32:
    case 0x34:
    {
        u32 st = hero_us.state;
        if (st == 0x32) {
            f32 h;
            hero_us.anim_rate = hero_us.speed * 15.0f;
            if (hero_us.anim_rate < 0.25f) {
                hero_us.anim_rate = 0.25f;
            }
            if (hero_us.anim_rate > 0.75f) {
                hero_us.anim_rate = 0.75f;
            }
            if ((hero_us.state == st) && !(hero_pad_us->held & 0xC0) && ((h = hero_us.anim_frame) > 9.0f) && (h < 19.0f) && (hero_us.substate != 1) && (hero_us.stick_mag < 0.1f) && (hero_us.speed < 0.0333333351f)) {
                hero_change_state_marcadia_us(0x33, 1);
                break;
            }
        }
        if ((hero_us.pack_moves_locked == 0) && (hero_pad_us->held & 0xA)) {
            if ((hero_us.state == 0x32) && (hero_us.state_timer >= 0x15)) {
                hero_change_state_marcadia_us(0x34, 1);
                break;
            }
        } else if (hero_us.state == 0x34) {
            if (hero_us.stick_mag > 0.5f) {
                hero_change_state_marcadia_us(0x32, 1);
                break;
            }
        }
        if (hero_us.state == 0x34) {
            s32 pad = hero_pad_us->held;
            if (!(pad & 0xC0) && (hero_us.substate != 1) && (hero_us.stick_mag < 0.7f) && !(pad & 0xA)) {
                hero_change_state_marcadia_us(0x33, 1);
            }
        }
        break;
    }

    case 0x33:
    {
        s32 pad;
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq != 0x37)) {
            hero_anim_set(0x37, 0, 11.0f);
        }
        if ((hero_us.stick_mag > 0.2f) || ((pad = hero_pad_us->held) & 0xC0) || ((hero_us.pack_moves_locked == 0) && (pad & 0xA))) {
            if (hero_us.pack_moves_locked != 0) {
                hero_change_state_marcadia_us(0x32, 1);
            } else if (hero_pad_us->held & 0xA) {
                hero_change_state_marcadia_us(0x34, 1);
            } else {
                hero_change_state_marcadia_us(0x32, 1);
            }
        }
        break;
    }

    case 0x36:
        if ((hero_us.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) && (hero_us.state_timer >= 11)) {
            hero_change_state_marcadia_us(0x12, 1);
            break;
        }
        hero_us.item_select_blocked = 1;
        if ((hero_us.no_dive_timer == 0) && (hero_us.body_moby->pclass->sequences[54] != 0)) {
            if ((pad_pressed_within(0x80, 7, 0, 0) != 0) || ((hero_us.pack_moves_locked == 0) && (pad_pressed_within(0xA, 7, 0, 0) != 0))) {
                if (hero_us.pack_moves_locked != 0) {
                    hero_change_state_marcadia_us(0x32, 1);
                } else if (hero_pad_us->held & 0xA) {
                    hero_change_state_marcadia_us(0x34, 1);
                } else {
                    hero_change_state_marcadia_us(0x32, 1);
                }
                break;
            }
        }
        if ((hero_us.wading != 0) && (hero_us.water_depth < 0.4f) && (hero_change_state_marcadia_us(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 18.0f);
        }
        if ((hero_us.stick_mag > 0.2f) && (hero_us.state_timer >= 11)) {
            hero_change_state_marcadia_us(0x35, 1);
        }
        break;

    case 0x35:
        if ((hero_us.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x12, 1);
            break;
        }
        if ((hero_us.no_dive_timer == 0) && (hero_us.body_moby->pclass->sequences[54] != 0) && (pad_pressed_within(0x80, 7, 0, 0) != 0)) {
            if (hero_us.pack_moves_locked != 0) {
                hero_change_state_marcadia_us(0x32, 1);
            } else if (hero_pad_us->held & 0xA) {
                hero_change_state_marcadia_us(0x34, 1);
            } else {
                hero_change_state_marcadia_us(0x32, 1);
            }
            break;
        }
        if ((hero_us.stick_mag < 0.1f) && (hero_us.speed == 0.0f) && (hero_us.surface_still_timer == 0)) {
            hero_change_state_marcadia_us(0x36, 1);
        }
        break;

    case 0x78:
        if (hero_us.health <= 0) {
            hero_change_state_marcadia_us(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 18.0f);
        } else if (hero_us.anim_flags & 2) {
            hero_change_state_marcadia_us(0x33, 1);
        } else if (hero_us.state_timer >= 0x33) {
            hero_change_state_marcadia_us(0x33, 0);
        }
        break;
    case 0x77:
        if (hero_us.health <= 0) {
            hero_change_state_marcadia_us(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 18.0f);
        } else if (hero_us.state_timer >= 0x33) {
            hero_change_state_marcadia_us(0x36, 0);
        }
        break;
    case 0x1:
    {
        struct Hero *p;
        s32 ok;
        s32 late;
        s32 anim;
        if ((hero_us.body_kind == 0) && ((hero_us.firing_held == 0) || (hero_us.look_cam_ready != 0))) {
            if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                hero_anim_set(0xD, 0, 8.0f);
            } else {
                s32 a = hero_idle_anim(1);
                if (hero_us.body_moby->cur_seq != a) {
                    hero_anim_set(a, 0, 8.0f);
                }
            }
        }
        p = (struct Hero *)hero_us.item_slots[0].moby;
        ok = 1;
        if ((p != NULL) && (moby_is_wrench((u8 *)p) != 0)) {
            if ((p->unk_10[16] != 0) && (hero_camera_allowed() == 0)) {
                ok = 0;
            }
        }
        late = 0;
        if (hero_us.look_cam_ready == 0) {
            late = hero_us.state_timer >= 0x1F;
        }
        if ((!(hero_pad_us->held & pad_button_for_us(4, 0)) && ok) || late) {
            if (hero_us.body_kind != 0) {
                hero_change_to_idle(0);
            } else if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                hero_change_state_marcadia_us(4, 1);
            } else {
                hero_change_state_marcadia_us(0, 0);
                anim = hero_idle_anim(1);
                if (hero_us.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 8.0f);
                }
            }
        }
        break;
    }

    case 0x2F:
        if (!(hero_pad_us->held & hero_us.item_slots[0].fire_button) && (hero_us.idle_anim_delay == 0)) {
            if (hero_us.body_moby->cur_seq == 0x31) {
                hero_change_state_marcadia_us(0, 0);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;

    case 0x14:
    {
        struct HeroTransitionsAquatosRec *rec;
        s32 frames;
        if (hero_us.state == 0x14) {
            s32 n = (s32)(hero_ticks_to_land(60.0f, 0.0361111127f, -1.0f));
            f32 c00 = hero_us.unk_BE0;
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                hero_us.anim_rate = 0.33f;
            } else if ((c00 != 0.0f) && (hero_us.air_frames != 0) && (n != 0) && (((f32)top - hero_us.anim_frame) > 1.0f)) {
                hero_anim_rate_to_frame((f32)top, (f32)n, 0.5f, -1.0f);
                if ((hero_us.ground_clearance < 0.7f) && (hero_us.anim_rate < 0.75f)) {
                    hero_us.anim_rate = 0.75f;
                }
            } else if ((hero_us.air_frames == 0) && (hero_us.anim_frame < (f32)top)) {
                hero_us.anim_rate = 2.0f;
            } else {
                hero_us.anim_rate = 1.0f;
            }
        }
        rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia_us[hero_us.attack_record];
        frames = ((s32)(hero_us.anim_frame) - rec->unk_0C) * 2;
        if ((f32)(rec)->unk_14 < hero_us.anim_frame) {
            if (hero_us.anim_changing != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0) {
                if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
                    hero_change_state_marcadia_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if ((hero_us.anim_changing == 0) && ((f32)(rec)->unk_18 < hero_us.anim_frame)) {
            hero_change_state_marcadia_us(0, 0);
        }
        break;
    }

    case 0x13:
    case 0x15:
    {
        struct HeroTransitionsAquatosRec *rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia_us[hero_us.attack_record];
        s32 frames = ((s32)(hero_us.anim_frame) - rec->unk_0C) * 2;
        u32 st = hero_us.state;
        s32 lim;
        f32 h;
        if (st == 0x15) {
            frames = 8;
        }
        if ((f32)(rec)->unk_14 < hero_us.anim_frame) {
            if (hero_us.anim_changing != 0) {
                goto tail13;
            }
            if ((st != 0x15) || (hero_us.gravity_boots_on != 1)) {
                if (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0) {
                    if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
                        hero_change_state_marcadia_us(7, 1);
                        break;
                    }
                    if (hero_crouch_jump_us() != 0) {
                        break;
                    }
                }
            }
        }
        if (hero_us.anim_changing != 0) {
            goto tail13;
        }
        if (hero_us.anim_frame > 34.0f) {
            if (hero_us.stick_mag > 0.9f) {
                hero_change_state_marcadia_us(2, 0);
                if (hero_us.state == 2) {
                    hero_anim_set(3, hero_walk_start_keyframes_marcadia_us[hero_us.substate], 13.0f);
                }
                break;
            }
        }
        if (hero_us.anim_changing != 0) {
            goto tail13;
        }
        lim = rec->unk_18;
        h = hero_us.anim_frame;
        if ((f32)lim < h) {
            if (hero_us.stick_mag > 0.8f) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            if (((f32)(lim + 5) < h) || (hero_us.anim_flags & 2)) {
                hero_change_state_marcadia_us(0, 0);
            }
            break;
        }
    tail13:
        if (hero_us.state == 0x15) {
            if ((hero_us.item_slots[0].item != 9) && (hero_us.item_slots[0].item != 0x7F)) {
                hero_change_state_marcadia_us(0, 1);
                break;
            }
            if ((hero_us.state == 0x15) && (hero_us.state_timer >= 0x65) && (hero_us.queued_anim_frame < 0x1A)) {
                hero_anim_jump_next_step_us(2);
                hero_us.queued_anim_frame = 0x1A;
            }
        }
        break;
    }

    case 0x88:
        if (hero_us.anim_frame > 37.0f) {
            if (hero_us.anim_changing != 0) {
                goto tail88;
            }
            if (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0) {
                if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
                    hero_change_state_marcadia_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if (hero_us.anim_changing != 0) {
            goto tail88;
        }
        if (hero_us.anim_frame > 37.0f) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, 15.0f);
            break;
        }
    tail88:
        if ((hero_us.state == 0x15) && (hero_us.state_timer >= 0x65) && (hero_us.queued_anim_frame < 0x1A)) {
            hero_anim_jump_next_step_us(2);
            hero_us.queued_anim_frame = 0x1A;
        }
        break;
    case 0x7C:
        if (hero_us.anim_flags & 2) {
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
        if ((hero_us.run_start_blending != 0) && ((hero->anim_time > 0.9f) || (hero->prev_seq != 0xFF))) {
            hero_us.run_start_blending = 0;
        }
        if ((hero_us.on_no_jump_ground != 0) && (hero_us.frames_off_any == 0)) {
            hero_change_state_marcadia_us(0x7B, 1);
            break;
        }
        if ((hero_us.air_frames >= 7) && ((hero_us.prev_state_type != 0x12) || (hero_us.wading == 0)) && (hero_us.ground_clearance > 1.35f) && (hero_ground_ahead_us() == 0)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        n = 9;
        if (hero_us.walk_jump_window != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for_us(0x40, 0), n, 0, 0) != 0) && ((hero_us.air_frames < 8) || (hero_us.ground_clearance < 0.5f) || (hero_us.stuck_frames != 0))) {
            hero_stick_move(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if ((hero_us.stick_mag > 0.85f) && (hero_us.lockon_strafing == 0) && ((hero_us.look_cam_mode != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                hero_change_state_marcadia_us(9, 1);
            } else {
                hero_change_state_marcadia_us(7, 1);
            }
            break;
        }
        if (hero_us.air_frames != 0) {
            break;
        }
        if (((hero_us.strafe_flag_wade == 0) || ((hero_us.speed_own_b < 0.0333333351f) && (hero_us.ground_slope < DEG_TO_RAD(5.0f)))) && (hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        turned = hero_strafe_off_camera(DEG_TO_RAD(2.0f));
        st = hero_us.state;
        if (st == 2) {
            if (((hero_us.stick_mag < 0.17f) || (hero_us.land_lockout != 0)) && (turned == 0) && ((hero_us.release_flag == 0) || (fabs_asm(hero_us.turn_left) < DEG_TO_RAD(1.0f)))) {
                s32 anim;
                if (hero_skid_exit_us() != 0) {
                    break;
                }
                if (hero_change_state_marcadia_us(0, 0) != 0) {
                    vec_clamp_length_us(&hero_us.momentum, 0.0250000022f);
                    if (hero_us.speed > 0.0250000022f) {
                        hero_us.speed = 0.0250000022f;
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
        if ((hero_us.gravity_boots_on == 0) && (hero_us.item_slots[1].item == 0xD) && (hero_us.saved_item_1 != 0)) {
            hero_us.restore_item_1 = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if (hero_us.gravity_boots_on != 0) {
            flag = 1;
        }
        if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
            if (hero_us.state_timer >= 0x3D) {
                flag = one;
            }
        }
        if (hero_us.firing != 0) {
            flag = one;
        }
        if (flag != 0) {
            if (hero_us.saved_item_1 != 0) {
                hero_us.restore_item_1 = one;
            }
            hero_play_sound(9, 0);
            hero_us.land_lockout = 0x1E;
            hero_change_state_marcadia_us(3, 0);
            hero_anim_set(6, 4, 11.0f);
        } else if (hero_us.unk_984 != 0) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
        } else {
            if (hero_us.wall_hit != 0) {
                f32 a = vec_length_us(&hero_us.vel);
                if (a < vec_length_us(&hero_us.intended_vel) * 0.75f) {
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
            moby_point_position_us(hero_us.body_moby, 0x16, (s8 *)v10);
            moby_point_position_us(hero_us.body_moby, 0x17, (s8 *)v20);
            particle_spawn_jet(hero_us.body_moby, v10, v30, (s32 *)hero_jet_particle_config_marcadia_us, 1);
            particle_spawn_jet(hero_us.body_moby, v10, v30, (s32 *)hero_jet_second_particle_config_marcadia_us, 1);
            particle_spawn_jet(hero_us.body_moby, v20, v30, (s32 *)hero_jet_particle_config_marcadia_us, 1);
            particle_spawn_jet(hero_us.body_moby, v20, v30, (s32 *)hero_jet_second_particle_config_marcadia_us, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity_marcadia_us != 0) {
            if (vec_distance_us(&hero_us.pos, hero_us.vidcomic_goal) < 0.4f) {
                if (hero_us.speed_own_a < 0.0450000018f) {
                    hero_change_state_marcadia_us(0x68, 1);
                } else if ((hero_us.body_kind != 0) && (hero_us.speed_own_a >= 0.0450000018f)) {
                    hero_change_state_marcadia_us(0x67, 1);
                }
                break;
            }
        } else if (vec_distance_xy_us(&hero_us.pos, hero_us.vidcomic_goal) < 0.3f) {
            if ((hero_us.speed_own_a < 0.0450000018f) && (angle_between_us(hero_us.rot.z, hero_us.pose_target_yaw) < DEG_TO_RAD(2.0f))) {
                hero_change_state_marcadia_us(0x68, 1);
            } else if ((hero_us.body_kind != 0) && (hero_us.speed_own_a >= 0.0450000018f)) {
                hero_change_state_marcadia_us(0x67, 1);
            }
            break;
        }
        hero_walk_anim_us();
        break;
    case 0x67:
        if (hero_us.anim_flags & 2) {
            hero_change_state_marcadia_us(0x66, 1);
        }
        break;
    case 0x68:
    {
        if ((hero_us.anim_flags & 2) || (hero_us.pose_target_quick != 0)) {
            hero_change_state_marcadia_us(0, 1);
        }
        if (level_custom_gravity_marcadia_us != 0) {
            if (vec_distance_us(&hero_us.pos, hero_us.vidcomic_goal) > 0.4f) {
                hero_change_state_marcadia_us(0x66, 1);
            }
        } else if (vec_distance_xy_us(&hero_us.pos, hero_us.vidcomic_goal) > 0.3f) {
            hero_change_state_marcadia_us(0x66, 1);
        }
        break;
    }
    case 0x6A:
        if ((hero_us.sink_jump_count < 3) && ((hero_us.sink_jump_count * 7 + 10) < hero_us.state_timer) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, &sp34, 0) != 0)) {
            hero_change_state_marcadia_us(0x6B, 1);
        }
        if (((hero_us.pos.z < (hero_us.quicksand_height - 1.2f)) == 0) && (hero_us.state_timer < 0xAB)) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x7D:
        if (((hero_us.pos.z < (hero_us.quicksand_height - 1.2f)) == 0) && (hero_us.state_timer < 0x97)) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x72:
        if ((f32)hero_melee_attacks_marcadia_us[hero_us.attack_record].unk_18 < hero_us.anim_frame) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x3:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((hero_us.land_lockout == 0) && (hero_pad_us->pressed & pad_button_for_us(0x40, 0))) {
            hero_change_state_marcadia_us(7, 1);
            break;
        }
        if ((hero_us.land_lockout == 0) && (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_marcadia_us(4, 1);
            break;
        }
        if ((hero_us.air_frames >= 9) && (hero_us.ground_clearance > 0.3f)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_change_state_marcadia_us(0, 1);
            break;
        }
        if (((hero_us.stick_mag > 0.2f) == 0) || (hero_us.land_lockout != 0)) {
            break;
        }
        if (hero_idle_anim(0) != 0x4A) {
            if (hero_us.speed == 0.0f) {
                hero_change_state_marcadia_us(0, 0);
                break;
            }
        } else if ((hero_us.anim_frame > 10.0f) && (hero_change_state_marcadia_us(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 17.0f);
        }
        if (hero_us.stick_mag > 0.5f) {
            hero_change_state_marcadia_us(2, 1);
        }
        break;

    case 0x4:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if ((hero_us.state_timer >= 0xC) && !(hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_marcadia_us(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
            break;
        }
        if (hero_us.on_no_jump_ground != 0) {
            if (hero_us.frames_off_any == 0) {
                hero_change_state_marcadia_us(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump_us() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xF, 0, 0) != 0) && (hero_us.item_slots[0].thrown == 0) && (hero_us.item_slots[0].item == 9)) {
            hero_change_state_marcadia_us(0x15, 1);
        }
        if (hero_us.air_frames >= 9) {
            if ((hero_us.prev_state != 8) || (hero_us.state_timer >= 0xF)) {
                hero_change_state_marcadia_us(6, 1);
            }
        }
        break;

    case 0x8F:
        if (hero_us.item_slots[0].item != 0xB) {
            hero_change_state_marcadia_us(0, 1);
            break;
        }
        if (hero_us.unk_A9C != 0) {
            if (hero_us.second_target != NULL) {
                moby_set_triggered(hero_us.second_target, 1);
            }
            hero_change_state_marcadia_us(0x90, 1);
        }
        break;
    case 0x90:
        if (hero_us.state_timer >= 0x5B) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x23:
        if (hero_us.item_slots[0].item != 0xB) {
            hero_change_state_marcadia_us(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        hero_anim_rate_to_frame(10.0f, hero_us.target_arrival_frames, 0.5f, -1.0f);
        if ((hero_us.target_arrival_frames < 22.0f) && (hero_us.target_arrival_frames < 30.0f)) {
            hero_anim_set(0xA, 0, 16.0f);
        }
        go = 0;
        if (!(hero_pad_us->held & hero_us.item_slots[0].fire_button)) {
            if (hero_us.target_arrival_frames > 25.0f) {
                hero_us.swingshot_released = 1;
            }
            go = 1;
        }
        if ((hero_us.substate == 1) && (hero_us.grapple_pull_speed < 0.0666666701f)) {
            go = 1;
        }
        if (go != 0) {
            hero_us.speed = hero_us.grapple_pull_speed;
            if (hero_us.speed > 0.116666675f) {
                hero_us.speed = 0.116666675f;
            }
            if (hero_us.ground_clearance < 0.3f) {
                hero_change_state_marcadia_us(0, 0);
                hero_anim_set(hero_idle_anim(0), 0, 30.0f);
                break;
            }
            if (hero_us.body_moby->cur_seq == 0xA) {
                hero_change_state_marcadia_us(6, 0);
            } else {
                hero_change_state_marcadia_us(6, 0);
                hero_anim_set(0xA, 0, 17.0f);
            }
            hero_us.fall_stickless_decel = 0.0116666667f;
            hero_us.fall_gravity = 0.00805555563f;
            hero_us.camera_request = 0;
        }
        break;
    }

    case 0x25:
        if (!(hero_pad_us->held & hero_us.item_slots[0].fire_button)) {
            hero_us.speed = hero_us.grapple_pull_speed;
            if (hero_us.speed > 0.116666675f) {
                hero_us.speed = 0.116666675f;
            }
            if (hero_us.ground_clearance < 0.4f) {
                hero_change_state_marcadia_us(0, 1);
            } else {
                hero_change_state_marcadia_us(6, 1);
                hero_us.camera_request = 0;
            }
        }
        break;

    case 0x2B:
        if (!(hero_pad_us->held & hero_us.item_slots[0].fire_button)) {
            s32 t = hero_us.state_timer;
            if (t >= 11) {
                if (t < 0x28) {
                    hero_us.swingshot_released = 1;
                }
                hero_change_state_marcadia_us(0x2C, 1);
                hero_us.fall_stickless_decel = 0.00194444449f;
                hero_us.fall_gravity = 0.0075000003f;
            }
        }
        break;

    case 0x17:
        if (hero_us.anim_frame > 12.0f) {
            hero_change_state_marcadia_us(0x18, 0);
        }
        break;

    case 0x18:
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq == 0x20)) {
            hero_anim_set(0x21, 0, 5.0f);
        }
        hero_stick_move(0, 1.0f);
        if (hero_detect_ledge_us((s8 *)&hero_us.pos, (s8 *)&hero_us.rot, NULL) == 0) {
            hero_change_state_marcadia_us(6, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) || (hero_pad_us->pressed & pad_button_for_us(8, 0))) {
            hero_change_state_marcadia_us(6, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 10;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 0x11, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x1B, 1);
            break;
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                *(s128 *)v10 = *(vu0_q *)&hero_us.pos;
                v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, NULL) != 0) {
                    hero_change_state_marcadia_us(0x19, 1);
                }
                break;
            }
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                *(s128 *)v10 = *(vu0_q *)&hero_us.pos;
                v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, NULL) != 0) {
                    hero_change_state_marcadia_us(0x1A, 1);
                }
            }
        }
        break;

    case 0x19:
    case 0x1A:
    {
        f32 side;
        *(s128 *)v10 = *(vu0_q *)&hero_us.pos;
        side = DEG_TO_RAD(90.0f);
        if (hero_us.state == 0x1A) {
            side = -DEG_TO_RAD(90.0f);
        }
        v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((hero_us.stick_mag < 0.5f) || (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, side)) > DEG_TO_RAD(45.0f)) || (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, NULL) == 0)) {
            if (hero_us.anim_flags & 2) {
                hero_change_state_marcadia_us(0x18, 1);
                break;
            }
        }
        if ((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) {
            hero_change_state_marcadia_us(6, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 0x28;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x1B, 1);
        }
        break;
    }

    case 0x7B:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_marcadia_us(6, 1);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if ((hero_us.substate == 0) && ((hero_us.state_timer >= 0x12) || (hero_us.ground_clearance > 1.75f))) {
            hero_anim_set(0xB, 0, 16.0f);
            hero_us.substate = 1;
            if (hero_us.state == 0x2C) {
                hero_us.camera_request = 7;
            } else {
                hero_us.camera_request = 0;
            }
        }
        if (hero_us.air_frames == 0) {
            hero_footstep_with_delayed_entry_us();
            if (hero_us.vel.z < -0.150000006f) {
                hero_us.vel.z = -0.150000006f;
            }
            if (hero_us.intended_vel.z < -0.150000006f) {
                hero_us.intended_vel.z = -0.150000006f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = hero_us.ground_moby == 0;
                if (hero_us.state_timer >= 0x5A) {
                    if (hero_change_state_marcadia_us(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 6.0f);
                    }
                    if (low != 0) {
                        hero_us.land_lockout = 0x16;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (hero_us.substate == one) {
                    if (hero_change_state_marcadia_us(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(&hero_us.momentum, &hero_us.momentum, 0.0f);
                    vec_clamp_length_us((f32 *)&hero_us.momentum, 0.116666675f);
                    hero_us.land_lockout = 7;
                    if (hero_us.prev_state == 0x2C) {
                        hero_us.land_lockout = 10;
                    }
                    if ((low != 0) && (hero_us.state_timer >= 0x33)) {
                        hero_us.land_lockout = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((hero_us.stick_mag > 0.5f) && (hero_us.land_lockout == 0)) {
                    hero_change_state_marcadia_us(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (hero_us.speed_own_b > 0.0500000045f) {
                    if (hero_change_state_marcadia_us(3, 0) != 0) {
                        hero_anim_set(6, 0, 12.0f);
                        vec_clamp_length_us((f32 *)&hero_us.momentum, 0.12833333f);
                    }
                } else {
                    hero_change_state_marcadia_us(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (hero_us.health > 0) {
            if ((hero_pad_us->held & pad_button_for_us(0x40, 0)) && (heli_pack_owned_us[0] != 0) && (hero_item_in_slot(3) != 4) && (hero_us.pack_moves_locked == 0) && (hero_us.land_lockout == 0) && (hero_us.ground_clearance > 0.6f)) {
                hero_change_state_marcadia_us(8, 1);
                break;
            }
            if ((hero_us.stuck_frames >= 0x29) && (hero_walk_jump((hero_us.walk_jump_window != 0) ? 1 : 6, 0) != 0)) {
                break;
            }
            if (hero_us.ledge_found != 0) {
                hero_change_state_marcadia_us(0x17, 1);
                break;
            }
        }
        break;

    case 0x79:
        if (hero_us.state_timer < 0x79) {
            break;
        }
        hero_death_done_us();
        return;
    case 0xB0:
        if (hero_us.ground_clearance < 3.0f) {
            hero_change_state_marcadia_us(8, 1);
            goto end;
        }
        break;
    case 0x8:
        if ((hero_us.wall_window != 0) && (hero_us.state_timer < 9)) {
            s32 prev = hero_us.prev_state;
            s32 ok = 0;
            if ((prev == 7) || (prev == 9) || (prev == 0xE) || (prev == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_marcadia_us(0x11, 1);
            }
            break;
        }
        if ((hero_us.state_timer >= 0x1F) && (hero_us.unk_22C == 0) && !(hero_pad_us->held & pad_button_for_us(0x40, 0)) && !(hero_pad_us->menu_held & pad_button_for_us(0x40, 0))) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_marcadia_us(0x17, 1);
            break;
        }
        if ((hero_us.air_frames != 0) && ((hero_us.ground_clearance < 0.4f) == 0)) {
            break;
        }
        if (hero_us.state_timer < 10) {
            hero_us.walk_jump_window = 0xC - (u16)hero_us.state_timer;
        }
        hero_stick_move(0, 1.0f);
        if ((hero_us.prev_state == 0x10) && (hero_us.state_timer < 4)) {
            if (hero_change_state_marcadia_us(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                hero_us.land_lockout = 0x22;
            }
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_marcadia_us(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_tunables_marcadia_us[0] < hero_us.speed_target) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
            if ((hero_us.strafe_flag_wade != 0) || (hero_us.wading != 0)) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            hero_change_state_marcadia_us(2, 0);
            if (hero_us.state == 2) {
                hero_us.substate = 1;
                hero_anim_set(4, 2, 8.0f);
                hero_us.run_start_blending = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_tunables_marcadia_us[0] < hero_us.speed_target) {
            if ((hero_us.strafe_flag_wade != 0) || (hero_us.wading != 0)) {
                hero_change_state_marcadia_us(2, 1);
                break;
            }
            hero_change_state_marcadia_us(2, 0);
            if (hero_us.state == 2) {
                hero_us.substate = 1;
                hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia_us, 12.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_us.air_frames == 0) {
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
        if (hero_us.can_chain_flip != 0) {
            s32 n = hero_flip_window_us();
            if ((n > 0) && ((hero_us.state_timer < n) || (hero_us.landed_frames != 0)) && (hero_us.ground_frames != 0)) {
                if ((hero_us.state != 0xB) || (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0)) {
                    s32 go = 1;
                    if ((hero_us.state == 0x1B) || (hero_us.landed_frames != 0)) {
                        if (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if (hero_us.state == 0xB) {
                        if (hero_us.landed_frames == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (pad_pressed_within(0x1F000, 5, 0, 0) != 0) && (hero_pad_us->held & pad_button_for_us(8, 0))) {
                        hero_change_state_marcadia_us(0xB, 1);
                        break;
                    }
                }
            }
        }
        if ((hero_us.state == 0x1B) && (hero_us.state_timer >= 0xE) && (hero_us.wall_height > 1.3f)) {
            hero_us.no_hold = 0;
            hero_us.no_firing = 0;
        }
        if ((hero_us.state_timer < 3) && (pad_pressed_within(pad_button_for_us(8, 0), 2, 0, 0) != 0) && ((sa = hero_us.state) != 0x10) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x6B)) {
            if ((hero_item_in_slot(3) == 2) && (heli_pack_owned_us[0] != 0) && (hero_us.pack_moves_locked == 0) && (hero_us.forward_speed > 0.0150000006f)) {
                hero_change_state_marcadia_us(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (hero_us.pack_moves_locked == 0) && (hero_us.forward_speed > 0.0150000006f) && (hero_us.thruster_wait == 0)) {
                hero_change_state_marcadia_us(0x10, 1);
            }
        }
        if (hero_us.jump_max_frames < hero_us.state_timer) {
            if (hero_us.landed_frames == 0) {
                hero_change_state_marcadia_us(6, 1);
                break;
            }
        } else if ((hero_us.landed_frames == 0) && ((hero_us.state == 0xA) || (hero_us.state == 0x10)) && (hero_us.wall_height < 0.9f) && (hero_us.wall_hit != 0) && (vec_length_us(&hero_us.intended_vel) > 0.116666675f)) {
            f32 a = vec_length_us(&hero_us.vel);
            if ((a < vec_length_us(&hero_us.intended_vel) * 0.5f) && (hero_us.ledge_found == 0) && (hero_us.ground_clearance < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_marcadia_us(0x7C, 1);
                break;
            }
        }
        near = 0;
        if ((hero_us.state == 0xE) && (hero_us.anim_frame < 35.0f)) {
            near = 1;
        }
        lo = hero_us.jump_push_frames;
        now = hero_us.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            if (hero_us.velocity_keys_active != 0) {
                f32 left = (f32)(hero_us.velocity_keys_start_frame - now);
                if (left > 0.0f) {
                    hero_anim_rate_to_frame(hero_us.keyed_move_target_frame, left, hero_us.jump_anim_retime_scale, -1.0f);
                }
            } else if (hero_us.state != 0xE) {
                hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &ticks, hero_us.air_gravity);
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)ticks, hero_us.jump_anim_retime_scale, -1.0f);
                if (hero_us.anim_rate > 1.5f) {
                    hero_us.anim_rate = 1.5f;
                }
            }
            break;
        }
        if ((hero_us.velocity_keys_active != 0) && (now >= hero_us.velocity_keys_start_frame) && (now < hero_us.velocity_keys_end_frame)) {
            f32 left = (f32)(hero_us.keyed_anim_target_frame - hero_us.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, left, hero_us.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        if (hero_us.in_water_frames == 1) {
            hero_play_sound(0xC, 0);
            hero_water_splash_us(3, 0x18, 1);
        }
        {
            u8 c = hero_us.landed_frames;
            if (c != 0) {
                hero_us.landed_frames = c + 1;
            } else if ((hero_us.air_frames == 0) && (hero_us.past_jump_apex != 0) && (near == 0)) {
                hero_footstep_with_delayed_entry_us();
                hero_us.landed_frames = 1;
                hero_us.unk_285F = 0;
                if ((hero_us.stick_mag < 0.2f) && (hero_us.speed > 0.0416666679f)) {
                    hero_us.speed = 0.0416666679f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = (s32)(hero_us.jump_land_key) + 2;
                    if (hero_us.anim_frame < hero_us.jump_land_frame - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough(hero->cur_seq), k, 7.0f);
                    }
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            s32 cur;
            if ((s32)(hero)->cur_key < (s32)(hero_us.jump_land_key)) {
                if ((hero_us.state == 0xE) && (hero_us.anim_frame < 37.0f)) {
                    approach_float_us((f32 *)&hero_us.anim_rate, 1.0f, 0.150000006f);
                } else {
                    hero_us.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f));
                    hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, 0.200000003f);
                }
                if (near == 0) {
                    s32 k = (s32)(hero_us.jump_land_key) + 2;
                    if (hero_us.anim_rate > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough(hero->cur_seq), k, (f32)(hero_us.frames_to_land + 3));
                    }
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            cur = hero_us.state;
            if ((cur == 9) && ((hero_us.jump_land_frame - hero_us.anim_frame) > 6.0f) && ((hero_sequence_passthrough(hero->prev_seq) == 8) || (hero_sequence_passthrough(hero->prev_seq) == cur)) && (hero->prev_seq == hero->cur_seq) && (hero_us.speed_target < hero_walk_speed_tunables_marcadia_us[3] * NTSC_FRAME_TIME * 0.1f) && (hero_us.speed_own_b < 0.0416666679f)) {
                f32 rate = 9.0f / hero_us.anim_rate;
                s32 at;
                if (rate > 10.0f) {
                    rate = 10.0f;
                }
                at = (s32)(hero_us.anim_frame) + 4;
                hero_anim_set(7, at / 2, rate);
                hero_us.state = 7;
            }
            {
                s32 a = (s32)(hero_us.anim_frame);
                if (a == (s32)(hero_us.jump_land_frame)) {
                    *(s32 *)&hero_us.anim_rate = 0;
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            if (hero_us.state == 0xA) {
                if (hero_change_state_marcadia_us(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale_us(&hero_us.momentum, &hero_us.momentum, 0.8f);
                }
                break;
            }
            if ((hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) && (hero_us.air_frames < 8)) {
                if (((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero_us.stick_mag > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_marcadia_us(0xB, 1);
                } else if (((hero_us.speed_target > hero_walk_speed_tunables_marcadia_us[0]) == 0)) {
                    hero_change_state_marcadia_us(7, 1);
                } else if (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.0471976f) {
                    if (hero_walk_speed_tunables_marcadia_us[3] * NTSC_FRAME_TIME * 0.85f < hero_us.speed_own_b) {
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
        if ((hero_us.landed_frames >= 2) && (hero_us.state != 0xA)) {
            hero_stand_transitions_us();
        } else if ((hero_us.past_jump_apex != 0) && (hero_us.state_timer >= hero_us.fall_delay_frames) && (hero_us.ground_clearance > hero_us.fall_start_distance)) {
            hero_change_state_marcadia_us(6, 1);
        }
        if ((hero_us.state == 0x10) && (hero_us.state_timer >= 0x3D) && (hero_us.ground_clearance > 1.5f)) {
            hero_change_state_marcadia_us(6, 1);
            break;
        }
        {
            u32 s = hero_us.state;
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((hero_us.wall_window != 0) && (hero_us.landed_frames == 0) && (ok != 0) && ((hero_us.state != 0x11) || (hero_us.state_timer >= 0x1A)) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, &sp3C, 0) != 0) && (sp3C < hero_us.state_timer)) {
                hero_change_state_marcadia_us(0x11, 1);
                break;
            }
        }
        if (((hero_us.state == 0xA) || (hero_us.state == 0x10)) && (hero_us.state_timer >= 0x1A) && (hero_us.on_no_walk_moby != 0)) {
            hero_us.glide_min_frames = 0x14;
        }
        sc = hero_us.state;
        lim = 0x14;
        if (sc == 0x10) {
            lim = 8;
        }
        if ((sc == 0xE) && (hero_us.ground_clearance > 4.0f)) {
            if ((hero_us.past_jump_apex == 0) && (hero_us.anim_rate < 1.3f)) {
                approach_float_us((f32 *)&hero_us.anim_rate, 1.3f, 0.100000001f);
            }
            lim = 0x11;
            hero_us.glide_min_frames = lim;
        }
        frames = hero_us.state_timer - 4;
        if (frames <= 1) {
            frames = 2;
        }
        if (frames >= 0x1F) {
            frames = 0x1E;
        }
        if (!(*(long *)&hero_us.boost_jump_speed & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0) || (hero_us.state == 0xE) || (hero_us.state == 0xF) || (hero_us.state == 0xD)) {
                if ((hero_us.state != 0xE) && (hero_us.firing == 0) && ((hero_us.on_no_jump_ground == 0) || !(hero_us.ground_clearance < 0.4f)) && (hero_us.can_double_jump != 0) && (hero_us.state_timer >= 0xF) && ((hero_us.past_jump_apex == 0) || ((hero_us.ground_clearance > 0.7f) && (fabs_asm(hero_up_component((s8 *)&hero_us.intended_vel)) < 0.0966666713f)))) {
                    hero_change_state_marcadia_us(0xE, 1);
                } else if ((heli_pack_owned_us[0] != 0) && (hero_item_in_slot(3) != 4) && (hero_us.pack_moves_locked == 0) && (hero_pad_us->held & pad_button_for_us(0x40, 0)) && (lim < hero_us.state_timer) && (hero_us.glide_min_frames < hero_us.state_timer)) {
                    f32 need = 0.6f;
                    if ((hero_us.state == 9) || (hero_us.state == 7)) {
                        need = 1.0f;
                    }
                    if (hero_us.state == 0xE) {
                        need = 1.5f;
                    }
                    if (need < hero_us.ground_clearance) {
                        hero_change_state_marcadia_us(8, 1);
                    }
                }
            }
        }
        if ((hero_us.ledge_found != 0) && (hero_us.state != 0xB)) {
            hero_change_state_marcadia_us(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (hero_us.state_timer >= 0x29) {
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else {
                hero_change_state_marcadia_us(0, 1);
            }
        }
        break;
    case 0x16:
        if ((hero_us.anim_frame > 12.5f) && (hero_us.unk_2877 == 0) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            if (hero_us.prev_state == 0xB0) {
                if (hero_us.health <= 0) {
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
        if (hero_us.state_timer >= 0x1C) {
            if (hero_us.health <= 0) {
                if (hero_us.prev_state == 0xB0) {
                    hero_change_state_marcadia_us(0x79, 1);
                } else {
                    hero_change_state_marcadia_us(0x39, 1);
                }
            } else if (hero_us.unk_2877 != 0) {
                hero_change_state_marcadia_us(0x87, 1);
            } else if (hero_us.prev_state == 0xB0) {
                hero_change_state_marcadia_us(0xB0, 1);
            } else {
                hero_change_state_marcadia_us(0, 0);
            }
        }
        break;
    case 0x91:
        if (hero_us.anim_flags & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((hero_us.state_timer >= 0x33) && (hero_us.land_lockout == 0)) {
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x39, 1);
            } else if (hero_change_state_marcadia_us(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, 13.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 s = hero_us.unk_28A8;
        if (s >= 0x2B) {
            hero_anim_set(0x12, 0, 10.0f);
            break;
        }
        if ((s == 0) && (hero_us.anim_flags & 2)) {
            if (hero_us.body_moby->cur_seq != hero_idle_anim(0)) {
                hero_anim_set(hero_idle_anim(0), 0, 12.0f);
            } else if (rand_range_us(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 8.0f);
            }
        }
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (hero_us.air_frames != 0) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((hero_us.stick_mag > 0.2f) && (hero_us.speed_target > 0.0f)) {
            hero_change_state_marcadia_us(0x40, 1);
            break;
        }
        if ((hero_us.unk_28A8 == 0) && (hero_us.body_moby->cur_seq == 0x12)) {
            hero_anim_set(hero_idle_anim(0), 0, 12.0f);
        }
        break;
    }
    case 0x4D:
    {
        struct HeroTransitionsAquatosRec *rec;
        s32 frames;
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia_us[hero_us.attack_record];
        if (hero_us.anim_changing == 0) {
            if ((f32)(rec)->unk_18 < hero_us.anim_frame) {
                hero_change_state_marcadia_us(0x3F, 0);
            }
            if ((hero_us.anim_changing == 0) && ((f32)(rec)->unk_10 <= hero_us.anim_frame)) {
                s32 n = (s32)hero_us.anim_frame - rec->unk_0C;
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
        frames = ((s32)hero_us.anim_frame - rec->unk_0C) * 2;
        if (((f32)(rec)->unk_14 < hero_us.anim_frame) && (hero_us.anim_changing == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 lo = hero_us.jump_push_frames;
        s32 now = hero_us.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &sp40, hero_us.air_gravity);
            hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)sp40, hero_us.jump_anim_retime_scale, 0.25f);
            break;
        }
        if ((hero_us.velocity_keys_active != 0) && (now >= hero_us.velocity_keys_start_frame) && (now < hero_us.velocity_keys_end_frame)) {
            f32 left = (f32)(hero_us.keyed_anim_target_frame - hero_us.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, left, hero_us.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero_us.landed_frames;
            if (c != 0) {
                hero_us.landed_frames = c + 1;
            } else if ((hero_us.air_frames == 0) && (hero_us.past_jump_apex != 0)) {
                s32 k = (s32)(hero_us.jump_land_key) + 3;
                hero_us.landed_frames = 1;
                if (hero_us.anim_frame < hero_us.jump_land_frame) {
                    hero_anim_set(hero->cur_seq, k, 6.0f);
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            if ((s32)(hero)->cur_key < (s32)(hero_us.jump_land_key)) {
                s32 k;
                hero_us.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f));
                hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, -1.0f);
                k = (s32)(hero_us.jump_land_key) + 1;
                if (hero_us.anim_rate > 1.8f) {
                    hero_anim_set(hero->cur_seq, k, (f32)(hero_us.frames_to_land + 2));
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            {
                s32 a = (s32)(hero_us.anim_frame);
                if (a == (s32)(hero_us.jump_land_frame)) {
                    *(s32 *)&hero_us.anim_rate = 0;
                }
            }
        }
        if ((hero_us.landed_frames != 0) && (hero_us.land_lockout == 0) && (hero_us.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 4, 0, 0) != 0) && (hero_us.air_frames < 4)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (hero_us.landed_frames >= 2) {
            hero_us.camera_request = 0;
            hero_stick_move(0, 1.0f);
            if ((hero_us.speed_target > hero_walk_speed_tunables_marcadia_us[0]) && (hero_us.stick_mag > 0.5f) && (hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
                hero_change_state_marcadia_us(0x40, 1);
            } else if (hero_us.landed_frames >= 0xD) {
                hero_change_state_marcadia_us(0x3F, 1);
            }
        }
        if ((hero_us.ground_clearance > 2.0f) && (hero_us.past_jump_apex != 0) && (hero_us.state_timer >= 0x29)) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if ((hero_us.past_jump_apex != 0) && (hero_us.ground_clearance < 0.2f) && (pad_pressed_within(0x80, 5, 0, 0) != 0)) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if (hero_us.state == 0x48) {
            break;
        }
        if ((pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && (hero_us.ground_clearance > 0.55f)) {
            hero_change_state_marcadia_us(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((hero_us.state_timer >= 0x1F) && !(hero_pad_us->held & pad_button_for_us(0x40, 0))) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if ((hero_us.air_frames != 0) && (((hero_us.pos.z - hero_us.ground_z) < 0.0f) == 0)) {
            break;
        }
        if (hero_us.state_timer < 10) {
            hero_us.walk_jump_window = 0xC - (u16)hero_us.state_timer;
        }
        if (hero_us.stick_mag > 0.3f) {
            hero_change_state_marcadia_us(0x40, 1);
            break;
        }
        if (hero_us.air_frames == 0) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    case 0x4F:
        if (hero_us.anim_frame > 23.0f) {
            hero_change_state_marcadia_us(0x3F, 0);
            hero_anim_set(0x21, 7, 5.0f);
        }
        break;
    case 0x41:
        if (hero_us.air_frames == 0) {
            if (hero_us.vel.z < -0.150000006f) {
                hero_us.vel.z = -0.150000006f;
            }
            if (hero_us.intended_vel.z < -0.150000006f) {
                hero_us.intended_vel.z = -0.150000006f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x43, 1);
            } else if ((hero_us.stick_mag > 0.5f) && (hero_us.land_lockout == 0)) {
                hero_change_state_marcadia_us(0x40, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 1);
            }
            break;
        }
        if (hero_us.health <= 0) {
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_marcadia_us(0x46, 1);
            break;
        }
        if ((pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && (hero_us.ground_clearance > 0.6f)) {
            hero_change_state_marcadia_us(0x4B, 1);
        }
        break;
    case 0x44:
        if ((hero_us.intended_vel.z < 0.0f) && (hero_us.ground_frames != 0)) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    case 0x4E:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_marcadia_us(0x41, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 spd;
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_marcadia_us(0x4E, 1);
            break;
        }
        if ((hero_us.anim_changing == 0) && (hero_us.speed_own_a < 0.0275000017f) && (hero_us.body_moby->cur_seq != 0x19)) {
            struct Moby *h = (struct Moby *)hero_us.body_moby;
            struct MobyClass *t = (struct MobyClass *)h->pclass;
            s32 n = t->sequences[25]->frame_count;
            hero_anim_set(0x19, (h->cur_key * n / ((struct MobySequence *)t->sequences[26])->frame_count + 1) % n, 8.0f);
        } else if ((hero_us.anim_changing == 0) && (hero_us.speed_own_a > 0.0330000035f) && (hero_us.body_moby->cur_seq != 0x1A)) {
            struct Moby *h = (struct Moby *)hero_us.body_moby;
            struct MobyClass *t = (struct MobyClass *)h->pclass;
            s32 n = t->sequences[26]->frame_count;
            hero_anim_set(0x1A, (h->cur_key * n / ((struct MobySequence *)t->sequences[25])->frame_count + 7) % n, 8.0f);
        }
        spd = hero_us.speed_own_a;
        if (hero_us.skid != 0) {
            spd = 0.0550000034f;
        }
        if (hero_us.body_moby->cur_seq == 0x19) {
            hero_us.anim_rate = spd * 90.0f;
        } else if (hero_us.body_moby->cur_seq == 0x1A) {
            hero_us.anim_rate = spd * 20.0f;
        }
        if (hero_us.anim_rate < 0.569999993f) {
            hero_us.anim_rate = 0.569999993f;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x4D, 1);
            break;
        }
        if ((hero_us.air_frames >= 5) && ((hero_us.ground_clearance > 0.8f) || (hero_us.ground_slope > DEG_TO_RAD(50.0f)))) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if ((hero_us.air_frames == 0) && (hero_us.stick_mag < 0.17f)) {
            hero_change_state_marcadia_us(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((hero_us.state_timer >= 0x20) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            hero_change_state_marcadia_us(0x41, 1);
            break;
        }
        if (hero_us.state_timer >= 0x1A) {
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x43, 1);
            } else {
                hero_change_state_marcadia_us(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (hero_us.anim_flags & 2) {
            hero_change_state_marcadia_us(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move(0, 1.0f);
        *(s128 *)v10 = *(vu0_q *)&hero_us.pos;
        if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, NULL) == 0) {
            hero_change_state_marcadia_us(0x41, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) || (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_marcadia_us(0x41, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x48, 1);
            break;
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                *(s128 *)v20 = *(vu0_q *)&hero_us.pos;
                v20[0] += fast_cos_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                v20[1] += fast_sin_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)&hero_us.rot, NULL) != 0) {
                    hero_change_state_marcadia_us(0x49, 1);
                }
                break;
            }
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                *(s128 *)v20 = *(vu0_q *)&hero_us.pos;
                v20[0] += fast_cos_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                v20[1] += fast_sin_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)&hero_us.rot, NULL) != 0) {
                    hero_change_state_marcadia_us(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        *(s128 *)v10 = *(vu0_q *)&hero_us.pos;
        side = DEG_TO_RAD(90.0f);
        if (hero_us.state == 0x4A) {
            side = -DEG_TO_RAD(90.0f);
        }
        v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((hero_us.stick_mag < 0.5f) || (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, side)) > DEG_TO_RAD(45.0f)) || (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, NULL) == 0)) {
            if (hero_us.anim_flags & 2) {
                hero_change_state_marcadia_us(0x47, 1);
                break;
            }
        }
        if ((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) {
            hero_change_state_marcadia_us(0x41, 1);
            hero_us.no_grab_timer = 0x28;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x48, 1);
        }
        break;
    }
    case 0x51:
        if (hero_us.anim_flags & 2) {
            if (hero_us.body_moby->cur_seq != 1) {
                hero_anim_set(1, 0, 12.0f);
            } else if (rand_range_us(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 8.0f);
            }
        }
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0))) && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia_us(1, 1);
            break;
        }
        if (hero_us.air_frames != 0) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (hero_us.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (hero_pad_us->pressed & 0x20) {
            hero_change_state_marcadia_us(0x59, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            if (hero_us.guise_timer == 0) {
                hero_us.unk_2888 = 1;
                hero_us.guise_timer = 0x12;
                hero_us.scale_step = 1;
            }
            hero_item_switch_us(0);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((hero_us.stick_mag > 0.22f) && (hero_us.speed_target > 0.0f)) {
            hero_change_state_marcadia_us(0x52, 1);
        }
        break;
    case 0x57:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_marcadia_us(0x53, 1);
            } else {
                hero_change_state_marcadia_us(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((hero_us.state_timer >= 0x2E) && !(hero_pad_us->held & 0x20)) {
            hero_change_state_marcadia_us(0x51, 0);
            hero_anim_set(1, 0, 20.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
        }
        break;
    case 0x58:
        hero_us.no_firing = 1;
        break;
    case 0x54:
    {
        s16 lo = hero_us.jump_push_frames;
        s32 now = hero_us.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &sp44, hero_us.air_gravity);
            hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)sp44, hero_us.jump_anim_retime_scale, 0.25f);
            break;
        }
        if ((hero_us.velocity_keys_active != 0) && (now >= hero_us.velocity_keys_start_frame) && (now < hero_us.velocity_keys_end_frame)) {
            f32 left = (f32)(hero_us.keyed_anim_target_frame - hero_us.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, left, hero_us.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero_us.landed_frames;
            if (c != 0) {
                hero_us.landed_frames = c + 1;
            } else if ((hero_us.air_frames == 0) && (hero_us.past_jump_apex != 0)) {
                s32 k = (s32)(hero_us.jump_land_key) + 3;
                hero_us.landed_frames = 1;
                if (hero_us.anim_frame < hero_us.jump_land_frame) {
                    hero_anim_set(hero->cur_seq, k, 6.0f);
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            if ((s32)(hero)->cur_key < (s32)(hero_us.jump_land_key)) {
                s32 k;
                hero_us.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f));
                hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, -1.0f);
                k = (s32)(hero_us.jump_land_key) + 1;
                if (hero_us.anim_rate > 1.8f) {
                    hero_anim_set(hero->cur_seq, k, (f32)(hero_us.frames_to_land + 2));
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            {
                s32 a = (s32)(hero_us.anim_frame);
                if (a == (s32)(hero_us.jump_land_frame)) {
                    *(s32 *)&hero_us.anim_rate = 0;
                }
            }
        }
        if ((hero_us.landed_frames != 0) && (hero_us.land_lockout == 0) && (hero_us.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 4, 0, 0) != 0) && (hero_us.air_frames < 4)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (hero_us.landed_frames >= 2) {
            hero_us.camera_request = 0;
            hero_stick_move(0, 1.0f);
            if ((hero_us.speed_target > hero_walk_speed_tunables_marcadia_us[0]) && (hero_us.stick_mag > 0.5f) && (hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
                hero_change_state_marcadia_us(0x52, 1);
            } else if (hero_us.landed_frames >= 0xD) {
                hero_change_state_marcadia_us(0x51, 1);
            }
        }
        if ((hero_us.ground_clearance > 2.0f) && (hero_us.past_jump_apex != 0) && (hero_us.state_timer >= 0x29)) {
            hero_change_state_marcadia_us(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (hero_us.air_frames == 0) {
            if (hero_us.vel.z < -0.150000006f) {
                hero_us.vel.z = -0.150000006f;
            }
            if (hero_us.intended_vel.z < -0.150000006f) {
                hero_us.intended_vel.z = -0.150000006f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x56, 1);
                break;
            }
            if ((hero_us.stick_mag > 0.5f) && (hero_us.state_timer < 0x28) && (hero_us.land_lockout == 0)) {
                hero_change_state_marcadia_us(0x52, 1);
                break;
            }
            hero_change_state_marcadia_us(0x51, 0);
            hero_anim_set(0x16, 0, -1.0f);
            hero_us.anim_rate = 0.35f;
            hero_us.land_lockout = 0x14;
        }
        break;
    case 0x52:
        hero_us.anim_rate = hero_us.speed_own_a * hero_disguise_anim_rate_scale_marcadia_us;
        if (hero_us.anim_rate < 1.0f) {
            hero_us.anim_rate = 1.0f;
        }
        if ((hero_us.air_frames >= 5) && ((hero_us.ground_clearance > 0.8f) || (hero_us.ground_slope > DEG_TO_RAD(50.0f)))) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (hero_us.land_lockout != 0) {
            hero_change_state_marcadia_us(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_marcadia_us(0x54, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            if (hero_us.guise_timer == 0) {
                hero_us.unk_2888 = 1;
                hero_us.guise_timer = 0x12;
                hero_us.scale_step = 1;
            }
            hero_item_switch_us(0);
            break;
        }
        if (hero_pad_us->pressed & 0x20) {
            hero_change_state_marcadia_us(0x59, 1);
            break;
        }
        if ((hero_us.air_frames == 0) && (hero_us.stick_mag < 0.17f)) {
            hero_change_state_marcadia_us(0x51, 1);
        }
        break;
    case 0x55:
        if ((hero_us.state_timer >= 0x20) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            hero_change_state_marcadia_us(0x53, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_change_state_marcadia_us(0x51, 1);
            break;
        }
        if (hero_us.state_timer >= 0x2E) {
            if (hero_us.health <= 0) {
                hero_change_state_marcadia_us(0x56, 1);
            } else {
                hero_change_state_marcadia_us(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((hero_us.body_kind == 0) && ((hero_us.firing_held == 0) || (hero_us.look_cam_ready != 0))) {
            if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                hero_anim_set(0xD, 0, 8.0f);
            } else {
                hero_anim_set(hero_idle_anim(1), 0, 8.0f);
            }
        }
        if (!(hero_pad_us->held & pad_button_for_us(4, 0))) {
            if (hero_us.state == 0x1D) {
                s32 anim;
                hero_change_state_marcadia_us(0, 0);
                anim = hero_idle_anim(1);
                if (hero_us.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 8.0f);
                }
            }
            D_L04_001D60F8 = 0;
        }
        break;

    case 0x22:
        if (hero_us.anim_frame > 19.0f) {
            if (pad_pressed_within(pad_button_for_us(0x40, 0), 11, 0, 0) != 0) {
                if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                    hero_crouch_jump_us();
                    break;
                }
                hero_change_state_marcadia_us(7, 1);
                break;
            }
        }
        if (hero_us.anim_frame >= 21.0f) {
            hero_change_state_marcadia_us(0, 0);
        }
        break;

    default:
        break;
    }
end:
    if (mode != hero_us.state_type) {
        hero_sounds_stop();
    }
    sel = hero_us.prev_state;
    if (((sel == 0x3C) && (hero_us.state != 0x3D)) || ((sel == 0x3D) && (hero_us.prop_moby != 0))) {
        hero_show_back_mobys();
    }
    if (sub != hero_us.substate) {
        hero_us.substate_frames = 0;
    }
    if (anim != hero->cur_seq) {
        hero_us.anim_frames_played = 0;
    }
}
/* localdecomp:end func_L04_0050F5C8 */
