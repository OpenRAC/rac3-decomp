#include "common.h"

/* localdecomp:start func_L07_003A46C8 */
extern void func_L07_003A5078(u8 *);
extern void func_L07_003A52F0(u8 *);
extern void func_L01_0045A9F0(void *);
extern s32 func_0038CB00(void *);
extern void func_L07_003A5780(void *, s32);
extern void func_L01_0045A748(u8 *, f32 *);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void func_003C2880(s32);
extern void func_L01_00315900(void *, s32, void *);
extern void func_L07_003315B0(u8 *);
extern s32 func_L07_00331008(s32, void *);
extern u8 func_L07_003A5FA0(u8 *);
extern void func_L07_003A5CA8(void *, f32 *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045AA10(void *, f32);
extern s32 func_L07_003A5ED0(u8 *);
extern void func_L07_003A5FE0(void *, u8);
extern void func_L07_00334588(u8 *);
extern void func_L07_003A5D80(u8 *, u8);
extern f32 func_0038DB00(f32, f32);
extern s32 func_L07_003A6110(void *, s32);
extern f32 func_L01_004395E0(void *);
extern void func_L07_003A61E8(void *);
extern void func_L07_003A6460(u8 *);
extern void func_L01_00404808(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_00382468(s32);
extern f32 D_L07_001DE348[2];
__asm__(".extern D_L07_001DE348, 8");

/* Update of the Green Gladiator (and its base class): initializes it, handles damage, then runs
   one frame of its state: entering, approaching, strafing round the target, either of two
   attacks, and keeping back while it has no attack token. */
void func_L07_003A46C8(u8 *self) {
    u8 *vars;
    s32 result;

    if (self[0x20] == 0) func_L07_003A5078(self);
    func_L07_003A52F0(self);
    vars = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045A9F0(self);
        if (func_0038CB00(vars + 0x27E)) func_L07_003A5780(self, 3);
        break;
    case 3:
        func_L01_0045A9F0(self);
        func_L07_003A5780(self, 4);
        break;
    case 4:
        func_L01_0045A748(self, (f32 *)(*(u8 **)(vars + 0x270) + 0x10));
        if (func_L01_0040E570(*(u8 **)(vars + 0x270) + 0x10, self + 0x10) < 484.0f) {
            vars[0x28E] = 1;
            func_L07_003A5780(self, 6);
        }
        break;
    case 5:
        func_L01_0045A9F0(self);
        result = func_L01_00454370(self, vars + 0x70);
        if (self[0x42] == 0x13 && func_L01_0044E1B8(self, 5.0f)) {
            if (*(s32 *)(vars + 0x494)) {
                func_L01_00451FE0(*(void **)(vars + 0x494), 1, vars + 0xF0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF,
                                  -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
                func_003C2880(*(s32 *)(vars + 0x494));
                *(s32 *)(vars + 0x494) = 0;
                *(s32 *)(vars + 0x260) = 0;
            }
        }
        if (result & 1) {
            func_L01_00315900(self, 0, func_L07_003315B0);
        } else if (result & 2) {
            if (vars[0x28E]) func_L07_003A5780(self, 6);
            else func_L07_003A5780(self, 4);
        }
        break;
    case 6: {
        f32 f;
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self) == 0) {
            func_L07_003A5780(self, 0x12);
        } else {
            vars[0x4A5] = func_L07_003A5FA0(self);
            f = D_L07_001DE348[vars[0x4A5]] + 5.0f;
            if (func_L01_0040E570(self + 0x10, vars + 0x130) < f * f) func_L07_003A5780(self, 8);
            else func_L07_003A5780(self, 7);
        }
        break;
    }
    case 7: {
        f32 f;
        func_L07_003A5CA8(self, (f32 *)(vars + 0x130), D_L07_001DE348[vars[0x4A5]] + 1.5f);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self) == 0) {
            func_L07_003A5780(self, 6);
        } else {
            f = D_L07_001DE348[vars[0x4A5]] + 2.0f;
            if (func_L01_0040E570(self + 0x10, vars + 0x130) < f * f) func_L07_003A5780(self, 8);
        }
        break;
    }
    case 8: {
        f32 d, f;
        func_L07_003A5CA8(self, (f32 *)(vars + 0x130), D_L07_001DE348[vars[0x4A5]]);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self) == 0) {
            func_L07_003A5780(self, 6);
        } else {
            d = func_0038CF38(self + 0x10, vars + 0x130);
            f = D_L07_001DE348[vars[0x4A5]];
            if (f + 5.0f < d) func_L07_003A5780(self, 7);
            else if (d < f + 1.0f) func_L07_003A5780(self, 9);
        }
        break;
    }
    case 9: {
        f32 d, f;
        f = func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(self + 0x10),
                          *(f32 *)(vars + 0x134) - *(f32 *)(self + 0x14));
        func_L01_0045AA10(self, f);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            d = func_0038CF38(self + 0x10, vars + 0x130);
            if (D_L07_001DE348[vars[0x4A5]] + 1.5f < d) {
                func_L07_00334588(self);
                func_L07_003A5780(self, 8);
            } else if (!func_L07_003A5ED0(self) && func_0038CB00(vars + 0x492)) {
                func_L07_003A5FE0(self, 10);
            }
        } else {
            func_L07_00334588(self);
            func_L07_003A5780(self, 6);
        }
        break;
    }
    case 10: {
        f32 d;
        func_L07_003A5D80(self, 0);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            d = func_0038CF38(self + 0x10, vars + 0x130);
            if (D_L07_001DE348[vars[0x4A5]] + 2.0f < d) {
                func_L07_00334588(self);
                func_L07_003A5780(self, 8);
            } else if (!func_L07_003A5ED0(self) && (self[0x60] & 2)) {
                if (0.2617994f < func_0038DB00(*(f32 *)(vars + 0x284), *(f32 *)(vars + 0x280))) {
                    func_L07_003A5780(self, 9);
                } else if (func_L07_003A6110(self, 0) == 0) {
                    func_L07_003A5780(self, 9);
                }
            }
        } else {
            func_L07_00334588(self);
            func_L07_003A5780(self, 6);
        }
        break;
    }
    case 11: {
        f32 d;
        func_L07_003A5D80(self, 1);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            d = func_0038CF38(self + 0x10, vars + 0x130);
            if (D_L07_001DE348[vars[0x4A5]] + 2.0f < d) {
                func_L07_00334588(self);
                func_L07_003A5780(self, 8);
            } else if (!func_L07_003A5ED0(self) && (self[0x60] & 2)) {
                if (0.2617994f < func_0038DB00(*(f32 *)(vars + 0x280), *(f32 *)(vars + 0x284))) {
                    func_L07_003A5780(self, 9);
                } else if (func_L07_003A6110(self, 1) == 0) {
                    func_L07_003A5780(self, 9);
                }
            }
        } else {
            func_L07_00334588(self);
            func_L07_003A5780(self, 6);
        }
        break;
    }
    case 12:
        if (self[0x60] & 2) func_L07_003A5780(self, 13);
        break;
    case 13:
        if (func_0038CB00(vars + 0x492)) func_L07_003A5780(self, 14);
        break;
    case 14:
        if (self[0x60] & 2) {
            func_L07_00334588(self);
            func_L07_003A5780(self, 6);
        }
        break;
    case 15:
        if (self[0x60] & 2) func_L07_003A5780(self, 16);
        break;
    case 16:
        if (func_0038CB00(vars + 0x492)) func_L07_003A5780(self, 17);
        break;
    case 17: {
        f32 f;
        f = func_L01_004395E0(self);
        if (17.0f <= f && f < 23.0f) {
            func_L07_003A61E8(self);
            func_L01_00404808(func_L07_003A6460, self);
        }
        if (self[0x60] & 2) {
            func_L07_00334588(self);
            func_L07_003A5780(self, 6);
        }
        break;
    }
    case 18: {
        f32 d, f;
        func_L07_003A5CA8(self, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x49C) + -0.5f);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            func_L07_003A5780(self, 6);
        } else {
            d = func_L01_0040E548(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C);
            if (d < f * f) {
                func_L07_003A5FE0(self, 0x14);
            } else if ((f + f) * (f + f) < d && !func_00382468(0xF0)) {
                func_L07_003A5780(self, 0x13);
            }
        }
        break;
    }
    case 19: {
        f32 d, f;
        func_L07_003A5CA8(self, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x49C) + -0.5f);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            func_L07_003A5780(self, 6);
        } else {
            d = func_L01_0040E548(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C);
            if (d < f * f) {
                func_L07_003A5FE0(self, 0x14);
            } else if (d < (f * 1.3f) * (f * 1.3f) && !func_00382468(0xF0)) {
                func_L07_003A5780(self, 0x12);
            }
        }
        break;
    }
    case 20: {
        f32 d, f;
        func_L07_003A5D80(self, 0);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            func_L07_003A5780(self, 6);
        } else if (self[0x60] & 2) {
            d = func_L01_0040E570(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C) + 2.0f;
            if (f * f < d) {
                func_L07_003A5780(self, 0x12);
            } else if (*(f32 *)(vars + 0x4A0) < 0.4363323152065277f) {
                func_L07_003A5780(self, 0x15);
            }
        }
        break;
    }
    case 21: {
        f32 d, f;
        func_L07_003A5D80(self, 1);
        if (func_L07_00331008(*(s32 *)(vars + 0x270), self)) {
            func_L07_003A5780(self, 6);
        } else if (self[0x60] & 2) {
            d = func_L01_0040E570(self + 0x10, vars + 0x130);
            f = *(f32 *)(vars + 0x49C) + 2.0f;
            if (f * f < d) {
                func_L07_003A5780(self, 0x12);
            } else if (*(f32 *)(vars + 0x4A0) < 0.4363323152065277f) {
                func_L07_003A5780(self, 0x14);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L07_003A46C8 */

/* localdecomp:start func_L07_003A5078 */
/* after func_L07_00352510 (L07_00351C58.c), the same init shape */
extern s32 func_L07_003C1AF8(void);
extern f32 func_L07_003C1B40(s32);
extern void func_L01_00446058(void *, s32, s32);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L07_003A55D8(void *);
extern void func_L07_003A5670(void *);

/* Sets up the gladiator's pvars: scales health and damages by the arena mode's multiplier,
   switches to class 0x1D8C in modes 1 and 3, sets movement limits and callbacks, then resets it. */
void func_L07_003A5078(u8 *self) {
    u8 *vars = *(u8 **)(self + 0x68);
    s32 arena_mode = func_L07_003C1AF8();
    u8 *block = vars + 0x30;
    f32 scale = func_L07_003C1B40(arena_mode);
    *(s16 *)(block + 4) = *(s16 *)(vars + 0x34) * scale;
    *(f32 *)(vars + 0x30) = *(s16 *)(block + 4);
    block[0x14] = vars[0x44] * scale;
    block[0x15] = vars[0x45] * scale;
    block[0x16] = vars[0x46] * scale;
    if (arena_mode == 1 || arena_mode == 3) func_L01_00446058(self, 0x1D8C, 0x195E);
    block[0x28] = 20;
    block[0x2A] = 14;
    *(f32 *)(block + 0x10) = 1.25f;
    block[0xF] = 0;
    block[9] = 1;
    vars[0x80] = 5;
    vars[0x240] = 0xB0;
    vars[0x241] = 0x50;
    vars[0x242] = 0x80;
    vars[0x244] = vars[0x243] = 0xE0;
    vars[0xB8] = 255;
    *(f32 *)(vars + 0x120) = 1.0f;
    *(s32 *)(vars + 0x124) |= 1;
    *(f32 *)(vars + 0x150) = 0.65f;
    *(f32 *)(vars + 0xA4) = *(f32 *)(vars + 0xA0) = 0.5f;
    *(f32 *)(vars + 0x154) = *(f32 *)(vars + 0xAC) = 0.15f;
    *(f32 *)(vars + 0x15C) = *(f32 *)(vars + 0x158) = 0.5f;
    *(f32 *)(vars + 0x160) = 3.1415927f;
    *(f32 *)(vars + 0x180) = 0.7853982f;
    *(f32 *)(vars + 0x17C) = 0.003920000046491623f;
    *(f32 *)(vars + 0x184) = 0.2f;
    func_L01_0045BD78(self, 0.002f, 0.04400000348687172f, 0.005026548635214567f, 0.12566371262073517f);
    vars[0x28D] = 5;
    *(s32 *)(vars + 0x498) = 0;
    *(s32 *)(vars + 0x264) = 0;
    *(s32 *)(vars + 0x494) = 0;
    *(void **)(vars + 0x274) = func_L07_003A5670;
    *(void **)(vars + 0x278) = func_L07_003A55D8;
    *(s16 *)(vars + 0x27C) = -1;
    vars[0x28F] = 7;
    *(s32 *)(vars + 0x260) = 0;
    func_L07_003A55D8(self);
}
/* localdecomp:end func_L07_003A5078 */

/* localdecomp:start func_L07_003A52F0 */
#include "vu0.h"
extern u8 D_L07_001E1EC0[];
/* Per-frame upkeep of the gladiator: takes hits, dies if flagged, keeps its held item attached,
   aims a body joint at its target and damages whatever touches its body. */
void func_L07_003A52F0(u8 *self) {
    extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
    extern void func_L07_003333F8(s32, f32, f32);
    extern void func_L07_00334588(u8 *);
    extern void func_L07_003DC020(s32, s32);
    extern void func_L01_00446A70(u8 *, u8 *, s32, void *, void *, f32);
    extern void func_L07_003315B0(u8 *);
    extern void func_L07_00331158(u8 *);
    extern void func_L01_0044FD88(u8 *, s32, s32, s32);
    extern void func_003C2F58(u8 *, s32, void *);
    extern f32 func_0038D160(f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_0038CF38(void *, void *);
    extern void func_L01_0044E850(u8 *, u8 *, s32, f32, f32);
    extern void func_L07_004522E8(u8 *, s32, u8 *, f32);
    extern f32 func_L01_0040E548(void *, void *);
    extern void func_L01_004472C0(u8 *);
    extern void func_L01_00446780(u8 *, u8 *, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 point;
    u8 *vars = *(u8 **)(self + 0x68);
    f32 old_health;
    f32 yaw_to_target;
    if (self[0x20] == 1) return;
    old_health = *(f32 *)(vars + 0x30);
    if (func_L01_00452FB0(self, vars + 0x70, 0, 0, 0)) {
        func_L07_003333F8(*(s32 *)(vars + 0x270), old_health, *(f32 *)(vars + 0x30));
        func_L07_00334588(self);
        *(s32 *)(vars + 0x188) &= ~0x10;
        if (*(s32 *)(vars + 0x498)) func_L07_003DC020(*(s32 *)(vars + 0x498), 0);
    }
    if (*(s32 *)(vars + 0x228) == 1) {
        qzero(&point);
        func_L01_00446A70(self, self, 0x10000, &point, &point, *(s16 *)(vars + 0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E] == 2) {
        func_L07_003315B0(self);
        return;
    }
    func_L07_00331158(self);
    if (*(s32 *)(vars + 0x494)) func_L01_0044FD88(self, *(s32 *)(vars + 0x494), 0, 0);
    if (*(s16 *)(vars + 0x144) == 1) {
        func_003C2F58(self, 2, &point);
        yaw_to_target = func_0038D160(*(f32 *)(*(u8 **)(vars + 0x140) + 0x10) - point.x,
                             *(f32 *)(*(u8 **)(vars + 0x140) + 0x14) - point.y);
        *(f32 *)(vars + 0x2F8) = func_0038DB00(yaw_to_target, *(f32 *)(self + 0xF8));
        if (*(f32 *)(vars + 0x2F8) > 0.5235987901687622f) *(f32 *)(vars + 0x2F8) = 0.5235987901687622f;
        else if (*(f32 *)(vars + 0x2F8) < -0.5235987901687622f) *(f32 *)(vars + 0x2F8) = -0.5235987901687622f;
        yaw_to_target = func_0038CF38(&point, *(u8 **)(vars + 0x140) + 0x10);
        *(f32 *)(vars + 0x2F4) = -func_0038D160(yaw_to_target, *(f32 *)(*(u8 **)(vars + 0x140) + 0x18) - point.z);
        if (*(f32 *)(vars + 0x2F4) > 0.4363323152065277f) *(f32 *)(vars + 0x2F4) = 0.4363323152065277f;
        else if (*(f32 *)(vars + 0x2F4) < -0.4363323152065277f) *(f32 *)(vars + 0x2F4) = -0.4363323152065277f;
    }
    func_L01_0044E850(self, vars + 0x290, 2, 0.0432f, 0.4320000410079956f);
    func_L07_004522E8(self, 3, vars + 0x310, 2.5f);
    if (self[0x31] && func_L01_0040E548(D_L07_001E1EC0, self + 0x10) < 576.0f) {
        func_L01_004472C0(self);
        self[0x6F] = 22;
    }
    func_L01_00446780(self, self + 0x10, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003A52F0 */

/* localdecomp:start func_L07_003A55D8 */
void func_003C2880(s32);
void func_L07_00334740(void *);
void func_L07_003A5780(void *, s32);

/* Spawn callback: removes both attachments, restores health, resets the common enemy fields and
   enters state 1. */
void func_L07_003A55D8(void *moby) {
    s32 attachment;
    s32 held_item;
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    attachment = *(s32 *)((u8 *)vars + 0x498);
    if (attachment != 0) {
        func_003C2880(attachment);
        *(s32 *)((u8 *)vars + 0x498) = 0;
        *(s32 *)((u8 *)vars + 0x264) = 0;
    }
    held_item = *(s32 *)((u8 *)vars + 0x494);
    if (held_item != 0) {
        func_003C2880(held_item);
        *(s32 *)((u8 *)vars + 0x494) = 0;
        *(s32 *)((u8 *)vars + 0x260) = 0;
    }
    *(s16 *)((u8 *)moby + 0x7C) = 0x1F;
    *(f32 *)((u8 *)vars + 0x250) = (f32) (*(s16 *)((u8 *)vars + 0x34));
    func_L07_00334740(moby);
    func_L07_003A5780(moby, 1);
}
/* localdecomp:end func_L07_003A55D8 */

/* localdecomp:start func_L07_003A5670 */
typedef int Quad_003A5670 __attribute__((mode(TI)));
extern s32 func_L07_003DBF10(void *, s32, void *, f32, f32);
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0044A7D0(void *);
extern void func_003C7C38(void *);
extern void func_L07_00334800(void *);
extern void func_L07_003A5780(void *, s32);
/* Activation callback: gives the gladiator whichever of its two attachments the pvars allow
   (+0x28D), restores its class scale and enters state 2. */
void func_L07_003A5670(void *moby) {
    Quad_003A5670 offset;
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 *held_item;
    if (vars[0x28D] != 3) {
        offset = 0;
        ((f32 *)&offset)[2] = 1.6f;
        *(s32 *)(vars + 0x498) = func_L07_003DBF10(moby, 1, &offset,
            *(f32 *)(*(u8 **)(vars + 0x270) + 0x18), (f32)vars[0x45]);
    }
    if (vars[0x28D] != 4) {
        held_item = func_003C24B0(0x1B3F, 0x80);
        *(u8 **)(vars + 0x494) = held_item;
        if (held_item != 0) {
            *(u16 *)(held_item + 0x34) |= 0x100;
            *(u16 *)(*(u8 **)(vars + 0x494) + 0x32) = *(u16 *)((u8 *)moby + 0x32);
            (*(u8 **)(vars + 0x494))[0x31] = ((u8 *)moby)[0x31];
            (*(u8 **)(vars + 0x494))[0x30] = 0;
            func_L01_0044A7D0(*(u8 **)(vars + 0x494));
            func_003C7C38(*(u8 **)(vars + 0x494));
        }
    }
    *(s32 *)(vars + 0x260) = *(s32 *)(vars + 0x494);
    *(s32 *)(vars + 0x264) = *(s32 *)(vars + 0x498);
    vars[0x28D] = 5;
    *(f32 *)((u8 *)moby + 0x2C) = *(f32 *)(*(u8 **)((u8 *)moby + 0x24) + 0x24);
    func_L07_00334800(moby);
    func_L07_003A5780(moby, 2);
}
/* localdecomp:end func_L07_003A5670 */

/* localdecomp:start func_L07_003A5780 */
/* Puts the gladiator into a state: sets walker limits, the strafing flag, state timers and the
   animation, then records the state. */
void func_L07_003A5780(void *moby_ptr, s32 state) {
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L07_003A60A8(void *, f32, f32);
    extern void func_L07_003DC020(s32, s32);
    extern void func_L07_003A63D8(void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_004450F0(u8 *, s32, s32);
    u8 *moby = moby_ptr;
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 0);
        break;
    case 4:
        *(u16 *)(moby + 0x34) |= 0x5000;
        func_L07_003A60A8(moby, 0.12000000476837158f, 0.0036000001709908247f);
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 3);
        break;
    case 6:
        *(s32 *)(vars + 0x188) &= ~0x10;
        if (moby[0x43] != 0) func_003C3A10(moby, 0, 0, 7);
        func_L07_003DC020(*(s32 *)(vars + 0x498), 0);
        break;
    case 7:
        func_L07_003A60A8(moby, 0.12000000476837158f, 0.0036000001709908247f);
        *(f32 *)(vars + 0x170) = 0.0036000001709908247f;
        *(f32 *)(vars + 0x174) = 0.0036000001709908247f;
        *(f32 *)(vars + 0x178) = 0.12000000476837158f;
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 7);
        break;
    case 8:
        *(s32 *)(vars + 0x188) &= ~0x10;
        func_L07_003A60A8(moby, 0.04400000348687172f, 0.0020000000949949026f);
        if (moby[0x43] != 4) func_003C3A10(moby, 4, 0, 7);
        break;
    case 9:
        *(s16 *)(vars + 0x492) = 17;
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 10);
        break;
    case 10:
        *(s32 *)(vars + 0x188) |= 0x10;
        *(f32 *)(vars + 0x170) = 0.00800000037997961f;
        *(f32 *)(vars + 0x174) = 0.00800000037997961f;
        *(f32 *)(vars + 0x178) = 0.04000000283122063f;
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 5);
        break;
    case 11:
        *(s32 *)(vars + 0x188) |= 0x10;
        *(f32 *)(vars + 0x170) = 0.00800000037997961f;
        *(f32 *)(vars + 0x174) = 0.00800000037997961f;
        *(f32 *)(vars + 0x178) = 0.04000000283122063f;
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 5);
        break;
    case 12:
        if (moby[0x43] != 12) func_003C3A10(moby, 12, 0, 4);
        break;
    case 13:
        *(s16 *)(vars + 0x492) = 4;
        if (moby[0x43] != 13) func_003C3A10(moby, 13, 0, 2);
        break;
    case 14:
        func_L07_003A60A8(moby, 0.015000000596046448f, 0.0004000000189989805f);
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        func_L07_003DC020(*(s32 *)(vars + 0x498), 1);
        if (moby[0x43] != 15) func_003C3A10(moby, 15, 0, 2);
        *(f32 *)(moby + 0x48) = 0.75f;
        break;
    case 15:
        if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 4);
        break;
    case 16:
        *(s16 *)(vars + 0x492) = 4;
        if (moby[0x43] != 9) func_003C3A10(moby, 9, 0, 2);
        break;
    case 17:
        func_L07_003A60A8(moby, 0.015000000596046448f, 0.0004000000189989805f);
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        func_L07_003A63D8(moby);
        if (moby[0x43] != 10) func_003C3A10(moby, 10, 0, 2);
        break;
    case 18:
        *(f32 *)(vars + 0x49C) = func_003824E0(6.0f, 7.5f);
        *(s32 *)(vars + 0x188) &= ~0x10;
        func_L07_003A60A8(moby, 0.04400000348687172f, 0.0020000000949949026f);
        if (moby[0x43] != 4) func_003C3A10(moby, 4, 0, 5);
        break;
    case 19:
        *(f32 *)(vars + 0x49C) = func_003824E0(6.0f, 7.5f);
        *(s32 *)(vars + 0x188) &= ~0x10;
        func_L07_003A60A8(moby, 0.12000000476837158f, 0.0036000001709908247f);
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 7);
        break;
    case 20:
        *(s32 *)(vars + 0x188) |= 0x10;
        func_L07_003A60A8(moby, 0.04000000283122063f, 0.00800000037997961f);
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 5);
        break;
    case 21:
        *(s32 *)(vars + 0x188) |= 0x10;
        func_L07_003A60A8(moby, 0.04000000283122063f, 0.00800000037997961f);
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 5);
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_003A5780 */

