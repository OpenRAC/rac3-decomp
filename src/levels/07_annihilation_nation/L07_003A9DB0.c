#include "common.h"

/* localdecomp:start func_L07_003A9DB0 */
extern void func_L07_003AA228(u8 *);
extern void func_L07_003AA458(u8 *);
extern s32 func_L01_0045A9F0(void *);
extern s32 func_0038CB00(void *);
extern void func_L07_003AAA50(void *, s32);
extern void func_L01_0045A748(void *, void *);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L07_00331008(void *, void *);
extern void func_L07_003AADB0(void *, f32);
extern f32 func_0038CF38(void *, void *);
extern s16 func_L07_00334408(void *);
extern s32 func_L07_003346D8(void *);
extern void func_L07_00334588(void *);
extern void func_L07_003AAF98(void *);
extern void func_L07_003AB200(void *);
extern void func_L07_003AB4B8(void *);
extern void func_L07_003AB2B0(void *);
extern void func_L07_003AB678(void *);
extern void func_L07_003AB918(void);
extern void func_L01_00404808(void *, void *);

/* Update of the arena's beam-firing enemy. It runs the state machine: walk into the arena, wait
   for the group's attack token, close in on the target, take a place in the attack queue, wind
   up, aim, fire the beam and recover. */
void func_L07_003A9DB0(u8 *moby) {
    u8 *pvars;
    f32 distance;

    if (moby[0x20] == 0) {
        func_L07_003AA228(moby);
    }
    func_L07_003AA458(moby);
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045A9F0(moby);
        if (func_0038CB00(pvars + 0x24E) != 0) {
            func_L07_003AAA50(moby, 3);
        }
        break;
    case 3:
        func_L01_0045A9F0(moby);
        func_L07_003AAA50(moby, 4);
        break;
    case 4:
        func_L01_0045A748(moby, *(u8 **)(pvars + 0x240) + 0x10);
        if (func_L01_0040E570(*(u8 **)(pvars + 0x240) + 0x10, moby + 0x10) < 484.0f) {
            pvars[0x25E] = 1;
            func_L07_003AAA50(moby, 6);
        }
        break;
    case 5:
        func_L01_0045A9F0(moby);
        if (func_L01_00454370(moby, pvars + 0x70) & 2) {
            if (pvars[0x25E] != 0) {
                func_L07_003AAA50(moby, 6);
            } else {
                func_L07_003AAA50(moby, 4);
            }
        }
        break;
    case 6:
        func_L01_0045A9F0(moby);
        if (func_L07_00331008(*(u8 **)(pvars + 0x240), moby) != 0) {
            if (func_L01_0040E570(moby + 0x10, pvars + 0x130) < 196.0f) {
                func_L07_003AAA50(moby, 8);
            } else {
                func_L07_003AAA50(moby, 7);
            }
        } else {
            func_L07_003AAA50(moby, 0xE);
        }
        break;
    case 7:
        func_L07_003AADB0(moby, 5.0f);
        if (func_L07_00331008(*(u8 **)(pvars + 0x240), moby) != 0) {
            if (func_L01_0040E570(moby + 0x10, pvars + 0x130) < 100.0f) {
                func_L07_003AAA50(moby, 8);
            }
        } else {
            func_L07_003AAA50(moby, 6);
        }
        break;
    case 8:
        func_L07_003AADB0(moby, 8.0f);
        if (func_L07_00331008(*(u8 **)(pvars + 0x240), moby) != 0) {
            distance = func_0038CF38(moby + 0x10, pvars + 0x130);
            if (14.0f < distance) {
                func_L07_003AAA50(moby, 7);
            } else if (func_0038CB00(pvars + 0x530) != 0) {
                if (distance < 10.0f) {
                    *(s16 *)(pvars + 0x24C) = func_L07_00334408(moby);
                    if (func_L07_003346D8(moby) != 0) {
                        func_L07_003AAA50(moby, 9);
                    }
                }
            }
        } else {
            func_L07_00334588(moby);
            func_L07_003AAA50(moby, 6);
        }
        break;
    case 9:
        func_L01_0045A9F0(moby);
        if (moby[0x60] & 2) {
            func_L07_003AAA50(moby, 0xA);
        }
        break;
    case 10:
        func_L01_0045A9F0(moby);
        func_L07_003AAF98(moby);
        func_L07_003AB200(moby);
        func_L07_003AB4B8(moby);
        if (func_0038CB00(pvars + 0x530) != 0) {
            func_L07_003AAA50(moby, 0xB);
        }
        break;
    case 11:
        func_L01_0045A9F0(moby);
        func_L07_003AB200(moby);
        *(f32 *)(pvars + 0x538) += 0.12000000476837158f;
        if (*(f32 *)(pvars + 0x538) > 1.0f) {
            *(f32 *)(pvars + 0x538) = 1.0f;
        }
        *(f32 *)(pvars + 0x534) += 0.19200000166893005f;
        if (*(f32 *)(pvars + 0x534) > 1.0f) {
            *(f32 *)(pvars + 0x534) -= 1.0f;
        }
        func_L07_003AB2B0(moby);
        func_L07_003AB678(moby);
        func_L01_00404808((void *)func_L07_003AB918, moby);
        if (func_0038CB00(pvars + 0x530) != 0) {
            func_L07_003AAA50(moby, 0xC);
        }
        break;
    case 12:
        func_L07_003AADB0(moby, 8.0f);
        if (moby[0x60] & 2) {
            func_L07_00334588(moby);
            if (pvars[0x532] != 0) {
                func_L07_003AAA50(moby, 0xD);
            } else {
                *(s16 *)(pvars + 0x530) = 0x32;
                func_L07_003AAA50(moby, 6);
            }
        }
        break;
    case 13:
        func_L07_003AADB0(moby, 8.0f);
        if (moby[0x60] & 2) {
            func_L07_003AAA50(moby, 6);
        }
        break;
    case 14:
        func_L07_003AADB0(moby, 12.0f);
        if (func_L07_00331008(*(u8 **)(pvars + 0x240), moby) != 0) {
            func_L07_003AAA50(moby, 6);
        }
        break;
    }
}
/* localdecomp:end func_L07_003A9DB0 */

