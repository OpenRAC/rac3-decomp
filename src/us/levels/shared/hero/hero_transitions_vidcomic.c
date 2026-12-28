#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"

/*
 * NTSC-U version of `hero_transitions_vidcomic`: needs `hero_transitions_vidcomic_us` 2 in
 * config/levels/divs_nops.txt (one div.s, 2 nops before it).
 */
/* localdecomp:start func_L30_004D34B0 */
/* `hero_transitions_vidcomic_us` (the vid-comic levels, 7 places): the hero's per-frame state dispatcher,
 * `hero_transitions` plus the states 0x9A-0xAD; a member of the 0x110 dispatcher family (docs/contributing/large-function-families.md; rac2 twin
 * func_L20_002DEBE0). Hero fields are read through the `hero_us` array, which gives retail's
 * per-block `addiu $x,$s3,%lo(`hero_us`)`; the vector library's VU0 adds, quadword zero and
 * abs.s come from include/vu0.h, and qcopy is the library's plain quadword copy (its pointer
 * parameters are what keeps &v10 in a saved register across calls). `hero_position_us` (the hero's
 * position, +0x80) and `hero_walk_speed_tunables_vidcomic_us` are small-data symbols (docs/GLOBALS.md). The file needs
 * -mvu0-use-vf0-vf2 and @ps2as, and its div.s padding row (config/levels/divs_nops.txt). */
