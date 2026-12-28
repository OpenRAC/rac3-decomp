#include "common.h"
#include "names/us/levels/data_01.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_hero.h"

/* localdecomp:start func_L01_004FC518 */
#include "vu0.h"

typedef vu0_q HeroVecQword;
typedef struct MobyTransformTrail MobyTransformTrail;
typedef struct Pad_004FC518 Pad_004FC518;
extern s32 moby_play_sound_us(s32, s32, u8 *);
extern void fill_words_us(unsigned int *, unsigned int, int);
extern s32 hero_melee_attack_table_us[][11];
extern f32 hero_anim_blend_curves_us[][25];
extern s32 spline_advance(u8 *, f32 *, s32 *, f32 *, s32, f32);
extern f32 vec_length_xy_us(f32 *);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_signed_us(f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void vec_clamp_length_us(float *, float);
extern s32 hero_sequence_passthrough(s32);
extern void hero_glance_reset(void);
extern u32 hero_item_moby_in_slot(s32);
extern s32 hero_hand_blocks_firing(void);
extern f32 hero_yaw_back(s32);
extern void hero_fire_stop(void);
extern s32 moby_is_wrench(u8 *);
extern void hero_scale_velocity(f32);
extern void hero_stop_motion(void);
extern void hero_wall_slide_sound_stop(void);
extern void hero_eye_update_us(void);
extern f32 hero_frame_yaw(void *, void *);
extern int hero_play_sound(int, int);
extern int hero_strafe_side(void);
extern void hero_queue_sequence(s32, s32);
extern f32 hero_frame_length_xy(char *);
extern void hero_set_up_component(HeroVecQword *, HeroVecQword *, float);
extern int rumble_start_id(unsigned int, int);
extern void hero_guise_end(void);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(MobyTransformTrail *, int, int, float);
extern void clear_moby_transform_history(void *);
extern void hero_change_to_idle(int);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_anim_blend_us(void *, int, int, int);
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage_us(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash_us(int, int, int);
extern void hero_fire_layers_resume_us(int, int);
extern void hero_stick_move(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int hero_skid_exit_us(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_idle_sequence(int);
extern s32 play_time_ticks_us;
extern u8 *water_tiles_us;
extern s32 water_tile_count_us;
extern u32 D_001D545C_005003D0;
extern struct UsageRecords usage_records_us[];
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(u8 *);
extern struct CameraTransform D_L01_001E2A40_005003D0;

/* All resident fields below are views of the single player-state object. */
typedef union {
    u8 b[0x2A00];
    s16 h[0x1500];
    u16 uh[0x1500];
    s32 i[0xA80];
    u32 u[0xA80];
    f32 f[0xA80];
    u8 *ptr[0xA80];
    vu0_q q[0x2A0];
} Hero;
extern struct Hero D_001A4BE0_005003D0;
extern f32 first_level_jump_apex_us, D_L01_001DBD34, D_L01_001DBD38_004FC518, hero_state86_jump_apex_us, hero_state86_jump_gravity_us;
__asm__(".extern D_L01_001DBD30, 4");
__asm__(".extern D_L01_001DBD34, 4");
__asm__(".extern D_L01_001DBD38_004FC518, 4");
__asm__(".extern D_L01_001DBD68, 4");
__asm__(".extern D_L01_001DBD6C, 4");
extern u8 D_L01_001DBE78[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBE78, 0");
extern u8 D_L01_001DBE98_004FC518[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBE98_004FC518, 0");
extern s32 gravity_cylinder_mode;
__asm__(".extern D_L01_001D6740, 4");
extern u8 D_001439F4_005003D0 __attribute__((section(".data")));
extern s32 display_is_50hz_us __attribute__((section(".data")));
extern u8 D_001D545C_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(u8 *);
extern u32 pad_pressed_within(u32, s32, s32 *, Pad_004FC518 *);
extern s32 whip_shock_wave_pending_us;
extern s32 ammo_use(s32, s32);
extern void whip_throw_us(void);
extern void wrench_throw_us(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 hero_was_in_state_within(s32, s32);
extern s32 hero_run_start_keyframes_us[2];
__asm__(".extern D_L01_001DBE70, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init_us(void *, vu0_v4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);

extern u8 D_00142660_005003D0[];
/*
 * Changes the player's action, initializes its movement parameters and selects animation. Uses the
 * regional movement timers, animation blends and unscaled statistics timer.
 */
s32 hero_change_state_us(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    u8 *objectSnapshot;
    struct Moby *hit_10, *hit_29, *hit_44, *hit_45, *hit_52;
    s32 oldStep;
    u8 wasGliding;
    u8 oldWeapon;
    s32 current, mode, index;
    f32 angle_13;
    u32 animation_13;
    u32 animation_14;
    s32 selected_13;
    s32 selected_14;
    s32 selected_15;
    s32 selected_83;
    s32 selected_8, selected_9, selected_18, selected_21, selected_22;
    u32 animation_16, animation_21, animation_22, animation_41;
    f32 angle_53;
    f32 value_18, value_21, value_22;
    u8 wasFlag;
    if (!hero_can_change_state(action, animate)) return 0;
    objectSnapshot = D_001A4BE0_005003D0.body_moby;
    hero_state_history_push();
    oldStep = D_001A4BE0_005003D0.substate;
    wasGliding = D_001A4BE0_005003D0.item_select_blocked;
    wasFlag = D_001A4BE0_005003D0.was_flag;
    D_001A4BE0_005003D0.state = action;
    D_001A4BE0_005003D0.substate = 0;
    if (D_001A4BE0_005003D0.look_cam_ready == 1) D_001A4BE0_005003D0.look_cam_ready = 0;
    D_001A4BE0_005003D0.no_firing = 0;
    if (D_001A4BE0_005003D0.body_kind == 0) {
        D_001A4BE0_005003D0.body_moby->ray_coll = 0;
        D_001A4BE0_005003D0.tilt_disabled = 0;
        D_001A4BE0_005003D0.item_select_blocked = 0;
        D_001A4BE0_005003D0.pickup_instant = 0;
        D_001A4BE0_005003D0.no_hold = 0;
        if (D_001A4BE0_005003D0.ground_frames) D_001A4BE0_005003D0.was_flag = 0;
        clear_moby_transform_history((void *)(D_001A4BE0_005003D0.unk_1B90));
    }
    if (D_001A4BE0_005003D0.rumble_timer == 0) rumble_stop_all(0);
    if (D_001A4BE0_005003D0.body_kind == 3 && (u32)(D_001A4BE0_005003D0.state - 0x51) >= 9 && (u32)(D_001A4BE0_005003D0.state - 0x66) >= 4 &&
        D_001A4BE0_005003D0.state != 0 && D_001A4BE0_005003D0.state != 1) { hero_guise_end(); D_001A4BE0_005003D0.state = action; }
    hero_fire_layers_resume_us(D_001A4BE0_005003D0.prev_state, D_001A4BE0_005003D0.state);
    D_001A4BE0_005003D0.blink_delay_range = 0;
    switch (action) {
    case 0xaf:
        D_001A4BE0_005003D0.body_kind = 0;
        goto finish;
    case 0x0:
        D_001A4BE0_005003D0.state_type = 0;
        D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.item_slots[0].item == 0x27) hero_fire_stop();
        D_001A4BE0_005003D0.unk_2877 = 0;
        D_001A4BE0_005003D0.idle_timer = rand_int_us(50, 100);
        hero_glance_reset();
        if (D_001A4BE0_005003D0.body_kind) { hero_change_to_idle(0); return 1; }
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.strafe_flag_wade && vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.momentum) > 0.008333333768f) { hero_change_state_us(0x2e, 1); return 0; }
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.frames_off_any == 0) { hero_change_state_us(0x7b, 1); return 0; }
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        D_001A4BE0_005003D0.state_type = 0;
        qzero(&D_001A4BE0_005003D0.momentum);
        D_001A4BE0_005003D0.camera_request = 0;
        hero_scale_velocity(0.0f);
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_idle_sequence(0), 0, 9.0f);
        if (D_001A4BE0_005003D0.prop_moby) moby_anim_blend_us(D_001A4BE0_005003D0.prop_moby, 0, 0, 9);
        goto finish;
    case 0x39:
        D_001A4BE0_005003D0.state_type = 20; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 12.0f); goto finish;
    case 0x82:
        hero_guise_end();
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.health = 0; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.momentum, 0.05833333731f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0xb1:
        D_001A4BE0_005003D0.state_type = 7; D_001A4BE0_005003D0.camera_request = 0;
        hero_stop_motion();
        hero_wall_slide_sound_stop();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0x81:
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.float_height = D_001A4BE0_005003D0.water_height - 0.37f; D_001A4BE0_005003D0.health = 0;
        D_001A4BE0_005003D0.surface_bob_rate = D_001A4BE0_005003D0.vel.z * 0.2f;
        if (D_001A4BE0_005003D0.surface_bob_rate < -0.1166666746f) D_001A4BE0_005003D0.surface_bob_rate = -0.1166666746f;
        D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.surface_bob = D_001A4BE0_005003D0.pos.z - D_001A4BE0_005003D0.float_height; (*(Hero *)&D_001A4BE0_005003D0).u[0x1cc] = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 11.0f); goto finish;
    case 0x50:
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.no_cap_timer = 10000; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.float_height = D_001A4BE0_005003D0.water_height - 0.15f; D_001A4BE0_005003D0.health = 0;
        D_001A4BE0_005003D0.surface_bob_rate = D_001A4BE0_005003D0.vel.z * 0.2f;
        if (D_001A4BE0_005003D0.surface_bob_rate < -0.1166666746f) D_001A4BE0_005003D0.surface_bob_rate = -0.1166666746f;
        (*(Hero *)&D_001A4BE0_005003D0).u[0x1cc] = 0; D_001A4BE0_005003D0.surface_bob = D_001A4BE0_005003D0.pos.z - D_001A4BE0_005003D0.float_height;
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 11.0f); goto finish;
    case 0x32: {
        s32 n;
        D_001A4BE0_005003D0.state_type = 17; D_001A4BE0_005003D0.camera_request = 11; D_001A4BE0_005003D0.item_select_blocked = 1; (*(Hero *)&D_001A4BE0_005003D0).u[0x26f] = 0;
        if (D_001A4BE0_005003D0.prev_state_type == 0x12) { hero_play_sound(3, 0); D_001A4BE0_005003D0.substate = 1; }
        else D_001A4BE0_005003D0.swim_min_timer = 45;
        D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.swim_dive_time = 0;
        n = 12;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, n); goto finish; }
    case 0x34: {
        s32 f;
        D_001A4BE0_005003D0.state_type = 17; D_001A4BE0_005003D0.camera_request = 11; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.swim_min_timer = 60;
        if (D_001A4BE0_005003D0.prev_state_type == 0x12) { hero_play_sound(3, 0); D_001A4BE0_005003D0.substate = 1; }
        D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.swim_dive_time = 0;
        f = D_001A4BE0_005003D0.prev_state == 0x32 ? 15 : 11;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        D_001A4BE0_005003D0.state_type = 17; D_001A4BE0_005003D0.camera_request = 11; D_001A4BE0_005003D0.item_select_blocked = 1;
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.blink_delay_range = 0x68;
        selected_8 = D_001A4BE0_005003D0.prev_state == 0x34 ? -2 : 35;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)selected_8); goto finish;
    case 0x36:
        D_001A4BE0_005003D0.state_type = 18; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.splash_effect_timer = 0;
        if (D_001A4BE0_005003D0.prev_state_type == 0x11) {
            hero_water_splash_us(3, 10, 0);
            if (water_tiles_us) water_grid_disturb(water_tiles_us, water_tile_count_us, 0, D_001A4BE0_005003D0.pos.x, D_001A4BE0_005003D0.pos.y, 0.4f, 0.3f);
        } else if (D_001A4BE0_005003D0.vel.z < -0.008333333768f) {
            selected_9 = (s32)(fabs_asm(D_001A4BE0_005003D0.vel.z) * 300.0f);
            if (selected_9 > 40) selected_9 = 40;
            hero_water_splash_us(3, selected_9, 1);
            if (water_tiles_us) water_grid_disturb(water_tiles_us, water_tile_count_us, 0, D_001A4BE0_005003D0.pos.x, D_001A4BE0_005003D0.pos.y, 0.5f, -0.4f);
            D_001A4BE0_005003D0.splash_effect_timer = 75;
        }
        D_001A4BE0_005003D0.surface_bob_rate = D_001A4BE0_005003D0.vel.z * 0.37f; D_001A4BE0_005003D0.surface_still_timer = 0;
        if (D_001A4BE0_005003D0.surface_bob_rate < -0.1166666746f) D_001A4BE0_005003D0.surface_bob_rate = -0.1166666746f;
        D_001A4BE0_005003D0.float_height = D_001A4BE0_005003D0.water_height; (*(Hero *)&D_001A4BE0_005003D0).u[0x1cc] = 0;
        D_001A4BE0_005003D0.surface_bob = (D_001A4BE0_005003D0.pos.z - D_001A4BE0_005003D0.water_height) - -0.12f;
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.momentum.z = 0;
        vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.momentum, 0.09166666865f);
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 22.0f); goto finish;
    case 0x77: case 0x78:
        D_001A4BE0_005003D0.state_type = 7; D_001A4BE0_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f); D_001A4BE0_005003D0.item_select_blocked = 1; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.vel);
        hit_10 = damage_queue_get(D_001A4BE0_005003D0.body_moby, 1, 0);
        if (hit_10) hero_damage_us((s32)(hit_10->scale));
        else hero_damage_us(1);
        D_001A4BE0_005003D0.invulnerable_frames = 77;
        if (animate) {
            if (D_001A4BE0_005003D0.state == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            D_001A4BE0_005003D0.body_moby->anim_time = hero_anim_blend_curves_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x304]][D_001A4BE0_005003D0.anim_blend_step++];
            goto finish;
        }
        goto finish;
    case 0x35:
        D_001A4BE0_005003D0.state_type = 18; D_001A4BE0_005003D0.camera_request = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x26f] = 0;
        D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.surface_still_timer = 45; D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 17.0f); goto finish;
    case 0x6c:
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.jump_button_frames > 50 && usage_records_us[12].count < 0xFFFF) usage_records_us[12].count++;
        if (usage_records_us[12].maximum < (u32)play_time_ticks_us) usage_records_us[12].maximum = (u32)play_time_ticks_us;
        usage_records_us[12].levels = (usage_records_us[12].levels | (1u << D_001D545C_005003D0)) | 0x80000000u;
        if (D_001A4BE0_005003D0.swim_cross_tap_count > 2 && usage_records_us[29].count < 0xFFFF) usage_records_us[29].count++;
        if (usage_records_us[29].maximum < (u32)play_time_ticks_us) usage_records_us[29].maximum = (u32)play_time_ticks_us;
        usage_records_us[29].levels = (usage_records_us[29].levels | (1u << D_001D545C_005003D0)) | 0x80000000u;
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 10.0f); goto finish;
    case 0x84:
        D_001A4BE0_005003D0.state_type = 20; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 10.0f); goto finish;
    case 0x1:
        D_001A4BE0_005003D0.camera_request = 4;
        D_001A4BE0_005003D0.state_type = 0;
        if (D_001A4BE0_005003D0.body_kind) {
            vec_set_length_us(dir, &D_001A4BE0_005003D0.unk_20, D_001A4BE0_005003D0.look_eye_height);
            vec_add_ab(dir, dir, &D_001A4BE0_005003D0.pos);
            fps_cam_init_us(D_001A4BE0_005003D0.look_cam_matrix, (vu0_v4 *)dir, D_001A4BE0_005003D0.rot.z, D_001A4BE0_005003D0.body_moby, 0.0f);
            fps_cam_reset(D_001A4BE0_005003D0.look_cam_matrix, (vu0_v4 *)dir, D_001A4BE0_005003D0.rot.z, 0.0f);
            hero_eye_update_us();
        }
        if (D_001A4BE0_005003D0.firing_held) goto finish;
        animation_16 = hero_idle_sequence(1);
        if (D_001A4BE0_005003D0.body_moby->cur_seq == animation_16 || !animate) goto finish;
        hero_anim_set(animation_16, 0, 18.0f); goto finish;
    case 0x2f:
        D_001A4BE0_005003D0.state_type = 8; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.vel); D_001A4BE0_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 5.0f); D_001A4BE0_005003D0.idle_anim_delay = 7;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        D_001A4BE0_005003D0.state_type = 1;
        D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.prev_state_type != 0x4 && D_001A4BE0_005003D0.prev_state_type2 != 0x4) D_001A4BE0_005003D0.speed = hero_frame_length_xy((char *)&D_001A4BE0_005003D0.resolved_velocity);
        (*(vu0_q *)&D_001A4BE0_005003D0.run_dir = *(vu0_q *)&D_001A4BE0_005003D0.facing_dir);
        D_001A4BE0_005003D0.release_flag = 0;
        D_001A4BE0_005003D0.run_yaw = D_001A4BE0_005003D0.rot.z;
        if (D_001A4BE0_005003D0.speed > 0.1166666746f) D_001A4BE0_005003D0.speed = 0.1166666746f;
        D_001A4BE0_005003D0.skid = 0;
        hero_stick_move(0, 1.0f);
        value_18 = angle_between_us(D_001A4BE0_005003D0.rot.z, D_001A4BE0_005003D0.move_angle);
        if (value_18 > DEG_TO_RAD(90.0f) &&
            (D_001A4BE0_005003D0.prev_state_type == 0x4 || D_001A4BE0_005003D0.prev_state == 0x3 || D_001A4BE0_005003D0.prev_state2 == 0x3)) D_001A4BE0_005003D0.speed = 0;
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (D_001A4BE0_005003D0.on_no_jump_ground) {
            if (D_001A4BE0_005003D0.frames_off_any == 0 || D_001A4BE0_005003D0.ground_clearance < 0.3f) { hero_change_state_us(0x7b, 1); return 0; }
        }
        if (D_001A4BE0_005003D0.strafe_flag_wade || D_001A4BE0_005003D0.state == 0x2e) {
            if (D_001A4BE0_005003D0.speed > 0.1283333302f) D_001A4BE0_005003D0.speed = 0.1283333302f;
            (*(Hero *)&D_001A4BE0_005003D0).u[0x3e] = 0;
            vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.intended_vel, 0.1283333302f);
            D_001A4BE0_005003D0.state = 0x2e; (*(Hero *)&D_001A4BE0_005003D0).u[0xf9] = 0;
            if ((D_001A4BE0_005003D0.lockon_strafing || (D_001A4BE0_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && D_001A4BE0_005003D0.lockon_strafe_back) hero_anim_set(0x7b, 0, 8.0f);
            else hero_anim_set(0x32, 0, 8.0f);
            goto finish;
        }
        if (D_001A4BE0_005003D0.wading || D_001A4BE0_005003D0.state == 0x75) {
            D_001A4BE0_005003D0.state = 0x75;
            hero_anim_set(!D_001A4BE0_005003D0.body_moby->pclass->sequences[80] ? 3 : 0x50, 0, 8.0f); goto finish;
        }
        D_001A4BE0_005003D0.substate = 0;
        D_001A4BE0_005003D0.run_turning = 0; D_001A4BE0_005003D0.run_start_blending = 0;
        if (!animate) goto finish;
        selected_18 = 8;
        if (hero_low_health()) selected_18 = 12;
        if (D_001A4BE0_005003D0.prev_state2 == 0x22 || D_001A4BE0_005003D0.prev_state == 0x22) selected_18 = 15;
        if (D_001A4BE0_005003D0.prev_state2 == 0x88 || D_001A4BE0_005003D0.prev_state == 0x88) selected_18 = 15;
        if (D_001A4BE0_005003D0.prev_state == 0x13) selected_18 = 13;
        if (D_001A4BE0_005003D0.prev_state2 == 0x6 || D_001A4BE0_005003D0.prev_state2 == 0x2c) selected_18 = 18;
        if (D_001A4BE0_005003D0.prev_state_type2 == 0x4 && D_001A4BE0_005003D0.landed_frames > 5) selected_18 = 13;
        hero_anim_set(D_001A4BE0_005003D0.substate + 3, hero_run_start_keyframes_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x972]], (f32)selected_18); goto finish;
    case 0x80: {
        s32 n;
        D_001A4BE0_005003D0.state_type = 28; D_001A4BE0_005003D0.blink_delay_range = 0x68; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.vel); D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.unk_984 = 0;
        if (D_001A4BE0_005003D0.item_slots[1].item != 0x1d) { D_001A4BE0_005003D0.saved_item_1 = D_001A4BE0_005003D0.item_slots[1].item; D_001A4BE0_005003D0.pending_item_1 = 0x1d; }
        n = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, n); goto finish; }
    case 0x66:
        D_001A4BE0_005003D0.state_type = 1; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.speed = vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.resolved_velocity);
        D_001A4BE0_005003D0.no_firing = 1;
        if (!D_001A4BE0_005003D0.body_kind) hero_fire_stop();
        if (!animate) goto finish;
        if (D_001A4BE0_005003D0.body_kind == 3) { hero_anim_set(5, 0, 8.0f); goto finish; }
        if (D_001A4BE0_005003D0.body_kind == 1) { hero_anim_set(0x19, 0, 8.0f); goto finish; }
        if (D_001A4BE0_005003D0.body_kind != 0) goto finish;
        hero_anim_set(D_001A4BE0_005003D0.substate + 3, hero_run_start_keyframes_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x972]], 8.0f); goto finish;
    case 0x30:
        D_001A4BE0_005003D0.state_type = 16; D_001A4BE0_005003D0.camera_request = 3; D_001A4BE0_005003D0.item_select_blocked = 1;
        fill_words_us((unsigned int *)(&D_001A4BE0_005003D0.move_angle2), 0, 0x20);
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 15.0f); goto finish;
    case 0x3:
        D_001A4BE0_005003D0.state_type = 1; D_001A4BE0_005003D0.camera_request = 0;
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.strafe_flag_wade) { hero_change_state_us(0x2e, 1); return 0; }
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.frames_off_any == 0) { hero_change_state_us(0x7b, 1); return 0; }
        if (hero_skid_exit_us()) return 0;
        if (hero_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_us(0x0, 0)) hero_anim_set(hero_idle_sequence(0), 0, 18.0f);
            return 0;
        }
        if (!animate) goto finish;
        animation_21 = objectSnapshot[0x42];
        {
            value_21 = D_001A4BE0_005003D0.anim_frame; selected_21 = 6;
            if (hero_sequence_passthrough(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            hero_anim_set(selected_21, 4, 9.0f);
            goto finish;
        }
    case 0x67:
        D_001A4BE0_005003D0.state_type = 1; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.speed = hero_frame_length_xy((char *)&D_001A4BE0_005003D0.resolved_velocity); (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (!animate) goto finish;
        animation_22 = objectSnapshot[0x42]; {
            value_22 = D_001A4BE0_005003D0.anim_frame; selected_22 = 6;
            if (hero_sequence_passthrough(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            hero_anim_set(selected_22, 4, 9.0f);
            goto finish;
        }
    case 0x4:
        D_001A4BE0_005003D0.state_type = 12; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.speed = vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.speed > 0.1166666746f) D_001A4BE0_005003D0.speed = 0.1166666746f;
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.frames_off_any == 0) { hero_change_state_us(0x7b, 1); return 0; }
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        vec_clamp_length_us((float *)&D_001A4BE0_005003D0.momentum, 0.1166666746f);
        if (D_001A4BE0_005003D0.forward_speed > 0.05833333731f) hero_play_sound(9, 0);
        if (animate) {
            if (D_001A4BE0_005003D0.body_moby->prev_seq == hero_idle_sequence(0)) hero_anim_set(13, 2, 9.0f);
            else hero_anim_set(13, 2, 14.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        D_001A4BE0_005003D0.state_type = 33; D_001A4BE0_005003D0.camera_request = 0;

        D_001A4BE0_005003D0.move_angle = fast_atan2_us(D_001A4BE0_005003D0.second_target->position.x - D_001A4BE0_005003D0.pos.x,
                                    D_001A4BE0_005003D0.second_target->position.y - D_001A4BE0_005003D0.pos.y);
        D_001A4BE0_005003D0.unk_A9C = 0; { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        D_001A4BE0_005003D0.state_type = 33; D_001A4BE0_005003D0.no_firing = 1; D_001A4BE0_005003D0.camera_request = 0;
        goto finish;
    case 0x23:
        D_001A4BE0_005003D0.state_type = 13; D_001A4BE0_005003D0.camera_request = 7;

        D_001A4BE0_005003D0.move_angle = fast_atan2_us(D_001A4BE0_005003D0.grapple_target->position.x - D_001A4BE0_005003D0.pos.x,
                                    D_001A4BE0_005003D0.grapple_target->position.y - D_001A4BE0_005003D0.pos.y);
        if (D_001A4BE0_005003D0.prev_state == 0x28) (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.intended_vel);
        { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        D_001A4BE0_005003D0.state_type = 13;
        D_001A4BE0_005003D0.camera_request = 7;
        (*(Hero *)&D_001A4BE0_005003D0).i[0x288] = 0;
        D_001A4BE0_005003D0.grapple_pull_ending = 0;
        D_001A4BE0_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 10.0f); goto finish;
    case 0x25:
        D_001A4BE0_005003D0.state_type = 13; D_001A4BE0_005003D0.camera_request = 7; D_001A4BE0_005003D0.no_firing = 1; (*(Hero *)&D_001A4BE0_005003D0).i[0x288] = 0; D_001A4BE0_005003D0.grapple_pull_ending = 0;
        D_001A4BE0_005003D0.tether_radius = vec_distance_us(&D_001A4BE0_005003D0.pos, &D_001A4BE0_005003D0.grapple_target->position);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 5.0f); goto finish;
    case 0x2b: {
        struct Moby *p = (struct Moby *)D_001A4BE0_005003D0.swing_target;
        struct HeroChangeRecord *q;
        (*(Hero *)&D_001A4BE0_005003D0).u[0x29a] = 0; D_001A4BE0_005003D0.state_type = 14; D_001A4BE0_005003D0.camera_request = 7; D_001A4BE0_005003D0.swing_target_moby = p; D_001A4BE0_005003D0.swing_hooked = 0;
        D_001A4BE0_005003D0.swing_anim_dir = 0; D_001A4BE0_005003D0.swing_entry_push = 1; D_001A4BE0_005003D0.no_firing = 1; (*(Hero *)&D_001A4BE0_005003D0).u[0x29d] = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x29e] = 0;
        q = p->pvar;
        D_001A4BE0_005003D0.swing_rest_length = q->swing_rest_length;
        if (q->unk_10 == D_001A4BE0_005003D0.swing_length_vel) q->unk_14 = q->unk_0C; else q->unk_14 = q->unk_10;
        D_001A4BE0_005003D0.swing_rope_spring_k = 0.02500000037f; D_001A4BE0_005003D0.swing_rope_damping = 0.3300000131f; qzero(&D_001A4BE0_005003D0.rot_spring_velocity); D_001A4BE0_005003D0.swing_rope_max_speed = 0.1833333373f;
        D_001A4BE0_005003D0.grapple_lockout_timer = 0x28;
        if (q->swing_rope_spring_k != 0.0f) D_001A4BE0_005003D0.swing_rope_spring_k = q->swing_rope_spring_k;
        if (q->damping != 0.0f) D_001A4BE0_005003D0.swing_rope_damping = q->damping;
        if (q->damage != 0.0f) D_001A4BE0_005003D0.swing_rope_max_speed = q->damage;
        D_001A4BE0_005003D0.swing_yaw = fast_atan2_us(D_001A4BE0_005003D0.swing_target_moby->position.x - D_001A4BE0_005003D0.pos.x, D_001A4BE0_005003D0.swing_target_moby->position.y - D_001A4BE0_005003D0.pos.y);
        D_001A4BE0_005003D0.swing_length = vec_distance_us(&D_001A4BE0_005003D0.pos, &D_001A4BE0_005003D0.swing_target_moby->position);
        D_001A4BE0_005003D0.swing_gravity = 0.007500000298f;
        if (D_001A4BE0_005003D0.prev_state_type == 4) D_001A4BE0_005003D0.swing_gravity = D_001A4BE0_005003D0.air_gravity;
        else if (D_001A4BE0_005003D0.prev_state_type == 2) D_001A4BE0_005003D0.swing_gravity = D_001A4BE0_005003D0.fall_gravity;
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 11.0f); D_001A4BE0_005003D0.anim_rate = 0.7f;
        goto finish; }
    case 0x2c:
        D_001A4BE0_005003D0.state_type = 2; qzero(&D_001A4BE0_005003D0.rot_spring_velocity); D_001A4BE0_005003D0.camera_request = 7; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 15.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        D_001A4BE0_005003D0.state_type = 15; D_001A4BE0_005003D0.camera_request = 3; D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.delta = 1; D_001A4BE0_005003D0.grind_yaw_offset = -DEG_TO_RAD(90.0f); D_001A4BE0_005003D0.rail_off_frames = 0; D_001A4BE0_005003D0.grind_high_frames = 0; D_001A4BE0_005003D0.grind_anim_variant = 0;
        if (D_001A4BE0_005003D0.prev_state_type != 0xf) { (*(Hero *)&D_001A4BE0_005003D0).i[0x185] = 0; D_001A4BE0_005003D0.grind_pose = -1; D_001A4BE0_005003D0.grind_base_speed = 0.0f; }
        start = D_001A4BE0_005003D0.rail_segment_distance; (*(Hero *)&D_001A4BE0_005003D0).i[0x194] = 0; D_001A4BE0_005003D0.unk_654 = 0; D_001A4BE0_005003D0.unk_65E = 0; D_001A4BE0_005003D0.unk_624 = 0; D_001A4BE0_005003D0.rail_gap_ahead = 0; D_001A4BE0_005003D0.grind_auto_a = 0; D_001A4BE0_005003D0.grind_auto_b = 0; count = D_001A4BE0_005003D0.rail_segment; value = start;
        spline_advance(D_001A4BE0_005003D0.rail_spline, pos, &count, &value, D_001A4BE0_005003D0.rail_spline_loops, 1.0f);
        vec_sub_ab(dir, pos, &D_001A4BE0_005003D0.pos);
        if (vec_length_us(dir) > 0.001f) {
            vec_set_length_us(dir, dir, 1.0f);
            if (D_001A4BE0_005003D0.prev_state_type != 0xf) D_001A4BE0_005003D0.grind_base_speed = vec3_dot_us((&D_001A4BE0_005003D0.vel), dir);
        }
        if (D_001A4BE0_005003D0.grind_look_moby) {
            f32 toward = fast_atan2_us(((struct HeroChangeStateThranGrindStanceObject *)D_001A4BE0_005003D0.grind_look_moby)->unk_10 - D_001A4BE0_005003D0.pos.x, ((struct HeroChangeStateThranGrindStanceObject *)D_001A4BE0_005003D0.grind_look_moby)->unk_14 - D_001A4BE0_005003D0.pos.y);
            if (angle_between_us(toward, angle_add_us(D_001A4BE0_005003D0.grind_yaw_offset, fast_atan2_us(dir[0], dir[1]))) > DEG_TO_RAD(90.0f)) {
                D_001A4BE0_005003D0.grind_yaw_offset = DEG_TO_RAD(90.0f); D_001A4BE0_005003D0.grind_anim_variant = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(D_001A4BE0_005003D0.grind_anim_variant + 0x2c, 0, 6.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        D_001A4BE0_005003D0.state_type = 26; D_001A4BE0_005003D0.camera_request = 3; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.zipline_end_frames = 0; (*(Hero *)&D_001A4BE0_005003D0).i[0x1ae] = 0;
        start = D_001A4BE0_005003D0.zip_position; count = D_001A4BE0_005003D0.zip_segment; value = start;
        spline_advance(D_001A4BE0_005003D0.zip_spline, pos, &count, &value, D_001A4BE0_005003D0.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &D_001A4BE0_005003D0.pos);
        if (vec_length_us(dir) > 0.001f) {
            vec_set_length_us(dir, dir, 1.0f);
            D_001A4BE0_005003D0.zipline_speed = vec3_dot_us((&D_001A4BE0_005003D0.vel), dir);
        }
        D_001A4BE0_005003D0.zipline_speed = D_001A4BE0_005003D0.zipline_speed * 0.5f;
        if (D_001A4BE0_005003D0.zipline_speed < 0.0f) D_001A4BE0_005003D0.zipline_speed = 0.0f;
        hero_anim_set(0x5a, 0, 8.0f); goto finish; }
    case 0x17:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13;
        D_001A4BE0_005003D0.ledge_pull_gravity = 0.006111111492f; D_001A4BE0_005003D0.ledge_smoothed_z = D_001A4BE0_005003D0.pos.z;
        if (D_001A4BE0_005003D0.prev_state_type == 0x4) { D_001A4BE0_005003D0.ledge_pull_gravity = D_001A4BE0_005003D0.air_gravity; D_001A4BE0_005003D0.ledge_smoothed_z = D_001A4BE0_005003D0.smoothed_ground_z; }
        D_001A4BE0_005003D0.no_hold = 1; D_001A4BE0_005003D0.no_firing = 1;
        if (!animate) goto finish;
        if (D_001A4BE0_005003D0.speed_own_b > 0.05833333731f) hero_anim_set(0x20, 0, 9.0f);
        else hero_anim_set(0x20, 1, 11.0f);
        goto finish;
    case 0x18:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.no_hold = 1; D_001A4BE0_005003D0.camera_request = 13;
        D_001A4BE0_005003D0.no_firing = 1; D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 6.0f); goto finish;
    case 0x19:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13; D_001A4BE0_005003D0.no_hold = 1; D_001A4BE0_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 6.0f); goto finish;
    case 0x1a:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13; D_001A4BE0_005003D0.no_hold = 1; D_001A4BE0_005003D0.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 6.0f); goto finish;
    case 0x7b:
        D_001A4BE0_005003D0.state_type = 2; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 12.0f); goto finish;
    case 0x6: case 0x79:
        D_001A4BE0_005003D0.state_type = 2; D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.state == 0x79) D_001A4BE0_005003D0.state_type = 0x14;
        D_001A4BE0_005003D0.fall_gravity = 0.006111111492f;
        D_001A4BE0_005003D0.fall_stickless_decel = 0.001944444492f;
        if (D_001A4BE0_005003D0.state == 0x79) {
            if (!D_001A4BE0_005003D0.body_kind) D_001A4BE0_005003D0.unk_285A = hero_play_sound(14, 0x20);
            D_001A4BE0_005003D0.fatal_fall_roll_target = rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
            D_001A4BE0_005003D0.fatal_fall_pitch_target = rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
        }
        D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.substate = 0;
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (!animate) goto finish;
        if (D_001A4BE0_005003D0.body_kind == 1) { hero_anim_set(4, 0, 8.0f); return 1; }
        if (D_001A4BE0_005003D0.body_kind == 3) { hero_anim_set(0x15, 0, 8.0f); return 1; }
        if (D_001A4BE0_005003D0.ground_clearance > 1.75f) { hero_anim_set(11, 0, 12.0f); D_001A4BE0_005003D0.substate = 1; goto finish; }
        hero_anim_set(10, 0, 10.0f); goto finish;
    case 0xb0:
        D_001A4BE0_005003D0.state_type = 0x25; qzero(&D_001A4BE0_005003D0.intended_vel); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 7.0f); goto finish;
    case 0x8: {
        s32 n = -2;
        D_001A4BE0_005003D0.state_type = 5; D_001A4BE0_005003D0.blink_delay_range = 0x68; D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.speed_own_a > 0.07500000298f) hero_scale_velocity(0.07500000298f / D_001A4BE0_005003D0.speed_own_a);
        (*(Hero *)&D_001A4BE0_005003D0).i[0xa13] = 0; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, n); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (D_001A4BE0_005003D0.state != 0x86 && D_001A4BE0_005003D0.ground_moby &&
            (D_001A4BE0_005003D0.ground_moby->oclass == 0x9B9 || D_001A4BE0_005003D0.ground_moby->oclass == 0xF05)) {
            hero_change_state_us(0x86, 1); return 0;
        }
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.stuck_frames < 15) {
            if (D_001A4BE0_005003D0.frames_off_any == 0 || D_001A4BE0_005003D0.ground_clearance < 1.0f) { hero_change_state_us(0x7b, 1); return 0; }
        }
        if (D_001A4BE0_005003D0.state != 0x73 && D_001A4BE0_005003D0.gravity_boots_on == 1 && action != 0xe &&
            action != 0x38 && !gravity_cylinder_mode) { hero_change_state_us(0x73, 1); return 0; }
        if (D_001A4BE0_005003D0.prev_state == 0x11 && !D_001A4BE0_005003D0.unk_285E) D_001A4BE0_005003D0.unk_285F++;
        else D_001A4BE0_005003D0.unk_285F = 0;
        if (D_001A4BE0_005003D0.unk_212) {
            D_001A4BE0_005003D0.state = D_001A4BE0_005003D0.prev_state; D_001A4BE0_005003D0.substate = oldStep; D_001A4BE0_005003D0.state_timer = D_001A4BE0_005003D0.prev_state_timer;
            return 0;
        }
        D_001A4BE0_005003D0.state_type = 4;
        if ((u32)(action - 0x28) < 2) D_001A4BE0_005003D0.camera_request = 3; else D_001A4BE0_005003D0.camera_request = 0x50;
        if (D_001A4BE0_005003D0.state == 0x7 || D_001A4BE0_005003D0.state == 0xf || D_001A4BE0_005003D0.state == 0xd ||
            (D_001A4BE0_005003D0.state == 0xb && D_001A4BE0_005003D0.prev_state_type != 0x4) || D_001A4BE0_005003D0.state == 0x69) {
            oldWeapon = D_001A4BE0_005003D0.ground_sound_class;
            hero_footstep_sound(oldWeapon, 0, 0, 30);
            hero_footstep_sound(oldWeapon, 1, 0, 30);
        }
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.state != 0x12 && D_001A4BE0_005003D0.in_puddle && D_001A4BE0_005003D0.pos.z < D_001A4BE0_005003D0.water_height + 0.5f)
            hero_water_splash_us(3, 0x10, 0);
        if (D_001A4BE0_005003D0.state == 0x6b) hero_play_sound(8, 0);
        D_001A4BE0_005003D0.smoothed_ground_z = D_001A4BE0_005003D0.pos.z; D_001A4BE0_005003D0.air_gravity = 0.008249999955f; D_001A4BE0_005003D0.velocity_key = -1; D_001A4BE0_005003D0.jump_air_accel = 0.00555555569f; D_001A4BE0_005003D0.past_jump_apex = 0; D_001A4BE0_005003D0.landed_frames = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x120] = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x121] = 0; D_001A4BE0_005003D0.velocity_keys_active = 0; D_001A4BE0_005003D0.jump_air_decel = 0.003055555746f; D_001A4BE0_005003D0.fall_start_distance = 2.5f; D_001A4BE0_005003D0.strafe_flag_wade2 = D_001A4BE0_005003D0.strafe_flag_wade; D_001A4BE0_005003D0.jump_max_frames = 0x50; D_001A4BE0_005003D0.jump_blocked_ahead = 0; D_001A4BE0_005003D0.jump_allows_items = 0; D_001A4BE0_005003D0.can_chain_flip = 0; D_001A4BE0_005003D0.can_double_jump = 0; D_001A4BE0_005003D0.fall_delay_frames = 0x46; D_001A4BE0_005003D0.glide_min_frames = 0; D_001A4BE0_005003D0.jump_anim_retime_scale = 0.5f; D_001A4BE0_005003D0.jump_air_max = 0.1028333381f; D_001A4BE0_005003D0.jump_air_turn_cap = DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME; D_001A4BE0_005003D0.jump_max_fall = 0.8333333731f; D_001A4BE0_005003D0.jump_apex_gravity = 0.0f; D_001A4BE0_005003D0.unk_46F[0] = 0; D_001A4BE0_005003D0.unk_285C = 0;
        if (D_001A4BE0_005003D0.state == 0x7 || D_001A4BE0_005003D0.state == 0x69) {
            D_001A4BE0_005003D0.jump_height = 1.42f; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 30.0f;
            D_001A4BE0_005003D0.jump_land_key = 12.0f; D_001A4BE0_005003D0.jump_max_height = 2.7f; D_001A4BE0_005003D0.jump_min_height = 1.42f; D_001A4BE0_005003D0.jump_up_frames = 17; D_001A4BE0_005003D0.jump_push_frames = 1;
            D_001A4BE0_005003D0.jump_allows_items = 1; D_001A4BE0_005003D0.can_chain_flip = 1; D_001A4BE0_005003D0.can_double_jump = 1;
            if (D_001D545C_005003D0 == 0) {
                D_001A4BE0_005003D0.jump_min_height = first_level_jump_apex_us; D_001A4BE0_005003D0.glide_min_frames = 0xaa; D_001A4BE0_005003D0.fall_delay_frames = 0xaa; D_001A4BE0_005003D0.jump_max_height = D_L01_001DBD34;
                D_001A4BE0_005003D0.jump_height = first_level_jump_apex_us; D_001A4BE0_005003D0.air_gravity = D_L01_001DBD38_004FC518 * 0.0002777777845f; D_001A4BE0_005003D0.camera_request = 0;
            }
            D_001A4BE0_005003D0.jump_apex_gravity = D_001A4BE0_005003D0.air_gravity * 1.17f;
        }
        else if (D_001A4BE0_005003D0.state == 0x86) {
            D_001A4BE0_005003D0.jump_height = hero_state86_jump_apex_us; D_001A4BE0_005003D0.jump_push_frames = 1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f;
            D_001A4BE0_005003D0.jump_land_frame = 30.0f; D_001A4BE0_005003D0.jump_land_key = 12.0f; D_001A4BE0_005003D0.jump_max_height = hero_state86_jump_apex_us + 0.5f;
            D_001A4BE0_005003D0.jump_min_height = hero_state86_jump_apex_us; D_001A4BE0_005003D0.jump_up_frames = 17; D_001A4BE0_005003D0.jump_max_frames = 400; D_001A4BE0_005003D0.fall_start_distance = 300.0f;
            D_001A4BE0_005003D0.air_gravity = hero_state86_jump_gravity_us * 0.0002777777845f; D_001A4BE0_005003D0.glide_min_frames = 1200; D_001A4BE0_005003D0.fall_delay_frames = 1200;
            D_001A4BE0_005003D0.jump_air_max = 0.1166666746f;
            if (D_001439F4_005003D0 != 2) {
                initialize_moby_transform_history(D_001A4BE0_005003D0.body_moby, (char *)(D_001A4BE0_005003D0.unk_1B90));
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 17, 6, 0.0f);
            }
        }
        else if (D_001A4BE0_005003D0.state == 0x12) {
            D_001A4BE0_005003D0.jump_height = 0.1f; D_001A4BE0_005003D0.jump_push_frames = 2; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 28.0f;
            D_001A4BE0_005003D0.jump_land_key = 14.0f; D_001A4BE0_005003D0.jump_max_height = 0.2f; D_001A4BE0_005003D0.jump_min_height = 0.1f; D_001A4BE0_005003D0.jump_up_frames = 10; D_001A4BE0_005003D0.can_double_jump = 1;
            if (D_001A4BE0_005003D0.water_depth < 1.25f) {
                D_001A4BE0_005003D0.jump_min_height = 1.95f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_max_height = 1.98f; D_001A4BE0_005003D0.jump_height = D_001A4BE0_005003D0.jump_min_height;
            } else {
                hero_set_up_component((HeroVecQword *)&D_001A4BE0_005003D0.intended_vel, (HeroVecQword *)&D_001A4BE0_005003D0.intended_vel, D_001A4BE0_005003D0.jump_pending);
                D_001A4BE0_005003D0.jump_min_height = 1.95f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_max_height = 1.98f; D_001A4BE0_005003D0.jump_height = D_001A4BE0_005003D0.jump_min_height;
            }
            D_001A4BE0_005003D0.item_select_blocked = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0x38) {
            D_001A4BE0_005003D0.jump_height = 5.5f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f;
            D_001A4BE0_005003D0.jump_land_frame = 26.0f; D_001A4BE0_005003D0.jump_land_key = 13.0f; D_001A4BE0_005003D0.jump_max_height = 5.55f; D_001A4BE0_005003D0.jump_min_height = 5.5f;
            D_001A4BE0_005003D0.jump_up_frames = 2; D_001A4BE0_005003D0.jump_max_frames = 120; D_001A4BE0_005003D0.unk_46F[0] = 1;
            hero_damage_us(1);
            D_00142660_005003D0[0x5a] = 0; D_00142660_005003D0[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 120) || D_001A4BE0_005003D0.health == 0) {
                D_001A4BE0_005003D0.sink_jump_count++;
                if (D_001A4BE0_005003D0.sink_jump_count > 2 || D_001A4BE0_005003D0.health == 0) {
                    if (D_001A4BE0_005003D0.body_moby->pclass->sequences[88]) hero_change_state_us(0x7e, 1);
                    else hero_change_state_us(0x39, 1);
                    return 0;
                }
            } else D_001A4BE0_005003D0.sink_jump_count = 0;
            D_001A4BE0_005003D0.fall_delay_frames = 150; D_001A4BE0_005003D0.air_gravity = 0.004166666884f; D_001A4BE0_005003D0.foot_smoke_timer = 5; D_001A4BE0_005003D0.foot_spark_timer = 4;
        }
        else if (D_001A4BE0_005003D0.state == 0x6b) {
            f32 height;
            D_001A4BE0_005003D0.state_type = 25;
            if (D_001A4BE0_005003D0.pos.z < D_001A4BE0_005003D0.quicksand_height) height = D_001A4BE0_005003D0.quicksand_height - D_001A4BE0_005003D0.pos.z; else height = D_001A4BE0_005003D0.jump_pending;
            D_001A4BE0_005003D0.jump_height = height + 1.7f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 30.0f;
            D_001A4BE0_005003D0.jump_land_key = 12.0f; D_001A4BE0_005003D0.jump_max_height = height + 1.75f; D_001A4BE0_005003D0.jump_min_height = height + 1.7f; D_001A4BE0_005003D0.jump_up_frames = 19; D_001A4BE0_005003D0.unk_46F[0] = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0x28) {
            D_001A4BE0_005003D0.jump_height = 2.4f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_capsule_bottom = 0.8f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f;
            D_001A4BE0_005003D0.jump_land_frame = 28.0f; D_001A4BE0_005003D0.jump_land_key = 14.0f; D_001A4BE0_005003D0.jump_max_height = 2.45f; D_001A4BE0_005003D0.jump_min_height = 2.4f;
            D_001A4BE0_005003D0.jump_up_frames = 17; D_001A4BE0_005003D0.state_type = 15; D_001A4BE0_005003D0.air_gravity = 0.007500000298f; D_001A4BE0_005003D0.grind_search_flag = 0;
        }
        else if (D_001A4BE0_005003D0.state == 0x29) {
            D_001A4BE0_005003D0.jump_height = 2.5f; D_001A4BE0_005003D0.jump_push_frames = 2; D_001A4BE0_005003D0.jump_capsule_bottom = 0.8f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f;
            D_001A4BE0_005003D0.jump_land_frame = 31.0f; D_001A4BE0_005003D0.jump_land_key = 14.0f; D_001A4BE0_005003D0.jump_max_height = 2.55f; D_001A4BE0_005003D0.jump_min_height = 2.5f;
            D_001A4BE0_005003D0.jump_up_frames = 10; D_001A4BE0_005003D0.state_type = 15; D_001A4BE0_005003D0.air_gravity = 0.006666666828f; D_001A4BE0_005003D0.grind_search_flag = 0;
        }
        else if (D_001A4BE0_005003D0.state == 0x9) {
            D_001A4BE0_005003D0.jump_height = 1.42f; D_001A4BE0_005003D0.jump_push_frames = 1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f;
            D_001A4BE0_005003D0.jump_land_frame = 29.0f; D_001A4BE0_005003D0.jump_land_key = 11.0f; D_001A4BE0_005003D0.jump_max_height = 2.7f; D_001A4BE0_005003D0.jump_min_height = 1.42f;
            D_001A4BE0_005003D0.jump_up_frames = 17; D_001A4BE0_005003D0.jump_air_max = 0.1028333381f;
            if (D_001D545C_005003D0 == 0) {
                D_001A4BE0_005003D0.jump_min_height = first_level_jump_apex_us; D_001A4BE0_005003D0.glide_min_frames = 0xaa; D_001A4BE0_005003D0.fall_delay_frames = 0xaa; D_001A4BE0_005003D0.jump_max_height = D_L01_001DBD34;
                D_001A4BE0_005003D0.jump_height = first_level_jump_apex_us; D_001A4BE0_005003D0.air_gravity = D_L01_001DBD38_004FC518 * 0.0002777777845f;
            }
            D_001A4BE0_005003D0.jump_allows_items = 1;
            D_001A4BE0_005003D0.can_chain_flip = 1;
            D_001A4BE0_005003D0.can_double_jump = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0x73) {
            D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 30.0f; D_001A4BE0_005003D0.jump_land_key = 12.0f; D_001A4BE0_005003D0.jump_max_height = 2.75f; D_001A4BE0_005003D0.jump_height = 2.7f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_min_height = 2.7f; D_001A4BE0_005003D0.jump_up_frames = 5; D_001A4BE0_005003D0.jump_allows_items = 1; D_001A4BE0_005003D0.unk_46F[0] = 1; D_001A4BE0_005003D0.can_chain_flip = 0; D_001A4BE0_005003D0.can_double_jump = 0;
            if (D_001D545C_005003D0 == 0x15) {
                D_001A4BE0_005003D0.jump_air_max = 0.05861500278f;
                if (D_001A4BE0_005003D0.speed > 0.05861500278f) D_001A4BE0_005003D0.speed = 0.05861500278f;
            }
        }
        else if (D_001A4BE0_005003D0.state == 0x45) {
            D_001A4BE0_005003D0.jump_height = 1.8f; D_001A4BE0_005003D0.jump_push_frames = 1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 15.0f; D_001A4BE0_005003D0.jump_land_frame = 22.0f;
            D_001A4BE0_005003D0.jump_land_key = 12.0f; D_001A4BE0_005003D0.jump_max_height = 1.85f; D_001A4BE0_005003D0.jump_min_height = 1.8f; D_001A4BE0_005003D0.jump_up_frames = 14;
            D_001A4BE0_005003D0.air_gravity = 0.005277778022f;
            pad_history_clear(0);
            D_001A4BE0_005003D0.jump_air_decel = 0.01388888899f; D_001A4BE0_005003D0.jump_air_max = 0.05500000343f;
        }
        else if (D_001A4BE0_005003D0.state == 0x54) {
            D_001A4BE0_005003D0.jump_height = 2.7f; D_001A4BE0_005003D0.jump_land_frame = 20.0f; D_001A4BE0_005003D0.jump_push_frames = 1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.5f; D_001A4BE0_005003D0.jump_peak_frame = 15.5f;
            D_001A4BE0_005003D0.jump_land_key = 20.0f; D_001A4BE0_005003D0.jump_max_height = 2.75f; D_001A4BE0_005003D0.jump_min_height = 2.7f; D_001A4BE0_005003D0.jump_up_frames = 10;
            D_001A4BE0_005003D0.air_gravity = 0.006944444496f; D_001A4BE0_005003D0.jump_anim_retime_scale = 1.0f; D_001A4BE0_005003D0.jump_air_decel = 0.01388888899f; D_001A4BE0_005003D0.jump_air_max = 0.08333333582f;
        }
        else if (D_001A4BE0_005003D0.state == 0xa) {
            D_001A4BE0_005003D0.jump_height = 1.9f; D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 29.0f;
            D_001A4BE0_005003D0.jump_land_key = 10.0f; D_001A4BE0_005003D0.jump_max_height = 1.95f; D_001A4BE0_005003D0.jump_min_height = 1.9f; D_001A4BE0_005003D0.jump_up_frames = 14;
            D_001A4BE0_005003D0.air_gravity = 0.003055555746f; D_001A4BE0_005003D0.can_chain_flip = 1; D_001A4BE0_005003D0.jump_max_frames = 120; D_001A4BE0_005003D0.fall_delay_frames = 90;
            D_001A4BE0_005003D0.glide_min_frames = 0x46;
        }
        else if (D_001A4BE0_005003D0.state == 0x10) {
            D_001A4BE0_005003D0.jump_push_frames = 5; D_001A4BE0_005003D0.jump_height = 1.5f; D_001A4BE0_005003D0.jump_capsule_bottom = 0.8f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 30.0f;
            D_001A4BE0_005003D0.jump_land_key = 11.0f; D_001A4BE0_005003D0.jump_max_height = 1.55f; D_001A4BE0_005003D0.jump_min_height = 1.5f; D_001A4BE0_005003D0.jump_up_frames = 1;
            rumble_start_id(20, 0);
            D_001A4BE0_005003D0.jump_max_height = 0.9f; D_001A4BE0_005003D0.jump_height = 0.4f; D_001A4BE0_005003D0.jump_min_height = 0.4f;
            if (D_001A4BE0_005003D0.carried_distance < 0.3333333433f && D_001439F4_005003D0 != 2) {
                initialize_moby_transform_history(D_001A4BE0_005003D0.body_moby, (char *)(D_001A4BE0_005003D0.unk_1B90));
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 10, 6, 0.0f);
            }
            D_001A4BE0_005003D0.can_chain_flip = 1; D_001A4BE0_005003D0.speed_target2 = 0.1916666776f; D_001A4BE0_005003D0.air_gravity = 0.00236111111f; D_001A4BE0_005003D0.jump_air_accel = 0.01222222298f;
            D_001A4BE0_005003D0.jump_air_decel = 0.01388888899f;
        }
        else if (D_001A4BE0_005003D0.state == 0x1b) {
            D_001A4BE0_005003D0.jump_height = 2.0f; D_001A4BE0_005003D0.jump_push_frames = 4; D_001A4BE0_005003D0.jump_capsule_bottom = 0.85f; D_001A4BE0_005003D0.jump_peak_frame = 20.0f;
            D_001A4BE0_005003D0.jump_land_frame = 29.0f; D_001A4BE0_005003D0.jump_land_key = 19.0f; D_001A4BE0_005003D0.jump_max_height = 2.05f; D_001A4BE0_005003D0.jump_min_height = 2.0f;
            D_001A4BE0_005003D0.jump_anim_retime_scale = 1.0f; D_001A4BE0_005003D0.air_gravity = 0.006944444496f; D_001A4BE0_005003D0.jump_up_frames = 1; (*(Hero *)&D_001A4BE0_005003D0).i[0x123] = 0;
            D_001A4BE0_005003D0.unk_46F[0] = 1; D_001A4BE0_005003D0.no_hold = 1; D_001A4BE0_005003D0.no_firing = 1; D_001A4BE0_005003D0.can_chain_flip = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0x48) {
            D_001A4BE0_005003D0.jump_height = 1.55f; D_001A4BE0_005003D0.jump_land_frame = 14.0f; D_001A4BE0_005003D0.jump_push_frames = 13; D_001A4BE0_005003D0.jump_capsule_bottom = 0.85f;
            D_001A4BE0_005003D0.jump_peak_frame = 8.0f; D_001A4BE0_005003D0.jump_land_key = 14.0f; D_001A4BE0_005003D0.jump_max_height = 1.59f; D_001A4BE0_005003D0.jump_min_height = 1.55f;
            D_001A4BE0_005003D0.jump_up_frames = 1; (*(Hero *)&D_001A4BE0_005003D0).i[0x123] = 0; D_001A4BE0_005003D0.air_gravity = 0.007777777966f;
        }
        else if (D_001A4BE0_005003D0.state == 0x11) {
            D_001A4BE0_005003D0.jump_push_frames = 9; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 12.0f; D_001A4BE0_005003D0.jump_land_frame = 20.0f;
            D_001A4BE0_005003D0.jump_land_key = 10.0f; D_001A4BE0_005003D0.jump_up_frames = 12;
            if (D_001A4BE0_005003D0.unk_285E) {
                f32 lim = 7.0f, w = D_001A4BE0_005003D0.unk_2860;
                D_001A4BE0_005003D0.boost_jump_speed = 0.08166667074f; D_001A4BE0_005003D0.jump_max_height = 3.35f; D_001A4BE0_005003D0.jump_min_height = 3.3f;
                if (w > lim) {
                    f32 t = (w - lim) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    D_001A4BE0_005003D0.boost_jump_speed = t * 0.08166667074f;
                }
            } else {
                D_001A4BE0_005003D0.boost_jump_speed = 0.02833333611f; D_001A4BE0_005003D0.jump_max_height = 1.85f; D_001A4BE0_005003D0.jump_min_height = 1.8f;
            }
            D_001A4BE0_005003D0.unk_46F[0] = 1; D_001A4BE0_005003D0.jump_height = D_001A4BE0_005003D0.jump_min_height;
            rumble_start_id(0x1b, 0);
            D_001A4BE0_005003D0.fall_delay_frames = 80; D_001A4BE0_005003D0.air_gravity = 0.008055555634f; (*(vu0_q *)&D_001A4BE0_005003D0.wall_jump_normal = *(vu0_q *)&D_001A4BE0_005003D0.wall_normal);
            D_001A4BE0_005003D0.unk_285C = 1; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.jump_allows_items = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0xd) {
            D_001A4BE0_005003D0.jump_push_frames = 9; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 26.0f; D_001A4BE0_005003D0.jump_land_frame = 38.0f;
            D_001A4BE0_005003D0.jump_land_key = 18.0f; D_001A4BE0_005003D0.jump_max_height = 4.07f; D_001A4BE0_005003D0.jump_height = 4.0f;
            D_001A4BE0_005003D0.jump_min_height = 4.0f; D_001A4BE0_005003D0.jump_up_frames = 14;
            rumble_start_id(20, 0);
            D_001A4BE0_005003D0.fall_start_distance = 4.5f; D_001A4BE0_005003D0.jump_max_frames = 120; D_001A4BE0_005003D0.jump_air_max = 0.03166666627f; D_001A4BE0_005003D0.glide_min_frames = 37;
            if (D_001A4BE0_005003D0.carried_distance < 0.3333333433f && D_001439F4_005003D0 != 2) {
                initialize_moby_transform_history(D_001A4BE0_005003D0.body_moby, (char *)(D_001A4BE0_005003D0.unk_1B90));
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)(D_001A4BE0_005003D0.unk_1B90), 20, 5, 0.0f);
            }
            D_001A4BE0_005003D0.can_chain_flip = 1;
        }
        else if (D_001A4BE0_005003D0.state == 0xf) {
            D_001A4BE0_005003D0.jump_height = 1.65f; D_001A4BE0_005003D0.jump_push_frames = 9; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 50.0f;
            D_001A4BE0_005003D0.jump_land_frame = 64.0f; D_001A4BE0_005003D0.jump_land_key = 28.0f; D_001A4BE0_005003D0.jump_max_height = 1.7f; D_001A4BE0_005003D0.jump_min_height = 1.65f;
            D_001A4BE0_005003D0.jump_up_frames = 5; D_001A4BE0_005003D0.fall_start_distance = 4.5f; D_001A4BE0_005003D0.jump_max_frames = 130; D_001A4BE0_005003D0.jump_air_max = 0.05500000343f;
            D_001A4BE0_005003D0.glide_min_frames = 85; D_001A4BE0_005003D0.no_grab_timer = 70; D_001A4BE0_005003D0.velocity_keys_active = 1;
            if (display_is_50hz_us) D_001A4BE0_005003D0.velocity_keys_start_frame = 34; else D_001A4BE0_005003D0.velocity_keys_start_frame = 35;
            D_001A4BE0_005003D0.velocity_keys_end_frame = D_001A4BE0_005003D0.velocity_keys_start_frame + 36;
            D_001A4BE0_005003D0.keyed_move_target_frame = 29.0f;
            D_001A4BE0_005003D0.keyed_apex_anim_frame = 50.0f;
            D_001A4BE0_005003D0.keyed_anim_target_frame = 86;
            D_001A4BE0_005003D0.velocity_keys = D_L01_001DBE98_004FC518;
            D_001A4BE0_005003D0.can_chain_flip = 1;

        }
        else if (D_001A4BE0_005003D0.state == 0xe) {
            f32 h = D_001A4BE0_005003D0.ground_clearance, v = 0.7f;
            if (h < 2.0f) v = (2.5f - h) * 0.5f + v;
            D_001A4BE0_005003D0.jump_height = v; D_001A4BE0_005003D0.jump_push_frames = -1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 32.0f; D_001A4BE0_005003D0.jump_land_frame = 43.0f; D_001A4BE0_005003D0.jump_land_key = 19.0f; D_001A4BE0_005003D0.jump_max_height = v + 0.05f; D_001A4BE0_005003D0.jump_min_height = v; D_001A4BE0_005003D0.jump_up_frames = 14; D_001A4BE0_005003D0.jump_anim_retime_scale = 1.0f; D_001A4BE0_005003D0.jump_air_max = 0.07916667312f; D_001A4BE0_005003D0.glide_min_frames = 30;
        }
        else if (D_001A4BE0_005003D0.state == 0xb) {
            D_001A4BE0_005003D0.jump_height = 3.2f; D_001A4BE0_005003D0.jump_push_frames = 1; D_001A4BE0_005003D0.jump_capsule_bottom = 0.6f; D_001A4BE0_005003D0.jump_peak_frame = 18.0f; D_001A4BE0_005003D0.jump_land_frame = 31.0f; D_001A4BE0_005003D0.jump_land_key = 24.0f; D_001A4BE0_005003D0.jump_max_height = 3.25f; D_001A4BE0_005003D0.jump_min_height = 3.2f; D_001A4BE0_005003D0.jump_up_frames = 14; D_001A4BE0_005003D0.fall_start_distance = 4.5f; D_001A4BE0_005003D0.fall_delay_frames = 50; D_001A4BE0_005003D0.jump_anim_retime_scale = 1.0f; D_001A4BE0_005003D0.unk_46F[0] = 1;
            D_001A4BE0_005003D0.flip_yaw = hero_yaw_back(10);
            (*(vu0_q *)&D_001A4BE0_005003D0.flip_facing_vec = *(vu0_q *)&D_001A4BE0_005003D0.facing_dir);
            D_001A4BE0_005003D0.flip_direction = hero_strafe_side();
            D_001A4BE0_005003D0.flip_drift_yaw = D_001A4BE0_005003D0.move_angle;
            (*(vu0_q *)&D_001A4BE0_005003D0.flip_move_dir = *(vu0_q *)&D_001A4BE0_005003D0.move_dir);
            if (D_001A4BE0_005003D0.speed_own_b > 0.02500000224f) D_001A4BE0_005003D0.flip_target_speed = D_001A4BE0_005003D0.speed_own_b;
            else D_001A4BE0_005003D0.flip_target_speed = 0.0f;
            (*(Hero *)&D_001A4BE0_005003D0).u[0x12b] = 0;
            D_001A4BE0_005003D0.jump_allows_items = 1;
            if ((D_001A4BE0_005003D0.lockon_strafing || (D_001A4BE0_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && D_001A4BE0_005003D0.stick_mag > 0.3f) {
                hero_stick_move(0, D_001A4BE0_005003D0.speed_target);

                D_001A4BE0_005003D0.flip_drift_yaw = D_001A4BE0_005003D0.move_angle;
                (*(vu0_q *)&D_001A4BE0_005003D0.flip_move_dir = *(vu0_q *)&D_001A4BE0_005003D0.lockon_strafe_heading_vec);
                D_001A4BE0_005003D0.flip_drift_speed = 0.08333333582f;
                D_001A4BE0_005003D0.is_strafe_flip = 1;
            } else D_001A4BE0_005003D0.is_strafe_flip = 0;
            D_001A4BE0_005003D0.can_chain_flip = 1;
        }
        if (D_001A4BE0_005003D0.fall_start_distance == 0.0f) D_001A4BE0_005003D0.fall_start_distance = D_001A4BE0_005003D0.jump_height * 1.5f;
        if (!animate) goto finish;
        if (D_001A4BE0_005003D0.state == 0x7 || D_001A4BE0_005003D0.state == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (D_001A4BE0_005003D0.state == 0x73) hero_anim_set(7, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x86) hero_anim_set(7, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (D_001A4BE0_005003D0.state == 0x38) hero_anim_set(0x3e, 0, 4.0f);
        else if (D_001A4BE0_005003D0.state == 0x6b) hero_anim_set(7, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x28) hero_anim_set(0x48, 4, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x29) {
            s32 turn = 0x1e;
            if (angle_between_us(D_001A4BE0_005003D0.rot.z, fast_atan2_us(D_001A4BE0_005003D0.rail_point.x - D_001A4BE0_005003D0.prev_rail_point.x, D_001A4BE0_005003D0.rail_point.y - D_001A4BE0_005003D0.prev_rail_point.y)) > DEG_TO_RAD(90.0f)) turn = 0x1f;
            hero_anim_set(turn, 0, 5.0f);
        }
        else if (D_001A4BE0_005003D0.state == 0x9) {
            index = (s32)(*(Hero *)&D_001A4BE0_005003D0).f[0x306];
            animation_41 = 8;
            if (hero_sequence_passthrough(objectSnapshot[0x42]) == 4) animation_41 = D_L01_001DBE78[index];
            hero_anim_set(animation_41, 0, 5.0f);
        }
        else if (D_001A4BE0_005003D0.state == 0x45) hero_anim_set(0x16, 5, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x54) hero_anim_set(3, 5, 3.0f);
        else if (D_001A4BE0_005003D0.state == 0xa) hero_anim_set(0x12, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0x10) {
            if (D_001A4BE0_005003D0.prev_state_type == 4 || (D_001A4BE0_005003D0.prev_state == 4 && D_001A4BE0_005003D0.state_timer < 7)) {
                hero_anim_set(0x26, 0, 8.0f);
                (u16)D_001A4BE0_005003D0.jump_push_frames += 3;
            } else hero_anim_set(0x26, 0, 5.0f);
        }
        else if (D_001A4BE0_005003D0.state == 0x1b) hero_anim_set(0x22, 2, 3.0f);
        else if (D_001A4BE0_005003D0.state == 0x48) hero_anim_set(9, 0, 4.0f);
        else if (D_001A4BE0_005003D0.state == 0x11) hero_anim_set(0x23, 2, 7.0f);
        else if (D_001A4BE0_005003D0.state == 0xd) hero_anim_set(0x11, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0xe) { hero_anim_set(0x16, 3, 7.0f); D_001A4BE0_005003D0.anim_rate = 0.8000000119f; }
        else if (D_001A4BE0_005003D0.state == 0xf) hero_anim_set(0x15, 0, 5.0f);
        else if (D_001A4BE0_005003D0.state == 0xb) {
            s32 a = D_001A4BE0_005003D0.flip_direction + 0x1c;
            if (D_001D545C_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (D_001A4BE0_005003D0.prev_state_type == 4) { hero_anim_set(a, 1, 4.0f); D_001A4BE0_005003D0.jump_push_frames = 1; }
            else hero_anim_set(a, 0, 5.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (D_001A4BE0_005003D0.scale_step && D_001A4BE0_005003D0.state == 0x15) {
            D_001A4BE0_005003D0.state = D_001A4BE0_005003D0.prev_state; D_001A4BE0_005003D0.substate = oldStep; D_001A4BE0_005003D0.state_timer = D_001A4BE0_005003D0.prev_state_timer;
            return 0;
        }
        D_001A4BE0_005003D0.state_type = 6;
        if (D_001A4BE0_005003D0.look_cam_mode == 2 && (u32)(D_001A4BE0_005003D0.state - 0x13) < 3) {
            {
                u32 timer;
                if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
                timer = (u32)play_time_ticks_us;
                if (usage_records_us[1].maximum < timer) usage_records_us[1].maximum = timer;
            }
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << D_001D545C_005003D0)) | 0x80000000u;
            if (D_001A4BE0_005003D0.item_slots[0].item == 0x7f && ammo_get(-1)) whip_throw_us();
            else wrench_throw_us();
            D_001A4BE0_005003D0.state = D_001A4BE0_005003D0.prev_state; D_001A4BE0_005003D0.state_type = D_001A4BE0_005003D0.prev_state_type;
            return 0;
        }
        if (D_001A4BE0_005003D0.item_slots[0].item == 0x7f && !ammo_get(-1)) {
            D_001A4BE0_005003D0.state = D_001A4BE0_005003D0.prev_state; D_001A4BE0_005003D0.state_type = D_001A4BE0_005003D0.prev_state_type;
            return 0;
        }
        if (action != 0x88) D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.attack_speed_scale = 1.0f; D_001A4BE0_005003D0.heading_locked = 0; D_001A4BE0_005003D0.melee_target = 0; D_001A4BE0_005003D0.wrench_hit_latch = 0;
        switch (D_001A4BE0_005003D0.state) {
        case 0x14:
            {
                u32 timer;
                if (usage_records_us[0].count < 0xFFFF) usage_records_us[0].count++;
                timer = (u32)play_time_ticks_us;
                if (usage_records_us[0].maximum < timer) usage_records_us[0].maximum = timer;
            }
            usage_records_us[0].levels = (usage_records_us[0].levels | (1u << D_001D545C_005003D0)) | 0x80000000u;
            D_001A4BE0_005003D0.camera_request = 0x50; D_001A4BE0_005003D0.attack_record = 4; D_001A4BE0_005003D0.remembered_gun = 0;
            hero_auto_aim(8.0f, DEG_TO_RAD(60.0f), -1.0f); (*(Hero *)&D_001A4BE0_005003D0).u[0x2f8] = 0;
            if (animate) {
                selected_14 = D_001A4BE0_005003D0.prev_state == 0xb && D_001A4BE0_005003D0.prev_state_timer < 42 ? 17 : 11;
                ammo_use(-1, 1);
                whip_shock_wave_pending_us = 1;
                hero_anim_set(0x28, 4, (f32)selected_14);
                animation_14 = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)animation_14)) moby_anim_blend_us((u8 *)animation_14, 10, 4, selected_14 + 2);
            }
            goto finish;
        case 0x15:
            {
                u32 timer;
                if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
                timer = (u32)play_time_ticks_us;
                if (usage_records_us[1].maximum < timer) usage_records_us[1].maximum = timer;
            }
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << D_001D545C_005003D0)) | 0x80000000u;
            D_001A4BE0_005003D0.attack_record = 3; D_001A4BE0_005003D0.remembered_gun = 0;
            hero_auto_aim(14.0f, DEG_TO_RAD(30.0f), -1.0f);
            D_001A4BE0_005003D0.wrench_throw_flip = D_001A4BE0_005003D0.wrench_throw_flip == 0;
            if (D_001A4BE0_005003D0.lockon_strafing || (D_001A4BE0_005003D0.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                D_001A4BE0_005003D0.heading_locked = 1; D_001A4BE0_005003D0.attack_target_yaw = D_001A4BE0_005003D0.rot.z;
            }
            if (animate) {
                selected_15 = D_001A4BE0_005003D0.body_moby->cur_seq == 0x1A ? 3 : 5;
                if (D_001A4BE0_005003D0.prev_state == 0x1) selected_15 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            D_001A4BE0_005003D0.attack_record = 3;
            if (animate) {
                selected_83 = D_001A4BE0_005003D0.body_moby->cur_seq == 0x1A ? 3 : 10;
                if (D_001A4BE0_005003D0.prev_state == 0x1) selected_83 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_83);
            }
            goto finish;
        case 0x13:
        {
        s32 *entry = hero_melee_attack_table_us[(*(Hero *)&D_001A4BE0_005003D0).h[0x5ee]];
        D_001A4BE0_005003D0.remembered_gun = 0; mode = 0;
        if ((D_001A4BE0_005003D0.prev_state == 0x13 && (f32)entry[2] > D_001A4BE0_005003D0.anim_frame) ||
            (D_001A4BE0_005003D0.prev_state2 == 0x13 && D_001A4BE0_005003D0.state_timer + D_001A4BE0_005003D0.prev_state_timer < 27)) mode = (entry[1] + 1) % 3;
        }
        D_001A4BE0_005003D0.attack_record = mode;
        hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        if (animate) {
            current = 0;
            if (mode == 0) { ammo_use(-1, 1); selected_13 = 5; whip_shock_wave_pending_us = 1; }
            else if (mode == 1) { ammo_use(-1, 1); current = 2; whip_shock_wave_pending_us = 1; selected_13 = 7; }
            else { ammo_use(-1, 1); current = 4; whip_shock_wave_pending_us = 1; selected_13 = 7; }
            if (D_001A4BE0_005003D0.heading_locked && mode < 2) {
                if (D_001A4BE0_005003D0.gravity_mode) angle_13 = hero_frame_yaw((&D_001A4BE0_005003D0.attack_dir), 0);
                else angle_13 = angle_between_us(D_001A4BE0_005003D0.attack_target_yaw, D_001A4BE0_005003D0.rot.z);
                selected_13 += (s32)(angle_13 * 1.5f);
            }
            current /= 2;
            hero_anim_set(mode + 0x17, current, (f32)selected_13);
            animation_13 = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)animation_13)) moby_anim_blend_flags((u8 *)animation_13, mode + 3, current, selected_13, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 m4d;
            struct HeroChangeRow *row = hero_melee_attack_table_us[(*(Hero *)&D_001A4BE0_005003D0).h[0x5ee]];
            m4d = 0;
            if ((D_001A4BE0_005003D0.prev_state_type == 0x6 || (D_001A4BE0_005003D0.prev_state_type2 == 0x6 && (u32)(D_001A4BE0_005003D0.body_moby->cur_seq - 15) < 2)) &&
                row->unk_00 == 0 && (f32)row->unk_08 > D_001A4BE0_005003D0.anim_frame) m4d = (row->unk_04 + 1) % 2;
            D_001A4BE0_005003D0.attack_record = m4d + 7;
            hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
            if (animate) hero_anim_set(m4d + 0xF, 2, 4.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 9.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        D_001A4BE0_005003D0.state_type = 6; D_001A4BE0_005003D0.wrench_hit_latch = 0;
        if (D_001A4BE0_005003D0.prev_state == 0x72) D_001A4BE0_005003D0.attack_record = hero_melee_attack_table_us[(*(Hero *)&D_001A4BE0_005003D0).h[0x5ee]][1] == 0 ? 6 : 5;
        else D_001A4BE0_005003D0.attack_record = 5;
        {
            s32 kind = hero_melee_attack_table_us[(*(Hero *)&D_001A4BE0_005003D0).h[0x5ee]][1];
            s32 still;
            u32 object;
            if (!animate) goto finish;
            still = kind == 0;
            hero_anim_set(kind + 0x17, still, 5.0f);
            object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend_us((u8 *)object, kind + 0xC, still, 5);
        }
        goto finish;
    case 0x2a:
        D_001A4BE0_005003D0.state_type = 15; D_001A4BE0_005003D0.wrench_hit_latch = 0;
        if (D_001A4BE0_005003D0.prev_state == 0x2a) D_001A4BE0_005003D0.attack_record = D_001A4BE0_005003D0.attack_record == 0; else D_001A4BE0_005003D0.attack_record = 0;
        if (!animate) goto finish;
        hero_anim_set(D_001A4BE0_005003D0.attack_record + 0x46, 0, 4.0f);
        {
            u32 object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend_us((u8 *)object, D_001A4BE0_005003D0.attack_record + 0xC, 0, 4);
        }
        goto finish;
    case 0x7c:
        D_001A4BE0_005003D0.state_type = 10; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.pushback_yaw = angle_add_us(D_001A4BE0_005003D0.rot.z, DEG_TO_RAD(180.0f));
        vec_scale_us((D_001A4BE0_005003D0.unk_BB0), (&D_001A4BE0_005003D0.facing_dir), -1.0f); D_001A4BE0_005003D0.speed = 0.150000006f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 8.0f); goto finish;
    case 0x16:
        D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.state_type = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        D_001A4BE0_005003D0.unk_20E = 0x2d; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.intended_vel, 0.1166666746f);
        hit_44 = damage_queue_get(D_001A4BE0_005003D0.body_moby, 1, 0);
        if (hit_44) hero_damage_us((s32)(hit_44->scale));
        else hero_damage_us(1);
        D_001A4BE0_005003D0.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        D_001A4BE0_005003D0.body_moby->anim_time = hero_anim_blend_curves_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x304]][D_001A4BE0_005003D0.anim_blend_step++];
        goto finish;
    case 0x91:
        D_001A4BE0_005003D0.state_type = 7; D_001A4BE0_005003D0.camera_request = 0; hero_scale_velocity(0.5f);
        D_001A4BE0_005003D0.no_firing = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(D_001A4BE0_005003D0.body_moby, 8, 0);
        if (hit_45) hero_damage_us((s32)(hit_45->scale));
        else hero_damage_us(1);
        D_001A4BE0_005003D0.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        D_001A4BE0_005003D0.body_moby->anim_time = hero_anim_blend_curves_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x304]][D_001A4BE0_005003D0.anim_blend_step++];
        goto finish;
    case 0x6a:
        D_001A4BE0_005003D0.state_type = 0x19; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.sink_jump_count++;
        hero_play_sound(7, 0);
        D_001A4BE0_005003D0.platform = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x6c] = 0; (*(Hero *)&D_001A4BE0_005003D0).u[0x6d] = 0; D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7d:
        D_001A4BE0_005003D0.state_type = 0x19; D_001A4BE0_005003D0.no_cap_timer = 10000; D_001A4BE0_005003D0.camera_request = 0;
        hero_play_sound(7, 0);
        D_001A4BE0_005003D0.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7e:
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.quicksand_height = D_001A4BE0_005003D0.ground_z; D_001A4BE0_005003D0.no_cap_timer = 10000;
        D_001A4BE0_005003D0.health = 0; D_001A4BE0_005003D0.camera_request = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7f:
        D_001A4BE0_005003D0.state_type = 20; D_001A4BE0_005003D0.no_cap_timer = 10000; D_001A4BE0_005003D0.quicksand_height = D_001A4BE0_005003D0.ground_z;
        D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.health = 0;
        *(vu0_q *)&D_001A4BE0_005003D0.own_moby->position = *(vu0_q *)&D_001A4BE0_005003D0.pos;
        moby_play_sound_us(7, 0, D_001A4BE0_005003D0.own_moby);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 8.0f); goto finish;
    case 0x3f:
        D_001A4BE0_005003D0.state_type = 0; D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.frames_off_any == 0) { hero_change_state_us(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 9.0f); goto finish;
    case 0x4b:
        D_001A4BE0_005003D0.state_type = 5; D_001A4BE0_005003D0.camera_request = 0;
        if (D_001A4BE0_005003D0.speed_own_a > 0.07500000298f) hero_scale_velocity(0.07500000298f / D_001A4BE0_005003D0.speed_own_a);
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.vel);
        if (!animate) goto finish;
        hero_anim_set(14, 0, 12.0f); goto finish;
    case 0x4f:
        D_001A4BE0_005003D0.state_type = 0; D_001A4BE0_005003D0.camera_request = 0; qzero(&D_001A4BE0_005003D0.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 4.0f); goto finish;
    case 0x41:
        D_001A4BE0_005003D0.state_type = 2; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.fall_stickless_decel = 0.001944444492f; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x44:
        D_001A4BE0_005003D0.state_type = 2; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x4e:
        D_001A4BE0_005003D0.state_type = 2; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 12.0f); goto finish;
    case 0x42:
        D_001A4BE0_005003D0.state_type = 7; D_001A4BE0_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.intended_vel, 0.08333333582f);
        hit_52 = damage_queue_get(D_001A4BE0_005003D0.body_moby, 1, 0);
        if (hit_52) hero_damage_us((s32)(hit_52->scale));
        else hero_damage_us(1);
        D_001A4BE0_005003D0.unk_20E = 0x2d;
        if (D_001A4BE0_005003D0.health <= 0) { hero_change_state_us(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        D_001A4BE0_005003D0.invulnerable_frames = 0x32;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        D_001A4BE0_005003D0.body_moby->anim_time = hero_anim_blend_curves_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x304]][D_001A4BE0_005003D0.anim_blend_step++];
        goto finish;
    case 0x40:
        if (D_001A4BE0_005003D0.on_no_jump_ground && D_001A4BE0_005003D0.frames_off_any == 0) { hero_change_state_us(0x4e, 1); return 0; }
        D_001A4BE0_005003D0.state_type = 1; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.speed = vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.prev_state == 0x3) (*(Hero *)&D_001A4BE0_005003D0).u[0x6d] = 0;
        if (D_001A4BE0_005003D0.prev_state_type == 0x0) D_001A4BE0_005003D0.speed = vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.momentum);
        D_001A4BE0_005003D0.run_turning = 0; D_001A4BE0_005003D0.skid = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 8.0f); goto finish;
    case 0x43:
        D_001A4BE0_005003D0.state_type = 20; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.health = 0; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 4.0f); goto finish;
    case 0x46:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13;
        D_001A4BE0_005003D0.ledge_pull_gravity = 0.003333333414f; D_001A4BE0_005003D0.ledge_smoothed_z = D_001A4BE0_005003D0.pos.z;
        if (D_001A4BE0_005003D0.prev_state_type == 0x4) { D_001A4BE0_005003D0.ledge_pull_gravity = D_001A4BE0_005003D0.air_gravity; D_001A4BE0_005003D0.ledge_smoothed_z = D_001A4BE0_005003D0.smoothed_ground_z; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 7.0f); goto finish;
    case 0x47:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 6.0f); goto finish;
    case 0x49:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 6.0f); goto finish;
    case 0x4a:
        D_001A4BE0_005003D0.state_type = 3; D_001A4BE0_005003D0.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 6.0f); goto finish;
    case 0x51:
        D_001A4BE0_005003D0.state_type = 0; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 14.0f); goto finish;
    case 0x59:
        D_001A4BE0_005003D0.state_type = 0; D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 7.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        D_001A4BE0_005003D0.state_type = 2; (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 12.0f); goto finish;
    case 0x58:
        D_001A4BE0_005003D0.state_type = 9; qzero(&D_001A4BE0_005003D0.intended_vel); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 7.0f); goto finish;
    case 0x53:
        D_001A4BE0_005003D0.state_type = 2; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.fall_gravity = 0.006111111492f; D_001A4BE0_005003D0.fall_stickless_decel = 0.001944444492f;
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 7.0f); goto finish;
    case 0x52:
        D_001A4BE0_005003D0.state_type = 1; D_001A4BE0_005003D0.camera_request = 0;
        D_001A4BE0_005003D0.speed = vec_length_xy_us((f32 *)&D_001A4BE0_005003D0.resolved_velocity);
        if (D_001A4BE0_005003D0.speed > 0.08333333582f) D_001A4BE0_005003D0.speed = 0.08333333582f;
        D_001A4BE0_005003D0.run_turning = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 8.0f); goto finish;
    case 0x56:
        D_001A4BE0_005003D0.state_type = 20; (*(vu0_q *)&D_001A4BE0_005003D0.momentum = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); D_001A4BE0_005003D0.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 12.0f); goto finish;
    case 0x55:
        D_001A4BE0_005003D0.state_type = 7; D_001A4BE0_005003D0.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&D_001A4BE0_005003D0.intended_vel = *(vu0_q *)&D_001A4BE0_005003D0.resolved_velocity); vec_clamp_length_us((f32 *)&D_001A4BE0_005003D0.intended_vel, 0.08333333582f);
        hit_29 = damage_queue_get(D_001A4BE0_005003D0.body_moby, 1, 0);
        if (hit_29) hero_damage_us((s32)(hit_29->scale));
        else hero_damage_us(1);
        D_001A4BE0_005003D0.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        D_001A4BE0_005003D0.body_moby->anim_time = hero_anim_blend_curves_us[(*(Hero *)&D_001A4BE0_005003D0).i[0x304]][D_001A4BE0_005003D0.anim_blend_step++];
        goto finish;
    case 0x3e:
        D_001A4BE0_005003D0.state_type = 15; D_001A4BE0_005003D0.camera_request = 0;
        if (!D_001A4BE0_005003D0.rail_off_frames) {
            if (D_001A4BE0_005003D0.pending_hit) { hero_damage_us((s32)(D_001A4BE0_005003D0.pending_hit->scale)); D_001A4BE0_005003D0.pending_hit = 0; }
            else hero_damage_us(1);
        }
        hero_play_sound(20, 0);
        if (D_001A4BE0_005003D0.health < 1) {
            angle_53 = angle_add_us(fast_atan2_us(D_001A4BE0_005003D0.intended_vel.x, D_001A4BE0_005003D0.intended_vel.y), DEG_TO_RAD(180.0f));
            angle_53 = angle_add_us(angle_53, rand_range_signed_us(DEG_TO_RAD(30.0f), DEG_TO_RAD(35.0f)));
            D_001A4BE0_005003D0.resolved_velocity.x = fast_cos_us(angle_53) * (D_001A4BE0_005003D0.grind_rail_speed * 0.7f);
            D_001A4BE0_005003D0.resolved_velocity.y = fast_sin_us(angle_53) * (D_001A4BE0_005003D0.grind_rail_speed * 0.7f); D_001A4BE0_005003D0.resolved_velocity.z = 0.07500000298f;
            if (D_001A4BE0_005003D0.rail_off_frames > 15 && D_001A4BE0_005003D0.health < 2) D_001A4BE0_005003D0.health = 2;
            D_001A4BE0_005003D0.body_moby->hit = 255; hero_change_state_us(0x16, 1); D_001A4BE0_005003D0.unk_1F4 = 0x96; D_001A4BE0_005003D0.no_grab_timer = 0x46;
            return 0;
        }
        D_001A4BE0_005003D0.invulnerable_frames = 77; D_001A4BE0_005003D0.grind_recoil_speed = 0.04166666791f;
        if (D_001A4BE0_005003D0.grind_base_speed > 0.04166666791f) D_001A4BE0_005003D0.grind_base_speed = 0.04166666791f;
        qzero(&D_001A4BE0_005003D0.intended_vel); (*(Hero *)&D_001A4BE0_005003D0).u[0x185] = 0; qzero(&D_001A4BE0_005003D0.vel);
        D_001A4BE0_005003D0.intended_vel.z = 0.1833333373f; D_001A4BE0_005003D0.resolved_velocity.z = 0.1833333373f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.no_firing = 1; D_001A4BE0_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x1d:
        D_001A4BE0_005003D0.camera_request = 0x51; D_001A4BE0_005003D0.state_type = 0;
        if (hero_sequence_passthrough(D_001A4BE0_005003D0.body_moby->prev_seq) == hero_idle_sequence(0)) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 5.0f); goto finish;
    case 0x1e:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x74:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.no_firing = 1; D_001A4BE0_005003D0.camera_request = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x31:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.item_select_blocked = 1;
        D_001A4BE0_005003D0.tilt_disabled = 1; D_001A4BE0_005003D0.no_firing = 1; clear_moby_transform_history((void *)(D_001A4BE0_005003D0.unk_1CE0));
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.camera_request = 0; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.no_firing = 1; qzero(&D_001A4BE0_005003D0.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        D_001A4BE0_005003D0.state_type = 9; D_001A4BE0_005003D0.item_select_blocked = 1; D_001A4BE0_005003D0.no_firing = 1;
        hero_anim_set(0x3f, 2, 8.0f);
        { u8 *a = D_001A4BE0_005003D0.item_slots[0].moby; if (moby_is_wrench(a)) moby_anim_blend_us(a, 11, 2, 13); }
        goto finish;
    case 0x64: case 0x65:
        D_001A4BE0_005003D0.state_type = 24; D_001A4BE0_005003D0.no_firing = 1;
        clear_moby_transform_history((void *)(D_001A4BE0_005003D0.unk_1CE0)); hero_fire_stop();
        if (animate) hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (wasGliding && !D_001A4BE0_005003D0.item_select_blocked) D_001A4BE0_005003D0.restore_item_0 = 1;
    if (wasFlag && !D_001A4BE0_005003D0.was_flag) D_001A4BE0_005003D0.restore_item_0 = 1;
    if (D_001A4BE0_005003D0.prev_state_type == 0x1A && D_001A4BE0_005003D0.state_type != D_001A4BE0_005003D0.prev_state_type && D_001A4BE0_005003D0.saved_item_1) D_001A4BE0_005003D0.restore_item_0 = 1;
    if (D_001A4BE0_005003D0.gravity_boots_on == 0 && D_001A4BE0_005003D0.item_slots[1].item == 0xD && D_001A4BE0_005003D0.saved_item_1) D_001A4BE0_005003D0.restore_item_1 = 1;
    if ((u32)(D_001A4BE0_005003D0.state_type - 13) > 2 && (D_001A4BE0_005003D0.state != 6 || D_001A4BE0_005003D0.prev_state != 0x24) &&
        D_001A4BE0_005003D0.item_slots[1].item == 0xE && D_001A4BE0_005003D0.saved_item_1) D_001A4BE0_005003D0.restore_item_1 = 1;
    if (D_001A4BE0_005003D0.state_type == 20) { hero_fire_stop(); D_001A4BE0_005003D0.no_firing = 1; }
    if ((!hero_hand_blocks_firing() || D_001A4BE0_005003D0.state_type == 18) &&
        (D_001A4BE0_005003D0.water_height < D_L01_001E2A40_005003D0.z || D_001A4BE0_005003D0.state_type == 0)) D_L01_001E2A40_005003D0.unk_450 = 0;
    if (D_001A4BE0_005003D0.state_type != D_001A4BE0_005003D0.prev_state_type) hero_sounds_stop();
    D_001A4BE0_005003D0.state_timer = 0;
    D_001A4BE0_005003D0.substate_frames = 0;
    if (D_001A4BE0_005003D0.state_type != D_001A4BE0_005003D0.prev_state_type) D_001A4BE0_005003D0.state_type_frames = 0;
    D_001A4BE0_005003D0.anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L01_004FC518 */
