#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
/* localdecomp:start func_L04_004FC178 */
#include "vu0.h"


__asm__(".extern D_001A4BE0, 16");
extern struct Hero hero_us;
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern f32 vec_length_xy_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern f32 hero_forward_dot(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

/* Steers the hero's velocity toward his goal speed and direction, changing it by at most amount
   per frame, with up to three times that when reversing. Handles normal and tilted gravity
   separately. */
void hero_velocity_steer_us(f32 amount) {
    vu0_v4 v;
    vu0_v4 tmp;
    vu0_v4 v2;
    f32 angle;
    f32 speed;
    f32 dot;
    f32 l1;
    f32 l2;

    switch (hero_us.gravity_mode) {
    case 0:
        angle = hero_us.move_angle;
        speed = hero_us.speed_target;
        if (hero_us.state_type == 4 && hero_us.jump_blocked_ahead != 0 && hero_us.wall_hit != 0) {
            speed = 0.0833333358f;
        }
        if (hero_us.on_no_walk_moby != 0 && hero_us.state == 14 && NTSC_FRAME_TIME < speed) {
            speed = NTSC_FRAME_TIME;
        }
        v.x = fast_cos_us(angle) * speed;
        v.y = fast_sin_us(angle) * speed;
        v.z = hero_us.intended_vel.z;
        dot = -(hero_us.intended_vel.x * v.x + hero_us.intended_vel.y * v.y);
        l1 = vec_length_xy_us(&v);
        l2 = vec_length_xy_us(&hero_us.intended_vel);
        if (l1 == 0.0f || l2 == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= l1;
            dot /= l2;
        }
        if (hero_us.state == 0xB0) {
            dot += 0.5f;
        } else {
            dot += 1.0f;
            dot *= 1.5f;
        }
        if (3.0f < dot) {
            dot = 3.0f;
        }
        if (dot < 1.0f) {
            dot = 1.0f;
        }
        vec_sub_ab(&v, &v, &hero_us.intended_vel);
        amount *= dot;
        if (amount < vec_length_xy_us(&v)) {
            set_vector_length_xy_us(&v, &v, amount);
        }
        vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v);
        *(vu0_q *)&tmp = *(vu0_q *)&hero_us.move_impulse;
        hero_us.speed = hero_us.forward_speed - hero_forward_dot(&tmp);
        if (hero_us.lockon_strafing != 0 || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.speed = hero_us.speed_own_b;
        }
        break;
    case 1:
    case 2:
        *(vu0_q *)&tmp = *(vu0_q *)&hero_us.move_dir;
        speed = hero_us.speed_target;
        hero_set_up_component(&v, &tmp, 0.0f);
        vec_set_length_us(&v, &v, speed);
        hero_set_up_component(&v2, &hero_us.intended_vel, 0.0f);
        dot = -vec3_dot_us(&v2, &v);
        l1 = hero_frame_length_xy(&v);
        l2 = hero_frame_length_xy(&hero_us.intended_vel);
        if (l1 == 0.0f || l2 == 0.0f) {
            dot = 0.0f;
        } else {
            dot /= l1;
            dot /= l2;
        }
        dot += 1.0f;
        dot *= 1.5f;
        if (3.0f < dot) {
            dot = 3.0f;
        }
        if (dot < 1.0f) {
            dot = 1.0f;
        }
        vec_sub_ab(&v, &v, &hero_us.intended_vel);
        hero_set_up_component(&v, &v, 0.0f);
        amount *= dot;
        if (amount < hero_frame_length_xy(&v)) {
            hero_frame_set_length_xy(&v, &v, amount);
        }
        vec_add_ab(&hero_us.intended_vel, &hero_us.intended_vel, &v);
        hero_us.speed = hero_us.forward_speed;
        if (hero_us.lockon_strafing != 0 || (hero_us.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_us.speed = hero_us.speed_own_b;
        }
        break;
    default:
        return;
    }
}
/* localdecomp:end func_L04_004FC178 */
