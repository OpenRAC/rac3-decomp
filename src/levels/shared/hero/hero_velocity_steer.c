#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"

/* localdecomp:start func_L04_00500298 */
#include "vu0.h"


__asm__(".extern D_001A4BE0, 16");
extern struct Hero hero;
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 vec_length_xy(void *);
extern void set_vector_length_xy(void *, void *, f32);
extern f32 hero_forward_dot(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);

/* Steers the hero's velocity toward his goal speed and direction, changing it by at most amount
   per frame, with up to three times that when reversing. Handles normal and tilted gravity
   separately. */
void hero_velocity_steer(f32 max_change) {
    vu0_v4 goal;
    vu0_v4 tmp;
    vu0_v4 current;
    f32 angle;
    f32 speed;
    f32 turn_boost;
    f32 goal_len;
    f32 current_len;

    switch (hero.gravity_mode) {
    case 0:
        angle = hero.move_angle;
        speed = hero.speed_target;
        if (hero.state_type == 4 && hero.jump_blocked_ahead != 0 && hero.wall_hit != 0) {
            speed = 0.100000009f;
        }
        if (hero.on_no_walk_moby != 0 && hero.state == 14 && 0.0200000014f < speed) {
            speed = 0.0200000014f;
        }
        goal.x = fast_cos(angle) * speed;
        goal.y = fast_sin(angle) * speed;
        goal.z = hero.intended_vel.z;
        turn_boost = -(hero.intended_vel.x * goal.x + hero.intended_vel.y * goal.y);
        goal_len = vec_length_xy(&goal);
        current_len = vec_length_xy(&hero.intended_vel);
        if (goal_len == 0.0f || current_len == 0.0f) {
            turn_boost = 0.0f;
        } else {
            turn_boost /= goal_len;
            turn_boost /= current_len;
        }
        if (hero.state == 0xB0) {
            turn_boost += 0.5f;
        } else {
            turn_boost += 1.0f;
            turn_boost *= 1.5f;
        }
        if (3.0f < turn_boost) {
            turn_boost = 3.0f;
        }
        if (turn_boost < 1.0f) {
            turn_boost = 1.0f;
        }
        vec_sub_ab(&goal, &goal, &hero.intended_vel);
        max_change *= turn_boost;
        if (max_change < vec_length_xy(&goal)) {
            set_vector_length_xy(&goal, &goal, max_change);
        }
        vec_add_ab(&hero.intended_vel, &hero.intended_vel, &goal);
        *(vu0_q *)&tmp = *(vu0_q *)&hero.move_impulse;
        hero.speed = hero.forward_speed - hero_forward_dot(&tmp);
        if (hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.speed = hero.speed_own_b;
        }
        break;
    case 1:
    case 2:
        *(vu0_q *)&tmp = *(vu0_q *)&hero.move_dir;
        speed = hero.speed_target;
        hero_set_up_component(&goal, &tmp, 0.0f);
        vec_set_length(&goal, &goal, speed);
        hero_set_up_component(&current, &hero.intended_vel, 0.0f);
        turn_boost = -vec3_dot(&current, &goal);
        goal_len = hero_frame_length_xy(&goal);
        current_len = hero_frame_length_xy(&hero.intended_vel);
        if (goal_len == 0.0f || current_len == 0.0f) {
            turn_boost = 0.0f;
        } else {
            turn_boost /= goal_len;
            turn_boost /= current_len;
        }
        turn_boost += 1.0f;
        turn_boost *= 1.5f;
        if (3.0f < turn_boost) {
            turn_boost = 3.0f;
        }
        if (turn_boost < 1.0f) {
            turn_boost = 1.0f;
        }
        vec_sub_ab(&goal, &goal, &hero.intended_vel);
        hero_set_up_component(&goal, &goal, 0.0f);
        max_change *= turn_boost;
        if (max_change < hero_frame_length_xy(&goal)) {
            hero_frame_set_length_xy(&goal, &goal, max_change);
        }
        vec_add_ab(&hero.intended_vel, &hero.intended_vel, &goal);
        hero.speed = hero.forward_speed;
        if (hero.lockon_strafing != 0 || (hero.look_cam_mode == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.speed = hero.speed_own_b;
        }
        break;
    default:
        return;
    }
}
/* localdecomp:end func_L04_00500298 */