/* localdecomp:start func_L07_003A5CA8 */
typedef int Q_003A5CA8 __attribute__((mode(TI)));
/* Walks towards a point, or the spot at the given distance from it on the gladiator's bearing
   when the distance is not zero, weaving round others and updating its group position every
   eighth frame. */
void func_L07_003A5CA8(void *moby, f32 *target, f32 range) {
    extern void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
    extern f32 func_0038DB00(f32, f32);
    extern f32 func_L07_00332CF0(s32, void *, void *, f32);
    extern s32 func_L01_0045A7A8(void *, void *, f32);
    extern void func_L07_00333DB8(s32, void *, s32, s32, f32);
    f32 goal[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    f32 offset;
    if (range != 0.0f) {
        func_L03_0032FAF0(goal, target, *(f32 *)(vars + 0x280), range);
    } else {
        *(Q_003A5CA8 *)goal = *(Q_003A5CA8 *)target;
    }
    offset = func_0038DB00(*(f32 *)(vars + 0x280), *(f32 *)(vars + 0x284));
    offset = func_L07_00332CF0(*(s32 *)(vars + 0x270), moby, goal, offset * 0.15f);
    func_L01_0045A7A8(moby, goal, offset);
    if ((*(u16 *)((u8 *)moby + 0x96) & 7) == 0) {
        func_L07_00333DB8(*(s32 *)(vars + 0x270), moby, 0, 0, range);
    }
    (*(u16 *)((u8 *)moby + 0x96))++;
}
/* localdecomp:end func_L07_003A5CA8 */

/* localdecomp:start func_L07_003A5D80 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0045A748(u8 *, f32 *);
extern f32 func_0038D160(f32, f32);
extern void func_L01_00448890(u8 *, u8 *, s32, f32, f32, f32, f32);
extern f32 func_0038CF38_003A5D80(u8 *, u8 *);
extern void func_L07_00333DB8_003A5D80(s32, f32, u8 *, u8 *, u8 *);

/* One frame of sidestepping (side 0 or 1) while turning to face the target; every eighth frame
   records how much room there is on that side. */
void func_L07_003A5D80(u8 *moby, u8 side) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *yaw_ptr;
    u8 *position;
    f32 goal[4];
    f32 sign;
    f32 yaw;

    sign = -1.0f;
    if (side == 0) {
        sign = 1.0f;
    }
    position = moby + 0x10;
    yaw_ptr = moby + 0xF8;
    func_0038CF68(goal, moby + 0xD0, sign * 50.0f * 0.040000003f);
    vec_add_ba(goal, position, goal);
    func_L01_0045A748(moby, goal);
    yaw = func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10), *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
    func_L01_00448890(yaw_ptr, vars + 0x204, 0, yaw, *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C));
    if ((*(u16 *)(moby + 0x96) & 7) == 0) {
        if (side == 0) {
            func_L07_00333DB8_003A5D80(*(s32 *)(vars + 0x270), func_0038CF38_003A5D80(position, vars + 0x130), moby, vars + 0x4A0, 0);
        } else {
            func_L07_00333DB8_003A5D80(*(s32 *)(vars + 0x270), func_0038CF38_003A5D80(position, vars + 0x130), moby, 0, vars + 0x4A0);
        }
    }
    *(u16 *)(moby + 0x96) += 1;
}
/* localdecomp:end func_L07_003A5D80 */

