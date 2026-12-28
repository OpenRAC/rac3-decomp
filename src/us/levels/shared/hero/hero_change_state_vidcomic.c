#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004CB6E0 */
/*
 * The root's C with this level's data, callee names and jump-table order, corrected case by case
 * against retail. Build needs, as the root: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its
 * config/levels/divs_nops.txt row, include/vu0.h (vec_add_ab, qzero, fabs_asm) and the two .data
 * core externs (docs/GLOBALS.md). Corrected from retail: state 1's animation in a fresh local,
 * 0xA7's f[0x135] = f[0x13c] = 0.028 chain, 0xA2's f[0x128] = f[0x127] chain, 0x9D's switch on
 * h[0x5EE] with its frame count an int (n = 2), and the store orders of 0x9D, 0xA3 and the
 * 0x3E/0x4E clear.
 */
#include "vu0.h"


typedef vu0_q HeroVecQword;

extern s32 moby_play_sound_us(s32, s32, u8 *);
extern void fill_words_us(unsigned int *, unsigned int, int);
extern u8 hero_jump_sequence_by_frame_us[8];
extern u8 D_L30_001DBD28[8];
extern s32 hero_attack_rows_vidcomic_us[][11];
extern s32 D_L30_001D6740_004CB6E0;
extern f32 hero_state86_jump_height_us;
extern f32 hero_state86_jump_gravity_l30_us;
extern f32 hero_anim_blend_curves_vidcomic_us[][25];
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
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
extern f32 hero_frame_yaw(void *, int);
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
extern void hero_change_to_idle_vidcomic(int);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_length_xy_us(void *);
extern f32 vec_distance_us(void *, void *);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_anim_blend_us(void *, int, int, int);
/* These calls use side effects only; their original scalar return contracts remain unqualified. */
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage_us(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash_us(int, int, int);
extern void hero_fire_layers_resume_us(int, int);
extern void hero_stick_move_vidcomic(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int hero_skid_exit_us(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_l30_idle_sequence(int);
extern s32 play_time_ticks_us;
extern u8 *D_L30_001E0790_004CB6E0;
extern s32 D_L30_001E0798_004CB6E0;
extern u32 level_current_us;
extern struct UsageRecords usage_records_us[];
extern s32 hero_walk_start_keyframes_us[2];
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern struct CameraTransform D_L30_001E22C0_004CB6E0;


extern struct Hero hero_us;
extern f32 hero_jump_height_override_us, hero_jump_height_max_override_us, D_L30_001DBBB8, hero_state86_jump_height_us, hero_state86_jump_gravity_l30_us;
__asm__(".extern D_L30_001DBBB0, 4");
__asm__(".extern D_L30_001DBBB4, 4");
__asm__(".extern D_L30_001DBBB8, 4");
__asm__(".extern D_L30_001DBBE8, 4");
__asm__(".extern D_L30_001DBBEC, 4");
__asm__(".extern D_L30_001DBD08, 8");
__asm__(".extern D_L30_001DBD28, 8");
__asm__(".extern D_L30_001D6740_004CB6E0, 4");
extern u8 camera_setting_us __attribute__((section(".data")));
extern s32 display_is_50hz_us __attribute__((section(".data")));
extern u8 D_001D545C_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L30_001DDAA4_004CB6E0;
extern void ammo_use(s32, s32);
extern void whip_throw_us(void);
extern void wrench_throw_us(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern s32 hero_was_in_state_within(s32, s32);
extern u8 player_bolts_us[];
extern s32 vidcomic_armed_sequence(s32);
__asm__(".extern D_L30_001DBD00, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init_us(void *, vu0_v4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);


/*
 * Changes the player's action, initializes its movement parameters and selects animation. The
 * root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
 * order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
 */
s32 hero_change_state_vidcomic_us(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    struct Moby *objectSnapshot;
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
    s32 selected_8, selected_9, selected_18, selected_21, selected_22, selected_52;
    u32 animation_16, animation_21, animation_22, animation_41, animation_43, animation_53;
    f32 frames;
    f32 angle_53;
    f32 value_18, value_21, value_22, value_37;
    u8 wasFlag;
    if (!hero_can_change_state(action, animate)) return 0;
    objectSnapshot = hero_us.body_moby;
    hero_state_history_push();
    oldStep = hero_us.substate;
    wasGliding = hero_us.item_select_blocked;
    wasFlag = hero_us.was_flag;
    hero_us.state = action;
    hero_us.substate = 0;
    if (hero_us.look_cam_ready == 1) hero_us.look_cam_ready = 0;
    hero_us.no_firing = 0;
    if (hero_us.body_kind == 0) {
        hero_us.body_moby->ray_coll = 0;
        hero_us.tilt_disabled = 0;
        hero_us.item_select_blocked = 0;
        hero_us.pickup_instant = 0;
        hero_us.no_hold = 0;
        if (hero_us.ground_frames) hero_us.was_flag = 0;
        clear_moby_transform_history((void *)&hero_us.unk_1B74[28]);
    }
    if (hero_us.rumble_timer == 0) rumble_stop_all(0);
    if (hero_us.body_kind == 3 && (u32)(hero_us.state - 0x51) >= 9 && (u32)(hero_us.state - 0x66) >= 4 &&
        hero_us.state != 0 && hero_us.state != 1) { hero_guise_end(); hero_us.state = action; }
    hero_fire_layers_resume_us(hero_us.prev_state, hero_us.state);
    hero_us.blink_delay_range = 0;
    switch (action) {
    case 0xaf:
        hero_us.body_kind = 0;
        goto finish;
    case 0x0:
        hero_us.state_type = 0;
        hero_us.camera_request = 0;
        if (hero_us.item_slots[0].item == 0x27) hero_fire_stop();
        hero_us.unk_2877 = 0;
        hero_us.idle_timer = rand_int_us(0x32, 0x64);
        hero_glance_reset();
        if (hero_us.body_kind) { hero_change_to_idle_vidcomic(0); return 1; }
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (hero_us.strafe_flag_wade && vec_length_xy_us(&hero_us.momentum) > 0.008333334f) { hero_change_state_vidcomic_us(0x2e, 1); return 0; }
        if (hero_us.on_no_jump_ground && hero_us.frames_off_any == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero_us.state_type = 0;
        qzero(&hero_us.momentum);
        hero_us.camera_request = 0;
        hero_scale_velocity(0.0f);
        hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_l30_idle_sequence(0), 0, 9.0f);
        if (hero_us.prop_moby) moby_anim_blend_us(hero_us.prop_moby, 0, 0, 9);
        goto finish;
    case 0x39:
        hero_us.state_type = 20; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 12.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero_us.state_type = 20; hero_us.camera_request = 0; hero_us.health = 0; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        vec_clamp_length_us((f32 *)&hero_us.momentum, 0.058333337f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0xb1:
        hero_us.state_type = 7; hero_us.camera_request = 0;
        hero_stop_motion();
        hero_wall_slide_sound_stop();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 12.0f); goto finish;
    case 0x81:
        hero_us.state_type = 20; hero_us.camera_request = 0;
        hero_us.float_height = hero_us.water_height - 0.37f; hero_us.health = 0;
        hero_us.surface_bob_rate = hero_us.vel.z * 0.2f;
        if (hero_us.surface_bob_rate < -0.116666675f) hero_us.surface_bob_rate = -0.116666675f;
        hero_us.item_select_blocked = 1; hero_us.surface_bob = hero_us.pos.z - hero_us.float_height; *(u32 *)&hero_us.float_rate = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 11.0f); goto finish;
    case 0x50:
        hero_us.state_type = 20; hero_us.no_cap_timer = 10000; hero_us.camera_request = 0;
        hero_us.float_height = hero_us.water_height - 0.15f; hero_us.health = 0;
        hero_us.surface_bob_rate = hero_us.vel.z * 0.2f;
        if (hero_us.surface_bob_rate < -0.116666675f) hero_us.surface_bob_rate = -0.116666675f;
        *(u32 *)&hero_us.float_rate = 0; hero_us.surface_bob = hero_us.pos.z - hero_us.float_height;
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 11.0f); goto finish;
    case 0x32: {
        s32 n;
        hero_us.state_type = 17; hero_us.camera_request = 11; hero_us.item_select_blocked = 1; *(u32 *)&hero_us.swim_bob_rate = 0;
        if (hero_us.prev_state_type == 0x12) { hero_play_sound(3, 0); hero_us.substate = 1; }
        else hero_us.swim_min_timer = 45;
        hero_us.blink_delay_range = 0x68; hero_us.swim_dive_time = 0;
        n = 12;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, n); goto finish; }
    case 0x34: {
        s32 f;
        hero_us.state_type = 17; hero_us.camera_request = 11; hero_us.item_select_blocked = 1; hero_us.swim_min_timer = 60;
        if (hero_us.prev_state_type == 0x12) { hero_play_sound(3, 0); hero_us.substate = 1; }
        hero_us.blink_delay_range = 0x68; hero_us.swim_dive_time = 0;
        f = hero_us.prev_state == 0x32 ? 15 : 11;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero_us.state_type = 17; hero_us.camera_request = 11; hero_us.item_select_blocked = 1;
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.blink_delay_range = 0x68;
        selected_8 = hero_us.prev_state == 0x34 ? -2 : 35;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)selected_8); goto finish;
    case 0x36:
        hero_us.state_type = 18; hero_us.item_select_blocked = 1; hero_us.camera_request = 0; hero_us.splash_effect_timer = 0;
        if (hero_us.prev_state_type == 0x11) {
            hero_water_splash_us(3, 10, 0);
            if (D_L30_001E0790_004CB6E0) water_grid_disturb(D_L30_001E0790_004CB6E0, D_L30_001E0798_004CB6E0, 0, hero_us.pos.x, hero_us.pos.y, 0.4f, 0.3f);
        } else if (hero_us.vel.z < -0.008333334f) {
            selected_9 = (s32)(fabs_asm(hero_us.vel.z) * 300.0f);
            if (selected_9 > 40) selected_9 = 40;
            hero_water_splash_us(3, selected_9, 1);
            if (D_L30_001E0790_004CB6E0) water_grid_disturb(D_L30_001E0790_004CB6E0, D_L30_001E0798_004CB6E0, 0, hero_us.pos.x, hero_us.pos.y, 0.5f, -0.4f);
            hero_us.splash_effect_timer = 75;
        }
        hero_us.surface_bob_rate = hero_us.vel.z * 0.37f; hero_us.surface_still_timer = 0;
        if (hero_us.surface_bob_rate < -0.116666675f) hero_us.surface_bob_rate = -0.116666675f;
        hero_us.float_height = hero_us.water_height; *(u32 *)&hero_us.float_rate = 0;
        hero_us.surface_bob = (hero_us.pos.z - hero_us.water_height) - -0.12f;
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.momentum.z = 0;
        vec_clamp_length_us((f32 *)&hero_us.momentum, 0.09166667f);
        hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 22.0f); goto finish;
    case 0x77: case 0x78:
        hero_us.state_type = 7; hero_us.camera_request = 0;
        hero_scale_velocity(0.5f); hero_us.item_select_blocked = 1; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.vel);
        hit_10 = damage_queue_get(hero_us.body_moby, 1, 0);
        if (hit_10) hero_damage_us((s32)(hit_10->scale));
        else hero_damage_us(1);
        hero_us.invulnerable_frames = 77;
        if (animate) {
            if (hero_us.state == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            hero_us.body_moby->anim_time = hero_anim_blend_curves_vidcomic_us[hero_us.anim_blend_curve][hero_us.anim_blend_step++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero_us.state_type = 18; hero_us.camera_request = 0; *(u32 *)&hero_us.swim_bob_rate = 0;
        hero_us.item_select_blocked = 1; hero_us.surface_still_timer = 45; hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 17.0f); goto finish;
    case 0x6c:
        hero_us.state_type = 20; hero_us.item_select_blocked = 1; hero_us.camera_request = 0;
        if (hero_us.jump_button_frames > 50 && usage_records_us[12].count < 0xFFFF) usage_records_us[12].count++;
        if (usage_records_us[12].maximum < play_time_ticks_us) usage_records_us[12].maximum = play_time_ticks_us;
        usage_records_us[12].levels = (usage_records_us[12].levels | (1u << level_current_us)) | 0x80000000u;
        if (hero_us.swim_cross_tap_count > 2 && usage_records_us[29].count < 0xFFFF) usage_records_us[29].count++;
        if (usage_records_us[29].maximum < play_time_ticks_us) usage_records_us[29].maximum = play_time_ticks_us;
        usage_records_us[29].levels = (usage_records_us[29].levels | (1u << level_current_us)) | 0x80000000u;
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 1e+01f); goto finish;
    case 0x84:
        hero_us.state_type = 20; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.item_select_blocked = 1; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 1e+01f); goto finish;
    case 0x1:
        hero_us.camera_request = 4;
        hero_us.state_type = 0;
        if (hero_us.body_kind) {
            vec_set_length_us(dir, &hero_us.unk_10[16], hero_us.look_eye_height);
            vec_add_ab(dir, dir, &hero_us.pos);
            fps_cam_init_us(&hero_us.look_cam_matrix[0], (vu0_v4 *)dir, hero_us.rot.z, hero_us.body_moby, 0.0f);
            fps_cam_reset(&hero_us.look_cam_matrix[0], (vu0_v4 *)dir, hero_us.rot.z, 0.0f);
            hero_eye_update_us();
        }
        if (hero_us.firing_held) goto finish;
        {
            u32 animation = hero_l30_idle_sequence(1);
            if (hero_us.body_moby->cur_seq == animation || !animate) goto finish;
            hero_anim_set(animation, 0, 18.0f); goto finish;
        }
    case 0x2f:
        hero_us.state_type = 8; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.vel); hero_us.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f); hero_us.idle_anim_delay = 7;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero_us.state_type = 1;
        hero_us.camera_request = 0;
        if (hero_us.prev_state_type != 0x4 && hero_us.prev_state_type2 != 0x4) hero_us.speed = hero_frame_length_xy((char *)&hero_us.resolved_velocity);
        (*(vu0_q *)&hero_us.run_dir = *(vu0_q *)&hero_us.facing_dir);
        hero_us.release_flag = 0;
        hero_us.run_yaw = hero_us.rot.z;
        if (hero_us.speed > 0.116666675f) hero_us.speed = 0.116666675f;
        hero_us.skid = 0;
        hero_stick_move_vidcomic(0, 1.0f);
        value_18 = angle_between_us(hero_us.rot.z, hero_us.move_angle);
        if (value_18 > DEG_TO_RAD(90.0f) &&
            (hero_us.prev_state_type == 0x4 || hero_us.prev_state == 0x3 || hero_us.prev_state2 == 0x3)) hero_us.speed = 0;
        hero_us.blink_delay_range = 0x68;
        if (hero_us.on_no_jump_ground) {
            if (hero_us.frames_off_any == 0 || hero_us.ground_clearance < 0.3f) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        }
        if (hero_us.strafe_flag_wade || hero_us.state == 0x2e) {
            if (hero_us.speed > 0.12833333f) hero_us.speed = 0.12833333f;
            *(u32 *)&hero_us.intended_vel.z = 0;
            vec_clamp_length_us((f32 *)&hero_us.intended_vel, 0.12833333f);
            hero_us.state = 0x2e; *(u32 *)&hero_us.last_slope = 0;
            if ((hero_us.lockon_strafing || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_us.lockon_strafe_back) hero_anim_set(0x7b, 0, 8.0f);
            else hero_anim_set(0x32, 0, 8.0f);
            goto finish;
        }
        if (hero_us.wading || hero_us.state == 0x75) {
            hero_us.state = 0x75;
            hero_anim_set(!hero_us.body_moby->pclass->sequences[80] ? 3 : 0x50, 0, 8.0f); goto finish;
        }
        hero_us.substate = 0;
        hero_us.run_turning = 0; hero_us.run_start_blending = 0;
        if (!animate) goto finish;
        selected_18 = 8;
        if (hero_low_health()) selected_18 = 12;
        if (hero_us.prev_state2 == 0x22 || hero_us.prev_state == 0x22) selected_18 = 15;
        if (hero_us.prev_state2 == 0x88 || hero_us.prev_state == 0x88) selected_18 = 15;
        if (hero_us.prev_state == 0x13) selected_18 = 13;
        if (hero_us.prev_state2 == 0x6 || hero_us.prev_state2 == 0x2c) selected_18 = 18;
        if (hero_us.prev_state_type2 == 0x4 && hero_us.landed_frames > 5) selected_18 = 13;
        hero_anim_set(hero_us.substate + 3, hero_walk_start_keyframes_us[hero_us.substate], (f32)selected_18); goto finish;
    case 0x80: {
        s32 n;
        hero_us.state_type = 28; hero_us.blink_delay_range = 0x68; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.vel); hero_us.camera_request = 0;
        hero_us.unk_984 = 0;
        if (hero_us.item_slots[1].item != 0x1d) { hero_us.saved_item_1 = hero_us.item_slots[1].item; hero_us.pending_item_1 = 0x1d; }
        n = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, n); goto finish; }
    case 0x66:
        hero_us.state_type = 1; hero_us.camera_request = 0; hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        hero_us.no_firing = 1;
        if (!hero_us.body_kind) hero_fire_stop();
        if (!animate) goto finish;
        if (hero_us.body_kind == 3) { hero_anim_set(5, 0, 8.0f); goto finish; }
        if (hero_us.body_kind == 1) { hero_anim_set(0x19, 0, 8.0f); goto finish; }
        if (hero_us.body_kind != 0) goto finish;
        hero_anim_set(hero_us.substate + 3, hero_walk_start_keyframes_us[hero_us.substate], 8.0f); goto finish;
    case 0x30:
        hero_us.state_type = 16; hero_us.camera_request = 3; hero_us.item_select_blocked = 1;
        fill_words_us((unsigned int *)(&hero_us.move_angle2), 0, 0x20);
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.vel);
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 15.0f); goto finish;
    case 0x3:
        hero_us.state_type = 1; hero_us.camera_request = 0;
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (hero_us.strafe_flag_wade) { hero_change_state_vidcomic_us(0x2e, 1); return 0; }
        if (hero_us.on_no_jump_ground && hero_us.frames_off_any == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        if (hero_skid_exit_us()) return 0;
        if (hero_l30_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_vidcomic_us(0x0, 0)) hero_anim_set(hero_l30_idle_sequence(0), 0, 18.0f);
            return 0;
        }
        if (!animate) goto finish;
        animation_21 = objectSnapshot->prev_seq;
        {
            value_21 = hero_us.anim_frame; selected_21 = 6;
            if (hero_sequence_passthrough(animation_21) == 4 && value_21 > 3.0f && value_21 < 16.0f) selected_21 = 5;
            hero_anim_set(selected_21, 4, 9.0f);
            goto finish;
        }
    case 0x67:
        hero_us.state_type = 1; hero_us.camera_request = 0;
        hero_us.speed = hero_frame_length_xy((char *)&hero_us.resolved_velocity); (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        animation_22 = objectSnapshot->prev_seq; {
            value_22 = hero_us.anim_frame; selected_22 = 6;
            if (hero_sequence_passthrough(animation_22) == 4 && value_22 > 3.0f && value_22 < 16.0f) selected_22 = 5;
            hero_anim_set(selected_22, 4, 9.0f);
            goto finish;
        }
    case 0x4:
        hero_us.state_type = 12; hero_us.camera_request = 0;
        hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        if (hero_us.speed > 0.116666675f) hero_us.speed = 0.116666675f;
        if (hero_us.on_no_jump_ground && hero_us.frames_off_any == 0) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        hero_us.blink_delay_range = 0x68;
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        vec_clamp_length_us((float *)&hero_us.momentum, 0.116666675f);
        if (hero_us.forward_speed > 0.058333337f) hero_play_sound(9, 0);
        if (animate) {
            if (hero_us.body_moby->prev_seq == hero_l30_idle_sequence(0)) hero_anim_set(13, 2, 9.0f);
            else hero_anim_set(13, 2, 14.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero_us.state_type = 33; hero_us.camera_request = 0;
        
        hero_us.move_angle = fast_atan2_us(hero_us.second_target->position.x - hero_us.pos.x,
                                    hero_us.second_target->position.y - hero_us.pos.y);
        hero_us.unk_A9C = 0; { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero_us.state_type = 33; hero_us.no_firing = 1; hero_us.camera_request = 0;
        goto finish;
    case 0x23:
        hero_us.state_type = 13; hero_us.camera_request = 7;
        
        hero_us.move_angle = fast_atan2_us(hero_us.grapple_target->position.x - hero_us.pos.x,
                                    hero_us.grapple_target->position.y - hero_us.pos.y);
        if (hero_us.prev_state == 0x28) (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.intended_vel);
        { if (animate) { hero_anim_set(0x2a, 2, 5.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero_us.state_type = 13;
        hero_us.camera_request = 7;
        *(s32 *)&hero_us.grapple_pull_speed = 0;
        hero_us.grapple_pull_ending = 0;
        hero_us.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 10.0f); goto finish;
    case 0x25:
        hero_us.state_type = 13; hero_us.camera_request = 7; hero_us.no_firing = 1; *(s32 *)&hero_us.grapple_pull_speed = 0; hero_us.grapple_pull_ending = 0;
        hero_us.tether_radius = vec_distance_us(&hero_us.pos, &hero_us.grapple_target->position);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 5.0f); goto finish;
    case 0x2b: {
        struct Moby *p = (struct Moby *)hero_us.swing_target;
        struct HeroChangeStateTargetVars4 *q; f32 t;
        *(u32 *)&hero_us.swing_length_vel = 0; hero_us.state_type = 14; hero_us.camera_request = 7; hero_us.swing_target_moby = p; hero_us.swing_hooked = 0;
        hero_us.swing_anim_dir = 0; hero_us.swing_entry_push = 1; hero_us.no_firing = 1; *(u32 *)&hero_us.swing_push_speed = 0; *(u32 *)&hero_us.swing_yaw_vel = 0;
        q = p->pvar;
        hero_us.swing_rest_length = q->swing_rest_length;
        if (q->unk_10 == hero_us.swing_length_vel) q->unk_14 = q->unk_0C; else q->unk_14 = q->unk_10;
        hero_us.swing_rope_spring_k = 0.025f; hero_us.swing_rope_damping = 0.33f; qzero(&hero_us.rot_spring_velocity); hero_us.swing_rope_max_speed = 0.18333334f;
        hero_us.grapple_lockout_timer = 0x28;
        if (q->swing_rope_spring_k != 0.0f) hero_us.swing_rope_spring_k = q->swing_rope_spring_k;
        if (q->damping != 0.0f) hero_us.swing_rope_damping = q->damping;
        if (q->swing_rope_max_speed != 0.0f) hero_us.swing_rope_max_speed = q->swing_rope_max_speed;
        hero_us.swing_yaw = fast_atan2_us(hero_us.swing_target_moby->position.x - hero_us.pos.x, hero_us.swing_target_moby->position.y - hero_us.pos.y);
        hero_us.swing_length = vec_distance_us(&hero_us.pos, &hero_us.swing_target_moby->position);
        hero_us.swing_gravity = 0.0075000003f;
        if (hero_us.prev_state_type == 4) hero_us.swing_gravity = hero_us.air_gravity;
        else if (hero_us.prev_state_type == 2) hero_us.swing_gravity = hero_us.fall_gravity;
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 11.0f); hero_us.anim_rate = 0.7f;
        goto finish; }
    case 0x2c:
        hero_us.state_type = 2; qzero(&hero_us.rot_spring_velocity); hero_us.camera_request = 7; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 15.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.state_type = 15; hero_us.camera_request = 3; hero_us.blink_delay_range = 0x68; hero_us.delta = 1; hero_us.grind_yaw_offset = -DEG_TO_RAD(90.0f); hero_us.rail_off_frames = 0; hero_us.grind_high_frames = 0; hero_us.grind_anim_variant = 0;
        if (hero_us.prev_state_type != 0xf) { *(s32 *)&hero_us.grind_slope_term = 0; hero_us.grind_pose = -1; hero_us.grind_base_speed = 0.0f; }
        start = hero_us.rail_segment_distance; *(s32 *)&hero_us.unk_650 = 0; hero_us.unk_654 = 0; hero_us.unk_65E = 0; hero_us.unk_624 = 0; hero_us.rail_gap_ahead = 0; hero_us.grind_auto_a = 0; hero_us.grind_auto_b = 0; count = hero_us.rail_segment; value = start;
        spline_advance(hero_us.rail_spline, pos, &count, &value, hero_us.rail_spline_loops, 1.0f);
        vec_sub_ab(dir, pos, &hero_us.pos);
        if (vec_length_us(dir) > 0.001f) {
            vec_set_length_us(dir, dir, 1.0f);
            if (hero_us.prev_state_type != 0xf) hero_us.grind_base_speed = vec3_dot_us((&hero_us.vel), dir);
        }
        if (hero_us.grind_look_moby) {
            f32 toward = fast_atan2_us(((struct HeroChangeStateThranGrindStanceObject *)hero_us.grind_look_moby)->unk_10 - hero_us.pos.x, ((struct HeroChangeStateThranGrindStanceObject *)hero_us.grind_look_moby)->unk_14 - hero_us.pos.y);
            if (angle_between_us(toward, angle_add_us(hero_us.grind_yaw_offset, fast_atan2_us(dir[0], dir[1]))) > DEG_TO_RAD(90.0f)) {
                hero_us.grind_yaw_offset = DEG_TO_RAD(90.0f); hero_us.grind_anim_variant = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero_us.grind_anim_variant + 0x2c, 0, 6.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.state_type = 26; hero_us.camera_request = 3; hero_us.item_select_blocked = 1; hero_us.blink_delay_range = 0x68; hero_us.zipline_end_frames = 0; *(s32 *)&hero_us.zip_hand_dist = 0;
        start = hero_us.zip_position; count = hero_us.zip_segment; value = start;
        spline_advance(hero_us.zip_spline, pos, &count, &value, hero_us.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &hero_us.pos);
        if (vec_length_us(dir) > 0.001f) {
            vec_set_length_us(dir, dir, 1.0f);
            hero_us.zipline_speed = vec3_dot_us((&hero_us.vel), dir);
        }
        hero_us.zipline_speed = hero_us.zipline_speed * 0.5f;
        if (hero_us.zipline_speed < 0.0f) hero_us.zipline_speed = 0.0f;
        hero_anim_set(0x5a, 0, 8.0f); goto finish; }
    case 0x17:
        hero_us.state_type = 3; hero_us.camera_request = 13;
        hero_us.ledge_pull_gravity = 0.0061111115f; hero_us.ledge_smoothed_z = hero_us.pos.z;
        if (hero_us.prev_state_type == 0x4) { hero_us.ledge_pull_gravity = hero_us.air_gravity; hero_us.ledge_smoothed_z = hero_us.smoothed_ground_z; }
        hero_us.no_hold = 1; hero_us.no_firing = 1;
        if (!animate) goto finish;
        if (hero_us.speed_own_b > 0.058333337f) hero_anim_set(0x20, 0, 9.0f);
        else hero_anim_set(0x20, 1, 11.0f);
        goto finish;
    case 0x18:
        hero_us.state_type = 3; hero_us.no_hold = 1; hero_us.camera_request = 13;
        hero_us.no_firing = 1; hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 6.0f); goto finish;
    case 0x19:
        hero_us.state_type = 3; hero_us.camera_request = 13; hero_us.no_hold = 1; hero_us.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 6.0f); goto finish;
    case 0x1a:
        hero_us.state_type = 3; hero_us.camera_request = 13; hero_us.no_hold = 1; hero_us.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 6.0f); goto finish;
    case 0x7b:
        hero_us.state_type = 2; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 12.0f); goto finish;
    case 0x6: case 0x79:
        hero_us.state_type = 2; hero_us.camera_request = 0;
        if (hero_us.state == 0x79) hero_us.state_type = 0x14;
        hero_us.fall_gravity = 0.0061111115f;
        hero_us.fall_stickless_decel = 0.0019444445f;
        if (hero_us.state == 0x79) {
            if (!hero_us.body_kind) hero_us.unk_285A = hero_play_sound(14, 0x20);
            hero_us.fatal_fall_roll_target = rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
            hero_us.fatal_fall_pitch_target = rand_range_signed_us(DEG_TO_RAD(180.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(250.0f) * NTSC_FRAME_TIME);
        }
        hero_us.blink_delay_range = 0x68; hero_us.substate = 0;
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        if (hero_us.body_kind == 1) { hero_anim_set(4, 0, 8.0f); return 1; }
        if (hero_us.body_kind == 3) { hero_anim_set(0x15, 0, 8.0f); return 1; }
        if (hero_us.ground_clearance > 1.75f) { hero_anim_set(11, 0, 12.0f); hero_us.substate = 1; goto finish; }
        hero_anim_set(10, 0, 10.0f); goto finish;
    case 0xb0:
        hero_us.state_type = 0x25; qzero(&hero_us.intended_vel); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 7.0f); goto finish;
    case 0x8: {
        s32 n = -2;
        hero_us.state_type = 5; hero_us.blink_delay_range = 0x68; hero_us.camera_request = 0;
        if (hero_us.speed_own_a > 0.075f) hero_scale_velocity(0.075f / hero_us.speed_own_a);
        *(s32 *)&hero_us.sink_override = 0; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.vel);
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, n); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero_us.state != 0x86 && hero_us.ground_moby &&
            (hero_us.ground_moby->oclass == 0x9B9 || hero_us.ground_moby->oclass == 0xF05)) {
            hero_change_state_vidcomic_us(0x86, 1); return 0;
        }
        if (hero_us.on_no_jump_ground && hero_us.stuck_frames < 15) {
            if (hero_us.frames_off_any == 0 || hero_us.ground_clearance < 1.0f) { hero_change_state_vidcomic_us(0x7b, 1); return 0; }
        }
        if (hero_us.state != 0x73 && hero_us.gravity_boots_on == 1 && action != 0xe &&
            action != 0x38 && !D_L30_001D6740_004CB6E0) { hero_change_state_vidcomic_us(0x73, 1); return 0; }
        if (hero_us.prev_state == 0x11 && !hero_us.unk_285E) hero_us.unk_285F++;
        else hero_us.unk_285F = 0;
        if (hero_us.unk_212) {
            hero_us.state = hero_us.prev_state; hero_us.substate = oldStep; hero_us.state_timer = hero_us.prev_state_timer;
            return 0;
        }
        hero_us.state_type = 4;
        if ((u32)(action - 0x28) < 2) hero_us.camera_request = 3; else hero_us.camera_request = 0x50;
        if (hero_us.state == 0x7 || hero_us.state == 0xf || hero_us.state == 0xd ||
            (hero_us.state == 0xb && hero_us.prev_state_type != 0x4) || hero_us.state == 0x69) {
            oldWeapon = hero_us.ground_sound_class;
            hero_footstep_sound(oldWeapon, 0, 0, 30);
            hero_footstep_sound(oldWeapon, 1, 0, 30);
        }
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity);
        if (hero_us.state != 0x12 && hero_us.in_puddle && hero_us.pos.z < hero_us.water_height + 0.5f)
            hero_water_splash_us(3, 0x10, 0);
        if (hero_us.state == 0x6b) hero_play_sound(8, 0);
        hero_us.smoothed_ground_z = hero_us.pos.z; hero_us.air_gravity = 0.00825f; hero_us.velocity_key = -1; hero_us.jump_air_accel = 0.0055555557f; hero_us.past_jump_apex = 0; hero_us.landed_frames = 0; *(u32 *)&hero_us.jump_pending = 0; *(u32 *)&hero_us.jump_given = 0; hero_us.velocity_keys_active = 0; hero_us.jump_air_decel = 0.0030555557f; hero_us.fall_start_distance = 2.5f; hero_us.strafe_flag_wade2 = hero_us.strafe_flag_wade; hero_us.jump_max_frames = 0x50; hero_us.jump_blocked_ahead = 0; hero_us.jump_allows_items = 0; hero_us.can_chain_flip = 0; hero_us.can_double_jump = 0; hero_us.fall_delay_frames = 0x46; hero_us.glide_min_frames = 0; hero_us.jump_anim_retime_scale = 0.5f; hero_us.jump_air_max = 0.10283334f; hero_us.jump_air_turn_cap = DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME; hero_us.jump_max_fall = 0.8333334f; hero_us.jump_apex_gravity = 0.0f; hero_us.unk_46F[0] = 0; hero_us.unk_285C = 0;
        if (hero_us.state == 0x7 || hero_us.state == 0x69) {
            hero_us.jump_height = 1.42f; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 30.0f;
            hero_us.jump_land_key = 12.0f; hero_us.jump_max_height = 2.7f; hero_us.jump_min_height = 1.42f; hero_us.jump_up_frames = 17; hero_us.jump_push_frames = 1;
            hero_us.jump_allows_items = 1; hero_us.can_chain_flip = 1; hero_us.can_double_jump = 1;
            if (level_current_us == 0) {
                hero_us.jump_min_height = hero_jump_height_override_us; hero_us.glide_min_frames = 0xaa; hero_us.fall_delay_frames = 0xaa; hero_us.jump_max_height = hero_jump_height_max_override_us;
                hero_us.jump_height = hero_jump_height_override_us; hero_us.air_gravity = D_L30_001DBBB8 * 0.00027777778f; hero_us.camera_request = 0;
            }
            hero_us.jump_apex_gravity = hero_us.air_gravity * 1.17f;
        }
        else if (hero_us.state == 0x86) {
            hero_us.jump_height = hero_state86_jump_height_us; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f;
            hero_us.jump_land_frame = 30.0f; hero_us.jump_land_key = 12.0f; hero_us.jump_max_height = hero_state86_jump_height_us + 0.5f;
            hero_us.jump_min_height = hero_state86_jump_height_us; hero_us.jump_up_frames = 17; hero_us.jump_max_frames = 400; hero_us.fall_start_distance = 300.0f;
            hero_us.air_gravity = hero_state86_jump_gravity_l30_us * 0.00027777778f; hero_us.glide_min_frames = 1200; hero_us.fall_delay_frames = 1200;
            hero_us.jump_air_max = 0.116666675f;
            if (camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.body_moby, (char *)&hero_us.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 17, 6, 0.0f);
            }
        }
        else if (hero_us.state == 0x12) {
            hero_us.jump_height = 0.1f; hero_us.jump_push_frames = 2; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 28.0f;
            hero_us.jump_land_key = 14.0f; hero_us.jump_max_height = 0.2f; hero_us.jump_min_height = 0.1f; hero_us.jump_up_frames = 10; hero_us.can_double_jump = 1;
            if (hero_us.water_depth < 1.25f) {
                hero_us.jump_min_height = 1.95f; hero_us.jump_push_frames = 5; hero_us.jump_max_height = 1.98f; hero_us.jump_height = hero_us.jump_min_height;
            } else {
                hero_set_up_component((HeroVecQword *)&hero_us.intended_vel, (HeroVecQword *)&hero_us.intended_vel, hero_us.jump_pending);
                hero_us.jump_min_height = 1.95f; hero_us.jump_push_frames = 5; hero_us.jump_max_height = 1.98f; hero_us.jump_height = hero_us.jump_min_height;
            }
            hero_us.item_select_blocked = 1;
        }
        else if (hero_us.state == 0x38) {
            hero_us.jump_height = 5.5f; hero_us.jump_push_frames = 5; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f;
            hero_us.jump_land_frame = 26.0f; hero_us.jump_land_key = 13.0f; hero_us.jump_max_height = 5.55f; hero_us.jump_min_height = 5.5f;
            hero_us.jump_up_frames = 2; hero_us.jump_max_frames = 120; hero_us.unk_46F[0] = 1;
            hero_damage_us(1);
            player_bolts_us[0x5a] = 0; player_bolts_us[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 120) || hero_us.health == 0) {
                hero_us.sink_jump_count++;
                if (hero_us.sink_jump_count > 2 || hero_us.health == 0) {
                    if (hero_us.body_moby->pclass->sequences[88]) hero_change_state_vidcomic_us(0x7e, 1);
                    else hero_change_state_vidcomic_us(0x39, 1);
                    return 0;
                }
            } else hero_us.sink_jump_count = 0;
            hero_us.fall_delay_frames = 150; hero_us.air_gravity = 0.004166667f; hero_us.foot_smoke_timer = 5; hero_us.foot_spark_timer = 4;
        }
        else if (hero_us.state == 0x6b) {
            f32 height;
            hero_us.state_type = 25;
            if (hero_us.pos.z < hero_us.quicksand_height) height = hero_us.quicksand_height - hero_us.pos.z; else height = hero_us.jump_pending;
            hero_us.jump_height = height + 1.7f; hero_us.jump_push_frames = 5; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 30.0f;
            hero_us.jump_land_key = 12.0f; hero_us.jump_max_height = height + 1.75f; hero_us.jump_min_height = height + 1.7f; hero_us.jump_up_frames = 19; hero_us.unk_46F[0] = 1;
        }
        else if (hero_us.state == 0x28) {
            hero_us.jump_height = 2.4f; hero_us.jump_push_frames = 5; hero_us.jump_capsule_bottom = 0.8f; hero_us.jump_peak_frame = 18.0f;
            hero_us.jump_land_frame = 28.0f; hero_us.jump_land_key = 14.0f; hero_us.jump_max_height = 2.45f; hero_us.jump_min_height = 2.4f;
            hero_us.jump_up_frames = 17; hero_us.state_type = 15; hero_us.air_gravity = 0.0075000003f; hero_us.grind_search_flag = 0;
        }
        else if (hero_us.state == 0x29) {
            hero_us.jump_height = 2.5f; hero_us.jump_push_frames = 2; hero_us.jump_capsule_bottom = 0.8f; hero_us.jump_peak_frame = 18.0f;
            hero_us.jump_land_frame = 31.0f; hero_us.jump_land_key = 14.0f; hero_us.jump_max_height = 2.55f; hero_us.jump_min_height = 2.5f;
            hero_us.jump_up_frames = 10; hero_us.state_type = 15; hero_us.air_gravity = 0.006666667f; hero_us.grind_search_flag = 0;
        }
        else if (hero_us.state == 0x9) {
            hero_us.jump_height = 1.42f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f;
            hero_us.jump_land_frame = 29.0f; hero_us.jump_land_key = 11.0f; hero_us.jump_max_height = 2.7f; hero_us.jump_min_height = 1.42f;
            hero_us.jump_up_frames = 17; hero_us.jump_air_max = 0.10283334f;
            if (level_current_us == 0) {
                hero_us.jump_min_height = hero_jump_height_override_us; hero_us.glide_min_frames = 0xaa; hero_us.fall_delay_frames = 0xaa; hero_us.jump_max_height = hero_jump_height_max_override_us;
                hero_us.jump_height = hero_jump_height_override_us; hero_us.air_gravity = D_L30_001DBBB8 * 0.00027777778f;
            }
            hero_us.jump_allows_items = 1;
            hero_us.can_chain_flip = 1;
            hero_us.can_double_jump = 1;
        }
        else if (hero_us.state == 0x73) {
            hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 30.0f; hero_us.jump_land_key = 12.0f; hero_us.jump_max_height = 2.75f; hero_us.jump_height = 2.7f; hero_us.jump_push_frames = 5; hero_us.jump_min_height = 2.7f; hero_us.jump_up_frames = 5; hero_us.jump_allows_items = 1; hero_us.unk_46F[0] = 1; hero_us.can_chain_flip = 0; hero_us.can_double_jump = 0;
            if (level_current_us == 0x15) {
                hero_us.jump_air_max = 0.058615003f;
                if (hero_us.speed > 0.058615003f) hero_us.speed = 0.058615003f;
            }
        }
        else if (hero_us.state == 0x45) {
            hero_us.jump_height = 1.8f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 15.0f; hero_us.jump_land_frame = 22.0f;
            hero_us.jump_land_key = 12.0f; hero_us.jump_max_height = 1.85f; hero_us.jump_min_height = 1.8f; hero_us.jump_up_frames = 14;
            hero_us.air_gravity = 0.005277778f;
            pad_history_clear(0);
            hero_us.jump_air_decel = 0.013888889f; hero_us.jump_air_max = 0.055000003f;
        }
        else if (hero_us.state == 0x54) {
            hero_us.jump_height = 2.7f; hero_us.jump_land_frame = 20.0f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 0.5f; hero_us.jump_peak_frame = 15.5f;
            hero_us.jump_land_key = 20.0f; hero_us.jump_max_height = 2.75f; hero_us.jump_min_height = 2.7f; hero_us.jump_up_frames = 10;
            hero_us.air_gravity = 0.0069444445f; hero_us.jump_anim_retime_scale = 1.0f; hero_us.jump_air_decel = 0.013888889f; hero_us.jump_air_max = 0.083333336f;
        }
        else if (hero_us.state == 0xa2) {
            hero_us.jump_height = 3.5f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 1.2f; hero_us.jump_peak_frame = 13.0f;
            hero_us.jump_land_frame = 18.0f; hero_us.jump_land_key = 18.0f; hero_us.jump_max_height = 7.5f; hero_us.jump_min_height = 3.5f;
            hero_us.jump_up_frames = 23; hero_us.air_gravity = 0.026944445f; hero_us.jump_max_fall = 0.5f; hero_us.jump_anim_retime_scale = 1.0f;
            hero_play_sound(12, 0);
            hero_us.jump_air_decel = 0.019444445f; hero_us.jump_air_max = 0.15f;
        }
        else if (hero_us.state == 0xac) {
            hero_us.jump_height = 7.5f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 1.2f; hero_us.jump_peak_frame = 14.0f;
            hero_us.jump_land_frame = 20.0f; hero_us.jump_land_key = 20.0f; hero_us.jump_max_height = 7.7f; hero_us.jump_min_height = 7.5f;
            hero_us.jump_up_frames = 3; hero_us.air_gravity = 0.013888889f; hero_us.jump_max_fall = 0.5f; hero_us.jump_anim_retime_scale = 1.0f;
            hero_us.jump_air_decel = 0.019444445f; hero_us.jump_air_max = 0.15f;
        }
        else if (hero_us.state == 0xa7) {
            hero_us.jump_height = 7.7f; hero_us.jump_push_frames = 10; hero_us.jump_capsule_bottom = 1.2f; hero_us.jump_peak_frame = 13.0f;
            hero_us.jump_land_frame = 22.0f; hero_us.jump_land_key = 35.0f; hero_us.jump_max_height = 7.75f; hero_us.jump_min_height = 7.7f;
            hero_us.jump_up_frames = 5; hero_us.jump_max_fall = 0.5f; hero_us.jump_anim_retime_scale = 1.0f; hero_us.jump_air_decel = hero_us.air_gravity = 0.019444445f;
            hero_us.vidcomic_turn_timer = 37; hero_us.vidcomic_turn_facing = hero_us.vidcomic_facing;
            hero_us.wall_normal.z = angle_add_us(hero_us.rot.z, 3.1415927f);
            hero_us.jump_air_max = 0.15f;
        }
        else if (hero_us.state == 0xa) {
            hero_us.jump_height = 1.9f; hero_us.jump_push_frames = 5; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 29.0f;
            hero_us.jump_land_key = 10.0f; hero_us.jump_max_height = 1.95f; hero_us.jump_min_height = 1.9f; hero_us.jump_up_frames = 14;
            hero_us.air_gravity = 0.0030555557f; hero_us.can_chain_flip = 1; hero_us.jump_max_frames = 120; hero_us.fall_delay_frames = 90;
            hero_us.glide_min_frames = 0x46;
        }
        else if (hero_us.state == 0x10) {
            hero_us.jump_push_frames = 5; hero_us.jump_height = 1.5f; hero_us.jump_capsule_bottom = 0.8f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 30.0f;
            hero_us.jump_land_key = 11.0f; hero_us.jump_max_height = 1.55f; hero_us.jump_min_height = 1.5f; hero_us.jump_up_frames = 1;
            rumble_start_id(20, 0);
            hero_us.jump_max_height = 0.9f; hero_us.jump_height = 0.4f; hero_us.jump_min_height = 0.4f;
            if (hero_us.carried_distance < 0.33333334f && camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.body_moby, (char *)&hero_us.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 10, 6, 0.0f);
            }
            hero_us.can_chain_flip = 1; hero_us.speed_target2 = 0.19166668f; hero_us.air_gravity = 0.002361111f; hero_us.jump_air_accel = 0.012222223f;
            hero_us.jump_air_decel = 0.013888889f;
        }
        else if (hero_us.state == 0x1b) {
            hero_us.jump_height = 2.0f; hero_us.jump_push_frames = 4; hero_us.jump_capsule_bottom = 0.85f; hero_us.jump_peak_frame = 20.0f;
            hero_us.jump_land_frame = 29.0f; hero_us.jump_land_key = 19.0f; hero_us.jump_max_height = 2.05f; hero_us.jump_min_height = 2.0f;
            hero_us.jump_anim_retime_scale = 1.0f; hero_us.air_gravity = 0.0069444445f; hero_us.jump_up_frames = 1; *(s32 *)&hero_us.jump_forward_step = 0;
            hero_us.unk_46F[0] = 1; hero_us.no_hold = 1; hero_us.no_firing = 1; hero_us.can_chain_flip = 1;
        }
        else if (hero_us.state == 0x48) {
            hero_us.jump_height = 1.55f; hero_us.jump_land_frame = 14.0f; hero_us.jump_push_frames = 13; hero_us.jump_capsule_bottom = 0.85f;
            hero_us.jump_peak_frame = 8.0f; hero_us.jump_land_key = 14.0f; hero_us.jump_max_height = 1.59f; hero_us.jump_min_height = 1.55f;
            hero_us.jump_up_frames = 1; *(s32 *)&hero_us.jump_forward_step = 0; hero_us.air_gravity = 0.007777778f;
        }
        else if (hero_us.state == 0x11) {
            hero_us.jump_push_frames = 9; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 12.0f; hero_us.jump_land_frame = 20.0f;
            hero_us.jump_land_key = 10.0f; hero_us.jump_up_frames = 12;
            if (hero_us.unk_285E) {
                f32 lim = 7.0f, w = hero_us.unk_2860;
                hero_us.boost_jump_speed = 0.08166667f; hero_us.jump_max_height = 3.35f; hero_us.jump_min_height = 3.3f;
                if (w > lim) {
                    f32 t = (w - lim) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero_us.boost_jump_speed = t * 0.08166667f;
                }
            } else {
                hero_us.boost_jump_speed = 0.028333336f; hero_us.jump_max_height = 1.85f; hero_us.jump_min_height = 1.8f;
            }
            hero_us.unk_46F[0] = 1; hero_us.jump_height = hero_us.jump_min_height;
            rumble_start_id(0x1b, 0);
            hero_us.fall_delay_frames = 0x50; hero_us.air_gravity = 0.008055556f; (*(vu0_q *)&hero_us.wall_jump_normal = *(vu0_q *)&hero_us.wall_normal);
            hero_us.unk_285C = 1; hero_us.item_select_blocked = 1; hero_us.jump_allows_items = 1;
        }
        else if (hero_us.state == 0xd) {
            hero_us.jump_push_frames = 9; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 26.0f; hero_us.jump_land_frame = 38.0f;
            hero_us.jump_land_key = 18.0f; hero_us.jump_max_height = 4.07f; hero_us.jump_height = 4.0f;
            hero_us.jump_min_height = 4.0f; hero_us.jump_up_frames = 14;
            rumble_start_id(20, 0);
            hero_us.fall_start_distance = 4.5f; hero_us.jump_max_frames = 120; hero_us.jump_air_max = 0.031666666f; hero_us.glide_min_frames = 37;
            if (hero_us.carried_distance < 0.33333334f && camera_setting_us != 2) {
                initialize_moby_transform_history(hero_us.body_moby, (char *)&hero_us.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero_us.unk_1B74[28], 20, 5, 0.0f);
            }
            hero_us.can_chain_flip = 1;
        }
        else if (hero_us.state == 0xf) {
            hero_us.jump_height = 1.65f; hero_us.jump_push_frames = 9; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 50.0f;
            hero_us.jump_land_frame = 64.0f; hero_us.jump_land_key = 28.0f; hero_us.jump_max_height = 1.7f; hero_us.jump_min_height = 1.65f;
            hero_us.jump_up_frames = 5; hero_us.fall_start_distance = 4.5f; hero_us.jump_max_frames = 0x82; hero_us.jump_air_max = 0.055000003f;
            hero_us.glide_min_frames = 0x55; hero_us.no_grab_timer = 0x46; hero_us.velocity_keys_active = 1;
            if (display_is_50hz_us) hero_us.velocity_keys_start_frame = 0x22; else hero_us.velocity_keys_start_frame = 0x23;
            hero_us.velocity_keys_end_frame = hero_us.velocity_keys_start_frame + 0x24;
            hero_us.keyed_move_target_frame = 29.0f;
            hero_us.keyed_apex_anim_frame = 50.0f;
            hero_us.keyed_anim_target_frame = 0x56;
            hero_us.velocity_keys = D_L30_001DBD28;
            hero_us.can_chain_flip = 1;

        }
        else if (hero_us.state == 0xe) {
            f32 h = hero_us.ground_clearance, v = 0.7f;
            if (h < 2.0f) v = (2.5f - h) * 0.5f + v;
            hero_us.jump_height = v; hero_us.jump_push_frames = -1; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 32.0f; hero_us.jump_land_frame = 43.0f; hero_us.jump_land_key = 19.0f; hero_us.jump_max_height = v + 0.05f; hero_us.jump_min_height = v; hero_us.jump_up_frames = 14; hero_us.jump_anim_retime_scale = 1.0f; hero_us.jump_air_max = 0.07916667f; hero_us.glide_min_frames = 0x1e;
        }
        else if (hero_us.state == 0xb) {
            hero_us.jump_height = 3.2f; hero_us.jump_push_frames = 1; hero_us.jump_capsule_bottom = 0.6f; hero_us.jump_peak_frame = 18.0f; hero_us.jump_land_frame = 31.0f; hero_us.jump_land_key = 24.0f; hero_us.jump_max_height = 3.25f; hero_us.jump_min_height = 3.2f; hero_us.jump_up_frames = 14; hero_us.fall_start_distance = 4.5f; hero_us.fall_delay_frames = 0x32; hero_us.jump_anim_retime_scale = 1.0f; hero_us.unk_46F[0] = 1;
            hero_us.flip_yaw = hero_yaw_back(10);
            (*(vu0_q *)&hero_us.flip_facing_vec = *(vu0_q *)&hero_us.facing_dir);
            hero_us.flip_direction = hero_strafe_side();
            hero_us.flip_drift_yaw = hero_us.move_angle;
            (*(vu0_q *)&hero_us.flip_move_dir = *(vu0_q *)&hero_us.move_dir);
            if (hero_us.speed_own_b > 0.025000002f) hero_us.flip_target_speed = hero_us.speed_own_b;
            else hero_us.flip_target_speed = 0.0f;
            ((HeroChangeStateHolostarClankHero *)&(*(struct Hero *)&hero_us))->u[0x12b] = 0;
            hero_us.jump_allows_items = 1;
            if ((hero_us.lockon_strafing || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero_us.stick_mag > 0.3f) {
                hero_stick_move_vidcomic(0, hero_us.speed_target);

                hero_us.flip_drift_yaw = hero_us.move_angle;
                (*(vu0_q *)&hero_us.flip_move_dir = *(vu0_q *)&hero_us.lockon_strafe_heading_vec);
                hero_us.flip_drift_speed = 0.083333336f;
                hero_us.is_strafe_flip = 1;
            } else hero_us.is_strafe_flip = 0;
            hero_us.can_chain_flip = 1;
        }
        if (hero_us.fall_start_distance == 0.0f) hero_us.fall_start_distance = hero_us.jump_height * 1.5f;
        if (!animate) goto finish;
        if (hero_us.state == 0x7 || hero_us.state == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero_us.state == 0x73) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.state == 0x86) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.state == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero_us.state == 0x38) hero_anim_set(0x3e, 0, 4.0f);
        else if (hero_us.state == 0x6b) hero_anim_set(7, 0, 5.0f);
        else if (hero_us.state == 0x28) hero_anim_set(0x48, 4, 5.0f);
        else if (hero_us.state == 0x29) {
            s32 turn = 0x1e;
            if (angle_between_us(hero_us.rot.z, fast_atan2_us(hero_us.rail_point.x - hero_us.prev_rail_point.x, hero_us.rail_point.y - hero_us.prev_rail_point.y)) > DEG_TO_RAD(90.0f)) turn = 0x1f;
            hero_anim_set(turn, 0, 5.0f);
        }
        else if (hero_us.state == 0x9) {
            index = (s32)hero_us.anim_frame;
            animation_41 = 8;
            if (hero_sequence_passthrough(objectSnapshot->prev_seq) == 4) animation_41 = hero_jump_sequence_by_frame_us[index];
            hero_anim_set(animation_41, 0, 5.0f);
        }
        else if (hero_us.state == 0x45) hero_anim_set(0x16, 5, 5.0f);
        else if (hero_us.state == 0x54) hero_anim_set(3, 5, 3.0f);
        else if (hero_us.state == 0xa2) {
            if (hero_us.prev_state_type == 1) {
                hero_us.jump_peak_frame = 14.0f; hero_us.jump_land_key = hero_us.jump_land_frame = 20.0f;
                hero_anim_set(vidcomic_armed_sequence(0x3c), 5, 4.0f);
            } else hero_anim_set(vidcomic_armed_sequence(0x2c), 4, 3.0f);
        }
        else if (hero_us.state == 0xac) hero_anim_set(0x41, 0, 5.0f);
        else if (hero_us.state == 0xa7) hero_anim_set(0x32, 6, 4.0f);
        else if (hero_us.state == 0xa) hero_anim_set(0x12, 0, 5.0f);
        else if (hero_us.state == 0x10) {
            if (hero_us.prev_state_type == 4 || (hero_us.prev_state == 4 && hero_us.state_timer < 7)) {
                hero_anim_set(0x26, 0, 8.0f);
                (u16)hero_us.jump_push_frames += 3;
            } else hero_anim_set(0x26, 0, 5.0f);
        }
        else if (hero_us.state == 0x1b) hero_anim_set(0x22, 2, 3.0f);
        else if (hero_us.state == 0x48) hero_anim_set(9, 0, 4.0f);
        else if (hero_us.state == 0x11) hero_anim_set(0x23, 2, 7.0f);
        else if (hero_us.state == 0xd) hero_anim_set(0x11, 0, 5.0f);
        else if (hero_us.state == 0xe) { hero_anim_set(0x16, 3, 7.0f); hero_us.anim_rate = 0.8f; }
        else if (hero_us.state == 0xf) hero_anim_set(0x15, 0, 5.0f);
        else if (hero_us.state == 0xb) {
            s32 a = hero_us.flip_direction + 0x1c;
            if (D_001D545C_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero_us.prev_state_type == 4) { hero_anim_set(a, 1, 4.0f); hero_us.jump_push_frames = 1; }
            else hero_anim_set(a, 0, 5.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero_us.scale_step && hero_us.state == 0x15) {
            hero_us.state = hero_us.prev_state; hero_us.substate = oldStep; hero_us.state_timer = hero_us.prev_state_timer;
            return 0;
        }
        hero_us.state_type = 6;
        if (hero_us.look_cam_mode == 2 && (u32)(hero_us.state - 0x13) < 3) {
            if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
            if (play_time_ticks_us > usage_records_us[1].maximum) usage_records_us[1].maximum = play_time_ticks_us;
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << level_current_us)) | 0x80000000u;
            if (hero_us.item_slots[0].item == 0x7f && ammo_get(-1)) whip_throw_us();
            else wrench_throw_us();
            hero_us.state = hero_us.prev_state; hero_us.state_type = hero_us.prev_state_type;
            return 0;
        }
        if (hero_us.item_slots[0].item == 0x7f && !ammo_get(-1)) {
            hero_us.state = hero_us.prev_state; hero_us.state_type = hero_us.prev_state_type;
            return 0;
        }
        if (action != 0x88) hero_us.camera_request = 0;
        hero_us.attack_speed_scale = 1.0f; hero_us.heading_locked = 0; hero_us.melee_target = 0; hero_us.wrench_hit_latch = 0;
        switch (hero_us.state) {
        case 0x14:
            if (usage_records_us[0].count < 0xFFFF) usage_records_us[0].count++;
            if (play_time_ticks_us > usage_records_us[0].maximum) usage_records_us[0].maximum = play_time_ticks_us;
            usage_records_us[0].levels = (usage_records_us[0].levels | (1u << level_current_us)) | 0x80000000u;
            hero_us.camera_request = 0x50; hero_us.attack_record = 4; hero_us.remembered_gun = 0;
            hero_auto_aim(8.0f, DEG_TO_RAD(60.0f), -1.0f); *(u32 *)&hero_us.unk_BE0 = 0;
            if (animate) {
                selected_14 = hero_us.prev_state == 0xb && hero_us.prev_state_timer < 42 ? 17 : 11;
                ammo_use(-1, 1);
                D_L30_001DDAA4_004CB6E0 = 1;
                hero_anim_set(0x28, 4, (f32)selected_14);
                animation_14 = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)animation_14)) moby_anim_blend_us((u8 *)animation_14, 10, 4, selected_14 + 2);
            }
            goto finish;
        case 0x15:
            if (usage_records_us[1].count < 0xFFFF) usage_records_us[1].count++;
            if (play_time_ticks_us > usage_records_us[1].maximum) usage_records_us[1].maximum = play_time_ticks_us;
            usage_records_us[1].levels = (usage_records_us[1].levels | (1u << level_current_us)) | 0x80000000u;
            hero_us.attack_record = 3; hero_us.remembered_gun = 0;
            hero_auto_aim(14.0f, DEG_TO_RAD(30.0f), -1.0f);
            hero_us.wrench_throw_flip = hero_us.wrench_throw_flip == 0;
            if (hero_us.lockon_strafing || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero_us.heading_locked = 1; hero_us.attack_target_yaw = hero_us.rot.z;
            }
            if (animate) {
                selected_15 = hero_us.body_moby->cur_seq == 0x1A ? 3 : 5;
                if (hero_us.prev_state == 0x1) selected_15 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero_us.attack_record = 3;
            if (animate) {
                selected_83 = hero_us.body_moby->cur_seq == 0x1A ? 3 : 10;
                if (hero_us.prev_state == 0x1) selected_83 = 17;
                hero_anim_set(0x1A, 0, (f32)selected_83);
            }
            goto finish;
        case 0x13:
        {
        s32 *entry = hero_attack_rows_vidcomic_us[hero_us.attack_record];
        hero_us.remembered_gun = 0; mode = 0;
        if ((hero_us.prev_state == 0x13 && (f32)entry[2] > hero_us.anim_frame) ||
            (hero_us.prev_state2 == 0x13 && hero_us.state_timer + hero_us.prev_state_timer < 27)) mode = (entry[1] + 1) % 3;
        }
        hero_us.attack_record = mode;
        hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
        if (animate) {
            current = 0;
            if (mode == 0) { ammo_use(-1, 1); selected_13 = 5; D_L30_001DDAA4_004CB6E0 = 1; }
            else if (mode == 1) { ammo_use(-1, 1); current = 2; D_L30_001DDAA4_004CB6E0 = 1; selected_13 = 7; }
            else { ammo_use(-1, 1); current = 4; D_L30_001DDAA4_004CB6E0 = 1; selected_13 = 7; }
            if (hero_us.heading_locked && mode < 2) {
                if (hero_us.gravity_mode) angle_13 = hero_frame_yaw((&hero_us.attack_dir), 0);
                else angle_13 = angle_between_us(hero_us.attack_target_yaw, hero_us.rot.z);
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
            struct HeroChangeStateAltAttackData *row = hero_attack_rows_vidcomic_us[hero_us.attack_record];
            m4d = 0;
            if ((hero_us.prev_state_type == 0x6 || (hero_us.prev_state_type2 == 0x6 && (u32)(hero_us.body_moby->cur_seq - 15) < 2)) &&
                row->unk_00 == 0 && (f32)row->unk_08 > hero_us.anim_frame) m4d = (row->unk_04 + 1) % 2;
            hero_us.attack_record = m4d + 7;
            hero_auto_aim(5.0f, DEG_TO_RAD(45.0f), DEG_TO_RAD(45.0f));
            if (animate) hero_anim_set(m4d + 0xF, 2, 4.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 9.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero_us.state_type = 6; hero_us.wrench_hit_latch = 0;
        if (hero_us.prev_state == 0x72) hero_us.attack_record = hero_attack_rows_vidcomic_us[hero_us.attack_record][1] == 0 ? 6 : 5;
        else hero_us.attack_record = 5;
        {
            s32 kind = hero_attack_rows_vidcomic_us[hero_us.attack_record][1];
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
        hero_us.state_type = 15; hero_us.wrench_hit_latch = 0;
        if (hero_us.prev_state == 0x2a) hero_us.attack_record = hero_us.attack_record == 0; else hero_us.attack_record = 0;
        if (!animate) goto finish;
        hero_anim_set(hero_us.attack_record + 0x46, 0, 4.0f);
        {
            u32 object = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)object)) moby_anim_blend_us((u8 *)object, hero_us.attack_record + 0xC, 0, 4);
        }
        goto finish;
    case 0x7c:
        hero_us.state_type = 10; hero_us.camera_request = 0;
        hero_us.pushback_yaw = angle_add_us(hero_us.rot.z, DEG_TO_RAD(180.0f));
        vec_scale_us((&hero_us.unk_BB0[0]), (&hero_us.facing_dir), -1.0f); hero_us.speed = 0.15f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 8.0f); goto finish;
    case 0x16:
        hero_us.camera_request = 0; hero_us.state_type = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero_us.unk_20E = 0x2d; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); vec_clamp_length_us((f32 *)&hero_us.intended_vel, 0.116666675f);
        hit_44 = damage_queue_get(hero_us.body_moby, 1, 0);
        if (hit_44) hero_damage_us((s32)(hit_44->scale));
        else hero_damage_us(1);
        hero_us.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        hero_us.body_moby->anim_time = hero_anim_blend_curves_vidcomic_us[hero_us.anim_blend_curve][hero_us.anim_blend_step++];
        goto finish;
    case 0x91:
        hero_us.state_type = 7; hero_us.camera_request = 0; hero_scale_velocity(0.5f);
        hero_us.no_firing = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_us.body_moby, 8, 0);
        if (hit_45) hero_damage_us((s32)(hit_45->scale));
        else hero_damage_us(1);
        hero_us.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        hero_us.body_moby->anim_time = hero_anim_blend_curves_vidcomic_us[hero_us.anim_blend_curve][hero_us.anim_blend_step++];
        goto finish;
    case 0x6a:
        hero_us.state_type = 0x19; hero_us.camera_request = 0; hero_us.sink_jump_count++;
        hero_play_sound(7, 0);
        hero_us.platform = 0; *(u32 *)&hero_us.speed_target = 0; *(u32 *)&hero_us.speed = 0; hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7d:
        hero_us.state_type = 0x19; hero_us.no_cap_timer = 10000; hero_us.camera_request = 0;
        hero_play_sound(7, 0);
        hero_us.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7e:
        hero_us.state_type = 20; hero_us.quicksand_height = hero_us.ground_z; hero_us.no_cap_timer = 10000;
        hero_us.health = 0; hero_us.camera_request = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 8.0f); goto finish;
    case 0x7f:
        hero_us.state_type = 20; hero_us.no_cap_timer = 10000; hero_us.quicksand_height = hero_us.ground_z;
        hero_us.camera_request = 0; hero_us.health = 0;
        *(vu0_q *)&hero_us.own_moby->position = *(vu0_q *)&hero_us.pos;
        moby_play_sound_us(7, 0, hero_us.own_moby);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 8.0f); goto finish;
    case 0x3f:
        hero_us.state_type = 0; hero_us.camera_request = 0;
        if (hero_us.on_no_jump_ground && hero_us.frames_off_any == 0) { hero_change_state_vidcomic_us(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 9.0f); goto finish;
    case 0x4b:
        hero_us.state_type = 5; hero_us.camera_request = 0;
        if (hero_us.speed_own_a > 0.075f) hero_scale_velocity(0.075f / hero_us.speed_own_a);
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.vel);
        if (!animate) goto finish;
        hero_anim_set(14, 0, 12.0f); goto finish;
    case 0x4f:
        hero_us.state_type = 0; hero_us.camera_request = 0; qzero(&hero_us.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 4.0f); goto finish;
    case 0x41:
        hero_us.state_type = 2; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); hero_us.fall_stickless_decel = 0.0019444445f; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x44:
        hero_us.state_type = 2; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 8.0f); goto finish;
    case 0x4e:
        hero_us.state_type = 2; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 12.0f); goto finish;
    case 0x42:
        hero_us.state_type = 7; hero_us.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); vec_clamp_length_us((f32 *)&hero_us.intended_vel, 0.083333336f);
        hit_52 = damage_queue_get(hero_us.body_moby, 1, 0);
        if (hit_52) hero_damage_us((s32)(hit_52->scale));
        else hero_damage_us(1);
        hero_us.unk_20E = 0x2d;
        if (hero_us.health <= 0) { hero_change_state_vidcomic_us(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero_us.invulnerable_frames = 0x32;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        hero_us.body_moby->anim_time = hero_anim_blend_curves_vidcomic_us[hero_us.anim_blend_curve][hero_us.anim_blend_step++];
        goto finish;
    case 0x40:
        if (hero_us.on_no_jump_ground && hero_us.frames_off_any == 0) { hero_change_state_vidcomic_us(0x4e, 1); return 0; }
        hero_us.state_type = 1; hero_us.camera_request = 0;
        hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        if (hero_us.prev_state == 0x3) *(u32 *)&hero_us.speed = 0;
        if (hero_us.prev_state_type == 0x0) hero_us.speed = vec_length_xy_us((&hero_us.momentum));
        hero_us.run_turning = 0; hero_us.skid = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 8.0f); goto finish;
    case 0x43:
        hero_us.state_type = 20; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.health = 0; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 4.0f); goto finish;
    case 0x46:
        hero_us.state_type = 3; hero_us.camera_request = 13;
        hero_us.ledge_pull_gravity = 0.0033333334f; hero_us.ledge_smoothed_z = hero_us.pos.z;
        if (hero_us.prev_state_type == 0x4) { hero_us.ledge_pull_gravity = hero_us.air_gravity; hero_us.ledge_smoothed_z = hero_us.smoothed_ground_z; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 7.0f); goto finish;
    case 0x47:
        hero_us.state_type = 3; hero_us.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 6.0f); goto finish;
    case 0x49:
        hero_us.state_type = 3; hero_us.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 6.0f); goto finish;
    case 0x4a:
        hero_us.state_type = 3; hero_us.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 6.0f); goto finish;
    case 0x9d: {
        s32 a, b, m, n = 2;
        hero_us.state_type = 6; hero_us.camera_request = 0; a = 0x21; b = 0x13; m = 0; hero_us.state_timer = 0;
        if (hero_was_in_state_within(0x9d, 10)) {
            switch (hero_us.attack_record) {
            case 0: a = 0x22; b = 9; m = 1; break;
            case 1: a = 0x23; b = 5; m = 2; break;
            }
        }
        hero_us.attack_record = m;
        pad_history_clear(0);
        if (animate) hero_anim_set(a, b, n);
        goto finish; }
    case 0xab:
        hero_us.state_type = 0x24; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, 9.0f); goto finish;
    case 0xad: {
        s32 count;
        f32 value;
        f32 start;
        hero_us.state_type = 0x1a; hero_us.zipline_end_frames = 0; *(s32 *)&hero_us.zip_hand_dist = 0;
        start = hero_us.zip_position; count = hero_us.zip_segment; value = start;
        spline_advance(hero_us.zip_spline, pos, &count, &value, hero_us.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &hero_us.pos);
        if (vec_length_us(dir) > 0.001f) {
            vec_set_length_us(dir, dir, 1.0f);
            hero_us.zipline_speed = vec3_dot_us((&hero_us.vel), dir);
        }
        hero_us.zipline_speed = hero_us.zipline_speed * 0.7f;
        if (hero_us.zipline_speed < 0.0f) hero_us.zipline_speed = 0.0f;
        hero_anim_set(0x45, 4, 5.0f); hero_us.anim_rate = 0.7f;
        goto finish; }
    case 0xa8:
        hero_us.state_type = 3; hero_us.ledge_pull_gravity = 0.015833333f; hero_us.camera_request = 0;
        if (hero_us.prev_state_type == 4) hero_us.ledge_pull_gravity = hero_us.air_gravity;
        hero_us.vidcomic_turn_timer = 10; hero_us.vidcomic_turn_facing = hero_us.vidcomic_facing;
        if (animate) hero_anim_set(0x34, 8, 4.0f);
        goto finish;
    case 0xa9:
        hero_us.state_type = 3; hero_us.vidcomic_turn_facing = hero_us.vidcomic_facing; hero_us.vidcomic_turn_timer = 10; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x33, 0, 5.0f); goto finish;
    case 0xa3:
        hero_us.state_type = 0; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x10, 0, -4.0f); goto finish;
    case 0x9e:
        hero_us.state_type = 7; hero_us.camera_request = 0;
        hero_scale_velocity(0.0f); rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero_us.body_moby, 1, 0);
        if (hit_45) hero_damage_us((s32)(hit_45->scale));
        else hero_damage_us(1);
        hero_us.invulnerable_frames = 0x64;
        if (!animate) goto finish;
        hero_anim_set(0x27, 2, 5.0f); goto finish;
    case 0x9a:
        hero_us.fidget_cooldown = 0x46; hero_us.camera_request = 0; hero_us.state_type = 0;
        if (!animate) goto finish;
        hero_anim_set(vidcomic_armed_sequence(1), 0, 9.0f); goto finish;
    case 0x9b:
        hero_us.state_type = 1; hero_us.camera_request = 0;
        hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        if (!animate) goto finish;
        hero_us.state_timer = 0;
        animation_16 = vidcomic_armed_sequence(7);
        if (hero_was_in_state_within(0xa2, 7)) hero_anim_set(animation_16, 0, -4.0f);
        else hero_anim_set(animation_16, 0, 5.0f);
        goto finish;
    case 0xa6:
        hero_us.state_type = 0x23; hero_us.camera_request = 0;
        hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        hero_us.unk_1B22 = 0; hero_us.unk_1B20 = 0;
        pad_history_clear(0);
        *(s32 *)&hero_us.intended_vel.z = 0; *(s32 *)&hero_us.vertical_velocity.z = 0;
        if (!animate) goto finish;
        hero_anim_set(0x20, 0, 7.0f); goto finish;
    case 0x9c: case 0xa1:
        hero_us.state_type = 2; hero_us.fall_gravity = 0.015833333f; hero_us.fall_stickless_decel = 0.0019444445f; hero_us.camera_request = 0; hero_us.unk_1B3E = 0;
        if (hero_us.state == 0xa1) hero_play_sound(0x21, 0);
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 1e+01f); goto finish;
    case 0x9f:
        hero_us.state_type = 20; hero_us.camera_request = 0; hero_scale_velocity(0.0f);
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x28, 0, 7.0f); goto finish;
    case 0xa0:
        hero_us.state_type = 20; hero_us.camera_request = 0; hero_scale_velocity(0.0f);
        (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 7.0f); goto finish;
    case 0x51:
        hero_us.state_type = 0; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 14.0f); goto finish;
    case 0x59:
        hero_us.state_type = 0; hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 7.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero_us.state_type = 2; (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 12.0f); goto finish;
    case 0x58:
        hero_us.state_type = 9; qzero(&hero_us.intended_vel); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 7.0f); goto finish;
    case 0x53:
        hero_us.state_type = 2; hero_us.camera_request = 0; hero_us.fall_gravity = 0.0061111115f; hero_us.fall_stickless_decel = 0.0019444445f;
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 7.0f); goto finish;
    case 0x52:
        hero_us.state_type = 1; hero_us.camera_request = 0;
        hero_us.speed = vec_length_xy_us((&hero_us.resolved_velocity));
        if (hero_us.speed > 0.083333336f) hero_us.speed = 0.083333336f;
        hero_us.run_turning = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 8.0f); goto finish;
    case 0x56:
        hero_us.state_type = 20; (*(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.resolved_velocity); hero_us.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 12.0f); goto finish;
    case 0x55:
        hero_us.state_type = 7; hero_us.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero_us.intended_vel = *(vu0_q *)&hero_us.resolved_velocity); vec_clamp_length_us((f32 *)&hero_us.intended_vel, 0.083333336f);
        hit_29 = damage_queue_get(hero_us.body_moby, 1, 0);
        if (hit_29) hero_damage_us((s32)(hit_29->scale));
        else hero_damage_us(1);
        hero_us.invulnerable_frames = 77;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        hero_us.body_moby->anim_time = hero_anim_blend_curves_vidcomic_us[hero_us.anim_blend_curve][hero_us.anim_blend_step++];
        goto finish;
    case 0x3e:
        hero_us.state_type = 15; hero_us.camera_request = 0;
        if (!hero_us.rail_off_frames) {
            if (hero_us.pending_hit) { hero_damage_us((s32)(hero_us.pending_hit->scale)); hero_us.pending_hit = 0; }
            else hero_damage_us(1);
        }
        hero_play_sound(20, 0);
        if (hero_us.health < 1) {
            angle_53 = angle_add_us(fast_atan2_us(hero_us.intended_vel.x, hero_us.intended_vel.y), DEG_TO_RAD(180.0f));
            angle_53 = angle_add_us(angle_53, rand_range_signed_us(DEG_TO_RAD(30.0f), DEG_TO_RAD(35.0f)));
            hero_us.resolved_velocity.x = fast_cos_us(angle_53) * (hero_us.grind_rail_speed * 0.7f);
            hero_us.resolved_velocity.y = fast_sin_us(angle_53) * (hero_us.grind_rail_speed * 0.7f); hero_us.resolved_velocity.z = 0.075f;
            if (hero_us.rail_off_frames > 15 && hero_us.health < 2) hero_us.health = 2;
            hero_us.body_moby->hit = 255; hero_change_state_vidcomic_us(0x16, 1); hero_us.unk_1F4 = 0x96; hero_us.no_grab_timer = 0x46;
            return 0;
        }
        hero_us.invulnerable_frames = 77; hero_us.grind_recoil_speed = 0.041666668f;
        if (hero_us.grind_base_speed > 0.041666668f) hero_us.grind_base_speed = 0.041666668f;
        qzero(&hero_us.intended_vel); *(u32 *)&hero_us.grind_slope_term = 0; qzero(&hero_us.vel);
        hero_us.intended_vel.z = 0.18333334f; hero_us.resolved_velocity.z = 0.18333334f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero_us.state_type = 9; hero_us.no_firing = 1; hero_us.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x1d:
        hero_us.camera_request = 0x51; hero_us.state_type = 0;
        if (hero_sequence_passthrough(hero_us.body_moby->prev_seq) == hero_l30_idle_sequence(0)) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 5.0f); goto finish;
    case 0x1e:
        hero_us.state_type = 9; hero_us.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x74:
        hero_us.state_type = 9; hero_us.no_firing = 1; hero_us.camera_request = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 10.0f); goto finish;
    case 0x31:
        hero_us.state_type = 9; hero_us.camera_request = 0; hero_us.item_select_blocked = 1;
        hero_us.tilt_disabled = 1; hero_us.no_firing = 1; clear_moby_transform_history((void *)&hero_us.unk_1B74[364]);
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero_us.state_type = 9; hero_us.camera_request = 0; hero_us.item_select_blocked = 1; hero_us.no_firing = 1; qzero(&hero_us.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero_us.state_type = 9; hero_us.item_select_blocked = 1; hero_us.no_firing = 1;
        hero_anim_set(0x3f, 2, 8.0f);
        { u8 *a = hero_us.item_slots[0].moby; if (moby_is_wrench(a)) moby_anim_blend_us(a, 11, 2, 13); }
        goto finish;
    case 0x64: case 0x65:
        hero_us.state_type = 24; hero_us.no_firing = 1;
        clear_moby_transform_history((void *)&hero_us.unk_1B74[364]); hero_fire_stop();
        if (animate) hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (wasGliding && !hero_us.item_select_blocked) hero_us.restore_item_0 = 1;
    if (wasFlag && !hero_us.was_flag) hero_us.restore_item_0 = 1;
    if (hero_us.prev_state_type == 0x1A && hero_us.state_type != hero_us.prev_state_type && hero_us.saved_item_1) hero_us.restore_item_0 = 1;
    if (hero_us.gravity_boots_on == 0 && hero_us.item_slots[1].item == 0xD && hero_us.saved_item_1) hero_us.restore_item_1 = 1;
    if ((u32)(hero_us.state_type - 13) > 2 && (hero_us.state != 6 || hero_us.prev_state != 0x24) &&
        hero_us.item_slots[1].item == 0xE && hero_us.saved_item_1) hero_us.restore_item_1 = 1;
    if (hero_us.state_type == 20) { hero_fire_stop(); hero_us.no_firing = 1; }
    if ((!hero_hand_blocks_firing() || hero_us.state_type == 18) &&
        (hero_us.water_height < D_L30_001E22C0_004CB6E0.z || hero_us.state_type == 0)) D_L30_001E22C0_004CB6E0.unk_450 = 0;
    if (hero_us.state_type != hero_us.prev_state_type) hero_sounds_stop();
    hero_us.state_timer = 0;
    hero_us.substate_frames = 0;
    if (hero_us.state_type != hero_us.prev_state_type) hero_us.state_type_frames = 0;
    hero_us.anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L30_004CB6E0 */
