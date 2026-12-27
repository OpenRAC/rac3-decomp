#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L04_00513880 */
/*
 * The file needs @ps2as and its div.s padding row (config/levels/divs_nops.txt). The tuning floats
 * at 0x1DBxxx are read as a small-data array (docs/GLOBALS.md); abs.s is fabs_asm() at every site
 * (vu0.h).
 */
typedef vu0_q s128;
#define NULL ((void *)0)
extern struct Pad *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern u8 item_weapon_rows[];
extern struct Hero hero;
extern u8 quick_select_pause[];
extern u8 heli_pack_owned[];
extern f32 hero_disguise_anim_rate_scale;
__asm__(".extern D_L04_001DBBD0, 4");
extern f32 hero_walk_speed_tunables[] __attribute__((section(".sdata")));
__asm__(".extern D_L04_001DBC8C, 16");
extern s32 hero_walk_seq4_start_keyframe_marcadia;
__asm__(".extern D_L04_001DBCB4, 16");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L04_001D6740, 16");
extern s32 level_custom_gravity;
__asm__(".extern D_L04_001D673C, 16");
extern u8 camera_setting[];
extern f32 level_death_height;
__asm__(".extern D_L04_001DFA30, 16");
extern s32 message_slots[];
extern s32 game_mode_frames;
extern u8 D_001D60F8;
extern s32 hero_jet_particle_config_marcadia[2];
__asm__(".extern D_L04_001DBB50, 8");
extern s32 hero_jet_second_particle_config_marcadia[2];
__asm__(".extern D_L04_001DBB60, 8");
extern s32 hero_walk_start_keyframes[2];
__asm__(".extern D_L04_001DBCB0, 8");
extern char hero_fidget_table[];
extern struct HeroJointSpring hero_joint_springs[];
extern struct HeroMeleeAttacks hero_melee_attacks_marcadia[];
extern char weapon_table_marcadia[];
extern struct CameraTransform camera_transform_marcadia[];
s32 func_002761F8(void *, void *, s32, void *, s32);
s32 func_00277258(void *, s32, void *, f32);
s32 timer_tick(void *);
s32 timer_tick_short(s16 *);
void func_00282CC0(void *, void *, void *);
void vec_scale(void *, void *, f32);
f32 vec_length(void *);
f32 func_00282E20(void *);
f32 vec_length_xy(void *);
f32 vec_distance(void *, void *);
f32 vec_distance_xy(void *, void *);
void func_00282F20(void *, void *, f32);
f32 fast_cos(f32);
f32 fast_sin(f32);
f32 angle_add(f32 a0, f32 a1);
f32 angle_between(f32 a0, f32 a1);
void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init(u8 *object);
void quick_select_ring_update(s8 *);
s32 quick_select_ring_draw(s8 *);
void clank_ring_init(void *a0);
void clank_ring_update(u8 *object);
void clank_ring_draw();
void moby_point_position(s8 *a0, s32 a1, s8 *a2);
void moby_anim_blend(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int(s32 a0, s32 a1);
f32 rand_range(f32 a0, f32 a1);
f32 approach_float(f32 *value, f32 target, f32 step);
void vec_clamp_length(f32 *, f32);
s32 pad_button_for(s32 a0, s32 a1);
s32 hero_pad_button_for(s32 a0);
s32 hero_idle_anim(s32 arg);
u32 hero_sequence_passthrough(u32 param_1);
void hero_footstep_with_delayed_entry(void);
void hero_footstep_sound(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_sounds_stop(void);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
void hero_water_splash(s32 dust, s32 debris, s32 model);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
s32 hero_detect_ledge(s8 *, s8 *, s8 *);
s32 hero_item_in_slot(s32 index);
void hero_fire_stop(void);
void hero_death_done(void);
s32 moby_is_wrench(u8 *object);
s32 hero_camera_allowed(void);
s32 hero_strafe_off_camera(f32 x);
s32 func_L00_002B3998(f32 value);
void hero_stick_move(s32, f32);
void hero_walk_target(void);
void hero_stick_move_tilt_scaled(void);
s32 hero_play_sound(s32 index, s32 flags);
s32 hero_flip_window(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_item_switch(s32);
s32 hero_change_state_marcadia(s32, s32);
void hero_change_to_idle(s32 a0);
s32 hero_glove_throw_check(void);
s32 hero_leave_water(void);
s32 hero_enter_water(void);
s32 hero_attack_start(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_walk_anim(void);
void hero_show_back_mobys(void);
s32 hero_fidget_pick(s32 *selected);
void hero_stand_transitions(void);
s32 hero_crouch_jump(void);
s32 hero_ground_ahead(void);
s32 hero_skid_exit(void);
void hero_lock_on(void);
void hero_quick_switch_button(void);
void hero_quick_switch(void);
void clank_fidget(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
void hero_anim_jump_next_step(s32 value);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void func_L00_002D36E0(f32 *p, s32 flag, f32 x, f32 y, f32 z);
f32 hero_up_component(s8 *in);
void hero_set_up_component(void *dst, void *src, f32 k);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
void hud_bolts_show(s32 argument);
void hud_health_show(s32 argument);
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
/* This level's copy of `hero_transitions`: decides from input, ground and hits which state the
   hero goes to. */
void hero_transitions_marcadia(void) {
    f32 point[4] __attribute__((aligned(16)));
    f32 other_point[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 fidget_index;
    s32 press_age;
    s32 apex_ticks;
    s32 press_age_2;
    s32 apex_ticks_2;
    s32 apex_ticks_3;
    struct Moby *ratchet_moby;
    s32 entry_state_type;
    s32 entry_substate;
    s32 anim;
    s32 previous_state;

    ratchet_moby = hero.body_moby;
    entry_state_type = hero.state_type;
    entry_substate = hero.substate;
    anim = ratchet_moby->cur_seq;
    if (hero.giant_clank != 0) {
        hero_hit_check(0);
    } else if (hero_hit_check(1) != 0) {
        goto end;
    }
    hero_lock_on();
    if ((hero.health <= 0) && ((hero.state == 0) || (hero.state == 2))) {
        hero_change_state_marcadia(0x39, 1);
        goto end;
    }
    if (hero_attack_start() != 0) {
        goto end;
    }
    if ((hero_enter_water() != 0) || (hero_leave_water() != 0) || (hero_glove_throw_check() != 0)) {
        goto end;
    }
    if (((hero_pad->pressed & 0x10) || (hero_pad->menu_pressed & 0x10)) && (hero.item_slots[0].unk_3C != 2)
        && (message_slots[0] == 0) && (quick_select_pause[0] == 0) && (game_mode_frames >= 8) && (hero.state != 0x58)) {
        if (((hero.no_firing == 0) || (hero.body_kind == 1) || (hero.item_unlock_timer != 0))
            && ((hero.item_select_blocked == 0) || (hero.body_kind == 1) || (*(s16 *)&hero.item_unlock_timer != 0))
            ) {
            switch (hero.body_kind) {
            case 0:
            case 3:
                if (hero.quick_switch_tapped != 0) {
                    hero.quick_select_delay = 0x16;
                } else {
                    hero.quick_select_delay = 0xC;
                }
                front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
                hud_health_show(0x12C);
                hud_bolts_show(0x96);
                break;
            case 1:
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                break;
            }
        }
    }
    hero_quick_switch_button();
    hero_quick_switch();
    if ((hero.pos.z < level_death_height) && (hero.ground_clearance > 2.0f) && (hero.body_kind != 2)
        && (hero.state != 0x79)) {
        hero_change_state_marcadia(0x79, 1);
        goto end;
    }
    switch (hero.state) {
    case 0x0:
    {
        s32 cur;
        struct Moby *obj;
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            goto end;
        }
        hero_clear_queued_sequence();
        if (hero.unk_2877 != 0) {
            hero_change_state_marcadia(0x87, 1);
            goto end;
        }
        {
        s32 one = 1;
        hero.lockon_strafe_back = 0;
        if (hero.item_slots[3].state == 2) {
            obj = hero.item_slots[3].moby;
            if ((obj != NULL) && (obj->anim_flags & 2) && (obj->cur_seq != one)) {
                moby_anim_blend((u8 *)obj, one, 0, 6);
            }
            obj = hero.item_slots[3].moby2;
            if ((obj != NULL) && (obj->anim_flags & 2) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 6);
            }
        }
        }
        if ((hero_joint_springs[3].angles.z > 0.61086524f) || (hero_joint_springs[3].angles.y > 0.43633232f)) {
            obj = hero.item_slots[3].moby;
            if ((obj != NULL) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 0xA);
            }
            obj = hero.item_slots[3].moby2;
            if ((obj != NULL) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 0xA);
            }
        }
        cur = hero_sequence_passthrough(ratchet_moby->cur_seq);
        if ((cur == hero_idle_anim(0)) && (hero.item_slots[0].item != 0x12)) {
            if (hero_fidget_pick(&fidget_index) != 0) {
                struct HeroTransitionsAquatosRec *rec;
                hero.fidget_cooldown = 0x64;
                hero.unk_27F8 = fidget_index;
                rec = (struct HeroTransitionsAquatosRec *)(hero_fidget_table + fidget_index * 0x70);
                rec->unk_60 = rec->unk_5C * 50.0f;
                if (rec->unk_44 != 0) {
                    hero_change_state_marcadia(0x3C, 1);
                } else {
                    hero_anim_set(rec->sequence, 0, 10.0f);
                }
            }
        } else if (hero.anim_flags & 2) {
            s32 keep = 0;
            if ((hero.firing != 0) && (hero.firing_held != 0) && ((hero.body_moby->cur_seq == hero.rest_sequence) || (hero.fire_layers != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                hero.firing = 0;
                if (hero_idle_anim(0) == 0x4A) {
                    hero_anim_set(hero_idle_anim(0), 0, 15.0f);
                } else {
                    hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                }
            }
        }
        if (hero.state_timer >= 9) {
            struct Hero *o2 = (struct Hero *)hero.item_slots[3].moby2;
            if ((o2 != NULL) && (o2->unk_10[51] == 1) && (timer_tick(&hero.clank_fidget_delay) != 0) && (hero_joint_springs[3].angles.z < 0.55850536f) && (hero_joint_springs[3].angles.y < 0.34906584f) && (hero.item_slots[3].state == 2)) {
                hero.clank_fidget_delay = rand_int(0x5C, 0xE1);
                clank_fidget();
            }
        }
        if ((hero.firing != 0) && (hero.anim_changing == 0) && (hero.firing_held != 0) && (hero.gun_points_up == 0)
            && ((camera_setting[0] != 1) || (fabs_asm(hero.look_cam_pitch) < 0.17453292f))) {
            s32 idx = hero_item_in_slot(0);
            if (idx != hero.unk_2834) {
                hero_fire_stop();
            } else {
                s32 a = ((struct WeaponRow *)weapon_table_marcadia)[item_weapon_rows[idx]].fire_anim;
                if (hero.body_moby->cur_seq != a) {
                    if (hero.fire_layers != 0) {
                        hero.fire_layers_fade = 1;
                    }
                    hero.rest_sequence = a;
                    hero_anim_set(a, 0, -4.0f);
                }
            }
        }
        hero_stick_move(0, 1.0f);
        if ((hero.on_no_jump_ground != 0) && (hero.frames_off_any == 0)) {
            hero_change_state_marcadia(0x7B, 1);
            goto end;
        }
        if ((hero.air_frames >= 4) && (hero.ground_clearance > 0.4f)) {
            if ((hero.prev_state != 8) || (hero.state_timer >= 0xC)) {
                hero_change_state_marcadia(6, 1);
                goto end;
            }
            break;
        }
        if (hero.land_lockout != 0) {
            break;
        }
        {
            s32 ok = 1;
            if ((hero.prev_state == 1) || (hero.prev_state == 0x1D)) {
                if (hero.state_timer <= 3) {
                    ok = 0;
                }
            }
            if (ok && (hero.gravity_boots_on != 1)) {
                if (hero_walk_jump((hero.walk_jump_window != 0) ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if ((hero.gravity_boots_on == 1) && (gravity_cylinder_mode == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
            hero_change_state_marcadia(0x73, 1);
            goto end;
        }
        if ((hero_pad->held & pad_button_for(8, 0)) && (hero.ground_frames != 0)) {
            if ((hero.body_moby->cur_seq != 0x1A) || !(hero.anim_frame < 108.0f)) {
                hero_change_state_marcadia(4, 1);
                goto end;
            }
        }
        {
            s32 go = 1;
            s32 turned;
            if (((hero.prev_state == 1) || (hero.prev_state == 0x1D)) && (hero.state_timer < 0x14) && (hero.gravity_boots_on != 1)) {
                hero_stick_move(0, 1.0f);
                if ((angle_between(hero.move_angle, camera_transform_marcadia->yaw) > 1.2217305f) && (vec_distance(&hero.pos, camera_transform_marcadia) < 2.5f)) {
                    go = 0;
                }
            }
            turned = hero_strafe_off_camera(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((turned != 0) || (hero.stick_mag > 0.22f)) {
                s32 side = hero.ground_sound_class;
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_marcadia(2, 1);
                goto end;
            }
        }
        break;
    }
    case 0x3C:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if ((hero.air_frames != 0) || (hero_pad->held & pad_button_for(0x40, 0)) || (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_marcadia(0x3D, 1);
            break;
        }
        hero_stick_move_tilt_scaled();
        if (hero.speed_target > 0.0f) {
            hero_change_state_marcadia(0x3D, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_show_back_mobys();
            hero_change_state_marcadia(0, 1);
        }
        break;

    case 0x3D:
        if (hero.state_timer < 8) {
            break;
        }
        hero_show_back_mobys();
        if (hero.air_frames != 0) {
            hero_change_state_marcadia(6, 1);
            break;
        }
        if (hero_walk_jump(6, 0) != 0) {
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_marcadia(4, 1);
            break;
        }
        hero_stick_move_tilt_scaled();
        if (hero.speed_target > 0.0f) {
            hero_change_state_marcadia(2, 1);
            break;
        }
        hero_change_state_marcadia(0, 1);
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
        if ((hero.anim_flags & 2) || (hero.anim_done != 0)) {
            if (hero.death_timer != 0) {
                hero.anim_done = 1;
                *(s32 *)&hero.anim_rate = 0;
                timer_tick_short(&hero.death_timer);
                return;
            }
            if ((hero.state == 0xA0) && (hero.state_timer < 0x44)) {
                return;
            }
            hero_death_done();
            return;
        }
        if (timer_tick(hero.unk_23C) == 2) {
            hero_death_done();
        }
        break;
    case 0x32:
    case 0x34:
    {
        u32 st = hero.state;
        if (st == 0x32) {
            f32 h;
            hero.anim_rate = hero.speed * 12.5f;
            if (hero.anim_rate < 0.25f) {
                hero.anim_rate = 0.25f;
            }
            if (hero.anim_rate > 0.75f) {
                hero.anim_rate = 0.75f;
            }
            if ((hero.state == st) && !(hero_pad->held & 0xC0) && ((h = hero.anim_frame) > 9.0f) && (h < 19.0f) && (hero.substate != 1) && (hero.stick_mag < 0.1f) && (hero.speed < 0.040000003f)) {
                hero_change_state_marcadia(0x33, 1);
                break;
            }
        }
        if ((hero.pack_moves_locked == 0) && (hero_pad->held & 0xA)) {
            if ((hero.state == 0x32) && (hero.state_timer >= 0x12)) {
                hero_change_state_marcadia(0x34, 1);
                break;
            }
        } else if (hero.state == 0x34) {
            if (hero.stick_mag > 0.5f) {
                hero_change_state_marcadia(0x32, 1);
                break;
            }
        }
        if (hero.state == 0x34) {
            s32 pad = hero_pad->held;
            if (!(pad & 0xC0) && (hero.substate != 1) && (hero.stick_mag < 0.7f) && !(pad & 0xA)) {
                hero_change_state_marcadia(0x33, 1);
            }
        }
        break;
    }

    case 0x33:
    {
        s32 pad;
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq != 0x37)) {
            hero_anim_set(0x37, 0, 9.0f);
        }
        if ((hero.stick_mag > 0.2f) || ((pad = hero_pad->held) & 0xC0) || ((hero.pack_moves_locked == 0) && (pad & 0xA))) {
            if (hero.pack_moves_locked != 0) {
                hero_change_state_marcadia(0x32, 1);
            } else if (hero_pad->held & 0xA) {
                hero_change_state_marcadia(0x34, 1);
            } else {
                hero_change_state_marcadia(0x32, 1);
            }
        }
        break;
    }

    case 0x36:
        if ((hero.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (hero.state_timer >= 9)) {
            hero_change_state_marcadia(0x12, 1);
            break;
        }
        hero.item_select_blocked = 1;
        if ((hero.no_dive_timer == 0) && (hero.body_moby->pclass->sequences[54] != 0)) {
            if ((pad_pressed_within(0x80, 6, 0, 0) != 0) || ((hero.pack_moves_locked == 0) && (pad_pressed_within(0xA, 6, 0, 0) != 0))) {
                if (hero.pack_moves_locked != 0) {
                    hero_change_state_marcadia(0x32, 1);
                } else if (hero_pad->held & 0xA) {
                    hero_change_state_marcadia(0x34, 1);
                } else {
                    hero_change_state_marcadia(0x32, 1);
                }
                break;
            }
        }
        if ((hero.wading != 0) && (hero.water_depth < 0.4f) && (hero_change_state_marcadia(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 15.0f);
        }
        if ((hero.stick_mag > 0.2f) && (hero.state_timer >= 9)) {
            hero_change_state_marcadia(0x35, 1);
        }
        break;

    case 0x35:
        if ((hero.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_marcadia(0x12, 1);
            break;
        }
        if ((hero.no_dive_timer == 0) && (hero.body_moby->pclass->sequences[54] != 0) && (pad_pressed_within(0x80, 6, 0, 0) != 0)) {
            if (hero.pack_moves_locked != 0) {
                hero_change_state_marcadia(0x32, 1);
            } else if (hero_pad->held & 0xA) {
                hero_change_state_marcadia(0x34, 1);
            } else {
                hero_change_state_marcadia(0x32, 1);
            }
            break;
        }
        if ((hero.stick_mag < 0.1f) && (hero.speed == 0.0f) && (hero.surface_still_timer == 0)) {
            hero_change_state_marcadia(0x36, 1);
        }
        break;

    case 0x78:
        if (hero.health <= 0) {
            hero_change_state_marcadia(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 15.0f);
        } else if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0x33, 1);
        } else if (hero.state_timer >= 0x2B) {
            hero_change_state_marcadia(0x33, 0);
        }
        break;
    case 0x77:
        if (hero.health <= 0) {
            hero_change_state_marcadia(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 15.0f);
        } else if (hero.state_timer >= 0x2B) {
            hero_change_state_marcadia(0x36, 0);
        }
        break;
    case 0x1:
    {
        struct Hero *p;
        s32 ok;
        s32 late;
        s32 anim;
        if ((hero.body_kind == 0) && ((hero.firing_held == 0) || (hero.look_cam_ready != 0))) {
            if (hero_pad->held & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                s32 a = hero_idle_anim(1);
                if (hero.body_moby->cur_seq != a) {
                    hero_anim_set(a, 0, 7.0f);
                }
            }
        }
        p = (struct Hero *)hero.item_slots[0].moby;
        ok = 1;
        if ((p != NULL) && (moby_is_wrench((u8 *)p) != 0)) {
            if ((p->unk_10[16] != 0) && (hero_camera_allowed() == 0)) {
                ok = 0;
            }
        }
        late = 0;
        if (hero.look_cam_ready == 0) {
            late = hero.state_timer >= 0x1A;
        }
        if ((!(hero_pad->held & pad_button_for(4, 0)) && ok) || late) {
            if (hero.body_kind != 0) {
                hero_change_to_idle(0);
            } else if (hero_pad->held & pad_button_for(8, 0)) {
                hero_change_state_marcadia(4, 1);
            } else {
                hero_change_state_marcadia(0, 0);
                anim = hero_idle_anim(1);
                if (hero.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
        }
        break;
    }

    case 0x2F:
        if (!(hero_pad->held & hero.item_slots[0].fire_button) && (hero.idle_anim_delay == 0)) {
            if (hero.body_moby->cur_seq == 0x31) {
                hero_change_state_marcadia(0, 0);
            } else {
                hero_change_state_marcadia(0, 1);
            }
        }
        break;

    case 0x14:
    {
        struct HeroTransitionsAquatosRec *rec;
        s32 frames;
        if (hero.state == 0x14) {
            s32 n = (s32)(hero_ticks_to_land(60.0f, 0.052f, -1.0f));
            f32 c00 = hero.unk_BE0;
            s32 top = 0x1A;
            if (c00 == 0.0f) {
                hero.anim_rate = 0.33f;
            } else if ((c00 != 0.0f) && (hero.air_frames != 0) && (n != 0) && (((f32)top - hero.anim_frame) > 1.0f)) {
                hero_anim_rate_to_frame((f32)top, (f32)n, 0.5f, -1.0f);
                if ((hero.ground_clearance < 0.7f) && (hero.anim_rate < 0.75f)) {
                    hero.anim_rate = 0.75f;
                }
            } else if ((hero.air_frames == 0) && (hero.anim_frame < (f32)top)) {
                hero.anim_rate = 2.0f;
            } else {
                hero.anim_rate = 1.0f;
            }
        }
        rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia[hero.attack_record];
        frames = ((s32)(hero.anim_frame) - rec->unk_0C) * 2;
        if ((f32)(rec)->unk_14 < hero.anim_frame) {
            if (hero.anim_changing != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), frames, 0, 0) != 0) {
                if (!(hero_pad->held & pad_button_for(8, 0))) {
                    hero_change_state_marcadia(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if ((hero.anim_changing == 0) && ((f32)(rec)->unk_18 < hero.anim_frame)) {
            hero_change_state_marcadia(0, 0);
        }
        break;
    }

    case 0x13:
    case 0x15:
    {
        struct HeroTransitionsAquatosRec *rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia[hero.attack_record];
        s32 frames = ((s32)(hero.anim_frame) - rec->unk_0C) * 2;
        u32 st = hero.state;
        s32 lim;
        f32 h;
        if (st == 0x15) {
            frames = 7;
        }
        if ((f32)(rec)->unk_14 < hero.anim_frame) {
            if (hero.anim_changing != 0) {
                goto tail13;
            }
            if ((st != 0x15) || (hero.gravity_boots_on != 1)) {
                if (pad_pressed_within(pad_button_for(0x40, 0), frames, 0, 0) != 0) {
                    if (!(hero_pad->held & pad_button_for(8, 0))) {
                        hero_change_state_marcadia(7, 1);
                        break;
                    }
                    if (hero_crouch_jump() != 0) {
                        break;
                    }
                }
            }
        }
        if (hero.anim_changing != 0) {
            goto tail13;
        }
        if (hero.anim_frame > 34.0f) {
            if (hero.stick_mag > 0.9f) {
                hero_change_state_marcadia(2, 0);
                if (hero.state == 2) {
                    hero_anim_set(3, hero_walk_start_keyframes[hero.substate], 11.0f);
                }
                break;
            }
        }
        if (hero.anim_changing != 0) {
            goto tail13;
        }
        lim = rec->unk_18;
        h = hero.anim_frame;
        if ((f32)lim < h) {
            if (hero.stick_mag > 0.8f) {
                hero_change_state_marcadia(2, 1);
                break;
            }
            if (((f32)(lim + 5) < h) || (hero.anim_flags & 2)) {
                hero_change_state_marcadia(0, 0);
            }
            break;
        }
    tail13:
        if (hero.state == 0x15) {
            if ((hero.item_slots[0].item != 9) && (hero.item_slots[0].item != 0x7F)) {
                hero_change_state_marcadia(0, 1);
                break;
            }
            if ((hero.state == 0x15) && (hero.state_timer >= 0x54) && (hero.queued_anim_frame < 0x1A)) {
                hero_anim_jump_next_step(2);
                hero.queued_anim_frame = 0x1A;
            }
        }
        break;
    }

    case 0x88:
        if (hero.anim_frame > 37.0f) {
            if (hero.anim_changing != 0) {
                goto tail88;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
                if (!(hero_pad->held & pad_button_for(8, 0))) {
                    hero_change_state_marcadia(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if (hero.anim_changing != 0) {
            goto tail88;
        }
        if (hero.anim_frame > 37.0f) {
            hero_change_state_marcadia(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, 12.0f);
            break;
        }
    tail88:
        if ((hero.state == 0x15) && (hero.state_timer >= 0x54) && (hero.queued_anim_frame < 0x1A)) {
            hero_anim_jump_next_step(2);
            hero.queued_anim_frame = 0x1A;
        }
        break;
    case 0x7C:
        if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 turned;
        u32 st;
        if ((hero.run_start_blending != 0) && ((ratchet_moby->anim_time > 0.9f) || (ratchet_moby->prev_seq != 0xFF))) {
            hero.run_start_blending = 0;
        }
        if ((hero.on_no_jump_ground != 0) && (hero.frames_off_any == 0)) {
            hero_change_state_marcadia(0x7B, 1);
            break;
        }
        if ((hero.air_frames >= 6) && ((hero.prev_state_type != 0x12) || (hero.wading == 0)) && (hero.ground_clearance > 1.35f) && (hero_ground_ahead() == 0)) {
            hero_change_state_marcadia(6, 1);
            break;
        }
        n = 7;
        if (hero.walk_jump_window != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), n, 0, 0) != 0) && ((hero.air_frames < 7) || (hero.ground_clearance < 0.5f) || (hero.stuck_frames != 0))) {
            hero_stick_move(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if ((hero.stick_mag > 0.85f) && (hero.lockon_strafing == 0) && ((hero.look_cam_mode != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                hero_change_state_marcadia(9, 1);
            } else {
                hero_change_state_marcadia(7, 1);
            }
            break;
        }
        if (hero.air_frames != 0) {
            break;
        }
        if (((hero.strafe_flag_wade == 0) || ((hero.speed_own_b < 0.040000003f) && (hero.ground_slope < 0.08726646f))) && (hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_marcadia(4, 1);
            break;
        }
        turned = hero_strafe_off_camera(0.034906585f);
        st = hero.state;
        if (st == 2) {
            if (((hero.stick_mag < 0.17f) || (hero.land_lockout != 0)) && (turned == 0) && ((hero.release_flag == 0) || (fabs_asm(hero.turn_left) < 0.017453292f))) {
                s32 anim;
                if (hero_skid_exit() != 0) {
                    break;
                }
                if (hero_change_state_marcadia(0, 0) != 0) {
                    vec_clamp_length(&hero.momentum, 0.030000001f);
                    if (hero.speed > 0.030000001f) {
                        hero.speed = 0.030000001f;
                    }
                    anim = hero_idle_anim(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 12.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim();
            }
        }
        if ((hero.gravity_boots_on == 0) && (hero.item_slots[1].item == 0xD) && (hero.saved_item_1 != 0)) {
            hero.restore_item_1 = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if (hero.gravity_boots_on != 0) {
            flag = 1;
        }
        if (!(hero_pad->held & pad_button_for(8, 0))) {
            if (hero.state_timer >= 0x33) {
                flag = one;
            }
        }
        if (hero.firing != 0) {
            flag = one;
        }
        if (flag != 0) {
            if (hero.saved_item_1 != 0) {
                hero.restore_item_1 = one;
            }
            hero_play_sound(9, 0);
            hero.land_lockout = 0x19;
            hero_change_state_marcadia(3, 0);
            hero_anim_set(6, 4, 9.0f);
        } else if (hero.unk_984 != 0) {
            hero_change_state_marcadia(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
        } else {
            if (hero.wall_hit != 0) {
                f32 a = vec_length(&hero.vel);
                if (a < vec_length(&hero.intended_vel) * 0.75f) {
                    hero_change_state_marcadia(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(NULL, 1.0f, 1.25f) != 0) {
                    hero_change_state_marcadia(0x7C, 1);
                    break;
                }
            }
            *(s128 *)velocity = 0;
            velocity[0] = -0.10000001f;
            moby_point_position(hero.body_moby, 0x16, (s8 *)point);
            moby_point_position(hero.body_moby, 0x17, (s8 *)other_point);
            particle_spawn_jet(hero.body_moby, point, velocity, hero_jet_particle_config_marcadia, 1);
            particle_spawn_jet(hero.body_moby, point, velocity, hero_jet_second_particle_config_marcadia, 1);
            particle_spawn_jet(hero.body_moby, other_point, velocity, hero_jet_particle_config_marcadia, 1);
            particle_spawn_jet(hero.body_moby, other_point, velocity, hero_jet_second_particle_config_marcadia, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity != 0) {
            if (vec_distance(&hero.pos, hero.vidcomic_goal) < 0.4f) {
                if (hero.speed_own_a < 0.054000005f) {
                    hero_change_state_marcadia(0x68, 1);
                } else if ((hero.body_kind != 0) && (hero.speed_own_a >= 0.054000005f)) {
                    hero_change_state_marcadia(0x67, 1);
                }
                break;
            }
        } else if (vec_distance_xy(&hero.pos, hero.vidcomic_goal) < 0.3f) {
            if ((hero.speed_own_a < 0.054000005f) && (angle_between(hero.rot.z, hero.pose_target_yaw) < 0.034906585f)) {
                hero_change_state_marcadia(0x68, 1);
            } else if ((hero.body_kind != 0) && (hero.speed_own_a >= 0.054000005f)) {
                hero_change_state_marcadia(0x67, 1);
            }
            break;
        }
        hero_walk_anim();
        break;
    case 0x67:
        if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0x66, 1);
        }
        break;
    case 0x68:
    {
        if ((hero.anim_flags & 2) || (hero.pose_target_quick != 0)) {
            hero_change_state_marcadia(0, 1);
        }
        if (level_custom_gravity != 0) {
            if (vec_distance(&hero.pos, hero.vidcomic_goal) > 0.4f) {
                hero_change_state_marcadia(0x66, 1);
            }
        } else if (vec_distance_xy(&hero.pos, hero.vidcomic_goal) > 0.3f) {
            hero_change_state_marcadia(0x66, 1);
        }
        break;
    }
    case 0x6A:
        if ((hero.sink_jump_count < 3) && ((hero.sink_jump_count * 6 + 8) < hero.state_timer) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &press_age, 0) != 0)) {
            hero_change_state_marcadia(0x6B, 1);
        }
        if (!(hero.pos.z < (hero.quicksand_height - 1.2f)) && (hero.state_timer < 0x8F)) {
            break;
        }
        hero_death_done();
        return;
    case 0x7D:
        if (!(hero.pos.z < (hero.quicksand_height - 1.2f)) && (hero.state_timer < 0x7E)) {
            break;
        }
        hero_death_done();
        return;
    case 0x72:
        if ((f32)hero_melee_attacks_marcadia[hero.attack_record].unk_18 < hero.anim_frame) {
            hero_change_state_marcadia(0, 1);
        }
        break;
    case 0x3:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if ((hero.land_lockout == 0) && (hero_pad->pressed & pad_button_for(0x40, 0))) {
            hero_change_state_marcadia(7, 1);
            break;
        }
        if ((hero.land_lockout == 0) && (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_marcadia(4, 1);
            break;
        }
        if ((hero.air_frames >= 8) && (hero.ground_clearance > 0.3f)) {
            hero_change_state_marcadia(6, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0, 1);
            break;
        }
        if (!(hero.stick_mag > 0.2f) || (hero.land_lockout != 0)) {
            break;
        }
        if (hero_idle_anim(0) != 0x4A) {
            if (hero.speed == 0.0f) {
                hero_change_state_marcadia(0, 0);
                break;
            }
        } else if ((hero.anim_frame > 10.0f) && (hero_change_state_marcadia(0, 0) != 0)) {
            hero_anim_set(hero_idle_anim(0), 0, 14.0f);
        }
        if (hero.stick_mag > 0.5f) {
            hero_change_state_marcadia(2, 1);
        }
        break;

    case 0x4:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if ((hero.state_timer >= 0xA) && !(hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_marcadia(0, 0);
            hero_anim_set(hero_idle_anim(0), 0, -2.0f);
            break;
        }
        if (hero.on_no_jump_ground != 0) {
            if (hero.frames_off_any == 0) {
                hero_change_state_marcadia(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xC, 0, 0) != 0) && (hero.item_slots[0].thrown == 0) && (hero.item_slots[0].item == 9)) {
            hero_change_state_marcadia(0x15, 1);
        }
        if (hero.air_frames >= 8) {
            if ((hero.prev_state != 8) || (hero.state_timer >= 0xC)) {
                hero_change_state_marcadia(6, 1);
            }
        }
        break;

    case 0x8F:
        if (hero.item_slots[0].item != 0xB) {
            hero_change_state_marcadia(0, 1);
            break;
        }
        if (hero.unk_A9C != 0) {
            if (hero.second_target != NULL) {
                moby_set_triggered(hero.second_target, 1);
            }
            hero_change_state_marcadia(0x90, 1);
        }
        break;
    case 0x90:
        if (hero.state_timer >= 0x4C) {
            hero_change_state_marcadia(0, 1);
        }
        break;
    case 0x23:
        if (hero.item_slots[0].item != 0xB) {
            hero_change_state_marcadia(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        hero_anim_rate_to_frame(10.0f, hero.target_arrival_frames, 0.5f, -1.0f);
        if ((hero.target_arrival_frames < 18.0f) && (hero.target_arrival_frames < 25.0f)) {
            hero_anim_set(0xA, 0, 13.0f);
        }
        go = 0;
        if (!(hero_pad->held & hero.item_slots[0].fire_button)) {
            if (hero.target_arrival_frames > 21.0f) {
                hero.swingshot_released = 1;
            }
            go = 1;
        }
        if ((hero.substate == 1) && (hero.grapple_pull_speed < 0.080000006f)) {
            go = 1;
        }
        if (go != 0) {
            hero.speed = hero.grapple_pull_speed;
            if (hero.speed > 0.14000002f) {
                hero.speed = 0.14000002f;
            }
            if (hero.ground_clearance < 0.3f) {
                hero_change_state_marcadia(0, 0);
                hero_anim_set(hero_idle_anim(0), 0, 25.0f);
                break;
            }
            if (hero.body_moby->cur_seq == 0xA) {
                hero_change_state_marcadia(6, 0);
            } else {
                hero_change_state_marcadia(6, 0);
                hero_anim_set(0xA, 0, 14.0f);
            }
            hero.fall_stickless_decel = 0.0168000013f;
            hero.fall_gravity = 0.0116000008f;
            hero.camera_request = 0;
        }
        break;
    }

    case 0x25:
        if (!(hero_pad->held & hero.item_slots[0].fire_button)) {
            hero.speed = hero.grapple_pull_speed;
            if (hero.speed > 0.140000015f) {
                hero.speed = 0.140000015f;
            }
            if (hero.ground_clearance < 0.4f) {
                hero_change_state_marcadia(0, 1);
            } else {
                hero_change_state_marcadia(6, 1);
                hero.camera_request = 0;
            }
        }
        break;

    case 0x2B:
        if (!(hero_pad->held & hero.item_slots[0].fire_button)) {
            s32 t = hero.state_timer;
            if (t >= 9) {
                if (t < 0x21) {
                    hero.swingshot_released = 1;
                }
                hero_change_state_marcadia(0x2C, 1);
                hero.fall_stickless_decel = 0.00280000013f;
                hero.fall_gravity = 0.0108000003f;
            }
        }
        break;

    case 0x17:
        if (hero.anim_frame > 12.0f) {
            hero_change_state_marcadia(0x18, 0);
        }
        break;

    case 0x18:
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq == 0x20)) {
            hero_anim_set(0x21, 0, 4.0f);
        }
        hero_stick_move(0, 1.0f);
        if (hero_detect_ledge((s8 *)&hero.pos, (s8 *)&hero.rot, NULL) == 0) {
            hero_change_state_marcadia(6, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) || (hero_pad->pressed & pad_button_for(8, 0))) {
            hero_change_state_marcadia(6, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_marcadia(0x1B, 1);
            break;
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, 1.57079637f)) < 0.785398185f) {
                *(s128 *)point = *(vu0_q *)&hero.pos;
                point[0] += fast_cos(angle_add(hero.rot.z, 1.57079637f)) * 0.3f;
                point[1] += fast_sin(angle_add(hero.rot.z, 1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point, (s8 *)&hero.rot, NULL) != 0) {
                    hero_change_state_marcadia(0x19, 1);
                }
                break;
            }
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, -1.57079637f)) < 0.785398185f) {
                *(s128 *)point = *(vu0_q *)&hero.pos;
                point[0] += fast_cos(angle_add(hero.rot.z, -1.57079637f)) * 0.3f;
                point[1] += fast_sin(angle_add(hero.rot.z, -1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)point, (s8 *)&hero.rot, NULL) != 0) {
                    hero_change_state_marcadia(0x1A, 1);
                }
            }
        }
        break;

    case 0x19:
    case 0x1A:
    {
        f32 side;
        *(s128 *)point = *(vu0_q *)&hero.pos;
        side = 1.57079637f;
        if (hero.state == 0x1A) {
            side = -1.57079637f;
        }
        point[0] += fast_cos(angle_add(hero.rot.z, side)) * 0.3f;
        point[1] += fast_sin(angle_add(hero.rot.z, side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((hero.stick_mag < 0.5f) || (angle_between(hero.move_angle, angle_add(hero.rot.z, side)) > 0.785398185f) || (hero_detect_ledge((s8 *)point, (s8 *)&hero.rot, NULL) == 0)) {
            if (hero.anim_flags & 2) {
                hero_change_state_marcadia(0x18, 1);
                break;
            }
        }
        if ((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) {
            hero_change_state_marcadia(6, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x1B, 1);
        }
        break;
    }

    case 0x7B:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_marcadia(6, 1);
            } else {
                hero_change_state_marcadia(0, 1);
            }
        }
        break;
    case 0x6:
    case 0x2C:
        if ((hero.substate == 0) && ((hero.state_timer >= 0xF) || (hero.ground_clearance > 1.75f))) {
            hero_anim_set(0xB, 0, 13.0f);
            hero.substate = 1;
            if (hero.state == 0x2C) {
                hero.camera_request = 7;
            } else {
                hero.camera_request = 0;
            }
        }
        if (hero.air_frames == 0) {
            hero_footstep_with_delayed_entry();
            if (hero.vel.z < -0.180000007f) {
                hero.vel.z = -0.180000007f;
            }
            if (hero.intended_vel.z < -0.180000007f) {
                hero.intended_vel.z = -0.180000007f;
            }
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = hero.ground_moby == 0;
                if (hero.state_timer >= 0x4B) {
                    if (hero_change_state_marcadia(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 5.0f);
                    }
                    if (low != 0) {
                        hero.land_lockout = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (hero.substate == one) {
                    if (hero_change_state_marcadia(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(&hero.momentum, &hero.momentum, 0.0f);
                    vec_clamp_length((f32 *)&hero.momentum, 0.140000015f);
                    hero.land_lockout = 6;
                    if (hero.prev_state == 0x2C) {
                        hero.land_lockout = 8;
                    }
                    if ((low != 0) && (hero.state_timer >= 0x2B)) {
                        hero.land_lockout = 0xF;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((hero.stick_mag > 0.5f) && (hero.land_lockout == 0)) {
                    hero_change_state_marcadia(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (hero.speed_own_b > 0.0600000024f) {
                    if (hero_change_state_marcadia(3, 0) != 0) {
                        hero_anim_set(6, 0, 10.0f);
                        vec_clamp_length((f32 *)&hero.momentum, 0.154000014f);
                    }
                } else {
                    hero_change_state_marcadia(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (hero.health > 0) {
            if ((hero_pad->held & pad_button_for(0x40, 0)) && (heli_pack_owned[0] != 0) && (hero_item_in_slot(3) != 4) && (hero.pack_moves_locked == 0) && (hero.land_lockout == 0) && (hero.ground_clearance > 0.6f)) {
                hero_change_state_marcadia(8, 1);
                break;
            }
            if ((hero.stuck_frames >= 0x22) && (hero_walk_jump((hero.walk_jump_window != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if (hero.ledge_found != 0) {
                hero_change_state_marcadia(0x17, 1);
                break;
            }
        }
        break;

    case 0x79:
        if (hero.state_timer < 0x65) {
            break;
        }
        hero_death_done();
        return;
    case 0xB0:
        if (hero.ground_clearance < 3.0f) {
            hero_change_state_marcadia(8, 1);
            goto end;
        }
        break;
    case 0x8:
        if ((hero.wall_window != 0) && (hero.state_timer < 7)) {
            s32 prev = hero.prev_state;
            s32 ok = 0;
            if ((prev == 7) || (prev == 9) || (prev == 0xE) || (prev == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_marcadia(0x11, 1);
            }
            break;
        }
        if ((hero.state_timer >= 0x1A) && (hero.unk_22C == 0) && !(hero_pad->held & pad_button_for(0x40, 0)) && !(hero_pad->menu_held & pad_button_for(0x40, 0))) {
            hero_change_state_marcadia(6, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_marcadia(0x17, 1);
            break;
        }
        if ((hero.air_frames != 0) && !(hero.ground_clearance < 0.4f)) {
            break;
        }
        if (hero.state_timer < 8) {
            hero.walk_jump_window = 0xA - hero.state_timer;
        }
        hero_stick_move(0, 1.0f);
        if ((hero.prev_state == 0x10) && (hero.state_timer < 3)) {
            if (hero_change_state_marcadia(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                hero.land_lockout = 0x1C;
            }
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_marcadia(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_tunables[0] < hero.speed_target) && (angle_between(hero.move_angle, hero.rot.z) < 1.5707964f)) {
            if ((hero.strafe_flag_wade != 0) || (hero.wading != 0)) {
                hero_change_state_marcadia(2, 1);
                break;
            }
            hero_change_state_marcadia(2, 0);
            if (hero.state == 2) {
                hero.substate = 1;
                hero_anim_set(4, 2, 7.0f);
                hero.run_start_blending = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_tunables[0] < hero.speed_target) {
            if ((hero.strafe_flag_wade != 0) || (hero.wading != 0)) {
                hero_change_state_marcadia(2, 1);
                break;
            }
            hero_change_state_marcadia(2, 0);
            if (hero.state == 2) {
                hero.substate = 1;
                hero_anim_set(4, hero_walk_seq4_start_keyframe_marcadia, 10.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero.air_frames == 0) {
            if (hero_change_state_marcadia(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_marcadia(0, 0) != 0) {
            hero_anim_set(7, 0x17, 7.0f);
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
        if (hero.can_chain_flip != 0) {
            s32 n = hero_flip_window();
            if ((n > 0) && ((hero.state_timer < n) || (hero.landed_frames != 0)) && (hero.ground_frames != 0)) {
                if ((hero.state != 0xB) || (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
                    s32 go = 1;
                    if ((hero.state == 0x1B) || (hero.landed_frames != 0)) {
                        if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if (hero.state == 0xB) {
                        if (hero.landed_frames == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (pad_pressed_within(0x1F000, 4, 0, 0) != 0) && (hero_pad->held & pad_button_for(8, 0))) {
                        hero_change_state_marcadia(0xB, 1);
                        break;
                    }
                }
            }
        }
        if ((hero.state == 0x1B) && (hero.state_timer >= 0xC) && (hero.wall_height > 1.3f)) {
            hero.no_hold = 0;
            hero.no_firing = 0;
        }
        if ((hero.state_timer < 2) && (pad_pressed_within(pad_button_for(8, 0), 2, 0, 0) != 0) && ((sa = hero.state) != 0x10) && (sa != 0xA) && (sa != 0x12) && (sa != 0x38) && (sa != 0x11) && (sa != 0xE) && (sa != 0x6B)) {
            if ((hero_item_in_slot(3) == 2) && (heli_pack_owned[0] != 0) && (hero.pack_moves_locked == 0) && (hero.forward_speed > 0.0180000011f)) {
                hero_change_state_marcadia(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (hero.pack_moves_locked == 0) && (hero.forward_speed > 0.0180000011f) && (hero.thruster_wait == 0)) {
                hero_change_state_marcadia(0x10, 1);
            }
        }
        if (hero.jump_max_frames < hero.state_timer) {
            if (hero.landed_frames == 0) {
                hero_change_state_marcadia(6, 1);
                break;
            }
        } else if ((hero.landed_frames == 0) && ((hero.state == 0xA) || (hero.state == 0x10)) && (hero.wall_height < 0.9f) && (hero.wall_hit != 0) && (vec_length(&hero.intended_vel) > 0.140000015f)) {
            f32 a = vec_length(&hero.vel);
            if ((a < vec_length(&hero.intended_vel) * 0.5f) && (hero.ledge_found == 0) && (hero.ground_clearance < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_marcadia(0x7C, 1);
                break;
            }
        }
        near = 0;
        if ((hero.state == 0xE) && (hero.anim_frame < 35.0f)) {
            near = 1;
        }
        lo = hero.jump_push_frames;
        now = hero.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            if (hero.velocity_keys_active != 0) {
                f32 left = (f32)(hero.velocity_keys_start_frame - now);
                if (left > 0.0f) {
                    hero_anim_rate_to_frame(hero.keyed_move_target_frame, left, hero.jump_anim_retime_scale, -1.0f);
                }
            } else if (hero.state != 0xE) {
                hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks, hero.air_gravity);
                hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks, hero.jump_anim_retime_scale, -1.0f);
                if (hero.anim_rate > 1.5f) {
                    hero.anim_rate = 1.5f;
                }
            }
            break;
        }
        if ((hero.velocity_keys_active != 0) && (now >= hero.velocity_keys_start_frame) && (now < hero.velocity_keys_end_frame)) {
            f32 left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, left, hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        if (hero.in_water_frames == 1) {
            hero_play_sound(0xC, 0);
            hero_water_splash(3, 0x18, 1);
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0) && (near == 0)) {
                hero_footstep_with_delayed_entry();
                hero.landed_frames = 1;
                hero.unk_285F = 0;
                if ((hero.stick_mag < 0.2f) && (hero.speed > 0.050000004f)) {
                    hero.speed = 0.050000004f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = (s32)(hero.jump_land_key) + 2;
                    if (hero.anim_frame < hero.jump_land_frame - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough(ratchet_moby->cur_seq), k, 6.0f);
                    }
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            s32 cur;
            if ((s32)(ratchet_moby)->cur_key < (s32)(hero.jump_land_key)) {
                if ((hero.state == 0xE) && (hero.anim_frame < 37.0f)) {
                    approach_float((&hero.anim_rate), 1.0f, 0.216000021f);
                } else {
                    hero.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f));
                    hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, 0.288000017f);
                }
                if (near == 0) {
                    s32 k = (s32)(hero.jump_land_key) + 2;
                    if (hero.anim_rate > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough(ratchet_moby->cur_seq), k, (f32)(hero.frames_to_land + 3));
                    }
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            cur = hero.state;
            if ((cur == 9) && ((hero.jump_land_frame - hero.anim_frame) > 6.0f) && ((hero_sequence_passthrough(ratchet_moby->prev_seq) == 8) || (hero_sequence_passthrough(ratchet_moby->prev_seq) == cur)) && (ratchet_moby->prev_seq == ratchet_moby->cur_seq) && (hero.speed_target < hero_walk_speed_tunables[3] * 0.0200000014f * 0.1f) && (hero.speed_own_b < 0.050000004f)) {
                f32 rate = 7.0f / hero.anim_rate;
                s32 at;
                if (rate > 8.0f) {
                    rate = 8.0f;
                }
                at = (s32)(hero.anim_frame) + 4;
                hero_anim_set(7, at / 2, rate);
                hero.state = 7;
            }
            {
                s32 a = (s32)(hero.anim_frame);
                if (a == (s32)(hero.jump_land_frame)) {
                    *(s32 *)&hero.anim_rate = 0;
                }
            }
        }
        if (hero.landed_frames != 0) {
            if (hero.state == 0xA) {
                if (hero_change_state_marcadia(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale(&hero.momentum, &hero.momentum, 0.8f);
                }
                break;
            }
            if ((hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (hero.air_frames < 7)) {
                if (((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero.stick_mag > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_marcadia(0xB, 1);
                } else if (!(hero.speed_target > hero_walk_speed_tunables[0])) {
                    hero_change_state_marcadia(7, 1);
                } else if (angle_between(hero.move_angle, hero.rot.z) < 1.04719758f) {
                    if (hero_walk_speed_tunables[3] * 0.0200000014f * 0.85f < hero.speed_own_b) {
                        hero_change_state_marcadia(9, 1);
                    } else {
                        hero_change_state_marcadia(7, 1);
                    }
                } else {
                    hero_change_state_marcadia(7, 1);
                }
                break;
            }
        }
        if ((hero.landed_frames >= 2) && (hero.state != 0xA)) {
            hero_stand_transitions();
        } else if ((hero.past_jump_apex != 0) && (hero.state_timer >= hero.fall_delay_frames) && (hero.ground_clearance > hero.fall_start_distance)) {
            hero_change_state_marcadia(6, 1);
        }
        if ((hero.state == 0x10) && (hero.state_timer >= 0x33) && (hero.ground_clearance > 1.5f)) {
            hero_change_state_marcadia(6, 1);
            break;
        }
        {
            u32 s = hero.state;
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((hero.wall_window != 0) && (hero.landed_frames == 0) && (ok != 0) && ((hero.state != 0x11) || (hero.state_timer >= 0x16)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &press_age_2, 0) != 0) && (press_age_2 < hero.state_timer)) {
                hero_change_state_marcadia(0x11, 1);
                break;
            }
        }
        if (((hero.state == 0xA) || (hero.state == 0x10)) && (hero.state_timer >= 0x16) && (hero.on_no_walk_moby != 0)) {
            hero.glide_min_frames = 0x11;
        }
        sc = hero.state;
        lim = 0x11;
        if (sc == 0x10) {
            lim = 7;
        }
        if ((sc == 0xE) && (hero.ground_clearance > 4.0f)) {
            if ((hero.past_jump_apex == 0) && (hero.anim_rate < 1.3f)) {
                approach_float((&hero.anim_rate), 1.3f, 0.120000005f);
            }
            lim = 0xE;
            hero.glide_min_frames = lim;
        }
        frames = hero.state_timer - 4;
        if (frames <= 1) {
            frames = 2;
        }
        if (frames >= 0x1A) {
            frames = 0x19;
        }
        if (!(*(long *)&hero.boost_jump_speed & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(pad_button_for(0x40, 0), frames, 0, 0) != 0) || (hero.state == 0xE) || (hero.state == 0xF) || (hero.state == 0xD)) {
                if ((hero.state != 0xE) && (hero.firing == 0) && ((hero.on_no_jump_ground == 0) || !(hero.ground_clearance < 0.4f)) && (hero.can_double_jump != 0) && (hero.state_timer >= 0xD) && ((hero.past_jump_apex == 0) || ((hero.ground_clearance > 0.7f) && (fabs_asm(hero_up_component((s8 *)&hero.intended_vel)) < 0.116000012f)))) {
                    hero_change_state_marcadia(0xE, 1);
                } else if ((heli_pack_owned[0] != 0) && (hero_item_in_slot(3) != 4) && (hero.pack_moves_locked == 0) && (hero_pad->held & pad_button_for(0x40, 0)) && (lim < hero.state_timer) && (hero.glide_min_frames < hero.state_timer)) {
                    f32 need = 0.6f;
                    if ((hero.state == 9) || (hero.state == 7)) {
                        need = 1.0f;
                    }
                    if (hero.state == 0xE) {
                        need = 1.5f;
                    }
                    if (need < hero.ground_clearance) {
                        hero_change_state_marcadia(8, 1);
                    }
                }
            }
        }
        if ((hero.ledge_found != 0) && (hero.state != 0xB)) {
            hero_change_state_marcadia(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (hero.state_timer >= 0x22) {
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x39, 1);
            } else {
                hero_change_state_marcadia(0, 1);
            }
        }
        break;
    case 0x16:
        if ((hero.anim_frame > 12.5f) && (hero.unk_2877 == 0) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            if (hero.prev_state == 0xB0) {
                if (hero.health <= 0) {
                    hero_change_state_marcadia(0x79, 1);
                } else {
                    hero_change_state_marcadia(0xB0, 0);
                    hero_anim_set(0x7A, 0, 9.0f);
                }
            } else {
                hero_change_state_marcadia(6, 1);
            }
            break;
        }
        if (hero.state_timer >= 0x17) {
            if (hero.health <= 0) {
                if (hero.prev_state == 0xB0) {
                    hero_change_state_marcadia(0x79, 1);
                } else {
                    hero_change_state_marcadia(0x39, 1);
                }
            } else if (hero.unk_2877 != 0) {
                hero_change_state_marcadia(0x87, 1);
            } else if (hero.prev_state == 0xB0) {
                hero_change_state_marcadia(0xB0, 1);
            } else {
                hero_change_state_marcadia(0, 0);
            }
        }
        break;
    case 0x91:
        if (hero.anim_flags & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((hero.state_timer >= 0x2B) && (hero.land_lockout == 0)) {
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x39, 1);
            } else if (hero_change_state_marcadia(0, 0) != 0) {
                hero_anim_set(hero_idle_anim(0), 0, 11.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 s = hero.unk_28A8;
        if (s >= 0x24) {
            hero_anim_set(0x12, 0, 8.0f);
            break;
        }
        if ((s == 0) && (hero.anim_flags & 2)) {
            if (hero.body_moby->cur_seq != hero_idle_anim(0)) {
                hero_anim_set(hero_idle_anim(0), 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 7.0f);
            }
        }
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_marcadia(0x4E, 1);
            break;
        }
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if (hero.air_frames != 0) {
            hero_change_state_marcadia(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x4D, 1);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((hero.stick_mag > 0.2f) && (hero.speed_target > 0.0f)) {
            hero_change_state_marcadia(0x40, 1);
            break;
        }
        if ((hero.unk_28A8 == 0) && (hero.body_moby->cur_seq == 0x12)) {
            hero_anim_set(hero_idle_anim(0), 0, 10.0f);
        }
        break;
    }
    case 0x4D:
    {
        struct HeroTransitionsAquatosRec *rec;
        s32 frames;
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_marcadia(0x4E, 1);
            break;
        }
        rec = (struct HeroTransitionsAquatosRec *)&hero_melee_attacks_marcadia[hero.attack_record];
        if (hero.anim_changing == 0) {
            if ((f32)(rec)->unk_18 < hero.anim_frame) {
                hero_change_state_marcadia(0x3F, 0);
            }
            if ((hero.anim_changing == 0) && ((f32)(rec)->unk_10 <= hero.anim_frame)) {
                s32 n = (s32)hero.anim_frame - rec->unk_0C;
                if (n <= 0) {
                    n = 1;
                }
                if (n >= 0xD) {
                    n = 0xC;
                }
                if (pad_pressed_within(0x80, n, 0, 0) != 0) {
                    hero_change_state_marcadia(0x4D, 1);
                }
            }
        }
        frames = ((s32)hero.anim_frame - rec->unk_0C) * 2;
        if (((f32)(rec)->unk_14 < hero.anim_frame) && (hero.anim_changing == 0) && (pad_pressed_within(pad_button_for(0x40, 0), frames, 0, 0) != 0)) {
            hero_change_state_marcadia(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 lo = hero.jump_push_frames;
        s32 now = hero.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_2, hero.air_gravity);
            hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_2, hero.jump_anim_retime_scale, 0.36f);
            break;
        }
        if ((hero.velocity_keys_active != 0) && (now >= hero.velocity_keys_start_frame) && (now < hero.velocity_keys_end_frame)) {
            f32 left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, left, hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0)) {
                s32 k = (s32)(hero.jump_land_key) + 3;
                hero.landed_frames = 1;
                if (hero.anim_frame < hero.jump_land_frame) {
                    hero_anim_set(ratchet_moby->cur_seq, k, 5.0f);
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            if ((s32)(ratchet_moby)->cur_key < (s32)(hero.jump_land_key)) {
                s32 k;
                hero.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f));
                hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, -1.0f);
                k = (s32)(hero.jump_land_key) + 1;
                if (hero.anim_rate > 1.8f) {
                    hero_anim_set(ratchet_moby->cur_seq, k, (f32)(hero.frames_to_land + 2));
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            {
                s32 a = (s32)(hero.anim_frame);
                if (a == (s32)(hero.jump_land_frame)) {
                    *(s32 *)&hero.anim_rate = 0;
                }
            }
        }
        if ((hero.landed_frames != 0) && (hero.land_lockout == 0) && (hero.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (hero.air_frames < 3)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia(0x45, 1);
            break;
        }
        if (hero.landed_frames >= 2) {
            hero.camera_request = 0;
            hero_stick_move(0, 1.0f);
            if ((hero.speed_target > hero_walk_speed_tunables[0]) && (hero.stick_mag > 0.5f) && (hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (angle_between(hero.move_angle, hero.rot.z) < 1.57079637f)) {
                hero_change_state_marcadia(0x40, 1);
            } else if (hero.landed_frames >= 0xB) {
                hero_change_state_marcadia(0x3F, 1);
            }
        }
        if ((hero.ground_clearance > 2.0f) && (hero.past_jump_apex != 0) && (hero.state_timer >= 0x22)) {
            hero_change_state_marcadia(0x41, 1);
            break;
        }
        if ((hero.past_jump_apex != 0) && (hero.ground_clearance < 0.2f) && (pad_pressed_within(0x80, 4, 0, 0) != 0)) {
            hero_change_state_marcadia(0x4D, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_marcadia(0x46, 1);
            break;
        }
        if (hero.state == 0x48) {
            break;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (hero.ground_clearance > 0.55f)) {
            hero_change_state_marcadia(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((hero.state_timer >= 0x1A) && !(hero_pad->held & pad_button_for(0x40, 0))) {
            hero_change_state_marcadia(0x41, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_marcadia(0x46, 1);
            break;
        }
        if ((hero.air_frames != 0) && !((hero.pos.z - hero.ground_z) < 0.0f)) {
            break;
        }
        if (hero.state_timer < 8) {
            hero.walk_jump_window = 0xA - (u16)hero.state_timer;
        }
        if (hero.stick_mag > 0.3f) {
            hero_change_state_marcadia(0x40, 1);
            break;
        }
        if (hero.air_frames == 0) {
            hero_change_state_marcadia(0x3F, 1);
        }
        break;
    case 0x4F:
        if (hero.anim_frame > 23.0f) {
            hero_change_state_marcadia(0x3F, 0);
            hero_anim_set(0x21, 7, 4.0f);
        }
        break;
    case 0x41:
        if (hero.air_frames == 0) {
            if (hero.vel.z < -0.180000007f) {
                hero.vel.z = -0.180000007f;
            }
            if (hero.intended_vel.z < -0.180000007f) {
                hero.intended_vel.z = -0.180000007f;
            }
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x43, 1);
            } else if ((hero.stick_mag > 0.5f) && (hero.land_lockout == 0)) {
                hero_change_state_marcadia(0x40, 1);
            } else {
                hero_change_state_marcadia(0x3F, 1);
            }
            break;
        }
        if (hero.health <= 0) {
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_marcadia(0x46, 1);
            break;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (hero.ground_clearance > 0.6f)) {
            hero_change_state_marcadia(0x4B, 1);
        }
        break;
    case 0x44:
        if ((hero.intended_vel.z < 0.0f) && (hero.ground_frames != 0)) {
            hero_change_state_marcadia(0x3F, 1);
        }
        break;
    case 0x4E:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_marcadia(0x41, 1);
            } else {
                hero_change_state_marcadia(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 spd;
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_marcadia(0x4E, 1);
            break;
        }
        if ((hero.anim_changing == 0) && (hero.speed_own_a < 0.0330000035f) && (hero.body_moby->cur_seq != 0x19)) {
            struct Moby *h = (struct Moby *)hero.body_moby;
            struct MobyClass *t = (struct MobyClass *)h->pclass;
            s32 n = t->sequences[25]->frame_count;
            hero_anim_set(0x19, (h->cur_key * n / ((struct MobySequence *)t->sequences[26])->frame_count + 1) % n, 7.0f);
        } else if ((hero.anim_changing == 0) && (hero.speed_own_a > 0.0396000072f) && (hero.body_moby->cur_seq != 0x1A)) {
            struct Moby *h = (struct Moby *)hero.body_moby;
            struct MobyClass *t = (struct MobyClass *)h->pclass;
            s32 n = t->sequences[26]->frame_count;
            hero_anim_set(0x1A, (h->cur_key * n / ((struct MobySequence *)t->sequences[25])->frame_count + 7) % n, 7.0f);
        }
        spd = hero.speed_own_a;
        if (hero.skid != 0) {
            spd = 0.0660000071f;
        }
        if (hero.body_moby->cur_seq == 0x19) {
            hero.anim_rate = spd * 75.0f;
        } else if (hero.body_moby->cur_seq == 0x1A) {
            hero.anim_rate = spd * 16.666666f;
        }
        if (hero.anim_rate < 0.569999993f) {
            hero.anim_rate = 0.569999993f;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x4D, 1);
            break;
        }
        if ((hero.air_frames >= 4) && ((hero.ground_clearance > 0.8f) || (hero.ground_slope > 0.87266463f))) {
            hero_change_state_marcadia(0x41, 1);
            break;
        }
        if ((hero.air_frames == 0) && (hero.stick_mag < 0.17f)) {
            hero_change_state_marcadia(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((hero.state_timer >= 0x1B) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            hero_change_state_marcadia(0x41, 1);
            break;
        }
        if (hero.state_timer >= 0x16) {
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x43, 1);
            } else {
                hero_change_state_marcadia(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move(0, 1.0f);
        *(s128 *)point = *(vu0_q *)&hero.pos;
        if (hero_detect_ledge((s8 *)point, (s8 *)&hero.rot, NULL) == 0) {
            hero_change_state_marcadia(0x41, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) || (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_marcadia(0x41, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x48, 1);
            break;
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, 1.57079637f)) < 0.785398185f) {
                *(s128 *)other_point = *(vu0_q *)&hero.pos;
                other_point[0] += fast_cos(angle_add(hero.rot.z, 1.57079637f)) * 0.3f;
                other_point[1] += fast_sin(angle_add(hero.rot.z, 1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)other_point, (s8 *)&hero.rot, NULL) != 0) {
                    hero_change_state_marcadia(0x49, 1);
                }
                break;
            }
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, -1.57079637f)) < 0.785398185f) {
                *(s128 *)other_point = *(vu0_q *)&hero.pos;
                other_point[0] += fast_cos(angle_add(hero.rot.z, -1.57079637f)) * 0.3f;
                other_point[1] += fast_sin(angle_add(hero.rot.z, -1.57079637f)) * 0.3f;
                if (hero_detect_ledge((s8 *)other_point, (s8 *)&hero.rot, NULL) != 0) {
                    hero_change_state_marcadia(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        *(s128 *)point = *(vu0_q *)&hero.pos;
        side = 1.57079637f;
        if (hero.state == 0x4A) {
            side = -1.57079637f;
        }
        point[0] += fast_cos(angle_add(hero.rot.z, side)) * 0.3f;
        point[1] += fast_sin(angle_add(hero.rot.z, side)) * 0.3f;
        hero_stick_move(0, 1.0f);
        if ((hero.stick_mag < 0.5f) || (angle_between(hero.move_angle, angle_add(hero.rot.z, side)) > 0.785398185f) || (hero_detect_ledge((s8 *)point, (s8 *)&hero.rot, NULL) == 0)) {
            if (hero.anim_flags & 2) {
                hero_change_state_marcadia(0x47, 1);
                break;
            }
        }
        if ((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) {
            hero_change_state_marcadia(0x41, 1);
            hero.no_grab_timer = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x48, 1);
        }
        break;
    }
    case 0x51:
        if (hero.anim_flags & 2) {
            if (hero.body_moby->cur_seq != 1) {
                hero_anim_set(1, 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 7.0f);
            }
        }
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0))) && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F)) && (camera_look_blocked(0) == 0)) {
            hero_change_state_marcadia(1, 1);
            break;
        }
        if (hero.air_frames != 0) {
            hero_change_state_marcadia(0x53, 1);
            break;
        }
        if (hero.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x54, 1);
            break;
        }
        if (hero_pad->pressed & 0x20) {
            hero_change_state_marcadia(0x59, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if (hero.guise_timer == 0) {
                hero.unk_2888 = 1;
                hero.guise_timer = 0x12;
                hero.scale_step = 1;
            }
            hero_item_switch(0);
            break;
        }
        hero_stick_move(0, 1.0f);
        if ((hero.stick_mag > 0.22f) && (hero.speed_target > 0.0f)) {
            hero_change_state_marcadia(0x52, 1);
        }
        break;
    case 0x57:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_marcadia(0x53, 1);
            } else {
                hero_change_state_marcadia(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((hero.state_timer >= 0x26) && !(hero_pad->held & 0x20)) {
            hero_change_state_marcadia(0x51, 0);
            hero_anim_set(1, 0, 17.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x54, 1);
        }
        break;
    case 0x58:
        hero.no_firing = 1;
        break;
    case 0x54:
    {
        s16 lo = hero.jump_push_frames;
        s32 now = hero.state_timer;
        if (!(lo < now)) {
            break;
        }
        if (now == lo + 1) {
            hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_3, hero.air_gravity);
            hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_3, hero.jump_anim_retime_scale, 0.36f);
            break;
        }
        if ((hero.velocity_keys_active != 0) && (now >= hero.velocity_keys_start_frame) && (now < hero.velocity_keys_end_frame)) {
            f32 left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, left, hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0)) {
                s32 k = (s32)(hero.jump_land_key) + 3;
                hero.landed_frames = 1;
                if (hero.anim_frame < hero.jump_land_frame) {
                    hero_anim_set(ratchet_moby->cur_seq, k, 5.0f);
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            if ((s32)(ratchet_moby)->cur_key < (s32)(hero.jump_land_key)) {
                s32 k;
                hero.frames_to_land = (s32)(hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f));
                hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, -1.0f);
                k = (s32)(hero.jump_land_key) + 1;
                if (hero.anim_rate > 1.8f) {
                    hero_anim_set(ratchet_moby->cur_seq, k, (f32)(hero.frames_to_land + 2));
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            {
                s32 a = (s32)(hero.anim_frame);
                if (a == (s32)(hero.jump_land_frame)) {
                    *(s32 *)&hero.anim_rate = 0;
                }
            }
        }
        if ((hero.landed_frames != 0) && (hero.land_lockout == 0) && (hero.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (hero.air_frames < 3)) {
            hero_stick_move(0, 1.0f);
            hero_change_state_marcadia(0x54, 1);
            break;
        }
        if (hero.landed_frames >= 2) {
            hero.camera_request = 0;
            hero_stick_move(0, 1.0f);
            if ((hero.speed_target > hero_walk_speed_tunables[0]) && (hero.stick_mag > 0.5f) && (hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (angle_between(hero.move_angle, hero.rot.z) < 1.57079637f)) {
                hero_change_state_marcadia(0x52, 1);
            } else if (hero.landed_frames >= 0xB) {
                hero_change_state_marcadia(0x51, 1);
            }
        }
        if ((hero.ground_clearance > 2.0f) && (hero.past_jump_apex != 0) && (hero.state_timer >= 0x22)) {
            hero_change_state_marcadia(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (hero.air_frames == 0) {
            if (hero.vel.z < -0.180000007f) {
                hero.vel.z = -0.180000007f;
            }
            if (hero.intended_vel.z < -0.180000007f) {
                hero.intended_vel.z = -0.180000007f;
            }
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x56, 1);
                break;
            }
            if ((hero.stick_mag > 0.5f) && (hero.state_timer < 0x21) && (hero.land_lockout == 0)) {
                hero_change_state_marcadia(0x52, 1);
                break;
            }
            hero_change_state_marcadia(0x51, 0);
            hero_anim_set(0x16, 0, -1.0f);
            hero.anim_rate = 0.35f;
            hero.land_lockout = 0x11;
        }
        break;
    case 0x52:
        hero.anim_rate = hero.speed_own_a * hero_disguise_anim_rate_scale;
        if (hero.anim_rate < 1.0f) {
            hero.anim_rate = 1.0f;
        }
        if ((hero.air_frames >= 4) && ((hero.ground_clearance > 0.8f) || (hero.ground_slope > 0.87266463f))) {
            hero_change_state_marcadia(0x53, 1);
            break;
        }
        if (hero.land_lockout != 0) {
            hero_change_state_marcadia(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_marcadia(0x54, 1);
            break;
        }
        if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
            if (hero.guise_timer == 0) {
                hero.unk_2888 = 1;
                hero.guise_timer = 0x12;
                hero.scale_step = 1;
            }
            hero_item_switch(0);
            break;
        }
        if (hero_pad->pressed & 0x20) {
            hero_change_state_marcadia(0x59, 1);
            break;
        }
        if ((hero.air_frames == 0) && (hero.stick_mag < 0.17f)) {
            hero_change_state_marcadia(0x51, 1);
        }
        break;
    case 0x55:
        if ((hero.state_timer >= 0x1B) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            hero_change_state_marcadia(0x53, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_change_state_marcadia(0x51, 1);
            break;
        }
        if (hero.state_timer >= 0x26) {
            if (hero.health <= 0) {
                hero_change_state_marcadia(0x56, 1);
            } else {
                hero_change_state_marcadia(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((hero.body_kind == 0) && ((hero.firing_held == 0) || (hero.look_cam_ready != 0))) {
            if (hero_pad->held & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                hero_anim_set(hero_idle_anim(1), 0, 7.0f);
            }
        }
        if (!(hero_pad->held & pad_button_for(4, 0))) {
            if (hero.state == 0x1D) {
                s32 anim;
                hero_change_state_marcadia(0, 0);
                anim = hero_idle_anim(1);
                if (hero.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
            D_001D60F8 = 0;
        }
        break;

    case 0x22:
        if (hero.anim_frame > 19.0f) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 9, 0, 0) != 0) {
                if (hero_pad->held & pad_button_for(8, 0)) {
                    hero_crouch_jump();
                    break;
                }
                hero_change_state_marcadia(7, 1);
                break;
            }
        }
        if (hero.anim_frame >= 21.0f) {
            hero_change_state_marcadia(0, 0);
        }
        break;

    default:
        break;
    }
end:
    if (entry_state_type != hero.state_type) {
        hero_sounds_stop();
    }
    previous_state = hero.prev_state;
    if (((previous_state == 0x3C) && (hero.state != 0x3D)) || ((previous_state == 0x3D) && (hero.prop_moby != 0))) {
        hero_show_back_mobys();
    }
    if (entry_substate != hero.substate) {
        hero.substate_frames = 0;
    }
    if (anim != ratchet_moby->cur_seq) {
        hero.anim_frames_played = 0;
    }
}
/* localdecomp:end func_L04_00513880 */