/* localdecomp:start func_L07_003A5ED0 */
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern s32 func_L07_00334408(void *);
extern s32 func_L07_003346D8(u8 *);
void func_L07_003A5780(void *, s32);

/* If facing the target within 45 degrees and allowed to attack, starts the attack for the chosen
   weapon. Returns 1 if it did. */
s32 func_L07_003A5ED0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 dx;
    f32 dy;
    f32 yaw;
    f32 facing_error;

    dx = *(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10);
    dy = *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14);
    yaw = func_0038D160(dx, dy);
    facing_error = func_0038DBA0(*(f32 *)(moby + 0xF8), yaw);
    if (facing_error < 0.78539816f) {
        *(s16 *)(vars + 0x27C) = func_L07_00334408(moby);
        if (func_L07_003346D8(moby) != 0) {
            *(s32 *)(vars + 0x188) &= ~0x10;
            if (*(u8 *)(vars + 0x4A5) == 0) {
                func_L07_003A5780(moby, 0xF);
            } else {
                func_L07_003A5780(moby, 0xC);
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_003A5ED0 */

/* localdecomp:start func_L07_003A5FA0 */
extern s32 func_00382468(s32);
/* Chooses which attack to use: 0 without the second attachment, 1 without the held item,
   otherwise either at random. */
u8 func_L07_003A5FA0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x498) == 0) {
        return 0;
    }
    if (*(s32 *)(vars + 0x494) == 0) {
        return 1;
    }
    return func_00382468(2);
}
/* localdecomp:end func_L07_003A5FA0 */

