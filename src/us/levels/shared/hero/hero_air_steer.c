#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);

/* localdecomp:start func_L01_004ED448 */
#include "vu0.h"
extern struct Hero D_001A4BE0_004ED448;
extern vu0_v4 D_001A4CD0_004ED448;
extern vu0_q D_001A4D70_004ED448;

typedef struct {
    /* 0x000 */ u8 pad_00[0x50];
    /* 0x050 */ vu0_q unk_50;
    /* 0x060 */ u8 pad_60[0x890];
    /* 0x8F0 */ vu0_q unk_8F0;
} HeroAirSteerVelocity;

/* Steers the horizontal intended velocity toward the stick direction times the target speed, by
   at most accel scaled up to 3 times when turning against the current velocity, then sets the
   ground speed. Gravity modes 1 and 2 do the same in the hero's own frame. */
void hero_air_steer_us(f32 delta) {
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern f32 vec_length_xy_us(void *);
    extern void set_vector_length_xy_us(void *, void *, f32);
    extern f32 hero_forward_dot(vu0_q *);
    extern void hero_set_up_component(void *, void *, f32);
    extern void vec_set_length_us(void *, void *, f32);
    extern f32 vec3_dot_us(void *, void *);
    extern f32 hero_frame_length_xy(void *);
    extern void hero_frame_set_length_xy(void *, void *, f32);
    extern s32 pad_pressed_within(s32, s32, s32, s32);
    vu0_v4 v;
    vu0_v4 saved;
    vu0_v4 projected;
    vu0_v4 *velocity;
    vu0_q *target;
    struct Hero *tail;
    f32 angle, speed, dot, a, b;
    s32 locked;
    switch (D_001A4BE0_004ED448.gravity_mode) {
    case 0:
        angle = D_001A4BE0_004ED448.move_angle;
        speed = D_001A4BE0_004ED448.speed_target;
        if (D_001A4BE0_004ED448.state_type == 4 && D_001A4BE0_004ED448.jump_blocked_ahead != 0 && D_001A4BE0_004ED448.wall_hit != 0) speed = 0.083333336f;
        if (D_001A4BE0_004ED448.on_no_walk_moby != 0 && D_001A4BE0_004ED448.state == 14 && speed > 0.0166666675f) speed = 0.0166666675f;
        v.x = fast_cos_us(angle) * speed;
        v.y = fast_sin_us(angle) * speed;
        v.z = D_001A4BE0_004ED448.intended_vel.z;
        dot = -(D_001A4BE0_004ED448.intended_vel.x * v.x + D_001A4BE0_004ED448.intended_vel.y * v.y);
        a = vec_length_xy_us(&v);
        b = vec_length_xy_us(&D_001A4BE0_004ED448.intended_vel);
        if (a == 0.0f || b == 0.0f) dot = 0.0f;
        else { dot /= a; dot /= b; }
        if (D_001A4BE0_004ED448.state == 176) dot += 0.5f;
        else { dot += 1.0f; dot *= 1.5f; }
        if (dot > 3.0f) dot = 3.0f;
        if (dot < 1.0f) dot = 1.0f;
        velocity = &D_001A4CD0_004ED448;
        vec_sub_ab(&v, &v, &D_001A4CD0_004ED448);
        delta *= dot;
        if (delta < vec_length_xy_us(&v)) set_vector_length_xy_us(&v, &v, delta);
        vec_add_ab(velocity, velocity, &v);
        ((HeroAirSteerVelocity *)velocity)->unk_50 = *(vu0_q *)velocity;
        *(vu0_q *)&saved = ((HeroAirSteerVelocity *)velocity)->unk_8F0;
        tail = (struct Hero *)((u8 *)velocity - 0xF0);
        b = hero_forward_dot((vu0_q *)&saved);
        locked = tail->lockon_strafing;
        tail->speed = tail->forward_speed - b;
        break;
    case 1:
    case 2:
        target = &D_001A4D70_004ED448;
        *(vu0_q *)&saved = *target;
        speed = *(f32 *)&((struct Moby *)target)->state;
        hero_set_up_component(&v, &saved, 0.0f);
        target = (vu0_q *)((u8 *)target - 0xA0);
        vec_set_length_us(&v, &v, speed);
        hero_set_up_component(&projected, target, 0.0f);
        dot = -vec3_dot_us(&projected, &v);
        a = hero_frame_length_xy(&v);
        b = hero_frame_length_xy(target);
        if (a == 0.0f || b == 0.0f) dot = 0.0f;
        else { dot /= a; dot /= b; }
        dot += 1.0f;
        dot *= 1.5f;
        if (dot > 3.0f) dot = 3.0f;
        if (dot < 1.0f) dot = 1.0f;
        vec_sub_ab(&v, &v, &D_001A4CD0_004ED448);
        hero_set_up_component(&v, &v, 0.0f);
        delta *= dot;
        if (delta < hero_frame_length_xy(&v)) hero_frame_set_length_xy(&v, &v, delta);
        vec_add_ab(&D_001A4CD0_004ED448, &D_001A4CD0_004ED448, &v);
        tail = (struct Hero *)((u8 *)&D_001A4CD0_004ED448 - 0xF0);
        locked = tail->lockon_strafing;
        tail->speed = tail->forward_speed;
        break;
    default:
        return;
    }
    if (locked != 0 || (tail->look_cam_mode == 1 && pad_pressed_within(40, 2, 0, 0) != 0)) tail->speed = tail->speed_own_b;
}
/* localdecomp:end func_L01_004ED448 */
