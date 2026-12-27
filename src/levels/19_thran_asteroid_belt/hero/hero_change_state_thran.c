#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/19_thran_asteroid_belt/hero/hero_change_state_thran.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/thran_asteroid_belt_records.h"
#include "structs/globals_hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L19_004F32A0 */
/*
 * The root's C with this level's data, callee names and jump-table order, corrected case by case
 * against retail. Build needs, as the root: "-mvu0-use-vf0-vf2 ... @ps2as" on this file, its
 * config/levels/divs_nops.txt row, include/vu0.h (vec_add_ab, qzero, fabs_asm) and the two .data
 * core externs (docs/GLOBALS.md). Corrected from retail: 0x82 calls `hero_guise_end` first (0.07,
 * animation 0x63 at 10.0), 0x30's 0xB20 clear and (0x51, 12.0), a b[0x25E4] == 1 branch in the
 * falling state, no 0x6B animation test, 0x7F stores to ptr[0x2FE] directly, and the remaining
 * animation numbers and frame counts.
 */
#include "vu0.h"


typedef vu0_q HeroVecQword;

extern s32 moby_play_sound(s32, s32, u8 *);
extern void fill_words(unsigned int *, unsigned int, int);
extern s32 hero_attack_table[][11];
extern f32 D_L19_002F8D60[][25];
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
extern int rumble_start_id(unsigned int, int);
extern void hero_guise_end(void);
extern void initialize_moby_transform_history(void *, char *);
extern void moby_trail_add(MobyTrail *, int, int, float);
extern void clear_moby_transform_history(void *);
extern void hero_change_to_idle(int);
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
extern void hero_damage(int);
extern void hero_footstep_sound(int, int, int, int);
extern void hero_sounds_stop(void);
extern void hero_water_splash(int, int, int);
extern void hero_fire_layers_resume(int, int);
extern void hero_stick_move(int, f32);
extern void hero_auto_aim(f32, f32, f32);
extern s32 ammo_get(s32);
extern int hero_skid_exit(void);
extern void hero_anim_set(int, int, f32);
extern s32 hero_idle_sequence(int);
extern s32 play_time_ticks;
extern u32 level_current;
extern struct UsageRecords usage_records[];
extern s32 hero_can_change_state(s32, s32);
extern void hero_state_history_push(void);
extern void rumble_stop_all(s32);
extern struct GameCameras game_cameras;


