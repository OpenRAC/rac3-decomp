#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

typedef int u128_004C7118 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004C7118 q[0x290]; } HeroStateWords;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C7118;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004C7118 x380; } FloranaCameraTransform;

/* localdecomp:start func_L02_004C7118 */
#include "vu0.h"


extern char hero[];
extern char hero_intended_velocity[];
extern char D_001A4D40[];
extern char flip_speed[];
extern s32 level_custom_gravity;
extern f32 D_L02_001DBCD8;

extern FloranaCameraTransform camera_transform_florana;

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
    V4_004C7118 v0;
    V4_004C7118 v10;
    V4_004C7118 v20;
    V4_004C7118 v30;
    V4_004C7118 v40;
    f32 yaw;
    f32 flat_speed;
    s32 state = ((HeroStateWords *)hero)->i[0x25C4 / 4];

    if (state == 0xA2) {
        hero_stick_move(0, 0.194f);
        ((HeroStateWords *)hero)->f[0x1A0 / 4] = ((HeroStateWords *)hero)->f[0x98 / 4];
        hero_air_steer(0.028f);
        ((HeroStateWords *)hero)->f[0x1B4 / 4] = ((HeroStateWords *)hero)->f[0x174 / 4];
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        ((HeroStateWords *)hero)->q[0x160 / 16] = ((HeroStateWords *)hero)->q[0x9E0 / 16];
        ((HeroStateWords *)hero)->f[0x1B4 / 4] = ((HeroStateWords *)hero)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((HeroStateWords *)hero)->i[0x1B8 / 4] >= 46) {
            approach_float(&((HeroStateWords *)hero)->f[0x4F0 / 4], 0.010000001f, 0.0028000001f);
        }
        if (((HeroStateWords *)hero)->i[0x1B8 / 4] < 46) {
            ((HeroStateWords *)hero)->f[0x1B0 / 4] = ((HeroStateWords *)hero)->f[0x424 / 4];
        } else {
            ((HeroStateWords *)hero)->f[0x1B0 / 4] = 0.07000001f;
        }
        hero_approach_speed(0.0176f, 0.018000001f);
        hero_frame_set_length_xy(hero_intended_velocity, hero_intended_velocity, 0.0f);
        hero_offset_forward(hero_intended_velocity, hero_intended_velocity, ((HeroStateWords *)hero_intended_velocity)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 height;

        if (((HeroStateWords *)hero)->i[0x1B8 / 4] >= 34) {
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.30019665f);
            hero_air_steer(0.008f);
        }
        height = ((HeroStateWords *)hero)->f[0xC18 / 4];
        if (13.0f <= height && height <= 30.0f) {
            if (height > 27.0f) {
                approach_float(&((HeroStateWords *)hero)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                approach_float(&((HeroStateWords *)hero)->f[0x48C / 4], 0.040000003f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroStateWords *)hero)->f[0x48C / 4];
        v0.z = vec3_dot(hero + 0xF0, hero + 0x20);
        vec_rotate_by_matrix(hero + 0xF0, &v0, hero);
    } else if (state == 0xB) {
        s32 blocked;

        if (((HeroStateWords *)hero)->h[0x1434 / 2] != 0
            || (((HeroStateWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn();
        } else {
            ((HeroStateWords *)hero)->f[0x1A0 / 4] = ((HeroStateWords *)hero)->f[0x494 / 4];
            ((HeroStateWords *)hero)->q[0x190 / 16] = ((HeroStateWords *)hero)->q[0x450 / 16];
            hero_turn_towards(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (((HeroStateWords *)hero)->i[0x4A4 / 4] != 3) {
            ((HeroStateWords *)hero)->f[0x1B4 / 4] = ((HeroStateWords *)hero)->f[0x4A8 / 4];
        } else {
            ((HeroStateWords *)hero)->f[0x1B4 / 4] = 0.0f;
        }
        blocked = 0;
        if (level_custom_gravity == 0 && ((HeroStateWords *)hero)->f[0x33C / 4] < 3.0f
            && ((HeroStateWords *)hero)->i[0x1B8 / 4] >= 12) {
            set_vector_length_xy(&v0, hero + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, hero + 0x80);
            v0.z = ((HeroStateWords *)hero)->f[0x308 / 4];
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (coll_line(&v10, &v20, 2, 0, 0) == 0) {
                set_vector_length_xy(&v0, hero + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, hero + 0x80);
                v0.z = ((HeroStateWords *)hero)->f[0x308 / 4];
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (coll_line(&v30, &v40, 2, 0, 0) == 0) {
                    ((HeroStateWords *)hero)->f[0x4AC / 4] = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (((HeroStateWords *)hero)->b[0x4FD] != 0) {
            if (blocked == 0) {
                f32 k = ((HeroStateWords *)hero)->f[0x2838 / 4] * 0.11000001f;
                if (k < 0.040000003f) {
                    k = 0.040000003f;
                }
                approach_float(&((HeroStateWords *)hero)->f[0x4AC / 4], k, 0.018800002f);
                ((HeroStateWords *)hero)->f[0x1B4 / 4] = ((HeroStateWords *)hero)->f[0x174 / 4];
            }
        } else if (((HeroStateWords *)hero)->b[0x46E] != 0 && ((HeroStateWords *)hero)->h[0x47E / 2] < 10) {
            approach_float(&((HeroStateWords *)hero)->f[0x4AC / 4], 0.0f, 0.0032000002f);
        } else if (blocked == 0) {
            approach_float((f32 *)flip_speed, 0.084f, 0.0032000002f);
        }
        if (((HeroStateWords *)hero)->b[0x25F4] == 0) {
            ((HeroStateWords *)hero)->f[0xF0 / 4] = fast_cos(((HeroStateWords *)hero)->f[0x490 / 4]) * ((HeroStateWords *)hero)->f[0x4AC / 4];
            ((HeroStateWords *)hero)->f[0xF4 / 4] = fast_sin(((HeroStateWords *)hero)->f[0x490 / 4]) * ((HeroStateWords *)hero)->f[0x4AC / 4];
        } else {
            hero_frame_set_length_xy(&v0, hero + 0x440, ((HeroStateWords *)hero)->f[0x4AC / 4]);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, 0.0f);
            vec_add_ab(hero + 0xF0, hero + 0xF0, &v0);
        }
        if (((HeroStateWords *)hero)->b[0x25F4] == 0 && ((HeroStateWords *)hero)->b[0x4FD] == 0) {
            f32 s = ((HeroStateWords *)hero)->f[0x4A8 / 4]
                  * fast_sin(angle_between(((HeroStateWords *)hero)->f[0x494 / 4], ((HeroStateWords *)hero)->f[0x490 / 4]));
            ((HeroStateWords *)hero)->f[0xF0 / 4] += fast_cos(((HeroStateWords *)hero)->f[0x494 / 4]) * s;
            ((HeroStateWords *)hero)->f[0xF4 / 4] += fast_sin(((HeroStateWords *)hero)->f[0x494 / 4]) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_004C7118 *)(hero + 0x160) = *(u128_004C7118 *)(hero + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *target = hero + 0x190;

        ((HeroStateWords *)hero)->f[0x1A0 / 4] = ((HeroStateWords *)hero)->f[0x4CC / 4];
        ((HeroStateWords *)hero)->q[0x190 / 16] = ((HeroStateWords *)hero)->q[0x4C0 / 16];
        if (((HeroStateWords *)hero)->i[0x1B8 / 4] >= 8) {
            hero_turn_towards(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (((HeroStateWords *)hero)->i[0x1B8 / 4] >= 7) {
            if (((HeroStateWords *)hero)->h[0x368 / 2] == 0) {
                ((HeroStateWords *)hero)->f[0xF0 / 4] = fast_cos(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.09800001f;
                ((HeroStateWords *)hero)->f[0xF4 / 4] = fast_sin(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.09800001f;
            } else {
                    hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, 0.0f);
                vec_set_length(&v0, target, 0.09800001f);
                vec_add_ab(hero + 0xF0, hero + 0xF0, &v0);
            }
        }
        ((HeroStateWords *)hero)->f[0x1B4 / 4] = ((HeroStateWords *)hero)->f[0x174 / 4];
    } else if (state == 0x86 && level_custom_gravity == 0) {
        hero_turn_towards(0, 0.057600003f, 0.28800002f, ((HeroStateWords *)hero)->f[0x464 / 4]);
        ((HeroStateWords *)hero)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 accel;

        if (((HeroStateWords *)hero)->i[0x25C4 / 4] == 0x2C) {
            f32 r;

            yaw = ((HeroStateWords *)hero)->f[0x98 / 4];
            ((HeroStateWords *)hero)->f[0x1A8 / 4] = angle_spring(&yaw, ((HeroStateWords *)hero)->f[0x1A0 / 4], hero + 0x1A4, 0.02592f, 0.28800002f, 0.14660767f, 0);
            r = angle_sub(yaw, ((HeroStateWords *)hero)->f[0x98 / 4]);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(V4_004C7118 *)(hero + 0x190);
            a = ((HeroStateWords *)hero)->f[0x1A0 / 4];

            if (((HeroStateWords *)hero)->h[0x1434 / 2] != 0
                || (((HeroStateWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((HeroStateWords *)hero)->f[0x1A0 / 4] = camera_transform_florana.x18;
                ((HeroStateWords *)hero)->q[0x190 / 16] = camera_transform_florana.x380;
            }
            hero_turn_towards(0, 0.057600003f, 0.28800002f, ((HeroStateWords *)hero)->f[0x464 / 4]);
            if (((HeroStateWords *)hero)->h[0x1434 / 2] != 0
                || (((HeroStateWords *)hero)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((HeroStateWords *)hero)->f[0x1438 / 4] = a;
                ((HeroStateWords *)hero)->q[0x1420 / 16] = *(u128_004C7118 *)&v0;
                ((HeroStateWords *)hero)->f[0x1A0 / 4] = a;
                ((HeroStateWords *)hero)->q[0x190 / 16] = *(u128_004C7118 *)&v0;
            }
        }
        accel = 0.008f;
        hero_push_decay(0.7f, 0.0f);
        *(u128_004C7118 *)(hero + 0x160) = *(u128_004C7118 *)(hero + 0x160 + 0x880);
        if (((HeroStateWords *)hero)->f[0x1B0 / 4] < D_L02_001DBCD8 * 0.020000001f * 0.2f) {
            if (((HeroStateWords *)hero)->i[0x25CC / 4] == 2) {
                f32 rate;

                rate = ((HeroStateWords *)hero)->f[0xA04 / 4];
                if (((HeroStateWords *)hero)->b[0x1474] != 0) {
                    rate = 6.8e-05f;
                }
                flat_speed = hero_frame_length_xy(hero + 0xF0);
                approach_float(&flat_speed, 0.0f, rate);
                hero_frame_set_length_xy(hero + 0xF0, hero + 0xF0, flat_speed);
                return;
            }
            if (((HeroStateWords *)hero)->h[0x36A / 2] != 0) {
                accel = 0.0044f;
            } else if (((HeroStateWords *)hero)->h[0x4F4 / 2] != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        if (((HeroStateWords *)hero)->h[0x4F8 / 2] != 0 && ((HeroStateWords *)hero)->b[0x1474] != 0) {
            accel = 0.00020000001f;
            if (((HeroStateWords *)hero)->f[0x2838 / 4] > 0.9f) {
                hero_vertical_probe_points(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += fast_cos(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.7f;
                v0.y += fast_sin(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.7f;
                v10.x += fast_cos(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.7f;
                v10.y += fast_sin(((HeroStateWords *)hero)->f[0x1A0 / 4]) * 0.7f;
                if (coll_line(&v0, &v10, 2, 0, 0) != 0 && collision_hit_material() != 7) {
                    ((HeroStateWords *)hero)->f[0x1B0 / 4] = 0.10000001f;
                    accel = 0.004f;
                }
            }
            if (((HeroStateWords *)hero)->i[0x25C4 / 4] == 0xF) {
                accel = 0.0012f;
                hero_stick_move(0, 0.050000004f);
            }
            if (((HeroStateWords *)hero)->f[0x340 / 4] > 0.2617994f) {
                ((HeroStateWords *)hero)->f[0x1B0 / 4] = 0.0f;
                accel = ((HeroStateWords *)hero)->f[0x340 / 4] * 0.0036000002f / 0.7853982f;
            }
        }
        hero_air_steer(accel);
    }
}
/* localdecomp:end func_L02_004C7118 */
