#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003B8570 */
typedef struct S_003B8570 {
    char p0[0x20]; u8 mode; char p1[0x10]; u8 f31; char p2[2]; u16 flags; char p3[0xD]; u8 f43;
    char p4[0x1C]; u8 f60; char p5[7]; struct T_003B8570 *t;
} S_003B8570;
typedef struct T_003B8570 { char p[0x11C]; s32 a; char b[1]; } T_003B8570;
extern s32 D_00142C5C[];
extern s32 D_L03_001D6694;
__asm__(".extern D_L03_001D6694, 16");
__asm__(".extern D_00142C5C, 16");
extern s32 D_001D6694_sda;
__asm__(".extern D_001D6694_sda, 4");
extern void func_003C3A10(S_003B8570 *, s32, s32, s32);
extern void func_L01_004450F0(S_003B8570 *, s32, s32);
extern void func_003C2880(S_003B8570 *);
extern s32 func_L01_004BA800();
extern s32 func_0038CAD0(s32 *);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_L03_003B8770(u8 *);
extern void func_L01_00451DB8(f32, S_003B8570 *, char *, s32, s32);

/* Update of a character that idles, plays one of two fidget animations every 10 to 20 seconds
   and turns to look at things. In state 0 it removes itself unless a flag at D_00142C5C is set;
   it is hidden while the word at 0x1D6694 (probably the game mode) is 2. */
void func_L03_003B8570(S_003B8570 *moby) {
    T_003B8570 *pvars = moby->t;
    s32 mode;
    if (moby->mode == 0) {
        if (D_00142C5C[0] & 0x40000000) {
            if (moby->f43 != 1) func_003C3A10(moby, 1, 0, 8);
            func_L01_004450F0(moby, 1, -1);
            mode = D_001D6694_sda;
        } else {
            func_003C2880(moby);
            return;
        }
    } else {
        mode = D_L03_001D6694;
    }
    if (mode == 2) {
        moby->f31 = 0;
        moby->flags |= 1;
        return;
    }
    if (func_L01_004BA800() == 0) {
        moby->f31 = 1;
        moby->flags &= 0xFFFE;
    }
    switch (moby->mode) {
    case 1:
        if (func_0038CAD0(&pvars->a)) {
            s32 fidget_sequence;
            pvars->a = (s32)((func_003824E0(600.0f, 1200.0f) * 5.0f + 2.0f) / 6.0f);
            fidget_sequence = func_00382468(3) ? 2 : 3;
            if (moby->f43 != fidget_sequence) func_003C3A10(moby, fidget_sequence, 0, 8);
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->f60 & 2) {
            if (moby->f43 != 1) func_003C3A10(moby, 1, 0, 8);
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    func_L03_003B8770((u8 *)moby);
    func_L01_00451DB8(0.06283186f, moby, pvars->b, 0x80A0A0A0, 0x80404040);
}
/* localdecomp:end func_L03_003B8570 */

/* localdecomp:start func_L03_003B8770 */
typedef int u128_t __attribute__((mode(TI)));
extern u8 D_001A4BE0[];
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CEA8(void *);
extern s32 func_0038CAD0(s32 *);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038CED8(void *);
extern void func_L01_0044E850(void *, void *, s32, f32, f32);

/* Drives the character's two look-at joint layers (pvars and pvars+0x80). In state 1 it watches
   the hero when he is within 8 units in front of it and has moved in the last 100 ticks;
   otherwise it looks at random points it picks every few seconds. The turn is split 60/40
   between the layers and limited to 90 degrees of yaw and 30 of pitch. */
void func_L03_003B8770(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 has_target = 0;
    f32 gain = 0.02f;
    f32 damping = 0.3f;
    f32 look_target[4];
    f32 eye_position[4];
    f32 to_target[4];
    u8 *hero;
    f32 hero_angle;
    f32 yaw;
    f32 pitch;
    f32 random_yaw;
    f32 random_pitch;
    if (moby[0x20] == 1) {
        has_target = 1;
        if (func_0038CF38(moby + 0x10, D_001A4BE0 + 0x80) < 8.0f) {
            hero = D_001A4BE0;
            hero_angle = func_0038D160(*(f32 *)(hero + 0xE0) - *(f32 *)(moby + 0x10), *(f32 *)(hero + 0xE4) - *(f32 *)(moby + 0x14));
            if (func_0038DBA0(*(f32 *)(moby + 0xF8), hero_angle) < 1.5707964f) {
                if (func_0038CEA8(D_001A4BE0 + 0x110) > 0.01f) {
                    *(s32 *)(pvars + 0x114) = 100;
                } else {
                    func_0038CAD0((s32 *)(pvars + 0x114));
                }
                goto timer;
            }
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            *(s32 *)(pvars + 0x114) = 0;
            *(u128_t *)(pvars + 0x100) = *(u128_t *)(D_001A4BE0 + 0xE0);
        }
    timer:
        if (func_0038CAD0((s32 *)(pvars + 0x118))) {
            *(s32 *)(pvars + 0x118) = (s32)((func_003824E0(180.0f, 300.0f) * 5.0f + 2.0f) / 6.0f);
            random_yaw = func_0038DAB8(*(f32 *)(moby + 0xF8), func_003824E0(-90.0f, 90.0f) * 0.017453292f);
            random_pitch = func_003824E0(0.0f, 30.0f) * 0.017453292f;
            func_00382760(pvars + 0x100, 6.0f, random_yaw, random_pitch);
            vec_add_ab(pvars + 0x100, pvars + 0x100, moby + 0x10);
        }
        if (*(s32 *)(pvars + 0x114) != 0) {
            gain = 0.04f;
            damping = 0.3f;
            *(u128_t *)look_target = *(u128_t *)(D_001A4BE0 + 0xE0);
        } else {
            *(u128_t *)look_target = *(u128_t *)(pvars + 0x100);
        }
    }
    if (has_target) {
        *(u128_t *)eye_position = *(u128_t *)(moby + 0x10);
        eye_position[2] += 2.0f;
        vec_sub_ab(to_target, look_target, eye_position);
        yaw = func_0038DB00(func_0038D160(to_target[0], to_target[1]), *(f32 *)(moby + 0xF8));
        pitch = -func_0038D160(func_0038CED8(to_target), to_target[2]);
        if (yaw > 1.5707964f) yaw = 1.5707964f;
        else if (yaw < -1.5707964f) yaw = -1.5707964f;
        if (pitch > 0.5235988f) pitch = 0.5235988f;
        else if (pitch < -0.5235988f) pitch = -0.5235988f;
        *(f32 *)(pvars + 0x64) = pitch;
        *(f32 *)(pvars + 0x68) = yaw * 0.6f;
        *(f32 *)(pvars + 0xE8) = yaw * 0.4f;
    }
    func_L01_0044E850(moby, pvars, 0, gain * 1.44f, damping * 1.44f);
    func_L01_0044E850(moby, pvars + 0x80, 1, gain * 1.44f, damping * 1.44f);
}
/* localdecomp:end func_L03_003B8770 */
