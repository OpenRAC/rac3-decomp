/* NTSC-U counterpart of func_L10_0035AF90 (src/levels/10_zeldrin_starport/L10_0035AEA8.c). */
#include "common.h"
#include "vu0.h"

extern void func_L10_00359B60(void *);

/* localdecomp:start func_L10_00359C48 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_35AF90;
typedef struct M34_35AF90 { u8 p0[0x31]; u8 f31; u8 p32[2]; u16 f34; } M34_35AF90;
typedef struct T_35AF90 { s16 f0; s16 f2; s32 f4; } T_35AF90;
extern s32 D_L10_001D6694_00359C48;
extern struct { u8 pad0; u8 scaleCutsceneJoints; } D_001D5470;
extern T_35AF90 D_L10_001DF0B4_00359C48;
extern u8 D_00142C38[];
extern u8 D_001A4CC0[];
extern u8 D_L10_001E8740_00359C48[];
extern u8 *D_L10_001DF318_00359C48[2];
extern u8 *D_L10_001DF400_00359C48[] __attribute__((section(".sdata")));
extern void func_003BDA38(void *, s32, void *);
extern void func_L10_00426D18(u8 *);
extern void func_L01_00441FB8(void *, s32, s32);
extern s32 func_L04_0046C8D0(void *, s32, f32);
extern void func_L01_0047BB50(void *);
extern s32 func_0038E2E8(void *, s32);
extern s32 func_0038E440(void *);
extern s32 func_L01_004B6C68(void);
extern void func_L01_004F12C0(void *, void *, s32, s32);
extern void func_003BD360(void *);
extern s32 func_00388398(void *);
extern f32 func_0037E250(f32, f32);
extern void func_003BE4F0(u8 *, s32, s32, s32);
extern f32 func_00389380(f32, f32);
extern void func_0037E4B8(void *, f32, f32, f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_003893C8(f32, f32);
extern f32 func_003887A0(f32 *);
extern void func_L01_0044B5C8(void *, void *, s32, f32, f32);

void func_L10_00359C48(u8 *m) {
    u8 *v = *(u8 **)(m + 0x68);
    V4_35AF90 a;
    V4_35AF90 tgt;
    V4_35AF90 c;
    V4_35AF90 d;
    s32 ok;
    s32 turn;
    u8 *e;
    u8 *gp;
    f32 h;
    f32 f;
    f32 g;
    f32 p;

    func_L10_00359B60((void *)m);
    func_003BDA38(m, 2, &a);
    switch (m[0x20]) {
    case 0:
        func_L10_00426D18(m);
        if (*(u32 *)D_00142C38 & 0x4000000) {
            func_L01_00441FB8(m, 7, -1);
        } else {
            func_L01_00441FB8(m, 1, -1);
        }
        break;
    case 1:
        if (func_L04_0046C8D0(m, 0xA, 2.5f) != 0) {
            func_L01_0047BB50(m);
            if (func_0038E2E8(D_L10_001E8740_00359C48, 0x9A) != 0) {
                func_0038E440(D_L10_001E8740_00359C48);
                func_L01_00441FB8(m, 2, -1);
            }
        }
        break;
    case 2:
        if (D_L10_001D6694_00359C48 == 2) {
            m[0x31] = 0;
            ((M34_35AF90 *)m)->f34 |= 1;
            if (D_L10_001D6694_00359C48 == 2) {
                gp = D_L10_001DF318_00359C48[1];
                ((M34_35AF90 *)(gp + *(s32 *)(v + 0x24C) * 256))->f34 |= 1;
                (gp + *(s32 *)(v + 0x24C) * 256)[0x31] = 0;
            }
        }
        ok = 1;
        D_L10_001DF0B4_00359C48.f4 = ok;
        if (func_L01_004B6C68() == 0) {
            e = D_L10_001DF400_00359C48[0] + (*(s32 *)(v + 0x248) << 7);
            func_L01_004F12C0(e + 0x30, e + 0x70, 0, 1);
            D_L10_001DF0B4_00359C48.f4 = 0;
            m[0x31] = ok;
            ((M34_35AF90 *)m)->f34 &= 0xFFFE;
            func_L01_00441FB8(m, 7, -1);
        }
        break;
    case 7:
        func_003BD360(D_L10_001DF318_00359C48[1] + (*(s32 *)(v + 0x24C) << 8));
        func_003BD360(m);
        return;
    }
    if (m[0x20] != 0 && m[0x20] != 6) {
        if (m[0x43] == 0 && func_00388398(v + 0x23C) != 0) {
            *(s32 *)(v + 0x23C) = func_0037E250(1200.0f, 2400.0f);
            if (m[0x43] != 1) {
                func_003BE4F0(m, 1, 0, 10);
            }
        } else if (m[0x43] == 1 && (m[0x60] & 2)) {
            func_003BE4F0(m, 0, 0, 10);
        }
    }
    g = 0.019999999f;
    turn = 0;
    if (m[0x43] == 0 && m[0x20] != 6) {
        turn = 1;
        if (*(s32 *)(v + 0x234) != 0) {
            *(s32 *)(v + 0x234) = 0;
            *(V4_35AF90 *)(v + 0x220) = *(V4_35AF90 *)D_001A4CC0;
        }
        if (func_00388398(v + 0x238) != 0) {
            *(s32 *)(v + 0x238) = func_0037E250(180.0f, 300.0f);
            f = func_00389380(*(f32 *)(m + 0xF8), func_0037E250(-90.0f, 90.0f) * 0.017453292f);
            p = func_0037E250(0.0f, 30.0f) * 0.017453292f;
            func_0037E4B8(v + 0x220, 6.0f, f, p);
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                    : "=m"(*(V4_35AF90 *)(v + 0x220))
                    : "m"(*(V4_35AF90 *)(v + 0x220)), "m"(*(V4_35AF90 *)(m + 0x10))
                    : "vf1", "vf2");
        }
        if (*(s32 *)(v + 0x234) != 0) {
            g = 0.039999999f;
            tgt = *(V4_35AF90 *)D_001A4CC0;
        } else {
            tgt = *(V4_35AF90 *)(v + 0x220);
        }
    }
    h = 0.3f;
    if (turn != 0) {
        f32 yaw, pitch;
        c = *(V4_35AF90 *)(m + 0x10);
        c.z += 2.0f;
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                : "=m"(d) : "m"(tgt), "m"(c) : "vf1", "vf2");
        yaw = func_003893C8(func_00388A28(d.x, d.y), *(f32 *)(m + 0xF8));
        pitch = -func_00388A28(func_003887A0((f32 *)&d), d.z);
        if (1.5707964f < yaw) {
            yaw = 1.5707964f;
        } else if (yaw < -1.5707964f) {
            yaw = -1.5707964f;
        }
        if (0.5235988f < pitch) {
            pitch = 0.5235988f;
        } else if (pitch < -0.5235988f) {
            pitch = -0.5235988f;
        }
        *(f32 *)(v + 0x184) = pitch;
        *(f32 *)(v + 0x188) = yaw * 0.6f;
        *(f32 *)(v + 0x208) = yaw * 0.4f;
    }
    if (D_001D5470.scaleCutsceneJoints != 0) {
        *(f32 *)(v + 0x190) = 2.75f;
    }
    func_L01_0044B5C8(m, v + 0x120, 1, g, h);
    func_L01_0044B5C8(m, v + 0x1A0, 0, g, h);
}
/* localdecomp:end func_L10_00359C48 */