/* localdecomp:start func_L07_003A5FE0 */
void func_L07_003A5780(void *, s32);
s32 func_L07_003A6110(void *, s32);
extern f32 func_0038DB00(f32, f32);
extern s32 func_00382468(s32);

/* Starts a strafe (state base + side) towards the side the target bearing suggests, or the other
   side if that one is blocked. */
void func_L07_003A5FE0(void *moby, u8 base_state) {
    u8 side;
    void *vars;
    f32 turn;

    vars = *(void **)((u8 *)moby + 0x68);
    turn = func_0038DB00(*(f32 *)((u8 *)vars + 0x284), *(f32 *)((u8 *)vars + 0x280));
    if (0.0f < turn) {
        side = 1;
    } else if (turn < 0.0f) {
        side = 0;
    } else {
        side = func_00382468(2);
    }
    if (func_L07_003A6110(moby, side) != 0) {
        func_L07_003A5780(moby, base_state + side);
        return;
    }
    if (side != 0) {
        side = 0;
    } else {
        side = 1;
    }
    if (func_L07_003A6110(moby, side) != 0) {
        func_L07_003A5780(moby, base_state + side);
    }
}
/* localdecomp:end func_L07_003A5FE0 */

/* localdecomp:start func_L07_003A60A8 */
extern f32 func_L01_0040E4C0(void *);
extern void func_0038CF68(void *, void *, f32);

