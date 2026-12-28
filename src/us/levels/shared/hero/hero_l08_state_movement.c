#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/hero_types.h"

typedef struct {
    /* 0x000 */ u8 unk_00[0x18];
    /* 0x018 */ f32 move_angle;
    /* 0x01C */ u8 unk_1C[0x364];
    /* 0x380 */ vu0_q unk_380;
} CameraMoveBasis;

/* localdecomp:start func_L08_004CEAF0 */
#include "vu0.h"


extern struct Hero hero_us;
extern char hero_intended_velocity_us[];
extern char flip_speed_us[];
extern s32 D_L08_001D673C_004CEAF0;
extern f32 D_L08_001DBCD8_004CEAF0;

extern CameraMoveBasis D_L08_001E1D40_004CEAF0;

extern void hero_stick_move(s32, f32);
extern void hero_velocity_steer_us(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn_us(void);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_set_up_component(void *, void *, f32);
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

/*
 * Sets the hero's speed, heading and turning for the frame according to his state, with special
 * handling for the flip (0xB) and a general stick-driven case that slows him when no other state
 * applies.
 */
void hero_l08_state_movement_us(void) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    vu0_v4 v40;
    f32 a50;
    f32 a54;
    s32 state = hero_us.state;

    if (state == 0xA2) {
        hero_stick_move(0, 0.16166668f);
        hero_us.move_angle = hero_us.rot.z;
        hero_velocity_steer_us(0.019444445f);
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.move_impulse;
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x10) {
        if (hero_us.state_timer >= 55) {
            approach_float_us(&hero_us.air_gravity, 0.0069444445f, 0.0019444445f);
        }
        if (hero_us.state_timer < 55) {
            hero_us.speed_target = hero_us.speed_target2;
        } else {
            hero_us.speed_target = 0.058333337f;
        }
        hero_approach_speed(0.012222223f, 0.0125f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((struct Hero *)hero_intended_velocity_us)->unk_C4);
    } else if (state == 0x1B) {
        f32 d;

        if (hero_us.state_timer >= 41) {
            hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(860.0f) * NTSC_FRAME_TIME);
            hero_velocity_steer_us(0.0055555557f);
        }
        d = hero_us.anim_frame;
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.0022222223f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.033333335f, 0.0022222223f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero_us.jump_forward_step;
        v0.z = vec3_dot_us(&hero_us.intended_vel, &hero_us.unk_20);
        vec_rotate_by_matrix_us(&hero_us.intended_vel, &v0, &hero_us);
    } else if (state == 0x48) {
        f32 d;

        d = hero_us.anim_frame;
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                approach_float_us(&hero_us.jump_forward_step, 0.0f, 0.0022222223f);
            } else {
                approach_float_us(&hero_us.jump_forward_step, 0.020833334f, 0.0022222223f);
            }
        }
        v0.y = 0.0f;
        v0.x = hero_us.jump_forward_step;
        v0.z = vec3_dot_us(&hero_us.intended_vel, &hero_us.unk_20);
        vec_rotate_by_matrix_us(&hero_us.intended_vel, &v0, &hero_us);
    } else if (state == 0xB) {
        s32 blocked;

        if (hero_us.lockon_strafing != 0
            || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn_us();
        } else {
            hero_us.move_angle = hero_us.flip_yaw;
            *(vu0_q *)&hero_us.move_dir = *(vu0_q *)&hero_us.flip_facing_vec;
            hero_turn_towards(0, 0.04f, 0.2f, DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.flip_direction != 3) {
            hero_us.speed = hero_us.flip_target_speed;
        } else {
            hero_us.speed = 0.0f;
        }
        blocked = 0;
        if (D_L08_001D673C_004CEAF0 == 0 && hero_us.ground_clearance < 3.0f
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
                f32 k = hero_us.stick_mag * 0.09166667f;
                if (k < 0.033333335f) {
                    k = 0.033333335f;
                }
                approach_float_us(&hero_us.flip_drift_speed, k, 0.0130555555f);
                hero_us.speed = hero_us.speed_own_b;
            }
        } else if (hero_us.past_jump_apex != 0 && hero_us.frames_to_land < 12) {
            approach_float_us(&hero_us.flip_drift_speed, 0.0f, 0.0022222223f);
        } else if (blocked == 0) {
            approach_float_us((f32 *)flip_speed_us, 0.07f, 0.0022222223f);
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
        *(vu0_q *)&hero_us.move_dir = *(vu0_q *)&hero_us.wall_jump_normal;
        if (hero_us.state_timer >= 10) {
            hero_turn_towards(-1, 0.042f, 0.2f, DEG_TO_RAD(680.0f) * NTSC_FRAME_TIME);
        }
        if (hero_us.state_timer >= 9) {
            if (hero_us.gravity_boots_on == 0) {
                hero_us.intended_vel.x = fast_cos_us(hero_us.move_angle) * 0.08166667f;
                hero_us.intended_vel.y = fast_sin_us(hero_us.move_angle) * 0.08166667f;
            } else {
                    hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, 0.0f);
                vec_set_length_us(&v0, target, 0.08166667f);
                vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v0);
            }
        }
        hero_us.speed = hero_us.speed_own_b;
    } else if (state == 0x86 && D_L08_001D673C_004CEAF0 == 0) {
        hero_turn_towards(0, 0.04f, 0.2f, hero_us.jump_air_turn_cap);
        hero_us.speed = 0.0f;
    } else {
        f32 speed;

        {
        f32 a;

        *(vu0_q *)&v0 = ((HeroStateWords *)((struct Hero *)((s8 *)&hero_us)))->q[0x190 / 16];
        a = hero_us.move_angle;

        if (hero_us.lockon_strafing != 0
            || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.move_angle = D_L08_001E1D40_004CEAF0.move_angle;
            *(vu0_q *)&hero_us.move_dir = D_L08_001E1D40_004CEAF0.unk_380;
        }
        hero_turn_towards(0, 0.04f, 0.2f, hero_us.jump_air_turn_cap);
        if (hero_us.lockon_strafing != 0
            || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.lockon_strafe_heading = a;
            *(vu0_q *)&hero_us.lockon_strafe_heading_vec = *(vu0_q *)&v0;
            hero_us.move_angle = a;
            *(vu0_q *)&hero_us.move_dir = *(vu0_q *)&v0;
        }
        }
        hero_push_decay(0.7f, 0.0f);
        *(vu0_q *)&hero_us.momentum = *(vu0_q *)&hero_us.move_impulse;
        speed = 0.0055555557f;
        if (hero_us.speed_target < D_L08_001DBCD8_004CEAF0 * NTSC_FRAME_TIME * 0.2f) {
            if (hero_us.state_type == 2) {
                f32 rate;

                rate = hero_us.fall_stickless_decel;
                a54 = hero_frame_length_xy(&hero_us.intended_vel);
                approach_float_us(&a54, 0.0f, rate);
                hero_frame_set_length_xy(&hero_us.intended_vel, &hero_us.intended_vel, a54);
                return;
            }
            if (hero_us.on_no_walk_moby != 0) {
                speed = 0.0030555557f;
            } else if (hero_us.jump_blocked_ahead != 0) {
                speed = 0.00055555557f;
            } else {
                speed = 0.0022222223f;
            }
        }
        hero_velocity_steer_us(speed);
    }
}
/* localdecomp:end func_L08_004CEAF0 */
