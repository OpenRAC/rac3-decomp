#include "common.h"
#include "vu0.h"

typedef int u128_00500CF8 __attribute__((mode(TI)));
typedef union { u8 b[0x2900]; s8 c[0x2900]; s16 h[0x1480]; u16 uh[0x1480]; s32 i[0xA40]; f32 f[0xA40]; u128_00500CF8 q[0x290]; } Hero_00500CF8;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_00500CF8;
typedef struct { u8 x0[0x18]; f32 x18; u8 x1C[0x364]; u128_00500CF8 x380; } S_1E22C0_00500CF8;

/* localdecomp:start func_L04_00500CF8 */


extern char D_001A4BE0[];
extern char D_001A4CD0[];
extern char D_001A4D40[];
extern char D_001A508C[];
extern s32 D_L04_001D673C;
extern f32 D_L04_001DBC98;

extern S_1E22C0_00500CF8 D_L04_001E2840;

extern void func_L01_004EE850(s32, f32);
extern void func_L04_00500298(f32);
extern void func_L01_004F0558(f32, f32);
extern void func_L01_004EF128(f32, f32);
extern void func_L01_004EEDD0(s32, f32, f32, f32);
extern void func_L01_004EE388(void);
extern void func_L01_004EF6F0(void *, void *, f32, f32, s32);
extern void func_L01_00511588(void *, void *, f32);
extern void func_L01_00511178(void *, void *, f32);
extern f32 func_L01_00511408(void *);
extern void func_L01_00511508(void *, void *, f32);
extern void func_L01_004E5290(f32, f32, f32);
extern void func_0038CFB8(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00448728(f32 *, f32, void *, f32, f32, f32, s32);
extern f32 func_0038DB00(f32, f32);
extern s32 func_003D5630(void);

/* Sets the hero's speed, heading and turning for the frame according to his state, with special
   handling for the flip (state 0xB) and a general stick-driven case that slows him when no other
   state applies. */
void func_L04_00500CF8(void) {
    V4_00500CF8 v0;
    V4_00500CF8 near_top;
    V4_00500CF8 near_bottom;
    V4_00500CF8 far_top;
    V4_00500CF8 far_bottom;
    f32 a50;
    f32 level_speed;
    s32 state = ((Hero_00500CF8 *)D_001A4BE0)->i[0x25C4 / 4];

    if (state == 0xA2) {
        func_L01_004EE850(0, 0.194f);
        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x98 / 4];
        func_L04_00500298(0.028f);
        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x174 / 4];
    } else if (state == 0xA) {
        func_L01_004F0558(0.7f, 0.0f);
        ((Hero_00500CF8 *)D_001A4BE0)->q[0x160 / 16] = ((Hero_00500CF8 *)D_001A4BE0)->q[0x9E0 / 16];
        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x174 / 4];
    } else if (state == 0x10) {
        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] >= 46) {
            func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x4F0 / 4], 0.010000001f, 0.0028000001f);
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] < 46) {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B0 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x424 / 4];
        } else {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B0 / 4] = 0.07000001f;
        }
        func_L01_004EF128(0.0176f, 0.018000001f);
        func_L01_00511588(D_001A4CD0, D_001A4CD0, 0.0f);
        func_L01_00511178(D_001A4CD0, D_001A4CD0, ((Hero_00500CF8 *)D_001A4CD0)->f[0xC4 / 4]);
    } else if (state == 0x1B) {
        f32 anim_frame;

        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] >= 34) {
            func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.30019665f);
            func_L04_00500298(0.008f);
        }
        anim_frame = ((Hero_00500CF8 *)D_001A4BE0)->f[0xC18 / 4];
        if (13.0f <= anim_frame && anim_frame <= 30.0f) {
            if (anim_frame > 27.0f) {
                func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4], 0.040000003f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4];
        v0.z = func_0038CE68(D_001A4BE0 + 0xF0, D_001A4BE0 + 0x20);
        func_0038D000(D_001A4BE0 + 0xF0, &v0, D_001A4BE0);
    } else if (state == 0x48) {
        f32 anim_frame;

        anim_frame = ((Hero_00500CF8 *)D_001A4BE0)->f[0xC18 / 4];
        if (5.0f <= anim_frame && anim_frame <= 18.0f) {
            if (anim_frame > 15.0f) {
                func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4], 0.0f, 0.0032000002f);
            } else {
                func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4], 0.025000002f, 0.0032000002f);
            }
        }
        v0.y = 0.0f;
        v0.x = ((Hero_00500CF8 *)D_001A4BE0)->f[0x48C / 4];
        v0.z = func_0038CE68(D_001A4BE0 + 0xF0, D_001A4BE0 + 0x20);
        func_0038D000(D_001A4BE0 + 0xF0, &v0, D_001A4BE0);
    } else if (state == 0xB) {
        s32 no_floor;

        if (((Hero_00500CF8 *)D_001A4BE0)->h[0x1434 / 2] != 0
            || (((Hero_00500CF8 *)D_001A4BE0)->i[0x16B0 / 4] == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
            func_L01_004EE388();
        } else {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x494 / 4];
            ((Hero_00500CF8 *)D_001A4BE0)->q[0x190 / 16] = ((Hero_00500CF8 *)D_001A4BE0)->q[0x450 / 16];
            func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, 0.13962635f);
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x4A4 / 4] != 3) {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x4A8 / 4];
        } else {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = 0.0f;
        }
        no_floor = 0;
        if (D_L04_001D673C == 0 && ((Hero_00500CF8 *)D_001A4BE0)->f[0x33C / 4] < 3.0f
            && ((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] >= 12) {
            /* Looks for floor a short and a long way ahead; with neither, the flip gets no
               forward speed. */
            func_0038CFB8(&v0, D_001A4BE0 + 0x110, 0.57f);
            vec_add_ab(&v0, &v0, D_001A4BE0 + 0x80);
            v0.z = ((Hero_00500CF8 *)D_001A4BE0)->f[0x308 / 4];
            near_top = v0;
            near_bottom = v0;
            near_top.z += 2.0f;
            near_bottom.z -= 3.0f;
            if (func_003D3CB0(&near_top, &near_bottom, 2, 0, 0) == 0) {
                func_0038CFB8(&v0, D_001A4BE0 + 0x110, 5.5f);
                vec_add_ab(&v0, &v0, D_001A4BE0 + 0x80);
                v0.z = ((Hero_00500CF8 *)D_001A4BE0)->f[0x308 / 4];
                far_top = v0;
                far_bottom = v0;
                far_top.z += 2.0f;
                far_bottom.z -= 3.0f;
                if (func_003D3CB0(&far_top, &far_bottom, 2, 0, 0) == 0) {
                    ((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4] = 0.0f;
                    no_floor = 1;
                }
            }
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->b[0x4FD] != 0) {
            if (no_floor == 0) {
                f32 flip_target = ((Hero_00500CF8 *)D_001A4BE0)->f[0x2838 / 4] * 0.11000001f;
                if (flip_target < 0.040000003f) {
                    flip_target = 0.040000003f;
                }
                func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4], flip_target, 0.018800002f);
                ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x174 / 4];
            }
        } else if (((Hero_00500CF8 *)D_001A4BE0)->b[0x46E] != 0 && ((Hero_00500CF8 *)D_001A4BE0)->h[0x47E / 2] < 10) {
            func_003C4138(&((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4], 0.0f, 0.0032000002f);
        } else if (no_floor == 0) {
            func_003C4138((f32 *)D_001A508C, 0.084f, 0.0032000002f);
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->b[0x25F4] == 0) {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0xF0 / 4] = func_0038D098(((Hero_00500CF8 *)D_001A4BE0)->f[0x490 / 4]) * ((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4];
            ((Hero_00500CF8 *)D_001A4BE0)->f[0xF4 / 4] = func_0038D0B0(((Hero_00500CF8 *)D_001A4BE0)->f[0x490 / 4]) * ((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4];
        } else {
            func_L01_00511588(&v0, D_001A4BE0 + 0x440, ((Hero_00500CF8 *)D_001A4BE0)->f[0x4AC / 4]);
            func_L01_00511508(&v0, &v0, 0.0f);
            func_L01_00511588(D_001A4BE0 + 0xF0, D_001A4BE0 + 0xF0, 0.0f);
            vec_add_ab(D_001A4BE0 + 0xF0, D_001A4BE0 + 0xF0, &v0);
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->b[0x25F4] == 0 && ((Hero_00500CF8 *)D_001A4BE0)->b[0x4FD] == 0) {
            f32 side_speed = ((Hero_00500CF8 *)D_001A4BE0)->f[0x4A8 / 4]
                  * func_0038D0B0(func_0038DBA0(((Hero_00500CF8 *)D_001A4BE0)->f[0x494 / 4], ((Hero_00500CF8 *)D_001A4BE0)->f[0x490 / 4]));
            ((Hero_00500CF8 *)D_001A4BE0)->f[0xF0 / 4] += func_0038D098(((Hero_00500CF8 *)D_001A4BE0)->f[0x494 / 4]) * side_speed;
            ((Hero_00500CF8 *)D_001A4BE0)->f[0xF4 / 4] += func_0038D0B0(((Hero_00500CF8 *)D_001A4BE0)->f[0x494 / 4]) * side_speed;
        }
        func_L01_004F0558(0.7f, 0.0f);
        *(u128_00500CF8 *)(D_001A4BE0 + 0x160) = *(u128_00500CF8 *)(D_001A4BE0 + 0x160 + 0x880);
    } else if (state == 0x11) {
        char *move_dir = D_001A4BE0 + 0x190;

        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x4CC / 4];
        ((Hero_00500CF8 *)D_001A4BE0)->q[0x190 / 16] = ((Hero_00500CF8 *)D_001A4BE0)->q[0x4C0 / 16];
        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] >= 8) {
            func_L01_004EEDD0(-1, 0.060480002f, 0.28800002f, 0.23736478f);
        }
        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x1B8 / 4] >= 7) {
            if (((Hero_00500CF8 *)D_001A4BE0)->h[0x368 / 2] == 0) {
                ((Hero_00500CF8 *)D_001A4BE0)->f[0xF0 / 4] = func_0038D098(((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4]) * 0.09800001f;
                ((Hero_00500CF8 *)D_001A4BE0)->f[0xF4 / 4] = func_0038D0B0(((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4]) * 0.09800001f;
            } else {
                    func_L01_00511588(D_001A4BE0 + 0xF0, D_001A4BE0 + 0xF0, 0.0f);
                func_0038CF68(&v0, move_dir, 0.09800001f);
                vec_add_ab(D_001A4BE0 + 0xF0, D_001A4BE0 + 0xF0, &v0);
            }
        }
        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = ((Hero_00500CF8 *)D_001A4BE0)->f[0x174 / 4];
    } else if (state == 0x86 && D_L04_001D673C == 0) {
        func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, ((Hero_00500CF8 *)D_001A4BE0)->f[0x464 / 4]);
        ((Hero_00500CF8 *)D_001A4BE0)->f[0x1B4 / 4] = 0.0f;
    } else {
        f32 accel;

        if (((Hero_00500CF8 *)D_001A4BE0)->i[0x25C4 / 4] == 0x2C) {
            f32 yaw;
            f32 turn_left;

            yaw = ((Hero_00500CF8 *)D_001A4BE0)->f[0x98 / 4];
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A8 / 4] = func_L01_00448728(&yaw, ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4], D_001A4BE0 + 0x1A4, 0.02592f, 0.28800002f, 0.14660767f, 0);
            turn_left = func_0038DB00(yaw, ((Hero_00500CF8 *)D_001A4BE0)->f[0x98 / 4]);
            func_L01_004E5290(0.0f, 0.0f, turn_left);
        } else {
        f32 move_yaw;

        *(u128_00500CF8 *)&v0 = ((Hero_00500CF8 *)D_001A4BE0)->q[0x190 / 16];
        move_yaw = ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4];

        if (((Hero_00500CF8 *)D_001A4BE0)->h[0x1434 / 2] != 0
            || (((Hero_00500CF8 *)D_001A4BE0)->i[0x16B0 / 4] == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4] = D_L04_001E2840.x18;
            ((Hero_00500CF8 *)D_001A4BE0)->q[0x190 / 16] = D_L04_001E2840.x380;
        }
        func_L01_004EEDD0(0, 0.057600003f, 0.28800002f, ((Hero_00500CF8 *)D_001A4BE0)->f[0x464 / 4]);
        if (((Hero_00500CF8 *)D_001A4BE0)->h[0x1434 / 2] != 0
            || (((Hero_00500CF8 *)D_001A4BE0)->i[0x16B0 / 4] == 1 && func_L01_004606E8(0x28, 2, 0, 0) != 0)) {
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1438 / 4] = move_yaw;
            ((Hero_00500CF8 *)D_001A4BE0)->q[0x1420 / 16] = *(u128_00500CF8 *)&v0;
            ((Hero_00500CF8 *)D_001A4BE0)->f[0x1A0 / 4] = move_yaw;
            ((Hero_00500CF8 *)D_001A4BE0)->q[0x190 / 16] = *(u128_00500CF8 *)&v0;
        }
        }
        func_L01_004F0558(0.7f, 0.0f);
        *(u128_00500CF8 *)(D_001A4BE0 + 0x160) = *(u128_00500CF8 *)(D_001A4BE0 + 0x160 + 0x880);
        accel = 0.008f;
        if (((Hero_00500CF8 *)D_001A4BE0)->f[0x1B0 / 4] < D_L04_001DBC98 * 0.020000001f * 0.2f) {
            if (((Hero_00500CF8 *)D_001A4BE0)->i[0x25CC / 4] == 2) {
                f32 decel;

                decel = ((Hero_00500CF8 *)D_001A4BE0)->f[0xA04 / 4];
                level_speed = func_L01_00511408(D_001A4BE0 + 0xF0);
                func_003C4138(&level_speed, 0.0f, decel);
                func_L01_00511588(D_001A4BE0 + 0xF0, D_001A4BE0 + 0xF0, level_speed);
                return;
            }
            if (((Hero_00500CF8 *)D_001A4BE0)->h[0x36A / 2] != 0) {
                accel = 0.0044f;
            } else if (((Hero_00500CF8 *)D_001A4BE0)->h[0x4F4 / 2] != 0) {
                accel = 0.00080000004f;
            } else {
                accel = 0.0032000002f;
            }
        }
        func_L04_00500298(accel);
    }
}
/* localdecomp:end func_L04_00500CF8 */