/* Sets the walker's top speed and acceleration, and cuts the current velocity down to the new
   top speed. */
void func_L07_003A60A8(void *moby, f32 top_speed, f32 acceleration) {
    u8 *vars;
    void *velocity;
    f32 speed_squared;

    vars = *(u8 **)((u8 *)moby + 0x68);
    velocity = vars + 0x1F0;
    *(f32 *)(vars + 0x178) = top_speed;
    *(f32 *)(vars + 0x170) = acceleration;
    *(f32 *)(vars + 0x174) = acceleration;
    speed_squared = func_L01_0040E4C0(velocity);
    if (*(f32 *)(vars + 0x178) * *(f32 *)(vars + 0x178) < speed_squared) {
        func_0038CF68(velocity, velocity, *(f32 *)(vars + 0x178));
        *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
    }
}
/* localdecomp:end func_L07_003A60A8 */

/* localdecomp:start func_L07_003A6110 */
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
extern s32 func_L07_00333200(s32, void *, void *);

/* Returns whether the next step round the target to the given side (about 1.8 units of arc) is
   reachable. */
s32 func_L07_003A6110(void *moby, s32 side) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    f32 spot[4];
    f32 distance;
    f32 step = 1.8133334f;
    f32 step_angle;
    f32 bearing;

    distance = func_0038CF38((u8 *)moby + 0x10, vars + 0x130);
    step_angle = step / distance;
    if (step_angle > 3.14159274f) {
        step_angle = 3.14159274f;
    }
    if (side == 0) {
        bearing = func_0038DB00(*(f32 *)(vars + 0x280), step_angle);
    } else {
        bearing = func_0038DAB8(*(f32 *)(vars + 0x280), step_angle);
    }
    func_L03_0032FAF0(spot, (f32 *)(vars + 0x130), bearing, distance);
    return func_L07_00333200(*(s32 *)(vars + 0x270), moby, spot);
}
/* localdecomp:end func_L07_003A6110 */

