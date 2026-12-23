#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_004D2DC8 (src/levels/shared/L08_004D2DC8.c) */
typedef int u128_004D2DC8 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_004D2DC8 q[0x290]; } HeroRecordViews;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_004D2DC8;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_004D2DC8 x380; } CameraMoveBasis;

/* localdecomp:start func_L08_004CEAF0 */
#include "vu0.h"


extern char hero_us[];
extern char hero_intended_velocity_us[];
extern char flip_speed_us[];
extern s32 D_L08_001D673C_004CEAF0;
extern f32 D_L08_001DBCD8_004CEAF0;

extern CameraMoveBasis D_L08_001E1D40_004CEAF0;

extern void hero_stick_move(s32, f32);
extern void hero_velocity_steer(f32);
extern void hero_push_decay(f32, f32);
extern void hero_approach_speed(f32, f32);
extern void hero_turn_towards(s32, f32, f32, f32);
extern void hero_strafe_turn_us(void);
extern void hero_frame_set_length_xy(void *, void *, f32);
extern void hero_offset_forward(void *, void *, f32);
extern f32 hero_frame_length_xy(void *);
extern void hero_set_up_component(void *, void *, f32);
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

void hero_l08_state_movement(void) {
    V4_004D2DC8 v0;
    V4_004D2DC8 v10;
    V4_004D2DC8 v20;
    V4_004D2DC8 v30;
    V4_004D2DC8 v40;
    f32 a50;
    f32 a54;
    s32 state = ((HeroRecordViews *)hero_us)->i[0x25C4 / 4];

    if (state == 0xA2) {
        hero_stick_move(0, 0.16166668f);
        ((HeroRecordViews *)hero_us)->f[0x1A0 / 4] = ((HeroRecordViews *)hero_us)->f[0x98 / 4];
        hero_velocity_steer(0.019444445f);
        ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = ((HeroRecordViews *)hero_us)->f[0x174 / 4];
    } else if (state == 0xA) {
        hero_push_decay(0.7f, 0.0f);
        ((HeroRecordViews *)hero_us)->q[0x160 / 16] = ((HeroRecordViews *)hero_us)->q[0x9E0 / 16];
        ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = ((HeroRecordViews *)hero_us)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((HeroRecordViews *)hero_us)->i[0x1B8 / 4] >= 55) {
            func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x4F0 / 4], 0.0069444445f, 0.0019444445f);
        }
        if (((HeroRecordViews *)hero_us)->i[0x1B8 / 4] < 55) {
            ((HeroRecordViews *)hero_us)->f[0x1B0 / 4] = ((HeroRecordViews *)hero_us)->f[0x424 / 4];
        } else {
            ((HeroRecordViews *)hero_us)->f[0x1B0 / 4] = 0.058333337f;
        }
        hero_approach_speed(0.012222223f, 0.0125f);
        hero_frame_set_length_xy(hero_intended_velocity_us, hero_intended_velocity_us, 0.0f);
        hero_offset_forward(hero_intended_velocity_us, hero_intended_velocity_us, ((HeroRecordViews *)hero_intended_velocity_us)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 d;

        if (((HeroRecordViews *)hero_us)->i[0x1B8 / 4] >= 41) {
            hero_turn_towards(0, 0.04f, 0.2f, 0.25016388f);
            hero_velocity_steer(0.0055555557f);
        }
        d = ((HeroRecordViews *)hero_us)->f[0xC18 / 4];
        if (13.0f <= d && d <= 30.0f) {
            if (d > 27.0f) {
                func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x48C / 4], 0.0f, 0.0022222223f);
            } else {
                func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x48C / 4], 0.033333335f, 0.0022222223f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroRecordViews *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0x48) {
        f32 d;

        d = ((HeroRecordViews *)hero_us)->f[0xC18 / 4];
        if (5.0f <= d && d <= 18.0f) {
            if (d > 15.0f) {
                func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x48C / 4], 0.0f, 0.0022222223f);
            } else {
                func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x48C / 4], 0.020833334f, 0.0022222223f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((HeroRecordViews *)hero_us)->f[0x48C / 4];
        v0.z = func_00388730(hero_us + 0xF0, hero_us + 0x20);
        func_003888C8(hero_us + 0xF0, &v0, hero_us);
    } else if (state == 0xB) {
        s32 blocked;

        if (((HeroRecordViews *)hero_us)->h[0x1434 / 2] != 0
            || (((HeroRecordViews *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            hero_strafe_turn_us();
        } else {
            ((HeroRecordViews *)hero_us)->f[0x1A0 / 4] = ((HeroRecordViews *)hero_us)->f[0x494 / 4];
            ((HeroRecordViews *)hero_us)->q[0x190 / 16] = ((HeroRecordViews *)hero_us)->q[0x450 / 16];
            hero_turn_towards(0, 0.04f, 0.2f, 0.11635529f);
        }
        if (((HeroRecordViews *)hero_us)->i[0x4A4 / 4] != 3) {
            ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = ((HeroRecordViews *)hero_us)->f[0x4A8 / 4];
        } else {
            ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = 0.0f;
        }
        blocked = 0;
        if (D_L08_001D673C_004CEAF0 == 0 && ((HeroRecordViews *)hero_us)->f[0x33C / 4] < 3.0f
            && ((HeroRecordViews *)hero_us)->i[0x1B8 / 4] >= 14) {
            func_00388880(&v0, hero_us + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, hero_us + 0x80);
            v0.z = ((HeroRecordViews *)hero_us)->f[0x308 / 4];
            v10 = v0;
            v20 = v0;
            v10.z += 2.0f;
            v20.z -= 3.0f;
            if (func_003CE740(&v10, &v20, 2, 0, 0) == 0) {
                func_00388880(&v0, hero_us + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, hero_us + 0x80);
                v0.z = ((HeroRecordViews *)hero_us)->f[0x308 / 4];
                v30 = v0;
                v40 = v0;
                v30.z += 2.0f;
                v40.z -= 3.0f;
                if (func_003CE740(&v30, &v40, 2, 0, 0) == 0) {
                    ((HeroRecordViews *)hero_us)->f[0x4AC / 4] = 0.0f;
                    blocked = 1;
                }
            }
        }
        if (((HeroRecordViews *)hero_us)->b[0x4FD] != 0) {
            if (blocked == 0) {
                f32 k = ((HeroRecordViews *)hero_us)->f[0x2838 / 4] * 0.09166667f;
                if (k < 0.033333335f) {
                    k = 0.033333335f;
                }
                func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x4AC / 4], k, 0.0130555555f);
                ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = ((HeroRecordViews *)hero_us)->f[0x174 / 4];
            }
        } else if (((HeroRecordViews *)hero_us)->b[0x46E] != 0 && ((HeroRecordViews *)hero_us)->h[0x47E / 2] < 12) {
            func_003BEBF8(&((HeroRecordViews *)hero_us)->f[0x4AC / 4], 0.0f, 0.0022222223f);
        } else if (blocked == 0) {
            func_003BEBF8((f32 *)flip_speed_us, 0.07f, 0.0022222223f);
        }
        if (((HeroRecordViews *)hero_us)->b[0x25F4] == 0) {
            ((HeroRecordViews *)hero_us)->f[0xF0 / 4] = func_00388960(((HeroRecordViews *)hero_us)->f[0x490 / 4]) * ((HeroRecordViews *)hero_us)->f[0x4AC / 4];
            ((HeroRecordViews *)hero_us)->f[0xF4 / 4] = func_00388978(((HeroRecordViews *)hero_us)->f[0x490 / 4]) * ((HeroRecordViews *)hero_us)->f[0x4AC / 4];
        } else {
            hero_frame_set_length_xy(&v0, hero_us + 0x440, ((HeroRecordViews *)hero_us)->f[0x4AC / 4]);
            hero_set_up_component(&v0, &v0, 0.0f);
            hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
            vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
        }
        if (((HeroRecordViews *)hero_us)->b[0x25F4] == 0 && ((HeroRecordViews *)hero_us)->b[0x4FD] == 0) {
            f32 s = ((HeroRecordViews *)hero_us)->f[0x4A8 / 4]
                  * func_00388978(func_00389468(((HeroRecordViews *)hero_us)->f[0x494 / 4], ((HeroRecordViews *)hero_us)->f[0x490 / 4]));
            ((HeroRecordViews *)hero_us)->f[0xF0 / 4] += func_00388960(((HeroRecordViews *)hero_us)->f[0x494 / 4]) * s;
            ((HeroRecordViews *)hero_us)->f[0xF4 / 4] += func_00388978(((HeroRecordViews *)hero_us)->f[0x494 / 4]) * s;
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_004D2DC8 *)(hero_us + 0x160) = *(u128_004D2DC8 *)(hero_us + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *target = hero_us + 0x190;

        ((HeroRecordViews *)hero_us)->f[0x1A0 / 4] = ((HeroRecordViews *)hero_us)->f[0x4CC / 4];
        ((HeroRecordViews *)hero_us)->q[0x190 / 16] = ((HeroRecordViews *)hero_us)->q[0x4C0 / 16];
        if (((HeroRecordViews *)hero_us)->i[0x1B8 / 4] >= 10) {
            hero_turn_towards(-1, 0.042f, 0.2f, 0.19780399f);
        }
        if (((HeroRecordViews *)hero_us)->i[0x1B8 / 4] >= 9) {
            if (((HeroRecordViews *)hero_us)->h[0x368 / 2] == 0) {
                ((HeroRecordViews *)hero_us)->f[0xF0 / 4] = func_00388960(((HeroRecordViews *)hero_us)->f[0x1A0 / 4]) * 0.08166667f;
                ((HeroRecordViews *)hero_us)->f[0xF4 / 4] = func_00388978(((HeroRecordViews *)hero_us)->f[0x1A0 / 4]) * 0.08166667f;
            } else {
                    hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, 0.0f);
                func_00388830(&v0, target, 0.08166667f);
                vec_add_ab(hero_us + 0xF0, hero_us + 0xF0, &v0);
            }
        }
        ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = ((HeroRecordViews *)hero_us)->f[0x174 / 4];
    } else if (state == 0x86 && D_L08_001D673C_004CEAF0 == 0) {
        hero_turn_towards(0, 0.04f, 0.2f, ((HeroRecordViews *)hero_us)->f[0x464 / 4]);
        ((HeroRecordViews *)hero_us)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 speed;

        {
        f32 a;

        *(u128_004D2DC8 *)&v0 = ((HeroRecordViews *)hero_us)->q[0x190 / 16];
        a = ((HeroRecordViews *)hero_us)->f[0x1A0 / 4];

        if (((HeroRecordViews *)hero_us)->h[0x1434 / 2] != 0
            || (((HeroRecordViews *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            ((HeroRecordViews *)hero_us)->f[0x1A0 / 4] = D_L08_001E1D40_004CEAF0.x18;
            ((HeroRecordViews *)hero_us)->q[0x190 / 16] = D_L08_001E1D40_004CEAF0.x380;
        }
        hero_turn_towards(0, 0.04f, 0.2f, ((HeroRecordViews *)hero_us)->f[0x464 / 4]);
        if (((HeroRecordViews *)hero_us)->h[0x1434 / 2] != 0
            || (((HeroRecordViews *)hero_us)->i[0x16B0 / 4] == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            ((HeroRecordViews *)hero_us)->f[0x1438 / 4] = a;
            ((HeroRecordViews *)hero_us)->q[0x1420 / 16] = *(u128_004D2DC8 *)&v0;
            ((HeroRecordViews *)hero_us)->f[0x1A0 / 4] = a;
            ((HeroRecordViews *)hero_us)->q[0x190 / 16] = *(u128_004D2DC8 *)&v0;
        }
        }
        hero_push_decay(0.7f, 0.0f);
        *(u128_004D2DC8 *)(hero_us + 0x160) = *(u128_004D2DC8 *)(hero_us + 0x160 + 0x880);
        speed = 0.0055555557f;
        if (((HeroRecordViews *)hero_us)->f[0x1B0 / 4] < D_L08_001DBCD8_004CEAF0 * 0.016666668f * 0.2f) {
            if (((HeroRecordViews *)hero_us)->i[0x25CC / 4] == 2) {
                f32 rate;

                rate = ((HeroRecordViews *)hero_us)->f[0xA04 / 4];
                a54 = hero_frame_length_xy(hero_us + 0xF0);
                func_003BEBF8(&a54, 0.0f, rate);
                hero_frame_set_length_xy(hero_us + 0xF0, hero_us + 0xF0, a54);
                return;
            }
            if (((HeroRecordViews *)hero_us)->h[0x36A / 2] != 0) {
                speed = 0.0030555557f;
            } else if (((HeroRecordViews *)hero_us)->h[0x4F4 / 2] != 0) {
                speed = 0.00055555557f;
            } else {
                speed = 0.0022222223f;
            }
        }
        hero_velocity_steer(speed);
    }
}
/* localdecomp:end func_L08_004CEAF0 */
