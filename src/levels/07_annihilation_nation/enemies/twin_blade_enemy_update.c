#include "common.h"

/* localdecomp:start func_L07_00351C58 */
#include "vu0.h"
extern void func_L07_00352510(u8 *);
extern void func_L07_00352758(u8 *);
extern void func_L07_00352AC8(s32, s32);
extern void func_L07_00352E88(u8 *);
extern void func_L07_00352F30(u8 *, f32);
extern void func_L07_00352FF0(u8 *, f32);
extern void func_L07_00353178(u8 *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L07_003532D0(u8 *);
extern s32 func_L07_00353378(u8 *, u8);
extern s32 func_L07_00353498(s32);
extern void func_L07_003535E8(u8 *);
extern void func_L07_00353730(s32);
extern void func_L07_003537B0(s32);
extern void func_L07_003538A0(u8 *);
extern void func_L07_00353980(u8 *);
extern void func_L07_00353AB0(u8 *);
extern void func_L07_003315B0(u8 *);
extern s32 func_L07_00331008(s32, s32);
extern s32 func_L01_0045A9F0(void *);
extern void func_L01_0045AA10(u8 *);
extern void func_L01_0045A748(void *, void *);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038CB00(void *);
extern s32 func_L01_00454370(void *, void *);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L01_004395E0(void *);
extern f32 func_L01_00448890(void *, f32, void *, f32, f32, f32, s32);
extern s32 func_L01_0044E1B8(void *, f32);
extern void func_003C2F58(u8 *, s32, void *);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L06_003584D0(void *, void *, void *, void *, s32, s32, f32);
extern s32 D_L07_001D66B0;
__asm__(".extern D_L07_001D66B0, 16");

/* Update of an arena enemy with two blades (class 0x1769, or 0x1D8B in some modes): initializes
   it, handles damage, then runs one frame of its current state: entering the arena, approaching
   the hero, melee swings (13-16), a thrown shot (17), evasive hops (18-20), taunts and holding
   back while it has no attack token. */
void func_L07_00351C58(u8 *self) {
    u8 *vars;
    vu0_v4 pos;
    vu0_v4 muzzle;
    s32 result;
    f32 aim;

    if (self[0x20] == 0) func_L07_00352510(self);
    func_L07_00352758(self);
    vars = *(u8 **)(self + 0x68);
    switch (self[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045A9F0(self);
        if (func_0038CB00(vars + 0x24E)) func_L07_00352AC8((s32)self, 3);
        break;
    case 3:
        func_L01_0045A9F0(self);
        func_L07_00352AC8((s32)self, 4);
        break;
    case 4:
        func_L01_0045A748(self, *(u8 **)(vars + 0x240) + 0x10);
        if (func_L01_0040E570(*(u8 **)(vars + 0x240) + 0x10, self + 0x10) < 484.0f) {
            vars[0x25E] = 1;
            func_L07_00352AC8((s32)self, 6);
        }
        break;
    case 5:
        func_L01_0045A9F0(self);
        result = func_L01_00454370(self, vars + 0x70);
        if (result & 1) {
            *(vu0_q *)&pos = *(vu0_q *)(self + 0x10);
            pos.z += *(f32 *)(vars + 0x40);
            func_L01_003303B8(&pos, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f,
                              0, 0, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_00451FE0(self, 0x3FFF, &D_L07_001D66B0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
            func_L07_003315B0(self);
            func_003A52A0(9, 0, self);
        } else if (result & 2) {
            if (vars[0x25E] != 0) {
                if (self[0x94] >= 7) {
                    func_L07_00352AC8((s32)self, 7);
                } else {
                    func_L07_00352AC8((s32)self, 6);
                }
            } else {
                func_L07_00352AC8((s32)self, 4);
            }
        }
        break;
    case 6:
        func_L01_0045A9F0(self);
        if (func_L07_00331008(*(s32 *)(vars + 0x240), (s32)self) != 0) {
            func_L07_00352AC8((s32)self, 7);
        } else {
            func_L07_00352AC8((s32)self, 24);
        }
        break;
    case 7:
        func_L01_0045A9F0(self);
        result = func_L07_00353378(self, 0);
        if (result != -1) {
            vars[0x466] = 0;
            vars[0x464] = result;
            vars[0x465] = 1;
            func_L07_003532D0(self);
        }
        break;
    case 8:
        func_L07_00352FF0(self, 6.0f);
        break;
    case 9:
        func_L07_00352FF0(self, 10.0f);
        break;
    case 10:
        func_L07_00352E88(self);
        if (self[0x60] & 2) func_L07_00352AC8((s32)self, 11);
        break;
    case 11:
        func_L07_00352FF0(self, -1.0f);
        break;
    case 12:
        if (self[0x60] & 2) func_L07_00352AC8((s32)self, vars[0x464] + 13);
        break;
    case 13:
        ((s32 (*)(u8 *, f32))func_L01_0045AA10)(self,
            func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(self + 0x10),
                          *(f32 *)(vars + 0x134) - *(f32 *)(self + 0x14)));
        if (vars[0x466] == 0) {
            f32 t = func_L01_004395E0(self);
            if (t >= 14.0f && t <= 24.0f) func_L07_003538A0(self);
        }
        ((void (*)(u8 *, f32))func_L07_003535E8)(self, 25.0f);
        break;
    case 14:
        func_L01_0045A9F0(self);
        if (vars[0x466] == 0) {
            f32 t = func_L01_004395E0(self);
            if (t >= 12.0f && t <= 20.0f) func_L07_00353980(self);
        }
        ((void (*)(u8 *, f32))func_L07_003535E8)(self, 25.0f);
        break;
    case 15:
        func_L01_0045A9F0(self);
        if (vars[0x466] == 0) {
            f32 t = func_L01_004395E0(self);
            if (t >= 15.0f && t <= 21.0f) func_L07_00353AB0(self);
        }
        ((void (*)(u8 *, f32))func_L07_003535E8)(self, 30.0f);
        break;
    case 16:
        if (vars[0x466] == 0) {
            f32 t = func_L01_004395E0(self);
            if (t >= 22.0f && t <= 26.0f) func_L07_00353AB0(self);
        }
        func_L07_00353178(self, 13, 0, 1, func_L01_004395E0(self), 1.5f, 3.5f, 8.0f, 24.0f, 16.0f);
        func_L01_00448890(self + 0xF8,
                          func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(self + 0x10),
                                        *(f32 *)(vars + 0x134) - *(f32 *)(self + 0x14)),
                          vars + 0x204, *(f32 *)(vars + 0x164), *(f32 *)(vars + 0x168), *(f32 *)(vars + 0x16C), 0);
        ((void (*)(u8 *, f32))func_L07_003535E8)(self, 30.0f);
        break;
    case 17:
        func_L01_0045A9F0(self);
        if (func_L01_0044E1B8(self, 14.0f) && self[0x42] == 14) {
            func_003C2F58(self, 4, &muzzle);
            aim = func_0038DB00(func_0038D160(*(f32 *)(vars + 0x130) - muzzle.x, *(f32 *)(vars + 0x134) - muzzle.y),
                                *(f32 *)(self + 0xF8));
            if (aim > 0.7853982f) aim = 0.7853982f;
            else if (aim < -0.7853982f) aim = -0.7853982f;
            aim = func_0038DAB8(*(f32 *)(self + 0xF8), aim);
            pos.x = func_0038D098(aim) * 1.0000001f;
            pos.y = func_0038D0B0(aim) * 1.0000001f;
            pos.z = 0.0f;
            func_L06_003584D0(self, &pos, &muzzle, self + 0xF0, 0x10001, 1, 1.0f);
        }
        ((void (*)(u8 *, f32))func_L07_003535E8)(self, 15.5f);
        break;
    case 18:
        func_L07_00353178(self, 8, 1, 1, func_L01_004395E0(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        func_L07_00353730((s32)self);
        break;
    case 19:
        func_L07_00353178(self, 7, 1, -1, func_L01_004395E0(self), 1.8f, 3.0f, 7.0f, 23.0f, 16.0f);
        func_L07_00353730((s32)self);
        break;
    case 20:
        func_L07_00353178(self, 9, 0, -1, func_L01_004395E0(self), 1.5f, 3.0f, 8.0f, 24.0f, 16.0f);
        func_L07_00353730((s32)self);
        break;
    case 21:
    case 22:
    case 23:
        func_L07_003537B0((s32)self);
        break;
    case 24:
        func_L07_00352F30(self, 5.5f);
        if (func_L07_00331008(*(s32 *)(vars + 0x240), (s32)self) != 0) {
            func_L07_00352AC8((s32)self, 6);
        } else if (func_L01_0040E570(self + 0x10, vars + 0x130) < 36.0f) {
            func_L07_00353498((s32)self);
        }
        break;
    }
}
/* localdecomp:end func_L07_00351C58 */

/* localdecomp:start func_L07_00352510 */
typedef struct {
    u8 pad0[48];
    f32 hp;
    s16 life;
    u8 pad36[14];
    u8 d0;
    u8 d1;
    u8 d2;
    u8 pad47[57];
    u8 b80;
    u8 pad81[31];
    f32 a0;
    f32 a4;
    u8 padA8[4];
    f32 ac;
    u8 padB0[8];
    u8 b8;
    u8 padB9[103];
    f32 f120;
    s32 flags;
    u8 pad128[40];
    f32 f150;
    f32 f154;
    f32 f158;
    f32 f15c;
    f32 f160;
    u8 pad164[24];
    f32 f17c;
    f32 f180;
    f32 f184;
    u8 pad188[188];
    void (*cb244)(s32);
    void (*cb248)(s32);
    s16 h24c;
    u8 pad24E[15];
    u8 b25d;
    u8 pad25E[1];
    u8 b25f;
    u8 pad260[512];
    s32 f460;
} Vars_00352510;
/* Sets up the two-bladed enemy's pvars: scales health and the three attack damages by the arena
   mode's multiplier, switches to class 0x1D8B in modes 1 and 3, sets movement limits and the
   spawn and reset callbacks, then resets it. */
void func_L07_00352510(u8 *self) {
    extern s32 func_L07_003C1AF8(void);
    extern f32 func_L07_003C1B40(s32);
    extern void func_L01_00446058(void *, s32, s32);
    extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
    extern void func_L07_00352A88(s32);
    extern void func_L07_00352A58(s32);
    Vars_00352510 *vars = *(Vars_00352510 **)(self + 0x68);
    s32 arena_mode = func_L07_003C1AF8();
    u8 *block = (u8 *)vars + 0x30;
    f32 scale = func_L07_003C1B40(arena_mode);
    *(s16 *)(block + 4) = vars->life * scale;
    vars->hp = *(s16 *)(block + 4);
    block[0x14] = vars->d0 * scale;
    block[0x15] = vars->d1 * scale;
    block[0x16] = vars->d2 * scale;
    if (arena_mode == 1 || arena_mode == 3) func_L01_00446058(self, 0x1D8B, 0x1769);
    block[0x28] = 20;
    block[0x2A] = 14;
    *(f32 *)(block + 0x10) = 1.25f;
    block[0xF] = 0;
    block[9] = 0;
    vars->b8 = 255;
    vars->b80 = 5;
    vars->f120 = 1.0f;
    vars->flags |= 1;
    vars->f150 = 0.65f;
    vars->a4 = vars->a0 = 0.5f;
    vars->f154 = vars->ac = 0.15f;
    vars->f15c = vars->f158 = 0.5f;
    vars->f160 = 3.1415927f;
    vars->f180 = 0.7853982f;
    vars->f17c = 0.003920000046491623f;
    vars->f184 = 0.2f;
    func_L01_0045BD78(self, 0.003200000151991844f, 0.05000000447034836f, 0.005026548635214567f, 0.12566371262073517f);
    { void (*on_reset)(s32) = func_L07_00352A88;
    void (*on_spawn)(s32) = func_L07_00352A58;
    vars->f460 = 0;
    vars->cb248 = on_spawn;
    vars->b25d = 2;
    vars->h24c = -1;
    vars->b25f = 7;
    vars->cb244 = on_reset; }
    func_L07_00352A58((s32)self);
}
/* localdecomp:end func_L07_00352510 */

/* localdecomp:start func_L07_00352758 */
#include "vu0.h"
/* Per-frame upkeep of the two-bladed enemy: takes hits and reports lost health to its group
   controller, dies if flagged, advances the blade texture scroll, queues the blade draw
   callback, aims a body joint at its target and damages whatever touches its body. */
void func_L07_00352758(u8 *self)
{
    extern u8 D_L07_001E1EC0[];
    extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
    extern void func_L07_003333F8(s32, f32, f32);
    extern void func_L07_00334588(u8 *);
    extern void func_L01_00446A70(u8 *, u8 *, s32, void *, void *, f32);
    extern void func_L07_003315B0(u8 *);
    extern void func_L07_00331158(u8 *);
    extern void func_L01_00404808(void *, void *);
    extern void func_L07_00353E10(u8 *);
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
    f32 old_health, yaw_to_target;
    if (self[0x20] == 1) return;
    old_health = *(f32 *)(vars + 0x30);
    if (func_L01_00452FB0(self, vars + 0x70, 0, 0, 0)) {
        func_L07_003333F8(*(s32 *)(vars + 0x240), old_health, *(f32 *)(vars + 0x30));
        vars[0x467] = 0;
        func_L07_00334588(self);
    }
    if (*(s32 *)(vars + 0x228) == 1) {
        qzero(&point);
        func_L01_00446A70(self, self, 0x10000, &point, &point, *(s16 *)(vars + 0x34));
    } else if (vars[0x5E] || vars[0x60] || vars[0x3E] == 2) {
        func_L07_003315B0(self);
        return;
    }
    func_L07_00331158(self);
    *(f32 *)(vars + 0x460) -= -0.120000005f;
    if (*(f32 *)(vars + 0x460) < 0.0f) *(f32 *)(vars + 0x460) += 1.0f;
    func_L01_00404808(func_L07_00353E10, self);
    if (*(s16 *)(vars + 0x144) == 1) {
        func_003C2F58(self, 9, &point);
        yaw_to_target = func_0038D160(*(f32 *)(*(u8 **)(vars + 0x140) + 0x10) - point.x,
                             *(f32 *)(*(u8 **)(vars + 0x140) + 0x14) - point.y);
        *(f32 *)(vars + 0x2C8) = func_0038DB00(yaw_to_target, *(f32 *)(self + 0xF8));
        if (*(f32 *)(vars + 0x2C8) > 0.78539819f) *(f32 *)(vars + 0x2C8) = 0.78539819f;
        else if (*(f32 *)(vars + 0x2C8) < -0.78539819f) *(f32 *)(vars + 0x2C8) = -0.78539819f;
        yaw_to_target = func_0038CF38(&point, *(u8 **)(vars + 0x140) + 0x10);
        *(f32 *)(vars + 0x2C4) = -func_0038D160(yaw_to_target, *(f32 *)(*(u8 **)(vars + 0x140) + 0x18) - point.z);
        if (*(f32 *)(vars + 0x2C4) > 0.52359879f) *(f32 *)(vars + 0x2C4) = 0.52359879f;
        else if (*(f32 *)(vars + 0x2C4) < -0.52359879f) *(f32 *)(vars + 0x2C4) = -0.52359879f;
    }
    func_L01_0044E850(self, vars + 0x260, 9, 0.0432f, 0.43200004f);
    func_L07_004522E8(self, 10, vars + 0x2E0, 2.5f);
    if (self[0x31] && func_L01_0040E548(D_L07_001E1EC0, self + 0x10) < 576.0f) {
        func_L01_004472C0(self);
        self[0x6F] = 22;
    }
    func_L01_00446780(self, self + 0x10, 0x8000000, 0.8f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_00352758 */

/* localdecomp:start func_L07_00352A58 */
void func_L07_00334740();
void func_L07_00352AC8(s32, s32);

/* Spawn callback of the two-bladed enemy: resets the common enemy fields and puts it in state 1. */
void func_L07_00352A58(s32 moby) {
    func_L07_00334740();
    func_L07_00352AC8(moby, 1);
}
/* localdecomp:end func_L07_00352A58 */

/* localdecomp:start func_L07_00352A88 */
void func_L07_00352AC8(s32, s32);
void func_L07_00334800();

/* Activation callback of the two-bladed enemy: restores its class scale, wakes the common enemy
   fields and puts it in state 2. */
void func_L07_00352A88(s32 moby) {
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(s32 *)(moby + 0x24) + 0x24);
    func_L07_00334800();
    func_L07_00352AC8(moby, 2);
}
/* localdecomp:end func_L07_00352A88 */

/* localdecomp:start func_L07_00352AC8 */
/* Puts the two-bladed enemy into a state: sets the walker's speed limits and starts the
   animation that goes with it, then records the state. */
void func_L07_00352AC8(s32 moby_addr, s32 state)
{
    extern void func_003C3A10(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L07_00353D88();
    u8 *moby = (u8 *)moby_addr;
    u8 *vars = *(u8 **)(moby + 0x68);
    switch (state) {
    case 1: case 3: case 5: break;
    case 2:
        if (moby[0x43]) func_003C3A10(moby, 0, 0, 0);
        break;
    case 4:
        *(u16 *)(moby + 0x34) |= 0x5000;
        *(f32 *)(vars + 0x174) = *(f32 *)(vars + 0x170) = 0.0048f;
        *(f32 *)(vars + 0x178) = 0.100000009f;
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 7);
        break;
    case 6: case 7:
        if (moby[0x43]) func_003C3A10(moby, 0, 0, 4);
        break;
    case 8: case 24:
        *(f32 *)(vars + 0x178) = 0.050000004f;
        *(f32 *)(vars + 0x174) = *(f32 *)(vars + 0x170) = 0.0032000002f;
        if (*(f32 *)(vars + 0x200) > *(f32 *)(vars + 0x178)) {
            func_0038CF68(vars + 0x1F0, vars + 0x1F0, *(f32 *)(vars + 0x178));
            *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        }
        if (moby[0x43] != 2) func_003C3A10(moby, 2, 0, 2);
        break;
    case 9:
        *(f32 *)(vars + 0x178) = 0.100000009f;
        *(f32 *)(vars + 0x174) = *(f32 *)(vars + 0x170) = 0.0048f;
        if (*(f32 *)(vars + 0x200) > *(f32 *)(vars + 0x178)) {
            func_0038CF68(vars + 0x1F0, vars + 0x1F0, *(f32 *)(vars + 0x178));
            *(f32 *)(vars + 0x200) = *(f32 *)(vars + 0x178);
        }
        if (moby[0x43] != 3) func_003C3A10(moby, 3, 0, 2);
        break;
    case 10:
        *(f32 *)(vars + 0x174) = *(f32 *)(vars + 0x170) = 0.0072000003f;
        *(f32 *)(vars + 0x178) = 0.16000001f;
        if (moby[0x43] != 4) func_003C3A10(moby, 4, 0, 2);
        break;
    case 11:
        if (moby[0x43] != 5) func_003C3A10(moby, 5, 0, 2);
        break;
    case 12:
        if (moby[0x43] != 6) func_003C3A10(moby, 6, 0, 7);
        break;
    case 13:
        if (moby[0x43] != 10) func_003C3A10(moby, 10, 8, 7);
        break;
    case 14:
        if (moby[0x43] != 11) func_003C3A10(moby, 11, 8, 7);
        break;
    case 15:
        func_L07_00353D88(moby);
        vars[0x467] = 1;
        if (moby[0x43] != 12) func_003C3A10(moby, 12, 10, 7);
        break;
    case 16:
        func_L07_00353D88(moby);
        vars[0x467] = 1;
        if (moby[0x43] != 13) func_003C3A10(moby, 13, 4, 2);
        break;
    case 17:
        if (moby[0x43] != 14) func_003C3A10(moby, 14, 0, 2);
        break;
    case 18:
        if (moby[0x43] != 8) func_003C3A10(moby, 8, 0, 2);
        break;
    case 19:
        if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 2);
        break;
    case 20:
        if (moby[0x43] != 9) func_003C3A10(moby, 9, 5, 5);
        break;
    case 21:
        func_L07_00353D88(moby);
        vars[0x467] = 1;
        if (moby[0x43] != 15) func_003C3A10(moby, 15, 10, 5);
        break;
    case 22:
        if (moby[0x43] != 16) func_003C3A10(moby, 16, 9, 6);
        break;
    case 23:
        if (moby[0x43] != 17) func_003C3A10(moby, 17, 0, 2);
        break;
    }
    func_L01_004450F0(moby, state, -1);
}
/* localdecomp:end func_L07_00352AC8 */

/* localdecomp:start func_L07_00352E88 */
extern f32 func_L07_00353D60(u8 *);
extern void func_L07_00352AC8(s32, s32);
extern void func_L07_00352F30(u8 *, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L01_0045AA10(u8 *);
extern u8 D_L07_001DD604[];

/* Closes in for the chosen attack: if already just inside its maximum range, stops (state 8) and
   faces the target, otherwise walks towards a point at that range. */
void func_L07_00352E88(u8 *moby) {
    u8 *vars;
    f32 reach;
    f32 distance;
    f32 *max_range;

    vars = *(u8 **)(moby + 0x68);
    distance = func_L07_00353D60(moby);
    max_range = (f32 *)(D_L07_001DD604 + (s32)vars[0x464] * 8);
    reach = *max_range - 0.5f;
    if (reach > distance) {
        f32 yaw;
        func_L07_00352AC8((s32)moby, 8);
        yaw = func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10),
                          *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14));
        ((void (*)(u8 *, f32))func_L01_0045AA10)(moby, yaw);
    } else {
        func_L07_00352F30(moby, reach);
    }
}
/* localdecomp:end func_L07_00352E88 */

/* localdecomp:start func_L07_00352F30 */
extern s32 D_L07_001DEF40[1];
extern void func_L03_0032FAF0(f32 *, f32 *, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_L07_00332CF0(s32, void *, f32 *, f32);
extern void func_L07_00333DB8(s32, void *, s32, s32, f32);
extern s32 func_L01_0045A7A8(void *, f32 *, f32);

/* Walks the enemy towards the point at the given distance from its target, on its assigned
   bearing; every eighth frame it recalculates the weave around others in its group. */
void func_L07_00352F30(u8 *moby, f32 range) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 goal[4];
    f32 turn;
    s32 frame_slot;
    s32 moby_slot;

    func_L03_0032FAF0(goal, (f32 *)(vars + 0x130), *(f32 *)(vars + 0x254), range);
    frame_slot = D_L07_001DEF40[0] & 7;
    moby_slot = ((s32)moby >> 8) & 7;
    if (frame_slot == moby_slot) {
        turn = func_0038DB00(*(f32 *)(vars + 0x250), *(f32 *)(vars + 0x254));
        *(f32 *)(vars + 0x258) = func_L07_00332CF0(*(s32 *)(vars + 0x240), moby, goal,
                                               turn * 0.15f);
        func_L07_00333DB8(*(s32 *)(vars + 0x240), moby, 0, 0, range);
    }
    func_L01_0045A7A8(moby, goal, *(f32 *)(vars + 0x258));
}
/* localdecomp:end func_L07_00352F30 */

/* localdecomp:start func_L07_00352FF0 */
void func_L07_00352E88(u8 *);
s32 func_L07_00331008(s32, s32);
void func_L07_00352AC8(s32, s32);
s32 func_L07_00334408(u8 *);
s32 func_L07_003346D8(u8 *);
f32 func_L07_00353D60(u8 *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern u8 D_L07_001DD604_sdata[] __attribute__((section(".sdata")));

/* Approach state: keeps closing in and, once facing the target within 45 degrees and inside the
   attack's range with its turn to attack, starts the swing (at once when the leeway is positive,
   via state 12 otherwise). A positive leeway also makes it switch to state 10 when the target
   gets that far beyond range. */
void func_L07_00352FF0(u8 *moby, f32 leeway) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 max_range;
    f32 facing_error;
    f32 distance;

    func_L07_00352E88(moby);
    if (func_L07_00331008(*(s32 *)(vars + 0x240), (s32)moby) == 0) {
        func_L07_00352AC8((s32)moby, 6);
        return;
    }
    facing_error = func_0038DBA0(func_0038D160(*(f32 *)(vars + 0x130) - *(f32 *)(moby + 0x10),
                                    *(f32 *)(vars + 0x134) - *(f32 *)(moby + 0x14)),
                      *(f32 *)(moby + 0xF8));
    if (facing_error < 0.7853982f) {
        distance = func_L07_00353D60(moby);
        if (0.0f < leeway) {
            max_range = *(f32 *)(D_L07_001DD604_sdata + vars[0x464] * 8);
            if (distance < max_range) {
                *(u16 *)(vars + 0x24C) = func_L07_00334408(moby);
                if (func_L07_003346D8(moby) != 0) {
                    func_L07_00352AC8((s32)moby, vars[0x464] + 0xD);
                }
            } else if (leeway + max_range < distance) {
                func_L07_00352AC8((s32)moby, 0xA);
            }
        } else {
            max_range = *(f32 *)(D_L07_001DD604_sdata + vars[0x464] * 8);
            if (distance < max_range) {
                *(u16 *)(vars + 0x24C) = func_L07_00334408(moby);
                if (func_L07_003346D8(moby) != 0) {
                    func_L07_00352AC8((s32)moby, 0xC);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_00352FF0 */

/* localdecomp:start func_L07_00353178 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_003C3BE8(f32, f32, f32);
extern void func_L01_0045AA30(void *, void *);
/* During the given animation and frame window, moves the enemy along one of its own axes
   (forwards or sideways, sign gives the direction) through a hop that rises to the given height
   at the peak frame. */
void func_L07_00353178(u8 *self, s32 sequence, s32 axis, s32 direction,
                       f32 time, f32 distance, f32 height, f32 start, f32 end, f32 peak) {
    vu0_v4 position, step, delta;
    f32 arc;
    f32 ground_z;
    if (self[0x42] != sequence) return;
    if (!(start <= time && time < end)) return;
    *(vu0_q *)&position = *(vu0_q *)(self + 0x10);
    func_0038CF68(&step, self + 0xC0 + axis * 16, (direction * distance) / (end - start));
    vec_add_ab(&position, &position, &step);
    if (time < 16.0f) arc = (time - start) / (peak - start);
    else arc = 1.0f - (time - peak) / (end - peak);
    ground_z = func_003C3D30(&position, 0, 0, 0.5f);
    position.z = func_003C3BE8(ground_z, ground_z + height, arc);
    vec_sub_ba(&delta, &position, self + 0x10);
    func_L01_0045AA30(self, &delta);
}
/* localdecomp:end func_L07_00353178 */

/* localdecomp:start func_L07_003532D0 */
extern f32 func_L07_00353D60(u8 *);
void func_L07_00352AC8(s32, s32);

/* Picks how to move into the chosen attack from how far beyond its maximum range the target is:
   state 8 under 4 units, 9 under 8, otherwise 10. */
void func_L07_003532D0(u8 *moby) {
    u8 *vars;
    f32 excess;

    vars = *(u8 **)(moby + 0x68);
    excess = func_L07_00353D60(moby) - *(f32 *)(D_L07_001DD604 + vars[0x464] * 8);
    if (excess < 4.0f) {
        func_L07_00352AC8((s32)moby, 8);
    } else if (excess < 8.0f) {
        func_L07_00352AC8((s32)moby, 9);
    } else {
        func_L07_00352AC8((s32)moby, 10);
    }
}
/* localdecomp:end func_L07_003532D0 */

/* localdecomp:start func_L07_00353378 */
extern f32 func_L07_00353D60(u8 *);
extern s32 func_00382498(s32, s32);
extern f32 D_L07_001DD600;
extern u8 D_L07_001DD604_sdata[] __attribute__((section(".sdata")));
__asm__(".extern D_L07_001DD600, 4");

/* Picks one of the four melee attacks at random among those whose minimum range the target is
   beyond; when the flag is set it must also differ from the current one and be within maximum
   range. Returns the attack index or -1. */
s32 func_L07_00353378(u8 *moby, u8 in_range_only) {
    u8 tried;
    u8 *vars;
    f32 distance;
    s32 i;

    vars = *(u8 **)(moby + 0x68);
    distance = func_L07_00353D60(moby);
    tried = 0;
    i = 4;
    do {
        u8 attack = func_00382498(0, --i);
        s32 k;

        do {
            for (k = 0; k < 4; k++) {
                if (attack < k)
                    continue;
                if ((tried >> k) & 1)
                    attack = attack + 1;
            }
        } while (0);
        if (*(f32 *)((u8 *)&D_L07_001DD600 + attack * 8) <= distance) {
            if (in_range_only == 0)
                return attack;
            if (attack != vars[0x464] && distance <= *(f32 *)(D_L07_001DD604_sdata + attack * 8))
                return attack;
        }
        tried |= 1 << attack;
    } while (i > 0);
    return -1;
}
/* localdecomp:end func_L07_00353378 */

/* localdecomp:start func_L07_00353498 */
extern s32 func_00382498(s32, s32);
extern s32 func_L07_00353820(s32, s32, s32, f32);
extern void func_L07_00352AC8(s32, s32);

/* Tries the three evasive hops (two sideways, one backwards) in random order and starts the
   first whose landing spot is clear. Returns 1 if one started, else 0. */
s32 func_L07_00353498(s32 moby) {
    u8 tried = 0;
    s32 count;
    s32 hop;
    s32 i;
    s32 axis;
    s32 direction;
    f32 distance;

    for (count = 3; count > 0; count--) {
        hop = func_00382498(0, count - 1);
        for (i = 0; i < 3; i++) {
            if (hop < i) continue;
            hop += (tried >> i) & 1;
        }
        if (hop == 2) {
            distance = 1.5f;
            axis = 0;
            direction = -1;
        } else {
            direction = hop == 1 ? -1 : 1;
            distance = 1.8f;
            axis = 1;
        }
        if (func_L07_00353820(moby, axis, direction, distance) != 0) {
            func_L07_00352AC8(moby, hop + 0x12);
            return 1;
        }
        tried = (tried | (1 << hop)) & 0xFF;
    }
    return 0;
}
/* localdecomp:end func_L07_00353498 */

/* localdecomp:start func_L07_003535B0 */
extern s32 func_00382498(s32, s32);
extern void func_L07_00352AC8(s32, s32);

/* Starts one of two taunts at random (state 21 or 22). */
void func_L07_003535B0(s32 moby) {
    func_L07_00352AC8(moby, func_00382498(0, 1) + 0x15);
}
/* localdecomp:end func_L07_003535B0 */

/* localdecomp:start func_L07_003535E8 */
extern s32 func_L01_0044E1B8_003535E8(void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_L07_00353378(u8 *, u8);
extern s32 func_L07_00331008(s32, s32);
extern void func_L07_00334588(s32);
extern s32 func_L07_00353820(s32, s32, s32, f32);
extern void func_L07_00352AC8(s32, s32);
extern s32 func_L07_00353498(s32);

/* Handles the end of a swing: at the given animation frame it counts the attack and picks what
   follows: another attack in a combo, a hop, a retreat when it has lost its attack token, or a
   new attack choice. The frame is passed in f12. */
void func_L07_003535E8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 next_attack;

    if (moby[0x42] == moby[0x43]) {
        if (func_L01_0044E1B8_003535E8(moby) != 0) {
            next_attack = -1;
            vars[0x465] = vars[0x465] + 1;
            vars[0x467] = 0;
            if (vars[0x466] == 0) {
                if (func_003824E0(0.0f, 1.0f) < 0.7f) {
                    next_attack = func_L07_00353378(moby, 1);
                }
            }
            if (func_L07_00331008(*(s32 *)(vars + 0x240), moby) == 0) {
                func_L07_00334588((s32)moby);
                if (func_L07_00353820((s32)moby, 0, -1, 3.0f) != 0) {
                    func_L07_00352AC8((s32)moby, 0x14);
                } else {
                    func_L07_00352AC8((s32)moby, 6);
                }
            } else {
                if (next_attack == -1) {
                    func_L07_00334588((s32)moby);
                    if (func_L07_00353498((s32)moby) == 0) {
                        func_L07_00352AC8((s32)moby, 7);
                    }
                } else {
                    vars[0x464] = next_attack;
                    func_L07_00352AC8((s32)moby, next_attack + 13);
                }
            }
        }
    }
}
/* localdecomp:end func_L07_003535E8 */

/* localdecomp:start func_L07_00353730 */
s32 func_L07_00331008(s32, s32);
void func_L07_003535B0(s32);
void func_L07_00352AC8(s32, s32);

/* When a hop's animation finishes: taunts if a hit landed, otherwise returns to state 7 (may
   attack) or 6. */
void func_L07_00353730(s32 moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(u8 *)(moby + 0x60) & 2) {
        if (vars[0x466] != 0) {
            func_L07_003535B0(moby);
            vars[0x466] = 0;
        } else {
            if (func_L07_00331008(*(s32 *)(vars + 0x240), moby) == 0) {
                func_L07_00352AC8(moby, 6);
            } else {
                func_L07_00352AC8(moby, 7);
            }
        }
    }
}
/* localdecomp:end func_L07_00353730 */

/* localdecomp:start func_L07_003537B0 */
extern s32 func_L01_0045A9F0(void *);
extern s32 func_L07_00331008(s32, s32);
extern void func_L07_00352AC8(s32, s32);

/* Stands still through a taunt and, when its animation ends, stops the blade trail and returns
   to state 7 (may attack) or 6. */
void func_L07_003537B0(s32 moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    func_L01_0045A9F0((void *)moby);
    if (*(u8 *)(moby + 0x60) & 2) {
        vars[0x467] = 0;
        if (func_L07_00331008(*(s32 *)(vars + 0x240), moby) == 0) {
            func_L07_00352AC8(moby, 6);
        } else {
            func_L07_00352AC8(moby, 7);
        }
    }
}
/* localdecomp:end func_L07_003537B0 */

/* localdecomp:start func_L07_00353820 */
#include "vu0.h"
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L07_00333200(u8 *, u8 *, u8 *);

/* Asks the group controller whether the enemy can reach a point offset along the selected axis
   by direction times scale times 2.2. */
s32 func_L07_00353820(s32 moby_addr, s32 axis, s32 direction, f32 scale) {
    u8 *self = (u8 *)moby_addr;
    u8 *vars = *(u8 **)(self + 0x68);
    vu0_v4 spot;

    func_0038CF68(&spot, self + (axis * 16 + 0xC0), scale * (f32)direction * 2.2f);
    vec_add_ba(&spot, self + 0x10, &spot);
    return func_L07_00333200(*(u8 **)(vars + 0x240), self, (u8 *)&spot);
}
/* localdecomp:end func_L07_00353820 */

/* localdecomp:start func_L07_003538A0 */
extern s32 func_L01_004468C8(u8 *, s32, f32, s32, f32, f32, s32, s32, s32);
extern s32 func_L07_00353D20(s32);

/* Damages around joints 4 and 5 for the first swing and counts a hit if the hero was among those
   caught. */
void func_L07_003538A0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_L07_00353D20(func_L01_004468C8(moby, 4, 0.3f, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0)) != 0) {
        vars[0x466]++;
    } else if (func_L07_00353D20(func_L01_004468C8(moby, 5, 0.5f, 0x10001, (f32)vars[0x44], 1.0f, 0, 1, 0)) != 0) {
        vars[0x466]++;
    }
}
/* localdecomp:end func_L07_003538A0 */

/* localdecomp:start func_L07_00353980 */
extern s32 func_L07_00353D20(s32);

/* Damages around joints 8, 7 and 6 for the second swing and counts a hit if the hero was among
   those caught. */
void func_L07_00353980(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_L07_00353D20(func_L01_004468C8(moby, 8, 0.75f, 0x10001, (f32)vars[0x45], 1.0f, 0, 1, 0)) != 0) {
        vars[0x466]++;
    } else if (func_L07_00353D20(func_L01_004468C8(moby, 7, 0.45f, 0x10001, (f32)vars[0x45], 1.0f, 0, 1, 0)) != 0) {
        vars[0x466]++;
    } else if (func_L07_00353D20(func_L01_004468C8(moby, 6, 0.25f, 0x10001, (f32)vars[0x45], 1.0f, 0, 1, 0)) != 0) {
        vars[0x466]++;
    }
}
/* localdecomp:end func_L07_00353980 */

/* localdecomp:start func_L07_00353AB0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec_00353AB0;
typedef struct { u8 pad[0x18]; void *hit; } Hit_00353AB0;
extern Hit_00353AB0 D_L07_001E8C00;
typedef struct { u8 pad[0x25C0]; void *hero; } Hero_00353AB0;
extern Hero_00353AB0 D_001A4BE0;
extern s32 D_001A71A0[];
extern void func_003C2F58(u8 *, s32, void *);
extern void func_L01_0044C280(void *, void *, void *, f32, s32);
extern s32 func_L03_00433C70(void *, void *, void *, s32, s32, s32, s32, f32, f32);

/* Blade hit test for a swing: traces damaging lines along the blade and, while a trail is
   recorded, along points swept from the previous blade position, counting a hit when the hero is
   struck. */
void func_L07_00353AB0(u8 *moby) {
    extern s32 func_L01_00446780(u8 *, f32, void *, s32, f32, f32, s32, s32, s32);
    Vec_00353AB0 blade_base, blade_tip, blade, last_blade, sweep_point;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 newest;
    f32 share;

    func_003C2F58(moby, 4, &blade_base);
    func_003C2F58(moby, 1, &blade_tip);
    if (vars[0x467] && vars[0x469]) {
        newest = (vars[0x468] + vars[0x469] - 1) % 10;
        vec_sub_ba(&last_blade, vars + 0x3C0 + newest * 16, vars + 0x320 + newest * 16);
        vec_sub_ab(&blade, &blade_tip, &blade_base);
        share = 1.0f;
        while ((share -= 0.34f) > 0.0f) {
            func_L01_0044C280(&sweep_point, &last_blade, &blade, share, 0);
            vec_add_ab(&sweep_point, &blade_base, &sweep_point);
            if (func_L03_00433C70(moby, &blade_base, &sweep_point, 0x10001, 0, 1, 0, (f32)vars[0x46], 1.0f) &&
                D_L07_001E8C00.hit == D_001A4BE0.hero) {
                vars[0x466]++;
                return;
            }
        }
    }
    if (func_L03_00433C70(moby, &blade_base, &blade_tip, 0x10001, 0, 1, 0, (f32)vars[0x46], 1.0f) && D_L07_001E8C00.hit == (void *)D_001A71A0[0]) {
        vars[0x466]++;
    } else if (func_L01_00446780(moby, 0.3f, &blade_base, 0x10001, (f32)vars[0x46], 1.0f, 0, 1, 0)) {
        vars[0x466]++;
    }
}
/* localdecomp:end func_L07_00353AB0 */

/* localdecomp:start func_L07_00353D20 */
extern s32 D_001A71A0[];
extern s32 D_L07_001ECC80[];

/* Returns 1 if the hero's body moby is among the first n mobys in the last damage hit list, else
   0. */
s32 func_L07_00353D20(s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (D_L07_001ECC80[i] == D_001A71A0[0]) {
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L07_00353D20 */

/* localdecomp:start func_L07_00353D60 */
void func_0038CF38(void *, s32);

void func_L07_00353D60_00353D60(void *arg0) __asm__("func_L07_00353D60");
void func_L07_00353D60_00353D60(void *arg0) {
    func_0038CF38(arg0 + 0x10, (*(s32 *)((u8 *)arg0 + 0x68)) + 0x130);
}
/* localdecomp:end func_L07_00353D60 */

/* localdecomp:start func_L07_00353D88 */
typedef struct {
    u8 pad[0x68];
    u8 *p68;
} S_353D88;

/* Empties the blade trail's history. */
void func_L07_00353D88(S_353D88 *moby) {
    u8 *vars = moby->p68;

    vars[0x468] = 0;
    vars[0x469] = 0;
}
/* localdecomp:end func_L07_00353D88 */

/* localdecomp:start func_L07_00353D98 */
typedef int Q_00353D98 __attribute__((mode(TI)));

static __inline__ void copy_00353D98(Q_00353D98 *d, Q_00353D98 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x320];
    Q_00353D98 a[10];
    Q_00353D98 b[10];
    u8 pad460[0x8];
    u8 head;
    u8 count;
} S_00353D98;

/* Appends a blade base and tip to the trail's 10-entry ring, dropping the oldest when full. */
void func_L07_00353D98(u8 *moby, void *base, void *tip) {
    S_00353D98 *vars = *(S_00353D98 **)(moby + 0x68);
    int i;

    vars->count++;
    if (vars->count > 10) {
        vars->head = (vars->head + 1) % 10;
        vars->count = 10;
    }
    i = (vars->head + vars->count - 1) % 10;
    copy_00353D98(&vars->a[i], (Q_00353D98 *)base);
    copy_00353D98(&vars->b[i], (Q_00353D98 *)tip);
}
/* localdecomp:end func_L07_00353D98 */

/* localdecomp:start func_L07_00353E10 */
/* Draw callback: draws both blades as two layered beams and, while swinging, records the first
   blade in the trail and draws the trail. */
void func_L07_00353E10(u8 *moby) {
    extern void func_003C2F58(u8 *, s32, void *);
    extern void func_L01_0040A8C0(void *, void *, s32, s32, f32, f32, s32, s32, s32, s32, f32);
    extern void func_L07_00353D98(u8 *, void *, void *);
    extern void func_L07_00353FF0(void *, void *, s32, s32, s32);
    f32 base[4] __attribute__((aligned(16)));
    f32 tip[4] __attribute__((aligned(16)));
    u8 *vars = *(u8 **)(moby+0x68);
    func_003C2F58(moby,0,base);
    func_003C2F58(moby,1,tip);
    func_L01_0040A8C0(base,tip,14,1,0.08f,0.75f,0x7F000080,0x7F000080,0x7F000080,0x7F000080,*(f32 *)(vars+0x460));
    func_L01_0040A8C0(base,tip,14,1,0.018f,0.75f,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,*(f32 *)(vars+0x460));
    if (vars[0x467]) {
        func_L07_00353D98(moby,base,tip);
        func_L07_00353FF0(vars+0x320,vars+0x3C0,vars[0x469],vars[0x468],vars[0x46A]+100);
    }
    func_003C2F58(moby,2,base);
    func_003C2F58(moby,3,tip);
    func_L01_0040A8C0(base,tip,14,1,0.08f,0.75f,0x7F000080,0x7F000080,0x7F000080,0x7F000080,*(f32 *)(vars+0x460));
    func_L01_0040A8C0(base,tip,14,1,0.018f,0.75f,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,0x6FFFFFFF,*(f32 *)(vars+0x460));
}
/* localdecomp:end func_L07_00353E10 */

/* localdecomp:start func_L07_00353FF0 */
extern void func_0038C750(void);
extern long func_00389598(s32);
extern void func_003A9440(s32, long);
extern f32 func_0038CF00(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_003D3A24(s32, void *, void *, void *, s32);
extern f32 D_L07_00282920[10][6];
extern s32 D_L07_00282A10[10][2];
extern f32 D_L07_00282A60[10][4];
extern f32 D_L07_001E0EE0[10] __attribute__((section(".sdata")));
/* Draws the blade trail as a textured strip from two point rings (bases and tips), with color
   and texture coordinate running by distance along the trail. */
void func_L07_00353FF0(void *bases, void *tips, s32 count, s32 start, s32 texture)
{
    s32 i, j, next, color, k;
    f32 length, along, inv_length;
    f32 *vertex;
    if (count < 2) return;
    func_0038C750();
    length = 0.0f;
    func_003A9440(6, func_00389598(texture));
    func_003A9440(0x14, 0xFF9000000260L);
    func_003A9440(8, 0);
    func_003A9440(0x42, 0x4000000044L);
    for (i = 0; i < count; i++) {
        j = (i + start) % count;
        next = (j + 1) % count;
        if (i != count - 1) {
            f32 d = func_0038CF00((u8 *)bases + j * 16, (u8 *)bases + next * 16);
            length += d;
            D_L07_001E0EE0[i] = d;
        }
        vertex = D_L07_00282920[i];
        vertex[0] = *(f32 *)((u8 *)bases + j * 16);
        vertex[1] = *(f32 *)((u8 *)bases + j * 16 + 4);
        vertex[2] = *(f32 *)((u8 *)bases + j * 16 + 8);
        vertex[3] = *(f32 *)((u8 *)tips + j * 16);
        vertex[4] = *(f32 *)((u8 *)tips + j * 16 + 4);
        vertex[5] = *(f32 *)((u8 *)tips + j * 16 + 8);
    }
    inv_length = 1.0f / length;
    along = 0.0f;
    for (k = 0; k < count; k++) {
        color = func_0038DBD8(0x804020, 0x30202080, along);
        D_L07_00282A10[k][0] = D_L07_00282A10[k][1] = color;
        D_L07_00282A60[k][0] = along;
        D_L07_00282A60[k][2] = along;
        D_L07_00282A60[k][1] = 0.0f;
        along += D_L07_001E0EE0[k] * inv_length;
        D_L07_00282A60[k][3] = 1.0f;
    }
    func_003D3A24(count * 2, D_L07_00282920, D_L07_00282A10, D_L07_00282A60, 1);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L07_00353FF0 */