/* localdecomp:start func_L07_003A61E8 */
#include "vu0.h"
/* The gladiator's swing hit: traces damaging lines ahead from joint 0 and along points between
   it and the previous blade position, then adds the current blade to the trail. */
void func_L07_003A61E8(void *moby) {
    extern void func_003C2EC0(void *, s32, void *);
    extern void func_L01_0044C280(void *, void *, void *, s32, f32);
    extern s32 func_L03_00433C70(u8 *, void *, void *, s32, f32, f32, s32, s32, s32);
    extern void func_L07_003A63E8(u8 *, vu0_q *, vu0_q *);
    struct { vu0_q pos, endpoint, matrix[4], delta, interp, point, tangent; } v;
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    s32 index;
    f32 t;
    func_003C2EC0(moby, 0, v.matrix);
    v.pos = v.matrix[3];
    func_0038CF68(&v.endpoint, v.matrix, 1.5f);
    vec_add_ab(&v.endpoint, &v.pos, &v.endpoint);
    if (vars[0x491] != 0) {
        vec_sub_ba(&v.delta, &v.endpoint, &v.pos);
        index = (vars[0x490] + vars[0x491] - 1) % 10;
        vec_sub_ba(&v.tangent, vars + 0x3F0 + index * 16, vars + 0x350 + index * 16);
        t = 0.25f;
        do {
            func_L01_0044C280(&v.interp, &v.delta, &v.tangent, 0, t);
            vec_add_ab(&v.point, &v.pos, &v.interp);
            t += 0.35f;
            func_L03_00433C70(moby, &v.pos, &v.point, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0);
        } while (t < 1.0f);
    }
    func_L03_00433C70(moby, &v.pos, &v.endpoint, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0);
    func_L07_003A63E8(moby, &v.pos, &v.endpoint);
}
/* localdecomp:end func_L07_003A61E8 */

/* localdecomp:start func_L07_003A63D8 */
/* Empties the gladiator's blade trail history. */
void func_L07_003A63D8(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    vars[0x490] = 0;
    vars[0x491] = 0;
}
/* localdecomp:end func_L07_003A63D8 */

/* localdecomp:start func_L07_003A63E8 */
typedef int Q_003A63E8 __attribute__((mode(TI)));

