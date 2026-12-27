#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L04_00500CF8 */


extern struct Hero hero;
extern char hero_intended_velocity[];
extern char flip_speed[];
extern s32 level_custom_gravity;
extern f32 D_L04_001DBC98;

extern struct CameraTransform camera_transform_marcadia;

extern void hero_stick_move(s32, f32);
extern void hero_velocity_steer(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn(void);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void set_vector_length_xy(void *, void *, f32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 approach_float(f32 *, f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec3_dot(void *, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 angle_between(f32, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 angle_spring(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub(f32, f32);

/* Sets the hero's speed, heading and turning for the frame according to his state, with special
   handling for the flip (state 0xB) and a general stick-driven case that slows him when no other
   state applies. */
void hero_state_movement(void) {
    vu0_v4 v0;
    vu0_v4 near_top;
    vu0_v4 near_bottom;
    vu0_v4 far_top;
    vu0_v4 far_bottom;
    f32 a50;
    f32 level_speed;
    s32 state = hero.state;

    if (state == 0xA2) {
        hero_stick_move(0, 0.194f);
        hero.move_angle = hero.rot.z;
        hero_velocity_steer(0.028f);
        hero.speed = hero.speed_own_b;
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        hero.momentum = hero.move_impulse;
        hero.speed = hero.speed_own_b;
    } else if (state == 0x10) {
        if (hero.state_timer >= 46) {
            approach_float(&hero.air_gravity, 0.010000001f, 0.0028000001f);
        }
        if (hero.state_timer < 46) {
            hero.speed_target = hero.speed_target2;
        } else {
            hero.speed_target = 0.07000001f;
        }
        hero_approach_speed(0.0176f, 0.018000001f);
        hero_frame_set_length_xy(hero_intended_velocity, hero_intended_velocity, 0.0f);
        hero_offset_forward(hero_intended_velocity, hero_intended_velocity, ((f32 *)(hero_intended_velocity))[0x31]);
    } else if (state == 0x1B) {
        f32 anim_frame;

        if (hero.state_timer >= 34) {
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_velocity_steer(0.008f);
        }
        anim_frame = hero.anim_frame;
        if (13.0f <= anim_frame && anim_frame <= 30.0f) {
            if (anim_frame > 27.0f) {
                approach_float(&hero.jump_forward_step, 0.0f, 0.0032000002f);
            } else {
                approach_float(&hero.jump_forward_step, 0.040000003f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero.jump_forward_step;
        v0.z = vec3_dot(&hero.intended_vel, &hero.unk_10[16]);
        vec_rotate_by_matrix(&hero.intended_vel, &v0, &hero);
    } else if (state == 0x48) {
        f32 anim_frame;

        anim_frame = hero.anim_frame;
        if (5.0f <= anim_frame && anim_frame <= 18.0f) {
            if (anim_frame > 15.0f) {
                approach_float(&hero.jump_forward_step, 0.0f, 0.0032000002f);
            } else {
                approach_float(&hero.jump_forward_step, 0.025000002f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero.jump_forward_step;
        v0.z = vec3_dot(&hero.intended_vel, &hero.unk_10[16]);
        vec_rotate_by_matrix(&hero.intended_vel, &v0, &hero);
    } else if (state == 0xB) {
        s32 no_floor;

        if (hero.lockon_strafing != 0
            || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn();
        } else {
            hero.move_angle = hero.flip_yaw;
            hero.move_dir = hero.flip_facing_vec;
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (hero.flip_direction != 3) {
            hero.speed = hero.flip_target_speed;
        } else {
            hero.speed = 0.0f;
        }
        no_floor = 0;
        if (level_custom_gravity == 0 && hero.ground_clearance < 3.0f
            && hero.state_timer >= 12) {
            /* Looks for floor a short and a long way ahead; with neither, the flip gets no
               forward speed. */
            set_vector_length_xy(&v0, &hero.vel, 0.57f);
            vec_add_ab(&v0, &v0, &hero.pos);
            v0.z = hero.last_ground.z;
            near_top = v0;
            near_bottom = v0;
            near_top.z += 2.0f;
            near_bottom.z -= 3.0f;
            if (coll_line(&near_top, &near_bottom, 2, 0, 0) == 0) {
                set_vector_length_xy(&v0, &hero.vel, 5.5f);
                vec_add_ab(&v0, &v0, &hero.pos);
                v0.z = hero.last_ground.z;
                far_top = v0;
                far_bottom = v0;
                far_top.z += 2.0f;
                far_bottom.z -= 3.0f;
                if (coll_line(&far_top, &far_bottom, 2, 0, 0) == 0) {
                    hero.flip_drift_speed = 0.0f;
                    no_floor = 1;
                }
            }
        }
        if (hero.is_strafe_flip != 0) {
            if (no_floor == 0) {
                f32 flip_target = hero.stick_mag * 0.11000001f;
                if (flip_target < 0.040000003f) {
                    flip_target = 0.040000003f;
                }
                approach_float(&hero.flip_drift_speed, flip_target, 0.018800002f);
                hero.speed = hero.speed_own_b;
            }
        } else if (hero.past_jump_apex != 0 && hero.frames_to_land < 10) {
            approach_float(&hero.flip_drift_speed, 0.0f, 0.0032000002f);
        } else if (no_floor == 0) {
            approach_float((f32 *)flip_speed, 0.084f, 0.0032000002f);
        }
        if (hero.gravity_mode == 0) {
            hero.intended_vel.x = fast_cos(hero.flip_drift_yaw) * hero.flip_drift_speed;
            hero.intended_vel.y = fast_sin(hero.flip_drift_yaw) * hero.flip_drift_speed;
        } else {
            hero_frame_set_length_xy(&v0, &hero.flip_move_dir, hero.flip_drift_speed);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, 0.0f);
            vec_add_ab(&hero.intended_vel, &hero.intended_vel, &v0);
        }
        if (hero.gravity_mode == 0 && hero.is_strafe_flip == 0) {
            f32 side_speed = hero.flip_target_speed
                  * fast_sin(angle_between(hero.flip_yaw, hero.flip_drift_yaw));
            hero.intended_vel.x += fast_cos(hero.flip_yaw) * side_speed;
            hero.intended_vel.y += fast_sin(hero.flip_yaw) * side_speed;
        }
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero.momentum = *(vu0_q *)&hero.move_impulse;
    } else if (state == 0x11) {
        char *move_dir = &hero.move_dir;

        hero.move_angle = hero.wall_jump_normal.w;
        hero.move_dir = hero.wall_jump_normal;
        if (hero.state_timer >= 8) {
            hero_turn_towards(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (hero.state_timer >= 7) {
            if (hero.gravity_boots_on == 0) {
                hero.intended_vel.x = fast_cos(hero.move_angle) * 0.09800001f;
                hero.intended_vel.y = fast_sin(hero.move_angle) * 0.09800001f;
            } else {
                    hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, 0.0f);
                vec_set_length(&v0, move_dir, 0.09800001f);
                vec_add_ab(&hero.intended_vel, &hero.intended_vel, &v0);
            }
        }
        hero.speed = hero.speed_own_b;
    } else if (state == 0x86 && level_custom_gravity == 0) {
        hero_turn_towards(0, 0.057600003f, 0.28800002f, hero.jump_air_turn_cap);
        hero.speed = 0.0f;
    } else {
        f32 accel;

        if (hero.state == 0x2C) {
            f32 yaw;
            f32 turn_left;

            yaw = hero.rot.z;
            hero.turn_left = angle_spring(&yaw, hero.move_angle, &hero.yaw_rate, 0.02592f, 0.28800002f, 0.14660767f, 0);
            turn_left = angle_sub(yaw, hero.rot.z);
            hero_rotate_about_centre(0.0f, 0.0f, turn_left);
        } else {
        f32 move_yaw;

        v0 = hero.move_dir;
        move_yaw = hero.move_angle;

        if (hero.lockon_strafing != 0
            || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.move_angle = camera_transform_marcadia.yaw;
            *(vu0_q *)&hero.move_dir = camera_transform_marcadia.vector;
        }
        hero_turn_towards(0, 0.057600003f, 0.28800002f, hero.jump_air_turn_cap);
        if (hero.lockon_strafing != 0
            || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.lockon_strafe_heading = move_yaw;
            hero.lockon_strafe_heading_vec = v0;
            hero.move_angle = move_yaw;
            hero.move_dir = v0;
        }
        }
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero.momentum = *(vu0_q *)&hero.move_impulse;
        accel = 0.008f;
        if (hero.speed_target < D_L04_001DBC98 * 0.020000001f * 0.2f) {
            if (hero.state_type == 2) {
                f32 decel;

                decel = hero.fall_stickless_decel;
                level_speed = hero_frame_length_xy(&hero.intended_vel);
                approach_float(&level_speed, 0.0f, decel);
                hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, level_speed);
                return;
            }
            if (hero.on_no_walk_moby != 0) {
                accel = 0.0044f;
            } else if (hero.jump_blocked_ahead != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        hero_velocity_steer(accel);
    }
}
/* localdecomp:end func_L04_00500CF8 */