extern struct Hero hero;
extern f32 hero_jump_height_level0, hero_jump_max_height_level0, hero_jump_gravity_level0, hero_state_86_jump_height, hero_state_86_jump_gravity;
__asm__(".extern D_L19_001DBC30, 4");
__asm__(".extern D_L19_001DBC34, 4");
__asm__(".extern D_L19_001DBC38, 4");
__asm__(".extern D_L19_001DBC68, 4");
__asm__(".extern D_L19_001DBC6C, 4");
extern u8 hero_jump_sequences_by_frame[8];
__asm__(".extern D_L19_001DBD78, 8");
extern u8 D_L19_001DBD98[8];
__asm__(".extern D_L19_001DBD98, 8");
extern s32 D_L19_001D6780;
__asm__(".extern D_L19_001D6780, 4");
extern u8 camera_setting __attribute__((section(".data")));
extern s32 display_is_50hz __attribute__((section(".data")));
extern u8 level_current_b[] __attribute__((section(".sdata")));
extern void pad_history_clear(s32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 D_L19_001DD91C;
extern void ammo_use(s32, s32);
extern void whip_throw(void);
extern void wrench_throw(void);
extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
extern f32 D_L19_001DBCCC;
__asm__(".extern D_L19_001DBCCC, 4");
extern s32 hero_was_in_state_within(s32, s32);
extern s32 hero_idle_start_frames[2];
__asm__(".extern D_L19_001DBD70, 8");
extern s32 hero_low_health(void);
extern void fps_cam_init(void *, vu0_v4 *, f32, u8 *, f32);
extern void fps_cam_reset(void *, vu0_v4 *, f32, f32);


extern u8 player_bolts[];
/*
 * Changes the player's action, initializes its movement parameters and selects animation. The
 * root's last fixes carry over (`hero_yaw_back` takes one argument; the 7-group's parameter-block
 * order; the head's zero stores before f[0x135]; 0x11's 7.0 limit as a local).
 */
s32 hero_change_state_thran(s32 action, s32 animate) {
    f32 dir[4];
    f32 pos[4];
    struct Moby *ratchet_moby;
    u8 *damage_hurt; struct Moby *damage_knock, *damage_state_16, *damage_state_91, *damage_launch;
    s32 old_substate;
    u8 wasGliding;
    u8 footstep_sound_set;
    s32 start_keyframe, combo_step, anim_frame;
    f32 turn_angle;
    u32 combo_item;
    u32 throw_item;
    s32 combo_blend;
    s32 throw_blend;
    s32 blend_frames_15;
    s32 blend_frames_88;
    s32 blend_frames, splash_drops, idle_blend, walk_sequence, walk_sequence_67, selected_52;
    u32 idle_sequence, current_sequence, current_sequence_67, jump_sequence, animation_43, animation_53;
    f32 frames;
    f32 knock_yaw;
    f32 turn_back_angle, walk_frame, walk_frame_67, value_37;
    u8 old_flag_25e7;
    if (!hero_can_change_state(action, animate)) return 0;
    ratchet_moby = hero.body_moby;
    hero_state_history_push();
    old_substate = hero.substate;
    wasGliding = hero.item_select_blocked;
    old_flag_25e7 = hero.was_flag;
    /* In the hero block: i[0x971] is the state, i[0x972] its substate and i[0x973] the state
       type; i[0x974] and i[0x975] are the previous state and state type. */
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
    /* Each case sets the state type and, when animate is non-zero, starts the state's sequence
       (hero_anim_set: sequence, start keyframe, blend ticks). */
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
        if (hero.body_kind) { hero_change_to_idle(0); return 1; }
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (hero.strafe_flag_wade && vec_length_xy(&hero.momentum) > 0.010000001f) { hero_change_state_thran(0x2e, 1); return 0; }
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_thran(0x7b, 1); return 0; }
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x68:
        hero.state_type = 0;
        qzero(&hero.momentum);
        hero.camera_request = 0;
        hero_scale_velocity(0.0f);
        hero.blink_delay_range = 0x68;
        if (!animate) goto finish;
        if (hero_idle_sequence(0) == 0x4a) hero_anim_set(hero_idle_sequence(0), 0, 15.0f); else hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    case 0x3d:
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f);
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
        idle_sequence = hero_idle_sequence(1);
        if (hero.body_moby->cur_seq == idle_sequence || !animate) goto finish;
        hero_anim_set(idle_sequence, 0, 15.0f); goto finish;
    case 0x2f:
        hero.state_type = 8; (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.vel); hero.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); hero.idle_anim_delay = 6;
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
        hero_stick_move(0, 1.0f);
        turn_back_angle = angle_between(hero.rot.z, hero.move_angle);
        if (turn_back_angle > 1.5707964f &&
            (hero.prev_state_type == 0x4 || hero.prev_state == 0x3 || hero.prev_state2 == 0x3)) hero.speed = 0;
        hero.blink_delay_range = 0x68;
        if (hero.on_no_jump_ground) {
            if (hero.frames_off_any == 0 || hero.ground_clearance < 0.3f) { hero_change_state_thran(0x7b, 1); return 0; }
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
        idle_blend = 7;
        if (hero_low_health()) idle_blend = 10;
        if (hero.prev_state2 == 0x22 || hero.prev_state == 0x22) idle_blend = 12;
        if (hero.prev_state2 == 0x88 || hero.prev_state == 0x88) idle_blend = 12;
        if (hero.prev_state == 0x13) idle_blend = 11;
        if (hero.prev_state2 == 0x6 || hero.prev_state2 == 0x2c) idle_blend = 15;
        if (hero.prev_state_type2 == 0x4 && hero.landed_frames > 4) idle_blend = 11;
        hero_anim_set(hero.substate + 3, hero_idle_start_frames[hero.substate], (f32)idle_blend); goto finish;
    case 0x80: {
        s32 blend_ticks;
        hero.state_type = 28; hero.blink_delay_range = 0x68; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel); hero.camera_request = 0;
        hero.unk_984 = 0;
        if (hero.item_slots[1].item != 0x1d) { hero.saved_item_1 = hero.item_slots[1].item; hero.pending_item_1 = 0x1d; }
        blend_ticks = -2;
        if (!animate) goto finish;
        hero_anim_set(0x69, 0, blend_ticks); goto finish; }
    case 0x66:
        hero.state_type = 1; hero.camera_request = 0; hero.speed = vec_length_xy((&hero.resolved_velocity));
        hero.no_firing = 1;
        if (!hero.body_kind) hero_fire_stop();
        if (!animate) goto finish;
        if (hero.body_kind == 3) { hero_anim_set(5, 0, 7.0f); goto finish; }
        if (hero.body_kind == 1) { hero_anim_set(0x19, 0, 7.0f); goto finish; }
        if (hero.body_kind != 0) goto finish;
        hero_anim_set(hero.substate + 3, hero_idle_start_frames[hero.substate], 7.0f); goto finish;
    case 0x30:
        hero.state_type = 16; hero.camera_request = 3; hero.item_select_blocked = 1;
        fill_words((unsigned int *)(&hero.move_angle2), 0, 0x20);
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.vel);
        if (!animate) goto finish;
        hero_anim_set(0x51, 0, 12.0f); goto finish;
    case 0x3:
        hero.state_type = 1; hero.camera_request = 0;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (hero.strafe_flag_wade) { hero_change_state_thran(0x2e, 1); return 0; }
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_thran(0x7b, 1); return 0; }
        if (hero_skid_exit()) return 0;
        if (hero_idle_sequence(0) == 0x4a) {
            if (!animate) goto finish;
            if (hero_change_state_thran(0x0, 0)) hero_anim_set(hero_idle_sequence(0), 0, 15.0f);
            return 0;
        }
        if (!animate) goto finish;
        current_sequence = ratchet_moby->prev_seq;
        {
            walk_frame = hero.anim_frame; walk_sequence = 6;
            if (hero_sequence_passthrough(current_sequence) == 4 && walk_frame > 3.0f && walk_frame < 16.0f) walk_sequence = 5;
            hero_anim_set(walk_sequence, 4, 7.0f);
            goto finish;
        }
    case 0x67:
        hero.state_type = 1; hero.camera_request = 0;
        hero.speed = hero_frame_length_xy((char *)&hero.resolved_velocity); (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        if (!animate) goto finish;
        current_sequence_67 = ratchet_moby->prev_seq; {
            walk_frame_67 = hero.anim_frame; walk_sequence_67 = 6;
            if (hero_sequence_passthrough(current_sequence_67) == 4 && walk_frame_67 > 3.0f && walk_frame_67 < 16.0f) walk_sequence_67 = 5;
            hero_anim_set(walk_sequence_67, 4, 7.0f);
            goto finish;
        }
    case 0x4:
        hero.state_type = 12; hero.camera_request = 0;
        hero.speed = vec_length_xy((&hero.resolved_velocity));
        if (hero.speed > 0.14000002f) hero.speed = 0.14000002f;
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_thran(0x7b, 1); return 0; }
        hero.blink_delay_range = 0x68;
        (*(vu0_q *)&hero.momentum = *(vu0_q *)&hero.resolved_velocity);
        vec_clamp_length((float *)&hero.momentum, 0.14000002f);
        if (hero.forward_speed > 0.07000001f) hero_play_sound(9, 0);
        if (animate) {
            if (hero.body_moby->prev_seq == hero_idle_sequence(0)) hero_anim_set(13, 2, 7.0f);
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
        struct HeroChangeStateTargetVars3 *target_pvars; f32 t;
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
        s32 spline_segment;
        f32 spline_param;
        f32 spline_start_param;
        hero.state_type = 15; hero.camera_request = 3; hero.blink_delay_range = 0x68; hero.delta = 1; hero.grind_yaw_offset = -1.5707964f; hero.rail_off_frames = 0; hero.grind_high_frames = 0; hero.grind_anim_variant = 0;
        if (hero.prev_state_type != 0xf) { *(s32 *)&hero.grind_slope_term = 0; hero.grind_pose = -1; hero.grind_base_speed = 0.0f; }
        spline_start_param = hero.rail_segment_distance; *(s32 *)&hero.unk_650 = 0; hero.unk_654 = 0; hero.unk_65E = 0; hero.unk_624 = 0; hero.rail_gap_ahead = 0; hero.grind_auto_a = 0; hero.grind_auto_b = 0; spline_segment = hero.rail_segment; spline_param = spline_start_param;
        spline_advance(hero.rail_spline, pos, &spline_segment, &spline_param, hero.rail_spline_loops, 1.0f);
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
        s32 spline_segment;
        f32 spline_param;
        f32 spline_start_param;
        hero.state_type = 26; hero.camera_request = 3; hero.item_select_blocked = 1; hero.blink_delay_range = 0x68; hero.zipline_end_frames = 0; *(s32 *)&hero.zip_hand_dist = 0;
        spline_start_param = hero.zip_position; spline_segment = hero.zip_segment; spline_param = spline_start_param;
        spline_advance(hero.zip_spline, pos, &spline_segment, &spline_param, hero.zip_rail_flags, 1.0f);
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
        s32 blend_ticks = -2;
        hero.state_type = 5; hero.blink_delay_range = 0x68; hero.camera_request = 0;
        if (hero.speed_own_a > 0.09f) hero_scale_velocity(0.09f / hero.speed_own_a);
        *(s32 *)&hero.sink_override = 0; (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.vel);
        if (!animate) goto finish;
        hero_anim_set(0x13, 0, blend_ticks); goto finish; }
    case 0x7: case 0x9: case 0xa: case 0xb: case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x1b: case 0x28: case 0x29: case 0x38: case 0x45: case 0x48: case 0x54: case 0x5f: case 0x69: case 0x6b: case 0x73: case 0x86: case 0xa2: case 0xa7: case 0xac:
        if (hero.state != 0x86 && hero.ground_moby &&
            (hero.ground_moby->oclass == 0x9B9 || hero.ground_moby->oclass == 0xF05)) {
            hero_change_state_thran(0x86, 1); return 0;
        }
        if (hero.on_no_jump_ground && hero.stuck_frames < 12) {
            if (hero.frames_off_any == 0 || hero.ground_clearance < 1.0f) { hero_change_state_thran(0x7b, 1); return 0; }
        }
        if (hero.state != 0x73 && hero.gravity_boots_on == 1 && action != 0xe &&
            action != 0x38 && !D_L19_001D6780) { hero_change_state_thran(0x73, 1); return 0; }
        if (hero.prev_state == 0x11 && !hero.unk_285E) hero.unk_285F++;
        else hero.unk_285F = 0;
        if (hero.unk_212) {
            hero.state = hero.prev_state; hero.substate = old_substate; hero.state_timer = hero.prev_state_timer;
            return 0;
        }
        hero.state_type = 4;
        if ((u32)(action - 0x28) < 2) hero.camera_request = 3; else hero.camera_request = 0x50;
        if (hero.state == 0x7 || hero.state == 0xf || hero.state == 0xd ||
            (hero.state == 0xb && hero.prev_state_type != 0x4) || hero.state == 0x69) {
            footstep_sound_set = hero.ground_sound_class;
            hero_footstep_sound(footstep_sound_set, 0, 0, 30);
            hero_footstep_sound(footstep_sound_set, 1, 0, 30);
        }
        (*(vu0_q *)&hero.intended_vel = *(vu0_q *)&hero.resolved_velocity);
        if (hero.state != 0x12 && hero.in_puddle && hero.pos.z < hero.water_height + 0.5f)
            hero_water_splash(3, 0x10, 0);
        /* Jump states: reset the jump parameters to defaults, then override them per state
           below. */
        hero.smoothed_ground_z = hero.pos.z; hero.air_gravity = 0.011880001f; hero.velocity_key = -1; hero.jump_air_accel = 0.008f; hero.past_jump_apex = 0; hero.landed_frames = 0; *(u32 *)&hero.jump_pending = 0; *(u32 *)&hero.jump_given = 0; hero.velocity_keys_active = 0; hero.jump_air_decel = 0.0044f; hero.fall_start_distance = 2.5f; hero.strafe_flag_wade2 = hero.strafe_flag_wade; hero.jump_max_frames = 0x43; hero.jump_blocked_ahead = 0; hero.jump_allows_items = 0; hero.can_chain_flip = 0; hero.can_double_jump = 0; hero.fall_delay_frames = 0x3a; hero.glide_min_frames = 0; hero.jump_anim_retime_scale = 0.5f; hero.jump_air_max = 0.12340001f; hero.jump_air_turn_cap = 0.30019665f; hero.jump_max_fall = 1.0000001f; hero.jump_apex_gravity = 0.0f; hero.unk_46F[0] = 0; hero.unk_285C = 0;
        if (hero.state == 0x7 || hero.state == 0x69) {
            hero.jump_height = 1.42f; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f; hero.jump_land_frame = 30.0f;
            hero.jump_land_key = 12.0f; hero.jump_max_height = 2.7f; hero.jump_min_height = 1.42f; hero.jump_up_frames = 14; hero.jump_push_frames = 1;
            hero.jump_allows_items = 1; hero.can_chain_flip = 1; hero.can_double_jump = 1;
            if (level_current == 0) {
                hero.jump_min_height = hero_jump_height_level0; hero.glide_min_frames = 0x8e; hero.fall_delay_frames = 0x8e; hero.jump_max_height = hero_jump_max_height_level0;
                hero.jump_height = hero_jump_height_level0; hero.air_gravity = hero_jump_gravity_level0 * 0.00040000002f; hero.camera_request = 0;
            }
            hero.jump_apex_gravity = hero.air_gravity * 1.17f;
        }
        else if (hero.state == 0x86) {
            hero.jump_height = hero_state_86_jump_height; hero.jump_push_frames = 1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 18.0f;
            hero.jump_land_frame = 30.0f; hero.jump_land_key = 12.0f; hero.jump_max_height = hero_state_86_jump_height + 0.5f;
            hero.jump_min_height = hero_state_86_jump_height; hero.jump_up_frames = 14; hero.jump_max_frames = 333; hero.fall_start_distance = 300.0f;
            hero.air_gravity = hero_state_86_jump_gravity * 0.00040000002f; hero.glide_min_frames = 1000; hero.fall_delay_frames = 1000;
            hero.jump_air_max = 0.14000002f;
            if (camera_setting != 2) {
                initialize_moby_transform_history(hero.body_moby, (char *)&hero.unk_1B74[28]);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 70, 2, 0.0f);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 35, 4, 0.0f);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 17, 6, 0.0f);
            }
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
                    if (hero.body_moby->pclass->sequences[88]) hero_change_state_thran(0x7e, 1);
                    else hero_change_state_thran(0x39, 1);
                    return 0;
                }
            } else hero.sink_jump_count = 0;
            hero.fall_delay_frames = 125; hero.air_gravity = 0.006f; hero.foot_smoke_timer = 4; hero.foot_spark_timer = 3;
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
                hero.jump_min_height = hero_jump_height_level0; hero.glide_min_frames = 0x8e; hero.fall_delay_frames = 0x8e; hero.jump_max_height = hero_jump_max_height_level0;
                hero.jump_height = hero_jump_height_level0; hero.air_gravity = hero_jump_gravity_level0 * 0.00040000002f;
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
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 40, 2, 0.0f);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 20, 4, 0.0f);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 10, 6, 0.0f);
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
                f32 speed_limit = 7.0f, w = hero.unk_2860;
                hero.boost_jump_speed = 0.09800001f; hero.jump_max_height = 3.35f; hero.jump_min_height = 3.3f;
                if (w > speed_limit) {
                    f32 t = (w - speed_limit) / 4.2f;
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
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 40, 3, 0.0f);
                moby_trail_add((MobyTrail *)&hero.unk_1B74[28], 20, 5, 0.0f);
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
            hero.velocity_keys = D_L19_001DBD98;
            hero.can_chain_flip = 1;

        }
        else if (hero.state == 0xe) {
            f32 ground_distance = hero.ground_clearance, v = 0.7f;
            if (ground_distance < 2.0f) v = (2.5f - ground_distance) * 0.5f + v;
            hero.jump_height = v; hero.jump_push_frames = -1; hero.jump_capsule_bottom = 0.6f; hero.jump_peak_frame = 32.0f; hero.jump_land_frame = 43.0f; hero.jump_land_key = 19.0f; hero.jump_max_height = v + 0.05f; hero.jump_min_height = v; hero.jump_up_frames = 12; hero.jump_anim_retime_scale = 1.0f; hero.jump_air_max = 0.095000006f; hero.glide_min_frames = 0x19;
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
                hero_stick_move(0, hero.speed_target);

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
        else if (hero.state == 0x38) hero_anim_set(0x3e, 0, 3.0f);
        else if (hero.state == 0x28) hero_anim_set(0x48, 4, 4.0f);
        else if (hero.state == 0x29) {
            s32 turn_sequence = 0x1e;
            if (angle_between(hero.rot.z, fast_atan2(hero.rail_point.x - hero.prev_rail_point.x, hero.rail_point.y - hero.prev_rail_point.y)) > 1.5707964f) turn_sequence = 0x1f;
            hero_anim_set(turn_sequence, 0, 4.0f);
        }
        else if (hero.state == 0x9) {
            anim_frame = (s32)hero.anim_frame;
            jump_sequence = 8;
            if (hero_sequence_passthrough(ratchet_moby->prev_seq) == 4) jump_sequence = hero_jump_sequences_by_frame[anim_frame];
            hero_anim_set(jump_sequence, 0, 4.0f);
        }
        else if (hero.state == 0x45) hero_anim_set(0x16, 5, 4.0f);
        else if (hero.state == 0x54) hero_anim_set(3, 5, 2.0f);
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
            hero.state = hero.prev_state; hero.substate = old_substate; hero.state_timer = hero.prev_state_timer;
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
                throw_blend = hero.prev_state == 0xb && hero.prev_state_timer < 35 ? 14 : 9;
                ammo_use(-1, 1);
                D_L19_001DD91C = 1;
                hero_anim_set(0x28, 4, (f32)throw_blend);
                throw_item = hero_item_moby_in_slot(0);
                if (moby_is_wrench((u8 *)throw_item)) moby_anim_blend((u8 *)throw_item, 10, 4, throw_blend + 2);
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
                blend_frames_15 = hero.body_moby->cur_seq == 0x1A ? 2 : 4;
                if (hero.prev_state == 0x1) blend_frames_15 = 14;
                hero_anim_set(0x1A, 0, (f32)blend_frames_15); hero_queue_sequence(6, 21);
            }
            goto finish;
        case 0x88:
            hero.attack_record = 3;
            if (animate) {
                blend_frames_88 = hero.body_moby->cur_seq == 0x1A ? 2 : 8;
                if (hero.prev_state == 0x1) blend_frames_88 = 14;
                hero_anim_set(0x1A, 0, (f32)blend_frames_88);
            }
            goto finish;
        case 0x13:
        {
        s32 *combo_row = hero_attack_table[hero.attack_record];
        hero.remembered_gun = 0; combo_step = 0;
        if ((hero.prev_state == 0x13 && (f32)combo_row[2] > hero.anim_frame) ||
            (hero.prev_state2 == 0x13 && hero.state_timer + hero.prev_state_timer < 22)) combo_step = (combo_row[1] + 1) % 3;
        }
        hero.attack_record = combo_step;
        hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
        if (animate) {
            start_keyframe = 0;
            if (combo_step == 0) { ammo_use(-1, 1); combo_blend = 4; D_L19_001DD91C = 1; }
            else if (combo_step == 1) { ammo_use(-1, 1); start_keyframe = 2; D_L19_001DD91C = 1; combo_blend = 6; }
            else { ammo_use(-1, 1); start_keyframe = 4; D_L19_001DD91C = 1; combo_blend = 6; }
            if (hero.heading_locked && combo_step < 2) {
                if (hero.gravity_mode) turn_angle = hero_frame_yaw((&hero.attack_dir), 0);
                else turn_angle = angle_between(hero.attack_target_yaw, hero.rot.z);
                combo_blend += (s32)(turn_angle * 1.5f);
            }
            start_keyframe /= 2;
            hero_anim_set(combo_step + 0x17, start_keyframe, (f32)combo_blend);
            combo_item = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)combo_item)) moby_anim_blend_flags((u8 *)combo_item, combo_step + 3, start_keyframe, combo_blend, 0x10);
        }
        goto finish;
        case 0x4d: {
            s32 combo_step_4d;
            struct HeroChangeStateComboRow4d2 *combo_row_4d = hero_attack_table[hero.attack_record];
            combo_step_4d = 0;
            if ((hero.prev_state_type == 0x6 || (hero.prev_state_type2 == 0x6 && (u32)(hero.body_moby->cur_seq - 15) < 2)) &&
                combo_row_4d->unk_00 == 0 && (f32)combo_row_4d->unk_08 > hero.anim_frame) combo_step_4d = (combo_row_4d->unk_04 + 1) % 2;
            hero.attack_record = combo_step_4d + 7;
            hero_auto_aim(5.0f, 0.7853982f, 0.7853982f);
            if (animate) hero_anim_set(combo_step_4d + 0xF, 2, 3.0f);
            goto finish; }
        case 0x22:
            if (animate) hero_anim_set(0x29, 7, 7.0f);
            goto finish;
        }
        goto finish;
    case 0x72:
        hero.state_type = 6; hero.wrench_hit_latch = 0;
        if (hero.prev_state == 0x72) hero.attack_record = hero_attack_table[hero.attack_record][1] == 0 ? 6 : 5;
        else hero.attack_record = 5;
        {
            s32 combo_step_72 = hero_attack_table[hero.attack_record][1];
            s32 keyframe_72;
            u32 item_moby;
            if (!animate) goto finish;
            keyframe_72 = combo_step_72 == 0;
            hero_anim_set(combo_step_72 + 0x17, keyframe_72, 4.0f);
            item_moby = hero_item_moby_in_slot(0);
            if (moby_is_wrench((u8 *)item_moby)) moby_anim_blend((u8 *)item_moby, combo_step_72 + 0xC, keyframe_72, 4);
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
        damage_state_16 = damage_queue_get(hero.body_moby, 1, 0);
        if (damage_state_16) hero_damage((s32)(damage_state_16->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x10, 3, -3.0f);
        hero.body_moby->anim_time = D_L19_002F8D60[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x91:
        hero.state_type = 7; hero.camera_request = 0; hero_scale_velocity(0.5f);
        hero.no_firing = 1; rumble_start_id(18, 0);
        damage_state_91 = damage_queue_get(hero.body_moby, 8, 0);
        if (damage_state_91) hero_damage((s32)(damage_state_91->scale));
        else hero_damage(1);
        hero.invulnerable_frames = 64;
        if (!animate) goto finish;
        hero_anim_set(0x74, 1, -3.0f);
        hero.body_moby->anim_time = D_L19_002F8D60[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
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
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_thran(0x4e, 1); return 0; }
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 7.0f); goto finish;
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
        if (hero.health <= 0) { hero_change_state_thran(0x43, 1); rumble_start_id(18, 0); return 0; }
        rumble_start_id(18, 0);
        hero.invulnerable_frames = 0x2a;
        if (!animate) goto finish;
        hero_anim_set(6, 3, -3.0f);
        hero.body_moby->anim_time = D_L19_002F8D60[hero.anim_blend_curve][hero.anim_blend_step++];
        goto finish;
    case 0x40:
        if (hero.on_no_jump_ground && hero.frames_off_any == 0) { hero_change_state_thran(0x4e, 1); return 0; }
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
        hero.body_moby->anim_time = D_L19_002F8D60[hero.anim_blend_curve][hero.anim_blend_step++];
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
            hero.body_moby->hit = 255; hero_change_state_thran(0x16, 1); hero.unk_1F4 = 0x7d; hero.no_grab_timer = 0x3a;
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
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x1d:
        hero.camera_request = 0x51; hero.state_type = 0;
        if (hero_sequence_passthrough(hero.body_moby->prev_seq) == hero_idle_sequence(0)) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 4.0f); goto finish;
    case 0x1e:
        hero.state_type = 9; hero.camera_request = 0;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x74:
        hero.state_type = 9; hero.no_firing = 1; hero.camera_request = 0;
        hero_fire_stop();
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, 8.0f); goto finish;
    case 0x31:
        hero.state_type = 9; hero.camera_request = 0; hero.item_select_blocked = 1;
        hero.tilt_disabled = 1; hero.no_firing = 1; clear_moby_transform_history((void *)&hero.unk_1B74[364]);
        if (!animate) goto finish;
        hero_anim_set(hero_idle_sequence(0), 0, -1.0f); goto finish;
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
        if (animate) hero_anim_set(hero_idle_sequence(0), 0, -1.0f);
        goto finish;
    default:
        goto finish;
    }