static __inline__ void copy_003A63E8(Q_003A63E8 *d, Q_003A63E8 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x350];
    Q_003A63E8 a[10];
    Q_003A63E8 b[10];

    u8 head;
    u8 count;
} S_003A63E8;

/* Appends a blade base and tip to the gladiator's 10-entry trail ring, dropping the oldest when
   full. */
void func_L07_003A63E8(u8 *moby, Q_003A63E8 *base, Q_003A63E8 *tip) {
    S_003A63E8 *vars = *(S_003A63E8 **)(moby + 0x68);
    int i;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    i = (vars->head + vars->count - 1) % 10;
    copy_003A63E8(&vars->a[i], base);
    copy_003A63E8(&vars->b[i], tip);
}
/* localdecomp:end func_L07_003A63E8 */

/* localdecomp:start func_L07_003A6460 */
extern void func_L07_003A6498(u8 *, u8 *, s32, s32, s32);
/* Draw callback that draws the gladiator's blade trail. */
void func_L07_003A6460(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    func_L07_003A6498(vars + 0x350, vars + 0x3F0, vars[0x491], vars[0x490], vars[0x4A4] + 100);
}
/* localdecomp:end func_L07_003A6460 */

/* localdecomp:start func_L07_003A6498 */
/* from func_L07_003CE618 (L07_003CE2B8.c), the same strip drawer */
typedef struct { f32 x, y, z, w; } UV_003A6498;
extern f32 D_L07_002A2100[][6];
extern u32 D_L07_002A21F0[][2];
extern UV_003A6498 D_L07_002A2240[];
extern f32 D_L07_001E1650[] __attribute__((section(".sdata")));
extern void func_0038C750(void);
extern long func_00389598(s32);
extern void func_003A9440(s32, unsigned long);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);

static __inline__ void copy_003A6498(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

/* Draws a blade trail as a textured strip from two point rings (bases and tips), with color and
   texture coordinate running by distance along it. */
void func_L07_003A6498(u8 *bases, u8 *tips, s32 count, s32 start, s32 texture) {
    s32 i;
    s32 j;
    s32 index;
    s32 next;
    f32 length;
    f32 along;
    s32 color;
    if (count < 2) return;
    func_0038C750();
    length = 0.0f;
    func_003A9440(6, func_00389598(texture));
    func_003A9440(20, 0x0000FF9000000260UL);
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x4000000044UL);
    for (i = 0; i < count; i++) {
        index = (i + start) % count;
        next = (index + 1) % count;
        if (i != count - 1) {
            f32 distance = func_0038CF00(bases + index * 16, bases + next * 16);
            length += distance;
            D_L07_001E1650[i] = distance;
        }
        copy_003A6498(D_L07_002A2100[i], (f32 *)(bases + index * 16));
        copy_003A6498(D_L07_002A2100[i] + 3, (f32 *)(tips + index * 16));
    }
    length = 1.0f / length;
    along = 0.0f;
    for (j = 0; j < count; j++) {
        color = func_0038DBD8(0x408020, 0x30802020, along);
        D_L07_002A21F0[j][1] = color;
        D_L07_002A21F0[j][0] = color;
        D_L07_002A2240[j].x = along;
        D_L07_002A2240[j].y = 0.0f;
        D_L07_002A2240[j].z = along;
        D_L07_002A2240[j].w = 1.0f;
        along += D_L07_001E1650[j] * length;
    }
    func_003D3A24(count * 2, D_L07_002A2100, D_L07_002A21F0, D_L07_002A2240, 1);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L07_003A6498 */

/* localdecomp:start func_L07_003A66E8 */
#include "vu0.h"
extern s32 D_L07_001DEF40;
extern u8 *D_L07_001ECC80[];
extern s32 D_00142660[];
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern s32 func_L07_003BAC00(s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_L07_003A6EF8(void *);
extern s32 func_L01_004AAC98(s32, s32, u8 *, s32);
extern void func_L01_004AA760(s32, void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00446A70(u8 *, u8 *, s32, void *, void *, f32);
extern s32 func_00382468(s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern u8 *func_L01_00470150(void *, void *, s32, s32, s32, f32, f32, s32, s32, s32, s32, s32, f32);
extern void func_L07_003A6FC8(u8 *, s32);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);

/* Update of an arena fire hazard: once triggered it cycles through a smoking warning, a burst of
   flames that damages what stands in it, and a cool-down. */
void func_L07_003A66E8(u8 *moby) {
    vu0_v4 velocity;
    vu0_v4 offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 count;
    f32 size;
    f32 step;

    if (moby[0x20] != 0 && *(s32 *)(vars + 0x74) != 0 && !func_L07_003BAC00(*(s32 *)(vars + 0x74), *(s32 *)(vars + 0x70))) return;
    if (moby[0x20] == 3 && *(s16 *)(vars + 0x7C) == 0) func_L01_004450F0(moby, 2, -1);
    if (moby[0x20] == 2 && *(s16 *)(vars + 0x78) == 0) func_L01_004450F0(moby, 4, -1);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x40;
        moby[0x31] = 0;
        *(s32 *)(vars + 0x74) = 0;
        *(s32 *)(vars + 0x70) = -1;
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (*(s32 *)(vars + 0x70) != -1) func_L01_004450F0(moby, 2, -1);
        break;
    /* Waiting to erupt; smoke in the last 32 frames. */
    case 2:
        if (func_L01_004561B8(moby)) *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x78);
        if (func_0038CAD0(vars + 0x84)) func_L01_004450F0(moby, 4, -1);
        else if (*(s32 *)(vars + 0x84) < 33 && (D_L07_001DEF40 & 3) == (((s32)moby >> 8) & 3)) func_L07_003A6EF8(moby);
        break;
    /* Burning. */
    case 4:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x7A);
            func_L01_004AAC98(0, 4, moby, 0x197E);
        }
        if (*(s32 *)(vars + 0x84) < 3) func_L07_003A6EF8(moby);
        if (func_0038CAD0(vars + 0x84)) {
            func_L01_004AA760(0, moby);
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        *(vu0_q *)&offset = 0;
        offset.x = func_L01_00443A18(0.0f, 0.02f);
        offset.y = func_L01_00443A18(0.0f, 0.02f);
        offset.z = func_003824E0(0.08000000566244125f, 0.12000000476837158f);
        *(vu0_q *)&velocity = *(vu0_q *)&offset;
        size = func_003824E0(0.6f, 1.2f) * 210000.0f;
        step = size * 0.25f;
        for (i = 0; i < 9; i++) {
            func_L01_0046FB40(vars + 0xA0 + i * 16, &velocity, (func_00382498(8, 16) * 5 + 2) / 6, 0x7F7F7F, 1, 0x7F, 0,
                              size, step, 0, -0.003f);
        }
        count = func_003D4D00(moby + 0x10, 0, moby, 0, 2.9f);
        for (i = 0; i < count; i++) {
            __asm__ __volatile__(
                "lqc2 $vf2, 16(%1)\n"
                "lqc2 $vf1, 16(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, %0\n"
                : "=m"(offset) : "r"(moby), "r"(D_L07_001ECC80[i]) : "memory");
            if (offset.z >= 0.0f && offset.z < 1.0f && fabs_asm(func_0038CE68(&offset, moby + 0xC0)) < 2.0f &&
                fabs_asm(func_0038CE68(&offset, moby + 0xD0)) < 2.0f) {
                func_L01_00446A70(D_L07_001ECC80[i], moby, 0x10001, D_L07_001ECC80[i] + 0x10, D_L07_001D66B0,
                                  (f32)D_00142660[2] * 0.25f);
            }
        }
        if (func_00382468(4) == 0) func_L01_00466F50(vars + 0xA0 + func_00382468(9) * 16, &velocity, 0, -1.0f, 0.0f);
        for (i = 0; i < 9; i++) {
            func_L01_00470150(vars + 0xA0 + i * 16, 0, 0x20204080, -1, 1, 315000.0f, 1.0f, 2, 0, -1, 0, 0, 1.0f);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            *(s32 *)(vars + 0x84) = *(s16 *)(vars + 0x7C);
            if (*(s32 *)(vars + 0x84) < 0) *(s32 *)(vars + 0x84) = 0;
            func_L07_003A6FC8(moby, 1);
        }
        if (func_0038CAD0(vars + 0x84)) func_L01_004450F0(moby, 2, -1);
        else if (*(s32 *)(vars + 0x84) + *(s16 *)(vars + 0x78) < 33 && (D_L07_001DEF40 & 3) == (((s32)moby >> 8) & 3)) func_L07_003A6EF8(moby);
        break;
    case 5:
        break;
    }
    if (moby[0x31]) func_L01_00451DB8(moby, vars + 0x154, 0x80A0A0A0, 0x80202020, 0.14660767f);
    func_L07_003A6FC8(moby, 0);
}
/* localdecomp:end func_L07_003A66E8 */

