#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B1100 */
extern s32 func_L01_004AAC98_003B1100(s32, s32, u8 *, s32);
extern void func_003A4F28(s32);
extern void func_L01_00456BD0(void *, s32);
extern void func_L01_00456C98(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L05_003B1E80(s32, s32);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);
extern void func_L01_003E8BD0(s32, s32, f32, f32);
extern void func_L02_003FB148(s32, s32, f32);
extern void func_L05_003B2348(u8 *);
extern void func_L05_003B1450(u8 *);
typedef struct { u8 pad[0x144]; s32 v; } S_003B1100;
extern S_003B1100 D_L05_001E2700;
__asm__(".extern D_L05_001E2700, 16");

/* Per-frame work of the orbiting boss: keeps its loop sound on while it is shown, takes hits,
   updates targeting and joint layers, shows its health gauge during the fight and emits its
   thruster flames. */
void func_L05_003B1100(u8 *moby) {
    u8 *self = moby;
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *joint_layer;
    s32 i;

    if (*(s32 *)(pvars + 0x2B0) == -1) {
        if (((self[0x34] ^ 1) & 1)) {
            *(s32 *)(pvars + 0x2B0) = func_L01_004AAC98_003B1100(0, 4, self, 0x1A13);
        }
    } else {
        if (*(u16 *)(self + 0x34) & 1) {
            func_003A4F28(*(s32 *)(pvars + 0x2B0));
            *(s32 *)(pvars + 0x2B0) = -1;
        }
    }
    if (((self[0x34] ^ 1) & 1)) {
        if (self[0x20] < 0x11) {
            func_L05_003B1450(self);
        }
    }
    func_L01_00456BD0(self, 3);
    i = 0;
    { f32 c = 100.0f; func_L01_00456C98(self, c, c, 1.0f, -1, 0, 0, 0, 0, 1, 0, 0, 0); }
    joint_layer = pvars + 0x160;
    do {
        s32 v = func_L05_003B1E80(i, 2);
        i++;
        func_L01_0044E850(self, joint_layer, v, 0.000288f, 0.0014400001f);
        joint_layer += 0x80;
    } while (i < 2);
    if (D_L05_001E2700.v) {
        func_L01_003E8BD0(0, 0, 9.0f, 0.003f);
    }
    if ((u32)(self[0x20] - 6) < 11) {
        func_L02_003FB148(7, 0, *(f32 *)(pvars + 0x30) / (f32)*(s16 *)(pvars + 0x34));
    }
    if (((self[0x34] ^ 1) & 1)) {
        if (self[0x20] < 0x11) {
            func_L05_003B2348(self);
        }
    }
}
/* localdecomp:end func_L05_003B1100 */

/* localdecomp:start func_L05_003B12E8 */
extern u8 D_L05_001DAF30;
extern u8 *D_L05_001DFB9C;
__asm__(".extern D_L05_001DAF30, 16");
__asm__(".extern D_L05_001DFB9C, 16");

extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* First-frame setup of the orbiting boss: initial orbit radius and height, health, phase 1 and
   timers; hides it and its third child moby without collision, then moves to state 1. */
void func_L05_003B12E8(u8 *moby) {
    u8 *self = moby;
    u8 *pvars;
    f32 scale;

    if (self[0x20] == 0) {
        D_L05_001DAF30 = 0;
        scale = *(f32 *)(*(u8 **)(self + 0x24) + 0x24) * 0.5f;
        *(s16 *)(self + 0x32) = 0x80;
        *(u16 *)(self + 0x34) &= 0xBFFF;
        *(f32 *)(self + 0x2C) = scale;
        pvars = *(u8 **)(self + 0x68);
        *(s32 *)(pvars + 0x2B0) = -1;
        self[0xBC] = 0;
        pvars[0x2B8] = 1;
        *(f32 *)(pvars + 0x280) = 5.5f;
        *(f32 *)(pvars + 0x28C) = 22.0f;
        *(s16 *)(pvars + 0x2B6) = 120;
        pvars[0x58] = 50;
        pvars[0x5A] = 160;
        pvars[0x2C0] = 0;
        pvars[0x2BA] = 0;
        pvars[0x2BE] = 0;
        pvars[0x2BF] = 0;
        *(s32 *)(pvars + 0x270) = 0;
        pvars[0x2B9] = 0;
        *(s32 *)(pvars + 0x298) = 0;
        *(s32 *)(pvars + 0x29C) = 0;
        if (*(s16 *)(pvars + 0x34) == 0) {
            *(s16 *)(pvars + 0x34) = 0xF0;
            *(f32 *)(pvars + 0x30) = 240.0f;
        }
        pvars[0x64] = 0;
        pvars[0x3E] = 3;
        pvars[0x3F] = 0;
        {
            s32 off = *(s32 *)(pvars + 0x2A8) << 8;
            u8 *child;
            child = D_L05_001DFB9C + off;
            *(f32 *)(pvars + 0x40) = -2.0f;
            *(s32 *)(child + 0x98) = 0;
            *(u16 *)(child + 0x34) = (*(u16 *)(child + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(child, 1);
        }
        *(s32 *)(self + 0x98) = 0;
        *(u16 *)(self + 0x34) = (*(u16 *)(self + 0x34) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(self, 1);
        func_L01_004450F0(self, 1, -1);
    }
}
/* localdecomp:end func_L05_003B12E8 */

/* localdecomp:start func_L05_003B1450 */
extern void *func_L01_00447490(void *a, s32 b, s32 c);
extern f32 func_L01_004474E8(void *a, void *b);
extern void func_003C4A40(void *a, void *b);
extern s32 func_L01_004AAC98(s32 a, s32 b, void *c, s32 d);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0044ABD0(void *a, void *b);
extern s32 D_001DE7A0_sda;
__asm__(".extern D_001DE7A0_sda, 4");

/* Applies a queued hit to the orbiting boss: flashes it, lowers its health (not for hit type
   10), records how many thrusters sputter, raises the phase at each quarter of health lost and
   switches to the death state at zero. */
void func_L05_003B1450(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    f32 damage;
    f32 health;

    pvars = *(u8 **)(moby + 0x68);
    hit = func_L01_00447490(moby, -1, 0);
    damage = func_L01_004474E8(moby, hit);
    moby[0xA8] = 0xFF;
    if ((*(u16 *)(moby + 0x34) & 0x4000) && 0.0f < damage) {
        if (hit[0x28] != 10) {
            health = *(f32 *)(pvars + 0x30) - damage;
            *(f32 *)(pvars + 0x30) = health;
            D_001DE7A0_sda = 5 - (s32)(health * 10.0f / (f32)*(s16 *)(pvars + 0x34));
        }
        pvars[0x137] = 0xFF;
        func_003C4A40(moby, pvars + 0x130);
        if (*(f32 *)(pvars + 0x30) <= 0.0f) {
            func_L01_004AAC98(4, 0, moby, 0x1A13);
            func_L01_004450F0(moby, 0x11, -1);
        } else {
            s32 phase = pvars[0x2B8];
            if (*(f32 *)(pvars + 0x30) < (f32)*(s16 *)(pvars + 0x34) * (1.0f - (f32)phase * 0.25f)) {
                pvars[0x2B8] = phase + 1;
            }
        }
    }
    func_L01_0044ABD0(moby, pvars + 0x130);
}
/* localdecomp:end func_L05_003B1450 */
