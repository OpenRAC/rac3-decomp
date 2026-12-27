#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_camera.h"

/* localdecomp:start func_L02_004B8000 */
extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern struct CameraTransform camera_transform_florana;
__asm__(".extern D_L02_001E1300, 16");
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern s32 level_current;
extern u8 item_owned_11[];
extern void hero_critter_body_tick(void);
extern void camera_hero_copy(s32);
extern void hero_help_track(void);
extern void hero_anim_update(void);
extern void hero_update(void);
extern void hero_floor_material_florana(void);
extern void hero_ledge_search(void *, void *, void *);
extern void hero_find_zipline(void);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern s32 hero_find_visible_target(void);
extern void hero_find_swingshot_node(void);
extern void hero_find_active_swingshot_node(void);
extern void hero_find_blue_swingshot_target(void);
extern void hero_transitions_florana(void);
extern void set_hero_item_moby_flag_bit0(s32);
extern void hero_update_item_visibility(void);
extern void hero_model_color_pulse(void *);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_and_point_effects(void);
extern void hero_gun_arm_raise(void);
extern void hero_idle_glance(void);
extern void hero_head_look(void);
extern void moby_empty_update_20(void);
extern void hero_eyes_follow(void);
extern void hero_glow_colour_get(void);
extern void hero_slope_lean(void);
extern void hero_joint_springs_update(void);
extern void hero_body_moby_sync(void);
extern void hero_attach_matrices(s32);
extern void hero_items_frame(void);
extern void hero_hand_update(void);
extern s32 hero_camera_allowed(void);
extern void camera_pulse_update(void);
extern void hero_scale_update(void);
extern void xp_level_check(void);
extern void hero_footsteps_update(void);
extern void hero_camera_update(void);
extern s32 hero_in_level_vehicle(void);
extern void map_reveal_around(void *);
extern void moby_env_transition_apply(void *);
extern void weapon_hand_moby_hook(void);
extern void hero_shadow_update(void);

/* Florana's per-frame hero update: movement, floor material, ledge and target searches, state
   transitions, camera and effects. When the body byte is nonzero it runs the shorter other-body
   update instead. */
void hero_tick_florana(void) {
    s32 run_search;
    s32 in_search_area;
    vu0_v4 point, probe_top, probe_bottom;

    hero.glow_draw_queued = 0;
    hero.draw_queue_count = 0;
    if (hero.body_kind != 0) {
        hero_critter_body_tick();
        camera_hero_copy(0);
        if (hero.body_kind == 5) hero_help_track();
        return;
    }
    run_search = 0;
    hero_anim_update();
    hero_update();
    hero_floor_material_florana();
    hero_ledge_search(&hero.pos, &hero.rot, &hero.ledge_hang);
    hero_find_zipline();
    if (hero.ground_z == 0.0f || 2.0f < hero.last_ground.z - hero.ground_z || hero.on_material_11 ||
        hero.in_puddle || hero.on_material_13 || hero.on_material_1 || hero.on_material_3) run_search = 1;
    if (pad_pressed_within(0x20, 0x11, 0, 0) != 0) {
        if (0.7f < hero.ground_clearance && 0.10000001f < hero.forward_speed) {
            vec_scale(&point, &hero.vel, 20.0f);
            point.z = 0.0f;
            vec_add_ba(&point, &point, &hero.pos);
            probe_top = point;
            probe_bottom = point;
            probe_top.z += 1.0f;
            probe_bottom.z -= 1.5f;
            if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) run_search = 1;
        }
    }
    if (level_custom_gravity != 0) run_search = 0;
    if (pad_pressed_within(0x20, 4, 0, 0) != 0) {
        if (hero.item_slots[0].item == 0xB) goto force;
        in_search_area = level_current == 5;
        if (level_current == 0x11) {
            *(vu0_q *)&point = 0;
            point.x = 424.5f;
            point.y = 455.7f;
            point.z = 120.27f;
            if (vec_distance_xy(&hero.pos, &point) < 11.5f) {
                if (angle_between(hero.rot.z, fast_atan2(point.x - hero.pos.x, point.y - hero.pos.y)) < 30.0f) in_search_area = 1;
            }
        }
        if (in_search_area) {
            hero_find_visible_target();
            if (hero.unk_AC4 != 0) run_search = 1;
        }
    }
    if (hero.item_slots[0].item == 0xB || run_search != 0) {
force:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if ((hero.grapple_target_in_sight != 0 || hero.swing_target_in_sight != 0 || hero.unk_AC4 != 0) && run_search != 0 &&
            hero.item_select_blocked == 0 && hero.no_hold == 0 && item_owned_11[0] != 0) {
            hero.was_flag = 1;
        }
    }
    hero_transitions_florana();
    if (game_mode_current == 2 || game_mode_current == 6) {
        if (hero.look_cam_ready != 0) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse(hero.body_moby);
    hero_enemy_roster_swap();
    if (hero.body_kind != 0) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise();
    hero_idle_glance();
    hero_head_look();
    moby_empty_update_20();
    hero_eyes_follow();
    hero_glow_colour_get();
    hero_slope_lean();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero.look_cam_ready != 0 || hero_camera_allowed() == 2) {
        if (hero_camera_allowed() == 2 &&
            (camera_transform_florana.counter != 0 || (camera_transform_florana.object != 0 && camera_transform_florana.object->unk_86 == 0))) {
            hero_update_item_visibility();
        } else {
            set_hero_item_moby_flag_bit0(0);
        }
    } else {
        hero_update_item_visibility();
    }
    camera_pulse_update();
    hero_scale_update();
    hero_help_track();
    xp_level_check();
    hero_footsteps_update();
    hero_camera_update();
    if (hero.state != 0x31 || hero_in_level_vehicle() != 0) map_reveal_around(&hero.pos);
    moby_env_transition_apply(hero.body_moby);
    weapon_hand_moby_hook();
    hero_shadow_update();
    if (hero_camera_allowed() != 0 && hero.camera_request != 4 && hero.camera_request != 0x51) hero.camera_request = 0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L02_004B8000 */
