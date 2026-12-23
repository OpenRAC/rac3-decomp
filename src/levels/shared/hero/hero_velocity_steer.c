#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_00500298 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xF0];
    vu0_v4 intended_velocity;
    u8 pad100[0x74];
    f32 f174;
    f32 f178;
    u8 pad17C[0x14];
    vu0_v4 move_vector;
    f32 move_yaw;
    u8 pad1A4[0xC];
    f32 goal_speed;
    f32 f1B4;
    u8 pad1B8[0xEF];
    u8 f2A7;
    u8 pad2A8[0xC2];
    s16 f36A;
    u8 pad36C[0x188];
    s16 f4F4;
    u8 pad4F6[0x4EA];
    vu0_v4 f9E0;
    u8 pad9F0[0xA44];
    s16 f1434;
    u8 pad1436[0x27A];
    s32 f16B0;
    u8 pad16B4[0xF10];
    s32 state;
    u8 pad25C8[0x4];
    s32 f25CC;
    u8 pad25D0[0x24];
    u8 gravity_mode;
} HeroSteerFields;

__asm__(".extern D_001A4BE0, 16");
extern HeroSteerFields hero;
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
        angle = hero.move_yaw;
        speed = hero.goal_speed;
        if (hero.f25CC == 4 && hero.f4F4 != 0 && hero.f2A7 != 0) {
            speed = 0.100000009f;
        }
        if (hero.f36A != 0 && hero.state == 14 && 0.0200000014f < speed) {
            speed = 0.0200000014f;
        }
        goal.x = fast_cos(angle) * speed;
        goal.y = fast_sin(angle) * speed;
        goal.z = hero.intended_velocity.z;
        turn_boost = -(hero.intended_velocity.x * goal.x + hero.intended_velocity.y * goal.y);
        goal_len = vec_length_xy(&goal);
        current_len = vec_length_xy(&hero.intended_velocity);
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
        vec_sub_ab(&goal, &goal, &hero.intended_velocity);
        max_change *= turn_boost;
        if (max_change < vec_length_xy(&goal)) {
            set_vector_length_xy(&goal, &goal, max_change);
        }
        vec_add_ab(&hero.intended_velocity, &hero.intended_velocity, &goal);
        *(vu0_q *)&tmp = *(vu0_q *)&hero.f9E0;
        hero.f1B4 = hero.f178 - hero_forward_dot(&tmp);
        if (hero.f1434 != 0 || (hero.f16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.f1B4 = hero.f174;
        }
        break;
    case 1:
    case 2:
        *(vu0_q *)&tmp = *(vu0_q *)&hero.move_vector;
        speed = hero.goal_speed;
        hero_set_up_component(&goal, &tmp, 0.0f);
        vec_set_length(&goal, &goal, speed);
        hero_set_up_component(&current, &hero.intended_velocity, 0.0f);
        turn_boost = -vec3_dot(&current, &goal);
        goal_len = hero_frame_length_xy(&goal);
        current_len = hero_frame_length_xy(&hero.intended_velocity);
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
        vec_sub_ab(&goal, &goal, &hero.intended_velocity);
        hero_set_up_component(&goal, &goal, 0.0f);
        max_change *= turn_boost;
        if (max_change < hero_frame_length_xy(&goal)) {
            hero_frame_set_length_xy(&goal, &goal, max_change);
        }
        vec_add_ab(&hero.intended_velocity, &hero.intended_velocity, &goal);
        hero.f1B4 = hero.f178;
        if (hero.f1434 != 0 || (hero.f16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero.f1B4 = hero.f174;
        }
        break;
    default:
        return;
    }
}
/* localdecomp:end func_L04_00500298 */
