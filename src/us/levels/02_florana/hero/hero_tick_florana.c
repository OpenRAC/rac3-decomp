#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_004B8000 (src/levels/02_florana/L02_004B8000.c) */
#include "vu0.h"

/* localdecomp:start func_L02_004B3DE0 */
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
    u8 * f25C0;
    s32 f25C4;
    u8 pad25C8[0x1C];
    u8 b25E4;
    u8 b25E5;
    u8 pad25E6[0x1];
    u8 b25E7;
    u8 b25E8;
    u8 pad25E9[0x7];
    u8 b25F0;
    u8 pad25F1[0x21B];
    s32 f280C;
} FloranaFrameHero;
extern FloranaFrameHero hero_us;
__asm__(".extern D_001A4BE0, 16");
typedef struct { u8 p0[0x50]; u8 *f50; u8 p54[0x24C]; s16 h2A0; } FloranaCameraView;
extern FloranaCameraView camera_transform_florana_us;
__asm__(".extern D_L02_001E1380, 16");
extern s32 D_L02_001D673C_004B3DE0;
extern s32 D_L02_001D6694_004B3DE0;
extern s32 level_current_us;
extern u8 item_owned_11[];
typedef int u128_t __attribute__((mode(TI)));
extern void hero_critter_body_tick_us(void);
extern void camera_hero_copy(s32);
extern void hero_help_track(void);
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_florana_us(void);
extern void hero_ledge_search(void *, void *, void *);
extern void hero_find_zipline(void);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern void func_003886E8(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern f32 func_00388800(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern s32 hero_find_visible_target(void);
extern void hero_find_swingshot_node(void);
extern void hero_find_active_swingshot_node(void);
extern void hero_find_blue_swingshot_target(void);
extern void hero_transitions_florana(void);
extern void set_hero_item_moby_flag_bit0(s32);
extern void hero_update_item_visibility(void);
extern void hero_model_color_pulse_us(void *);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_and_point_effects(void);
extern void hero_gun_arm_raise_us(void);
extern void hero_idle_glance_us(void);
extern void hero_head_look_us(void);
extern void func_L01_00512478(void);
extern void hero_eyes_follow(void);
extern void func_L01_004DCC10(void);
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
extern void func_L02_004B4898(void);
extern void hero_shadow_update(void);

/* Runs the hero's per-frame update for this level: calls hero_anim_update, hero_update, the eye,
 * head, hand, spring and item updates in order, and decides the gun and action flags, returning
 * early in special modes. */
void hero_tick_florana_us(void) {
    s32 flag;
    s32 near;
    vu0_v4 v, u, w;

    hero_us.h23D2 = 0;
    hero_us.h23D0 = 0;
    if (hero_us.b25E4 != 0) {
        hero_critter_body_tick_us();
        camera_hero_copy(0);
        if (hero_us.b25E4 == 5) hero_help_track();
        return;
    }
    flag = 0;
    hero_anim_update_us();
    hero_update();
    hero_floor_material_florana_us();
    hero_ledge_search(&hero_us.v80, hero_us.v90, &hero_us.v500);
    hero_find_zipline();
    if (hero_us.f338 == 0.0f || 2.0f < hero_us.f308 - hero_us.f338 || hero_us.b147D ||
        hero_us.b1476 || hero_us.b147E || hero_us.b1477 || hero_us.b1478) flag = 1;
    if (pad_pressed_within(0x20, 0x14, 0, 0) != 0) {
        if (0.7f < hero_us.f33C && 0.083333336f < hero_us.f178) {
            func_003886E8(&v, &hero_us.v110, 20.0f);
            v.z = 0.0f;
            vec_add_ba(&v, &v, &hero_us.v80);
            u = v;
            w = v;
            u.z += 1.0f;
            w.z -= 1.5f;
            if (func_003CE740(&u, &w, 2, 0, 0) == 0) flag = 1;
        }
    }
    if (D_L02_001D673C_004B3DE0 != 0) flag = 0;
    if (pad_pressed_within(0x20, 5, 0, 0) != 0) {
        if (hero_us.f1228 == 0xB) goto force;
        near = level_current_us == 5;
        if (level_current_us == 0x11) {
            *(u128_t *)&v = 0;
            v.x = 424.5f;
            v.y = 455.7f;
            v.z = 120.27f;
            if (func_00388800(&hero_us.v80, &v) < 11.5f) {
                if (func_00389468(hero_us.f98, func_00388A28(v.x - hero_us.v80.x, v.y - hero_us.v80.y)) < 30.0f) near = 1;
            }
        }
        if (near) {
            hero_find_visible_target();
            if (hero_us.fAC4 != 0) flag = 1;
        }
    }
    if (hero_us.f1228 == 0xB || flag != 0) {
force:
        hero_find_swingshot_node();
        hero_find_active_swingshot_node();
        hero_find_blue_swingshot_target();
        hero_find_visible_target();
        if ((hero_us.fA28 != 0 || hero_us.hA5E != 0 || hero_us.fAC4 != 0) && flag != 0 &&
            hero_us.b25E8 == 0 && hero_us.b25F0 == 0 && item_owned_11[0] != 0) {
            hero_us.b25E7 = 1;
        }
    }
    hero_transitions_florana();
    if (D_L02_001D6694_004B3DE0 == 2 || D_L02_001D6694_004B3DE0 == 6) {
        if (hero_us.b25E5 != 0) set_hero_item_moby_flag_bit0(0);
        else hero_update_item_visibility();
        camera_hero_copy(0);
        return;
    }
    hero_model_color_pulse_us(hero_us.f25C0);
    hero_enemy_roster_swap();
    if (hero_us.b25E4 != 0) {
        camera_hero_copy(0);
        return;
    }
    UpdateDelayedSounds();
    hero_joint_and_point_effects();
    hero_gun_arm_raise_us();
    hero_idle_glance_us();
    hero_head_look_us();
    func_L01_00512478();
    hero_eyes_follow();
    func_L01_004DCC10();
    hero_slope_lean_us();
    hero_joint_springs_update();
    hero_body_moby_sync();
    hero_attach_matrices(0);
    hero_items_frame();
    hero_hand_update();
    if (hero_us.b25E5 != 0 || hero_camera_allowed() == 2) {
        if (hero_camera_allowed() == 2 &&
            (camera_transform_florana_us.h2A0 != 0 || (camera_transform_florana_us.f50 != 0 && *(s16 *)(camera_transform_florana_us.f50 + 0x86) == 0))) {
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
    xp_level_check_us();
    hero_footsteps_update_us();
    hero_camera_update_us();
    if (hero_us.f25C4 != 0x31 || hero_in_level_vehicle() != 0) map_reveal_around(&hero_us.v80);
    moby_env_transition_apply(hero_us.f25C0);
    func_L02_004B4898();
    hero_shadow_update();
    if (hero_camera_allowed() != 0 && hero_us.f280C != 4 && hero_us.f280C != 0x51) hero_us.f280C = 0x20;
    camera_hero_copy(0);
}
/* localdecomp:end func_L02_004B3DE0 */
