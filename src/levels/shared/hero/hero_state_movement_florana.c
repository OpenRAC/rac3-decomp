#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L02_004C7118 */
#include "vu0.h"


extern struct Hero hero;
extern char hero_intended_velocity[];
extern char flip_speed[];
extern s32 level_custom_gravity;
extern f32 D_L02_001DBCD8;

extern struct CameraTransform camera_transform_florana;

extern void hero_stick_move(s32, f32);
extern void hero_air_steer(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn(void);
extern void hero_vertical_probe_points(void *, void *, f32, f32, s32);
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
extern s32 collision_hit_material(void);

/* Steers the hero's velocity and turning for his current movement state: air control, gliding
   and the other special states each have their own limits; the default turns toward the stick
   and slows him by ground type and slope. */
void hero_state_movement_florana(void) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    f32 yaw;
    f32 flat_speed;
    s32 state = hero.state;

    if (state == 0xA2) {
        hero_stick_move(0, 0.194f);
        hero.move_angle = hero.rot.z;
        hero_air_steer(0.028f);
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
        f32 height;

        if (hero.state_timer >= 34) {
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_air_steer(0.008f);
        }
        height = hero.anim_frame;
        if (13.0f <= height && height <= 30.0f) {
            if (height > 27.0f) {
                approach_float(&hero.jump_forward_step, 0.0f, 0.0032000002f);
            } else {
                approach_float(&hero.jump_forward_step, 0.040000003f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero.jump_forward_step;
        v0.z = vec3_dot(&hero.intended_vel, &hero.unk_10[16]);
        vec_rotate_by_matrix(&hero.intended_vel, &v0, &hero);
    } else if (state == 0xB) {
        s32 blocked;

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
        blocked = 0;
        if (level_custom_gravity == 0 && hero.ground_clearance < 3.0f
            && hero.state_timer >= 12) {
            set_vector_length_xy(&v0, &hero.vel, 0.57f);
            vec_add_ab(&v0, &v0, &hero.pos);
            v0.z = hero.last_ground.z;
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (coll_line(&v10, &v20, 2, 0, 0) == 0) {
                set_vector_length_xy(&v0, &hero.vel, 5.5f);
                vec_add_ab(&v0, &v0, &hero.pos);
                v0.z = hero.last_ground.z;
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (coll_line(&v30, &v40, 2, 0, 0) == 0) {
                    hero.flip_drift_speed = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (hero.is_strafe_flip != 0) {
            if (blocked == 0) {
                f32 k = hero.stick_mag * 0.11000001f;
                if (k < 0.040000003f) {
                    k = 0.040000003f;
                }
                approach_float(&hero.flip_drift_speed, k, 0.018800002f);
                hero.speed = hero.speed_own_b;
            }
        } else if (hero.past_jump_apex != 0 && hero.frames_to_land < 10) {
            approach_float(&hero.flip_drift_speed, 0.0f, 0.0032000002f);
        } else if (blocked == 0) {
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
            f32 s = hero.flip_target_speed
                  * fast_sin(angle_between(hero.flip_yaw, hero.flip_drift_yaw));
            hero.intended_vel.x += fast_cos(hero.flip_yaw) * s;
            hero.intended_vel.y += fast_sin(hero.flip_yaw) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero.momentum = *(vu0_q *)&hero.move_impulse;
    } else if (state == 0x11) {
        char *target = &hero.move_dir;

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
                vec_set_length(&v0, target, 0.09800001f);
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
            f32 r;

            yaw = hero.rot.z;
            hero.turn_left = angle_spring(&yaw, hero.move_angle, &hero.yaw_rate, 0.02592f, 0.28800002f, 0.14660767f, 0);
            r = angle_sub(yaw, hero.rot.z);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(vu0_v4 *)&hero.move_dir;
            a = hero.move_angle;

            if (hero.lockon_strafing != 0
                || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero.move_angle = camera_transform_florana.yaw;
                *(vu0_q *)&hero.move_dir = camera_transform_florana.vector;
            }
            hero_turn_towards(0, 0.057600003f, 0.28800002f, hero.jump_air_turn_cap);
            if (hero.lockon_strafing != 0
                || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero.lockon_strafe_heading = a;
                hero.lockon_strafe_heading_vec = v0;
                hero.move_angle = a;
                hero.move_dir = v0;
            }
        }
        accel = 0.008f;
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero.momentum = *(vu0_q *)&hero.move_impulse;
        if (hero.speed_target < D_L02_001DBCD8 * 0.020000001f * 0.2f) {
            if (hero.state_type == 2) {
                f32 rate;

                rate = hero.fall_stickless_decel;
                if (hero.strafe_flag_wade != 0) {
                    rate = 6.8e-05f;
                }
                flat_speed = hero_frame_length_xy(&hero.intended_vel);
                approach_float(&flat_speed, 0.0f, rate);
                hero_frame_set_length_xy(&hero.intended_vel, &hero.intended_vel, flat_speed);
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
        if (hero.strafe_flag_wade2 != 0 && hero.strafe_flag_wade != 0) {
            accel = 0.00020000001f;
            if (hero.stick_mag > 0.9f) {
                hero_vertical_probe_points(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += fast_cos(hero.move_angle) * 0.7f;
                v0.y += fast_sin(hero.move_angle) * 0.7f;
                v10.x += fast_cos(hero.move_angle) * 0.7f;
                v10.y += fast_sin(hero.move_angle) * 0.7f;
                if (coll_line(&v0, &v10, 2, 0, 0) != 0 && collision_hit_material() != 7) {
                    hero.speed_target = 0.10000001f;
                    accel = 0.004f;
                }
            }
            if (hero.state == 0xF) {
                accel = 0.0012f;
                hero_stick_move(0, 0.050000004f);
            }
            if (hero.ground_slope > 0.2617994f) {
                hero.speed_target = 0.0f;
                accel = hero.ground_slope * 0.0036000002f / 0.7853982f;
            }
        }
        hero_air_steer(accel);
    }
}
/* localdecomp:end func_L02_004C7118 */