#include "vu0.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern struct Pad *hero_pad_us;
extern u8 item_weapon_rows_us[];
extern struct Hero hero_us;
extern u8 hero_position_us[] __attribute__((section(".sdata")));
extern u8 camera_setting_us[];
extern u8 D_00143A05[];
extern s32 D_L30_001D6740_004D34B0;
extern f32 D_L30_001DF3B0_004D34B0;
extern s32 message_slots_vidcomic_us __attribute__((section(".data")));
extern s32 D_L30_001DF2C8_004D34B0;
extern u8 hero_fidget_table_vidcomic_us[];
extern struct HeroJointSpring hero_joint_springs_vidcomic_us[];
extern u8 weapon_table_vidcomic_us[];
extern u8 D_L30_001E22C0_004D34B0[];
s32 timer_tick_us(void *);
f32 vec_distance_us(void *, void *);
f32 angle_between_us(f32 a0, f32 a1);
void front_hud_widget_set_us(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init_us(u8 *object);
void quick_select_ring_update_us(s8 *);
s32 quick_select_ring_draw_us(s8 *);
void func_003906E8(void *a0);
void func_00390730(u8 *object);
void clank_ring_draw_us();
void moby_anim_blend_us(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int_us(s32 a0, s32 a1);
s32 pad_button_for_us(s32, s32);
void hud_bolts_show_us(s32 argument);
void hud_health_show_us(s32 argument);
s32 camera_look_blocked(s32);
s32 pad_pressed_within(s32, s32, void *, s32);
s32 hero_l30_idle_sequence(s32 arg);
u32 hero_sequence_passthrough(u32 param_1);
void hero_footstep_sound(s32 kind, s32 side, s32 play_sound, s32 duration);
void hero_sounds_stop(void);
s32 hero_item_in_slot(s32 index);
void hero_fire_stop(void);
s32 hero_strafe_off_camera(f32 x);
void hero_stick_move_vidcomic(s32, f32);
s32 hero_glove_throw_check_us(void);
s32 hero_attack_start_us(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_show_back_mobys(void);
s32 hero_fidget_pick_us(s32 *selected);
void hero_lock_on_us(void);
void hero_quick_switch_button_us(void);
void hero_quick_switch_us(void);
void clank_fidget_us(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
s32 hero_pad_button_for(s32);
s32 hero_handle_hit_vidcomic_us(s32);
s32 hero_change_state_vidcomic_us(s32, s32);
void timer_tick_short_us(void *);
void hero_death_done_us(void);
s32 moby_is_wrench(u8 *);
s32 hero_camera_allowed(void);
void hero_change_to_idle_vidcomic(s32);
void hero_walk_target_us(void);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
s32 hero_crouch_jump_us(void);
void hero_anim_jump_next_step_us(s32 value);
extern struct HeroAttackRow hero_attack_rows_vidcomic_us[];
extern s32 hero_walk_start_keyframes_us[2];
__asm__(".extern D_L30_001DBD00, 8");
s32 hero_ground_ahead_us(void);
f32 vec_length_xy_us(void *);
s32 hero_skid_exit_us(void);
void hero_walk_anim_us(void);
void vec_clamp_length_us(f32 *, f32);
s32 hero_play_sound(s32 index, s32 flags);
f32 vec_length_us(void *);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
void moby_point_position_us(s8 *a0, s32 a1, s8 *a2);
void *particle_spawn_jet(s8 *object, void *position, f32 *velocity, s32 *config, s32 flag);
f32 vec_distance_xy_us(void *, void *);
extern s32 hero_jet_puff_config_first_vidcomic_us[2];
__asm__(".extern D_L30_001DBB90, 8");
extern s32 hero_jet_puff_config_second_vidcomic_us[2];
__asm__(".extern D_L30_001DBBA0, 8");
extern s32 D_L30_001D673C_004D34B0;
extern u8 sound_slots_base_us[];
void sound_stop_us(s32 a0);
void moby_set_triggered(u8 *entity, s32 enabled);
void mat3_from_euler_vu0_us(f32 *, f32 *);
void vec_rotate_by_matrix_us(f32 *, f32 *, f32 *);
s32 coll_sphere_push(void *, s32, void *, f32);
f32 fast_cos_us(f32);
f32 fast_sin_us(f32);
s32 coll_line_us(void *, void *, s32, void *, s32);
void vec_set_length_us(void *, void *, f32);
f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
f32 jump_apex_height(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 angle_add_us(f32 a0, f32 a1);
s32 spline_advance(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
void vec_scale_us(void *, void *, f32);
s32 rail_nearest(s8 *, void **, vu0_q *, void *, void *, s32 *, void *, s32, s32);
s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
f32 hero_up_component(s8 *in);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
s32 anim_frame_crossed(f32);
extern s32 level_current_us;
void wrench_spark_burst_us(void *, s32);
s32 hero_detect_ledge_us(s8 *, s8 *, s8 *);
void hero_footstep_with_delayed_entry_us(void);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void hero_set_up_component(void *dst, void *src, f32 k);
extern u8 item_owned_us[];
extern f32 hero_walk_speed_threshold_vidcomic_us;
extern s32 hero_walk_start_keyframe_second_vidcomic_us;
s32 hero_flip_window_us(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_water_splash_us(s32 dust, s32 debris, s32 model);
f32 approach_float_us(f32 *value, f32 target, f32 step);
void hero_land_transitions_us(void);
extern f32 hero_walk_speed_tunables_vidcomic_us[2];
f32 rand_range_us(f32 a0, f32 a1);
void hero_item_switch_us(s32);
extern f32 hero_disguise_anim_rate_scale_vidcomic_us;
__asm__(".extern D_L30_001DBC10, 4");
extern u8 D_L30_001D60F8_004D34B0;


s32 hero_enter_water_us(void);
s32 hero_leave_water(void);

void vidcomic_update_aim_pose_us(void);
void moby_remove_us(void *);
s32 vidcomic_find_ledge_us(s8 *, s8 *, s8 *);
f32 fast_atan2_us(f32, f32);
void pad_history_clear(s32);
f32 raycast_down_height_us(void *, s32, s32, f32);
s32 vidcomic_wall_jump_ready_us(void);
s32 vidcomic_armed_sequence(s32);
s32 vidcomic_pick_fidget_us(s32 *);
void vidcomic_start_swing_us(void);
void vidcomic_melee_hit(void);
extern u8 vidcomic_fidget_slots_us[];
extern f32 D_L30_001E2248_004D34B0[];

static __inline__ void qcopy_4D7368(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* The hero's per-frame state dispatcher for the vid-comic levels: handles the shared hero states
 * plus states 0x9A-0xAD, reading hero fields through the `hero_us` array. */
void hero_transitions_vidcomic_us(void) {
    f32 v10[4] __attribute__((aligned(16)));
    f32 v20[4] __attribute__((aligned(16)));
    f32 v30[4] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    f32 v60[4] __attribute__((aligned(16)));
    s32 sp70;
    s32 frames6A;
    s32 sp74;
    f32 sp78;
    void *spline;
    s32 sp80;
    s32 sp84;
    s32 wrap;
    s32 ticks;
    s32 sp90;
    s32 sp94;
    s32 sp98;
    s32 sp9C;
    s32 spA0;
    s32 spA4;
    s32 spA8;
    struct Moby *cur;
    s32 state0;
    s32 sub0;
    s32 anim0;

    cur = hero_us.body_moby;
    state0 = hero_us.state_type;
    sub0 = hero_us.substate;
    anim0 = (cur->cur_seq);
    if (hero_us.giant_clank != 0) {
        hero_handle_hit_vidcomic_us(0);
    } else if (hero_handle_hit_vidcomic_us(1) != 0) {
        goto end;
    }
    hero_lock_on_us();
    if (hero_us.health <= 0) {
        if ((hero_us.state == 0) || (hero_us.state == 2)) {
            hero_change_state_vidcomic_us(0x39, 1);
            goto end;
        }
    }
    if (hero_attack_start_us() != 0) {
        goto end;
    }
    if (hero_enter_water_us() != 0) {
        goto end;
    }
    if (hero_leave_water() != 0) {
        goto end;
    }
    if (hero_glove_throw_check_us() != 0) {
        goto end;
    }
    if (((hero_pad_us->pressed & 0x10) || (hero_pad_us->menu_pressed & 0x10)) && (hero_us.item_slots[0].unk_3C != 2) && (message_slots_vidcomic_us == 0) && (D_00143A05[1] == 0) && (D_L30_001DF2C8_004D34B0 >= 8) && (hero_us.state != 0x58)) {
        if (((hero_us.no_firing == 0) || (hero_us.body_kind == 1) || (hero_us.item_unlock_timer != 0))
            && ((hero_us.item_select_blocked == 0) || (hero_us.body_kind == 1) || (FLD(&hero_us, s16, 0x1D2) != 0))) {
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
    if (hero_us.pos.z < D_L30_001DF3B0_004D34B0) {
        if ((hero_us.ground_clearance > 2.0f) && (hero_us.body_kind != 2) && (hero_us.state != 0x79)) {
            hero_change_state_vidcomic_us(0x79, 1);
            goto end;
        }
    }
    switch (hero_us.state) {
    case 0x0:
    {
        s32 notcrouch;
        s32 anim;
        struct Moby *obj;
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        hero_clear_queued_sequence();
        if (hero_us.unk_2877 != 0) {
            hero_change_state_vidcomic_us(0x87, 1);
            break;
        }
        notcrouch = hero_us.strafe_flag_wade == 0;
        {
        s32 one = 1;
        hero_us.lockon_strafe_back = 0;
        if (hero_us.item_slots[3].state == 2) {
            obj = hero_us.item_slots[3].moby;
            if ((obj != 0) && (obj->anim_flags & 2) && (obj->cur_seq != one)) {
                moby_anim_blend_us((u8 *)obj, one, 0, 7);
            }
            obj = hero_us.item_slots[3].moby2;
            if ((obj != 0) && (obj->anim_flags & 2) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 7);
            }
        }
        }
        if ((hero_joint_springs_vidcomic_us[3].angles.z > DEG_TO_RAD(35.0f)) || (hero_joint_springs_vidcomic_us[3].angles.y > DEG_TO_RAD(25.0f))) {
            obj = hero_us.item_slots[3].moby;
            if ((obj != 0) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 0xC);
            }
            obj = hero_us.item_slots[3].moby2;
            if ((obj != 0) && (obj->cur_seq != 1)) {
                moby_anim_blend_us((u8 *)obj, 1, 0, 0xC);
            }
        }
        anim = hero_sequence_passthrough((cur->cur_seq));
        if ((anim == hero_l30_idle_sequence(0)) && notcrouch && (hero_us.item_slots[0].item != 0x12)) {
            if (hero_fidget_pick_us(&sp70) != 0) {
                struct HeroTransitionsVidcomicRecord *rec;
                hero_us.unk_27F8 = sp70;
                hero_us.fidget_cooldown = 0x78;
                rec = hero_fidget_table_vidcomic_us + sp70 * 0x70;
                (rec->unk_60) = (rec->unk_5C) * 60.0f;
                if ((rec->unk_44) != 0) {
                    hero_change_state_vidcomic_us(0x3C, 1);
                } else {
                    hero_anim_set((rec->sequence), 0, 12.0f);
                }
            }
        } else if (hero_us.anim_flags & 2) {
            s32 keep = 0;
            if ((hero_us.firing != 0) && (hero_us.firing_held != 0) && ((hero_us.body_moby->cur_seq == hero_us.rest_sequence) || (hero_us.fire_layers != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                hero_us.firing = 0;
                if (hero_l30_idle_sequence(0) == 0x4A) {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f);
                } else {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                }
            }
        }
        if (hero_us.state_timer >= 11) {
            struct Hero *o2 = (struct Hero *)hero_us.item_slots[3].moby2;
            if ((o2 != 0) && (o2->unk_10[51] == 1) && (timer_tick_us(&hero_us.clank_fidget_delay) != 0) && (hero_joint_springs_vidcomic_us[3].angles.z < DEG_TO_RAD(32.0f)) && (hero_joint_springs_vidcomic_us[3].angles.y < DEG_TO_RAD(20.0f)) && (hero_us.item_slots[3].state == 2)) {
                hero_us.clank_fidget_delay = rand_int_us(0x6E, 0x10E);
                clank_fidget_us();
            }
        }
        if ((hero_us.firing != 0) && (hero_us.anim_changing == 0) && (hero_us.firing_held != 0) && (hero_us.gun_points_up == 0)
            && ((camera_setting_us[0] != 1) || (fabs_asm(hero_us.look_cam_pitch) < DEG_TO_RAD(10.0f)))) {
            s32 slot = hero_item_in_slot(0);
            if (slot != hero_us.unk_2834) {
                hero_fire_stop();
            } else {
                s32 want = ((struct WeaponRow *)weapon_table_vidcomic_us)[item_weapon_rows_us[slot]].fire_anim;
                if (hero_us.body_moby->cur_seq != want) {
                    if (hero_us.fire_layers != 0) {
                        hero_us.fire_layers_fade = 1;
                    }
                    hero_us.rest_sequence = want;
                    hero_anim_set(want, 0, -4.0f);
                }
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.on_no_jump_ground != 0) && (hero_us.frames_off_any == 0)) {
            hero_change_state_vidcomic_us(0x7B, 1);
            break;
        }
        if ((hero_us.air_frames >= 5) && (hero_us.ground_clearance > 0.4f)) {
            if ((hero_us.prev_state != 8) || (hero_us.state_timer >= 0xF)) {
                hero_change_state_vidcomic_us(6, 1);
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
        if ((hero_us.gravity_boots_on == 1) && (D_L30_001D6740_004D34B0 == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0x73, 1);
            break;
        }
        if ((hero_pad_us->held & pad_button_for_us(8, 0)) && (hero_us.ground_frames != 0)) {
            if ((hero_us.body_moby->cur_seq != 0x1A) || !(hero_us.anim_frame < 108.0f)) {
                hero_change_state_vidcomic_us(4, 1);
                break;
            }
        }
        if (hero_us.rail_found != 0) {
            hero_change_state_vidcomic_us(0x27, 1);
            break;
        }
        if ((hero_us.strafe_flag_wade != 0) && (hero_us.ground_slope > DEG_TO_RAD(5.0f))) {
            hero_change_state_vidcomic_us(0x2E, 1);
            break;
        }
        {
            s32 go = 1;
            s32 turned;
            if (((hero_us.prev_state == 1) || (hero_us.prev_state == 0x1D)) && (hero_us.state_timer < 0x18) && (hero_us.gravity_boots_on != 1)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if ((angle_between_us(hero_us.move_angle, ((struct CameraTransform *)D_L30_001E22C0_004D34B0)->yaw) > DEG_TO_RAD(70.0f)) && (vec_distance_us(&hero_us.pos, D_L30_001E22C0_004D34B0) < 2.5f)) {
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
                hero_change_state_vidcomic_us(2, 1);
            }
        }
        break;
    }
    case 0x3C:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if ((hero_us.air_frames != 0) || (hero_pad_us->held & pad_button_for_us(0x40, 0)) || (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_vidcomic_us(0x3D, 1);
            break;
        }
        hero_walk_target_us();
        if (hero_us.speed_target > 0.0f) {
            hero_change_state_vidcomic_us(0x3D, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_show_back_mobys();
            hero_change_state_vidcomic_us(0, 1);
        }
        break;
    case 0x3D:
        if (hero_us.state_timer < 9) {
            break;
        }
        hero_show_back_mobys();
        if (hero_us.air_frames != 0) {
            hero_change_state_vidcomic_us(6, 1);
            break;
        }
        if (hero_walk_jump(7, 0) != 0) {
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_vidcomic_us(4, 1);
            break;
        }
        hero_walk_target_us();
        if (hero_us.speed_target > 0.0f) {
            hero_change_state_vidcomic_us(2, 1);
            break;
        }
        hero_change_state_vidcomic_us(0, 1);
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
    case 0x81:
        if (hero_us.state_timer < 0xDD) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x50:
        if (hero_us.state_timer < 0xDD) {
            break;
        }
        hero_death_done_us();
        return;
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
            if ((hero_us.state == st) && !(hero_pad_us->held & 0xC0) && ((h = hero_us.anim_frame) > 9.0f) && (h < 19.0f) && (hero_us.substate != 1) && (hero_us.stick_mag < 0.1f) && (hero_us.speed < 0.033333335f)) {
                hero_change_state_vidcomic_us(0x33, 1);
                break;
            }
        }
        if ((hero_us.pack_moves_locked == 0) && (hero_pad_us->held & 0xA)) {
            if ((hero_us.state == 0x32) && (hero_us.state_timer >= 0x15)) {
                hero_change_state_vidcomic_us(0x34, 1);
                break;
            }
        } else if (hero_us.state == 0x34) {
            if (hero_us.stick_mag > 0.5f) {
                hero_change_state_vidcomic_us(0x32, 1);
                break;
            }
        }
        if (hero_us.state == 0x34) {
            s32 pad = hero_pad_us->held;
            if (!(pad & 0xC0) && (hero_us.substate != 1) && (hero_us.stick_mag < 0.7f) && !(pad & 0xA)) {
                hero_change_state_vidcomic_us(0x33, 1);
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
                hero_change_state_vidcomic_us(0x32, 1);
            } else if (hero_pad_us->held & 0xA) {
                hero_change_state_vidcomic_us(0x34, 1);
            } else {
                hero_change_state_vidcomic_us(0x32, 1);
            }
        }
        break;
    }
    case 0x36:
        if ((hero_us.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) && (hero_us.state_timer >= 11)) {
            hero_change_state_vidcomic_us(0x12, 1);
            break;
        }
        hero_us.item_select_blocked = 1;
        if ((hero_us.no_dive_timer == 0) && (hero_us.body_moby->pclass->sequences[54] != 0)) {
            if ((pad_pressed_within(0x80, 7, 0, 0) != 0) || ((hero_us.pack_moves_locked == 0) && (pad_pressed_within(0xA, 7, 0, 0) != 0))) {
                if (hero_us.pack_moves_locked != 0) {
                    hero_change_state_vidcomic_us(0x32, 1);
                } else if (hero_pad_us->held & 0xA) {
                    hero_change_state_vidcomic_us(0x34, 1);
                } else {
                    hero_change_state_vidcomic_us(0x32, 1);
                }
                break;
            }
        }
        if ((hero_us.wading != 0) && (hero_us.water_depth < 0.4f) && (hero_change_state_vidcomic_us(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f);
        }
        if ((hero_us.stick_mag > 0.2f) && (hero_us.state_timer >= 11)) {
            hero_change_state_vidcomic_us(0x35, 1);
        }
        break;
    case 0x35:
        if ((hero_us.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0x12, 1);
            break;
        }
        if ((hero_us.no_dive_timer == 0) && (hero_us.body_moby->pclass->sequences[54] != 0) && (pad_pressed_within(0x80, 7, 0, 0) != 0)) {
            if (hero_us.pack_moves_locked != 0) {
                hero_change_state_vidcomic_us(0x32, 1);
            } else if (hero_pad_us->held & 0xA) {
                hero_change_state_vidcomic_us(0x34, 1);
            } else {
                hero_change_state_vidcomic_us(0x32, 1);
            }
            break;
        }
        if ((hero_us.wading != 0) && (hero_us.water_depth < 0.7f)) {
            hero_change_state_vidcomic_us(0x75, 0);
            hero_anim_set((*(s32 *)&hero_us.body_moby->pclass->sequences[80] == 0) ? 3 : 0x50, 0, 17.0f);
            hero_us.intended_vel.z = 0;
            hero_us.vel.z = 0;
        }
        if ((hero_us.stick_mag < 0.1f) && (hero_us.speed == 0.0f) && (hero_us.surface_still_timer == 0)) {
            hero_change_state_vidcomic_us(0x36, 1);
        }
        break;
    case 0x78:
        if (hero_us.health <= 0) {
            hero_change_state_vidcomic_us(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 18.0f);
        } else if (hero_us.anim_flags & 2) {
            hero_change_state_vidcomic_us(0x33, 1);
        } else if (hero_us.state_timer >= 0x33) {
            hero_change_state_vidcomic_us(0x33, 0);
        }
        break;
    case 0x77:
        if (hero_us.health <= 0) {
            hero_change_state_vidcomic_us(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 18.0f);
        } else if (hero_us.state_timer >= 0x33) {
            hero_change_state_vidcomic_us(0x36, 0);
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
                s32 a = hero_l30_idle_sequence(1);
                if (hero_us.body_moby->cur_seq != a) {
                    hero_anim_set(a, 0, 8.0f);
                }
            }
        }
        p = (struct Hero *)hero_us.item_slots[0].moby;
        ok = 1;
        if ((p != 0) && (moby_is_wrench((u8 *)p) != 0)) {
            if (p->unk_10[16] != 0) {
                if (hero_camera_allowed() == 0) {
                    ok = 0;
                }
            }
        }
        late = 0;
        if (hero_us.look_cam_ready == 0) {
            late = hero_us.state_timer >= 0x1F;
        }
        if ((!(hero_pad_us->held & pad_button_for_us(4, 0)) && ok) || late) {
            if (hero_us.body_kind != 0) {
                hero_change_to_idle_vidcomic(0);
            } else if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                hero_change_state_vidcomic_us(4, 1);
            } else {
                hero_change_state_vidcomic_us(0, 0);
                anim = hero_l30_idle_sequence(1);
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
                hero_change_state_vidcomic_us(0, 0);
            } else {
                hero_change_state_vidcomic_us(0, 1);
            }
        }
        break;
    case 0x14:
    {
        struct HeroTransitionsVidcomicRecord *rec;
        s32 frames;
        if (hero_us.state == 0x14) {
            s32 n = hero_ticks_to_land(60.0f, 0.036111113f, -1.0f);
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
        rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows_vidcomic_us[hero_us.attack_record];
        frames = ((s32)hero_us.anim_frame - (rec->unk_0C)) * 2;
        if ((f32)(rec->unk_14) < hero_us.anim_frame) {
            if (hero_us.anim_changing != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0) {
                if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
                    hero_change_state_vidcomic_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if ((hero_us.anim_changing == 0) && ((f32)(rec->lim) < hero_us.anim_frame)) {
            hero_change_state_vidcomic_us(0, 0);
        }
        break;
    }
    case 0x13:
    case 0x15:
    {
        struct HeroTransitionsVidcomicRecord *rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows_vidcomic_us[hero_us.attack_record];
        s32 frames = ((s32)hero_us.anim_frame - (rec->unk_0C)) * 2;
        u32 st = hero_us.state;
        s32 lim;
        f32 h;
        if (st == 0x15) {
            frames = 8;
        }
        if ((f32)(rec->unk_14) < hero_us.anim_frame) {
            if (hero_us.anim_changing != 0) {
                goto tail13;
            }
            if ((st != 0x15) || (hero_us.gravity_boots_on != 1)) {
                if (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0) {
                    if (!(hero_pad_us->held & pad_button_for_us(8, 0))) {
                        hero_change_state_vidcomic_us(7, 1);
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
        if ((hero_us.anim_frame > 34.0f) && (hero_us.stick_mag > 0.9f)) {
            hero_change_state_vidcomic_us(2, 0);
            if (hero_us.state == 2) {
                hero_anim_set(3, hero_walk_start_keyframes_us[hero_us.substate], 13.0f);
            }
            break;
        }
        if (hero_us.anim_changing != 0) {
            goto tail13;
        }
        lim = (rec->lim);
        h = hero_us.anim_frame;
        if ((f32)lim < h) {
            if (hero_us.stick_mag > 0.8f) {
                hero_change_state_vidcomic_us(2, 1);
                break;
            }
            if ((f32)(lim + 5) < h) {
                hero_change_state_vidcomic_us(0, 0);
                break;
            }
            if (hero_us.anim_flags & 2) {
                hero_change_state_vidcomic_us(0, 0);
            }
            break;
        }
    tail13:
        if ((hero_us.state == 0x15) && (hero_us.item_slots[0].item != 9) && (hero_us.item_slots[0].item != 0x7F)) {
            hero_change_state_vidcomic_us(0, 1);
            break;
        }
        if ((hero_us.state == 0x15) && (hero_us.state_timer >= 0x65) && (hero_us.queued_anim_frame < 0x1A)) {
            hero_anim_jump_next_step_us(2);
            hero_us.queued_anim_frame = 0x1A;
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
                    hero_change_state_vidcomic_us(7, 1);
                    break;
                }
                if (hero_crouch_jump_us() != 0) {
                    break;
                }
            }
        }
        if ((hero_us.anim_changing == 0) && (hero_us.anim_frame > 37.0f)) {
            hero_change_state_vidcomic_us(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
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
            hero_change_state_vidcomic_us(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 turned;
        u32 st;
        if ((hero_us.run_start_blending != 0) && (((cur->anim_time) > 0.9f) || ((cur->prev_seq) != 0xFF))) {
            hero_us.run_start_blending = 0;
        }
        if ((hero_us.on_no_jump_ground != 0) && (hero_us.frames_off_any == 0)) {
            hero_change_state_vidcomic_us(0x7B, 1);
            break;
        }
        if ((hero_us.air_frames >= 7) && ((hero_us.prev_state_type != 0x12) || (hero_us.wading == 0)) && (hero_us.ground_clearance > 1.35f) && (hero_ground_ahead_us() == 0)) {
            hero_change_state_vidcomic_us(6, 1);
            break;
        }
        n = 9;
        if (hero_us.walk_jump_window != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for_us(0x40, 0), n, 0, 0) != 0) && ((hero_us.air_frames < 8) || (hero_us.ground_clearance < 0.5f) || (hero_us.stuck_frames != 0))) {
            hero_stick_move_vidcomic(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if (hero_us.stick_mag > 0.85f) {
                if ((hero_us.lockon_strafing == 0) && ((hero_us.look_cam_mode != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                    hero_change_state_vidcomic_us(9, 1);
                } else {
                    hero_change_state_vidcomic_us(7, 1);
                }
            } else {
                hero_change_state_vidcomic_us(7, 1);
            }
            break;
        }
        if (hero_us.air_frames != 0) {
            break;
        }
        if (((hero_us.strafe_flag_wade == 0) || ((hero_us.speed_own_b < 0.033333335f) && (hero_us.ground_slope < DEG_TO_RAD(5.0f))))
            && (hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_vidcomic_us(4, 1);
            break;
        }
        if ((hero_us.strafe_flag_wade != 0) && (hero_us.state == 0x2E)) {
            f32 speed = vec_length_xy_us(&hero_us.vel);
            s32 anim;
            if ((hero_us.stick_mag < 0.17f) && ((hero_us.body_moby->cur_seq == 0x32) || (hero_us.body_moby->cur_seq == 0x7B) || (((anim = hero_us.body_moby->cur_seq) == hero_l30_idle_sequence(0)) && (hero_us.ground_slope > DEG_TO_RAD(5.0f)))) && (hero_us.stick_idle_frames >= 9) && (hero_us.anim_changing == 0)) {
                hero_anim_set(0x54, 0, 14.0f);
            } else if ((hero_us.stick_mag > 0.3f) && (hero_us.body_moby->cur_seq != 0x32) && (hero_us.body_moby->cur_seq != 0x7B) && (hero_us.anim_changing == 0)) {
                if (((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero_us.lockon_strafe_back != 0)) {
                    hero_anim_set(0x7B, 0, 14.0f);
                } else {
                    hero_anim_set(0x32, 0, 14.0f);
                }
            } else if ((hero_us.body_moby->cur_seq == 0x54) && (hero_us.anim_changing == 0) && (hero_us.stick_mag < 0.17f) && (hero_us.ground_slope < DEG_TO_RAD(5.0f)) && (speed < 0.028333336f)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 20.0f);
            }
        }
        st = hero_us.state;
        if ((st == 2) || (st == 0x80)) {
            if (hero_us.strafe_flag_wade != 0) {
                hero_change_state_vidcomic_us(0x2E, 1);
            }
        } else if (st == 0x2E) {
            if (hero_us.strafe_flag_wade == 0) {
                hero_change_state_vidcomic_us(2, 1);
            }
        }
        if (hero_us.strafe_flag_wade != 0) {
            if (((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero_us.lockon_strafe_back != 0)) {
                if (hero_us.body_moby->cur_seq == 0x32) {
                    hero_anim_set(0x7B, 0, 9.0f);
                }
            } else {
                if (hero_us.body_moby->cur_seq == 0x7B) {
                    hero_anim_set(0x32, 0, 7.0f);
                }
            }
        }
        st = hero_us.state;
        if (st == 2) {
            if (hero_us.wading != 0) {
                hero_change_state_vidcomic_us(0x75, 1);
            }
        } else if (st == 0x75) {
            if (hero_us.wading == 0) {
                hero_change_state_vidcomic_us(2, 1);
            }
        }
        if (hero_us.rail_found != 0) {
            hero_change_state_vidcomic_us(0x27, 1);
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
                if (hero_change_state_vidcomic_us(0, 0) != 0) {
                    vec_clamp_length_us((f32 *)&hero_us.momentum, 0.025000002f);
                    if (hero_us.speed > 0.025000002f) {
                        hero_us.speed = 0.025000002f;
                    }
                    anim = hero_l30_idle_sequence(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 15.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim_us();
            }
        } else if (st == 0x2E) {
            if ((hero_pad_us->hands_off_stick != 0) && (vec_length_xy_us(&hero_us.intended_vel) < 0.0008333334f) && (hero_us.ground_slope < DEG_TO_RAD(5.0f)) && (hero_change_state_vidcomic_us(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
            }
            if (((cur->cur_seq) == 0x32) || ((cur->cur_seq) == 0x7B)) {
                hero_us.anim_rate = (1.0f - hero_us.unk_3E0) * 2.0f;
                if (hero_us.anim_rate > 1.7f) {
                    hero_us.anim_rate = 1.7f;
                }
                if (hero_us.anim_rate < 0.75f) {
                    hero_us.anim_rate = 0.75f;
                }
            } else if ((cur->cur_seq) == 0x54) {
                hero_us.anim_rate = hero_us.speed_own_a * 10.0f;
                if (hero_us.anim_rate > 1.1f) {
                    hero_us.anim_rate = 1.1f;
                }
                if (hero_us.anim_rate < 0.3f) {
                    hero_us.anim_rate = 0.3f;
                }
            }
        } else if (st == 0x75) {
            if ((hero_pad_us->hands_off_stick != 0) && (vec_length_xy_us(&hero_us.intended_vel) < 0.05333334f) && (hero_change_state_vidcomic_us(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
            }
            hero_us.anim_rate = hero_us.speed_own_a * 35.0f;
            if (hero_us.anim_rate < 0.6f) {
                hero_us.anim_rate = 0.6f;
            }
            if (hero_us.anim_rate > 1.05f) {
                hero_us.anim_rate = 1.05f;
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
            hero_change_state_vidcomic_us(3, 0);
            hero_anim_set(6, 4, 11.0f);
        } else if (hero_us.unk_984 != 0) {
            hero_change_state_vidcomic_us(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
        } else {
            if (hero_us.wall_hit != 0) {
                f32 a = vec_length_us(&hero_us.vel);
                if (a < vec_length_us(&hero_us.intended_vel) * 0.75f) {
                    hero_change_state_vidcomic_us(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(0, 1.0f, 1.25f) != 0) {
                    hero_change_state_vidcomic_us(0x7C, 1);
                    break;
                }
            }
            *(vu0_q *)v30 = 0;
            v30[0] = -0.083333336f;
            moby_point_position_us(hero_us.body_moby, 0x16, (s8 *)v10);
            moby_point_position_us(hero_us.body_moby, 0x17, (s8 *)v20);
            particle_spawn_jet(hero_us.body_moby, v10, v30, (s32 *)hero_jet_puff_config_first_vidcomic_us, 1);
            particle_spawn_jet(hero_us.body_moby, v10, v30, (s32 *)hero_jet_puff_config_second_vidcomic_us, 1);
            particle_spawn_jet(hero_us.body_moby, v20, v30, (s32 *)hero_jet_puff_config_first_vidcomic_us, 1);
            particle_spawn_jet(hero_us.body_moby, v20, v30, (s32 *)hero_jet_puff_config_second_vidcomic_us, 1);
        }
        break;
    }
    case 0x66:
        if (D_L30_001D673C_004D34B0 != 0) {
            if (vec_distance_us(&hero_us.pos, &hero_us.vidcomic_goal[0]) < 0.4f) {
                if (hero_us.speed_own_a < 0.045f) {
                    hero_change_state_vidcomic_us(0x68, 1);
                    break;
                }
                if ((hero_us.body_kind != 0) && (hero_us.speed_own_a >= 0.045f)) {
                    hero_change_state_vidcomic_us(0x67, 1);
                }
                break;
            }
        } else {
            if (vec_distance_xy_us(&hero_us.pos, &hero_us.vidcomic_goal[0]) < 0.3f) {
                if ((hero_us.speed_own_a < 0.045f) && (angle_between_us(hero_us.rot.z, hero_us.pose_target_yaw) < DEG_TO_RAD(2.0f))) {
                    hero_change_state_vidcomic_us(0x68, 1);
                    break;
                }
                if ((hero_us.body_kind != 0) && (hero_us.speed_own_a >= 0.045f)) {
                    hero_change_state_vidcomic_us(0x67, 1);
                }
                break;
            }
        }
        hero_walk_anim_us();
        break;
    case 0x67:
        if (hero_us.anim_flags & 2) {
            hero_change_state_vidcomic_us(0x66, 1);
        }
        break;
    case 0x68:
        if ((hero_us.anim_flags & 2) || (hero_us.pose_target_quick != 0)) {
            hero_change_state_vidcomic_us(0, 1);
        }
        if (D_L30_001D673C_004D34B0 != 0) {
            if (vec_distance_us(&hero_us.pos, &hero_us.vidcomic_goal[0]) > 0.4f) {
                hero_change_state_vidcomic_us(0x66, 1);
            }
        } else {
            if (vec_distance_xy_us(&hero_us.pos, &hero_us.vidcomic_goal[0]) > 0.3f) {
                hero_change_state_vidcomic_us(0x66, 1);
            }
        }
        break;
    case 0x6A:
    {
        s32 t = hero_us.sink_jump_count;
        if ((t < 3) && (((t * 7) + 10) < hero_us.state_timer) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, &frames6A, 0) != 0)) {
            hero_change_state_vidcomic_us(0x6B, 1);
        }
        if (hero_us.pos.z < (hero_us.quicksand_height - 1.2f)) {
            hero_death_done_us();
            return;
        }
        if (hero_us.state_timer < 0xAB) {
            break;
        }
        hero_death_done_us();
        return;
    }
    case 0x7D:
        if (hero_us.pos.z < (hero_us.quicksand_height - 1.2f)) {
            hero_death_done_us();
            return;
        }
        if (hero_us.state_timer < 0x97) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x7E:
        if (hero_us.pos.z < (hero_us.quicksand_height - 1.2f)) {
            hero_death_done_us();
            return;
        }
        if (hero_us.state_timer < 0x65) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x7F:
        if (hero_us.pos.z < (hero_us.quicksand_height - 0.8f)) {
            hero_death_done_us();
            return;
        }
        if (hero_us.state_timer < 0x97) {
            break;
        }
        hero_death_done_us();
        return;
    case 0x72:
        if ((f32)hero_attack_rows_vidcomic_us[hero_us.attack_record].end < hero_us.anim_frame) {
            hero_change_state_vidcomic_us(0, 1);
        }
        break;
    case 0x30:
        if (((hero_us.on_burning_ground == 0) && (hero_us.unk_200 == 0)) || (hero_us.ground_clearance > 1.0f)) {
            s32 slot = hero_us.unk_2794;
            if (slot != -1) {
                struct HeroPosition *ent = (struct HeroPosition *)(sound_slots_base_us + slot * 0x80);
                if ((ent->unk_DC == hero_us.body_moby) && (ent->unk_64[108] != 0)) {
                    sound_stop_us(slot);
                }
            }
            hero_us.unk_2794 = -1;
            if (hero_change_state_vidcomic_us(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
                hero_us.momentum = hero_us.carried;
            }
        }
        break;
    case 0x3:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if ((hero_us.land_lockout == 0) && (hero_pad_us->pressed & pad_button_for_us(0x40, 0))) {
            hero_change_state_vidcomic_us(7, 1);
            break;
        }
        if ((hero_us.land_lockout == 0) && (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_vidcomic_us(4, 1);
            break;
        }
        if ((hero_us.air_frames >= 9) && (hero_us.ground_clearance > 0.3f)) {
            hero_change_state_vidcomic_us(6, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_change_state_vidcomic_us(0, 1);
            break;
        }
        if (hero_us.rail_found != 0) {
            hero_change_state_vidcomic_us(0x27, 1);
            break;
        }
        if (((hero_us.stick_mag > 0.2f) == 0) || (hero_us.land_lockout != 0)) {
            break;
        }
        if (hero_l30_idle_sequence(0) != 0x4A) {
            if (hero_us.speed == 0.0f) {
                hero_change_state_vidcomic_us(0, 0);
                break;
            }
        } else if ((hero_us.anim_frame > 10.0f) && (hero_change_state_vidcomic_us(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
        }
        if (hero_us.stick_mag > 0.5f) {
            hero_change_state_vidcomic_us(2, 1);
        }
        break;
    case 0x4:
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if ((hero_us.state_timer >= 0xC) && !(hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_vidcomic_us(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
            break;
        }
        if (hero_us.on_no_jump_ground != 0) {
            if (hero_us.frames_off_any == 0) {
                hero_change_state_vidcomic_us(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump_us() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xF, 0, 0) != 0) && (hero_us.item_slots[0].thrown == 0) && (hero_us.item_slots[0].item == 9)) {
            hero_change_state_vidcomic_us(0x15, 1);
        }
        if (hero_us.air_frames >= 9) {
            if ((hero_us.prev_state != 8) || (hero_us.state_timer >= 0xF)) {
                hero_change_state_vidcomic_us(6, 1);
            }
        }
        break;
    case 0x8F:
        if (hero_us.item_slots[0].item != 0xB) {
            hero_change_state_vidcomic_us(0, 1);
            break;
        }
        if (hero_us.unk_A9C != 0) {
            u8 *obj = hero_us.second_target;
            if (obj != 0) {
                moby_set_triggered(obj, 1);
            }
            hero_change_state_vidcomic_us(0x90, 1);
        }
        break;
    case 0x90:
        if (hero_us.state_timer >= 0x5B) {
            hero_change_state_vidcomic_us(0, 1);
        }
        break;
    case 0x23:
        if (hero_us.item_slots[0].item != 0xB) {
            hero_change_state_vidcomic_us(0, 1);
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
        if ((hero_us.substate == 1) && (hero_us.grapple_pull_speed < 0.06666667f)) {
            go = 1;
        }
        if (go != 0) {
            hero_us.speed = hero_us.grapple_pull_speed;
            if (hero_us.speed > 0.116666675f) {
                hero_us.speed = 0.116666675f;
            }
            if (hero_us.ground_clearance < 0.3f) {
                hero_change_state_vidcomic_us(0, 0);
                hero_anim_set(hero_l30_idle_sequence(0), 0, 30.0f);
                break;
            }
            if (hero_us.body_moby->cur_seq == 0xA) {
                hero_change_state_vidcomic_us(6, 0);
            } else {
                hero_change_state_vidcomic_us(6, 0);
                hero_anim_set(0xA, 0, 17.0f);
            }
            hero_us.fall_stickless_decel = 0.011666667f;
            hero_us.fall_gravity = 0.008055556f;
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
                hero_change_state_vidcomic_us(0, 1);
            } else {
                hero_change_state_vidcomic_us(6, 1);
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
                hero_change_state_vidcomic_us(0x2C, 1);
                hero_us.fall_stickless_decel = 0.0019444445f;
                hero_us.fall_gravity = 0.0075000003f;
            }
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    {
        u32 st;
        if (hero_us.state == 0x3E) {
            hero_us.grind_hit = 0;
        }
        if (hero_us.state == 0x2A) {
            hero_us.item_slots[0].unk_39 = 2;
        }
        if (hero_us.state != 0x3E) {
            s32 hit = 0;
            if (hero_us.wall_hit != 0) {
                f32 half = 0.5f;
                f32 up = 0.02f;
                if ((u32)(hero_us.state - 0x28) < 2) {
                    up = 0.45f;
                }
                qzero(v10);
                v10[1] = -hero_us.rail_pitch;
                v10[2] = hero_us.rail_dir_yaw;
                mat3_from_euler_vu0_us(v40, v10);
                *(vu0_q *)v20 = 0;
                v20[0] = 0.25f;
                v20[2] = up + half;
                vec_rotate_by_matrix_us(v20, v20, v40);
                vec_add_ba(v20, v20, &hero_us.pos);
                hit = coll_sphere_push(v20, 2, 0, half) != 0;
            }
            if ((hit != 0) || (hero_us.grind_hit != 0)) {
                s32 clear = 1;
                if (hero_us.wall_hit != 0) {
                    qcopy_4D7368(v10, &hero_us.rail_point);
                    v10[2] += 1.5f;
                    v20[0] = fast_cos_us(hero_us.rail_dir_yaw) * 5.0f;
                    v20[1] = fast_sin_us(hero_us.rail_dir_yaw) * 5.0f;
                    v20[2] = 0.0f;
                    vec_add_ab(v20, v20, v10);
                    if (coll_line_us(v10, v20, 2, 0, 0) != 0) {
                        clear = 0;
                    }
                }
                hero_us.grind_hit = 0;
                if (clear == 0) {
                    vec_set_length_us(&hero_us.resolved_velocity, &hero_us.unk_10[0], 0.21666668f);
                    hero_us.resolved_velocity.z = 0.16666667f;
                    hero_change_state_vidcomic_us(0x16, 1);
                    hero_us.unk_1F4 = 0x46;
                    hero_us.no_grab_timer = 0x46;
                } else {
                    hero_change_state_vidcomic_us(0x3E, 1);
                }
                break;
            }
        }
        st = hero_us.state;
        if (st == 0x27) {
            s32 a;
            s32 b;
            if (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0) {
                if (hero_us.rail_gap_ahead != 0) {
                    hero_us.grind_auto_b = 1;
                } else {
                    hero_change_state_vidcomic_us(0x28, 1);
                }
                break;
            }
            a = hero_us.rail_off_frames;
            if ((a >= 6) || ((b = hero_us.grind_high_frames) >= 6)) {
                if (hero_us.ground_clearance > 8.0f) {
                    hero_us.land_lockout = 0x46;
                }
                hero_us.no_grab_timer = 0x46;
                hero_change_state_vidcomic_us(6, 1);
                hero_us.unk_1F4 = 8;
                hero_us.no_grab_timer = 0x46;
                break;
            }
            if ((a == 0) && (b == 0) && (pad_pressed_within(0x80, 10, 0, 0) != 0)) {
                hero_change_state_vidcomic_us(0x2A, 1);
                break;
            }
            if (hero_us.grind_pose == -1) {
                s32 anim = hero_us.grind_anim_variant + 0x2C;
                if (hero_us.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 12.0f);
                }
            } else {
                s32 anim = hero_us.grind_pose + 0x42;
                if (hero_us.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 12.0f);
                }
            }
            if ((hero_us.grind_auto_a != 0) && (hero_us.grind_auto_b != 0)) {
                f32 h;
                f32 t;
                hero_change_state_vidcomic_us(0x28, 1);
                hero_us.grind_search_flag = 1;
                h = ballistic_launch_vz((f32 *)&hero_us.pos, (f32 *)&hero_us.jump_target_x, 0, hero_us.speed_own_b, -hero_us.air_gravity);
                *(vu0_q *)v20 = 0;
                v20[2] = h;
                *(vu0_q *)v10 = 0;
                t = jump_apex_height(v10, v20, 0, hero_us.air_gravity);
                hero_us.jump_min_height = t;
                hero_us.air_gravity = hero_us.rail_jump_gravity;
                hero_us.jump_height = t;
                hero_us.jump_max_height = t + 0.05f;
            }
            hero_us.rail_gap_ahead = 0;
            hero_us.grind_auto_a = 0;
        } else if (st == 0x2A) {
            s32 top;
            if ((pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && ((f32)hero_attack_rows_vidcomic_us[hero_us.attack_record].jump_from <= hero_us.anim_frame)) {
                hero_change_state_vidcomic_us(0x28, 1);
                break;
            }
            top = 0xE;
            if (hero_us.attack_record == 0) {
                top = 0x17;
            }
            if ((hero_us.rail_off_frames == 0) && (hero_us.grind_high_frames == 0) && (pad_pressed_within(0x80, 10, 0, 0) != 0)) {
                if ((f32)top < hero_us.anim_frame) {
                    hero_change_state_vidcomic_us(0x2A, 1);
                }
                break;
            }
            if ((f32)hero_attack_rows_vidcomic_us[hero_us.attack_record].end < hero_us.anim_frame) {
                hero_change_state_vidcomic_us(0x27, 1);
                break;
            }
            if ((hero_us.rail_off_frames >= 6) || (hero_us.grind_high_frames >= 6)) {
                hero_change_state_vidcomic_us(6, 1);
                hero_us.unk_1F4 = 8;
                hero_us.no_grab_timer = 0x46;
            }
        } else if ((u32)(st - 0x28) < 2) {
            s32 lo;
            s32 now;
            if (((hero_us.rail_off_frames >= 6) || (hero_us.grind_search_flag != 0)) && (hero_us.rail_found != 0) && ((hero_us.pos.z - hero_us.rail_point.z) < 0.35f)) {
                hero_change_state_vidcomic_us(0x27, 1);
                break;
            }
            if (hero_us.rail_off_frames >= 6) {
                hero_change_state_vidcomic_us(6, 1);
                break;
            }
            if ((hero_us.state == 0x28) && (hero_us.state_timer < 10) && (hero_us.past_jump_apex == 0) && (hero_us.stick_mag > 0.5f) && (hero_us.rail_switching == 0)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if (angle_between_us(angle_between_us(hero_us.move_angle, hero_us.rail_dir_yaw), DEG_TO_RAD(90.0f)) < DEG_TO_RAD(70.0f)) {
                    f32 ang;
                    f32 d;
                    f32 lim;
                    f32 *pw;
                    f32 *pv;
                    ang = angle_add_us(hero_us.rail_dir_yaw, DEG_TO_RAD(90.0f));
                    if (angle_between_us(hero_us.move_angle, ang) > DEG_TO_RAD(90.0f)) {
                        ang = angle_add_us(hero_us.rail_dir_yaw, -DEG_TO_RAD(90.0f));
                    }
                    lim = 4.5f;
                    pw = v20;
                    pv = v10;
                    for (d = 2.0f; d <= lim; d += 0.75f) {
                        *(vu0_q *)v10 = BY_VERSION(FLD((u8 *)&hero_us, vu0_q, 0x80), FLD((u8 *)&hero_us, vu0_q, 0x80), *(vu0_q *)&hero_us.pos);
                        sp74 = hero_us.rail_segment;
                        sp78 = hero_us.rail_segment_distance;
                        if (spline_advance(hero_us.rail_spline, pv, &sp74, &sp78, hero_us.rail_spline_loops, hero_us.speed_own_a * 0.0f) != 0) {
                            vec_scale_us(pw, &hero_us.vel, 48.0f);
                            vec_add_ba(v10, &hero_us.pos, v20);
                        }
                        v10[0] += fast_cos_us(ang) * d;
                        v10[1] += fast_sin_us(ang) * d;
                        if (rail_nearest((s8 *)pv, &spline, (vu0_q *)pw, &sp80, &sp84, &wrap, hero_us.rail_spline, 0, 1) != 0) {
                            hero_us.transfer_from_spline = hero_us.rail_spline;
                            hero_us.prev_rail_segment = hero_us.rail_segment;
                            hero_us.prev_rail_segment_distance = hero_us.rail_segment_distance;
                            hero_us.transfer_from_loops = hero_us.rail_spline_loops;
                            hero_us.prev_rail_point = hero_us.rail_point;
                            hero_us.rail_spline = spline;
                            hero_us.rail_spline_loops = wrap;
                            spline_nearest(spline, BY_VERSION(hero_position_us, hero_position_us, &hero_us.pos), &hero_us.rail_point, (s32 *)&hero_us.rail_segment, (f32 *)&hero_us.rail_segment_distance, wrap, 999.0f, 2.0f, 0.0f);
                            hero_us.rail_switching = 1;
                            hero_us.rail_transfer_frames = 0;
                            hero_change_state_vidcomic_us(0x29, 1);
                            break;
                        }
                    }
                }
            }
            if ((hero_us.jump_push_frames < hero_us.state_timer) && (hero_up_component((s8 *)&hero_us.intended_vel) < 0.001f)) {
                hero_us.past_jump_apex = 1;
            }
            lo = hero_us.jump_push_frames;
            now = hero_us.state_timer;
            if ((now >= lo + 1) && (now < lo + 9) && (hero_us.past_jump_apex == 0) && (hero_us.anim_changing == 0)) {
                hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &ticks, hero_us.air_gravity);
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)ticks, 0.5f, 0.25f);
                if (hero_us.rail_switching != 0) {
                    if (hero_us.anim_rate > 2.0f) {
                        hero_us.anim_rate = 2.0f;
                    }
                    if (hero_us.anim_rate < 0.5f) {
                        hero_us.anim_rate = 0.5f;
                    }
                }
            } else if ((hero_us.past_jump_apex != 0) && (hero_us.landed_frames == 0)) {
                hero_us.frames_to_land = 0x1E;
                if (hero_us.rail_off_frames == 0) {
                    hero_us.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero_us.air_gravity, hero_us.rail_point.z);
                }
                if (hero_us.frames_to_land != 0) {
                    hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, 0.5f, 0.25f);
                }
                if (hero_us.rail_switching != 0) {
                    if (hero_us.anim_rate > 2.0f) {
                        hero_us.anim_rate = 2.0f;
                    }
                    if (hero_us.anim_rate < 0.5f) {
                        hero_us.anim_rate = 0.5f;
                    }
                }
                if ((hero_us.rail_off_frames == 0) && (hero_us.grind_high_frames == 0) && (hero_us.ground_clearance < 0.5f)) {
                    f32 y = hero_us.pos.z;
                    f32 floor = hero_us.rail_point.z;
                    if (y + hero_us.intended_vel.z < floor) {
                        hero_us.landed_frames = 1;
                        hero_us.intended_vel.z = floor - y;
                        hero_us.anim_rate = 1.0f;
                    }
                }
                if ((hero_us.pos.z - hero_us.rail_point.z) < -2.5f) {
                    hero_change_state_vidcomic_us(6, 1);
                    hero_us.land_lockout = 0x46;
                    hero_us.unk_1F4 = 8;
                    hero_us.no_grab_timer = 0x46;
                    break;
                }
            }
            if (hero_us.zipline_found != 0) {
                hero_change_state_vidcomic_us(0x76, 1);
                break;
            }
            if (hero_us.landed_frames != 0) {
                if (++hero_us.landed_frames >= 3) {
                    hero_us.state = 0x27;
                    hero_anim_set(hero_us.grind_anim_variant + 0x2C, 0, 7.0f);
                    break;
                }
            }
            if ((hero_us.rail_off_frames != 0) && (hero_us.air_frames == 0) && (hero_change_state_vidcomic_us(0, 0) != 0)) {
                hero_anim_set(0xC, 4, 6.0f);
            }
        } else if (st == 0x3E) {
            if (hero_us.intended_vel.z > 0.0f) {
                hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &sp90, 0.006388889f);
                hero_anim_rate_to_frame(9.0f, (f32)sp90, 0.5f, -1.0f);
            }
            if ((hero_us.rail_off_frames != 0) && (hero_us.ground_frames != 0)) {
                if (hero_change_state_vidcomic_us(0, 0) != 0) {
                    hero_anim_set(0xC, 4, 6.0f);
                }
                break;
            }
            if (hero_us.anim_flags & 2) {
                hero_change_state_vidcomic_us(0x27, 1);
                break;
            }
            if (hero_us.state_timer < 11) {
                break;
            }
            if ((hero_us.intended_vel.z < 0.0f) && (fabs_asm(hero_us.pos.z - hero_us.rail_point.z) < 0.3f)) {
                hero_change_state_vidcomic_us(0x27, 1);
            }
        }
        break;
    }
    case 0x76:
        if (hero_us.body_moby->cur_seq == 0x5A) {
            if (anim_frame_crossed(11.0f) != 0) {
                if (level_current_us != 2) {
                    hero_play_sound(0xA, 0);
                } else {
                    hero_play_sound(0x16, 0);
                }
                wrench_spark_burst_us(&hero_us.zip_found_point, 4);
            }
            if (hero_us.anim_flags & 2) {
                hero_anim_set(0x53, 0, 30.0f);
            }
        }
        if (hero_us.zipline_end_frames >= 6) {
            hero_change_state_vidcomic_us(6, 1);
            hero_us.zipline_lockout = 0x1E;
        }
        break;
    case 0x17:
        if (hero_us.anim_frame > 12.0f) {
            hero_change_state_vidcomic_us(0x18, 0);
        }
        break;
    case 0x18:
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq == 0x20)) {
            hero_anim_set(0x21, 0, 5.0f);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (hero_detect_ledge_us((s8 *)&hero_us.pos, (s8 *)&hero_us.rot, 0) == 0) {
            hero_change_state_vidcomic_us(6, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) || (hero_pad_us->pressed & pad_button_for_us(8, 0))) {
            hero_change_state_vidcomic_us(6, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 10;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 0x11, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x1B, 1);
            break;
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                qcopy_4D7368(v10, &hero_us.pos);
                v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, 0) != 0) {
                    hero_change_state_vidcomic_us(0x19, 1);
                }
                break;
            }
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                qcopy_4D7368(v10, &hero_us.pos);
                v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, 0) != 0) {
                    hero_change_state_vidcomic_us(0x1A, 1);
                }
            }
        }
        break;
    case 0x19:
    case 0x1A:
    {
        f32 side;
        qcopy_4D7368(v10, &hero_us.pos);
        side = DEG_TO_RAD(90.0f);
        if (hero_us.state == 0x1A) {
            side = -DEG_TO_RAD(90.0f);
        }
        v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.stick_mag < 0.5f) || (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, side)) > DEG_TO_RAD(45.0f)) || (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, 0) == 0)) {
            if (hero_us.anim_flags & 2) {
                hero_change_state_vidcomic_us(0x18, 1);
                break;
            }
        }
        if ((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) {
            hero_change_state_vidcomic_us(6, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 0x28;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x1B, 1);
        }
        break;
    }
    case 0x7B:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_vidcomic_us(6, 1);
            } else {
                hero_change_state_vidcomic_us(0, 1);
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
            if (hero_us.vel.z < -0.15f) {
                hero_us.vel.z = -0.15f;
            }
            if (hero_us.intended_vel.z < -0.15f) {
                hero_us.intended_vel.z = -0.15f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = hero_us.ground_moby == 0;
                if (hero_us.state_timer >= 0x5A) {
                    if (hero_change_state_vidcomic_us(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 6.0f);
                    }
                    if (low != 0) {
                        hero_us.land_lockout = 0x16;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (hero_us.substate == one) {
                    if (hero_change_state_vidcomic_us(0, 0) != 0) {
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
                    hero_change_state_vidcomic_us(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (hero_us.speed_own_b > 0.050000004f) {
                    if (hero_change_state_vidcomic_us(3, 0) != 0) {
                        hero_anim_set(6, 0, 12.0f);
                        vec_clamp_length_us((f32 *)&hero_us.momentum, 0.12833333f);
                    }
                } else {
                    hero_change_state_vidcomic_us(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (hero_us.health > 0) {
            if ((hero_pad_us->held & pad_button_for_us(0x40, 0)) && (item_owned_us[2] != 0) && (hero_item_in_slot(3) != 4) && (hero_us.pack_moves_locked == 0) && (hero_us.land_lockout == 0) && (hero_us.ground_clearance > 0.6f)) {
                hero_change_state_vidcomic_us(8, 1);
                break;
            }
            if ((hero_us.stuck_frames >= 0x29) && (hero_walk_jump((hero_us.walk_jump_window != 0) ? 1 : 6, 0) != 0)) {
                break;
            }
            if (hero_us.ledge_found != 0) {
                hero_change_state_vidcomic_us(0x17, 1);
                break;
            }
            if (hero_us.rail_found != 0) {
                hero_change_state_vidcomic_us(0x27, 1);
                break;
            }
            if (hero_us.zipline_found != 0) {
                hero_change_state_vidcomic_us(0x76, 1);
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
            hero_change_state_vidcomic_us(8, 1);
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
                hero_change_state_vidcomic_us(0x11, 1);
            }
            break;
        }
        if ((hero_us.state_timer >= 0x1F) && (hero_us.unk_22C == 0) && !(hero_pad_us->held & pad_button_for_us(0x40, 0)) && !(hero_pad_us->menu_held & pad_button_for_us(0x40, 0))) {
            hero_change_state_vidcomic_us(6, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_vidcomic_us(0x17, 1);
            break;
        }
        if ((hero_us.air_frames != 0) && ((hero_us.ground_clearance < 0.4f) == 0)) {
            break;
        }
        if (hero_us.state_timer < 10) {
            hero_us.walk_jump_window = 0xC - (u16)hero_us.state_timer;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.prev_state == 0x10) && (hero_us.state_timer < 4)) {
            if (hero_change_state_vidcomic_us(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                hero_us.land_lockout = 0x22;
            }
            break;
        }
        if (hero_pad_us->held & pad_button_for_us(8, 0)) {
            hero_change_state_vidcomic_us(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_threshold_vidcomic_us < hero_us.speed_target) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
            if ((hero_us.strafe_flag_wade != 0) || (hero_us.wading != 0)) {
                hero_change_state_vidcomic_us(2, 1);
                break;
            }
            hero_change_state_vidcomic_us(2, 0);
            if (hero_us.state == 2) {
                hero_us.substate = 1;
                hero_anim_set(4, 2, 8.0f);
                hero_us.run_start_blending = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_threshold_vidcomic_us < hero_us.speed_target) {
            if ((hero_us.strafe_flag_wade != 0) || (hero_us.wading != 0)) {
                hero_change_state_vidcomic_us(2, 1);
                break;
            }
            hero_change_state_vidcomic_us(2, 0);
            if (hero_us.state == 2) {
                hero_us.substate = 1;
                hero_anim_set(4, hero_walk_start_keyframe_second_vidcomic_us, 12.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_us.air_frames == 0) {
            if (hero_change_state_vidcomic_us(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_vidcomic_us(0, 0) != 0) {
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
                        hero_change_state_vidcomic_us(0xB, 1);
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
            if ((hero_item_in_slot(3) == 2) && (item_owned_us[2] != 0) && (hero_us.pack_moves_locked == 0) && (hero_us.forward_speed > 0.015000001f)) {
                hero_change_state_vidcomic_us(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (hero_us.pack_moves_locked == 0) && (hero_us.forward_speed > 0.015000001f) && (hero_us.thruster_wait == 0)) {
                hero_change_state_vidcomic_us(0x10, 1);
            }
        }
        if (hero_us.rail_found != 0) {
            hero_change_state_vidcomic_us(0x27, 1);
            break;
        }
        if (hero_us.zipline_found != 0) {
            hero_change_state_vidcomic_us(0x76, 1);
            break;
        }
        if (hero_us.jump_max_frames < hero_us.state_timer) {
            if (hero_us.landed_frames == 0) {
                hero_change_state_vidcomic_us(6, 1);
                break;
            }
        } else if ((hero_us.landed_frames == 0) && ((hero_us.state == 0xA) || (hero_us.state == 0x10)) && (hero_us.wall_height < 0.9f) && (hero_us.wall_hit != 0) && (vec_length_us(&hero_us.intended_vel) > 0.116666675f)) {
            f32 a = vec_length_us(&hero_us.vel);
            if ((a < vec_length_us(&hero_us.intended_vel) * 0.5f) && (hero_us.ledge_found == 0) && (hero_us.ground_clearance < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_vidcomic_us(0x7C, 1);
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
                hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &sp94, hero_us.air_gravity);
                hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)sp94, hero_us.jump_anim_retime_scale, -1.0f);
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
                if ((hero_us.stick_mag < 0.2f) && (hero_us.speed > 0.041666668f)) {
                    hero_us.speed = 0.041666668f;
                }
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 k = (s32)hero_us.jump_land_key + 2;
                    if (hero_us.anim_frame < hero_us.jump_land_frame - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough((cur->cur_seq)), k, 7.0f);
                    }
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            u32 st9;
            if ((s32)(cur->cur_key) < (s32)hero_us.jump_land_key) {
                if ((hero_us.state == 0xE) && (hero_us.anim_frame < 37.0f)) {
                    approach_float_us((f32 *)&hero_us.anim_rate, 1.0f, 0.15f);
                } else {
                    hero_us.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f);
                    hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, 0.2f);
                }
                if (near == 0) {
                    s32 k = (s32)hero_us.jump_land_key + 2;
                    if (hero_us.anim_rate > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough((cur->cur_seq)), k, (f32)(hero_us.frames_to_land + 3));
                    }
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            st9 = hero_us.state;
            if ((st9 == 9) && ((hero_us.jump_land_frame - hero_us.anim_frame) > 6.0f) && ((hero_sequence_passthrough((cur->prev_seq)) == 8) || (hero_sequence_passthrough((cur->prev_seq)) == st9)) && ((cur->prev_seq) == (cur->cur_seq)) && (hero_us.speed_target < hero_walk_speed_tunables_vidcomic_us[1] * NTSC_FRAME_TIME * 0.1f) && (hero_us.speed_own_b < 0.041666668f)) {
                f32 rate = 9.0f / hero_us.anim_rate;
                s32 at;
                if (rate > 10.0f) {
                    rate = 10.0f;
                }
                at = (s32)hero_us.anim_frame + 4;
                hero_anim_set(7, at / 2, rate);
                hero_us.state = 7;
            }
            if ((s32)hero_us.anim_frame == (s32)hero_us.jump_land_frame) {
                *(s32 *)&hero_us.anim_rate = 0;
            }
        }
        if (hero_us.landed_frames != 0) {
            if (hero_us.state == 0xA) {
                if (hero_change_state_vidcomic_us(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale_us(&hero_us.momentum, &hero_us.momentum, 0.8f);
                }
                break;
            }
            if ((hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) && (hero_us.air_frames < 8)) {
                if (((hero_us.lockon_strafing != 0) || ((hero_us.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero_us.stick_mag > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_vidcomic_us(0xB, 1);
                } else if (((hero_us.speed_target > hero_walk_speed_threshold_vidcomic_us) == 0)) {
                    hero_change_state_vidcomic_us(7, 1);
                } else if (((angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.0471976f) == 0)) {
                    hero_change_state_vidcomic_us(7, 1);
                } else if (hero_walk_speed_tunables_vidcomic_us[1] * NTSC_FRAME_TIME * 0.85f < hero_us.speed_own_b) {
                    hero_change_state_vidcomic_us(9, 1);
                } else {
                    hero_change_state_vidcomic_us(7, 1);
                }
                break;
            }
        }
        if ((hero_us.landed_frames >= 2) && (hero_us.state != 0xA)) {
            hero_land_transitions_us();
        } else if ((hero_us.past_jump_apex != 0) && (hero_us.state_timer >= hero_us.fall_delay_frames) && (hero_us.ground_clearance > hero_us.fall_start_distance)) {
            hero_change_state_vidcomic_us(6, 1);
        }
        if ((hero_us.state == 0x10) && (hero_us.state_timer >= 0x3D) && (hero_us.ground_clearance > 1.5f)) {
            hero_change_state_vidcomic_us(6, 1);
            break;
        }
        {
            u32 s = hero_us.state;
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((hero_us.wall_window != 0) && (hero_us.landed_frames == 0) && (ok != 0) && ((hero_us.state != 0x11) || (hero_us.state_timer >= 0x1A)) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, &sp98, 0) != 0) && (sp98 < hero_us.state_timer)) {
                hero_change_state_vidcomic_us(0x11, 1);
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
                approach_float_us((f32 *)&hero_us.anim_rate, 1.3f, 0.1f);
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
                if ((hero_us.state != 0xE) && (hero_us.firing == 0) && ((hero_us.on_no_jump_ground == 0) || !(hero_us.ground_clearance < 0.4f)) && (hero_us.can_double_jump != 0) && (hero_us.state_timer >= 0xF) && ((hero_us.past_jump_apex == 0) || ((hero_us.ground_clearance > 0.7f) && (fabs_asm(hero_up_component((s8 *)&hero_us.intended_vel)) < 0.09666667f)))) {
                    hero_change_state_vidcomic_us(0xE, 1);
                } else if ((item_owned_us[2] != 0) && (hero_item_in_slot(3) != 4) && (hero_us.pack_moves_locked == 0) && (hero_pad_us->held & pad_button_for_us(0x40, 0)) && (lim < hero_us.state_timer) && (hero_us.glide_min_frames < hero_us.state_timer)) {
                    f32 need = 0.6f;
                    if ((hero_us.state == 9) || (hero_us.state == 7)) {
                        need = 1.0f;
                    }
                    if (hero_us.state == 0xE) {
                        need = 1.5f;
                    }
                    if (need < hero_us.ground_clearance) {
                        hero_change_state_vidcomic_us(8, 1);
                    }
                }
            }
        }
        if ((hero_us.ledge_found != 0) && (hero_us.state != 0xB)) {
            hero_change_state_vidcomic_us(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (hero_us.state_timer < 0x29) {
            break;
        }
        if (hero_us.health <= 0) {
            hero_change_state_vidcomic_us(0x39, 1);
        } else {
            hero_change_state_vidcomic_us(0, 1);
        }
        break;
    case 0x16:
        if ((hero_us.anim_frame > 12.5f) && (hero_us.unk_2877 == 0) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            if (hero_us.prev_state == 0xB0) {
                if (hero_us.health <= 0) {
                    hero_change_state_vidcomic_us(0x79, 1);
                } else {
                    hero_change_state_vidcomic_us(0xB0, 0);
                    hero_anim_set(0x7A, 0, 11.0f);
                }
            } else {
                hero_change_state_vidcomic_us(6, 1);
            }
            break;
        }
        if (hero_us.state_timer >= 0x1C) {
            if (hero_us.health <= 0) {
                if (hero_us.on_material_1 != 0) {
                    hero_change_state_vidcomic_us(0x7E, 1);
                } else if (hero_us.prev_state == 0xB0) {
                    hero_change_state_vidcomic_us(0x79, 1);
                } else {
                    hero_change_state_vidcomic_us(0x39, 1);
                }
            } else if (hero_us.unk_2877 != 0) {
                hero_change_state_vidcomic_us(0x87, 1);
            } else if (hero_us.prev_state == 0xB0) {
                hero_change_state_vidcomic_us(0xB0, 1);
            } else {
                hero_change_state_vidcomic_us(0, 0);
            }
        }
        break;
    case 0x91:
        if (hero_us.anim_flags & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((hero_us.state_timer >= 0x33) && (hero_us.land_lockout == 0)) {
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x39, 1);
            } else if (hero_change_state_vidcomic_us(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 13.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 t = hero_us.unk_28A8;
        if (t >= 0x2B) {
            hero_anim_set(0x12, 0, 10.0f);
            break;
        }
        if ((t == 0) && (hero_us.anim_flags & 2)) {
            if (hero_us.body_moby->cur_seq != hero_l30_idle_sequence(0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 12.0f);
            } else if (rand_range_us(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 8.0f);
            }
        }
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_vidcomic_us(0x4E, 1);
            break;
        }
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if (hero_us.air_frames != 0) {
            hero_change_state_vidcomic_us(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x4D, 1);
            break;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.stick_mag > 0.2f) && (hero_us.speed_target > 0.0f)) {
            hero_change_state_vidcomic_us(0x40, 1);
            break;
        }
        if ((hero_us.unk_28A8 == 0) && (hero_us.body_moby->cur_seq == 0x12)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 12.0f);
        }
        break;
    }
    case 0x4D:
    {
        struct HeroTransitionsVidcomicRecord *rec;
        s32 frames;
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_vidcomic_us(0x4E, 1);
            break;
        }
        rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows_vidcomic_us[hero_us.attack_record];
        if (hero_us.anim_changing == 0) {
            s32 busy;
            if ((f32)(rec->lim) < hero_us.anim_frame) {
                hero_change_state_vidcomic_us(0x3F, 0);
            }
            busy = hero_us.anim_changing;
            if ((busy == 0) && ((f32)(rec->unk_10) <= hero_us.anim_frame)) {
                s32 n = (s32)hero_us.anim_frame - (rec->unk_0C);
                if (n < 1) {
                    n = 1;
                }
                if (pad_pressed_within(0x80, (n < 0x10) ? n : 0xF, 0, 0) != 0) {
                    hero_change_state_vidcomic_us(0x4D, 1);
                }
            }
        }
        frames = ((s32)hero_us.anim_frame - (rec->unk_0C)) * 2;
        if (((f32)(rec->unk_14) < hero_us.anim_frame) && (hero_us.anim_changing == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), frames, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0x45, 1);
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
            hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &sp9C, hero_us.air_gravity);
            hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)sp9C, hero_us.jump_anim_retime_scale, 0.25f);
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
                s32 k;
                hero_us.landed_frames = 1;
                k = (s32)hero_us.jump_land_key + 3;
                if (hero_us.anim_frame < hero_us.jump_land_frame) {
                    hero_anim_set((cur->cur_seq), k, 6.0f);
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            if ((s32)(cur->cur_key) < (s32)hero_us.jump_land_key) {
                s32 k;
                hero_us.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, -1.0f);
                k = (s32)hero_us.jump_land_key + 1;
                if (hero_us.anim_rate > 1.8f) {
                    hero_anim_set((cur->cur_seq), k, (f32)(hero_us.frames_to_land + 2));
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            if ((s32)hero_us.anim_frame == (s32)hero_us.jump_land_frame) {
                *(s32 *)&hero_us.anim_rate = 0;
            }
        }
        if ((hero_us.landed_frames != 0) && (hero_us.land_lockout == 0) && (hero_us.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 4, 0, 0) != 0) && (hero_us.air_frames < 4)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic_us(0x45, 1);
            break;
        }
        if (hero_us.landed_frames >= 2) {
            hero_us.camera_request = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if ((hero_us.speed_target > hero_walk_speed_threshold_vidcomic_us) && (hero_us.stick_mag > 0.5f) && (hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
                hero_change_state_vidcomic_us(0x40, 1);
            } else if (hero_us.landed_frames >= 0xD) {
                hero_change_state_vidcomic_us(0x3F, 1);
            }
        }
        if ((hero_us.ground_clearance > 2.0f) && (hero_us.past_jump_apex != 0) && (hero_us.state_timer >= 0x29)) {
            hero_change_state_vidcomic_us(0x41, 1);
            break;
        }
        if ((hero_us.past_jump_apex != 0) && (hero_us.ground_clearance < 0.2f) && (pad_pressed_within(0x80, 5, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0x4D, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_vidcomic_us(0x46, 1);
            break;
        }
        if ((hero_us.state != 0x48) && (pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && (hero_us.ground_clearance > 0.55f)) {
            hero_change_state_vidcomic_us(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((hero_us.state_timer >= 0x1F) && !(hero_pad_us->held & pad_button_for_us(0x40, 0))) {
            hero_change_state_vidcomic_us(0x41, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_vidcomic_us(0x46, 1);
            break;
        }
        if ((hero_us.air_frames != 0) && (((hero_us.pos.z - hero_us.ground_z) < 0.0f) == 0)) {
            break;
        }
        if (hero_us.state_timer < 10) {
            hero_us.walk_jump_window = 0xC - (u16)hero_us.state_timer;
        }
        if (hero_us.stick_mag > 0.3f) {
            hero_change_state_vidcomic_us(0x40, 1);
            break;
        }
        if (hero_us.air_frames == 0) {
            hero_change_state_vidcomic_us(0x3F, 1);
        }
        break;
    case 0x4F:
        if (hero_us.anim_frame > 23.0f) {
            hero_change_state_vidcomic_us(0x3F, 0);
            hero_anim_set(0x21, 7, 5.0f);
        }
        break;
    case 0x41:
        if (hero_us.air_frames == 0) {
            if (hero_us.vel.z < -0.15f) {
                hero_us.vel.z = -0.15f;
            }
            if (hero_us.intended_vel.z < -0.15f) {
                hero_us.intended_vel.z = -0.15f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x43, 1);
            } else if (hero_us.stick_mag > 0.5f) {
                if (hero_us.land_lockout == 0) {
                    hero_change_state_vidcomic_us(0x40, 1);
                } else {
                    hero_change_state_vidcomic_us(0x3F, 1);
                }
            } else {
                hero_change_state_vidcomic_us(0x3F, 1);
            }
        } else if (hero_us.health > 0) {
            if (hero_us.ledge_found != 0) {
                hero_change_state_vidcomic_us(0x46, 1);
                break;
            }
            if ((pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && (hero_us.ground_clearance > 0.6f)) {
                hero_change_state_vidcomic_us(0x4B, 1);
            }
        }
        break;
    case 0x44:
        if ((hero_us.intended_vel.z < 0.0f) && (hero_us.ground_frames != 0)) {
            hero_change_state_vidcomic_us(0x3F, 1);
        }
        break;
    case 0x4E:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_vidcomic_us(0x41, 1);
            } else {
                hero_change_state_vidcomic_us(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 speed;
        struct Moby *o;
        s32 anim;
        if (hero_us.on_no_jump_ground != 0) {
            hero_change_state_vidcomic_us(0x4E, 1);
            break;
        }
        if ((hero_us.anim_changing == 0) && (hero_us.speed_own_a < 0.027500002f) && (((struct Moby *)(o = hero_us.body_moby))->cur_seq != 0x19)) {
            struct MobyClass *info = (struct MobyClass *)o->pclass;
            s32 n = info->sequences[25]->frame_count;
            hero_anim_set(0x19, (o->cur_key * n / ((struct MobySequence *)info->sequences[26])->frame_count + 1) % n, 8.0f);
        } else if ((hero_us.anim_changing == 0) && (hero_us.speed_own_a > 0.033000004f) && (((struct Moby *)(o = hero_us.body_moby))->cur_seq != 0x1A)) {
            struct MobyClass *info = (struct MobyClass *)o->pclass;
            s32 n = info->sequences[26]->frame_count;
            hero_anim_set(0x1A, (o->cur_key * n / ((struct MobySequence *)info->sequences[25])->frame_count + 7) % n, 8.0f);
        }
        speed = hero_us.speed_own_a;
        if (hero_us.skid != 0) {
            speed = 0.055000003f;
        }
        anim = hero_us.body_moby->cur_seq;
        if (anim == 0x19) {
            hero_us.anim_rate = speed * 90.0f;
        } else if (anim == 0x1A) {
            hero_us.anim_rate = speed * 20.0f;
        }
        if (hero_us.anim_rate < 0.57f) {
            hero_us.anim_rate = 0.57f;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 9, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x4D, 1);
            break;
        }
        if ((hero_us.air_frames >= 5) && ((hero_us.ground_clearance > 0.8f) || (hero_us.ground_slope > DEG_TO_RAD(50.0f)))) {
            hero_change_state_vidcomic_us(0x41, 1);
            break;
        }
        if ((hero_us.air_frames == 0) && (hero_us.stick_mag < 0.17f)) {
            hero_change_state_vidcomic_us(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((hero_us.state_timer >= 0x20) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic_us(0x41, 1);
            break;
        }
        if (hero_us.state_timer >= 0x1A) {
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x43, 1);
            } else {
                hero_change_state_vidcomic_us(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (hero_us.anim_flags & 2) {
            hero_change_state_vidcomic_us(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move_vidcomic(0, 1.0f);
        qcopy_4D7368(v10, &hero_us.pos);
        if (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, 0) == 0) {
            hero_change_state_vidcomic_us(0x41, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) || (hero_pad_us->held & pad_button_for_us(8, 0))) {
            hero_change_state_vidcomic_us(0x41, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x48, 1);
            break;
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                qcopy_4D7368(v20, &hero_us.pos);
                v20[0] += fast_cos_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                v20[1] += fast_sin_us(angle_add_us(hero_us.rot.z, DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)&hero_us.rot, 0) != 0) {
                    hero_change_state_vidcomic_us(0x49, 1);
                }
                break;
            }
        }
        if (hero_us.stick_mag > 0.5f) {
            if (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) < DEG_TO_RAD(45.0f)) {
                qcopy_4D7368(v20, &hero_us.pos);
                v20[0] += fast_cos_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                v20[1] += fast_sin_us(angle_add_us(hero_us.rot.z, -DEG_TO_RAD(90.0f))) * 0.3f;
                if (hero_detect_ledge_us((s8 *)v20, (s8 *)&hero_us.rot, 0) != 0) {
                    hero_change_state_vidcomic_us(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        qcopy_4D7368(v10, &hero_us.pos);
        side = DEG_TO_RAD(90.0f);
        if (hero_us.state == 0x4A) {
            side = -DEG_TO_RAD(90.0f);
        }
        v10[0] += fast_cos_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        v10[1] += fast_sin_us(angle_add_us(hero_us.rot.z, side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.stick_mag < 0.5f) || (angle_between_us(hero_us.move_angle, angle_add_us(hero_us.rot.z, side)) > DEG_TO_RAD(45.0f)) || (hero_detect_ledge_us((s8 *)v10, (s8 *)&hero_us.rot, 0) == 0)) {
            if (hero_us.anim_flags & 2) {
                hero_change_state_vidcomic_us(0x47, 1);
                break;
            }
        }
        if ((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) {
            hero_change_state_vidcomic_us(0x41, 1);
            hero_us.no_grab_timer = 0x28;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x48, 1);
        }
        break;
    }
    case 0x9D:
    {
        s32 grab = hero_us.anim_flags & 2;
        s32 go = 0;
        if (grab || (((f32 *)&*(u8 *)&hero_us.unk_1AEC)[hero_us.attack_record] <= hero_us.anim_frame)) {
            go = 1;
        }
        if ((((u16)hero_us.attack_record < 2) && (hero_us.anim_frame > 11.0f)) || ((hero_us.attack_record == 2) && (hero_us.anim_frame > 13.0f))) {
            if (pad_pressed_within(pad_button_for_us(0x40, 0), 0x14, 0, 0) != 0) {
                hero_change_state_vidcomic_us(0xA2, 1);
                break;
            }
        }
        if (go) {
            if (((hero_us.ground_frames != 0) || (hero_us.ground_clearance < 0.35f)) && (pad_pressed_within(0x80, 0x14, 0, 0) != 0)) {
                if (hero_us.vidcomic_weapon_moby != 0) {
                    moby_remove_us(hero_us.vidcomic_weapon_moby);
                }
                hero_us.vidcomic_weapon_moby = 0;
                hero_change_state_vidcomic_us(0x9D, 1);
                break;
            }
        }
        if ((((u16)hero_us.attack_record < 2) && (hero_us.anim_frame > 15.0f)) || ((hero_us.attack_record == 2) && (hero_us.anim_frame > 17.0f))) {
            if (hero_us.stick_mag > 0.8f) {
                hero_change_state_vidcomic_us(0x9B, 1);
                break;
            }
        }
        if (grab) {
            hero_change_state_vidcomic_us(0x9A, 1);
        }
        break;
    }
    case 0xA3:
        if (hero_us.air_frames != 0) {
            hero_change_state_vidcomic_us(0x9C, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0xA2, 1);
            break;
        }
        if (!(hero_pad_us->held & 8)) {
            f32 a = fabs_asm(hero_us.stick_x);
            if (a > 0.3f) {
                hero_change_state_vidcomic_us(0x9B, 1);
                break;
            }
            if ((hero_us.vidcomic_weapon_moby == 0) || !(hero_us.stick_mag > 0.5f) || !(a < 0.3f)) {
                hero_change_state_vidcomic_us(0x9A, 1);
                break;
            }
        }
        vidcomic_update_aim_pose_us();
        break;
    case 0xAB:
        if ((hero_us.stick_y < -0.3f) && (hero_us.pos.z < (((struct Moby *)hero_us.unk_1B30)->position.z + 0.1f))) {
            hero_change_state_vidcomic_us(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0xA2, 1);
            hero_us.land_lockout = 0x19;
        }
        break;
    case 0xAD:
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq == 0x45)) {
            hero_anim_set(0x43, 0, 7.0f);
        }
        if (hero_us.zipline_end_frames >= 6) {
            hero_change_state_vidcomic_us(0x9C, 1);
            hero_us.zipline_lockout = 0x1E;
        }
        break;
    case 0xA8:
        if (hero_us.state_timer >= 8) {
            hero_change_state_vidcomic_us(0xA9, 0);
        }
        break;
    case 0xA9:
    {
        s32 side = 0;
        f32 ang;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero_us.stick_mag > 0.5f) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(90.0f))) {
            side = 1;
        }
        if (side) {
            if (((cur->cur_seq) == 0x33) || (hero_us.anim_frame > 10.0f)) {
                hero_anim_set(0x42, 0, 9.0f);
            }
        } else if ((cur->cur_seq) == 0x42) {
            hero_anim_set(0x33, 0, 9.0f);
        }
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq == 0x34)) {
            if (side) {
                hero_anim_set(0x42, 0, 9.0f);
            } else {
                hero_anim_set(0x33, 0, 5.0f);
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (vidcomic_find_ledge_us((s8 *)&hero_us.pos, (s8 *)&hero_us.rot, 0) == 0) {
            hero_change_state_vidcomic_us(0x9C, 1);
            hero_us.no_grab_timer = 10;
            break;
        }
        ang = angle_between_us(fast_atan2_us(hero_us.stick_x, -hero_us.stick_y), DEG_TO_RAD(90.0f));
        if (((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (ang < DEG_TO_RAD(45.0f))) || (hero_pad_us->pressed & 8)) {
            pad_history_clear(0);
            hero_change_state_vidcomic_us(0x9C, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 10;
            break;
        }
        if ((hero_us.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for_us(0x40, 0), 9, 0, 0) != 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) > DEG_TO_RAD(135.0f))) {
            hero_change_state_vidcomic_us(0x9C, 1);
            hero_us.no_hold = 1;
            hero_us.no_grab_timer = 10;
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 0x11, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0xA2, 0);
            hero_anim_set(0xC, 5, 4.0f);
            hero_us.jump_land_frame = 16.0f;
            hero_us.jump_peak_frame = 12.0f;
            hero_us.jump_land_key = 16.0f;
        }
        break;
    }
    case 0x9C:
    case 0xA1:
        if (hero_us.state != 0xA1) {
            if ((raycast_down_height_us(&hero_us.pos, 0, 0, 0.5f) < 1.0f) && (hero_us.unk_1B3E == 0) && ((D_L30_001E2248_004D34B0[0] - hero_us.pos.z) > 10.0f)) {
                hero_change_state_vidcomic_us(0xA1, 1);
            }
        }
        if (hero_us.zipline_found != 0) {
            hero_change_state_vidcomic_us(0xAD, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_vidcomic_us(0xA8, 1);
            break;
        }
        if ((hero_us.stuck_frames >= 0x15) && (pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0xA2, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready_us() != 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_vidcomic_us(0xA7, 1);
            break;
        }
        if (hero_us.ground_frames == 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 7, 0, 0) != 0) && (hero_us.vidcomic_weapon_moby == 0) && (hero_us.unk_1B3C == 0)) {
            hero_change_state_vidcomic_us(0x9D, 1);
            break;
        }
        if (hero_us.stick_mag > 0.2f) {
            if (hero_us.land_lockout == 0) {
                hero_change_state_vidcomic_us(0x9B, 1);
            } else {
                hero_change_state_vidcomic_us(0x9A, 1);
            }
        } else {
            hero_change_state_vidcomic_us(0x9A, 1);
        }
        break;
    case 0x9E:
        if ((hero_us.state_timer >= 0x20) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic_us(0x9C, 1);
            break;
        }
        if (hero_us.state_timer >= 0x10) {
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x9F, 1);
            } else {
                hero_change_state_vidcomic_us(0x9A, 0);
            }
        }
        if (hero_us.anim_flags & 2) {
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x9F, 1);
            } else {
                hero_change_state_vidcomic_us(0x9A, 1);
            }
        }
        break;
    case 0x9A:
    {
        s32 anim = vidcomic_armed_sequence(1);
        f32 a;
        if (hero_us.body_moby->cur_seq == anim) {
            spA4 = 0;
            if (vidcomic_pick_fidget_us(&spA4) != 0) {
                struct HeroTransitionsVidcomicRecord *rec = vidcomic_fidget_slots_us + spA4 * 0x70;
                hero_us.fidget_cooldown = 0x96;
                (rec->unk_60) = (rec->unk_5C) * 60.0f;
                hero_anim_set((rec->sequence), 0, 8.0f);
            }
        }
        if ((hero_us.anim_flags & 2) && (hero_us.body_moby->cur_seq != anim)) {
            hero_anim_set(anim, 0, 15.0f);
        }
        if (hero_us.air_frames != 0) {
            hero_change_state_vidcomic_us(0x9C, 1);
            break;
        }
        if (hero_us.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(0x80, 0xD, 0, 0) != 0) {
            if (hero_us.vidcomic_weapon_moby != 0) {
                moby_remove_us(hero_us.vidcomic_weapon_moby);
            }
            hero_us.vidcomic_weapon_moby = 0;
            hero_change_state_vidcomic_us(0x9D, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0xA2, 1);
            break;
        }
        if (hero_pad_us->held & 8) {
            hero_change_state_vidcomic_us(0xA3, 1);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        a = fabs_asm(hero_us.stick_x);
        if (a > 0.3f) {
            if (hero_us.speed_target > 0.0f) {
                hero_change_state_vidcomic_us(0x9B, 1);
            }
            break;
        }
        if ((hero_us.vidcomic_weapon_moby != 0) && (hero_us.stick_mag > 0.9f) && (a < 0.2f)) {
            hero_change_state_vidcomic_us(0xA3, 1);
        }
        break;
    }
    case 0xA2:
    case 0xA7:
    case 0xAC:
    {
        s32 lo;
        s32 now;
        if (hero_us.state_timer == 0x14) {
            hero_us.vidcomic_turn_facing = hero_us.vidcomic_facing == 0;
        }
        if ((hero_us.ground_clearance > 10.0f) && ((D_L30_001E2248_004D34B0[0] - hero_us.pos.z) > 13.0f)) {
            hero_change_state_vidcomic_us(0xA1, 1);
        }
        if (hero_us.zipline_found != 0) {
            hero_change_state_vidcomic_us(0xAD, 1);
            break;
        }
        if (hero_us.ledge_found != 0) {
            hero_change_state_vidcomic_us(0xA8, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready_us() != 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 5, 0, 0) != 0) && (hero_us.state_timer >= 11)) {
            hero_change_state_vidcomic_us(0xA7, 1);
            break;
        }
        if ((hero_us.past_jump_apex != 0) && (hero_us.wall_hit != 0) && (hero_wall_probe(0, 1.0f, 2.0f) != 0) && (hero_us.stick_mag > 0.9f)) {
            hero_change_state_vidcomic_us(0x9C, 1);
            hero_us.unk_1B3E = 1;
            if (hero_us.intended_vel.z < 0.0f) {
                hero_us.intended_vel.z = 0.0f;
            }
            break;
        }
        if ((hero_us.past_jump_apex == 0) || (hero_us.frames_to_land >= 9)) {
            if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
                vidcomic_start_swing_us();
            }
        }
        vidcomic_melee_hit();
        lo = hero_us.jump_push_frames;
        now = hero_us.state_timer;
        if (!(lo < now)) {
            break;
        }
        if ((now >= lo + 1) && (hero_us.past_jump_apex == 0)) {
            hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &spA8, hero_us.air_gravity);
            hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)spA8, hero_us.jump_anim_retime_scale, 0.17f);
            if (hero_us.anim_rate > 1.3f) {
                hero_us.anim_rate = 1.3f;
            }
            if (hero_us.anim_rate < 0.1f) {
                hero_us.anim_rate = 0.1f;
            }
            break;
        }
        {
            u8 c = hero_us.landed_frames;
            if (c != 0) {
                hero_us.landed_frames = c + 1;
            } else if ((hero_us.air_frames == 0) && (hero_us.past_jump_apex != 0)) {
                s32 k;
                hero_us.landed_frames = 1;
                k = (s32)hero_us.jump_land_key + 3;
                if (hero_us.anim_frame < hero_us.jump_land_frame) {
                    hero_anim_set((cur->cur_seq), k, 5.0f);
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            if ((s32)(cur->cur_key) < (s32)hero_us.jump_land_key) {
                s32 k;
                hero_us.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, -1.0f);
                k = (s32)hero_us.jump_land_key + 3;
                if ((hero_us.anim_rate > 0.8f) && (hero_us.frames_to_land < 5)) {
                    hero_anim_set((cur->cur_seq), k, (f32)(hero_us.frames_to_land + 2));
                }
                if (hero_us.anim_rate > 2.5f) {
                    hero_us.anim_rate = 2.5f;
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
            }
            if ((s32)hero_us.anim_frame == (s32)hero_us.jump_land_frame) {
                *(s32 *)&hero_us.anim_rate = 0;
            }
        }
        if ((hero_us.state == 0xAC) && ((hero_us.landed_frames != 0) || ((hero_us.past_jump_apex != 0) && (hero_us.ground_frames != 0))) && (hero_us.health <= 0)) {
            hero_change_state_vidcomic_us(0x9F, 1);
            break;
        }
        if ((hero_us.landed_frames != 0) && (hero_us.land_lockout == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 7, 0, 0) != 0) && (hero_us.air_frames < 4)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic_us(0xA2, 1);
            break;
        }
        if ((hero_us.past_jump_apex != 0) && (hero_us.ground_frames != 0)) {
            if (hero_us.stick_mag > 0.2f) {
                hero_change_state_vidcomic_us(0x9B, 1);
            } else {
                hero_change_state_vidcomic_us(0x9A, 0);
            }
        }
        break;
    }
    case 0x9B:
        if (hero_us.land_lockout != 0) {
            hero_change_state_vidcomic_us(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0xA2, 1);
            break;
        }
        if ((hero_us.land_lockout == 0) && (hero_us.ground_frames != 0) && (pad_pressed_within(0x80, 0xD, 0, 0) != 0)) {
            if (hero_us.vidcomic_weapon_moby != 0) {
                moby_remove_us(hero_us.vidcomic_weapon_moby);
            }
            hero_us.vidcomic_weapon_moby = 0;
            hero_change_state_vidcomic_us(0x9D, 1);
            break;
        }
        if ((hero_us.air_frames >= 5) && ((hero_us.ground_clearance > 0.8f) || (hero_us.ground_slope > DEG_TO_RAD(50.0f)))) {
            hero_change_state_vidcomic_us(0x9C, 1);
            break;
        }
        if (hero_us.air_frames != 0) {
            break;
        }
        if (hero_pad_us->held & 8) {
            hero_change_state_vidcomic_us(0xA3, 1);
        }
        if (fabs_asm(hero_us.stick_x) < 0.17f) {
            hero_change_state_vidcomic_us(0x9A, 1);
        }
        break;
    case 0xA6:
        if ((hero_us.air_frames >= 5) && (hero_us.ground_clearance > 0.8f)) {
            hero_change_state_vidcomic_us(0x9C, 1);
            break;
        }
        if ((hero_us.state_timer >= 0x1F) && (hero_us.speed < NTSC_FRAME_TIME) && (hero_us.unk_1B20 == 0)) {
            hero_change_state_vidcomic_us(0x9A, 1);
            break;
        }
        if (hero_us.unk_1B22 != 0) {
            hero_change_state_vidcomic_us(0x9A, 1);
        }
        break;
    case 0x51:
        if (hero_us.anim_flags & 2) {
            if (hero_us.body_moby->cur_seq != 1) {
                hero_anim_set(1, 0, 12.0f);
            } else if (rand_range_us(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 8.0f);
            }
        }
        if ((hero_pad_us->held & hero_pad_button_for(pad_button_for_us(4, 0)))
            && ((hero_us.body_kind != 0) || (camera_setting_us[0] != 2) || (hero_us.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic_us(1, 1);
            break;
        }
        if (hero_us.air_frames != 0) {
            hero_change_state_vidcomic_us(0x53, 1);
            break;
        }
        if (hero_us.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x54, 1);
            break;
        }
        if (hero_pad_us->pressed & 0x20) {
            hero_change_state_vidcomic_us(0x59, 1);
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
        hero_stick_move_vidcomic(0, 1.0f);
        if (((hero_us.stick_mag > 0.22f) == 0)) {
            break;
        }
        if (hero_us.speed_target > 0.0f) {
            hero_change_state_vidcomic_us(0x52, 1);
        }
        break;
    case 0x57:
        if (hero_us.state_timer >= 0x12D) {
            hero_death_done_us();
        }
        if (hero_us.on_no_jump_ground == 0) {
            if (hero_us.air_frames != 0) {
                hero_change_state_vidcomic_us(0x53, 1);
            } else {
                hero_change_state_vidcomic_us(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((hero_us.state_timer >= 0x2E) && !(hero_pad_us->held & 0x20)) {
            hero_change_state_vidcomic_us(0x51, 0);
            hero_anim_set(1, 0, 20.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x54, 1);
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
            hero_ticks_to_apex((f32 *)&hero_us.pos, (f32 *)&hero_us.intended_vel, &spA0, hero_us.air_gravity);
            hero_anim_rate_to_frame(hero_us.jump_peak_frame, (f32)spA0, hero_us.jump_anim_retime_scale, 0.25f);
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
                s32 k;
                hero_us.landed_frames = 1;
                k = (s32)hero_us.jump_land_key + 3;
                if (hero_us.anim_frame < hero_us.jump_land_frame) {
                    hero_anim_set((cur->cur_seq), k, 6.0f);
                }
            }
        }
        if (hero_us.landed_frames != 0) {
            hero_us.anim_rate = 1.0f;
        } else if (hero_us.past_jump_apex != 0) {
            if ((s32)(cur->cur_key) < (s32)hero_us.jump_land_key) {
                s32 k;
                hero_us.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero_us.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero_us.jump_land_frame, (f32)hero_us.frames_to_land, hero_us.jump_anim_retime_scale, -1.0f);
                k = (s32)hero_us.jump_land_key + 1;
                if (hero_us.anim_rate > 1.8f) {
                    hero_anim_set((cur->cur_seq), k, (f32)(hero_us.frames_to_land + 2));
                }
                if (hero_us.anim_rate < 0.2f) {
                    hero_us.anim_rate = 0.2f;
                }
                if (hero_us.anim_rate > 2.7f) {
                    hero_us.anim_rate = 2.7f;
                }
            }
            if ((s32)hero_us.anim_frame == (s32)hero_us.jump_land_frame) {
                *(s32 *)&hero_us.anim_rate = 0;
            }
        }
        if ((hero_us.landed_frames != 0) && (hero_us.land_lockout == 0) && (hero_us.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for_us(0x40, 0), 4, 0, 0) != 0) && (hero_us.air_frames < 4)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic_us(0x54, 1);
            break;
        }
        if (hero_us.landed_frames >= 2) {
            hero_us.camera_request = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if ((hero_us.speed_target > hero_walk_speed_threshold_vidcomic_us) && (hero_us.stick_mag > 0.5f) && (hero_us.on_no_jump_ground == 0) && (hero_us.land_lockout == 0) && (angle_between_us(hero_us.move_angle, hero_us.rot.z) < 1.5707964f)) {
                hero_change_state_vidcomic_us(0x52, 1);
            } else if (hero_us.landed_frames >= 0xD) {
                hero_change_state_vidcomic_us(0x51, 1);
            }
        }
        if ((hero_us.ground_clearance > 2.0f) && (hero_us.past_jump_apex != 0) && (hero_us.state_timer >= 0x29)) {
            hero_change_state_vidcomic_us(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (hero_us.air_frames == 0) {
            if (hero_us.vel.z < -0.15f) {
                hero_us.vel.z = -0.15f;
            }
            if (hero_us.intended_vel.z < -0.15f) {
                hero_us.intended_vel.z = -0.15f;
            }
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x56, 1);
            } else if ((hero_us.stick_mag > 0.5f) && (hero_us.state_timer < 0x28) && (hero_us.land_lockout == 0)) {
                hero_change_state_vidcomic_us(0x52, 1);
            } else {
                hero_change_state_vidcomic_us(0x51, 0);
                hero_anim_set(0x16, 0, -1.0f);
                hero_us.anim_rate = 0.35f;
                hero_us.land_lockout = 0x14;
            }
        }
        break;
    case 0x52:
        hero_us.anim_rate = hero_us.speed_own_a * hero_disguise_anim_rate_scale_vidcomic_us;
        if (hero_us.anim_rate < 1.0f) {
            hero_us.anim_rate = 1.0f;
        }
        if ((hero_us.air_frames >= 5) && ((hero_us.ground_clearance > 0.8f) || (hero_us.ground_slope > DEG_TO_RAD(50.0f)))) {
            hero_change_state_vidcomic_us(0x53, 1);
            break;
        }
        if (hero_us.land_lockout != 0) {
            hero_change_state_vidcomic_us(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for_us(0x40, 0), 8, 0, 0) != 0) {
            hero_change_state_vidcomic_us(0x54, 1);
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
            hero_change_state_vidcomic_us(0x59, 1);
            break;
        }
        if ((hero_us.air_frames == 0) && (hero_us.stick_mag < 0.17f)) {
            hero_change_state_vidcomic_us(0x51, 1);
        }
        break;
    case 0x55:
        if ((hero_us.state_timer >= 0x20) && (hero_us.air_frames != 0) && (hero_us.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic_us(0x53, 1);
            break;
        }
        if (hero_us.anim_flags & 2) {
            hero_change_state_vidcomic_us(0x51, 1);
            break;
        }
        if (hero_us.state_timer >= 0x2E) {
            if (hero_us.health <= 0) {
                hero_change_state_vidcomic_us(0x56, 1);
            } else {
                hero_change_state_vidcomic_us(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((hero_us.body_kind == 0) && ((hero_us.firing_held == 0) || (hero_us.look_cam_ready != 0))) {
            if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                hero_anim_set(0xD, 0, 8.0f);
            } else {
                hero_anim_set(hero_l30_idle_sequence(1), 0, 8.0f);
            }
        }
        if (!(hero_pad_us->held & pad_button_for_us(4, 0))) {
            if (hero_us.state == 0x1D) {
                s32 anim;
                hero_change_state_vidcomic_us(0, 0);
                anim = hero_l30_idle_sequence(1);
                if (hero_us.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 8.0f);
                }
            }
            D_L30_001D60F8_004D34B0 = 0;
        }
        break;
    case 0x22:
        if (hero_us.anim_frame > 19.0f) {
            if (pad_pressed_within(pad_button_for_us(0x40, 0), 11, 0, 0) != 0) {
                if (hero_pad_us->held & pad_button_for_us(8, 0)) {
                    hero_crouch_jump_us();
                    break;
                }
                hero_change_state_vidcomic_us(7, 1);
                break;
            }
        }
        if (hero_us.anim_frame >= 21.0f) {
            hero_change_state_vidcomic_us(0, 0);
        }
        break;
/*NEXT*/
    default:
        break;
    }
end:
    if (state0 != hero_us.state_type) {
        hero_sounds_stop();
    }
    {
        s32 prev = hero_us.prev_state;
        if (((prev == 0x3C) && (hero_us.state != 0x3D)) || ((prev == 0x3D) && (hero_us.prop_moby != 0))) {
            hero_show_back_mobys();
        }
    }
    if (sub0 != hero_us.substate) {
        hero_us.substate_frames = 0;
    }
    if (anim0 != (cur->cur_seq)) {
        hero_us.anim_frames_played = 0;
    }
}
/* localdecomp:end func_L30_004D34B0 */
