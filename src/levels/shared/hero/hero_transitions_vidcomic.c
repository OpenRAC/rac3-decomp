#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/weapon.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/pad.h"
#include "structs/aquatos_records.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L30_004D7368 */
/*
 * Hero fields are read through the `hero` array, which gives retail's per-block `addiu
 * $x,$s3,%lo(`hero`)`; the vector library's VU0 adds, quadword zero and abs.s come from
 * include/vu0.h, and qcopy is the library's plain quadword copy (its pointer parameters are what
 * keeps &v10 in a saved register across calls). `hero_position` (the hero's position, +0x80) and
 * `hero_walk_speed_tunables` are small-data symbols (docs/GLOBALS.md). The file needs
 * -mvu0-use-vf0-vf2 and @ps2as, and its div.s padding row (config/levels/divs_nops.txt).
 */
#include "vu0.h"

/* KEPT: these accesses go through a type of their own; the named field moves instructions. */
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern struct Pad *hero_pad;
extern u8 item_weapon_rows[];
extern struct Hero hero;
extern u8 hero_position[] __attribute__((section(".sdata")));
extern u8 camera_setting[];
extern u8 D_00143A05[];
extern s32 gravity_cylinder_mode;
extern f32 level_death_height;
extern s32 message_slots __attribute__((section(".data")));
extern s32 game_mode_frames;
extern u8 hero_fidget_table[];
extern struct HeroJointSpring hero_joint_springs[];
extern u8 weapon_table_vidcomic[];
extern struct CameraTransform camera_transform_vidcomic[];
s32 timer_tick(void *);
f32 vec_distance(void *, void *);
f32 angle_between(f32 a0, f32 a1);
void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
void quick_select_ring_init(u8 *object);
void quick_select_ring_update(s8 *);
s32 quick_select_ring_draw(s8 *);
void clank_ring_init(void *a0);
void clank_ring_update(u8 *object);
void clank_ring_draw();
void moby_anim_blend(u8 *object, s32 animation, s32 frame, s32 rate);
s32 rand_int(s32 a0, s32 a1);
s32 pad_button_for(s32, s32);
void hud_bolts_show(s32 argument);
void hud_health_show(s32 argument);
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
s32 hero_glove_throw_check(void);
s32 hero_attack_start(void);
s32 hero_walk_jump(s32 arg0, s32 arg1);
void hero_show_back_mobys(void);
s32 hero_fidget_pick(s32 *selected);
void hero_lock_on(void);
void hero_quick_switch_button(void);
void hero_quick_switch(void);
void clank_fidget(void);
void hero_anim_set(s32 a0, s32 a1, f32 f12);
void hero_clear_queued_sequence(void);
s32 hero_pad_button_for(s32);
s32 hero_handle_hit_vidcomic(s32);
s32 hero_change_state_vidcomic(s32, s32);
void timer_tick_short(void *);
void hero_death_done(void);
s32 moby_is_wrench(struct Moby *);
s32 hero_camera_allowed(void);
void hero_change_to_idle_vidcomic(s32);
void hero_walk_target(void);
f32 hero_ticks_to_land(f32 time, f32 acceleration, f32 height);
void hero_anim_rate_to_frame(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
s32 hero_crouch_jump(void);
void hero_anim_jump_next_step(s32 value);
extern struct HeroAttackRow hero_attack_rows[];
extern s32 hero_walk_start_keyframes[2];
__asm__(".extern D_L30_001DBCC0, 8");
s32 hero_ground_ahead(void);
f32 vec_length_xy(void *);
s32 hero_skid_exit(void);
void hero_walk_anim(void);
void vec_clamp_length(f32 *, f32);
s32 hero_play_sound(s32 index, s32 flags);
f32 vec_length(void *);
s32 hero_wall_probe(f32 *out, f32 scale, f32 amount);
void moby_point_position(s8 *a0, s32 a1, s8 *a2);
void *particle_spawn_jet(s8 *object, void *position, f32 *velocity, s32 *config, s32 flag);
f32 vec_distance_xy(void *, void *);
extern s32 hero_jet_puff_config_first_vidcomic[2];
__asm__(".extern D_L30_001DBB50, 8");
extern s32 hero_jet_puff_config_second_vidcomic[2];
__asm__(".extern D_L30_001DBB60, 8");
extern s32 level_custom_gravity;
extern u8 sound_slots_base[];
void sound_stop(s32 a0);
void moby_set_triggered(u8 *entity, s32 enabled);
void mat3_from_euler_vu0(f32 *, f32 *);
void vec_rotate_by_matrix(f32 *, f32 *, f32 *);
s32 coll_sphere_push(void *, s32, void *, f32);
f32 fast_cos(f32);
f32 fast_sin(f32);
s32 coll_line(void *, void *, s32, void *, s32);
void vec_set_length(void *, void *, f32);
f32 ballistic_launch_vz(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
f32 jump_apex_height(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 angle_add(f32 a0, f32 a1);
s32 spline_advance(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
void vec_scale(void *, void *, f32);
s32 rail_nearest(s8 *, void **, vu0_q *, void *, void *, s32 *, void *, s32, s32);
s32 spline_nearest(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
f32 hero_up_component(s8 *in);
f32 hero_ticks_to_apex(f32 *a0, f32 *a1, s32 *out, f32 scale);
s32 anim_frame_crossed(f32);
extern s32 level_current;
void wrench_spark_burst(void *, s32);
s32 hero_detect_ledge(s8 *, s8 *, s8 *);
void hero_footstep_with_delayed_entry(void);
void configure_hero_point_effect_emission(s16, u8, u8, u8, f32, f32);
void hero_set_up_component(void *dst, void *src, f32 k);
extern u8 item_owned[];
extern f32 hero_walk_speed_threshold_vidcomic;
extern s32 hero_walk_start_keyframe_second;
s32 hero_flip_window(void);
s32 hero_strafe_side(void);
void hero_sound_stop(s32);
void hero_water_splash(s32 dust, s32 debris, s32 model);
f32 approach_float(f32 *value, f32 target, f32 step);
void hero_land_transitions(void);
extern f32 hero_walk_speed_tunables[2];
f32 rand_range(f32 a0, f32 a1);
void hero_item_switch(s32);
extern f32 hero_disguise_anim_rate_scale;
__asm__(".extern D_L30_001DBBD0, 4");
extern u8 D_L30_001D60F8;


s32 hero_enter_water(void);
s32 hero_leave_water(void);

void vidcomic_update_aim_pose(void);
void moby_remove(void *);
s32 vidcomic_find_ledge(s8 *, s8 *, s8 *);
f32 fast_atan2(f32, f32);
void pad_history_clear(s32);
f32 raycast_down_height_front(void *, s32, s32, f32);
s32 vidcomic_wall_jump_ready(void);
s32 vidcomic_armed_sequence(s32);
s32 vidcomic_pick_fidget(s32 *);
void vidcomic_start_swing(void);
void vidcomic_melee_hit(void);
extern u8 vidcomic_fidget_slots[];
extern f32 D_L30_001E2248[];

/* Copies one 16-byte vector from src to dst. */
static __inline__ void qcopy_4D7368(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

/* The hero's per-frame state dispatcher in the vid-comic levels. After the shared checks
   (attacks, water, lock-on, quick switch, the weapon ring and long falls) it switches on the
   hero's state and picks the next one from the pad, timers and surroundings, also steering the
   hero's animation and its rate. It is hero_transitions with extra states 0x9A to 0xAD for these
   levels. */
void hero_transitions_vidcomic(void) {
    f32 vec_a[4] __attribute__((aligned(16)));
    f32 vec_b[4] __attribute__((aligned(16)));
    f32 puff_velocity[4] __attribute__((aligned(16)));
    f32 rotation_matrix[4] __attribute__((aligned(16)));
    f32 rotation_matrix_row1[4] __attribute__((aligned(16)));
    f32 rotation_matrix_row2[4] __attribute__((aligned(16)));
    s32 fidget_index;
    s32 unused_press_age;
    s32 rail_segment;
    f32 rail_offset;
    void *found_rail;
    s32 sp80;
    s32 sp84;
    s32 found_rail_wraps;
    s32 apex_ticks_rail;
    s32 apex_ticks_state_3e;
    s32 apex_ticks_jump;
    s32 press_age;
    s32 apex_ticks_state_45;
    s32 apex_ticks_state_54;
    s32 vidcomic_fidget_index;
    s32 apex_ticks_state_a2;
    struct Moby *ratchet_moby;
    s32 entry_state_type;
    s32 entry_substate;
    s32 entry_sequence;

    ratchet_moby = hero.body_moby;
    entry_state_type = hero.state_type;
    entry_substate = hero.substate;
    entry_sequence = (ratchet_moby->cur_seq);
    if (hero.giant_clank != 0) {
        hero_handle_hit_vidcomic(0);
    } else if (hero_handle_hit_vidcomic(1) != 0) {
        goto end;
    }
    hero_lock_on();
    if (hero.health <= 0) {
        if ((hero.state == 0) || (hero.state == 2)) {
            hero_change_state_vidcomic(0x39, 1);
            goto end;
        }
    }
    if (hero_attack_start() != 0) {
        goto end;
    }
    if (hero_enter_water() != 0) {
        goto end;
    }
    if (hero_leave_water() != 0) {
        goto end;
    }
    if (hero_glove_throw_check() != 0) {
        goto end;
    }
    if (((hero_pad->pressed & 0x10) || (hero_pad->menu_pressed & 0x10)) && (hero.item_slots[0].unk_3C != 2) && (message_slots == 0) && (D_00143A05[1] == 0) && (game_mode_frames >= 8) && (hero.state != 0x58)) {
        if (((hero.no_firing == 0) || (hero.body_kind == 1) || (hero.item_unlock_timer != 0))
            && ((hero.item_select_blocked == 0) || (hero.body_kind == 1) || (*(s16 *)&hero.item_unlock_timer != 0))) {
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
    if (hero.pos.z < level_death_height) {
        if ((hero.ground_clearance > 2.0f) && (hero.body_kind != 2) && (hero.state != 0x79)) {
            hero_change_state_vidcomic(0x79, 1);
            goto end;
        }
    }
    switch (hero.state) {
    case 0x0:
    {
        s32 not_crouching;
        s32 anim;
        struct Moby *obj;
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        hero_clear_queued_sequence();
        if (hero.unk_2877 != 0) {
            hero_change_state_vidcomic(0x87, 1);
            break;
        }
        not_crouching = hero.strafe_flag_wade == 0;
        {
        s32 one = 1;
        hero.lockon_strafe_back = 0;
        if (hero.item_slots[3].state == 2) {
            obj = hero.item_slots[3].moby;
            if ((obj != 0) && (obj->anim_flags & 2) && (obj->cur_seq != one)) {
                moby_anim_blend((u8 *)obj, one, 0, 6);
            }
            obj = hero.item_slots[3].moby2;
            if ((obj != 0) && (obj->anim_flags & 2) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 6);
            }
        }
        }
        if ((hero_joint_springs[3].angles.z > 0.61086524f) || (hero_joint_springs[3].angles.y > 0.43633232f)) {
            obj = hero.item_slots[3].moby;
            if ((obj != 0) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 0xA);
            }
            obj = hero.item_slots[3].moby2;
            if ((obj != 0) && (obj->cur_seq != 1)) {
                moby_anim_blend((u8 *)obj, 1, 0, 0xA);
            }
        }
        anim = hero_sequence_passthrough((ratchet_moby->cur_seq));
        if ((anim == hero_l30_idle_sequence(0)) && not_crouching && (hero.item_slots[0].item != 0x12)) {
            if (hero_fidget_pick(&fidget_index) != 0) {
                struct HeroTransitionsVidcomicRecord *rec;
                hero.unk_27F8 = fidget_index;
                hero.fidget_cooldown = 0x64;
                rec = hero_fidget_table + fidget_index * 0x70;
                (rec->unk_60) = (rec->unk_5C) * 50.0f;
                if ((rec->unk_44) != 0) {
                    hero_change_state_vidcomic(0x3C, 1);
                } else {
                    hero_anim_set((rec->sequence), 0, 10.0f);
                }
            }
        } else if (hero.anim_flags & 2) {
            s32 keep_sequence = 0;
            if ((hero.firing != 0) && (hero.firing_held != 0) && ((hero.body_moby->cur_seq == hero.rest_sequence) || (hero.fire_layers != 0))) {
                keep_sequence = 1;
            }
            if (keep_sequence == 0) {
                hero.firing = 0;
                if (hero_l30_idle_sequence(0) == 0x4A) {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
                } else {
                    hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                }
            }
        }
        if (hero.state_timer >= 9) {
            struct Moby *second_item_moby = (struct Moby *)hero.item_slots[3].moby2;
            if ((second_item_moby != 0) && (second_item_moby->cur_seq == 1) && (timer_tick(&hero.clank_fidget_delay) != 0) && (hero_joint_springs[3].angles.z < 0.55850536f) && (hero_joint_springs[3].angles.y < 0.34906584f) && (hero.item_slots[3].state == 2)) {
                hero.clank_fidget_delay = rand_int(0x5C, 0xE1);
                clank_fidget();
            }
        }
        if ((hero.firing != 0) && (hero.anim_changing == 0) && (hero.firing_held != 0) && (hero.gun_points_up == 0)
            && ((camera_setting[0] != 1) || (fabs_asm(hero.look_cam_pitch) < 0.17453292f))) {
            s32 slot = hero_item_in_slot(0);
            if (slot != hero.unk_2834) {
                hero_fire_stop();
            } else {
                s32 item_sequence = ((struct WeaponRow *)weapon_table_vidcomic)[item_weapon_rows[slot]].fire_anim;
                if (hero.body_moby->cur_seq != item_sequence) {
                    if (hero.fire_layers != 0) {
                        hero.fire_layers_fade = 1;
                    }
                    hero.rest_sequence = item_sequence;
                    hero_anim_set(item_sequence, 0, -4.0f);
                }
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.on_no_jump_ground != 0) && (hero.frames_off_any == 0)) {
            hero_change_state_vidcomic(0x7B, 1);
            break;
        }
        if ((hero.air_frames >= 4) && (hero.ground_clearance > 0.4f)) {
            if ((hero.prev_state != 8) || (hero.state_timer >= 0xC)) {
                hero_change_state_vidcomic(6, 1);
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
            hero_change_state_vidcomic(0x73, 1);
            break;
        }
        if ((hero_pad->held & pad_button_for(8, 0)) && (hero.ground_frames != 0)) {
            if ((hero.body_moby->cur_seq != 0x1A) || !(hero.anim_frame < 108.0f)) {
                hero_change_state_vidcomic(4, 1);
                break;
            }
        }
        if (hero.rail_found != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if ((hero.strafe_flag_wade != 0) && (hero.ground_slope > 0.08726646f)) {
            hero_change_state_vidcomic(0x2E, 1);
            break;
        }
        {
            s32 go = 1;
            s32 strafe_turning;
            if (((hero.prev_state == 1) || (hero.prev_state == 0x1D)) && (hero.state_timer < 0x14) && (hero.gravity_boots_on != 1)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if ((angle_between(hero.move_angle, camera_transform_vidcomic->yaw) > 1.2217305f) && (vec_distance(&hero.pos, camera_transform_vidcomic) < 2.5f)) {
                    go = 0;
                }
            }
            strafe_turning = hero_strafe_off_camera(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((strafe_turning != 0) || (hero.stick_mag > 0.22f)) {
                s32 side = hero.ground_sound_class;
                hero_footstep_sound(side, 0, 0, 0x1E);
                hero_footstep_sound(side, 1, 0, 0x1E);
                hero_change_state_vidcomic(2, 1);
            }
        }
        break;
    }
    case 0x3C:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((hero.air_frames != 0) || (hero_pad->held & pad_button_for(0x40, 0)) || (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0x3D, 1);
            break;
        }
        hero_walk_target();
        if (hero.speed_target > 0.0f) {
            hero_change_state_vidcomic(0x3D, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_show_back_mobys();
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x3D:
        if (hero.state_timer < 8) {
            break;
        }
        hero_show_back_mobys();
        if (hero.air_frames != 0) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if (hero_walk_jump(6, 0) != 0) {
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        hero_walk_target();
        if (hero.speed_target > 0.0f) {
            hero_change_state_vidcomic(2, 1);
            break;
        }
        hero_change_state_vidcomic(0, 1);
        break;
    /* These states wait for the running sequence to end (flag 0x2 at hero +0xC08), then finish
       through hero_death_done. */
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
    case 0x81:
        if (hero.state_timer < 0xB8) {
            break;
        }
        hero_death_done();
        return;
    case 0x50:
        if (hero.state_timer < 0xB8) {
            break;
        }
        hero_death_done();
        return;
    case 0x32:
    case 0x34:
    {
        u32 cur_state = hero.state;
        if (cur_state == 0x32) {
            f32 h;
            hero.anim_rate = hero.speed * 12.5f;
            if (hero.anim_rate < 0.25f) {
                hero.anim_rate = 0.25f;
            }
            if (hero.anim_rate > 0.75f) {
                hero.anim_rate = 0.75f;
            }
            if ((hero.state == cur_state) && !(hero_pad->held & 0xC0) && ((h = hero.anim_frame) > 9.0f) && (h < 19.0f) && (hero.substate != 1) && (hero.stick_mag < 0.1f) && (hero.speed < 0.040000003f)) {
                hero_change_state_vidcomic(0x33, 1);
                break;
            }
        }
        if ((hero.pack_moves_locked == 0) && (hero_pad->held & 0xA)) {
            if ((hero.state == 0x32) && (hero.state_timer >= 0x12)) {
                hero_change_state_vidcomic(0x34, 1);
                break;
            }
        } else if (hero.state == 0x34) {
            if (hero.stick_mag > 0.5f) {
                hero_change_state_vidcomic(0x32, 1);
                break;
            }
        }
        if (hero.state == 0x34) {
            s32 buttons = hero_pad->held;
            if (!(buttons & 0xC0) && (hero.substate != 1) && (hero.stick_mag < 0.7f) && !(buttons & 0xA)) {
                hero_change_state_vidcomic(0x33, 1);
            }
        }
        break;
    }
    case 0x33:
    {
        s32 buttons;
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq != 0x37)) {
            hero_anim_set(0x37, 0, 9.0f);
        }
        if ((hero.stick_mag > 0.2f) || ((buttons = hero_pad->held) & 0xC0) || ((hero.pack_moves_locked == 0) && (buttons & 0xA))) {
            if (hero.pack_moves_locked != 0) {
                hero_change_state_vidcomic(0x32, 1);
            } else if (hero_pad->held & 0xA) {
                hero_change_state_vidcomic(0x34, 1);
            } else {
                hero_change_state_vidcomic(0x32, 1);
            }
        }
        break;
    }
    case 0x36:
        if ((hero.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (hero.state_timer >= 9)) {
            hero_change_state_vidcomic(0x12, 1);
            break;
        }
        hero.item_select_blocked = 1;
        if ((hero.no_dive_timer == 0) && (hero.body_moby->pclass->sequences[54] != 0)) {
            if ((pad_pressed_within(0x80, 6, 0, 0) != 0) || ((hero.pack_moves_locked == 0) && (pad_pressed_within(0xA, 6, 0, 0) != 0))) {
                if (hero.pack_moves_locked != 0) {
                    hero_change_state_vidcomic(0x32, 1);
                } else if (hero_pad->held & 0xA) {
                    hero_change_state_vidcomic(0x34, 1);
                } else {
                    hero_change_state_vidcomic(0x32, 1);
                }
                break;
            }
        }
        if ((hero.wading != 0) && (hero.water_depth < 0.4f) && (hero_change_state_vidcomic(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
        }
        if ((hero.stick_mag > 0.2f) && (hero.state_timer >= 9)) {
            hero_change_state_vidcomic(0x35, 1);
        }
        break;
    case 0x35:
        if ((hero.jump_lockout_timer == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x12, 1);
            break;
        }
        if ((hero.no_dive_timer == 0) && (hero.body_moby->pclass->sequences[54] != 0) && (pad_pressed_within(0x80, 6, 0, 0) != 0)) {
            if (hero.pack_moves_locked != 0) {
                hero_change_state_vidcomic(0x32, 1);
            } else if (hero_pad->held & 0xA) {
                hero_change_state_vidcomic(0x34, 1);
            } else {
                hero_change_state_vidcomic(0x32, 1);
            }
            break;
        }
        if ((hero.wading != 0) && (hero.water_depth < 0.7f)) {
            hero_change_state_vidcomic(0x75, 0);
            hero_anim_set((*(s32 *)&hero.body_moby->pclass->sequences[80] == 0) ? 3 : 0x50, 0, 14.0f);
            hero.intended_vel.z = 0;
            hero.vel.z = 0;
        }
        if ((hero.stick_mag < 0.1f) && (hero.speed == 0.0f) && (hero.surface_still_timer == 0)) {
            hero_change_state_vidcomic(0x36, 1);
        }
        break;
    case 0x78:
        if (hero.health <= 0) {
            hero_change_state_vidcomic(0x6C, 1);
            hero_anim_set(0x4F, 0x28, 15.0f);
        } else if (hero.anim_flags & 2) {
            hero_change_state_vidcomic(0x33, 1);
        } else if (hero.state_timer >= 0x2B) {
            hero_change_state_vidcomic(0x33, 0);
        }
        break;
    case 0x77:
        if (hero.health <= 0) {
            hero_change_state_vidcomic(0x6C, 1);
            hero_anim_set(0x4F, 0x25, 15.0f);
        } else if (hero.state_timer >= 0x2B) {
            hero_change_state_vidcomic(0x36, 0);
        }
        break;
    case 0x1:
    {
        struct Moby *hand_moby;
        s32 ok;
        s32 timed_out;
        s32 anim;
        if ((hero.body_kind == 0) && ((hero.firing_held == 0) || (hero.look_cam_ready != 0))) {
            if (hero_pad->held & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                s32 a = hero_l30_idle_sequence(1);
                if (hero.body_moby->cur_seq != a) {
                    hero_anim_set(a, 0, 7.0f);
                }
            }
        }
        hand_moby = hero.item_slots[0].moby;
        ok = 1;
        if ((hand_moby != 0) && (moby_is_wrench(hand_moby) != 0)) {
            if ((hand_moby->state) != 0) {
                if (hero_camera_allowed() == 0) {
                    ok = 0;
                }
            }
        }
        timed_out = 0;
        if (hero.look_cam_ready == 0) {
            timed_out = hero.state_timer >= 0x1A;
        }
        if ((!(hero_pad->held & pad_button_for(4, 0)) && ok) || timed_out) {
            if (hero.body_kind != 0) {
                hero_change_to_idle_vidcomic(0);
            } else if (hero_pad->held & pad_button_for(8, 0)) {
                hero_change_state_vidcomic(4, 1);
            } else {
                hero_change_state_vidcomic(0, 0);
                anim = hero_l30_idle_sequence(1);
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
                hero_change_state_vidcomic(0, 0);
            } else {
                hero_change_state_vidcomic(0, 1);
            }
        }
        break;
    case 0x14:
    {
        struct HeroTransitionsVidcomicRecord *rec;
        s32 press_window;
        if (hero.state == 0x14) {
            s32 n = hero_ticks_to_land(60.0f, 0.052f, -1.0f);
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
        rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows[hero.attack_record];
        press_window = ((s32)hero.anim_frame - (rec->unk_0C)) * 2;
        if ((f32)(rec->unk_14) < hero.anim_frame) {
            if (hero.anim_changing != 0) {
                break;
            }
            if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                if (!(hero_pad->held & pad_button_for(8, 0))) {
                    hero_change_state_vidcomic(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if ((hero.anim_changing == 0) && ((f32)(rec->lim) < hero.anim_frame)) {
            hero_change_state_vidcomic(0, 0);
        }
        break;
    }
    case 0x13:
    case 0x15:
    {
        struct HeroTransitionsVidcomicRecord *rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows[hero.attack_record];
        s32 press_window = ((s32)hero.anim_frame - (rec->unk_0C)) * 2;
        u32 cur_state = hero.state;
        s32 lim;
        f32 h;
        if (cur_state == 0x15) {
            press_window = 7;
        }
        if ((f32)(rec->unk_14) < hero.anim_frame) {
            if (hero.anim_changing != 0) {
                goto tail13;
            }
            if ((cur_state != 0x15) || (hero.gravity_boots_on != 1)) {
                if (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) {
                    if (!(hero_pad->held & pad_button_for(8, 0))) {
                        hero_change_state_vidcomic(7, 1);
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
        if ((hero.anim_frame > 34.0f) && (hero.stick_mag > 0.9f)) {
            hero_change_state_vidcomic(2, 0);
            if (hero.state == 2) {
                hero_anim_set(3, hero_walk_start_keyframes[hero.substate], 11.0f);
            }
            break;
        }
        if (hero.anim_changing != 0) {
            goto tail13;
        }
        lim = (rec->lim);
        h = hero.anim_frame;
        if ((f32)lim < h) {
            if (hero.stick_mag > 0.8f) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            if ((f32)(lim + 5) < h) {
                hero_change_state_vidcomic(0, 0);
                break;
            }
            if (hero.anim_flags & 2) {
                hero_change_state_vidcomic(0, 0);
            }
            break;
        }
    tail13:
        if ((hero.state == 0x15) && (hero.item_slots[0].item != 9) && (hero.item_slots[0].item != 0x7F)) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if ((hero.state == 0x15) && (hero.state_timer >= 0x54) && (hero.queued_anim_frame < 0x1A)) {
            hero_anim_jump_next_step(2);
            hero.queued_anim_frame = 0x1A;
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
                    hero_change_state_vidcomic(7, 1);
                    break;
                }
                if (hero_crouch_jump() != 0) {
                    break;
                }
            }
        }
        if ((hero.anim_changing == 0) && (hero.anim_frame > 37.0f)) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, 12.0f);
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
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 strafe_turning;
        u32 cur_state;
        if ((hero.run_start_blending != 0) && (((ratchet_moby->anim_time) > 0.9f) || ((ratchet_moby->prev_seq) != 0xFF))) {
            hero.run_start_blending = 0;
        }
        if ((hero.on_no_jump_ground != 0) && (hero.frames_off_any == 0)) {
            hero_change_state_vidcomic(0x7B, 1);
            break;
        }
        if ((hero.air_frames >= 6) && ((hero.prev_state_type != 0x12) || (hero.wading == 0)) && (hero.ground_clearance > 1.35f) && (hero_ground_ahead() == 0)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        n = 7;
        if (hero.walk_jump_window != 0) {
            n = 1;
        }
        if ((pad_pressed_within(pad_button_for(0x40, 0), n, 0, 0) != 0) && ((hero.air_frames < 7) || (hero.ground_clearance < 0.5f) || (hero.stuck_frames != 0))) {
            hero_stick_move_vidcomic(0, 1.0f);
            if (hero_walk_jump(n, 1) != 0) {
                break;
            }
            if (hero.stick_mag > 0.85f) {
                if ((hero.lockon_strafing == 0) && ((hero.look_cam_mode != 1) || (pad_pressed_within(0x28, 2, 0, 0) == 0))) {
                    hero_change_state_vidcomic(9, 1);
                } else {
                    hero_change_state_vidcomic(7, 1);
                }
            } else {
                hero_change_state_vidcomic(7, 1);
            }
            break;
        }
        if (hero.air_frames != 0) {
            break;
        }
        if (((hero.strafe_flag_wade == 0) || ((hero.speed_own_b < 0.040000003f) && (hero.ground_slope < 0.08726646f)))
            && (hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        if ((hero.strafe_flag_wade != 0) && (hero.state == 0x2E)) {
            f32 speed = vec_length_xy(&hero.vel);
            s32 anim;
            if ((hero.stick_mag < 0.17f) && ((hero.body_moby->cur_seq == 0x32) || (hero.body_moby->cur_seq == 0x7B) || (((anim = hero.body_moby->cur_seq) == hero_l30_idle_sequence(0)) && (hero.ground_slope > 0.08726646f))) && (hero.stick_idle_frames >= 8) && (hero.anim_changing == 0)) {
                hero_anim_set(0x54, 0, 12.0f);
            } else if ((hero.stick_mag > 0.3f) && (hero.body_moby->cur_seq != 0x32) && (hero.body_moby->cur_seq != 0x7B) && (hero.anim_changing == 0)) {
                if (((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero.lockon_strafe_back != 0)) {
                    hero_anim_set(0x7B, 0, 12.0f);
                } else {
                    hero_anim_set(0x32, 0, 12.0f);
                }
            } else if ((hero.body_moby->cur_seq == 0x54) && (hero.anim_changing == 0) && (hero.stick_mag < 0.17f) && (hero.ground_slope < 0.08726646f) && (speed < 0.034f)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 17.0f);
            }
        }
        cur_state = hero.state;
        if ((cur_state == 2) || (cur_state == 0x80)) {
            if (hero.strafe_flag_wade != 0) {
                hero_change_state_vidcomic(0x2E, 1);
            }
        } else if (cur_state == 0x2E) {
            if (hero.strafe_flag_wade == 0) {
                hero_change_state_vidcomic(2, 1);
            }
        }
        if (hero.strafe_flag_wade != 0) {
            if (((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero.lockon_strafe_back != 0)) {
                if (hero.body_moby->cur_seq == 0x32) {
                    hero_anim_set(0x7B, 0, 7.0f);
                }
            } else {
                if (hero.body_moby->cur_seq == 0x7B) {
                    hero_anim_set(0x32, 0, 6.0f);
                }
            }
        }
        cur_state = hero.state;
        if (cur_state == 2) {
            if (hero.wading != 0) {
                hero_change_state_vidcomic(0x75, 1);
            }
        } else if (cur_state == 0x75) {
            if (hero.wading == 0) {
                hero_change_state_vidcomic(2, 1);
            }
        }
        if (hero.rail_found != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        strafe_turning = hero_strafe_off_camera(0.034906585f);
        cur_state = hero.state;
        if (cur_state == 2) {
            if (((hero.stick_mag < 0.17f) || (hero.land_lockout != 0)) && (strafe_turning == 0) && ((hero.release_flag == 0) || (fabs_asm(hero.turn_left) < 0.017453292f))) {
                s32 anim;
                if (hero_skid_exit() != 0) {
                    break;
                }
                if (hero_change_state_vidcomic(0, 0) != 0) {
                    vec_clamp_length((f32 *)&hero.momentum, 0.030000001f);
                    if (hero.speed > 0.030000001f) {
                        hero.speed = 0.030000001f;
                    }
                    anim = hero_l30_idle_sequence(1);
                    if (anim == 0x4A) {
                        hero_anim_set(0x4A, 0, 12.0f);
                    } else {
                        hero_anim_set(anim, 0, -1.0f);
                    }
                }
            } else {
                hero_walk_anim();
            }
        } else if (cur_state == 0x2E) {
            if ((hero_pad->hands_off_stick != 0) && (vec_length_xy(&hero.intended_vel) < 0.001f) && (hero.ground_slope < 0.08726646f) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
            }
            if (((ratchet_moby->cur_seq) == 0x32) || ((ratchet_moby->cur_seq) == 0x7B)) {
                hero.anim_rate = (1.0f - hero.unk_3E0) * 2.0f;
                if (hero.anim_rate > 1.7f) {
                    hero.anim_rate = 1.7f;
                }
                if (hero.anim_rate < 0.75f) {
                    hero.anim_rate = 0.75f;
                }
            } else if ((ratchet_moby->cur_seq) == 0x54) {
                hero.anim_rate = hero.speed_own_a * 8.333333f;
                if (hero.anim_rate > 1.1f) {
                    hero.anim_rate = 1.1f;
                }
                if (hero.anim_rate < 0.3f) {
                    hero.anim_rate = 0.3f;
                }
            }
        } else if (cur_state == 0x75) {
            if ((hero_pad->hands_off_stick != 0) && (vec_length_xy(&hero.intended_vel) < 0.064f) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
            }
            hero.anim_rate = hero.speed_own_a * 29.166666f;
            if (hero.anim_rate < 0.6f) {
                hero.anim_rate = 0.6f;
            }
            if (hero.anim_rate > 1.05f) {
                hero.anim_rate = 1.05f;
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
            hero_change_state_vidcomic(3, 0);
            hero_anim_set(6, 4, 9.0f);
        } else if (hero.unk_984 != 0) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
        } else {
            if (hero.wall_hit != 0) {
                f32 a = vec_length(&hero.vel);
                if (a < vec_length(&hero.intended_vel) * 0.75f) {
                    hero_change_state_vidcomic(0x7C, 1);
                    break;
                }
                if (hero_wall_probe(0, 1.0f, 1.25f) != 0) {
                    hero_change_state_vidcomic(0x7C, 1);
                    break;
                }
            }
            *(vu0_q *)puff_velocity = 0;
            puff_velocity[0] = -0.10000001f;
            moby_point_position(hero.body_moby, 0x16, (s8 *)vec_a);
            moby_point_position(hero.body_moby, 0x17, (s8 *)vec_b);
            particle_spawn_jet(hero.body_moby, vec_a, puff_velocity, (s32 *)hero_jet_puff_config_first_vidcomic, 1);
            particle_spawn_jet(hero.body_moby, vec_a, puff_velocity, (s32 *)hero_jet_puff_config_second_vidcomic, 1);
            particle_spawn_jet(hero.body_moby, vec_b, puff_velocity, (s32 *)hero_jet_puff_config_first_vidcomic, 1);
            particle_spawn_jet(hero.body_moby, vec_b, puff_velocity, (s32 *)hero_jet_puff_config_second_vidcomic, 1);
        }
        break;
    }
    case 0x66:
        if (level_custom_gravity != 0) {
            if (vec_distance(&hero.pos, &hero.vidcomic_goal[0]) < 0.4f) {
                if (hero.speed_own_a < 0.054000005f) {
                    hero_change_state_vidcomic(0x68, 1);
                    break;
                }
                if ((hero.body_kind != 0) && (hero.speed_own_a >= 0.054000005f)) {
                    hero_change_state_vidcomic(0x67, 1);
                }
                break;
            }
        } else {
            if (vec_distance_xy(&hero.pos, &hero.vidcomic_goal[0]) < 0.3f) {
                if ((hero.speed_own_a < 0.054000005f) && (angle_between(hero.rot.z, hero.pose_target_yaw) < 0.034906585f)) {
                    hero_change_state_vidcomic(0x68, 1);
                    break;
                }
                if ((hero.body_kind != 0) && (hero.speed_own_a >= 0.054000005f)) {
                    hero_change_state_vidcomic(0x67, 1);
                }
                break;
            }
        }
        hero_walk_anim();
        break;
    case 0x67:
        if (hero.anim_flags & 2) {
            hero_change_state_vidcomic(0x66, 1);
        }
        break;
    case 0x68:
        if ((hero.anim_flags & 2) || (hero.pose_target_quick != 0)) {
            hero_change_state_vidcomic(0, 1);
        }
        if (level_custom_gravity != 0) {
            if (vec_distance(&hero.pos, &hero.vidcomic_goal[0]) > 0.4f) {
                hero_change_state_vidcomic(0x66, 1);
            }
        } else {
            if (vec_distance_xy(&hero.pos, &hero.vidcomic_goal[0]) > 0.3f) {
                hero_change_state_vidcomic(0x66, 1);
            }
        }
        break;
    case 0x6A:
    {
        s32 t = hero.sink_jump_count;
        if ((t < 3) && (((t * 6) + 8) < hero.state_timer) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &unused_press_age, 0) != 0)) {
            hero_change_state_vidcomic(0x6B, 1);
        }
        if (hero.pos.z < (hero.quicksand_height - 1.2f)) {
            hero_death_done();
            return;
        }
        if (hero.state_timer < 0x8F) {
            break;
        }
        hero_death_done();
        return;
    }
    case 0x7D:
        if (hero.pos.z < (hero.quicksand_height - 1.2f)) {
            hero_death_done();
            return;
        }
        if (hero.state_timer < 0x7E) {
            break;
        }
        hero_death_done();
        return;
    case 0x7E:
        if (hero.pos.z < (hero.quicksand_height - 1.2f)) {
            hero_death_done();
            return;
        }
        if (hero.state_timer < 0x54) {
            break;
        }
        hero_death_done();
        return;
    case 0x7F:
        if (hero.pos.z < (hero.quicksand_height - 0.8f)) {
            hero_death_done();
            return;
        }
        if (hero.state_timer < 0x7E) {
            break;
        }
        hero_death_done();
        return;
    case 0x72:
        if ((f32)hero_attack_rows[hero.attack_record].end < hero.anim_frame) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x30:
        if (((hero.on_burning_ground == 0) && (hero.unk_200 == 0)) || (hero.ground_clearance > 1.0f)) {
            s32 slot = hero.unk_2794;
            if (slot != -1) {
                struct HeroPosition *ent = (struct HeroPosition *)(sound_slots_base + slot * 0x80);
                if ((ent->unk_DC == hero.body_moby) && (ent->unk_64[108] != 0)) {
                    sound_stop(slot);
                }
            }
            hero.unk_2794 = -1;
            if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
                hero.momentum = hero.carried;
            }
        }
        break;
    case 0x3:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((hero.land_lockout == 0) && (hero_pad->pressed & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(7, 1);
            break;
        }
        if ((hero.land_lockout == 0) && (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(4, 1);
            break;
        }
        if ((hero.air_frames >= 8) && (hero.ground_clearance > 0.3f)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if (hero.rail_found != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if (!(hero.stick_mag > 0.2f) || (hero.land_lockout != 0)) {
            break;
        }
        if (hero_l30_idle_sequence(0) != 0x4A) {
            if (hero.speed == 0.0f) {
                hero_change_state_vidcomic(0, 0);
                break;
            }
        } else if ((hero.anim_frame > 10.0f) && (hero_change_state_vidcomic(0, 0) != 0)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 14.0f);
        }
        if (hero.stick_mag > 0.5f) {
            hero_change_state_vidcomic(2, 1);
        }
        break;
    case 0x4:
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if ((hero.state_timer >= 0xA) && !(hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0, 0);
            hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
            break;
        }
        if (hero.on_no_jump_ground != 0) {
            if (hero.frames_off_any == 0) {
                hero_change_state_vidcomic(0x7B, 1);
                break;
            }
        } else if (hero_crouch_jump() != 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 0xC, 0, 0) != 0) && (hero.item_slots[0].thrown == 0) && (hero.item_slots[0].item == 9)) {
            hero_change_state_vidcomic(0x15, 1);
        }
        if (hero.air_frames >= 8) {
            if ((hero.prev_state != 8) || (hero.state_timer >= 0xC)) {
                hero_change_state_vidcomic(6, 1);
            }
        }
        break;
    case 0x8F:
        if (hero.item_slots[0].item != 0xB) {
            hero_change_state_vidcomic(0, 1);
            break;
        }
        if (hero.unk_A9C != 0) {
            u8 *obj = hero.second_target;
            if (obj != 0) {
                moby_set_triggered(obj, 1);
            }
            hero_change_state_vidcomic(0x90, 1);
        }
        break;
    case 0x90:
        if (hero.state_timer >= 0x4C) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x23:
        if (hero.item_slots[0].item != 0xB) {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        hero_anim_rate_to_frame(10.0f, hero.target_arrival_frames, 0.5f, -1.0f);
        /* BUG: the second test is always true when the first is. */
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
                hero_change_state_vidcomic(0, 0);
                hero_anim_set(hero_l30_idle_sequence(0), 0, 25.0f);
                break;
            }
            if (hero.body_moby->cur_seq == 0xA) {
                hero_change_state_vidcomic(6, 0);
            } else {
                hero_change_state_vidcomic(6, 0);
                hero_anim_set(0xA, 0, 14.0f);
            }
            hero.fall_stickless_decel = 0.016800001f;
            hero.fall_gravity = 0.011600001f;
            hero.camera_request = 0;
        }
        break;
    }
    case 0x25:
        if (!(hero_pad->held & hero.item_slots[0].fire_button)) {
            hero.speed = hero.grapple_pull_speed;
            if (hero.speed > 0.14000002f) {
                hero.speed = 0.14000002f;
            }
            if (hero.ground_clearance < 0.4f) {
                hero_change_state_vidcomic(0, 1);
            } else {
                hero_change_state_vidcomic(6, 1);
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
                hero_change_state_vidcomic(0x2C, 1);
                hero.fall_stickless_decel = 0.0028000001f;
                hero.fall_gravity = 0.0108f;
            }
        }
        break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    {
        u32 cur_state;
        if (hero.state == 0x3E) {
            hero.grind_hit = 0;
        }
        if (hero.state == 0x2A) {
            hero.item_slots[0].unk_39 = 2;
        }
        if (hero.state != 0x3E) {
            s32 probe_hit = 0;
            if (hero.wall_hit != 0) {
                f32 half = 0.5f;
                f32 probe_height = 0.02f;
                if ((u32)(hero.state - 0x28) < 2) {
                    probe_height = 0.45f;
                }
                qzero(vec_a);
                vec_a[1] = -hero.rail_pitch;
                vec_a[2] = hero.rail_dir_yaw;
                mat3_from_euler_vu0(rotation_matrix, vec_a);
                *(vu0_q *)vec_b = 0;
                vec_b[0] = 0.25f;
                vec_b[2] = probe_height + half;
                vec_rotate_by_matrix(vec_b, vec_b, rotation_matrix);
                vec_add_ba(vec_b, vec_b, &hero.pos);
                probe_hit = coll_sphere_push(vec_b, 2, 0, half) != 0;
            }
            if ((probe_hit != 0) || (hero.grind_hit != 0)) {
                s32 clear = 1;
                if (hero.wall_hit != 0) {
                    qcopy_4D7368(vec_a, &hero.rail_point);
                    vec_a[2] += 1.5f;
                    vec_b[0] = fast_cos(hero.rail_dir_yaw) * 5.0f;
                    vec_b[1] = fast_sin(hero.rail_dir_yaw) * 5.0f;
                    vec_b[2] = 0.0f;
                    vec_add_ab(vec_b, vec_b, vec_a);
                    if (coll_line(vec_a, vec_b, 2, 0, 0) != 0) {
                        clear = 0;
                    }
                }
                hero.grind_hit = 0;
                if (clear == 0) {
                    vec_set_length(&hero.resolved_velocity, &hero.unk_10[0], 0.26000002f);
                    hero.resolved_velocity.z = 0.20000002f;
                    hero_change_state_vidcomic(0x16, 1);
                    hero.unk_1F4 = 0x3A;
                    hero.no_grab_timer = 0x3A;
                } else {
                    hero_change_state_vidcomic(0x3E, 1);
                }
                break;
            }
        }
        cur_state = hero.state;
        if (cur_state == 0x27) {
            s32 a;
            s32 b;
            if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
                if (hero.rail_gap_ahead != 0) {
                    hero.grind_auto_b = 1;
                } else {
                    hero_change_state_vidcomic(0x28, 1);
                }
                break;
            }
            a = hero.rail_off_frames;
            if ((a >= 5) || ((b = hero.grind_high_frames) >= 5)) {
                if (hero.ground_clearance > 8.0f) {
                    hero.land_lockout = 0x3A;
                }
                hero.no_grab_timer = 0x3A;
                hero_change_state_vidcomic(6, 1);
                hero.unk_1F4 = 7;
                hero.no_grab_timer = 0x3A;
                break;
            }
            if ((a == 0) && (b == 0) && (pad_pressed_within(0x80, 8, 0, 0) != 0)) {
                hero_change_state_vidcomic(0x2A, 1);
                break;
            }
            if (hero.grind_pose == -1) {
                s32 anim = hero.grind_anim_variant + 0x2C;
                if (hero.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 10.0f);
                }
            } else {
                s32 anim = hero.grind_pose + 0x42;
                if (hero.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 10.0f);
                }
            }
            if ((hero.grind_auto_a != 0) && (hero.grind_auto_b != 0)) {
                f32 h;
                f32 t;
                hero_change_state_vidcomic(0x28, 1);
                hero.grind_search_flag = 1;
                h = ballistic_launch_vz((f32 *)&hero.pos, (f32 *)&hero.jump_target_x, 0, hero.speed_own_b, -hero.air_gravity);
                *(vu0_q *)vec_b = 0;
                vec_b[2] = h;
                *(vu0_q *)vec_a = 0;
                t = jump_apex_height(vec_a, vec_b, 0, hero.air_gravity);
                hero.jump_min_height = t;
                hero.air_gravity = hero.rail_jump_gravity;
                hero.jump_height = t;
                hero.jump_max_height = t + 0.05f;
            }
            hero.rail_gap_ahead = 0;
            hero.grind_auto_a = 0;
        } else if (cur_state == 0x2A) {
            s32 top;
            if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && ((f32)hero_attack_rows[hero.attack_record].jump_from <= hero.anim_frame)) {
                hero_change_state_vidcomic(0x28, 1);
                break;
            }
            top = 0xE;
            if (hero.attack_record == 0) {
                top = 0x17;
            }
            if ((hero.rail_off_frames == 0) && (hero.grind_high_frames == 0) && (pad_pressed_within(0x80, 8, 0, 0) != 0)) {
                if ((f32)top < hero.anim_frame) {
                    hero_change_state_vidcomic(0x2A, 1);
                }
                break;
            }
            if ((f32)hero_attack_rows[hero.attack_record].end < hero.anim_frame) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if ((hero.rail_off_frames >= 5) || (hero.grind_high_frames >= 5)) {
                hero_change_state_vidcomic(6, 1);
                hero.unk_1F4 = 7;
                hero.no_grab_timer = 0x3A;
            }
        } else if ((u32)(cur_state - 0x28) < 2) {
            s32 takeoff_frame;
            s32 state_timer;
            if (((hero.rail_off_frames >= 5) || (hero.grind_search_flag != 0)) && (hero.rail_found != 0) && ((hero.pos.z - hero.rail_point.z) < 0.35f)) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if (hero.rail_off_frames >= 5) {
                hero_change_state_vidcomic(6, 1);
                break;
            }
            if ((hero.state == 0x28) && (hero.state_timer < 8) && (hero.past_jump_apex == 0) && (hero.stick_mag > 0.5f) && (hero.rail_switching == 0)) {
                hero_stick_move_vidcomic(0, 1.0f);
                if (angle_between(angle_between(hero.move_angle, hero.rail_dir_yaw), 1.5707964f) < 1.2217305f) {
                    f32 ang;
                    f32 probe_distance;
                    f32 lim;
                    f32 *probe_direction;
                    f32 *probe_point;
                    ang = angle_add(hero.rail_dir_yaw, 1.5707964f);
                    if (angle_between(hero.move_angle, ang) > 1.5707964f) {
                        ang = angle_add(hero.rail_dir_yaw, -1.5707964f);
                    }
                    lim = 4.5f;
                    probe_direction = vec_b;
                    probe_point = vec_a;
                    for (probe_distance = 2.0f; probe_distance <= lim; probe_distance += 0.75f) {
                        *(vu0_q *)vec_a = FLD((u8 *)&hero, vu0_q, 0x80);
                        rail_segment = hero.rail_segment;
                        rail_offset = hero.rail_segment_distance;
                        if (spline_advance(hero.rail_spline, probe_point, &rail_segment, &rail_offset, hero.rail_spline_loops, hero.speed_own_a * 0.0f) != 0) {
                            vec_scale(probe_direction, &hero.vel, 40.0f);
                            vec_add_ba(vec_a, &hero.pos, vec_b);
                        }
                        vec_a[0] += fast_cos(ang) * probe_distance;
                        vec_a[1] += fast_sin(ang) * probe_distance;
                        if (rail_nearest((s8 *)probe_point, &found_rail, (vu0_q *)probe_direction, &sp80, &sp84, &found_rail_wraps, hero.rail_spline, 0, 1) != 0) {
                            hero.transfer_from_spline = hero.rail_spline;
                            hero.prev_rail_segment = hero.rail_segment;
                            hero.prev_rail_segment_distance = hero.rail_segment_distance;
                            hero.transfer_from_loops = hero.rail_spline_loops;
                            hero.prev_rail_point = hero.rail_point;
                            hero.rail_spline = found_rail;
                            hero.rail_spline_loops = found_rail_wraps;
                            spline_nearest(found_rail, hero_position, &hero.rail_point, (s32 *)&hero.rail_segment, (f32 *)&hero.rail_segment_distance, found_rail_wraps, 999.0f, 2.0f, 0.0f);
                            hero.rail_switching = 1;
                            hero.rail_transfer_frames = 0;
                            hero_change_state_vidcomic(0x29, 1);
                            break;
                        }
                    }
                }
            }
            if ((hero.jump_push_frames < hero.state_timer) && (hero_up_component((s8 *)&hero.intended_vel) < 0.001f)) {
                hero.past_jump_apex = 1;
            }
            takeoff_frame = hero.jump_push_frames;
            state_timer = hero.state_timer;
            if ((state_timer >= takeoff_frame + 1) && (state_timer < takeoff_frame + 7) && (hero.past_jump_apex == 0) && (hero.anim_changing == 0)) {
                hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_rail, hero.air_gravity);
                hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_rail, 0.5f, 0.36f);
                if (hero.rail_switching != 0) {
                    if (hero.anim_rate > 2.0f) {
                        hero.anim_rate = 2.0f;
                    }
                    if (hero.anim_rate < 0.5f) {
                        hero.anim_rate = 0.5f;
                    }
                }
            } else if ((hero.past_jump_apex != 0) && (hero.landed_frames == 0)) {
                hero.frames_to_land = 0x19;
                if (hero.rail_off_frames == 0) {
                    hero.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero.air_gravity, hero.rail_point.z);
                }
                if (hero.frames_to_land != 0) {
                    hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, 0.5f, 0.36f);
                }
                if (hero.rail_switching != 0) {
                    if (hero.anim_rate > 2.0f) {
                        hero.anim_rate = 2.0f;
                    }
                    if (hero.anim_rate < 0.5f) {
                        hero.anim_rate = 0.5f;
                    }
                }
                if ((hero.rail_off_frames == 0) && (hero.grind_high_frames == 0) && (hero.ground_clearance < 0.5f)) {
                    f32 hero_z = hero.pos.z;
                    f32 ground_z = hero.rail_point.z;
                    if (hero_z + hero.intended_vel.z < ground_z) {
                        hero.landed_frames = 1;
                        hero.intended_vel.z = ground_z - hero_z;
                        hero.anim_rate = 1.0f;
                    }
                }
                if ((hero.pos.z - hero.rail_point.z) < -2.5f) {
                    hero_change_state_vidcomic(6, 1);
                    hero.land_lockout = 0x3A;
                    hero.unk_1F4 = 7;
                    hero.no_grab_timer = 0x3A;
                    break;
                }
            }
            if (hero.zipline_found != 0) {
                hero_change_state_vidcomic(0x76, 1);
                break;
            }
            if (hero.landed_frames != 0) {
                if (++hero.landed_frames >= 3) {
                    hero.state = 0x27;
                    hero_anim_set(hero.grind_anim_variant + 0x2C, 0, 6.0f);
                    break;
                }
            }
            if ((hero.rail_off_frames != 0) && (hero.air_frames == 0) && (hero_change_state_vidcomic(0, 0) != 0)) {
                hero_anim_set(0xC, 4, 5.0f);
            }
        } else if (cur_state == 0x3E) {
            if (hero.intended_vel.z > 0.0f) {
                hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_state_3e, 0.0092f);
                hero_anim_rate_to_frame(9.0f, (f32)apex_ticks_state_3e, 0.5f, -1.0f);
            }
            if ((hero.rail_off_frames != 0) && (hero.ground_frames != 0)) {
                if (hero_change_state_vidcomic(0, 0) != 0) {
                    hero_anim_set(0xC, 4, 5.0f);
                }
                break;
            }
            if (hero.anim_flags & 2) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if (hero.state_timer < 9) {
                break;
            }
            if ((hero.intended_vel.z < 0.0f) && (fabs_asm(hero.pos.z - hero.rail_point.z) < 0.3f)) {
                hero_change_state_vidcomic(0x27, 1);
            }
        }
        break;
    }
    case 0x76:
        if (hero.body_moby->cur_seq == 0x5A) {
            if (anim_frame_crossed(11.0f) != 0) {
                if (level_current != 2) {
                    hero_play_sound(0xA, 0);
                } else {
                    hero_play_sound(0x16, 0);
                }
                wrench_spark_burst(&hero.zip_found_point, 4);
            }
            if (hero.anim_flags & 2) {
                hero_anim_set(0x53, 0, 25.0f);
            }
        }
        if (hero.zipline_end_frames >= 5) {
            hero_change_state_vidcomic(6, 1);
            hero.zipline_lockout = 0x19;
        }
        break;
    case 0x17:
        if (hero.anim_frame > 12.0f) {
            hero_change_state_vidcomic(0x18, 0);
        }
        break;
    case 0x18:
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq == 0x20)) {
            hero_anim_set(0x21, 0, 4.0f);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (hero_detect_ledge((s8 *)&hero.pos, (s8 *)&hero.rot, 0) == 0) {
            hero_change_state_vidcomic(6, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) || (hero_pad->pressed & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(6, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_vidcomic(0x1B, 1);
            break;
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, 1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_a, &hero.pos);
                vec_a[0] += fast_cos(angle_add(hero.rot.z, 1.5707964f)) * 0.3f;
                vec_a[1] += fast_sin(angle_add(hero.rot.z, 1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_a, (s8 *)&hero.rot, 0) != 0) {
                    hero_change_state_vidcomic(0x19, 1);
                }
                break;
            }
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, -1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_a, &hero.pos);
                vec_a[0] += fast_cos(angle_add(hero.rot.z, -1.5707964f)) * 0.3f;
                vec_a[1] += fast_sin(angle_add(hero.rot.z, -1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_a, (s8 *)&hero.rot, 0) != 0) {
                    hero_change_state_vidcomic(0x1A, 1);
                }
            }
        }
        break;
    case 0x19:
    case 0x1A:
    {
        f32 side;
        qcopy_4D7368(vec_a, &hero.pos);
        side = 1.5707964f;
        if (hero.state == 0x1A) {
            side = -1.5707964f;
        }
        vec_a[0] += fast_cos(angle_add(hero.rot.z, side)) * 0.3f;
        vec_a[1] += fast_sin(angle_add(hero.rot.z, side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.stick_mag < 0.5f) || (angle_between(hero.move_angle, angle_add(hero.rot.z, side)) > 0.7853982f) || (hero_detect_ledge((s8 *)vec_a, (s8 *)&hero.rot, 0) == 0)) {
            if (hero.anim_flags & 2) {
                hero_change_state_vidcomic(0x18, 1);
                break;
            }
        }
        if ((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) {
            hero_change_state_vidcomic(6, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x1B, 1);
        }
        break;
    }
    case 0x7B:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_vidcomic(6, 1);
            } else {
                hero_change_state_vidcomic(0, 1);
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
            if (hero.vel.z < -0.18f) {
                hero.vel.z = -0.18f;
            }
            if (hero.intended_vel.z < -0.18f) {
                hero.intended_vel.z = -0.18f;
            }
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = hero.ground_moby == 0;
                if (hero.state_timer >= 0x4B) {
                    if (hero_change_state_vidcomic(0, 0) != 0) {
                        hero_anim_set(0xC, 4, 5.0f);
                    }
                    if (low != 0) {
                        hero.land_lockout = 0x12;
                    }
                    configure_hero_point_effect_emission(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if (hero.substate == one) {
                    if (hero_change_state_vidcomic(0, 0) != 0) {
                        hero_anim_set(0xC, 9, -1.0f);
                    }
                    hero_set_up_component(&hero.momentum, &hero.momentum, 0.0f);
                    vec_clamp_length((f32 *)&hero.momentum, 0.14000002f);
                    hero.land_lockout = 6;
                    if (hero.prev_state == 0x2C) {
                        hero.land_lockout = 8;
                    }
                    if ((low != 0) && (hero.state_timer >= 0x2B)) {
                        hero.land_lockout = 0xF;
                    }
                    configure_hero_point_effect_emission(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if ((hero.stick_mag > 0.5f) && (hero.land_lockout == 0)) {
                    hero_change_state_vidcomic(2, 1);
                    configure_hero_point_effect_emission(7, 2, 0, 1, 0.016f, 0.002f);
                } else if (hero.speed_own_b > 0.060000002f) {
                    if (hero_change_state_vidcomic(3, 0) != 0) {
                        hero_anim_set(6, 0, 10.0f);
                        vec_clamp_length((f32 *)&hero.momentum, 0.15400001f);
                    }
                } else {
                    hero_change_state_vidcomic(0, 1);
                    configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if (hero.health > 0) {
            if ((hero_pad->held & pad_button_for(0x40, 0)) && (item_owned[2] != 0) && (hero_item_in_slot(3) != 4) && (hero.pack_moves_locked == 0) && (hero.land_lockout == 0) && (hero.ground_clearance > 0.6f)) {
                hero_change_state_vidcomic(8, 1);
                break;
            }
            if ((hero.stuck_frames >= 0x22) && (hero_walk_jump((hero.walk_jump_window != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if (hero.ledge_found != 0) {
                hero_change_state_vidcomic(0x17, 1);
                break;
            }
            if (hero.rail_found != 0) {
                hero_change_state_vidcomic(0x27, 1);
                break;
            }
            if (hero.zipline_found != 0) {
                hero_change_state_vidcomic(0x76, 1);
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
            hero_change_state_vidcomic(8, 1);
        }
        break;
    case 0x8:
        if ((hero.wall_window != 0) && (hero.state_timer < 7)) {
            s32 prev_state = hero.prev_state;
            s32 ok = 0;
            if ((prev_state == 7) || (prev_state == 9) || (prev_state == 0xE) || (prev_state == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                hero_change_state_vidcomic(0x11, 1);
            }
            break;
        }
        if ((hero.state_timer >= 0x1A) && (hero.unk_22C == 0) && !(hero_pad->held & pad_button_for(0x40, 0)) && !(hero_pad->menu_held & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_vidcomic(0x17, 1);
            break;
        }
        if ((hero.air_frames != 0) && !(hero.ground_clearance < 0.4f)) {
            break;
        }
        if (hero.state_timer < 8) {
            hero.walk_jump_window = 0xA - (u16)hero.state_timer;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.prev_state == 0x10) && (hero.state_timer < 3)) {
            if (hero_change_state_vidcomic(3, 0) != 0) {
                hero_anim_set(5, 0, -1.0f);
                hero.land_lockout = 0x1C;
            }
            break;
        }
        if (hero_pad->held & pad_button_for(8, 0)) {
            hero_change_state_vidcomic(4, 1);
            configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((hero_walk_speed_threshold_vidcomic < hero.speed_target) && (angle_between(hero.move_angle, hero.rot.z) < 1.5707964f)) {
            if ((hero.strafe_flag_wade != 0) || (hero.wading != 0)) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            hero_change_state_vidcomic(2, 0);
            if (hero.state == 2) {
                hero.substate = 1;
                hero_anim_set(4, 2, 7.0f);
                hero.run_start_blending = 1;
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero_walk_speed_threshold_vidcomic < hero.speed_target) {
            if ((hero.strafe_flag_wade != 0) || (hero.wading != 0)) {
                hero_change_state_vidcomic(2, 1);
                break;
            }
            hero_change_state_vidcomic(2, 0);
            if (hero.state == 2) {
                hero.substate = 1;
                hero_anim_set(4, hero_walk_start_keyframe_second, 10.0f);
            }
            configure_hero_point_effect_emission(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (hero.air_frames == 0) {
            if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, -2.0f);
                configure_hero_point_effect_emission(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (hero_change_state_vidcomic(0, 0) != 0) {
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
        s16 takeoff_frame;
        s32 state_timer;
        u32 sa;
        u32 sc;
        s32 lim;
        s32 press_window;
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
                        hero_change_state_vidcomic(0xB, 1);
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
            if ((hero_item_in_slot(3) == 2) && (item_owned[2] != 0) && (hero.pack_moves_locked == 0) && (hero.forward_speed > 0.018000001f)) {
                hero_change_state_vidcomic(0xA, 1);
            } else if ((hero_item_in_slot(3) == 3) && (hero.pack_moves_locked == 0) && (hero.forward_speed > 0.018000001f) && (hero.thruster_wait == 0)) {
                hero_change_state_vidcomic(0x10, 1);
            }
        }
        if (hero.rail_found != 0) {
            hero_change_state_vidcomic(0x27, 1);
            break;
        }
        if (hero.zipline_found != 0) {
            hero_change_state_vidcomic(0x76, 1);
            break;
        }
        if (hero.jump_max_frames < hero.state_timer) {
            if (hero.landed_frames == 0) {
                hero_change_state_vidcomic(6, 1);
                break;
            }
        } else if ((hero.landed_frames == 0) && ((hero.state == 0xA) || (hero.state == 0x10)) && (hero.wall_height < 0.9f) && (hero.wall_hit != 0) && (vec_length(&hero.intended_vel) > 0.14000002f)) {
            f32 a = vec_length(&hero.vel);
            if ((a < vec_length(&hero.intended_vel) * 0.5f) && (hero.ledge_found == 0) && (hero.ground_clearance < 2.0f)) {
                hero_sound_stop(0x19);
                hero_change_state_vidcomic(0x7C, 1);
                break;
            }
        }
        near = 0;
        if ((hero.state == 0xE) && (hero.anim_frame < 35.0f)) {
            near = 1;
        }
        takeoff_frame = hero.jump_push_frames;
        state_timer = hero.state_timer;
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            if (hero.velocity_keys_active != 0) {
                f32 ticks_left = (f32)(hero.velocity_keys_start_frame - state_timer);
                if (ticks_left > 0.0f) {
                    hero_anim_rate_to_frame(hero.keyed_move_target_frame, ticks_left, hero.jump_anim_retime_scale, -1.0f);
                }
            } else if (hero.state != 0xE) {
                hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_jump, hero.air_gravity);
                hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_jump, hero.jump_anim_retime_scale, -1.0f);
                if (hero.anim_rate > 1.5f) {
                    hero.anim_rate = 1.5f;
                }
            }
            break;
        }
        if ((hero.velocity_keys_active != 0) && (state_timer >= hero.velocity_keys_start_frame) && (state_timer < hero.velocity_keys_end_frame)) {
            f32 ticks_left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, ticks_left, hero.jump_anim_retime_scale, -1.0f);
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
                    s32 keyframe = (s32)hero.jump_land_key + 2;
                    if (hero.anim_frame < hero.jump_land_frame - 1.5f) {
                        hero_anim_set(hero_sequence_passthrough((ratchet_moby->cur_seq)), keyframe, 6.0f);
                    }
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            u32 air_state;
            if ((s32)(ratchet_moby->cur_key) < (s32)hero.jump_land_key) {
                if ((hero.state == 0xE) && (hero.anim_frame < 37.0f)) {
                    approach_float((f32 *)&hero.anim_rate, 1.0f, 0.21600002f);
                } else {
                    hero.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f);
                    hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, 0.28800002f);
                }
                if (near == 0) {
                    s32 keyframe = (s32)hero.jump_land_key + 2;
                    if (hero.anim_rate > 1.8f) {
                        hero_anim_set(hero_sequence_passthrough((ratchet_moby->cur_seq)), keyframe, (f32)(hero.frames_to_land + 3));
                    }
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            air_state = hero.state;
            if ((air_state == 9) && ((hero.jump_land_frame - hero.anim_frame) > 6.0f) && ((hero_sequence_passthrough((ratchet_moby->prev_seq)) == 8) || (hero_sequence_passthrough((ratchet_moby->prev_seq)) == air_state)) && ((ratchet_moby->prev_seq) == (ratchet_moby->cur_seq)) && (hero.speed_target < hero_walk_speed_tunables[1] * 0.020000001f * 0.1f) && (hero.speed_own_b < 0.050000004f)) {
                f32 blend_ticks = 7.0f / hero.anim_rate;
                s32 at;
                if (blend_ticks > 8.0f) {
                    blend_ticks = 8.0f;
                }
                at = (s32)hero.anim_frame + 4;
                hero_anim_set(7, at / 2, blend_ticks);
                hero.state = 7;
            }
            if ((s32)hero.anim_frame == (s32)hero.jump_land_frame) {
                *(s32 *)&hero.anim_rate = 0;
            }
        }
        if (hero.landed_frames != 0) {
            if (hero.state == 0xA) {
                if (hero_change_state_vidcomic(3, 0) != 0) {
                    hero_anim_set(5, 0, -2.0f);
                    vec_scale(&hero.momentum, &hero.momentum, 0.8f);
                }
                break;
            }
            if ((hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (hero.air_frames < 7)) {
                if (((hero.lockon_strafing != 0) || ((hero.look_cam_mode == 1) && (pad_pressed_within(0x28, 2, 0, 0) != 0))) && (hero.stick_mag > 0.9f) && (hero_strafe_side() != 2)) {
                    hero_change_state_vidcomic(0xB, 1);
                } else if (!(hero.speed_target > hero_walk_speed_threshold_vidcomic)) {
                    hero_change_state_vidcomic(7, 1);
                } else if (!(angle_between(hero.move_angle, hero.rot.z) < 1.0471976f)) {
                    hero_change_state_vidcomic(7, 1);
                } else if (hero_walk_speed_tunables[1] * 0.020000001f * 0.85f < hero.speed_own_b) {
                    hero_change_state_vidcomic(9, 1);
                } else {
                    hero_change_state_vidcomic(7, 1);
                }
                break;
            }
        }
        if ((hero.landed_frames >= 2) && (hero.state != 0xA)) {
            hero_land_transitions();
        } else if ((hero.past_jump_apex != 0) && (hero.state_timer >= hero.fall_delay_frames) && (hero.ground_clearance > hero.fall_start_distance)) {
            hero_change_state_vidcomic(6, 1);
        }
        if ((hero.state == 0x10) && (hero.state_timer >= 0x33) && (hero.ground_clearance > 1.5f)) {
            hero_change_state_vidcomic(6, 1);
            break;
        }
        {
            u32 s = hero.state;
            s32 ok = 0;
            if ((s == 7) || (s == 9) || (s == 0x11)) {
                ok = 1;
            }
            if ((hero.wall_window != 0) && (hero.landed_frames == 0) && (ok != 0) && ((hero.state != 0x11) || (hero.state_timer >= 0x16)) && (pad_pressed_within(pad_button_for(0x40, 0), 6, &press_age, 0) != 0) && (press_age < hero.state_timer)) {
                hero_change_state_vidcomic(0x11, 1);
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
                approach_float((f32 *)&hero.anim_rate, 1.3f, 0.120000005f);
            }
            lim = 0xE;
            hero.glide_min_frames = lim;
        }
        press_window = hero.state_timer - 4;
        if (press_window <= 1) {
            press_window = 2;
        }
        if (press_window >= 0x1A) {
            press_window = 0x19;
        }
        if (!(*(long *)&hero.boost_jump_speed & 0xFF0000FF00000000L)) {
            if ((pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0) || (hero.state == 0xE) || (hero.state == 0xF) || (hero.state == 0xD)) {
                if ((hero.state != 0xE) && (hero.firing == 0) && ((hero.on_no_jump_ground == 0) || !(hero.ground_clearance < 0.4f)) && (hero.can_double_jump != 0) && (hero.state_timer >= 0xD) && ((hero.past_jump_apex == 0) || ((hero.ground_clearance > 0.7f) && (fabs_asm(hero_up_component((s8 *)&hero.intended_vel)) < 0.11600001f)))) {
                    hero_change_state_vidcomic(0xE, 1);
                } else if ((item_owned[2] != 0) && (hero_item_in_slot(3) != 4) && (hero.pack_moves_locked == 0) && (hero_pad->held & pad_button_for(0x40, 0)) && (lim < hero.state_timer) && (hero.glide_min_frames < hero.state_timer)) {
                    f32 need = 0.6f;
                    if ((hero.state == 9) || (hero.state == 7)) {
                        need = 1.0f;
                    }
                    if (hero.state == 0xE) {
                        need = 1.5f;
                    }
                    if (need < hero.ground_clearance) {
                        hero_change_state_vidcomic(8, 1);
                    }
                }
            }
        }
        if ((hero.ledge_found != 0) && (hero.state != 0xB)) {
            hero_change_state_vidcomic(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if (hero.state_timer < 0x22) {
            break;
        }
        if (hero.health <= 0) {
            hero_change_state_vidcomic(0x39, 1);
        } else {
            hero_change_state_vidcomic(0, 1);
        }
        break;
    case 0x16:
        if ((hero.anim_frame > 12.5f) && (hero.unk_2877 == 0) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            if (hero.prev_state == 0xB0) {
                if (hero.health <= 0) {
                    hero_change_state_vidcomic(0x79, 1);
                } else {
                    hero_change_state_vidcomic(0xB0, 0);
                    hero_anim_set(0x7A, 0, 9.0f);
                }
            } else {
                hero_change_state_vidcomic(6, 1);
            }
            break;
        }
        if (hero.state_timer >= 0x17) {
            if (hero.health <= 0) {
                if (hero.on_material_1 != 0) {
                    hero_change_state_vidcomic(0x7E, 1);
                } else if (hero.prev_state == 0xB0) {
                    hero_change_state_vidcomic(0x79, 1);
                } else {
                    hero_change_state_vidcomic(0x39, 1);
                }
            } else if (hero.unk_2877 != 0) {
                hero_change_state_vidcomic(0x87, 1);
            } else if (hero.prev_state == 0xB0) {
                hero_change_state_vidcomic(0xB0, 1);
            } else {
                hero_change_state_vidcomic(0, 0);
            }
        }
        break;
    case 0x91:
        if (hero.anim_flags & 2) {
            hero_anim_set(0x75, 0, 2.0f);
        }
        if ((hero.state_timer >= 0x2B) && (hero.land_lockout == 0)) {
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x39, 1);
            } else if (hero_change_state_vidcomic(0, 0) != 0) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 11.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 t = hero.unk_28A8;
        if (t >= 0x24) {
            hero_anim_set(0x12, 0, 8.0f);
            break;
        }
        if ((t == 0) && (hero.anim_flags & 2)) {
            if (hero.body_moby->cur_seq != hero_l30_idle_sequence(0)) {
                hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.15f) {
                hero_anim_set(0x15, 0, 7.0f);
            }
        }
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (hero.air_frames != 0) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.stick_mag > 0.2f) && (hero.speed_target > 0.0f)) {
            hero_change_state_vidcomic(0x40, 1);
            break;
        }
        if ((hero.unk_28A8 == 0) && (hero.body_moby->cur_seq == 0x12)) {
            hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f);
        }
        break;
    }
    case 0x4D:
    {
        struct HeroTransitionsVidcomicRecord *rec;
        s32 press_window;
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        rec = (struct HeroTransitionsVidcomicRecord *)&hero_attack_rows[hero.attack_record];
        if (hero.anim_changing == 0) {
            s32 busy;
            if ((f32)(rec->lim) < hero.anim_frame) {
                hero_change_state_vidcomic(0x3F, 0);
            }
            busy = hero.anim_changing;
            if ((busy == 0) && ((f32)(rec->unk_10) <= hero.anim_frame)) {
                s32 n = (s32)hero.anim_frame - (rec->unk_0C);
                if (n < 1) {
                    n = 1;
                }
                if (pad_pressed_within(0x80, (n < 0xD) ? n : 0xC, 0, 0) != 0) {
                    hero_change_state_vidcomic(0x4D, 1);
                }
            }
        }
        press_window = ((s32)hero.anim_frame - (rec->unk_0C)) * 2;
        if (((f32)(rec->unk_14) < hero.anim_frame) && (hero.anim_changing == 0) && (pad_pressed_within(pad_button_for(0x40, 0), press_window, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 takeoff_frame = hero.jump_push_frames;
        s32 state_timer = hero.state_timer;
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_state_45, hero.air_gravity);
            hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_state_45, hero.jump_anim_retime_scale, 0.36f);
            break;
        }
        if ((hero.velocity_keys_active != 0) && (state_timer >= hero.velocity_keys_start_frame) && (state_timer < hero.velocity_keys_end_frame)) {
            f32 ticks_left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, ticks_left, hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0)) {
                s32 keyframe;
                hero.landed_frames = 1;
                keyframe = (s32)hero.jump_land_key + 3;
                if (hero.anim_frame < hero.jump_land_frame) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, 5.0f);
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            if ((s32)(ratchet_moby->cur_key) < (s32)hero.jump_land_key) {
                s32 keyframe;
                hero.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, -1.0f);
                keyframe = (s32)hero.jump_land_key + 1;
                if (hero.anim_rate > 1.8f) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, (f32)(hero.frames_to_land + 2));
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            if ((s32)hero.anim_frame == (s32)hero.jump_land_frame) {
                *(s32 *)&hero.anim_rate = 0;
            }
        }
        if ((hero.landed_frames != 0) && (hero.land_lockout == 0) && (hero.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (hero.air_frames < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if (hero.landed_frames >= 2) {
            hero.camera_request = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if ((hero.speed_target > hero_walk_speed_threshold_vidcomic) && (hero.stick_mag > 0.5f) && (hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (angle_between(hero.move_angle, hero.rot.z) < 1.5707964f)) {
                hero_change_state_vidcomic(0x40, 1);
            } else if (hero.landed_frames >= 0xB) {
                hero_change_state_vidcomic(0x3F, 1);
            }
        }
        if ((hero.ground_clearance > 2.0f) && (hero.past_jump_apex != 0) && (hero.state_timer >= 0x22)) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if ((hero.past_jump_apex != 0) && (hero.ground_clearance < 0.2f) && (pad_pressed_within(0x80, 4, 0, 0) != 0)) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_vidcomic(0x46, 1);
            break;
        }
        if ((hero.state != 0x48) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (hero.ground_clearance > 0.55f)) {
            hero_change_state_vidcomic(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if ((hero.state_timer >= 0x1A) && !(hero_pad->held & pad_button_for(0x40, 0))) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_vidcomic(0x46, 1);
            break;
        }
        if ((hero.air_frames != 0) && !((hero.pos.z - hero.ground_z) < 0.0f)) {
            break;
        }
        if (hero.state_timer < 8) {
            hero.walk_jump_window = 0xA - (u16)hero.state_timer;
        }
        if (hero.stick_mag > 0.3f) {
            hero_change_state_vidcomic(0x40, 1);
            break;
        }
        if (hero.air_frames == 0) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    case 0x4F:
        if (hero.anim_frame > 23.0f) {
            hero_change_state_vidcomic(0x3F, 0);
            hero_anim_set(0x21, 7, 4.0f);
        }
        break;
    case 0x41:
        if (hero.air_frames == 0) {
            if (hero.vel.z < -0.18f) {
                hero.vel.z = -0.18f;
            }
            if (hero.intended_vel.z < -0.18f) {
                hero.intended_vel.z = -0.18f;
            }
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x43, 1);
            } else if (hero.stick_mag > 0.5f) {
                if (hero.land_lockout == 0) {
                    hero_change_state_vidcomic(0x40, 1);
                } else {
                    hero_change_state_vidcomic(0x3F, 1);
                }
            } else {
                hero_change_state_vidcomic(0x3F, 1);
            }
        } else if (hero.health > 0) {
            if (hero.ledge_found != 0) {
                hero_change_state_vidcomic(0x46, 1);
                break;
            }
            if ((pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (hero.ground_clearance > 0.6f)) {
                hero_change_state_vidcomic(0x4B, 1);
            }
        }
        break;
    case 0x44:
        if ((hero.intended_vel.z < 0.0f) && (hero.ground_frames != 0)) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    case 0x4E:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_vidcomic(0x41, 1);
            } else {
                hero_change_state_vidcomic(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 speed;
        struct Moby *body_moby;
        s32 anim;
        if (hero.on_no_jump_ground != 0) {
            hero_change_state_vidcomic(0x4E, 1);
            break;
        }
        if ((hero.anim_changing == 0) && (hero.speed_own_a < 0.033000004f) && (((struct Moby *)(body_moby = hero.body_moby))->cur_seq != 0x19)) {
            struct Moby *moby_class = (struct Moby *)((u8 *)body_moby->pclass);
            s32 n = ((struct MobySequence *)moby_class->pose_key)->frame_count;
            hero_anim_set(0x19, ((body_moby->cur_key) * n / ((struct MobySequence *)((struct MobyClass *)moby_class)->sequences[26])->frame_count + 1) % n, 7.0f);
        } else if ((hero.anim_changing == 0) && (hero.speed_own_a > 0.039600007f) && (((struct Moby *)(body_moby = hero.body_moby))->cur_seq != 0x1A)) {
            struct Moby *moby_class = (struct Moby *)((u8 *)body_moby->pclass);
            s32 n = ((struct MobySequence *)((struct MobyClass *)moby_class)->sequences[26])->frame_count;
            hero_anim_set(0x1A, ((body_moby->cur_key) * n / ((struct MobySequence *)moby_class->pose_key)->frame_count + 7) % n, 7.0f);
        }
        speed = hero.speed_own_a;
        if (hero.skid != 0) {
            speed = 0.06600001f;
        }
        anim = hero.body_moby->cur_seq;
        if (anim == 0x19) {
            hero.anim_rate = speed * 75.0f;
        } else if (anim == 0x1A) {
            hero.anim_rate = speed * 16.666666f;
        }
        if (hero.anim_rate < 0.57f) {
            hero.anim_rate = 0.57f;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x45, 1);
            break;
        }
        if (pad_pressed_within(0x80, 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x4D, 1);
            break;
        }
        if ((hero.air_frames >= 4) && ((hero.ground_clearance > 0.8f) || (hero.ground_slope > 0.87266463f))) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if ((hero.air_frames == 0) && (hero.stick_mag < 0.17f)) {
            hero_change_state_vidcomic(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if ((hero.state_timer >= 0x1B) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic(0x41, 1);
            break;
        }
        if (hero.state_timer >= 0x16) {
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x43, 1);
            } else {
                hero_change_state_vidcomic(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if (hero.anim_flags & 2) {
            hero_change_state_vidcomic(0x47, 1);
        }
        break;
    case 0x47:
        hero_stick_move_vidcomic(0, 1.0f);
        qcopy_4D7368(vec_a, &hero.pos);
        if (hero_detect_ledge((s8 *)vec_a, (s8 *)&hero.rot, 0) == 0) {
            hero_change_state_vidcomic(0x41, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) || (hero_pad->held & pad_button_for(8, 0))) {
            hero_change_state_vidcomic(0x41, 1);
            hero.no_grab_timer = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x48, 1);
            break;
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, 1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_b, &hero.pos);
                vec_b[0] += fast_cos(angle_add(hero.rot.z, 1.5707964f)) * 0.3f;
                vec_b[1] += fast_sin(angle_add(hero.rot.z, 1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_b, (s8 *)&hero.rot, 0) != 0) {
                    hero_change_state_vidcomic(0x49, 1);
                }
                break;
            }
        }
        if (hero.stick_mag > 0.5f) {
            if (angle_between(hero.move_angle, angle_add(hero.rot.z, -1.5707964f)) < 0.7853982f) {
                qcopy_4D7368(vec_b, &hero.pos);
                vec_b[0] += fast_cos(angle_add(hero.rot.z, -1.5707964f)) * 0.3f;
                vec_b[1] += fast_sin(angle_add(hero.rot.z, -1.5707964f)) * 0.3f;
                if (hero_detect_ledge((s8 *)vec_b, (s8 *)&hero.rot, 0) != 0) {
                    hero_change_state_vidcomic(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        qcopy_4D7368(vec_a, &hero.pos);
        side = 1.5707964f;
        if (hero.state == 0x4A) {
            side = -1.5707964f;
        }
        vec_a[0] += fast_cos(angle_add(hero.rot.z, side)) * 0.3f;
        vec_a[1] += fast_sin(angle_add(hero.rot.z, side)) * 0.3f;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.stick_mag < 0.5f) || (angle_between(hero.move_angle, angle_add(hero.rot.z, side)) > 0.7853982f) || (hero_detect_ledge((s8 *)vec_a, (s8 *)&hero.rot, 0) == 0)) {
            if (hero.anim_flags & 2) {
                hero_change_state_vidcomic(0x47, 1);
                break;
            }
        }
        if ((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) {
            hero_change_state_vidcomic(0x41, 1);
            hero.no_grab_timer = 0x21;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x48, 1);
        }
        break;
    }
    case 0x9D:
    {
        s32 sequence_ended = hero.anim_flags & 2;
        s32 go = 0;
        if (sequence_ended || (((f32 *)&*(u8 *)&hero.unk_1AEC)[hero.attack_record] <= hero.anim_frame)) {
            go = 1;
        }
        if ((((u16)hero.attack_record < 2) && (hero.anim_frame > 11.0f)) || ((hero.attack_record == 2) && (hero.anim_frame > 13.0f))) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 0x11, 0, 0) != 0) {
                hero_change_state_vidcomic(0xA2, 1);
                break;
            }
        }
        if (go) {
            if (((hero.ground_frames != 0) || (hero.ground_clearance < 0.35f)) && (pad_pressed_within(0x80, 0x11, 0, 0) != 0)) {
                if (hero.vidcomic_weapon_moby != 0) {
                    moby_remove(hero.vidcomic_weapon_moby);
                }
                hero.vidcomic_weapon_moby = 0;
                hero_change_state_vidcomic(0x9D, 1);
                break;
            }
        }
        if ((((u16)hero.attack_record < 2) && (hero.anim_frame > 15.0f)) || ((hero.attack_record == 2) && (hero.anim_frame > 17.0f))) {
            if (hero.stick_mag > 0.8f) {
                hero_change_state_vidcomic(0x9B, 1);
                break;
            }
        }
        if (sequence_ended) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    }
    case 0xA3:
        if (hero.air_frames != 0) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if (!(hero_pad->held & 8)) {
            f32 a = fabs_asm(hero.stick_x);
            if (a > 0.3f) {
                hero_change_state_vidcomic(0x9B, 1);
                break;
            }
            if ((hero.vidcomic_weapon_moby == 0) || !(hero.stick_mag > 0.5f) || !(a < 0.3f)) {
                hero_change_state_vidcomic(0x9A, 1);
                break;
            }
        }
        vidcomic_update_aim_pose();
        break;
    case 0xAB:
        if ((hero.stick_y < -0.3f) && (hero.pos.z < (((struct Moby *)hero.unk_1B30)->position.z + 0.1f))) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            hero.land_lockout = 0x15;
        }
        break;
    case 0xAD:
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq == 0x45)) {
            hero_anim_set(0x43, 0, 6.0f);
        }
        if (hero.zipline_end_frames >= 5) {
            hero_change_state_vidcomic(0x9C, 1);
            hero.zipline_lockout = 0x19;
        }
        break;
    case 0xA8:
        if (hero.state_timer >= 7) {
            hero_change_state_vidcomic(0xA9, 0);
        }
        break;
    case 0xA9:
    {
        s32 side = 0;
        f32 ang;
        hero_stick_move_vidcomic(0, 1.0f);
        if ((hero.stick_mag > 0.5f) && (angle_between(hero.move_angle, hero.rot.z) > 1.5707964f)) {
            side = 1;
        }
        if (side) {
            if (((ratchet_moby->cur_seq) == 0x33) || (hero.anim_frame > 10.0f)) {
                hero_anim_set(0x42, 0, 7.0f);
            }
        } else if ((ratchet_moby->cur_seq) == 0x42) {
            hero_anim_set(0x33, 0, 7.0f);
        }
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq == 0x34)) {
            if (side) {
                hero_anim_set(0x42, 0, 7.0f);
            } else {
                hero_anim_set(0x33, 0, 4.0f);
            }
        }
        hero_stick_move_vidcomic(0, 1.0f);
        if (vidcomic_find_ledge((s8 *)&hero.pos, (s8 *)&hero.rot, 0) == 0) {
            hero_change_state_vidcomic(0x9C, 1);
            hero.no_grab_timer = 8;
            break;
        }
        ang = angle_between(fast_atan2(hero.stick_x, -hero.stick_y), 1.5707964f);
        if (((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (ang < 0.7853982f)) || (hero_pad->pressed & 8)) {
            pad_history_clear(0);
            hero_change_state_vidcomic(0x9C, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 8;
            break;
        }
        if ((hero.stick_mag > 0.5f) && (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) && (angle_between(hero.move_angle, hero.rot.z) > 2.3561945f)) {
            hero_change_state_vidcomic(0x9C, 1);
            hero.no_hold = 1;
            hero.no_grab_timer = 8;
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 0xE, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 0);
            hero_anim_set(0xC, 5, 3.0f);
            hero.jump_land_frame = 16.0f;
            hero.jump_peak_frame = 12.0f;
            hero.jump_land_key = 16.0f;
        }
        break;
    }
    case 0x9C:
    case 0xA1:
        if (hero.state != 0xA1) {
            if ((raycast_down_height_front(&hero.pos, 0, 0, 0.5f) < 1.0f) && (hero.unk_1B3E == 0) && ((D_L30_001E2248[0] - hero.pos.z) > 10.0f)) {
                hero_change_state_vidcomic(0xA1, 1);
            }
        }
        if (hero.zipline_found != 0) {
            hero_change_state_vidcomic(0xAD, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_vidcomic(0xA8, 1);
            break;
        }
        if ((hero.stuck_frames >= 0x12) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0)) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready() != 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0)) {
            hero_change_state_vidcomic(0xA7, 1);
            break;
        }
        if (hero.ground_frames == 0) {
            break;
        }
        if ((pad_pressed_within(0x80, 6, 0, 0) != 0) && (hero.vidcomic_weapon_moby == 0) && (hero.unk_1B3C == 0)) {
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if (hero.stick_mag > 0.2f) {
            if (hero.land_lockout == 0) {
                hero_change_state_vidcomic(0x9B, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 1);
            }
        } else {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0x9E:
        if ((hero.state_timer >= 0x1B) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (hero.state_timer >= 0xD) {
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x9F, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 0);
            }
        }
        if (hero.anim_flags & 2) {
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x9F, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 1);
            }
        }
        break;
    case 0x9A:
    {
        s32 anim = vidcomic_armed_sequence(1);
        f32 a;
        if (hero.body_moby->cur_seq == anim) {
            vidcomic_fidget_index = 0;
            if (vidcomic_pick_fidget(&vidcomic_fidget_index) != 0) {
                struct HeroTransitionsVidcomicRecord *rec = vidcomic_fidget_slots + vidcomic_fidget_index * 0x70;
                hero.fidget_cooldown = 0x7D;
                (rec->unk_60) = (rec->unk_5C) * 50.0f;
                hero_anim_set((rec->sequence), 0, 7.0f);
            }
        }
        if ((hero.anim_flags & 2) && (hero.body_moby->cur_seq != anim)) {
            hero_anim_set(anim, 0, 12.0f);
        }
        if (hero.air_frames != 0) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (hero.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(0x80, 0xB, 0, 0) != 0) {
            if (hero.vidcomic_weapon_moby != 0) {
                moby_remove(hero.vidcomic_weapon_moby);
            }
            hero.vidcomic_weapon_moby = 0;
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if (hero_pad->held & 8) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        hero_stick_move_vidcomic(0, 1.0f);
        a = fabs_asm(hero.stick_x);
        if (a > 0.3f) {
            if (hero.speed_target > 0.0f) {
                hero_change_state_vidcomic(0x9B, 1);
            }
            break;
        }
        if ((hero.vidcomic_weapon_moby != 0) && (hero.stick_mag > 0.9f) && (a < 0.2f)) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        break;
    }
    case 0xA2:
    case 0xA7:
    case 0xAC:
    {
        s32 takeoff_frame;
        s32 state_timer;
        if (hero.state_timer == 0x11) {
            hero.vidcomic_turn_facing = hero.vidcomic_facing == 0;
        }
        if ((hero.ground_clearance > 10.0f) && ((D_L30_001E2248[0] - hero.pos.z) > 13.0f)) {
            hero_change_state_vidcomic(0xA1, 1);
        }
        if (hero.zipline_found != 0) {
            hero_change_state_vidcomic(0xAD, 1);
            break;
        }
        if (hero.ledge_found != 0) {
            hero_change_state_vidcomic(0xA8, 1);
            break;
        }
        if ((vidcomic_wall_jump_ready() != 0) && (pad_pressed_within(pad_button_for(0x40, 0), 4, 0, 0) != 0) && (hero.state_timer >= 9)) {
            hero_change_state_vidcomic(0xA7, 1);
            break;
        }
        if ((hero.past_jump_apex != 0) && (hero.wall_hit != 0) && (hero_wall_probe(0, 1.0f, 2.0f) != 0) && (hero.stick_mag > 0.9f)) {
            hero_change_state_vidcomic(0x9C, 1);
            hero.unk_1B3E = 1;
            if (hero.intended_vel.z < 0.0f) {
                hero.intended_vel.z = 0.0f;
            }
            break;
        }
        if ((hero.past_jump_apex == 0) || (hero.frames_to_land >= 8)) {
            if (pad_pressed_within(0x80, 6, 0, 0) != 0) {
                vidcomic_start_swing();
            }
        }
        vidcomic_melee_hit();
        takeoff_frame = hero.jump_push_frames;
        state_timer = hero.state_timer;
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if ((state_timer >= takeoff_frame + 1) && (hero.past_jump_apex == 0)) {
            hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_state_a2, hero.air_gravity);
            hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_state_a2, hero.jump_anim_retime_scale, 0.24480002f);
            if (hero.anim_rate > 1.3f) {
                hero.anim_rate = 1.3f;
            }
            if (hero.anim_rate < 0.1f) {
                hero.anim_rate = 0.1f;
            }
            break;
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0)) {
                s32 keyframe;
                hero.landed_frames = 1;
                keyframe = (s32)hero.jump_land_key + 3;
                if (hero.anim_frame < hero.jump_land_frame) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, 4.0f);
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            if ((s32)(ratchet_moby->cur_key) < (s32)hero.jump_land_key) {
                s32 keyframe;
                hero.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, -1.0f);
                keyframe = (s32)hero.jump_land_key + 3;
                if ((hero.anim_rate > 0.8f) && (hero.frames_to_land < 4)) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, (f32)(hero.frames_to_land + 2));
                }
                if (hero.anim_rate > 2.5f) {
                    hero.anim_rate = 2.5f;
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
            }
            if ((s32)hero.anim_frame == (s32)hero.jump_land_frame) {
                *(s32 *)&hero.anim_rate = 0;
            }
        }
        if ((hero.state == 0xAC) && ((hero.landed_frames != 0) || ((hero.past_jump_apex != 0) && (hero.ground_frames != 0))) && (hero.health <= 0)) {
            hero_change_state_vidcomic(0x9F, 1);
            break;
        }
        if ((hero.landed_frames != 0) && (hero.land_lockout == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 6, 0, 0) != 0) && (hero.air_frames < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if ((hero.past_jump_apex != 0) && (hero.ground_frames != 0)) {
            if (hero.stick_mag > 0.2f) {
                hero_change_state_vidcomic(0x9B, 1);
            } else {
                hero_change_state_vidcomic(0x9A, 0);
            }
        }
        break;
    }
    case 0x9B:
        if (hero.land_lockout != 0) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0xA2, 1);
            break;
        }
        if ((hero.land_lockout == 0) && (hero.ground_frames != 0) && (pad_pressed_within(0x80, 0xB, 0, 0) != 0)) {
            if (hero.vidcomic_weapon_moby != 0) {
                moby_remove(hero.vidcomic_weapon_moby);
            }
            hero.vidcomic_weapon_moby = 0;
            hero_change_state_vidcomic(0x9D, 1);
            break;
        }
        if ((hero.air_frames >= 4) && ((hero.ground_clearance > 0.8f) || (hero.ground_slope > 0.87266463f))) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if (hero.air_frames != 0) {
            break;
        }
        if (hero_pad->held & 8) {
            hero_change_state_vidcomic(0xA3, 1);
        }
        if (fabs_asm(hero.stick_x) < 0.17f) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0xA6:
        if ((hero.air_frames >= 4) && (hero.ground_clearance > 0.8f)) {
            hero_change_state_vidcomic(0x9C, 1);
            break;
        }
        if ((hero.state_timer >= 0x1A) && (hero.speed < 0.020000001f) && (hero.unk_1B20 == 0)) {
            hero_change_state_vidcomic(0x9A, 1);
            break;
        }
        if (hero.unk_1B22 != 0) {
            hero_change_state_vidcomic(0x9A, 1);
        }
        break;
    case 0x51:
        if (hero.anim_flags & 2) {
            if (hero.body_moby->cur_seq != 1) {
                hero_anim_set(1, 0, 10.0f);
            } else if (rand_range(0.0f, 1.0f) < 0.5f) {
                hero_anim_set(2, 0, 7.0f);
            }
        }
        if ((hero_pad->held & hero_pad_button_for(pad_button_for(4, 0)))
            && ((hero.body_kind != 0) || (camera_setting[0] != 2) || (hero.item_slots[0].item == 0x6F))
            && (camera_look_blocked(0) == 0)) {
            hero_change_state_vidcomic(1, 1);
            break;
        }
        if (hero.air_frames != 0) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if (hero.land_lockout != 0) {
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
            break;
        }
        if (hero_pad->pressed & 0x20) {
            hero_change_state_vidcomic(0x59, 1);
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
        hero_stick_move_vidcomic(0, 1.0f);
        if (!(hero.stick_mag > 0.22f)) {
            break;
        }
        if (hero.speed_target > 0.0f) {
            hero_change_state_vidcomic(0x52, 1);
        }
        break;
    case 0x57:
        if (hero.state_timer >= 0xFB) {
            hero_death_done();
        }
        if (hero.on_no_jump_ground == 0) {
            if (hero.air_frames != 0) {
                hero_change_state_vidcomic(0x53, 1);
            } else {
                hero_change_state_vidcomic(0x51, 1);
            }
        }
        break;
    case 0x59:
        if ((hero.state_timer >= 0x26) && !(hero_pad->held & 0x20)) {
            hero_change_state_vidcomic(0x51, 0);
            hero_anim_set(1, 0, 17.0f);
            break;
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
        }
        break;
    case 0x58:
        hero.no_firing = 1;
        break;
    case 0x54:
    {
        s16 takeoff_frame = hero.jump_push_frames;
        s32 state_timer = hero.state_timer;
        if (!(takeoff_frame < state_timer)) {
            break;
        }
        if (state_timer == takeoff_frame + 1) {
            hero_ticks_to_apex((f32 *)&hero.pos, (f32 *)&hero.intended_vel, &apex_ticks_state_54, hero.air_gravity);
            hero_anim_rate_to_frame(hero.jump_peak_frame, (f32)apex_ticks_state_54, hero.jump_anim_retime_scale, 0.36f);
            break;
        }
        if ((hero.velocity_keys_active != 0) && (state_timer >= hero.velocity_keys_start_frame) && (state_timer < hero.velocity_keys_end_frame)) {
            f32 ticks_left = (f32)(hero.keyed_anim_target_frame - hero.velocity_keys_start_frame);
            if (ticks_left > 0.0f) {
                hero_anim_rate_to_frame(hero.jump_peak_frame, ticks_left, hero.jump_anim_retime_scale, -1.0f);
            }
            break;
        }
        {
            u8 c = hero.landed_frames;
            if (c != 0) {
                hero.landed_frames = c + 1;
            } else if ((hero.air_frames == 0) && (hero.past_jump_apex != 0)) {
                s32 keyframe;
                hero.landed_frames = 1;
                keyframe = (s32)hero.jump_land_key + 3;
                if (hero.anim_frame < hero.jump_land_frame) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, 5.0f);
                }
            }
        }
        if (hero.landed_frames != 0) {
            hero.anim_rate = 1.0f;
        } else if (hero.past_jump_apex != 0) {
            if ((s32)(ratchet_moby->cur_key) < (s32)hero.jump_land_key) {
                s32 keyframe;
                hero.frames_to_land = (s32)hero_ticks_to_land(60.0f, hero.air_gravity, -1.0f);
                hero_anim_rate_to_frame(hero.jump_land_frame, (f32)hero.frames_to_land, hero.jump_anim_retime_scale, -1.0f);
                keyframe = (s32)hero.jump_land_key + 1;
                if (hero.anim_rate > 1.8f) {
                    hero_anim_set((ratchet_moby->cur_seq), keyframe, (f32)(hero.frames_to_land + 2));
                }
                if (hero.anim_rate < 0.2f) {
                    hero.anim_rate = 0.2f;
                }
                if (hero.anim_rate > 2.7f) {
                    hero.anim_rate = 2.7f;
                }
            }
            if ((s32)hero.anim_frame == (s32)hero.jump_land_frame) {
                *(s32 *)&hero.anim_rate = 0;
            }
        }
        if ((hero.landed_frames != 0) && (hero.land_lockout == 0) && (hero.on_no_jump_ground == 0) && (pad_pressed_within(pad_button_for(0x40, 0), 3, 0, 0) != 0) && (hero.air_frames < 3)) {
            hero_stick_move_vidcomic(0, 1.0f);
            hero_change_state_vidcomic(0x54, 1);
            break;
        }
        if (hero.landed_frames >= 2) {
            hero.camera_request = 0;
            hero_stick_move_vidcomic(0, 1.0f);
            if ((hero.speed_target > hero_walk_speed_threshold_vidcomic) && (hero.stick_mag > 0.5f) && (hero.on_no_jump_ground == 0) && (hero.land_lockout == 0) && (angle_between(hero.move_angle, hero.rot.z) < 1.5707964f)) {
                hero_change_state_vidcomic(0x52, 1);
            } else if (hero.landed_frames >= 0xB) {
                hero_change_state_vidcomic(0x51, 1);
            }
        }
        if ((hero.ground_clearance > 2.0f) && (hero.past_jump_apex != 0) && (hero.state_timer >= 0x22)) {
            hero_change_state_vidcomic(0x53, 1);
        }
        break;
    }
    case 0x53:
        if (hero.air_frames == 0) {
            if (hero.vel.z < -0.18f) {
                hero.vel.z = -0.18f;
            }
            if (hero.intended_vel.z < -0.18f) {
                hero.intended_vel.z = -0.18f;
            }
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x56, 1);
            } else if ((hero.stick_mag > 0.5f) && (hero.state_timer < 0x21) && (hero.land_lockout == 0)) {
                hero_change_state_vidcomic(0x52, 1);
            } else {
                hero_change_state_vidcomic(0x51, 0);
                hero_anim_set(0x16, 0, -1.0f);
                hero.anim_rate = 0.35f;
                hero.land_lockout = 0x11;
            }
        }
        break;
    case 0x52:
        hero.anim_rate = hero.speed_own_a * hero_disguise_anim_rate_scale;
        if (hero.anim_rate < 1.0f) {
            hero.anim_rate = 1.0f;
        }
        if ((hero.air_frames >= 4) && ((hero.ground_clearance > 0.8f) || (hero.ground_slope > 0.87266463f))) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if (hero.land_lockout != 0) {
            hero_change_state_vidcomic(0x51, 1);
        }
        if (pad_pressed_within(pad_button_for(0x40, 0), 7, 0, 0) != 0) {
            hero_change_state_vidcomic(0x54, 1);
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
            hero_change_state_vidcomic(0x59, 1);
            break;
        }
        if ((hero.air_frames == 0) && (hero.stick_mag < 0.17f)) {
            hero_change_state_vidcomic(0x51, 1);
        }
        break;
    case 0x55:
        if ((hero.state_timer >= 0x1B) && (hero.air_frames != 0) && (hero.ground_clearance > 1.0f)) {
            hero_change_state_vidcomic(0x53, 1);
            break;
        }
        if (hero.anim_flags & 2) {
            hero_change_state_vidcomic(0x51, 1);
            break;
        }
        if (hero.state_timer >= 0x26) {
            if (hero.health <= 0) {
                hero_change_state_vidcomic(0x56, 1);
            } else {
                hero_change_state_vidcomic(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if ((hero.body_kind == 0) && ((hero.firing_held == 0) || (hero.look_cam_ready != 0))) {
            if (hero_pad->held & pad_button_for(8, 0)) {
                hero_anim_set(0xD, 0, 7.0f);
            } else {
                hero_anim_set(hero_l30_idle_sequence(1), 0, 7.0f);
            }
        }
        if (!(hero_pad->held & pad_button_for(4, 0))) {
            if (hero.state == 0x1D) {
                s32 anim;
                hero_change_state_vidcomic(0, 0);
                anim = hero_l30_idle_sequence(1);
                if (hero.body_moby->cur_seq != anim) {
                    hero_anim_set(anim, 0, 7.0f);
                }
            }
            D_L30_001D60F8 = 0;
        }
        break;
    case 0x22:
        if (hero.anim_frame > 19.0f) {
            if (pad_pressed_within(pad_button_for(0x40, 0), 9, 0, 0) != 0) {
                if (hero_pad->held & pad_button_for(8, 0)) {
                    hero_crouch_jump();
                    break;
                }
                hero_change_state_vidcomic(7, 1);
                break;
            }
        }
        if (hero.anim_frame >= 21.0f) {
            hero_change_state_vidcomic(0, 0);
        }
        break;
/*NEXT*/
    default:
        break;
    }
end:
    if (entry_state_type != hero.state_type) {
        hero_sounds_stop();
    }
    {
        s32 prev_state = hero.prev_state;
        if (((prev_state == 0x3C) && (hero.state != 0x3D)) || ((prev_state == 0x3D) && (hero.prop_moby != 0))) {
            hero_show_back_mobys();
        }
    }
    if (entry_substate != hero.substate) {
        hero.substate_frames = 0;
    }
    if (entry_sequence != (ratchet_moby->cur_seq)) {
        hero.anim_frames_played = 0;
    }
}
/* localdecomp:end func_L30_004D7368 */