/* localdecomp:start func_L07_003AA228 */
extern s32 func_L07_003C1AF8(void);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
void func_L07_003AA9C0(void *);
void func_L07_003AAA08(void *);

/* Initializes the beam enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks,
   then resets it. */
void func_L07_003AA228(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 mode = func_L07_003C1AF8();
    u8 *health_block = pvars + 0x30;
    f32 scale = func_L07_003C1B40(mode);
    *(s16 *)(health_block + 4) = *(s16 *)(pvars + 0x34) * scale;
    *(f32 *)(pvars + 0x30) = *(s16 *)(health_block + 4);
    health_block[0x14] = pvars[0x44] * scale;
    health_block[0x15] = pvars[0x45] * scale;
    health_block[0x16] = pvars[0x46] * scale;
    if (mode == 1 || mode == 3) func_L01_00446058(moby, 0x1D8A, 0x19BD);
    health_block[0x28] = 20;
    health_block[0x2A] = 14;
    *(f32 *)(health_block + 0x10) = 1.0f;
    health_block[0xF] = 0;
    health_block[9] = 0;
    *(f32 *)(pvars + 0xA0) = 1.0f;
    *(f32 *)(pvars + 0xA4) = 0.5f;
    *(f32 *)(pvars + 0xAC) = 0.15f;
    *(f32 *)(pvars + 0x158) = 0.5f;
    pvars[0xB8] = 255;
    pvars[0x80] = 5;
    *(f32 *)(pvars + 0x120) = 1.0f;
    *(s32 *)(pvars + 0x124) |= 1;
    *(f32 *)(pvars + 0x150) = 0.9749999642372131f;
    *(f32 *)(pvars + 0x154) = 0.15f;
    *(f32 *)(pvars + 0x15C) = 0.5f;
    *(f32 *)(pvars + 0x160) = 3.1415927f;
    *(f32 *)(pvars + 0x180) = 0.7853982f;
    *(f32 *)(pvars + 0x17C) = 0.003920000046491623f;
    *(s32 *)(pvars + 0x23C) = 0;
    *(void (**)(void *))(pvars + 0x244) = func_L07_003AAA08;
    *(void (**)(void *))(pvars + 0x248) = func_L07_003AA9C0;
    pvars[0x25D] = 1;
    *(s16 *)(pvars + 0x24C) = -1;
    pvars[0x25F] = 7;
    func_L01_0045BD78(moby, 0.0014000000664964318f, 0.07000000774860382f, 0.005026548635214567f, 0.12566371262073517f);
    func_L07_003AA9C0(moby);
}
/* localdecomp:end func_L07_003AA228 */

/* localdecomp:start func_L07_003AA458 */
#include "vu0.h"