/* Shared exit: stops sounds and effects that depend on the old state type and restarts the state
   timers. */
finish:
    if (wasGliding && !hero.item_select_blocked) hero.restore_item_0 = 1;
    if (old_flag_25e7 && !hero.was_flag) hero.restore_item_0 = 1;
    if (hero.prev_state_type == 0x1A && hero.state_type != hero.prev_state_type && hero.saved_item_1) hero.restore_item_0 = 1;
    if (hero.gravity_boots_on == 0 && hero.item_slots[1].item == 0xD && hero.saved_item_1) hero.restore_item_1 = 1;
    if ((u32)(hero.state_type - 13) > 2 && (hero.state != 6 || hero.prev_state != 0x24) &&
        hero.item_slots[1].item == 0xE && hero.saved_item_1) hero.restore_item_1 = 1;
    if (hero.state_type == 20) { hero_fire_stop(); hero.no_firing = 1; }
    if ((!hero_hand_blocks_firing() || hero.state_type == 18) &&
        (hero.water_height < game_cameras.unk_08 || hero.state_type == 0)) game_cameras.unk_450 = 0;
    if (hero.state_type != hero.prev_state_type) hero_sounds_stop();
    hero.state_timer = 0;
    hero.substate_frames = 0;
    if (hero.state_type != hero.prev_state_type) hero.state_type_frames = 0;
    hero.anim_frames_played = 0;
    return 1;
}
/* localdecomp:end func_L19_004F32A0 */
