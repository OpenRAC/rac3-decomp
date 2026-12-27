#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L02_004B3DE0 */
extern struct Hero hero_us;
__asm__(".extern D_001A4BE0, 16");
extern struct CameraTransform camera_transform_florana_us;
__asm__(".extern D_L02_001E1380, 16");
extern s32 D_L02_001D673C_004B3DE0;
extern s32 D_L02_001D6694_004B3DE0;
extern s32 level_current_us;
extern u8 item_owned_11[];
extern void hero_critter_body_tick_us(void);
extern void camera_hero_copy(s32);
extern void hero_help_track_us(void);
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_florana_us(void);
extern void hero_ledge_search_us(void *, void *, void *);
extern void hero_find_zipline(void);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void vec_scale_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern s32 hero_find_visible_target(void);
extern void hero_find_swingshot_node(void);
extern void hero_find_active_swingshot_node(void);
extern void hero_find_blue_swingshot_target(void);
extern void hero_transitions_florana_us(void);
extern void set_hero_item_moby_flag_bit0(s32);
extern void hero_update_item_visibility(void);
extern void hero_model_color_pulse_us(void *);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_and_point_effects_us(void);
extern void hero_gun_arm_raise_us(void);
extern void hero_idle_glance_us(void);
extern void hero_head_look_us(void);
extern void moby_empty_update_20(void);
extern void hero_eyes_follow(void);
extern void hero_glow_colour_get_us(void);
extern void hero_slope_lean_us(void);
extern void hero_joint_springs_update(void);
extern void hero_body_moby_sync(void);
extern void hero_attach_matrices(s32);
extern void hero_items_frame(void);
extern void hero_hand_update(void);
extern s32 hero_camera_allowed(void);
extern void camera_pulse_update(void);
extern void hero_scale_update(void);
extern void xp_level_check_us(void);
extern void hero_footsteps_update_us(void);
extern void hero_camera_update_us(void);
extern s32 hero_in_level_vehicle(void);
extern void map_reveal_around(void *);
extern void moby_env_transition_apply(void *);
extern void weapon_hand_moby_hook(void);
extern void hero_shadow_update(void);

/* Runs the hero's per-frame update for this level: calls hero_anim_update, hero_update, the eye,
 * head, hand, spring and item updates in order, and decides the gun and action flags, returning
 * early in special modes. */
void hero_tick_florana_us(void) {
    s32 flag;
    s32 near;
    vu0_v4 v, u, w;

    hero_us.glow_draw_queued = 0;
    hero_us.draw_queue_count = 0;
    if (hero_us.body_kind != 0) {
        hero_critter_body_tick_us();
        camera_hero_copy(0);
        if (hero_us.body_kind == 5) hero_help_track_us();
        return;
    }
    flag = 0;
    hero_anim_update_us();
    hero_update();
    hero_floor_material_florana_us();
    hero_ledge_search_us(&hero_us.pos, &hero_us.rot, &hero_us.ledge_hang);
    hero_find_zipline();
    if (hero_us.ground_z == 0.0f || 2.0f < hero_us.last_ground.z - hero_us.ground_z || hero_us.on_material_11 ||
        hero_us.in_puddle || hero_us.on_material_13 || hero_us.on_material_1 || hero_us.on_material_3) flag = 1;
    if (pad_pressed_within(0x20, 0x14, 0, 0) != 0) {
        if (0.7f < hero_us.ground_clearance && 0.083333336f < hero_us.forward_speed) {
            vec_scale_us(&v, &hero_us.vel, 20.0f);
            v.z = 0.0f;
            vec_add_ba(&v, &v, &hero_us.pos);
            u = v;
            w = v;
            u.z += 1.0f;
            w.z -= 1.5f;
            if (coll_line_us(&u, &w, 2, 0, 0) == 0) flag = 1;
        }
    }
    if (D_L02_001D673C_004B3DE0 != 0) flag = 0;
    if (pad_pressed_within(0x20, 5, 0, 0) != 0) {
        if (hero_us.item_slots[0].item == 0xB) goto force;
        near = level_current_us == 5;
        if (level_current_us == 0x11) {
            *(vu0_q *)&v = 0;
            v.x = 424.5f;
            v.y = 455.7f;
            v.z = 120.27f;
            if (vec_distance_xy_us(&hero_us.pos, &v) < 11.5f) {
                if (angle_between_us(hero_us.rot.z, fast_atan2_us(v.x - hero_us.pos.x, v.y - hero_us.pos.y)) < 30.0f) near = 1;
            }
        }
        if (near) {
            hero_find_visible_target();
            if (hero_us.unk_AC4 != 0) flag = 1;
        }
    }
    if (hero_us.item_slots[0].item == 0xB || flag != 0) {
force:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if ((hero_us.grapple_target_in_sight != 0 || hero_us.swing_target_in_sight != 0 || hero_us.unk_AC4 != 0) && flag != 0 &&
            hero_us.item_select_blocked == 0 && hero_us.no_hold == 0 && item_owned_11[0] != 0) {
            hero_us.was_flag = 1;
        }
    }
    hero_transitions_florana_us();
    if (D_L02_001D6694_004B3DE0 == 2 || D_L02_001D6694_004B3DE0 == 6) {
        if (hero_us.look_cam_ready != 0) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse_us(hero_us.body_moby);
    hero_enemy_roster_swap();
    if (hero_us.body_kind != 0) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects_us();
    hero_gun_arm_raise_us();
    hero_idle_glance_us();
    hero_head_look_us();
    moby_empty_update_20();
    hero_eyes_follow();
    hero_glow_colour_get_us();
    hero_slope_lean_us();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero_us.look_cam_ready != 0 || hero_camera_allowed() == 2) {
        if (hero_camera_allowed() == 2 &&
            (camera_transform_florana_us.counter != 0 || (camera_transform_florana_us.object != 0 && camera_transform_florana_us.object->unk_86 == 0))) {
            hero_update_item_visibility();
        } else {
            set_hero_item_moby_flag_bit0(0);
        }
    } else {
        hero_update_item_visibility();
    }
    camera_pulse_update();
    hero_scale_update();
    hero_help_track_us();
    xp_level_check_us();
    hero_footsteps_update_us();
    hero_camera_update_us();
    if (hero_us.state != 0x31 || hero_in_level_vehicle() != 0) map_reveal_around(&hero_us.pos);
    moby_env_transition_apply(hero_us.body_moby);
    weapon_hand_moby_hook();
    hero_shadow_update();
    if (hero_camera_allowed() != 0 && hero_us.camera_request != 4 && hero_us.camera_request != 0x51) hero_us.camera_request = 0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L02_004B3DE0 */
