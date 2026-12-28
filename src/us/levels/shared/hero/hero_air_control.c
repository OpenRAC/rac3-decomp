#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/hero_types.h"
extern u8 hero_intended_velocity_us[];
extern void hero_offset_forward(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, void *);

/* localdecomp:start func_L01_004EDE80 */


#include "vu0.h"
extern struct Hero hero_us;


extern char flip_speed_us[];
extern s32 level_custom_gravity_us;
extern f32 hero_walk_speed_factor_us;

extern struct CameraTransform camera_transform_us;

extern void hero_stick_move(s32, f32);
extern void hero_air_steer_us(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn_us(void);
extern void func_L01_004EB918_004EDE80(void *, void *, f32, f32, s32);
extern void hero_set_up_component(void *, void *, f32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 angle_between_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 angle_spring(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub_us(f32, f32);
extern s32 collision_hit_material_us(void);

/* Air control of the jumping states after push-off: turns the hero and steers his horizontal
   velocity, with special handling for some states, among them a long jump that slows when there
   is no ground ahead. */
void hero_air_control_us(void) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    f32 a50;
    f32 a54;
    s32 state = hero_us.state;

    if (state == 0xA2) {
        hero_stick_move(0, 0.161666676f);
        hero_us.move_angle = hero_us.rot.z;
        hero_air_steer_us(0.0194444451f);
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        hero_us.momentum = hero_us.move_impulse;
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x10) {
        if (hero_us.state_timer >= 55) {
            approach_float_us(&hero_us.air_gravity, 0.0069444445f, 0.00194444449f);
        }
        if (hero_us.state_timer < 55) {
            hero_us.speed_target = hero_us.speed_target2;
        } else {
            hero_us.speed_target = 0.0583333373f;
        }
        hero_approach_speed(0.012222223f, 0.0125000002f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((f32 *)(hero_intended_velocity_us))[0x31]);
    } else if (state == 0x1B) {
        f32 d;

        if (hero_us.state_timer >= 41) {
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
            hero_air_steer_us(0.00555555569f);
        }
        d = hero_us.anim_frame;
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.00222222228f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.0333333351f, 0.00222222228f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero_us.jump_forward_step;
        v0.z = vec3_dot_us(&hero_us.intended_vel, &hero_us.unk_10[16]);
        vec_rotate_by_matrix_us(&hero_us.intended_vel, &v0, &hero_us);
    } else if (state == 0x48) {
        f32 d;

        d = hero_us.anim_frame;
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.00222222228f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.020833334f, 0.00222222228f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero_us.jump_forward_step;
        v0.z = vec3_dot_us(&hero_us.intended_vel, &hero_us.unk_10[16]);
        vec_rotate_by_matrix_us(&hero_us.intended_vel, &v0, &hero_us);
    } else if (state == 0xB) {
        s32 blocked;

        if (hero_us.lockon_strafing != 0
            || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn_us();
        } else {
            hero_us.move_angle = hero_us.flip_yaw;
            hero_us.move_dir = hero_us.flip_facing_vec;
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.flip_direction != 3) {
            hero_us.speed = hero_us.flip_target_speed;
        } else {
            hero_us.speed = 0.0f;
        }
        blocked = 0;
        if (level_custom_gravity_us == 0 && hero_us.ground_clearance < 3.0f
            && hero_us.state_timer >= 14) {
            set_vector_length_xy_us(&v0, &hero_us.vel, 0.57f);
            vec_add_ab(&v0, &v0, &hero_us.pos);
            v0.z = hero_us.last_ground.z;
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (coll_line_us(&v10, &v20, 2, 0, 0) == 0) {
                set_vector_length_xy_us(&v0, &hero_us.vel, 5.5f);
                vec_add_ab(&v0, &v0, &hero_us.pos);
                v0.z = hero_us.last_ground.z;
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (coll_line_us(&v30, &v40, 2, 0, 0) == 0) {
                    hero_us.flip_drift_speed = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (hero_us.is_strafe_flip != 0) {
            if (blocked == 0) {
                f32 k = hero_us.stick_mag * 0.0916666687f;
                if (k < 0.0333333351f) {
                    k = 0.0333333351f;
                }
                approach_float_us(&hero_us.flip_drift_speed, k, 0.0130555555f);
                hero_us.speed = hero_us.speed_own_b;
            }
        } else if (hero_us.past_jump_apex != 0 && hero_us.frames_to_land < 12) {
            approach_float_us(&hero_us.flip_drift_speed, 0.0f, 0.00222222228f);
        } else if (blocked == 0) {
            approach_float_us((f32 *)flip_speed_us, 0.0700000003f, 0.00222222228f);
        }
        if (hero_us.gravity_mode == 0) {
            hero_us.intended_vel.x = fast_cos_us(hero_us.flip_drift_yaw) * hero_us.flip_drift_speed;
            hero_us.intended_vel.y = fast_sin_us(hero_us.flip_drift_yaw) * hero_us.flip_drift_speed;
        } else {
            hero_frame_set_length_xy(&v0, &hero_us.flip_move_dir, hero_us.flip_drift_speed);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
            vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v0);
        }
        if (hero_us.gravity_mode == 0 && hero_us.is_strafe_flip == 0) {
            f32 s = hero_us.flip_target_speed
                  * fast_sin_us(angle_between_us(hero_us.flip_yaw, hero_us.flip_drift_yaw));
            hero_us.intended_vel.x += fast_cos_us(hero_us.flip_yaw) * s;
            hero_us.intended_vel.y += fast_sin_us(hero_us.flip_yaw) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.move_impulse;
    } else if (state == 0x11) {
        char *target = &hero_us.move_dir;

        hero_us.move_angle = hero_us.wall_jump_normal.w;
        hero_us.move_dir = hero_us.wall_jump_normal;
        if (hero_us.state_timer >= 10) {
            hero_turn_towards(-1, 0.0419999994f, 0.200000003f, DEG_TO_RAD(680.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.state_timer >= 9) {
            if (hero_us.gravity_boots_on == 0) {
                hero_us.intended_vel.x = fast_cos_us(hero_us.move_angle) * 0.0816666707f;
                hero_us.intended_vel.y = fast_sin_us(hero_us.move_angle) * 0.0816666707f;
            } else {
                    hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
                vec_set_length_us(&v0, target, 0.0816666707f);
                vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v0);
            }
        }
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x86 && level_custom_gravity_us == 0) {
        hero_turn_towards(0, 0.0399999991f, 0.200000003f, hero_us.jump_air_turn_cap);
        hero_us.speed = 0.0f;
    } else {
        f32 speed;

        if (hero_us.state == 0x2C) {
            f32 r;

            a50 = hero_us.rot.z;
            hero_us.turn_left = angle_spring(&a50, hero_us.move_angle, &hero_us.yaw_rate, 0.0179999992f, 0.200000003f, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
            r = angle_sub_us(a50, hero_us.rot.z);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(vu0_v4 *)&hero_us.move_dir;
            a = hero_us.move_angle;

            if (hero_us.lockon_strafing != 0
                || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero_us.move_angle = camera_transform_us.yaw;
                *(vu0_q *)&hero_us.move_dir = camera_transform_us.vector;
            }
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, hero_us.jump_air_turn_cap);
            if (hero_us.lockon_strafing != 0
                || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero_us.lockon_strafe_heading = a;
                hero_us.lockon_strafe_heading_vec = v0;
                hero_us.move_angle = a;
                hero_us.move_dir = v0;
            }
        }
        speed = 0.00555555569f;
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.move_impulse;
        if (hero_us.speed_target < hero_walk_speed_factor_us * NTSC_FRAME_TIME * 0.2f) {
            if (hero_us.state_type == 2) {
                f32 rate;

                rate = hero_us.fall_stickless_decel;
                if (hero_us.strafe_flag_wade != 0) {
                    rate = 4.72222237e-05f;
                }
                a54 = hero_frame_length_xy(&hero_us.intended_vel);
                approach_float_us(&a54, 0.0f, rate);
                hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, a54);
                return;
            }
            if (hero_us.on_no_walk_moby != 0) {
                speed = 0.00305555575f;
            } else if (hero_us.jump_blocked_ahead != 0) {
                speed = 0.000555555569f;
            } else {
                speed = 0.00222222228f;
            }
        }
        if (hero_us.strafe_flag_wade2 != 0 && hero_us.strafe_flag_wade != 0) {
            speed = 0.000138888892f;
            if (hero_us.stick_mag > 0.9f) {
                func_L01_004EB918_004EDE80(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += fast_cos_us(hero_us.move_angle) * 0.7f;
                v0.y += fast_sin_us(hero_us.move_angle) * 0.7f;
                v10.x += fast_cos_us(hero_us.move_angle) * 0.7f;
                v10.y += fast_sin_us(hero_us.move_angle) * 0.7f;
                if (coll_line_us(&v0, &v10, 2, 0, 0) != 0 && collision_hit_material_us() != 7) {
                    hero_us.speed_target = 0.0833333358f;
                    speed = 0.00277777785f;
                }
            }
            if (hero_us.state == 0xF) {
                speed = 0.000833333354f;
                hero_stick_move(0, 0.0416666679f);
            }
            if (hero_us.ground_slope > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
                hero_us.speed_target = 0.0f;
                speed = hero_us.ground_slope * 0.00249999994f / DEG_TO_RAD(45.0f);
            }
        }
        hero_air_steer_us(speed);
    }
}
/* localdecomp:end func_L01_004EDE80 */
