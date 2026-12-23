#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int u128_00500CF8 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_00500CF8 q[0x290]; } HeroRecordWords;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00500CF8;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_00500CF8 x380; } CameraHeadingView;

/* localdecomp:start func_L04_00500CF8 */


extern char hero[];
extern char hero_intended_velocity[];
extern char D_001A4D40[];
extern char flip_speed[];
extern s32 level_custom_gravity;
extern f32 D_L04_001DBC98;

extern CameraHeadingView camera_transform_marcadia;

extern void hero_stick_move(s32, f32);
extern void hero_velocity_steer(f32);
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

/* Sets the hero's speed, heading and turning for the frame according to his state, with special
   handling for the flip (state 0xB) and a general stick-driven case that slows him when no other
   state applies. */
void hero_state_movement(void) {
    V4_00500CF8 v0;
    V4_00500CF8 near_top;
    V4_00500CF8 near_bottom;
    V4_00500CF8 far_top;
    V4_00500CF8 far_bottom;
    f32 a50;
    f32 level_speed;
    s32 state = ((HeroRecordWords *)hero)->i[0x25C4 / 4];

    if (state == 0xA2) {
        hero_stick_move(0, 0.194f);
        ((HeroRecordWords *)hero)->f[0x1A0 / 4] = ((HeroRecordWords *)hero)->f[0x98 / 4];
        hero_velocity_steer(0.028f);
        ((HeroRecordWords *)hero)->f[0x1B4 / 4] = ((HeroRecordWords *)hero)->f[0x174 / 4];
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        ((HeroRecordWords *)hero)->q[0x160 / 16] = ((HeroRecordWords *)hero)->q[0x9E0 / 16];
        ((HeroRecordWords *)hero)->f[0x1B4 / 4] = ((HeroRecordWords *)hero)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((HeroRecordWords *)hero)->i[0x1B8 / 4] >= 46) {
            approach_float(&((HeroRecordWords *)hero)->f[0x4F0 / 4], 0.010000001f, 0.0028000001f);
        }
        if (((HeroRecordWords *)hero)->i[0x1B8 / 4] < 46) {
            ((HeroRecordWords *)hero)->f[0x1B0 / 4] = ((HeroRecordWords *)hero)->f[0x424 / 4];
        } else {
            ((HeroRecordWords *)hero)->f[0x1B0 / 4] = 0.07000001f;
        }
        hero_approach_speed(0.0176f, 0.018000001f);
        hero_frame_set_length_xy(hero_intended_velocity, hero_intended_velocity, 0.0f);
        hero_offset_forward(hero_intended_velocity, hero_intended_velocity, ((HeroRecordWords *)hero_intended_velocity)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 anim_frame;

        if (((HeroRecordWords *)hero)->i[0x1B8 / 4] >= 34) {
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_velocity_steer(0.008f);
        }
        anim_frame = ((HeroRecordWords *)hero)->f[0xC18 / 4];
        if (13.0f <= anim_frame && anim_frame <= 30.0f) {
            if (anim_frame > 27.0f) {
                approach_float(&((HeroRecordWords *)hero)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                approach_float(&((HeroRecordWords *)hero)->f[0x48C / 4], 0.040000003f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroRecordWords *)hero)->f[0x48C / 4];
        v0.z = vec3_dot(hero + 0xF0, hero + 0x20);
        vec_rotate_by_matrix(hero + 0xF0, &v0, hero);
    } else if (state == 0x48) {
        f32 anim_frame;

        anim_frame = ((HeroRecordWords *)hero)->f[0xC18 / 4];
        if (5.0f <= anim_frame && anim_frame <= 18.0f) {
            if (anim_frame > 15.0f) {
                approach_float(&((HeroRecordWords *)hero)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                approach_float(&((HeroRecordWords *)hero)->f[0x48C / 4], 0.025000002f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroRecordWords *)hero)->f[0x48C / 4];
        v0.z = vec3_dot(hero + 0xF0, hero + 0x20);
        vec_rotate_by_matrix(hero + 0xF0, &v0, hero);
    } else if (state == 0xB) {
        s32 no_floor;

        if (((HeroRecordWords *)hero)->h[0x1434 / 2] != 0
            || (((HeroRecordWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn();
        } else {
            ((HeroRecordWords *)hero)->f[0x1A0 / 4] = ((HeroRecordWords *)hero)->f[0x494 / 4];
            ((HeroRecordWords *)hero)->q[0x190 / 16] = ((HeroRecordWords *)hero)->q[0x450 / 16];
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (((HeroRecordWords *)hero)->i[0x4A4 / 4] != 3) {
            ((HeroRecordWords *)hero)->f[0x1B4 / 4] = ((HeroRecordWords *)hero)->f[0x4A8 / 4];
        } else {
            ((HeroRecordWords *)hero)->f[0x1B4 / 4] = 0.0f;
        }
        no_floor = 0;
        if (level_custom_gravity == 0 && ((HeroRecordWords *)hero)->f[0x33C / 4] < 3.0f
            && ((HeroRecordWords *)hero)->i[0x1B8 / 4] >= 12) {
            /* Looks for floor a short and a long way ahead; with neither, the flip gets no
               forward speed. */
            set_vector_length_xy(&v0, hero + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, hero + 0x80);
            v0.z = ((HeroRecordWords *)hero)->f[0x308 / 4];
            near_top = v0;
            near_bottom = v0;
            near_top.z += 2.0f;
            near_bottom.z -= 3.0f;
            if (coll_line(&near_top, &near_bottom, 2, 0, 0) == 0) {
                set_vector_length_xy(&v0, hero + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, hero + 0x80);
                v0.z = ((HeroRecordWords *)hero)->f[0x308 / 4];
                far_top = v0;
                far_bottom = v0;
                far_top.z += 2.0f;
                far_bottom.z -= 3.0f;
                if (coll_line(&far_top, &far_bottom, 2, 0, 0) == 0) {
                    ((HeroRecordWords *)hero)->f[0x4AC / 4] = 0.0f;
                    no_floor = 1;
                }
            }
        }
        if (((HeroRecordWords *)hero)->b[0x4FD] != 0) {
            if (no_floor == 0) {
                f32 flip_target = ((HeroRecordWords *)hero)->f[0x2838 / 4] * 0.11000001f;
                if (flip_target < 0.040000003f) {
                    flip_target = 0.040000003f;
                }
                approach_float(&((HeroRecordWords *)hero)->f[0x4AC / 4], flip_target, 0.018800002f);
                ((HeroRecordWords *)hero)->f[0x1B4 / 4] = ((HeroRecordWords *)hero)->f[0x174 / 4];
            }
        } else if (((HeroRecordWords *)hero)->b[0x46E] != 0 && ((HeroRecordWords *)hero)->h[0x47E / 2] < 10) {
            approach_float(&((HeroRecordWords *)hero)->f[0x4AC / 4], 0.0f, 0.0032000002f);
        } else if (no_floor == 0) {
            approach_float((f32 *)flip_speed, 0.084f, 0.0032000002f);
        }
        if (((HeroRecordWords *)hero)->b[0x25F4] == 0) {
            ((HeroRecordWords *)hero)->f[0xF0 / 4] = fast_cos(((HeroRecordWords *)hero)->f[0x490 / 4]) * ((HeroRecordWords *)hero)->f[0x4AC / 4];
            ((HeroRecordWords *)hero)->f[0xF4 / 4] = fast_sin(((HeroRecordWords *)hero)->f[0x490 / 4]) * ((HeroRecordWords *)hero)->f[0x4AC / 4];
        } else {
            hero_frame_set_length_xy(&v0, hero + 0x440, ((HeroRecordWords *)hero)->f[0x4AC / 4]);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, 0.0f);
            vec_add_ab(hero + 0xF0, hero + 0xF0, &v0);
        }
        if (((HeroRecordWords *)hero)->b[0x25F4] == 0 && ((HeroRecordWords *)hero)->b[0x4FD] == 0) {
            f32 side_speed = ((HeroRecordWords *)hero)->f[0x4A8 / 4]
                  * fast_sin(angle_between(((HeroRecordWords *)hero)->f[0x494 / 4], ((HeroRecordWords *)hero)->f[0x490 / 4]));
            ((HeroRecordWords *)hero)->f[0xF0 / 4] += fast_cos(((HeroRecordWords *)hero)->f[0x494 / 4]) * side_speed;
            ((HeroRecordWords *)hero)->f[0xF4 / 4] += fast_sin(((HeroRecordWords *)hero)->f[0x494 / 4]) * side_speed;
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_00500CF8 *)(hero + 0x160) = *(u128_00500CF8 *)(hero + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *move_dir = hero + 0x190;

        ((HeroRecordWords *)hero)->f[0x1A0 / 4] = ((HeroRecordWords *)hero)->f[0x4CC / 4];
        ((HeroRecordWords *)hero)->q[0x190 / 16] = ((HeroRecordWords *)hero)->q[0x4C0 / 16];
        if (((HeroRecordWords *)hero)->i[0x1B8 / 4] >= 8) {
            hero_turn_towards(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (((HeroRecordWords *)hero)->i[0x1B8 / 4] >= 7) {
            if (((HeroRecordWords *)hero)->h[0x368 / 2] == 0) {
                ((HeroRecordWords *)hero)->f[0xF0 / 4] = fast_cos(((HeroRecordWords *)hero)->f[0x1A0 / 4]) * 0.09800001f;
                ((HeroRecordWords *)hero)->f[0xF4 / 4] = fast_sin(((HeroRecordWords *)hero)->f[0x1A0 / 4]) * 0.09800001f;
            } else {
                    hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, 0.0f);
                vec_set_length(&v0, move_dir, 0.09800001f);
                vec_add_ab(hero + 0xF0, hero + 0xF0, &v0);
            }
        }
        ((HeroRecordWords *)hero)->f[0x1B4 / 4] = ((HeroRecordWords *)hero)->f[0x174 / 4];
    } else if (state == 0x86 && level_custom_gravity == 0) {
        hero_turn_towards(0, 0.057600003f, 0.28800002f, ((HeroRecordWords *)hero)->f[0x464 / 4]);
        ((HeroRecordWords *)hero)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 accel;

        if (((HeroRecordWords *)hero)->i[0x25C4 / 4] == 0x2C) {
            f32 yaw;
            f32 turn_left;

            yaw = ((HeroRecordWords *)hero)->f[0x98 / 4];
            ((HeroRecordWords *)hero)->f[0x1A8 / 4] = angle_spring(&yaw, ((HeroRecordWords *)hero)->f[0x1A0 / 4], hero + 0x1A4, 0.02592f, 0.28800002f, 0.14660767f, 0);
            turn_left = angle_sub(yaw, ((HeroRecordWords *)hero)->f[0x98 / 4]);
            hero_rotate_about_centre(0.0f, 0.0f, turn_left);
        } else {
        f32 move_yaw;

        *(u128_00500CF8 *)&v0 = ((HeroRecordWords *)hero)->q[0x190 / 16];
        move_yaw = ((HeroRecordWords *)hero)->f[0x1A0 / 4];

        if (((HeroRecordWords *)hero)->h[0x1434 / 2] != 0
            || (((HeroRecordWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            ((HeroRecordWords *)hero)->f[0x1A0 / 4] = camera_transform_marcadia.x18;
            ((HeroRecordWords *)hero)->q[0x190 / 16] = camera_transform_marcadia.x380;
        }
        hero_turn_towards(0, 0.057600003f, 0.28800002f, ((HeroRecordWords *)hero)->f[0x464 / 4]);
        if (((HeroRecordWords *)hero)->h[0x1434 / 2] != 0
            || (((HeroRecordWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            ((HeroRecordWords *)hero)->f[0x1438 / 4] = move_yaw;
            ((HeroRecordWords *)hero)->q[0x1420 / 16] = *(u128_00500CF8 *)&v0;
            ((HeroRecordWords *)hero)->f[0x1A0 / 4] = move_yaw;
            ((HeroRecordWords *)hero)->q[0x190 / 16] = *(u128_00500CF8 *)&v0;
        }
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_00500CF8 *)(hero + 0x160) = *(u128_00500CF8 *)(hero + 0x160 + 0x880);
        accel = 0.008f;
        if (((HeroRecordWords *)hero)->f[0x1B0 / 4] < D_L04_001DBC98 * 0.020000001f * 0.2f) {
            if (((HeroRecordWords *)hero)->i[0x25CC / 4] == 2) {
                f32 decel;

                decel = ((HeroRecordWords *)hero)->f[0xA04 / 4];
                level_speed = hero_frame_length_xy(hero + 0xF0);
                approach_float(&level_speed, 0.0f, decel);
                hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, level_speed);
                return;
            }
            if (((HeroRecordWords *)hero)->h[0x36A / 2] != 0) {
                accel = 0.0044f;
            } else if (((HeroRecordWords *)hero)->h[0x4F4 / 2] != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        hero_velocity_steer(accel);
    }
}
/* localdecomp:end func_L04_00500CF8 */