extern u8 D_L07_001D66B0[8];
__asm__(".extern D_L07_001D66B0, 16");
extern u8 D_L07_001E1EC0[];
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_L07_003315B0(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern void func_L07_003333F8(s32, f32, f32);
extern void func_L07_00334588(void *);
extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
extern void func_L07_00331158(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CF38(void *, void *);
extern void func_L07_004522E8(void *, s32, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_00446780(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Per-frame upkeep of the beam enemy: explodes it when its health is gone, reports damage to the
   controller, turns the torso towards the target, rolls the lower joint, turns the head to watch
   its look target and applies contact damage. */
void func_L07_003AA458(u8 *moby) {
    f32 point[4] __attribute__((aligned(16)));
    u8 *pvars;
    u8 *target;
    f32 health_before;
    f32 angle;
    f32 yaw;
    f32 distance;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1) {
        return;
    }
    health_before = *(f32 *)(pvars + 0x30);
    if (health_before <= 0.0f) {
        *(vu0_q *)point = *(vu0_q *)(moby + 0x10);
        point[2] = point[2] + *(f32 *)(pvars + 0x40);
        func_L01_003303B8(point, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x3FF, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L07_003315B0(moby);
        func_003A52A0(8, 0, moby);
        return;
    }
    if (func_L01_00452FB0(moby, pvars + 0x70, 0, 0, 0) != 0) {
        func_L07_003333F8(*(s32 *)(pvars + 0x240), health_before, *(f32 *)(pvars + 0x30));
        *(s32 *)(pvars + 0x188) = *(s32 *)(pvars + 0x188) & ~0x10;
        func_L07_00334588(moby);
    }
    if (*(s32 *)(pvars + 0x228) == 1) {
        qzero(point);
        func_L01_00446A70(moby, moby, 0x10000, point, point, (f32)*(s16 *)(pvars + 0x34));
    } else if (pvars[0x5E] != 0 || pvars[0x60] != 0 || pvars[0x3E] == 2) {
        func_L07_003315B0(moby);
        return;
    }
    func_L07_00331158(moby);
    if ((*(s32 *)(pvars + 0x188) & 0x10) != 0) {
        if (moby[0x20] == 0xB) {
            yaw = func_0038D160(*(f32 *)(pvars + 0x520) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x524) - *(f32 *)(moby + 0x14));
        } else {
            yaw = func_0038D160(*(f32 *)(pvars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x134) - *(f32 *)(moby + 0x14));
        }
        angle = func_0038DB00(yaw, *(f32 *)(moby + 0xF8));
        *(f32 *)(pvars + 0x2C8) = angle;
        if (angle > 1.5707964f) {
            *(f32 *)(pvars + 0x2C8) = 1.5707964f;
        } else if (angle < -1.5707964f) {
            *(f32 *)(pvars + 0x2C8) = -1.5707964f;
        }
    }
    func_L01_0044E850(moby, pvars + 0x260, 2, 0.01f * 1.44f, 0.3f * 1.44f);
    *(f32 *)(pvars + 0x344) = *(f32 *)(pvars + 0x53C);
    func_L01_0044E850(moby, pvars + 0x2E0, 5, 0.03f * 1.44f, 0.3f * 1.44f);
    func_L01_0044E850(moby, pvars + 0x360, 3, 0.03f * 1.44f, 0.3f * 1.44f);
    func_L01_0044E850(moby, pvars + 0x3E0, 4, 0.03f * 1.44f, 0.3f * 1.44f);
    if (*(s16 *)(pvars + 0x144) == 1) {
        func_003C2F58(moby, 7, point);
        target = *(u8 **)(pvars + 0x140);
        yaw = func_0038D160(*(f32 *)(target + 0x10) - point[0], *(f32 *)(target + 0x14) - point[1]);
        angle = func_0038DB48(yaw - *(f32 *)(pvars + 0x2A8) - *(f32 *)(moby + 0xF8));
        *(f32 *)(pvars + 0x4C8) = angle;
        if (angle > 0.7853982f) {
            *(f32 *)(pvars + 0x4C8) = 0.7853982f;
        } else if (angle < -0.7853982f) {
            *(f32 *)(pvars + 0x4C8) = -0.7853982f;
        }
        distance = func_0038CF38(point, *(u8 **)(pvars + 0x140) + 0x10);
        target = *(u8 **)(pvars + 0x140);
        angle = -func_0038D160(distance, *(f32 *)(target + 0x18) - point[2]);
        *(f32 *)(pvars + 0x4C4) = angle;
        if (angle > 0.2617994f) {
            *(f32 *)(pvars + 0x4C4) = 0.2617994f;
        } else if (angle < -0.2617994f) {
            *(f32 *)(pvars + 0x4C4) = -0.2617994f;
        }
    }
    func_L01_0044E850(moby, pvars + 0x460, 7, 0.03f * 1.44f, 0.3f * 1.44f);
    func_L07_004522E8(moby, 8, pvars + 0x4E0, 2.5f);
    if (moby[0x31] != 0) {
        if (func_L01_0040E548(D_L07_001E1EC0, moby + 0x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby[0x6F] = 0x16;
        }
    }
    func_L01_00446780(moby, 1.2f, moby + 0x10, 0x8000000, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AA458 */
