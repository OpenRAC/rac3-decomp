#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004F1C88 (src/levels/shared/L01_004EF3A8.c). */
#include "common.h"
#include "vu0.h"
extern u8 hero_intended_velocity_us[];
extern void hero_offset_forward(void *, void *, f32);
extern void func_003888C8(void *, void *, void *);
extern void func_00388880(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, void *);

/* localdecomp:start func_L01_004EDE80 */

typedef int u128_004F1C88 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004F1C88 q[0x290]; } Hero_004F1C88;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004F1C88;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004F1C88 x380; } S_1E22C0_004F1C88;


#include "vu0.h"
extern char hero_us[];


extern char D_001A4D40[];
extern char flip_speed_us[];
extern s32 level_custom_gravity_us;
extern f32 hero_walk_speed_factor_us;

extern S_1E22C0_004F1C88 camera_transform_us;

extern void hero_stick_move(s32, f32);
extern void hero_air_steer_us(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn_us(void);
extern void func_L01_004EB918_004EDE80(void *, void *, f32, f32, s32);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_set_up_component(void *, void *, f32);
extern void hero_rotate_about_centre(f32, f32, f32);
extern void func_00388880(void *, void *, f32);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388730(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 func_00389468(f32, f32);
extern void func_00388830(void *, void *, f32);
extern f32 angle_spring(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 func_003893C8(f32, f32);
extern s32 func_003D00C0(void);

void hero_air_control_us(void) {
    V4_004F1C88 v0;
    V4_004F1C88 v10;
    V4_004F1C88 v20;
    V4_004F1C88 v30;
    V4_004F1C88 v40;
    f32 a50;
    f32 a54;
    s32 state = ((Hero_004F1C88 *)hero_us)->i[0x25C4 / 4];

    if (state == 0xA2) {
        hero_stick_move(0, 0.161666676f);
        ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x98 / 4];
        hero_air_steer_us(0.0194444451f);
        ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x174 / 4];
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        ((Hero_004F1C88 *)hero_us)->q[0x160 / 16] = ((Hero_004F1C88 *)hero_us)->q[0x9E0 / 16];
        ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] >= 55) {
            func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x4F0 / 4], 0.0069444445f, 0.00194444449f);
        }
        if (((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] < 55) {
            ((Hero_004F1C88 *)hero_us)->f[0x1B0 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x424 / 4];
        } else {
            ((Hero_004F1C88 *)hero_us)->f[0x1B0 / 4] = 0.0583333373f;
        }
        hero_approach_speed(0.012222223f, 0.0125000002f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((Hero_004F1C88 *)hero_intended_velocity_us)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 d;

        if (((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] >= 41) {
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, 0.250163883f);
            hero_air_steer_us(0.00555555569f);
        }
        d = ((Hero_004F1C88 *)hero_us)->f[0xC18 / 4];
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x48C / 4], 0.0f, 0.00222222228f);
            } else {
                func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x48C / 4], 0.0333333351f, 0.00222222228f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((Hero_004F1C88 *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0x48) {
        f32 d;

        d = ((Hero_004F1C88 *)hero_us)->f[0xC18 / 4];
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x48C / 4], 0.0f, 0.00222222228f);
            } else {
                func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x48C / 4], 0.020833334f, 0.00222222228f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((Hero_004F1C88 *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0xB) {
        s32 blocked;

        if (((Hero_004F1C88 *)hero_us)->h[0x1434 / 2] != 0
            || (((Hero_004F1C88 *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn_us();
        } else {
            ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x494 / 4];
            ((Hero_004F1C88 *)hero_us)->q[0x190 / 16] = ((Hero_004F1C88 *)hero_us)->q[0x450 / 16];
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, 0.116355292f);
        }
        if (((Hero_004F1C88 *)hero_us)->i[0x4A4 / 4] != 3) {
            ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x4A8 / 4];
        } else {
            ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = 0.0f;
        }
        blocked = 0;
        if (level_custom_gravity_us == 0 && ((Hero_004F1C88 *)hero_us)->f[0x33C / 4] < 3.0f
            && ((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] >= 14) {
            func_00388880(&v0, hero_us + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, hero_us + 0x80);
            v0.z = ((Hero_004F1C88 *)hero_us)->f[0x308 / 4];
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (func_003CE740(&v10, &v20, 2, 0, 0) == 0) {
                func_00388880(&v0, hero_us + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, hero_us + 0x80);
                v0.z = ((Hero_004F1C88 *)hero_us)->f[0x308 / 4];
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (func_003CE740(&v30, &v40, 2, 0, 0) == 0) {
                    ((Hero_004F1C88 *)hero_us)->f[0x4AC / 4] = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (((Hero_004F1C88 *)hero_us)->b[0x4FD] != 0) {
            if (blocked == 0) {
                f32 k = ((Hero_004F1C88 *)hero_us)->f[0x2838 / 4] * 0.0916666687f;
                if (k < 0.0333333351f) {
                    k = 0.0333333351f;
                }
                func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x4AC / 4], k, 0.0130555555f);
                ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x174 / 4];
            }
        } else if (((Hero_004F1C88 *)hero_us)->b[0x46E] != 0 && ((Hero_004F1C88 *)hero_us)->h[0x47E / 2] < 12) {
            func_003BEBF8(&((Hero_004F1C88 *)hero_us)->f[0x4AC / 4], 0.0f, 0.00222222228f);
        } else if (blocked == 0) {
            func_003BEBF8((f32 *)flip_speed_us, 0.0700000003f, 0.00222222228f);
        }
        if (((Hero_004F1C88 *)hero_us)->b[0x25F4] == 0) {
            ((Hero_004F1C88 *)hero_us)->f[0xF0 / 4] = func_00388960(((Hero_004F1C88 *)hero_us)->f[0x490 / 4]) * ((Hero_004F1C88 *)hero_us)->f[0x4AC / 4];
            ((Hero_004F1C88 *)hero_us)->f[0xF4 / 4] = func_00388978(((Hero_004F1C88 *)hero_us)->f[0x490 / 4]) * ((Hero_004F1C88 *)hero_us)->f[0x4AC / 4];
        } else {
            hero_frame_set_length_xy(&v0, hero_us + 0x440, ((Hero_004F1C88 *)hero_us)->f[0x4AC / 4]);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
            vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
        }
        if (((Hero_004F1C88 *)hero_us)->b[0x25F4] == 0 && ((Hero_004F1C88 *)hero_us)->b[0x4FD] == 0) {
            f32 s = ((Hero_004F1C88 *)hero_us)->f[0x4A8 / 4]
                  * func_00388978(func_00389468(((Hero_004F1C88 *)hero_us)->f[0x494 / 4], ((Hero_004F1C88 *)hero_us)->f[0x490 / 4]));
            ((Hero_004F1C88 *)hero_us)->f[0xF0 / 4] += func_00388960(((Hero_004F1C88 *)hero_us)->f[0x494 / 4]) * s;
            ((Hero_004F1C88 *)hero_us)->f[0xF4 / 4] += func_00388978(((Hero_004F1C88 *)hero_us)->f[0x494 / 4]) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_004F1C88 *)(hero_us + 0x160) = *(u128_004F1C88 *)(hero_us + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *target = hero_us + 0x190;

        ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x4CC / 4];
        ((Hero_004F1C88 *)hero_us)->q[0x190 / 16] = ((Hero_004F1C88 *)hero_us)->q[0x4C0 / 16];
        if (((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] >= 10) {
            hero_turn_towards(-1, 0.0419999994f, 0.200000003f, 0.197803989f);
        }
        if (((Hero_004F1C88 *)hero_us)->i[0x1B8 / 4] >= 9) {
            if (((Hero_004F1C88 *)hero_us)->h[0x368 / 2] == 0) {
                ((Hero_004F1C88 *)hero_us)->f[0xF0 / 4] = func_00388960(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.0816666707f;
                ((Hero_004F1C88 *)hero_us)->f[0xF4 / 4] = func_00388978(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.0816666707f;
            } else {
                    hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
                func_00388830(&v0, target, 0.0816666707f);
                vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
            }
        }
        ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = ((Hero_004F1C88 *)hero_us)->f[0x174 / 4];
    } else if (state == 0x86 && level_custom_gravity_us == 0) {
        hero_turn_towards(0, 0.0399999991f, 0.200000003f, ((Hero_004F1C88 *)hero_us)->f[0x464 / 4]);
        ((Hero_004F1C88 *)hero_us)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 speed;

        if (((Hero_004F1C88 *)hero_us)->i[0x25C4 / 4] == 0x2C) {
            f32 r;

            a50 = ((Hero_004F1C88 *)hero_us)->f[0x98 / 4];
            ((Hero_004F1C88 *)hero_us)->f[0x1A8 / 4] = angle_spring(&a50, ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4], hero_us + 0x1A4, 0.0179999992f, 0.200000003f, 0.122173056f, 0);
            r = func_003893C8(a50, ((Hero_004F1C88 *)hero_us)->f[0x98 / 4]);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(V4_004F1C88 *)(hero_us + 0x190);
            a = ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4];

            if (((Hero_004F1C88 *)hero_us)->h[0x1434 / 2] != 0
                || (((Hero_004F1C88 *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4] = camera_transform_us.x18;
                ((Hero_004F1C88 *)hero_us)->q[0x190 / 16] = camera_transform_us.x380;
            }
            hero_turn_towards(0, 0.0399999991f, 0.200000003f, ((Hero_004F1C88 *)hero_us)->f[0x464 / 4]);
            if (((Hero_004F1C88 *)hero_us)->h[0x1434 / 2] != 0
                || (((Hero_004F1C88 *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((Hero_004F1C88 *)hero_us)->f[0x1438 / 4] = a;
                ((Hero_004F1C88 *)hero_us)->q[0x1420 / 16] = *(u128_004F1C88 *)&v0;
                ((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4] = a;
                ((Hero_004F1C88 *)hero_us)->q[0x190 / 16] = *(u128_004F1C88 *)&v0;
            }
        }
        speed = 0.00555555569f;
        hero_push_decay(0.7f, 0.0f);
        *(u128_004F1C88 *)(hero_us + 0x160) = *(u128_004F1C88 *)(hero_us + 0x160 + 0x880);
        if (((Hero_004F1C88 *)hero_us)->f[0x1B0 / 4] < hero_walk_speed_factor_us * 0.0166666675f * 0.2f) {
            if (((Hero_004F1C88 *)hero_us)->i[0x25CC / 4] == 2) {
                f32 rate;

                rate = ((Hero_004F1C88 *)hero_us)->f[0xA04 / 4];
                if (((Hero_004F1C88 *)hero_us)->b[0x1474] != 0) {
                    rate = 4.72222237e-05f;
                }
                a54 = hero_frame_length_xy(hero_us + 0xF0);
                func_003BEBF8(&a54, 0.0f, rate);
                hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, a54);
                return;
            }
            if (((Hero_004F1C88 *)hero_us)->h[0x36A / 2] != 0) {
                speed = 0.00305555575f;
            } else if (((Hero_004F1C88 *)hero_us)->h[0x4F4 / 2] != 0) {
                speed = 0.000555555569f;
            } else {
                speed = 0.00222222228f;
            }
        }
        if (((Hero_004F1C88 *)hero_us)->h[0x4F8 / 2] != 0 && ((Hero_004F1C88 *)hero_us)->b[0x1474] != 0) {
            speed = 0.000138888892f;
            if (((Hero_004F1C88 *)hero_us)->f[0x2838 / 4] > 0.9f) {
                func_L01_004EB918_004EDE80(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += func_00388960(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v0.y += func_00388978(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v10.x += func_00388960(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v10.y += func_00388978(((Hero_004F1C88 *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                if (func_003CE740(&v0, &v10, 2, 0, 0) != 0 && func_003D00C0() != 7) {
                    ((Hero_004F1C88 *)hero_us)->f[0x1B0 / 4] = 0.0833333358f;
                    speed = 0.00277777785f;
                }
            }
            if (((Hero_004F1C88 *)hero_us)->i[0x25C4 / 4] == 0xF) {
                speed = 0.000833333354f;
                hero_stick_move(0, 0.0416666679f);
            }
            if (((Hero_004F1C88 *)hero_us)->f[0x340 / 4] > 0.2617994f) {
                ((Hero_004F1C88 *)hero_us)->f[0x1B0 / 4] = 0.0f;
                speed = ((Hero_004F1C88 *)hero_us)->f[0x340 / 4] * 0.00249999994f / 0.7853982f;
            }
        }
        hero_air_steer_us(speed);
    }
}
/* localdecomp:end func_L01_004EDE80 */
