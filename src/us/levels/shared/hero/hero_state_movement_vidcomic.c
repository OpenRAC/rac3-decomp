#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004C0028 (src/levels/shared/L30_004C0028.c) */
/* localdecomp:start func_L30_004BC308 */
#include "vu0.h"

typedef int u128_004C0028 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004C0028 q[0x290]; } HeroStateWords;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004C0028;

extern char hero_us[];
extern char hero_intended_velocity_us[];
extern char flip_speed_us[];
extern s32 D_L30_001D673C_004BC308;
extern f32 D_L30_001DBCE8_004BC308;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004C0028 x380; } VidcomicCameraTransform;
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
extern void func_00388880(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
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

void hero_state_movement_vidcomic(void) {
    V4_004C0028 v0;
    V4_004C0028 v10;
    V4_004C0028 v20;
    V4_004C0028 v30;
    V4_004C0028 v40;
    f32 a50;
    f32 a54;
    s32 state = ((HeroStateWords *)hero_us)->i[0x25C4 / 4];

    if (state == 0xA2) {
        hero_stick_move_vidcomic(0, 0.16166667640209198f);
        ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = ((HeroStateWords *)hero_us)->f[0x98 / 4];
        hero_air_steer_us(0.01944444514811039f);
        ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x174 / 4];
    } else if (state == 0xA7) {
        hero_stick_move_vidcomic(0, 0.15000000596046448f);
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] < 37) {
            ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = ((HeroStateWords *)hero_us)->f[0x4B8 / 4];
        } else if (((HeroStateWords *)hero_us)->f[0x2838 / 4] < 0.2f) {
            ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = ((HeroStateWords *)hero_us)->f[0x98 / 4];
        }
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 10) {
            ((HeroStateWords *)hero_us)->f[0x1B0 / 4] = 0.21666668355464935f;
            hero_air_steer_us(0.07500000298023224f);
        } else {
            f32 k = 0.013888888992369175f;
            if (((HeroStateWords *)hero_us)->f[0x2838 / 4] > 0.2f) {
                k = 0.04722222313284874f;
            }
            hero_air_steer_us(k);
        }
        ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x174 / 4];
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        ((HeroStateWords *)hero_us)->q[0x160 / 16] = ((HeroStateWords *)hero_us)->q[0x9E0 / 16];
        ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 55) {
            func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x4F0 / 4], 0.0069444444961845875f, 0.0019444444915279746f);
        }
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] < 55) {
            ((HeroStateWords *)hero_us)->f[0x1B0 / 4] = ((HeroStateWords *)hero_us)->f[0x424 / 4];
        } else {
            ((HeroStateWords *)hero_us)->f[0x1B0 / 4] = 0.05833333730697632f;
        }
        hero_approach_speed(0.012222222983837128f, 0.012500000186264515f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((HeroStateWords *)hero_intended_velocity_us)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 d;

        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 41) {
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, 0.25016388297080994f);
            hero_air_steer_us(0.0055555556900799274f);
        }
        d = ((HeroStateWords *)hero_us)->f[0xC18 / 4];
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x48C / 4], 0.0f, 0.002222222276031971f);
            } else {
                func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x48C / 4], 0.03333333507180214f, 0.002222222276031971f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroStateWords *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0x48) {
        f32 d;

        d = ((HeroStateWords *)hero_us)->f[0xC18 / 4];
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x48C / 4], 0.0f, 0.002222222276031971f);
            } else {
                func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x48C / 4], 0.02083333395421505f, 0.002222222276031971f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroStateWords *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0xB) {
        s32 blocked;

        if (((HeroStateWords *)hero_us)->h[0x1434 / 2] != 0
            || (((HeroStateWords *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn_us();
        } else {
            ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = ((HeroStateWords *)hero_us)->f[0x494 / 4];
            ((HeroStateWords *)hero_us)->q[0x190 / 16] = ((HeroStateWords *)hero_us)->q[0x450 / 16];
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, 0.1163552924990654f);
        }
        if (((HeroStateWords *)hero_us)->i[0x4A4 / 4] != 3) {
            ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x4A8 / 4];
        } else {
            ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = 0.0f;
        }
        blocked = 0;
        if (D_L30_001D673C_004BC308 == 0 && ((HeroStateWords *)hero_us)->f[0x33C / 4] < 3.0f
            && ((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 14) {
            func_00388880(&v0, hero_us + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, hero_us + 0x80);
            v0.z = ((HeroStateWords *)hero_us)->f[0x308 / 4];
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (func_003CE740(&v10, &v20, 2, 0, 0) == 0) {
                func_00388880(&v0, hero_us + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, hero_us + 0x80);
                v0.z = ((HeroStateWords *)hero_us)->f[0x308 / 4];
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (func_003CE740(&v30, &v40, 2, 0, 0) == 0) {
                    ((HeroStateWords *)hero_us)->f[0x4AC / 4] = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (((HeroStateWords *)hero_us)->b[0x4FD] != 0) {
            if (blocked == 0) {
                f32 k = ((HeroStateWords *)hero_us)->f[0x2838 / 4] * 0.09166666865348816f;
                if (k < 0.03333333507180214f) {
                    k = 0.03333333507180214f;
                }
                func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x4AC / 4], k, 0.013055555522441864f);
                ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x174 / 4];
            }
        } else if (((HeroStateWords *)hero_us)->b[0x46E] != 0 && ((HeroStateWords *)hero_us)->h[0x47E / 2] < 12) {
            func_003BEBF8(&((HeroStateWords *)hero_us)->f[0x4AC / 4], 0.0f, 0.002222222276031971f);
        } else if (blocked == 0) {
            func_003BEBF8((f32 *)flip_speed_us, 0.07000000029802322f, 0.002222222276031971f);
        }
        if (((HeroStateWords *)hero_us)->b[0x25F4] == 0) {
            ((HeroStateWords *)hero_us)->f[0xF0 / 4] = func_00388960(((HeroStateWords *)hero_us)->f[0x490 / 4]) * ((HeroStateWords *)hero_us)->f[0x4AC / 4];
            ((HeroStateWords *)hero_us)->f[0xF4 / 4] = func_00388978(((HeroStateWords *)hero_us)->f[0x490 / 4]) * ((HeroStateWords *)hero_us)->f[0x4AC / 4];
        } else {
            hero_frame_set_length_xy(&v0, hero_us + 0x440, ((HeroStateWords *)hero_us)->f[0x4AC / 4]);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
            vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
        }
        if (((HeroStateWords *)hero_us)->b[0x25F4] == 0 && ((HeroStateWords *)hero_us)->b[0x4FD] == 0) {
            f32 s = ((HeroStateWords *)hero_us)->f[0x4A8 / 4]
                  * func_00388978(func_00389468(((HeroStateWords *)hero_us)->f[0x494 / 4], ((HeroStateWords *)hero_us)->f[0x490 / 4]));
            ((HeroStateWords *)hero_us)->f[0xF0 / 4] += func_00388960(((HeroStateWords *)hero_us)->f[0x494 / 4]) * s;
            ((HeroStateWords *)hero_us)->f[0xF4 / 4] += func_00388978(((HeroStateWords *)hero_us)->f[0x494 / 4]) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_004C0028 *)(hero_us + 0x160) = *(u128_004C0028 *)(hero_us + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *target = hero_us + 0x190;

        ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = ((HeroStateWords *)hero_us)->f[0x4CC / 4];
        ((HeroStateWords *)hero_us)->q[0x190 / 16] = ((HeroStateWords *)hero_us)->q[0x4C0 / 16];
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 10) {
            hero_turn_towards(-1, 0.041999999433755875f, 0.20000000298023224f, 0.19780398905277252f);
        }
        if (((HeroStateWords *)hero_us)->i[0x1B8 / 4] >= 9) {
            if (((HeroStateWords *)hero_us)->h[0x368 / 2] == 0) {
                ((HeroStateWords *)hero_us)->f[0xF0 / 4] = func_00388960(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.08166667073965073f;
                ((HeroStateWords *)hero_us)->f[0xF4 / 4] = func_00388978(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.08166667073965073f;
            } else {
                    hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
                func_00388830(&v0, target, 0.08166667073965073f);
                vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
            }
        }
        ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = ((HeroStateWords *)hero_us)->f[0x174 / 4];
    } else if (state == 0x86 && D_L30_001D673C_004BC308 == 0) {
        hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, ((HeroStateWords *)hero_us)->f[0x464 / 4]);
        ((HeroStateWords *)hero_us)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 speed;

        if (((HeroStateWords *)hero_us)->i[0x25C4 / 4] == 0x2C) {
            f32 r;

            a50 = ((HeroStateWords *)hero_us)->f[0x98 / 4];
            ((HeroStateWords *)hero_us)->f[0x1A8 / 4] = angle_spring(&a50, ((HeroStateWords *)hero_us)->f[0x1A0 / 4], hero_us + 0x1A4, 0.017999999225139618f, 0.20000000298023224f, 0.12217305600643158f, 0);
            r = func_003893C8(a50, ((HeroStateWords *)hero_us)->f[0x98 / 4]);
            hero_rotate_about_centre(0.0f, 0.0f, r);
        } else {
            f32 a;

            v0 = *(V4_004C0028 *)(hero_us + 0x190);
            a = ((HeroStateWords *)hero_us)->f[0x1A0 / 4];

            if (((HeroStateWords *)hero_us)->h[0x1434 / 2] != 0
                || (((HeroStateWords *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = D_L30_001E22C0_004BC308.x18;
                ((HeroStateWords *)hero_us)->q[0x190 / 16] = D_L30_001E22C0_004BC308.x380;
            }
            hero_turn_towards(0, 0.03999999910593033f, 0.20000000298023224f, ((HeroStateWords *)hero_us)->f[0x464 / 4]);
            if (((HeroStateWords *)hero_us)->h[0x1434 / 2] != 0
                || (((HeroStateWords *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
                ((HeroStateWords *)hero_us)->f[0x1438 / 4] = a;
                ((HeroStateWords *)hero_us)->q[0x1420 / 16] = *(u128_004C0028 *)&v0;
                ((HeroStateWords *)hero_us)->f[0x1A0 / 4] = a;
                ((HeroStateWords *)hero_us)->q[0x190 / 16] = *(u128_004C0028 *)&v0;
            }
        }
        speed = 0.0055555556900799274f;
        hero_push_decay(0.7f, 0.0f);
        *(u128_004C0028 *)(hero_us + 0x160) = *(u128_004C0028 *)(hero_us + 0x160 + 0x880);
        if (((HeroStateWords *)hero_us)->f[0x1B0 / 4] < D_L30_001DBCE8_004BC308 * 0.01666666753590107f * 0.2f) {
            if (((HeroStateWords *)hero_us)->i[0x25CC / 4] == 2) {
                f32 rate;

                rate = ((HeroStateWords *)hero_us)->f[0xA04 / 4];
                if (((HeroStateWords *)hero_us)->b[0x1474] != 0) {
                    rate = 4.722222365671769e-05f;
                }
                a54 = hero_frame_length_xy(hero_us + 0xF0);
                func_003BEBF8(&a54, 0.0f, rate);
                hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, a54);
                return;
            }
            if (((HeroStateWords *)hero_us)->h[0x36A / 2] != 0) {
                speed = 0.003055555745959282f;
            } else if (((HeroStateWords *)hero_us)->h[0x4F4 / 2] != 0) {
                speed = 0.0005555555690079927f;
            } else {
                speed = 0.002222222276031971f;
            }
        }
        if (((HeroStateWords *)hero_us)->h[0x4F8 / 2] != 0 && ((HeroStateWords *)hero_us)->b[0x1474] != 0) {
            speed = 0.00013888889225199819f;
            if (((HeroStateWords *)hero_us)->f[0x2838 / 4] > 0.9f) {
                func_L01_004EB918_004BC308(&v0, &v10, 0.5f, -1.5f, 0);
                v0.x += func_00388960(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v0.y += func_00388978(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v10.x += func_00388960(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                v10.y += func_00388978(((HeroStateWords *)hero_us)->f[0x1A0 / 4]) * 0.7f;
                if (func_003CE740(&v0, &v10, 2, 0, 0) != 0 && func_003D00C0() != 7) {
                    ((HeroStateWords *)hero_us)->f[0x1B0 / 4] = 0.0833333358168602f;
                    speed = 0.0027777778450399637f;
                }
            }
            if (((HeroStateWords *)hero_us)->i[0x25C4 / 4] == 0xF) {
                speed = 0.0008333333535119891f;
                hero_stick_move_vidcomic(0, 0.0416666679084301f);
            }
            if (((HeroStateWords *)hero_us)->f[0x340 / 4] > 0.2617994f) {
                ((HeroStateWords *)hero_us)->f[0x1B0 / 4] = 0.0f;
                speed = ((HeroStateWords *)hero_us)->f[0x340 / 4] * 0.0024999999441206455f / 0.7853982f;
            }
        }
        hero_air_steer_us(speed);
    }
}
/* localdecomp:end func_L30_004BC308 */
