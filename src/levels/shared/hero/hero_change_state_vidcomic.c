#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_change_state_vidcomic.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_hero_records.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_camera.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004CF4B0 */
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

extern s32 moby_play_sound(s32, s32, u8 *);
extern void fill_words(unsigned int *, unsigned int, int);
extern u8 hero_jump_sequence_by_frame[8];
extern u8 D_L30_001DBCE8[8];
extern s32 hero_attack_rows[][11];
extern s32 gravity_cylinder_mode;
extern f32 hero_state86_jump_height;
extern f32 hero_state86_jump_gravity;
extern f32 hero_anim_blend_curves[][25];
extern void spline_advance(s32, f32 *, s32 *, f32 *, s32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range_signed(f32, f32);
extern void *damage_queue_get(void *, u32, s32);
extern void vec_clamp_length(float *, float);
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
extern void hero_eye_update(void);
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
extern void vec_scale(void *, void *, f32);
extern f32 vec_length_xy(void *);
extern f32 vec_distance(void *, void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_anim_blend(void *, int, int, int);
/* These calls use side effects only; their original scalar return contracts remain unqualified. */
extern void water_grid_disturb(void *, s32, u32, f32, f32, f32, f32);
extern void hero_damage(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash(int, int, int);
extern void hero_fire_layers_resume(int, int);
extern void hero_stick_move_vidcomic(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int hero_skid_exit(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_l30_idle_sequence(int);
extern s32 play_time_ticks;
extern u8 *water_tiles;
extern s32 water_tile_count;
extern u32 level_current;
extern struct UsageRecords usage_records[];
extern s32 hero_walk_start_keyframes[2];
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern struct CameraTransform camera_transform_vidcomic;


extern struct Hero hero;
extern f32 hero_jump_height_override, hero_jump_height_max_override, D_L30_001DBB78, hero_state86_jump_height, hero_state86_jump_gravity;
__asm__(".extern D_L30_001DBB70, 4");
__asm__(".extern D_L30_001DBB74, 4");
__asm__(".extern D_L30_001DBB78, 4");
__asm__(".extern D_L30_001DBBA8, 4");
__asm__(".extern D_L30_001DBBAC, 4");
__asm__(".extern D_L30_001DBCC8, 8");
__asm__(".extern D_L30_001DBCE8, 8");
__asm__(".extern D_L30_001D6740, 4");
extern u8 camera_setting __attribute__((section(".data")));
extern s32 display_is_50hz __attribute__((section(".data")));
extern u8 level_current_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L30_001DDA64;
extern void ammo_use(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern f32 D_L30_001DBCCC;
__asm__(".extern D_L30_001DBCCC, 4");
extern s32 hero_was_in_state_within(s32, s32);
extern u8 player_bolts[];
extern s32 vidcomic_armed_sequence(s32);
__asm__(".extern D_L30_001DBCC0, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init(void *, vu0_v4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);


/*
 * Changes the player's action, initializes its movement parameters and selects animation. The
 * root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
 * order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
 */
s32 hero_change_state_vidcomic(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    struct Moby *ratchet_moby;
    struct Moby *damage_hurt, *damage_knock, *hit_44, *hit_45, *damage_launch;
    s32 old_state_step;
    u8 was_gliding;
    u8 footstep_set;
    s32 start_keyframe, combo_step, frame_index;
    f32 aim_angle;
    u32 combo_item_moby;
    u32 throw_item_moby;
    s32 combo_blend_frames;
    s32 throw_blend_frames;
    s32 second_blend_frames;
    s32 state_88_blend_frames;
    s32 blend_frames, splash_drops, run_blend_frames, walk_sequence, goal_sequence, selected_52;
    u32 idle_sequence, previous_sequence, goal_previous_sequence, jump_sequence, animation_43, animation_53;
    f32 frames;
    f32 knock_yaw;
    f32 heading_change, anim_frame, goal_anim_frame, value_37;
    u8 wasFlag;
    /* struct Hero words used throughout: i[0x971] is the state, i[0x973] its type, i[0x974] and
       i[0x975] the previous state and type; `animate` is 0 to change state without starting an
       animation. */
    if (!hero_can_change_state(action, animate)) return 0;
    ratchet_moby = hero.body_moby;
    hero_state_history_push();
    old_state_step = hero.substate;
    was_gliding = hero.item_select_blocked;
    wasFlag = hero.was_flag;
    hero.state = action;
    hero.substate = 0;
    if (hero.look_cam_ready == 1) hero.look_cam_ready = 0;
    hero.no_firing = 0;
    if (hero.body_kind == 0) {
        hero.body_moby->ray_coll = 0;
        hero.tilt_disabled = 0;
        hero.item_select_blocked = 0;
        hero.pickup_instant = 0;
        hero.no_hold = 0;
        if (hero.ground_frames) hero.was_flag = 0;
        clear_moby_transform_history((void *)&hero.unk_1B74[28]);
    }
    if (hero.rumble_timer == 0) rumble_stop_all(0);
    if (hero.body_kind == 3 && (u32)(hero.state - 0x51) >= 9 && (u32)(hero.state - 0x66) >= 4 &&
        hero.state != 0 && hero.state != 1) { hero_guise_end(); hero.state = action; }
    hero_fire_layers_resume(hero.prev_state, hero.state);
    hero.blink_delay_range = 0;
    switch (action) {
    case 0xaf:
        hero.body_kind = 0;
        goto finish;
    case 0x0:
        hero.state_type = 0;
        hero.camera_request = 0;
        if (hero.item_slots[0].item == 0x27) hero_fire_stop();
        hero.unk_2877 = 0;
        hero.idle_timer = rand_int(0x2a, 0x53);
        hero_glance_reset();
        if (hero.body_kind) { hero_change_to_idle_vidcomic(0); return 1; }
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (hero.strafe_flag_wade && vec_length_xy(&hero.momentum) > 0.010000001f) { hero_change_state_vidcomic(0x2e, 1); return 0; }
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero.state_type = 0;
        qzero(&hero.momentum);
        hero.camera_request = 0;
        hero_scale_velocity(0.0f);
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_l30_idle_sequence(0) == 0x4a) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_l30_idle_sequence(0), 0, 7.0f);
        if (hero.prop_moby) moby_anim_blend(hero.prop_moby, 0, 0, 7);
        goto finish;
    case 0x39:
        hero.state_type = 20; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x40, 0, 10.0f); goto finish;
    case 0x82:
        hero_guise_end();
        hero.state_type = 20; hero.camera_request = 0; hero.health = 0; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        vec_clamp_length((f32 *)&hero.momentum, 0.07000001f);
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0xb1:
        hero.state_type = 7; hero.camera_request = 0;
        hero_stop_motion();
        hero_wall_slide_sound_stop();
        if (!animate) goto finish;
        hero_anim_set(0x63, 0, 10.0f); goto finish;
    case 0x81:
        hero.state_type = 20; hero.camera_request = 0;
        hero.float_height = hero.water_height - 0.37f; hero.health = 0;
        hero.surface_bob_rate = hero.vel.z * 0.2f;
        if (hero.surface_bob_rate < -0.14000002f) hero.surface_bob_rate = -0.14000002f;
        hero.item_select_blocked = 1; hero.surface_bob = hero.pos.z - hero.float_height; *(u32 *)&hero.float_rate = 0;
        if (!animate) goto finish;
        hero_anim_set(0x5b, 0, 9.0f); goto finish;
    case 0x50:
        hero.state_type = 20; hero.no_cap_timer = 10000; hero.camera_request = 0;
        hero.float_height = hero.water_height - 0.15f; hero.health = 0;
        hero.surface_bob_rate = hero.vel.z * 0.2f;
        if (hero.surface_bob_rate < -0.14000002f) hero.surface_bob_rate = -0.14000002f;
        *(u32 *)&hero.float_rate = 0; hero.surface_bob = hero.pos.z - hero.float_height;
        if (!animate) goto finish;
        hero_anim_set(0x23, 0, 9.0f); goto finish;
    case 0x32: {
        s32 ticks;
        hero.state_type = 17; hero.camera_request = 11; hero.item_select_blocked = 1; *(u32 *)&hero.swim_bob_rate = 0;
        if (hero.prev_state_type == 0x12) { hero_play_sound(3, 0); hero.substate = 1; }
        else hero.swim_min_timer = 37;
        hero.blink_delay_range = 0x68; hero.swim_dive_time = 0;
        ticks = 10;
        if (!animate) goto finish;
        hero_anim_set(0x36, 0, ticks); goto finish; }
    case 0x34: {
        s32 f;
        hero.state_type = 17; hero.camera_request = 11; hero.item_select_blocked = 1; hero.swim_min_timer = 50;
        if (hero.prev_state_type == 0x12) { hero_play_sound(3, 0); hero.substate = 1; }
        hero.blink_delay_range = 0x68; hero.swim_dive_time = 0;
        f = hero.prev_state == 0x32 ? 12 : 9;
        if (animate) hero_anim_set(0x38, 0, f);
        goto finish;
    }
    case 0x33:
        hero.state_type = 17; hero.camera_request = 11; hero.item_select_blocked = 1;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.blink_delay_range = 0x68;
        blend_frames = hero.prev_state == 0x34 ? -2 : 29;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, (f32)blend_frames); goto finish;
    case 0x36:
        hero.state_type = 18; hero.item_select_blocked = 1; hero.camera_request = 0; hero.splash_effect_timer = 0;
        if (hero.prev_state_type == 0x11) {
            hero_water_splash(3, 10, 0);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.4f, 0.3f);
        } else if (hero.vel.z < -0.010000001f) {
            splash_drops = (s32)(fabs_asm(hero.vel.z) * 300.0f);
            if (splash_drops > 40) splash_drops = 40;
            hero_water_splash(3, splash_drops, 1);
            if (water_tiles) water_grid_disturb(water_tiles, water_tile_count, 0, hero.pos.x, hero.pos.y, 0.5f, -0.4f);
            hero.splash_effect_timer = 62;
        }
        hero.surface_bob_rate = hero.vel.z * 0.37f; hero.surface_still_timer = 0;
        if (hero.surface_bob_rate < -0.14000002f) hero.surface_bob_rate = -0.14000002f;
        hero.float_height = hero.water_height; *(u32 *)&hero.float_rate = 0;
        hero.surface_bob = (hero.pos.z - hero.water_height) - -0.12f;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.momentum.z = 0;
        vec_clamp_length((f32 *)&hero.momentum, 0.11000001f);
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x35, 0, 18.0f); goto finish;
    case 0x77: case 0x78:
        hero.state_type = 7; hero.camera_request = 0;
        hero_scale_velocity(0.5f); hero.item_select_blocked = 1; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel);
        damage_hurt = damage_queue_get(hero.body_moby, 1, 0);
        if (damage_hurt) hero_damage((s32)(damage_hurt->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (animate) {
            if (hero.state == 0x77) hero_anim_set(0x57, 3, -3.0f);
            else hero_anim_set(0x56, 3, -3.0f);
            hero.body_moby->anim_time = hero_anim_blend_curves[hero.anim_blend_curve][hero.anim_blend_step++];
            goto finish;
        }
        goto finish;
    case 0x35:
        hero.state_type = 18; hero.camera_request = 0; *(u32 *)&hero.swim_bob_rate = 0;
        hero.item_select_blocked = 1; hero.surface_still_timer = 37; hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x52, 0, 14.0f); goto finish;
    case 0x6c:
        hero.state_type = 20; hero.item_select_blocked = 1; hero.camera_request = 0;
        if (hero.jump_button_frames > 42 && usage_records[12].count < 0xFFFF) usage_records[12].count++;
        if (usage_records[12].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[12].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[12].levels = (usage_records[12].levels | (1u << level_current)) | 0x80000000u;
        if (hero.swim_cross_tap_count > 2 && usage_records[29].count < 0xFFFF) usage_records[29].count++;
        if (usage_records[29].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[29].maximum = (play_time_ticks * 5 + 2) / 6;
        usage_records[29].levels = (usage_records[29].levels | (1u << level_current)) | 0x80000000u;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x4f, 0, 8.0f); goto finish;
    case 0x84:
        hero.state_type = 20; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.item_select_blocked = 1; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x64, 0, 8.0f); goto finish;
    case 0x1:
        hero.camera_request = 4;
        hero.state_type = 0;
        if (hero.body_kind) {
            vec_set_length(dir, &hero.unk_10[16], hero.look_eye_height);
            vec_add_ab(dir, dir, &hero.pos);
            fps_cam_init(&hero.look_cam_matrix[0], (vu0_v4 *)dir, hero.rot.z, hero.body_moby, 0.0f);
            fps_cam_reset(&hero.look_cam_matrix[0], (vu0_v4 *)dir, hero.rot.z, 0.0f);
            hero_eye_update();
        }
        if (hero.firing_held) goto finish;
        {
            u32 stand_sequence = hero_l30_idle_sequence(1);
            if (hero.body_moby->cur_seq == stand_sequence || !animate) goto finish;
            hero_anim_set(stand_sequence, 0, 15.0f); goto finish;
        }
    case 0x2f:
        hero.state_type = 8; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.vel); hero.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f); hero.idle_anim_delay = 6;
        goto finish;
    case 0x2: case 0x2e: case 0x75:
        hero.state_type = 1;
        hero.camera_request = 0;
        if (hero.prev_state_type != 0x4 && hero.prev_state_type2 != 0x4) hero.speed = hero_frame_length_xy((char *)&hero.resolved_velocity);
        (*(vu0_q *)&hero.run_dir = *(vu0_q *)&hero.facing_dir);
        hero.release_flag = 0;
        hero.run_yaw = hero.rot.z;
        if (hero.speed > 0.14000002f) hero.speed = 0.14000002f;
        hero.skid = 0;
        hero_stick_move_vidcomic(0, 1.0f);
        heading_change = angle_between(hero.rot.z, hero.move_angle);
        if (heading_change > 1.5707964f &&
            (hero.prev_state_type == 0x4 || hero.prev_state == 0x3 || hero.prev_state2 == 0x3)) hero.speed = 0;
        hero.blink_delay_range = 0x68;
        if (hero.on_no_jump_ground) {
            if (hero.frames_off_any == 0 || hero.ground_clearance < 0.3f) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        }
        if (hero.strafe_flag_wade || hero.state == 0x2e) {
            if (hero.speed > 0.15400001f) hero.speed = 0.15400001f;
            *(u32 *)&hero.intended_vel.z = 0;
            vec_clamp_length((f32 *)&hero.intended_vel, 0.15400001f);
            hero.state = 0x2e; *(u32 *)&hero.last_slope = 0;
            if ((hero.lockon_strafing || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero.lockon_strafe_back) hero_anim_set(0x7b, 0, 7.0f);
            else hero_anim_set(0x32, 0, 7.0f);
            goto finish;
        }
        if (hero.wading || hero.state == 0x75) {
            hero.state = 0x75;
            hero_anim_set(!hero.body_moby->pclass->sequences[80] ? 3 : 0x50, 0, 7.0f); goto finish;
        }
        hero.substate = 0;
        hero.run_turning = 0; hero.run_start_blending = 0;
        if (!animate) goto finish;
        run_blend_frames = 7;
        if (hero_low_health()) run_blend_frames = 10;
        if (hero.prev_state2 == 0x22 || hero.prev_state == 0x22) run_blend_frames = 12;
        if (hero.prev_state2 == 0x88 || hero.prev_state == 0x88) run_blend_frames = 12;
        if (hero.prev_state == 0x13) run_blend_frames = 11;
        if (hero.prev_state2 == 0x6 || hero.prev_state2 == 0x2c) run_blend_frames = 15;
        if (hero.prev_state_type2 == 0x4 && hero.landed_frames > 4) run_blend_frames = 11;
        hero_anim_set(hero.substate + 3, hero_walk_start_keyframes[hero.substate], (f32)run_blend_frames); goto finish;
    case 0x80: {
        s32 ticks;
        hero.state_type = 28; hero.blink_delay_range = 0x68; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel); hero.camera_request = 0;
        hero.unk_984 = 0;
        if (hero.item_slots[1].item != 0x1d) { hero.saved_item_1 = hero.item_slots[1].item; hero.pending_item_1 = 0x1d; }
        ticks = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, ticks); goto finish; }
    case 0x66:
        hero.state_type = 1; hero.camera_request = 0; hero.speed = vec_length_xy((&hero.resolved_velocity));
        hero.no_firing = 1;
        if (!hero.body_kind) hero_fire_stop();
        if (!animate) goto finish;
        if (hero.body_kind == 3) { hero_anim_set(5, 0, 7.0f); goto finish; }
        if (hero.body_kind == 1) { hero_anim_set(0x19, 0, 7.0f); goto finish; }
        if (hero.body_kind != 0) goto finish;
        hero_anim_set(hero.substate + 3, hero_walk_start_keyframes[hero.substate], 7.0f); goto finish;
    case 0x30:
        hero.state_type = 16; hero.camera_request = 3; hero.item_select_blocked = 1;
        fill_words((unsigned int *)(&hero.move_angle2), 0, 0x20);
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.vel);
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 12.0f); goto finish;
    case 0x3:
        hero.state_type = 1; hero.camera_request = 0;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (hero.strafe_flag_wade) { hero_change_state_vidcomic(0x2e, 1); return 0; }
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        if (hero_skid_exit()) return 0;
        if (hero_l30_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_vidcomic(0x0, 0)) hero_anim_set(hero_l30_idle_sequence(0), 0, 15.0f);
            return 0;
        }
        if (!animate) goto finish;
        previous_sequence = ratchet_moby->prev_seq;
        {
            anim_frame = hero.anim_frame; walk_sequence = 6;
            if (hero_sequence_passthrough(previous_sequence) == 4 && anim_frame > 3.0f && anim_frame < 16.0f) walk_sequence = 5;
            hero_anim_set(walk_sequence, 4, 7.0f);
            goto finish;
        }
    case 0x67:
        hero.state_type = 1; hero.camera_request = 0;
        hero.speed = hero_frame_length_xy((char *)&hero.resolved_velocity); (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        goal_previous_sequence = ratchet_moby->prev_seq; {
            goal_anim_frame = hero.anim_frame; goal_sequence = 6;
            if (hero_sequence_passthrough(goal_previous_sequence) == 4 && goal_anim_frame > 3.0f && goal_anim_frame < 16.0f) goal_sequence = 5;
            hero_anim_set(goal_sequence, 4, 7.0f);
            goto finish;
        }
    case 0x4:
        hero.state_type = 12; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        if (hero.speed > 0.14000002f) hero.speed = 0.14000002f;
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        hero.blink_delay_range = 0x68;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        vec_clamp_length((float *)&hero.momentum, 0.14000002f);
        if (hero.forward_speed > 0.07000001f) hero_play_sound(9, 0);
        if (animate) {
            if (hero.body_moby->prev_seq == hero_l30_idle_sequence(0)) hero_anim_set(13, 2, 7.0f);
            else hero_anim_set(13, 2, 12.0f);
            hero_queue_sequence(3, 18);
        }
        goto finish;
    case 0x8f:
        hero.state_type = 33; hero.camera_request = 0;
        
        hero.move_angle = fast_atan2(hero.second_target->position.x - hero.pos.x,
                                    hero.second_target->position.y - hero.pos.y);
        hero.unk_A9C = 0; { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x90:
        hero.state_type = 33; hero.no_firing = 1; hero.camera_request = 0;
        goto finish;
    case 0x23:
        hero.state_type = 13; hero.camera_request = 7;
        
        hero.move_angle = fast_atan2(hero.grapple_target->position.x - hero.pos.x,
                                    hero.grapple_target->position.y - hero.pos.y);
        if (hero.prev_state == 0x28) (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.intended_vel);
        { if (animate) { hero_anim_set(0x2a, 2, 4.0f); hero_queue_sequence(10, 14); } goto finish; }
    case 0x24:
        hero.state_type = 13;
        hero.camera_request = 7;
        *(s32 *)&hero.grapple_pull_speed = 0;
        hero.grapple_pull_ending = 0;
        hero.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x2b, 0, 8.0f); goto finish;
    case 0x25:
        hero.state_type = 13; hero.camera_request = 7; hero.no_firing = 1; *(s32 *)&hero.grapple_pull_speed = 0; hero.grapple_pull_ending = 0;
        hero.tether_radius = vec_distance(&hero.pos, &hero.grapple_target->position);
        if (!animate) goto finish;
        hero_anim_set(0x2b, 1, 4.0f); goto finish;
    case 0x2b: {
        struct Moby *target_moby = hero.swing_target;
        struct HeroChangeStateTargetVars4 *target_pvars; f32 t;
        *(u32 *)&hero.swing_length_vel = 0; hero.state_type = 14; hero.camera_request = 7; hero.swing_target_moby = target_moby; hero.swing_hooked = 0;
        hero.swing_anim_dir = 0; hero.swing_entry_push = 1; hero.no_firing = 1; *(u32 *)&hero.swing_push_speed = 0; *(u32 *)&hero.swing_yaw_vel = 0;
        target_pvars = target_moby->pvar;
        hero.swing_rest_length = target_pvars->swing_rest_length;
        if (target_pvars->unk_10 == hero.swing_length_vel) target_pvars->unk_14 = target_pvars->unk_0C; else target_pvars->unk_14 = target_pvars->unk_10;
        hero.swing_rope_spring_k = 0.036000002f; hero.swing_rope_damping = 0.47520003f; qzero(&hero.rot_spring_velocity); hero.swing_rope_max_speed = 0.22000001f;
        hero.grapple_lockout_timer = 0x21;
        if (target_pvars->swing_rope_spring_k != 0.0f) hero.swing_rope_spring_k = target_pvars->swing_rope_spring_k;
        if (target_pvars->damping != 0.0f) hero.swing_rope_damping = target_pvars->damping;
        if (target_pvars->swing_rope_max_speed != 0.0f) hero.swing_rope_max_speed = target_pvars->swing_rope_max_speed;
        hero.swing_yaw = fast_atan2(hero.swing_target_moby->position.x - hero.pos.x, hero.swing_target_moby->position.y - hero.pos.y);
        hero.swing_length = vec_distance(&hero.pos, &hero.swing_target_moby->position);
        hero.swing_gravity = 0.0108f;
        if (hero.prev_state_type == 4) hero.swing_gravity = hero.air_gravity;
        else if (hero.prev_state_type == 2) hero.swing_gravity = hero.fall_gravity;
        if (!animate) goto finish;
        hero_anim_set(0x2f, 0, 9.0f); hero.anim_rate = 0.7f;
        goto finish; }
    case 0x2c:
        hero.state_type = 2; qzero(&hero.rot_spring_velocity); hero.camera_request = 7; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0xb, 0, 12.0f); goto finish;
    case 0x27: {
        s32 count;
        f32 value;
        f32 start;
        hero.state_type = 15; hero.camera_request = 3; hero.blink_delay_range = 0x68; hero.delta = 1; hero.grind_yaw_offset = -1.5707964f; hero.rail_off_frames = 0; hero.grind_high_frames = 0; hero.grind_anim_variant = 0;
        if (hero.prev_state_type != 0xf) { *(s32 *)&hero.grind_slope_term = 0; hero.grind_pose = -1; hero.grind_base_speed = 0.0f; }
        start = hero.rail_segment_distance; *(s32 *)&hero.unk_650 = 0; hero.unk_654 = 0; hero.unk_65E = 0; hero.unk_624 = 0; hero.rail_gap_ahead = 0; hero.grind_auto_a = 0; hero.grind_auto_b = 0; count = hero.rail_segment; value = start;
        spline_advance(hero.rail_spline, pos, &count, &value, hero.rail_spline_loops, 1.0f);
        vec_sub_ab(dir, pos, &hero.pos);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            if (hero.prev_state_type != 0xf) hero.grind_base_speed = vec3_dot((&hero.vel), dir);
        }
        if (hero.grind_look_moby) {
            f32 target_yaw = fast_atan2(((struct HeroChangeStateThranGrindStanceObject *)hero.grind_look_moby)->unk_10 - hero.pos.x, ((struct HeroChangeStateThranGrindStanceObject *)hero.grind_look_moby)->unk_14 - hero.pos.y);
            if (angle_between(target_yaw, angle_add(hero.grind_yaw_offset, fast_atan2(dir[0], dir[1]))) > 1.5707964f) {
                hero.grind_yaw_offset = 1.5707964f; hero.grind_anim_variant = 1;
            }
        }
        if (!animate) goto finish;
        hero_anim_set(hero.grind_anim_variant + 0x2c, 0, 5.0f); goto finish; }
    case 0x76: {
        s32 count;
        f32 value;
        f32 start;
        hero.state_type = 26; hero.camera_request = 3; hero.item_select_blocked = 1; hero.blink_delay_range = 0x68; hero.zipline_end_frames = 0; *(s32 *)&hero.zip_hand_dist = 0;
        start = hero.zip_position; count = hero.zip_segment; value = start;
        spline_advance(hero.zip_spline, pos, &count, &value, hero.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &hero.pos);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero.zipline_speed = vec3_dot((&hero.vel), dir);
        }
        hero.zipline_speed = hero.zipline_speed * 0.5f;
        if (hero.zipline_speed < 0.0f) hero.zipline_speed = 0.0f;
        hero_anim_set(0x5a, 0, 7.0f); goto finish; }
    case 0x17:
        hero.state_type = 3; hero.camera_request = 13;
        hero.ledge_pull_gravity = 0.0088f; hero.ledge_smoothed_z = hero.pos.z;
        if (hero.prev_state_type == 0x4) { hero.ledge_pull_gravity = hero.air_gravity; hero.ledge_smoothed_z = hero.smoothed_ground_z; }
        hero.no_hold = 1; hero.no_firing = 1;
        if (!animate) goto finish;
        if (hero.speed_own_b > 0.07000001f) hero_anim_set(0x20, 0, 7.0f);
        else hero_anim_set(0x20, 1, 9.0f);
        goto finish;
    case 0x18:
        hero.state_type = 3; hero.no_hold = 1; hero.camera_request = 13;
        hero.no_firing = 1; hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x21, 0, 5.0f); goto finish;
    case 0x19:
        hero.state_type = 3; hero.camera_request = 13; hero.no_hold = 1; hero.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x24, 0, 5.0f); goto finish;
    case 0x1a:
        hero.state_type = 3; hero.camera_request = 13; hero.no_hold = 1; hero.no_firing = 1;
        if (!animate) goto finish;
        hero_anim_set(0x25, 0, 5.0f); goto finish;
    case 0x7b:
        hero.state_type = 2; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 10.0f); goto finish;
    case 0x6: case 0x79:
        hero.state_type = 2; hero.camera_request = 0;
        if (hero.state == 0x79) hero.state_type = 0x14;
        hero.fall_gravity = 0.0088f;
        hero.fall_stickless_decel = 0.0028000001f;
        if (hero.state == 0x79) {
            if (!hero.body_kind) hero.unk_285A = hero_play_sound(14, 0x20);
            hero.fatal_fall_roll_target = rand_range_signed(0.06283186f, 0.08726647f);
            hero.fatal_fall_pitch_target = rand_range_signed(0.06283186f, 0.08726647f);
        }
        hero.blink_delay_range = 0x68; hero.substate = 0;
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        if (hero.body_kind == 1) { hero_anim_set(4, 0, 7.0f); return 1; }
        if (hero.body_kind == 3) { hero_anim_set(0x15, 0, 7.0f); return 1; }
        if (hero.ground_clearance > 1.75f) { hero_anim_set(11, 0, 10.0f); hero.substate = 1; goto finish; }
        hero_anim_set(10, 0, 8.0f); goto finish;
    case 0xb0:
        hero.state_type = 0x25; qzero(&hero.intended_vel); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x7a, 0, 6.0f); goto finish;
    case 0x8: {
        s32 ticks = -2;
        hero.state_type = 5; hero.blink_delay_range = 0x68; hero.camera_request = 0;
        if (hero.speed_own_a > 0.09f) hero_scale_velocity(0.09f / hero.speed_own_a);
        *(s32 *)&hero.sink_override = 0; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel);
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, ticks); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero.state != 0x86 && hero.ground_moby &&
            (hero.ground_moby->oclass == 0x9B9 || hero.ground_moby->oclass == 0xF05)) {
            hero_change_state_vidcomic(0x86, 1); return 0;
        }
        if (hero.on_no_jump_ground && hero.stuck_frames < 12) {
            if (hero.frames_off_any == 0 || hero.ground_clearance < 1.0f) { hero_change_state_vidcomic(0x7b, 1); return 0; }
        }
        if (hero.state != 0x73 && hero.gravity_boots_on == 1 && action != 0xe &&
            action != 0x38 && !gravity_cylinder_mode) { hero_change_state_vidcomic(0x73, 1); return 0; }
        if (hero.prev_state == 0x11 && !hero.unk_285E) hero.unk_285F++;
        else hero.unk_285F = 0;
        if (hero.unk_212) {
            hero.state = hero.prev_state; hero.substate = old_state_step; hero.state_timer = hero.prev_state_timer;
            return 0;
        }
        hero.state_type = 4;
        if ((u32)(action - 0x28) < 2) hero.camera_request = 3; else hero.camera_request = 0x50;
        if (hero.state == 0x7 || hero.state == 0xf || hero.state == 0xd ||
            (hero.state == 0xb && hero.prev_state_type != 0x4) || hero.state == 0x69) {
            footstep_set = hero.ground_sound_class;
            hero_footstep_sound(footstep_set, 0, 0, 30);
            hero_footstep_sound(footstep_set, 1, 0, 30);
        }
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (hero.state != 0x12 && hero.in_puddle && hero.pos.z < hero.water_height + 0.5f)
            hero_water_splash(3, 0x10, 0);
        if (hero.state == 0x6b) hero_play_sound(8, 0);
        hero.smoothed_ground_z = hero.pos.z; hero.air_gravity = 0.011880001f; hero.velocity_key = -1; hero.jump_air_accel = 0.008f; hero.past_jump_apex = 0; hero.landed_frames = 0; *(u32 *)&hero.jump_pending = 0; *(u32 *)&hero.jump_given = 0; hero.velocity_keys_active = 0; hero.jump_air_decel = 0.0044f; hero.fall_start_distance = 2.5f; hero.strafe_flag_wade2 = hero.strafe_flag_wade; hero.jump_max_frames = 0x43; hero.jump_blocked_ahead = 0; hero.jump_allows_items = 0; hero.can_chain_flip = 0; hero.can_double_jump = 0; hero.fall_delay_frames = 0x3a; hero.glide_min_frames = 0; hero.jump_anim_retime_scale = 0.5f; hero.jump_air_max = 0.12340001f; hero.jump_air_turn_cap = 0.30019665f; hero.jump_max_fall = 1.0000001f; hero.jump_apex_gravity = 0.0f; hero.unk_46F[0] = 0; hero.unk_285C = 0;
        if (hero.state == 0x7 || hero.state == 0x69) {
            hero.jump_height = 1.42f; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 30.0f;
            hero.jump_land_key = 12.0f; hero.jump_max_height = 2.7f; hero.jump_min_height = 1.42f; hero.jump_up_frames = 14; hero.jump_push_frames = 1;
            hero.jump_allows_items = 1; hero.can_chain_flip = 1; hero.can_double_jump = 1;
            if (level_current == 0) {
                hero.jump_min_height = hero_jump_height_override; hero.glide_min_frames = 0x8e; hero.fall_delay_frames = 0x8e; hero.jump_max_height = hero_jump_height_max_override;
                hero.jump_height = hero_jump_height_override; hero.air_gravity = D_L30_001DBB78 * 0.00040000002f; hero.camera_request = 0;
            }
            hero.jump_apex_gravity = hero.air_gravity * 1.17f;
        }
        else if (hero.state == 0x86) {
            hero.jump_height = hero_state86_jump_height; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 30.0f; hero.jump_land_key = 12.0f; hero.jump_max_height = hero_state86_jump_height + 0.5f;
            hero.jump_min_height = hero_state86_jump_height; hero.jump_up_frames = 14; hero.jump_max_frames = 333; hero.fall_start_distance = 300.0f;
            hero.air_gravity = hero_state86_jump_gravity * 0.00040000002f; hero.glide_min_frames = 1000; hero.fall_delay_frames = 1000;
            hero.jump_air_max = 0.14000002f;
            if (camera_setting != 2) {
                initialize_moby_transform_history(hero.body_moby, (char *)&hero.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 70, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 35, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 17, 6, 0.0f);
            }
        }
        else if (hero.state == 0x12) {
            hero.jump_height = 0.1f; hero.jump_push_frames = 2; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 28.0f;
            hero.jump_land_key = 14.0f; hero.jump_max_height = 0.2f; hero.jump_min_height = 0.1f; hero.jump_up_frames = 8; hero.can_double_jump = 1;
            if (hero.water_depth < 1.25f) {
                hero.jump_min_height = 1.95f; hero.jump_push_frames = 4; hero.jump_max_height = 1.98f; hero.jump_height = hero.jump_min_height;
            } else {
                hero_set_up_component((HeroVecQword *)&hero.intended_vel, (HeroVecQword *)&hero.intended_vel, hero.jump_pending);
                hero.jump_min_height = 1.95f; hero.jump_push_frames = 4; hero.jump_max_height = 1.98f; hero.jump_height = hero.jump_min_height;
            }
            hero.item_select_blocked = 1;
        }
        else if (hero.state == 0x38) {
            hero.jump_height = 5.5f; hero.jump_push_frames = 4; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 26.0f; hero.jump_land_key = 13.0f; hero.jump_max_height = 5.55f; hero.jump_min_height = 5.5f;
            hero.jump_up_frames = 2; hero.jump_max_frames = 100; hero.unk_46F[0] = 1;
            hero_damage(1);
            player_bolts[0x5a] = 0; player_bolts[0x5b] = 0;
            if (hero_was_in_state_within(0x38, 100) || hero.health == 0) {
                hero.sink_jump_count++;
                if (hero.sink_jump_count > 2 || hero.health == 0) {
                    if (hero.body_moby->pclass->sequences[88]) hero_change_state_vidcomic(0x7e, 1);
                    else hero_change_state_vidcomic(0x39, 1);
                    return 0;
                }
            } else hero.sink_jump_count = 0;
            hero.fall_delay_frames = 125; hero.air_gravity = 0.006f; hero.foot_smoke_timer = 4; hero.foot_spark_timer = 3;
        }
        else if (hero.state == 0x6b) {
            f32 height;
            hero.state_type = 25;
            if (hero.pos.z < hero.quicksand_height) height = hero.quicksand_height - hero.pos.z; else height = hero.jump_pending;
            hero.jump_height = height + 1.7f; hero.jump_push_frames = 4; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 30.0f;
            hero.jump_land_key = 12.0f; hero.jump_max_height = height + 1.75f; hero.jump_min_height = height + 1.7f; hero.jump_up_frames = 16; hero.unk_46F[0] = 1;
        }
        else if (hero.state == 0x28) {
            hero.jump_height = 2.4f; hero.jump_push_frames = 4; hero.jump_capsule_bottom = 0.8f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 28.0f; hero.jump_land_key = 14.0f; hero.jump_max_height = 2.45f; hero.jump_min_height = 2.4f;
            hero.jump_up_frames = 14; hero.state_type = 15; hero.air_gravity = 0.0108f; hero.grind_search_flag = 0;
        }
        else if (hero.state == 0x29) {
            hero.jump_height = 2.5f; hero.jump_push_frames = 2; hero.jump_capsule_bottom = 0.8f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 31.0f; hero.jump_land_key = 14.0f; hero.jump_max_height = 2.55f; hero.jump_min_height = 2.5f;
            hero.jump_up_frames = 8; hero.state_type = 15; hero.air_gravity = 0.0096f; hero.grind_search_flag = 0;
        }
        else if (hero.state == 0x9) {
            hero.jump_height = 1.42f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 29.0f; hero.jump_land_key = 11.0f; hero.jump_max_height = 2.7f; hero.jump_min_height = 1.42f;
            hero.jump_up_frames = 14; hero.jump_air_max = 0.12340001f;
            if (level_current == 0) {
                hero.jump_min_height = hero_jump_height_override; hero.glide_min_frames = 0x8e; hero.fall_delay_frames = 0x8e; hero.jump_max_height = hero_jump_height_max_override;
                hero.jump_height = hero_jump_height_override; hero.air_gravity = D_L30_001DBB78 * 0.00040000002f;
            }
            hero.jump_allows_items = 1;
            hero.can_chain_flip = 1;
            hero.can_double_jump = 1;
        }
        else if (hero.state == 0x73) {
            hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 30.0f; hero.jump_land_key = 12.0f; hero.jump_max_height = 2.75f; hero.jump_height = 2.7f; hero.jump_push_frames = 4; hero.jump_min_height = 2.7f; hero.jump_up_frames = 4; hero.jump_allows_items = 1; hero.unk_46F[0] = 1; hero.can_chain_flip = 0; hero.can_double_jump = 0;
            if (level_current == 0x15) {
                hero.jump_air_max = 0.070338f;
                if (hero.speed > 0.070338f) hero.speed = 0.070338f;
            }
        }
        else if (hero.state == 0x45) {
            hero.jump_height = 1.8f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 15.0f; hero.jump_land_frame = 22.0f;
            hero.jump_land_key = 12.0f; hero.jump_max_height = 1.85f; hero.jump_min_height = 1.8f; hero.jump_up_frames = 12;
            hero.air_gravity = 0.0076f;
            pad_history_clear(0);
            hero.jump_air_decel = 0.020000001f; hero.jump_air_max = 0.06600001f;
        }
        else if (hero.state == 0x54) {
            hero.jump_height = 2.7f; hero.jump_land_frame = 20.0f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.5f; hero.jump_peak_frame = 15.5f;
            hero.jump_land_key = 20.0f; hero.jump_max_height = 2.75f; hero.jump_min_height = 2.7f; hero.jump_up_frames = 8;
            hero.air_gravity = 0.010000001f; hero.jump_anim_retime_scale = 1.0f; hero.jump_air_decel = 0.020000001f; hero.jump_air_max = 0.10000001f;
        }
        else if (hero.state == 0xa2) {
            hero.jump_height = 3.5f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 1.2f; hero.jump_peak_frame = 13.0f;
            hero.jump_land_frame = 18.0f; hero.jump_land_key = 18.0f; hero.jump_max_height = 7.5f; hero.jump_min_height = 3.5f;
            hero.jump_up_frames = 19; hero.air_gravity = 0.0388f; hero.jump_max_fall = 0.6f; hero.jump_anim_retime_scale = 1.0f;
            hero_play_sound(12, 0);
            hero.jump_air_decel = 0.028f; hero.jump_air_max = 0.18f;
        }
        else if (hero.state == 0xac) {
            hero.jump_height = 7.5f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 1.2f; hero.jump_peak_frame = 14.0f;
            hero.jump_land_frame = 20.0f; hero.jump_land_key = 20.0f; hero.jump_max_height = 7.7f; hero.jump_min_height = 7.5f;
            hero.jump_up_frames = 2; hero.air_gravity = 0.020000001f; hero.jump_max_fall = 0.6f; hero.jump_anim_retime_scale = 1.0f;
            hero.jump_air_decel = 0.028f; hero.jump_air_max = 0.18f;
        }
        else if (hero.state == 0xa7) {
            hero.jump_height = 7.7f; hero.jump_push_frames = 8; hero.jump_capsule_bottom = 1.2f; hero.jump_peak_frame = 13.0f;
            hero.jump_land_frame = 22.0f; hero.jump_land_key = 35.0f; hero.jump_max_height = 7.75f; hero.jump_min_height = 7.7f;
            hero.jump_up_frames = 4; hero.jump_max_fall = 0.6f; hero.jump_anim_retime_scale = 1.0f; hero.jump_air_decel = hero.air_gravity = 0.028f;
            hero.vidcomic_turn_timer = 30; hero.vidcomic_turn_facing = hero.vidcomic_facing;
            hero.wall_normal.z = angle_add(hero.rot.z, 3.1415927f);
            hero.jump_air_max = 0.18f;
        }
        else if (hero.state == 0xa) {
            hero.jump_height = 1.9f; hero.jump_push_frames = 4; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 29.0f;
            hero.jump_land_key = 10.0f; hero.jump_max_height = 1.95f; hero.jump_min_height = 1.9f; hero.jump_up_frames = 12;
            hero.air_gravity = 0.0044f; hero.can_chain_flip = 1; hero.jump_max_frames = 100; hero.fall_delay_frames = 75;
            hero.glide_min_frames = 0x3a;
        }
        else if (hero.state == 0x10) {
            hero.jump_push_frames = 4; hero.jump_height = 1.5f; hero.jump_capsule_bottom = 0.8f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 30.0f;
            hero.jump_land_key = 11.0f; hero.jump_max_height = 1.55f; hero.jump_min_height = 1.5f; hero.jump_up_frames = 1;
            rumble_start_id(20, 0);
            hero.jump_max_height = 0.9f; hero.jump_height = 0.4f; hero.jump_min_height = 0.4f;
            if (hero.carried_distance < 0.40000004f && camera_setting != 2) {
                initialize_moby_transform_history(hero.body_moby, (char *)&hero.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 40, 2, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 20, 4, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 10, 6, 0.0f);
            }
            hero.can_chain_flip = 1; hero.speed_target2 = 0.23000002f; hero.air_gravity = 0.0034000003f; hero.jump_air_accel = 0.0176f;
            hero.jump_air_decel = 0.020000001f;
        }
        else if (hero.state == 0x1b) {
            hero.jump_height = 2.0f; hero.jump_push_frames = 3; hero.jump_capsule_bottom = 0.85f; hero.jump_peak_frame = 20.0f;
            hero.jump_land_frame = 29.0f; hero.jump_land_key = 19.0f; hero.jump_max_height = 2.05f; hero.jump_min_height = 2.0f;
            hero.jump_anim_retime_scale = 1.0f; hero.air_gravity = 0.010000001f; hero.jump_up_frames = 1; *(s32 *)&hero.jump_forward_step = 0;
            hero.unk_46F[0] = 1; hero.no_hold = 1; hero.no_firing = 1; hero.can_chain_flip = 1;
        }
        else if (hero.state == 0x48) {
            hero.jump_height = 1.55f; hero.jump_land_frame = 14.0f; hero.jump_push_frames = 11; hero.jump_capsule_bottom = 0.85f;
            hero.jump_peak_frame = 8.0f; hero.jump_land_key = 14.0f; hero.jump_max_height = 1.59f; hero.jump_min_height = 1.55f;
            hero.jump_up_frames = 1; *(s32 *)&hero.jump_forward_step = 0; hero.air_gravity = 0.0112000005f;
        }
        else if (hero.state == 0x11) {
            hero.jump_push_frames = 7; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 12.0f; hero.jump_land_frame = 20.0f;
            hero.jump_land_key = 10.0f; hero.jump_up_frames = 10;
            if (hero.unk_285E) {
                f32 limit = 7.0f, w = hero.unk_2860;
                hero.boost_jump_speed = 0.09800001f; hero.jump_max_height = 3.35f; hero.jump_min_height = 3.3f;
                if (w > limit) {
                    f32 t = (w - limit) / 4.2f;
                    if (t > 0.7f) t = 0.7f;
                    t += 1.0f;
                    hero.boost_jump_speed = t * 0.09800001f;
                }
            } else {
                hero.boost_jump_speed = 0.034f; hero.jump_max_height = 1.85f; hero.jump_min_height = 1.8f;
            }
            hero.unk_46F[0] = 1; hero.jump_height = hero.jump_min_height;
            rumble_start_id(0x1b, 0);
            hero.fall_delay_frames = 0x43; hero.air_gravity = 0.011600001f; (*(vu0_q *)&hero.wall_jump_normal = *(vu0_q *)&hero.wall_normal);
            hero.unk_285C = 1; hero.item_select_blocked = 1; hero.jump_allows_items = 1;
        }
        else if (hero.state == 0xd) {
            hero.jump_push_frames = 7; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 26.0f; hero.jump_land_frame = 38.0f;
            hero.jump_land_key = 18.0f; hero.jump_max_height = 4.07f; hero.jump_up_frames = 12; hero.jump_height = 4.0f;
            hero.jump_min_height = 4.0f;
            rumble_start_id(20, 0);
            hero.fall_start_distance = 4.5f; hero.jump_max_frames = 100; hero.jump_air_max = 0.038000003f; hero.glide_min_frames = 31;
            if (hero.carried_distance < 0.40000004f && camera_setting != 2) {
                initialize_moby_transform_history(hero.body_moby, (char *)&hero.unk_1B74[28]);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 40, 3, 0.0f);
                moby_trail_add((MobyTransformTrail *)&hero.unk_1B74[28], 20, 5, 0.0f);
            }
            hero.can_chain_flip = 1;
        }
        else if (hero.state == 0xf) {
            hero.jump_height = 1.65f; hero.jump_push_frames = 7; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 50.0f;
            hero.jump_land_frame = 64.0f; hero.jump_land_key = 28.0f; hero.jump_max_height = 1.7f; hero.jump_min_height = 1.65f;
            hero.jump_up_frames = 4; hero.fall_start_distance = 4.5f; hero.jump_max_frames = 0x6c; hero.jump_air_max = 0.06600001f;
            hero.glide_min_frames = 0x47; hero.no_grab_timer = 0x3a; hero.velocity_keys_active = 1;
            if (display_is_50hz) hero.velocity_keys_start_frame = 0x1c; else hero.velocity_keys_start_frame = 0x1d;
            hero.velocity_keys_end_frame = hero.velocity_keys_start_frame + 0x1e;
            hero.keyed_move_target_frame = 29.0f;
            hero.keyed_apex_anim_frame = 50.0f;
            hero.keyed_anim_target_frame = 0x48;
            hero.velocity_keys = D_L30_001DBCE8;
            hero.can_chain_flip = 1;

        }
        else if (hero.state == 0xe) {
            f32 h = hero.ground_clearance, jump_height = 0.7f;
            if (h < 2.0f) jump_height = (2.5f - h) * 0.5f + jump_height;
            hero.jump_height = jump_height; hero.jump_push_frames = -1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 32.0f; hero.jump_land_frame = 43.0f; hero.jump_land_key = 19.0f; hero.jump_max_height = jump_height + 0.05f; hero.jump_min_height = jump_height; hero.jump_up_frames = 12; hero.jump_anim_retime_scale = 1.0f; hero.jump_air_max = 0.095000006f; hero.glide_min_frames = 0x19;
        }
        else if (hero.state == 0xb) {
            hero.jump_height = 3.2f; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 31.0f; hero.jump_land_key = 24.0f; hero.jump_max_height = 3.25f; hero.jump_min_height = 3.2f; hero.jump_up_frames = 12; hero.fall_start_distance = 4.5f; hero.fall_delay_frames = 0x2a; hero.jump_anim_retime_scale = 1.0f; hero.unk_46F[0] = 1;
            hero.flip_yaw = hero_yaw_back(8);
            (*(vu0_q *)&hero.flip_facing_vec = *(vu0_q *)&hero.facing_dir);
            hero.flip_direction = hero_strafe_side();
            hero.flip_drift_yaw = hero.move_angle;
            (*(vu0_q *)&hero.flip_move_dir = *(vu0_q *)&hero.move_dir);
            if (hero.speed_own_b > 0.030000001f) hero.flip_target_speed = hero.speed_own_b;
            else hero.flip_target_speed = 0.0f;
            ((HeroChangeStateHolostarClankHero *)&(*(struct Hero *)&hero))->u[0x12b] = 0;
            hero.jump_allows_items = 1;
            if ((hero.lockon_strafing || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) && hero.stick_mag > 0.3f) {
                hero_stick_move_vidcomic(0, hero.speed_target);

                hero.flip_drift_yaw = hero.move_angle;
                (*(vu0_q *)&hero.flip_move_dir = *(vu0_q *)&hero.lockon_strafe_heading_vec);
                hero.flip_drift_speed = 0.10000001f;
                hero.is_strafe_flip = 1;
            } else hero.is_strafe_flip = 0;
            hero.can_chain_flip = 1;
        }
        if (hero.fall_start_distance == 0.0f) hero.fall_start_distance = hero.jump_height * 1.5f;
        if (!animate) goto finish;
        if (hero.state == 0x7 || hero.state == 0x69) hero_anim_set(7, 1, -4.0f);
        else if (hero.state == 0x73) hero_anim_set(7, 0, 4.0f);
        else if (hero.state == 0x86) hero_anim_set(7, 0, 4.0f);
        else if (hero.state == 0x12) hero_anim_set(0x59, 1, -4.0f);
        else if (hero.state == 0x38) hero_anim_set(0x3e, 0, 3.0f);
        else if (hero.state == 0x6b) hero_anim_set(7, 0, 4.0f);
        else if (hero.state == 0x28) hero_anim_set(0x48, 4, 4.0f);
        else if (hero.state == 0x29) {
            s32 turn_sequence = 0x1e;
            if (angle_between(hero.rot.z, fast_atan2(hero.rail_point.x - hero.prev_rail_point.x, hero.rail_point.y - hero.prev_rail_point.y)) > 1.5707964f) turn_sequence = 0x1f;
            hero_anim_set(turn_sequence, 0, 4.0f);
        }
        else if (hero.state == 0x9) {
            frame_index = (s32)hero.anim_frame;
            jump_sequence = 8;
            if (hero_sequence_passthrough(ratchet_moby->prev_seq) == 4) jump_sequence = hero_jump_sequence_by_frame[frame_index];
            hero_anim_set(jump_sequence, 0, 4.0f);
        }
        else if (hero.state == 0x45) hero_anim_set(0x16, 5, 4.0f);
        else if (hero.state == 0x54) hero_anim_set(3, 5, 2.0f);
        else if (hero.state == 0xa2) {
            if (hero.prev_state_type == 1) {
                hero.jump_peak_frame = 14.0f; hero.jump_land_key = hero.jump_land_frame = 20.0f;
                hero_anim_set(vidcomic_armed_sequence(0x3c), 5, 3.0f);
            } else hero_anim_set(vidcomic_armed_sequence(0x2c), 4, 2.0f);
        }
        else if (hero.state == 0xac) hero_anim_set(0x41, 0, 4.0f);
        else if (hero.state == 0xa7) hero_anim_set(0x32, 6, 3.0f);
        else if (hero.state == 0xa) hero_anim_set(0x12, 0, 4.0f);
        else if (hero.state == 0x10) {
            if (hero.prev_state_type == 4 || (hero.prev_state == 4 && hero.state_timer < 6)) {
                hero_anim_set(0x26, 0, 7.0f);
                (u16)hero.jump_push_frames += 2;
            } else hero_anim_set(0x26, 0, 4.0f);
        }
        else if (hero.state == 0x1b) hero_anim_set(0x22, 2, 2.0f);
        else if (hero.state == 0x48) hero_anim_set(9, 0, 3.0f);
        else if (hero.state == 0x11) hero_anim_set(0x23, 2, 6.0f);
        else if (hero.state == 0xd) hero_anim_set(0x11, 0, 4.0f);
        else if (hero.state == 0xe) { hero_anim_set(0x16, 3, 6.0f); hero.anim_rate = 0.96000004f; }
        else if (hero.state == 0xf) hero_anim_set(0x15, 0, 4.0f);
        else if (hero.state == 0xb) {
            s32 a = hero.flip_direction + 0x1c;
            if (level_current_b[0xd]) {
                if (a == 0x1c) a = 0x1d;
                else if (a == 0x1d) a = 0x1c;
            }
            if (hero.prev_state_type == 4) { hero_anim_set(a, 1, 3.0f); hero.jump_push_frames = 1; }
            else hero_anim_set(a, 0, 4.0f);
        }
        goto finish;
    case 0x13: case 0x14: case 0x15: case 0x22: case 0x4d: case 0x88:
        if (hero.scale_step && hero.state == 0x15) {
            hero.state = hero.prev_state; hero.substate = old_state_step; hero.state_timer = hero.prev_state_timer;
            return 0;
        }
        hero.state_type = 6;
        if (hero.look_cam_mode == 2 && (u32)(hero.state - 0x13) < 3) {
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current)) | 0x80000000u;
            if (hero.item_slots[0].item == 0x7f && ammo_get(-1)) whip_throw();
            else wrench_throw();
            hero.state = hero.prev_state; hero.state_type = hero.prev_state_type;
            return 0;
        }
        if (hero.item_slots[0].item == 0x7f && !ammo_get(-1)) {
            hero.state = hero.prev_state; hero.state_type = hero.prev_state_type;
            return 0;
        }
        if (action != 0x88) hero.camera_request = 0;
        hero.attack_speed_scale = 1.0f; hero.heading_locked = 0; hero.melee_target = 0; hero.wrench_hit_latch = 0;
        switch (hero.state) {
        case 0x14:
            if (usage_records[0].count < 0xFFFF) usage_records[0].count++;
            if (usage_records[0].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[0].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[0].levels = (usage_records[0].levels | (1u << level_current)) | 0x80000000u;
            hero.camera_request = 0x50; hero.attack_record = 4; hero.remembered_gun = 0;
            hero_auto_aim(8.0f, 1.0471976f, -1.0f); *(u32 *)&hero.unk_BE0 = 0;
            if (animate) {
                throw_blend_frames = hero.prev_state == 0xb && hero.prev_state_timer < 35 ? 14 : 9;
                ammo_use(-1, 1);
                D_L30_001DDA64 = 1;
                hero_anim_set(0x28, 4, (f32)throw_blend_frames);
                throw_item_moby = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)throw_item_moby)) moby_anim_blend((u8 *)throw_item_moby, 10, 4, throw_blend_frames + 2);
            }
            goto finish;
        case 0x15:
            if (usage_records[1].count < 0xFFFF) usage_records[1].count++;
            if (usage_records[1].maximum < (play_time_ticks * 5 + 2) / 6) usage_records[1].maximum = (play_time_ticks * 5 + 2) / 6;
            usage_records[1].levels = (usage_records[1].levels | (1u << level_current)) | 0x80000000u;
            hero.attack_record = 3; hero.remembered_gun = 0;
            hero_auto_aim(14.0f, 0.5235988f, -1.0f);
            hero.wrench_throw_flip = hero.wrench_throw_flip == 0;
            if (hero.lockon_strafing || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0))) {
                hero.heading_locked = 1; hero.attack_target_yaw = hero.rot.z;
            }
            if (animate) {
                second_blend_frames = hero.body_moby->cur_seq == 0x1A ? 2 : 4;
                if (hero.prev_state == 0x1) second_blend_frames = 14;
                hero_anim_set(0x1A, 0, (f32)second_blend_frames); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero.attack_record = 3;
            if (animate) {
                state_88_blend_frames = hero.body_moby->cur_seq == 0x1A ? 2 : 8;
                if (hero.prev_state == 0x1) state_88_blend_frames = 14;
                hero_anim_set(0x1A, 0, (f32)state_88_blend_frames);
            }
            goto finish;
        case 0x13:
        {
        s32 *attack_data = hero_attack_rows[hero.attack_record];
        hero.remembered_gun = 0; combo_step = 0;
        if ((hero.prev_state == 0x13 && (f32)attack_data[2] > hero.anim_frame) ||
            (hero.prev_state2 == 0x13 && hero.state_timer + hero.prev_state_timer < 22)) combo_step = (attack_data[1] + 1) % 3;
        }
        hero.attack_record = combo_step;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            start_keyframe = 0;
            if (combo_step == 0) { ammo_use(-1, 1); combo_blend_frames = 4; D_L30_001DDA64 = 1; }
            else if (combo_step == 1) { ammo_use(-1, 1); start_keyframe = 2; D_L30_001DDA64 = 1; combo_blend_frames = 6; }
            else { ammo_use(-1, 1); start_keyframe = 4; D_L30_001DDA64 = 1; combo_blend_frames = 6; }
            if (hero.heading_locked && combo_step < 2) {
                if (hero.gravity_mode) aim_angle = hero_frame_yaw((&hero.attack_dir), 0);
                else aim_angle = angle_between(hero.attack_target_yaw, hero.rot.z);
                combo_blend_frames += (s32)(aim_angle * 1.5f);
            }
            start_keyframe /= 2;
            hero_anim_set(combo_step + 0x17, start_keyframe, (f32)combo_blend_frames);
            combo_item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)combo_item_moby)) moby_anim_blend_flags((u8 *)combo_item_moby, combo_step + 3, start_keyframe, combo_blend_frames, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 alt_step;
            struct HeroChangeStateAltAttackData *alt_attack_data = hero_attack_rows[hero.attack_record];
            alt_step = 0;
            if ((hero.prev_state_type == 0x6 || (hero.prev_state_type2 == 0x6 && (u32)(hero.body_moby->cur_seq - 15) < 2)) &&
                alt_attack_data->unk_00 == 0 && (f32)alt_attack_data->unk_08 > hero.anim_frame) alt_step = (alt_attack_data->unk_04 + 1) % 2;
            hero.attack_record = alt_step + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(alt_step + 0xF, 2, 3.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 7.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero.state_type = 6; hero.wrench_hit_latch = 0;
        if (hero.prev_state == 0x72) hero.attack_record = hero_attack_rows[hero.attack_record][1] == 0 ? 6 : 5;
        else hero.attack_record = 5;
        {
            s32 attack_variant = hero_attack_rows[hero.attack_record][1];
            s32 first_keyframe;
            u32 item_moby;
            if (!animate) goto finish;
            first_keyframe = attack_variant == 0;
            hero_anim_set(attack_variant + 0x17, first_keyframe, 4.0f);
            item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)item_moby)) moby_anim_blend((u8 *)item_moby, attack_variant + 0xC, first_keyframe, 4);
        }
        goto finish;
    case 0x2a:
        hero.state_type = 15; hero.wrench_hit_latch = 0;
        if (hero.prev_state == 0x2a) hero.attack_record = hero.attack_record == 0; else hero.attack_record = 0;
        if (!animate) goto finish;
        hero_anim_set(hero.attack_record + 0x46, 0, 3.0f);
        {
            u32 item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)item_moby)) moby_anim_blend((u8 *)item_moby, hero.attack_record + 0xC, 0, 3);
        }
        goto finish;
    case 0x7c:
        hero.state_type = 10; hero.camera_request = 0;
        hero.pushback_yaw = angle_add(hero.rot.z, 3.1415927f);
        vec_scale((&hero.unk_BB0[0]), (&hero.facing_dir), -1.0f); hero.speed = 0.18f;
        if (!animate) goto finish;
        hero_anim_set(0x27, 5, 7.0f); goto finish;
    case 0x16:
        hero.camera_request = 0; hero.state_type = 7;
        hero_scale_velocity(0.5f); rumble_start_id(18, 0);
        hero.unk_20E = 0x25; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); vec_clamp_length((f32 *)&hero.intended_vel, 0.14000002f);
        hit_44 = damage_queue_get(hero.body_moby, 1, 0);
        if (hit_44) hero_damage((s32)(hit_44->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        hero.body_moby->anim_time = hero_anim_blend_curves[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x91:
        hero.state_type = 7; hero.camera_request = 0; hero_scale_velocity(0.5f);
        hero.no_firing = 1; rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero.body_moby, 8, 0);
        if (hit_45) hero_damage((s32)(hit_45->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        hero.body_moby->anim_time = hero_anim_blend_curves[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x6a:
        hero.state_type = 0x19; hero.camera_request = 0; hero.sink_jump_count++;
        hero_play_sound(7, 0);
        hero.platform = 0; *(u32 *)&hero.speed_target = 0; *(u32 *)&hero.speed = 0; hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7d:
        hero.state_type = 0x19; hero.no_cap_timer = 10000; hero.camera_request = 0;
        hero_play_sound(7, 0);
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7e:
        hero.state_type = 20; hero.quicksand_height = hero.ground_z; hero.no_cap_timer = 10000;
        hero.health = 0; hero.camera_request = 0; hero_play_sound(7, 0);
        if (!animate) goto finish;
        hero_anim_set(0x58, 0, 7.0f); goto finish;
    case 0x7f:
        hero.state_type = 20; hero.no_cap_timer = 10000; hero.quicksand_height = hero.ground_z;
        hero.camera_request = 0; hero.health = 0;
        *(vu0_q *)&hero.own_moby->position = *(vu0_q *)&hero.pos;
        moby_play_sound(7, 0, hero.own_moby);
        if (!animate) goto finish;
        hero_anim_set(0x11, 0, 7.0f); goto finish;
    case 0x3f:
        hero.state_type = 0; hero.camera_request = 0;
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_vidcomic(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 7.0f); goto finish;
    case 0x4b:
        hero.state_type = 5; hero.camera_request = 0;
        if (hero.speed_own_a > 0.09f) hero_scale_velocity(0.09f / hero.speed_own_a);
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel);
        if (!animate) goto finish;
        hero_anim_set(14, 0, 10.0f); goto finish;
    case 0x4f:
        hero.state_type = 0; hero.camera_request = 0; qzero(&hero.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(0x20, 2, 3.0f); goto finish;
    case 0x41:
        hero.state_type = 2; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); hero.fall_stickless_decel = 0.0028000001f; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x44:
        hero.state_type = 2; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 7.0f); goto finish;
    case 0x4e:
        hero.state_type = 2; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(4, 0, 10.0f); goto finish;
    case 0x42:
        hero.state_type = 7; hero.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); vec_clamp_length((f32 *)&hero.intended_vel, 0.10000001f);
        damage_launch = damage_queue_get(hero.body_moby, 1, 0);
        if (damage_launch) hero_damage((s32)(damage_launch->scale));
        else hero_damage(1);
        hero.unk_20E = 0x25;
        if (hero.health <= 0) { hero_change_state_vidcomic(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero.invulnerable_frames = 0x2a;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        hero.body_moby->anim_time = hero_anim_blend_curves[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x40:
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_vidcomic(0x4e, 1); return 0; }
        hero.state_type = 1; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        if (hero.prev_state == 0x3) *(u32 *)&hero.speed = 0;
        if (hero.prev_state_type == 0x0) hero.speed = vec_length_xy((&hero.momentum));
        hero.run_turning = 0; hero.skid = 0;
        if (!animate) goto finish;
        hero_anim_set(0x19, 0, 7.0f); goto finish;
    case 0x43:
        hero.state_type = 20; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.health = 0; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 2, 3.0f); goto finish;
    case 0x46:
        hero.state_type = 3; hero.camera_request = 13;
        hero.ledge_pull_gravity = 0.0048f; hero.ledge_smoothed_z = hero.pos.z;
        if (hero.prev_state_type == 0x4) { hero.ledge_pull_gravity = hero.air_gravity; hero.ledge_smoothed_z = hero.smoothed_ground_z; }
        if (!animate) goto finish;
        hero_anim_set(8, 14, 6.0f); goto finish;
    case 0x47:
        hero.state_type = 3; hero.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(10, 0, 5.0f); goto finish;
    case 0x49:
        hero.state_type = 3; hero.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(11, 0, 5.0f); goto finish;
    case 0x4a:
        hero.state_type = 3; hero.camera_request = 13;
        if (!animate) goto finish;
        hero_anim_set(12, 0, 5.0f); goto finish;
    /* a is the animation sequence and b its start keyframe; both depend on the current attack
       row (h[0x5ee]). */
    case 0x9d: {
        s32 a, b, new_attack_row, ticks = 2;
        hero.state_type = 6; hero.camera_request = 0; a = 0x21; b = 0x13; new_attack_row = 0; hero.state_timer = 0;
        if (hero_was_in_state_within(0x9d, 8)) {
            switch (hero.attack_record) {
            case 0: a = 0x22; b = 9; new_attack_row = 1; break;
            case 1: a = 0x23; b = 5; new_attack_row = 2; break;
            }
        }
        hero.attack_record = new_attack_row;
        pad_history_clear(0);
        if (animate) hero_anim_set(a, b, ticks);
        goto finish; }
    case 0xab:
        hero.state_type = 0x24; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x37, 0, 7.0f); goto finish;
    case 0xad: {
        s32 count;
        f32 value;
        f32 start;
        hero.state_type = 0x1a; hero.zipline_end_frames = 0; *(s32 *)&hero.zip_hand_dist = 0;
        start = hero.zip_position; count = hero.zip_segment; value = start;
        spline_advance(hero.zip_spline, pos, &count, &value, hero.zip_rail_flags, 1.0f);
        vec_sub_ab(dir, pos, &hero.pos);
        if (vec_length(dir) > 0.001f) {
            vec_set_length(dir, dir, 1.0f);
            hero.zipline_speed = vec3_dot((&hero.vel), dir);
        }
        hero.zipline_speed = hero.zipline_speed * 0.7f;
        if (hero.zipline_speed < 0.0f) hero.zipline_speed = 0.0f;
        hero_anim_set(0x45, 4, 4.0f); hero.anim_rate = 0.7f;
        goto finish; }
    case 0xa8:
        hero.state_type = 3; hero.ledge_pull_gravity = 0.0228f; hero.camera_request = 0;
        if (hero.prev_state_type == 4) hero.ledge_pull_gravity = hero.air_gravity;
        hero.vidcomic_turn_timer = 8; hero.vidcomic_turn_facing = hero.vidcomic_facing;
        if (animate) hero_anim_set(0x34, 8, 3.0f);
        goto finish;
    case 0xa9:
        hero.state_type = 3; hero.vidcomic_turn_facing = hero.vidcomic_facing; hero.vidcomic_turn_timer = 8; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x33, 0, 4.0f); goto finish;
    case 0xa3:
        hero.state_type = 0; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x10, 0, -4.0f); goto finish;
    case 0x9e:
        hero.state_type = 7; hero.camera_request = 0;
        hero_scale_velocity(0.0f); rumble_start_id(18, 0);
        hit_45 = damage_queue_get(hero.body_moby, 1, 0);
        if (hit_45) hero_damage((s32)(hit_45->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 0x53;
        if (!animate) goto finish;
        hero_anim_set(0x27, 2, 4.0f); goto finish;
    case 0x9a:
        hero.fidget_cooldown = 0x3a; hero.camera_request = 0; hero.state_type = 0;
        if (!animate) goto finish;
        hero_anim_set(vidcomic_armed_sequence(1), 0, 7.0f); goto finish;
    case 0x9b:
        hero.state_type = 1; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        if (!animate) goto finish;
        hero.state_timer = 0;
        idle_sequence = vidcomic_armed_sequence(7);
        if (hero_was_in_state_within(0xa2, 6)) hero_anim_set(idle_sequence, 0, -4.0f);
        else hero_anim_set(idle_sequence, 0, 4.0f);
        goto finish;
    case 0xa6:
        hero.state_type = 0x23; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        hero.unk_1B22 = 0; hero.unk_1B20 = 0;
        pad_history_clear(0);
        *(s32 *)&hero.intended_vel.z = 0; *(s32 *)&hero.vertical_velocity.z = 0;
        if (!animate) goto finish;
        hero_anim_set(0x20, 0, 6.0f); goto finish;
    case 0x9c: case 0xa1:
        hero.state_type = 2; hero.fall_gravity = 0.0228f; hero.fall_stickless_decel = 0.0028000001f; hero.camera_request = 0; hero.unk_1B3E = 0;
        if (hero.state == 0xa1) hero_play_sound(0x21, 0);
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 8.0f); goto finish;
    case 0x9f:
        hero.state_type = 20; hero.camera_request = 0; hero_scale_velocity(0.0f);
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x28, 0, 6.0f); goto finish;
    case 0xa0:
        hero.state_type = 20; hero.camera_request = 0; hero_scale_velocity(0.0f);
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x2d, 0, 6.0f); goto finish;
    case 0x51:
        hero.state_type = 0; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 12.0f); goto finish;
    case 0x59:
        hero.state_type = 0; hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x12, 0, 6.0f); hero_queue_sequence(12, 19); goto finish;
    case 0x57:
        hero.state_type = 2; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 10.0f); goto finish;
    case 0x58:
        hero.state_type = 9; qzero(&hero.intended_vel); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(1, 0, 6.0f); goto finish;
    case 0x53:
        hero.state_type = 2; hero.camera_request = 0; hero.fall_gravity = 0.0088f; hero.fall_stickless_decel = 0.0028000001f;
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        hero_anim_set(0x15, 0, 6.0f); goto finish;
    case 0x52:
        hero.state_type = 1; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        if (hero.speed > 0.10000001f) hero.speed = 0.10000001f;
        hero.run_turning = 0;
        if (!animate) goto finish;
        hero_anim_set(5, 0, 7.0f); goto finish;
    case 0x56:
        hero.state_type = 20; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity); hero.camera_request = 0;
        if (!animate) goto finish;
        hero_anim_set(0x14, 0, 10.0f); goto finish;
    case 0x55:
        hero.state_type = 7; hero.camera_request = 0;
        hero_scale_velocity(0.5f);
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity); vec_clamp_length((f32 *)&hero.intended_vel, 0.10000001f);
        damage_knock = damage_queue_get(hero.body_moby, 1, 0);
        if (damage_knock) hero_damage((s32)(damage_knock->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x13, 3, -3.0f);
        hero.body_moby->anim_time = hero_anim_blend_curves[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x3e:
        hero.state_type = 15; hero.camera_request = 0;
        if (!hero.rail_off_frames) {
            if (hero.pending_hit) { hero_damage((s32)(hero.pending_hit->scale)); hero.pending_hit = 0; }
            else hero_damage(1);
        }
        hero_play_sound(20, 0);
        if (hero.health < 1) {
            knock_yaw = angle_add(fast_atan2(hero.intended_vel.x, hero.intended_vel.y), 3.1415927f);
            knock_yaw = angle_add(knock_yaw, rand_range_signed(0.5235988f, 0.61086524f));
            hero.resolved_velocity.x = fast_cos(knock_yaw) * (hero.grind_rail_speed * 0.7f);
            hero.resolved_velocity.y = fast_sin(knock_yaw) * (hero.grind_rail_speed * 0.7f); hero.resolved_velocity.z = 0.09f;
            if (hero.rail_off_frames > 12 && hero.health < 2) hero.health = 2;
            hero.body_moby->hit = 255; hero_change_state_vidcomic(0x16, 1); hero.unk_1F4 = 0x7d; hero.no_grab_timer = 0x3a;
            return 0;
        }
        hero.invulnerable_frames = 64; hero.grind_recoil_speed = 0.050000004f;
        if (hero.grind_base_speed > 0.050000004f) hero.grind_base_speed = 0.050000004f;
        qzero(&hero.intended_vel); *(u32 *)&hero.grind_slope_term = 0; qzero(&hero.vel);
        hero.intended_vel.z = 0.22000001f; hero.resolved_velocity.z = 0.22000001f;
        if (!animate) goto finish;
        hero_anim_set(0x10, 2, -3.0f); goto finish;
    case 0x1c:
        hero.state_type = 9; hero.no_firing = 1; hero.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x1d:
        hero.camera_request = 0x51; hero.state_type = 0;
        if (hero_sequence_passthrough(hero.body_moby->prev_seq) == hero_l30_idle_sequence(0)) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 4.0f); goto finish;
    case 0x1e:
        hero.state_type = 9; hero.camera_request = 0;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x74:
        hero.state_type = 9; hero.no_firing = 1; hero.camera_request = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x31:
        hero.state_type = 9; hero.camera_request = 0; hero.item_select_blocked = 1;
        hero.tilt_disabled = 1; hero.no_firing = 1; clear_moby_transform_history((void *)&hero.unk_1B74[364]);
        if (!animate) goto finish;
        hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f); goto finish;
    case 0x7a:
        hero.state_type = 9; hero.camera_request = 0; hero.item_select_blocked = 1; hero.no_firing = 1; qzero(&hero.intended_vel);
        if (!animate) goto finish;
        hero_anim_set(11, 0, -1.0f); goto finish;
    case 0x37:
        hero.state_type = 9; hero.item_select_blocked = 1; hero.no_firing = 1;
        hero_anim_set(0x3f, 2, 7.0f);
        { u8 *a = hero.item_slots[0].moby; if (moby_is_wrench(a)) moby_anim_blend(a, 11, 2, 11); }
        goto finish;
    case 0x64: case 0x65:
        hero.state_type = 24; hero.no_firing = 1;
        clear_moby_transform_history((void *)&hero.unk_1B74[364]); hero_fire_stop();
        if (animate) hero_anim_set(hero_l30_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
finish:
    if (was_gliding && !hero.item_select_blocked) hero.restore_item_0 = 1;
    if (wasFlag && !hero.was_flag) hero.restore_item_0 = 1;
    if (hero.prev_state_type == 0x1A && hero.state_type != hero.prev_state_type && hero.saved_item_1) hero.restore_item_0 = 1;
    if (hero.gravity_boots_on == 0 && hero.item_slots[1].item == 0xD && hero.saved_item_1) hero.restore_item_1 = 1;
    if ((u32)(hero.state_type - 13) > 2 && (hero.state != 6 || hero.prev_state != 0x24) &&
        hero.item_slots[1].item == 0xE && hero.saved_item_1) hero.restore_item_1 = 1;
    if (hero.state_type == 20) { hero_fire_stop(); hero.no_firing = 1; }
    if ((!hero_hand_blocks_firing() || hero.state_type == 18) &&
        (hero.water_height < camera_transform_vidcomic.z || hero.state_type == 0)) camera_transform_vidcomic.unk_450 = 0;
    if (hero.state_type != hero.prev_state_type) hero_sounds_stop();
    hero.state_timer = 0;
    hero.substate_frames = 0;
    if (hero.state_type != hero.prev_state_type) hero.state_type_frames = 0;
    hero.anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L30_004CF4B0 */

/* localdecomp:start func_L30_004D4690 */
extern s32 hero_change_state_vidcomic(s32, s32);
extern u8 hero_body_kind[];

/* Puts the hero back into the idle state of the body he is in: 0 for Ratchet, 63 for Clank, 81
   for the disguise, 154 for body 5 (probably the vid-comic Qwark). The state is entered with
   mode 2 when the flag is set, otherwise 1. */
void hero_change_to_idle_vidcomic(s32 flag) {
    s32 mode = 1;
    if (flag != 0) {
        mode = 2;
    }
    switch (hero_body_kind[0]) {
    case 0:
        hero_change_state_vidcomic(0, mode);
        break;
    case 3:
        hero_change_state_vidcomic(81, mode);
        break;
    case 1:
        hero_change_state_vidcomic(63, mode);
        break;
    case 5:
        hero_change_state_vidcomic(154, mode);
        break;
    }
}
/* localdecomp:end func_L30_004D4690 */
