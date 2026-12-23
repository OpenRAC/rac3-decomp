#include "common.h"

/* localdecomp:start func_L07_003AC2D0 */
extern s32 func_L07_003C1AF8(void);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
void func_L07_003ACA00(void *);
void func_L07_003ACA48(void *);

/* Initializes the trail enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement and reaction tuning and its activate and reset callbacks,
   then resets it. */
void func_L07_003AC2D0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 mode = func_L07_003C1AF8();
    u8 *health_block = pvars + 0x30;
    f32 scale = func_L07_003C1B40(mode);
    *(s16 *)(health_block + 4) = *(s16 *)(pvars + 0x34) * scale;
    *(f32 *)(pvars + 0x30) = *(s16 *)(health_block + 4);
    health_block[0x14] = pvars[0x44] * scale;
    health_block[0x15] = pvars[0x45] * scale;
    health_block[0x16] = pvars[0x46] * scale;
    if (mode == 1 || mode == 3) func_L01_00446058(moby, 0x1D89, 0x19BE);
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
    *(void (**)(void *))(pvars + 0x244) = func_L07_003ACA48;
    *(void (**)(void *))(pvars + 0x248) = func_L07_003ACA00;
    pvars[0x25D] = 0;
    *(s16 *)(pvars + 0x24C) = -1;
    pvars[0x25F] = 7;
    *(s16 *)(pvars + 0x564) = 0;
    func_L01_0045BD78(moby, 0.0014000000664964318f, 0.07000000774860382f, 0.005026548635214567f, 0.12566371262073517f);
    func_L07_003ACA00(moby);
}
/* localdecomp:end func_L07_003AC2D0 */

/* localdecomp:start func_L07_003AC500 */
#include "vu0.h"
typedef union {
    vu0_q q;
    f32 f[4];
} V4_003AC500;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    f32 f14;
    f32 f18;
} T_003AC500;

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 h34;
    u8 pad36[0x3E - 0x36];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x5E - 0x44];
    u8 b5E;
    u8 pad5F;
    u8 b60;
    u8 pad61[0x70 - 0x61];
    u8 b70[0x130 - 0x70];
    f32 f130;
    f32 f134;
    u8 pad138[0x140 - 0x138];
    T_003AC500 *p140;
    s16 h144;
    u8 pad146[0x188 - 0x146];
    s32 w188;
    u8 pad18C[0x228 - 0x18C];
    s32 w228;
    u8 pad22C[0x240 - 0x22C];
    s32 w240;
    u8 pad244[0x260 - 0x244];
    u8 b260[0x2A8 - 0x260];
    f32 f2A8;
    u8 pad2AC[0x2C8 - 0x2AC];
    f32 f2C8;
    u8 pad2CC[0x2E0 - 0x2CC];
    u8 b2E0[0x344 - 0x2E0];
    f32 f344;
    u8 pad348[0x360 - 0x348];
    u8 b360[0x3C4 - 0x360];
    f32 f3C4;
    f32 f3C8;
    u8 pad3CC[0x3E0 - 0x3CC];
    u8 b3E0[0x56C - 0x3E0];
    f32 f56C;
} S_003AC500;

typedef struct {
    u8 pad0[0x10];
    V4_003AC500 v10;
    u8 b20;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[0x68 - 0x32];
    S_003AC500 *p68;
    u8 pad6C[0x6F - 0x6C];
    u8 b6F;
    u8 pad70[0xF8 - 0x70];
    f32 fF8;
} O_003AC500;

extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern u8 D_L07_001E1EC0[];

/* Per-frame upkeep of the trail enemy: handles hits and explodes it when its health is gone,
   turns the torso towards the target, rolls the lower joint, turns the head to watch its look
   target and applies contact damage. */
