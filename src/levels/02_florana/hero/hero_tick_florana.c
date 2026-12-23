#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L02_004B8000 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 v80;
    u8 v90[8];
    f32 f98;
    u8 pad9C[0x74];
    vu0_v4 v110;
    u8 pad120[0x58];
    f32 f178;
    u8 pad17C[0x18C];
    f32 f308;
    u8 pad30C[0x2C];
    f32 f338;
    f32 f33C;
    u8 pad340[0x1C0];
    vu0_v4 v500;
    u8 pad510[0x518];
    s32 fA28;
    u8 padA2C[0x32];
    s16 hA5E;
    u8 padA60[0x64];
    s32 fAC4;
    u8 padAC8[0x760];
    s32 f1228;
    u8 pad122C[0x24A];
    u8 b1476;
    u8 b1477;
    u8 b1478;
    u8 pad1479[0x4];
    u8 b147D;
    u8 b147E;
    u8 pad147F[0xF51];
    s16 h23D0;
    s16 h23D2;
    u8 pad23D4[0x1EC];
    u8 * moby;
    s32 state;
    u8 pad25C8[0x1C];
    u8 body;
    u8 b25E5;
    u8 pad25E6[0x1];
    u8 b25E7;
    u8 b25E8;
    u8 pad25E9[0x7];
    u8 b25F0;
    u8 pad25F1[0x21B];
    s32 f280C;
} FloranaFrameHero;
extern FloranaFrameHero hero;
__asm__(".extern D_001A4BE0, 16");
typedef struct { u8 p0[0x50]; u8 *f50; u8 p54[0x24C]; s16 h2A0; } FloranaCameraView;
extern FloranaCameraView camera_transform_florana;
__asm__(".extern D_L02_001E1300, 16");
extern s32 level_custom_gravity;
extern s32 game_mode_current;
extern s32 level_current;
extern u8 item_owned_11[];
typedef int u128_t __attribute__((mode(TI)));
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
extern void func_L01_00516468(void);
extern void hero_eyes_follow(void);
extern void func_L01_004E0920(void);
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
extern void func_L02_004B8AE0(void);
extern void hero_shadow_update(void);

/* Florana's per-frame hero update: movement, floor material, ledge and target searches, state
   transitions, camera and effects. When the body byte is nonzero it runs the shorter other-body
   update instead. */
void hero_tick_florana(void) {
    s32 run_search;
    s32 in_search_area;
    vu0_v4 point, probe_top, probe_bottom;

    hero.h23D2 = 0;
    hero.h23D0 = 0;
    if (hero.body != 0) {
        hero_critter_body_tick();
        camera_hero_copy(0);
        if (hero.body == 5) hero_help_track();
        return;
    }
    run_search = 0;
    hero_anim_update();
    hero_update();
    hero_floor_material_florana();
    hero_ledge_search(&hero.v80, hero.v90, &hero.v500);
    hero_find_zipline();
    if (hero.f338 == 0.0f || 2.0f < hero.f308 - hero.f338 || hero.b147D ||
        hero.b1476 || hero.b147E || hero.b1477 || hero.b1478) run_search = 1;
    if (pad_pressed_within(0x20, 0x11, 0, 0) != 0) {
        if (0.7f < hero.f33C && 0.10000001f < hero.f178) {
            vec_scale(&point, &hero.v110, 20.0f);
            point.z = 0.0f;
            vec_add_ba(&point, &point, &hero.v80);
            probe_top = point;
            probe_bottom = point;
            probe_top.z += 1.0f;
            probe_bottom.z -= 1.5f;
            if (coll_line(&probe_top, &probe_bottom, 2, 0, 0) == 0) run_search = 1;
        }
    }
    if (level_custom_gravity != 0) run_search = 0;
    if (pad_pressed_within(0x20, 4, 0, 0) != 0) {
        if (hero.f1228 == 0xB) goto force;
        in_search_area = level_current == 5;
        if (level_current == 0x11) {
            *(u128_t *)&point = 0;
            point.x = 424.5f;
            point.y = 455.7f;
            point.z = 120.27f;
            if (vec_distance_xy(&hero.v80, &point) < 11.5f) {
                if (angle_between(hero.f98, fast_atan2(point.x - hero.v80.x, point.y - hero.v80.y)) < 30.0f) in_search_area = 1;
            }
        }
        if (in_search_area) {
            hero_find_visible_target();
            if (hero.fAC4 != 0) run_search = 1;
        }
    }
    if (hero.f1228 == 0xB || run_search != 0) {
force:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if ((hero.fA28 != 0 || hero.hA5E != 0 || hero.fAC4 != 0) && run_search != 0 &&
            hero.b25E8 == 0 && hero.b25F0 == 0 && item_owned_11[0] != 0) {
            hero.b25E7 = 1;
        }
    }
    hero_transitions_florana();
    if (game_mode_current == 2 || game_mode_current == 6) {
        if (hero.b25E5 != 0) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse(hero.moby);
    hero_enemy_roster_swap();
    if (hero.body != 0) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise();
    hero_idle_glance();
    hero_head_look();
    func_L01_00516468();
    hero_eyes_follow();
    func_L01_004E0920();
    hero_slope_lean();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero.b25E5 != 0 || hero_camera_allowed() == 2) {
        if (hero_camera_allowed() == 2 &&
            (camera_transform_florana.h2A0 != 0 || (camera_transform_florana.f50 != 0 && *(s16 *)(camera_transform_florana.f50 + 0x86) == 0))) {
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
    if (hero.state != 0x31 || hero_in_level_vehicle() != 0) map_reveal_around(&hero.v80);
    moby_env_transition_apply(hero.moby);
    func_L02_004B8AE0();
    hero_shadow_update();
    if (hero_camera_allowed() != 0 && hero.f280C != 4 && hero.f280C != 0x51) hero.f280C = 0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L02_004B8000 */
