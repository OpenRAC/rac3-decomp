#include "common.h"

/* localdecomp:start func_L09_003D9E60 */
extern void func_L09_003DA2A8(u8 *);
extern s32 func_L01_0041A4F0(void);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_0038D308(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0039EF28(void);
extern void func_L09_00317588(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern s32 func_L03_0043FC00(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void func_L01_004443E8(void *, s32, s32);
extern void func_L09_003CCB28(void *, s32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern u8 *D_L09_001E009C;
extern f32 D_L09_002F1D74 __attribute__((section(".data")));
extern u8 D_001426E0[];
extern s32 D_L09_001D66B0[2];

/* Update for a destructible object with health in its pvars (scaled up in challenge mode). While
   drawn it wobbles with a squash and stretch; when destroyed it awards a flag, notifies linked
   mobys, explodes and removes itself. */
void func_L09_003D9E60(u8 *moby) {
    u8 *pvars;
    u8 *linked;
    func_L09_003DA2A8(moby);
    *(u16 *)(moby + 0x34) &= ~0x100;
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0: {
        u16 health;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        *(s16 *)(pvars + 0x8A) = *(s16 *)(pvars + 0x88);
        if (func_L01_0041A4F0() != 0) {
            *(s16 *)(pvars + 0x8A) = *(s16 *)(pvars + 0x8A) * (s32)D_L09_002F1D74;
        }
        health = *(u16 *)(pvars + 0x8A);
        pvars[0x38] = 1;
        pvars[0x39] = 0;
        pvars[0x3F] = 0;
        pvars[0x64] = 0;
        *(f32 *)(pvars + 0x40) = 0.5f;
        pvars[0x3E] = 3;
        *(f32 *)(pvars + 0x30) = (f32)(s16)health;
        pvars[0x58] = 0x14;
        pvars[0x5A] = 0xE;
        *(u16 *)(pvars + 0x34) = health;
        func_L01_004450F0(moby, 1, -1);
        break;
    }
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            break;
        }
        if (moby[0x31] != 0) {
            f32 f;
            f32 stretch;
            *(u16 *)(moby + 0x34) |= 0x100;
            func_0038D308(moby + 0xC0, moby + 0xF0);
            f = func_0038DAB8(*(f32 *)(pvars + 0x94), *(f32 *)(pvars + 0x98));
            *(f32 *)(pvars + 0x94) = f;
            *(f32 *)(pvars + 0x98) = (*(f32 *)(pvars + 0x98) - 0.13962635f) * 0.97600001f + 0.13962635f;
            stretch = func_0038D0B0(f) * 0.02f + 0.99f;
            func_0038CF68(moby + 0xC0, moby + 0xC0, stretch);
            func_0038CF68(moby + 0xD0, moby + 0xD0, stretch);
            func_0038CF68(moby + 0xE0, moby + 0xE0, 1.0f / (stretch * stretch));
        }
        if (*(s32 *)(pvars + 0x80) != -1) {
            linked = D_L09_001E009C + (*(s32 *)(pvars + 0x80) << 8);
            if (*(s16 *)(linked + 0xAA) == 0x1A77) {
                *(s32 *)(*(u8 **)(linked + 0x68) + 0xC) = 0;
            }
        }
        break;
    case 2: {
        s16 award_index = *(s16 *)(pvars + 0x8E);
        if (award_index < 2) {
            s32 i = award_index + 0x1A;
            if (D_001426E0[i] == 0) {
                D_001426E0[i] = 1;
                func_0039EF28();
            }
        }
        if (*(s32 *)(pvars + 0x84) != -1) {
            u8 *linked_other = D_L09_001E009C + (*(s32 *)(pvars + 0x84) << 8);
            if (*(s16 *)(linked_other + 0xAA) == 0xC2B) {
                func_L09_00317588(linked_other);
            }
        }
        func_003A52A0(0, 0, moby);
        func_L03_0043FC00(moby, 0x1FFF, D_L09_001D66B0, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        func_L01_004443E8(moby, 0, 3);
        if (*(s32 *)(pvars + 0x80) != -1) {
            s16 linked_class;
            linked = D_L09_001E009C + (*(s32 *)(pvars + 0x80) << 8);
            linked_class = *(s16 *)(linked + 0xAA);
            if (linked_class == 0x1A77) {
                *(s32 *)(*(u8 **)(linked + 0x68) + 0xC) = 1;
            } else if (linked_class == 0x1A19) {
                func_L09_003CCB28(linked, *(s16 *)(pvars + 0x8E) + 0x1A);
            }
        }
        func_L01_003303B8(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    }
    if (moby[0x31] != 0) {
        func_L01_00451DB8(moby, pvars + 0x90, 0x8A909090, 0x8A303030, 0.12566371f);
    }
}
/* localdecomp:end func_L09_003D9E60 */

/* localdecomp:start func_L09_003DA2A8 */
extern f32 D_001A4C60[];
extern void func_L01_0044ABD0(void *, void *);
extern s32 func_0038CB00(void *);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_003C4A40(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
/* Takes a pending hit on the destructible: ignores attackers of class 0xABC and 0x1A17 and hits
   while the object is 10 units or more above the hero, subtracts the damage, flashes it and
   moves it to state 2 when health runs out. */
void func_L09_003DA2A8(u8 *moby) {
    u8 *pvars;
    u8 *hit;
    u8 *attacker;
    if (moby[0x20] == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    func_L01_0044ABD0(moby, pvars + 0x70);
    if (func_0038CB00(pvars + 0x8C) != 0 && *(f32 *)(moby + 0x18) - D_001A4C60[2] < 10.0f) {
        hit = (u8 *)func_L01_00447490(moby, 0x30000, 0);
        if (hit != 0 && (attacker = *(u8 **)(hit + 0x20)) != 0 && *(s16 *)(attacker + 0xAA) != 0xABC && *(s16 *)(attacker + 0xAA) != 0x1A17) {
            f32 damage = *(f32 *)(hit + 0x2C);
            *(s16 *)(pvars + 0x8C) = 10;
            pvars[0x77] = 0xFF;
            *(s16 *)(pvars + 0x8A) -= (s32)damage;
            func_003C4A40(moby, pvars + 0x70);
            *(f32 *)(pvars + 0x98) = 0.31415927f;
            if (*(s16 *)(pvars + 0x8A) <= 0) {
                func_L01_004450F0(moby, 2, -1);
            } else {
                func_003A52A0(1, 0, moby);
            }
        }
    }
    moby[0xA8] = 0xFF;
    *(f32 *)(pvars + 0x30) = (f32)*(s16 *)(pvars + 0x8A);
}
/* localdecomp:end func_L09_003DA2A8 */
