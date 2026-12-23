#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L24_003A76B8 */
/* Adjusts the aim lift in pvars+0x98C by 0.01 from the held directions (up or left raise it,
   down or right lower it), kept between 0.5 and 0.9. */
void func_L24_003A76B8(void *moby, u8 *pvars, s32 dpad_x, s32 dpad_y)
{
    if (dpad_y == -1 || dpad_x == 1) {
        f32 v = *(f32 *)(pvars + 0x98C) + 0.01f;
        *(f32 *)(pvars + 0x98C) = v;
        if (v > 0.9f) {
            *(f32 *)(pvars + 0x98C) = 0.9f;
        }
    }
    if (dpad_x == -1 || dpad_y == 1) {
        f32 v = *(f32 *)(pvars + 0x98C) - 0.01f;
        *(f32 *)(pvars + 0x98C) = v;
        if (v < 0.5f) {
            *(f32 *)(pvars + 0x98C) = 0.5f;
        }
    }
}
/* localdecomp:end func_L24_003A76B8 */

/* localdecomp:start func_L24_003A7750 */
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    u8 pad2C[4];
} S_3A7750;
extern S_3A7750 D_L24_002B9460[];
extern u8 *D_L24_001DF51C;
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L07_003E3C90(void *, void *, void *, s32, s32, s32, f32, f32, f32);

/* Launches a projectile from above the moby, along a mix of two of its axes set by the aim lift;
   its size grows with the power level in pvars+0x980. */
void func_L24_003A7750(u8 *moby, u8 *pvars) {
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 size = 8.0f;
    f32 size2 = 0.6f;
    u8 *mobys = D_L24_001DF51C;
    s32 power_level;
    *(vu0_q *)c = *(vu0_q *)(mobys + (*(s32 *)(pvars + 0x988) << 8) + 0x10);
    *(vu0_q *)muzzle = *(vu0_q *)(moby + 0x10);
    muzzle[2] += 3.5f;
    func_0038CDF8(velocity, moby + 0xC0, moby + 0xE0, *(f32 *)(pvars + 0x98C));
    func_0038CF68(velocity, velocity, 0.120000005f);
    power_level = *(s32 *)(pvars + 0x980);
    if (power_level != 0) {
        f32 power_scale = D_L24_002B9460[power_level - 1].f28;
        size = power_scale * size;
        size2 = power_scale * size2;
    }
    func_L07_003E3C90(moby, muzzle, velocity, 0x10001, 0x1A1, 0, size, size2, -0.0024f);
}
/* localdecomp:end func_L24_003A7750 */

/* localdecomp:start func_L24_003A7870 */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Turns the moby's joint layer towards the moby in pvars+0x988, with yaw limited to 90 degrees
   either side and pitch to 30, then drives the joint springs. A non-zero flag also adds a fixed
   tilt of -0.21 rad. */
void func_L24_003A7870(u8 *moby, u8 *pvars, s32 add_tilt) {
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 to_target[4] __attribute__((aligned(16)));
    f32 c[4] __attribute__((aligned(16)));
    f32 yaw;
    f32 pitch;
    *(vu0_q *)target_pos = *(vu0_q *)(D_L24_001DF51C + (*(s32 *)(pvars + 0x988) << 8) + 0x10);
    vec_sub_ab(to_target, c, target_pos);
    yaw = func_0038DB00(func_0038D160(to_target[0], to_target[1]), *(f32 *)(moby + 0xF8));
    pitch = -func_0038D160(func_0038CED8(to_target), to_target[2]);
    if (yaw > 1.5707964f) {
        yaw = 1.5707964f;
    } else if (yaw < -1.5707964f) {
        yaw = -1.5707964f;
    }
    if (pitch > 0.5235988f) {
        pitch = 0.5235988f;
    } else if (pitch < -0.5235988f) {
        pitch = -0.5235988f;
    }
    qzero(pvars + 0x9F0);
    *(f32 *)(pvars + 0x2A4) = pitch;
    *(f32 *)(pvars + 0x2A8) = yaw * 0.5f;
    if (add_tilt != 0) {
        *(f32 *)(pvars + 0x9F8) = -0.20943952f;
    }
    func_L01_0044E850(moby, pvars + 0x990, 3, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L24_003A7870 */

/* localdecomp:start func_L24_003A79F0 */
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_003B1750(u8 *, void *, void *, f32, s32, s32, s32, f32, s32);

/* With a power level of 1 or more, fires a Galactic Ranger style shot from point 1 of the moby,
   aimed along its +0xC0 axis and slightly down, using that level's table entry. */
void func_L24_003A79F0(u8 *moby, u8 *pvars) {
    f32 muzzle[4] __attribute__((aligned(16)));
    f32 direction[4] __attribute__((aligned(16)));
    s32 power_level;
    *(vu0_q *)direction = *(vu0_q *)(moby + 0xC0);
    direction[2] += -0.2f;
    func_003C2F58(moby, 1, muzzle);
    power_level = *(s32 *)(pvars + 0x980);
    if (power_level != 0) {
        func_L01_003B1750(moby, muzzle, direction, D_L24_002B9460[power_level - 1].f14, D_L24_002B9460[power_level - 1].f18,
                          D_L24_002B9460[power_level - 1].f1C, D_L24_002B9460[power_level - 1].f20,
                          D_L24_002B9460[power_level - 1].f24, D_L24_002B9460[power_level - 1].f18);
    }
}
/* localdecomp:end func_L24_003A79F0 */
