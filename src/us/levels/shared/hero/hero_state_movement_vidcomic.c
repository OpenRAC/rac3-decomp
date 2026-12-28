#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L30_004BC308 */
#include "vu0.h"


extern struct Hero hero_us;
extern char hero_intended_velocity_us[];
extern char flip_speed_us[];
extern s32 D_L30_001D673C_004BC308;
extern f32 D_L30_001DBCE8_004BC308;
typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ f32 move_angle;
    /* 0x01C */ u8 unk_1C[0x364];
    /* 0x380 */ vu0_q unk_380;
} VidcomicCameraTransform;
extern VidcomicCameraTransform D_L30_001E22C0_004BC308;

extern void hero_stick_move_vidcomic(s32, f32);
extern void hero_air_steer_us(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn_us(void);
extern void func_L01_004EB918_004BC308(void *, void *, f32, f32, s32);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void set_vector_length_xy_us(void *, void *, f32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 angle_between_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 angle_spring(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 angle_sub_us(f32, f32);
extern s32 collision_hit_material_us(void);

/* Computes the hero's velocity for his current state in the vid-comic levels: turning, speeding
   up and slowing down, with special handling for jumps, flips, strafing, wall jumps, ledge checks
   and sliding. */
void hero_state_movement_vidcomic_us(void) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    f32 a50;
    f32 a54;
    s32 state = hero_us.state;

    if (state == 0xA2) {
        hero_stick_move_vidcomic(0, 0.16166667640209198f);
        hero_us.move_angle = hero_us.rot.z;
        hero_air_steer_us(0.01944444514811039f);
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0xA7) {
        hero_stick_move_vidcomic(0, 0.15000000596046448f);
        if (hero_us.state_timer < 37) {
            hero_us.move_angle = hero_us.wall_normal.z;
        } else if (hero_us.stick_mag < 0.2f) {
            hero_us.move_angle = hero_us.rot.z;
        }
        if (hero_us.state_timer >= 10) {
            hero_us.speed_target = 0.21666668355464935f;
            hero_air_steer_us(0.07500000298023224f);
        } else {
            f32 k = 0.013888888992369175f;
            if (hero_us.stick_mag > 0.2f) {
                k = 0.04722222313284874f;
            }
            hero_air_steer_us(k);
        }
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        hero_us.momentum = hero_us.move_impulse;
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x10) {
        if (hero_us.state_timer >= 55) {
            approach_float_us(&hero_us.air_gravity, 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if (hero_us.state_timer < 55) {
            hero_us.speed_target = hero_us.speed_target2;
        } else {
            hero_us.speed_target = 0.05833333730697632f;
        }
        hero_approach_speed(0.012222222983837128f, 0.012500000186264515f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((f32 *)(hero_intended_velocity_us))[0x31]);
    } else if (state == 0x1B) {
        f32 d;

        if (hero_us.state_timer >= 41) {
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
            hero_air_steer_us(0.0055555556900799274f);
        }
        d = hero_us.anim_frame;
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.002222222276031971f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.03333333507180214f, 0.002222222276031971f);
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
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.002222222276031971f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.02083333395421505f, 0.002222222276031971f);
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
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.flip_direction != 3) {
            hero_us.speed = hero_us.flip_target_speed;
        } else {
            hero_us.speed = 0.0f;
        }
        blocked = 0;
        if (D_L30_001D673C_004BC308 == 0 && hero_us.ground_clearance < 3.0f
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
                f32 k = hero_us.stick_mag * 0.09166666865348816f;
                if (k < 0.03333333507180214f) {
                    k = 0.03333333507180214f;
                }
                approach_float_us(&hero_us.flip_drift_speed, k, 0.013055555522441864f);
                hero_us.speed = hero_us.speed_own_b;
            }
        } else if (hero_us.past_jump_apex != 0 && hero_us.frames_to_land < 12) {
            approach_float_us(&hero_us.flip_drift_speed, 0.0f, 0.002222222276031971f);
        } else if (blocked == 0) {
            approach_float_us((f32 *)flip_speed_us, 0.07000000029802322f, 0.002222222276031971f);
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
            hero_turn_towards(-1, 0.041999999433755875f, 0.20000000298023224f, DEG_TO_RAD(680.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.state_timer >= 9) {
            if (hero_us.gravity_boots_on == 0) {
                hero_us.intended_vel.x = fast_cos_us(hero_us.move_angle) * 0.08166667073965073f;
                hero_us.intended_vel.y = fast_sin_us(hero_us.move_angle) * 0.08166667073965073f;
            } else {
                    hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
                vec_set_length_us(&v0, target, 0.08166667073965073f);
                vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v0);
            }
        }
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x86 && D_L30_001D673C_004BC308 == 0) {
        hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, hero_us.jump_air_turn_cap);
        hero_us.speed = 0.0f;
    } else {
        f32 speed;

        if (hero_us.state == 0x2C) {
            f32 r;

            a50 = hero_us.rot.z;
            hero_us.turn_left = angle_spring(&a50, hero_us.move_angle, &hero_us.yaw_rate, 0.017999999225139618f, 0.20000000298023224f, DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME, 0);
            r = angle_sub_us(a50, hero_us.rot.z);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(vu0_v4 *)&hero_us.move_dir;
            a = hero_us.move_angle;

            if (hero_us.lockon_strafing != 0
                || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero_us.move_angle = D_L30_001E22C0_004BC308.move_angle;
                *(vu0_q *)&hero_us.move_dir = D_L30_001E22C0_004BC308.unk_380;
            }
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, hero_us.jump_air_turn_cap);
            if (hero_us.lockon_strafing != 0
                || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                hero_us.lockon_strafe_heading = a;
                hero_us.lockon_strafe_heading_vec = v0;
                hero_us.move_angle = a;
                hero_us.move_dir = v0;
            }
        }
        speed = 0.0055555556900799274f;
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.move_impulse;
        if (hero_us.speed_target < D_L30_001DBCE8_004BC308 * NTSC_FRAME_TIME * 0.2f) {
            if (hero_us.state_type == 2) {
                f32 rate;

                rate = hero_us.fall_stickless_decel;
                if (hero_us.strafe_flag_wade != 0) {
                    rate = 4.722222365671769e-05f;
                }
                a54 = hero_frame_length_xy(&hero_us.intended_vel);
                approach_float_us(&a54, 0.0f, rate);
                hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, a54);
                return;
            }
            if (hero_us.on_no_walk_moby != 0) {
                speed = 0.003055555745959282f;
            } else if (hero_us.jump_blocked_ahead != 0) {
                speed = 0.0005555555690079927f;
            } else {
                speed = 0.002222222276031971f;
            }
        }
        if (hero_us.strafe_flag_wade2 != 0 && hero_us.strafe_flag_wade != 0) {
            speed = 0.00013888889225199819f;
            if (hero_us.stick_mag > 0.9f) {
                func_L01_004EB918_004BC308(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += fast_cos_us(hero_us.move_angle) * 0.7f;
                v0.y += fast_sin_us(hero_us.move_angle) * 0.7f;
                v10.x += fast_cos_us(hero_us.move_angle) * 0.7f;
                v10.y += fast_sin_us(hero_us.move_angle) * 0.7f;
                if (coll_line_us(&v0, &v10, 2, 0, 0) != 0 && collision_hit_material_us() != 7) {
                    hero_us.speed_target = 0.0833333358168602f;
                    speed = 0.0027777778450399637f;
                }
            }
            if (hero_us.state == 0xF) {
                speed = 0.0008333333535119891f;
                hero_stick_move_vidcomic(0, 0.0416666679084301f);
            }
            if (hero_us.ground_slope > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
                hero_us.speed_target = 0.0f;
                speed = hero_us.ground_slope * 0.0024999999441206455f / DEG_TO_RAD(45.0f);
            }
        }
        hero_air_steer_us(speed);
    }
}
/* localdecomp:end func_L30_004BC308 */