/* localdecomp:start func_L07_003A6EA8 */
typedef int Q_003A6EA8 __attribute__((mode(TI)));
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));
extern void func_L01_004450F0(u8 *, s32, s32);
/* Switches the fire hazard off: moves it back to its saved position, clears the trigger key and
   returns it to state 0. */
void func_L07_003A6EA8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    if (*(s32 *)(vars + 0x70) != -1) {
        *(Q_003A6EA8 *)(moby + 0x10) = *(Q_003A6EA8 *)(vars + 0x90);
        *(Q_003A6EA8 *)(vars + 0x90) = *(Q_003A6EA8 *)D_L07_001D66B0;
        *(s32 *)(vars + 0x70) = -1;
        func_L01_004450F0(moby, 0, -1);
    }
}
/* localdecomp:end func_L07_003A6EA8 */

/* localdecomp:start func_L07_003A6EF8 */
extern f32 D_L07_001DEF50;
extern void func_L01_00443B18(void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00472F58(void *, void *, s32, f32);

/* Puffs smoke, at random, from each of the hazard's nine points. */
void func_L07_003A6EF8(void *moby) {
    u8 *point = *(u8 **)((u8 *)moby + 0x68) + 0xA0;
    f32 velocity[4];
    f32 threshold = 0.95f;
    s32 i;

    for (i = 8; i >= 0; i--) {
        if (D_L07_001DEF50 < threshold) {
            func_L01_00443B18(velocity, 0.0030000003f);
            velocity[2] = func_003824E0(0.0050000004f, 0.020000001f);
            func_L01_00472F58(point, velocity, 0x44, func_003824E0(0.05f, 0.1f));
        }
        point += 0x10;
    }
}
/* localdecomp:end func_L07_003A6EF8 */

/* localdecomp:start func_L07_003A6FC8 */
extern s32 func_0038CAD0(void *);
extern f32 func_L01_004451A8(f32);

/* With the flag set, starts the hazard's 67-frame afterglow timer; otherwise counts it down and
   sizes the nine glow sprites by what is left. */
void func_L07_003A6FC8(u8 *moby, s32 restart) {
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 **sprites;
    s32 i;
    f32 strength;
    u8 *sprite;

    if (restart != 0) {
        *(s32 *)(vars + 0x158) = 0x43;
        return;
    }
    func_0038CAD0(vars + 0x158);
    strength = (f32) * (s32 *)(vars + 0x158) / 33.0f;
    if (1.0f < strength) {
        strength = 1.0f;
    } else if (strength < 0.0f) {
        strength = 0.0f;
    }
    func_L01_004451A8(strength);
    sprites = (u8 **)(vars + 0x130);
    for (i = 8; i >= 0; i--) {
        sprite = *sprites;
        if (sprite != 0) {
            *(f32 *)(sprite + 0xC) = strength * 210000.0f * 0.75f;
        }
        sprites++;
    }
}
/* localdecomp:end func_L07_003A6FC8 */