void func_L07_003AC500(O_003AC500 *moby) {
    extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
    extern void func_L07_003333F8(s32, f32, f32);
    extern void func_L07_00334588(void *);
    extern s32 func_L01_003303B8(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                                 s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
    extern void func_L07_003315B0(void *);
    extern s32 func_003A52A0(s32, s32, void *);
    extern void func_L01_00446A70(void *, void *, s32, void *, void *, f32);
    extern void func_L07_00331158(void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038DB48(f32);
    extern f32 func_0038CF38(void *, void *);
    extern void func_003C2F58(void *, s32, void *);
    extern void func_L01_0044E850(void *, void *, s32, f32, f32);
    extern void func_L07_004522E8(void *, s32, void *, f32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_004472C0(void *);
    extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
    S_003AC500 *pvars;
    V4_003AC500 point;
    f32 health_before;
    f32 angle;

    pvars = moby->p68;
    if (moby->b20 == 1) {
        return;
    }
    health_before = pvars->f30;
    if (func_L01_00452FB0(moby, pvars->b70, 0, 0, 0) != 0) {
        func_L07_003333F8(pvars->w240, health_before, pvars->f30);
        pvars->w188 = pvars->w188 & ~0x10;
        func_L07_00334588(moby);
    }
    if (pvars->f30 <= 0.0f) {
        point.q = moby->v10.q;
        point.f[2] = point.f[2] + pvars->f40;
        func_L01_003303B8(point.f, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                          0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                          0x280000FF, 0x3064FF, 0);
        func_L01_00451FE0(moby, 0x7FFF, D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L07_003315B0(moby);
        func_003A52A0(8, 0, moby);
        return;
    }
    if (pvars->w228 == 1) {
        qzero(&point);
        func_L01_00446A70(moby, moby, 0x10000, &point, &point, (f32)pvars->h34);
    } else if (pvars->b5E != 0 || pvars->b60 != 0 || pvars->b3E == 2) {
        func_L07_003315B0(moby);
        return;
    }
    func_L07_00331158(moby);
    if ((pvars->w188 & 0x10) != 0) {
        angle = func_0038D160(pvars->f130 - moby->v10.f[0], pvars->f134 - moby->v10.f[1]);
        angle = func_0038DB00(angle, moby->fF8);
        pvars->f2C8 = angle;
        if (angle > 1.5707964f) {
            pvars->f2C8 = 1.5707964f;
        } else if (angle < -1.5707964f) {
            pvars->f2C8 = -1.5707964f;
        }
    } else {
        pvars->f2C8 = 0.0f;
    }
    func_L01_0044E850(moby, pvars->b260, 2, 0.0144000007f, 0.43200004f);
    pvars->f344 = pvars->f56C;
    func_L01_0044E850(moby, pvars->b2E0, 3, 0.0432f, 0.43200004f);
    if (pvars->h144 == 1) {
        func_003C2F58(moby, 4, &point);
        angle = func_0038D160(pvars->p140->f10 - point.f[0], pvars->p140->f14 - point.f[1]);
        angle = func_0038DB48(angle - pvars->f2A8 - moby->fF8);
        pvars->f3C8 = angle;
        if (angle > 0.7853982f) {
            pvars->f3C8 = 0.7853982f;
        } else if (angle < -0.7853982f) {
            pvars->f3C8 = -0.7853982f;
        }
        angle = func_0038D160(func_0038CF38(&point, (u8 *)pvars->p140 + 0x10), pvars->p140->f18 - point.f[2]);
        angle = -angle;
        pvars->f3C4 = angle;
        if (angle > 0.2617994f) {
            pvars->f3C4 = 0.2617994f;
        } else if (angle < -0.2617994f) {
            pvars->f3C4 = -0.2617994f;
        }
    }
    func_L01_0044E850(moby, pvars->b360, 4, 0.0432f, 0.43200004f);
    func_L07_004522E8(moby, 5, pvars->b3E0, 2.5f);
    if (moby->b31 != 0 && func_L01_0040E548(D_L07_001E1EC0, &moby->v10) < 576.0f) {
        func_L01_004472C0(moby);
        moby->b6F = 0x16;
    }
    func_L01_00446780(moby, &moby->v10, 0x8000000, 1.6f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003AC500 */
